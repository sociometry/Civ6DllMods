# TriggerEventEffect

> **状态：验证中** —— 机制链路（注册 / Create / Initialize / Apply / 事件投递）已验证；
> 2026-11-13 按「回调直挂槽 5/6 + 按接口 GUID 取实体」重写，待进游戏确认取值非零。

自建 Effect 的**通用模板**：插件只写 `Initialize` / `Apply` / `Remove` 三个回调，
其余（虚表、RTTI、工厂对象、shared_ptr 控制块、注册表插入）全部由 Loader 的
`RegisterModifierEffect` 代做。

## 一、引擎对 effect 的最小契约

`DynamicModifier::ApplyEffect` 里对 effect 的调用只有一处（RVA `0x944D60` 附近）：

```asm
mov  rcx, [rbp+1B8h]      ; DynamicModifier+0x1B8 = IModifierEffect*
mov  rdx, r14             ; &shared_ptr<IModifierObject>   (subject)
mov  r8d, [rbp+0E8h]      ; int run
mov  rax, [rcx]           ; effect 的 vtable
call qword ptr [rax+28h]  ; +0x28 -> vtable[5]
test al, al               ; 返回 bool
```

`RemoveEffect` 同理走 `[rax+30h]`（槽 6，同一套参数）。加上工厂侧的 `Initialize`
（槽 0），**整个契约只有三个槽**：

| 槽 | 签名 |
| --- | --- |
| `[0]` | `bool Initialize(EffectParameters const&)` |
| `[5]` | `bool Apply(const shared_ptr<IModifierObject>& subject, int run)` |
| `[6]` | `bool Remove(const shared_ptr<IModifierObject>& subject, int run)` |

其余槽原版大量复用 3 字节空函数 `return_0`（RVA `0x850A60`），说明未实现的槽可留空。

## 二、⚠️ 关键教训：转换写在哪因类而异，槽 12/13 不是通用契约

**每个 effect 都要做「shared_ptr → 实体」的转换，区别只在写在哪：**

| 类 | 槽 5 干什么 | `run` |
| --- | --- | --- |
| `UnitEffect` 等 11 个族（A 类） | QI 出实体后 `jmp [vtable+0x60]`（尾调用槽 12），转换在**基类**里 | **丢失**（尾调只传 `(this, entity)`，`r8` 被 vtable 占满） |
| `AdjustImprovementProperty` 等（B 类） | 转换**内联**在 [5] 里：`subject → QI(Plot) → Map::vt[7] → Plot → Plot::EditImprovement → Improvement` | 能拿到（第三个形参） |

所以早先「所有 effect 都有域转发器、插件挂槽 12/13」的假设错在两处：
一半类根本没有那个槽（B 类），A 类还会把 `run` 吃掉。
**正确做法是直接坐在槽 5/6 上**，转换自己做 —— 但「shared_ptr → 接口子对象」这两步
与槽位无关，统一由 `HookAPI.h` 的 `HookSubjectQuery` / `HookSubjectCall` 提供。

## 三、怎么拿到实体（本模板的做法）

`subject` 是 `shared_ptr<IModifierObject>`，对象具体是 Player / Improvement / City / Plot
**由 Modifier 的挂载点决定**，不由 effect 决定。所以按接口 GUID 探测，不按类型猜：

```cpp
// HookAPI.h 提供的模板（编进插件模块，无锁、无鉴权，不占 ABI 槽）：
void* sub = HookSubjectQuery(subjectShared, kGuidPlot);        // -> 接口子对象
int   pid = HookSubjectCall<int>(subjectShared, kGuidPlayer, 2); // IPlayer[2] = GetPlayerId
Plot* plot = HookSubjectAs<Plot*>(subjectShared, kGuidPlot, 0);  // IPlot[0]  = GetPlot
```

底层就是三步：`ptr = *(void**)subjectShared` → `vt[2](ptr, guid, true)` → `iface - 8`。

| 量 | 取法 |
| --- | --- |
| 玩家 id | `IPlayerInterface[2]` = `GetPlayerId()` → `PlayerTypes` |
| 地块 | `IPlotInterface[0]` = `GetPlot()` → `Plot::Instance*` |
| 坐标 | `Plot::Instance` +0x28 / +0x2A（int16 x / y） |

