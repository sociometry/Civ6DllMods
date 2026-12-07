# 交接文档：Effect 通用模板 + IDA 类型写入未完成项

> 生成时间：2026-11-05 23:15
> 工作目录：`E:\WorkSpace\Civ6\Civ6DllMods`
> 本文档供新对话接手，读完即可继续，无需回溯上文。
>
> **后续文档**：Requirement 侧的架构与模板见
> [HANDOFF_RequirementTemplate.md](HANDOFF_RequirementTemplate.md)。
> 本文档 §一 里记录的 IDA 基址（`0x13ee20000` 之外的历史构建）与
> `instance_id` 均已过期，以新文档为准。

---

## 一、当前 IDA 实例

**instance_id 每次重启 IDA 都会变**，不要沿用旧值。开工第一步：

```
mcp__ida__instance_list({})
```

截至本文档生成时为 `ida-39740`，但**大概率已经失效**。

| 项 | 值 |
|---|---|
| 目标 | `GameCore_XP2_FinalRelease.dll` |
| base_addr | `0x13ee20000`（恒定，用于 RVA ↔ VA 换算） |
| 换算 | `VA = 0x13ee20000 + RVA` |

`tools/rva_to_symbol.exe -gamecore <RVA>` 可反查符号（一次只传一个 RVA，多个会输出巨型 dump 把上下文冲掉）。

---

## 二、任务背景（已完成的 C++ 部分）

在 `recipes/GameCore/Civ6BasePlugin_GameCore/dll/GameplayExtension/TriggerEventEffect/` 下实现了一个**不依赖 donor 结构**的自建 Effect 通用模板 `EFFECT_TRIGGER_EVENT_BY_ID`。

### 已实证的引擎契约（这是整套方案的地基）

`DynamicModifier::ApplyEffect`（RVA `0x764D60`）对 effect 只有一处调用：

```asm
13f764e3e  mov  rcx, [rbp+1B8h]      ; DynamicModifier+0x1B8 = IModifierEffect*
13f764e45  mov  rdx, r14             ; &shared_ptr<IModifierObject>  ← subject
13f764e48  mov  r8d, [rbp+0E8h]      ; int run
13f764e4f  mov  rax, [rcx]
13f764e52  call qword ptr [rax+28h]  ; +0x28 → vtable[5]
13f764e55  test al, al               ; 返回 bool
```

**effect 虚表只有 3 个槽是硬契约**：`[0] Initialize` / `[5] Apply` / `[6] Remove`。
其余槽原版大量复用同一个空函数 `return_0`（RVA `0x8972D0`，`33 C0 C3`）。

### 工厂对象布局（已与引擎 `Register` 逐字节核对）

`Registry<IModifierEffectFactory>::Register`（RVA `0x8FDE40`）：

```asm
mov  ecx, 10h                  ; operator_new(16)
mov  [rdi], rax                ; +0x00 = vtable
call MakeHash
mov  [rdi+8], eax              ; +0x08 = typeHash
call GetTypes                  ; push_back
```

工厂虚表真实槽位：`[0]` deleting dtor、`[1]` `GetTypeId`、`[2]` `GetTypeName`、`[5]` `Create`、`[6]` `ValidateDefinition`。

### 已验证成功（2026-11-05 02:49 日志）

```
TriggerEventEffect resolves: return_0=0x149D872D0 opNew=0x149E80900 GetTypes=0x149E4B0C0 MakeHash=0x149AF6270
[TriggerEventEffect] vtable built: [-1]=0x149DCE020 (RTTI from donor) [0]=... [5]=... [6]=...
[TriggerEventEffect] registered EFFECT_TRIGGER_EVENT_BY_ID hash=0x3E369C82 factory=... count=774
TriggerEventEffect: EFFECT_TRIGGER_EVENT_BY_ID registration OK
```

**工厂注册、虚表构建、四个依赖解析全部通过。**

### 尚未验证

`Apply` 从未被调用。原因**不是代码问题**：测试 SQL 把 Modifier 挂在 `IMPROVEMENT_FARM`，而该局玩家农田数为 0，Modifier 根本没实例化。

---

## 三、任务：把反推的结构体写入 IDB —— ✅ 已完成（2026-11-06 02:10）

#### 14.3.1 写法约定（用户明确要求）

1. **用 `: 基类` 继承语法**，IDA 支持；不要把基类字段手工摊平。
2. **类型名写全限定 `XX::XX::XX`**，不写裸名，也不加 `class` / `struct` 前缀。
3. **不写匿名嵌套结构体**（会生成 `$26C2...` 这种哈希名）。
4. **不留测试类型**。

#### 14.3.2 ⚠️ MCP 手工 UDT 路径原先不支持继承（已修）

`declare_type` 有两条路径：body 里出现 `<` 走 `_build_udt_by_hand()`（绕开 C 解析器），
否则走 IDA 的 C 解析器。**C 解析器本来就支持继承**，但手工路径不支持，报错还很有误导性：
`_declare_manual_udt()` 把 header 用 `' '.join(head_parts[1:])` 拼成类型名，
`struct X : Y` 会变成类型名 `"X : Y"`，`set_named_type` 返回 **-3 (TERR_BAD_NAME)**。

已修两处（`api_types.py`）：

1. `_declare_manual_udt()`：从 header 剥离基类列表，按**独立冒号**切分。
   ⚠️ 必须跳过 `::` 作用域符，否则 `GameEffects::Modifiers::X` 会在第一个冒号处腰斩，
   生成一个名为 `GameEffects` 的垃圾类型（实际踩到过）。
2. `_build_udt_by_hand()`：新增 `base_names` 参数，用 `udm_t.set_baseclass(True)`
   把基类登记成**基类子对象**（不是普通字段），置于所有派生成员之前。

> **改完必须重载插件**：IDA 里按 `Ctrl+Alt+M`（插件 `run()` 会 `unload_package("ida_mcp")` 再导入）。
> **IDA 实际加载的是 `site-packages\ida_pro_mcp_enhanced\ida_mcp\`**，
> `%APPDATA%\Hex-Rays\IDA Pro\plugins\ida_mcp\` 只是副本，**两份都要同步**，否则改了不生效。
> 重载成功判据：`server_health` 的 `uptime_sec` 归零。

#### 14.3.3 写入顺序

必须先写依赖，再写结构体：

1. 6 个智能指针（`shared_ptr<...>` × 5 + `weak_ptr<...>`）
2. `enable_shared_from_this<...>`、`GameCore::Message::Handle`
3. `std::vector<...>`、`std::_Tree<...>`
4. 5 个 `FAutoVariable<...>` 实例化
5. `GameEffects::IModifierObject`（依赖第 2 步）
6. `GameEffects::Modifiers::DynamicModifier` / `DynamicModifier`（依赖以上全部）

#### 14.3.4 `GameEffects::IModifierObject` —— **24 字节**

```c
struct GameEffects::IModifierObject
{
  void * __vftable;
  std::enable_shared_from_this<class_GameEffects::IModifierObject> _SharedFromThis;
};
```

**两条独立证据：**
1. `DynamicModifierFactory::Create` 里 `_Do_enable` 的实参是 `lea rdx, [r14+8]`（`r14` = 对象指针），
   即 `enable_shared_from_this` 子对象在**对象 +0x8**。
2. 两个子类构造函数的自有成员都从 **+0x18** 开始：
   - `GameEffects::Modifiers::DynamicModifier`：`this[8]=0; this[16]=0` 后 `Handle(&this[24])` 起才是自己的
   - `GameEffects::Objects::ModifierObject`：同样 `this[8]=this[16]=0`，之后 `*(DWORD*)&this[24]=0`、`unordered_map(&this[80])`

⇒ 基类 = `8 (vftable) + 16 (shared_from_this)` = **24**。

#### 14.3.5 地基类型

```c
struct std::shared_ptr<class_GameEffects::IModifierObject>     { void * _Ptr; void * _Rep; };          // 16
struct std::shared_ptr<class_GameEffects::IModifierDefinition> { void * _Ptr; void * _Rep; };          // 16
struct std::shared_ptr<class_GameEffects::IModifierCollection> { void * _Ptr; void * _Rep; };          // 16
struct std::shared_ptr<class_GameEffects::IModifierEffect>     { void * _Ptr; void * _Rep; };          // 16
struct std::shared_ptr<class_GameEffects::IRequirementSet>     { void * _Ptr; void * _Rep; };          // 16
struct std::weak_ptr<class_GameEffects::IModifierObject>       { void * _Ptr; void * _Rep; };          // 16
struct std::enable_shared_from_this<class_GameEffects::IModifierObject> { std::weak_ptr<class_GameEffects::IModifierObject> _Wptr; };  // 16
struct GameCore::Message::Handle { void * _Subscription; void * _Pollable; };                           // 16
```

`Handle` 实证：ctor = `xor eax,eax; mov [rcx],rax; mov [rcx+8],rax; retn`。

#### 14.3.6 `FAutoVariable<T>` 头部是 **16 字节**，不是 24

`FAutoVariableBase` 标称 24 字节，但**实机 `FAutoVariable<T>` 只占 `vftable(8) + archive(8) + payload`**。
当基类用会整体多 8 字节。显式写头两字段：

```c
struct FAutoVariable<int,class_GameEffects::Modifiers::DynamicModifier>  { void * __vftable; void * _pArchive; int _value; int _pad; };                            // 24
struct FAutoVariable<bool,class_GameEffects::Modifiers::DynamicModifier> { void * __vftable; void * _pArchive; char _value; char _pad0; short _pad1; int _pad2; };  // 24
struct FAutoVariable<class_std::shared_ptr<class_GameEffects::IModifierObject>,class_GameEffects::Modifiers::DynamicModifier>
  { void * __vftable; void * _pArchive; std::shared_ptr<class_GameEffects::IModifierObject> _value; };                                                            // 32
```

> ⚠️ 手工路径里 `char _pad[3]` 会报 "Cannot declare array member ... through this path"，拆成多个标量即可。

#### 14.3.7 容器

```c
struct std::vector<class_std::shared_ptr<class_GameEffects::IModifierObject>,struct_GameEffects::Memory::Allocator<class_std::shared_ptr<class_GameEffects::IModifierObject> > >
  { void * _First; void * _Last; void * _End; };                       // 24

struct std::_Tree<class_std::_Tmap_traits<...TrackedSubject... > >
  { void * _Myhead; unsigned __int64 _Mysize; };                       // 16
