#pragma once
// ============================================================================
// Civ6SDK/GameCore/Exports/ExportsDefinitions.h
//
// GameCore::Exports::Definitions —— 按类型取定义的统一入口 —— 188/193
//
// 签名来自 GameCore_XP2_FinalRelease.map，用 tools/rva_to_symbol.exe
// 确认在 Loader 符号库中存在。只收两者都有的。
// ============================================================================

#include "Civ6SDK/GameCore/Entities/Common.h"

struct lua_State;

namespace GameCore {
namespace Exports {
class Definitions {
public:
    // 0x5919E0  Destroy()
    void Destroy() {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Exports::Definitions*)> f{
            "?Destroy@Definitions@Exports@GameCore@@MEAAXXZ", 0x5919e0 };
        f(this);
    }

    // 0x591A20  GetTypeCount_Agendas()
    unsigned int GetTypeCount_Agendas() {
        static Civ6SDK::GameCoreFunction<unsigned int(__fastcall*)(GameCore::Exports::Definitions*)> f{
            "?GetTypeCount_Agendas@Definitions@Exports@GameCore@@UEAAIXZ", 0x591a20 };
        return f(this);
    }

    // 0x591A50  GetTypeCount_Beliefs()
    unsigned int GetTypeCount_Beliefs() {
        static Civ6SDK::GameCoreFunction<unsigned int(__fastcall*)(GameCore::Exports::Definitions*)> f{
            "?GetTypeCount_Beliefs@Definitions@Exports@GameCore@@UEAAIXZ", 0x591a50 };
        return f(this);
    }

    // 0x591A80  GetTypeCount_Buildings()
    unsigned int GetTypeCount_Buildings() {
        static Civ6SDK::GameCoreFunction<unsigned int(__fastcall*)(GameCore::Exports::Definitions*)> f{
            "?GetTypeCount_Buildings@Definitions@Exports@GameCore@@UEAAIXZ", 0x591a80 };
        return f(this);
    }

    // 0x591AB0  GetTypeCount_Civics()
    unsigned int GetTypeCount_Civics() {
        static Civ6SDK::GameCoreFunction<unsigned int(__fastcall*)(GameCore::Exports::Definitions*)> f{
            "?GetTypeCount_Civics@Definitions@Exports@GameCore@@UEAAIXZ", 0x591ab0 };
        return f(this);
    }

    // 0x591AE0  GetTypeCount_Civilizations()
    unsigned int GetTypeCount_Civilizations() {
        static Civ6SDK::GameCoreFunction<unsigned int(__fastcall*)(GameCore::Exports::Definitions*)> f{
            "?GetTypeCount_Civilizations@Definitions@Exports@GameCore@@UEAAIXZ", 0x591ae0 };
        return f(this);
    }

    // 0x591B10  GetTypeCount_Continents()
    unsigned int GetTypeCount_Continents() {
        static Civ6SDK::GameCoreFunction<unsigned int(__fastcall*)(GameCore::Exports::Definitions*)> f{
            "?GetTypeCount_Continents@Definitions@Exports@GameCore@@UEAAIXZ", 0x591b10 };
        return f(this);
    }

    // 0x591B40  GetTypeCount_DealItems()
    unsigned int GetTypeCount_DealItems() {
        static Civ6SDK::GameCoreFunction<unsigned int(__fastcall*)(GameCore::Exports::Definitions*)> f{
            "?GetTypeCount_DealItems@Definitions@Exports@GameCore@@UEAAIXZ", 0x591b40 };
        return f(this);
    }

    // 0x591B70  GetTypeCount_Districts()
    unsigned int GetTypeCount_Districts() {
        static Civ6SDK::GameCoreFunction<unsigned int(__fastcall*)(GameCore::Exports::Definitions*)> f{
            "?GetTypeCount_Districts@Definitions@Exports@GameCore@@UEAAIXZ", 0x591b70 };
        return f(this);
    }

    // 0x591BA0  GetTypeCount_Eras()
    unsigned int GetTypeCount_Eras() {
        static Civ6SDK::GameCoreFunction<unsigned int(__fastcall*)(GameCore::Exports::Definitions*)> f{
            "?GetTypeCount_Eras@Definitions@Exports@GameCore@@UEAAIXZ", 0x591ba0 };
        return f(this);
    }

    // 0x591BD0  GetTypeCount_Features()
    unsigned int GetTypeCount_Features() {
        static Civ6SDK::GameCoreFunction<unsigned int(__fastcall*)(GameCore::Exports::Definitions*)> f{
            "?GetTypeCount_Features@Definitions@Exports@GameCore@@UEAAIXZ", 0x591bd0 };
        return f(this);
    }

    // 0x591C00  GetTypeCount_GameSpeeds()
    unsigned int GetTypeCount_GameSpeeds() {
        static Civ6SDK::GameCoreFunction<unsigned int(__fastcall*)(GameCore::Exports::Definitions*)> f{
            "?GetTypeCount_GameSpeeds@Definitions@Exports@GameCore@@UEAAIXZ", 0x591c00 };
        return f(this);
    }

    // 0x591C30  GetTypeCount_GoodyHuts()
    unsigned int GetTypeCount_GoodyHuts() {
        static Civ6SDK::GameCoreFunction<unsigned int(__fastcall*)(GameCore::Exports::Definitions*)> f{
            "?GetTypeCount_GoodyHuts@Definitions@Exports@GameCore@@UEAAIXZ", 0x591c30 };
        return f(this);
    }

    // 0x591C60  GetTypeCount_Gossips()
    unsigned int GetTypeCount_Gossips() {
        static Civ6SDK::GameCoreFunction<unsigned int(__fastcall*)(GameCore::Exports::Definitions*)> f{
            "?GetTypeCount_Gossips@Definitions@Exports@GameCore@@UEAAIXZ", 0x591c60 };
        return f(this);
    }

    // 0x591C90  GetTypeCount_Governments()
    unsigned int GetTypeCount_Governments() {
        static Civ6SDK::GameCoreFunction<unsigned int(__fastcall*)(GameCore::Exports::Definitions*)> f{
            "?GetTypeCount_Governments@Definitions@Exports@GameCore@@UEAAIXZ", 0x591c90 };
        return f(this);
    }

    // 0x591CC0  GetTypeCount_GreatPersonIndividuals()
    unsigned int GetTypeCount_GreatPersonIndividuals() {
        static Civ6SDK::GameCoreFunction<unsigned int(__fastcall*)(GameCore::Exports::Definitions*)> f{
            "?GetTypeCount_GreatPersonIndividuals@Definitions@Exports@GameCore@@UEAAIXZ", 0x591cc0 };
        return f(this);
    }

    // 0x591CF0  GetTypeCount_Handicaps()
    unsigned int GetTypeCount_Handicaps() {
        static Civ6SDK::GameCoreFunction<unsigned int(__fastcall*)(GameCore::Exports::Definitions*)> f{
            "?GetTypeCount_Handicaps@Definitions@Exports@GameCore@@UEAAIXZ", 0x591cf0 };
        return f(this);
    }

    // 0x591D20  GetTypeCount_Improvements()
    unsigned int GetTypeCount_Improvements() {
        static Civ6SDK::GameCoreFunction<unsigned int(__fastcall*)(GameCore::Exports::Definitions*)> f{
            "?GetTypeCount_Improvements@Definitions@Exports@GameCore@@UEAAIXZ", 0x591d20 };
        return f(this);
    }

    // 0x591D50  GetTypeCount_Leaders()
    unsigned int GetTypeCount_Leaders() {
        static Civ6SDK::GameCoreFunction<unsigned int(__fastcall*)(GameCore::Exports::Definitions*)> f{
            "?GetTypeCount_Leaders@Definitions@Exports@GameCore@@UEAAIXZ", 0x591d50 };
        return f(this);
    }

    // 0x591D80  GetTypeCount_MapSizes()
    unsigned int GetTypeCount_MapSizes() {
        static Civ6SDK::GameCoreFunction<unsigned int(__fastcall*)(GameCore::Exports::Definitions*)> f{
            "?GetTypeCount_MapSizes@Definitions@Exports@GameCore@@UEAAIXZ", 0x591d80 };
        return f(this);
    }

    // 0x591DB0  GetTypeCount_Moments()
    unsigned int GetTypeCount_Moments() {
        static Civ6SDK::GameCoreFunction<unsigned int(__fastcall*)(GameCore::Exports::Definitions*)> f{
            "?GetTypeCount_Moments@Definitions@Exports@GameCore@@UEAAIXZ", 0x591db0 };
        return f(this);
    }

    // 0x591DE0  GetTypeCount_Notifications()
    unsigned int GetTypeCount_Notifications() {
        static Civ6SDK::GameCoreFunction<unsigned int(__fastcall*)(GameCore::Exports::Definitions*)> f{
            "?GetTypeCount_Notifications@Definitions@Exports@GameCore@@UEAAIXZ", 0x591de0 };
        return f(this);
    }

    // 0x591E10  GetTypeCount_Policies()
    unsigned int GetTypeCount_Policies() {
        static Civ6SDK::GameCoreFunction<unsigned int(__fastcall*)(GameCore::Exports::Definitions*)> f{
            "?GetTypeCount_Policies@Definitions@Exports@GameCore@@UEAAIXZ", 0x591e10 };
        return f(this);
    }

    // 0x591E40  GetTypeCount_Projects()
    unsigned int GetTypeCount_Projects() {
        static Civ6SDK::GameCoreFunction<unsigned int(__fastcall*)(GameCore::Exports::Definitions*)> f{
            "?GetTypeCount_Projects@Definitions@Exports@GameCore@@UEAAIXZ", 0x591e40 };
        return f(this);
    }

    // 0x591E70  GetTypeCount_RandomEvents()
    unsigned int GetTypeCount_RandomEvents() {
        static Civ6SDK::GameCoreFunction<unsigned int(__fastcall*)(GameCore::Exports::Definitions*)> f{
            "?GetTypeCount_RandomEvents@Definitions@Exports@GameCore@@UEAAIXZ", 0x591e70 };
        return f(this);
    }

    // 0x591EA0  GetTypeCount_Religions()
    unsigned int GetTypeCount_Religions() {
        static Civ6SDK::GameCoreFunction<unsigned int(__fastcall*)(GameCore::Exports::Definitions*)> f{
            "?GetTypeCount_Religions@Definitions@Exports@GameCore@@UEAAIXZ", 0x591ea0 };
        return f(this);
    }

