#pragma once
// ============================================================================
// Civ6SDK/GameCore/Managers/Feature.h
//
// GameCore::Map::Feature::Manager —— 实体管理器。
//
// 签名来自 GameCore_XP2_FinalRelease.map（编译器产物），
// 并用 tools/rva_to_symbol.exe 批量确认在 Loader 符号库中存在。
// 只收两者都有的。
//
// 注释里的 0xXXXXXX 是当前版本 RVA（symdb 结果），换版本会变，
// 只作排查参照；实际调用走符号名。
// ============================================================================

#include "Civ6SDK/GameCore/Entities/Common.h"

namespace GameCore::Map::Feature {

class Manager {
public:
    // 0x720C20  RandomEventTypes)
    void AddIce(int a0, GameCore::RandomEventTypes a1) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Map::Feature::Manager*, int, GameCore::RandomEventTypes)> f{
            "?AddIce@Manager@Feature@Map@GameCore@@QEAAXHW4RandomEventTypes@4@@Z", 0x720c60 };
        f(this, a0, a1);
    }

    // 0x720EE0  YieldTypes, int)
    void AddPlotYield(int a0, GameCore::YieldTypes a1, int a2) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Map::Feature::Manager*, int, GameCore::YieldTypes, int)> f{
            "?AddPlotYield@Manager@Feature@Map@GameCore@@QEAAXHW4YieldTypes@4@H@Z", 0x720f20 };
        f(this, a0, a1, a2);
    }

    // 0x7211b0  AddVolcano(int)
    void AddVolcano(int a0) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Map::Feature::Manager*, int)> f{
            "?AddVolcano@Manager@Feature@Map@GameCore@@QEAAXH@Z", 0x7211b0 };
        f(this, a0);
    }

    // 0x721340  CalculateSusceptibleTiles(void)
    void CalculateSusceptibleTiles() {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Map::Feature::Manager*)> f{
            "?CalculateSusceptibleTiles@Manager@Feature@Map@GameCore@@IEAAXXZ", 0x721340 };
        f(this);
    }

    // 0x721720  CanSufferEruption(int) const
    bool CanSufferEruption(int a0) const {
        static Civ6SDK::GameCoreFunction<bool(__fastcall*)(const GameCore::Map::Feature::Manager*, int)> f{
            "?CanSufferEruption@Manager@Feature@Map@GameCore@@UEBA_NH@Z", 0x721720 };
        return f(this, a0);
    }

    // 0x721AB0  YieldTypes, int)
    int ComputePlotYieldDrop(int a0, GameCore::YieldTypes a1, int a2) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(GameCore::Map::Feature::Manager*, int, GameCore::YieldTypes, int)> f{
            "?ComputePlotYieldDrop@Manager@Feature@Map@GameCore@@QEAAHHW4YieldTypes@4@H@Z", 0x721af0 };
        return f(this, a0, a1, a2);
    }

    // 0x721D60  CivilizationTypes)
    void DiscoverVolcano(int a0, GameCore::CivilizationTypes a1) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Map::Feature::Manager*, int, GameCore::CivilizationTypes)> f{
            "?DiscoverVolcano@Manager@Feature@Map@GameCore@@QEAAXHW4CivilizationTypes@4@@Z", 0x721da0 };
        f(this, a0, a1);
    }

    // 0x7227D0  DoTurn(void) —— 曾被迁移误名为 _DeleteExceptionPtr_0，已按 vtable+反编译实证在 IDA 恢复正名并重导出。
    void DoTurn() {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Map::Feature::Manager*)> f{
            "?DoTurn@Manager@Feature@Map@GameCore@@UEAAXXZ", 0x7227d0 };
        f(this);
    }

    // 0x722BF0  DropAllYields(int, int)
    int DropAllYields(int a0, int a1) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(GameCore::Map::Feature::Manager*, int, int)> f{
            "?DropAllYields@Manager@Feature@Map@GameCore@@QEAAHHH@Z", 0x722bf0 };
        return f(this, a0, a1);
    }

    // 0x7231F0  RandomEventTypes, int &, int &, int &)
    void EruptVolcanoNaturalWonders(GameCore::FeatureTypes a0, GameCore::RandomEventTypes a1, int& a2, int& a3, int& a4) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Map::Feature::Manager*, GameCore::FeatureTypes, GameCore::RandomEventTypes, int&, int&, int&)> f{
            "?EruptVolcanoNaturalWonders@Manager@Feature@Map@GameCore@@QEAAXW4FeatureTypes@4@W4RandomEventTypes@4@AEAH22@Z", 0x723230 };
        f(this, a0, a1, a2, a3, a4);
    }

    // 0x723AD0  GetNumActiveVolcanoes(void) const
    int GetNumActiveVolcanoes() const {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(const GameCore::Map::Feature::Manager*)> f{
            "?GetNumActiveVolcanoes@Manager@Feature@Map@GameCore@@UEBAHXZ", 0x723ad0 };
        return f(this);
    }

    // 0x723B40  GetNumEruptions(void) const
    int GetNumEruptions() const {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(const GameCore::Map::Feature::Manager*)> f{
            "?GetNumEruptions@Manager@Feature@Map@GameCore@@UEBAHXZ", 0x723b40 };
        return f(this);
    }

    // 0x723BD0  GetNumNaturalWonderVolcanoes(void) const
    unsigned int GetNumNaturalWonderVolcanoes() const {
        static Civ6SDK::GameCoreFunction<unsigned int(__fastcall*)(const GameCore::Map::Feature::Manager*)> f{
            "?GetNumNaturalWonderVolcanoes@Manager@Feature@Map@GameCore@@UEBAIXZ", 0x723bd0 };
        return f(this);
    }

    // 0x723C50  GetNumNormalVolcanoes(bool) const
    int GetNumNormalVolcanoes(bool a0) const {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(const GameCore::Map::Feature::Manager*, bool)> f{
            "?GetNumNormalVolcanoes@Manager@Feature@Map@GameCore@@UEBAH_N@Z", 0x723c50 };
        return f(this, a0);
    }

    // 0x723C80  GetNumVolcanoes(void) const
    unsigned int GetNumVolcanoes() const {
        static Civ6SDK::GameCoreFunction<unsigned int(__fastcall*)(const GameCore::Map::Feature::Manager*)> f{
            "?GetNumVolcanoes@Manager@Feature@Map@GameCore@@UEBAIXZ", 0x723c80 };
        return f(this);
    }

    // 0x723CB0  GetPercentVolcanoesActive(void) const
    int GetPercentVolcanoesActive() const {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(const GameCore::Map::Feature::Manager*)> f{
            "?GetPercentVolcanoesActive@Manager@Feature@Map@GameCore@@UEBAHXZ", 0x723cb0 };
        return f(this);
    }

    // 0x723DD0  GetTotalVolcanoes(void) const
    int GetTotalVolcanoes() const {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(const GameCore::Map::Feature::Manager*)> f{
            "?GetTotalVolcanoes@Manager@Feature@Map@GameCore@@UEBAHXZ", 0x723dd0 };
        return f(this);
    }

    // 0x723E00  GetVolcanicPeriod(int, int) const
    Types::FixedPointT<8> GetVolcanicPeriod(int a0, int a1) const {
        static Civ6SDK::GameCoreFunction<Types::FixedPointT<8>(__fastcall*)(const GameCore::Map::Feature::Manager*, int, int)> f{
            "?GetVolcanicPeriod@Manager@Feature@Map@GameCore@@UEBA?AV?$FixedPointT@$07@@HH@Z", 0x723e00 };
        return f(this, a0, a1);
    }

    // 0x7240a0  GetVolcanoName(int) const
    std::string GetVolcanoName(int a0) const {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(const GameCore::Map::Feature::Manager*, int, std::string*)> f{
            "?GetVolcanoName@Manager@Feature@Map@GameCore@@UEBA?AVString@Localization@@H@Z", 0x7240a0 };
        std::string out{};
        f(this, a0, &out);
        return out;
    }

    // 0x7243c0  IsActive(int) const
    bool IsActive(int a0) const {
        static Civ6SDK::GameCoreFunction<bool(__fastcall*)(const GameCore::Map::Feature::Manager*, int)> f{
            "?IsActive@Manager@Feature@Map@GameCore@@UEBA_NH@Z", 0x7243c0 };
        return f(this, a0);
    }

    // 0x724660  IsTileEruptionSusceptible(int) const
    bool IsTileEruptionSusceptible(int a0) const {
        static Civ6SDK::GameCoreFunction<bool(__fastcall*)(const GameCore::Map::Feature::Manager*, int)> f{
            "?IsTileEruptionSusceptible@Manager@Feature@Map@GameCore@@QEBA_NH@Z", 0x724660 };
        return f(this, a0);
    }

    // 0x7247b0  IsVolcano(int) const
    bool IsVolcano(int a0) const {
        static Civ6SDK::GameCoreFunction<bool(__fastcall*)(const GameCore::Map::Feature::Manager*, int)> f{
            "?IsVolcano@Manager@Feature@Map@GameCore@@UEBA_NH@Z", 0x7247b0 };
        return f(this, a0);
    }

    // 0x724850  FeatureTypes, int, int)
    void MarkEruptedNaturalWonder(GameCore::FeatureTypes a0, int a1, int a2) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Map::Feature::Manager*, GameCore::FeatureTypes, int, int)> f{
            "?MarkEruptedNaturalWonder@Manager@Feature@Map@GameCore@@IEAAXW4FeatureTypes@4@HH@Z", 0x724890 };
        f(this, a0, a1, a2);
    }

    // 0x724910  RandomEventTypes)
    void MeltIce(GameCore::RandomEventTypes a0) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Map::Feature::Manager*, GameCore::RandomEventTypes)> f{
            "?MeltIce@Manager@Feature@Map@GameCore@@QEAAXW4RandomEventTypes@4@@Z", 0x724950 };
        f(this, a0);
    }

    // 0x724A80  FeatureTypes)
    void OnFeatureChanged(int a0, GameCore::FeatureTypes a1, GameCore::FeatureTypes a2) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Map::Feature::Manager*, int, GameCore::FeatureTypes, GameCore::FeatureTypes)> f{
            "?OnFeatureChanged@Manager@Feature@Map@GameCore@@QEAAXHW4FeatureTypes@4@0@Z", 0x724ac0 };
        f(this, a0, a1, a2);
    }

    // 0x725600  RebuildVolcanoMap(void)
    void RebuildVolcanoMap() {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Map::Feature::Manager*)> f{
            "?RebuildVolcanoMap@Manager@Feature@Map@GameCore@@IEAAXXZ", 0x725600 };
        f(this);
    }

    // 0x725860  YieldTypes, int)
    void RemovePlotYield(int a0, GameCore::YieldTypes a1, int a2) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Map::Feature::Manager*, int, GameCore::YieldTypes, int)> f{
            "?RemovePlotYield@Manager@Feature@Map@GameCore@@QEAAXHW4YieldTypes@4@H@Z", 0x7258a0 };
        f(this, a0, a1, a2);
    }

    // 0x725F80  Reset(void)
    void Reset() {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Map::Feature::Manager*)> f{
            "?Reset@Manager@Feature@Map@GameCore@@UEAAXXZ", 0x725f80 };
        f(this);
    }

    // 0x7261E0  RandomEventTypes, int, int, int, int)
    void SendNaturalWonderNotification(GameCore::FeatureTypes a0, GameCore::RandomEventTypes a1, int a2, int a3, int a4, int a5) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Map::Feature::Manager*, GameCore::FeatureTypes, GameCore::RandomEventTypes, int, int, int, int)> f{
            "?SendNaturalWonderNotification@Manager@Feature@Map@GameCore@@QEAAXW4FeatureTypes@4@W4RandomEventTypes@4@HHHH@Z", 0x726220 };
        f(this, a0, a1, a2, a3, a4, a5);
    }

    // 0x727220  SetVolcanoActive(bool)
    void SetVolcanoActive(bool a0) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Map::Feature::Manager*, bool)> f{
            "?SetVolcanoActive@Manager@Feature@Map@GameCore@@QEAAX_N@Z", 0x727220 };
        f(this, a0);
    }

    // 0x727580  SetVolcanoInactive(bool)
    void SetVolcanoInactive(bool a0) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Map::Feature::Manager*, bool)> f{
            "?SetVolcanoInactive@Manager@Feature@Map@GameCore@@QEAAX_N@Z", 0x727580 };
        f(this, a0);
    }

    // 0x7278A0  RandomEventTypes, int &)
    void SpreadNaturalWondersYields(GameCore::FeatureTypes a0, GameCore::RandomEventTypes a1, int& a2) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Map::Feature::Manager*, GameCore::FeatureTypes, GameCore::RandomEventTypes, int&)> f{
            "?SpreadNaturalWondersYields@Manager@Feature@Map@GameCore@@QEAAXW4FeatureTypes@4@W4RandomEventTypes@4@AEAH@Z", 0x7278e0 };
        f(this, a0, a1, a2);
    }

    // 0x7283a0  UpdateVolcanoes(void)
    void UpdateVolcanoes() {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Map::Feature::Manager*)> f{
            "?UpdateVolcanoes@Manager@Feature@Map@GameCore@@IEAAXXZ", 0x7283a0 };
        f(this);
    }
};

}  // namespace GameCore::Map::Feature
