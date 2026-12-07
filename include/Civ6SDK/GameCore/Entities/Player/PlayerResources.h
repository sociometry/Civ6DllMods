#pragma once
// ============================================================================
// Civ6SDK/GameCore/Entities/Player/PlayerResources.h
//
// GameCore::Player::Resources —— 战略资源与奢侈品
//
// 签名来自 GameCore_XP2_FinalRelease.map，用 tools/rva_to_symbol.exe
// 确认在 Loader 符号库中存在。只收两者都有的。
// ============================================================================

#include "Civ6SDK/GameCore/Entities/Common.h"

struct lua_State;

namespace GameCore {
namespace City {
class Instance;
}  // namespace City
}  // namespace GameCore
namespace GameCore {
namespace District {
class Instance;
}  // namespace District
}  // namespace GameCore
namespace GameCore {
namespace Player {
class Instance;
}  // namespace Player
}  // namespace GameCore
namespace GameCore {
namespace Unit {
class Instance;
}  // namespace Unit
}  // namespace GameCore

namespace GameCore {
namespace Player {
class Resources {
public:
    // 0x31CE70  AllocateLuxuries()
    void AllocateLuxuries() {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Player::Resources*)> f{
            "?AllocateLuxuries@Resources@Player@GameCore@@QEAAXXZ", 0x31ce70 };
        f(this);
    }

