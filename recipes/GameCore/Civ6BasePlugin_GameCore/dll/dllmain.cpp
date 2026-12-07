// dllmain.cpp — GameCore 插件入口。
//
// 生命周期（docs/PLUGIN_GUIDE.md §3）：本插件在**进入对局**时加载，此时 GameCore.dll
// 早已加载完毕、pdata 表也建好了——所以这里没有、也不需要任何"等 GameCore 就绪"的
// 代际回调（旧版用的 RegisterGameCoreReady / RegisterGameCoreTeardown 已从 HookAPI.h 删除）。
// 退出对局/回主菜单时整个 GameCore 映像连同本插件一起卸载，Loader 按 owner 自动回滚
// 钩子、脚本登记与消息订阅，因此 OnUnload 保持空实现。
//
// 每个模块的 Init 都自带"解析失败即降级"的保护：单个目标找不到只会关掉对应功能，
// 不影响其它模块，也不会让整个插件加载失败。
//
// 注意：ModConfig 不在这里。它是全局能力，由 Global 侧的
// RegisterGlobalScript 注册 —— 那个入口的语义就是"注册全局可用的接口"，
// loader 会把它挂到每一个脚本环境（主菜单 / 对局 gameplay / 对局 UI）。
#include "pch.h"
#include "HookAPI.h"

#include "BugFix/GreatWorkOptimizer/GreatWorkOptimizer.h"
#include "BugFix/GreatWorkTypeLookup/GreatWorkTypeLookup.h"
#include "BugFix/GreatWorkModifierAttach/GreatWorkModifierAttach.h"
#include "BugFix/GreatWorkPreserve/GreatWorkPreserve.h"
#include "BugFix/InitUnitReturn/InitUnitReturn.h"
#include "BugFix/GreatWorkYieldStack/GreatWorkYieldStack.h"
#include "BugFix/UnitDamageCap/UnitDamageCap.h"
#include "BugFix/TerrainTypeRefresh/TerrainTypeRefresh.h"
#include "BugFix/PeaceOnElimination/PeaceOnElimination.h"
#include "NewFeature/LuaAPI/GreatWorkAPI/GreatWorkAPI.h"
#include "NewFeature/LuaAPI/ModifierManagerAPI/ModifierManagerAPI.h"
#include "NewFeature/LuaAPI/UnitLevelAPI/UnitLevelAPI.h"
#include "NewFeature/LuaAPI/GovernorAPI/GovernorAPI.h"
#include "NewFeature/LuaAPI/PlotAPI/PlotAPI.h"
#include "Civ6SDK/Core/Init.h"
#include "Civ6SDK/GameCore/Effects/Objects.h"

#include "NewFeature/Requirement/PlayerPropertyMatches.h"
#include "NewFeature/Requirement/PlotRouteTypeMatches.h"
#include "NewFeature/Requirement/SmokeRequirement.h"
#include "NewFeature/Effect/AdjustPlotPropertyEffect/AdjustPlotPropertyEffect.h"
#include "NewFeature/Effect/TriggerEventEffect/TriggerEventEffect.h"

