#pragma once
// ============================================================================
// Civ6SDK/Entities/Cache/MapCache.h
//
// GameCore::Cache::Map::Instance —— 地图缓存（寻路/可见性/区域的派生数据）
//
// 签名来自 GameCore_XP2_FinalRelease.map，用 tools/rva_to_symbol.exe
// 逐个确认在 Loader 符号库中存在。只收两者都有的。
// 注释里的 0xXXXXXX 是当前版本 RVA（symdb），换版本会变，只作排查参照。
// ============================================================================

#include "Civ6SDK/GameCore/Entities/Common.h"

namespace GameCore::Cache::Map {

class Instance {
public:
    // 0x011A00  FeatureTypes) const
    int GetFeatureCount(GameCore::FeatureTypes a0) const {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(const GameCore::Cache::Map::Instance*, GameCore::FeatureTypes)> f{
            "?GetFeatureCount@Instance@Map@Cache@GameCore@@UEBAHW4FeatureTypes@4@@Z", 0x011A00 };
        return f(this, a0);
    }

    // 0x06C930  GetLandPlotCount(void) const
    int GetLandPlotCount() const {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(const GameCore::Cache::Map::Instance*)> f{
            "?GetLandPlotCount@Instance@Map@Cache@GameCore@@UEBAHXZ", 0x06C930 };
        return f(this);
    }

    // 0x011A40  ResourceTypes) const
    int GetLandResourceCount(GameCore::ResourceTypes a0) const {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(const GameCore::Cache::Map::Instance*, GameCore::ResourceTypes)> f{
            "?GetLandResourceCount@Instance@Map@Cache@GameCore@@UEBAHW4ResourceTypes@4@@Z", 0x011A40 };
        return f(this, a0);
    }

    // 0x011A70  GetOwnedPlotCount(void) const
    int GetOwnedPlotCount() const {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(const GameCore::Cache::Map::Instance*)> f{
            "?GetOwnedPlotCount@Instance@Map@Cache@GameCore@@UEBAHXZ", 0x011A70 };
        return f(this);
    }

    // 0x011BC0  ResourceTypes) const
    int GetResourceCount(GameCore::ResourceTypes a0) const {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(const GameCore::Cache::Map::Instance*, GameCore::ResourceTypes)> f{
            "?GetResourceCount@Instance@Map@Cache@GameCore@@UEBAHW4ResourceTypes@4@@Z", 0x011BC0 };
        return f(this, a0);
    }

    // 0x011E80  RegisterComponents(void)
    void RegisterComponents() {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Cache::Map::Instance*)> f{
            "?RegisterComponents@Instance@Map@Cache@GameCore@@UEAAXXZ", 0x011E80 };
        f(this);
    }

    // 0x011EB0  Uninitialize(void)
    void Uninitialize() {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Cache::Map::Instance*)> f{
            "?Uninitialize@Instance@Map@Cache@GameCore@@QEAAXXZ", 0x011EB0 };
        f(this);
    }

    // 0x074300  GetNaturalWonderCount(void) const
    int GetNaturalWonderCount() const {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(const GameCore::Cache::Map::Instance*)> f{
            "?GetNaturalWonderCount@Instance@Map@Cache@GameCore@@UEBAHXZ", 0x074300 };
        return f(this);
    }
};

}  // namespace GameCore::Cache::Map
