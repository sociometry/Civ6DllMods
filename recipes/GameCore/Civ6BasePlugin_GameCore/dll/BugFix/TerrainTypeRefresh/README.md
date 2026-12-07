# TerrainTypeRefresh

> 中文 | [English](README.en.md)

> **状态：开发中** —— 功能可用但未经过完整回归。默认随工程编译；出问题时先在 `dllmain.cpp` 里注释掉 `TerrainTypeRefresh_Init`。
>
> 分类：**BugFix** · 返回 [工程总览](../../../README.md)
>
> 取证依据：`docs/analysis/SET_TERRAIN_TYPE_NO_MODEL_REFRESH.md`（该目录已被 `.gitignore` 忽略，只存在于开发机上）

修复「Lua 改了地形类型，3D 模型和水面材质却不刷新」。

## 缺陷

Lua 的 `TerrainBuilder.SetTerrainType` 走的是：

```
lSetTerrainType (RVA 0x23080)
  -> Builder::SetTerrainType      (RVA 0x5DC6F0 / 重载 0x5DC780)
       -> Builder::_SetTerrainType (RVA 0x5DD0F0)
```

它对外的**全部**通知只有一条：

```c
Reporting::Event::Send(TERRAIN_TYPE_CHANGED /* 0x13AE3A55 */, plot, player);
```

这个事件在 exe 侧被 `Translate::TerrainTypeChanged` 译成 **GameCoreEvent #149**，
订阅者是**战略视图 / 小地图**那条链（终止于
`StrategicView::UpdateCoveredBlendTiles` / `UpdateNeighborsWithPotentialCorners`）。

而真正重建 3D 地形、重算水面材质的是 exe 的 `WorldView::TerrainState_Changed`
（RVA `0x547000`），它订阅的是 **GameCoreEvent #151**，只由**低 32 位
`0xFC5EAC6E`** 的报告事件驱动：

| 发送者 | 完整哈希 | 子类型 |
| --- | --- | --- |
| `SetSubmerged`（RVA 0x739C20） | `0x9FA0D089FC5EAC6E` | submerged |
| `SetFlooded`（RVA 0x739890） | `0x1C8FA8D7FC5EAC6E` | flooded |
| `SetProtected`（RVA 0x739A90） | `0xC86A06F6FC5EAC6E` | protected |
| 火山喷发 | `0x280F6A6FFC5EAC6E` | volcano |

`SetTerrainType` **一次都不发**这个事件，于是：

```
地形层脏位（ScriptTracker，掩码 0x1000）不置位
  -> Terrain::UpdateGrid::SetDirty 不执行
  -> TerrainContext::ProcessUpdates 里没有这个格子
  -> Terrain::Cell::BakeCell 不重烘
  -> 3D 模型与水面材质停在旧状态
```

**典型症状**：改完地形后战略视图/小地图变了、3D 世界没变；存档再读档就正常了
（整图重建绕过了坏掉的增量刷新路径）。

## 修法：hook `_SetTerrainType`，成功后补发状态事件

```
hook 点  Builder::_SetTerrainType (RVA 0x5DD0F0)
  bool __fastcall (Builder* this, Plot::Instance* plot, TerrainTypes terrain)
```

detour 做四件事：

1. 调原函数，拿 `bool` 结果；
2. 只有 `true`（地形确实变了）才继续；
3. `Context::Globals::IsGenerating()` 为真则跳过 —— 与 `SetSubmerged` 里那道
   门控一致，地图生成阶段整个世界还没渲染；
4. 按 `SetSubmerged` 的写法构造三个 `Reporting::Value`，发
   `0x9FA0D089FC5EAC6E`。

发完之后就走 #151 那条正常链路，三个公共步骤全部执行：

- `ScriptTracker::TerrainState_Changed` 置地形层脏位 `0x1000`
- `WaterSystem::Context::SetWaterType` 重算水面材质（含四邻）
- `LandmarkManager::Plot_StateChanged` 刷地标

## 为什么 hook 在 `_SetTerrainType` 而不是 `SetTerrainType`

| 理由 | 说明 |
| --- | --- |
| 一个点覆盖三个入口 | `SetTerrainType` 有两个重载（普通 / 带 `ContinentTypes`），WorldBuilder 编辑器路径（`CommandSetTerrain::Do`）也走它们；三者全部经过 `_SetTerrainType` |
| 返回值是权威信号 | `_SetTerrainType` 返回 `bool`，`false` 表示地形没变或参数非法；`SetTerrainType` 里还夹着 `EditPlayerVisibility` 门控，晚于它判断反而更绕 |
| 不依赖 player 参数 | `_SetTerrainType` 不接收 player，补发事件也不需要它 |

## 为什么可以「借道淹没状态事件」

exe 侧 `TerrainState_Changed` 的结构是：

