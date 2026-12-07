#pragma once
// ============================================================================
// Civ6SDK/Entities/Configuration/GameConfig.h
//
// GameCore::Configuration::Game::Instance —— 游戏配置（难度/速度/选项）
//
// 签名来自 GameCore_XP2_FinalRelease.map，用 tools/rva_to_symbol.exe
// 确认在 Loader 符号库中存在。只收两者都有的。
// 注释里的 0xXXXXXX 是当前版本 RVA（symdb），换版本会变，只作排查参照。
// ============================================================================

#include "Civ6SDK/GameCore/Entities/Common.h"

namespace GameCore::Configuration::Game {

class Instance {
public:
    // 0x164330  AllocateMap(void)
    void AllocateMap() {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Configuration::Game::Instance*)> f{
            "?AllocateMap@Instance@Game@Configuration@GameCore@@IEAAXXZ", 0x164330 };
        f(this);
    }

    // 0x164810  GetCalendarType(void) const
    GameCore::CalendarTypes GetCalendarType() const {
        static Civ6SDK::GameCoreFunction<GameCore::CalendarTypes(__fastcall*)(const GameCore::Configuration::Game::Instance*)> f{
            "?GetCalendarType@Instance@Game@Configuration@GameCore@@QEBA?AW4CalendarTypes@4@XZ", 0x164810 };
        return f(this);
    }

    // 0x164A30  GetFirstAvailablePlayer(void) const
    GameCore::PlayerTypes GetFirstAvailablePlayer() const {
        static Civ6SDK::GameCoreFunction<GameCore::PlayerTypes(__fastcall*)(const GameCore::Configuration::Game::Instance*)> f{
            "?GetFirstAvailablePlayer@Instance@Game@Configuration@GameCore@@QEBA?AW4PlayerTypes@4@XZ", 0x164a30 };
        return f(this);
    }

    // 0x164A80  GetFirstNotInUsePlayer(void) const
    GameCore::PlayerTypes GetFirstNotInUsePlayer() const {
        static Civ6SDK::GameCoreFunction<GameCore::PlayerTypes(__fastcall*)(const GameCore::Configuration::Game::Instance*)> f{
            "?GetFirstNotInUsePlayer@Instance@Game@Configuration@GameCore@@QEBA?AW4PlayerTypes@4@XZ", 0x164a80 };
        return f(this);
    }

    // 0x164B20  GetGameSpeedType(void) const
    GameCore::GameSpeedTypes GetGameSpeedType() const {
        static Civ6SDK::GameCoreFunction<GameCore::GameSpeedTypes(__fastcall*)(const GameCore::Configuration::Game::Instance*)> f{
            "?GetGameSpeedType@Instance@Game@Configuration@GameCore@@QEBA?AW4GameSpeedTypes@4@XZ", 0x164b20 };
        return f(this);
    }

    // 0x164B70  GetHandicapType(void) const
    GameCore::HandicapTypes GetHandicapType() const {
        static Civ6SDK::GameCoreFunction<GameCore::HandicapTypes(__fastcall*)(const GameCore::Configuration::Game::Instance*)> f{
            "?GetHandicapType@Instance@Game@Configuration@GameCore@@QEBA?AW4HandicapTypes@4@XZ", 0x164b70 };
        return f(this);
    }

    // 0x164BC0  GetHiddenPlayerCount(void) const
    unsigned int GetHiddenPlayerCount() const {
        static Civ6SDK::GameCoreFunction<unsigned int(__fastcall*)(const GameCore::Configuration::Game::Instance*)> f{
            "?GetHiddenPlayerCount@Instance@Game@Configuration@GameCore@@QEBAIXZ", 0x164bc0 };
        return f(this);
    }

    // 0x164C20  GetLastTurnPhaseType(void) const
    GameCore::TurnPhaseTypes GetLastTurnPhaseType() const {
        static Civ6SDK::GameCoreFunction<GameCore::TurnPhaseTypes(__fastcall*)(const GameCore::Configuration::Game::Instance*)> f{
            "?GetLastTurnPhaseType@Instance@Game@Configuration@GameCore@@QEBA?AW4TurnPhaseTypes@4@XZ", 0x164c20 };
        return f(this);
    }

    // 0x164C80  GetMaxTurns(void) const
    int GetMaxTurns() const {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(const GameCore::Configuration::Game::Instance*)> f{
            "?GetMaxTurns@Instance@Game@Configuration@GameCore@@QEBAHXZ", 0x164c80 };
        return f(this);
    }

