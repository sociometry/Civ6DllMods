#pragma once
// ============================================================================
// Civ6SDK/GameCore/Entities/Congress/CongressResolutionTarget.h
//
// GameCore::Congress::ResolutionTarget —— 决议目标 —— 48/64 = 75%
//
// 签名来自 GameCore_XP2_FinalRelease.map，用 tools/rva_to_symbol.exe
// 确认在 Loader 符号库中存在。只收两者都有的。
// ============================================================================

#include "Civ6SDK/GameCore/Entities/Common.h"

struct lua_State;

namespace GameCore {
namespace Congress {
class ResolutionTarget {
public:
    // 0x3D1030  SubmitTarget(enum GameCore::PlayerTypes, enum GameCore::BuildingTypes const &))
    void SubmitTarget(GameCore::PlayerTypes a0, GameCore::BuildingTypes const& a1) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Congress::ResolutionTarget*, GameCore::PlayerTypes, GameCore::BuildingTypes const&)> f{
            "?SubmitTarget@ResolutionTarget@Congress@GameCore@@UEAAXW4PlayerTypes@3@AEBW4BuildingTypes@3@@Z", 0x3d1030 };
        f(this, a0, a1);
    }

    // 0x3D1040  SubmitTarget(enum GameCore::PlayerTypes, enum GameCore::DistrictTypes const &))
    void SubmitTarget(GameCore::PlayerTypes a0, GameCore::DistrictTypes const& a1) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Congress::ResolutionTarget*, GameCore::PlayerTypes, GameCore::DistrictTypes const&)> f{
            "?SubmitTarget@ResolutionTarget@Congress@GameCore@@UEAAXW4PlayerTypes@3@AEBW4DistrictTypes@3@@Z", 0x3d1040 };
        f(this, a0, a1);
    }

    // 0x3D1050  SubmitTarget(enum GameCore::PlayerTypes, enum GameCore::FeatureTypes const &))
    void SubmitTarget(GameCore::PlayerTypes a0, GameCore::FeatureTypes const& a1) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Congress::ResolutionTarget*, GameCore::PlayerTypes, GameCore::FeatureTypes const&)> f{
            "?SubmitTarget@ResolutionTarget@Congress@GameCore@@UEAAXW4PlayerTypes@3@AEBW4FeatureTypes@3@@Z", 0x3d1050 };
        f(this, a0, a1);
    }

    // 0x3D1060  SubmitTarget(enum GameCore::PlayerTypes, enum GameCore::GovernmentTypes const &))
    void SubmitTarget(GameCore::PlayerTypes a0, GameCore::GovernmentTypes const& a1) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Congress::ResolutionTarget*, GameCore::PlayerTypes, GameCore::GovernmentTypes const&)> f{
            "?SubmitTarget@ResolutionTarget@Congress@GameCore@@UEAAXW4PlayerTypes@3@AEBW4GovernmentTypes@3@@Z", 0x3d1060 };
        f(this, a0, a1);
    }

    // 0x3D1070  SubmitTarget(enum GameCore::PlayerTypes, enum GameCore::GovernorTypes const &))
    void SubmitTarget(GameCore::PlayerTypes a0, GameCore::GovernorTypes const& a1) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Congress::ResolutionTarget*, GameCore::PlayerTypes, GameCore::GovernorTypes const&)> f{
            "?SubmitTarget@ResolutionTarget@Congress@GameCore@@UEAAXW4PlayerTypes@3@AEBW4GovernorTypes@3@@Z", 0x3d1070 };
        f(this, a0, a1);
    }

    // 0x3D1080  SubmitTarget(enum GameCore::PlayerTypes, enum GameCore::GreatPersonClassTypes cons)
    void SubmitTarget(GameCore::PlayerTypes a0, GameCore::GreatPersonClassTypes const& a1) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Congress::ResolutionTarget*, GameCore::PlayerTypes, GameCore::GreatPersonClassTypes const&)> f{
            "?SubmitTarget@ResolutionTarget@Congress@GameCore@@UEAAXW4PlayerTypes@3@AEBW4GreatPersonClassTypes@3@@Z", 0x3d1080 };
        f(this, a0, a1);
    }

    // 0x3D1090  SubmitTarget(enum GameCore::PlayerTypes, enum GameCore::GreatWorkObjectTypes const)
    void SubmitTarget(GameCore::PlayerTypes a0, GameCore::GreatWorkObjectTypes const& a1) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Congress::ResolutionTarget*, GameCore::PlayerTypes, GameCore::GreatWorkObjectTypes const&)> f{
            "?SubmitTarget@ResolutionTarget@Congress@GameCore@@UEAAXW4PlayerTypes@3@AEBW4GreatWorkObjectTypes@3@@Z", 0x3d1090 };
        f(this, a0, a1);
    }

    // 0x3D10A0  SubmitTarget(enum GameCore::PlayerTypes, enum GameCore::MinorCivBonusTypes const &)
    void SubmitTarget(GameCore::PlayerTypes a0, GameCore::MinorCivBonusTypes const& a1) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Congress::ResolutionTarget*, GameCore::PlayerTypes, GameCore::MinorCivBonusTypes const&)> f{
            "?SubmitTarget@ResolutionTarget@Congress@GameCore@@UEAAXW4PlayerTypes@3@AEBW4MinorCivBonusTypes@3@@Z", 0x3d10a0 };
        f(this, a0, a1);
    }

    // 0x3D10B0  SubmitTarget(enum GameCore::PlayerTypes, enum GameCore::PolicyTypes const &))
    void SubmitTarget(GameCore::PlayerTypes a0, GameCore::PolicyTypes const& a1) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Congress::ResolutionTarget*, GameCore::PlayerTypes, GameCore::PolicyTypes const&)> f{
            "?SubmitTarget@ResolutionTarget@Congress@GameCore@@UEAAXW4PlayerTypes@3@AEBW4PolicyTypes@3@@Z", 0x3d10b0 };
        f(this, a0, a1);
    }

    // 0x3D10C0  SubmitTarget(enum GameCore::PlayerTypes, enum GameCore::ProjectTypes const &))
    void SubmitTarget(GameCore::PlayerTypes a0, GameCore::ProjectTypes const& a1) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Congress::ResolutionTarget*, GameCore::PlayerTypes, GameCore::ProjectTypes const&)> f{
            "?SubmitTarget@ResolutionTarget@Congress@GameCore@@UEAAXW4PlayerTypes@3@AEBW4ProjectTypes@3@@Z", 0x3d10c0 };
        f(this, a0, a1);
    }

    // 0x3D10D0  SubmitTarget(enum GameCore::PlayerTypes, enum GameCore::ReligionTypes const &))
    void SubmitTarget(GameCore::PlayerTypes a0, GameCore::ReligionTypes const& a1) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Congress::ResolutionTarget*, GameCore::PlayerTypes, GameCore::ReligionTypes const&)> f{
            "?SubmitTarget@ResolutionTarget@Congress@GameCore@@UEAAXW4PlayerTypes@3@AEBW4ReligionTypes@3@@Z", 0x3d10d0 };
        f(this, a0, a1);
    }

    // 0x3D10E0  SubmitTarget(enum GameCore::PlayerTypes, enum GameCore::ResourceTypes const &))
    void SubmitTarget(GameCore::PlayerTypes a0, GameCore::ResourceTypes const& a1) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Congress::ResolutionTarget*, GameCore::PlayerTypes, GameCore::ResourceTypes const&)> f{
            "?SubmitTarget@ResolutionTarget@Congress@GameCore@@UEAAXW4PlayerTypes@3@AEBW4ResourceTypes@3@@Z", 0x3d10e0 };
        f(this, a0, a1);
    }

    // 0x3D10F0  SubmitTarget(enum GameCore::PlayerTypes, enum GameCore::UnitOperationTypes const &)
    void SubmitTarget(GameCore::PlayerTypes a0, GameCore::UnitOperationTypes const& a1) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Congress::ResolutionTarget*, GameCore::PlayerTypes, GameCore::UnitOperationTypes const&)> f{
            "?SubmitTarget@ResolutionTarget@Congress@GameCore@@UEAAXW4PlayerTypes@3@AEBW4UnitOperationTypes@3@@Z", 0x3d10f0 };
        f(this, a0, a1);
    }

    // 0x3D1100  SubmitTarget(enum GameCore::PlayerTypes, enum GameCore::UnitPromotionClassTypes co)
    void SubmitTarget(GameCore::PlayerTypes a0, GameCore::UnitPromotionClassTypes const& a1) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Congress::ResolutionTarget*, GameCore::PlayerTypes, GameCore::UnitPromotionClassTypes const&)> f{
            "?SubmitTarget@ResolutionTarget@Congress@GameCore@@UEAAXW4PlayerTypes@3@AEBW4UnitPromotionClassTypes@3@@Z", 0x3d1100 };
        f(this, a0, a1);
    }

    // 0x3D1110  SubmitTarget(enum GameCore::PlayerTypes, enum GameCore::YieldTypes const &))
    void SubmitTarget(GameCore::PlayerTypes a0, GameCore::YieldTypes const& a1) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Congress::ResolutionTarget*, GameCore::PlayerTypes, GameCore::YieldTypes const&)> f{
            "?SubmitTarget@ResolutionTarget@Congress@GameCore@@UEAAXW4PlayerTypes@3@AEBW4YieldTypes@3@@Z", 0x3d1110 };
        f(this, a0, a1);
    }
};

}  // namespace Congress
}  // namespace GameCore

