#pragma once
// ============================================================================
// Civ6SDK/GameCore/Lua/LuaIPlayerDiplomacy.h
//
// GameCore::Lua::IPlayerDiplomacy —— Lua 玩家外交 —— 28/28 全覆盖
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
class IPlayerDiplomacy {
public:
    // 0x6F1950  PushMethods(struct lua_State *, int))
    void PushMethods(lua_State* a0, int a1) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Lua::IPlayerDiplomacy*, lua_State*, int)> f{
            "?PushMethods@IPlayerDiplomacy@Lua@GameCore@@UEAAXPEAUlua_State@@H@Z", 0x6f1950 };
        f(this, a0, a1);
    }

    // 0x6F1E30  Register(struct lua_State *))
    static void Register(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(lua_State*)> f{
            "?Register@IPlayerDiplomacy@Lua@GameCore@@SAXPEAUlua_State@@@Z", 0x6f1e30 };
        f(a0);
    }

    // 0x6F1EA0  lCanDeclareWarOn(struct lua_State *))
    static int lCanDeclareWarOn(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lCanDeclareWarOn@IPlayerDiplomacy@Lua@GameCore@@KAHPEAUlua_State@@@Z", 0x6f1ea0 };
        return f(a0);
    }

    // 0x6F2060  lCanMakePeaceWith(struct lua_State *))
    static int lCanMakePeaceWith(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lCanMakePeaceWith@IPlayerDiplomacy@Lua@GameCore@@KAHPEAUlua_State@@@Z", 0x6f2060 };
        return f(a0);
    }

    // 0x6F2160  lDeclareWarOn(struct lua_State *))
    static int lDeclareWarOn(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lDeclareWarOn@IPlayerDiplomacy@Lua@GameCore@@KAHPEAUlua_State@@@Z", 0x6f2160 };
        return f(a0);
    }

    // 0x6F2170  lGetMetTurn(struct lua_State *))
    static int lGetMetTurn(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGetMetTurn@IPlayerDiplomacy@Lua@GameCore@@KAHPEAUlua_State@@@Z", 0x6f2170 };
        return f(a0);
    }

    // 0x6F21E0  lGetVisibilityOn(struct lua_State *))
    static int lGetVisibilityOn(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGetVisibilityOn@IPlayerDiplomacy@Lua@GameCore@@KAHPEAUlua_State@@@Z", 0x6f21e0 };
        return f(a0);
    }

    // 0x6F2250  lHasAllied(struct lua_State *))
    static int lHasAllied(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lHasAllied@IPlayerDiplomacy@Lua@GameCore@@KAHPEAUlua_State@@@Z", 0x6f2250 };
        return f(a0);
    }

    // 0x6F22B0  lHasDeclaredFriendship(struct lua_State *))
    static int lHasDeclaredFriendship(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lHasDeclaredFriendship@IPlayerDiplomacy@Lua@GameCore@@KAHPEAUlua_State@@@Z", 0x6f22b0 };
        return f(a0);
    }

    // 0x6F2310  lHasDelegationAt(struct lua_State *))
    static int lHasDelegationAt(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lHasDelegationAt@IPlayerDiplomacy@Lua@GameCore@@KAHPEAUlua_State@@@Z", 0x6f2310 };
        return f(a0);
    }

    // 0x6F2370  lHasEmbassyAt(struct lua_State *))
    static int lHasEmbassyAt(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lHasEmbassyAt@IPlayerDiplomacy@Lua@GameCore@@KAHPEAUlua_State@@@Z", 0x6f2370 };
        return f(a0);
    }

    // 0x6F23D0  lHasMet(struct lua_State *))
    static int lHasMet(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lHasMet@IPlayerDiplomacy@Lua@GameCore@@KAHPEAUlua_State@@@Z", 0x6f23d0 };
        return f(a0);
    }

    // 0x6F2430  lIsAtWarWith(struct lua_State *))
    static int lIsAtWarWith(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lIsAtWarWith@IPlayerDiplomacy@Lua@GameCore@@KAHPEAUlua_State@@@Z", 0x6f2430 };
        return f(a0);
    }

    // 0x6F2490  lIsAtWarWithHumans(struct lua_State *))
    static int lIsAtWarWithHumans(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lIsAtWarWithHumans@IPlayerDiplomacy@Lua@GameCore@@KAHPEAUlua_State@@@Z", 0x6f2490 };
        return f(a0);
    }

    // 0x6F24E0  lIsVisibilitySourceActive(struct lua_State *))
    static int lIsVisibilitySourceActive(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lIsVisibilitySourceActive@IPlayerDiplomacy@Lua@GameCore@@KAHPEAUlua_State@@@Z", 0x6f24e0 };
        return f(a0);
    }

    // 0x6F2560  lMakePeaceWith(struct lua_State *))
    static int lMakePeaceWith(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lMakePeaceWith@IPlayerDiplomacy@Lua@GameCore@@KAHPEAUlua_State@@@Z", 0x6f2560 };
        return f(a0);
    }

    // 0x6F25C0  lNeverMakePeaceWith(struct lua_State *))
    static int lNeverMakePeaceWith(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lNeverMakePeaceWith@IPlayerDiplomacy@Lua@GameCore@@KAHPEAUlua_State@@@Z", 0x6f25c0 };
        return f(a0);
    }

    // 0x6F2610  lRecheckVisibilityOn(struct lua_State *))
    static int lRecheckVisibilityOn(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lRecheckVisibilityOn@IPlayerDiplomacy@Lua@GameCore@@KAHPEAUlua_State@@@Z", 0x6f2610 };
        return f(a0);
    }

    // 0x6F2660  lRecheckVisibilityOnAll(struct lua_State *))
    static int lRecheckVisibilityOnAll(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lRecheckVisibilityOnAll@IPlayerDiplomacy@Lua@GameCore@@KAHPEAUlua_State@@@Z", 0x6f2660 };
        return f(a0);
    }

    // 0x6F2680  lSendKudoTo(struct lua_State *))
    static int lSendKudoTo(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lSendKudoTo@IPlayerDiplomacy@Lua@GameCore@@KAHPEAUlua_State@@@Z", 0x6f2680 };
        return f(a0);
    }

    // 0x6F2700  lSendWarningTo(struct lua_State *))
    static int lSendWarningTo(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lSendWarningTo@IPlayerDiplomacy@Lua@GameCore@@KAHPEAUlua_State@@@Z", 0x6f2700 };
        return f(a0);
    }

    // 0x6F2780  lSetHasAllied(struct lua_State *))
    static int lSetHasAllied(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lSetHasAllied@IPlayerDiplomacy@Lua@GameCore@@KAHPEAUlua_State@@@Z", 0x6f2780 };
        return f(a0);
    }

    // 0x6F27E0  lSetHasDeclaredFriendship(struct lua_State *))
    static int lSetHasDeclaredFriendship(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lSetHasDeclaredFriendship@IPlayerDiplomacy@Lua@GameCore@@KAHPEAUlua_State@@@Z", 0x6f27e0 };
        return f(a0);
    }

    // 0x6F2840  lSetHasDelegationAt(struct lua_State *))
    static int lSetHasDelegationAt(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lSetHasDelegationAt@IPlayerDiplomacy@Lua@GameCore@@KAHPEAUlua_State@@@Z", 0x6f2840 };
        return f(a0);
    }

    // 0x6F28A0  lSetHasEmbassyAt(struct lua_State *))
    static int lSetHasEmbassyAt(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lSetHasEmbassyAt@IPlayerDiplomacy@Lua@GameCore@@KAHPEAUlua_State@@@Z", 0x6f28a0 };
        return f(a0);
    }

    // 0x6F2900  lSetHasMet(struct lua_State *))
    static int lSetHasMet(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lSetHasMet@IPlayerDiplomacy@Lua@GameCore@@KAHPEAUlua_State@@@Z", 0x6f2900 };
        return f(a0);
    }

    // 0x6F29C0  lSetPermanentAlliance(struct lua_State *))
    static int lSetPermanentAlliance(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lSetPermanentAlliance@IPlayerDiplomacy@Lua@GameCore@@KAHPEAUlua_State@@@Z", 0x6f29c0 };
        return f(a0);
    }

    // 0x6F2A10  lSetVisibilityOn(struct lua_State *))
    static int lSetVisibilityOn(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lSetVisibilityOn@IPlayerDiplomacy@Lua@GameCore@@KAHPEAUlua_State@@@Z", 0x6f2a10 };
        return f(a0);
    }
};

}  // namespace Lua
}  // namespace GameCore

