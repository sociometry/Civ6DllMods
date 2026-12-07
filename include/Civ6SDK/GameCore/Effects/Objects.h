#pragma once
// ============================================================================
// Civ6SDK/GameCore/Effects/Objects.h
//
// GameEffects::Objects::* —— modifier 系统里的 20 个实体包装类。
//
// ---------------------------------------------------------------------------
// 它们是什么
// ---------------------------------------------------------------------------
// Modifier 可以挂在 Unit / City / District / Player ... 上，但引擎的
// ApplyEffect 只给一个抽象的 IModifierObject。Objects::* 就是"把某个具体
// 实体包上一层 modifier 接口"的壳子：
//
//   IModifierObject --QueryInterface(kXxxInterface)--> Objects::Xxx
//
// Objects::Xxx 继承 Objects::ModifierObject，自己也是一条完整虚表，
// 上面挂着十几个"取实体"的方法：
//
//   GetPlot / GetPlotIndex / GetPlotLocation    地块三件套
//   GetPlayerId / GetTeam / EditPlayer          归属
//   GetCity / EditCity / GetDistrict / GetUnit  具体实体
//   GetName / GetTypeName / ToString / GetTypeId 标识
//
// ---------------------------------------------------------------------------
// 与 GameCore::Xxx::Instance 的区别
// ---------------------------------------------------------------------------
//   Objects::Unit              壳子，带 modifier 接口；QI 的目标
//   GameCore::Unit::Instance   真身，业务方法都在它上面
//
//   obj->As<GameCore::Unit::Instance>()   // 一步到位（SDK 内部走 QI）
//   objectsUnit->GetUnit()                // 同样能到，但手上得先有壳子
//
// 两条路通向同一个实体。区别是：拿到壳子之后，GetPlot / GetPlayerId
// 这些是现成的；只有真身时，这些得自己 ResolveByName。
//
// ---------------------------------------------------------------------------
// 取证
// ---------------------------------------------------------------------------
// 每个方法的符号名与 RVA 都取自官方 PDB（symdb），一条没猜。
// 接口子对象布局从构造函数反汇编读出，例如 Improvement：
//
//   lea rax, ??_7Improvement@...6BModifierObject@12@@   mov [rdi],      rax
//   lea rax, ??_7Improvement@...6BICityInterface@@       mov [rdi+0F0h], rax
//   lea rax, ??_7Improvement@...6BIImprovementInterface@ mov [rdi+100h], rax
//   lea rax, ??_7Improvement@...6BIPlotInterface@@       mov [rdi+110h], rax
//   lea rax, ??_7Improvement@...6BIPlayerInterface@@     mov [rdi+120h], rax
//   lea rax, ??_7Improvement@...6BITeamInterface@@       mov [rdi+130h], rax
//   lea rax, ??_7City@...6BIGameInterface@@              mov [rdi+140h], rax
//
// 这与 IModifierObject::QueryInterface 的语义（返回子对象+8）正好对上。
// 所以 Improvement 响应 6 个接口：City / Improvement / Plot / Player / Team / Game。
//
// 反过来也印证了：QI 一次只能拿到一个子对象，所以想同时访问多个接口时，
// 直接持有 Objects::Improvement* 比反复 QI 更省事。
//
// ---------------------------------------------------------------------------
// 这些类是"视图"，不要 new / delete
// ---------------------------------------------------------------------------
// 对象由引擎的 ObjectPool 分配，生命周期挂在 shared_ptr 上。
// 在这里声明虚函数会为 DLL 生成假虚表，因此下面全部用 GameCoreFunction
// 按符号名调用，this 以 void* 传递 —— 不碰虚表分发。
// ============================================================================

#include <cstdint>
#include <memory>
#include <string>
#include <vector>

#include "Civ6SDK/Common/Guid.h"
#include "Civ6SDK/Common/Types.h"
#include "Civ6SDK/Core/GameCoreFunction.h"
#include "Civ6SDK/GameCore/Entities/Common.h"

namespace GameEffects {
namespace Objects {

// ===========================================================================
// GameEffects::Objects::ModifierObject
// ===========================================================================
class ModifierObject {
public:
    // 拥有的 modifier id 列表
    const std::vector<int>& GetOwnedModifiers() const {
        static Civ6SDK::GameCoreFunction<const std::vector<int>&(__fastcall*)(const void*)> f{
            "?GetOwnedModifiers@ModifierObject@Objects@GameEffects@@UEBAAEBV?$vector@HV?$allocator@H@std@@@std@@XZ", 0x84dea0 };
        return f(this);
    }
};

// ===========================================================================
// GameEffects::Objects::Improvement
// ===========================================================================
class Improvement {
public:
    // 改良设施类型
    GameCore::ImprovementTypes GetImprovement() const {
        static Civ6SDK::GameCoreFunction<GameCore::ImprovementTypes(__fastcall*)(const void*)> f{
            "?GetImprovement@Improvement@Objects@GameEffects@@UEBA?AW4ImprovementTypes@GameCore@@XZ", 0x9517b0 };
        return f(this);
    }

    // 所属玩家
    GameCore::PlayerTypes GetPlayerId() const {
        static Civ6SDK::GameCoreFunction<GameCore::PlayerTypes(__fastcall*)(const void*)> f{
            "?GetPlayerId@Improvement@Objects@GameEffects@@UEBA?BW4PlayerTypes@GameCore@@XZ", 0x07D9D0 };
        return f(this);
    }

    // 所属队伍
    GameCore::TeamTypes GetTeam() const {
        static Civ6SDK::GameCoreFunction<GameCore::TeamTypes(__fastcall*)(const void*)> f{
            "?GetTeam@Improvement@Objects@GameEffects@@UEBA?BW4TeamTypes@GameCore@@XZ", 0x956d40 };
        return f(this);
    }

    // 所在地块（quad 指针，内容可直接改）
    GameCore::Map::Plot::Instance* GetPlot() const {
        static Civ6SDK::GameCoreFunction<GameCore::Map::Plot::Instance*(__fastcall*)(const void*)> f{
            "?GetPlot@Improvement@Objects@GameEffects@@UEBAQEAVInstance@Plot@Map@GameCore@@XZ", 0x9546d0 };
        return f(this);
    }

    // 坐标（返回缓冲：rcx=this, rdx=out —— 引擎返回的 rax 就是 out）
    GameCore::PlotCoord GetPlotLocation() const {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(const void*, GameCore::PlotCoord*)> f{
            "?GetPlotLocation@Improvement@Objects@GameEffects@@UEBA?BUPlotCoord@GameCore@@XZ", 0x954aa0 };
        GameCore::PlotCoord out{};
        f(this, &out);
        return out;
    }

    // EditCity
    GameCore::City::Instance* EditCity() const {
        static Civ6SDK::GameCoreFunction<GameCore::City::Instance*(__fastcall*)(const void*)> f{
            "?EditCity@Improvement@Objects@GameEffects@@UEAAPEAVInstance@City@GameCore@@XZ", 0x950b30 };
        return f(this);
    }

