#pragma once
// ============================================================================
// Civ6SDK/GameCore/Entities/BarbarianClans.h
//
// GameCore::Barbarian::ClansManager —— 蛮族氏族（XP2）
//
// 签名来自 GameCore_XP2_FinalRelease.map，用 tools/rva_to_symbol.exe
// 确认在 Loader 符号库中存在。只收两者都有的。
// ============================================================================

#include "Civ6SDK/GameCore/Entities/Common.h"

struct lua_State;

namespace GameCore {
namespace City {
class Instance;
}  // namespace City
}  // namespace GameCore
namespace GameCore {
namespace District {
class Instance;
}  // namespace District
}  // namespace GameCore
namespace GameCore {
namespace Player {
class Instance;
}  // namespace Player
}  // namespace GameCore
namespace GameCore {
namespace Unit {
class Instance;
}  // namespace Unit
}  // namespace GameCore

namespace GameCore {
namespace Barbarian {
class ClansManager {
public:
    // 0x6203D0  CountConversionCandidatesAvailable(void) const)
    int CountConversionCandidatesAvailable() const {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(const GameCore::Barbarian::ClansManager*)> f{
            "?CountConversionCandidatesAvailable@ClansManager@Barbarian@GameCore@@QEBAHXZ", 0x6203d0 };
        return f(this);
    }

    // 0x620430  DoTurnActivate(bool))
    void DoTurnActivate(bool a0) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Barbarian::ClansManager*, bool)> f{
            "?DoTurnActivate@ClansManager@Barbarian@GameCore@@QEAAX_N@Z", 0x620430 };
        f(this, a0);
    }

    // 0x6209E0  GetBribeClanGoldCost(int, enum GameCore::PlayerTypes) const)
    int GetBribeClanGoldCost(int a0, GameCore::PlayerTypes a1) const {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(const GameCore::Barbarian::ClansManager*, int, GameCore::PlayerTypes)> f{
            "?GetBribeClanGoldCost@ClansManager@Barbarian@GameCore@@QEBAHHW4PlayerTypes@3@@Z", 0x6209e0 };
        return f(this, a0, a1);
    }

    // 0x620AE0  GetCurrentEra(void) const)
    GameCore::EraTypes GetCurrentEra() const {
        static Civ6SDK::GameCoreFunction<GameCore::EraTypes(__fastcall*)(const GameCore::Barbarian::ClansManager*)> f{
            "?GetCurrentEra@ClansManager@Barbarian@GameCore@@AEBA?AW4EraTypes@3@XZ", 0x620ae0 };
        return f(this);
    }

    // 0x620B10  GetHireClanGoldCost(int, enum GameCore::PlayerTypes, enum GameCore::UnitTypes) const)
    int GetHireClanGoldCost(int a0, GameCore::PlayerTypes a1, GameCore::UnitTypes a2) const {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(const GameCore::Barbarian::ClansManager*, int, GameCore::PlayerTypes, GameCore::UnitTypes)> f{
            "?GetHireClanGoldCost@ClansManager@Barbarian@GameCore@@QEBAHHW4PlayerTypes@3@W4UnitTypes@3@@Z", 0x620b10 };
        return f(this, a0, a1, a2);
    }

    // 0x620BC0  GetInciteClanGoldCost(int, enum GameCore::PlayerTypes, enum GameCore::PlayerTypes) const)
    int GetInciteClanGoldCost(int a0, GameCore::PlayerTypes a1, GameCore::PlayerTypes a2) const {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(const GameCore::Barbarian::ClansManager*, int, GameCore::PlayerTypes, GameCore::PlayerTypes)> f{
            "?GetInciteClanGoldCost@ClansManager@Barbarian@GameCore@@QEBAHHW4PlayerTypes@3@0@Z", 0x620bc0 };
        return f(this, a0, a1, a2);
    }

    // 0x620E30  GetRaidClanGoldReward(int, enum GameCore::PlayerTypes) const)
    int GetRaidClanGoldReward(int a0, GameCore::PlayerTypes a1) const {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(const GameCore::Barbarian::ClansManager*, int, GameCore::PlayerTypes)> f{
            "?GetRaidClanGoldReward@ClansManager@Barbarian@GameCore@@QEBAHHW4PlayerTypes@3@@Z", 0x620e30 };
        return f(this, a0, a1);
    }

    // 0x620ED0  GetRansomClanGoldCost(int, enum GameCore::PlayerTypes, class GameCore::Unit::Instance *) co)
    int GetRansomClanGoldCost(int a0, GameCore::PlayerTypes a1, GameCore::Unit::Instance* a2) const {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(const GameCore::Barbarian::ClansManager*, int, GameCore::PlayerTypes, GameCore::Unit::Instance*)> f{
            "?GetRansomClanGoldCost@ClansManager@Barbarian@GameCore@@QEBAHHW4PlayerTypes@3@PEAVInstance@Unit@3@@Z", 0x620ed0 };
        return f(this, a0, a1, a2);
    }

