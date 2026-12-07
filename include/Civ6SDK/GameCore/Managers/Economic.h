#pragma once
// ============================================================================
// Civ6SDK/GameCore/Managers/Economic.h
//
// GameCore::Game::Economic::Manager —— 实体管理器。
//
// 签名来自 GameCore_XP2_FinalRelease.map（编译器产物），
// 并用 tools/rva_to_symbol.exe 批量确认在 Loader 符号库中存在。
// 只收两者都有的。
//
// 注释里的 0xXXXXXX 是当前版本 RVA（symdb 结果），换版本会变，
// 只作排查参照；实际调用走符号名。
// ============================================================================

#include "Civ6SDK/GameCore/Entities/Common.h"

namespace GameCore::Game::Economic {

class Manager {
public:
    // 0x62B0D0  CalculatePlayerControlledResources(void)
    void CalculatePlayerControlledResources() {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Game::Economic::Manager*)> f{
            "?CalculatePlayerControlledResources@Manager@Economic@Game@GameCore@@QEAAXXZ", 0x62b0d0 };
        f(this);
    }

    // 0x62B4D0  CalculateResourceMonopolies(void)
    void CalculateResourceMonopolies() {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Game::Economic::Manager*)> f{
            "?CalculateResourceMonopolies@Manager@Economic@Game@GameCore@@QEAAXXZ", 0x62b4d0 };
        f(this);
    }

    // 0x62BAE0  ResourceTypes) const
    bool CanCreateNewProduct(GameCore::PlayerTypes a0, GameCore::ResourceTypes a1) const {
        static Civ6SDK::GameCoreFunction<bool(__fastcall*)(const GameCore::Game::Economic::Manager*, GameCore::PlayerTypes, GameCore::ResourceTypes)> f{
            "?CanCreateNewProduct@Manager@Economic@Game@GameCore@@QEBA_NW4PlayerTypes@4@W4ResourceTypes@4@@Z", 0x62bb10 };
        return f(this, a0, a1);
    }

    // 0x62CDE0  DoTurn(void)
    void DoTurn() {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Game::Economic::Manager*)> f{
            "?DoTurn@Manager@Economic@Game@GameCore@@UEAAXXZ", 0x62cde0 };
        f(this);
    }

    // 0x62D510  ResourceTypes)
    GameCore::PlayerTypes GetCorporationPlayer(GameCore::ResourceTypes a0) {
        static Civ6SDK::GameCoreFunction<GameCore::PlayerTypes(__fastcall*)(GameCore::Game::Economic::Manager*, GameCore::ResourceTypes)> f{
            "?GetCorporationPlayer@Manager@Economic@Game@GameCore@@QEAA?AW4PlayerTypes@4@W4ResourceTypes@4@@Z", 0x62d540 };
        return f(this, a0);
    }

    // 0x62D5C0  PlayerTypes) const
    int GetGoldFromMonopolies(GameCore::PlayerTypes a0) const {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(const GameCore::Game::Economic::Manager*, GameCore::PlayerTypes)> f{
            "?GetGoldFromMonopolies@Manager@Economic@Game@GameCore@@QEBAHW4PlayerTypes@4@@Z", 0x62d5f0 };
        return f(this, a0);
    }

    // 0x62D7C0  PlayerTypes, bool) const
    int GetNumCorporations(GameCore::PlayerTypes a0, bool a1) const {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(const GameCore::Game::Economic::Manager*, GameCore::PlayerTypes, bool)> f{
            "?GetNumCorporations@Manager@Economic@Game@GameCore@@QEBAHW4PlayerTypes@4@_N@Z", 0x62d7f0 };
        return f(this, a0, a1);
    }

    // 0x62D880  PlayerTypes, bool) const
    int GetNumIndustries(GameCore::PlayerTypes a0, bool a1) const {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(const GameCore::Game::Economic::Manager*, GameCore::PlayerTypes, bool)> f{
            "?GetNumIndustries@Manager@Economic@Game@GameCore@@QEBAHW4PlayerTypes@4@_N@Z", 0x62d8b0 };
        return f(this, a0, a1);
    }

    // 0x62DD20  PlayerTypes) const
    int GetTourismFromMonopolies(GameCore::PlayerTypes a0) const {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(const GameCore::Game::Economic::Manager*, GameCore::PlayerTypes)> f{
            "?GetTourismFromMonopolies@Manager@Economic@Game@GameCore@@QEBAHW4PlayerTypes@4@@Z", 0x62dd50 };
        return f(this, a0);
    }

    // 0x62DED0  ResourceTypes)
    bool GrantRandomProduct(GameCore::PlayerTypes a0, GameCore::City::Instance* a1, GameCore::ResourceTypes a2) {
        static Civ6SDK::GameCoreFunction<bool(__fastcall*)(GameCore::Game::Economic::Manager*, GameCore::PlayerTypes, GameCore::City::Instance*, GameCore::ResourceTypes)> f{
            "?GrantRandomProduct@Manager@Economic@Game@GameCore@@QEAA_NW4PlayerTypes@4@PEAVInstance@City@4@W4ResourceTypes@4@@Z", 0x62df00 };
        return f(this, a0, a1, a2);
    }

    // 0x62E550  PlayerTypes) const
    bool HasAvailableBuildingForProduct(GameCore::PlayerTypes a0) const {
        static Civ6SDK::GameCoreFunction<bool(__fastcall*)(const GameCore::Game::Economic::Manager*, GameCore::PlayerTypes)> f{
            "?HasAvailableBuildingForProduct@Manager@Economic@Game@GameCore@@QEBA_NW4PlayerTypes@4@@Z", 0x62e580 };
        return f(this, a0);
    }

    // 0x62E5F0  ResourceTypes) const
    bool HasResourceMonopolyOf(GameCore::PlayerTypes a0, GameCore::ResourceTypes a1) const {
        static Civ6SDK::GameCoreFunction<bool(__fastcall*)(const GameCore::Game::Economic::Manager*, GameCore::PlayerTypes, GameCore::ResourceTypes)> f{
            "?HasResourceMonopolyOf@Manager@Economic@Game@GameCore@@QEBA_NW4PlayerTypes@4@W4ResourceTypes@4@@Z", 0x62e620 };
        return f(this, a0, a1);
    }

    // 0x62E810  IsActive(void) const
    bool IsActive() const {
        static Civ6SDK::GameCoreFunction<bool(__fastcall*)(const GameCore::Game::Economic::Manager*)> f{
            "?IsActive@Manager@Economic@Game@GameCore@@QEBA_NXZ", 0x62e810 };
        return f(this);
    }

    // 0x62E800  PlayerTypes) const
    bool IsAllowedToUse(GameCore::PlayerTypes a0) const {
        static Civ6SDK::GameCoreFunction<bool(__fastcall*)(const GameCore::Game::Economic::Manager*, GameCore::PlayerTypes)> f{
            "?IsAllowedToUse@Manager@Economic@Game@GameCore@@QEBA_NW4PlayerTypes@4@@Z", 0x62e830 };
        return f(this, a0);
    }

    // 0x62E8B0  CityTransferTypes)
    void OnCityTransferred(GameCore::City::Instance const* a0, GameCore::PlayerTypes a1, GameCore::CityTransferTypes a2) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Game::Economic::Manager*, GameCore::City::Instance const*, GameCore::PlayerTypes, GameCore::CityTransferTypes)> f{
            "?OnCityTransferred@Manager@Economic@Game@GameCore@@QEAAXPEBVInstance@City@4@W4PlayerTypes@4@W4CityTransferTypes@4@@Z", 0x62e8e0 };
        f(this, a0, a1, a2);
    }

    // 0x62F020  ImprovementTypes, bool)
    void OnImprovementDestroyed(GameCore::Map::Plot::Instance* a0, GameCore::PlayerTypes a1, GameCore::ImprovementTypes a2, bool a3) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Game::Economic::Manager*, GameCore::Map::Plot::Instance*, GameCore::PlayerTypes, GameCore::ImprovementTypes, bool)> f{
            "?OnImprovementDestroyed@Manager@Economic@Game@GameCore@@QEAAXPEAVInstance@Plot@Map@4@W4PlayerTypes@4@W4ImprovementTypes@4@_N@Z", 0x62f050 };
        f(this, a0, a1, a2, a3);
    }

    // 0x62F110  Instance const *)
    void OnImprovementDestroyedByUnit(GameCore::ImprovementTypes a0, GameCore::Unit::Instance const* a1) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Game::Economic::Manager*, GameCore::ImprovementTypes, GameCore::Unit::Instance const*)> f{
            "?OnImprovementDestroyedByUnit@Manager@Economic@Game@GameCore@@QEAAXW4ImprovementTypes@4@PEBVInstance@Unit@4@@Z", 0x62f140 };
        f(this, a0, a1);
    }

    // 0x62F250  ImprovementTypes)
    void OnImprovementPillaged(GameCore::Map::Plot::Instance* a0, GameCore::ImprovementTypes a1) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Game::Economic::Manager*, GameCore::Map::Plot::Instance*, GameCore::ImprovementTypes)> f{
            "?OnImprovementPillaged@Manager@Economic@Game@GameCore@@QEAAXPEAVInstance@Plot@Map@4@W4ImprovementTypes@4@@Z", 0x62f280 };
        f(this, a0, a1);
    }

    // 0x62F340  ImprovementTypes)
    void OnImprovementRepaired(GameCore::Map::Plot::Instance* a0, GameCore::ImprovementTypes a1) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Game::Economic::Manager*, GameCore::Map::Plot::Instance*, GameCore::ImprovementTypes)> f{
            "?OnImprovementRepaired@Manager@Economic@Game@GameCore@@QEAAXPEAVInstance@Plot@Map@4@W4ImprovementTypes@4@@Z", 0x62f370 };
        f(this, a0, a1);
    }

    // 0x62F430  ResourceTypes)
    void OnResourceVisibilityChanged(GameCore::Player::Instance* a0, GameCore::ResourceTypes a1) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Game::Economic::Manager*, GameCore::Player::Instance*, GameCore::ResourceTypes)> f{
            "?OnResourceVisibilityChanged@Manager@Economic@Game@GameCore@@QEAAXPEAVInstance@Player@4@W4ResourceTypes@4@@Z", 0x62f460 };
        f(this, a0, a1);
    }

    // 0x62F470  TechTypes)
    void OnTechResearched(GameCore::Player::Instance* a0, GameCore::TechTypes a1) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Game::Economic::Manager*, GameCore::Player::Instance*, GameCore::TechTypes)> f{
            "?OnTechResearched@Manager@Economic@Game@GameCore@@QEAAXPEAVInstance@Player@4@W4TechTypes@4@@Z", 0x62f4a0 };
        f(this, a0, a1);
    }

    // 0x62FD60  Reset(void)
    void Reset() {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Game::Economic::Manager*)> f{
            "?Reset@Manager@Economic@Game@GameCore@@UEAAXXZ", 0x62fd60 };
        f(this);
    }

    // 0x630170  SubscribeToSignals(void)
    void SubscribeToSignals() {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Game::Economic::Manager*)> f{
            "?SubscribeToSignals@Manager@Economic@Game@GameCore@@QEAAXXZ", 0x630170 };
        f(this);
    }

    // 0x630690  Uninitialize(void)
    void Uninitialize() {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Game::Economic::Manager*)> f{
            "?Uninitialize@Manager@Economic@Game@GameCore@@UEAAXXZ", 0x630690 };
        f(this);
    }

    // 0x630760  UnsubscribeFromSignals(void)
    void UnsubscribeFromSignals() {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Game::Economic::Manager*)> f{
            "?UnsubscribeFromSignals@Manager@Economic@Game@GameCore@@QEAAXXZ", 0x630760 };
        f(this);
    }
};

}  // namespace GameCore::Game::Economic
