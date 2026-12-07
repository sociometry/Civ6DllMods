# 设计方案：Requirement 注册机制下沉到 Loader

> 生成时间：2026-11-18
> 范围：`Civ6DllLoader` 的 `RegisterRequirement` 机制层 + `Civ6DllMods` 插件侧的声明层
> 关联：[HANDOFF_RequirementTemplate.md](HANDOFF_RequirementTemplate.md)（引擎侧逆向事实与踩坑记录）

---

## 一、要解决的问题

Civ6 GameEffects 里，一个自定义 Requirement 要在引擎内部「活下来」，需要同时满足四件事，
而这四件事**都不是业务逻辑**：

1. **工厂对象得在 `Registry<IRequirementFactory>` 里。**
   `RequirementLibrary` 构造时遍历这张表，用每个工厂的 `GetTypeName()` 算哈希，存成
   `typeId → index` 的一维数组。它是**一次性快照**：注册表里没有的工厂，之后永远查不到。
   这就是「必须在 OnLoad 里注册」这条硬约束的来源。
2. **每个实例是 `std::shared_ptr` 管理的。**
   引擎用自己的 `_Ref_count_obj_alloc<T>` 包对象：控制块 `+0x08` 强引用 / `+0x0C` 弱引用，
   归零时调 `vtable[0]`（`_Destroy`）与 `vtable[1]`（`_Delete_this`）。借引擎现成的
   `_Ref_count_obj_alloc<T>` 虚表不行 —— 它的 `T` 不是我们的类型，`_Destroy` 会析构错对象。
3. **实例虚表 23 槽，只有两个该由具体类实现。**
   `SimpleRequirement` 是抽象基类：`[21]` OnInitialize / `[22]` Test 在基类上分别是
   `return true` 与 `_purecall`。「写一个 requirement」本质 = 复制基类虚表 + 换这两个槽。
4. **工厂虚表 7 槽，一个都不能留空。**
   槽 `[2]` 在原版是 `return_0`，但 `DatabaseWriter::WriteRequirementData` 里有
   `mov rax,[rcx]; call qword ptr [rax+10h]` —— 留 nullptr 就是 DEP 崩在 0 地址。

这些事每个插件都会一模一样的踩一遍，而且每件出错的表现都是「当场崩溃 + 整个插件被隔离」，
不是「功能默默不生效」。所以它们应该进 Loader，与 Effect 侧早已做过的 `RegisterModifierEffect` 对齐。

---

## 二、三层分工

| 层 | 位置 | 内容 | 谁写 |
|---|---|---|---|
| 机制层 | Loader `DllLoaderRuntime/RequirementRegistry.cpp`（约 610 行） | 符号解析、虚表、控制块、注册表插入、参数读取 | 一次，跟引擎版本走 |
| 声明层 | 插件 `SmokeRequirement.cpp`（93 行） | 类型名 + `Initialize` + `Evaluate` + `objectSize` | 每个 requirement ≈ 20 行 |
| 业务层 | 插件自己 | 参数含义、数据从哪读、什么事件触发刷新 | 不可通用 |

判据：**「所有 requirement 都一样」的东西下沉，「只有这个 requirement 知道」的东西留在插件。**

---

## 三、ABI 设计

```c
typedef struct RequirementDesc {
    uint32_t    structSize;    // sizeof，兼作 ABI 哨兵
    const char* typeName;      // SQL: Requirements.RequirementType
    uint32_t    objectSize;    // 私有数据字节数，从实例 +0xA8 起；0 = 只用基类
    uint32_t    _reserved;
    bool (*Initialize)(void* self, const void* params);  // 槽 [21]
    int  (*Evaluate)(void* self);                        // 槽 [22]
    void (*Destroy)(void* self);                         // 可选
} RequirementDesc;
```

字段取舍：

- **`structSize` 放第一个**：与 `ModifierEffectDesc` 同款。插件与 Loader 不是同一次编译时，
  两边对结构体大小的理解可能不同；一个数字就能在调用任何函数之前拒掉，而不是按错位读函数指针。
