#pragma once
// ============================================================================
// Civ6SDK/GameCore/Entities/Game/GameHeroes.h
//
// GameCore::Game::HeroesManager —— 英雄与传奇（XP2）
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
namespace Game {
class HeroesManager {
public:
    // 0x633EF0  CalculateLoyaltyChangePerTurn(class GameCore::City::Instance const &, class GameCore::Unit::Instanc)
    Types::FixedPointT<8> CalculateLoyaltyChangePerTurn(GameCore::City::Instance const& a0, GameCore::Unit::Instance const* a1) const {
        static Civ6SDK::GameCoreFunction<Types::FixedPointT<8>(__fastcall*)(const GameCore::Game::HeroesManager*, GameCore::City::Instance const&, GameCore::Unit::Instance const*)> f{
            "?CalculateLoyaltyChangePerTurn@HeroesManager@Game@GameCore@@QEBA?AV?$FixedPointT@$07@@AEBVInstance@City@3@PEBV5Unit@3@@Z", 0x633ef0 };
        return f(this, a0, a1);
    }

    // 0x634C80  DoTurn()
    void DoTurn() {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Game::HeroesManager*)> f{
            "?DoTurn@HeroesManager@Game@GameCore@@UEAAXXZ", 0x634c80 };
        f(this);
    }

    // 0x6352F0  GetHeroClassBaseCharges(enum GameCore::HeroClassTypes))
    static int GetHeroClassBaseCharges(GameCore::HeroClassTypes a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(GameCore::HeroClassTypes)> f{
            "?GetHeroClassBaseCharges@HeroesManager@Game@GameCore@@SAHW4HeroClassTypes@3@@Z", 0x6352f0 };
        return f(a0);
    }

    // 0x635370  GetHeroClassUnitType(enum GameCore::HeroClassTypes))
    static GameCore::UnitTypes GetHeroClassUnitType(GameCore::HeroClassTypes a0) {
        static Civ6SDK::GameCoreFunction<GameCore::UnitTypes(__fastcall*)(GameCore::HeroClassTypes)> f{
            "?GetHeroClassUnitType@HeroesManager@Game@GameCore@@SA?AW4UnitTypes@3@W4HeroClassTypes@3@@Z", 0x635370 };
        return f(a0);
    }

    // 0x635530  GetProjectHeroClass(enum GameCore::ProjectTypes) const)
    GameCore::HeroClassTypes GetProjectHeroClass(GameCore::ProjectTypes a0) const {
        static Civ6SDK::GameCoreFunction<GameCore::HeroClassTypes(__fastcall*)(const GameCore::Game::HeroesManager*, GameCore::ProjectTypes)> f{
            "?GetProjectHeroClass@HeroesManager@Game@GameCore@@QEBA?AW4HeroClassTypes@3@W4ProjectTypes@3@@Z", 0x635530 };
        return f(this, a0);
    }

    // 0x6355a0  GetUnitHeroClassType(enum GameCore::UnitTypes))
    static GameCore::HeroClassTypes GetUnitHeroClassType(GameCore::UnitTypes a0) {
        static Civ6SDK::GameCoreFunction<GameCore::HeroClassTypes(__fastcall*)(GameCore::UnitTypes)> f{
            "?GetUnitHeroClassType@HeroesManager@Game@GameCore@@SA?AW4HeroClassTypes@3@W4UnitTypes@3@@Z", 0x6355a0 };
        return f(a0);
    }

