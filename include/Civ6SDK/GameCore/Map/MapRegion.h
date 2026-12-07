#pragma once
// ============================================================================
// Civ6SDK/GameCore/Map/MapRegion.h
//
// GameCore::Map::Region::Instance —— 地图区块
//
// 签名来自 GameCore_XP2_FinalRelease.map，用 tools/rva_to_symbol.exe
// 确认在 Loader 符号库中存在。只收两者都有的。
// ============================================================================

#include "Civ6SDK/GameCore/Entities/Common.h"

// Map 子命名空间的前向声明。必须放在 GameCore::Map 外面 ——
// 在 Map 内部写 ::GameCore::Map::Continent::Instance 时，
// 编译器要先知道 Continent 是个命名空间。
namespace GameCore {
namespace Map {
namespace Continent  { class Instance; }
namespace Region     { class Instance; }
namespace Area       { class Instance; }
namespace River      { class Instance; }
namespace Territory  { class Instance; }
namespace Feature    { class Instance; }
namespace Improvement{ class Instance; }
namespace Landmass   { class Instance; }
namespace StartRegion{ class Instance; }
namespace Route      { namespace Portal { class Instance; } }
namespace Player     { namespace Visibility { class Instance; } }
}  // namespace Map
}  // namespace GameCore

namespace GameCore {
namespace Map {
namespace Region {


class Instance {
public:
    // 0x02B8C0  BreakLinkTo(unsigned int)
    void BreakLinkTo(unsigned int a0) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Map::Region::Instance*, unsigned int)> f{
            "?BreakLinkTo@Instance@Region@Map@GameCore@@QEAAXI@Z", 0x02B8C0 };
        f(this, a0);
    }

    // 0x02BDC0  JoinTo(unsigned int)
    void JoinTo(unsigned int a0) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Map::Region::Instance*, unsigned int)> f{
            "?JoinTo@Instance@Region@Map@GameCore@@QEAAXI@Z", 0x02BDC0 };
        f(this, a0);
    }
};
}  // namespace Region

}  // namespace Map
}  // namespace GameCore
