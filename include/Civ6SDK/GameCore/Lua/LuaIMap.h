#pragma once
// ============================================================================
// Civ6SDK/GameCore/Lua/LuaIMap.h
//
// GameCore::Lua::IMap —— Lua 地图对象 —— 31/31 全覆盖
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
class IMap {
public:
    // 0x016830  RegisterMembers(struct lua_State *))
    static void RegisterMembers(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(lua_State*)> f{
            "?RegisterMembers@IMap@Lua@GameCore@@SAXPEAUlua_State@@@Z", 0x016830 };
        f(a0);
    }

    // 0x017240  lFindSecondContinent(struct lua_State *))
    static int lFindSecondContinent(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lFindSecondContinent@IMap@Lua@GameCore@@KAHPEAUlua_State@@@Z", 0x017240 };
        return f(a0);
    }

    // 0x0172C0  lFindWater(struct lua_State *))
    static int lFindWater(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lFindWater@IMap@Lua@GameCore@@KAHPEAUlua_State@@@Z", 0x0172C0 };
        return f(a0);
    }

    // 0x017390  lGetAdjacentPlot(struct lua_State *))
    static int lGetAdjacentPlot(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGetAdjacentPlot@IMap@Lua@GameCore@@KAHPEAUlua_State@@@Z", 0x017390 };
        return f(a0);
    }

    // 0x017450  lGetAdjacentPlots(struct lua_State *))
    static int lGetAdjacentPlots(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGetAdjacentPlots@IMap@Lua@GameCore@@KAHPEAUlua_State@@@Z", 0x017450 };
        return f(a0);
    }

    // 0x0175C0  lGetContinentCoastalPlots(struct lua_State *))
    static int lGetContinentCoastalPlots(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGetContinentCoastalPlots@IMap@Lua@GameCore@@KAHPEAUlua_State@@@Z", 0x0175C0 };
        return f(a0);
    }

    // 0x017820  lGetContinentPlots(struct lua_State *))
    static int lGetContinentPlots(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGetContinentPlots@IMap@Lua@GameCore@@KAHPEAUlua_State@@@Z", 0x017820 };
        return f(a0);
    }

    // 0x017900  lGetContinentPlotsAppeal(struct lua_State *))
    static int lGetContinentPlotsAppeal(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGetContinentPlotsAppeal@IMap@Lua@GameCore@@KAHPEAUlua_State@@@Z", 0x017900 };
        return f(a0);
    }

    // 0x017B30  lGetContinentPlotsWaterAvailability(struct lua_State *))
    static int lGetContinentPlotsWaterAvailability(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGetContinentPlotsWaterAvailability@IMap@Lua@GameCore@@KAHPEAUlua_State@@@Z", 0x017B30 };
        return f(a0);
    }

    // 0x017D60  lGetContinentsInUse(struct lua_State *))
    static int lGetContinentsInUse(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGetContinentsInUse@IMap@Lua@GameCore@@KAHPEAUlua_State@@@Z", 0x017D60 };
        return f(a0);
    }

    // 0x017E10  lGetFeatureCount(struct lua_State *))
    static int lGetFeatureCount(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGetFeatureCount@IMap@Lua@GameCore@@KAHPEAUlua_State@@@Z", 0x017E10 };
        return f(a0);
    }

    // 0x017E70  lGetGridSize(struct lua_State *))
    static int lGetGridSize(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGetGridSize@IMap@Lua@GameCore@@KAHPEAUlua_State@@@Z", 0x017E70 };
        return f(a0);
    }

    // 0x017ED0  lGetLandPlotCount(struct lua_State *))
    static int lGetLandPlotCount(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGetLandPlotCount@IMap@Lua@GameCore@@KAHPEAUlua_State@@@Z", 0x017ED0 };
        return f(a0);
    }

    // 0x017F20  lGetLandResourceCount(struct lua_State *))
    static int lGetLandResourceCount(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGetLandResourceCount@IMap@Lua@GameCore@@KAHPEAUlua_State@@@Z", 0x017F20 };
        return f(a0);
    }

    // 0x017F80  lGetMapSize(struct lua_State *))
    static int lGetMapSize(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGetMapSize@IMap@Lua@GameCore@@KAHPEAUlua_State@@@Z", 0x017F80 };
        return f(a0);
    }