```

#### 14.3.8 `GameEffects::Modifiers::DynamicModifier` —— **544 字节 / 20 成员**

> ⚠️ 旧交接文档写 560 是错的。`operator_new(560)` **含 16 字节 `_Ref_count_obj_alloc` 控制块**，
> 对象本体 `560-16=544`；`memset(v23+4, 0, 0x220)` 的 `0x220` 正是 544。

**写入原文（注意首行 `: GameEffects::IModifierObject`）：**

```c
struct GameEffects::Modifiers::DynamicModifier : GameEffects::IModifierObject
{
  GameCore::Message::Handle m_OwnerRequirementSetHandle;
  GameCore::Message::Handle m_RequirementSetStateHandle;
  GameCore::Message::Handle m_PlayerTurnHandle;
  FAutoArchive m_AutoArchive;
  FAutoVariable<int,class_GameEffects::Modifiers::DynamicModifier> m_id;
  FAutoVariable<bool,class_GameEffects::Modifiers::DynamicModifier> m_IsActivated;
  FAutoVariable<bool,class_GameEffects::Modifiers::DynamicModifier> m_WasActivated;
  FAutoVariable<bool,class_GameEffects::Modifiers::DynamicModifier> m_IsDisabled;
  FAutoVariable<class_std::shared_ptr<class_GameEffects::IModifierObject>,class_GameEffects::Modifiers::DynamicModifier> m_Owner;
  FAutoVariable<class_std::shared_ptr<class_GameEffects::IModifierDefinition>,class_GameEffects::Modifiers::DynamicModifier> m_Definition;
  FAutoVariable<std::vector<class_std::shared_ptr<class_GameEffects::IModifierObject>,struct_GameEffects::Memory::Allocator<class_std::shared_ptr<class_GameEffects::IModifierObject> > >,class_GameEffects::Modifiers::DynamicModifier> m_Subjects;
  void * m_pInstance;
  std::shared_ptr<class_GameEffects::IModifierCollection> m_Collection;
  std::shared_ptr<class_GameEffects::IModifierEffect> m_Effect;
  std::shared_ptr<class_GameEffects::IRequirementSet> m_OwnerRequirementSet;
  unsigned int m_unk1D8;
  std::string m_StateString;
  std::_Tree<class_std::_Tmap_traits<class_std::shared_ptr<class_GameEffects::IModifierObject>,class_GameEffects::Modifiers::TrackedSubject,class_GameEffects::Modifiers::DynamicModifierComparator,struct_GameEffects::Memory::Allocator<struct_std::pair<class_std::shared_ptr<class_GameEffects::IModifierObject> const ,class_GameEffects::Modifiers::TrackedSubject> >,0> > m_TrackedSubjects;
  GameCore::Message::Handle m_DesyncHandle;
};
```

再把首行换成 `struct DynamicModifier : GameEffects::IModifierObject` 写第二份（裸名也要）。

| 偏移 | 成员 | 类型 | 证据 |
|---|---|---|---|
| `0x000` | （基类） | `GameEffects::IModifierObject` (24B) | 见 §3.4 |
| `0x018` | `m_OwnerRequirementSetHandle` | `Message::Handle` | `Handle(&this[24])`；ctor 尾 `Unsubscribe` |
| `0x028` | `m_RequirementSetStateHandle` | `Message::Handle` | `Handle(&this[40])` |
| `0x038` | `m_PlayerTurnHandle` | `Message::Handle` | `Handle(&this[56])` |
| `0x048` | `m_AutoArchive` | `FAutoArchive` (144B) | `GetAutoArchive()`=`lea rax,[rcx+48h]` |
| `0x0D8` | `m_id` | `FAutoVariable<int>` | 名字串 `"m_id"` |
| `0x0F0` | `m_IsActivated` | `FAutoVariable<bool>` | `IsActivated()`=`movzx [rcx+100h]` |
| `0x108` | `m_WasActivated` | `FAutoVariable<bool>` | `WasActivated()`=`movzx [rcx+118h]` |
| `0x120` | `m_IsDisabled` | `FAutoVariable<bool>` | Activate 读 `this+304` |
| `0x138` | `m_Owner` | `FAutoVariable<shared_ptr<IModifierObject>>` | `GetOwner()`=`lea rax,[rcx+148h]` |
| `0x158` | `m_Definition` | `FAutoVariable<shared_ptr<IModifierDefinition>>` | `GetDefinition()`=`lea rax,[rcx+168h]` |
| `0x178` | `m_Subjects` | `FAutoVariable<vector<...>>` (40B) | ctor `this[376..408]` |
| `0x1A0` | `m_pInstance` | `void *` | ctor `this[416]` |
| `0x1A8` | `m_Collection` | `shared_ptr<IModifierCollection>` | `_Reset0(&this[424])` |
| `0x1B8` | `m_Effect` | `shared_ptr<IModifierEffect>` | `_Reset0(&this[440])`；**ApplyEffect 唯一入口** |
| `0x1C8` | `m_OwnerRequirementSet` | `shared_ptr<IRequirementSet>` | `GetOwnerRequirementSet()`=`lea rax,[rcx+1C8h]` |
| `0x1D8` | `m_unk1D8` | `uint32` | ctor `this[472]=0`；语义未明 |
| `0x1E0` | `m_StateString` | `std::string` (32B) | ctor `this[480]=0; this[504]=15` |
| `0x200` | `m_TrackedSubjects` | `std::_Tree<...>` (16B) | `this[512]=new(120)`；dtor `_Erase((_Tree*)this+64)` |
| `0x210` | `m_DesyncHandle` | `Message::Handle` | `Handle(&this[528])`；dtor **第一个** `Unsubscribe` |

> **反编译里的 `this[N]` 是指针下标，不是字节偏移。** `this[48]` = `0x180`。

#### 14.3.9 验证

```
GameEffects::IModifierObject              size= 24  n= 2
GameEffects::Modifiers::DynamicModifier   size=544  n=20   (0x0 = 基类, 24 字节)
DynamicModifier                           size=544  n=20
```

20 个偏移全部对上；反编译读出语义：

```c
value = this->m_id._value;
v7 = (*(...)(*(_QWORD *)this->m_Definition._value._Ptr + 8LL))(this->m_Definition._value._Ptr);
if ( this->m_IsDisabled._value == 0 )
v9 = *(GameEffects::ModifierSystem **)this->m_pInstance;
```

```
ApplyEffect  this->命名=16  this[N]=0
Activate     this->命名=30  this[N]=0
Deactivate   this->命名=13  this[N]=0
```

类型库无任何探测类型残留。

#### 14.3.10 未还原

- `0x1D8` `m_unk1D8`：ctor 清零 / dtor 读取，语义不明，保留 `uint32`。
- `m_TrackedSubjects` 只建模 `_Tree` 头部，节点内容（`TrackedSubject`）未展开。
- 三个 Handle 的具体订阅目标按位置语义命名，精确目标需跟 `SubscribeToDesyncCallbacks` 确认。

---

## 四、另一条待办（与本任务独立）

**把测试 Modifier 挂载点从 `IMPROVEMENT_FARM` 改成 Leader Trait**，否则 `Apply` 永远不触发。

现文件：`E:\Sumcam\Documents\My Games\Sid Meier's Civilization VI\Mods\FourRing\Data\TriggerEventEffect.sql`

最后一行需要从：

```sql
INSERT OR IGNORE INTO ImprovementModifiers (ImprovementType, ModifierId)
VALUES ('IMPROVEMENT_FARM', 'MODIFIER_TEST_TRIGGER_EVENT_INSTANCE');
```

改成挂 `TRAIT_LEADER_MAJOR_CIV`（走 `TraitModifiers` 表），开局即触发，不依赖玩家造农田。

数据库已验证数据本身正确（`Cache/DebugGameplay.sqlite` 里三张表都有行），纯粹是挂载点选得不合适。

---

## 五、本次会话已交付的代码（勿重复做）

| 文件 | 状态 |
|---|---|
| `dll/GameplayExtension/TriggerEventEffect/TriggerEventEffect.{h,cpp}` | ✅ 编译通过、注册成功 |
| `dll/GameplayExtension/TriggerEventEffect/README.md` | ✅ 含取证与验收步骤 |
| `dll/dllmain.cpp` / `.vcxproj` / `.filters` | ✅ 已接线 |
| `FourRing/Data/TriggerEventEffect.sql` | ✅ 已写入，挂载点待改 |
| `FourRing/Scripts/TriggerEventEffectTest.lua` | ✅ 已写入 |
| `FourRing/FourRing.modinfo` | ✅ 已注册两文件 |

**已提交的 commit**：`62b21b1` —— 只含 `BugFix/PeaceOnElimination`，不含 TriggerEventEffect（后者仍在工作区未提交）。

部署位置：`FourRing/Binaries/Win64/Plugins/GameCore/Civ6BasePlugin_GameCore.dll`

---

## 六、已知的两个技术隐患（代码里未修）

1. **控制块 vtable 靠字节扫描定位**：现实现扫 donor `Create` 前 `0x100` 字节取第一个 `48 8D 05 disp32`，无校验。更稳的做法是按符号名解析 `??_7?$_Ref_count_obj_alloc@VAdjustUnitProperty@...@@6B@`（符号存在）。
2. **工厂 `[6] ValidateDefinition` 沿用 donor**：可能内部校验 definition 类型 id。应同样覆盖。

---

## 七、踩过的工具坑（省时间用）

