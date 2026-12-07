# 交接文档：Requirement 架构与通用模板

> 生成时间：2026-11-17
> 工作目录：`E:\WorkSpace\Civ6\Civ6DllMods`
> 目标二进制：`DLC\Expansion2\Binaries\Win64\GameCore_XP2_FinalRelease.dll`
> MD5：`bcfab1339d4aa61f410c123725dd4387`
> 承接：`docs/HANDOFF_EffectTemplate.md`（Effect 侧模板，已完成）

---

## 〇、一句话结论

**Requirement 可以完全不要 donor。** 需要的不是「功能相似的样板类」，而是
`SimpleRequirement` 这一条基类符号 + 自建控制块 + 自建实例虚表。
唯一真正卡住的符号是 `std::_Ref_count_obj_alloc<T>` 的控制块虚表（带类型名，
按名解析不到），但它只有 2 个虚槽（`_Destroy` / `_Delete_this`），可以自己写。

---

## 〇之二、勘误（落地实现时逐条核对的结果，以本节为准）

> 2026-11-17 实现「自建 Create」时把正文全部重核了一遍。下面三处与正文不一致，
> 另外几条正文正确、可以直接依赖。

| # | 正文位置 | 正文写法 | 实测 |
|---|---|---|---|
| 1 | §3.3 / §5.3 | `_Do_enable` = RVA `0x8E0340` | **RVA `0x920340`**。`0x8E0340` 落在 `EffectFactory<...>::Create` 的中段；`rva_to_symbol -gamecore 0x920340` 返回 `std::_Do_enable<OpponentIsStronger, IRequirement>`，与 `ReqFactory<...>::Create` 里那条 `call` 的目标一致（IDA 在 `0x1797e0340` 处标的正是它） |
| 2 | §3.4 基类前缀表 | 三个 shared_ptr 在 `+0x20 / +0x28 / +0x30`，`+0x40` 是 modifierContext | 三个**16 字节** shared_ptr 在 **`+0x20 / +0x30 / +0x40`**：`Initialize` 的三处 `shared_ptr::operator=` 分别是 `+0x20←params+0x08`、`+0x30←params+0x18`、`+0x40←params+0x28`。插件里 `kOffModifierContext = 0x40` 读的是**第三个 shared_ptr 的对象指针** —— 语义没错，偏移表错位 |
| 3 | §5.3 | 实例虚表 `[-1]` 用基类自带的 RTTI | 本构建**没有 RTTI 槽**：`??_7SimpleRequirement@Requirements@GameEffects@@6B@` 前 8 字节是字符串 `"debugging."`，不是 Complete Object Locator（这一版是 /GR-）。自建虚表就是 23 个槽，**不要预留 `[-1]`** |

正文这些是对的，可直接依赖：

- 基类虚表 `0xAA4C70` 恰好 **23 槽**（`[23]` 起已是 `REQUIREMENT...` 字符串）；`[21]=0x9B1040`（字节 `B0 01 C3` = `return true`）、`[22]=0x9B0F88`（`FF 25 7A 66 00 00` = IAT 跳板）。
- 工厂虚表 `0xA8BBA0` 的**起点就是 `[0]`**，7 槽：`0` 删析构 / `1` GetTypeName / `2` return_0 / `3` Create / `4` ExtendArguments / `5` ValidateDefinition / `6` 删析构。`0xA8BBA0-8` 是上一张虚表的尾巴（`return_0_0`），**不是 RTTI**。
- 非删除析构 `??1SimpleRequirement@Requirements@GameEffects@@UEAA@XZ` = RVA **`0x933D20`**；删析构 `??_G...`（`0x8D4DF0`）只在 `flags & 1` 时才 `_aligned_free`。
- `ValidateDefinition` 的返回值语义：`def && MakeHash(类型名) == def->vt[2]()` → `0`，否则 `4`。

---

## 一、开工前必读：环境与取证方法

### 1.1 IDA 实例会变

```
mcp__ida__instance_list({})     // 无参数！传 instance_id 会报 unexpected parameters
```

本文档写作时的实例是 `ida-25956`，**大概率已失效**。每次开工重新取。

| 项 | 值 |
|---|---|
| 基址 `base_addr` | `0x13ee20000` |
| 映像大小 | `0xC60000` |
| 换算 | `VA = 0x13ee20000 + RVA` |

> 注意：旧文档 `HANDOFF_EffectTemplate.md` 与 `AGENTS.md` 里出现过
> `ida-28192 / 0x17F1C0000`、`ida-27040 / 0x180000000` 等基址，那是**别的构建**。
> 本仓库插件代码统一对 XP2 这个 MD5，基址一律按 `0x13ee20000` 换算。

### 1.2 三类事实要用三种手段取证

| 事实类型 | 手段 | 说明 |
|---|---|---|
| 函数起点 / mangled 名 | `tools/rva_to_symbol.exe` | 硬性要求，见 AGENTS.md |
| **虚表内容** | **直接读 PE** | IDA 会「编造」指向未定义区域的符号名 |
| 结构偏移 / 语义 | IDA 反编译 | 只看 `this[N]`，注意 N 是指针下标 |

**虚表必须读 PE，不能用 IDA。** 踩过的坑：`rva_to_symbol 0x7D1040` 返回
`GameCore::Definitions::GetMapTemperatureDefinitions`，IDA 反编译成
`return true`，字节是 `B0 01 C3` —— 那个真实符号是一条定义表访问器
（长度远大于 3 字节），IDA 只是给「未被引用的 2 字节函数桩」强行贴了个名字。
同理 `0x9B0F88` 被贴成 `ActivateVolcanoes::Apply`，实际是 IAT 跳板
（`FF 25 7A 66 00 00`），推断为 `_purecall`。

可直接复用的读虚表脚本（不依赖 IDA）：

```python
import struct
p = r"E:\SteamLibrary\steamapps\common\Sid Meier's Civilization VI\DLC\Expansion2\Binaries\Win64\GameCore_XP2_FinalRelease.dll"
d = open(p, "rb").read()
e = struct.unpack_from("<I", d, 0x3C)[0]
nsec = struct.unpack_from("<H", d, e + 6)[0]
optsz = struct.unpack_from("<H", d, e + 20)[0]
ib = struct.unpack_from("<Q", d, e + 24 + 24)[0]      # 0x180000000
secs, off = [], e + 24 + optsz
for i in range(nsec):
    name = d[off:off+8].rstrip(b"\x00").decode()
    vs, va, rs, ra = struct.unpack_from("<IIII", d, off + 8)
    secs.append((name, va, max(vs, rs), ra))
    off += 40

def o(rva):
    for n, va, vs, ra in secs:
        if va <= rva < va + vs:
            return ra + rva - va

def dump(label, rva, n):
    print("== %s @0x%X ==" % (label, rva))
    for i in range(n):
        v = struct.unpack_from("<Q", d, o(rva) + 8 * i)[0]
        print("  [%2d] RVA 0x%X" % (i, v - ib if v >= ib else v))
```

### 1.3 ICF（相同代码折叠）会让符号名对不上号

`SimpleRequirement` 虚表 `[2]~[7]` 反查到的是
`OccurrenceInstance<...>::GetOtherPlayer`、`ConstRequirement::SetInstanceId`、
`ModifierObject::GetOwnedModifiers`、`Deal::Item::Instance::GetParameters`、
`Cache::Map::Instance::GetNaturalWonderCount` —— 全是**不同类**的函数。

这不是解析错了，是链接器把字节完全相同的小函数合并了，符号库里只剩一个名字。
**判断虚槽语义只能靠「它在哪个位置、被谁调用」，不能靠反查到的类名。**

---

## 二、架构总图

