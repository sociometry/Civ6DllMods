#pragma once
// ============================================================================
// Civ6SDK/GameCore/Effects/Services/CombatProposals.h
//
// GameEffects::CombatProposals —— 战斗提案（AI 提议的战斗）
//
// 签名来自 GameCore_XP2_FinalRelease.map，用 tools/rva_to_symbol.exe
// 逐个确认在 Loader 符号库中存在。只收两者都有的。
//
// 注释里的 0xXXXXXX 是当前版本 RVA（symdb 结果），换版本会变，
// 只作排查参照；实际调用走符号名。
// ============================================================================

#include "Civ6SDK/GameCore/Entities/Common.h"

namespace GameEffects {

class CombatProposals {
public:
    // 0x950090  ForgetAllCombat(void)
    void ForgetAllCombat() {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameEffects::CombatProposals*)> f{
            "?ForgetAllCombat@CombatProposals@GameEffects@@QEAAXXZ", 0x950090 };
        f(this);
    }

    // 0x9501a0  ForgetCombat(unsigned int)
    void ForgetCombat(unsigned int a0) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameEffects::CombatProposals*, unsigned int)> f{
            "?ForgetCombat@CombatProposals@GameEffects@@QEAAXI@Z", 0x9501a0 };
        f(this, a0);
    }
};

}  // namespace GameEffects
