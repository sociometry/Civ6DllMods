#pragma once
// ============================================================================
// Civ6SDK/GameCore/Managers/Emergency.h
//
// GameCore::Emergency::Manager —— 实体管理器。
//
// 签名来自 GameCore_XP2_FinalRelease.map（编译器产物），
// 并用 tools/rva_to_symbol.exe 批量确认在 Loader 符号库中存在。
// 只收两者都有的。
//
// 注释里的 0xXXXXXX 是当前版本 RVA（symdb 结果），换版本会变，
// 只作排查参照；实际调用走符号名。
// ============================================================================

#include "Civ6SDK/GameCore/Entities/Common.h"

namespace GameCore::Emergency {

class Manager {
public:
    // 0x1987c0  AttachScoreListeners(void)
    void AttachScoreListeners() {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Emergency::Manager*)> f{
            "?AttachScoreListeners@Manager@Emergency@GameCore@@AEAAXXZ", 0x1987c0 };
        f(this);
    }

    // 0x199140  EmergencyTypes, int)
    void ChangePlayerScore(GameCore::PlayerTypes a0, GameCore::PlayerTypes a1, GameCore::EmergencyTypes a2, int a3) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Emergency::Manager*, GameCore::PlayerTypes, GameCore::PlayerTypes, GameCore::EmergencyTypes, int)> f{
            "?ChangePlayerScore@Manager@Emergency@GameCore@@AEAAXW4PlayerTypes@3@0W4EmergencyTypes@3@H@Z", 0x199800 };
        f(this, a0, a1, a2, a3);
    }

    // 0x1991F0  EmergencyTypes, int)
    void ChangePlayerScore(GameCore::PlayerTypes a0, GameCore::EmergencyTypes a1, int a2) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Emergency::Manager*, GameCore::PlayerTypes, GameCore::EmergencyTypes, int)> f{
            "?ChangePlayerScore@Manager@Emergency@GameCore@@AEAAXW4PlayerTypes@3@W4EmergencyTypes@3@H@Z", 0x1998b0 };
        f(this, a0, a1, a2);
    }

    // 0x19a050  DetachScoreListeners(void)
    void DetachScoreListeners() {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Emergency::Manager*)> f{
            "?DetachScoreListeners@Manager@Emergency@GameCore@@AEAAXXZ", 0x19a050 };
        f(this);
    }

    // 0x19A240  DoTurn(void)
    void DoTurn() {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Emergency::Manager*)> f{
            "?DoTurn@Manager@Emergency@GameCore@@UEAAXXZ", 0x19a240 };
        f(this);
    }

    // 0x19B240  EmergencyTypes &) const
    bool GetNextEmergencyThatNeedsPlayerAttention(GameCore::PlayerTypes a0, GameCore::PlayerTypes& a1, GameCore::EmergencyTypes& a2) const {
        static Civ6SDK::GameCoreFunction<bool(__fastcall*)(const GameCore::Emergency::Manager*, GameCore::PlayerTypes, GameCore::PlayerTypes&, GameCore::EmergencyTypes&)> f{
            "?GetNextEmergencyThatNeedsPlayerAttention@Manager@Emergency@GameCore@@QEBA_NW4PlayerTypes@3@AEAW443@AEAW4EmergencyTypes@3@@Z", 0x19b900 };
        return f(this, a0, a1, a2);
    }

    // 0x19C950  Instance *)
    void OnPlayerDestroyed(GameCore::Player::Instance* a0) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Emergency::Manager*, GameCore::Player::Instance*)> f{
            "?OnPlayerDestroyed@Manager@Emergency@GameCore@@AEAAXPEAVInstance@Player@3@@Z", 0x19d010 };
        f(this, a0);
    }

    // 0x19CAA0  Instance *)
    void OnPlayerTurnStarted(GameCore::Player::Instance* a0) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Emergency::Manager*, GameCore::Player::Instance*)> f{
            "?OnPlayerTurnStarted@Manager@Emergency@GameCore@@AEAAXPEAVInstance@Player@3@@Z", 0x19d160 };
        f(this, a0);
    }

    // 0x19CC60  EmergencyTypes)
    void RejectEmergency(GameCore::PlayerTypes a0, GameCore::PlayerTypes a1, GameCore::EmergencyTypes a2) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Emergency::Manager*, GameCore::PlayerTypes, GameCore::PlayerTypes, GameCore::EmergencyTypes)> f{
            "?RejectEmergency@Manager@Emergency@GameCore@@QEAAXW4PlayerTypes@3@0W4EmergencyTypes@3@@Z", 0x19d320 };
        f(this, a0, a1, a2);
    }

    // 0x1A04E0  Uninitialize(void)
    void Uninitialize() {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Emergency::Manager*)> f{
            "?Uninitialize@Manager@Emergency@GameCore@@UEAAXXZ", 0x1a04e0 };
        f(this);
    }
};

}  // namespace GameCore::Emergency
