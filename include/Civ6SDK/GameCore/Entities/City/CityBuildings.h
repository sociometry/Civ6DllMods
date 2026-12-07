#pragma once
// ============================================================================
// Civ6SDK/GameCore/Entities/City/CityBuildings.h
//
// GameCore::City::Buildings —— 城市建筑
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
class Buildings {
public:
    // 0x1093D0  AddGreatWorkSlots(enum GameCore::BuildingTypes))
    void AddGreatWorkSlots(GameCore::BuildingTypes a0) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::City::Buildings*, GameCore::BuildingTypes)> f{
            "?AddGreatWorkSlots@Buildings@City@GameCore@@AEAAXW4BuildingTypes@3@@Z", 0x1093D0 };
        f(this, a0);
    }

    // 0x109C50  ChangeExtraGreatWorkSlots(enum GameCore::BuildingTypes, enum GameCore::GreatWorkSlotTypes, int))
    void ChangeExtraGreatWorkSlots(GameCore::BuildingTypes a0, GameCore::GreatWorkSlotTypes a1, int a2) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::City::Buildings*, GameCore::BuildingTypes, GameCore::GreatWorkSlotTypes, int)> f{
            "?ChangeExtraGreatWorkSlots@Buildings@City@GameCore@@QEAAXW4BuildingTypes@3@W4GreatWorkSlotTypes@3@H@Z", 0x109C50 };
        f(this, a0, a1, a2);
    }

    // 0x109D30  ChangeWonderYieldChange(enum GameCore::YieldTypes, int))
    void ChangeWonderYieldChange(GameCore::YieldTypes a0, int a1) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::City::Buildings*, GameCore::YieldTypes, int)> f{
            "?ChangeWonderYieldChange@Buildings@City@GameCore@@QEAAXW4YieldTypes@3@H@Z", 0x109D30 };
        f(this, a0, a1);
    }

    // 0x109DC0  ChangeYieldChange(enum GameCore::BuildingTypes, enum GameCore::YieldTypes, int))
    void ChangeYieldChange(GameCore::BuildingTypes a0, GameCore::YieldTypes a1, int a2) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::City::Buildings*, GameCore::BuildingTypes, GameCore::YieldTypes, int)> f{
            "?ChangeYieldChange@Buildings@City@GameCore@@QEAAXW4BuildingTypes@3@W4YieldTypes@3@H@Z", 0x109DC0 };
        f(this, a0, a1, a2);
    }

    // 0x109F10  ChangeYieldChangeCityStates(enum GameCore::BuildingTypes, enum GameCore::YieldTypes, int))
    void ChangeYieldChangeCityStates(GameCore::BuildingTypes a0, GameCore::YieldTypes a1, int a2) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::City::Buildings*, GameCore::BuildingTypes, GameCore::YieldTypes, int)> f{
            "?ChangeYieldChangeCityStates@Buildings@City@GameCore@@QEAAXW4BuildingTypes@3@W4YieldTypes@3@H@Z", 0x109F10 };
        f(this, a0, a1, a2);
    }

    // 0x10A060  ChangeYieldChangeFromFeature(enum GameCore::FeatureTypes, enum GameCore::YieldTypes, int))
    void ChangeYieldChangeFromFeature(GameCore::FeatureTypes a0, GameCore::YieldTypes a1, int a2) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::City::Buildings*, GameCore::FeatureTypes, GameCore::YieldTypes, int)> f{
            "?ChangeYieldChangeFromFeature@Buildings@City@GameCore@@QEAAXW4FeatureTypes@3@W4YieldTypes@3@H@Z", 0x10A060 };
        f(this, a0, a1, a2);
    }

    // 0x10A1D0  ChangeYieldModifier(enum GameCore::BuildingTypes, enum GameCore::YieldTypes, int))
    void ChangeYieldModifier(GameCore::BuildingTypes a0, GameCore::YieldTypes a1, int a2) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::City::Buildings*, GameCore::BuildingTypes, GameCore::YieldTypes, int)> f{
            "?ChangeYieldModifier@Buildings@City@GameCore@@QEAAXW4BuildingTypes@3@W4YieldTypes@3@H@Z", 0x10A1D0 };
        f(this, a0, a1, a2);
    }

    // 0x10A2C0  CheckForThemedBuilding(enum GameCore::BuildingTypes) const)
    void CheckForThemedBuilding(GameCore::BuildingTypes a0) const {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(const GameCore::City::Buildings*, GameCore::BuildingTypes)> f{
            "?CheckForThemedBuilding@Buildings@City@GameCore@@QEBAXW4BuildingTypes@3@@Z", 0x10A2C0 };
        f(this, a0);
    }

    // 0x10AC10  GetBuildingMaintenance(enum GameCore::BuildingTypes) const)
    int GetBuildingMaintenance(GameCore::BuildingTypes a0) const {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(const GameCore::City::Buildings*, GameCore::BuildingTypes)> f{
            "?GetBuildingMaintenance@Buildings@City@GameCore@@QEBAHW4BuildingTypes@3@@Z", 0x10AC10 };
        return f(this, a0);
    }

    // 0x10ACF0  GetBuildingNameOverride(enum GameCore::BuildingTypes, class Localization::String &) const)
    bool GetBuildingNameOverride(GameCore::BuildingTypes a0, std::string& a1) const {
        static Civ6SDK::GameCoreFunction<bool(__fastcall*)(const GameCore::City::Buildings*, GameCore::BuildingTypes, std::string&)> f{
            "?GetBuildingNameOverride@Buildings@City@GameCore@@QEBA_NW4BuildingTypes@3@AEAVString@Localization@@@Z", 0x10ACF0 };
        return f(this, a0, a1);
    }

    // 0x10ADC0  GetBuildingTourismFromGreatWorks(bool, enum GameCore::BuildingTypes) const)
    int GetBuildingTourismFromGreatWorks(bool a0, GameCore::BuildingTypes a1) const {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(const GameCore::City::Buildings*, bool, GameCore::BuildingTypes)> f{
            "?GetBuildingTourismFromGreatWorks@Buildings@City@GameCore@@QEBAH_NW4BuildingTypes@3@@Z", 0x10ADC0 };
        return f(this, a0, a1);
    }

    // 0x10B1B0  GetBuildingYieldFromGreatWorks(enum GameCore::YieldTypes, enum GameCore::BuildingTypes) const)
    int GetBuildingYieldFromGreatWorks(GameCore::YieldTypes a0, GameCore::BuildingTypes a1) const {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(const GameCore::City::Buildings*, GameCore::YieldTypes, GameCore::BuildingTypes)> f{
            "?GetBuildingYieldFromGreatWorks@Buildings@City@GameCore@@QEBAHW4YieldTypes@3@W4BuildingTypes@3@@Z", 0x10B1B0 };
        return f(this, a0, a1);
    }

    // 0x10B800  GetFreeSlotOfType(enum GameCore::BuildingTypes, enum GameCore::GreatWorkSlotTypes) cons)
    int GetFreeSlotOfType(GameCore::BuildingTypes a0, GameCore::GreatWorkSlotTypes a1) const {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(const GameCore::City::Buildings*, GameCore::BuildingTypes, GameCore::GreatWorkSlotTypes)> f{
            "?GetFreeSlotOfType@Buildings@City@GameCore@@QEBAHW4BuildingTypes@3@W4GreatWorkSlotTypes@3@@Z", 0x10B800 };
        return f(this, a0, a1);
    }

    // 0x10BAB0  GetNumBuildings(void) const)
    unsigned int GetNumBuildings() const {
        static Civ6SDK::GameCoreFunction<unsigned int(__fastcall*)(const GameCore::City::Buildings*)> f{
            "?GetNumBuildings@Buildings@City@GameCore@@QEBAIXZ", 0x10BAB0 };
        return f(this);
    }

    // 0x10BB40  GetNumBuildingsAtLocation(int) const)
    unsigned int GetNumBuildingsAtLocation(int a0) const {
        static Civ6SDK::GameCoreFunction<unsigned int(__fastcall*)(const GameCore::City::Buildings*, int)> f{
            "?GetNumBuildingsAtLocation@Buildings@City@GameCore@@QEBAIH@Z", 0x10BB40 };
        return f(this, a0);
    }

    // 0x10BC50  GetNumGreatWorks(enum GameCore::GreatWorkObjectTypes) const)
    int GetNumGreatWorks(GameCore::GreatWorkObjectTypes a0) const {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(const GameCore::City::Buildings*, GameCore::GreatWorkObjectTypes)> f{
            "?GetNumGreatWorks@Buildings@City@GameCore@@QEBAHW4GreatWorkObjectTypes@3@@Z", 0x10BC50 };
        return f(this, a0);
    }

    // 0x10BD40  GetNumWonders(void) const)
    unsigned int GetNumWonders() const {
        static Civ6SDK::GameCoreFunction<unsigned int(__fastcall*)(const GameCore::City::Buildings*)> f{
            "?GetNumWonders@Buildings@City@GameCore@@QEBAIXZ", 0x10BD40 };
        return f(this);
    }

    // 0x10BDD0  GetTourismFromGreatWorks(bool) const)
    int GetTourismFromGreatWorks(bool a0) const {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(const GameCore::City::Buildings*, bool)> f{
            "?GetTourismFromGreatWorks@Buildings@City@GameCore@@QEBAH_N@Z", 0x10BDD0 };
        return f(this, a0);
    }

    // 0x10BE50  GetTourismFromOneWonder(enum GameCore::BuildingTypes) const)
    int GetTourismFromOneWonder(GameCore::BuildingTypes a0) const {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(const GameCore::City::Buildings*, GameCore::BuildingTypes)> f{
            "?GetTourismFromOneWonder@Buildings@City@GameCore@@QEBAHW4BuildingTypes@3@@Z", 0x10BE50 };
        return f(this, a0);
    }

    // 0x10BF80  GetTourismFromWonders(void) const)
    int GetTourismFromWonders() const {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(const GameCore::City::Buildings*)> f{
            "?GetTourismFromWonders@Buildings@City@GameCore@@QEBAHXZ", 0x10BF80 };
        return f(this);
    }

    // 0x10C050  GetWonderAtLocation(int) const)
    GameCore::BuildingTypes GetWonderAtLocation(int a0) const {
        static Civ6SDK::GameCoreFunction<GameCore::BuildingTypes(__fastcall*)(const GameCore::City::Buildings*, int)> f{
            "?GetWonderAtLocation@Buildings@City@GameCore@@QEBA?AW4BuildingTypes@3@H@Z", 0x10C050 };
        return f(this, a0);
    }

    // 0x10C0E0  GetYieldChange(enum GameCore::BuildingTypes, enum GameCore::YieldTypes) const)
    int GetYieldChange(GameCore::BuildingTypes a0, GameCore::YieldTypes a1) const {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(const GameCore::City::Buildings*, GameCore::BuildingTypes, GameCore::YieldTypes)> f{
            "?GetYieldChange@Buildings@City@GameCore@@QEBAHW4BuildingTypes@3@W4YieldTypes@3@@Z", 0x10C0E0 };
        return f(this, a0, a1);
    }

    // 0x10C250  GetYieldChangeCityStates(enum GameCore::BuildingTypes, enum GameCore::YieldTypes) const)
    int GetYieldChangeCityStates(GameCore::BuildingTypes a0, GameCore::YieldTypes a1) const {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(const GameCore::City::Buildings*, GameCore::BuildingTypes, GameCore::YieldTypes)> f{
            "?GetYieldChangeCityStates@Buildings@City@GameCore@@QEBAHW4BuildingTypes@3@W4YieldTypes@3@@Z", 0x10C250 };
        return f(this, a0, a1);
    }

    // 0x10C2D0  GetYieldFromGreatWorks(enum GameCore::YieldTypes) const)
    int GetYieldFromGreatWorks(GameCore::YieldTypes a0) const {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(const GameCore::City::Buildings*, GameCore::YieldTypes)> f{
            "?GetYieldFromGreatWorks@Buildings@City@GameCore@@QEBAHW4YieldTypes@3@@Z", 0x10C2D0 };
        return f(this, a0);
    }

    // 0x10C350  GetYieldModifier(enum GameCore::BuildingTypes, enum GameCore::YieldTypes) const)
    int GetYieldModifier(GameCore::BuildingTypes a0, GameCore::YieldTypes a1) const {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(const GameCore::City::Buildings*, GameCore::BuildingTypes, GameCore::YieldTypes)> f{
            "?GetYieldModifier@Buildings@City@GameCore@@QEBAHW4BuildingTypes@3@W4YieldTypes@3@@Z", 0x10C350 };
        return f(this, a0, a1);
    }

    // 0x10C3F0  HasAnyWonders(void) const)
    bool HasAnyWonders() const {
        static Civ6SDK::GameCoreFunction<bool(__fastcall*)(const GameCore::City::Buildings*)> f{
            "?HasAnyWonders@Buildings@City@GameCore@@QEBA_NXZ", 0x10C3F0 };
        return f(this);
    }

    // 0x10C470  HasGovernmentTierBuilding(unsigned int) const)
    bool HasGovernmentTierBuilding(unsigned int a0) const {
        static Civ6SDK::GameCoreFunction<bool(__fastcall*)(const GameCore::City::Buildings*, unsigned int)> f{
            "?HasGovernmentTierBuilding@Buildings@City@GameCore@@QEBA_NI@Z", 0x10C470 };
        return f(this, a0);
    }

    // 0x10C550  InitializePostLoad()
    void InitializePostLoad() {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::City::Buildings*)> f{
            "?InitializePostLoad@Buildings@City@GameCore@@QEAAXXZ", 0x10C550 };
        f(this);
    }

    // 0x10C5E0  IsBuildingThemedCorrectly(enum GameCore::BuildingTypes) const)
    bool IsBuildingThemedCorrectly(GameCore::BuildingTypes a0) const {
        static Civ6SDK::GameCoreFunction<bool(__fastcall*)(const GameCore::City::Buildings*, GameCore::BuildingTypes)> f{
            "?IsBuildingThemedCorrectly@Buildings@City@GameCore@@QEBA_NW4BuildingTypes@3@@Z", 0x10C5E0 };
        return f(this, a0);
    }

    // 0x10CCD0  RecordTourismFromGreatWorks()
    void RecordTourismFromGreatWorks() {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::City::Buildings*)> f{
            "?RecordTourismFromGreatWorks@Buildings@City@GameCore@@QEAAXXZ", 0x10CCD0 };
        f(this);
    }

    // 0x10CD90  RecordTourismFromWonders()
    void RecordTourismFromWonders() {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::City::Buildings*)> f{
            "?RecordTourismFromWonders@Buildings@City@GameCore@@QEAAXXZ", 0x10CD90 };
        f(this);
    }

    // 0x10CF80  RemoveAllBuildings()
    void RemoveAllBuildings() {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::City::Buildings*)> f{
            "?RemoveAllBuildings@Buildings@City@GameCore@@QEAAXXZ", 0x10CF80 };
        f(this);
    }

    // 0x10D1F0  RemoveBuilding(enum GameCore::BuildingTypes))
    void RemoveBuilding(GameCore::BuildingTypes a0) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::City::Buildings*, GameCore::BuildingTypes)> f{
            "?RemoveBuilding@Buildings@City@GameCore@@QEAAXW4BuildingTypes@3@@Z", 0x10D1F0 };
        f(this, a0);
    }

    // 0x10D3E0  RemoveGreatWorkSlots(enum GameCore::BuildingTypes))
    void RemoveGreatWorkSlots(GameCore::BuildingTypes a0) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::City::Buildings*, GameCore::BuildingTypes)> f{
            "?RemoveGreatWorkSlots@Buildings@City@GameCore@@AEAAXW4BuildingTypes@3@@Z", 0x10D3E0 };
        f(this, a0);
    }

    // 0x10D5C0  RemoveYieldModifier(enum GameCore::BuildingTypes, enum GameCore::YieldTypes))
    void RemoveYieldModifier(GameCore::BuildingTypes a0, GameCore::YieldTypes a1) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::City::Buildings*, GameCore::BuildingTypes, GameCore::YieldTypes)> f{
            "?RemoveYieldModifier@Buildings@City@GameCore@@AEAAXW4BuildingTypes@3@W4YieldTypes@3@@Z", 0x10D5C0 };
        f(this, a0, a1);
    }

    // 0x10D670  ReplaceBuilding(enum GameCore::BuildingTypes, enum GameCore::BuildingTypes))
    void ReplaceBuilding(GameCore::BuildingTypes a0, GameCore::BuildingTypes a1) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::City::Buildings*, GameCore::BuildingTypes, GameCore::BuildingTypes)> f{
            "?ReplaceBuilding@Buildings@City@GameCore@@QEAAXW4BuildingTypes@3@0@Z", 0x10D670 };
        f(this, a0, a1);
    }

    // 0x10DE30  Reset()
    void Reset() {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::City::Buildings*)> f{
            "?Reset@Buildings@City@GameCore@@QEAAXXZ", 0x10DE30 };
        f(this);
    }

    // 0x10E090  RestoreVisibility()
    void RestoreVisibility() {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::City::Buildings*)> f{
            "?RestoreVisibility@Buildings@City@GameCore@@QEAAXXZ", 0x10E090 };
        f(this);
    }

    // 0x10E1B0  RestoreVisualState()
    void RestoreVisualState() {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::City::Buildings*)> f{
            "?RestoreVisualState@Buildings@City@GameCore@@QEAAXXZ", 0x10E1B0 };
        f(this);
    }

    // 0x10E5E0  SetBuildingLocation(enum GameCore::BuildingTypes, int))
    void SetBuildingLocation(GameCore::BuildingTypes a0, int a1) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::City::Buildings*, GameCore::BuildingTypes, int)> f{
            "?SetBuildingLocation@Buildings@City@GameCore@@QEAAXW4BuildingTypes@3@H@Z", 0x10E5E0 };
        f(this, a0, a1);
    }

    // 0x10E730  SetBuildingNameOverride(enum GameCore::BuildingTypes, class Localization::String))
    void SetBuildingNameOverride(GameCore::BuildingTypes a0, std::string a1) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::City::Buildings*, GameCore::BuildingTypes, std::string)> f{
            "?SetBuildingNameOverride@Buildings@City@GameCore@@QEAAXW4BuildingTypes@3@VString@Localization@@@Z", 0x10E730 };
        f(this, a0, a1);
    }

    // 0x10E880  SetEraCreatedToGameEra(enum GameCore::BuildingTypes))
    void SetEraCreatedToGameEra(GameCore::BuildingTypes a0) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::City::Buildings*, GameCore::BuildingTypes)> f{
            "?SetEraCreatedToGameEra@Buildings@City@GameCore@@QEAAXW4BuildingTypes@3@@Z", 0x10E880 };
        f(this, a0);
    }

    // 0x10E8B0  SetPillaged(enum GameCore::BuildingTypes, bool, bool, enum GameCore::PlayerTypes))
    void SetPillaged(GameCore::BuildingTypes a0, bool a1, bool a2, GameCore::PlayerTypes a3) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::City::Buildings*, GameCore::BuildingTypes, bool, bool, GameCore::PlayerTypes)> f{
            "?SetPillaged@Buildings@City@GameCore@@QEAAXW4BuildingTypes@3@_N1W4PlayerTypes@3@@Z", 0x10E8B0 };
        f(this, a0, a1, a2, a3);
    }
};

}  // namespace City
}  // namespace GameCore

