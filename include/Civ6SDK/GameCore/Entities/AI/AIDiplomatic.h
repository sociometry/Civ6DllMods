#pragma once
// ============================================================================
// Civ6SDK/GameCore/Entities/AI/AIDiplomatic.h
//
// GameCore::AI::Diplomatic —— 外交 AI（态度 / 提案）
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
namespace AI {
class Diplomatic {
public:
    // 0x42AC50  AddPlayerAgenda(enum GameCore::AgendaTypes))
    void AddPlayerAgenda(GameCore::AgendaTypes a0) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::AI::Diplomatic*, GameCore::AgendaTypes)> f{
            "?AddPlayerAgenda@Diplomatic@AI@GameCore@@QEAAXW4AgendaTypes@3@@Z", 0x42ac50 };
        f(this, a0);
    }

    // 0x42ACE0  AdjustAllianceCosts()
    void AdjustAllianceCosts() {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::AI::Diplomatic*)> f{
            "?AdjustAllianceCosts@Diplomatic@AI@GameCore@@AEAAXXZ", 0x42ace0 };
        f(this);
    }

    // 0x42B0A0  AdjustBaseDiplomacy(enum GameCore::PlayerTypes, int))
    void AdjustBaseDiplomacy(GameCore::PlayerTypes a0, int a1) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::AI::Diplomatic*, GameCore::PlayerTypes, int)> f{
            "?AdjustBaseDiplomacy@Diplomatic@AI@GameCore@@UEAAXW4PlayerTypes@3@H@Z", 0x42b0a0 };
        f(this, a0, a1);
    }

    // 0x42B110  AdjustDiplomaticScore(class FixedPointT<8>, enum GameCore::PlayerTypes, enum GameCore::Dipl)
    void AdjustDiplomaticScore(Types::FixedPointT<8> a0, GameCore::PlayerTypes a1, GameCore::DiplomaticVisibilityTypes a2) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::AI::Diplomatic*, Types::FixedPointT<8>, GameCore::PlayerTypes, GameCore::DiplomaticVisibilityTypes)> f{
            "?AdjustDiplomaticScore@Diplomatic@AI@GameCore@@UEAAXV?$FixedPointT@$07@@W4PlayerTypes@3@W4DiplomaticVisibilityTypes@3@@Z", 0x42b110 };
        f(this, a0, a1, a2);
    }

    // 0x42B1C0  AnalyzeDiplomaticPartners()
    void AnalyzeDiplomaticPartners() {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::AI::Diplomatic*)> f{
            "?AnalyzeDiplomaticPartners@Diplomatic@AI@GameCore@@AEAAXXZ", 0x42b1c0 };
        f(this);
    }

    // 0x42B530  CalculateThreatAndTrust()
    void CalculateThreatAndTrust() {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::AI::Diplomatic*)> f{
            "?CalculateThreatAndTrust@Diplomatic@AI@GameCore@@AEAAXXZ", 0x42b530 };
        f(this);
    }

    // 0x42D020  ClearExcludedItem(enum GameCore::PlayerTypes, unsigned int, unsigned int))
    void ClearExcludedItem(GameCore::PlayerTypes a0, unsigned int a1, unsigned int a2) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::AI::Diplomatic*, GameCore::PlayerTypes, unsigned int, unsigned int)> f{
            "?ClearExcludedItem@Diplomatic@AI@GameCore@@QEAAXW4PlayerTypes@3@II@Z", 0x42d020 };
        f(this, a0, a1, a2);
    }

    // 0x430B20  GetDiplomaticScore(enum GameCore::PlayerTypes) const)
    int GetDiplomaticScore(GameCore::PlayerTypes a0) const {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(const GameCore::AI::Diplomatic*, GameCore::PlayerTypes)> f{
            "?GetDiplomaticScore@Diplomatic@AI@GameCore@@UEBAHW4PlayerTypes@3@@Z", 0x430b20 };
        return f(this, a0);
    }

    // 0x430B40  GetDiplomaticState(enum GameCore::PlayerTypes) const)
    char const* GetDiplomaticState(GameCore::PlayerTypes a0) const {
        static Civ6SDK::GameCoreFunction<char const*(__fastcall*)(const GameCore::AI::Diplomatic*, GameCore::PlayerTypes)> f{
            "?GetDiplomaticState@Diplomatic@AI@GameCore@@UEBAPEBDW4PlayerTypes@3@@Z", 0x430b40 };
        return f(this, a0);
    }

    // 0x430B60  GetDiplomaticStateIndex(enum GameCore::PlayerTypes) const)
    int GetDiplomaticStateIndex(GameCore::PlayerTypes a0) const {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(const GameCore::AI::Diplomatic*, GameCore::PlayerTypes)> f{
            "?GetDiplomaticStateIndex@Diplomatic@AI@GameCore@@UEBAHW4PlayerTypes@3@@Z", 0x430b60 };
        return f(this, a0);
    }

    // 0x431130  GetKnownDiplomaticScore(enum GameCore::PlayerTypes, enum GameCore::DiplomaticVisibilityTypes))
    int GetKnownDiplomaticScore(GameCore::PlayerTypes a0, GameCore::DiplomaticVisibilityTypes a1) const {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(const GameCore::AI::Diplomatic*, GameCore::PlayerTypes, GameCore::DiplomaticVisibilityTypes)> f{
            "?GetKnownDiplomaticScore@Diplomatic@AI@GameCore@@UEBAHW4PlayerTypes@3@W4DiplomaticVisibilityTypes@3@@Z", 0x431130 };
        return f(this, a0, a1);
    }

    // 0x431160  GetMinimalForceStrengthToWatch(void) const)
    Types::FixedPointT<8> GetMinimalForceStrengthToWatch() const {
        static Civ6SDK::GameCoreFunction<Types::FixedPointT<8>(__fastcall*)(const GameCore::AI::Diplomatic*)> f{
            "?GetMinimalForceStrengthToWatch@Diplomatic@AI@GameCore@@UEBA?AV?$FixedPointT@$07@@XZ", 0x431160 };
        return f(this);
    }

    // 0x431170  GetMinimalForceStrengthToWorry(void) const)
    Types::FixedPointT<8> GetMinimalForceStrengthToWorry() const {
        static Civ6SDK::GameCoreFunction<Types::FixedPointT<8>(__fastcall*)(const GameCore::AI::Diplomatic*)> f{
            "?GetMinimalForceStrengthToWorry@Diplomatic@AI@GameCore@@UEBA?AV?$FixedPointT@$07@@XZ", 0x431170 };
        return f(this);
    }

    // 0x431450  GetTradeDiscountValue(enum GameCore::PlayerTypes) const)
    Types::FixedPointT<8> GetTradeDiscountValue(GameCore::PlayerTypes a0) const {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(const GameCore::AI::Diplomatic*, GameCore::PlayerTypes, Types::FixedPointT<8>*)> f{
            "?GetTradeDiscountValue@Diplomatic@AI@GameCore@@QEBA?AV?$FixedPointT@$07@@W4PlayerTypes@3@@Z", 0x431450 };
        Types::FixedPointT<8> out{};
        f(this, a0, &out);
        return out;
    }

    // 0x431510  GoToWarWith(class GameCore::Player::Instance *, class GameCore::Player::Instance )
    void GoToWarWith(GameCore::Player::Instance* a0, GameCore::Player::Instance* a1, GameCore::WarTypes a2, bool a3) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::AI::Diplomatic*, GameCore::Player::Instance*, GameCore::Player::Instance*, GameCore::WarTypes, bool)> f{
            "?GoToWarWith@Diplomatic@AI@GameCore@@AEAAXPEAVInstance@Player@3@0W4WarTypes@3@_N@Z", 0x431510 };
        f(this, a0, a1, a2, a3);
    }

    // 0x4315A0  InitArchive()
    void InitArchive() {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::AI::Diplomatic*)> f{
            "?InitArchive@Diplomatic@AI@GameCore@@AEAAXXZ", 0x4315a0 };
        f(this);
    }

    // 0x4316f0  Initialize(class GameCore::Player::Instance *))
    void Initialize(GameCore::Player::Instance* a0) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::AI::Diplomatic*, GameCore::Player::Instance*)> f{
            "?Initialize@Diplomatic@AI@GameCore@@QEAAXPEAVInstance@Player@3@@Z", 0x4316f0 };
        f(this, a0);
    }

    // 0x4322A0  InitializeLists(class GameCore::Player::Instance const *))
    void InitializeLists(GameCore::Player::Instance const* a0) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::AI::Diplomatic*, GameCore::Player::Instance const*)> f{
            "?InitializeLists@Diplomatic@AI@GameCore@@AEAAXPEBVInstance@Player@3@@Z", 0x4322a0 };
        f(this, a0);
    }

    // 0x4334C0  InitializePostLoad()
    void InitializePostLoad() {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::AI::Diplomatic*)> f{
            "?InitializePostLoad@Diplomatic@AI@GameCore@@QEAAXXZ", 0x4334c0 };
        f(this);
    }

    // 0x433510  IsItemExcluded(enum GameCore::PlayerTypes, unsigned int, unsigned int) const)
    bool IsItemExcluded(GameCore::PlayerTypes a0, unsigned int a1, unsigned int a2) const {
        static Civ6SDK::GameCoreFunction<bool(__fastcall*)(const GameCore::AI::Diplomatic*, GameCore::PlayerTypes, unsigned int, unsigned int)> f{
            "?IsItemExcluded@Diplomatic@AI@GameCore@@QEBA_NW4PlayerTypes@3@II@Z", 0x433510 };
        return f(this, a0, a1, a2);
    }

    // 0x433570  LogActionScores()
    void LogActionScores() {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::AI::Diplomatic*)> f{
            "?LogActionScores@Diplomatic@AI@GameCore@@AEAAXXZ", 0x433570 };
        f(this);
    }

    // 0x433800  LogDiplomaticScores()
    void LogDiplomaticScores() {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::AI::Diplomatic*)> f{
            "?LogDiplomaticScores@Diplomatic@AI@GameCore@@AEAAXXZ", 0x433800 };
        f(this);
    }

    // 0x433B40  MakePeaceWith(class GameCore::Player::Instance *, class GameCore::Player::Instance )
    void MakePeaceWith(GameCore::Player::Instance* a0, GameCore::Player::Instance* a1) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::AI::Diplomatic*, GameCore::Player::Instance*, GameCore::Player::Instance*)> f{
            "?MakePeaceWith@Diplomatic@AI@GameCore@@AEAAXPEAVInstance@Player@3@0@Z", 0x433b40 };
        f(this, a0, a1);
    }

    // 0x433C00  MakePromise(enum GameCore::PlayerTypes, enum GameCore::PromiseTypes))
    void MakePromise(GameCore::PlayerTypes a0, GameCore::PromiseTypes a1) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::AI::Diplomatic*, GameCore::PlayerTypes, GameCore::PromiseTypes)> f{
            "?MakePromise@Diplomatic@AI@GameCore@@QEAAXW4PlayerTypes@3@W4PromiseTypes@3@@Z", 0x433c00 };
        f(this, a0, a1);
    }

    // 0x433F10  OnAlliance(class GameCore::Player::Instance const *, class GameCore::Player::Ins)
    void OnAlliance(GameCore::Player::Instance const* a0, GameCore::Player::Instance const* a1, unsigned int a2) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::AI::Diplomatic*, GameCore::Player::Instance const*, GameCore::Player::Instance const*, unsigned int)> f{
            "?OnAlliance@Diplomatic@AI@GameCore@@AEAAXPEBVInstance@Player@3@0I@Z", 0x433f10 };
        f(this, a0, a1, a2);
    }

    // 0x433F70  OnAllianceEnded(class GameCore::Player::Instance const *, class GameCore::Player::Ins)
    void OnAllianceEnded(GameCore::Player::Instance const* a0, GameCore::Player::Instance const* a1, unsigned int a2) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::AI::Diplomatic*, GameCore::Player::Instance const*, GameCore::Player::Instance const*, unsigned int)> f{
            "?OnAllianceEnded@Diplomatic@AI@GameCore@@AEAAXPEBVInstance@Player@3@0I@Z", 0x433f70 };
        f(this, a0, a1, a2);
    }

    // 0x434000  OnChangedDiplomaticState(enum GameCore::PlayerTypes, int, int))
    void OnChangedDiplomaticState(GameCore::PlayerTypes a0, int a1, int a2) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::AI::Diplomatic*, GameCore::PlayerTypes, int, int)> f{
            "?OnChangedDiplomaticState@Diplomatic@AI@GameCore@@AEAAXW4PlayerTypes@3@HH@Z", 0x434000 };
        f(this, a0, a1, a2);
    }

    // 0x4341A0  OnDeclaredFriend(class GameCore::Player::Instance const *, class GameCore::Player::Ins)
    void OnDeclaredFriend(GameCore::Player::Instance const* a0, GameCore::Player::Instance const* a1) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::AI::Diplomatic*, GameCore::Player::Instance const*, GameCore::Player::Instance const*)> f{
            "?OnDeclaredFriend@Diplomatic@AI@GameCore@@AEAAXPEBVInstance@Player@3@0@Z", 0x4341a0 };
        f(this, a0, a1);
    }

    // 0x434260  OnDeclaredFriendEnded(class GameCore::Player::Instance const *, class GameCore::Player::Ins)
    void OnDeclaredFriendEnded(GameCore::Player::Instance const* a0, GameCore::Player::Instance const* a1) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::AI::Diplomatic*, GameCore::Player::Instance const*, GameCore::Player::Instance const*)> f{
            "?OnDeclaredFriendEnded@Diplomatic@AI@GameCore@@AEAAXPEBVInstance@Player@3@0@Z", 0x434260 };
        f(this, a0, a1);
    }

    // 0x4342C0  OnDenounce(class GameCore::Player::Instance const *, class GameCore::Player::Ins)
    void OnDenounce(GameCore::Player::Instance const* a0, GameCore::Player::Instance const* a1) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::AI::Diplomatic*, GameCore::Player::Instance const*, GameCore::Player::Instance const*)> f{
            "?OnDenounce@Diplomatic@AI@GameCore@@AEAAXPEBVInstance@Player@3@0@Z", 0x4342c0 };
        f(this, a0, a1);
    }

    // 0x434320  OnDenounceEnded(class GameCore::Player::Instance const *, class GameCore::Player::Ins)
    void OnDenounceEnded(GameCore::Player::Instance const* a0, GameCore::Player::Instance const* a1) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::AI::Diplomatic*, GameCore::Player::Instance const*, GameCore::Player::Instance const*)> f{
            "?OnDenounceEnded@Diplomatic@AI@GameCore@@AEAAXPEBVInstance@Player@3@0@Z", 0x434320 };
        f(this, a0, a1);
    }

    // 0x434380  OnEmergencyAllianceEnded(enum GameCore::PlayerTypes, enum GameCore::EmergencyTypes, int))
    void OnEmergencyAllianceEnded(GameCore::PlayerTypes a0, GameCore::EmergencyTypes a1, int a2) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::AI::Diplomatic*, GameCore::PlayerTypes, GameCore::EmergencyTypes, int)> f{
            "?OnEmergencyAllianceEnded@Diplomatic@AI@GameCore@@AEAAXW4PlayerTypes@3@W4EmergencyTypes@3@H@Z", 0x434380 };
        f(this, a0, a1, a2);
    }

    // 0x4344f0  OnEmergencyAllianceOffered(enum GameCore::PlayerTypes, enum GameCore::EmergencyTypes, int))
    void OnEmergencyAllianceOffered(GameCore::PlayerTypes a0, GameCore::EmergencyTypes a1, int a2) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::AI::Diplomatic*, GameCore::PlayerTypes, GameCore::EmergencyTypes, int)> f{
            "?OnEmergencyAllianceOffered@Diplomatic@AI@GameCore@@AEAAXW4PlayerTypes@3@W4EmergencyTypes@3@H@Z", 0x4344f0 };
        f(this, a0, a1, a2);
    }

    // 0x434660  OnEmergencyAllianceStarted(enum GameCore::PlayerTypes, enum GameCore::EmergencyTypes, int))
    void OnEmergencyAllianceStarted(GameCore::PlayerTypes a0, GameCore::EmergencyTypes a1, int a2) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::AI::Diplomatic*, GameCore::PlayerTypes, GameCore::EmergencyTypes, int)> f{
            "?OnEmergencyAllianceStarted@Diplomatic@AI@GameCore@@AEAAXW4PlayerTypes@3@W4EmergencyTypes@3@H@Z", 0x434660 };
        f(this, a0, a1, a2);
    }

    // 0x434890  OnHasMet(class GameCore::Player::Instance *, class GameCore::Player::Instance )
    void OnHasMet(GameCore::Player::Instance* a0, GameCore::Player::Instance* a1) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::AI::Diplomatic*, GameCore::Player::Instance*, GameCore::Player::Instance*)> f{
            "?OnHasMet@Diplomatic@AI@GameCore@@QEAAXPEAVInstance@Player@3@0@Z", 0x434890 };
        f(this, a0, a1);
    }

    // 0x435C60  ReinitializeStates(class GameCore::Player::Instance const *))
    void ReinitializeStates(GameCore::Player::Instance const* a0) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::AI::Diplomatic*, GameCore::Player::Instance const*)> f{
            "?ReinitializeStates@Diplomatic@AI@GameCore@@QEAAXPEBVInstance@Player@3@@Z", 0x435c60 };
        f(this, a0);
    }

    // 0x436680  SetExcludedItem(enum GameCore::PlayerTypes, unsigned int, unsigned int))
    void SetExcludedItem(GameCore::PlayerTypes a0, unsigned int a1, unsigned int a2) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::AI::Diplomatic*, GameCore::PlayerTypes, unsigned int, unsigned int)> f{
            "?SetExcludedItem@Diplomatic@AI@GameCore@@QEAAXW4PlayerTypes@3@II@Z", 0x436680 };
        f(this, a0, a1, a2);
    }

    // 0x4369D0  Uninitialize()
    void Uninitialize() {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::AI::Diplomatic*)> f{
            "?Uninitialize@Diplomatic@AI@GameCore@@QEAAXXZ", 0x4369d0 };
        f(this);
    }

    // 0x436F40  WantsToBefriend(enum GameCore::PlayerTypes) const)
    bool WantsToBefriend(GameCore::PlayerTypes a0) const {
        static Civ6SDK::GameCoreFunction<bool(__fastcall*)(const GameCore::AI::Diplomatic*, GameCore::PlayerTypes)> f{
            "?WantsToBefriend@Diplomatic@AI@GameCore@@UEBA_NW4PlayerTypes@3@@Z", 0x436f40 };
        return f(this, a0);
    }

    // 0x436F50  WillUseNukesAgainst(enum GameCore::PlayerTypes) const)
    bool WillUseNukesAgainst(GameCore::PlayerTypes a0) const {
        static Civ6SDK::GameCoreFunction<bool(__fastcall*)(const GameCore::AI::Diplomatic*, GameCore::PlayerTypes)> f{
            "?WillUseNukesAgainst@Diplomatic@AI@GameCore@@QEBA_NW4PlayerTypes@3@@Z", 0x436f50 };
        return f(this, a0);
    }
};

}  // namespace AI
}  // namespace GameCore

