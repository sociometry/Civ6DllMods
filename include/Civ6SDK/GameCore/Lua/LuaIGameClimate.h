#pragma once
// ============================================================================
// Civ6SDK/GameCore/Lua/LuaIGameClimate.h
//
// GameCore::Lua::IGameClimate —— Lua 气候 API —— 51/51 全覆盖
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
class IGameClimate {
public:
    // 0x5B62B0  RegisterMembers(struct lua_State *))
    static void RegisterMembers(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(lua_State*)> f{
            "?RegisterMembers@IGameClimate@Lua@GameCore@@SAXPEAUlua_State@@@Z", 0x5b62b0 };
        f(a0);
    }

    // 0x5B6C10  lGetActiveDroughtAtPlot(struct lua_State *))
    static int lGetActiveDroughtAtPlot(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGetActiveDroughtAtPlot@IGameClimate@Lua@GameCore@@KAHPEAUlua_State@@@Z", 0x5b6c10 };
        return f(a0);
    }

    // 0x5B6CC0  lGetActiveDroughtByIndex(struct lua_State *))
    static int lGetActiveDroughtByIndex(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGetActiveDroughtByIndex@IGameClimate@Lua@GameCore@@KAHPEAUlua_State@@@Z", 0x5b6cc0 };
        return f(a0);
    }

    // 0x5B6D60  lGetActiveDroughtIDAtPlot(struct lua_State *))
    static int lGetActiveDroughtIDAtPlot(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGetActiveDroughtIDAtPlot@IGameClimate@Lua@GameCore@@KAHPEAUlua_State@@@Z", 0x5b6d60 };
        return f(a0);
    }

    // 0x5B6E30  lGetActiveDroughtPlotsByIndex(struct lua_State *))
    static int lGetActiveDroughtPlotsByIndex(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGetActiveDroughtPlotsByIndex@IGameClimate@Lua@GameCore@@KAHPEAUlua_State@@@Z", 0x5b6e30 };
        return f(a0);
    }

    // 0x5B6FE0  lGetActiveDroughtTypeAtPlot(struct lua_State *))
    static int lGetActiveDroughtTypeAtPlot(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGetActiveDroughtTypeAtPlot@IGameClimate@Lua@GameCore@@KAHPEAUlua_State@@@Z", 0x5b6fe0 };
        return f(a0);
    }

    // 0x5B70C0  lGetActiveStormAtPlot(struct lua_State *))
    static int lGetActiveStormAtPlot(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGetActiveStormAtPlot@IGameClimate@Lua@GameCore@@KAHPEAUlua_State@@@Z", 0x5b70c0 };
        return f(a0);
    }

    // 0x5B7170  lGetActiveStormByIndex(struct lua_State *))
    static int lGetActiveStormByIndex(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGetActiveStormByIndex@IGameClimate@Lua@GameCore@@KAHPEAUlua_State@@@Z", 0x5b7170 };
        return f(a0);
    }

    // 0x5B7210  lGetActiveStormIDAtPlot(struct lua_State *))
    static int lGetActiveStormIDAtPlot(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGetActiveStormIDAtPlot@IGameClimate@Lua@GameCore@@KAHPEAUlua_State@@@Z", 0x5b7210 };
        return f(a0);
    }

    // 0x5B72E0  lGetActiveStormPlotsByIndex(struct lua_State *))
    static int lGetActiveStormPlotsByIndex(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGetActiveStormPlotsByIndex@IGameClimate@Lua@GameCore@@KAHPEAUlua_State@@@Z", 0x5b72e0 };
        return f(a0);
    }

    // 0x5B7480  lGetActiveStormTypeAtPlot(struct lua_State *))
    static int lGetActiveStormTypeAtPlot(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGetActiveStormTypeAtPlot@IGameClimate@Lua@GameCore@@KAHPEAUlua_State@@@Z", 0x5b7480 };
        return f(a0);
    }

