# PeaceOnElimination

玩家被消灭时补发「战争状态改变」信号，让和平类 Requirement 恢复刷新。

## 缺陷

用**击败对手**的方式结束战争时，requirement 的判定不会刷新，只有走「手动和谈」才会刷新。

典型表现：勾选 `REQUIREMENT_PLAYER_IS_AT_PEACE_WITH_ALL_MAJORS` 的文明，
把所有对手都打死了，所有主要文明确实已经不在战争中，勾选却一直是 `false`；
直到随便跟某个 AI 正式签一次和平，它才变成 `true`。

### 根因

玩家 Y 出局时，每个存活玩家 X 的 `Player::Diplomacy` 都会收到
`OnPlayerDestroyed(Y)`：

```
GameCore::Player::Diplomacy::OnPlayerDestroyed      RVA 0x2ABBA0
  DiplomaticRelations::SetAtWar(X, Y, NO_WAR)       RVA 0x1DE1DE0   <- 战争状态改成"和平"
  ClearPromiseData(Y)
  ClearLastPromiseData(Y)
  ClearIncursionData(Y)
```

**到此为止，不发任何信号。**

而 requirement 的状态是缓存值（`SimpleRequirement::this+0x68`），只有
`Test()` / `SetState()` / `Invalidate()` / `ForceState()` 会动它。
和平类 requirement 的全部刷新入口都挂在「战争状态改变」信号上：

```
Game::Signals + 0xCD8
  ProtoSignal<void(Player::Instance*, Player::Instance*)>
    -> Requirements::PlayerIsAtPeace::OnWarDeclared               RVA 0x858F3C0
    -> Requirements::PlayerIsAtPeaceWithAllMajors::OnWarDeclared  RVA 0x858F4A0
    -> 另有 11 个同族 requirement
```

全二进制**只有一个**派发点：

```
Player::Diplomacy::IndividualMakePeaceWith           RVA 0x2A7710
  0x2A7848: Signals[0xCD8].Dispatch(本方实例, 对方实例)
```

于是「击败对手结束战争」这条路：数据变成了和平，缓存永远是旧的。

更糟的是 requirement 状态**是进存档的**（vtable[56] `GetState` 写、
vtable[64] `ForceState` 读），所以已经被污染的对局读档后依然是错的。

## 修法

`InstallHook` 包住 `Diplomacy::OnPlayerDestroyed`：

1. 先调原函数 —— `SetAtWar(NO_WAR)` 与三条 `Clear*` 照常执行，语义不变；
2. 原函数自己会因 `a2 == 本方实例` 提前返回（自己消失，不是和解），这种情况不补发；
3. 否则 `Signals[0xCD8].Dispatch(本方实例, 被消灭实例)`。

参数顺序取自 `IndividualMakePeaceWith` 的反编译：

```c
Dispatch(this: &Signals[0xCD8], a2: this[144]/*本方*/, a3: 对方);
```

### 为什么不需要自己遍历 requirement

每个 requirement handler 都自带过滤：

```c
// Requirements::PlayerIsAtPeaceWithAllMajors::OnWarDeclared
v = 自己绑定的玩家实例;
if ((v == *a || v == *b) && this+0x1C) SetState(Test());
```

一次派发只会重算「这两个玩家」名下的实例，别人的实例一个字节都不动。
这也正是为什么**不能**用「遍历 `GetAllRequirements` + 全局 `Invalidate`」那种做法 ——
那个才会误伤。

### 关于 +0xCD8 里的 AI 订阅者

订阅者不只是 requirement，还有 `AI::Diplomatic` 的 lambda，转发到
`AI::Diplomatic::MakePeaceWith`（RVA 0x2F3B60）：

```
DiplomaticState::Trigger(state, 1)
AI::Military::EndOperationsAgainst(pid)
```

每次有玩家出局，AI 会额外收到一次「与该玩家谈和」。这是**正确**的：
那个玩家已经死了，AI 终止对他的军事行动本来就该发生，原版只是漏了。
唯一新增的可见影响是 AI 外交状态机多一次 peace 触发，方向与既成事实一致。

