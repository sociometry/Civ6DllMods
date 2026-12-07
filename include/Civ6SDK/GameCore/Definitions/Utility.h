#pragma once
// ============================================================================
// Civ6SDK/GameCore/Definitions/Utility.h
//
// GameCore::Definition::Utility —— 工具/通用定义
//
// 定义对象是 SQL 数据表的运行时视图（一张 SQL 表 = 一个 Definition 类）。
// 纯数据 + 少量派生查询，没有生命周期管理 —— 对象归引擎所有。
//
// 签名来自 GameCore_XP2_FinalRelease.map，用 tools/rva_to_symbol.exe
// 确认在 Loader 符号库中存在。只收两者都有的。
// ============================================================================

#include "Civ6SDK/GameCore/Entities/Common.h"

namespace GameCore {
namespace Definition {

class Utility {
public:
    // 0x7D1D00  GreatPersonActionAttachmentTargetTypes)
    char const* GreatPersonActionAttachmentTargetTypeToName(GameCore::GreatPersonActionAttachmentTargetTypes a0) {
        static Civ6SDK::GameCoreFunction<char const*(__fastcall*)(GameCore::Definition::Utility*, GameCore::GreatPersonActionAttachmentTargetTypes)> f{
            "?GreatPersonActionAttachmentTargetTypeToName@Utility@Definition@GameCore@@SAPEBDW4GreatPersonActionAttachmentTargetTypes@3@@Z", 0x7d1d40 };
        return f(this, a0);
    }

    // 0x7D8450  ResourceTypes)
    bool IsResourceArtifact(GameCore::ResourceTypes a0) {
        static Civ6SDK::GameCoreFunction<bool(__fastcall*)(GameCore::Definition::Utility*, GameCore::ResourceTypes)> f{
            "?IsResourceArtifact@Utility@Definition@GameCore@@SA_NW4ResourceTypes@3@@Z", 0x7d8490 };
        return f(this, a0);
    }

    // 0x7D8510  ResourceTypes)
    bool IsResourceBonus(GameCore::ResourceTypes a0) {
        static Civ6SDK::GameCoreFunction<bool(__fastcall*)(GameCore::Definition::Utility*, GameCore::ResourceTypes)> f{
            "?IsResourceBonus@Utility@Definition@GameCore@@SA_NW4ResourceTypes@3@@Z", 0x7d8550 };
        return f(this, a0);
    }

    // 0x7D85D0  ResourceTypes)
    bool IsResourceLeyline(GameCore::ResourceTypes a0) {
        static Civ6SDK::GameCoreFunction<bool(__fastcall*)(GameCore::Definition::Utility*, GameCore::ResourceTypes)> f{
            "?IsResourceLeyline@Utility@Definition@GameCore@@SA_NW4ResourceTypes@3@@Z", 0x7d8610 };
        return f(this, a0);
    }

    // 0x7D8690  ResourceTypes)
    bool IsResourceLuxury(GameCore::ResourceTypes a0) {
        static Civ6SDK::GameCoreFunction<bool(__fastcall*)(GameCore::Definition::Utility*, GameCore::ResourceTypes)> f{
            "?IsResourceLuxury@Utility@Definition@GameCore@@SA_NW4ResourceTypes@3@@Z", 0x7d86d0 };
        return f(this, a0);
    }

    // 0x7D8750  ResourceTypes)
    bool IsResourceStrategic(GameCore::ResourceTypes a0) {
        static Civ6SDK::GameCoreFunction<bool(__fastcall*)(GameCore::Definition::Utility*, GameCore::ResourceTypes)> f{
            "?IsResourceStrategic@Utility@Definition@GameCore@@SA_NW4ResourceTypes@3@@Z", 0x7d8790 };
        return f(this, a0);
    }
};

}  // namespace Definition
}  // namespace GameCore
