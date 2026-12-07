#pragma once
// ============================================================================
// Civ6SDK/GameCore/Managers/Congress.h
//
// GameCore::Congress::Manager —— 实体管理器。
//
// 签名来自 GameCore_XP2_FinalRelease.map（编译器产物），
// 并用 tools/rva_to_symbol.exe 批量确认在 Loader 符号库中存在。
// 只收两者都有的。
//
// 注释里的 0xXXXXXX 是当前版本 RVA（symdb 结果），换版本会变，
// 只作排查参照；实际调用走符号名。
// ============================================================================

#include "Civ6SDK/GameCore/Entities/Common.h"

namespace GameCore::Congress {

class Manager {
public:
    // 0x3BDAE0  IsInSession(void) const
    bool const IsInSession() const {
        static Civ6SDK::GameCoreFunction<bool const(__fastcall*)(const GameCore::Congress::Manager*)> f{
            "?IsInSession@Manager@Congress@GameCore@@QEBA?B_NXZ", 0x3bdae0 };
        return f(this);
    }

    // 0x30A100  BuildingTypes const &, int)
    bool SubmitResolutionDecisionFromUi(GameCore::PlayerTypes a0, GameCore::ResolutionTypes a1, GameCore::BuildingTypes const& a2, int a3) {
        static Civ6SDK::GameCoreFunction<bool(__fastcall*)(GameCore::Congress::Manager*, GameCore::PlayerTypes, GameCore::ResolutionTypes, GameCore::BuildingTypes const&, int)> f{
            "??$SubmitResolutionDecisionFromUi@W4BuildingTypes@GameCore@@@Manager@Congress@GameCore@@QEAA_NW4PlayerTypes@2@W4ResolutionTypes@2@AEBW4BuildingTypes@2@H@Z", 0x309340 };
        return f(this, a0, a1, a2, a3);
    }

    // 0x30A2D0  DistrictTypes const &, int)
    bool SubmitResolutionDecisionFromUi(GameCore::PlayerTypes a0, GameCore::ResolutionTypes a1, GameCore::DistrictTypes const& a2, int a3) {
        static Civ6SDK::GameCoreFunction<bool(__fastcall*)(GameCore::Congress::Manager*, GameCore::PlayerTypes, GameCore::ResolutionTypes, GameCore::DistrictTypes const&, int)> f{
            "??$SubmitResolutionDecisionFromUi@W4DistrictTypes@GameCore@@@Manager@Congress@GameCore@@QEAA_NW4PlayerTypes@2@W4ResolutionTypes@2@AEBW4DistrictTypes@2@H@Z", 0x309510 };
        return f(this, a0, a1, a2, a3);
    }

    // 0x30A4A0  FeatureTypes const &, int)
    bool SubmitResolutionDecisionFromUi(GameCore::PlayerTypes a0, GameCore::ResolutionTypes a1, GameCore::FeatureTypes const& a2, int a3) {
        static Civ6SDK::GameCoreFunction<bool(__fastcall*)(GameCore::Congress::Manager*, GameCore::PlayerTypes, GameCore::ResolutionTypes, GameCore::FeatureTypes const&, int)> f{
            "??$SubmitResolutionDecisionFromUi@W4FeatureTypes@GameCore@@@Manager@Congress@GameCore@@QEAA_NW4PlayerTypes@2@W4ResolutionTypes@2@AEBW4FeatureTypes@2@H@Z", 0x3096e0 };
        return f(this, a0, a1, a2, a3);
    }

    // 0x30A840  GovernorTypes const &, int)
    bool SubmitResolutionDecisionFromUi(GameCore::PlayerTypes a0, GameCore::ResolutionTypes a1, GameCore::GovernorTypes const& a2, int a3) {
        static Civ6SDK::GameCoreFunction<bool(__fastcall*)(GameCore::Congress::Manager*, GameCore::PlayerTypes, GameCore::ResolutionTypes, GameCore::GovernorTypes const&, int)> f{
            "??$SubmitResolutionDecisionFromUi@W4GovernorTypes@GameCore@@@Manager@Congress@GameCore@@QEAA_NW4PlayerTypes@2@W4ResolutionTypes@2@AEBW4GovernorTypes@2@H@Z", 0x309a80 };
        return f(this, a0, a1, a2, a3);
    }

