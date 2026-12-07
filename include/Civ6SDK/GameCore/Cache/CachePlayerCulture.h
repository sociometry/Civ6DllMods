#pragma once
// ============================================================================
// Civ6SDK/GameCore/Cache/CachePlayerCulture.h
//
// GameCore::Cache::Player::Culture —— 玩家文化缓存（政策/伟人/旅游）
//
// Cache 是"从状态出发算出来的东西"的缓存（产出、增长、外交……），
// 引擎按需重算，插件只读。
//
// 签名来自 GameCore_XP2_FinalRelease.map，用 tools/rva_to_symbol.exe
// 确认在 Loader 符号库中存在。只收两者都有的。
// ============================================================================

#include "Civ6SDK/GameCore/Entities/Common.h"

struct lua_State;

namespace GameCore {
namespace Cache {

namespace Player { class Instance; class Culture; class Diplomacy; }
namespace Map    { class Instance; }
namespace City   { class Growth; }
namespace Lua    { class IPlayer; class IPlayerDiplomacy; class IPlayerCulture;
                   class IGame; class ICity; class ICityGrowth; }

namespace Player {

class Culture {
public:
    // 0x0B23F0  CanChangeGovernmentAtAll(void) const
    bool CanChangeGovernmentAtAll() const {
        static Civ6SDK::GameCoreFunction<bool(__fastcall*)(const GameCore::Cache::Player::Culture*)> f{
            "?CanChangeGovernmentAtAll@Culture@Player@Cache@GameCore@@QEBA_NXZ", 0x0B23F0 };
        return f(this);
    }

    // 0x0B2480  CivicTypes) const
    bool CanProgress(GameCore::CivicTypes a0) const {
        static Civ6SDK::GameCoreFunction<bool(__fastcall*)(const GameCore::Cache::Player::Culture*, GameCore::CivicTypes)> f{
            "?CanProgress@Culture@Player@Cache@GameCore@@QEBA_NW4CivicTypes@4@@Z", 0x0B2480 };
        return f(this, a0);
    }

    // 0x0B29D0  CivicCompletedThisTurn(void) const
    bool CivicCompletedThisTurn() const {
        static Civ6SDK::GameCoreFunction<bool(__fastcall*)(const GameCore::Cache::Player::Culture*)> f{
            "?CivicCompletedThisTurn@Culture@Player@Cache@GameCore@@QEBA_NXZ", 0x0B29D0 };
        return f(this);
    }

    // 0x0B2A00  CivicTypes) const
    bool CivicUnlocksGovernment(GameCore::CivicTypes a0) const {
        static Civ6SDK::GameCoreFunction<bool(__fastcall*)(const GameCore::Cache::Player::Culture*, GameCore::CivicTypes)> f{
            "?CivicUnlocksGovernment@Culture@Player@Cache@GameCore@@QEBA_NW4CivicTypes@4@@Z", 0x0B2A00 };
        return f(this, a0);
    }

    // 0x0B3020  GetAnarchyEndTurn(void) const
    int GetAnarchyEndTurn() const {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(const GameCore::Cache::Player::Culture*)> f{
            "?GetAnarchyEndTurn@Culture@Player@Cache@GameCore@@QEBAHXZ", 0x0B3020 };
        return f(this);
    }

    // 0x0B3040  GovernmentTypes) const
    int GetAnarchyTurns(GameCore::GovernmentTypes a0) const {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(const GameCore::Cache::Player::Culture*, GameCore::GovernmentTypes)> f{
            "?GetAnarchyTurns@Culture@Player@Cache@GameCore@@QEBAHW4GovernmentTypes@4@@Z", 0x0B3040 };
        return f(this, a0);
    }

    // 0x0B3070  GetAutoThemedBuilding(void) const
    GameCore::BuildingTypes GetAutoThemedBuilding() const {
        static Civ6SDK::GameCoreFunction<GameCore::BuildingTypes(__fastcall*)(const GameCore::Cache::Player::Culture*)> f{
            "?GetAutoThemedBuilding@Culture@Player@Cache@GameCore@@QEBA?AW4BuildingTypes@4@XZ", 0x0B3070 };
        return f(this);
    }

    // 0x0B3090  GetCivicCompletedThisTurn(void) const
    GameCore::CivicTypes GetCivicCompletedThisTurn() const {
        static Civ6SDK::GameCoreFunction<GameCore::CivicTypes(__fastcall*)(const GameCore::Cache::Player::Culture*)> f{
            "?GetCivicCompletedThisTurn@Culture@Player@Cache@GameCore@@QEBA?AW4CivicTypes@4@XZ", 0x0B3090 };
        return f(this);
    }

