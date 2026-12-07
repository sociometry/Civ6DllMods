#pragma once
// ============================================================================
// Civ6SDK/GameCore/Managers/Combat.h
//
// GameCore::Combat::Manager —— 实体管理器。
//
// 签名来自 GameCore_XP2_FinalRelease.map（编译器产物），
// 并用 tools/rva_to_symbol.exe 批量确认在 Loader 符号库中存在。
// 只收两者都有的。
//
// 注释里的 0xXXXXXX 是当前版本 RVA（symdb 结果），换版本会变，
// 只作排查参照；实际调用走符号名。
// ============================================================================

#include "Civ6SDK/GameCore/Entities/Common.h"

namespace GameCore::Combat {

class Manager {
public:
    // 0x151910  Instance *)
    GameCore::District::Instance* Capture(GameCore::District::Instance* a0, GameCore::PlayerTypes a1, GameCore::Unit::Instance* a2) {
        static Civ6SDK::GameCoreFunction<GameCore::District::Instance*(__fastcall*)(GameCore::Combat::Manager*, GameCore::District::Instance*, GameCore::PlayerTypes, GameCore::Unit::Instance*)> f{
            "?Capture@Manager@Combat@GameCore@@SAPEAVInstance@District@3@PEAV453@W4PlayerTypes@3@PEAV4Unit@3@@Z", 0x151900 };
        return f(this, a0, a1, a2);
    }

    // 0x151F00  Instance *)
    void DestroyBuildingsOnCapture(GameCore::District::Instance* a0) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Combat::Manager*, GameCore::District::Instance*)> f{
            "?DestroyBuildingsOnCapture@Manager@Combat@GameCore@@KAXPEAVInstance@District@3@@Z", 0x151ef0 };
        f(this, a0);
    }

    // 0x159B10  Instance const *)
    GameCore::CombatTypes GetCombatType(GameCore::District::Instance const* a0, GameCore::Unit::Instance const* a1) {
        static Civ6SDK::GameCoreFunction<GameCore::CombatTypes(__fastcall*)(GameCore::Combat::Manager*, GameCore::District::Instance const*, GameCore::Unit::Instance const*)> f{
            "?GetCombatType@Manager@Combat@GameCore@@SA?AW4CombatTypes@3@PEBVInstance@District@3@PEBV5Unit@3@@Z", 0x159b00 };
        return f(this, a0, a1);
    }

    // 0x159B60  Instance const *)
    GameCore::CombatTypes GetCombatType(GameCore::Unit::Instance const* a0, GameCore::Unit::Instance const* a1) {
        static Civ6SDK::GameCoreFunction<GameCore::CombatTypes(__fastcall*)(GameCore::Combat::Manager*, GameCore::Unit::Instance const*, GameCore::Unit::Instance const*)> f{
            "?GetCombatType@Manager@Combat@GameCore@@SA?AW4CombatTypes@3@PEBVInstance@Unit@3@0@Z", 0x159b50 };
        return f(this, a0, a1);
    }

    // 0x159C60  Instance const *)
    GameCore::CombatTypes GetCombatType(GameCore::Unit::Instance const* a0, GameCore::District::Instance const* a1) {
        static Civ6SDK::GameCoreFunction<GameCore::CombatTypes(__fastcall*)(GameCore::Combat::Manager*, GameCore::Unit::Instance const*, GameCore::District::Instance const*)> f{
            "?GetCombatType@Manager@Combat@GameCore@@SA?AW4CombatTypes@3@PEBVInstance@Unit@3@PEBV5District@3@@Z", 0x159c50 };
        return f(this, a0, a1);
    }

    // 0x15A2F0  PlayerTypes)
    bool IsEnemy(GameCore::PlayerTypes a0, GameCore::PlayerTypes a1) {
        static Civ6SDK::GameCoreFunction<bool(__fastcall*)(GameCore::Combat::Manager*, GameCore::PlayerTypes, GameCore::PlayerTypes)> f{
            "?IsEnemy@Manager@Combat@GameCore@@SA_NW4PlayerTypes@3@0@Z", 0x15a2e0 };
        return f(this, a0, a1);
    }

    // 0x15A780  Instance const *, unsigned int)
    bool IsUnitVisible(GameCore::PlayerTypes a0, GameCore::Unit::Instance const* a1, unsigned int a2) {
        static Civ6SDK::GameCoreFunction<bool(__fastcall*)(GameCore::Combat::Manager*, GameCore::PlayerTypes, GameCore::Unit::Instance const*, unsigned int)> f{
            "?IsUnitVisible@Manager@Combat@GameCore@@SA_NW4PlayerTypes@3@PEBVInstance@Unit@3@I@Z", 0x15a770 };
        return f(this, a0, a1, a2);
    }

    // 0x15A8E0  Instance *, unsigned int, bool)
    void KillCaptureGarrisonUnits(GameCore::District::Instance* a0, GameCore::PlayerTypes a1, GameCore::Unit::Instance* a2, unsigned int a3, bool a4) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Combat::Manager*, GameCore::District::Instance*, GameCore::PlayerTypes, GameCore::Unit::Instance*, unsigned int, bool)> f{
            "?KillCaptureGarrisonUnits@Manager@Combat@GameCore@@KAXPEAVInstance@District@3@W4PlayerTypes@3@PEAV4Unit@3@I_N@Z", 0x15a8d0 };
        f(this, a0, a1, a2, a3, a4);
    }

    // 0x15AC00  Instance *, bool)
    void KillCaptureGarrisonUnits(GameCore::District::Instance* a0, GameCore::PlayerTypes a1, GameCore::Unit::Instance* a2, bool a3) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Combat::Manager*, GameCore::District::Instance*, GameCore::PlayerTypes, GameCore::Unit::Instance*, bool)> f{
            "?KillCaptureGarrisonUnits@Manager@Combat@GameCore@@KAXPEAVInstance@District@3@W4PlayerTypes@3@PEAV4Unit@3@_N@Z", 0x15abf0 };
        f(this, a0, a1, a2, a3);
    }

    // 0x15B2E0  Instance *)
    void RemoveDefensiveBuildings(GameCore::District::Instance* a0) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Combat::Manager*, GameCore::District::Instance*)> f{
            "?RemoveDefensiveBuildings@Manager@Combat@GameCore@@KAXPEAVInstance@District@3@@Z", 0x15b2d0 };
        f(this, a0);
    }

    // 0x161CF0  Instance const *)
    bool TestAttackInto(GameCore::Unit::Instance const* a0, GameCore::Map::Plot::Instance const* a1) {
        static Civ6SDK::GameCoreFunction<bool(__fastcall*)(GameCore::Combat::Manager*, GameCore::Unit::Instance const*, GameCore::Map::Plot::Instance const*)> f{
            "?TestAttackInto@Manager@Combat@GameCore@@SA_NPEBVInstance@Unit@3@PEBV4Plot@Map@3@@Z", 0x161ce0 };
        return f(this, a0, a1);
    }
};

}  // namespace GameCore::Combat