    // 0x164CD0  GetParticipatingPlayerCount(bool) const
    unsigned int GetParticipatingPlayerCount(bool a0) const {
        static Civ6SDK::GameCoreFunction<unsigned int(__fastcall*)(const GameCore::Configuration::Game::Instance*, bool)> f{
            "?GetParticipatingPlayerCount@Instance@Game@Configuration@GameCore@@QEBAI_N@Z", 0x164cd0 };
        return f(this, a0);
    }

    // 0x164D70  GetRealism(void) const
    GameCore::RealismSettingTypes GetRealism() const {
        static Civ6SDK::GameCoreFunction<GameCore::RealismSettingTypes(__fastcall*)(const GameCore::Configuration::Game::Instance*)> f{
            "?GetRealism@Instance@Game@Configuration@GameCore@@QEBA?AW4RealismSettingTypes@4@XZ", 0x164d70 };
        return f(this);
    }

    // 0x164FA0  GetRuleSet(void) const
    char const* GetRuleSet() const {
        static Civ6SDK::GameCoreFunction<char const*(__fastcall*)(const GameCore::Configuration::Game::Instance*)> f{
            "?GetRuleSet@Instance@Game@Configuration@GameCore@@QEBAPEBDXZ", 0x164fa0 };
        return f(this);
    }

    // 0x164FE0  GetStartEra(void) const
    GameCore::EraTypes GetStartEra() const {
        static Civ6SDK::GameCoreFunction<GameCore::EraTypes(__fastcall*)(const GameCore::Configuration::Game::Instance*)> f{
            "?GetStartEra@Instance@Game@Configuration@GameCore@@QEBA?AW4EraTypes@4@XZ", 0x164fe0 };
        return f(this);
    }

    // 0x165030  GetStartTurn(void) const
    int GetStartTurn() const {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(const GameCore::Configuration::Game::Instance*)> f{
            "?GetStartTurn@Instance@Game@Configuration@GameCore@@QEBAHXZ", 0x165030 };
        return f(this);
    }

    // 0x165080  GetStartYear(void) const
    int GetStartYear() const {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(const GameCore::Configuration::Game::Instance*)> f{
            "?GetStartYear@Instance@Game@Configuration@GameCore@@QEBAHXZ", 0x165080 };
        return f(this);
    }

    // 0x1650D0  GetSyncRandomSeed(void) const
    unsigned int GetSyncRandomSeed() const {
        static Civ6SDK::GameCoreFunction<unsigned int(__fastcall*)(const GameCore::Configuration::Game::Instance*)> f{
            "?GetSyncRandomSeed@Instance@Game@Configuration@GameCore@@QEBAIXZ", 0x1650d0 };
        return f(this);
    }

    // 0x165430  TeamTypes) const
    std::string GetTeamName(GameCore::TeamTypes a0) const {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(const GameCore::Configuration::Game::Instance*, GameCore::TeamTypes, std::string*)> f{
            "?GetTeamName@Instance@Game@Configuration@GameCore@@QEBA?AVString@Localization@@W4TeamTypes@4@@Z", 0x165420 };
        std::string out{};
        f(this, a0, &out);
        return out;
    }

    // 0x1654A0  GetTurnLimitType(void) const
    GameCore::TurnLimitTypes GetTurnLimitType() const {
        static Civ6SDK::GameCoreFunction<GameCore::TurnLimitTypes(__fastcall*)(const GameCore::Configuration::Game::Instance*)> f{
            "?GetTurnLimitType@Instance@Game@Configuration@GameCore@@QEBA?AW4TurnLimitTypes@4@XZ", 0x1654a0 };
        return f(this);
    }

    // 0x1654f0  GetTurnPhaseType(void) const
    GameCore::TurnPhaseTypes GetTurnPhaseType() const {
        static Civ6SDK::GameCoreFunction<GameCore::TurnPhaseTypes(__fastcall*)(const GameCore::Configuration::Game::Instance*)> f{
            "?GetTurnPhaseType@Instance@Game@Configuration@GameCore@@QEBA?AW4TurnPhaseTypes@4@XZ", 0x1654f0 };
        return f(this);
    }

    // 0x1655D0  GetTurnTimerType(void) const
    GameCore::TurnTimerTypes GetTurnTimerType() const {
        static Civ6SDK::GameCoreFunction<GameCore::TurnTimerTypes(__fastcall*)(const GameCore::Configuration::Game::Instance*)> f{
            "?GetTurnTimerType@Instance@Game@Configuration@GameCore@@QEBA?AW4TurnTimerTypes@4@XZ", 0x1655d0 };
        return f(this);
    }