    // 0x635650  InitializeLogging()
    void InitializeLogging() {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Game::HeroesManager*)> f{
            "?InitializeLogging@HeroesManager@Game@GameCore@@AEAAXXZ", 0x635650 };
        f(this);
    }

    // 0x635770  InitializePostLoad()
    void InitializePostLoad() {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Game::HeroesManager*)> f{
            "?InitializePostLoad@HeroesManager@Game@GameCore@@QEAAXXZ", 0x635770 };
        f(this);
    }

    // 0x635790  IsActive()
    static bool IsActive() {
        static Civ6SDK::GameCoreFunction<bool(__fastcall*)(void)> f{
            "?IsActive@HeroesManager@Game@GameCore@@SA_NXZ", 0x635790 };
        return f();
    }

    // 0x6357b0  IsAllowedToUse(enum GameCore::PlayerTypes) const)
    bool IsAllowedToUse(GameCore::PlayerTypes a0) const {
        static Civ6SDK::GameCoreFunction<bool(__fastcall*)(const GameCore::Game::HeroesManager*, GameCore::PlayerTypes)> f{
            "?IsAllowedToUse@HeroesManager@Game@GameCore@@QEBA_NW4PlayerTypes@3@@Z", 0x6357b0 };
        return f(this, a0);
    }

    // 0x635860  IsHeroProject(enum GameCore::ProjectTypes) const —— 迁移曾误名该址为 _Remove_dir_2，已在 IDA 恢复正名并重导出（工具 check OK）。
    bool IsHeroProject(GameCore::ProjectTypes a0) const {
        static Civ6SDK::GameCoreFunction<bool(__fastcall*)(const GameCore::Game::HeroesManager*, GameCore::ProjectTypes)> f{
            "?IsHeroProject@HeroesManager@Game@GameCore@@QEBA_NW4ProjectTypes@3@@Z", 0x635860 };
        return f(this, a0);
    }

    // 0x635B20  OnCheckNewFaithPurchases(enum GameCore::PlayerTypes, class FixedPointT<8>, class FixedPointT<8)
    void OnCheckNewFaithPurchases(GameCore::PlayerTypes a0, Types::FixedPointT<8> a1, Types::FixedPointT<8> a2) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Game::HeroesManager*, GameCore::PlayerTypes, Types::FixedPointT<8>, Types::FixedPointT<8>)> f{
            "?OnCheckNewFaithPurchases@HeroesManager@Game@GameCore@@AEAAXW4PlayerTypes@3@V?$FixedPointT@$07@@1@Z", 0x635b20 };
        f(this, a0, a1, a2);
    }

    // 0x635CB0  OnCityBuildingOverrideAdded(class GameCore::City::Instance &, enum GameCore::BuildingTypes, enum )
    void OnCityBuildingOverrideAdded(GameCore::City::Instance& a0, GameCore::BuildingTypes a1, GameCore::BuildingTypes a2) const {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(const GameCore::Game::HeroesManager*, GameCore::City::Instance&, GameCore::BuildingTypes, GameCore::BuildingTypes)> f{
            "?OnCityBuildingOverrideAdded@HeroesManager@Game@GameCore@@QEBAXAEAVInstance@City@3@W4BuildingTypes@3@1@Z", 0x635cb0 };
        f(this, a0, a1, a2);
    }

    // 0x635E30  OnCityConquered(enum GameCore::PlayerTypes, class GameCore::City::Instance const *))
    void OnCityConquered(GameCore::PlayerTypes a0, GameCore::City::Instance const* a1) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Game::HeroesManager*, GameCore::PlayerTypes, GameCore::City::Instance const*)> f{
            "?OnCityConquered@HeroesManager@Game@GameCore@@AEAAXW4PlayerTypes@3@PEBVInstance@City@3@@Z", 0x635e30 };
        f(this, a0, a1);
    }

    // 0x636130  OnDistrictConstructed(class GameCore::District::Instance *, bool))
    void OnDistrictConstructed(GameCore::District::Instance* a0, bool a1) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Game::HeroesManager*, GameCore::District::Instance*, bool)> f{
            "?OnDistrictConstructed@HeroesManager@Game@GameCore@@AEAAXPEAVInstance@District@3@_N@Z", 0x636130 };
        f(this, a0, a1);
    }

    // 0x636180  OnEncounterUnit(enum GameCore::PlayerTypes, enum GameCore::UnitTypes))
    void OnEncounterUnit(GameCore::PlayerTypes a0, GameCore::UnitTypes a1) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Game::HeroesManager*, GameCore::PlayerTypes, GameCore::UnitTypes)> f{
            "?OnEncounterUnit@HeroesManager@Game@GameCore@@AEAAXW4PlayerTypes@3@W4UnitTypes@3@@Z", 0x636180 };
        f(this, a0, a1);
    }

    // 0x636250  OnFindNewContinent(enum GameCore::PlayerTypes, enum GameCore::ContinentTypes))
    void OnFindNewContinent(GameCore::PlayerTypes a0, GameCore::ContinentTypes a1) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Game::HeroesManager*, GameCore::PlayerTypes, GameCore::ContinentTypes)> f{
            "?OnFindNewContinent@HeroesManager@Game@GameCore@@AEAAXW4PlayerTypes@3@W4ContinentTypes@3@@Z", 0x636250 };
        f(this, a0, a1);
    }

    // 0x636340  OnPlayerChangedEra(enum GameCore::PlayerTypes, enum GameCore::EraTypes, enum GameCore::E)
    void OnPlayerChangedEra(GameCore::PlayerTypes a0, GameCore::EraTypes a1, GameCore::EraTypes a2) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Game::HeroesManager*, GameCore::PlayerTypes, GameCore::EraTypes, GameCore::EraTypes)> f{
            "?OnPlayerChangedEra@HeroesManager@Game@GameCore@@AEAAXW4PlayerTypes@3@W4EraTypes@3@1@Z", 0x636340 };
        f(this, a0, a1, a2);
    }

    // 0x6363b0  OnUnitDestroyed(class GameCore::Unit::Instance *))
    void OnUnitDestroyed(GameCore::Unit::Instance* a0) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Game::HeroesManager*, GameCore::Unit::Instance*)> f{
            "?OnUnitDestroyed@HeroesManager@Game@GameCore@@AEAAXPEAVInstance@Unit@3@@Z", 0x6363b0 };
        f(this, a0);
    }

    // 0x636500  OnUnitFindNewContinent(class GameCore::Unit::Instance const *, enum GameCore::ContinentTypes)
    void OnUnitFindNewContinent(GameCore::Unit::Instance const* a0, GameCore::ContinentTypes a1) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Game::HeroesManager*, GameCore::Unit::Instance const*, GameCore::ContinentTypes)> f{
            "?OnUnitFindNewContinent@HeroesManager@Game@GameCore@@AEAAXPEBVInstance@Unit@3@W4ContinentTypes@3@@Z", 0x636500 };
        f(this, a0, a1);
    }

    // 0x636760  OnUnitInitialized(class GameCore::Unit::Instance *, class GameCore::City::Instance cons)
    void OnUnitInitialized(GameCore::Unit::Instance* a0, GameCore::City::Instance const* a1) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Game::HeroesManager*, GameCore::Unit::Instance*, GameCore::City::Instance const*)> f{
            "?OnUnitInitialized@HeroesManager@Game@GameCore@@AEAAXPEAVInstance@Unit@3@PEBV4City@3@@Z", 0x636760 };
        f(this, a0, a1);
    }

    // 0x636B40  OnUnitPropertyChanged(class GameCore::Unit::Instance *, unsigned int))
    void OnUnitPropertyChanged(GameCore::Unit::Instance* a0, unsigned int a1) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Game::HeroesManager*, GameCore::Unit::Instance*, unsigned int)> f{
            "?OnUnitPropertyChanged@HeroesManager@Game@GameCore@@AEAAXPEAVInstance@Unit@3@I@Z", 0x636b40 };
        f(this, a0, a1);
    }

    // 0x636D30  OnUnitTriggerGoodyHut(class GameCore::Unit::Instance const *, enum GameCore::GoodyHutTypes))
    void OnUnitTriggerGoodyHut(GameCore::Unit::Instance const* a0, GameCore::GoodyHutTypes a1) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Game::HeroesManager*, GameCore::Unit::Instance const*, GameCore::GoodyHutTypes)> f{
            "?OnUnitTriggerGoodyHut@HeroesManager@Game@GameCore@@AEAAXPEBVInstance@Unit@3@W4GoodyHutTypes@3@@Z", 0x636d30 };
        f(this, a0, a1);
    }

    // 0x636DD0  RebuildValidHeroClasses()
    void RebuildValidHeroClasses() {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Game::HeroesManager*)> f{
            "?RebuildValidHeroClasses@HeroesManager@Game@GameCore@@QEAAXXZ", 0x636dd0 };
        f(this);
    }

    // 0x637000  Reset()
    void Reset() {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Game::HeroesManager*)> f{
            "?Reset@HeroesManager@Game@GameCore@@UEAAXXZ", 0x637000 };
        f(this);
    }

    // 0x6378c0  SetHeroClaimPlayer(enum GameCore::HeroClassTypes, enum GameCore::PlayerTypes))
    void SetHeroClaimPlayer(GameCore::HeroClassTypes a0, GameCore::PlayerTypes a1) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Game::HeroesManager*, GameCore::HeroClassTypes, GameCore::PlayerTypes)> f{
            "?SetHeroClaimPlayer@HeroesManager@Game@GameCore@@QEAAXW4HeroClassTypes@3@W4PlayerTypes@3@@Z", 0x6378c0 };
        f(this, a0, a1);
    }

    // 0x637920  SubscribeToSignals()
    void SubscribeToSignals() {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Game::HeroesManager*)> f{
            "?SubscribeToSignals@HeroesManager@Game@GameCore@@AEAAXXZ", 0x637920 };
        f(this);
    }

    // 0x6382E0  TryAddHeroArtifactToBuilding(class GameCore::Unit::Instance *))
    bool TryAddHeroArtifactToBuilding(GameCore::Unit::Instance* a0) {
        static Civ6SDK::GameCoreFunction<bool(__fastcall*)(GameCore::Game::HeroesManager*, GameCore::Unit::Instance*)> f{
            "?TryAddHeroArtifactToBuilding@HeroesManager@Game@GameCore@@QEAA_NPEAVInstance@Unit@3@@Z", 0x6382e0 };
        return f(this, a0);
    }

    // 0x6386a0  Uninitialize()
    void Uninitialize() {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Game::HeroesManager*)> f{
            "?Uninitialize@HeroesManager@Game@GameCore@@UEAAXXZ", 0x6386a0 };
        f(this);
    }

    // 0x6386F0  UnsubscribeFromSignals()
    void UnsubscribeFromSignals() {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Game::HeroesManager*)> f{
            "?UnsubscribeFromSignals@HeroesManager@Game@GameCore@@AEAAXXZ", 0x6386f0 };
        f(this);
    }

    // 0x6387E0  ValidatePlayerHeroDiscoveryOrders(bool))
    void ValidatePlayerHeroDiscoveryOrders(bool a0) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Game::HeroesManager*, bool)> f{
            "?ValidatePlayerHeroDiscoveryOrders@HeroesManager@Game@GameCore@@QEAAX_N@Z", 0x6387e0 };
        f(this, a0);
    }
};

}  // namespace Game
}  // namespace GameCore

