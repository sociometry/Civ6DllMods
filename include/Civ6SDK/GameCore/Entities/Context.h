#pragma once
// ============================================================================
// Civ6SDK/Entities/Context.h
//
// GameCore::Context::Instance —— 全局上下文（存档/回合/事件总线）
//
// 签名来自 GameCore_XP2_FinalRelease.map，用 tools/rva_to_symbol.exe
// 确认在 Loader 符号库中存在。只收两者都有的。
// 注释里的 0xXXXXXX 是当前版本 RVA（symdb），换版本会变，只作排查参照。
// ============================================================================

#include "Civ6SDK/GameCore/Entities/Common.h"

namespace GameCore::Context {

class Instance {
public:
    // 0x0459F0  CreateGame(void)
    GameCore::Game::Instance* CreateGame() {
        static Civ6SDK::GameCoreFunction<GameCore::Game::Instance*(__fastcall*)(GameCore::Context::Instance*)> f{
            "?CreateGame@Instance@Context@GameCore@@MEAAPEAV1Game@3@XZ", 0x0459F0 };
        return f(this);
    }

    // 0x045D90  Initialize(void)
    bool Initialize() {
        static Civ6SDK::GameCoreFunction<bool(__fastcall*)(GameCore::Context::Instance*)> f{
            "?Initialize@Instance@Context@GameCore@@UEAA_NXZ", 0x045D90 };
        return f(this);
    }

    // 0x045F20  InitializeExistingGame(void)
    void InitializeExistingGame() {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Context::Instance*)> f{
            "?InitializeExistingGame@Instance@Context@GameCore@@UEAAXXZ", 0x045F20 };
        f(this);
    }

    // 0x046030  InitializeSyncRandomSeed(int)
    void InitializeSyncRandomSeed(int a0) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Context::Instance*, int)> f{
            "?InitializeSyncRandomSeed@Instance@Context@GameCore@@UEAAXH@Z", 0x046030 };
        f(this, a0);
    }

    // 0x046680  RegisterAutoArchiveTypes(void)
    void RegisterAutoArchiveTypes() {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Context::Instance*)> f{
            "?RegisterAutoArchiveTypes@Instance@Context@GameCore@@IEAAXXZ", 0x046680 };
        f(this);
    }

    // 0x046A10  ShutdownGame(void)
    void ShutdownGame() {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Context::Instance*)> f{
            "?ShutdownGame@Instance@Context@GameCore@@UEAAXXZ", 0x046A10 };
        f(this);
    }

    // 0x046BE0  StartupGame(void)
    void StartupGame() {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Context::Instance*)> f{
            "?StartupGame@Instance@Context@GameCore@@UEAAXXZ", 0x046BE0 };
        f(this);
    }

    // 0x046DF0  UnRegisterAutoArchiveTypes(void)
    void UnRegisterAutoArchiveTypes() {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Context::Instance*)> f{
            "?UnRegisterAutoArchiveTypes@Instance@Context@GameCore@@IEAAXXZ", 0x046DF0 };
        f(this);
    }

    // 0x0470B0  Uninitialize(void)
    void Uninitialize() {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Context::Instance*)> f{
            "?Uninitialize@Instance@Context@GameCore@@UEAAXXZ", 0x0470B0 };
        f(this);
    }
};

}  // namespace GameCore::Context
