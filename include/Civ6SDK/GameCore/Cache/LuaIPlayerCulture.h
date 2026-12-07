#pragma once
// ============================================================================
// Civ6SDK/GameCore/Cache/LuaIPlayerCulture.h
//
// GameCore::Cache::Lua::IPlayerCulture —— 玩家文化数据
//
// ---------------------------------------------------------------------------
// Cache 是什么
// ---------------------------------------------------------------------------
// 引擎把"从状态出发算出来的东西"缓存在这里（产出、增长、外交关系……），
// 按需重算，插件只读。
//
// Lua::I* 这组是 Lua 绑定的后端 —— 方法名与 Lua API 高度对应。
// 大部分方法是 static 且收 lua_State*，因为它们的职责就是给 Lua 供数。
//
// 签名来自 GameCore_XP2_FinalRelease.map，用 tools/rva_to_symbol.exe
// 确认在 Loader 符号库中存在。只收两者都有的。
// ============================================================================

#include "Civ6SDK/GameCore/Entities/Common.h"

struct lua_State;

// Cache 内部类型的前向声明。
// 注意：必须在 GameCore::Cache 之外声明，否则在 Cache 内部用
// "GameCore::Cache::Player::Instance" 会被当成相对路径解析。
namespace GameCore {
namespace Cache {
namespace Player { class Instance; class Culture; class Diplomacy; }
namespace Map    { class Instance; }
namespace City   { class Growth; }
namespace Lua    { class IPlayer; class IPlayerDiplomacy; class IPlayerCulture;
                   class IGame; class ICity; class ICityGrowth; }
}  // namespace Cache
}  // namespace GameCore

namespace GameCore {
namespace Cache {
namespace Lua {

class IPlayerCulture {
public:
    // 0x6AB7C0  PushMethods(struct lua_State *, int)
    void PushMethods(lua_State* a0, int a1) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Cache::Lua::IPlayerCulture*, lua_State*, int)> f{
            "?PushMethods@IPlayerCulture@Lua@Cache@GameCore@@UEAAXPEAUlua_State@@H@Z", 0x6ab7c0 };
        f(this, a0, a1);
    }

    // 0x6AC270  [static]  Register(struct lua_State *)
    static void Register(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(lua_State*)> f{
            "?Register@IPlayerCulture@Lua@Cache@GameCore@@SAXPEAUlua_State@@@Z", 0x6ac2b0 };
        f(a0);
    }

    // 0x6AC2E0  [static]  lCanChangeGovernment(struct lua_State *)
    static int lCanChangeGovernment(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lCanChangeGovernment@IPlayerCulture@Lua@Cache@GameCore@@KAHPEAUlua_State@@@Z", 0x6ac320 };
        return f(a0);
    }

    // 0x6AC350  [static]  lCanChangeGovernmentAtAll(struct lua_State *)
    static int lCanChangeGovernmentAtAll(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lCanChangeGovernmentAtAll@IPlayerCulture@Lua@Cache@GameCore@@KAHPEAUlua_State@@@Z", 0x6ac390 };
        return f(a0);
    }

    // 0x6AC3A0  [static]  lCanProgress(struct lua_State *)
    static int lCanProgress(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lCanProgress@IPlayerCulture@Lua@Cache@GameCore@@KAHPEAUlua_State@@@Z", 0x6ac3e0 };
        return f(a0);
    }

    // 0x6AC400  [static]  lCanSlotPolicy(struct lua_State *)
    static int lCanSlotPolicy(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lCanSlotPolicy@IPlayerCulture@Lua@Cache@GameCore@@KAHPEAUlua_State@@@Z", 0x6ac440 };
        return f(a0);
    }

    // 0x6AC4A0  [static]  lCanTriggerBoost(struct lua_State *)
    static int lCanTriggerBoost(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lCanTriggerBoost@IPlayerCulture@Lua@Cache@GameCore@@KAHPEAUlua_State@@@Z", 0x6ac4e0 };
        return f(a0);
    }

    // 0x6AC510  [static]  lCivicCompletedThisTurn(struct lua_State *)
    static int lCivicCompletedThisTurn(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lCivicCompletedThisTurn@IPlayerCulture@Lua@Cache@GameCore@@KAHPEAUlua_State@@@Z", 0x6ac550 };
        return f(a0);
    }

