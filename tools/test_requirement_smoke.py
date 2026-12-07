#!/usr/bin/env python3
"""test_requirement_smoke.py —— 自建 Requirement 的部署前自检（离线）。

不做游戏内验证（那要进对局），只把「能静态确认的都确认掉」：

  1. 构建产物存在，导出 OnLoad
  2. 部署副本与构建产物逐字节一致
  3. RequirementRegistry.cpp 里每条 mangled + RVA 经 tools/rva_to_symbol.exe check 双向对账
     （只应剩 4 条：ctor / Initialize / 析构 / Registry::GetTypes）
  4. FourRing modinfo 是合法 XML，且 <Files> 列出的文件都在
  5. 验收 SQL（Data/RequirementSmoke.sql）能过 SQLite 解析，烟测行齐全

游戏内那一步由 Scripts/RequirementSmokeTest.lua 打印 PASS/FAIL。

用法：
    python tools/test_requirement_smoke.py [--mod-dir <路径>]
"""

import argparse
import hashlib
import os
import re
import sqlite3
import struct
import subprocess
import sys
import xml.dom.minidom

REPO = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
PLUGIN_DIR = os.path.join(REPO, "recipes", "GameCore", "Civ6BasePlugin_GameCore")
BUILT_DLL = os.path.join(REPO, "x64", "Release", "Civ6BasePlugin_GameCore.dll")
REPO_PARENT = os.path.dirname(REPO)
LOADER_REPO = os.path.join(REPO_PARENT, "Civ6DllLoader")
# 机制层：Requirement 的工厂虚表 / 实例虚表 / 控制块都在 Loader 里了。
CORE_CPP = os.path.join(LOADER_REPO, "DllLoaderRuntime", "RequirementRegistry.cpp")
LOADER_BUILT = os.path.join(LOADER_REPO, "x64", "Release", "Civ6DllLoader.runtime.dll")
# Loader 以 WINMM.dll 代理的形式装进游戏；它与 mod 里的 runtime 副本必须一致。
DEFAULT_GAME_BIN = r"E:\SteamLibrary\steamapps\common\Sid Meier's Civilization VI\Base\Binaries\Win64Steam"
RVA_TOOL = os.path.join(REPO, "tools", "rva_to_symbol.exe")
def documents_dir():
    """真实的「文档」目录 —— 这台机器被重定向到 E:\\Sumcam\\Documents，不能用 ~/Documents 猜。"""
    try:
        import ctypes
        from ctypes import wintypes

        class GUID(ctypes.Structure):
            _fields_ = [("Data1", wintypes.DWORD), ("Data2", wintypes.WORD),
                        ("Data3", wintypes.WORD), ("Data4", ctypes.c_ubyte * 8)]

        folderid_documents = GUID(0xFDD39AD0, 0x238F, 0x46AF,
                                  (ctypes.c_ubyte * 8)(0xAD, 0xB4, 0x6C, 0x85, 0x48, 0x03, 0x69, 0xC7))
        buf = ctypes.c_wchar_p()
        if ctypes.windll.shell32.SHGetKnownFolderPath(ctypes.byref(folderid_documents), 0,
                                                      None, ctypes.byref(buf)) == 0:
            return buf.value
    except Exception:  # noqa: BLE001
        pass
    return os.path.join(os.path.expanduser("~"), "Documents")


DEFAULT_MOD = os.environ.get("CIV6_MOD_DIR") or os.path.join(
    documents_dir(), "My Games", "Sid Meier's Civilization VI", "Mods", "FourRing")

failures = []


def check(name, ok, detail=""):
    print(("PASS  " if ok else "FAIL  ") + name + (("  -- " + str(detail)) if (detail and not ok) else ""))
    if not ok:
        failures.append(name + ((": " + str(detail)) if detail else ""))
    return ok


def warn(name, detail=""):
    print("WARN  " + name + (("  -- " + str(detail)) if detail else ""))


def md5(path):
    h = hashlib.md5()
    with open(path, "rb") as f:
        for chunk in iter(lambda: f.read(1 << 20), b""):
            h.update(chunk)
    return h.hexdigest()


