#pragma once
// ============================================================================
// Civ6SDK/GameCore/Managers/City.h
//
// GameCore::City::Manager —— 实体管理器（单例）。
//
// ---------------------------------------------------------------------------
// 管理器 vs 实例
// ---------------------------------------------------------------------------
// Instance 是"某个实体自己"的方法（这个单位能攻击吗、这个城市叫什么名字）。
// Manager 是"创建/销毁/批量查询实体"的入口（造一个单位、杀掉一个单位）。
//
// 两者互补：Manager 的方法大多以 Instance* 作为第一个参数。
//
// ---------------------------------------------------------------------------
// 数据来源与收录标准
// ---------------------------------------------------------------------------
// 签名来自 GameCore_XP2_FinalRelease.map（编译器产物），
// 并用 tools/rva_to_symbol.exe 逐个确认在 Loader 符号库里存在。
// 只收两者都有的。
//
// 注释里的 0xXXXXXX 是当前版本 RVA，换版本会变，只作排查参照。
// ============================================================================

#include "Civ6SDK/GameCore/Entities/Common.h"

namespace GameCore {
namespace City {

class Manager {
public:
    // 0x141B10  Instance *, bool)
    void Destroy(GameCore::City::Instance* a0, bool a1) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::City::Manager*, GameCore::City::Instance*, bool)> f{
            "?Destroy@Manager@City@GameCore@@SAXPEAVInstance@23@_N@Z", 0x141b00 };
        f(this, a0, a1);
    }

    // 0x141B50  Instance *, bool)
    void Destroy(GameCore::District::Instance* a0, bool a1) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::City::Manager*, GameCore::District::Instance*, bool)> f{
            "?Destroy@Manager@City@GameCore@@SAXPEAVInstance@District@3@_N@Z", 0x141b40 };
        f(this, a0, a1);
    }

    // 0x141C60  Instance *, bool)
    bool DestroyCityAndMoveCapital(GameCore::City::Instance* a0, bool a1) {
        static Civ6SDK::GameCoreFunction<bool(__fastcall*)(GameCore::City::Manager*, GameCore::City::Instance*, bool)> f{
            "?DestroyCityAndMoveCapital@Manager@City@GameCore@@SA_NPEAVInstance@23@_N@Z", 0x141c50 };
        return f(this, a0, a1);
    }

    // 0x142170  GetGameAverageCitySize(void)
    int GetGameAverageCitySize() {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(GameCore::City::Manager*)> f{
            "?GetGameAverageCitySize@Manager@City@GameCore@@SAHXZ", 0x142170 };
        return f(this);
    }

    // 0x142230  BuildingTypes)
    int GetNumBuildings(GameCore::BuildingTypes a0) {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(GameCore::City::Manager*, GameCore::BuildingTypes)> f{
            "?GetNumBuildings@Manager@City@GameCore@@SAHW4BuildingTypes@3@@Z", 0x142220 };
        return f(this, a0);
    }

    // 0x142260  GetNumOriginalAICities(bool)
    unsigned int GetNumOriginalAICities(bool a0) {
        static Civ6SDK::GameCoreFunction<unsigned int(__fastcall*)(GameCore::City::Manager*, bool)> f{
            "?GetNumOriginalAICities@Manager@City@GameCore@@SAI_N@Z", 0x142260 };
        return f(this, a0);
    }

    // 0x142390  Instance *)
    void Heal(GameCore::City::Instance* a0) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::City::Manager*, GameCore::City::Instance*)> f{
            "?Heal@Manager@City@GameCore@@SAXPEAVInstance@23@@Z", 0x142380 };
        f(this, a0);
    }

    // 0x1425C0  Instance *)
    void MoveCapital(GameCore::PlayerTypes a0, GameCore::City::Instance* a1) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::City::Manager*, GameCore::PlayerTypes, GameCore::City::Instance*)> f{
            "?MoveCapital@Manager@City@GameCore@@SAXW4PlayerTypes@3@PEAVInstance@23@@Z", 0x1425b0 };
        f(this, a0, a1);
    }

    // 0x142CC0  Instance *, bool, bool)
    void SetComplete(GameCore::District::Instance* a0, bool a1, bool a2) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::City::Manager*, GameCore::District::Instance*, bool, bool)> f{
            "?SetComplete@Manager@City@GameCore@@SAXPEAVInstance@District@3@_N1@Z", 0x142cb0 };
        f(this, a0, a1, a2);
    }
};

}  // namespace City
}  // namespace GameCore