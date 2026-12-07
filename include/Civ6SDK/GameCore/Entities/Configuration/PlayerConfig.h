#pragma once
// ============================================================================
// Civ6SDK/Entities/Configuration/PlayerConfig.h
//
// GameCore::Configuration::Player::Instance —— 玩家配置（选项/难度相关）
//
// 签名来自 GameCore_XP2_FinalRelease.map，用 tools/rva_to_symbol.exe
// 逐个确认在 Loader 符号库中存在。只收两者都有的。
// 注释里的 0xXXXXXX 是当前版本 RVA（symdb），换版本会变，只作排查参照。
// ============================================================================

#include "Civ6SDK/GameCore/Entities/Common.h"

namespace GameCore::Configuration::Player {

class Instance {
public:
    // 0x169BB0  GetAgendaTypeID(void) const
    GameCore::AgendaTypes GetAgendaTypeID() const {
        static Civ6SDK::GameCoreFunction<GameCore::AgendaTypes(__fastcall*)(const GameCore::Configuration::Player::Instance*)> f{
            "?GetAgendaTypeID@Instance@Player@Configuration@GameCore@@QEBA?AW4AgendaTypes@4@XZ", 0x169bb0 };
        return f(this);
    }

    // 0x169C00  GetCivilizationAdjective(void) const
    char const* GetCivilizationAdjective() const {
        static Civ6SDK::GameCoreFunction<char const*(__fastcall*)(const GameCore::Configuration::Player::Instance*)> f{
            "?GetCivilizationAdjective@Instance@Player@Configuration@GameCore@@QEBAPEBDXZ", 0x169c00 };
        return f(this);
    }

    // 0x169C60  GetCivilizationDescription(void) const
    char const* GetCivilizationDescription() const {
        static Civ6SDK::GameCoreFunction<char const*(__fastcall*)(const GameCore::Configuration::Player::Instance*)> f{
            "?GetCivilizationDescription@Instance@Player@Configuration@GameCore@@QEBAPEBDXZ", 0x169c60 };
        return f(this);
    }

    // 0x169CC0  GetCivilizationLevelTypeID(void) const
    GameCore::CivilizationLevelTypes GetCivilizationLevelTypeID() const {
        static Civ6SDK::GameCoreFunction<GameCore::CivilizationLevelTypes(__fastcall*)(const GameCore::Configuration::Player::Instance*)> f{
            "?GetCivilizationLevelTypeID@Instance@Player@Configuration@GameCore@@QEBA?AW4CivilizationLevelTypes@4@XZ", 0x169cc0 };
        return f(this);
    }

    // 0x169D10  GetCivilizationLevelTypeName(void) const
    char const* GetCivilizationLevelTypeName() const {
        static Civ6SDK::GameCoreFunction<char const*(__fastcall*)(const GameCore::Configuration::Player::Instance*)> f{
            "?GetCivilizationLevelTypeName@Instance@Player@Configuration@GameCore@@QEBAPEBDXZ", 0x169d10 };
        return f(this);
    }

    // 0x169D50  GetCivilizationShortDescription(void) const
    char const* GetCivilizationShortDescription() const {
        static Civ6SDK::GameCoreFunction<char const*(__fastcall*)(const GameCore::Configuration::Player::Instance*)> f{
            "?GetCivilizationShortDescription@Instance@Player@Configuration@GameCore@@QEBAPEBDXZ", 0x169d50 };
        return f(this);
    }

    // 0x169DB0  GetCivilizationTypeID(void) const
    GameCore::CivilizationTypes GetCivilizationTypeID() const {
        static Civ6SDK::GameCoreFunction<GameCore::CivilizationTypes(__fastcall*)(const GameCore::Configuration::Player::Instance*)> f{
            "?GetCivilizationTypeID@Instance@Player@Configuration@GameCore@@QEBA?AW4CivilizationTypes@4@XZ", 0x169db0 };
        return f(this);
    }

    // 0x169E00  GetCivilizationTypeName(bool) const
    char const* GetCivilizationTypeName(bool a0) const {
        static Civ6SDK::GameCoreFunction<char const*(__fastcall*)(const GameCore::Configuration::Player::Instance*, bool)> f{
            "?GetCivilizationTypeName@Instance@Player@Configuration@GameCore@@QEBAPEBD_N@Z", 0x169e00 };
        return f(this, a0);
    }

