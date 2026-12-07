#pragma once
// ============================================================================
// Civ6SDK/GameCore/Entities/Player/PlayerUnits.h
//
// GameCore::Player::Units —— 玩家持有的单位集合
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
class Units {
public:
    // 0x34BCD0  AddEmbarkUnitPass(enum GameCore::UnitTypes))
    void AddEmbarkUnitPass(GameCore::UnitTypes a0) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Player::Units*, GameCore::UnitTypes)> f{
            "?AddEmbarkUnitPass@Units@Player@GameCore@@QEAAXW4UnitTypes@3@@Z", 0x34bcd0 };
        f(this, a0);
    }

    // 0x34BD40  AddRandomBasePromotion(enum GameCore::UnitTypes))
    bool AddRandomBasePromotion(GameCore::UnitTypes a0) {
        static Civ6SDK::GameCoreFunction<bool(__fastcall*)(GameCore::Player::Units*, GameCore::UnitTypes)> f{
            "?AddRandomBasePromotion@Units@Player@GameCore@@QEAA_NW4UnitTypes@3@@Z", 0x34bd40 };
        return f(this, a0);
    }

    // 0x34BF30  AddUnlimitedPromotionChoiceUnitType(enum GameCore::UnitTypes))
    void AddUnlimitedPromotionChoiceUnitType(GameCore::UnitTypes a0) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Player::Units*, GameCore::UnitTypes)> f{
            "?AddUnlimitedPromotionChoiceUnitType@Units@Player@GameCore@@QEAAXW4UnitTypes@3@@Z", 0x34bf30 };
        f(this, a0);
    }

    // 0x34BFA0  AssignBasePromotions(class GameCore::Unit::Instance *))
    void AssignBasePromotions(GameCore::Unit::Instance* a0) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Player::Units*, GameCore::Unit::Instance*)> f{
            "?AssignBasePromotions@Units@Player@GameCore@@QEAAXPEAVInstance@Unit@3@@Z", 0x34bfa0 };
        f(this, a0);
    }

    // 0x34C0C0  AssignBasePromotionsToUnits()
    void AssignBasePromotionsToUnits() {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Player::Units*)> f{
            "?AssignBasePromotionsToUnits@Units@Player@GameCore@@QEAAXXZ", 0x34c0c0 };
        f(this);
    }

    // 0x34C210  CanEmbark(enum GameCore::UnitTypes) const)
    bool CanEmbark(GameCore::UnitTypes a0) const {
        static Civ6SDK::GameCoreFunction<bool(__fastcall*)(const GameCore::Player::Units*, GameCore::UnitTypes)> f{
            "?CanEmbark@Units@Player@GameCore@@QEBA_NW4UnitTypes@3@@Z", 0x34c210 };
        return f(this, a0);
    }

    // 0x34C3E0  ChangeAddOnDistrictFounding(unsigned int, unsigned int, int))
    void ChangeAddOnDistrictFounding(unsigned int a0, unsigned int a1, int a2) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Player::Units*, unsigned int, unsigned int, int)> f{
            "?ChangeAddOnDistrictFounding@Units@Player@GameCore@@QEAAXIIH@Z", 0x34c3e0 };
        f(this, a0, a1, a2);
    }

    // 0x34C490  ChangeBasePromotionCount(enum GameCore::UnitTypes, enum GameCore::UnitPromotionTypes, int))
    bool ChangeBasePromotionCount(GameCore::UnitTypes a0, GameCore::UnitPromotionTypes a1, int a2) {
        static Civ6SDK::GameCoreFunction<bool(__fastcall*)(GameCore::Player::Units*, GameCore::UnitTypes, GameCore::UnitPromotionTypes, int)> f{
            "?ChangeBasePromotionCount@Units@Player@GameCore@@QEAA_NW4UnitTypes@3@W4UnitPromotionTypes@3@H@Z", 0x34c490 };
        return f(this, a0, a1, a2);
    }

    // 0x34C650  ChangeExtraBuildCharges(enum GameCore::UnitTypes, int))
    void ChangeExtraBuildCharges(GameCore::UnitTypes a0, int a1) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Player::Units*, GameCore::UnitTypes, int)> f{
            "?ChangeExtraBuildCharges@Units@Player@GameCore@@QEAAXW4UnitTypes@3@H@Z", 0x34c650 };
        f(this, a0, a1);
    }

    // 0x34C6B0  ChangeExtraUnitCopyTag(class std::basic_string<char, struct std::char_traits<char>, class st)
    void ChangeExtraUnitCopyTag(std::string a0, int a1) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Player::Units*, std::string, int)> f{
            "?ChangeExtraUnitCopyTag@Units@Player@GameCore@@QEAAXV?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@H@Z", 0x34c6b0 };
        f(this, a0, a1);
    }

    // 0x949680  ChangeFreePass(enum GameCore::UnitTypes))
    void ChangeFreePass(GameCore::UnitTypes a0) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Player::Units*, GameCore::UnitTypes)> f{
            "?ChangeFreePass@Units@Player@GameCore@@QEAAXW4UnitTypes@3@@Z", 0x949680 };
        f(this, a0);
    }

    // 0x9497E0  ChangeProductionModifier(enum GameCore::UnitTypes, int))
    void ChangeProductionModifier(GameCore::UnitTypes a0, int a1) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Player::Units*, GameCore::UnitTypes, int)> f{
            "?ChangeProductionModifier@Units@Player@GameCore@@QEAAXW4UnitTypes@3@H@Z", 0x9497e0 };
        f(this, a0, a1);
    }

    // 0x34CCA0  DelayedDestroy(class GameCore::Unit::Instance *))
    void DelayedDestroy(GameCore::Unit::Instance* a0) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Player::Units*, GameCore::Unit::Instance*)> f{
            "?DelayedDestroy@Units@Player@GameCore@@QEAAXPEAVInstance@Unit@3@@Z", 0x34cca0 };
        f(this, a0);
    }

    // 0x34CDA0  Destroy(class GameCore::Unit::Instance *))
    void Destroy(GameCore::Unit::Instance* a0) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Player::Units*, GameCore::Unit::Instance*)> f{
            "?Destroy@Units@Player@GameCore@@QEAAXPEAVInstance@Unit@3@@Z", 0x34cda0 };
        f(this, a0);
    }

    // 0x34CF50  DoEndTurn()
    void DoEndTurn() {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Player::Units*)> f{
            "?DoEndTurn@Units@Player@GameCore@@QEAAXXZ", 0x34cf50 };
        f(this);
    }

    // 0x34E1E0  DoTechUpdates()
    void DoTechUpdates() {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Player::Units*)> f{
            "?DoTechUpdates@Units@Player@GameCore@@QEAAXXZ", 0x34e1e0 };
        f(this);
    }

    // 0x34E290  DoTurnActivate()
    void DoTurnActivate() {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Player::Units*)> f{
            "?DoTurnActivate@Units@Player@GameCore@@QEAAXXZ", 0x34e290 };
        f(this);
    }

    // 0x34E830  GenerateRandomPromotions(enum GameCore::UnitTypes, unsigned int))
    void GenerateRandomPromotions(GameCore::UnitTypes a0, unsigned int a1) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Player::Units*, GameCore::UnitTypes, unsigned int)> f{
            "?GenerateRandomPromotions@Units@Player@GameCore@@QEAAXW4UnitTypes@3@I@Z", 0x34e830 };
        f(this, a0, a1);
    }

    // 0x34EED0  GetNumUnitsOfPromotionClass(char const *) const)
    int GetNumUnitsOfPromotionClass(char const* a0) const {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(const GameCore::Player::Units*, char const*)> f{
            "?GetNumUnitsOfPromotionClass@Units@Player@GameCore@@QEBAHPEBD@Z", 0x34eed0 };
        return f(this, a0);
    }

    // 0x34EFA0  GetResourceCost(enum GameCore::UnitTypes, enum GameCore::MilitaryFormationTypes) cons)
    int GetResourceCost(GameCore::UnitTypes a0, GameCore::MilitaryFormationTypes a1) const {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(const GameCore::Player::Units*, GameCore::UnitTypes, GameCore::MilitaryFormationTypes)> f{
            "?GetResourceCost@Units@Player@GameCore@@QEBAHW4UnitTypes@3@W4MilitaryFormationTypes@3@@Z", 0x34efa0 };
        return f(this, a0, a1);
    }

    // 0x34F060  Initialize(class GameCore::Player::Instance *))
    void Initialize(GameCore::Player::Instance* a0) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Player::Units*, GameCore::Player::Instance*)> f{
            "?Initialize@Units@Player@GameCore@@QEAAXPEAVInstance@23@@Z", 0x34f060 };
        f(this, a0);
    }

    // 0x34F0D0  InitializeResourceCosts()
    void InitializeResourceCosts() {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Player::Units*)> f{
            "?InitializeResourceCosts@Units@Player@GameCore@@IEAAXXZ", 0x34f0d0 };
        f(this);
    }

    // 0x34F1D0  RecomputeAllCosts()
    void RecomputeAllCosts() {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Player::Units*)> f{
            "?RecomputeAllCosts@Units@Player@GameCore@@QEAAXXZ", 0x34f1d0 };
        f(this);
    }

    // 0x34F250  RecomputeCost(enum GameCore::UnitTypes))
    int RecomputeCost(GameCore::UnitTypes a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(GameCore::Player::Units*, GameCore::UnitTypes)> f{
            "?RecomputeCost@Units@Player@GameCore@@QEAAHW4UnitTypes@3@@Z", 0x34f250 };
        return f(this, a0);
    }

    // 0x34F3E0  RecomputeResourceCost(enum GameCore::UnitTypes))
    int RecomputeResourceCost(GameCore::UnitTypes a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(GameCore::Player::Units*, GameCore::UnitTypes)> f{
            "?RecomputeResourceCost@Units@Player@GameCore@@QEAAHW4UnitTypes@3@@Z", 0x34f3e0 };
        return f(this, a0);
    }

    // 0x34F4B0  RemoveEmbarkUnitPass(enum GameCore::UnitTypes))
    void RemoveEmbarkUnitPass(GameCore::UnitTypes a0) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Player::Units*, GameCore::UnitTypes)> f{
            "?RemoveEmbarkUnitPass@Units@Player@GameCore@@QEAAXW4UnitTypes@3@@Z", 0x34f4b0 };
        f(this, a0);
    }

    // 0x34F6E0  RemoveFreePass(enum GameCore::UnitTypes))
    void RemoveFreePass(GameCore::UnitTypes a0) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Player::Units*, GameCore::UnitTypes)> f{
            "?RemoveFreePass@Units@Player@GameCore@@QEAAXW4UnitTypes@3@@Z", 0x34f6e0 };
        f(this, a0);
    }

    // 0x34f900  RemoveUnlimitedPromotionChoiceUnitType(enum GameCore::UnitTypes))
    void RemoveUnlimitedPromotionChoiceUnitType(GameCore::UnitTypes a0) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Player::Units*, GameCore::UnitTypes)> f{
            "?RemoveUnlimitedPromotionChoiceUnitType@Units@Player@GameCore@@QEAAXW4UnitTypes@3@@Z", 0x34f900 };
        f(this, a0);
    }

    // 0x34fd00  Reset()
    void Reset() {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Player::Units*)> f{
            "?Reset@Units@Player@GameCore@@QEAAXXZ", 0x34fd00 };
        f(this);
    }

    // 0x3505B0  SetBannedProductionYield(enum GameCore::YieldTypes))
    void SetBannedProductionYield(GameCore::YieldTypes a0) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Player::Units*, GameCore::YieldTypes)> f{
            "?SetBannedProductionYield@Units@Player@GameCore@@QEAAXW4YieldTypes@3@@Z", 0x3505b0 };
        f(this, a0);
    }

    // 0x350680  SetCanEverTrain()
    void SetCanEverTrain() {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Player::Units*)> f{
            "?SetCanEverTrain@Units@Player@GameCore@@IEAAXXZ", 0x350680 };
        f(this);
    }

    // 0x350AB0  SetCorpsArmyUnlockCivic(bool, bool, enum GameCore::CivicTypes))
    void SetCorpsArmyUnlockCivic(bool a0, bool a1, GameCore::CivicTypes a2) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Player::Units*, bool, bool, GameCore::CivicTypes)> f{
            "?SetCorpsArmyUnlockCivic@Units@Player@GameCore@@QEAAX_N0W4CivicTypes@3@@Z", 0x350ab0 };
        f(this, a0, a1, a2);
    }

    // 0x350b20  SetCorpsArmyUnlockTech(bool, bool, enum GameCore::TechTypes))
    void SetCorpsArmyUnlockTech(bool a0, bool a1, GameCore::TechTypes a2) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Player::Units*, bool, bool, GameCore::TechTypes)> f{
            "?SetCorpsArmyUnlockTech@Units@Player@GameCore@@QEAAX_N0W4TechTypes@3@@Z", 0x350b20 };
        f(this, a0, a1, a2);
    }

    // 0x350B90  SetModifiedArmyCorpsStrength(bool, bool, int))
    void SetModifiedArmyCorpsStrength(bool a0, bool a1, int a2) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Player::Units*, bool, bool, int)> f{
            "?SetModifiedArmyCorpsStrength@Units@Player@GameCore@@QEAAX_N0H@Z", 0x350b90 };
        f(this, a0, a1, a2);
    }

    // 0x350bf0  SetPromotionSelected(unsigned int, enum GameCore::UnitPromotionTypes, bool))
    void SetPromotionSelected(unsigned int a0, GameCore::UnitPromotionTypes a1, bool a2) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Player::Units*, unsigned int, GameCore::UnitPromotionTypes, bool)> f{
            "?SetPromotionSelected@Units@Player@GameCore@@QEAAXIW4UnitPromotionTypes@3@_N@Z", 0x350bf0 };
        f(this, a0, a1, a2);
    }

    // 0x350d20  SwapProposedPromotionUnitID(unsigned int, unsigned int))
    void SwapProposedPromotionUnitID(unsigned int a0, unsigned int a1) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Player::Units*, unsigned int, unsigned int)> f{
            "?SwapProposedPromotionUnitID@Units@Player@GameCore@@QEAAXII@Z", 0x350d20 };
        f(this, a0, a1);
    }

    // 0x350D70  Uninitialize()
    void Uninitialize() {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Player::Units*)> f{
            "?Uninitialize@Units@Player@GameCore@@QEAAXXZ", 0x350d70 };
        f(this);
    }

    // 0x350E60  UnitTypeReceievesUnlimitedPromotionChoices(enum GameCore::UnitTypes))
    bool UnitTypeReceievesUnlimitedPromotionChoices(GameCore::UnitTypes a0) {
        static Civ6SDK::GameCoreFunction<bool(__fastcall*)(GameCore::Player::Units*, GameCore::UnitTypes)> f{
            "?UnitTypeReceievesUnlimitedPromotionChoices@Units@Player@GameCore@@QEAA_NW4UnitTypes@3@@Z", 0x350e60 };
        return f(this, a0);
    }
};

}  // namespace Player
}  // namespace GameCore

