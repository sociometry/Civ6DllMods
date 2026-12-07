#pragma once
// ============================================================================
// Civ6SDK/GameCore/Namespace/Types.h
//
// GameCore::Types —— 枚举 <-> 字符串的官方换算表（139 个重载）。
//
// ---------------------------------------------------------------------------
// 这是什么
// ---------------------------------------------------------------------------
// 引擎为每个业务枚举都提供了一个 GetName / GetDisplayName / GetIndex 重载：
//
//     const char* GetDisplayName(TechTypes)   -> "TECH_POTTERY"
//     int         GetIndex(CivicTypes)        -> 5
//     unsigned    GetHash(UnitTypes)          -> FNV 哈希
//
// 这些字符串就是 SQL 里的类型名（TECH_* / CIVIC_* / UNIT_* ...），
// 也是插件打日志、做 UI、写调试信息时最常用的东西。
//
// ---------------------------------------------------------------------------
// 用法
// ---------------------------------------------------------------------------
// 这是命名空间不是类，直接调：
//
//     GameCore::Types::GetDisplayName(GameCore::TechTypes::TechPottery)
//
// 签名来自 GameCore_XP2_FinalRelease.map，用 tools/rva_to_symbol.exe
// 确认在 Loader 符号库中存在（139/139 全部可解析）。
// ============================================================================

#include "Civ6SDK/GameCore/Entities/Common.h"

// 参数里出现的、不在 Entities/Common.h 里的枚举。
// 只声明不定义 —— 只用于传参，不需要知道取值。
namespace GameCore {
namespace AI {
enum AiEvent : int;
enum AiScoutUseType : int;
enum AiTargetType : int;
enum CitySettlementPreferences : int;
enum CitySiteConditions : int;
enum DiplomaticActions : int;
enum DiplomaticStates : int;
enum MoveType : int;
}  // namespace AI

namespace AI {
namespace BehaviorTree {
enum NODE_TYPE : int;
}  // namespace BehaviorTree
}  // namespace AI
namespace Types {

    // 0x1AF640  GetDisplayName(AllianceTypes)
    inline char const * GetDisplayName(GameCore::AllianceTypes a0) {
        static Civ6SDK::GameCoreFunction<char const *(__fastcall*)(GameCore::AllianceTypes)> f{
            "?GetDisplayName@Types@GameCore@@YAPEBDW4AllianceTypes@2@@Z", 0x1af640 };
        return f(a0);
    }

    // 0x1AF6B0  GetDisplayName(BeliefTypes)
    inline char const * GetDisplayName(GameCore::BeliefTypes a0) {
        static Civ6SDK::GameCoreFunction<char const *(__fastcall*)(GameCore::BeliefTypes)> f{
            "?GetDisplayName@Types@GameCore@@YAPEBDW4BeliefTypes@2@@Z", 0x1af6b0 };
        return f(a0);
    }

    // 0x1AF720  GetDisplayName(BuildingTypes)
    inline char const * GetDisplayName(GameCore::BuildingTypes a0) {
        static Civ6SDK::GameCoreFunction<char const *(__fastcall*)(GameCore::BuildingTypes)> f{
            "?GetDisplayName@Types@GameCore@@YAPEBDW4BuildingTypes@2@@Z", 0x1af720 };
        return f(a0);
    }

    // 0x1AF790  GetDisplayName(CivicTypes)
    inline char const * GetDisplayName(GameCore::CivicTypes a0) {
        static Civ6SDK::GameCoreFunction<char const *(__fastcall*)(GameCore::CivicTypes)> f{
            "?GetDisplayName@Types@GameCore@@YAPEBDW4CivicTypes@2@@Z", 0x1af790 };
        return f(a0);
    }

    // 0x1AF800  GetDisplayName(DiplomaticActions)
    inline char const * GetDisplayName(GameCore::AI::DiplomaticActions a0) {
        static Civ6SDK::GameCoreFunction<char const *(__fastcall*)(GameCore::AI::DiplomaticActions)> f{
            "?GetDisplayName@Types@GameCore@@YAPEBDW4DiplomaticActions@AI@2@@Z", 0x1af800 };
        return f(a0);
    }

    // 0x1AF870  GetDisplayName(DistrictTypes)
    inline char const * GetDisplayName(GameCore::DistrictTypes a0) {
        static Civ6SDK::GameCoreFunction<char const *(__fastcall*)(GameCore::DistrictTypes)> f{
            "?GetDisplayName@Types@GameCore@@YAPEBDW4DistrictTypes@2@@Z", 0x1af870 };
        return f(a0);
    }

    // 0x1AF8D0  GetDisplayName(EraTypes)
    inline char const * GetDisplayName(GameCore::EraTypes a0) {
        static Civ6SDK::GameCoreFunction<char const *(__fastcall*)(GameCore::EraTypes)> f{
            "?GetDisplayName@Types@GameCore@@YAPEBDW4EraTypes@2@@Z", 0x1af8d0 };
        return f(a0);
    }

    // 0x1AF940  GetDisplayName(FeatureTypes)
    inline char const * GetDisplayName(GameCore::FeatureTypes a0) {
        static Civ6SDK::GameCoreFunction<char const *(__fastcall*)(GameCore::FeatureTypes)> f{
            "?GetDisplayName@Types@GameCore@@YAPEBDW4FeatureTypes@2@@Z", 0x1af940 };
        return f(a0);
    }

    // 0x1AF9B0  GetDisplayName(GameSpeedTypes)
    inline char const * GetDisplayName(GameCore::GameSpeedTypes a0) {
        static Civ6SDK::GameCoreFunction<char const *(__fastcall*)(GameCore::GameSpeedTypes)> f{
            "?GetDisplayName@Types@GameCore@@YAPEBDW4GameSpeedTypes@2@@Z", 0x1af9b0 };
        return f(a0);
    }

    // 0x1AFA20  GetDisplayName(GovernmentTypes)
    inline char const * GetDisplayName(GameCore::GovernmentTypes a0) {
        static Civ6SDK::GameCoreFunction<char const *(__fastcall*)(GameCore::GovernmentTypes)> f{
            "?GetDisplayName@Types@GameCore@@YAPEBDW4GovernmentTypes@2@@Z", 0x1afa20 };
        return f(a0);
    }

    // 0x1AFA90  GetDisplayName(GreatPersonIndividualTypes)
    inline char const * GetDisplayName(GameCore::GreatPersonIndividualTypes a0) {
        static Civ6SDK::GameCoreFunction<char const *(__fastcall*)(GameCore::GreatPersonIndividualTypes)> f{
            "?GetDisplayName@Types@GameCore@@YAPEBDW4GreatPersonIndividualTypes@2@@Z", 0x1afa90 };
        return f(a0);
    }

    // 0x1AFAF0  GetDisplayName(GreatWorkTypes)
    inline char const * GetDisplayName(GameCore::GreatWorkTypes a0) {
        static Civ6SDK::GameCoreFunction<char const *(__fastcall*)(GameCore::GreatWorkTypes)> f{
            "?GetDisplayName@Types@GameCore@@YAPEBDW4GreatWorkTypes@2@@Z", 0x1afaf0 };
        return f(a0);
    }

    // 0x1AFB60  GetDisplayName(HandicapTypes)
    inline char const * GetDisplayName(GameCore::HandicapTypes a0) {
        static Civ6SDK::GameCoreFunction<char const *(__fastcall*)(GameCore::HandicapTypes)> f{
            "?GetDisplayName@Types@GameCore@@YAPEBDW4HandicapTypes@2@@Z", 0x1afb60 };
        return f(a0);
    }

    // 0x1AFBD0  GetDisplayName(ImprovementTypes)
    inline char const * GetDisplayName(GameCore::ImprovementTypes a0) {
        static Civ6SDK::GameCoreFunction<char const *(__fastcall*)(GameCore::ImprovementTypes)> f{
            "?GetDisplayName@Types@GameCore@@YAPEBDW4ImprovementTypes@2@@Z", 0x1afbd0 };
        return f(a0);
    }

