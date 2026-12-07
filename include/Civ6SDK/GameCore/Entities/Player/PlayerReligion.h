#pragma once
// ============================================================================
// Civ6SDK/GameCore/Entities/Player/PlayerReligion.h
//
// GameCore::Player::Religion —— 宗教（信仰 / 万神殿 / 传教）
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
class Religion {
public:
    // 0x3123F0  AddBeliefYield(enum GameCore::BeliefYieldTypes, enum GameCore::YieldTypes, int, int,)
    void AddBeliefYield(GameCore::BeliefYieldTypes a0, GameCore::YieldTypes a1, int a2, int a3, GameCore::DistrictTypes a4) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Player::Religion*, GameCore::BeliefYieldTypes, GameCore::YieldTypes, int, int, GameCore::DistrictTypes)> f{
            "?AddBeliefYield@Religion@Player@GameCore@@QEAAXW4BeliefYieldTypes@3@W4YieldTypes@3@HHW4DistrictTypes@3@@Z", 0x3123f0 };
        f(this, a0, a1, a2, a3, a4);
    }

    // 0x312460  AddReligiousBuildingModifier(enum GameCore::YieldTypes, int, bool))
    void AddReligiousBuildingModifier(GameCore::YieldTypes a0, int a1, bool a2) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Player::Religion*, GameCore::YieldTypes, int, bool)> f{
            "?AddReligiousBuildingModifier@Religion@Player@GameCore@@QEAAXW4YieldTypes@3@H_N@Z", 0x312460 };
        f(this, a0, a1, a2);
    }

    // 0x312F10  CanAffordBuilding(unsigned int, enum GameCore::BuildingTypes) const)
    bool CanAffordBuilding(unsigned int a0, GameCore::BuildingTypes a1) const {
        static Civ6SDK::GameCoreFunction<bool(__fastcall*)(const GameCore::Player::Religion*, unsigned int, GameCore::BuildingTypes)> f{
            "?CanAffordBuilding@Religion@Player@GameCore@@QEBA_NIW4BuildingTypes@3@@Z", 0x312f10 };
        return f(this, a0, a1);
    }

    // 0x312F80  CanAffordDistrict(unsigned int, enum GameCore::DistrictTypes) const)
    bool CanAffordDistrict(unsigned int a0, GameCore::DistrictTypes a1) const {
        static Civ6SDK::GameCoreFunction<bool(__fastcall*)(const GameCore::Player::Religion*, unsigned int, GameCore::DistrictTypes)> f{
            "?CanAffordDistrict@Religion@Player@GameCore@@QEBA_NIW4DistrictTypes@3@@Z", 0x312f80 };
        return f(this, a0, a1);
    }

    // 0x312FF0  CanAffordUnit(unsigned int, enum GameCore::UnitTypes, enum GameCore::MilitaryFormat)
    bool CanAffordUnit(unsigned int a0, GameCore::UnitTypes a1, GameCore::MilitaryFormationTypes a2) const {
        static Civ6SDK::GameCoreFunction<bool(__fastcall*)(const GameCore::Player::Religion*, unsigned int, GameCore::UnitTypes, GameCore::MilitaryFormationTypes)> f{
            "?CanAffordUnit@Religion@Player@GameCore@@QEBA_NIW4UnitTypes@3@W4MilitaryFormationTypes@3@@Z", 0x312ff0 };
        return f(this, a0, a1, a2);
    }

    // 0x313070  CanCreatePantheon(bool) const)
    bool CanCreatePantheon(bool a0) const {
        static Civ6SDK::GameCoreFunction<bool(__fastcall*)(const GameCore::Player::Religion*, bool)> f{
            "?CanCreatePantheon@Religion@Player@GameCore@@QEBA_N_N@Z", 0x313070 };
        return f(this, a0);
    }

    // 0x313120  ChangeFaithBalance(class FixedPointT<8>))
    void ChangeFaithBalance(Types::FixedPointT<8> a0) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Player::Religion*, Types::FixedPointT<8>)> f{
            "?ChangeFaithBalance@Religion@Player@GameCore@@QEAAXV?$FixedPointT@$07@@@Z", 0x313120 };
        f(this, a0);
    }

    // 0x3131A0  ChangeNumBeliefsEarned(int))
    void ChangeNumBeliefsEarned(int a0) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Player::Religion*, int)> f{
            "?ChangeNumBeliefsEarned@Religion@Player@GameCore@@QEAAXH@Z", 0x3131a0 };
        f(this, a0);
    }

    // 0x3132c0  CheckNewPurchases(class FixedPointT<8>))
    void CheckNewPurchases(Types::FixedPointT<8> a0) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Player::Religion*, Types::FixedPointT<8>)> f{
            "?CheckNewPurchases@Religion@Player@GameCore@@QEAAXV?$FixedPointT@$07@@@Z", 0x3132c0 };
        f(this, a0);
    }

    // 0x313880  CheckNotifications()
    void CheckNotifications() {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Player::Religion*)> f{
            "?CheckNotifications@Religion@Player@GameCore@@QEAAXXZ", 0x313880 };
        f(this);
    }

    // 0x313EC0  DoReligion()
    void DoReligion() {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Player::Religion*)> f{
            "?DoReligion@Religion@Player@GameCore@@QEAAXXZ", 0x313ec0 };
        f(this);
    }

    // 0x314040  GetAdjacentCityReligiousPressure(enum GameCore::ReligionTypes, class GameCore::City::Instance const *,)
    Types::FixedPointT<8> GetAdjacentCityReligiousPressure(GameCore::ReligionTypes a0, GameCore::City::Instance const* a1, GameCore::City::Instance const* a2) const {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(const GameCore::Player::Religion*, GameCore::ReligionTypes, GameCore::City::Instance const*, GameCore::City::Instance const*, Types::FixedPointT<8>*)> f{
            "?GetAdjacentCityReligiousPressure@Religion@Player@GameCore@@QEBA?AV?$FixedPointT@$07@@W4ReligionTypes@3@PEBVInstance@City@3@1@Z", 0x314040 };
        Types::FixedPointT<8> out{};
        f(this, a0, a1, a2, &out);
        return out;
    }

    // 0x314300  GetEnableWallAttackWholeGameSameReligionPromotionClass(enum GameCore::UnitPromotionClassTypes) const)
    bool GetEnableWallAttackWholeGameSameReligionPromotionClass(GameCore::UnitPromotionClassTypes a0) const {
        static Civ6SDK::GameCoreFunction<bool(__fastcall*)(const GameCore::Player::Religion*, GameCore::UnitPromotionClassTypes)> f{
            "?GetEnableWallAttackWholeGameSameReligionPromotionClass@Religion@Player@GameCore@@QEBA_NW4UnitPromotionClassTypes@3@@Z", 0x314300 };
        return f(this, a0);
    }

    // 0x314340  GetFaithFromPeacefulReligionFounders(void) const)
    int GetFaithFromPeacefulReligionFounders() const {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(const GameCore::Player::Religion*)> f{
            "?GetFaithFromPeacefulReligionFounders@Religion@Player@GameCore@@QEBAHXZ", 0x314340 };
        return f(this);
    }

    // 0x314450  GetFaithYield(void) const)
    Types::FixedPointT<8> GetFaithYield() const {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(const GameCore::Player::Religion*, Types::FixedPointT<8>*)> f{
            "?GetFaithYield@Religion@Player@GameCore@@QEBA?AV?$FixedPointT@$07@@XZ", 0x314450 };
        Types::FixedPointT<8> out{};
        f(this, &out);
        return out;
    }

    // 0x3146b0  GetReligionInMajorityOfCities(void) const)
    GameCore::ReligionTypes GetReligionInMajorityOfCities() const {
        static Civ6SDK::GameCoreFunction<GameCore::ReligionTypes(__fastcall*)(const GameCore::Player::Religion*)> f{
            "?GetReligionInMajorityOfCities@Religion@Player@GameCore@@QEBA?AW4ReligionTypes@3@XZ", 0x3146b0 };
        return f(this);
    }

    // 0x314810  GetReligionTypeCreated(void) const)
    GameCore::ReligionTypes GetReligionTypeCreated() const {
        static Civ6SDK::GameCoreFunction<GameCore::ReligionTypes(__fastcall*)(const GameCore::Player::Religion*)> f{
            "?GetReligionTypeCreated@Religion@Player@GameCore@@QEBA?AW4ReligionTypes@3@XZ", 0x314810 };
        return f(this);
    }

    // 0x314890  GetSpreadModifier(void) const)
    int GetSpreadModifier() const {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(const GameCore::Player::Religion*)> f{
            "?GetSpreadModifier@Religion@Player@GameCore@@QEBAHXZ", 0x314890 };
        return f(this);
    }

    // 0x3148E0  GetUnitsReligionStrengthByReligion(enum GameCore::ReligionTypes) const)
    int GetUnitsReligionStrengthByReligion(GameCore::ReligionTypes a0) const {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(const GameCore::Player::Religion*, GameCore::ReligionTypes)> f{
            "?GetUnitsReligionStrengthByReligion@Religion@Player@GameCore@@QEBAHW4ReligionTypes@3@@Z", 0x3148e0 };
        return f(this, a0);
    }

    // 0x314930  GetWorshipBuilding(void) const)
    GameCore::BuildingTypes GetWorshipBuilding() const {
        static Civ6SDK::GameCoreFunction<GameCore::BuildingTypes(__fastcall*)(const GameCore::Player::Religion*)> f{
            "?GetWorshipBuilding@Religion@Player@GameCore@@QEBA?AW4BuildingTypes@3@XZ", 0x314930 };
        return f(this);
    }

    // 0x314980  GetYieldFromBeliefs(enum GameCore::YieldTypes) const)
    Types::FixedPointT<8> GetYieldFromBeliefs(GameCore::YieldTypes a0) const {
        static Civ6SDK::GameCoreFunction<Types::FixedPointT<8>(__fastcall*)(const GameCore::Player::Religion*, GameCore::YieldTypes)> f{
            "?GetYieldFromBeliefs@Religion@Player@GameCore@@QEBA?AV?$FixedPointT@$07@@W4YieldTypes@3@@Z", 0x314980 };
        return f(this, a0);
    }

    // 0x314AF0  HasCreatedReligion(void) const)
    bool HasCreatedReligion() const {
        static Civ6SDK::GameCoreFunction<bool(__fastcall*)(const GameCore::Player::Religion*)> f{
            "?HasCreatedReligion@Religion@Player@GameCore@@QEBA_NXZ", 0x314af0 };
        return f(this);
    }

    // 0x314b40  HasReligiousFoundingUnit(void) const)
    bool HasReligiousFoundingUnit() const {
        static Civ6SDK::GameCoreFunction<bool(__fastcall*)(const GameCore::Player::Religion*)> f{
            "?HasReligiousFoundingUnit@Religion@Player@GameCore@@QEBA_NXZ", 0x314b40 };
        return f(this);
    }

    // 0x314D70  IsReligionCreatedBy(enum GameCore::ReligionTypes, enum GameCore::PlayerTypes) const)
    bool IsReligionCreatedBy(GameCore::ReligionTypes a0, GameCore::PlayerTypes a1) const {
        static Civ6SDK::GameCoreFunction<bool(__fastcall*)(const GameCore::Player::Religion*, GameCore::ReligionTypes, GameCore::PlayerTypes)> f{
            "?IsReligionCreatedBy@Religion@Player@GameCore@@QEBA_NW4ReligionTypes@3@W4PlayerTypes@3@@Z", 0x314d70 };
        return f(this, a0, a1);
    }

    // 0x314DE0  OnGreatPersonActivated(class GameCore::Unit::Instance *, enum GameCore::GreatPersonIndividua)
    void OnGreatPersonActivated(GameCore::Unit::Instance* a0, GameCore::GreatPersonIndividualTypes a1) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Player::Religion*, GameCore::Unit::Instance*, GameCore::GreatPersonIndividualTypes)> f{
            "?OnGreatPersonActivated@Religion@Player@GameCore@@QEAAXPEAVInstance@Unit@3@W4GreatPersonIndividualTypes@3@@Z", 0x314de0 };
        f(this, a0, a1);
    }

    // 0x314EE0  Reset()
    void Reset() {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Player::Religion*)> f{
            "?Reset@Religion@Player@GameCore@@QEAAXXZ", 0x314ee0 };
        f(this);
    }

    // 0x3152a0  SetAdoptsAllyFoundedReligions(bool))
    void SetAdoptsAllyFoundedReligions(bool a0) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Player::Religion*, bool)> f{
            "?SetAdoptsAllyFoundedReligions@Religion@Player@GameCore@@QEAAX_N@Z", 0x3152a0 };
        f(this, a0);
    }

    // 0x3152d0  SetFaithBalance(class FixedPointT<8>))
    void SetFaithBalance(Types::FixedPointT<8> a0) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Player::Religion*, Types::FixedPointT<8>)> f{
            "?SetFaithBalance@Religion@Player@GameCore@@QEAAXV?$FixedPointT@$07@@@Z", 0x3152d0 };
        f(this, a0);
    }

    // 0x315360  SetFaithRateChange(class FixedPointT<8>))
    void SetFaithRateChange(Types::FixedPointT<8> a0) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Player::Religion*, Types::FixedPointT<8>)> f{
            "?SetFaithRateChange@Religion@Player@GameCore@@QEAAXV?$FixedPointT@$07@@@Z", 0x315360 };
        f(this, a0);
    }

    // 0x3153c0  SetGainsAllFollowerBeliefs(bool))
    void SetGainsAllFollowerBeliefs(bool a0) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Player::Religion*, bool)> f{
            "?SetGainsAllFollowerBeliefs@Religion@Player@GameCore@@QEAAX_N@Z", 0x3153c0 };
        f(this, a0);
    }

    // 0x3153F0  SetGreatPersonFounder(enum GameCore::GreatPersonIndividualTypes))
    void SetGreatPersonFounder(GameCore::GreatPersonIndividualTypes a0) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Player::Religion*, GameCore::GreatPersonIndividualTypes)> f{
            "?SetGreatPersonFounder@Religion@Player@GameCore@@QEAAXW4GreatPersonIndividualTypes@3@@Z", 0x3153f0 };
        f(this, a0);
    }

    // 0x315420  SetHolyCity(class GameCore::City::Instance *))
    void SetHolyCity(GameCore::City::Instance* a0) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Player::Religion*, GameCore::City::Instance*)> f{
            "?SetHolyCity@Religion@Player@GameCore@@QEAAXPEAVInstance@City@3@@Z", 0x315420 };
        f(this, a0);
    }

    // 0x315490  SetLaunchedInquisition(bool))
    void SetLaunchedInquisition(bool a0) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Player::Religion*, bool)> f{
            "?SetLaunchedInquisition@Religion@Player@GameCore@@QEAAX_N@Z", 0x315490 };
        f(this, a0);
    }

    // 0x3154c0  SetPantheon(enum GameCore::BeliefTypes))
    void SetPantheon(GameCore::BeliefTypes a0) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Player::Religion*, GameCore::BeliefTypes)> f{
            "?SetPantheon@Religion@Player@GameCore@@QEAAXW4BeliefTypes@3@@Z", 0x3154c0 };
        f(this, a0);
    }

    // 0x3154F0  SetSpreadModifier(int, enum GameCore::TechTypes, int))
    void SetSpreadModifier(int a0, GameCore::TechTypes a1, int a2) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Player::Religion*, int, GameCore::TechTypes, int)> f{
            "?SetSpreadModifier@Religion@Player@GameCore@@QEAAXHW4TechTypes@3@H@Z", 0x3154f0 };
        f(this, a0, a1, a2);
    }

    // 0x315560  SetTreatAllyCapitalAsHolyCity(bool))
    void SetTreatAllyCapitalAsHolyCity(bool a0) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Player::Religion*, bool)> f{
            "?SetTreatAllyCapitalAsHolyCity@Religion@Player@GameCore@@QEAAX_N@Z", 0x315560 };
        f(this, a0);
    }

    // 0x315590  SetTreatHolySitesAsHolyCities(bool))
    void SetTreatHolySitesAsHolyCities(bool a0) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Player::Religion*, bool)> f{
            "?SetTreatHolySitesAsHolyCities@Religion@Player@GameCore@@QEAAX_N@Z", 0x315590 };
        f(this, a0);
    }

    // 0x3155c0  SpreadMyReligion()
    void SpreadMyReligion() {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Player::Religion*)> f{
            "?SpreadMyReligion@Religion@Player@GameCore@@QEAAXXZ", 0x3155c0 };
        f(this);
    }

    // 0x3156b0  SpreadReligionFromOneCity(enum GameCore::ReligionTypes, class GameCore::City::Instance *))
    void SpreadReligionFromOneCity(GameCore::ReligionTypes a0, GameCore::City::Instance* a1) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Player::Religion*, GameCore::ReligionTypes, GameCore::City::Instance*)> f{
            "?SpreadReligionFromOneCity@Religion@Player@GameCore@@QEAAXW4ReligionTypes@3@PEAVInstance@City@3@@Z", 0x3156b0 };
        f(this, a0, a1);
    }

    // 0x315BF0  Uninitialize()
    void Uninitialize() {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Player::Religion*)> f{
            "?Uninitialize@Religion@Player@GameCore@@QEAAXXZ", 0x315bf0 };
        f(this);
    }
};

}  // namespace Player
}  // namespace GameCore

