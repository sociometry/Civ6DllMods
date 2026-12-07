#pragma once
// ============================================================================
// Civ6SDK/GameCore/Entities/District.h
//
// GameCore::District::Instance —— 游戏实体。
//
// ---------------------------------------------------------------------------
// 数据来源（双重验证）
// ---------------------------------------------------------------------------
// 1. GameCore_XP2_FinalRelease.map —— 2023 版完整符号表，签名是编译器产物
// 2. tools/rva_to_symbol.exe    —— 逐个确认该符号在 Loader 的 symdb 里存在
//
// 只收【两者都有】的函数：map 里有但 symdb 认不得的，写了也只是运行时
// 静默失败，不如留白。
//
// 注释里的 0xXXXXXX 是当前版本的 RVA（symdb 结果），换版本会变，
// 只作排查参照；实际调用走符号名，跨版本由 SymbolMatch 矫正。
//
// ---------------------------------------------------------------------------
// 这是"视图"类
// ---------------------------------------------------------------------------
// 对象归引擎所有，我们只拿指针调函数。没有构造函数、没有虚函数、
// 不 sizeof-依赖。
//
// 每个方法内部有一个 static 的 GameCoreFunction —— 它是 inline 函数里的
// 静态局部变量，C++ 保证跨 TU 唯一，所以符号只解析一次。
// ============================================================================

#include "Civ6SDK/GameCore/Entities/Common.h"

namespace GameCore {
namespace District {

class Instance {
public:
    // 0x1901F0  YieldTypes)
    void AddYieldAdjacencyBonusMirror(GameCore::YieldTypes a0, GameCore::YieldTypes a1) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::District::Instance*, GameCore::YieldTypes, GameCore::YieldTypes)> f{
            "?AddYieldAdjacencyBonusMirror@Instance@District@GameCore@@QEAAXW4YieldTypes@3@0@Z", 0x1901e0 };
        f(this, a0, a1);
    }

    // 0x1902D0  YieldTypes) const
    int CalculateTourismAdjacencyYieldModifier(GameCore::YieldTypes a0) const {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(const GameCore::District::Instance*, GameCore::YieldTypes)> f{
            "?CalculateTourismAdjacencyYieldModifier@Instance@District@GameCore@@QEBAHW4YieldTypes@3@@Z", 0x1902c0 };
        return f(this, a0);
    }