    // 0x30AA10  GreatPersonClassTypes const &, int)
    bool SubmitResolutionDecisionFromUi(GameCore::PlayerTypes a0, GameCore::ResolutionTypes a1, GameCore::GreatPersonClassTypes const& a2, int a3) {
        static Civ6SDK::GameCoreFunction<bool(__fastcall*)(GameCore::Congress::Manager*, GameCore::PlayerTypes, GameCore::ResolutionTypes, GameCore::GreatPersonClassTypes const&, int)> f{
            "??$SubmitResolutionDecisionFromUi@W4GreatPersonClassTypes@GameCore@@@Manager@Congress@GameCore@@QEAA_NW4PlayerTypes@2@W4ResolutionTypes@2@AEBW4GreatPersonClassTypes@2@H@Z", 0x309c50 };
        return f(this, a0, a1, a2, a3);
    }

    // 0x30ABE0  GreatWorkObjectTypes const &, int)
    bool SubmitResolutionDecisionFromUi(GameCore::PlayerTypes a0, GameCore::ResolutionTypes a1, GameCore::GreatWorkObjectTypes const& a2, int a3) {
        static Civ6SDK::GameCoreFunction<bool(__fastcall*)(GameCore::Congress::Manager*, GameCore::PlayerTypes, GameCore::ResolutionTypes, GameCore::GreatWorkObjectTypes const&, int)> f{
            "??$SubmitResolutionDecisionFromUi@W4GreatWorkObjectTypes@GameCore@@@Manager@Congress@GameCore@@QEAA_NW4PlayerTypes@2@W4ResolutionTypes@2@AEBW4GreatWorkObjectTypes@2@H@Z", 0x309e20 };
        return f(this, a0, a1, a2, a3);
    }

    // 0x30ADB0  MinorCivBonusTypes const &, int)
    bool SubmitResolutionDecisionFromUi(GameCore::PlayerTypes a0, GameCore::ResolutionTypes a1, GameCore::MinorCivBonusTypes const& a2, int a3) {
        static Civ6SDK::GameCoreFunction<bool(__fastcall*)(GameCore::Congress::Manager*, GameCore::PlayerTypes, GameCore::ResolutionTypes, GameCore::MinorCivBonusTypes const&, int)> f{
            "??$SubmitResolutionDecisionFromUi@W4MinorCivBonusTypes@GameCore@@@Manager@Congress@GameCore@@QEAA_NW4PlayerTypes@2@W4ResolutionTypes@2@AEBW4MinorCivBonusTypes@2@H@Z", 0x309ff0 };
        return f(this, a0, a1, a2, a3);
    }

    // 0x30AF80  PlayerTypes const &, int)
    bool SubmitResolutionDecisionFromUi(GameCore::PlayerTypes a0, GameCore::ResolutionTypes a1, GameCore::PlayerTypes const& a2, int a3) {
        static Civ6SDK::GameCoreFunction<bool(__fastcall*)(GameCore::Congress::Manager*, GameCore::PlayerTypes, GameCore::ResolutionTypes, GameCore::PlayerTypes const&, int)> f{
            "??$SubmitResolutionDecisionFromUi@W4PlayerTypes@GameCore@@@Manager@Congress@GameCore@@QEAA_NW4PlayerTypes@2@W4ResolutionTypes@2@AEBW432@H@Z", 0x30a1c0 };
        return f(this, a0, a1, a2, a3);
    }