    // EditPlayer
    GameCore::Player::Instance* EditPlayer() const {
        static Civ6SDK::GameCoreFunction<GameCore::Player::Instance*(__fastcall*)(const void*)> f{
            "?EditPlayer@Improvement@Objects@GameEffects@@UEAAPEAVInstance@Player@GameCore@@XZ", 0x954390 };
        return f(this);
    }

    // GetName
    std::string GetName() const {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(const void*, std::string*)> f{
            "?GetName@Improvement@Objects@GameEffects@@UEBA?AV?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@XZ", 0x953480 };
        std::string out{};
        f(this, &out);
        return out;
    }

    // GetTypeName
    std::string GetTypeName() const {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(const void*, std::string*)> f{
            "?GetTypeName@Improvement@Objects@GameEffects@@UEBA?AV?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@XZ", 0x95ae40 };
        std::string out{};
        f(this, &out);
        return out;
    }

    // ToString
    std::string ToString() const {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(const void*, std::string*)> f{
            "?ToString@Improvement@Objects@GameEffects@@UEBA?AV?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@XZ", 0x976d90 };
        std::string out{};
        f(this, &out);
        return out;
    }

    // 实体类型 GUID（与接口 GUID 不是一回事）
    Civ6SDK::Guid GetTypeId() const {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(const void*, Civ6SDK::Guid*)> f{
            "?GetTypeId@Improvement@Objects@GameEffects@@UEBA?AUguid_t@Types@@XZ", 0x957780 };
        Civ6SDK::Guid out{};
        f(this, &out);
        return out;
    }
};

// ===========================================================================
// GameEffects::Objects::City
// ===========================================================================
class City {
public:
    // GetCity
    const GameCore::City::Instance* GetCity() const {
        static Civ6SDK::GameCoreFunction<const GameCore::City::Instance*(__fastcall*)(const void*)> f{
            "?GetCity@City@Objects@GameEffects@@UEBAPEBVInstance@1GameCore@@XZ", 0x950a40 };
        return f(this);
    }

    // 所在地块（quad 指针，内容可直接改）
    GameCore::Map::Plot::Instance* GetPlot() const {
        static Civ6SDK::GameCoreFunction<GameCore::Map::Plot::Instance*(__fastcall*)(const void*)> f{
            "?GetPlot@City@Objects@GameEffects@@UEBAQEAVInstance@Plot@Map@GameCore@@XZ", 0x954590 };
        return f(this);
    }

    // 地块索引，无地块返回 -1
    int GetPlotIndex() const {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(const void*)> f{
            "?GetPlotIndex@City@Objects@GameEffects@@UEBA?BHXZ", 0x9547b0 };
        return f(this);
    }

    // 坐标（返回缓冲：rcx=this, rdx=out —— 引擎返回的 rax 就是 out）
    GameCore::PlotCoord GetPlotLocation() const {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(const void*, GameCore::PlotCoord*)> f{
            "?GetPlotLocation@City@Objects@GameEffects@@UEBA?BUPlotCoord@GameCore@@XZ", 0x954980 };
        GameCore::PlotCoord out{};
        f(this, &out);
        return out;
    }

    // 主对象（shared_ptr<IModifierObject>）
    std::shared_ptr<void> GetPrimaryObject() const {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(const void*, std::shared_ptr<void>*)> f{
            "?GetPrimaryObject@City@Objects@GameEffects@@UEAA?AV?$shared_ptr@VIModifierObject@GameEffects@@@std@@XZ", 0x954d70 };
        std::shared_ptr<void> out{};
        f(this, &out);
        return out;
    }

    // GetName
    std::string GetName() const {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(const void*, std::string*)> f{
            "?GetName@City@Objects@GameEffects@@UEBA?AV?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@XZ", 0x953060 };
        std::string out{};
        f(this, &out);
        return out;
    }

    // GetTypeName
    std::string GetTypeName() const {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(const void*, std::string*)> f{
            "?GetTypeName@City@Objects@GameEffects@@UEBA?AV?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@XZ", 0x95ac80 };
        std::string out{};
        f(this, &out);
        return out;
    }

    // ToString
    std::string ToString() const {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(const void*, std::string*)> f{
            "?ToString@City@Objects@GameEffects@@UEBA?AV?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@XZ", 0x976330 };
        std::string out{};
        f(this, &out);
        return out;
    }

    // 实体类型 GUID（与接口 GUID 不是一回事）
    Civ6SDK::Guid GetTypeId() const {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(const void*, Civ6SDK::Guid*)> f{
            "?GetTypeId@City@Objects@GameEffects@@UEBA?AUguid_t@Types@@XZ", 0x957710 };
        Civ6SDK::Guid out{};
        f(this, &out);
        return out;
    }
};

// ===========================================================================
// GameEffects::Objects::District
// ===========================================================================
class District {
public:
    // GetDistrict
    const GameCore::District::Instance* GetDistrict() const {
        static Civ6SDK::GameCoreFunction<const GameCore::District::Instance*(__fastcall*)(const void*)> f{
            "?GetDistrict@District@Objects@GameEffects@@UEBAPEBVInstance@1GameCore@@XZ", 0x950f20 };
        return f(this);
    }

    // GetCityComponentId
    GameCore::Player::ComponentID GetCityComponentId() const {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(const void*, GameCore::Player::ComponentID*)> f{
            "?GetCityComponentId@District@Objects@GameEffects@@UEBA?AVComponentID@Player@GameCore@@XZ", 0x950bb0 };
        GameCore::Player::ComponentID out{};
        f(this, &out);
        return out;
    }

    // GetDistrictComponentId
    GameCore::Player::ComponentID GetDistrictComponentId() const {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(const void*, GameCore::Player::ComponentID*)> f{
            "?GetDistrictComponentId@District@Objects@GameEffects@@UEBA?AVComponentID@Player@GameCore@@XZ", 0x9515b0 };
        GameCore::Player::ComponentID out{};
        f(this, &out);
        return out;
    }

    // EditCity
    GameCore::City::Instance* EditCity() const {
        static Civ6SDK::GameCoreFunction<GameCore::City::Instance*(__fastcall*)(const void*)> f{
            "?EditCity@District@Objects@GameEffects@@UEAAPEAVInstance@City@GameCore@@XZ", 0x94dcc0 };
        return f(this);
    }

    // 所在地块（quad 指针，内容可直接改）
    GameCore::Map::Plot::Instance* GetPlot() const {
        static Civ6SDK::GameCoreFunction<GameCore::Map::Plot::Instance*(__fastcall*)(const void*)> f{
            "?GetPlot@District@Objects@GameEffects@@UEBAQEAVInstance@Plot@Map@GameCore@@XZ", 0x954630 };
        return f(this);
    }

