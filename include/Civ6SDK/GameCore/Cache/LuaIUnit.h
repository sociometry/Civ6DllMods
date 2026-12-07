#pragma once
// ============================================================================
// Civ6SDK/GameCore/Cache/LuaIUnit.h
//
// GameCore::Cache::Lua::IUnit —— 单位数据的只读视图（Lua IUnit 的后端）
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
namespace Cache {
namespace Lua {
class IUnit {
public:
    // 0x6FBF90  HandleMissingInstance(struct lua_State *))
    static void HandleMissingInstance(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(lua_State*)> f{
            "?HandleMissingInstance@IUnit@Lua@Cache@GameCore@@SAXPEAUlua_State@@@Z", 0x6fbf90 };
        f(a0);
    }

    // 0x6BB9D0  PushMethods(struct lua_State *, int))
    void PushMethods(lua_State* a0, int a1) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Cache::Lua::IUnit*, lua_State*, int)> f{
            "?PushMethods@IUnit@Lua@Cache@GameCore@@UEAAXPEAUlua_State@@H@Z", 0x6bb9d0 };
        f(this, a0, a1);
    }

    // 0x6BC660  Register(struct lua_State *))
    static void Register(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(lua_State*)> f{
            "?Register@IUnit@Lua@Cache@GameCore@@SAXPEAUlua_State@@@Z", 0x6bc660 };
        f(a0);
    }

    // 0x6BC6D0  lGetAbility(struct lua_State *))
    static int lGetAbility(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGetAbility@IUnit@Lua@Cache@GameCore@@KAHPEAUlua_State@@@Z", 0x6bc6d0 };
        return f(a0);
    }

    // 0x6BC700  lGetActionCharges(struct lua_State *))
    static int lGetActionCharges(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGetActionCharges@IUnit@Lua@Cache@GameCore@@KAHPEAUlua_State@@@Z", 0x6bc700 };
        return f(a0);
    }

    // 0x6BC750  lGetAirSlots(struct lua_State *))
    static int lGetAirSlots(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGetAirSlots@IUnit@Lua@Cache@GameCore@@KAHPEAUlua_State@@@Z", 0x6bc750 };
        return f(a0);
    }

    // 0x6BC7A0  lGetAirUnits(struct lua_State *))
    static int lGetAirUnits(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGetAirUnits@IUnit@Lua@Cache@GameCore@@KAHPEAUlua_State@@@Z", 0x6bc7a0 };
        return f(a0);
    }

    // 0x6BC890  lGetAntiAirCombat(struct lua_State *))
    static int lGetAntiAirCombat(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGetAntiAirCombat@IUnit@Lua@Cache@GameCore@@KAHPEAUlua_State@@@Z", 0x6bc890 };
        return f(a0);
    }

    // 0x6BC8E0  lGetArchaeology(struct lua_State *))
    static int lGetArchaeology(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGetArchaeology@IUnit@Lua@Cache@GameCore@@KAHPEAUlua_State@@@Z", 0x6bc8e0 };
        return f(a0);
    }

    // 0x6BC910  lGetArchaeologyHomeCity(struct lua_State *))
    static int lGetArchaeologyHomeCity(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGetArchaeologyHomeCity@IUnit@Lua@Cache@GameCore@@KAHPEAUlua_State@@@Z", 0x6bc910 };
        return f(a0);
    }

    // 0x6BC960  lGetAttacksRemaining(struct lua_State *))
    static int lGetAttacksRemaining(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGetAttacksRemaining@IUnit@Lua@Cache@GameCore@@KAHPEAUlua_State@@@Z", 0x6bc960 };
        return f(a0);
    }

    // 0x6BC9B0  lGetBarbarianTargetPlayer(struct lua_State *))
    static int lGetBarbarianTargetPlayer(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGetBarbarianTargetPlayer@IUnit@Lua@Cache@GameCore@@KAHPEAUlua_State@@@Z", 0x6bc9b0 };
        return f(a0);
    }