    // 0x5B7560  lGetCO2FootprintModifier(struct lua_State *))
    static int lGetCO2FootprintModifier(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGetCO2FootprintModifier@IGameClimate@Lua@GameCore@@KAHPEAUlua_State@@@Z", 0x5b7560 };
        return f(a0);
    }

    // 0x5B75E0  lGetClimateChangeForLastSeaLevelEvent(struct lua_State *))
    static int lGetClimateChangeForLastSeaLevelEvent(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGetClimateChangeForLastSeaLevelEvent@IGameClimate@Lua@GameCore@@KAHPEAUlua_State@@@Z", 0x5b75e0 };
        return f(a0);
    }

    // 0x5B7660  lGetClimateChangeFromRealism(struct lua_State *))
    static int lGetClimateChangeFromRealism(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGetClimateChangeFromRealism@IGameClimate@Lua@GameCore@@KAHPEAUlua_State@@@Z", 0x5b7660 };
        return f(a0);
    }

    // 0x5B76D0  lGetClimateChangeFromTemperature(struct lua_State *))
    static int lGetClimateChangeFromTemperature(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGetClimateChangeFromTemperature@IGameClimate@Lua@GameCore@@KAHPEAUlua_State@@@Z", 0x5b76d0 };
        return f(a0);
    }

    // 0x5B7740  lGetClimateChangeLevel(struct lua_State *))
    static int lGetClimateChangeLevel(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGetClimateChangeLevel@IGameClimate@Lua@GameCore@@KAHPEAUlua_State@@@Z", 0x5b7740 };
        return f(a0);
    }

    // 0x5B77B0  lGetCurrentAverageTemperature(struct lua_State *))
    static int lGetCurrentAverageTemperature(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGetCurrentAverageTemperature@IGameClimate@Lua@GameCore@@KAHPEAUlua_State@@@Z", 0x5b77b0 };
        return f(a0);
    }

    // 0x5B7850  lGetDeforestationType(struct lua_State *))
    static int lGetDeforestationType(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGetDeforestationType@IGameClimate@Lua@GameCore@@KAHPEAUlua_State@@@Z", 0x5b7850 };
        return f(a0);
    }

    // 0x5B78D0  lGetDroughtByID(struct lua_State *))
    static int lGetDroughtByID(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGetDroughtByID@IGameClimate@Lua@GameCore@@KAHPEAUlua_State@@@Z", 0x5b78d0 };
        return f(a0);
    }

    // 0x5B7990  lGetDroughtClimateIncreasedChance(struct lua_State *))
    static int lGetDroughtClimateIncreasedChance(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGetDroughtClimateIncreasedChance@IGameClimate@Lua@GameCore@@KAHPEAUlua_State@@@Z", 0x5b7990 };
        return f(a0);
    }

    // 0x5B79E0  lGetDroughtPercentChance(struct lua_State *))
    static int lGetDroughtPercentChance(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGetDroughtPercentChance@IGameClimate@Lua@GameCore@@KAHPEAUlua_State@@@Z", 0x5b79e0 };
        return f(a0);
    }

    // 0x5B7A30  lGetDroughtPlotsByID(struct lua_State *))
    static int lGetDroughtPlotsByID(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGetDroughtPlotsByID@IGameClimate@Lua@GameCore@@KAHPEAUlua_State@@@Z", 0x5b7a30 };
        return f(a0);
    }

    // 0x5B7BF0  lGetDroughtTurnsAtPlot(struct lua_State *))
    static int lGetDroughtTurnsAtPlot(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGetDroughtTurnsAtPlot@IGameClimate@Lua@GameCore@@KAHPEAUlua_State@@@Z", 0x5b7bf0 };
        return f(a0);
    }

    // 0x5B7CC0  lGetEruptionClimateIncreasedChance(struct lua_State *))
    static int lGetEruptionClimateIncreasedChance(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGetEruptionClimateIncreasedChance@IGameClimate@Lua@GameCore@@KAHPEAUlua_State@@@Z", 0x5b7cc0 };
        return f(a0);
    }

