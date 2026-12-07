#pragma once
// ============================================================================
// Civ6SDK/Core/ExeFunction.h
//
// 官方 exe（主程序）函数的绑定对象。
//
// 与 GameCoreFunction 的【唯一区别】：exe 有 DX11 / DX12 两个变体，
// 同一个函数在两份映像里地址不同，所以要带两套定位。
//
//   加载器已经提供了 HookInfoExe{ dx11, dx12 } + ResolveByHookInfoExe，
//   本类只做「按当前跑的版本自动选对那一半」。
//
// 用法：
//
//   inline const Civ6SDK::ExeFunction<void(__fastcall*)(void*, int)> kFnSetLimit{
//       HookName("<DX11 符号名>"),           // DX11
//       HookName("<DX12 符号名>")            // DX12
//   };
//
//   kFnSetLimit(ptr, 8);                     // 自动用对应版本的地址
//
// 其余接口（TryInvoke / IsAvailable / Address）与 GameCoreFunction 完全一致。
// ============================================================================

#include <atomic>
#include <optional>
#include <type_traits>
#include <utility>

#include "Civ6SDK/Internal/Resolve.h"

namespace Civ6SDK {
namespace Core {

template <typename Sig>
class ExeFunction;

template <typename Ret, typename... Args>
class ExeFunction<Ret(__fastcall*)(Args...)> {
public:
    using FnPtr = Ret(__fastcall*)(Args...);

    // dx11 / dx12 各给一套定位。任一侧可以只写符号名，另一侧给 AOB。
    constexpr ExeFunction(HookInfo dx11, HookInfo dx12)
        : info_{dx11, dx12} {}

    // --- 取地址 ---
    FnPtr Get() const noexcept {
        void* p = cached_.load(std::memory_order_acquire);
        if (p) return reinterpret_cast<FnPtr>(p);
        p = Resolve();
        if (p) cached_.store(p, std::memory_order_release);
        return reinterpret_cast<FnPtr>(p);
    }

    void* Address() const noexcept { return reinterpret_cast<void*>(Get()); }
    bool IsAvailable() const noexcept { return Get() != nullptr; }
    explicit operator bool() const noexcept { return IsAvailable(); }

    const char* Label() const noexcept {
        return (Internal::ExeImage() == kHookImageExeDx12) ? Internal::LabelOf(info_.dx12) : Internal::LabelOf(info_.dx11);
    }

    // --- 调用 ---
    Ret operator()(Args... args) const {
        if (auto fn = Get()) {
            return fn(static_cast<Args>(args)...);
        }
        LogFail();
        if constexpr (!std::is_void_v<Ret>) {
            return Ret{};
        }
    }

    auto TryInvoke(Args... args) const -> std::optional<Ret>
        requires (!std::is_void_v<Ret>)
    {
        if (auto fn = Get()) {
            return std::make_optional<Ret>(fn(static_cast<Args>(args)...));
        }
        LogFail();
        return std::nullopt;
    }

    auto TryInvoke(Args... args) const -> bool
        requires (std::is_void_v<Ret>)
    {
        if (auto fn = Get()) {
            fn(static_cast<Args>(args)...);
            return true;
        }
        LogFail();
        return false;
    }

private:
    void LogFail() const noexcept {
        const HookInfo* which =
            (Internal::ExeImage() == kHookImageExeDx12) ? &info_.dx12 : &info_.dx11;
        Internal::LogResolveFailOnce(which, Internal::LabelOf(*which));
    }

    void* Resolve() const noexcept {
        const HookImageId image = Internal::ExeImage();
        if (image == kHookImageInvalid) return nullptr;
        return Internal::ResolveByInfo(
            image == kHookImageExeDx12 ? info_.dx12 : info_.dx11, image);
    }

    HookInfoExe info_;
    mutable std::atomic<void*> cached_{nullptr};
};

}  // namespace Core

// ============================================================================
// 便捷别名：Civ6SDK::ExeFunction<Sig>
// ============================================================================
template <typename Sig>
using ExeFunction = Core::ExeFunction<Sig>;

}  // namespace Civ6SDK