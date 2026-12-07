// PlotRouteTypeMatches.cpp
// REQUIREMENT_PLOT_ROUTE_TYPE_MATCHES —— 按地块道路类型匹配。
//
// 走 Loader 的 RegisterRequirement（新模板）：插件只写参数解析 + 判断。
// 工厂虚表、实例虚表、shared_ptr 控制块、注册表插入全部由 Loader 代做。
//
// 判定：地块 +0x47 存的是 route 类型下标（有符号字节），与 SQL 里 RouteType 名字
// 解析出的下标比较。0 = Met、1 = NotMet —— 由引擎按 def 的 IsInverse 决定是否取反，
// 这里一律按「0 = Met」直写。
//
// 刷新：SetRouteType 改了道路之后主动 Invalidate，否则要等到下一次自然重算。

#include "pch.h"
#include "PlotRouteTypeMatches.h"

#include "Civ6SDK/Common/Guid.h"
#include "Civ6SDK/GameCore/Effects/Interfaces.h"
#include "Civ6SDK/Core/GameCoreFunction.h"
#include "Civ6SDK/GameCore/Effects/Requirements.h"
#include "Civ6SDK/GameCore/Entities/Plot.h"

#include <cstdint>
#include <cstring>
#include <string>

namespace {

HookAPI* g_api = nullptr;

// Plot::Instance 里 route 类型的位置（有符号字节）。
constexpr int kPlotRouteOffset = 0x47;
// Loader 把私有数据放在实例 +0xA8 起（sizeof(SimpleRequirement)）。
constexpr size_t kStateOffset = 0xA8;

// 插件私有状态：SQL 里 RouteType 解析出的下标。
struct RouteState {
	int32_t routeIndex;   // -1 = 未解析出来，永远不匹配
};

RouteState* StateOf(void* self) {
	return reinterpret_cast<RouteState*>(static_cast<uint8_t*>(self) + kStateOffset);
}

using GameEffects::RequirementParameters;

// Route::Definition 的名字在 +0x40 的 std::string 里（heap / SSO 两种存法）。
// 独立成函数：MSVC 不允许在需要 C++ 对象展开的函数里用 __try。
const char* RouteDefinitionName(void* entry) {
	if (!entry) return nullptr;
	auto* s = static_cast<char*>(entry) + 0x40;
	__try {
		const size_t cap = *reinterpret_cast<size_t*>(s + 24);
		const char* p = (cap >= 0x10) ? *reinterpret_cast<const char* const*>(s) : s;
		if (p && p[0]) return p;
	} __except (EXCEPTION_EXECUTE_HANDLER) {
	}
	return nullptr;
}

// 名字 → RouteTypes 下标。优先问引擎的活定义表（mod 增删/重排道路后下标仍然对得上），
// 拿不到时退回四条原版道路的固定顺序。
int RouteTypeIndexFromName(const char* name) {
	if (!name || !*name) return -1;

	using GetDefinitionsFn = void*(__cdecl*)();
	static Civ6SDK::GameCoreFunction<GetDefinitionsFn> getDefinitions{
		"?GetRouteDefinitions@Definitions@GameCore@@YAAEBV?$DefinitionCollectionWithTypeIndex@VRoute@Definition@GameCore@@@Definition@2@XZ", 0x7D17A0};

	if (getDefinitions.IsAvailable()) {
		if (void* defs = getDefinitions()) {
			auto** span = reinterpret_cast<void**>(defs);
			void** begin = static_cast<void**>(span[0]);
			void** end = static_cast<void**>(span[1]);
			if (begin && end && end > begin && (end - begin) <= 4096) {
				for (void** it = begin; it != end; ++it) {
					const char* entryName = RouteDefinitionName(*it);
					if (entryName && std::strcmp(entryName, name) == 0) {
						const ptrdiff_t index = it - begin;
						return index <= 127 ? static_cast<int>(index) : -1;
					}
				}
			}
		}
	}

	static const char* const kVanilla[] = {
		"ROUTE_ANCIENT_ROAD", "ROUTE_MEDIEVAL_ROAD",
		"ROUTE_INDUSTRIAL_ROAD", "ROUTE_MODERN_ROAD",
	};
	for (int i = 0; i < 4; ++i) {
		if (std::strcmp(name, kVanilla[i]) == 0) return i;
	}
	return -1;
}

// 槽 [21]：Initialize 在第一次 Test 之前调用。
bool Initialize(void* self, const void* params) {
	RouteState* state = StateOf(self);
	state->routeIndex = -1;

	std::string routeType;
	if (static_cast<const RequirementParameters*>(params)->GetString("RouteType", routeType)) {
		state->routeIndex = RouteTypeIndexFromName(routeType.c_str());
	}
	if (g_api) {
		g_api->Log("PlotRouteTypeMatches: Initialize req=%p RouteType=%s index=%d",
			self, routeType.empty() ? "(none)" : routeType.c_str(), state->routeIndex);
	}
	return true;
}

// 槽 [22]：0 = Met、1 = NotMet。
int Evaluate(void* self) {
	const RouteState* state = StateOf(self);
	if (state->routeIndex < 0) return 1;

	// subject 上下文在基类 +0x40（第三个 shared_ptr 的对象指针）。
	void* context = *reinterpret_cast<void**>(static_cast<uint8_t*>(self) + 0x40);
	if (!context) return 1;

	auto** vt = *reinterpret_cast<void***>(context);
	if (!vt || !vt[2]) return 1;
	using QueryInterfaceFn = void*(__fastcall*)(void*, const void*, bool);
	void* qi = reinterpret_cast<QueryInterfaceFn>(vt[2])(context, &Civ6SDK::Guids::kPlotInterface, true);
	if (!qi || qi == reinterpret_cast<void*>(8)) return 1;

	auto* plot = reinterpret_cast<const GameEffects::IPlotInterface*>(static_cast<uint8_t*>(qi) - 8)->GetPlot();
	if (!plot) return 1;

	const int actual = static_cast<int8_t>(*reinterpret_cast<int8_t*>(
		reinterpret_cast<uint8_t*>(plot) + kPlotRouteOffset));
	return actual == state->routeIndex ? 0 : 1;
}

const RequirementDesc kPlotRoute{
	sizeof(RequirementDesc),
	"REQUIREMENT_PLOT_ROUTE_TYPE_MATCHES",
	static_cast<uint32_t>(sizeof(RouteState)),
	0,
	&Initialize,
	&Evaluate,
	nullptr,
};

}  // namespace

void CustomRequirement_InitPlotRoute(HookAPI* api) {
	if (!api) return;
	g_api = api;
	if (!api->RegisterRequirement) {
		api->Log("PlotRouteTypeMatches: loader has no RegisterRequirement (runtime too old)");
		return;
	}
	api->RegisterRequirement(&kPlotRoute);
}

void CustomRequirement_ShutdownPlotRoute() {
	g_api = nullptr;
}