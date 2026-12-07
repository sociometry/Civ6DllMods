#pragma once
// ============================================================================
// Civ6SDK/GameCore/Definitions/District.h
//
// GameCore::Definition::District —— 区域定义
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

class District {
public:
    // 0x7D9CE0  SetPlunderType(char const *)
    void SetPlunderType(char const* a0) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Definition::District*, char const*)> f{
            "?SetPlunderType@District@Definition@GameCore@@QEAAXPEBD@Z", 0x7d9ce0 };
        f(this, a0);
    }

    // 0x7DAA90  SetDescription(char const *)
    void SetDescription(char const* a0) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Definition::District*, char const*)> f{
            "?SetDescription@District@Definition@GameCore@@QEAAXPEBD@Z", 0x7daa90 };
        f(this, a0);
    }

    // 0x7DAC20  SetPrereqCivic(char const *)
    void SetPrereqCivic(char const* a0) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Definition::District*, char const*)> f{
            "?SetPrereqCivic@District@Definition@GameCore@@QEAAXPEBD@Z", 0x7dac20 };
        f(this, a0);
    }
};

}  // namespace Definition
}  // namespace GameCore
