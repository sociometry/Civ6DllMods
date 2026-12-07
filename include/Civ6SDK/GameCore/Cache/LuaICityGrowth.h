#pragma once
// ============================================================================
// Civ6SDK/GameCore/Cache/LuaICityGrowth.h
//
// GameCore::Cache::Lua::ICityGrowth —— 城市增长数据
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

class ICityGrowth {
public:
    // 0x68F7D0  PushMethods(struct lua_State *, int)
    void PushMethods(lua_State* a0, int a1) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Cache::Lua::ICityGrowth*, lua_State*, int)> f{
            "?PushMethods@ICityGrowth@Lua@Cache@GameCore@@UEAAXPEAUlua_State@@H@Z", 0x68f7d0 };
        f(this, a0, a1);
    }

    // 0x68FE90  [static]  Register(struct lua_State *)
    static void Register(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(lua_State*)> f{
            "?Register@ICityGrowth@Lua@Cache@GameCore@@SAXPEAUlua_State@@@Z", 0x68fed0 };
        f(a0);
    }

    // 0x68FF00  [static]  lGetAmenities(struct lua_State *)
    static int lGetAmenities(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGetAmenities@ICityGrowth@Lua@Cache@GameCore@@KAHPEAUlua_State@@@Z", 0x68ff40 };
        return f(a0);
    }

    // 0x68FF50  [static]  lGetAmenitiesFromCityStates(struct lua_State *)
    static int lGetAmenitiesFromCityStates(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGetAmenitiesFromCityStates@ICityGrowth@Lua@Cache@GameCore@@KAHPEAUlua_State@@@Z", 0x68ff90 };
        return f(a0);
    }

    // 0x68FFA0  [static]  lGetAmenitiesFromCivics(struct lua_State *)
    static int lGetAmenitiesFromCivics(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGetAmenitiesFromCivics@ICityGrowth@Lua@Cache@GameCore@@KAHPEAUlua_State@@@Z", 0x68ffe0 };
        return f(a0);
    }

    // 0x68FFF0  [static]  lGetAmenitiesFromDistricts(struct lua_State *)
    static int lGetAmenitiesFromDistricts(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGetAmenitiesFromDistricts@ICityGrowth@Lua@Cache@GameCore@@KAHPEAUlua_State@@@Z", 0x690030 };
        return f(a0);
    }

    // 0x690040  [static]  lGetAmenitiesFromEntertainment(struct lua_State *)
    static int lGetAmenitiesFromEntertainment(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGetAmenitiesFromEntertainment@ICityGrowth@Lua@Cache@GameCore@@KAHPEAUlua_State@@@Z", 0x690080 };
        return f(a0);
    }

    // 0x690090  [static]  lGetAmenitiesFromGreatPeople(struct lua_State *)
    static int lGetAmenitiesFromGreatPeople(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGetAmenitiesFromGreatPeople@ICityGrowth@Lua@Cache@GameCore@@KAHPEAUlua_State@@@Z", 0x6900d0 };
        return f(a0);
    }

    // 0x6900E0  [static]  lGetAmenitiesFromImprovements(struct lua_State *)
    static int lGetAmenitiesFromImprovements(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGetAmenitiesFromImprovements@ICityGrowth@Lua@Cache@GameCore@@KAHPEAUlua_State@@@Z", 0x690120 };
        return f(a0);
    }

    // 0x690130  [static]  lGetAmenitiesFromLuxuries(struct lua_State *)
    static int lGetAmenitiesFromLuxuries(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGetAmenitiesFromLuxuries@ICityGrowth@Lua@Cache@GameCore@@KAHPEAUlua_State@@@Z", 0x690170 };
        return f(a0);
    }

    // 0x690180  [static]  lGetAmenitiesFromNationalParks(struct lua_State *)
    static int lGetAmenitiesFromNationalParks(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGetAmenitiesFromNationalParks@ICityGrowth@Lua@Cache@GameCore@@KAHPEAUlua_State@@@Z", 0x6901c0 };
        return f(a0);
    }

    // 0x6901D0  [static]  lGetAmenitiesFromNaturalWonders(struct lua_State *)
    static int lGetAmenitiesFromNaturalWonders(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGetAmenitiesFromNaturalWonders@ICityGrowth@Lua@Cache@GameCore@@KAHPEAUlua_State@@@Z", 0x690210 };
        return f(a0);
    }

    // 0x690220  [static]  lGetAmenitiesFromReligion(struct lua_State *)
    static int lGetAmenitiesFromReligion(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGetAmenitiesFromReligion@ICityGrowth@Lua@Cache@GameCore@@KAHPEAUlua_State@@@Z", 0x690260 };
        return f(a0);
    }

    // 0x690270  [static]  lGetAmenitiesFromStartingEra(struct lua_State *)
    static int lGetAmenitiesFromStartingEra(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGetAmenitiesFromStartingEra@ICityGrowth@Lua@Cache@GameCore@@KAHPEAUlua_State@@@Z", 0x6902b0 };
        return f(a0);
    }

    // 0x6902C0  [static]  lGetAmenitiesFromTraits(struct lua_State *)
    static int lGetAmenitiesFromTraits(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGetAmenitiesFromTraits@ICityGrowth@Lua@Cache@GameCore@@KAHPEAUlua_State@@@Z", 0x690300 };
        return f(a0);
    }

    // 0x690310  [static]  lGetAmenitiesLostFromBankruptcy(struct lua_State *)
    static int lGetAmenitiesLostFromBankruptcy(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGetAmenitiesLostFromBankruptcy@ICityGrowth@Lua@Cache@GameCore@@KAHPEAUlua_State@@@Z", 0x690350 };
        return f(a0);
    }

    // 0x690360  [static]  lGetAmenitiesLostFromWarWeariness(struct lua_State *)
    static int lGetAmenitiesLostFromWarWeariness(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGetAmenitiesLostFromWarWeariness@ICityGrowth@Lua@Cache@GameCore@@KAHPEAUlua_State@@@Z", 0x6903a0 };
        return f(a0);
    }

    // 0x6903B0  [static]  lGetAmenitiesNeeded(struct lua_State *)
    static int lGetAmenitiesNeeded(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGetAmenitiesNeeded@ICityGrowth@Lua@Cache@GameCore@@KAHPEAUlua_State@@@Z", 0x6903f0 };
        return f(a0);
    }

    // 0x690400  [static]  lGetCity(struct lua_State *)
    static int lGetCity(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGetCity@ICityGrowth@Lua@Cache@GameCore@@KAHPEAUlua_State@@@Z", 0x690440 };
        return f(a0);
    }

    // 0x690440  [static]  lGetFood(struct lua_State *)
    static int lGetFood(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGetFood@ICityGrowth@Lua@Cache@GameCore@@KAHPEAUlua_State@@@Z", 0x690480 };
        return f(a0);
    }

    // 0x6904B0  [static]  lGetFoodSurplus(struct lua_State *)
    static int lGetFoodSurplus(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGetFoodSurplus@ICityGrowth@Lua@Cache@GameCore@@KAHPEAUlua_State@@@Z", 0x6904f0 };
        return f(a0);
    }

    // 0x690520  [static]  lGetGrowthThreshold(struct lua_State *)
    static int lGetGrowthThreshold(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGetGrowthThreshold@ICityGrowth@Lua@Cache@GameCore@@KAHPEAUlua_State@@@Z", 0x690560 };
        return f(a0);
    }

    // 0x690570  [static]  lGetHappiness(struct lua_State *)
    static int lGetHappiness(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGetHappiness@ICityGrowth@Lua@Cache@GameCore@@KAHPEAUlua_State@@@Z", 0x6905b0 };
        return f(a0);
    }

    // 0x6905C0  [static]  lGetHappinessGrowthModifier(struct lua_State *)
    static int lGetHappinessGrowthModifier(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGetHappinessGrowthModifier@ICityGrowth@Lua@Cache@GameCore@@KAHPEAUlua_State@@@Z", 0x690600 };
        return f(a0);
    }

    // 0x690630  [static]  lGetHappinessNonFoodYieldModifier(struct lua_State *)
    static int lGetHappinessNonFoodYieldModifier(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGetHappinessNonFoodYieldModifier@ICityGrowth@Lua@Cache@GameCore@@KAHPEAUlua_State@@@Z", 0x690670 };
        return f(a0);
    }

    // 0x6906A0  [static]  lGetHousing(struct lua_State *)
    static int lGetHousing(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGetHousing@ICityGrowth@Lua@Cache@GameCore@@KAHPEAUlua_State@@@Z", 0x6906e0 };
        return f(a0);
    }

    // 0x6906F0  [static]  lGetHousingFromBuildings(struct lua_State *)
    static int lGetHousingFromBuildings(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGetHousingFromBuildings@ICityGrowth@Lua@Cache@GameCore@@KAHPEAUlua_State@@@Z", 0x690730 };
        return f(a0);
    }

    // 0x690740  [static]  lGetHousingFromCivics(struct lua_State *)
    static int lGetHousingFromCivics(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGetHousingFromCivics@ICityGrowth@Lua@Cache@GameCore@@KAHPEAUlua_State@@@Z", 0x690780 };
        return f(a0);
    }

    // 0x690790  [static]  lGetHousingFromDistricts(struct lua_State *)
    static int lGetHousingFromDistricts(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGetHousingFromDistricts@ICityGrowth@Lua@Cache@GameCore@@KAHPEAUlua_State@@@Z", 0x6907d0 };
        return f(a0);
    }

    // 0x6907E0  [static]  lGetHousingFromGreatPeople(struct lua_State *)
    static int lGetHousingFromGreatPeople(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGetHousingFromGreatPeople@ICityGrowth@Lua@Cache@GameCore@@KAHPEAUlua_State@@@Z", 0x690820 };
        return f(a0);
    }

    // 0x690830  [static]  lGetHousingFromGreatWorks(struct lua_State *)
    static int lGetHousingFromGreatWorks(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGetHousingFromGreatWorks@ICityGrowth@Lua@Cache@GameCore@@KAHPEAUlua_State@@@Z", 0x690870 };
        return f(a0);
    }

    // 0x690880  [static]  lGetHousingFromImprovements(struct lua_State *)
    static int lGetHousingFromImprovements(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGetHousingFromImprovements@ICityGrowth@Lua@Cache@GameCore@@KAHPEAUlua_State@@@Z", 0x6908c0 };
        return f(a0);
    }

    // 0x6908D0  [static]  lGetHousingFromStartingEra(struct lua_State *)
    static int lGetHousingFromStartingEra(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGetHousingFromStartingEra@ICityGrowth@Lua@Cache@GameCore@@KAHPEAUlua_State@@@Z", 0x690910 };
        return f(a0);
    }

    // 0x690920  [static]  lGetHousingFromWater(struct lua_State *)
    static int lGetHousingFromWater(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGetHousingFromWater@ICityGrowth@Lua@Cache@GameCore@@KAHPEAUlua_State@@@Z", 0x690960 };
        return f(a0);
    }

    // 0x690970  [static]  lGetHousingGrowthModifier(struct lua_State *)
    static int lGetHousingGrowthModifier(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGetHousingGrowthModifier@ICityGrowth@Lua@Cache@GameCore@@KAHPEAUlua_State@@@Z", 0x6909b0 };
        return f(a0);
    }

    // 0x6909E0  [static]  lGetOccupationGrowthModifier(struct lua_State *)
    static int lGetOccupationGrowthModifier(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGetOccupationGrowthModifier@ICityGrowth@Lua@Cache@GameCore@@KAHPEAUlua_State@@@Z", 0x690a20 };
        return f(a0);
    }

    // 0x690A50  [static]  lGetOtherGrowthModifier(struct lua_State *)
    static int lGetOtherGrowthModifier(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGetOtherGrowthModifier@ICityGrowth@Lua@Cache@GameCore@@KAHPEAUlua_State@@@Z", 0x690a90 };
        return f(a0);
    }

    // 0x690AC0  [static]  lGetOverallGrowthModifier(struct lua_State *)
    static int lGetOverallGrowthModifier(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGetOverallGrowthModifier@ICityGrowth@Lua@Cache@GameCore@@KAHPEAUlua_State@@@Z", 0x690b00 };
        return f(a0);
    }

    // 0x690B30  [static]  lGetTurnsUntilGrowth(struct lua_State *)
    static int lGetTurnsUntilGrowth(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGetTurnsUntilGrowth@ICityGrowth@Lua@Cache@GameCore@@KAHPEAUlua_State@@@Z", 0x690b70 };
        return f(a0);
    }

    // 0x690B80  [static]  lGetTurnsUntilStarvation(struct lua_State *)
    static int lGetTurnsUntilStarvation(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGetTurnsUntilStarvation@ICityGrowth@Lua@Cache@GameCore@@KAHPEAUlua_State@@@Z", 0x690bc0 };
        return f(a0);
    }
};

}  // namespace Lua
}  // namespace Cache
}  // namespace GameCore