extern "C" __declspec(dllexport) int OnLoad(HookContext* ctx) {
	// ABI 防御必须最先做（docs/PLUGIN_GUIDE.md §3.1）
	if (!HookContext_IsCompatible(ctx)) {
		return 0;
	}
	HookAPI* api = HookAPI_Resolve(ctx);
	// 主依赖：所有模块共用的取址/钩子入口 + Lua 表构造入口
	// （GreatWorkAPI / ModifierManagerAPI 会无条件用后者，缺一个就是空指针调用）。
	if (!HookAPI_RequireAll(api,
			&HookAPI::Log,
			&HookAPI::ResolveByName,
			// ResolveByPattern 不再要求：GameCore 侧的 AOB 兜底表（GameCoreAobs.h）已删除，
			// 函数定位全部走符号名 + Loader 的 SymbolMatch。
			&HookAPI::ResolveByRva,
			&HookAPI::ResolveByRvaEx,
			&HookAPI::MakeHash,
			&HookAPI::InstallHook,
			&HookAPI::GetPlayer,
			&HookAPI::RegisterGameCoreScriptForGamePlay,
			&HookAPI::RegisterGameCoreScriptForUI,
			&HookAPI::PushLuaMethods,
			&HookAPI::LuaNewGlobalTable,
			&HookAPI::LuaCreateTable,
			&HookAPI::LuaPushCFunctionField,
			&HookAPI::LuaSetField,
			&HookAPI::LuaSetTable,
			&HookAPI::LuaNext,
			&HookAPI::LuaObjLen,
			&HookAPI::LuaRawGetI,
			&HookAPI::LuaPushFString,
			&HookAPI::LuaPushInteger,
			&HookAPI::LuaPushBoolean,
			&HookAPI::LuaPop)) {
		return 0;
	}

	// Civ6SDK 只做一件事：把 api 存起来，让 GameCoreFunction / ExeFunction 能按需解析。
	// 不解析任何符号、不分配内存，放在最前面没有副作用。
	Civ6SDK::Init(api);

	api->Log("%s", "Civ6BasePlugin_GameCore: OnLoad");

	// ---- BugFix ----
	GreatWorkOptimizer_Init(api);
	GreatWorkTypeLookup_Init(api);
	GreatWorkYieldStack_Init(api);
	GreatWorkPreserve_Init(api);
	GreatWorkModifierAttach_Init(api);
	InitUnitReturn_Init(api);
	UnitDamageCap_Init(api);
	// TerrainTypeRefresh 与 Global 侧的 TerrainRebake 是一对：前者补发地形状态事件让
	// 引擎重建 3D 地形，后者负责把重建结果对上目标格。两边必须同时开、同时关。
	//
	// 现在 Global 侧的 TerrainRebake_Init 已注释（那边 resolveFn 的 RVA 在 DX12 下
	// 落在别的函数中段），这边也必须一起停：只留补发事件会在没有配套处理的情况下
	// 触发整块地形重建，崩溃栈正好落在 Synthesis::Allocator::LocalAlloc 的 1MB 分配上。
	//
	// 恢复时两处一并放开。
	// TerrainTypeRefresh_Init(api);
	PeaceOnElimination_Init(api);

	// ---- NewFeature / LuaAPI ----
	GreatWorkAPI_Init(api);
	ModifierManagerAPI_Init(api);
	UnitLevelAPI_Init(api);
	GovernorAPI_Init(api);
	PlotAPI_Init(api);

	// ---- NewFeature / Requirement + Effect ----
	// 两个自定义 Requirement + 两个自定义 Effect。互不依赖，任一失败不影响其它。
	//
	// 冒烟桩（REQUIREMENT_SMOKE_ALWAYS_MET / _NOT_MET）停用：它们只是验证
	// RegisterRequirement 通路能走通的测试桩，没有实际游戏语义，注册进全局
	// Requirement 表反而多出两个无意义条目。代码保留在 SmokeRequirement.cpp，
	// 恢复时把下面两行放开。
	CustomRequirement_InitPlayerProperty(api);
	CustomRequirement_InitPlotRoute(api);
	// CustomRequirement_InitSmoke(api);
	AdjustPlotPropertyEffect_Init(api);
	TriggerEventEffect_Init(api);

	api->Log("%s", "Civ6BasePlugin_GameCore: loaded");
	return 1;
}

extern "C" __declspec(dllexport) void OnUnload() {
	// 钩子/脚本登记由 Loader 按 owner 统一回收；这里只断引用，避免 detour 跳回已卸载模块。
	GreatWorkOptimizer_Shutdown();
	GreatWorkTypeLookup_Shutdown();
	GreatWorkYieldStack_Shutdown();
	GreatWorkPreserve_Shutdown();
	GreatWorkModifierAttach_Shutdown();
	InitUnitReturn_Shutdown();
	UnitDamageCap_Shutdown();
	// TerrainTypeRefresh_Shutdown();   // 与上面的 _Init 一同停用
	PeaceOnElimination_Shutdown();
	GreatWorkAPI_Shutdown();
	ModifierManagerAPI_Shutdown();
	UnitLevelAPI_Shutdown();
	GovernorAPI_Shutdown();
	PlotAPI_Shutdown();
	CustomRequirement_ShutdownPlayerProperty();
	CustomRequirement_ShutdownPlotRoute();
	// CustomRequirement_ShutdownSmoke();   // 与上面的 _InitSmoke 一同停用
	AdjustPlotPropertyEffect_Shutdown();
	TriggerEventEffect_Shutdown();
}

BOOL APIENTRY DllMain(HMODULE, DWORD, LPVOID) {
	return TRUE;
}