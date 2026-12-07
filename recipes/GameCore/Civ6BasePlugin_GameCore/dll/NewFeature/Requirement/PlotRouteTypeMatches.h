#pragma once

// PlotRouteTypeMatches —— REQUIREMENT_PLOT_ROUTE_TYPE_MATCHES
//
// 按地块道路类型匹配：读取地块上的 route 字段，与 SQL 里给的 RouteType 比对。
// 装 3 个钩：Terrain TestPlot、PlotRequirement Test、SetRouteType。
//
// 实现方式：**旧模板**（借 donor 工厂的 Create + 克隆实例虚表 + detour 原生槽）。
// 新代码请照 SmokeRequirement.cpp 的写法走 Loader 的 RegisterRequirement。
// 迁移计划见 docs/DESIGN_RequirementRegistry.md §十一。

#include "HookAPI.h"

void CustomRequirement_InitPlotRoute(HookAPI* api);
void CustomRequirement_ShutdownPlotRoute();
