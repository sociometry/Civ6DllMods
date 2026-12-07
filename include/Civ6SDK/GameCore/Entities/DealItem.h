#pragma once
// ============================================================================
// Civ6SDK/Entities/DealItem.h
//
// GameCore::Diplomacy::Deal::Item::Instance —— 外交交易的单项条款
//
// 签名来自 GameCore_XP2_FinalRelease.map，用 tools/rva_to_symbol.exe
// 确认在 Loader 符号库中存在。只收两者都有的。
// 注释里的 0xXXXXXX 是当前版本 RVA（symdb），换版本会变，只作排查参照。
// ============================================================================

#include "Civ6SDK/GameCore/Entities/Common.h"

namespace GameCore::Diplomacy::Deal::Item {

class Instance {
public:
    // 0x5818b0  IsLocked(void) const
    bool IsLocked() const {
        static Civ6SDK::GameCoreFunction<bool(__fastcall*)(const GameCore::Diplomacy::Deal::Item::Instance*)> f{
            "?IsLocked@Instance@Item@Deal@Diplomacy@GameCore@@UEBA_NXZ", 0x5818b0 };
        return f(this);
    }

    // 0x581AF0  IsUnacceptable(void) const
    bool IsUnacceptable() const {
        static Civ6SDK::GameCoreFunction<bool(__fastcall*)(const GameCore::Diplomacy::Deal::Item::Instance*)> f{
            "?IsUnacceptable@Instance@Item@Deal@Diplomacy@GameCore@@UEBA_NXZ", 0x581af0 };
        return f(this);
    }

    // 0x582520  SetLocked(bool)
    void SetLocked(bool a0) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Diplomacy::Deal::Item::Instance*, bool)> f{
            "?SetLocked@Instance@Item@Deal@Diplomacy@GameCore@@UEAAX_N@Z", 0x582520 };
        f(this, a0);
    }

    // 0x582790  SetUnacceptable(bool)
    void SetUnacceptable(bool a0) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Diplomacy::Deal::Item::Instance*, bool)> f{
            "?SetUnacceptable@Instance@Item@Deal@Diplomacy@GameCore@@UEAAX_N@Z", 0x582790 };
        f(this, a0);
    }

    // 0x586C20  Enact(unsigned int)
    void Enact(unsigned int a0) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Diplomacy::Deal::Item::Instance*, unsigned int)> f{
            "?Enact@Instance@Item@Deal@Diplomacy@GameCore@@UEAAXI@Z", 0x586c20 };
        f(this, a0);
    }

    // 0x586CD0  GetParentType(void) const
    unsigned int GetParentType() const {
        static Civ6SDK::GameCoreFunction<unsigned int(__fastcall*)(const GameCore::Diplomacy::Deal::Item::Instance*)> f{
            "?GetParentType@Instance@Item@Deal@Diplomacy@GameCore@@QEBAIXZ", 0x586cd0 };
        return f(this);
    }

    // 0x586D90  GetSubTypeID(char *, unsigned __int64) const
    char const* GetSubTypeID(char* a0, unsigned __int64 a1) const {
        static Civ6SDK::GameCoreFunction<char const*(__fastcall*)(const GameCore::Diplomacy::Deal::Item::Instance*, char*, unsigned __int64)> f{
            "?GetSubTypeID@Instance@Item@Deal@Diplomacy@GameCore@@UEBAPEBDPEAD_K@Z", 0x586d90 };
        return f(this, a0, a1);
    }

    // 0x586E50  IsExpired(void) const
    bool IsExpired() const {
        static Civ6SDK::GameCoreFunction<bool(__fastcall*)(const GameCore::Diplomacy::Deal::Item::Instance*)> f{
            "?IsExpired@Instance@Item@Deal@Diplomacy@GameCore@@UEBA_NXZ", 0x586e50 };
        return f(this);
    }

    // 0x586F50  MakeLoggingDescription(char *, unsigned int)
    void MakeLoggingDescription(char* a0, unsigned int a1) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Diplomacy::Deal::Item::Instance*, char*, unsigned int)> f{
            "?MakeLoggingDescription@Instance@Item@Deal@Diplomacy@GameCore@@UEAAXPEADI@Z", 0x586f50 };
        f(this, a0, a1);
    }

    // 0x216530  SetSubType(unsigned int) —— 新版 ICF 折叠到 HksCompilerSettings::setIntLiteralsEnabled
    // （同为 mov [rcx+0x1C],edx; ret；Deal::Item vtable 槽 3 实证指向该址）。
    void SetSubType(unsigned int a0) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Diplomacy::Deal::Item::Instance*, unsigned int)> f{
            "?setIntLiteralsEnabled@HksCompilerSettings@@QEAAXW4IntLiteralOptions@1@@Z", 0x216530 };
        f(this, a0);
    }
};

}  // namespace GameCore::Diplomacy::Deal::Item
