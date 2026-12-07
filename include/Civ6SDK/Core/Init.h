#pragma once
// ============================================================================
// Civ6SDK/Core/Init.h
//
// SDK 的唯一入口。插件 OnLoad 里调一次：
//
//   #include "Civ6SDK/Core/Init.h"
//
//   extern "C" __declspec(dllexport) int OnLoad(HookContext* ctx) {
//       HookAPI* api = HookAPI_Resolve(ctx);
//       Civ6SDK::Init(api);
//       ...
//   }
//
// 之后所有 GameCoreFunction / ExeFunction 都能自动解析。
// ============================================================================

#include <atomic>

#include "HookAPI.h"

#include "Civ6SDK/Internal/Resolve.h"

namespace Civ6SDK {

// ApiSlot() / Api() 定义在 Internal/Resolve.h —— 那里是它们的唯一归属，
// 因为 GameCoreFunction.h 在 include Init.h 之前就要用到 Api()。

// ---------------------------------------------------------------------------
// Init —— 注册 HookAPI。可重复调用（后一次覆盖前一次）。
// ---------------------------------------------------------------------------
inline void Init(HookAPI* api) noexcept {
    Core::ApiSlot().store(api, std::memory_order_release);
}

// ---------------------------------------------------------------------------
// 当前目标映像（只读，供日志/调试用）
// ---------------------------------------------------------------------------
inline HookImageId GameCoreImage() noexcept { return Internal::GameCoreImage(); }
inline HookImageId ExeImage() noexcept      { return Internal::ExeImage(); }

}  // namespace Civ6SDK