    // 0x165620  HasStartYear(void) const
    bool HasStartYear() const {
        static Civ6SDK::GameCoreFunction<bool(__fastcall*)(const GameCore::Configuration::Game::Instance*)> f{
            "?HasStartYear@Instance@Game@Configuration@GameCore@@QEBA_NXZ", 0x165620 };
        return f(this);
    }

    // 0x165650  Initialize(void)
    void Initialize() {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Configuration::Game::Instance*)> f{
            "?Initialize@Instance@Game@Configuration@GameCore@@IEAAXXZ", 0x165650 };
        f(this);
    }

    // 0x165720  InitializeGameVariants(void)
    void InitializeGameVariants() {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Configuration::Game::Instance*)> f{
            "?InitializeGameVariants@Instance@Game@Configuration@GameCore@@IEAAXXZ", 0x165720 };
        f(this);
    }

    // 0x1657E0  IsAnyMultiplayer(void) const
    bool IsAnyMultiplayer() const {
        static Civ6SDK::GameCoreFunction<bool(__fastcall*)(const GameCore::Configuration::Game::Instance*)> f{
            "?IsAnyMultiplayer@Instance@Game@Configuration@GameCore@@QEBA_NXZ", 0x1657e0 };
        return f(this);
    }

    // 0x165840  IsHotseat(void) const
    bool IsHotseat() const {
        static Civ6SDK::GameCoreFunction<bool(__fastcall*)(const GameCore::Configuration::Game::Instance*)> f{
            "?IsHotseat@Instance@Game@Configuration@GameCore@@QEBA_NXZ", 0x165840 };
        return f(this);
    }

    // 0x1658A0  IsNetworkMultiplayer(void) const
    bool IsNetworkMultiplayer() const {
        static Civ6SDK::GameCoreFunction<bool(__fastcall*)(const GameCore::Configuration::Game::Instance*)> f{
            "?IsNetworkMultiplayer@Instance@Game@Configuration@GameCore@@QEBA_NXZ", 0x1658a0 };
        return f(this);
    }

    // 0x165910  IsPlayByCloud(void) const
    bool IsPlayByCloud() const {
        static Civ6SDK::GameCoreFunction<bool(__fastcall*)(const GameCore::Configuration::Game::Instance*)> f{
            "?IsPlayByCloud@Instance@Game@Configuration@GameCore@@QEBA_NXZ", 0x165910 };
        return f(this);
    }

    // 0x165970  IsQuickMovement(void) const
    bool IsQuickMovement() const {
        static Civ6SDK::GameCoreFunction<bool(__fastcall*)(const GameCore::Configuration::Game::Instance*)> f{
            "?IsQuickMovement@Instance@Game@Configuration@GameCore@@QEBA_NXZ", 0x165970 };
        return f(this);
    }

    // 0x1659F0  IsSynchronousMultiplayer(void) const
    bool IsSynchronousMultiplayer() const {
        static Civ6SDK::GameCoreFunction<bool(__fastcall*)(const GameCore::Configuration::Game::Instance*)> f{
            "?IsSynchronousMultiplayer@Instance@Game@Configuration@GameCore@@QEBA_NXZ", 0x1659f0 };
        return f(this);
    }

    // 0x165A90  IsWorldBuilderEditor(void) const
    bool IsWorldBuilderEditor() const {
        static Civ6SDK::GameCoreFunction<bool(__fastcall*)(const GameCore::Configuration::Game::Instance*)> f{
            "?IsWorldBuilderEditor@Instance@Game@Configuration@GameCore@@QEBA_NXZ", 0x165a90 };
        return f(this);
    }

    // 0x165B70  EraTypes)
    void SetStartEra(GameCore::EraTypes a0) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Configuration::Game::Instance*, GameCore::EraTypes)> f{
            "?SetStartEra@Instance@Game@Configuration@GameCore@@QEAAXW4EraTypes@4@@Z", 0x165b60 };
        f(this, a0);
    }

    // 0x165BB0  UpdateMissingTeams(void)
    void UpdateMissingTeams() {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Configuration::Game::Instance*)> f{
            "?UpdateMissingTeams@Instance@Game@Configuration@GameCore@@QEAAXXZ", 0x165bb0 };
        f(this);
    }

    // 0x165C70  UpdatePlayerLists(void)
    void UpdatePlayerLists() {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Configuration::Game::Instance*)> f{
            "?UpdatePlayerLists@Instance@Game@Configuration@GameCore@@QEAAXXZ", 0x165c70 };
        f(this);
    }
};

}  // namespace GameCore::Configuration::Game
