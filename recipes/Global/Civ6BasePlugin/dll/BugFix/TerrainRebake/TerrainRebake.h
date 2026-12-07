#pragma once

struct HookAPI;

// ===========================================================================
// 状态：开发中。可用但边界很窄 —— 只处理「该格当前只有一个材质段」的纯色地形，
// 遇到过渡格直接放弃并记日志（见文件末尾的「前提与回退」）。
// 出问题时在 Global 的 dllmain.cpp 里注释掉 TerrainRebake_Init / OnMessage 即可，
// 其唯一的调用方是 GameCore 侧 TerrainTypeRefresh 发来的消息。
// ===========================================================================
//
// TerrainRebake —— 运行时改地形类型后，直接重写目标格的渲染材质槽（exe / WorldView 域）
//
// ---------------------------------------------------------------------------
// 为什么不重建几何（前 11 次尝试的结论）
// ---------------------------------------------------------------------------
// 材质槽在几何生成阶段就被焊死，而几何生成（Synthesis）与 Cell::Manager /
// BlockInitializer / Terrain::Sampler 的资源分配绑在一起。重建其中任何一项，
// 都会破坏地形高度的消费者（TerrainView / ClutterSystem / 装饰物放置…）持有的
// 块坐标与索引缓存，随后在 Terrain::Sampler::GetTriHeightsPredicated 越界。
//
// 详见 docs/analysis/TERRAIN_TYPE_REFRESH_IMPLEMENTATION.md §8.6。
//
// ---------------------------------------------------------------------------
// 这一版的做法：只改最终交给 GPU 的那张表
// ---------------------------------------------------------------------------
// Cell::Manager::GetCellRenderData(coord) 返回的块里，+396 起 526 字节是
// BakeCell 唯一读的东西：
//
//   for (m = 0; m != 64; ++m)
//       if (slots[m].triCount != 0)
//           DrawSurface(MaterialDesc[m], slots[m].startIndex, slots[m].triCount);
//
// 每槽 8 字节 = { 三角形数(低32), 起始索引(高32) }。
//
// 改地形类型（高度与细分都不变）时，索引缓冲的内容和顺序**完全不变**，
// 只是「这一段三角形该用哪个材质画」变了。所以只需要把整个槽从
// 「旧材质的槽位」搬到「新材质的槽位」，startIndex 一个字都不用改。
//
// 这条路不碰 Sampler / HeightDataManager / TerrainView / ClutterSystem / IB / VB，
// 因此前 11 次踩的坑一个都不在路径上。
//
// ---------------------------------------------------------------------------
// 前提与回退
// ---------------------------------------------------------------------------
// 只处理「该格当前只有一个材质段」的情况（纯草/纯沙这类）。检测到多个非零槽
// 就直接放弃并记日志 —— 那时是地形过渡格，分段会变，需要真正的几何重建。
void TerrainRebake_Init(HookAPI* api);
void TerrainRebake_Shutdown();

// 由 dllmain.cpp 的 OnMessage 转发进来（Loader 按插件 DLL 主文件名注册回调）。
void TerrainRebake_OnMessage(const char* topic, const void* data, size_t len);