    // 0x591ED0  GetTypeCount_Resources()
    unsigned int GetTypeCount_Resources() {
        static Civ6SDK::GameCoreFunction<unsigned int(__fastcall*)(GameCore::Exports::Definitions*)> f{
            "?GetTypeCount_Resources@Definitions@Exports@GameCore@@UEAAIXZ", 0x591ed0 };
        return f(this);
    }

    // 0x591F00  GetTypeCount_Routes()
    unsigned int GetTypeCount_Routes() {
        static Civ6SDK::GameCoreFunction<unsigned int(__fastcall*)(GameCore::Exports::Definitions*)> f{
            "?GetTypeCount_Routes@Definitions@Exports@GameCore@@UEAAIXZ", 0x591f00 };
        return f(this);
    }

    // 0x591F30  GetTypeCount_Techs()
    unsigned int GetTypeCount_Techs() {
        static Civ6SDK::GameCoreFunction<unsigned int(__fastcall*)(GameCore::Exports::Definitions*)> f{
            "?GetTypeCount_Techs@Definitions@Exports@GameCore@@UEAAIXZ", 0x591f30 };
        return f(this);
    }

    // 0x591F60  GetTypeCount_Terrain()
    unsigned int GetTypeCount_Terrain() {
        static Civ6SDK::GameCoreFunction<unsigned int(__fastcall*)(GameCore::Exports::Definitions*)> f{
            "?GetTypeCount_Terrain@Definitions@Exports@GameCore@@UEAAIXZ", 0x591f60 };
        return f(this);
    }

    // 0x591F90  GetTypeCount_TerrainClass()
    unsigned int GetTypeCount_TerrainClass() {
        static Civ6SDK::GameCoreFunction<unsigned int(__fastcall*)(GameCore::Exports::Definitions*)> f{
            "?GetTypeCount_TerrainClass@Definitions@Exports@GameCore@@UEAAIXZ", 0x591f90 };
        return f(this);
    }

    // 0x591FC0  GetTypeCount_TurnTimers()
    unsigned int GetTypeCount_TurnTimers() {
        static Civ6SDK::GameCoreFunction<unsigned int(__fastcall*)(GameCore::Exports::Definitions*)> f{
            "?GetTypeCount_TurnTimers@Definitions@Exports@GameCore@@UEAAIXZ", 0x591fc0 };
        return f(this);
    }

    // 0x591FF0  GetTypeCount_UnitAbilityTypes()
    unsigned int GetTypeCount_UnitAbilityTypes() {
        static Civ6SDK::GameCoreFunction<unsigned int(__fastcall*)(GameCore::Exports::Definitions*)> f{
            "?GetTypeCount_UnitAbilityTypes@Definitions@Exports@GameCore@@UEAAIXZ", 0x591ff0 };
        return f(this);
    }

    // 0x592020  GetTypeCount_UnitPromotions()
    unsigned int GetTypeCount_UnitPromotions() {
        static Civ6SDK::GameCoreFunction<unsigned int(__fastcall*)(GameCore::Exports::Definitions*)> f{
            "?GetTypeCount_UnitPromotions@Definitions@Exports@GameCore@@UEAAIXZ", 0x592020 };
        return f(this);
    }

    // 0x592050  GetTypeCount_Units()
    unsigned int GetTypeCount_Units() {
        static Civ6SDK::GameCoreFunction<unsigned int(__fastcall*)(GameCore::Exports::Definitions*)> f{
            "?GetTypeCount_Units@Definitions@Exports@GameCore@@UEAAIXZ", 0x592050 };
        return f(this);
    }

    // 0x592080  GetTypeCount_Victories()
    unsigned int GetTypeCount_Victories() {
        static Civ6SDK::GameCoreFunction<unsigned int(__fastcall*)(GameCore::Exports::Definitions*)> f{
            "?GetTypeCount_Victories@Definitions@Exports@GameCore@@UEAAIXZ", 0x592080 };
        return f(this);
    }

    // 0x5920b0  GetTypeCount_WMDs()
    unsigned int GetTypeCount_WMDs() {
        static Civ6SDK::GameCoreFunction<unsigned int(__fastcall*)(GameCore::Exports::Definitions*)> f{
            "?GetTypeCount_WMDs@Definitions@Exports@GameCore@@UEAAIXZ", 0x5920b0 };
        return f(this);
    }

    // 0x5920E0  GetTypeCount_Yields()
    unsigned int GetTypeCount_Yields() {
        static Civ6SDK::GameCoreFunction<unsigned int(__fastcall*)(GameCore::Exports::Definitions*)> f{
            "?GetTypeCount_Yields@Definitions@Exports@GameCore@@UEAAIXZ", 0x5920e0 };
        return f(this);
    }

    // 0x592110  GetTypeDisplayName(enum GameCore::AgendaTypes))
    char const* GetTypeDisplayName(GameCore::AgendaTypes a0) {
        static Civ6SDK::GameCoreFunction<char const*(__fastcall*)(GameCore::Exports::Definitions*, GameCore::AgendaTypes)> f{
            "?GetTypeDisplayName@Definitions@Exports@GameCore@@UEAAPEBDW4AgendaTypes@3@@Z", 0x592110 };
        return f(this, a0);
    }

    // 0x592190  GetTypeDisplayName(enum GameCore::BeliefTypes))
    char const* GetTypeDisplayName(GameCore::BeliefTypes a0) {
        static Civ6SDK::GameCoreFunction<char const*(__fastcall*)(GameCore::Exports::Definitions*, GameCore::BeliefTypes)> f{
            "?GetTypeDisplayName@Definitions@Exports@GameCore@@UEAAPEBDW4BeliefTypes@3@@Z", 0x592190 };
        return f(this, a0);
    }

    // 0x592210  GetTypeDisplayName(enum GameCore::BuildingTypes))
    char const* GetTypeDisplayName(GameCore::BuildingTypes a0) {
        static Civ6SDK::GameCoreFunction<char const*(__fastcall*)(GameCore::Exports::Definitions*, GameCore::BuildingTypes)> f{
            "?GetTypeDisplayName@Definitions@Exports@GameCore@@UEAAPEBDW4BuildingTypes@3@@Z", 0x592210 };
        return f(this, a0);
    }

    // 0x592290  GetTypeDisplayName(enum GameCore::CivicTypes))
    char const* GetTypeDisplayName(GameCore::CivicTypes a0) {
        static Civ6SDK::GameCoreFunction<char const*(__fastcall*)(GameCore::Exports::Definitions*, GameCore::CivicTypes)> f{
            "?GetTypeDisplayName@Definitions@Exports@GameCore@@UEAAPEBDW4CivicTypes@3@@Z", 0x592290 };
        return f(this, a0);
    }

    // 0x592310  GetTypeDisplayName(enum GameCore::CivilizationTypes))
    char const* GetTypeDisplayName(GameCore::CivilizationTypes a0) {
        static Civ6SDK::GameCoreFunction<char const*(__fastcall*)(GameCore::Exports::Definitions*, GameCore::CivilizationTypes)> f{
            "?GetTypeDisplayName@Definitions@Exports@GameCore@@UEAAPEBDW4CivilizationTypes@3@@Z", 0x592310 };
        return f(this, a0);
    }

    // 0x592390  GetTypeDisplayName(enum GameCore::ContinentTypes))
    char const* GetTypeDisplayName(GameCore::ContinentTypes a0) {
        static Civ6SDK::GameCoreFunction<char const*(__fastcall*)(GameCore::Exports::Definitions*, GameCore::ContinentTypes)> f{
            "?GetTypeDisplayName@Definitions@Exports@GameCore@@UEAAPEBDW4ContinentTypes@3@@Z", 0x592390 };
        return f(this, a0);
    }

    // 0x592400  GetTypeDisplayName(enum GameCore::DistrictTypes))
    char const* GetTypeDisplayName(GameCore::DistrictTypes a0) {
        static Civ6SDK::GameCoreFunction<char const*(__fastcall*)(GameCore::Exports::Definitions*, GameCore::DistrictTypes)> f{
            "?GetTypeDisplayName@Definitions@Exports@GameCore@@UEAAPEBDW4DistrictTypes@3@@Z", 0x592400 };
        return f(this, a0);
    }

    // 0x592470  GetTypeDisplayName(enum GameCore::EraTypes))
    char const* GetTypeDisplayName(GameCore::EraTypes a0) {
        static Civ6SDK::GameCoreFunction<char const*(__fastcall*)(GameCore::Exports::Definitions*, GameCore::EraTypes)> f{
            "?GetTypeDisplayName@Definitions@Exports@GameCore@@UEAAPEBDW4EraTypes@3@@Z", 0x592470 };
        return f(this, a0);
    }

    // 0x5924F0  GetTypeDisplayName(enum GameCore::FeatureTypes))
    char const* GetTypeDisplayName(GameCore::FeatureTypes a0) {
        static Civ6SDK::GameCoreFunction<char const*(__fastcall*)(GameCore::Exports::Definitions*, GameCore::FeatureTypes)> f{
            "?GetTypeDisplayName@Definitions@Exports@GameCore@@UEAAPEBDW4FeatureTypes@3@@Z", 0x5924f0 };
        return f(this, a0);
    }

    // 0x592570  GetTypeDisplayName(enum GameCore::GameSpeedTypes))
    char const* GetTypeDisplayName(GameCore::GameSpeedTypes a0) {
        static Civ6SDK::GameCoreFunction<char const*(__fastcall*)(GameCore::Exports::Definitions*, GameCore::GameSpeedTypes)> f{
            "?GetTypeDisplayName@Definitions@Exports@GameCore@@UEAAPEBDW4GameSpeedTypes@3@@Z", 0x592570 };
        return f(this, a0);
    }

    // 0x595590  GetTypeDisplayName(enum GameCore::GoodyHutTypes))
    char const* GetTypeDisplayName(GameCore::GoodyHutTypes a0) {
        static Civ6SDK::GameCoreFunction<char const*(__fastcall*)(GameCore::Exports::Definitions*, GameCore::GoodyHutTypes)> f{
            "?GetTypeDisplayName@Definitions@Exports@GameCore@@UEAAPEBDW4GoodyHutTypes@3@@Z", 0x595590 };
        return f(this, a0);
    }

    // 0x5925e0  GetTypeDisplayName(enum GameCore::GossipTypes))
    char const* GetTypeDisplayName(GameCore::GossipTypes a0) {
        static Civ6SDK::GameCoreFunction<char const*(__fastcall*)(GameCore::Exports::Definitions*, GameCore::GossipTypes)> f{
            "?GetTypeDisplayName@Definitions@Exports@GameCore@@UEAAPEBDW4GossipTypes@3@@Z", 0x5925e0 };
        return f(this, a0);
    }