`IPlayer[2]` 在 8 个 Objects 类上逐一带 vtable 核对过（Improvement `0x7D9D0`、
Player `0xC29A0`、City `0x954410`、PlotYields `0x954420`、Team `0x954460`、
PotentialTradeRoute `0x9544E0`、Governor `0x9544F0`）。

**不要按结构体偏移直接读 id**：每个类放 id 的地方不同（Improvement 子对象 +0x38、Player +0x28），
只有对应的接口槽会翻译对。

### ⚠️ 接口槽 0 不都是「取实体」

| 接口 | 槽 0 返回 |
| --- | --- |
| `IPlotInterface` | `Plot::Instance*` |
| `IPlayerInterface` | `Player::Instance*` |
| `ICityInterface` | `City::Instance*` |
| `IImprovementInterface` | **`ImprovementTypes`（4 字节枚举）** |

把枚举当地址用就是崩。这就是 `HookSubjectQuery` 只返回到「接口子对象」、
而把「取哪个槽、返回什么类型」留给 `HookSubjectCall<T>(subject, guid, slot)` 的原因：
`T` 由调用方写死，编译期就带上，Loader/头文件都不猜。

### 接口 GUID 是 UUID，不随版本变

```
Player       49 4C CA 3B 22 F4 AE 44 8A 10 85 7B 3E CE FD 3A
Improvement  3A 0F CE B9 AA 70 5D 4B 80 30 31 16 96 85 1D D6
Plot         8B A8 53 B6 1D 12 AF 43 89 17 2E AD A2 D3 9F 84
```

这几个常量**不在 symdb 里**（`rva_to_symbol` 返回 not found），所以不要存它们的绝对地址；
把字节写进插件即可。

## 四、SQL 侧

```sql
INSERT INTO DynamicModifiers VALUES ('MODIFIER_X', 'COLLECTION_OWNER', 'EFFECT_TRIGGER_EVENT_BY_ID');
INSERT INTO ModifierArguments VALUES
  ('MODIFIER_X_INST', 'EventName', 'MY_EVENT'),
  ('MODIFIER_X_INST', 'Args', '11,$iPlayer$,$iX$,$iY$'),
  ('MODIFIER_X_INST', 'Target', 'Player');
```

`$iPlayer$` / `$iX$` / `$iY$` 在 `Apply` 时展开成整数。取不到的按 0 处理（事件照发）。

**subject 由挂载点决定，不由 `CollectionType` 决定**：

| 挂载点 | subject | 可取的变量 |
| --- | --- | --- |
| `ImprovementModifiers` | `Objects::Improvement` | player + x + y |
| `GameModifiers` / `TraitModifiers` | `Objects::Player` | 只有 player |

## 五、验收

日志（`Civ6DllLoader_Loader.log`）：

```
EffectRegistry: registered EFFECT_TRIGGER_EVENT_BY_ID hash=0x... objectSize=... total=774
[TriggerEventEffect] Apply #1 event='TEST_TRIGGER_EVENT' subject=... run=<真值> player=<id> xy=(<x>,<y>) args=4 -> delivered
```

Lua 侧：

```
*** 收到 TEST_TRIGGER_EVENT run=<n> target=1 argCount=4 args=[11,<player>,<x>,<y>]
```

判定：`run` 不是 `0x5xxxxxx`（那是指针），`player` / `x` / `y` 不全为 0。

## 六、投递实现

不用自己解析 `Lua::Utility::SendLuaEvent`：走 Loader 的 `RegisterGameEvent` + `TriggerGameEvent`。
Loader 内部负责取活跃 `lua_State`、GameCore 锁协议、SEH/C++ 异常截获 —— 自己做既繁琐，
又容易在持锁状态下重入 Lua 而死锁。

## 七、为什么值得这么做

契约只有 3 个槽、控制块结构全一致、RTTI 可借用。模板成立后新增任意 `EFFECT_*`
只需要写三个函数，不用再找 donor、不用逆向对象布局。

对照：`EFFECT_ADJUST_PLOT_PROPERTY` 走的是「找布局相近的 donor、复制虚表」那条路，
原版里没有样板时就走不通。

## 八、已知限制

- `Args` 只支持整数与三个变量；字符串参数未做。
- 事件同步投递：`Apply` 里直接 `TriggerGameEvent`，Lua 回调抛错会被 Loader 接住并记日志。
- `Remove` 是空操作（本 effect 不改游戏状态）；改状态的 effect 必须补逆运算。