```
                        ┌────────────────────────── SQL ──────────────────────────┐
                        │ Requirements(RequirementId, RequirementType)             │
                        │ RequirementArguments(RequirementId, Name, Value)         │
                        │ RequirementSets / RequirementSetRequirements             │
                        │ Modifiers(OwnerRequirementSetId / SubjectRequirementSetId)│
                        └──────────────────────────┬──────────────────────────────┘
                                                   │
              ┌────────────────────────────────────┼─────────────────────────────┐
              ▼                                    ▼                             ▼
   ┌────────────────────┐            ┌──────────────────────────┐    ┌─────────────────────┐
   │ IRequirement       │            │ IRequirementDefinition   │    │ IRequirementSet     │
   │ Definition (数据)  │──TypeId──▶ │ 查工厂                   │    │ Definition          │
   └────────────────────┘            └────────────┬─────────────┘    └──────────┬──────────┘
                                                  │                             │
                                                  ▼                             ▼
                                     ┌────────────────────┐       ┌──────────────────────────┐
                                     │ IRequirementFactory│       │ IRequirementSetFactory   │
                                     │  7 槽              │       │                          │
                                     └─────────┬──────────┘       └───────────┬──────────────┘
                                               │ Create(params)               │ Create
                                               ▼                              ▼
                                     ┌────────────────────┐       ┌──────────────────────────┐
                                     │ SimpleRequirement  │◀──────│ SimpleRequirementSet     │
                                     │  实例（23 槽）     │ 订阅  │  +0x50 状态 / +0x70 子表 │
                                     └─────────┬──────────┘       └───────────┬──────────────┘
                                               │ SetState                     │ 聚合后 Dispatch
                                               ▼                              ▼
                                     ┌────────────────────┐       ┌──────────────────────────┐
                                     │ +0x50 ProtoSignal  │──────▶│ DynamicModifier          │
                                     └────────────────────┘       │ Owner → Activate/Deactivate│
                                                                  │ Subject → TrackedSubject │
                                                                  └───────────┬──────────────┘
                                                                              ▼
                                                                  ┌──────────────────────────┐
                                                                  │ IModifierEffect::Apply[5]│
                                                                  └──────────────────────────┘
```

---

## 三、逐层拆解

### 3.1 描述层：`SimpleRequirementDefinition`

**布局**（ctor `RVA 0x92EB00`）：

| 偏移 | 成员 | 证据 |
|---|---|---|
| `+0x00` | vftable（`RVA 0xAA4F58`） | ctor |
| `+0x08` | `std::string name`（32 字节） | `+0x08/+0x28 = cap 15` |
| `+0x28` | `uint32 TypeId` | `GetTypeId` `RVA 0xC29A0` |
| `+0x30` | `vector<ArgumentDefinition>`（24 字节） | ctor 从末参拷贝 |
| `+0x48` | `uint32` | `Matches` 比较项 |
| `+0x4C` | `uint32` | 同上 |
| `+0x50` | `uint32` | 同上 |
| `+0x54` | `bool IsInverse` | `movzx eax,[rcx+54h]` `RVA 0x95C2B0` |
| `+0x55` | `bool IsPersistent` | `RVA 0x95C3B0` |
| `+0x56` | `bool IsReverse` | `RVA 0x95C3D0` |
| `+0x57` | `bool IsTriggered` | `RVA 0x95C3F0` |

**虚表**（`RVA 0xAA4F58`，**只有入口 0~13 可信**，其后紧贴的是字符串数据）：

| 槽 | RVA | 函数 |
|---|---|---|
| `[0]` | `0x9426C0` | deleting dtor |
| `[1]` | `0x4C6D10` | `GetName()`（ICF 折叠名，别信类名） |
| `[2]` | `0xC29A0` | **`GetTypeId()`** ← 查工厂的钥匙 |
| `[3]` | `0x586C80` | `GetArguments()` |
| `[4]` | `0x586C80` | （同 ICF） |
| `[5]` | `0x74450` | `+0x48` 访问器 |
| `[6]` | `0x74440` | `+0x4C / +0x50` 访问器 |
| `[7]` | `0x84E260` | `GetProgressWeight()` |
| `[8]` | `0x95C2B0` | `IsInverse()` |
| `[9]` | `0x95C3B0` | `IsPersistent()` |
| `[10]` | `0x95C3D0` | `IsReverse()` |
| `[11]` | `0x95C3F0` | `IsTriggered()` |
| `[12]` | `0x95ED50` | **`Matches(other)`** 深比较 |
| `[13]` | `0x942740` | dtor |

> `Matches` 逐个比对 `TypeId` + 三个数值 + 四个 flag。所以**自定义 requirement 的
> TypeId 必须与 SQL 里的 RequirementType 哈希一致**，否则同一 SQL 行被实例化两次会不匹配。

### 3.2 注册层：Registry → RequirementLibrary

**两级结构，两个坑。**

```
Registry<IRequirementFactory>::GetTypes()           RVA 0x626740
  └─ 函数内 static vector<unique_ptr<IRequirementFactory>>
     atexit 时析构；第一次调用零初始化

RequirementLibrary::RequirementLibrary()            RVA 0x92E010
  ├─ 遍历 Registry，对每个工厂调 vt[1] GetTypeName()
  ├─ hash = MakeHash(name)
  └─ 存进 this[0x08..0x10]   （纯 uint32 数组，不存指针！）
      对 IRequirementSetFactory 同样做一遍 → this[0x20..0x30]
```

```
RequirementLibrary::GetRequirementFactoryByType(typeId)   RVA 0x955680
  ① 线性扫 this[0x08..0x10] 找 typeId
     └─ 命中：index = 位置；return Registry::GetTypes()[index]
  ② 未命中：扫 this[0x38..0x40]，步长 16 字节 {factory*, hash}
  ③ 都没有：return nullptr
```

**坑 1：Library 只存 hash 数组 + 下标，不存工厂指针。**
所以**工厂必须在 Library 构造之前进 Registry**，否则路径 ① 永远走不到。
现插件在 `OnLoad` 里 push 恰好满足 —— OnLoad 发生在进对局时，早于 Library 构造。
**这是硬约束，模板不能改。**

**坑 2：路径 ②（`this+0x38`）目前没有任何原生代码写入。**
它看起来是给运行期注册留的旁路表，但**未实证**。若要在 Library 构造后注册，
必须先验证这条路。**当前默认：不要依赖它。**

### 3.3 工厂层：`IRequirementFactory`

对象本体**只有 8 字节**（一个 vftable）。`Registry::Register<T>`（`RVA 0x446330`）：

```asm
mov  ecx, 8
call operator_new          ; RVA 0x990900
lea  rcx, ??_7?$RequirementFactory@VT@@...@6B@
mov  [rax], rcx
push_back 到 Registry 的 vector
```

**7 槽**（以 `RequirementFactory<PlotPropertyMatches>`，vtable `RVA 0xA8BBA0` 为例）：

| 槽 | 函数 | 引擎是否调用 | 自定义时如何处理 |
|---|---|---|---|
| `[0]` | vector deleting dtor | 析构时 | 沿用 donor |
| `[1]` | `GetTypeName()` | 是：Library 构造时逐个调 | **覆盖**：返回自己的类型名 |
| `[2]` | `return_0`（`RVA 0x8972D0`） | **是**：`DatabaseWriter::WriteRequirementData`（RVA `0x97A0A0` 附近）有 `mov rax,[rcx]; call qword ptr [rax+10h]` | **填 return_0 桩**（返回 null）。留 nullptr = 引擎 call 到 0 地址，DEP `0xC0000005`（2026-11-18 实测崩溃） |
| `[3]` | `Create(params) → shared_ptr` | 是：`GetRequirement` 里 | **覆盖**：自建对象 |
| `[4]` | `ExtendArguments(shared_ptr<def>&)` | SQL 加载期 | 沿用 `return_0` |
| `[5]` | `ValidateDefinition(def)` | 定义校验 | **覆盖**：比对 TypeId |
| `[6]` | deleting dtor（基类视图） | 析构时 | 沿用 donor |

> 代码里现有常量 `kFactoryGetTypeNameSlot=1 / kFactoryCreateSlot=3 / kFactoryValidateDefinitionSlot=5`
> 与此表一致，无需改。

**`Create` 的标准骨架**（`RequirementFactory<PlotImprovedResourceClassTypeMatches>::Create`，`RVA 0x625600`）：

```asm
mov  ecx, 138h                        ; 312 = 16(控制块) + 296(T)
call operator_new
mov  dword[eax+8],  1                 ; strong refcount
mov  dword[eax+12], 1                 ; weak refcount
lea  rcx, ??_7?$_Ref_count_obj_alloc@VT@@...@6B@   ; ← 唯一的类型相关符号
mov  [eax], rcx
memset(eax+16, 0, 128h)               ; 清零 T 本体（296）
call T::T(eax+16)                     ; 构造对象（写 vftable）
call std::_Do_enable<T, IRequirement>(eax+16, eax+8, eax)   ; RVA 0x8E0340
call SimpleRequirement::Initialize(eax+16, params)          ; RVA 0x8EF260
                                      ; 成功：out = {eax+16, eax}
                                      ; 失败：out = {0,0} 并销毁控制块
```

