#pragma once
// ============================================================================
// Civ6SDK/GameCore/Entities/Player/PlayerDistricts.h
//
// GameCore::Player::Districts —— 玩家区域 —— 34/39 = 87%
//
// 签名来自 GameCore_XP2_FinalRelease.map，用 tools/rva_to_symbol.exe
// 确认在 Loader 符号库中存在。只收两者都有的。
// ============================================================================

#include "Civ6SDK/GameCore/Entities/Common.h"

struct lua_State;

namespace GameCore {
namespace Player {
class Districts {
public:
    // 0x2C3550  AddDistrictAndBuildingsCreateUnitWithAbilityByClass(enum GameCore::UnitAbilityTypes, enum GameCore::DistrictTypes, enum G)
    void AddDistrictAndBuildingsCreateUnitWithAbilityByClass(GameCore::UnitAbilityTypes a0, GameCore::DistrictTypes a1, GameCore::UnitPromotionClassTypes a2) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Player::Districts*, GameCore::UnitAbilityTypes, GameCore::DistrictTypes, GameCore::UnitPromotionClassTypes)> f{
            "?AddDistrictAndBuildingsCreateUnitWithAbilityByClass@Districts@Player@GameCore@@QEAAXW4UnitAbilityTypes@3@W4DistrictTypes@3@W4UnitPromotionClassTypes@3@@Z", 0x2c3550 };
        f(this, a0, a1, a2);
    }

