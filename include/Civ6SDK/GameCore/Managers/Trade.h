#pragma once
// ============================================================================
// Civ6SDK/GameCore/Managers/Trade.h
//
// GameCore::Trade::Manager —— 实体管理器。
//
// 签名来自 GameCore_XP2_FinalRelease.map（编译器产物），
// 并用 tools/rva_to_symbol.exe 批量确认在 Loader 符号库中存在。
// 只收两者都有的。
//
// 注释里的 0xXXXXXX 是当前版本 RVA（symdb 结果），换版本会变，
// 只作排查参照；实际调用走符号名。
// ============================================================================

#include "Civ6SDK/GameCore/Entities/Common.h"

namespace GameCore::Trade {

class Manager {
public:
    // 0x38CF90  ClearTempRoutes(void)
    unsigned int ClearTempRoutes() {
        static Civ6SDK::GameCoreFunction<unsigned int(__fastcall*)(GameCore::Trade::Manager*)> f{
            "?ClearTempRoutes@Manager@Trade@GameCore@@QEAAIXZ", 0x38cf90 };
        return f(this);
    }

    // 0x38D880  PlayerTypes) const
    int CountOutgoingMajorTradingPartners(GameCore::PlayerTypes a0) const {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(const GameCore::Trade::Manager*, GameCore::PlayerTypes)> f{
            "?CountOutgoingMajorTradingPartners@Manager@Trade@GameCore@@QEBAHW4PlayerTypes@3@@Z", 0x38d140 };
        return f(this, a0);
    }

    // 0x38DAB0  PlayerTypes) const
    int CountOutgoingRoutes(GameCore::PlayerTypes a0) const {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(const GameCore::Trade::Manager*, GameCore::PlayerTypes)> f{
            "?CountOutgoingRoutes@Manager@Trade@GameCore@@QEBAHW4PlayerTypes@3@@Z", 0x38d370 };
        return f(this, a0);
    }

    // 0x38DC20  PlayerTypes) const
    int CountOutgoingRoutesTo(GameCore::PlayerTypes a0, GameCore::PlayerTypes a1) const {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(const GameCore::Trade::Manager*, GameCore::PlayerTypes, GameCore::PlayerTypes)> f{
            "?CountOutgoingRoutesTo@Manager@Trade@GameCore@@QEBAHW4PlayerTypes@3@0@Z", 0x38d4e0 };
        return f(this, a0, a1);
    }

