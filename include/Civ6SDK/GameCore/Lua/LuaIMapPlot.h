#pragma once
// ============================================================================
// Civ6SDK/GameCore/Lua/LuaIMapPlot.h
//
// GameCore::Lua::IMapPlot —— Lua Plot 对象（IPlot）的后端 —— 96/98 = 98%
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
class IMapPlot {
public:
    // 0x01A7B0  GetPlotIndex(struct lua_State *, int *, int, int, int *))
    static bool GetPlotIndex(lua_State* a0, int* a1, int a2, int a3, int* a4) {
        static Civ6SDK::GameCoreFunction<bool(__fastcall*)(lua_State*, int*, int, int, int*)> f{
            "?GetPlotIndex@IMapPlot@Lua@GameCore@@SA_NPEAUlua_State@@PEAHHH1@Z", 0x01A7B0 };
        return f(a0, a1, a2, a3, a4);
    }

    // 0x01B2E0  PushMethods(struct lua_State *, int))
    static void PushMethods(lua_State* a0, int a1) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(lua_State*, int)> f{
            "?PushMethods@IMapPlot@Lua@GameCore@@SAXPEAUlua_State@@H@Z", 0x01B2E0 };
        f(a0, a1);
    }

    // 0x01C380  lCanHaveDistrict(struct lua_State *))
    static int lCanHaveDistrict(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lCanHaveDistrict@IMapPlot@Lua@GameCore@@KAHPEAUlua_State@@@Z", 0x01C380 };
        return f(a0);
    }

    // 0x01C490  lCanHaveWonder(struct lua_State *))
    static int lCanHaveWonder(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lCanHaveWonder@IMapPlot@Lua@GameCore@@KAHPEAUlua_State@@@Z", 0x01C490 };
        return f(a0);
    }

    // 0x01C5A0  lGetAdjacencyBonusTooltip(struct lua_State *))
    static int lGetAdjacencyBonusTooltip(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGetAdjacencyBonusTooltip@IMapPlot@Lua@GameCore@@KAHPEAUlua_State@@@Z", 0x01C5A0 };
        return f(a0);
    }

    // 0x01C9D0  lGetAdjacencyBonusType(struct lua_State *))
    static int lGetAdjacencyBonusType(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGetAdjacencyBonusType@IMapPlot@Lua@GameCore@@KAHPEAUlua_State@@@Z", 0x01C9D0 };
        return f(a0);
    }

    // 0x01CB50  lGetAdjacencyYield(struct lua_State *))
    static int lGetAdjacencyYield(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGetAdjacencyYield@IMapPlot@Lua@GameCore@@KAHPEAUlua_State@@@Z", 0x01CB50 };
        return f(a0);
    }

    // 0x01CC80  lGetAirUnits(struct lua_State *))
    static int lGetAirUnits(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGetAirUnits@IMapPlot@Lua@GameCore@@KAHPEAUlua_State@@@Z", 0x01CC80 };
        return f(a0);
    }

    // 0x01CE40  lGetAppeal(struct lua_State *))
    static int lGetAppeal(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGetAppeal@IMapPlot@Lua@GameCore@@KAHPEAUlua_State@@@Z", 0x01CE40 };
        return f(a0);
    }

    // 0x01CE90  lGetArea(struct lua_State *))
    static int lGetArea(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGetArea@IMapPlot@Lua@GameCore@@KAHPEAUlua_State@@@Z", 0x01CE90 };
        return f(a0);
    }

    // 0x01CEC0  lGetAreaID(struct lua_State *))
    static int lGetAreaID(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGetAreaID@IMapPlot@Lua@GameCore@@KAHPEAUlua_State@@@Z", 0x01CEC0 };
        return f(a0);
    }

    // 0x01CF40  lGetComponentID(struct lua_State *))
    static int lGetComponentID(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGetComponentID@IMapPlot@Lua@GameCore@@KAHPEAUlua_State@@@Z", 0x01CF40 };
        return f(a0);
    }

    // 0x01CF90  lGetContinentType(struct lua_State *))
    static int lGetContinentType(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGetContinentType@IMapPlot@Lua@GameCore@@KAHPEAUlua_State@@@Z", 0x01CF90 };
        return f(a0);
    }

    // 0x01D000  lGetDefenseModifier(struct lua_State *))
    static int lGetDefenseModifier(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGetDefenseModifier@IMapPlot@Lua@GameCore@@KAHPEAUlua_State@@@Z", 0x01D000 };
        return f(a0);
    }

    // 0x01D060  lGetDistrictID(struct lua_State *))
    static int lGetDistrictID(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGetDistrictID@IMapPlot@Lua@GameCore@@KAHPEAUlua_State@@@Z", 0x01D060 };
        return f(a0);
    }

    // 0x01D0C0  lGetDistrictType(struct lua_State *))
    static int lGetDistrictType(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGetDistrictType@IMapPlot@Lua@GameCore@@KAHPEAUlua_State@@@Z", 0x01D0C0 };
        return f(a0);
    }

    // 0x01D130  lGetFeature(struct lua_State *))
    static int lGetFeature(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGetFeature@IMapPlot@Lua@GameCore@@KAHPEAUlua_State@@@Z", 0x01D130 };
        return f(a0);
    }

    // 0x01D170  lGetFeatureType(struct lua_State *))
    static int lGetFeatureType(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGetFeatureType@IMapPlot@Lua@GameCore@@KAHPEAUlua_State@@@Z", 0x01D170 };
        return f(a0);
    }

    // 0x01D1D0  lGetImprovementOwner(struct lua_State *))
    static int lGetImprovementOwner(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGetImprovementOwner@IMapPlot@Lua@GameCore@@KAHPEAUlua_State@@@Z", 0x01D1D0 };
        return f(a0);
    }

    // 0x01D220  lGetImprovementType(struct lua_State *))
    static int lGetImprovementType(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGetImprovementType@IMapPlot@Lua@GameCore@@KAHPEAUlua_State@@@Z", 0x01D220 };
        return f(a0);
    }

    // 0x01D270  lGetIndex(struct lua_State *))
    static int lGetIndex(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGetIndex@IMapPlot@Lua@GameCore@@KAHPEAUlua_State@@@Z", 0x01D270 };
        return f(a0);
    }

    // 0x01D2C0  lGetMovementCost(struct lua_State *))
    static int lGetMovementCost(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGetMovementCost@IMapPlot@Lua@GameCore@@KAHPEAUlua_State@@@Z", 0x01D2C0 };
        return f(a0);
    }

    // 0x01D320  lGetNationalParkName(struct lua_State *))
    static int lGetNationalParkName(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGetNationalParkName@IMapPlot@Lua@GameCore@@KAHPEAUlua_State@@@Z", 0x01D320 };
        return f(a0);
    }

    // 0x01D430  lGetNearestLandArea(struct lua_State *))
    static int lGetNearestLandArea(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGetNearestLandArea@IMapPlot@Lua@GameCore@@KAHPEAUlua_State@@@Z", 0x01D430 };
        return f(a0);
    }

    // 0x01D470  lGetNearestLandPlot(struct lua_State *))
    static int lGetNearestLandPlot(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGetNearestLandPlot@IMapPlot@Lua@GameCore@@KAHPEAUlua_State@@@Z", 0x01D470 };
        return f(a0);
    }

    // 0x01D4B0  lGetOwner(struct lua_State *))
    static int lGetOwner(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGetOwner@IMapPlot@Lua@GameCore@@KAHPEAUlua_State@@@Z", 0x01D4B0 };
        return f(a0);
    }

    // 0x01D500  lGetProperty(struct lua_State *))
    static int lGetProperty(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGetProperty@IMapPlot@Lua@GameCore@@KAHPEAUlua_State@@@Z", 0x01D500 };
        return f(a0);
    }

    // 0x01D540  lGetResourceCount(struct lua_State *))
    static int lGetResourceCount(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGetResourceCount@IMapPlot@Lua@GameCore@@KAHPEAUlua_State@@@Z", 0x01D540 };
        return f(a0);
    }

    // 0x01D590  lGetResourceType(struct lua_State *))
    static int lGetResourceType(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGetResourceType@IMapPlot@Lua@GameCore@@KAHPEAUlua_State@@@Z", 0x01D590 };
        return f(a0);
    }

    // 0x01D5F0  lGetResourceTypeHash(struct lua_State *))
    static int lGetResourceTypeHash(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGetResourceTypeHash@IMapPlot@Lua@GameCore@@KAHPEAUlua_State@@@Z", 0x01D5F0 };
        return f(a0);
    }

    // 0x01D660  lGetRiverCrossingCount(struct lua_State *))
    static int lGetRiverCrossingCount(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGetRiverCrossingCount@IMapPlot@Lua@GameCore@@KAHPEAUlua_State@@@Z", 0x01D660 };
        return f(a0);
    }

    // 0x01D6B0  lGetRiverEFlowDirection(struct lua_State *))
    static int lGetRiverEFlowDirection(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGetRiverEFlowDirection@IMapPlot@Lua@GameCore@@KAHPEAUlua_State@@@Z", 0x01D6B0 };
        return f(a0);
    }

    // 0x01D700  lGetRiverSEFlowDirection(struct lua_State *))
    static int lGetRiverSEFlowDirection(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGetRiverSEFlowDirection@IMapPlot@Lua@GameCore@@KAHPEAUlua_State@@@Z", 0x01D700 };
        return f(a0);
    }

    // 0x01D750  lGetRiverSWFlowDirection(struct lua_State *))
    static int lGetRiverSWFlowDirection(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGetRiverSWFlowDirection@IMapPlot@Lua@GameCore@@KAHPEAUlua_State@@@Z", 0x01D750 };
        return f(a0);
    }

    // 0x01D7A0  lGetRouteType(struct lua_State *))
    static int lGetRouteType(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGetRouteType@IMapPlot@Lua@GameCore@@KAHPEAUlua_State@@@Z", 0x01D7A0 };
        return f(a0);
    }

    // 0x01D7F0  lGetTerrainClassType(struct lua_State *))
    static int lGetTerrainClassType(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGetTerrainClassType@IMapPlot@Lua@GameCore@@KAHPEAUlua_State@@@Z", 0x01D7F0 };
        return f(a0);
    }

    // 0x01D850  lGetTerrainType(struct lua_State *))
    static int lGetTerrainType(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGetTerrainType@IMapPlot@Lua@GameCore@@KAHPEAUlua_State@@@Z", 0x01D850 };
        return f(a0);
    }

    // 0x01D8B0  lGetUnitCount(struct lua_State *))
    static int lGetUnitCount(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGetUnitCount@IMapPlot@Lua@GameCore@@KAHPEAUlua_State@@@Z", 0x01D8B0 };
        return f(a0);
    }

    // 0x01D900  lGetWonderType(struct lua_State *))
    static int lGetWonderType(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGetWonderType@IMapPlot@Lua@GameCore@@KAHPEAUlua_State@@@Z", 0x01D900 };
        return f(a0);
    }

    // 0x01D960  lGetWorkerCount(struct lua_State *))
    static int lGetWorkerCount(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGetWorkerCount@IMapPlot@Lua@GameCore@@KAHPEAUlua_State@@@Z", 0x01D960 };
        return f(a0);
    }

    // 0x01D9B0  lGetX(struct lua_State *))
    static int lGetX(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGetX@IMapPlot@Lua@GameCore@@KAHPEAUlua_State@@@Z", 0x01D9B0 };
        return f(a0);
    }

    // 0x01DA00  lGetY(struct lua_State *))
    static int lGetY(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGetY@IMapPlot@Lua@GameCore@@KAHPEAUlua_State@@@Z", 0x01DA00 };
        return f(a0);
    }

    // 0x01DA50  lGetYield(struct lua_State *))
    static int lGetYield(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGetYield@IMapPlot@Lua@GameCore@@KAHPEAUlua_State@@@Z", 0x01DA50 };
        return f(a0);
    }

    // 0x01DBA0  lHasFeatureBeenAdded(struct lua_State *))
    static int lHasFeatureBeenAdded(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lHasFeatureBeenAdded@IMapPlot@Lua@GameCore@@KAHPEAUlua_State@@@Z", 0x01DBA0 };
        return f(a0);
    }

    // 0x01DBE0  lIsAdjacentOwned(struct lua_State *))
    static int lIsAdjacentOwned(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lIsAdjacentOwned@IMapPlot@Lua@GameCore@@KAHPEAUlua_State@@@Z", 0x01DBE0 };
        return f(a0);
    }

    // 0x01DC30  lIsAdjacentPlayer(struct lua_State *))
    static int lIsAdjacentPlayer(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lIsAdjacentPlayer@IMapPlot@Lua@GameCore@@KAHPEAUlua_State@@@Z", 0x01DC30 };
        return f(a0);
    }

    // 0x01DCB0  lIsAdjacentToArea(struct lua_State *))
    static int lIsAdjacentToArea(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lIsAdjacentToArea@IMapPlot@Lua@GameCore@@KAHPEAUlua_State@@@Z", 0x01DCB0 };
        return f(a0);
    }

    // 0x01DD20  lIsAdjacentToLand(struct lua_State *))
    static int lIsAdjacentToLand(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lIsAdjacentToLand@IMapPlot@Lua@GameCore@@KAHPEAUlua_State@@@Z", 0x01DD20 };
        return f(a0);
    }

    // 0x01DD70  lIsAdjacentToShallowWater(struct lua_State *))
    static int lIsAdjacentToShallowWater(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lIsAdjacentToShallowWater@IMapPlot@Lua@GameCore@@KAHPEAUlua_State@@@Z", 0x01DD70 };
        return f(a0);
    }

    // 0x01DDC0  lIsAt(struct lua_State *))
    static int lIsAt(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lIsAt@IMapPlot@Lua@GameCore@@KAHPEAUlua_State@@@Z", 0x01DDC0 };
        return f(a0);
    }

    // 0x01DE50  lIsCanyon(struct lua_State *))
    static int lIsCanyon(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lIsCanyon@IMapPlot@Lua@GameCore@@KAHPEAUlua_State@@@Z", 0x01DE50 };
        return f(a0);
    }

    // 0x01DEA0  lIsChokepoint(struct lua_State *))
    static int lIsChokepoint(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lIsChokepoint@IMapPlot@Lua@GameCore@@KAHPEAUlua_State@@@Z", 0x01DEA0 };
        return f(a0);
    }

    // 0x01DF20  lIsCity(struct lua_State *))
    static int lIsCity(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lIsCity@IMapPlot@Lua@GameCore@@KAHPEAUlua_State@@@Z", 0x01DF20 };
        return f(a0);
    }

    // 0x01DF70  lIsCoastalLand(struct lua_State *))
    static int lIsCoastalLand(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lIsCoastalLand@IMapPlot@Lua@GameCore@@KAHPEAUlua_State@@@Z", 0x01DF70 };
        return f(a0);
    }

    // 0x01DFD0  lIsFlatlands(struct lua_State *))
    static int lIsFlatlands(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lIsFlatlands@IMapPlot@Lua@GameCore@@KAHPEAUlua_State@@@Z", 0x01DFD0 };
        return f(a0);
    }

    // 0x01E060  lIsFreshWater(struct lua_State *))
    static int lIsFreshWater(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lIsFreshWater@IMapPlot@Lua@GameCore@@KAHPEAUlua_State@@@Z", 0x01E060 };
        return f(a0);
    }

    // 0x01E0B0  lIsHills(struct lua_State *))
    static int lIsHills(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lIsHills@IMapPlot@Lua@GameCore@@KAHPEAUlua_State@@@Z", 0x01E0B0 };
        return f(a0);
    }

    // 0x01E100  lIsImpassable(struct lua_State *))
    static int lIsImpassable(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lIsImpassable@IMapPlot@Lua@GameCore@@KAHPEAUlua_State@@@Z", 0x01E100 };
        return f(a0);
    }

    // 0x01E140  lIsImprovementPillaged(struct lua_State *))
    static int lIsImprovementPillaged(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lIsImprovementPillaged@IMapPlot@Lua@GameCore@@KAHPEAUlua_State@@@Z", 0x01E140 };
        return f(a0);
    }

    // 0x01E180  lIsInternalOnlyDistrict(struct lua_State *))
    static int lIsInternalOnlyDistrict(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lIsInternalOnlyDistrict@IMapPlot@Lua@GameCore@@KAHPEAUlua_State@@@Z", 0x01E180 };
        return f(a0);
    }

    // 0x01E210  lIsLake(struct lua_State *))
    static int lIsLake(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lIsLake@IMapPlot@Lua@GameCore@@KAHPEAUlua_State@@@Z", 0x01E210 };
        return f(a0);
    }

    // 0x01E260  lIsMountain(struct lua_State *))
    static int lIsMountain(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lIsMountain@IMapPlot@Lua@GameCore@@KAHPEAUlua_State@@@Z", 0x01E260 };
        return f(a0);
    }

    // 0x01E2C0  lIsNEOfCliff(struct lua_State *))
    static int lIsNEOfCliff(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lIsNEOfCliff@IMapPlot@Lua@GameCore@@KAHPEAUlua_State@@@Z", 0x01E2C0 };
        return f(a0);
    }

    // 0x01E300  lIsNEOfRiver(struct lua_State *))
    static int lIsNEOfRiver(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lIsNEOfRiver@IMapPlot@Lua@GameCore@@KAHPEAUlua_State@@@Z", 0x01E300 };
        return f(a0);
    }

    // 0x01E340  lIsNWOfCliff(struct lua_State *))
    static int lIsNWOfCliff(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lIsNWOfCliff@IMapPlot@Lua@GameCore@@KAHPEAUlua_State@@@Z", 0x01E340 };
        return f(a0);
    }

    // 0x01E380  lIsNWOfRiver(struct lua_State *))
    static int lIsNWOfRiver(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lIsNWOfRiver@IMapPlot@Lua@GameCore@@KAHPEAUlua_State@@@Z", 0x01E380 };
        return f(a0);
    }

    // 0x01E3C0  lIsNationalPark(struct lua_State *))
    static int lIsNationalPark(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lIsNationalPark@IMapPlot@Lua@GameCore@@KAHPEAUlua_State@@@Z", 0x01E3C0 };
        return f(a0);
    }

    // 0x01E470  lIsNaturalWonder(struct lua_State *))
    static int lIsNaturalWonder(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lIsNaturalWonder@IMapPlot@Lua@GameCore@@KAHPEAUlua_State@@@Z", 0x01E470 };
        return f(a0);
    }

    // 0x01E4C0  lIsNone(struct lua_State *))
    static int lIsNone(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lIsNone@IMapPlot@Lua@GameCore@@KAHPEAUlua_State@@@Z", 0x01E4C0 };
        return f(a0);
    }

    // 0x01E500  lIsOpenGround(struct lua_State *))
    static int lIsOpenGround(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lIsOpenGround@IMapPlot@Lua@GameCore@@KAHPEAUlua_State@@@Z", 0x01E500 };
        return f(a0);
    }

    // 0x01E590  lIsOwned(struct lua_State *))
    static int lIsOwned(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lIsOwned@IMapPlot@Lua@GameCore@@KAHPEAUlua_State@@@Z", 0x01E590 };
        return f(a0);
    }

    // 0x01E5E0  lIsRiver(struct lua_State *))
    static int lIsRiver(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lIsRiver@IMapPlot@Lua@GameCore@@KAHPEAUlua_State@@@Z", 0x01E5E0 };
        return f(a0);
    }

    // 0x01E620  lIsRiverAdjacent(struct lua_State *))
    static int lIsRiverAdjacent(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lIsRiverAdjacent@IMapPlot@Lua@GameCore@@KAHPEAUlua_State@@@Z", 0x01E620 };
        return f(a0);
    }

    // 0x01E670  lIsRiverConnection(struct lua_State *))
    static int lIsRiverConnection(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lIsRiverConnection@IMapPlot@Lua@GameCore@@KAHPEAUlua_State@@@Z", 0x01E670 };
        return f(a0);
    }

    // 0x01E6D0  lIsRiverCrossing(struct lua_State *))
    static int lIsRiverCrossing(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lIsRiverCrossing@IMapPlot@Lua@GameCore@@KAHPEAUlua_State@@@Z", 0x01E6D0 };
        return f(a0);
    }

    // 0x01E740  lIsRiverCrossingFlowClockwise(struct lua_State *))
    static int lIsRiverCrossingFlowClockwise(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lIsRiverCrossingFlowClockwise@IMapPlot@Lua@GameCore@@KAHPEAUlua_State@@@Z", 0x01E740 };
        return f(a0);
    }

    // 0x01E7C0  lIsRiverCrossingToPlot(struct lua_State *))
    static int lIsRiverCrossingToPlot(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lIsRiverCrossingToPlot@IMapPlot@Lua@GameCore@@KAHPEAUlua_State@@@Z", 0x01E7C0 };
        return f(a0);
    }

    // 0x01E920  lIsRiverSide(struct lua_State *))
    static int lIsRiverSide(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lIsRiverSide@IMapPlot@Lua@GameCore@@KAHPEAUlua_State@@@Z", 0x01E920 };
        return f(a0);
    }

    // 0x01E970  lIsRoughGround(struct lua_State *))
    static int lIsRoughGround(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lIsRoughGround@IMapPlot@Lua@GameCore@@KAHPEAUlua_State@@@Z", 0x01E970 };
        return f(a0);
    }

    // 0x01EA00  lIsRoute(struct lua_State *))
    static int lIsRoute(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lIsRoute@IMapPlot@Lua@GameCore@@KAHPEAUlua_State@@@Z", 0x01EA00 };
        return f(a0);
    }

    // 0x01EA40  lIsRoutePillaged(struct lua_State *))
    static int lIsRoutePillaged(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lIsRoutePillaged@IMapPlot@Lua@GameCore@@KAHPEAUlua_State@@@Z", 0x01EA40 };
        return f(a0);
    }

    // 0x01EA80  lIsShallowWater(struct lua_State *))
    static int lIsShallowWater(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lIsShallowWater@IMapPlot@Lua@GameCore@@KAHPEAUlua_State@@@Z", 0x01EA80 };
        return f(a0);
    }

    // 0x01EAD0  lIsStartingPlot(struct lua_State *))
    static int lIsStartingPlot(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lIsStartingPlot@IMapPlot@Lua@GameCore@@KAHPEAUlua_State@@@Z", 0x01EAD0 };
        return f(a0);
    }

    // 0x01EB10  lIsUnit(struct lua_State *))
    static int lIsUnit(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lIsUnit@IMapPlot@Lua@GameCore@@KAHPEAUlua_State@@@Z", 0x01EB10 };
        return f(a0);
    }

    // 0x01EB50  lIsValidFoundLocation(struct lua_State *))
    static int lIsValidFoundLocation(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lIsValidFoundLocation@IMapPlot@Lua@GameCore@@KAHPEAUlua_State@@@Z", 0x01EB50 };
        return f(a0);
    }

    // 0x01EBC0  lIsWOfCliff(struct lua_State *))
    static int lIsWOfCliff(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lIsWOfCliff@IMapPlot@Lua@GameCore@@KAHPEAUlua_State@@@Z", 0x01EBC0 };
        return f(a0);
    }

    // 0x01EC00  lIsWOfRiver(struct lua_State *))
    static int lIsWOfRiver(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lIsWOfRiver@IMapPlot@Lua@GameCore@@KAHPEAUlua_State@@@Z", 0x01EC00 };
        return f(a0);
    }

    // 0x01EC40  lIsWater(struct lua_State *))
    static int lIsWater(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lIsWater@IMapPlot@Lua@GameCore@@KAHPEAUlua_State@@@Z", 0x01EC40 };
        return f(a0);
    }

    // 0x01EC90  lIsWonderComplete(struct lua_State *))
    static int lIsWonderComplete(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lIsWonderComplete@IMapPlot@Lua@GameCore@@KAHPEAUlua_State@@@Z", 0x01EC90 };
        return f(a0);
    }

    // 0x01ED00  lSetOwner(struct lua_State *))
    static int lSetOwner(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lSetOwner@IMapPlot@Lua@GameCore@@KAHPEAUlua_State@@@Z", 0x01ED00 };
        return f(a0);
    }

    // 0x01ED60  lSetProperty(struct lua_State *))
    static int lSetProperty(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lSetProperty@IMapPlot@Lua@GameCore@@KAHPEAUlua_State@@@Z", 0x01ED60 };
        return f(a0);
    }

    // 0x01EE20  lSharesAdjacentArea(struct lua_State *))
    static int lSharesAdjacentArea(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lSharesAdjacentArea@IMapPlot@Lua@GameCore@@KAHPEAUlua_State@@@Z", 0x01EE20 };
        return f(a0);
    }
};

}  // namespace Lua
}  // namespace GameCore