    // 0x1AFC30  GetDisplayName(MapSizeTypes)
    inline char const * GetDisplayName(GameCore::MapSizeTypes a0) {
        static Civ6SDK::GameCoreFunction<char const *(__fastcall*)(GameCore::MapSizeTypes)> f{
            "?GetDisplayName@Types@GameCore@@YAPEBDW4MapSizeTypes@2@@Z", 0x1afc30 };
        return f(a0);
    }

    // 0x1AFCA0  GetDisplayName(ReligionTypes)
    inline char const * GetDisplayName(GameCore::ReligionTypes a0) {
        static Civ6SDK::GameCoreFunction<char const *(__fastcall*)(GameCore::ReligionTypes)> f{
            "?GetDisplayName@Types@GameCore@@YAPEBDW4ReligionTypes@2@@Z", 0x1afca0 };
        return f(a0);
    }

    // 0x1AFD10  GetDisplayName(ResourceTypes)
    inline char const * GetDisplayName(GameCore::ResourceTypes a0) {
        static Civ6SDK::GameCoreFunction<char const *(__fastcall*)(GameCore::ResourceTypes)> f{
            "?GetDisplayName@Types@GameCore@@YAPEBDW4ResourceTypes@2@@Z", 0x1afd10 };
        return f(a0);
    }

    // 0x1AFD80  GetDisplayName(TechTypes)
    inline char const * GetDisplayName(GameCore::TechTypes a0) {
        static Civ6SDK::GameCoreFunction<char const *(__fastcall*)(GameCore::TechTypes)> f{
            "?GetDisplayName@Types@GameCore@@YAPEBDW4TechTypes@2@@Z", 0x1afd80 };
        return f(a0);
    }

    // 0x1AFDF0  GetDisplayName(UnitPromotionTypes)
    inline char const * GetDisplayName(GameCore::UnitPromotionTypes a0) {
        static Civ6SDK::GameCoreFunction<char const *(__fastcall*)(GameCore::UnitPromotionTypes)> f{
            "?GetDisplayName@Types@GameCore@@YAPEBDW4UnitPromotionTypes@2@@Z", 0x1afdf0 };
        return f(a0);
    }

    // 0x1AFE60  GetDisplayName(UnitTypes)
    inline char const * GetDisplayName(GameCore::UnitTypes a0) {
        static Civ6SDK::GameCoreFunction<char const *(__fastcall*)(GameCore::UnitTypes)> f{
            "?GetDisplayName@Types@GameCore@@YAPEBDW4UnitTypes@2@@Z", 0x1afe60 };
        return f(a0);
    }

    // 0x1AFEC0  GetDisplayName(VictoryTypes)
    inline char const * GetDisplayName(GameCore::VictoryTypes a0) {
        static Civ6SDK::GameCoreFunction<char const *(__fastcall*)(GameCore::VictoryTypes)> f{
            "?GetDisplayName@Types@GameCore@@YAPEBDW4VictoryTypes@2@@Z", 0x1afec0 };
        return f(a0);
    }

    // 0x1AFF30  GetHash(BuildingTypes)
    inline unsigned int GetHash(GameCore::BuildingTypes a0) {
        static Civ6SDK::GameCoreFunction<unsigned int(__fastcall*)(GameCore::BuildingTypes)> f{
            "?GetHash@Types@GameCore@@YAIW4BuildingTypes@2@@Z", 0x1aff30 };
        return f(a0);
    }

    // 0x1AFF80  GetHash(CivilizationTypes)
    inline unsigned int GetHash(GameCore::CivilizationTypes a0) {
        static Civ6SDK::GameCoreFunction<unsigned int(__fastcall*)(GameCore::CivilizationTypes)> f{
            "?GetHash@Types@GameCore@@YAIW4CivilizationTypes@2@@Z", 0x1aff80 };
        return f(a0);
    }

    // 0x1AFFD0  GetHash(DiplomaticActions)
    inline unsigned int GetHash(GameCore::AI::DiplomaticActions a0) {
        static Civ6SDK::GameCoreFunction<unsigned int(__fastcall*)(GameCore::AI::DiplomaticActions)> f{
            "?GetHash@Types@GameCore@@YAIW4DiplomaticActions@AI@2@@Z", 0x1affd0 };
        return f(a0);
    }

    // 0x1B0020  GetHash(DistrictTypes)
    inline unsigned int GetHash(GameCore::DistrictTypes a0) {
        static Civ6SDK::GameCoreFunction<unsigned int(__fastcall*)(GameCore::DistrictTypes)> f{
            "?GetHash@Types@GameCore@@YAIW4DistrictTypes@2@@Z", 0x1b0020 };
        return f(a0);
    }

    // 0x1B0070  GetHash(EraTypes)
    inline unsigned int GetHash(GameCore::EraTypes a0) {
        static Civ6SDK::GameCoreFunction<unsigned int(__fastcall*)(GameCore::EraTypes)> f{
            "?GetHash@Types@GameCore@@YAIW4EraTypes@2@@Z", 0x1b0070 };
        return f(a0);
    }

    // 0x1B00C0  GetHash(FeatureTypes)
    inline unsigned int GetHash(GameCore::FeatureTypes a0) {
        static Civ6SDK::GameCoreFunction<unsigned int(__fastcall*)(GameCore::FeatureTypes)> f{
            "?GetHash@Types@GameCore@@YAIW4FeatureTypes@2@@Z", 0x1b00c0 };
        return f(a0);
    }

    // 0x1B0110  GetHash(GovernmentTypes)
    inline unsigned int GetHash(GameCore::GovernmentTypes a0) {
        static Civ6SDK::GameCoreFunction<unsigned int(__fastcall*)(GameCore::GovernmentTypes)> f{
            "?GetHash@Types@GameCore@@YAIW4GovernmentTypes@2@@Z", 0x1b0110 };
        return f(a0);
    }

    // 0x1B0160  GetHash(GovernorTypes)
    inline unsigned int GetHash(GameCore::GovernorTypes a0) {
        static Civ6SDK::GameCoreFunction<unsigned int(__fastcall*)(GameCore::GovernorTypes)> f{
            "?GetHash@Types@GameCore@@YAIW4GovernorTypes@2@@Z", 0x1b0160 };
        return f(a0);
    }

    // 0x1B01B0  GetHash(GreatPersonClassTypes)
    inline unsigned int GetHash(GameCore::GreatPersonClassTypes a0) {
        static Civ6SDK::GameCoreFunction<unsigned int(__fastcall*)(GameCore::GreatPersonClassTypes)> f{
            "?GetHash@Types@GameCore@@YAIW4GreatPersonClassTypes@2@@Z", 0x1b01b0 };
        return f(a0);
    }

    // 0x1B0200  GetHash(GreatWorkObjectTypes)
    inline unsigned int GetHash(GameCore::GreatWorkObjectTypes a0) {
        static Civ6SDK::GameCoreFunction<unsigned int(__fastcall*)(GameCore::GreatWorkObjectTypes)> f{
            "?GetHash@Types@GameCore@@YAIW4GreatWorkObjectTypes@2@@Z", 0x1b0200 };
        return f(a0);
    }

    // 0x1B0250  GetHash(HandicapTypes)
    inline unsigned int GetHash(GameCore::HandicapTypes a0) {
        static Civ6SDK::GameCoreFunction<unsigned int(__fastcall*)(GameCore::HandicapTypes)> f{
            "?GetHash@Types@GameCore@@YAIW4HandicapTypes@2@@Z", 0x1b0250 };
        return f(a0);
    }

    // 0x1B02A0  GetHash(HappinessTypes)
    inline unsigned int GetHash(GameCore::HappinessTypes a0) {
        static Civ6SDK::GameCoreFunction<unsigned int(__fastcall*)(GameCore::HappinessTypes)> f{
            "?GetHash@Types@GameCore@@YAIW4HappinessTypes@2@@Z", 0x1b02a0 };
        return f(a0);
    }