| 坑 | 规避 |
|---|---|
| `type_inspect` 参数是 `queries: [{name: "..."}]`，不是字符串数组 | 用对象数组 |
| `rva_to_symbol` 多 RVA 一起传会输出巨型 dump 冲爆上下文 | **一次只传一个** |
| `get_bytes` 有时只在 `content[0].text` 里有数据 | 解析要防御性写 |
| 反编译里的 `this[N]` 是**指针下标**，不是字节偏移 | 一律 `N * 8` 换算；本文件旧表就栽在这 |
| `operator_new(560)` 不等于对象大小 | 减 16 字节 `_Ref_count_obj_alloc` 控制块；用同时出现的 `memset(...,0,N)` 交叉验证 |
| IDA 类型库里 `std::` 会被存成 `class_std::` | 拿不准时先用 `type_query` 取**精确名字**，不要手拼 |
| `declare_type` 写含 `<>` 的成员/类型名**会卡死 IDA**（曾把工具挂到超时） | 先用小 `struct` 试一条；卡死后 IDA 大约几分钟才恢复，别连续重试 |
| 类型名带 `::` 时 `set_named_type` 作用域敏感 | 写 PDB 名必须带完整限定，否则会覆盖到同名的另一个类 |
| 换行写进 `chr(10)` 拼接的工具 / 反编译输出里含 `\n` | 解析前先 `JSON.parse`，别对字符串做 `split` 假设 |
| 改 MCP 插件源码后不生效 | IDA 实际加载 `site-packages\ida_pro_mcp_enhanced\ida_mcp\`，`%APPDATA%\Hex-Rays\IDA Pro\plugins\ida_mcp\` **只是副本**，两份都要同步 |
| 判断插件是否真重载 | 看 `server_health` 的 `uptime_sec` 归零；看 instance_id 变化不可靠（它本来就会变） |
| 给已有空壳类型补布局时，派生成员别按偏移硬填基类区 | 基类要用 `udm_t.set_baseclass(True)` 登记成基类子对象并排在派生成员前，否则算出的大小对不上 |
---

## 八、Effect 注册表机制（2026-11-08 调研，含对前文一条错误结论的更正）

### 8.1 ⚠️ 更正：前文「跨局悬空指针」的推演是错的

早前分析里写过：

> registry 是进程内静态、无注销路径，跨模块代码指针会悬空 → 所以不能给插件开注册接口

**这条作废，两个前提都不成立。**

#### 前提一错：它不是进程级，是**映像级**

| 项 | 值 |
|---|---|
| 静态 vector `ms_types` | VA `0x13F9B05F8` → RVA `0xB905F8` |
| 所在段 | **`.data`**（`0x13F980000`..`0x13F9B1000`） |
| 属于 | **GameCore DLL 自己的映像** |

`docs/PLUGIN_GUIDE.md` 第 248 行：

> 当退回主菜单或重载对局时，**整个 GameCore 模块及其内存空间会被游戏引擎完全释放回收**，
> 下一局会重新加载全新的官方映像。

**registry 和插件 DLL 一起消失、一起重建。** 不存在「上一局残留指针传给下一局」的问题。

#### 前提二错：有析构路径，且是干净的

`GetTypes` 的 `atexit` 析构器（RVA `0x7C6230`）：

```asm
13f7d6270  mov rcx,[rbx]                              ; 遍历 vector
13f7d6280  call qword ptr [rax]                       ; 每个 unique_ptr → vtable[0] deleting dtor
13f7d62aa  call allocator<...>::deallocate            ; 释放 vector 本体
13f7d62bc  movdqu xmmword ptr cs:stru_13F9B05F8, xmm0 ; 清零 begin/end
13f7d62c4  mov cs:qword_13F9B0608, 0                  ; 清零 capacity
```

**两套分配器各管各的，互不冲突**：

| 对象 | 分配 | 释放 |
|---|---|---|
| vector 本体（存 `unique_ptr`，每项 8 字节） | `std::allocator` | `allocator::deallocate` |
| 工厂对象（16 字节） | `operator_new` = `aligned_malloc(n,16)` | `_aligned_free`（经 deleting dtor） |

### 8.2 注册表只有**加载期一个写入窗口**

对 `Registry<IModifierEffectFactory>::GetTypes` 的全部 xref 排查，**无一例外**都是
`Register<T>` 的实例化：

```
0x13ee24770  RVA 0x4770   ??__EautoregActivateVolcanoes@@YAXXZ    ← DLL 加载时跑一次
```

每个 effect 对应一个 `??__Eautoreg<Effect>` 静态初始化器。**没有运行时的增删入口。**

> ⚠️ 推论：任何自定义 effect 的注册都必须赶在 GameCore 静态初始化**全部完成之后**、且在任何
> `DynamicModifierFactory::Create` 调用**之前**。插件 `OnLoad` 满足前者，但要确认它晚于
> 所有 `__Eautoreg*`。

### 8.3 查不到工厂时**不会崩**

`DynamicModifierFactory::Create`（RVA `0x76B860`）：

```asm
13f76ba04  cmp [r14+18h], r15      ; 效果工厂指针（DynamicModifierFactory+0x18）
13f76ba08  jz  loc_13F76BBA1       ; 为 NULL 就跳走
...
13f76bba1  mov [rsi], r15          ; 返回空 shared_ptr
13f76bba4  mov [rsi+8], r15
```

**SQL 里引用了不存在的 `EFFECT_*` 时，游戏静默失败而不是崩溃** —— 注册问题可诊断、可接受。

### 8.4 两个容易混淆的 `+0x18` / `+0x1B8`

| 结构 | 偏移 | 内容 |
|---|---|---|
| `DynamicModifierFactory`（**创建器**） | `+0x18` | `IModifierEffectFactory*` |
| `DynamicModifier`（**实例**，544 字节；`operator_new` 分配 560 = 16 控制块 + 544） | `+0x1B8` | `IModifierEffect*`（**裸指针**，见 §8.7b） |

两者不是一回事，早前笔记一度混用。

### 8.5 修正后的「进 loader」结论

**结论不变，但理由要换。** 原来那条「防悬空指针」作废，真正成立的理由：

| 理由 | 强度 |
|---|---|
| 只有加载期一个写入窗口，时机敏感，集中实现更可靠 | 强 |
| 每局 GameCore 重建 → 每个插件都要重解析 4 个符号 + AOB 兜底 | 中 |
| 控制块 vtable 靠字节扫描的隐患只需在 loader 修一次 | 中 |
| 插件侧零 C++ 成本，只写 SQL | 强 |

**新增硬约束**：loader 内建 effect 的注册时机必须晚于 GameCore 全部 `__Eautoreg*`，
且早于任何 `Create`。这个顺序**尚未验证**。

### 8.6 本轮未查清

1. `__Eautoreg*` 的完整列表没枚举出来（`entity_query` 对 `??__E` 前缀匹配失效）。
2. `xrefs_to` 的 `limit` 语义有坑：同一查询分别返回 100 / 100 / 10 条（**MCP 工具行为问题，非 IDB**）。
3. 多插件并发 `push_back` 扩容的线程安全未验证（实际是单线程加载期，风险低）。
### 8.7 进一步取证（同日补）

#### (a) 注册表 vector 扩容是**安全的**，我模板里「满了就放弃」是多余的保守

`Register<T>` 满容量时走：

```asm
13f71de85  cmp [rax+8], rcx        ; end == capacity ?
13f71de89  jnz short loc_13F71DE98
13f71de8b  mov edx, 1              ; 至少再要 1 个
13f71de93  call vector::_Reserve
```

`_Reserve`（RVA `0x128F50`）的扩容公式：

```c
v8 = capacity; v9 = 0;
if (0x1FFFFFFFFFFFFFFF - (v8 >> 1) >= v8) v9 = v8 + (v8 >> 1);   // 1.5x
if (v9 >= v7) v7 = v9;
_Reallocate(this, v7);
```

**结论**：引擎自己会按 1.5 倍扩容。我模板里 `if (types->end == types->capacity) return false;`
是**不必要的失败路径** —— 应该在满时直接调 `_Reserve`，或干脆不检查（容量满的概率极低，
但一旦满了就是静默不注册）。**这是一个应修的缺陷。**

#### (b) 效果对象所有权：`DynamicModifier+0x1B8` 是**裸指针**，不是 shared_ptr

| 证据 | 内容 |
|---|---|
| `ApplyEffect` | 只有 `mov rcx,[rbp+1B8h]` 两次读，**无 refcount 操作** |
| `RemoveEffect` | 只有 `mov rcx,[rdi+1B8h]` 两次读，**无 refcount 操作** |
| 全库 `mov [reg+1B8h], r64` 搜索 | 命中的 7 处全部是**其它类**的同偏移，无一处属于 DynamicModifier |
| `DynamicModifier` ctor | 5 参数里有 `shared_ptr<IModifierEffect> const&`，但 ctor 体内**找不到任何 +0x1B8 写入** |

**推论**：effect 对象的 `shared_ptr` 在 ctor 参数里传入，被**取裸指针存进 +0x1B8**，
真正的所有权挂在别处（很可能是 `DynamicModifierFactory` 自己或 `ModifierSystem` 的容器）。

> ⚠️ 未验证：ctor 反编译输出被 IDA「local variable allocation has failed」破坏，
> 我没有找到确切的赋值语句。上面是从「5 参数签名 + 全库无写入 + 读取处无 refcount」三条推出来的。

#### (c) `DynamicModifier` 大小：**544 是对象，560 是分配量**

```asm
13f76ba9f  mov ecx, 230h        ; operator_new(560)
13f76bad3  mov r8d, 220h        ; memset(r14, 0, 544)
```

16 字节控制块 + 544 字节对象 = 560。**前文 8.4 表格里写 560 字节对象是错的**，已更正。

#### (d) 控制块 vtable 的真名（hazard #1 的根因）

我模板里那句「扫 donor `Create` 前 0x100 字节取第一个 `lea`」实际取到的是：

```
0x13f8baa08  ??_7?$_Ref_count_obj_alloc@VAlly@Requirements@GameEffects@@U?$Allocator@...@@6B@
```

**这是 `Ally` 的控制块 vtable，不是 `AdjustUnitProperty` 的。**

为什么会这样：`EffectFactory<AdjustUnitProperty>::Create` 里第一个 `lea rax, [rip+...]` 指向的正是
`_Ref_count_obj_alloc<Ally>` 的 vtable —— 这是 **ICF（相同 COMDAT 折叠）** 的结果：
所有 `_Ref_count_obj_alloc<T>` 的 vtable 内容完全相同（`return_0` / `_Delete_this` / `_G` / `return_0_0`），
链接器把它们合并了，符号名只是随便留下的一个。

**所以「扫描取第一个 lea」在功能上是正确的**，只是符号名看起来不对。我早前担心它是「未校验的隐患」，
现在看来**风险比想象的低**，但仍建议改成按符号名解析，避免依赖指令排布。

补充证据：`0x13f8baa08` 的 RVA `0xAA8A08` 在 `rva_to_symbol` 里「not found」——
**折叠后的 vtable 没有独立符号**，只能靠字节扫描或按 `EffectFactory<T>` 的 `Create` 定位。

#### (e) 「查不到 effect 工厂」确实静默失败，不崩

`DynamicModifierFactory::Create` 里效果工厂为空时的路径：

```asm
13f76ba04  cmp [r14+18h], r15      ; 工厂指针为空？
13f76ba08  jz  loc_13F76BBA1       ; 直接跳去返回空 shared_ptr
```

已实证。这意味着**测试里的失败会被安静吞掉**，验收时必须以日志为准，不能以「没崩」当成功。
---

## 九、端到端验收：通过（2026-11-08 22:09）

### 9.1 证据

```
[22:00:52] [TriggerEventEffect] RegisterGameEvent(TEST_TRIGGER_EVENT) -> ok
[22:09:15] [TriggerEventEffect] Initialize self=0000000215045690 params=... target=0
[22:09:15] [TriggerEventEffect] Apply #1 self=0000000215045690 subject=00000000710192B0 run=833 target=0 event=delivered
```

Lua 侧：

```
TriggerEventTest: *** 收到 TEST_TRIGGER_EVENT（C++ 已能投递事件！）
```

`event=delivered` 1 次，`event=FAILED` 0 次。

### 9.2 这套模板至此被证实的部分

| 反推结论 | 验证方式 | 结果 |
|---|---|---|
| effect 虚表只需 `[0][5][6]` | 引擎真的调到 `Initialize` / `Apply` | ✅ |
| 工厂对象 16 字节 `{vtable, hash}` | `Register` 后能被 `Create` 找回 | ✅ |
| 工厂虚表 `[1]` 必须是 `GetTypeId` | 无它则哈希不匹配 | ✅ |
| 控制块 16 字节 + 自定义对象 | `shared_ptr` 正常传递与析构 | ✅ |
| `Apply` 第 2 参是 `&shared_ptr` 不是裸指针 | `memcpy(&subject, p, 8)` 取到合理指针 `subject=00000000710192B0` | ✅ |
| `run` 来自 `DynamicModifier+0xE8` | 日志里递增（833 → 836） | ✅ |

### 9.3 投递方式的重要修正

**早期设计（作废）**：自己解析 `Lua::Utility::SendLuaEvent` @ RVA `0x1C46780`，
自己构造 `IScriptSystemArgs`，自己取 `ms_pkScriptSystem`。

**实际采用**：Loader 已内建 `RegisterGameEvent` / `TriggerGameEvent`（`HookAPI.h` 第 366 / 373 行，`kGameCore` 域），
由 Loader 负责取活跃 `lua_State`、GameCore 锁协议、SEH 与 C++ 异常截获。

> 自己动手不仅繁琐，而且**在持锁状态下重入 Lua 可能自死锁** —— Loader 文档第 370 行明确写了这个风险
> 并说明它会拒绝执行。这是原方案不该做的直接理由。

### 9.4 仍未完成

1. **参数解析**：`EventName` / `Target` 还没从 SQL 的 `ModifierArguments` 读，事件名写死 `TEST_TRIGGER_EVENT`。
   需要接 `ArgumentProcessor`（参考 `CustomRequirement/PlotRouteTypeMatches.cpp` L575-633 的 `GetStringValue`）。
2. **`$iPlayer$` / `$iX$` / `$iY$` 变量展开**：未做。
3. **容量满时无法扩容**：见 §8.7a，只加了日志。
4. **`Apply` 返回值语义变更**：现在返回投递结果而非恒 `true`，需确认引擎侧是否因此记错误日志。
---

## 十、把通用 Effect 上移进 Loader —— 实施计划

> 状态：**已调研完毕，尚未动工**。本文档记录方案与依据，供实施时对照。

### 10.1 为什么要上移（修正后的理由）

早前写的「防跨模块悬空指针」**是错的**（见 §8.1 更正）。真正站得住的理由：

| 理由 | 依据 |
|---|---|
| 注册窗口只有一个（加载期），时机敏感，集中实现比每个插件各自处理更可靠 | §8.2 |
| 每局 GameCore 重建，每个插件都要重新解析 4 个符号 + AOB 兜底 | 实测日志 |
| 控制块 vtable 等隐患只需在 loader 修一次 | §8.7d |
| 插件侧零 C++ 成本，只写 SQL | 设计目标 |

### 10.2 Loader 仓库位置与关键文件

| 项 | 路径 |
|---|---|
| 仓库 | `E:\WorkSpace\Civ6\Civ6DllLoader` |
| ABI 头文件 | `common/HookAPI.h`（与插件侧副本 **MD5 必须一致**，当前 `a1697b2f...`） |
| 入口清单 | `common/HookAPI.h` 的 `HOOK_API_LIST` 宏，现有 **80** 项 |
| 表组装根 | `DllLoaderRuntime/HookLoaderApi.cpp` 的 `g_hookApi`（**位置初始化**） |
| 脚本/Lua/GameEvent 实现 | `DllLoaderRuntime/ScriptBridge.cpp`（`RegisterGameEventImpl` / `TriggerGameEventImpl` 在此） |
| 取址实现 | `DllLoaderRuntime/AddressResolve.cpp` |
| 阶段 B 入口 | `LoaderHooks.cpp:317` → `InitializeGameCorePhase()` |
| 插件加载 | `PluginRegistry.cpp:815` `LoadPluginsOf(GameCore)` |

### 10.3 必须遵守的扩展规则（`docs/ARCHITECTURE.md` §10.2）

1. 在 `HOOK_API_LIST` **末尾**追加 `X(entryName, returnType, params, category)`；
2. **不要动已有行的顺序**（`g_hookApi` 是位置初始化），**不要改 `apiVersion`**；
3. `g_hookApi` 位置初始化表里**按清单顺序**补上新项地址；
4. `category` 填 `kGameCore` 时，实现里要调 `RequireGameCoreOwner` 做运行期兜底；
5. `*Impl` 不能是 `static`（表里取的是它们的地址）；
6. 漏填的表现：`VerifyHookApiTableProtection` 启动时空项扫描报警，插件侧 `Query` 返回 `nullptr`。

> 两条 `static_assert`（`sizeof` + 末字段 `LuaNext` 偏移）会挡住「加了清单项却没补初始化」。

### 10.4 建议的新增入口

```c
// 在 HOOK_API_LIST 末尾追加（承上，LuaNext 是当前最后一项）
X(RegisterBuiltinEffects, bool, (void), kGameCore)
```

**为什么不是「插件注册任意 effect」**：§8.2 证明 registry 只在加载期被写，
而且 `Create` 时如果工厂缺失会静默返回空 —— 这不是错误处理问题，而是**设计上应当由
loader 自持实现**：插件只写 SQL，C++ 一行不碰。

### 10.5 注册时机（**这是最大的风险点**）

**当前掌握的事实**：

```
LoaderHooks.cpp:317   InitializeGameCorePhase()   ← AttachGameCore + ScriptBridge 就绪
LoaderHooks.cpp:319   LoadPluginsOf(GameCore)      ← 各插件 OnLoad 在这里
```

**未知**：

- GameCore 的 `__Eautoreg*` 静态初始化器（每个 effect 一个）何时跑完？
  它们在 `DllMain(DLL_PROCESS_ATTACH)` / CRT 初始化阶段执行，**理论上早于 `LoadDLL` 返回**。
- 但**没有实测**。若 `RegisterBuiltinEffects` 在 `__Eautoreg*` 之前跑，
  后续 `__Eautoreg*` 会往 vector 追加，我们的项仍在，只是顺序不同 —— **大概率无害**。

**建议**：把调用放在 `LoadPluginsOf` **之前**、`InitializeGameCorePhase` 成功之后：

```cpp
if (LoaderCore::InitializeGameCorePhase()) {
    EffectRegistry::RegisterBuiltin();            // 新增，在插件加载之前
    LoaderCore::LoadPluginsOf(PluginCategory::GameCore, candidates);
}
```

这样插件 `OnLoad` 里已经能用到这些 effect，且早于任何对局逻辑。

### 10.6 需要搬过去的依赖（从 `TriggerEventEffect.cpp` 原样照搬）

| 依赖 | RVA | 解析方式 | 备注 |
|---|---|---|---|
| `Registry<IModifierEffectFactory>::GetTypes` | `0x95B0C0` | demangled 名 + `ResolveByRvaEx` 兜底 | AOB 会命中 10 处，不可用 |
| `MakeHash` | `0x606270` | **Loader 已有原生实现** `MakeHashImpl`，直接复用，不解析 | §8.2 已确认逐位一致 |
| `operator_new` | `0x990900` | `aligned_malloc` 薄包装 | AOB `48 83 C1 0F BA 10 00 00 00 48 83 E1 F0 48 FF 25` |
| `return_0` | `0x8972D0` | 3 字节空桩 | |
| 效果对象 vtable 的 RTTI | — | 从 donor 虚表 `[-1]` 取 | 必须是 ICF 折叠后的那个 |
| `ArgumentDefinition` 列表 | — | **运行时虚表 `vt[9]`**，无需符号 | 见 §10.8 |

### 10.7 插件侧的 `TriggerEventEffect` 何去何从

| 方案 | 说明 |
|---|---|
| A | 直接删除，FourRing 只用 loader 的 —— 最干净，但失去实验能力 |
| B | 保留但默认关闭 —— 保留参考实现 |
| C | 两者并存 —— ⚠️ **不可行**：同一 `EFFECT_*` 注册两次，第二次被 `FindFactoryInRegistry` 跳过，行为取决于谁先跑 |

**建议 A**：删除插件侧实现，把完整代码作为参考留在文档里。

### 10.8 已经验证过的部分（可直接复制）

```cpp
auto* params = static_cast<int64_t*>(const_cast<void*>(paramsRaw));
void* definition = reinterpret_cast<void*>(params[1]);       // EffectParameters+8
auto** vt = *reinterpret_cast<void***>(definition);
auto* range = static_cast<ArgRange*>(
    reinterpret_cast<GetArgRangeFn>(vt[9])(definition));      // 唯一引擎调用
