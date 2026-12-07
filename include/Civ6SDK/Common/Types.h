#pragma once
// ============================================================================
// Civ6SDK/Common/Types.h
//
// GameCore 的基础值类型。
//
// ---------------------------------------------------------------------------
// 为什么这里只有少量内容
// ---------------------------------------------------------------------------
// 这些类型绝大多数是【纯数据聚合体】—— PlotCoord 是 (x,y)，CityID 是
// (player, id)，TypeHash 是一个整数。它们没有成员函数可绑定，所以
// symdb 里查不到（symdb 只收函数）。
//
// 本文件收录的是其中【确实有可调用方法】的那几个，其余类型走
// GameCore/Entities/Common.h 里的前向声明 + 按字段偏移直接读。
//
// ---------------------------------------------------------------------------
// 这些类型的用法
// ---------------------------------------------------------------------------
// 它们主要作为参数出现在实体方法里：
//   Unit::Manager::MoveUnit(unit, PlotCoord)    坐标
//   City::Manager::Transfer(city, PlayerTypes)  归属
// 构造它们要按引擎的布局写字段，见各自的注释。
// ============================================================================

#include <cstdint>

#include "Civ6SDK/Core/GameCoreFunction.h"

namespace GameCore {

// ===========================================================================
// PlotCoord —— 地图坐标 (x, y)
//
// 布局：两个 int32，x 在前。
//
// ⚠ ABI：符号里的 "UPlotCoord"（按值）【不等于】机器码里按值传递。
//   实测（GameCore_XP2，最旧 2023 与最新 2026 两版一致）：
//     · 传参   -> 传指针。Dispatch 里是 mov r14,rdx / mov ecx,[r14+4]
//     · 返回   -> 走返回缓冲。rcx=this, rdx=out，rax=out
//   原因：MSVC x64 对"非平凡复制"的结构一律按引用传（即使 C++ 层写的是按值）。
//   它有 constexpr 构造 = 非平凡 = 必须走指针/缓冲。
//
//   所以【不要】把它简化成纯聚合 { int x, y; } —— 那样 MSVC 会改用 RAX
//   返回值，与引擎的写 [rdx] 对不上。
// ===========================================================================
struct PlotCoord {
    std::int32_t x;
    std::int32_t y;

    constexpr PlotCoord() : x(0), y(0) {}
    constexpr PlotCoord(std::int32_t px, std::int32_t py) : x(px), y(py) {}

    // bool IsValid(void) const
    //
    // 引擎里这是个 inline 函数，symdb 里没有符号，所以直接在头里实现。
    // 判据：坐标非负。引擎可能还查地图边界 —— 需要严格判定时自己调
    // Map 的边界检查。
    constexpr bool IsValid() const noexcept { return x >= 0 && y >= 0; }
};
static_assert(sizeof(PlotCoord) == 8, "PlotCoord 必须是 8 字节");

// ===========================================================================
// Player::ComponentID —— 实体的组件标识 (player, component)
// ===========================================================================
namespace Player {
struct ComponentID {
    std::int32_t player;
    std::int32_t component;

    constexpr ComponentID() : player(-1), component(-1) {}
    constexpr ComponentID(std::int32_t p, std::int32_t c) : player(p), component(c) {}

    // bool IsValid(void) const
    //
    // 同 PlotCoord::IsValid —— 引擎里是 inline，symdb 无符号，头内实现。
    constexpr bool IsValid() const noexcept { return player >= 0 && component >= 0; }
};
static_assert(sizeof(ComponentID) == 8, "ComponentID 必须是 8 字节");
}  // namespace Player

// ===========================================================================
// DomainMask —— 领域位掩码（陆地 / 海洋 / 空中）
//
// 用作 CityAttributes 等类型的参数，值定义见 SQL 的 Domains 表。
// ===========================================================================
enum DomainMask : std::uint32_t {
    kDomainMaskNone     = 0,
    kDomainMaskLand     = 1u << 0,
    kDomainMaskSea      = 1u << 1,
    kDomainMaskAir      = 1u << 2,
    kDomainMaskAll      = 0xFFFFFFFFu,
};

}  // namespace GameCore