    // 地块索引，无地块返回 -1
    int GetPlotIndex() const {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(const void*)> f{
            "?GetPlotIndex@District@Objects@GameEffects@@UEBA?BHXZ", 0x954840 };
        return f(this);
    }

    // 坐标（返回缓冲：rcx=this, rdx=out —— 引擎返回的 rax 就是 out）
    GameCore::PlotCoord GetPlotLocation() const {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(const void*, GameCore::PlotCoord*)> f{
            "?GetPlotLocation@District@Objects@GameEffects@@UEBA?BUPlotCoord@GameCore@@XZ", 0x9549f0 };
        GameCore::PlotCoord out{};
        f(this, &out);
        return out;
    }

    // 主对象（shared_ptr<IModifierObject>）
    std::shared_ptr<void> GetPrimaryObject() const {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(const void*, std::shared_ptr<void>*)> f{
            "?GetPrimaryObject@District@Objects@GameEffects@@UEAA?AV?$shared_ptr@VIModifierObject@GameEffects@@@std@@XZ", 0x954df0 };
        std::shared_ptr<void> out{};
        f(this, &out);
        return out;
    }

    // GetName
    std::string GetName() const {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(const void*, std::string*)> f{
            "?GetName@District@Objects@GameEffects@@UEBA?AV?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@XZ", 0x9531a0 };
        std::string out{};
        f(this, &out);
        return out;
    }

    // GetTypeName
    std::string GetTypeName() const {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(const void*, std::string*)> f{
            "?GetTypeName@District@Objects@GameEffects@@UEBA?AV?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@XZ", 0x95ad40 };
        std::string out{};
        f(this, &out);
        return out;
    }

    // ToString
    std::string ToString() const {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(const void*, std::string*)> f{
            "?ToString@District@Objects@GameEffects@@UEBA?AV?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@XZ", 0x9766c0 };
        std::string out{};
        f(this, &out);
        return out;
    }

    // 实体类型 GUID（与接口 GUID 不是一回事）
    Civ6SDK::Guid GetTypeId() const {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(const void*, Civ6SDK::Guid*)> f{
            "?GetTypeId@District@Objects@GameEffects@@UEBA?AUguid_t@Types@@XZ", 0x957740 };
        Civ6SDK::Guid out{};
        f(this, &out);
        return out;
    }
};

// ===========================================================================
// GameEffects::Objects::Unit
// ===========================================================================
class Unit {
public:
    // GetUnit
    const GameCore::Unit::Instance* GetUnit() const {
        static Civ6SDK::GameCoreFunction<const GameCore::Unit::Instance*(__fastcall*)(const void*)> f{
            "?GetUnit@Unit@Objects@GameEffects@@UEBAPEBVInstance@1GameCore@@XZ", 0x95b200 };
        return f(this);
    }

    // GetUnitComponentId
    GameCore::Player::ComponentID GetUnitComponentId() const {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(const void*, GameCore::Player::ComponentID*)> f{
            "?GetUnitComponentId@Unit@Objects@GameEffects@@UEBA?AVComponentID@Player@GameCore@@XZ", 0x950b90 };
        GameCore::Player::ComponentID out{};
        f(this, &out);
        return out;
    }

    // 所属玩家
    GameCore::PlayerTypes GetPlayerId() const {
        static Civ6SDK::GameCoreFunction<GameCore::PlayerTypes(__fastcall*)(const void*)> f{
            "?GetPlayerId@Unit@Objects@GameEffects@@UEBA?BW4PlayerTypes@GameCore@@XZ", 0x954450 };
        return f(this);
    }

    // 所属队伍
    GameCore::TeamTypes GetTeam() const {
        static Civ6SDK::GameCoreFunction<GameCore::TeamTypes(__fastcall*)(const void*)> f{
            "?GetTeam@Unit@Objects@GameEffects@@UEBA?BW4TeamTypes@GameCore@@XZ", 0x956cf0 };
        return f(this);
    }

    // EditPlayer
    GameCore::Player::Instance* EditPlayer() const {
        static Civ6SDK::GameCoreFunction<GameCore::Player::Instance*(__fastcall*)(const void*)> f{
            "?EditPlayer@Unit@Objects@GameEffects@@UEAAPEAVInstance@Player@GameCore@@XZ", 0x954350 };
        return f(this);
    }

    // 所在地块（quad 指针，内容可直接改）
    GameCore::Map::Plot::Instance* GetPlot() const {
        static Civ6SDK::GameCoreFunction<GameCore::Map::Plot::Instance*(__fastcall*)(const void*)> f{
            "?GetPlot@Unit@Objects@GameEffects@@UEBAQEAVInstance@Plot@Map@GameCore@@XZ", 0x954710 };
        return f(this);
    }

    // 地块索引，无地块返回 -1
    int GetPlotIndex() const {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(const void*)> f{
            "?GetPlotIndex@Unit@Objects@GameEffects@@UEBA?BHXZ", 0x9548f0 };
        return f(this);
    }

    // 坐标（返回缓冲：rcx=this, rdx=out —— 引擎返回的 rax 就是 out）
    GameCore::PlotCoord GetPlotLocation() const {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(const void*, GameCore::PlotCoord*)> f{
            "?GetPlotLocation@Unit@Objects@GameEffects@@UEBA?BUPlotCoord@GameCore@@XZ", 0x954bb0 };
        GameCore::PlotCoord out{};
        f(this, &out);
        return out;
    }

    // 主对象（shared_ptr<IModifierObject>）
    std::shared_ptr<void> GetPrimaryObject() const {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(const void*, std::shared_ptr<void>*)> f{
            "?GetPrimaryObject@Unit@Objects@GameEffects@@UEAA?AV?$shared_ptr@VIModifierObject@GameEffects@@@std@@XZ", 0x954f00 };
        std::shared_ptr<void> out{};
        f(this, &out);
        return out;
    }

    // GetName
    std::string GetName() const {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(const void*, std::string*)> f{
            "?GetName@Unit@Objects@GameEffects@@UEBA?AV?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@XZ", 0x953d40 };
        std::string out{};
        f(this, &out);
        return out;
    }

    // GetTypeName
    std::string GetTypeName() const {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(const void*, std::string*)> f{
            "?GetTypeName@Unit@Objects@GameEffects@@UEBA?AV?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@XZ", 0x95b000 };
        std::string out{};
        f(this, &out);
        return out;
    }

    // ToString
    std::string ToString() const {
        static Civ6SDK::GameCoreFunction<std::string(__fastcall*)(const void*)> f{
            "?ToString@Unit@Objects@GameEffects@@UEBA?AV?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@XZ", 0x977620 };
        return f(this);
    }

