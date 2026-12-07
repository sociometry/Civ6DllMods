#pragma once
// ============================================================================
// Civ6SDK/GameCore/Entities/Achievements.h
//
// GameCore::Context::Achievements —— 成就系统
//
// 签名来自 GameCore_XP2_FinalRelease.map，用 tools/rva_to_symbol.exe
// 确认在 Loader 符号库中存在。只收两者都有的。
// ============================================================================

#include "Civ6SDK/GameCore/Entities/Common.h"

struct lua_State;

namespace GameCore {
namespace City {
class Instance;
}  // namespace City
}  // namespace GameCore
namespace GameCore {
namespace District {
class Instance;
}  // namespace District
}  // namespace GameCore
namespace GameCore {
namespace Player {
class Instance;
}  // namespace Player
}  // namespace GameCore
namespace GameCore {
namespace Unit {
class Instance;
}  // namespace Unit
}  // namespace GameCore

namespace GameCore {
namespace Context {
class Achievements {
public:
    // 0x16F6E0  CanUnlockAchievements()
    bool CanUnlockAchievements() {
        static Civ6SDK::GameCoreFunction<bool(__fastcall*)(GameCore::Context::Achievements*)> f{
            "?CanUnlockAchievements@Achievements@Context@GameCore@@IEAA_NXZ", 0x16f6e0 };
        return f(this);
    }

    // 0x16FB20  Check_VictoryDifficultyAchievements(enum GameCore::PlayerTypes))
    void Check_VictoryDifficultyAchievements(GameCore::PlayerTypes a0) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Context::Achievements*, GameCore::PlayerTypes)> f{
            "?Check_VictoryDifficultyAchievements@Achievements@Context@GameCore@@IEAAXW4PlayerTypes@3@@Z", 0x16fb20 };
        f(this, a0);
    }

