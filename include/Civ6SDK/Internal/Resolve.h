#pragma once
// ============================================================================
// Civ6SDK/Internal/Resolve.h
//
// 【内部】符号解析机制。使用方不应直接引用本文件。
//
// 对外只需要 Civ6SDK::Init(api)（见 Core/Init.h）。
// ============================================================================

#include <atomic>
#include <cstdint>

#include "HookAPI.h"

namespace Civ6SDK {

namespace Core {

// HookAPI 指针的存放点。
//
// 定义放在这里（而不是 Core/Init.h）是必须的：GameCoreFunction.h 只 include
// 本文件，如果 Api() 在那里只有声明，任何"用了 GameCoreFunction 但没 include
// Init.h"的 TU 都会产生一个外部引用，链接期报 LNK2001。
// 函数内静态变量在 C++ 里跨 TU 唯一，所以放头文件不会产生多份。
inline std::atomic<HookAPI*>& ApiSlot() noexcept {
    static std::atomic<HookAPI*> p{nullptr};
    return p;
}

inline HookAPI* Api() noexcept {
    return ApiSlot().load(std::memory_order_acquire);
}

}  // namespace Core

namespace Internal {

// ---------------------------------------------------------------------------
// 映像探测
//
// GameCore 只可能是一个（Base / XP1 / XP2）；结果缓存，只探测一次。
// ---------------------------------------------------------------------------
enum class GameCoreFlavor { Unknown, Base, XP1, XP2 };

inline GameCoreFlavor DetectGameCore() {
    HookAPI* api = Core::Api();
    if (!api || !api->GetImageInfo) return GameCoreFlavor::Unknown;
    HookImageInfo info{};
    info.structSize = sizeof(HookImageInfo);
    if (api->GetImageInfo(kHookImageGameCoreXP2, &info)) return GameCoreFlavor::XP2;
    info = HookImageInfo{};
    info.structSize = sizeof(HookImageInfo);
    if (api->GetImageInfo(kHookImageGameCoreXP1, &info)) return GameCoreFlavor::XP1;
    info = HookImageInfo{};
    info.structSize = sizeof(HookImageInfo);
    if (api->GetImageInfo(kHookImageGameCoreBase, &info)) return GameCoreFlavor::Base;
    return GameCoreFlavor::Unknown;
}

inline HookImageId GameCoreImage() {
    static const HookImageId cached = [] {
        switch (DetectGameCore()) {
            case GameCoreFlavor::XP2:  return kHookImageGameCoreXP2;
            case GameCoreFlavor::XP1:  return kHookImageGameCoreXP1;
            case GameCoreFlavor::Base: return kHookImageGameCoreBase;
            default:                   return kHookImageInvalid;
        }
    }();
    return cached;
}

inline HookImageId ExeImage() {
    static const HookImageId cached = [] {
        HookAPI* api = Core::Api();
        if (!api || !api->GetImageInfo) return kHookImageInvalid;
        HookImageInfo info{};
        info.structSize = sizeof(HookImageInfo);
        if (api->GetImageInfo(kHookImageExeDx11, &info)) return kHookImageExeDx11;
        info = HookImageInfo{};
        info.structSize = sizeof(HookImageInfo);
        if (api->GetImageInfo(kHookImageExeDx12, &info)) return kHookImageExeDx12;
        return kHookImageInvalid;
    }();
    return cached;
}

// ---------------------------------------------------------------------------
// 解析
// ---------------------------------------------------------------------------
inline void* ResolveByInfo(const HookInfo& info, HookImageId image) {
    HookAPI* api = Core::Api();
    if (!api || image == kHookImageInvalid) return nullptr;
    return ResolveByHookInfo(api, image, info);
}

// ---------------------------------------------------------------------------
// HookInfo 里取可读标签
//
// u 是 union，必须按 kind 分支 —— 把 rva 当 char* 用会直接崩。
// ---------------------------------------------------------------------------
inline const char* LabelOf(const HookInfo& info) {
    switch (info.kind) {
        case kHookInfoName:   return (info.u.name && *info.u.name) ? info.u.name : "(name)";
        case kHookInfoVTable: return (info.u.vtable.vtableName && *info.u.vtable.vtableName)
                                     ? info.u.vtable.vtableName : "(vtable)";
        case kHookInfoRva:    return "(rva)";
        default:              return "(unknown)";
    }
}

// ---------------------------------------------------------------------------
// 每个符号只报一次解析失败（按 HookInfo 地址去重）
// ---------------------------------------------------------------------------
inline void LogResolveFailOnce(const HookInfo* key, const char* label) {
    struct Seen { const HookInfo* key; };
    static constexpr int kMax = 128;
    static Seen seen[kMax]{};
    static std::atomic<int> count{0};

    const int n = count.load(std::memory_order_acquire);
    for (int i = 0; i < n && i < kMax; ++i) {
        if (seen[i].key == key) return;
    }
    const int slot = count.fetch_add(1, std::memory_order_acq_rel);
    if (slot < kMax) seen[slot].key = key;

    HookAPI* api = Core::Api();
    if (api && api->Log) {
        api->Log("[Civ6SDK] resolve failed: %s", label ? label : "(null)");
    }
}

}  // namespace Internal
}  // namespace Civ6SDK
