#pragma once
// ============================================================================
// Civ6SDK/GameCore/Cache/CachePlayerDiplomacy.h
//
// GameCore::Cache::Player::Diplomacy —— 玩家外交缓存（关系/态度/条约）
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

class Diplomacy {
public:
    // 0x0B50B0  CalcFavorPerTurnFromAlliances(void) const
    int CalcFavorPerTurnFromAlliances() const {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(const GameCore::Cache::Player::Diplomacy*)> f{
            "?CalcFavorPerTurnFromAlliances@Diplomacy@Player@Cache@GameCore@@QEBAHXZ", 0x0B50B0 };
        return f(this);
    }

    // 0x0B5230  WarTypes)
    int ComputeDOWWarmongerPoints(GameCore::PlayerTypes a0, GameCore::WarTypes a1) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(GameCore::Cache::Player::Diplomacy*, GameCore::PlayerTypes, GameCore::WarTypes)> f{
            "?ComputeDOWWarmongerPoints@Diplomacy@Player@Cache@GameCore@@QEAAHW4PlayerTypes@4@W4WarTypes@4@@Z", 0x0B5230 };
        return f(this, a0, a1);
    }

    // 0x0B5270  TechTypes)
    int ComputeResearchAgreementTurns(GameCore::PlayerTypes a0, GameCore::TechTypes a1) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(GameCore::Cache::Player::Diplomacy*, GameCore::PlayerTypes, GameCore::TechTypes)> f{
            "?ComputeResearchAgreementTurns@Diplomacy@Player@Cache@GameCore@@QEAAHW4PlayerTypes@4@W4TechTypes@4@@Z", 0x0B5270 };
        return f(this, a0, a1);
    }

    // 0x0B5520  PlayerTypes) const
    int GetAllianceLevel(GameCore::PlayerTypes a0) const {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(const GameCore::Cache::Player::Diplomacy*, GameCore::PlayerTypes)> f{
            "?GetAllianceLevel@Diplomacy@Player@Cache@GameCore@@QEBAHW4PlayerTypes@4@@Z", 0x0B5520 };
        return f(this, a0);
    }

    // 0x0B5570  PlayerTypes) const
    int GetAlliancePointsPerTurn(GameCore::PlayerTypes a0) const {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(const GameCore::Cache::Player::Diplomacy*, GameCore::PlayerTypes)> f{
            "?GetAlliancePointsPerTurn@Diplomacy@Player@Cache@GameCore@@QEBAHW4PlayerTypes@4@@Z", 0x0B5570 };
        return f(this, a0);
    }

    // 0x0B5650  PlayerTypes) const
    int GetAllianceTurnsThisLevel(GameCore::PlayerTypes a0) const {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(const GameCore::Cache::Player::Diplomacy*, GameCore::PlayerTypes)> f{
            "?GetAllianceTurnsThisLevel@Diplomacy@Player@Cache@GameCore@@QEBAHW4PlayerTypes@4@@Z", 0x0B5650 };
        return f(this, a0);
    }

    // 0x0B56A0  PlayerTypes) const
    int GetAllianceTurnsToNextLevel(GameCore::PlayerTypes a0) const {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(const GameCore::Cache::Player::Diplomacy*, GameCore::PlayerTypes)> f{
            "?GetAllianceTurnsToNextLevel@Diplomacy@Player@Cache@GameCore@@QEBAHW4PlayerTypes@4@@Z", 0x0B56A0 };
        return f(this, a0);
    }

    // 0x0B56F0  PlayerTypes) const
    int GetAllianceTurnsUntilExpiration(GameCore::PlayerTypes a0) const {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(const GameCore::Cache::Player::Diplomacy*, GameCore::PlayerTypes)> f{
            "?GetAllianceTurnsUntilExpiration@Diplomacy@Player@Cache@GameCore@@QEBAHW4PlayerTypes@4@@Z", 0x0B56F0 };
        return f(this, a0);
    }

    // 0x0B5740  PlayerTypes) const
    int GetAllianceType(GameCore::PlayerTypes a0) const {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(const GameCore::Cache::Player::Diplomacy*, GameCore::PlayerTypes)> f{
            "?GetAllianceType@Diplomacy@Player@Cache@GameCore@@QEBAHW4PlayerTypes@4@@Z", 0x0B5740 };
        return f(this, a0);
    }

    // 0x0B5790  PlayerTypes) const
    int GetAtWarChangeTurn(GameCore::PlayerTypes a0) const {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(const GameCore::Cache::Player::Diplomacy*, GameCore::PlayerTypes)> f{
            "?GetAtWarChangeTurn@Diplomacy@Player@Cache@GameCore@@QEBAHW4PlayerTypes@4@@Z", 0x0B5790 };
        return f(this, a0);
    }

    // 0x0B57E0  GetCountSpyMissions(void) const
    int GetCountSpyMissions() const {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(const GameCore::Cache::Player::Diplomacy*)> f{
            "?GetCountSpyMissions@Diplomacy@Player@Cache@GameCore@@QEBAHXZ", 0x0B57E0 };
        return f(this);
    }

    // 0x0B5830  PlayerTypes) const
    int GetDeclaredFriendshipTurn(GameCore::PlayerTypes a0) const {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(const GameCore::Cache::Player::Diplomacy*, GameCore::PlayerTypes)> f{
            "?GetDeclaredFriendshipTurn@Diplomacy@Player@Cache@GameCore@@QEBAHW4PlayerTypes@4@@Z", 0x0B5830 };
        return f(this, a0);
    }

    // 0x0B5860  PlayerTypes) const
    int GetDenounceTurn(GameCore::PlayerTypes a0) const {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(const GameCore::Cache::Player::Diplomacy*, GameCore::PlayerTypes)> f{
            "?GetDenounceTurn@Diplomacy@Player@Cache@GameCore@@QEBAHW4PlayerTypes@4@@Z", 0x0B5860 };
        return f(this, a0);
    }

    // 0x0B50D0  PlayerTypes) const
    int GetGrievancesWithPlayer(GameCore::PlayerTypes a0) const {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(const GameCore::Cache::Player::Diplomacy*, GameCore::PlayerTypes)> f{
            "?GetGrievancesWithPlayer@Diplomacy@Player@Cache@GameCore@@QEBAHW4PlayerTypes@4@@Z", 0x0B50D0 };
        return f(this, a0);
    }

    // 0x0B5120  PlayerTypes) const
    int GetMetTurn(GameCore::PlayerTypes a0) const {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(const GameCore::Cache::Player::Diplomacy*, GameCore::PlayerTypes)> f{
            "?GetMetTurn@Diplomacy@Player@Cache@GameCore@@QEBAHW4PlayerTypes@4@@Z", 0x0B5120 };
        return f(this, a0);
    }

    // 0x0B5170  GetNextEscapingSpyID(void)
    unsigned int GetNextEscapingSpyID() {
        static Civ6SDK::GameCoreFunction<unsigned int(__fastcall*)(GameCore::Cache::Player::Diplomacy*)> f{
            "?GetNextEscapingSpyID@Diplomacy@Player@Cache@GameCore@@QEAAIXZ", 0x0B5170 };
        return f(this);
    }

    // 0x0B5960  GetNextPursuedSpyID(void)
    unsigned int GetNextPursuedSpyID() {
        static Civ6SDK::GameCoreFunction<unsigned int(__fastcall*)(GameCore::Cache::Player::Diplomacy*)> f{
            "?GetNextPursuedSpyID@Diplomacy@Player@Cache@GameCore@@QEAAIXZ", 0x0B5960 };
        return f(this);
    }

    // 0x0B5AC0  GetNumPlayersMet(void) const
    int GetNumPlayersMet() const {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(const GameCore::Cache::Player::Diplomacy*)> f{
            "?GetNumPlayersMet@Diplomacy@Player@Cache@GameCore@@QEBAHXZ", 0x0B5AC0 };
        return f(this);
    }

    // 0x0B5B80  GetNumSpiesCaptured(void) const
    int GetNumSpiesCaptured() const {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(const GameCore::Cache::Player::Diplomacy*)> f{
            "?GetNumSpiesCaptured@Diplomacy@Player@Cache@GameCore@@QEBAHXZ", 0x0B5B80 };
        return f(this);
    }

    // 0x0B5BD0  GetNumSpiesOffMap(void) const
    int GetNumSpiesOffMap() const {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(const GameCore::Cache::Player::Diplomacy*)> f{
            "?GetNumSpiesOffMap@Diplomacy@Player@Cache@GameCore@@QEBAHXZ", 0x0B5BD0 };
        return f(this);
    }

    // 0x0B5C20  PlayerTypes)
    GameCore::TechTypes GetResearchAgreementTech(GameCore::PlayerTypes a0) {
        static Civ6SDK::GameCoreFunction<GameCore::TechTypes(__fastcall*)(GameCore::Cache::Player::Diplomacy*, GameCore::PlayerTypes)> f{
            "?GetResearchAgreementTech@Diplomacy@Player@Cache@GameCore@@QEAA?AW4TechTypes@4@W4PlayerTypes@4@@Z", 0x0B5C20 };
        return f(this, a0);
    }

    // 0x0B5C50  Instance *)
    int GetSourceTurnsRemaining(GameCore::City::Instance* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(GameCore::Cache::Player::Diplomacy*, GameCore::City::Instance*)> f{
            "?GetSourceTurnsRemaining@Diplomacy@Player@Cache@GameCore@@QEAAHPEAVInstance@City@4@@Z", 0x0B5C50 };
        return f(this, a0);
    }

    // 0x0B5C90  PlayerTypes) const
    GameCore::DiplomaticVisibilityTypes GetVisibilityOn(GameCore::PlayerTypes a0) const {
        static Civ6SDK::GameCoreFunction<GameCore::DiplomaticVisibilityTypes(__fastcall*)(const GameCore::Cache::Player::Diplomacy*, GameCore::PlayerTypes)> f{
            "?GetVisibilityOn@Diplomacy@Player@Cache@GameCore@@QEBA?AW4DiplomaticVisibilityTypes@4@W4PlayerTypes@4@@Z", 0x0B5C90 };
        return f(this, a0);
    }

    // 0x0B5CE0  PlayerTypes) const
    bool HasDefensivePact(GameCore::PlayerTypes a0) const {
        static Civ6SDK::GameCoreFunction<bool(__fastcall*)(const GameCore::Cache::Player::Diplomacy*, GameCore::PlayerTypes)> f{
            "?HasDefensivePact@Diplomacy@Player@Cache@GameCore@@QEBA_NW4PlayerTypes@4@@Z", 0x0B5CE0 };
        return f(this, a0);
    }

    // 0x0B5D10  PlayerTypes) const
    bool HasDelegationAt(GameCore::PlayerTypes a0) const {
        static Civ6SDK::GameCoreFunction<bool(__fastcall*)(const GameCore::Cache::Player::Diplomacy*, GameCore::PlayerTypes)> f{
            "?HasDelegationAt@Diplomacy@Player@Cache@GameCore@@QEBA_NW4PlayerTypes@4@@Z", 0x0B5D10 };
        return f(this, a0);
    }

    // 0x0B5D40  PlayerTypes) const
    bool HasEmbassyAt(GameCore::PlayerTypes a0) const {
        static Civ6SDK::GameCoreFunction<bool(__fastcall*)(const GameCore::Cache::Player::Diplomacy*, GameCore::PlayerTypes)> f{
            "?HasEmbassyAt@Diplomacy@Player@Cache@GameCore@@QEBA_NW4PlayerTypes@4@@Z", 0x0B5D40 };
        return f(this, a0);
    }

    // 0x0B5D70  PlayerTypes) const
    bool HasMet(GameCore::PlayerTypes a0) const {
        static Civ6SDK::GameCoreFunction<bool(__fastcall*)(const GameCore::Cache::Player::Diplomacy*, GameCore::PlayerTypes)> f{
            "?HasMet@Diplomacy@Player@Cache@GameCore@@QEBA_NW4PlayerTypes@4@@Z", 0x0B5D70 };
        return f(this, a0);
    }

    // 0x0B5DC0  PlayerTypes) const
    bool HasOpenBordersFrom(GameCore::PlayerTypes a0) const {
        static Civ6SDK::GameCoreFunction<bool(__fastcall*)(const GameCore::Cache::Player::Diplomacy*, GameCore::PlayerTypes)> f{
            "?HasOpenBordersFrom@Diplomacy@Player@Cache@GameCore@@QEBA_NW4PlayerTypes@4@@Z", 0x0B5DC0 };
        return f(this, a0);
    }

    // 0x0B5E00  PlayerTypes) const
    bool IsAtWarWith(GameCore::PlayerTypes a0) const {
        static Civ6SDK::GameCoreFunction<bool(__fastcall*)(const GameCore::Cache::Player::Diplomacy*, GameCore::PlayerTypes)> f{
            "?IsAtWarWith@Diplomacy@Player@Cache@GameCore@@QEBA_NW4PlayerTypes@4@@Z", 0x0B5E00 };
        return f(this, a0);
    }

    // 0x0B5E50  IsAtWarWithHumans(void) const
    bool IsAtWarWithHumans() const {
        static Civ6SDK::GameCoreFunction<bool(__fastcall*)(const GameCore::Cache::Player::Diplomacy*)> f{
            "?IsAtWarWithHumans@Diplomacy@Player@Cache@GameCore@@QEBA_NXZ", 0x0B5E50 };
        return f(this);
    }

    // 0x0B5F40  PlayerTypes) const
    bool IsEnforcingBorders(GameCore::PlayerTypes a0) const {
        static Civ6SDK::GameCoreFunction<bool(__fastcall*)(const GameCore::Cache::Player::Diplomacy*, GameCore::PlayerTypes)> f{
            "?IsEnforcingBorders@Diplomacy@Player@Cache@GameCore@@QEBA_NW4PlayerTypes@4@@Z", 0x0B5F40 };
        return f(this, a0);
    }

    // 0x0B5F90  PlayerTypes) const
    bool IsFightingAnyJointWarWith(GameCore::PlayerTypes a0) const {
        static Civ6SDK::GameCoreFunction<bool(__fastcall*)(const GameCore::Cache::Player::Diplomacy*, GameCore::PlayerTypes)> f{
            "?IsFightingAnyJointWarWith@Diplomacy@Player@Cache@GameCore@@QEBA_NW4PlayerTypes@4@@Z", 0x0B5F90 };
        return f(this, a0);
    }

    // 0x0B5FC0  PlayerTypes) const
    bool IsFightingJointWarAgainst(GameCore::PlayerTypes a0, GameCore::PlayerTypes a1) const {
        static Civ6SDK::GameCoreFunction<bool(__fastcall*)(const GameCore::Cache::Player::Diplomacy*, GameCore::PlayerTypes, GameCore::PlayerTypes)> f{
            "?IsFightingJointWarAgainst@Diplomacy@Player@Cache@GameCore@@QEBA_NW4PlayerTypes@4@0@Z", 0x0B5FC0 };
        return f(this, a0, a1);
    }

    // 0x0B6000  PromiseTypes)
    bool IsPromiseMade(GameCore::PlayerTypes a0, GameCore::PromiseTypes a1) {
        static Civ6SDK::GameCoreFunction<bool(__fastcall*)(GameCore::Cache::Player::Diplomacy*, GameCore::PlayerTypes, GameCore::PromiseTypes)> f{
            "?IsPromiseMade@Diplomacy@Player@Cache@GameCore@@QEAA_NW4PlayerTypes@4@W4PromiseTypes@4@@Z", 0x0B6000 };
        return f(this, a0, a1);
    }

    // 0x0B6050  DiplomaticVisibilitySources)
    bool IsVisibilitySourceActive(GameCore::PlayerTypes a0, GameCore::DiplomaticVisibilitySources a1) {
        static Civ6SDK::GameCoreFunction<bool(__fastcall*)(GameCore::Cache::Player::Diplomacy*, GameCore::PlayerTypes, GameCore::DiplomaticVisibilitySources)> f{
            "?IsVisibilitySourceActive@Diplomacy@Player@Cache@GameCore@@QEAA_NW4PlayerTypes@4@W4DiplomaticVisibilitySources@4@@Z", 0x0B6050 };
        return f(this, a0, a1);
    }
};

}  // namespace Player
}  // namespace Cache
}  // namespace GameCore
