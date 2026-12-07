#pragma once
// ============================================================================
// Civ6SDK/GameCore/Cache/LuaIPlayer.h
//
// GameCore::Cache::Lua::IPlayer —— 玩家数据的只读视图
//
// ---------------------------------------------------------------------------
// Cache 是什么
// ---------------------------------------------------------------------------
// 引擎把"从状态出发算出来的东西"缓存在这里（产出、增长、外交关系……），
// 按需重算，插件只读。
//
// Lua::I* 这组是 Lua 绑定的后端 —— 方法名与 Lua API 高度对应。
// 大部分方法是 static 且收 lua_State*，因为它们的职责就是给 Lua 供数。
//
// 签名来自 GameCore_XP2_FinalRelease.map，用 tools/rva_to_symbol.exe
// 确认在 Loader 符号库中存在。只收两者都有的。
// ============================================================================

#include "Civ6SDK/GameCore/Entities/Common.h"

struct lua_State;

// Cache 内部类型的前向声明。
// 注意：必须在 GameCore::Cache 之外声明，否则在 Cache 内部用
// "GameCore::Cache::Player::Instance" 会被当成相对路径解析。
namespace GameCore {
namespace Cache {
namespace Player { class Instance; class Culture; class Diplomacy; }
namespace Map    { class Instance; }
namespace City   { class Growth; }
namespace Lua    { class IPlayer; class IPlayerDiplomacy; class IPlayerCulture;
                   class IGame; class ICity; class ICityGrowth; }
}  // namespace Cache
}  // namespace GameCore

namespace GameCore {
namespace Cache {
namespace Lua {

class IPlayer {
public:
    // 0x6A4020  [static]  GetPlayerID(struct lua_State *, int)
    static GameCore::PlayerTypes GetPlayerID(lua_State* a0, int a1) {
        static Civ6SDK::GameCoreFunction<GameCore::PlayerTypes(__fastcall*)(lua_State*, int)> f{
            "?GetPlayerID@IPlayer@Lua@Cache@GameCore@@SA?AW4PlayerTypes@4@PEAUlua_State@@H@Z", 0x6a4060 };
        return f(a0, a1);
    }

    // 0x6A4090  [static]  GetPlayerInstance(struct lua_State *)
    static ::GameCore::Cache::Player::Instance const* GetPlayerInstance(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<::GameCore::Cache::Player::Instance const*(__fastcall*)(lua_State*)> f{
            "?GetPlayerInstance@IPlayer@Lua@Cache@GameCore@@KAPEBVInstance@Player@34@PEAUlua_State@@@Z", 0x6a40d0 };
        return f(a0);
    }

    // 0x6A40E0  [static]  GetPlayerInstance(struct lua_State *, int)
    static ::GameCore::Cache::Player::Instance const* GetPlayerInstance(lua_State* a0, int a1) {
        static Civ6SDK::GameCoreFunction<::GameCore::Cache::Player::Instance const*(__fastcall*)(lua_State*, int)> f{
            "?GetPlayerInstance@IPlayer@Lua@Cache@GameCore@@SAPEBVInstance@Player@34@PEAUlua_State@@H@Z", 0x6a4120 };
        return f(a0, a1);
    }

    // 0x6A8CD0  PushMethods(struct lua_State *, int)
    void PushMethods(lua_State* a0, int a1) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Cache::Lua::IPlayer*, lua_State*, int)> f{
            "?PushMethods@IPlayer@Lua@Cache@GameCore@@UEAAXPEAUlua_State@@H@Z", 0x6a8cd0 };
        f(this, a0, a1);
    }

    // 0x6A9360  [static]  PlayerTypes)
    static void PushPlayer(lua_State* a0, GameCore::PlayerTypes a1) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(lua_State*, GameCore::PlayerTypes)> f{
            "?PushPlayer@IPlayer@Lua@Cache@GameCore@@SAXPEAUlua_State@@W4PlayerTypes@4@@Z", 0x6a93a0 };
        f(a0, a1);
    }

    // 0x6A93B0  [static]  Register(struct lua_State *)
    static void Register(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(lua_State*)> f{
            "?Register@IPlayer@Lua@Cache@GameCore@@SAXPEAUlua_State@@@Z", 0x6a93f0 };
        f(a0);
    }

    // 0x6A9440  [static]  lCanUnreadyTurn(struct lua_State *)
    static int lCanUnreadyTurn(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lCanUnreadyTurn@IPlayer@Lua@Cache@GameCore@@KAHPEAUlua_State@@@Z", 0x6a9480 };
        return f(a0);
    }

    // 0x6A94D0  [static]  lGetAgendaTypes(struct lua_State *)
    static int lGetAgendaTypes(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGetAgendaTypes@IPlayer@Lua@Cache@GameCore@@KAHPEAUlua_State@@@Z", 0x6a9510 };
        return f(a0);
    }

