#pragma once
// ============================================================================
// Civ6SDK/GameCore/Map/MapRiver.h
//
// GameCore::Map::River::Instance —— 河流
//
// 签名来自 GameCore_XP2_FinalRelease.map，用 tools/rva_to_symbol.exe
// 确认在 Loader 符号库中存在。只收两者都有的。
// ============================================================================

#include "Civ6SDK/GameCore/Entities/Common.h"

// Map 子命名空间的前向声明。必须放在 GameCore::Map 外面 ——
// 在 Map 内部写 ::GameCore::Map::Continent::Instance 时，
// 编译器要先知道 Continent 是个命名空间。
namespace GameCore {
namespace Map {
namespace Continent  { class Instance; }
namespace Region     { class Instance; }
namespace Area       { class Instance; }
namespace River      { class Instance; }
namespace Territory  { class Instance; }
namespace Feature    { class Instance; }
namespace Improvement{ class Instance; }
namespace Landmass   { class Instance; }
namespace StartRegion{ class Instance; }
namespace Route      { namespace Portal { class Instance; } }
namespace Player     { namespace Visibility { class Instance; } }
}  // namespace Map
}  // namespace GameCore

namespace GameCore {
namespace Map {
namespace River {


class Instance {
public:
    // 0x72E4A0  GetRiverEdgeIndex(int, int) const
    int GetRiverEdgeIndex(int a0, int a1) const {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(const GameCore::Map::River::Instance*, int, int)> f{
            "?GetRiverEdgeIndex@Instance@River@Map@GameCore@@QEBAHHH@Z", 0x72e4a0 };
        return f(this, a0, a1);
    }

    // 0x72E480  DirectionTypes) const
    int GetRiverEdgeIndex(int a0, GameCore::DirectionTypes a1) const {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(const GameCore::Map::River::Instance*, int, GameCore::DirectionTypes)> f{
            "?GetRiverEdgeIndex@Instance@River@Map@GameCore@@QEBAHHW4DirectionTypes@4@@Z", 0x72e530 };
        return f(this, a0, a1);
    }

    // 0x72F380  InsertEdge(int, int, int)
    bool InsertEdge(int a0, int a1, int a2) {
        static Civ6SDK::GameCoreFunction<bool(__fastcall*)(GameCore::Map::River::Instance*, int, int, int)> f{
            "?InsertEdge@Instance@River@Map@GameCore@@IEAA_NHHH@Z", 0x72f380 };
        return f(this, a0, a1, a2);
    }

    // 0x72F620  IsEdgeInRiver(int, int) const
    bool IsEdgeInRiver(int a0, int a1) const {
        static Civ6SDK::GameCoreFunction<bool(__fastcall*)(const GameCore::Map::River::Instance*, int, int)> f{
            "?IsEdgeInRiver@Instance@River@Map@GameCore@@QEBA_NHH@Z", 0x72f620 };
        return f(this, a0, a1);
    }

    // 0x72F870  IsPlotInRiver(int) const
    bool IsPlotInRiver(int a0) const {
        static Civ6SDK::GameCoreFunction<bool(__fastcall*)(const GameCore::Map::River::Instance*, int)> f{
            "?IsPlotInRiver@Instance@River@Map@GameCore@@QEBA_NH@Z", 0x72f870 };
        return f(this, a0);
    }

    // 0x7302f0  RebuildPlotList(void)
    void RebuildPlotList() {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Map::River::Instance*)> f{
            "?RebuildPlotList@Instance@River@Map@GameCore@@IEAAXXZ", 0x7302f0 };
        f(this);
    }

    // 0x730470  RemoveEdge(int, int)
    bool RemoveEdge(int a0, int a1) {
        static Civ6SDK::GameCoreFunction<bool(__fastcall*)(GameCore::Map::River::Instance*, int, int)> f{
            "?RemoveEdge@Instance@River@Map@GameCore@@IEAA_NHH@Z", 0x730470 };
        return f(this, a0, a1);
    }

    // 0x7319c0  StoreRiverFloodingData(void)
    void StoreRiverFloodingData() {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Map::River::Instance*)> f{
            "?StoreRiverFloodingData@Instance@River@Map@GameCore@@QEAAXXZ", 0x7319c0 };
        f(this);
    }
};
}  // namespace River

}  // namespace Map
}  // namespace GameCore
