#pragma once
// ============================================================================
// Civ6SDK/GameCore/Entities/City/CityDistricts.h
//
// GameCore::City::Districts —— 城市的区域 —— 34/47 = 72%
//
// 签名来自 GameCore_XP2_FinalRelease.map，用 tools/rva_to_symbol.exe
// 确认在 Loader 符号库中存在。只收两者都有的。
// ============================================================================

#include "Civ6SDK/Common/Types.h"
#include "Civ6SDK/GameCore/Entities/Common.h"

struct lua_State;

namespace GameCore {
namespace City {
class Districts {
public:
    // 0x11DFA0  AreAllPillaged(enum GameCore::DistrictTypes) const)
    bool AreAllPillaged(GameCore::DistrictTypes a0) const {
        static Civ6SDK::GameCoreFunction<bool(__fastcall*)(const GameCore::City::Districts*, GameCore::DistrictTypes)> f{
            "?AreAllPillaged@Districts@City@GameCore@@QEBA_NW4DistrictTypes@3@@Z", 0x11DFA0 };
        return f(this, a0);
    }

    // 0x11E080  AreAnyPillaged(enum GameCore::DistrictTypes) const)
    bool AreAnyPillaged(GameCore::DistrictTypes a0) const {
        static Civ6SDK::GameCoreFunction<bool(__fastcall*)(const GameCore::City::Districts*, GameCore::DistrictTypes)> f{
            "?AreAnyPillaged@Districts@City@GameCore@@QEBA_NW4DistrictTypes@3@@Z", 0x11E080 };
        return f(this, a0);
    }

    // 0x11E220  Destroy(class GameCore::District::Instance *))
    void Destroy(GameCore::District::Instance* a0) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::City::Districts*, GameCore::District::Instance*)> f{
            "?Destroy@Districts@City@GameCore@@QEAAXPEAVInstance@District@3@@Z", 0x11E220 };
        f(this, a0);
    }