    // 0x6A9680  [static]  lGetCategoryScore(struct lua_State *)
    static int lGetCategoryScore(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGetCategoryScore@IPlayer@Lua@Cache@GameCore@@KAHPEAUlua_State@@@Z", 0x6a96c0 };
        return f(a0);
    }

    // 0x6A9740  [static]  lGetCities(struct lua_State *)
    static int lGetCities(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGetCities@IPlayer@Lua@Cache@GameCore@@KAHPEAUlua_State@@@Z", 0x6a9780 };
        return f(a0);
    }

    // 0x6A97C0  [static]  lGetComponentID(struct lua_State *)
    static int lGetComponentID(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGetComponentID@IPlayer@Lua@Cache@GameCore@@KAHPEAUlua_State@@@Z", 0x6a9800 };
        return f(a0);
    }

    // 0x6A9850  [static]  lGetCulture(struct lua_State *)
    static int lGetCulture(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGetCulture@IPlayer@Lua@Cache@GameCore@@KAHPEAUlua_State@@@Z", 0x6a9890 };
        return f(a0);
    }

    // 0x6A98D0  [static]  lGetDiplomacy(struct lua_State *)
    static int lGetDiplomacy(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGetDiplomacy@IPlayer@Lua@Cache@GameCore@@KAHPEAUlua_State@@@Z", 0x6a9910 };
        return f(a0);
    }

    // 0x6A9950  [static]  lGetDiplomaticAI(struct lua_State *)
    static int lGetDiplomaticAI(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGetDiplomaticAI@IPlayer@Lua@Cache@GameCore@@KAHPEAUlua_State@@@Z", 0x6a9990 };
        return f(a0);
    }

    // 0x6A99D0  [static]  lGetDistricts(struct lua_State *)
    static int lGetDistricts(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGetDistricts@IPlayer@Lua@Cache@GameCore@@KAHPEAUlua_State@@@Z", 0x6a9a10 };
        return f(a0);
    }

    // 0x6A9A50  [static]  lGetEra(struct lua_State *)
    static int lGetEra(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGetEra@IPlayer@Lua@Cache@GameCore@@KAHPEAUlua_State@@@Z", 0x6a9a90 };
        return f(a0);
    }

    // 0x6A9AE0  [static]  lGetGrandStrategicAI(struct lua_State *)
    static int lGetGrandStrategicAI(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGetGrandStrategicAI@IPlayer@Lua@Cache@GameCore@@KAHPEAUlua_State@@@Z", 0x6a9b20 };
        return f(a0);
    }

    // 0x6A9B60  [static]  lGetGreatPeoplePoints(struct lua_State *)
    static int lGetGreatPeoplePoints(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGetGreatPeoplePoints@IPlayer@Lua@Cache@GameCore@@KAHPEAUlua_State@@@Z", 0x6a9ba0 };
        return f(a0);
    }

    // 0x6A9BE0  [static]  lGetID(struct lua_State *)
    static int lGetID(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGetID@IPlayer@Lua@Cache@GameCore@@KAHPEAUlua_State@@@Z", 0x6a9c20 };
        return f(a0);
    }

    // 0x6A9C70  [static]  lGetImprovements(struct lua_State *)
    static int lGetImprovements(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGetImprovements@IPlayer@Lua@Cache@GameCore@@KAHPEAUlua_State@@@Z", 0x6a9cb0 };
        return f(a0);
    }

    // 0x6A9CF0  [static]  lGetInfluence(struct lua_State *)
    static int lGetInfluence(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGetInfluence@IPlayer@Lua@Cache@GameCore@@KAHPEAUlua_State@@@Z", 0x6a9d30 };
        return f(a0);
    }

    // 0x6A9D70  [static]  lGetInfluenceMap(struct lua_State *)
    static int lGetInfluenceMap(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGetInfluenceMap@IPlayer@Lua@Cache@GameCore@@KAHPEAUlua_State@@@Z", 0x6a9db0 };
        return f(a0);
    }

    // 0x6A9DF0  [static]  lGetProperties(struct lua_State *)
    static int lGetProperties(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGetProperties@IPlayer@Lua@Cache@GameCore@@KAHPEAUlua_State@@@Z", 0x6a9e30 };
        return f(a0);
    }

    // 0x6A9E70  [static]  lGetProperty(struct lua_State *)
    static int lGetProperty(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGetProperty@IPlayer@Lua@Cache@GameCore@@KAHPEAUlua_State@@@Z", 0x6a9eb0 };
        return f(a0);
    }

    // 0x6A9EE0  [static]  lGetReligion(struct lua_State *)
    static int lGetReligion(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGetReligion@IPlayer@Lua@Cache@GameCore@@KAHPEAUlua_State@@@Z", 0x6a9f20 };
        return f(a0);
    }

    // 0x6A9F60  [static]  lGetResources(struct lua_State *)
    static int lGetResources(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGetResources@IPlayer@Lua@Cache@GameCore@@KAHPEAUlua_State@@@Z", 0x6a9fa0 };
        return f(a0);
    }