    // 0x0B30B0  GetCostToUnlockPolicies(void) const
    int GetCostToUnlockPolicies() const {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(const GameCore::Cache::Player::Culture*)> f{
            "?GetCostToUnlockPolicies@Culture@Player@Cache@GameCore@@QEBAHXZ", 0x0B30B0 };
        return f(this);
    }

    // 0x0B30D0  CivicTypes) const
    int GetCultureCost(GameCore::CivicTypes a0) const {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(const GameCore::Cache::Player::Culture*, GameCore::CivicTypes)> f{
            "?GetCultureCost@Culture@Player@Cache@GameCore@@QEBAHW4CivicTypes@4@@Z", 0x0B30D0 };
        return f(this, a0);
    }

    // 0x0B3110  GetCultureYield(void) const
    Types::FixedPointT<8> GetCultureYield() const {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(const GameCore::Cache::Player::Culture*, Types::FixedPointT<8>*)> f{
            "?GetCultureYield@Culture@Player@Cache@GameCore@@QEBA?AV?$FixedPointT@$07@@XZ", 0x0B3110 };
        Types::FixedPointT<8> out{};
        f(this, &out);
        return out;
    }

    // 0x0B3130  GetCultureYieldToolTip(void) const
    std::string GetCultureYieldToolTip() const {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(const GameCore::Cache::Player::Culture*, std::string*)> f{
            "?GetCultureYieldToolTip@Culture@Player@Cache@GameCore@@QEBA?AV?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@XZ", 0x0B3130 };
        std::string out{};
        f(this, &out);
        return out;
    }

    // 0x0B31B0  GovernmentBonusTypes) const
    int GetFlatBonus(GameCore::GovernmentBonusTypes a0) const {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(const GameCore::Cache::Player::Culture*, GameCore::GovernmentBonusTypes)> f{
            "?GetFlatBonus@Culture@Player@Cache@GameCore@@QEBAHW4GovernmentBonusTypes@4@@Z", 0x0B31B0 };
        return f(this, a0);
    }

    // 0x0B3250  GetNumPolicySlotsOpen(void) const
    int GetNumPolicySlotsOpen() const {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(const GameCore::Cache::Player::Culture*)> f{
            "?GetNumPolicySlotsOpen@Culture@Player@Cache@GameCore@@QEBAHXZ", 0x0B3250 };
        return f(this);
    }

    // 0x0B3260  BuildingTypes) const
    int GetPolicyToUnlock(GameCore::BuildingTypes a0) const {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(const GameCore::Cache::Player::Culture*, GameCore::BuildingTypes)> f{
            "?GetPolicyToUnlock@Culture@Player@Cache@GameCore@@QEBAHW4BuildingTypes@4@@Z", 0x0B3260 };
        return f(this, a0);
    }

    // 0x0B32F0  GetTourismAt(int) const
    int GetTourismAt(int a0) const {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(const GameCore::Cache::Player::Culture*, int)> f{
            "?GetTourismAt@Culture@Player@Cache@GameCore@@QEBAHH@Z", 0x0B32F0 };
        return f(this, a0);
    }

    // 0x0B3320  GetTourismTooltipAt(int) const
    std::string GetTourismTooltipAt(int a0) const {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(const GameCore::Cache::Player::Culture*, int, std::string*)> f{
            "?GetTourismTooltipAt@Culture@Player@Cache@GameCore@@QEBA?AVString@Localization@@H@Z", 0x0B3320 };
        std::string out{};
        f(this, a0, &out);
        return out;
    }

    // 0x0B3360  GetTouristsAt(int) const
    int GetTouristsAt(int a0) const {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(const GameCore::Cache::Player::Culture*, int)> f{
            "?GetTouristsAt@Culture@Player@Cache@GameCore@@QEBAHH@Z", 0x0B3360 };
        return f(this, a0);
    }

    // 0x0B3390  PlayerTypes) const
    int GetTouristsFrom(GameCore::PlayerTypes a0) const {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(const GameCore::Cache::Player::Culture*, GameCore::PlayerTypes)> f{
            "?GetTouristsFrom@Culture@Player@Cache@GameCore@@QEBAHW4PlayerTypes@4@@Z", 0x0B3390 };
        return f(this, a0);
    }

