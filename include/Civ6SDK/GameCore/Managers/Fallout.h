#pragma once
// ============================================================================
// Civ6SDK/GameCore/Managers/Fallout.h
//
// GameCore::Game::Fallout::Manager —— 辐射落尘
//
// 签名来自 GameCore_XP2_FinalRelease.map，用 tools/rva_to_symbol.exe
// 确认在 Loader 符号库中存在。只收两者都有的。
// ============================================================================

#include "Civ6SDK/GameCore/Entities/Common.h"

struct lua_State;

namespace GameCore::Game::Fallout {

class Manager {
public:
    // 0x1EDD60  AddFallout(int, int)
    bool AddFallout(int a0, int a1) {
        static Civ6SDK::GameCoreFunction<bool(__fastcall*)(GameCore::Game::Fallout::Manager*, int, int)> f{
            "?AddFallout@Manager@Fallout@Game@GameCore@@QEAA_NHH@Z", 0x1edd60 };
        return f(this, a0, a1);
    }

    // 0x1ED840  PlayerTypes)
    void AddNuclearReactor(int a0, GameCore::PlayerTypes a1) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Game::Fallout::Manager*, int, GameCore::PlayerTypes)> f{
            "?AddNuclearReactor@Manager@Fallout@Game@GameCore@@QEAAXHW4PlayerTypes@4@@Z", 0x1edf00 };
        f(this, a0, a1);
    }

    // 0x1EDFC0  DoTurn(void)
    void DoTurn() {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Game::Fallout::Manager*)> f{
            "?DoTurn@Manager@Fallout@Game@GameCore@@UEAAXXZ", 0x1edfc0 };
        f(this);
    }

    // 0x1ED9A0  Instance const *, int) const
    Types::FixedPointT<8> GetChanceOfNuclearAccident(GameCore::City::Instance const* a0, int a1) const {
        static Civ6SDK::GameCoreFunction<Types::FixedPointT<8>(__fastcall*)(const GameCore::Game::Fallout::Manager*, GameCore::City::Instance const*, int)> f{
            "?GetChanceOfNuclearAccident@Manager@Fallout@Game@GameCore@@QEBA?AV?$FixedPointT@$07@@PEBVInstance@City@4@H@Z", 0x1ee060 };
        return f(this, a0, a1);
    }

    // 0x1EDC80  Instance const *) const
    int GetReactorAge(GameCore::City::Instance const* a0) const {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(const GameCore::Game::Fallout::Manager*, GameCore::City::Instance const*)> f{
            "?GetReactorAge@Manager@Fallout@Game@GameCore@@QEBAHPEBVInstance@City@4@@Z", 0x1ee340 };
        return f(this, a0);
    }

    // 0x1EEA20  RemoveFallout(int)
    void RemoveFallout(int a0) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Game::Fallout::Manager*, int)> f{
            "?RemoveFallout@Manager@Fallout@Game@GameCore@@QEAAXH@Z", 0x1eea20 };
        f(this, a0);
    }

    // 0x1EEB80  Reset(void)
    void Reset() {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Game::Fallout::Manager*)> f{
            "?Reset@Manager@Fallout@Game@GameCore@@UEAAXXZ", 0x1eeb80 };
        f(this);
    }

    // 0x1EEB90  ResetReactorAge(int)
    void ResetReactorAge(int a0) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Game::Fallout::Manager*, int)> f{
            "?ResetReactorAge@Manager@Fallout@Game@GameCore@@QEAAXH@Z", 0x1eeb90 };
        f(this, a0);
    }

    // 0x1EF3C0  SetFalloutPreventsWork(int, bool)
    void SetFalloutPreventsWork(int a0, bool a1) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Game::Fallout::Manager*, int, bool)> f{
            "?SetFalloutPreventsWork@Manager@Fallout@Game@GameCore@@QEAAXH_N@Z", 0x1ef3c0 };
        f(this, a0, a1);
    }

    // 0x1EF4D0  SetFalloutTurnsRemaining(int, int)
    void SetFalloutTurnsRemaining(int a0, int a1) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Game::Fallout::Manager*, int, int)> f{
            "?SetFalloutTurnsRemaining@Manager@Fallout@Game@GameCore@@QEAAXHH@Z", 0x1ef4d0 };
        f(this, a0, a1);
    }

    // 0x1EFAB0  Uninitialize(void)
    void Uninitialize() {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Game::Fallout::Manager*)> f{
            "?Uninitialize@Manager@Fallout@Game@GameCore@@UEAAXXZ", 0x1efab0 };
        f(this);
    }

    // 0x1EFAE0  UpdateFallout(void)
    void UpdateFallout() {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Game::Fallout::Manager*)> f{
            "?UpdateFallout@Manager@Fallout@Game@GameCore@@QEAAXXZ", 0x1efae0 };
        f(this);
    }
};

}  // namespace GameCore::Game::Fallout
