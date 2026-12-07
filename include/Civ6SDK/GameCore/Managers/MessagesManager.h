#pragma once
// ============================================================================
// Civ6SDK/GameCore/Messaging/MessagesManager.h
//
// GameCore::Messages::Manager —— 消息总线（发送/订阅/分发）
//
// 签名来自 GameCore_XP2_FinalRelease.map，用 tools/rva_to_symbol.exe
// 确认在 Loader 符号库中存在。只收两者都有的。
// ============================================================================

#include "Civ6SDK/GameCore/Entities/Common.h"

namespace GameCore::Messages {

class Manager {
public:
    // 0x036950  ClearRecordingQueue(void)
    void ClearRecordingQueue() {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Messages::Manager*)> f{
            "?ClearRecordingQueue@Manager@Messages@GameCore@@SAXXZ", 0x036950 };
        f(this);
    }

    // 0x036FD0  Instance *)
    void Initialize(GameCore::Game::Instance* a0) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Messages::Manager*, GameCore::Game::Instance*)> f{
            "?Initialize@Manager@Messages@GameCore@@SAXPEAVInstance@Game@3@@Z", 0x036FD0 };
        f(this, a0);
    }

    // 0x0372F0  ProcessMessages(void)
    void ProcessMessages() {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Messages::Manager*)> f{
            "?ProcessMessages@Manager@Messages@GameCore@@SAXXZ", 0x5907D0 };
        f(this);
    }

    // 0x037F70  SetPlayback(bool)
    bool SetPlayback(bool a0) {
        static Civ6SDK::GameCoreFunction<bool(__fastcall*)(GameCore::Messages::Manager*, bool)> f{
            "?SetPlayback@Manager@Messages@GameCore@@SA_N_N@Z", 0x037F70 };
        return f(this, a0);
    }

    // 0x038060  SetRecording(bool)
    void SetRecording(bool a0) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Messages::Manager*, bool)> f{
            "?SetRecording@Manager@Messages@GameCore@@SAX_N@Z", 0x038060 };
        f(this, a0);
    }

    // 0x0380B0  Uninitialize(void)
    void Uninitialize() {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Messages::Manager*)> f{
            "?Uninitialize@Manager@Messages@GameCore@@SAXXZ", 0x0380B0 };
        f(this);
    }
};

}  // namespace GameCore::Messages
