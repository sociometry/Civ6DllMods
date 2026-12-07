#pragma once
// ============================================================================
// Civ6SDK/GameCore/Entities/Player/PlayerTrade.h
//
// GameCore::Player::Trade —— 玩家的贸易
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
class Trade {
public:
    // 0x33BA00  CalcFavorPerTurnFromTradePartners(void) const)
    int CalcFavorPerTurnFromTradePartners() const {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(const GameCore::Player::Trade*)> f{
            "?CalcFavorPerTurnFromTradePartners@Trade@Player@GameCore@@QEBAHXZ", 0x33ba00 };
        return f(this);
    }

    // 0x33BA40  ChangeCityStateDistrictTradeRouteBonus(enum GameCore::YieldTypes, class FixedPointT<8>))
    void ChangeCityStateDistrictTradeRouteBonus(GameCore::YieldTypes a0, Types::FixedPointT<8> a1) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Player::Trade*, GameCore::YieldTypes, Types::FixedPointT<8>)> f{
            "?ChangeCityStateDistrictTradeRouteBonus@Trade@Player@GameCore@@QEAAXW4YieldTypes@3@V?$FixedPointT@$07@@@Z", 0x33ba40 };
        f(this, a0, a1);
    }

    // 0x33BAA0  ChangeDestinationYieldForAllyRoute(enum GameCore::YieldTypes, class FixedPointT<8>))
    void ChangeDestinationYieldForAllyRoute(GameCore::YieldTypes a0, Types::FixedPointT<8> a1) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Player::Trade*, GameCore::YieldTypes, Types::FixedPointT<8>)> f{
            "?ChangeDestinationYieldForAllyRoute@Trade@Player@GameCore@@QEAAXW4YieldTypes@3@V?$FixedPointT@$07@@@Z", 0x33baa0 };
        f(this, a0, a1);
    }

    // 0x33BB60  ChangeDestinationYieldModifier(enum GameCore::YieldTypes, class FixedPointT<8>))
    void ChangeDestinationYieldModifier(GameCore::YieldTypes a0, Types::FixedPointT<8> a1) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Player::Trade*, GameCore::YieldTypes, Types::FixedPointT<8>)> f{
            "?ChangeDestinationYieldModifier@Trade@Player@GameCore@@QEAAXW4YieldTypes@3@V?$FixedPointT@$07@@@Z", 0x33bb60 };
        f(this, a0, a1);
    }

    // 0x33BC50  ChangeDestinationYieldPerTerrainForDomestic(enum GameCore::YieldTypes, enum GameCore::TerrainTypes, class FixedPo)
    void ChangeDestinationYieldPerTerrainForDomestic(GameCore::YieldTypes a0, GameCore::TerrainTypes a1, Types::FixedPointT<8> a2) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Player::Trade*, GameCore::YieldTypes, GameCore::TerrainTypes, Types::FixedPointT<8>)> f{
            "?ChangeDestinationYieldPerTerrainForDomestic@Trade@Player@GameCore@@QEAAXW4YieldTypes@3@W4TerrainTypes@3@V?$FixedPointT@$07@@@Z", 0x33bc50 };
        f(this, a0, a1, a2);
    }

    // 0x33BCE0  ChangeDestinationYieldPerTerrainForInternational(enum GameCore::YieldTypes, enum GameCore::TerrainTypes, class FixedPo)
    void ChangeDestinationYieldPerTerrainForInternational(GameCore::YieldTypes a0, GameCore::TerrainTypes a1, Types::FixedPointT<8> a2) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Player::Trade*, GameCore::YieldTypes, GameCore::TerrainTypes, Types::FixedPointT<8>)> f{
            "?ChangeDestinationYieldPerTerrainForInternational@Trade@Player@GameCore@@QEAAXW4YieldTypes@3@W4TerrainTypes@3@V?$FixedPointT@$07@@@Z", 0x33bce0 };
        f(this, a0, a1, a2);
    }

    // 0x33BD70  ChangeDomesticTradeDisabledCount(int))
    void ChangeDomesticTradeDisabledCount(int a0) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Player::Trade*, int)> f{
            "?ChangeDomesticTradeDisabledCount@Trade@Player@GameCore@@QEAAXH@Z", 0x33bd70 };
        f(this, a0);
    }

    // 0x33BDE0  ChangeExtraWaterRangeRefuel(int))
    void ChangeExtraWaterRangeRefuel(int a0) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Player::Trade*, int)> f{
            "?ChangeExtraWaterRangeRefuel@Trade@Player@GameCore@@QEAAXH@Z", 0x33bde0 };
        f(this, a0);
    }

    // 0x33BE30  ChangeFlatYieldBonus(enum GameCore::YieldTypes, class FixedPointT<8>))
    void ChangeFlatYieldBonus(GameCore::YieldTypes a0, Types::FixedPointT<8> a1) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Player::Trade*, GameCore::YieldTypes, Types::FixedPointT<8>)> f{
            "?ChangeFlatYieldBonus@Trade@Player@GameCore@@QEAAXW4YieldTypes@3@V?$FixedPointT@$07@@@Z", 0x33be30 };
        f(this, a0, a1);
    }

    // 0x33BE90  ChangeFlatYieldBonusForCityState(enum GameCore::YieldTypes, class FixedPointT<8>))
    void ChangeFlatYieldBonusForCityState(GameCore::YieldTypes a0, Types::FixedPointT<8> a1) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Player::Trade*, GameCore::YieldTypes, Types::FixedPointT<8>)> f{
            "?ChangeFlatYieldBonusForCityState@Trade@Player@GameCore@@QEAAXW4YieldTypes@3@V?$FixedPointT@$07@@@Z", 0x33be90 };
        f(this, a0, a1);
    }

    // 0x33BEF0  ChangeFlatYieldBonusForDomestic(enum GameCore::YieldTypes, bool, class FixedPointT<8>))
    void ChangeFlatYieldBonusForDomestic(GameCore::YieldTypes a0, bool a1, Types::FixedPointT<8> a2) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Player::Trade*, GameCore::YieldTypes, bool, Types::FixedPointT<8>)> f{
            "?ChangeFlatYieldBonusForDomestic@Trade@Player@GameCore@@QEAAXW4YieldTypes@3@_NV?$FixedPointT@$07@@@Z", 0x33bef0 };
        f(this, a0, a1, a2);
    }

    // 0x33C010  ChangeImprovedRouteLevel(int))
    void ChangeImprovedRouteLevel(int a0) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Player::Trade*, int)> f{
            "?ChangeImprovedRouteLevel@Trade@Player@GameCore@@QEAAXH@Z", 0x33c010 };
        f(this, a0);
    }

    // 0x33C040  ChangeInternationalMajorsTradeDisabledCount(int))
    void ChangeInternationalMajorsTradeDisabledCount(int a0) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Player::Trade*, int)> f{
            "?ChangeInternationalMajorsTradeDisabledCount@Trade@Player@GameCore@@QEAAXH@Z", 0x33c040 };
        f(this, a0);
    }

    // 0x33C0B0  ChangeInternationalMinorsTradeDisabledCount(int))
    void ChangeInternationalMinorsTradeDisabledCount(int a0) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Player::Trade*, int)> f{
            "?ChangeInternationalMinorsTradeDisabledCount@Trade@Player@GameCore@@QEAAXH@Z", 0x33c0b0 };
        f(this, a0);
    }

    // 0x33C120  ChangeInternationalYieldModifier(enum GameCore::YieldTypes, class FixedPointT<8>))
    void ChangeInternationalYieldModifier(GameCore::YieldTypes a0, Types::FixedPointT<8> a1) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Player::Trade*, GameCore::YieldTypes, Types::FixedPointT<8>)> f{
            "?ChangeInternationalYieldModifier@Trade@Player@GameCore@@QEAAXW4YieldTypes@3@V?$FixedPointT@$07@@@Z", 0x33c120 };
        f(this, a0, a1);
    }

    // 0x33C180  ChangeInternationalYieldPerImprovementAtOrigin(enum GameCore::YieldTypes, enum GameCore::ImprovementTypes, class Fix)
    void ChangeInternationalYieldPerImprovementAtOrigin(GameCore::YieldTypes a0, GameCore::ImprovementTypes a1, Types::FixedPointT<8> a2) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Player::Trade*, GameCore::YieldTypes, GameCore::ImprovementTypes, Types::FixedPointT<8>)> f{
            "?ChangeInternationalYieldPerImprovementAtOrigin@Trade@Player@GameCore@@QEAAXW4YieldTypes@3@W4ImprovementTypes@3@V?$FixedPointT@$07@@@Z", 0x33c180 };
        f(this, a0, a1, a2);
    }

    // 0x33C210  ChangeOriginYieldForAllyRoute(enum GameCore::YieldTypes, class FixedPointT<8>))
    void ChangeOriginYieldForAllyRoute(GameCore::YieldTypes a0, Types::FixedPointT<8> a1) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Player::Trade*, GameCore::YieldTypes, Types::FixedPointT<8>)> f{
            "?ChangeOriginYieldForAllyRoute@Trade@Player@GameCore@@QEAAXW4YieldTypes@3@V?$FixedPointT@$07@@@Z", 0x33c210 };
        f(this, a0, a1);
    }

    // 0x33C270  ChangeOriginYieldForSuzerainRoute(enum GameCore::YieldTypes, class FixedPointT<8>))
    void ChangeOriginYieldForSuzerainRoute(GameCore::YieldTypes a0, Types::FixedPointT<8> a1) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Player::Trade*, GameCore::YieldTypes, Types::FixedPointT<8>)> f{
            "?ChangeOriginYieldForSuzerainRoute@Trade@Player@GameCore@@QEAAXW4YieldTypes@3@V?$FixedPointT@$07@@@Z", 0x33c270 };
        f(this, a0, a1);
    }

    // 0x33C2D0  ChangeOriginYieldModifier(enum GameCore::YieldTypes, class FixedPointT<8>))
    void ChangeOriginYieldModifier(GameCore::YieldTypes a0, Types::FixedPointT<8> a1) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Player::Trade*, GameCore::YieldTypes, Types::FixedPointT<8>)> f{
            "?ChangeOriginYieldModifier@Trade@Player@GameCore@@QEAAXW4YieldTypes@3@V?$FixedPointT@$07@@@Z", 0x33c2d0 };
        f(this, a0, a1);
    }

    // 0x33C450  ChangeOriginYieldPerTerrainForInternational(enum GameCore::YieldTypes, enum GameCore::TerrainTypes, class FixedPo)
    void ChangeOriginYieldPerTerrainForInternational(GameCore::YieldTypes a0, GameCore::TerrainTypes a1, Types::FixedPointT<8> a2) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Player::Trade*, GameCore::YieldTypes, GameCore::TerrainTypes, Types::FixedPointT<8>)> f{
            "?ChangeOriginYieldPerTerrainForInternational@Trade@Player@GameCore@@QEAAXW4YieldTypes@3@W4TerrainTypes@3@V?$FixedPointT@$07@@@Z", 0x33c450 };
        f(this, a0, a1, a2);
    }

    // 0x33C4E0  ChangeOutgoingRouteCapacity(int))
    void ChangeOutgoingRouteCapacity(int a0) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Player::Trade*, int)> f{
            "?ChangeOutgoingRouteCapacity@Trade@Player@GameCore@@QEAAXH@Z", 0x33c4e0 };
        f(this, a0);
    }

    // 0x33C540  ChangePerSpecialtyDistrictYieldBonusForDomestic(enum GameCore::YieldTypes, class FixedPointT<8>))
    void ChangePerSpecialtyDistrictYieldBonusForDomestic(GameCore::YieldTypes a0, Types::FixedPointT<8> a1) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Player::Trade*, GameCore::YieldTypes, Types::FixedPointT<8>)> f{
            "?ChangePerSpecialtyDistrictYieldBonusForDomestic@Trade@Player@GameCore@@QEAAXW4YieldTypes@3@V?$FixedPointT@$07@@@Z", 0x33c540 };
        f(this, a0, a1);
    }

    // 0x33C5A0  ChangePerSpecialtyDistrictYieldBonusForInternational(enum GameCore::YieldTypes, class FixedPointT<8>))
    void ChangePerSpecialtyDistrictYieldBonusForInternational(GameCore::YieldTypes a0, Types::FixedPointT<8> a1) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Player::Trade*, GameCore::YieldTypes, Types::FixedPointT<8>)> f{
            "?ChangePerSpecialtyDistrictYieldBonusForInternational@Trade@Player@GameCore@@QEAAXW4YieldTypes@3@V?$FixedPointT@$07@@@Z", 0x33c5a0 };
        f(this, a0, a1);
    }

    // 0x33C600  ChangeYieldBonusForProgressDifference(int))
    void ChangeYieldBonusForProgressDifference(int a0) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Player::Trade*, int)> f{
            "?ChangeYieldBonusForProgressDifference@Trade@Player@GameCore@@QEAAXH@Z", 0x33c600 };
        f(this, a0);
    }

    // 0x33C630  ChangeYieldPerFollower(enum GameCore::YieldTypes, class FixedPointT<8>))
    void ChangeYieldPerFollower(GameCore::YieldTypes a0, Types::FixedPointT<8> a1) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Player::Trade*, GameCore::YieldTypes, Types::FixedPointT<8>)> f{
            "?ChangeYieldPerFollower@Trade@Player@GameCore@@QEAAXW4YieldTypes@3@V?$FixedPointT@$07@@@Z", 0x33c630 };
        f(this, a0, a1);
    }

    // 0x33C680  ChangeYieldPerPathTile(enum GameCore::YieldTypes, class FixedPointT<8>))
    void ChangeYieldPerPathTile(GameCore::YieldTypes a0, Types::FixedPointT<8> a1) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Player::Trade*, GameCore::YieldTypes, Types::FixedPointT<8>)> f{
            "?ChangeYieldPerPathTile@Trade@Player@GameCore@@QEAAXW4YieldTypes@3@V?$FixedPointT@$07@@@Z", 0x33c680 };
        f(this, a0, a1);
    }

    // 0x33C6D0  ChangeYieldPerTradingPostInForeignCity(enum GameCore::YieldTypes, class FixedPointT<8>))
    void ChangeYieldPerTradingPostInForeignCity(GameCore::YieldTypes a0, Types::FixedPointT<8> a1) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Player::Trade*, GameCore::YieldTypes, Types::FixedPointT<8>)> f{
            "?ChangeYieldPerTradingPostInForeignCity@Trade@Player@GameCore@@QEAAXW4YieldTypes@3@V?$FixedPointT@$07@@@Z", 0x33c6d0 };
        f(this, a0, a1);
    }

    // 0x33C720  ChangeYieldPerTradingPostInOwnCity(enum GameCore::YieldTypes, class FixedPointT<8>))
    void ChangeYieldPerTradingPostInOwnCity(GameCore::YieldTypes a0, Types::FixedPointT<8> a1) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Player::Trade*, GameCore::YieldTypes, Types::FixedPointT<8>)> f{
            "?ChangeYieldPerTradingPostInOwnCity@Trade@Player@GameCore@@QEAAXW4YieldTypes@3@V?$FixedPointT@$07@@@Z", 0x33c720 };
        f(this, a0, a1);
    }

    // 0x33C770  CheckCapacityNotification()
    void CheckCapacityNotification() {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Player::Trade*)> f{
            "?CheckCapacityNotification@Trade@Player@GameCore@@QEAAXXZ", 0x33c770 };
        f(this);
    }

    // 0x33C800  CountOutgoingRoutes(void) const)
    int CountOutgoingRoutes() const {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(const GameCore::Player::Trade*)> f{
            "?CountOutgoingRoutes@Trade@Player@GameCore@@QEBAHXZ", 0x33c800 };
        return f(this);
    }

    // 0x33CD90  DoTurnActivate()
    void DoTurnActivate() {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Player::Trade*)> f{
            "?DoTurnActivate@Trade@Player@GameCore@@QEAAXXZ", 0x33cd90 };
        f(this);
    }

    // 0x33BB00  GetDestinationYieldForAllyRoute(enum GameCore::YieldTypes) const)
    Types::FixedPointT<8> GetDestinationYieldForAllyRoute(GameCore::YieldTypes a0) const {
        static Civ6SDK::GameCoreFunction<Types::FixedPointT<8>(__fastcall*)(const GameCore::Player::Trade*, GameCore::YieldTypes)> f{
            "?GetDestinationYieldForAllyRoute@Trade@Player@GameCore@@QEBA?AV?$FixedPointT@$07@@W4YieldTypes@3@@Z", 0x33bb00 };
        return f(this, a0);
    }

    // 0x33BBC0  GetDestinationYieldPerImprovementAtDestination(enum GameCore::YieldTypes, enum GameCore::ImprovementTypes) const)
    Types::FixedPointT<8> GetDestinationYieldPerImprovementAtDestination(GameCore::YieldTypes a0, GameCore::ImprovementTypes a1) const {
        static Civ6SDK::GameCoreFunction<Types::FixedPointT<8>(__fastcall*)(const GameCore::Player::Trade*, GameCore::YieldTypes, GameCore::ImprovementTypes)> f{
            "?GetDestinationYieldPerImprovementAtDestination@Trade@Player@GameCore@@QEBA?AV?$FixedPointT@$07@@W4YieldTypes@3@W4ImprovementTypes@3@@Z", 0x33bbc0 };
        return f(this, a0, a1);
    }

    // 0x33CFC0  GetDestinationYieldPerTerrainForDomestic(enum GameCore::YieldTypes, enum GameCore::TerrainTypes) const)
    Types::FixedPointT<8> GetDestinationYieldPerTerrainForDomestic(GameCore::YieldTypes a0, GameCore::TerrainTypes a1) const {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(const GameCore::Player::Trade*, GameCore::YieldTypes, GameCore::TerrainTypes, Types::FixedPointT<8>*)> f{
            "?GetDestinationYieldPerTerrainForDomestic@Trade@Player@GameCore@@QEBA?AV?$FixedPointT@$07@@W4YieldTypes@3@W4TerrainTypes@3@@Z", 0x33cfc0 };
        Types::FixedPointT<8> out{};
        f(this, a0, a1, &out);
        return out;
    }

    // 0x33D060  GetDestinationYieldPerTerrainForInternational(enum GameCore::YieldTypes, enum GameCore::TerrainTypes) const)
    Types::FixedPointT<8> GetDestinationYieldPerTerrainForInternational(GameCore::YieldTypes a0, GameCore::TerrainTypes a1) const {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(const GameCore::Player::Trade*, GameCore::YieldTypes, GameCore::TerrainTypes, Types::FixedPointT<8>*)> f{
            "?GetDestinationYieldPerTerrainForInternational@Trade@Player@GameCore@@QEBA?AV?$FixedPointT@$07@@W4YieldTypes@3@W4TerrainTypes@3@@Z", 0x33d060 };
        Types::FixedPointT<8> out{};
        f(this, a0, a1, &out);
        return out;
    }

    // 0x33D2E0  GetImprovedRouteLevel(void) const)
    int GetImprovedRouteLevel() const {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(const GameCore::Player::Trade*)> f{
            "?GetImprovedRouteLevel@Trade@Player@GameCore@@QEBAHXZ", 0x33d2e0 };
        return f(this);
    }

    // 0x33D330  GetInternationalYieldPerImprovementAtOrigin(enum GameCore::YieldTypes, enum GameCore::ImprovementTypes) const)
    Types::FixedPointT<8> GetInternationalYieldPerImprovementAtOrigin(GameCore::YieldTypes a0, GameCore::ImprovementTypes a1) const {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(const GameCore::Player::Trade*, GameCore::YieldTypes, GameCore::ImprovementTypes, Types::FixedPointT<8>*)> f{
            "?GetInternationalYieldPerImprovementAtOrigin@Trade@Player@GameCore@@QEBA?AV?$FixedPointT@$07@@W4YieldTypes@3@W4ImprovementTypes@3@@Z", 0x33d330 };
        Types::FixedPointT<8> out{};
        f(this, a0, a1, &out);
        return out;
    }

    // 0x33D4B0  GetOriginYieldPerImprovementAtDestination(enum GameCore::YieldTypes, enum GameCore::ImprovementTypes) const)
    Types::FixedPointT<8> GetOriginYieldPerImprovementAtDestination(GameCore::YieldTypes a0, GameCore::ImprovementTypes a1) const {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(const GameCore::Player::Trade*, GameCore::YieldTypes, GameCore::ImprovementTypes, Types::FixedPointT<8>*)> f{
            "?GetOriginYieldPerImprovementAtDestination@Trade@Player@GameCore@@QEBA?AV?$FixedPointT@$07@@W4YieldTypes@3@W4ImprovementTypes@3@@Z", 0x33d4b0 };
        Types::FixedPointT<8> out{};
        f(this, a0, a1, &out);
        return out;
    }

    // 0x33D550  GetOriginYieldPerTerrainForDomestic(enum GameCore::YieldTypes, enum GameCore::TerrainTypes) const)
    Types::FixedPointT<8> GetOriginYieldPerTerrainForDomestic(GameCore::YieldTypes a0, GameCore::TerrainTypes a1) const {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(const GameCore::Player::Trade*, GameCore::YieldTypes, GameCore::TerrainTypes, Types::FixedPointT<8>*)> f{
            "?GetOriginYieldPerTerrainForDomestic@Trade@Player@GameCore@@QEBA?AV?$FixedPointT@$07@@W4YieldTypes@3@W4TerrainTypes@3@@Z", 0x33d550 };
        Types::FixedPointT<8> out{};
        f(this, a0, a1, &out);
        return out;
    }

    // 0x33D5F0  GetOriginYieldPerTerrainForInternational(enum GameCore::YieldTypes, enum GameCore::TerrainTypes) const)
    Types::FixedPointT<8> GetOriginYieldPerTerrainForInternational(GameCore::YieldTypes a0, GameCore::TerrainTypes a1) const {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(const GameCore::Player::Trade*, GameCore::YieldTypes, GameCore::TerrainTypes, Types::FixedPointT<8>*)> f{
            "?GetOriginYieldPerTerrainForInternational@Trade@Player@GameCore@@QEBA?AV?$FixedPointT@$07@@W4YieldTypes@3@W4TerrainTypes@3@@Z", 0x33d5f0 };
        Types::FixedPointT<8> out{};
        f(this, a0, a1, &out);
        return out;
    }

    // 0x33C3C0  GetRouteRange(void) const)
    int GetRouteRange() const {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(const GameCore::Player::Trade*)> f{
            "?GetRouteRange@Trade@Player@GameCore@@QEBAHXZ", 0x33c3c0 };
        return f(this);
    }

    // 0x33D750  GetYieldBonusForProgressDifference(enum GameCore::YieldTypes, enum GameCore::PlayerTypes) const)
    Types::FixedPointT<8> GetYieldBonusForProgressDifference(GameCore::YieldTypes a0, GameCore::PlayerTypes a1) const {
        static Civ6SDK::GameCoreFunction<Types::FixedPointT<8>(__fastcall*)(const GameCore::Player::Trade*, GameCore::YieldTypes, GameCore::PlayerTypes)> f{
            "?GetYieldBonusForProgressDifference@Trade@Player@GameCore@@QEBA?AV?$FixedPointT@$07@@W4YieldTypes@3@W4PlayerTypes@3@@Z", 0x33d750 };
        return f(this, a0, a1);
    }

    // 0x33D880  GetYieldPerFollowerReligion(void) const)
    GameCore::ReligionTypes GetYieldPerFollowerReligion() const {
        static Civ6SDK::GameCoreFunction<GameCore::ReligionTypes(__fastcall*)(const GameCore::Player::Trade*)> f{
            "?GetYieldPerFollowerReligion@Trade@Player@GameCore@@QEBA?AW4ReligionTypes@3@XZ", 0x33d880 };
        return f(this);
    }

    // 0x33D9B0  HasTradingPostInOpponentCity(enum GameCore::PlayerTypes, bool) const)
    bool HasTradingPostInOpponentCity(GameCore::PlayerTypes a0, bool a1) const {
        static Civ6SDK::GameCoreFunction<bool(__fastcall*)(const GameCore::Player::Trade*, GameCore::PlayerTypes, bool)> f{
            "?HasTradingPostInOpponentCity@Trade@Player@GameCore@@QEBA_NW4PlayerTypes@3@_N@Z", 0x33d9b0 };
        return f(this, a0, a1);
    }

    // 0x33DA60  Initialize(class GameCore::Player::Instance *))
    void Initialize(GameCore::Player::Instance* a0) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Player::Trade*, GameCore::Player::Instance*)> f{
            "?Initialize@Trade@Player@GameCore@@QEAAXPEAVInstance@23@@Z", 0x33da60 };
        f(this, a0);
    }

    // 0x33DB10  OnPlayerEraChanged(class GameCore::Player::Instance *, enum GameCore::EraTypes))
    void OnPlayerEraChanged(GameCore::Player::Instance* a0, GameCore::EraTypes a1) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Player::Trade*, GameCore::Player::Instance*, GameCore::EraTypes)> f{
            "?OnPlayerEraChanged@Trade@Player@GameCore@@QEAAXPEAVInstance@23@W4EraTypes@3@@Z", 0x33db10 };
        f(this, a0, a1);
    }

    // 0x33DCF0  OnPlayersMet(class GameCore::Player::Instance *, class GameCore::Player::Instance )
    void OnPlayersMet(GameCore::Player::Instance* a0, GameCore::Player::Instance* a1) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Player::Trade*, GameCore::Player::Instance*, GameCore::Player::Instance*)> f{
            "?OnPlayersMet@Trade@Player@GameCore@@QEAAXPEAVInstance@23@0@Z", 0x33dcf0 };
        f(this, a0, a1);
    }

    // 0x33DD70  OnTradePostToBeCreated(class GameCore::City::Instance *, class GameCore::Player::Instance &))
    void OnTradePostToBeCreated(GameCore::City::Instance* a0, GameCore::Player::Instance& a1) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Player::Trade*, GameCore::City::Instance*, GameCore::Player::Instance&)> f{
            "?OnTradePostToBeCreated@Trade@Player@GameCore@@QEAAXPEAVInstance@City@3@AEAV423@@Z", 0x33dd70 };
        f(this, a0, a1);
    }

    // 0x33DE70  Reset()
    void Reset() {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Player::Trade*)> f{
            "?Reset@Trade@Player@GameCore@@QEAAXXZ", 0x33de70 };
        f(this);
    }
};

}  // namespace Player
}  // namespace GameCore