    // 0x1B02F0  GetHash(ImprovementTypes)
    inline unsigned int GetHash(GameCore::ImprovementTypes a0) {
        static Civ6SDK::GameCoreFunction<unsigned int(__fastcall*)(GameCore::ImprovementTypes)> f{
            "?GetHash@Types@GameCore@@YAIW4ImprovementTypes@2@@Z", 0x1b02f0 };
        return f(a0);
    }

    // 0x1B0340  GetHash(LeaderTypes)
    inline unsigned int GetHash(GameCore::LeaderTypes a0) {
        static Civ6SDK::GameCoreFunction<unsigned int(__fastcall*)(GameCore::LeaderTypes)> f{
            "?GetHash@Types@GameCore@@YAIW4LeaderTypes@2@@Z", 0x1b0340 };
        return f(a0);
    }

    // 0x1B0390  GetHash(MinorCivBonusTypes)
    inline unsigned int GetHash(GameCore::MinorCivBonusTypes a0) {
        static Civ6SDK::GameCoreFunction<unsigned int(__fastcall*)(GameCore::MinorCivBonusTypes)> f{
            "?GetHash@Types@GameCore@@YAIW4MinorCivBonusTypes@2@@Z", 0x1b0390 };
        return f(a0);
    }

    // 0x1B03E0  GetHash(PolicyTypes)
    inline unsigned int GetHash(GameCore::PolicyTypes a0) {
        static Civ6SDK::GameCoreFunction<unsigned int(__fastcall*)(GameCore::PolicyTypes)> f{
            "?GetHash@Types@GameCore@@YAIW4PolicyTypes@2@@Z", 0x1b03e0 };
        return f(a0);
    }

    // 0x1B0430  GetHash(ProjectTypes)
    inline unsigned int GetHash(GameCore::ProjectTypes a0) {
        static Civ6SDK::GameCoreFunction<unsigned int(__fastcall*)(GameCore::ProjectTypes)> f{
            "?GetHash@Types@GameCore@@YAIW4ProjectTypes@2@@Z", 0x1b0430 };
        return f(a0);
    }

    // 0x1B0480  GetHash(ReligionTypes)
    inline unsigned int GetHash(GameCore::ReligionTypes a0) {
        static Civ6SDK::GameCoreFunction<unsigned int(__fastcall*)(GameCore::ReligionTypes)> f{
            "?GetHash@Types@GameCore@@YAIW4ReligionTypes@2@@Z", 0x1b0480 };
        return f(a0);
    }

    // 0x1B04D0  GetHash(ResourceTypes)
    inline unsigned int GetHash(GameCore::ResourceTypes a0) {
        static Civ6SDK::GameCoreFunction<unsigned int(__fastcall*)(GameCore::ResourceTypes)> f{
            "?GetHash@Types@GameCore@@YAIW4ResourceTypes@2@@Z", 0x1b04d0 };
        return f(a0);
    }

    // 0x1B0520  GetHash(SecretSocietyTypes)
    inline unsigned int GetHash(GameCore::SecretSocietyTypes a0) {
        static Civ6SDK::GameCoreFunction<unsigned int(__fastcall*)(GameCore::SecretSocietyTypes)> f{
            "?GetHash@Types@GameCore@@YAIW4SecretSocietyTypes@2@@Z", 0x1b0520 };
        return f(a0);
    }

    // 0x1B0570  GetHash(TechTypes)
    inline unsigned int GetHash(GameCore::TechTypes a0) {
        static Civ6SDK::GameCoreFunction<unsigned int(__fastcall*)(GameCore::TechTypes)> f{
            "?GetHash@Types@GameCore@@YAIW4TechTypes@2@@Z", 0x1b0570 };
        return f(a0);
    }

    // 0x1B05C0  GetHash(UnitOperationTypes)
    inline unsigned int GetHash(GameCore::UnitOperationTypes a0) {
        static Civ6SDK::GameCoreFunction<unsigned int(__fastcall*)(GameCore::UnitOperationTypes)> f{
            "?GetHash@Types@GameCore@@YAIW4UnitOperationTypes@2@@Z", 0x1b05c0 };
        return f(a0);
    }

    // 0x1B0610  GetHash(UnitPromotionClassTypes)
    inline unsigned int GetHash(GameCore::UnitPromotionClassTypes a0) {
        static Civ6SDK::GameCoreFunction<unsigned int(__fastcall*)(GameCore::UnitPromotionClassTypes)> f{
            "?GetHash@Types@GameCore@@YAIW4UnitPromotionClassTypes@2@@Z", 0x1b0610 };
        return f(a0);
    }

    // 0x1B0660  GetHash(UnitTypes)
    inline unsigned int GetHash(GameCore::UnitTypes a0) {
        static Civ6SDK::GameCoreFunction<unsigned int(__fastcall*)(GameCore::UnitTypes)> f{
            "?GetHash@Types@GameCore@@YAIW4UnitTypes@2@@Z", 0x1b0660 };
        return f(a0);
    }

    // 0x1B06B0  GetHash(VictoryTypes)
    inline unsigned int GetHash(GameCore::VictoryTypes a0) {
        static Civ6SDK::GameCoreFunction<unsigned int(__fastcall*)(GameCore::VictoryTypes)> f{
            "?GetHash@Types@GameCore@@YAIW4VictoryTypes@2@@Z", 0x1b06b0 };
        return f(a0);
    }

    // 0x1B0700  GetHash(WarTypes)
    inline unsigned int GetHash(GameCore::WarTypes a0) {
        static Civ6SDK::GameCoreFunction<unsigned int(__fastcall*)(GameCore::WarTypes)> f{
            "?GetHash@Types@GameCore@@YAIW4WarTypes@2@@Z", 0x1b0700 };
        return f(a0);
    }

    // 0x1B0750  GetHash(YieldTypes)
    inline unsigned int GetHash(GameCore::YieldTypes a0) {
        static Civ6SDK::GameCoreFunction<unsigned int(__fastcall*)(GameCore::YieldTypes)> f{
            "?GetHash@Types@GameCore@@YAIW4YieldTypes@2@@Z", 0x1b0750 };
        return f(a0);
    }

    // 0x1B07A0  GetIndex(AiEvent)
    inline GameCore::AI::AiEvent GetIndex(GameCore::AI::AiEvent a0) {
        static Civ6SDK::GameCoreFunction<GameCore::AI::AiEvent(__fastcall*)(GameCore::AI::AiEvent)> f{
            "?GetIndex@Types@GameCore@@YA?AW4AiEvent@AI@2@W4342@@Z", 0x1b07a0 };
        return f(a0);
    }

    // 0x1B07F0  GetIndex(AiScoutUseType)
    inline GameCore::AI::AiScoutUseType GetIndex(GameCore::AI::AiScoutUseType a0) {
        static Civ6SDK::GameCoreFunction<GameCore::AI::AiScoutUseType(__fastcall*)(GameCore::AI::AiScoutUseType)> f{
            "?GetIndex@Types@GameCore@@YA?AW4AiScoutUseType@AI@2@W4342@@Z", 0x1b07f0 };
        return f(a0);
    }

    // 0x1B0840  GetIndex(AiTargetType)
    inline GameCore::AI::AiTargetType GetIndex(GameCore::AI::AiTargetType a0) {
        static Civ6SDK::GameCoreFunction<GameCore::AI::AiTargetType(__fastcall*)(GameCore::AI::AiTargetType)> f{
            "?GetIndex@Types@GameCore@@YA?AW4AiTargetType@AI@2@W4342@@Z", 0x1b0840 };
        return f(a0);
    }