- **`typeName` 而不是 `typeId`**：哈希由 Loader 算（`ScriptBridge::MakeHashImpl`，与引擎
  `GameCore::Utilities::MakeHash` 逐位一致）。插件算错哈希的后果是「定义与实例对不上、静默不生效」，很难查。
- **`objectSize` 而不是「插件自己 new」**：对象必须与基类**同一块内存**（引擎的 shared_ptr 指向对象本身，
  控制块在它前面），只能由 Loader 一次性分配。
- **没有 `Apply`/`Remove`**：这是与 Effect 最大的差别。Effect 有状态、会被反复驱动（`[5]`/`[6]`）；
  Requirement 是**纯计算** —— 引擎需要时调一次 `Test` 要个 0/1，没有反向操作。
- **`Destroy` 可选**：语义等同 C++ 析构，强引用归零时调；`Initialize` 返回 false 时不调（与 C++ 一致）。

### ABI 入口（`common/HookAPI.h` 的 `HOOK_API_LIST` 末尾追加）

| 入口 | 类别 | 作用 |
|---|---|---|
| `RegisterRequirement(desc)` | kGameCore | 注册；必须 OnLoad 里调 |

读 SQL 参数**不占 ABI 入口**：与 Effect 一致，走 Civ6SDK 的 `RequirementParameters::GetString`（插件侧自解析 `IRequirementDefinition[3]` 的参数表），见 `Civ6SDK/GameCore/Effects/Requirements.h`。

追加而不是改签名：`CIV6_HOOK_API_ENTRY_COUNT` 自动跟着变，旧插件按自己编译期布局解析这张表，
多出来的槽它们根本不会问 —— 旧插件（例如 Global 那份）不用重编也能跑。新插件必须用新头文件重编。

Loader 版本抬到 **1.5.0**（`common/LoaderVersion.h`）。

### 为什么参数读取也进 ABI

读一条 `RequirementArguments` 需要三样引擎侧东西：`ArgumentProcessor` 的 vtable、`GetStringValue`、
以及那个 `shared_ptr` 的复制/释放。更麻烦的是调用约定：

```
rcx = this(ArgumentProcessor)   rdx = 返回缓冲(std::string)   r8 = &string_view   r9 = fallback
```

它是**成员函数**，按值返回 `std::string` 时返回缓冲走 **rdx** 而不是 rcx（rcx 留给 this）。
这一点从 mangled 名推不出来（mangled 只说明「按值返回」），必须在 IDA 里看 `mov rdi,[rcx+8]`、
`movups xmm0,[r8]` 才能确认。留在插件侧就是每个插件重踩一次。

---

## 四、内存布局与生命周期

每个实例是一块连续内存：

```
[ 控制块 16 ][ 条目指针 8 ][ 填充 8 ][ SimpleRequirement 基类 0xA8 ][ 插件私有 objectSize ]
   ctrl+0        ctrl+16      ctrl+24        object+0                    object+0xA8
                                             ↑ 引擎 shared_ptr 的 .ptr 指向这里
```

三个决定的理由：

1. **对象在 `ctrl+32` 而不是原生的 `ctrl+16`。**
   引擎只知道 `shared_ptr{ptr=对象, rep=控制块}` 这个二元组，从不假设两者的相对位置。
   多出来的 16 字节放 Loader 自己的条目指针，省掉每层一次间接查找。
2. **条目指针放固定偏移（`obj-16`），不放在对象尾部。**
   放尾部（`obj + 0xA8 + objectSize`）看起来更自然，但**分发时拿不到 `objectSize`**：
   `ForwardEvaluate(self)` 只有对象指针，要查 objectSize 就得先有条目指针 —— 循环依赖。
   固定偏移后 `EntryOfInstance()` 是一条 `mov rax,[rcx-16]`。
3. **分配用 `_aligned_malloc`。**
   引擎 `operator_new` 反汇编就是 `add rcx,0Fh / and rcx,-10h / jmp _aligned_malloc`。
   必须同一分配器：引擎替我们释放（`_Delete_this`）时走 `_aligned_free`，换成 `new` 会在那一刻崩。

