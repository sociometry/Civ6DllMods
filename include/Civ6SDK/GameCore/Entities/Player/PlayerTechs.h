#pragma once
// ============================================================================
// Civ6SDK/GameCore/Entities/Player/PlayerTechs.h
//
// GameCore::Player::Techs —— 玩家科技 —— 42/48 = 88%
//
// 签名来自 GameCore_XP2_FinalRelease.map，用 tools/rva_to_symbol.exe
// 确认在 Loader 符号库中存在。只收两者都有的。
// ============================================================================

#include "Civ6SDK/GameCore/Entities/Common.h"

struct lua_State;

namespace GameCore {
namespace Player {
class Techs {
public:
    // 0x3325f0  CanResearch(enum GameCore::TechTypes) const)
    bool CanResearch(GameCore::TechTypes a0) const {
        static Civ6SDK::GameCoreFunction<bool(__fastcall*)(const GameCore::Player::Techs*, GameCore::TechTypes)> f{
            "?CanResearch@Techs@Player@GameCore@@QEBA_NW4TechTypes@3@@Z", 0x3325f0 };
        return f(this, a0);
    }

    // 0x332710  CanTriggerBoost(enum GameCore::TechTypes) const)
    bool CanTriggerBoost(GameCore::TechTypes a0) const {
        static Civ6SDK::GameCoreFunction<bool(__fastcall*)(const GameCore::Player::Techs*, GameCore::TechTypes)> f{
            "?CanTriggerBoost@Techs@Player@GameCore@@QEBA_NW4TechTypes@3@@Z", 0x332710 };
        return f(this, a0);
    }

    // 0x332800  ChangeCurrentResearchProgress(class FixedPointT<8>))
    bool ChangeCurrentResearchProgress(Types::FixedPointT<8> a0) {
        static Civ6SDK::GameCoreFunction<bool(__fastcall*)(GameCore::Player::Techs*, Types::FixedPointT<8>)> f{
            "?ChangeCurrentResearchProgress@Techs@Player@GameCore@@QEAA_NV?$FixedPointT@$07@@@Z", 0x332800 };
        return f(this, a0);
    }

    // 0x332840  ChangeResearchProgress(enum GameCore::TechTypes, class FixedPointT<8>))
    bool ChangeResearchProgress(GameCore::TechTypes a0, Types::FixedPointT<8> a1) {
        static Civ6SDK::GameCoreFunction<bool(__fastcall*)(GameCore::Player::Techs*, GameCore::TechTypes, Types::FixedPointT<8>)> f{
            "?ChangeResearchProgress@Techs@Player@GameCore@@QEAA_NW4TechTypes@3@V?$FixedPointT@$07@@@Z", 0x332840 };
        return f(this, a0, a1);
    }

    // 0x332980  DoResearch()
    void DoResearch() {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Player::Techs*)> f{
            "?DoResearch@Techs@Player@GameCore@@QEAAXXZ", 0x332980 };
        f(this);
    }

    // 0x332A90  EstimateTurnsTo(enum GameCore::TechTypes) const)
    int EstimateTurnsTo(GameCore::TechTypes a0) const {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(const GameCore::Player::Techs*, GameCore::TechTypes)> f{
            "?EstimateTurnsTo@Techs@Player@GameCore@@QEBAHW4TechTypes@3@@Z", 0x332a90 };
        return f(this, a0);
    }

    // 0x332BE0  FindBestTechtoStealFromPlayer(enum GameCore::PlayerTypes) const)
    GameCore::TechTypes FindBestTechtoStealFromPlayer(GameCore::PlayerTypes a0) const {
        static Civ6SDK::GameCoreFunction<GameCore::TechTypes(__fastcall*)(const GameCore::Player::Techs*, GameCore::PlayerTypes)> f{
            "?FindBestTechtoStealFromPlayer@Techs@Player@GameCore@@QEBA?AW4TechTypes@3@W4PlayerTypes@3@@Z", 0x332be0 };
        return f(this, a0);
    }

    // 0x332F10  GetPercentCompleteAllTechs(void) const)
    int GetPercentCompleteAllTechs() const {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(const GameCore::Player::Techs*)> f{
            "?GetPercentCompleteAllTechs@Techs@Player@GameCore@@QEBAHXZ", 0x332f10 };
        return f(this);
    }

