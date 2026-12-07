#pragma once
// ============================================================================
// Civ6SDK/GameCore/Effects/Interfaces.h
//
// GameEffects::IXxxInterface —— modifier 壳对象上的接口子对象。
//
// ---------------------------------------------------------------------------
// 它们从哪来
// ---------------------------------------------------------------------------
// IModifierObject::QueryInterface(guid) 返回的不是壳，是壳内部的某个子对象 + 8：
//
//   Objects::Improvement 布局（构造反汇编，RVA 0x92CF80）：
//     +0x000  IModifierObject        25 槽
//     +0x0F0  ICityInterface          3 槽
//     +0x100  IImprovementInterface   1 槽
//     +0x110  IPlotInterface          4 槽
//     +0x120  IPlayerInterface        3 槽
//     +0x130  ITeamInterface          2 槽
//     +0x140  IGameInterface          2 槽
//     +0x148  ImprovementReference（数据）
//
//   QI(guidPlotInterface) -> this+0x110+8 = this+0x118
//
// 所以调用方拿到子对象指针后要先减 8 才是子对象基址。这一步已经在
// common/HookAPI.h 的 HookSubjectQuery 与 SDK 的 Detail::UnwrapInterface 里做了，
// 本文件的类都假定 this 指向【子对象基址】。
//
// ---------------------------------------------------------------------------
// ⚠ 这些方法必须用子对象基址调用，不能传壳基址
// ---------------------------------------------------------------------------
// 看反汇编就明白：每个访问器读的是「子对象内的相对偏移」，那些偏移加上
// 子对象在壳里的位置才是壳里的真实字段。
//
//   Objects::Improvement::GetPlot       (RVA 0x9546d0)  mov eax,[rcx+40h]
//     子对象在 +0x110 → 真实字段在壳 +0x150
//   Objects::Improvement::GetImprovement(RVA 0x9517b0)  mov eax,[rcx+54h]
//     子对象在 +0x100 → 真实字段在壳 +0x154
//   Objects::Improvement::GetPlayerId   (RVA 0x07D9D0)  mov eax,[rcx+38h]
//     子对象在 +0x120 → 真实字段在壳 +0x158
//
// 传壳基址进去会读到完全无关的内存。
//
// ---------------------------------------------------------------------------
// 槽位怎么来的
// ---------------------------------------------------------------------------
// 从每个壳的 vtable（??_7Xxx@Objects@GameEffects@@6BIIFace@@）按 8 字节读出
// 函数指针，再用 tools/rva_to_symbol 反查 mangled 名。同一接口在多个壳上
// 指向【不同实现的同名方法】（Objects::City::GetPlot vs Objects::Improvement::GetPlot），
// 所以只能用槽位分派，不能绑死某一族的符号。
//
// 少数槽被 ICF 合并（const / 非 const 版本编译成同一段代码），此时
// symdb 只留一个符号名 —— 下面标了 "ICF" 的就是这种情况。
//
// ---------------------------------------------------------------------------
// 这些类是"视图"，不要 new / delete
// ---------------------------------------------------------------------------
// 对象归引擎所有。声明虚函数会在本 DLL 生成假 vtable，所以全部用
// CallVirtual 按槽号分派。
// ============================================================================

#include <cstdint>

#include "Civ6SDK/Common/Types.h"
#include "Civ6SDK/GameCore/Entities/Common.h"
#include "Civ6SDK/Internal/Primitives.h"

