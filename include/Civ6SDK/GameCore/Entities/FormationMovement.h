#pragma once
// ============================================================================
// Civ6SDK/GameCore/Entities/FormationMovement.h
//
// GameCore::Formation::Movement —— 编队移动 —— 34/39 = 87%
//
// 签名来自 GameCore_XP2_FinalRelease.map，用 tools/rva_to_symbol.exe
// 确认在 Loader 符号库中存在。只收两者都有的。
// ============================================================================

#include "Civ6SDK/GameCore/Entities/Common.h"

struct lua_State;

namespace GameCore {
namespace Formation {
class Movement {
public:
    // 0x1A83A0  Initialize()
    void Initialize() {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Formation::Movement*)> f{
            "?Initialize@Movement@Formation@GameCore@@QEAAXXZ", 0x1a83a0 };
        f(this);
    }

    // 0x1A8400  IsInZOC(class GameCore::Formation::Instance const *))
    static bool IsInZOC(GameCore::Formation::Instance const* a0) {
        static Civ6SDK::GameCoreFunction<bool(__fastcall*)(GameCore::Formation::Instance const*)> f{
            "?IsInZOC@Movement@Formation@GameCore@@SA_NPEBVInstance@23@@Z", 0x1a8400 };
        return f(a0);
    }
};

}  // namespace Formation
}  // namespace GameCore

