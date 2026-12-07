#pragma once
// ============================================================================
// Civ6SDK/GameCore/Entities/Game/GameGreatPeople.h
//
// GameCore::Game::GreatPeople —— 伟人系统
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
namespace Game {
class GreatPeople {
public:
    // 0x209660  AddGuarantee(enum GameCore::PlayerTypes, enum GameCore::GreatPersonClassTypes, enu)
    void AddGuarantee(GameCore::PlayerTypes a0, GameCore::GreatPersonClassTypes a1, GameCore::EraTypes a2) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Game::GreatPeople*, GameCore::PlayerTypes, GameCore::GreatPersonClassTypes, GameCore::EraTypes)> f{
            "?AddGuarantee@GreatPeople@Game@GameCore@@QEAAXW4PlayerTypes@3@W4GreatPersonClassTypes@3@W4EraTypes@3@@Z", 0x209660 };
        f(this, a0, a1, a2);
    }

    // 0x2096D0  AwardFreePersonByClass(enum GameCore::PlayerTypes, enum GameCore::GreatPersonClassTypes))
    bool AwardFreePersonByClass(GameCore::PlayerTypes a0, GameCore::GreatPersonClassTypes a1) {
        static Civ6SDK::GameCoreFunction<bool(__fastcall*)(GameCore::Game::GreatPeople*, GameCore::PlayerTypes, GameCore::GreatPersonClassTypes)> f{
            "?AwardFreePersonByClass@GreatPeople@Game@GameCore@@QEAA_NW4PlayerTypes@3@W4GreatPersonClassTypes@3@@Z", 0x2096d0 };
        return f(this, a0, a1);
    }

    // 0x2097B0  CalculatePersonCost(enum GameCore::GreatPersonClassTypes, enum GameCore::EraTypes) const)
    int CalculatePersonCost(GameCore::GreatPersonClassTypes a0, GameCore::EraTypes a1) const {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(const GameCore::Game::GreatPeople*, GameCore::GreatPersonClassTypes, GameCore::EraTypes)> f{
            "?CalculatePersonCost@GreatPeople@Game@GameCore@@AEBAHW4GreatPersonClassTypes@3@W4EraTypes@3@@Z", 0x2097b0 };
        return f(this, a0, a1);
    }

    // 0x209920  CanClaimPerson(enum GameCore::PlayerTypes, enum GameCore::GreatPersonIndividualTypes)
    bool CanClaimPerson(GameCore::PlayerTypes a0, GameCore::GreatPersonIndividualTypes a1) const {
        static Civ6SDK::GameCoreFunction<bool(__fastcall*)(const GameCore::Game::GreatPeople*, GameCore::PlayerTypes, GameCore::GreatPersonIndividualTypes)> f{
            "?CanClaimPerson@GreatPeople@Game@GameCore@@QEBA_NW4PlayerTypes@3@W4GreatPersonIndividualTypes@3@@Z", 0x209920 };
        return f(this, a0, a1);
    }

    // 0x20A0C0  CanPatronizePerson(enum GameCore::PlayerTypes, enum GameCore::GreatPersonIndividualTypes)
    bool CanPatronizePerson(GameCore::PlayerTypes a0, GameCore::GreatPersonIndividualTypes a1, GameCore::YieldTypes a2) const {
        static Civ6SDK::GameCoreFunction<bool(__fastcall*)(const GameCore::Game::GreatPeople*, GameCore::PlayerTypes, GameCore::GreatPersonIndividualTypes, GameCore::YieldTypes)> f{
            "?CanPatronizePerson@GreatPeople@Game@GameCore@@QEBA_NW4PlayerTypes@3@W4GreatPersonIndividualTypes@3@W4YieldTypes@3@@Z", 0x20a0c0 };
        return f(this, a0, a1, a2);
    }

    // 0x20A1F0  CanRecruitPerson(enum GameCore::PlayerTypes, enum GameCore::GreatPersonIndividualTypes)
    bool CanRecruitPerson(GameCore::PlayerTypes a0, GameCore::GreatPersonIndividualTypes a1) const {
        static Civ6SDK::GameCoreFunction<bool(__fastcall*)(const GameCore::Game::GreatPeople*, GameCore::PlayerTypes, GameCore::GreatPersonIndividualTypes)> f{
            "?CanRecruitPerson@GreatPeople@Game@GameCore@@QEBA_NW4PlayerTypes@3@W4GreatPersonIndividualTypes@3@@Z", 0x20a1f0 };
        return f(this, a0, a1);
    }

    // 0x20A2B0  CanRejectPerson(enum GameCore::PlayerTypes, enum GameCore::GreatPersonIndividualTypes)
    bool CanRejectPerson(GameCore::PlayerTypes a0, GameCore::GreatPersonIndividualTypes a1) const {
        static Civ6SDK::GameCoreFunction<bool(__fastcall*)(const GameCore::Game::GreatPeople*, GameCore::PlayerTypes, GameCore::GreatPersonIndividualTypes)> f{
            "?CanRejectPerson@GreatPeople@Game@GameCore@@QEBA_NW4PlayerTypes@3@W4GreatPersonIndividualTypes@3@@Z", 0x20a2b0 };
        return f(this, a0, a1);
    }

    // 0x20A380  CheckGuarantees(enum GameCore::EraTypes, enum GameCore::PlayerTypes))
    void CheckGuarantees(GameCore::EraTypes a0, GameCore::PlayerTypes a1) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Game::GreatPeople*, GameCore::EraTypes, GameCore::PlayerTypes)> f{
            "?CheckGuarantees@GreatPeople@Game@GameCore@@AEAAXW4EraTypes@3@W4PlayerTypes@3@@Z", 0x20a380 };
        f(this, a0, a1);
    }

    // 0x20A6D0  CheckLapsedClaims()
    void CheckLapsedClaims() {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Game::GreatPeople*)> f{
            "?CheckLapsedClaims@GreatPeople@Game@GameCore@@AEAAXXZ", 0x20a6d0 };
        f(this);
    }

    // 0x20A740  ClaimPerson(enum GameCore::PlayerTypes, enum GameCore::GreatPersonIndividualTypes)
    void ClaimPerson(GameCore::PlayerTypes a0, GameCore::GreatPersonIndividualTypes a1) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Game::GreatPeople*, GameCore::PlayerTypes, GameCore::GreatPersonIndividualTypes)> f{
            "?ClaimPerson@GreatPeople@Game@GameCore@@QEAAXW4PlayerTypes@3@W4GreatPersonIndividualTypes@3@@Z", 0x20a740 };
        f(this, a0, a1);
    }

    // 0x20AFD0  DoTurn()
    void DoTurn() {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Game::GreatPeople*)> f{
            "?DoTurn@GreatPeople@Game@GameCore@@UEAAXXZ", 0x20afd0 };
        f(this);
    }

    // 0x20C980  GetClassOfIndividual(enum GameCore::GreatPersonIndividualTypes) const)
    GameCore::GreatPersonClassTypes GetClassOfIndividual(GameCore::GreatPersonIndividualTypes a0) const {
        static Civ6SDK::GameCoreFunction<GameCore::GreatPersonClassTypes(__fastcall*)(const GameCore::Game::GreatPeople*, GameCore::GreatPersonIndividualTypes)> f{
            "?GetClassOfIndividual@GreatPeople@Game@GameCore@@AEBA?AW4GreatPersonClassTypes@3@W4GreatPersonIndividualTypes@3@@Z", 0x20c980 };
        return f(this, a0);
    }

    // 0x20CA50  GetMaximumPeopleAllowedInTimeline(enum GameCore::GreatPersonClassTypes, bool) const)
    int GetMaximumPeopleAllowedInTimeline(GameCore::GreatPersonClassTypes a0, bool a1) const {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(const GameCore::Game::GreatPeople*, GameCore::GreatPersonClassTypes, bool)> f{
            "?GetMaximumPeopleAllowedInTimeline@GreatPeople@Game@GameCore@@AEBAHW4GreatPersonClassTypes@3@_N@Z", 0x20ca50 };
        return f(this, a0, a1);
    }

    // 0x20D030  GetPatronizeCost(enum GameCore::PlayerTypes, enum GameCore::GreatPersonIndividualTypes)
    int GetPatronizeCost(GameCore::PlayerTypes a0, GameCore::GreatPersonIndividualTypes a1, GameCore::YieldTypes a2) const {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(const GameCore::Game::GreatPeople*, GameCore::PlayerTypes, GameCore::GreatPersonIndividualTypes, GameCore::YieldTypes)> f{
            "?GetPatronizeCost@GreatPeople@Game@GameCore@@QEBAHW4PlayerTypes@3@W4GreatPersonIndividualTypes@3@W4YieldTypes@3@@Z", 0x20d030 };
        return f(this, a0, a1, a2);
    }

    // 0x20D1E0  GetRecruitCost(enum GameCore::PlayerTypes, enum GameCore::GreatPersonIndividualTypes)
    int GetRecruitCost(GameCore::PlayerTypes a0, GameCore::GreatPersonIndividualTypes a1) const {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(const GameCore::Game::GreatPeople*, GameCore::PlayerTypes, GameCore::GreatPersonIndividualTypes)> f{
            "?GetRecruitCost@GreatPeople@Game@GameCore@@QEBAHW4PlayerTypes@3@W4GreatPersonIndividualTypes@3@@Z", 0x20d1e0 };
        return f(this, a0, a1);
    }

    // 0x20D250  GetRejectCost(enum GameCore::PlayerTypes, enum GameCore::GreatPersonIndividualTypes)
    int GetRejectCost(GameCore::PlayerTypes a0, GameCore::GreatPersonIndividualTypes a1) const {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(const GameCore::Game::GreatPeople*, GameCore::PlayerTypes, GameCore::GreatPersonIndividualTypes)> f{
            "?GetRejectCost@GreatPeople@Game@GameCore@@QEBAHW4PlayerTypes@3@W4GreatPersonIndividualTypes@3@@Z", 0x20d250 };
        return f(this, a0, a1);
    }

    // 0x20D6E0  GreatPersonClassTypeForUnitHash(unsigned int) const)
    GameCore::GreatPersonClassTypes GreatPersonClassTypeForUnitHash(unsigned int a0) const {
        static Civ6SDK::GameCoreFunction<GameCore::GreatPersonClassTypes(__fastcall*)(const GameCore::Game::GreatPeople*, unsigned int)> f{
            "?GreatPersonClassTypeForUnitHash@GreatPeople@Game@GameCore@@QEBA?AW4GreatPersonClassTypes@3@I@Z", 0x20d6e0 };
        return f(this, a0);
    }

    // 0x20D730  HasPassiveEffect(enum GameCore::GreatPersonIndividualTypes) const)
    bool HasPassiveEffect(GameCore::GreatPersonIndividualTypes a0) const {
        static Civ6SDK::GameCoreFunction<bool(__fastcall*)(const GameCore::Game::GreatPeople*, GameCore::GreatPersonIndividualTypes)> f{
            "?HasPassiveEffect@GreatPeople@Game@GameCore@@QEBA_NW4GreatPersonIndividualTypes@3@@Z", 0x20d730 };
        return f(this, a0);
    }

    // 0x20D840  InitializeLogging(void) const)
    void InitializeLogging() const {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(const GameCore::Game::GreatPeople*)> f{
            "?InitializeLogging@GreatPeople@Game@GameCore@@AEBAXXZ", 0x20d840 };
        f(this);
    }

    // 0x20D8B0  InitializeTimeline()
    void InitializeTimeline() {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Game::GreatPeople*)> f{
            "?InitializeTimeline@GreatPeople@Game@GameCore@@AEAAXXZ", 0x20d8b0 };
        f(this);
    }

    // 0x20DC30  OnGreatPersonPointsChanged(class GameCore::Player::Instance *, enum GameCore::GreatPersonClassTy)
    void OnGreatPersonPointsChanged(GameCore::Player::Instance* a0, GameCore::GreatPersonClassTypes a1, Types::FixedPointT<8> a2, Types::FixedPointT<8> a3) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Game::GreatPeople*, GameCore::Player::Instance*, GameCore::GreatPersonClassTypes, Types::FixedPointT<8>, Types::FixedPointT<8>)> f{
            "?OnGreatPersonPointsChanged@GreatPeople@Game@GameCore@@AEAAXPEAVInstance@Player@3@W4GreatPersonClassTypes@3@V?$FixedPointT@$07@@2@Z", 0x20dc30 };
        f(this, a0, a1, a2, a3);
    }

    // 0x20DDA0  PatronizePerson(enum GameCore::PlayerTypes, enum GameCore::GreatPersonIndividualTypes)
    void PatronizePerson(GameCore::PlayerTypes a0, GameCore::GreatPersonIndividualTypes a1, GameCore::YieldTypes a2) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Game::GreatPeople*, GameCore::PlayerTypes, GameCore::GreatPersonIndividualTypes, GameCore::YieldTypes)> f{
            "?PatronizePerson@GreatPeople@Game@GameCore@@QEAAXW4PlayerTypes@3@W4GreatPersonIndividualTypes@3@W4YieldTypes@3@@Z", 0x20dda0 };
        f(this, a0, a1, a2);
    }

    // 0x20E050  RecruitPerson(enum GameCore::PlayerTypes, enum GameCore::GreatPersonIndividualTypes)
    void RecruitPerson(GameCore::PlayerTypes a0, GameCore::GreatPersonIndividualTypes a1) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Game::GreatPeople*, GameCore::PlayerTypes, GameCore::GreatPersonIndividualTypes)> f{
            "?RecruitPerson@GreatPeople@Game@GameCore@@QEAAXW4PlayerTypes@3@W4GreatPersonIndividualTypes@3@@Z", 0x20e050 };
        f(this, a0, a1);
    }

    // 0x20E2F0  RejectPerson(enum GameCore::PlayerTypes, enum GameCore::GreatPersonIndividualTypes)
    void RejectPerson(GameCore::PlayerTypes a0, GameCore::GreatPersonIndividualTypes a1) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Game::GreatPeople*, GameCore::PlayerTypes, GameCore::GreatPersonIndividualTypes)> f{
            "?RejectPerson@GreatPeople@Game@GameCore@@QEAAXW4PlayerTypes@3@W4GreatPersonIndividualTypes@3@@Z", 0x20e2f0 };
        f(this, a0, a1);
    }

    // 0x20E7E0  Reset()
    void Reset() {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Game::GreatPeople*)> f{
            "?Reset@GreatPeople@Game@GameCore@@UEAAXXZ", 0x20e7e0 };
        f(this);
    }

    // 0x20EAE0  SubscribeToSignals()
    void SubscribeToSignals() {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Game::GreatPeople*)> f{
            "?SubscribeToSignals@GreatPeople@Game@GameCore@@AEAAXXZ", 0x20eae0 };
        f(this);
    }

    // 0x20ED40  Uninitialize()
    void Uninitialize() {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Game::GreatPeople*)> f{
            "?Uninitialize@GreatPeople@Game@GameCore@@UEAAXXZ", 0x20ed40 };
        f(this);
    }
};

}  // namespace Game
}  // namespace GameCore

