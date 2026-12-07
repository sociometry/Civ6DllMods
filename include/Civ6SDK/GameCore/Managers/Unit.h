#pragma once
// ============================================================================
// Civ6SDK/GameCore/Managers/Unit.h
//
// GameCore::Unit::Manager —— 实体管理器（单例）。
//
// ---------------------------------------------------------------------------
// 管理器 vs 实例
// ---------------------------------------------------------------------------
// Instance 是"某个实体自己"的方法（这个单位能攻击吗、这个城市叫什么名字）。
// Manager 是"创建/销毁/批量查询实体"的入口（造一个单位、杀掉一个单位）。
//
// 两者互补：Manager 的方法大多以 Instance* 作为第一个参数。
//
// ---------------------------------------------------------------------------
// 数据来源与收录标准
// ---------------------------------------------------------------------------
// 签名来自 GameCore_XP2_FinalRelease.map（编译器产物），
// 并用 tools/rva_to_symbol.exe 逐个确认在 Loader 符号库里存在。
// 只收两者都有的。
//
// 注释里的 0xXXXXXX 是当前版本 RVA，换版本会变，只作排查参照。
// ============================================================================

#include "Civ6SDK/GameCore/Entities/Common.h"

namespace GameCore {
namespace Unit {

class Manager {
public:
    // 0x64F210  UnitTypes) const
    bool AreSameFormationClass(GameCore::UnitTypes a0, GameCore::UnitTypes a1) const {
        static Civ6SDK::GameCoreFunction<bool(__fastcall*)(const GameCore::Unit::Manager*, GameCore::UnitTypes, GameCore::UnitTypes)> f{
            "?AreSameFormationClass@Manager@Unit@GameCore@@UEBA_NW4UnitTypes@3@0@Z", 0x64f240 };
        return f(this, a0, a1);
    }

    // 0x64F280  UnitTypes) const
    bool AreTheSameType(GameCore::UnitTypes a0, GameCore::UnitTypes a1) const {
        static Civ6SDK::GameCoreFunction<bool(__fastcall*)(const GameCore::Unit::Manager*, GameCore::UnitTypes, GameCore::UnitTypes)> f{
            "?AreTheSameType@Manager@Unit@GameCore@@UEBA_NW4UnitTypes@3@0@Z", 0x64f2b0 };
        return f(this, a0, a1);
    }

    // 0x64F390  PlayerTypes)
    void ChangeDamage(GameCore::Unit::Instance* a0, int a1, GameCore::PlayerTypes a2) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Unit::Manager*, GameCore::Unit::Instance*, int, GameCore::PlayerTypes)> f{
            "?ChangeDamage@Manager@Unit@GameCore@@UEAAXPEAVInstance@23@HW4PlayerTypes@3@@Z", 0x64f3c0 };
        f(this, a0, a1, a2);
    }

