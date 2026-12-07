#pragma once
// ============================================================================
// Civ6SDK/GameCore/Entities/AI/AICityBuild.h
//
// GameCore::AI::CityBuild —— 城市建造 AI（生产决策）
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
class CityBuild {
public:
    // 0x3DE1D0  AddPlayerAgenda(enum GameCore::AgendaTypes))
    void AddPlayerAgenda(GameCore::AgendaTypes a0) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::AI::CityBuild*, GameCore::AgendaTypes)> f{
            "?AddPlayerAgenda@CityBuild@AI@GameCore@@QEAAXW4AgendaTypes@3@@Z", 0x3de1d0 };
        f(this, a0);
    }

    // 0x3DE250  AnalyzeCityPlots()
    void AnalyzeCityPlots() {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::AI::CityBuild*)> f{
            "?AnalyzeCityPlots@CityBuild@AI@GameCore@@AEAAXXZ", 0x3de250 };
        f(this);
    }

    // 0x3DE500  AnalyzeTerrain()
    void AnalyzeTerrain() {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::AI::CityBuild*)> f{
            "?AnalyzeTerrain@CityBuild@AI@GameCore@@AEAAXXZ", 0x3de500 };
        f(this);
    }

    // 0x3DE840  AssignDefender(class GameCore::Unit::Instance *))
    void AssignDefender(GameCore::Unit::Instance* a0) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::AI::CityBuild*, GameCore::Unit::Instance*)> f{
            "?AssignDefender@CityBuild@AI@GameCore@@QEAAXPEAVInstance@Unit@3@@Z", 0x3de840 };
        f(this, a0);
    }

    // 0x3DED70  BuildProject(enum GameCore::ProjectTypes, class FixedPointT<8>))
    bool BuildProject(GameCore::ProjectTypes a0, Types::FixedPointT<8> a1) {
        static Civ6SDK::GameCoreFunction<bool(__fastcall*)(GameCore::AI::CityBuild*, GameCore::ProjectTypes, Types::FixedPointT<8>)> f{
            "?BuildProject@CityBuild@AI@GameCore@@QEAA_NW4ProjectTypes@3@V?$FixedPointT@$07@@@Z", 0x3ded70 };
        return f(this, a0, a1);
    }

    // 0x3DEEC0  BuildUnit(enum GameCore::UnitTypes, class FixedPointT<8>))
    bool BuildUnit(GameCore::UnitTypes a0, Types::FixedPointT<8> a1) {
        static Civ6SDK::GameCoreFunction<bool(__fastcall*)(GameCore::AI::CityBuild*, GameCore::UnitTypes, Types::FixedPointT<8>)> f{
            "?BuildUnit@CityBuild@AI@GameCore@@QEAA_NW4UnitTypes@3@V?$FixedPointT@$07@@@Z", 0x3deec0 };
        return f(this, a0, a1);
    }

    // 0x3DF080  CalculateDefendersNeeded()
    void CalculateDefendersNeeded() {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::AI::CityBuild*)> f{
            "?CalculateDefendersNeeded@CityBuild@AI@GameCore@@AEAAXXZ", 0x3df080 };
        f(this);
    }

    // 0x3DF7A0  CalculateDistrictValues()
    void CalculateDistrictValues() {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::AI::CityBuild*)> f{
            "?CalculateDistrictValues@CityBuild@AI@GameCore@@AEAAXXZ", 0x3df7a0 };
        f(this);
    }

    // 0x3DFB80  CalculateFoodCurve()
    void CalculateFoodCurve() {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::AI::CityBuild*)> f{
            "?CalculateFoodCurve@CityBuild@AI@GameCore@@AEAAXXZ", 0x3dfb80 };
        f(this);
    }

    // 0x3E0360  CalculateYields()
    void CalculateYields() {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::AI::CityBuild*)> f{
            "?CalculateYields@CityBuild@AI@GameCore@@AEAAXXZ", 0x3e0360 };
        f(this);
    }

    // 0x3E07A0  CheckForDistrict()
    void CheckForDistrict() {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::AI::CityBuild*)> f{
            "?CheckForDistrict@CityBuild@AI@GameCore@@AEAAXXZ", 0x3e07a0 };
        f(this);
    }

    // 0x3E0A10  CheckForImprovement()
    void CheckForImprovement() {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::AI::CityBuild*)> f{
            "?CheckForImprovement@CityBuild@AI@GameCore@@AEAAXXZ", 0x3e0a10 };
        f(this);
    }

    // 0x3E0C30  CheckForThreat()
    void CheckForThreat() {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::AI::CityBuild*)> f{
            "?CheckForThreat@CityBuild@AI@GameCore@@AEAAXXZ", 0x3e0c30 };
        f(this);
    }

    // 0x3E0E40  CheckForUnitOrBuilding()
    void CheckForUnitOrBuilding() {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::AI::CityBuild*)> f{
            "?CheckForUnitOrBuilding@CityBuild@AI@GameCore@@AEAAXXZ", 0x3e0e40 };
        f(this);
    }

    // 0x3E11F0  CheckForWonder()
    void CheckForWonder() {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::AI::CityBuild*)> f{
            "?CheckForWonder@CityBuild@AI@GameCore@@AEAAXXZ", 0x3e11f0 };
        f(this);
    }

    // 0x3E1660  CheckGrowth()
    void CheckGrowth() {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::AI::CityBuild*)> f{
            "?CheckGrowth@CityBuild@AI@GameCore@@AEAAXXZ", 0x3e1660 };
        f(this);
    }

    // 0x3E17D0  DefensiveBuildsOnly(void) const)
    bool DefensiveBuildsOnly() const {
        static Civ6SDK::GameCoreFunction<bool(__fastcall*)(const GameCore::AI::CityBuild*)> f{
            "?DefensiveBuildsOnly@CityBuild@AI@GameCore@@QEBA_NXZ", 0x3e17d0 };
        return f(this);
    }

    // 0x3E1860  DesiresGarrison(class GameCore::Unit::Instance const *) const)
    bool DesiresGarrison(GameCore::Unit::Instance const* a0) const {
        static Civ6SDK::GameCoreFunction<bool(__fastcall*)(const GameCore::AI::CityBuild*, GameCore::Unit::Instance const*)> f{
            "?DesiresGarrison@CityBuild@AI@GameCore@@QEBA_NPEBVInstance@Unit@3@@Z", 0x3e1860 };
        return f(this, a0);
    }

    // 0x3E18F0  DoFoundCity()
    void DoFoundCity() {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::AI::CityBuild*)> f{
            "?DoFoundCity@CityBuild@AI@GameCore@@QEAAXXZ", 0x3e18f0 };
        f(this);
    }

    // 0x3E3FD0  GetBestBuilding(class FixedPointT<8> &, bool, bool) const)
    GameCore::BuildingTypes GetBestBuilding(Types::FixedPointT<8>& a0, bool a1, bool a2) const {
        static Civ6SDK::GameCoreFunction<GameCore::BuildingTypes(__fastcall*)(const GameCore::AI::CityBuild*, Types::FixedPointT<8>&, bool, bool)> f{
            "?GetBestBuilding@CityBuild@AI@GameCore@@AEBA?AW4BuildingTypes@3@AEAV?$FixedPointT@$07@@_N1@Z", 0x3e3fd0 };
        return f(this, a0, a1, a2);
    }

    // 0x3E5220  GetBestProject(class FixedPointT<8> &) const)
    GameCore::ProjectTypes GetBestProject(Types::FixedPointT<8>& a0) const {
        static Civ6SDK::GameCoreFunction<GameCore::ProjectTypes(__fastcall*)(const GameCore::AI::CityBuild*, Types::FixedPointT<8>&)> f{
            "?GetBestProject@CityBuild@AI@GameCore@@QEBA?AW4ProjectTypes@3@AEAV?$FixedPointT@$07@@@Z", 0x3e5220 };
        return f(this, a0);
    }

    // 0x3E5A50  GetBestUnitToBuild(enum GameCore::DomainTypes) const)
    GameCore::UnitTypes GetBestUnitToBuild(GameCore::DomainTypes a0) const {
        static Civ6SDK::GameCoreFunction<GameCore::UnitTypes(__fastcall*)(const GameCore::AI::CityBuild*, GameCore::DomainTypes)> f{
            "?GetBestUnitToBuild@CityBuild@AI@GameCore@@QEBA?AW4UnitTypes@3@W4DomainTypes@3@@Z", 0x3e5a50 };
        return f(this, a0);
    }

    // 0x3E5DA0  Initialize(class GameCore::City::Instance *, bool))
    void Initialize(GameCore::City::Instance* a0, bool a1) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::AI::CityBuild*, GameCore::City::Instance*, bool)> f{
            "?Initialize@CityBuild@AI@GameCore@@QEAAXPEAVInstance@City@3@_N@Z", 0x3e5da0 };
        f(this, a0, a1);
    }

    // 0x3E6A40  InitializeLists()
    void InitializeLists() {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::AI::CityBuild*)> f{
            "?InitializeLists@CityBuild@AI@GameCore@@QEAAXXZ", 0x3e6a40 };
        f(this);
    }

    // 0x3E6C10  InitializePlotAnalyzers()
    void InitializePlotAnalyzers() {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::AI::CityBuild*)> f{
            "?InitializePlotAnalyzers@CityBuild@AI@GameCore@@AEAAXXZ", 0x3e6c10 };
        f(this);
    }

    // 0x3E6E40  InitializePostLoad()
    void InitializePostLoad() {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::AI::CityBuild*)> f{
            "?InitializePostLoad@CityBuild@AI@GameCore@@QEAAXXZ", 0x3e6e40 };
        f(this);
    }

    // 0x3E6EA0  LogAnalyzedPlots()
    void LogAnalyzedPlots() {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::AI::CityBuild*)> f{
            "?LogAnalyzedPlots@CityBuild@AI@GameCore@@AEAAXXZ", 0x3e6ea0 };
        f(this);
    }

    // 0x3E7440  OddsOfBuilding(enum GameCore::BuildingTypes, int) const)
    Types::FixedPointT<8> OddsOfBuilding(GameCore::BuildingTypes a0, int a1) const {
        static Civ6SDK::GameCoreFunction<Types::FixedPointT<8>(__fastcall*)(const GameCore::AI::CityBuild*, GameCore::BuildingTypes, int)> f{
            "?OddsOfBuilding@CityBuild@AI@GameCore@@QEBA?AV?$FixedPointT@$07@@W4BuildingTypes@3@H@Z", 0x3e7440 };
        return f(this, a0, a1);
    }

    // 0x3E7540  OddsOfBuilding(enum GameCore::UnitTypes, int) const)
    Types::FixedPointT<8> OddsOfBuilding(GameCore::UnitTypes a0, int a1) const {
        static Civ6SDK::GameCoreFunction<Types::FixedPointT<8>(__fastcall*)(const GameCore::AI::CityBuild*, GameCore::UnitTypes, int)> f{
            "?OddsOfBuilding@CityBuild@AI@GameCore@@QEBA?AV?$FixedPointT@$07@@W4UnitTypes@3@H@Z", 0x3e7540 };
        return f(this, a0, a1);
    }

    // 0x3E7690  PostAutoArchiveCreate()
    void PostAutoArchiveCreate() {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::AI::CityBuild*)> f{
            "?PostAutoArchiveCreate@CityBuild@AI@GameCore@@QEAAXXZ", 0x3e7690 };
        f(this);
    }

    // 0x3E7A50  QueueNextBuild()
    void QueueNextBuild() {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::AI::CityBuild*)> f{
            "?QueueNextBuild@CityBuild@AI@GameCore@@QEAAXXZ", 0x3e7a50 };
        f(this);
    }

    // 0x3E8EF0  ReconsiderDistrictConstruction(enum GameCore::DistrictTypes))
    void ReconsiderDistrictConstruction(GameCore::DistrictTypes a0) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::AI::CityBuild*, GameCore::DistrictTypes)> f{
            "?ReconsiderDistrictConstruction@CityBuild@AI@GameCore@@AEAAXW4DistrictTypes@3@@Z", 0x3e8ef0 };
        f(this, a0);
    }

    // 0x3E8FA0  ReconsiderWonderConstruction(class GameCore::City::Instance *, enum GameCore::BuildingTypes))
    void ReconsiderWonderConstruction(GameCore::City::Instance* a0, GameCore::BuildingTypes a1) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::AI::CityBuild*, GameCore::City::Instance*, GameCore::BuildingTypes)> f{
            "?ReconsiderWonderConstruction@CityBuild@AI@GameCore@@AEAAXPEAVInstance@City@3@W4BuildingTypes@3@@Z", 0x3e8fa0 };
        f(this, a0, a1);
    }

    // 0x3E90A0  ReleaseReservation(int, unsigned int))
    void ReleaseReservation(int a0, unsigned int a1) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::AI::CityBuild*, int, unsigned int)> f{
            "?ReleaseReservation@CityBuild@AI@GameCore@@QEAAXHI@Z", 0x3e90a0 };
        f(this, a0, a1);
    }

    // 0x3E9A10  UpdateBuildQueueForThreat()
    void UpdateBuildQueueForThreat() {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::AI::CityBuild*)> f{
            "?UpdateBuildQueueForThreat@CityBuild@AI@GameCore@@AEAAXXZ", 0x3e9a10 };
        f(this);
    }

    // 0x3EA250  UpdateWorkingContract()
    void UpdateWorkingContract() {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::AI::CityBuild*)> f{
            "?UpdateWorkingContract@CityBuild@AI@GameCore@@AEAAXXZ", 0x3ea250 };
        f(this);
    }

    // 0x3EA740  YieldAdvantage(enum GameCore::YieldTypes, bool) const)
    Types::FixedPointT<8> YieldAdvantage(GameCore::YieldTypes a0, bool a1) const {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(const GameCore::AI::CityBuild*, GameCore::YieldTypes, bool, Types::FixedPointT<8>*)> f{
            "?YieldAdvantage@CityBuild@AI@GameCore@@QEBA?AV?$FixedPointT@$07@@W4YieldTypes@3@_N@Z", 0x3ea740 };
        Types::FixedPointT<8> out{};
        f(this, a0, a1, &out);
        return out;
    }
};

}  // namespace AI
}  // namespace GameCore

