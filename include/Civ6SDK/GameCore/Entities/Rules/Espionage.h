#pragma once
// ============================================================================
// Civ6SDK/Entities/Rules/Espionage.h
//
// GameCore::Rules::Espionage::Instance —— 间谍系统（任务/情报/暴露度）
//
// 签名来自 GameCore_XP2_FinalRelease.map，用 tools/rva_to_symbol.exe
// 确认在 Loader 符号库中存在。只收两者都有的。
// 注释里的 0xXXXXXX 是当前版本 RVA（symdb），换版本会变，只作排查参照。
// ============================================================================

#include "Civ6SDK/GameCore/Entities/Common.h"

namespace GameCore::Rules::Espionage {

class Instance {
public:
    // 0x371800  Instance *)
    void AbortMission(GameCore::UnitOperationTypes a0, GameCore::Unit::Instance* a1) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Rules::Espionage::Instance*, GameCore::UnitOperationTypes, GameCore::Unit::Instance*)> f{
            "?AbortMission@Instance@Espionage@Rules@GameCore@@QEAAXW4UnitOperationTypes@4@PEAV1Unit@4@@Z", 0x3710c0 };
        f(this, a0, a1);
    }

    // 0x371B10  Instance *)
    bool ArePoliceInPosition(GameCore::Unit::Instance* a0) {
        static Civ6SDK::GameCoreFunction<bool(__fastcall*)(GameCore::Rules::Espionage::Instance*, GameCore::Unit::Instance*)> f{
            "?ArePoliceInPosition@Instance@Espionage@Rules@GameCore@@QEAA_NPEAV1Unit@4@@Z", 0x3713d0 };
        return f(this, a0);
    }

    // 0x371D70  Instance *)
    void AwardLoot(GameCore::Unit::Instance* a0) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Rules::Espionage::Instance*, GameCore::Unit::Instance*)> f{
            "?AwardLoot@Instance@Espionage@Rules@GameCore@@QEAAXPEAV1Unit@4@@Z", 0x371630 };
        f(this, a0);
    }

    // 0x371FA0  String)
    std::string BuildOperationConfirmationText(GameCore::UnitOperationTypes a0, GameCore::Unit::Instance* a1, std::string a2) {
        static Civ6SDK::GameCoreFunction<std::string(__fastcall*)(GameCore::Rules::Espionage::Instance*, GameCore::UnitOperationTypes, GameCore::Unit::Instance*, std::string)> f{
            "?BuildOperationConfirmationText@Instance@Espionage@Rules@GameCore@@QEAA?AVString@Localization@@W4UnitOperationTypes@4@PEAV1Unit@4@V56@@Z", 0x371860 };
        return f(this, a0, a1, a2);
    }

    // 0x3726E0  Instance *)
    void CaptureSpy(GameCore::UnitOperationTypes a0, GameCore::Unit::Instance* a1, GameCore::Unit::Instance* a2) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Rules::Espionage::Instance*, GameCore::UnitOperationTypes, GameCore::Unit::Instance*, GameCore::Unit::Instance*)> f{
            "?CaptureSpy@Instance@Espionage@Rules@GameCore@@QEAAXW4UnitOperationTypes@4@PEAV1Unit@4@1@Z", 0x371fa0 };
        f(this, a0, a1, a2);
    }

    // 0x372B40  Instance *, bool)
    int ComputeEscapeNeededDieRoll(GameCore::Unit::Instance* a0, GameCore::Unit::Instance* a1, bool a2) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(GameCore::Rules::Espionage::Instance*, GameCore::Unit::Instance*, GameCore::Unit::Instance*, bool)> f{
            "?ComputeEscapeNeededDieRoll@Instance@Espionage@Rules@GameCore@@IEAAHPEAV1Unit@4@0_N@Z", 0x372400 };
        return f(this, a0, a1, a2);
    }

    // 0x3734C0  Instance const *)
    void DisplaceSpiesOnCityCapture(GameCore::City::Instance const* a0) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Rules::Espionage::Instance*, GameCore::City::Instance const*)> f{
            "?DisplaceSpiesOnCityCapture@Instance@Espionage@Rules@GameCore@@QEAAXPEBV1City@4@@Z", 0x372d80 };
        f(this, a0);
    }

    // 0x373E70  Instance const *)
    int GetEstablishInCityTime(GameCore::Unit::Instance const* a0, GameCore::City::Instance const* a1) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(GameCore::Rules::Espionage::Instance*, GameCore::Unit::Instance const*, GameCore::City::Instance const*)> f{
            "?GetEstablishInCityTime@Instance@Espionage@Rules@GameCore@@QEAAHPEBV1Unit@4@PEBV1City@4@@Z", 0x373730 };
        return f(this, a0, a1);
    }

    // 0x3737C0  GetID(void) const
    unsigned int GetID() const {
        static Civ6SDK::GameCoreFunction<unsigned int(__fastcall*)(const GameCore::Rules::Espionage::Instance*)> f{
            "?GetID@Instance@Espionage@Rules@GameCore@@UEBAIXZ", 0x3737c0 };
        return f(this);
    }

    // 0x3737D0  GetNumRollsForResult(int, int)
    int GetNumRollsForResult(int a0, int a1) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(GameCore::Rules::Espionage::Instance*, int, int)> f{
            "?GetNumRollsForResult@Instance@Espionage@Rules@GameCore@@IEAAHHH@Z", 0x3737d0 };
        return f(this, a0, a1);
    }

    // 0x3742F0  Instance const *)
    int GetTimeToComplete(GameCore::UnitOperationTypes a0, GameCore::Unit::Instance const* a1) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(GameCore::Rules::Espionage::Instance*, GameCore::UnitOperationTypes, GameCore::Unit::Instance const*)> f{
            "?GetTimeToComplete@Instance@Espionage@Rules@GameCore@@QEAAHW4UnitOperationTypes@4@PEBV1Unit@4@@Z", 0x373bb0 };
        return f(this, a0, a1);
    }

    // 0x3743E0  Instance const *)
    int GetTravelTime(GameCore::Unit::Instance const* a0, GameCore::City::Instance const* a1) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(GameCore::Rules::Espionage::Instance*, GameCore::Unit::Instance const*, GameCore::City::Instance const*)> f{
            "?GetTravelTime@Instance@Espionage@Rules@GameCore@@QEAAHPEBV1Unit@4@PEBV1City@4@@Z", 0x373ca0 };
        return f(this, a0, a1);
    }

    // 0x3744A0  Instance const *)
    bool IsCityCenterContaminated(GameCore::City::Instance const* a0) {
        static Civ6SDK::GameCoreFunction<bool(__fastcall*)(GameCore::Rules::Espionage::Instance*, GameCore::City::Instance const*)> f{
            "?IsCityCenterContaminated@Instance@Espionage@Rules@GameCore@@QEAA_NPEBV1City@4@@Z", 0x373d60 };
        return f(this, a0);
    }

    // 0x373DB0  IsFinalKindOf(unsigned int) const
    bool IsFinalKindOf(unsigned int a0) const {
        static Civ6SDK::GameCoreFunction<bool(__fastcall*)(const GameCore::Rules::Espionage::Instance*, unsigned int)> f{
            "?IsFinalKindOf@Instance@Espionage@Rules@GameCore@@UEBA_NI@Z", 0x373db0 };
        return f(this, a0);
    }

    // 0x373dc0  IsKindOf(unsigned int) const
    bool IsKindOf(unsigned int a0) const {
        static Civ6SDK::GameCoreFunction<bool(__fastcall*)(const GameCore::Rules::Espionage::Instance*, unsigned int)> f{
            "?IsKindOf@Instance@Espionage@Rules@GameCore@@UEBA_NI@Z", 0x373dc0 };
        return f(this, a0);
    }

    // 0x374520  DistrictTypes)
    bool IsRequiredDistrictContaminated(GameCore::City::Instance const* a0, GameCore::DistrictTypes a1) {
        static Civ6SDK::GameCoreFunction<bool(__fastcall*)(GameCore::Rules::Espionage::Instance*, GameCore::City::Instance const*, GameCore::DistrictTypes)> f{
            "?IsRequiredDistrictContaminated@Instance@Espionage@Rules@GameCore@@QEAA_NPEBV1City@4@W4DistrictTypes@4@@Z", 0x373de0 };
        return f(this, a0, a1);
    }

    // 0x374580  UnitOperationTypes)
    void JumpToCityCenter(GameCore::Unit::Instance* a0, GameCore::UnitOperationTypes a1) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Rules::Espionage::Instance*, GameCore::Unit::Instance*, GameCore::UnitOperationTypes)> f{
            "?JumpToCityCenter@Instance@Espionage@Rules@GameCore@@QEAAXPEAV1Unit@4@W4UnitOperationTypes@4@@Z", 0x373e40 };
        f(this, a0, a1);
    }

    // 0x374640  DistrictTypes)
    void JumpToDistrict(GameCore::Unit::Instance* a0, GameCore::DistrictTypes a1) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Rules::Espionage::Instance*, GameCore::Unit::Instance*, GameCore::DistrictTypes)> f{
            "?JumpToDistrict@Instance@Espionage@Rules@GameCore@@QEAAXPEAV1Unit@4@W4DistrictTypes@4@@Z", 0x373f00 };
        f(this, a0, a1);
    }

    // 0x374720  Instance *)
    void KillSpy(GameCore::UnitOperationTypes a0, GameCore::Unit::Instance* a1, GameCore::Unit::Instance* a2) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Rules::Espionage::Instance*, GameCore::UnitOperationTypes, GameCore::Unit::Instance*, GameCore::Unit::Instance*)> f{
            "?KillSpy@Instance@Espionage@Rules@GameCore@@QEAAXW4UnitOperationTypes@4@PEAV1Unit@4@1@Z", 0x373fe0 };
        f(this, a0, a1, a2);
    }

    // 0x374C20  Instance *)
    void LevelUpSpy(GameCore::Unit::Instance* a0) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Rules::Espionage::Instance*, GameCore::Unit::Instance*)> f{
            "?LevelUpSpy@Instance@Espionage@Rules@GameCore@@QEAAXPEAV1Unit@4@@Z", 0x3744e0 };
        f(this, a0);
    }

    // 0x374DC0  Instance *)
    void ResetFailedSpy(GameCore::UnitOperationTypes a0, GameCore::Unit::Instance* a1) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Rules::Espionage::Instance*, GameCore::UnitOperationTypes, GameCore::Unit::Instance*)> f{
            "?ResetFailedSpy@Instance@Espionage@Rules@GameCore@@QEAAXW4UnitOperationTypes@4@PEAV1Unit@4@@Z", 0x374680 };
        f(this, a0, a1);
    }

    // 0x375090  Instance *)
    void ResetSpyData(GameCore::Unit::Instance* a0) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Rules::Espionage::Instance*, GameCore::Unit::Instance*)> f{
            "?ResetSpyData@Instance@Espionage@Rules@GameCore@@QEAAXPEAV1Unit@4@@Z", 0x374950 };
        f(this, a0);
    }

    // 0x375100  Instance *)
    void ResolveEscape(GameCore::Unit::Instance* a0) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Rules::Espionage::Instance*, GameCore::Unit::Instance*)> f{
            "?ResolveEscape@Instance@Espionage@Rules@GameCore@@QEAAXPEAV1Unit@4@@Z", 0x3749c0 };
        f(this, a0);
    }

    // 0x3751f0  Uninitialize(void)
    void Uninitialize() {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Rules::Espionage::Instance*)> f{
            "?Uninitialize@Instance@Espionage@Rules@GameCore@@UEAAXXZ", 0x3751f0 };
        f(this);
    }
};

}  // namespace GameCore::Rules::Espionage