    // 实体类型 GUID（与接口 GUID 不是一回事）
    Civ6SDK::Guid GetTypeId() const {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(const void*, Civ6SDK::Guid*)> f{
            "?GetTypeId@Unit@Objects@GameEffects@@UEBA?AUguid_t@Types@@XZ", 0x9577f0 };
        Civ6SDK::Guid out{};
        f(this, &out);
        return out;
    }
};

// ===========================================================================
// GameEffects::Objects::Player
// ===========================================================================
class Player {
public:
    // EditPlayer
    GameCore::Player::Instance* EditPlayer() const {
        static Civ6SDK::GameCoreFunction<GameCore::Player::Instance*(__fastcall*)(const void*)> f{
            "?EditPlayer@Player@Objects@GameEffects@@UEAAPEAVInstance@1GameCore@@XZ", 0x94df20 };
        return f(this);
    }

    // 所属队伍
    GameCore::TeamTypes GetTeam() const {
        static Civ6SDK::GameCoreFunction<GameCore::TeamTypes(__fastcall*)(const void*)> f{
            "?GetTeam@Player@Objects@GameEffects@@UEBA?BW4TeamTypes@GameCore@@XZ", 0x956d90 };
        return f(this);
    }

    // 主对象（shared_ptr<IModifierObject>）
    std::shared_ptr<void> GetPrimaryObject() const {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(const void*, std::shared_ptr<void>*)> f{
            "?GetPrimaryObject@Player@Objects@GameEffects@@UEAA?AV?$shared_ptr@VIModifierObject@GameEffects@@@std@@XZ", 0x954ed0 };
        std::shared_ptr<void> out{};
        f(this, &out);
        return out;
    }

    // GetName
    std::string GetName() const {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(const void*, std::string*)> f{
            "?GetName@Player@Objects@GameEffects@@UEBA?AV?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@XZ", 0x953520 };
        std::string out{};
        f(this, &out);
        return out;
    }

    // GetTypeName
    std::string GetTypeName() const {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(const void*, std::string*)> f{
            "?GetTypeName@Player@Objects@GameEffects@@UEBA?AV?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@XZ", 0x95ae80 };
        std::string out{};
        f(this, &out);
        return out;
    }

    // ToString
    std::string ToString() const {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(const void*, std::string*)> f{
            "?ToString@Player@Objects@GameEffects@@UEBA?AV?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@XZ", 0x976ee0 };
        std::string out{};
        f(this, &out);
        return out;
    }

    // 实体类型 GUID（与接口 GUID 不是一回事）
    Civ6SDK::Guid GetTypeId() const {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(const void*, Civ6SDK::Guid*)> f{
            "?GetTypeId@Player@Objects@GameEffects@@UEBA?AUguid_t@Types@@XZ", 0x957790 };
        Civ6SDK::Guid out{};
        f(this, &out);
        return out;
    }
};

// ===========================================================================
// GameEffects::Objects::Team
// ===========================================================================
class Team {
public:
    // GetPlayer
    const GameCore::Player::Instance* GetPlayer() const {
        static Civ6SDK::GameCoreFunction<const GameCore::Player::Instance*(__fastcall*)(const void*)> f{
            "?GetPlayer@Team@Objects@GameEffects@@UEBAPEBVInstance@Player@GameCore@@XZ", 0x94df60 };
        return f(this);
    }

    // 所属玩家
    GameCore::PlayerTypes GetPlayerId() const {
        static Civ6SDK::GameCoreFunction<GameCore::PlayerTypes(__fastcall*)(const void*)> f{
            "?GetPlayerId@Team@Objects@GameEffects@@UEBA?BW4PlayerTypes@GameCore@@XZ", 0x9544a0 };
        return f(this);
    }

    // GetName
    std::string GetName() const {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(const void*, std::string*)> f{
            "?GetName@Team@Objects@GameEffects@@UEBA?AV?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@XZ", 0x953960 };
        std::string out{};
        f(this, &out);
        return out;
    }

    // GetTypeName
    std::string GetTypeName() const {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(const void*, std::string*)> f{
            "?GetTypeName@Team@Objects@GameEffects@@UEBA?AV?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@XZ", 0x95af80 };
        std::string out{};
        f(this, &out);
        return out;
    }

    // ToString
    std::string ToString() const {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(const void*, std::string*)> f{
            "?ToString@Team@Objects@GameEffects@@UEBA?AV?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@XZ", 0x977370 };
        std::string out{};
        f(this, &out);
        return out;
    }

    // 实体类型 GUID（与接口 GUID 不是一回事）
    Civ6SDK::Guid GetTypeId() const {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(const void*, Civ6SDK::Guid*)> f{
            "?GetTypeId@Team@Objects@GameEffects@@UEBA?AUguid_t@Types@@XZ", 0x9577d0 };
        Civ6SDK::Guid out{};
        f(this, &out);
        return out;
    }
};

// ===========================================================================
// GameEffects::Objects::PlotYields
// ===========================================================================
class PlotYields {
public:
    // 所属玩家
    GameCore::PlayerTypes GetPlayerId() const {
        static Civ6SDK::GameCoreFunction<GameCore::PlayerTypes(__fastcall*)(const void*)> f{
            "?GetPlayerId@PlotYields@Objects@GameEffects@@UEBA?BW4PlayerTypes@GameCore@@XZ", 0x954460 };
        return f(this);
    }

    // 所属队伍
    GameCore::TeamTypes GetTeam() const {
        static Civ6SDK::GameCoreFunction<GameCore::TeamTypes(__fastcall*)(const void*)> f{
            "?GetTeam@PlotYields@Objects@GameEffects@@UEBA?BW4TeamTypes@GameCore@@XZ", 0x956dc0 };
        return f(this);
    }

    // GetCityComponentId
    GameCore::Player::ComponentID GetCityComponentId() const {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(const void*, GameCore::Player::ComponentID*)> f{
            "?GetCityComponentId@PlotYields@Objects@GameEffects@@UEBA?AVComponentID@Player@GameCore@@XZ", 0x950d40 };
        GameCore::Player::ComponentID out{};
        f(this, &out);
        return out;
    }

    // EditCity
    GameCore::City::Instance* EditCity() const {
        static Civ6SDK::GameCoreFunction<GameCore::City::Instance*(__fastcall*)(const void*)> f{
            "?EditCity@PlotYields@Objects@GameEffects@@UEAAPEAVInstance@City@GameCore@@XZ", 0x94ddf0 };
        return f(this);
    }

    // EditPlayer
    GameCore::Player::Instance* EditPlayer() const {
        static Civ6SDK::GameCoreFunction<GameCore::Player::Instance*(__fastcall*)(const void*)> f{
            "?EditPlayer@PlotYields@Objects@GameEffects@@UEAAPEAVInstance@Player@GameCore@@XZ", 0x9543d0 };
        return f(this);
    }

    // 地块索引，无地块返回 -1
    int GetPlotIndex() const {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(const void*)> f{
            "?GetPlotIndex@PlotYields@Objects@GameEffects@@UEBA?BHXZ", 0x9548b0 };
        return f(this);
    }

