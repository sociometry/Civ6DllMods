#pragma once
// ============================================================================
// Civ6SDK/GameCore/Entities/BarbarianManager.h
//
// GameCore::Barbarian::Manager —— 蛮族主管理器 —— 40/52 = 77%
//
// 签名来自 GameCore_XP2_FinalRelease.map，用 tools/rva_to_symbol.exe
// 确认在 Loader 符号库中存在。只收两者都有的。
// ============================================================================

#include "Civ6SDK/GameCore/Entities/Common.h"

struct lua_State;

namespace GameCore {
namespace Barbarian {
class Manager {
public:
    // 0x0E1E20  AcquireTechsAndCivics()
    void AcquireTechsAndCivics() {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Barbarian::Manager*)> f{
            "?AcquireTechsAndCivics@Manager@Barbarian@GameCore@@AEAAXXZ", 0x0E1E20 };
        f(this);
    }

    // 0x0E2050  AdjustForceNeeded(int, unsigned int &, unsigned int &, unsigned int &, unsigned int &, )
    void AdjustForceNeeded(int a0, unsigned int& a1, unsigned int& a2, unsigned int& a3, unsigned int& a4, GameCore::HandicapTypes a5, bool a6) const {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(const GameCore::Barbarian::Manager*, int, unsigned int&, unsigned int&, unsigned int&, unsigned int&, GameCore::HandicapTypes, bool)> f{
            "?AdjustForceNeeded@Manager@Barbarian@GameCore@@QEBAXHAEAI000W4HandicapTypes@3@_N@Z", 0x0E2050 };
        f(this, a0, a1, a2, a3, a4, a5, a6);
    }

    // 0x0E20C0  CanTribeTrainUnitNow(int, enum GameCore::UnitTypes) const)
    bool CanTribeTrainUnitNow(int a0, GameCore::UnitTypes a1) const {
        static Civ6SDK::GameCoreFunction<bool(__fastcall*)(const GameCore::Barbarian::Manager*, int, GameCore::UnitTypes)> f{
            "?CanTribeTrainUnitNow@Manager@Barbarian@GameCore@@QEBA_NHW4UnitTypes@3@@Z", 0x0E20C0 };
        return f(this, a0, a1);
    }

