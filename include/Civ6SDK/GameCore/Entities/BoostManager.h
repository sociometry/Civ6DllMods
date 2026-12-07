#pragma once
// ============================================================================
// Civ6SDK/GameCore/Entities/BoostManager.h
//
// GameCore::Boost::Manager —— 尤里卡 / 鼓舞 —— 43/48 = 90%
//
// 签名来自 GameCore_XP2_FinalRelease.map，用 tools/rva_to_symbol.exe
// 确认在 Loader 符号库中存在。只收两者都有的。
// ============================================================================

#include "Civ6SDK/GameCore/Entities/Common.h"

struct lua_State;

namespace GameCore {
namespace Boost {
class Manager {
public:
    // 0x0EE020  PublishTelemetry(class GameCore::Player::Instance const *, char const *))
    void PublishTelemetry(GameCore::Player::Instance const* a0, char const* a1) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Boost::Manager*, GameCore::Player::Instance const*, char const*)> f{
            "?PublishTelemetry@Manager@Boost@GameCore@@AEAAXPEBVInstance@Player@3@PEBD@Z", 0x0EE020 };
        f(this, a0, a1);
    }

    // 0x0EE4A0  RemoveRequirement(class std::shared_ptr<class GameEffects::IRequirementSet> const &))
    void RemoveRequirement(std::shared_ptr<GameEffects::IRequirementSet> const& a0) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Boost::Manager*, std::shared_ptr<GameEffects::IRequirementSet> const&)> f{
            "?RemoveRequirement@Manager@Boost@GameCore@@AEAAXAEBV?$shared_ptr@VIRequirementSet@GameEffects@@@std@@@Z", 0x0EE4A0 };
        f(this, a0);
    }

    // 0x0EE8B0  Uninitialize()
    void Uninitialize() {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Boost::Manager*)> f{
            "?Uninitialize@Manager@Boost@GameCore@@UEAAXXZ", 0x0EE8B0 };
        f(this);
    }
};

}  // namespace Boost
}  // namespace GameCore

