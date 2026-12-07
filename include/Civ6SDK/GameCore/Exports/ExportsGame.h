#pragma once
// ============================================================================
// Civ6SDK/GameCore/Exports/ExportsGame.h
//
// GameCore::Exports::Game —— 按类型取游戏侧定义 —— 36/45 = 80%
//
// 签名来自 GameCore_XP2_FinalRelease.map，用 tools/rva_to_symbol.exe
// 确认在 Loader 符号库中存在。只收两者都有的。
// ============================================================================

#include "Civ6SDK/GameCore/Entities/Common.h"

struct lua_State;

namespace GameCore {
namespace Exports {
class Game {
public:
    // 0x596E10  Destroy()
    void Destroy() {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Exports::Game*)> f{
            "?Destroy@Game@Exports@GameCore@@MEAAXXZ", 0x596e10 };
        f(this);
    }

    // 0x597280  GetCurrentPhase(void) const)
    int GetCurrentPhase() const {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(const GameCore::Exports::Game*)> f{
            "?GetCurrentPhase@Game@Exports@GameCore@@UEBAHXZ", 0x597280 };
        return f(this);
    }

    // 0x597A90  GetCurrentTurn(void) const)
    int GetCurrentTurn() const {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(const GameCore::Exports::Game*)> f{
            "?GetCurrentTurn@Game@Exports@GameCore@@UEBAHXZ", 0x597a90 };
        return f(this);
    }

    // 0x5972b0  GetEndTurn(void) const)
    int GetEndTurn() const {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(const GameCore::Exports::Game*)> f{
            "?GetEndTurn@Game@Exports@GameCore@@UEBAHXZ", 0x5972b0 };
        return f(this);
    }

    // 0x597AD0  GetLocalPlayer(void) const)
    GameCore::PlayerTypes GetLocalPlayer() const {
        static Civ6SDK::GameCoreFunction<GameCore::PlayerTypes(__fastcall*)(const GameCore::Exports::Game*)> f{
            "?GetLocalPlayer@Game@Exports@GameCore@@UEBA?AW4PlayerTypes@3@XZ", 0x597ad0 };
        return f(this);
    }

    // 0x597420  GetMaxTurns(void) const)
    int GetMaxTurns() const {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(const GameCore::Exports::Game*)> f{
            "?GetMaxTurns@Game@Exports@GameCore@@UEBAHXZ", 0x597420 };
        return f(this);
    }

    // 0x597A50  GetPhaseTimeLimitForPlayer(enum GameCore::PlayerTypes, bool) const)
    unsigned int GetPhaseTimeLimitForPlayer(GameCore::PlayerTypes a0, bool a1) const {
        static Civ6SDK::GameCoreFunction<unsigned int(__fastcall*)(const GameCore::Exports::Game*, GameCore::PlayerTypes, bool)> f{
            "?GetPhaseTimeLimitForPlayer@Game@Exports@GameCore@@UEBAIW4PlayerTypes@3@_N@Z", 0x597a50 };
        return f(this, a0, a1);
    }

    // 0x5975a0  GetPlayerProcessingAutomation(void) const)
    GameCore::PlayerTypes GetPlayerProcessingAutomation() const {
        static Civ6SDK::GameCoreFunction<GameCore::PlayerTypes(__fastcall*)(const GameCore::Exports::Game*)> f{
            "?GetPlayerProcessingAutomation@Game@Exports@GameCore@@UEBA?AW4PlayerTypes@3@XZ", 0x5975a0 };
        return f(this);
    }

    // 0x597670  Initialize()
    void Initialize() {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Exports::Game*)> f{
            "?Initialize@Game@Exports@GameCore@@UEAAXXZ", 0x597670 };
        f(this);
    }

    // 0x597680  InitializeCache(bool))
    void InitializeCache(bool a0) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Exports::Game*, bool)> f{
            "?InitializeCache@Game@Exports@GameCore@@UEAAX_N@Z", 0x597680 };
        f(this, a0);
    }

    // 0x5976c0  IsAllowTacticalCommands(enum GameCore::PlayerTypes) const)
    bool IsAllowTacticalCommands(GameCore::PlayerTypes a0) const {
        static Civ6SDK::GameCoreFunction<bool(__fastcall*)(const GameCore::Exports::Game*, GameCore::PlayerTypes)> f{
            "?IsAllowTacticalCommands@Game@Exports@GameCore@@UEBA_NW4PlayerTypes@3@@Z", 0x5976c0 };
        return f(this, a0);
    }

    // 0x5976d0  IsHumanFirstActivated(void) const)
    bool IsHumanFirstActivated() const {
        static Civ6SDK::GameCoreFunction<bool(__fastcall*)(const GameCore::Exports::Game*)> f{
            "?IsHumanFirstActivated@Game@Exports@GameCore@@UEBA_NXZ", 0x5976d0 };
        return f(this);
    }

    // 0x5EFC0  NeedsUpdate(void) const)
    bool NeedsUpdate() const {
        static Civ6SDK::GameCoreFunction<bool(__fastcall*)(const GameCore::Exports::Game*)> f{
            "?NeedsUpdate@Game@Exports@GameCore@@UEBA_NXZ", 0x5efc0 };
        return f(this);
    }

    // 0x597700  ObserverCanSeePlayer(enum GameCore::PlayerTypes) const)
    bool ObserverCanSeePlayer(GameCore::PlayerTypes a0) const {
        static Civ6SDK::GameCoreFunction<bool(__fastcall*)(const GameCore::Exports::Game*, GameCore::PlayerTypes)> f{
            "?ObserverCanSeePlayer@Game@Exports@GameCore@@UEBA_NW4PlayerTypes@3@@Z", 0x597700 };
        return f(this, a0);
    }

    // 0x5979a0  SetMaxTurns(int))
    void SetMaxTurns(int a0) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Exports::Game*, int)> f{
            "?SetMaxTurns@Game@Exports@GameCore@@UEAAXH@Z", 0x5979a0 };
        f(this, a0);
    }

    // 0x5979d0  Uninitialize()
    void Uninitialize() {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Exports::Game*)> f{
            "?Uninitialize@Game@Exports@GameCore@@UEAAXXZ", 0x5979d0 };
        f(this);
    }

    // 0x5979E0  UninitializeCache()
    void UninitializeCache() {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Exports::Game*)> f{
            "?UninitializeCache@Game@Exports@GameCore@@UEAAXXZ", 0x5979e0 };
        f(this);
    }

    // 0x5979F0  Update()
    void Update() {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Exports::Game*)> f{
            "?Update@Game@Exports@GameCore@@UEAAXXZ", 0x5979f0 };
        f(this);
    }

    // 0x597A00  UpdateCache(bool, bool))
    void UpdateCache(bool a0, bool a1) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Exports::Game*, bool, bool)> f{
            "?UpdateCache@Game@Exports@GameCore@@UEAAX_N0@Z", 0x597a00 };
        f(this, a0, a1);
    }
};

}  // namespace Exports
}  // namespace GameCore