    // 0x169E80  GetColor(void) const
    GameCore::PlayerColorTypes GetColor() const {
        static Civ6SDK::GameCoreFunction<GameCore::PlayerColorTypes(__fastcall*)(const GameCore::Configuration::Player::Instance*)> f{
            "?GetColor@Instance@Player@Configuration@GameCore@@QEBA?AW4PlayerColorTypes@4@XZ", 0x169e80 };
        return f(this);
    }

    // 0x169ED0  GetHandicapTypeID(void) const
    GameCore::HandicapTypes GetHandicapTypeID() const {
        static Civ6SDK::GameCoreFunction<GameCore::HandicapTypes(__fastcall*)(const GameCore::Configuration::Player::Instance*)> f{
            "?GetHandicapTypeID@Instance@Player@Configuration@GameCore@@QEBA?AW4HandicapTypes@4@XZ", 0x169ed0 };
        return f(this);
    }

    // 0x169F20  GetLeaderName(void) const
    char const* GetLeaderName() const {
        static Civ6SDK::GameCoreFunction<char const*(__fastcall*)(const GameCore::Configuration::Player::Instance*)> f{
            "?GetLeaderName@Instance@Player@Configuration@GameCore@@QEBAPEBDXZ", 0x169f20 };
        return f(this);
    }

    // 0x169FA0  GetLeaderRandomPoolID(void) const
    GameCore::LeaderRandomPoolTypes GetLeaderRandomPoolID() const {
        static Civ6SDK::GameCoreFunction<GameCore::LeaderRandomPoolTypes(__fastcall*)(const GameCore::Configuration::Player::Instance*)> f{
            "?GetLeaderRandomPoolID@Instance@Player@Configuration@GameCore@@QEBA?AW4LeaderRandomPoolTypes@4@XZ", 0x169fa0 };
        return f(this);
    }

    // 0x169FF0  GetLeaderTypeID(void) const
    GameCore::LeaderTypes GetLeaderTypeID() const {
        static Civ6SDK::GameCoreFunction<GameCore::LeaderTypes(__fastcall*)(const GameCore::Configuration::Player::Instance*)> f{
            "?GetLeaderTypeID@Instance@Player@Configuration@GameCore@@QEBA?AW4LeaderTypes@4@XZ", 0x169ff0 };
        return f(this);
    }

    // 0x16A040  GetLeaderTypeName(bool) const
    char const* GetLeaderTypeName(bool a0) const {
        static Civ6SDK::GameCoreFunction<char const*(__fastcall*)(const GameCore::Configuration::Player::Instance*, bool)> f{
            "?GetLeaderTypeName@Instance@Player@Configuration@GameCore@@QEBAPEBD_N@Z", 0x16a040 };
        return f(this, a0);
    }

    // 0x16A0C0  GetNickName(void) const
    char const* GetNickName() const {
        static Civ6SDK::GameCoreFunction<char const*(__fastcall*)(const GameCore::Configuration::Player::Instance*)> f{
            "?GetNickName@Instance@Player@Configuration@GameCore@@QEBAPEBDXZ", 0x16a0c0 };
        return f(this);
    }

    // 0x16A120  GetPlayerName(void) const
    char const* GetPlayerName() const {
        static Civ6SDK::GameCoreFunction<char const*(__fastcall*)(const GameCore::Configuration::Player::Instance*)> f{
            "?GetPlayerName@Instance@Player@Configuration@GameCore@@QEBAPEBDXZ", 0x16a120 };
        return f(this);
    }

    // 0x16A1B0  GetSlotName(void) const
    char const* GetSlotName() const {
        static Civ6SDK::GameCoreFunction<char const*(__fastcall*)(const GameCore::Configuration::Player::Instance*)> f{
            "?GetSlotName@Instance@Player@Configuration@GameCore@@QEBAPEBDXZ", 0x16a1b0 };
        return f(this);
    }

    // 0x16A2A0  GetSlotStatus(void) const
    GameCore::SlotStatus GetSlotStatus() const {
        static Civ6SDK::GameCoreFunction<GameCore::SlotStatus(__fastcall*)(const GameCore::Configuration::Player::Instance*)> f{
            "?GetSlotStatus@Instance@Player@Configuration@GameCore@@QEBA?AW4SlotStatus@4@XZ", 0x16a2a0 };
        return f(this);
    }

