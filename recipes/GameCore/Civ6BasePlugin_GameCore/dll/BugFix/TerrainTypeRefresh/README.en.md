# TerrainTypeRefresh

> [中文](README.md) | English

> **Status: work in progress** — usable but not fully regression-tested. Compiled in by default; if problems appear, comment out `TerrainTypeRefresh_Init` in `dllmain.cpp` first.
>
> Category: **BugFix** · Back to [project overview](../../../README.md)
>
> Evidence: `docs/analysis/SET_TERRAIN_TYPE_NO_MODEL_REFRESH.md` (that directory is git-ignored and only exists on the development machine)

Fixes "Lua changes the terrain type, but the 3D model and water material never update".

## The defect

Lua's `TerrainBuilder.SetTerrainType` runs:

```
lSetTerrainType (RVA 0x23080)
  -> Builder::SetTerrainType      (RVA 0x5DC6F0 / overload 0x5DC780)
       -> Builder::_SetTerrainType (RVA 0x5DD0F0)
```

Its **entire** outward notification is a single event:

```c
Reporting::Event::Send(TERRAIN_TYPE_CHANGED /* 0x13AE3A55 */, plot, player);
```

In the exe, `Translate::TerrainTypeChanged` turns that into **GameCoreEvent #149**,
whose only subscribers are the **strategic view / minimap** chain (ending at
`StrategicView::UpdateCoveredBlendTiles` / `UpdateNeighborsWithPotentialCorners`).

Rebuilding the 3D terrain and re-evaluating the water material is done by
`WorldView::TerrainState_Changed` (exe RVA `0x547000`), which subscribes to
**GameCoreEvent #151** — driven exclusively by reporting events whose low 32 bits
are **`0xFC5EAC6E`**:

| Sender | Full hash | Subtype |
| --- | --- | --- |
| `SetSubmerged` (RVA 0x739C20) | `0x9FA0D089FC5EAC6E` | submerged |
| `SetFlooded` (RVA 0x739890) | `0x1C8FA8D7FC5EAC6E` | flooded |
| `SetProtected` (RVA 0x739A90) | `0xC86A06F6FC5EAC6E` | protected |
| Volcano eruption | `0x280F6A6FFC5EAC6E` | volcano |

`SetTerrainType` **never** sends it, so:

```
terrain-layer dirty bit (ScriptTracker, mask 0x1000) never set
  -> Terrain::UpdateGrid::SetDirty not called
  -> the cell is absent from TerrainContext::ProcessUpdates
  -> Terrain::Cell::BakeCell never re-bakes
  -> the 3D model and water material stay stale
```

**Typical symptom**: after changing terrain, the strategic view/minimap updates but
the 3D world does not; saving and reloading makes it correct again (a full map
rebuild bypasses the broken incremental path).

## The fix: hook `_SetTerrainType` and re-broadcast the state event

```
hook site  Builder::_SetTerrainType (RVA 0x5DD0F0)
  bool __fastcall (Builder* this, Plot::Instance* plot, TerrainTypes terrain)
```

The detour does four things:

1. call the original and capture the `bool` result;
2. continue only when it is `true` (the terrain actually changed);
3. skip when `Context::Globals::IsGenerating()` is true — the same gate
   `SetSubmerged` uses, because during map generation nothing is rendered yet;
4. build three `Reporting::Value`s exactly the way `SetSubmerged` does and send
   `0x9FA0D089FC5EAC6E`.

From there the normal #151 chain runs, including all three common steps:

- `ScriptTracker::TerrainState_Changed` sets the terrain-layer dirty bit `0x1000`
- `WaterSystem::Context::SetWaterType` re-evaluates the water material (plus 4 neighbours)
- `LandmarkManager::Plot_StateChanged` refreshes landmarks

## Why hook `_SetTerrainType` instead of `SetTerrainType`

| Reason | Detail |
| --- | --- |
| One site covers three entry points | `SetTerrainType` has two overloads (plain / with `ContinentTypes`), and the WorldBuilder editor path (`CommandSetTerrain::Do`) goes through them too; all three pass through `_SetTerrainType` |
| The return value is authoritative | `_SetTerrainType` returns `bool`; `false` means the terrain did not change or the arguments were invalid. `SetTerrainType` also wraps the call in an `EditPlayerVisibility` gate, so judging after it would be more convoluted |
| No player parameter needed | `_SetTerrainType` does not take a player, and the re-broadcast does not need one |

## Why borrowing the submerged state event is safe

`TerrainState_Changed` in the exe is structured as:

