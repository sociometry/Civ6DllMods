#pragma once
// ============================================================================
// Civ6SDK/GameCore/Effects/Services/TextProvider.h
//
// GameEffects::TextProvider —— 本地化文本提供者
//
// 签名来自 GameCore_XP2_FinalRelease.map，用 tools/rva_to_symbol.exe
// 逐个确认在 Loader 符号库中存在。只收两者都有的。
//
// 注释里的 0xXXXXXX 是当前版本 RVA（symdb 结果），换版本会变，
// 只作排查参照；实际调用走符号名。
// ============================================================================

#include "Civ6SDK/GameCore/Entities/Common.h"

namespace GameEffects {

class TextProvider {
public:
    // 0x956040  allocator<char>> const &) const
    std::string GetRequirementText(std::string a0, std::string const& a1) const {
        static Civ6SDK::GameCoreFunction<std::string(__fastcall*)(const GameEffects::TextProvider*, std::string, std::string const&)> f{
            "?GetRequirementText@TextProvider@GameEffects@@QEBA?AVString@Localization@@V?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@AEBV56@@Z", 0x956080 };
        return f(this, a0, a1);
    }

    // 0x956150  allocator<char>> const &) const
    std::string GetRequirementText(std::shared_ptr<GameEffects::IRequirement> a0, std::string const& a1) const {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(const GameEffects::TextProvider*, std::shared_ptr<GameEffects::IRequirement>, std::string const&, std::string*)> f{
            "?GetRequirementText@TextProvider@GameEffects@@QEBA?AVString@Localization@@V?$shared_ptr@VIRequirement@GameEffects@@@std@@AEBV?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@6@@Z", 0x956190 };
        std::string out{};
        f(this, a0, a1, &out);
        return out;
    }

    // 0x956220  allocator<char>> const &) const
    std::string GetRequirementTextKeyByContext(std::string a0, std::string const& a1) const {
        static Civ6SDK::GameCoreFunction<std::string(__fastcall*)(const GameEffects::TextProvider*, std::string, std::string const&)> f{
            "?GetRequirementTextKeyByContext@TextProvider@GameEffects@@QEBA?AV?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@V34@AEBV34@@Z", 0x956260 };
        return f(this, a0, a1);
    }

    // 0x956AB0  allocator<char>>) const
    std::string GetSummary(std::string a0) const {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(const GameEffects::TextProvider*, std::string, std::string*)> f{
            "?GetSummary@TextProvider@GameEffects@@QEBA?AVString@Localization@@V?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@@Z", 0x956af0 };
        std::string out{};
        f(this, a0, &out);
        return out;
    }

    // 0x956F60  allocator<char>> const &) const
    std::string GetText(std::string a0, std::string const& a1) const {
        static Civ6SDK::GameCoreFunction<std::string(__fastcall*)(const GameEffects::TextProvider*, std::string, std::string const&)> f{
            "?GetText@TextProvider@GameEffects@@QEBA?AVString@Localization@@V?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@AEBV56@@Z", 0x956fa0 };
        return f(this, a0, a1);
    }

    // 0x957070  IModifierObject>) const
    std::string GetText(std::shared_ptr<GameEffects::IModifier> a0, std::string const& a1, std::shared_ptr<GameEffects::IModifierObject> a2) const {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(const GameEffects::TextProvider*, std::shared_ptr<GameEffects::IModifier>, std::string const&, std::shared_ptr<GameEffects::IModifierObject>, std::string*)> f{
            "?GetText@TextProvider@GameEffects@@QEBA?AVString@Localization@@V?$shared_ptr@VIModifier@GameEffects@@@std@@AEBV?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@6@V?$shared_ptr@VIModifierObject@GameEffects@@@6@@Z", 0x9570b0 };
        std::string out{};
        f(this, a0, a1, a2, &out);
        return out;
    }

    // 0x9571A0  IModifierObject>) const
    std::string GetTextByContext(std::shared_ptr<GameEffects::IModifier> a0, std::string const& a1, std::shared_ptr<GameEffects::IModifierObject> a2) const {
        static Civ6SDK::GameCoreFunction<std::string(__fastcall*)(const GameEffects::TextProvider*, std::shared_ptr<GameEffects::IModifier>, std::string const&, std::shared_ptr<GameEffects::IModifierObject>)> f{
            "?GetTextByContext@TextProvider@GameEffects@@QEBA?AVString@Localization@@V?$shared_ptr@VIModifier@GameEffects@@@std@@AEBV?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@6@V?$shared_ptr@VIModifierObject@GameEffects@@@6@@Z", 0x9571e0 };
        return f(this, a0, a1, a2);
    }

    // 0x957390  allocator<char>> const &) const
    std::string GetTextKeyByContext(std::string a0, std::string const& a1) const {
        static Civ6SDK::GameCoreFunction<std::string(__fastcall*)(const GameEffects::TextProvider*, std::string, std::string const&)> f{
            "?GetTextKeyByContext@TextProvider@GameEffects@@QEBA?AV?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@V34@AEBV34@@Z", 0x9573d0 };
        return f(this, a0, a1);
    }

    // 0x9716F0  IModifierObject> const &) const
    void PushKnownArguments(std::shared_ptr<GameEffects::IModifierDefinition> const& a0, std::string& a1, std::shared_ptr<GameEffects::IModifierObject> const& a2) const {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(const GameEffects::TextProvider*, std::shared_ptr<GameEffects::IModifierDefinition> const&, std::string&, std::shared_ptr<GameEffects::IModifierObject> const&)> f{
            "?PushKnownArguments@TextProvider@GameEffects@@AEBAXAEBV?$shared_ptr@VIModifierDefinition@GameEffects@@@std@@AEAVString@Localization@@AEBV?$shared_ptr@VIModifierObject@GameEffects@@@4@@Z", 0x971730 };
        f(this, a0, a1, a2);
    }

    // 0x9719F0  IModifierObject> const &) const
    void PushKnownArguments(std::shared_ptr<GameEffects::IRequirementDefinition> const& a0, std::string& a1, std::shared_ptr<GameEffects::IModifierObject> const& a2) const {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(const GameEffects::TextProvider*, std::shared_ptr<GameEffects::IRequirementDefinition> const&, std::string&, std::shared_ptr<GameEffects::IModifierObject> const&)> f{
            "?PushKnownArguments@TextProvider@GameEffects@@AEBAXAEBV?$shared_ptr@VIRequirementDefinition@GameEffects@@@std@@AEAVString@Localization@@AEBV?$shared_ptr@VIModifierObject@GameEffects@@@4@@Z", 0x971a30 };
        f(this, a0, a1, a2);
    }
};

}  // namespace GameEffects