namespace GameEffects {

// ===========================================================================
// 按值返回的多字段结果
//
// 引擎里是 std::tuple，返回时走 sret（rcx=this, rdx=返回缓冲区）。
// 下面的结构体布局由反汇编逐字段读出，不是照抄 tuple 的模板展开。
// ===========================================================================

// Alliance：{PlayerTypes, PlayerTypes, AllianceTypes}
struct AllianceInfo {
    std::int32_t player;
    std::int32_t otherPlayer;
    std::int32_t type;
};
static_assert(sizeof(AllianceInfo) == 12, "GetAlliance 写 12 字节");

// Emergency：{PlayerTypes, EmergencyTypes, int}
struct EmergencyInfo {
    std::int32_t player;
    std::int32_t type;
    std::int32_t turn;
};
static_assert(sizeof(EmergencyInfo) == 12, "GetEmergency 写 12 字节");

// Belief：{BeliefTypes, {PlayerTypes, ReligionTypes}}
struct BeliefInfo {
    std::int32_t belief;
    std::int32_t player;
    std::int32_t religion;
};
static_assert(sizeof(BeliefInfo) == 12, "GetBelief 写 12 字节");

// CityID：反汇编 GetOriginCity 写 word/word/dword，共 8 字节
struct CityID {
    std::int16_t x;
    std::int16_t y;
    std::int32_t id;
};
static_assert(sizeof(CityID) == 8, "CityID 写 8 字节");

// ===========================================================================
// IPlotInterface —— 4 槽
//
// 响应者：Unit / City / District / Improvement / PlotYields / Governor /
//         UnitDeath / CombatResults / ProposedCombat / ArtifactExtraction
// ===========================================================================
class IPlotInterface {
public:
    // [0] GetPlot() -> Plot::Instance* const
    GameCore::Map::Plot::Instance* GetPlot() const {
        return Civ6SDK::Internal::CallVirtual<GameCore::Map::Plot::Instance*, 0>(this);
    }

    // [1] GetPlotIndex() -> int
    // ICF：与 Cache::City::Growth::GetHousingFromCivics 合并（都只读 +0x40）
    std::int32_t GetPlotIndex() const {
        return Civ6SDK::Internal::CallVirtual<std::int32_t, 1>(this);
    }

    // [2] GetPlotLocation() -> PlotCoord（2×int32）
    //
    // 走返回缓冲：rcx=this, rdx=&out（引擎实现里写 [rdx] / [rdx+4]）。
    //
    // ⚠ 与 Plot::Instance 的 +0x28/+0x2A（2×int16）不是同一个结构。
    GameCore::PlotCoord GetPlotLocation() const {
        return Civ6SDK::Internal::CallVirtualOut<GameCore::PlotCoord, 2>(this);
    }

    // [3] SupportsRemove() -> bool
    // 恒定返回 true 的实现体（mov al,1; retn）被 ICF 合并到 return_1
    bool SupportsRemove() const {
        return Civ6SDK::Internal::CallVirtual<bool, 3>(this);
    }
};

// ===========================================================================
// IPlayerInterface —— 3 槽
// ===========================================================================
class IPlayerInterface {
public:
    // [0] EditPlayer() -> Player::Instance*（非 const）
    // ICF：与 [1] 合并成同一段代码
    GameCore::Player::Instance* EditPlayer() const {
        return Civ6SDK::Internal::CallVirtual<GameCore::Player::Instance*, 0>(this);
    }

    // [1] GetPlayer() -> const Player::Instance*
    //
    // 与 [0] 同地址：const / 非 const 两个重载编译产物相同，MSVC 做了 ICF。
    // 返回类型按官方声明区分，行为没有差别。
    const GameCore::Player::Instance* GetPlayer() const {
        return Civ6SDK::Internal::CallVirtual<const GameCore::Player::Instance*, 1>(this);
    }

    // [2] GetPlayerId() -> PlayerTypes（枚举，不是指针）
    GameCore::PlayerTypes GetPlayerId() const {
        return Civ6SDK::Internal::CallVirtual<GameCore::PlayerTypes, 2>(this);
    }
};

// ===========================================================================
// IImprovementInterface —— 1 槽
// ===========================================================================
class IImprovementInterface {
public:
    // [0] GetImprovement() -> ImprovementTypes（枚举，不是指针）
    //
    // 这是最容易被 "槽 0 就是取实体" 这条经验坑到的地方：As<T> 的通用
    // 实现会把返回值当指针用，对这一槽是错的。
    GameCore::ImprovementTypes GetImprovement() const {
        return Civ6SDK::Internal::CallVirtual<GameCore::ImprovementTypes, 0>(this);
    }
};

// ===========================================================================
// ICityInterface —— 3 槽
// ===========================================================================
class ICityInterface {
public:
    // [0] EditCity() -> City::Instance*（非 const）
    GameCore::City::Instance* EditCity() const {
        return Civ6SDK::Internal::CallVirtual<GameCore::City::Instance*, 0>(this);
    }

