#pragma once
// ============================================================================
// Civ6SDK/GameCore/Effects/Services/DatabaseUtility.h
//
// GameEffects::DatabaseUtility —— SQL 查询辅助（modifier / requirement 的原始 SQL 文本）
//
// 签名来自 GameCore_XP2_FinalRelease.map，用 tools/rva_to_symbol.exe
// 逐个确认在 Loader 符号库中存在。只收两者都有的。
//
// 注释里的 0xXXXXXX 是当前版本 RVA（symdb 结果），换版本会变，
// 只作排查参照；实际调用走符号名。
// ============================================================================

#include "Civ6SDK/GameCore/Entities/Common.h"

namespace GameEffects {

class DatabaseUtility {
public:
    // 0x950870  [static]  GetAllianceModifiersSingleLevelSql(void)
    static char const* GetAllianceModifiersSingleLevelSql() {
        static Civ6SDK::GameCoreFunction<char const*(__fastcall*)()> f{
            "?GetAllianceModifiersSingleLevelSql@DatabaseUtility@GameEffects@@SAPEBDXZ", 0x9508a0 };
        return f();
    }

    // 0x950880  [static]  GetAllianceModifiersSql(void)
    static char const* GetAllianceModifiersSql() {
        static Civ6SDK::GameCoreFunction<char const*(__fastcall*)()> f{
            "?GetAllianceModifiersSql@DatabaseUtility@GameEffects@@SAPEBDXZ", 0x9508b0 };
        return f();
    }

    // 0x9508F0  [static]  GetBeliefModifiersSql(void)
    static char const* GetBeliefModifiersSql() {
        static Civ6SDK::GameCoreFunction<char const*(__fastcall*)()> f{
            "?GetBeliefModifiersSql@DatabaseUtility@GameEffects@@SAPEBDXZ", 0x950920 };
        return f();
    }

    // 0x950A00  [static]  GetBuildingModifiersSql(void)
    static char const* GetBuildingModifiersSql() {
        static Civ6SDK::GameCoreFunction<char const*(__fastcall*)()> f{
            "?GetBuildingModifiersSql@DatabaseUtility@GameEffects@@SAPEBDXZ", 0x8f4a60 };
        return f();
    }

    // 0x950D80  [static]  GetCivicModifiersSql(void)
    static char const* GetCivicModifiersSql() {
        static Civ6SDK::GameCoreFunction<char const*(__fastcall*)()> f{
            "?GetCivicModifiersSql@DatabaseUtility@GameEffects@@SAPEBDXZ", 0x8f5250 };
        return f();
    }

    // 0x950E80  [static]  GetCommemorationModifiersSql(void)
    static char const* GetCommemorationModifiersSql() {
        static Civ6SDK::GameCoreFunction<char const*(__fastcall*)()> f{
            "?GetCommemorationModifiersSql@DatabaseUtility@GameEffects@@SAPEBDXZ", 0x8f5330 };
        return f();
    }

    // 0x950E90  [static]  GetCongressResolutionModifiersSql(void)
    static char const* GetCongressResolutionModifiersSql() {
        static Civ6SDK::GameCoreFunction<char const*(__fastcall*)()> f{
            "?GetCongressResolutionModifiersSql@DatabaseUtility@GameEffects@@SAPEBDXZ", 0x8f5340 };
        return f();
    }

    // 0x950F50  [static]  GetDistrictModifiersSql(void)
    static char const* GetDistrictModifiersSql() {
        static Civ6SDK::GameCoreFunction<char const*(__fastcall*)()> f{
            "?GetDistrictModifiersSql@DatabaseUtility@GameEffects@@SAPEBDXZ", 0x8f5750 };
        return f();
    }

    // 0x951560  [static]  GetGoodyHutSql(void)
    static char const* GetGoodyHutSql() {
        static Civ6SDK::GameCoreFunction<char const*(__fastcall*)()> f{
            "?GetGoodyHutSql@DatabaseUtility@GameEffects@@SAPEBDXZ", 0x951590 };
        return f();
    }

    // 0x951570  [static]  GetGovernmentModifiersSql(void)
    static char const* GetGovernmentModifiersSql() {
        static Civ6SDK::GameCoreFunction<char const*(__fastcall*)()> f{
            "?GetGovernmentModifiersSql@DatabaseUtility@GameEffects@@SAPEBDXZ", 0x8f5760 };
        return f();
    }

