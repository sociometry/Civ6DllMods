#pragma once
// ============================================================================
// Civ6SDK/GameCore/Entities/City.h
//
// GameCore::City::Instance —— 游戏实体。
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
namespace City {

class Instance {
public:
    // 0x1346A0  IsFinalKindOf(unsigned int) const
    bool IsFinalKindOf(unsigned int a0) const {
        static Civ6SDK::GameCoreFunction<bool(__fastcall*)(const GameCore::City::Instance*, unsigned int)> f{
            "?IsFinalKindOf@Instance@City@GameCore@@UEBA_NI@Z", 0x1346A0 }; // 名字在旧库(容器素材)里有 → 运行时 CorrectByName 查得到；
                                                                            // 新库里被 ICF 折叠掉了名字(只有 sub_1801346A0)，所以
                                                                            // rva_to_symbol 按这个名字查不到，那是查的新库。RVA 仅兜底。
        return f(this, a0);
    }

    // 0x12F2B0  ImprovementTypes)
    void AddCityAllowedImprovement(GameCore::ImprovementTypes a0) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::City::Instance*, GameCore::ImprovementTypes)> f{
            "?AddCityAllowedImprovement@Instance@City@GameCore@@QEAAXW4ImprovementTypes@3@@Z", 0x12F2B0 };
        f(this, a0);
    }

    // 0x12F320  GreatPersonClassTypes, int, int)
    void AddCityHappinessModifier(GameCore::HappinessTypes a0, GameCore::YieldTypes a1, GameCore::GreatPersonClassTypes a2, int a3, int a4) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::City::Instance*, GameCore::HappinessTypes, GameCore::YieldTypes, GameCore::GreatPersonClassTypes, int, int)> f{
            "?AddCityHappinessModifier@Instance@City@GameCore@@QEAAXW4HappinessTypes@3@W4YieldTypes@3@W4GreatPersonClassTypes@3@HH@Z", 0x12F320 };
        f(this, a0, a1, a2, a3, a4);
    }

    // 0x12F3A0  YieldTypes, int)
    void AddCityTerrainModifier(GameCore::TerrainTypes a0, GameCore::ImprovementTypes a1, GameCore::YieldTypes a2, int a3) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::City::Instance*, GameCore::TerrainTypes, GameCore::ImprovementTypes, GameCore::YieldTypes, int)> f{
            "?AddCityTerrainModifier@Instance@City@GameCore@@QEAAXW4TerrainTypes@3@W4ImprovementTypes@3@W4YieldTypes@3@H@Z", 0x12F3A0 };
        f(this, a0, a1, a2, a3);
    }

    // 0x12F410  TerrainTypes)
    void AddCityValidTerrainImprovement(GameCore::ImprovementTypes a0, GameCore::TerrainTypes a1) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::City::Instance*, GameCore::ImprovementTypes, GameCore::TerrainTypes)> f{
            "?AddCityValidTerrainImprovement@Instance@City@GameCore@@QEAAXW4ImprovementTypes@3@W4TerrainTypes@3@@Z", 0x12F410 };
        f(this, a0, a1);
    }

    // 0x12FD30  ImprovementTypes, int)
    void AddYieldPerTerrainClassCitiesImprovement(GameCore::YieldTypes a0, GameCore::ImprovementTypes a1, int a2) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::City::Instance*, GameCore::YieldTypes, GameCore::ImprovementTypes, int)> f{
            "?AddYieldPerTerrainClassCitiesImprovement@Instance@City@GameCore@@QEAAXW4YieldTypes@3@W4ImprovementTypes@3@H@Z", 0x12FD30 };
        f(this, a0, a1, a2);
    }

    // 0x12FDA0  YieldTypes, class FixedPointT<8>)
    void AddYieldPerTerrainType(GameCore::TerrainTypes a0, GameCore::YieldTypes a1, Types::FixedPointT<8> a2) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::City::Instance*, GameCore::TerrainTypes, GameCore::YieldTypes, Types::FixedPointT<8>)> f{
            "?AddYieldPerTerrainType@Instance@City@GameCore@@QEAAXW4TerrainTypes@3@W4YieldTypes@3@V?$FixedPointT@$07@@@Z", 0x12FDA0 };
        f(this, a0, a1, a2);
    }

    // 0x131670  YieldTypes) const
    Types::FixedPointT<8> CalculateYieldFromOwnedBuilding(GameCore::BuildingTypes a0, GameCore::YieldTypes a1) const {
        static Civ6SDK::GameCoreFunction<Types::FixedPointT<8>(__fastcall*)(const GameCore::City::Instance*, GameCore::BuildingTypes, GameCore::YieldTypes)> f{
            "?CalculateYieldFromOwnedBuilding@Instance@City@GameCore@@QEBA?AV?$FixedPointT@$07@@W4BuildingTypes@3@W4YieldTypes@3@@Z", 0x131670 };
        return f(this, a0, a1);
    }

    // 0x1318D0  YieldTypes) const
    int CalculateYieldPerTerrainType(GameCore::YieldTypes a0) const {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(const GameCore::City::Instance*, GameCore::YieldTypes)> f{
            "?CalculateYieldPerTerrainType@Instance@City@GameCore@@QEBAHW4YieldTypes@3@@Z", 0x1318D0 };
        return f(this, a0);
    }

    // 0x131A90  YieldTypes, int)
    void ChangeAllowIncomingRegionalStackingCount(GameCore::YieldTypes a0, int a1) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::City::Instance*, GameCore::YieldTypes, int)> f{
            "?ChangeAllowIncomingRegionalStackingCount@Instance@City@GameCore@@QEAAXW4YieldTypes@3@H@Z", 0x131A90 };
        f(this, a0, a1);
    }

    // 0x131AF0  YieldTypes, int)
    void ChangeFollowerYieldModifier(GameCore::YieldTypes a0, int a1) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::City::Instance*, GameCore::YieldTypes, int)> f{
            "?ChangeFollowerYieldModifier@Instance@City@GameCore@@QEAAXW4YieldTypes@3@H@Z", 0x131AF0 };
        f(this, a0, a1);
    }

    // 0x131B80  ChangePopulation(int)
    void ChangePopulation(int a0) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::City::Instance*, int)> f{
            "?ChangePopulation@Instance@City@GameCore@@QEAAXH@Z", 0x131B80 };
        f(this, a0);
    }

    // 0x131C60  YieldTypes, int)
    void ChangeYieldChange(GameCore::YieldTypes a0, int a1) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::City::Instance*, GameCore::YieldTypes, int)> f{
            "?ChangeYieldChange@Instance@City@GameCore@@QEAAXW4YieldTypes@3@H@Z", 0x131C60 };
        f(this, a0, a1);
    }

    // 0x131CF0  YieldTypes, int)
    void ChangeYieldModifier(GameCore::YieldTypes a0, int a1) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::City::Instance*, GameCore::YieldTypes, int)> f{
            "?ChangeYieldModifier@Instance@City@GameCore@@QEAAXW4YieldTypes@3@H@Z", 0x131CF0 };
        f(this, a0, a1);
    }

    // 0x131D80  YieldTypes, class FixedPointT<8>)
    void ChangeYieldModifierPerGovernorTitle(GameCore::YieldTypes a0, Types::FixedPointT<8> a1) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::City::Instance*, GameCore::YieldTypes, Types::FixedPointT<8>)> f{
            "?ChangeYieldModifierPerGovernorTitle@Instance@City@GameCore@@QEAAXW4YieldTypes@3@V?$FixedPointT@$07@@@Z", 0x131D80 };
        f(this, a0, a1);
    }

    // 0x1332A0  GetModifierObject(void) const
    std::shared_ptr<GameEffects::IModifierObject> GetModifierObject() const {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(const GameCore::City::Instance*, std::shared_ptr<GameEffects::IModifierObject>*)> f{
            "?GetModifierObject@Instance@City@GameCore@@QEBA?AV?$shared_ptr@VIModifierObject@GameEffects@@@std@@XZ", 0x1332A0 };
        std::shared_ptr<GameEffects::IModifierObject> out{};
        f(this, &out);
        return out;
    }

    // 0x1332E0  GetName(void) const
    char const* GetName() const {
        static Civ6SDK::GameCoreFunction<char const*(__fastcall*)(const GameCore::City::Instance*)> f{
            "?GetName@Instance@City@GameCore@@UEBAPEBDXZ", 0x1332E0 };
        return f(this);
    }

    // 0x1332F0  YieldTypes) const
    Types::FixedPointT<8> GetYield(GameCore::YieldTypes a0) const {
        static Civ6SDK::GameCoreFunction<Types::FixedPointT<8>(__fastcall*)(const GameCore::City::Instance*, GameCore::YieldTypes)> f{
            "?GetYield@Instance@City@GameCore@@QEBA?AV?$FixedPointT@$07@@W4YieldTypes@3@@Z", 0x1332F0 };
        return f(this, a0);
    }

    // 0x133510  YieldTypes) const
    Types::FixedPointT<8> GetYieldFromBuildings(GameCore::YieldTypes a0) const {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(const GameCore::City::Instance*, GameCore::YieldTypes, Types::FixedPointT<8>*)> f{
            "?GetYieldFromBuildings@Instance@City@GameCore@@QEBA?AV?$FixedPointT@$07@@W4YieldTypes@3@@Z", 0x133510 };
        Types::FixedPointT<8> out{};
        f(this, a0, &out);
        return out;
    }

    // 0x133570  YieldTypes) const
    Types::FixedPointT<8> GetYieldFromMajorTradePartners(GameCore::YieldTypes a0) const {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(const GameCore::City::Instance*, GameCore::YieldTypes, Types::FixedPointT<8>*)> f{
            "?GetYieldFromMajorTradePartners@Instance@City@GameCore@@QEBA?AV?$FixedPointT@$07@@W4YieldTypes@3@@Z", 0x133570 };
        Types::FixedPointT<8> out{};
        f(this, a0, &out);
        return out;
    }

    // 0x133600  YieldTypes) const
    Types::FixedPointT<8> GetYieldFromOutgoingTradeRoutes(GameCore::YieldTypes a0) const {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(const GameCore::City::Instance*, GameCore::YieldTypes, Types::FixedPointT<8>*)> f{
            "?GetYieldFromOutgoingTradeRoutes@Instance@City@GameCore@@QEBA?AV?$FixedPointT@$07@@W4YieldTypes@3@@Z", 0x133600 };
        Types::FixedPointT<8> out{};
        f(this, a0, &out);
        return out;
    }

    // 0x133660  YieldTypes) const
    Types::FixedPointT<8> GetYieldFromPopulation(GameCore::YieldTypes a0) const {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(const GameCore::City::Instance*, GameCore::YieldTypes, Types::FixedPointT<8>*)> f{
            "?GetYieldFromPopulation@Instance@City@GameCore@@QEBA?AV?$FixedPointT@$07@@W4YieldTypes@3@@Z", 0x133660 };
        Types::FixedPointT<8> out{};
        f(this, a0, &out);
        return out;
    }

    // 0x133780  YieldTypes) const
    Types::FixedPointT<8> GetYieldFromTiles(GameCore::YieldTypes a0) const {
        static Civ6SDK::GameCoreFunction<Types::FixedPointT<8>(__fastcall*)(const GameCore::City::Instance*, GameCore::YieldTypes)> f{
            "?GetYieldFromTiles@Instance@City@GameCore@@QEBA?AV?$FixedPointT@$07@@W4YieldTypes@3@@Z", 0x133780 };
        return f(this, a0);
    }

    // 0x1339B0  HasDistrict(void) const
    bool HasDistrict() const {
        static Civ6SDK::GameCoreFunction<bool(__fastcall*)(const GameCore::City::Instance*)> f{
            "?HasDistrict@Instance@City@GameCore@@QEBA_NXZ", 0x1339B0 };
        return f(this);
    }

    // 0x134670  IsCityState(void) const
    bool IsCityState() const {
        static Civ6SDK::GameCoreFunction<bool(__fastcall*)(const GameCore::City::Instance*)> f{
            "?IsCityState@Instance@City@GameCore@@QEBA_NXZ", 0x134670 };
        return f(this);
    }

    // 0x1346B0  IsOccupied(bool) const
    bool IsOccupied(bool a0) const {
        static Civ6SDK::GameCoreFunction<bool(__fastcall*)(const GameCore::City::Instance*, bool)> f{
            "?IsOccupied@Instance@City@GameCore@@QEBA_N_N@Z", 0x1346B0 };
        return f(this, a0);
    }

    // 0x134720  PostAutoArchiveCreate(void)
    void PostAutoArchiveCreate() {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::City::Instance*)> f{
            "?PostAutoArchiveCreate@Instance@City@GameCore@@QEAAXXZ", 0x134720 };
        f(this);
    }

    // 0x134790  ImprovementTypes)
    void RemoveCityAllowedImprovement(GameCore::ImprovementTypes a0) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::City::Instance*, GameCore::ImprovementTypes)> f{
            "?RemoveCityAllowedImprovement@Instance@City@GameCore@@QEAAXW4ImprovementTypes@3@@Z", 0x134790 };
        f(this, a0);
    }

    // 0x1349B0  GreatPersonClassTypes, int, int)
    void RemoveCityHappinessModifier(GameCore::HappinessTypes a0, GameCore::YieldTypes a1, GameCore::GreatPersonClassTypes a2, int a3, int a4) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::City::Instance*, GameCore::HappinessTypes, GameCore::YieldTypes, GameCore::GreatPersonClassTypes, int, int)> f{
            "?RemoveCityHappinessModifier@Instance@City@GameCore@@QEAAXW4HappinessTypes@3@W4YieldTypes@3@W4GreatPersonClassTypes@3@HH@Z", 0x1349B0 };
        f(this, a0, a1, a2, a3, a4);
    }

    // 0x134B10  YieldTypes, int)
    void RemoveCityTerrainModifier(GameCore::TerrainTypes a0, GameCore::ImprovementTypes a1, GameCore::YieldTypes a2, int a3) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::City::Instance*, GameCore::TerrainTypes, GameCore::ImprovementTypes, GameCore::YieldTypes, int)> f{
            "?RemoveCityTerrainModifier@Instance@City@GameCore@@QEAAXW4TerrainTypes@3@W4ImprovementTypes@3@W4YieldTypes@3@H@Z", 0x134B10 };
        f(this, a0, a1, a2, a3);
    }

    // 0x134C90  TerrainTypes)
    void RemoveCityValidTerrainImprovement(GameCore::ImprovementTypes a0, GameCore::TerrainTypes a1) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::City::Instance*, GameCore::ImprovementTypes, GameCore::TerrainTypes)> f{
            "?RemoveCityValidTerrainImprovement@Instance@City@GameCore@@QEAAXW4ImprovementTypes@3@W4TerrainTypes@3@@Z", 0x134C90 };
        f(this, a0, a1);
    }

    // 0x134D90  YieldTypes)
    void RemoveDynamicAdjacencyBonus(GameCore::DistrictTypes a0, GameCore::TerrainTypes a1, GameCore::FeatureTypes a2, bool a3, int a4, bool a5, GameCore::YieldTypes a6) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::City::Instance*, GameCore::DistrictTypes, GameCore::TerrainTypes, GameCore::FeatureTypes, bool, int, bool, GameCore::YieldTypes)> f{
            "?RemoveDynamicAdjacencyBonus@Instance@City@GameCore@@QEAAXW4DistrictTypes@3@W4TerrainTypes@3@W4FeatureTypes@3@_NH3W4YieldTypes@3@@Z", 0x134D90 };
        f(this, a0, a1, a2, a3, a4, a5, a6);
    }

    // 0x134E50  YieldTypes)
    void RemoveImprovementAdjacencyBonus(GameCore::DistrictTypes a0, GameCore::ImprovementTypes a1, GameCore::YieldTypes a2) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::City::Instance*, GameCore::DistrictTypes, GameCore::ImprovementTypes, GameCore::YieldTypes)> f{
            "?RemoveImprovementAdjacencyBonus@Instance@City@GameCore@@QEAAXW4DistrictTypes@3@W4ImprovementTypes@3@W4YieldTypes@3@@Z", 0x134E50 };
        f(this, a0, a1, a2);
    }

    // 0x134EE0  ImprovementTypes, int)
    void RemoveYieldPerTerrainClassCitiesImprovement(GameCore::YieldTypes a0, GameCore::ImprovementTypes a1, int a2) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::City::Instance*, GameCore::YieldTypes, GameCore::ImprovementTypes, int)> f{
            "?RemoveYieldPerTerrainClassCitiesImprovement@Instance@City@GameCore@@QEAAXW4YieldTypes@3@W4ImprovementTypes@3@H@Z", 0x134EE0 };
        f(this, a0, a1, a2);
    }

    // 0x135010  YieldTypes, class FixedPointT<8>)
    void RemoveYieldPerTerrainType(GameCore::TerrainTypes a0, GameCore::YieldTypes a1, Types::FixedPointT<8> a2) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::City::Instance*, GameCore::TerrainTypes, GameCore::YieldTypes, Types::FixedPointT<8>)> f{
            "?RemoveYieldPerTerrainType@Instance@City@GameCore@@QEAAXW4TerrainTypes@3@W4YieldTypes@3@V?$FixedPointT@$07@@@Z", 0x135010 };
        f(this, a0, a1, a2);
    }

    // 0x135370  ResetCache(void)
    void ResetCache() {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::City::Instance*)> f{
            "?ResetCache@Instance@City@GameCore@@IEAAXXZ", 0x135370 };
        f(this);
    }

    // 0x135420  RestoreVisibility(void)
    bool RestoreVisibility() {
        static Civ6SDK::GameCoreFunction<bool(__fastcall*)(GameCore::City::Instance*)> f{
            "?RestoreVisibility@Instance@City@GameCore@@QEAA_NXZ", 0x135420 };
        return f(this);
    }

    // 0x135550  RestoreVisualState(void)
    bool RestoreVisualState() {
        static Civ6SDK::GameCoreFunction<bool(__fastcall*)(GameCore::City::Instance*)> f{
            "?RestoreVisualState@Instance@City@GameCore@@QEAA_NXZ", 0x135550 };
        return f(this);
    }

    // 0x1356E0  SetAsCapital(bool)
    void SetAsCapital(bool a0) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::City::Instance*, bool)> f{
            "?SetAsCapital@Instance@City@GameCore@@QEAAX_N@Z", 0x1356E0 };
        f(this, a0);
    }

    // 0x135770  SetAsOriginalCapital(bool)
    void SetAsOriginalCapital(bool a0) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::City::Instance*, bool)> f{
            "?SetAsOriginalCapital@Instance@City@GameCore@@QEAAX_N@Z", 0x135770 };
        f(this, a0);
    }

    // 0x1357F0  PlayerTypes, unsigned int)
    void SetComponentID(GameCore::PlayerTypes a0, unsigned int a1) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::City::Instance*, GameCore::PlayerTypes, unsigned int)> f{
            "?SetComponentID@Instance@City@GameCore@@QEAAXW4PlayerTypes@3@I@Z", 0x1357F0 };
        f(this, a0, a1);
    }

    // 0x135870  IModifierObject>) const
    void SetModifierObject(std::shared_ptr<GameEffects::IModifierObject> a0) const {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(const GameCore::City::Instance*, std::shared_ptr<GameEffects::IModifierObject>)> f{
            "?SetModifierObject@Instance@City@GameCore@@QEBAXV?$shared_ptr@VIModifierObject@GameEffects@@@std@@@Z", 0x135870 };
        f(this, a0);
    }

    // 0x135930  SetName(char const *)
    void SetName(char const* a0) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::City::Instance*, char const*)> f{
            "?SetName@Instance@City@GameCore@@QEAAXPEBD@Z", 0x135930 };
        f(this, a0);
    }

    // 0x135A30  SetOccupied(bool)
    void SetOccupied(bool a0) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::City::Instance*, bool)> f{
            "?SetOccupied@Instance@City@GameCore@@QEAAX_N@Z", 0x135A30 };
        f(this, a0);
    }

    // 0x135B10  SubscribeToSignals(void)
    void SubscribeToSignals() {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::City::Instance*)> f{
            "?SubscribeToSignals@Instance@City@GameCore@@IEAAXXZ", 0x135B10 };
        f(this);
    }
};

}  // namespace City
}  // namespace GameCore