    // 0x0B33C0  PlayerTypes) const
    std::string GetTouristsFromTooltip(GameCore::PlayerTypes a0) const {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(const GameCore::Cache::Player::Culture*, GameCore::PlayerTypes, std::string*)> f{
            "?GetTouristsFromTooltip@Culture@Player@Cache@GameCore@@QEBA?AVString@Localization@@W4PlayerTypes@4@@Z", 0x0B33C0 };
        std::string out{};
        f(this, a0, &out);
        return out;
    }

    // 0x0B34C0  PlayerTypes) const
    int GetTurnsUntilDominant(GameCore::PlayerTypes a0) const {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(const GameCore::Cache::Player::Culture*, GameCore::PlayerTypes)> f{
            "?GetTurnsUntilDominant@Culture@Player@Cache@GameCore@@QEBAHW4PlayerTypes@4@@Z", 0x0B34C0 };
        return f(this, a0);
    }

    // 0x0B34F0  GetTurnsUntilVictory(void) const
    int GetTurnsUntilVictory() const {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(const GameCore::Cache::Player::Culture*)> f{
            "?GetTurnsUntilVictory@Culture@Player@Cache@GameCore@@QEBAHXZ", 0x0B34F0 };
        return f(this);
    }

    // 0x0B3510  GovernmentChangeConsidered(void) const
    bool GovernmentChangeConsidered() const {
        static Civ6SDK::GameCoreFunction<bool(__fastcall*)(const GameCore::Cache::Player::Culture*)> f{
            "?GovernmentChangeConsidered@Culture@Player@Cache@GameCore@@QEBA_NXZ", 0x0B3510 };
        return f(this);
    }

    // 0x0B3540  GovernmentChangeMade(void) const
    bool GovernmentChangeMade() const {
        static Civ6SDK::GameCoreFunction<bool(__fastcall*)(const GameCore::Cache::Player::Culture*)> f{
            "?GovernmentChangeMade@Culture@Player@Cache@GameCore@@QEBA_NXZ", 0x0B3540 };
        return f(this);
    }

    // 0x0B35B0  PlayerTypes) const
    bool IsDominantOver(GameCore::PlayerTypes a0) const {
        static Civ6SDK::GameCoreFunction<bool(__fastcall*)(const GameCore::Cache::Player::Culture*, GameCore::PlayerTypes)> f{
            "?IsDominantOver@Culture@Player@Cache@GameCore@@QEBA_NW4PlayerTypes@4@@Z", 0x0B35B0 };
        return f(this, a0);
    }

    // 0x0B35E0  BuildingTypes) const
    bool IsEverAutoThemable(GameCore::BuildingTypes a0) const {
        static Civ6SDK::GameCoreFunction<bool(__fastcall*)(const GameCore::Cache::Player::Culture*, GameCore::BuildingTypes)> f{
            "?IsEverAutoThemable@Culture@Player@Cache@GameCore@@QEBA_NW4BuildingTypes@4@@Z", 0x0B35E0 };
        return f(this, a0);
    }

    // 0x0B3820  PolicyChangeMade(void) const
    bool PolicyChangeMade() const {
        static Civ6SDK::GameCoreFunction<bool(__fastcall*)(const GameCore::Cache::Player::Culture*)> f{
            "?PolicyChangeMade@Culture@Player@Cache@GameCore@@QEBA_NXZ", 0x0B3820 };
        return f(this);
    }

    // 0x0B38F0  RequestClearSlot(int) const
    bool RequestClearSlot(int a0) const {
        static Civ6SDK::GameCoreFunction<bool(__fastcall*)(const GameCore::Cache::Player::Culture*, int)> f{
            "?RequestClearSlot@Culture@Player@Cache@GameCore@@QEBA_NH@Z", 0x0B38F0 };
        return f(this, a0);
    }

    // 0x0B3A50  SetGovernmentChangeConsidered(bool)
    void SetGovernmentChangeConsidered(bool a0) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Cache::Player::Culture*, bool)> f{
            "?SetGovernmentChangeConsidered@Culture@Player@Cache@GameCore@@QEAAX_N@Z", 0x0B3A50 };
        f(this, a0);
    }

    // 0x0B3230  Uninitialize(void) —— 迁移曾误名该址为 SchedulerBase::Id，已在 IDA 恢复正名并重导出（工具 check OK）。
    void Uninitialize() {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Cache::Player::Culture*)> f{
            "?Uninitialize@Culture@Player@Cache@GameCore@@QEAAXXZ", 0x0B3230 };
        f(this);
    }
};

}  // namespace Player
}  // namespace Cache
}  // namespace GameCore
