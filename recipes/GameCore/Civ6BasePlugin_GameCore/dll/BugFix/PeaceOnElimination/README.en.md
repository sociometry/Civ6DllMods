# PeaceOnElimination

Re-dispatches the "war state changed" signal when a player is eliminated, so peace-related Requirements start refreshing again.

## The defect

When a war ends because you **eliminated your opponent**, requirement state does not refresh. Only a **negotiated peace** refreshes it.

Typical symptom: a civilization with `REQUIREMENT_PLAYER_IS_AT_PEACE_WITH_ALL_MAJORS` kills every rival. Every major civilization is in fact no longer at war, but the requirement stays `false` — until you sign peace with some AI, at which point it flips to `true`.

### Root cause

When player Y is eliminated, every surviving player X's `Player::Diplomacy` receives `OnPlayerDestroyed(Y)`:

```
GameCore::Player::Diplomacy::OnPlayerDestroyed      RVA 0x2ABBA0
  DiplomaticRelations::SetAtWar(X, Y, NO_WAR)       RVA 0x1DE1DE0   <- war state set to "peace"
  ClearPromiseData(Y)
  ClearLastPromiseData(Y)
  ClearIncursionData(Y)
```

**And that is all — it dispatches no signal.**

Requirement state is a cache (`SimpleRequirement::this+0x68`), and only `Test()` / `SetState()` / `Invalidate()` / `ForceState()` touch it. Every refresh entry point for peace requirements hangs off the "war state changed" signal:

```
Game::Signals + 0xCD8
  ProtoSignal<void(Player::Instance*, Player::Instance*)>
    -> Requirements::PlayerIsAtPeace::OnWarDeclared               RVA 0x858F3C0
    -> Requirements::PlayerIsAtPeaceWithAllMajors::OnWarDeclared  RVA 0x858F4A0
    -> 11 further requirements of the same family
```

The whole binary has exactly **one** dispatch site:

```
Player::Diplomacy::IndividualMakePeaceWith           RVA 0x2A7710
  0x2A7848: Signals[0xCD8].Dispatch(own instance, other instance)
```

So on the "eliminate your opponent" path the data becomes peace, while the cache stays stale forever.

Worse, requirement state **is saved** (vtable[56] `GetState` writes, vtable[64] `ForceState` reads), so an already-corrupted save stays corrupted after loading.

## The fix

`InstallHook` wraps `Diplomacy::OnPlayerDestroyed`:

1. call the original — `SetAtWar(NO_WAR)` and the three `Clear*` calls behave exactly as before;
2. the original returns early when `a2 == own instance` (you disappeared, nobody made peace) — do not re-dispatch in that case;
3. otherwise `Signals[0xCD8].Dispatch(own instance, destroyed instance)`.

Argument order is taken from the `IndividualMakePeaceWith` decompilation:

```c
Dispatch(this: &Signals[0xCD8], a2: this[144]/*own*/, a3: other);
```

### Why there is no need to walk the requirement container

Every requirement handler filters for itself:

```c
// Requirements::PlayerIsAtPeaceWithAllMajors::OnWarDeclared
v = the player instance this requirement is bound to;
if ((v == *a || v == *b) && this+0x1C) SetState(Test());
```

One dispatch only recomputes the instances belonging to **those two players**; every other instance is untouched. This is exactly why the "walk `GetAllRequirements` and call `Invalidate` on everything" approach would be wrong — that one does cause collateral damage.

### About the AI subscriber in +0xCD8

Requirements are not the only subscribers. There is also an `AI::Diplomatic` lambda that forwards to `AI::Diplomatic::MakePeaceWith` (RVA 0x2F3B60):

```
DiplomaticState::Trigger(state, 1)
AI::Military::EndOperationsAgainst(pid)
```

So every elimination also delivers one extra "made peace with that player" notification to the AI. That is **correct**: the player is dead, the AI ending military operations against them should already happen, and vanilla simply forgot. The only new observable effect is one extra peace trigger in the AI diplomatic state machine, aligned with the fait accompli.

