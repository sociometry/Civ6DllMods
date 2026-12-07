#pragma once
// ============================================================================
// Civ6SDK/Entities/Deal.h
//
// GameCore::Diplomacy::Deal::Instance —— 外交交易
//
// 签名来自 GameCore_XP2_FinalRelease.map，用 tools/rva_to_symbol.exe
// 逐个确认在 Loader 符号库中存在。只收两者都有的。
// 注释里的 0xXXXXXX 是当前版本 RVA（symdb），换版本会变，只作排查参照。
// ============================================================================

#include "Civ6SDK/GameCore/Entities/Common.h"

namespace GameCore::Diplomacy::Deal {

class Instance {
public:
    // 0x57E690  ClearItems(void)
    void ClearItems() {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Diplomacy::Deal::Instance*)> f{
            "?ClearItems@Instance@Deal@Diplomacy@GameCore@@QEAAXXZ", 0x57e690 };
        f(this);
    }

    // 0x57E9D0  PlayerTypes)
    void DoTurn(GameCore::PlayerTypes a0) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Diplomacy::Deal::Instance*, GameCore::PlayerTypes)> f{
            "?DoTurn@Instance@Deal@Diplomacy@GameCore@@QEAAXW4PlayerTypes@4@@Z", 0x57ea10 };
        f(this, a0);
    }

    // 0x57EBD0  Enact(void)
    void Enact() {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Diplomacy::Deal::Instance*)> f{
            "?Enact@Instance@Deal@Diplomacy@GameCore@@QEAAXXZ", 0x57ebd0 };
        f(this);
    }

    // 0x57F0F0  HasUnacceptableItems(void) const
    bool HasUnacceptableItems() const {
        static Civ6SDK::GameCoreFunction<bool(__fastcall*)(const GameCore::Diplomacy::Deal::Instance*)> f{
            "?HasUnacceptableItems@Instance@Deal@Diplomacy@GameCore@@QEBA_NXZ", 0x57f0f0 };
        return f(this);
    }

    // 0x57F2B0  IsExpired(void) const
    bool IsExpired() const {
        static Civ6SDK::GameCoreFunction<bool(__fastcall*)(const GameCore::Diplomacy::Deal::Instance*)> f{
            "?IsExpired@Instance@Deal@Diplomacy@GameCore@@QEBA_NXZ", 0x57f2b0 };
        return f(this);
    }

    // 0x57F430  RemoveExpiredItems(void)
    void RemoveExpiredItems() {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Diplomacy::Deal::Instance*)> f{
            "?RemoveExpiredItems@Instance@Deal@Diplomacy@GameCore@@AEAAXXZ", 0x57f430 };
        f(this);
    }

    // 0x57F9E0  RemoveItemByID(unsigned int)
    bool RemoveItemByID(unsigned int a0) {
        static Civ6SDK::GameCoreFunction<bool(__fastcall*)(GameCore::Diplomacy::Deal::Instance*, unsigned int)> f{
            "?RemoveItemByID@Instance@Deal@Diplomacy@GameCore@@QEAA_NI@Z", 0x57f9e0 };
        return f(this, a0);
    }

    // 0x57FB40  RemoveItemIndex(unsigned int)
    bool RemoveItemIndex(unsigned int a0) {
        static Civ6SDK::GameCoreFunction<bool(__fastcall*)(GameCore::Diplomacy::Deal::Instance*, unsigned int)> f{
            "?RemoveItemIndex@Instance@Deal@Diplomacy@GameCore@@QEAA_NI@Z", 0x57fb40 };
        return f(this, a0);
    }
};

}  // namespace GameCore::Diplomacy::Deal
