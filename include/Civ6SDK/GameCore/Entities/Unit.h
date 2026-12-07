#pragma once
// ============================================================================
// Civ6SDK/GameCore/Entities/Unit.h
//
// GameCore::Unit::Instance —— 游戏实体。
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
namespace Unit {

class Instance {
public:
    // 0x0D00F0  CanAttack(void) const
    bool CanAttack() const {
        static Civ6SDK::GameCoreFunction<bool(__fastcall*)(const GameCore::Unit::Instance*)> f{
            "?CanAttack@Instance@Unit@GameCore@@QEBA_NXZ", 0x0D00F0 };
        return f(this);
    }

    // 0x15A2A0  IsCombat(void) const
    bool IsCombat() const {
        static Civ6SDK::GameCoreFunction<bool(__fastcall*)(const GameCore::Unit::Instance*)> f{
            "?IsCombat@Instance@Unit@GameCore@@QEBA_NXZ", 0x15a2a0 };
        return f(this);
    }

    // 0x3A1F30  UnitPromotionClassTypes)
    void AddBypassWallsPromotionClass(GameCore::UnitPromotionClassTypes a0) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Unit::Instance*, GameCore::UnitPromotionClassTypes)> f{
            "?AddBypassWallsPromotionClass@Instance@Unit@GameCore@@QEAAXW4UnitPromotionClassTypes@3@@Z", 0x3a17f0 };
        f(this, a0);
    }

    // 0x3A2060  UnitPromotionClassTypes)
    void AddEnableWallAttackPromotionClass(GameCore::UnitPromotionClassTypes a0) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Unit::Instance*, GameCore::UnitPromotionClassTypes)> f{
            "?AddEnableWallAttackPromotionClass@Instance@Unit@GameCore@@QEAAXW4UnitPromotionClassTypes@3@@Z", 0x3a1920 };
        f(this, a0);
    }

    // 0x3A1A50  AddInitialAbilities(void)
    void AddInitialAbilities() {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Unit::Instance*)> f{
            "?AddInitialAbilities@Instance@Unit@GameCore@@QEAAXXZ", 0x3a1a50 };
        f(this);
    }

    // 0x3A22E0  PlayerTypes) const
    bool CanBeLevied(GameCore::PlayerTypes a0) const {
        static Civ6SDK::GameCoreFunction<bool(__fastcall*)(const GameCore::Unit::Instance*, GameCore::PlayerTypes)> f{
            "?CanBeLevied@Instance@Unit@GameCore@@QEBA_NW4PlayerTypes@3@@Z", 0x3a1ba0 };
        return f(this, a0);
    }

    // 0x3A1C00  CanCyclePast(void) const
    bool CanCyclePast() const {
        static Civ6SDK::GameCoreFunction<bool(__fastcall*)(const GameCore::Unit::Instance*)> f{
            "?CanCyclePast@Instance@Unit@GameCore@@QEBA_NXZ", 0x3a1c00 };
        return f(this);
    }

    // 0x3A1CA0  CanEmbark(void) const
    bool CanEmbark() const {
        static Civ6SDK::GameCoreFunction<bool(__fastcall*)(const GameCore::Unit::Instance*)> f{
            "?CanEmbark@Instance@Unit@GameCore@@QEBA_NXZ", 0x3a1ca0 };
        return f(this);
    }

    // 0x3A2490  UnitAbilityTypes) const
    bool CanHaveAbility(GameCore::UnitAbilityTypes a0) const {
        static Civ6SDK::GameCoreFunction<bool(__fastcall*)(const GameCore::Unit::Instance*, GameCore::UnitAbilityTypes)> f{
            "?CanHaveAbility@Instance@Unit@GameCore@@QEBA_NW4UnitAbilityTypes@3@@Z", 0x3a1d50 };
        return f(this, a0);
    }

    // 0x3A2600  UnitAbilityTypes, int)
    bool ChangeAbilityCount(GameCore::UnitAbilityTypes a0, int a1) {
        static Civ6SDK::GameCoreFunction<bool(__fastcall*)(GameCore::Unit::Instance*, GameCore::UnitAbilityTypes, int)> f{
            "?ChangeAbilityCount@Instance@Unit@GameCore@@QEAA_NW4UnitAbilityTypes@3@H@Z", 0x3a1ec0 };
        return f(this, a0, a1);
    }

    // 0x3A2050  ChangeActionCharges(int)
    void ChangeActionCharges(int a0) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Unit::Instance*, int)> f{
            "?ChangeActionCharges@Instance@Unit@GameCore@@QEAAXH@Z", 0x3a2050 };
        f(this, a0);
    }

    // 0x3A2100  ChangeAttackRange(int)
    void ChangeAttackRange(int a0) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Unit::Instance*, int)> f{
            "?ChangeAttackRange@Instance@Unit@GameCore@@QEAAXH@Z", 0x3a2100 };
        f(this, a0);
    }

    // 0x3A2120  ChangeAttacksRemaining(int)
    bool ChangeAttacksRemaining(int a0) {
        static Civ6SDK::GameCoreFunction<bool(__fastcall*)(GameCore::Unit::Instance*, int)> f{
            "?ChangeAttacksRemaining@Instance@Unit@GameCore@@QEAA_NH@Z", 0x3a2120 };
        return f(this, a0);
    }

    // 0x3A2900  GreatPersonClassTypes, int)
    void ChangeBonusPointsPerKill(GameCore::GreatPersonClassTypes a0, int a1) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Unit::Instance*, GameCore::GreatPersonClassTypes, int)> f{
            "?ChangeBonusPointsPerKill@Instance@Unit@GameCore@@QEAAXW4GreatPersonClassTypes@3@H@Z", 0x3a21c0 };
        f(this, a0, a1);
    }

    // 0x3A2940  GreatPersonClassTypes, int)
    void ChangeBonusPointsPerKillStrength(GameCore::GreatPersonClassTypes a0, int a1) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Unit::Instance*, GameCore::GreatPersonClassTypes, int)> f{
            "?ChangeBonusPointsPerKillStrength@Instance@Unit@GameCore@@QEAAXW4GreatPersonClassTypes@3@H@Z", 0x3a2200 };
        f(this, a0, a1);
    }

    // 0x3A2240  ChangeBuildCharges(int)
    void ChangeBuildCharges(int a0) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Unit::Instance*, int)> f{
            "?ChangeBuildCharges@Instance@Unit@GameCore@@QEAAXH@Z", 0x3a2240 };
        f(this, a0);
    }

    // 0x3A2300  ChangeDisasterCharges(int)
    void ChangeDisasterCharges(int a0) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Unit::Instance*, int)> f{
            "?ChangeDisasterCharges@Instance@Unit@GameCore@@QEAAXH@Z", 0x3a2300 };
        f(this, a0);
    }

    // 0x3A23B0  ChangeMovesRemaining(class FixedPointT<8>)
    bool ChangeMovesRemaining(Types::FixedPointT<8> a0) {
        static Civ6SDK::GameCoreFunction<bool(__fastcall*)(GameCore::Unit::Instance*, Types::FixedPointT<8>)> f{
            "?ChangeMovesRemaining@Instance@Unit@GameCore@@QEAA_NV?$FixedPointT@$07@@@Z", 0x3a23b0 };
        return f(this, a0);
    }

    // 0x3A24B0  ChangeParkCharges(int)
    void ChangeParkCharges(int a0) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Unit::Instance*, int)> f{
            "?ChangeParkCharges@Instance@Unit@GameCore@@QEAAXH@Z", 0x3a24b0 };
        f(this, a0);
    }

    // 0x3A2560  ChangeSightRange(int)
    void ChangeSightRange(int a0) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Unit::Instance*, int)> f{
            "?ChangeSightRange@Instance@Unit@GameCore@@QEAAXH@Z", 0x3a2560 };
        f(this, a0);
    }

    // 0x3A2D30  TerritoryTypes, int)
    void ChangeTerritoryHealing(GameCore::TerritoryTypes a0, int a1) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Unit::Instance*, GameCore::TerritoryTypes, int)> f{
            "?ChangeTerritoryHealing@Instance@Unit@GameCore@@QEAAXW4TerritoryTypes@3@H@Z", 0x3a25f0 };
        f(this, a0, a1);
    }

    // 0x3A2DB0  TerritoryTypes, int)
    void ChangeTerritoryHealingReligion(GameCore::TerritoryTypes a0, int a1) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Unit::Instance*, GameCore::TerritoryTypes, int)> f{
            "?ChangeTerritoryHealingReligion@Instance@Unit@GameCore@@QEAAXW4TerritoryTypes@3@H@Z", 0x3a2670 };
        f(this, a0, a1);
    }

    // 0x3A29B0  ExertsZOC(void) const
    bool ExertsZOC() const {
        static Civ6SDK::GameCoreFunction<bool(__fastcall*)(const GameCore::Unit::Instance*)> f{
            "?ExertsZOC@Instance@Unit@GameCore@@QEBA_NXZ", 0x3a29b0 };
        return f(this);
    }

    // 0x3A29E0  FinishMoves(void)
    void FinishMoves() {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Unit::Instance*)> f{
            "?FinishMoves@Instance@Unit@GameCore@@QEAAXXZ", 0x3a29e0 };
        f(this);
    }

    // 0x3A32E0  UnitAbilityTypes) const
    int GetAbilityCount(GameCore::UnitAbilityTypes a0) const {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(const GameCore::Unit::Instance*, GameCore::UnitAbilityTypes)> f{
            "?GetAbilityCount@Instance@Unit@GameCore@@QEBAHW4UnitAbilityTypes@3@@Z", 0x3a2ba0 };
        return f(this, a0);
    }

    // 0x3A2C00  GetAntiAirCombat(void) const
    int GetAntiAirCombat() const {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(const GameCore::Unit::Instance*)> f{
            "?GetAntiAirCombat@Instance@Unit@GameCore@@QEBAHXZ", 0x3a2c00 };
        return f(this);
    }

    // 0x3A33D0  DomainTypes) const
    int GetBaseMoves(GameCore::DomainTypes a0) const {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(const GameCore::Unit::Instance*, GameCore::DomainTypes)> f{
            "?GetBaseMoves@Instance@Unit@GameCore@@QEBAHW4DomainTypes@3@@Z", 0x3a2c90 };
        return f(this, a0);
    }

    // 0x3A2D40  GetBombardCombat(void) const
    int GetBombardCombat() const {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(const GameCore::Unit::Instance*)> f{
            "?GetBombardCombat@Instance@Unit@GameCore@@QEBAHXZ", 0x3a2d40 };
        return f(this);
    }

    // 0x3A2E00  GetCanAttackAfterMoving(void) const
    bool GetCanAttackAfterMoving() const {
        static Civ6SDK::GameCoreFunction<bool(__fastcall*)(const GameCore::Unit::Instance*)> f{
            "?GetCanAttackAfterMoving@Instance@Unit@GameCore@@QEBA_NXZ", 0x3a2e00 };
        return f(this);
    }

    // 0x3A2E50  GetCombat(bool) const
    int GetCombat(bool a0) const {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(const GameCore::Unit::Instance*, bool)> f{
            "?GetCombat@Instance@Unit@GameCore@@QEBAH_N@Z", 0x3a2e50 };
        return f(this, a0);
    }

    // 0x3A2FE0  GetEra(void) const
    GameCore::EraTypes GetEra() const {
        static Civ6SDK::GameCoreFunction<GameCore::EraTypes(__fastcall*)(const GameCore::Unit::Instance*)> f{
            "?GetEra@Instance@Unit@GameCore@@QEBA?AW4EraTypes@3@XZ", 0x3a2fe0 };
        return f(this);
    }

    // 0x3A30F0  GetEraStrengthModifier(void) const
    int GetEraStrengthModifier() const {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(const GameCore::Unit::Instance*)> f{
            "?GetEraStrengthModifier@Instance@Unit@GameCore@@QEBAHXZ", 0x3a30f0 };
        return f(this);
    }

    // 0x3A3260  GetMaxDamage(void) const
    int GetMaxDamage() const {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(const GameCore::Unit::Instance*)> f{
            "?GetMaxDamage@Instance@Unit@GameCore@@QEBAHXZ", 0x3a3260 };
        return f(this);
    }

    // 0x3A32C0  GetMaxMoves(void) const
    int GetMaxMoves() const {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(const GameCore::Unit::Instance*)> f{
            "?GetMaxMoves@Instance@Unit@GameCore@@QEBAHXZ", 0x3a32c0 };
        return f(this);
    }

    // 0x3A3400  GetModifierObject(void) const
    std::shared_ptr<GameEffects::IModifierObject> GetModifierObject() const {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(const GameCore::Unit::Instance*, std::shared_ptr<GameEffects::IModifierObject>*)> f{
            "?GetModifierObject@Instance@Unit@GameCore@@QEBA?AV?$shared_ptr@VIModifierObject@GameEffects@@@std@@XZ", 0x3a3400 };
        std::shared_ptr<GameEffects::IModifierObject> out{};
        f(this, &out);
        return out;
    }

    // 0x3A3490  GetName(void) const
    char const* GetName() const {
        static Civ6SDK::GameCoreFunction<char const*(__fastcall*)(const GameCore::Unit::Instance*)> f{
            "?GetName@Instance@Unit@GameCore@@UEBAPEBDXZ", 0x3a3490 };
        return f(this);
    }

    // 0x3A3540  GetRangedCombat(void) const
    int GetRangedCombat() const {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(const GameCore::Unit::Instance*)> f{
            "?GetRangedCombat@Instance@Unit@GameCore@@QEBAHXZ", 0x3a3540 };
        return f(this);
    }

    // 0x3A3D60  UnitAbilityTypes) const
    bool HasAbility(GameCore::UnitAbilityTypes a0) const {
        static Civ6SDK::GameCoreFunction<bool(__fastcall*)(const GameCore::Unit::Instance*, GameCore::UnitAbilityTypes)> f{
            "?HasAbility@Instance@Unit@GameCore@@QEBA_NW4UnitAbilityTypes@3@@Z", 0x3a3620 };
        return f(this, a0);
    }

    // 0x3A3660  HasAdjacentMove(void) const
    bool HasAdjacentMove() const {
        static Civ6SDK::GameCoreFunction<bool(__fastcall*)(const GameCore::Unit::Instance*)> f{
            "?HasAdjacentMove@Instance@Unit@GameCore@@QEBA_NXZ", 0x3a3660 };
        return f(this);
    }

    // 0x3A3F60  UnitPromotionClassTypes) const
    bool HasBypassWallsPromotionClass(GameCore::UnitPromotionClassTypes a0) const {
        static Civ6SDK::GameCoreFunction<bool(__fastcall*)(const GameCore::Unit::Instance*, GameCore::UnitPromotionClassTypes)> f{
            "?HasBypassWallsPromotionClass@Instance@Unit@GameCore@@QEBA_NW4UnitPromotionClassTypes@3@@Z", 0x3a3820 };
        return f(this, a0);
    }

    // 0x3A3FB0  UnitPromotionClassTypes) const
    bool HasEnableWallAttackPromotionClass(GameCore::UnitPromotionClassTypes a0) const {
        static Civ6SDK::GameCoreFunction<bool(__fastcall*)(const GameCore::Unit::Instance*, GameCore::UnitPromotionClassTypes)> f{
            "?HasEnableWallAttackPromotionClass@Instance@Unit@GameCore@@QEBA_NW4UnitPromotionClassTypes@3@@Z", 0x3a3870 };
        return f(this, a0);
    }

    // 0x3A38C0  HasMoved(void) const
    bool HasMoved() const {
        static Civ6SDK::GameCoreFunction<bool(__fastcall*)(const GameCore::Unit::Instance*)> f{
            "?HasMoved@Instance@Unit@GameCore@@QEBA_NXZ", 0x3a38c0 };
        return f(this);
    }

    // 0x3A3FF0  IsBarbarian(void) const
    bool IsBarbarian() const {
        static Civ6SDK::GameCoreFunction<bool(__fastcall*)(const GameCore::Unit::Instance*)> f{
            "?IsBarbarian@Instance@Unit@GameCore@@QEBA_NXZ", 0x3a3ff0 };
        return f(this);
    }

    // 0x3A4020  IsDead(void) const
    bool IsDead() const {
        static Civ6SDK::GameCoreFunction<bool(__fastcall*)(const GameCore::Unit::Instance*)> f{
            "?IsDead@Instance@Unit@GameCore@@QEBA_NXZ", 0x3a4020 };
        return f(this);
    }

    // 0x3A40A0  IsFortifyable(void) const
    bool IsFortifyable() const {
        static Civ6SDK::GameCoreFunction<bool(__fastcall*)(const GameCore::Unit::Instance*)> f{
            "?IsFortifyable@Instance@Unit@GameCore@@QEBA_NXZ", 0x3a40a0 };
        return f(this);
    }

    // 0x3A4830  UnitOperationTypes) const
    bool IsOperationDisabled(GameCore::UnitOperationTypes a0) const {
        static Civ6SDK::GameCoreFunction<bool(__fastcall*)(const GameCore::Unit::Instance*, GameCore::UnitOperationTypes)> f{
            "?IsOperationDisabled@Instance@Unit@GameCore@@QEBA_NW4UnitOperationTypes@3@@Z", 0x3a40f0 };
        return f(this, a0);
    }

    // 0x3A4190  IsReadyToMove(void) const
    bool IsReadyToMove() const {
        static Civ6SDK::GameCoreFunction<bool(__fastcall*)(const GameCore::Unit::Instance*)> f{
            "?IsReadyToMove@Instance@Unit@GameCore@@QEBA_NXZ", 0x3a4190 };
        return f(this);
    }

    // 0x3A42C0  IsReadyToSelect(void) const
    bool IsReadyToSelect() const {
        static Civ6SDK::GameCoreFunction<bool(__fastcall*)(const GameCore::Unit::Instance*)> f{
            "?IsReadyToSelect@Instance@Unit@GameCore@@QEBA_NXZ", 0x3a42c0 };
        return f(this);
    }

    // 0x3A4350  PostAutoArchiveCreate(void)
    void PostAutoArchiveCreate() {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Unit::Instance*)> f{
            "?PostAutoArchiveCreate@Instance@Unit@GameCore@@QEAAXXZ", 0x3a4350 };
        f(this);
    }

    // 0x3A4B40  UnitPromotionClassTypes)
    void RemoveBypassWallsPromotionClass(GameCore::UnitPromotionClassTypes a0) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Unit::Instance*, GameCore::UnitPromotionClassTypes)> f{
            "?RemoveBypassWallsPromotionClass@Instance@Unit@GameCore@@QEAAXW4UnitPromotionClassTypes@3@@Z", 0x3a4400 };
        f(this, a0);
    }

    // 0x3A4C00  UnitPromotionClassTypes)
    void RemoveEnableWallAttackPromotionClass(GameCore::UnitPromotionClassTypes a0) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Unit::Instance*, GameCore::UnitPromotionClassTypes)> f{
            "?RemoveEnableWallAttackPromotionClass@Instance@Unit@GameCore@@QEAAXW4UnitPromotionClassTypes@3@@Z", 0x3a44c0 };
        f(this, a0);
    }

    // 0x3A4CC0  TerrainTypes)
    void RemoveInvalidTerrain(GameCore::TerrainTypes a0) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Unit::Instance*, GameCore::TerrainTypes)> f{
            "?RemoveInvalidTerrain@Instance@Unit@GameCore@@QEAAXW4TerrainTypes@3@@Z", 0x3a4580 };
        f(this, a0);
    }

    // 0x3A4780  Reset(void)
    void Reset() {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Unit::Instance*)> f{
            "?Reset@Instance@Unit@GameCore@@QEAAXXZ", 0x3a4780 };
        f(this);
    }

    // 0x3A4DA0  RestoreVisibility(void)
    bool RestoreVisibility() {
        static Civ6SDK::GameCoreFunction<bool(__fastcall*)(GameCore::Unit::Instance*)> f{
            "?RestoreVisibility@Instance@Unit@GameCore@@QEAA_NXZ", 0x3a4da0 };
        return f(this);
    }

    // 0x3A4F40  RestoreVisualState(void)
    bool RestoreVisualState() {
        static Civ6SDK::GameCoreFunction<bool(__fastcall*)(GameCore::Unit::Instance*)> f{
            "?RestoreVisualState@Instance@Unit@GameCore@@QEAA_NXZ", 0x3a4f40 };
        return f(this);
    }

    // 0x3A5120  SetAttacksRemaining(int)
    void SetAttacksRemaining(int a0) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Unit::Instance*, int)> f{
            "?SetAttacksRemaining@Instance@Unit@GameCore@@QEAAXH@Z", 0x3a5120 };
        f(this, a0);
    }

    // 0x3A5190  SetCanMoveAfterAttacking(int)
    void SetCanMoveAfterAttacking(int a0) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Unit::Instance*, int)> f{
            "?SetCanMoveAfterAttacking@Instance@Unit@GameCore@@QEAAXH@Z", 0x3a5190 };
        f(this, a0);
    }

    // 0x3A5200  SetCanSeeThroughFeatures(bool)
    void SetCanSeeThroughFeatures(bool a0) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Unit::Instance*, bool)> f{
            "?SetCanSeeThroughFeatures@Instance@Unit@GameCore@@QEAAX_N@Z", 0x3a5200 };
        f(this, a0);
    }

    // 0x3A5290  SetCanSeeThroughTerrain(bool)
    void SetCanSeeThroughTerrain(bool a0) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Unit::Instance*, bool)> f{
            "?SetCanSeeThroughTerrain@Instance@Unit@GameCore@@QEAAX_N@Z", 0x3a5290 };
        f(this, a0);
    }

    // 0x3A5320  SetDamage(int)
    void SetDamage(int a0) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Unit::Instance*, int)> f{
            "?SetDamage@Instance@Unit@GameCore@@QEAAXH@Z", 0x3a5320 };
        f(this, a0);
    }

    // 0x3A5410  SetEmbarked(bool)
    void SetEmbarked(bool a0) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Unit::Instance*, bool)> f{
            "?SetEmbarked@Instance@Unit@GameCore@@QEAAX_N@Z", 0x3a5410 };
        f(this, a0);
    }

    // 0x3A54E0  SetFortifyTurns(int)
    void SetFortifyTurns(int a0) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Unit::Instance*, int)> f{
            "?SetFortifyTurns@Instance@Unit@GameCore@@QEAAXH@Z", 0x3a54e0 };
        f(this, a0);
    }

    // 0x3A5510  SetLevied(bool)
    void SetLevied(bool a0) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Unit::Instance*, bool)> f{
            "?SetLevied@Instance@Unit@GameCore@@QEAAX_N@Z", 0x3a5510 };
        f(this, a0);
    }

    // 0x3A5CA0  MilitaryFormationTypes)
    void SetMilitaryFormation(GameCore::MilitaryFormationTypes a0) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Unit::Instance*, GameCore::MilitaryFormationTypes)> f{
            "?SetMilitaryFormation@Instance@Unit@GameCore@@QEAAXW4MilitaryFormationTypes@3@@Z", 0x3a5560 };
        f(this, a0);
    }

    // 0x3A5D90  IModifierObject>) const
    void SetModifierObject(std::shared_ptr<GameEffects::IModifierObject> a0) const {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(const GameCore::Unit::Instance*, std::shared_ptr<GameEffects::IModifierObject>)> f{
            "?SetModifierObject@Instance@Unit@GameCore@@QEBAXV?$shared_ptr@VIModifierObject@GameEffects@@@std@@@Z", 0x3a5650 };
        f(this, a0);
    }

    // 0x3A5E50  UnitOperationTypes, bool)
    void SetOperationDisabled(GameCore::UnitOperationTypes a0, bool a1) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Unit::Instance*, GameCore::UnitOperationTypes, bool)> f{
            "?SetOperationDisabled@Instance@Unit@GameCore@@QEAAXW4UnitOperationTypes@3@_N@Z", 0x3a5710 };
        f(this, a0, a1);
    }

    // 0x3A57A0  SetProcessedTurn(bool)
    void SetProcessedTurn(bool a0) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Unit::Instance*, bool)> f{
            "?SetProcessedTurn@Instance@Unit@GameCore@@QEAAX_N@Z", 0x3a57a0 };
        f(this, a0);
    }

    // 0x3A5F60  HiddenVisibilityTypes)
    void SetSeeHiddenType(GameCore::HiddenVisibilityTypes a0) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Unit::Instance*, GameCore::HiddenVisibilityTypes)> f{
            "?SetSeeHiddenType@Instance@Unit@GameCore@@QEAAXW4HiddenVisibilityTypes@3@@Z", 0x3a5820 };
        f(this, a0);
    }
};

}  // namespace Unit
}  // namespace GameCore
