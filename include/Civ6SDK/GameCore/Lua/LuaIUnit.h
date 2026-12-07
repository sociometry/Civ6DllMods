#pragma once
// ============================================================================
// Civ6SDK/GameCore/Lua/LuaIUnit.h
//
// GameCore::Lua::IUnit —— Lua Unit 对象（IUnit）的后端 —— 71/72 = 99%
//
// 签名来自 GameCore_XP2_FinalRelease.map，用 tools/rva_to_symbol.exe
// 确认在 Loader 符号库中存在。只收两者都有的。
// ============================================================================

#include "Civ6SDK/GameCore/Entities/Common.h"

struct lua_State;

namespace GameCore {
namespace Player {
class Instance;
}  // namespace Player
}  // namespace GameCore

namespace GameCore {
namespace Lua {
class IUnit {
public:
    // 0x6FCEE0  PushMethods(struct lua_State *, int)) —— mangled 曾丢失，已参照旧版 .map 在 IDA 恢复并重导出。
    static void PushMethods(lua_State* a0, int a1) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(lua_State*, int)> f{
            "?PushMethods@IUnit@Lua@GameCore@@SAXPEAUlua_State@@H@Z", 0x6FCEE0 };
        f(a0, a1);
    }

    // 0x6FDBA0  lChangeActionCharges(struct lua_State *))
    static int lChangeActionCharges(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lChangeActionCharges@IUnit@Lua@GameCore@@KAHPEAUlua_State@@@Z", 0x6fdba0 };
        return f(a0);
    }

    // 0x6FDBF0  lChangeDamage(struct lua_State *))
    static int lChangeDamage(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lChangeDamage@IUnit@Lua@GameCore@@KAHPEAUlua_State@@@Z", 0x6fdbf0 };
        return f(a0);
    }

    // 0x6FDC50  lChangeExtraMoves(struct lua_State *))
    static int lChangeExtraMoves(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lChangeExtraMoves@IUnit@Lua@GameCore@@KAHPEAUlua_State@@@Z", 0x6fdc50 };
        return f(a0);
    }

    // 0x6FDCC0  lChangeMovesRemaining(struct lua_State *))
    static int lChangeMovesRemaining(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lChangeMovesRemaining@IUnit@Lua@GameCore@@KAHPEAUlua_State@@@Z", 0x6fdcc0 };
        return f(a0);
    }

    // 0x6FDCD0  lGetAbility(struct lua_State *))
    static int lGetAbility(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGetAbility@IUnit@Lua@GameCore@@KAHPEAUlua_State@@@Z", 0x6fdcd0 };
        return f(a0);
    }

    // 0x6FDD00  lGetActionCharges(struct lua_State *))
    static int lGetActionCharges(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGetActionCharges@IUnit@Lua@GameCore@@KAHPEAUlua_State@@@Z", 0x6fdd00 };
        return f(a0);
    }

    // 0x6FDD50  lGetAntiAirCombat(struct lua_State *))
    static int lGetAntiAirCombat(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGetAntiAirCombat@IUnit@Lua@GameCore@@KAHPEAUlua_State@@@Z", 0x6fdd50 };
        return f(a0);
    }

    // 0x6FDDA0  lGetAttacksRemaining(struct lua_State *))
    static int lGetAttacksRemaining(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGetAttacksRemaining@IUnit@Lua@GameCore@@KAHPEAUlua_State@@@Z", 0x6fdda0 };
        return f(a0);
    }

    // 0x6FDDF0  lGetBombardCombat(struct lua_State *))
    static int lGetBombardCombat(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGetBombardCombat@IUnit@Lua@GameCore@@KAHPEAUlua_State@@@Z", 0x6fddf0 };
        return f(a0);
    }

    // 0x6FDE40  lGetBuildCharges(struct lua_State *))
    static int lGetBuildCharges(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGetBuildCharges@IUnit@Lua@GameCore@@KAHPEAUlua_State@@@Z", 0x6fde40 };
        return f(a0);
    }