    // 0x6A9FE0  [static]  lGetScore(struct lua_State *)
    static int lGetScore(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGetScore@IPlayer@Lua@Cache@GameCore@@KAHPEAUlua_State@@@Z", 0x6aa020 };
        return f(a0);
    }

    // 0x6AA070  [static]  lGetStats(struct lua_State *)
    static int lGetStats(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGetStats@IPlayer@Lua@Cache@GameCore@@KAHPEAUlua_State@@@Z", 0x6aa0b0 };
        return f(a0);
    }

    // 0x6AA0F0  [static]  lGetTeam(struct lua_State *)
    static int lGetTeam(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGetTeam@IPlayer@Lua@Cache@GameCore@@KAHPEAUlua_State@@@Z", 0x6aa130 };
        return f(a0);
    }

    // 0x6AA180  [static]  lGetTechs(struct lua_State *)
    static int lGetTechs(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGetTechs@IPlayer@Lua@Cache@GameCore@@KAHPEAUlua_State@@@Z", 0x6aa1c0 };
        return f(a0);
    }

    // 0x6AA200  [static]  lGetTrade(struct lua_State *)
    static int lGetTrade(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGetTrade@IPlayer@Lua@Cache@GameCore@@KAHPEAUlua_State@@@Z", 0x6aa240 };
        return f(a0);
    }

    // 0x6AA280  [static]  lGetTreasury(struct lua_State *)
    static int lGetTreasury(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGetTreasury@IPlayer@Lua@Cache@GameCore@@KAHPEAUlua_State@@@Z", 0x6aa2c0 };
        return f(a0);
    }

    // 0x6AA300  [static]  lGetUnits(struct lua_State *)
    static int lGetUnits(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGetUnits@IPlayer@Lua@Cache@GameCore@@KAHPEAUlua_State@@@Z", 0x6aa340 };
        return f(a0);
    }

    // 0x6AA380  [static]  lGetWMDs(struct lua_State *)
    static int lGetWMDs(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGetWMDs@IPlayer@Lua@Cache@GameCore@@KAHPEAUlua_State@@@Z", 0x6aa3c0 };
        return f(a0);
    }

    // 0x6AA400  [static]  lIsAI(struct lua_State *)
    static int lIsAI(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lIsAI@IPlayer@Lua@Cache@GameCore@@KAHPEAUlua_State@@@Z", 0x6aa440 };
        return f(a0);
    }

    // 0x6AA490  [static]  lIsAlive(struct lua_State *)
    static int lIsAlive(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lIsAlive@IPlayer@Lua@Cache@GameCore@@KAHPEAUlua_State@@@Z", 0x6aa4d0 };
        return f(a0);
    }

    // 0x6AA520  [static]  lIsBarbarian(struct lua_State *)
    static int lIsBarbarian(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lIsBarbarian@IPlayer@Lua@Cache@GameCore@@KAHPEAUlua_State@@@Z", 0x6aa560 };
        return f(a0);
    }

    // 0x6AA5B0  [static]  lIsHuman(struct lua_State *)
    static int lIsHuman(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lIsHuman@IPlayer@Lua@Cache@GameCore@@KAHPEAUlua_State@@@Z", 0x6aa5f0 };
        return f(a0);
    }

    // 0x6AA640  [static]  lIsMajor(struct lua_State *)
    static int lIsMajor(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lIsMajor@IPlayer@Lua@Cache@GameCore@@KAHPEAUlua_State@@@Z", 0x6aa680 };
        return f(a0);
    }

    // 0x6AA6D0  [static]  lIsMinor(struct lua_State *)
    static int lIsMinor(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lIsMinor@IPlayer@Lua@Cache@GameCore@@KAHPEAUlua_State@@@Z", 0x6aa710 };
        return f(a0);
    }

    // 0x6AA760  [static]  lIsTurnActive(struct lua_State *)
    static int lIsTurnActive(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lIsTurnActive@IPlayer@Lua@Cache@GameCore@@KAHPEAUlua_State@@@Z", 0x6aa7a0 };
        return f(a0);
    }

    // 0x6AA7F0  [static]  lIsTurnActiveComplete(struct lua_State *)
    static int lIsTurnActiveComplete(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lIsTurnActiveComplete@IPlayer@Lua@Cache@GameCore@@KAHPEAUlua_State@@@Z", 0x6aa830 };
        return f(a0);
    }

    // 0x6AA880  [static]  lWasEverAlive(struct lua_State *)
    static int lWasEverAlive(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lWasEverAlive@IPlayer@Lua@Cache@GameCore@@KAHPEAUlua_State@@@Z", 0x6aa8c0 };
        return f(a0);
    }

    // 0x6AA910  [static]  pRegister(struct lua_State *)
    static int pRegister(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?pRegister@IPlayer@Lua@Cache@GameCore@@KAHPEAUlua_State@@@Z", 0x6aa950 };
        return f(a0);
    }
};

}  // namespace Lua
}  // namespace Cache
}  // namespace GameCore
