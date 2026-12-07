#pragma once
// ============================================================================
// Civ6SDK/GameCore/Lua/LuaIDeal.h
//
// GameCore::Lua::IDeal —— Lua 交易 —— 25/25 全覆盖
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
class IDeal {
public:
    // 0x6CDE60  PushMethods(struct lua_State *, int))
    static void PushMethods(lua_State* a0, int a1) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(lua_State*, int)> f{
            "?PushMethods@IDeal@Lua@GameCore@@SAXPEAUlua_State@@H@Z", 0x6cde60 };
        f(a0, a1);
    }

    // 0x6CE2B0  lAddItemOfType(struct lua_State *))
    static int lAddItemOfType(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lAddItemOfType@IDeal@Lua@GameCore@@KAHPEAUlua_State@@@Z", 0x6ce2b0 };
        return f(a0);
    }

    // 0x6CE4A0  lClearItemsByType(struct lua_State *))
    static int lClearItemsByType(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lClearItemsByType@IDeal@Lua@GameCore@@KAHPEAUlua_State@@@Z", 0x6ce4a0 };
        return f(a0);
    }

    // 0x6CE6C0  lClearItemsByValue(struct lua_State *))
    static int lClearItemsByValue(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lClearItemsByValue@IDeal@Lua@GameCore@@KAHPEAUlua_State@@@Z", 0x6ce6c0 };
        return f(a0);
    }

    // 0x6CE800  lFindItemByID(struct lua_State *))
    static int lFindItemByID(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lFindItemByID@IDeal@Lua@GameCore@@KAHPEAUlua_State@@@Z", 0x6ce800 };
        return f(a0);
    }

    // 0x6CE880  lFindItemByType(struct lua_State *))
    static int lFindItemByType(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lFindItemByType@IDeal@Lua@GameCore@@KAHPEAUlua_State@@@Z", 0x6ce880 };
        return f(a0);
    }

    // 0x6CE9C0  lFindItemByValueType(struct lua_State *))
    static int lFindItemByValueType(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lFindItemByValueType@IDeal@Lua@GameCore@@KAHPEAUlua_State@@@Z", 0x6ce9c0 };
        return f(a0);
    }

    // 0x6CEB20  lFindItemsByType(struct lua_State *))
    static int lFindItemsByType(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lFindItemsByType@IDeal@Lua@GameCore@@KAHPEAUlua_State@@@Z", 0x6ceb20 };
        return f(a0);
    }

    // 0x6CECF0  lFindItemsByValueType(struct lua_State *))
    static int lFindItemsByValueType(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lFindItemsByValueType@IDeal@Lua@GameCore@@KAHPEAUlua_State@@@Z", 0x6cecf0 };
        return f(a0);
    }

    // 0x6CEF40  lGetItemCount(struct lua_State *))
    static int lGetItemCount(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGetItemCount@IDeal@Lua@GameCore@@KAHPEAUlua_State@@@Z", 0x6cef40 };
        return f(a0);
    }

    // 0x6CF170  lGetItemParent(struct lua_State *))
    static int lGetItemParent(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGetItemParent@IDeal@Lua@GameCore@@KAHPEAUlua_State@@@Z", 0x6cf170 };
        return f(a0);
    }

    // 0x6CF230  lGetOtherPlayerID(struct lua_State *))
    static int lGetOtherPlayerID(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGetOtherPlayerID@IDeal@Lua@GameCore@@KAHPEAUlua_State@@@Z", 0x6cf230 };
        return f(a0);
    }

    // 0x6CF2B0  lGetPlayer1ID(struct lua_State *))
    static int lGetPlayer1ID(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGetPlayer1ID@IDeal@Lua@GameCore@@KAHPEAUlua_State@@@Z", 0x6cf2b0 };
        return f(a0);
    }

    // 0x6CF300  lGetPlayer2ID(struct lua_State *))
    static int lGetPlayer2ID(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGetPlayer2ID@IDeal@Lua@GameCore@@KAHPEAUlua_State@@@Z", 0x6cf300 };
        return f(a0);
    }

    // 0x6CF350  lHasUnacceptableItems(struct lua_State *))
    static int lHasUnacceptableItems(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lHasUnacceptableItems@IDeal@Lua@GameCore@@KAHPEAUlua_State@@@Z", 0x6cf350 };
        return f(a0);
    }

    // 0x6CF3A0  lIsDemand(struct lua_State *))
    static int lIsDemand(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lIsDemand@IDeal@Lua@GameCore@@KAHPEAUlua_State@@@Z", 0x6cf3a0 };
        return f(a0);
    }

    // 0x6CF3E0  lIsGift(struct lua_State *))
    static int lIsGift(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lIsGift@IDeal@Lua@GameCore@@KAHPEAUlua_State@@@Z", 0x6cf3e0 };
        return f(a0);
    }

    // 0x6CF420  lIsValid(struct lua_State *))
    static int lIsValid(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lIsValid@IDeal@Lua@GameCore@@KAHPEAUlua_State@@@Z", 0x6cf420 };
        return f(a0);
    }

    // 0x6CF550  lItems(struct lua_State *))
    static int lItems(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lItems@IDeal@Lua@GameCore@@KAHPEAUlua_State@@@Z", 0x6cf550 };
        return f(a0);
    }

    // 0x6CF5B0  lItemsAux(struct lua_State *))
    static int lItemsAux(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lItemsAux@IDeal@Lua@GameCore@@KAHPEAUlua_State@@@Z", 0x6cf5b0 };
        return f(a0);
    }

    // 0x6CF6F0  lRemoveItem(struct lua_State *))
    static int lRemoveItem(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lRemoveItem@IDeal@Lua@GameCore@@KAHPEAUlua_State@@@Z", 0x6cf6f0 };
        return f(a0);
    }

    // 0x6CF790  lRemoveItemByID(struct lua_State *))
    static int lRemoveItemByID(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lRemoveItemByID@IDeal@Lua@GameCore@@KAHPEAUlua_State@@@Z", 0x6cf790 };
        return f(a0);
    }

    // 0x6CF7F0  lSetUnacceptableItem(struct lua_State *))
    static int lSetUnacceptableItem(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lSetUnacceptableItem@IDeal@Lua@GameCore@@KAHPEAUlua_State@@@Z", 0x6cf7f0 };
        return f(a0);
    }

    // 0x6CF840  lSetUnacceptableItemByID(struct lua_State *))
    static int lSetUnacceptableItemByID(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lSetUnacceptableItemByID@IDeal@Lua@GameCore@@KAHPEAUlua_State@@@Z", 0x6cf840 };
        return f(a0);
    }

    // 0x6CF890  lValidate(struct lua_State *))
    static int lValidate(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lValidate@IDeal@Lua@GameCore@@KAHPEAUlua_State@@@Z", 0x6cf890 };
        return f(a0);
    }
};

}  // namespace Lua
}  // namespace GameCore

