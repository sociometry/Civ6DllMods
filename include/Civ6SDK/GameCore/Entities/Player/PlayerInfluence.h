#pragma once
// ============================================================================
// Civ6SDK/GameCore/Entities/Player/PlayerInfluence.h
//
// GameCore::Player::Influence —— 影响力 / 好感度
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
class Influence {
public:
    // 0x2E8E80  AddLevyDiscountPercent(int))
    void AddLevyDiscountPercent(int a0) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Player::Influence*, int)> f{
            "?AddLevyDiscountPercent@Influence@Player@GameCore@@QEAAXH@Z", 0x2e8e80 };
        f(this, a0);
    }

    // 0x2E8ED0  BlockInfluenceFrom(enum GameCore::PlayerTypes))
    void BlockInfluenceFrom(GameCore::PlayerTypes a0) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Player::Influence*, GameCore::PlayerTypes)> f{
            "?BlockInfluenceFrom@Influence@Player@GameCore@@QEAAXW4PlayerTypes@3@@Z", 0x2e8ed0 };
        f(this, a0);
    }

    // 0x2E8F20  CanGiveInfluence(void) const)
    bool CanGiveInfluence() const {
        static Civ6SDK::GameCoreFunction<bool(__fastcall*)(const GameCore::Player::Influence*)> f{
            "?CanGiveInfluence@Influence@Player@GameCore@@QEBA_NXZ", 0x2e8f20 };
        return f(this);
    }

    // 0x2E8F80  CanGiveTokensToAnyPlayer(void) const)
    bool CanGiveTokensToAnyPlayer() const {
        static Civ6SDK::GameCoreFunction<bool(__fastcall*)(const GameCore::Player::Influence*)> f{
            "?CanGiveTokensToAnyPlayer@Influence@Player@GameCore@@QEBA_NXZ", 0x2e8f80 };
        return f(this);
    }

    // 0x2E9020  CanGiveTokensToPlayer(enum GameCore::PlayerTypes) const)
    bool CanGiveTokensToPlayer(GameCore::PlayerTypes a0) const {
        static Civ6SDK::GameCoreFunction<bool(__fastcall*)(const GameCore::Player::Influence*, GameCore::PlayerTypes)> f{
            "?CanGiveTokensToPlayer@Influence@Player@GameCore@@QEBA_NW4PlayerTypes@3@@Z", 0x2e9020 };
        return f(this, a0);
    }

    // 0x2E9100  CanLevyMilitary(enum GameCore::PlayerTypes) const)
    bool CanLevyMilitary(GameCore::PlayerTypes a0) const {
        static Civ6SDK::GameCoreFunction<bool(__fastcall*)(const GameCore::Player::Influence*, GameCore::PlayerTypes)> f{
            "?CanLevyMilitary@Influence@Player@GameCore@@QEBA_NW4PlayerTypes@3@@Z", 0x2e9100 };
        return f(this, a0);
    }

    // 0x2E9210  CanReceiveInfluence(void) const)
    bool CanReceiveInfluence() const {
        static Civ6SDK::GameCoreFunction<bool(__fastcall*)(const GameCore::Player::Influence*)> f{
            "?CanReceiveInfluence@Influence@Player@GameCore@@QEBA_NXZ", 0x2e9210 };
        return f(this);
    }

    // 0x2E9270  CanReceiveInfluenceFrom(enum GameCore::PlayerTypes) const)
    bool CanReceiveInfluenceFrom(GameCore::PlayerTypes a0) const {
        static Civ6SDK::GameCoreFunction<bool(__fastcall*)(const GameCore::Player::Influence*, GameCore::PlayerTypes)> f{
            "?CanReceiveInfluenceFrom@Influence@Player@GameCore@@QEBA_NW4PlayerTypes@3@@Z", 0x2e9270 };
        return f(this, a0);
    }

    // 0x2E92F0  ChangeBasePointsPerTurn(class FixedPointT<8>))
    void ChangeBasePointsPerTurn(Types::FixedPointT<8> a0) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Player::Influence*, Types::FixedPointT<8>)> f{
            "?ChangeBasePointsPerTurn@Influence@Player@GameCore@@QEAAXV?$FixedPointT@$07@@@Z", 0x2e92f0 };
        f(this, a0);
    }

    // 0x2E9360  ChangePointsThreshold(int))
    void ChangePointsThreshold(int a0) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Player::Influence*, int)> f{
            "?ChangePointsThreshold@Influence@Player@GameCore@@AEAAXH@Z", 0x2e9360 };
        f(this, a0);
    }

    // 0x2E93D0  ChangeSuzerainUniqueBonusDisabledCount(int))
    void ChangeSuzerainUniqueBonusDisabledCount(int a0) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Player::Influence*, int)> f{
            "?ChangeSuzerainUniqueBonusDisabledCount@Influence@Player@GameCore@@QEAAXH@Z", 0x2e93d0 };
        f(this, a0);
    }

    // 0x2E9440  ChangeTokensPerThreshold(int))
    void ChangeTokensPerThreshold(int a0) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Player::Influence*, int)> f{
            "?ChangeTokensPerThreshold@Influence@Player@GameCore@@AEAAXH@Z", 0x2e9440 };
        f(this, a0);
    }

    // 0x2E94D0  ChangeTokensReceivedModifier(enum GameCore::PlayerTypes, int))
    void ChangeTokensReceivedModifier(GameCore::PlayerTypes a0, int a1) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Player::Influence*, GameCore::PlayerTypes, int)> f{
            "?ChangeTokensReceivedModifier@Influence@Player@GameCore@@QEAAXW4PlayerTypes@3@H@Z", 0x2e94d0 };
        f(this, a0, a1);
    }

    // 0x2E9640  CheckForTokensEarned()
    void CheckForTokensEarned() {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Player::Influence*)> f{
            "?CheckForTokensEarned@Influence@Player@GameCore@@AEAAXXZ", 0x2e9640 };
        f(this);
    }

    // 0x2E9710  CheckSendTokenNotification()
    void CheckSendTokenNotification() {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Player::Influence*)> f{
            "?CheckSendTokenNotification@Influence@Player@GameCore@@AEAAXXZ", 0x2e9710 };
        f(this);
    }

    // 0x2E9740  ClearAllTokensReceived()
    void ClearAllTokensReceived() {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Player::Influence*)> f{
            "?ClearAllTokensReceived@Influence@Player@GameCore@@AEAAXXZ", 0x2e9740 };
        f(this);
    }

    // 0x2E9A40  CountTokensGivenToAnyPlayer(void) const)
    int CountTokensGivenToAnyPlayer() const {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(const GameCore::Player::Influence*)> f{
            "?CountTokensGivenToAnyPlayer@Influence@Player@GameCore@@QEBAHXZ", 0x2e9a40 };
        return f(this);
    }

    // 0x2E9B40  CountTributaries(void) const)
    int CountTributaries() const {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(const GameCore::Player::Influence*)> f{
            "?CountTributaries@Influence@Player@GameCore@@QEBAHXZ", 0x2e9b40 };
        return f(this);
    }

    // 0x2E9BD0  DecrementCopyLuxuriesCount(enum GameCore::PlayerTypes))
    void DecrementCopyLuxuriesCount(GameCore::PlayerTypes a0) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Player::Influence*, GameCore::PlayerTypes)> f{
            "?DecrementCopyLuxuriesCount@Influence@Player@GameCore@@QEAAXW4PlayerTypes@3@@Z", 0x2e9bd0 };
        f(this, a0);
    }

    // 0x2E9CF0  DecrementCopyStrategicsCount(enum GameCore::PlayerTypes))
    void DecrementCopyStrategicsCount(GameCore::PlayerTypes a0) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Player::Influence*, GameCore::PlayerTypes)> f{
            "?DecrementCopyStrategicsCount@Influence@Player@GameCore@@QEAAXW4PlayerTypes@3@@Z", 0x2e9cf0 };
        f(this, a0);
    }

    // 0x2E9D30  DecrementOpenBordersCount(enum GameCore::PlayerTypes))
    void DecrementOpenBordersCount(GameCore::PlayerTypes a0) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Player::Influence*, GameCore::PlayerTypes)> f{
            "?DecrementOpenBordersCount@Influence@Player@GameCore@@QEAAXW4PlayerTypes@3@@Z", 0x2e9d30 };
        f(this, a0);
    }

    // 0x2E9FA0  DoTurn()
    void DoTurn() {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Player::Influence*)> f{
            "?DoTurn@Influence@Player@GameCore@@QEAAXXZ", 0x2e9fa0 };
        f(this);
    }

    // 0x2EA1E0  GetEnemyNonVirtualTokensReceived(enum GameCore::PlayerTypes) const)
    int GetEnemyNonVirtualTokensReceived(GameCore::PlayerTypes a0) const {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(const GameCore::Player::Influence*, GameCore::PlayerTypes)> f{
            "?GetEnemyNonVirtualTokensReceived@Influence@Player@GameCore@@QEBAHW4PlayerTypes@3@@Z", 0x2ea1e0 };
        return f(this, a0);
    }

    // 0x2EA330  GetLevyMilitaryCost(enum GameCore::PlayerTypes) const)
    int GetLevyMilitaryCost(GameCore::PlayerTypes a0) const {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(const GameCore::Player::Influence*, GameCore::PlayerTypes)> f{
            "?GetLevyMilitaryCost@Influence@Player@GameCore@@QEBAHW4PlayerTypes@3@@Z", 0x2ea330 };
        return f(this, a0);
    }

    // 0x2EA4B0  GetLevyTurnLimit(void) const)
    int GetLevyTurnLimit() const {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(const GameCore::Player::Influence*)> f{
            "?GetLevyTurnLimit@Influence@Player@GameCore@@QEBAHXZ", 0x2ea4b0 };
        return f(this);
    }

    // 0x2EA530  GetMostTokensReceived(void) const)
    int GetMostTokensReceived() const {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(const GameCore::Player::Influence*)> f{
            "?GetMostTokensReceived@Influence@Player@GameCore@@QEBAHXZ", 0x2ea530 };
        return f(this);
    }

    // 0x2EA610  GetPointsPerTurn(void) const)
    Types::FixedPointT<8> GetPointsPerTurn() const {
        static Civ6SDK::GameCoreFunction<Types::FixedPointT<8>(__fastcall*)(const GameCore::Player::Influence*)> f{
            "?GetPointsPerTurn@Influence@Player@GameCore@@QEBA?AV?$FixedPointT@$07@@XZ", 0x2ea610 };
        return f(this);
    }

    // 0x2EA770  GetTotalTokensReceived(void) const)
    int GetTotalTokensReceived() const {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(const GameCore::Player::Influence*)> f{
            "?GetTotalTokensReceived@Influence@Player@GameCore@@QEBAHXZ", 0x2ea770 };
        return f(this);
    }

    // 0x2EA8A0  GetYieldFromGivenTokens(enum GameCore::YieldTypes) const)
    Types::FixedPointT<8> GetYieldFromGivenTokens(GameCore::YieldTypes a0) const {
        static Civ6SDK::GameCoreFunction<Types::FixedPointT<8>(__fastcall*)(const GameCore::Player::Influence*, GameCore::YieldTypes)> f{
            "?GetYieldFromGivenTokens@Influence@Player@GameCore@@QEBA?AV?$FixedPointT@$07@@W4YieldTypes@3@@Z", 0x2ea8a0 };
        return f(this, a0);
    }

    // 0x2EA910  GetYieldFromTributaries(enum GameCore::YieldTypes) const)
    Types::FixedPointT<8> GetYieldFromTributaries(GameCore::YieldTypes a0) const {
        static Civ6SDK::GameCoreFunction<Types::FixedPointT<8>(__fastcall*)(const GameCore::Player::Influence*, GameCore::YieldTypes)> f{
            "?GetYieldFromTributaries@Influence@Player@GameCore@@QEBA?AV?$FixedPointT@$07@@W4YieldTypes@3@@Z", 0x2ea910 };
        return f(this, a0);
    }

    // 0x2EA980  GetYieldModifierFromTributaries(enum GameCore::YieldTypes) const)
    Types::FixedPointT<8> GetYieldModifierFromTributaries(GameCore::YieldTypes a0) const {
        static Civ6SDK::GameCoreFunction<Types::FixedPointT<8>(__fastcall*)(const GameCore::Player::Influence*, GameCore::YieldTypes)> f{
            "?GetYieldModifierFromTributaries@Influence@Player@GameCore@@QEBA?AV?$FixedPointT@$07@@W4YieldTypes@3@@Z", 0x2ea980 };
        return f(this, a0);
    }

    // 0x2EAAB0  GiveFreeTokenToPlayer(enum GameCore::PlayerTypes))
    bool GiveFreeTokenToPlayer(GameCore::PlayerTypes a0) {
        static Civ6SDK::GameCoreFunction<bool(__fastcall*)(GameCore::Player::Influence*, GameCore::PlayerTypes)> f{
            "?GiveFreeTokenToPlayer@Influence@Player@GameCore@@QEAA_NW4PlayerTypes@3@@Z", 0x2eaab0 };
        return f(this, a0);
    }

    // 0x2EADA0  GiveTokenToPlayer(enum GameCore::PlayerTypes))
    bool GiveTokenToPlayer(GameCore::PlayerTypes a0) {
        static Civ6SDK::GameCoreFunction<bool(__fastcall*)(GameCore::Player::Influence*, GameCore::PlayerTypes)> f{
            "?GiveTokenToPlayer@Influence@Player@GameCore@@QEAA_NW4PlayerTypes@3@@Z", 0x2eada0 };
        return f(this, a0);
    }

    // 0x2EADF0  GrantPlayerSuzerainship(enum GameCore::PlayerTypes))
    void GrantPlayerSuzerainship(GameCore::PlayerTypes a0) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Player::Influence*, GameCore::PlayerTypes)> f{
            "?GrantPlayerSuzerainship@Influence@Player@GameCore@@QEAAXW4PlayerTypes@3@@Z", 0x2eadf0 };
        f(this, a0);
    }

    // 0x2EAEF0  IncrementCopyLuxuriesCount(enum GameCore::PlayerTypes))
    void IncrementCopyLuxuriesCount(GameCore::PlayerTypes a0) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Player::Influence*, GameCore::PlayerTypes)> f{
            "?IncrementCopyLuxuriesCount@Influence@Player@GameCore@@QEAAXW4PlayerTypes@3@@Z", 0x2eaef0 };
        f(this, a0);
    }

    // 0x2EB010  IncrementCopyStrategicsCount(enum GameCore::PlayerTypes))
    void IncrementCopyStrategicsCount(GameCore::PlayerTypes a0) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Player::Influence*, GameCore::PlayerTypes)> f{
            "?IncrementCopyStrategicsCount@Influence@Player@GameCore@@QEAAXW4PlayerTypes@3@@Z", 0x2eb010 };
        f(this, a0);
    }

    // 0x2EB050  IncrementLevyTurnCounter()
    void IncrementLevyTurnCounter() {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Player::Influence*)> f{
            "?IncrementLevyTurnCounter@Influence@Player@GameCore@@AEAAXXZ", 0x2eb050 };
        f(this);
    }

    // 0x2EB230  IncrementOpenBordersCount(enum GameCore::PlayerTypes))
    void IncrementOpenBordersCount(GameCore::PlayerTypes a0) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Player::Influence*, GameCore::PlayerTypes)> f{
            "?IncrementOpenBordersCount@Influence@Player@GameCore@@QEAAXW4PlayerTypes@3@@Z", 0x2eb230 };
        f(this, a0);
    }

    // 0x2EB2F0  Initialize(class GameCore::Player::Instance *))
    void Initialize(GameCore::Player::Instance* a0) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Player::Influence*, GameCore::Player::Instance*)> f{
            "?Initialize@Influence@Player@GameCore@@QEAAXPEAVInstance@23@@Z", 0x2eb2f0 };
        f(this, a0);
    }

    // 0x2EB380  InitializeLogging(void) const)
    void InitializeLogging() const {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(const GameCore::Player::Influence*)> f{
            "?InitializeLogging@Influence@Player@GameCore@@AEBAXXZ", 0x2eb380 };
        f(this);
    }

    // 0x2EB410  LevyMilitary(enum GameCore::PlayerTypes))
    void LevyMilitary(GameCore::PlayerTypes a0) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Player::Influence*, GameCore::PlayerTypes)> f{
            "?LevyMilitary@Influence@Player@GameCore@@QEAAXW4PlayerTypes@3@@Z", 0x2eb410 };
        f(this, a0);
    }

    // 0x2EB640  LogEvent(char const *, enum GameCore::PlayerTypes, enum GameCore::PlayerTypes))
    void LogEvent(char const* a0, GameCore::PlayerTypes a1, GameCore::PlayerTypes a2) const {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(const GameCore::Player::Influence*, char const*, GameCore::PlayerTypes, GameCore::PlayerTypes)> f{
            "?LogEvent@Influence@Player@GameCore@@AEBAXPEBDW4PlayerTypes@3@1@Z", 0x2eb640 };
        f(this, a0, a1, a2);
    }

    // 0x2EB730  LogTokenGiven(enum GameCore::PlayerTypes, enum GameCore::PlayerTypes, bool) const)
    void LogTokenGiven(GameCore::PlayerTypes a0, GameCore::PlayerTypes a1, bool a2) const {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(const GameCore::Player::Influence*, GameCore::PlayerTypes, GameCore::PlayerTypes, bool)> f{
            "?LogTokenGiven@Influence@Player@GameCore@@AEBAXW4PlayerTypes@3@0_N@Z", 0x2eb730 };
        f(this, a0, a1, a2);
    }

    // 0x2EB820  ManageIndividualLevies()
    void ManageIndividualLevies() {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Player::Influence*)> f{
            "?ManageIndividualLevies@Influence@Player@GameCore@@AEAAXXZ", 0x2eb820 };
        f(this);
    }

    // 0x2EBAD0  OnCityLiberated(enum GameCore::PlayerTypes, class GameCore::City::Instance const *))
    void OnCityLiberated(GameCore::PlayerTypes a0, GameCore::City::Instance const* a1) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Player::Influence*, GameCore::PlayerTypes, GameCore::City::Instance const*)> f{
            "?OnCityLiberated@Influence@Player@GameCore@@QEAAXW4PlayerTypes@3@PEBVInstance@City@3@@Z", 0x2ebad0 };
        f(this, a0, a1);
    }

    // 0x2EBBC0  OnGovernmentEnacted(class GameCore::Player::Instance *, enum GameCore::GovernmentTypes))
    void OnGovernmentEnacted(GameCore::Player::Instance* a0, GameCore::GovernmentTypes a1) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Player::Influence*, GameCore::Player::Instance*, GameCore::GovernmentTypes)> f{
            "?OnGovernmentEnacted@Influence@Player@GameCore@@QEAAXPEAVInstance@23@W4GovernmentTypes@3@@Z", 0x2ebbc0 };
        f(this, a0, a1);
    }

    // 0x2EBCA0  OnGovernmentRetracted(class GameCore::Player::Instance *, enum GameCore::GovernmentTypes))
    void OnGovernmentRetracted(GameCore::Player::Instance* a0, GameCore::GovernmentTypes a1) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Player::Influence*, GameCore::Player::Instance*, GameCore::GovernmentTypes)> f{
            "?OnGovernmentRetracted@Influence@Player@GameCore@@QEAAXPEAVInstance@23@W4GovernmentTypes@3@@Z", 0x2ebca0 };
        f(this, a0, a1);
    }

    // 0x2EBD80  OnPeaceDeclared(class GameCore::Player::Instance *, class GameCore::Player::Instance )
    void OnPeaceDeclared(GameCore::Player::Instance* a0, GameCore::Player::Instance* a1) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Player::Influence*, GameCore::Player::Instance*, GameCore::Player::Instance*)> f{
            "?OnPeaceDeclared@Influence@Player@GameCore@@QEAAXPEAVInstance@23@0@Z", 0x2ebd80 };
        f(this, a0, a1);
    }

    // 0x2EBE70  OnPlayerResourcesChanged(class GameCore::Player::Instance *, enum GameCore::ResourceTypes, enu)
    void OnPlayerResourcesChanged(GameCore::Player::Instance* a0, GameCore::ResourceTypes a1, GameCore::ResourceOwnershipTypes a2, int a3) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Player::Influence*, GameCore::Player::Instance*, GameCore::ResourceTypes, GameCore::ResourceOwnershipTypes, int)> f{
            "?OnPlayerResourcesChanged@Influence@Player@GameCore@@QEAAXPEAVInstance@23@W4ResourceTypes@3@W4ResourceOwnershipTypes@3@H@Z", 0x2ebe70 };
        f(this, a0, a1, a2, a3);
    }

    // 0x2EC100  OnPlayersMet(class GameCore::Player::Instance *, class GameCore::Player::Instance )
    void OnPlayersMet(GameCore::Player::Instance* a0, GameCore::Player::Instance* a1) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Player::Influence*, GameCore::Player::Instance*, GameCore::Player::Instance*)> f{
            "?OnPlayersMet@Influence@Player@GameCore@@QEAAXPEAVInstance@23@0@Z", 0x2ec100 };
        f(this, a0, a1);
    }

    // 0x2EC570  OnWarDeclared(class GameCore::Player::Instance *, class GameCore::Player::Instance )
    void OnWarDeclared(GameCore::Player::Instance* a0, GameCore::Player::Instance* a1, GameCore::WarTypes a2) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Player::Influence*, GameCore::Player::Instance*, GameCore::Player::Instance*, GameCore::WarTypes)> f{
            "?OnWarDeclared@Influence@Player@GameCore@@QEAAXPEAVInstance@23@0W4WarTypes@3@@Z", 0x2ec570 };
        f(this, a0, a1, a2);
    }

    // 0x2EC650  RemoveLevyDiscountPercent(int))
    void RemoveLevyDiscountPercent(int a0) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Player::Influence*, int)> f{
            "?RemoveLevyDiscountPercent@Influence@Player@GameCore@@QEAAXH@Z", 0x2ec650 };
        f(this, a0);
    }

    // 0x2EC6C0  RemoveNonSuzerainTokens()
    void RemoveNonSuzerainTokens() {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Player::Influence*)> f{
            "?RemoveNonSuzerainTokens@Influence@Player@GameCore@@QEAAXXZ", 0x2ec6c0 };
        f(this);
    }

    // 0x2EC9E0  Reset()
    void Reset() {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Player::Influence*)> f{
            "?Reset@Influence@Player@GameCore@@QEAAXXZ", 0x2ec9e0 };
        f(this);
    }

    // 0x2ED120  ResetLevyTurnCounter()
    void ResetLevyTurnCounter() {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Player::Influence*)> f{
            "?ResetLevyTurnCounter@Influence@Player@GameCore@@AEAAXXZ", 0x2ed120 };
        f(this);
    }

    // 0x2ED1C0  ReturnLeviedMilitary(enum GameCore::PlayerTypes))
    void ReturnLeviedMilitary(GameCore::PlayerTypes a0) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Player::Influence*, GameCore::PlayerTypes)> f{
            "?ReturnLeviedMilitary@Influence@Player@GameCore@@QEAAXW4PlayerTypes@3@@Z", 0x2ed1c0 };
        f(this, a0);
    }

    // 0x2ED3A0  SetBasePointsPerTurn(class FixedPointT<8>))
    void SetBasePointsPerTurn(Types::FixedPointT<8> a0) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Player::Influence*, Types::FixedPointT<8>)> f{
            "?SetBasePointsPerTurn@Influence@Player@GameCore@@QEAAXV?$FixedPointT@$07@@@Z", 0x2ed3a0 };
        f(this, a0);
    }

    // 0x2ED400  SetDuplicateFirstTokens(int))
    void SetDuplicateFirstTokens(int a0) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Player::Influence*, int)> f{
            "?SetDuplicateFirstTokens@Influence@Player@GameCore@@QEAAXH@Z", 0x2ed400 };
        f(this, a0);
    }

    // 0x2ED490  SetDuplicateTokensWhenRivalGovernment(int))
    void SetDuplicateTokensWhenRivalGovernment(int a0) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Player::Influence*, int)> f{
            "?SetDuplicateTokensWhenRivalGovernment@Influence@Player@GameCore@@QEAAXH@Z", 0x2ed490 };
        f(this, a0);
    }

    // 0x2ED520  SetDuplicateTokensWhenSameReligion(int))
    void SetDuplicateTokensWhenSameReligion(int a0) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Player::Influence*, int)> f{
            "?SetDuplicateTokensWhenSameReligion@Influence@Player@GameCore@@QEAAXH@Z", 0x2ed520 };
        f(this, a0);
    }

    // 0x2ED5B0  SetDuplicateTokensWhenTradeRouteTo(int))
    void SetDuplicateTokensWhenTradeRouteTo(int a0) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Player::Influence*, int)> f{
            "?SetDuplicateTokensWhenTradeRouteTo@Influence@Player@GameCore@@QEAAXH@Z", 0x2ed5b0 };
        f(this, a0);
    }

    // 0x2ED640  SetGivingTokensConsidered(bool))
    void SetGivingTokensConsidered(bool a0) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Player::Influence*, bool)> f{
            "?SetGivingTokensConsidered@Influence@Player@GameCore@@QEAAX_N@Z", 0x2ed640 };
        f(this, a0);
    }

    // 0x2ED6A0  SetPointsEarned(class FixedPointT<8>))
    void SetPointsEarned(Types::FixedPointT<8> a0) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Player::Influence*, Types::FixedPointT<8>)> f{
            "?SetPointsEarned@Influence@Player@GameCore@@AEAAXV?$FixedPointT@$07@@@Z", 0x2ed6a0 };
        f(this, a0);
    }

    // 0x2ED740  SetTokensOnFirstToMeet(int))
    void SetTokensOnFirstToMeet(int a0) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Player::Influence*, int)> f{
            "?SetTokensOnFirstToMeet@Influence@Player@GameCore@@QEAAXH@Z", 0x2ed740 };
        f(this, a0);
    }

    // 0x2ED7D0  SetTokensOnTradeRouteStarted(int))
    void SetTokensOnTradeRouteStarted(int a0) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Player::Influence*, int)> f{
            "?SetTokensOnTradeRouteStarted@Influence@Player@GameCore@@QEAAXH@Z", 0x2ed7d0 };
        f(this, a0);
    }

    // 0x2ED860  SetTokensReceived(enum GameCore::PlayerTypes, int))
    void SetTokensReceived(GameCore::PlayerTypes a0, int a1) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Player::Influence*, GameCore::PlayerTypes, int)> f{
            "?SetTokensReceived@Influence@Player@GameCore@@AEAAXW4PlayerTypes@3@H@Z", 0x2ed860 };
        f(this, a0, a1);
    }

    // 0x2EDB00  SetTokensToGive(int))
    void SetTokensToGive(int a0) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Player::Influence*, int)> f{
            "?SetTokensToGive@Influence@Player@GameCore@@QEAAXH@Z", 0x2edb00 };
        f(this, a0);
    }

    // 0x2EDBE0  SetVirtualTokensReceived(enum GameCore::PlayerTypes, int))
    void SetVirtualTokensReceived(GameCore::PlayerTypes a0, int a1) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Player::Influence*, GameCore::PlayerTypes, int)> f{
            "?SetVirtualTokensReceived@Influence@Player@GameCore@@AEAAXW4PlayerTypes@3@H@Z", 0x2edbe0 };
        f(this, a0, a1);
    }

    // 0x2EDD50  SetYieldModifierPerTributary(enum GameCore::YieldTypes, class FixedPointT<8>))
    void SetYieldModifierPerTributary(GameCore::YieldTypes a0, Types::FixedPointT<8> a1) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Player::Influence*, GameCore::YieldTypes, Types::FixedPointT<8>)> f{
            "?SetYieldModifierPerTributary@Influence@Player@GameCore@@QEAAXW4YieldTypes@3@V?$FixedPointT@$07@@@Z", 0x2edd50 };
        f(this, a0, a1);
    }

    // 0x2EDDA0  SetYieldPerGivenToken(enum GameCore::YieldTypes, class FixedPointT<8>))
    void SetYieldPerGivenToken(GameCore::YieldTypes a0, Types::FixedPointT<8> a1) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Player::Influence*, GameCore::YieldTypes, Types::FixedPointT<8>)> f{
            "?SetYieldPerGivenToken@Influence@Player@GameCore@@QEAAXW4YieldTypes@3@V?$FixedPointT@$07@@@Z", 0x2edda0 };
        f(this, a0, a1);
    }

    // 0x2EDDF0  SetYieldPerTributary(enum GameCore::YieldTypes, class FixedPointT<8>))
    void SetYieldPerTributary(GameCore::YieldTypes a0, Types::FixedPointT<8> a1) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Player::Influence*, GameCore::YieldTypes, Types::FixedPointT<8>)> f{
            "?SetYieldPerTributary@Influence@Player@GameCore@@QEAAXW4YieldTypes@3@V?$FixedPointT@$07@@@Z", 0x2eddf0 };
        f(this, a0, a1);
    }

    // 0x2EDE40  UnblockInfluenceFrom(enum GameCore::PlayerTypes))
    void UnblockInfluenceFrom(GameCore::PlayerTypes a0) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Player::Influence*, GameCore::PlayerTypes)> f{
            "?UnblockInfluenceFrom@Influence@Player@GameCore@@QEAAXW4PlayerTypes@3@@Z", 0x2ede40 };
        f(this, a0);
    }

    // 0x2EDE70  Uninitialize()
    void Uninitialize() {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Player::Influence*)> f{
            "?Uninitialize@Influence@Player@GameCore@@QEAAXXZ", 0x2ede70 };
        f(this);
    }

    // 0x2EDF20  UpdateSuzerain()
    void UpdateSuzerain() {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Player::Influence*)> f{
            "?UpdateSuzerain@Influence@Player@GameCore@@AEAAXXZ", 0x2edf20 };
        f(this);
    }
};

}  // namespace Player
}  // namespace GameCore

