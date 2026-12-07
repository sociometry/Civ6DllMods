#pragma once
// ============================================================================
// Civ6SDK/Internal/Sret.h
//
// 【内部】按值返回引擎容器（sret）的调用辅助。
//
// ---------------------------------------------------------------------------
// 为什么需要单独一套
// ---------------------------------------------------------------------------
// 引擎的容器不是 std::vector：
//
//     std::vector<T, GameEffects::Memory::Allocator<T>>
//
// 布局与 std::vector 相同（begin / end / capacity 三个指针），但分配器
// 是引擎自己的。也就是说：
//
//   · 引擎用它的堆分配
//   · 我们若用 std::allocator 释放 → 崩
//
// 所以不能把返回值当 std::vector 接管。正确做法是：
//
//   1. 提供一个 24 字节的裸缓冲接收
//   2. 只在本次调用内读取内容（begin/end 指针）
//   3. **不析构**，或者调引擎自己的析构
//
// ---------------------------------------------------------------------------
// ABI：this 在 RCX、sret 在 RDX
// ---------------------------------------------------------------------------
// 反汇编确认（ModifierSystem::GetAllModifiers @ 0x950420）：
//
//     mov [rsp+arg_8], rbp
//     mov rsi, rdx            ; RDX = 隐藏返回槽
//     mov [rdx], rbp          ; 通过 RDX 写返回值
//     mov rdi, rcx            ; RCX = this
//
// 与 void(Self*, void*) 的布局一致。所以声明成
// "void(__fastcall*)(Self*, void*)" 就能正确调用。
//
// ---------------------------------------------------------------------------
// 生命周期
// ---------------------------------------------------------------------------
// SretBuffer 只做"接收"，不负责释放。内容归引擎所有，有效期由引擎决定
// （通常是下次修改该容器的操作之前）。要长期持有时必须自己拷贝元素。
// ============================================================================

#include <cstdint>
#include <cstddef>

namespace Civ6SDK {
namespace Internal {

// 引擎容器的最小接收缓冲。
//
// 只有三个指针（begin/end/capacity），与 std::vector 的布局一致 ——
// 但仅限"读"，不要拿它构造/析构 std::vector。
struct SretBuffer {
    void* begin = nullptr;
    void* end = nullptr;
    void* capacity = nullptr;

    std::size_t size_bytes() const noexcept {
        return static_cast<std::size_t>(
            static_cast<const char*>(end) - static_cast<const char*>(begin));
    }
    bool empty() const noexcept { return begin == end; }
};
static_assert(sizeof(SretBuffer) == 24, "SretBuffer 必须是 24 字节");

// 元素类型已知时的只读视图。支持 range-for。
//
// 成员名不能叫 begin/end —— 那样和 begin()/end() 方法冲突，
// range-for 会找不到可调用的函数。
template <typename T>
struct SretSpan {
    T* first = nullptr;
    T* last  = nullptr;

    std::size_t size() const noexcept { return static_cast<std::size_t>(last - first); }
    bool empty() const noexcept { return first == last; }
    T* data() const noexcept { return first; }
    T& operator[](std::size_t i) const noexcept { return first[i]; }

    T* begin() const noexcept { return first; }
    T* end() const noexcept { return last; }

    static SretSpan From(const SretBuffer& b) noexcept {
        return SretSpan{ static_cast<T*>(b.begin), static_cast<T*>(b.end) };
    }
};

}  // namespace Internal
}  // namespace Civ6SDK