def pe_exports(path):
    d = open(path, "rb").read()
    e = struct.unpack_from("<I", d, 0x3C)[0]
    nsec = struct.unpack_from("<H", d, e + 6)[0]
    optsz = struct.unpack_from("<H", d, e + 20)[0]
    magic = struct.unpack_from("<H", d, e + 24)[0]
    dd = e + 24 + (112 if magic == 0x20B else 96)
    exp_rva = struct.unpack_from("<I", d, dd)[0]
    secs, off = [], e + 24 + optsz
    for _ in range(nsec):
        vs, va, rs, ra = struct.unpack_from("<IIII", d, off + 8)
        secs.append((va, max(vs, rs), ra))
        off += 40

    def rva2off(rva):
        for va, size, raw in secs:
            if va <= rva < va + size:
                return raw + rva - va
        return None

    if not exp_rva:
        return []
    off = rva2off(exp_rva)
    count = struct.unpack_from("<I", d, off + 24)[0]
    names_rva = struct.unpack_from("<I", d, off + 32)[0]
    names = []
    for i in range(count):
        r = struct.unpack_from("<I", d, rva2off(names_rva) + 4 * i)[0]
        names.append(d[rva2off(r):rva2off(r) + 64].split(b"\x00")[0].decode())
    return names


def symbol_specs():
    """Loader 里的写法是成对的 kRvaXxx / kSymXxx 常量。"""
    src = open(CORE_CPP, encoding="utf-8").read()
    rvas = dict(re.findall(r"constexpr\s+uintptr_t\s+kRva(\w+)\s*=\s*(0x[0-9A-Fa-f]+)", src))
    syms = dict(re.findall(r"constexpr\s+const\s+char\*\s+kSym(\w+)\s*=\s*\n?\s*\"([^\"]+)\"", src))
    return [("kSym" + k, syms[k], rvas[k]) for k in sorted(rvas) if k in syms]


def check_symbols():
    if not os.path.isfile(CORE_CPP):
        warn("Loader 仓库不在旁边，跳过符号对账", CORE_CPP)
        return
    specs = symbol_specs()
    # 原生依赖压到结构性下限 4 条：ctor / Initialize / 析构 / Registry::GetTypes。
    # 其余（_Do_enable、目标虚表、ArgumentProcessor 三件套）已自写，见
    # docs/DESIGN_RequirementVtable.md。
    check("RequirementRegistry.cpp 里解析到 4 条符号声明", len(specs) == 4, "got %d" % len(specs))
    for name, sym, rva in specs:
        out = subprocess.run([RVA_TOOL, "-gamecore", "check", "%s:%s" % (rva, sym)],
                             capture_output=True, text=True, encoding="utf-8", errors="replace")
        text = (out.stdout or "") + (out.stderr or "")
        check("符号对账 %s (%s)" % (name, rva), text.strip().startswith("OK") or " OK " in text,
              text.strip().splitlines()[0] if text.strip() else "no output")


def log_path(name):
    return os.path.join(os.environ.get("LOCALAPPDATA", ""), "Firaxis Games",
                        "Sid Meier's Civilization VI", "Logs", name)


def check_log(path):
    """进对局之后的验收：Loader 日志里应该出现完整链路，且不该出现失败分支。"""
    if not check("Loader 日志存在", os.path.isfile(path), path):
        return
    text = open(path, encoding="utf-8", errors="replace").read()
    check("日志：engine ready", "CustomRequirement: engine ready" in text)
    check("日志：ALWAYS_MET 已注册",
          "registered REQUIREMENT_SMOKE_ALWAYS_MET" in text)
    check("日志：ALWAYS_NOT_MET 已注册",
          "registered REQUIREMENT_SMOKE_ALWAYS_NOT_MET" in text)
    check("日志：smoke OnInitialize 出现", "smoke OnInitialize" in text)
    check("日志：smoke first Test state=0 出现",
          re.search(r"smoke first Test .*state=0", text) is not None)
    check("日志：插件没被隔离（OnLoad 没崩）",
          "OnLoad crashed" not in text and "quarantined" not in text)
    check("日志：没有 ordering broken", "ordering broken" not in text)
    check("日志：没有 Initialize failed", "Initialize failed" not in text)
    check("日志：没有 ValidateDefinition mismatch",
          "ValidateDefinition mismatch" not in text)


def check_lua_log(path):
    """游戏内 PASS/FAIL 由 Scripts/RequirementSmokeTest.lua 打印。"""
    if not os.path.isfile(path):
        warn("Lua 日志缺失，跳过游戏内 PASS/FAIL 检查", path)
        return
    text = open(path, encoding="utf-8", errors="replace").read()
    check("Lua：验收脚本加载", "[RequirementSmoke] loaded" in text)
    check("Lua：ALWAYS_MET 判定 PASS",
          "[RequirementSmoke] PASS ALWAYS_MET" in text)
    check("Lua：ALWAYS_NOT_MET 阴性对照 PASS",
          "[RequirementSmoke] PASS ALWAYS_NOT_MET" in text)


