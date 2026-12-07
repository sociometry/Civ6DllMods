#pragma once
// ============================================================================
// Civ6SDK/GameCore/Entities/Player/PlayerEspionage.h
//
// GameCore::Player::Espionage —— 玩家间谍 —— 35/38 = 92%
//
// 签名来自 GameCore_XP2_FinalRelease.map，用 tools/rva_to_symbol.exe
// 确认在 Loader 符号库中存在。只收两者都有的。
// ============================================================================

#include "Civ6SDK/GameCore/Entities/Common.h"

struct lua_State;

namespace GameCore {
namespace Player {
class Espionage {
public:
    // 0x2CEAE0  AddCapturedSpy(class GameCore::Unit::Instance *))
    void AddCapturedSpy(GameCore::Unit::Instance* a0) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Player::Espionage*, GameCore::Unit::Instance*)> f{
            "?AddCapturedSpy@Espionage@Player@GameCore@@QEAAXPEAVInstance@Unit@3@@Z", 0x2ceae0 };
        f(this, a0);
    }

    // 0x2CED70  AddCounterSpyYieldAwardPerLevel(enum GameCore::YieldTypes, int, int))
    void AddCounterSpyYieldAwardPerLevel(GameCore::YieldTypes a0, int a1, int a2) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Player::Espionage*, GameCore::YieldTypes, int, int)> f{
            "?AddCounterSpyYieldAwardPerLevel@Espionage@Player@GameCore@@QEAAXW4YieldTypes@3@HH@Z", 0x2ced70 };
        f(this, a0, a1, a2);
    }

    // 0x2CF110  ChangeSpyCapacity(int))
    void ChangeSpyCapacity(int a0) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Player::Espionage*, int)> f{
            "?ChangeSpyCapacity@Espionage@Player@GameCore@@QEAAXH@Z", 0x2cf110 };
        f(this, a0);
    }

    // 0x2CF170  ChangeTargetCitySpyYieldPercent(enum GameCore::YieldTypes, int))
    void ChangeTargetCitySpyYieldPercent(GameCore::YieldTypes a0, int a1) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Player::Espionage*, GameCore::YieldTypes, int)> f{
            "?ChangeTargetCitySpyYieldPercent@Espionage@Player@GameCore@@QEAAXW4YieldTypes@3@H@Z", 0x2cf170 };
        f(this, a0, a1);
    }

    // 0x2CF260  CheckNotifications()
    void CheckNotifications() {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Player::Espionage*)> f{
            "?CheckNotifications@Espionage@Player@GameCore@@QEAAXXZ", 0x2cf260 };
        f(this);
    }

    // 0x2CFC90  DoTurn()
    void DoTurn() {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Player::Espionage*)> f{
            "?DoTurn@Espionage@Player@GameCore@@QEAAXXZ", 0x2cfc90 };
        f(this);
    }

    // 0x2CFD30  GetCounterSpyYieldAwardPerLevel(enum GameCore::YieldTypes) const)
    Types::FixedPointT<8> GetCounterSpyYieldAwardPerLevel(GameCore::YieldTypes a0) const {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(const GameCore::Player::Espionage*, GameCore::YieldTypes, Types::FixedPointT<8>*)> f{
            "?GetCounterSpyYieldAwardPerLevel@Espionage@Player@GameCore@@QEBA?AV?$FixedPointT@$07@@W4YieldTypes@3@@Z", 0x2cfd30 };
        Types::FixedPointT<8> out{};
        f(this, a0, &out);
        return out;
    }

    // 0x2CFDA0  GetNextEscapingSpy(void) const)
    GameCore::Unit::Instance const* GetNextEscapingSpy() const {
        static Civ6SDK::GameCoreFunction<GameCore::Unit::Instance const*(__fastcall*)(const GameCore::Player::Espionage*)> f{
            "?GetNextEscapingSpy@Espionage@Player@GameCore@@QEBAPEBVInstance@Unit@3@XZ", 0x2cfda0 };
        return f(this);
    }

    // 0x2CFE30  GetNextPursuedSpy(void) const)
    GameCore::Unit::Instance const* GetNextPursuedSpy() const {
        static Civ6SDK::GameCoreFunction<GameCore::Unit::Instance const*(__fastcall*)(const GameCore::Player::Espionage*)> f{
            "?GetNextPursuedSpy@Espionage@Player@GameCore@@QEBAPEBVInstance@Unit@3@XZ", 0x2cfe30 };
        return f(this);
    }

    // 0x2CFF60  GetPromotionGlobalDefenseBonus(void) const)
    int GetPromotionGlobalDefenseBonus() const {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(const GameCore::Player::Espionage*)> f{
            "?GetPromotionGlobalDefenseBonus@Espionage@Player@GameCore@@QEBAHXZ", 0x2cff60 };
        return f(this);
    }

    // 0x2D0030  GetPromotionGlobalOffenseBonus(void) const)
    int GetPromotionGlobalOffenseBonus() const {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(const GameCore::Player::Espionage*)> f{
            "?GetPromotionGlobalOffenseBonus@Espionage@Player@GameCore@@QEBAHXZ", 0x2d0030 };
        return f(this);
    }

    // 0x2D0150  GetSpyNameIndex(enum GameCore::PlayerTypes) const)
    int GetSpyNameIndex(GameCore::PlayerTypes a0) const {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(const GameCore::Player::Espionage*, GameCore::PlayerTypes)> f{
            "?GetSpyNameIndex@Espionage@Player@GameCore@@QEBAHW4PlayerTypes@3@@Z", 0x2d0150 };
        return f(this, a0);
    }

    // 0x2D0260  GetSpyingOnLevel(enum GameCore::PlayerTypes) const)
    int GetSpyingOnLevel(GameCore::PlayerTypes a0) const {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(const GameCore::Player::Espionage*, GameCore::PlayerTypes)> f{
            "?GetSpyingOnLevel@Espionage@Player@GameCore@@QEBAHW4PlayerTypes@3@@Z", 0x2d0260 };
        return f(this, a0);
    }

    // 0x2D0360  HasEscapingSpy(void) const)
    bool HasEscapingSpy() const {
        static Civ6SDK::GameCoreFunction<bool(__fastcall*)(const GameCore::Player::Espionage*)> f{
            "?HasEscapingSpy@Espionage@Player@GameCore@@QEBA_NXZ", 0x2d0360 };
        return f(this);
    }

    // 0x2D03F0  Initialize(class GameCore::Player::Instance *))
    void Initialize(GameCore::Player::Instance* a0) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Player::Espionage*, GameCore::Player::Instance*)> f{
            "?Initialize@Espionage@Player@GameCore@@QEAAXPEAVInstance@23@@Z", 0x2d03f0 };
        f(this, a0);
    }

    // 0x2D0BD0  IsTrackingSpy(void) const)
    bool IsTrackingSpy() const {
        static Civ6SDK::GameCoreFunction<bool(__fastcall*)(const GameCore::Player::Espionage*)> f{
            "?IsTrackingSpy@Espionage@Player@GameCore@@QEBA_NXZ", 0x2d0bd0 };
        return f(this);
    }

    // 0x2D0F30  OnCityCaptured(enum GameCore::PlayerTypes, class GameCore::City::Instance const *))
    void OnCityCaptured(GameCore::PlayerTypes a0, GameCore::City::Instance const* a1) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Player::Espionage*, GameCore::PlayerTypes, GameCore::City::Instance const*)> f{
            "?OnCityCaptured@Espionage@Player@GameCore@@QEAAXW4PlayerTypes@3@PEBVInstance@City@3@@Z", 0x2d0f30 };
        f(this, a0, a1);
    }

    // 0x2D1050  OnPlayerDestroyed(class GameCore::Player::Instance *))
    void OnPlayerDestroyed(GameCore::Player::Instance* a0) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Player::Espionage*, GameCore::Player::Instance*)> f{
            "?OnPlayerDestroyed@Espionage@Player@GameCore@@AEAAXPEAVInstance@23@@Z", 0x2d1050 };
        f(this, a0);
    }

    // 0x2D10D0  OnSpySuccessful(enum GameCore::PlayerTypes, class GameCore::City::Instance *, bool))
    void OnSpySuccessful(GameCore::PlayerTypes a0, GameCore::City::Instance* a1, bool a2) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Player::Espionage*, GameCore::PlayerTypes, GameCore::City::Instance*, bool)> f{
            "?OnSpySuccessful@Espionage@Player@GameCore@@AEAAXW4PlayerTypes@3@PEAVInstance@City@3@_N@Z", 0x2d10d0 };
        f(this, a0, a1, a2);
    }

    // 0x2D11A0  RemoveCapturedSpy(enum GameCore::PlayerTypes, int))
    void RemoveCapturedSpy(GameCore::PlayerTypes a0, int a1) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Player::Espionage*, GameCore::PlayerTypes, int)> f{
            "?RemoveCapturedSpy@Espionage@Player@GameCore@@QEAAXW4PlayerTypes@3@H@Z", 0x2d11a0 };
        f(this, a0, a1);
    }

    // 0x2D1320  RemoveCounterSpyYieldAwardPerLevel(enum GameCore::YieldTypes, int, int))
    void RemoveCounterSpyYieldAwardPerLevel(GameCore::YieldTypes a0, int a1, int a2) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Player::Espionage*, GameCore::YieldTypes, int, int)> f{
            "?RemoveCounterSpyYieldAwardPerLevel@Espionage@Player@GameCore@@QEAAXW4YieldTypes@3@HH@Z", 0x2d1320 };
        f(this, a0, a1, a2);
    }

    // 0x2D14D0  Reset()
    void Reset() {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Player::Espionage*)> f{
            "?Reset@Espionage@Player@GameCore@@QEAAXXZ", 0x2d14d0 };
        f(this);
    }

    // 0x2D1620  ReturnAllCapturedSpies()
    void ReturnAllCapturedSpies() {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Player::Espionage*)> f{
            "?ReturnAllCapturedSpies@Espionage@Player@GameCore@@QEAAXXZ", 0x2d1620 };
        f(this);
    }

    // 0x2D1870  TurnStartExpireSources()
    void TurnStartExpireSources() {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Player::Espionage*)> f{
            "?TurnStartExpireSources@Espionage@Player@GameCore@@QEAAXXZ", 0x2d1870 };
        f(this);
    }

    // 0x2D1A30  TurnStartReturnSpies()
    void TurnStartReturnSpies() {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Player::Espionage*)> f{
            "?TurnStartReturnSpies@Espionage@Player@GameCore@@QEAAXXZ", 0x2d1a30 };
        f(this);
    }

    // 0x2D1DD0  Uninitialize()
    void Uninitialize() {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Player::Espionage*)> f{
            "?Uninitialize@Espionage@Player@GameCore@@QEAAXXZ", 0x2d1dd0 };
        f(this);
    }
};

}  // namespace Player
}  // namespace GameCore

