#pragma once
// ============================================================================
// Civ6SDK/GameCore/Lua/LuaIDealItem.h
//
// GameCore::Lua::IDealItem —— Lua 交易条款 —— 39/41 = 95%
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
class IDealItem {
public:
    // 0x6CF990  PushMethods(struct lua_State *, int))
    static void PushMethods(lua_State* a0, int a1) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(lua_State*, int)> f{
            "?PushMethods@IDealItem@Lua@GameCore@@SAXPEAUlua_State@@H@Z", 0x6cf990 };
        f(a0, a1);
    }

    // 0x6D0060  lGetAmount(struct lua_State *))
    static int lGetAmount(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGetAmount@IDealItem@Lua@GameCore@@KAHPEAUlua_State@@@Z", 0x6d0060 };
        return f(a0);
    }

    // 0x6D00B0  lGetDuration(struct lua_State *))
    static int lGetDuration(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGetDuration@IDealItem@Lua@GameCore@@KAHPEAUlua_State@@@Z", 0x6d00b0 };
        return f(a0);
    }

    // 0x6D0100  lGetEnactedTurn(struct lua_State *))
    static int lGetEnactedTurn(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGetEnactedTurn@IDealItem@Lua@GameCore@@KAHPEAUlua_State@@@Z", 0x6d0100 };
        return f(a0);
    }

    // 0x6D0150  lGetEndTurn(struct lua_State *))
    static int lGetEndTurn(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGetEndTurn@IDealItem@Lua@GameCore@@KAHPEAUlua_State@@@Z", 0x6d0150 };
        return f(a0);
    }

    // 0x6D01A0  lGetFromPlayerID(struct lua_State *))
    static int lGetFromPlayerID(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGetFromPlayerID@IDealItem@Lua@GameCore@@KAHPEAUlua_State@@@Z", 0x6d01a0 };
        return f(a0);
    }

    // 0x6D01F0  lGetID(struct lua_State *))
    static int lGetID(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGetID@IDealItem@Lua@GameCore@@KAHPEAUlua_State@@@Z", 0x6d01f0 };
        return f(a0);
    }

    // 0x6D0240  lGetMaxAmount(struct lua_State *))
    static int lGetMaxAmount(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGetMaxAmount@IDealItem@Lua@GameCore@@KAHPEAUlua_State@@@Z", 0x6d0240 };
        return f(a0);
    }

    // 0x6D0290  lGetMinAmount(struct lua_State *))
    static int lGetMinAmount(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGetMinAmount@IDealItem@Lua@GameCore@@KAHPEAUlua_State@@@Z", 0x6d0290 };
        return f(a0);
    }

    // 0x6D02E0  lGetParameterValue(struct lua_State *))
    static int lGetParameterValue(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGetParameterValue@IDealItem@Lua@GameCore@@KAHPEAUlua_State@@@Z", 0x6d02e0 };
        return f(a0);
    }

    // 0x6D0380  lGetParentID(struct lua_State *))
    static int lGetParentID(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGetParentID@IDealItem@Lua@GameCore@@KAHPEAUlua_State@@@Z", 0x6d0380 };
        return f(a0);
    }

    // 0x6D03D0  lGetPlayerIDs(struct lua_State *))
    static int lGetPlayerIDs(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGetPlayerIDs@IDealItem@Lua@GameCore@@KAHPEAUlua_State@@@Z", 0x6d03d0 };
        return f(a0);
    }

    // 0x6D0440  lGetSubType(struct lua_State *))
    static int lGetSubType(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGetSubType@IDealItem@Lua@GameCore@@KAHPEAUlua_State@@@Z", 0x6d0440 };
        return f(a0);
    }

    // 0x6D0490  lGetSubTypeID(struct lua_State *))
    static int lGetSubTypeID(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGetSubTypeID@IDealItem@Lua@GameCore@@KAHPEAUlua_State@@@Z", 0x6d0490 };
        return f(a0);
    }

    // 0x6D0550  lGetSubTypeNameID(struct lua_State *))
    static int lGetSubTypeNameID(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGetSubTypeNameID@IDealItem@Lua@GameCore@@KAHPEAUlua_State@@@Z", 0x6d0550 };
        return f(a0);
    }

    // 0x6D0610  lGetToPlayerID(struct lua_State *))
    static int lGetToPlayerID(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGetToPlayerID@IDealItem@Lua@GameCore@@KAHPEAUlua_State@@@Z", 0x6d0610 };
        return f(a0);
    }

    // 0x6D0660  lGetType(struct lua_State *))
    static int lGetType(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGetType@IDealItem@Lua@GameCore@@KAHPEAUlua_State@@@Z", 0x6d0660 };
        return f(a0);
    }

    // 0x6D06B0  lGetValueCategory(struct lua_State *))
    static int lGetValueCategory(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGetValueCategory@IDealItem@Lua@GameCore@@KAHPEAUlua_State@@@Z", 0x6d06b0 };
        return f(a0);
    }

    // 0x6D0700  lGetValueType(struct lua_State *))
    static int lGetValueType(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGetValueType@IDealItem@Lua@GameCore@@KAHPEAUlua_State@@@Z", 0x6d0700 };
        return f(a0);
    }

    // 0x6D0760  lGetValueTypeID(struct lua_State *))
    static int lGetValueTypeID(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGetValueTypeID@IDealItem@Lua@GameCore@@KAHPEAUlua_State@@@Z", 0x6d0760 };
        return f(a0);
    }

    // 0x6D0820  lGetValueTypeNameID(struct lua_State *))
    static int lGetValueTypeNameID(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGetValueTypeNameID@IDealItem@Lua@GameCore@@KAHPEAUlua_State@@@Z", 0x6d0820 };
        return f(a0);
    }

    // 0x6D08E0  lHasPossibleAmounts(struct lua_State *))
    static int lHasPossibleAmounts(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lHasPossibleAmounts@IDealItem@Lua@GameCore@@KAHPEAUlua_State@@@Z", 0x6d08e0 };
        return f(a0);
    }

    // 0x6D0930  lHasPossibleDurations(struct lua_State *))
    static int lHasPossibleDurations(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lHasPossibleDurations@IDealItem@Lua@GameCore@@KAHPEAUlua_State@@@Z", 0x6d0930 };
        return f(a0);
    }

    // 0x6D0980  lHasPossibleValues(struct lua_State *))
    static int lHasPossibleValues(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lHasPossibleValues@IDealItem@Lua@GameCore@@KAHPEAUlua_State@@@Z", 0x6d0980 };
        return f(a0);
    }

    // 0x6D09D0  lIsChild(struct lua_State *))
    static int lIsChild(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lIsChild@IDealItem@Lua@GameCore@@KAHPEAUlua_State@@@Z", 0x6d09d0 };
        return f(a0);
    }

    // 0x6D0A10  lIsExpired(struct lua_State *))
    static int lIsExpired(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lIsExpired@IDealItem@Lua@GameCore@@KAHPEAUlua_State@@@Z", 0x6d0a10 };
        return f(a0);
    }

    // 0x6D0A60  lIsLocked(struct lua_State *))
    static int lIsLocked(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lIsLocked@IDealItem@Lua@GameCore@@KAHPEAUlua_State@@@Z", 0x6d0a60 };
        return f(a0);
    }

    // 0x6D0AB0  lIsUnacceptable(struct lua_State *))
    static int lIsUnacceptable(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lIsUnacceptable@IDealItem@Lua@GameCore@@KAHPEAUlua_State@@@Z", 0x6d0ab0 };
        return f(a0);
    }

    // 0x6D0B00  lIsValid(struct lua_State *))
    static int lIsValid(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lIsValid@IDealItem@Lua@GameCore@@KAHPEAUlua_State@@@Z", 0x6d0b00 };
        return f(a0);
    }

    // 0x6D0C80  lSetAmount(struct lua_State *))
    static int lSetAmount(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lSetAmount@IDealItem@Lua@GameCore@@KAHPEAUlua_State@@@Z", 0x6d0c80 };
        return f(a0);
    }

    // 0x6D0CD0  lSetDuration(struct lua_State *))
    static int lSetDuration(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lSetDuration@IDealItem@Lua@GameCore@@KAHPEAUlua_State@@@Z", 0x6d0cd0 };
        return f(a0);
    }

    // 0x6D0D20  lSetFromPlayerID(struct lua_State *))
    static int lSetFromPlayerID(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lSetFromPlayerID@IDealItem@Lua@GameCore@@KAHPEAUlua_State@@@Z", 0x6d0d20 };
        return f(a0);
    }

    // 0x6D0D80  lSetLocked(struct lua_State *))
    static int lSetLocked(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lSetLocked@IDealItem@Lua@GameCore@@KAHPEAUlua_State@@@Z", 0x6d0d80 };
        return f(a0);
    }

    // 0x6D0DD0  lSetParameterValue(struct lua_State *))
    static int lSetParameterValue(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lSetParameterValue@IDealItem@Lua@GameCore@@KAHPEAUlua_State@@@Z", 0x6d0dd0 };
        return f(a0);
    }

    // 0x6D0EE0  lSetPlayerIDs(struct lua_State *))
    static int lSetPlayerIDs(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lSetPlayerIDs@IDealItem@Lua@GameCore@@KAHPEAUlua_State@@@Z", 0x6d0ee0 };
        return f(a0);
    }

    // 0x6D0F80  lSetSubType(struct lua_State *))
    static int lSetSubType(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lSetSubType@IDealItem@Lua@GameCore@@KAHPEAUlua_State@@@Z", 0x6d0f80 };
        return f(a0);
    }

    // 0x6D0FD0  lSetToPlayerID(struct lua_State *))
    static int lSetToPlayerID(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lSetToPlayerID@IDealItem@Lua@GameCore@@KAHPEAUlua_State@@@Z", 0x6d0fd0 };
        return f(a0);
    }

    // 0x6D1030  lSetValueType(struct lua_State *))
    static int lSetValueType(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lSetValueType@IDealItem@Lua@GameCore@@KAHPEAUlua_State@@@Z", 0x6d1030 };
        return f(a0);
    }
};

}  // namespace Lua
}  // namespace GameCore