    // 0x6AC560  [static]  lCivicUnlocksGovernment(struct lua_State *)
    static int lCivicUnlocksGovernment(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lCivicUnlocksGovernment@IPlayerCulture@Lua@Cache@GameCore@@KAHPEAUlua_State@@@Z", 0x6ac5a0 };
        return f(a0);
    }

    // 0x6AC5C0  [static]  lGetAnarchyEndTurn(struct lua_State *)
    static int lGetAnarchyEndTurn(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGetAnarchyEndTurn@IPlayerCulture@Lua@Cache@GameCore@@KAHPEAUlua_State@@@Z", 0x6ac600 };
        return f(a0);
    }

    // 0x6AC610  [static]  lGetAnarchyTurns(struct lua_State *)
    static int lGetAnarchyTurns(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGetAnarchyTurns@IPlayerCulture@Lua@Cache@GameCore@@KAHPEAUlua_State@@@Z", 0x6ac650 };
        return f(a0);
    }

    // 0x6AC680  [static]  lGetAutoThemedBuilding(struct lua_State *)
    static int lGetAutoThemedBuilding(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGetAutoThemedBuilding@IPlayerCulture@Lua@Cache@GameCore@@KAHPEAUlua_State@@@Z", 0x6ac6c0 };
        return f(a0);
    }

    // 0x6AC6D0  [static]  lGetCivicCompletedThisTurn(struct lua_State *)
    static int lGetCivicCompletedThisTurn(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGetCivicCompletedThisTurn@IPlayerCulture@Lua@Cache@GameCore@@KAHPEAUlua_State@@@Z", 0x6ac710 };
        return f(a0);
    }

    // 0x6AC720  [static]  lGetCivicPath(struct lua_State *)
    static int lGetCivicPath(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGetCivicPath@IPlayerCulture@Lua@Cache@GameCore@@KAHPEAUlua_State@@@Z", 0x6ac760 };
        return f(a0);
    }

    // 0x6AC8F0  [static]  lGetCivicQueue(struct lua_State *)
    static int lGetCivicQueue(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGetCivicQueue@IPlayerCulture@Lua@Cache@GameCore@@KAHPEAUlua_State@@@Z", 0x6ac930 };
        return f(a0);
    }

    // 0x6ACA70  [static]  lGetCostToUnlockPolicies(struct lua_State *)
    static int lGetCostToUnlockPolicies(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGetCostToUnlockPolicies@IPlayerCulture@Lua@Cache@GameCore@@KAHPEAUlua_State@@@Z", 0x6acab0 };
        return f(a0);
    }

    // 0x6ACAC0  [static]  lGetCulturalProgress(struct lua_State *)
    static int lGetCulturalProgress(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGetCulturalProgress@IPlayerCulture@Lua@Cache@GameCore@@KAHPEAUlua_State@@@Z", 0x6acb00 };
        return f(a0);
    }

    // 0x6ACAD0  [static]  lGetCultureCost(struct lua_State *)
    static int lGetCultureCost(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGetCultureCost@IPlayerCulture@Lua@Cache@GameCore@@KAHPEAUlua_State@@@Z", 0x6acb10 };
        return f(a0);
    }

    // 0x6ACB40  [static]  lGetCultureYield(struct lua_State *)
    static int lGetCultureYield(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGetCultureYield@IPlayerCulture@Lua@Cache@GameCore@@KAHPEAUlua_State@@@Z", 0x6acb80 };
        return f(a0);
    }

    // 0x6ACBB0  [static]  lGetCultureYieldToolTip(struct lua_State *)
    static int lGetCultureYieldToolTip(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGetCultureYieldToolTip@IPlayerCulture@Lua@Cache@GameCore@@KAHPEAUlua_State@@@Z", 0x6acbf0 };
        return f(a0);
    }

    // 0x6ACBC0  [static]  lGetCurrentGovernment(struct lua_State *)
    static int lGetCurrentGovernment(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGetCurrentGovernment@IPlayerCulture@Lua@Cache@GameCore@@KAHPEAUlua_State@@@Z", 0x6acc00 };
        return f(a0);
    }

