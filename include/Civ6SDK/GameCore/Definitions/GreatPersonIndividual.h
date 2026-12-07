#pragma once
// ============================================================================
// Civ6SDK/GameCore/Definitions/GreatPersonIndividual.h
//
// GameCore::Definition::GreatPersonIndividual —— 伟人个体定义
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

class GreatPersonIndividual {
public:
    // 0x7D8EB0  SetActionEffectTextOverride(char const *)
    void SetActionEffectTextOverride(char const* a0) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Definition::GreatPersonIndividual*, char const*)> f{
            "?SetActionEffectTextOverride@GreatPersonIndividual@Definition@GameCore@@QEAAXPEBD@Z", 0x7d8eb0 };
        f(this, a0);
    }

    // 0x7D8F60  SetActionNameTextOverride(char const *)
    void SetActionNameTextOverride(char const* a0) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Definition::GreatPersonIndividual*, char const*)> f{
            "?SetActionNameTextOverride@GreatPersonIndividual@Definition@GameCore@@QEAAXPEBD@Z", 0x7d8f60 };
        f(this, a0);
    }

    // 0x7D9010  SetActionRequiresCityGreatWorkObjectType(char const *)
    void SetActionRequiresCityGreatWorkObjectType(char const* a0) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Definition::GreatPersonIndividual*, char const*)> f{
            "?SetActionRequiresCityGreatWorkObjectType@GreatPersonIndividual@Definition@GameCore@@QEAAXPEBD@Z", 0x7d9010 };
        f(this, a0);
    }

    // 0x7D90C0  SetActionRequiresCompletedDistrictType(char const *)
    void SetActionRequiresCompletedDistrictType(char const* a0) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Definition::GreatPersonIndividual*, char const*)> f{
            "?SetActionRequiresCompletedDistrictType@GreatPersonIndividual@Definition@GameCore@@QEAAXPEBD@Z", 0x7d90c0 };
        f(this, a0);
    }

    // 0x7D9220  SetActionRequiresMissingBuildingType(char const *)
    void SetActionRequiresMissingBuildingType(char const* a0) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Definition::GreatPersonIndividual*, char const*)> f{
            "?SetActionRequiresMissingBuildingType@GreatPersonIndividual@Definition@GameCore@@QEAAXPEBD@Z", 0x7d9220 };
        f(this, a0);
    }

    // 0x7D9360  SetActionRequiresOnOrAdjacentFeatureType(char const *)
    void SetActionRequiresOnOrAdjacentFeatureType(char const* a0) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Definition::GreatPersonIndividual*, char const*)> f{
            "?SetActionRequiresOnOrAdjacentFeatureType@GreatPersonIndividual@Definition@GameCore@@QEAAXPEBD@Z", 0x7d9360 };
        f(this, a0);
    }

    // 0x7D9410  SetActionRequiresUnitMilitaryFormation(char const *)
    void SetActionRequiresUnitMilitaryFormation(char const* a0) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Definition::GreatPersonIndividual*, char const*)> f{
            "?SetActionRequiresUnitMilitaryFormation@GreatPersonIndividual@Definition@GameCore@@QEAAXPEBD@Z", 0x7d9410 };
        f(this, a0);
    }

    // 0x7D9740  SetBirthEffectTextOverride(char const *)
    void SetBirthEffectTextOverride(char const* a0) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Definition::GreatPersonIndividual*, char const*)> f{
            "?SetBirthEffectTextOverride@GreatPersonIndividual@Definition@GameCore@@QEAAXPEBD@Z", 0x7d9740 };
        f(this, a0);
    }

    // 0x7D97F0  SetBirthNameTextOverride(char const *)
    void SetBirthNameTextOverride(char const* a0) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Definition::GreatPersonIndividual*, char const*)> f{
            "?SetBirthNameTextOverride@GreatPersonIndividual@Definition@GameCore@@QEAAXPEBD@Z", 0x7d97f0 };
        f(this, a0);
    }

    // 0x7DA560  SetGreatPersonIndividualType(char const *)
    void SetGreatPersonIndividualType(char const* a0) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Definition::GreatPersonIndividual*, char const*)> f{
            "?SetGreatPersonIndividualType@GreatPersonIndividual@Definition@GameCore@@QEAAXPEBD@Z", 0x7da560 };
        f(this, a0);
    }

    // 0x7DADC0  SetActionRequiresNearbyUnitWithTagA(char const *)
    void SetActionRequiresNearbyUnitWithTagA(char const* a0) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Definition::GreatPersonIndividual*, char const*)> f{
            "?SetActionRequiresNearbyUnitWithTagA@GreatPersonIndividual@Definition@GameCore@@QEAAXPEBD@Z", 0x7dadc0 };
        f(this, a0);
    }
};

}  // namespace Definition
}  // namespace GameCore