    // [1] GetCity() -> const City::Instance*（与 [0] ICF 合并）
    const GameCore::City::Instance* GetCity() const {
        return Civ6SDK::Internal::CallVirtual<const GameCore::City::Instance*, 1>(this);
    }

    // [2] GetCityComponentId() -> Player::ComponentID（8 字节，按值 sret）
    //
    // 注意：District / Improvement 壳上这一槽的实际实现叫
    // GetDistrictComponentId —— 名字随壳变，语义都是"我这个组件的 id"。
    GameCore::Player::ComponentID GetCityComponentId() const {
        return Civ6SDK::Internal::CallVirtual<GameCore::Player::ComponentID, 2>(this);
    }
};

// ===========================================================================
// IDistrictInterface —— 3 槽
// ===========================================================================
class IDistrictInterface {
public:
    // [0] GetDistrict() -> const District::Instance*
    const GameCore::District::Instance* GetDistrict() const {
        return Civ6SDK::Internal::CallVirtual<const GameCore::District::Instance*, 0>(this);
    }

    // [1] EditDistrict() -> District::Instance*（与 [0] ICF 合并）
    GameCore::District::Instance* EditDistrict() const {
        return Civ6SDK::Internal::CallVirtual<GameCore::District::Instance*, 1>(this);
    }

    // [2] GetDistrictComponentId() -> Player::ComponentID
    GameCore::Player::ComponentID GetDistrictComponentId() const {
        return Civ6SDK::Internal::CallVirtual<GameCore::Player::ComponentID, 2>(this);
    }
};

// ===========================================================================
// IUnitInterface —— 3 槽
// ===========================================================================
class IUnitInterface {
public:
    // [0] GetUnit() -> const Unit::Instance*
    const GameCore::Unit::Instance* GetUnit() const {
        return Civ6SDK::Internal::CallVirtual<const GameCore::Unit::Instance*, 0>(this);
    }

    // [1] EditUnit() -> Unit::Instance*（与 [0] ICF 合并）
    GameCore::Unit::Instance* EditUnit() const {
        return Civ6SDK::Internal::CallVirtual<GameCore::Unit::Instance*, 1>(this);
    }

    // [2] GetUnitComponentId() -> Player::ComponentID
    GameCore::Player::ComponentID GetUnitComponentId() const {
        return Civ6SDK::Internal::CallVirtual<GameCore::Player::ComponentID, 2>(this);
    }
};

// ===========================================================================
// ITeamInterface —— 2 槽
// ===========================================================================
class ITeamInterface {
public:
    // [0] GetTeam() -> TeamTypes
    GameCore::TeamTypes GetTeam() const {
        return Civ6SDK::Internal::CallVirtual<GameCore::TeamTypes, 0>(this);
    }

    // [1] GetTeamPlayers() -> const eastl::fixed_vector<Player::Instance*, 64>* 
    //
    // SDK 没有 eastl 容器绑定，返回 void*：只用于判断非空或传给需要它的地方。
    const void* GetTeamPlayers() const {
        return Civ6SDK::Internal::CallVirtual<const void*, 1>(this);
    }
};

// ===========================================================================
// IGameInterface —— 2 槽（两个槽同地址）
// ===========================================================================
class IGameInterface {
public:
    // [0] / [1] Game::Instance::Edit()
    GameCore::Game::Instance* Edit() const {
        return Civ6SDK::Internal::CallVirtual<GameCore::Game::Instance*, 0>(this);
    }
    GameCore::Game::Instance* EditConst() const {
        return Civ6SDK::Internal::CallVirtual<GameCore::Game::Instance*, 1>(this);
    }
};

// ===========================================================================
// IGovernorInterface —— 4 槽
// ===========================================================================
class IGovernorInterface {
public:
    // [0] EditGovernor() -> Governor::Instance*
    void* EditGovernor() const {
        return Civ6SDK::Internal::CallVirtual<void*, 0>(this);
    }

