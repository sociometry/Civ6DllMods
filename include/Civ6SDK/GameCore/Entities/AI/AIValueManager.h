#pragma once
// ============================================================================
// Civ6SDK/GameCore/Entities/AI/AIValueManager.h
//
// GameCore::AI::ValueManager —— AI 权重表（调平衡的入口）—— 45/45 全覆盖
//
// 签名来自 GameCore_XP2_FinalRelease.map，用 tools/rva_to_symbol.exe
// 确认在 Loader 符号库中存在。只收两者都有的。
// ============================================================================

#include "Civ6SDK/GameCore/Entities/Common.h"

struct lua_State;

namespace GameCore {
namespace AI {
class ValueManager {
public:
    // 0x5270e0  AllianceValue(class FixedPointT<8>, int, class GameCore::Player::Instance const &, )
    static Types::FixedPointT<8> AllianceValue(Types::FixedPointT<8> a0, int a1, GameCore::Player::Instance const& a2, GameCore::PlayerTypes a3) {
        static Civ6SDK::GameCoreFunction<Types::FixedPointT<8>(__fastcall*)(Types::FixedPointT<8>, int, GameCore::Player::Instance const&, GameCore::PlayerTypes)> f{
            "?AllianceValue@ValueManager@AI@GameCore@@SA?AV?$FixedPointT@$07@@V4@HAEBVInstance@Player@3@W4PlayerTypes@3@@Z", 0x5270e0 };
        return f(a0, a1, a2, a3);
    }

    // 0x527280  AmenityValue(class GameCore::Player::Instance const &, class GameCore::City::Insta)
    static Types::FixedPointT<8> AmenityValue(GameCore::Player::Instance const& a0, GameCore::City::Instance const& a1, int a2, Types::FixedPointT<8> a3, int a4, int a5) {
        static Civ6SDK::GameCoreFunction<Types::FixedPointT<8>(__fastcall*)(GameCore::Player::Instance const&, GameCore::City::Instance const&, int, Types::FixedPointT<8>, int, int)> f{
            "?AmenityValue@ValueManager@AI@GameCore@@SA?AV?$FixedPointT@$07@@AEBVInstance@Player@3@AEBV5City@3@HV4@HH@Z", 0x527280 };
        return f(a0, a1, a2, a3, a4, a5);
    }

    // 0x528120  DiscountFixedAmount(class FixedPointT<8>, class FixedPointT<8>, int))
    static Types::FixedPointT<8> DiscountFixedAmount(Types::FixedPointT<8> a0, Types::FixedPointT<8> a1, int a2) {
        static Civ6SDK::GameCoreFunction<Types::FixedPointT<8>(__fastcall*)(Types::FixedPointT<8>, Types::FixedPointT<8>, int)> f{
            "?DiscountFixedAmount@ValueManager@AI@GameCore@@SA?AV?$FixedPointT@$07@@V4@0H@Z", 0x528120 };
        return f(a0, a1, a2);
    }

    // 0x5282f0  DiscountIncomeStream(class FixedPointT<8>, class FixedPointT<8>, int))
    static Types::FixedPointT<8> DiscountIncomeStream(Types::FixedPointT<8> a0, Types::FixedPointT<8> a1, int a2) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(Types::FixedPointT<8>, Types::FixedPointT<8>, int, Types::FixedPointT<8>*)> f{
            "?DiscountIncomeStream@ValueManager@AI@GameCore@@SA?AV?$FixedPointT@$07@@V4@0H@Z", 0x5282f0 };
        Types::FixedPointT<8> out{};
        f(a0, a1, a2, &out);
        return out;
    }

    // 0x528640  DiscountTimedIncomeStream(class FixedPointT<8>, class FixedPointT<8>, int, int))
    static Types::FixedPointT<8> DiscountTimedIncomeStream(Types::FixedPointT<8> a0, Types::FixedPointT<8> a1, int a2, int a3) {
        static Civ6SDK::GameCoreFunction<Types::FixedPointT<8>(__fastcall*)(Types::FixedPointT<8>, Types::FixedPointT<8>, int, int)> f{
            "?DiscountTimedIncomeStream@ValueManager@AI@GameCore@@SA?AV?$FixedPointT@$07@@V4@0HH@Z", 0x528640 };
        return f(a0, a1, a2, a3);
    }

