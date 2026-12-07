#pragma once
// ============================================================================
// Civ6SDK/Entities/ImprovementDef.h
//
// GameCore::Definition::Improvement —— 改良设施定义（SQL IMPROVEMENTS 行）
//
// 签名来自 GameCore_XP2_FinalRelease.map，用 tools/rva_to_symbol.exe
// 确认在 Loader 符号库中存在。只收两者都有的。
// 注释里的 0xXXXXXX 是当前版本 RVA（symdb），换版本会变，只作排查参照。
// ============================================================================

#include "Civ6SDK/GameCore/Entities/Common.h"

namespace GameCore::Definition {

class Improvement {
public:
    // 0x7D9910  SetPrereqTech(char const *)
    void SetPrereqTech(char const* a0) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Definition::Improvement*, char const*)> f{
            "?SetPrereqTech@Improvement@Definition@GameCore@@QEAAXPEBD@Z", 0x7d9910 };
        f(this, a0);
    }

    // 0x7DA6F0  SetImprovementOnRemove(char const *)
    void SetImprovementOnRemove(char const* a0) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Definition::Improvement*, char const*)> f{
            "?SetImprovementOnRemove@Improvement@Definition@GameCore@@QEAAXPEBD@Z", 0x7da6f0 };
        f(this, a0);
    }

    // 0x7DA830  SetImprovementType(char const *)
    void SetImprovementType(char const* a0) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Definition::Improvement*, char const*)> f{
            "?SetImprovementType@Improvement@Definition@GameCore@@QEAAXPEBD@Z", 0x7da830 };
        f(this, a0);
    }

    // 0x7DAF90  SetPlunderType(char const *)
    void SetPlunderType(char const* a0) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Definition::Improvement*, char const*)> f{
            "?SetPlunderType@Improvement@Definition@GameCore@@QEAAXPEBD@Z", 0x7daf90 };
        f(this, a0);
    }

    // 0x7DC430  SetYieldFromAppeal(char const *)
    void SetYieldFromAppeal(char const* a0) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Definition::Improvement*, char const*)> f{
            "?SetYieldFromAppeal@Improvement@Definition@GameCore@@QEAAXPEBD@Z", 0x7dc430 };
        f(this, a0);
    }
};

}  // namespace GameCore::Definition