`_Do_enable`（`RVA 0x8E0340`，6 行）：把 `{object, control}` 写进
`enable_shared_from_this` 的 `weak_this`（即对象 `+0x08/+0x10`），weak 计数 +1。
**这一条让 `weak_this` 一定有效**，是插件里 weak 引用注册表能工作的根基。

**`ValidateDefinition`**（`RVA 0x882AB0`）：

```c
if (def && def->vt[2]() == MakeHash("<自己的类型名>")) return 0;
return 4;
```

返回 4 会走 `FailedToCreateRequirement` 日志分支。

### 3.4 实例层：`SimpleRequirement`

**构造**（`RVA 0x92EA60`）逐条写死前缀：

```asm
mov  [rcx+8],  0                     ; weak_this._Ptr
mov  [rcx+16], 0                     ; weak_this._Rep
lea  rax, ??_7SimpleRequirement@Requirements@GameEffects@@6B@    ; RVA 0xAA4C70
mov  [rcx], rax
mov  dword[rcx+18h], -1              ; +0x18  int
mov  byte [rcx+1Ch], 0               ; +0x1C  active = false
                                     ; +0x20/+0x28/+0x30 三个 shared_ptr = {0,0}
                                     ; +0x40  = 0（modifier context）
                                     ; +0x50  ProtoSignal 构造
mov  qword[rcx+50h], off_13F842A58   ; signal vftable
mov  dword[rcx+68h], 1               ; +0x68  state = NotMet
mov  qword[rcx+80h], 0               ; +0x80  std::string
mov  qword[rcx+88h], 15              ; +0x88  SSO cap
mov  byte [rcx+70h], 0
```

**基类前缀（全类族恒定，实测于 ctor / SetState / dtor 三处交叉验证）：**

| 偏移 | 成员 | 说明 |
|---|---|---|
| `+0x00` | vftable | |
| `+0x08` | `weak_this._Ptr` | `_Do_enable` 写入 |
| `+0x10` | `weak_this._Rep` | |
| `+0x18` | `int` = `-1` | 语义未明（疑为 instance id） |
| `+0x1C` | `bool active` | `Activate/Deactivate` 只改这一字节 |
| `+0x20` | `shared_ptr<IRequirementDefinition>` | `Initialize` 从 `params+0x08` 赋值 |
| `+0x28` | 同上 | 从 `params+0x18` |
| `+0x30` | 同上 | 从 `params+0x20` |
| `+0x40` | `void* modifierContext` | 所有 `Test` 都用它 QI subject |
| `+0x50` | `ProtoSignal`（32 字节） | `GetOnStateChanged()` 返回 `this+0x50` |
| `+0x68` | `RequirementState state` | `SetState` 写这里 |
| `+0x70` | `std::string`（32 字节） | dtor 析构 |
| `+0x90` | `bool reverse` | `PlotRequirement::Test` 读它取反 |
| `+0xA8` | — | **子类自有数据从这里开始** |

> `sizeof(SimpleRequirement)` = **0xA8**。子类大小各不相同
> （`PlotPropertyMatches` 192、`PlotImprovedResourceClassTypeMatches` 296 …）。
> 差异**全部在 +0xA8 之后**，用侧表可以完全躲开。

**基类虚表**（`RVA 0xAA4C70`，来自 PE 直读）：

| 槽 | RVA | 实测语义 |
|---|---|---|
| `[0]` | `0x8D4DF0` | `scalar deleting destructor` |
| `[1]` | `0x8EF260` | **`Initialize(params)`** |
| `[2]~[7]` | `0xBC970 / 0x215EF0 / 0x84DE90 / 0x586C80 / 0x8909C0 / 0x74300` | 未定（ICF 折叠名不可信） |
| `[8]` | `0x8F1A50` | `ForceState`（ICF） |
| `[9]` | `0x8F2060` | **`IsMet()`** = `(state & ~2) == 0` |
| `[10]` | `0x8F2B30` | `GetProgress` |
| `[11]` | `0x8F3030` | **`Activate()`** `mov byte[rcx+1C],1` |
| `[12]` | `0x8F3110` | **`Deactivate()`** `mov byte[rcx+1C],0` |
| `[13]` | `0x8F3390` | `IsActive()` |
| `[14]` | `0x3FA120` | 未定 |
| `[15]` | `0x8D4310` | **`GetOnStateChanged()`** `return this + 0x50` |
| `[16] / [17]` | `0x8F4130` | `GetInnerRequirementSets` |
| `[18]` | `0x8F4E40` | `References(shared_ptr)` |
| `[19]` | `0x8D6450` | `ToString` |
| `[20]` | `0x8972D0` | `return_0` |
| `[21]` | `0x9B1040` | **`OnInitialize`**，字节 `B0 01 C3` = `return true` |
| `[22]` | `0x9B0F88` | **`Test`**，字节 `FF 25 7A 66 00 00` = `jmp qword ptr [rip+0x667a]`（IAT thunk；推断为 `_purecall`） |

> **`[22]` 是 `_purecall` 这一点很关键**：`SimpleRequirement` 是抽象基类，
> `Test` 本来就该由每个具体类实现。所谓「复制 donor 整张 vtable 再换槽」
> 其实是绕路 —— 正确姿势是**复制基类 vtable，只实现 `[21]` / `[22]`**。
>
> 不要信 `rva_to_symbol` 对 `0x9B1040` 的名字（它说那是
> `GetMapTemperatureDefinitions`）。以字节为准。

**`Initialize`（`RVA 0x8EF260`）的时序 —— 最容易踩的坑：**

```c
shared_ptr::operator=(this+0x20, &params[0x08]);   // def
shared_ptr::operator=(this+0x28, &params[0x18]);
shared_ptr::operator=(this+0x30, &params[0x20]);

if (!this->vt[21](this, params)) return false;     // (1) OnInitialize：解析参数
                                                   //     自定义字段在这一步写入

if (def->vt[11]()) {                               // IsTriggered
    this[0x1C] = 1;                                //   active
    this[0x68] = 1;                                //   state = NotMet
    return true;
}
if (!active) return true;
v6 = this->vt[22](this);                           // (2) 第一次 Test
if (def->vt[8]()) v6 = {0→1,1→0,2→3,3→2,其它→1}[v6];   // IsInverse 映射
this[0x68] = v6;
if (def->vt[11]() && this[0x68] == 0) this[0x68] = 4;  // Triggered 脉冲
```

**顺序：先 `OnInitialize`（写自有字段），后 `Test`。**
所以「`Create` 返回后再写字段」是不安全的 —— 第一次 `Test` 已经在
`Initialize` 里发生了。现有代码的 `PendingRouteIndexScope` / `g_pendingRouteIndex`
就是在补这个窗口。

### 3.5 参数层：`RequirementParameters` → `ArgumentProcessor`

`params` 不是普通结构体：

| 偏移 | 内容 |
|---|---|
| `+0x00` | `IModifierObject*`（modifier 侧 context，即 subject 来源） |
| `+0x08` | `shared_ptr` → `{context, definition, requirementDef}` |
| `+0x18` | `shared_ptr`（同上第二项） |
| `+0x20` | `shared_ptr`（第三项） |
| `+0x28` | `{void* context, Instance*}` |

**标准解析流程**（以 `PlotTerrainTypeMatches`，`RVA 0x805A00` 为例）：

```c
defAccessor = *(void**)(params + 0x08);
argRange    = defAccessor->vt[3]();                    // GetArguments()
proc[0x00]  = &ArgumentProcessor::vftable;             // RVA 0xAA39E0
proc[0x08]  = argRange;
shared_ptr::operator=(proc + 0x10, params + 0x18);     // RAII，必须配对释放
index = ArgumentProcessor::GetDefinitionIndex<Terrain>(proc, name, GetTerrainDefinitions(), -1);
this[0xA8]  = index;
// 离开作用域：释放 proc+0x10 的 shared_ptr
```

**两条取值路径：**

| API | 用途 | 符号 |
|---|---|---|
| `GetStringValue(proc, outStr, {name,name+len}, fallback)` | 拿字符串（枚举名、属性名） | `RVA 0x9565C0` |
| `GetDefinitionIndex<T>(proc, name, collection, fallback)` | **直接给定义表下标** | 每种 T 一个实例化，见下 |

`GetDefinitionIndex` 在 IDB 里**每种定义类型各一份**，全部可按符号名解析：
`Building` / `District` / `Feature` / `Improvement` /
`Project` / `UnitOperation` / `Leader` / `Difficulty` /
`Government` / `GreatPersonIndividual` / `Happiness` /
`GovernorPromotion` / `RandomEvent` / `Resolution` / `Unit` …