    // 0x64F400  Instance *, int)
    void ChangeMovesRemaining(GameCore::Unit::Instance* a0, int a1) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Unit::Manager*, GameCore::Unit::Instance*, int)> f{
            "?ChangeMovesRemaining@Manager@Unit@GameCore@@UEAAXPEAVInstance@23@H@Z", 0x64f430 };
        f(this, a0, a1);
    }

    // 0x64F420  Instance **)
    void ChangeOwner(GameCore::Unit::Instance* a0, GameCore::PlayerTypes a1, bool a2, bool a3, GameCore::Unit::Instance** a4) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Unit::Manager*, GameCore::Unit::Instance*, GameCore::PlayerTypes, bool, bool, GameCore::Unit::Instance**)> f{
            "?ChangeOwner@Manager@Unit@GameCore@@UEAAXPEAVInstance@23@W4PlayerTypes@3@_N2PEAPEAV423@@Z", 0x64f450 };
        f(this, a0, a1, a2, a3, a4);
    }

    // 0x64FBF0  Instance *, bool)
    bool DestroyUnit(GameCore::Unit::Instance* a0, bool a1) {
        static Civ6SDK::GameCoreFunction<bool(__fastcall*)(GameCore::Unit::Manager*, GameCore::Unit::Instance*, bool)> f{
            "?DestroyUnit@Manager@Unit@GameCore@@UEAA_NPEAVInstance@23@_N@Z", 0x64fc20 };
        return f(this, a0, a1);
    }

    // 0x64FFB0  Instance *)
    bool DoDelayedDeath(GameCore::Unit::Instance* a0) {
        static Civ6SDK::GameCoreFunction<bool(__fastcall*)(GameCore::Unit::Manager*, GameCore::Unit::Instance*)> f{
            "?DoDelayedDeath@Manager@Unit@GameCore@@UEAA_NPEAVInstance@23@@Z", 0x64ffe0 };
        return f(this, a0);
    }

    // 0x64FFE0  Instance *)
    void FinishMoves(GameCore::Unit::Instance* a0) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Unit::Manager*, GameCore::Unit::Instance*)> f{
            "?FinishMoves@Manager@Unit@GameCore@@UEAAXPEAVInstance@23@@Z", 0x650010 };
        f(this, a0);
    }

    // 0x650500  Instance *)
    void Heal(GameCore::Unit::Instance* a0) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Unit::Manager*, GameCore::Unit::Instance*)> f{
            "?Heal@Manager@Unit@GameCore@@UEAAXPEAVInstance@23@@Z", 0x650530 };
        f(this, a0);
    }

    // 0x6506C0  PlayerTypes)
    bool Kill(GameCore::Unit::Instance* a0, bool a1, GameCore::PlayerTypes a2) {
        static Civ6SDK::GameCoreFunction<bool(__fastcall*)(GameCore::Unit::Manager*, GameCore::Unit::Instance*, bool, GameCore::PlayerTypes)> f{
            "?Kill@Manager@Unit@GameCore@@UEAA_NPEAVInstance@23@_NW4PlayerTypes@3@@Z", 0x6506f0 };
        return f(this, a0, a1, a2);
    }

    // 0x650D80  Instance *)
    void RestoreAttacksRemaining(GameCore::Unit::Instance* a0) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Unit::Manager*, GameCore::Unit::Instance*)> f{
            "?RestoreAttacksRemaining@Manager@Unit@GameCore@@UEAAXPEAVInstance@23@@Z", 0x650db0 };
        f(this, a0);
    }

    // 0x650DA0  Instance *)
    void RestoreMovement(GameCore::Unit::Instance* a0) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Unit::Manager*, GameCore::Unit::Instance*)> f{
            "?RestoreMovement@Manager@Unit@GameCore@@UEAAXPEAVInstance@23@@Z", 0x650dd0 };
        f(this, a0);
    }

    // 0x650E80  Instance *)
    void RestoreMovement(GameCore::Formation::Instance* a0) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Unit::Manager*, GameCore::Formation::Instance*)> f{
            "?RestoreMovement@Manager@Unit@GameCore@@UEAAXPEAVInstance@Formation@3@@Z", 0x650eb0 };
        f(this, a0);
    }

    // 0x650F40  Instance *, bool)
    void SetHiddenVisibility(GameCore::Unit::Instance* a0, bool a1) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Unit::Manager*, GameCore::Unit::Instance*, bool)> f{
            "?SetHiddenVisibility@Manager@Unit@GameCore@@UEAAXPEAVInstance@23@_N@Z", 0x650f70 };
        f(this, a0, a1);
    }

    // 0x6511D0  Instance const *, bool)
    bool TryReBase(GameCore::Unit::Instance* a0, GameCore::Map::Plot::Instance const* a1, bool a2) {
        static Civ6SDK::GameCoreFunction<bool(__fastcall*)(GameCore::Unit::Manager*, GameCore::Unit::Instance*, GameCore::Map::Plot::Instance const*, bool)> f{
            "?TryReBase@Manager@Unit@GameCore@@UEAA_NPEAVInstance@23@PEBV4Plot@Map@3@_N@Z", 0x651200 };
        return f(this, a0, a1, a2);
    }
};

}  // namespace Unit
}  // namespace GameCore