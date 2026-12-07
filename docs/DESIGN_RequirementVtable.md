# 设计方案：Requirement 实例虚表完全自建 + 原生依赖最小化

> 生成时间：2026-11-18
> 范围：Loader `DllLoaderRuntime/RequirementRegistry.cpp` 的实例虚表与符号依赖重构
> 关联：[DESIGN_RequirementRegistry.md](DESIGN_RequirementRegistry.md)（机制层总体）、[HANDOFF_RequirementTemplate.md](HANDOFF_RequirementTemplate.md)（引擎逆向事实）
> 状态：规格已定，待实现。本文是实现依据，子代理按此动手。

---

## 一、目标与理念

**理念：尽量减少原版函数获取，能自己实现的就自己实现。** 引擎（GameCore_XP2，MD5 `bcfab1339d4aa61f410c123725dd4387`）已停止更新这块内容，版本漂移风险可忽略；因此"借引擎函数省硬编码"的权衡不再成立，应优先自写、把原生依赖压到结构性下限。

经子代理逐槽调用方调研 + `rva_to_symbol` 返回类型独立核对，**SimpleRequirement 的 23 槽虚表可以整张自建**，没有任何一槽需要复刻复杂引擎行为：

- 多数槽是 1~3 条指令的偏移读写；
- 几个"看起来复杂"的槽（References / ToString）引擎只拿去做**诊断/日志**，可安全简化；
- 个别槽在本构建**无调用点**（死槽），但**仍须实现，不得遗漏**（用户明确要求）。

**当前 9 条原生符号 → 目标 4 条函数、0 条数据：**

| 移除 | 手段 |
|---|---|
| `std::_Do_enable` | 自写（3 行：弱计数+1、写 weak_this） |
| `ArgumentProcessor::GetStringValue` | 自解析参数 vector |
| `ArgumentProcessor` vftable | 随自解析消失 |
| `shared_ptr<IModifierDefinition>::operator=` | 随自解析消失 |
| `SimpleRequirement` vftable（数据） | 整张虚表自建 |

**保留 4 条（结构性下限，与版本无关）：**
- `SimpleRequirement::ctor`（0x92EA60）—— 初始化基类前缀 + 构造 ProtoSignal（分配引擎堆 SignalLink）。
- `SimpleRequirement::Initialize`（0x8EF260）—— 状态机驱动（本期保留原生；自写属可选后续）。
- `~SimpleRequirement`（0x933D20）—— 析构 ProtoSignal（退订 + 引擎堆释放，跨 CRT 不可自写）。
- `Registry<IRequirementFactory>::GetTypes`（0x626740）—— 静态注册表 vector 访问器（自写需硬编码 .data RVA，pdata 未必矫正，负收益）。

---

## 二、23 槽完整规格（必须全部实现，含死槽）

对象布局：`object = ctrl + 32`；基类前缀 0xA8；私有区从 +0xA8。基类字段偏移：
+0x00 vtable / +0x08 weak_this._Ptr / +0x10 weak_this._Rep / +0x18 int instanceId / +0x1C byte active /
+0x20,+0x30,+0x40 三个 shared_ptr（各 {ptr,rep}）/ +0x50 ProtoSignal / +0x68 int state / +0x70 std::string。

所有槽函数 `__fastcall`，rcx=self（sret 槽 rdx=出参）。**身体均经 IDA 反汇编核实**：