    // 0x6FDE90  lGetChildIDs(struct lua_State *))
    static int lGetChildIDs(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGetChildIDs@IUnit@Lua@GameCore@@KAHPEAUlua_State@@@Z", 0x6fde90 };
        return f(a0);
    }

    // 0x6FDF70  lGetCombat(struct lua_State *))
    static int lGetCombat(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGetCombat@IUnit@Lua@GameCore@@KAHPEAUlua_State@@@Z", 0x6fdf70 };
        return f(a0);
    }

    // 0x6FE040  lGetComponentID(struct lua_State *))
    static int lGetComponentID(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGetComponentID@IUnit@Lua@GameCore@@KAHPEAUlua_State@@@Z", 0x6fe040 };
        return f(a0);
    }

    // 0x6FE0A0  lGetDamage(struct lua_State *))
    static int lGetDamage(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGetDamage@IUnit@Lua@GameCore@@KAHPEAUlua_State@@@Z", 0x6fe0a0 };
        return f(a0);
    }

    // 0x6FE0F0  lGetDisasterCharges(struct lua_State *))
    static int lGetDisasterCharges(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGetDisasterCharges@IUnit@Lua@GameCore@@KAHPEAUlua_State@@@Z", 0x6fe0f0 };
        return f(a0);
    }

    // 0x6FE140  lGetDomain(struct lua_State *))
    static int lGetDomain(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGetDomain@IUnit@Lua@GameCore@@KAHPEAUlua_State@@@Z", 0x6fe140 };
        return f(a0);
    }

    // 0x6FE190  lGetExperience(struct lua_State *))
    static int lGetExperience(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGetExperience@IUnit@Lua@GameCore@@KAHPEAUlua_State@@@Z", 0x6fe190 };
        return f(a0);
    }

    // 0x6FE1D0  lGetExtraMoves(struct lua_State *))
    static int lGetExtraMoves(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGetExtraMoves@IUnit@Lua@GameCore@@KAHPEAUlua_State@@@Z", 0x6fe1d0 };
        return f(a0);
    }

    // 0x6FE220  lGetFormationClass(struct lua_State *))
    static int lGetFormationClass(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGetFormationClass@IUnit@Lua@GameCore@@KAHPEAUlua_State@@@Z", 0x6fe220 };
        return f(a0);
    }

    // 0x6FE270  lGetFormationID(struct lua_State *))
    static int lGetFormationID(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGetFormationID@IUnit@Lua@GameCore@@KAHPEAUlua_State@@@Z", 0x6fe270 };
        return f(a0);
    }

    // 0x6FE2C0  lGetFormationMaxMoves(struct lua_State *))
    static int lGetFormationMaxMoves(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGetFormationMaxMoves@IUnit@Lua@GameCore@@KAHPEAUlua_State@@@Z", 0x6fe2c0 };
        return f(a0);
    }

    // 0x6FE310  lGetFormationMovesRemaining(struct lua_State *))
    static int lGetFormationMovesRemaining(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGetFormationMovesRemaining@IUnit@Lua@GameCore@@KAHPEAUlua_State@@@Z", 0x6fe310 };
        return f(a0);
    }

    // 0x6FE380  lGetFormationUnitCount(struct lua_State *))
    static int lGetFormationUnitCount(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGetFormationUnitCount@IUnit@Lua@GameCore@@KAHPEAUlua_State@@@Z", 0x6fe380 };
        return f(a0);
    }

    // 0x6FE3D0  lGetFormationUnitIDs(struct lua_State *))
    static int lGetFormationUnitIDs(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGetFormationUnitIDs@IUnit@Lua@GameCore@@KAHPEAUlua_State@@@Z", 0x6fe3d0 };
        return f(a0);
    }

    // 0x6FE4E0  lGetFormationUnits(struct lua_State *))
    static int lGetFormationUnits(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGetFormationUnits@IUnit@Lua@GameCore@@KAHPEAUlua_State@@@Z", 0x6fe4e0 };
        return f(a0);
    }