    // 坐标（返回缓冲：rcx=this, rdx=out —— 引擎返回的 rax 就是 out）
    GameCore::PlotCoord GetPlotLocation() const {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(const void*, GameCore::PlotCoord*)> f{
            "?GetPlotLocation@PlotYields@Objects@GameEffects@@UEBA?BUPlotCoord@GameCore@@XZ", 0x954b10 };
        GameCore::PlotCoord out{};
        f(this, &out);
        return out;
    }

    // GetName
    std::string GetName() const {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(const void*, std::string*)> f{
            "?GetName@PlotYields@Objects@GameEffects@@UEBA?AV?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@XZ", 0x953590 };
        std::string out{};
        f(this, &out);
        return out;
    }

    // GetTypeName
    std::string GetTypeName() const {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(const void*, std::string*)> f{
            "?GetTypeName@PlotYields@Objects@GameEffects@@UEBA?AV?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@XZ", 0x95aec0 };
        std::string out{};
        f(this, &out);
        return out;
    }

    // ToString
    std::string ToString() const {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(const void*, std::string*)> f{
            "?ToString@PlotYields@Objects@GameEffects@@UEBA?AV?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@XZ", 0x976ff0 };
        std::string out{};
        f(this, &out);
        return out;
    }

    // 实体类型 GUID（与接口 GUID 不是一回事）
    Civ6SDK::Guid GetTypeId() const {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(const void*, Civ6SDK::Guid*)> f{
            "?GetTypeId@PlotYields@Objects@GameEffects@@UEBA?AUguid_t@Types@@XZ", 0x9577a0 };
        Civ6SDK::Guid out{};
        f(this, &out);
        return out;
    }
};

// ===========================================================================
// GameEffects::Objects::Governor
// ===========================================================================
class Governor {
public:
    // 总督类型
    GameCore::GovernorTypes GetGovernorType() const {
        static Civ6SDK::GameCoreFunction<GameCore::GovernorTypes(__fastcall*)(const void*)> f{
            "?GetGovernorType@Governor@Objects@GameEffects@@UEBA?AW4GovernorTypes@GameCore@@XZ", 0x9515f0 };
        return f(this);
    }

    // 所属玩家
    GameCore::PlayerTypes GetPlayerId() const {
        static Civ6SDK::GameCoreFunction<GameCore::PlayerTypes(__fastcall*)(const void*)> f{
            "?GetPlayerId@Governor@Objects@GameEffects@@UEBA?BW4PlayerTypes@GameCore@@XZ", 0x954530 };
        return f(this);
    }

    // 所属队伍
    GameCore::TeamTypes GetTeam() const {
        static Civ6SDK::GameCoreFunction<GameCore::TeamTypes(__fastcall*)(const void*)> f{
            "?GetTeam@Governor@Objects@GameEffects@@UEBA?BW4TeamTypes@GameCore@@XZ", 0x956ca0 };
        return f(this);
    }

    // GetCity
    const GameCore::City::Instance* GetCity() const {
        static Civ6SDK::GameCoreFunction<const GameCore::City::Instance*(__fastcall*)(const void*)> f{
            "?GetCity@Governor@Objects@GameEffects@@UEBAPEBVInstance@City@GameCore@@XZ", 0x94dd30 };
        return f(this);
    }

    // GetCityComponentId
    GameCore::Player::ComponentID GetCityComponentId() const {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(const void*, GameCore::Player::ComponentID*)> f{
            "?GetCityComponentId@Governor@Objects@GameEffects@@UEBA?AVComponentID@Player@GameCore@@XZ", 0x950cd0 };
        GameCore::Player::ComponentID out{};
        f(this, &out);
        return out;
    }

    // 总督实体（Governor::Instance 未在 SDK 建模，按 void* 返回）
    void* EditGovernor() const {
        static Civ6SDK::GameCoreFunction<void*(__fastcall*)(const void*)> f{
            "?EditGovernor@Governor@Objects@GameEffects@@UEAAPEAVInstance@1GameCore@@XZ", 0x94de70 };
        return f(this);
    }

    // EditPlayer
    GameCore::Player::Instance* EditPlayer() const {
        static Civ6SDK::GameCoreFunction<GameCore::Player::Instance*(__fastcall*)(const void*)> f{
            "?EditPlayer@Governor@Objects@GameEffects@@UEAAPEAVInstance@Player@GameCore@@XZ", 0x94dee0 };
        return f(this);
    }

    // 所在地块（quad 指针，内容可直接改）
    GameCore::Map::Plot::Instance* GetPlot() const {
        static Civ6SDK::GameCoreFunction<GameCore::Map::Plot::Instance*(__fastcall*)(const void*)> f{
            "?GetPlot@Governor@Objects@GameEffects@@UEBAQEAVInstance@Plot@Map@GameCore@@XZ", 0x9546a0 };
        return f(this);
    }

    // 地块索引，无地块返回 -1
    int GetPlotIndex() const {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(const void*)> f{
            "?GetPlotIndex@Governor@Objects@GameEffects@@UEBA?BHXZ", 0x954870 };
        return f(this);
    }

    // 坐标（返回缓冲：rcx=this, rdx=out —— 引擎返回的 rax 就是 out）
    GameCore::PlotCoord GetPlotLocation() const {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(const void*, GameCore::PlotCoord*)> f{
            "?GetPlotLocation@Governor@Objects@GameEffects@@UEBA?BUPlotCoord@GameCore@@XZ", 0x954a40 };
        GameCore::PlotCoord out{};
        f(this, &out);
        return out;
    }

    // GetName
    std::string GetName() const {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(const void*, std::string*)> f{
            "?GetName@Governor@Objects@GameEffects@@UEBA?AV?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@XZ", 0x953410 };
        std::string out{};
        f(this, &out);
        return out;
    }

    // GetTypeName
    std::string GetTypeName() const {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(const void*, std::string*)> f{
            "?GetTypeName@Governor@Objects@GameEffects@@UEBA?AV?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@XZ", 0x95ae00 };
        std::string out{};
        f(this, &out);
        return out;
    }

    // ToString
    std::string ToString() const {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(const void*, std::string*)> f{
            "?ToString@Governor@Objects@GameEffects@@UEBA?AV?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@XZ", 0x976ba0 };
        std::string out{};
        f(this, &out);
        return out;
    }

    // 实体类型 GUID（与接口 GUID 不是一回事）
    Civ6SDK::Guid GetTypeId() const {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(const void*, Civ6SDK::Guid*)> f{
            "?GetTypeId@Governor@Objects@GameEffects@@UEBA?AUguid_t@Types@@XZ", 0x957770 };
        Civ6SDK::Guid out{};
        f(this, &out);
        return out;
    }
};

// ===========================================================================
// GameEffects::Objects::Belief
// ===========================================================================
class Belief {
public:
    // GetName
    std::string GetName() const {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(const void*, std::string*)> f{
            "?GetName@Belief@Objects@GameEffects@@UEBA?AV?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@XZ", 0x952fc0 };
        std::string out{};
        f(this, &out);
        return out;
    }