### 引用计数两条路径（照抄引擎 `_Ref_count_base` 的分工）

```
强引用归零 → 控制块 vtable[0] → 插件 Destroy(self) → SimpleRequirement 析构 → 清 vtable
弱引用归零 → 控制块 vtable[1] → _aligned_free(整块)      ← 不再调 Destroy，避免二次析构
```

`Create` 失败路径逐条对齐原生：`out = {0,0}` → 强引用归零 → 弱引用归零 → 释放。

插件侧两个禁忌（写进 `HookAPI.h` 注释）：`Destroy` 里不要 `free(self)`；
`Initialize` 返回 false 时不会有 `Destroy`。

---

## 五、虚表策略

### 实例虚表：全进程一张

复制基类 `SimpleRequirement` 的 23 槽，把 `[21]`/`[22]` 换成分发函数：

```cpp
g_instanceVtable[kInstanceOnInitializeSlot] = &ForwardInitialize;   // 21
g_instanceVtable[kInstanceTestSlot]         = &ForwardEvaluate;     // 22
```

因为分发靠 `obj-16` 的条目指针，**不需要按类各建一张** —— 省掉 N 份内存与 N 份初始化，
代价是每次 Test 多一次指针读取。

本构建是 `/GR-`（`??_7SimpleRequirement` 前 8 字节是字符串 `"debugging."`，不是 Complete Object
Locator），所以自建虚表**没有 `[-1]` RTTI 槽**。

### 工厂虚表：每个条目一张，且先铺满再覆盖

```cpp
for (int i = 0; i < kFactorySlotCount; ++i)
    entry.factoryVtable[i] = &FactoryReturnNull;   // 兜底：任何槽都不是 null
entry.factoryVtable[0] = &FactoryDelete;           // 删析构，registry 静态析构会调
entry.factoryVtable[1] = &FactoryGetTypeName;      // Library 构造时调
entry.factoryVtable[3] = &FactoryCreate;           // GetRequirement 时调
entry.factoryVtable[4] = &FactoryExtendArguments;  // 返回 true
entry.factoryVtable[5] = &FactoryValidateDefinition;
entry.factoryVtable[6] = &FactoryDelete;
```

「先铺满」不是洁癖：`[2]` 在原版是 `return_0`、文档写「引擎不调用」，实测
`DatabaseWriter::WriteRequirementData` 会调 —— 留 null 就是 DEP 崩在 0 地址
（minidump 里 `RIP=0x0`、`info=[8,0]`）。

`ValidateDefinition` 语义照抄原生：`def && def->vt[2]() == MakeHash(typeName) ? 0 : 4`；返回 4 会让引擎
走 `FailedToCreateRequirement` 日志分支 —— 这是能在日志里查到的失败点，比「静默不实例化」好。

`ExtendArguments` 返回 true：原版这个槽是「用默认值补全 SQL 省略的参数」，我们的参数全部由插件按需读取。

---

## 六、注册时序、幂等与查重

```
OnLoad
  └─ RegisterRequirement(desc)
       ├─ 校验 desc（structSize / typeName / 回调非空 / 长度 / objectSize 上限）
       ├─ 首次调用时解析 9 条引擎符号 + 建共享实例虚表
       ├─ 同名已注册？→ 直接 true（幂等）
       ├─ new 条目 → 建工厂虚表 → 分配工厂对象
       ├─ GetTypes() 拿 registry vector → 容量检查 → 手工 *end = factory; ++end
       └─ published = true
```

- **手工写 `*end` 而不是 `push_back`**：vector 元素是 `unique_ptr<IRequirementFactory>`（8 字节），
  `*end = factory` 与它同构。不能 `push_back` 是因为它会触发 MSVC 的 `_Reserve` 模板实例化，
  那个函数是 thiscall 且签名依赖实例，外部拿不到。容量不够时明确失败并记日志。
- **查重只能走虚表 `[1] GetTypeName`**：原生工厂对象只有 8 字节（一个 vtable）。按自己的布局读
  `factory+0x08` 会解引用堆上的随机数据 —— 这是第一次 `OnLoad crashed` 的原因。