    // 0x5286e0  GainResourceValue(class GameCore::Player::Instance const &, enum GameCore::ResourceType)
    static Types::FixedPointT<8> GainResourceValue(GameCore::Player::Instance const& a0, GameCore::ResourceTypes a1, int a2, Types::FixedPointT<8> a3, int a4, int a5) {
        static Civ6SDK::GameCoreFunction<Types::FixedPointT<8>(__fastcall*)(GameCore::Player::Instance const&, GameCore::ResourceTypes, int, Types::FixedPointT<8>, int, int)> f{
            "?GainResourceValue@ValueManager@AI@GameCore@@SA?AV?$FixedPointT@$07@@AEBVInstance@Player@3@W4ResourceTypes@3@HV4@HH@Z", 0x5286e0 };
        return f(a0, a1, a2, a3, a4, a5);
    }

    // 0x528ED0  GetBestTradeRouteValue(class GameCore::Player::Instance const *))
    static Types::FixedPointT<8> GetBestTradeRouteValue(GameCore::Player::Instance const* a0) {
        static Civ6SDK::GameCoreFunction<Types::FixedPointT<8>(__fastcall*)(GameCore::Player::Instance const*)> f{
            "?GetBestTradeRouteValue@ValueManager@AI@GameCore@@SA?AV?$FixedPointT@$07@@PEBVInstance@Player@3@@Z", 0x528ed0 };
        return f(a0);
    }

    // 0x528F00  GetCheapestBuilderForImprovement(enum GameCore::ImprovementTypes, class GameCore::Player::Instance con)
    GameCore::UnitTypes GetCheapestBuilderForImprovement(GameCore::ImprovementTypes a0, GameCore::Player::Instance const& a1) {
        static Civ6SDK::GameCoreFunction<GameCore::UnitTypes(__fastcall*)(GameCore::AI::ValueManager*, GameCore::ImprovementTypes, GameCore::Player::Instance const&)> f{
            "?GetCheapestBuilderForImprovement@ValueManager@AI@GameCore@@CA?AW4UnitTypes@3@W4ImprovementTypes@3@AEBVInstance@Player@3@@Z", 0x528f00 };
        return f(this, a0, a1);
    }

    // 0x529510  HarvestResourceValue(enum GameCore::ResourceTypes, class FixedPointT<8>, int, int, class G)
    Types::FixedPointT<8> HarvestResourceValue(GameCore::ResourceTypes a0, Types::FixedPointT<8> a1, int a2, int a3, GameCore::Player::Instance const& a4) {
        static Civ6SDK::GameCoreFunction<Types::FixedPointT<8>(__fastcall*)(GameCore::AI::ValueManager*, GameCore::ResourceTypes, Types::FixedPointT<8>, int, int, GameCore::Player::Instance const&)> f{
            "?HarvestResourceValue@ValueManager@AI@GameCore@@CA?AV?$FixedPointT@$07@@W4ResourceTypes@3@V4@HHAEBVInstance@Player@3@@Z", 0x529510 };
        return f(this, a0, a1, a2, a3, a4);
    }

    // 0x529D80  LevyValue(class GameCore::Player::Instance const &, enum GameCore::PlayerTypes,)
    static Types::FixedPointT<8> LevyValue(GameCore::Player::Instance const& a0, GameCore::PlayerTypes a1, Types::FixedPointT<8> a2, int a3, int a4) {
        static Civ6SDK::GameCoreFunction<Types::FixedPointT<8>(__fastcall*)(GameCore::Player::Instance const&, GameCore::PlayerTypes, Types::FixedPointT<8>, int, int)> f{
            "?LevyValue@ValueManager@AI@GameCore@@SA?AV?$FixedPointT@$07@@AEBVInstance@Player@3@W4PlayerTypes@3@V4@HH@Z", 0x529d80 };
        return f(a0, a1, a2, a3, a4);
    }

    // 0x52AF20  NormalizePseudoYields(class FixedPointT<8>, enum GameCore::PseudoYieldTypes, class GameCore)
    static Types::FixedPointT<8> NormalizePseudoYields(Types::FixedPointT<8> a0, GameCore::PseudoYieldTypes a1, GameCore::Player::Instance const* a2, GameCore::PlayerTypes a3) {
        static Civ6SDK::GameCoreFunction<Types::FixedPointT<8>(__fastcall*)(Types::FixedPointT<8>, GameCore::PseudoYieldTypes, GameCore::Player::Instance const*, GameCore::PlayerTypes)> f{
            "?NormalizePseudoYields@ValueManager@AI@GameCore@@SA?AV?$FixedPointT@$07@@V4@W4PseudoYieldTypes@3@PEBVInstance@Player@3@W4PlayerTypes@3@@Z", 0x52af20 };
        return f(a0, a1, a2, a3);
    }