    // 0x30B320  ProjectTypes const &, int)
    bool SubmitResolutionDecisionFromUi(GameCore::PlayerTypes a0, GameCore::ResolutionTypes a1, GameCore::ProjectTypes const& a2, int a3) {
        static Civ6SDK::GameCoreFunction<bool(__fastcall*)(GameCore::Congress::Manager*, GameCore::PlayerTypes, GameCore::ResolutionTypes, GameCore::ProjectTypes const&, int)> f{
            "??$SubmitResolutionDecisionFromUi@W4ProjectTypes@GameCore@@@Manager@Congress@GameCore@@QEAA_NW4PlayerTypes@2@W4ResolutionTypes@2@AEBW4ProjectTypes@2@H@Z", 0x30a560 };
        return f(this, a0, a1, a2, a3);
    }

    // 0x30B890  UnitOperationTypes const &, int)
    bool SubmitResolutionDecisionFromUi(GameCore::PlayerTypes a0, GameCore::ResolutionTypes a1, GameCore::UnitOperationTypes const& a2, int a3) {
        static Civ6SDK::GameCoreFunction<bool(__fastcall*)(GameCore::Congress::Manager*, GameCore::PlayerTypes, GameCore::ResolutionTypes, GameCore::UnitOperationTypes const&, int)> f{
            "??$SubmitResolutionDecisionFromUi@W4UnitOperationTypes@GameCore@@@Manager@Congress@GameCore@@QEAA_NW4PlayerTypes@2@W4ResolutionTypes@2@AEBW4UnitOperationTypes@2@H@Z", 0x30aad0 };
        return f(this, a0, a1, a2, a3);
    }

    // 0x30BA60  UnitPromotionClassTypes const &, int)
    bool SubmitResolutionDecisionFromUi(GameCore::PlayerTypes a0, GameCore::ResolutionTypes a1, GameCore::UnitPromotionClassTypes const& a2, int a3) {
        static Civ6SDK::GameCoreFunction<bool(__fastcall*)(GameCore::Congress::Manager*, GameCore::PlayerTypes, GameCore::ResolutionTypes, GameCore::UnitPromotionClassTypes const&, int)> f{
            "??$SubmitResolutionDecisionFromUi@W4UnitPromotionClassTypes@GameCore@@@Manager@Congress@GameCore@@QEAA_NW4PlayerTypes@2@W4ResolutionTypes@2@AEBW4UnitPromotionClassTypes@2@H@Z", 0x30aca0 };
        return f(this, a0, a1, a2, a3);
    }

    // 0x30BC10  YieldTypes const &, int)
    bool SubmitResolutionDecisionFromUi(GameCore::PlayerTypes a0, GameCore::ResolutionTypes a1, GameCore::YieldTypes const& a2, int a3) {
        static Civ6SDK::GameCoreFunction<bool(__fastcall*)(GameCore::Congress::Manager*, GameCore::PlayerTypes, GameCore::ResolutionTypes, GameCore::YieldTypes const&, int)> f{
            "??$SubmitResolutionDecisionFromUi@W4YieldTypes@GameCore@@@Manager@Congress@GameCore@@QEAA_NW4PlayerTypes@2@W4ResolutionTypes@2@AEBW4YieldTypes@2@H@Z", 0x30ae50 };
        return f(this, a0, a1, a2, a3);
    }

    // 0x3BB7B0  AwardFavor(void)
    void AwardFavor() {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Congress::Manager*)> f{
            "?AwardFavor@Manager@Congress@GameCore@@AEAAXXZ", 0x3bb7b0 };
        f(this);
    }

    // 0x3BC080  PlayerTypes) const
    int CalculateCO2Favor(GameCore::PlayerTypes a0) const {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(const GameCore::Congress::Manager*, GameCore::PlayerTypes)> f{
            "?CalculateCO2Favor@Manager@Congress@GameCore@@QEBAHW4PlayerTypes@3@@Z", 0x3bb940 };
        return f(this, a0);
    }

    // 0x3BC150  PlayerTypes) const
    int CalculateGrievancesFavor(GameCore::PlayerTypes a0) const {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(const GameCore::Congress::Manager*, GameCore::PlayerTypes)> f{
            "?CalculateGrievancesFavor@Manager@Congress@GameCore@@QEBAHW4PlayerTypes@3@@Z", 0x3bba10 };
        return f(this, a0);
    }