```

| 常量 | 值 | 证据 |
|---|---|---|
| `vt` 槽号 | **9**（`[rax+0x48]`） | 两个不同 effect 的 `Initialize` 序言一致 |
| `ArgumentDefinition` 步长 | **0xA0 = 160** | `add rbx,0A0h` + `_Reallocate` 的 x5<<5 |
| entry `name` 偏移 | **+0x00** | `[rbx+18h]` 容量判断 + memcmp |
| entry `value` 偏移 | **+0x20** | `lea rcx,[rbx+20h]` → `Parse` |
| `+0x40` 之后 | **未知** | 从未观察到访问，不要碰 |

### 10.9 实施步骤（建议顺序）

1. 把 `TriggerEventEffect.cpp` 的注册逻辑抽成独立函数，确认换名字也能跑；
2. `common/HookAPI.h` 末尾追加 `X(RegisterBuiltinEffects, bool, (void), kGameCore)`，
   **同步到 `Civ6DllMods` 副本**（MD5 必须一致）；
3. 新建 `DllLoaderRuntime/EffectRegistry.cpp/.h`，把实现搬过去，改名为内部函数；
4. `EffectRegistry::RegisterBuiltinImpl` 作为 HookAPI 实现；
5. `HookLoaderApi.cpp` 的 `g_hookApi` 末尾补一行地址；
6. `vcxproj` 添加 `EffectRegistry.cpp`；
7. `LoaderHooks.cpp:317` 之后、`LoadPluginsOf` 之前调用；
8. 编译、部署、进对局验证。

### 10.10 还没想清楚的

1. **注册时机 vs `__Eautoreg*`** —— 需实测确认顺序，或加「延迟到第一次 `Create` 前」的兜底；
2. **effect 名称由谁声明** —— loader 提供 effect，但 SQL 里必须有 `INSERT INTO Types ... KIND_EFFECT`。
   用的人自己写还是 loader 内置一份？内置要解决多 mod 重复插入；
3. **参数语义定稿** —— `EventName` / `Args` / `Target` 是我自己定的名字，
   上移前应定型，否则后来改会破坏已有 mod；
4. **`$iPlayer$` / `$iX$` / `$iY$` 仍未实现** —— 这是原始需求，但与上移正交，可并行。

### 10.11 跨版本维护成本（要诚实面对）

上移到 loader 意味着 **loader 要承担游戏内部结构的解析**，与它原本「游戏无关的注入框架」定位有张力：

- 每次游戏更新，`GetTypes` / `operator_new` / `return_0` 的 RVA 可能变（靠 `SymbolMatch` 兜底）；
- effect vtable 的 `[0][5][6]` 槽号若变，所有自定义 effect 全挂；
- `vt[9]` 槽号若变，参数解析全挂。

**缓解**：所有解析失败都走「记录日志 + 不注册」而不是崩溃 —— 这已是现在的实现方式，应保留。
---

## 十一、Effect / Definition 虚表语义取证（2026-11-09）

> 本节记录**推翻前文若干错误结论**的实证。凡与前文冲突，以本节为准。

### 11.1 ⚠️ 更正：`Remove` 会被调用，不是死代码

`DynamicModifier::RemoveEffect`（RVA `0x9741C0`）里有**两处** `effect->vtable[6]` 调用：

```asm
; 第一处 —— 配额内路径
13f794270  mov rcx, [rdi+1B8h]      ; m_Effect
13f794284  call qword ptr [rax+30h] ; vtable[6] = Remove
13f794287  test al, al
13f794289  jnz  0x13F7943EC         ; 成功即返回

