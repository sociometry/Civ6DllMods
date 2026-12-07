#pragma once
// ============================================================================
// Civ6SDK/GameCore/Entities/Player/PlayerDiplomacy.h
//
// GameCore::Player::Diplomacy —— 单个玩家的外交状态（关系 / 态度 / 条约 / 谴责）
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
namespace Player {
class Diplomacy {
public:
    // 0x29D980  AddDiplomaticCombatModifier(enum GameCore::DiplomaticYieldSources, int, int, bool))
    void AddDiplomaticCombatModifier(GameCore::DiplomaticYieldSources a0, int a1, int a2, bool a3) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Player::Diplomacy*, GameCore::DiplomaticYieldSources, int, int, bool)> f{
            "?AddDiplomaticCombatModifier@Diplomacy@Player@GameCore@@QEAAXW4DiplomaticYieldSources@3@HH_N@Z", 0x29d980 };
        f(this, a0, a1, a2, a3);
    }

    // 0x29D9E0  AddDiplomaticMovementModifier(enum GameCore::DiplomaticYieldSources, int, int))
    void AddDiplomaticMovementModifier(GameCore::DiplomaticYieldSources a0, int a1, int a2) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Player::Diplomacy*, GameCore::DiplomaticYieldSources, int, int)> f{
            "?AddDiplomaticMovementModifier@Diplomacy@Player@GameCore@@QEAAXW4DiplomaticYieldSources@3@HH@Z", 0x29d9e0 };
        f(this, a0, a1, a2);
    }

    // 0x29DA40  AddDiplomaticYieldModifier(enum GameCore::DiplomaticYieldSources, int, enum GameCore::YieldTypes)
    void AddDiplomaticYieldModifier(GameCore::DiplomaticYieldSources a0, int a1, GameCore::YieldTypes a2, int a3, bool a4) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Player::Diplomacy*, GameCore::DiplomaticYieldSources, int, GameCore::YieldTypes, int, bool)> f{
            "?AddDiplomaticYieldModifier@Diplomacy@Player@GameCore@@QEAAXW4DiplomaticYieldSources@3@HW4YieldTypes@3@H_N@Z", 0x29da40 };
        f(this, a0, a1, a2, a3, a4);
    }

    // 0x29DAB0  AddDynamicVisibility(int, enum GameCore::DiplomaticVisibilitySources, enum GameCore::Diplo)
    void AddDynamicVisibility(int a0, GameCore::DiplomaticVisibilitySources a1, GameCore::DiplomaticSourceTypes a2) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Player::Diplomacy*, int, GameCore::DiplomaticVisibilitySources, GameCore::DiplomaticSourceTypes)> f{
            "?AddDynamicVisibility@Diplomacy@Player@GameCore@@QEAAXHW4DiplomaticVisibilitySources@3@W4DiplomaticSourceTypes@3@@Z", 0x29dab0 };
        f(this, a0, a1, a2);
    }

    // 0x29DB10  AddEspionageIncursion(enum GameCore::PlayerTypes))
    void AddEspionageIncursion(GameCore::PlayerTypes a0) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Player::Diplomacy*, GameCore::PlayerTypes)> f{
            "?AddEspionageIncursion@Diplomacy@Player@GameCore@@QEAAXW4PlayerTypes@3@@Z", 0x29db10 };
        f(this, a0);
    }

    // 0x29DB90  AddIncursionData(enum GameCore::PlayerTypes, enum GameCore::PromiseTypes, int))
    void AddIncursionData(GameCore::PlayerTypes a0, GameCore::PromiseTypes a1, int a2) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Player::Diplomacy*, GameCore::PlayerTypes, GameCore::PromiseTypes, int)> f{
            "?AddIncursionData@Diplomacy@Player@GameCore@@QEAAXW4PlayerTypes@3@W4PromiseTypes@3@H@Z", 0x29db90 };
        f(this, a0, a1, a2);
    }

    // 0x29DED0  AddPromiseData(enum GameCore::PlayerTypes, enum GameCore::PromiseTypes, int, bool))
    void AddPromiseData(GameCore::PlayerTypes a0, GameCore::PromiseTypes a1, int a2, bool a3) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Player::Diplomacy*, GameCore::PlayerTypes, GameCore::PromiseTypes, int, bool)> f{
            "?AddPromiseData@Diplomacy@Player@GameCore@@QEAAXW4PlayerTypes@3@W4PromiseTypes@3@H_N@Z", 0x29ded0 };
        f(this, a0, a1, a2, a3);
    }

    // 0x29E1F0  AdjustAnyWarmongerByFriendship(int, enum GameCore::PlayerTypes) const)
    int AdjustAnyWarmongerByFriendship(int a0, GameCore::PlayerTypes a1) const {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(const GameCore::Player::Diplomacy*, int, GameCore::PlayerTypes)> f{
            "?AdjustAnyWarmongerByFriendship@Diplomacy@Player@GameCore@@AEBAHHW4PlayerTypes@3@@Z", 0x29e1f0 };
        return f(this, a0, a1);
    }

    // 0x29E2C0  ApplyGrievancesFromPlayer(enum GameCore::PlayerTypes, int, char const *, char const *, bool))
    void ApplyGrievancesFromPlayer(GameCore::PlayerTypes a0, int a1, char const* a2, char const* a3, bool a4) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Player::Diplomacy*, GameCore::PlayerTypes, int, char const*, char const*, bool)> f{
            "?ApplyGrievancesFromPlayer@Diplomacy@Player@GameCore@@QEAAXW4PlayerTypes@3@HPEBD1_N@Z", 0x29e2c0 };
        f(this, a0, a1, a2, a3, a4);
    }

    // 0x29E430  ApplyWarWeariness()
    void ApplyWarWeariness() {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Player::Diplomacy*)> f{
            "?ApplyWarWeariness@Diplomacy@Player@GameCore@@QEAAXXZ", 0x29e430 };
        f(this);
    }

    // 0x29F0F0  AreAdjacentEmpires(enum GameCore::PlayerTypes) const)
    bool AreAdjacentEmpires(GameCore::PlayerTypes a0) const {
        static Civ6SDK::GameCoreFunction<bool(__fastcall*)(const GameCore::Player::Diplomacy*, GameCore::PlayerTypes)> f{
            "?AreAdjacentEmpires@Diplomacy@Player@GameCore@@QEBA_NW4PlayerTypes@3@@Z", 0x29f0f0 };
        return f(this, a0);
    }

    // 0x29F1F0  AreTeamsFriendly(enum GameCore::PlayerTypes) const)
    bool AreTeamsFriendly(GameCore::PlayerTypes a0) const {
        static Civ6SDK::GameCoreFunction<bool(__fastcall*)(const GameCore::Player::Diplomacy*, GameCore::PlayerTypes)> f{
            "?AreTeamsFriendly@Diplomacy@Player@GameCore@@QEBA_NW4PlayerTypes@3@@Z", 0x29f1f0 };
        return f(this, a0);
    }

    // 0x29F470  BreakPromise(enum GameCore::PlayerTypes, enum GameCore::PromiseTypes))
    void BreakPromise(GameCore::PlayerTypes a0, GameCore::PromiseTypes a1) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Player::Diplomacy*, GameCore::PlayerTypes, GameCore::PromiseTypes)> f{
            "?BreakPromise@Diplomacy@Player@GameCore@@AEAAXW4PlayerTypes@3@W4PromiseTypes@3@@Z", 0x29f470 };
        f(this, a0, a1);
    }

    // 0x29F670  CalcFavorPerTurnFromAlliances(void) const)
    int CalcFavorPerTurnFromAlliances() const {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(const GameCore::Player::Diplomacy*)> f{
            "?CalcFavorPerTurnFromAlliances@Diplomacy@Player@GameCore@@QEBAHXZ", 0x29f670 };
        return f(this);
    }

    // 0x29F770  CalculateFavorPerDelegation(void) const)
    int CalculateFavorPerDelegation() const {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(const GameCore::Player::Diplomacy*)> f{
            "?CalculateFavorPerDelegation@Diplomacy@Player@GameCore@@QEBAHXZ", 0x29f770 };
        return f(this);
    }

    // 0x29F800  CalculateFavorPerEmbassy(void) const)
    int CalculateFavorPerEmbassy() const {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(const GameCore::Player::Diplomacy*)> f{
            "?CalculateFavorPerEmbassy@Diplomacy@Player@GameCore@@QEBAHXZ", 0x29f800 };
        return f(this);
    }

    // 0x29F890  CalculateYieldPerDelegation(enum GameCore::YieldTypes) const)
    int CalculateYieldPerDelegation(GameCore::YieldTypes a0) const {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(const GameCore::Player::Diplomacy*, GameCore::YieldTypes)> f{
            "?CalculateYieldPerDelegation@Diplomacy@Player@GameCore@@QEBAHW4YieldTypes@3@@Z", 0x29f890 };
        return f(this, a0);
    }

    // 0x29F980  CalculateYieldPerEmbassy(enum GameCore::YieldTypes) const)
    int CalculateYieldPerEmbassy(GameCore::YieldTypes a0) const {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(const GameCore::Player::Diplomacy*, GameCore::YieldTypes)> f{
            "?CalculateYieldPerEmbassy@Diplomacy@Player@GameCore@@QEBAHW4YieldTypes@3@@Z", 0x29f980 };
        return f(this, a0);
    }

    // 0x2A04E0  CanLiberateCityTo(enum GameCore::PlayerTypes) const)
    bool CanLiberateCityTo(GameCore::PlayerTypes a0) const {
        static Civ6SDK::GameCoreFunction<bool(__fastcall*)(const GameCore::Player::Diplomacy*, GameCore::PlayerTypes)> f{
            "?CanLiberateCityTo@Diplomacy@Player@GameCore@@QEBA_NW4PlayerTypes@3@@Z", 0x2a04e0 };
        return f(this, a0);
    }

    // 0x2A0820  ChangeAlliancePointsWithPlayer(enum GameCore::PlayerTypes, int))
    void ChangeAlliancePointsWithPlayer(GameCore::PlayerTypes a0, int a1) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Player::Diplomacy*, GameCore::PlayerTypes, int)> f{
            "?ChangeAlliancePointsWithPlayer@Diplomacy@Player@GameCore@@QEAAXW4PlayerTypes@3@H@Z", 0x2a0820 };
        f(this, a0, a1);
    }

    // 0x2A0870  ChangeWarWearinessFrom(enum GameCore::PlayerTypes, int, char const *))
    void ChangeWarWearinessFrom(GameCore::PlayerTypes a0, int a1, char const* a2) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Player::Diplomacy*, GameCore::PlayerTypes, int, char const*)> f{
            "?ChangeWarWearinessFrom@Diplomacy@Player@GameCore@@QEAAXW4PlayerTypes@3@HPEBD@Z", 0x2a0870 };
        f(this, a0, a1, a2);
    }

    // 0x2A0950  ChangeYieldPerDelegation(int, enum GameCore::YieldTypes))
    void ChangeYieldPerDelegation(int a0, GameCore::YieldTypes a1) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Player::Diplomacy*, int, GameCore::YieldTypes)> f{
            "?ChangeYieldPerDelegation@Diplomacy@Player@GameCore@@QEAAXHW4YieldTypes@3@@Z", 0x2a0950 };
        f(this, a0, a1);
    }

    // 0x2A09D0  ChangeYieldPerEmbassy(int, enum GameCore::YieldTypes))
    void ChangeYieldPerEmbassy(int a0, GameCore::YieldTypes a1) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Player::Diplomacy*, int, GameCore::YieldTypes)> f{
            "?ChangeYieldPerEmbassy@Diplomacy@Player@GameCore@@QEAAXHW4YieldTypes@3@@Z", 0x2a09d0 };
        f(this, a0, a1);
    }

    // 0x2A0A50  CheckForEarlyResearchAgreementTrigger(enum GameCore::TechTypes))
    void CheckForEarlyResearchAgreementTrigger(GameCore::TechTypes a0) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Player::Diplomacy*, GameCore::TechTypes)> f{
            "?CheckForEarlyResearchAgreementTrigger@Diplomacy@Player@GameCore@@QEAAXW4TechTypes@3@@Z", 0x2a0a50 };
        f(this, a0);
    }

    // 0x2A0B30  CheckIfOccupyingCities(enum GameCore::PlayerTypes))
    void CheckIfOccupyingCities(GameCore::PlayerTypes a0) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Player::Diplomacy*, GameCore::PlayerTypes)> f{
            "?CheckIfOccupyingCities@Diplomacy@Player@GameCore@@QEAAXW4PlayerTypes@3@@Z", 0x2a0b30 };
        f(this, a0);
    }

    // 0x2A0BE0  CivicCulturevated(class GameCore::Player::Instance const *, enum GameCore::CivicTypes))
    void CivicCulturevated(GameCore::Player::Instance const* a0, GameCore::CivicTypes a1) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Player::Diplomacy*, GameCore::Player::Instance const*, GameCore::CivicTypes)> f{
            "?CivicCulturevated@Diplomacy@Player@GameCore@@AEAAXPEBVInstance@23@W4CivicTypes@3@@Z", 0x2a0be0 };
        f(this, a0, a1);
    }

    // 0x2A0DD0  ClearIncursionData(enum GameCore::PlayerTypes))
    void ClearIncursionData(GameCore::PlayerTypes a0) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Player::Diplomacy*, GameCore::PlayerTypes)> f{
            "?ClearIncursionData@Diplomacy@Player@GameCore@@QEAAXW4PlayerTypes@3@@Z", 0x2a0dd0 };
        f(this, a0);
    }

    // 0x2A0E50  ClearIncursionData(enum GameCore::PlayerTypes, enum GameCore::PromiseTypes))
    void ClearIncursionData(GameCore::PlayerTypes a0, GameCore::PromiseTypes a1) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Player::Diplomacy*, GameCore::PlayerTypes, GameCore::PromiseTypes)> f{
            "?ClearIncursionData@Diplomacy@Player@GameCore@@QEAAXW4PlayerTypes@3@W4PromiseTypes@3@@Z", 0x2a0e50 };
        f(this, a0, a1);
    }

    // 0x2A0F50  ClearLastPromiseData(enum GameCore::PlayerTypes))
    void ClearLastPromiseData(GameCore::PlayerTypes a0) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Player::Diplomacy*, GameCore::PlayerTypes)> f{
            "?ClearLastPromiseData@Diplomacy@Player@GameCore@@AEAAXW4PlayerTypes@3@@Z", 0x2a0f50 };
        f(this, a0);
    }

    // 0x2A0FD0  ClearPromiseData(enum GameCore::PlayerTypes))
    void ClearPromiseData(GameCore::PlayerTypes a0) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Player::Diplomacy*, GameCore::PlayerTypes)> f{
            "?ClearPromiseData@Diplomacy@Player@GameCore@@AEAAXW4PlayerTypes@3@@Z", 0x2a0fd0 };
        f(this, a0);
    }

    // 0x2A1050  ClearPromiseData(enum GameCore::PlayerTypes, enum GameCore::PromiseTypes))
    void ClearPromiseData(GameCore::PlayerTypes a0, GameCore::PromiseTypes a1) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Player::Diplomacy*, GameCore::PlayerTypes, GameCore::PromiseTypes)> f{
            "?ClearPromiseData@Diplomacy@Player@GameCore@@AEAAXW4PlayerTypes@3@W4PromiseTypes@3@@Z", 0x2a1050 };
        f(this, a0, a1);
    }

    // 0x2A1150  ComputeCityWarmongerPoints(class GameCore::City::Instance const *, enum GameCore::PlayerTypes, e)
    int ComputeCityWarmongerPoints(GameCore::City::Instance const* a0, GameCore::PlayerTypes a1, GameCore::WarTypes a2, bool a3) const {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(const GameCore::Player::Diplomacy*, GameCore::City::Instance const*, GameCore::PlayerTypes, GameCore::WarTypes, bool)> f{
            "?ComputeCityWarmongerPoints@Diplomacy@Player@GameCore@@QEBAHPEBVInstance@City@3@W4PlayerTypes@3@W4WarTypes@3@_N@Z", 0x2a1150 };
        return f(this, a0, a1, a2, a3);
    }

    // 0x2A14C0  ComputeDOWWarmongerPoints(enum GameCore::PlayerTypes, enum GameCore::WarTypes) const)
    int ComputeDOWWarmongerPoints(GameCore::PlayerTypes a0, GameCore::WarTypes a1) const {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(const GameCore::Player::Diplomacy*, GameCore::PlayerTypes, GameCore::WarTypes)> f{
            "?ComputeDOWWarmongerPoints@Diplomacy@Player@GameCore@@QEBAHW4PlayerTypes@3@W4WarTypes@3@@Z", 0x2a14c0 };
        return f(this, a0, a1);
    }

    // 0x2A1610  ComputeResearchAgreementTurns(enum GameCore::PlayerTypes, enum GameCore::TechTypes) const)
    int ComputeResearchAgreementTurns(GameCore::PlayerTypes a0, GameCore::TechTypes a1) const {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(const GameCore::Player::Diplomacy*, GameCore::PlayerTypes, GameCore::TechTypes)> f{
            "?ComputeResearchAgreementTurns@Diplomacy@Player@GameCore@@QEBAHW4PlayerTypes@3@W4TechTypes@3@@Z", 0x2a1610 };
        return f(this, a0, a1);
    }

    // 0x2A1880  DeclareWarOn(enum GameCore::PlayerTypes, enum GameCore::WarTypes, bool, bool, bool)
    void DeclareWarOn(GameCore::PlayerTypes a0, GameCore::WarTypes a1, bool a2, bool a3, bool a4) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Player::Diplomacy*, GameCore::PlayerTypes, GameCore::WarTypes, bool, bool, bool)> f{
            "?DeclareWarOn@Diplomacy@Player@GameCore@@QEAAXW4PlayerTypes@3@W4WarTypes@3@_N22@Z", 0x2a1880 };
        f(this, a0, a1, a2, a3, a4);
    }

    // 0x2A3D30  DoTurn()
    void DoTurn() {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Player::Diplomacy*)> f{
            "?DoTurn@Diplomacy@Player@GameCore@@QEAAXXZ", 0x2a3d30 };
        f(this);
    }

    // 0x2A3F60  DoWarWearinessDecay()
    void DoWarWearinessDecay() {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Player::Diplomacy*)> f{
            "?DoWarWearinessDecay@Diplomacy@Player@GameCore@@AEAAXXZ", 0x2a3f60 };
        f(this);
    }

    // 0x2A4630  ForgiveGrievancesFromPlayer(enum GameCore::PlayerTypes, int, char const *, char const *, bool))
    void ForgiveGrievancesFromPlayer(GameCore::PlayerTypes a0, int a1, char const* a2, char const* a3, bool a4) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Player::Diplomacy*, GameCore::PlayerTypes, int, char const*, char const*, bool)> f{
            "?ForgiveGrievancesFromPlayer@Diplomacy@Player@GameCore@@QEAAXW4PlayerTypes@3@HPEBD1_N@Z", 0x2a4630 };
        f(this, a0, a1, a2, a3, a4);
    }

    // 0x2A47A0  GetAllianceLevelWithPlayer(enum GameCore::PlayerTypes) const)
    int GetAllianceLevelWithPlayer(GameCore::PlayerTypes a0) const {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(const GameCore::Player::Diplomacy*, GameCore::PlayerTypes)> f{
            "?GetAllianceLevelWithPlayer@Diplomacy@Player@GameCore@@QEBAHW4PlayerTypes@3@@Z", 0x2a47a0 };
        return f(this, a0);
    }

    // 0x2A4880  GetAllianceTurnsUntilEnd(enum GameCore::PlayerTypes) const)
    int GetAllianceTurnsUntilEnd(GameCore::PlayerTypes a0) const {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(const GameCore::Player::Diplomacy*, GameCore::PlayerTypes)> f{
            "?GetAllianceTurnsUntilEnd@Diplomacy@Player@GameCore@@QEBAHW4PlayerTypes@3@@Z", 0x2a4880 };
        return f(this, a0);
    }

    // 0x2A4900  GetAllianceType(enum GameCore::PlayerTypes) const)
    GameCore::AllianceTypes GetAllianceType(GameCore::PlayerTypes a0) const {
        static Civ6SDK::GameCoreFunction<GameCore::AllianceTypes(__fastcall*)(const GameCore::Player::Diplomacy*, GameCore::PlayerTypes)> f{
            "?GetAllianceType@Diplomacy@Player@GameCore@@QEBA?AW4AllianceTypes@3@W4PlayerTypes@3@@Z", 0x2a4900 };
        return f(this, a0);
    }

    // 0x2A4940  GetAtWarChangeTurn(enum GameCore::PlayerTypes) const)
    int GetAtWarChangeTurn(GameCore::PlayerTypes a0) const {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(const GameCore::Player::Diplomacy*, GameCore::PlayerTypes)> f{
            "?GetAtWarChangeTurn@Diplomacy@Player@GameCore@@QEBAHW4PlayerTypes@3@@Z", 0x2a4940 };
        return f(this, a0);
    }

    // 0x2A4AC0  GetCultureFromAlliances(void) const)
    Types::FixedPointT<8> GetCultureFromAlliances() const {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(const GameCore::Player::Diplomacy*, Types::FixedPointT<8>*)> f{
            "?GetCultureFromAlliances@Diplomacy@Player@GameCore@@QEBA?AV?$FixedPointT@$07@@XZ", 0x2a4ac0 };
        Types::FixedPointT<8> out{};
        f(this, &out);
        return out;
    }

    // 0x2A4BC0  GetCurrentDiplomaticCombatModifier(bool) const)
    int GetCurrentDiplomaticCombatModifier(bool a0) const {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(const GameCore::Player::Diplomacy*, bool)> f{
            "?GetCurrentDiplomaticCombatModifier@Diplomacy@Player@GameCore@@QEBAH_N@Z", 0x2a4bc0 };
        return f(this, a0);
    }

    // 0x2A4D10  GetCurrentDiplomaticMovementModifier(void) const)
    int GetCurrentDiplomaticMovementModifier() const {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(const GameCore::Player::Diplomacy*)> f{
            "?GetCurrentDiplomaticMovementModifier@Diplomacy@Player@GameCore@@QEBAHXZ", 0x2a4d10 };
        return f(this);
    }

    // 0x2A4E40  GetCurrentDiplomaticYieldModifier(enum GameCore::YieldTypes) const)
    int GetCurrentDiplomaticYieldModifier(GameCore::YieldTypes a0) const {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(const GameCore::Player::Diplomacy*, GameCore::YieldTypes)> f{
            "?GetCurrentDiplomaticYieldModifier@Diplomacy@Player@GameCore@@QEBAHW4YieldTypes@3@@Z", 0x2a4e40 };
        return f(this, a0);
    }

    // 0x2A4F60  GetDeclaredFriendshipTurn(enum GameCore::PlayerTypes) const)
    int GetDeclaredFriendshipTurn(GameCore::PlayerTypes a0) const {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(const GameCore::Player::Diplomacy*, GameCore::PlayerTypes)> f{
            "?GetDeclaredFriendshipTurn@Diplomacy@Player@GameCore@@QEBAHW4PlayerTypes@3@@Z", 0x2a4f60 };
        return f(this, a0);
    }

    // 0x2A5050  GetEnvoyPointsBonusFromAlliances(void) const)
    Types::FixedPointT<8> GetEnvoyPointsBonusFromAlliances() const {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(const GameCore::Player::Diplomacy*, Types::FixedPointT<8>*)> f{
            "?GetEnvoyPointsBonusFromAlliances@Diplomacy@Player@GameCore@@QEBA?AV?$FixedPointT@$07@@XZ", 0x2a5050 };
        Types::FixedPointT<8> out{};
        f(this, &out);
        return out;
    }

    // 0x2A50D0  GetEraLeadOver(enum GameCore::PlayerTypes) const)
    int GetEraLeadOver(GameCore::PlayerTypes a0) const {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(const GameCore::Player::Diplomacy*, GameCore::PlayerTypes)> f{
            "?GetEraLeadOver@Diplomacy@Player@GameCore@@QEBAHW4PlayerTypes@3@@Z", 0x2a50d0 };
        return f(this, a0);
    }

    // 0x2A5170  GetFaithBonusFromAlliances(void) const)
    Types::FixedPointT<8> GetFaithBonusFromAlliances() const {
        static Civ6SDK::GameCoreFunction<Types::FixedPointT<8>(__fastcall*)(const GameCore::Player::Diplomacy*)> f{
            "?GetFaithBonusFromAlliances@Diplomacy@Player@GameCore@@QEBA?AV?$FixedPointT@$07@@XZ", 0x2a5170 };
        return f(this);
    }

    // 0x2A5240  GetGrievancesFromPlayer(enum GameCore::PlayerTypes) const)
    int GetGrievancesFromPlayer(GameCore::PlayerTypes a0) const {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(const GameCore::Player::Diplomacy*, GameCore::PlayerTypes)> f{
            "?GetGrievancesFromPlayer@Diplomacy@Player@GameCore@@QEBAHW4PlayerTypes@3@@Z", 0x2a5240 };
        return f(this, a0);
    }

    // 0x2A5790  GetLastPromiseMade(enum GameCore::PlayerTypes, enum GameCore::PromiseTypes, int *, bool )
    bool GetLastPromiseMade(GameCore::PlayerTypes a0, GameCore::PromiseTypes a1, int* a2, bool* a3) const {
        static Civ6SDK::GameCoreFunction<bool(__fastcall*)(const GameCore::Player::Diplomacy*, GameCore::PlayerTypes, GameCore::PromiseTypes, int*, bool*)> f{
            "?GetLastPromiseMade@Diplomacy@Player@GameCore@@QEBA_NW4PlayerTypes@3@W4PromiseTypes@3@PEAHPEA_N@Z", 0x2a5790 };
        return f(this, a0, a1, a2, a3);
    }

    // 0x2A58C0  GetMetEra(enum GameCore::PlayerTypes) const)
    GameCore::EraTypes GetMetEra(GameCore::PlayerTypes a0) const {
        static Civ6SDK::GameCoreFunction<GameCore::EraTypes(__fastcall*)(const GameCore::Player::Diplomacy*, GameCore::PlayerTypes)> f{
            "?GetMetEra@Diplomacy@Player@GameCore@@QEBA?AW4EraTypes@3@W4PlayerTypes@3@@Z", 0x2a58c0 };
        return f(this, a0);
    }

    // 0x2A5920  GetMetTurn(enum GameCore::PlayerTypes) const)
    int GetMetTurn(GameCore::PlayerTypes a0) const {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(const GameCore::Player::Diplomacy*, GameCore::PlayerTypes)> f{
            "?GetMetTurn@Diplomacy@Player@GameCore@@QEBAHW4PlayerTypes@3@@Z", 0x2a5920 };
        return f(this, a0);
    }

    // 0x2A5990  GetNumAlliances(void) const)
    int GetNumAlliances() const {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(const GameCore::Player::Diplomacy*)> f{
            "?GetNumAlliances@Diplomacy@Player@GameCore@@QEBAHXZ", 0x2a5990 };
        return f(this);
    }

    // 0x2A5AE0  GetNumMajorsMet(void) const)
    int GetNumMajorsMet() const {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(const GameCore::Player::Diplomacy*)> f{
            "?GetNumMajorsMet@Diplomacy@Player@GameCore@@QEBAHXZ", 0x2a5ae0 };
        return f(this);
    }

    // 0x2A5BD0  GetNumMinorsMet(void) const)
    int GetNumMinorsMet() const {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(const GameCore::Player::Diplomacy*)> f{
            "?GetNumMinorsMet@Diplomacy@Player@GameCore@@QEBAHXZ", 0x2a5bd0 };
        return f(this);
    }

    // 0x2A5CC0  GetPlayerWithAllianceType(enum GameCore::AllianceTypes) const)
    GameCore::PlayerTypes GetPlayerWithAllianceType(GameCore::AllianceTypes a0) const {
        static Civ6SDK::GameCoreFunction<GameCore::PlayerTypes(__fastcall*)(const GameCore::Player::Diplomacy*, GameCore::AllianceTypes)> f{
            "?GetPlayerWithAllianceType@Diplomacy@Player@GameCore@@QEBA?AW4PlayerTypes@3@W4AllianceTypes@3@@Z", 0x2a5cc0 };
        return f(this, a0);
    }

    // 0x2A5E20  GetResearchAgreementTech(enum GameCore::PlayerTypes) const)
    GameCore::TechTypes GetResearchAgreementTech(GameCore::PlayerTypes a0) const {
        static Civ6SDK::GameCoreFunction<GameCore::TechTypes(__fastcall*)(const GameCore::Player::Diplomacy*, GameCore::PlayerTypes)> f{
            "?GetResearchAgreementTech@Diplomacy@Player@GameCore@@QEBA?AW4TechTypes@3@W4PlayerTypes@3@@Z", 0x2a5e20 };
        return f(this, a0);
    }

    // 0x2A5E60  GetScienceMultiplierFromAlliances(void) const)
    Types::FixedPointT<8> GetScienceMultiplierFromAlliances() const {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(const GameCore::Player::Diplomacy*, Types::FixedPointT<8>*)> f{
            "?GetScienceMultiplierFromAlliances@Diplomacy@Player@GameCore@@QEBA?AV?$FixedPointT@$07@@XZ", 0x2a5e60 };
        Types::FixedPointT<8> out{};
        f(this, &out);
        return out;
    }

    // 0x2A5F80  GetTourismFromAlliances(void) const)
    Types::FixedPointT<8> GetTourismFromAlliances() const {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(const GameCore::Player::Diplomacy*, Types::FixedPointT<8>*)> f{
            "?GetTourismFromAlliances@Diplomacy@Player@GameCore@@QEBA?AV?$FixedPointT@$07@@XZ", 0x2a5f80 };
        Types::FixedPointT<8> out{};
        f(this, &out);
        return out;
    }

    // 0x2A60E0  HasActiveDOWOnMinor(void) const)
    bool HasActiveDOWOnMinor() const {
        static Civ6SDK::GameCoreFunction<bool(__fastcall*)(const GameCore::Player::Diplomacy*)> f{
            "?HasActiveDOWOnMinor@Diplomacy@Player@GameCore@@QEBA_NXZ", 0x2a60e0 };
        return f(this);
    }

    // 0x2A61D0  HasAllied(enum GameCore::PlayerTypes) const)
    bool HasAllied(GameCore::PlayerTypes a0) const {
        static Civ6SDK::GameCoreFunction<bool(__fastcall*)(const GameCore::Player::Diplomacy*, GameCore::PlayerTypes)> f{
            "?HasAllied@Diplomacy@Player@GameCore@@QEBA_NW4PlayerTypes@3@@Z", 0x2a61d0 };
        return f(this, a0);
    }

    // 0x2A6210  HasBeenDenouncedBy(enum GameCore::PlayerTypes) const)
    bool HasBeenDenouncedBy(GameCore::PlayerTypes a0) const {
        static Civ6SDK::GameCoreFunction<bool(__fastcall*)(const GameCore::Player::Diplomacy*, GameCore::PlayerTypes)> f{
            "?HasBeenDenouncedBy@Diplomacy@Player@GameCore@@QEBA_NW4PlayerTypes@3@@Z", 0x2a6210 };
        return f(this, a0);
    }

    // 0x2A6270  HasConqueredMinor(void) const)
    bool HasConqueredMinor() const {
        static Civ6SDK::GameCoreFunction<bool(__fastcall*)(const GameCore::Player::Diplomacy*)> f{
            "?HasConqueredMinor@Diplomacy@Player@GameCore@@QEBA_NXZ", 0x2a6270 };
        return f(this);
    }

    // 0x2A6300  HasDeclaredFriendship(enum GameCore::PlayerTypes) const)
    bool HasDeclaredFriendship(GameCore::PlayerTypes a0) const {
        static Civ6SDK::GameCoreFunction<bool(__fastcall*)(const GameCore::Player::Diplomacy*, GameCore::PlayerTypes)> f{
            "?HasDeclaredFriendship@Diplomacy@Player@GameCore@@QEBA_NW4PlayerTypes@3@@Z", 0x2a6300 };
        return f(this, a0);
    }

    // 0x2A6340  HasDefensivePact(enum GameCore::PlayerTypes) const)
    bool HasDefensivePact(GameCore::PlayerTypes a0) const {
        static Civ6SDK::GameCoreFunction<bool(__fastcall*)(const GameCore::Player::Diplomacy*, GameCore::PlayerTypes)> f{
            "?HasDefensivePact@Diplomacy@Player@GameCore@@QEBA_NW4PlayerTypes@3@@Z", 0x2a6340 };
        return f(this, a0);
    }

    // 0x2A63B0  HasFavorFor(unsigned int) const)
    bool HasFavorFor(unsigned int a0) const {
        static Civ6SDK::GameCoreFunction<bool(__fastcall*)(const GameCore::Player::Diplomacy*, unsigned int)> f{
            "?HasFavorFor@Diplomacy@Player@GameCore@@QEBA_NI@Z", 0x2a63b0 };
        return f(this, a0);
    }

    // 0x2A6440  HasGoldenAgeWithCommemorationType(enum GameCore::CommemorationTypes) const)
    bool HasGoldenAgeWithCommemorationType(GameCore::CommemorationTypes a0) const {
        static Civ6SDK::GameCoreFunction<bool(__fastcall*)(const GameCore::Player::Diplomacy*, GameCore::CommemorationTypes)> f{
            "?HasGoldenAgeWithCommemorationType@Diplomacy@Player@GameCore@@QEBA_NW4CommemorationTypes@3@@Z", 0x2a6440 };
        return f(this, a0);
    }

    // 0x2A64D0  HasMet(enum GameCore::PlayerTypes) const)
    bool HasMet(GameCore::PlayerTypes a0) const {
        static Civ6SDK::GameCoreFunction<bool(__fastcall*)(const GameCore::Player::Diplomacy*, GameCore::PlayerTypes)> f{
            "?HasMet@Diplomacy@Player@GameCore@@QEBA_NW4PlayerTypes@3@@Z", 0x2a64d0 };
        return f(this, a0);
    }

    // 0x2A6540  HasOpenBordersFrom(enum GameCore::PlayerTypes) const)
    bool HasOpenBordersFrom(GameCore::PlayerTypes a0) const {
        static Civ6SDK::GameCoreFunction<bool(__fastcall*)(const GameCore::Player::Diplomacy*, GameCore::PlayerTypes)> f{
            "?HasOpenBordersFrom@Diplomacy@Player@GameCore@@QEBA_NW4PlayerTypes@3@@Z", 0x2a6540 };
        return f(this, a0);
    }

    // 0x2A6850  HasPermanentAlliance(enum GameCore::PlayerTypes) const)
    bool HasPermanentAlliance(GameCore::PlayerTypes a0) const {
        static Civ6SDK::GameCoreFunction<bool(__fastcall*)(const GameCore::Player::Diplomacy*, GameCore::PlayerTypes)> f{
            "?HasPermanentAlliance@Diplomacy@Player@GameCore@@QEBA_NW4PlayerTypes@3@@Z", 0x2a6850 };
        return f(this, a0);
    }

    // 0x2A6890  IncrementGossipReports(enum GameCore::PlayerTypes, enum GameCore::GossipTypes))
    void IncrementGossipReports(GameCore::PlayerTypes a0, GameCore::GossipTypes a1) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Player::Diplomacy*, GameCore::PlayerTypes, GameCore::GossipTypes)> f{
            "?IncrementGossipReports@Diplomacy@Player@GameCore@@QEAAXW4PlayerTypes@3@W4GossipTypes@3@@Z", 0x2a6890 };
        f(this, a0, a1);
    }

    // 0x2A69F0  IndividualDeclareWarOn(enum GameCore::PlayerTypes, enum GameCore::WarTypes, bool, bool))
    void IndividualDeclareWarOn(GameCore::PlayerTypes a0, GameCore::WarTypes a1, bool a2, bool a3) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Player::Diplomacy*, GameCore::PlayerTypes, GameCore::WarTypes, bool, bool)> f{
            "?IndividualDeclareWarOn@Diplomacy@Player@GameCore@@QEAAXW4PlayerTypes@3@W4WarTypes@3@_N2@Z", 0x2a69f0 };
        f(this, a0, a1, a2, a3);
    }

    // 0x2A7000  IndividualMakePeaceWith(enum GameCore::PlayerTypes, bool))
    void IndividualMakePeaceWith(GameCore::PlayerTypes a0, bool a1) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Player::Diplomacy*, GameCore::PlayerTypes, bool)> f{
            "?IndividualMakePeaceWith@Diplomacy@Player@GameCore@@QEAAXW4PlayerTypes@3@_N@Z", 0x2a7000 };
        f(this, a0, a1);
    }

    // 0x2A7380  IndividualSetHasAllied(enum GameCore::PlayerTypes, enum GameCore::AllianceTypes))
    void IndividualSetHasAllied(GameCore::PlayerTypes a0, GameCore::AllianceTypes a1) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Player::Diplomacy*, GameCore::PlayerTypes, GameCore::AllianceTypes)> f{
            "?IndividualSetHasAllied@Diplomacy@Player@GameCore@@QEAAXW4PlayerTypes@3@W4AllianceTypes@3@@Z", 0x2a7380 };
        f(this, a0, a1);
    }

    // 0x2A7FB0  IsAtWarWith(enum GameCore::PlayerTypes) const)
    bool IsAtWarWith(GameCore::PlayerTypes a0) const {
        static Civ6SDK::GameCoreFunction<bool(__fastcall*)(const GameCore::Player::Diplomacy*, GameCore::PlayerTypes)> f{
            "?IsAtWarWith@Diplomacy@Player@GameCore@@QEBA_NW4PlayerTypes@3@@Z", 0x2a7fb0 };
        return f(this, a0);
    }

    // 0x2A8030  IsAtWarWithAnyMajorCiv(void) const)
    bool IsAtWarWithAnyMajorCiv() const {
        static Civ6SDK::GameCoreFunction<bool(__fastcall*)(const GameCore::Player::Diplomacy*)> f{
            "?IsAtWarWithAnyMajorCiv@Diplomacy@Player@GameCore@@QEBA_NXZ", 0x2a8030 };
        return f(this);
    }

    // 0x2A8100  IsAtWarWithHumans(void) const)
    bool IsAtWarWithHumans() const {
        static Civ6SDK::GameCoreFunction<bool(__fastcall*)(const GameCore::Player::Diplomacy*)> f{
            "?IsAtWarWithHumans@Diplomacy@Player@GameCore@@QEBA_NXZ", 0x2a8100 };
        return f(this);
    }

    // 0x2A93F0  IsEnforcingBorders(enum GameCore::PlayerTypes) const)
    bool IsEnforcingBorders(GameCore::PlayerTypes a0) const {
        static Civ6SDK::GameCoreFunction<bool(__fastcall*)(const GameCore::Player::Diplomacy*, GameCore::PlayerTypes)> f{
            "?IsEnforcingBorders@Diplomacy@Player@GameCore@@QEBA_NW4PlayerTypes@3@@Z", 0x2a93f0 };
        return f(this, a0);
    }

    // 0x2A9440  IsFightingAnyJointWarWith(enum GameCore::PlayerTypes) const)
    bool IsFightingAnyJointWarWith(GameCore::PlayerTypes a0) const {
        static Civ6SDK::GameCoreFunction<bool(__fastcall*)(const GameCore::Player::Diplomacy*, GameCore::PlayerTypes)> f{
            "?IsFightingAnyJointWarWith@Diplomacy@Player@GameCore@@QEBA_NW4PlayerTypes@3@@Z", 0x2a9440 };
        return f(this, a0);
    }

    // 0x2A9480  IsFightingJointWarAgainst(enum GameCore::PlayerTypes) const)
    GameCore::PlayerTypes IsFightingJointWarAgainst(GameCore::PlayerTypes a0) const {
        static Civ6SDK::GameCoreFunction<GameCore::PlayerTypes(__fastcall*)(const GameCore::Player::Diplomacy*, GameCore::PlayerTypes)> f{
            "?IsFightingJointWarAgainst@Diplomacy@Player@GameCore@@QEBA?AW4PlayerTypes@3@W443@@Z", 0x2a9480 };
        return f(this, a0);
    }

    // 0x2A9540  IsJointWarTypeAllowed(enum GameCore::WarTypes, enum GameCore::PlayerTypes, enum GameCore::P)
    bool IsJointWarTypeAllowed(GameCore::WarTypes a0, GameCore::PlayerTypes a1, GameCore::PlayerTypes a2) const {
        static Civ6SDK::GameCoreFunction<bool(__fastcall*)(const GameCore::Player::Diplomacy*, GameCore::WarTypes, GameCore::PlayerTypes, GameCore::PlayerTypes)> f{
            "?IsJointWarTypeAllowed@Diplomacy@Player@GameCore@@QEBA_NW4WarTypes@3@W4PlayerTypes@3@1@Z", 0x2a9540 };
        return f(this, a0, a1, a2);
    }

    // 0x2A9AF0  IsOccupyingOriginalFriendCity(enum GameCore::PlayerTypes) const)
    bool IsOccupyingOriginalFriendCity(GameCore::PlayerTypes a0) const {
        static Civ6SDK::GameCoreFunction<bool(__fastcall*)(const GameCore::Player::Diplomacy*, GameCore::PlayerTypes)> f{
            "?IsOccupyingOriginalFriendCity@Diplomacy@Player@GameCore@@QEBA_NW4PlayerTypes@3@@Z", 0x2a9af0 };
        return f(this, a0);
    }

    // 0x2A9BF0  IsPromiseMade(enum GameCore::PlayerTypes, enum GameCore::PromiseTypes, int *, bool )
    bool IsPromiseMade(GameCore::PlayerTypes a0, GameCore::PromiseTypes a1, int* a2, bool* a3, bool* a4) const {
        static Civ6SDK::GameCoreFunction<bool(__fastcall*)(const GameCore::Player::Diplomacy*, GameCore::PlayerTypes, GameCore::PromiseTypes, int*, bool*, bool*)> f{
            "?IsPromiseMade@Diplomacy@Player@GameCore@@QEBA_NW4PlayerTypes@3@W4PromiseTypes@3@PEAHPEA_N3@Z", 0x2a9bf0 };
        return f(this, a0, a1, a2, a3, a4);
    }

    // 0x2A9D00  IsThirdPartyWarTypeAllowed(enum GameCore::WarTypes, enum GameCore::PlayerTypes, enum GameCore::P)
    bool IsThirdPartyWarTypeAllowed(GameCore::WarTypes a0, GameCore::PlayerTypes a1, GameCore::PlayerTypes a2) const {
        static Civ6SDK::GameCoreFunction<bool(__fastcall*)(const GameCore::Player::Diplomacy*, GameCore::WarTypes, GameCore::PlayerTypes, GameCore::PlayerTypes)> f{
            "?IsThirdPartyWarTypeAllowed@Diplomacy@Player@GameCore@@QEBA_NW4WarTypes@3@W4PlayerTypes@3@1@Z", 0x2a9d00 };
        return f(this, a0, a1, a2);
    }

    // 0x2AA020  IsVisibilitySourceActive(enum GameCore::PlayerTypes, enum GameCore::DiplomaticVisibilitySource)
    bool IsVisibilitySourceActive(GameCore::PlayerTypes a0, GameCore::DiplomaticVisibilitySources a1) const {
        static Civ6SDK::GameCoreFunction<bool(__fastcall*)(const GameCore::Player::Diplomacy*, GameCore::PlayerTypes, GameCore::DiplomaticVisibilitySources)> f{
            "?IsVisibilitySourceActive@Diplomacy@Player@GameCore@@QEBA_NW4PlayerTypes@3@W4DiplomaticVisibilitySources@3@@Z", 0x2aa020 };
        return f(this, a0, a1);
    }

    // 0x2AA3B0  IsWarOnAlliedCityState(enum GameCore::PlayerTypes) const)
    bool IsWarOnAlliedCityState(GameCore::PlayerTypes a0) const {
        static Civ6SDK::GameCoreFunction<bool(__fastcall*)(const GameCore::Player::Diplomacy*, GameCore::PlayerTypes)> f{
            "?IsWarOnAlliedCityState@Diplomacy@Player@GameCore@@QEBA_NW4PlayerTypes@3@@Z", 0x2aa3b0 };
        return f(this, a0);
    }

    // 0x2AA460  MakePeaceWith(enum GameCore::PlayerTypes, bool))
    void MakePeaceWith(GameCore::PlayerTypes a0, bool a1) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Player::Diplomacy*, GameCore::PlayerTypes, bool)> f{
            "?MakePeaceWith@Diplomacy@Player@GameCore@@QEAAXW4PlayerTypes@3@_N@Z", 0x2aa460 };
        f(this, a0, a1);
    }

    // 0x2AA5F0  NumMajorCivWars(void) const)
    int NumMajorCivWars() const {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(const GameCore::Player::Diplomacy*)> f{
            "?NumMajorCivWars@Diplomacy@Player@GameCore@@QEBAHXZ", 0x2aa5f0 };
        return f(this);
    }

    // 0x2AA6F0  OnCityBuilt(class GameCore::City::Instance const *, bool))
    void OnCityBuilt(GameCore::City::Instance const* a0, bool a1) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Player::Diplomacy*, GameCore::City::Instance const*, bool)> f{
            "?OnCityBuilt@Diplomacy@Player@GameCore@@AEAAXPEBVInstance@City@3@_N@Z", 0x2aa6f0 };
        f(this, a0, a1);
    }

    // 0x2AA9C0  OnCityCeded(enum GameCore::PlayerTypes, class GameCore::City::Instance const *))
    void OnCityCeded(GameCore::PlayerTypes a0, GameCore::City::Instance const* a1) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Player::Diplomacy*, GameCore::PlayerTypes, GameCore::City::Instance const*)> f{
            "?OnCityCeded@Diplomacy@Player@GameCore@@AEAAXW4PlayerTypes@3@PEBVInstance@City@3@@Z", 0x2aa9c0 };
        f(this, a0, a1);
    }

    // 0x2AAA70  OnCityLiberated(enum GameCore::PlayerTypes, class GameCore::City::Instance const *))
    void OnCityLiberated(GameCore::PlayerTypes a0, GameCore::City::Instance const* a1) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Player::Diplomacy*, GameCore::PlayerTypes, GameCore::City::Instance const*)> f{
            "?OnCityLiberated@Diplomacy@Player@GameCore@@AEAAXW4PlayerTypes@3@PEBVInstance@City@3@@Z", 0x2aaa70 };
        f(this, a0, a1);
    }

    // 0x2AAC70  OnCityOccupied(enum GameCore::PlayerTypes, class GameCore::City::Instance const *))
    void OnCityOccupied(GameCore::PlayerTypes a0, GameCore::City::Instance const* a1) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Player::Diplomacy*, GameCore::PlayerTypes, GameCore::City::Instance const*)> f{
            "?OnCityOccupied@Diplomacy@Player@GameCore@@AEAAXW4PlayerTypes@3@PEBVInstance@City@3@@Z", 0x2aac70 };
        f(this, a0, a1);
    }

    // 0x2AAE80  OnCityRazed(enum GameCore::PlayerTypes, class GameCore::City::Instance *))
    void OnCityRazed(GameCore::PlayerTypes a0, GameCore::City::Instance* a1) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Player::Diplomacy*, GameCore::PlayerTypes, GameCore::City::Instance*)> f{
            "?OnCityRazed@Diplomacy@Player@GameCore@@AEAAXW4PlayerTypes@3@PEAVInstance@City@3@@Z", 0x2aae80 };
        f(this, a0, a1);
    }

    // 0x2AB0F0  OnCityReturned(enum GameCore::PlayerTypes, class GameCore::City::Instance const *))
    void OnCityReturned(GameCore::PlayerTypes a0, GameCore::City::Instance const* a1) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Player::Diplomacy*, GameCore::PlayerTypes, GameCore::City::Instance const*)> f{
            "?OnCityReturned@Diplomacy@Player@GameCore@@AEAAXW4PlayerTypes@3@PEBVInstance@City@3@@Z", 0x2ab0f0 };
        f(this, a0, a1);
    }

    // 0x2AB1A0  OnLastCityOccupied(enum GameCore::PlayerTypes, class GameCore::City::Instance const *))
    void OnLastCityOccupied(GameCore::PlayerTypes a0, GameCore::City::Instance const* a1) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Player::Diplomacy*, GameCore::PlayerTypes, GameCore::City::Instance const*)> f{
            "?OnLastCityOccupied@Diplomacy@Player@GameCore@@AEAAXW4PlayerTypes@3@PEBVInstance@City@3@@Z", 0x2ab1a0 };
        f(this, a0, a1);
    }

    // 0x2AB450  OnPlayerConnected(enum GameCore::PlayerTypes))
    void OnPlayerConnected(GameCore::PlayerTypes a0) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Player::Diplomacy*, GameCore::PlayerTypes)> f{
            "?OnPlayerConnected@Diplomacy@Player@GameCore@@AEAAXW4PlayerTypes@3@@Z", 0x2ab450 };
        f(this, a0);
    }

    // 0x2AB490  OnPlayerDestroyed(class GameCore::Player::Instance *))
    void OnPlayerDestroyed(GameCore::Player::Instance* a0) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Player::Diplomacy*, GameCore::Player::Instance*)> f{
            "?OnPlayerDestroyed@Diplomacy@Player@GameCore@@AEAAXPEAVInstance@23@@Z", 0x2ab490 };
        f(this, a0);
    }

    // 0x2AB520  OnPlayerTurnStart(class GameCore::Player::Instance const *))
    void OnPlayerTurnStart(GameCore::Player::Instance const* a0) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Player::Diplomacy*, GameCore::Player::Instance const*)> f{
            "?OnPlayerTurnStart@Diplomacy@Player@GameCore@@AEAAXPEBVInstance@23@@Z", 0x2ab520 };
        f(this, a0);
    }

    // 0x2AB550  OnPlayersMet(class GameCore::Player::Instance *, class GameCore::Player::Instance )
    void OnPlayersMet(GameCore::Player::Instance* a0, GameCore::Player::Instance* a1) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Player::Diplomacy*, GameCore::Player::Instance*, GameCore::Player::Instance*)> f{
            "?OnPlayersMet@Diplomacy@Player@GameCore@@AEAAXPEAVInstance@23@0@Z", 0x2ab550 };
        f(this, a0, a1);
    }

    // 0x2AB5F0  OnPromiseBehaviorRepeated(enum GameCore::PlayerTypes, enum GameCore::PromiseTypes))
    void OnPromiseBehaviorRepeated(GameCore::PlayerTypes a0, GameCore::PromiseTypes a1) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Player::Diplomacy*, GameCore::PlayerTypes, GameCore::PromiseTypes)> f{
            "?OnPromiseBehaviorRepeated@Diplomacy@Player@GameCore@@AEAAXW4PlayerTypes@3@W4PromiseTypes@3@@Z", 0x2ab5f0 };
        f(this, a0, a1);
    }

    // 0x2AB900  OnPromiseBroken(enum GameCore::PlayerTypes, enum GameCore::PromiseTypes))
    void OnPromiseBroken(GameCore::PlayerTypes a0, GameCore::PromiseTypes a1) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Player::Diplomacy*, GameCore::PlayerTypes, GameCore::PromiseTypes)> f{
            "?OnPromiseBroken@Diplomacy@Player@GameCore@@AEAAXW4PlayerTypes@3@W4PromiseTypes@3@@Z", 0x2ab900 };
        f(this, a0, a1);
    }

    // 0x2ABE60  OnPromiseKept(enum GameCore::PlayerTypes, enum GameCore::PromiseTypes))
    void OnPromiseKept(GameCore::PlayerTypes a0, GameCore::PromiseTypes a1) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Player::Diplomacy*, GameCore::PlayerTypes, GameCore::PromiseTypes)> f{
            "?OnPromiseKept@Diplomacy@Player@GameCore@@AEAAXW4PlayerTypes@3@W4PromiseTypes@3@@Z", 0x2abe60 };
        f(this, a0, a1);
    }

    // 0x2AC3B0  OnWarDeclared(class GameCore::Player::Instance const *, class GameCore::Player::Ins)
    void OnWarDeclared(GameCore::Player::Instance const* a0, GameCore::Player::Instance const* a1, GameCore::WarTypes a2, bool a3) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Player::Diplomacy*, GameCore::Player::Instance const*, GameCore::Player::Instance const*, GameCore::WarTypes, bool)> f{
            "?OnWarDeclared@Diplomacy@Player@GameCore@@QEAAXPEBVInstance@23@0W4WarTypes@3@_N@Z", 0x2ac3b0 };
        f(this, a0, a1, a2, a3);
    }

    // 0x2ACD50  ProcessPromises()
    void ProcessPromises() {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Player::Diplomacy*)> f{
            "?ProcessPromises@Diplomacy@Player@GameCore@@AEAAXXZ", 0x2acd50 };
        f(this);
    }

    // 0x2ACFC0  RecheckVisibilityOn(enum GameCore::PlayerTypes))
    void RecheckVisibilityOn(GameCore::PlayerTypes a0) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Player::Diplomacy*, GameCore::PlayerTypes)> f{
            "?RecheckVisibilityOn@Diplomacy@Player@GameCore@@QEAAXW4PlayerTypes@3@@Z", 0x2acfc0 };
        f(this, a0);
    }

    // 0x2AD210  RecheckVisibilityOnAll()
    void RecheckVisibilityOnAll() {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Player::Diplomacy*)> f{
            "?RecheckVisibilityOnAll@Diplomacy@Player@GameCore@@QEAAXXZ", 0x2ad210 };
        f(this);
    }

    // 0x2AD4F0  RecordLastPromiseData(enum GameCore::PlayerTypes, enum GameCore::PromiseTypes, int))
    void RecordLastPromiseData(GameCore::PlayerTypes a0, GameCore::PromiseTypes a1, int a2) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Player::Diplomacy*, GameCore::PlayerTypes, GameCore::PromiseTypes, int)> f{
            "?RecordLastPromiseData@Diplomacy@Player@GameCore@@AEAAXW4PlayerTypes@3@W4PromiseTypes@3@H@Z", 0x2ad4f0 };
        f(this, a0, a1, a2);
    }

    // 0x2AD6C0  RecordVisibilityLevels()
    void RecordVisibilityLevels() {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Player::Diplomacy*)> f{
            "?RecordVisibilityLevels@Diplomacy@Player@GameCore@@QEAAXXZ", 0x2ad6c0 };
        f(this);
    }

    // 0x2AD910  RemoveDiplomaticYieldModifier(enum GameCore::DiplomaticYieldSources, int, enum GameCore::YieldTypes)
    void RemoveDiplomaticYieldModifier(GameCore::DiplomaticYieldSources a0, int a1, GameCore::YieldTypes a2, int a3, bool a4) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Player::Diplomacy*, GameCore::DiplomaticYieldSources, int, GameCore::YieldTypes, int, bool)> f{
            "?RemoveDiplomaticYieldModifier@Diplomacy@Player@GameCore@@QEAAXW4DiplomaticYieldSources@3@HW4YieldTypes@3@H_N@Z", 0x2ad910 };
        f(this, a0, a1, a2, a3, a4);
    }

    // 0x2ADD00  RenewAlliance(enum GameCore::PlayerTypes))
    void RenewAlliance(GameCore::PlayerTypes a0) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Player::Diplomacy*, GameCore::PlayerTypes)> f{
            "?RenewAlliance@Diplomacy@Player@GameCore@@QEAAXW4PlayerTypes@3@@Z", 0x2add00 };
        f(this, a0);
    }

    // 0x2AEDE0  ResetDenouncement(enum GameCore::PlayerTypes))
    void ResetDenouncement(GameCore::PlayerTypes a0) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Player::Diplomacy*, GameCore::PlayerTypes)> f{
            "?ResetDenouncement@Diplomacy@Player@GameCore@@QEAAXW4PlayerTypes@3@@Z", 0x2aede0 };
        f(this, a0);
    }

    // 0x2AEE10  ResetOccupiedCities(enum GameCore::PlayerTypes))
    void ResetOccupiedCities(GameCore::PlayerTypes a0) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Player::Diplomacy*, GameCore::PlayerTypes)> f{
            "?ResetOccupiedCities@Diplomacy@Player@GameCore@@AEAAXW4PlayerTypes@3@@Z", 0x2aee10 };
        f(this, a0);
    }

    // 0x2AEE80  SendKudoTo(enum GameCore::PlayerTypes, unsigned int, bool))
    void SendKudoTo(GameCore::PlayerTypes a0, unsigned int a1, bool a2) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Player::Diplomacy*, GameCore::PlayerTypes, unsigned int, bool)> f{
            "?SendKudoTo@Diplomacy@Player@GameCore@@QEAAXW4PlayerTypes@3@I_N@Z", 0x2aee80 };
        f(this, a0, a1, a2);
    }

    // 0x2AEF60  SendWarningTo(enum GameCore::PlayerTypes, unsigned int, bool))
    void SendWarningTo(GameCore::PlayerTypes a0, unsigned int a1, bool a2) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Player::Diplomacy*, GameCore::PlayerTypes, unsigned int, bool)> f{
            "?SendWarningTo@Diplomacy@Player@GameCore@@QEAAXW4PlayerTypes@3@I_N@Z", 0x2aef60 };
        f(this, a0, a1, a2);
    }

    // 0x2AF0D0  SetBlockedEntry(enum GameCore::UnitTypes, bool))
    void SetBlockedEntry(GameCore::UnitTypes a0, bool a1) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Player::Diplomacy*, GameCore::UnitTypes, bool)> f{
            "?SetBlockedEntry@Diplomacy@Player@GameCore@@QEAAXW4UnitTypes@3@_N@Z", 0x2af0d0 };
        f(this, a0, a1);
    }

    // 0x2AF2E0  SetCanEnforceBorders(bool))
    void SetCanEnforceBorders(bool a0) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Player::Diplomacy*, bool)> f{
            "?SetCanEnforceBorders@Diplomacy@Player@GameCore@@QEAAX_N@Z", 0x2af2e0 };
        f(this, a0);
    }

    // 0x2AF540  SetFightingJointWar(enum GameCore::PlayerTypes, enum GameCore::PlayerTypes))
    void SetFightingJointWar(GameCore::PlayerTypes a0, GameCore::PlayerTypes a1) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Player::Diplomacy*, GameCore::PlayerTypes, GameCore::PlayerTypes)> f{
            "?SetFightingJointWar@Diplomacy@Player@GameCore@@QEAAXW4PlayerTypes@3@0@Z", 0x2af540 };
        f(this, a0, a1);
    }

    // 0x2AF590  SetHadFriendlyMeeting(enum GameCore::PlayerTypes, bool))
    void SetHadFriendlyMeeting(GameCore::PlayerTypes a0, bool a1) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Player::Diplomacy*, GameCore::PlayerTypes, bool)> f{
            "?SetHadFriendlyMeeting@Diplomacy@Player@GameCore@@QEAAXW4PlayerTypes@3@_N@Z", 0x2af590 };
        f(this, a0, a1);
    }

    // 0x2AF5C0  SetHasAllied(enum GameCore::PlayerTypes, enum GameCore::AllianceTypes))
    void SetHasAllied(GameCore::PlayerTypes a0, GameCore::AllianceTypes a1) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Player::Diplomacy*, GameCore::PlayerTypes, GameCore::AllianceTypes)> f{
            "?SetHasAllied@Diplomacy@Player@GameCore@@QEAAXW4PlayerTypes@3@W4AllianceTypes@3@@Z", 0x2af5c0 };
        f(this, a0, a1);
    }

    // 0x2AF610  SetHasCityConvertedBy(enum GameCore::PlayerTypes, bool, class GameCore::City::Instance cons)
    void SetHasCityConvertedBy(GameCore::PlayerTypes a0, bool a1, GameCore::City::Instance const& a2) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Player::Diplomacy*, GameCore::PlayerTypes, bool, GameCore::City::Instance const&)> f{
            "?SetHasCityConvertedBy@Diplomacy@Player@GameCore@@QEAAXW4PlayerTypes@3@_NAEBVInstance@City@3@@Z", 0x2af610 };
        f(this, a0, a1, a2);
    }

    // 0x2AF790  SetHasDeclaredFriendship(enum GameCore::PlayerTypes, bool))
    void SetHasDeclaredFriendship(GameCore::PlayerTypes a0, bool a1) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Player::Diplomacy*, GameCore::PlayerTypes, bool)> f{
            "?SetHasDeclaredFriendship@Diplomacy@Player@GameCore@@QEAAXW4PlayerTypes@3@_N@Z", 0x2af790 };
        f(this, a0, a1);
    }

    // 0x2AF820  SetHasDefensivePact(enum GameCore::PlayerTypes, bool))
    void SetHasDefensivePact(GameCore::PlayerTypes a0, bool a1) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Player::Diplomacy*, GameCore::PlayerTypes, bool)> f{
            "?SetHasDefensivePact@Diplomacy@Player@GameCore@@QEAAXW4PlayerTypes@3@_N@Z", 0x2af820 };
        f(this, a0, a1);
    }

    // 0x2AF870  SetHasDelegationAt(enum GameCore::PlayerTypes, bool))
    void SetHasDelegationAt(GameCore::PlayerTypes a0, bool a1) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Player::Diplomacy*, GameCore::PlayerTypes, bool)> f{
            "?SetHasDelegationAt@Diplomacy@Player@GameCore@@QEAAXW4PlayerTypes@3@_N@Z", 0x2af870 };
        f(this, a0, a1);
    }

    // 0x2AF930  SetHasDenounced(enum GameCore::PlayerTypes, bool))
    void SetHasDenounced(GameCore::PlayerTypes a0, bool a1) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Player::Diplomacy*, GameCore::PlayerTypes, bool)> f{
            "?SetHasDenounced@Diplomacy@Player@GameCore@@QEAAXW4PlayerTypes@3@_N@Z", 0x2af930 };
        f(this, a0, a1);
    }

    // 0x2AF9F0  SetHasEmbassyAt(enum GameCore::PlayerTypes, bool))
    void SetHasEmbassyAt(GameCore::PlayerTypes a0, bool a1) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Player::Diplomacy*, GameCore::PlayerTypes, bool)> f{
            "?SetHasEmbassyAt@Diplomacy@Player@GameCore@@QEAAXW4PlayerTypes@3@_N@Z", 0x2af9f0 };
        f(this, a0, a1);
    }

    // 0x2AFB40  SetHasMet(enum GameCore::PlayerTypes))
    void SetHasMet(GameCore::PlayerTypes a0) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Player::Diplomacy*, GameCore::PlayerTypes)> f{
            "?SetHasMet@Diplomacy@Player@GameCore@@QEAAXW4PlayerTypes@3@@Z", 0x2afb40 };
        f(this, a0);
    }

    // 0x2AFC50  SetHasOpenBordersFrom(enum GameCore::PlayerTypes, bool))
    void SetHasOpenBordersFrom(GameCore::PlayerTypes a0, bool a1) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Player::Diplomacy*, GameCore::PlayerTypes, bool)> f{
            "?SetHasOpenBordersFrom@Diplomacy@Player@GameCore@@QEAAXW4PlayerTypes@3@_N@Z", 0x2afc50 };
        f(this, a0, a1);
    }

    // 0x2AFDA0  SetLastTurnOfferedDeal(enum GameCore::PlayerTypes, int))
    void SetLastTurnOfferedDeal(GameCore::PlayerTypes a0, int a1) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Player::Diplomacy*, GameCore::PlayerTypes, int)> f{
            "?SetLastTurnOfferedDeal@Diplomacy@Player@GameCore@@QEAAXW4PlayerTypes@3@H@Z", 0x2afda0 };
        f(this, a0, a1);
    }

    // 0x2AFDD0  SetOccupyingOriginalCity(enum GameCore::PlayerTypes, bool))
    void SetOccupyingOriginalCity(GameCore::PlayerTypes a0, bool a1) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Player::Diplomacy*, GameCore::PlayerTypes, bool)> f{
            "?SetOccupyingOriginalCity@Diplomacy@Player@GameCore@@QEAAXW4PlayerTypes@3@_N@Z", 0x2afdd0 };
        f(this, a0, a1);
    }

    // 0x2AFE10  SetPermanentAlliance(enum GameCore::PlayerTypes))
    void SetPermanentAlliance(GameCore::PlayerTypes a0) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Player::Diplomacy*, GameCore::PlayerTypes)> f{
            "?SetPermanentAlliance@Diplomacy@Player@GameCore@@QEAAXW4PlayerTypes@3@@Z", 0x2afe10 };
        f(this, a0);
    }

    // 0x2AFE50  SetResearchAgreementTech(enum GameCore::PlayerTypes, enum GameCore::TechTypes))
    void SetResearchAgreementTech(GameCore::PlayerTypes a0, GameCore::TechTypes a1) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Player::Diplomacy*, GameCore::PlayerTypes, GameCore::TechTypes)> f{
            "?SetResearchAgreementTech@Diplomacy@Player@GameCore@@QEAAXW4PlayerTypes@3@W4TechTypes@3@@Z", 0x2afe50 };
        f(this, a0, a1);
    }

    // 0x2AFEA0  SetVisibilityOn(enum GameCore::PlayerTypes, enum GameCore::DiplomaticVisibilityTypes))
    void SetVisibilityOn(GameCore::PlayerTypes a0, GameCore::DiplomaticVisibilityTypes a1) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Player::Diplomacy*, GameCore::PlayerTypes, GameCore::DiplomaticVisibilityTypes)> f{
            "?SetVisibilityOn@Diplomacy@Player@GameCore@@QEAAXW4PlayerTypes@3@W4DiplomaticVisibilityTypes@3@@Z", 0x2afea0 };
        f(this, a0, a1);
    }

    // 0x2AFF50  TechResearched(class GameCore::Player::Instance const *, enum GameCore::TechTypes))
    void TechResearched(GameCore::Player::Instance const* a0, GameCore::TechTypes a1) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Player::Diplomacy*, GameCore::Player::Instance const*, GameCore::TechTypes)> f{
            "?TechResearched@Diplomacy@Player@GameCore@@AEAAXPEBVInstance@23@W4TechTypes@3@@Z", 0x2aff50 };
        f(this, a0, a1);
    }

    // 0x2B0000  Uninitialize()
    void Uninitialize() {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Player::Diplomacy*)> f{
            "?Uninitialize@Diplomacy@Player@GameCore@@QEAAXXZ", 0x2b0000 };
        f(this);
    }

    // 0x2B00F0  UpdateAvailableCasusBelli()
    void UpdateAvailableCasusBelli() {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Player::Diplomacy*)> f{
            "?UpdateAvailableCasusBelli@Diplomacy@Player@GameCore@@AEAAXXZ", 0x2b00f0 };
        f(this);
    }

    // 0x2B1160  UpdateIncursionData()
    void UpdateIncursionData() {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Player::Diplomacy*)> f{
            "?UpdateIncursionData@Diplomacy@Player@GameCore@@QEAAXXZ", 0x2b1160 };
        f(this);
    }

    // 0x2B12A0  UpdatePromise(enum GameCore::PlayerTypes, enum GameCore::PromiseTypes))
    void UpdatePromise(GameCore::PlayerTypes a0, GameCore::PromiseTypes a1) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Player::Diplomacy*, GameCore::PlayerTypes, GameCore::PromiseTypes)> f{
            "?UpdatePromise@Diplomacy@Player@GameCore@@QEAAXW4PlayerTypes@3@W4PromiseTypes@3@@Z", 0x2b12a0 };
        f(this, a0, a1);
    }
};

}  // namespace Player
}  // namespace GameCore

