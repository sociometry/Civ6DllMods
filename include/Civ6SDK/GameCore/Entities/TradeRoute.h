#pragma once
// ============================================================================
// Civ6SDK/Entities/TradeRoute.h
//
// GameCore::Trade::Route —— 贸易路线
//
// 签名来自 GameCore_XP2_FinalRelease.map，用 tools/rva_to_symbol.exe
// 确认在 Loader 符号库中存在。只收两者都有的。
// 注释里的 0xXXXXXX 是当前版本 RVA（symdb），换版本会变，只作排查参照。
// ============================================================================

#include "Civ6SDK/GameCore/Entities/Common.h"

namespace GameCore::Trade {

class Route {
public:
    // 0x3943B0  YieldTypes) const
    Types::FixedPointT<8> GetDestinationYieldAmount(GameCore::YieldTypes a0) const {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(const GameCore::Trade::Route*, GameCore::YieldTypes, Types::FixedPointT<8>*)> f{
            "?GetDestinationYieldAmount@Route@Trade@GameCore@@QEBA?AV?$FixedPointT@$07@@W4YieldTypes@3@@Z", 0x393c70 };
        Types::FixedPointT<8> out{};
        f(this, a0, &out);
        return out;
    }

    // 0x394440  YieldTypes) const
    Types::FixedPointT<8> GetOriginYieldAmount(GameCore::YieldTypes a0) const {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(const GameCore::Trade::Route*, GameCore::YieldTypes, Types::FixedPointT<8>*)> f{
            "?GetOriginYieldAmount@Route@Trade@GameCore@@QEBA?AV?$FixedPointT@$07@@W4YieldTypes@3@@Z", 0x393d00 };
        Types::FixedPointT<8> out{};
        f(this, a0, &out);
        return out;
    }
};

}  // namespace GameCore::Trade
