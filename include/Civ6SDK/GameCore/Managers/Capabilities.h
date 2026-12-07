#pragma once
// ============================================================================
// Civ6SDK/GameCore/Managers/Capabilities.h
//
// GameCore::Game::Capabilities::Manager —— 能力/特性开关
//
// 签名来自 GameCore_XP2_FinalRelease.map，用 tools/rva_to_symbol.exe
// 确认在 Loader 符号库中存在。只收两者都有的。
// ============================================================================

#include "Civ6SDK/GameCore/Entities/Common.h"

struct lua_State;

namespace GameCore::Game::Capabilities {

class Manager {
public:
    // 0x0482F0  PlayerTypes, unsigned int) const
    GameCore::AllowanceTypes GetAllowance(GameCore::PlayerTypes a0, unsigned int a1) const {
        static Civ6SDK::GameCoreFunction<GameCore::AllowanceTypes(__fastcall*)(const GameCore::Game::Capabilities::Manager*, GameCore::PlayerTypes, unsigned int)> f{
            "?GetAllowance@Manager@Capabilities@Game@GameCore@@QEBA?AW4AllowanceTypes@4@W4PlayerTypes@4@I@Z", 0x0482F0 };
        return f(this, a0, a1);
    }

    // 0x0484E0  HasCapability(unsigned int) const
    bool HasCapability(unsigned int a0) const {
        static Civ6SDK::GameCoreFunction<bool(__fastcall*)(const GameCore::Game::Capabilities::Manager*, unsigned int)> f{
            "?HasCapability@Manager@Capabilities@Game@GameCore@@QEBA_NI@Z", 0x0484E0 };
        return f(this, a0);
    }

    // 0x048530  HasCapability(char const *) const
    bool HasCapability(char const* a0) const {
        static Civ6SDK::GameCoreFunction<bool(__fastcall*)(const GameCore::Game::Capabilities::Manager*, char const*)> f{
            "?HasCapability@Manager@Capabilities@Game@GameCore@@QEBA_NPEBD@Z", 0x048530 };
        return f(this, a0);
    }

    // 0x048760  IntializePlayerAllowances(void)
    void IntializePlayerAllowances() {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Game::Capabilities::Manager*)> f{
            "?IntializePlayerAllowances@Manager@Capabilities@Game@GameCore@@AEAAXXZ", 0x048760 };
        f(this);
    }
};

}  // namespace GameCore::Game::Capabilities
