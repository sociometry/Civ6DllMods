#pragma once
// ============================================================================
// Civ6SDK/GameCore/Effects/GameEventHandler.h
//
// GameEffects::GameEventHandler —— 效果系统的事件分发入口 —— 48/49 = 98%
//
// 签名来自 GameCore_XP2_FinalRelease.map，用 tools/rva_to_symbol.exe
// 确认在 Loader 符号库中存在。只收两者都有的。
// ============================================================================

#include "Civ6SDK/GameCore/Entities/Common.h"

struct lua_State;

namespace GameEffects {
class GameEventHandler {
public:
    // 0x95FE60  OnAllianceLeveled_ReapplyGameEffects(class GameCore::Player::Instance &, class GameCore::Player::Instance )
    void OnAllianceLeveled_ReapplyGameEffects(GameCore::Player::Instance& a0, GameCore::Player::Instance& a1, int a2) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameEffects::GameEventHandler*, GameCore::Player::Instance&, GameCore::Player::Instance&, int)> f{
            "?OnAllianceLeveled_ReapplyGameEffects@GameEventHandler@GameEffects@@IEAAXAEAVInstance@Player@GameCore@@0H@Z", 0x95fe60 };
        f(this, a0, a1, a2);
    }

    // 0x9608b0  OnBuildingConstructed_AttachGameEffects(class GameCore::City::Instance const *, enum GameCore::BuildingTypes,)
    void OnBuildingConstructed_AttachGameEffects(GameCore::City::Instance const* a0, GameCore::BuildingTypes a1, int a2, bool a3) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameEffects::GameEventHandler*, GameCore::City::Instance const*, GameCore::BuildingTypes, int, bool)> f{
            "?OnBuildingConstructed_AttachGameEffects@GameEventHandler@GameEffects@@IEAAXPEBVInstance@City@GameCore@@W4BuildingTypes@5@H_N@Z", 0x9608b0 };
        f(this, a0, a1, a2, a3);
    }

    // 0x960BA0  OnBuildingDestroyed_DetachGameEffects(class GameCore::City::Instance const *, enum GameCore::BuildingTypes,)
    void OnBuildingDestroyed_DetachGameEffects(GameCore::City::Instance const* a0, GameCore::BuildingTypes a1, int a2, bool a3) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameEffects::GameEventHandler*, GameCore::City::Instance const*, GameCore::BuildingTypes, int, bool)> f{
            "?OnBuildingDestroyed_DetachGameEffects@GameEventHandler@GameEffects@@IEAAXPEBVInstance@City@GameCore@@W4BuildingTypes@5@H_N@Z", 0x960ba0 };
        f(this, a0, a1, a2, a3);
    }

    // 0x960EC0  OnBuildingPillageChanged_UpdateGameEffects(class GameCore::City::Instance const *, enum GameCore::BuildingTypes,)
    void OnBuildingPillageChanged_UpdateGameEffects(GameCore::City::Instance const* a0, GameCore::BuildingTypes a1, bool a2) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameEffects::GameEventHandler*, GameCore::City::Instance const*, GameCore::BuildingTypes, bool)> f{
            "?OnBuildingPillageChanged_UpdateGameEffects@GameEventHandler@GameEffects@@IEAAXPEBVInstance@City@GameCore@@W4BuildingTypes@5@_N@Z", 0x960ec0 };
        f(this, a0, a1, a2);
    }

    // 0x9621b0  OnCityDestroyed_DetachGameEffects(class GameCore::City::Instance *const &))
    void OnCityDestroyed_DetachGameEffects(GameCore::City::Instance* const& a0) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameEffects::GameEventHandler*, GameCore::City::Instance* const&)> f{
            "?OnCityDestroyed_DetachGameEffects@GameEventHandler@GameEffects@@IEAAXAEBQEAVInstance@City@GameCore@@@Z", 0x9621b0 };
        f(this, a0);
    }

    // 0x962D80  OnCivicCulturevated_AttachGameEffects(class GameCore::Player::Instance const *, enum GameCore::CivicTypes))
    void OnCivicCulturevated_AttachGameEffects(GameCore::Player::Instance const* a0, GameCore::CivicTypes a1) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameEffects::GameEventHandler*, GameCore::Player::Instance const*, GameCore::CivicTypes)> f{
            "?OnCivicCulturevated_AttachGameEffects@GameEventHandler@GameEffects@@IEAAXPEBVInstance@Player@GameCore@@W4CivicTypes@5@@Z", 0x962d80 };
        f(this, a0, a1);
    }

    // 0x963250  OnCommemorationBegun_AttachGameEffects(enum GameCore::CommemorationTypes, enum GameCore::PlayerTypes))
    void OnCommemorationBegun_AttachGameEffects(GameCore::CommemorationTypes a0, GameCore::PlayerTypes a1) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameEffects::GameEventHandler*, GameCore::CommemorationTypes, GameCore::PlayerTypes)> f{
            "?OnCommemorationBegun_AttachGameEffects@GameEventHandler@GameEffects@@IEAAXW4CommemorationTypes@GameCore@@W4PlayerTypes@4@@Z", 0x963250 };
        f(this, a0, a1);
    }

    // 0x9634F0  OnCommemorationEnded_DetachGameEffects(enum GameCore::CommemorationTypes, enum GameCore::PlayerTypes))
    void OnCommemorationEnded_DetachGameEffects(GameCore::CommemorationTypes a0, GameCore::PlayerTypes a1) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameEffects::GameEventHandler*, GameCore::CommemorationTypes, GameCore::PlayerTypes)> f{
            "?OnCommemorationEnded_DetachGameEffects@GameEventHandler@GameEffects@@IEAAXW4CommemorationTypes@GameCore@@W4PlayerTypes@4@@Z", 0x9634f0 };
        f(this, a0, a1);
    }

    // 0x963E70  OnDistrictConstructed_AttachGameEffects(class GameCore::District::Instance *const &, bool))
    void OnDistrictConstructed_AttachGameEffects(GameCore::District::Instance* const& a0, bool a1) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameEffects::GameEventHandler*, GameCore::District::Instance* const&, bool)> f{
            "?OnDistrictConstructed_AttachGameEffects@GameEventHandler@GameEffects@@IEAAXAEBQEAVInstance@District@GameCore@@_N@Z", 0x963e70 };
        f(this, a0, a1);
    }

    // 0x964200  OnDistrictDestroyed_DetachGameEffects(class GameCore::District::Instance *const &))
    void OnDistrictDestroyed_DetachGameEffects(GameCore::District::Instance* const& a0) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameEffects::GameEventHandler*, GameCore::District::Instance* const&)> f{
            "?OnDistrictDestroyed_DetachGameEffects@GameEventHandler@GameEffects@@IEAAXAEBQEAVInstance@District@GameCore@@@Z", 0x964200 };
        f(this, a0);
    }

    // 0x964730  OnDistrictPillaged_DetachGameEffects(class GameCore::District::Instance *const &))
    void OnDistrictPillaged_DetachGameEffects(GameCore::District::Instance* const& a0) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameEffects::GameEventHandler*, GameCore::District::Instance* const&)> f{
            "?OnDistrictPillaged_DetachGameEffects@GameEventHandler@GameEffects@@IEAAXAEBQEAVInstance@District@GameCore@@@Z", 0x964730 };
        f(this, a0);
    }

    // 0x964A70  OnDistrictRepaired_AttachGameEffects(class GameCore::District::Instance *const &))
    void OnDistrictRepaired_AttachGameEffects(GameCore::District::Instance* const& a0) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameEffects::GameEventHandler*, GameCore::District::Instance* const&)> f{
            "?OnDistrictRepaired_AttachGameEffects@GameEventHandler@GameEffects@@IEAAXAEBQEAVInstance@District@GameCore@@@Z", 0x964a70 };
        f(this, a0);
    }

    // 0x965430  OnGameStarted_AttachGameEffects()
    void OnGameStarted_AttachGameEffects() {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameEffects::GameEventHandler*)> f{
            "?OnGameStarted_AttachGameEffects@GameEventHandler@GameEffects@@IEAAXXZ", 0x965430 };
        f(this);
    }

    // 0x9658d0  OnGovernmentEnacted_AttachGameEffects(class GameCore::Player::Instance const *, enum GameCore::GovernmentTy)
    void OnGovernmentEnacted_AttachGameEffects(GameCore::Player::Instance const* a0, GameCore::GovernmentTypes a1) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameEffects::GameEventHandler*, GameCore::Player::Instance const*, GameCore::GovernmentTypes)> f{
            "?OnGovernmentEnacted_AttachGameEffects@GameEventHandler@GameEffects@@IEAAXPEBVInstance@Player@GameCore@@W4GovernmentTypes@5@@Z", 0x9658d0 };
        f(this, a0, a1);
    }

    // 0x965B80  OnGovernmentRetracted_DetachGameEffects(class GameCore::Player::Instance const *, enum GameCore::GovernmentTy)
    void OnGovernmentRetracted_DetachGameEffects(GameCore::Player::Instance const* a0, GameCore::GovernmentTypes a1) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameEffects::GameEventHandler*, GameCore::Player::Instance const*, GameCore::GovernmentTypes)> f{
            "?OnGovernmentRetracted_DetachGameEffects@GameEventHandler@GameEffects@@IEAAXPEBVInstance@Player@GameCore@@W4GovernmentTypes@5@@Z", 0x965b80 };
        f(this, a0, a1);
    }

    // 0x966FF0  OnGreatPersonActivated_AttachGameEffects(class GameCore::Unit::Instance *, enum GameCore::GreatPersonIndividua)
    void OnGreatPersonActivated_AttachGameEffects(GameCore::Unit::Instance* a0, GameCore::GreatPersonIndividualTypes a1) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameEffects::GameEventHandler*, GameCore::Unit::Instance*, GameCore::GreatPersonIndividualTypes)> f{
            "?OnGreatPersonActivated_AttachGameEffects@GameEventHandler@GameEffects@@IEAAXPEAVInstance@Unit@GameCore@@W4GreatPersonIndividualTypes@5@@Z", 0x966ff0 };
        f(this, a0, a1);
    }

    // 0x967970  OnGreatPersonCreated_AttachGameEffects(class GameCore::Unit::Instance *, enum GameCore::GreatPersonIndividua)
    void OnGreatPersonCreated_AttachGameEffects(GameCore::Unit::Instance* a0, GameCore::GreatPersonIndividualTypes a1, GameCore::YieldTypes a2, int a3) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameEffects::GameEventHandler*, GameCore::Unit::Instance*, GameCore::GreatPersonIndividualTypes, GameCore::YieldTypes, int)> f{
            "?OnGreatPersonCreated_AttachGameEffects@GameEventHandler@GameEffects@@IEAAXPEAVInstance@Unit@GameCore@@W4GreatPersonIndividualTypes@5@W4YieldTypes@5@H@Z", 0x967970 };
        f(this, a0, a1, a2, a3);
    }

    // 0x967CF0  OnGreatWorkAdded_AttachGameEffects(class GameCore::City::Instance *, enum GameCore::GreatWorkTypes))
    void OnGreatWorkAdded_AttachGameEffects(GameCore::City::Instance* a0, GameCore::GreatWorkTypes a1) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameEffects::GameEventHandler*, GameCore::City::Instance*, GameCore::GreatWorkTypes)> f{
            "?OnGreatWorkAdded_AttachGameEffects@GameEventHandler@GameEffects@@IEAAXPEAVInstance@City@GameCore@@W4GreatWorkTypes@5@@Z", 0x967cf0 };
        f(this, a0, a1);
    }

    // 0x968050  OnGreatWorkRemoved_DetachGameEffects(class GameCore::City::Instance *, enum GameCore::GreatWorkTypes))
    void OnGreatWorkRemoved_DetachGameEffects(GameCore::City::Instance* a0, GameCore::GreatWorkTypes a1) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameEffects::GameEventHandler*, GameCore::City::Instance*, GameCore::GreatWorkTypes)> f{
            "?OnGreatWorkRemoved_DetachGameEffects@GameEventHandler@GameEffects@@IEAAXPEAVInstance@City@GameCore@@W4GreatWorkTypes@5@@Z", 0x968050 };
        f(this, a0, a1);
    }

    // 0x9696a0  OnPlayerAgendaAdded_AttachGameEffects(class GameCore::Player::Instance *const &, enum GameCore::AgendaTypes)
    void OnPlayerAgendaAdded_AttachGameEffects(GameCore::Player::Instance* const& a0, GameCore::AgendaTypes a1, GameCore::DiplomaticVisibilityTypes a2) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameEffects::GameEventHandler*, GameCore::Player::Instance* const&, GameCore::AgendaTypes, GameCore::DiplomaticVisibilityTypes)> f{
            "?OnPlayerAgendaAdded_AttachGameEffects@GameEventHandler@GameEffects@@IEAAXAEBQEAVInstance@Player@GameCore@@W4AgendaTypes@5@W4DiplomaticVisibilityTypes@5@@Z", 0x9696a0 };
        f(this, a0, a1, a2);
    }

    // 0x969E50  OnPlayerInitialized_AttachGameEffects(class GameCore::Player::Instance *const &))
    void OnPlayerInitialized_AttachGameEffects(GameCore::Player::Instance* const& a0) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameEffects::GameEventHandler*, GameCore::Player::Instance* const&)> f{
            "?OnPlayerInitialized_AttachGameEffects@GameEventHandler@GameEffects@@IEAAXAEBQEAVInstance@Player@GameCore@@@Z", 0x969e50 };
        f(this, a0);
    }

    // 0x96B4F0  OnPolicyEnacted_AttachGameEffects(class GameCore::Player::Instance const *, enum GameCore::PolicyTypes))
    void OnPolicyEnacted_AttachGameEffects(GameCore::Player::Instance const* a0, GameCore::PolicyTypes a1) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameEffects::GameEventHandler*, GameCore::Player::Instance const*, GameCore::PolicyTypes)> f{
            "?OnPolicyEnacted_AttachGameEffects@GameEventHandler@GameEffects@@IEAAXPEBVInstance@Player@GameCore@@W4PolicyTypes@5@@Z", 0x96b4f0 };
        f(this, a0, a1);
    }

    // 0x96B7A0  OnPolicyRetracted_DetachGameEffects(class GameCore::Player::Instance const *, enum GameCore::PolicyTypes))
    void OnPolicyRetracted_DetachGameEffects(GameCore::Player::Instance const* a0, GameCore::PolicyTypes a1) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameEffects::GameEventHandler*, GameCore::Player::Instance const*, GameCore::PolicyTypes)> f{
            "?OnPolicyRetracted_DetachGameEffects@GameEventHandler@GameEffects@@IEAAXPEBVInstance@Player@GameCore@@W4PolicyTypes@5@@Z", 0x96b7a0 };
        f(this, a0, a1);
    }

    // 0x96BD80  OnPrideMomentComplimented_AttachGameEffects(int, enum GameCore::MomentTypes, enum GameCore::PlayerTypes, enum Gam)
    void OnPrideMomentComplimented_AttachGameEffects(int a0, GameCore::MomentTypes a1, GameCore::PlayerTypes a2, GameCore::PlayerTypes a3) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameEffects::GameEventHandler*, int, GameCore::MomentTypes, GameCore::PlayerTypes, GameCore::PlayerTypes)> f{
            "?OnPrideMomentComplimented_AttachGameEffects@GameEventHandler@GameEffects@@IEAAXHW4MomentTypes@GameCore@@W4PlayerTypes@4@1@Z", 0x96bd80 };
        f(this, a0, a1, a2, a3);
    }

    // 0x96C040  OnProjectCompleted_AttachGameEffects(class GameCore::City::Instance *, enum GameCore::ProjectTypes))
    void OnProjectCompleted_AttachGameEffects(GameCore::City::Instance* a0, GameCore::ProjectTypes a1) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameEffects::GameEventHandler*, GameCore::City::Instance*, GameCore::ProjectTypes)> f{
            "?OnProjectCompleted_AttachGameEffects@GameEventHandler@GameEffects@@IEAAXPEAVInstance@City@GameCore@@W4ProjectTypes@5@@Z", 0x96c040 };
        f(this, a0, a1);
    }

    // 0x96C600  OnTechnologyResearched_AttachGameEffects(class GameCore::Player::Instance const *, enum GameCore::TechTypes))
    void OnTechnologyResearched_AttachGameEffects(GameCore::Player::Instance const* a0, GameCore::TechTypes a1) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameEffects::GameEventHandler*, GameCore::Player::Instance const*, GameCore::TechTypes)> f{
            "?OnTechnologyResearched_AttachGameEffects@GameEventHandler@GameEffects@@IEAAXPEBVInstance@Player@GameCore@@W4TechTypes@5@@Z", 0x96c600 };
        f(this, a0, a1);
    }

    // 0x96CF80  OnUnitAbilityEarned_AttachGameEffects(class GameCore::Unit::Instance const *, enum GameCore::UnitAbilityTyp)
    void OnUnitAbilityEarned_AttachGameEffects(GameCore::Unit::Instance const* a0, GameCore::UnitAbilityTypes a1) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameEffects::GameEventHandler*, GameCore::Unit::Instance const*, GameCore::UnitAbilityTypes)> f{
            "?OnUnitAbilityEarned_AttachGameEffects@GameEventHandler@GameEffects@@IEAAXPEBVInstance@Unit@GameCore@@W4UnitAbilityTypes@5@@Z", 0x96cf80 };
        f(this, a0, a1);
    }

    // 0x96D230  OnUnitAbilityRevoked_DetachGameEffects(class GameCore::Unit::Instance const *, enum GameCore::UnitAbilityTyp)
    void OnUnitAbilityRevoked_DetachGameEffects(GameCore::Unit::Instance const* a0, GameCore::UnitAbilityTypes a1) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameEffects::GameEventHandler*, GameCore::Unit::Instance const*, GameCore::UnitAbilityTypes)> f{
            "?OnUnitAbilityRevoked_DetachGameEffects@GameEventHandler@GameEffects@@IEAAXPEBVInstance@Unit@GameCore@@W4UnitAbilityTypes@5@@Z", 0x96d230 };
        f(this, a0, a1);
    }

    // 0x96D8C0  OnUnitDestroyed_DetachGameEffects(class GameCore::Unit::Instance *const &))
    void OnUnitDestroyed_DetachGameEffects(GameCore::Unit::Instance* const& a0) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameEffects::GameEventHandler*, GameCore::Unit::Instance* const&)> f{
            "?OnUnitDestroyed_DetachGameEffects@GameEventHandler@GameEffects@@IEAAXAEBQEAVInstance@Unit@GameCore@@@Z", 0x96d8c0 };
        f(this, a0);
    }

    // 0x96EC10  OnUnitPromotionEarned_AttachGameEffects(class GameCore::Unit::Instance const *, enum GameCore::UnitPromotionT)
    void OnUnitPromotionEarned_AttachGameEffects(GameCore::Unit::Instance const* a0, GameCore::UnitPromotionTypes a1) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameEffects::GameEventHandler*, GameCore::Unit::Instance const*, GameCore::UnitPromotionTypes)> f{
            "?OnUnitPromotionEarned_AttachGameEffects@GameEventHandler@GameEffects@@IEAAXPEBVInstance@Unit@GameCore@@W4UnitPromotionTypes@5@@Z", 0x96ec10 };
        f(this, a0, a1);
    }

    // 0x96EEC0  OnUnitPromotionRevoked_DetachGameEffects(class GameCore::Unit::Instance const *, enum GameCore::UnitPromotionT)
    void OnUnitPromotionRevoked_DetachGameEffects(GameCore::Unit::Instance const* a0, GameCore::UnitPromotionTypes a1) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameEffects::GameEventHandler*, GameCore::Unit::Instance const*, GameCore::UnitPromotionTypes)> f{
            "?OnUnitPromotionRevoked_DetachGameEffects@GameEventHandler@GameEffects@@IEAAXPEBVInstance@Unit@GameCore@@W4UnitPromotionTypes@5@@Z", 0x96eec0 };
        f(this, a0, a1);
    }
};

}  // namespace GameEffects