    // GetTypeName
    std::string GetTypeName() const {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(const void*, std::string*)> f{
            "?GetTypeName@Belief@Objects@GameEffects@@UEBA?AV?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@XZ", 0x95ac40 };
        std::string out{};
        f(this, &out);
        return out;
    }

    // ToString
    std::string ToString() const {
        static Civ6SDK::GameCoreFunction<std::string(__fastcall*)(const void*)> f{
            "?ToString@Belief@Objects@GameEffects@@UEBA?AV?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@XZ", 0x9761d0 };
        return f(this);
    }

    // 实体类型 GUID（与接口 GUID 不是一回事）
    Civ6SDK::Guid GetTypeId() const {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(const void*, Civ6SDK::Guid*)> f{
            "?GetTypeId@Belief@Objects@GameEffects@@UEBA?AUguid_t@Types@@XZ", 0x957700 };
        Civ6SDK::Guid out{};
        f(this, &out);
        return out;
    }
};

// ===========================================================================
// GameEffects::Objects::Alliance
// ===========================================================================
class Alliance {
public:
    // GetName
    std::string GetName() const {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(const void*, std::string*)> f{
            "?GetName@Alliance@Objects@GameEffects@@UEBA?AV?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@XZ", 0x952d00 };
        std::string out{};
        f(this, &out);
        return out;
    }

    // GetTypeName
    std::string GetTypeName() const {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(const void*, std::string*)> f{
            "?GetTypeName@Alliance@Objects@GameEffects@@UEBA?AV?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@XZ", 0x95abc0 };
        std::string out{};
        f(this, &out);
        return out;
    }

    // ToString
    std::string ToString() const {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(const void*, std::string*)> f{
            "?ToString@Alliance@Objects@GameEffects@@UEBA?AV?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@XZ", 0x975f30 };
        std::string out{};
        f(this, &out);
        return out;
    }

    // 实体类型 GUID（与接口 GUID 不是一回事）
    Civ6SDK::Guid GetTypeId() const {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(const void*, Civ6SDK::Guid*)> f{
            "?GetTypeId@Alliance@Objects@GameEffects@@UEBA?AUguid_t@Types@@XZ", 0x9576e0 };
        Civ6SDK::Guid out{};
        f(this, &out);
        return out;
    }
};

// ===========================================================================
// GameEffects::Objects::Congress
// ===========================================================================
class Congress {
public:
    // GetName
    std::string GetName() const {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(const void*, std::string*)> f{
            "?GetName@Congress@Objects@GameEffects@@UEBA?AV?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@XZ", 0x953160 };
        std::string out{};
        f(this, &out);
        return out;
    }

    // GetTypeName
    std::string GetTypeName() const {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(const void*, std::string*)> f{
            "?GetTypeName@Congress@Objects@GameEffects@@UEBA?AV?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@XZ", 0x95ad00 };
        std::string out{};
        f(this, &out);
        return out;
    }

    // ToString
    std::string ToString() const {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(const void*, std::string*)> f{
            "?ToString@Congress@Objects@GameEffects@@UEBA?AV?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@XZ", 0x9765d0 };
        std::string out{};
        f(this, &out);
        return out;
    }

    // 实体类型 GUID（与接口 GUID 不是一回事）
    Civ6SDK::Guid GetTypeId() const {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(const void*, Civ6SDK::Guid*)> f{
            "?GetTypeId@Congress@Objects@GameEffects@@UEBA?AUguid_t@Types@@XZ", 0x957730 };
        Civ6SDK::Guid out{};
        f(this, &out);
        return out;
    }
};

// ===========================================================================
// GameEffects::Objects::Game
// ===========================================================================
class Game {
public:
    // 主对象（shared_ptr<IModifierObject>）
    std::shared_ptr<void> GetPrimaryObject() const {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(const void*, std::shared_ptr<void>*)> f{
            "?GetPrimaryObject@Game@Objects@GameEffects@@UEAA?AV?$shared_ptr@VIModifierObject@GameEffects@@@std@@XZ", 0x954e80 };
        std::shared_ptr<void> out{};
        f(this, &out);
        return out;
    }

    // GetTypeName
    std::string GetTypeName() const {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(const void*, std::string*)> f{
            "?GetTypeName@Game@Objects@GameEffects@@UEBA?AV?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@XZ", 0x95adc0 };
        std::string out{};
        f(this, &out);
        return out;
    }

    // ToString
    std::string ToString() const {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(const void*, std::string*)> f{
            "?ToString@Game@Objects@GameEffects@@UEBA?AV?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@XZ", 0x9533d0 };
        std::string out{};
        f(this, &out);
        return out;
    }

    // 实体类型 GUID（与接口 GUID 不是一回事）
    Civ6SDK::Guid GetTypeId() const {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(const void*, Civ6SDK::Guid*)> f{
            "?GetTypeId@Game@Objects@GameEffects@@UEBA?AUguid_t@Types@@XZ", 0x957760 };
        Civ6SDK::Guid out{};
        f(this, &out);
        return out;
    }
};

// ===========================================================================
// GameEffects::Objects::Emergency
// ===========================================================================
class Emergency {
public:
    // GetCity
    const GameCore::City::Instance* GetCity() const {
        static Civ6SDK::GameCoreFunction<const GameCore::City::Instance*(__fastcall*)(const void*)> f{
            "?GetCity@Emergency@Objects@GameEffects@@UEBAPEBVInstance@City@GameCore@@XZ", 0x950aa0 };
        return f(this);
    }

    // GetCityComponentId
    GameCore::Player::ComponentID GetCityComponentId() const {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(const void*, GameCore::Player::ComponentID*)> f{
            "?GetCityComponentId@Emergency@Objects@GameEffects@@UEBA?AVComponentID@Player@GameCore@@XZ", 0x950c70 };
        GameCore::Player::ComponentID out{};
        f(this, &out);
        return out;
    }

    // EditPlayer
    GameCore::Player::Instance* EditPlayer() const {
        static Civ6SDK::GameCoreFunction<GameCore::Player::Instance*(__fastcall*)(const void*)> f{
            "?EditPlayer@Emergency@Objects@GameEffects@@UEAAPEAVInstance@Player@GameCore@@XZ", 0x954310 };
        return f(this);
    }

    // GetName
    std::string GetName() const {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(const void*, std::string*)> f{
            "?GetName@Emergency@Objects@GameEffects@@UEBA?AV?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@XZ", 0x953260 };
        std::string out{};
        f(this, &out);
        return out;
    }

    // GetTypeName
    std::string GetTypeName() const {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(const void*, std::string*)> f{
            "?GetTypeName@Emergency@Objects@GameEffects@@UEBA?AV?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@XZ", 0x95ad80 };
        std::string out{};
        f(this, &out);
        return out;
    }

    // ToString
    std::string ToString() const {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(const void*, std::string*)> f{
            "?ToString@Emergency@Objects@GameEffects@@UEBA?AV?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@XZ", 0x976a70 };
        std::string out{};
        f(this, &out);
        return out;
    }

