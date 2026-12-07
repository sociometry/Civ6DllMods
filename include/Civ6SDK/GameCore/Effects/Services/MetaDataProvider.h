#pragma once
// ============================================================================
// Civ6SDK/GameCore/Effects/Services/MetaDataProvider.h
//
// GameEffects::MetaDataProvider —— modifier 元数据取值
//
// 签名来自 GameCore_XP2_FinalRelease.map，用 tools/rva_to_symbol.exe
// 逐个确认在 Loader 符号库中存在。只收两者都有的。
//
// 注释里的 0xXXXXXX 是当前版本 RVA（symdb 结果），换版本会变，
// 只作排查参照；实际调用走符号名。
// ============================================================================

#include "Civ6SDK/GameCore/Entities/Common.h"

namespace GameEffects {

class MetaDataProvider {
public:
    // 0x95B220  IModifierObject> const &, class FixedPointT<8> &)
    bool GetValue(std::shared_ptr<GameEffects::IModifier>& a0, std::string const& a1, std::shared_ptr<GameEffects::IModifierObject> const& a2, Types::FixedPointT<8>& a3) {
        static Civ6SDK::GameCoreFunction<bool(__fastcall*)(GameEffects::MetaDataProvider*, std::shared_ptr<GameEffects::IModifier>&, std::string const&, std::shared_ptr<GameEffects::IModifierObject> const&, Types::FixedPointT<8>&)> f{
            "?GetValue@MetaDataProvider@GameEffects@@QEAA_NAEAV?$shared_ptr@VIModifier@GameEffects@@@std@@AEBV?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@4@AEBV?$shared_ptr@VIModifierObject@GameEffects@@@4@AEAV?$FixedPointT@$07@@@Z", 0x95b260 };
        return f(this, a0, a1, a2, a3);
    }
};

}  // namespace GameEffects