    // 0x6FE600  lGetFortifyTurns(struct lua_State *))
    static int lGetFortifyTurns(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGetFortifyTurns@IUnit@Lua@GameCore@@KAHPEAUlua_State@@@Z", 0x6fe600 };
        return f(a0);
    }

    // 0x6FE650  lGetGreatPerson(struct lua_State *))
    static int lGetGreatPerson(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGetGreatPerson@IUnit@Lua@GameCore@@KAHPEAUlua_State@@@Z", 0x6fe650 };
        return f(a0);
    }

    // 0x6FE690  lGetHeroClassType(struct lua_State *))
    static int lGetHeroClassType(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGetHeroClassType@IUnit@Lua@GameCore@@KAHPEAUlua_State@@@Z", 0x6fe690 };
        return f(a0);
    }

    // 0x6FE6E0  lGetID(struct lua_State *))
    static int lGetID(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGetID@IUnit@Lua@GameCore@@KAHPEAUlua_State@@@Z", 0x6fe6e0 };
        return f(a0);
    }

    // 0x6FE730  lGetLocation(struct lua_State *))
    static int lGetLocation(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGetLocation@IUnit@Lua@GameCore@@KAHPEAUlua_State@@@Z", 0x6fe730 };
        return f(a0);
    }

    // 0x6FE760  lGetMaxDamage(struct lua_State *))
    static int lGetMaxDamage(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGetMaxDamage@IUnit@Lua@GameCore@@KAHPEAUlua_State@@@Z", 0x6fe760 };
        return f(a0);
    }

    // 0x6FE7B0  lGetMaxMoves(struct lua_State *))
    static int lGetMaxMoves(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGetMaxMoves@IUnit@Lua@GameCore@@KAHPEAUlua_State@@@Z", 0x6fe7b0 };
        return f(a0);
    }

    // 0x6FE800  lGetMilitaryFormation(struct lua_State *))
    static int lGetMilitaryFormation(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGetMilitaryFormation@IUnit@Lua@GameCore@@KAHPEAUlua_State@@@Z", 0x6fe800 };
        return f(a0);
    }

    // 0x6FE850  lGetMovementMovesRemaining(struct lua_State *))
    static int lGetMovementMovesRemaining(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGetMovementMovesRemaining@IUnit@Lua@GameCore@@KAHPEAUlua_State@@@Z", 0x6fe850 };
        return f(a0);
    }

    // 0x6FE8C0  lGetMovesRemaining(struct lua_State *))
    static int lGetMovesRemaining(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGetMovesRemaining@IUnit@Lua@GameCore@@KAHPEAUlua_State@@@Z", 0x6fe8c0 };
        return f(a0);
    }

    // 0x6FE910  lGetName(struct lua_State *))
    static int lGetName(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGetName@IUnit@Lua@GameCore@@KAHPEAUlua_State@@@Z", 0x6fe910 };
        return f(a0);
    }

    // 0x6FE980  lGetOperationParameter(struct lua_State *))
    static int lGetOperationParameter(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGetOperationParameter@IUnit@Lua@GameCore@@KAHPEAUlua_State@@@Z", 0x6fe980 };
        return f(a0);
    }

    // 0x6FEB70  lGetOperationType(struct lua_State *))
    static int lGetOperationType(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGetOperationType@IUnit@Lua@GameCore@@KAHPEAUlua_State@@@Z", 0x6feb70 };
        return f(a0);
    }

    // 0x6FEC00  lGetOriginalOwner(struct lua_State *))
    static int lGetOriginalOwner(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGetOriginalOwner@IUnit@Lua@GameCore@@KAHPEAUlua_State@@@Z", 0x6fec00 };
        return f(a0);
    }

    // 0x6FEC50  lGetOwner(struct lua_State *))
    static int lGetOwner(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGetOwner@IUnit@Lua@GameCore@@KAHPEAUlua_State@@@Z", 0x6fec50 };
        return f(a0);
    }

