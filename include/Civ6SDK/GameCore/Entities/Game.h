#pragma once
// ============================================================================
// Civ6SDK/GameCore/Managers/Game.h
//
// GameCore::Game::Instance —— 实体管理器。
//
// 签名来自 GameCore_XP2_FinalRelease.map（编译器产物），
// 并用 tools/rva_to_symbol.exe 批量确认在 Loader 符号库中存在。
// 只收两者都有的。
//
// 注释里的 0xXXXXXX 是当前版本 RVA（symdb 结果），换版本会变，
// 只作排查参照；实际调用走符号名。
// ============================================================================

#include "Civ6SDK/GameCore/Entities/Common.h"

namespace GameCore::Game {

class Instance {
public:
    // 0x63CBC0  CalculateMaxTurn(void)
    int CalculateMaxTurn() {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(GameCore::Game::Instance*)> f{
            "?CalculateMaxTurn@Instance@Game@GameCore@@IEAAHXZ", 0x63cbc0 };
        return f(this);
    }

    // 0x63CC90  CreateComponents(void)
    void CreateComponents() {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Game::Instance*)> f{
            "?CreateComponents@Instance@Game@GameCore@@UEAAXXZ", 0x63cc90 };
        f(this);
    }

    // 0x63CF60  DecrementGameStateLock(void)
    unsigned int DecrementGameStateLock() {
        static Civ6SDK::GameCoreFunction<unsigned int(__fastcall*)(GameCore::Game::Instance*)> f{
            "?DecrementGameStateLock@Instance@Game@GameCore@@QEAAIXZ", 0x63cf60 };
        return f(this);
    }

    // 0x63D160  GetGameEndTurn(void) const
    int GetGameEndTurn() const {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(const GameCore::Game::Instance*)> f{
            "?GetGameEndTurn@Instance@Game@GameCore@@QEBAHXZ", 0x63d160 };
        return f(this);
    }

    // 0x63D220  IncrementGameStateLock(void)
    unsigned int IncrementGameStateLock() {
        static Civ6SDK::GameCoreFunction<unsigned int(__fastcall*)(GameCore::Game::Instance*)> f{
            "?IncrementGameStateLock@Instance@Game@GameCore@@QEAAIXZ", 0x63d220 };
        return f(this);
    }

    // 0x63D270  Initialize(void)
    bool Initialize() {
        static Civ6SDK::GameCoreFunction<bool(__fastcall*)(GameCore::Game::Instance*)> f{
            "?Initialize@Instance@Game@GameCore@@QEAA_NXZ", 0x63d270 };
        return f(this);
    }

    // 0x63D630  InitializeLocalPlayer(void)
    void InitializeLocalPlayer() {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Game::Instance*)> f{
            "?InitializeLocalPlayer@Instance@Game@GameCore@@QEAAXXZ", 0x63d630 };
        f(this);
    }

    // 0x63D7A0  InitializeVisualState(void)
    bool InitializeVisualState() {
        static Civ6SDK::GameCoreFunction<bool(__fastcall*)(GameCore::Game::Instance*)> f{
            "?InitializeVisualState@Instance@Game@GameCore@@QEAA_NXZ", 0x63d7a0 };
        return f(this);
    }

    // 0x63D990  IsAiProcessing(void) const
    bool IsAiProcessing() const {
        static Civ6SDK::GameCoreFunction<bool(__fastcall*)(const GameCore::Game::Instance*)> f{
            "?IsAiProcessing@Instance@Game@GameCore@@QEBA_NXZ", 0x63d990 };
        return f(this);
    }

    // 0x63DF00  RegisterComponents(void)
    void RegisterComponents() {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Game::Instance*)> f{
            "?RegisterComponents@Instance@Game@GameCore@@UEAAXXZ", 0x63df00 };
        f(this);
    }

    // 0x63DF20  Reset(void)
    void Reset() {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Game::Instance*)> f{
            "?Reset@Instance@Game@GameCore@@QEAAXXZ", 0x63df20 };
        f(this);
    }

    // 0x63DF50  RestoreVisibility(void)
    bool RestoreVisibility() {
        static Civ6SDK::GameCoreFunction<bool(__fastcall*)(GameCore::Game::Instance*)> f{
            "?RestoreVisibility@Instance@Game@GameCore@@QEAA_NXZ", 0x63df50 };
        return f(this);
    }

    // 0x63DF70  RestoreVisualState(void)
    bool RestoreVisualState() {
        static Civ6SDK::GameCoreFunction<bool(__fastcall*)(GameCore::Game::Instance*)> f{
            "?RestoreVisualState@Instance@Game@GameCore@@QEAA_NXZ", 0x63df70 };
        return f(this);
    }

    // 0x63E160  SetPaused(bool)
    void SetPaused(bool a0) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Game::Instance*, bool)> f{
            "?SetPaused@Instance@Game@GameCore@@QEAAX_N@Z", 0x63e160 };
        f(this, a0);
    }

    // 0x63E130  PlayerTypes)
    bool SwapVisibility(GameCore::PlayerTypes a0) {
        static Civ6SDK::GameCoreFunction<bool(__fastcall*)(GameCore::Game::Instance*, GameCore::PlayerTypes)> f{
            "?SwapVisibility@Instance@Game@GameCore@@QEAA_NW4PlayerTypes@3@@Z", 0x63e1b0 };
        return f(this, a0);
    }

    // 0x63E1E0  Uninitialize(void)
    void Uninitialize() {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Game::Instance*)> f{
            "?Uninitialize@Instance@Game@GameCore@@QEAAXXZ", 0x63e1e0 };
        f(this);
    }

    // 0x63E360  Update(void)
    void Update() {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Game::Instance*)> f{
            "?Update@Instance@Game@GameCore@@QEAAXXZ", 0x63e360 };
        f(this);
    }

    // 0x6D6440  SetCurrentGameTurn(int)
    void SetCurrentGameTurn(int a0) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Game::Instance*, int)> f{
            "?SetCurrentGameTurn@Instance@Game@GameCore@@QEAAXH@Z", 0x6d6440 };
        f(this, a0);
    }

    // 0x6D6470  SetRandomSeed(unsigned int)
    void SetRandomSeed(unsigned int a0) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Game::Instance*, unsigned int)> f{
            "?SetRandomSeed@Instance@Game@GameCore@@QEAAXI@Z", 0x6d6470 };
        f(this, a0);
    }
};

}  // namespace GameCore::Game