; 第二处 —— 兜底/强制路径（RemovingEffect 日志之后）
13f79434d  mov rcx, [rdi+1B8h]
13f794361  call qword ptr [rax+30h] ; 同样是 vtable[6]
```

**两条分支都以调 `Remove` 结束。** 区别只在走哪条路径，不是"调不调"。

### 11.2 那个 `if` 是**叠加上限配额**，不是"支持移除"开关

```c
Ptr = this->m_Definition._value._Ptr;
if ( Ptr != nullptr && definition->vtable[8]() != 0 )   // GetSubjectStackLimit
{
    if ( GetModifierAffectedByCount(...) < definition->vtable[8]() )
    {   ... RemovingEffect 日志 ...
        if ( !effect->vtable[6](...) ) FailedToRemoveEffect(...);
    }
}
```

`definition->vtable[8]` 经反汇编确认为 **`GetSubjectStackLimit`**（RVA `0x956A30`）：

```asm
13f776a30  movzx eax, word ptr [rcx+9Ah]
13f776a37  retn
```

它的含义是"同一个 subject 上最多叠几层"，**不是开关**。

### 11.3 `SimpleModifierDefinition` 虚表（这是 **definition**，不是 effect）

vtable @ RVA `0xAA3F20`：

| 槽 | 偏移 | 函数 | 实现 |
|---|---|---|---|
| `[3]` | +0x18 | `IsPermanent` | `movzx eax,byte[rcx+3Ch]; and al,1` |
| `[4]` | +0x20 | `IsRunOnce` | |
| `[5]` | +0x28 | `IsNewOnly` | |
| `[6]` | +0x30 | `IsRepeatable` | |
| `[7]` | +0x38 | `GetOwnerStackLimit` | `[rcx+98h]` |
| `[8]` | +0x40 | `GetSubjectStackLimit` | `[rcx+9Ah]` |

> **注意区分两套虚表** —— `SimpleModifierDefinition`（SQL 定义的快照）和
> `IModifierEffect`（执行体）是无关的两个接口，槽位数字巧合而已。

### 11.4 Effect 虚表的实际布局

以 `AdjustUnitProperty`（vtable @ RVA `0xA9E440`）与 `ActivateVolcanoes`（@ RVA `0xA990B0`）为例，
**布局一致**（`[7]` 的取值可能不同，见 §12）：

| 槽 | 内容 | 说明 |
|---|---|---|
| `[0]` | `Initialize` | 工厂 `Create` 里**静态调用**，不走虚表 |
| `[1]`–`[4]` | `return_0` | 空桩 |
| `[5]` | `Apply` | 域无关入口（`UnitEffect`/`GameEffect` 转发器） |
| `[6]` | `Remove` | 域无关入口（同上） |
| `[7]` | **`return_1` / `return_0`** | 逐 effect 不同的 bool 常量桩。符号名不可信（见 §12），**语义待定** |
| `[8]` | `PushTextArguments` | |
| `[9]` | `GetMetaDataValue` | |
| `[12]` | `Apply`（域专用） | 真实实现 |
| `[13]` | `Remove`（域专用） | 真实实现 |

### 11.5 `UnitEffect::Apply/Remove` 是**转发器**

```c
// UnitEffect::Apply (RVA 0x8D7D40)
Ptr = a2->_Ptr;
v8  = guidUnitInterface;                  // 0x13f8ba578
v5  = Ptr->vtable[2](Ptr, &v8, 1);        // QI：要 Unit 接口
if (v5 && v5 != 8) {
    v6 = (**(...)(v5 - 8))(v5 - 8);       // 取出 Unit::Instance*
    return (*(...+ 96LL))(a1, v6);         // 转发到 effect 的 [12]
}
```

作用：把 `shared_ptr<IModifierObject>` 翻译成具体域对象（`Unit::Instance*` 等），
再交给域专用的 `[12]`/`[13]`。

`guidUnitInterface`（16 字节，RVA `0xA9A578`）：

```
5473dfb35400a54f9423324c7704da9f
```

### 11.6 `Remove` 是 `Apply` 的逆运算（对改状态的 effect）

`AdjustUnitProperty::Remove`：

```c
v4 = FAutoVariable<...>::edit(&unit->m_kProperties, ...);  // 属性表
v5 = ...->GetKey(v4, a1[8]);                              // a1[8] = Key 索引
v8 = 0 或 *((_DWORD *)v5 + 2);                            // 当前值
...->SetValue(v4, a1[8], v8 - *(_DWORD *)&a1[12]);         // 减去 a1[12]（Amount）
return true;
```

`a1[12]` 就是 `Initialize` 时从 SQL `Amount` 解析并存的量。

### 11.7 对 loader 方案的影响

| effect 类型 | `Apply` | `Remove` | 结论 |
|---|---|---|---|
| 改游戏状态（原版绝大多数） | +N | **−N（必须写）** | 不可省 |
| 发事件（我们的） | 发一次 | **不发** | 需要存在，但内容为空 |

**`Remove` 不能"默认为 NULL 且 loader 无条件填 return true"** —— 危险：
将来有人写改状态的 effect 却忘了 `Remove`，loader 静默放行会累积错误。

建议 `desc` 增加显式声明：

```c
const char* effectKind;   // "stateful" -> Remove 必填；"notify" -> 可空
```

### 11.8 本节未解之谜

1. **effect `[7]` = `return_1` 到底是什么？** 全库搜索 `call [reg+38h]` 在 effect 区（`0x13f76xxxx`–`0x13f7Bxxxx`）命中 **0 次**。
2. `RemoveEffect` 调用 `a2->_Ptr->__vftable[14]`（subject 的槽），语义未查。
3. `AdjustUnitProperty` 虚表 `[14]`/`[15]` 被 ICF 折叠成别类的符号，真实归属待查。

---

## 十二、⚠️ 更正：effect `[7]` 的符号名不可信（ICF 折叠陷阱）

第十一节 11.8 留的"未解之谜 1：effect `[7]` 是什么？"
我上一轮回答"是 SupportsRemove"——**这个回答不成立**。
`[7]` 确实是一面逐 effect 不同的 bool 标志，但它的**名字无法用符号库确定**。

### 12.1 证据链

用 `rva_to_symbol` 统计两个候选实现的 `vtable_xrefs` 槽偏移分布：

| 实现 | 引用数 | 出现在几种槽偏移 |
|---|---|---|
| `0x3FA120`（符号名 `SupportsRemove@DiplomacyAgendaArchipelagicState`） | 1115 | **24 种**（0x08 / 0x10 / 0x18 … 0x48 …） |
| `0x9B1040`（符号名 `return_1`） | 2145 | **24 种**（0x00 / 0x08 / 0x10 …） |

**一个真实的虚方法不可能出现在 24 种不同的槽偏移上。**

结论：这两个地址都是 **ICF（Identical COMDAT Folding）折叠组**——
所有"`return false`"的 bool 函数被合并到 `0x3FA120`，
所有"`return true`"的 bool 函数被合并到 `0x9B1040`。
符号库里那个名字只是随便取了组内一员来命名。

### 12.2 精确表述

**能确认的：**

effect 虚表 `[7]` 是一个**返回 bool 的常量桩**，在 241 个 effect 虚表里只有两种取值：
`0x9B1040`（`return true`）和 `0x3FA120`（`return false`）。
**它是"逐 effect 不同"的**，所以确实是一面能力标志，不是无意义占位。

**不能确认的：**

它的**名字**。因为 ICF 折叠，`0x3FA120` 这个地址同时服务 24 种不同槽偏移的
上百个类，符号库里取的名字 `SupportsRemove@DiplomacyAgendaArchipelagicState`
只是组内任选一员，**不能据此认定 effect `[7]` 就叫 SupportsRemove**。

**所以第十一节 11.4 的表格应该读作：**

| 槽 | 内容 |
|---|---|
| `[7]` | 逐 effect 不同的 bool 常量桩（true / false），**语义待定**，倾向是"这个 effect 是否可被撤销" |

### 12.3 关于 IModifierObject 的 SupportsRemove

Civ6SDK 的 `ModifierObject.h` 记载：

```cpp
kSlotSupportsRemove = 9,   // IModifierObject 的槽 9
```

这是 **`IModifierObject`（被作用对象）** 的虚表，和 **`IModifierEffect`（执行体）** 是两套完全不同的接口。
第十一节把它们混为一谈了 —— 这又是同类型错误。

**已知的、可确认的部分：**

| 接口 | 槽 | 内容 | 证据 |
|---|---|---|---|
| `IModifierEffect` | `[5]` | `Apply` | `call [rax+28h]`，多处 |
| `IModifierEffect` | `[6]` | `Remove` | `call [rax+30h]`，两处 |
| `IModifierEffect` | `[7]` | 恒定返回值 bool 桩 | 本文 12.1 |
| `IModifierEffect` | `[12]`/`[13]` | 域专用 `Apply`/`Remove` | `UnitEffect::Apply` 尾调用 `[rax+60h]` |
| `IModifierObject` | `[9]` | `SupportsRemove` | Civ6SDK 记载，**待独立验证** |

### 12.4 方法论教训

**ICF 折叠让"按符号名认语义"在常量返回桩上完全失效。**
判断一个槽的语义必须满足下列之一：

1. 该实现有**实质性函数体**（不是 3 条以内的常量返回）；
2. 能找到**调用点**，由调用点的上下文推断（如 `RemoveEffect` 里 `[rax+30h]` 后面跟 `FailedToRemoveEffect` 日志）；
3. 有**权威文档**（编译器产出的 .map / SDK 的标定）交叉印证。

单凭 `vtable_xrefs` 里出现的符号名做判断会出错——这次的 `SupportsRemove` 就是教训。

---

## 十三、Loader 侧 ABI 变更：`Apply`/`Remove` 改为接收实体指针

提交 `51d789a`（Civ6DllLoader）改掉了 effect 回调的第二个参数语义。

### 13.1 旧 → 新

```c
// 旧（7d75df2）
bool (*Apply)(void* self, const void* subjectShared, int run);
//                          ^^^^^^^^^^^^^ 16 字节 shared_ptr，解 [0] 才是裸指针