    // 0x190370  PlayerTypes)
    void ChangeDamage(GameCore::DefenseTypes a0, int a1, GameCore::PlayerTypes a2) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::District::Instance*, GameCore::DefenseTypes, int, GameCore::PlayerTypes)> f{
            "?ChangeDamage@Instance@District@GameCore@@QEAAXW4DefenseTypes@3@HW4PlayerTypes@3@@Z", 0x190360 };
        f(this, a0, a1, a2);
    }

    // 0x190470  YieldTypes, int)
    void ChangeExtraRegionalYield(GameCore::YieldTypes a0, int a1) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::District::Instance*, GameCore::YieldTypes, int)> f{
            "?ChangeExtraRegionalYield@Instance@District@GameCore@@QEAAXW4YieldTypes@3@H@Z", 0x190460 };
        f(this, a0, a1);
    }

    // 0x1904D0  GreatPersonClassTypes, class FixedPointT<8>)
    void ChangeGreatPersonPointChange(GameCore::GreatPersonClassTypes a0, Types::FixedPointT<8> a1) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::District::Instance*, GameCore::GreatPersonClassTypes, Types::FixedPointT<8>)> f{
            "?ChangeGreatPersonPointChange@Instance@District@GameCore@@QEAAXW4GreatPersonClassTypes@3@V?$FixedPointT@$07@@@Z", 0x1904c0 };
        f(this, a0, a1);
    }

    // 0x190510  ChangeRemainingAttackCount(int)
    void ChangeRemainingAttackCount(int a0) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::District::Instance*, int)> f{
            "?ChangeRemainingAttackCount@Instance@District@GameCore@@QEAAXH@Z", 0x190510 };
        f(this, a0);
    }

    // 0x190590  YieldTypes, int)
    void ChangeTourismAdjacencyYieldModifier(GameCore::YieldTypes a0, int a1) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::District::Instance*, GameCore::YieldTypes, int)> f{
            "?ChangeTourismAdjacencyYieldModifier@Instance@District@GameCore@@QEAAXW4YieldTypes@3@H@Z", 0x190580 };
        f(this, a0, a1);
    }

    // 0x191570  EditCity(void)
    GameCore::City::Instance* EditCity() {
        static Civ6SDK::GameCoreFunction<GameCore::City::Instance*(__fastcall*)(GameCore::District::Instance*)> f{
            "?EditCity@Instance@District@GameCore@@QEAAPEAV1City@3@XZ", 0x191570 };
        return f(this);
    }

    // 0x1905F0  YieldTypes, bool) const
    int GetAdjacencyYield(GameCore::YieldTypes a0, bool a1) const {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(const GameCore::District::Instance*, GameCore::YieldTypes, bool)> f{
            "?GetAdjacencyYield@Instance@District@GameCore@@QEBAHW4YieldTypes@3@_N@Z", 0x1905e0 };
        return f(this, a0, a1);
    }

    // 0x190700  GetAirSlots(void) const
    int GetAirSlots() const {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(const GameCore::District::Instance*)> f{
            "?GetAirSlots@Instance@District@GameCore@@QEBAHXZ", 0x190700 };
        return f(this);
    }

    // 0x1908A0  GetAllCalculatedTourismAdjacencyYieldModifier(void) const
    int GetAllCalculatedTourismAdjacencyYieldModifier() const {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(const GameCore::District::Instance*)> f{
            "?GetAllCalculatedTourismAdjacencyYieldModifier@Instance@District@GameCore@@QEBAHXZ", 0x1908a0 };
        return f(this);
    }

    // 0x190A20  YieldTypes) const
    int GetAppealYield(GameCore::YieldTypes a0) const {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(const GameCore::District::Instance*, GameCore::YieldTypes)> f{
            "?GetAppealYield@Instance@District@GameCore@@QEBAHW4YieldTypes@3@@Z", 0x190a10 };
        return f(this, a0);
    }

    // 0x190AA0  GetAttackRange(void) const
    int GetAttackRange() const {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(const GameCore::District::Instance*)> f{
            "?GetAttackRange@Instance@District@GameCore@@QEBAHXZ", 0x190aa0 };
        return f(this);
    }

    // 0x190BD0  GetAttackStrength(bool) const
    Types::FixedPointT<8> GetAttackStrength(bool a0) const {
        static Civ6SDK::GameCoreFunction<Types::FixedPointT<8>(__fastcall*)(const GameCore::District::Instance*, bool)> f{
            "?GetAttackStrength@Instance@District@GameCore@@QEBA?AV?$FixedPointT@$07@@_N@Z", 0x190bd0 };
        return f(this, a0);
    }

    // 0x190CB0  GetBaseDefenseStrength(void) const
    Types::FixedPointT<8> GetBaseDefenseStrength() const {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(const GameCore::District::Instance*, Types::FixedPointT<8>*)> f{
            "?GetBaseDefenseStrength@Instance@District@GameCore@@QEBA?AV?$FixedPointT@$07@@XZ", 0x190cb0 };
        Types::FixedPointT<8> out{};
        f(this, &out);
        return out;
    }

    // 0x191400  YieldTypes) const
    int GetBaseYield(GameCore::YieldTypes a0) const {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(const GameCore::District::Instance*, GameCore::YieldTypes)> f{
            "?GetBaseYield@Instance@District@GameCore@@QEBAHW4YieldTypes@3@@Z", 0x1913f0 };
        return f(this, a0);
    }

    // 0x191670  GetDefenseStrength(bool) const
    Types::FixedPointT<8> GetDefenseStrength(bool a0) const {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(const GameCore::District::Instance*, bool, Types::FixedPointT<8>*)> f{
            "?GetDefenseStrength@Instance@District@GameCore@@QEBA?AV?$FixedPointT@$07@@_N@Z", 0x191670 };
        Types::FixedPointT<8> out{};
        f(this, a0, &out);
        return out;
    }

    // 0x191740  GetFirstPillagableBuilding(void) const
    GameCore::BuildingTypes GetFirstPillagableBuilding() const {
        static Civ6SDK::GameCoreFunction<GameCore::BuildingTypes(__fastcall*)(const GameCore::District::Instance*)> f{
            "?GetFirstPillagableBuilding@Instance@District@GameCore@@QEBA?AW4BuildingTypes@3@XZ", 0x191740 };
        return f(this);
    }

    // 0x1918D0  GetGarrisonedUnit(void) const
    GameCore::Unit::Instance const* GetGarrisonedUnit() const {
        static Civ6SDK::GameCoreFunction<GameCore::Unit::Instance const*(__fastcall*)(const GameCore::District::Instance*)> f{
            "?GetGarrisonedUnit@Instance@District@GameCore@@QEBAPEBV1Unit@3@XZ", 0x1918d0 };
        return f(this);
    }

    // 0x1919B0  DefenseTypes) const
    int GetMaxDamage(GameCore::DefenseTypes a0) const {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(const GameCore::District::Instance*, GameCore::DefenseTypes)> f{
            "?GetMaxDamage@Instance@District@GameCore@@QEBAHW4DefenseTypes@3@@Z", 0x1919a0 };
        return f(this, a0);
    }

    // 0x191A40  GetMilitaryDomain(void) const
    GameCore::DomainTypes GetMilitaryDomain() const {
        static Civ6SDK::GameCoreFunction<GameCore::DomainTypes(__fastcall*)(const GameCore::District::Instance*)> f{
            "?GetMilitaryDomain@Instance@District@GameCore@@QEBA?AW4DomainTypes@3@XZ", 0x191a40 };
        return f(this);
    }

    // 0x191AF0  GetName(void) const
    char const* GetName() const {
        static Civ6SDK::GameCoreFunction<char const*(__fastcall*)(const GameCore::District::Instance*)> f{
            "?GetName@Instance@District@GameCore@@QEBAPEBDXZ", 0x191af0 };
        return f(this);
    }

    // 0x191B40  GetOwner(void) const
    GameCore::PlayerTypes GetOwner() const {
        static Civ6SDK::GameCoreFunction<GameCore::PlayerTypes(__fastcall*)(const GameCore::District::Instance*)> f{
            "?GetOwner@Instance@District@GameCore@@QEBA?AW4PlayerTypes@3@XZ", 0x191b40 };
        return f(this);
    }

    // 0x191B80  GetPlot(void) const
    GameCore::Map::Plot::Instance const* GetPlot() const {
        static Civ6SDK::GameCoreFunction<GameCore::Map::Plot::Instance const*(__fastcall*)(const GameCore::District::Instance*)> f{
            "?GetPlot@Instance@District@GameCore@@QEBAPEBV1Plot@Map@3@XZ", 0x191b80 };
        return f(this);
    }

    // 0x191BB0  GetTypeHash(void) const
    unsigned int GetTypeHash() const {
        static Civ6SDK::GameCoreFunction<unsigned int(__fastcall*)(const GameCore::District::Instance*)> f{
            "?GetTypeHash@Instance@District@GameCore@@QEBAIXZ", 0x191bb0 };
        return f(this);
    }

    // 0x191C00  YieldTypes) const
    int GetYield(GameCore::YieldTypes a0) const {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(const GameCore::District::Instance*, GameCore::YieldTypes)> f{
            "?GetYield@Instance@District@GameCore@@QEBAHW4YieldTypes@3@@Z", 0x191bf0 };
        return f(this, a0);
    }

    // 0x191C40  YieldTypes) const
    int GetYieldIncludingBuildings(GameCore::YieldTypes a0) const {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(const GameCore::District::Instance*, GameCore::YieldTypes)> f{
            "?GetYieldIncludingBuildings@Instance@District@GameCore@@QEBAHW4YieldTypes@3@@Z", 0x191c30 };
        return f(this, a0);
    }

    // 0x191E00  HasGarrisonedUnit(void) const
    bool HasGarrisonedUnit() const {
        static Civ6SDK::GameCoreFunction<bool(__fastcall*)(const GameCore::District::Instance*)> f{
            "?HasGarrisonedUnit@Instance@District@GameCore@@QEBA_NXZ", 0x191e00 };
        return f(this);
    }

    // 0x191E90  HasMaxDamage(void) const
    bool HasMaxDamage() const {
        static Civ6SDK::GameCoreFunction<bool(__fastcall*)(const GameCore::District::Instance*)> f{
            "?HasMaxDamage@Instance@District@GameCore@@QEBA_NXZ", 0x191e90 };
        return f(this);
    }

    // 0x191F00  HasWalls(void) const
    bool HasWalls() const {
        static Civ6SDK::GameCoreFunction<bool(__fastcall*)(const GameCore::District::Instance*)> f{
            "?HasWalls@Instance@District@GameCore@@QEBA_NXZ", 0x191f00 };
        return f(this);
    }

    // 0x191F80  Initialize(void)
    void Initialize() {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::District::Instance*)> f{
            "?Initialize@Instance@District@GameCore@@QEAAXXZ", 0x191f80 };
        f(this);
    }

    // 0x1924D0  IsBesieged(void) const
    bool IsBesieged() const {
        static Civ6SDK::GameCoreFunction<bool(__fastcall*)(const GameCore::District::Instance*)> f{
            "?IsBesieged@Instance@District@GameCore@@QEBA_NXZ", 0x1924d0 };
        return f(this);
    }

    // 0x1927f0  IsCityCenter(void) const
    bool IsCityCenter() const {
        static Civ6SDK::GameCoreFunction<bool(__fastcall*)(const GameCore::District::Instance*)> f{
            "?IsCityCenter@Instance@District@GameCore@@QEBA_NXZ", 0x1927f0 };
        return f(this);
    }

    // 0x192890  IsDefensible(void) const
    bool IsDefensible() const {
        static Civ6SDK::GameCoreFunction<bool(__fastcall*)(const GameCore::District::Instance*)> f{
            "?IsDefensible@Instance@District@GameCore@@QEBA_NXZ", 0x192890 };
        return f(this);
    }

    // 0x192910  IsSpecialty(void) const
    bool IsSpecialty() const {
        static Civ6SDK::GameCoreFunction<bool(__fastcall*)(const GameCore::District::Instance*)> f{
            "?IsSpecialty@Instance@District@GameCore@@QEBA_NXZ", 0x192910 };
        return f(this);
    }

    // 0x192940  YieldTypes)
    void RemoveYieldAdjacencyBonusMirror(GameCore::YieldTypes a0, GameCore::YieldTypes a1) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::District::Instance*, GameCore::YieldTypes, GameCore::YieldTypes)> f{
            "?RemoveYieldAdjacencyBonusMirror@Instance@District@GameCore@@QEAAXW4YieldTypes@3@0@Z", 0x192930 };
        f(this, a0, a1);
    }

    // 0x192A00  RestoreVisibility(void)
    bool RestoreVisibility() {
        static Civ6SDK::GameCoreFunction<bool(__fastcall*)(GameCore::District::Instance*)> f{
            "?RestoreVisibility@Instance@District@GameCore@@QEAA_NXZ", 0x192a00 };
        return f(this);
    }

    // 0x192AD0  RestoreVisualState(void)
    bool RestoreVisualState() {
        static Civ6SDK::GameCoreFunction<bool(__fastcall*)(GameCore::District::Instance*)> f{
            "?RestoreVisualState@Instance@District@GameCore@@QEAA_NXZ", 0x192ad0 };
        return f(this);
    }

    // 0x192BF0  Instance *)
    void SetCity(GameCore::City::Instance* a0) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::District::Instance*, GameCore::City::Instance*)> f{
            "?SetCity@Instance@District@GameCore@@IEAAXPEAV1City@3@@Z", 0x192be0 };
        f(this, a0);
    }

    // 0x192C10  SetComplete(bool, bool)
    void SetComplete(bool a0, bool a1) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::District::Instance*, bool, bool)> f{
            "?SetComplete@Instance@District@GameCore@@QEAAX_N0@Z", 0x192c10 };
        f(this, a0, a1);
    }

    // 0x193000  DefenseTypes, int)
    void SetDamage(GameCore::DefenseTypes a0, int a1) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::District::Instance*, GameCore::DefenseTypes, int)> f{
            "?SetDamage@Instance@District@GameCore@@QEAAXW4DefenseTypes@3@H@Z", 0x192ff0 };
        f(this, a0, a1);
    }

    // 0x1930D0  SetSiegeStatus(bool)
    void SetSiegeStatus(bool a0) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::District::Instance*, bool)> f{
            "?SetSiegeStatus@Instance@District@GameCore@@QEAAX_N@Z", 0x1930d0 };
        f(this, a0);
    }
};

}  // namespace District
}  // namespace GameCore
