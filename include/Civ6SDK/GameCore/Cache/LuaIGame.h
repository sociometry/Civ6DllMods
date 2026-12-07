#pragma once
// ============================================================================
// Civ6SDK/GameCore/Cache/LuaIGame.h
//
// GameCore::Cache::Lua::IGame —— 游戏全局数据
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

class IGame {
public:
    // 0x69A1C0  [static]  Register(struct lua_State *)
    static void Register(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(lua_State*)> f{
            "?Register@IGame@Lua@Cache@GameCore@@SAXPEAUlua_State@@@Z", 0x69a200 };
        f(a0);
    }

    // 0x69A290  RegisterMembers(struct lua_State *)
    void RegisterMembers(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Cache::Lua::IGame*, lua_State*)> f{
            "?RegisterMembers@IGame@Lua@Cache@GameCore@@UEAAXPEAUlua_State@@@Z", 0x69a290 };
        f(this, a0);
    }

    // 0x69AB80  [static]  lGenerateUnitName(struct lua_State *)
    static int lGenerateUnitName(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGenerateUnitName@IGame@Lua@Cache@GameCore@@KAHPEAUlua_State@@@Z", 0x69abc0 };
        return f(a0);
    }

    // 0x69ADB0  [static]  lGetActivePlayerCount(struct lua_State *)
    static int lGetActivePlayerCount(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGetActivePlayerCount@IGame@Lua@Cache@GameCore@@KAHPEAUlua_State@@@Z", 0x69adf0 };
        return f(a0);
    }

    // 0x69ADF0  [static]  lGetArtifactAtPlot(struct lua_State *)
    static int lGetArtifactAtPlot(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGetArtifactAtPlot@IGame@Lua@Cache@GameCore@@KAHPEAUlua_State@@@Z", 0x69ae30 };
        return f(a0);
    }

    // 0x69AE50  [static]  lGetArtifactByIndex(struct lua_State *)
    static int lGetArtifactByIndex(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGetArtifactByIndex@IGame@Lua@Cache@GameCore@@KAHPEAUlua_State@@@Z", 0x69ae90 };
        return f(a0);
    }

    // 0x69AE90  [static]  lGetBarbarianManager(struct lua_State *)
    static int lGetBarbarianManager(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGetBarbarianManager@IGame@Lua@Cache@GameCore@@KAHPEAUlua_State@@@Z", 0x69aed0 };
        return f(a0);
    }

    // 0x69AED0  [static]  lGetComponentID(struct lua_State *)
    static int lGetComponentID(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGetComponentID@IGame@Lua@Cache@GameCore@@KAHPEAUlua_State@@@Z", 0x69af10 };
        return f(a0);
    }

    // 0x69AF10  [static]  lGetCulture(struct lua_State *)
    static int lGetCulture(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGetCulture@IGame@Lua@Cache@GameCore@@KAHPEAUlua_State@@@Z", 0x69af50 };
        return f(a0);
    }

    // 0x69AF50  [static]  lGetCurrentGameTurn(struct lua_State *)
    static int lGetCurrentGameTurn(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGetCurrentGameTurn@IGame@Lua@Cache@GameCore@@KAHPEAUlua_State@@@Z", 0x69af90 };
        return f(a0);
    }

    // 0x69AF90  [static]  lGetCurrentTurnPhase(struct lua_State *)
    static int lGetCurrentTurnPhase(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGetCurrentTurnPhase@IGame@Lua@Cache@GameCore@@KAHPEAUlua_State@@@Z", 0x69afd0 };
        return f(a0);
    }

    // 0x69B070  [static]  lGetCurrentTurnSegmentName(struct lua_State *)
    static int lGetCurrentTurnSegmentName(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGetCurrentTurnSegmentName@IGame@Lua@Cache@GameCore@@KAHPEAUlua_State@@@Z", 0x69b0b0 };
        return f(a0);
    }

    // 0x69AFD0  [static]  lGetCurrentTurnPhaseSound(struct lua_State *)
    static int lGetCurrentTurnPhaseSound(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGetCurrentTurnPhaseSound@IGame@Lua@Cache@GameCore@@KAHPEAUlua_State@@@Z", 0x69b010 };
        return f(a0);
    }

    // 0x69B030  [static]  lGetCurrentTurnSegment(struct lua_State *)
    static int lGetCurrentTurnSegment(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGetCurrentTurnSegment@IGame@Lua@Cache@GameCore@@KAHPEAUlua_State@@@Z", 0x69b070 };
        return f(a0);
    }

    // 0x69B0D0  [static]  lGetDefeatRequirements(struct lua_State *)
    static int lGetDefeatRequirements(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGetDefeatRequirements@IGame@Lua@Cache@GameCore@@KAHPEAUlua_State@@@Z", 0x69b110 };
        return f(a0);
    }

    // 0x69B220  [static]  lGetEconomicManager(struct lua_State *)
    static int lGetEconomicManager(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGetEconomicManager@IGame@Lua@Cache@GameCore@@KAHPEAUlua_State@@@Z", 0x69b260 };
        return f(a0);
    }

    // 0x69B260  [static]  lGetFalloutManager(struct lua_State *)
    static int lGetFalloutManager(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGetFalloutManager@IGame@Lua@Cache@GameCore@@KAHPEAUlua_State@@@Z", 0x69b2a0 };
        return f(a0);
    }

    // 0x69B2A0  [static]  lGetGameDiplomacy(struct lua_State *)
    static int lGetGameDiplomacy(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGetGameDiplomacy@IGame@Lua@Cache@GameCore@@KAHPEAUlua_State@@@Z", 0x69b2e0 };
        return f(a0);
    }

    // 0x69B2E0  [static]  lGetGameEndTurn(struct lua_State *)
    static int lGetGameEndTurn(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGetGameEndTurn@IGame@Lua@Cache@GameCore@@KAHPEAUlua_State@@@Z", 0x69b320 };
        return f(a0);
    }

    // 0x69B320  [static]  lGetGossipManager(struct lua_State *)
    static int lGetGossipManager(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGetGossipManager@IGame@Lua@Cache@GameCore@@KAHPEAUlua_State@@@Z", 0x69b360 };
        return f(a0);
    }

    // 0x69B360  [static]  lGetGreatPeople(struct lua_State *)
    static int lGetGreatPeople(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGetGreatPeople@IGame@Lua@Cache@GameCore@@KAHPEAUlua_State@@@Z", 0x69b3a0 };
        return f(a0);
    }

    // 0x69B3A0  [static]  lGetGreatWorkDataFromIndex(struct lua_State *)
    static int lGetGreatWorkDataFromIndex(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGetGreatWorkDataFromIndex@IGame@Lua@Cache@GameCore@@KAHPEAUlua_State@@@Z", 0x69b3e0 };
        return f(a0);
    }

    // 0x69B650  [static]  lGetGreatWorkPlayer(struct lua_State *)
    static int lGetGreatWorkPlayer(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGetGreatWorkPlayer@IGame@Lua@Cache@GameCore@@KAHPEAUlua_State@@@Z", 0x69b690 };
        return f(a0);
    }

    // 0x69B710  [static]  lGetGreatWorkType(struct lua_State *)
    static int lGetGreatWorkType(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGetGreatWorkType@IGame@Lua@Cache@GameCore@@KAHPEAUlua_State@@@Z", 0x69b750 };
        return f(a0);
    }

    // 0x69B7D0  [static]  lGetGreatWorkTypeFromIndex(struct lua_State *)
    static int lGetGreatWorkTypeFromIndex(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGetGreatWorkTypeFromIndex@IGame@Lua@Cache@GameCore@@KAHPEAUlua_State@@@Z", 0x69b810 };
        return f(a0);
    }

    // 0x69B830  [static]  lGetHeroesManager(struct lua_State *)
    static int lGetHeroesManager(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGetHeroesManager@IGame@Lua@Cache@GameCore@@KAHPEAUlua_State@@@Z", 0x69b870 };
        return f(a0);
    }

    // 0x69B870  [static]  lGetLocalObserver(struct lua_State *)
    static int lGetLocalObserver(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGetLocalObserver@IGame@Lua@Cache@GameCore@@KAHPEAUlua_State@@@Z", 0x69b8b0 };
        return f(a0);
    }

    // 0x69B8B0  [static]  lGetLocalPlayer(struct lua_State *)
    static int lGetLocalPlayer(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGetLocalPlayer@IGame@Lua@Cache@GameCore@@KAHPEAUlua_State@@@Z", 0x69b8f0 };
        return f(a0);
    }

    // 0x69B8F0  [static]  lGetMaxGameTurns(struct lua_State *)
    static int lGetMaxGameTurns(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGetMaxGameTurns@IGame@Lua@Cache@GameCore@@KAHPEAUlua_State@@@Z", 0x69b930 };
        return f(a0);
    }

    // 0x69B930  [static]  lGetNationalParks(struct lua_State *)
    static int lGetNationalParks(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGetNationalParks@IGame@Lua@Cache@GameCore@@KAHPEAUlua_State@@@Z", 0x69b970 };
        return f(a0);
    }

    // 0x69B970  [static]  lGetPhaseName(struct lua_State *)
    static int lGetPhaseName(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGetPhaseName@IGame@Lua@Cache@GameCore@@KAHPEAUlua_State@@@Z", 0x69b9b0 };
        return f(a0);
    }

    // 0x69B9C0  [static]  lGetPhaseSound(struct lua_State *)
    static int lGetPhaseSound(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGetPhaseSound@IGame@Lua@Cache@GameCore@@KAHPEAUlua_State@@@Z", 0x69ba00 };
        return f(a0);
    }

    // 0x69BA10  [static]  lGetPlayers(struct lua_State *)
    static int lGetPlayers(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGetPlayers@IGame@Lua@Cache@GameCore@@KAHPEAUlua_State@@@Z", 0x69ba50 };
        return f(a0);
    }

    // 0x69C010  [static]  lGetProperties(struct lua_State *)
    static int lGetProperties(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGetProperties@IGame@Lua@Cache@GameCore@@KAHPEAUlua_State@@@Z", 0x69c050 };
        return f(a0);
    }

    // 0x69C050  [static]  lGetProperty(struct lua_State *)
    static int lGetProperty(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGetProperty@IGame@Lua@Cache@GameCore@@KAHPEAUlua_State@@@Z", 0x69c090 };
        return f(a0);
    }

    // 0x69C130  [static]  lGetQuestsManager(struct lua_State *)
    static int lGetQuestsManager(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGetQuestsManager@IGame@Lua@Cache@GameCore@@KAHPEAUlua_State@@@Z", 0x69c170 };
        return f(a0);
    }

    // 0x69C170  [static]  lGetReligion(struct lua_State *)
    static int lGetReligion(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGetReligion@IGame@Lua@Cache@GameCore@@KAHPEAUlua_State@@@Z", 0x69c1b0 };
        return f(a0);
    }

    // 0x69C1B0  [static]  lGetTechs(struct lua_State *)
    static int lGetTechs(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGetTechs@IGame@Lua@Cache@GameCore@@KAHPEAUlua_State@@@Z", 0x69c1f0 };
        return f(a0);
    }

    // 0x69C1F0  [static]  lGetTradeManager(struct lua_State *)
    static int lGetTradeManager(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGetTradeManager@IGame@Lua@Cache@GameCore@@KAHPEAUlua_State@@@Z", 0x69c230 };
        return f(a0);
    }

    // 0x69C230  [static]  lGetUnitNamePrefix(struct lua_State *)
    static int lGetUnitNamePrefix(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGetUnitNamePrefix@IGame@Lua@Cache@GameCore@@KAHPEAUlua_State@@@Z", 0x69c270 };
        return f(a0);
    }

    // 0x69C2F0  [static]  lGetUnitNameSuffix(struct lua_State *)
    static int lGetUnitNameSuffix(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGetUnitNameSuffix@IGame@Lua@Cache@GameCore@@KAHPEAUlua_State@@@Z", 0x69c330 };
        return f(a0);
    }

    // 0x69C3B0  [static]  lGetUnits(struct lua_State *)
    static int lGetUnits(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGetUnits@IGame@Lua@Cache@GameCore@@KAHPEAUlua_State@@@Z", 0x69c3f0 };
        return f(a0);
    }

    // 0x69C900  [static]  lGetVictoryProgressForTeam(struct lua_State *)
    static int lGetVictoryProgressForTeam(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGetVictoryProgressForTeam@IGame@Lua@Cache@GameCore@@KAHPEAUlua_State@@@Z", 0x69c940 };
        return f(a0);
    }

    // 0x69CA50  [static]  lGetVictoryRequirements(struct lua_State *)
    static int lGetVictoryRequirements(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGetVictoryRequirements@IGame@Lua@Cache@GameCore@@KAHPEAUlua_State@@@Z", 0x69ca90 };
        return f(a0);
    }

    // 0x69CBA0  [static]  lGetWinningTeam(struct lua_State *)
    static int lGetWinningTeam(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGetWinningTeam@IGame@Lua@Cache@GameCore@@KAHPEAUlua_State@@@Z", 0x69cbe0 };
        return f(a0);
    }

    // 0x69CC60  [static]  lIsAllowStrategicCommands(struct lua_State *)
    static int lIsAllowStrategicCommands(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lIsAllowStrategicCommands@IGame@Lua@Cache@GameCore@@KAHPEAUlua_State@@@Z", 0x69cca0 };
        return f(a0);
    }

    // 0x69CCC0  [static]  lIsAllowTacticalCommands(struct lua_State *)
    static int lIsAllowTacticalCommands(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lIsAllowTacticalCommands@IGame@Lua@Cache@GameCore@@KAHPEAUlua_State@@@Z", 0x69cd00 };
        return f(a0);
    }

    // 0x69CD20  [static]  lIsDefeatEnabled(struct lua_State *)
    static int lIsDefeatEnabled(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lIsDefeatEnabled@IGame@Lua@Cache@GameCore@@KAHPEAUlua_State@@@Z", 0x69cd60 };
        return f(a0);
    }

    // 0x69CDE0  [static]  lIsVictoryEnabled(struct lua_State *)
    static int lIsVictoryEnabled(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lIsVictoryEnabled@IGame@Lua@Cache@GameCore@@KAHPEAUlua_State@@@Z", 0x69ce20 };
        return f(a0);
    }

    // 0x69CEA0  [static]  lObserverCanSeePlayer(struct lua_State *)
    static int lObserverCanSeePlayer(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lObserverCanSeePlayer@IGame@Lua@Cache@GameCore@@KAHPEAUlua_State@@@Z", 0x69cee0 };
        return f(a0);
    }
};

}  // namespace Lua
}  // namespace Cache
}  // namespace GameCore