    // 0x11E3F0  DestroyAll()
    void DestroyAll() {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::City::Districts*)> f{
            "?DestroyAll@Districts@City@GameCore@@QEAAXXZ", 0x11E3F0 };
        f(this);
    }

    // 0x11E480  EditDistrict(enum GameCore::DistrictTypes))
    GameCore::District::Instance* EditDistrict(GameCore::DistrictTypes a0) {
        static Civ6SDK::GameCoreFunction<GameCore::District::Instance*(__fastcall*)(GameCore::City::Districts*, GameCore::DistrictTypes)> f{
            "?EditDistrict@Districts@City@GameCore@@QEAAPEAVInstance@District@3@W4DistrictTypes@3@@Z", 0x11E480 };
        return f(this, a0);
    }

    // 0x11E5C0  EditDistrictAt(int))
    GameCore::District::Instance* EditDistrictAt(int a0) {
        static Civ6SDK::GameCoreFunction<GameCore::District::Instance*(__fastcall*)(GameCore::City::Districts*, int)> f{
            "?EditDistrictAt@Districts@City@GameCore@@QEAAPEAVInstance@District@3@H@Z", 0x11E5C0 };
        return f(this, a0);
    }

    // 0x11E6C0  EditDistrictByIndex(unsigned int))
    GameCore::District::Instance* EditDistrictByIndex(unsigned int a0) {
        static Civ6SDK::GameCoreFunction<GameCore::District::Instance*(__fastcall*)(GameCore::City::Districts*, unsigned int)> f{
            "?EditDistrictByIndex@Districts@City@GameCore@@QEAAPEAVInstance@District@3@I@Z", 0x11E6C0 };
        return f(this, a0);
    }

    // 0x11E820  EditNext(enum GameCore::DistrictTypes, unsigned int))
    GameCore::District::Instance* EditNext(GameCore::DistrictTypes a0, unsigned int a1) {
        static Civ6SDK::GameCoreFunction<GameCore::District::Instance*(__fastcall*)(GameCore::City::Districts*, GameCore::DistrictTypes, unsigned int)> f{
            "?EditNext@Districts@City@GameCore@@QEAAPEAVInstance@District@3@W4DistrictTypes@3@I@Z", 0x11E820 };
        return f(this, a0, a1);
    }

    // 0x11E9E0  GetDistrict(enum GameCore::DistrictTypes, bool) const)
    GameCore::District::Instance const* GetDistrict(GameCore::DistrictTypes a0, bool a1) const {
        static Civ6SDK::GameCoreFunction<GameCore::District::Instance const*(__fastcall*)(const GameCore::City::Districts*, GameCore::DistrictTypes, bool)> f{
            "?GetDistrict@Districts@City@GameCore@@QEBAPEBVInstance@District@3@W4DistrictTypes@3@_N@Z", 0x11E9E0 };
        return f(this, a0, a1);
    }

    // 0x11E680  GetDistrictByID(unsigned int) const)
    GameCore::District::Instance const* GetDistrictByID(unsigned int a0) const {
        static Civ6SDK::GameCoreFunction<GameCore::District::Instance const*(__fastcall*)(const GameCore::City::Districts*, unsigned int)> f{
            "?GetDistrictByID@Districts@City@GameCore@@QEBAPEBVInstance@District@3@I@Z", 0x11E680 };
        return f(this, a0);
    }

    // 0x11EB20  GetNumDistricts(bool, bool, bool, bool, bool) const)
    int GetNumDistricts(bool a0, bool a1, bool a2, bool a3, bool a4) const {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(const GameCore::City::Districts*, bool, bool, bool, bool, bool)> f{
            "?GetNumDistricts@Districts@City@GameCore@@QEBAH_N0000@Z", 0x11EB20 };
        return f(this, a0, a1, a2, a3, a4);
    }

    // 0x11EC40  GetNumDistrictsOfType(enum GameCore::DistrictTypes, bool, bool) const)
    int GetNumDistrictsOfType(GameCore::DistrictTypes a0, bool a1, bool a2) const {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(const GameCore::City::Districts*, GameCore::DistrictTypes, bool, bool)> f{
            "?GetNumDistrictsOfType@Districts@City@GameCore@@QEBAHW4DistrictTypes@3@_N1@Z", 0x11EC40 };
        return f(this, a0, a1, a2);
    }

    // 0x11ED40  GetPrereqDistrictPlotID(enum GameCore::DistrictTypes) const)
    int GetPrereqDistrictPlotID(GameCore::DistrictTypes a0) const {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(const GameCore::City::Districts*, GameCore::DistrictTypes)> f{
            "?GetPrereqDistrictPlotID@Districts@City@GameCore@@QEBAHW4DistrictTypes@3@@Z", 0x11ED40 };
        return f(this, a0);
    }

    // 0x11EE20  HasDistrict(enum GameCore::DistrictTypes, bool, bool) const)
    bool HasDistrict(GameCore::DistrictTypes a0, bool a1, bool a2) const {
        static Civ6SDK::GameCoreFunction<bool(__fastcall*)(const GameCore::City::Districts*, GameCore::DistrictTypes, bool, bool)> f{
            "?HasDistrict@Districts@City@GameCore@@QEBA_NW4DistrictTypes@3@_N1@Z", 0x11EE20 };
        return f(this, a0, a1, a2);
    }

    // 0x11EF20  HasDistrictOfMilitaryDomain(enum GameCore::DomainTypes) const)
    bool HasDistrictOfMilitaryDomain(GameCore::DomainTypes a0) const {
        static Civ6SDK::GameCoreFunction<bool(__fastcall*)(const GameCore::City::Districts*, GameCore::DomainTypes)> f{
            "?HasDistrictOfMilitaryDomain@Districts@City@GameCore@@QEBA_NW4DomainTypes@3@@Z", 0x11EF20 };
        return f(this, a0);
    }

    // 0x11F020 / 0x11F070  HasPrereqDistrictAt —— 新版官方签名变更：旧 HasPrereqDistrict(DistrictTypes)
    // 已不存在，改为带地块参数的两个重载（int 版为地块索引；PlotCoord 版转调 int 版）。
    bool HasPrereqDistrictAt(GameCore::DistrictTypes a0, const GameCore::PlotCoord& a1) const {
        static Civ6SDK::GameCoreFunction<bool(__fastcall*)(const GameCore::City::Districts*, GameCore::DistrictTypes, const GameCore::PlotCoord*)> f{
            "?HasPrereqDistrictAt@Districts@City@GameCore@@QEBA_NW4DistrictTypes@3@AEBUPlotCoord@3@@Z", 0x11F020 };
        return f(this, a0, &a1);
    }
    bool HasPrereqDistrictAt(GameCore::DistrictTypes a0, int plotIndex) const {
        static Civ6SDK::GameCoreFunction<bool(__fastcall*)(const GameCore::City::Districts*, GameCore::DistrictTypes, int)> f{
            "?HasPrereqDistrictAt@Districts@City@GameCore@@QEBA_NW4DistrictTypes@3@H@Z", 0x11F070 };
        return f(this, a0, plotIndex);
    }

    // 0x11F070  HasPrereqDistrictAt(enum GameCore::DistrictTypes, int) const)
    bool HasPrereqDistrictAt(GameCore::DistrictTypes a0, int a1) const {
        static Civ6SDK::GameCoreFunction<bool(__fastcall*)(const GameCore::City::Districts*, GameCore::DistrictTypes, int)> f{
            "?HasPrereqDistrictAt@Districts@City@GameCore@@QEBA_NW4DistrictTypes@3@H@Z", 0x11F070 };
        return f(this, a0, a1);
    }

    // 0x11F1E0  IsContaminated(class GameCore::District::Instance const *) const)
    bool IsContaminated(GameCore::District::Instance const* a0) const {
        static Civ6SDK::GameCoreFunction<bool(__fastcall*)(const GameCore::City::Districts*, GameCore::District::Instance const*)> f{
            "?IsContaminated@Districts@City@GameCore@@QEBA_NPEBVInstance@District@3@@Z", 0x11F1E0 };
        return f(this, a0);
    }

    // 0x11F230  IsContaminated(enum GameCore::DistrictTypes) const)
    bool IsContaminated(GameCore::DistrictTypes a0) const {
        static Civ6SDK::GameCoreFunction<bool(__fastcall*)(const GameCore::City::Districts*, GameCore::DistrictTypes)> f{
            "?IsContaminated@Districts@City@GameCore@@QEBA_NW4DistrictTypes@3@@Z", 0x11F230 };
        return f(this, a0);
    }

    // 0x11F310  IsOccupiedByEnemy(class GameCore::District::Instance const *) const)
    bool IsOccupiedByEnemy(GameCore::District::Instance const* a0) const {
        static Civ6SDK::GameCoreFunction<bool(__fastcall*)(const GameCore::City::Districts*, GameCore::District::Instance const*)> f{
            "?IsOccupiedByEnemy@Districts@City@GameCore@@QEBA_NPEBVInstance@District@3@@Z", 0x11F310 };
        return f(this, a0);
    }

    // 0x11F370  IsOccupiedByEnemy(enum GameCore::DistrictTypes) const)
    bool IsOccupiedByEnemy(GameCore::DistrictTypes a0) const {
        static Civ6SDK::GameCoreFunction<bool(__fastcall*)(const GameCore::City::Districts*, GameCore::DistrictTypes)> f{
            "?IsOccupiedByEnemy@Districts@City@GameCore@@QEBA_NW4DistrictTypes@3@@Z", 0x11F370 };
        return f(this, a0);
    }

    // 0x11F4C0  RemoveDistrict(class GameCore::District::Instance *))
    void RemoveDistrict(GameCore::District::Instance* a0) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::City::Districts*, GameCore::District::Instance*)> f{
            "?RemoveDistrict@Districts@City@GameCore@@QEAAXPEAVInstance@District@3@@Z", 0x11F4C0 };
        f(this, a0);
    }

    // 0x11F5F0  RemoveDistrict(enum GameCore::DistrictTypes))
    void RemoveDistrict(GameCore::DistrictTypes a0) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::City::Districts*, GameCore::DistrictTypes)> f{
            "?RemoveDistrict@Districts@City@GameCore@@QEAAXW4DistrictTypes@3@@Z", 0x11F5F0 };
        f(this, a0);
    }

    // 0x11F610  SetPillaged(class GameCore::District::Instance *, bool, enum GameCore::PlayerType)
    void SetPillaged(GameCore::District::Instance* a0, bool a1, GameCore::PlayerTypes a2, GameCore::CityTransferTypes a3) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::City::Districts*, GameCore::District::Instance*, bool, GameCore::PlayerTypes, GameCore::CityTransferTypes)> f{
            "?SetPillaged@Districts@City@GameCore@@QEAAXPEAVInstance@District@3@_NW4PlayerTypes@3@W4CityTransferTypes@3@@Z", 0x11F610 };
        f(this, a0, a1, a2, a3);
    }
};

}  // namespace City
}  // namespace GameCore

