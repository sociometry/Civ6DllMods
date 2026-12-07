#pragma once
// ============================================================================
// Civ6SDK/GameCore/Map/MapTerritory.h
//
// GameCore::Map::Territory::Instance —— 领土归属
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
namespace Territory {


class Instance {
public:
    // 0x02C6C0  FeatureTypes, int)
    void ChangeFeatureCount(GameCore::FeatureTypes a0, int a1) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Map::Territory::Instance*, GameCore::FeatureTypes, int)> f{
            "?ChangeFeatureCount@Instance@Territory@Map@GameCore@@QEAAXW4FeatureTypes@4@H@Z", 0x02C6C0 };
        f(this, a0, a1);
    }

    // 0x02C8C0  FeatureTypes) const
    int GetFeatureCount(GameCore::FeatureTypes a0) const {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(const GameCore::Map::Territory::Instance*, GameCore::FeatureTypes)> f{
            "?GetFeatureCount@Instance@Territory@Map@GameCore@@QEBAHW4FeatureTypes@4@@Z", 0x02C8C0 };
        return f(this, a0);
    }

    // 0x02C900  TerrainClassTypes)
    void Initialize(unsigned int a0, GameCore::TerrainClassTypes a1) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Map::Territory::Instance*, unsigned int, GameCore::TerrainClassTypes)> f{
            "?Initialize@Instance@Territory@Map@GameCore@@QEAAXIW4TerrainClassTypes@4@@Z", 0x02C900 };
        f(this, a0, a1);
    }

    // 0x02CDA0  Reset(void)
    void Reset() {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Map::Territory::Instance*)> f{
            "?Reset@Instance@Territory@Map@GameCore@@QEAAXXZ", 0x02CDA0 };
        f(this);
    }

    // 0x02CE30  SetIsLake(bool)
    void SetIsLake(bool a0) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Map::Territory::Instance*, bool)> f{
            "?SetIsLake@Instance@Territory@Map@GameCore@@QEAAX_N@Z", 0x02CE30 };
        f(this, a0);
    }

    // 0x02CE60  SetIsSea(bool)
    void SetIsSea(bool a0) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Map::Territory::Instance*, bool)> f{
            "?SetIsSea@Instance@Territory@Map@GameCore@@QEAAX_N@Z", 0x02CE60 };
        f(this, a0);
    }
};
}  // namespace Territory

}  // namespace Map
}  // namespace GameCore
