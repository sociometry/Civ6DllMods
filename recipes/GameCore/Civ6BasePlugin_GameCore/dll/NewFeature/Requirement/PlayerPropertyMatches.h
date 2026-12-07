#pragma once

// PlayerPropertyMatches —— REQUIREMENT_PLAYER_PROPERTY_MATCHES
//
// 按玩家动态属性阈值匹配：读取玩家的动态属性容器，比较某个 key 的值是否低于阈值。
// 装 4 个钩：PlotProperty OnInitialize / Test、玩家属性 Dispatch、Lua SetProperty。
//
// 实现方式：**旧模板**（借 donor 工厂的 Create + 克隆实例虚表 + detour 原生槽）。
// 新代码请照 SmokeRequirement.cpp 的写法走 Loader 的 RegisterRequirement。
// 迁移计划见 docs/DESIGN_RequirementRegistry.md §十一。

#include "HookAPI.h"

void CustomRequirement_InitPlayerProperty(HookAPI* api);
void CustomRequirement_ShutdownPlayerProperty();
