#pragma once
// ============================================================================
// Civ6SDK/GameCore/Entities/Player.h
//
// GameCore::Player::Instance —— 游戏实体。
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
namespace Player {

class Instance {
public:
    // 0x2F7390  DistrictTypes, int)
    void AddAdditionalPillaging(GameCore::PlunderTypes a0, GameCore::ImprovementTypes a1, GameCore::DistrictTypes a2, int a3) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Player::Instance*, GameCore::PlunderTypes, GameCore::ImprovementTypes, GameCore::DistrictTypes, int)> f{
            "?AddAdditionalPillaging@Instance@Player@GameCore@@QEAAXW4PlunderTypes@3@W4ImprovementTypes@3@W4DistrictTypes@3@H@Z", 0x2f73a0 };
        f(this, a0, a1, a2, a3);
    }

    // 0x2F7400  DiplomaticVisibilityTypes)
    bool AddAgenda(GameCore::AgendaTypes a0, GameCore::DiplomaticVisibilityTypes a1) {
        static Civ6SDK::GameCoreFunction<bool(__fastcall*)(GameCore::Player::Instance*, GameCore::AgendaTypes, GameCore::DiplomaticVisibilityTypes)> f{
            "?AddAgenda@Instance@Player@GameCore@@QEAA_NW4AgendaTypes@3@W4DiplomaticVisibilityTypes@3@@Z", 0x2f7410 };
        return f(this, a0, a1);
    }

    // 0x2F7570  YieldTypes, int)
    void AddChopFeatureBehavior(GameCore::FeatureTypes a0, bool a1, GameCore::YieldTypes a2, int a3) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Player::Instance*, GameCore::FeatureTypes, bool, GameCore::YieldTypes, int)> f{
            "?AddChopFeatureBehavior@Instance@Player@GameCore@@QEAAXW4FeatureTypes@3@_NW4YieldTypes@3@H@Z", 0x2f7580 };
        f(this, a0, a1, a2, a3);
    }

    // 0x2F75E0  ImprovementTypes)
    void AddSpecialAllowedImprovement(GameCore::ImprovementTypes a0) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Player::Instance*, GameCore::ImprovementTypes)> f{
            "?AddSpecialAllowedImprovement@Instance@Player@GameCore@@QEAAXW4ImprovementTypes@3@@Z", 0x2f75f0 };
        f(this, a0);
    }

    // 0x2F7650  ProjectTypes)
    void AddSpecialAllowedProject(GameCore::ProjectTypes a0) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Player::Instance*, GameCore::ProjectTypes)> f{
            "?AddSpecialAllowedProject@Instance@Player@GameCore@@QEAAXW4ProjectTypes@3@@Z", 0x2f7660 };
        f(this, a0);
    }

    // 0x2F76B0  CanUnreadyTurn(void) const
    bool CanUnreadyTurn() const {
        static Civ6SDK::GameCoreFunction<bool(__fastcall*)(const GameCore::Player::Instance*)> f{
            "?CanUnreadyTurn@Instance@Player@GameCore@@QEBA_NXZ", 0x2f76b0 };
        return f(this);
    }

    // 0x2F7720  ResourceUsageType, int)
    void ChangeCO2GenerationReduction(GameCore::ResourceUsageType a0, int a1) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Player::Instance*, GameCore::ResourceUsageType, int)> f{
            "?ChangeCO2GenerationReduction@Instance@Player@GameCore@@QEAAXW4ResourceUsageType@3@H@Z", 0x2f7730 };
        f(this, a0, a1);
    }

    // 0x2F7760  RandomEventTypes)
    void ChangeRandomEventModifiedDamageOpposingPlayer(int a0, GameCore::RandomEventTypes a1) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Player::Instance*, int, GameCore::RandomEventTypes)> f{
            "?ChangeRandomEventModifiedDamageOpposingPlayer@Instance@Player@GameCore@@QEAAXHW4RandomEventTypes@3@@Z", 0x2f7770 };
        f(this, a0, a1);
    }

    // 0x2F77B0  RandomEventTypes)
    void ChangeRandomEventNoUnitDamage(int a0, GameCore::RandomEventTypes a1) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Player::Instance*, int, GameCore::RandomEventTypes)> f{
            "?ChangeRandomEventNoUnitDamage@Instance@Player@GameCore@@QEAAXHW4RandomEventTypes@3@@Z", 0x2f77c0 };
        f(this, a0, a1);
    }

    // 0x2F7800  YieldTypes, int)
    void ChangeYieldRate(GameCore::YieldTypes a0, int a1) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Player::Instance*, GameCore::YieldTypes, int)> f{
            "?ChangeYieldRate@Instance@Player@GameCore@@QEAAXW4YieldTypes@3@H@Z", 0x2f7810 };
        f(this, a0, a1);
    }

    // 0x2F7E00  GetCivilizationAdjective(void) const
    char const* GetCivilizationAdjective() const {
        static Civ6SDK::GameCoreFunction<char const*(__fastcall*)(const GameCore::Player::Instance*)> f{
            "?GetCivilizationAdjective@Instance@Player@GameCore@@QEBAPEBDXZ", 0x2f7e00 };
        return f(this);
    }

    // 0x2F7E30  GetCivilizationDescription(void) const
    char const* GetCivilizationDescription() const {
        static Civ6SDK::GameCoreFunction<char const*(__fastcall*)(const GameCore::Player::Instance*)> f{
            "?GetCivilizationDescription@Instance@Player@GameCore@@QEBAPEBDXZ", 0x2f7e30 };
        return f(this);
    }

    // 0x2F7E60  GetCivilizationType(void) const
    GameCore::CivilizationTypes GetCivilizationType() const {
        static Civ6SDK::GameCoreFunction<GameCore::CivilizationTypes(__fastcall*)(const GameCore::Player::Instance*)> f{
            "?GetCivilizationType@Instance@Player@GameCore@@QEBA?AW4CivilizationTypes@3@XZ", 0x2f7e60 };
        return f(this);
    }

    // 0x2F7EB0  GetControlType(void) const
    GameCore::PlayerControlTypes GetControlType() const {
        static Civ6SDK::GameCoreFunction<GameCore::PlayerControlTypes(__fastcall*)(const GameCore::Player::Instance*)> f{
            "?GetControlType@Instance@Player@GameCore@@QEBA?AW4PlayerControlTypes@3@XZ", 0x2f7eb0 };
        return f(this);
    }

    // 0x2F7F10  GetFavor(void) const
    int GetFavor() const {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(const GameCore::Player::Instance*)> f{
            "?GetFavor@Instance@Player@GameCore@@QEBAHXZ", 0x2f7f10 };
        return f(this);
    }

    // 0x2F7F30  GetLevel(void) const
    GameCore::CivilizationLevelTypes GetLevel() const {
        static Civ6SDK::GameCoreFunction<GameCore::CivilizationLevelTypes(__fastcall*)(const GameCore::Player::Instance*)> f{
            "?GetLevel@Instance@Player@GameCore@@QEBA?AW4CivilizationLevelTypes@3@XZ", 0x2f7f30 };
        return f(this);
    }

    // 0x2F7F60  GetMinorCivBonus(void) const
    GameCore::MinorCivBonusTypes GetMinorCivBonus() const {
        static Civ6SDK::GameCoreFunction<GameCore::MinorCivBonusTypes(__fastcall*)(const GameCore::Player::Instance*)> f{
            "?GetMinorCivBonus@Instance@Player@GameCore@@QEBA?AW4MinorCivBonusTypes@3@XZ", 0x2f7f60 };
        return f(this);
    }

    // 0x2F8000  GetModifierObject(void) const
    std::shared_ptr<GameEffects::IModifierObject> GetModifierObject() const {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(const GameCore::Player::Instance*, std::shared_ptr<GameEffects::IModifierObject>*)> f{
            "?GetModifierObject@Instance@Player@GameCore@@QEBA?AV?$shared_ptr@VIModifierObject@GameEffects@@@std@@XZ", 0x2f8000 };
        std::shared_ptr<GameEffects::IModifierObject> out{};
        f(this, &out);
        return out;
    }

    // 0x2F8040  GetName(void) const
    char const* GetName() const {
        static Civ6SDK::GameCoreFunction<char const*(__fastcall*)(const GameCore::Player::Instance*)> f{
            "?GetName@Instance@Player@GameCore@@QEBAPEBDXZ", 0x2f8040 };
        return f(this);
    }

    // 0x2F8060  RandomEventTypes) const
    int GetRandomEventModifiedDamageOpposingPlayer(GameCore::RandomEventTypes a0) const {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(const GameCore::Player::Instance*, GameCore::RandomEventTypes)> f{
            "?GetRandomEventModifiedDamageOpposingPlayer@Instance@Player@GameCore@@QEBAHW4RandomEventTypes@3@@Z", 0x2f8070 };
        return f(this, a0);
    }

    // 0x2F80A0  RandomEventTypes) const
    bool GetRandomEventNoUnitDamage(GameCore::RandomEventTypes a0) const {
        static Civ6SDK::GameCoreFunction<bool(__fastcall*)(const GameCore::Player::Instance*, GameCore::RandomEventTypes)> f{
            "?GetRandomEventNoUnitDamage@Instance@Player@GameCore@@QEBA_NW4RandomEventTypes@3@@Z", 0x2f80b0 };
        return f(this, a0);
    }

    // 0x2F8170  ProjectTypes) const
    bool GetSpecialAllowedProject(GameCore::ProjectTypes a0) const {
        static Civ6SDK::GameCoreFunction<bool(__fastcall*)(const GameCore::Player::Instance*, GameCore::ProjectTypes)> f{
            "?GetSpecialAllowedProject@Instance@Player@GameCore@@QEBA_NW4ProjectTypes@3@@Z", 0x2f8180 };
        return f(this, a0);
    }

    // 0x2F81D0  GetTeam(void) const
    GameCore::TeamTypes GetTeam() const {
        static Civ6SDK::GameCoreFunction<GameCore::TeamTypes(__fastcall*)(const GameCore::Player::Instance*)> f{
            "?GetTeam@Instance@Player@GameCore@@QEBA?AW4TeamTypes@3@XZ", 0x2f81d0 };
        return f(this);
    }

    // 0x2F8240  YieldTypes) const
    Types::FixedPointT<8> GetYieldRate(GameCore::YieldTypes a0) const {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(const GameCore::Player::Instance*, GameCore::YieldTypes, Types::FixedPointT<8>*)> f{
            "?GetYieldRate@Instance@Player@GameCore@@QEBA?AV?$FixedPointT@$07@@W4YieldTypes@3@@Z", 0x2f8250 };
        Types::FixedPointT<8> out{};
        f(this, a0, &out);
        return out;
    }

    // 0x2F8340  YieldTypes, class FixedPointT<8>)
    void GrantYield(GameCore::YieldTypes a0, Types::FixedPointT<8> a1) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Player::Instance*, GameCore::YieldTypes, Types::FixedPointT<8>)> f{
            "?GrantYield@Instance@Player@GameCore@@QEAAXW4YieldTypes@3@V?$FixedPointT@$07@@@Z", 0x2f8350 };
        f(this, a0, a1);
    }

    // 0x2F9280  AgendaTypes)
    void InitializeAgenda(GameCore::AgendaTypes a0) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Player::Instance*, GameCore::AgendaTypes)> f{
            "?InitializeAgenda@Instance@Player@GameCore@@IEAAXW4AgendaTypes@3@@Z", 0x2f9290 };
        f(this, a0);
    }

    // 0x2F9360  InitializeAiSystems(void)
    void InitializeAiSystems() {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Player::Instance*)> f{
            "?InitializeAiSystems@Instance@Player@GameCore@@IEAAXXZ", 0x2f9360 };
        f(this);
    }

    // 0x2F9480  InitializeAliveState(bool)
    void InitializeAliveState(bool a0) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Player::Instance*, bool)> f{
            "?InitializeAliveState@Instance@Player@GameCore@@IEAAX_N@Z", 0x2f9480 };
        f(this, a0);
    }

    // 0x2F9530  InitializePostLoad(void)
    void InitializePostLoad() {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Player::Instance*)> f{
            "?InitializePostLoad@Instance@Player@GameCore@@QEAAXXZ", 0x2f9530 };
        f(this);
    }

    // 0x2F9690  IsAI(void) const
    bool IsAI() const {
        static Civ6SDK::GameCoreFunction<bool(__fastcall*)(const GameCore::Player::Instance*)> f{
            "?IsAI@Instance@Player@GameCore@@QEBA_NXZ", 0x2f9690 };
        return f(this);
    }

    // 0x2F96B0  AgendaTypes) const
    bool IsAgendaAllowed(GameCore::AgendaTypes a0) const {
        static Civ6SDK::GameCoreFunction<bool(__fastcall*)(const GameCore::Player::Instance*, GameCore::AgendaTypes)> f{
            "?IsAgendaAllowed@Instance@Player@GameCore@@QEBA_NW4AgendaTypes@3@@Z", 0x2f96c0 };
        return f(this, a0);
    }

    // 0x2F97A0  IsBarbarian(void) const
    bool IsBarbarian() const {
        static Civ6SDK::GameCoreFunction<bool(__fastcall*)(const GameCore::Player::Instance*)> f{
            "?IsBarbarian@Instance@Player@GameCore@@QEBA_NXZ", 0x2f97a0 };
        return f(this);
    }

    // 0x2F9800  IsFreeCities(void) const
    bool IsFreeCities() const {
        static Civ6SDK::GameCoreFunction<bool(__fastcall*)(const GameCore::Player::Instance*)> f{
            "?IsFreeCities@Instance@Player@GameCore@@QEBA_NXZ", 0x2f9800 };
        return f(this);
    }

    // 0x2F9830  IsHuman(void) const
    bool IsHuman() const {
        static Civ6SDK::GameCoreFunction<bool(__fastcall*)(const GameCore::Player::Instance*)> f{
            "?IsHuman@Instance@Player@GameCore@@QEBA_NXZ", 0x2f9830 };
        return f(this);
    }

    // 0x2F9870  IsMajor(void) const
    bool IsMajor() const {
        static Civ6SDK::GameCoreFunction<bool(__fastcall*)(const GameCore::Player::Instance*)> f{
            "?IsMajor@Instance@Player@GameCore@@QEBA_NXZ", 0x2f9870 };
        return f(this);
    }

    // 0x2F98A0  IsMinor(void) const
    bool IsMinor() const {
        static Civ6SDK::GameCoreFunction<bool(__fastcall*)(const GameCore::Player::Instance*)> f{
            "?IsMinor@Instance@Player@GameCore@@QEBA_NXZ", 0x2f98a0 };
        return f(this);
    }

    // 0x2F98D0  IsSimultaneousTurns(void) const
    bool IsSimultaneousTurns() const {
        static Civ6SDK::GameCoreFunction<bool(__fastcall*)(const GameCore::Player::Instance*)> f{
            "?IsSimultaneousTurns@Instance@Player@GameCore@@QEBA_NXZ", 0x2f98d0 };
        return f(this);
    }

    // 0x2F9930  IsTurnActiveComplete(void) const
    bool IsTurnActiveComplete() const {
        static Civ6SDK::GameCoreFunction<bool(__fastcall*)(const GameCore::Player::Instance*)> f{
            "?IsTurnActiveComplete@Instance@Player@GameCore@@QEBA_NXZ", 0x2f9930 };
        return f(this);
    }

    // 0x2F9960  IsValid(void) const
    bool IsValid() const {
        static Civ6SDK::GameCoreFunction<bool(__fastcall*)(const GameCore::Player::Instance*)> f{
            "?IsValid@Instance@Player@GameCore@@QEBA_NXZ", 0x2f9960 };
        return f(this);
    }

    // 0x2F9990  Instance const *)
    void OnCityDestroyed(GameCore::City::Instance const* a0) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Player::Instance*, GameCore::City::Instance const*)> f{
            "?OnCityDestroyed@Instance@Player@GameCore@@IEAAXPEBV1City@3@@Z", 0x2f99a0 };
        f(this, a0);
    }

    // 0x2F99C0  ContinentTypes)
    void OnCityFoundedNewContinent(GameCore::City::Instance* a0, GameCore::ContinentTypes a1) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Player::Instance*, GameCore::City::Instance*, GameCore::ContinentTypes)> f{
            "?OnCityFoundedNewContinent@Instance@Player@GameCore@@IEAAXPEAV1City@3@W4ContinentTypes@3@@Z", 0x2f99d0 };
        f(this, a0, a1);
    }

    // 0x2F9BF0  Instance const *)
    void OnCityLiberated(GameCore::PlayerTypes a0, GameCore::City::Instance const* a1) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Player::Instance*, GameCore::PlayerTypes, GameCore::City::Instance const*)> f{
            "?OnCityLiberated@Instance@Player@GameCore@@IEAAXW4PlayerTypes@3@PEBV1City@3@@Z", 0x2f9c00 };
        f(this, a0, a1);
    }

    // 0x2F9C30  Instance *, bool)
    void OnDistrictConstructed(GameCore::District::Instance* a0, bool a1) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Player::Instance*, GameCore::District::Instance*, bool)> f{
            "?OnDistrictConstructed@Instance@Player@GameCore@@IEAAXPEAV1District@3@_N@Z", 0x2f9c40 };
        f(this, a0, a1);
    }

    // 0x2F9DC0  YieldTypes, int)
    void OnGreatPersonCreated(GameCore::Unit::Instance* a0, GameCore::GreatPersonIndividualTypes a1, GameCore::YieldTypes a2, int a3) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Player::Instance*, GameCore::Unit::Instance*, GameCore::GreatPersonIndividualTypes, GameCore::YieldTypes, int)> f{
            "?OnGreatPersonCreated@Instance@Player@GameCore@@IEAAXPEAV1Unit@3@W4GreatPersonIndividualTypes@3@W4YieldTypes@3@H@Z", 0x2f9dd0 };
        f(this, a0, a1, a2, a3);
    }

    // 0x2F9E30  DefeatTypes)
    void OnPlayerDefeated(GameCore::PlayerTypes a0, GameCore::DefeatTypes a1) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Player::Instance*, GameCore::PlayerTypes, GameCore::DefeatTypes)> f{
            "?OnPlayerDefeated@Instance@Player@GameCore@@IEAAXW4PlayerTypes@3@W4DefeatTypes@3@@Z", 0x2f9e40 };
        f(this, a0, a1);
    }

    // 0x2F9EA0  PlayerTypes)
    void OnPlayerLevyMilitary(GameCore::PlayerTypes a0, GameCore::PlayerTypes a1) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Player::Instance*, GameCore::PlayerTypes, GameCore::PlayerTypes)> f{
            "?OnPlayerLevyMilitary@Instance@Player@GameCore@@IEAAXW4PlayerTypes@3@0@Z", 0x2f9eb0 };
        f(this, a0, a1);
    }

    // 0x2F9F00  DistrictTypes, int)
    void RemoveAdditionalPillaging(GameCore::PlunderTypes a0, GameCore::ImprovementTypes a1, GameCore::DistrictTypes a2, int a3) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Player::Instance*, GameCore::PlunderTypes, GameCore::ImprovementTypes, GameCore::DistrictTypes, int)> f{
            "?RemoveAdditionalPillaging@Instance@Player@GameCore@@QEAAXW4PlunderTypes@3@W4ImprovementTypes@3@W4DistrictTypes@3@H@Z", 0x2f9f10 };
        f(this, a0, a1, a2, a3);
    }

    // 0x2FA0A0  RandomEventTypes)
    void RemoveAvoidedRandomEvents(GameCore::RandomEventTypes a0) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Player::Instance*, GameCore::RandomEventTypes)> f{
            "?RemoveAvoidedRandomEvents@Instance@Player@GameCore@@QEAAXW4RandomEventTypes@3@@Z", 0x2fa0b0 };
        f(this, a0);
    }

    // 0x2FA1E0  YieldTypes)
    void RemoveChopFeatureBehavior(GameCore::FeatureTypes a0, bool a1, GameCore::YieldTypes a2) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Player::Instance*, GameCore::FeatureTypes, bool, GameCore::YieldTypes)> f{
            "?RemoveChopFeatureBehavior@Instance@Player@GameCore@@QEAAXW4FeatureTypes@3@_NW4YieldTypes@3@@Z", 0x2fa1f0 };
        f(this, a0, a1, a2);
    }

    // 0x2FA330  DistrictTypes)
    void RemoveDistrictAddNavalUnits(GameCore::DistrictTypes a0) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Player::Instance*, GameCore::DistrictTypes)> f{
            "?RemoveDistrictAddNavalUnits@Instance@Player@GameCore@@QEAAXW4DistrictTypes@3@@Z", 0x2fa340 };
        f(this, a0);
    }

    // 0x2FA470  UnitPromotionClassTypes)
    void RemoveFoundForeignContinentCityAddUnitClasses(GameCore::UnitPromotionClassTypes a0) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Player::Instance*, GameCore::UnitPromotionClassTypes)> f{
            "?RemoveFoundForeignContinentCityAddUnitClasses@Instance@Player@GameCore@@QEAAXW4UnitPromotionClassTypes@3@@Z", 0x2fa480 };
        f(this, a0);
    }

    // 0x2FA5B0  ImprovementTypes)
    void RemoveSpecialAllowedImprovement(GameCore::ImprovementTypes a0) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Player::Instance*, GameCore::ImprovementTypes)> f{
            "?RemoveSpecialAllowedImprovement@Instance@Player@GameCore@@QEAAXW4ImprovementTypes@3@@Z", 0x2fa5c0 };
        f(this, a0);
    }

    // 0x2FA7D0  ProjectTypes)
    void RemoveSpecialAllowedProject(GameCore::ProjectTypes a0) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Player::Instance*, GameCore::ProjectTypes)> f{
            "?RemoveSpecialAllowedProject@Instance@Player@GameCore@@QEAAXW4ProjectTypes@3@@Z", 0x2fa7e0 };
        f(this, a0);
    }

    // 0x2FA8B0  RestoreVisibility(void)
    bool RestoreVisibility() {
        static Civ6SDK::GameCoreFunction<bool(__fastcall*)(GameCore::Player::Instance*)> f{
            "?RestoreVisibility@Instance@Player@GameCore@@QEAA_NXZ", 0x2fa8b0 };
        return f(this);
    }

    // 0x2FA930  RestoreVisualState(void)
    bool RestoreVisualState() {
        static Civ6SDK::GameCoreFunction<bool(__fastcall*)(GameCore::Player::Instance*)> f{
            "?RestoreVisualState@Instance@Player@GameCore@@QEAA_NXZ", 0x2fa930 };
        return f(this);
    }

    // 0x2FA9B0  SetAlive(bool)
    void SetAlive(bool a0) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Player::Instance*, bool)> f{
            "?SetAlive@Instance@Player@GameCore@@QEAAX_N@Z", 0x2fa9b0 };
        f(this, a0);
    }

    // 0x2FAA80  RandomEventTypes)
    void SetAvoidedRandomEvents(GameCore::RandomEventTypes a0) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Player::Instance*, GameCore::RandomEventTypes)> f{
            "?SetAvoidedRandomEvents@Instance@Player@GameCore@@QEAAXW4RandomEventTypes@3@@Z", 0x2faa90 };
        f(this, a0);
    }

    // 0x2FAAF0  UnitTypes, bool)
    void SetHasEncountered(GameCore::UnitTypes a0, bool a1) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Player::Instance*, GameCore::UnitTypes, bool)> f{
            "?SetHasEncountered@Instance@Player@GameCore@@QEAAXW4UnitTypes@3@_N@Z", 0x2fab00 };
        f(this, a0, a1);
    }

    // 0x2FAB20  ContinentTypes, bool)
    void SetHasFoundContinent(GameCore::ContinentTypes a0, bool a1) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Player::Instance*, GameCore::ContinentTypes, bool)> f{
            "?SetHasFoundContinent@Instance@Player@GameCore@@QEAAXW4ContinentTypes@3@_N@Z", 0x2fab30 };
        f(this, a0, a1);
    }

    // 0x2FAC50  IModifierObject>) const
    void SetModifierObject(std::shared_ptr<GameEffects::IModifierObject> a0) const {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(const GameCore::Player::Instance*, std::shared_ptr<GameEffects::IModifierObject>)> f{
            "?SetModifierObject@Instance@Player@GameCore@@QEBAXV?$shared_ptr@VIModifierObject@GameEffects@@@std@@@Z", 0x2fac60 };
        f(this, a0);
    }

    // 0x2FAD10  FeatureTypes, bool)
    void SetRevealedFeature(GameCore::FeatureTypes a0, bool a1) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Player::Instance*, GameCore::FeatureTypes, bool)> f{
            "?SetRevealedFeature@Instance@Player@GameCore@@QEAAXW4FeatureTypes@3@_N@Z", 0x2fad20 };
        f(this, a0, a1);
    }

    // 0x2FAD60  SharedClears(void)
    void SharedClears() {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Player::Instance*)> f{
            "?SharedClears@Instance@Player@GameCore@@IEAAXXZ", 0x2fad60 };
        f(this);
    }

    // 0x2FAFD0  Uninitialize(void)
    void Uninitialize() {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Player::Instance*)> f{
            "?Uninitialize@Instance@Player@GameCore@@IEAAXXZ", 0x2fafd0 };
        f(this);
    }
};

}  // namespace Player
}  // namespace GameCore