    // 0x6FECA0  lGetParentID(struct lua_State *))
    static int lGetParentID(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGetParentID@IUnit@Lua@GameCore@@KAHPEAUlua_State@@@Z", 0x6feca0 };
        return f(a0);
    }

    // 0x6FED40  lGetParkCharges(struct lua_State *))
    static int lGetParkCharges(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGetParkCharges@IUnit@Lua@GameCore@@KAHPEAUlua_State@@@Z", 0x6fed40 };
        return f(a0);
    }

    // 0x6FED90  lGetProperties(struct lua_State *))
    static int lGetProperties(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGetProperties@IUnit@Lua@GameCore@@KAHPEAUlua_State@@@Z", 0x6fed90 };
        return f(a0);
    }

    // 0x6FEDE0  lGetProperty(struct lua_State *))
    static int lGetProperty(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGetProperty@IUnit@Lua@GameCore@@KAHPEAUlua_State@@@Z", 0x6fede0 };
        return f(a0);
    }

    // 0x6FEE10  lGetRange(struct lua_State *))
    static int lGetRange(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGetRange@IUnit@Lua@GameCore@@KAHPEAUlua_State@@@Z", 0x6fee10 };
        return f(a0);
    }

    // 0x6FEE60  lGetRangedCombat(struct lua_State *))
    static int lGetRangedCombat(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGetRangedCombat@IUnit@Lua@GameCore@@KAHPEAUlua_State@@@Z", 0x6fee60 };
        return f(a0);
    }

    // 0x6FEEB0  lGetReligion(struct lua_State *))
    static int lGetReligion(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGetReligion@IUnit@Lua@GameCore@@KAHPEAUlua_State@@@Z", 0x6feeb0 };
        return f(a0);
    }

    // 0x6FEEF0  lGetType(struct lua_State *))
    static int lGetType(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGetType@IUnit@Lua@GameCore@@KAHPEAUlua_State@@@Z", 0x6feef0 };
        return f(a0);
    }

    // 0x6FEF40  lGetTypeHash(struct lua_State *))
    static int lGetTypeHash(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGetTypeHash@IUnit@Lua@GameCore@@KAHPEAUlua_State@@@Z", 0x6fef40 };
        return f(a0);
    }

    // 0x6FEFA0  lGetUpgradeCost(struct lua_State *))
    static int lGetUpgradeCost(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGetUpgradeCost@IUnit@Lua@GameCore@@KAHPEAUlua_State@@@Z", 0x6fefa0 };
        return f(a0);
    }

    // 0x6FF000  lGetX(struct lua_State *))
    static int lGetX(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGetX@IUnit@Lua@GameCore@@KAHPEAUlua_State@@@Z", 0x6ff000 };
        return f(a0);
    }

    // 0x6FF050  lGetY(struct lua_State *))
    static int lGetY(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGetY@IUnit@Lua@GameCore@@KAHPEAUlua_State@@@Z", 0x6ff050 };
        return f(a0);
    }

    // 0x6FF0A0  lHasHiddenVisibility(struct lua_State *))
    static int lHasHiddenVisibility(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lHasHiddenVisibility@IUnit@Lua@GameCore@@KAHPEAUlua_State@@@Z", 0x6ff0a0 };
        return f(a0);
    }

    // 0x6FF100  lHasMovedIntoZOC(struct lua_State *))
    static int lHasMovedIntoZOC(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lHasMovedIntoZOC@IUnit@Lua@GameCore@@KAHPEAUlua_State@@@Z", 0x6ff100 };
        return f(a0);
    }

    // 0x6FF150  lHasPendingOperations(struct lua_State *))
    static int lHasPendingOperations(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lHasPendingOperations@IUnit@Lua@GameCore@@KAHPEAUlua_State@@@Z", 0x6ff150 };
        return f(a0);
    }

