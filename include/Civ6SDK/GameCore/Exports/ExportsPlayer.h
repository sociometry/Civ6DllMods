#pragma once
// ============================================================================
// Civ6SDK/GameCore/Exports/ExportsPlayer.h
//
// GameCore::Exports::Player —— 按类型取玩家侧定义 —— 49/51 = 96%
//
// 签名来自 GameCore_XP2_FinalRelease.map，用 tools/rva_to_symbol.exe
// 确认在 Loader 符号库中存在。只收两者都有的。
// ============================================================================

#include "Civ6SDK/GameCore/Entities/Common.h"

struct lua_State;

namespace GameCore {
namespace Exports {
class Player {
public:
    // 0x59C900  Destroy()
    void Destroy() {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Exports::Player*)> f{
            "?Destroy@Player@Exports@GameCore@@MEAAXXZ", 0x59c900 };
        f(this);
    }

    // 0x59CCF0  GetCivilization(void) const)
    GameCore::CivilizationTypes GetCivilization() const {
        static Civ6SDK::GameCoreFunction<GameCore::CivilizationTypes(__fastcall*)(const GameCore::Exports::Player*)> f{
            "?GetCivilization@Player@Exports@GameCore@@UEBA?AW4CivilizationTypes@3@XZ", 0x59ccf0 };
        return f(this);
    }

    // 0x59CE90  GetEra(void) const)
    GameCore::EraTypes GetEra() const {
        static Civ6SDK::GameCoreFunction<GameCore::EraTypes(__fastcall*)(const GameCore::Exports::Player*)> f{
            "?GetEra@Player@Exports@GameCore@@UEBA?AW4EraTypes@3@XZ", 0x59ce90 };
        return f(this);
    }

    // 0x59CEB0  GetFaithBalance(void) const)
    Types::FixedPointT<8> GetFaithBalance() const {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(const GameCore::Exports::Player*, Types::FixedPointT<8>*)> f{
            "?GetFaithBalance@Player@Exports@GameCore@@UEBA?AV?$FixedPointT@$07@@XZ", 0x59ceb0 };
        Types::FixedPointT<8> out{};
        f(this, &out);
        return out;
    }

    // 0x59CF00  GetFavor(void) const)
    int GetFavor() const {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(const GameCore::Exports::Player*)> f{
            "?GetFavor@Player@Exports@GameCore@@UEBAHXZ", 0x59cf00 };
        return f(this);
    }

    // 0x59CF20  GetGoldBalance(void) const)
    Types::FixedPointT<8> GetGoldBalance() const {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(const GameCore::Exports::Player*, Types::FixedPointT<8>*)> f{
            "?GetGoldBalance@Player@Exports@GameCore@@UEBA?AV?$FixedPointT@$07@@XZ", 0x59cf20 };
        Types::FixedPointT<8> out{};
        f(this, &out);
        return out;
    }

    // 0x59CFF0  GetID(void) const)
    GameCore::PlayerTypes GetID() const {
        static Civ6SDK::GameCoreFunction<GameCore::PlayerTypes(__fastcall*)(const GameCore::Exports::Player*)> f{
            "?GetID@Player@Exports@GameCore@@UEBA?AW4PlayerTypes@3@XZ", 0x59cff0 };
        return f(this);
    }

    // 0x59D190  GetScore(void) const)
    int GetScore() const {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(const GameCore::Exports::Player*)> f{
            "?GetScore@Player@Exports@GameCore@@UEBAHXZ", 0x59d190 };
        return f(this);
    }

    // 0x59D1B0  GetTeam(void) const)
    GameCore::TeamTypes GetTeam() const {
        static Civ6SDK::GameCoreFunction<GameCore::TeamTypes(__fastcall*)(const GameCore::Exports::Player*)> f{
            "?GetTeam@Player@Exports@GameCore@@UEBA?AW4TeamTypes@3@XZ", 0x59d1b0 };
        return f(this);
    }

