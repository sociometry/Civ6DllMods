#pragma once
// ============================================================================
// Civ6SDK/GameCore/Managers/Climate.h
//
// GameCore::Game::Climate::Manager —— 气候系统（CO2 / 温度 / 灾害）
//
// 签名来自 GameCore_XP2_FinalRelease.map，用 tools/rva_to_symbol.exe
// 确认在 Loader 符号库中存在。只收两者都有的。
// ============================================================================

#include "Civ6SDK/GameCore/Entities/Common.h"

struct lua_State;

namespace GameCore::Game::Climate {

class Manager {
public:
    // 0x1BA910  CheckForEndingDroughts(void)
    void CheckForEndingDroughts() {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Game::Climate::Manager*)> f{
            "?CheckForEndingDroughts@Manager@Climate@Game@GameCore@@AEAAXXZ", 0x1ba910 };
        f(this);
    }

    // 0x1BAF40  ResourceUsageType)
    void ConsumeResource(GameCore::PlayerTypes a0, GameCore::ResourceTypes a1, int a2, GameCore::ResourceUsageType a3) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Game::Climate::Manager*, GameCore::PlayerTypes, GameCore::ResourceTypes, int, GameCore::ResourceUsageType)> f{
            "?ConsumeResource@Manager@Climate@Game@GameCore@@QEAAXW4PlayerTypes@4@W4ResourceTypes@4@HW4ResourceUsageType@4@@Z", 0x1bb600 };
        f(this, a0, a1, a2, a3);
    }

    // 0x1BB970  ContinueEvents(void)
    void ContinueEvents() {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Game::Climate::Manager*)> f{
            "?ContinueEvents@Manager@Climate@Game@GameCore@@QEAAXXZ", 0x1bb970 };
        f(this);
    }

    // 0x1BBB90  DoActiveOneOffs(void)
    void DoActiveOneOffs() {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Game::Climate::Manager*)> f{
            "?DoActiveOneOffs@Manager@Climate@Game@GameCore@@AEAAXXZ", 0x1bbb90 };
        f(this);
    }

    // 0x1BC3A0  DoTurn(void)
    void DoTurn() {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Game::Climate::Manager*)> f{
            "?DoTurn@Manager@Climate@Game@GameCore@@UEAAXXZ", 0x1bc3a0 };
        f(this);
    }

    // 0x1BDDB0  GetCurrentTurnDeforestationPoints(void)
    int GetCurrentTurnDeforestationPoints() {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(GameCore::Game::Climate::Manager*)> f{
            "?GetCurrentTurnDeforestationPoints@Manager@Climate@Game@GameCore@@QEAAHXZ", 0x1bddb0 };
        return f(this);
    }

    // 0x1BDC40  Instance const *, int, int) const
    int GetFloodBarrierCostMultiplier(GameCore::City::Instance const* a0, int a1, int a2) const {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(const GameCore::Game::Climate::Manager*, GameCore::City::Instance const*, int, int)> f{
            "?GetFloodBarrierCostMultiplier@Manager@Climate@Game@GameCore@@QEBAHPEBVInstance@City@4@HH@Z", 0x1be300 };
        return f(this, a0, a1, a2);
    }

    // 0x1BEED0  GetScaledWeightForMap(int) const
    int GetScaledWeightForMap(int a0) const {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(const GameCore::Game::Climate::Manager*, int)> f{
            "?GetScaledWeightForMap@Manager@Climate@Game@GameCore@@QEBAHH@Z", 0x1beed0 };
        return f(this, a0);
    }

    // 0x1BEFF0  GetStormDirection(int)
    GameCore::DirectionTypes GetStormDirection(int a0) {
        static Civ6SDK::GameCoreFunction<GameCore::DirectionTypes(__fastcall*)(GameCore::Game::Climate::Manager*, int)> f{
            "?GetStormDirection@Manager@Climate@Game@GameCore@@QEAA?AW4DirectionTypes@4@H@Z", 0x1beff0 };
        return f(this, a0);
    }

    // 0x1BF210  GetStormNearestPlayer(int)
    GameCore::PlayerTypes GetStormNearestPlayer(int a0) {
        static Civ6SDK::GameCoreFunction<GameCore::PlayerTypes(__fastcall*)(GameCore::Game::Climate::Manager*, int)> f{
            "?GetStormNearestPlayer@Manager@Climate@Game@GameCore@@QEAA?AW4PlayerTypes@4@H@Z", 0x1bf210 };
        return f(this, a0);
    }

    // 0x1BFBE0  FeatureTypes) const
    bool IsFeatureValid(GameCore::RandomEventTypes a0, GameCore::FeatureTypes a1) const {
        static Civ6SDK::GameCoreFunction<bool(__fastcall*)(const GameCore::Game::Climate::Manager*, GameCore::RandomEventTypes, GameCore::FeatureTypes)> f{
            "?IsFeatureValid@Manager@Climate@Game@GameCore@@QEBA_NW4RandomEventTypes@4@W4FeatureTypes@4@@Z", 0x1c02a0 };
        return f(this, a0, a1);
    }

    // 0x1BFE70  TerrainTypes) const
    bool IsTerrainValid(GameCore::RandomEventTypes a0, GameCore::TerrainTypes a1) const {
        static Civ6SDK::GameCoreFunction<bool(__fastcall*)(const GameCore::Game::Climate::Manager*, GameCore::RandomEventTypes, GameCore::TerrainTypes)> f{
            "?IsTerrainValid@Manager@Climate@Game@GameCore@@QEBA_NW4RandomEventTypes@4@W4TerrainTypes@4@@Z", 0x1c0530 };
        return f(this, a0, a1);
    }

    // 0x1BFF20  Instance const *) const
    bool IsValidDroughtTile(GameCore::RandomEventTypes a0, GameCore::Map::Plot::Instance const* a1) const {
        static Civ6SDK::GameCoreFunction<bool(__fastcall*)(const GameCore::Game::Climate::Manager*, GameCore::RandomEventTypes, GameCore::Map::Plot::Instance const*)> f{
            "?IsValidDroughtTile@Manager@Climate@Game@GameCore@@QEBA_NW4RandomEventTypes@4@PEBVInstance@Plot@Map@4@@Z", 0x1c05e0 };
        return f(this, a0, a1);
    }

    // 0x1BFFD0  Instance const *) const
    bool IsValidOneOffTile(GameCore::RandomEventTypes a0, GameCore::Map::Plot::Instance const* a1) const {
        static Civ6SDK::GameCoreFunction<bool(__fastcall*)(const GameCore::Game::Climate::Manager*, GameCore::RandomEventTypes, GameCore::Map::Plot::Instance const*)> f{
            "?IsValidOneOffTile@Manager@Climate@Game@GameCore@@QEBA_NW4RandomEventTypes@4@PEBVInstance@Plot@Map@4@@Z", 0x1c0690 };
        return f(this, a0, a1);
    }

    // 0x1C0750  MoveActiveStorms(void)
    void MoveActiveStorms() {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Game::Climate::Manager*)> f{
            "?MoveActiveStorms@Manager@Climate@Game@GameCore@@AEAAXXZ", 0x1c0750 };
        f(this);
    }

    // 0x1C1220  Reset(void)
    void Reset() {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Game::Climate::Manager*)> f{
            "?Reset@Manager@Climate@Game@GameCore@@UEAAXXZ", 0x1c1220 };
        f(this);
    }

    // 0x1C0B90  PlayerTypes)
    void ResetPlayerTurnResourceConsumption(GameCore::PlayerTypes a0) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Game::Climate::Manager*, GameCore::PlayerTypes)> f{
            "?ResetPlayerTurnResourceConsumption@Manager@Climate@Game@GameCore@@QEAAXW4PlayerTypes@4@@Z", 0x1c1250 };
        f(this, a0);
    }

    // 0x1C27F0  SendNotifications(void)
    void SendNotifications() {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Game::Climate::Manager*)> f{
            "?SendNotifications@Manager@Climate@Game@GameCore@@QEAAXXZ", 0x1c27f0 };
        f(this);
    }

    // 0x1C2630  PlayerTypes, int)
    void SequesterCarbon(GameCore::PlayerTypes a0, int a1) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Game::Climate::Manager*, GameCore::PlayerTypes, int)> f{
            "?SequesterCarbon@Manager@Climate@Game@GameCore@@QEAAXW4PlayerTypes@4@H@Z", 0x1c2cf0 };
        f(this, a0, a1);
    }
};

}  // namespace GameCore::Game::Climate
