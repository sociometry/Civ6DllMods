#pragma once
// ============================================================================
// Civ6SDK/GameCore/Map/MapInstance.h
//
// GameCore::Map::Instance —— 整张地图（尺寸 / 遍历 / 查找）
//
// 签名来自 GameCore_XP2_FinalRelease.map，用 tools/rva_to_symbol.exe
// 确认在 Loader 符号库中存在。只收两者都有的。
// ============================================================================

#include "Civ6SDK/GameCore/Entities/Common.h"

// Map 子命名空间的前向声明。必须放在 GameCore::Map 外面 ——
// 在 Map 内部写 ::GameCore::Map::Continent::Instance 时，
// 编译器要先知道 Continent 是个命名空间。
namespace GameCore {
namespace Map {
namespace Continent  { class Instance; }
namespace Region     { class Instance; }
namespace Area       { class Instance; }
namespace River      { class Instance; }
namespace Territory  { class Instance; }
namespace Feature    { class Instance; }
namespace Improvement{ class Instance; }
namespace Landmass   { class Instance; }
namespace StartRegion{ class Instance; }
namespace Route      { namespace Portal { class Instance; } }
namespace Player     { namespace Visibility { class Instance; } }
}  // namespace Map
}  // namespace GameCore

namespace GameCore {
namespace Map {

class Instance {
public:
    // 0x051F90  ChangeLandPlotCount(int)
    void ChangeLandPlotCount(int a0) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Map::Instance*, int)> f{
            "?ChangeLandPlotCount@Instance@Map@GameCore@@IEAAXH@Z", 0x051f90 };
        f(this, a0);
    }

    // 0x051FB0  ResourceTypes, int)
    void ChangeLandResourceCount(GameCore::ResourceTypes a0, int a1) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Map::Instance*, GameCore::ResourceTypes, int)> f{
            "?ChangeLandResourceCount@Instance@Map@GameCore@@IEAAXW4ResourceTypes@3@H@Z", 0x051fc0 };
        f(this, a0, a1);
    }

    // 0x052010  ChangeNaturalWonderCount(int)
    void ChangeNaturalWonderCount(int a0) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Map::Instance*, int)> f{
            "?ChangeNaturalWonderCount@Instance@Map@GameCore@@IEAAXH@Z", 0x052010 };
        f(this, a0);
    }

    // 0x052030  ResourceTypes, int)
    void ChangeResourceCount(GameCore::ResourceTypes a0, int a1) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Map::Instance*, GameCore::ResourceTypes, int)> f{
            "?ChangeResourceCount@Instance@Map@GameCore@@IEAAXW4ResourceTypes@3@H@Z", 0x052040 };
        f(this, a0, a1);
    }

    // 0x052620  DoTurn(void)
    void DoTurn() {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Map::Instance*)> f{
            "?DoTurn@Instance@Map@GameCore@@UEAAXXZ", 0x052620 };
        f(this);
    }

    // 0x052B60  FeatureTypes) const
    int GetFeatureCount(GameCore::FeatureTypes a0) const {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(const GameCore::Map::Instance*, GameCore::FeatureTypes)> f{
            "?GetFeatureCount@Instance@Map@GameCore@@UEBAHW4FeatureTypes@3@@Z", 0x052b70 };
        return f(this, a0);
    }

    // 0x052C60  GetLandPlotCount(void) const
    int GetLandPlotCount() const {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(const GameCore::Map::Instance*)> f{
            "?GetLandPlotCount@Instance@Map@GameCore@@UEBAHXZ", 0x052c60 };
        return f(this);
    }

    // 0x052C60  ResourceTypes) const
    int GetLandResourceCount(GameCore::ResourceTypes a0) const {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(const GameCore::Map::Instance*, GameCore::ResourceTypes)> f{
            "?GetLandResourceCount@Instance@Map@GameCore@@UEBAHW4ResourceTypes@3@@Z", 0x052c70 };
        return f(this, a0);
    }

    // 0x052CE0  GetOwnedPlotCount(void) const
    int GetOwnedPlotCount() const {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(const GameCore::Map::Instance*)> f{
            "?GetOwnedPlotCount@Instance@Map@GameCore@@UEBAHXZ", 0x052ce0 };
        return f(this);
    }

    // 0x052FA0  ResourceTypes) const
    int GetResourceCount(GameCore::ResourceTypes a0) const {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(const GameCore::Map::Instance*, GameCore::ResourceTypes)> f{
            "?GetResourceCount@Instance@Map@GameCore@@UEBAHW4ResourceTypes@3@@Z", 0x052fb0 };
        return f(this, a0);
    }

    // 0x053040  InitPlots(void)
    void InitPlots() {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Map::Instance*)> f{
            "?InitPlots@Instance@Map@GameCore@@IEAAXXZ", 0x053040 };
        f(this);
    }

    // 0x053210  Initialize(void)
    void Initialize() {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Map::Instance*)> f{
            "?Initialize@Instance@Map@GameCore@@QEAAXXZ", 0x053210 };
        f(this);
    }

    // 0x053740  RegisterComponents(void)
    void RegisterComponents() {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Map::Instance*)> f{
            "?RegisterComponents@Instance@Map@GameCore@@UEAAXXZ", 0x053740 };
        f(this);
    }

    // 0x053C50  RestoreVisualState(void)
    bool RestoreVisualState() {
        static Civ6SDK::GameCoreFunction<bool(__fastcall*)(GameCore::Map::Instance*)> f{
            "?RestoreVisualState@Instance@Map@GameCore@@QEAA_NXZ", 0x053c50 };
        return f(this);
    }

    // 0x053CB0  PlayerTypes)
    bool SwapVisibility(GameCore::PlayerTypes a0) {
        static Civ6SDK::GameCoreFunction<bool(__fastcall*)(GameCore::Map::Instance*, GameCore::PlayerTypes)> f{
            "?SwapVisibility@Instance@Map@GameCore@@QEAA_NW4PlayerTypes@3@@Z", 0x053cc0 };
        return f(this, a0);
    }

    // 0x053E60  Uninitialize(void)
    void Uninitialize() {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Map::Instance*)> f{
            "?Uninitialize@Instance@Map@GameCore@@QEAAXXZ", 0x053e60 };
        f(this);
    }
};

}  // namespace Map
}  // namespace GameCore