    // 0x16A2F0  GetStartingEraTypeID(void) const
    GameCore::EraTypes GetStartingEraTypeID() const {
        static Civ6SDK::GameCoreFunction<GameCore::EraTypes(__fastcall*)(const GameCore::Configuration::Player::Instance*)> f{
            "?GetStartingEraTypeID@Instance@Player@Configuration@GameCore@@QEBA?AW4EraTypes@4@XZ", 0x16a2f0 };
        return f(this);
    }

    // 0x16A350  GetStartingEraTypeName(bool) const
    char const* GetStartingEraTypeName(bool a0) const {
        static Civ6SDK::GameCoreFunction<char const*(__fastcall*)(const GameCore::Configuration::Player::Instance*, bool)> f{
            "?GetStartingEraTypeName@Instance@Player@Configuration@GameCore@@QEBAPEBD_N@Z", 0x16a350 };
        return f(this, a0);
    }

    // 0x16A430  GetTeam(void) const
    GameCore::TeamTypes GetTeam() const {
        static Civ6SDK::GameCoreFunction<GameCore::TeamTypes(__fastcall*)(const GameCore::Configuration::Player::Instance*)> f{
            "?GetTeam@Instance@Player@Configuration@GameCore@@QEBA?AW4TeamTypes@4@XZ", 0x16a430 };
        return f(this);
    }

    // 0x16BC30  IsAlive(void) const
    bool IsAlive() const {
        static Civ6SDK::GameCoreFunction<bool(__fastcall*)(const GameCore::Configuration::Player::Instance*)> f{
            "?IsAlive@Instance@Player@Configuration@GameCore@@QEBA_NXZ", 0x16bc30 };
        return f(this);
    }

    // 0x16BC90  IsAvailable(void) const
    bool IsAvailable() const {
        static Civ6SDK::GameCoreFunction<bool(__fastcall*)(const GameCore::Configuration::Player::Instance*)> f{
            "?IsAvailable@Instance@Player@Configuration@GameCore@@QEBA_NXZ", 0x16bc90 };
        return f(this);
    }

    // 0x16BCF0  IsHidden(void) const
    bool IsHidden() const {
        static Civ6SDK::GameCoreFunction<bool(__fastcall*)(const GameCore::Configuration::Player::Instance*)> f{
            "?IsHidden@Instance@Player@Configuration@GameCore@@QEBA_NXZ", 0x16bcf0 };
        return f(this);
    }

    // 0x16BDB0  IsHuman(void) const
    bool IsHuman() const {
        static Civ6SDK::GameCoreFunction<bool(__fastcall*)(const GameCore::Configuration::Player::Instance*)> f{
            "?IsHuman@Instance@Player@Configuration@GameCore@@QEBA_NXZ", 0x16bdb0 };
        return f(this);
    }

    // 0x16A750  IsHumanRequired(void) const
    bool IsHumanRequired() const {
        static Civ6SDK::GameCoreFunction<bool(__fastcall*)(const GameCore::Configuration::Player::Instance*)> f{
            "?IsHumanRequired@Instance@Player@Configuration@GameCore@@QEBA_NXZ", 0x16a750 };
        return f(this);
    }

    // 0x16BE70  IsInUse(void) const
    bool IsInUse() const {
        static Civ6SDK::GameCoreFunction<bool(__fastcall*)(const GameCore::Configuration::Player::Instance*)> f{
            "?IsInUse@Instance@Player@Configuration@GameCore@@QEBA_NXZ", 0x16be70 };
        return f(this);
    }

    // 0x16A830  IsMajor(void) const
    bool IsMajor() const {
        static Civ6SDK::GameCoreFunction<bool(__fastcall*)(const GameCore::Configuration::Player::Instance*)> f{
            "?IsMajor@Instance@Player@Configuration@GameCore@@QEBA_NXZ", 0x16a830 };
        return f(this);
    }

    // 0x16A890  IsMinor(void) const
    bool IsMinor() const {
        static Civ6SDK::GameCoreFunction<bool(__fastcall*)(const GameCore::Configuration::Player::Instance*)> f{
            "?IsMinor@Instance@Player@Configuration@GameCore@@QEBA_NXZ", 0x16a890 };
        return f(this);
    }

    // 0x16A8F0  IsObserver(void) const
    bool IsObserver() const {
        static Civ6SDK::GameCoreFunction<bool(__fastcall*)(const GameCore::Configuration::Player::Instance*)> f{
            "?IsObserver@Instance@Player@Configuration@GameCore@@QEBA_NXZ", 0x16a8f0 };
        return f(this);
    }