> 现有 route 实现自己遍历 `GetRouteDefinitions()` 再 `strcmp`，
> 实际上 `GetDefinitionIndex<T>` 已经覆盖这件事，**可以删掉硬编码 fallback**。

### 3.6 状态层：`RequirementState`

| 值 | 语义 | 依据 |
|---|---|---|
| `0` | Met | `IsMet`: `(state & 0xFFFFFFFD) == 0` |
| `1` | NotMet | 同上 |
| `2` | Met（反向编码） | 同上，`2 & 0xFFFFFFFD == 0` |
| `3` | NotMet（反向编码） | 同上 |
| `4` | **Triggered（瞬时脉冲）** | `RequirementChangedState` 里专判 `a2 == 4` |

> `2/3` 的语义是从 `IsInverse` 的映射表 `{0↔1, 2↔3}` 推出来的，
> **没有独立枚举符号佐证**。

**`SetState(state, notify)`**（`RVA 0x9755E0`）：

```c
if (!active) return;                            // +0x1C
old = this[0x68];
if (def->vt[8]()) state = {0→1,1→0,2→3,3→2,其它→1}[state];   // IsInverse
this[0x68] = state;
if (def->vt[11]() && this[0x68] == 0) this[0x68] = 4;        // Triggered
if (notify && (old != this[0x68] || this[0x68] == 4))
    this[0x50].Dispatch(this);                  // → 订阅者
```

三个要点：

1. `active == false` 时**完全静默** —— 没 Activate 的 requirement 不产生广播。
2. **只有 `old != new` 或新值 `== 4` 才派发**。重复设同值不刷新；Triggered 可重复派发。
3. `IsInverse` 在这里**再做一次**映射，实现方按「0 = Met」直写即可。

**`Invalidate()`**（`RVA 0x95C140`，起点已核实）：

```c
if (!active) return;
SetState(this->vt[22](this), /*notify*/1);
```

这是引擎自带的「重新测试 + 广播」原语，**插件不需要自己拼 `Test + SetState`**。
现有两个模块手写的「Test→SetState」组合应全部替换成它。

### 3.7 集合层：`SimpleRequirementSet`

**构造**（`RVA 0x92EBA0`）：

| 偏移 | 成员 |
|---|---|
| `+0x00` | vftable（`RVA 0xAA49D8`） |
| `+0x08 / +0x10` | `weak_this` |
| `+0x18` | `int = -1` |
| `+0x20 / +0x28 / +0x30` | 三个 definition `shared_ptr` |
| `+0x40` | subject `shared_ptr<IModifierObject>` |
| `+0x50` | `RequirementState state = 1` |
| `+0x58` | `ProtoSignal`（32 字节） |
| `+0x70` | `vector<shared_ptr<IRequirement>>`（子 requirement 表） |
| `+0x88` | `vector<Message::Handle>`（订阅句柄） |
| `+0xA0` | `std::string` |

**虚表**（`RVA 0xAA49D8`，**只有 `[0]~[20]` 可信**）：

| 槽 | RVA | 函数 |
|---|---|---|
| `[0]` | `0x8C95E0` | deleting dtor（ICF 名 `TestAny`） |
| `[1]` | `0x84C2B0` | **`Initialize(params)`** |
| `[2]` | `0x84C880` | **`Attach()`** |
| `[3]` | `0x84CC10` | `Detach()` |
| `[4]~[8]` | — | 未定 |
| `[9]` | `0x84E260` | `GetProgressWeight` |
| `[10]` | `0x84E4D0` | **`IsMet()`** `(this[0x50]&~2)==0` |
| `[11]` | `0x3FA120` | 未定 |
| `[12]` | `0x84F690` | `IsTriggered()` |
| `[13]` | `0x850150` | `ResetTrigger()` |
| `[14]~[18]` | `0x8505C0 … 0x8520B0` | `GetRequirements / Has / References / ToString` 等 |
| `[19]` | `0x8972D0` | `return_0` |
| `[20]` | `0x9B0F88` | **`AggregateTest`（推断为纯虚）** `jmp qword ptr [rip+0x667a]` |

> `[20]` 在 `SimpleRequirementSet` 上是 `_purecall`，由
> `TestAll` / `TestAny` 实现。`TestAll` vtable `RVA 0xA90058`、
> `TestAny` `RVA 0xA99D80`。

**`Initialize`**（`RVA 0x84C2B0`）：把 SQL 里列出的 requirement 名字实例化：

```c
shared_ptr::operator=(this+0x20/0x28/0x30, params+8/0x18/0x20);
defs = this[0x20]->vt[3]();                        // GetRequirementDefinitionRange
for (each def in defs) {
    RequirementSystem::GetRequirement(&tmp, def->vt[1]());   // RVA 0x9550B0
    this[0x70].push_back(tmp);
}
```

**`Attach`**（`RVA 0x84C880`）—— 整个体系的事件引擎：

```c
for (each req in this[0x70]) {
    signal = req->vt[15]();          // GetOnStateChanged → req+0x50
    signal.AddBefore(lambda(set, req, old, new) {
        set->RequirementChangedState(new);          // RVA 0x974A30
    });
    this[0x88].push_back(handle);    // Detach 时注销
}
```

**聚合**（`RVA 0x974A30`）：

```c
aggregate = this->vt[20](this);                      // TestAll / TestAny
if (aggregate ∈ {0,2} && newState == 4) {            // 触发型
    this[0x50] = 4;  dispatch();  this[0x50] = 0;    // 一帧脉冲
} else {
    old = this[0x50];
    this[0x50] = aggregate;
    if (aggregate != old) dispatch();
}
```

### 3.8 消费层：`DynamicModifier`

**OwnerRequirementSet**（`RVA 0x9793C0`）—— 决定 Modifier 本身开关：

```c
if (m_IsDisabled) return;
if (!m_OwnerRequirementSet
    || m_OwnerRequirementSet->vt[10]()      // IsMet
    || m_OwnerRequirementSet->vt[12]()) {   // IsTriggered
    if (m_IsActivated)
        m_Effect->vt[3](m_id);  TrackSubjectsFromCollection();  m_Effect->vt[4](m_id);
    else
        Activate();
} else {
    Deactivate();
}
```

**SubjectRequirementSet**（`RVA 0x97C520`）—— 决定对**某个具体主体**是否施加：

```c
subject = a2->vt[8]();                            // GetSubject()
node    = m_TrackedSubjects.lower_bound(subject);
if (node valid && (!subject || subject->vt[22]() == 0))
    CheckApplyEffects(node + 48);
```

**最终落地**：`DynamicModifier::ApplyEffect`（`RVA 0x764D60`）只调 effect 的 `[5]`：

```asm
mov  rcx, [rbp+1B8h]      ; DynamicModifier+0x1B8 = IModifierEffect*
mov  rdx, r14             ; &shared_ptr<IModifierObject> subject
mov  r8d, [rbp+0E8h]      ; int run
call qword ptr [rax+28h]  ; vtable[5] Apply
```

---

## 四、三条完整时序

### 4.1 开局：SQL → 实例

```
RequirementLibrary ctor (0x92E010)
  └─ Registry::GetTypes() (0x626740) → hash 快照

加载 Gameplay.sql
  └─ Requirements 行 → SimpleRequirementDefinition(TypeId = MakeHash(type))

RequirementSystem::AddRequirementDefinition (0x763560)
  └─ 存 unordered_map<string, shared_ptr<def>>

RequirementSystem::GetRequirement (0x9550B0)
  ├─ def     = GetRequirementDefinition(name)              (0x9555E0)
  ├─ factory = RequirementLibrary::GetRequirementFactoryByType(def->vt[2]())   (0x955680)
  ├─ factory->vt[3](out, &params)                          ← Create
  │    ├─ operator_new(16 + sizeof(T))
  │    ├─ T::T()   → 写 vftable
  │    ├─ _Do_enable → weak_this                           (0x8E0340)
  │    └─ SimpleRequirement::Initialize                    (0x8EF260)
  │         ├─ 三个 shared_ptr 赋值
  │         ├─ vt[21] → OnInitialize（解析参数）
  │         └─ vt[22] → 第一次 Test → 写 +0x68
  └─ 返回 shared_ptr

SimpleRequirementSet::Initialize (0x84C2B0) → 对每个子 requirement 调 GetRequirement
SimpleRequirementSet::Attach     (0x84C880) → 订阅 req+0x50
```

