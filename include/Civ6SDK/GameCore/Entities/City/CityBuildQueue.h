#pragma once
// ============================================================================
// Civ6SDK/GameCore/Entities/City/CityBuildQueue.h
//
// GameCore::City::BuildQueue —— 城市生产队列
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
namespace City {
class BuildQueue {
public:
    // 0x0F5030  AddDistrictBuildingModifier(enum GameCore::DistrictTypes, int))
    void AddDistrictBuildingModifier(GameCore::DistrictTypes a0, int a1) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::City::BuildQueue*, GameCore::DistrictTypes, int)> f{
            "?AddDistrictBuildingModifier@BuildQueue@City@GameCore@@QEAAXW4DistrictTypes@3@H@Z", 0x0F5030 };
        f(this, a0, a1);
    }

    // 0x0F5080  AddProgress(class FixedPointT<8>, class FixedPointT<8>, bool))
    void AddProgress(Types::FixedPointT<8> a0, Types::FixedPointT<8> a1, bool a2) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::City::BuildQueue*, Types::FixedPointT<8>, Types::FixedPointT<8>, bool)> f{
            "?AddProgress@BuildQueue@City@GameCore@@QEAAXV?$FixedPointT@$07@@0_N@Z", 0x0F5080 };
        f(this, a0, a1, a2);
    }

    // 0x0F5520  AddProgress(class FixedPointT<8>))
    void AddProgress(Types::FixedPointT<8> a0) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::City::BuildQueue*, Types::FixedPointT<8>)> f{
            "?AddProgress@BuildQueue@City@GameCore@@QEAAXV?$FixedPointT@$07@@@Z", 0x0F5520 };
        f(this, a0);
    }

    // 0x0F5550  AddSalvageProgress(class FixedPointT<8>))
    void AddSalvageProgress(Types::FixedPointT<8> a0) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::City::BuildQueue*, Types::FixedPointT<8>)> f{
            "?AddSalvageProgress@BuildQueue@City@GameCore@@QEAAXV?$FixedPointT@$07@@@Z", 0x0F5550 };
        f(this, a0);
    }

    // 0x0FAC80  ChangeExtraUnitCopyTag(class std::basic_string<char, struct std::char_traits<char>, class st)
    void ChangeExtraUnitCopyTag(std::string a0, int a1) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::City::BuildQueue*, std::string, int)> f{
            "?ChangeExtraUnitCopyTag@BuildQueue@City@GameCore@@QEAAXV?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@H@Z", 0x0FAC80 };
        f(this, a0, a1);
    }

    // 0x949770  ChangeProductionModifier(enum GameCore::ProjectTypes, int))
    void ChangeProductionModifier(GameCore::ProjectTypes a0, int a1) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::City::BuildQueue*, GameCore::ProjectTypes, int)> f{
            "?ChangeProductionModifier@BuildQueue@City@GameCore@@QEAAXW4ProjectTypes@3@H@Z", 0x949770 };
        f(this, a0, a1);
    }

    // 0x0FADA0  CheckActiveProduction()
    void CheckActiveProduction() {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::City::BuildQueue*)> f{
            "?CheckActiveProduction@BuildQueue@City@GameCore@@QEAAXXZ", 0x0FADA0 };
        f(this);
    }

    // 0x0FB940  CheckProduction()
    void CheckProduction() {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::City::BuildQueue*)> f{
            "?CheckProduction@BuildQueue@City@GameCore@@QEAAXXZ", 0x0FB940 };
        f(this);
    }

    // 0x0FB9B0  Clear()
    void Clear() {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::City::BuildQueue*)> f{
            "?Clear@BuildQueue@City@GameCore@@QEAAXXZ", 0x0FB9B0 };
        f(this);
    }

    // 0x0FC330  DoBuilds()
    void DoBuilds() {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::City::BuildQueue*)> f{
            "?DoBuilds@BuildQueue@City@GameCore@@QEAAXXZ", 0x0FC330 };
        f(this);
    }

    // 0x0FC5D0  DoNewFrontCheck()
    bool DoNewFrontCheck() {
        static Civ6SDK::GameCoreFunction<bool(__fastcall*)(GameCore::City::BuildQueue*)> f{
            "?DoNewFrontCheck@BuildQueue@City@GameCore@@IEAA_NXZ", 0x0FC5D0 };
        return f(this);
    }

    // 0x0FC6B0  FinishProgress()
    void FinishProgress() {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::City::BuildQueue*)> f{
            "?FinishProgress@BuildQueue@City@GameCore@@QEAAXXZ", 0x0FC6B0 };
        f(this);
    }

    // 0x0FC770  GetAdjacentCityRiverBuildingProductionMultiplierCalclulated(enum GameCore::BuildingTypes) const)
    Types::FixedPointT<8> GetAdjacentCityRiverBuildingProductionMultiplierCalclulated(GameCore::BuildingTypes a0) const {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(const GameCore::City::BuildQueue*, GameCore::BuildingTypes, Types::FixedPointT<8>*)> f{
            "?GetAdjacentCityRiverBuildingProductionMultiplierCalclulated@BuildQueue@City@GameCore@@QEBA?AV?$FixedPointT@$07@@W4BuildingTypes@3@@Z", 0x0FC770 };
        Types::FixedPointT<8> out{};
        f(this, a0, &out);
        return out;
    }

    // 0x0FC970  GetBestFormationFor(enum GameCore::UnitTypes) const)
    GameCore::MilitaryFormationTypes GetBestFormationFor(GameCore::UnitTypes a0) const {
        static Civ6SDK::GameCoreFunction<GameCore::MilitaryFormationTypes(__fastcall*)(const GameCore::City::BuildQueue*, GameCore::UnitTypes)> f{
            "?GetBestFormationFor@BuildQueue@City@GameCore@@QEBA?AW4MilitaryFormationTypes@3@W4UnitTypes@3@@Z", 0x0FC970 };
        return f(this, a0);
    }

    // 0x0FCA00  GetBuildingProductionCost(enum GameCore::BuildingTypes, enum GameCore::FeatureTypes, enum GameC)
    int GetBuildingProductionCost(GameCore::BuildingTypes a0, GameCore::FeatureTypes a1, GameCore::ResourceTypes a2) const {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(const GameCore::City::BuildQueue*, GameCore::BuildingTypes, GameCore::FeatureTypes, GameCore::ResourceTypes)> f{
            "?GetBuildingProductionCost@BuildQueue@City@GameCore@@QEBAHW4BuildingTypes@3@W4FeatureTypes@3@W4ResourceTypes@3@@Z", 0x0FCA00 };
        return f(this, a0, a1, a2);
    }

    // 0x0FCBA0  GetBuildingsCost(int *, unsigned int) const)
    void GetBuildingsCost(int* a0, unsigned int a1) const {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(const GameCore::City::BuildQueue*, int*, unsigned int)> f{
            "?GetBuildingsCost@BuildQueue@City@GameCore@@IEBAXPEAHI@Z", 0x0FCBA0 };
        f(this, a0, a1);
    }

    // 0x0FCD70  GetConstructionLocationList(short *, unsigned int) const)
    unsigned int GetConstructionLocationList(short* a0, unsigned int a1) const {
        static Civ6SDK::GameCoreFunction<unsigned int(__fastcall*)(const GameCore::City::BuildQueue*, short*, unsigned int)> f{
            "?GetConstructionLocationList@BuildQueue@City@GameCore@@IEBAIPEAFI@Z", 0x0FCD70 };
        return f(this, a0, a1);
    }

    // 0x0FCEA0  GetConstructionPlot(enum GameCore::DistrictTypes) const)
    int GetConstructionPlot(GameCore::DistrictTypes a0) const {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(const GameCore::City::BuildQueue*, GameCore::DistrictTypes)> f{
            "?GetConstructionPlot@BuildQueue@City@GameCore@@QEBAHW4DistrictTypes@3@@Z", 0x0FCEA0 };
        return f(this, a0);
    }

    // 0x0FD190  GetCurrentProductionTypeHash(void) const)
    unsigned int GetCurrentProductionTypeHash() const {
        static Civ6SDK::GameCoreFunction<unsigned int(__fastcall*)(const GameCore::City::BuildQueue*)> f{
            "?GetCurrentProductionTypeHash@BuildQueue@City@GameCore@@QEBAIXZ", 0x0FD190 };
        return f(this);
    }

    // 0x0FD470  GetDistrictProductionCost(enum GameCore::DistrictTypes, enum GameCore::FeatureTypes, enum GameC)
    int GetDistrictProductionCost(GameCore::DistrictTypes a0, GameCore::FeatureTypes a1, GameCore::ResourceTypes a2) const {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(const GameCore::City::BuildQueue*, GameCore::DistrictTypes, GameCore::FeatureTypes, GameCore::ResourceTypes)> f{
            "?GetDistrictProductionCost@BuildQueue@City@GameCore@@QEBAHW4DistrictTypes@3@W4FeatureTypes@3@W4ResourceTypes@3@@Z", 0x0FD470 };
        return f(this, a0, a1, a2);
    }

    // 0x0FD5A0  GetDistrictZonedAtLocation(int) const)
    GameCore::DistrictTypes GetDistrictZonedAtLocation(int a0) const {
        static Civ6SDK::GameCoreFunction<GameCore::DistrictTypes(__fastcall*)(const GameCore::City::BuildQueue*, int)> f{
            "?GetDistrictZonedAtLocation@BuildQueue@City@GameCore@@QEBA?AW4DistrictTypes@3@H@Z", 0x0FD5A0 };
        return f(this, a0);
    }

    // 0x0FD620  GetDistrictsCost(int *, unsigned int) const)
    void GetDistrictsCost(int* a0, unsigned int a1) const {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(const GameCore::City::BuildQueue*, int*, unsigned int)> f{
            "?GetDistrictsCost@BuildQueue@City@GameCore@@IEBAXPEAHI@Z", 0x0FD620 };
        f(this, a0, a1);
    }

    // 0x0FD750  GetExtraUnitCopy(enum GameCore::UnitTypes) const)
    int GetExtraUnitCopy(GameCore::UnitTypes a0) const {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(const GameCore::City::BuildQueue*, GameCore::UnitTypes)> f{
            "?GetExtraUnitCopy@BuildQueue@City@GameCore@@QEBAHW4UnitTypes@3@@Z", 0x0FD750 };
        return f(this, a0);
    }

    // 0x0FD8C0  GetPercentComplete(enum GameCore::BuildingTypes) const)
    int GetPercentComplete(GameCore::BuildingTypes a0) const {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(const GameCore::City::BuildQueue*, GameCore::BuildingTypes)> f{
            "?GetPercentComplete@BuildQueue@City@GameCore@@QEBAHW4BuildingTypes@3@@Z", 0x0FD8C0 };
        return f(this, a0);
    }

    // 0x0FD910  GetPercentComplete(enum GameCore::DistrictTypes) const)
    int GetPercentComplete(GameCore::DistrictTypes a0) const {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(const GameCore::City::BuildQueue*, GameCore::DistrictTypes)> f{
            "?GetPercentComplete@BuildQueue@City@GameCore@@QEBAHW4DistrictTypes@3@@Z", 0x0FD910 };
        return f(this, a0);
    }

    // 0x0FD9D0  GetPercentComplete(enum GameCore::ProjectTypes) const)
    int GetPercentComplete(GameCore::ProjectTypes a0) const {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(const GameCore::City::BuildQueue*, GameCore::ProjectTypes)> f{
            "?GetPercentComplete@BuildQueue@City@GameCore@@QEBAHW4ProjectTypes@3@@Z", 0x0FD9D0 };
        return f(this, a0);
    }

    // 0x0FDA20  GetPercentComplete(enum GameCore::UnitTypes) const)
    int GetPercentComplete(GameCore::UnitTypes a0) const {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(const GameCore::City::BuildQueue*, GameCore::UnitTypes)> f{
            "?GetPercentComplete@BuildQueue@City@GameCore@@QEBAHW4UnitTypes@3@@Z_0", 0x0fda20 };
        return f(this, a0);
    }

    // 0x0FDB10  GetProductionYield(void) const)
    Types::FixedPointT<8> GetProductionYield() const {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(const GameCore::City::BuildQueue*, Types::FixedPointT<8>*)> f{
            "?GetProductionYield@BuildQueue@City@GameCore@@QEBA?AV?$FixedPointT@$07@@XZ", 0x0FDB10 };
        Types::FixedPointT<8> out{};
        f(this, &out);
        return out;
    }

    // 0x0FDCA0  GetProjectProductionCost(enum GameCore::ProjectTypes) const)
    int GetProjectProductionCost(GameCore::ProjectTypes a0) const {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(const GameCore::City::BuildQueue*, GameCore::ProjectTypes)> f{
            "?GetProjectProductionCost@BuildQueue@City@GameCore@@QEBAHW4ProjectTypes@3@@Z", 0x0FDCA0 };
        return f(this, a0);
    }

    // 0x0FDE60  GetProjectProductionMultiplier(enum GameCore::ProjectTypes) const)
    Types::FixedPointT<8> GetProjectProductionMultiplier(GameCore::ProjectTypes a0) const {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(const GameCore::City::BuildQueue*, GameCore::ProjectTypes, Types::FixedPointT<8>*)> f{
            "?GetProjectProductionMultiplier@BuildQueue@City@GameCore@@QEBA?AV?$FixedPointT@$07@@W4ProjectTypes@3@@Z", 0x0FDE60 };
        Types::FixedPointT<8> out{};
        f(this, a0, &out);
        return out;
    }

    // 0x0FDF00  GetProjectsCost(int *, unsigned int) const)
    void GetProjectsCost(int* a0, unsigned int a1) const {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(const GameCore::City::BuildQueue*, int*, unsigned int)> f{
            "?GetProjectsCost@BuildQueue@City@GameCore@@IEBAXPEAHI@Z", 0x0FDF00 };
        f(this, a0, a1);
    }

    // 0x0FE1E0  GetTotalDistrictBuildingModifier(enum GameCore::DistrictTypes) const)
    Types::FixedPointT<8> GetTotalDistrictBuildingModifier(GameCore::DistrictTypes a0) const {
        static Civ6SDK::GameCoreFunction<Types::FixedPointT<8>(__fastcall*)(const GameCore::City::BuildQueue*, GameCore::DistrictTypes)> f{
            "?GetTotalDistrictBuildingModifier@BuildQueue@City@GameCore@@QEBA?AV?$FixedPointT@$07@@W4DistrictTypes@3@@Z", 0x0FE1E0 };
        return f(this, a0);
    }

    // 0x0FE420  GetTurnsLeft(enum GameCore::BuildingTypes, class FixedPointT<8>, enum GameCore::Fe)
    int GetTurnsLeft(GameCore::BuildingTypes a0, Types::FixedPointT<8> a1, GameCore::FeatureTypes a2, GameCore::ResourceTypes a3) const {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(const GameCore::City::BuildQueue*, GameCore::BuildingTypes, Types::FixedPointT<8>, GameCore::FeatureTypes, GameCore::ResourceTypes)> f{
            "?GetTurnsLeft@BuildQueue@City@GameCore@@QEBAHW4BuildingTypes@3@V?$FixedPointT@$07@@W4FeatureTypes@3@W4ResourceTypes@3@@Z", 0x0FE420 };
        return f(this, a0, a1, a2, a3);
    }

    // 0x0FE780  GetTurnsLeft(enum GameCore::ProjectTypes, class FixedPointT<8>) const)
    int GetTurnsLeft(GameCore::ProjectTypes a0, Types::FixedPointT<8> a1) const {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(const GameCore::City::BuildQueue*, GameCore::ProjectTypes, Types::FixedPointT<8>)> f{
            "?GetTurnsLeft@BuildQueue@City@GameCore@@QEBAHW4ProjectTypes@3@V?$FixedPointT@$07@@@Z", 0x0FE780 };
        return f(this, a0, a1);
    }

    // 0x0FE8B0  GetTurnsLeft(enum GameCore::UnitTypes, enum GameCore::MilitaryFormationTypes, clas)
    int GetTurnsLeft(GameCore::UnitTypes a0, GameCore::MilitaryFormationTypes a1, Types::FixedPointT<8> a2) const {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(const GameCore::City::BuildQueue*, GameCore::UnitTypes, GameCore::MilitaryFormationTypes, Types::FixedPointT<8>)> f{
            "?GetTurnsLeft@BuildQueue@City@GameCore@@QEBAHW4UnitTypes@3@W4MilitaryFormationTypes@3@V?$FixedPointT@$07@@@Z", 0x0FE8B0 };
        return f(this, a0, a1, a2);
    }

    // 0x0FE9B0  GetTurnsLeft(void) const)
    int GetTurnsLeft() const {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(const GameCore::City::BuildQueue*)> f{
            "?GetTurnsLeft@BuildQueue@City@GameCore@@QEBAHXZ", 0x0FE9B0 };
        return f(this);
    }

    // 0x0FEA70  GetUnitArmyProductionCost(enum GameCore::UnitTypes) const)
    int GetUnitArmyProductionCost(GameCore::UnitTypes a0) const {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(const GameCore::City::BuildQueue*, GameCore::UnitTypes)> f{
            "?GetUnitArmyProductionCost@BuildQueue@City@GameCore@@QEBAHW4UnitTypes@3@@Z", 0x0FEA70 };
        return f(this, a0);
    }

    // 0x0FEAF0  GetUnitCorpsProductionCost(enum GameCore::UnitTypes) const)
    int GetUnitCorpsProductionCost(GameCore::UnitTypes a0) const {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(const GameCore::City::BuildQueue*, GameCore::UnitTypes)> f{
            "?GetUnitCorpsProductionCost@BuildQueue@City@GameCore@@QEBAHW4UnitTypes@3@@Z", 0x0FEAF0 };
        return f(this, a0);
    }

    // 0x0FEB80  GetUnitProductionCost(enum GameCore::UnitTypes, enum GameCore::MilitaryFormationTypes) cons)
    int GetUnitProductionCost(GameCore::UnitTypes a0, GameCore::MilitaryFormationTypes a1) const {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(const GameCore::City::BuildQueue*, GameCore::UnitTypes, GameCore::MilitaryFormationTypes)> f{
            "?GetUnitProductionCost@BuildQueue@City@GameCore@@QEBAHW4UnitTypes@3@W4MilitaryFormationTypes@3@@Z", 0x0FEB80 };
        return f(this, a0, a1);
    }

    // 0x0FEC80  GetUnitResourceCost(enum GameCore::UnitTypes, enum GameCore::MilitaryFormationTypes) cons)
    int GetUnitResourceCost(GameCore::UnitTypes a0, GameCore::MilitaryFormationTypes a1) const {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(const GameCore::City::BuildQueue*, GameCore::UnitTypes, GameCore::MilitaryFormationTypes)> f{
            "?GetUnitResourceCost@BuildQueue@City@GameCore@@QEBAHW4UnitTypes@3@W4MilitaryFormationTypes@3@@Z", 0x0FEC80 };
        return f(this, a0, a1);
    }

    // 0x0FED90  GetUnitsArmyCost(int *, unsigned int) const)
    void GetUnitsArmyCost(int* a0, unsigned int a1) const {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(const GameCore::City::BuildQueue*, int*, unsigned int)> f{
            "?GetUnitsArmyCost@BuildQueue@City@GameCore@@IEBAXPEAHI@Z", 0x0FED90 };
        f(this, a0, a1);
    }

    // 0x0FEE50  GetUnitsArmyResourceCost(int *, unsigned int) const)
    void GetUnitsArmyResourceCost(int* a0, unsigned int a1) const {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(const GameCore::City::BuildQueue*, int*, unsigned int)> f{
            "?GetUnitsArmyResourceCost@BuildQueue@City@GameCore@@IEBAXPEAHI@Z", 0x0FEE50 };
        f(this, a0, a1);
    }

    // 0x0FEFA0  GetUnitsCorpsCost(int *, unsigned int) const)
    void GetUnitsCorpsCost(int* a0, unsigned int a1) const {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(const GameCore::City::BuildQueue*, int*, unsigned int)> f{
            "?GetUnitsCorpsCost@BuildQueue@City@GameCore@@IEBAXPEAHI@Z", 0x0FEFA0 };
        f(this, a0, a1);
    }

    // 0x0FF060  GetUnitsCorpsResourceCost(int *, unsigned int) const)
    void GetUnitsCorpsResourceCost(int* a0, unsigned int a1) const {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(const GameCore::City::BuildQueue*, int*, unsigned int)> f{
            "?GetUnitsCorpsResourceCost@BuildQueue@City@GameCore@@IEBAXPEAHI@Z", 0x0FF060 };
        f(this, a0, a1);
    }

    // 0x0FF1B0  GetUnitsCost(int *, unsigned int) const)
    void GetUnitsCost(int* a0, unsigned int a1) const {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(const GameCore::City::BuildQueue*, int*, unsigned int)> f{
            "?GetUnitsCost@BuildQueue@City@GameCore@@IEBAXPEAHI@Z", 0x0FF1B0 };
        f(this, a0, a1);
    }

    // 0x0FF310  GetUnitsResourceCost(int *, unsigned int) const)
    void GetUnitsResourceCost(int* a0, unsigned int a1) const {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(const GameCore::City::BuildQueue*, int*, unsigned int)> f{
            "?GetUnitsResourceCost@BuildQueue@City@GameCore@@IEBAXPEAHI@Z", 0x0FF310 };
        f(this, a0, a1);
    }

    // 0x0FF870  IsConstructionPlotRiver(enum GameCore::BuildingTypes) const)
    bool IsConstructionPlotRiver(GameCore::BuildingTypes a0) const {
        static Civ6SDK::GameCoreFunction<bool(__fastcall*)(const GameCore::City::BuildQueue*, GameCore::BuildingTypes)> f{
            "?IsConstructionPlotRiver@BuildQueue@City@GameCore@@QEBA_NW4BuildingTypes@3@@Z", 0x0FF870 };
        return f(this, a0);
    }

    // 0x0FF8E0  IsConstructionPlotValidAdjacentNaturalWonder(enum GameCore::BuildingTypes) const)
    Types::FixedPointT<8> IsConstructionPlotValidAdjacentNaturalWonder(GameCore::BuildingTypes a0) const {
        static Civ6SDK::GameCoreFunction<Types::FixedPointT<8>(__fastcall*)(const GameCore::City::BuildQueue*, GameCore::BuildingTypes)> f{
            "?IsConstructionPlotValidAdjacentNaturalWonder@BuildQueue@City@GameCore@@QEBA?AV?$FixedPointT@$07@@W4BuildingTypes@3@@Z", 0x0FF8E0 };
        return f(this, a0);
    }

    // 0x0FF9F0  IsValidDomainForUnit(enum GameCore::UnitTypes) const)
    bool IsValidDomainForUnit(GameCore::UnitTypes a0) const {
        static Civ6SDK::GameCoreFunction<bool(__fastcall*)(const GameCore::City::BuildQueue*, GameCore::UnitTypes)> f{
            "?IsValidDomainForUnit@BuildQueue@City@GameCore@@QEBA_NW4UnitTypes@3@@Z", 0x0FF9F0 };
        return f(this, a0);
    }

    // 0x0FFA70  IsZoningPlotRiver(enum GameCore::DistrictTypes) const)
    bool IsZoningPlotRiver(GameCore::DistrictTypes a0) const {
        static Civ6SDK::GameCoreFunction<bool(__fastcall*)(const GameCore::City::BuildQueue*, GameCore::DistrictTypes)> f{
            "?IsZoningPlotRiver@BuildQueue@City@GameCore@@QEBA_NW4DistrictTypes@3@@Z", 0x0FFA70 };
        return f(this, a0);
    }

    // 0x0FFAE0  IsZoningPlotValidAdjacentNaturalWonder(enum GameCore::DistrictTypes) const)
    Types::FixedPointT<8> IsZoningPlotValidAdjacentNaturalWonder(GameCore::DistrictTypes a0) const {
        static Civ6SDK::GameCoreFunction<Types::FixedPointT<8>(__fastcall*)(const GameCore::City::BuildQueue*, GameCore::DistrictTypes)> f{
            "?IsZoningPlotValidAdjacentNaturalWonder@BuildQueue@City@GameCore@@QEBA?AV?$FixedPointT@$07@@W4DistrictTypes@3@@Z", 0x0FFAE0 };
        return f(this, a0);
    }

    // 0x0FFBF0  JustPopFront()
    void JustPopFront() {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::City::BuildQueue*)> f{
            "?JustPopFront@BuildQueue@City@GameCore@@IEAAXXZ", 0x0FFBF0 };
        f(this);
    }

    // 0x0FFC20  JustRemoveBuilding(enum GameCore::BuildingTypes))
    bool JustRemoveBuilding(GameCore::BuildingTypes a0) {
        static Civ6SDK::GameCoreFunction<bool(__fastcall*)(GameCore::City::BuildQueue*, GameCore::BuildingTypes)> f{
            "?JustRemoveBuilding@BuildQueue@City@GameCore@@IEAA_NW4BuildingTypes@3@@Z", 0x0FFC20 };
        return f(this, a0);
    }

    // 0x0FFF20  JustRemoveDistrict(enum GameCore::DistrictTypes))
    bool JustRemoveDistrict(GameCore::DistrictTypes a0) {
        static Civ6SDK::GameCoreFunction<bool(__fastcall*)(GameCore::City::BuildQueue*, GameCore::DistrictTypes)> f{
            "?JustRemoveDistrict@BuildQueue@City@GameCore@@IEAA_NW4DistrictTypes@3@@Z", 0x0FFF20 };
        return f(this, a0);
    }

    // 0x1001B0  JustRemoveProject(enum GameCore::ProjectTypes))
    bool JustRemoveProject(GameCore::ProjectTypes a0) {
        static Civ6SDK::GameCoreFunction<bool(__fastcall*)(GameCore::City::BuildQueue*, GameCore::ProjectTypes)> f{
            "?JustRemoveProject@BuildQueue@City@GameCore@@IEAA_NW4ProjectTypes@3@@Z", 0x1001B0 };
        return f(this, a0);
    }

    // 0x1005D0  NumEntries(enum GameCore::BuildingTypes) const)
    int NumEntries(GameCore::BuildingTypes a0) const {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(const GameCore::City::BuildQueue*, GameCore::BuildingTypes)> f{
            "?NumEntries@BuildQueue@City@GameCore@@QEBAHW4BuildingTypes@3@@Z", 0x1005D0 };
        return f(this, a0);
    }

    // 0x100630  OnDistrictPillagedStateChanged(class GameCore::District::Instance *))
    int OnDistrictPillagedStateChanged(GameCore::District::Instance* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(GameCore::City::BuildQueue*, GameCore::District::Instance*)> f{
            "?OnDistrictPillagedStateChanged@BuildQueue@City@GameCore@@QEAAHPEAVInstance@District@3@@Z", 0x100630 };
        return f(this, a0);
    }

    // 0x100700  OnDistrictRemoved(class GameCore::District::Instance *))
    void OnDistrictRemoved(GameCore::District::Instance* a0) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::City::BuildQueue*, GameCore::District::Instance*)> f{
            "?OnDistrictRemoved@BuildQueue@City@GameCore@@QEAAXPEAVInstance@District@3@@Z", 0x100700 };
        f(this, a0);
    }

    // 0x1007A0  OnNewFrontBuilding()
    bool OnNewFrontBuilding() {
        static Civ6SDK::GameCoreFunction<bool(__fastcall*)(GameCore::City::BuildQueue*)> f{
            "?OnNewFrontBuilding@BuildQueue@City@GameCore@@IEAA_NXZ", 0x1007A0 };
        return f(this);
    }

    // 0x100BA0  OnNewFrontDistrict()
    bool OnNewFrontDistrict() {
        static Civ6SDK::GameCoreFunction<bool(__fastcall*)(GameCore::City::BuildQueue*)> f{
            "?OnNewFrontDistrict@BuildQueue@City@GameCore@@IEAA_NXZ", 0x100BA0 };
        return f(this);
    }

    // 0x100E80  OnNewFrontEntry()
    bool OnNewFrontEntry() {
        static Civ6SDK::GameCoreFunction<bool(__fastcall*)(GameCore::City::BuildQueue*)> f{
            "?OnNewFrontEntry@BuildQueue@City@GameCore@@IEAA_NXZ", 0x100E80 };
        return f(this);
    }

    // 0x100F20  OnNewFrontProject()
    bool OnNewFrontProject() {
        static Civ6SDK::GameCoreFunction<bool(__fastcall*)(GameCore::City::BuildQueue*)> f{
            "?OnNewFrontProject@BuildQueue@City@GameCore@@IEAA_NXZ", 0x100F20 };
        return f(this);
    }

    // 0x101170  OnNewFrontUnit()
    bool OnNewFrontUnit() {
        static Civ6SDK::GameCoreFunction<bool(__fastcall*)(GameCore::City::BuildQueue*)> f{
            "?OnNewFrontUnit@BuildQueue@City@GameCore@@IEAA_NXZ", 0x101170 };
        return f(this);
    }

    // 0x1014C0  PopFront()
    void PopFront() {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::City::BuildQueue*)> f{
            "?PopFront@BuildQueue@City@GameCore@@QEAAXXZ", 0x1014C0 };
        f(this);
    }

    // 0x103450  RemoveAll()
    void RemoveAll() {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::City::BuildQueue*)> f{
            "?RemoveAll@BuildQueue@City@GameCore@@QEAAXXZ", 0x103450 };
        f(this);
    }

    // 0x1034D0  RemoveAllIncompleteBuildings()
    void RemoveAllIncompleteBuildings() {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::City::BuildQueue*)> f{
            "?RemoveAllIncompleteBuildings@BuildQueue@City@GameCore@@IEAAXXZ", 0x1034D0 };
        f(this);
    }

    // 0x103610  RemoveBuilding(enum GameCore::BuildingTypes))
    bool RemoveBuilding(GameCore::BuildingTypes a0) {
        static Civ6SDK::GameCoreFunction<bool(__fastcall*)(GameCore::City::BuildQueue*, GameCore::BuildingTypes)> f{
            "?RemoveBuilding@BuildQueue@City@GameCore@@QEAA_NW4BuildingTypes@3@@Z", 0x103610 };
        return f(this, a0);
    }

    // 0x103640  RemoveDistrict(enum GameCore::DistrictTypes))
    bool RemoveDistrict(GameCore::DistrictTypes a0) {
        static Civ6SDK::GameCoreFunction<bool(__fastcall*)(GameCore::City::BuildQueue*, GameCore::DistrictTypes)> f{
            "?RemoveDistrict@BuildQueue@City@GameCore@@QEAA_NW4DistrictTypes@3@@Z", 0x103640 };
        return f(this, a0);
    }

    // 0x1036E0  RemoveDistrictBuildings(class GameCore::District::Instance const *))
    void RemoveDistrictBuildings(GameCore::District::Instance const* a0) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::City::BuildQueue*, GameCore::District::Instance const*)> f{
            "?RemoveDistrictBuildings@BuildQueue@City@GameCore@@IEAAXPEBVInstance@District@3@@Z", 0x1036E0 };
        f(this, a0);
    }

    // 0x1037B0  RemoveDistrictDependentBuildings(enum GameCore::DistrictTypes))
    void RemoveDistrictDependentBuildings(GameCore::DistrictTypes a0) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::City::BuildQueue*, GameCore::DistrictTypes)> f{
            "?RemoveDistrictDependentBuildings@BuildQueue@City@GameCore@@IEAAXW4DistrictTypes@3@@Z", 0x1037B0 };
        f(this, a0);
    }

    // 0x103820  RemoveDistrictProgress(class GameCore::District::Instance *))
    void RemoveDistrictProgress(GameCore::District::Instance* a0) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::City::BuildQueue*, GameCore::District::Instance*)> f{
            "?RemoveDistrictProgress@BuildQueue@City@GameCore@@IEAAXPEAVInstance@District@3@@Z", 0x103820 };
        f(this, a0);
    }

    // 0x1039C0  RemoveModifierValidFeatureDistricts(enum GameCore::DistrictTypes, enum GameCore::FeatureTypes))
    void RemoveModifierValidFeatureDistricts(GameCore::DistrictTypes a0, GameCore::FeatureTypes a1) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::City::BuildQueue*, GameCore::DistrictTypes, GameCore::FeatureTypes)> f{
            "?RemoveModifierValidFeatureDistricts@BuildQueue@City@GameCore@@QEAAXW4DistrictTypes@3@W4FeatureTypes@3@@Z", 0x1039C0 };
        f(this, a0, a1);
    }

    // 0x103A70  RemoveProject(enum GameCore::ProjectTypes))
    bool RemoveProject(GameCore::ProjectTypes a0) {
        static Civ6SDK::GameCoreFunction<bool(__fastcall*)(GameCore::City::BuildQueue*, GameCore::ProjectTypes)> f{
            "?RemoveProject@BuildQueue@City@GameCore@@QEAA_NW4ProjectTypes@3@@Z", 0x103A70 };
        return f(this, a0);
    }

    // 0x1040C0  Reset()
    void Reset() {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::City::BuildQueue*)> f{
            "?Reset@BuildQueue@City@GameCore@@QEAAXXZ", 0x1040C0 };
        f(this);
    }

    // 0x104670  SetBuildingPercentComplete(enum GameCore::BuildingTypes, int))
    void SetBuildingPercentComplete(GameCore::BuildingTypes a0, int a1) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::City::BuildQueue*, GameCore::BuildingTypes, int)> f{
            "?SetBuildingPercentComplete@BuildQueue@City@GameCore@@QEAAXW4BuildingTypes@3@H@Z", 0x104670 };
        f(this, a0, a1);
    }

    // 0x1046F0  SetDistrictPercentComplete(enum GameCore::DistrictTypes, int))
    void SetDistrictPercentComplete(GameCore::DistrictTypes a0, int a1) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::City::BuildQueue*, GameCore::DistrictTypes, int)> f{
            "?SetDistrictPercentComplete@BuildQueue@City@GameCore@@QEAAXW4DistrictTypes@3@H@Z", 0x1046F0 };
        f(this, a0, a1);
    }

    // 0x1047B0  SetModifierValidFeatureDistricts(enum GameCore::DistrictTypes, enum GameCore::FeatureTypes))
    void SetModifierValidFeatureDistricts(GameCore::DistrictTypes a0, GameCore::FeatureTypes a1) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::City::BuildQueue*, GameCore::DistrictTypes, GameCore::FeatureTypes)> f{
            "?SetModifierValidFeatureDistricts@BuildQueue@City@GameCore@@QEAAXW4DistrictTypes@3@W4FeatureTypes@3@@Z", 0x1047B0 };
        f(this, a0, a1);
    }
};

}  // namespace City
}  // namespace GameCore

