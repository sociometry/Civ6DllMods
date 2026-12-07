#pragma once
// ============================================================================
// Civ6SDK/GameCore/Entities/Game/GameRandomEvents.h
//
// GameCore::Game::RandomEvents —— 随机事件 —— 45/49 = 92%
//
// 签名来自 GameCore_XP2_FinalRelease.map，用 tools/rva_to_symbol.exe
// 确认在 Loader 符号库中存在。只收两者都有的。
// ============================================================================

#include "Civ6SDK/GameCore/Entities/Common.h"

struct lua_State;

namespace GameCore {
namespace Game {
class RandomEvents {
public:
    // 0x23B610  ChangeVolcanoStatus(enum GameCore::RealismSettingTypes))
    bool ChangeVolcanoStatus(GameCore::RealismSettingTypes a0) {
        static Civ6SDK::GameCoreFunction<bool(__fastcall*)(GameCore::Game::RandomEvents*, GameCore::RealismSettingTypes)> f{
            "?ChangeVolcanoStatus@RandomEvents@Game@GameCore@@AEAA_NW4RealismSettingTypes@3@@Z", 0x23b610 };
        return f(this, a0);
    }

    // 0x23B890  CompilePossibleEvents(enum GameCore::RealismSettingTypes))
    void CompilePossibleEvents(GameCore::RealismSettingTypes a0) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Game::RandomEvents*, GameCore::RealismSettingTypes)> f{
            "?CompilePossibleEvents@RandomEvents@Game@GameCore@@AEAAXW4RealismSettingTypes@3@@Z", 0x23b890 };
        f(this, a0);
    }