    // 0x6BCA00  lGetBarbarianTribeIndex(struct lua_State *))
    static int lGetBarbarianTribeIndex(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGetBarbarianTribeIndex@IUnit@Lua@Cache@GameCore@@KAHPEAUlua_State@@@Z", 0x6bca00 };
        return f(a0);
    }

    // 0x6BCA50  lGetBombardCombat(struct lua_State *))
    static int lGetBombardCombat(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGetBombardCombat@IUnit@Lua@Cache@GameCore@@KAHPEAUlua_State@@@Z", 0x6bca50 };
        return f(a0);
    }

    // 0x6BCAA0  lGetBuildCharges(struct lua_State *))
    static int lGetBuildCharges(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGetBuildCharges@IUnit@Lua@Cache@GameCore@@KAHPEAUlua_State@@@Z", 0x6bcaa0 };
        return f(a0);
    }

    // 0x6BCAF0  lGetCombat(struct lua_State *))
    static int lGetCombat(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGetCombat@IUnit@Lua@Cache@GameCore@@KAHPEAUlua_State@@@Z", 0x6bcaf0 };
        return f(a0);
    }

    // 0x6BCB40  lGetComponentID(struct lua_State *))
    static int lGetComponentID(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGetComponentID@IUnit@Lua@Cache@GameCore@@KAHPEAUlua_State@@@Z", 0x6bcb40 };
        return f(a0);
    }

    // 0x6BCBA0  lGetDamage(struct lua_State *))
    static int lGetDamage(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGetDamage@IUnit@Lua@Cache@GameCore@@KAHPEAUlua_State@@@Z", 0x6bcba0 };
        return f(a0);
    }

    // 0x6BCBF0  lGetDisasterCharges(struct lua_State *))
    static int lGetDisasterCharges(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGetDisasterCharges@IUnit@Lua@Cache@GameCore@@KAHPEAUlua_State@@@Z", 0x6bcbf0 };
        return f(a0);
    }

    // 0x6BCC40  lGetExperience(struct lua_State *))
    static int lGetExperience(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGetExperience@IUnit@Lua@Cache@GameCore@@KAHPEAUlua_State@@@Z", 0x6bcc40 };
        return f(a0);
    }

    // 0x6BCC70  lGetFormationClass(struct lua_State *))
    static int lGetFormationClass(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGetFormationClass@IUnit@Lua@Cache@GameCore@@KAHPEAUlua_State@@@Z", 0x6bcc70 };
        return f(a0);
    }

    // 0x6BCCC0  lGetFormationID(struct lua_State *))
    static int lGetFormationID(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGetFormationID@IUnit@Lua@Cache@GameCore@@KAHPEAUlua_State@@@Z", 0x6bccc0 };
        return f(a0);
    }

    // 0x6BCD10  lGetFormationMaxMoves(struct lua_State *))
    static int lGetFormationMaxMoves(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGetFormationMaxMoves@IUnit@Lua@Cache@GameCore@@KAHPEAUlua_State@@@Z", 0x6bcd10 };
        return f(a0);
    }

    // 0x6BCD60  lGetFormationMovesRemaining(struct lua_State *))
    static int lGetFormationMovesRemaining(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGetFormationMovesRemaining@IUnit@Lua@Cache@GameCore@@KAHPEAUlua_State@@@Z", 0x6bcd60 };
        return f(a0);
    }

    // 0x6BCDD0  lGetFormationUnitCount(struct lua_State *))
    static int lGetFormationUnitCount(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGetFormationUnitCount@IUnit@Lua@Cache@GameCore@@KAHPEAUlua_State@@@Z", 0x6bcdd0 };
        return f(a0);
    }

    // 0x6BCE20  lGetFortifyTurns(struct lua_State *))
    static int lGetFortifyTurns(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGetFortifyTurns@IUnit@Lua@Cache@GameCore@@KAHPEAUlua_State@@@Z", 0x6bce20 };
        return f(a0);
    }

    // 0x6BCE70  lGetGreatPerson(struct lua_State *))
    static int lGetGreatPerson(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGetGreatPerson@IUnit@Lua@Cache@GameCore@@KAHPEAUlua_State@@@Z", 0x6bce70 };
        return f(a0);
    }