## 目标

| 目标 | 符号 | RVA | AOB 命中数 |
| --- | --- | --- | --- |
| `Diplomacy::OnPlayerDestroyed` | `?OnPlayerDestroyed@Diplomacy@Player@GameCore@@AEAAXPEAVInstance@23@@Z` | 0x2ABBA0 | **1** |
| `Game::Instance::Edit` | `?Edit@Instance@Game@GameCore@@SAAEAV123@XZ` | 0x951550 | **1** |
| `Signals[0xCD8]::Dispatch` | 见下 | 0x1CF540 | **1** |

### 关于 Dispatch 的符号名

MSVC 的 ICF（相同代码折叠）把多个 `ProtoSignal<...>::Dispatch` 实例化合成了同一份
机器码 —— 函数体只走 `ProtoSignal` 自身的环形链表，与信号签名无关。于是「二参
Player 版」没有独立符号，和谈点的 `call` 直接落到 `0x1CF540`，而该地址在符号库里
记的名字是 Unit/Plot 那一份。

这不是笔误：值是**从和谈点 0x2A7867 的 rel32 反解出来**、并核对过 AOB 的。
正确性不受影响 —— `Dispatch` 只用 `rcx`（信号对象本身）取环；`rcx` 由本模块按
`&Signals[0xCD8]` 传进去，参数类型只影响 `rdx`/`r8` 的解释，而这里两者都是
`Player::Instance*`，与和谈点逐字节一致。

`Game::Instance::Edit` 的 AOB 把函数尾部 14 字节 `CC` 填充和后面那个
`48 8D 05 rel32 C3` 一起写死 —— 只写前 7 字节 `48 8B 05 rel32 C3` 在整个
`.text` 里有几十个命中（都是同形态的 getter），无法唯一定位。

## 依赖与降级

模块在 `Init` 里先把两个信号依赖解析完（`Game::Instance::Edit` /
`Signals[0xCD8]::Dispatch`），**任何一个缺失就直接放弃，不装钩子** ——
绝不装一个会在游戏里崩的空指针调用。

解析失败时战争状态数据照常改，只是 requirement 仍旧不刷新 —— 与修复前完全一致。

## 日志

加载成功（常驻，始终输出）：

```
[PeaceOnElimination] hooked OnPlayerDestroyed at 0x..., war-state-changed signal is now re-dispatched when a player is eliminated
```

降级（常驻）：

```
[PeaceOnElimination] signal dependencies incomplete - peace requirements keep their original (no-refresh) behaviour
[PeaceOnElimination] OnPlayerDestroyed unresolved - skipped
[PeaceOnElimination] InstallHook failed
```

补发计数（**仅** `ENABLE_DEBUG_LOG=true` 时，每 32 次一条）：

```
[PeaceOnElimination] dispatched war-state-changed (owner=0, destroyed=3) [total=1]
```

## 验证

1. 开一局有两个以上主要文明的游戏，勾选一个带
   `REQUIREMENT_PLAYER_IS_AT_PEACE_WITH_ALL_MAJORS` 的 `REQUIREMENTSET`；
2. 跟某个 AI 宣战，把它的城市全部打下来（或让它因其它条件出局）；
3. **期望**：该玩家被消灭的当回合，勾选即可变为满足 —— 不需要再签任何和平协议。

对照组：去掉本模块、同样操作，勾选会一直是 `false`，直到手动和谈一次。

## 注意事项

- **只影响出局路径**：正常和谈（`IndividualMakePeaceWith`）原版自己会派发，
  本模块不介入、也不会重复派发。
- **不影响存档**：补发的是一次信号，不改任何持久化数据、不改返回值。
- **已经坏掉的存档不会自动修好**：requirement 状态是存进存档的。读档后只要再有
  任意一个玩家出局，就会触发一次重算并恢复正常；也可以理解为「下一次有人退出
  游戏时自愈」。
- **重复触发无副作用**：handler 内部是 `SetState(Test())`，幂等。