    // 0x1B0890  GetIndex(AllianceTypes)
    inline GameCore::AllianceTypes GetIndex(GameCore::AllianceTypes a0) {
        static Civ6SDK::GameCoreFunction<GameCore::AllianceTypes(__fastcall*)(GameCore::AllianceTypes)> f{
            "?GetIndex@Types@GameCore@@YA?AW4AllianceTypes@2@W432@@Z", 0x1b0890 };
        return f(a0);
    }

    // 0x1B08E0  GetIndex(BeliefTypes)
    inline GameCore::BeliefTypes GetIndex(GameCore::BeliefTypes a0) {
        static Civ6SDK::GameCoreFunction<GameCore::BeliefTypes(__fastcall*)(GameCore::BeliefTypes)> f{
            "?GetIndex@Types@GameCore@@YA?AW4BeliefTypes@2@W432@@Z", 0x1b08e0 };
        return f(a0);
    }

    // 0x1B0930  GetIndex(BuildingTypes)
    inline GameCore::BuildingTypes GetIndex(GameCore::BuildingTypes a0) {
        static Civ6SDK::GameCoreFunction<GameCore::BuildingTypes(__fastcall*)(GameCore::BuildingTypes)> f{
            "?GetIndex@Types@GameCore@@YA?AW4BuildingTypes@2@W432@@Z", 0x1b0930 };
        return f(a0);
    }

    // 0x1B0980  GetIndex(CitySettlementPreferences)
    inline GameCore::AI::CitySettlementPreferences GetIndex(GameCore::AI::CitySettlementPreferences a0) {
        static Civ6SDK::GameCoreFunction<GameCore::AI::CitySettlementPreferences(__fastcall*)(GameCore::AI::CitySettlementPreferences)> f{
            "?GetIndex@Types@GameCore@@YA?AW4CitySettlementPreferences@AI@2@W4342@@Z", 0x1b0980 };
        return f(a0);
    }

    // 0x1B09D0  GetIndex(CitySiteConditions)
    inline GameCore::AI::CitySiteConditions GetIndex(GameCore::AI::CitySiteConditions a0) {
        static Civ6SDK::GameCoreFunction<GameCore::AI::CitySiteConditions(__fastcall*)(GameCore::AI::CitySiteConditions)> f{
            "?GetIndex@Types@GameCore@@YA?AW4CitySiteConditions@AI@2@W4342@@Z", 0x1b09d0 };
        return f(a0);
    }

    // 0x1B0A20  GetIndex(CivicTypes)
    inline GameCore::CivicTypes GetIndex(GameCore::CivicTypes a0) {
        static Civ6SDK::GameCoreFunction<GameCore::CivicTypes(__fastcall*)(GameCore::CivicTypes)> f{
            "?GetIndex@Types@GameCore@@YA?AW4CivicTypes@2@W432@@Z", 0x1b0a20 };
        return f(a0);
    }

    // 0x1B0A70  GetIndex(CivilizationTypes)
    inline GameCore::CivilizationTypes GetIndex(GameCore::CivilizationTypes a0) {
        static Civ6SDK::GameCoreFunction<GameCore::CivilizationTypes(__fastcall*)(GameCore::CivilizationTypes)> f{
            "?GetIndex@Types@GameCore@@YA?AW4CivilizationTypes@2@W432@@Z", 0x1b0a70 };
        return f(a0);
    }

    // 0x1B0AC0  GetIndex(CoastalLowlandTypes)
    inline GameCore::CoastalLowlandTypes GetIndex(GameCore::CoastalLowlandTypes a0) {
        static Civ6SDK::GameCoreFunction<GameCore::CoastalLowlandTypes(__fastcall*)(GameCore::CoastalLowlandTypes)> f{
            "?GetIndex@Types@GameCore@@YA?AW4CoastalLowlandTypes@2@W432@@Z", 0x1b0ac0 };
        return f(a0);
    }

    // 0x1B0B10  GetIndex(ContinentTypes)
    inline GameCore::ContinentTypes GetIndex(GameCore::ContinentTypes a0) {
        static Civ6SDK::GameCoreFunction<GameCore::ContinentTypes(__fastcall*)(GameCore::ContinentTypes)> f{
            "?GetIndex@Types@GameCore@@YA?AW4ContinentTypes@2@W432@@Z", 0x1b0b10 };
        return f(a0);
    }

    // 0x1B0B60  GetIndex(DefeatTypes)
    inline GameCore::DefeatTypes GetIndex(GameCore::DefeatTypes a0) {
        static Civ6SDK::GameCoreFunction<GameCore::DefeatTypes(__fastcall*)(GameCore::DefeatTypes)> f{
            "?GetIndex@Types@GameCore@@YA?AW4DefeatTypes@2@W432@@Z", 0x1b0b60 };
        return f(a0);
    }

    // 0x1B0BB0  GetIndex(DiplomaticActions)
    inline GameCore::AI::DiplomaticActions GetIndex(GameCore::AI::DiplomaticActions a0) {
        static Civ6SDK::GameCoreFunction<GameCore::AI::DiplomaticActions(__fastcall*)(GameCore::AI::DiplomaticActions)> f{
            "?GetIndex@Types@GameCore@@YA?AW4DiplomaticActions@AI@2@W4342@@Z", 0x1b0bb0 };
        return f(a0);
    }

    // 0x1B0C00  GetIndex(DiplomaticStates)
    inline GameCore::AI::DiplomaticStates GetIndex(GameCore::AI::DiplomaticStates a0) {
        static Civ6SDK::GameCoreFunction<GameCore::AI::DiplomaticStates(__fastcall*)(GameCore::AI::DiplomaticStates)> f{
            "?GetIndex@Types@GameCore@@YA?AW4DiplomaticStates@AI@2@W4342@@Z", 0x1b0c00 };
        return f(a0);
    }

    // 0x1B0C50  GetIndex(DistrictTypes)
    inline GameCore::DistrictTypes GetIndex(GameCore::DistrictTypes a0) {
        static Civ6SDK::GameCoreFunction<GameCore::DistrictTypes(__fastcall*)(GameCore::DistrictTypes)> f{
            "?GetIndex@Types@GameCore@@YA?AW4DistrictTypes@2@W432@@Z", 0x1b0c50 };
        return f(a0);
    }

    // 0x1B0CA0  GetIndex(EmergencyTypes)
    inline GameCore::EmergencyTypes GetIndex(GameCore::EmergencyTypes a0) {
        static Civ6SDK::GameCoreFunction<GameCore::EmergencyTypes(__fastcall*)(GameCore::EmergencyTypes)> f{
            "?GetIndex@Types@GameCore@@YA?AW4EmergencyTypes@2@W432@@Z", 0x1b0ca0 };
        return f(a0);
    }

    // 0x1B0CF0  GetIndex(EraTypes)
    inline GameCore::EraTypes GetIndex(GameCore::EraTypes a0) {
        static Civ6SDK::GameCoreFunction<GameCore::EraTypes(__fastcall*)(GameCore::EraTypes)> f{
            "?GetIndex@Types@GameCore@@YA?AW4EraTypes@2@W432@@Z", 0x1b0cf0 };
        return f(a0);
    }

    // 0x1B0D40  GetIndex(FeatureTypes)
    inline GameCore::FeatureTypes GetIndex(GameCore::FeatureTypes a0) {
        static Civ6SDK::GameCoreFunction<GameCore::FeatureTypes(__fastcall*)(GameCore::FeatureTypes)> f{
            "?GetIndex@Types@GameCore@@YA?AW4FeatureTypes@2@W432@@Z", 0x1b0d40 };
        return f(a0);
    }

    // 0x1B0D90  GetIndex(GameSpeedTypes)
    inline GameCore::GameSpeedTypes GetIndex(GameCore::GameSpeedTypes a0) {
        static Civ6SDK::GameCoreFunction<GameCore::GameSpeedTypes(__fastcall*)(GameCore::GameSpeedTypes)> f{
            "?GetIndex@Types@GameCore@@YA?AW4GameSpeedTypes@2@W432@@Z", 0x1b0d90 };
        return f(a0);
    }