    // 0x38E2C0  PlayerTypes)
    void DisableDomesticRoutesForPlayer(GameCore::PlayerTypes a0) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Trade::Manager*, GameCore::PlayerTypes)> f{
            "?DisableDomesticRoutesForPlayer@Manager@Trade@GameCore@@QEAAXW4PlayerTypes@3@@Z", 0x38db80 };
        f(this, a0);
    }

    // 0x38E3B0  PlayerTypes)
    void DisableInternationalMajorsRoutesForPlayer(GameCore::PlayerTypes a0) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Trade::Manager*, GameCore::PlayerTypes)> f{
            "?DisableInternationalMajorsRoutesForPlayer@Manager@Trade@GameCore@@QEAAXW4PlayerTypes@3@@Z", 0x38dc70 };
        f(this, a0);
    }

    // 0x38E530  PlayerTypes)
    void DisableInternationalMinorsRoutesForPlayer(GameCore::PlayerTypes a0) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Trade::Manager*, GameCore::PlayerTypes)> f{
            "?DisableInternationalMinorsRoutesForPlayer@Manager@Trade@GameCore@@QEAAXW4PlayerTypes@3@@Z", 0x38ddf0 };
        f(this, a0);
    }

    // 0x38E780  DoTurn(void)
    void DoTurn() {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Trade::Manager*)> f{
            "?DoTurn@Manager@Trade@GameCore@@UEAAXXZ", 0x38e780 };
        f(this);
    }

    // 0x38EFE0  GetEarliestEndTurnForRoute(int) const
    int GetEarliestEndTurnForRoute(int a0) const {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(const GameCore::Trade::Manager*, int)> f{
            "?GetEarliestEndTurnForRoute@Manager@Trade@GameCore@@QEBAHH@Z", 0x38efe0 };
        return f(this, a0);
    }

    // 0x38FA00  PlayerTypes) const
    bool HasAnyRoute(GameCore::PlayerTypes a0, GameCore::PlayerTypes a1) const {
        static Civ6SDK::GameCoreFunction<bool(__fastcall*)(const GameCore::Trade::Manager*, GameCore::PlayerTypes, GameCore::PlayerTypes)> f{
            "?HasAnyRoute@Manager@Trade@GameCore@@QEBA_NW4PlayerTypes@3@0@Z", 0x38f2c0 };
        return f(this, a0, a1);
    }

    // 0x38FC30  PlayerTypes) const
    bool HasRouteTo(GameCore::PlayerTypes a0, GameCore::PlayerTypes a1) const {
        static Civ6SDK::GameCoreFunction<bool(__fastcall*)(const GameCore::Trade::Manager*, GameCore::PlayerTypes, GameCore::PlayerTypes)> f{
            "?HasRouteTo@Manager@Trade@GameCore@@QEBA_NW4PlayerTypes@3@0@Z", 0x38f4f0 };
        return f(this, a0, a1);
    }

    // 0x38F560  InitializeLogging(void) const
    void InitializeLogging() const {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(const GameCore::Trade::Manager*)> f{
            "?InitializeLogging@Manager@Trade@GameCore@@AEBAXXZ", 0x38f560 };
        f(this);
    }

    // 0x38FD10  PlayerTypes, int, int) const
    bool IsLandRouteAllowed(GameCore::PlayerTypes a0, int a1, int a2) const {
        static Civ6SDK::GameCoreFunction<bool(__fastcall*)(const GameCore::Trade::Manager*, GameCore::PlayerTypes, int, int)> f{
            "?IsLandRouteAllowed@Manager@Trade@GameCore@@QEBA_NW4PlayerTypes@3@HH@Z", 0x38f5d0 };
        return f(this, a0, a1, a2);
    }

    // 0x390040  PlayerTypes) const
    bool IsWaterRouteAllowed(GameCore::PlayerTypes a0) const {
        static Civ6SDK::GameCoreFunction<bool(__fastcall*)(const GameCore::Trade::Manager*, GameCore::PlayerTypes)> f{
            "?IsWaterRouteAllowed@Manager@Trade@GameCore@@QEBA_NW4PlayerTypes@3@@Z", 0x38f900 };
        return f(this, a0);
    }

    // 0x390470  Instance *)
    void OnCityDestroyed(GameCore::City::Instance* a0) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Trade::Manager*, GameCore::City::Instance*)> f{
            "?OnCityDestroyed@Manager@Trade@GameCore@@AEAAXPEAVInstance@City@3@@Z", 0x38fd30 };
        f(this, a0);
    }

    // 0x390740  Instance *)
    void OnPlayerDestroyed(GameCore::Player::Instance* a0) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Trade::Manager*, GameCore::Player::Instance*)> f{
            "?OnPlayerDestroyed@Manager@Trade@GameCore@@AEAAXPEAVInstance@Player@3@@Z", 0x390000 };
        f(this, a0);
    }

    // 0x390830  Instance *)
    void OnUnitDestroyed(GameCore::Unit::Instance* a0) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Trade::Manager*, GameCore::Unit::Instance*)> f{
            "?OnUnitDestroyed@Manager@Trade@GameCore@@AEAAXPEAVInstance@Unit@3@@Z", 0x3900f0 };
        f(this, a0);
    }

    // 0x390960  WarTypes, bool)
    void OnWarDeclared(GameCore::Player::Instance* a0, GameCore::Player::Instance* a1, GameCore::WarTypes a2, bool a3) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Trade::Manager*, GameCore::Player::Instance*, GameCore::Player::Instance*, GameCore::WarTypes, bool)> f{
            "?OnWarDeclared@Manager@Trade@GameCore@@AEAAXPEAVInstance@Player@3@0W4WarTypes@3@_N@Z", 0x390220 };
        f(this, a0, a1, a2, a3);
    }

    // 0x390C30  PlayerTypes)
    void PlunderTrader(GameCore::Unit::Instance& a0, GameCore::Unit::Instance& a1, GameCore::PlayerTypes a2) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Trade::Manager*, GameCore::Unit::Instance&, GameCore::Unit::Instance&, GameCore::PlayerTypes)> f{
            "?PlunderTrader@Manager@Trade@GameCore@@QEAAXAEAVInstance@Unit@3@0W4PlayerTypes@3@@Z", 0x3904f0 };
        f(this, a0, a1, a2);
    }

    // 0x391480  SubscribeToSignals(void)
    void SubscribeToSignals() {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Trade::Manager*)> f{
            "?SubscribeToSignals@Manager@Trade@GameCore@@AEAAXXZ", 0x391480 };
        f(this);
    }

    // 0x391750  Uninitialize(void)
    void Uninitialize() {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Trade::Manager*)> f{
            "?Uninitialize@Manager@Trade@GameCore@@UEAAXXZ", 0x391750 };
        f(this);
    }

    // 0x392020  Instance const &)
    void UpdatePathsForIdleTrader(GameCore::Unit::Instance const& a0) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Trade::Manager*, GameCore::Unit::Instance const&)> f{
            "?UpdatePathsForIdleTrader@Manager@Trade@GameCore@@QEAAXAEBVInstance@Unit@3@@Z", 0x3918e0 };
        f(this, a0);
    }
};

}  // namespace GameCore::Trade
