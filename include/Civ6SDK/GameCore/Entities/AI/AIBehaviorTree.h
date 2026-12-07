#pragma once
// ============================================================================
// Civ6SDK/GameCore/Entities/AI/AIBehaviorTree.h
//
// GameCore::AI::BehaviorTree::BehaviorTree —— 行为树 —— 35/45 = 78%
//
// 签名来自 GameCore_XP2_FinalRelease.map，用 tools/rva_to_symbol.exe
// 确认在 Loader 符号库中存在。只收两者都有的。
// ============================================================================

#include "Civ6SDK/GameCore/Entities/Common.h"

struct lua_State;

namespace GameCore {
namespace AI {
namespace BehaviorTree {
class BehaviorTree {
public:
    // 0x540450  InitializePostLoad()
    void InitializePostLoad() {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::AI::BehaviorTree::BehaviorTree*)> f{
            "?InitializePostLoad@BehaviorTree@1AI@GameCore@@QEAAXXZ", 0x540450 };
        f(this);
    }

    // 0x5404a0  InitializeSignals()
    void InitializeSignals() {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::AI::BehaviorTree::BehaviorTree*)> f{
            "?InitializeSignals@BehaviorTree@1AI@GameCore@@AEAAXXZ", 0x5404a0 };
        f(this);
    }

    // 0x540580  InitializeTreeId(unsigned int))
    void InitializeTreeId(unsigned int a0) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::AI::BehaviorTree::BehaviorTree*, unsigned int)> f{
            "?InitializeTreeId@BehaviorTree@1AI@GameCore@@QEAAXI@Z", 0x540580 };
        f(this, a0);
    }

    // 0x540600  InitializeUpdateFunctions()
    void InitializeUpdateFunctions() {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::AI::BehaviorTree::BehaviorTree*)> f{
            "?InitializeUpdateFunctions@BehaviorTree@1AI@GameCore@@CAXXZ", 0x540600 };
        f(this);
    }

    // 0x543250  Next(unsigned int))
    unsigned int Next(unsigned int a0) {
        static Civ6SDK::GameCoreFunction<unsigned int(__fastcall*)(GameCore::AI::BehaviorTree::BehaviorTree*, unsigned int)> f{
            "?Next@BehaviorTree@1AI@GameCore@@AEAAII@Z", 0x543250 };
        return f(this, a0);
    }

    // 0x5432E0  ParentUpdate(unsigned int))
    unsigned int ParentUpdate(unsigned int a0) {
        static Civ6SDK::GameCoreFunction<unsigned int(__fastcall*)(GameCore::AI::BehaviorTree::BehaviorTree*, unsigned int)> f{
            "?ParentUpdate@BehaviorTree@1AI@GameCore@@AEAAII@Z", 0x5432e0 };
        return f(this, a0);
    }

    // 0x543A90  ReleaseUnusedUnits()
    void ReleaseUnusedUnits() {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::AI::BehaviorTree::BehaviorTree*)> f{
            "?ReleaseUnusedUnits@BehaviorTree@1AI@GameCore@@AEAAXXZ", 0x543a90 };
        f(this);
    }

    // 0x543BB0  RemoveContract(unsigned int))
    void RemoveContract(unsigned int a0) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::AI::BehaviorTree::BehaviorTree*, unsigned int)> f{
            "?RemoveContract@BehaviorTree@1AI@GameCore@@QEAAXI@Z", 0x543bb0 };
        f(this, a0);
    }

    // 0x543F90  SyncDefsToBlackboard()
    void SyncDefsToBlackboard() {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::AI::BehaviorTree::BehaviorTree*)> f{
            "?SyncDefsToBlackboard@BehaviorTree@1AI@GameCore@@AEAAXXZ", 0x543f90 };
        f(this);
    }

    // 0x544060  Uninitialize()
    void Uninitialize() {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::AI::BehaviorTree::BehaviorTree*)> f{
            "?Uninitialize@BehaviorTree@1AI@GameCore@@QEAAXXZ", 0x544060 };
        f(this);
    }
};

}  // namespace BehaviorTree
}  // namespace AI
}  // namespace GameCore