```c
// 三个与子类型无关的公共步骤 —— 正是我们要的
ScriptTracker::TerrainState_Changed(...);
SetWaterType(..., GetTargetMaterialHash(plot));
LandmarkManager::Plot_StateChanged(...);

// 之后才按 hashHigh 分支
if (hashHigh == 0x1C8FA8D7) { /* flooded 专属 */ }
else if (hashHigh == 0x9FA0D089) { /* submerged 专属 */ }
```

所以任何一个合法子类型都能触发那三个公共步骤。选 `submerged` 是因为它的附加
分支对「地形类型变了」这个场景是空操作。

### 两个字段必须填 false / 0

| 字段 | 值 | 理由 |
| --- | --- | --- |
| `submerged`（键 `360746564`） | **`false`** | 填 `true` 会让引擎按「这块地真的被海水淹了」处理，触发 `SetClutterSuppressed(..., true)` 抑制植被，且 `sub_140599D70` 会做淹没专属的额外地块处理。填 `false` 时该分支退化为空操作 |
| `visibility`（键 `4084156712`） | **`0`** | 只参与 flooded/submerged 分支内部的可见性判断，三个公共步骤完全不读它 |

## 依赖与降级

模块在 `Init` 里先把五个 Reporting 依赖全部解析完（`Value_1` / `Value_5` /
`Value(PlotCoord)` / `~Value` / `Send`），**任何一个缺失就直接放弃，不装钩子**——
绝不装一个会在游戏里崩的空指针调用。

`IsGenerating` 是可选依赖：拿不到只会少一层生成期保护，功能仍可用（日志会提示）。

解析失败时地形数据照常改，只是外观不刷新 —— 与修复前完全一致，不会让游戏出错。

## 地址与特征码

| 目标 | RVA | AOB 命中数 |
| --- | --- | --- |
| `Builder::_SetTerrainType` | 0x5DD0F0 | **1** |
| `Value::Value_1` | 0x5FD780 | **1**（写死了 `[rcx+8]=2` 以区分 `Value_2`） |
| `Value::Value_5` | 0x5FD820 | **1**（写死 `[rcx+8]=1`） |
| `Value::Value(PlotCoord)` | 0x5FD680 | **1** |
| `Value::~Value` | 0x5FD840 | **1** |
| `Event::Send(Type,V,V,V)` | 0x5FC280 | 5 个重载同构 → **index=5** |
| `Context::Globals::IsGenerating` | 0x44F50 | **1** |

> **关于 `Send` 的 index=5**：`Event::Send` 有 5 个重载（Value 个数 6/5/4/2/3），
> 前 40 字节（保存寄存器 + `ms_bEnabled` 检查 + 尾部跳转）完全同构，只有后面
> `SetVariant` 的调用次数不同，无法用短 AOB 区分。按地址升序 3-Value 版排第 5，
> 所以 AOB 兜底显式指定 `index = 5`。
>
> 主路径走符号名（`?Send@Event@Reporting@GameCore@@YAHUType@123@AEBVValue@23@11@Z`，
> 由 Loader 的 SymbolMatch 跨版本对齐），AOB 只是兜底。

## 日志

加载成功（常驻，始终输出）：

```
[TerrainTypeRefresh] hooked _SetTerrainType at 0x..., terrain-state (submerged) event is now re-broadcast after successful terrain changes
```

降级（常驻）：

```
[TerrainTypeRefresh] Reporting API incomplete - SetTerrainType keeps its original (no-refresh) behaviour
[TerrainTypeRefresh] _SetTerrainType unresolved - skipped
[TerrainTypeRefresh] IsGenerating unresolved - will re-broadcast during map generation too
```

刷新计数（**仅** `ENABLE_DEBUG_LOG=true` 时，每 32 次一条）：

```
[TerrainTypeRefresh] refreshed terrain at (10,10) [total=1]
```

## 验证

1. 游戏内（非编辑器）执行：
```lua
local plot = Map.GetPlot(10, 10)
TerrainBuilder.SetTerrainType(plot, TerrainTypes.TERRAIN_GRASS)
```
2. **期望**：3D 地形立刻变成草地外观，水面材质同步更新。
3. 若外观仍不变，用调试器打断点确认 `WorldView::TerrainState_Changed`（RVA
   `0x547000`）是否命中：
   - 命中 → 事件链通了，问题在别处
   - 不命中 → 检查日志里是否有上面的降级提示

## 注意事项

- **必须在视野内**：`SetTerrainType` 的事件发送被 `EditPlayerVisibility(...)[43]`
  门控，地块在战争迷雾里时连 `TERRAIN_TYPE_CHANGED` 都不发。调试请选已探明的地块。
- **不影响存档**：补发的是纯通知事件，不改任何地块数据、不改游戏状态、不改返回值。
- **不影响联机同步**：事件走 `Reporting::Event::Send` 的正常通道，与原版
  `SetSubmerged` 完全一致。
- **重复触发无副作用**：同一地块连续改两次地形会补发两次，引擎侧是幂等的
  （置脏位 + 重算材质）。
