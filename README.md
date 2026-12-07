# Civ6DllLoader-Examples

> 中文 | [English](README.en.md)

**DLL交流群：1131351989**

[Civ6DllLoader](https://github.com/sociometry/Civ6DllLoader) 的 DLL mod 写法示范集合。

本仓库**不提供**可直接使用的完整 mod，只提供可参考、可复制的插件工程与文档。自行组装见 [插件开发指南](docs/PLUGIN_GUIDE.md)。

---

## 示例工程

插件按生命周期分两类，**部署目录与可用接口都不同**：

- **Global** —— 游戏启动早期加载，进程常驻、永不卸载，部署到 `Binaries/Win64/Plugins/Global/`
- **GameCore** —— 每次进入对局加载，退局 / 回主菜单时随映像一起卸载，部署到 `Binaries/Win64/Plugins/GameCore/`

### Global 域

| 工程 | 说明 |
| --- | --- |
| [Civ6BasePlugin](recipes/Global/Civ6BasePlugin/README.md) | 基础插件集。`UnlockModelLimit` 解除引擎的模型 / 材质数量上限，支撑更大的模组规模；`ModConfig` 给模组作者提供配置读写的 Lua 接口 |

### GameCore 域

| 工程 | 说明 |
| --- | --- |
| [Civ6BasePlugin_GameCore](recipes/GameCore/Civ6BasePlugin_GameCore/README.md) | 基础插件集。**修 9 个原版缺陷**（巨作分配卡顿 / 巨作类型与槽位无法新增 / 产出加成不叠加 / 改巨作槽数会吞掉已放置的巨作 / 巨作不触发挂载的 Modifier / `InitUnitValidAdjacentHex` 返回 nil / 单位血量超 100 打不死 / 击败对手结束战争时和平类 Requirement 不刷新 / `SetTerrainType` 后 3D 地形不刷新**（开发中）**）+ **补 3 组 Lua 接口**（巨作 / 修饰符 / 单位等级）+ **2 个自定义 Requirement**（玩家属性阈值 / 地块道路类型）+ **1 个自定义 Effect**（`EFFECT_ADJUST_PLOT_PROPERTY`） |
| [FourRing](recipes/GameCore/FourRing/README.md) | 最小实战 hook：`ComputePlotsFromRadius` 固定返回 43（调用点再加 18 得 61），验证按名取符号 + `InstallHook` |

> 目录里每个工程都带 `README.md`，讲清楚它改了什么、怎么定位目标、踩过哪些坑。上表的链接直达。

---

## 文档

| 文档 | 内容 |
| --- | --- |
| [PLUGIN_GUIDE.md](docs/PLUGIN_GUIDE.md) | **主文档**。插件工程配置、取址模型（符号名 + AOB 兜底）、Hook / Patch、Lua 扩展、asmjit 生成 detour、排查表、**§5.9 函数序言校验的适用范围** |
| [template/](docs/template/) | mod 目录模板：`.modinfo`、Data SQL、UI XML/Lua |

---

## 构建

1. 先构建 [Civ6DllLoader](https://github.com/sociometry/Civ6DllLoader)（薄壳 + runtime）。
2. 再构建本仓库的插件工程。**走解决方案，不要直接编 `.vcxproj`**：

   ```powershell
   .\build_global.bat        # 只编 Global
   ```

   ```powershell
   & 'MSBuild.exe' .\Recipes.sln -t:Civ6BasePlugin_Global `
     -p:Configuration=Release -p:Platform=x64 -m -v:minimal
   ```

   项目里的 `$(SolutionDir)include` 只有在 MSBuild 处理 `.sln` 时才有定义；直接编
   `.vcxproj` 时它会退化成相对路径，报 `无法打开包括文件: HookAPI.h`。

3. 产物统一输出到仓库根 `x64/Release/<Name>.dll`。
4. 按插件域放进 mod 的 `Plugins/Global/` 或 `Plugins/GameCore/`。**直接放在 `Plugins/` 根目录下的 DLL 会被忽略。**

工程通用要求：`x64`、C++20、`/utf-8`（仓库约定源码为 UTF-8 无 BOM）；引用了 asmjit 的工程还需 `/MT` 与 `ASMJIT_STATIC`。

> **必须带版本资源。** 每个插件工程放一个 `Version.rc`，内容就三行（本仓库各 recipe 里已有，照抄即可）：
>
> ```rc
> 1 VERSIONINFO
>  FILEVERSION 1,0,0,0
> BEGIN
> END
> ```
>
> 并在 `.vcxproj` 里加 `<ResourceCompile Include="Version.rc" />`。
> 改版本只改 `FILEVERSION` 这一行。Loader 扫描时**读不到版本的 DLL 一律不加载**；
> 多个 Mod 带同名插件时只加载**版本最高**的那份。详见 [插件开发指南 §2.2](docs/PLUGIN_GUIDE.md)。
>
> ⚠️ **第一列必须是数字 `1`，不能写 `VS_VERSION_INFO`。** RC 会把裸标识符当作**字符串资源名**
> （`VS_VERSION_INFO` 在 `verrsrc.h` 里确实是 1，但只有 `#include` 了才会被展开）。资源照样编进去，
> 可 `GetFileVersionInfo*` 只按 ID 1 查找，于是版本读出来是 0、插件被拒载；资源管理器属性、
> `sigcheck`、PowerShell 的 `VersionInfo` 也都看不到它。

`HookAPI.h` 需要与运行时版本配套 —— 从 Civ6DllLoader 发行包复制进各 `recipes/*/*/dll/`。

---

## 工具

两个工具：`tools/rva_to_symbol.exe`（查符号）与 `tools/sdk_audit.py`（体检 SDK 绑定）。

它内嵌了 Loader 的符号库（单文件，编译期嵌入，不需要额外环境），输入 RVA 即可反查符号名：

```text
tools\rva_to_symbol.exe -gamecore 0x3A5A60          # GameCore_XP2_FinalRelease.dll
tools\rva_to_symbol.exe -dx11     0x4CC640          # CivilizationVI.exe
tools\rva_to_symbol.exe -dx12     0x37B30           # CivilizationVI_DX12.exe
tools\rva_to_symbol.exe --list                     # 查看可用映像与符号库文件名
tools\rva_to_symbol.exe -gamecore 0x3A5A60 --demangled   # 只取一栏
```

**输入是 RVA，不是绝对地址** —— IDA 里拿到的是 VA，要先减去映像基址。三个映像的 RVA 空间互不相通，所以必须显式给选择符。

**工具刷新**：`tools/rva_to_symbol.exe` 与 `tools/sdk_audit.py` 的符号数据都以 Loader 仓库为准——
容器/匹配表更新后，在 `Civ6DllLoader` 里重跑
`buildcalc match --dump` → `gen_rva_map.py` → `gen_matched.py` → `rva_to_symbol/build.bat`，
再把新的 `rva_to_symbol.exe` 复制到本仓库 `tools/`。`sdk_audit.py` 不必复制数据
（默认读 `../Civ6DllLoader/tools/rva_to_symbol/data` 与 `../Civ6DllLoader/tools/materials_old`，
可用 `CIV6_DATA_DIR` 覆盖前者）。

> `rva_map.*.z`（新库）与 `matched.*.z`（旧→新匹配表）**必须一起重建**：只重建前者会让
> `rva_to_symbol` 报一堆"不在匹配表"的误警。

拿到符号名后写成 `HookName("GameCore::…")`，跨版本交给 `SymbolMatch` 矫正。详见 [插件开发指南 §5.8](docs/PLUGIN_GUIDE.md)。

### `tools/sdk_audit.py`

体检 `include/Civ6SDK/` 里的每一个函数绑定：符号在不在库、RVA 是否指向同名声明的函数。

```bash
python tools/sdk_audit.py
```

输出五类计数：

| 分类 | 含义 |
|---|---|
| `ok_symbol` | 符号名在**新库**里，解析走符号名（最稳） |
| `ok_old_symbol` | 新库里没有、**旧库（容器素材）有** —— 运行时 `CorrectByName` 查容器能解析到；ICF 折叠掉的名字属于这一类 |
| `ok_rva_same` | 符号缺但该 RVA 正是同名函数（罕见） |
| `unnamed` | 该 RVA 是无名函数（ICF 合并体）—— **无法判定，不算错** |
| `not_start` | RVA 不是任何函数起点 —— 无法判定，需人工看 |
| `wrong_name` | 该 RVA 有名字且属于**别的**函数 —— 这才是真错 |

**为什么要查两份库**：运行时解析链是 `CorrectByName(name)` → 容器（容器由**旧库** symdb 生成）
→ `CorrectRva(old_rva)` → 新地址。所以"这个名字能不能解析"必须对旧库判；只比新库会把
ICF 折叠掉名字的绑定误判成"无名"。脚本因此同时读
`Civ6DllLoader/tools/rva_to_symbol/data`（新库）与 `Civ6DllLoader/tools/materials_old`（旧库）。

符号库目录默认指向同级 `Civ6DllLoader/tools/rva_to_symbol/data`，可用环境变量 `CIV6_DATA_DIR` 覆盖。
换版本或改了 SDK 之后重跑一次即可。

---

## 目录结构

```text
recipes/
  Global/             Global 插件工程（Plugins/Global/，进程常驻）
  GameCore/           GameCore 插件工程（Plugins/GameCore/，随对局加载）
  <域>/<Name>/
    README.md         该工程改了什么、怎么定位目标、踩过哪些坑
    dll/              VS 插件工程
    Civ6Mod/          可选：mod 工程
docs/                 开发指南、专题分析、mod 模板
tools/                构建 / 校验 / 部署脚本
```

---

## 贡献者

| 贡献者 | 负责的功能 |
| --- | --- |
| [Aws63140](https://github.com/Aws63140) | `Player:GetGovernors():SetAvailableGovPoints(n)`（[GovernorAPI](recipes/GameCore/Civ6BasePlugin_GameCore/dll/APIExtension/GovernorAPI/README.md)）<br>`Plot:ChangeAppeal(n)`（[PlotAPI](recipes/GameCore/Civ6BasePlugin_GameCore/dll/APIExtension/PlotAPI/README.md)） |
| [sociometry](https://github.com/sociometry) | 自定义 Requirement（`REQUIREMENT_PLAYER_PROPERTY_MATCHES` / `REQUIREMENT_PLOT_ROUTE_TYPE_MATCHES`）<br>自定义 Effect（`EFFECT_ADJUST_PLOT_PROPERTY`）<br>[FourRing](recipes/GameCore/FourRing/README.md) 工程<br>见 [GameplayExtension](recipes/GameCore/Civ6BasePlugin_GameCore/dll/GameplayExtension/) |
| [Sumcam-L](https://github.com/Sumcam-L) | GreatWorkAPI、ModifierManagerAPI、UnitLevelAPI、7 个巨作/单位相关 BugFix |