### 4.2 数据变化：刷新

```
游戏逻辑改动数据（玩家属性 / 建路 / 地形 …）
  └─ 某个原生函数
       └─ SimpleRequirement::Invalidate          (0x95C140)
            ├─ if (!active) return
            ├─ state = vt[22](this)              // Test
            └─ SetState(state, 1)                (0x9755E0)
                 ├─ IsInverse 映射
                 ├─ +0x68 = state
                 └─ if (old != new || new == 4) → +0x50.Dispatch()
                      └─ SimpleRequirementSet::RequirementChangedState  (0x974A30)
                           ├─ vt[20] 重算聚合
                           └─ 变化则 +0x50.Dispatch()
                                └─ DynamicModifier::On{Owner,Subject}…   (0x9793C0 / 0x97C520)
```

### 4.3 效果落地

```
OwnerSet 变化 → Activate / Deactivate
                  └─ Effect::[5] Apply / [6] Remove

SubjectSet 变化 → 找 TrackedSubject
                  └─ CheckApplyEffects → Effect::[5]
```

---

## 五、为什么可以不要 donor

### 5.1 借 donor 时被锁死的三样

以 `RequirementFactory<PlotImprovedResourceClassTypeMatches>::Create`（`RVA 0x625600`）为例，
所有原生 `Create` 都是一个模板：

1. **对象大小** —— `operator_new(16 + sizeof(T))`
2. **T 的 vtable** —— 构造时写死
3. **`_Ref_count_obj_alloc<T>` 控制块 vtable** —— 名字带 T

前两样显然随 T 变。**第三样才是真正卡住的地方**：
`_Ref_count_obj_alloc` 的 mangled 名带 `\0` 修饰符，IDA 把它拆成匿名符号，
`_Destroy` / `_Delete_this` **无法按名解析**（实测在 IDB 里查不到类型级符号）。

### 5.2 但它只有 2 个虚槽

`_Ref_count_obj_alloc<T>::_Destroy`（实测 `0x13f4455e0` / RVA `0x6255E0`）：

```c
void _Destroy() { ((T*)(this + 16))->~T(); }
```

`_Delete_this`：`_aligned_free(this)`。

`shared_ptr` 只会读 `+0x08`(strong) / `+0x0C`(weak) 两个引用计数，
计数归零时调 `vtable[0]` / `vtable[1]`。**它从不检查控制块类型。**

所以自建控制块是安全的：

```cpp
void CtrlDestroy(void* ctrl) { CallSimpleRequirementDtor((char*)ctrl + 16); }
void CtrlDelete (void* ctrl) { AlignedFree(ctrl); }
void* kCtrlVtable[2] = { &CtrlDestroy, &CtrlDelete };
```

### 5.3 于是「不选 donor」的模板长这样

**Create：**

```cpp
void* buf = g_opNew(16 + 0xA8);
*(uint32_t*)(buf + 0x08) = 1;                  // strong
*(uint32_t*)(buf + 0x0C) = 1;                  // weak
*(void**)buf = kCtrlVtable;                    // 自建控制块
memset(buf + 16, 0, 0xA8);
g_simpleReqCtor(buf + 16);                     // RVA 0x92EA60
g_doEnable(buf + 16, (char*)buf + 8, buf);     // RVA 0x8E0340
if (!g_simpleReqInitialize(buf + 16, params)) { release; return; }
// out = { buf + 16, buf }
```

**实例虚表**：复制基类 `??_7SimpleRequirement@Requirements@GameEffects@@6B@`
（`RVA 0xAA4C70`，mangled 可用），只覆盖两个槽：

| 槽 | 原生 | 换成 |
|---|---|---|
| `[21]` | `return true`（`0x9B1040`） | 分发：查 type hash → `module->parse` |
| `[22]` | IAT 跳板（推断 `_purecall`，`0x9B0F88`） | 分发：查 type hash → `module->eval` |

`[-1]` RTTI 用基类自带的（对象**本来就是** `SimpleRequirement`，不需要 T 的 RTTI）。

**每个 requirement 只剩 30~50 行：**

```cpp
static const RequirementModule kMyReq = {
    "REQUIREMENT_MY_THING",        // typeName
    ParseMyArgs,                   // params → 侧表
    EvalMyThing,                   // req + ctx → 0/1
    { "GameCore::Map::Route::Builder::SetRouteType_1", nullptr },  // 刷新点
};
```

### 5.4 方案对比

| 做法 | 依赖 | 风险 | 评价 |
|---|---|---|---|
| 借 donor `Create` + 换 3 槽（**现状**） | 选一个功能相似的 T | 换需求就要换 donor；对象大小被锁死；两个模块 vtable 策略还不一致 | 已踩过 |
| **自建 Create + 基类 vtable + 自造控制块** | 3 个基类符号 + 2 个自写虚函数 | 中：`sizeof(SimpleRequirement)` 若随版本变化，`memset` 会越界 | **推荐** |
| 完全自建 T + 自造 vtable | 无 | 23 槽里有 `ProtoSignal`、三个 `shared_ptr`、状态机，`GetProgress/ToString/References` 都可能被调，`return_0` 兜底风险大 | 不必要 |

> `sizeof` 风险可消：`0xA8` 是从 dtor 访问 `+0x70` 的 string 得到的确切下界，
> 且子类差异全在 `+0xA8` 之后。用户数据全放侧表就不存在越界写。

---

## 六、现存代码盘点（改造范围）

| 文件 | 行数 | 现状 |
|---|---|---|
| `dll/GameplayExtension/CustomRequirement/PlayerPropertyMatches.cpp` | 1114 | 玩家属性阈值；装 4 个 hook |
| `dll/GameplayExtension/CustomRequirement/PlotRouteTypeMatches.cpp` | 973 | 地块道路；装 3 个 hook |
| `dll/GameplayExtension/CustomRequirement/CustomRequirement.h` | 21 | 两组 Init/Shutdown 声明 |
| `dll/GameplayExtension/CustomRequirement/README.md` | 374 | 已写成「新增 Requirement 通用指南」**（文档有、代码没落地）** |

两个 cpp 里约 **400 行逐字重复**：

- `SymbolSpec` + `ResolveSpec`
- `WeakRequirementRef` 注册表：`PruneExpired` / `TryLock` / `Track` / `Release` / `Snapshot` / `Clear`
- `FindFactoryObjectByTypeName`
- `BuildVtable` / `PushFactory`
- `GetDefinitionTypeHash` / `QueryInterface`
- `ArgumentProcessor` 拼装

### 6.1 现有符号表（写模板时直接沿用）

`PlayerPropertyMatches.cpp`：

| 名字 | RVA |
|---|---|
| `Registry<IRequirementFactory>::GetTypes` | `0x626740` |
| `RequirementFactory<PlotPropertyMatches>::Create` | `0x8813F0` |
| 同上 `GetTypeName` | `0x880090` |
| 同上 `ValidateDefinition` | `0x882AB0` |
| `PlotPropertyMatches::OnInitialize` | `0x8F4A30` |
| `PlotPropertyMatches::Test` | `0x8F5060` |
| `SimpleRequirement::SetState` | `0x9755E0` |
| factory vftable | `0xA8BBA0` |
| `PlotPropertyMatches` vftable | `0xA6BDD0` |
| `IPlayerInterface` GUID | `0xA9A4F8` |
| `MakeHash` | `0x606270` |
| `ArgumentProcessor::GetStringValue` | `0x9565C0` |
| `ArgumentProcessor` vftable | `0xAA39E0` |
| `operator_new` | `0x990900` |

`PlotRouteTypeMatches.cpp`：

| 名字 | RVA |
|---|---|
| `PlotTerrainTypeMatches::TestPlot` | `0x806750` |
| `PlotRequirement::Test` | `0x7EDDA0` |
| `Route::Builder::SetRouteType_1` | `0x361670` |
| `GetRouteDefinitions` | `0x7D1760` |
| `IPlotInterface` GUID | `0xA9A508` |

> 注意：`kSymPlayerPropDispatch` 那条 demangled 名是手工拼的，不是
> `rva_to_symbol` 的输出，**违反 AGENTS.md 第一节**。改造时应换成
> `rva_to_symbol -gamecore 0x375C80` 的真实 mangled。
> 同理 `kSymSharedPtrAssign`（`"GameEffects::IModifierDefinition>::operator="`，
> 只有尾巴）与 `kSymArgFindIf`（`"_lambda_..._>"`）也是碎片名。

