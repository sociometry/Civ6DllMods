#pragma once
// ============================================================================
// Civ6SDK/GameCore/Managers/Gossip.h
//
// GameCore::Game::Gossip::Manager —— 流言（外交情报）
//
// 签名来自 GameCore_XP2_FinalRelease.map，用 tools/rva_to_symbol.exe
// 确认在 Loader 符号库中存在。只收两者都有的。
// ============================================================================

#include "Civ6SDK/GameCore/Entities/Common.h"

struct lua_State;

namespace GameCore::Game::Gossip {

class Manager {
public:
    // 0x1F67E0  Instance const *)
    void OnTurnStart(GameCore::Player::Instance const* a0) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Game::Gossip::Manager*, GameCore::Player::Instance const*)> f{
            "?OnTurnStart@Manager@Gossip@Game@GameCore@@AEAAXPEBVInstance@Player@4@@Z", 0x1f6ea0 };
        f(this, a0);
    }

    // 0x1F7810  SubscribeToSignals(void)
    void SubscribeToSignals() {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Game::Gossip::Manager*)> f{
            "?SubscribeToSignals@Manager@Gossip@Game@GameCore@@AEAAXXZ", 0x1f7810 };
        f(this);
    }

    // 0x1F7940  Uninitialize(void)
    void Uninitialize() {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Game::Gossip::Manager*)> f{
            "?Uninitialize@Manager@Gossip@Game@GameCore@@UEAAXXZ", 0x1f7940 };
        f(this);
    }

    // 0x1F7970  UnsubscribeToSignals(void)
    void UnsubscribeToSignals() {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Game::Gossip::Manager*)> f{
            "?UnsubscribeToSignals@Manager@Gossip@Game@GameCore@@AEAAXXZ", 0x1f7970 };
        f(this);
    }
};

}  // namespace GameCore::Game::Gossip
