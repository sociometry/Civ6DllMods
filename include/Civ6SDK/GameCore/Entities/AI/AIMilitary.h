#pragma once
// ============================================================================
// Civ6SDK/GameCore/Entities/AI/AIMilitary.h
//
// GameCore::AI::Military —— 军事 AI —— 38/42 = 90%
//
// 签名来自 GameCore_XP2_FinalRelease.map，用 tools/rva_to_symbol.exe
// 确认在 Loader 符号库中存在。只收两者都有的。
// ============================================================================

#include "Civ6SDK/GameCore/Entities/Common.h"

struct lua_State;

namespace GameCore {
namespace AI {
class Military {
public:
    // 0x4CAE90  AddPlayerAgenda(enum GameCore::AgendaTypes))
    void AddPlayerAgenda(GameCore::AgendaTypes a0) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::AI::Military*, GameCore::AgendaTypes)> f{
            "?AddPlayerAgenda@Military@AI@GameCore@@QEAAXW4AgendaTypes@3@@Z", 0x4cae90 };
        f(this, a0);
    }

    // 0x4CAFD0  AddUnitToScriptedOperation(unsigned int, unsigned int))
    void AddUnitToScriptedOperation(unsigned int a0, unsigned int a1) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::AI::Military*, unsigned int, unsigned int)> f{
            "?AddUnitToScriptedOperation@Military@AI@GameCore@@QEAAXII@Z", 0x4cafd0 };
        f(this, a0, a1);
    }

    // 0x4CB060  AnalyzeDefenses()
    void AnalyzeDefenses() {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::AI::Military*)> f{
            "?AnalyzeDefenses@Military@AI@GameCore@@AEAAXXZ", 0x4cb060 };
        f(this);
    }

    // 0x4CB340  AnalyzeExplorers()
    void AnalyzeExplorers() {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::AI::Military*)> f{
            "?AnalyzeExplorers@Military@AI@GameCore@@AEAAXXZ", 0x4cb340 };
        f(this);
    }

    // 0x4CBDC0  AnalyzeForces()
    void AnalyzeForces() {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::AI::Military*)> f{
            "?AnalyzeForces@Military@AI@GameCore@@AEAAXXZ", 0x4cbdc0 };
        f(this);
    }

    // 0x4CDBF0  EndNonwarOperations()
    void EndNonwarOperations() {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::AI::Military*)> f{
            "?EndNonwarOperations@Military@AI@GameCore@@QEAAXXZ", 0x4cdbf0 };
        f(this);
    }

    // 0x4CDC80  EndOperation(unsigned int))
    void EndOperation(unsigned int a0) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::AI::Military*, unsigned int)> f{
            "?EndOperation@Military@AI@GameCore@@QEAAXI@Z", 0x4cdc80 };
        f(this, a0);
    }

    // 0x4CDD20  EndOperationsAgainst(enum GameCore::PlayerTypes))
    void EndOperationsAgainst(GameCore::PlayerTypes a0) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::AI::Military*, GameCore::PlayerTypes)> f{
            "?EndOperationsAgainst@Military@AI@GameCore@@QEAAXW4PlayerTypes@3@@Z", 0x4cdd20 };
        f(this, a0);
    }

    // 0x4CDDB0  EvaluateNewOps()
    void EvaluateNewOps() {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::AI::Military*)> f{
            "?EvaluateNewOps@Military@AI@GameCore@@AEAAXXZ", 0x4cddb0 };
        f(this);
    }

    // 0x4CE4F0  GetOperationAdvantage(class FixedPointT<8>, class GameCore::Player::Instance const *, class)
    Types::FixedPointT<8> GetOperationAdvantage(Types::FixedPointT<8> a0, GameCore::Player::Instance const* a1, Types::FixedPointT<8> a2) const {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(const GameCore::AI::Military*, Types::FixedPointT<8>, GameCore::Player::Instance const*, Types::FixedPointT<8>, Types::FixedPointT<8>*)> f{
            "?GetOperationAdvantage@Military@AI@GameCore@@QEBA?AV?$FixedPointT@$07@@V4@PEBVInstance@Player@3@0@Z", 0x4ce4f0 };
        Types::FixedPointT<8> out{};
        f(this, a0, a1, a2, &out);
        return out;
    }

    // 0x4CE5F0  GetUnitPreference(enum GameCore::UnitPromotionClassTypes) const)
    Types::FixedPointT<8> GetUnitPreference(GameCore::UnitPromotionClassTypes a0) const {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(const GameCore::AI::Military*, GameCore::UnitPromotionClassTypes, Types::FixedPointT<8>*)> f{
            "?GetUnitPreference@Military@AI@GameCore@@QEBA?AV?$FixedPointT@$07@@W4UnitPromotionClassTypes@3@@Z", 0x4ce5f0 };
        Types::FixedPointT<8> out{};
        f(this, a0, &out);
        return out;
    }

    // 0x4CE900  InitArchive()
    void InitArchive() {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::AI::Military*)> f{
            "?InitArchive@Military@AI@GameCore@@AEAAXXZ", 0x4ce900 };
        f(this);
    }

    // 0x4CEA00  Initialize(class GameCore::Player::Instance *))
    void Initialize(GameCore::Player::Instance* a0) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::AI::Military*, GameCore::Player::Instance*)> f{
            "?Initialize@Military@AI@GameCore@@QEAAXPEAVInstance@Player@3@@Z", 0x4cea00 };
        f(this, a0);
    }

    // 0x4CEC80  InitializeLists(class GameCore::Player::Instance const *))
    void InitializeLists(GameCore::Player::Instance const* a0) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::AI::Military*, GameCore::Player::Instance const*)> f{
            "?InitializeLists@Military@AI@GameCore@@AEAAXPEBVInstance@Player@3@@Z", 0x4cec80 };
        f(this, a0);
    }

    // 0x4CF8D0  OnCityConquered(enum GameCore::PlayerTypes, class GameCore::City::Instance const *))
    void OnCityConquered(GameCore::PlayerTypes a0, GameCore::City::Instance const* a1) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::AI::Military*, GameCore::PlayerTypes, GameCore::City::Instance const*)> f{
            "?OnCityConquered@Military@AI@GameCore@@AEAAXW4PlayerTypes@3@PEBVInstance@City@3@@Z", 0x4cf8d0 };
        f(this, a0, a1);
    }

    // 0x4CF950  OnPlayerConnectionChanged(enum GameCore::PlayerTypes))
    void OnPlayerConnectionChanged(GameCore::PlayerTypes a0) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::AI::Military*, GameCore::PlayerTypes)> f{
            "?OnPlayerConnectionChanged@Military@AI@GameCore@@AEAAXW4PlayerTypes@3@@Z", 0x4cf950 };
        f(this, a0);
    }

    // 0x4CF9B0  PrepareForWarWith(enum GameCore::PlayerTypes, bool))
    void PrepareForWarWith(GameCore::PlayerTypes a0, bool a1) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::AI::Military*, GameCore::PlayerTypes, bool)> f{
            "?PrepareForWarWith@Military@AI@GameCore@@QEAAXW4PlayerTypes@3@_N@Z", 0x4cf9b0 };
        f(this, a0, a1);
    }

    // 0x4D0240  SetRival(enum GameCore::PlayerTypes))
    void SetRival(GameCore::PlayerTypes a0) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::AI::Military*, GameCore::PlayerTypes)> f{
            "?SetRival@Military@AI@GameCore@@QEAAXW4PlayerTypes@3@@Z", 0x4d0240 };
        f(this, a0);
    }

    // 0x4D0270  SetScriptedOperationReady(unsigned int))
    void SetScriptedOperationReady(unsigned int a0) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::AI::Military*, unsigned int)> f{
            "?SetScriptedOperationReady@Military@AI@GameCore@@QEAAXI@Z", 0x4d0270 };
        f(this, a0);
    }

    // 0x4D02E0  SetScriptedTargetAndRally(unsigned int, int, int))
    void SetScriptedTargetAndRally(unsigned int a0, int a1, int a2) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::AI::Military*, unsigned int, int, int)> f{
            "?SetScriptedTargetAndRally@Military@AI@GameCore@@QEAAXIHH@Z", 0x4d02e0 };
        f(this, a0, a1, a2);
    }

    // 0x4D0ED0  StartScriptedOperation(char const *, enum GameCore::PlayerTypes))
    unsigned int StartScriptedOperation(char const* a0, GameCore::PlayerTypes a1) {
        static Civ6SDK::GameCoreFunction<unsigned int(__fastcall*)(GameCore::AI::Military*, char const*, GameCore::PlayerTypes)> f{
            "?StartScriptedOperation@Military@AI@GameCore@@QEAAIPEBDW4PlayerTypes@3@@Z", 0x4d0ed0 };
        return f(this, a0, a1);
    }

    // 0x4D1060  StartScriptedOperationWithTargetAndRally(char const *, enum GameCore::PlayerTypes, int, int))
    unsigned int StartScriptedOperationWithTargetAndRally(char const* a0, GameCore::PlayerTypes a1, int a2, int a3) {
        static Civ6SDK::GameCoreFunction<unsigned int(__fastcall*)(GameCore::AI::Military*, char const*, GameCore::PlayerTypes, int, int)> f{
            "?StartScriptedOperationWithTargetAndRally@Military@AI@GameCore@@QEAAIPEBDW4PlayerTypes@3@HH@Z", 0x4d1060 };
        return f(this, a0, a1, a2, a3);
    }

    // 0x4D1480  Uninitialize()
    void Uninitialize() {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::AI::Military*)> f{
            "?Uninitialize@Military@AI@GameCore@@QEAAXXZ", 0x4d1480 };
        f(this);
    }

    // 0x4D1920  UpdateOps()
    void UpdateOps() {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::AI::Military*)> f{
            "?UpdateOps@Military@AI@GameCore@@AEAAXXZ", 0x4d1920 };
        f(this);
    }

    // 0x4D2060  UpgradeUnits()
    void UpgradeUnits() {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::AI::Military*)> f{
            "?UpgradeUnits@Military@AI@GameCore@@AEAAXXZ", 0x4d2060 };
        f(this);
    }

    // 0x4D2250  WarUpdateOps()
    void WarUpdateOps() {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::AI::Military*)> f{
            "?WarUpdateOps@Military@AI@GameCore@@QEAAXXZ", 0x4d2250 };
        f(this);
    }
};

}  // namespace AI
}  // namespace GameCore

