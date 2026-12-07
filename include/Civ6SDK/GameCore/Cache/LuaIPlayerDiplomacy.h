#pragma once
// ============================================================================
// Civ6SDK/GameCore/Cache/LuaIPlayerDiplomacy.h
//
// GameCore::Cache::Lua::IPlayerDiplomacy —— 玩家外交关系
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

class IPlayerDiplomacy {
public:
    // 0x6AE550  PushMethods(struct lua_State *, int)
    void PushMethods(lua_State* a0, int a1) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Cache::Lua::IPlayerDiplomacy*, lua_State*, int)> f{
            "?PushMethods@IPlayerDiplomacy@Lua@Cache@GameCore@@UEAAXPEAUlua_State@@H@Z", 0x6ae550 };
        f(this, a0, a1);
    }

    // 0x6AEED0  [static]  Register(struct lua_State *)
    static void Register(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(lua_State*)> f{
            "?Register@IPlayerDiplomacy@Lua@Cache@GameCore@@SAXPEAUlua_State@@@Z", 0x6aef10 };
        f(a0);
    }

    // 0x6AEF40  [static]  lCanDeclareWarOn(struct lua_State *)
    static int lCanDeclareWarOn(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lCanDeclareWarOn@IPlayerDiplomacy@Lua@Cache@GameCore@@KAHPEAUlua_State@@@Z", 0x6aef80 };
        return f(a0);
    }

    // 0x6AEFA0  [static]  lCanLiberateCityTo(struct lua_State *)
    static int lCanLiberateCityTo(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lCanLiberateCityTo@IPlayerDiplomacy@Lua@Cache@GameCore@@KAHPEAUlua_State@@@Z", 0x6aefe0 };
        return f(a0);
    }

    // 0x6AF000  [static]  lCanMakePeaceWith(struct lua_State *)
    static int lCanMakePeaceWith(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lCanMakePeaceWith@IPlayerDiplomacy@Lua@Cache@GameCore@@KAHPEAUlua_State@@@Z", 0x6af040 };
        return f(a0);
    }

    // 0x6AF060  [static]  lComputeCityWarmongerPoints(struct lua_State *)
    static int lComputeCityWarmongerPoints(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lComputeCityWarmongerPoints@IPlayerDiplomacy@Lua@Cache@GameCore@@KAHPEAUlua_State@@@Z", 0x6af0a0 };
        return f(a0);
    }

    // 0x6AF170  [static]  lComputeDOWWarmongerPoints(struct lua_State *)
    static int lComputeDOWWarmongerPoints(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lComputeDOWWarmongerPoints@IPlayerDiplomacy@Lua@Cache@GameCore@@KAHPEAUlua_State@@@Z", 0x6af1b0 };
        return f(a0);
    }

    // 0x6AF210  [static]  lComputeResearchAgreementTurns(struct lua_State *)
    static int lComputeResearchAgreementTurns(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lComputeResearchAgreementTurns@IPlayerDiplomacy@Lua@Cache@GameCore@@KAHPEAUlua_State@@@Z", 0x6af250 };
        return f(a0);
    }

    // 0x6AF290  [static]  lGetAtWarChangeTurn(struct lua_State *)
    static int lGetAtWarChangeTurn(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGetAtWarChangeTurn@IPlayerDiplomacy@Lua@Cache@GameCore@@KAHPEAUlua_State@@@Z", 0x6af2d0 };
        return f(a0);
    }

    // 0x6AF300  [static]  lGetDeclaredFriendshipTurn(struct lua_State *)
    static int lGetDeclaredFriendshipTurn(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGetDeclaredFriendshipTurn@IPlayerDiplomacy@Lua@Cache@GameCore@@KAHPEAUlua_State@@@Z", 0x6af340 };
        return f(a0);
    }

    // 0x6AF370  [static]  lGetDenounceTurn(struct lua_State *)
    static int lGetDenounceTurn(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGetDenounceTurn@IPlayerDiplomacy@Lua@Cache@GameCore@@KAHPEAUlua_State@@@Z", 0x6af3b0 };
        return f(a0);
    }

    // 0x6AF3E0  [static]  lGetDiplomaticActionCost(struct lua_State *)
    static int lGetDiplomaticActionCost(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGetDiplomaticActionCost@IPlayerDiplomacy@Lua@Cache@GameCore@@KAHPEAUlua_State@@@Z", 0x6af420 };
        return f(a0);
    }

    // 0x6AF450  [static]  lGetMetTurn(struct lua_State *)
    static int lGetMetTurn(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGetMetTurn@IPlayerDiplomacy@Lua@Cache@GameCore@@KAHPEAUlua_State@@@Z", 0x6af490 };
        return f(a0);
    }

    // 0x6AF4C0  [static]  lGetMission(struct lua_State *)
    static int lGetMission(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGetMission@IPlayerDiplomacy@Lua@Cache@GameCore@@KAHPEAUlua_State@@@Z", 0x6af500 };
        return f(a0);
    }

    // 0x6AF570  [static]  lGetNextEscapingSpyID(struct lua_State *)
    static int lGetNextEscapingSpyID(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGetNextEscapingSpyID@IPlayerDiplomacy@Lua@Cache@GameCore@@KAHPEAUlua_State@@@Z", 0x6af5b0 };
        return f(a0);
    }

    // 0x6AF5C0  [static]  lGetNextPursuedSpyID(struct lua_State *)
    static int lGetNextPursuedSpyID(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGetNextPursuedSpyID@IPlayerDiplomacy@Lua@Cache@GameCore@@KAHPEAUlua_State@@@Z", 0x6af600 };
        return f(a0);
    }

    // 0x6AF610  [static]  lGetNthCapturedSpy(struct lua_State *)
    static int lGetNthCapturedSpy(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGetNthCapturedSpy@IPlayerDiplomacy@Lua@Cache@GameCore@@KAHPEAUlua_State@@@Z", 0x6af650 };
        return f(a0);
    }

    // 0x6AF7C0  [static]  lGetNthOffMapSpy(struct lua_State *)
    static int lGetNthOffMapSpy(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGetNthOffMapSpy@IPlayerDiplomacy@Lua@Cache@GameCore@@KAHPEAUlua_State@@@Z", 0x6af800 };
        return f(a0);
    }

    // 0x6AF9D0  [static]  lGetNumPlayersMet(struct lua_State *)
    static int lGetNumPlayersMet(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGetNumPlayersMet@IPlayerDiplomacy@Lua@Cache@GameCore@@KAHPEAUlua_State@@@Z", 0x6afa10 };
        return f(a0);
    }

    // 0x6AFA20  [static]  lGetNumSpiesCaptured(struct lua_State *)
    static int lGetNumSpiesCaptured(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGetNumSpiesCaptured@IPlayerDiplomacy@Lua@Cache@GameCore@@KAHPEAUlua_State@@@Z", 0x6afa60 };
        return f(a0);
    }

    // 0x6AFA70  [static]  lGetNumSpiesOffMap(struct lua_State *)
    static int lGetNumSpiesOffMap(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGetNumSpiesOffMap@IPlayerDiplomacy@Lua@Cache@GameCore@@KAHPEAUlua_State@@@Z", 0x6afab0 };
        return f(a0);
    }

    // 0x6AFAC0  [static]  lGetPlayersMet(struct lua_State *)
    static int lGetPlayersMet(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGetPlayersMet@IPlayerDiplomacy@Lua@Cache@GameCore@@KAHPEAUlua_State@@@Z", 0x6afb00 };
        return f(a0);
    }

    // 0x6AFBB0  [static]  lGetPlayersMetIDs(struct lua_State *)
    static int lGetPlayersMetIDs(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGetPlayersMetIDs@IPlayerDiplomacy@Lua@Cache@GameCore@@KAHPEAUlua_State@@@Z", 0x6afbf0 };
        return f(a0);
    }

    // 0x6AFCB0  [static]  lGetRecentMissions(struct lua_State *)
    static int lGetRecentMissions(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGetRecentMissions@IPlayerDiplomacy@Lua@Cache@GameCore@@KAHPEAUlua_State@@@Z", 0x6afcf0 };
        return f(a0);
    }

    // 0x6AFDF0  [static]  lGetResearchAgreementTech(struct lua_State *)
    static int lGetResearchAgreementTech(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGetResearchAgreementTech@IPlayerDiplomacy@Lua@Cache@GameCore@@KAHPEAUlua_State@@@Z", 0x6afe30 };
        return f(a0);
    }

    // 0x6AFE60  [static]  lGetSourceTurnsRemaining(struct lua_State *)
    static int lGetSourceTurnsRemaining(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGetSourceTurnsRemaining@IPlayerDiplomacy@Lua@Cache@GameCore@@KAHPEAUlua_State@@@Z", 0x6afea0 };
        return f(a0);
    }

    // 0x6AFF00  [static]  lGetSpyCapacity(struct lua_State *)
    static int lGetSpyCapacity(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGetSpyCapacity@IPlayerDiplomacy@Lua@Cache@GameCore@@KAHPEAUlua_State@@@Z", 0x6aff40 };
        return f(a0);
    }

    // 0x6AFF50  [static]  lGetVisibilityOn(struct lua_State *)
    static int lGetVisibilityOn(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGetVisibilityOn@IPlayerDiplomacy@Lua@Cache@GameCore@@KAHPEAUlua_State@@@Z", 0x6aff90 };
        return f(a0);
    }

    // 0x6AFFC0  [static]  lGetWarmongerLevel(struct lua_State *)
    static int lGetWarmongerLevel(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lGetWarmongerLevel@IPlayerDiplomacy@Lua@Cache@GameCore@@KAHPEAUlua_State@@@Z", 0x6b0000 };
        return f(a0);
    }

    // 0x6B0090  [static]  lHasDefensivePact(struct lua_State *)
    static int lHasDefensivePact(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lHasDefensivePact@IPlayerDiplomacy@Lua@Cache@GameCore@@KAHPEAUlua_State@@@Z", 0x6b00d0 };
        return f(a0);
    }

    // 0x6B00F0  [static]  lHasDelegationAt(struct lua_State *)
    static int lHasDelegationAt(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lHasDelegationAt@IPlayerDiplomacy@Lua@Cache@GameCore@@KAHPEAUlua_State@@@Z", 0x6b0130 };
        return f(a0);
    }

    // 0x6B0150  [static]  lHasEmbassyAt(struct lua_State *)
    static int lHasEmbassyAt(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lHasEmbassyAt@IPlayerDiplomacy@Lua@Cache@GameCore@@KAHPEAUlua_State@@@Z", 0x6b0190 };
        return f(a0);
    }

    // 0x6B01B0  [static]  lHasMet(struct lua_State *)
    static int lHasMet(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lHasMet@IPlayerDiplomacy@Lua@Cache@GameCore@@KAHPEAUlua_State@@@Z", 0x6b01f0 };
        return f(a0);
    }

    // 0x6B0210  [static]  lHasOpenBordersFrom(struct lua_State *)
    static int lHasOpenBordersFrom(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lHasOpenBordersFrom@IPlayerDiplomacy@Lua@Cache@GameCore@@KAHPEAUlua_State@@@Z", 0x6b0250 };
        return f(a0);
    }

    // 0x6B0270  [static]  lIsAtWarWith(struct lua_State *)
    static int lIsAtWarWith(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lIsAtWarWith@IPlayerDiplomacy@Lua@Cache@GameCore@@KAHPEAUlua_State@@@Z", 0x6b02b0 };
        return f(a0);
    }

    // 0x6B02D0  [static]  lIsAtWarWithHumans(struct lua_State *)
    static int lIsAtWarWithHumans(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lIsAtWarWithHumans@IPlayerDiplomacy@Lua@Cache@GameCore@@KAHPEAUlua_State@@@Z", 0x6b0310 };
        return f(a0);
    }

    // 0x6B0320  [static]  lIsDiplomaticActionValid(struct lua_State *)
    static int lIsDiplomaticActionValid(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lIsDiplomaticActionValid@IPlayerDiplomacy@Lua@Cache@GameCore@@KAHPEAUlua_State@@@Z", 0x6b0360 };
        return f(a0);
    }

    // 0x6B0490  [static]  lIsFightingAnyJointWarWith(struct lua_State *)
    static int lIsFightingAnyJointWarWith(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lIsFightingAnyJointWarWith@IPlayerDiplomacy@Lua@Cache@GameCore@@KAHPEAUlua_State@@@Z", 0x6b04d0 };
        return f(a0);
    }

    // 0x6B04F0  [static]  lIsFightingJointWarAgainst(struct lua_State *)
    static int lIsFightingJointWarAgainst(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lIsFightingJointWarAgainst@IPlayerDiplomacy@Lua@Cache@GameCore@@KAHPEAUlua_State@@@Z", 0x6b0530 };
        return f(a0);
    }

    // 0x6B0570  [static]  lIsPromiseMade(struct lua_State *)
    static int lIsPromiseMade(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lIsPromiseMade@IPlayerDiplomacy@Lua@Cache@GameCore@@KAHPEAUlua_State@@@Z", 0x6b05b0 };
        return f(a0);
    }

    // 0x6B0610  [static]  lIsVisibilitySourceActive(struct lua_State *)
    static int lIsVisibilitySourceActive(lua_State* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(lua_State*)> f{
            "?lIsVisibilitySourceActive@IPlayerDiplomacy@Lua@Cache@GameCore@@KAHPEAUlua_State@@@Z", 0x6b0650 };
        return f(a0);
    }
};

}  // namespace Lua
}  // namespace Cache
}  // namespace GameCore
