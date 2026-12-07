#pragma once

struct HookAPI;

// TerrainTypeRefresh —— 给 TerrainBuilder.SetTerrainType 补发地形状态事件（BugFix 分类）
//
// ---------------------------------------------------------------------------
// 缺陷
// ---------------------------------------------------------------------------
// Lua 的 TerrainBuilder.SetTerrainType（RVA 0x23080）只走到
// GameCore::Map::Terrain::Builder::SetTerrainType（RVA 0x5DC730），而它对外的
// 全部通知只有一条：
//
//   GameCore::Reporting::Event::Send(TERRAIN_TYPE_CHANGED = 0x13AE3A55, plot, player)
//
// 这个事件在 exe 侧被 Translate::TerrainTypeChanged 译成 GameCoreEvent #149，
// 订阅者是「战略视图 / 小地图」那条链（终止于
// StrategicView::UpdateCoveredBlendTiles），**不碰 TerrainContext**。
//
// 而真正重建 3D 地形模型、重算水面材质的是 exe 的
// WorldView::TerrainState_Changed（RVA 0x547330），它订阅的是 GameCoreEvent #151，
// 只由低 32 位 0xFC5EAC6E 的报告事件驱动：
//
//   SetSubmerged   0x9FA0D089FC5EAC6E   (submerged)
//   SetFlooded     0x1C8FA8D7FC5EAC6E   (flooded)
//   SetProtected   0xC86A06F6FC5EAC6E   (protected)
//   火山喷发       0x280F6A6FFC5EAC6E
//
// SetTerrainType 全链一次都不发这个事件，于是：
//   地形层脏位（ScriptTracker，掩码 0x1000）不置位
//     -> Terrain::UpdateGrid::SetDirty 不执行
//     -> TerrainContext::ProcessUpdates 里没有这个格子
//     -> Terrain::Cell::BakeCell 不重烘
//     -> 3D 模型与水面材质停在旧状态（存档再读档才正常，因为整图重建绕过了增量刷新）。
//
// 完整取证链见 docs/analysis/SET_TERRAIN_TYPE_NO_MODEL_REFRESH.md（docs/analysis/ 已被 .gitignore 忽略，克隆后没有这份文件）。
//
// ---------------------------------------------------------------------------
// 修法：hook _SetTerrainType，成功后补发与「地形属性变化」等价的状态事件
// ---------------------------------------------------------------------------
// hook 点选 Builder::_SetTerrainType（RVA 0x5DD130）而不是 SetTerrainType：
//
//   * _SetTerrainType 是**唯一真正改地块数据**的函数，两个 SetTerrainType 重载
//     （普通版 / 带 ContinentTypes 版）都经过它，WorldBuilder 编辑器路径也经过它；
//   * 它返回 bool —— true 表示"确实改了"，false 表示"地形没变/参数非法"。
//     只有返回 true 才需要刷新，晚于它的 SetTerrainType 里还夹着
//     EditPlayerVisibility 门控，hook 点放在这层更干净；
//   * 它不带 player 参数，补发事件时用 EditMap()->EditPlayerVisibility 自己取。
//
// detour 行为：调原函数 -> 若返回 true 且不在生成期 -> 补发状态事件 -> 原样返回。
// 除补发事件外**不改动任何原有语义**（不改地块、不改游戏状态、不吞返回值）。
//
// ---------------------------------------------------------------------------
// 补发哪一种状态事件
// ---------------------------------------------------------------------------
// TerrainStateChanged_EventData 的有效字段是 (coord, hashHigh=子类型, submerged, visibility)，
// 而 exe 侧 TerrainState_Changed 对子类型做了区分：
//
//   0x1C8FA8D7 (flooded)   -> 走 Clutter 可见性那一支
//   0x9FA0D089 (submerged) -> 走 sub_140599D70 + Clutter 抑制
//   其它值                 -> 三个公共步骤照常执行（这正是不需要额外分支的部分）
//
// 三个公共步骤（ScriptTracker 置脏位、SetWaterType 换材质、LandmarkManager 刷新）
// 与子类型无关，所以选 submerged 这一支即可覆盖「重烘地形 + 换水面材质」。
//
// 【两个字段必须填 false / 0】
//   submerged = false —— 填 true 会让引擎按「这块地真的被海水淹了」处理，
//     触发 SetClutterSuppressed(..., true) 抑制植被，且 sub_140599D70 会做
//     淹没专属的额外地块处理。填 false 时该分支退化为空操作，只保留公共步骤。
//   visibility = 0 —— 只参与 flooded/submerged 分支内部的可见性判断，
//     三个公共步骤完全不读它。
void TerrainTypeRefresh_Init(HookAPI* api);
void TerrainTypeRefresh_Shutdown();