    // 0x592650  GetTypeDisplayName(enum GameCore::GovernmentTypes))
    char const* GetTypeDisplayName(GameCore::GovernmentTypes a0) {
        static Civ6SDK::GameCoreFunction<char const*(__fastcall*)(GameCore::Exports::Definitions*, GameCore::GovernmentTypes)> f{
            "?GetTypeDisplayName@Definitions@Exports@GameCore@@UEAAPEBDW4GovernmentTypes@3@@Z", 0x592650 };
        return f(this, a0);
    }

    // 0x5926d0  GetTypeDisplayName(enum GameCore::GreatPersonIndividualTypes))
    char const* GetTypeDisplayName(GameCore::GreatPersonIndividualTypes a0) {
        static Civ6SDK::GameCoreFunction<char const*(__fastcall*)(GameCore::Exports::Definitions*, GameCore::GreatPersonIndividualTypes)> f{
            "?GetTypeDisplayName@Definitions@Exports@GameCore@@UEAAPEBDW4GreatPersonIndividualTypes@3@@Z", 0x5926d0 };
        return f(this, a0);
    }

    // 0x592740  GetTypeDisplayName(enum GameCore::HandicapTypes))
    char const* GetTypeDisplayName(GameCore::HandicapTypes a0) {
        static Civ6SDK::GameCoreFunction<char const*(__fastcall*)(GameCore::Exports::Definitions*, GameCore::HandicapTypes)> f{
            "?GetTypeDisplayName@Definitions@Exports@GameCore@@UEAAPEBDW4HandicapTypes@3@@Z", 0x592740 };
        return f(this, a0);
    }

    // 0x5927c0  GetTypeDisplayName(enum GameCore::ImprovementTypes))
    char const* GetTypeDisplayName(GameCore::ImprovementTypes a0) {
        static Civ6SDK::GameCoreFunction<char const*(__fastcall*)(GameCore::Exports::Definitions*, GameCore::ImprovementTypes)> f{
            "?GetTypeDisplayName@Definitions@Exports@GameCore@@UEAAPEBDW4ImprovementTypes@3@@Z", 0x5927c0 };
        return f(this, a0);
    }

    // 0x592830  GetTypeDisplayName(enum GameCore::LeaderTypes))
    char const* GetTypeDisplayName(GameCore::LeaderTypes a0) {
        static Civ6SDK::GameCoreFunction<char const*(__fastcall*)(GameCore::Exports::Definitions*, GameCore::LeaderTypes)> f{
            "?GetTypeDisplayName@Definitions@Exports@GameCore@@UEAAPEBDW4LeaderTypes@3@@Z", 0x592830 };
        return f(this, a0);
    }

    // 0x5928B0  GetTypeDisplayName(enum GameCore::MapSizeTypes))
    // （曾发生迁移错名，已按 getter 代码真值在 IDA 修正并重导出 symdb，符号正常解析。）
    char const* GetTypeDisplayName(GameCore::MapSizeTypes a0) {
        static Civ6SDK::GameCoreFunction<char const*(__fastcall*)(GameCore::Exports::Definitions*, GameCore::MapSizeTypes)> f{
            "?GetTypeDisplayName@Definitions@Exports@GameCore@@UEAAPEBDW4MapSizeTypes@3@@Z", 0x5928B0 };
        return f(this, a0);
    }

    // 0x592930  GetTypeDisplayName(enum GameCore::MomentTypes))
    char const* GetTypeDisplayName(GameCore::MomentTypes a0) {
        static Civ6SDK::GameCoreFunction<char const*(__fastcall*)(GameCore::Exports::Definitions*, GameCore::MomentTypes)> f{
            "?GetTypeDisplayName@Definitions@Exports@GameCore@@UEAAPEBDW4MomentTypes@3@@Z", 0x592930 };
        return f(this, a0);
    }

    // 0x5929A0  GetTypeDisplayName(enum GameCore::PolicyTypes))
    char const* GetTypeDisplayName(GameCore::PolicyTypes a0) {
        static Civ6SDK::GameCoreFunction<char const*(__fastcall*)(GameCore::Exports::Definitions*, GameCore::PolicyTypes)> f{
            "?GetTypeDisplayName@Definitions@Exports@GameCore@@UEAAPEBDW4PolicyTypes@3@@Z", 0x5929a0 };
        return f(this, a0);
    }

    // 0x592A20  GetTypeDisplayName(enum GameCore::ProjectTypes))
    char const* GetTypeDisplayName(GameCore::ProjectTypes a0) {
        static Civ6SDK::GameCoreFunction<char const*(__fastcall*)(GameCore::Exports::Definitions*, GameCore::ProjectTypes)> f{
            "?GetTypeDisplayName@Definitions@Exports@GameCore@@UEAAPEBDW4ProjectTypes@3@@Z", 0x592a20 };
        return f(this, a0);
    }

    // 0x592AA0  GetTypeDisplayName(enum GameCore::RandomEventTypes))
    char const* GetTypeDisplayName(GameCore::RandomEventTypes a0) {
        static Civ6SDK::GameCoreFunction<char const*(__fastcall*)(GameCore::Exports::Definitions*, GameCore::RandomEventTypes)> f{
            "?GetTypeDisplayName@Definitions@Exports@GameCore@@UEAAPEBDW4RandomEventTypes@3@@Z", 0x592aa0 };
        return f(this, a0);
    }

    // 0x592B20  GetTypeDisplayName(enum GameCore::ReligionTypes))
    char const* GetTypeDisplayName(GameCore::ReligionTypes a0) {
        static Civ6SDK::GameCoreFunction<char const*(__fastcall*)(GameCore::Exports::Definitions*, GameCore::ReligionTypes)> f{
            "?GetTypeDisplayName@Definitions@Exports@GameCore@@UEAAPEBDW4ReligionTypes@3@@Z", 0x592b20 };
        return f(this, a0);
    }

    // 0x592BA0  GetTypeDisplayName(enum GameCore::ResourceTypes))
    char const* GetTypeDisplayName(GameCore::ResourceTypes a0) {
        static Civ6SDK::GameCoreFunction<char const*(__fastcall*)(GameCore::Exports::Definitions*, GameCore::ResourceTypes)> f{
            "?GetTypeDisplayName@Definitions@Exports@GameCore@@UEAAPEBDW4ResourceTypes@3@@Z", 0x592ba0 };
        return f(this, a0);
    }

    // 0x592C20  GetTypeDisplayName(enum GameCore::RouteTypes))
    char const* GetTypeDisplayName(GameCore::RouteTypes a0) {
        static Civ6SDK::GameCoreFunction<char const*(__fastcall*)(GameCore::Exports::Definitions*, GameCore::RouteTypes)> f{
            "?GetTypeDisplayName@Definitions@Exports@GameCore@@UEAAPEBDW4RouteTypes@3@@Z", 0x592c20 };
        return f(this, a0);
    }

    // 0x592CA0  GetTypeDisplayName(enum GameCore::TechTypes))
    char const* GetTypeDisplayName(GameCore::TechTypes a0) {
        static Civ6SDK::GameCoreFunction<char const*(__fastcall*)(GameCore::Exports::Definitions*, GameCore::TechTypes)> f{
            "?GetTypeDisplayName@Definitions@Exports@GameCore@@UEAAPEBDW4TechTypes@3@@Z", 0x592ca0 };
        return f(this, a0);
    }

    // 0x592D20  GetTypeDisplayName(enum GameCore::TerrainClassTypes))
    char const* GetTypeDisplayName(GameCore::TerrainClassTypes a0) {
        static Civ6SDK::GameCoreFunction<char const*(__fastcall*)(GameCore::Exports::Definitions*, GameCore::TerrainClassTypes)> f{
            "?GetTypeDisplayName@Definitions@Exports@GameCore@@UEAAPEBDW4TerrainClassTypes@3@@Z", 0x592d20 };
        return f(this, a0);
    }

    // 0x592DA0  GetTypeDisplayName(enum GameCore::TerrainTypes))
    char const* GetTypeDisplayName(GameCore::TerrainTypes a0) {
        static Civ6SDK::GameCoreFunction<char const*(__fastcall*)(GameCore::Exports::Definitions*, GameCore::TerrainTypes)> f{
            "?GetTypeDisplayName@Definitions@Exports@GameCore@@UEAAPEBDW4TerrainTypes@3@@Z", 0x592da0 };
        return f(this, a0);
    }

    // 0x592E20  GetTypeDisplayName(enum GameCore::TurnTimerTypes))
    char const* GetTypeDisplayName(GameCore::TurnTimerTypes a0) {
        static Civ6SDK::GameCoreFunction<char const*(__fastcall*)(GameCore::Exports::Definitions*, GameCore::TurnTimerTypes)> f{
            "?GetTypeDisplayName@Definitions@Exports@GameCore@@UEAAPEBDW4TurnTimerTypes@3@@Z", 0x592e20 };
        return f(this, a0);
    }

    // 0x592FA0  GetTypeDisplayName(enum GameCore::UnitAbilityTypes))
    char const* GetTypeDisplayName(GameCore::UnitAbilityTypes a0) {
        static Civ6SDK::GameCoreFunction<char const*(__fastcall*)(GameCore::Exports::Definitions*, GameCore::UnitAbilityTypes)> f{
            "?GetTypeDisplayName@Definitions@Exports@GameCore@@UEAAPEBDW4UnitAbilityTypes@3@@Z", 0x592fa0 };
        return f(this, a0);
    }

    // 0x593010  GetTypeDisplayName(enum GameCore::UnitPromotionTypes))
    char const* GetTypeDisplayName(GameCore::UnitPromotionTypes a0) {
        static Civ6SDK::GameCoreFunction<char const*(__fastcall*)(GameCore::Exports::Definitions*, GameCore::UnitPromotionTypes)> f{
            "?GetTypeDisplayName@Definitions@Exports@GameCore@@UEAAPEBDW4UnitPromotionTypes@3@@Z", 0x593010 };
        return f(this, a0);
    }

    // 0x593090  GetTypeDisplayName(enum GameCore::UnitTypes))
    char const* GetTypeDisplayName(GameCore::UnitTypes a0) {
        static Civ6SDK::GameCoreFunction<char const*(__fastcall*)(GameCore::Exports::Definitions*, GameCore::UnitTypes)> f{
            "?GetTypeDisplayName@Definitions@Exports@GameCore@@UEAAPEBDW4UnitTypes@3@@Z", 0x593090 };
        return f(this, a0);
    }

