#pragma once
// ============================================================================
// Civ6SDK/GameCore/Entities/City/CityCulture.h
//
// GameCore::City::Culture —— 城市文化 —— 29/37 = 78%
//
// 签名来自 GameCore_XP2_FinalRelease.map，用 tools/rva_to_symbol.exe
// 确认在 Loader 符号库中存在。只收两者都有的。
// ============================================================================

#include "Civ6SDK/GameCore/Entities/Common.h"

struct lua_State;

namespace GameCore {
namespace City {
class Culture {
public:
    // 0x11B000  AcquirePlots(int, bool))
    void AcquirePlots(int a0, bool a1) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::City::Culture*, int, bool)> f{
            "?AcquirePlots@Culture@City@GameCore@@QEAAXH_N@Z", 0x11B000 };
        f(this, a0, a1);
    }

    // 0x11B800  ChangeGreatWorkYieldModifier(enum GameCore::GreatWorkObjectTypes, enum GameCore::YieldTypes, int, )
    void ChangeGreatWorkYieldModifier(GameCore::GreatWorkObjectTypes a0, GameCore::YieldTypes a1, int a2, int a3) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::City::Culture*, GameCore::GreatWorkObjectTypes, GameCore::YieldTypes, int, int)> f{
            "?ChangeGreatWorkYieldModifier@Culture@City@GameCore@@QEAAXW4GreatWorkObjectTypes@3@W4YieldTypes@3@HH@Z", 0x11B800 };
        f(this, a0, a1, a2, a3);
    }

    // 0x11B960  ChangeTourism(enum GameCore::ImprovementTypes, enum GameCore::GreatWorkObjectTypes,)
    void ChangeTourism(GameCore::ImprovementTypes a0, GameCore::GreatWorkObjectTypes a1, bool a2, bool a3, int a4, int a5) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::City::Culture*, GameCore::ImprovementTypes, GameCore::GreatWorkObjectTypes, bool, bool, int, int)> f{
            "?ChangeTourism@Culture@City@GameCore@@QEAAXW4ImprovementTypes@3@W4GreatWorkObjectTypes@3@_N2HH@Z", 0x11B960 };
        f(this, a0, a1, a2, a3, a4, a5);
    }

    // 0x11BCB0  DoBorderExpansion()
    void DoBorderExpansion() {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::City::Culture*)> f{
            "?DoBorderExpansion@Culture@City@GameCore@@QEAAXXZ", 0x11BCB0 };
        f(this);
    }

    // 0x11BE40  DoFoundCity()
    void DoFoundCity() {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::City::Culture*)> f{
            "?DoFoundCity@Culture@City@GameCore@@QEAAXXZ", 0x11BE40 };
        f(this);
    }

    // 0x11C570  GetCultureCostNextPlot(void) const)
    int GetCultureCostNextPlot() const {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(const GameCore::City::Culture*)> f{
            "?GetCultureCostNextPlot@Culture@City@GameCore@@QEBAHXZ", 0x11C570 };
        return f(this);
    }

    // 0x11C5D0  GetCultureYield(void) const)
    Types::FixedPointT<8> GetCultureYield() const {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(const GameCore::City::Culture*, Types::FixedPointT<8>*)> f{
            "?GetCultureYield@Culture@City@GameCore@@QEBA?AV?$FixedPointT@$07@@XZ", 0x11C5D0 };
        Types::FixedPointT<8> out{};
        f(this, &out);
        return out;
    }

    // 0x11C770  GetNonreligiousTourism(void) const)
    int GetNonreligiousTourism() const {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(const GameCore::City::Culture*)> f{
            "?GetNonreligiousTourism@Culture@City@GameCore@@QEBAHXZ", 0x11C770 };
        return f(this);
    }

    // 0x11C890  GetNumStartingPlots(void) const)
    int GetNumStartingPlots() const {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(const GameCore::City::Culture*)> f{
            "?GetNumStartingPlots@Culture@City@GameCore@@QEBAHXZ", 0x11C890 };
        return f(this);
    }

    // 0x11C940  GetReligiousTourism(void) const)
    int GetReligiousTourism() const {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(const GameCore::City::Culture*)> f{
            "?GetReligiousTourism@Culture@City@GameCore@@QEBAHXZ", 0x11C940 };
        return f(this);
    }

    // 0x11CA70  GetTourism(void) const)
    int GetTourism() const {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(const GameCore::City::Culture*)> f{
            "?GetTourism@Culture@City@GameCore@@QEBAHXZ", 0x11CA70 };
        return f(this);
    }

    // 0x11CAA0  GetTourismFromDistricts(void) const)
    int GetTourismFromDistricts() const {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(const GameCore::City::Culture*)> f{
            "?GetTourismFromDistricts@Culture@City@GameCore@@AEBAHXZ", 0x11CAA0 };
        return f(this);
    }

    // 0x11CB80  GetTourismFromFeatures(void) const)
    int GetTourismFromFeatures() const {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(const GameCore::City::Culture*)> f{
            "?GetTourismFromFeatures@Culture@City@GameCore@@AEBAHXZ", 0x11CB80 };
        return f(this);
    }

    // 0x11CD40  GetTourismFromImprovements(void) const)
    int GetTourismFromImprovements() const {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(const GameCore::City::Culture*)> f{
            "?GetTourismFromImprovements@Culture@City@GameCore@@QEBAHXZ", 0x11CD40 };
        return f(this);
    }

    // 0x11CEF0  GetTurnsLeft(void) const)
    int GetTurnsLeft() const {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(const GameCore::City::Culture*)> f{
            "?GetTurnsLeft@Culture@City@GameCore@@QEBAHXZ", 0x11CEF0 };
        return f(this);
    }

    // 0x11CFB0  OnGreatPersonExpended(class GameCore::Unit::Instance *, enum GameCore::GreatPersonIndividua)
    void OnGreatPersonExpended(GameCore::Unit::Instance* a0, GameCore::GreatPersonIndividualTypes a1) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::City::Culture*, GameCore::Unit::Instance*, GameCore::GreatPersonIndividualTypes)> f{
            "?OnGreatPersonExpended@Culture@City@GameCore@@QEAAXPEAVInstance@Unit@3@W4GreatPersonIndividualTypes@3@@Z", 0x11CFB0 };
        f(this, a0, a1);
    }

    // 0x11D010  OnPlayerGaveInfluenceToken(enum GameCore::PlayerTypes, int))
    void OnPlayerGaveInfluenceToken(GameCore::PlayerTypes a0, int a1) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::City::Culture*, GameCore::PlayerTypes, int)> f{
            "?OnPlayerGaveInfluenceToken@Culture@City@GameCore@@QEAAXW4PlayerTypes@3@H@Z", 0x11D010 };
        f(this, a0, a1);
    }

    // 0x11D0B0  RecordTourism()
    void RecordTourism() {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::City::Culture*)> f{
            "?RecordTourism@Culture@City@GameCore@@QEAAXXZ", 0x11D0B0 };
        f(this);
    }

    // 0x11D110  RecordTourismFromDistricts()
    void RecordTourismFromDistricts() {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::City::Culture*)> f{
            "?RecordTourismFromDistricts@Culture@City@GameCore@@AEAAXXZ", 0x11D110 };
        f(this);
    }

    // 0x11D2D0  RecordTourismFromFeatures()
    void RecordTourismFromFeatures() {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::City::Culture*)> f{
            "?RecordTourismFromFeatures@Culture@City@GameCore@@AEAAXXZ", 0x11D2D0 };
        f(this);
    }

    // 0x11D3C0  RecordTourismFromImprovements()
    void RecordTourismFromImprovements() {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::City::Culture*)> f{
            "?RecordTourismFromImprovements@Culture@City@GameCore@@AEAAXXZ", 0x11D3C0 };
        f(this);
    }
};

}  // namespace City
}  // namespace GameCore

