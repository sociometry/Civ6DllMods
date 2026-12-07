#pragma once
// ============================================================================
// Civ6SDK/GameCore/Entities/Player/PlayerGovernors.h
//
// GameCore::Player::Governors —— 总督（XP2）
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
class Governors {
public:
    // 0x2DC920  AppointGovernor(enum GameCore::GovernorTypes))
    bool AppointGovernor(GameCore::GovernorTypes a0) {
        static Civ6SDK::GameCoreFunction<bool(__fastcall*)(GameCore::Player::Governors*, GameCore::GovernorTypes)> f{
            "?AppointGovernor@Governors@Player@GameCore@@QEAA_NW4GovernorTypes@3@@Z", 0x2dc920 };
        return f(this, a0);
    }

    // 0x2DD0D0  CanAppoint(void) const)
    bool const CanAppoint() const {
        static Civ6SDK::GameCoreFunction<bool const(__fastcall*)(const GameCore::Player::Governors*)> f{
            "?CanAppoint@Governors@Player@GameCore@@QEBA?B_NXZ", 0x2dd0d0 };
        return f(this);
    }

    // 0x2DD190  CanAppointGovernor(enum GameCore::GovernorTypes) const)
    bool const CanAppointGovernor(GameCore::GovernorTypes a0) const {
        static Civ6SDK::GameCoreFunction<bool const(__fastcall*)(const GameCore::Player::Governors*, GameCore::GovernorTypes)> f{
            "?CanAppointGovernor@Governors@Player@GameCore@@QEBA?B_NW4GovernorTypes@3@@Z", 0x2dd190 };
        return f(this, a0);
    }

    // 0x2DD740  CanEverAppointGovernor(enum GameCore::GovernorTypes) const)
    bool const CanEverAppointGovernor(GameCore::GovernorTypes a0) const {
        static Civ6SDK::GameCoreFunction<bool const(__fastcall*)(const GameCore::Player::Governors*, GameCore::GovernorTypes)> f{
            "?CanEverAppointGovernor@Governors@Player@GameCore@@QEBA?B_NW4GovernorTypes@3@@Z", 0x2dd740 };
        return f(this, a0);
    }

    // 0x2DD9F0  CanEverEarnPromotion(enum GameCore::GovernorTypes, enum GameCore::GovernorPromotionTypes) )
    bool const CanEverEarnPromotion(GameCore::GovernorTypes a0, GameCore::GovernorPromotionTypes a1) const {
        static Civ6SDK::GameCoreFunction<bool const(__fastcall*)(const GameCore::Player::Governors*, GameCore::GovernorTypes, GameCore::GovernorPromotionTypes)> f{
            "?CanEverEarnPromotion@Governors@Player@GameCore@@QEBA?B_NW4GovernorTypes@3@W4GovernorPromotionTypes@3@@Z", 0x2dd9f0 };
        return f(this, a0, a1);
    }

    // 0x2DDA70  CanPromote(void) const)
    bool const CanPromote() const {
        static Civ6SDK::GameCoreFunction<bool const(__fastcall*)(const GameCore::Player::Governors*)> f{
            "?CanPromote@Governors@Player@GameCore@@QEBA?B_NXZ", 0x2dda70 };
        return f(this);
    }

    // 0x2DDB20  CanPromoteGovernor(enum GameCore::GovernorTypes) const)
    bool const CanPromoteGovernor(GameCore::GovernorTypes a0) const {
        static Civ6SDK::GameCoreFunction<bool const(__fastcall*)(const GameCore::Player::Governors*, GameCore::GovernorTypes)> f{
            "?CanPromoteGovernor@Governors@Player@GameCore@@QEBA?B_NW4GovernorTypes@3@@Z", 0x2ddb20 };
        return f(this, a0);
    }

