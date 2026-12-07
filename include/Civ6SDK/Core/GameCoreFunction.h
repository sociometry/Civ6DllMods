#pragma once
// ============================================================================
// Civ6SDK/Core/GameCoreFunction.h
//
// 官方 GameCore 函数的绑定对象。
//
// 一个声明 = 符号名 + RVA，首次使用时解析并缓存。
// 第三个位置曾接受 AOB 特征串，现在**已被忽略**（函数定位与消歧内化进了 loader 的匹配阶段，
// HookInfo 里也没有 aob 字段）。为兼容既有调用点，参数保留但不再参与任何判断。
// 提供三种调用方式：
//
//   kFn(a, b)              直接调，零样板（解析失败时打一次告警 + 返回默认值）
//   kFn.TryInvoke(a, b)    需要区分「真的返回 0」和「没解析到」
//   kFn.IsAvailable()      前置自检；kFn.Address() 用于 InstallHook
//
// 关于 TryInvoke 的返回类型：
//   非 void  -> std::optional<Ret>，nullopt 专指解析失败
//   void     -> bool，true 表示确实执行了
// 两者用 C++20 requires 分支实现 —— 因为 std::optional<void> 是非法的，
// if constexpr 改不了函数签名，救不了。
// ============================================================================

#include <atomic>
#include <optional>
#include <type_traits>
#include <utility>

#include "Civ6SDK/Internal/Resolve.h"

namespace Civ6SDK {
namespace Core {

template <typename Sig>
class GameCoreFunction;

template <typename Ret, typename... Args>
class GameCoreFunction<Ret(__fastcall*)(Args...)> {
public:
    using FnPtr = Ret(__fastcall*)(Args...);

    // 符号名 + RVA（RVA 仅在符号解析失败时兜底）。历史上这里还有第二个 const char*
    // 位置收 AOB 特征串，现已彻底移除：函数定位与消歧都由 loader 的匹配阶段完成。
    constexpr GameCoreFunction(const char* symbol, uintptr_t rva = 0)
        : info_(HookName(symbol)), rvaFallback_(rva) {}

    constexpr GameCoreFunction(HookInfo info, uintptr_t rva = 0)
        : info_(info), rvaFallback_(rva) {}

    // ---- 取地址 ----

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

    // 符号名 / RVA 的原始描述，供日志与自检使用
    const char* Label() const noexcept { return Internal::LabelOf(info_); }
    const HookInfo& Info() const noexcept { return info_; }

    // ---- 调用 ----

    // 直接调：解析失败 → 告警一次 + 返回默认值
    Ret operator()(Args... args) const {
        if (auto fn = Get()) {
            return fn(static_cast<Args>(args)...);
        }
        Internal::LogResolveFailOnce(&info_, Label());
        if constexpr (!std::is_void_v<Ret>) {
            return Ret{};
        }
    }

    // 非 void：返回 optional，nullopt = 没解析到
    auto TryInvoke(Args... args) const -> std::optional<Ret>
        requires (!std::is_void_v<Ret>)
    {
        if (auto fn = Get()) {
            return std::make_optional<Ret>(fn(static_cast<Args>(args)...));
        }
        Internal::LogResolveFailOnce(&info_, Label());
        return std::nullopt;
    }

    // void：返回 bool，true = 确实执行了
    auto TryInvoke(Args... args) const -> bool
        requires (std::is_void_v<Ret>)
    {
        if (auto fn = Get()) {
            fn(static_cast<Args>(args)...);
            return true;
        }
        Internal::LogResolveFailOnce(&info_, Label());
        return false;
    }

private:
    void* Resolve() const noexcept {
        const HookImageId image = Internal::GameCoreImage();
        if (image == kHookImageInvalid) return nullptr;
        void* p = Internal::ResolveByInfo(info_, image);
        if (p) return p;
        // 符号名失败时，最后才用 RVA（且只在这一个映像里可信）
        if (rvaFallback_ != 0) {
            HookAPI* api = Core::Api();
            if (api && api->ResolveByRva) {
                return api->ResolveByRva(image, rvaFallback_);
            }
        }
        return nullptr;
    }

    HookInfo  info_;
    uintptr_t rvaFallback_;
    mutable std::atomic<void*> cached_{nullptr};
};

}  // namespace Core

// ============================================================================
// 便捷别名：Civ6SDK::GameCoreFunction<Sig>
// ============================================================================
template <typename Sig>
using GameCoreFunction = Core::GameCoreFunction<Sig>;

}  // namespace Civ6SDK