### 6.2 现有偏移常量

| 常量 | 值 | 归属 |
|---|---|---|
| `kOffActive` | `0x1C` | 基类（两处重复定义） |
| `kOffModifierContext` | `0x40` | 基类（两处重复） |
| `kOffKeyHash` | `0xB8` | `PlotPropertyMatches` 自有 |
| `kOffMinimum` | `0xBC` | `PlotPropertyMatches` 自有 |
| `kRouteTypePlotOffset` | `0x47` | **Plot 对象**，不是 requirement |
| `kRouteTypeRequirementOffset` | `0xA8` | `PlotTerrainTypeMatches` 自有 |
| `kPlayerPropsOffset` | `0x518` | **Player 对象** |
| `kGameEditSignalHubOffset` | `0x280` | Game 对象 |
| `kPlayerPropSignalOffset` | `0x960` | Game 对象 |

### 6.3 顺手该修的 4 处

1. `PushFactory` 只 `memcpy` 0..5，而原生工厂 vtable 有 **7 槽**，建议扩到 `-1..6`。
2. `Hook_RouteValidateDefinition` / `Hook_RouteGetTypeName` 把类型名字面量硬编码了两遍
   （还有一处已抽成常量），模板里应从 module 结构体取。
3. route 的 4 条 vanilla 硬编码 fallback（`ROUTE_ANCIENT_ROAD` 等）可以删 ——
   `GetDefinitionIndex<Route>` 已覆盖。
4. `README.md` 第 5 节说「route requirement 不替换实例 vtable」，但两个模块的实际
   vtable 策略并不一致，文档与代码需对齐。

---

## 七、模板分层设计

**Layer 1 — 完全通用的内核（一份，约 350~400 行）**

```
SymbolSpec + ResolveSpec
Registry 访问 / factory vtable 构建 / 幂等 PushFactory
MakeHash / type-hash 表
Weak 引用注册表（+8/+16、prune、snapshot、SRWLock）
type-hash → Handler 分发（Test / OnInitialize 每个原生地址只装一次 detour）
Invalidate 刷新
ArgumentProcessor 解析 helper（RAII shared_ptr）
OnUnload 清理
```

**Layer 2 — 每个 requirement 一份声明（40~80 行）**

```cpp
struct RequirementModule {
    const char* typeName;                          // REQUIREMENT_XXX
    bool (*parse)(void* params, void* instance);   // 参数 → 侧表
    int  (*eval)(void* req);                       // → 0/1
    const char* refreshHooks[4];                   // 数据变化时挂哪个原生函数
};
CustomRequirement_Register(api, &module);
```

**Layer 3 — 必须手写，不可通用**

- subject 怎么拿：`IPlayerInterface` GUID + `vt[1]`；`IPlotInterface` GUID + `vt[0]`
- 数据在哪：`player+0x518` / `plot+0x47`
- 什么事件让结果变：属性 Dispatch + Lua `SetProperty` / `SetRouteType`

---

## 八、待验证清单

### P0 — 决定方案成立与否

| # | 问题 | 怎么验 | 失败后果 |
|---|---|---|---|
| 1 | 自建控制块能否被 `shared_ptr` 正确管理 | 写 `REQUIREMENT_SMOKE_ALWAYS_MET`（eval 恒返回 Met），跑通「注册 → 实例化 → Test → SetState → Modifier 生效」 | 控制块布局猜错，退回借 donor |
| 2 | `OnInitialize` 时侧表 entry 必须先建好 | 桩里故意在 `Initialize` 之后才写侧表，看第一次 `Test` 是否读到空 | 时序约定要写成硬性约束 |

### P1 — 决定要不要重写现有模块

| # | 问题 | 怎么验 |
|---|---|---|
| 3 | `Invalidate` 能否替代现有 `Test + SetState` | 桩里只调 `Invalidate`，看状态是否正确广播 |
| 4 | 同址 detour 是否需要按 type hash 分发 | 两个模块现在各自 detour 同一 `PlotRequirement::Test`，链式叠加是否可控 |

### P2 — 锦上添花

| # | 问题 | 怎么验 |
|---|---|---|
| 5 | `RequirementLibrary+0x38` 是不是运行期注册通道 | 在 IDB 里搜 Xref：现在**没有任何原生代码写入**。若能确认只读，就必须保持 `OnLoad` 时机 |
| 6 | `+0x18` 的 `int = -1` | 同上，无写入点，存侧表即可 |
| 7 | `2/3` 两个状态值的独立语义 | 找 `RequirementState` 枚举符号，或从 Lua `lGetRequirementSetState` 的返回值反推 |

---

## 九、取证教训（重要，避免重复踩）

| # | 坑 | 表现 | 规避 |
|---|---|---|---|
| 1 | IDA 会给未定义区域**贴假符号名** | `0x9B1040` 被叫作 `GetMapTemperatureDefinitions`，反编译成 `return true` | **虚表一律读 PE、看字节**，不看 IDA 名字 |
| 2 | `rva_to_symbol` 的答案也可能来自符号库猜测 | 同上；`0x9B0F88` 被叫 `ActivateVolcanoes::Apply`，实际是 IAT 跳板 | 字节证伪：`B0 01 C3` = `return true`；`FF 25` = 跳板 |
| 3 | ICF（代码折叠）让虚槽反查到别的类 | 基类 `[2]~[7]` 全是无关类名 | 虚槽语义看「位置 + 谁调用」，不看类名 |
| 4 | 虚表里**混着字符串数据** | `SimpleRequirement[23]+` 是 `0x4D45524955514552`（ASCII `REQUIREMEN`） | 读虚表时判断「值是否落在 .text」，否则已到边界 |
| 5 | 把 RVA 和 VA 混用 | 一度误以为 `0x7D1040` 是基类 `OnInitialize` | 一律先 `VA - 0x13ee20000` 再写 |
| 6 | `instance_list` 传参会报错 | `unexpected parameters: ['instance_id']` | 该工具**无参数** |
| 7 | `entity_query` 的 `names` kind 报 SQLite 错 | `dictionary update sequence element #0 has length 5` | 改用 `func_query` / `list_funcs` |
| 8 | `func_query` 的 `filter` 是 glob，不是 regex | `*Requirements::*` 只返回 3 条 | 用 `name_regex` |
| 9 | `lookup_funcs` 只查函数，不查 vtable / 数据 | `??_7...@@6B@` 返回 `Not a function` | vtable 用 `rva_to_symbol` 反查，或直读 PE |
| 10 | **按自己的结构体去读别的工厂对象** | 遍历 `Registry<IRequirementFactory>` 时读 `factory+0x08` 当模块指针 → `0xC0000005`，整个插件被 Loader 隔离 | 原生工厂对象**只有 8 字节 vtable**。识别类型只能走虚表槽 `[1] GetTypeName`；不要在别人的对象上套自己的布局 |
| 11 | **虚表槽留 nullptr** | 工厂虚表槽 `[2]` 留空 → `DatabaseWriter::WriteRequirementData` 的 `call [rax+10h]` 跳到 0（DEP），游戏当场崩 | 建虚表时先**整张铺满 return_0 桩**再覆盖；"引擎大概不调"不能当成留空的理由 |

---

## 十、下一步

**推荐顺序（A → B）：**

**A. 自建 Create 验证桩**（半天）

写 `REQUIREMENT_SMOKE_ALWAYS_MET`：
- 不依赖任何游戏数据，`eval` 的结果由 SQL 参数决定返回 Met 还是 NotMet
- 跑通「注册 → 实例化 → Test → SetState → Modifier 生效」全链路
- **成功即证明 donor 可以彻底不要**；失败也能立刻区分是控制块、vtable 还是时序问题

**B. 按新模板重写现有两个模块**（视 A 的结果）

- 抽通用内核，两个 module 各压到 80 行左右
- 删掉约 1800 行重复代码
- 完整做一次游戏内验证（进对局 → 触发 → 存档 → 回主菜单 → 读档 → 再触发）

---

## 十一、A 步落地记录（自建 Create 验证桩）

> 2026-11-17。范围 = 第十节的 A：先证明「不要 donor」这条路走得通。B（重写两个旧模块）未开始。

### 11.1 新增/改动的文件

