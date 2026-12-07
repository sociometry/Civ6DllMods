#pragma once
// ============================================================================
// Civ6SDK/GameCore/Entities/Player/PlayerProcessor.h
//
// GameCore::Player::Processor —— 玩家处理器 —— 28/40 = 70%
//
// 签名来自 GameCore_XP2_FinalRelease.map，用 tools/rva_to_symbol.exe
// 确认在 Loader 符号库中存在。只收两者都有的。
// ============================================================================

#include "Civ6SDK/GameCore/Entities/Common.h"

struct lua_State;

namespace GameCore {
namespace Player {
class Processor {
public:
    // 0x05C180  AnyNeedTurnActivate()
    static bool AnyNeedTurnActivate() {
        static Civ6SDK::GameCoreFunction<bool(__fastcall*)(void)> f{
            "?AnyNeedTurnActivate@Processor@Player@GameCore@@SA_NXZ", 0x05C180 };
        return f();
    }

    // 0x05C1E0  BeginPhase()
    static void BeginPhase() {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(void)> f{
            "?BeginPhase@Processor@Player@GameCore@@SAXXZ", 0x05C1E0 };
        f();
    }

    // 0x05C2D0  BeginTurn()
    static void BeginTurn() {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(void)> f{
            "?BeginTurn@Processor@Player@GameCore@@SAXXZ", 0x05C2D0 };
        f();
    }

    // 0x05C3C0  CountSeqHumanTurnsUntilPlayerTurn(enum GameCore::PlayerTypes, bool))
    static unsigned int CountSeqHumanTurnsUntilPlayerTurn(GameCore::PlayerTypes a0, bool a1) {
        static Civ6SDK::GameCoreFunction<unsigned int(__fastcall*)(GameCore::PlayerTypes, bool)> f{
            "?CountSeqHumanTurnsUntilPlayerTurn@Processor@Player@GameCore@@SAIW4PlayerTypes@3@_N@Z", 0x05C3C0 };
        return f(a0, a1);
    }

    // 0x05C4A0  DoAutomation(class GameCore::Player::Instance &))
    static void DoAutomation(GameCore::Player::Instance& a0) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Player::Instance&)> f{
            "?DoAutomation@Processor@Player@GameCore@@SAXAEAVInstance@23@@Z", 0x05C4A0 };
        f(a0);
    }