    // 0x6BCEA0  lGetGreatWorkIndex(struct lua_State *))
    static int lGetGreatWorkIndex(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGetGreatWorkIndex@IUnit@Lua@Cache@GameCore@@KAHPEAUlua_State@@@Z", 0x6bcea0 };
        return f(a0);
    }

    // 0x6BCEF0  lGetHeroClassType(struct lua_State *))
    static int lGetHeroClassType(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGetHeroClassType@IUnit@Lua@Cache@GameCore@@KAHPEAUlua_State@@@Z", 0x6bcef0 };
        return f(a0);
    }

    // 0x6BCF40  lGetID(struct lua_State *))
    static int lGetID(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGetID@IUnit@Lua@Cache@GameCore@@KAHPEAUlua_State@@@Z", 0x6bcf40 };
        return f(a0);
    }

    // 0x6BCF90  lGetLocation(struct lua_State *))
    static int lGetLocation(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGetLocation@IUnit@Lua@Cache@GameCore@@KAHPEAUlua_State@@@Z", 0x6bcf90 };
        return f(a0);
    }

    // 0x6BCFE0  lGetLootName(struct lua_State *))
    static int lGetLootName(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGetLootName@IUnit@Lua@Cache@GameCore@@KAHPEAUlua_State@@@Z", 0x6bcfe0 };
        return f(a0);
    }

    // 0x6BD060  lGetMaxDamage(struct lua_State *))
    static int lGetMaxDamage(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGetMaxDamage@IUnit@Lua@Cache@GameCore@@KAHPEAUlua_State@@@Z", 0x6bd060 };
        return f(a0);
    }

    // 0x6BD0B0  lGetMaxMoves(struct lua_State *))
    static int lGetMaxMoves(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGetMaxMoves@IUnit@Lua@Cache@GameCore@@KAHPEAUlua_State@@@Z", 0x6bd0b0 };
        return f(a0);
    }

    // 0x6BD100  lGetMilitaryFormation(struct lua_State *))
    static int lGetMilitaryFormation(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGetMilitaryFormation@IUnit@Lua@Cache@GameCore@@KAHPEAUlua_State@@@Z", 0x6bd100 };
        return f(a0);
    }

    // 0x6BD150  lGetMovementMovesRemaining(struct lua_State *))
    static int lGetMovementMovesRemaining(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGetMovementMovesRemaining@IUnit@Lua@Cache@GameCore@@KAHPEAUlua_State@@@Z", 0x6bd150 };
        return f(a0);
    }

    // 0x6BD1C0  lGetMovesRemaining(struct lua_State *))
    static int lGetMovesRemaining(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGetMovesRemaining@IUnit@Lua@Cache@GameCore@@KAHPEAUlua_State@@@Z", 0x6bd1c0 };
        return f(a0);
    }

    // 0x6BD230  lGetName(struct lua_State *))
    static int lGetName(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGetName@IUnit@Lua@Cache@GameCore@@KAHPEAUlua_State@@@Z", 0x6bd230 };
        return f(a0);
    }

    // 0x6BD290  lGetOriginalOwner(struct lua_State *))
    static int lGetOriginalOwner(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGetOriginalOwner@IUnit@Lua@Cache@GameCore@@KAHPEAUlua_State@@@Z", 0x6bd290 };
        return f(a0);
    }

    // 0x6BD2E0  lGetOwner(struct lua_State *))
    static int lGetOwner(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGetOwner@IUnit@Lua@Cache@GameCore@@KAHPEAUlua_State@@@Z", 0x6bd2e0 };
        return f(a0);
    }

    // 0x6BD330  lGetParkCharges(struct lua_State *))
    static int lGetParkCharges(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGetParkCharges@IUnit@Lua@Cache@GameCore@@KAHPEAUlua_State@@@Z", 0x6bd330 };
        return f(a0);
    }

    // 0x6BD380  lGetPlotId(struct lua_State *))
    static int lGetPlotId(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGetPlotId@IUnit@Lua@Cache@GameCore@@KAHPEAUlua_State@@@Z", 0x6bd380 };
        return f(a0);
    }

