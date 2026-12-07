#pragma once

// SmokeRequirement —— REQUIREMENT_SMOKE_ALWAYS_MET / _NOT_MET
//
// 走 Loader 的 RegisterRequirement（新模板）：插件只给「类型名 + 两个回调 + objectSize」。
// 两个 requirement 共用同一份回调，差异只在 SQL 的 RequirementArguments：Met=1 / Met=0。
// 不依赖任何游戏数据，也不装钩。
//
// 这是「新增一个 requirement」的参考实现，见 docs/DESIGN_RequirementRegistry.md §十。

#include "HookAPI.h"

void CustomRequirement_InitSmoke(HookAPI* api);
void CustomRequirement_ShutdownSmoke();