    // 0x333010  GetResearchCost(enum GameCore::TechTypes) const)
    int GetResearchCost(GameCore::TechTypes a0) const {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(const GameCore::Player::Techs*, GameCore::TechTypes)> f{
            "?GetResearchCost@Techs@Player@GameCore@@QEBAHW4TechTypes@3@@Z", 0x333010 };
        return f(this, a0);
    }

    // 0x333040  GetResearchProgress(enum GameCore::TechTypes) const)
    Types::FixedPointT<8> GetResearchProgress(GameCore::TechTypes a0) const {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(const GameCore::Player::Techs*, GameCore::TechTypes, Types::FixedPointT<8>*)> f{
            "?GetResearchProgress@Techs@Player@GameCore@@QEBA?AV?$FixedPointT@$07@@W4TechTypes@3@@Z", 0x333040 };
        Types::FixedPointT<8> out{};
        f(this, a0, &out);
        return out;
    }

    // 0x3330F0  GetScienceYield(void) const)
    Types::FixedPointT<8> GetScienceYield() const {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(const GameCore::Player::Techs*, Types::FixedPointT<8>*)> f{
            "?GetScienceYield@Techs@Player@GameCore@@QEBA?AV?$FixedPointT@$07@@XZ", 0x3330f0 };
        Types::FixedPointT<8> out{};
        f(this, &out);
        return out;
    }

    // 0x333140  GetTurnsLeft(enum GameCore::TechTypes) const)
    int GetTurnsLeft(GameCore::TechTypes a0) const {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(const GameCore::Player::Techs*, GameCore::TechTypes)> f{
            "?GetTurnsLeft@Techs@Player@GameCore@@QEBAHW4TechTypes@3@@Z", 0x333140 };
        return f(this, a0);
    }

    // 0x3331B0  GetTurnsLeft(enum GameCore::TechTypes, class FixedPointT<8>) const)
    int GetTurnsLeft(GameCore::TechTypes a0, Types::FixedPointT<8> a1) const {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(const GameCore::Player::Techs*, GameCore::TechTypes, Types::FixedPointT<8>)> f{
            "?GetTurnsLeft@Techs@Player@GameCore@@QEBAHW4TechTypes@3@V?$FixedPointT@$07@@@Z", 0x3331b0 };
        return f(this, a0, a1);
    }