    // 0x621290  InitializeLogging()
    void InitializeLogging() {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Barbarian::ClansManager*)> f{
            "?InitializeLogging@ClansManager@Barbarian@GameCore@@AEAAXXZ", 0x621290 };
        f(this);
    }

    // 0x621360  InitializePostLoad()
    void InitializePostLoad() {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Barbarian::ClansManager*)> f{
            "?InitializePostLoad@ClansManager@Barbarian@GameCore@@QEAAXXZ", 0x621360 };
        f(this);
    }

    // 0x6213a0  IsActive()
    static bool IsActive() {
        static Civ6SDK::GameCoreFunction<bool(__fastcall*)(void)> f{
            "?IsActive@ClansManager@Barbarian@GameCore@@SA_NXZ", 0x6213a0 };
        return f();
    }

    // 0x6213c0  IsClanExcludeUnitType(enum GameCore::UnitTypes) const)
    bool IsClanExcludeUnitType(GameCore::UnitTypes a0) const {
        static Civ6SDK::GameCoreFunction<bool(__fastcall*)(const GameCore::Barbarian::ClansManager*, GameCore::UnitTypes)> f{
            "?IsClanExcludeUnitType@ClansManager@Barbarian@GameCore@@QEBA_NW4UnitTypes@3@@Z", 0x6213c0 };
        return f(this, a0);
    }

    // 0x621870  LogStats()
    void LogStats() {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Barbarian::ClansManager*)> f{
            "?LogStats@ClansManager@Barbarian@GameCore@@AEAAXXZ", 0x621870 };
        f(this);
    }

    // 0x621D20  OnCityBuilt(class GameCore::City::Instance *))
    void OnCityBuilt(GameCore::City::Instance* a0) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Barbarian::ClansManager*, GameCore::City::Instance*)> f{
            "?OnCityBuilt@ClansManager@Barbarian@GameCore@@AEAAXPEAVInstance@City@3@@Z", 0x621d20 };
        f(this, a0);
    }

    // 0x621E40  OnGameStarted()
    void OnGameStarted() {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Barbarian::ClansManager*)> f{
            "?OnGameStarted@ClansManager@Barbarian@GameCore@@QEAAXXZ", 0x621e40 };
        f(this);
    }

    // 0x621E80  OnGameTurnEnded(unsigned int))
    void OnGameTurnEnded(unsigned int a0) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Barbarian::ClansManager*, unsigned int)> f{
            "?OnGameTurnEnded@ClansManager@Barbarian@GameCore@@AEAAXI@Z", 0x621e80 };
        f(this, a0);
    }

    // 0x623A60  RebuildUniqueUnitClaimList()
    void RebuildUniqueUnitClaimList() {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Barbarian::ClansManager*)> f{
            "?RebuildUniqueUnitClaimList@ClansManager@Barbarian@GameCore@@AEAAXXZ", 0x623a60 };
        f(this);
    }

    // 0x623C70  RefreshAllTribeConversionValidity()
    void RefreshAllTribeConversionValidity() {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Barbarian::ClansManager*)> f{
            "?RefreshAllTribeConversionValidity@ClansManager@Barbarian@GameCore@@QEAAXXZ", 0x623c70 };
        f(this);
    }

    // 0x623D60  Reset()
    void Reset() {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Barbarian::ClansManager*)> f{
            "?Reset@ClansManager@Barbarian@GameCore@@UEAAXXZ", 0x623d60 };
        f(this);
    }

    // 0x624030  SelectNextTribeToClaimUniqueUnit()
    int SelectNextTribeToClaimUniqueUnit() {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(GameCore::Barbarian::ClansManager*)> f{
            "?SelectNextTribeToClaimUniqueUnit@ClansManager@Barbarian@GameCore@@QEAAHXZ", 0x624030 };
        return f(this);
    }

    // 0x6243c0  SubscribeToSignals()
    void SubscribeToSignals() {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Barbarian::ClansManager*)> f{
            "?SubscribeToSignals@ClansManager@Barbarian@GameCore@@AEAAXXZ", 0x6243c0 };
        f(this);
    }

    // 0x624E30  TribeClaimUniqueUnit(int, int))
    void TribeClaimUniqueUnit(int a0, int a1) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Barbarian::ClansManager*, int, int)> f{
            "?TribeClaimUniqueUnit@ClansManager@Barbarian@GameCore@@AEAAXHH@Z", 0x624e30 };
        f(this, a0, a1);
    }

    // 0x624EF0  Uninitialize()
    void Uninitialize() {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Barbarian::ClansManager*)> f{
            "?Uninitialize@ClansManager@Barbarian@GameCore@@UEAAXXZ", 0x624ef0 };
        f(this);
    }

    // 0x624F00  UnsubscribeFromSignals()
    void UnsubscribeFromSignals() {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Barbarian::ClansManager*)> f{
            "?UnsubscribeFromSignals@ClansManager@Barbarian@GameCore@@AEAAXXZ", 0x624f00 };
        f(this);
    }
};

}  // namespace Barbarian
}  // namespace GameCore