| 槽 | 偏移 | 函数签名 | 身体（照此实现） | 调用方 / 备注 |
|---|---|---|---|---|
| [0] | 0x00 | `void* DeletingDtor(void* self, unsigned flags)` | 调 `g_dtor(self)`；**不释放内存**（内存归控制块）；return self | 控制块生命周期；shared_ptr 管理，实际极少被调 |
| [1] | 0x08 | `bool Initialize(void* self, const void* params)` | `return g_init(self, params)` | 各 Factory::Create（60 处）；false⇒不产出 |
| [2] | 0x10 | `int GetInstanceId(void* self)` | `return *(int*)((char*)self+0x18)` | ToString |
| [3] | 0x18 | `void SetInstanceId(void* self, int id)` | `*(int*)((char*)self+0x18)=id` | **死槽（无调用点）——仍须实现** |
| [4] | 0x20 | `void* GetDefinitionRef(void* self)` | `return (char*)self+0x20`（**取址**） | 存档 OStream 取 [rax]/[rax+8] |
| [5] | 0x28 | `void* GetSubjectDefRef(void* self)` | `return (char*)self+0x30`（取址） | 存档 + GetRequirement |
| [6] | 0x30 | `void* GetSubject(void* self)` | `return (char*)self+0x40`（取址） | 存档/文本/校验 |
| [7] | 0x38 | `int GetState(void* self)` | `return *(int*)((char*)self+0x68)` | TestAll/TestAny switch |
| [8] | 0x40 | `void ForceState(void* self, int state)` | `*(int*)((char*)self+0x68)=state` | 读档恢复 |
| [9] | 0x48 | `bool IsMet(void* self)` | `return (*(int*)((char*)self+0x68) & ~2)==0` | TestAll/CullRequirements/存档 |
| [10] | 0x50 | `bool GetProgress(void* self, int* cur, int* max)` | `*max=1; *cur=(*(int*)((char*)self+0x68)&~2)==0; return true` | TestAll/TestAny 进度百分比，**必须忠实** |
| [11] | 0x58 | `void Activate(void* self)` | `*(unsigned char*)((char*)self+0x1C)=1` | **死槽**（Initialize 直接写标志，不走虚函数）——仍须实现 |
| [12] | 0x60 | `void Deactivate(void* self)` | `*(unsigned char*)((char*)self+0x1C)=0` | **死槽**——仍须实现 |
| [13] | 0x68 | `bool IsActive(void* self)` | `return *(unsigned char*)((char*)self+0x1C)` | 析构路径 |
| [14] | 0x70 | `bool SupportsRemove(void* self)` | `return false` | 存档/读档；官方 14+ 派生类全 false。**必须 false**（true 会让存档跳过） |
| [15] | 0x78 | `void* GetOnStateChanged(void* self)` | `return (char*)self+0x50`（**稳定 Signal&**） | Set Attach/Detach/Remove；返回临时量会崩 |
| [16] | 0x80 | `void* GetInnerRequirementSets(void* self, void* outVec)` | `memset(outVec,0,24); return outVec`（sret：rcx=self,rdx=outVec） | References 递归；官方即空 vector |
| [17] | 0x88 | 同 [16] 函数 | 同上 | Lua / References |
| [18] | 0x90 | `bool References(void* self, const void* objShared)` | `return false` | **仅诊断**（GetRequirementsReferencing←LogAllReferences←Check_No*References）；叶子无内层 set，return false 语义等价 |
| [19] | 0x98 | `const std::string& ToString(void* self)` | `RequirementEntry* e=EntryOfInstance(self); return e ? e->typeName : kEmptyString`（返回**稳定存储的引用**） | 仅 2 处日志，无解析。mangled 确认 `AEBV`=const std::string&（**按引用返回，非按值**） |
| [20] | 0xA0 | `void* ReturnZero(void* self)` | `return nullptr` | 已是 retn 0；无确认调用点——仍须实现 |
| [21] | 0xA8 | `ForwardInitialize`（现有） | 转发插件 desc.Initialize | 我们的 |
| [22] | 0xB0 | `ForwardEvaluate`（现有） | 转发插件 desc.Evaluate | 我们的 |

### 硬约束（写代码与文档都要遵守）
1. **[4]/[5]/[6]/[15] 返回成员地址（lea），不是副本**——存档对返回指针取 [rax]/[rax+8]；[15] 必须稳定。
2. **[19] 返回 const std::string&**：稳定存储（用 entry->typeName，条目永不释放），不能返回临时量；无副作用。调用方只读不释放 → **无跨 CRT 问题**。
3. **[16]/[17] 是 sret**：出参在 rdx，写 24 字节 0（vector{begin,end,cap}），返回 rdx。
4. **[10] 出参进 UI 百分比**，忠实。
5. **[14] 必须 false**。
6. **死槽 [3]/[11]/[12]/[20] 也要实现**，不得因"无调用点"省略（用户明确要求）。

### 存疑点（不影响实现，记入文档）
子代理标注：References 内部对"内层 set"调 `call [rax+90h]`，与 set 表 +0x88 的 References 偏移存在 uncertain（set↔requirement 互调）。**该分支只在有内层 set 时执行；我们的叶子 requirement 无内层 set，永不走**，[18] return false 结论不受影响。

---

## 三、代码改动清单（RequirementRegistry.cpp）

