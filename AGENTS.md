# AGENTS.md — Civ6 逆向工程约定

本文件约束在本仓库（`E:\WorkSpace\Civ6`）里做逆向绑定工作时必须遵守的规则。

---

## 一、符号与 RVA 必须通过 rva_to_symbol 获取

**这是硬性要求。** 所有写进代码的 mangled 符号名与 RVA，都必须来自
`tools/rva_to_symbol.exe`，不能来自 PDB 直接解析、不能手抄、不能凭记忆。

### 为什么

官方 PDB 与内置符号库**不一定对齐**。已实证的案例：

* `Civ6SDK/GameCore/Effects/ModifierSystem.h` 里 24 个 RVA 全部偏了
  （+0x17F0 ×12 / +0x17C0 ×10 / +0x1860 ×2）。
  这 24 个地址在 `rva_to_symbol` 与 IDA 里**都不是符号起点**——
  IDA 的 `lookup_funcs` 显示它们落在别的函数中段：
  `0x941950` 属于某个 lambda（起点 0x9418F0），
  `0x94EBC0` 属于 `FailedToAttachModifier`（起点 0x94EA60）。
* `Plot::Instance::GetDynamicProperties` 的 mangled 少了一个
  `Properties::Types` 枚举参数，导致符号名根本查不到，
  只能靠 RVA 兜底。补上 `W4Types@Properties@34@` 后才解析正常。

RVA 写错的后果是**静默的**：`GameCoreFunction` 先按符号名解析，
符号名成功时 RVA 永远用不到，所以错误可以长期潜伏，
只在符号库缺失、回退到 RVA 时才会跳到错误位置（从半条指令处执行 → 崩）。

### 工具用法

```bash
# 正向：RVA -> 符号
tools/rva_to_symbol.exe -gamecore 0x943110

# 批量正向（一次 100~150 个为宜，命令行超长会直接失败）
tools/rva_to_symbol.exe -gamecore {0x943110,0x950420,0x94AED0}

# 反向：符号名 -> RVA
tools/rva_to_symbol.exe -gamecore symbol '?AddModifierDefinition@ModifierSystem@GameEffects@@...'

# 双向核对
tools/rva_to_symbol.exe -gamecore check 0x943110:?AddModifierDefinition@...
```

其它映像用 `-dx11` / `-dx12`。`--list` 查看可用映像。

### 写入代码的格式

```cpp
static Civ6SDK::GameCoreFunction<Ret(__fastcall*)(Args...)> f{
    "?Mangled@@Name@@...",   // 必须由 rva_to_symbol 反查得到
    nullptr, 0x943110 };      // 必须与上面那条符号名对应
```

RVA 用途：符号名解析失败时的兜底。**两者必须指向同一个函数**。

---

## 二、校验必须落到 IDA，不能只看工具自证

`rva_to_symbol` 与 symdb 一致，不代表头文件写对了——
这次 24 个错误 RVA 正是"工具自证通过但二进制里是错的"。

改完符号后，除了工具核对，还要在 IDA 里确认：

1. `rva_to_symbol -gamecore <RVA>` 得到 mangled / demangled
2. IDA 里 `0x<imagebase> + RVA` 处反汇编，看 **label 是否等于那条 mangled**
3. RVA 必须落在**函数起点**（label 以 `?` 开头）；
   若 IDA 显示它属于别的函数（`lookup_funcs` 给出不同的起点），就是错的

### 实例与基址一律不要写死

* IDA 实例 ID 每次重启都会变，用 `instance_list` 按 `idb_path` 后缀定位目标库，
  不要在文档或代码里记 `ida-xxxxx`。
* 不同构建的 imagebase 与 RVA 不同（同一 GameCore 的不同构建，基址可能是
  `0x17F1C0000` 或 `0x180000000`）。**写进代码的 RVA 必须来自当前目标映像**；
  旧构建/对照库只用于参考结构，绝不能拿它的 RVA 写进代码。
* 本文出现的示例 RVA（如 `0x943110`）只是某次构建的举例，换构建即失效，
  用前必须对当前映像重新查询并核对。

---

## 三、函数定位只用 RVA/符号；AOB 只给数据用

**函数（hook 目标、调用绑定）不再写 AOB。** 定位与消歧已全部内化到 Loader 的 SymbolMatch
匹配阶段（旧容器 + pdata 匹配 + 头哈希 + 函数体 AOB/字符串/调用者/调用图恢复），
插件只写 RVA / 符号名 / vtable 槽：

```cpp
static constexpr HookInfo kSite = HookRva(0x940EC1);
```

`include/HookAPI.h` 的 `HookInfo` 只描述「怎么找到它」，没有 AOB 字段；
Loader 侧也没有 AOB 兜底。

### 新加/修改一个函数绑定

1. `tools/rva_to_symbol.exe -dx11 <RVA>` 取符号名，确认该 RVA 是**函数起点**
2. 写 `HookRva(0x<RVA>)`；DX12 另给一份（两变体各一行）
3. 在 IDA 里按 AGENTS §二 核对：label 等于那条 mangled、且落在函数起点

RVA 是**兜底值**：先按符号名解析，符号缺失才用 RVA。所以写错是静默的——必须按上面三步核对。

### AOB 只用于数据（全局变量、数据引用）

每条数据 AOB 都必须由 `tools/aobgen.py data` 生成并用它核对；不得手抄，也不得拿
sidecar 容器的函数指纹充当 AOB（那是从函数头取到 64 字节上限，不是「扩到唯一就停」，
实测 0x2A11E0：容器指纹 64 字节，aobgen 只要 17 字节）。