    // 0x1B0DE0  GetIndex(GovernmentBonusTypes)
    inline GameCore::GovernmentBonusTypes GetIndex(GameCore::GovernmentBonusTypes a0) {
        static Civ6SDK::GameCoreFunction<GameCore::GovernmentBonusTypes(__fastcall*)(GameCore::GovernmentBonusTypes)> f{
            "?GetIndex@Types@GameCore@@YA?AW4GovernmentBonusTypes@2@W432@@Z", 0x1b0de0 };
        return f(a0);
    }

    // 0x1B0E30  GetIndex(GovernmentTypes)
    inline GameCore::GovernmentTypes GetIndex(GameCore::GovernmentTypes a0) {
        static Civ6SDK::GameCoreFunction<GameCore::GovernmentTypes(__fastcall*)(GameCore::GovernmentTypes)> f{
            "?GetIndex@Types@GameCore@@YA?AW4GovernmentTypes@2@W432@@Z", 0x1b0e30 };
        return f(a0);
    }

    // 0x1B0E80  GetIndex(GovernorPromotionTypes)
    inline GameCore::GovernorPromotionTypes GetIndex(GameCore::GovernorPromotionTypes a0) {
        static Civ6SDK::GameCoreFunction<GameCore::GovernorPromotionTypes(__fastcall*)(GameCore::GovernorPromotionTypes)> f{
            "?GetIndex@Types@GameCore@@YA?AW4GovernorPromotionTypes@2@W432@@Z", 0x1b0e80 };
        return f(a0);
    }

    // 0x1B0ED0  GetIndex(GovernorTypes)
    inline GameCore::GovernorTypes GetIndex(GameCore::GovernorTypes a0) {
        static Civ6SDK::GameCoreFunction<GameCore::GovernorTypes(__fastcall*)(GameCore::GovernorTypes)> f{
            "?GetIndex@Types@GameCore@@YA?AW4GovernorTypes@2@W432@@Z", 0x1b0ed0 };
        return f(a0);
    }

    // 0x1B0F20  GetIndex(GreatPersonIndividualTypes)
    inline GameCore::GreatPersonIndividualTypes GetIndex(GameCore::GreatPersonIndividualTypes a0) {
        static Civ6SDK::GameCoreFunction<GameCore::GreatPersonIndividualTypes(__fastcall*)(GameCore::GreatPersonIndividualTypes)> f{
            "?GetIndex@Types@GameCore@@YA?AW4GreatPersonIndividualTypes@2@W432@@Z", 0x1b0f20 };
        return f(a0);
    }

    // 0x1B0F70  GetIndex(GreatWorkObjectTypes)
    inline GameCore::GreatWorkObjectTypes GetIndex(GameCore::GreatWorkObjectTypes a0) {
        static Civ6SDK::GameCoreFunction<GameCore::GreatWorkObjectTypes(__fastcall*)(GameCore::GreatWorkObjectTypes)> f{
            "?GetIndex@Types@GameCore@@YA?AW4GreatWorkObjectTypes@2@W432@@Z", 0x1b0f70 };
        return f(a0);
    }

    // 0x1B0FC0  GetIndex(GreatWorkSlotTypes)
    inline GameCore::GreatWorkSlotTypes GetIndex(GameCore::GreatWorkSlotTypes a0) {
        static Civ6SDK::GameCoreFunction<GameCore::GreatWorkSlotTypes(__fastcall*)(GameCore::GreatWorkSlotTypes)> f{
            "?GetIndex@Types@GameCore@@YA?AW4GreatWorkSlotTypes@2@W432@@Z", 0x1b0fc0 };
        return f(a0);
    }

    // 0x1B1010  GetIndex(HandicapTypes)
    inline GameCore::HandicapTypes GetIndex(GameCore::HandicapTypes a0) {
        static Civ6SDK::GameCoreFunction<GameCore::HandicapTypes(__fastcall*)(GameCore::HandicapTypes)> f{
            "?GetIndex@Types@GameCore@@YA?AW4HandicapTypes@2@W432@@Z", 0x1b1010 };
        return f(a0);
    }

    // 0x1B1060  GetIndex(HeroClassTypes)
    inline GameCore::HeroClassTypes GetIndex(GameCore::HeroClassTypes a0) {
        static Civ6SDK::GameCoreFunction<GameCore::HeroClassTypes(__fastcall*)(GameCore::HeroClassTypes)> f{
            "?GetIndex@Types@GameCore@@YA?AW4HeroClassTypes@2@W432@@Z", 0x1b1060 };
        return f(a0);
    }

    // 0x1B10B0  GetIndex(ImprovementTypes)
    inline GameCore::ImprovementTypes GetIndex(GameCore::ImprovementTypes a0) {
        static Civ6SDK::GameCoreFunction<GameCore::ImprovementTypes(__fastcall*)(GameCore::ImprovementTypes)> f{
            "?GetIndex@Types@GameCore@@YA?AW4ImprovementTypes@2@W432@@Z", 0x1b10b0 };
        return f(a0);
    }

    // 0x1B1100  GetIndex(LeaderTypes)
    inline GameCore::LeaderTypes GetIndex(GameCore::LeaderTypes a0) {
        static Civ6SDK::GameCoreFunction<GameCore::LeaderTypes(__fastcall*)(GameCore::LeaderTypes)> f{
            "?GetIndex@Types@GameCore@@YA?AW4LeaderTypes@2@W432@@Z", 0x1b1100 };
        return f(a0);
    }

    // 0x1B1150  GetIndex(MapSizeTypes)
    inline GameCore::MapSizeTypes GetIndex(GameCore::MapSizeTypes a0) {
        static Civ6SDK::GameCoreFunction<GameCore::MapSizeTypes(__fastcall*)(GameCore::MapSizeTypes)> f{
            "?GetIndex@Types@GameCore@@YA?AW4MapSizeTypes@2@W432@@Z", 0x1b1150 };
        return f(a0);
    }

    // 0x1B11A0  GetIndex(MoveType)
    inline GameCore::AI::MoveType GetIndex(GameCore::AI::MoveType a0) {
        static Civ6SDK::GameCoreFunction<GameCore::AI::MoveType(__fastcall*)(GameCore::AI::MoveType)> f{
            "?GetIndex@Types@GameCore@@YA?AW4MoveType@AI@2@W4342@@Z", 0x1b11a0 };
        return f(a0);
    }

    // 0x1B11F0  GetIndex(NODE_TYPE)
    inline GameCore::AI::BehaviorTree::NODE_TYPE GetIndex(GameCore::AI::BehaviorTree::NODE_TYPE a0) {
        static Civ6SDK::GameCoreFunction<GameCore::AI::BehaviorTree::NODE_TYPE(__fastcall*)(GameCore::AI::BehaviorTree::NODE_TYPE)> f{
            "?GetIndex@Types@GameCore@@YA?AW4NODE_TYPE@BehaviorTree@AI@2@W43452@@Z", 0x1b11f0 };
        return f(a0);
    }

    // 0x1B1240  GetIndex(NamedRiverTypes)
    inline GameCore::NamedRiverTypes GetIndex(GameCore::NamedRiverTypes a0) {
        static Civ6SDK::GameCoreFunction<GameCore::NamedRiverTypes(__fastcall*)(GameCore::NamedRiverTypes)> f{
            "?GetIndex@Types@GameCore@@YA?AW4NamedRiverTypes@2@W432@@Z", 0x1b1240 };
        return f(a0);
    }

    // 0x1B1290  GetIndex(NamedVolcanoTypes)
    inline GameCore::NamedVolcanoTypes GetIndex(GameCore::NamedVolcanoTypes a0) {
        static Civ6SDK::GameCoreFunction<GameCore::NamedVolcanoTypes(__fastcall*)(GameCore::NamedVolcanoTypes)> f{
            "?GetIndex@Types@GameCore@@YA?AW4NamedVolcanoTypes@2@W432@@Z", 0x1b1290 };
        return f(a0);
    }