    // 0x52B0F0  NormalizeYields(class FixedPointT<8>, enum GameCore::YieldTypes, class GameCore::Play)
    static Types::FixedPointT<8> NormalizeYields(Types::FixedPointT<8> a0, GameCore::YieldTypes a1, GameCore::Player::Instance const* a2) {
        static Civ6SDK::GameCoreFunction<Types::FixedPointT<8>(__fastcall*)(Types::FixedPointT<8>, GameCore::YieldTypes, GameCore::Player::Instance const*)> f{
            "?NormalizeYields@ValueManager@AI@GameCore@@SA?AV?$FixedPointT@$07@@V4@W4YieldTypes@3@PEBVInstance@Player@3@@Z", 0x52b0f0 };
        return f(a0, a1, a2);
    }

    // 0x52B1E0  PowerValue(class GameCore::Player::Instance const &, class GameCore::City::Insta)
    static Types::FixedPointT<8> PowerValue(GameCore::Player::Instance const& a0, GameCore::City::Instance const& a1, int a2, Types::FixedPointT<8> a3, int a4, int a5) {
        static Civ6SDK::GameCoreFunction<Types::FixedPointT<8>(__fastcall*)(GameCore::Player::Instance const&, GameCore::City::Instance const&, int, Types::FixedPointT<8>, int, int)> f{
            "?PowerValue@ValueManager@AI@GameCore@@SA?AV?$FixedPointT@$07@@AEBVInstance@Player@3@AEBV5City@3@HV4@HH@Z", 0x52b1e0 };
        return f(a0, a1, a2, a3, a4, a5);
    }

    // 0x52B630  TradeRouteValue(class GameCore::Player::Instance const *, class FixedPointT<8>, int, )
    static Types::FixedPointT<8> TradeRouteValue(GameCore::Player::Instance const* a0, Types::FixedPointT<8> a1, int a2, int a3, int a4) {
        static Civ6SDK::GameCoreFunction<Types::FixedPointT<8>(__fastcall*)(GameCore::Player::Instance const*, Types::FixedPointT<8>, int, int, int)> f{
            "?TradeRouteValue@ValueManager@AI@GameCore@@SA?AV?$FixedPointT@$07@@PEBVInstance@Player@3@V4@HHH@Z", 0x52b630 };
        return f(a0, a1, a2, a3, a4);
    }

    // 0x52EC50  Value(enum GameCore::EmergencyTypes, class FixedPointT<8>, int, int, class )
    static Types::FixedPointT<8> Value(GameCore::EmergencyTypes a0, Types::FixedPointT<8> a1, int a2, int a3, GameCore::Player::Instance const& a4, GameCore::PlayerTypes a5, bool& a6) {
        static Civ6SDK::GameCoreFunction<Types::FixedPointT<8>(__fastcall*)(GameCore::EmergencyTypes, Types::FixedPointT<8>, int, int, GameCore::Player::Instance const&, GameCore::PlayerTypes, bool&)> f{
            "?Value@ValueManager@AI@GameCore@@SA?AV?$FixedPointT@$07@@W4EmergencyTypes@3@V4@HHAEBVInstance@Player@3@W4PlayerTypes@3@AEA_N@Z", 0x52ec50 };
        return f(a0, a1, a2, a3, a4, a5, a6);
    }

    // 0x531D40  Value(enum GameCore::ResolutionTypes, int, class FixedPointT<8>, int, int, )
    static Types::FixedPointT<8> Value(GameCore::ResolutionTypes a0, int a1, Types::FixedPointT<8> a2, int a3, int a4, GameCore::Player::Instance const& a5) {
        static Civ6SDK::GameCoreFunction<Types::FixedPointT<8>(__fastcall*)(GameCore::ResolutionTypes, int, Types::FixedPointT<8>, int, int, GameCore::Player::Instance const&)> f{
            "?Value@ValueManager@AI@GameCore@@SA?AV?$FixedPointT@$07@@W4ResolutionTypes@3@HV4@HHAEBVInstance@Player@3@@Z", 0x531d40 };
        return f(a0, a1, a2, a3, a4, a5);
    }

