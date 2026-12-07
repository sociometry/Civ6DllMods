#pragma once
// ============================================================================
// Civ6SDK/GameCore/Entities/PlotYields.h
//
// GameEffects::PlotYields —— 地块产出（Plot 的产出视图）
//
// 签名来自 GameCore_XP2_FinalRelease.map，用 tools/rva_to_symbol.exe
// 逐个确认在 Loader 符号库中存在。只收两者都有的。
//
// 注释里的 0xXXXXXX 是当前版本 RVA（symdb 结果），换版本会变，
// 只作排查参照；实际调用走符号名。
// ============================================================================

#include "Civ6SDK/GameCore/Entities/Common.h"

namespace GameEffects {

class PlotYields {
public:
    // 0x943260  ImprovementTypes)
    unsigned int AddPlotYields(GameCore::Map::Plot::Instance const* a0, GameCore::City::Instance const* a1, GameCore::ImprovementTypes a2) {
        static Civ6SDK::GameCoreFunction<unsigned int(__fastcall*)(GameEffects::PlotYields*, GameCore::Map::Plot::Instance const*, GameCore::City::Instance const*, GameCore::ImprovementTypes)> f{
            "?AddPlotYields@PlotYields@GameEffects@@QEAAIPEBVInstance@Plot@Map@GameCore@@PEBV3City@6@W4ImprovementTypes@6@@Z", 0x9432a0 };
        return f(this, a0, a1, a2);
    }

    // 0x973F80  RemoveAllPlotYields(void)
    void RemoveAllPlotYields() {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameEffects::PlotYields*)> f{
            "?RemoveAllPlotYields@PlotYields@GameEffects@@QEAAXXZ", 0x973f80 };
        f(this);
    }

    // 0x974520  RemovePlotYields(unsigned int)
    void RemovePlotYields(unsigned int a0) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameEffects::PlotYields*, unsigned int)> f{
            "?RemovePlotYields@PlotYields@GameEffects@@QEAAXI@Z", 0x974520 };
        f(this, a0);
    }
};

}  // namespace GameEffects
