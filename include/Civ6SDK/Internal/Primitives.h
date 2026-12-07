#pragma once
// ============================================================================
// Civ6SDK/Internal/Primitives.h
//
// 两个零开销原语：
//   MemberField   —— 按编译期常量偏移读写字段（替代 memcpy）
//   CallVirtual   —— 按槽号调虚函数（替代手工强转）
//
// 两者都是 inline 模板，编译期展开，没有任何运行期开销。
// ============================================================================

#include <cstddef>
#include <type_traits>
#include <utility>

namespace Civ6SDK {
namespace Internal {

// ---------------------------------------------------------------------------
// MemberField<T, Offset>(self)
//
// 用于访问官方类里「已知偏移但语义未完全取证」的字段。
//
//   int id = MemberField<int, 0x0E8>(this);
//   MemberField<int, 0x0E8>(this) = 42;
//
// 注意：不做任何对齐或边界检查 —— 偏移错了就是读野内存。
// 每个调用点都必须有反汇编证据。
// ---------------------------------------------------------------------------
template <typename T, size_t Offset, typename Self>
inline T& MemberField(Self* self) noexcept {
    return *reinterpret_cast<T*>(reinterpret_cast<char*>(self) + Offset);
}

template <typename T, size_t Offset, typename Self>
inline const T& MemberField(const Self* self) noexcept {
    return *reinterpret_cast<const T*>(reinterpret_cast<const char*>(self) + Offset);
}

// 取成员地址（用于传引用）
template <size_t Offset, typename Self>
inline void* MemberAddr(Self* self) noexcept {
    return reinterpret_cast<char*>(self) + Offset;
}

// ---------------------------------------------------------------------------
// CallVirtual<Ret, Slot>(self, args...)
//
// 按虚表槽号直接分派。槽号是数据驱动的 —— 不需要符号解析。
//
//   const ArgumentRange* r = CallVirtual<const ArgumentRange*, 9>(definition);
//
// 参数类型用 std::decay_t 归一化（避免推导成引用导致 ABI 差异）。
// x64 上所有调用约定等价，统一写 __fastcall。
// ---------------------------------------------------------------------------
// VTableSlot<Slot>(self) —— 只取槽里的函数指针，不调用。
//
// 用于调用方需要自己决定签名的场合（例如 QI 的 addRef 是 bool，
// 而不同调用点对返回值的用法不同）。
// MemberRef<T, Offset>(self) —— 返回字段的 const 引用（T 是非平凡类型时用）
template <typename T, size_t Offset, typename Self>
inline const T& MemberRef(const Self* self) noexcept {
    return *reinterpret_cast<const T*>(reinterpret_cast<const char*>(self) + Offset);
}

// VTableSlotUnchecked —— 槽号是运行期变量时用（无编译期检查）
template <typename Self>
inline void* VTableSlotUnchecked(Self* self, int slot) noexcept {
    if (!self || slot < 0) return nullptr;
    void* const* vt = *reinterpret_cast<void* const* const*>(self);
    return vt ? vt[slot] : nullptr;
}

template <size_t Slot, typename Self>
inline void* VTableSlot(Self* self) noexcept {
    if (!self) return nullptr;
    void* const* vt = *reinterpret_cast<void* const* const*>(self);
    return vt ? vt[Slot] : nullptr;
}

template <typename Ret, size_t Slot, typename Self, typename... Args>
inline Ret CallVirtual(Self* self, Args&&... args) {
    void* const* vt = *reinterpret_cast<void* const* const*>(self);
    using Fn = Ret(__fastcall*)(Self*, std::decay_t<Args>...);
    auto fn = reinterpret_cast<Fn>(vt[Slot]);
    return fn(self, static_cast<std::decay_t<Args>>(std::forward<Args>(args))...);
}

// CallVirtualOut<Ret, Slot>(self) —— 返回走【返回缓冲】的虚函数。
//
// MSVC 对"按值返回非平凡结构"的成员函数生成的约定是：
//   rcx = this, rdx = 返回缓冲, rax = 返回缓冲（同一地址）
// 例如 IPlotInterface[2] GetPlotLocation：
//   lea rdx,[rsp+58h] / call [rax+10h] / mov rax,[rax]
//
// 如果改用"返回结构"的形式声明（Ret(*)(Self*)），MSVC 会把返回缓冲塞进
// rcx、this 挤到 rdx —— 与引擎正好相反。所以这里显式把缓冲列成参数。
template <typename Ret, size_t Slot, typename Self>
inline Ret CallVirtualOut(Self* self) {
    Ret out{};
    if (!self) return out;
    void* const* vt = *reinterpret_cast<void* const* const*>(self);
    if (!vt || !vt[Slot]) return out;
    using Fn = void(__fastcall*)(Self*, Ret*);
    reinterpret_cast<Fn>(vt[Slot])(self, &out);
    return out;
}

// void 返回版本
template <size_t Slot, typename Self, typename... Args>
inline void CallVirtualVoid(Self* self, Args&&... args) {
    void* const* vt = *reinterpret_cast<void* const* const*>(self);
    using Fn = void(__fastcall*)(Self*, std::decay_t<Args>...);
    auto fn = reinterpret_cast<Fn>(vt[Slot]);
    fn(self, static_cast<std::decay_t<Args>>(std::forward<Args>(args))...);
}

}  // namespace Internal
}  // namespace Civ6SDK