    // 0x1B12E0  GetIndex(PolicyTypes)
    inline GameCore::PolicyTypes GetIndex(GameCore::PolicyTypes a0) {
        static Civ6SDK::GameCoreFunction<GameCore::PolicyTypes(__fastcall*)(GameCore::PolicyTypes)> f{
            "?GetIndex@Types@GameCore@@YA?AW4PolicyTypes@2@W432@@Z", 0x1b12e0 };
        return f(a0);
    }

    // 0x1B1330  GetIndex(ProjectTypes)
    inline GameCore::ProjectTypes GetIndex(GameCore::ProjectTypes a0) {
        static Civ6SDK::GameCoreFunction<GameCore::ProjectTypes(__fastcall*)(GameCore::ProjectTypes)> f{
            "?GetIndex@Types@GameCore@@YA?AW4ProjectTypes@2@W432@@Z", 0x1b1330 };
        return f(a0);
    }

    // 0x1B1380  GetIndex(PseudoYieldTypes)
    inline GameCore::PseudoYieldTypes GetIndex(GameCore::PseudoYieldTypes a0) {
        static Civ6SDK::GameCoreFunction<GameCore::PseudoYieldTypes(__fastcall*)(GameCore::PseudoYieldTypes)> f{
            "?GetIndex@Types@GameCore@@YA?AW4PseudoYieldTypes@2@W432@@Z", 0x1b1380 };
        return f(a0);
    }

    // 0x1B13D0  GetIndex(QuestTypes)
    inline GameCore::QuestTypes GetIndex(GameCore::QuestTypes a0) {
        static Civ6SDK::GameCoreFunction<GameCore::QuestTypes(__fastcall*)(GameCore::QuestTypes)> f{
            "?GetIndex@Types@GameCore@@YA?AW4QuestTypes@2@W432@@Z", 0x1b13d0 };
        return f(a0);
    }

    // 0x1B1420  GetIndex(RandomEventTypes)
    inline GameCore::RandomEventTypes GetIndex(GameCore::RandomEventTypes a0) {
        static Civ6SDK::GameCoreFunction<GameCore::RandomEventTypes(__fastcall*)(GameCore::RandomEventTypes)> f{
            "?GetIndex@Types@GameCore@@YA?AW4RandomEventTypes@2@W432@@Z", 0x1b1420 };
        return f(a0);
    }

    // 0x1B1470  GetIndex(ReligionTypes)
    inline GameCore::ReligionTypes GetIndex(GameCore::ReligionTypes a0) {
        static Civ6SDK::GameCoreFunction<GameCore::ReligionTypes(__fastcall*)(GameCore::ReligionTypes)> f{
            "?GetIndex@Types@GameCore@@YA?AW4ReligionTypes@2@W432@@Z", 0x1b1470 };
        return f(a0);
    }

    // 0x1B14C0  GetIndex(ResolutionTypes)
    inline GameCore::ResolutionTypes GetIndex(GameCore::ResolutionTypes a0) {
        static Civ6SDK::GameCoreFunction<GameCore::ResolutionTypes(__fastcall*)(GameCore::ResolutionTypes)> f{
            "?GetIndex@Types@GameCore@@YA?AW4ResolutionTypes@2@W432@@Z", 0x1b14c0 };
        return f(a0);
    }

    // 0x1B1510  GetIndex(ResourceTypes)
    inline GameCore::ResourceTypes GetIndex(GameCore::ResourceTypes a0) {
        static Civ6SDK::GameCoreFunction<GameCore::ResourceTypes(__fastcall*)(GameCore::ResourceTypes)> f{
            "?GetIndex@Types@GameCore@@YA?AW4ResourceTypes@2@W432@@Z", 0x1b1510 };
        return f(a0);
    }

    // 0x1B1560  GetIndex(RouteTypes)
    inline GameCore::RouteTypes GetIndex(GameCore::RouteTypes a0) {
        static Civ6SDK::GameCoreFunction<GameCore::RouteTypes(__fastcall*)(GameCore::RouteTypes)> f{
            "?GetIndex@Types@GameCore@@YA?AW4RouteTypes@2@W432@@Z", 0x1b1560 };
        return f(a0);
    }

    // 0x1B15B0  GetIndex(SecretSocietyTypes)
    inline GameCore::SecretSocietyTypes GetIndex(GameCore::SecretSocietyTypes a0) {
        static Civ6SDK::GameCoreFunction<GameCore::SecretSocietyTypes(__fastcall*)(GameCore::SecretSocietyTypes)> f{
            "?GetIndex@Types@GameCore@@YA?AW4SecretSocietyTypes@2@W432@@Z", 0x1b15b0 };
        return f(a0);
    }

    // 0x1B1600  GetIndex(TechTypes)
    inline GameCore::TechTypes GetIndex(GameCore::TechTypes a0) {
        static Civ6SDK::GameCoreFunction<GameCore::TechTypes(__fastcall*)(GameCore::TechTypes)> f{
            "?GetIndex@Types@GameCore@@YA?AW4TechTypes@2@W432@@Z", 0x1b1600 };
        return f(a0);
    }

    // 0x1B1650  GetIndex(TerrainClassTypes)
    inline GameCore::TerrainClassTypes GetIndex(GameCore::TerrainClassTypes a0) {
        static Civ6SDK::GameCoreFunction<GameCore::TerrainClassTypes(__fastcall*)(GameCore::TerrainClassTypes)> f{
            "?GetIndex@Types@GameCore@@YA?AW4TerrainClassTypes@2@W432@@Z", 0x1b1650 };
        return f(a0);
    }

    // 0x1B16A0  GetIndex(TerrainTypes)
    inline GameCore::TerrainTypes GetIndex(GameCore::TerrainTypes a0) {
        static Civ6SDK::GameCoreFunction<GameCore::TerrainTypes(__fastcall*)(GameCore::TerrainTypes)> f{
            "?GetIndex@Types@GameCore@@YA?AW4TerrainTypes@2@W432@@Z", 0x1b16a0 };
        return f(a0);
    }

    // 0x1B16F0  GetIndex(TurnSegmentTypes)
    inline GameCore::TurnSegmentTypes GetIndex(GameCore::TurnSegmentTypes a0) {
        static Civ6SDK::GameCoreFunction<GameCore::TurnSegmentTypes(__fastcall*)(GameCore::TurnSegmentTypes)> f{
            "?GetIndex@Types@GameCore@@YA?AW4TurnSegmentTypes@2@W432@@Z", 0x1b16f0 };
        return f(a0);
    }

    // 0x1B1740  GetIndex(UnitAbilityTypes)
    inline GameCore::UnitAbilityTypes GetIndex(GameCore::UnitAbilityTypes a0) {
        static Civ6SDK::GameCoreFunction<GameCore::UnitAbilityTypes(__fastcall*)(GameCore::UnitAbilityTypes)> f{
            "?GetIndex@Types@GameCore@@YA?AW4UnitAbilityTypes@2@W432@@Z", 0x1b1740 };
        return f(a0);
    }

    // 0x1B1790  GetIndex(UnitOperationTypes)
    inline GameCore::UnitOperationTypes GetIndex(GameCore::UnitOperationTypes a0) {
        static Civ6SDK::GameCoreFunction<GameCore::UnitOperationTypes(__fastcall*)(GameCore::UnitOperationTypes)> f{
            "?GetIndex@Types@GameCore@@YA?AW4UnitOperationTypes@2@W432@@Z", 0x1b1790 };
        return f(a0);
    }