    // 实体类型 GUID（与接口 GUID 不是一回事）
    Civ6SDK::Guid GetTypeId() const {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(const void*, Civ6SDK::Guid*)> f{
            "?GetTypeId@Emergency@Objects@GameEffects@@UEBA?AUguid_t@Types@@XZ", 0x957750 };
        Civ6SDK::Guid out{};
        f(this, &out);
        return out;
    }
};

// ===========================================================================
// GameEffects::Objects::CombatResults
// ===========================================================================
class CombatResults {
public:
    // 所在地块（quad 指针，内容可直接改）
    GameCore::Map::Plot::Instance* GetPlot() const {
        static Civ6SDK::GameCoreFunction<GameCore::Map::Plot::Instance*(__fastcall*)(const void*)> f{
            "?GetPlot@CombatResults@Objects@GameEffects@@UEBAQEAVInstance@Plot@Map@GameCore@@XZ", 0x954600 };
        return f(this);
    }

    // 地块索引，无地块返回 -1
    int GetPlotIndex() const {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(const void*)> f{
            "?GetPlotIndex@CombatResults@Objects@GameEffects@@UEBA?BHXZ", 0x9547e0 };
        return f(this);
    }

    // 坐标（返回缓冲：rcx=this, rdx=out —— 引擎返回的 rax 就是 out）
    GameCore::PlotCoord GetPlotLocation() const {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(const void*, GameCore::PlotCoord*)> f{
            "?GetPlotLocation@CombatResults@Objects@GameEffects@@UEBA?BUPlotCoord@GameCore@@XZ", 0x9549d0 };
        GameCore::PlotCoord out{};
        f(this, &out);
        return out;
    }

    // GetName
    std::string GetName() const {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(const void*, std::string*)> f{
            "?GetName@CombatResults@Objects@GameEffects@@UEBA?AV?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@XZ", 0x953120 };
        std::string out{};
        f(this, &out);
        return out;
    }

    // GetTypeName
    std::string GetTypeName() const {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(const void*, std::string*)> f{
            "?GetTypeName@CombatResults@Objects@GameEffects@@UEBA?AV?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@XZ", 0x95acc0 };
        std::string out{};
        f(this, &out);
        return out;
    }

    // ToString
    std::string ToString() const {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(const void*, std::string*)> f{
            "?ToString@CombatResults@Objects@GameEffects@@UEBA?AV?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@XZ", 0x9764e0 };
        std::string out{};
        f(this, &out);
        return out;
    }

    // 实体类型 GUID（与接口 GUID 不是一回事）
    Civ6SDK::Guid GetTypeId() const {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(const void*, Civ6SDK::Guid*)> f{
            "?GetTypeId@CombatResults@Objects@GameEffects@@UEBA?AUguid_t@Types@@XZ", 0x957720 };
        Civ6SDK::Guid out{};
        f(this, &out);
        return out;
    }
};

// ===========================================================================
// GameEffects::Objects::UnitDeath
// ===========================================================================
class UnitDeath {
public:
    // 所在地块（quad 指针，内容可直接改）
    GameCore::Map::Plot::Instance* GetPlot() const {
        static Civ6SDK::GameCoreFunction<GameCore::Map::Plot::Instance*(__fastcall*)(const void*)> f{
            "?GetPlot@UnitDeath@Objects@GameEffects@@UEBAQEAVInstance@Plot@Map@GameCore@@XZ", 0x954740 };
        return f(this);
    }

    // 地块索引，无地块返回 -1
    int GetPlotIndex() const {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(const void*)> f{
            "?GetPlotIndex@UnitDeath@Objects@GameEffects@@UEBA?BHXZ", 0x954930 };
        return f(this);
    }

    // 坐标（返回缓冲：rcx=this, rdx=out —— 引擎返回的 rax 就是 out）
    GameCore::PlotCoord GetPlotLocation() const {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(const void*, GameCore::PlotCoord*)> f{
            "?GetPlotLocation@UnitDeath@Objects@GameEffects@@UEBA?BUPlotCoord@GameCore@@XZ", 0x954c10 };
        GameCore::PlotCoord out{};
        f(this, &out);
        return out;
    }

    // 按 seed 取随机值：删除。该模板实例被 ICF 合并出符号库，旧 RVA 0x954F80 也没匹配上，
    // 无可靠定位手段（其 AOB 在新库命中处不是函数起点）。需要随机值时走调用方自己的逻辑。

    // GetName
    std::string GetName() const {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(const void*, std::string*)> f{
            "?GetName@UnitDeath@Objects@GameEffects@@UEBA?AV?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@XZ", 0x953db0 };
        std::string out{};
        f(this, &out);
        return out;
    }

    // GetTypeName
    std::string GetTypeName() const {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(const void*, std::string*)> f{
            "?GetTypeName@UnitDeath@Objects@GameEffects@@UEBA?AV?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@XZ", 0x95b040 };
        std::string out{};
        f(this, &out);
        return out;
    }

    // ToString
    std::string ToString() const {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(const void*, std::string*)> f{
            "?ToString@UnitDeath@Objects@GameEffects@@UEBA?AV?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@XZ", 0x977800 };
        std::string out{};
        f(this, &out);
        return out;
    }

    // 实体类型 GUID（与接口 GUID 不是一回事）
    Civ6SDK::Guid GetTypeId() const {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(const void*, Civ6SDK::Guid*)> f{
            "?GetTypeId@UnitDeath@Objects@GameEffects@@UEBA?AUguid_t@Types@@XZ", 0x957800 };
        Civ6SDK::Guid out{};
        f(this, &out);
        return out;
    }
};

// ===========================================================================
// GameEffects::Objects::ArtifactExtraction
// ===========================================================================
class ArtifactExtraction {
public:
    // 所在地块（quad 指针，内容可直接改）
    GameCore::Map::Plot::Instance* GetPlot() const {
        static Civ6SDK::GameCoreFunction<GameCore::Map::Plot::Instance*(__fastcall*)(const void*)> f{
            "?GetPlot@ArtifactExtraction@Objects@GameEffects@@UEBAQEAVInstance@Plot@Map@GameCore@@XZ", 0x954560 };
        return f(this);
    }

    // 地块索引，无地块返回 -1
    int GetPlotIndex() const {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(const void*)> f{
            "?GetPlotIndex@ArtifactExtraction@Objects@GameEffects@@UEBA?BHXZ", 0x954770 };
        return f(this);
    }

    // 坐标（返回缓冲：rcx=this, rdx=out —— 引擎返回的 rax 就是 out）
    GameCore::PlotCoord GetPlotLocation() const {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(const void*, GameCore::PlotCoord*)> f{
            "?GetPlotLocation@ArtifactExtraction@Objects@GameEffects@@UEBA?BUPlotCoord@GameCore@@XZ", 0x954970 };
        GameCore::PlotCoord out{};
        f(this, &out);
        return out;
    }

