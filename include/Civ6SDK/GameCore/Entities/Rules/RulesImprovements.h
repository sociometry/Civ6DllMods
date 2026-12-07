#pragma once
// ============================================================================
// Civ6SDK/Entities/Rules/RulesImprovements.h
//
// GameCore::Rules::Improvements::Instance —— 改良设施规则
//
// 签名来自 GameCore_XP2_FinalRelease.map，用 tools/rva_to_symbol.exe
// 确认在 Loader 符号库中存在。只收两者都有的。
// 注释里的 0xXXXXXX 是当前版本 RVA（symdb），换版本会变，只作排查参照。
// ============================================================================

#include "Civ6SDK/GameCore/Entities/Common.h"

namespace GameCore::Rules::Improvements {

class Instance {
public:
    // 0x375F20  Instance *)
    void ExecuteImprovementCaptures(GameCore::Player::Instance* a0) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Rules::Improvements::Instance*, GameCore::Player::Instance*)> f{
            "?ExecuteImprovementCaptures@Instance@Improvements@Rules@GameCore@@QEAAXPEAV1Player@4@@Z", 0x3757e0 };
        f(this, a0);
    }

    // 0x375bc0  GetID(void) const
    unsigned int GetID() const {
        static Civ6SDK::GameCoreFunction<unsigned int(__fastcall*)(const GameCore::Rules::Improvements::Instance*)> f{
            "?GetID@Instance@Improvements@Rules@GameCore@@UEBAIXZ", 0x375bc0 };
        return f(this);
    }

    // 0x376310  Instance const *, int)
    void HandleImprovementVisUpdates(GameCore::Map::Plot::Instance const* a0, int a1) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Rules::Improvements::Instance*, GameCore::Map::Plot::Instance const*, int)> f{
            "?HandleImprovementVisUpdates@Instance@Improvements@Rules@GameCore@@QEAAXPEBV1Plot@Map@4@H@Z", 0x375bd0 };
        f(this, a0, a1);
    }

    // 0x375DA0  IsFinalKindOf(unsigned int) const
    bool IsFinalKindOf(unsigned int a0) const {
        static Civ6SDK::GameCoreFunction<bool(__fastcall*)(const GameCore::Rules::Improvements::Instance*, unsigned int)> f{
            "?IsFinalKindOf@Instance@Improvements@Rules@GameCore@@UEBA_NI@Z", 0x375da0 };
        return f(this, a0);
    }

    // 0x375DB0  IsKindOf(unsigned int) const
    bool IsKindOf(unsigned int a0) const {
        static Civ6SDK::GameCoreFunction<bool(__fastcall*)(const GameCore::Rules::Improvements::Instance*, unsigned int)> f{
            "?IsKindOf@Instance@Improvements@Rules@GameCore@@UEBA_NI@Z", 0x375db0 };
        return f(this, a0);
    }

    // 0x375dd0  Uninitialize(void)
    void Uninitialize() {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Rules::Improvements::Instance*)> f{
            "?Uninitialize@Instance@Improvements@Rules@GameCore@@UEAAXXZ", 0x375dd0 };
        f(this);
    }

    // 0x376540  Instance const *)
    bool UnitActivateImprovement(GameCore::Unit::Instance* a0, GameCore::Map::Plot::Instance const* a1) {
        static Civ6SDK::GameCoreFunction<bool(__fastcall*)(GameCore::Rules::Improvements::Instance*, GameCore::Unit::Instance*, GameCore::Map::Plot::Instance const*)> f{
            "?UnitActivateImprovement@Instance@Improvements@Rules@GameCore@@QEAA_NPEAV1Unit@4@PEBV1Plot@Map@4@@Z", 0x375e00 };
        return f(this, a0, a1);
    }
};

}  // namespace GameCore::Rules::Improvements
