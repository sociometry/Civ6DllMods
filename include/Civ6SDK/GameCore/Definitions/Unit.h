#pragma once
// ============================================================================
// Civ6SDK/GameCore/Definitions/Unit.h
//
// GameCore::Definition::Unit —— 单位定义（UNITS 表）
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

class Unit {
public:
    // 0x7D9C50  SetAdvisorType(char const *)
    void SetAdvisorType(char const* a0) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Definition::Unit*, char const*)> f{
            "?SetAdvisorType@Unit@Definition@GameCore@@QEAAXPEBD@Z", 0x7d9c50 };
        f(this, a0);
    }

    // 0x7DA200  SetDomain(char const *)
    void SetDomain(char const* a0) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Definition::Unit*, char const*)> f{
            "?SetDomain@Unit@Definition@GameCore@@QEAAXPEBD@Z", 0x7da200 };
        f(this, a0);
    }

    // 0x7DA7A0  SetObsoleteCivic(char const *)
    void SetObsoleteCivic(char const* a0) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Definition::Unit*, char const*)> f{
            "?SetObsoleteCivic@Unit@Definition@GameCore@@QEAAXPEBD@Z", 0x7da7a0 };
        f(this, a0);
    }

    // 0x7DB110  SetMandatoryObsoleteTech(char const *)
    void SetMandatoryObsoleteTech(char const* a0) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Definition::Unit*, char const*)> f{
            "?SetMandatoryObsoleteTech@Unit@Definition@GameCore@@QEAAXPEBD@Z", 0x7db110 };
        f(this, a0);
    }

    // 0x7DB1A0  SetPrereqTech(char const *)
    void SetPrereqTech(char const* a0) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Definition::Unit*, char const*)> f{
            "?SetPrereqTech@Unit@Definition@GameCore@@QEAAXPEBD@Z", 0x7db1a0 };
        f(this, a0);
    }

    // 0x7DB350  SetPromotionClass(char const *)
    void SetPromotionClass(char const* a0) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Definition::Unit*, char const*)> f{
            "?SetPromotionClass@Unit@Definition@GameCore@@QEAAXPEBD@Z", 0x7db350 };
        f(this, a0);
    }

    // 0x7DB4A0  SetPseudoYieldType(char const *)
    void SetPseudoYieldType(char const* a0) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Definition::Unit*, char const*)> f{
            "?SetPseudoYieldType@Unit@Definition@GameCore@@QEAAXPEBD@Z", 0x7db4a0 };
        f(this, a0);
    }

    // 0x7DB5E0  SetPurchaseYield(char const *)
    void SetPurchaseYield(char const* a0) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Definition::Unit*, char const*)> f{
            "?SetPurchaseYield@Unit@Definition@GameCore@@QEAAXPEBD@Z", 0x7db5e0 };
        f(this, a0);
    }

    // 0x7DBCA0  SetStrategicResource(char const *)
    void SetStrategicResource(char const* a0) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Definition::Unit*, char const*)> f{
            "?SetStrategicResource@Unit@Definition@GameCore@@QEAAXPEBD@Z", 0x7dbca0 };
        f(this, a0);
    }

    // 0x7DBF00  SetPrereqDistrict(char const *)
    void SetPrereqDistrict(char const* a0) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Definition::Unit*, char const*)> f{
            "?SetPrereqDistrict@Unit@Definition@GameCore@@QEAAXPEBD@Z", 0x7dbf00 };
        f(this, a0);
    }

    // 0x7DBF90  SetLeaderType(char const *)
    void SetLeaderType(char const* a0) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Definition::Unit*, char const*)> f{
            "?SetLeaderType@Unit@Definition@GameCore@@QEAAXPEBD@Z", 0x7dbf90 };
        f(this, a0);
    }

    // 0x7DC020  SetTraitType(char const *)
    void SetTraitType(char const* a0) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Definition::Unit*, char const*)> f{
            "?SetTraitType@Unit@Definition@GameCore@@QEAAXPEBD@Z", 0x7dc020 };
        f(this, a0);
    }

    // 0x7DC310  SetUnitType(char const *)
    void SetUnitType(char const* a0) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Definition::Unit*, char const*)> f{
            "?SetUnitType@Unit@Definition@GameCore@@QEAAXPEBD@Z", 0x7dc310 };
        f(this, a0);
    }
};

}  // namespace Definition
}  // namespace GameCore