    // 0x6ACC10  [static]  lGetEnactPolicyCost(struct lua_State *)
    static int lGetEnactPolicyCost(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGetEnactPolicyCost@IPlayerCulture@Lua@Cache@GameCore@@KAHPEAUlua_State@@@Z", 0x6acc50 };
        return f(a0);
    }

    // 0x6ACC80  [static]  lGetExtraTradeRouteTourismModifier(struct lua_State *)
    static int lGetExtraTradeRouteTourismModifier(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGetExtraTradeRouteTourismModifier@IPlayerCulture@Lua@Cache@GameCore@@KAHPEAUlua_State@@@Z", 0x6accc0 };
        return f(a0);
    }

    // 0x6ACCD0  [static]  lGetFlatBonus(struct lua_State *)
    static int lGetFlatBonus(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGetFlatBonus@IPlayerCulture@Lua@Cache@GameCore@@KAHPEAUlua_State@@@Z", 0x6acd10 };
        return f(a0);
    }

    // 0x6ACD40  [static]  lGetGreatWorksInCity(struct lua_State *)
    static int lGetGreatWorksInCity(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGetGreatWorksInCity@IPlayerCulture@Lua@Cache@GameCore@@KAHPEAUlua_State@@@Z", 0x6acd80 };
        return f(a0);
    }

    // 0x6ACF50  [static]  lGetIncrementingBonus(struct lua_State *)
    static int lGetIncrementingBonus(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGetIncrementingBonus@IPlayerCulture@Lua@Cache@GameCore@@KAHPEAUlua_State@@@Z", 0x6acf90 };
        return f(a0);
    }

    // 0x6ACFC0  [static]  lGetIncrementingBonusTurnsUntilNext(struct lua_State *)
    static int lGetIncrementingBonusTurnsUntilNext(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGetIncrementingBonusTurnsUntilNext@IPlayerCulture@Lua@Cache@GameCore@@KAHPEAUlua_State@@@Z", 0x6ad000 };
        return f(a0);
    }

    // 0x6AD030  [static]  lGetLifetimeCulture(struct lua_State *)
    static int lGetLifetimeCulture(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGetLifetimeCulture@IPlayerCulture@Lua@Cache@GameCore@@KAHPEAUlua_State@@@Z", 0x6ad070 };
        return f(a0);
    }

    // 0x6AD0A0  [static]  lGetNumPoliciesUnlocked(struct lua_State *)
    static int lGetNumPoliciesUnlocked(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGetNumPoliciesUnlocked@IPlayerCulture@Lua@Cache@GameCore@@KAHPEAUlua_State@@@Z", 0x6ad0e0 };
        return f(a0);
    }

    // 0x6AD0F0  [static]  lGetNumPolicySlots(struct lua_State *)
    static int lGetNumPolicySlots(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGetNumPolicySlots@IPlayerCulture@Lua@Cache@GameCore@@KAHPEAUlua_State@@@Z", 0x6ad130 };
        return f(a0);
    }

    // 0x6AD140  [static]  lGetNumPolicySlotsOpen(struct lua_State *)
    static int lGetNumPolicySlotsOpen(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGetNumPolicySlotsOpen@IPlayerCulture@Lua@Cache@GameCore@@KAHPEAUlua_State@@@Z", 0x6ad180 };
        return f(a0);
    }

    // 0x6AD190  [static]  lGetProgressingCivic(struct lua_State *)
    static int lGetProgressingCivic(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGetProgressingCivic@IPlayerCulture@Lua@Cache@GameCore@@KAHPEAUlua_State@@@Z", 0x6ad1d0 };
        return f(a0);
    }

    // 0x6AD1E0  [static]  lGetSlotPolicy(struct lua_State *)
    static int lGetSlotPolicy(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGetSlotPolicy@IPlayerCulture@Lua@Cache@GameCore@@KAHPEAUlua_State@@@Z", 0x6ad220 };
        return f(a0);
    }

    // 0x6AD260  [static]  lGetSlotType(struct lua_State *)
    static int lGetSlotType(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGetSlotType@IPlayerCulture@Lua@Cache@GameCore@@KAHPEAUlua_State@@@Z", 0x6ad2a0 };
        return f(a0);
    }

