#pragma once
// ============================================================================
// Civ6SDK/GameCore/Managers/Quests.h
//
// GameCore::Quests::Manager —— 实体管理器。
//
// 签名来自 GameCore_XP2_FinalRelease.map（编译器产物），
// 并用 tools/rva_to_symbol.exe 批量确认在 Loader 符号库中存在。
// 只收两者都有的。
//
// 注释里的 0xXXXXXX 是当前版本 RVA（symdb 结果），换版本会变，
// 只作排查参照；实际调用走符号名。
// ============================================================================

#include "Civ6SDK/GameCore/Entities/Common.h"

namespace GameCore::Quests {

class Manager {
public:
    // 0x649D90  QuestTypes)
    void AllocateAndRegisterQuest(GameCore::QuestTypes a0) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Quests::Manager*, GameCore::QuestTypes)> f{
            "??$AllocateAndRegisterQuest@VClearBarbarianCamp@Logic@Quests@GameCore@@@Manager@Quests@GameCore@@AEAAXW4QuestTypes@2@@Z", 0x649dc0 };
        f(this, a0);
    }

    // 0x64B400  PlayerTypes)
    void AttemptNewQuests(GameCore::PlayerTypes a0, GameCore::PlayerTypes a1) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Quests::Manager*, GameCore::PlayerTypes, GameCore::PlayerTypes)> f{
            "?AttemptNewQuests@Manager@Quests@GameCore@@AEAAXW4PlayerTypes@3@0@Z", 0x64b430 };
        f(this, a0, a1);
    }

    // 0x64B850  CleanupFinishedQuests(void)
    void CleanupFinishedQuests() {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Quests::Manager*)> f{
            "?CleanupFinishedQuests@Manager@Quests@GameCore@@AEAAXXZ", 0x64b850 };
        f(this);
    }

    // 0x64BC10  DoTurn(void)
    void DoTurn() {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Quests::Manager*)> f{
            "?DoTurn@Manager@Quests@GameCore@@UEAAXXZ", 0x64bc10 };
        f(this);
    }

    // 0x64C140  EraTypes)
    void OnGameEraChanged(GameCore::EraTypes a0, GameCore::EraTypes a1) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Quests::Manager*, GameCore::EraTypes, GameCore::EraTypes)> f{
            "?OnGameEraChanged@Manager@Quests@GameCore@@AEAAXW4EraTypes@3@0@Z", 0x64c170 };
        f(this, a0, a1);
    }

    // 0x64C200  EraTypes)
    void OnPlayerChangeEra(GameCore::PlayerTypes a0, GameCore::EraTypes a1, GameCore::EraTypes a2) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Quests::Manager*, GameCore::PlayerTypes, GameCore::EraTypes, GameCore::EraTypes)> f{
            "?OnPlayerChangeEra@Manager@Quests@GameCore@@AEAAXW4PlayerTypes@3@W4EraTypes@3@1@Z", 0x64c230 };
        f(this, a0, a1, a2);
    }

    // 0x64C290  Instance *)
    void OnPlayersMet(GameCore::Player::Instance* a0, GameCore::Player::Instance* a1) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Quests::Manager*, GameCore::Player::Instance*, GameCore::Player::Instance*)> f{
            "?OnPlayersMet@Manager@Quests@GameCore@@AEAAXPEAVInstance@Player@3@0@Z", 0x64c2c0 };
        f(this, a0, a1);
    }

    // 0x64C4C0  Reset(void)
    void Reset() {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Quests::Manager*)> f{
            "?Reset@Manager@Quests@GameCore@@UEAAXXZ", 0x64c4c0 };
        f(this);
    }

    // 0x64C520  SubscribeToSignals(void)
    void SubscribeToSignals() {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Quests::Manager*)> f{
            "?SubscribeToSignals@Manager@Quests@GameCore@@AEAAXXZ", 0x64c520 };
        f(this);
    }

    // 0x64C7C0  Uninitialize(void)
    void Uninitialize() {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Quests::Manager*)> f{
            "?Uninitialize@Manager@Quests@GameCore@@UEAAXXZ", 0x64c7c0 };
        f(this);
    }
};

}  // namespace GameCore::Quests
