#pragma once
// ============================================================================
// Civ6SDK/GameCore/Entities/City/CityCulturalIdentity.h
//
// GameCore::City::CulturalIdentity —— 城市文化认同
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
namespace City {
class CulturalIdentity {
public:
    // 0x1145D0  BeginMartialLaw(enum GameCore::PlayerTypes))
    void BeginMartialLaw(GameCore::PlayerTypes a0) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::City::CulturalIdentity*, GameCore::PlayerTypes)> f{
            "?BeginMartialLaw@CulturalIdentity@City@GameCore@@AEAAXW4PlayerTypes@3@@Z", 0x1145D0 };
        f(this, a0);
    }

    // 0x114630  CalculateIdentityPerTurn(enum GameCore::PlayerTypes) const)
    Types::FixedPointT<8> CalculateIdentityPerTurn(GameCore::PlayerTypes a0) const {
        static Civ6SDK::GameCoreFunction<Types::FixedPointT<8>(__fastcall*)(const GameCore::City::CulturalIdentity*, GameCore::PlayerTypes)> f{
            "?CalculateIdentityPerTurn@CulturalIdentity@City@GameCore@@QEBA?AV?$FixedPointT@$07@@W4PlayerTypes@3@@Z", 0x114630 };
        return f(this, a0);
    }

    // 0x114C80  CalculateLoyaltyPerTurn(void) const)
    Types::FixedPointT<8> CalculateLoyaltyPerTurn() const {
        static Civ6SDK::GameCoreFunction<Types::FixedPointT<8>(__fastcall*)(const GameCore::City::CulturalIdentity*)> f{
            "?CalculateLoyaltyPerTurn@CulturalIdentity@City@GameCore@@QEBA?AV?$FixedPointT@$07@@XZ", 0x114C80 };
        return f(this);
    }

    // 0x114F00  CanIgnoreIdentityPressureFromPlayer(enum GameCore::PlayerTypes, enum GameCore::PlayerTypes))
    static bool CanIgnoreIdentityPressureFromPlayer(GameCore::PlayerTypes a0, GameCore::PlayerTypes a1) {
        static Civ6SDK::GameCoreFunction<bool(__fastcall*)(GameCore::PlayerTypes, GameCore::PlayerTypes)> f{
            "?CanIgnoreIdentityPressureFromPlayer@CulturalIdentity@City@GameCore@@SA_NW4PlayerTypes@3@0@Z", 0x114F00 };
        return f(a0, a1);
    }

    // 0x114FA0  ChangeAccumulatedIdentity(enum GameCore::PlayerTypes, class FixedPointT<8>))
    void ChangeAccumulatedIdentity(GameCore::PlayerTypes a0, Types::FixedPointT<8> a1) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::City::CulturalIdentity*, GameCore::PlayerTypes, Types::FixedPointT<8>)> f{
            "?ChangeAccumulatedIdentity@CulturalIdentity@City@GameCore@@QEAAXW4PlayerTypes@3@V?$FixedPointT@$07@@@Z", 0x114FA0 };
        f(this, a0, a1);
    }

    // 0x1150C0  ChangeCountAlwaysLoyalFlags(int))
    void ChangeCountAlwaysLoyalFlags(int a0) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::City::CulturalIdentity*, int)> f{
            "?ChangeCountAlwaysLoyalFlags@CulturalIdentity@City@GameCore@@QEAAXH@Z", 0x1150C0 };
        f(this, a0);
    }

    // 0x115100  ChangeExtraIdentityPerTurnPerCitizen(class FixedPointT<8>))
    void ChangeExtraIdentityPerTurnPerCitizen(Types::FixedPointT<8> a0) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::City::CulturalIdentity*, Types::FixedPointT<8>)> f{
            "?ChangeExtraIdentityPerTurnPerCitizen@CulturalIdentity@City@GameCore@@QEAAXV?$FixedPointT@$07@@@Z", 0x115100 };
        f(this, a0);
    }

    // 0x115130  ChangeIdentityPerTurnFromModifiers(class FixedPointT<8>))
    void ChangeIdentityPerTurnFromModifiers(Types::FixedPointT<8> a0) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::City::CulturalIdentity*, Types::FixedPointT<8>)> f{
            "?ChangeIdentityPerTurnFromModifiers@CulturalIdentity@City@GameCore@@QEAAXV?$FixedPointT@$07@@@Z", 0x115130 };
        f(this, a0);
    }

    // 0x1151B0  ChangeIdentityPressureFromAges(class FixedPointT<8>))
    void ChangeIdentityPressureFromAges(Types::FixedPointT<8> a0) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::City::CulturalIdentity*, Types::FixedPointT<8>)> f{
            "?ChangeIdentityPressureFromAges@CulturalIdentity@City@GameCore@@QEAAXV?$FixedPointT@$07@@@Z", 0x1151B0 };
        f(this, a0);
    }

    // 0x1151E0  ChangeIdentityPressureFromModifiers(class FixedPointT<8>))
    void ChangeIdentityPressureFromModifiers(Types::FixedPointT<8> a0) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::City::CulturalIdentity*, Types::FixedPointT<8>)> f{
            "?ChangeIdentityPressureFromModifiers@CulturalIdentity@City@GameCore@@QEAAXV?$FixedPointT@$07@@@Z", 0x1151E0 };
        f(this, a0);
    }

    // 0x115210  ChangeLoyalty(class FixedPointT<8>))
    void ChangeLoyalty(Types::FixedPointT<8> a0) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::City::CulturalIdentity*, Types::FixedPointT<8>)> f{
            "?ChangeLoyalty@CulturalIdentity@City@GameCore@@QEAAXV?$FixedPointT@$07@@@Z", 0x115210 };
        f(this, a0);
    }

    // 0x115B10  DoRejectedByPlayer(enum GameCore::PlayerTypes))
    void DoRejectedByPlayer(GameCore::PlayerTypes a0) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::City::CulturalIdentity*, GameCore::PlayerTypes)> f{
            "?DoRejectedByPlayer@CulturalIdentity@City@GameCore@@QEAAXW4PlayerTypes@3@@Z", 0x115B10 };
        f(this, a0);
    }

    // 0x115BE0  DoTurnActivate()
    void DoTurnActivate() {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::City::CulturalIdentity*)> f{
            "?DoTurnActivate@CulturalIdentity@City@GameCore@@QEAAXXZ", 0x115BE0 };
        f(this);
    }

    // 0x116570  GetIdentityPerTurnFromGovernor(void) const)
    Types::FixedPointT<8> GetIdentityPerTurnFromGovernor() const {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(const GameCore::City::CulturalIdentity*, Types::FixedPointT<8>*)> f{
            "?GetIdentityPerTurnFromGovernor@CulturalIdentity@City@GameCore@@QEBA?AV?$FixedPointT@$07@@XZ", 0x116570 };
        Types::FixedPointT<8> out{};
        f(this, &out);
        return out;
    }

    // 0x1165E0  GetIdentityPerTurnFromHappiness(void) const)
    Types::FixedPointT<8> GetIdentityPerTurnFromHappiness() const {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(const GameCore::City::CulturalIdentity*, Types::FixedPointT<8>*)> f{
            "?GetIdentityPerTurnFromHappiness@CulturalIdentity@City@GameCore@@QEBA?AV?$FixedPointT@$07@@XZ", 0x1165E0 };
        Types::FixedPointT<8> out{};
        f(this, &out);
        return out;
    }

    // 0x116660  GetIdentityPerTurnFromInfluenceTokens(void) const)
    Types::FixedPointT<8> GetIdentityPerTurnFromInfluenceTokens() const {
        static Civ6SDK::GameCoreFunction<Types::FixedPointT<8>(__fastcall*)(const GameCore::City::CulturalIdentity*)> f{
            "?GetIdentityPerTurnFromInfluenceTokens@CulturalIdentity@City@GameCore@@QEBA?AV?$FixedPointT@$07@@XZ", 0x116660 };
        return f(this);
    }

    // 0x1166F0  GetIdentityPerTurnFromMartialLaw(void) const)
    Types::FixedPointT<8> GetIdentityPerTurnFromMartialLaw() const {
        static Civ6SDK::GameCoreFunction<Types::FixedPointT<8>(__fastcall*)(const GameCore::City::CulturalIdentity*)> f{
            "?GetIdentityPerTurnFromMartialLaw@CulturalIdentity@City@GameCore@@QEBA?AV?$FixedPointT@$07@@XZ", 0x1166F0 };
        return f(this);
    }

    // 0x116B40  GetIdentityPerTurnFromOccupation(void) const)
    Types::FixedPointT<8> GetIdentityPerTurnFromOccupation() const {
        static Civ6SDK::GameCoreFunction<Types::FixedPointT<8>(__fastcall*)(const GameCore::City::CulturalIdentity*)> f{
            "?GetIdentityPerTurnFromOccupation@CulturalIdentity@City@GameCore@@QEBA?AV?$FixedPointT@$07@@XZ", 0x116B40 };
        return f(this);
    }

    // 0x116C50  GetIdentityPerTurnFromOriginalOwnership(void) const)
    Types::FixedPointT<8> GetIdentityPerTurnFromOriginalOwnership() const {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(const GameCore::City::CulturalIdentity*, Types::FixedPointT<8>*)> f{
            "?GetIdentityPerTurnFromOriginalOwnership@CulturalIdentity@City@GameCore@@QEBA?AV?$FixedPointT@$07@@XZ", 0x116C50 };
        Types::FixedPointT<8> out{};
        f(this, &out);
        return out;
    }

    // 0x116D30  GetIdentityPerTurnFromOwnershipBeforeOccupation(void) const)
    Types::FixedPointT<8> GetIdentityPerTurnFromOwnershipBeforeOccupation() const {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(const GameCore::City::CulturalIdentity*, Types::FixedPointT<8>*)> f{
            "?GetIdentityPerTurnFromOwnershipBeforeOccupation@CulturalIdentity@City@GameCore@@QEBA?AV?$FixedPointT@$07@@XZ", 0x116D30 };
        Types::FixedPointT<8> out{};
        f(this, &out);
        return out;
    }

    // 0x116D90  GetIdentityPerTurnFromReligion(void) const)
    Types::FixedPointT<8> GetIdentityPerTurnFromReligion() const {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(const GameCore::City::CulturalIdentity*, Types::FixedPointT<8>*)> f{
            "?GetIdentityPerTurnFromReligion@CulturalIdentity@City@GameCore@@QEBA?AV?$FixedPointT@$07@@XZ", 0x116D90 };
        Types::FixedPointT<8> out{};
        f(this, &out);
        return out;
    }

    // 0x116E20  GetIdentityPerTurnFromStarvation(void) const)
    Types::FixedPointT<8> GetIdentityPerTurnFromStarvation() const {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(const GameCore::City::CulturalIdentity*, Types::FixedPointT<8>*)> f{
            "?GetIdentityPerTurnFromStarvation@CulturalIdentity@City@GameCore@@QEBA?AV?$FixedPointT@$07@@XZ", 0x116E20 };
        Types::FixedPointT<8> out{};
        f(this, &out);
        return out;
    }

    // 0x116EA0  GetIdentityPerTurnFromTradeRoutes(void) const)
    Types::FixedPointT<8> GetIdentityPerTurnFromTradeRoutes() const {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(const GameCore::City::CulturalIdentity*, Types::FixedPointT<8>*)> f{
            "?GetIdentityPerTurnFromTradeRoutes@CulturalIdentity@City@GameCore@@QEBA?AV?$FixedPointT@$07@@XZ", 0x116EA0 };
        Types::FixedPointT<8> out{};
        f(this, &out);
        return out;
    }

    // 0x116F80  GetIdentityPerTurnPerCitizen(void) const)
    Types::FixedPointT<8> GetIdentityPerTurnPerCitizen() const {
        static Civ6SDK::GameCoreFunction<Types::FixedPointT<8>(__fastcall*)(const GameCore::City::CulturalIdentity*)> f{
            "?GetIdentityPerTurnPerCitizen@CulturalIdentity@City@GameCore@@QEBA?AV?$FixedPointT@$07@@XZ", 0x116F80 };
        return f(this);
    }

    // 0x117410  GetLoyaltyLevel(void) const)
    GameCore::LoyaltyLevels GetLoyaltyLevel() const {
        static Civ6SDK::GameCoreFunction<GameCore::LoyaltyLevels(__fastcall*)(const GameCore::City::CulturalIdentity*)> f{
            "?GetLoyaltyLevel@CulturalIdentity@City@GameCore@@QEBA?AW4LoyaltyLevels@3@XZ", 0x117410 };
        return f(this);
    }

    // 0x1176F0  GetPotentialTransferPlayer(void) const)
    GameCore::PlayerTypes GetPotentialTransferPlayer() const {
        static Civ6SDK::GameCoreFunction<GameCore::PlayerTypes(__fastcall*)(const GameCore::City::CulturalIdentity*)> f{
            "?GetPotentialTransferPlayer@CulturalIdentity@City@GameCore@@QEBA?AW4PlayerTypes@3@XZ", 0x1176F0 };
        return f(this);
    }

    // 0x118120  Initialize(class GameCore::City::Instance *))
    void Initialize(GameCore::City::Instance* a0) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::City::CulturalIdentity*, GameCore::City::Instance*)> f{
            "?Initialize@CulturalIdentity@City@GameCore@@QEAAXPEAVInstance@23@@Z", 0x118120 };
        f(this, a0);
    }

    // 0x118320  IsAlwaysFullyLoyal(void) const)
    bool IsAlwaysFullyLoyal() const {
        static Civ6SDK::GameCoreFunction<bool(__fastcall*)(const GameCore::City::CulturalIdentity*)> f{
            "?IsAlwaysFullyLoyal@CulturalIdentity@City@GameCore@@QEBA_NXZ", 0x118320 };
        return f(this);
    }

    // 0x118400  RecalculateConversionTrends()
    void RecalculateConversionTrends() {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::City::CulturalIdentity*)> f{
            "?RecalculateConversionTrends@CulturalIdentity@City@GameCore@@AEAAXXZ", 0x118400 };
        f(this);
    }

    // 0x118590  ResetAccumulatedIdentity()
    void ResetAccumulatedIdentity() {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::City::CulturalIdentity*)> f{
            "?ResetAccumulatedIdentity@CulturalIdentity@City@GameCore@@QEAAXXZ", 0x118590 };
        f(this);
    }
};

}  // namespace City
}  // namespace GameCore