```c
// three steps independent of the subtype — exactly what we want
ScriptTracker::TerrainState_Changed(...);
SetWaterType(..., GetTargetMaterialHash(plot));
LandmarkManager::Plot_StateChanged(...);

// only then does it branch on hashHigh
if (hashHigh == 0x1C8FA8D7) { /* flooded-specific */ }
else if (hashHigh == 0x9FA0D089) { /* submerged-specific */ }
```

So any valid subtype triggers those three common steps. `submerged` is chosen
because its extra branch degenerates into a no-op for a plain terrain-type change.

### Two fields must be false / 0

| Field | Value | Reason |
| --- | --- | --- |
| `submerged` (key `360746564`) | **`false`** | `true` would make the engine treat the plot as genuinely flooded: `SetClutterSuppressed(..., true)` would hide clutter and `sub_140599D70` would run flooding-specific plot processing. With `false` that branch degenerates into a no-op |
| `visibility` (key `4084156712`) | **`0`** | Only consulted inside the flooded/submerged branches; the three common steps never read it |

## Dependencies and degradation

`Init` resolves all five Reporting dependencies up front (`Value_1` / `Value_5` /
`Value(PlotCoord)` / `~Value` / `Send`). **If any is missing the module gives up and
installs no hook** — it never installs a call that would null-pointer inside the game.

`IsGenerating` is optional: without it the module merely loses the map-generation
guard and keeps working (the log says so).

When resolution fails, terrain data still changes and only the visual refresh is
missing — exactly the pre-fix behaviour, so the game cannot break.

## Addresses and signatures

| Target | RVA | AOB hits |
| --- | --- | --- |
| `Builder::_SetTerrainType` | 0x5DD0F0 | **1** |
| `Value::Value_1` | 0x5FD780 | **1** (the `[rcx+8]=2` constant is baked in to distinguish `Value_2`) |
| `Value::Value_5` | 0x5FD820 | **1** (`[rcx+8]=1` baked in) |
| `Value::Value(PlotCoord)` | 0x5FD680 | **1** |
| `Value::~Value` | 0x5FD840 | **1** |
| `Event::Send(Type,V,V,V)` | 0x5FC280 | 5 overloads share the prologue → **index=5** |
| `Context::Globals::IsGenerating` | 0x44F50 | **1** |

> **About `Send` index=5**: `Event::Send` has five overloads (6/5/4/2/3 Values).
> Their first 40 bytes (register saves + `ms_bEnabled` check + tail jump) are
> identical; only the number of `SetVariant` calls differs, so a short AOB cannot
> separate them. Sorted by address the 3-Value version is fifth, hence `index = 5`.
>
> The primary path is the symbol name
> (`?Send@Event@Reporting@GameCore@@YAHUType@123@AEBVValue@23@11@Z`), aligned across
> versions by the Loader's SymbolMatch; the AOB is only a fallback.

## Logging

Load success (always printed):

```
[TerrainTypeRefresh] hooked _SetTerrainType at 0x..., terrain-state (submerged) event is now re-broadcast after successful terrain changes
```

Degradation (always printed):

```
[TerrainTypeRefresh] Reporting API incomplete - SetTerrainType keeps its original (no-refresh) behaviour
[TerrainTypeRefresh] _SetTerrainType unresolved - skipped
[TerrainTypeRefresh] IsGenerating unresolved - will re-broadcast during map generation too
```

Refresh counter (**only** with `ENABLE_DEBUG_LOG=true`, one line per 32 refreshes):

```
[TerrainTypeRefresh] refreshed terrain at (10,10) [total=1]
```

## Verifying

1. In-game (not the editor):
```lua
local plot = Map.GetPlot(10, 10)
TerrainBuilder.SetTerrainType(plot, TerrainTypes.TERRAIN_GRASS)
```
2. **Expected**: the 3D terrain immediately looks like grassland and the water
   material updates as well.
3. If it still does not, breakpoint `WorldView::TerrainState_Changed` (RVA
   `0x547000`) and see whether it is hit:
   - hit → the event chain works; look elsewhere
   - not hit → check the log for one of the degradation messages above

## Caveats

- **The plot must be visible**: `SetTerrainType`'s event send is gated by
  `EditPlayerVisibility(...)[43]`; under fog of war it does not even send
  `TERRAIN_TYPE_CHANGED`. Debug with an explored plot.
- **No save impact**: the re-broadcast is a pure notification. It changes no plot
  data, no game state and no return value.
- **No multiplayer impact**: the event travels the normal `Reporting::Event::Send`
  channel, byte-for-byte the same as vanilla `SetSubmerged`.
- **Repeats are harmless**: changing the same plot twice re-broadcasts twice, and
  the engine side is idempotent (set dirty bit + recompute material).