    // 0x1B17E0  GetIndex(UnitPromotionClassTypes)
    inline GameCore::UnitPromotionClassTypes GetIndex(GameCore::UnitPromotionClassTypes a0) {
        static Civ6SDK::GameCoreFunction<GameCore::UnitPromotionClassTypes(__fastcall*)(GameCore::UnitPromotionClassTypes)> f{
            "?GetIndex@Types@GameCore@@YA?AW4UnitPromotionClassTypes@2@W432@@Z", 0x1b17e0 };
        return f(a0);
    }

    // 0x1B1830  GetIndex(UnitTypes)
    inline GameCore::UnitTypes GetIndex(GameCore::UnitTypes a0) {
        static Civ6SDK::GameCoreFunction<GameCore::UnitTypes(__fastcall*)(GameCore::UnitTypes)> f{
            "?GetIndex@Types@GameCore@@YA?AW4UnitTypes@2@W432@@Z", 0x1b1830 };
        return f(a0);
    }

    // 0x1B1880  GetIndex(VictoryTypes)
    inline GameCore::VictoryTypes GetIndex(GameCore::VictoryTypes a0) {
        static Civ6SDK::GameCoreFunction<GameCore::VictoryTypes(__fastcall*)(GameCore::VictoryTypes)> f{
            "?GetIndex@Types@GameCore@@YA?AW4VictoryTypes@2@W432@@Z", 0x1b1880 };
        return f(a0);
    }

    // 0x1B18D0  GetIndex(WMDTypes)
    inline GameCore::WMDTypes GetIndex(GameCore::WMDTypes a0) {
        static Civ6SDK::GameCoreFunction<GameCore::WMDTypes(__fastcall*)(GameCore::WMDTypes)> f{
            "?GetIndex@Types@GameCore@@YA?AW4WMDTypes@2@W432@@Z", 0x1b18d0 };
        return f(a0);
    }

    // 0x1B1920  GetIndex(YieldTypes)
    inline GameCore::YieldTypes GetIndex(GameCore::YieldTypes a0) {
        static Civ6SDK::GameCoreFunction<GameCore::YieldTypes(__fastcall*)(GameCore::YieldTypes)> f{
            "?GetIndex@Types@GameCore@@YA?AW4YieldTypes@2@W432@@Z", 0x1b1920 };
        return f(a0);
    }

    // 0x1B1970  GetName(AgendaTypes)
    inline char const * GetName(GameCore::AgendaTypes a0) {
        static Civ6SDK::GameCoreFunction<char const *(__fastcall*)(GameCore::AgendaTypes)> f{
            "?GetName@Types@GameCore@@YAPEBDW4AgendaTypes@2@@Z", 0x1b1970 };
        return f(a0);
    }

    // 0x1B19E0  GetName(AllianceTypes)
    inline char const * GetName(GameCore::AllianceTypes a0) {
        static Civ6SDK::GameCoreFunction<char const *(__fastcall*)(GameCore::AllianceTypes)> f{
            "?GetName@Types@GameCore@@YAPEBDW4AllianceTypes@2@@Z", 0x1b19e0 };
        return f(a0);
    }

    // 0x1B1A50  GetName(BeliefTypes)
    inline char const * GetName(GameCore::BeliefTypes a0) {
        static Civ6SDK::GameCoreFunction<char const *(__fastcall*)(GameCore::BeliefTypes)> f{
            "?GetName@Types@GameCore@@YAPEBDW4BeliefTypes@2@@Z", 0x1b1a50 };
        return f(a0);
    }

    // 0x1B1AC0  GetName(BuildingTypes)
    inline char const * GetName(GameCore::BuildingTypes a0) {
        static Civ6SDK::GameCoreFunction<char const *(__fastcall*)(GameCore::BuildingTypes)> f{
            "?GetName@Types@GameCore@@YAPEBDW4BuildingTypes@2@@Z", 0x1b1ac0 };
        return f(a0);
    }

    // 0x1B1B30  GetName(CivicTypes)
    inline char const * GetName(GameCore::CivicTypes a0) {
        static Civ6SDK::GameCoreFunction<char const *(__fastcall*)(GameCore::CivicTypes)> f{
            "?GetName@Types@GameCore@@YAPEBDW4CivicTypes@2@@Z", 0x1b1b30 };
        return f(a0);
    }

    // 0x1B1BA0  GetName(CivilizationLevelTypes)
    inline char const * GetName(GameCore::CivilizationLevelTypes a0) {
        static Civ6SDK::GameCoreFunction<char const *(__fastcall*)(GameCore::CivilizationLevelTypes)> f{
            "?GetName@Types@GameCore@@YAPEBDW4CivilizationLevelTypes@2@@Z", 0x1b1ba0 };
        return f(a0);
    }

    // 0x1B1C10  GetName(CivilizationTypes)
    inline char const * GetName(GameCore::CivilizationTypes a0) {
        static Civ6SDK::GameCoreFunction<char const *(__fastcall*)(GameCore::CivilizationTypes)> f{
            "?GetName@Types@GameCore@@YAPEBDW4CivilizationTypes@2@@Z", 0x1b1c10 };
        return f(a0);
    }

    // 0x1B1C80  GetName(CoastalLowlandTypes)
    inline char const * GetName(GameCore::CoastalLowlandTypes a0) {
        static Civ6SDK::GameCoreFunction<char const *(__fastcall*)(GameCore::CoastalLowlandTypes)> f{
            "?GetName@Types@GameCore@@YAPEBDW4CoastalLowlandTypes@2@@Z", 0x1b1c80 };
        return f(a0);
    }

    // 0x1B1CF0  GetName(ContinentTypes)
    inline char const * GetName(GameCore::ContinentTypes a0) {
        static Civ6SDK::GameCoreFunction<char const *(__fastcall*)(GameCore::ContinentTypes)> f{
            "?GetName@Types@GameCore@@YAPEBDW4ContinentTypes@2@@Z", 0x1b1cf0 };
        return f(a0);
    }

    // 0x1B1D60  GetName(DiplomaticActions)
    inline char const * GetName(GameCore::AI::DiplomaticActions a0) {
        static Civ6SDK::GameCoreFunction<char const *(__fastcall*)(GameCore::AI::DiplomaticActions)> f{
            "?GetName@Types@GameCore@@YAPEBDW4DiplomaticActions@AI@2@@Z", 0x1b1d60 };
        return f(a0);
    }

    // 0x1B1DD0  GetName(DistrictTypes)
    inline char const * GetName(GameCore::DistrictTypes a0) {
        static Civ6SDK::GameCoreFunction<char const *(__fastcall*)(GameCore::DistrictTypes)> f{
            "?GetName@Types@GameCore@@YAPEBDW4DistrictTypes@2@@Z", 0x1b1dd0 };
        return f(a0);
    }

    // 0x1B1E40  GetName(EraTypes)
    inline char const * GetName(GameCore::EraTypes a0) {
        static Civ6SDK::GameCoreFunction<char const *(__fastcall*)(GameCore::EraTypes)> f{
            "?GetName@Types@GameCore@@YAPEBDW4EraTypes@2@@Z", 0x1b1e40 };
        return f(a0);
    }

    // 0x1B1EB0  GetName(FeatureTypes)
    inline char const * GetName(GameCore::FeatureTypes a0) {
        static Civ6SDK::GameCoreFunction<char const *(__fastcall*)(GameCore::FeatureTypes)> f{
            "?GetName@Types@GameCore@@YAPEBDW4FeatureTypes@2@@Z", 0x1b1eb0 };
        return f(a0);
    }

    // 0x1B1F20  GetName(GameSpeedTypes)
    inline char const * GetName(GameCore::GameSpeedTypes a0) {
        static Civ6SDK::GameCoreFunction<char const *(__fastcall*)(GameCore::GameSpeedTypes)> f{
            "?GetName@Types@GameCore@@YAPEBDW4GameSpeedTypes@2@@Z", 0x1b1f20 };
        return f(a0);
    }