    // 0x333280  GrantAllBoostsByEra(enum GameCore::EraTypes, enum GameCore::EraTypes))
    void GrantAllBoostsByEra(GameCore::EraTypes a0, GameCore::EraTypes a1) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Player::Techs*, GameCore::EraTypes, GameCore::EraTypes)> f{
            "?GrantAllBoostsByEra@Techs@Player@GameCore@@QEAAXW4EraTypes@3@0@Z", 0x333280 };
        f(this, a0, a1);
    }

    // 0x3334C0  GrantRandomBoostGoodyHut(int, enum GameCore::BoostSource))
    void GrantRandomBoostGoodyHut(int a0, GameCore::BoostSource a1) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Player::Techs*, int, GameCore::BoostSource)> f{
            "?GrantRandomBoostGoodyHut@Techs@Player@GameCore@@QEAAXHW4BoostSource@3@@Z", 0x3334c0 };
        f(this, a0, a1);
    }

    // 0x3338B0  GrantRandomBoostsByEra(int, enum GameCore::EraTypes, enum GameCore::EraTypes))
    void GrantRandomBoostsByEra(int a0, GameCore::EraTypes a1, GameCore::EraTypes a2) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Player::Techs*, int, GameCore::EraTypes, GameCore::EraTypes)> f{
            "?GrantRandomBoostsByEra@Techs@Player@GameCore@@QEAAXHW4EraTypes@3@0@Z", 0x3338b0 };
        f(this, a0, a1, a2);
    }

    // 0x333BE0  GrantRandomTechs(int))
    void GrantRandomTechs(int a0) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Player::Techs*, int)> f{
            "?GrantRandomTechs@Techs@Player@GameCore@@QEAAXH@Z", 0x333be0 };
        f(this, a0);
    }

    // 0x333E40  HasBoostBeenTriggered(enum GameCore::TechTypes) const)
    bool HasBoostBeenTriggered(GameCore::TechTypes a0) const {
        static Civ6SDK::GameCoreFunction<bool(__fastcall*)(const GameCore::Player::Techs*, GameCore::TechTypes)> f{
            "?HasBoostBeenTriggered@Techs@Player@GameCore@@QEBA_NW4TechTypes@3@@Z", 0x333e40 };
        return f(this, a0);
    }

    // 0x333EA0  HasTech(enum GameCore::TechTypes) const)
    bool HasTech(GameCore::TechTypes a0) const {
        static Civ6SDK::GameCoreFunction<bool(__fastcall*)(const GameCore::Player::Techs*, GameCore::TechTypes)> f{
            "?HasTech@Techs@Player@GameCore@@QEBA_NW4TechTypes@3@@Z", 0x333ea0 };
        return f(this, a0);
    }

    // 0x333F00  HasTechFor(enum GameCore::BuildingTypes) const)
    bool HasTechFor(GameCore::BuildingTypes a0) const {
        static Civ6SDK::GameCoreFunction<bool(__fastcall*)(const GameCore::Player::Techs*, GameCore::BuildingTypes)> f{
            "?HasTechFor@Techs@Player@GameCore@@QEBA_NW4BuildingTypes@3@@Z", 0x333f00 };
        return f(this, a0);
    }

    // 0x333FC0  HasTechFor(enum GameCore::DistrictTypes) const)
    bool HasTechFor(GameCore::DistrictTypes a0) const {
        static Civ6SDK::GameCoreFunction<bool(__fastcall*)(const GameCore::Player::Techs*, GameCore::DistrictTypes)> f{
            "?HasTechFor@Techs@Player@GameCore@@QEBA_NW4DistrictTypes@3@@Z", 0x333fc0 };
        return f(this, a0);
    }

    // 0x334080  HasTechFor(enum GameCore::ImprovementTypes) const)
    bool HasTechFor(GameCore::ImprovementTypes a0) const {
        static Civ6SDK::GameCoreFunction<bool(__fastcall*)(const GameCore::Player::Techs*, GameCore::ImprovementTypes)> f{
            "?HasTechFor@Techs@Player@GameCore@@QEBA_NW4ImprovementTypes@3@@Z", 0x334080 };
        return f(this, a0);
    }

    // 0x334140  HasTechFor(enum GameCore::UnitTypes) const)
    bool HasTechFor(GameCore::UnitTypes a0) const {
        static Civ6SDK::GameCoreFunction<bool(__fastcall*)(const GameCore::Player::Techs*, GameCore::UnitTypes)> f{
            "?HasTechFor@Techs@Player@GameCore@@QEBA_NW4UnitTypes@3@@Z", 0x334140 };
        return f(this, a0);
    }

    // 0x334200  Initialize(class GameCore::Player::Instance *))
    void Initialize(GameCore::Player::Instance* a0) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Player::Techs*, GameCore::Player::Instance*)> f{
            "?Initialize@Techs@Player@GameCore@@QEAAXPEAVInstance@23@@Z", 0x334200 };
        f(this, a0);
    }

    // 0x3342A0  IsTechRevealed(enum GameCore::TechTypes) const)
    bool IsTechRevealed(GameCore::TechTypes a0) const {
        static Civ6SDK::GameCoreFunction<bool(__fastcall*)(const GameCore::Player::Techs*, GameCore::TechTypes)> f{
            "?IsTechRevealed@Techs@Player@GameCore@@QEBA_NW4TechTypes@3@@Z", 0x3342a0 };
        return f(this, a0);
    }

    // 0x334380  MoreToResearch(void) const)
    bool MoreToResearch() const {
        static Civ6SDK::GameCoreFunction<bool(__fastcall*)(const GameCore::Player::Techs*)> f{
            "?MoreToResearch@Techs@Player@GameCore@@QEBA_NXZ", 0x334380 };
        return f(this);
    }

    // 0x3343C0  NumTechs(void) const)
    unsigned int NumTechs() const {
        static Civ6SDK::GameCoreFunction<unsigned int(__fastcall*)(const GameCore::Player::Techs*)> f{
            "?NumTechs@Techs@Player@GameCore@@QEBAIXZ", 0x3343c0 };
        return f(this);
    }

    // 0x3343e0  OnBuildingConstructed(class GameCore::City::Instance *, enum GameCore::BuildingTypes, int, )
    void OnBuildingConstructed(GameCore::City::Instance* a0, GameCore::BuildingTypes a1, int a2, bool a3) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Player::Techs*, GameCore::City::Instance*, GameCore::BuildingTypes, int, bool)> f{
            "?OnBuildingConstructed@Techs@Player@GameCore@@QEAAXPEAVInstance@City@3@W4BuildingTypes@3@H_N@Z", 0x3343e0 };
        f(this, a0, a1, a2, a3);
    }

    // 0x3344A0  OnPlayerTechResearched(class GameCore::Player::Instance *, enum GameCore::TechTypes))
    void OnPlayerTechResearched(GameCore::Player::Instance* a0, GameCore::TechTypes a1) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Player::Techs*, GameCore::Player::Instance*, GameCore::TechTypes)> f{
            "?OnPlayerTechResearched@Techs@Player@GameCore@@QEAAXPEAVInstance@23@W4TechTypes@3@@Z", 0x3344a0 };
        f(this, a0, a1);
    }

    // 0x3349A0  Reset()
    void Reset() {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Player::Techs*)> f{
            "?Reset@Techs@Player@GameCore@@QEAAXXZ", 0x3349a0 };
        f(this);
    }

    // 0x334BC0  ReverseBoost(enum GameCore::TechTypes))
    void ReverseBoost(GameCore::TechTypes a0) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Player::Techs*, GameCore::TechTypes)> f{
            "?ReverseBoost@Techs@Player@GameCore@@QEAAXW4TechTypes@3@@Z", 0x334bc0 };
        f(this, a0);
    }

    // 0x334C10  SetAllTechsByPreviousEra(enum GameCore::EraTypes))
    void SetAllTechsByPreviousEra(GameCore::EraTypes a0) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Player::Techs*, GameCore::EraTypes)> f{
            "?SetAllTechsByPreviousEra@Techs@Player@GameCore@@QEAAXW4EraTypes@3@@Z", 0x334c10 };
        f(this, a0);
    }

    // 0x334D60  SetNumFreeTechBoostOnNewEra(int, bool))
    void SetNumFreeTechBoostOnNewEra(int a0, bool a1) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Player::Techs*, int, bool)> f{
            "?SetNumFreeTechBoostOnNewEra@Techs@Player@GameCore@@QEAAXH_N@Z", 0x334d60 };
        f(this, a0, a1);
    }

    // 0x334E00  SetResearchProgress(enum GameCore::TechTypes, class FixedPointT<8>))
    bool SetResearchProgress(GameCore::TechTypes a0, Types::FixedPointT<8> a1) {
        static Civ6SDK::GameCoreFunction<bool(__fastcall*)(GameCore::Player::Techs*, GameCore::TechTypes, Types::FixedPointT<8>)> f{
            "?SetResearchProgress@Techs@Player@GameCore@@QEAA_NW4TechTypes@3@V?$FixedPointT@$07@@@Z", 0x334e00 };
        return f(this, a0, a1);
    }

    // 0x335770  SetScienceRateChange(class FixedPointT<8>))
    void SetScienceRateChange(Types::FixedPointT<8> a0) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Player::Techs*, Types::FixedPointT<8>)> f{
            "?SetScienceRateChange@Techs@Player@GameCore@@QEAAXV?$FixedPointT@$07@@@Z", 0x335770 };
        f(this, a0);
    }

    // 0x3357D0  SetTech(enum GameCore::TechTypes, bool))
    void SetTech(GameCore::TechTypes a0, bool a1) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Player::Techs*, GameCore::TechTypes, bool)> f{
            "?SetTech@Techs@Player@GameCore@@QEAAXW4TechTypes@3@_N@Z", 0x3357d0 };
        f(this, a0, a1);
    }

    // 0x335b20  TriggerBoost(enum GameCore::TechTypes, enum GameCore::BoostSource))
    void TriggerBoost(GameCore::TechTypes a0, GameCore::BoostSource a1) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Player::Techs*, GameCore::TechTypes, GameCore::BoostSource)> f{
            "?TriggerBoost@Techs@Player@GameCore@@QEAAXW4TechTypes@3@W4BoostSource@3@@Z", 0x335b20 };
        f(this, a0, a1);
    }
};

}  // namespace Player
}  // namespace GameCore