    // 0x0E2220  ChangeSpawnRate(int, int))
    void ChangeSpawnRate(int a0, int a1) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Barbarian::Manager*, int, int)> f{
            "?ChangeSpawnRate@Manager@Barbarian@GameCore@@QEAAXHH@Z", 0x0E2220 };
        f(this, a0, a1);
    }

    // 0x0E2270  CreateCamps()
    void CreateCamps() {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Barbarian::Manager*)> f{
            "?CreateCamps@Manager@Barbarian@GameCore@@AEAAXXZ", 0x0E2270 };
        f(this);
    }

    // 0x0E2AA0  CreateSpecificTribe(enum GameCore::BarbarianNameTypes, int))
    int CreateSpecificTribe(GameCore::BarbarianNameTypes a0, int a1) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(GameCore::Barbarian::Manager*, GameCore::BarbarianNameTypes, int)> f{
            "?CreateSpecificTribe@Manager@Barbarian@GameCore@@QEAAHW4BarbarianNameTypes@3@H@Z", 0x0E2AA0 };
        return f(this, a0, a1);
    }

    // 0x0E2C50  CreateTribeOfType(enum GameCore::BarbarianTribeTypes, int))
    int CreateTribeOfType(GameCore::BarbarianTribeTypes a0, int a1) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(GameCore::Barbarian::Manager*, GameCore::BarbarianTribeTypes, int)> f{
            "?CreateTribeOfType@Manager@Barbarian@GameCore@@QEAAHW4BarbarianTribeTypes@3@H@Z", 0x0E2C50 };
        return f(this, a0, a1);
    }

    // 0x0E2E20  CreateTribeUnits(int, char const *, int, int, int))
    bool CreateTribeUnits(int a0, char const* a1, int a2, int a3, int a4) {
        static Civ6SDK::GameCoreFunction<bool(__fastcall*)(GameCore::Barbarian::Manager*, int, char const*, int, int, int)> f{
            "?CreateTribeUnits@Manager@Barbarian@GameCore@@QEAA_NHPEBDHHH@Z", 0x0E2E20 };
        return f(this, a0, a1, a2, a3, a4);
    }

    // 0x0E36D0  FindTribeOfType(enum GameCore::BarbarianTribeTypes, bool) const)
    GameCore::BarbarianNameTypes FindTribeOfType(GameCore::BarbarianTribeTypes a0, bool a1) const {
        static Civ6SDK::GameCoreFunction<GameCore::BarbarianNameTypes(__fastcall*)(const GameCore::Barbarian::Manager*, GameCore::BarbarianTribeTypes, bool)> f{
            "?FindTribeOfType@Manager@Barbarian@GameCore@@QEBA?AW4BarbarianNameTypes@3@W4BarbarianTribeTypes@3@_N@Z", 0x0E36D0 };
        return f(this, a0, a1);
    }

    // 0x0E3F60  GetPreviousCampDistanceFromPlot(int) const)
    int GetPreviousCampDistanceFromPlot(int a0) const {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(const GameCore::Barbarian::Manager*, int)> f{
            "?GetPreviousCampDistanceFromPlot@Manager@Barbarian@GameCore@@AEBAHH@Z", 0x0E3F60 };
        return f(this, a0);
    }

    // 0x0E4620  InitializeCampEvaluators()
    void InitializeCampEvaluators() {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Barbarian::Manager*)> f{
            "?InitializeCampEvaluators@Manager@Barbarian@GameCore@@AEAAXXZ", 0x0E4620 };
        f(this);
    }

    // 0x0E4770  InitializePlayer(class GameCore::Player::Instance *))
    void InitializePlayer(GameCore::Player::Instance* a0) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Barbarian::Manager*, GameCore::Player::Instance*)> f{
            "?InitializePlayer@Manager@Barbarian@GameCore@@QEAAXPEAVInstance@Player@3@@Z", 0x0E4770 };
        f(this, a0);
    }

    // 0x0E4930  InitializePostLoad()
    void InitializePostLoad() {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Barbarian::Manager*)> f{
            "?InitializePostLoad@Manager@Barbarian@GameCore@@QEAAXXZ", 0x0E4930 };
        f(this);
    }

    // 0x0E4970  InitializeSignals()
    void InitializeSignals() {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Barbarian::Manager*)> f{
            "?InitializeSignals@Manager@Barbarian@GameCore@@AEAAXXZ", 0x0E4970 };
        f(this);
    }

    // 0x0E50F0  OnBehaviorTreeNotice(unsigned int, int))
    void OnBehaviorTreeNotice(unsigned int a0, int a1) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Barbarian::Manager*, unsigned int, int)> f{
            "?OnBehaviorTreeNotice@Manager@Barbarian@GameCore@@AEAAXIH@Z", 0x0E50F0 };
        f(this, a0, a1);
    }

    // 0x0E5400  OnGameStarted()
    void OnGameStarted() {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Barbarian::Manager*)> f{
            "?OnGameStarted@Manager@Barbarian@GameCore@@AEAAXXZ", 0x0E5400 };
        f(this);
    }

    // 0x0E5BE0  OnPillage(class GameCore::Unit::Instance const *, enum GameCore::ImprovementTyp)
    void OnPillage(GameCore::Unit::Instance const* a0, GameCore::ImprovementTypes a1, GameCore::BuildingTypes a2, GameCore::DistrictTypes a3, int a4) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Barbarian::Manager*, GameCore::Unit::Instance const*, GameCore::ImprovementTypes, GameCore::BuildingTypes, GameCore::DistrictTypes, int)> f{
            "?OnPillage@Manager@Barbarian@GameCore@@AEAAXPEBVInstance@Unit@3@W4ImprovementTypes@3@W4BuildingTypes@3@W4DistrictTypes@3@H@Z", 0x0E5BE0 };
        f(this, a0, a1, a2, a3, a4);
    }

    // 0x0E5CD0  RemoveTribe(int))
    void RemoveTribe(int a0) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Barbarian::Manager*, int)> f{
            "?RemoveTribe@Manager@Barbarian@GameCore@@QEAAXH@Z", 0x0E5CD0 };
        f(this, a0);
    }

    // 0x0E6260  Reset()
    void Reset() {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Barbarian::Manager*)> f{
            "?Reset@Manager@Barbarian@GameCore@@UEAAXXZ", 0x0E6260 };
        f(this);
    }

    // 0x0E64E0  StartOperationWithCityTarget(int, char const *, enum GameCore::PlayerTypes, unsigned int))
    bool StartOperationWithCityTarget(int a0, char const* a1, GameCore::PlayerTypes a2, unsigned int a3) {
        static Civ6SDK::GameCoreFunction<bool(__fastcall*)(GameCore::Barbarian::Manager*, int, char const*, GameCore::PlayerTypes, unsigned int)> f{
            "?StartOperationWithCityTarget@Manager@Barbarian@GameCore@@QEAA_NHPEBDW4PlayerTypes@3@I@Z", 0x0E64E0 };
        return f(this, a0, a1, a2, a3);
    }

    // 0x0E6750  Uninitialize()
    void Uninitialize() {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Barbarian::Manager*)> f{
            "?Uninitialize@Manager@Barbarian@GameCore@@UEAAXXZ", 0x0E6750 };
        f(this);
    }
};

}  // namespace Barbarian
}  // namespace GameCore