    // 0x31D7E0  BeginExportResource(enum GameCore::ResourceTypes, int))
    void BeginExportResource(GameCore::ResourceTypes a0, int a1) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Player::Resources*, GameCore::ResourceTypes, int)> f{
            "?BeginExportResource@Resources@Player@GameCore@@QEAAXW4ResourceTypes@3@H@Z", 0x31d7e0 };
        f(this, a0, a1);
    }

    // 0x31D830  BeginImportResource(enum GameCore::ResourceTypes, int))
    void BeginImportResource(GameCore::ResourceTypes a0, int a1) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Player::Resources*, GameCore::ResourceTypes, int)> f{
            "?BeginImportResource@Resources@Player@GameCore@@QEAAXW4ResourceTypes@3@H@Z", 0x31d830 };
        f(this, a0, a1);
    }

    // 0x31D890  CalculateExcessLuxuries(void) const)
    int CalculateExcessLuxuries() const {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(const GameCore::Player::Resources*)> f{
            "?CalculateExcessLuxuries@Resources@Player@GameCore@@QEBAHXZ", 0x31d890 };
        return f(this);
    }

    // 0x31D940  ChangeBannedResource(enum GameCore::ResourceTypes, int))
    void ChangeBannedResource(GameCore::ResourceTypes a0, int a1) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Player::Resources*, GameCore::ResourceTypes, int)> f{
            "?ChangeBannedResource@Resources@Player@GameCore@@QEAAXW4ResourceTypes@3@H@Z", 0x31d940 };
        f(this, a0, a1);
    }

    // 0x31D980  ChangeExtraAccumulationModifier(enum GameCore::ResourceTypes, int))
    void ChangeExtraAccumulationModifier(GameCore::ResourceTypes a0, int a1) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Player::Resources*, GameCore::ResourceTypes, int)> f{
            "?ChangeExtraAccumulationModifier@Resources@Player@GameCore@@QEAAXW4ResourceTypes@3@H@Z", 0x31d980 };
        f(this, a0, a1);
    }

    // 0x31D9C0  ChangeExtraAmenitiesPerOwnedBonusResource(int))
    void ChangeExtraAmenitiesPerOwnedBonusResource(int a0) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Player::Resources*, int)> f{
            "?ChangeExtraAmenitiesPerOwnedBonusResource@Resources@Player@GameCore@@QEAAXH@Z", 0x31d9c0 };
        f(this, a0);
    }

    // 0x31DA00  ChangeExtraAmenitiesPerOwnedLuxuryResource(int))
    void ChangeExtraAmenitiesPerOwnedLuxuryResource(int a0) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Player::Resources*, int)> f{
            "?ChangeExtraAmenitiesPerOwnedLuxuryResource@Resources@Player@GameCore@@QEAAXH@Z", 0x31da00 };
        f(this, a0);
    }

    // 0x31DA50  ChangeFreeResourcesExtracted(enum GameCore::ResourceTypes, int))
    void ChangeFreeResourcesExtracted(GameCore::ResourceTypes a0, int a1) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Player::Resources*, GameCore::ResourceTypes, int)> f{
            "?ChangeFreeResourcesExtracted@Resources@Player@GameCore@@QEAAXW4ResourceTypes@3@H@Z", 0x31da50 };
        f(this, a0, a1);
    }

    // 0x31DAB0  ChangeImportResourceExtracted(enum GameCore::ResourceTypes, int))
    void ChangeImportResourceExtracted(GameCore::ResourceTypes a0, int a1) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Player::Resources*, GameCore::ResourceTypes, int)> f{
            "?ChangeImportResourceExtracted@Resources@Player@GameCore@@QEAAXW4ResourceTypes@3@H@Z", 0x31dab0 };
        f(this, a0, a1);
    }

    // 0x31DB10  ChangeNoCapResource(enum GameCore::ResourceTypes, int))
    void ChangeNoCapResource(GameCore::ResourceTypes a0, int a1) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Player::Resources*, GameCore::ResourceTypes, int)> f{
            "?ChangeNoCapResource@Resources@Player@GameCore@@QEAAXW4ResourceTypes@3@H@Z", 0x31db10 };
        f(this, a0, a1);
    }

    // 0x31DB50  ChangePowerResourceDemandPerTurn(enum GameCore::ResourceTypes, int))
    void ChangePowerResourceDemandPerTurn(GameCore::ResourceTypes a0, int a1) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Player::Resources*, GameCore::ResourceTypes, int)> f{
            "?ChangePowerResourceDemandPerTurn@Resources@Player@GameCore@@QEAAXW4ResourceTypes@3@H@Z", 0x31db50 };
        f(this, a0, a1);
    }

    // 0x31DBA0  ChangeReservedResourceAmount(enum GameCore::ResourceTypes, int))
    void ChangeReservedResourceAmount(GameCore::ResourceTypes a0, int a1) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Player::Resources*, GameCore::ResourceTypes, int)> f{
            "?ChangeReservedResourceAmount@Resources@Player@GameCore@@QEAAXW4ResourceTypes@3@H@Z", 0x31dba0 };
        f(this, a0, a1);
    }

    // 0x31DBF0  ChangeResourceAmount(enum GameCore::ResourceTypes, enum GameCore::ResourceOwnershipTypes, )
    void ChangeResourceAmount(GameCore::ResourceTypes a0, GameCore::ResourceOwnershipTypes a1, int a2) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Player::Resources*, GameCore::ResourceTypes, GameCore::ResourceOwnershipTypes, int)> f{
            "?ChangeResourceAmount@Resources@Player@GameCore@@QEAAXW4ResourceTypes@3@W4ResourceOwnershipTypes@3@H@Z", 0x31dbf0 };
        f(this, a0, a1, a2);
    }

    // 0x31DD50  ChangeResourceStockpileCapModifier(enum GameCore::ResourceTypes, int))
    void ChangeResourceStockpileCapModifier(GameCore::ResourceTypes a0, int a1) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Player::Resources*, GameCore::ResourceTypes, int)> f{
            "?ChangeResourceStockpileCapModifier@Resources@Player@GameCore@@QEAAXW4ResourceTypes@3@H@Z", 0x31dd50 };
        f(this, a0, a1);
    }

    // 0x31DDD0  CheckNotifications()
    void CheckNotifications() {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Player::Resources*)> f{
            "?CheckNotifications@Resources@Player@GameCore@@QEAAXXZ", 0x31ddd0 };
        f(this);
    }

    // 0x31E760  DoTurnActivate()
    void DoTurnActivate() {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Player::Resources*)> f{
            "?DoTurnActivate@Resources@Player@GameCore@@QEAAXXZ", 0x31e760 };
        f(this);
    }

    // 0x31E7A0  DoTurnDeactivate()
    void DoTurnDeactivate() {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Player::Resources*)> f{
            "?DoTurnDeactivate@Resources@Player@GameCore@@QEAAXXZ", 0x31e7a0 };
        f(this);
    }

    // 0x31E8B0  DoTurnResourceMaintenance()
    void DoTurnResourceMaintenance() {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Player::Resources*)> f{
            "?DoTurnResourceMaintenance@Resources@Player@GameCore@@QEAAXXZ", 0x31e8b0 };
        f(this);
    }

    // 0x31E8F0  EndExportResource(enum GameCore::ResourceTypes, int))
    void EndExportResource(GameCore::ResourceTypes a0, int a1) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Player::Resources*, GameCore::ResourceTypes, int)> f{
            "?EndExportResource@Resources@Player@GameCore@@QEAAXW4ResourceTypes@3@H@Z", 0x31e8f0 };
        f(this, a0, a1);
    }

    // 0x31EA60  GetAvailableResourceAmount(enum GameCore::ResourceTypes, bool) const)
    int GetAvailableResourceAmount(GameCore::ResourceTypes a0, bool a1) const {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(const GameCore::Player::Resources*, GameCore::ResourceTypes, bool)> f{
            "?GetAvailableResourceAmount@Resources@Player@GameCore@@QEBAHW4ResourceTypes@3@_N@Z", 0x31ea60 };
        return f(this, a0, a1);
    }

    // 0x31F0A0  GetFreeResourcesExtracted(enum GameCore::ResourceTypes) const)
    int GetFreeResourcesExtracted(GameCore::ResourceTypes a0) const {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(const GameCore::Player::Resources*, GameCore::ResourceTypes)> f{
            "?GetFreeResourcesExtracted@Resources@Player@GameCore@@QEBAHW4ResourceTypes@3@@Z", 0x31f0a0 };
        return f(this, a0);
    }

    // 0x31F150  GetNumOwnedLuxuries(void) const)
    int GetNumOwnedLuxuries() const {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(const GameCore::Player::Resources*)> f{
            "?GetNumOwnedLuxuries@Resources@Player@GameCore@@QEBAHXZ", 0x31f150 };
        return f(this);
    }

    // 0x31F410  GetResourceAmount(enum GameCore::ResourceTypes, enum GameCore::ResourceOwnershipTypes, )
    int GetResourceAmount(GameCore::ResourceTypes a0, GameCore::ResourceOwnershipTypes a1, bool a2) const {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(const GameCore::Player::Resources*, GameCore::ResourceTypes, GameCore::ResourceOwnershipTypes, bool)> f{
            "?GetResourceAmount@Resources@Player@GameCore@@QEBAHW4ResourceTypes@3@W4ResourceOwnershipTypes@3@_N@Z", 0x31f410 };
        return f(this, a0, a1, a2);
    }

    // 0x31F730  GetResourceImportedExtracted(enum GameCore::ResourceTypes) const)
    int GetResourceImportedExtracted(GameCore::ResourceTypes a0) const {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(const GameCore::Player::Resources*, GameCore::ResourceTypes)> f{
            "?GetResourceImportedExtracted@Resources@Player@GameCore@@QEBAHW4ResourceTypes@3@@Z", 0x31f730 };
        return f(this, a0);
    }

    // 0x31f7a0  GetResourceStockpileCap(enum GameCore::ResourceTypes) const)
    int GetResourceStockpileCap(GameCore::ResourceTypes a0) const {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(const GameCore::Player::Resources*, GameCore::ResourceTypes)> f{
            "?GetResourceStockpileCap@Resources@Player@GameCore@@QEBAHW4ResourceTypes@3@@Z", 0x31f7a0 };
        return f(this, a0);
    }

    // 0x31FDE0  GetUnitResourceDemandPerTurn(enum GameCore::ResourceTypes) const)
    Types::FixedPointT<8> GetUnitResourceDemandPerTurn(GameCore::ResourceTypes a0) const {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(const GameCore::Player::Resources*, GameCore::ResourceTypes, Types::FixedPointT<8>*)> f{
            "?GetUnitResourceDemandPerTurn@Resources@Player@GameCore@@QEBA?AV?$FixedPointT@$07@@W4ResourceTypes@3@@Z", 0x31fde0 };
        Types::FixedPointT<8> out{};
        f(this, a0, &out);
        return out;
    }

    // 0x31FF60  GetVisibleResource(enum GameCore::ResourceTypes) const)
    GameCore::ResourceTypes GetVisibleResource(GameCore::ResourceTypes a0) const {
        static Civ6SDK::GameCoreFunction<GameCore::ResourceTypes(__fastcall*)(const GameCore::Player::Resources*, GameCore::ResourceTypes)> f{
            "?GetVisibleResource@Resources@Player@GameCore@@QEBA?AW4ResourceTypes@3@W443@@Z", 0x31ff60 };
        return f(this, a0);
    }

    // 0x320070  HasResource(enum GameCore::ResourceTypes, enum GameCore::ResourceOwnershipTypes) )
    bool HasResource(GameCore::ResourceTypes a0, GameCore::ResourceOwnershipTypes a1) const {
        static Civ6SDK::GameCoreFunction<bool(__fastcall*)(const GameCore::Player::Resources*, GameCore::ResourceTypes, GameCore::ResourceOwnershipTypes)> f{
            "?HasResource@Resources@Player@GameCore@@QEBA_NW4ResourceTypes@3@W4ResourceOwnershipTypes@3@@Z", 0x320070 };
        return f(this, a0, a1);
    }

    // 0x320100  IncrementAccumulatedResources()
    void IncrementAccumulatedResources() {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Player::Resources*)> f{
            "?IncrementAccumulatedResources@Resources@Player@GameCore@@QEAAXXZ", 0x320100 };
        f(this);
    }

    // 0x320730  Initialize(class GameCore::Player::Instance *))
    void Initialize(GameCore::Player::Instance* a0) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Player::Resources*, GameCore::Player::Instance*)> f{
            "?Initialize@Resources@Player@GameCore@@QEAAXPEAVInstance@23@@Z", 0x320730 };
        f(this, a0);
    }

    // 0x320810  IsResourceVisible(enum GameCore::ResourceTypes) const)
    bool IsResourceVisible(GameCore::ResourceTypes a0) const {
        static Civ6SDK::GameCoreFunction<bool(__fastcall*)(const GameCore::Player::Resources*, GameCore::ResourceTypes)> f{
            "?IsResourceVisible@Resources@Player@GameCore@@QEBA_NW4ResourceTypes@3@@Z", 0x320810 };
        return f(this, a0);
    }

    // 0x320950  OnBuildingConstructed(class GameCore::City::Instance *, enum GameCore::BuildingTypes, int, )
    void OnBuildingConstructed(GameCore::City::Instance* a0, GameCore::BuildingTypes a1, int a2, bool a3) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Player::Resources*, GameCore::City::Instance*, GameCore::BuildingTypes, int, bool)> f{
            "?OnBuildingConstructed@Resources@Player@GameCore@@QEAAXPEAVInstance@City@3@W4BuildingTypes@3@H_N@Z", 0x320950 };
        f(this, a0, a1, a2, a3);
    }

    // 0x320a90  OnBuildingDestroyed(class GameCore::City::Instance *, enum GameCore::BuildingTypes, int, )
    void OnBuildingDestroyed(GameCore::City::Instance* a0, GameCore::BuildingTypes a1, int a2, bool a3) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Player::Resources*, GameCore::City::Instance*, GameCore::BuildingTypes, int, bool)> f{
            "?OnBuildingDestroyed@Resources@Player@GameCore@@QEAAXPEAVInstance@City@3@W4BuildingTypes@3@H_N@Z", 0x320a90 };
        f(this, a0, a1, a2, a3);
    }

    // 0x320bd0  OnDistrictConstructed(class GameCore::District::Instance const *))
    void OnDistrictConstructed(GameCore::District::Instance const* a0) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Player::Resources*, GameCore::District::Instance const*)> f{
            "?OnDistrictConstructed@Resources@Player@GameCore@@QEAAXPEBVInstance@District@3@@Z", 0x320bd0 };
        f(this, a0);
    }

    // 0x320D40  OnDistrictDestroyed(class GameCore::District::Instance const *))
    void OnDistrictDestroyed(GameCore::District::Instance const* a0) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Player::Resources*, GameCore::District::Instance const*)> f{
            "?OnDistrictDestroyed@Resources@Player@GameCore@@QEAAXPEBVInstance@District@3@@Z", 0x320d40 };
        f(this, a0);
    }

    // 0x320E80  OnDistrictPillaged(class GameCore::District::Instance const *))
    void OnDistrictPillaged(GameCore::District::Instance const* a0) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Player::Resources*, GameCore::District::Instance const*)> f{
            "?OnDistrictPillaged@Resources@Player@GameCore@@QEAAXPEBVInstance@District@3@@Z", 0x320e80 };
        f(this, a0);
    }

    // 0x320FB0  OnDistrictRepaired(class GameCore::District::Instance const *))
    void OnDistrictRepaired(GameCore::District::Instance const* a0) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Player::Resources*, GameCore::District::Instance const*)> f{
            "?OnDistrictRepaired@Resources@Player@GameCore@@QEAAXPEBVInstance@District@3@@Z", 0x320fb0 };
        f(this, a0);
    }

    // 0x3212F0  OnPlayerCivicCulturevated(class GameCore::Player::Instance *, enum GameCore::CivicTypes))
    void OnPlayerCivicCulturevated(GameCore::Player::Instance* a0, GameCore::CivicTypes a1) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Player::Resources*, GameCore::Player::Instance*, GameCore::CivicTypes)> f{
            "?OnPlayerCivicCulturevated@Resources@Player@GameCore@@QEAAXPEAVInstance@23@W4CivicTypes@3@@Z", 0x3212f0 };
        f(this, a0, a1);
    }

    // 0x321410  OnPlayerTechResearched(class GameCore::Player::Instance *, enum GameCore::TechTypes))
    void OnPlayerTechResearched(GameCore::Player::Instance* a0, GameCore::TechTypes a1) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Player::Resources*, GameCore::Player::Instance*, GameCore::TechTypes)> f{
            "?OnPlayerTechResearched@Resources@Player@GameCore@@QEAAXPEAVInstance@23@W4TechTypes@3@@Z", 0x321410 };
        f(this, a0, a1);
    }

    // 0x3215b0  PayResourceMaintenanceCosts()
    void PayResourceMaintenanceCosts() {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Player::Resources*)> f{
            "?PayResourceMaintenanceCosts@Resources@Player@GameCore@@QEAAXXZ", 0x3215b0 };
        f(this);
    }

    // 0x3219b0  Reset()
    void Reset() {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Player::Resources*)> f{
            "?Reset@Resources@Player@GameCore@@QEAAXXZ", 0x3219b0 };
        f(this);
    }

    // 0x3223d0  SetFreeResourceVisibility(enum GameCore::ResourceTypes))
    void SetFreeResourceVisibility(GameCore::ResourceTypes a0) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Player::Resources*, GameCore::ResourceTypes)> f{
            "?SetFreeResourceVisibility@Resources@Player@GameCore@@QEAAXW4ResourceTypes@3@@Z", 0x3223d0 };
        f(this, a0);
    }

    // 0x322460  SupplementCityPowerWithResources()
    void SupplementCityPowerWithResources() {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Player::Resources*)> f{
            "?SupplementCityPowerWithResources@Resources@Player@GameCore@@QEAAXXZ", 0x322460 };
        f(this);
    }
};

}  // namespace Player
}  // namespace GameCore