    // 0x533170  Value(enum GameCore::UnitTypes, class FixedPointT<8>, int, int, class GameC)
    static Types::FixedPointT<8> Value(GameCore::UnitTypes a0, Types::FixedPointT<8> a1, int a2, int a3, GameCore::Player::Instance const& a4, GameCore::City::Instance const& a5) {
        static Civ6SDK::GameCoreFunction<Types::FixedPointT<8>(__fastcall*)(GameCore::UnitTypes, Types::FixedPointT<8>, int, int, GameCore::Player::Instance const&, GameCore::City::Instance const&)> f{
            "?Value@ValueManager@AI@GameCore@@SA?AV?$FixedPointT@$07@@W4UnitTypes@3@V4@HHAEBVInstance@Player@3@AEBV6City@3@@Z", 0x533170 };
        return f(a0, a1, a2, a3, a4, a5);
    }

    // 0x533FD0  Value(enum GameCore::WarTypes, class FixedPointT<8>, int, class GameCore::P)
    static Types::FixedPointT<8> Value(GameCore::WarTypes a0, Types::FixedPointT<8> a1, int a2, GameCore::Player::Instance const& a3, GameCore::PlayerTypes a4, bool a5) {
        static Civ6SDK::GameCoreFunction<Types::FixedPointT<8>(__fastcall*)(GameCore::WarTypes, Types::FixedPointT<8>, int, GameCore::Player::Instance const&, GameCore::PlayerTypes, bool)> f{
            "?Value@ValueManager@AI@GameCore@@SA?AV?$FixedPointT@$07@@W4WarTypes@3@V4@HAEBVInstance@Player@3@W4PlayerTypes@3@_N@Z", 0x533fd0 };
        return f(a0, a1, a2, a3, a4, a5);
    }

    // 0x534090  WarCost(class FixedPointT<8>, int, class GameCore::Player::Instance const &, )
    static Types::FixedPointT<8> WarCost(Types::FixedPointT<8> a0, int a1, GameCore::Player::Instance const& a2, GameCore::PlayerTypes a3) {
        static Civ6SDK::GameCoreFunction<Types::FixedPointT<8>(__fastcall*)(Types::FixedPointT<8>, int, GameCore::Player::Instance const&, GameCore::PlayerTypes)> f{
            "?WarCost@ValueManager@AI@GameCore@@SA?AV?$FixedPointT@$07@@V4@HAEBVInstance@Player@3@W4PlayerTypes@3@@Z", 0x534090 };
        return f(a0, a1, a2, a3);
    }

    // 0x534200  WarValue(class FixedPointT<8>, int, class GameCore::Player::Instance const &, )
    static Types::FixedPointT<8> WarValue(Types::FixedPointT<8> a0, int a1, GameCore::Player::Instance const& a2, GameCore::PlayerTypes a3) {
        static Civ6SDK::GameCoreFunction<Types::FixedPointT<8>(__fastcall*)(Types::FixedPointT<8>, int, GameCore::Player::Instance const&, GameCore::PlayerTypes)> f{
            "?WarValue@ValueManager@AI@GameCore@@SA?AV?$FixedPointT@$07@@V4@HAEBVInstance@Player@3@W4PlayerTypes@3@@Z", 0x534200 };
        return f(a0, a1, a2, a3);
    }

    // 0x534930  WarmongerCost(enum GameCore::WarTypes, class FixedPointT<8>, int, class GameCore::P)
    static Types::FixedPointT<8> WarmongerCost(GameCore::WarTypes a0, Types::FixedPointT<8> a1, int a2, GameCore::Player::Instance const& a3, GameCore::PlayerTypes a4) {
        static Civ6SDK::GameCoreFunction<Types::FixedPointT<8>(__fastcall*)(GameCore::WarTypes, Types::FixedPointT<8>, int, GameCore::Player::Instance const&, GameCore::PlayerTypes)> f{
            "?WarmongerCost@ValueManager@AI@GameCore@@SA?AV?$FixedPointT@$07@@W4WarTypes@3@V4@HAEBVInstance@Player@3@W4PlayerTypes@3@@Z", 0x534930 };
        return f(a0, a1, a2, a3, a4);
    }
};

}  // namespace AI
}  // namespace GameCore