// 新（51d789a）
bool (*Apply)(void* self, void* entity, int run);
//                          ^^^^^^ 具体实体指针，域由 desc.domain 决定
```

`ModifierEffectDesc` 新增 `domain` 字段（放在 `objectSize` 之后、回调之前）：

```c
typedef struct ModifierEffectDesc {
    uint32_t    structSize;
    const char* typeName;
    uint32_t    objectSize;
    uint32_t    domain;        // ← 新增
    bool (*Initialize)(void* self, const void* params);
    bool (*Apply)(void* self, void* entity, int run);
    bool (*Remove)(void* self, void* entity, int run);
} ModifierEffectDesc;
```

### 13.2 为什么这么改

原版 effect 是**两层**结构：

```
槽 5/6   域转发器：QI 该域的接口 GUID → 取出实体 → 尾调用槽 12/13
槽 12/13 业务实现：直接收具体实体指针
```

例如 `PlayerEffect::Apply` 用 `guidPlayerInterface` 做 QI，然后 `jmp [vtable+0x60]`（= `[12]`）。

原来的 loader 把槽 5/6 全换成自己的转发器，插件永远只能拿到抽象的
`shared_ptr<IModifierObject>`，写 effect 时只能把句柄当 `void*` 转给 Lua。

新做法**复刻原版链路**：借用原版转发器的槽 5/6，只把 12/13 换成自己的。
于是插件拿到的实体指针与原版 effect 完全一致。

### 13.3 域枚举（8 个）

| 值 | 名称 | 实体类型 |
|---|---|---|
| 0 | `kEffectDomainGame` | `Game::Instance*` |
| 1 | `kEffectDomainPlayer` | `Player::Instance*` |
| 2 | `kEffectDomainUnit` | `Unit::Instance*` |
| 3 | `kEffectDomainCity` | `District::Instance*`（CityEffect 的 GUID 只有 District 响应） |
| 4 | `kEffectDomainAlliance` | Alliance 实体 |
| 5 | `kEffectDomainBelief` | Belief 实体 |
| 6 | `kEffectDomainGovernor` | Governor 实体 |
| 7 | `kEffectDomainTradeRoute` | TradeRoute 实体 |

域转发器符号全部经 `rva_to_symbol` 验证存在于 symdb（16/16），不写死 RVA。

### 13.4 ⚠️ 这是一次**二进制不兼容**变更

形参个数不变但语义完全变了——旧插件会把 `shared_ptr*` 当实体指针用，直接崩。
**插件必须用新 `HookAPI.h` 重新编译。**

`structSize` 小于 `offsetof(ModifierEffectDesc, domain) + 4` 的旧插件会被当作
`kEffectDomainGame` 处理（保持原行为），但 **`Apply`/`Remove` 的签名变化无法用 `structSize` 兼容**。

### 13.5 现状

- Loader：已实现并提交（`51d789a`）
- 插件侧 `TriggerEventEffect.cpp`：**尚未同步**，仍用旧签名 `const void* subjectSharedPtr`
  并自己 `memcpy` 解 shared_ptr —— 必须改用 `void* entity`
- 插件侧 `HookAPI.h`：**尚未同步**新版本（MD5 不一致）


---

## 十四、交接：自定义 Effect 通用框架（2026-11-12 17:20；2026-11-13 01:30 更新）

> 本章是**当前状态**，§1–§13 是历史取证（结论仍有效）。
> 读本章前请先看 §12（ICF 陷阱）与 §13（ABI 变更史）。
>
> **2026-11-13 更新摘要**：本章原写的「域转发器 + 槽 12/13」设计已撤销，
> Loader/插件已按 14.4 实现并 clean rebuild 通过；只剩「进游戏实跑」没做。
> 关键新事实：**原版 effect 分 A/B 两套层次，槽 12/13 不是通用契约**；
> **`guid*Interface` 常量不在 symdb 里**，只能把 UUID 字节写死；
> **`IImprovementInterface[0]` 返回枚举不是指针**（见 14.4.2 表）。

### 14.1 目标

让 Mod 作者**只写 SQL** 就能在 modifier 生效时触发任意游戏事件，参数可引用实体属性：

```sql
INSERT INTO DynamicModifiers VALUES ('MODIFIER_X', 'COLLECTION_OWNER', 'EFFECT_TRIGGER_EVENT_BY_ID');
INSERT INTO ModifierArguments VALUES
  ('MODIFIER_X_INST', 'EventName', 'MY_EVENT'),
  ('MODIFIER_X_INST', 'Args', '11,$iPlayer$,$iX$,$iY$');
```

`$iPlayer$` / `$iX$` / `$iY$` 在 Lua 侧展开成实际值。

### 14.2 当前实现状态

> ⚠️ 改动**已实现并编译通过，但未提交、未进游戏验证**。

#### 14.2.1 能跑通的

| 项 | 状态 | 证据 |
|---|---|---|
| Effect 注册进引擎 | ✅ | `EffectRegistry: registered EFFECT_TRIGGER_EVENT_BY_ID hash=... count=774` |
| `Initialize` 解析 SQL 参数 | ✅ | `args='11,$iPlayer$,$iX$,$iY$'` |
| `Apply` 被引擎驱动 | ✅ | `Apply #1 ... -> delivered` |
| Lua 收到事件与 4 个参数 | ✅ | `args=[11,0,0,0]` |
| 回调直挂槽 5/6、`run` 正确 | ✅（新） | 虚表只填 [0][5][6]，不再经转发器 |
| 插件按 GUID QI 取值 | ✅ 代码就绪 | `TriggerEventEffect.cpp` 的 `ResolveEntityValues` |

#### 14.2.2 原报告坏掉、本轮已修

| 项 | 原现象 | 根因 | 修法 |
|---|---|---|---|
| `$iPlayer$` / `$iX$` / `$iY$` | 全是 `0` | 域模型错了（14.3） | 改成按接口 GUID QI（14.4） |
| `run` 参数 | `86758336`（= vtable 指针） | 转发器不传 run（14.3.1） | 回调直挂槽 5/6 |

### 14.3 核心问题：我误解了 effect 的继承结构

#### 14.3.1 两种布局并存

我原以为**所有** effect 都是「槽 5/6 = 域转发器，插件实现放槽 12/13」。
这个假设只对**一部分**类成立。

**A 类：有转发器**（`UnitEffect` 等 11 个族）

```
槽 5  UnitEffect::Apply(shared_ptr, run)
        QI(guidUnitInterface) -> Unit::Instance*
        jmp [vtable+0x60]              ; 尾调用槽 12
槽 12 具体 effect 的 Apply(Unit*)        ; 只有 2 个参数！
```

反汇编 `UnitEffect::Apply`（RVA `0x8D7D40`）尾部：

```asm
4c 8b 03        mov r8, [rbx]        ; r8 = this->vtable
48 8b d0        mov rdx, rax         ; rdx = entity
48 8b cb        mov rcx, rbx         ; rcx = this
49 ff 60 60     jmp qword ptr [r8+60h]
```

**`run` 根本没往下传** —— `r8` 被 vtable 指针占用。这就是日志里 `run=86758336` 的原因。

**B 类：没有转发器，槽 5/6 就是业务实现**

用户提供的 `AdjustImprovementProperty` vtable（RVA `0xA755A8`）：

```
[5] ?Apply@AdjustImprovementProperty@@UEAA_NAEBV?$shared_ptr@VIModifierObject@@@std@@H@Z
[6] ?Remove@AdjustImprovementProperty@@UEAA_NAEBV?$shared_ptr@VIModifierObject@@@std@@H@Z
[7] return_1
[8] PushTextArguments
```

