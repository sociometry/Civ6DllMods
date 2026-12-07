#pragma once
// ============================================================================
// Civ6SDK/GameCore/Entities/Player/PlayerStats.h
//
// GameCore::Player::Stats —— 玩家统计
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
namespace Player {
class Stats {
public:
    // 0x3296C0  AddWonderLostPlot(int))
    void AddWonderLostPlot(int a0) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Player::Stats*, int)> f{
            "?AddWonderLostPlot@Stats@Player@GameCore@@QEAAXH@Z", 0x3296c0 };
        f(this, a0);
    }

    // 0x329710  CalculateImprovedTilePercentage(void) const)
    int CalculateImprovedTilePercentage() const {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(const GameCore::Player::Stats*)> f{
            "?CalculateImprovedTilePercentage@Stats@Player@GameCore@@QEBAHXZ", 0x329710 };
        return f(this);
    }

    // 0x329930  CalculateMilitaryStrength(enum GameCore::DomainTypes) const)
    int CalculateMilitaryStrength(GameCore::DomainTypes a0) const {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(const GameCore::Player::Stats*, GameCore::DomainTypes)> f{
            "?CalculateMilitaryStrength@Stats@Player@GameCore@@AEBAHW4DomainTypes@3@@Z", 0x329930 };
        return f(this, a0);
    }

    // 0x329EA0  ChangeDiplomaticVictoryPointsBasedOnTooltip(class std::basic_string<char, struct std::char_traits<char>, class st)
    void ChangeDiplomaticVictoryPointsBasedOnTooltip(std::string a0, int a1) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Player::Stats*, std::string, int)> f{
            "?ChangeDiplomaticVictoryPointsBasedOnTooltip@Stats@Player@GameCore@@QEAAXV?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@H@Z", 0x329ea0 };
        f(this, a0, a1);
    }

    // 0x32A020  ChangeEmergenciesJoined(int))
    void ChangeEmergenciesJoined(int a0) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Player::Stats*, int)> f{
            "?ChangeEmergenciesJoined@Stats@Player@GameCore@@QEAAXH@Z", 0x32a020 };
        f(this, a0);
    }

    // 0x32A050  ChangeGoldSpentLevying(int))
    void ChangeGoldSpentLevying(int a0) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Player::Stats*, int)> f{
            "?ChangeGoldSpentLevying@Stats@Player@GameCore@@QEAAXH@Z", 0x32a050 };
        f(this, a0);
    }

    // 0x32A080  ChangeScienceVictoryPoints(class FixedPointT<8>))
    void ChangeScienceVictoryPoints(Types::FixedPointT<8> a0) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Player::Stats*, Types::FixedPointT<8>)> f{
            "?ChangeScienceVictoryPoints@Stats@Player@GameCore@@QEAAXV?$FixedPointT@$07@@@Z", 0x32a080 };
        f(this, a0);
    }

    // 0x32A0F0  ChangeScienceVictoryPointsPerTurn(class FixedPointT<8>))
    void ChangeScienceVictoryPointsPerTurn(Types::FixedPointT<8> a0) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Player::Stats*, Types::FixedPointT<8>)> f{
            "?ChangeScienceVictoryPointsPerTurn@Stats@Player@GameCore@@QEAAXV?$FixedPointT@$07@@@Z", 0x32a0f0 };
        f(this, a0);
    }

    // 0x32A120  ChangeWMDCityHits(int))
    void ChangeWMDCityHits(int a0) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Player::Stats*, int)> f{
            "?ChangeWMDCityHits@Stats@Player@GameCore@@QEAAXH@Z", 0x32a120 };
        f(this, a0);
    }

    // 0x32A4A0  DoTurnActivate()
    void DoTurnActivate() {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Player::Stats*)> f{
            "?DoTurnActivate@Stats@Player@GameCore@@QEAAXXZ", 0x32a4a0 };
        f(this);
    }

    // 0x32A920  GetAverageNumConstructableDistricts(void) const)
    Types::FixedPointT<8> GetAverageNumConstructableDistricts() const {
        static Civ6SDK::GameCoreFunction<Types::FixedPointT<8>(__fastcall*)(const GameCore::Player::Stats*)> f{
            "?GetAverageNumConstructableDistricts@Stats@Player@GameCore@@QEBA?AV?$FixedPointT@$07@@XZ", 0x32a920 };
        return f(this);
    }

    // 0x32AAB0  GetBestUnitOfDomain(enum GameCore::DomainTypes) const)
    GameCore::UnitTypes GetBestUnitOfDomain(GameCore::DomainTypes a0) const {
        static Civ6SDK::GameCoreFunction<GameCore::UnitTypes(__fastcall*)(const GameCore::Player::Stats*, GameCore::DomainTypes)> f{
            "?GetBestUnitOfDomain@Stats@Player@GameCore@@QEBA?AW4UnitTypes@3@W4DomainTypes@3@@Z", 0x32aab0 };
        return f(this, a0);
    }

    // 0x32ABD0  GetBestUnitOfPromotionClass(enum GameCore::UnitPromotionClassTypes) const)
    GameCore::UnitTypes GetBestUnitOfPromotionClass(GameCore::UnitPromotionClassTypes a0) const {
        static Civ6SDK::GameCoreFunction<GameCore::UnitTypes(__fastcall*)(const GameCore::Player::Stats*, GameCore::UnitPromotionClassTypes)> f{
            "?GetBestUnitOfPromotionClass@Stats@Player@GameCore@@QEBA?AW4UnitTypes@3@W4UnitPromotionClassTypes@3@@Z", 0x32abd0 };
        return f(this, a0);
    }

    // 0x33C330  GetMaxMeleeStrengthTrained(void) const)
    int GetMaxMeleeStrengthTrained() const {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(const GameCore::Player::Stats*)> f{
            "?GetMaxMeleeStrengthTrained@Stats@Player@GameCore@@QEBAHXZ", 0x33c330 };
        return f(this);
    }

    // 0x32AE10  GetNumArmada(void) const)
    int GetNumArmada() const {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(const GameCore::Player::Stats*)> f{
            "?GetNumArmada@Stats@Player@GameCore@@QEBAHXZ", 0x32ae10 };
        return f(this);
    }

    // 0x32AEB0  GetNumArmy(void) const)
    int GetNumArmy() const {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(const GameCore::Player::Stats*)> f{
            "?GetNumArmy@Stats@Player@GameCore@@QEBAHXZ", 0x32aeb0 };
        return f(this);
    }

    // 0x32AF50  GetNumBeliefsInReligion(void) const)
    int GetNumBeliefsInReligion() const {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(const GameCore::Player::Stats*)> f{
            "?GetNumBeliefsInReligion@Stats@Player@GameCore@@QEBAHXZ", 0x32af50 };
        return f(this);
    }

    // 0x32AF90  GetNumBuildingsCompleted(void) const)
    int GetNumBuildingsCompleted() const {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(const GameCore::Player::Stats*)> f{
            "?GetNumBuildingsCompleted@Stats@Player@GameCore@@QEBAHXZ", 0x32af90 };
        return f(this);
    }

    // 0x32B070  GetNumCitiesFollowingReligion(bool) const)
    int GetNumCitiesFollowingReligion(bool a0) const {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(const GameCore::Player::Stats*, bool)> f{
            "?GetNumCitiesFollowingReligion@Stats@Player@GameCore@@QEBAH_N@Z", 0x32b070 };
        return f(this, a0);
    }

    // 0x32B160  GetNumCitiesFollowingReligionWithWonder(bool) const)
    int GetNumCitiesFollowingReligionWithWonder(bool a0) const {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(const GameCore::Player::Stats*, bool)> f{
            "?GetNumCitiesFollowingReligionWithWonder@Stats@Player@GameCore@@QEBAH_N@Z", 0x32b160 };
        return f(this, a0);
    }

    // 0x32B260  GetNumCitiesOnLandmassOfSize(int, int) const)
    int GetNumCitiesOnLandmassOfSize(int a0, int a1) const {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(const GameCore::Player::Stats*, int, int)> f{
            "?GetNumCitiesOnLandmassOfSize@Stats@Player@GameCore@@QEBAHHH@Z", 0x32b260 };
        return f(this, a0, a1);
    }

    // 0x32B320  GetNumCivicsCulturevatedPerEra(enum GameCore::EraTypes) const)
    int GetNumCivicsCulturevatedPerEra(GameCore::EraTypes a0) const {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(const GameCore::Player::Stats*, GameCore::EraTypes)> f{
            "?GetNumCivicsCulturevatedPerEra@Stats@Player@GameCore@@QEBAHW4EraTypes@3@@Z", 0x32b320 };
        return f(this, a0);
    }

    // 0x32B3E0  GetNumCombatUnits(void) const)
    int GetNumCombatUnits() const {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(const GameCore::Player::Stats*)> f{
            "?GetNumCombatUnits@Stats@Player@GameCore@@QEBAHXZ", 0x32b3e0 };
        return f(this);
    }

    // 0x32B470  GetNumCorps(void) const)
    int GetNumCorps() const {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(const GameCore::Player::Stats*)> f{
            "?GetNumCorps@Stats@Player@GameCore@@QEBAHXZ", 0x32b470 };
        return f(this);
    }

    // 0x32B510  GetNumDifferentTerrainTypesForCities(void) const)
    int GetNumDifferentTerrainTypesForCities() const {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(const GameCore::Player::Stats*)> f{
            "?GetNumDifferentTerrainTypesForCities@Stats@Player@GameCore@@QEBAHXZ", 0x32b510 };
        return f(this);
    }

    // 0x32B6E0  GetNumDistrictsCompleted(bool, bool) const)
    int GetNumDistrictsCompleted(bool a0, bool a1) const {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(const GameCore::Player::Stats*, bool, bool)> f{
            "?GetNumDistrictsCompleted@Stats@Player@GameCore@@QEBAH_N0@Z", 0x32b6e0 };
        return f(this, a0, a1);
    }

    // 0x32B830  GetNumDistrictsFollowingReligion(enum GameCore::DistrictTypes, bool) const)
    int GetNumDistrictsFollowingReligion(GameCore::DistrictTypes a0, bool a1) const {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(const GameCore::Player::Stats*, GameCore::DistrictTypes, bool)> f{
            "?GetNumDistrictsFollowingReligion@Stats@Player@GameCore@@QEBAHW4DistrictTypes@3@_N@Z", 0x32b830 };
        return f(this, a0, a1);
    }

    // 0x32B950  GetNumDistrictsOfType(enum GameCore::DistrictTypes, bool, bool, bool) const)
    int GetNumDistrictsOfType(GameCore::DistrictTypes a0, bool a1, bool a2, bool a3) const {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(const GameCore::Player::Stats*, GameCore::DistrictTypes, bool, bool, bool)> f{
            "?GetNumDistrictsOfType@Stats@Player@GameCore@@QEBAHW4DistrictTypes@3@_N11@Z", 0x32b950 };
        return f(this, a0, a1, a2, a3);
    }

    // 0x32BA20  GetNumDistrictsPossible(void) const)
    int GetNumDistrictsPossible() const {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(const GameCore::Player::Stats*)> f{
            "?GetNumDistrictsPossible@Stats@Player@GameCore@@QEBAHXZ", 0x32ba20 };
        return f(this);
    }

    // 0x32BA80  GetNumFollowers(bool, bool) const)
    int GetNumFollowers(bool a0, bool a1) const {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(const GameCore::Player::Stats*, bool, bool)> f{
            "?GetNumFollowers@Stats@Player@GameCore@@QEBAH_N0@Z", 0x32ba80 };
        return f(this, a0, a1);
    }

    // 0x32BBA0  GetNumForeignCitiesFollowingReligion(bool) const)
    int GetNumForeignCitiesFollowingReligion(bool a0) const {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(const GameCore::Player::Stats*, bool)> f{
            "?GetNumForeignCitiesFollowingReligion@Stats@Player@GameCore@@QEBAH_N@Z", 0x32bba0 };
        return f(this, a0);
    }

    // 0x32BCA0  GetNumForeignFollowers(bool) const)
    int GetNumForeignFollowers(bool a0) const {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(const GameCore::Player::Stats*, bool)> f{
            "?GetNumForeignFollowers@Stats@Player@GameCore@@QEBAH_N@Z", 0x32bca0 };
        return f(this, a0);
    }

    // 0x32BDC0  GetNumGreatPeopleEarned(void) const)
    int GetNumGreatPeopleEarned() const {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(const GameCore::Player::Stats*)> f{
            "?GetNumGreatPeopleEarned@Stats@Player@GameCore@@QEBAHXZ", 0x32bdc0 };
        return f(this);
    }

    // 0x32BDF0  GetNumGreatWorks(void) const)
    int GetNumGreatWorks() const {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(const GameCore::Player::Stats*)> f{
            "?GetNumGreatWorks@Stats@Player@GameCore@@QEBAHXZ", 0x32bdf0 };
        return f(this);
    }

    // 0x32BEB0  GetNumHolySitesFollowingReligion(bool) const)
    int GetNumHolySitesFollowingReligion(bool a0) const {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(const GameCore::Player::Stats*, bool)> f{
            "?GetNumHolySitesFollowingReligion@Stats@Player@GameCore@@QEBAH_N@Z", 0x32beb0 };
        return f(this, a0);
    }

    // 0x32BF90  GetNumImprovedTiles(void) const)
    int GetNumImprovedTiles() const {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(const GameCore::Player::Stats*)> f{
            "?GetNumImprovedTiles@Stats@Player@GameCore@@QEBAHXZ", 0x32bf90 };
        return f(this);
    }

    // 0x32C050  GetNumImprovementsOfType(enum GameCore::ImprovementTypes) const)
    int GetNumImprovementsOfType(GameCore::ImprovementTypes a0) const {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(const GameCore::Player::Stats*, GameCore::ImprovementTypes)> f{
            "?GetNumImprovementsOfType@Stats@Player@GameCore@@QEBAHW4ImprovementTypes@3@@Z", 0x32c050 };
        return f(this, a0);
    }

    // 0x32C100  GetNumLandUnits(void) const)
    int GetNumLandUnits() const {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(const GameCore::Player::Stats*)> f{
            "?GetNumLandUnits@Stats@Player@GameCore@@QEBAHXZ", 0x32c100 };
        return f(this);
    }

    // 0x32C1E0  GetNumNavalUnits(void) const)
    int GetNumNavalUnits() const {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(const GameCore::Player::Stats*)> f{
            "?GetNumNavalUnits@Stats@Player@GameCore@@QEBAHXZ", 0x32c1e0 };
        return f(this);
    }

    // 0x32C270  GetNumOwnedCoastalLandTiles(void) const)
    int GetNumOwnedCoastalLandTiles() const {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(const GameCore::Player::Stats*)> f{
            "?GetNumOwnedCoastalLandTiles@Stats@Player@GameCore@@QEBAHXZ", 0x32c270 };
        return f(this);
    }

    // 0x32C300  GetNumOwnedTiles(void) const)
    int GetNumOwnedTiles() const {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(const GameCore::Player::Stats*)> f{
            "?GetNumOwnedTiles@Stats@Player@GameCore@@QEBAHXZ", 0x32c300 };
        return f(this);
    }

    // 0x32C420  GetNumTechnologiesResearchedPerEra(enum GameCore::EraTypes) const)
    int GetNumTechnologiesResearchedPerEra(GameCore::EraTypes a0) const {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(const GameCore::Player::Stats*, GameCore::EraTypes)> f{
            "?GetNumTechnologiesResearchedPerEra@Stats@Player@GameCore@@QEBAHW4EraTypes@3@@Z", 0x32c420 };
        return f(this, a0);
    }

    // 0x32C500  GetNumThemedBuildings(void) const)
    int GetNumThemedBuildings() const {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(const GameCore::Player::Stats*)> f{
            "?GetNumThemedBuildings@Stats@Player@GameCore@@QEBAHXZ", 0x32c500 };
        return f(this);
    }

    // 0x32C5E0  GetNumUniqueDistrictsAvailable(bool) const)
    int GetNumUniqueDistrictsAvailable(bool a0) const {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(const GameCore::Player::Stats*, bool)> f{
            "?GetNumUniqueDistrictsAvailable@Stats@Player@GameCore@@QEBAH_N@Z", 0x32c5e0 };
        return f(this, a0);
    }

    // 0x32C6C0  GetNumUniqueDistrictsCompleted(bool) const)
    int GetNumUniqueDistrictsCompleted(bool a0) const {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(const GameCore::Player::Stats*, bool)> f{
            "?GetNumUniqueDistrictsCompleted@Stats@Player@GameCore@@QEBAH_N@Z", 0x32c6c0 };
        return f(this, a0);
    }

    // 0x32C800  GetNumUnitsOfPromotionClass(enum GameCore::UnitPromotionClassTypes) const)
    int GetNumUnitsOfPromotionClass(GameCore::UnitPromotionClassTypes a0) const {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(const GameCore::Player::Stats*, GameCore::UnitPromotionClassTypes)> f{
            "?GetNumUnitsOfPromotionClass@Stats@Player@GameCore@@QEBAHW4UnitPromotionClassTypes@3@@Z", 0x32c800 };
        return f(this, a0);
    }

    // 0x32C890  GetNumUnitsOfType(enum GameCore::UnitTypes, enum GameCore::MilitaryFormationTypes, bool)
    int GetNumUnitsOfType(GameCore::UnitTypes a0, GameCore::MilitaryFormationTypes a1, bool a2, bool a3) const {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(const GameCore::Player::Stats*, GameCore::UnitTypes, GameCore::MilitaryFormationTypes, bool, bool)> f{
            "?GetNumUnitsOfType@Stats@Player@GameCore@@QEBAHW4UnitTypes@3@W4MilitaryFormationTypes@3@_N2@Z", 0x32c890 };
        return f(this, a0, a1, a2, a3);
    }

    // 0x32C950  GetNumUnpillagedImprovements(void) const)
    int GetNumUnpillagedImprovements() const {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(const GameCore::Player::Stats*)> f{
            "?GetNumUnpillagedImprovements@Stats@Player@GameCore@@QEBAHXZ", 0x32c950 };
        return f(this);
    }

    // 0x32CA90  GetNumWMDsOfType(enum GameCore::WMDTypes) const)
    int GetNumWMDsOfType(GameCore::WMDTypes a0) const {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(const GameCore::Player::Stats*, GameCore::WMDTypes)> f{
            "?GetNumWMDsOfType@Stats@Player@GameCore@@QEBAHW4WMDTypes@3@@Z", 0x32ca90 };
        return f(this, a0);
    }

    // 0x32CB80  GetNumWonders(void) const)
    int GetNumWonders() const {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(const GameCore::Player::Stats*)> f{
            "?GetNumWonders@Stats@Player@GameCore@@QEBAHXZ", 0x32cb80 };
        return f(this);
    }

    // 0x32CC30  GetOverallHappiness(void) const)
    int GetOverallHappiness() const {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(const GameCore::Player::Stats*)> f{
            "?GetOverallHappiness@Stats@Player@GameCore@@QEBAHXZ", 0x32cc30 };
        return f(this);
    }

    // 0x32CD30  GetScienceVictoryPointsTotalNeeded(void) const)
    Types::FixedPointT<8> GetScienceVictoryPointsTotalNeeded() const {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(const GameCore::Player::Stats*, Types::FixedPointT<8>*)> f{
            "?GetScienceVictoryPointsTotalNeeded@Stats@Player@GameCore@@QEBA?AV?$FixedPointT@$07@@XZ", 0x32cd30 };
        Types::FixedPointT<8> out{};
        f(this, &out);
        return out;
    }

    // 0x32CE20  GetTourism(void) const)
    Types::FixedPointT<8> GetTourism() const {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(const GameCore::Player::Stats*, Types::FixedPointT<8>*)> f{
            "?GetTourism@Stats@Player@GameCore@@QEBA?AV?$FixedPointT@$07@@XZ", 0x32ce20 };
        Types::FixedPointT<8> out{};
        f(this, &out);
        return out;
    }

    // 0x32CEB0  GetYield(enum GameCore::YieldTypes, bool) const)
    Types::FixedPointT<8> GetYield(GameCore::YieldTypes a0, bool a1) const {
        static Civ6SDK::GameCoreFunction<Types::FixedPointT<8>(__fastcall*)(const GameCore::Player::Stats*, GameCore::YieldTypes, bool)> f{
            "?GetYield@Stats@Player@GameCore@@QEBA?AV?$FixedPointT@$07@@W4YieldTypes@3@_N@Z", 0x32ceb0 };
        return f(this, a0, a1);
    }

    // 0x32CF50  Initialize(class GameCore::Player::Instance *))
    void Initialize(GameCore::Player::Instance* a0) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Player::Stats*, GameCore::Player::Instance*)> f{
            "?Initialize@Stats@Player@GameCore@@QEAAXPEAVInstance@23@@Z", 0x32cf50 };
        f(this, a0);
    }

    // 0x32D7A0  IsUnitAffectMaxStrengthStats(enum GameCore::UnitTypes) const)
    bool IsUnitAffectMaxStrengthStats(GameCore::UnitTypes a0) const {
        static Civ6SDK::GameCoreFunction<bool(__fastcall*)(const GameCore::Player::Stats*, GameCore::UnitTypes)> f{
            "?IsUnitAffectMaxStrengthStats@Stats@Player@GameCore@@QEBA_NW4UnitTypes@3@@Z", 0x32d7a0 };
        return f(this, a0);
    }

    // 0x32D860  LogStats()
    void LogStats() {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Player::Stats*)> f{
            "?LogStats@Stats@Player@GameCore@@QEAAXXZ", 0x32d860 };
        f(this);
    }

    // 0x32E150  OnCityTransferred(class GameCore::City::Instance const *, enum GameCore::PlayerTypes, e)
    void OnCityTransferred(GameCore::City::Instance const* a0, GameCore::PlayerTypes a1, GameCore::CityTransferTypes a2) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Player::Stats*, GameCore::City::Instance const*, GameCore::PlayerTypes, GameCore::CityTransferTypes)> f{
            "?OnCityTransferred@Stats@Player@GameCore@@QEAAXPEBVInstance@City@3@W4PlayerTypes@3@W4CityTransferTypes@3@@Z", 0x32e150 };
        f(this, a0, a1, a2);
    }

    // 0x32E3C0  OnPlayerClearedBanditCamp(enum GameCore::ImprovementTypes, class GameCore::Unit::Instance const)
    void OnPlayerClearedBanditCamp(GameCore::ImprovementTypes a0, GameCore::Unit::Instance const* a1) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Player::Stats*, GameCore::ImprovementTypes, GameCore::Unit::Instance const*)> f{
            "?OnPlayerClearedBanditCamp@Stats@Player@GameCore@@QEAAXW4ImprovementTypes@3@PEBVInstance@Unit@3@@Z", 0x32e3c0 };
        f(this, a0, a1);
    }

    // 0x32E760  ProjectAdvanced(enum GameCore::ProjectTypes))
    void ProjectAdvanced(GameCore::ProjectTypes a0) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Player::Stats*, GameCore::ProjectTypes)> f{
            "?ProjectAdvanced@Stats@Player@GameCore@@QEAAXW4ProjectTypes@3@@Z", 0x32e760 };
        f(this, a0);
    }

    // 0x32E7A0  Reset()
    void Reset() {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Player::Stats*)> f{
            "?Reset@Stats@Player@GameCore@@QEAAXXZ", 0x32e7a0 };
        f(this);
    }

    // 0x32F530  Uninitialize()
    void Uninitialize() {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Player::Stats*)> f{
            "?Uninitialize@Stats@Player@GameCore@@QEAAXXZ", 0x32f530 };
        f(this);
    }

    // 0x32f560  UnitConstructed(class GameCore::Unit::Instance *))
    void UnitConstructed(GameCore::Unit::Instance* a0) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Player::Stats*, GameCore::Unit::Instance*)> f{
            "?UnitConstructed@Stats@Player@GameCore@@QEAAXPEAVInstance@Unit@3@@Z", 0x32f560 };
        f(this, a0);
    }

    // 0x32f640  UnitUpgraded(class GameCore::Unit::Instance *))
    void UnitUpgraded(GameCore::Unit::Instance* a0) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Player::Stats*, GameCore::Unit::Instance*)> f{
            "?UnitUpgraded@Stats@Player@GameCore@@QEAAXPEAVInstance@Unit@3@@Z", 0x32f640 };
        f(this, a0);
    }

    // 0x32F700  UpdateMaxBombardStrengthTrained(int))
    void UpdateMaxBombardStrengthTrained(int a0) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Player::Stats*, int)> f{
            "?UpdateMaxBombardStrengthTrained@Stats@Player@GameCore@@QEAAXH@Z", 0x32f700 };
        f(this, a0);
    }

    // 0x32F730  UpdateMaxMeleeStrengthTrained(int))
    void UpdateMaxMeleeStrengthTrained(int a0) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Player::Stats*, int)> f{
            "?UpdateMaxMeleeStrengthTrained@Stats@Player@GameCore@@QEAAXH@Z", 0x32f730 };
        f(this, a0);
    }

    // 0x32f760  UpdateMaxRangedStrengthTrained(int))
    void UpdateMaxRangedStrengthTrained(int a0) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Player::Stats*, int)> f{
            "?UpdateMaxRangedStrengthTrained@Stats@Player@GameCore@@QEAAXH@Z", 0x32f760 };
        f(this, a0);
    }
};

}  // namespace Player
}  // namespace GameCore

