#pragma once
// ============================================================================
// Civ6SDK/GameCore/Effects/ModifierObject.h
//
// GameEffects::IModifierObject —— modifier 系统的抽象句柄。
//
// ---------------------------------------------------------------------------
// 它解决什么问题
// ---------------------------------------------------------------------------
// 引擎的 modifier 是域无关的：同一个 modifier 可以挂在 Unit / City / Player /
// Plot ... 上。所以 ApplyEffect 收到的只是抽象 IModifierObject，而业务代码
// 需要具体实体。
//
// 转换靠 QueryInterface（虚表槽 2）：
//
//     iface = obj->vtable[2](obj, &guid, addRef)
//     if (!iface || iface == (void*)8) return nullptr;
//     sub   = (char*)iface - 8;          // 接口子对象基址
//     entity = (**(void***)sub)(sub);    // 子对象 vtable[0] 取出实体
//
// 这三步全部有反汇编证据，见 As<T> 的注释。
//
// ---------------------------------------------------------------------------
// QI 的真实语义（反汇编 Player::QueryInterface）
// ---------------------------------------------------------------------------
//     movups xmm1, cs:guidPlayerInterface
//     ...
//     add rcx, 0F0h            ; 子对象在 this+0xF0
//     lea rax, [rcx+8]         ; 返回 this+0xF8（接口指针）
//
// 即：QI 返回的是【接口子对象 + 8】，调用方减 8 拿到子对象基址，
// 再调子对象 vtable[0] 取实体。同一个实体对不同 GUID 返回不同子对象
// （Player: +0xF0 / +0x100 / +0x110），但它们 vtable[0] 都返回同一个实体。
//
// ---------------------------------------------------------------------------
// 这里的类【没有虚函数】
// ---------------------------------------------------------------------------
// 定义虚函数会在本 DLL 生成假 vtable，而真实对象来自引擎。
// 我们只是"视图"，用于读字段和按槽位分派，绝不能 new / delete。
// ============================================================================

#include <cstdint>
#include <memory>

#include "Civ6SDK/Common/Guid.h"
#include "Civ6SDK/Internal/Primitives.h"

// 实体前向声明（GameCore 不在 GameEffects 里面）
namespace GameCore {
namespace Unit     { class Instance; }
namespace Player   { class Instance; }
namespace City     { class Instance; }
namespace District { class Instance; }
namespace Map {
namespace Plot     { class Instance; }
}  // namespace Map
}  // namespace GameCore

namespace GameEffects {

class IModifierObject;
class IModifierObjectInterface;

// ===========================================================================
// IModifierObject 虚表槽位（25 槽，size 0xC8）
//
// 证据：GameEffects::Objects::Player::vftable{for ModifierObject}
// ===========================================================================
enum ModifierObjectVTableSlot : int {
    kSlotVectorDeletingDtor = 0,
    kSlotGetTypeId          = 1,   // const guid_t& GetTypeId() const
    kSlotQueryInterface     = 2,   // IModifierObjectInterface*(const guid_t*, bool)
    kSlotGetPrimaryObject   = 3,
    kSlotGetOtherPlayer     = 4,
    kSlotSetInstanceId      = 5,
    kSlotGetName            = 6,
    kSlotGetTypeName        = 7,
    kSlotToString           = 8,
    kSlotSupportsRemove     = 9,
    kSlotMarkAsOwner        = 10,
    kSlotClearOwner         = 11,
    kSlotGetOwnedModifiers  = 12,
    kSlotMarkAsAffected     = 13,
    kSlotClearAffected      = 14,
    kSlotGetModifiersAffecting       = 15,
    kSlotGetModifiersAffectingByType = 16,
    kSlotGetRequirement     = 17,
    kSlotGetRequirementSet  = 18,
    kSlotCacheRequirement   = 19,
    kSlotCacheRequirementSet = 20,
    kSlotEquals             = 21,
    kSlotOperatorLess       = 22,
    kSlotOperatorEqual      = 23,
    kSlotGetOnDestroyed     = 24,
};

// ===========================================================================
// IModifierObject
// ===========================================================================
class IModifierObject {
public:
    // ---- 类型标识 ----
    //
    // 实体 GUID（Objects::Xxx::GetTypeId 的返回值），不是接口 GUID。
    // 用于判断"这是个什么类型"，不能用来做 QI。
    const Civ6SDK::Guid* GetTypeId() const noexcept {
        using Fn = const Civ6SDK::Guid* (__fastcall*)(const IModifierObject*);
        auto fn = reinterpret_cast<Fn>(
            Civ6SDK::Internal::VTableSlot<kSlotGetTypeId>(this));
        return fn ? fn(this) : nullptr;
    }

