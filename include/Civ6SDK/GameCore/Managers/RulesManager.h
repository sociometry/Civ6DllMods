#pragma once
// ============================================================================
// Civ6SDK/Managers/RulesManager.h
//
// GameCore::Rules::Manager —— 规则管理器（规则集入口）
//
// 签名来自 GameCore_XP2_FinalRelease.map，用 tools/rva_to_symbol.exe
// 确认在 Loader 符号库中存在。只收两者都有的。
// 注释里的 0xXXXXXX 是当前版本 RVA（symdb），换版本会变，只作排查参照。
// ============================================================================

#include "Civ6SDK/GameCore/Entities/Common.h"

namespace GameCore::Rules {

class Manager {
public:
    // 0x065570  Create(void)
    void Create() {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Rules::Manager*)> f{
            "?Create@Manager@Rules@GameCore@@SAXXZ", 0x065570 };
        f(this);
    }

    // 0x0655F0  CreateRules(void)
    void CreateRules() {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Rules::Manager*)> f{
            "?CreateRules@Manager@Rules@GameCore@@MEAAXXZ", 0x0655F0 };
        f(this);
    }

    // 0x065690  Initialize(void)
    void Initialize() {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Rules::Manager*)> f{
            "?Initialize@Manager@Rules@GameCore@@UEAAXXZ", 0x065690 };
        f(this);
    }

    // 0x0656B0  InitializePostLoad(void)
    void InitializePostLoad() {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Rules::Manager*)> f{
            "?InitializePostLoad@Manager@Rules@GameCore@@UEAAXXZ", 0x0656B0 };
        f(this);
    }

    // 0x0656F0  InitializeRules(void)
    void InitializeRules() {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Rules::Manager*)> f{
            "?InitializeRules@Manager@Rules@GameCore@@MEAAXXZ", 0x0656F0 };
        f(this);
    }

    // 0x065CE0  UninitializeRules(void) —— 新版官方改名 Uninitialize→UninitializeRules（vtable 槽 10 实证）
    void UninitializeRules() {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Rules::Manager*)> f{
            "?UninitializeRules@Manager@Rules@GameCore@@MEAAXXZ", 0x065CE0 };
        f(this);
    }

    // 0x065CE0  UninitializeRules(void)
    void UninitializeRules() {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Rules::Manager*)> f{
            "?UninitializeRules@Manager@Rules@GameCore@@MEAAXXZ", 0x065CE0 };
        f(this);
    }
};

}  // namespace GameCore::Rules
