#pragma once
// ============================================================================
// Civ6SDK/GameCore/Managers/History.h
//
// GameCore::Game::History::Manager —— 历史记录（时间线）
//
// 签名来自 GameCore_XP2_FinalRelease.map，用 tools/rva_to_symbol.exe
// 确认在 Loader 符号库中存在。只收两者都有的。
// ============================================================================

#include "Civ6SDK/GameCore/Entities/Common.h"

struct lua_State;

namespace GameCore::Game::History {

class Manager {
public:
    // 0x212A30  PlayerTypes) const
    int const GetEraScore(GameCore::MomentTypes a0, GameCore::PlayerTypes a1) const {
        static Civ6SDK::GameCoreFunction<int const(__fastcall*)(const GameCore::Game::History::Manager*, GameCore::MomentTypes, GameCore::PlayerTypes)> f{
            "?GetEraScore@Manager@History@Game@GameCore@@QEBA?BHW4MomentTypes@4@W4PlayerTypes@4@@Z", 0x213130 };
        return f(this, a0, a1);
    }

    // 0x213930  Reset(void)
    void Reset() {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Game::History::Manager*)> f{
            "?Reset@Manager@History@Game@GameCore@@UEAAXXZ", 0x213930 };
        f(this);
    }

    // 0x2139F0  SubscribeToSignals(void)
    void SubscribeToSignals() {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Game::History::Manager*)> f{
            "?SubscribeToSignals@Manager@History@Game@GameCore@@AEAAXXZ", 0x2139f0 };
        f(this);
    }

    // 0x213d80  Uninitialize(void)
    void Uninitialize() {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Game::History::Manager*)> f{
            "?Uninitialize@Manager@History@Game@GameCore@@UEAAXXZ", 0x213d80 };
        f(this);
    }

    // 0x213DA0  UnsubscribeFromSignals(void)
    void UnsubscribeFromSignals() {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Game::History::Manager*)> f{
            "?UnsubscribeFromSignals@Manager@History@Game@GameCore@@AEAAXXZ", 0x213da0 };
        f(this);
    }
};

}  // namespace GameCore::Game::History