---

## 七、错误处理：不让一个 requirement 拖垮整个插件

Loader 对 `OnLoad` 里的访问违例处理是**隔离整个插件**（`Plugin quarantined`），代价太大。所以：

1. `RegisterRequirement` 整个函数体套 `__try/__except`，异常时记日志返回 false。
2. 查重/插入「先构造后提交」：工厂对象分配失败就 `delete entry` 返回 false，不留半个注册。

（取参已移到插件侧 SDK，Loader 不再有取参入口，故无对应 SEH 项。）

`__try` 的位置有讲究：MSVC 不允许在需要 C++ 对象展开的函数里用它（C2712）。
所以每处都是「薄包装 + 无析构局部变量的实现函数」两段式。

`ResetForReload()` 与 `EffectRegistry::ResetForReload()` 并排调用（换局时 GameCore 映像要重建）：
只清条目表，**不释放**条目与工厂对象 —— 引擎注册表可能还持有它们，付几十字节泄漏换「绝不跳野指针」。

---

## 八、参数读取与已知取舍

内部就是原版 `AdjustPlayerProperty::Initialize` 干的事：

```
defAccessor = *(void**)(params + 0x08)
argRange    = defAccessor->vt[3]()            // GetArguments()
proc[+0]    = ArgumentProcessor vftable
proc[+8]    = argRange
proc[+16]   = shared_ptr 从 params + 0x18 复制（RAII，用完释放）
GetStringValue(proc, &out, &{name, name+len}, nullptr)
```

**已知取舍**：返回的 `std::string` 若走长串分支，缓冲区是 **GameCore 的堆**；跨 CRT 释放会崩，
所以刻意不释放 —— 每个实例只在 `Initialize` 里读一次参数，量级可忽略。这条写在代码注释里，
避免以后有人「顺手修一下内存泄漏」。

ABI 入口先 `CopyCString` 到 Loader 自己的 `std::string` 再往下传：插件卸载后字符串不会悬垂。

---

## 九、验收数据的设计（与机制层无关但同样重要）

为什么要专门设计「看得见」的判定物：

- Civ6 **开局没有城市**（首都是你先建的），所以 `GRANT_UNIT_IN_CAPITAL`
  （`COLLECTION_PLAYER_CAPITAL_CITY`）与 `*_CITY_YIELD_*`（`COLLECTION_PLAYER_CITIES`）
  在 Modifier 激活那一刻都找不到主体。
- 玩家级的 `MODIFIER_PLAYER_ADJUST_YIELD_CHANGE`（`COLLECTION_OWNER`）不依赖城市，
  原版正是拿它给「建城前」发科技/文化的（`SCIENCE_PRESETTLEMENT` +2）。
- 用金币（正面）与文化（阴性对照）两路信号，四种现象能直接区分「插件链断了」「Modifier 没生效」
  「eval 判反了」：

| 现象 | 说明 |
|---|---|
| 金币涨 / 文化不涨 | 全对 |
| 金币涨 / 文化也涨 | Modifier 机制正常，是 `eval` 把阴性对照判成了 Met |
| 都不涨 | 看 C++ 日志：有 `Initialize -> 1` 就是 Modifier/RequirementSet 侧；没有就是注册/创建链 |
| 金币不涨 / 文化涨 | 两个 Set 挂反或 Modifier 配错 |

---

## 十、新增一个 requirement 的完整步骤

1. 插件里写私有状态结构体 + 两个函数：

```cpp
struct MyState { uint32_t keyHash; int32_t threshold; };

bool Initialize(void* self, const void* params) {
    auto* s = reinterpret_cast<MyState*>(static_cast<uint8_t*>(self) + 0xA8);
    char v[64]{};
    if (!GetStringArg(params, "PropertyName", v, sizeof(v))) return false;
    s->keyHash = api->MakeHash(v);
    if (!GetStringArg(params, "PropertyMinimum", v, sizeof(v))) return false;
    s->threshold = atoi(v);
    return true;
}

int Evaluate(void* self) { /* 读游戏数据，返回 0/1 */ }
```