`AdjustImprovementProperty::Apply`（RVA `0x8115D0`）自己完成 QI：

```asm
0f 10 05 24 8f 28 00   movups xmm0, [rip+0x288F24]   ; GUID @ RVA 0xA9A508
ff 50 10               call [rax+10h]                ; QI
48 8d 78 f8            lea rdi, [rax-8]
4c 8b 07               mov r8, [rdi]
41 ff 50 10            call [r8+10h]                 ; 再 QI 一次
81 38 f1 d8 ff ff      cmp dword [rax], 0FFFFD8F1h   ; 开始干活
```

**它没有尾调用槽 12/13，自己就在 [5] 里把活干完了。**

#### 14.3.2 结论

「槽 12/13 是插件挂载点」是**A 类特有的**，不是通用契约。

我按 A 类设计 loader，导致：

1. `Improvement` 域**根本没有转发器**（symdb 里 `ImprovementEffect::Apply` 查不到），
   强行填 domain 只会拿到错的实体；
2. 即使是 A 类，`run` 也在转发时丢了；
3. 插件被迫接受"一个 domain 给一个实体"，而 `AdjustImprovementProperty` 同时需要
   Plot（坐标）和 Player（归属），一个指针不够。

### 14.4 正确的设计（✅ 已实现，见 14.5）

#### 14.4.1 让插件直接坐在槽 5/6

回到 `7d75df2` 的签名 —— 这是**所有** effect 族共同的部分：

```c
// subjectShared 指向 16 字节 std::shared_ptr<IModifierObject>
// run 是引擎真正传下来的值（不再丢失）
bool (*Apply)(void* self, const void* subjectShared, int run);
bool (*Remove)(void* self, const void* subjectShared, int run);
```

#### 14.4.2 转换由 Loader 做（1.4.0）

```cpp
// 插件注册时声明要哪些接口（最多 8 个，16 字节 GUID）：
desc.subjectCount = 2;
desc.subjects[0].guid = &Civ6SDK::Guids::kPlotInterface;
desc.subjects[1].guid = &Civ6SDK::Guids::kPlayerInterface;

// Loader 在进 Apply 之前逐个 QI（EffectRegistry::ResolveSubjects）：
//   ptr   = *(void**)subjectShared;               // shared_ptr 的 _Ptr
//   iface = ptr->vtable[2](ptr, guid, true);       // QueryInterface
//   sub   = iface - 8;                             // 接口子对象基址

// 插件回调直接收结果：
bool Apply(void* self, const ModifierSubjects* subjects, int run);
```

`subjects->values[i]` 与 `desc.subjects[i]` 一一对应，`ok` 为 0 表示该 subject
不响应那个接口。**插件侧不出现 QI、`-8` 偏移、`(void*)8` 哨兵判断。**

**为什么不在 HookAPI 表里加一条 QI 表项**（第一版这么做过，撤掉了）：

| 原因 | 说明 |
|---|---|
| 热路径成本 | 表项每次调用都要过 `RequirePluginOwner(_ReturnAddress())`（内部自己取 `g_pluginLifecycleMutex`）+ `LoaderLockScope`。`Apply` 是「每 modifier × 每 subject」一次，一回合上万次 |
| 锁序风险 | **引擎在 `ApplyEffect` 里持着自己的锁**，Loader 再取插件生命周期锁，与 teardown 路径的锁序相反 |
| 类型被擦除 | 表项只能返回 `void*`；槽位选错 Loader 看不见，插件把枚举当指针用就崩在插件里，归因指向 Loader |
| 永久 ABI 负担 | 表项一旦发布就不能删 |

这些理由推的是「不要走 HookAPI 表」，**不是**「插件自己 QI」。Loader 在
`ForwardApply` 内部直接调 `ResolveSubjects`，零锁零鉴权，转换照样是统一的。
1.3.1 把这层理解成了后者，插件侧才出现手写 QI —— 1.4.0 改回来。

⚠️ **不要再多走一步**把槽 0 的返回值一律当实体。只对部分接口成立：

| 接口 | 槽 0 |
|---|---|
| `IPlotInterface` | `GetPlot()` → `Plot::Instance*` |
| `IImprovementInterface` | `GetImprovement()` → `ImprovementTypes`（**4 字节枚举**） |
| `IPlayerInterface` | 槽 0 是 `EditPlayer()` → `Player::Instance*` |
| `ICityInterface` | `GetCity()` → `City::Instance*` |

所以 `Civ6SDK/GameCore/Effects/Interfaces.h` 按接口分别写槽号与返回类型，
不提供通用的 `As<T>`。
#### 14.4.3 已知的接口 GUID（16 字节 UUID，跨版本稳定）

| 接口 | 常量（XP2 映像） | 谁响应 |
|---|---|---|
| Player | `0x22C1CA4F8` = `guidPlayerInterface` | 所有 Objects 类 |
| Improvement | `0x22C1CA4E8` = `guidImprovementInterface` | `Objects::Improvement` |
| Plot | `0x22C1CA508` = `guidPlotInterface` | 所有带地块的类 |
| City | `0x22C1CA488` | `Objects::City`（`City::QueryInterface` 第一个比较的就是它） |
| District | `0x22C1CA4A8` | `Objects::District` |
| PlotYields | `0x22C1CA518` | `Objects::PlotYields` |
| Unit | `0x22C1CA578` = `guidUnitInterface` | `Objects::Unit` |

```
Player       49 4C CA 3B 22 F4 AE 44 8A 10 85 7B 3E CE FD 3A
Improvement  3A 0F CE B9 AA 70 5D 4B 80 30 31 16 96 85 1D D6
Plot         8B A8 53 B6 1D 12 AF 43 89 17 2E AD A2 D3 9F 84
District     9E 08 72 35 69 A2 1E 46 BD 1B 80 3E F6 CD 04 4B
PlotYields   11 6A 63 0F 75 F0 F6 48 8B 64 54 CE 81 10 91 9C
Unit         54 73 DF B3 54 00 A5 4F 94 23 32 4C 77 04 DA 9F
```

这几个常量**不在 symdb 里**（`rva_to_symbol` 对它们返回 not found），所以不能存绝对地址；
把 GUID 字节写进插件，跨版本都成立。

> ⚠️ 早先的草稿把 `0xA9A518` 当成 `guidCityInterface`、把 `0xA9A4A8` 当成 CityEffect 的 GUID。
> 用 xref 逐个认响应者后确认：City 的常量是 `0xA9A488`；`0xA9A518` 是 PlotYields；
> `0xA9A4A8` 是 District。另外一个对象往往响应多个 GUID —— `Objects::City` 同时响应
> City / Player / Plot / Team / 另一个内部接口，所以"按 GUID 探测"比"按对象类型猜"稳。


#### 14.4.4 取值的槽位（跨类核对过）

| 量 | 接口 + 槽 | 返回值 |
|---|---|---|
| 玩家 id | `IPlayerInterface[2]` = `GetPlayerId()` | `PlayerTypes`（int） |
| 地块 | `IPlotInterface[0]` = `GetPlot()` | `Plot::Instance*` |
| 坐标 | `Plot::Instance` +0x28 / +0x2A | int16 x / y |

`IPlayerInterface[2] = GetPlayerId` 在 8 个 Objects 类上逐一带 vtable 核对过：
Improvement `0x7D9D0` / Player `0xC29A0` / City `0x954410` / PlotYields `0x954420` /
Team `0x954460` / PotentialTradeRoute `0x9544E0` / Governor `0x9544F0`，
`GetPlot@IPlotInterface[0]` 同理（Improvement/City/District 一致）。

**不要再按结构体偏移直接读 id**：每个类把 id 放在不同偏移（Improvement 在子对象 +0x38、
Player 在 +0x28），只有对应接口槽会翻译对。

### 14.5 待办清单

#### 14.5.1 Loader 侧（✅ 已完成，2026-11-13）

- [x] `ModifierEffectDesc` 去掉 `domain` 字段，`Apply`/`Remove` 回到 `const void* subjectShared`
- [x] vtable 槽 5/6 直接填 `ForwardApply`/`ForwardRemove`（不再借用原版转发器）
- [x] 删除 `kDomainForwarders` 表与 `kEffectDomain*` 枚举
- [x] ~~取值改由 header-only 模板提供~~ → **1.4.0 改回 Loader 内部转换**（见 14.4.2）
- [x] `ModifierEffectDesc` 增加 `subjectCount` + `subjects[8]`，回调改为收 `const ModifierSubjects*`
- [x] `ResolveSubjects` 在 `ForwardApply`/`ForwardRemove` 里逐个 QI，插件侧无 QI 逻辑
- [x] 抬版本号到 1.4.0（`common/LoaderVersion.h`）
- [x] `Register` 增加 `structSize == sizeof(ModifierEffectDesc)` 硬校验（版本哨兵）

#### 14.5.2 插件侧（✅ 已完成）

- [x] `Trigger_Apply`/`Trigger_Remove` 收 `const ModifierSubjects*`
- [x] `ResolveEntityValues` 按 `values[i].ok` 判断命中，用 `Civ6SDK` 的 `IPlotInterface`/`IPlayerInterface` 取槽
- [x] `$iPlayer$` 走 `IPlayerInterface[2] = GetPlayerId`（Player/Improvement/City 通用）
- [x] `$iX$`/`$iY$` 走 `IPlotInterface[0] = GetPlot` 后读 `plot+0x28/+0x2A`
- [x] `desc.domain` 相关代码删除

#### 14.5.3 测试数据（🟡 已改，尚未实机验证）

- [x] `TriggerEventEffect.sql` 注释澄清：subject 由**挂载点**决定（ImprovementModifiers → Objects::Improvement），CollectionType 保持 `COLLECTION_OWNER`（与 MOUNTAIN_PORTAL 等原版一致）
- [ ] 进一局确认 `$iPlayer$` 与 `$iX$`/`$iY$` 都有非零值（需跑游戏；本轮未做）
### 14.6 当前工作区状态

#### 14.6.1 未提交改动（2026-11-13 01:22 状态）

**Civ6DllLoader**

```
 M DllLoaderRuntime/EffectRegistry.cpp   ← 槽 5/6 直挂插件回调；删域转发表
 M DllLoaderRuntime/EffectRegistry.h     ← 新入口声明
 M DllLoaderRuntime/HookLoaderApi.cpp    ← 表里加第 82 项；RegisterModifierEffect 入口先抄 desc/typeName
 M common/HookAPI.h                     ← ModifierEffectDesc 去 domain + 新入口
 M common/LoaderVersion.h               ← 1.3.0 -> 1.3.1
```