    // 0x593100  GetTypeDisplayName(enum GameCore::VictoryTypes))
    char const* GetTypeDisplayName(GameCore::VictoryTypes a0) {
        static Civ6SDK::GameCoreFunction<char const*(__fastcall*)(GameCore::Exports::Definitions*, GameCore::VictoryTypes)> f{
            "?GetTypeDisplayName@Definitions@Exports@GameCore@@UEAAPEBDW4VictoryTypes@3@@Z", 0x593100 };
        return f(this, a0);
    }

    // 0x593180  GetTypeDisplayName(enum GameCore::WMDTypes))
    char const* GetTypeDisplayName(GameCore::WMDTypes a0) {
        static Civ6SDK::GameCoreFunction<char const*(__fastcall*)(GameCore::Exports::Definitions*, GameCore::WMDTypes)> f{
            "?GetTypeDisplayName@Definitions@Exports@GameCore@@UEAAPEBDW4WMDTypes@3@@Z", 0x593180 };
        return f(this, a0);
    }

    // 0x593200  GetTypeDisplayName(enum GameCore::YieldTypes))
    char const* GetTypeDisplayName(GameCore::YieldTypes a0) {
        static Civ6SDK::GameCoreFunction<char const*(__fastcall*)(GameCore::Exports::Definitions*, GameCore::YieldTypes)> f{
            "?GetTypeDisplayName@Definitions@Exports@GameCore@@UEAAPEBDW4YieldTypes@3@@Z", 0x593200 };
        return f(this, a0);
    }

    // 0x593280  GetTypeHash(enum GameCore::AgendaTypes))
    unsigned int GetTypeHash(GameCore::AgendaTypes a0) {
        static Civ6SDK::GameCoreFunction<unsigned int(__fastcall*)(GameCore::Exports::Definitions*, GameCore::AgendaTypes)> f{
            "?GetTypeHash@Definitions@Exports@GameCore@@UEAAIW4AgendaTypes@3@@Z", 0x593280 };
        return f(this, a0);
    }

    // 0x5932E0  GetTypeHash(enum GameCore::BeliefTypes))
    unsigned int GetTypeHash(GameCore::BeliefTypes a0) {
        static Civ6SDK::GameCoreFunction<unsigned int(__fastcall*)(GameCore::Exports::Definitions*, GameCore::BeliefTypes)> f{
            "?GetTypeHash@Definitions@Exports@GameCore@@UEAAIW4BeliefTypes@3@@Z", 0x5932e0 };
        return f(this, a0);
    }

    // 0x593340  GetTypeHash(enum GameCore::BuildingTypes))
    unsigned int GetTypeHash(GameCore::BuildingTypes a0) {
        static Civ6SDK::GameCoreFunction<unsigned int(__fastcall*)(GameCore::Exports::Definitions*, GameCore::BuildingTypes)> f{
            "?GetTypeHash@Definitions@Exports@GameCore@@UEAAIW4BuildingTypes@3@@Z", 0x593340 };
        return f(this, a0);
    }

    // 0x5933a0  GetTypeHash(enum GameCore::CivicTypes))
    unsigned int GetTypeHash(GameCore::CivicTypes a0) {
        static Civ6SDK::GameCoreFunction<unsigned int(__fastcall*)(GameCore::Exports::Definitions*, GameCore::CivicTypes)> f{
            "?GetTypeHash@Definitions@Exports@GameCore@@UEAAIW4CivicTypes@3@@Z", 0x5933a0 };
        return f(this, a0);
    }

    // 0x593400  GetTypeHash(enum GameCore::CivilizationTypes))
    unsigned int GetTypeHash(GameCore::CivilizationTypes a0) {
        static Civ6SDK::GameCoreFunction<unsigned int(__fastcall*)(GameCore::Exports::Definitions*, GameCore::CivilizationTypes)> f{
            "?GetTypeHash@Definitions@Exports@GameCore@@UEAAIW4CivilizationTypes@3@@Z", 0x593400 };
        return f(this, a0);
    }

    // 0x593460  GetTypeHash(enum GameCore::ContinentTypes))
    unsigned int GetTypeHash(GameCore::ContinentTypes a0) {
        static Civ6SDK::GameCoreFunction<unsigned int(__fastcall*)(GameCore::Exports::Definitions*, GameCore::ContinentTypes)> f{
            "?GetTypeHash@Definitions@Exports@GameCore@@UEAAIW4ContinentTypes@3@@Z", 0x593460 };
        return f(this, a0);
    }

    // 0x5934c0  GetTypeHash(enum GameCore::DistrictTypes))
    unsigned int GetTypeHash(GameCore::DistrictTypes a0) {
        static Civ6SDK::GameCoreFunction<unsigned int(__fastcall*)(GameCore::Exports::Definitions*, GameCore::DistrictTypes)> f{
            "?GetTypeHash@Definitions@Exports@GameCore@@UEAAIW4DistrictTypes@3@@Z", 0x5934c0 };
        return f(this, a0);
    }

    // 0x593520  GetTypeHash(enum GameCore::EraTypes))
    unsigned int GetTypeHash(GameCore::EraTypes a0) {
        static Civ6SDK::GameCoreFunction<unsigned int(__fastcall*)(GameCore::Exports::Definitions*, GameCore::EraTypes)> f{
            "?GetTypeHash@Definitions@Exports@GameCore@@UEAAIW4EraTypes@3@@Z", 0x593520 };
        return f(this, a0);
    }

    // 0x593580  GetTypeHash(enum GameCore::FeatureTypes))
    unsigned int GetTypeHash(GameCore::FeatureTypes a0) {
        static Civ6SDK::GameCoreFunction<unsigned int(__fastcall*)(GameCore::Exports::Definitions*, GameCore::FeatureTypes)> f{
            "?GetTypeHash@Definitions@Exports@GameCore@@UEAAIW4FeatureTypes@3@@Z", 0x593580 };
        return f(this, a0);
    }

    // 0x5935E0  GetTypeHash(enum GameCore::GameSpeedTypes))
    unsigned int GetTypeHash(GameCore::GameSpeedTypes a0) {
        static Civ6SDK::GameCoreFunction<unsigned int(__fastcall*)(GameCore::Exports::Definitions*, GameCore::GameSpeedTypes)> f{
            "?GetTypeHash@Definitions@Exports@GameCore@@UEAAIW4GameSpeedTypes@3@@Z", 0x5935e0 };
        return f(this, a0);
    }

    // 0x593640  GetTypeHash(enum GameCore::GoodyHutTypes))
    unsigned int GetTypeHash(GameCore::GoodyHutTypes a0) {
        static Civ6SDK::GameCoreFunction<unsigned int(__fastcall*)(GameCore::Exports::Definitions*, GameCore::GoodyHutTypes)> f{
            "?GetTypeHash@Definitions@Exports@GameCore@@UEAAIW4GoodyHutTypes@3@@Z", 0x593640 };
        return f(this, a0);
    }

    // 0x5936a0  GetTypeHash(enum GameCore::GossipTypes))
    unsigned int GetTypeHash(GameCore::GossipTypes a0) {
        static Civ6SDK::GameCoreFunction<unsigned int(__fastcall*)(GameCore::Exports::Definitions*, GameCore::GossipTypes)> f{
            "?GetTypeHash@Definitions@Exports@GameCore@@UEAAIW4GossipTypes@3@@Z", 0x5936a0 };
        return f(this, a0);
    }

    // 0x593700  GetTypeHash(enum GameCore::GovernmentTypes))
    unsigned int GetTypeHash(GameCore::GovernmentTypes a0) {
        static Civ6SDK::GameCoreFunction<unsigned int(__fastcall*)(GameCore::Exports::Definitions*, GameCore::GovernmentTypes)> f{
            "?GetTypeHash@Definitions@Exports@GameCore@@UEAAIW4GovernmentTypes@3@@Z", 0x593700 };
        return f(this, a0);
    }

    // 0x593760  GetTypeHash(enum GameCore::GreatPersonIndividualTypes))
    unsigned int GetTypeHash(GameCore::GreatPersonIndividualTypes a0) {
        static Civ6SDK::GameCoreFunction<unsigned int(__fastcall*)(GameCore::Exports::Definitions*, GameCore::GreatPersonIndividualTypes)> f{
            "?GetTypeHash@Definitions@Exports@GameCore@@UEAAIW4GreatPersonIndividualTypes@3@@Z", 0x593760 };
        return f(this, a0);
    }

    // 0x5937c0  GetTypeHash(enum GameCore::HandicapTypes))
    unsigned int GetTypeHash(GameCore::HandicapTypes a0) {
        static Civ6SDK::GameCoreFunction<unsigned int(__fastcall*)(GameCore::Exports::Definitions*, GameCore::HandicapTypes)> f{
            "?GetTypeHash@Definitions@Exports@GameCore@@UEAAIW4HandicapTypes@3@@Z", 0x5937c0 };
        return f(this, a0);
    }

    // 0x593820  GetTypeHash(enum GameCore::ImprovementTypes))
    unsigned int GetTypeHash(GameCore::ImprovementTypes a0) {
        static Civ6SDK::GameCoreFunction<unsigned int(__fastcall*)(GameCore::Exports::Definitions*, GameCore::ImprovementTypes)> f{
            "?GetTypeHash@Definitions@Exports@GameCore@@UEAAIW4ImprovementTypes@3@@Z", 0x593820 };
        return f(this, a0);
    }

    // 0x593880  GetTypeHash(enum GameCore::LeaderTypes))
    unsigned int GetTypeHash(GameCore::LeaderTypes a0) {
        static Civ6SDK::GameCoreFunction<unsigned int(__fastcall*)(GameCore::Exports::Definitions*, GameCore::LeaderTypes)> f{
            "?GetTypeHash@Definitions@Exports@GameCore@@UEAAIW4LeaderTypes@3@@Z", 0x593880 };
        return f(this, a0);
    }

    // 0x5938E0  GetTypeHash(enum GameCore::MapSizeTypes))
    unsigned int GetTypeHash(GameCore::MapSizeTypes a0) {
        static Civ6SDK::GameCoreFunction<unsigned int(__fastcall*)(GameCore::Exports::Definitions*, GameCore::MapSizeTypes)> f{
            "?GetTypeHash@Definitions@Exports@GameCore@@UEAAIW4MapSizeTypes@3@@Z", 0x5938e0 };
        return f(this, a0);
    }