    // 0x6BD3F0  lGetProperties(struct lua_State *))
    static int lGetProperties(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGetProperties@IUnit@Lua@Cache@GameCore@@KAHPEAUlua_State@@@Z", 0x6bd3f0 };
        return f(a0);
    }

    // 0x6BD430  lGetProperty(struct lua_State *))
    static int lGetProperty(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGetProperty@IUnit@Lua@Cache@GameCore@@KAHPEAUlua_State@@@Z", 0x6bd430 };
        return f(a0);
    }

    // 0x6BD460  lGetPursuingSpyName(struct lua_State *))
    static int lGetPursuingSpyName(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGetPursuingSpyName@IUnit@Lua@Cache@GameCore@@KAHPEAUlua_State@@@Z", 0x6bd460 };
        return f(a0);
    }

    // 0x6BD4E0  lGetRange(struct lua_State *))
    static int lGetRange(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGetRange@IUnit@Lua@Cache@GameCore@@KAHPEAUlua_State@@@Z", 0x6bd4e0 };
        return f(a0);
    }

    // 0x6BD530  lGetRangedCombat(struct lua_State *))
    static int lGetRangedCombat(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGetRangedCombat@IUnit@Lua@Cache@GameCore@@KAHPEAUlua_State@@@Z", 0x6bd530 };
        return f(a0);
    }

    // 0x6BD580  lGetReligionType(struct lua_State *))
    static int lGetReligionType(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGetReligionType@IUnit@Lua@Cache@GameCore@@KAHPEAUlua_State@@@Z", 0x6bd580 };
        return f(a0);
    }

    // 0x6BD5D0  lGetReligiousHealCharges(struct lua_State *))
    static int lGetReligiousHealCharges(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGetReligiousHealCharges@IUnit@Lua@Cache@GameCore@@KAHPEAUlua_State@@@Z", 0x6bd5d0 };
        return f(a0);
    }

    // 0x6BD620  lGetReligiousStrength(struct lua_State *))
    static int lGetReligiousStrength(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGetReligiousStrength@IUnit@Lua@Cache@GameCore@@KAHPEAUlua_State@@@Z", 0x6bd620 };
        return f(a0);
    }

    // 0x6BD670  lGetSpreadCharges(struct lua_State *))
    static int lGetSpreadCharges(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGetSpreadCharges@IUnit@Lua@Cache@GameCore@@KAHPEAUlua_State@@@Z", 0x6bd670 };
        return f(a0);
    }

    // 0x6BD6C0  lGetSpyOperation(struct lua_State *))
    static int lGetSpyOperation(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGetSpyOperation@IUnit@Lua@Cache@GameCore@@KAHPEAUlua_State@@@Z", 0x6bd6c0 };
        return f(a0);
    }

    // 0x6BD710  lGetSpyOperationEndTurn(struct lua_State *))
    static int lGetSpyOperationEndTurn(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGetSpyOperationEndTurn@IUnit@Lua@Cache@GameCore@@KAHPEAUlua_State@@@Z", 0x6bd710 };
        return f(a0);
    }

    // 0x6BD760  lGetTrade(struct lua_State *))
    static int lGetTrade(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGetTrade@IUnit@Lua@Cache@GameCore@@KAHPEAUlua_State@@@Z", 0x6bd760 };
        return f(a0);
    }

    // 0x6BD790  lGetType(struct lua_State *))
    static int lGetType(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGetType@IUnit@Lua@Cache@GameCore@@KAHPEAUlua_State@@@Z", 0x6bd790 };
        return f(a0);
    }

    // 0x6BD7E0  lGetUpgradeCost(struct lua_State *))
    static int lGetUpgradeCost(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGetUpgradeCost@IUnit@Lua@Cache@GameCore@@KAHPEAUlua_State@@@Z", 0x6bd7e0 };
        return f(a0);
    }

    // 0x6BD830  lGetX(struct lua_State *))
    static int lGetX(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGetX@IUnit@Lua@Cache@GameCore@@KAHPEAUlua_State@@@Z", 0x6bd830 };
        return f(a0);
    }

