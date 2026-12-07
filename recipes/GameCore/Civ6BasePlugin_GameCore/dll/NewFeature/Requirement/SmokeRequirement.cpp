// SmokeRequirement.cpp
// REQUIREMENT_SMOKE_ALWAYS_MET / _NOT_MET —— 走 Loader 的 RegisterRequirement。
//
// 插件这一侧只剩三样东西：类型名、参数解析、判断结果。
// 工厂虚表、实例虚表、shared_ptr 控制块、注册表插入、生命周期全部由 Loader 代做
// （契约见 HookAPI.h 的 RequirementDesc）。
//
// 两个模块的差异**只在 SQL 参数**（RequirementArguments 的 Met=1 / Met=0），
// 回调是同一份 —— 这正是新模板想要的样子。

#include "pch.h"
#include "SmokeRequirement.h"

#include "Civ6SDK/GameCore/Effects/Requirements.h"  // RequirementParameters

#include <cstdint>
#include <cstring>
#include <string>

namespace {

HookAPI* g_api = nullptr;

// 插件私有数据。Loader 保证它从实例 +0xA8 开始（基类 sizeof(SimpleRequirement) = 0xA8），
// 长度由 desc.objectSize 声明，Create 时已清零。
struct SmokeState {
	int32_t metState;   // 0 = Met，1 = NotMet
};

constexpr size_t kStateOffset = 0xA8;

SmokeState* StateOf(void* self) {
	return reinterpret_cast<SmokeState*>(static_cast<uint8_t*>(self) + kStateOffset);
}

// ---- 读 SQL 参数 —— 走 Civ6SDK 的 RequirementParameters，与 Effect 一致 ----
// 不再自己算 ArgumentDefinition 的步长与字段偏移（对照 TriggerEventEffect /
// AdjustPlotProperty 的 GetStringArg）。SDK 内部经 IRequirementDefinition[3] 取参数表、
// 遍历 ArgumentDefinition，只读拷贝，不构造 / 不释放引擎 string。
using GameEffects::RequirementParameters;

bool GetStringArg(const void* paramsRaw, const char* name, char* out, size_t outSize) {
	if (!paramsRaw || !name || !out || outSize == 0) return false;
	const auto* params = static_cast<const RequirementParameters*>(paramsRaw);
	std::string value;
	if (!params->GetString(name, value) || value.empty()) return false;
	strncpy_s(out, outSize, value.c_str(), _TRUNCATE);
	return true;
}

// 槽 [21]：Initialize 在第一次 Test 之前调用，params 只在本次调用期间有效。
bool Initialize(void* self, const void* params) {
	SmokeState* state = StateOf(self);
	state->metState = 0;   // 默认 Met：SQL 没写参数时也能跑通

	char value[32]{};
	if (GetStringArg(params, "Met", value, sizeof(value))) {
		// Met=0 / Met=false 表示这个 requirement 永远不满足（阴性对照用）
		const bool met = !(value[0] == '0' || value[0] == 'f' || value[0] == 'F');
		state->metState = met ? 0 : 1;
	} else if (g_api) {
		g_api->Log("CustomRequirement: smoke Met 参数没读到（req=%p），按 Met 处理", self);
	}
	if (g_api) {
		g_api->Log("CustomRequirement: smoke Initialize req=%p metState=%d", self, state->metState);
	}
	return true;
}

// 槽 [22]：返回 RequirementState。0 = Met、1 = NotMet，取反由引擎按 def 的 IsInverse 做。
int Evaluate(void* self) {
	return StateOf(self)->metState;
}

const RequirementDesc kAlwaysMet{
	sizeof(RequirementDesc),
	"REQUIREMENT_SMOKE_ALWAYS_MET",
	static_cast<uint32_t>(sizeof(SmokeState)),
	0,
	&Initialize,
	&Evaluate,
	nullptr,
};

const RequirementDesc kAlwaysNotMet{
	sizeof(RequirementDesc),
	"REQUIREMENT_SMOKE_ALWAYS_NOT_MET",
	static_cast<uint32_t>(sizeof(SmokeState)),
	0,
	&Initialize,
	&Evaluate,
	nullptr,
};

}  // namespace

void CustomRequirement_InitSmoke(HookAPI* api) {
	if (!api) return;
	g_api = api;
	if (!api->RegisterRequirement) {
		api->Log("CustomRequirement: loader has no RegisterRequirement (runtime too old)");
		return;
	}
	api->RegisterRequirement(&kAlwaysMet);
	api->RegisterRequirement(&kAlwaysNotMet);
}

void CustomRequirement_ShutdownSmoke() {
	g_api = nullptr;
}
