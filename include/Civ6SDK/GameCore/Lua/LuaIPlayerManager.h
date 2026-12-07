#pragma once
// ============================================================================
// Civ6SDK/GameCore/Lua/LuaIPlayerManager.h
//
// GameCore::Lua::IPlayerManager —— Lua 玩家管理器 —— 30/30 全覆盖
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
class IPlayerManager {
public:
    // 0x6F3D10  Register(struct lua_State *))
    static void Register(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(lua_State*)> f{
            "?Register@IPlayerManager@Lua@GameCore@@SAXPEAUlua_State@@@Z", 0x6f3d10 };
        f(a0);
    }

    // 0x6F3DA0  RegisterMembers(struct lua_State *))
    void RegisterMembers(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Lua::IPlayerManager*, lua_State*)> f{
            "?RegisterMembers@IPlayerManager@Lua@GameCore@@UEAAXPEAUlua_State@@@Z", 0x6f3da0 };
        f(this, a0);
    }

    // 0x6F42E0  lGetAlive(struct lua_State *))
    static int lGetAlive(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGetAlive@IPlayerManager@Lua@GameCore@@KAHPEAUlua_State@@@Z", 0x6f42e0 };
        return f(a0);
    }

    // 0x6F43B0  lGetAliveBarbarianIDs(struct lua_State *))
    static int lGetAliveBarbarianIDs(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGetAliveBarbarianIDs@IPlayerManager@Lua@GameCore@@KAHPEAUlua_State@@@Z", 0x6f43b0 };
        return f(a0);
    }

    // 0x6F4490  lGetAliveBarbarians(struct lua_State *))
    static int lGetAliveBarbarians(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGetAliveBarbarians@IPlayerManager@Lua@GameCore@@KAHPEAUlua_State@@@Z", 0x6f4490 };
        return f(a0);
    }

    // 0x6F4560  lGetAliveBarbariansCount(struct lua_State *))
    static int lGetAliveBarbariansCount(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGetAliveBarbariansCount@IPlayerManager@Lua@GameCore@@KAHPEAUlua_State@@@Z", 0x6f4560 };
        return f(a0);
    }

    // 0x6F45B0  lGetAliveIDs(struct lua_State *))
    static int lGetAliveIDs(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGetAliveIDs@IPlayerManager@Lua@GameCore@@KAHPEAUlua_State@@@Z", 0x6f45b0 };
        return f(a0);
    }

    // 0x6F4690  lGetAliveMajorIDs(struct lua_State *))
    static int lGetAliveMajorIDs(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGetAliveMajorIDs@IPlayerManager@Lua@GameCore@@KAHPEAUlua_State@@@Z", 0x6f4690 };
        return f(a0);
    }

    // 0x6F4770  lGetAliveMajors(struct lua_State *))
    static int lGetAliveMajors(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGetAliveMajors@IPlayerManager@Lua@GameCore@@KAHPEAUlua_State@@@Z", 0x6f4770 };
        return f(a0);
    }

    // 0x6F4840  lGetAliveMajorsCount(struct lua_State *))
    static int lGetAliveMajorsCount(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGetAliveMajorsCount@IPlayerManager@Lua@GameCore@@KAHPEAUlua_State@@@Z", 0x6f4840 };
        return f(a0);
    }

    // 0x6F4890  lGetAliveMinorIDs(struct lua_State *))
    static int lGetAliveMinorIDs(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGetAliveMinorIDs@IPlayerManager@Lua@GameCore@@KAHPEAUlua_State@@@Z", 0x6f4890 };
        return f(a0);
    }

    // 0x6F4970  lGetAliveMinors(struct lua_State *))
    static int lGetAliveMinors(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGetAliveMinors@IPlayerManager@Lua@GameCore@@KAHPEAUlua_State@@@Z", 0x6f4970 };
        return f(a0);
    }

    // 0x6F4A40  lGetAliveMinorsCount(struct lua_State *))
    static int lGetAliveMinorsCount(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGetAliveMinorsCount@IPlayerManager@Lua@GameCore@@KAHPEAUlua_State@@@Z", 0x6f4a40 };
        return f(a0);
    }

    // 0x6F4A90  lGetDefaultProperty(struct lua_State *))
    static int lGetDefaultProperty(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGetDefaultProperty@IPlayerManager@Lua@GameCore@@KAHPEAUlua_State@@@Z", 0x6f4a90 };
        return f(a0);
    }

    // 0x6F4B50  lGetPlayer(struct lua_State *))
    static int lGetPlayer(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGetPlayer@IPlayerManager@Lua@GameCore@@KAHPEAUlua_State@@@Z", 0x6f4b50 };
        return f(a0);
    }

    // 0x6F4BF0  lGetProperty(struct lua_State *))
    static int lGetProperty(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGetProperty@IPlayerManager@Lua@GameCore@@KAHPEAUlua_State@@@Z", 0x6f4bf0 };
        return f(a0);
    }

    // 0x6F4CD0  lGetWasEverAlive(struct lua_State *))
    static int lGetWasEverAlive(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGetWasEverAlive@IPlayerManager@Lua@GameCore@@KAHPEAUlua_State@@@Z", 0x6f4cd0 };
        return f(a0);
    }

    // 0x6F4DA0  lGetWasEverAliveCount(struct lua_State *))
    static int lGetWasEverAliveCount(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGetWasEverAliveCount@IPlayerManager@Lua@GameCore@@KAHPEAUlua_State@@@Z", 0x6f4da0 };
        return f(a0);
    }

    // 0x6F4DF0  lGetWasEverAliveIDs(struct lua_State *))
    static int lGetWasEverAliveIDs(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGetWasEverAliveIDs@IPlayerManager@Lua@GameCore@@KAHPEAUlua_State@@@Z", 0x6f4df0 };
        return f(a0);
    }

    // 0x6F4ED0  lGetWasEverAliveMajorIDs(struct lua_State *))
    static int lGetWasEverAliveMajorIDs(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGetWasEverAliveMajorIDs@IPlayerManager@Lua@GameCore@@KAHPEAUlua_State@@@Z", 0x6f4ed0 };
        return f(a0);
    }

    // 0x6F4FB0  lGetWasEverAliveMajors(struct lua_State *))
    static int lGetWasEverAliveMajors(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGetWasEverAliveMajors@IPlayerManager@Lua@GameCore@@KAHPEAUlua_State@@@Z", 0x6f4fb0 };
        return f(a0);
    }

    // 0x6F5080  lGetWasEverAliveMajorsCount(struct lua_State *))
    static int lGetWasEverAliveMajorsCount(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGetWasEverAliveMajorsCount@IPlayerManager@Lua@GameCore@@KAHPEAUlua_State@@@Z", 0x6f5080 };
        return f(a0);
    }

    // 0x6F50D0  lIsAlive(struct lua_State *))
    static int lIsAlive(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lIsAlive@IPlayerManager@Lua@GameCore@@KAHPEAUlua_State@@@Z", 0x6f50d0 };
        return f(a0);
    }

    // 0x6F5180  lIsValid(struct lua_State *))
    static int lIsValid(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lIsValid@IPlayerManager@Lua@GameCore@@KAHPEAUlua_State@@@Z", 0x6f5180 };
        return f(a0);
    }

    // 0x6F5220  lIsValidID(struct lua_State *))
    static int lIsValidID(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lIsValidID@IPlayerManager@Lua@GameCore@@KAHPEAUlua_State@@@Z", 0x6f5220 };
        return f(a0);
    }

    // 0x6F52A0  lSetDefaultProperty(struct lua_State *))
    static int lSetDefaultProperty(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lSetDefaultProperty@IPlayerManager@Lua@GameCore@@KAHPEAUlua_State@@@Z", 0x6f52a0 };
        return f(a0);
    }

    // 0x6F52F0  lSetLocalObserverTo(struct lua_State *))
    static int lSetLocalObserverTo(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lSetLocalObserverTo@IPlayerManager@Lua@GameCore@@KAHPEAUlua_State@@@Z", 0x6f52f0 };
        return f(a0);
    }

    // 0x6F5330  lSetLocalPlayerAndObserver(struct lua_State *))
    static int lSetLocalPlayerAndObserver(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lSetLocalPlayerAndObserver@IPlayerManager@Lua@GameCore@@KAHPEAUlua_State@@@Z", 0x6f5330 };
        return f(a0);
    }

    // 0x6F5390  lSetProperty(struct lua_State *))
    static int lSetProperty(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lSetProperty@IPlayerManager@Lua@GameCore@@KAHPEAUlua_State@@@Z", 0x6f5390 };
        return f(a0);
    }

    // 0x6F54A0  lWasEverAlive(struct lua_State *))
    static int lWasEverAlive(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lWasEverAlive@IPlayerManager@Lua@GameCore@@KAHPEAUlua_State@@@Z", 0x6f54a0 };
        return f(a0);
    }
};

}  // namespace Lua
}  // namespace GameCore

