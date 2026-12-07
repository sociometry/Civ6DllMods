#pragma once
// ============================================================================
// Civ6SDK/Entities/Rules/Combat.h
//
// GameCore::Rules::Combat::Instance —— 战斗规则（伤害计算、胜率）
//
// 签名来自 GameCore_XP2_FinalRelease.map，用 tools/rva_to_symbol.exe
// 逐个确认在 Loader 符号库中存在。只收两者都有的。
// 注释里的 0xXXXXXX 是当前版本 RVA（symdb），换版本会变，只作排查参照。
// ============================================================================

#include "Civ6SDK/GameCore/Entities/Common.h"

namespace GameCore::Rules::Combat {

class Instance {
public:
    // 0x3667F0  Instance const *)
    bool AreRivalUnits(GameCore::Unit::Instance const* a0, GameCore::Unit::Instance const* a1) {
        static Civ6SDK::GameCoreFunction<bool(__fastcall*)(GameCore::Rules::Combat::Instance*, GameCore::Unit::Instance const*, GameCore::Unit::Instance const*)> f{
            "?AreRivalUnits@Instance@Combat@Rules@GameCore@@QEAA_NPEBV1Unit@4@0@Z", 0x3660b0 };
        return f(this, a0, a1);
    }

    // 0x366860  ImprovementTypes, int)
    int CalculateAdditionalPlunder(GameCore::Unit::Instance const* a0, GameCore::ImprovementTypes a1, int a2) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(GameCore::Rules::Combat::Instance*, GameCore::Unit::Instance const*, GameCore::ImprovementTypes, int)> f{
            "?CalculateAdditionalPlunder@Instance@Combat@Rules@GameCore@@QEAAHPEBV1Unit@4@W4ImprovementTypes@4@H@Z", 0x366120 };
        return f(this, a0, a1, a2);
    }