    // [1] GetGovernor() -> const Governor::Instance*（与 [0] ICF 合并）
    const void* GetGovernor() const {
        return Civ6SDK::Internal::CallVirtual<const void*, 1>(this);
    }

    // [2] GetDistrictComponentId() -> Player::ComponentID
    GameCore::Player::ComponentID GetDistrictComponentId() const {
        return Civ6SDK::Internal::CallVirtual<GameCore::Player::ComponentID, 2>(this);
    }

    // [3] GetGovernorType() -> GovernorTypes
    GameCore::GovernorTypes GetGovernorType() const {
        return Civ6SDK::Internal::CallVirtual<GameCore::GovernorTypes, 3>(this);
    }
};

// ===========================================================================
// ITradeRouteInterface —— 4 槽
// ===========================================================================
class ITradeRouteInterface {
public:
    // [0] EditRoute() -> Trade::Route*
    void* EditRoute() const {
        return Civ6SDK::Internal::CallVirtual<void*, 0>(this);
    }

    // [1] GetRoute() -> const Trade::Route*
    const void* GetRoute() const {
        return Civ6SDK::Internal::CallVirtual<const void*, 1>(this);
    }

    // [2] GetOriginCity() -> CityID（8 字节按值 sret）
    CityID GetOriginCity() const {
        return Civ6SDK::Internal::CallVirtual<CityID, 2>(this);
    }

    // [3] GetDestinationCity() -> CityID
    CityID GetDestinationCity() const {
        return Civ6SDK::Internal::CallVirtual<CityID, 3>(this);
    }
};

// ===========================================================================
// 单槽接口
// ===========================================================================
class IEmergencyInterface {
public:
    // [0] GetEmergency() -> tuple<PlayerTypes, EmergencyTypes, int>
    EmergencyInfo GetEmergency() const {
        return Civ6SDK::Internal::CallVirtual<EmergencyInfo, 0>(this);
    }
};

class IAllianceInterface {
public:
    // [0] GetAlliance() -> tuple<PlayerTypes, PlayerTypes, AllianceTypes>
    AllianceInfo GetAlliance() const {
        return Civ6SDK::Internal::CallVirtual<AllianceInfo, 0>(this);
    }
};

class IBeliefInterface {
public:
    // [0] GetBelief() -> tuple<BeliefTypes, tuple<PlayerTypes, ReligionTypes>>
    BeliefInfo GetBelief() const {
        return Civ6SDK::Internal::CallVirtual<BeliefInfo, 0>(this);
    }
};

// IReligionInterface —— 1 槽，返回 2×int32（不做解释：语义未取证）
class IReligionInterface {
public:
    // [0] 返回 8 字节；具体含义未取证，按两个 int32 暴露
    struct Raw2 { std::int32_t a; std::int32_t b; };
    Raw2 GetReligion() const {
        return Civ6SDK::Internal::CallVirtual<Raw2, 0>(this);
    }
};

class ICombatResultsInterface {
public:
    // [0] GetCombatResults() -> const Combat::Results*
    const GameCore::Combat::Results* GetCombatResults() const {
        return Civ6SDK::Internal::CallVirtual<const GameCore::Combat::Results*, 0>(this);
    }
};

// ===========================================================================
// IUnitDeathInterface —— 6 槽
//
// ⚠ 这 6 个槽的实现都来自别的类（ICF 合并），语义未逐个取证。
// 只列出槽号，不提供命名方法 —— 臆造名字比留白更危险。
// 需要时用 CallVirtual 按槽号自己取，并在用前用 IDA 核对。
// ===========================================================================

}  // namespace GameEffects