### 3.1 删除 5 条符号常量与解析
删除：`kRvaDoEnable/kSymDoEnable`、`kRvaArgProcessorVftable/kSymArgProcessorVftable`、`kRvaArgGetStringValue/kSymArgGetStringValue`、`kRvaSharedPtrAssign/kSymSharedPtrAssign`、`kRvaBaseVftable/kSymBaseVftable` 及对应全局指针（g_doEnable/g_argProcessorVftable/g_getStringValue/g_sharedPtrAssign）。
保留：`kRvaCtor/kSymCtor`、`kRvaInit/kSymInit`、`kRvaDtor/kSymDtor`、`kRvaRegistryGetTypes/kSymRegistryGetTypes`（格式不变，自检脚本按 kRva/kSym 正则解析）。

### 3.2 新增 21 个槽函数 + 自建虚表
按第二节表格实现 [0..20]（[21]/[22] 沿用现有 ForwardInitialize/ForwardEvaluate）。
`ResolveEngine()` 里不再复制基类表，改为：
```cpp
g_instanceVtable[0]=&DeletingDtor; g_instanceVtable[1]=&InitializeNative;
g_instanceVtable[2]=&GetInstanceId; ... g_instanceVtable[20]=&ReturnZero;
g_instanceVtable[21]=&ForwardInitialize; g_instanceVtable[22]=&ForwardEvaluate;
```
必需符号检查改为 `if(!g_ctor||!g_init||!g_dtor||!g_getTypes) return false;`。
[19] 用一个文件级 `static const std::string kEmptyString;` 兜底 entry 为空。

### 3.3 自写 _Do_enable（FactoryCreate 内）
删除 `g_doEnable(...)` 调用，替换为（ctor 已把 weak_this 清零，旧 rep 必为 null）：
```cpp
_InterlockedIncrement((volatile LONG*)((char*)memory + 0x0C));   // 弱计数 +1
*(void**)((char*)object + 0x08) = object;                        // weak_this._Ptr
*(void**)((char*)object + 0x10) = memory;                        // weak_this._Rep
```
顺序与原生 _Do_enable 一致（先增弱计数再写）。其余 FactoryCreate 流程不变（分配→控制块→ctor→换 vtable→[自写 enable]→g_init）。

### 3.4 SQL 参数读取 —— 插件侧走 Civ6SDK（不进 Loader / 不进 API / 不进共享头）
最终决定：取参**不占 ABI 入口、也不进共享 HookAPI.h**，与 Effect 完全一致——插件在自己的 cpp 里用 Civ6SDK 的 `RequirementParameters::GetString` 读参数。Loader 机制层不含任何取参代码。

SDK 侧（`Civ6SDK/GameCore/Effects/Requirements.h`）新增：
- `IRequirementDefinition::GetArguments()` —— 虚表 [3]，返回参数表（引擎容器，只读）。
- `RequirementParameters` —— 镜像 `EffectParameters`：`GetDefinition()` 读 params+0x08，`GetArguments()` 取 {begin,end}，`FindArgument/GetString` 遍历共享的 `ArgumentDefinition`（步长 0xA0，name+0x00 / value+0x20）。只读拷贝引擎已有的 value，不构造 / 不释放引擎 string。

插件侧（SmokeRequirement.cpp）与 TriggerEventEffect / AdjustPlotProperty 同款：
```cpp
using GameEffects::RequirementParameters;
bool GetStringArg(const void* paramsRaw, const char* name, char* out, size_t outSize) {
    if (!paramsRaw || !name || !out || outSize == 0) return false;
    const auto* params = static_cast<const RequirementParameters*>(paramsRaw);
    std::string value;
    if (!params->GetString(name, value) || value.empty()) return false;
    strncpy_s(out, outSize, value.c_str(), _TRUNCATE);
    return true;
}
```
> 演进：本节最初设计为 Loader 内自解析（GetArgumentStringImpl），后按「取参不进 API / 不进共享头、学 Effect 用 SDK」的要求移到插件侧 SDK。Loader 里的 GetArgumentString / GetArgumentStringImpl 已删除。

### 3.5 注释修正
- 工厂虚表实为 **6 个有效槽 [0..5]**（[0]删析构/[1]GetTypeName/[2]return_0/[3]Create/[4]ExtendArguments/[5]ValidateDefinition）；"第 7 槽"是相邻 EffectFactory 表的 [0]。实现仍铺满 7 格（多填无害），但注释把"7 槽"改为"6 有效槽，多填一格防御"。涉及 RequirementRegistry.cpp 头注、RequirementRegistry.h、common/HookAPI.h（第 333 行附近）。
- "复制基类 23 槽" → "自建 23 槽"。
- HookAPI.h 若改注释，同步插件侧副本 `recipes/GameCore/Civ6BasePlugin_GameCore/dll/HookAPI.h`（两份须一致）。