2. 一条 desc + 一行注册：

```cpp
const RequirementDesc kMine{ sizeof(RequirementDesc), "REQUIREMENT_MY_THING",
    sizeof(MyState), 0, &Initialize, &Evaluate, nullptr };

void MyInit(HookAPI* api) { api->RegisterRequirement(&kMine); }
```

3. `OnLoad` 里调 `MyInit(api)`（`dllmain.cpp`）。
4. SQL 三张表：`Types(KIND_REQUIREMENT)` / `Requirements` / `RequirementArguments`，再按需进 `RequirementSets`。
5. 数据变化要刷新时自己挂 hook，在 hook 里调 `SimpleRequirement::Invalidate`（RVA `0x95C140`，
   引擎自带的「重新 Test + SetState + 需要时广播」原语），别手写 Test+SetState。

硬约束：

- **只能在 OnLoad 里注册**（`RequirementLibrary` 是一次性哈希快照）。
- 私有数据只从 `+0xA8` 起，长度如实写进 `objectSize`；不要碰基类字段。
- `Initialize` 是第一次 `Evaluate` **之前**唯一的初始化机会（引擎在 Initialize 里紧跟着 Test）。
- `params` 出了 `Initialize` 就失效，参数必须当场抄进私有区。

---

## 十一、这套方案没做什么

- **刷新（Invalidate）没有下沉**：数据变化事件是业务侧的（属性 Dispatch、SetRouteType、地形变化），
  Loader 不该猜。若以后嫌每个插件都自己维护「实例弱引用表」麻烦，可以在 Loader 里加
  按 `typeName` 的实例列表 + `InvalidateAll(typeName)`，插件只在 hook 里调一行。
- **同进程重复加载未专门处理**：现在靠「同名幂等 + 查重」兜住，但 `ResetForReload` 之后重新注册
  会在引擎注册表里留下旧工厂（同名会被查重挡住，行为正确但不干净）。
- ~~两个老模块还没迁移~~ —— **2026-11-19 已迁移完毕**，见 §十三。
- **上限是硬编码**：`objectSize` ≤ 64KB、`typeName` ≤ 95 字节，超了直接拒绝并记日志。

---

## 十二、文件清单

| 仓库 | 文件 | 说明 |
|---|---|---|
| Loader | `DllLoaderRuntime/RequirementRegistry.h` | 对外契约（Register / IsTypeRegistered / ResetForReload） |
| Loader | `DllLoaderRuntime/RequirementRegistry.cpp` | 机制层实现 |
| Loader | `common/HookAPI.h` | `RequirementDesc` + 一个 `kGameCore` 入口（RegisterRequirement） |
| Loader | `DllLoaderRuntime/HookLoaderApi.cpp` | ABI 入口、表尾追加、偏移断言 |
| Loader | `common/LoaderVersion.h` | 1.5.0 |
| Loader | `DllLoaderRuntime/PluginRegistry.cpp` | 换局时 `ResetForReload` |
| Mods | `dll/NewFeature/Requirement/SmokeRequirement.{h,cpp}` | 声明层参考实现 |
| Mods | `dll/NewFeature/Requirement/PlayerPropertyMatches.{h,cpp}` | 已迁移（154 行） |
| Mods | `dll/NewFeature/Requirement/PlotRouteTypeMatches.{h,cpp}` | 已迁移（159 行） |
| Mods | `dll/HookAPI.h` | 与 Loader 同一份（`diff` 校验） |
| Mods | `tools/test_requirement_smoke.py` | 离线自检：9 条符号双向对账、双副本一致性、SQL、日志断言 |

> 目录：两个插件的 `APIExtension` / `GameplayExtension` 已合并为 `NewFeature/`，
> 下分 `LuaAPI/`、`Requirement/`、`Effect/` 三个子目录（2026-11-19）。
| Mods | `docs/HANDOFF_RequirementTemplate.md` | 引擎侧逆向事实（§3 槽位、§九 踩坑、§11 落地记录） |
---