    // 0x5B7D10  lGetEruptionPercentChance(struct lua_State *))
    static int lGetEruptionPercentChance(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGetEruptionPercentChance@IGameClimate@Lua@GameCore@@KAHPEAUlua_State@@@Z", 0x5b7d10 };
        return f(a0);
    }

    // 0x5B7D60  lGetFireClimateIncreasedChance(struct lua_State *))
    static int lGetFireClimateIncreasedChance(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGetFireClimateIncreasedChance@IGameClimate@Lua@GameCore@@KAHPEAUlua_State@@@Z", 0x5b7d60 };
        return f(a0);
    }

    // 0x5B7DB0  lGetFirePercentChance(struct lua_State *))
    static int lGetFirePercentChance(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGetFirePercentChance@IGameClimate@Lua@GameCore@@KAHPEAUlua_State@@@Z", 0x5b7db0 };
        return f(a0);
    }

    // 0x5B7E00  lGetFloodClimateIncreasedChance(struct lua_State *))
    static int lGetFloodClimateIncreasedChance(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGetFloodClimateIncreasedChance@IGameClimate@Lua@GameCore@@KAHPEAUlua_State@@@Z", 0x5b7e00 };
        return f(a0);
    }

    // 0x5B7E50  lGetFloodPercentChance(struct lua_State *))
    static int lGetFloodPercentChance(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGetFloodPercentChance@IGameClimate@Lua@GameCore@@KAHPEAUlua_State@@@Z", 0x5b7e50 };
        return f(a0);
    }

    // 0x5B7EA0  lGetLocationsForPossibleTriggerableEvents(struct lua_State *))
    static int lGetLocationsForPossibleTriggerableEvents(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGetLocationsForPossibleTriggerableEvents@IGameClimate@Lua@GameCore@@KAHPEAUlua_State@@@Z", 0x5b7ea0 };
        return f(a0);
    }

    // 0x5B7F90  lGetNextIceLossTurns(struct lua_State *))
    static int lGetNextIceLossTurns(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGetNextIceLossTurns@IGameClimate@Lua@GameCore@@KAHPEAUlua_State@@@Z", 0x5b7f90 };
        return f(a0);
    }

    // 0x5B8010  lGetNextSeaLevelRiseTurns(struct lua_State *))
    static int lGetNextSeaLevelRiseTurns(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGetNextSeaLevelRiseTurns@IGameClimate@Lua@GameCore@@KAHPEAUlua_State@@@Z", 0x5b8010 };
        return f(a0);
    }

    // 0x5B8090  lGetNumActiveDroughts(struct lua_State *))
    static int lGetNumActiveDroughts(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGetNumActiveDroughts@IGameClimate@Lua@GameCore@@KAHPEAUlua_State@@@Z", 0x5b8090 };
        return f(a0);
    }

    // 0x5B8110  lGetNumActiveStorms(struct lua_State *))
    static int lGetNumActiveStorms(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGetNumActiveStorms@IGameClimate@Lua@GameCore@@KAHPEAUlua_State@@@Z", 0x5b8110 };
        return f(a0);
    }

    // 0x5B8190  lGetNumStorms(struct lua_State *))
    static int lGetNumStorms(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGetNumStorms@IGameClimate@Lua@GameCore@@KAHPEAUlua_State@@@Z", 0x5b8190 };
        return f(a0);
    }

    // 0x5B8210  lGetOneOffByID(struct lua_State *))
    static int lGetOneOffByID(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGetOneOffByID@IGameClimate@Lua@GameCore@@KAHPEAUlua_State@@@Z", 0x5b8210 };
        return f(a0);
    }

    // 0x5B82D0  lGetOneOffPlotsByID(struct lua_State *))
    static int lGetOneOffPlotsByID(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGetOneOffPlotsByID@IGameClimate@Lua@GameCore@@KAHPEAUlua_State@@@Z", 0x5b82d0 };
        return f(a0);
    }

    // 0x5B8490  lGetPlayerCO2Footprint(struct lua_State *))
    static int lGetPlayerCO2Footprint(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGetPlayerCO2Footprint@IGameClimate@Lua@GameCore@@KAHPEAUlua_State@@@Z", 0x5b8490 };
        return f(a0);
    }

