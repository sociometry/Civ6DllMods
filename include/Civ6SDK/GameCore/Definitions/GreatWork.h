#pragma once
// ============================================================================
// Civ6SDK/GameCore/Definitions/GreatWork.h
//
// GameCore::Definition::GreatWork —— 伟作定义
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

class GreatWork {
public:
    // 0x7D9A20  SetImage(char const *)
    void SetImage(char const* a0) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Definition::GreatWork*, char const*)> f{
            "?SetImage@GreatWork@Definition@GameCore@@QEAAXPEBD@Z", 0x7d9a20 };
        f(this, a0);
    }

    // 0x7DABA0  SetGreatPersonIndividualType(char const *)
    void SetGreatPersonIndividualType(char const* a0) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Definition::GreatWork*, char const*)> f{
            "?SetGreatPersonIndividualType@GreatWork@Definition@GameCore@@QEAAXPEBD@Z", 0x7daba0 };
        f(this, a0);
    }

    // 0x7DACB0  SetEraType(char const *)
    void SetEraType(char const* a0) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Definition::GreatWork*, char const*)> f{
            "?SetEraType@GreatWork@Definition@GameCore@@QEAAXPEBD@Z", 0x7dacb0 };
        f(this, a0);
    }
};

}  // namespace Definition
}  // namespace GameCore