    // 0x6BD880  lGetY(struct lua_State *))
    static int lGetY(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGetY@IUnit@Lua@Cache@GameCore@@KAHPEAUlua_State@@@Z", 0x6bd880 };
        return f(a0);
    }

    // 0x6BD8D0  lHasHiddenVisibility(struct lua_State *))
    static int lHasHiddenVisibility(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lHasHiddenVisibility@IUnit@Lua@Cache@GameCore@@KAHPEAUlua_State@@@Z", 0x6bd8d0 };
        return f(a0);
    }

    // 0x6BD920  lHasMovedIntoZOC(struct lua_State *))
    static int lHasMovedIntoZOC(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lHasMovedIntoZOC@IUnit@Lua@Cache@GameCore@@KAHPEAUlua_State@@@Z", 0x6bd920 };
        return f(a0);
    }

    // 0x6BD970  lHasPendingOperations(struct lua_State *))
    static int lHasPendingOperations(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lHasPendingOperations@IUnit@Lua@Cache@GameCore@@KAHPEAUlua_State@@@Z", 0x6bd970 };
        return f(a0);
    }

    // 0x6BD9C0  lIgnoresZOC(struct lua_State *))
    static int lIgnoresZOC(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lIgnoresZOC@IUnit@Lua@Cache@GameCore@@KAHPEAUlua_State@@@Z", 0x6bd9c0 };
        return f(a0);
    }

    // 0x6BDA10  lIsAutomated(struct lua_State *))
    static int lIsAutomated(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lIsAutomated@IUnit@Lua@Cache@GameCore@@KAHPEAUlua_State@@@Z", 0x6bda10 };
        return f(a0);
    }

    // 0x6BDA60  lIsCannotAttack(struct lua_State *))
    static int lIsCannotAttack(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lIsCannotAttack@IUnit@Lua@Cache@GameCore@@KAHPEAUlua_State@@@Z", 0x6bda60 };
        return f(a0);
    }

    // 0x6BDAB0  lIsDead(struct lua_State *))
    static int lIsDead(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lIsDead@IUnit@Lua@Cache@GameCore@@KAHPEAUlua_State@@@Z", 0x6bdab0 };
        return f(a0);
    }

    // 0x6BDB00  lIsDelayedDeath(struct lua_State *))
    static int lIsDelayedDeath(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lIsDelayedDeath@IUnit@Lua@Cache@GameCore@@KAHPEAUlua_State@@@Z", 0x6bdb00 };
        return f(a0);
    }

    // 0x6BDB50  lIsEmbarked(struct lua_State *))
    static int lIsEmbarked(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lIsEmbarked@IUnit@Lua@Cache@GameCore@@KAHPEAUlua_State@@@Z", 0x6bdb50 };
        return f(a0);
    }

    // 0x6BDBA0  lIsHuman(struct lua_State *))
    static int lIsHuman(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lIsHuman@IUnit@Lua@Cache@GameCore@@KAHPEAUlua_State@@@Z", 0x6bdba0 };
        return f(a0);
    }

    // 0x6BDBF0  lIsReadyToAutomate(struct lua_State *))
    static int lIsReadyToAutomate(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lIsReadyToAutomate@IUnit@Lua@Cache@GameCore@@KAHPEAUlua_State@@@Z", 0x6bdbf0 };
        return f(a0);
    }

    // 0x6BDC40  lIsReadyToMove(struct lua_State *))
    static int lIsReadyToMove(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lIsReadyToMove@IUnit@Lua@Cache@GameCore@@KAHPEAUlua_State@@@Z", 0x6bdc40 };
        return f(a0);
    }

    // 0x6BDC90  lIsReadyToSelect(struct lua_State *))
    static int lIsReadyToSelect(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lIsReadyToSelect@IUnit@Lua@Cache@GameCore@@KAHPEAUlua_State@@@Z", 0x6bdc90 };
        return f(a0);
    }
};

}  // namespace Lua
}  // namespace Cache
}  // namespace GameCore