    // 0x593940  GetTypeHash(enum GameCore::MomentTypes))
    unsigned int GetTypeHash(GameCore::MomentTypes a0) {
        static Civ6SDK::GameCoreFunction<unsigned int(__fastcall*)(GameCore::Exports::Definitions*, GameCore::MomentTypes)> f{
            "?GetTypeHash@Definitions@Exports@GameCore@@UEAAIW4MomentTypes@3@@Z", 0x593940 };
        return f(this, a0);
    }

    // 0x5939a0  GetTypeHash(enum GameCore::PolicyTypes))
    unsigned int GetTypeHash(GameCore::PolicyTypes a0) {
        static Civ6SDK::GameCoreFunction<unsigned int(__fastcall*)(GameCore::Exports::Definitions*, GameCore::PolicyTypes)> f{
            "?GetTypeHash@Definitions@Exports@GameCore@@UEAAIW4PolicyTypes@3@@Z", 0x5939a0 };
        return f(this, a0);
    }

    // 0x593A00  GetTypeHash(enum GameCore::ProjectTypes))
    unsigned int GetTypeHash(GameCore::ProjectTypes a0) {
        static Civ6SDK::GameCoreFunction<unsigned int(__fastcall*)(GameCore::Exports::Definitions*, GameCore::ProjectTypes)> f{
            "?GetTypeHash@Definitions@Exports@GameCore@@UEAAIW4ProjectTypes@3@@Z", 0x593a00 };
        return f(this, a0);
    }

    // 0x593A60  GetTypeHash(enum GameCore::RandomEventTypes))
    unsigned int GetTypeHash(GameCore::RandomEventTypes a0) {
        static Civ6SDK::GameCoreFunction<unsigned int(__fastcall*)(GameCore::Exports::Definitions*, GameCore::RandomEventTypes)> f{
            "?GetTypeHash@Definitions@Exports@GameCore@@UEAAIW4RandomEventTypes@3@@Z", 0x593a60 };
        return f(this, a0);
    }

    // 0x593AC0  GetTypeHash(enum GameCore::ReligionTypes))
    unsigned int GetTypeHash(GameCore::ReligionTypes a0) {
        static Civ6SDK::GameCoreFunction<unsigned int(__fastcall*)(GameCore::Exports::Definitions*, GameCore::ReligionTypes)> f{
            "?GetTypeHash@Definitions@Exports@GameCore@@UEAAIW4ReligionTypes@3@@Z", 0x593ac0 };
        return f(this, a0);
    }

    // 0x593B20  GetTypeHash(enum GameCore::ResourceTypes))
    unsigned int GetTypeHash(GameCore::ResourceTypes a0) {
        static Civ6SDK::GameCoreFunction<unsigned int(__fastcall*)(GameCore::Exports::Definitions*, GameCore::ResourceTypes)> f{
            "?GetTypeHash@Definitions@Exports@GameCore@@UEAAIW4ResourceTypes@3@@Z", 0x593b20 };
        return f(this, a0);
    }

    // 0x593B80  GetTypeHash(enum GameCore::RouteTypes))
    unsigned int GetTypeHash(GameCore::RouteTypes a0) {
        static Civ6SDK::GameCoreFunction<unsigned int(__fastcall*)(GameCore::Exports::Definitions*, GameCore::RouteTypes)> f{
            "?GetTypeHash@Definitions@Exports@GameCore@@UEAAIW4RouteTypes@3@@Z", 0x593b80 };
        return f(this, a0);
    }

    // 0x593BE0  GetTypeHash(enum GameCore::TechTypes))
    unsigned int GetTypeHash(GameCore::TechTypes a0) {
        static Civ6SDK::GameCoreFunction<unsigned int(__fastcall*)(GameCore::Exports::Definitions*, GameCore::TechTypes)> f{
            "?GetTypeHash@Definitions@Exports@GameCore@@UEAAIW4TechTypes@3@@Z", 0x593be0 };
        return f(this, a0);
    }

    // 0x593C40  GetTypeHash(enum GameCore::TerrainClassTypes))
    unsigned int GetTypeHash(GameCore::TerrainClassTypes a0) {
        static Civ6SDK::GameCoreFunction<unsigned int(__fastcall*)(GameCore::Exports::Definitions*, GameCore::TerrainClassTypes)> f{
            "?GetTypeHash@Definitions@Exports@GameCore@@UEAAIW4TerrainClassTypes@3@@Z", 0x593c40 };
        return f(this, a0);
    }

    // 0x593CA0  GetTypeHash(enum GameCore::TerrainTypes))
    unsigned int GetTypeHash(GameCore::TerrainTypes a0) {
        static Civ6SDK::GameCoreFunction<unsigned int(__fastcall*)(GameCore::Exports::Definitions*, GameCore::TerrainTypes)> f{
            "?GetTypeHash@Definitions@Exports@GameCore@@UEAAIW4TerrainTypes@3@@Z", 0x593ca0 };
        return f(this, a0);
    }

    // 0x593D00  GetTypeHash(enum GameCore::TurnTimerTypes))
    unsigned int GetTypeHash(GameCore::TurnTimerTypes a0) {
        static Civ6SDK::GameCoreFunction<unsigned int(__fastcall*)(GameCore::Exports::Definitions*, GameCore::TurnTimerTypes)> f{
            "?GetTypeHash@Definitions@Exports@GameCore@@UEAAIW4TurnTimerTypes@3@@Z", 0x593d00 };
        return f(this, a0);
    }

    // 0x593E20  GetTypeHash(enum GameCore::UnitAbilityTypes))
    unsigned int GetTypeHash(GameCore::UnitAbilityTypes a0) {
        static Civ6SDK::GameCoreFunction<unsigned int(__fastcall*)(GameCore::Exports::Definitions*, GameCore::UnitAbilityTypes)> f{
            "?GetTypeHash@Definitions@Exports@GameCore@@UEAAIW4UnitAbilityTypes@3@@Z", 0x593e20 };
        return f(this, a0);
    }

    // 0x593E80  GetTypeHash(enum GameCore::UnitPromotionTypes))
    unsigned int GetTypeHash(GameCore::UnitPromotionTypes a0) {
        static Civ6SDK::GameCoreFunction<unsigned int(__fastcall*)(GameCore::Exports::Definitions*, GameCore::UnitPromotionTypes)> f{
            "?GetTypeHash@Definitions@Exports@GameCore@@UEAAIW4UnitPromotionTypes@3@@Z", 0x593e80 };
        return f(this, a0);
    }

    // 0x593EE0  GetTypeHash(enum GameCore::UnitTypes))
    unsigned int GetTypeHash(GameCore::UnitTypes a0) {
        static Civ6SDK::GameCoreFunction<unsigned int(__fastcall*)(GameCore::Exports::Definitions*, GameCore::UnitTypes)> f{
            "?GetTypeHash@Definitions@Exports@GameCore@@UEAAIW4UnitTypes@3@@Z", 0x593ee0 };
        return f(this, a0);
    }

    // 0x593F40  GetTypeHash(enum GameCore::VictoryTypes))
    unsigned int GetTypeHash(GameCore::VictoryTypes a0) {
        static Civ6SDK::GameCoreFunction<unsigned int(__fastcall*)(GameCore::Exports::Definitions*, GameCore::VictoryTypes)> f{
            "?GetTypeHash@Definitions@Exports@GameCore@@UEAAIW4VictoryTypes@3@@Z", 0x593f40 };
        return f(this, a0);
    }

    // 0x593FA0  GetTypeHash(enum GameCore::WMDTypes))
    unsigned int GetTypeHash(GameCore::WMDTypes a0) {
        static Civ6SDK::GameCoreFunction<unsigned int(__fastcall*)(GameCore::Exports::Definitions*, GameCore::WMDTypes)> f{
            "?GetTypeHash@Definitions@Exports@GameCore@@UEAAIW4WMDTypes@3@@Z", 0x593fa0 };
        return f(this, a0);
    }

    // 0x594000  GetTypeHash(enum GameCore::YieldTypes))
    unsigned int GetTypeHash(GameCore::YieldTypes a0) {
        static Civ6SDK::GameCoreFunction<unsigned int(__fastcall*)(GameCore::Exports::Definitions*, GameCore::YieldTypes)> f{
            "?GetTypeHash@Definitions@Exports@GameCore@@UEAAIW4YieldTypes@3@@Z", 0x594000 };
        return f(this, a0);
    }

    // 0x594060  GetTypeIndex(enum GameCore::AgendaTypes))
    unsigned int GetTypeIndex(GameCore::AgendaTypes a0) {
        static Civ6SDK::GameCoreFunction<unsigned int(__fastcall*)(GameCore::Exports::Definitions*, GameCore::AgendaTypes)> f{
            "?GetTypeIndex@Definitions@Exports@GameCore@@UEAAIW4AgendaTypes@3@@Z", 0x594060 };
        return f(this, a0);
    }

    // 0x5940d0  GetTypeIndex(enum GameCore::BeliefTypes))
    unsigned int GetTypeIndex(GameCore::BeliefTypes a0) {
        static Civ6SDK::GameCoreFunction<unsigned int(__fastcall*)(GameCore::Exports::Definitions*, GameCore::BeliefTypes)> f{
            "?GetTypeIndex@Definitions@Exports@GameCore@@UEAAIW4BeliefTypes@3@@Z", 0x5940d0 };
        return f(this, a0);
    }

    // 0x594140  GetTypeIndex(enum GameCore::BuildingTypes))
    unsigned int GetTypeIndex(GameCore::BuildingTypes a0) {
        static Civ6SDK::GameCoreFunction<unsigned int(__fastcall*)(GameCore::Exports::Definitions*, GameCore::BuildingTypes)> f{
            "?GetTypeIndex@Definitions@Exports@GameCore@@UEAAIW4BuildingTypes@3@@Z", 0x594140 };
        return f(this, a0);
    }

    // 0x5941b0  GetTypeIndex(enum GameCore::CivicTypes))
    unsigned int GetTypeIndex(GameCore::CivicTypes a0) {
        static Civ6SDK::GameCoreFunction<unsigned int(__fastcall*)(GameCore::Exports::Definitions*, GameCore::CivicTypes)> f{
            "?GetTypeIndex@Definitions@Exports@GameCore@@UEAAIW4CivicTypes@3@@Z", 0x5941b0 };
        return f(this, a0);
    }

    // 0x594220  GetTypeIndex(enum GameCore::CivilizationTypes))
    unsigned int GetTypeIndex(GameCore::CivilizationTypes a0) {
        static Civ6SDK::GameCoreFunction<unsigned int(__fastcall*)(GameCore::Exports::Definitions*, GameCore::CivilizationTypes)> f{
            "?GetTypeIndex@Definitions@Exports@GameCore@@UEAAIW4CivilizationTypes@3@@Z", 0x594220 };
        return f(this, a0);
    }