    // 0x2DDBD0  ChangeGovernorPoints(int))
    void ChangeGovernorPoints(int a0) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Player::Governors*, int)> f{
            "?ChangeGovernorPoints@Governors@Player@GameCore@@QEAAXH@Z", 0x2ddbd0 };
        f(this, a0);
    }

    // 0x2DDC80  ChangeNeutralizedIndefinitely(int))
    void ChangeNeutralizedIndefinitely(int a0) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Player::Governors*, int)> f{
            "?ChangeNeutralizedIndefinitely@Governors@Player@GameCore@@QEAAXH@Z", 0x2ddc80 };
        f(this, a0);
    }

    // 0x2DE010  DoTurn()
    void DoTurn() {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Player::Governors*)> f{
            "?DoTurn@Governors@Player@GameCore@@QEAAXXZ", 0x2de010 };
        f(this);
    }

    // 0x2DE400  GetGovernorPointsSpent(void) const)
    int const GetGovernorPointsSpent() const {
        static Civ6SDK::GameCoreFunction<int const(__fastcall*)(const GameCore::Player::Governors*)> f{
            "?GetGovernorPointsSpent@Governors@Player@GameCore@@QEBA?BHXZ", 0x2de400 };
        return f(this);
    }

    // 0x2DE680  GetSecretSociety(void) const)
    GameCore::SecretSocietyTypes GetSecretSociety() const {
        static Civ6SDK::GameCoreFunction<GameCore::SecretSocietyTypes(__fastcall*)(const GameCore::Player::Governors*)> f{
            "?GetSecretSociety@Governors@Player@GameCore@@QEBA?AW4SecretSocietyTypes@3@XZ", 0x2de680 };
        return f(this);
    }

    // 0x2DE700  HandleGovernorTitleMessaging()
    void HandleGovernorTitleMessaging() {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Player::Governors*)> f{
            "?HandleGovernorTitleMessaging@Governors@Player@GameCore@@QEAAXXZ", 0x2de700 };
        f(this);
    }

    // 0x2DE930  HaveIdleGovernors(void) const)
    bool HaveIdleGovernors() const {
        static Civ6SDK::GameCoreFunction<bool(__fastcall*)(const GameCore::Player::Governors*)> f{
            "?HaveIdleGovernors@Governors@Player@GameCore@@QEBA_NXZ", 0x2de930 };
        return f(this);
    }

    // 0x2DEBA0  IsAwareOfSecretSociety(enum GameCore::SecretSocietyTypes) const)
    bool IsAwareOfSecretSociety(GameCore::SecretSocietyTypes a0) const {
        static Civ6SDK::GameCoreFunction<bool(__fastcall*)(const GameCore::Player::Governors*, GameCore::SecretSocietyTypes)> f{
            "?IsAwareOfSecretSociety@Governors@Player@GameCore@@QEBA_NW4SecretSocietyTypes@3@@Z", 0x2deba0 };
        return f(this, a0);
    }

    // 0x2DECB0  PromoteGovernor(enum GameCore::GovernorTypes, enum GameCore::GovernorPromotionTypes))
    bool PromoteGovernor(GameCore::GovernorTypes a0, GameCore::GovernorPromotionTypes a1) {
        static Civ6SDK::GameCoreFunction<bool(__fastcall*)(GameCore::Player::Governors*, GameCore::GovernorTypes, GameCore::GovernorPromotionTypes)> f{
            "?PromoteGovernor@Governors@Player@GameCore@@QEAA_NW4GovernorTypes@3@W4GovernorPromotionTypes@3@@Z", 0x2decb0 };
        return f(this, a0, a1);
    }

    // 0x2DEE60  RemoveGovernorFromCity(class GameCore::City::Instance const *))
    void RemoveGovernorFromCity(GameCore::City::Instance const* a0) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Player::Governors*, GameCore::City::Instance const*)> f{
            "?RemoveGovernorFromCity@Governors@Player@GameCore@@QEAAXPEBVInstance@City@3@@Z", 0x2dee60 };
        f(this, a0);
    }

    // 0x2DF060  Reset()
    void Reset() {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Player::Governors*)> f{
            "?Reset@Governors@Player@GameCore@@UEAAXXZ", 0x2df060 };
        f(this);
    }

    // 0x2DF130  SetTitleConsidered(bool))
    void SetTitleConsidered(bool a0) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Player::Governors*, bool)> f{
            "?SetTitleConsidered@Governors@Player@GameCore@@QEAAX_N@Z", 0x2df130 };
        f(this, a0);
    }
};

}  // namespace Player
}  // namespace GameCore