**Civ6DllMods**

```
 M docs/HANDOFF_EffectTemplate.md
 M docs/PLUGIN_GUIDE.md / .en.md         ← 82 个入口 + 新入口说明
 M .../TriggerEventEffect/TriggerEventEffect.cpp   ← 按 GUID QI 取 player/x/y
 M .../TriggerEventEffect/TriggerEventEffect.h
 M recipes/*/*/dll/HookAPI.h（三份，与 common/HookAPI.h 逐字节一致）
```

构建：两个工程 clean rebuild 均 0 error / 0 warning；两份 DLL 已部署到 14.6.3 那一个目录。

#### 14.6.2 已修复但未提交的 bug

`EffectRegistry.cpp` 里控制块 vtable 的扫描起点错了：

```cpp
// 错的：传自己的 factoryVtable，代码在 loader DLL 里
// FindControlBlockVftable 第一行就 if (!ImageAddress::Contains(GameCore, code)) return nullptr;
g_donorControlBlockVftable = FindControlBlockVftable(e.factoryVtable + 1);

// 对的：传引擎的 EffectFactory<T> vftable
constexpr const char* kSymDonorFactoryVftable =
    "??_7?$EffectFactory@VAdjustUnitProperty@Effects@GameEffects@@@Factories@GameEffects@@6B@";
g_donorControlBlockVftable = FindControlBlockVftable(static_cast<void**>(donorFactoryVt));
```

#### 14.6.3 部署位置

**只有一处**（`LoaderUpdate` 日志确认）：

```
E:\Sumcam\Documents\My Games\Sid Meier's Civilization VI\Mods\FourRing\Binaries\Win64\
  Civ6DllLoader.runtime.dll
  GameCore_XP2_Shell_FinalRelease.dll
  Plugins\GameCore\Civ6BasePlugin_GameCore.dll
  Plugins\GameCore\FourRing.dll
```

⚠️ 我曾误把 loader 复制到 `DLC/Expansion2/Binaries/Win64/` 和
`Base/Binaries/Win64Steam/Civ6DllLoader/`，**两处都已删除**。
游戏只在 mod 目录那一份生效（由 `LoaderUpdate` 探测）。

### 14.7 方法论教训

#### 14.7.1 不要从一两个样本推通用契约

我看了 `AdjustUnitProperty` 和 `AdjustPlayerProperty` 的 vtable，
就断定「槽 5/6 是转发器、12/13 是业务实现」是通用规则。
实际是两个**并列的类层次**，用户看一眼 vtable 就发现了。

**判别方法**：

- 槽 5 的实现体里有没有 `jmp [reg+0x60]`（尾调用槽 12）
- 有 → A 类；直接在函数体里干活 → B 类

#### 14.7.2 ICF 折叠让符号名不可信（详见 §12）

`0x3FA120` 在 symdb 里叫 `SupportsRemove@DiplomacyAgendaArchipelagicState`，
但它出现在 **24 种不同槽偏移、1115 个 vtable 引用**里 —— 那是折叠组，
名字只是组内任选一员。

#### 14.7.3 `.replace()` 处理含 `$` 的字符串会坏

JS 的 `String.replace()` 第二个参数里 `$` 是特殊语法。
用它改 C++ 代码里的 `strchr(s, '$')` 会截断文件。**用数组逐行拼接**。

#### 14.7.4 IDA MCP 现在可用（2026-11-13 复检）

本章原写作时 MCP 断开。现在有**两个**实例，各自 base 不同，混用会得到错地址：

| instance_id | 二进制 | base |
|---|---|---|
| `ida-14084` | `E:\SteamLibrary\...\DLC\Expansion2\Binaries\Win64\GameCore_XP2_FinalRelease.dll`（12.9 MB，与游戏实际加载一致） | `0x22B730000` |
| `ida-24268` | `E:\IDA\Win64old\...i64`（旧库，13 MB 那份的另一来源） | `0x180000000` |

**同一符号在两份 IDB 上的绝对地址完全不同**：`AdjustImprovementProperty::Apply`
在 `ida-14084` 是 `0x22BF415D0`，在 `ida-24268` 是 `0x1808115D0`。而且后者那份
（旧库）把该函数错认成 `TradeRouteDisable::Remove`，rdata 里也没有 `guid*Interface` 全局。

**结论：反汇编取证一律用 `ida-14084`**（它是游戏真正加载的那份），RVA 在 14.8 表里已按它标定。
`ida-24268` 只适合"某个符号名在旧库里还在不在"这类交叉验证。

调用约定：所有 `mcp__ida__*` 都要传 `instance_id`；按名查符号用 `list_funcs` +
glob（如 `"*@Improvement@Objects@GameEffects@@*"`），`entity_query` 不认 `names` 这个 kind。
### 14.8 关键 RVA 速查（XP2 映像 as-loaded base `0x22B730000`，`sizeOfImage=0xC60000`）

> 14.8 表中 RVA 相对映像基址 `0x22B730000`（`E:\SteamLibrary\...\GameCore_XP2_FinalRelease.dll`，
> 即 IDA 实例 `ida-14084` 的 base）。旧表里的 `0xA9A4F8` 这类数是**同一映像**的 RVA，
> 但当时读的是**另一份 IDB**（`ida-24268`，base `0x180000000`，13MB 的旧映像）。
> 两份 IDB 的 rdata 布局不同：`0xA9A4F8` 在新映像里是 `TechnologyUpdate` 的相对跳转表区，
> 不是 GUID。**以本表为准**。

| 项 | RVA | 绝对地址（as-loaded） |
|---|---|---|
| `Registry<IModifierEffectFactory>::GetTypes` | `0x95B0C0` | `0x22C08B0C0` |
| `EffectFactory<AdjustUnitProperty>` vftable | `0xA92560` | `0x22C206560` |
| `AdjustUnitProperty` vftable | `0xA9E440` | `0x22C20CA40` |
| `UnitEffect::Apply`（转发器） | `0x8D7D40` | `0x22C007D40` |
| `DynamicModifier::ApplyEffect` | `0x944D60` | `0x22C074D60` |
| `DynamicModifier::RemoveEffect` | `0x9741C0` | `0x22C0A41C0` |
| `return_0` | `0x850A60` | `0x22C050A60` |
| `Objects::Improvement::QueryInterface` | `0x972CA0` | `0x22C0A2CA0` |
| `Objects::Improvement::GetPlayerId` | `0x7D9D0` | `0x22B7AD9D0` |
| `Objects::Improvement::GetPlot` | `0x954690` | `0x22C084690` |
| `Objects::Improvement::GetPlotLocation` | `0x954A60` | `0x22C084A60` |
| `AdjustImprovementProperty::Apply` | `0x8115D0` | `0x22BF415D0` |

接口 GUID 常量（连续的 16 字节块 `0x22C1CA488`–`0x22C1CA578`，逐块用 xref 认出响应者）：

| 常量 | RVA | 绝对地址 | 谁响应（QI） |
|---|---|---|---|
| `guidPlayerInterface` | `0xA9A4F8` | `0x22C1CA4F8` | 全部 Objects 类（Improvement/City/Player/Unit…） |
| `guidImprovementInterface` | `0xA9A4E8` | `0x22C1CA4E8` | `Objects::Improvement` |
| `guidPlotInterface` | `0xA9A508` | `0x22C1CA508` | 所有带地块的类（PlotYields / Improvement / City / UnitDeath…） |
| （`0x22C1CA488`，IDA 未给符号名） | `0xA9A488` | `0x22C1CA488` | **`Objects::City`** —— `City::QueryInterface` 第一个比较的就是它 |
| （`0x22C1CA518`，IDA 未给符号名） | `0xA9A518` | `0x22C1CA518` | **`Objects::PlotYields`**（不是 City） |
| `guidUnitInterface` | `0xA9A578` | `0x22C1CA578` | `Objects::Unit` 等 |
| `guidGovernorInterface` | `0xA9A4D8` | `0x22C1CA4D8` | `Objects::Governor` |
| `guidBeliefInterface` | `0xA9A548` | `0x22C1CA548` | `Objects::Belief` |
| `guidTradeRouteInterface` | `0xA9A568` | `0x22C1CA568` | `TradeRoute` / `PotentialTradeRoute` |
| `guidDistrictInterface` | `0xA9A4A8` | `0x22C1CA4A8` | `Objects::District`（`AdjustPlotYield` 也用这个） |

> ⚠️ 早先把 `0xA9A4A8` 标成 "CityEffect 的 GUID"：它实际是 **District**；
> `0xA9A518` 也不是 City，是 **PlotYields**。`Objects::City` 自己的常量是 `0xA9A488`
> （IDA 没给符号名，但 `City::QueryInterface` 第一句就是拿它比较）。
> 这类"常量在但没符号名"正是不该存绝对地址的原因。

### 14.9 验证方法

进一局，看 `Civ6DllLoader_Loader.log`：

```
EffectRegistry: registered EFFECT_TRIGGER_EVENT_BY_ID hash=0x... objectSize=368 total=774
[TriggerEventEffect] Apply #1 event='TEST_TRIGGER_EVENT' subject=... run=<真值> player=<id> xy=(<x>,<y>) args=4 -> delivered
```

Lua 侧（`TriggerEventEffectTest.lua`）：

```
*** 收到 TEST_TRIGGER_EVENT run=<n> target=1 argCount=4 args=[11,<player>,<x>,<y>]
```

判定标准：**`run` 不是 `0x5xxxxxx`（那是指针），`player`/`x`/`y` 不全为 0**。

本轮已完成的判定（无需进游戏）：

- 两个工程 clean rebuild 0 error / 0 warning；
- `HookAPI` 仍是 **81 项**（撤销了 82 项那版表项），末字段 `RegisterModifierEffect` 偏移断言通过；
- `ModifierEffectDesc` 新旧 `structSize` 不同（旧插件会被 `Register` 明确拒绝并记日志）；
- 插件侧 `IPlayer[2]` / `IPlot[0]` 槽位在 8 个 Objects 类 vtable 上逐一比对一致。

**未完成**：进游戏实跑（本轮环境里没有可用的对局，游戏进程未运行）。