## 十三、两个老模块的迁移结果（2026-11-19）

`PlayerPropertyMatches` / `PlotRouteTypeMatches` 已从「借 donor 工厂 + detour 原生槽」的旧路
迁到 `RegisterRequirement`，业务逻辑一行没改，删掉的全是机制层：

| 模块 | 旧 | 新 | 削减 |
|---|---|---|---|
| `PlayerPropertyMatches.cpp` | 1114 | 154 | −86% |
| `PlotRouteTypeMatches.cpp` | 973 | 159 | −84% |
| `SmokeRequirement.cpp` | 93 | 110 | （参考实现，补了注释） |
| **合计** | **2087** | **423** | **−80%** |

删掉的是每个模块各写一遍的：`SymbolSpec` + `ResolveSpec`、`WeakRequirementRef` 注册表
（`PruneExpired` / `TryLock` / `Track` / `Release` / `Snapshot` / `Clear`）、
`FindFactoryObjectByTypeName`、`BuildVtable` / `PushFactory`、`GetDefinitionTypeHash`、
`ArgumentProcessor` 拼装、以及两处 `InstallHook` 的 detour 分发。

### 迁移后的形状

```cpp
struct RouteState { int32_t routeIndex; };          // 私有数据从 +0xA8 起

bool Initialize(void* self, const void* params) {
    std::string routeType;
    static_cast<const RequirementParameters*>(params)->GetString("RouteType", routeType);
    StateOf(self)->routeIndex = RouteTypeIndexFromName(routeType.c_str());
    return true;
}

int Evaluate(void* self) {
    // QI subject 上下文 → Plot → +0x47 的 route 字节 → 比对
    return actual == StateOf(self)->routeIndex ? 0 : 1;
}

const RequirementDesc kPlotRoute{ sizeof(RequirementDesc),
    "REQUIREMENT_PLOT_ROUTE_TYPE_MATCHES", sizeof(RouteState), 0,
    &Initialize, &Evaluate, nullptr };
```

### 顺带解决的三个老问题

1. **状态编码不统一**：旧 `PlotRouteTypeMatches` 的 `TestPlot` 返回 2/3（反向编码），
   还要靠 `NormalizeRequirementStateFromTestPlot` 在另一个 detour 里转成 0/1。
   新模板统一按「0 = Met」直写，取反交给引擎按 def 的 `IsInverse` 做。
2. **同址 detour 叠加**：两个模块原先各自 hook `PlotRequirement::Test`，靠 `IsCustomRequirement`
   按 definition hash 分流，链式顺序敏感。新模板不装任何 detour —— 实例虚表的 `[21]/[22]`
   直接落地。
3. **Create 期窗口**：旧代码用 `PendingRouteIndexScope` / `g_pendingRouteIndex` 补
   「Create 返回后、侧表写入前」的窗口，因为原生 `Test` 在 `Initialize` 里就已经跑了一次。
   新模板的 `Initialize`（槽 21）在第一次 `Evaluate` 之前调用，侧表必然已就位，窗口消失。

### 参数读取改用 SDK

两个模块都不再拼 `ArgumentProcessor` 栈对象，改用
`GameEffects::RequirementParameters::GetString(name, out)`：

- 内部经 `IRequirementDefinition::GetArguments()` 取参数表，遍历 `ArgumentDefinition`，
- **只读拷贝** `ArgumentDefinition::value`，不构造引擎 `std::string`、不碰 GameCore 堆，
  所以不存在「跨 CRT 释放」的问题。

### 刷新（未下沉，仍由插件负责）

新模板不装 detour，但**数据变化后的刷新仍然需要插件主动触发**：

- `PlayerPropertyMatches`：玩家属性 Dispatch / Lua `SetProperty` 之后调 `Invalidate()`。
- `PlotRouteTypeMatches`：`SetRouteType` 之后调 `Invalidate()`。

这一步目前还没接回去（迁移只做了「注册 + 求值」），属于下一步：要么在插件里按 typeName
维护实例弱引用表，要么在 Loader 里加 `InvalidateAll(typeName)`（见 §十一 第一条）。