    // 0x594290  GetTypeIndex(enum GameCore::ContinentTypes))
    unsigned int GetTypeIndex(GameCore::ContinentTypes a0) {
        static Civ6SDK::GameCoreFunction<unsigned int(__fastcall*)(GameCore::Exports::Definitions*, GameCore::ContinentTypes)> f{
            "?GetTypeIndex@Definitions@Exports@GameCore@@UEAAIW4ContinentTypes@3@@Z", 0x594290 };
        return f(this, a0);
    }

    // 0x594300  GetTypeIndex(enum GameCore::DistrictTypes))
    unsigned int GetTypeIndex(GameCore::DistrictTypes a0) {
        static Civ6SDK::GameCoreFunction<unsigned int(__fastcall*)(GameCore::Exports::Definitions*, GameCore::DistrictTypes)> f{
            "?GetTypeIndex@Definitions@Exports@GameCore@@UEAAIW4DistrictTypes@3@@Z", 0x594300 };
        return f(this, a0);
    }

    // 0x594370  GetTypeIndex(enum GameCore::EraTypes))
    unsigned int GetTypeIndex(GameCore::EraTypes a0) {
        static Civ6SDK::GameCoreFunction<unsigned int(__fastcall*)(GameCore::Exports::Definitions*, GameCore::EraTypes)> f{
            "?GetTypeIndex@Definitions@Exports@GameCore@@UEAAIW4EraTypes@3@@Z", 0x594370 };
        return f(this, a0);
    }

    // 0x5943E0  GetTypeIndex(enum GameCore::FeatureTypes))
    unsigned int GetTypeIndex(GameCore::FeatureTypes a0) {
        static Civ6SDK::GameCoreFunction<unsigned int(__fastcall*)(GameCore::Exports::Definitions*, GameCore::FeatureTypes)> f{
            "?GetTypeIndex@Definitions@Exports@GameCore@@UEAAIW4FeatureTypes@3@@Z", 0x5943e0 };
        return f(this, a0);
    }

    // 0x594450  GetTypeIndex(enum GameCore::GameSpeedTypes))
    unsigned int GetTypeIndex(GameCore::GameSpeedTypes a0) {
        static Civ6SDK::GameCoreFunction<unsigned int(__fastcall*)(GameCore::Exports::Definitions*, GameCore::GameSpeedTypes)> f{
            "?GetTypeIndex@Definitions@Exports@GameCore@@UEAAIW4GameSpeedTypes@3@@Z", 0x594450 };
        return f(this, a0);
    }

    // 0x5944c0  GetTypeIndex(enum GameCore::GoodyHutTypes))
    unsigned int GetTypeIndex(GameCore::GoodyHutTypes a0) {
        static Civ6SDK::GameCoreFunction<unsigned int(__fastcall*)(GameCore::Exports::Definitions*, GameCore::GoodyHutTypes)> f{
            "?GetTypeIndex@Definitions@Exports@GameCore@@UEAAIW4GoodyHutTypes@3@@Z", 0x5944c0 };
        return f(this, a0);
    }

    // 0x594530  GetTypeIndex(enum GameCore::GossipTypes))
    unsigned int GetTypeIndex(GameCore::GossipTypes a0) {
        static Civ6SDK::GameCoreFunction<unsigned int(__fastcall*)(GameCore::Exports::Definitions*, GameCore::GossipTypes)> f{
            "?GetTypeIndex@Definitions@Exports@GameCore@@UEAAIW4GossipTypes@3@@Z", 0x594530 };
        return f(this, a0);
    }

    // 0x5945a0  GetTypeIndex(enum GameCore::GovernmentTypes))
    unsigned int GetTypeIndex(GameCore::GovernmentTypes a0) {
        static Civ6SDK::GameCoreFunction<unsigned int(__fastcall*)(GameCore::Exports::Definitions*, GameCore::GovernmentTypes)> f{
            "?GetTypeIndex@Definitions@Exports@GameCore@@UEAAIW4GovernmentTypes@3@@Z", 0x5945a0 };
        return f(this, a0);
    }

    // 0x594610  GetTypeIndex(enum GameCore::GreatPersonIndividualTypes))
    unsigned int GetTypeIndex(GameCore::GreatPersonIndividualTypes a0) {
        static Civ6SDK::GameCoreFunction<unsigned int(__fastcall*)(GameCore::Exports::Definitions*, GameCore::GreatPersonIndividualTypes)> f{
            "?GetTypeIndex@Definitions@Exports@GameCore@@UEAAIW4GreatPersonIndividualTypes@3@@Z", 0x594610 };
        return f(this, a0);
    }

    // 0x594680  GetTypeIndex(enum GameCore::HandicapTypes))
    unsigned int GetTypeIndex(GameCore::HandicapTypes a0) {
        static Civ6SDK::GameCoreFunction<unsigned int(__fastcall*)(GameCore::Exports::Definitions*, GameCore::HandicapTypes)> f{
            "?GetTypeIndex@Definitions@Exports@GameCore@@UEAAIW4HandicapTypes@3@@Z", 0x594680 };
        return f(this, a0);
    }

    // 0x5946F0  GetTypeIndex(enum GameCore::ImprovementTypes))
    unsigned int GetTypeIndex(GameCore::ImprovementTypes a0) {
        static Civ6SDK::GameCoreFunction<unsigned int(__fastcall*)(GameCore::Exports::Definitions*, GameCore::ImprovementTypes)> f{
            "?GetTypeIndex@Definitions@Exports@GameCore@@UEAAIW4ImprovementTypes@3@@Z", 0x5946f0 };
        return f(this, a0);
    }

    // 0x594760  GetTypeIndex(enum GameCore::LeaderTypes))
    unsigned int GetTypeIndex(GameCore::LeaderTypes a0) {
        static Civ6SDK::GameCoreFunction<unsigned int(__fastcall*)(GameCore::Exports::Definitions*, GameCore::LeaderTypes)> f{
            "?GetTypeIndex@Definitions@Exports@GameCore@@UEAAIW4LeaderTypes@3@@Z", 0x594760 };
        return f(this, a0);
    }

    // 0x5947d0  GetTypeIndex(enum GameCore::MapSizeTypes))
    unsigned int GetTypeIndex(GameCore::MapSizeTypes a0) {
        static Civ6SDK::GameCoreFunction<unsigned int(__fastcall*)(GameCore::Exports::Definitions*, GameCore::MapSizeTypes)> f{
            "?GetTypeIndex@Definitions@Exports@GameCore@@UEAAIW4MapSizeTypes@3@@Z", 0x5947d0 };
        return f(this, a0);
    }

    // 0x594840  GetTypeIndex(enum GameCore::MomentTypes))
    unsigned int GetTypeIndex(GameCore::MomentTypes a0) {
        static Civ6SDK::GameCoreFunction<unsigned int(__fastcall*)(GameCore::Exports::Definitions*, GameCore::MomentTypes)> f{
            "?GetTypeIndex@Definitions@Exports@GameCore@@UEAAIW4MomentTypes@3@@Z", 0x594840 };
        return f(this, a0);
    }

    // 0x5948b0  GetTypeIndex(enum GameCore::PolicyTypes))
    unsigned int GetTypeIndex(GameCore::PolicyTypes a0) {
        static Civ6SDK::GameCoreFunction<unsigned int(__fastcall*)(GameCore::Exports::Definitions*, GameCore::PolicyTypes)> f{
            "?GetTypeIndex@Definitions@Exports@GameCore@@UEAAIW4PolicyTypes@3@@Z", 0x5948b0 };
        return f(this, a0);
    }

    // 0x594920  GetTypeIndex(enum GameCore::ProjectTypes))
    unsigned int GetTypeIndex(GameCore::ProjectTypes a0) {
        static Civ6SDK::GameCoreFunction<unsigned int(__fastcall*)(GameCore::Exports::Definitions*, GameCore::ProjectTypes)> f{
            "?GetTypeIndex@Definitions@Exports@GameCore@@UEAAIW4ProjectTypes@3@@Z", 0x594920 };
        return f(this, a0);
    }

    // 0x594990  GetTypeIndex(enum GameCore::RandomEventTypes))
    unsigned int GetTypeIndex(GameCore::RandomEventTypes a0) {
        static Civ6SDK::GameCoreFunction<unsigned int(__fastcall*)(GameCore::Exports::Definitions*, GameCore::RandomEventTypes)> f{
            "?GetTypeIndex@Definitions@Exports@GameCore@@UEAAIW4RandomEventTypes@3@@Z", 0x594990 };
        return f(this, a0);
    }

    // 0x594A00  GetTypeIndex(enum GameCore::ReligionTypes))
    unsigned int GetTypeIndex(GameCore::ReligionTypes a0) {
        static Civ6SDK::GameCoreFunction<unsigned int(__fastcall*)(GameCore::Exports::Definitions*, GameCore::ReligionTypes)> f{
            "?GetTypeIndex@Definitions@Exports@GameCore@@UEAAIW4ReligionTypes@3@@Z", 0x594a00 };
        return f(this, a0);
    }

    // 0x594A70  GetTypeIndex(enum GameCore::ResourceTypes))
    unsigned int GetTypeIndex(GameCore::ResourceTypes a0) {
        static Civ6SDK::GameCoreFunction<unsigned int(__fastcall*)(GameCore::Exports::Definitions*, GameCore::ResourceTypes)> f{
            "?GetTypeIndex@Definitions@Exports@GameCore@@UEAAIW4ResourceTypes@3@@Z", 0x594a70 };
        return f(this, a0);
    }

    // 0x594AE0  GetTypeIndex(enum GameCore::RouteTypes))
    unsigned int GetTypeIndex(GameCore::RouteTypes a0) {
        static Civ6SDK::GameCoreFunction<unsigned int(__fastcall*)(GameCore::Exports::Definitions*, GameCore::RouteTypes)> f{
            "?GetTypeIndex@Definitions@Exports@GameCore@@UEAAIW4RouteTypes@3@@Z", 0x594ae0 };
        return f(this, a0);
    }

    // 0x594B50  GetTypeIndex(enum GameCore::TechTypes))
    unsigned int GetTypeIndex(GameCore::TechTypes a0) {
        static Civ6SDK::GameCoreFunction<unsigned int(__fastcall*)(GameCore::Exports::Definitions*, GameCore::TechTypes)> f{
            "?GetTypeIndex@Definitions@Exports@GameCore@@UEAAIW4TechTypes@3@@Z", 0x594b50 };
        return f(this, a0);
    }

