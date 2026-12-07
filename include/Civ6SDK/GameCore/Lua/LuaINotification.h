#pragma once
// ============================================================================
// Civ6SDK/GameCore/Lua/LuaINotification.h
//
// GameCore::Lua::INotificationInstance —— Lua 通知实例 —— 29/29 全覆盖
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
class INotificationInstance {
public:
    // 0x6E5E30  PushMethods(struct lua_State *, int))
    static void PushMethods(lua_State* a0, int a1) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(lua_State*, int)> f{
            "?PushMethods@INotificationInstance@Lua@GameCore@@SAXPEAUlua_State@@H@Z", 0x6e5e30 };
        f(a0, a1);
    }

    // 0x6E6360  lActivate(struct lua_State *))
    static int lActivate(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lActivate@INotificationInstance@Lua@GameCore@@KAHPEAUlua_State@@@Z", 0x6e6360 };
        return f(a0);
    }

    // 0x6E63D0  lAutoExpires(struct lua_State *))
    static int lAutoExpires(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lAutoExpires@INotificationInstance@Lua@GameCore@@KAHPEAUlua_State@@@Z", 0x6e63d0 };
        return f(a0);
    }

    // 0x6E6420  lCanUserDismiss(struct lua_State *))
    static int lCanUserDismiss(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lCanUserDismiss@INotificationInstance@Lua@GameCore@@KAHPEAUlua_State@@@Z", 0x6e6420 };
        return f(a0);
    }

    // 0x6E6470  lGetAddedTurn(struct lua_State *))
    static int lGetAddedTurn(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGetAddedTurn@INotificationInstance@Lua@GameCore@@KAHPEAUlua_State@@@Z", 0x6e6470 };
        return f(a0);
    }

    // 0x6E64C0  lGetCount(struct lua_State *))
    static int lGetCount(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGetCount@INotificationInstance@Lua@GameCore@@KAHPEAUlua_State@@@Z", 0x6e64c0 };
        return f(a0);
    }

    // 0x6E6510  lGetEndTurnBlocking(struct lua_State *))
    static int lGetEndTurnBlocking(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGetEndTurnBlocking@INotificationInstance@Lua@GameCore@@KAHPEAUlua_State@@@Z", 0x6e6510 };
        return f(a0);
    }

    // 0x6E6560  lGetExpireTurn(struct lua_State *))
    static int lGetExpireTurn(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGetExpireTurn@INotificationInstance@Lua@GameCore@@KAHPEAUlua_State@@@Z", 0x6e6560 };
        return f(a0);
    }

    // 0x6E65B0  lGetGroup(struct lua_State *))
    static int lGetGroup(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGetGroup@INotificationInstance@Lua@GameCore@@KAHPEAUlua_State@@@Z", 0x6e65b0 };
        return f(a0);
    }

    // 0x6E6600  lGetID(struct lua_State *))
    static int lGetID(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGetID@INotificationInstance@Lua@GameCore@@KAHPEAUlua_State@@@Z", 0x6e6600 };
        return f(a0);
    }

    // 0x6E6650  lGetIconName(struct lua_State *))
    static int lGetIconName(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGetIconName@INotificationInstance@Lua@GameCore@@KAHPEAUlua_State@@@Z", 0x6e6650 };
        return f(a0);
    }

    // 0x6E67B0  lGetLocation(struct lua_State *))
    static int lGetLocation(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGetLocation@INotificationInstance@Lua@GameCore@@KAHPEAUlua_State@@@Z", 0x6e67b0 };
        return f(a0);
    }

    // 0x6E6820  lGetMessage(struct lua_State *))
    static int lGetMessage(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGetMessage@INotificationInstance@Lua@GameCore@@KAHPEAUlua_State@@@Z", 0x6e6820 };
        return f(a0);
    }

    // 0x6E6890  lGetPlayerID(struct lua_State *))
    static int lGetPlayerID(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGetPlayerID@INotificationInstance@Lua@GameCore@@KAHPEAUlua_State@@@Z", 0x6e6890 };
        return f(a0);
    }

    // 0x6E68E0  lGetSeverity(struct lua_State *))
    static int lGetSeverity(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGetSeverity@INotificationInstance@Lua@GameCore@@KAHPEAUlua_State@@@Z", 0x6e68e0 };
        return f(a0);
    }

    // 0x6E6930  lGetSummary(struct lua_State *))
    static int lGetSummary(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGetSummary@INotificationInstance@Lua@GameCore@@KAHPEAUlua_State@@@Z", 0x6e6930 };
        return f(a0);
    }

    // 0x6E69A0  lGetTarget(struct lua_State *))
    static int lGetTarget(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGetTarget@INotificationInstance@Lua@GameCore@@KAHPEAUlua_State@@@Z", 0x6e69a0 };
        return f(a0);
    }

    // 0x6E6A50  lGetType(struct lua_State *))
    static int lGetType(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGetType@INotificationInstance@Lua@GameCore@@KAHPEAUlua_State@@@Z", 0x6e6a50 };
        return f(a0);
    }

    // 0x6E6AA0  lGetTypeName(struct lua_State *))
    static int lGetTypeName(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGetTypeName@INotificationInstance@Lua@GameCore@@KAHPEAUlua_State@@@Z", 0x6e6aa0 };
        return f(a0);
    }

    // 0x6E6B30  lGetValue(struct lua_State *))
    static int lGetValue(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGetValue@INotificationInstance@Lua@GameCore@@KAHPEAUlua_State@@@Z", 0x6e6b30 };
        return f(a0);
    }

    // 0x6E6C50  lIsAutoNotify(struct lua_State *))
    static int lIsAutoNotify(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lIsAutoNotify@INotificationInstance@Lua@GameCore@@KAHPEAUlua_State@@@Z", 0x6e6c50 };
        return f(a0);
    }

    // 0x6E6CA0  lIsDismissed(struct lua_State *))
    static int lIsDismissed(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lIsDismissed@INotificationInstance@Lua@GameCore@@KAHPEAUlua_State@@@Z", 0x6e6ca0 };
        return f(a0);
    }

    // 0x6E6CF0  lIsExpired(struct lua_State *))
    static int lIsExpired(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lIsExpired@INotificationInstance@Lua@GameCore@@KAHPEAUlua_State@@@Z", 0x6e6cf0 };
        return f(a0);
    }

    // 0x6E6D40  lIsIconDisplayable(struct lua_State *))
    static int lIsIconDisplayable(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lIsIconDisplayable@INotificationInstance@Lua@GameCore@@KAHPEAUlua_State@@@Z", 0x6e6d40 };
        return f(a0);
    }

    // 0x6E6D90  lIsLocationValid(struct lua_State *))
    static int lIsLocationValid(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lIsLocationValid@INotificationInstance@Lua@GameCore@@KAHPEAUlua_State@@@Z", 0x6e6d90 };
        return f(a0);
    }

    // 0x6E6DF0  lIsNeeded(struct lua_State *))
    static int lIsNeeded(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lIsNeeded@INotificationInstance@Lua@GameCore@@KAHPEAUlua_State@@@Z", 0x6e6df0 };
        return f(a0);
    }

    // 0x6E6E40  lIsTargetValid(struct lua_State *))
    static int lIsTargetValid(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lIsTargetValid@INotificationInstance@Lua@GameCore@@KAHPEAUlua_State@@@Z", 0x6e6e40 };
        return f(a0);
    }

    // 0x6E6EA0  lIsValidForPhase(struct lua_State *))
    static int lIsValidForPhase(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lIsValidForPhase@INotificationInstance@Lua@GameCore@@KAHPEAUlua_State@@@Z", 0x6e6ea0 };
        return f(a0);
    }

    // 0x6E6EF0  lIsVisibleInUI(struct lua_State *))
    static int lIsVisibleInUI(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lIsVisibleInUI@INotificationInstance@Lua@GameCore@@KAHPEAUlua_State@@@Z", 0x6e6ef0 };
        return f(a0);
    }
};

}  // namespace Lua
}  // namespace GameCore

