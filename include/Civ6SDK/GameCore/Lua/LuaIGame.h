#pragma once
// ============================================================================
// Civ6SDK/GameCore/Lua/LuaIGame.h
//
// GameCore::Lua::IGame —— Lua Game 对象 —— 40/43 = 93%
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
class IGame {
public:
    // 0x6D5C30  Register(struct lua_State *))
    static void Register(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(lua_State*)> f{
            "?Register@IGame@Lua@GameCore@@SAXPEAUlua_State@@@Z", 0x6d5c30 };
        f(a0);
    }

    // 0x6D5CC0  RegisterMembers(struct lua_State *))
    void RegisterMembers(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Lua::IGame*, lua_State*)> f{
            "?RegisterMembers@IGame@Lua@GameCore@@UEAAXPEAUlua_State@@@Z", 0x6d5cc0 };
        f(this, a0);
    }

    // 0x6D64A0  lAddWorldViewText(struct lua_State *))
    static int lAddWorldViewText(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lAddWorldViewText@IGame@Lua@GameCore@@KAHPEAUlua_State@@@Z", 0x6d64a0 };
        return f(a0);
    }

    // 0x6D6B30  lGetBarbarianManager(struct lua_State *))
    static int lGetBarbarianManager(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGetBarbarianManager@IGame@Lua@GameCore@@KAHPEAUlua_State@@@Z", 0x6d6b30 };
        return f(a0);
    }

    // 0x6D6B70  lGetComponentID(struct lua_State *))
    static int lGetComponentID(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGetComponentID@IGame@Lua@GameCore@@KAHPEAUlua_State@@@Z", 0x6d6b70 };
        return f(a0);
    }

    // 0x6D6BB0  lGetCurrentGameTurn(struct lua_State *))
    static int lGetCurrentGameTurn(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGetCurrentGameTurn@IGame@Lua@GameCore@@KAHPEAUlua_State@@@Z", 0x6d6bb0 };
        return f(a0);
    }

    // 0x6D6BF0  lGetCurrentTurnPhase(struct lua_State *))
    static int lGetCurrentTurnPhase(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGetCurrentTurnPhase@IGame@Lua@GameCore@@KAHPEAUlua_State@@@Z", 0x6d6bf0 };
        return f(a0);
    }

    // 0x6D6C70  lGetCurrentTurnPhaseName(struct lua_State *))
    static int lGetCurrentTurnPhaseName(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGetCurrentTurnPhaseName@IGame@Lua@GameCore@@KAHPEAUlua_State@@@Z", 0x6d6c70 };
        return f(a0);
    }

    // 0x6D6C30  lGetCurrentTurnSegment(struct lua_State *))
    static int lGetCurrentTurnSegment(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGetCurrentTurnSegment@IGame@Lua@GameCore@@KAHPEAUlua_State@@@Z", 0x6d6c30 };
        return f(a0);
    }

    // 0x6D6CD0  lGetDefeatRequirements(struct lua_State *))
    static int lGetDefeatRequirements(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGetDefeatRequirements@IGame@Lua@GameCore@@KAHPEAUlua_State@@@Z", 0x6d6cd0 };
        return f(a0);
    }

    // 0x6D6E30  lGetFalloutManager(struct lua_State *))
    static int lGetFalloutManager(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGetFalloutManager@IGame@Lua@GameCore@@KAHPEAUlua_State@@@Z", 0x6d6e30 };
        return f(a0);
    }

    // 0x6D6E70  lGetGameDiplomacy(struct lua_State *))
    static int lGetGameDiplomacy(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGetGameDiplomacy@IGame@Lua@GameCore@@KAHPEAUlua_State@@@Z", 0x6d6e70 };
        return f(a0);
    }

    // 0x6D6EB0  lGetGreatPeople(struct lua_State *))
    static int lGetGreatPeople(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGetGreatPeople@IGame@Lua@GameCore@@KAHPEAUlua_State@@@Z", 0x6d6eb0 };
        return f(a0);
    }

    // 0x6D6EF0  lGetHeroesManager(struct lua_State *))
    static int lGetHeroesManager(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGetHeroesManager@IGame@Lua@GameCore@@KAHPEAUlua_State@@@Z", 0x6d6ef0 };
        return f(a0);
    }

    // 0x6D6F30  lGetLocalObserver(struct lua_State *))
    static int lGetLocalObserver(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGetLocalObserver@IGame@Lua@GameCore@@KAHPEAUlua_State@@@Z", 0x6d6f30 };
        return f(a0);
    }

    // 0x6D6F70  lGetLocalPlayer(struct lua_State *))
    static int lGetLocalPlayer(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGetLocalPlayer@IGame@Lua@GameCore@@KAHPEAUlua_State@@@Z", 0x6d6f70 };
        return f(a0);
    }

    // 0x6D6FB0  lGetObjectFromComponentID(struct lua_State *))
    static int lGetObjectFromComponentID(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGetObjectFromComponentID@IGame@Lua@GameCore@@KAHPEAUlua_State@@@Z", 0x6d6fb0 };
        return f(a0);
    }

    // 0x6D7010  lGetPhaseName(struct lua_State *))
    static int lGetPhaseName(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGetPhaseName@IGame@Lua@GameCore@@KAHPEAUlua_State@@@Z", 0x6d7010 };
        return f(a0);
    }

    // 0x6D7060  lGetPlayers(struct lua_State *))
    static int lGetPlayers(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGetPlayers@IGame@Lua@GameCore@@KAHPEAUlua_State@@@Z", 0x6d7060 };
        return f(a0);
    }

    // 0x6D7680  lGetProperties(struct lua_State *))
    static int lGetProperties(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGetProperties@IGame@Lua@GameCore@@KAHPEAUlua_State@@@Z", 0x6d7680 };
        return f(a0);
    }

    // 0x6D76D0  lGetProperty(struct lua_State *))
    static int lGetProperty(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGetProperty@IGame@Lua@GameCore@@KAHPEAUlua_State@@@Z", 0x6d76d0 };
        return f(a0);
    }

    // 0x6D7710  lGetQuestsManager(struct lua_State *))
    static int lGetQuestsManager(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGetQuestsManager@IGame@Lua@GameCore@@KAHPEAUlua_State@@@Z", 0x6d7710 };
        return f(a0);
    }

    // 0x6D7750  lGetRandNum(struct lua_State *))
    static int lGetRandNum(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGetRandNum@IGame@Lua@GameCore@@KAHPEAUlua_State@@@Z", 0x6d7750 };
        return f(a0);
    }

    // 0x6D7830  lGetRandomSeed(struct lua_State *))
    static int lGetRandomSeed(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGetRandomSeed@IGame@Lua@GameCore@@KAHPEAUlua_State@@@Z", 0x6d7830 };
        return f(a0);
    }

    // 0x6D7870  lGetReligion(struct lua_State *))
    static int lGetReligion(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGetReligion@IGame@Lua@GameCore@@KAHPEAUlua_State@@@Z", 0x6d7870 };
        return f(a0);
    }

    // 0x6D78B0  lGetTradeManager(struct lua_State *))
    static int lGetTradeManager(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGetTradeManager@IGame@Lua@GameCore@@KAHPEAUlua_State@@@Z", 0x6d78b0 };
        return f(a0);
    }

    // 0x6D78F0  lGetVictoryProgressForTeam(struct lua_State *))
    static int lGetVictoryProgressForTeam(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGetVictoryProgressForTeam@IGame@Lua@GameCore@@KAHPEAUlua_State@@@Z", 0x6d78f0 };
        return f(a0);
    }

    // 0x6D7A30  lGetVictoryRequirements(struct lua_State *))
    static int lGetVictoryRequirements(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGetVictoryRequirements@IGame@Lua@GameCore@@KAHPEAUlua_State@@@Z", 0x6d7a30 };
        return f(a0);
    }

    // 0x6D7B90  lGetWinningTeam(struct lua_State *))
    static int lGetWinningTeam(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGetWinningTeam@IGame@Lua@GameCore@@KAHPEAUlua_State@@@Z", 0x6d7b90 };
        return f(a0);
    }

    // 0x6D7C50  lIsAllowStrategicCommands(struct lua_State *))
    static int lIsAllowStrategicCommands(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lIsAllowStrategicCommands@IGame@Lua@GameCore@@KAHPEAUlua_State@@@Z", 0x6d7c50 };
        return f(a0);
    }

    // 0x6D7CB0  lIsAllowTacticalCommands(struct lua_State *))
    static int lIsAllowTacticalCommands(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lIsAllowTacticalCommands@IGame@Lua@GameCore@@KAHPEAUlua_State@@@Z", 0x6d7cb0 };
        return f(a0);
    }

    // 0x6D7D10  lIsDefeatEnabled(struct lua_State *))
    static int lIsDefeatEnabled(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lIsDefeatEnabled@IGame@Lua@GameCore@@KAHPEAUlua_State@@@Z", 0x6d7d10 };
        return f(a0);
    }

    // 0x6D7DE0  lIsVictoryEnabled(struct lua_State *))
    static int lIsVictoryEnabled(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lIsVictoryEnabled@IGame@Lua@GameCore@@KAHPEAUlua_State@@@Z", 0x6d7de0 };
        return f(a0);
    }

    // 0x6D7EB0  lObserverCanSeePlayer(struct lua_State *))
    static int lObserverCanSeePlayer(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lObserverCanSeePlayer@IGame@Lua@GameCore@@KAHPEAUlua_State@@@Z", 0x6d7eb0 };
        return f(a0);
    }

    // 0x6D7F10  lRetirePlayer(struct lua_State *))
    static int lRetirePlayer(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lRetirePlayer@IGame@Lua@GameCore@@KAHPEAUlua_State@@@Z", 0x6d7f10 };
        return f(a0);
    }

    // 0x6D7F60  lSetCurrentGameTurn(struct lua_State *))
    static int lSetCurrentGameTurn(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lSetCurrentGameTurn@IGame@Lua@GameCore@@KAHPEAUlua_State@@@Z", 0x6d7f60 };
        return f(a0);
    }

    // 0x6D7F90  lSetProperty(struct lua_State *))
    static int lSetProperty(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lSetProperty@IGame@Lua@GameCore@@KAHPEAUlua_State@@@Z", 0x6d7f90 };
        return f(a0);
    }

    // 0x6D8000  lSetRandomSeed(struct lua_State *))
    static int lSetRandomSeed(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lSetRandomSeed@IGame@Lua@GameCore@@KAHPEAUlua_State@@@Z", 0x6d8000 };
        return f(a0);
    }

    // 0x6D8030  lSetWinningTeam(struct lua_State *))
    static int lSetWinningTeam(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lSetWinningTeam@IGame@Lua@GameCore@@KAHPEAUlua_State@@@Z", 0x6d8030 };
        return f(a0);
    }

    // 0x6D80E0  lUnlockAchievement(struct lua_State *))
    static int lUnlockAchievement(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lUnlockAchievement@IGame@Lua@GameCore@@KAHPEAUlua_State@@@Z", 0x6d80e0 };
        return f(a0);
    }
};

}  // namespace Lua
}  // namespace GameCore

