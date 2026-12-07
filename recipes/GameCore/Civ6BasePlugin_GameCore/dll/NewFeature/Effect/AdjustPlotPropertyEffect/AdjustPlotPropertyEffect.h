#pragma once

#include "HookAPI.h"

// EFFECT_ADJUST_PLOT_PROPERTY —— 按 SQL 的 Key/Amount 调整地块动态属性。
//
// 走 Loader 的 RegisterModifierEffect：插件只写 Initialize / Apply / Remove，
// 虚表、工厂对象、shared_ptr 控制块、注册表插入全部由 Loader 代做。
// subject 是 shared_ptr<IModifierObject>，经 IPlotInterface[0] 取到 Plot::Instance。
void AdjustPlotPropertyEffect_Init(HookAPI* api);
void AdjustPlotPropertyEffect_Shutdown();