    // 0x366AB0  CombatTypes, bool)
    int CalculateDamage(GameCore::District::Instance const* a0, Types::FixedPointT<8> a1, GameCore::Unit::Instance const* a2, Types::FixedPointT<8> a3, GameCore::CombatTypes a4, bool a5) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(GameCore::Rules::Combat::Instance*, GameCore::District::Instance const*, Types::FixedPointT<8>, GameCore::Unit::Instance const*, Types::FixedPointT<8>, GameCore::CombatTypes, bool)> f{
            "?CalculateDamage@Instance@Combat@Rules@GameCore@@QEAAHPEBV1District@4@V?$FixedPointT@$07@@PEBV1Unit@4@1W4CombatTypes@4@_N@Z", 0x366370 };
        return f(this, a0, a1, a2, a3, a4, a5);
    }

    // 0x366B80  CombatTypes, bool)
    int CalculateDamage(GameCore::Unit::Instance const* a0, Types::FixedPointT<8> a1, GameCore::District::Instance const* a2, Types::FixedPointT<8> a3, GameCore::DefenseTypes a4, GameCore::CombatTypes a5, bool a6) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(GameCore::Rules::Combat::Instance*, GameCore::Unit::Instance const*, Types::FixedPointT<8>, GameCore::District::Instance const*, Types::FixedPointT<8>, GameCore::DefenseTypes, GameCore::CombatTypes, bool)> f{
            "?CalculateDamage@Instance@Combat@Rules@GameCore@@QEAAHPEBV1Unit@4@V?$FixedPointT@$07@@PEBV1District@4@1W4DefenseTypes@4@W4CombatTypes@4@_N@Z", 0x366440 };
        return f(this, a0, a1, a2, a3, a4, a5, a6);
    }

    // 0x367320  DistrictTypes)
    int CalculatePlunder(GameCore::Unit::Instance const* a0, GameCore::DistrictTypes a1) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(GameCore::Rules::Combat::Instance*, GameCore::Unit::Instance const*, GameCore::DistrictTypes)> f{
            "?CalculatePlunder@Instance@Combat@Rules@GameCore@@QEAAHPEBV1Unit@4@W4DistrictTypes@4@@Z", 0x366be0 };
        return f(this, a0, a1);
    }

    // 0x367400  ImprovementTypes)
    int CalculatePlunder(GameCore::Unit::Instance const* a0, GameCore::ImprovementTypes a1) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(GameCore::Rules::Combat::Instance*, GameCore::Unit::Instance const*, GameCore::ImprovementTypes)> f{
            "?CalculatePlunder@Instance@Combat@Rules@GameCore@@QEAAHPEBV1Unit@4@W4ImprovementTypes@4@@Z", 0x366cc0 };
        return f(this, a0, a1);
    }

    // 0x366DA0  CalculateUnitVsUnitDamage(class FixedPointT<8>, class FixedPointT<8>, class FixedPointT<8>, clas
    int CalculateUnitVsUnitDamage(Types::FixedPointT<8> a0, Types::FixedPointT<8> a1, Types::FixedPointT<8> a2, Types::FixedPointT<8> a3, bool a4) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(GameCore::Rules::Combat::Instance*, Types::FixedPointT<8>, Types::FixedPointT<8>, Types::FixedPointT<8>, Types::FixedPointT<8>, bool)> f{
            "?CalculateUnitVsUnitDamage@Instance@Combat@Rules@GameCore@@QEAAHV?$FixedPointT@$07@@000_N@Z", 0x366da0 };
        return f(this, a0, a1, a2, a3, a4);
    }

    // 0x3677A0  DomainTypes, unsigned int)
    bool CanAttackDomain(GameCore::Unit::Instance const* a0, GameCore::DomainTypes a1, unsigned int a2) {
        static Civ6SDK::GameCoreFunction<bool(__fastcall*)(GameCore::Rules::Combat::Instance*, GameCore::Unit::Instance const*, GameCore::DomainTypes, unsigned int)> f{
            "?CanAttackDomain@Instance@Combat@Rules@GameCore@@QEAA_NPEBV1Unit@4@W4DomainTypes@4@I@Z", 0x367060 };
        return f(this, a0, a1, a2);
    }

    // 0x3677F0  CombatTypes)
    bool CanAttackPlayer(GameCore::PlayerTypes a0, GameCore::PlayerTypes a1, GameCore::CombatTypes a2) {
        static Civ6SDK::GameCoreFunction<bool(__fastcall*)(GameCore::Rules::Combat::Instance*, GameCore::PlayerTypes, GameCore::PlayerTypes, GameCore::CombatTypes)> f{
            "?CanAttackPlayer@Instance@Combat@Rules@GameCore@@QEAA_NW4PlayerTypes@4@0W4CombatTypes@4@@Z", 0x3670b0 };
        return f(this, a0, a1, a2);
    }

    // 0x3678B0  Instance const *)
    bool CanAttackPlot(GameCore::Unit::Instance const* a0, GameCore::Map::Plot::Instance const* a1) {
        static Civ6SDK::GameCoreFunction<bool(__fastcall*)(GameCore::Rules::Combat::Instance*, GameCore::Unit::Instance const*, GameCore::Map::Plot::Instance const*)> f{
            "?CanAttackPlot@Instance@Combat@Rules@GameCore@@QEAA_NPEBV1Unit@4@PEBV1Plot@Map@4@@Z", 0x367170 };
        return f(this, a0, a1);
    }

    // 0x367940  CombatTypes)
    bool CanAttackTarget(GameCore::District::Instance const* a0, GameCore::Unit::Instance const* a1, GameCore::CombatTypes a2) {
        static Civ6SDK::GameCoreFunction<bool(__fastcall*)(GameCore::Rules::Combat::Instance*, GameCore::District::Instance const*, GameCore::Unit::Instance const*, GameCore::CombatTypes)> f{
            "?CanAttackTarget@Instance@Combat@Rules@GameCore@@QEAA_NPEBV1District@4@PEBV1Unit@4@W4CombatTypes@4@@Z", 0x367200 };
        return f(this, a0, a1, a2);
    }

    // 0x3679E0  CombatTypes)
    bool CanAttackTarget(GameCore::Unit::Instance const* a0, GameCore::Unit::Instance const* a1, GameCore::CombatTypes a2) {
        static Civ6SDK::GameCoreFunction<bool(__fastcall*)(GameCore::Rules::Combat::Instance*, GameCore::Unit::Instance const*, GameCore::Unit::Instance const*, GameCore::CombatTypes)> f{
            "?CanAttackTarget@Instance@Combat@Rules@GameCore@@QEAA_NPEBV1Unit@4@0W4CombatTypes@4@@Z", 0x3672a0 };
        return f(this, a0, a1, a2);
    }

    // 0x367C40  CombatTypes)
    bool CanAttackTarget(GameCore::Unit::Instance const* a0, GameCore::District::Instance const* a1, GameCore::CombatTypes a2) {
        static Civ6SDK::GameCoreFunction<bool(__fastcall*)(GameCore::Rules::Combat::Instance*, GameCore::Unit::Instance const*, GameCore::District::Instance const*, GameCore::CombatTypes)> f{
            "?CanAttackTarget@Instance@Combat@Rules@GameCore@@QEAA_NPEBV1Unit@4@PEBV1District@4@W4CombatTypes@4@@Z", 0x367500 };
        return f(this, a0, a1, a2);
    }

    // 0x367D20  CombatTypes)
    bool CanAttackTarget(GameCore::PlayerTypes a0, GameCore::District::Instance const* a1, GameCore::CombatTypes a2) {
        static Civ6SDK::GameCoreFunction<bool(__fastcall*)(GameCore::Rules::Combat::Instance*, GameCore::PlayerTypes, GameCore::District::Instance const*, GameCore::CombatTypes)> f{
            "?CanAttackTarget@Instance@Combat@Rules@GameCore@@QEAA_NW4PlayerTypes@4@PEBV1District@4@W4CombatTypes@4@@Z", 0x3675e0 };
        return f(this, a0, a1, a2);
    }

    // 0x367D90  Instance const *)
    bool CanBypassOuterDefenses(GameCore::District::Instance const* a0, GameCore::Unit::Instance const* a1) {
        static Civ6SDK::GameCoreFunction<bool(__fastcall*)(GameCore::Rules::Combat::Instance*, GameCore::District::Instance const*, GameCore::Unit::Instance const*)> f{
            "?CanBypassOuterDefenses@Instance@Combat@Rules@GameCore@@QEAA_NPEBV1District@4@PEBV1Unit@4@@Z", 0x367650 };
        return f(this, a0, a1);
    }

    // 0x367E10  Instance const *)
    bool CanCapture(GameCore::Unit::Instance const* a0, GameCore::District::Instance const* a1) {
        static Civ6SDK::GameCoreFunction<bool(__fastcall*)(GameCore::Rules::Combat::Instance*, GameCore::Unit::Instance const*, GameCore::District::Instance const*)> f{
            "?CanCapture@Instance@Combat@Rules@GameCore@@QEAA_NPEBV1Unit@4@PEBV1District@4@@Z", 0x3676d0 };
        return f(this, a0, a1);
    }

    // 0x367FD0  CombatTypes)
    bool CanFightWhileEmbarked(GameCore::Unit::Instance const* a0, GameCore::CombatTypes a1) {
        static Civ6SDK::GameCoreFunction<bool(__fastcall*)(GameCore::Rules::Combat::Instance*, GameCore::Unit::Instance const*, GameCore::CombatTypes)> f{
            "?CanFightWhileEmbarked@Instance@Combat@Rules@GameCore@@QEAA_NPEBV1Unit@4@W4CombatTypes@4@@Z", 0x367890 };
        return f(this, a0, a1);
    }

    // 0x368030  Instance const *)
    bool CanMeleeAttackOuterDefenses(GameCore::District::Instance const* a0, GameCore::Unit::Instance const* a1) {
        static Civ6SDK::GameCoreFunction<bool(__fastcall*)(GameCore::Rules::Combat::Instance*, GameCore::District::Instance const*, GameCore::Unit::Instance const*)> f{
            "?CanMeleeAttackOuterDefenses@Instance@Combat@Rules@GameCore@@QEAA_NPEBV1District@4@PEBV1Unit@4@@Z", 0x3678f0 };
        return f(this, a0, a1);
    }

    // 0x3680B0  Instance const *)
    bool CanPillage(GameCore::Unit::Instance const* a0) {
        static Civ6SDK::GameCoreFunction<bool(__fastcall*)(GameCore::Rules::Combat::Instance*, GameCore::Unit::Instance const*)> f{
            "?CanPillage@Instance@Combat@Rules@GameCore@@QEAA_NPEBV1Unit@4@@Z", 0x367970 };
        return f(this, a0);
    }

    // 0x368160  Instance const *)
    bool CanWMDStrikePlot(GameCore::PlayerTypes a0, GameCore::WMDTypes a1, GameCore::Map::Plot::Instance const* a2) {
        static Civ6SDK::GameCoreFunction<bool(__fastcall*)(GameCore::Rules::Combat::Instance*, GameCore::PlayerTypes, GameCore::WMDTypes, GameCore::Map::Plot::Instance const*)> f{
            "?CanWMDStrikePlot@Instance@Combat@Rules@GameCore@@QEAA_NW4PlayerTypes@4@W4WMDTypes@4@PEBV1Plot@Map@4@@Z", 0x367a20 };
        return f(this, a0, a1, a2);
    }

    // 0x36A610  Instance *)
    int GetCaptureChance(GameCore::Unit::Instance* a0, GameCore::Unit::Instance* a1) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(GameCore::Rules::Combat::Instance*, GameCore::Unit::Instance*, GameCore::Unit::Instance*)> f{
            "?GetCaptureChance@Instance@Combat@Rules@GameCore@@QEAAHPEAV1Unit@4@0@Z", 0x369ed0 };
        return f(this, a0, a1);
    }

    // 0x36BF00  GetID(void) const
    unsigned int GetID() const {
        static Civ6SDK::GameCoreFunction<unsigned int(__fastcall*)(const GameCore::Rules::Combat::Instance*)> f{
            "?GetID@Instance@Combat@Rules@GameCore@@UEBAIXZ", 0x36bf00 };
        return f(this);
    }

    // 0x36CD30  Instance const *)
    int GetReligiousTerrainBonus(GameCore::Map::Plot::Instance const* a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(GameCore::Rules::Combat::Instance*, GameCore::Map::Plot::Instance const*)> f{
            "?GetReligiousTerrainBonus@Instance@Combat@Rules@GameCore@@QEAAHPEBV1Plot@Map@4@@Z", 0x36c5f0 };
        return f(this, a0);
    }

    // 0x36E140  Instance const *)
    bool IsBetterAntiAirThan(GameCore::Unit::Instance const* a0, GameCore::Unit::Instance const* a1, GameCore::Unit::Instance const* a2) {
        static Civ6SDK::GameCoreFunction<bool(__fastcall*)(GameCore::Rules::Combat::Instance*, GameCore::Unit::Instance const*, GameCore::Unit::Instance const*, GameCore::Unit::Instance const*)> f{
            "?IsBetterAntiAirThan@Instance@Combat@Rules@GameCore@@QEAA_NPEBV1Unit@4@00@Z", 0x36da00 };
        return f(this, a0, a1, a2);
    }

    // 0x36E240  Instance const *)
    bool IsBetterAntiAirThan(GameCore::Unit::Instance const* a0, GameCore::Unit::Instance const* a1, GameCore::District::Instance const* a2) {
        static Civ6SDK::GameCoreFunction<bool(__fastcall*)(GameCore::Rules::Combat::Instance*, GameCore::Unit::Instance const*, GameCore::Unit::Instance const*, GameCore::District::Instance const*)> f{
            "?IsBetterAntiAirThan@Instance@Combat@Rules@GameCore@@QEAA_NPEBV1Unit@4@0PEBV1District@4@@Z", 0x36db00 };
        return f(this, a0, a1, a2);
    }

    // 0x36E340  Instance const *)
    bool IsBetterDefenderThan(GameCore::Unit::Instance const* a0, GameCore::Unit::Instance const* a1, GameCore::Unit::Instance const* a2) {
        static Civ6SDK::GameCoreFunction<bool(__fastcall*)(GameCore::Rules::Combat::Instance*, GameCore::Unit::Instance const*, GameCore::Unit::Instance const*, GameCore::Unit::Instance const*)> f{
            "?IsBetterDefenderThan@Instance@Combat@Rules@GameCore@@QEAA_NPEBV1Unit@4@00@Z", 0x36dc00 };
        return f(this, a0, a1, a2);
    }

    // 0x36E390  Instance const *)
    bool IsBetterInterceptorThan(GameCore::Unit::Instance const* a0, GameCore::Unit::Instance const* a1, GameCore::Unit::Instance const* a2) {
        static Civ6SDK::GameCoreFunction<bool(__fastcall*)(GameCore::Rules::Combat::Instance*, GameCore::Unit::Instance const*, GameCore::Unit::Instance const*, GameCore::Unit::Instance const*)> f{
            "?IsBetterInterceptorThan@Instance@Combat@Rules@GameCore@@QEAA_NPEBV1Unit@4@00@Z", 0x36dc50 };
        return f(this, a0, a1, a2);
    }

    // 0x36DDB0  IsFinalKindOf(unsigned int) const
    bool IsFinalKindOf(unsigned int a0) const {
        static Civ6SDK::GameCoreFunction<bool(__fastcall*)(const GameCore::Rules::Combat::Instance*, unsigned int)> f{
            "?IsFinalKindOf@Instance@Combat@Rules@GameCore@@UEBA_NI@Z", 0x36ddb0 };
        return f(this, a0);
    }

    // 0x36DDC0  IsKindOf(unsigned int) const
    bool IsKindOf(unsigned int a0) const {
        static Civ6SDK::GameCoreFunction<bool(__fastcall*)(const GameCore::Rules::Combat::Instance*, unsigned int)> f{
            "?IsKindOf@Instance@Combat@Rules@GameCore@@UEBA_NI@Z", 0x36ddc0 };
        return f(this, a0);
    }

    // 0x36E520  UnitPromotionTypes)
    bool IsPromotionOfValidClass(GameCore::UnitTypes a0, GameCore::UnitPromotionTypes a1) {
        static Civ6SDK::GameCoreFunction<bool(__fastcall*)(GameCore::Rules::Combat::Instance*, GameCore::UnitTypes, GameCore::UnitPromotionTypes)> f{
            "?IsPromotionOfValidClass@Instance@Combat@Rules@GameCore@@QEAA_NW4UnitTypes@4@W4UnitPromotionTypes@4@@Z", 0x36dde0 };
        return f(this, a0, a1);
    }

    // 0x36E060  Uninitialize(void)
    void Uninitialize() {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Rules::Combat::Instance*)> f{
            "?Uninitialize@Instance@Combat@Rules@GameCore@@UEAAXXZ", 0x36e060 };
        f(this);
    }
};

}  // namespace GameCore::Rules::Combat