    // 0x9515A0  [static]  GetGovernorModifiersSql(void)
    static char const* GetGovernorModifiersSql() {
        static Civ6SDK::GameCoreFunction<char const*(__fastcall*)()> f{
            "?GetGovernorModifiersSql@DatabaseUtility@GameEffects@@SAPEBDXZ", 0x8f5770 };
        return f();
    }

    // 0x9515B0  [static]  GetGovernorPromotionsModifiersSql(void)
    static char const* GetGovernorPromotionsModifiersSql() {
        static Civ6SDK::GameCoreFunction<char const*(__fastcall*)()> f{
            "?GetGovernorPromotionsModifiersSql@DatabaseUtility@GameEffects@@SAPEBDXZ", 0x8f6000 };
        return f();
    }

    // 0x951630  [static]  GetGreatPersonIndividualActionModifiersSql(void)
    static char const* GetGreatPersonIndividualActionModifiersSql() {
        static Civ6SDK::GameCoreFunction<char const*(__fastcall*)()> f{
            "?GetGreatPersonIndividualActionModifiersSql@DatabaseUtility@GameEffects@@SAPEBDXZ", 0x951660 };
        return f();
    }

    // 0x951640  [static]  GetGreatPersonIndividualBirthModifiersSql(void)
    static char const* GetGreatPersonIndividualBirthModifiersSql() {
        static Civ6SDK::GameCoreFunction<char const*(__fastcall*)()> f{
            "?GetGreatPersonIndividualBirthModifiersSql@DatabaseUtility@GameEffects@@SAPEBDXZ", 0x951670 };
        return f();
    }

    // 0x951790  [static]  GetImprovementModifiersSql(void)
    static char const* GetImprovementModifiersSql() {
        static Civ6SDK::GameCoreFunction<char const*(__fastcall*)()> f{
            "?GetImprovementModifiersSql@DatabaseUtility@GameEffects@@SAPEBDXZ", 0x8f6010 };
        return f();
    }

    // 0x954510  [static]  GetPlayerTraitModifiersSql(void)
    static char const* GetPlayerTraitModifiersSql() {
        static Civ6SDK::GameCoreFunction<char const*(__fastcall*)()> f{
            "?GetPlayerTraitModifiersSql@DatabaseUtility@GameEffects@@SAPEBDXZ", 0x954550 };
        return f();
    }

    // 0x954CD0  [static]  GetPolicyModifiersSql(void)
    static char const* GetPolicyModifiersSql() {
        static Civ6SDK::GameCoreFunction<char const*(__fastcall*)()> f{
            "?GetPolicyModifiersSql@DatabaseUtility@GameEffects@@SAPEBDXZ", 0x954d10 };
        return f();
    }

    // 0x954EF0  [static]  GetProjectModifiersSql(void)
    static char const* GetProjectModifiersSql() {
        static Civ6SDK::GameCoreFunction<char const*(__fastcall*)()> f{
            "?GetProjectModifiersSql@DatabaseUtility@GameEffects@@SAPEBDXZ", 0x8f6050 };
        return f();
    }

    // 0x956F40  [static]  GetTechModifiersSql(void)
    static char const* GetTechModifiersSql() {
        static Civ6SDK::GameCoreFunction<char const*(__fastcall*)()> f{
            "?GetTechModifiersSql@DatabaseUtility@GameEffects@@SAPEBDXZ", 0x956f80 };
        return f();
    }

    // 0x95B1D0  [static]  GetUnitAbilityModifiersForUnitSql(void)
    static char const* GetUnitAbilityModifiersForUnitSql() {
        static Civ6SDK::GameCoreFunction<char const*(__fastcall*)()> f{
            "?GetUnitAbilityModifiersForUnitSql@DatabaseUtility@GameEffects@@SAPEBDXZ", 0x950a30 };
        return f();
    }

    // 0x95B1E0  [static]  GetUnitAbilityModifiersSql(void)
    static char const* GetUnitAbilityModifiersSql() {
        static Civ6SDK::GameCoreFunction<char const*(__fastcall*)()> f{
            "?GetUnitAbilityModifiersSql@DatabaseUtility@GameEffects@@SAPEBDXZ", 0x95b220 };
        return f();
    }

    // 0x95B1F0  [static]  GetUnitPromotionModifiersSql(void)
    static char const* GetUnitPromotionModifiersSql() {
        static Civ6SDK::GameCoreFunction<char const*(__fastcall*)()> f{
            "?GetUnitPromotionModifiersSql@DatabaseUtility@GameEffects@@SAPEBDXZ", 0x95b230 };
        return f();
    }
};

}  // namespace GameEffects