| 文件 | 作用 |
|---|---|
| `dll/GameplayExtension/CustomRequirement/RequirementCore.h` | Layer 1 对外契约：`RequirementModule` + Register / Shutdown / Invalidate / MakeHash |
| `dll/GameplayExtension/CustomRequirement/RequirementCore.cpp` | Layer 1 实现：工厂虚表、实例虚表、自建控制块、Registry 插入 |
| `dll/GameplayExtension/CustomRequirement/SmokeRequirement.cpp` | Layer 2 声明：`REQUIREMENT_SMOKE_ALWAYS_MET` / `_NOT_MET`（后者是阴性对照） |
| `dll/GameplayExtension/CustomRequirement/CustomRequirement.h` | 加 `CustomRequirement_InitSmoke` / `ShutdownSmoke`；文件头区分新旧两代实现 |
| `dll/dllmain.cpp` | 与两个旧模块同批调 `InitSmoke`（必须在 OnLoad 里，早于 RequirementLibrary 构造） |
| `.vcxproj` / `.filters` | 登记两个新 cpp + 一个 h |
| `Civ6Mod/Data/Gameplay.sql` | C 段：两条 Requirement、两个 Set、两个挂在 `TRAIT_LEADER_MAJOR_CIV` 上的 `MODIFIER_PLAYER_ADJUST_PROPERTY` |
| `Civ6Mod/Script/Effects.lua` | 玩家 0 首回合激活时打印 Builder / Settler 数量 |

### 11.2 关键实现决定

1. **对象大小 `0xA8 + 8`**，`+0xA8` 存模块指针。基类析构不碰这段，原生字段一个没动。
2. **所有自定义 Requirement 共用一张实例虚表**（模块身份在 `+0xA8`），只有两个共享 thunk：`ForwardOnInitialize` / `ForwardTest`；不用每个类各建一份。
3. 工厂对象 16 字节 `{vtable, ModuleEntry*}`（原生只有 8 字节 vtable）。引擎只经 vtable 调它，多出来的 8 字节给分发用。
4. 控制块顺序与原生一致：强引用归零 → `[0]`（模块 `onDestroy` → `??1SimpleRequirement`）；弱引用归零 → `[1]`（`_aligned_free` 整块）。`_Delete_this` 里**不重复**调 `_Destroy`。
5. `ExtendArguments`（槽 4）返回 `true`：参数全部由模块在 `parseArgs` 里自取，没有必填默认值。
6. `Create` 失败路径逐条对齐原生：`out={0,0}` → 强引用归零 → 弱引用归零 → 释放。

### 11.3 游戏内验证（P0）

1. 部署 `x64/Release/Civ6BasePlugin_GameCore.dll`（Mod 的 `Binaries/Win64/Plugins/GameCore/`），开启该 mod，进对局。
2. 日志应依次出现：
   - `CustomRequirement: engine ready (ctor=... init=... dtor=... enable=... types=... vtable=...)`
   - `CustomRequirement: registered REQUIREMENT_SMOKE_ALWAYS_MET hash=0x........`
   - `CustomRequirement: smoke OnInitialize instance=0x... definition=0x........`
   - `CustomRequirement: smoke first Test instance=0x... definition=0x...... state=0`（NOT_MET 那条是 `state=1`）
3. 界面直接可见（Civ6 开局**没有城市**，所以判定物只能是玩家级每回合收益）：**金币每回合 +100** —— 国库与顶栏收入每回合涨 100；阴性对照下**文化不该也 +100/回合**（Lua 侧同时打印 `PASS ALWAYS_MET …` / `PASS ALWAYS_NOT_MET …`）。

   两路信号互为对照，四种现象分别说明什么：

   | 现象 | 说明 |
   |---|---|
   | 金币涨 / 文化不涨 | 全对：Requirement 走通，且阴性对照没有误判 |
   | 金币涨 / 文化也涨 | Modifier 机制没问题，是 `eval` 把 `ALWAYS_NOT_MET` 判成了 Met |
   | 金币不涨 / 文化不涨 | 看 C++ 日志：有 `smoke first Test ... state=0` 就是 Modifier/RequirementSet 侧；没有就是 Create/Test 链本身 |
   | 金币不涨 / 文化涨 | 两个 Set 挂反了或 Modifier 配错 |
4. 失败分支怎么读：
   - 只有 engine ready、没有 registered → Registry 满或 `GetTypes` 解析失败（日志写明了）。
   - 有 registered、没有 OnInitialize → 定义没被实例化：`ValidateDefinition` 返回了 4（日志里有 mismatch 与两个哈希），或 SQL 的 RequirementType 哈希对不上。
   - 有 OnInitialize、Test 打 `ordering broken` → `OnInitialize`/`Test` 时序被破坏，停下查，不要继续。
   - Test 正常但 Lua 属性是 0 → 问题在 Modifier / RequirementSet 侧，不是 Create。

### 11.4 P0 / P1 / P2 状态更新

- **P0-1（控制块）**：已落地实现，等一次进对局确认；退回 donor 的预案不需要了。
- **P0-2（侧表先于 Test）**：`SmokeRequirement.cpp` 里 `parseArgs` 先登记、`eval` 后读；读不到就打 `ordering broken`，这条日志就是该问题的判据。
- **P1-3（Invalidate）**：`RequirementCore_Invalidate()` 已提供，B 步替换两个旧模块时用。
- **P1-4（同址 detour）**：新模板**不需要 detour** —— 实例虚表 `[21]/[22]` 直接落地。旧模块的 detour 保留到 B 步。
- **P2-6（`+0x18` 的 `int = -1`）**：侧表方案不碰它，保持原样。

### 11.7 机制下沉到 Loader（2026-11-18 实现）

> 完整设计（分层、ABI、内存布局、虚表策略、错误处理、取舍）见
> [DESIGN_RequirementRegistry.md](DESIGN_RequirementRegistry.md)。本节只留结论与入口。

> 结论：Requirement 的注册机制已经和 Effect 一样进 Loader 了。插件侧从 526 行机制代码
> 变成 **~90 行声明**（其中一半是注释）。

#### ABI（`common/HookAPI.h`，Loader 与插件仓库两份同步）

```c
typedef struct RequirementDesc {
    uint32_t    structSize;    // sizeof，兼作 ABI 哨兵
    const char* typeName;      // SQL 里 Requirements.RequirementType
    uint32_t    objectSize;    // 插件私有数据字节数（从实例 +0xA8 起），0 = 只用基类
    uint32_t    _reserved;
    bool (*Initialize)(void* self, const void* params);  // 槽 [21]
    int  (*Evaluate)(void* self);                        // 槽 [22]，0 = Met / 1 = NotMet
    void (*Destroy)(void* self);                         // 可选
} RequirementDesc;
```

新增一个入口（`kGameCore` 类别，追加在 `HOOK_API_LIST` 末尾）：

| 入口 | 作用 |
|---|---|
| `RegisterRequirement(desc)` | 注册。必须在 OnLoad 里调（Library 构造时拍哈希快照） |

读 SQL 参数不占 ABI 入口：与 Effect 一致，走 Civ6SDK 的 `RequirementParameters::GetString`（插件侧）。

Loader 版本抬到 **1.5.0**。追加槽对旧插件无影响（它们按自己的编译期布局解析表），新插件必须用新头文件重编。

#### Loader 代做的部分（`DllLoaderRuntime/RequirementRegistry.cpp`，约 600 行）

1. 解析 9 条引擎符号（ctor / Initialize / 析构 / `_Do_enable` / `Registry<IFactory>::GetTypes` /
   基类虚表 / ArgumentProcessor 三件套），失败只关功能不崩。
2. 建共享实例虚表：复制基类 23 槽，只换 `[21]` / `[22]`；按对象反查条目（条目指针放在
   控制块与对象之间那一格，`object = ctrl + 32`）。
3. 自建控制块（16 字节头 + 2 槽虚表），`_Delete_this` 只 `_aligned_free`、不重复析构。
4. 工厂虚表 7 槽**全部填满**（未实现的填 `return_0` 桩）。
5. `Create`：`_aligned_malloc(32 + 0xA8 + objectSize)` → 控制块 → 基类 ctor → 换实例虚表 →
   `_Do_enable` → `Initialize`；失败路径与原生逐条一致。
6. 注册表插入：容量检查 + 按虚表 `[1] GetTypeName` 查重（**不读别人的私有字段**）。
7. 整个 `Register` 与参数读取各自套 `__try/__except`：坏指针只让这一个模块失败，
   不会连累整个插件被 Loader 隔离。

#### 插件侧现在只写这些（`SmokeRequirement.cpp`）

