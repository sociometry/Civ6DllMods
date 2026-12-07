#pragma once
// ============================================================================
// Civ6SDK/Exe/Symbols/Terrain.h
//
// 主程序地形层绑定。
//
// ============================================================================
// 为什么是空的
// ============================================================================
// Terrain 符号在 exe 侧不存在（DX11 与 DX12 的 symdb 里都是 0 个）。
// 地形相关逻辑全在 GameCore 的 GameCore::Map::Plot 里，不在主程序。
//
// 若确实需要主程序侧的地形/渲染数据，那是 Graphics 层的职责，
// 见 Exe/Symbols/Graphics.h 里关于"两端符号不可复用"的说明。
// ============================================================================

#include "Civ6SDK/Core/ExeFunction.h"

namespace Civ6SDK {
namespace Exe {
namespace Terrain {

// 暂无。地形逻辑请用 GameCore/Entities/Plot.h。

}  // namespace Terrain
}  // namespace Exe
}  // namespace Civ6SDK
