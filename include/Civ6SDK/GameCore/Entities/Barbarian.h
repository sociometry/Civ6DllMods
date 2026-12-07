#pragma once
// ============================================================================
// Civ6SDK/Entities/Barbarian.h
//
// GameCore::Barbarian::Instance —— 蛮族（生成/活动逻辑）
//
// 签名来自 GameCore_XP2_FinalRelease.map，用 tools/rva_to_symbol.exe
// 逐个确认在 Loader 符号库中存在。只收两者都有的。
// 注释里的 0xXXXXXX 是当前版本 RVA（symdb），换版本会变，只作排查参照。
// ============================================================================

#include "Civ6SDK/GameCore/Entities/Common.h"

namespace GameCore::Barbarian {

class Instance {
public:
    // 0x0D9B80  PlayerTypes)
    void AddInciteTarget(GameCore::PlayerTypes a0) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Barbarian::Instance*, GameCore::PlayerTypes)> f{
            "?AddInciteTarget@Instance@Barbarian@GameCore@@QEAAXW4PlayerTypes@3@@Z", 0x0D9B80 };
        f(this, a0);
    }

    // 0x0D9C80  HandicapTypes, bool) const
    void AdjustForceNeeded(unsigned int& a0, unsigned int& a1, unsigned int& a2, unsigned int& a3, GameCore::HandicapTypes a4, bool a5) const {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(const GameCore::Barbarian::Instance*, unsigned int&, unsigned int&, unsigned int&, unsigned int&, GameCore::HandicapTypes, bool)> f{
            "?AdjustForceNeeded@Instance@Barbarian@GameCore@@AEBAXAEAI000W4HandicapTypes@3@_N@Z", 0x0D9C80 };
        f(this, a0, a1, a2, a3, a4, a5);
    }

    // 0x0DAE60  ExpelForeignUnitsFromCamp(void)
    void ExpelForeignUnitsFromCamp() {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Barbarian::Instance*)> f{
            "?ExpelForeignUnitsFromCamp@Instance@Barbarian@GameCore@@QEAAXXZ", 0x0DAE60 };
        f(this);
    }

    // 0x0DB260  PlayerTypes)
    void ExpelTribeUnitsFromPlayerTerritory(GameCore::PlayerTypes a0) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Barbarian::Instance*, GameCore::PlayerTypes)> f{
            "?ExpelTribeUnitsFromPlayerTerritory@Instance@Barbarian@GameCore@@QEAAXW4PlayerTypes@3@@Z", 0x0DB260 };
        f(this, a0);
    }

    // 0x0DB480  FindBestAvailableUnit(char const *) const
    GameCore::UnitTypes FindBestAvailableUnit(char const* a0) const {
        static Civ6SDK::GameCoreFunction<GameCore::UnitTypes(__fastcall*)(const GameCore::Barbarian::Instance*, char const*)> f{
            "?FindBestAvailableUnit@Instance@Barbarian@GameCore@@QEBA?AW4UnitTypes@3@PEBD@Z", 0x0DB480 };
        return f(this, a0);
    }

    // 0x0DB580  PlayerTypes) const
    GameCore::Unit::Instance* FindFirstRansomUnit(GameCore::PlayerTypes a0) const {
        static Civ6SDK::GameCoreFunction<GameCore::Unit::Instance*(__fastcall*)(const GameCore::Barbarian::Instance*, GameCore::PlayerTypes)> f{
            "?FindFirstRansomUnit@Instance@Barbarian@GameCore@@QEBAPEAV1Unit@3@W4PlayerTypes@3@@Z", 0x0DB580 };
        return f(this, a0);
    }

    // 0x0DB7B0  GetAttackTarget(void) const
    GameCore::PlayerTypes GetAttackTarget() const {
        static Civ6SDK::GameCoreFunction<GameCore::PlayerTypes(__fastcall*)(const GameCore::Barbarian::Instance*)> f{
            "?GetAttackTarget@Instance@Barbarian@GameCore@@QEBA?AW4PlayerTypes@3@XZ", 0x0DB7B0 };
        return f(this);
    }

    // 0x0DB950  GetConversionPercent(void) const
    int GetConversionPercent() const {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(const GameCore::Barbarian::Instance*)> f{
            "?GetConversionPercent@Instance@Barbarian@GameCore@@QEBAHXZ", 0x0DB950 };
        return f(this);
    }

    // 0x0DB9A0  PlayerTypes) const
    GameCore::City::Instance const* GetNearestPlayerCity(int a0, GameCore::PlayerTypes a1) const {
        static Civ6SDK::GameCoreFunction<GameCore::City::Instance const*(__fastcall*)(const GameCore::Barbarian::Instance*, int, GameCore::PlayerTypes)> f{
            "?GetNearestPlayerCity@Instance@Barbarian@GameCore@@QEBAPEBV1City@3@HW4PlayerTypes@3@@Z", 0x0DB9A0 };
        return f(this, a0, a1);
    }

    // 0x0DBC20  GetRaidingTarget(void) const
    GameCore::PlayerTypes GetRaidingTarget() const {
        static Civ6SDK::GameCoreFunction<GameCore::PlayerTypes(__fastcall*)(const GameCore::Barbarian::Instance*)> f{
            "?GetRaidingTarget@Instance@Barbarian@GameCore@@QEBA?AW4PlayerTypes@3@XZ", 0x0DBC20 };
        return f(this);
    }

    // 0x0DBCD0  GetTribeType(void) const
    GameCore::BarbarianTribeTypes GetTribeType() const {
        static Civ6SDK::GameCoreFunction<GameCore::BarbarianTribeTypes(__fastcall*)(const GameCore::Barbarian::Instance*)> f{
            "?GetTribeType@Instance@Barbarian@GameCore@@QEBA?AW4BarbarianTribeTypes@3@XZ", 0x0DBCD0 };
        return f(this);
    }

    // 0x0DBD50  HasUnit(char const *) const
    bool HasUnit(char const* a0) const {
        static Civ6SDK::GameCoreFunction<bool(__fastcall*)(const GameCore::Barbarian::Instance*, char const*)> f{
            "?HasUnit@Instance@Barbarian@GameCore@@AEBA_NPEBD@Z", 0x0DBD50 };
        return f(this, a0);
    }

    // 0x0DC0A0  OnBehaviorTreeNotice(unsigned int)
    void OnBehaviorTreeNotice(unsigned int a0) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Barbarian::Instance*, unsigned int)> f{
            "?OnBehaviorTreeNotice@Instance@Barbarian@GameCore@@AEAAXI@Z", 0x0DC0A0 };
        f(this, a0);
    }

    // 0x0DC460  Instance const *)
    void OnCitySpotted(GameCore::Unit::Instance const* a0, GameCore::City::Instance const* a1) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Barbarian::Instance*, GameCore::Unit::Instance const*, GameCore::City::Instance const*)> f{
            "?OnCitySpotted@Instance@Barbarian@GameCore@@AEAAXPEBV1Unit@3@PEBV1City@3@@Z", 0x0DC460 };
        f(this, a0, a1);
    }

    // 0x0DC820  OnTurnActivate(void)
    void OnTurnActivate() {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Barbarian::Instance*)> f{
            "?OnTurnActivate@Instance@Barbarian@GameCore@@AEAAXXZ", 0x0DC820 };
        f(this);
    }

    // 0x0DCE10  Instance const *)
    void OnUnitDied(GameCore::Unit::Instance const* a0) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Barbarian::Instance*, GameCore::Unit::Instance const*)> f{
            "?OnUnitDied@Instance@Barbarian@GameCore@@AEAAXPEBV1Unit@3@@Z", 0x0DCE10 };
        f(this, a0);
    }

    // 0x0DCE90  RecalculateLocalFoodYield(void)
    void RecalculateLocalFoodYield() {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Barbarian::Instance*)> f{
            "?RecalculateLocalFoodYield@Instance@Barbarian@GameCore@@AEAAXXZ", 0x0DCE90 };
        f(this);
    }

    // 0x0DCF10  Reset(void)
    void Reset() {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Barbarian::Instance*)> f{
            "?Reset@Instance@Barbarian@GameCore@@QEAAXXZ", 0x0DCF10 };
        f(this);
    }

    // 0x0DCFB0  PlayerTypes) const
    GameCore::PlayerTypes SelectInciteTarget(GameCore::PlayerTypes a0) const {
        static Civ6SDK::GameCoreFunction<GameCore::PlayerTypes(__fastcall*)(const GameCore::Barbarian::Instance*, GameCore::PlayerTypes)> f{
            "?SelectInciteTarget@Instance@Barbarian@GameCore@@QEBA?AW4PlayerTypes@3@W443@@Z", 0x0DCFB0 };
        return f(this, a0);
    }

    // 0x0DD000  SetConversionEnabled(bool)
    void SetConversionEnabled(bool a0) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Barbarian::Instance*, bool)> f{
            "?SetConversionEnabled@Instance@Barbarian@GameCore@@QEAAX_N@Z", 0x0DD000 };
        f(this, a0);
    }

    // 0x0DD060  PlayerTypes, int)
    void SetPlayerBribeTurnsRemaining(GameCore::PlayerTypes a0, int a1) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Barbarian::Instance*, GameCore::PlayerTypes, int)> f{
            "?SetPlayerBribeTurnsRemaining@Instance@Barbarian@GameCore@@QEAAXW4PlayerTypes@3@H@Z", 0x0DD060 };
        f(this, a0, a1);
    }

    // 0x0DD1B0  SetWarriorSpawnRate(int)
    void SetWarriorSpawnRate(int a0) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Barbarian::Instance*, int)> f{
            "?SetWarriorSpawnRate@Instance@Barbarian@GameCore@@AEAAXH@Z", 0x0DD1B0 };
        f(this, a0);
    }

    // 0x0DD5A0  TechTypes)
    void StealTech(GameCore::TechTypes a0) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Barbarian::Instance*, GameCore::TechTypes)> f{
            "?StealTech@Instance@Barbarian@GameCore@@QEAAXW4TechTypes@3@@Z", 0x0DD5A0 };
        f(this, a0);
    }

    // 0x0DD650  Uninitialize(void)
    void Uninitialize() {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Barbarian::Instance*)> f{
            "?Uninitialize@Instance@Barbarian@GameCore@@QEAAXXZ", 0x0DD650 };
        f(this);
    }
};

}  // namespace GameCore::Barbarian
