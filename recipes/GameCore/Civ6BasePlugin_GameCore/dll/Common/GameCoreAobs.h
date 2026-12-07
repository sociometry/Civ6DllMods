#pragma once
#include <cstdint>

// GameCore 侧 HookName 的 AOB 兜底 —— 由 tools/aobgen.py site 生成。
//
// 基准映像：GameCore_XP2_FinalRelease.dll（2026-11-11 更新版）
//           TimeDateStamp 0x6AF3BCB5 / SizeOfImage 0xC60000
//
// 取址顺序是「符号名（SymbolMatch）-> AOB 兜底」。只写符号名有两个隐患：
//   1) 名字写错/写不全（模板实参、lambda 编号、mangled vs demangled）时主路径失败；
//   2) 符号库里根本没有该符号（内联/ICF 后只剩地址）时同样失败。
// 两种情况都只会打一行日志然后功能静默消失。
//
// symdb 已按当前 DLL 重建（pdata 59083 条）。RVA 为当前版坐标；
// 跨版本时由 Loader SymbolMatch 校正，本表提供 AOB 兜底。
//
// rva   : 查表 key
// delta : patchAddr = hit + delta
// index : AOB 多命中时取升序第几个（1 起）

struct GameCoreAob {
    uintptr_t   rva;
    const char* aob;
    int         delta;
    uint32_t    index;      // 仅无合规锚点的例外保留（行内注明）
    const char* name;
};

constexpr GameCoreAob kGameCoreAobs[] = {
    { 0x15d60, "48 89 5C 24 08 48 89 6C 24 10 48 89 74 24 18 48 89 7C 24 20 41 54 41 56 41 57 48 83 EC 20 48 8B 71 48 45 33 E4", 0, 1, "kTargetPlotGetInstance" },
    { 0x5f030, "40 53 48 83 EC 20 48 8B 01 48 8B D9 FF 50 30", 0, 1, "kTargetGetAppeal" },
    { 0x76d70, "48 89 5C 24 08 48 89 74 24 10 57 48 83 EC 20 49 8B F8 48 8B F2 48 8B D9 48 85 D2", 0, 1, "kTargetStringAssign" },
    { 0xda700, "40 53 55 41 56 41 57 48 83 EC 28 48 8B 59 08 45 8B F0 4C 8B FA 48 8B E9 48 85 DB 0F 84 ?? ?? ?? ?? FF 43 50 4C 89 64 24 20 45 33 E4 48 89 74 24 58 48 89 7C 24 60 4C 39 63 48 74 ?? 48 8B 4B 48 44 89 74 24 50 4C 89 7C 24 68", 0, 1, "kTargetDispatch" },
    { 0x109890, "48 89 5C 24 08 48 89 6C 24 10 48 89 74 24 18 4C 89 4C 24 20 57 41 54 41 55 41 56 41 57 48 83 EC 20", 0, 1, "kTargetAddToBuilding" },
    { 0x1c8910, "40 53 48 83 EC 20 8B 1D ?? ?? ?? ?? E8 ?? ?? ?? ?? 4C 8B 40 08 48 8B 48 10 48 B8 39 8E E3 38 8E E3 38 0E 49 2B C8 48 F7 E9 48 C1 FA 04 48 8B C2 48 C1 E8 3F 48 03 D0 3B DA 73 ?? 48 8D 04 DB 48 C1 E0 05 4A 8B 04 00 48 83 C4 20 5B C3 33 C0 48 83 C4 20 5B C3 CC CC CC CC CC CC CC CC CC CC CC 48 89 5C 24 08 48 89 6C 24 10 48 89 74 24 18 57 48 83 EC 30", 0, 1, "kTargetCultureEdit" },
    { 0x6e81d0, "48 89 5C 24 08 48 89 74 24 10 57 48 83 EC 20 8B FA 48 8B F1 E8 ?? ?? ?? ??", 0, 1, "kTargetPlayerGetInstance" },
    {0x6fff10,"48 89 5C 24 08 48 89 6C 24 10 48 89 74 24 18 48 89 7C 24 20 41 54 41 56 41 57 48 83 EC 20 48 8B 71 48 45 0F B6 F8 48 2B 71 50 4C 8D 05 ?? ?? ?? ?? 45 33 E4 48 C1 FE 04 44 8B F2 48 8B D9",0,110,"kTargetExpGetInstance"},   // 例外：无合规锚点（间接 dispatch），暂保留 index
    {0x713a00,"48 89 5C 24 08 48 89 6C 24 10 48 89 74 24 18 48 89 7C 24 20 41 54 41 56 41 57 48 83 EC 20 48 8B 71 48 45 0F B6 F8 48 2B 71 50 4C 8D 05 ?? ?? ?? ?? 45 33 E4 48 C1 FE 04 44 8B F2 48 8B D9",0,119,"kTargetGovGetInstance"},   // 例外：无合规锚点（间接 dispatch），暂保留 index
    {0x8a3890,"48 89 5C 24 08 48 89 6C 24 10 48 89 74 24 18 57 48 83 EC 40 41 B9 33 00 00 00 C7 44 24 20 55 3F D3 7A 49 8B E8 48 8B FA 48 8D 15 ?? ?? ?? ?? 45 8D 41 06 41 8D 49 ED E8 ?? ?? ?? ?? 48 8B D8 48 85 C0 74 ?? C7 40 08 01 00 00 00 33 C9 C7 40 0C 01 00 00 00 48 8D 05 ?? ?? ?? ?? 48 89 03 48 8D 43 10 48 89 08 48 89 48 08 48 85 C0 74 ?? 48 89 48 08 48 8D 0D ?? ?? ?? ?? 48 89 08 48 8D 73 10 48 89 74 24 30 48 85 F6 74 ?? 48 8B D5 48 8B CE E8 ?? ?? ?? ?? 84 C0 74 ?? 48 89 37 48 89 5F 08",0,383,"kTargetDonorCreate"},   // 例外：无合规锚点（间接 dispatch），暂保留 index
    { 0x956600, "48 8B C4 53 41 57", 0, 1, "kTargetArgGetStringValue" },
    {0x95b100,"48 83 EC 28 65 48 8B 04 25 58 00 00 00 8B 0D ?? ?? ?? ?? BA 04 00 00 00 48 8B 0C C8 8B 04 0A 39 05 ?? ?? ?? ?? 7F ?? 48 8D 05 ?? ?? ?? ?? 48 83 C4 28 C3 48 8D 0D ?? ?? ?? ?? E8 ?? ?? ?? ??",0,23,"kTargetRegistryGetTypes"},   // 例外：无合规锚点（间接 dispatch），暂保留 index
    { 0x95e180, "48 89 6C 24 18 57 48 81 EC 80 00 00 00 48 8B EA 48 8B F9 48 85 D2 0F 84 ?? ?? ?? ?? 48 8D 54 24 30 48 8B CD E8 ?? ?? ?? ?? 48 8B 44 24 30 48 85 C0 0F 85 ?? ?? ?? ??", 0, 1, "kTargetMakeObjectCity" },
};

constexpr size_t kGameCoreAobsCount = sizeof(kGameCoreAobs) / sizeof(kGameCoreAobs[0]);
