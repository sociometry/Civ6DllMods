#pragma once
// ============================================================================
// Civ6SDK/GameCore/Entities/AI/AITactical.h
//
// GameCore::AI::Tactical —— 战术 AI（战斗决策）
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
namespace AI {
class Tactical {
public:
    // 0x502690  AddPlayerAgenda(enum GameCore::AgendaTypes))
    void AddPlayerAgenda(GameCore::AgendaTypes a0) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::AI::Tactical*, GameCore::AgendaTypes)> f{
            "?AddPlayerAgenda@Tactical@AI@GameCore@@QEAAXW4AgendaTypes@3@@Z", 0x502690 };
        f(this, a0);
    }

    // 0x5026F0  AssignMoves()
    void AssignMoves() {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::AI::Tactical*)> f{
            "?AssignMoves@Tactical@AI@GameCore@@AEAAXXZ", 0x5026f0 };
        f(this);
    }

    // 0x504950  ExecuteChaseTargetMoves()
    void ExecuteChaseTargetMoves() {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::AI::Tactical*)> f{
            "?ExecuteChaseTargetMoves@Tactical@AI@GameCore@@AEAAXXZ", 0x504950 };
        f(this);
    }

    // 0x504EF0  ExecuteCoastalRaids()
    void ExecuteCoastalRaids() {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::AI::Tactical*)> f{
            "?ExecuteCoastalRaids@Tactical@AI@GameCore@@AEAAXXZ", 0x504ef0 };
        f(this);
    }

    // 0x5050E0  ExecuteHealMoves()
    void ExecuteHealMoves() {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::AI::Tactical*)> f{
            "?ExecuteHealMoves@Tactical@AI@GameCore@@AEAAXXZ", 0x5050e0 };
        f(this);
    }

    // 0x5054F0  ExecuteLeaderFormationMoves()
    void ExecuteLeaderFormationMoves() {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::AI::Tactical*)> f{
            "?ExecuteLeaderFormationMoves@Tactical@AI@GameCore@@AEAAXXZ", 0x5054f0 };
        f(this);
    }

    // 0x505740  ExecuteMakeFormationMoves()
    void ExecuteMakeFormationMoves() {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::AI::Tactical*)> f{
            "?ExecuteMakeFormationMoves@Tactical@AI@GameCore@@AEAAXXZ", 0x505740 };
        f(this);
    }

    // 0x505A20  ExecuteMovesToSafety()
    void ExecuteMovesToSafety() {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::AI::Tactical*)> f{
            "?ExecuteMovesToSafety@Tactical@AI@GameCore@@AEAAXXZ", 0x505a20 };
        f(this);
    }

    // 0x5062F0  ExecutePromotions()
    void ExecutePromotions() {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::AI::Tactical*)> f{
            "?ExecutePromotions@Tactical@AI@GameCore@@AEAAXXZ", 0x5062f0 };
        f(this);
    }

    // 0x506FD0  GatherUnitMoveList()
    void GatherUnitMoveList() {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::AI::Tactical*)> f{
            "?GatherUnitMoveList@Tactical@AI@GameCore@@AEAAXXZ", 0x506fd0 };
        f(this);
    }

    // 0x507120  InitArchive()
    void InitArchive() {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::AI::Tactical*)> f{
            "?InitArchive@Tactical@AI@GameCore@@AEAAXXZ", 0x507120 };
        f(this);
    }

    // 0x5071D0  Initialize(class GameCore::Player::Instance *))
    bool Initialize(GameCore::Player::Instance* a0) {
        static Civ6SDK::GameCoreFunction<bool(__fastcall*)(GameCore::AI::Tactical*, GameCore::Player::Instance*)> f{
            "?Initialize@Tactical@AI@GameCore@@QEAA_NPEAVInstance@Player@3@@Z", 0x5071d0 };
        return f(this, a0);
    }

    // 0x508840  PlotAirAssaultMoves()
    void PlotAirAssaultMoves() {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::AI::Tactical*)> f{
            "?PlotAirAssaultMoves@Tactical@AI@GameCore@@AEAAXXZ", 0x508840 };
        f(this);
    }

    // 0x508cb0  PlotAirDeployMoves()
    void PlotAirDeployMoves() {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::AI::Tactical*)> f{
            "?PlotAirDeployMoves@Tactical@AI@GameCore@@AEAAXXZ", 0x508cb0 };
        f(this);
    }

    // 0x508FF0  PlotAirRebaseMoves()
    void PlotAirRebaseMoves() {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::AI::Tactical*)> f{
            "?PlotAirRebaseMoves@Tactical@AI@GameCore@@AEAAXXZ", 0x508ff0 };
        f(this);
    }

    // 0x5096C0  PlotAttackDistrictMoves()
    void PlotAttackDistrictMoves() {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::AI::Tactical*)> f{
            "?PlotAttackDistrictMoves@Tactical@AI@GameCore@@AEAAXXZ", 0x5096c0 };
        f(this);
    }

    // 0x50A1A0  PlotBarbarianCampMoves()
    void PlotBarbarianCampMoves() {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::AI::Tactical*)> f{
            "?PlotBarbarianCampMoves@Tactical@AI@GameCore@@AEAAXXZ", 0x50a1a0 };
        f(this);
    }

    // 0x50A3C0  PlotBarbarianRampageMoves()
    void PlotBarbarianRampageMoves() {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::AI::Tactical*)> f{
            "?PlotBarbarianRampageMoves@Tactical@AI@GameCore@@AEAAXXZ", 0x50a3c0 };
        f(this);
    }

    // 0x50A890  PlotCampDefenseMoves()
    void PlotCampDefenseMoves() {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::AI::Tactical*)> f{
            "?PlotCampDefenseMoves@Tactical@AI@GameCore@@AEAAXXZ", 0x50a890 };
        f(this);
    }

    // 0x50AAA0  PlotCivilianAttackMoves()
    void PlotCivilianAttackMoves() {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::AI::Tactical*)> f{
            "?PlotCivilianAttackMoves@Tactical@AI@GameCore@@AEAAXXZ", 0x50aaa0 };
        f(this);
    }

    // 0x50AD00  PlotCoastalRaids()
    void PlotCoastalRaids() {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::AI::Tactical*)> f{
            "?PlotCoastalRaids@Tactical@AI@GameCore@@AEAAXXZ", 0x50ad00 };
        f(this);
    }

    // 0x50B0A0  PlotGoodyHutMoves()
    void PlotGoodyHutMoves() {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::AI::Tactical*)> f{
            "?PlotGoodyHutMoves@Tactical@AI@GameCore@@AEAAXXZ", 0x50b0a0 };
        f(this);
    }

    // 0x50B2C0  PlotHealMoves()
    void PlotHealMoves() {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::AI::Tactical*)> f{
            "?PlotHealMoves@Tactical@AI@GameCore@@AEAAXXZ", 0x50b2c0 };
        f(this);
    }

    // 0x50B550  PlotLeaderFormationMoves()
    void PlotLeaderFormationMoves() {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::AI::Tactical*)> f{
            "?PlotLeaderFormationMoves@Tactical@AI@GameCore@@AEAAXXZ", 0x50b550 };
        f(this);
    }

    // 0x50B9E0  PlotMakeFormationMoves()
    void PlotMakeFormationMoves() {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::AI::Tactical*)> f{
            "?PlotMakeFormationMoves@Tactical@AI@GameCore@@AEAAXXZ", 0x50b9e0 };
        f(this);
    }

    // 0x50BD00  PlotMoveToSafety()
    void PlotMoveToSafety() {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::AI::Tactical*)> f{
            "?PlotMoveToSafety@Tactical@AI@GameCore@@AEAAXXZ", 0x50bd00 };
        f(this);
    }

    // 0x50C1E0  PlotPlunderTrader()
    void PlotPlunderTrader() {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::AI::Tactical*)> f{
            "?PlotPlunderTrader@Tactical@AI@GameCore@@AEAAXXZ", 0x50c1e0 };
        f(this);
    }

    // 0x50C3E0  PlotPromotionMoves()
    void PlotPromotionMoves() {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::AI::Tactical*)> f{
            "?PlotPromotionMoves@Tactical@AI@GameCore@@AEAAXXZ", 0x50c3e0 };
        f(this);
    }

    // 0x50C630  PlotSupportFormationMoves()
    void PlotSupportFormationMoves() {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::AI::Tactical*)> f{
            "?PlotSupportFormationMoves@Tactical@AI@GameCore@@AEAAXXZ", 0x50c630 };
        f(this);
    }

    // 0x50CD30  PlotWanderMoves()
    void PlotWanderMoves() {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::AI::Tactical*)> f{
            "?PlotWanderMoves@Tactical@AI@GameCore@@AEAAXXZ", 0x50cd30 };
        f(this);
    }

    // 0x50D160  PlotWanderNearCampMoves()
    void PlotWanderNearCampMoves() {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::AI::Tactical*)> f{
            "?PlotWanderNearCampMoves@Tactical@AI@GameCore@@AEAAXXZ", 0x50d160 };
        f(this);
    }

    // 0x50D6C0  PlotWanderNearCityMoves()
    void PlotWanderNearCityMoves() {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::AI::Tactical*)> f{
            "?PlotWanderNearCityMoves@Tactical@AI@GameCore@@AEAAXXZ", 0x50d6c0 };
        f(this);
    }

    // 0x50DD70  PlotZombieHordeMoves()
    void PlotZombieHordeMoves() {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::AI::Tactical*)> f{
            "?PlotZombieHordeMoves@Tactical@AI@GameCore@@AEAAXXZ", 0x50dd70 };
        f(this);
    }

    // 0x50E720  RecruitUnits()
    void RecruitUnits() {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::AI::Tactical*)> f{
            "?RecruitUnits@Tactical@AI@GameCore@@AEAAXXZ", 0x50e720 };
        f(this);
    }

    // 0x50E7A0  RemoveUnitFromTurnList(unsigned int))
    void RemoveUnitFromTurnList(unsigned int a0) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::AI::Tactical*, unsigned int)> f{
            "?RemoveUnitFromTurnList@Tactical@AI@GameCore@@AEAAXI@Z", 0x50e7a0 };
        f(this, a0);
    }

    // 0x50EF60  Uninitialize()
    void Uninitialize() {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::AI::Tactical*)> f{
            "?Uninitialize@Tactical@AI@GameCore@@QEAAXXZ", 0x50ef60 };
        f(this);
    }
};

}  // namespace AI
}  // namespace GameCore

