#pragma once
// ============================================================================
// Civ6SDK/GameCore/Definitions/Resolution.h
//
// GameCore::Definition::Resolution —— 世界议会决议定义
//
// 定义对象是 SQL 数据表的运行时视图（一张 SQL 表 = 一个 Definition 类）。
// 纯数据 + 少量派生查询，没有生命周期管理 —— 对象归引擎所有。
//
// 签名来自 GameCore_XP2_FinalRelease.map，用 tools/rva_to_symbol.exe
// 确认在 Loader 符号库中存在。只收两者都有的。
// ============================================================================

#include "Civ6SDK/GameCore/Entities/Common.h"

namespace GameCore {
namespace Definition {

class Resolution {
public:
    // 0x7D8E10  SetAITargetChooser(char const *)
    void SetAITargetChooser(char const* a0) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Definition::Resolution*, char const*)> f{
            "?SetAITargetChooser@Resolution@Definition@GameCore@@QEAAXPEBD@Z", 0x7d8e10 };
        f(this, a0);
    }

    // 0x7DA270  SetEarliestEra(char const *)
    void SetEarliestEra(char const* a0) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Definition::Resolution*, char const*)> f{
            "?SetEarliestEra@Resolution@Definition@GameCore@@QEAAXPEBD@Z", 0x7da270 };
        f(this, a0);
    }

    // 0x7DA9E0  SetLatestEra(char const *)
    void SetLatestEra(char const* a0) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Definition::Resolution*, char const*)> f{
            "?SetLatestEra@Resolution@Definition@GameCore@@QEAAXPEBD@Z", 0x7da9e0 };
        f(this, a0);
    }
};

}  // namespace Definition
}  // namespace GameCore
