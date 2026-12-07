#pragma once
// ============================================================================
// Civ6SDK/GameCore/Definitions/Building.h
//
// GameCore::Definition::Building —— 建筑定义（BUILDINGS 表）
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

class Building {
public:
    // 0x7D9560  SetAdjacentDistrict(char const *)
    void SetAdjacentDistrict(char const* a0) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Definition::Building*, char const*)> f{
            "?SetAdjacentDistrict@Building@Definition@GameCore@@QEAAXPEBD@Z", 0x7d9560 };
        f(this, a0);
    }

    // 0x7D9170  SetCityAdjacentTerrain(char const *)
    void SetCityAdjacentTerrain(char const* a0) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Definition::Building*, char const*)> f{
            "?SetCityAdjacentTerrain@Building@Definition@GameCore@@QEAAXPEBD@Z", 0x7d9170 };
        f(this, a0);
    }

    // 0x7DAD30  SetQuoteAudio(char const *)
    void SetQuoteAudio(char const* a0) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Definition::Building*, char const*)> f{
            "?SetQuoteAudio@Building@Definition@GameCore@@QEAAXPEBD@Z", 0x7dad30 };
        f(this, a0);
    }

    // 0x7DB530  SetPurchaseYield(char const *)
    void SetPurchaseYield(char const* a0) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Definition::Building*, char const*)> f{
            "?SetPurchaseYield@Building@Definition@GameCore@@QEAAXPEBD@Z", 0x7db530 };
        f(this, a0);
    }

    // 0x7DB690  SetQuote(char const *)
    void SetQuote(char const* a0) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Definition::Building*, char const*)> f{
            "?SetQuote@Building@Definition@GameCore@@QEAAXPEBD@Z", 0x7db690 };
        f(this, a0);
    }
};

}  // namespace Definition
}  // namespace GameCore
