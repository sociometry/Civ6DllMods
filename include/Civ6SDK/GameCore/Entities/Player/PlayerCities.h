#pragma once
// ============================================================================
// Civ6SDK/GameCore/Entities/Player/PlayerCities.h
//
// GameCore::Player::Cities —— 玩家的城市集合 —— 36/49 = 73%
//
// 签名来自 GameCore_XP2_FinalRelease.map，用 tools/rva_to_symbol.exe
// 确认在 Loader 符号库中存在。只收两者都有的。
// ============================================================================

#include "Civ6SDK/GameCore/Entities/Common.h"

struct lua_State;

namespace GameCore {
namespace Player {
class Cities {
public:
    // 0x2640f0  AddBuildingReplacementOverride(enum GameCore::BuildingTypes, enum GameCore::BuildingTypes))
    void AddBuildingReplacementOverride(GameCore::BuildingTypes a0, GameCore::BuildingTypes a1) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Player::Cities*, GameCore::BuildingTypes, GameCore::BuildingTypes)> f{
            "?AddBuildingReplacementOverride@Cities@Player@GameCore@@QEAAXW4BuildingTypes@3@0@Z", 0x2640f0 };
        f(this, a0, a1);
    }

    // 0x264410  AddPalace(class GameCore::City::Instance *))
    void AddPalace(GameCore::City::Instance* a0) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Player::Cities*, GameCore::City::Instance*)> f{
            "?AddPalace@Cities@Player@GameCore@@QEAAXPEAVInstance@City@3@@Z", 0x264410 };
        f(this, a0);
    }

    // 0x2644B0  ChangeExtraStartingPopulationOffHomeContinent(int))
    void ChangeExtraStartingPopulationOffHomeContinent(int a0) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Player::Cities*, int)> f{
            "?ChangeExtraStartingPopulationOffHomeContinent@Cities@Player@GameCore@@QEAAXH@Z", 0x2644b0 };
        f(this, a0);
    }

    // 0x2644e0  CheckUnhandledCityDecisions()
    void CheckUnhandledCityDecisions() {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Player::Cities*)> f{
            "?CheckUnhandledCityDecisions@Cities@Player@GameCore@@IEAAXXZ", 0x2644e0 };
        f(this);
    }

    // 0x264C60  Destroy(class GameCore::City::Instance *, bool))
    void Destroy(GameCore::City::Instance* a0, bool a1) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Player::Cities*, GameCore::City::Instance*, bool)> f{
            "?Destroy@Cities@Player@GameCore@@QEAAXPEAVInstance@City@3@_N@Z", 0x264c60 };
        f(this, a0, a1);
    }

    // 0x265310  DoEndTurn()
    void DoEndTurn() {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Player::Cities*)> f{
            "?DoEndTurn@Cities@Player@GameCore@@QEAAXXZ", 0x265310 };
        f(this);
    }

    // 0x2653f0  DoTurnActivate()
    void DoTurnActivate() {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Player::Cities*)> f{
            "?DoTurnActivate@Cities@Player@GameCore@@QEAAXXZ", 0x2653f0 };
        f(this);
    }

    // 0x265460  EditOriginalCapitalCity()
    GameCore::City::Instance* EditOriginalCapitalCity() {
        static Civ6SDK::GameCoreFunction<GameCore::City::Instance*(__fastcall*)(GameCore::Player::Cities*)> f{
            "?EditOriginalCapitalCity@Cities@Player@GameCore@@QEAAPEAVInstance@City@3@XZ", 0x265460 };
        return f(this);
    }

    // 0x2655e0  GetAICitiesCaptured(bool) const)
    unsigned int GetAICitiesCaptured(bool a0) const {
        static Civ6SDK::GameCoreFunction<unsigned int(__fastcall*)(const GameCore::Player::Cities*, bool)> f{
            "?GetAICitiesCaptured@Cities@Player@GameCore@@QEBAI_N@Z", 0x2655e0 };
        return f(this, a0);
    }

    // 0x2656C0  GetFirstRangedAttackCityID(void) const)
    unsigned int GetFirstRangedAttackCityID() const {
        static Civ6SDK::GameCoreFunction<unsigned int(__fastcall*)(const GameCore::Player::Cities*)> f{
            "?GetFirstRangedAttackCityID@Cities@Player@GameCore@@QEBAIXZ", 0x2656c0 };
        return f(this);
    }

    // 0x2658A0  GetNumBuildings(enum GameCore::BuildingTypes) const)
    int GetNumBuildings(GameCore::BuildingTypes a0) const {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(const GameCore::Player::Cities*, GameCore::BuildingTypes)> f{
            "?GetNumBuildings@Cities@Player@GameCore@@QEBAHW4BuildingTypes@3@@Z", 0x2658a0 };
        return f(this, a0);
    }

    // 0x265900  GetNumCapturedCityStates(void) const)
    int GetNumCapturedCityStates() const {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(const GameCore::Player::Cities*)> f{
            "?GetNumCapturedCityStates@Cities@Player@GameCore@@QEBAHXZ", 0x265900 };
        return f(this);
    }

    // 0x265980  GetNumOriginalCapitalsCaptured(void) const)
    int GetNumOriginalCapitalsCaptured() const {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(const GameCore::Player::Cities*)> f{
            "?GetNumOriginalCapitalsCaptured@Cities@Player@GameCore@@QEBAHXZ", 0x265980 };
        return f(this);
    }

    // 0x2659F0  GetOriginalCapitalCity(void) const)
    GameCore::City::Instance const* GetOriginalCapitalCity() const {
        static Civ6SDK::GameCoreFunction<GameCore::City::Instance const*(__fastcall*)(const GameCore::Player::Cities*)> f{
            "?GetOriginalCapitalCity@Cities@Player@GameCore@@QEBAPEBVInstance@City@3@XZ", 0x2659f0 };
        return f(this);
    }

    // 0x265B20  Initialize(class GameCore::Player::Instance *))
    void Initialize(GameCore::Player::Instance* a0) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Player::Cities*, GameCore::Player::Instance*)> f{
            "?Initialize@Cities@Player@GameCore@@QEAAXPEAVInstance@23@@Z", 0x265b20 };
        f(this, a0);
    }

    // 0x265D20  OnGameStateLocked(bool))
    void OnGameStateLocked(bool a0) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Player::Cities*, bool)> f{
            "?OnGameStateLocked@Cities@Player@GameCore@@IEAAX_N@Z", 0x265d20 };
        f(this, a0);
    }

    // 0x265E60  RemoveBuildingReplacementOverride(enum GameCore::BuildingTypes, enum GameCore::BuildingTypes))
    void RemoveBuildingReplacementOverride(GameCore::BuildingTypes a0, GameCore::BuildingTypes a1) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Player::Cities*, GameCore::BuildingTypes, GameCore::BuildingTypes)> f{
            "?RemoveBuildingReplacementOverride@Cities@Player@GameCore@@QEAAXW4BuildingTypes@3@0@Z", 0x265e60 };
        f(this, a0, a1);
    }

    // 0x266100  RemoveUnassignedProductionOverflow()
    void RemoveUnassignedProductionOverflow() {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Player::Cities*)> f{
            "?RemoveUnassignedProductionOverflow@Cities@Player@GameCore@@IEAAXXZ", 0x266100 };
        f(this);
    }

    // 0x266450  Reset()
    void Reset() {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Player::Cities*)> f{
            "?Reset@Cities@Player@GameCore@@QEAAXXZ", 0x266450 };
        f(this);
    }

    // 0x266550  SetCanEverConstruct()
    void SetCanEverConstruct() {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Player::Cities*)> f{
            "?SetCanEverConstruct@Cities@Player@GameCore@@IEAAXXZ", 0x266550 };
        f(this);
    }

    // 0x266AD0  SetCityProductionBanned(enum GameCore::BuildingTypes, bool))
    void SetCityProductionBanned(GameCore::BuildingTypes a0, bool a1) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Player::Cities*, GameCore::BuildingTypes, bool)> f{
            "?SetCityProductionBanned@Cities@Player@GameCore@@QEAAXW4BuildingTypes@3@_N@Z", 0x266ad0 };
        f(this, a0, a1);
    }

    // 0x266C50  SetCityProductionBanned(enum GameCore::DistrictTypes, bool))
    void SetCityProductionBanned(GameCore::DistrictTypes a0, bool a1) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Player::Cities*, GameCore::DistrictTypes, bool)> f{
            "?SetCityProductionBanned@Cities@Player@GameCore@@QEAAXW4DistrictTypes@3@_N@Z", 0x266c50 };
        f(this, a0, a1);
    }

    // 0x266DC0  SetCityProductionBanned(enum GameCore::ProjectTypes, bool))
    void SetCityProductionBanned(GameCore::ProjectTypes a0, bool a1) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Player::Cities*, GameCore::ProjectTypes, bool)> f{
            "?SetCityProductionBanned@Cities@Player@GameCore@@QEAAXW4ProjectTypes@3@_N@Z", 0x266dc0 };
        f(this, a0, a1);
    }

    // 0x266F30  SetCityUrbanDefenses(int))
    void SetCityUrbanDefenses(int a0) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Player::Cities*, int)> f{
            "?SetCityUrbanDefenses@Cities@Player@GameCore@@QEAAXH@Z", 0x266f30 };
        f(this, a0);
    }

    // 0x266F70  SetDistrictBuildingBanned(enum GameCore::DistrictTypes, bool))
    void SetDistrictBuildingBanned(GameCore::DistrictTypes a0, bool a1) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Player::Cities*, GameCore::DistrictTypes, bool)> f{
            "?SetDistrictBuildingBanned@Cities@Player@GameCore@@QEAAXW4DistrictTypes@3@_N@Z", 0x266f70 };
        f(this, a0, a1);
    }

    // 0x267090  SetPopulationAfterConquest(int))
    void SetPopulationAfterConquest(int a0) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Player::Cities*, int)> f{
            "?SetPopulationAfterConquest@Cities@Player@GameCore@@QEAAXH@Z", 0x267090 };
        f(this, a0);
    }

    // 0x2670C0  Uninitialize()
    void Uninitialize() {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Player::Cities*)> f{
            "?Uninitialize@Cities@Player@GameCore@@QEAAXXZ", 0x2670c0 };
        f(this);
    }
};

}  // namespace Player
}  // namespace GameCore