    // 0x3BC220  PlayerTypes) const
    int CalculateOriginalCapitalFavor(GameCore::PlayerTypes a0) const {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(const GameCore::Congress::Manager*, GameCore::PlayerTypes)> f{
            "?CalculateOriginalCapitalFavor@Manager@Congress@GameCore@@QEBAHW4PlayerTypes@3@@Z", 0x3bbae0 };
        return f(this, a0);
    }

    // 0x3BC2D0  PlayerTypes) const
    int CalculateSuzerainFavor(GameCore::PlayerTypes a0) const {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(const GameCore::Congress::Manager*, GameCore::PlayerTypes)> f{
            "?CalculateSuzerainFavor@Manager@Congress@GameCore@@QEBAHW4PlayerTypes@3@@Z", 0x3bbb90 };
        return f(this, a0);
    }

    // 0x3BBC80  CanCallSpecialSession(void) const
    bool CanCallSpecialSession() const {
        static Civ6SDK::GameCoreFunction<bool(__fastcall*)(const GameCore::Congress::Manager*)> f{
            "?CanCallSpecialSession@Manager@Congress@GameCore@@QEBA_NXZ", 0x3bbc80 };
        return f(this);
    }

    // 0x3BC060  DoTurn(void)
    void DoTurn() {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Congress::Manager*)> f{
            "?DoTurn@Manager@Congress@GameCore@@UEAAXXZ", 0x3bc060 };
        f(this);
    }

    // 0x3BC360  FindDiscussionInjections(void)
    void FindDiscussionInjections() {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Congress::Manager*)> f{
            "?FindDiscussionInjections@Manager@Congress@GameCore@@AEAAXXZ", 0x3bc360 };
        f(this);
    }

    // 0x3BDBB0  ResolutionTypes) const
    char const* GetResolutionTypeString(GameCore::ResolutionTypes a0) const {
        static Civ6SDK::GameCoreFunction<char const*(__fastcall*)(const GameCore::Congress::Manager*, GameCore::ResolutionTypes)> f{
            "?GetResolutionTypeString@Manager@Congress@GameCore@@QEBAPEBDW4ResolutionTypes@3@@Z", 0x3bd470 };
        return f(this, a0);
    }

    // 0x3BD6A0  GetTurnsUntilNextNormalSession(void) const
    int GetTurnsUntilNextNormalSession() const {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(const GameCore::Congress::Manager*)> f{
            "?GetTurnsUntilNextNormalSession@Manager@Congress@GameCore@@QEBAHXZ", 0x3bd6a0 };
        return f(this);
    }

    // 0x3BD730  GetWorldCongressHasDiscussions(void) const
    bool const GetWorldCongressHasDiscussions() const {
        static Civ6SDK::GameCoreFunction<bool const(__fastcall*)(const GameCore::Congress::Manager*)> f{
            "?GetWorldCongressHasDiscussions@Manager@Congress@GameCore@@QEBA?B_NXZ", 0x3bd730 };
        return f(this);
    }

    // 0x3BDBA0  OnNewPhaseStarted(int)
    void OnNewPhaseStarted(int a0) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Congress::Manager*, int)> f{
            "?OnNewPhaseStarted@Manager@Congress@GameCore@@AEAAXH@Z", 0x3bdba0 };
        f(this, a0);
    }

    // 0x3BF140  OnPhaseEnded(void)
    void OnPhaseEnded() {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Congress::Manager*)> f{
            "?OnPhaseEnded@Manager@Congress@GameCore@@AEAAXXZ", 0x3bf140 };
        f(this);
    }

    // 0x3BFB40  PlayerTypes)
    void OnPlayerTurnStarted(GameCore::PlayerTypes a0) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Congress::Manager*, GameCore::PlayerTypes)> f{
            "?OnPlayerTurnStarted@Manager@Congress@GameCore@@AEAAXW4PlayerTypes@3@@Z", 0x3bf400 };
        f(this, a0);
    }

    // 0x3BFA50  RemoveEffects(void)
    void RemoveEffects() {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Congress::Manager*)> f{
            "?RemoveEffects@Manager@Congress@GameCore@@AEAAXXZ", 0x3bfa50 };
        f(this);
    }

    // 0x3C0230  StoreFavorEnteringCongress(void)
    void StoreFavorEnteringCongress() {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Congress::Manager*)> f{
            "?StoreFavorEnteringCongress@Manager@Congress@GameCore@@QEAAXXZ", 0x3c0230 };
        f(this);
    }

    // 0x3C0BA0  ResolutionTypes, int)
    bool SubmitResolutionVotes(GameCore::PlayerTypes a0, GameCore::ResolutionTypes a1, int a2) {
        static Civ6SDK::GameCoreFunction<bool(__fastcall*)(GameCore::Congress::Manager*, GameCore::PlayerTypes, GameCore::ResolutionTypes, int)> f{
            "?SubmitResolutionVotes@Manager@Congress@GameCore@@QEAA_NW4PlayerTypes@3@W4ResolutionTypes@3@H@Z", 0x3c0460 };
        return f(this, a0, a1, a2);
    }

    // 0x3C0750  Uninitialize(void)
    void Uninitialize() {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Congress::Manager*)> f{
            "?Uninitialize@Manager@Congress@GameCore@@UEAAXXZ", 0x3c0750 };
        f(this);
    }

    // 0x405B50  BuildingTypes const &, int)
    bool SubmitResolutionDecision(GameCore::PlayerTypes a0, GameCore::ResolutionTypes a1, GameCore::BuildingTypes const& a2, int a3) {
        static Civ6SDK::GameCoreFunction<bool(__fastcall*)(GameCore::Congress::Manager*, GameCore::PlayerTypes, GameCore::ResolutionTypes, GameCore::BuildingTypes const&, int)> f{
            "??$SubmitResolutionDecision@W4BuildingTypes@GameCore@@@Manager@Congress@GameCore@@QEAA_NW4PlayerTypes@2@W4ResolutionTypes@2@AEBW4BuildingTypes@2@H@Z", 0x405b30 };
        return f(this, a0, a1, a2, a3);
    }

    // 0x405C40  DistrictTypes const &, int)
    bool SubmitResolutionDecision(GameCore::PlayerTypes a0, GameCore::ResolutionTypes a1, GameCore::DistrictTypes const& a2, int a3) {
        static Civ6SDK::GameCoreFunction<bool(__fastcall*)(GameCore::Congress::Manager*, GameCore::PlayerTypes, GameCore::ResolutionTypes, GameCore::DistrictTypes const&, int)> f{
            "??$SubmitResolutionDecision@W4DistrictTypes@GameCore@@@Manager@Congress@GameCore@@QEAA_NW4PlayerTypes@2@W4ResolutionTypes@2@AEBW4DistrictTypes@2@H@Z", 0x405c20 };
        return f(this, a0, a1, a2, a3);
    }

    // 0x405D30  FeatureTypes const &, int)
    bool SubmitResolutionDecision(GameCore::PlayerTypes a0, GameCore::ResolutionTypes a1, GameCore::FeatureTypes const& a2, int a3) {
        static Civ6SDK::GameCoreFunction<bool(__fastcall*)(GameCore::Congress::Manager*, GameCore::PlayerTypes, GameCore::ResolutionTypes, GameCore::FeatureTypes const&, int)> f{
            "??$SubmitResolutionDecision@W4FeatureTypes@GameCore@@@Manager@Congress@GameCore@@QEAA_NW4PlayerTypes@2@W4ResolutionTypes@2@AEBW4FeatureTypes@2@H@Z", 0x405d10 };
        return f(this, a0, a1, a2, a3);
    }

    // 0x405F10  GovernorTypes const &, int)
    bool SubmitResolutionDecision(GameCore::PlayerTypes a0, GameCore::ResolutionTypes a1, GameCore::GovernorTypes const& a2, int a3) {
        static Civ6SDK::GameCoreFunction<bool(__fastcall*)(GameCore::Congress::Manager*, GameCore::PlayerTypes, GameCore::ResolutionTypes, GameCore::GovernorTypes const&, int)> f{
            "??$SubmitResolutionDecision@W4GovernorTypes@GameCore@@@Manager@Congress@GameCore@@QEAA_NW4PlayerTypes@2@W4ResolutionTypes@2@AEBW4GovernorTypes@2@H@Z", 0x405ef0 };
        return f(this, a0, a1, a2, a3);
    }

    // 0x406000  GreatPersonClassTypes const &, int)
    bool SubmitResolutionDecision(GameCore::PlayerTypes a0, GameCore::ResolutionTypes a1, GameCore::GreatPersonClassTypes const& a2, int a3) {
        static Civ6SDK::GameCoreFunction<bool(__fastcall*)(GameCore::Congress::Manager*, GameCore::PlayerTypes, GameCore::ResolutionTypes, GameCore::GreatPersonClassTypes const&, int)> f{
            "??$SubmitResolutionDecision@W4GreatPersonClassTypes@GameCore@@@Manager@Congress@GameCore@@QEAA_NW4PlayerTypes@2@W4ResolutionTypes@2@AEBW4GreatPersonClassTypes@2@H@Z", 0x405fe0 };
        return f(this, a0, a1, a2, a3);
    }

    // 0x4060F0  GreatWorkObjectTypes const &, int)
    bool SubmitResolutionDecision(GameCore::PlayerTypes a0, GameCore::ResolutionTypes a1, GameCore::GreatWorkObjectTypes const& a2, int a3) {
        static Civ6SDK::GameCoreFunction<bool(__fastcall*)(GameCore::Congress::Manager*, GameCore::PlayerTypes, GameCore::ResolutionTypes, GameCore::GreatWorkObjectTypes const&, int)> f{
            "??$SubmitResolutionDecision@W4GreatWorkObjectTypes@GameCore@@@Manager@Congress@GameCore@@QEAA_NW4PlayerTypes@2@W4ResolutionTypes@2@AEBW4GreatWorkObjectTypes@2@H@Z", 0x4060d0 };
        return f(this, a0, a1, a2, a3);
    }

    // 0x4061E0  MinorCivBonusTypes const &, int)
    bool SubmitResolutionDecision(GameCore::PlayerTypes a0, GameCore::ResolutionTypes a1, GameCore::MinorCivBonusTypes const& a2, int a3) {
        static Civ6SDK::GameCoreFunction<bool(__fastcall*)(GameCore::Congress::Manager*, GameCore::PlayerTypes, GameCore::ResolutionTypes, GameCore::MinorCivBonusTypes const&, int)> f{
            "??$SubmitResolutionDecision@W4MinorCivBonusTypes@GameCore@@@Manager@Congress@GameCore@@QEAA_NW4PlayerTypes@2@W4ResolutionTypes@2@AEBW4MinorCivBonusTypes@2@H@Z", 0x4061c0 };
        return f(this, a0, a1, a2, a3);
    }

    // 0x4062D0  PlayerTypes const &, int)
    bool SubmitResolutionDecision(GameCore::PlayerTypes a0, GameCore::ResolutionTypes a1, GameCore::PlayerTypes const& a2, int a3) {
        static Civ6SDK::GameCoreFunction<bool(__fastcall*)(GameCore::Congress::Manager*, GameCore::PlayerTypes, GameCore::ResolutionTypes, GameCore::PlayerTypes const&, int)> f{
            "??$SubmitResolutionDecision@W4PlayerTypes@GameCore@@@Manager@Congress@GameCore@@QEAA_NW4PlayerTypes@2@W4ResolutionTypes@2@AEBW432@H@Z", 0x4062b0 };
        return f(this, a0, a1, a2, a3);
    }

    // 0x4064B0  ProjectTypes const &, int)
    bool SubmitResolutionDecision(GameCore::PlayerTypes a0, GameCore::ResolutionTypes a1, GameCore::ProjectTypes const& a2, int a3) {
        static Civ6SDK::GameCoreFunction<bool(__fastcall*)(GameCore::Congress::Manager*, GameCore::PlayerTypes, GameCore::ResolutionTypes, GameCore::ProjectTypes const&, int)> f{
            "??$SubmitResolutionDecision@W4ProjectTypes@GameCore@@@Manager@Congress@GameCore@@QEAA_NW4PlayerTypes@2@W4ResolutionTypes@2@AEBW4ProjectTypes@2@H@Z", 0x406490 };
        return f(this, a0, a1, a2, a3);
    }

    // 0x4065A0  ReligionTypes const &, int)
    bool SubmitResolutionDecision(GameCore::PlayerTypes a0, GameCore::ResolutionTypes a1, GameCore::ReligionTypes const& a2, int a3) {
        static Civ6SDK::GameCoreFunction<bool(__fastcall*)(GameCore::Congress::Manager*, GameCore::PlayerTypes, GameCore::ResolutionTypes, GameCore::ReligionTypes const&, int)> f{
            "??$SubmitResolutionDecision@W4ReligionTypes@GameCore@@@Manager@Congress@GameCore@@QEAA_NW4PlayerTypes@2@W4ResolutionTypes@2@AEBW4ReligionTypes@2@H@Z", 0x406580 };
        return f(this, a0, a1, a2, a3);
    }

    // 0x406780  UnitOperationTypes const &, int)
    bool SubmitResolutionDecision(GameCore::PlayerTypes a0, GameCore::ResolutionTypes a1, GameCore::UnitOperationTypes const& a2, int a3) {
        static Civ6SDK::GameCoreFunction<bool(__fastcall*)(GameCore::Congress::Manager*, GameCore::PlayerTypes, GameCore::ResolutionTypes, GameCore::UnitOperationTypes const&, int)> f{
            "??$SubmitResolutionDecision@W4UnitOperationTypes@GameCore@@@Manager@Congress@GameCore@@QEAA_NW4PlayerTypes@2@W4ResolutionTypes@2@AEBW4UnitOperationTypes@2@H@Z", 0x406760 };
        return f(this, a0, a1, a2, a3);
    }

    // 0x406870  UnitPromotionClassTypes const &, int)
    bool SubmitResolutionDecision(GameCore::PlayerTypes a0, GameCore::ResolutionTypes a1, GameCore::UnitPromotionClassTypes const& a2, int a3) {
        static Civ6SDK::GameCoreFunction<bool(__fastcall*)(GameCore::Congress::Manager*, GameCore::PlayerTypes, GameCore::ResolutionTypes, GameCore::UnitPromotionClassTypes const&, int)> f{
            "??$SubmitResolutionDecision@W4UnitPromotionClassTypes@GameCore@@@Manager@Congress@GameCore@@QEAA_NW4PlayerTypes@2@W4ResolutionTypes@2@AEBW4UnitPromotionClassTypes@2@H@Z", 0x406850 };
        return f(this, a0, a1, a2, a3);
    }

    // 0x406950  YieldTypes const &, int)
    bool SubmitResolutionDecision(GameCore::PlayerTypes a0, GameCore::ResolutionTypes a1, GameCore::YieldTypes const& a2, int a3) {
        static Civ6SDK::GameCoreFunction<bool(__fastcall*)(GameCore::Congress::Manager*, GameCore::PlayerTypes, GameCore::ResolutionTypes, GameCore::YieldTypes const&, int)> f{
            "??$SubmitResolutionDecision@W4YieldTypes@GameCore@@@Manager@Congress@GameCore@@QEAA_NW4PlayerTypes@2@W4ResolutionTypes@2@AEBW4YieldTypes@2@H@Z", 0x406930 };
        return f(this, a0, a1, a2, a3);
    }
};

}  // namespace GameCore::Congress