def check_mod(mod_dir):
    modinfo = os.path.join(mod_dir, "FourRing.modinfo")
    if not check("FourRing modinfo 存在", os.path.isfile(modinfo), modinfo):
        return
    try:
        doc = xml.dom.minidom.parse(modinfo)
        check("FourRing modinfo 是合法 XML", True)
    except Exception as exc:  # noqa: BLE001
        check("FourRing modinfo 是合法 XML", False, exc)
        return

    missing, ours = [], []
    for node in doc.getElementsByTagName("Files")[0].getElementsByTagName("File"):
        rel = node.firstChild.data.strip()
        if not os.path.isfile(os.path.join(mod_dir, rel)):
            (ours if "RequirementSmoke" in rel else missing).append(rel)
    check("烟测文件都已登记到 modinfo 的 <Files>", not ours, ", ".join(ours))
    if missing:
        # 历史遗留：modinfo 里还写着改名/移除前的文件名（Plugins/Global/Civ6BasePlugin.dll、
        # 4 个 FrontEndUI 文件被加了 1 前缀）。Loader 直接扫目录，不读 <Files>，所以不影响加载。
        warn("modinfo 有 %d 条 <Files> 指向不存在的文件（历史遗留，不影响插件加载）" % len(missing),
             ", ".join(missing))
    else:
        check("modinfo <Files> 列出的文件都存在", True)

    text = open(modinfo, encoding="utf-8").read()
    check("RequirementSmoke.sql 已登记到 UpdateDatabase", "Data/RequirementSmoke.sql</File>" in text)
    check("RequirementSmokeTest.lua 已登记到 AddGameplayScripts",
          "Scripts/RequirementSmokeTest.lua</File>" in text)

    deployed = os.path.join(mod_dir, "Binaries", "Win64", "Plugins", "GameCore",
                            "Civ6BasePlugin_GameCore.dll")
    if check("部署的插件 DLL 存在", os.path.isfile(deployed), deployed):
        check("部署副本与构建产物一致", md5(deployed) == md5(BUILT_DLL),
              "%s != %s" % (md5(deployed), md5(BUILT_DLL)))
        exports = pe_exports(deployed)
        check("部署的插件导出 OnLoad", "OnLoad" in exports, exports)

    runtime_copy = os.path.join(mod_dir, "Binaries", "Win64", "Civ6DllLoader.runtime.dll")
    if os.path.isfile(runtime_copy) and os.path.isfile(LOADER_BUILT):
        check("mod 里的 Loader 副本与构建产物一致",
              md5(runtime_copy) == md5(LOADER_BUILT),
              "%s != %s" % (md5(runtime_copy), md5(LOADER_BUILT)))

    sql_path = os.path.join(mod_dir, "Data", "RequirementSmoke.sql")
    if not check("验收 SQL 存在", os.path.isfile(sql_path), sql_path):
        return
    db = sqlite3.connect(":memory:")
    db.executescript("""
        CREATE TABLE Types(Type TEXT, Kind TEXT);
        CREATE TABLE Requirements(RequirementId TEXT, RequirementType TEXT);
        CREATE TABLE RequirementArguments(RequirementId TEXT, Name TEXT, Value TEXT);
        CREATE TABLE RequirementSets(RequirementSetId TEXT, RequirementSetType TEXT);
        CREATE TABLE RequirementSetRequirements(RequirementSetId TEXT, RequirementId TEXT);
        CREATE TABLE Modifiers(ModifierId TEXT, ModifierType TEXT, RunOnce INT, Permanent INT,
                               NewOnly INT, OwnerRequirementSetId TEXT, SubjectRequirementSetId TEXT);
        CREATE TABLE ModifierArguments(ModifierId TEXT, Name TEXT, Value TEXT);
        CREATE TABLE TraitModifiers(TraitType TEXT, ModifierId TEXT);
    """)
    try:
        db.executescript(open(sql_path, encoding="utf-8").read())
        check("验收 SQL 能被 SQLite 解析", True)
    except Exception as exc:  # noqa: BLE001
        check("验收 SQL 能被 SQLite 解析", False, exc)
        return

    got = dict(db.execute("SELECT RequirementId, RequirementType FROM Requirements").fetchall())
    check("两条烟测 Requirement 已定义",
          got.get("REQ_SMOKE_ALWAYS_MET") == "REQUIREMENT_SMOKE_ALWAYS_MET"
          and got.get("REQ_SMOKE_ALWAYS_NOT_MET") == "REQUIREMENT_SMOKE_ALWAYS_NOT_MET", got)

    reqargs = dict(db.execute("SELECT RequirementId || '.' || Name, Value FROM RequirementArguments"))
    check("两个 requirement 共用回调、只靠 Met 参数区分（1 / 0）",
          reqargs.get("REQ_SMOKE_ALWAYS_MET.Met") == "1"
          and reqargs.get("REQ_SMOKE_ALWAYS_NOT_MET.Met") == "0", reqargs)

    # 开局没有城市：判定物必须是玩家级的每回合收益变化（原版拿它做建城前的
    # SCIENCE/CULTURE_PRESETTLEMENT），顶栏立刻可见。
    expected = {
        "MODIFIER_SMOKE_ALWAYS_MET_GOLD":
            ("MODIFIER_PLAYER_ADJUST_YIELD_CHANGE", "REQSET_SMOKE_ALWAYS_MET"),
        "MODIFIER_SMOKE_ALWAYS_NOT_MET_CULTURE":
            ("MODIFIER_PLAYER_ADJUST_YIELD_CHANGE", "REQSET_SMOKE_ALWAYS_NOT_MET"),
    }
    got_mods = {mid: (mtype, req) for mid, mtype, req in
                db.execute("SELECT ModifierId, ModifierType, OwnerRequirementSetId FROM Modifiers")}
    check("两个可见 Modifier 的类型与 RequirementSet 正确", got_mods == expected, got_mods)

    args = dict(db.execute("SELECT ModifierId || '.' || Name, Value FROM ModifierArguments"))
    check("MET 金币 +100/回合（开局无城市即可见）",
          args.get("MODIFIER_SMOKE_ALWAYS_MET_GOLD.YieldType") == "YIELD_GOLD"
          and args.get("MODIFIER_SMOKE_ALWAYS_MET_GOLD.Amount") == "100", args)
    check("阴性对照 文化 +100/回合",
          args.get("MODIFIER_SMOKE_ALWAYS_NOT_MET_CULTURE.YieldType") == "YIELD_CULTURE"
          and args.get("MODIFIER_SMOKE_ALWAYS_NOT_MET_CULTURE.Amount") == "100", args)