    // 0x05CA10  DoTurn(class GameCore::Player::Instance &))
    static void DoTurn(GameCore::Player::Instance& a0) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Player::Instance&)> f{
            "?DoTurn@Processor@Player@GameCore@@KAXAEAVInstance@23@@Z", 0x05CA10 };
        f(a0);
    }

    // 0x05CA80  DoTurnActivate(class GameCore::Player::Instance &))
    static void DoTurnActivate(GameCore::Player::Instance& a0) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Player::Instance&)> f{
            "?DoTurnActivate@Processor@Player@GameCore@@KAXAEAVInstance@23@@Z", 0x05CA80 };
        f(a0);
    }

    // 0x05CB00  DoTurnDeactivate(class GameCore::Player::Instance &))
    static void DoTurnDeactivate(GameCore::Player::Instance& a0) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Player::Instance&)> f{
            "?DoTurnDeactivate@Processor@Player@GameCore@@SAXAEAVInstance@23@@Z", 0x05CB00 };
        f(a0);
    }

    // 0x05CB90  EndPhase()
    static void EndPhase() {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(void)> f{
            "?EndPhase@Processor@Player@GameCore@@SAXXZ", 0x05CB90 };
        f();
    }

    // 0x05CBC0  EndTurn()
    static void EndTurn() {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(void)> f{
            "?EndTurn@Processor@Player@GameCore@@SAXXZ", 0x05CBC0 };
        f();
    }

    // 0x05CCD0  GetActiveHumanPlayerCount()
    static unsigned int GetActiveHumanPlayerCount() {
        static Civ6SDK::GameCoreFunction<unsigned int(__fastcall*)(void)> f{
            "?GetActiveHumanPlayerCount@Processor@Player@GameCore@@SAIXZ", 0x05CCD0 };
        return f();
    }

    // 0x05CD70  GetPhaseTimeLimitForPlayer(enum GameCore::PlayerTypes, bool))
    static unsigned int GetPhaseTimeLimitForPlayer(GameCore::PlayerTypes a0, bool a1) {
        static Civ6SDK::GameCoreFunction<unsigned int(__fastcall*)(GameCore::PlayerTypes, bool)> f{
            "?GetPhaseTimeLimitForPlayer@Processor@Player@GameCore@@SAIW4PlayerTypes@3@_N@Z", 0x05CD70 };
        return f(a0, a1);
    }

    // 0x05CEE0  GetUnprocessedAutomationCount(bool))
    static unsigned int GetUnprocessedAutomationCount(bool a0) {
        static Civ6SDK::GameCoreFunction<unsigned int(__fastcall*)(bool)> f{
            "?GetUnprocessedAutomationCount@Processor@Player@GameCore@@SAI_N@Z", 0x05CEE0 };
        return f(a0);
    }

    // 0x05D2C0  NeedsSequentialActivate(class GameCore::Player::Instance const &))
    static bool NeedsSequentialActivate(GameCore::Player::Instance const& a0) {
        static Civ6SDK::GameCoreFunction<bool(__fastcall*)(GameCore::Player::Instance const&)> f{
            "?NeedsSequentialActivate@Processor@Player@GameCore@@SA_NAEBVInstance@23@@Z", 0x05D2C0 };
        return f(a0);
    }

    // 0x05D310  NeedsSimultaneousActivate(class GameCore::Player::Instance const &))
    static bool NeedsSimultaneousActivate(GameCore::Player::Instance const& a0) {
        static Civ6SDK::GameCoreFunction<bool(__fastcall*)(GameCore::Player::Instance const&)> f{
            "?NeedsSimultaneousActivate@Processor@Player@GameCore@@SA_NAEBVInstance@23@@Z", 0x05D310 };
        return f(a0);
    }

    // 0x05D3C0  PlayerTypeChanged(enum GameCore::PlayerTypes))
    static void PlayerTypeChanged(GameCore::PlayerTypes a0) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::PlayerTypes)> f{
            "?PlayerTypeChanged@Processor@Player@GameCore@@SAXW4PlayerTypes@3@@Z", 0x05D3C0 };
        f(a0);
    }

    // 0x05DB70  SetPlayerRevived(class GameCore::Player::Instance &))
    static void SetPlayerRevived(GameCore::Player::Instance& a0) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Player::Instance&)> f{
            "?SetPlayerRevived@Processor@Player@GameCore@@SAXAEAVInstance@23@@Z", 0x05DB70 };
        f(a0);
    }

    // 0x05DC30  SetSimultaneousTurns(enum GameCore::PlayerTypes, bool))
    static void SetSimultaneousTurns(GameCore::PlayerTypes a0, bool a1) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::PlayerTypes, bool)> f{
            "?SetSimultaneousTurns@Processor@Player@GameCore@@SAXW4PlayerTypes@3@_N@Z", 0x05DC30 };
        f(a0, a1);
    }

    // 0x05DE40  SetTurnActive(class GameCore::Player::Instance &, bool))
    static void SetTurnActive(GameCore::Player::Instance& a0, bool a1) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Player::Instance&, bool)> f{
            "?SetTurnActive@Processor@Player@GameCore@@SAXAEAVInstance@23@_N@Z", 0x05DE40 };
        f(a0, a1);
    }

    // 0x05E2D0  Update(class GameCore::Player::Instance &))
    static void Update(GameCore::Player::Instance& a0) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Player::Instance&)> f{
            "?Update@Processor@Player@GameCore@@SAXAEAVInstance@23@@Z", 0x05E2D0 };
        f(a0);
    }

    // 0x05E410  UpdateEndTurnBlockingState(class GameCore::Player::Instance &))
    static void UpdateEndTurnBlockingState(GameCore::Player::Instance& a0) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Player::Instance&)> f{
            "?UpdateEndTurnBlockingState@Processor@Player@GameCore@@SAXAEAVInstance@23@@Z", 0x05E410 };
        f(a0);
    }
};

}  // namespace Player
}  // namespace GameCore

