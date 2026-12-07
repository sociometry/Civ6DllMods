#pragma once
// ============================================================================
// Civ6SDK/GameCore/Map/MapVisibility.h
//
// GameCore::Map::Player::Visibility::Instance —— 地图可见性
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
}  // namespace Map
}  // namespace GameCore

namespace GameCore {
namespace Map {
namespace Player { namespace Visibility {

class Instance {
public:
    // 0x00FBC0  GetVisibilityCount(unsigned int, unsigned int) const
    short GetVisibilityCount(unsigned int a0, unsigned int a1) const {
        static Civ6SDK::GameCoreFunction<short(__fastcall*)(const GameCore::Map::Player::Visibility::Instance*, unsigned int, unsigned int)> f{
            "?GetVisibilityCount@Instance@Visibility@Player@Map@GameCore@@QEBAFII@Z", 0x00FBC0 };
        return f(this, a0, a1);
    }

    // 0x3571E0  PlayerTypes)
    bool AddOutgoingVisibility(GameCore::PlayerTypes a0) {
        static Civ6SDK::GameCoreFunction<bool(__fastcall*)(GameCore::Map::Player::Visibility::Instance*, GameCore::PlayerTypes)> f{
            "?AddOutgoingVisibility@Instance@Visibility@Player@Map@GameCore@@QEAA_NW4PlayerTypes@5@@Z", 0x356aa0 };
        return f(this, a0);
    }

    // 0x3572D0  PlayerTypes)
    bool AddOutgoingVisibilityBlocker(GameCore::PlayerTypes a0) {
        static Civ6SDK::GameCoreFunction<bool(__fastcall*)(GameCore::Map::Player::Visibility::Instance*, GameCore::PlayerTypes)> f{
            "?AddOutgoingVisibilityBlocker@Instance@Visibility@Player@Map@GameCore@@QEAA_NW4PlayerTypes@5@@Z", 0x356b90 };
        return f(this, a0);
    }

    // 0x356ce0  Destroy(void)
    void Destroy() {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Map::Player::Visibility::Instance*)> f{
            "?Destroy@Instance@Visibility@Player@Map@GameCore@@QEAAXXZ", 0x356ce0 };
        f(this);
    }

    // 0x3570B0  GetAdjacentNonRevealedCount(int, int) const
    unsigned int GetAdjacentNonRevealedCount(int a0, int a1) const {
        static Civ6SDK::GameCoreFunction<unsigned int(__fastcall*)(const GameCore::Map::Player::Visibility::Instance*, int, int)> f{
            "?GetAdjacentNonRevealedCount@Instance@Visibility@Player@Map@GameCore@@QEBAIHH@Z", 0x3570b0 };
        return f(this, a0, a1);
    }

    // 0x357AD0  Instance const *) const
    GameCore::RevealedState GetRevealedState(GameCore::Unit::Instance const* a0) const {
        static Civ6SDK::GameCoreFunction<GameCore::RevealedState(__fastcall*)(const GameCore::Map::Player::Visibility::Instance*, GameCore::Unit::Instance const*)> f{
            "?GetRevealedState@Instance@Visibility@Player@Map@GameCore@@QEBA?AW4RevealedState@5@PEBV1Unit@5@@Z", 0x357390 };
        return f(this, a0);
    }

    // 0x357850  IsLayerVisible(unsigned int, unsigned int) const
    bool IsLayerVisible(unsigned int a0, unsigned int a1) const {
        static Civ6SDK::GameCoreFunction<bool(__fastcall*)(const GameCore::Map::Player::Visibility::Instance*, unsigned int, unsigned int)> f{
            "?IsLayerVisible@Instance@Visibility@Player@Map@GameCore@@QEBA_NII@Z", 0x357850 };
        return f(this, a0, a1);
    }

    // 0x358010  Instance const *) const
    bool IsVisible(GameCore::Unit::Instance const* a0) const {
        static Civ6SDK::GameCoreFunction<bool(__fastcall*)(const GameCore::Map::Player::Visibility::Instance*, GameCore::Unit::Instance const*)> f{
            "?IsVisible@Instance@Visibility@Player@Map@GameCore@@QEBA_NPEBV1Unit@5@@Z", 0x3578d0 };
        return f(this, a0);
    }

    // 0x358250  PlayerTypes)
    bool RemoveOutgoingVisibility(GameCore::PlayerTypes a0) {
        static Civ6SDK::GameCoreFunction<bool(__fastcall*)(GameCore::Map::Player::Visibility::Instance*, GameCore::PlayerTypes)> f{
            "?RemoveOutgoingVisibility@Instance@Visibility@Player@Map@GameCore@@QEAA_NW4PlayerTypes@5@@Z", 0x357b10 };
        return f(this, a0);
    }

    // 0x3582F0  PlayerTypes)
    bool RemoveOutgoingVisibilityBlocker(GameCore::PlayerTypes a0) {
        static Civ6SDK::GameCoreFunction<bool(__fastcall*)(GameCore::Map::Player::Visibility::Instance*, GameCore::PlayerTypes)> f{
            "?RemoveOutgoingVisibilityBlocker@Instance@Visibility@Player@Map@GameCore@@QEAA_NW4PlayerTypes@5@@Z", 0x357bb0 };
        return f(this, a0);
    }

    // 0x357dd0  Validate(void)
    void Validate() {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Map::Player::Visibility::Instance*)> f{
            "?Validate@Instance@Visibility@Player@Map@GameCore@@QEAAXXZ", 0x357dd0 };
        f(this);
    }
};

}  // namespace Visibility
}  // namespace Player
}  // namespace Map
}  // namespace GameCore