    // 0x59D3D0  GetYieldRate(enum GameCore::YieldTypes) const)
    Types::FixedPointT<8> GetYieldRate(GameCore::YieldTypes a0) const {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(const GameCore::Exports::Player*, GameCore::YieldTypes, Types::FixedPointT<8>*)> f{
            "?GetYieldRate@Player@Exports@GameCore@@UEBA?AV?$FixedPointT@$07@@W4YieldTypes@3@@Z", 0x59d3d0 };
        Types::FixedPointT<8> out{};
        f(this, a0, &out);
        return out;
    }

    // 0x59D410  IsAlive(void) const)
    bool IsAlive() const {
        static Civ6SDK::GameCoreFunction<bool(__fastcall*)(const GameCore::Exports::Player*)> f{
            "?IsAlive@Player@Exports@GameCore@@UEBA_NXZ", 0x59d410 };
        return f(this);
    }

    // 0x59D430  IsBarbarian(void) const)
    bool IsBarbarian() const {
        static Civ6SDK::GameCoreFunction<bool(__fastcall*)(const GameCore::Exports::Player*)> f{
            "?IsBarbarian@Player@Exports@GameCore@@UEBA_NXZ", 0x59d430 };
        return f(this);
    }

    // 0x59D450  IsHuman(void) const)
    bool IsHuman() const {
        static Civ6SDK::GameCoreFunction<bool(__fastcall*)(const GameCore::Exports::Player*)> f{
            "?IsHuman@Player@Exports@GameCore@@UEBA_NXZ", 0x59d450 };
        return f(this);
    }

    // 0x59D470  IsMajor(void) const)
    bool IsMajor() const {
        static Civ6SDK::GameCoreFunction<bool(__fastcall*)(const GameCore::Exports::Player*)> f{
            "?IsMajor@Player@Exports@GameCore@@UEBA_NXZ", 0x59d470 };
        return f(this);
    }

    // 0x59D490  IsMinor(void) const)
    bool IsMinor() const {
        static Civ6SDK::GameCoreFunction<bool(__fastcall*)(const GameCore::Exports::Player*)> f{
            "?IsMinor@Player@Exports@GameCore@@UEBA_NXZ", 0x59d490 };
        return f(this);
    }

    // 0x59D4B0  IsSimultaneousTurns(void) const)
    bool IsSimultaneousTurns() const {
        static Civ6SDK::GameCoreFunction<bool(__fastcall*)(const GameCore::Exports::Player*)> f{
            "?IsSimultaneousTurns@Player@Exports@GameCore@@UEBA_NXZ", 0x59d4b0 };
        return f(this);
    }

    // 0x59D4D0  IsTurnActive(void) const)
    bool IsTurnActive() const {
        static Civ6SDK::GameCoreFunction<bool(__fastcall*)(const GameCore::Exports::Player*)> f{
            "?IsTurnActive@Player@Exports@GameCore@@UEBA_NXZ", 0x59d4d0 };
        return f(this);
    }

    // 0x59D4F0  NeedsTurnActiveUpdate(void) const)
    bool NeedsTurnActiveUpdate() const {
        static Civ6SDK::GameCoreFunction<bool(__fastcall*)(const GameCore::Exports::Player*)> f{
            "?NeedsTurnActiveUpdate@Player@Exports@GameCore@@UEBA_NXZ", 0x59d4f0 };
        return f(this);
    }

    // 0x59D510  PreviouslyActiveThisTurn(void) const)
    bool PreviouslyActiveThisTurn() const {
        static Civ6SDK::GameCoreFunction<bool(__fastcall*)(const GameCore::Exports::Player*)> f{
            "?PreviouslyActiveThisTurn@Player@Exports@GameCore@@UEBA_NXZ", 0x59d510 };
        return f(this);
    }

    // 0x59D520  Push(struct lua_State *) const)
    void Push(lua_State* a0) const {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(const GameCore::Exports::Player*, lua_State*)> f{
            "?Push@Player@Exports@GameCore@@UEBAXPEAUlua_State@@@Z", 0x59d520 };
        f(this, a0);
    }

    // 0x59D720  WasEverAlive(void) const)
    bool WasEverAlive() const {
        static Civ6SDK::GameCoreFunction<bool(__fastcall*)(const GameCore::Exports::Player*)> f{
            "?WasEverAlive@Player@Exports@GameCore@@UEBA_NXZ", 0x59d720 };
        return f(this);
    }
};

}  // namespace Exports
}  // namespace GameCore