    // 0x2C35B0  AddDistrictCreateUnit(enum GameCore::DistrictTypes, enum GameCore::UnitTypes))
    void AddDistrictCreateUnit(GameCore::DistrictTypes a0, GameCore::UnitTypes a1) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Player::Districts*, GameCore::DistrictTypes, GameCore::UnitTypes)> f{
            "?AddDistrictCreateUnit@Districts@Player@GameCore@@QEAAXW4DistrictTypes@3@W4UnitTypes@3@@Z", 0x2c35b0 };
        f(this, a0, a1);
    }

    // 0x2C3690  AddDistrictCreateYield(enum GameCore::YieldTypes, enum GameCore::DistrictTypes, int, bool, b)
    void AddDistrictCreateYield(GameCore::YieldTypes a0, GameCore::DistrictTypes a1, int a2, bool a3, bool a4, GameCore::ImprovementTypes a5) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Player::Districts*, GameCore::YieldTypes, GameCore::DistrictTypes, int, bool, bool, GameCore::ImprovementTypes)> f{
            "?AddDistrictCreateYield@Districts@Player@GameCore@@QEAAXW4YieldTypes@3@W4DistrictTypes@3@H_N2W4ImprovementTypes@3@@Z", 0x2c3690 };
        f(this, a0, a1, a2, a3, a4, a5);
    }

    // 0x2C3930  CanEverZone(enum GameCore::DistrictTypes) const)
    bool CanEverZone(GameCore::DistrictTypes a0) const {
        static Civ6SDK::GameCoreFunction<bool(__fastcall*)(const GameCore::Player::Districts*, GameCore::DistrictTypes)> f{
            "?CanEverZone@Districts@Player@GameCore@@QEBA_NW4DistrictTypes@3@@Z", 0x2c3930 };
        return f(this, a0);
    }

    // 0x2C3A80  Create(int, int, enum GameCore::DistrictTypes, class GameCore::City::Instanc)
    GameCore::District::Instance* Create(int a0, int a1, GameCore::DistrictTypes a2, GameCore::City::Instance* a3) {
        static Civ6SDK::GameCoreFunction<GameCore::District::Instance*(__fastcall*)(GameCore::Player::Districts*, int, int, GameCore::DistrictTypes, GameCore::City::Instance*)> f{
            "?Create@Districts@Player@GameCore@@QEAAPEAVInstance@District@3@HHW4DistrictTypes@3@PEAV4City@3@@Z", 0x2c3a80 };
        return f(this, a0, a1, a2, a3);
    }

    // 0x2C3B90  CreateDistrictAndBuildingsCreateUnitWithAbilityByClass(enum GameCore::DistrictTypes, class GameCore::City::Instance *))
    void CreateDistrictAndBuildingsCreateUnitWithAbilityByClass(GameCore::DistrictTypes a0, GameCore::City::Instance* a1) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Player::Districts*, GameCore::DistrictTypes, GameCore::City::Instance*)> f{
            "?CreateDistrictAndBuildingsCreateUnitWithAbilityByClass@Districts@Player@GameCore@@QEAAXW4DistrictTypes@3@PEAVInstance@City@3@@Z", 0x2c3b90 };
        f(this, a0, a1);
    }

    // 0x2C3D20  GetBuildDistrict(enum GameCore::DistrictTypes) const)
    GameCore::DistrictTypes GetBuildDistrict(GameCore::DistrictTypes a0) const {
        static Civ6SDK::GameCoreFunction<GameCore::DistrictTypes(__fastcall*)(const GameCore::Player::Districts*, GameCore::DistrictTypes)> f{
            "?GetBuildDistrict@Districts@Player@GameCore@@QEBA?AW4DistrictTypes@3@W443@@Z", 0x2c3d20 };
        return f(this, a0);
    }

    // 0x2C3D80  GetDistrictCreationUnit(enum GameCore::DistrictTypes) const)
    GameCore::UnitTypes GetDistrictCreationUnit(GameCore::DistrictTypes a0) const {
        static Civ6SDK::GameCoreFunction<GameCore::UnitTypes(__fastcall*)(const GameCore::Player::Districts*, GameCore::DistrictTypes)> f{
            "?GetDistrictCreationUnit@Districts@Player@GameCore@@QEBA?AW4UnitTypes@3@W4DistrictTypes@3@@Z", 0x2c3d80 };
        return f(this, a0);
    }

    // 0x2C3E90  GetMilitaryDomainDistrict(enum GameCore::DomainTypes) const)
    GameCore::DistrictTypes GetMilitaryDomainDistrict(GameCore::DomainTypes a0) const {
        static Civ6SDK::GameCoreFunction<GameCore::DistrictTypes(__fastcall*)(const GameCore::Player::Districts*, GameCore::DomainTypes)> f{
            "?GetMilitaryDomainDistrict@Districts@Player@GameCore@@QEBA?AW4DistrictTypes@3@W4DomainTypes@3@@Z", 0x2c3e90 };
        return f(this, a0);
    }

    // 0x2C3F20  GetNumDistrictsOfType(enum GameCore::DistrictTypes, bool, bool) const)
    int GetNumDistrictsOfType(GameCore::DistrictTypes a0, bool a1, bool a2) const {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(const GameCore::Player::Districts*, GameCore::DistrictTypes, bool, bool)> f{
            "?GetNumDistrictsOfType@Districts@Player@GameCore@@QEBAHW4DistrictTypes@3@_N1@Z", 0x2c3f20 };
        return f(this, a0, a1, a2);
    }

    // 0x2C40A0  HasAnyRequiredFeatures(void) const)
    bool HasAnyRequiredFeatures() const {
        static Civ6SDK::GameCoreFunction<bool(__fastcall*)(const GameCore::Player::Districts*)> f{
            "?HasAnyRequiredFeatures@Districts@Player@GameCore@@QEBA_NXZ", 0x2c40a0 };
        return f(this);
    }

    // 0x2C40F0  HasThisRequiredFeatureForSpecialtyDistrict(enum GameCore::FeatureTypes, enum GameCore::DistrictTypes) const)
    bool HasThisRequiredFeatureForSpecialtyDistrict(GameCore::FeatureTypes a0, GameCore::DistrictTypes a1) const {
        static Civ6SDK::GameCoreFunction<bool(__fastcall*)(const GameCore::Player::Districts*, GameCore::FeatureTypes, GameCore::DistrictTypes)> f{
            "?HasThisRequiredFeatureForSpecialtyDistrict@Districts@Player@GameCore@@QEBA_NW4FeatureTypes@3@W4DistrictTypes@3@@Z", 0x2c40f0 };
        return f(this, a0, a1);
    }

    // 0x2C4150  HaveCivicToZone(enum GameCore::DistrictTypes, enum GameCore::CivicTypes *) const)
    bool HaveCivicToZone(GameCore::DistrictTypes a0, GameCore::CivicTypes* a1) const {
        static Civ6SDK::GameCoreFunction<bool(__fastcall*)(const GameCore::Player::Districts*, GameCore::DistrictTypes, GameCore::CivicTypes*)> f{
            "?HaveCivicToZone@Districts@Player@GameCore@@QEBA_NW4DistrictTypes@3@PEAW4CivicTypes@3@@Z", 0x2c4150 };
        return f(this, a0, a1);
    }

    // 0x2C43D0  HaveTechToZone(enum GameCore::DistrictTypes, enum GameCore::TechTypes *) const)
    bool HaveTechToZone(GameCore::DistrictTypes a0, GameCore::TechTypes* a1) const {
        static Civ6SDK::GameCoreFunction<bool(__fastcall*)(const GameCore::Player::Districts*, GameCore::DistrictTypes, GameCore::TechTypes*)> f{
            "?HaveTechToZone@Districts@Player@GameCore@@QEBA_NW4DistrictTypes@3@PEAW4TechTypes@3@@Z", 0x2c43d0 };
        return f(this, a0, a1);
    }

    // 0x2C44B0  Initialize(class GameCore::Player::Instance *))
    void Initialize(GameCore::Player::Instance* a0) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Player::Districts*, GameCore::Player::Instance*)> f{
            "?Initialize@Districts@Player@GameCore@@QEAAXPEAVInstance@23@@Z", 0x2c44b0 };
        f(this, a0);
    }

    // 0x2C4510  OnBuildingConstructed(class GameCore::City::Instance *, enum GameCore::BuildingTypes, int, )
    void OnBuildingConstructed(GameCore::City::Instance* a0, GameCore::BuildingTypes a1, int a2, bool a3) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Player::Districts*, GameCore::City::Instance*, GameCore::BuildingTypes, int, bool)> f{
            "?OnBuildingConstructed@Districts@Player@GameCore@@QEAAXPEAVInstance@City@3@W4BuildingTypes@3@H_N@Z", 0x2c4510 };
        f(this, a0, a1, a2, a3);
    }

    // 0x2C45B0  OnDistrictConstructed(class GameCore::District::Instance *, bool))
    void OnDistrictConstructed(GameCore::District::Instance* a0, bool a1) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Player::Districts*, GameCore::District::Instance*, bool)> f{
            "?OnDistrictConstructed@Districts@Player@GameCore@@QEAAXPEAVInstance@District@3@_N@Z", 0x2c45b0 };
        f(this, a0, a1);
    }

    // 0x2C4810  RecomputeAllCosts()
    void RecomputeAllCosts() {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Player::Districts*)> f{
            "?RecomputeAllCosts@Districts@Player@GameCore@@QEAAXXZ", 0x2c4810 };
        f(this);
    }

    // 0x2C4880  RecomputeCost(enum GameCore::DistrictTypes))
    int RecomputeCost(GameCore::DistrictTypes a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(GameCore::Player::Districts*, GameCore::DistrictTypes)> f{
            "?RecomputeCost@Districts@Player@GameCore@@QEAAHW4DistrictTypes@3@@Z", 0x2c4880 };
        return f(this, a0);
    }

    // 0x2C4CA0  RemoveDistrictAndBuildingsCreateUnitWithAbilityByClass(enum GameCore::UnitAbilityTypes, enum GameCore::DistrictTypes, enum G)
    void RemoveDistrictAndBuildingsCreateUnitWithAbilityByClass(GameCore::UnitAbilityTypes a0, GameCore::DistrictTypes a1, GameCore::UnitPromotionClassTypes a2) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Player::Districts*, GameCore::UnitAbilityTypes, GameCore::DistrictTypes, GameCore::UnitPromotionClassTypes)> f{
            "?RemoveDistrictAndBuildingsCreateUnitWithAbilityByClass@Districts@Player@GameCore@@QEAAXW4UnitAbilityTypes@3@W4DistrictTypes@3@W4UnitPromotionClassTypes@3@@Z", 0x2c4ca0 };
        f(this, a0, a1, a2);
    }

    // 0x2C4D60  RemoveDistrictCreateUnit(enum GameCore::DistrictTypes))
    void RemoveDistrictCreateUnit(GameCore::DistrictTypes a0) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Player::Districts*, GameCore::DistrictTypes)> f{
            "?RemoveDistrictCreateUnit@Districts@Player@GameCore@@QEAAXW4DistrictTypes@3@@Z", 0x2c4d60 };
        f(this, a0);
    }

    // 0x2C4E20  RemoveDistrictCreateYield(enum GameCore::YieldTypes, enum GameCore::DistrictTypes))
    void RemoveDistrictCreateYield(GameCore::YieldTypes a0, GameCore::DistrictTypes a1) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Player::Districts*, GameCore::YieldTypes, GameCore::DistrictTypes)> f{
            "?RemoveDistrictCreateYield@Districts@Player@GameCore@@QEAAXW4YieldTypes@3@W4DistrictTypes@3@@Z", 0x2c4e20 };
        f(this, a0, a1);
    }

    // 0x2C5060  Reset()
    void Reset() {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Player::Districts*)> f{
            "?Reset@Districts@Player@GameCore@@QEAAXXZ", 0x2c5060 };
        f(this);
    }

    // 0x2C53B0  SetCanEverZone()
    void SetCanEverZone() {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Player::Districts*)> f{
            "?SetCanEverZone@Districts@Player@GameCore@@IEAAXXZ", 0x2c53b0 };
        f(this);
    }

    // 0x2C5710  SetDistrictUnlockCivic(enum GameCore::DistrictTypes, enum GameCore::CivicTypes))
    void SetDistrictUnlockCivic(GameCore::DistrictTypes a0, GameCore::CivicTypes a1) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Player::Districts*, GameCore::DistrictTypes, GameCore::CivicTypes)> f{
            "?SetDistrictUnlockCivic@Districts@Player@GameCore@@QEAAXW4DistrictTypes@3@W4CivicTypes@3@@Z", 0x2c5710 };
        f(this, a0, a1);
    }

    // 0x2C5760  SetDistrictUnlockTech(enum GameCore::DistrictTypes, enum GameCore::TechTypes))
    void SetDistrictUnlockTech(GameCore::DistrictTypes a0, GameCore::TechTypes a1) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Player::Districts*, GameCore::DistrictTypes, GameCore::TechTypes)> f{
            "?SetDistrictUnlockTech@Districts@Player@GameCore@@QEAAXW4DistrictTypes@3@W4TechTypes@3@@Z", 0x2c5760 };
        f(this, a0, a1);
    }

    // 0x2C57B0  Uninitialize()
    void Uninitialize() {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Player::Districts*)> f{
            "?Uninitialize@Districts@Player@GameCore@@QEAAXXZ", 0x2c57b0 };
        f(this);
    }
};

}  // namespace Player
}  // namespace GameCore

