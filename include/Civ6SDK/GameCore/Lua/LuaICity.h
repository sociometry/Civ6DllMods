#pragma once
// ============================================================================
// Civ6SDK/GameCore/Lua/LuaICity.h
//
// GameCore::Lua::ICity —— Lua City 对象 —— 29/30 = 97%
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
class ICity {
public:
    // 0x6C8550  PushMethods(struct lua_State *, int))
    void PushMethods(lua_State* a0, int a1) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Lua::ICity*, lua_State*, int)> f{
            "?PushMethods@ICity@Lua@GameCore@@UEAAXPEAUlua_State@@H@Z", 0x6c8550 };
        f(this, a0, a1);
    }

    // 0x6C8A50  Register(struct lua_State *))
    static void Register(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(lua_State*)> f{
            "?Register@ICity@Lua@GameCore@@SAXPEAUlua_State@@@Z", 0x6c8a50 };
        f(a0);
    }

    // 0x6C8AC0  lAttachModifierByID(struct lua_State *))
    static int lAttachModifierByID(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lAttachModifierByID@ICity@Lua@GameCore@@KAHPEAUlua_State@@@Z", 0x6c8ac0 };
        return f(a0);
    }

    // 0x6C8D40  lChangePopulation(struct lua_State *))
    static int lChangePopulation(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lChangePopulation@ICity@Lua@GameCore@@KAHPEAUlua_State@@@Z", 0x6c8d40 };
        return f(a0);
    }

    // 0x6C8D90  lGetBuildQueue(struct lua_State *))
    static int lGetBuildQueue(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGetBuildQueue@ICity@Lua@GameCore@@KAHPEAUlua_State@@@Z", 0x6c8d90 };
        return f(a0);
    }

    // 0x6C8DD0  lGetBuildingFaithPurchaseEnabled(struct lua_State *))
    static int lGetBuildingFaithPurchaseEnabled(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGetBuildingFaithPurchaseEnabled@ICity@Lua@GameCore@@KAHPEAUlua_State@@@Z", 0x6c8dd0 };
        return f(a0);
    }

    // 0x6C8E60  lGetBuildings(struct lua_State *))
    static int lGetBuildings(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGetBuildings@ICity@Lua@GameCore@@KAHPEAUlua_State@@@Z", 0x6c8e60 };
        return f(a0);
    }

    // 0x6C8EA0  lGetCitizens(struct lua_State *))
    static int lGetCitizens(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGetCitizens@ICity@Lua@GameCore@@KAHPEAUlua_State@@@Z", 0x6c8ea0 };
        return f(a0);
    }

    // 0x6C8EE0  lGetDistricts(struct lua_State *))
    static int lGetDistricts(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGetDistricts@ICity@Lua@GameCore@@KAHPEAUlua_State@@@Z", 0x6c8ee0 };
        return f(a0);
    }

    // 0x6C8F20  lGetGrowth(struct lua_State *))
    static int lGetGrowth(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGetGrowth@ICity@Lua@GameCore@@KAHPEAUlua_State@@@Z", 0x6c8f20 };
        return f(a0);
    }

    // 0x6C8F60  lGetID(struct lua_State *))
    static int lGetID(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGetID@ICity@Lua@GameCore@@KAHPEAUlua_State@@@Z", 0x6c8f60 };
        return f(a0);
    }

    // 0x6C8FB0  lGetLocation(struct lua_State *))
    static int lGetLocation(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGetLocation@ICity@Lua@GameCore@@KAHPEAUlua_State@@@Z", 0x6c8fb0 };
        return f(a0);
    }

    // 0x6C8FE0  lGetName(struct lua_State *))
    static int lGetName(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGetName@ICity@Lua@GameCore@@KAHPEAUlua_State@@@Z", 0x6c8fe0 };
        return f(a0);
    }

    // 0x6C9040  lGetOriginalOwner(struct lua_State *))
    static int lGetOriginalOwner(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGetOriginalOwner@ICity@Lua@GameCore@@KAHPEAUlua_State@@@Z", 0x6c9040 };
        return f(a0);
    }

    // 0x6C9090  lGetOwnedPlots(struct lua_State *))
    static int lGetOwnedPlots(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGetOwnedPlots@ICity@Lua@GameCore@@KAHPEAUlua_State@@@Z", 0x6c9090 };
        return f(a0);
    }

    // 0x6C9190  lGetOwner(struct lua_State *))
    static int lGetOwner(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGetOwner@ICity@Lua@GameCore@@KAHPEAUlua_State@@@Z", 0x6c9190 };
        return f(a0);
    }

    // 0x6C91E0  lGetPlot(struct lua_State *))
    static int lGetPlot(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGetPlot@ICity@Lua@GameCore@@KAHPEAUlua_State@@@Z", 0x6c91e0 };
        return f(a0);
    }

    // 0x6C9220  lGetPopulation(struct lua_State *))
    static int lGetPopulation(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGetPopulation@ICity@Lua@GameCore@@KAHPEAUlua_State@@@Z", 0x6c9220 };
        return f(a0);
    }

    // 0x6C9270  lGetProperties(struct lua_State *))
    static int lGetProperties(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGetProperties@ICity@Lua@GameCore@@KAHPEAUlua_State@@@Z", 0x6c9270 };
        return f(a0);
    }

    // 0x6C92C0  lGetProperty(struct lua_State *))
    static int lGetProperty(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGetProperty@ICity@Lua@GameCore@@KAHPEAUlua_State@@@Z", 0x6c92c0 };
        return f(a0);
    }

    // 0x6C92F0  lGetReligion(struct lua_State *))
    static int lGetReligion(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGetReligion@ICity@Lua@GameCore@@KAHPEAUlua_State@@@Z", 0x6c92f0 };
        return f(a0);
    }

    // 0x6C9330  lGetUnitFaithPurchaseEnabled(struct lua_State *))
    static int lGetUnitFaithPurchaseEnabled(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGetUnitFaithPurchaseEnabled@ICity@Lua@GameCore@@KAHPEAUlua_State@@@Z", 0x6c9330 };
        return f(a0);
    }

    // 0x6C93C0  lGetX(struct lua_State *))
    static int lGetX(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGetX@ICity@Lua@GameCore@@KAHPEAUlua_State@@@Z", 0x6c93c0 };
        return f(a0);
    }

    // 0x6C9410  lGetY(struct lua_State *))
    static int lGetY(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGetY@ICity@Lua@GameCore@@KAHPEAUlua_State@@@Z", 0x6c9410 };
        return f(a0);
    }

    // 0x6C9460  lGetYield(struct lua_State *))
    static int lGetYield(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGetYield@ICity@Lua@GameCore@@KAHPEAUlua_State@@@Z", 0x6c9460 };
        return f(a0);
    }

    // 0x6C94F0  lSetBuildingFaithPurchaseEnabled(struct lua_State *))
    static int lSetBuildingFaithPurchaseEnabled(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lSetBuildingFaithPurchaseEnabled@ICity@Lua@GameCore@@KAHPEAUlua_State@@@Z", 0x6c94f0 };
        return f(a0);
    }

    // 0x6C95A0  lSetName(struct lua_State *))
    static int lSetName(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lSetName@ICity@Lua@GameCore@@KAHPEAUlua_State@@@Z", 0x6c95a0 };
        return f(a0);
    }

    // 0x6C95F0  lSetProperty(struct lua_State *))
    static int lSetProperty(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lSetProperty@ICity@Lua@GameCore@@KAHPEAUlua_State@@@Z", 0x6c95f0 };
        return f(a0);
    }

    // 0x6C9690  lSetUnitFaithPurchaseEnabled(struct lua_State *))
    static int lSetUnitFaithPurchaseEnabled(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lSetUnitFaithPurchaseEnabled@ICity@Lua@GameCore@@KAHPEAUlua_State@@@Z", 0x6c9690 };
        return f(a0);
    }
};

}  // namespace Lua
}  // namespace GameCore