    // ---- QI 原语 ----
    //
    // addRef：反汇编确认原版各域转发器一律传 1
    //（PlayerEffect::Apply 里 mov r8b,1）。探测性调用可以传 false，
    // 但那样拿到的指针生命周期不受保护。
    void* QueryInterface(const Civ6SDK::Guid& iid, bool addRef = true) const noexcept {
        using Fn = void* (__fastcall*)(const IModifierObject*, const Civ6SDK::Guid*, bool);
        auto fn = reinterpret_cast<Fn>(
            Civ6SDK::Internal::VTableSlot<kSlotQueryInterface>(this));
        if (!fn) return nullptr;
        return fn(this, &iid, addRef);
    }

    // ---- 名字 ----
    const char* GetName() const noexcept {
        using Fn = const char* (__fastcall*)(const IModifierObject*);
        auto fn = reinterpret_cast<Fn>(
            Civ6SDK::Internal::VTableSlot<kSlotGetName>(this));
        return fn ? fn(this) : nullptr;
    }

    const char* GetTypeName() const noexcept {
        using Fn = const char* (__fastcall*)(const IModifierObject*);
        auto fn = reinterpret_cast<Fn>(
            Civ6SDK::Internal::VTableSlot<kSlotGetTypeName>(this));
        return fn ? fn(this) : nullptr;
    }

    // ---- 向下转型 ----
    //
    // 用法：
    //   if (auto* unit = obj->As<GameCore::Unit::Instance>()) { ... }
    //
    // 未特化的 T 会链接失败 —— 这是有意的，避免静默返回 nullptr
    // 掩盖漏配。
    template <typename T>
    T* As() noexcept;
};

// ===========================================================================
// QI 结果处理
// ===========================================================================
namespace Detail {

// 反汇编（UnitEffect::Apply / PlayerEffect::Apply / CityEffect::Apply 一致）：
//     v5 = QI(obj, &guid, 1);
//     if (!v5 || v5 == (void*)8) return false;
//     v6 = (**(...)(v5 - 8))(v5 - 8);
//
// 8 是"接口存在但当前不可用"的哨兵值。
inline bool IsUsableInterface(const void* iface) noexcept {
    return iface != nullptr && iface != reinterpret_cast<const void*>(8);
}

// 从接口子对象取出实体：base = iface - 8，再调 base 的 vtable[0]
template <typename T>
inline T* UnwrapInterface(const void* iface) noexcept {
    if (!IsUsableInterface(iface)) return nullptr;
    const auto* base = static_cast<const char*>(iface) - 8;
    using GetterFn = T* (__fastcall*)(const void*);
    auto getter = *reinterpret_cast<GetterFn const*>(base);
    if (!getter) return nullptr;
    return getter(base);
}

}  // namespace Detail

// ===========================================================================
// As<T> 特化
//
// 每个特化都要求：该 GUID 在对应实体的 QueryInterface 里
// 有分支，且该分支返回的子对象 vtable[0] 给出 T*。
//
// 已确认（反汇编各 Objects::Xxx::QueryInterface）：
//
//   kUnitInterface      Unit::QI     -> this+0xF0  -> Unit::Instance*
//   kPlayerInterface    Player::QI   -> this+0xF0  -> Player::Instance*
//   kPlayerInterface    Unit::QI     -> this+0x100 -> Player::Instance*
//   kDistrictInterface  District::QI -> this+0xF0  -> District::Instance*
//   kCityInterface      City::QI     -> this+0xF0  -> City::Instance*
//   kPlotInterface 的槽 0 本身就是 GetPlot() -> Plot::Instance*，
//     所以 Improvement / City / District / Unit 等凡是响应它的对象都能直接取到 Plot。
//     （对照：kImprovementInterface 的槽 0 返回 ImprovementTypes 枚举，不能当指针用。）
// ===========================================================================
#define CIV6SDK_DEFINE_AS(TYPE, GUID)                                           \
    template <>                                                                 \
    inline TYPE* IModifierObject::As<TYPE>() noexcept {                         \
        return Detail::UnwrapInterface<TYPE>(                                   \
            QueryInterface(Civ6SDK::Guids::GUID, /*addRef=*/true));             \
    }

CIV6SDK_DEFINE_AS(GameCore::Unit::Instance,      kUnitInterface)
CIV6SDK_DEFINE_AS(GameCore::Player::Instance,    kPlayerInterface)
CIV6SDK_DEFINE_AS(GameCore::City::Instance,      kCityInterface)
CIV6SDK_DEFINE_AS(GameCore::District::Instance,  kDistrictInterface)
CIV6SDK_DEFINE_AS(GameCore::Map::Plot::Instance, kPlotInterface)

#undef CIV6SDK_DEFINE_AS

}  // namespace GameEffects