    // 0x017FC0  lGetMaxPlotDistance(struct lua_State *))
    static int lGetMaxPlotDistance(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGetMaxPlotDistance@IMap@Lua@GameCore@@KAHPEAUlua_State@@@Z", 0x017FC0 };
        return f(a0);
    }

    // 0x018000  lGetNeighborPlots(struct lua_State *))
    static int lGetNeighborPlots(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGetNeighborPlots@IMap@Lua@GameCore@@KAHPEAUlua_State@@@Z", 0x018000 };
        return f(a0);
    }

    // 0x018110  lGetPlot(struct lua_State *))
    static int lGetPlot(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGetPlot@IMap@Lua@GameCore@@KAHPEAUlua_State@@@Z", 0x018110 };
        return f(a0);
    }

    // 0x0181C0  lGetPlotByIndex(struct lua_State *))
    static int lGetPlotByIndex(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGetPlotByIndex@IMap@Lua@GameCore@@KAHPEAUlua_State@@@Z", 0x0181C0 };
        return f(a0);
    }

    // 0x018230  lGetPlotCount(struct lua_State *))
    static int lGetPlotCount(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGetPlotCount@IMap@Lua@GameCore@@KAHPEAUlua_State@@@Z", 0x018230 };
        return f(a0);
    }

    // 0x018270  lGetPlotDistance(struct lua_State *))
    static int lGetPlotDistance(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGetPlotDistance@IMap@Lua@GameCore@@KAHPEAUlua_State@@@Z", 0x018270 };
        return f(a0);
    }

    // 0x018430  lGetPlotIndex(struct lua_State *))
    static int lGetPlotIndex(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGetPlotIndex@IMap@Lua@GameCore@@KAHPEAUlua_State@@@Z", 0x018430 };
        return f(a0);
    }

    // 0x018490  lGetPlotLocation(struct lua_State *))
    static int lGetPlotLocation(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGetPlotLocation@IMap@Lua@GameCore@@KAHPEAUlua_State@@@Z", 0x018490 };
        return f(a0);
    }

    // 0x018520  lGetPlotXY(struct lua_State *))
    static int lGetPlotXY(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGetPlotXY@IMap@Lua@GameCore@@KAHPEAUlua_State@@@Z", 0x018520 };
        return f(a0);
    }

    // 0x018690  lGetPlotXYWithRangeCheck(struct lua_State *))
    static int lGetPlotXYWithRangeCheck(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGetPlotXYWithRangeCheck@IMap@Lua@GameCore@@KAHPEAUlua_State@@@Z", 0x018690 };
        return f(a0);
    }

    // 0x0187C0  lGetResourceCount(struct lua_State *))
    static int lGetResourceCount(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGetResourceCount@IMap@Lua@GameCore@@KAHPEAUlua_State@@@Z", 0x0187C0 };
        return f(a0);
    }

    // 0x018820  lGetRingPlots(struct lua_State *))
    static int lGetRingPlots(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGetRingPlots@IMap@Lua@GameCore@@KAHPEAUlua_State@@@Z", 0x018820 };
        return f(a0);
    }

    // 0x018930  lGetUnitsAt(struct lua_State *))
    static int lGetUnitsAt(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGetUnitsAt@IMap@Lua@GameCore@@KAHPEAUlua_State@@@Z", 0x018930 };
        return f(a0);
    }

    // 0x0189C0  lIsPlot(struct lua_State *))
    static int lIsPlot(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lIsPlot@IMap@Lua@GameCore@@KAHPEAUlua_State@@@Z", 0x0189C0 };
        return f(a0);
    }

    // 0x018A70  lIsWrapX(struct lua_State *))
    static int lIsWrapX(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lIsWrapX@IMap@Lua@GameCore@@KAHPEAUlua_State@@@Z", 0x018A70 };
        return f(a0);
    }

    // 0x018AB0  lIsWrapY(struct lua_State *))
    static int lIsWrapY(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lIsWrapY@IMap@Lua@GameCore@@KAHPEAUlua_State@@@Z", 0x018AB0 };
        return f(a0);
    }
};

}  // namespace Lua
}  // namespace GameCore

