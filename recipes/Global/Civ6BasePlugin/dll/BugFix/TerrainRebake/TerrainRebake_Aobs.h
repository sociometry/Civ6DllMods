#pragma once
#include <cstdint>

// TerrainRebake 的函数目标 AOB 表 —— 由 tools/aobgen.py site 生成。
//
// 基准映像：CivilizationVI.exe（当前版本，DX11）
//           TimeDateStamp 0x6AF3BD12 / SizeOfImage 0x36D2000
//
// 【这不是"防御性兜底"，是跨变体寻址】
//
// 这张表的首要用途不是"主路径失败时再试一次"，而是**区分 DX11 / DX12 两个变体**：
// 同一函数在两个变体里的 RVA 并不相同（实测 ProcessUpdates / RebakeCache /
// TerrainBakeUpdate 在 DX12 上分别落在其它函数 +129 / +1425 / +7664 处）。
// 而 Loader 在"头身份相同"时会走恒等短路（CorrectRvaLocked 的
// if (ctx.identical) return oldRva;），把 DX11 的 RVA 原样返回 —— 那是"别的函数中段"
// 这种可读地址，装钩不会报错，但装错了。
//
// 所以 ResolveExeFn 的流程是：
//   1) ResolveByRva 拿到候选；
//   2) 用本表该条目的开头必配字节做**入口确认**（AobHeadMatch）；
//   3) 不符（= 变体布局不同）则按 AOB 在本变体里重新定位。
//
// rva   : RVA，查表 key，与 kRva* 常量一致（两边都用 DX11 坐标）
// delta : patchAddr = hit + delta（锚点是指令起点，站点可能落在指令中间）

struct TerrainRebakeAob {
    uintptr_t   rva;
    const char* aob;        // 命中即目标（单命中家族）；多命中家族置 nullptr
    int         delta;
    const char* name;
};

constexpr TerrainRebakeAob kTerrainRebakeAobs[] = {
    { 0x609aa0, "48 89 54 24 10 55 53 56 41 57", 0, "kRvaProcessUpdates" },
    { 0x609fb0, "40 53 56 48 83 EC 28 48 8B F1", 0, "kRvaRebakeCache" },
    { 0x60e7a0, "48 89 5C 24 10 44 89 44 24 18 55 56 57 41 54 41 55 41 56 41 57 48 8D 6C 24 90", 0, "kRvaTerrainBakeUpdate" },
    { 0x61ece0, "48 89 4C 24 08 53 57 41 54 41 55 41 57 48 83 EC 60 33 C0", 0, "kRvaFindElemByName" },
    { 0x624520, "48 8B C4 48 89 50 10 55 53 48 8D 68 A1", 0, "kRvaSetupTerrainStyle" },
    { 0x710670, "48 83 EC 28 48 8B C2 41 B8 08 00 00 00", 0, "kRvaFindBLPEntryVS" },
    { 0x769f00, "48 8B 41 10 48 8B D1 48 85 C0", 0, "kRvaFindPackageEntry" },
    { 0x76de20, "48 89 5C 24 10 4C 89 4C 24 20 4C 89 44 24 18 48 89 4C 24 08 55 56 57 41 54 41 55 41 56 41 57 48 8D AC 24 80 FD FF FF", 0, "kRvaLoadPersistent" },
    { 0x944f70, "48 89 5C 24 08 48 89 6C 24 10 48 89 74 24 18 48 89 7C 24 20 41 56 48 83 EC 40 44 8B F1 49 8B F9 48 8D 0D ?? ?? ?? ?? 41 8B F0 8B EA E8 ?? ?? ?? ?? 44 8B 54 24 78 44 8B CE 44 89 54 24 38", 0, "kRvaCreateIB" },
    { 0x951740, "48 83 EC 48 44 0F B7 C1 4C 8D 15 ?? ?? ?? ?? B9 01 00 00 00 4B 8D 04 40 48 03 C0 45 8B 8C C2 80 86 01 00 33 C0 4F 8B 94 C2 40 85 00 00 F0 0F B1 0D ?? ?? ?? ?? 74 ?? 66 0F 1F 84 00 00 00 00 00", 0, "kRvaLockAndFillStaticIB" },
    { 0x951b10, "8B C2 0F B7 D1 48 8D 0D ?? ?? ?? ?? 48 8B 14 D1 8B C8 E9 ?? ?? ?? ?? CC CC CC CC CC CC CC CC CC 40 53", 0, "kRvaLockDynamicVB" },
    { 0x9628c0, "40 53 48 83 EC 20 48 8B DA E8 ?? ?? ?? ?? 8B D0 48 8B CB 48 83 C4 20 5B E9 ?? ?? ?? ?? CC CC CC 48 89 5C 24 08", 0, "kRvaCreateLocalSurface" },
    { 0x962960, "48 89 5C 24 10 48 89 6C 24 18 48 89 74 24 20 57 41 56 41 57 48 83 EC 30 48 8B 41 20 48 8B D9", 0, "kRvaDrawSurface" },
    { 0x9822f0, "B8 10 00 00 00 48 3B D0", 0, "kRvaAlignedMallocPack" },
    { 0xab5c90, "48 89 5C 24 08 48 89 54 24 10 57 48 83 EC 60 0F 29 74 24 50 0F 28 C2", 0, "kRvaGetWorldHeight" },
    { 0xab5e90, "48 89 5C 24 18 55 57 41 56 48 83 EC 20 48 8B EA", 0, "kRvaInsertTileData" },
    { 0xab6290, "4C 89 44 24 18 53 41 56 48 83 EC 38 4C 8B F2 48 8B D9 8B 49 04 42 8D 04 01 99 F7 F9 3B D1 0F 83 ?? ?? ?? ??", 0, "kRvaSetCurrentBlock" },
    { 0xc32390, "48 89 5C 24 18 57 48 83 EC 50 F3 0F 10 01 48 8B FA", 0, "kRvaHexRound" },
    { 0xc33d60, "48 89 5C 24 18 55 56 57 41 54 41 55 41 56 41 57 48 8D AC 24 00 FD FF FF", 0, "kRvaElemInit" },
    { 0xc39740, "48 8B C4 55 41 54 41 56 48 83 EC 50", 0, "kRvaVertexWriter" },
    { 0xc43e90, "4C 89 44 24 18 48 89 54 24 10 48 89 4C 24 08 55 53 56 57 41 54 41 55 41 56 41 57 48 8D 6C 24 F9 48 81 EC B8 00 00 00", 0, "kRvaGenElemSet" },
    { 0xc539a0, "48 89 5C 24 20 48 89 54 24 10 57", 0, "kRvaBuildMapForTile" },
    { 0xc5eb80, "48 8B C4 4C 89 48 20 4C 89 40 18 48 89 48 08 55 53 56 57 41 54 41 55 41 56 41 57 48 8D A8 D8 FE FF FF", 0, "kRvaBakeCell" },
    { 0xc5fc00, "48 89 5C 24 08 48 89 74 24 10 57 48 83 EC 30 8B 42 04", 0, "kRvaCopyBakedTextureSet" },
    { 0xc60200, "48 8B C2 48 C1 E8 20 0F AF 01 03 C2 48 98 48 69 C0 B0 03 00 00", 0, "kRvaGetCellRenderData" },
};

constexpr size_t kTerrainRebakeAobsCount = sizeof(kTerrainRebakeAobs) / sizeof(kTerrainRebakeAobs[0]);