## Targets

| Target | Symbol | RVA | AOB hits |
| --- | --- | --- | --- |
| `Diplomacy::OnPlayerDestroyed` | `?OnPlayerDestroyed@Diplomacy@Player@GameCore@@AEAAXPEAVInstance@23@@Z` | 0x2ABBA0 | **1** |
| `Game::Instance::Edit` | `?Edit@Instance@Game@GameCore@@SAAEAV123@XZ` | 0x951550 | **1** |
| `Signals[0xCD8]::Dispatch` | see below | 0x1CF540 | **1** |

### About the Dispatch symbol name

MSVC's ICF (identical COMDAT folding) merges several `ProtoSignal<...>::Dispatch` instantiations into one block of machine code — the body only walks `ProtoSignal`'s own intrusive ring, independent of the signal signature. The two-argument Player version therefore has no symbol of its own: the peace site's `call` lands directly on `0x1CF540`, and the name the symbol DB has for that address is the Unit/Plot one.

This is not a mistake: the value was **back-solved from the rel32 at the peace site, 0x2A7867**, and cross-checked against the AOB. Correctness is unaffected — `Dispatch` only uses `rcx` (the signal object) to find the ring; this module passes `&Signals[0xCD8]` there, and the parameter types only affect how `rdx`/`r8` are interpreted, both of which are `Player::Instance*` here, byte-for-byte identical to the peace site.

The `Game::Instance::Edit` AOB pins the trailing 14 bytes of `CC` padding plus the following `48 8D 05 rel32 C3` — the first 7 bytes alone (`48 8B 05 rel32 C3`) have dozens of hits across `.text`, all of them same-shaped getters, so they cannot identify the function.

## Dependencies and degradation

`Init` resolves both signal dependencies (`Game::Instance::Edit` / `Signals[0xCD8]::Dispatch`) first. **If either is missing the module gives up and installs no hook** — it never installs a hook that would call a null pointer in game.

On a resolution failure the war-state data is still updated exactly as before; only the requirement refresh stays broken, i.e. identical to pre-fix behaviour.

## Logging

Loaded successfully (always emitted):

```
[PeaceOnElimination] hooked OnPlayerDestroyed at 0x..., war-state-changed signal is now re-dispatched when a player is eliminated
```

Degraded (always emitted):

```
[PeaceOnElimination] signal dependencies incomplete - peace requirements keep their original (no-refresh) behaviour
[PeaceOnElimination] OnPlayerDestroyed unresolved - skipped
[PeaceOnElimination] InstallHook failed
```

Dispatch counter (**only** when `ENABLE_DEBUG_LOG=true`, one line per 32 dispatches):

```
[PeaceOnElimination] dispatched war-state-changed (owner=0, destroyed=3) [total=1]
```

## Verifying

1. Start a game with two or more major civilizations and enable a `REQUIREMENTSET` containing `REQUIREMENT_PLAYER_IS_AT_PEACE_WITH_ALL_MAJORS`.
2. Declare war on an AI and take all of its cities (or let it be eliminated by any other condition).
3. **Expected**: on the turn that player is eliminated the requirement becomes satisfied — with no peace deal signed.

Control: remove this module, repeat, and the requirement stays `false` until you negotiate peace once.

## Notes

- **Only the elimination path is affected.** A negotiated peace (`IndividualMakePeaceWith`) already dispatches on its own; this module neither intervenes nor double-dispatches.
- **Saves are untouched.** The fix dispatches a signal; it changes no persisted data and no return value.
- **Already-broken saves are not repaired on load.** Requirement state lives in the save file. After loading, the next elimination of any player triggers a recompute and the state recovers — think of it as "self-heals the next time someone leaves the game".
- **Repeated triggering is harmless.** The handler is `SetState(Test())`, which is idempotent.
