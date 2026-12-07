#pragma once
// ============================================================================
// Civ6SDK/GameCore/Map/MapRiverManager.h
//
// GameCore::Map::River::Manager —— 河流管理器 —— 37/43 = 86%
//
// 签名来自 GameCore_XP2_FinalRelease.map，用 tools/rva_to_symbol.exe
// 确认在 Loader 符号库中存在。只收两者都有的。
// ============================================================================

#include "Civ6SDK/GameCore/Entities/Common.h"

struct lua_State;

namespace GameCore {
namespace Map {
namespace River {
class Manager {
public:
    // 0x72C6C0  AddRiverEdge(int, int, int))
    void AddRiverEdge(int a0, int a1, int a2) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Map::River::Manager*, int, int, int)> f{
            "?AddRiverEdge@Manager@River@Map@GameCore@@QEAAXHHH@Z", 0x72c6c0 };
        f(this, a0, a1, a2);
    }

    // 0x72C710  AddRiverEdge(int, enum GameCore::DirectionTypes, int))
    void AddRiverEdge(int a0, GameCore::DirectionTypes a1, int a2) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Map::River::Manager*, int, GameCore::DirectionTypes, int)> f{
            "?AddRiverEdge@Manager@River@Map@GameCore@@QEAAXHW4DirectionTypes@4@H@Z", 0x72c710 };
        f(this, a0, a1, a2);
    }

    // 0x72CA40  AvoidsRandomEventNotification(int, enum GameCore::RandomEventTypes))
    void AvoidsRandomEventNotification(int a0, GameCore::RandomEventTypes a1) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Map::River::Manager*, int, GameCore::RandomEventTypes)> f{
            "?AvoidsRandomEventNotification@Manager@River@Map@GameCore@@IEAAXHW4RandomEventTypes@4@@Z", 0x72ca40 };
        f(this, a0, a1);
    }

    // 0x72CCF0  ChooseRiverName(enum GameCore::CivilizationTypes))
    GameCore::NamedRiverTypes ChooseRiverName(GameCore::CivilizationTypes a0) {
        static Civ6SDK::GameCoreFunction<GameCore::NamedRiverTypes(__fastcall*)(GameCore::Map::River::Manager*, GameCore::CivilizationTypes)> f{
            "?ChooseRiverName@Manager@River@Map@GameCore@@IEAA?AW4NamedRiverTypes@4@W4CivilizationTypes@4@@Z", 0x72ccf0 };
        return f(this, a0);
    }

    // 0x72D130  DiscoverRiver(int, enum GameCore::CivilizationTypes))
    void DiscoverRiver(int a0, GameCore::CivilizationTypes a1) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Map::River::Manager*, int, GameCore::CivilizationTypes)> f{
            "?DiscoverRiver@Manager@River@Map@GameCore@@QEAAXHW4CivilizationTypes@4@@Z", 0x72d130 };
        f(this, a0, a1);
    }

    // 0x72D210  DoTurn()
    void DoTurn() {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Map::River::Manager*)> f{
            "?DoTurn@Manager@River@Map@GameCore@@UEAAXXZ", 0x72d210 };
        f(this);
    }

    // 0x72D4B0  FloodRiver(enum GameCore::NamedRiverTypes, enum GameCore::RandomEventTypes, enum)
    bool FloodRiver(GameCore::NamedRiverTypes a0, GameCore::RandomEventTypes a1, GameCore::PlayerTypes& a2, int& a3, int& a4, int& a5) {
        static Civ6SDK::GameCoreFunction<bool(__fastcall*)(GameCore::Map::River::Manager*, GameCore::NamedRiverTypes, GameCore::RandomEventTypes, GameCore::PlayerTypes&, int&, int&, int&)> f{
            "?FloodRiver@Manager@River@Map@GameCore@@QEAA_NW4NamedRiverTypes@4@W4RandomEventTypes@4@AEAW4PlayerTypes@4@AEAH33@Z", 0x72d4b0 };
        return f(this, a0, a1, a2, a3, a4, a5);
    }

    // 0x72E160  GetFloodPreventionBuilding(void) const)
    GameCore::BuildingTypes GetFloodPreventionBuilding() const {
        static Civ6SDK::GameCoreFunction<GameCore::BuildingTypes(__fastcall*)(const GameCore::Map::River::Manager*)> f{
            "?GetFloodPreventionBuilding@Manager@River@Map@GameCore@@IEBA?AW4BuildingTypes@4@XZ", 0x72e160 };
        return f(this);
    }

    // 0x72E1E0  GetFloodPreventionDistrict(void) const)
    GameCore::DistrictTypes GetFloodPreventionDistrict() const {
        static Civ6SDK::GameCoreFunction<GameCore::DistrictTypes(__fastcall*)(const GameCore::Map::River::Manager*)> f{
            "?GetFloodPreventionDistrict@Manager@River@Map@GameCore@@IEBA?AW4DistrictTypes@4@XZ", 0x72e1e0 };
        return f(this);
    }

    // 0x72EDE0  GetValidFloodplain(int) const)
    GameCore::FeatureTypes GetValidFloodplain(int a0) const {
        static Civ6SDK::GameCoreFunction<GameCore::FeatureTypes(__fastcall*)(const GameCore::Map::River::Manager*, int)> f{
            "?GetValidFloodplain@Manager@River@Map@GameCore@@IEBA?AW4FeatureTypes@4@H@Z", 0x72ede0 };
        return f(this, a0);
    }

    // 0x72F200  InitializeModel()
    void InitializeModel() {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Map::River::Manager*)> f{
            "?InitializeModel@Manager@River@Map@GameCore@@IEAAXXZ", 0x72f200 };
        f(this);
    }

    // 0x72F490  InsertRiverEdge(int, int, int, int))
    void InsertRiverEdge(int a0, int a1, int a2, int a3) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Map::River::Manager*, int, int, int, int)> f{
            "?InsertRiverEdge@Manager@River@Map@GameCore@@QEAAXHHHH@Z", 0x72f490 };
        f(this, a0, a1, a2, a3);
    }

    // 0x72F750  IsFloodplainRevealed(enum GameCore::NamedRiverTypes, enum GameCore::PlayerTypes) const)
    bool IsFloodplainRevealed(GameCore::NamedRiverTypes a0, GameCore::PlayerTypes a1) const {
        static Civ6SDK::GameCoreFunction<bool(__fastcall*)(const GameCore::Map::River::Manager*, GameCore::NamedRiverTypes, GameCore::PlayerTypes)> f{
            "?IsFloodplainRevealed@Manager@River@Map@GameCore@@IEBA_NW4NamedRiverTypes@4@W4PlayerTypes@4@@Z", 0x72f750 };
        return f(this, a0, a1);
    }

    // 0x72F920  MarkFlooded(enum GameCore::NamedRiverTypes, int, int, bool))
    void MarkFlooded(GameCore::NamedRiverTypes a0, int a1, int a2, bool a3) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Map::River::Manager*, GameCore::NamedRiverTypes, int, int, bool)> f{
            "?MarkFlooded@Manager@River@Map@GameCore@@IEAAXW4NamedRiverTypes@4@HH_N@Z", 0x72f920 };
        f(this, a0, a1, a2, a3);
    }

    // 0x72FBB0  OnPostWorldBuilderMapLoad()
    void OnPostWorldBuilderMapLoad() {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Map::River::Manager*)> f{
            "?OnPostWorldBuilderMapLoad@Manager@River@Map@GameCore@@UEAAXXZ", 0x72fbb0 };
        f(this);
    }

    // 0x730500  RemoveRiver(int))
    bool RemoveRiver(int a0) {
        static Civ6SDK::GameCoreFunction<bool(__fastcall*)(GameCore::Map::River::Manager*, int)> f{
            "?RemoveRiver@Manager@River@Map@GameCore@@QEAA_NH@Z", 0x730500 };
        return f(this, a0);
    }

    // 0x730700  RemoveRiverEdge(int, int, int))
    void RemoveRiverEdge(int a0, int a1, int a2) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Map::River::Manager*, int, int, int)> f{
            "?RemoveRiverEdge@Manager@River@Map@GameCore@@QEAAXHHH@Z", 0x730700 };
        f(this, a0, a1, a2);
    }

    // 0x730880  RemoveRiverEdge(int, enum GameCore::DirectionTypes, int))
    void RemoveRiverEdge(int a0, GameCore::DirectionTypes a1, int a2) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Map::River::Manager*, int, GameCore::DirectionTypes, int)> f{
            "?RemoveRiverEdge@Manager@River@Map@GameCore@@QEAAXHW4DirectionTypes@4@H@Z", 0x730880 };
        f(this, a0, a1, a2);
    }

    // 0x730a40  Reset()
    void Reset() {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Map::River::Manager*)> f{
            "?Reset@Manager@River@Map@GameCore@@UEAAXXZ", 0x730a40 };
        f(this);
    }

    // 0x730A50  RestoreFloodplains()
    void RestoreFloodplains() {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Map::River::Manager*)> f{
            "?RestoreFloodplains@Manager@River@Map@GameCore@@QEAAXXZ", 0x730a50 };
        f(this);
    }

    // 0x730C30  SendNotification(enum GameCore::NamedRiverTypes, enum GameCore::RandomEventTypes, bool)
    void SendNotification(GameCore::NamedRiverTypes a0, GameCore::RandomEventTypes a1, bool a2, int a3, int a4, int a5, int a6) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Map::River::Manager*, GameCore::NamedRiverTypes, GameCore::RandomEventTypes, bool, int, int, int, int)> f{
            "?SendNotification@Manager@River@Map@GameCore@@QEAAXW4NamedRiverTypes@4@W4RandomEventTypes@4@_NHHHH@Z", 0x730c30 };
        f(this, a0, a1, a2, a3, a4, a5, a6);
    }

    // 0x731790  SpreadYields(enum GameCore::NamedRiverTypes, enum GameCore::RandomEventTypes, bool)
    void SpreadYields(GameCore::NamedRiverTypes a0, GameCore::RandomEventTypes a1, bool a2, int& a3) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Map::River::Manager*, GameCore::NamedRiverTypes, GameCore::RandomEventTypes, bool, int&)> f{
            "?SpreadYields@Manager@River@Map@GameCore@@QEAAXW4NamedRiverTypes@4@W4RandomEventTypes@4@_NAEAH@Z", 0x731790 };
        f(this, a0, a1, a2, a3);
    }

    // 0x731DA0  UpdateFloods()
    void UpdateFloods() {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Map::River::Manager*)> f{
            "?UpdateFloods@Manager@River@Map@GameCore@@IEAAXXZ", 0x731da0 };
        f(this);
    }
};

}  // namespace River
}  // namespace Map
}  // namespace GameCore