    // 0x5B8570  lGetPlayerRawResourceConsumption(struct lua_State *))
    static int lGetPlayerRawResourceConsumption(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGetPlayerRawResourceConsumption@IGameClimate@Lua@GameCore@@KAHPEAUlua_State@@@Z", 0x5b8570 };
        return f(a0);
    }

    // 0x5B8660  lGetPlayerResourceCO2Footprint(struct lua_State *))
    static int lGetPlayerResourceCO2Footprint(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGetPlayerResourceCO2Footprint@IGameClimate@Lua@GameCore@@KAHPEAUlua_State@@@Z", 0x5b8660 };
        return f(a0);
    }

    // 0x5B8750  lGetPlayerResourceConsumption(struct lua_State *))
    static int lGetPlayerResourceConsumption(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGetPlayerResourceConsumption@IGameClimate@Lua@GameCore@@KAHPEAUlua_State@@@Z", 0x5b8750 };
        return f(a0);
    }

    // 0x5B8840  lGetSeverityForLastSeaLevelEvent(struct lua_State *))
    static int lGetSeverityForLastSeaLevelEvent(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGetSeverityForLastSeaLevelEvent@IGameClimate@Lua@GameCore@@KAHPEAUlua_State@@@Z", 0x5b8840 };
        return f(a0);
    }

    // 0x5B88C0  lGetStormByID(struct lua_State *))
    static int lGetStormByID(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGetStormByID@IGameClimate@Lua@GameCore@@KAHPEAUlua_State@@@Z", 0x5b88c0 };
        return f(a0);
    }

    // 0x5B8980  lGetStormClimateIncreasedChance(struct lua_State *))
    static int lGetStormClimateIncreasedChance(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGetStormClimateIncreasedChance@IGameClimate@Lua@GameCore@@KAHPEAUlua_State@@@Z", 0x5b8980 };
        return f(a0);
    }

    // 0x5B89D0  lGetStormPercentChance(struct lua_State *))
    static int lGetStormPercentChance(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGetStormPercentChance@IGameClimate@Lua@GameCore@@KAHPEAUlua_State@@@Z", 0x5b89d0 };
        return f(a0);
    }

    // 0x5B8A20  lGetStormPlotsByID(struct lua_State *))
    static int lGetStormPlotsByID(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGetStormPlotsByID@IGameClimate@Lua@GameCore@@KAHPEAUlua_State@@@Z", 0x5b8a20 };
        return f(a0);
    }

    // 0x5B8BE0  lGetTemperatureChange(struct lua_State *))
    static int lGetTemperatureChange(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGetTemperatureChange@IGameClimate@Lua@GameCore@@KAHPEAUlua_State@@@Z", 0x5b8be0 };
        return f(a0);
    }

    // 0x5B8C60  lGetTilesFlooded(struct lua_State *))
    static int lGetTilesFlooded(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGetTilesFlooded@IGameClimate@Lua@GameCore@@KAHPEAUlua_State@@@Z", 0x5b8c60 };
        return f(a0);
    }

    // 0x5B8CE0  lGetTilesSubmerged(struct lua_State *))
    static int lGetTilesSubmerged(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGetTilesSubmerged@IGameClimate@Lua@GameCore@@KAHPEAUlua_State@@@Z", 0x5b8ce0 };
        return f(a0);
    }

    // 0x5B8D60  lGetTotalCO2Footprint(struct lua_State *))
    static int lGetTotalCO2Footprint(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGetTotalCO2Footprint@IGameClimate@Lua@GameCore@@KAHPEAUlua_State@@@Z", 0x5b8d60 };
        return f(a0);
    }

    // 0x5B8DE0  lIsStormRevealed(struct lua_State *))
    static int lIsStormRevealed(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lIsStormRevealed@IGameClimate@Lua@GameCore@@KAHPEAUlua_State@@@Z", 0x5b8de0 };
        return f(a0);
    }
};

}  // namespace Lua
}  // namespace GameCore