    // 0x594BC0  GetTypeIndex(enum GameCore::TerrainClassTypes))
    unsigned int GetTypeIndex(GameCore::TerrainClassTypes a0) {
        static Civ6SDK::GameCoreFunction<unsigned int(__fastcall*)(GameCore::Exports::Definitions*, GameCore::TerrainClassTypes)> f{
            "?GetTypeIndex@Definitions@Exports@GameCore@@UEAAIW4TerrainClassTypes@3@@Z", 0x594bc0 };
        return f(this, a0);
    }

    // 0x594C30  GetTypeIndex(enum GameCore::TerrainTypes))
    unsigned int GetTypeIndex(GameCore::TerrainTypes a0) {
        static Civ6SDK::GameCoreFunction<unsigned int(__fastcall*)(GameCore::Exports::Definitions*, GameCore::TerrainTypes)> f{
            "?GetTypeIndex@Definitions@Exports@GameCore@@UEAAIW4TerrainTypes@3@@Z", 0x594c30 };
        return f(this, a0);
    }

    // 0x594CA0  GetTypeIndex(enum GameCore::TurnTimerTypes))
    unsigned int GetTypeIndex(GameCore::TurnTimerTypes a0) {
        static Civ6SDK::GameCoreFunction<unsigned int(__fastcall*)(GameCore::Exports::Definitions*, GameCore::TurnTimerTypes)> f{
            "?GetTypeIndex@Definitions@Exports@GameCore@@UEAAIW4TurnTimerTypes@3@@Z", 0x594ca0 };
        return f(this, a0);
    }

    // 0x594DF0  GetTypeIndex(enum GameCore::UnitAbilityTypes))
    unsigned int GetTypeIndex(GameCore::UnitAbilityTypes a0) {
        static Civ6SDK::GameCoreFunction<unsigned int(__fastcall*)(GameCore::Exports::Definitions*, GameCore::UnitAbilityTypes)> f{
            "?GetTypeIndex@Definitions@Exports@GameCore@@UEAAIW4UnitAbilityTypes@3@@Z", 0x594df0 };
        return f(this, a0);
    }

    // 0x594E60  GetTypeIndex(enum GameCore::UnitPromotionTypes))
    unsigned int GetTypeIndex(GameCore::UnitPromotionTypes a0) {
        static Civ6SDK::GameCoreFunction<unsigned int(__fastcall*)(GameCore::Exports::Definitions*, GameCore::UnitPromotionTypes)> f{
            "?GetTypeIndex@Definitions@Exports@GameCore@@UEAAIW4UnitPromotionTypes@3@@Z", 0x594e60 };
        return f(this, a0);
    }

    // 0x594ED0  GetTypeIndex(enum GameCore::UnitTypes))
    unsigned int GetTypeIndex(GameCore::UnitTypes a0) {
        static Civ6SDK::GameCoreFunction<unsigned int(__fastcall*)(GameCore::Exports::Definitions*, GameCore::UnitTypes)> f{
            "?GetTypeIndex@Definitions@Exports@GameCore@@UEAAIW4UnitTypes@3@@Z", 0x594ed0 };
        return f(this, a0);
    }

    // 0x594F40  GetTypeIndex(enum GameCore::VictoryTypes))
    unsigned int GetTypeIndex(GameCore::VictoryTypes a0) {
        static Civ6SDK::GameCoreFunction<unsigned int(__fastcall*)(GameCore::Exports::Definitions*, GameCore::VictoryTypes)> f{
            "?GetTypeIndex@Definitions@Exports@GameCore@@UEAAIW4VictoryTypes@3@@Z", 0x594f40 };
        return f(this, a0);
    }

    // 0x594FB0  GetTypeIndex(enum GameCore::WMDTypes))
    unsigned int GetTypeIndex(GameCore::WMDTypes a0) {
        static Civ6SDK::GameCoreFunction<unsigned int(__fastcall*)(GameCore::Exports::Definitions*, GameCore::WMDTypes)> f{
            "?GetTypeIndex@Definitions@Exports@GameCore@@UEAAIW4WMDTypes@3@@Z", 0x594fb0 };
        return f(this, a0);
    }

    // 0x595020  GetTypeIndex(enum GameCore::YieldTypes))
    unsigned int GetTypeIndex(GameCore::YieldTypes a0) {
        static Civ6SDK::GameCoreFunction<unsigned int(__fastcall*)(GameCore::Exports::Definitions*, GameCore::YieldTypes)> f{
            "?GetTypeIndex@Definitions@Exports@GameCore@@UEAAIW4YieldTypes@3@@Z", 0x595020 };
        return f(this, a0);
    }

    // 0x595090  GetTypeName(enum GameCore::AgendaTypes))
    char const* GetTypeName(GameCore::AgendaTypes a0) {
        static Civ6SDK::GameCoreFunction<char const*(__fastcall*)(GameCore::Exports::Definitions*, GameCore::AgendaTypes)> f{
            "?GetTypeName@Definitions@Exports@GameCore@@UEAAPEBDW4AgendaTypes@3@@Z", 0x595090 };
        return f(this, a0);
    }

    // 0x595110  GetTypeName(enum GameCore::BeliefTypes))
    char const* GetTypeName(GameCore::BeliefTypes a0) {
        static Civ6SDK::GameCoreFunction<char const*(__fastcall*)(GameCore::Exports::Definitions*, GameCore::BeliefTypes)> f{
            "?GetTypeName@Definitions@Exports@GameCore@@UEAAPEBDW4BeliefTypes@3@@Z", 0x595110 };
        return f(this, a0);
    }

    // 0x595190  GetTypeName(enum GameCore::BuildingTypes))
    char const* GetTypeName(GameCore::BuildingTypes a0) {
        static Civ6SDK::GameCoreFunction<char const*(__fastcall*)(GameCore::Exports::Definitions*, GameCore::BuildingTypes)> f{
            "?GetTypeName@Definitions@Exports@GameCore@@UEAAPEBDW4BuildingTypes@3@@Z", 0x595190 };
        return f(this, a0);
    }

    // 0x595210  GetTypeName(enum GameCore::CivicTypes))
    char const* GetTypeName(GameCore::CivicTypes a0) {
        static Civ6SDK::GameCoreFunction<char const*(__fastcall*)(GameCore::Exports::Definitions*, GameCore::CivicTypes)> f{
            "?GetTypeName@Definitions@Exports@GameCore@@UEAAPEBDW4CivicTypes@3@@Z", 0x595210 };
        return f(this, a0);
    }

    // 0x595290  GetTypeName(enum GameCore::CivilizationTypes))
    char const* GetTypeName(GameCore::CivilizationTypes a0) {
        static Civ6SDK::GameCoreFunction<char const*(__fastcall*)(GameCore::Exports::Definitions*, GameCore::CivilizationTypes)> f{
            "?GetTypeName@Definitions@Exports@GameCore@@UEAAPEBDW4CivilizationTypes@3@@Z", 0x595290 };
        return f(this, a0);
    }

    // 0x595310  GetTypeName(enum GameCore::ContinentTypes))
    char const* GetTypeName(GameCore::ContinentTypes a0) {
        static Civ6SDK::GameCoreFunction<char const*(__fastcall*)(GameCore::Exports::Definitions*, GameCore::ContinentTypes)> f{
            "?GetTypeName@Definitions@Exports@GameCore@@UEAAPEBDW4ContinentTypes@3@@Z", 0x595310 };
        return f(this, a0);
    }

    // 0x595390  GetTypeName(enum GameCore::DistrictTypes))
    char const* GetTypeName(GameCore::DistrictTypes a0) {
        static Civ6SDK::GameCoreFunction<char const*(__fastcall*)(GameCore::Exports::Definitions*, GameCore::DistrictTypes)> f{
            "?GetTypeName@Definitions@Exports@GameCore@@UEAAPEBDW4DistrictTypes@3@@Z", 0x595390 };
        return f(this, a0);
    }

    // 0x595410  GetTypeName(enum GameCore::EraTypes))
    char const* GetTypeName(GameCore::EraTypes a0) {
        static Civ6SDK::GameCoreFunction<char const*(__fastcall*)(GameCore::Exports::Definitions*, GameCore::EraTypes)> f{
            "?GetTypeName@Definitions@Exports@GameCore@@UEAAPEBDW4EraTypes@3@@Z", 0x595410 };
        return f(this, a0);
    }

    // 0x595490  GetTypeName(enum GameCore::FeatureTypes))
    char const* GetTypeName(GameCore::FeatureTypes a0) {
        static Civ6SDK::GameCoreFunction<char const*(__fastcall*)(GameCore::Exports::Definitions*, GameCore::FeatureTypes)> f{
            "?GetTypeName@Definitions@Exports@GameCore@@UEAAPEBDW4FeatureTypes@3@@Z", 0x595490 };
        return f(this, a0);
    }

    // 0x595510  GetTypeName(enum GameCore::GameSpeedTypes))
    char const* GetTypeName(GameCore::GameSpeedTypes a0) {
        static Civ6SDK::GameCoreFunction<char const*(__fastcall*)(GameCore::Exports::Definitions*, GameCore::GameSpeedTypes)> f{
            "?GetTypeName@Definitions@Exports@GameCore@@UEAAPEBDW4GameSpeedTypes@3@@Z", 0x595510 };
        return f(this, a0);
    }

    // 0x595610  GetTypeName(enum GameCore::GossipTypes))
    char const* GetTypeName(GameCore::GossipTypes a0) {
        static Civ6SDK::GameCoreFunction<char const*(__fastcall*)(GameCore::Exports::Definitions*, GameCore::GossipTypes)> f{
            "?GetTypeName@Definitions@Exports@GameCore@@UEAAPEBDW4GossipTypes@3@@Z", 0x595610 };
        return f(this, a0);
    }

    // 0x595690  GetTypeName(enum GameCore::GovernmentTypes))
    char const* GetTypeName(GameCore::GovernmentTypes a0) {
        static Civ6SDK::GameCoreFunction<char const*(__fastcall*)(GameCore::Exports::Definitions*, GameCore::GovernmentTypes)> f{
            "?GetTypeName@Definitions@Exports@GameCore@@UEAAPEBDW4GovernmentTypes@3@@Z", 0x595690 };
        return f(this, a0);
    }

    // 0x595710  GetTypeName(enum GameCore::GreatPersonIndividualTypes))
    char const* GetTypeName(GameCore::GreatPersonIndividualTypes a0) {
        static Civ6SDK::GameCoreFunction<char const*(__fastcall*)(GameCore::Exports::Definitions*, GameCore::GreatPersonIndividualTypes)> f{
            "?GetTypeName@Definitions@Exports@GameCore@@UEAAPEBDW4GreatPersonIndividualTypes@3@@Z", 0x595710 };
        return f(this, a0);
    }