    // 0x6FF1A0  lIgnoresZOC(struct lua_State *))
    static int lIgnoresZOC(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lIgnoresZOC@IUnit@Lua@GameCore@@KAHPEAUlua_State@@@Z", 0x6ff1a0 };
        return f(a0);
    }

    // 0x6FF1F0  lIsDead(struct lua_State *))
    static int lIsDead(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lIsDead@IUnit@Lua@GameCore@@KAHPEAUlua_State@@@Z", 0x6ff1f0 };
        return f(a0);
    }

    // 0x6FF250  lIsDelayedDeath(struct lua_State *))
    static int lIsDelayedDeath(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lIsDelayedDeath@IUnit@Lua@GameCore@@KAHPEAUlua_State@@@Z", 0x6ff250 };
        return f(a0);
    }

    // 0x6FF2A0  lIsEmbarked(struct lua_State *))
    static int lIsEmbarked(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lIsEmbarked@IUnit@Lua@GameCore@@KAHPEAUlua_State@@@Z", 0x6ff2a0 };
        return f(a0);
    }

    // 0x6FF2F0  lIsGreatPerson(struct lua_State *))
    static int lIsGreatPerson(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lIsGreatPerson@IUnit@Lua@GameCore@@KAHPEAUlua_State@@@Z", 0x6ff2f0 };
        return f(a0);
    }

    // 0x6FF350  lIsHero(struct lua_State *))
    static int lIsHero(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lIsHero@IUnit@Lua@GameCore@@KAHPEAUlua_State@@@Z", 0x6ff350 };
        return f(a0);
    }

    // 0x6FF3A0  lIsHuman(struct lua_State *))
    static int lIsHuman(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lIsHuman@IUnit@Lua@GameCore@@KAHPEAUlua_State@@@Z", 0x6ff3a0 };
        return f(a0);
    }

    // 0x6FF3F0  lIsReadyToAutomate(struct lua_State *))
    static int lIsReadyToAutomate(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lIsReadyToAutomate@IUnit@Lua@GameCore@@KAHPEAUlua_State@@@Z", 0x6ff3f0 };
        return f(a0);
    }

    // 0x6FF440  lIsReadyToMove(struct lua_State *))
    static int lIsReadyToMove(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lIsReadyToMove@IUnit@Lua@GameCore@@KAHPEAUlua_State@@@Z", 0x6ff440 };
        return f(a0);
    }

    // 0x6FF490  lIsReadyToSelect(struct lua_State *))
    static int lIsReadyToSelect(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lIsReadyToSelect@IUnit@Lua@GameCore@@KAHPEAUlua_State@@@Z", 0x6ff490 };
        return f(a0);
    }

    // 0x6FF4E0  lSetActionCharges(struct lua_State *))
    static int lSetActionCharges(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lSetActionCharges@IUnit@Lua@GameCore@@KAHPEAUlua_State@@@Z", 0x6ff4e0 };
        return f(a0);
    }

    // 0x6FF530  lSetDamage(struct lua_State *))
    static int lSetDamage(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lSetDamage@IUnit@Lua@GameCore@@KAHPEAUlua_State@@@Z", 0x6ff530 };
        return f(a0);
    }

    // 0x6FF590  lSetFortifyTurns(struct lua_State *))
    static int lSetFortifyTurns(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lSetFortifyTurns@IUnit@Lua@GameCore@@KAHPEAUlua_State@@@Z", 0x6ff590 };
        return f(a0);
    }

    // 0x6FF5F0  lSetMilitaryFormation(struct lua_State *))
    static int lSetMilitaryFormation(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lSetMilitaryFormation@IUnit@Lua@GameCore@@KAHPEAUlua_State@@@Z", 0x6ff5f0 };
        return f(a0);
    }

    // 0x6FF650  lSetProperty(struct lua_State *))
    static int lSetProperty(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lSetProperty@IUnit@Lua@GameCore@@KAHPEAUlua_State@@@Z", 0x6ff650 };
        return f(a0);
    }
};

}  // namespace Lua
}  // namespace GameCore

