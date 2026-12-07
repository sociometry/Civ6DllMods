#pragma once
// ============================================================================
// Civ6SDK/GameCore/Entities/Player/PlayerCulture.h
//
// GameCore::Player::Culture —— 单个玩家的文化（政策 / 伟人点 / 旅游）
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
class Culture {
public:
    // 0x27A310  AddCultureBombTrigger(enum GameCore::BuildingTypes, bool))
    void AddCultureBombTrigger(GameCore::BuildingTypes a0, bool a1) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Player::Culture*, GameCore::BuildingTypes, bool)> f{
            "?AddCultureBombTrigger@Culture@Player@GameCore@@QEAAXW4BuildingTypes@3@_N@Z", 0x27a310 };
        f(this, a0, a1);
    }

    // 0x27A370  AddCultureBombTrigger(enum GameCore::DistrictTypes, bool))
    void AddCultureBombTrigger(GameCore::DistrictTypes a0, bool a1) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Player::Culture*, GameCore::DistrictTypes, bool)> f{
            "?AddCultureBombTrigger@Culture@Player@GameCore@@QEAAXW4DistrictTypes@3@_N@Z", 0x27a370 };
        f(this, a0, a1);
    }

    // 0x27A3D0  AddCultureBombTrigger(enum GameCore::ImprovementTypes, bool))
    void AddCultureBombTrigger(GameCore::ImprovementTypes a0, bool a1) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Player::Culture*, GameCore::ImprovementTypes, bool)> f{
            "?AddCultureBombTrigger@Culture@Player@GameCore@@QEAAXW4ImprovementTypes@3@_N@Z", 0x27a3d0 };
        f(this, a0, a1);
    }

    // 0x27A630  AddTourismAtPlot(int, int))
    void AddTourismAtPlot(int a0, int a1) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Player::Culture*, int, int)> f{
            "?AddTourismAtPlot@Culture@Player@GameCore@@QEAAXHH@Z", 0x27a630 };
        f(this, a0, a1);
    }

    // 0x27A760  AddTourismIntoFavor(int, int))
    void AddTourismIntoFavor(int a0, int a1) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Player::Culture*, int, int)> f{
            "?AddTourismIntoFavor@Culture@Player@GameCore@@QEAAXHH@Z", 0x27a760 };
        f(this, a0, a1);
    }

    // 0x27A7B0  ApplyTourism()
    void ApplyTourism() {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Player::Culture*)> f{
            "?ApplyTourism@Culture@Player@GameCore@@QEAAXXZ", 0x27a7b0 };
        f(this);
    }

    // 0x27A8F0  BuildSlots(enum GameCore::GovernmentTypes))
    void BuildSlots(GameCore::GovernmentTypes a0) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Player::Culture*, GameCore::GovernmentTypes)> f{
            "?BuildSlots@Culture@Player@GameCore@@AEAAXW4GovernmentTypes@3@@Z", 0x27a8f0 };
        f(this, a0);
    }

    // 0x27B120  CalcFavorPerTurnFromCurrentBuildings(void) const)
    int CalcFavorPerTurnFromCurrentBuildings() const {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(const GameCore::Player::Culture*)> f{
            "?CalcFavorPerTurnFromCurrentBuildings@Culture@Player@GameCore@@QEBAHXZ", 0x27b120 };
        return f(this);
    }

    // 0x27BD40  CanChangeGovernment(enum GameCore::GovernmentTypes) const)
    bool CanChangeGovernment(GameCore::GovernmentTypes a0) const {
        static Civ6SDK::GameCoreFunction<bool(__fastcall*)(const GameCore::Player::Culture*, GameCore::GovernmentTypes)> f{
            "?CanChangeGovernment@Culture@Player@GameCore@@QEBA_NW4GovernmentTypes@3@@Z", 0x27bd40 };
        return f(this, a0);
    }

    // 0x27BDA0  CanChangeGovernmentAtAll(void) const)
    bool CanChangeGovernmentAtAll() const {
        static Civ6SDK::GameCoreFunction<bool(__fastcall*)(const GameCore::Player::Culture*)> f{
            "?CanChangeGovernmentAtAll@Culture@Player@GameCore@@QEBA_NXZ", 0x27bda0 };
        return f(this);
    }

    // 0x27BE60  CanFillAllPolicySlots(void) const)
    bool CanFillAllPolicySlots() const {
        static Civ6SDK::GameCoreFunction<bool(__fastcall*)(const GameCore::Player::Culture*)> f{
            "?CanFillAllPolicySlots@Culture@Player@GameCore@@QEBA_NXZ", 0x27be60 };
        return f(this);
    }

    // 0x27C0F0  CanPolicyBeSlotted(enum GameCore::PolicyTypes, enum GameCore::GovernmentTypes) const)
    bool CanPolicyBeSlotted(GameCore::PolicyTypes a0, GameCore::GovernmentTypes a1) const {
        static Civ6SDK::GameCoreFunction<bool(__fastcall*)(const GameCore::Player::Culture*, GameCore::PolicyTypes, GameCore::GovernmentTypes)> f{
            "?CanPolicyBeSlotted@Culture@Player@GameCore@@QEBA_NW4PolicyTypes@3@W4GovernmentTypes@3@@Z", 0x27c0f0 };
        return f(this, a0, a1);
    }

    // 0x27C320  CanProgress(enum GameCore::CivicTypes) const)
    bool CanProgress(GameCore::CivicTypes a0) const {
        static Civ6SDK::GameCoreFunction<bool(__fastcall*)(const GameCore::Player::Culture*, GameCore::CivicTypes)> f{
            "?CanProgress@Culture@Player@GameCore@@QEBA_NW4CivicTypes@3@@Z", 0x27c320 };
        return f(this, a0);
    }

    // 0x27C410  CanSlotPolicy(enum GameCore::PolicyTypes, int) const)
    bool CanSlotPolicy(GameCore::PolicyTypes a0, int a1) const {
        static Civ6SDK::GameCoreFunction<bool(__fastcall*)(const GameCore::Player::Culture*, GameCore::PolicyTypes, int)> f{
            "?CanSlotPolicy@Culture@Player@GameCore@@QEBA_NW4PolicyTypes@3@H@Z", 0x27c410 };
        return f(this, a0, a1);
    }

    // 0x27C520  CanTriggerBoost(enum GameCore::CivicTypes) const)
    bool CanTriggerBoost(GameCore::CivicTypes a0) const {
        static Civ6SDK::GameCoreFunction<bool(__fastcall*)(const GameCore::Player::Culture*, GameCore::CivicTypes)> f{
            "?CanTriggerBoost@Culture@Player@GameCore@@QEBA_NW4CivicTypes@3@@Z", 0x27c520 };
        return f(this, a0);
    }

    // 0x27C600  ChangeCulturalProgress(enum GameCore::CivicTypes, class FixedPointT<8>))
    bool ChangeCulturalProgress(GameCore::CivicTypes a0, Types::FixedPointT<8> a1) {
        static Civ6SDK::GameCoreFunction<bool(__fastcall*)(GameCore::Player::Culture*, GameCore::CivicTypes, Types::FixedPointT<8>)> f{
            "?ChangeCulturalProgress@Culture@Player@GameCore@@QEAA_NW4CivicTypes@3@V?$FixedPointT@$07@@@Z", 0x27c600 };
        return f(this, a0, a1);
    }

    // 0x27C740  ChangeCurrentCulturalProgress(class FixedPointT<8>))
    bool ChangeCurrentCulturalProgress(Types::FixedPointT<8> a0) {
        static Civ6SDK::GameCoreFunction<bool(__fastcall*)(GameCore::Player::Culture*, Types::FixedPointT<8>)> f{
            "?ChangeCurrentCulturalProgress@Culture@Player@GameCore@@QEAA_NV?$FixedPointT@$07@@@Z", 0x27c740 };
        return f(this, a0);
    }

    // 0x27C780  ChangeGreatWorkObjectTourismModifier(enum GameCore::GreatWorkObjectTypes, int))
    void ChangeGreatWorkObjectTourismModifier(GameCore::GreatWorkObjectTypes a0, int a1) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Player::Culture*, GameCore::GreatWorkObjectTypes, int)> f{
            "?ChangeGreatWorkObjectTourismModifier@Culture@Player@GameCore@@QEAAXW4GreatWorkObjectTypes@3@H@Z", 0x27c780 };
        f(this, a0, a1);
    }

    // 0x27C7E0  ChangeTourismModifier(int))
    void ChangeTourismModifier(int a0) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Player::Culture*, int)> f{
            "?ChangeTourismModifier@Culture@Player@GameCore@@QEAAXH@Z", 0x27c7e0 };
        f(this, a0);
    }

    // 0x27C810  ChangeTourismOn(enum GameCore::PlayerTypes, class FixedPointT<8>))
    void ChangeTourismOn(GameCore::PlayerTypes a0, Types::FixedPointT<8> a1) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Player::Culture*, GameCore::PlayerTypes, Types::FixedPointT<8>)> f{
            "?ChangeTourismOn@Culture@Player@GameCore@@QEAAXW4PlayerTypes@3@V?$FixedPointT@$07@@@Z", 0x27c810 };
        f(this, a0, a1);
    }

    // 0x27C860  CheckForDominance()
    void CheckForDominance() {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Player::Culture*)> f{
            "?CheckForDominance@Culture@Player@GameCore@@QEAAXXZ", 0x27c860 };
        f(this);
    }

    // 0x27CE10  CheckGovernmentNotifications()
    void CheckGovernmentNotifications() {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Player::Culture*)> f{
            "?CheckGovernmentNotifications@Culture@Player@GameCore@@QEAAXXZ", 0x27ce10 };
        f(this);
    }

    // 0x27CE70  CivicUnlocksGovernment(enum GameCore::CivicTypes) const)
    bool CivicUnlocksGovernment(GameCore::CivicTypes a0) const {
        static Civ6SDK::GameCoreFunction<bool(__fastcall*)(const GameCore::Player::Culture*, GameCore::CivicTypes)> f{
            "?CivicUnlocksGovernment@Culture@Player@GameCore@@QEBA_NW4CivicTypes@3@@Z", 0x27ce70 };
        return f(this, a0);
    }

    // 0x27CEC0  ClearPolicies(enum GameCore::GovernmentSlotTypes))
    void ClearPolicies(GameCore::GovernmentSlotTypes a0) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Player::Culture*, GameCore::GovernmentSlotTypes)> f{
            "?ClearPolicies@Culture@Player@GameCore@@QEAAXW4GovernmentSlotTypes@3@@Z", 0x27cec0 };
        f(this, a0);
    }

    // 0x27D070  ClearPolicySlot(int))
    bool ClearPolicySlot(int a0) {
        static Civ6SDK::GameCoreFunction<bool(__fastcall*)(GameCore::Player::Culture*, int)> f{
            "?ClearPolicySlot@Culture@Player@GameCore@@QEAA_NH@Z", 0x27d070 };
        return f(this, a0);
    }

    // 0x27D150  ComputeTourismOn(enum GameCore::PlayerTypes) const)
    Types::FixedPointT<8> ComputeTourismOn(GameCore::PlayerTypes a0) const {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(const GameCore::Player::Culture*, GameCore::PlayerTypes, Types::FixedPointT<8>*)> f{
            "?ComputeTourismOn@Culture@Player@GameCore@@QEBA?AV?$FixedPointT@$07@@W4PlayerTypes@3@@Z", 0x27d150 };
        Types::FixedPointT<8> out{};
        f(this, a0, &out);
        return out;
    }

    // 0x27D4E0  ComputeTouristsFrom(class GameCore::Player::Instance const *) const)
    int ComputeTouristsFrom(GameCore::Player::Instance const* a0) const {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(const GameCore::Player::Culture*, GameCore::Player::Instance const*)> f{
            "?ComputeTouristsFrom@Culture@Player@GameCore@@AEBAHPEBVInstance@23@@Z", 0x27d4e0 };
        return f(this, a0);
    }

    // 0x27D610  ComputeTurnsUntilDominant(enum GameCore::PlayerTypes))
    int ComputeTurnsUntilDominant(GameCore::PlayerTypes a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(GameCore::Player::Culture*, GameCore::PlayerTypes)> f{
            "?ComputeTurnsUntilDominant@Culture@Player@GameCore@@QEAAHW4PlayerTypes@3@@Z", 0x27d610 };
        return f(this, a0);
    }

    // 0x27D820  DistributeTourists()
    void DistributeTourists() {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Player::Culture*)> f{
            "?DistributeTourists@Culture@Player@GameCore@@QEAAXXZ", 0x27d820 };
        f(this);
    }

    // 0x27DA90  DoCulture()
    void DoCulture() {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Player::Culture*)> f{
            "?DoCulture@Culture@Player@GameCore@@QEAAXXZ", 0x27da90 };
        f(this);
    }

    // 0x27DE40  DoEndTurn()
    void DoEndTurn() {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Player::Culture*)> f{
            "?DoEndTurn@Culture@Player@GameCore@@QEAAXXZ", 0x27de40 };
        f(this);
    }

    // 0x27E3B0  EstimateTurnsTo(enum GameCore::CivicTypes) const)
    int EstimateTurnsTo(GameCore::CivicTypes a0) const {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(const GameCore::Player::Culture*, GameCore::CivicTypes)> f{
            "?EstimateTurnsTo@Culture@Player@GameCore@@QEBAHW4CivicTypes@3@@Z", 0x27e3b0 };
        return f(this, a0);
    }

    // 0x27E540  GetCostToUnlockPolicies(void) const)
    int GetCostToUnlockPolicies() const {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(const GameCore::Player::Culture*)> f{
            "?GetCostToUnlockPolicies@Culture@Player@GameCore@@QEBAHXZ", 0x27e540 };
        return f(this);
    }

    // 0x27E790  GetCulturalProgress(enum GameCore::CivicTypes) const)
    Types::FixedPointT<8> GetCulturalProgress(GameCore::CivicTypes a0) const {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(const GameCore::Player::Culture*, GameCore::CivicTypes, Types::FixedPointT<8>*)> f{
            "?GetCulturalProgress@Culture@Player@GameCore@@QEBA?AV?$FixedPointT@$07@@W4CivicTypes@3@@Z", 0x27e790 };
        Types::FixedPointT<8> out{};
        f(this, a0, &out);
        return out;
    }

    // 0x27E830  GetCultureCost(enum GameCore::CivicTypes) const)
    int GetCultureCost(GameCore::CivicTypes a0) const {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(const GameCore::Player::Culture*, GameCore::CivicTypes)> f{
            "?GetCultureCost@Culture@Player@GameCore@@QEBAHW4CivicTypes@3@@Z", 0x27e830 };
        return f(this, a0);
    }

    // 0x27E860  GetCultureYield(void) const)
    Types::FixedPointT<8> GetCultureYield() const {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(const GameCore::Player::Culture*, Types::FixedPointT<8>*)> f{
            "?GetCultureYield@Culture@Player@GameCore@@QEBA?AV?$FixedPointT@$07@@XZ", 0x27e860 };
        Types::FixedPointT<8> out{};
        f(this, &out);
        return out;
    }

    // 0x27E9B0  GetNumCivicsCompleted(bool) const)
    int GetNumCivicsCompleted(bool a0) const {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(const GameCore::Player::Culture*, bool)> f{
            "?GetNumCivicsCompleted@Culture@Player@GameCore@@QEBAH_N@Z", 0x27e9b0 };
        return f(this, a0);
    }

    // 0x27EA60  GetNumPoliciesEnactedSpecificType(enum GameCore::GovernmentSlotTypes) const)
    int GetNumPoliciesEnactedSpecificType(GameCore::GovernmentSlotTypes a0) const {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(const GameCore::Player::Culture*, GameCore::GovernmentSlotTypes)> f{
            "?GetNumPoliciesEnactedSpecificType@Culture@Player@GameCore@@QEBAHW4GovernmentSlotTypes@3@@Z", 0x27ea60 };
        return f(this, a0);
    }

    // 0x27EBB0  GetNumPoliciesUnlocked(void) const)
    int GetNumPoliciesUnlocked() const {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(const GameCore::Player::Culture*)> f{
            "?GetNumPoliciesUnlocked@Culture@Player@GameCore@@QEBAHXZ", 0x27ebb0 };
        return f(this);
    }

    // 0x27ED10  GetOtherGovernmentIntoleranceModifier(enum GameCore::GovernmentTypes, enum GameCore::GovernmentTypes) const)
    int GetOtherGovernmentIntoleranceModifier(GameCore::GovernmentTypes a0, GameCore::GovernmentTypes a1) const {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(const GameCore::Player::Culture*, GameCore::GovernmentTypes, GameCore::GovernmentTypes)> f{
            "?GetOtherGovernmentIntoleranceModifier@Culture@Player@GameCore@@QEBAHW4GovernmentTypes@3@0@Z", 0x27ed10 };
        return f(this, a0, a1);
    }

    // 0x27EDD0  GetPercentCompleteAllCivics(void) const)
    int GetPercentCompleteAllCivics() const {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(const GameCore::Player::Culture*)> f{
            "?GetPercentCompleteAllCivics@Culture@Player@GameCore@@QEBAHXZ", 0x27edd0 };
        return f(this);
    }

    // 0x27EED0  GetPolicyToUnlock(enum GameCore::BuildingTypes) const)
    int GetPolicyToUnlock(GameCore::BuildingTypes a0) const {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(const GameCore::Player::Culture*, GameCore::BuildingTypes)> f{
            "?GetPolicyToUnlock@Culture@Player@GameCore@@QEBAHW4BuildingTypes@3@@Z", 0x27eed0 };
        return f(this, a0);
    }

    // 0x27F030  GetTheoreticalTouristsFrom(class GameCore::Player::Instance const *) const)
    int GetTheoreticalTouristsFrom(GameCore::Player::Instance const* a0) const {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(const GameCore::Player::Culture*, GameCore::Player::Instance const*)> f{
            "?GetTheoreticalTouristsFrom@Culture@Player@GameCore@@AEBAHPEBVInstance@23@@Z", 0x27f030 };
        return f(this, a0);
    }

    // 0x27F120  GetTotalTouristsFromMyCiv(void) const)
    int GetTotalTouristsFromMyCiv() const {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(const GameCore::Player::Culture*)> f{
            "?GetTotalTouristsFromMyCiv@Culture@Player@GameCore@@AEBAHXZ", 0x27f120 };
        return f(this);
    }

    // 0x27F1C0  GetTourismAt(int, class Localization::String *) const)
    int GetTourismAt(int a0, std::string* a1) const {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(const GameCore::Player::Culture*, int, std::string*)> f{
            "?GetTourismAt@Culture@Player@GameCore@@QEBAHHPEAVString@Localization@@@Z", 0x27f1c0 };
        return f(this, a0, a1);
    }

    // 0x280490  GetTourismIntoFavorCalculated(void) const)
    int GetTourismIntoFavorCalculated() const {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(const GameCore::Player::Culture*)> f{
            "?GetTourismIntoFavorCalculated@Culture@Player@GameCore@@QEBAHXZ", 0x280490 };
        return f(this);
    }

    // 0x2805B0  GetTourismTooltipAt(int) const)
    std::string GetTourismTooltipAt(int a0) const {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(const GameCore::Player::Culture*, int, std::string*)> f{
            "?GetTourismTooltipAt@Culture@Player@GameCore@@QEBA?AVString@Localization@@H@Z", 0x2805b0 };
        std::string out{};
        f(this, a0, &out);
        return out;
    }

    // 0x280600  GetTouristsAt(int) const)
    int GetTouristsAt(int a0) const {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(const GameCore::Player::Culture*, int)> f{
            "?GetTouristsAt@Culture@Player@GameCore@@QEBAHH@Z", 0x280600 };
        return f(this, a0);
    }

    // 0x280660  GetTouristsFromTooltip(enum GameCore::PlayerTypes) const)
    std::string GetTouristsFromTooltip(GameCore::PlayerTypes a0) const {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(const GameCore::Player::Culture*, GameCore::PlayerTypes, std::string*)> f{
            "?GetTouristsFromTooltip@Culture@Player@GameCore@@QEBA?AVString@Localization@@W4PlayerTypes@3@@Z", 0x280660 };
        std::string out{};
        f(this, a0, &out);
        return out;
    }

    // 0x280C80  GetTouristsTo(void) const)
    int GetTouristsTo() const {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(const GameCore::Player::Culture*)> f{
            "?GetTouristsTo@Culture@Player@GameCore@@QEBAHXZ", 0x280c80 };
        return f(this);
    }

    // 0x280d20  GetTurnsLeft(enum GameCore::CivicTypes) const)
    int GetTurnsLeft(GameCore::CivicTypes a0) const {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(const GameCore::Player::Culture*, GameCore::CivicTypes)> f{
            "?GetTurnsLeft@Culture@Player@GameCore@@QEBAHW4CivicTypes@3@@Z", 0x280d20 };
        return f(this, a0);
    }

    // 0x280D90  GetTurnsLeft(enum GameCore::CivicTypes, class FixedPointT<8>) const)
    int GetTurnsLeft(GameCore::CivicTypes a0, Types::FixedPointT<8> a1) const {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(const GameCore::Player::Culture*, GameCore::CivicTypes, Types::FixedPointT<8>)> f{
            "?GetTurnsLeft@Culture@Player@GameCore@@QEBAHW4CivicTypes@3@V?$FixedPointT@$07@@@Z", 0x280d90 };
        return f(this, a0, a1);
    }

    // 0x280e60  GetTurnsUntilVictory(void) const)
    int GetTurnsUntilVictory() const {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(const GameCore::Player::Culture*)> f{
            "?GetTurnsUntilVictory@Culture@Player@GameCore@@QEBAHXZ", 0x280e60 };
        return f(this);
    }

    // 0x280f30  GrantRandomBoostGoodyHut(int, enum GameCore::BoostSource))
    void GrantRandomBoostGoodyHut(int a0, GameCore::BoostSource a1) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Player::Culture*, int, GameCore::BoostSource)> f{
            "?GrantRandomBoostGoodyHut@Culture@Player@GameCore@@QEAAXHW4BoostSource@3@@Z", 0x280f30 };
        f(this, a0, a1);
    }

    // 0x281350  GrantRandomBoostsByEra(int, enum GameCore::EraTypes, enum GameCore::EraTypes))
    void GrantRandomBoostsByEra(int a0, GameCore::EraTypes a1, GameCore::EraTypes a2) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Player::Culture*, int, GameCore::EraTypes, GameCore::EraTypes)> f{
            "?GrantRandomBoostsByEra@Culture@Player@GameCore@@QEAAXHW4EraTypes@3@0@Z", 0x281350 };
        f(this, a0, a1, a2);
    }

    // 0x281680  GrantRandomCivics(int))
    void GrantRandomCivics(int a0) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Player::Culture*, int)> f{
            "?GrantRandomCivics@Culture@Player@GameCore@@QEAAXH@Z", 0x281680 };
        f(this, a0);
    }

    // 0x2818f0  HasBoostBeenTriggered(enum GameCore::CivicTypes) const)
    bool HasBoostBeenTriggered(GameCore::CivicTypes a0) const {
        static Civ6SDK::GameCoreFunction<bool(__fastcall*)(const GameCore::Player::Culture*, GameCore::CivicTypes)> f{
            "?HasBoostBeenTriggered@Culture@Player@GameCore@@QEBA_NW4CivicTypes@3@@Z", 0x2818f0 };
        return f(this, a0);
    }

    // 0x281950  HasCivic(enum GameCore::CivicTypes) const)
    bool HasCivic(GameCore::CivicTypes a0) const {
        static Civ6SDK::GameCoreFunction<bool(__fastcall*)(const GameCore::Player::Culture*, GameCore::CivicTypes)> f{
            "?HasCivic@Culture@Player@GameCore@@QEBA_NW4CivicTypes@3@@Z", 0x281950 };
        return f(this, a0);
    }

    // 0x2819B0  HasCivicsFor(enum GameCore::BuildingTypes) const)
    bool HasCivicsFor(GameCore::BuildingTypes a0) const {
        static Civ6SDK::GameCoreFunction<bool(__fastcall*)(const GameCore::Player::Culture*, GameCore::BuildingTypes)> f{
            "?HasCivicsFor@Culture@Player@GameCore@@QEBA_NW4BuildingTypes@3@@Z", 0x2819b0 };
        return f(this, a0);
    }

    // 0x281A70  HasCivicsFor(enum GameCore::DistrictTypes) const)
    bool HasCivicsFor(GameCore::DistrictTypes a0) const {
        static Civ6SDK::GameCoreFunction<bool(__fastcall*)(const GameCore::Player::Culture*, GameCore::DistrictTypes)> f{
            "?HasCivicsFor@Culture@Player@GameCore@@QEBA_NW4DistrictTypes@3@@Z", 0x281a70 };
        return f(this, a0);
    }

    // 0x281b30  HasCivicsFor(enum GameCore::ImprovementTypes) const)
    bool HasCivicsFor(GameCore::ImprovementTypes a0) const {
        static Civ6SDK::GameCoreFunction<bool(__fastcall*)(const GameCore::Player::Culture*, GameCore::ImprovementTypes)> f{
            "?HasCivicsFor@Culture@Player@GameCore@@QEBA_NW4ImprovementTypes@3@@Z", 0x281b30 };
        return f(this, a0);
    }

    // 0x281bf0  HasCivicsFor(enum GameCore::UnitTypes) const)
    bool HasCivicsFor(GameCore::UnitTypes a0) const {
        static Civ6SDK::GameCoreFunction<bool(__fastcall*)(const GameCore::Player::Culture*, GameCore::UnitTypes)> f{
            "?HasCivicsFor@Culture@Player@GameCore@@QEBA_NW4UnitTypes@3@@Z", 0x281bf0 };
        return f(this, a0);
    }

    // 0x281CB0  HasFeaturesModifiedUnlock(enum GameCore::FeatureTypes) const)
    bool HasFeaturesModifiedUnlock(GameCore::FeatureTypes a0) const {
        static Civ6SDK::GameCoreFunction<bool(__fastcall*)(const GameCore::Player::Culture*, GameCore::FeatureTypes)> f{
            "?HasFeaturesModifiedUnlock@Culture@Player@GameCore@@QEBA_NW4FeatureTypes@3@@Z", 0x281cb0 };
        return f(this, a0);
    }

    // 0x281d60  HasPolicy(enum GameCore::PolicyTypes) const)
    bool HasPolicy(GameCore::PolicyTypes a0) const {
        static Civ6SDK::GameCoreFunction<bool(__fastcall*)(const GameCore::Player::Culture*, GameCore::PolicyTypes)> f{
            "?HasPolicy@Culture@Player@GameCore@@QEBA_NW4PolicyTypes@3@@Z", 0x281d60 };
        return f(this, a0);
    }

    // 0x2822E0  Initialize(class GameCore::Player::Instance *))
    void Initialize(GameCore::Player::Instance* a0) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Player::Culture*, GameCore::Player::Instance*)> f{
            "?Initialize@Culture@Player@GameCore@@QEAAXPEAVInstance@23@@Z", 0x2822e0 };
        f(this, a0);
    }

    // 0x282350  IsCivicRevealed(enum GameCore::CivicTypes) const)
    bool IsCivicRevealed(GameCore::CivicTypes a0) const {
        static Civ6SDK::GameCoreFunction<bool(__fastcall*)(const GameCore::Player::Culture*, GameCore::CivicTypes)> f{
            "?IsCivicRevealed@Culture@Player@GameCore@@QEBA_NW4CivicTypes@3@@Z", 0x282350 };
        return f(this, a0);
    }

    // 0x282480  IsCultureBombTrigger(enum GameCore::DistrictTypes, bool *) const)
    bool IsCultureBombTrigger(GameCore::DistrictTypes a0, bool* a1) const {
        static Civ6SDK::GameCoreFunction<bool(__fastcall*)(const GameCore::Player::Culture*, GameCore::DistrictTypes, bool*)> f{
            "?IsCultureBombTrigger@Culture@Player@GameCore@@QEBA_NW4DistrictTypes@3@PEA_N@Z", 0x282480 };
        return f(this, a0, a1);
    }

    // 0x282580  IsEverAutoThemable(enum GameCore::BuildingTypes) const)
    bool IsEverAutoThemable(GameCore::BuildingTypes a0) const {
        static Civ6SDK::GameCoreFunction<bool(__fastcall*)(const GameCore::Player::Culture*, GameCore::BuildingTypes)> f{
            "?IsEverAutoThemable@Culture@Player@GameCore@@QEBA_NW4BuildingTypes@3@@Z", 0x282580 };
        return f(this, a0);
    }

    // 0x282630  IsGovernmentUnlocked(enum GameCore::GovernmentTypes) const)
    bool IsGovernmentUnlocked(GameCore::GovernmentTypes a0) const {
        static Civ6SDK::GameCoreFunction<bool(__fastcall*)(const GameCore::Player::Culture*, GameCore::GovernmentTypes)> f{
            "?IsGovernmentUnlocked@Culture@Player@GameCore@@QEBA_NW4GovernmentTypes@3@@Z", 0x282630 };
        return f(this, a0);
    }

    // 0x282700  IsPolicyObsolete(enum GameCore::PolicyTypes) const)
    bool IsPolicyObsolete(GameCore::PolicyTypes a0) const {
        static Civ6SDK::GameCoreFunction<bool(__fastcall*)(const GameCore::Player::Culture*, GameCore::PolicyTypes)> f{
            "?IsPolicyObsolete@Culture@Player@GameCore@@QEBA_NW4PolicyTypes@3@@Z", 0x282700 };
        return f(this, a0);
    }

    // 0x2827e0  IsPolicyUnlocked(enum GameCore::PolicyTypes) const)
    bool IsPolicyUnlocked(GameCore::PolicyTypes a0) const {
        static Civ6SDK::GameCoreFunction<bool(__fastcall*)(const GameCore::Player::Culture*, GameCore::PolicyTypes)> f{
            "?IsPolicyUnlocked@Culture@Player@GameCore@@QEBA_NW4PolicyTypes@3@@Z", 0x2827e0 };
        return f(this, a0);
    }

    // 0x282900  LockPolicy(enum GameCore::PolicyTypes))
    void LockPolicy(GameCore::PolicyTypes a0) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Player::Culture*, GameCore::PolicyTypes)> f{
            "?LockPolicy@Culture@Player@GameCore@@QEAAXW4PolicyTypes@3@@Z", 0x282900 };
        f(this, a0);
    }

    // 0x282980  MoreCivics(void) const)
    bool MoreCivics() const {
        static Civ6SDK::GameCoreFunction<bool(__fastcall*)(const GameCore::Player::Culture*)> f{
            "?MoreCivics@Culture@Player@GameCore@@QEBA_NXZ", 0x282980 };
        return f(this);
    }

    // 0x2829C0  ObsoletePolicies()
    void ObsoletePolicies() {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Player::Culture*)> f{
            "?ObsoletePolicies@Culture@Player@GameCore@@QEAAXXZ", 0x2829c0 };
        f(this);
    }

    // 0x282d30  OnBuildingConstructed(class GameCore::City::Instance *, enum GameCore::BuildingTypes, int, )
    void OnBuildingConstructed(GameCore::City::Instance* a0, GameCore::BuildingTypes a1, int a2, bool a3) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Player::Culture*, GameCore::City::Instance*, GameCore::BuildingTypes, int, bool)> f{
            "?OnBuildingConstructed@Culture@Player@GameCore@@QEAAXPEAVInstance@City@3@W4BuildingTypes@3@H_N@Z", 0x282d30 };
        f(this, a0, a1, a2, a3);
    }

    // 0x282DC0  OnPlayerBuildingDestroyed(class GameCore::City::Instance *, enum GameCore::BuildingTypes, int, )
    void OnPlayerBuildingDestroyed(GameCore::City::Instance* a0, GameCore::BuildingTypes a1, int a2, bool a3) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Player::Culture*, GameCore::City::Instance*, GameCore::BuildingTypes, int, bool)> f{
            "?OnPlayerBuildingDestroyed@Culture@Player@GameCore@@QEAAXPEAVInstance@City@3@W4BuildingTypes@3@H_N@Z", 0x282dc0 };
        f(this, a0, a1, a2, a3);
    }

    // 0x282FB0  OnPlayerCivicCulturevated(class GameCore::Player::Instance *, enum GameCore::CivicTypes))
    void OnPlayerCivicCulturevated(GameCore::Player::Instance* a0, GameCore::CivicTypes a1) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Player::Culture*, GameCore::Player::Instance*, GameCore::CivicTypes)> f{
            "?OnPlayerCivicCulturevated@Culture@Player@GameCore@@QEAAXPEAVInstance@23@W4CivicTypes@3@@Z", 0x282fb0 };
        f(this, a0, a1);
    }

    // 0x283120  OnPlayerCreatesBuilding(class GameCore::City::Instance *, enum GameCore::BuildingTypes, int, )
    void OnPlayerCreatesBuilding(GameCore::City::Instance* a0, GameCore::BuildingTypes a1, int a2, bool a3) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Player::Culture*, GameCore::City::Instance*, GameCore::BuildingTypes, int, bool)> f{
            "?OnPlayerCreatesBuilding@Culture@Player@GameCore@@QEAAXPEAVInstance@City@3@W4BuildingTypes@3@H_N@Z", 0x283120 };
        f(this, a0, a1, a2, a3);
    }

    // 0x283220  PlaceInAnarchy(int))
    void PlaceInAnarchy(int a0) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Player::Culture*, int)> f{
            "?PlaceInAnarchy@Culture@Player@GameCore@@QEAAXH@Z", 0x283220 };
        f(this, a0);
    }

    // 0x283380  RecomputeTourismOn(enum GameCore::PlayerTypes))
    void RecomputeTourismOn(GameCore::PlayerTypes a0) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Player::Culture*, GameCore::PlayerTypes)> f{
            "?RecomputeTourismOn@Culture@Player@GameCore@@QEAAXW4PlayerTypes@3@@Z", 0x283380 };
        f(this, a0);
    }

    // 0x283410  RecordTourism()
    void RecordTourism() {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Player::Culture*)> f{
            "?RecordTourism@Culture@Player@GameCore@@QEAAXXZ", 0x283410 };
        f(this);
    }

    // 0x283550  RemoveCultureBombTrigger(enum GameCore::DistrictTypes, bool))
    void RemoveCultureBombTrigger(GameCore::DistrictTypes a0, bool a1) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Player::Culture*, GameCore::DistrictTypes, bool)> f{
            "?RemoveCultureBombTrigger@Culture@Player@GameCore@@QEAAXW4DistrictTypes@3@_N@Z", 0x283550 };
        f(this, a0, a1);
    }

    // 0x283600  RemoveGovernmentTypeSlotModifier(enum GameCore::GovernmentTypes, enum GameCore::GovernmentSlotTypes, b)
    void RemoveGovernmentTypeSlotModifier(GameCore::GovernmentTypes a0, GameCore::GovernmentSlotTypes a1, bool a2) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Player::Culture*, GameCore::GovernmentTypes, GameCore::GovernmentSlotTypes, bool)> f{
            "?RemoveGovernmentTypeSlotModifier@Culture@Player@GameCore@@QEAAXW4GovernmentTypes@3@W4GovernmentSlotTypes@3@_N@Z", 0x283600 };
        f(this, a0, a1, a2);
    }

    // 0x283730  RemoveModifiedPolicySlot(enum GameCore::GovernmentSlotTypes, bool))
    void RemoveModifiedPolicySlot(GameCore::GovernmentSlotTypes a0, bool a1) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Player::Culture*, GameCore::GovernmentSlotTypes, bool)> f{
            "?RemoveModifiedPolicySlot@Culture@Player@GameCore@@QEAAXW4GovernmentSlotTypes@3@_N@Z", 0x283730 };
        f(this, a0, a1);
    }

    // 0x283870  RemoveReplacedPolicySlot(enum GameCore::GovernmentSlotTypes, enum GameCore::GovernmentSlotType)
    void RemoveReplacedPolicySlot(GameCore::GovernmentSlotTypes a0, GameCore::GovernmentSlotTypes a1) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Player::Culture*, GameCore::GovernmentSlotTypes, GameCore::GovernmentSlotTypes)> f{
            "?RemoveReplacedPolicySlot@Culture@Player@GameCore@@QEAAXW4GovernmentSlotTypes@3@0@Z", 0x283870 };
        f(this, a0, a1);
    }

    // 0x2839d0  RemoveTourismIntoFavor(int, int))
    void RemoveTourismIntoFavor(int a0, int a1) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Player::Culture*, int, int)> f{
            "?RemoveTourismIntoFavor@Culture@Player@GameCore@@QEAAXHH@Z", 0x2839d0 };
        f(this, a0, a1);
    }

    // 0x283be0  Reset()
    void Reset() {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Player::Culture*)> f{
            "?Reset@Culture@Player@GameCore@@QEAAXXZ", 0x283be0 };
        f(this);
    }

    // 0x2846e0  ReverseBoost(enum GameCore::CivicTypes))
    void ReverseBoost(GameCore::CivicTypes a0) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Player::Culture*, GameCore::CivicTypes)> f{
            "?ReverseBoost@Culture@Player@GameCore@@QEAAXW4CivicTypes@3@@Z", 0x2846e0 };
        f(this, a0);
    }

    // 0x284730  SetAllCivicsByPreviousEra(enum GameCore::EraTypes))
    void SetAllCivicsByPreviousEra(GameCore::EraTypes a0) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Player::Culture*, GameCore::EraTypes)> f{
            "?SetAllCivicsByPreviousEra@Culture@Player@GameCore@@QEAAXW4EraTypes@3@@Z", 0x284730 };
        f(this, a0);
    }

    // 0x284870  SetCivic(enum GameCore::CivicTypes, bool))
    void SetCivic(GameCore::CivicTypes a0, bool a1) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Player::Culture*, GameCore::CivicTypes, bool)> f{
            "?SetCivic@Culture@Player@GameCore@@QEAAXW4CivicTypes@3@_N@Z", 0x284870 };
        f(this, a0, a1);
    }

    // 0x284b60  SetCivicCompletedThisTurn(bool))
    void SetCivicCompletedThisTurn(bool a0) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Player::Culture*, bool)> f{
            "?SetCivicCompletedThisTurn@Culture@Player@GameCore@@QEAAX_N@Z", 0x284b60 };
        f(this, a0);
    }

    // 0x284BB0  SetCulturalProgress(enum GameCore::CivicTypes, class FixedPointT<8>))
    bool SetCulturalProgress(GameCore::CivicTypes a0, Types::FixedPointT<8> a1) {
        static Civ6SDK::GameCoreFunction<bool(__fastcall*)(GameCore::Player::Culture*, GameCore::CivicTypes, Types::FixedPointT<8>)> f{
            "?SetCulturalProgress@Culture@Player@GameCore@@QEAA_NW4CivicTypes@3@V?$FixedPointT@$07@@@Z", 0x284bb0 };
        return f(this, a0, a1);
    }

    // 0x285060  SetCultureRateChange(class FixedPointT<8>))
    void SetCultureRateChange(Types::FixedPointT<8> a0) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Player::Culture*, Types::FixedPointT<8>)> f{
            "?SetCultureRateChange@Culture@Player@GameCore@@QEAAXV?$FixedPointT@$07@@@Z", 0x285060 };
        f(this, a0);
    }

    // 0x2850C0  SetCurrentGovernment(enum GameCore::GovernmentTypes))
    bool SetCurrentGovernment(GameCore::GovernmentTypes a0) {
        static Civ6SDK::GameCoreFunction<bool(__fastcall*)(GameCore::Player::Culture*, GameCore::GovernmentTypes)> f{
            "?SetCurrentGovernment@Culture@Player@GameCore@@QEAA_NW4GovernmentTypes@3@@Z", 0x2850c0 };
        return f(this, a0);
    }

    // 0x285370  SetFavorPerTurnFromBuilding(enum GameCore::BuildingTypes, int))
    void SetFavorPerTurnFromBuilding(GameCore::BuildingTypes a0, int a1) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Player::Culture*, GameCore::BuildingTypes, int)> f{
            "?SetFavorPerTurnFromBuilding@Culture@Player@GameCore@@QEAAXW4BuildingTypes@3@H@Z", 0x285370 };
        f(this, a0, a1);
    }

    // 0x285430  SetFavorPerTurnFromPolicy(enum GameCore::PolicyTypes, int))
    void SetFavorPerTurnFromPolicy(GameCore::PolicyTypes a0, int a1) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Player::Culture*, GameCore::PolicyTypes, int)> f{
            "?SetFavorPerTurnFromPolicy@Culture@Player@GameCore@@QEAAXW4PolicyTypes@3@H@Z", 0x285430 };
        f(this, a0, a1);
    }

    // 0x2854F0  SetFeatureModifiedUnlock(enum GameCore::FeatureTypes, enum GameCore::CivicTypes))
    void SetFeatureModifiedUnlock(GameCore::FeatureTypes a0, GameCore::CivicTypes a1) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Player::Culture*, GameCore::FeatureTypes, GameCore::CivicTypes)> f{
            "?SetFeatureModifiedUnlock@Culture@Player@GameCore@@QEAAXW4FeatureTypes@3@W4CivicTypes@3@@Z", 0x2854f0 };
        f(this, a0, a1);
    }

    // 0x285560  SetGovernmentTypeSlotModifier(enum GameCore::GovernmentTypes, enum GameCore::GovernmentSlotTypes, b)
    void SetGovernmentTypeSlotModifier(GameCore::GovernmentTypes a0, GameCore::GovernmentSlotTypes a1, bool a2) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Player::Culture*, GameCore::GovernmentTypes, GameCore::GovernmentSlotTypes, bool)> f{
            "?SetGovernmentTypeSlotModifier@Culture@Player@GameCore@@QEAAXW4GovernmentTypes@3@W4GovernmentSlotTypes@3@_N@Z", 0x285560 };
        f(this, a0, a1, a2);
    }

    // 0x285700  SetGreatWorkObjectNoTourism(enum GameCore::GreatWorkObjectTypes, bool))
    void SetGreatWorkObjectNoTourism(GameCore::GreatWorkObjectTypes a0, bool a1) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Player::Culture*, GameCore::GreatWorkObjectTypes, bool)> f{
            "?SetGreatWorkObjectNoTourism@Culture@Player@GameCore@@QEAAXW4GreatWorkObjectTypes@3@_N@Z", 0x285700 };
        f(this, a0, a1);
    }

    // 0x285760  SetModifiedPolicySlot(enum GameCore::GovernmentSlotTypes, bool))
    void SetModifiedPolicySlot(GameCore::GovernmentSlotTypes a0, bool a1) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Player::Culture*, GameCore::GovernmentSlotTypes, bool)> f{
            "?SetModifiedPolicySlot@Culture@Player@GameCore@@QEAAXW4GovernmentSlotTypes@3@_N@Z", 0x285760 };
        f(this, a0, a1);
    }

    // 0x285860  SetNumFreeCivicBoostOnNewEra(int, bool))
    void SetNumFreeCivicBoostOnNewEra(int a0, bool a1) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Player::Culture*, int, bool)> f{
            "?SetNumFreeCivicBoostOnNewEra@Culture@Player@GameCore@@QEAAXH_N@Z", 0x285860 };
        f(this, a0, a1);
    }

    // 0x285900  SetPolicyBanned(enum GameCore::PolicyTypes, bool))
    void SetPolicyBanned(GameCore::PolicyTypes a0, bool a1) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Player::Culture*, GameCore::PolicyTypes, bool)> f{
            "?SetPolicyBanned@Culture@Player@GameCore@@QEAAXW4PolicyTypes@3@_N@Z", 0x285900 };
        f(this, a0, a1);
    }

    // 0x2859d0  SetPolicyChangeMade(bool))
    void SetPolicyChangeMade(bool a0) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Player::Culture*, bool)> f{
            "?SetPolicyChangeMade@Culture@Player@GameCore@@QEAAX_N@Z", 0x2859d0 };
        f(this, a0);
    }

    // 0x285ff0  SetReplacedPolicySlot(enum GameCore::GovernmentSlotTypes, enum GameCore::GovernmentSlotType)
    void SetReplacedPolicySlot(GameCore::GovernmentSlotTypes a0, GameCore::GovernmentSlotTypes a1, bool a2) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Player::Culture*, GameCore::GovernmentSlotTypes, GameCore::GovernmentSlotTypes, bool)> f{
            "?SetReplacedPolicySlot@Culture@Player@GameCore@@QEAAXW4GovernmentSlotTypes@3@0_N@Z", 0x285ff0 };
        f(this, a0, a1, a2);
    }

    // 0x286090  SlotPolicy(enum GameCore::PolicyTypes, int))
    bool SlotPolicy(GameCore::PolicyTypes a0, int a1) {
        static Civ6SDK::GameCoreFunction<bool(__fastcall*)(GameCore::Player::Culture*, GameCore::PolicyTypes, int)> f{
            "?SlotPolicy@Culture@Player@GameCore@@QEAA_NW4PolicyTypes@3@H@Z", 0x286090 };
        return f(this, a0, a1);
    }

    // 0x2861E0  StorePreviousGovernmentPolicies()
    void StorePreviousGovernmentPolicies() {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Player::Culture*)> f{
            "?StorePreviousGovernmentPolicies@Culture@Player@GameCore@@QEAAXXZ", 0x2861e0 };
        f(this);
    }

    // 0x2862E0  TriggerBoost(enum GameCore::CivicTypes, enum GameCore::BoostSource))
    void TriggerBoost(GameCore::CivicTypes a0, GameCore::BoostSource a1) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Player::Culture*, GameCore::CivicTypes, GameCore::BoostSource)> f{
            "?TriggerBoost@Culture@Player@GameCore@@QEAAXW4CivicTypes@3@W4BoostSource@3@@Z", 0x2862e0 };
        f(this, a0, a1);
    }

    // 0x2866C0  UnlockGovernment(enum GameCore::GovernmentTypes))
    void UnlockGovernment(GameCore::GovernmentTypes a0) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Player::Culture*, GameCore::GovernmentTypes)> f{
            "?UnlockGovernment@Culture@Player@GameCore@@QEAAXW4GovernmentTypes@3@@Z", 0x2866c0 };
        f(this, a0);
    }

    // 0x286720  UnlockPolicy(enum GameCore::PolicyTypes))
    void UnlockPolicy(GameCore::PolicyTypes a0) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Player::Culture*, GameCore::PolicyTypes)> f{
            "?UnlockPolicy@Culture@Player@GameCore@@QEAAXW4PolicyTypes@3@@Z", 0x286720 };
        f(this, a0);
    }
};

}  // namespace Player
}  // namespace GameCore