    // 0x595780  GetTypeName(enum GameCore::HandicapTypes))
    // （曾发生迁移错名，已按 getter 代码真值在 IDA 修正并重导出 symdb，符号正常解析。）
    char const* GetTypeName(GameCore::HandicapTypes a0) {
        static Civ6SDK::GameCoreFunction<char const*(__fastcall*)(GameCore::Exports::Definitions*, GameCore::HandicapTypes)> f{
            "?GetTypeName@Definitions@Exports@GameCore@@UEAAPEBDW4HandicapTypes@3@@Z", 0x595780 };
        return f(this, a0);
    }

    // 0x595800  GetTypeName(enum GameCore::ImprovementTypes))
    char const* GetTypeName(GameCore::ImprovementTypes a0) {
        static Civ6SDK::GameCoreFunction<char const*(__fastcall*)(GameCore::Exports::Definitions*, GameCore::ImprovementTypes)> f{
            "?GetTypeName@Definitions@Exports@GameCore@@UEAAPEBDW4ImprovementTypes@3@@Z", 0x595800 };
        return f(this, a0);
    }

    // 0x595870  GetTypeName(enum GameCore::LeaderTypes))
    char const* GetTypeName(GameCore::LeaderTypes a0) {
        static Civ6SDK::GameCoreFunction<char const*(__fastcall*)(GameCore::Exports::Definitions*, GameCore::LeaderTypes)> f{
            "?GetTypeName@Definitions@Exports@GameCore@@UEAAPEBDW4LeaderTypes@3@@Z", 0x595870 };
        return f(this, a0);
    }

    // 0x5958f0  GetTypeName(enum GameCore::MapSizeTypes))
    char const* GetTypeName(GameCore::MapSizeTypes a0) {
        static Civ6SDK::GameCoreFunction<char const*(__fastcall*)(GameCore::Exports::Definitions*, GameCore::MapSizeTypes)> f{
            "?GetTypeName@Definitions@Exports@GameCore@@UEAAPEBDW4MapSizeTypes@3@@Z", 0x5958f0 };
        return f(this, a0);
    }

    // 0x595970  GetTypeName(enum GameCore::MomentTypes))
    char const* GetTypeName(GameCore::MomentTypes a0) {
        static Civ6SDK::GameCoreFunction<char const*(__fastcall*)(GameCore::Exports::Definitions*, GameCore::MomentTypes)> f{
            "?GetTypeName@Definitions@Exports@GameCore@@UEAAPEBDW4MomentTypes@3@@Z", 0x595970 };
        return f(this, a0);
    }

    // 0x5959f0  GetTypeName(enum GameCore::PolicyTypes))
    char const* GetTypeName(GameCore::PolicyTypes a0) {
        static Civ6SDK::GameCoreFunction<char const*(__fastcall*)(GameCore::Exports::Definitions*, GameCore::PolicyTypes)> f{
            "?GetTypeName@Definitions@Exports@GameCore@@UEAAPEBDW4PolicyTypes@3@@Z", 0x5959f0 };
        return f(this, a0);
    }

    // 0x595A70  GetTypeName(enum GameCore::ProjectTypes))
    char const* GetTypeName(GameCore::ProjectTypes a0) {
        static Civ6SDK::GameCoreFunction<char const*(__fastcall*)(GameCore::Exports::Definitions*, GameCore::ProjectTypes)> f{
            "?GetTypeName@Definitions@Exports@GameCore@@UEAAPEBDW4ProjectTypes@3@@Z", 0x595a70 };
        return f(this, a0);
    }

    // 0x595AF0  GetTypeName(enum GameCore::RandomEventTypes))
    char const* GetTypeName(GameCore::RandomEventTypes a0) {
        static Civ6SDK::GameCoreFunction<char const*(__fastcall*)(GameCore::Exports::Definitions*, GameCore::RandomEventTypes)> f{
            "?GetTypeName@Definitions@Exports@GameCore@@UEAAPEBDW4RandomEventTypes@3@@Z", 0x595af0 };
        return f(this, a0);
    }

    // 0x595B70  GetTypeName(enum GameCore::ReligionTypes))
    char const* GetTypeName(GameCore::ReligionTypes a0) {
        static Civ6SDK::GameCoreFunction<char const*(__fastcall*)(GameCore::Exports::Definitions*, GameCore::ReligionTypes)> f{
            "?GetTypeName@Definitions@Exports@GameCore@@UEAAPEBDW4ReligionTypes@3@@Z", 0x595b70 };
        return f(this, a0);
    }

    // 0x595BF0  GetTypeName(enum GameCore::ResourceTypes))
    char const* GetTypeName(GameCore::ResourceTypes a0) {
        static Civ6SDK::GameCoreFunction<char const*(__fastcall*)(GameCore::Exports::Definitions*, GameCore::ResourceTypes)> f{
            "?GetTypeName@Definitions@Exports@GameCore@@UEAAPEBDW4ResourceTypes@3@@Z", 0x595bf0 };
        return f(this, a0);
    }

    // 0x595C70  GetTypeName(enum GameCore::RouteTypes))
    char const* GetTypeName(GameCore::RouteTypes a0) {
        static Civ6SDK::GameCoreFunction<char const*(__fastcall*)(GameCore::Exports::Definitions*, GameCore::RouteTypes)> f{
            "?GetTypeName@Definitions@Exports@GameCore@@UEAAPEBDW4RouteTypes@3@@Z", 0x595c70 };
        return f(this, a0);
    }

    // 0x595CF0  GetTypeName(enum GameCore::TechTypes))
    char const* GetTypeName(GameCore::TechTypes a0) {
        static Civ6SDK::GameCoreFunction<char const*(__fastcall*)(GameCore::Exports::Definitions*, GameCore::TechTypes)> f{
            "?GetTypeName@Definitions@Exports@GameCore@@UEAAPEBDW4TechTypes@3@@Z", 0x595cf0 };
        return f(this, a0);
    }

    // 0x595D70  GetTypeName(enum GameCore::TerrainClassTypes))
    char const* GetTypeName(GameCore::TerrainClassTypes a0) {
        static Civ6SDK::GameCoreFunction<char const*(__fastcall*)(GameCore::Exports::Definitions*, GameCore::TerrainClassTypes)> f{
            "?GetTypeName@Definitions@Exports@GameCore@@UEAAPEBDW4TerrainClassTypes@3@@Z", 0x595d70 };
        return f(this, a0);
    }

    // 0x595DF0  GetTypeName(enum GameCore::TerrainTypes))
    char const* GetTypeName(GameCore::TerrainTypes a0) {
        static Civ6SDK::GameCoreFunction<char const*(__fastcall*)(GameCore::Exports::Definitions*, GameCore::TerrainTypes)> f{
            "?GetTypeName@Definitions@Exports@GameCore@@UEAAPEBDW4TerrainTypes@3@@Z", 0x595df0 };
        return f(this, a0);
    }

    // 0x595E70  GetTypeName(enum GameCore::TurnTimerTypes))
    char const* GetTypeName(GameCore::TurnTimerTypes a0) {
        static Civ6SDK::GameCoreFunction<char const*(__fastcall*)(GameCore::Exports::Definitions*, GameCore::TurnTimerTypes)> f{
            "?GetTypeName@Definitions@Exports@GameCore@@UEAAPEBDW4TurnTimerTypes@3@@Z", 0x595e70 };
        return f(this, a0);
    }

    // 0x595F70  GetTypeName(enum GameCore::UnitAbilityTypes))
    char const* GetTypeName(GameCore::UnitAbilityTypes a0) {
        static Civ6SDK::GameCoreFunction<char const*(__fastcall*)(GameCore::Exports::Definitions*, GameCore::UnitAbilityTypes)> f{
            "?GetTypeName@Definitions@Exports@GameCore@@UEAAPEBDW4UnitAbilityTypes@3@@Z", 0x595f70 };
        return f(this, a0);
    }

    // 0x595FF0  GetTypeName(enum GameCore::UnitPromotionTypes))
    char const* GetTypeName(GameCore::UnitPromotionTypes a0) {
        static Civ6SDK::GameCoreFunction<char const*(__fastcall*)(GameCore::Exports::Definitions*, GameCore::UnitPromotionTypes)> f{
            "?GetTypeName@Definitions@Exports@GameCore@@UEAAPEBDW4UnitPromotionTypes@3@@Z", 0x595ff0 };
        return f(this, a0);
    }

    // 0x596070  GetTypeName(enum GameCore::UnitTypes))
    char const* GetTypeName(GameCore::UnitTypes a0) {
        static Civ6SDK::GameCoreFunction<char const*(__fastcall*)(GameCore::Exports::Definitions*, GameCore::UnitTypes)> f{
            "?GetTypeName@Definitions@Exports@GameCore@@UEAAPEBDW4UnitTypes@3@@Z", 0x596070 };
        return f(this, a0);
    }

    // 0x5960E0  GetTypeName(enum GameCore::VictoryTypes))
    char const* GetTypeName(GameCore::VictoryTypes a0) {
        static Civ6SDK::GameCoreFunction<char const*(__fastcall*)(GameCore::Exports::Definitions*, GameCore::VictoryTypes)> f{
            "?GetTypeName@Definitions@Exports@GameCore@@UEAAPEBDW4VictoryTypes@3@@Z", 0x5960e0 };
        return f(this, a0);
    }

    // 0x596160  GetTypeName(enum GameCore::WMDTypes))
    char const* GetTypeName(GameCore::WMDTypes a0) {
        static Civ6SDK::GameCoreFunction<char const*(__fastcall*)(GameCore::Exports::Definitions*, GameCore::WMDTypes)> f{
            "?GetTypeName@Definitions@Exports@GameCore@@UEAAPEBDW4WMDTypes@3@@Z", 0x596160 };
        return f(this, a0);
    }

    // 0x5961E0  GetTypeName(enum GameCore::YieldTypes))
    char const* GetTypeName(GameCore::YieldTypes a0) {
        static Civ6SDK::GameCoreFunction<char const*(__fastcall*)(GameCore::Exports::Definitions*, GameCore::YieldTypes)> f{
            "?GetTypeName@Definitions@Exports@GameCore@@UEAAPEBDW4YieldTypes@3@@Z", 0x5961e0 };
        return f(this, a0);
    }
};

}  // namespace Exports
}  // namespace GameCore

