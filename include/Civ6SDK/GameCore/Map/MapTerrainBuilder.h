#pragma once
// ============================================================================
// Civ6SDK/GameCore/Map/MapTerrainBuilder.h
//
// GameCore::Map::Terrain::Builder —— 地形构建器（WorldBuilder 用）—— 42/44 = 95%
//
// 签名来自 GameCore_XP2_FinalRelease.map，用 tools/rva_to_symbol.exe
// 确认在 Loader 符号库中存在。只收两者都有的。
// ============================================================================

#include "Civ6SDK/GameCore/Entities/Common.h"

struct lua_State;

namespace GameCore {
namespace Map {
namespace Terrain {
class Builder {
public:
    // 0x5D8D70  AnalyzeChokepoints()
    void AnalyzeChokepoints() {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Map::Terrain::Builder*)> f{
            "?AnalyzeChokepoints@Builder@Terrain@Map@GameCore@@QEAAXXZ", 0x5d8d70 };
        f(this);
    }

    // 0x5DA200  GetFractalFlags(void) const)
    int GetFractalFlags() const {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(const GameCore::Map::Terrain::Builder*)> f{
            "?GetFractalFlags@Builder@Terrain@Map@GameCore@@QEBAHXZ", 0x5da200 };
        return f(this);
    }

    // 0x5DCA70  StampContinents()
    void StampContinents() {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Map::Terrain::Builder*)> f{
            "?StampContinents@Builder@Terrain@Map@GameCore@@QEAAXXZ", 0x5dca70 };
        f(this);
    }
};

}  // namespace Terrain
}  // namespace Map
}  // namespace GameCore