### 3.6 已知问题（可选顺带修，不属本期主任务）
Initialize 失败路径经 ReleaseControlBlock→ControlBlockDestroy 会调 desc.Destroy，违反 HookAPI.h"Initialize 返回 false 不调 Destroy"契约（smoke 的 Destroy=nullptr 未暴露）。若顺带修：失败路径只跑 g_dtor + 释放控制块，跳过 desc.Destroy。修则补注释说明。

---

## 四、自检脚本更新（tools/test_requirement_smoke.py）
- `check_symbols()` 第 130 行断言 `len(specs)==9` → **改为 4**；文件头 docstring"9 条符号"同步改 4。
- 其余（部署一致性/modinfo/SQL）不变。
- （可选）`check_log` 期望前缀 "CustomRequirement: engine ready" 已陈旧——Loader 现 log "RequirementRegistry: engine ready"。若改，对齐为 RequirementRegistry 前缀；此项属游戏内验收，离线不跑。

---

## 五、构建与部署
MSBuild：`E:\VisualStudio\Products\MSBuild\Current\Bin\MSBuild.exe`

1. **Loader**（workdir `E:\WorkSpace\Civ6\Civ6DllLoader`）：
   `MSBuild.exe DllLoader.sln -p:Configuration=Release -p:Platform=x64 -m -v:minimal -nologo`
   产物 `x64/Release/Civ6DllLoader.runtime.dll`。
2. **插件**（workdir `E:\WorkSpace\Civ6\Civ6DllMods`，ABI 未变、SmokeRequirement.cpp 未改，通常无需重编；若改了 HookAPI.h 注释则重编保持一致）：
   `MSBuild.exe recipes\GameCore\Civ6BasePlugin_GameCore\dll\Civ6BasePlugin_GameCore.vcxproj -p:Configuration=Release -p:Platform=x64 -m -v:minimal -nologo`
   产物 `x64/Release/Civ6BasePlugin_GameCore.dll`。
3. **部署到 FourRing mod**（`E:\Sumcam\Documents\My Games\Sid Meier's Civilization VI\Mods\FourRing`）：
   - `Civ6DllLoader.runtime.dll` → `Binaries/Win64/Civ6DllLoader.runtime.dll`
   - `Civ6BasePlugin_GameCore.dll` → `Binaries/Win64/Plugins/GameCore/Civ6BasePlugin_GameCore.dll`
   - **【关键·游戏本体】`Civ6DllLoader.runtime.dll` → 游戏 `Base/Binaries/Win64Steam/WINMM.dll`（覆盖）**。游戏直接加载这份 WINMM.dll（它就是 runtime 改名落地），**只部署 mod 目录不会在游戏里生效**；自检第 308 行比对游戏 WINMM.dll 与构建 runtime 的 md5。覆盖前确认游戏未运行（否则文件被锁）。游戏目录：`E:\SteamLibrary\steamapps\common\Sid Meier's Civilization VI\Base\Binaries\Win64Steam`。
4. **离线自检**（workdir Civ6DllMods）：`python tools/test_requirement_smoke.py`
   须全 PASS（符号对账 4 条 OK、部署一致、modinfo/SQL 合法）。

**游戏内验收（P0）由用户进对局完成**，子代理不启动游戏。判据：金币每回合 +100（ALWAYS_MET）、文化不涨（ALWAYS_NOT_MET 阴性对照）；Loader 日志 engine ready→registered→Initialize→first Test state=0，无 ordering broken / Initialize failed / ValidateDefinition mismatch。

---

## 六、验收清单（子代理完成标准）
- [ ] 23 槽全部实现（含死槽 [3]/[11]/[12]/[20]），身体符合第二节。
- [ ] 5 条符号移除，保留 4 条；ResolveEngine 必需检查更新。
- [ ] _Do_enable 自写、参数自解析落地；无引擎 string 构造/泄漏。
- [ ] 注释修正（6 槽 / 自建虚表），HookAPI.h 两份一致。
- [ ] 自检脚本断言 9→4。
- [ ] Loader 构建成功；部署副本一致；离线自检全 PASS。
- [ ] 汇报：改动文件清单 + 构建结果 + 自检输出 + 剩余 4 条符号。游戏内验收留给用户。
