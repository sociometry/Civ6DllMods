#pragma once
// ============================================================================
// Civ6SDK/GameCore/Entities/GameSummary.h
//
// GameCore::GameSummary::Instance —— 对局总结（计分/统计）
//
// 签名来自 GameCore_XP2_FinalRelease.map，用 tools/rva_to_symbol.exe
// 确认在 Loader 符号库中存在。只收两者都有的。
// ============================================================================

#include "Civ6SDK/GameCore/Entities/Common.h"

struct lua_State;

namespace GameCore::GameSummary {

class Instance {
public:
    // 0x249460  Instance const &)
    void GatherPerTurnPlayerStatistics(unsigned int a0, GameCore::Player::Instance const& a1) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::GameSummary::Instance*, unsigned int, GameCore::Player::Instance const&)> f{
            "?GatherPerTurnPlayerStatistics@Instance@GameSummary@GameCore@@IEAAXIAEBV1Player@3@@Z", 0x249440 };
        f(this, a0, a1);
    }

    // 0x2495C0  GatherPerTurnStatistics(unsigned int)
    void GatherPerTurnStatistics(unsigned int a0) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::GameSummary::Instance*, unsigned int)> f{
            "?GatherPerTurnStatistics@Instance@GameSummary@GameCore@@IEAAXI@Z", 0x2495c0 };
        f(this, a0);
    }

    // 0x249660  Instance const &)
    int GetCityObjectId(GameCore::City::Instance const& a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(GameCore::GameSummary::Instance*, GameCore::City::Instance const&)> f{
            "?GetCityObjectId@Instance@GameSummary@GameCore@@QEAAHAEBV1City@3@@Z", 0x249640 };
        return f(this, a0);
    }

    // 0x249760  PlayerTypes)
    int GetPlayerObjectId(GameCore::PlayerTypes a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(GameCore::GameSummary::Instance*, GameCore::PlayerTypes)> f{
            "?GetPlayerObjectId@Instance@GameSummary@GameCore@@QEAAHW4PlayerTypes@3@@Z", 0x249740 };
        return f(this, a0);
    }

    // 0x249820  ReligionTypes)
    int GetReligionObjectId(GameCore::ReligionTypes a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(GameCore::GameSummary::Instance*, GameCore::ReligionTypes)> f{
            "?GetReligionObjectId@Instance@GameSummary@GameCore@@QEAAHW4ReligionTypes@3@@Z", 0x249800 };
        return f(this, a0);
    }

    // 0x2499B0  Initialize(void)
    void Initialize() {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::GameSummary::Instance*)> f{
            "?Initialize@Instance@GameSummary@GameCore@@QEAAXXZ", 0x2499b0 };
        f(this);
    }

    // 0x249F50  InitializeExistingGame(void)
    void InitializeExistingGame() {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::GameSummary::Instance*)> f{
            "?InitializeExistingGame@Instance@GameSummary@GameCore@@QEAAXXZ", 0x249f50 };
        f(this);
    }

    // 0x249FE0  InternalUpdateDataSetReferences(bool)
    void InternalUpdateDataSetReferences(bool a0) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::GameSummary::Instance*, bool)> f{
            "?InternalUpdateDataSetReferences@Instance@GameSummary@GameCore@@IEAAX_N@Z", 0x249fe0 };
        f(this, a0);
    }

    // 0x24B5F0  BuildingTypes, int, bool)
    void OnBuildingConstructed(GameCore::City::Instance* a0, GameCore::BuildingTypes a1, int a2, bool a3) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::GameSummary::Instance*, GameCore::City::Instance*, GameCore::BuildingTypes, int, bool)> f{
            "?OnBuildingConstructed@Instance@GameSummary@GameCore@@IEAAXPEAV1City@3@W4BuildingTypes@3@H_N@Z", 0x24b5d0 };
        f(this, a0, a1, a2, a3);
    }

    // 0x24B6D0  Instance const *)
    void OnCityConquered(GameCore::PlayerTypes a0, GameCore::City::Instance const* a1) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::GameSummary::Instance*, GameCore::PlayerTypes, GameCore::City::Instance const*)> f{
            "?OnCityConquered@Instance@GameSummary@GameCore@@IEAAXW4PlayerTypes@3@PEBV1City@3@@Z", 0x24b6b0 };
        f(this, a0, a1);
    }

    // 0x24B770  Instance const &)
    void OnCityNameChanged(GameCore::City::Instance const& a0) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::GameSummary::Instance*, GameCore::City::Instance const&)> f{
            "?OnCityNameChanged@Instance@GameSummary@GameCore@@IEAAXAEBV1City@3@@Z", 0x24b750 };
        f(this, a0);
    }

    // 0x24BA10  Instance *)
    void OnDistrictConstructed(GameCore::District::Instance* a0) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::GameSummary::Instance*, GameCore::District::Instance*)> f{
            "?OnDistrictConstructed@Instance@GameSummary@GameCore@@IEAAXPEAV1District@3@@Z", 0x24b9f0 };
        f(this, a0);
    }

    // 0x24BA90  WarTypes)
    void OnWarDeclared(GameCore::Player::Instance* a0, GameCore::Player::Instance* a1, GameCore::WarTypes a2) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::GameSummary::Instance*, GameCore::Player::Instance*, GameCore::Player::Instance*, GameCore::WarTypes)> f{
            "?OnWarDeclared@Instance@GameSummary@GameCore@@IEAAXPEAV1Player@3@0W4WarTypes@3@@Z", 0x24ba70 };
        f(this, a0, a1, a2);
    }

    // 0x24BBC0  PlayerTypes, unsigned int, unsigned int) const
    Types::FixedPointT<8> SumTurnDataForPlayer(GameCore::PlayerTypes a0, unsigned int a1, unsigned int a2) const {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(const GameCore::GameSummary::Instance*, GameCore::PlayerTypes, unsigned int, unsigned int, Types::FixedPointT<8>*)> f{
            "?SumTurnDataForPlayer@Instance@GameSummary@GameCore@@QEBA?AV?$FixedPointT@$07@@W4PlayerTypes@3@II@Z", 0x24bba0 };
        Types::FixedPointT<8> out{};
        f(this, a0, a1, a2, &out);
        return out;
    }

    // 0x24BBD0  TransferDataToHallofFame(void)
    void TransferDataToHallofFame() {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::GameSummary::Instance*)> f{
            "?TransferDataToHallofFame@Instance@GameSummary@GameCore@@QEAAXXZ", 0x24bbd0 };
        f(this);
    }

    // 0x24CC00  Uninitialize(void)
    void Uninitialize() {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::GameSummary::Instance*)> f{
            "?Uninitialize@Instance@GameSummary@GameCore@@QEAAXXZ", 0x24cc00 };
        f(this);
    }
};

}  // namespace GameCore::GameSummary
