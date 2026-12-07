#pragma once
// ============================================================================
// Civ6SDK/GameCore/Lua/LuaIPlayer.h
//
// GameCore::Lua::IPlayer —— Lua Player 对象（IPlayer）的后端 —— 54/56 = 96%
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
class IPlayer {
public:
    // 0x6E8160  GetPlayerInstance(struct lua_State *))
    static GameCore::Player::Instance* GetPlayerInstance(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<GameCore::Player::Instance*(__fastcall*)(lua_State*)> f{
            "?GetPlayerInstance@IPlayer@Lua@GameCore@@KAPEAVInstance@Player@3@PEAUlua_State@@@Z", 0x6e8160 };
        return f(a0);
    }

    // 0x6E81D0  GetPlayerInstance(struct lua_State *, int))
    static GameCore::Player::Instance const* GetPlayerInstance(lua_State* a0, int a1) {
        static Civ6SDK::GameCoreFunction<GameCore::Player::Instance const*(__fastcall*)(lua_State*, int)> f{
            "?GetPlayerInstance@IPlayer@Lua@GameCore@@SAPEBVInstance@Player@3@PEAUlua_State@@H@Z", 0x6e81d0 };
        return f(a0, a1);
    }

    // 0x6ECC10  PushMethods(struct lua_State *, int))
    void PushMethods(lua_State* a0, int a1) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Lua::IPlayer*, lua_State*, int)> f{
            "?PushMethods@IPlayer@Lua@GameCore@@UEAAXPEAUlua_State@@H@Z", 0x6ecc10 };
        f(this, a0, a1);
    }

    // 0x6ED4B0  PushPlayer(struct lua_State *, enum GameCore::PlayerTypes))
    static void PushPlayer(lua_State* a0, GameCore::PlayerTypes a1) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(lua_State*, GameCore::PlayerTypes)> f{
            "?PushPlayer@IPlayer@Lua@GameCore@@SAXPEAUlua_State@@W4PlayerTypes@3@@Z", 0x6ed4b0 };
        f(a0, a1);
    }

    // 0x6ED500  Register(struct lua_State *))
    static void Register(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(lua_State*)> f{
            "?Register@IPlayer@Lua@GameCore@@SAXPEAUlua_State@@@Z", 0x6ed500 };
        f(a0);
    }

    // 0x6ED590  lAttachModifierByID(struct lua_State *))
    static int lAttachModifierByID(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lAttachModifierByID@IPlayer@Lua@GameCore@@KAHPEAUlua_State@@@Z", 0x6ed590 };
        return f(a0);
    }

    // 0x6ED810  lChangeScoringScenario1(struct lua_State *))
    static int lChangeScoringScenario1(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lChangeScoringScenario1@IPlayer@Lua@GameCore@@KAHPEAUlua_State@@@Z", 0x6ed810 };
        return f(a0);
    }

    // 0x6ED870  lChangeScoringScenario2(struct lua_State *))
    static int lChangeScoringScenario2(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lChangeScoringScenario2@IPlayer@Lua@GameCore@@KAHPEAUlua_State@@@Z", 0x6ed870 };
        return f(a0);
    }

    // 0x6ED8D0  lChangeScoringScenario3(struct lua_State *))
    static int lChangeScoringScenario3(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lChangeScoringScenario3@IPlayer@Lua@GameCore@@KAHPEAUlua_State@@@Z", 0x6ed8d0 };
        return f(a0);
    }

    // 0x6ED930  lGetAi_Diplomacy(struct lua_State *))
    static int lGetAi_Diplomacy(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGetAi_Diplomacy@IPlayer@Lua@GameCore@@KAHPEAUlua_State@@@Z", 0x6ed930 };
        return f(a0);
    }

    // 0x6ED970  lGetAi_Military(struct lua_State *))
    static int lGetAi_Military(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGetAi_Military@IPlayer@Lua@GameCore@@KAHPEAUlua_State@@@Z", 0x6ed970 };
        return f(a0);
    }

    // 0x6ED9B0  lGetAi_Religion(struct lua_State *))
    static int lGetAi_Religion(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGetAi_Religion@IPlayer@Lua@GameCore@@KAHPEAUlua_State@@@Z", 0x6ed9b0 };
        return f(a0);
    }

    // 0x6ED9F0  lGetCities(struct lua_State *))
    static int lGetCities(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGetCities@IPlayer@Lua@GameCore@@KAHPEAUlua_State@@@Z", 0x6ed9f0 };
        return f(a0);
    }

    // 0x6EDA30  lGetComponentID(struct lua_State *))
    static int lGetComponentID(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGetComponentID@IPlayer@Lua@GameCore@@KAHPEAUlua_State@@@Z", 0x6eda30 };
        return f(a0);
    }

    // 0x6EDA80  lGetCulture(struct lua_State *))
    static int lGetCulture(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGetCulture@IPlayer@Lua@GameCore@@KAHPEAUlua_State@@@Z", 0x6eda80 };
        return f(a0);
    }

    // 0x6EDAC0  lGetDiplomacy(struct lua_State *))
    static int lGetDiplomacy(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGetDiplomacy@IPlayer@Lua@GameCore@@KAHPEAUlua_State@@@Z", 0x6edac0 };
        return f(a0);
    }

    // 0x6EDB00  lGetDistricts(struct lua_State *))
    static int lGetDistricts(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGetDistricts@IPlayer@Lua@GameCore@@KAHPEAUlua_State@@@Z", 0x6edb00 };
        return f(a0);
    }

    // 0x6EDB40  lGetEra(struct lua_State *))
    static int lGetEra(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGetEra@IPlayer@Lua@GameCore@@KAHPEAUlua_State@@@Z", 0x6edb40 };
        return f(a0);
    }

    // 0x6EDB90  lGetEras(struct lua_State *))
    static int lGetEras(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGetEras@IPlayer@Lua@GameCore@@KAHPEAUlua_State@@@Z", 0x6edb90 };
        return f(a0);
    }

    // 0x6EDBD0  lGetGreatPeoplePoints(struct lua_State *))
    static int lGetGreatPeoplePoints(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGetGreatPeoplePoints@IPlayer@Lua@GameCore@@KAHPEAUlua_State@@@Z", 0x6edbd0 };
        return f(a0);
    }

    // 0x6EDC10  lGetID(struct lua_State *))
    static int lGetID(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGetID@IPlayer@Lua@GameCore@@KAHPEAUlua_State@@@Z", 0x6edc10 };
        return f(a0);
    }

    // 0x6EDC60  lGetInfluence(struct lua_State *))
    static int lGetInfluence(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGetInfluence@IPlayer@Lua@GameCore@@KAHPEAUlua_State@@@Z", 0x6edc60 };
        return f(a0);
    }

    // 0x6EDCA0  lGetProperty(struct lua_State *))
    static int lGetProperty(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGetProperty@IPlayer@Lua@GameCore@@KAHPEAUlua_State@@@Z", 0x6edca0 };
        return f(a0);
    }

    // 0x6EDCD0  lGetReligion(struct lua_State *))
    static int lGetReligion(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGetReligion@IPlayer@Lua@GameCore@@KAHPEAUlua_State@@@Z", 0x6edcd0 };
        return f(a0);
    }

    // 0x6EDD10  lGetResources(struct lua_State *))
    static int lGetResources(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGetResources@IPlayer@Lua@GameCore@@KAHPEAUlua_State@@@Z", 0x6edd10 };
        return f(a0);
    }

    // 0x6EDD50  lGetScore(struct lua_State *))
    static int lGetScore(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGetScore@IPlayer@Lua@GameCore@@KAHPEAUlua_State@@@Z", 0x6edd50 };
        return f(a0);
    }

    // 0x6EDDA0  lGetScoringScenario1(struct lua_State *))
    static int lGetScoringScenario1(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGetScoringScenario1@IPlayer@Lua@GameCore@@KAHPEAUlua_State@@@Z", 0x6edda0 };
        return f(a0);
    }

    // 0x6EDDF0  lGetScoringScenario2(struct lua_State *))
    static int lGetScoringScenario2(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGetScoringScenario2@IPlayer@Lua@GameCore@@KAHPEAUlua_State@@@Z", 0x6eddf0 };
        return f(a0);
    }

    // 0x6EDE40  lGetScoringScenario3(struct lua_State *))
    static int lGetScoringScenario3(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGetScoringScenario3@IPlayer@Lua@GameCore@@KAHPEAUlua_State@@@Z", 0x6ede40 };
        return f(a0);
    }

    // 0x6EDE90  lGetStartingPlot(struct lua_State *))
    static int lGetStartingPlot(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGetStartingPlot@IPlayer@Lua@GameCore@@KAHPEAUlua_State@@@Z", 0x6ede90 };
        return f(a0);
    }

    // 0x6EDEF0  lGetStats(struct lua_State *))
    static int lGetStats(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGetStats@IPlayer@Lua@GameCore@@KAHPEAUlua_State@@@Z", 0x6edef0 };
        return f(a0);
    }

    // 0x6EDF30  lGetTeam(struct lua_State *))
    static int lGetTeam(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGetTeam@IPlayer@Lua@GameCore@@KAHPEAUlua_State@@@Z", 0x6edf30 };
        return f(a0);
    }

    // 0x6EDF80  lGetTechs(struct lua_State *))
    static int lGetTechs(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGetTechs@IPlayer@Lua@GameCore@@KAHPEAUlua_State@@@Z", 0x6edf80 };
        return f(a0);
    }

    // 0x6EDFC0  lGetTrade(struct lua_State *))
    static int lGetTrade(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGetTrade@IPlayer@Lua@GameCore@@KAHPEAUlua_State@@@Z", 0x6edfc0 };
        return f(a0);
    }

    // 0x6EE000  lGetTreasury(struct lua_State *))
    static int lGetTreasury(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGetTreasury@IPlayer@Lua@GameCore@@KAHPEAUlua_State@@@Z", 0x6ee000 };
        return f(a0);
    }

    // 0x6EE040  lGetUnits(struct lua_State *))
    static int lGetUnits(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGetUnits@IPlayer@Lua@GameCore@@KAHPEAUlua_State@@@Z", 0x6ee040 };
        return f(a0);
    }

    // 0x6EE080  lGetWMDs(struct lua_State *))
    static int lGetWMDs(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGetWMDs@IPlayer@Lua@GameCore@@KAHPEAUlua_State@@@Z", 0x6ee080 };
        return f(a0);
    }

    // 0x6EE0C0  lGrantWMDs(struct lua_State *))
    static int lGrantWMDs(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGrantWMDs@IPlayer@Lua@GameCore@@KAHPEAUlua_State@@@Z", 0x6ee0c0 };
        return f(a0);
    }

    // 0x6EE160  lGrantYield(struct lua_State *))
    static int lGrantYield(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGrantYield@IPlayer@Lua@GameCore@@KAHPEAUlua_State@@@Z", 0x6ee160 };
        return f(a0);
    }

    // 0x6EE200  lIsAlive(struct lua_State *))
    static int lIsAlive(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lIsAlive@IPlayer@Lua@GameCore@@KAHPEAUlua_State@@@Z", 0x6ee200 };
        return f(a0);
    }

    // 0x6EE250  lIsBarbarian(struct lua_State *))
    static int lIsBarbarian(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lIsBarbarian@IPlayer@Lua@GameCore@@KAHPEAUlua_State@@@Z", 0x6ee250 };
        return f(a0);
    }

    // 0x6EE2A0  lIsHuman(struct lua_State *))
    static int lIsHuman(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lIsHuman@IPlayer@Lua@GameCore@@KAHPEAUlua_State@@@Z", 0x6ee2a0 };
        return f(a0);
    }

    // 0x6EE2F0  lIsInitialized(struct lua_State *))
    static int lIsInitialized(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lIsInitialized@IPlayer@Lua@GameCore@@KAHPEAUlua_State@@@Z", 0x6ee2f0 };
        return f(a0);
    }

    // 0x6EE340  lIsMajor(struct lua_State *))
    static int lIsMajor(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lIsMajor@IPlayer@Lua@GameCore@@KAHPEAUlua_State@@@Z", 0x6ee340 };
        return f(a0);
    }

    // 0x6EE390  lIsTurnActive(struct lua_State *))
    static int lIsTurnActive(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lIsTurnActive@IPlayer@Lua@GameCore@@KAHPEAUlua_State@@@Z", 0x6ee390 };
        return f(a0);
    }

    // 0x6EE3E0  lIsTurnActiveComplete(struct lua_State *))
    static int lIsTurnActiveComplete(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lIsTurnActiveComplete@IPlayer@Lua@GameCore@@KAHPEAUlua_State@@@Z", 0x6ee3e0 };
        return f(a0);
    }

    // 0x6EE430  lSetProperty(struct lua_State *))
    static int lSetProperty(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lSetProperty@IPlayer@Lua@GameCore@@KAHPEAUlua_State@@@Z", 0x6ee430 };
        return f(a0);
    }

    // 0x6EE4E0  lSetScoringScenario1(struct lua_State *))
    static int lSetScoringScenario1(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lSetScoringScenario1@IPlayer@Lua@GameCore@@KAHPEAUlua_State@@@Z", 0x6ee4e0 };
        return f(a0);
    }

    // 0x6EE540  lSetScoringScenario2(struct lua_State *))
    static int lSetScoringScenario2(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lSetScoringScenario2@IPlayer@Lua@GameCore@@KAHPEAUlua_State@@@Z", 0x6ee540 };
        return f(a0);
    }

    // 0x6EE5A0  lSetScoringScenario3(struct lua_State *))
    static int lSetScoringScenario3(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lSetScoringScenario3@IPlayer@Lua@GameCore@@KAHPEAUlua_State@@@Z", 0x6ee5a0 };
        return f(a0);
    }

    // 0x6EE600  lSetStartingPlot(struct lua_State *))
    static int lSetStartingPlot(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lSetStartingPlot@IPlayer@Lua@GameCore@@KAHPEAUlua_State@@@Z", 0x6ee600 };
        return f(a0);
    }

    // 0x6EE660  lWasEverAlive(struct lua_State *))
    static int lWasEverAlive(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lWasEverAlive@IPlayer@Lua@GameCore@@KAHPEAUlua_State@@@Z", 0x6ee660 };
        return f(a0);
    }

    // 0x6EE6B0  pRegister(struct lua_State *))
    static int pRegister(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?pRegister@IPlayer@Lua@GameCore@@KAHPEAUlua_State@@@Z", 0x6ee6b0 };
        return f(a0);
    }
};

}  // namespace Lua
}  // namespace GameCore

