#pragma once
// ============================================================================
// Civ6SDK/GameCore/Lua/LuaIPlayerCulture.h
//
// GameCore::Lua::IPlayerCulture —— Lua 玩家文化 —— 30/30 全覆盖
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
class IPlayerCulture {
public:
    // 0x6F0670  PushMethods(struct lua_State *, int))
    void PushMethods(lua_State* a0, int a1) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Lua::IPlayerCulture*, lua_State*, int)> f{
            "?PushMethods@IPlayerCulture@Lua@GameCore@@UEAAXPEAUlua_State@@H@Z", 0x6f0670 };
        f(this, a0, a1);
    }

    // 0x6F0BA0  Register(struct lua_State *))
    static void Register(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(lua_State*)> f{
            "?Register@IPlayerCulture@Lua@GameCore@@SAXPEAUlua_State@@@Z", 0x6f0ba0 };
        f(a0);
    }

    // 0x6F0C10  lChangeCurrentCulturalProgress(struct lua_State *))
    static int lChangeCurrentCulturalProgress(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lChangeCurrentCulturalProgress@IPlayerCulture@Lua@GameCore@@KAHPEAUlua_State@@@Z", 0x6f0c10 };
        return f(a0);
    }

    // 0x6F0C20  lCivicCompletedThisTurn(struct lua_State *))
    static int lCivicCompletedThisTurn(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lCivicCompletedThisTurn@IPlayerCulture@Lua@GameCore@@KAHPEAUlua_State@@@Z", 0x6f0c20 };
        return f(a0);
    }

    // 0x6F0C70  lClearPolicySlot(struct lua_State *))
    static int lClearPolicySlot(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lClearPolicySlot@IPlayerCulture@Lua@GameCore@@KAHPEAUlua_State@@@Z", 0x6f0c70 };
        return f(a0);
    }

    // 0x6F0CD0  lGetAnarchyTurns(struct lua_State *))
    static int lGetAnarchyTurns(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGetAnarchyTurns@IPlayerCulture@Lua@GameCore@@KAHPEAUlua_State@@@Z", 0x6f0cd0 };
        return f(a0);
    }

    // 0x6F0D40  lGetCivicCompletedThisTurn(struct lua_State *))
    static int lGetCivicCompletedThisTurn(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGetCivicCompletedThisTurn@IPlayerCulture@Lua@GameCore@@KAHPEAUlua_State@@@Z", 0x6f0d40 };
        return f(a0);
    }

    // 0x6F0D90  lGetCultureCost(struct lua_State *))
    static int lGetCultureCost(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGetCultureCost@IPlayerCulture@Lua@GameCore@@KAHPEAUlua_State@@@Z", 0x6f0d90 };
        return f(a0);
    }

    // 0x6F0E00  lGetCultureYield(struct lua_State *))
    static int lGetCultureYield(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGetCultureYield@IPlayerCulture@Lua@GameCore@@KAHPEAUlua_State@@@Z", 0x6f0e00 };
        return f(a0);
    }

    // 0x6F0E70  lGetNumPolicySlots(struct lua_State *))
    static int lGetNumPolicySlots(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGetNumPolicySlots@IPlayerCulture@Lua@GameCore@@KAHPEAUlua_State@@@Z", 0x6f0e70 };
        return f(a0);
    }

    // 0x6F0EC0  lGetProgressingCivic(struct lua_State *))
    static int lGetProgressingCivic(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGetProgressingCivic@IPlayerCulture@Lua@GameCore@@KAHPEAUlua_State@@@Z", 0x6f0ec0 };
        return f(a0);
    }

    // 0x6F0F10  lGetSlotPolicy(struct lua_State *))
    static int lGetSlotPolicy(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGetSlotPolicy@IPlayerCulture@Lua@GameCore@@KAHPEAUlua_State@@@Z", 0x6f0f10 };
        return f(a0);
    }

    // 0x6F0F80  lGetTurnsLeftOnCurrentCivic(struct lua_State *))
    static int lGetTurnsLeftOnCurrentCivic(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGetTurnsLeftOnCurrentCivic@IPlayerCulture@Lua@GameCore@@KAHPEAUlua_State@@@Z", 0x6f0f80 };
        return f(a0);
    }

    // 0x6F0FD0  lHasBoostBeenTriggered(struct lua_State *))
    static int lHasBoostBeenTriggered(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lHasBoostBeenTriggered@IPlayerCulture@Lua@GameCore@@KAHPEAUlua_State@@@Z", 0x6f0fd0 };
        return f(a0);
    }

    // 0x6F1030  lHasCivic(struct lua_State *))
    static int lHasCivic(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lHasCivic@IPlayerCulture@Lua@GameCore@@KAHPEAUlua_State@@@Z", 0x6f1030 };
        return f(a0);
    }

    // 0x6F1090  lIsDominantOver(struct lua_State *))
    static int lIsDominantOver(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lIsDominantOver@IPlayerCulture@Lua@GameCore@@KAHPEAUlua_State@@@Z", 0x6f1090 };
        return f(a0);
    }

    // 0x6F1100  lIsGovernmentUnlocked(struct lua_State *))
    static int lIsGovernmentUnlocked(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lIsGovernmentUnlocked@IPlayerCulture@Lua@GameCore@@KAHPEAUlua_State@@@Z", 0x6f1100 };
        return f(a0);
    }

    // 0x6F1160  lIsPolicyActive(struct lua_State *))
    static int lIsPolicyActive(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lIsPolicyActive@IPlayerCulture@Lua@GameCore@@KAHPEAUlua_State@@@Z", 0x6f1160 };
        return f(a0);
    }

    // 0x6F11C0  lIsPolicyObsolete(struct lua_State *))
    static int lIsPolicyObsolete(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lIsPolicyObsolete@IPlayerCulture@Lua@GameCore@@KAHPEAUlua_State@@@Z", 0x6f11c0 };
        return f(a0);
    }

    // 0x6F1220  lIsPolicyUnlocked(struct lua_State *))
    static int lIsPolicyUnlocked(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lIsPolicyUnlocked@IPlayerCulture@Lua@GameCore@@KAHPEAUlua_State@@@Z", 0x6f1220 };
        return f(a0);
    }

    // 0x6F1280  lReset(struct lua_State *))
    static int lReset(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lReset@IPlayerCulture@Lua@GameCore@@KAHPEAUlua_State@@@Z", 0x6f1280 };
        return f(a0);
    }

    // 0x6F12A0  lReverseBoost(struct lua_State *))
    static int lReverseBoost(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lReverseBoost@IPlayerCulture@Lua@GameCore@@KAHPEAUlua_State@@@Z", 0x6f12a0 };
        return f(a0);
    }

    // 0x6F12F0  lSetCivic(struct lua_State *))
    static int lSetCivic(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lSetCivic@IPlayerCulture@Lua@GameCore@@KAHPEAUlua_State@@@Z", 0x6f12f0 };
        return f(a0);
    }

    // 0x6F1350  lSetCivicCompletedThisTurn(struct lua_State *))
    static int lSetCivicCompletedThisTurn(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lSetCivicCompletedThisTurn@IPlayerCulture@Lua@GameCore@@KAHPEAUlua_State@@@Z", 0x6f1350 };
        return f(a0);
    }

    // 0x6F13A0  lSetCulturalProgress(struct lua_State *))
    static int lSetCulturalProgress(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lSetCulturalProgress@IPlayerCulture@Lua@GameCore@@KAHPEAUlua_State@@@Z", 0x6f13a0 };
        return f(a0);
    }

    // 0x6F13B0  lSetCurrentGovernment(struct lua_State *))
    static int lSetCurrentGovernment(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lSetCurrentGovernment@IPlayerCulture@Lua@GameCore@@KAHPEAUlua_State@@@Z", 0x6f13b0 };
        return f(a0);
    }

    // 0x6F1410  lSetProgressingCivic(struct lua_State *))
    static int lSetProgressingCivic(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lSetProgressingCivic@IPlayerCulture@Lua@GameCore@@KAHPEAUlua_State@@@Z", 0x6f1410 };
        return f(a0);
    }

    // 0x6F1620  lTriggerBoost(struct lua_State *))
    static int lTriggerBoost(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lTriggerBoost@IPlayerCulture@Lua@GameCore@@KAHPEAUlua_State@@@Z", 0x6f1620 };
        return f(a0);
    }

    // 0x6F1680  lUnlockGovernment(struct lua_State *))
    static int lUnlockGovernment(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lUnlockGovernment@IPlayerCulture@Lua@GameCore@@KAHPEAUlua_State@@@Z", 0x6f1680 };
        return f(a0);
    }

    // 0x6F16D0  lUnlockPolicy(struct lua_State *))
    static int lUnlockPolicy(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lUnlockPolicy@IPlayerCulture@Lua@GameCore@@KAHPEAUlua_State@@@Z", 0x6f16d0 };
        return f(a0);
    }
};

}  // namespace Lua
}  // namespace GameCore

