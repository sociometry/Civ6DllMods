#pragma once
// ============================================================================
// Civ6SDK/GameCore/Entities/Trade/TradeGraph.h
//
// GameCore::Trade::Graph —— 贸易路线图 —— 42/43 = 98%
//
// 签名来自 GameCore_XP2_FinalRelease.map，用 tools/rva_to_symbol.exe
// 确认在 Loader 符号库中存在。只收两者都有的。
// ============================================================================

#include "Civ6SDK/GameCore/Entities/Common.h"

struct lua_State;

namespace GameCore {
namespace Trade {
class Graph {
public:
    // 0x383970  Clear()
    void Clear() {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Trade::Graph*)> f{
            "?Clear@Graph@Trade@GameCore@@AEAAXXZ", 0x383970 };
        f(this);
    }

    // 0x385ee0  HasActiveRoute(int) const)
    bool HasActiveRoute(int a0) const {
        static Civ6SDK::GameCoreFunction<bool(__fastcall*)(const GameCore::Trade::Graph*, int)> f{
            "?HasActiveRoute@Graph@Trade@GameCore@@QEBA_NH@Z", 0x385ee0 };
        return f(this, a0);
    }

    // 0x386140  Initialize()
    void Initialize() {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Trade::Graph*)> f{
            "?Initialize@Graph@Trade@GameCore@@QEAAXXZ", 0x386140 };
        f(this);
    }

    // 0x3867F0  RemoveEdgeByID(int))
    bool RemoveEdgeByID(int a0) {
        static Civ6SDK::GameCoreFunction<bool(__fastcall*)(GameCore::Trade::Graph*, int)> f{
            "?RemoveEdgeByID@Graph@Trade@GameCore@@AEAA_NH@Z", 0x3867f0 };
        return f(this, a0);
    }

    // 0x387c30  Uninitialize()
    void Uninitialize() {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Trade::Graph*)> f{
            "?Uninitialize@Graph@Trade@GameCore@@QEAAXXZ", 0x387c30 };
        f(this);
    }
};

}  // namespace Trade
}  // namespace GameCore

