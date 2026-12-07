#pragma once
// ============================================================================
// Civ6SDK/GameCore/Definitions/Boost.h
//
// GameCore::Definition::Boost —— 尤里卡/鼓舞定义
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

class Boost {
public:
    // 0x7DBAC0  SetResourceType(char const *)
    void SetResourceType(char const* a0) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Definition::Boost*, char const*)> f{
            "?SetResourceType@Boost@Definition@GameCore@@QEAAXPEBD@Z", 0x7dbac0 };
        f(this, a0);
    }

    // 0x7DBDD0  SetTechnologyType(char const *)
    void SetTechnologyType(char const* a0) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Definition::Boost*, char const*)> f{
            "?SetTechnologyType@Boost@Definition@GameCore@@QEAAXPEBD@Z", 0x7dbdd0 };
        f(this, a0);
    }

    // 0x7DC1F0  SetUnit1Type(char const *)
    void SetUnit1Type(char const* a0) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Definition::Boost*, char const*)> f{
            "?SetUnit1Type@Boost@Definition@GameCore@@QEAAXPEBD@Z", 0x7dc1f0 };
        f(this, a0);
    }
};

}  // namespace Definition
}  // namespace GameCore