    // 0x6AD2E0  [static]  lGetStaycationers(struct lua_State *)
    static int lGetStaycationers(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGetStaycationers@IPlayerCulture@Lua@Cache@GameCore@@KAHPEAUlua_State@@@Z", 0x6ad320 };
        return f(a0);
    }

    // 0x6AD330  [static]  lGetTourismAt(struct lua_State *)
    static int lGetTourismAt(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGetTourismAt@IPlayerCulture@Lua@Cache@GameCore@@KAHPEAUlua_State@@@Z", 0x6ad370 };
        return f(a0);
    }

    // 0x6AD3A0  [static]  lGetTourismTooltipAt(struct lua_State *)
    static int lGetTourismTooltipAt(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGetTourismTooltipAt@IPlayerCulture@Lua@Cache@GameCore@@KAHPEAUlua_State@@@Z", 0x6ad3e0 };
        return f(a0);
    }

    // 0x6AD4A0  [static]  lGetTouristsAt(struct lua_State *)
    static int lGetTouristsAt(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGetTouristsAt@IPlayerCulture@Lua@Cache@GameCore@@KAHPEAUlua_State@@@Z", 0x6ad4e0 };
        return f(a0);
    }

    // 0x6AD510  [static]  lGetTouristsFrom(struct lua_State *)
    static int lGetTouristsFrom(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGetTouristsFrom@IPlayerCulture@Lua@Cache@GameCore@@KAHPEAUlua_State@@@Z", 0x6ad550 };
        return f(a0);
    }

    // 0x6AD580  [static]  lGetTouristsFromTooltip(struct lua_State *)
    static int lGetTouristsFromTooltip(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGetTouristsFromTooltip@IPlayerCulture@Lua@Cache@GameCore@@KAHPEAUlua_State@@@Z", 0x6ad5c0 };
        return f(a0);
    }

    // 0x6AD680  [static]  lGetTouristsTo(struct lua_State *)
    static int lGetTouristsTo(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGetTouristsTo@IPlayerCulture@Lua@Cache@GameCore@@KAHPEAUlua_State@@@Z", 0x6ad6c0 };
        return f(a0);
    }

    // 0x6AD6D0  [static]  lGetTurnsLeft(struct lua_State *)
    static int lGetTurnsLeft(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGetTurnsLeft@IPlayerCulture@Lua@Cache@GameCore@@KAHPEAUlua_State@@@Z", 0x6ad710 };
        return f(a0);
    }

    // 0x6AD720  [static]  lGetTurnsToProgressCivic(struct lua_State *)
    static int lGetTurnsToProgressCivic(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGetTurnsToProgressCivic@IPlayerCulture@Lua@Cache@GameCore@@KAHPEAUlua_State@@@Z", 0x6ad760 };
        return f(a0);
    }

    // 0x6AD7A0  [static]  lGovernmentChangeConsidered(struct lua_State *)
    static int lGovernmentChangeConsidered(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGovernmentChangeConsidered@IPlayerCulture@Lua@Cache@GameCore@@KAHPEAUlua_State@@@Z", 0x6ad7e0 };
        return f(a0);
    }

    // 0x6AD7F0  [static]  lGovernmentChangeMade(struct lua_State *)
    static int lGovernmentChangeMade(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGovernmentChangeMade@IPlayerCulture@Lua@Cache@GameCore@@KAHPEAUlua_State@@@Z", 0x6ad830 };
        return f(a0);
    }

    // 0x6AD840  [static]  lHasBoostBeenTriggered(struct lua_State *)
    static int lHasBoostBeenTriggered(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lHasBoostBeenTriggered@IPlayerCulture@Lua@Cache@GameCore@@KAHPEAUlua_State@@@Z", 0x6ad880 };
        return f(a0);
    }

    // 0x6AD8B0  [static]  lHasCivic(struct lua_State *)
    static int lHasCivic(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lHasCivic@IPlayerCulture@Lua@Cache@GameCore@@KAHPEAUlua_State@@@Z", 0x6ad8f0 };
        return f(a0);
    }

