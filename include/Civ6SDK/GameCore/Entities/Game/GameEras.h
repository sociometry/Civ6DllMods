#pragma once
// ============================================================================
// Civ6SDK/GameCore/Entities/Game/GameEras.h
//
// GameCore::Game::Eras —— 时代（远古 / 古典 / 中世纪...）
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
class Eras {
public:
    // 0x1E31C0  ChangeExtraScorePerPrideMoment(enum GameCore::PlayerTypes, int))
    void ChangeExtraScorePerPrideMoment(GameCore::PlayerTypes a0, int a1) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Game::Eras*, GameCore::PlayerTypes, int)> f{
            "?ChangeExtraScorePerPrideMoment@Eras@Game@GameCore@@QEAAXW4PlayerTypes@3@H@Z", 0x1e31c0 };
        f(this, a0, a1);
    }

    // 0x1E2970  ChangePlayerAlwaysAllowedCommemorationQuestCount(enum GameCore::PlayerTypes, int))
    void ChangePlayerAlwaysAllowedCommemorationQuestCount(GameCore::PlayerTypes a0, int a1) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Game::Eras*, GameCore::PlayerTypes, int)> f{
            "?ChangePlayerAlwaysAllowedCommemorationQuestCount@Eras@Game@GameCore@@QEAAXW4PlayerTypes@3@H@Z", 0x1e2970 };
        f(this, a0, a1);
    }

    // 0x1E29C0  ChangePlayerEraScorePerAerodromeBuildingConstructed(enum GameCore::PlayerTypes, int))
    void ChangePlayerEraScorePerAerodromeBuildingConstructed(GameCore::PlayerTypes a0, int a1) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Game::Eras*, GameCore::PlayerTypes, int)> f{
            "?ChangePlayerEraScorePerAerodromeBuildingConstructed@Eras@Game@GameCore@@QEAAXW4PlayerTypes@3@H@Z", 0x1e29c0 };
        f(this, a0, a1);
    }

    // 0x1E2A40  ChangePlayerEraScorePerArmyKilled(enum GameCore::PlayerTypes, int))
    void ChangePlayerEraScorePerArmyKilled(GameCore::PlayerTypes a0, int a1) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Game::Eras*, GameCore::PlayerTypes, int)> f{
            "?ChangePlayerEraScorePerArmyKilled@Eras@Game@GameCore@@QEAAXW4PlayerTypes@3@H@Z", 0x1e2a40 };
        f(this, a0, a1);
    }

    // 0x1E2AC0  ChangePlayerEraScorePerArtifactExtracted(enum GameCore::PlayerTypes, int))
    void ChangePlayerEraScorePerArtifactExtracted(GameCore::PlayerTypes a0, int a1) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Game::Eras*, GameCore::PlayerTypes, int)> f{
            "?ChangePlayerEraScorePerArtifactExtracted@Eras@Game@GameCore@@QEAAXW4PlayerTypes@3@H@Z", 0x1e2ac0 };
        f(this, a0, a1);
    }

    // 0x1E2B40  ChangePlayerEraScorePerCityReligionConversion(enum GameCore::PlayerTypes, int))
    void ChangePlayerEraScorePerCityReligionConversion(GameCore::PlayerTypes a0, int a1) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Game::Eras*, GameCore::PlayerTypes, int)> f{
            "?ChangePlayerEraScorePerCityReligionConversion@Eras@Game@GameCore@@QEAAXW4PlayerTypes@3@H@Z", 0x1e2b40 };
        f(this, a0, a1);
    }

    // 0x1E2C40  ChangePlayerEraScorePerContinentDiscovered(enum GameCore::PlayerTypes, int))
    void ChangePlayerEraScorePerContinentDiscovered(GameCore::PlayerTypes a0, int a1) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Game::Eras*, GameCore::PlayerTypes, int)> f{
            "?ChangePlayerEraScorePerContinentDiscovered@Eras@Game@GameCore@@QEAAXW4PlayerTypes@3@H@Z", 0x1e2c40 };
        f(this, a0, a1);
    }

    // 0x1E2CC0  ChangePlayerEraScorePerCorpsKilled(enum GameCore::PlayerTypes, int))
    void ChangePlayerEraScorePerCorpsKilled(GameCore::PlayerTypes a0, int a1) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Game::Eras*, GameCore::PlayerTypes, int)> f{
            "?ChangePlayerEraScorePerCorpsKilled@Eras@Game@GameCore@@QEAAXW4PlayerTypes@3@H@Z", 0x1e2cc0 };
        f(this, a0, a1);
    }

    // 0x1E2D40  ChangePlayerEraScorePerCultureBuildingConstructed(enum GameCore::PlayerTypes, int))
    void ChangePlayerEraScorePerCultureBuildingConstructed(GameCore::PlayerTypes a0, int a1) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Game::Eras*, GameCore::PlayerTypes, int)> f{
            "?ChangePlayerEraScorePerCultureBuildingConstructed@Eras@Game@GameCore@@QEAAXW4PlayerTypes@3@H@Z", 0x1e2d40 };
        f(this, a0, a1);
    }

    // 0x1E2DC0  ChangePlayerEraScorePerCurrentCivic(enum GameCore::PlayerTypes, int))
    void ChangePlayerEraScorePerCurrentCivic(GameCore::PlayerTypes a0, int a1) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Game::Eras*, GameCore::PlayerTypes, int)> f{
            "?ChangePlayerEraScorePerCurrentCivic@Eras@Game@GameCore@@QEAAXW4PlayerTypes@3@H@Z", 0x1e2dc0 };
        f(this, a0, a1);
    }

    // 0x1E2E40  ChangePlayerEraScorePerCurrentTech(enum GameCore::PlayerTypes, int))
    void ChangePlayerEraScorePerCurrentTech(GameCore::PlayerTypes a0, int a1) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Game::Eras*, GameCore::PlayerTypes, int)> f{
            "?ChangePlayerEraScorePerCurrentTech@Eras@Game@GameCore@@QEAAXW4PlayerTypes@3@H@Z", 0x1e2e40 };
        f(this, a0, a1);
    }

    // 0x1E2EC0  ChangePlayerEraScorePerDistrictConstructed(enum GameCore::PlayerTypes, int))
    void ChangePlayerEraScorePerDistrictConstructed(GameCore::PlayerTypes a0, int a1) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Game::Eras*, GameCore::PlayerTypes, int)> f{
            "?ChangePlayerEraScorePerDistrictConstructed@Eras@Game@GameCore@@QEAAXW4PlayerTypes@3@H@Z", 0x1e2ec0 };
        f(this, a0, a1);
    }

    // 0x1E2F40  ChangePlayerEraScorePerGreatPersonEarned(enum GameCore::PlayerTypes, int))
    void ChangePlayerEraScorePerGreatPersonEarned(GameCore::PlayerTypes a0, int a1) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Game::Eras*, GameCore::PlayerTypes, int)> f{
            "?ChangePlayerEraScorePerGreatPersonEarned@Eras@Game@GameCore@@QEAAXW4PlayerTypes@3@H@Z", 0x1e2f40 };
        f(this, a0, a1);
    }

    // 0x1E2FC0  ChangePlayerEraScorePerIndustrialBuildingConstructed(enum GameCore::PlayerTypes, int))
    void ChangePlayerEraScorePerIndustrialBuildingConstructed(GameCore::PlayerTypes a0, int a1) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Game::Eras*, GameCore::PlayerTypes, int)> f{
            "?ChangePlayerEraScorePerIndustrialBuildingConstructed@Eras@Game@GameCore@@QEAAXW4PlayerTypes@3@H@Z", 0x1e2fc0 };
        f(this, a0, a1);
    }

    // 0x1E3040  ChangePlayerEraScorePerNaturalWonderDiscovered(enum GameCore::PlayerTypes, int))
    void ChangePlayerEraScorePerNaturalWonderDiscovered(GameCore::PlayerTypes a0, int a1) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Game::Eras*, GameCore::PlayerTypes, int)> f{
            "?ChangePlayerEraScorePerNaturalWonderDiscovered@Eras@Game@GameCore@@QEAAXW4PlayerTypes@3@H@Z", 0x1e3040 };
        f(this, a0, a1);
    }

    // 0x1E30C0  ChangePlayerEraScorePerNonBarbarianUnitKilledByGDR(enum GameCore::PlayerTypes, int))
    void ChangePlayerEraScorePerNonBarbarianUnitKilledByGDR(GameCore::PlayerTypes a0, int a1) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Game::Eras*, GameCore::PlayerTypes, int)> f{
            "?ChangePlayerEraScorePerNonBarbarianUnitKilledByGDR@Eras@Game@GameCore@@QEAAXW4PlayerTypes@3@H@Z", 0x1e30c0 };
        f(this, a0, a1);
    }

    // 0x1E3140  ChangePlayerEraScorePerNonBarbarianUnitSeaKilled(enum GameCore::PlayerTypes, int))
    void ChangePlayerEraScorePerNonBarbarianUnitSeaKilled(GameCore::PlayerTypes a0, int a1) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Game::Eras*, GameCore::PlayerTypes, int)> f{
            "?ChangePlayerEraScorePerNonBarbarianUnitSeaKilled@Eras@Game@GameCore@@QEAAXW4PlayerTypes@3@H@Z", 0x1e3140 };
        f(this, a0, a1);
    }

    // 0x1E3240  ChangePlayerEraScorePerSpySuccessfulMission(enum GameCore::PlayerTypes, int))
    void ChangePlayerEraScorePerSpySuccessfulMission(GameCore::PlayerTypes a0, int a1) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Game::Eras*, GameCore::PlayerTypes, int)> f{
            "?ChangePlayerEraScorePerSpySuccessfulMission@Eras@Game@GameCore@@QEAAXW4PlayerTypes@3@H@Z", 0x1e3240 };
        f(this, a0, a1);
    }

    // 0x1E32C0  ChangePlayerEraScorePerTechBoost(enum GameCore::PlayerTypes, int))
    void ChangePlayerEraScorePerTechBoost(GameCore::PlayerTypes a0, int a1) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Game::Eras*, GameCore::PlayerTypes, int)> f{
            "?ChangePlayerEraScorePerTechBoost@Eras@Game@GameCore@@QEAAXW4PlayerTypes@3@H@Z", 0x1e32c0 };
        f(this, a0, a1);
    }

    // 0x1E3340  ChangePlayerEraScorePerTradeRouteCompleted(enum GameCore::PlayerTypes, int))
    void ChangePlayerEraScorePerTradeRouteCompleted(GameCore::PlayerTypes a0, int a1) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Game::Eras*, GameCore::PlayerTypes, int)> f{
            "?ChangePlayerEraScorePerTradeRouteCompleted@Eras@Game@GameCore@@QEAAXW4PlayerTypes@3@H@Z", 0x1e3340 };
        f(this, a0, a1);
    }

    // 0x1E33C0  ChangePlayerEraScorePerUnitPromotionEarned(enum GameCore::PlayerTypes, int))
    void ChangePlayerEraScorePerUnitPromotionEarned(GameCore::PlayerTypes a0, int a1) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Game::Eras*, GameCore::PlayerTypes, int)> f{
            "?ChangePlayerEraScorePerUnitPromotionEarned@Eras@Game@GameCore@@QEAAXW4PlayerTypes@3@H@Z", 0x1e33c0 };
        f(this, a0, a1);
    }

    // 0x1E3440  Commemorate(enum GameCore::PlayerTypes, enum GameCore::CommemorationTypes))
    void Commemorate(GameCore::PlayerTypes a0, GameCore::CommemorationTypes a1) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Game::Eras*, GameCore::PlayerTypes, GameCore::CommemorationTypes)> f{
            "?Commemorate@Eras@Game@GameCore@@QEAAXW4PlayerTypes@3@W4CommemorationTypes@3@@Z", 0x1e3440 };
        f(this, a0, a1);
    }

    // 0x1E3690  ComplimentPrideMoment(enum GameCore::PlayerTypes, int))
    void ComplimentPrideMoment(GameCore::PlayerTypes a0, int a1) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Game::Eras*, GameCore::PlayerTypes, int)> f{
            "?ComplimentPrideMoment@Eras@Game@GameCore@@QEAAXW4PlayerTypes@3@H@Z", 0x1e3690 };
        f(this, a0, a1);
    }

    // 0x1E3B90  DoGoldenAgesAndDarkAges(enum GameCore::EraTypes, enum GameCore::EraTypes))
    void DoGoldenAgesAndDarkAges(GameCore::EraTypes a0, GameCore::EraTypes a1) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Game::Eras*, GameCore::EraTypes, GameCore::EraTypes)> f{
            "?DoGoldenAgesAndDarkAges@Eras@Game@GameCore@@AEAAXW4EraTypes@3@0@Z", 0x1e3b90 };
        f(this, a0, a1);
    }

    // 0x1E5360  DoTurn()
    void DoTurn() {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Game::Eras*)> f{
            "?DoTurn@Eras@Game@GameCore@@UEAAXXZ", 0x1e5360 };
        f(this);
    }

    // 0x1E5B80  GetCurrentEraMaximumEndTurn(void) const)
    int GetCurrentEraMaximumEndTurn() const {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(const GameCore::Game::Eras*)> f{
            "?GetCurrentEraMaximumEndTurn@Eras@Game@GameCore@@QEBAHXZ", 0x1e5b80 };
        return f(this);
    }

    // 0x1E5C30  GetCurrentEraMinimumEndTurn(void) const)
    int GetCurrentEraMinimumEndTurn() const {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(const GameCore::Game::Eras*)> f{
            "?GetCurrentEraMinimumEndTurn@Eras@Game@GameCore@@QEBAHXZ", 0x1e5c30 };
        return f(this);
    }

    // 0x1E5CC0  GetCurrentEraNumPlayersAsOrLessAdvanced(void) const)
    int GetCurrentEraNumPlayersAsOrLessAdvanced() const {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(const GameCore::Game::Eras*)> f{
            "?GetCurrentEraNumPlayersAsOrLessAdvanced@Eras@Game@GameCore@@QEBAHXZ", 0x1e5cc0 };
        return f(this);
    }

    // 0x1E5D00  GetCurrentEraNumPlayersMoreAdvanced(void) const)
    int GetCurrentEraNumPlayersMoreAdvanced() const {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(const GameCore::Game::Eras*)> f{
            "?GetCurrentEraNumPlayersMoreAdvanced@Eras@Game@GameCore@@QEBAHXZ", 0x1e5d00 };
        return f(this);
    }

    // 0x1E67E0  HandleDarkAgeCityLoss(enum GameCore::PlayerTypes))
    void HandleDarkAgeCityLoss(GameCore::PlayerTypes a0) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Game::Eras*, GameCore::PlayerTypes)> f{
            "?HandleDarkAgeCityLoss@Eras@Game@GameCore@@AEAAXW4PlayerTypes@3@@Z", 0x1e67e0 };
        f(this, a0);
    }

    // 0x1E6C00  InitializeLogging()
    void InitializeLogging() {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Game::Eras*)> f{
            "?InitializeLogging@Eras@Game@GameCore@@AEAAXXZ", 0x1e6c00 };
        f(this);
    }

    // 0x1E6CB0  IsReadyForTransition()
    bool IsReadyForTransition() {
        static Civ6SDK::GameCoreFunction<bool(__fastcall*)(GameCore::Game::Eras*)> f{
            "?IsReadyForTransition@Eras@Game@GameCore@@AEAA_NXZ", 0x1e6cb0 };
        return f(this);
    }

    // 0x1E7180  LogPrideMoment(int, enum GameCore::MomentTypes, enum GameCore::PlayerTypes))
    void LogPrideMoment(int a0, GameCore::MomentTypes a1, GameCore::PlayerTypes a2) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Game::Eras*, int, GameCore::MomentTypes, GameCore::PlayerTypes)> f{
            "?LogPrideMoment@Eras@Game@GameCore@@AEAAXHW4MomentTypes@3@W4PlayerTypes@3@@Z", 0x1e7180 };
        f(this, a0, a1, a2);
    }

    // 0x1E74C0  RecalculateThresholdShifts(enum GameCore::PlayerTypes, enum GameCore::EraTypes))
    void RecalculateThresholdShifts(GameCore::PlayerTypes a0, GameCore::EraTypes a1) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Game::Eras*, GameCore::PlayerTypes, GameCore::EraTypes)> f{
            "?RecalculateThresholdShifts@Eras@Game@GameCore@@AEAAXW4PlayerTypes@3@W4EraTypes@3@@Z", 0x1e74c0 };
        f(this, a0, a1);
    }

    // 0x1E7A40  Reset()
    void Reset() {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Game::Eras*)> f{
            "?Reset@Eras@Game@GameCore@@UEAAXXZ", 0x1e7a40 };
        f(this);
    }

    // 0x1E8570  SetCurrentEra(enum GameCore::EraTypes))
    void SetCurrentEra(GameCore::EraTypes a0) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Game::Eras*, GameCore::EraTypes)> f{
            "?SetCurrentEra@Eras@Game@GameCore@@AEAAXW4EraTypes@3@@Z", 0x1e8570 };
        f(this, a0);
    }

    // 0x1E8660  SetDarkAge(enum GameCore::PlayerTypes, bool))
    void SetDarkAge(GameCore::PlayerTypes a0, bool a1) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Game::Eras*, GameCore::PlayerTypes, bool)> f{
            "?SetDarkAge@Eras@Game@GameCore@@AEAAXW4PlayerTypes@3@_N@Z", 0x1e8660 };
        f(this, a0, a1);
    }

    // 0x1E8700  SetGoldenAge(enum GameCore::PlayerTypes, bool))
    void SetGoldenAge(GameCore::PlayerTypes a0, bool a1) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Game::Eras*, GameCore::PlayerTypes, bool)> f{
            "?SetGoldenAge@Eras@Game@GameCore@@AEAAXW4PlayerTypes@3@_N@Z", 0x1e8700 };
        f(this, a0, a1);
    }

    // 0x1E87A0  SetMinScoreForExtraEraScore(enum GameCore::PlayerTypes, int))
    void SetMinScoreForExtraEraScore(GameCore::PlayerTypes a0, int a1) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Game::Eras*, GameCore::PlayerTypes, int)> f{
            "?SetMinScoreForExtraEraScore@Eras@Game@GameCore@@QEAAXW4PlayerTypes@3@H@Z", 0x1e87a0 };
        f(this, a0, a1);
    }

    // 0x1E87F0  SubscribeToSignals()
    void SubscribeToSignals() {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Game::Eras*)> f{
            "?SubscribeToSignals@Eras@Game@GameCore@@AEAAXXZ", 0x1e87f0 };
        f(this);
    }

    // 0x1E92E0  UncommemorateAll(enum GameCore::PlayerTypes))
    void UncommemorateAll(GameCore::PlayerTypes a0) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Game::Eras*, GameCore::PlayerTypes)> f{
            "?UncommemorateAll@Eras@Game@GameCore@@AEAAXW4PlayerTypes@3@@Z", 0x1e92e0 };
        f(this, a0);
    }

    // 0x1E9420  Uninitialize()
    void Uninitialize() {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Game::Eras*)> f{
            "?Uninitialize@Eras@Game@GameCore@@UEAAXXZ", 0x1e9420 };
        f(this);
    }

    // 0x1E9440  UnsubscribeFromSignals()
    void UnsubscribeFromSignals() {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Game::Eras*)> f{
            "?UnsubscribeFromSignals@Eras@Game@GameCore@@AEAAXXZ", 0x1e9440 };
        f(this);
    }
};

}  // namespace Game
}  // namespace GameCore