```bash
# 生成：NAME=RVA，可一次给多个
python tools/aobgen.py data --exe CivilizationVI.exe --slot kFoo=0x1A2B3C0 --emit-cpp

# 跨变体核对：位移对得上才是同一个全局
python tools/aobgen.py check --exe 旧.exe --cross 新.exe --aob "48 8D 0D ?? ?? ?? ??"
```

- 优先挑 `lea` 引用（`--no-lea` 可关）；disp32 通配，运行时由命中处的 disp32 现算地址
- 唯一性不足时用 `--prepend` 向前补指令
- **不要用 `--index`**：版本重排后「升序第几个」必然指错

### 存量 AOB 表：只保留"跨变体寻址"与"顺序保护"两种正当用途

**已删除**：`recipes/GameCore/.../Common/GameCoreAobs.h`（13 条函数 AOB 兜底）。
它只在 `info.kind == kHookInfoRva` 时被查，而 GameCore 插件全部用 `HookName`
（`kHookInfoName`），所以整张表从来没被查询过——纯死代码。

**保留**（它们不是"防御性兜底"，删掉会引入真实 bug）：

* `TerrainRebake_Aobs.h` —— **跨变体寻址**。DX11 与 DX12 的同一函数 RVA 不同
  （实测 ProcessUpdates / RebakeCache / TerrainBakeUpdate 在 DX12 上分别落在其它函数
  +129 / +1425 / +7664 处），而 Loader 在头身份相同时走恒等短路、原样返回旧 RVA。
  `ResolveExeFn` 用表里的开头必配字节做入口确认，不符才按 AOB 在本变体重新定位。
* `UnlockModelLimit_Dx11_Sites.h` / DX12 对应表 —— 两个用途：
  ① 站点在函数**内部**（`delta` 是函数内偏移），`ResolveByRva` 只给函数起点；
  ② `PreResolveSites` 必须先解析全部 51 个站点再动字节，否则自己的补丁会改掉
     后续站点要匹配的特征码（AddRefVB / LockDynamicVB 会静默漏打）。

判断标准：**AOB 只有在"Loader 给不出正确地址"或"必须先于副作用解析"时才保留**。
单纯"怕主路径失败"的兜底不要写——Loader 建表时已对每条映射做过字节确认
（`VerifyMappedByAob`），未通过的直接从表里剔除，插件侧再扫一遍是同义反复。

### 掩码走内嵌 HDE64（capstone 有已知 bug，已不再使用）

`aobgen.py` 已内联 HDE64（逐语句 Python 移植 + 同一份表），单文件即可运行，不依赖外部库。
而 **capstone 在带 `66` 操作数前缀的指令上会把 disp32 误报成 `disp_size=2`**
（例：`66 89 84 2b d8 31 2f 02` → `mov word ptr [rbx+rbp+0x22f31d8], ax`），
于是 36MB 级的绝对地址被当成必配字节保留，AOB 换个版本就失效。
HDE64 按 ModRM 的 mod 位判断，不受影响。

### 特殊场景写在专用函数里，不扩公共结构

「身份由谁注册了它决定」这类（典型是 GetRuleSet：5 个同码 getter 只差一个无名全局）
由 Loader 内部通用实现处理（`LoaderHooks.cpp` 的专用函数），AOB 与字符串常量留该文件内，
不进公共结构。插件侧不复制这套逻辑。
---

## 四、SDK 的定位：只还原官方，不加额外功能

`include/Civ6SDK/` 的职责是**按官方符号还原引擎接口**，不提供便利封装。

* 一个官方函数 → 一个绑定，签名与 mangled 名一一对应
* 不合并重载、不造便捷方法、不做缓存之外的逻辑
* 命名与官方符号对应（去掉 `?guid` 前缀与 `@@...` 后缀），
  不自创语义化的名字
* 类型缺失时用 `void*` 或保留原始结构体，不臆造
* **例外：自包含平凡函数应自实现。** 官方函数体无额外引用——不调用其它函数、
  不访问全局变量或虚表、只对参数与对象字段做运算/读写——的，SDK 应直接自实现
  该逻辑，不走符号/AOB/RVA 解析，以减少解析依赖（典型：被 ICF 抹掉符号的
  平凡 setter/getter）。自实现前提：函数体已逐字节取证（注释里写明官方 RVA
  与指令序列），字段偏移实测而非臆测；方法命名仍与官方函数对应。
  含调用、全局引用或虚分派的函数不适用此例外，仍须绑定官方。

---

## 五、其它硬性约定

* 不把 GameCore 里的 `guid*Interface` 绝对地址写进插件——那些常量不在
  symdb 里，换版本就指错地方。用 `Civ6SDK/Common/Guid.h` 里的 16 字节值。
* 自定义 Effect 的 subject 转换由 Loader 做：插件在 `desc.subjects[]` 里声明
  16 字节接口 GUID，`Apply` 直接收 `const ModifierSubjects*`。插件侧不写 QI。
  取接口槽用 `Civ6SDK/GameCore/Effects/Interfaces.h` 里的 `IPlotInterface` 等类，
  不要手写槽号与返回类型。
* 提交前清理临时脚本；`tools/` 下只留常驻工具。
* 临时文件与一次性脚本一律放项目根 `_tmp/`（已 gitignore），不散落在工作目录或 `tools/`；
  用完即清，提交前确保 `_tmp/` 之外无临时产物残留。