    // 0x6AD920  [static]  lIsCivicRevealed(struct lua_State *)
    static int lIsCivicRevealed(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lIsCivicRevealed@IPlayerCulture@Lua@Cache@GameCore@@KAHPEAUlua_State@@@Z", 0x6ad960 };
        return f(a0);
    }

    // 0x6AD990  [static]  lIsDominantOver(struct lua_State *)
    static int lIsDominantOver(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lIsDominantOver@IPlayerCulture@Lua@Cache@GameCore@@KAHPEAUlua_State@@@Z", 0x6ad9d0 };
        return f(a0);
    }

    // 0x6AD9F0  [static]  lIsGovernmentUnlocked(struct lua_State *)
    static int lIsGovernmentUnlocked(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lIsGovernmentUnlocked@IPlayerCulture@Lua@Cache@GameCore@@KAHPEAUlua_State@@@Z", 0x6ada30 };
        return f(a0);
    }

    // 0x6ADA60  [static]  lIsInAnarchy(struct lua_State *)
    static int lIsInAnarchy(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lIsInAnarchy@IPlayerCulture@Lua@Cache@GameCore@@KAHPEAUlua_State@@@Z", 0x6adaa0 };
        return f(a0);
    }

    // 0x6ADAB0  [static]  lIsPolicyActive(struct lua_State *)
    static int lIsPolicyActive(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lIsPolicyActive@IPlayerCulture@Lua@Cache@GameCore@@KAHPEAUlua_State@@@Z", 0x6adaf0 };
        return f(a0);
    }

    // 0x6ADB20  [static]  lIsPolicyObsolete(struct lua_State *)
    static int lIsPolicyObsolete(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lIsPolicyObsolete@IPlayerCulture@Lua@Cache@GameCore@@KAHPEAUlua_State@@@Z", 0x6adb60 };
        return f(a0);
    }

    // 0x6ADB90  [static]  lIsPolicyUnlocked(struct lua_State *)
    static int lIsPolicyUnlocked(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lIsPolicyUnlocked@IPlayerCulture@Lua@Cache@GameCore@@KAHPEAUlua_State@@@Z", 0x6adbd0 };
        return f(a0);
    }

    // 0x6ADC00  [static]  lPolicyChangeMade(struct lua_State *)
    static int lPolicyChangeMade(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lPolicyChangeMade@IPlayerCulture@Lua@Cache@GameCore@@KAHPEAUlua_State@@@Z", 0x6adc40 };
        return f(a0);
    }

    // 0x6ADC50  [static]  lRequestChangeGovernment(struct lua_State *)
    static int lRequestChangeGovernment(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lRequestChangeGovernment@IPlayerCulture@Lua@Cache@GameCore@@KAHPEAUlua_State@@@Z", 0x6adc90 };
        return f(a0);
    }

    // 0x6ADCC0  [static]  lRequestClearSlot(struct lua_State *)
    static int lRequestClearSlot(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lRequestClearSlot@IPlayerCulture@Lua@Cache@GameCore@@KAHPEAUlua_State@@@Z", 0x6add00 };
        return f(a0);
    }

    // 0x6ADD40  [static]  lRequestEnactPolicy(struct lua_State *)
    static int lRequestEnactPolicy(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lRequestEnactPolicy@IPlayerCulture@Lua@Cache@GameCore@@KAHPEAUlua_State@@@Z", 0x6add80 };
        return f(a0);
    }

    // 0x6ADDE0  [static]  lRequestPolicyChanges(struct lua_State *)
    static int lRequestPolicyChanges(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lRequestPolicyChanges@IPlayerCulture@Lua@Cache@GameCore@@KAHPEAUlua_State@@@Z", 0x6ade20 };
        return f(a0);
    }

    // 0x6AE360  [static]  lSetGovernmentChangeConsidered(struct lua_State *)
    static int lSetGovernmentChangeConsidered(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lSetGovernmentChangeConsidered@IPlayerCulture@Lua@Cache@GameCore@@KAHPEAUlua_State@@@Z", 0x6ae3a0 };
        return f(a0);
    }
};

}  // namespace Lua
}  // namespace Cache
}  // namespace GameCore