def main():
    try:
        sys.stdout.reconfigure(encoding="utf-8", errors="replace")
    except Exception:  # noqa: BLE001
        pass

    ap = argparse.ArgumentParser(description="自建 Requirement 的部署前自检")
    ap.add_argument("--mod-dir", default=DEFAULT_MOD)
    ap.add_argument("--skip-symbols", action="store_true", help="跳过 rva_to_symbol 对账")
    ap.add_argument("--with-log", action="store_true",
                    help="同时检查进对局后的日志（Loader + Lua）")
    ap.add_argument("--loader-log", default=log_path("Civ6DllLoader_Loader.log"))
    ap.add_argument("--game-bin", default=DEFAULT_GAME_BIN)
    ap.add_argument("--lua-log", default=log_path("Lua.log"))
    args = ap.parse_args()

    print("== 构建产物 ==")
    if check("构建产物存在", os.path.isfile(BUILT_DLL), BUILT_DLL):
        check("构建产物导出 OnLoad", "OnLoad" in pe_exports(BUILT_DLL))
        print("      md5 = " + md5(BUILT_DLL))

    if not args.skip_symbols:
        print("== 符号对账（Loader 机制层）==")
        check_symbols()

    print("== Loader 部署 ==")
    if os.path.isfile(LOADER_BUILT):
        winmm = os.path.join(args.game_bin, "WINMM.dll")
        if os.path.isfile(winmm):
            check("游戏里装的就是这份 Loader（WINMM.dll）", md5(winmm) == md5(LOADER_BUILT))
        else:
            warn("找不到 WINMM.dll，跳过 Loader 部署检查", winmm)
    else:
        warn("Loader 未构建，跳过部署检查", LOADER_BUILT)

    print("== 部署 ==")
    check_mod(args.mod_dir)

    if args.with_log:
        print("== 游戏内（进对局之后）==")
        check_log(args.loader_log)
        check_lua_log(args.lua_log)

    print()
    if failures:
        print("结果：%d 项失败" % len(failures))
        for item in failures:
            print("  - " + item)
        return 1
    print("结果：全部通过（游戏内验证见 Scripts/RequirementSmokeTest.lua 的 PASS/FAIL）")
    return 0


if __name__ == "__main__":
    sys.exit(main())