    // 0x1715B0  Check_VictoryMapSizeAchievements(enum GameCore::PlayerTypes))
    void Check_VictoryMapSizeAchievements(GameCore::PlayerTypes a0) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Context::Achievements*, GameCore::PlayerTypes)> f{
            "?Check_VictoryMapSizeAchievements@Achievements@Context@GameCore@@IEAAXW4PlayerTypes@3@@Z", 0x1715b0 };
        f(this, a0);
    }

    // 0x1719D0  Check_VictoryMapTypeAchievements(enum GameCore::PlayerTypes))
    void Check_VictoryMapTypeAchievements(GameCore::PlayerTypes a0) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Context::Achievements*, GameCore::PlayerTypes)> f{
            "?Check_VictoryMapTypeAchievements@Achievements@Context@GameCore@@IEAAXW4PlayerTypes@3@@Z", 0x1719d0 };
        f(this, a0);
    }

    // 0x171ED0  Check_VictoryStartEraAchievements(enum GameCore::PlayerTypes))
    void Check_VictoryStartEraAchievements(GameCore::PlayerTypes a0) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Context::Achievements*, GameCore::PlayerTypes)> f{
            "?Check_VictoryStartEraAchievements@Achievements@Context@GameCore@@IEAAXW4PlayerTypes@3@@Z", 0x171ed0 };
        f(this, a0);
    }

    // 0x1722A0  Check_VictoryTypeAchievements(enum GameCore::PlayerTypes, enum GameCore::VictoryTypes))
    void Check_VictoryTypeAchievements(GameCore::PlayerTypes a0, GameCore::VictoryTypes a1) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Context::Achievements*, GameCore::PlayerTypes, GameCore::VictoryTypes)> f{
            "?Check_VictoryTypeAchievements@Achievements@Context@GameCore@@IEAAXW4PlayerTypes@3@W4VictoryTypes@3@@Z", 0x1722a0 };
        f(this, a0, a1);
    }

    // 0x172680  Check_VictoryUniqueAchievements(enum GameCore::PlayerTypes, enum GameCore::VictoryTypes))
    void Check_VictoryUniqueAchievements(GameCore::PlayerTypes a0, GameCore::VictoryTypes a1) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Context::Achievements*, GameCore::PlayerTypes, GameCore::VictoryTypes)> f{
            "?Check_VictoryUniqueAchievements@Achievements@Context@GameCore@@IEAAXW4PlayerTypes@3@W4VictoryTypes@3@@Z", 0x172680 };
        f(this, a0, a1);
    }

    // 0x173260  IsRegularGame()
    bool IsRegularGame() {
        static Civ6SDK::GameCoreFunction<bool(__fastcall*)(GameCore::Context::Achievements*)> f{
            "?IsRegularGame@Achievements@Context@GameCore@@IEAA_NXZ", 0x173260 };
        return f(this);
    }

    // 0x1732E0  IsRuleset(char const *))
    bool IsRuleset(char const* a0) {
        static Civ6SDK::GameCoreFunction<bool(__fastcall*)(GameCore::Context::Achievements*, char const*)> f{
            "?IsRuleset@Achievements@Context@GameCore@@IEAA_NPEBD@Z", 0x1732e0 };
        return f(this, a0);
    }

    // 0x173330  OnAllianceDeclared(class GameCore::Player::Instance const *, class GameCore::Player::Ins)
    void OnAllianceDeclared(GameCore::Player::Instance const* a0, GameCore::Player::Instance const* a1, GameCore::AllianceTypes a2) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Context::Achievements*, GameCore::Player::Instance const*, GameCore::Player::Instance const*, GameCore::AllianceTypes)> f{
            "?OnAllianceDeclared@Achievements@Context@GameCore@@IEAAXPEBVInstance@Player@3@0W4AllianceTypes@3@@Z", 0x173330 };
        f(this, a0, a1, a2);
    }

    // 0x173480  OnAllianceLeveled(class GameCore::Player::Instance &, class GameCore::Player::Instance )
    void OnAllianceLeveled(GameCore::Player::Instance& a0, GameCore::Player::Instance& a1, int a2) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Context::Achievements*, GameCore::Player::Instance&, GameCore::Player::Instance&, int)> f{
            "?OnAllianceLeveled@Achievements@Context@GameCore@@IEAAXAEAVInstance@Player@3@0H@Z", 0x173480 };
        f(this, a0, a1, a2);
    }

    // 0x174070  OnCapitalCityChanged(class GameCore::City::Instance const *))
    void OnCapitalCityChanged(GameCore::City::Instance const* a0) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Context::Achievements*, GameCore::City::Instance const*)> f{
            "?OnCapitalCityChanged@Achievements@Context@GameCore@@IEAAXPEBVInstance@City@3@@Z", 0x174070 };
        f(this, a0);
    }

    // 0x174220  OnCapturedUnitCoastalRaid(class GameCore::Unit::Instance const *, class GameCore::Unit::Instanc)
    void OnCapturedUnitCoastalRaid(GameCore::Unit::Instance const* a0, GameCore::Unit::Instance const* a1) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Context::Achievements*, GameCore::Unit::Instance const*, GameCore::Unit::Instance const*)> f{
            "?OnCapturedUnitCoastalRaid@Achievements@Context@GameCore@@IEAAXPEBVInstance@Unit@3@0@Z", 0x174220 };
        f(this, a0, a1);
    }

    // 0x174330  OnCityBesieged(class GameCore::City::Instance *))
    void OnCityBesieged(GameCore::City::Instance* a0) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Context::Achievements*, GameCore::City::Instance*)> f{
            "?OnCityBesieged@Achievements@Context@GameCore@@IEAAXPEAVInstance@City@3@@Z", 0x174330 };
        f(this, a0);
    }

    // 0x174490  OnCityBuilt(class GameCore::City::Instance *, bool))
    void OnCityBuilt(GameCore::City::Instance* a0, bool a1) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Context::Achievements*, GameCore::City::Instance*, bool)> f{
            "?OnCityBuilt@Achievements@Context@GameCore@@IEAAXPEAVInstance@City@3@_N@Z", 0x174490 };
        f(this, a0, a1);
    }

    // 0x174B70  OnCityChangesReligion(class GameCore::City::Instance *, enum GameCore::ReligionTypes, enum )
    void OnCityChangesReligion(GameCore::City::Instance* a0, GameCore::ReligionTypes a1, GameCore::ReligionTypes a2) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Context::Achievements*, GameCore::City::Instance*, GameCore::ReligionTypes, GameCore::ReligionTypes)> f{
            "?OnCityChangesReligion@Achievements@Context@GameCore@@IEAAXPEAVInstance@City@3@W4ReligionTypes@3@1@Z", 0x174b70 };
        f(this, a0, a1, a2);
    }

    // 0x174F50  OnCityConquered(enum GameCore::PlayerTypes, class GameCore::City::Instance const *))
    void OnCityConquered(GameCore::PlayerTypes a0, GameCore::City::Instance const* a1) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Context::Achievements*, GameCore::PlayerTypes, GameCore::City::Instance const*)> f{
            "?OnCityConquered@Achievements@Context@GameCore@@IEAAXW4PlayerTypes@3@PEBVInstance@City@3@@Z", 0x174f50 };
        f(this, a0, a1);
    }

    // 0x175AC0  OnCityLostToDarkAge(class GameCore::City::Instance const *))
    void OnCityLostToDarkAge(GameCore::City::Instance const* a0) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Context::Achievements*, GameCore::City::Instance const*)> f{
            "?OnCityLostToDarkAge@Achievements@Context@GameCore@@IEAAXPEBVInstance@City@3@@Z", 0x175ac0 };
        f(this, a0);
    }

    // 0x175B40  OnCityLoyaltyChanged(enum GameCore::PlayerTypes, class GameCore::City::Instance const *))
    void OnCityLoyaltyChanged(GameCore::PlayerTypes a0, GameCore::City::Instance const* a1) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Context::Achievements*, GameCore::PlayerTypes, GameCore::City::Instance const*)> f{
            "?OnCityLoyaltyChanged@Achievements@Context@GameCore@@IEAAXW4PlayerTypes@3@PEBVInstance@City@3@@Z", 0x175b40 };
        f(this, a0, a1);
    }

    // 0x175D20  OnCityPopulationChanged(class GameCore::City::Instance const *, int))
    void OnCityPopulationChanged(GameCore::City::Instance const* a0, int a1) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Context::Achievements*, GameCore::City::Instance const*, int)> f{
            "?OnCityPopulationChanged@Achievements@Context@GameCore@@IEAAXPEBVInstance@City@3@H@Z", 0x175d20 };
        f(this, a0, a1);
    }

    // 0x175DC0  OnCityReligionChanged(enum GameCore::PlayerTypes, class GameCore::Player::Instance &, enum )
    void OnCityReligionChanged(GameCore::PlayerTypes a0, GameCore::Player::Instance& a1, GameCore::ReligionTypes a2) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Context::Achievements*, GameCore::PlayerTypes, GameCore::Player::Instance&, GameCore::ReligionTypes)> f{
            "?OnCityReligionChanged@Achievements@Context@GameCore@@IEAAXW4PlayerTypes@3@AEAVInstance@Player@3@W4ReligionTypes@3@@Z", 0x175dc0 };
        f(this, a0, a1, a2);
    }

    // 0x175F80  OnCityRenamed(class GameCore::City::Instance const &))
    void OnCityRenamed(GameCore::City::Instance const& a0) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Context::Achievements*, GameCore::City::Instance const&)> f{
            "?OnCityRenamed@Achievements@Context@GameCore@@IEAAXAEBVInstance@City@3@@Z", 0x175f80 };
        f(this, a0);
    }

    // 0x176050  OnCivicBoostTriggered(class GameCore::Player::Instance *, enum GameCore::CivicTypes))
    void OnCivicBoostTriggered(GameCore::Player::Instance* a0, GameCore::CivicTypes a1) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Context::Achievements*, GameCore::Player::Instance*, GameCore::CivicTypes)> f{
            "?OnCivicBoostTriggered@Achievements@Context@GameCore@@IEAAXPEAVInstance@Player@3@W4CivicTypes@3@@Z", 0x176050 };
        f(this, a0, a1);
    }

    // 0x1764f0  OnDiplomaticVisibilityChanged(class GameCore::Player::Instance const *, class GameCore::Player::Ins)
    void OnDiplomaticVisibilityChanged(GameCore::Player::Instance const* a0, GameCore::Player::Instance const* a1) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Context::Achievements*, GameCore::Player::Instance const*, GameCore::Player::Instance const*)> f{
            "?OnDiplomaticVisibilityChanged@Achievements@Context@GameCore@@IEAAXPEBVInstance@Player@3@0@Z", 0x1764f0 };
        f(this, a0, a1);
    }

    // 0x1765B0  OnDisloyalCityKept(enum GameCore::PlayerTypes, class GameCore::City::Instance const *))
    void OnDisloyalCityKept(GameCore::PlayerTypes a0, GameCore::City::Instance const* a1) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Context::Achievements*, GameCore::PlayerTypes, GameCore::City::Instance const*)> f{
            "?OnDisloyalCityKept@Achievements@Context@GameCore@@IEAAXW4PlayerTypes@3@PEBVInstance@City@3@@Z", 0x1765b0 };
        f(this, a0, a1);
    }

    // 0x176630  OnDistrictConstructed(class GameCore::District::Instance *))
    void OnDistrictConstructed(GameCore::District::Instance* a0) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Context::Achievements*, GameCore::District::Instance*)> f{
            "?OnDistrictConstructed@Achievements@Context@GameCore@@IEAAXPEAVInstance@District@3@@Z", 0x176630 };
        f(this, a0);
    }

    // 0x176CF0  OnEmergencyEnded(enum GameCore::PlayerTypes, enum GameCore::EmergencyTypes, int))
    void OnEmergencyEnded(GameCore::PlayerTypes a0, GameCore::EmergencyTypes a1, int a2) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Context::Achievements*, GameCore::PlayerTypes, GameCore::EmergencyTypes, int)> f{
            "?OnEmergencyEnded@Achievements@Context@GameCore@@IEAAXW4PlayerTypes@3@W4EmergencyTypes@3@H@Z", 0x176cf0 };
        f(this, a0, a1, a2);
    }

    // 0x176E10  OnEmergencyStarted(enum GameCore::PlayerTypes, enum GameCore::EmergencyTypes, int))
    void OnEmergencyStarted(GameCore::PlayerTypes a0, GameCore::EmergencyTypes a1, int a2) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Context::Achievements*, GameCore::PlayerTypes, GameCore::EmergencyTypes, int)> f{
            "?OnEmergencyStarted@Achievements@Context@GameCore@@IEAAXW4PlayerTypes@3@W4EmergencyTypes@3@H@Z", 0x176e10 };
        f(this, a0, a1, a2);
    }

    // 0x176F90  OnGameTurnStarted(unsigned int))
    void OnGameTurnStarted(unsigned int a0) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Context::Achievements*, unsigned int)> f{
            "?OnGameTurnStarted@Achievements@Context@GameCore@@IEAAXI@Z", 0x176f90 };
        f(this, a0);
    }

    // 0x1776f0  OnGovernmentEnacted(class GameCore::Player::Instance *, enum GameCore::GovernmentTypes))
    void OnGovernmentEnacted(GameCore::Player::Instance* a0, GameCore::GovernmentTypes a1) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Context::Achievements*, GameCore::Player::Instance*, GameCore::GovernmentTypes)> f{
            "?OnGovernmentEnacted@Achievements@Context@GameCore@@IEAAXPEAVInstance@Player@3@W4GovernmentTypes@3@@Z", 0x1776f0 };
        f(this, a0, a1);
    }

    // 0x177A80  OnGreatPersonActivated(class GameCore::Unit::Instance *, enum GameCore::GreatPersonIndividua)
    void OnGreatPersonActivated(GameCore::Unit::Instance* a0, GameCore::GreatPersonIndividualTypes a1) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Context::Achievements*, GameCore::Unit::Instance*, GameCore::GreatPersonIndividualTypes)> f{
            "?OnGreatPersonActivated@Achievements@Context@GameCore@@IEAAXPEAVInstance@Unit@3@W4GreatPersonIndividualTypes@3@@Z", 0x177a80 };
        f(this, a0, a1);
    }

    // 0x178110  OnHeroCreated(class GameCore::Unit::Instance *, enum GameCore::HeroClassTypes))
    void OnHeroCreated(GameCore::Unit::Instance* a0, GameCore::HeroClassTypes a1) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Context::Achievements*, GameCore::Unit::Instance*, GameCore::HeroClassTypes)> f{
            "?OnHeroCreated@Achievements@Context@GameCore@@IEAAXPEAVInstance@Unit@3@W4HeroClassTypes@3@@Z", 0x178110 };
        f(this, a0, a1);
    }

    // 0x178420  OnImportResource(class GameCore::Player::Instance const &, enum GameCore::ResourceType)
    void OnImportResource(GameCore::Player::Instance const& a0, GameCore::ResourceTypes a1, int a2) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Context::Achievements*, GameCore::Player::Instance const&, GameCore::ResourceTypes, int)> f{
            "?OnImportResource@Achievements@Context@GameCore@@IEAAXAEBVInstance@Player@3@W4ResourceTypes@3@H@Z", 0x178420 };
        f(this, a0, a1, a2);
    }

    // 0x1791A0  OnInquisitionLaunched(enum GameCore::PlayerTypes, enum GameCore::ReligionTypes))
    void OnInquisitionLaunched(GameCore::PlayerTypes a0, GameCore::ReligionTypes a1) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Context::Achievements*, GameCore::PlayerTypes, GameCore::ReligionTypes)> f{
            "?OnInquisitionLaunched@Achievements@Context@GameCore@@IEAAXW4PlayerTypes@3@W4ReligionTypes@3@@Z", 0x1791a0 };
        f(this, a0, a1);
    }

    // 0x179220  OnMomementRecorded(int, enum GameCore::MomentTypes, enum GameCore::PlayerTypes))
    void OnMomementRecorded(int a0, GameCore::MomentTypes a1, GameCore::PlayerTypes a2) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Context::Achievements*, int, GameCore::MomentTypes, GameCore::PlayerTypes)> f{
            "?OnMomementRecorded@Achievements@Context@GameCore@@IEAAXHW4MomentTypes@3@W4PlayerTypes@3@@Z", 0x179220 };
        f(this, a0, a1, a2);
    }

    // 0x1794A0  OnPlayerDefeated(enum GameCore::PlayerTypes, enum GameCore::DefeatTypes))
    void OnPlayerDefeated(GameCore::PlayerTypes a0, GameCore::DefeatTypes a1) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Context::Achievements*, GameCore::PlayerTypes, GameCore::DefeatTypes)> f{
            "?OnPlayerDefeated@Achievements@Context@GameCore@@IEAAXW4PlayerTypes@3@W4DefeatTypes@3@@Z", 0x1794a0 };
        f(this, a0, a1);
    }

    // 0x179550  OnPlayerGoldenAgeChanged(enum GameCore::PlayerTypes, bool))
    void OnPlayerGoldenAgeChanged(GameCore::PlayerTypes a0, bool a1) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Context::Achievements*, GameCore::PlayerTypes, bool)> f{
            "?OnPlayerGoldenAgeChanged@Achievements@Context@GameCore@@IEAAXW4PlayerTypes@3@_N@Z", 0x179550 };
        f(this, a0, a1);
    }

    // 0x1796A0  OnPlayerHitByRandomEvent(enum GameCore::RandomEventTypes, enum GameCore::PlayerTypes, unsigned)
    void OnPlayerHitByRandomEvent(GameCore::RandomEventTypes a0, GameCore::PlayerTypes a1, unsigned int a2, unsigned int a3, unsigned int a4) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Context::Achievements*, GameCore::RandomEventTypes, GameCore::PlayerTypes, unsigned int, unsigned int, unsigned int)> f{
            "?OnPlayerHitByRandomEvent@Achievements@Context@GameCore@@IEAAXW4RandomEventTypes@3@W4PlayerTypes@3@III@Z", 0x1796a0 };
        f(this, a0, a1, a2, a3, a4);
    }

    // 0x179780  OnPlayerLevyMilitary(enum GameCore::PlayerTypes, enum GameCore::PlayerTypes))
    void OnPlayerLevyMilitary(GameCore::PlayerTypes a0, GameCore::PlayerTypes a1) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Context::Achievements*, GameCore::PlayerTypes, GameCore::PlayerTypes)> f{
            "?OnPlayerLevyMilitary@Achievements@Context@GameCore@@IEAAXW4PlayerTypes@3@0@Z", 0x179780 };
        f(this, a0, a1);
    }

    // 0x179800  OnPlayerTurnInitializationComplete(class GameCore::Player::Instance *))
    void OnPlayerTurnInitializationComplete(GameCore::Player::Instance* a0) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Context::Achievements*, GameCore::Player::Instance*)> f{
            "?OnPlayerTurnInitializationComplete@Achievements@Context@GameCore@@IEAAXPEAVInstance@Player@3@@Z", 0x179800 };
        f(this, a0);
    }

    // 0x17AC70  OnPolicyEnacted(class GameCore::Player::Instance *, enum GameCore::PolicyTypes))
    void OnPolicyEnacted(GameCore::Player::Instance* a0, GameCore::PolicyTypes a1) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Context::Achievements*, GameCore::Player::Instance*, GameCore::PolicyTypes)> f{
            "?OnPolicyEnacted@Achievements@Context@GameCore@@IEAAXPEAVInstance@Player@3@W4PolicyTypes@3@@Z", 0x17ac70 };
        f(this, a0, a1);
    }

    // 0x17ADF0  OnPreCityConquered(enum GameCore::PlayerTypes, class GameCore::City::Instance const *, c)
    void OnPreCityConquered(GameCore::PlayerTypes a0, GameCore::City::Instance const* a1, GameCore::Unit::Instance const* a2) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Context::Achievements*, GameCore::PlayerTypes, GameCore::City::Instance const*, GameCore::Unit::Instance const*)> f{
            "?OnPreCityConquered@Achievements@Context@GameCore@@IEAAXW4PlayerTypes@3@PEBVInstance@City@3@PEBV5Unit@3@@Z", 0x17adf0 };
        f(this, a0, a1, a2);
    }

    // 0x17B0D0  OnProjectAdvancedInCity(class GameCore::City::Instance *, enum GameCore::ProjectTypes))
    void OnProjectAdvancedInCity(GameCore::City::Instance* a0, GameCore::ProjectTypes a1) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Context::Achievements*, GameCore::City::Instance*, GameCore::ProjectTypes)> f{
            "?OnProjectAdvancedInCity@Achievements@Context@GameCore@@IEAAXPEAVInstance@City@3@W4ProjectTypes@3@@Z", 0x17b0d0 };
        f(this, a0, a1);
    }

    // 0x17B3B0  OnTeamVictorious(enum GameCore::TeamTypes, enum GameCore::VictoryTypes))
    void OnTeamVictorious(GameCore::TeamTypes a0, GameCore::VictoryTypes a1) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Context::Achievements*, GameCore::TeamTypes, GameCore::VictoryTypes)> f{
            "?OnTeamVictorious@Achievements@Context@GameCore@@IEAAXW4TeamTypes@3@W4VictoryTypes@3@@Z", 0x17b3b0 };
        f(this, a0, a1);
    }

    // 0x17B480  OnTechBoostTriggered(class GameCore::Player::Instance *, enum GameCore::TechTypes))
    void OnTechBoostTriggered(GameCore::Player::Instance* a0, GameCore::TechTypes a1) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Context::Achievements*, GameCore::Player::Instance*, GameCore::TechTypes)> f{
            "?OnTechBoostTriggered@Achievements@Context@GameCore@@IEAAXPEAVInstance@Player@3@W4TechTypes@3@@Z", 0x17b480 };
        f(this, a0, a1);
    }

    // 0x17B5D0  OnTechnologyResearched(class GameCore::Player::Instance *, enum GameCore::TechTypes))
    void OnTechnologyResearched(GameCore::Player::Instance* a0, GameCore::TechTypes a1) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Context::Achievements*, GameCore::Player::Instance*, GameCore::TechTypes)> f{
            "?OnTechnologyResearched@Achievements@Context@GameCore@@IEAAXPEAVInstance@Player@3@W4TechTypes@3@@Z", 0x17b5d0 };
        f(this, a0, a1);
    }

    // 0x17B800  OnTradingPostChanged(class GameCore::City::Instance const &, enum GameCore::PlayerTypes, b)
    void OnTradingPostChanged(GameCore::City::Instance const& a0, GameCore::PlayerTypes a1, bool a2) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Context::Achievements*, GameCore::City::Instance const&, GameCore::PlayerTypes, bool)> f{
            "?OnTradingPostChanged@Achievements@Context@GameCore@@IEAAXAEBVInstance@City@3@W4PlayerTypes@3@_N@Z", 0x17b800 };
        f(this, a0, a1, a2);
    }

    // 0x17B9E0  OnUnitArmyFormed(class GameCore::Unit::Instance const *))
    void OnUnitArmyFormed(GameCore::Unit::Instance const* a0) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Context::Achievements*, GameCore::Unit::Instance const*)> f{
            "?OnUnitArmyFormed@Achievements@Context@GameCore@@IEAAXPEBVInstance@Unit@3@@Z", 0x17b9e0 };
        f(this, a0);
    }

    // 0x17BA60  OnUnitCreated(class GameCore::Unit::Instance *, class GameCore::City::Instance cons)
    void OnUnitCreated(GameCore::Unit::Instance* a0, GameCore::City::Instance const* a1) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Context::Achievements*, GameCore::Unit::Instance*, GameCore::City::Instance const*)> f{
            "?OnUnitCreated@Achievements@Context@GameCore@@IEAAXPEAVInstance@Unit@3@PEBV4City@3@@Z", 0x17ba60 };
        f(this, a0, a1);
    }

    // 0x17BC70  OnUnitCreatedInCity(class GameCore::Unit::Instance *, class GameCore::City::Instance cons)
    void OnUnitCreatedInCity(GameCore::Unit::Instance* a0, GameCore::City::Instance const* a1) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Context::Achievements*, GameCore::Unit::Instance*, GameCore::City::Instance const*)> f{
            "?OnUnitCreatedInCity@Achievements@Context@GameCore@@IEAAXPEAVInstance@Unit@3@PEBV4City@3@@Z", 0x17bc70 };
        f(this, a0, a1);
    }

    // 0x17BDB0  OnUnitDiscoveredVolcano(class GameCore::Unit::Instance const *, int))
    void OnUnitDiscoveredVolcano(GameCore::Unit::Instance const* a0, int a1) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Context::Achievements*, GameCore::Unit::Instance const*, int)> f{
            "?OnUnitDiscoveredVolcano@Achievements@Context@GameCore@@IEAAXPEBVInstance@Unit@3@H@Z", 0x17bdb0 };
        f(this, a0, a1);
    }

    // 0x17BE70  OnUnitKilledInCombat(class GameCore::Unit::Instance const *, class GameCore::Unit::Instanc)
    void OnUnitKilledInCombat(GameCore::Unit::Instance const* a0, GameCore::Unit::Instance const* a1) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Context::Achievements*, GameCore::Unit::Instance const*, GameCore::Unit::Instance const*)> f{
            "?OnUnitKilledInCombat@Achievements@Context@GameCore@@IEAAXPEBVInstance@Unit@3@0@Z", 0x17be70 };
        f(this, a0, a1);
    }

    // 0x17C460  OnUnitPromotionEarned(class GameCore::Unit::Instance const *, enum GameCore::UnitPromotionT)
    void OnUnitPromotionEarned(GameCore::Unit::Instance const* a0, GameCore::UnitPromotionTypes a1) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Context::Achievements*, GameCore::Unit::Instance const*, GameCore::UnitPromotionTypes)> f{
            "?OnUnitPromotionEarned@Achievements@Context@GameCore@@IEAAXPEBVInstance@Unit@3@W4UnitPromotionTypes@3@@Z", 0x17c460 };
        f(this, a0, a1);
    }

    // 0x17C4F0  OnUnitReligiousHeal(class GameCore::Unit::Instance const *, int))
    void OnUnitReligiousHeal(GameCore::Unit::Instance const* a0, int a1) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Context::Achievements*, GameCore::Unit::Instance const*, int)> f{
            "?OnUnitReligiousHeal@Achievements@Context@GameCore@@IEAAXPEBVInstance@Unit@3@H@Z", 0x17c4f0 };
        f(this, a0, a1);
    }

    // 0x17C570  OnUnitSacrificed(class GameCore::Unit::Instance const *, class GameCore::Unit::Instanc)
    void OnUnitSacrificed(GameCore::Unit::Instance const* a0, GameCore::Unit::Instance const* a1) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Context::Achievements*, GameCore::Unit::Instance const*, GameCore::Unit::Instance const*)> f{
            "?OnUnitSacrificed@Achievements@Context@GameCore@@IEAAXPEBVInstance@Unit@3@0@Z", 0x17c570 };
        f(this, a0, a1);
    }

    // 0x17C780  OnUnitTakeDefenseDamage(class GameCore::Unit::Instance const *, enum GameCore::PlayerTypes, i)
    void OnUnitTakeDefenseDamage(GameCore::Unit::Instance const* a0, GameCore::PlayerTypes a1, int a2) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Context::Achievements*, GameCore::Unit::Instance const*, GameCore::PlayerTypes, int)> f{
            "?OnUnitTakeDefenseDamage@Achievements@Context@GameCore@@IEAAXPEBVInstance@Unit@3@W4PlayerTypes@3@H@Z", 0x17c780 };
        f(this, a0, a1, a2);
    }

    // 0x17CC00  OnWarDeclared(class GameCore::Player::Instance const *, class GameCore::Player::Ins)
    void OnWarDeclared(GameCore::Player::Instance const* a0, GameCore::Player::Instance const* a1, GameCore::WarTypes a2) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Context::Achievements*, GameCore::Player::Instance const*, GameCore::Player::Instance const*, GameCore::WarTypes)> f{
            "?OnWarDeclared@Achievements@Context@GameCore@@IEAAXPEBVInstance@Player@3@0W4WarTypes@3@@Z", 0x17cc00 };
        f(this, a0, a1, a2);
    }

    // 0x17CDE0  Reset()
    void Reset() {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Context::Achievements*)> f{
            "?Reset@Achievements@Context@GameCore@@QEAAXXZ", 0x17cde0 };
        f(this);
    }

    // 0x17D440  ShutdownGame()
    bool ShutdownGame() {
        static Civ6SDK::GameCoreFunction<bool(__fastcall*)(GameCore::Context::Achievements*)> f{
            "?ShutdownGame@Achievements@Context@GameCore@@QEAA_NXZ", 0x17d440 };
        return f(this);
    }

    // 0x17D810  StartupGame()
    bool StartupGame() {
        static Civ6SDK::GameCoreFunction<bool(__fastcall*)(GameCore::Context::Achievements*)> f{
            "?StartupGame@Achievements@Context@GameCore@@QEAA_NXZ", 0x17d810 };
        return f(this);
    }

    // 0x17F050  UnlockAchievement(enum GameCore::PlayerTypes, char const *))
    void UnlockAchievement(GameCore::PlayerTypes a0, char const* a1) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Context::Achievements*, GameCore::PlayerTypes, char const*)> f{
            "?UnlockAchievement@Achievements@Context@GameCore@@QEAAXW4PlayerTypes@3@PEBD@Z", 0x17f050 };
        f(this, a0, a1);
    }
};

}  // namespace Context
}  // namespace GameCore