    // 0x23C390  DamageGarrison(int, int, int, enum GameCore::RandomEventTypes, enum GameCore::Player)
    int DamageGarrison(int a0, int a1, int a2, GameCore::RandomEventTypes a3, GameCore::PlayerTypes& a4) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(GameCore::Game::RandomEvents*, int, int, int, GameCore::RandomEventTypes, GameCore::PlayerTypes&)> f{
            "?DamageGarrison@RandomEvents@Game@GameCore@@AEAAHHHHW4RandomEventTypes@3@AEAW4PlayerTypes@3@@Z", 0x23c390 };
        return f(this, a0, a1, a2, a3, a4);
    }

    // 0x23C500  DamageOuterDefenses(int, int, int, enum GameCore::RandomEventTypes, enum GameCore::Player)
    int DamageOuterDefenses(int a0, int a1, int a2, GameCore::RandomEventTypes a3, GameCore::PlayerTypes& a4) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(GameCore::Game::RandomEvents*, int, int, int, GameCore::RandomEventTypes, GameCore::PlayerTypes&)> f{
            "?DamageOuterDefenses@RandomEvents@Game@GameCore@@AEAAHHHHW4RandomEventTypes@3@AEAW4PlayerTypes@3@@Z", 0x23c500 };
        return f(this, a0, a1, a2, a3, a4);
    }

    // 0x23C690  DamageSpecifiedUnit(int, enum GameCore::RandomEventTypes, enum GameCore::PlayerTypes &, i)
    int DamageSpecifiedUnit(int a0, GameCore::RandomEventTypes a1, GameCore::PlayerTypes& a2, int a3, int a4) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(GameCore::Game::RandomEvents*, int, GameCore::RandomEventTypes, GameCore::PlayerTypes&, int, int)> f{
            "?DamageSpecifiedUnit@RandomEvents@Game@GameCore@@AEAAHHW4RandomEventTypes@3@AEAW4PlayerTypes@3@HH@Z", 0x23c690 };
        return f(this, a0, a1, a2, a3, a4);
    }

    // 0x23CA30  DamageUnit(int, enum GameCore::DomainTypes, int, int, enum GameCore::RandomEvent)
    int DamageUnit(int a0, GameCore::DomainTypes a1, int a2, int a3, GameCore::RandomEventTypes a4, GameCore::PlayerTypes& a5) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(GameCore::Game::RandomEvents*, int, GameCore::DomainTypes, int, int, GameCore::RandomEventTypes, GameCore::PlayerTypes&)> f{
            "?DamageUnit@RandomEvents@Game@GameCore@@AEAAHHW4DomainTypes@3@HHW4RandomEventTypes@3@AEAW4PlayerTypes@3@@Z", 0x23ca30 };
        return f(this, a0, a1, a2, a3, a4, a5);
    }

    // 0x23D200  DestroyCity(int, enum GameCore::PlayerTypes &))
    int DestroyCity(int a0, GameCore::PlayerTypes& a1) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(GameCore::Game::RandomEvents*, int, GameCore::PlayerTypes&)> f{
            "?DestroyCity@RandomEvents@Game@GameCore@@AEAAHHAEAW4PlayerTypes@3@@Z", 0x23d200 };
        return f(this, a0, a1);
    }

    // 0x23D2E0  DestroyImprovement(int, enum GameCore::PlayerTypes &))
    int DestroyImprovement(int a0, GameCore::PlayerTypes& a1) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(GameCore::Game::RandomEvents*, int, GameCore::PlayerTypes&)> f{
            "?DestroyImprovement@RandomEvents@Game@GameCore@@AEAAHHAEAW4PlayerTypes@3@@Z", 0x23d2e0 };
        return f(this, a0, a1);
    }

    // 0x23D450  DestroySpecifiedBuilding(int, enum GameCore::RandomEventTypes, enum GameCore::PlayerTypes &))
    int DestroySpecifiedBuilding(int a0, GameCore::RandomEventTypes a1, GameCore::PlayerTypes& a2) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(GameCore::Game::RandomEvents*, int, GameCore::RandomEventTypes, GameCore::PlayerTypes&)> f{
            "?DestroySpecifiedBuilding@RandomEvents@Game@GameCore@@AEAAHHW4RandomEventTypes@3@AEAW4PlayerTypes@3@@Z", 0x23d450 };
        return f(this, a0, a1, a2);
    }

    // 0x23D620  DestroySpecifiedImprovement(int, enum GameCore::RandomEventTypes, enum GameCore::PlayerTypes &))
    int DestroySpecifiedImprovement(int a0, GameCore::RandomEventTypes a1, GameCore::PlayerTypes& a2) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(GameCore::Game::RandomEvents*, int, GameCore::RandomEventTypes, GameCore::PlayerTypes&)> f{
            "?DestroySpecifiedImprovement@RandomEvents@Game@GameCore@@AEAAHHW4RandomEventTypes@3@AEAW4PlayerTypes@3@@Z", 0x23d620 };
        return f(this, a0, a1, a2);
    }

    // 0x23DC90  DoTurn()
    void DoTurn() {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Game::RandomEvents*)> f{
            "?DoTurn@RandomEvents@Game@GameCore@@UEAAXXZ", 0x23dc90 };
        f(this);
    }

    // 0x23E440  GetExpectedGameTurns(void) const)
    int GetExpectedGameTurns() const {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(const GameCore::Game::RandomEvents*)> f{
            "?GetExpectedGameTurns@RandomEvents@Game@GameCore@@QEBAHXZ", 0x23e440 };
        return f(this);
    }

    // 0x23E500  GetFrequency(enum GameCore::RealismSettingTypes, enum GameCore::RandomEventTypes) )
    float GetFrequency(GameCore::RealismSettingTypes a0, GameCore::RandomEventTypes a1) const {
        static Civ6SDK::GameCoreFunction<float(__fastcall*)(const GameCore::Game::RandomEvents*, GameCore::RealismSettingTypes, GameCore::RandomEventTypes)> f{
            "?GetFrequency@RandomEvents@Game@GameCore@@QEBAMW4RealismSettingTypes@3@W4RandomEventTypes@3@@Z", 0x23e500 };
        return f(this, a0, a1);
    }

    // 0x23EED0  IsPossibleToTriggerEventForTile(enum GameCore::PlayerTypes, int) const)
    bool IsPossibleToTriggerEventForTile(GameCore::PlayerTypes a0, int a1) const {
        static Civ6SDK::GameCoreFunction<bool(__fastcall*)(const GameCore::Game::RandomEvents*, GameCore::PlayerTypes, int)> f{
            "?IsPossibleToTriggerEventForTile@RandomEvents@Game@GameCore@@QEBA_NW4PlayerTypes@3@H@Z", 0x23eed0 };
        return f(this, a0, a1);
    }

    // 0x23F020  KillCivilian(int, enum GameCore::RandomEventTypes, enum GameCore::PlayerTypes &))
    int KillCivilian(int a0, GameCore::RandomEventTypes a1, GameCore::PlayerTypes& a2) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(GameCore::Game::RandomEvents*, int, GameCore::RandomEventTypes, GameCore::PlayerTypes&)> f{
            "?KillCivilian@RandomEvents@Game@GameCore@@AEAAHHW4RandomEventTypes@3@AEAW4PlayerTypes@3@@Z", 0x23f020 };
        return f(this, a0, a1, a2);
    }

    // 0x23F260  LogPossibleEvents(enum GameCore::RealismSettingTypes))
    void LogPossibleEvents(GameCore::RealismSettingTypes a0) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Game::RandomEvents*, GameCore::RealismSettingTypes)> f{
            "?LogPossibleEvents@RandomEvents@Game@GameCore@@AEAAXW4RealismSettingTypes@3@@Z", 0x23f260 };
        f(this, a0);
    }

    // 0x23F5C0  LosePopulation(int, enum GameCore::PlayerTypes &))
    int LosePopulation(int a0, GameCore::PlayerTypes& a1) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(GameCore::Game::RandomEvents*, int, GameCore::PlayerTypes&)> f{
            "?LosePopulation@RandomEvents@Game@GameCore@@AEAAHHAEAW4PlayerTypes@3@@Z", 0x23f5c0 };
        return f(this, a0, a1);
    }

    // 0x23F660  PillageBuilding(int, enum GameCore::PlayerTypes &))
    int PillageBuilding(int a0, GameCore::PlayerTypes& a1) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(GameCore::Game::RandomEvents*, int, GameCore::PlayerTypes&)> f{
            "?PillageBuilding@RandomEvents@Game@GameCore@@AEAAHHAEAW4PlayerTypes@3@@Z", 0x23f660 };
        return f(this, a0, a1);
    }

    // 0x23F860  PillageDistrict(int, enum GameCore::PlayerTypes &))
    int PillageDistrict(int a0, GameCore::PlayerTypes& a1) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(GameCore::Game::RandomEvents*, int, GameCore::PlayerTypes&)> f{
            "?PillageDistrict@RandomEvents@Game@GameCore@@AEAAHHAEAW4PlayerTypes@3@@Z", 0x23f860 };
        return f(this, a0, a1);
    }

    // 0x23FAE0  PillageDistrict(int))
    int PillageDistrict(int a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(GameCore::Game::RandomEvents*, int)> f{
            "?PillageDistrict@RandomEvents@Game@GameCore@@QEAAHH@Z", 0x23fae0 };
        return f(this, a0);
    }

    // 0x23FB00  PillageImprovement(int, enum GameCore::PlayerTypes &))
    int PillageImprovement(int a0, GameCore::PlayerTypes& a1) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(GameCore::Game::RandomEvents*, int, GameCore::PlayerTypes&)> f{
            "?PillageImprovement@RandomEvents@Game@GameCore@@AEAAHHAEAW4PlayerTypes@3@@Z", 0x23fb00 };
        return f(this, a0, a1);
    }

    // 0x23FC10  PillageImprovement(int))
    int PillageImprovement(int a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(GameCore::Game::RandomEvents*, int)> f{
            "?PillageImprovement@RandomEvents@Game@GameCore@@QEAAHH@Z", 0x23fc10 };
        return f(this, a0);
    }

    // 0x23FC30  PillageSpecifiedDistrict(int, enum GameCore::RandomEventTypes, enum GameCore::PlayerTypes &))
    int PillageSpecifiedDistrict(int a0, GameCore::RandomEventTypes a1, GameCore::PlayerTypes& a2) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(GameCore::Game::RandomEvents*, int, GameCore::RandomEventTypes, GameCore::PlayerTypes&)> f{
            "?PillageSpecifiedDistrict@RandomEvents@Game@GameCore@@AEAAHHW4RandomEventTypes@3@AEAW4PlayerTypes@3@@Z", 0x23fc30 };
        return f(this, a0, a1, a2);
    }

    // 0x23FED0  PillageSpecifiedImprovement(int, enum GameCore::RandomEventTypes, enum GameCore::PlayerTypes &))
    int PillageSpecifiedImprovement(int a0, GameCore::RandomEventTypes a1, GameCore::PlayerTypes& a2) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(GameCore::Game::RandomEvents*, int, GameCore::RandomEventTypes, GameCore::PlayerTypes&)> f{
            "?PillageSpecifiedImprovement@RandomEvents@Game@GameCore@@AEAAHHW4RandomEventTypes@3@AEAW4PlayerTypes@3@@Z", 0x23fed0 };
        return f(this, a0, a1, a2);
    }

    // 0x2401f0  Reset()
    void Reset() {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Game::RandomEvents*)> f{
            "?Reset@RandomEvents@Game@GameCore@@UEAAXXZ", 0x2401f0 };
        f(this);
    }

    // 0x240330  SetRealism(enum GameCore::RealismSettingTypes))
    void SetRealism(GameCore::RealismSettingTypes a0) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Game::RandomEvents*, GameCore::RealismSettingTypes)> f{
            "?SetRealism@RandomEvents@Game@GameCore@@QEAAXW4RealismSettingTypes@3@@Z", 0x240330 };
        f(this, a0);
    }

    // 0x240370  SpreadEvent(int, enum GameCore::RandomEventTypes, enum GameCore::PlayerTypes &))
    int SpreadEvent(int a0, GameCore::RandomEventTypes a1, GameCore::PlayerTypes& a2) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(GameCore::Game::RandomEvents*, int, GameCore::RandomEventTypes, GameCore::PlayerTypes&)> f{
            "?SpreadEvent@RandomEvents@Game@GameCore@@AEAAHHW4RandomEventTypes@3@AEAW4PlayerTypes@3@@Z", 0x240370 };
        return f(this, a0, a1, a2);
    }
};

}  // namespace Game
}  // namespace GameCore