    // 0x16C010  IsParticipant(void) const
    bool IsParticipant() const {
        static Civ6SDK::GameCoreFunction<bool(__fastcall*)(const GameCore::Configuration::Player::Instance*)> f{
            "?IsParticipant@Instance@Player@Configuration@GameCore@@QEBA_NXZ", 0x16c010 };
        return f(this);
    }

    // 0x16C090  SetAgendaTypeName(char const *)
    void SetAgendaTypeName(char const* a0) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Configuration::Player::Instance*, char const*)> f{
            "?SetAgendaTypeName@Instance@Player@Configuration@GameCore@@QEAAXPEBD@Z", 0x16c090 };
        f(this, a0);
    }

    // 0x16AAD0  SetAsAI(void)
    void SetAsAI() {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Configuration::Player::Instance*)> f{
            "?SetAsAI@Instance@Player@Configuration@GameCore@@QEAAXXZ", 0x16aad0 };
        f(this);
    }

    // 0x16AB40  SetAsHuman(void)
    void SetAsHuman() {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Configuration::Player::Instance*)> f{
            "?SetAsHuman@Instance@Player@Configuration@GameCore@@QEAAXXZ", 0x16ab40 };
        f(this);
    }

    // 0x16ABB0  SetCivilizationDefaults(void)
    bool SetCivilizationDefaults() {
        static Civ6SDK::GameCoreFunction<bool(__fastcall*)(GameCore::Configuration::Player::Instance*)> f{
            "?SetCivilizationDefaults@Instance@Player@Configuration@GameCore@@QEAA_NXZ", 0x16abb0 };
        return f(this);
    }

    // 0x16B1A0  SetCivilizationLevelTypeName(char const *)
    void SetCivilizationLevelTypeName(char const* a0) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Configuration::Player::Instance*, char const*)> f{
            "?SetCivilizationLevelTypeName@Instance@Player@Configuration@GameCore@@QEAAXPEBD@Z", 0x16b1a0 };
        f(this, a0);
    }

    // 0x16B270  SetCivilizationTypeName(char const *)
    void SetCivilizationTypeName(char const* a0) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Configuration::Player::Instance*, char const*)> f{
            "?SetCivilizationTypeName@Instance@Player@Configuration@GameCore@@QEAAXPEBD@Z", 0x16b270 };
        f(this, a0);
    }

    // 0x16B3B0  HandicapTypes)
    void SetHandicapTypeID(GameCore::HandicapTypes a0) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Configuration::Player::Instance*, GameCore::HandicapTypes)> f{
            "?SetHandicapTypeID@Instance@Player@Configuration@GameCore@@QEAAXW4HandicapTypes@4@@Z", 0x16b3a0 };
        f(this, a0);
    }

    // 0x16B420  SetLeaderDefaults(void)
    bool SetLeaderDefaults() {
        static Civ6SDK::GameCoreFunction<bool(__fastcall*)(GameCore::Configuration::Player::Instance*)> f{
            "?SetLeaderDefaults@Instance@Player@Configuration@GameCore@@QEAA_NXZ", 0x16b420 };
        return f(this);
    }

    // 0x16B650  SetLeaderTypeName(char const *)
    void SetLeaderTypeName(char const* a0) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Configuration::Player::Instance*, char const*)> f{
            "?SetLeaderTypeName@Instance@Player@Configuration@GameCore@@QEAAXPEBD@Z", 0x16b650 };
        f(this, a0);
    }

    // 0x16B840  SlotStatus)
    void SetSlotStatus(GameCore::SlotStatus a0) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Configuration::Player::Instance*, GameCore::SlotStatus)> f{
            "?SetSlotStatus@Instance@Player@Configuration@GameCore@@QEAAXW4SlotStatus@4@@Z", 0x16b830 };
        f(this, a0);
    }

    // 0x16B8C0  SetStartingEraTypeName(char const *)
    void SetStartingEraTypeName(char const* a0) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Configuration::Player::Instance*, char const*)> f{
            "?SetStartingEraTypeName@Instance@Player@Configuration@GameCore@@QEAAXPEBD@Z", 0x16b8c0 };
        f(this, a0);
    }

    // 0x16B9C0  UnInitialize(void)
    void UnInitialize() {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Configuration::Player::Instance*)> f{
            "?UnInitialize@Instance@Player@Configuration@GameCore@@QEAAXXZ", 0x16b9c0 };
        f(this);
    }
};

}  // namespace GameCore::Configuration::Player
