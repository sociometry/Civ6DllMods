#pragma once
// ============================================================================
// Civ6SDK/GameCore/Managers/Diplomacy.h
//
// GameCore::Diplomacy::Manager —— 实体管理器。
//
// 签名来自 GameCore_XP2_FinalRelease.map（编译器产物），
// 并用 tools/rva_to_symbol.exe 批量确认在 Loader 符号库中存在。
// 只收两者都有的。
//
// 注释里的 0xXXXXXX 是当前版本 RVA（symdb 结果），换版本会变，
// 只作排查参照；实际调用走符号名。
// ============================================================================

#include "Civ6SDK/GameCore/Entities/Common.h"

namespace GameCore::Diplomacy {

class Manager {
public:
    // 0x183E20  PlayerTypes)
    bool AbandonSession(unsigned int a0, GameCore::PlayerTypes a1) {
        static Civ6SDK::GameCoreFunction<bool(__fastcall*)(GameCore::Diplomacy::Manager*, unsigned int, GameCore::PlayerTypes)> f{
            "?AbandonSession@Manager@Diplomacy@GameCore@@KA_NIW4PlayerTypes@3@@Z", 0x183e10 };
        return f(this, a0, a1);
    }

    // 0x184090  CloseAllOpenSessions(void)
    void CloseAllOpenSessions() {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Diplomacy::Manager*)> f{
            "?CloseAllOpenSessions@Manager@Diplomacy@GameCore@@SAXXZ", 0x184090 };
        f(this);
    }

    // 0x184230  CloseSession(unsigned int)
    bool CloseSession(unsigned int a0) {
        static Civ6SDK::GameCoreFunction<bool(__fastcall*)(GameCore::Diplomacy::Manager*, unsigned int)> f{
            "?CloseSession@Manager@Diplomacy@GameCore@@SA_NI@Z", 0x184230 };
        return f(this, a0);
    }

    // 0x185990  GetKeyNameOrNumber(unsigned int, char *, unsigned int)
    char const* GetKeyNameOrNumber(unsigned int a0, char* a1, unsigned int a2) {
        static Civ6SDK::GameCoreFunction<char const*(__fastcall*)(GameCore::Diplomacy::Manager*, unsigned int, char*, unsigned int)> f{
            "?GetKeyNameOrNumber@Manager@Diplomacy@GameCore@@SAPEBDIPEADI@Z", 0x185990 };
        return f(this, a0, a1, a2);
    }

    // 0x185B20  PlayerTypes)
    bool HandleCloseSession(unsigned int a0, GameCore::PlayerTypes a1) {
        static Civ6SDK::GameCoreFunction<bool(__fastcall*)(GameCore::Diplomacy::Manager*, unsigned int, GameCore::PlayerTypes)> f{
            "?HandleCloseSession@Manager@Diplomacy@GameCore@@KA_NIW4PlayerTypes@3@@Z", 0x185b10 };
        return f(this, a0, a1);
    }

    // 0x185D10  PlayerControlTypes)
    bool HasOpenSession(GameCore::PlayerControlTypes a0) {
        static Civ6SDK::GameCoreFunction<bool(__fastcall*)(GameCore::Diplomacy::Manager*, GameCore::PlayerControlTypes)> f{
            "?HasOpenSession@Manager@Diplomacy@GameCore@@SA_NW4PlayerControlTypes@3@@Z", 0x185d00 };
        return f(this, a0);
    }

    // 0x185DD0  PlayerTypes)
    bool HasOpenSession(GameCore::PlayerTypes a0, GameCore::PlayerTypes a1) {
        static Civ6SDK::GameCoreFunction<bool(__fastcall*)(GameCore::Diplomacy::Manager*, GameCore::PlayerTypes, GameCore::PlayerTypes)> f{
            "?HasOpenSession@Manager@Diplomacy@GameCore@@SA_NW4PlayerTypes@3@0@Z", 0x185dc0 };
        return f(this, a0, a1);
    }

    // 0x1860F0  PlayerTypes)
    bool HasQueuedSession(GameCore::PlayerTypes a0) {
        static Civ6SDK::GameCoreFunction<bool(__fastcall*)(GameCore::Diplomacy::Manager*, GameCore::PlayerTypes)> f{
            "?HasQueuedSession@Manager@Diplomacy@GameCore@@SA_NW4PlayerTypes@3@@Z", 0x1860e0 };
        return f(this, a0);
    }

    // 0x186B30  PlayerTypes, char const *)
    void Log(GameCore::PlayerTypes a0, GameCore::PlayerTypes a1, char const* a2) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Diplomacy::Manager*, GameCore::PlayerTypes, GameCore::PlayerTypes, char const*)> f{
            "?Log@Manager@Diplomacy@GameCore@@SAXW4PlayerTypes@3@0PEBD@Z", 0x186b20 };
        f(this, a0, a1, a2);
    }

    // 0x186BB0  OnGameTurnEnded(unsigned int)
    void OnGameTurnEnded(unsigned int a0) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Diplomacy::Manager*, unsigned int)> f{
            "?OnGameTurnEnded@Manager@Diplomacy@GameCore@@SAXI@Z", 0x186bb0 };
        f(this, a0);
    }

    // 0x186C40  Process(void)
    void Process() {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Diplomacy::Manager*)> f{
            "?Process@Manager@Diplomacy@GameCore@@SAXXZ", 0x186c40 };
        f(this);
    }

    // 0x186E50  ProcessPending(void)
    void ProcessPending() {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Diplomacy::Manager*)> f{
            "?ProcessPending@Manager@Diplomacy@GameCore@@SAXXZ", 0x186e50 };
        f(this);
    }

    // 0x1874C0  RegisterName(char const *)
    void RegisterName(char const* a0) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Diplomacy::Manager*, char const*)> f{
            "?RegisterName@Manager@Diplomacy@GameCore@@SAXPEBD@Z", 0x1874c0 };
        f(this, a0);
    }

    // 0x188130  Uninitialize(void)
    void Uninitialize() {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Diplomacy::Manager*)> f{
            "?Uninitialize@Manager@Diplomacy@GameCore@@SAXXZ", 0x188130 };
        f(this);
    }

    // 0x1882E0  PlayerTypes)
    void ValidatePending(GameCore::PlayerTypes a0) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Diplomacy::Manager*, GameCore::PlayerTypes)> f{
            "?ValidatePending@Manager@Diplomacy@GameCore@@SAXW4PlayerTypes@3@@Z", 0x1882d0 };
        f(this, a0);
    }
};

}  // namespace GameCore::Diplomacy