    // 0x1B1F90  GetName(GreatPersonIndividualTypes)
    inline char const * GetName(GameCore::GreatPersonIndividualTypes a0) {
        static Civ6SDK::GameCoreFunction<char const *(__fastcall*)(GameCore::GreatPersonIndividualTypes)> f{
            "?GetName@Types@GameCore@@YAPEBDW4GreatPersonIndividualTypes@2@@Z", 0x1b1f90 };
        return f(a0);
    }

    // 0x1B1FF0  GetName(GreatWorkTypes)
    inline char const * GetName(GameCore::GreatWorkTypes a0) {
        static Civ6SDK::GameCoreFunction<char const *(__fastcall*)(GameCore::GreatWorkTypes)> f{
            "?GetName@Types@GameCore@@YAPEBDW4GreatWorkTypes@2@@Z", 0x1b1ff0 };
        return f(a0);
    }

    // 0x1B2060  GetName(HandicapTypes)
    inline char const * GetName(GameCore::HandicapTypes a0) {
        static Civ6SDK::GameCoreFunction<char const *(__fastcall*)(GameCore::HandicapTypes)> f{
            "?GetName@Types@GameCore@@YAPEBDW4HandicapTypes@2@@Z", 0x1b2060 };
        return f(a0);
    }

    // 0x1B20D0  GetName(ImprovementTypes)
    inline char const * GetName(GameCore::ImprovementTypes a0) {
        static Civ6SDK::GameCoreFunction<char const *(__fastcall*)(GameCore::ImprovementTypes)> f{
            "?GetName@Types@GameCore@@YAPEBDW4ImprovementTypes@2@@Z", 0x1b20d0 };
        return f(a0);
    }

    // 0x1B2130  GetName(LeaderTypes)
    inline char const * GetName(GameCore::LeaderTypes a0) {
        static Civ6SDK::GameCoreFunction<char const *(__fastcall*)(GameCore::LeaderTypes)> f{
            "?GetName@Types@GameCore@@YAPEBDW4LeaderTypes@2@@Z", 0x1b2130 };
        return f(a0);
    }

    // 0x1B21A0  GetName(MapSizeTypes)
    inline char const * GetName(GameCore::MapSizeTypes a0) {
        static Civ6SDK::GameCoreFunction<char const *(__fastcall*)(GameCore::MapSizeTypes)> f{
            "?GetName@Types@GameCore@@YAPEBDW4MapSizeTypes@2@@Z", 0x1b21a0 };
        return f(a0);
    }

    // 0x1B2210  GetName(NamedRiverTypes)
    inline char const * GetName(GameCore::NamedRiverTypes a0) {
        static Civ6SDK::GameCoreFunction<char const *(__fastcall*)(GameCore::NamedRiverTypes)> f{
            "?GetName@Types@GameCore@@YAPEBDW4NamedRiverTypes@2@@Z", 0x1b2210 };
        return f(a0);
    }

    // 0x1B2280  GetName(PolicyTypes)
    inline char const * GetName(GameCore::PolicyTypes a0) {
        static Civ6SDK::GameCoreFunction<char const *(__fastcall*)(GameCore::PolicyTypes)> f{
            "?GetName@Types@GameCore@@YAPEBDW4PolicyTypes@2@@Z", 0x1b2280 };
        return f(a0);
    }

    // 0x1B22F0  GetName(ProjectTypes)
    inline char const * GetName(GameCore::ProjectTypes a0) {
        static Civ6SDK::GameCoreFunction<char const *(__fastcall*)(GameCore::ProjectTypes)> f{
            "?GetName@Types@GameCore@@YAPEBDW4ProjectTypes@2@@Z", 0x1b22f0 };
        return f(a0);
    }

    // 0x1B2360  GetName(RandomEventTypes)
    inline char const * GetName(GameCore::RandomEventTypes a0) {
        static Civ6SDK::GameCoreFunction<char const *(__fastcall*)(GameCore::RandomEventTypes)> f{
            "?GetName@Types@GameCore@@YAPEBDW4RandomEventTypes@2@@Z", 0x1b2360 };
        return f(a0);
    }

    // 0x1B23D0  GetName(ReligionTypes)
    inline char const * GetName(GameCore::ReligionTypes a0) {
        static Civ6SDK::GameCoreFunction<char const *(__fastcall*)(GameCore::ReligionTypes)> f{
            "?GetName@Types@GameCore@@YAPEBDW4ReligionTypes@2@@Z", 0x1b23d0 };
        return f(a0);
    }

    // 0x1B2440  GetName(ResourceTypes)
    inline char const * GetName(GameCore::ResourceTypes a0) {
        static Civ6SDK::GameCoreFunction<char const *(__fastcall*)(GameCore::ResourceTypes)> f{
            "?GetName@Types@GameCore@@YAPEBDW4ResourceTypes@2@@Z", 0x1b2440 };
        return f(a0);
    }

    // 0x1B24B0  GetName(RouteTypes)
    inline char const * GetName(GameCore::RouteTypes a0) {
        static Civ6SDK::GameCoreFunction<char const *(__fastcall*)(GameCore::RouteTypes)> f{
            "?GetName@Types@GameCore@@YAPEBDW4RouteTypes@2@@Z", 0x1b24b0 };
        return f(a0);
    }

    // 0x1B2520  GetName(TechTypes)
    inline char const * GetName(GameCore::TechTypes a0) {
        static Civ6SDK::GameCoreFunction<char const *(__fastcall*)(GameCore::TechTypes)> f{
            "?GetName@Types@GameCore@@YAPEBDW4TechTypes@2@@Z", 0x1b2520 };
        return f(a0);
    }

    // 0x1B2590  GetName(TerrainTypes)
    inline char const * GetName(GameCore::TerrainTypes a0) {
        static Civ6SDK::GameCoreFunction<char const *(__fastcall*)(GameCore::TerrainTypes)> f{
            "?GetName@Types@GameCore@@YAPEBDW4TerrainTypes@2@@Z", 0x1b2590 };
        return f(a0);
    }

    // 0x1B2600  GetName(UnitOperationTypes)
    inline char const * GetName(GameCore::UnitOperationTypes a0) {
        static Civ6SDK::GameCoreFunction<char const *(__fastcall*)(GameCore::UnitOperationTypes)> f{
            "?GetName@Types@GameCore@@YAPEBDW4UnitOperationTypes@2@@Z", 0x1b2600 };
        return f(a0);
    }

    // 0x1B2670  GetName(UnitTypes)
    inline char const * GetName(GameCore::UnitTypes a0) {
        static Civ6SDK::GameCoreFunction<char const *(__fastcall*)(GameCore::UnitTypes)> f{
            "?GetName@Types@GameCore@@YAPEBDW4UnitTypes@2@@Z", 0x1b2670 };
        return f(a0);
    }

    // 0x1B26D0  GetName(VictoryTypes)
    inline char const * GetName(GameCore::VictoryTypes a0) {
        static Civ6SDK::GameCoreFunction<char const *(__fastcall*)(GameCore::VictoryTypes)> f{
            "?GetName@Types@GameCore@@YAPEBDW4VictoryTypes@2@@Z", 0x1b26d0 };
        return f(a0);
    }

    // 0x1B2740  GetName(WMDTypes)
    inline char const * GetName(GameCore::WMDTypes a0) {
        static Civ6SDK::GameCoreFunction<char const *(__fastcall*)(GameCore::WMDTypes)> f{
            "?GetName@Types@GameCore@@YAPEBDW4WMDTypes@2@@Z", 0x1b2740 };
        return f(a0);
    }

    // 0x1B27B0  GetName(YieldTypes)
    inline char const * GetName(GameCore::YieldTypes a0) {
        static Civ6SDK::GameCoreFunction<char const *(__fastcall*)(GameCore::YieldTypes)> f{
            "?GetName@Types@GameCore@@YAPEBDW4YieldTypes@2@@Z", 0x1b27b0 };
        return f(a0);
    }
}  // namespace Types
}  // namespace GameCore