```cpp
struct SmokeState { int32_t metState; };            // 私有数据从实例 +0xA8 起

bool Initialize(void* self, const void* params) {
    char value[32]{};
    GetStringArg(params, "Met", value, sizeof(value));  // 走 SDK RequirementParameters::GetString
    StateOf(self)->metState = (value[0] == '0') ? 1 : 0;
    return true;
}
int Evaluate(void* self) { return StateOf(self)->metState; }

const RequirementDesc kAlwaysMet{ sizeof(RequirementDesc),
    "REQUIREMENT_SMOKE_ALWAYS_MET", sizeof(SmokeState), 0, &Initialize, &Evaluate, nullptr };
```

两个 requirement 共用同一份回调，差异只在 SQL：`RequirementArguments` 里 `Met=1` / `Met=0`。

#### 硬约束（写新 requirement 时照做）

- **只能在 OnLoad 里注册**：`RequirementLibrary` 是一次性哈希快照，之后进的工厂查不到。
- 私有数据只从 `+0xA8` 起，长度必须如实写进 `objectSize`；不要碰基类字段。
- `Initialize` 是第一次 `Evaluate` **之前**唯一的初始化机会（引擎在 Initialize 里紧跟着 Test）。
- `params` 出了 `Initialize` 就失效，参数必须当场抄进私有区。
- `Destroy` 里不要释放 `self`，内存归 Loader。

### 11.5 已知未解 / B 步的前置

- **`GetStringValue` 的调用约定已核实：旧模块的四参数写法是对的。**
  `0x9565C0` 的头几条指令是 `movups xmm0,[r8]`（r8 = `&{name, name+len}` 指向的 16 字节 string_view）、
  `mov rdi,[rcx+8]`（rcx = ArgumentProcessor，+0x08 就是 GetArguments() 的结果）、`mov r13,r9`（r9 = fallback）。
  也就是说**成员函数的按值返回缓冲走 rdx，不是 rcx**（rcx 留给 this）：
  `rcx=proc, rdx=outString, r8=&string_view, r9=fallback`，与 `ParsePropertyNameMinimum` 的调用完全一致。
  B 步可以直接沿用这套取参，不必再改。
- B 步清单（未开始）：按新模板重写 `PlayerPropertyMatches.cpp` / `PlotRouteTypeMatches.cpp`（各压到 ~80 行），删掉约 1800 行重复代码；顺手修 §6.3 的 4 处。

---

### 11.6 部署与自动化自检

已部署到用户的测试 mod（`E:\Sumcam\Documents\My Games\Sid Meier's Civilization VI\Mods\FourRing`）：

| 目标 | 内容 |
|---|---|
| `Binaries/Win64/Plugins/GameCore/Civ6BasePlugin_GameCore.dll` | 与 `x64/Release` 逐字节一致（md5 `1b788e1004c4c84a81ea8cb523801714`） |
| `Data/RequirementSmoke.sql` | 两条 Requirement + 两个 Set + 两个 `MODIFIER_PLAYER_ADJUST_YIELD_CHANGE`（金币 +100/回合 / 文化 +100/回合）；已登记进 modinfo 的 `UpdateDatabase` 与 `<Files>` |
| `Scripts/RequirementSmokeTest.lua` | 比较两回合 `GetTreasury()` / `GetCulture()` 的增量：金币涨 → `PASS ALWAYS_MET`，文化也涨 → `FAIL ALWAYS_NOT_MET`；已登记进 `AddGameplayScripts` |

离线自检（不启动游戏）：

```bash
python tools/test_requirement_smoke.py
```

覆盖：构建产物与 `OnLoad` 导出、部署副本一致性与导出、`RequirementCore.cpp` 里 7 条 mangled+RVA 的
`rva_to_symbol check` 双向对账、FourRing modinfo 合法性与 `<Files>` 存在性、验收 SQL 的 SQLite 解析与关键行。

进对局之后的验收：

```bash
python tools/test_requirement_smoke.py --with-log
```

追加检查 Loader 日志里的 `engine ready → registered → smoke OnInitialize → smoke first Test state=0` 链路，
并要求 `ordering broken` / `Initialize failed` / `ValidateDefinition mismatch` 三个失败分支都没有出现；
同时检查 Lua 日志里的 `[RequirementSmoke] loaded` 与两条 `PASS`。

原版标识符已核对（不是猜的）：

判定物用原版 ModifierType，界面直接可见，**不依赖打印**：

- `MODIFIER_PLAYER_ADJUST_YIELD_CHANGE`（`COLLECTION_OWNER` + `EFFECT_ADJUST_PLAYER_YIELD_CHANGE`），
  参数 `YieldType` / `Amount`；原版实例 `SCIENCE_PRESETTLEMENT` / `CULTURE_PRESETTLEMENT`（各 +2，
  挂在 `TRAIT_LEADER_KUPES_VOYAGE` 上）。这条路线的主语是**玩家本身**，所以开局没有城市也生效。
- `TRAIT_LEADER_MAJOR_CIV` 存在于 `Traits`。

走过的弯路（别再选）：

- `MODIFIER_PLAYER_GRANT_UNIT_IN_CAPITAL` —— 集合是 `COLLECTION_PLAYER_CAPITAL_CITY`，**要有首都**；
  Civ6 开局没有城市（首都是你先建的），Modifier 激活那一刻找不到主体，单位永远不会发。
- `MODIFIER_PLAYER_CITIES_ADJUST_CITY_YIELD_MODIFIER` —— 同理依赖 `COLLECTION_PLAYER_CITIES`，开局没有城。
- `MODIFIER_PLAYER_ADJUST_PROPERTY` —— 能验证链路，但只能在 Lua 里打印属性值才看得出，人工验收不友好。

已知遗留：FourRing 的 modinfo 里有 5 条 `<Files>` 指向不存在的文件（`Plugins/Global/Civ6BasePlugin.dll` 实际叫
`Civ6BasePlugin_Global.dll`；4 个 `FrontEndUI_*.lua/xml` 被改名加了 `1` 前缀）。Loader 直接扫目录、不读 `<Files>`，
所以不影响加载，自检里只报 WARN。

---

## 附录 A：本文档所有 RVA 的核对命令

全部经 `tools/rva_to_symbol.exe -gamecore {…}` 批量核对，输出与正文一致。
虚表槽位额外经 PE 直读核对（见 1.2 的脚本）。

```bash
cd /e/WorkSpace/Civ6/Civ6DllMods
./tools/rva_to_symbol.exe -gamecore {0x626740,0x92E010,0x955680,0x8EF260,0x92EA60,0x9755E0,0x95C140,0x7EDDA0,0xAA4C70,0xA20AC0,0xAA4F58,0xAA49D8,0x8D4DF0,0x8E0340,0x990900,0x8972D0,0x9B1040,0x9B0F88,0x84C2B0,0x84C880,0x974A30,0x84E4D0,0x9550B0,0x9555E0,0x7EFF60,0x805A00,0x9565C0,0xAA39E0,0x8F3030,0x8F3110,0x8F4A30,0x8F5060,0x95C2B0,0x95ED50,0x882AB0,0x8813F0,0x880090}

# 命令行过长会失败；超过 100~150 个时分批。窗口不越函数边界。
```

## 附录 B：可用 vtable 速查（均已核实）

```bash
./tools/rva_to_symbol.exe -gamecore symbol '??_7SimpleRequirement@Requirements@GameEffects@@6B@'
# → RVA 0xAA4C70  vtable  GameEffects::Requirements::SimpleRequirement::vftable
```

| 符号 | RVA |
|---|---|
| `??_7SimpleRequirement@Requirements@GameEffects@@6B@` | `0xAA4C70` |
| `??_7PlotRequirement@Requirements@GameEffects@@6B@` | `0xA20AC0` |
| `??_7PlotPropertyMatches@Requirements@GameEffects@@6B@` | `0xA6BDD0` |
| `??_7PlotTerrainTypeMatches@Requirements@GameEffects@@6B@` | `0xA72E88` |
| `??_7SimpleRequirementDefinition@GameEffects@@6B@` | `0xAA4F58` |
| `??_7SimpleRequirementSet@RequirementSets@GameEffects@@6B@` | `0xAA49D8` |
| `??_7TestAll@RequirementSets@GameEffects@@6B@` | `0xA90058` |
| `??_7TestAny@RequirementSets@GameEffects@@6B@` | `0xA99D80` |
| `??_7ArgumentProcessor@GameEffects@@6B@` | `0xAA39E0` |

---
