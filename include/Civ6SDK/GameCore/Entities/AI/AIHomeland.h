#pragma once
// ============================================================================
// Civ6SDK/GameCore/Entities/AI/AIHomeland.h
//
// GameCore::AI::Homeland —— 本土防御 AI —— 36/39 = 92%
//
// 签名来自 GameCore_XP2_FinalRelease.map，用 tools/rva_to_symbol.exe
// 确认在 Loader 符号库中存在。只收两者都有的。
// ============================================================================

#include "Civ6SDK/GameCore/Entities/Common.h"

struct lua_State;

namespace GameCore {
namespace AI {
class Homeland {
public:
    // 0x4BAB70  AddPlayerAgenda(enum GameCore::AgendaTypes))
    void AddPlayerAgenda(GameCore::AgendaTypes a0) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::AI::Homeland*, GameCore::AgendaTypes)> f{
            "?AddPlayerAgenda@Homeland@AI@GameCore@@QEAAXW4AgendaTypes@3@@Z", 0x4bab70 };
        f(this, a0);
    }

    // 0x4BABD0  AssignMoves()
    void AssignMoves() {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::AI::Homeland*)> f{
            "?AssignMoves@Homeland@AI@GameCore@@AEAAXXZ", 0x4babd0 };
        f(this);
    }

    // 0x4BB180  ExecuteCurrentMoves()
    void ExecuteCurrentMoves() {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::AI::Homeland*)> f{
            "?ExecuteCurrentMoves@Homeland@AI@GameCore@@AEAAXXZ", 0x4bb180 };
        f(this);
    }

    // 0x4BC690  Initialize(class GameCore::Player::Instance *))
    bool Initialize(GameCore::Player::Instance* a0) {
        static Civ6SDK::GameCoreFunction<bool(__fastcall*)(GameCore::AI::Homeland*, GameCore::Player::Instance*)> f{
            "?Initialize@Homeland@AI@GameCore@@QEAA_NPEAVInstance@Player@3@@Z", 0x4bc690 };
        return f(this, a0);
    }

    // 0x4BD120  PlotBuilderResourceGrab()
    void PlotBuilderResourceGrab() {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::AI::Homeland*)> f{
            "?PlotBuilderResourceGrab@Homeland@AI@GameCore@@AEAAXXZ", 0x4bd120 };
        f(this);
    }

    // 0x4BD820  PlotEndTurnMoves()
    void PlotEndTurnMoves() {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::AI::Homeland*)> f{
            "?PlotEndTurnMoves@Homeland@AI@GameCore@@AEAAXXZ", 0x4bd820 };
        f(this);
    }

    // 0x4BDB10  PlotExplorerMoves(bool))
    void PlotExplorerMoves(bool a0) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::AI::Homeland*, bool)> f{
            "?PlotExplorerMoves@Homeland@AI@GameCore@@AEAAX_N@Z", 0x4bdb10 };
        f(this, a0);
    }

    // 0x4BDF80  PlotFirstTurnSettlerMoves()
    void PlotFirstTurnSettlerMoves() {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::AI::Homeland*)> f{
            "?PlotFirstTurnSettlerMoves@Homeland@AI@GameCore@@AEAAXXZ", 0x4bdf80 };
        f(this);
    }

    // 0x4BEC80  PlotFoundNationalPark()
    void PlotFoundNationalPark() {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::AI::Homeland*)> f{
            "?PlotFoundNationalPark@Homeland@AI@GameCore@@AEAAXXZ", 0x4bec80 };
        f(this);
    }

    // 0x4BF100  PlotGoodyHutMoves()
    void PlotGoodyHutMoves() {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::AI::Homeland*)> f{
            "?PlotGoodyHutMoves@Homeland@AI@GameCore@@AEAAXXZ", 0x4bf100 };
        f(this);
    }

    // 0x4BF620  PlotGreatPersonMoves()
    void PlotGreatPersonMoves() {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::AI::Homeland*)> f{
            "?PlotGreatPersonMoves@Homeland@AI@GameCore@@AEAAXXZ", 0x4bf620 };
        f(this);
    }

    // 0x4BF960  PlotMissionaryMoves()
    void PlotMissionaryMoves() {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::AI::Homeland*)> f{
            "?PlotMissionaryMoves@Homeland@AI@GameCore@@AEAAXXZ", 0x4bf960 };
        f(this);
    }

    // 0x4C0210  PlotMoveToSafety()
    void PlotMoveToSafety() {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::AI::Homeland*)> f{
            "?PlotMoveToSafety@Homeland@AI@GameCore@@AEAAXXZ", 0x4c0210 };
        f(this);
    }

    // 0x4C0510  PlotPlunderTraderMoves()
    void PlotPlunderTraderMoves() {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::AI::Homeland*)> f{
            "?PlotPlunderTraderMoves@Homeland@AI@GameCore@@AEAAXXZ", 0x4c0510 };
        f(this);
    }

    // 0x4C09E0  PlotPromotionMoves()
    void PlotPromotionMoves() {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::AI::Homeland*)> f{
            "?PlotPromotionMoves@Homeland@AI@GameCore@@AEAAXXZ", 0x4c09e0 };
        f(this);
    }

    // 0x4C0F90  PlotReligiousCombatMoves()
    void PlotReligiousCombatMoves() {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::AI::Homeland*)> f{
            "?PlotReligiousCombatMoves@Homeland@AI@GameCore@@AEAAXXZ", 0x4c0f90 };
        f(this);
    }

    // 0x4C1600  PlotReligiousHealMoves()
    void PlotReligiousHealMoves() {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::AI::Homeland*)> f{
            "?PlotReligiousHealMoves@Homeland@AI@GameCore@@AEAAXXZ", 0x4c1600 };
        f(this);
    }

    // 0x4C1F30  PlotRockbandMoves()
    void PlotRockbandMoves() {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::AI::Homeland*)> f{
            "?PlotRockbandMoves@Homeland@AI@GameCore@@AEAAXXZ", 0x4c1f30 };
        f(this);
    }

    // 0x4C2510  PlotSupportFormationMoves()
    void PlotSupportFormationMoves() {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::AI::Homeland*)> f{
            "?PlotSupportFormationMoves@Homeland@AI@GameCore@@AEAAXXZ", 0x4c2510 };
        f(this);
    }

    // 0x4C2BF0  PlotUnescortedCivilianAttackMoves()
    void PlotUnescortedCivilianAttackMoves() {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::AI::Homeland*)> f{
            "?PlotUnescortedCivilianAttackMoves@Homeland@AI@GameCore@@AEAAXXZ", 0x4c2bf0 };
        f(this);
    }

    // 0x4C2FD0  PlotWanderMoves()
    void PlotWanderMoves() {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::AI::Homeland*)> f{
            "?PlotWanderMoves@Homeland@AI@GameCore@@AEAAXXZ", 0x4c2fd0 };
        f(this);
    }

    // 0x4C3800  RecruitUnits()
    void RecruitUnits() {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::AI::Homeland*)> f{
            "?RecruitUnits@Homeland@AI@GameCore@@AEAAXXZ", 0x4c3800 };
        f(this);
    }

    // 0x4C3CC0  Uninitialize()
    void Uninitialize() {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::AI::Homeland*)> f{
            "?Uninitialize@Homeland@AI@GameCore@@QEAAXXZ", 0x4c3cc0 };
        f(this);
    }
};

}  // namespace AI
}  // namespace GameCore

