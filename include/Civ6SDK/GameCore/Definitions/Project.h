#pragma once
// ============================================================================
// Civ6SDK/GameCore/Definitions/Project.h
//
// GameCore::Definition::Project —— 项目定义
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

class Project {
public:
    // 0x7DB2C0  SetPrereqResource(char const *)
    void SetPrereqResource(char const* a0) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Definition::Project*, char const*)> f{
            "?SetPrereqResource@Project@Definition@GameCore@@QEAAXPEBD@Z", 0x7db2c0 };
        f(this, a0);
    }
};

}  // namespace Definition
}  // namespace GameCore