    // GetName
    std::string GetName() const {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(const void*, std::string*)> f{
            "?GetName@ArtifactExtraction@Objects@GameEffects@@UEBA?AV?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@XZ", 0x952f80 };
        std::string out{};
        f(this, &out);
        return out;
    }

    // GetTypeName
    std::string GetTypeName() const {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(const void*, std::string*)> f{
            "?GetTypeName@ArtifactExtraction@Objects@GameEffects@@UEBA?AV?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@XZ", 0x95ac00 };
        std::string out{};
        f(this, &out);
        return out;
    }

    // ToString
    std::string ToString() const {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(const void*, std::string*)> f{
            "?ToString@ArtifactExtraction@Objects@GameEffects@@UEBA?AV?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@XZ", 0x976060 };
        std::string out{};
        f(this, &out);
        return out;
    }

    // 实体类型 GUID（与接口 GUID 不是一回事）
    Civ6SDK::Guid GetTypeId() const {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(const void*, Civ6SDK::Guid*)> f{
            "?GetTypeId@ArtifactExtraction@Objects@GameEffects@@UEBA?AUguid_t@Types@@XZ", 0x9576f0 };
        Civ6SDK::Guid out{};
        f(this, &out);
        return out;
    }
};

// ===========================================================================
// GameEffects::Objects::PotentialTradeRoute
// ===========================================================================
class PotentialTradeRoute {
public:
    // 所属玩家
    GameCore::PlayerTypes GetPlayerId() const {
        static Civ6SDK::GameCoreFunction<GameCore::PlayerTypes(__fastcall*)(const void*)> f{
            "?GetPlayerId@PotentialTradeRoute@Objects@GameEffects@@UEBA?BW4PlayerTypes@GameCore@@XZ", 0x954520 };
        return f(this);
    }

    // EditPlayer
    GameCore::Player::Instance* EditPlayer() const {
        static Civ6SDK::GameCoreFunction<GameCore::Player::Instance*(__fastcall*)(const void*)> f{
            "?EditPlayer@PotentialTradeRoute@Objects@GameEffects@@UEAAPEAVInstance@Player@GameCore@@XZ", 0x954440 };
        return f(this);
    }

    // GetName
    std::string GetName() const {
        static Civ6SDK::GameCoreFunction<std::string(__fastcall*)(const void*)> f{
            "?GetName@PotentialTradeRoute@Objects@GameEffects@@UEBA?AV?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@XZ", 0x9535d0 };
        return f(this);
    }

    // GetTypeName
    std::string GetTypeName() const {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(const void*, std::string*)> f{
            "?GetTypeName@PotentialTradeRoute@Objects@GameEffects@@UEBA?AV?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@XZ", 0x95af00 };
        std::string out{};
        f(this, &out);
        return out;
    }

    // ToString
    std::string ToString() const {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(const void*, std::string*)> f{
            "?ToString@PotentialTradeRoute@Objects@GameEffects@@UEBA?AV?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@XZ", 0x9770e0 };
        std::string out{};
        f(this, &out);
        return out;
    }

    // 实体类型 GUID（与接口 GUID 不是一回事）
    Civ6SDK::Guid GetTypeId() const {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(const void*, Civ6SDK::Guid*)> f{
            "?GetTypeId@PotentialTradeRoute@Objects@GameEffects@@UEBA?AUguid_t@Types@@XZ", 0x9577b0 };
        Civ6SDK::Guid out{};
        f(this, &out);
        return out;
    }
};

// ===========================================================================
// GameEffects::Objects::ProposedCombat
// ===========================================================================
class ProposedCombat {
public:
    // 地块索引，无地块返回 -1
    int GetPlotIndex() const {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(const void*)> f{
            "?GetPlotIndex@ProposedCombat@Objects@GameEffects@@UEBA?BHXZ", 0x9548d0 };
        return f(this);
    }

    // 坐标（返回缓冲：rcx=this, rdx=out —— 引擎返回的 rax 就是 out）
    GameCore::PlotCoord GetPlotLocation() const {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(const void*, GameCore::PlotCoord*)> f{
            "?GetPlotLocation@ProposedCombat@Objects@GameEffects@@UEBA?BUPlotCoord@GameCore@@XZ", 0x954b60 };
        GameCore::PlotCoord out{};
        f(this, &out);
        return out;
    }

    // GetName
    std::string GetName() const {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(const void*, std::string*)> f{
            "?GetName@ProposedCombat@Objects@GameEffects@@UEBA?AV?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@XZ", 0x953920 };
        std::string out{};
        f(this, &out);
        return out;
    }

    // GetTypeName
    std::string GetTypeName() const {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(const void*, std::string*)> f{
            "?GetTypeName@ProposedCombat@Objects@GameEffects@@UEBA?AV?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@XZ", 0x95af40 };
        std::string out{};
        f(this, &out);
        return out;
    }

    // ToString
    std::string ToString() const {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(const void*, std::string*)> f{
            "?ToString@ProposedCombat@Objects@GameEffects@@UEBA?AV?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@XZ", 0x977280 };
        std::string out{};
        f(this, &out);
        return out;
    }

    // 实体类型 GUID（与接口 GUID 不是一回事）
    Civ6SDK::Guid GetTypeId() const {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(const void*, Civ6SDK::Guid*)> f{
            "?GetTypeId@ProposedCombat@Objects@GameEffects@@UEBA?AUguid_t@Types@@XZ", 0x9577c0 };
        Civ6SDK::Guid out{};
        f(this, &out);
        return out;
    }
};

// ===========================================================================
// GameEffects::Objects::TradeRoute
// ===========================================================================
class TradeRoute {
public:
    // GetName
    std::string GetName() const {
        static Civ6SDK::GameCoreFunction<std::string(__fastcall*)(const void*)> f{
            "?GetName@TradeRoute@Objects@GameEffects@@UEBA?AV?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@XZ", 0x9539e0 };
        return f(this);
    }

    // GetTypeName
    std::string GetTypeName() const {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(const void*, std::string*)> f{
            "?GetTypeName@TradeRoute@Objects@GameEffects@@UEBA?AV?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@XZ", 0x95afc0 };
        std::string out{};
        f(this, &out);
        return out;
    }

    // ToString
    std::string ToString() const {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(const void*, std::string*)> f{
            "?ToString@TradeRoute@Objects@GameEffects@@UEBA?AV?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@XZ", 0x977480 };
        std::string out{};
        f(this, &out);
        return out;
    }

    // 实体类型 GUID（与接口 GUID 不是一回事）
    Civ6SDK::Guid GetTypeId() const {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(const void*, Civ6SDK::Guid*)> f{
            "?GetTypeId@TradeRoute@Objects@GameEffects@@UEBA?AUguid_t@Types@@XZ", 0x9577e0 };
        Civ6SDK::Guid out{};
        f(this, &out);
        return out;
    }
};

}  // namespace Objects
}  // namespace GameEffects