#pragma once
// ============================================================================
// Civ6SDK/GameCore/Lua/LuaIUnitReligion.h
//
// GameCore::Lua::IUnitReligion —— Lua 单位宗教 —— 27/27 全覆盖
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
class IUnitReligion {
public:
    // 0x701D00  PushMethods(struct lua_State *, int))
    static void PushMethods(lua_State* a0, int a1) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(lua_State*, int)> f{
            "?PushMethods@IUnitReligion@Lua@GameCore@@SAXPEAUlua_State@@H@Z", 0x701d00 };
        f(a0, a1);
    }

    // 0x7021d0  lChangeEvictPercent(struct lua_State *))
    static int lChangeEvictPercent(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lChangeEvictPercent@IUnitReligion@Lua@GameCore@@KAHPEAUlua_State@@@Z", 0x7021d0 };
        return f(a0);
    }

    // 0x702210  lChangeForeignSpreadModifier(struct lua_State *))
    static int lChangeForeignSpreadModifier(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lChangeForeignSpreadModifier@IUnitReligion@Lua@GameCore@@KAHPEAUlua_State@@@Z", 0x702210 };
        return f(a0);
    }

    // 0x702250  lChangeNWDeferredCharges(struct lua_State *))
    static int lChangeNWDeferredCharges(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lChangeNWDeferredCharges@IUnitReligion@Lua@GameCore@@KAHPEAUlua_State@@@Z", 0x702250 };
        return f(a0);
    }

    // 0x702290  lChangeReligiousHealCharges(struct lua_State *))
    static int lChangeReligiousHealCharges(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lChangeReligiousHealCharges@IUnitReligion@Lua@GameCore@@KAHPEAUlua_State@@@Z", 0x702290 };
        return f(a0);
    }

    // 0x7022E0  lChangeReligiousStrength(struct lua_State *))
    static int lChangeReligiousStrength(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lChangeReligiousStrength@IUnitReligion@Lua@GameCore@@KAHPEAUlua_State@@@Z", 0x7022e0 };
        return f(a0);
    }

    // 0x702320  lChangeSpreadCharges(struct lua_State *))
    static int lChangeSpreadCharges(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lChangeSpreadCharges@IUnitReligion@Lua@GameCore@@KAHPEAUlua_State@@@Z", 0x702320 };
        return f(a0);
    }

    // 0x702370  lGetEvictPercent(struct lua_State *))
    static int lGetEvictPercent(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGetEvictPercent@IUnitReligion@Lua@GameCore@@KAHPEAUlua_State@@@Z", 0x702370 };
        return f(a0);
    }

    // 0x7023c0  lGetForeignSpreadModifier(struct lua_State *))
    static int lGetForeignSpreadModifier(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGetForeignSpreadModifier@IUnitReligion@Lua@GameCore@@KAHPEAUlua_State@@@Z", 0x7023c0 };
        return f(a0);
    }

    // 0x702410  lGetInitiationAmount(struct lua_State *))
    static int lGetInitiationAmount(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGetInitiationAmount@IUnitReligion@Lua@GameCore@@KAHPEAUlua_State@@@Z", 0x702410 };
        return f(a0);
    }

    // 0x702460  lGetInitiationYield(struct lua_State *))
    static int lGetInitiationYield(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGetInitiationYield@IUnitReligion@Lua@GameCore@@KAHPEAUlua_State@@@Z", 0x702460 };
        return f(a0);
    }

    // 0x7024b0  lGetNWDeferredCharges(struct lua_State *))
    static int lGetNWDeferredCharges(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGetNWDeferredCharges@IUnitReligion@Lua@GameCore@@KAHPEAUlua_State@@@Z", 0x7024b0 };
        return f(a0);
    }

    // 0x702500  lGetReligionType(struct lua_State *))
    static int lGetReligionType(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGetReligionType@IUnitReligion@Lua@GameCore@@KAHPEAUlua_State@@@Z", 0x702500 };
        return f(a0);
    }

    // 0x702550  lGetReligiousHealCharges(struct lua_State *))
    static int lGetReligiousHealCharges(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGetReligiousHealCharges@IUnitReligion@Lua@GameCore@@KAHPEAUlua_State@@@Z", 0x702550 };
        return f(a0);
    }

    // 0x7025a0  lGetReligiousStrength(struct lua_State *))
    static int lGetReligiousStrength(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGetReligiousStrength@IUnitReligion@Lua@GameCore@@KAHPEAUlua_State@@@Z", 0x7025a0 };
        return f(a0);
    }

    // 0x7025F0  lGetSpreadCharges(struct lua_State *))
    static int lGetSpreadCharges(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGetSpreadCharges@IUnitReligion@Lua@GameCore@@KAHPEAUlua_State@@@Z", 0x7025f0 };
        return f(a0);
    }

    // 0x702640  lIsConvertsBarbarians(struct lua_State *))
    static int lIsConvertsBarbarians(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lIsConvertsBarbarians@IUnitReligion@Lua@GameCore@@KAHPEAUlua_State@@@Z", 0x702640 };
        return f(a0);
    }

    // 0x702680  lIsNoForeignSpread(struct lua_State *))
    static int lIsNoForeignSpread(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lIsNoForeignSpread@IUnitReligion@Lua@GameCore@@KAHPEAUlua_State@@@Z", 0x702680 };
        return f(a0);
    }

    // 0x7026c0  lIsRelicUponDeath(struct lua_State *))
    static int lIsRelicUponDeath(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lIsRelicUponDeath@IUnitReligion@Lua@GameCore@@KAHPEAUlua_State@@@Z", 0x7026c0 };
        return f(a0);
    }

    // 0x702710  lSetConvertsBarbarians(struct lua_State *))
    static int lSetConvertsBarbarians(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lSetConvertsBarbarians@IUnitReligion@Lua@GameCore@@KAHPEAUlua_State@@@Z", 0x702710 };
        return f(a0);
    }

    // 0x702750  lSetEvictPercent(struct lua_State *))
    static int lSetEvictPercent(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lSetEvictPercent@IUnitReligion@Lua@GameCore@@KAHPEAUlua_State@@@Z", 0x702750 };
        return f(a0);
    }

    // 0x702790  lSetForeignSpreadModifier(struct lua_State *))
    static int lSetForeignSpreadModifier(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lSetForeignSpreadModifier@IUnitReligion@Lua@GameCore@@KAHPEAUlua_State@@@Z", 0x702790 };
        return f(a0);
    }

    // 0x7027d0  lSetInitiationAmount(struct lua_State *))
    static int lSetInitiationAmount(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lSetInitiationAmount@IUnitReligion@Lua@GameCore@@KAHPEAUlua_State@@@Z", 0x7027d0 };
        return f(a0);
    }

    // 0x702810  lSetInitiationYield(struct lua_State *))
    static int lSetInitiationYield(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lSetInitiationYield@IUnitReligion@Lua@GameCore@@KAHPEAUlua_State@@@Z", 0x702810 };
        return f(a0);
    }

    // 0x702850  lSetNoForeignSpread(struct lua_State *))
    static int lSetNoForeignSpread(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lSetNoForeignSpread@IUnitReligion@Lua@GameCore@@KAHPEAUlua_State@@@Z", 0x702850 };
        return f(a0);
    }

    // 0x702890  lSetRelicUponDeath(struct lua_State *))
    static int lSetRelicUponDeath(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lSetRelicUponDeath@IUnitReligion@Lua@GameCore@@KAHPEAUlua_State@@@Z", 0x702890 };
        return f(a0);
    }

    // 0x7028d0  lSetReligionType(struct lua_State *))
    static int lSetReligionType(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lSetReligionType@IUnitReligion@Lua@GameCore@@KAHPEAUlua_State@@@Z", 0x7028d0 };
        return f(a0);
    }
};

}  // namespace Lua
}  // namespace GameCore

