#pragma once
// ============================================================================
// Civ6SDK/GameCore/Cache/LuaICity.h
//
// GameCore::Cache::Lua::ICity —— 城市数据视图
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

class ICity {
public:
    // 0x689FA0  PushMethods(struct lua_State *, int)
    void PushMethods(lua_State* a0, int a1) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Cache::Lua::ICity*, lua_State*, int)> f{
            "?PushMethods@ICity@Lua@Cache@GameCore@@UEAAXPEAUlua_State@@H@Z", 0x689fa0 };
        f(this, a0, a1);
    }

    // 0x68A5D0  [static]  Register(struct lua_State *)
    static void Register(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(lua_State*)> f{
            "?Register@ICity@Lua@Cache@GameCore@@SAXPEAUlua_State@@@Z", 0x68a610 };
        f(a0);
    }

    // 0x68A640  [static]  lCanRaze(struct lua_State *)
    static int lCanRaze(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lCanRaze@ICity@Lua@Cache@GameCore@@KAHPEAUlua_State@@@Z", 0x68a680 };
        return f(a0);
    }

    // 0x68A690  [static]  lGetAmenityAdvice(struct lua_State *)
    static int lGetAmenityAdvice(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGetAmenityAdvice@ICity@Lua@Cache@GameCore@@KAHPEAUlua_State@@@Z", 0x68a6d0 };
        return f(a0);
    }

    // 0x68A760  [static]  lGetBuildQueue(struct lua_State *)
    static int lGetBuildQueue(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGetBuildQueue@ICity@Lua@Cache@GameCore@@KAHPEAUlua_State@@@Z", 0x68a7a0 };
        return f(a0);
    }

    // 0x68A790  [static]  lGetBuildingPotentialYield(struct lua_State *)
    static int lGetBuildingPotentialYield(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGetBuildingPotentialYield@ICity@Lua@Cache@GameCore@@KAHPEAUlua_State@@@Z", 0x68a7d0 };
        return f(a0);
    }

    // 0x68A890  [static]  lGetBuildingYield(struct lua_State *)
    static int lGetBuildingYield(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGetBuildingYield@ICity@Lua@Cache@GameCore@@KAHPEAUlua_State@@@Z", 0x68a8d0 };
        return f(a0);
    }

    // 0x68A950  [static]  lGetBuildings(struct lua_State *)
    static int lGetBuildings(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGetBuildings@ICity@Lua@Cache@GameCore@@KAHPEAUlua_State@@@Z", 0x68a990 };
        return f(a0);
    }

    // 0x68A980  [static]  lGetCitizens(struct lua_State *)
    static int lGetCitizens(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGetCitizens@ICity@Lua@Cache@GameCore@@KAHPEAUlua_State@@@Z", 0x68a9c0 };
        return f(a0);
    }

    // 0x68A9B0  [static]  lGetCityAI(struct lua_State *)
    static int lGetCityAI(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGetCityAI@ICity@Lua@Cache@GameCore@@KAHPEAUlua_State@@@Z", 0x68a9f0 };
        return f(a0);
    }

    // 0x68A9E0  [static]  lGetComponentID(struct lua_State *)
    static int lGetComponentID(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGetComponentID@ICity@Lua@Cache@GameCore@@KAHPEAUlua_State@@@Z", 0x68aa20 };
        return f(a0);
    }

    // 0x68AA30  [static]  lGetCulture(struct lua_State *)
    static int lGetCulture(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGetCulture@ICity@Lua@Cache@GameCore@@KAHPEAUlua_State@@@Z", 0x68aa70 };
        return f(a0);
    }

    // 0x68AA60  [static]  lGetDistrictID(struct lua_State *)
    static int lGetDistrictID(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGetDistrictID@ICity@Lua@Cache@GameCore@@KAHPEAUlua_State@@@Z", 0x68aaa0 };
        return f(a0);
    }

    // 0x68AAB0  [static]  lGetDistricts(struct lua_State *)
    static int lGetDistricts(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGetDistricts@ICity@Lua@Cache@GameCore@@KAHPEAUlua_State@@@Z", 0x68aaf0 };
        return f(a0);
    }

    // 0x68AAE0  [static]  lGetGold(struct lua_State *)
    static int lGetGold(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGetGold@ICity@Lua@Cache@GameCore@@KAHPEAUlua_State@@@Z", 0x68ab20 };
        return f(a0);
    }

    // 0x68AB10  [static]  lGetGrowth(struct lua_State *)
    static int lGetGrowth(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGetGrowth@ICity@Lua@Cache@GameCore@@KAHPEAUlua_State@@@Z", 0x68ab50 };
        return f(a0);
    }

    // 0x68AB40  [static]  lGetHousingAdvice(struct lua_State *)
    static int lGetHousingAdvice(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGetHousingAdvice@ICity@Lua@Cache@GameCore@@KAHPEAUlua_State@@@Z", 0x68ab80 };
        return f(a0);
    }

    // 0x68AC10  [static]  lGetID(struct lua_State *)
    static int lGetID(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGetID@ICity@Lua@Cache@GameCore@@KAHPEAUlua_State@@@Z", 0x68ac50 };
        return f(a0);
    }

    // 0x68AC50  [static]  lGetJustConqueredFrom(struct lua_State *)
    static int lGetJustConqueredFrom(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGetJustConqueredFrom@ICity@Lua@Cache@GameCore@@KAHPEAUlua_State@@@Z", 0x68ac90 };
        return f(a0);
    }

    // 0x68ACA0  [static]  lGetLastTransferType(struct lua_State *)
    static int lGetLastTransferType(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGetLastTransferType@ICity@Lua@Cache@GameCore@@KAHPEAUlua_State@@@Z", 0x68ace0 };
        return f(a0);
    }

    // 0x68ACF0  [static]  lGetLocation(struct lua_State *)
    static int lGetLocation(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGetLocation@ICity@Lua@Cache@GameCore@@KAHPEAUlua_State@@@Z", 0x68ad30 };
        return f(a0);
    }

    // 0x68AD30  [static]  lGetName(struct lua_State *)
    static int lGetName(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGetName@ICity@Lua@Cache@GameCore@@KAHPEAUlua_State@@@Z", 0x68ad70 };
        return f(a0);
    }

    // 0x68AD90  [static]  lGetOriginalOwner(struct lua_State *)
    static int lGetOriginalOwner(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGetOriginalOwner@ICity@Lua@Cache@GameCore@@KAHPEAUlua_State@@@Z", 0x68add0 };
        return f(a0);
    }

    // 0x68ADE0  [static]  lGetOwner(struct lua_State *)
    static int lGetOwner(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGetOwner@ICity@Lua@Cache@GameCore@@KAHPEAUlua_State@@@Z", 0x68ae20 };
        return f(a0);
    }

    // 0x68AE30  [static]  lGetOwnerBeforeOccupation(struct lua_State *)
    static int lGetOwnerBeforeOccupation(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGetOwnerBeforeOccupation@ICity@Lua@Cache@GameCore@@KAHPEAUlua_State@@@Z", 0x68ae70 };
        return f(a0);
    }

    // 0x68AE80  [static]  lGetPopulation(struct lua_State *)
    static int lGetPopulation(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGetPopulation@ICity@Lua@Cache@GameCore@@KAHPEAUlua_State@@@Z", 0x68aec0 };
        return f(a0);
    }

    // 0x68AED0  [static]  lGetProperties(struct lua_State *)
    static int lGetProperties(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGetProperties@ICity@Lua@Cache@GameCore@@KAHPEAUlua_State@@@Z", 0x68af10 };
        return f(a0);
    }

    // 0x68AF10  [static]  lGetProperty(struct lua_State *)
    static int lGetProperty(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGetProperty@ICity@Lua@Cache@GameCore@@KAHPEAUlua_State@@@Z", 0x68af50 };
        return f(a0);
    }

    // 0x68B040  [static]  lGetReligion(struct lua_State *)
    static int lGetReligion(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGetReligion@ICity@Lua@Cache@GameCore@@KAHPEAUlua_State@@@Z", 0x68b080 };
        return f(a0);
    }

    // 0x68B070  [static]  lGetTrade(struct lua_State *)
    static int lGetTrade(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGetTrade@ICity@Lua@Cache@GameCore@@KAHPEAUlua_State@@@Z", 0x68b0b0 };
        return f(a0);
    }

    // 0x68B0A0  [static]  lGetX(struct lua_State *)
    static int lGetX(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGetX@ICity@Lua@Cache@GameCore@@KAHPEAUlua_State@@@Z", 0x68b0e0 };
        return f(a0);
    }

    // 0x68B0F0  [static]  lGetY(struct lua_State *)
    static int lGetY(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGetY@ICity@Lua@Cache@GameCore@@KAHPEAUlua_State@@@Z", 0x68b130 };
        return f(a0);
    }

    // 0x68B140  [static]  lGetYield(struct lua_State *)
    static int lGetYield(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGetYield@ICity@Lua@Cache@GameCore@@KAHPEAUlua_State@@@Z", 0x68b180 };
        return f(a0);
    }

    // 0x68B1D0  [static]  lGetYieldToolTip(struct lua_State *)
    static int lGetYieldToolTip(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGetYieldToolTip@ICity@Lua@Cache@GameCore@@KAHPEAUlua_State@@@Z", 0x68b210 };
        return f(a0);
    }

    // 0x68B2D0  [static]  lIsCapital(struct lua_State *)
    static int lIsCapital(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lIsCapital@ICity@Lua@Cache@GameCore@@KAHPEAUlua_State@@@Z", 0x68b310 };
        return f(a0);
    }

    // 0x68B310  [static]  lIsOccupied(struct lua_State *)
    static int lIsOccupied(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lIsOccupied@ICity@Lua@Cache@GameCore@@KAHPEAUlua_State@@@Z", 0x68b350 };
        return f(a0);
    }

    // 0x68B350  [static]  lIsOriginalCapital(struct lua_State *)
    static int lIsOriginalCapital(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lIsOriginalCapital@ICity@Lua@Cache@GameCore@@KAHPEAUlua_State@@@Z", 0x68b390 };
        return f(a0);
    }
};

}  // namespace Lua
}  // namespace Cache
}  // namespace GameCore
