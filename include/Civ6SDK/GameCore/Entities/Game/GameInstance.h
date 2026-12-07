#pragma once
// ============================================================================
// Civ6SDK/GameCore/Entities/Game/GameInstance.h
//
// GameCore::Game::Instance —— 当前对局的全局对象。
//
// ---------------------------------------------------------------------------
// 用途
// ---------------------------------------------------------------------------
// 大多数游戏逻辑不需要它，但**发全局信号**需要：引擎把各种 ProtoSignal
// 挂在 Game::Instance 的各个偏移上，改动数据后要手动 Dispatch 一次，
// 依赖该数据的 UI / 需求才会刷新。
//
// 典型用法（改完地块属性后通知）：
//
//   auto* game = GameCore::Game::Instance::Edit();
//   if (auto* sig = game->PlotPropertyChangedSignal()) {
//       sig->Dispatch(plotCoord, keyHash, delta);
//   }
//
// ---------------------------------------------------------------------------
// 取证
// ---------------------------------------------------------------------------
// Edit()          ?Edit@Instance@Game@GameCore@@SAAEAV123@XZ  (RVA 0x951580)
// 信号基址         *(Game::Edit() + 0x280) + 0x1140
//                 —— 与 Lua 的 lSetProperty 走同一条路，
//                 见 AdjustPlotProperty.cpp 的历史实现与本模块注释。
//
// 为什么信号要从 +0x280 再 +0x1140：Game::Instance 里 +0x280 是个"子系统
// 指针"，信号挂在那个子系统上。两个偏移都是硬编码的，换版本可能变 ——
// 但这是目前唯一已知的取法，且与引擎自己的实现一致。
// ============================================================================

#include <cstdint>

#include "Civ6SDK/Core/GameCoreFunction.h"
#include "Civ6SDK/Internal/Primitives.h"

namespace GameCore {
namespace Game {

// ---------------------------------------------------------------------------
// PlotCoord 属性变更信号
//
// Dispatch 的签名（symbol 里能直接读到）：
//   ?Dispatch@?$ProtoSignal@$$A6AXUPlotCoord@GameCore@@HH@ZU?$CollectorDefault@X@SignalBase@Message@2@@SignalBase@Message@GameCore@@QEAAXUPlotCoord@4@HH@Z
//   mangled 写的是"按值 UPlotCoord"，但机器码里 PlotCoord 是【指针】：
//
//     4c 8b f2        mov  r14, rdx        ; r14 = 参数2
//     41 8b 4e 04     mov  ecx, [r14+4]    ; 解引用 -> y
//     41 8b 06        mov  eax, [r14]      ; 解引用 -> x
//
//   引擎自己的调用点（0x1EE02 等 7 处）也都是
//     48 8d 54 24 20  lea  rdx, [rsp+20h]  ; 栈上临时 PlotCoord 的地址
//
//   所以按值传就会把 x 当地址解引用 -> 崩。必须传指针。
//
// 注意两个 int 是 HH（int,int），不是 IH（unsigned,int）。
// ---------------------------------------------------------------------------
class PlotPropertyChangedSignal {
public:
    // 0x1A460  void Dispatch(PlotCoord const*, int, int)
    void Dispatch(int x, int y, std::int32_t keyHash, std::int32_t value) const {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(const PlotPropertyChangedSignal*,
                                                          const GameCore::PlotCoord*,
                                                          std::int32_t, std::int32_t)> f{
            "?Dispatch@?$ProtoSignal@$$A6AXUPlotCoord@GameCore@@HH@ZU?$CollectorDefault@X@SignalBase@Message@2@@SignalBase@Message@GameCore@@QEAAXUPlotCoord@4@HH@Z", 0x1A460 };
        const GameCore::PlotCoord coord{ x, y };
        f(this, &coord, keyHash, value);
    }
};

class Instance {
public:
    // ?Edit@Instance@Game@GameCore@@SAAEAV123@XZ
    static Instance* Edit() {
        static Civ6SDK::GameCoreFunction<Instance*(__cdecl*)()> f{
            "?Edit@Instance@Game@GameCore@@SAAEAV123@XZ", 0x951580 };
        return f();
    }

    // 地块属性变更信号的取法：*(this + 0x280) + 0x1140
    // 任一环为空就返回 nullptr。
    //
    // 方法名带 Get 前缀：与类名 PlotPropertyChangedSignal 同名会被当成
    // 构造函数声明，编译器直接报"语法错误"。
    PlotPropertyChangedSignal* GetPlotPropertyChangedSignal() const noexcept {
        const void* base = Civ6SDK::Internal::MemberField<const void*, 0x280>(this);
        if (!base) return nullptr;
        return reinterpret_cast<PlotPropertyChangedSignal*>(
            const_cast<char*>(static_cast<const char*>(base)) + 0x1140);
    }
};

}  // namespace Game
}  // namespace GameCore
