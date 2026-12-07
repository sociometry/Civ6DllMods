// AdjustPlotProperty.cpp
// EFFECT_ADJUST_PLOT_PROPERTY —— 按 Key/Amount 调整地块动态属性。
//
// 走 Loader 的 RegisterModifierEffect，只写三个回调；虚表、工厂对象、shared_ptr
// 控制块、注册表插入全部由 Loader 代做。改造前的实现在本文件历史里，它需要：
//   · 克隆 AdjustUnitProperty 的 EffectFactory 虚表并替换 Create（为了换对象大小）
//   · 拿到 UnitEffect::Apply 的槽位、自己算 shared_ptr 控制块
//   · 自己 push 注册表、自己 operator_new 工厂对象
// 这些都是机制层细节，现在统一在 Loader 里，插件只剩业务。

#include "pch.h"
#include "AdjustPlotPropertyEffect.h"

#include "Civ6SDK/Common/Guid.h"
#include "Civ6SDK/GameCore/Effects/Interfaces.h"
#include "Civ6SDK/GameCore/Effects/ModifierDefinition.h"
#include "Civ6SDK/GameCore/Entities/Game/GameInstance.h"
#include "Civ6SDK/GameCore/Entities/Plot.h"

#include <cstdint>
#include <cstdlib>
#include <cstring>

namespace {

constexpr const char* kEffectTypeName = "EFFECT_ADJUST_PLOT_PROPERTY";

HookAPI* g_api = nullptr;

// ===========================================================================
// 对象
//
// +0x00 的 vtable 由 Loader 写；+0x08 起是插件私有数据。
// 全是定长标量，没有需要析构的资源（Destroy 传 nullptr）。
// ===========================================================================
struct AdjustPlotPropertyObject {
	void**   vtable;     // +0x00  Loader 写，不要动
	uint32_t keyHash;    // +0x08  SQL 里 Key 的哈希
	int32_t  amount;     // +0x0C  SQL 里 Amount
};

// ===========================================================================
// 参数读取 —— 走 Civ6SDK 的 EffectParameters，不再自己算 ArgumentDefinition 布局
// ===========================================================================
using GameEffects::EffectParameters;

bool GetStringArg(const void* paramsRaw, const char* name, char* out, size_t outSize) {
	if (!paramsRaw || !name || !out || outSize == 0) return false;
	const auto* params = static_cast<const EffectParameters*>(paramsRaw);
	std::string value;
	if (!params->GetString(name, value) || value.empty()) return false;
	strncpy_s(out, outSize, value.c_str(), _TRUNCATE);
	return true;
}

// ===========================================================================
// 地块取值
//
// 转换在 Loader 里做：注册时声明了 kPlotInterface，Loader 进 Apply 之前
// 已经把 QI 做完。这里拿到的 values[0].iface 就是 IPlotInterface 子对象。
// ===========================================================================
GameCore::Map::Plot::Instance* ResolvePlot(const ModifierSubjects* subjects) {
	if (!subjects || subjects->count < 1 || !subjects->values[0].iface) return nullptr;
	auto* iface = static_cast<const GameEffects::IPlotInterface*>(subjects->values[0].iface);
	return iface->GetPlot();
}

// ===========================================================================
// 业务：±delta
//
// 全部走 Civ6SDK：
//   Plot::Instance::EditDynamicProperties()   -> Data::TypedVariantKeyedContainer*
//   TypedVariantKeyedContainer::GetInt/SetInt -> 按 key 读写
//   Game::Instance::PlotPropertyChangedSignal -> 发变更通知
//
// 这三样以前都在本文件里手写偏移和虚表下标，现在不再出现任何 0x.. 或 vt[N]。
// ===========================================================================
bool AdjustPlotPropertyDelta(const ModifierSubjects* subjects, uint32_t keyHash, int delta) {
	auto* plot = ResolvePlot(subjects);
	if (!plot) {
		if (g_api && g_api->IsDebugLogEnabled()) {
			g_api->Log("AdjustPlotProperty: subject has no IPlotInterface (mount point is not "
				"plot-backed); key=%u skipped", keyHash);
		}
		return false;
	}

	auto* props = plot->EditDynamicProperties();
	if (!props) return false;

	const int oldValue = props->GetInt(keyHash);
	props->SetInt(keyHash, oldValue + delta);

	// 改完必须发一次变更通知，否则依赖该属性的 UI / 需求不会刷新。
	if (auto* game = GameCore::Game::Instance::Edit()) {
		if (auto* signal = game->GetPlotPropertyChangedSignal()) {
			const GameCore::PlotCoord coord = plot->GetLocation();
			signal->Dispatch(coord.x, coord.y, static_cast<int32_t>(keyHash), delta);
		}
	}

	if (g_api && g_api->IsDebugLogEnabled()) {
		g_api->Log("AdjustPlotProperty: plot=%p key=%u %d -> %d",
			static_cast<void*>(plot), keyHash, oldValue, oldValue + delta);
	}
	return true;
}


// ===========================================================================
// 三个回调
// ===========================================================================
bool __fastcall Adjust_Initialize(void* self, const void* params) {
	auto* obj = static_cast<AdjustPlotPropertyObject*>(self);
	if (!obj) return false;

	char key[64]{};
	char amount[32]{};
	// Initialize 要把 SQL 参数抄进对象 —— params 是栈对象，返回后即失效。
	if (!GetStringArg(params, "Key", key, sizeof(key))) {
		if (g_api) g_api->Log("AdjustPlotProperty: missing 'Key' argument");
		return false;
	}
	obj->keyHash = g_api && g_api->MakeHash ? g_api->MakeHash(key) : 0;
	if (!obj->keyHash) {
		if (g_api) g_api->Log("AdjustPlotProperty: MakeHash failed for '%s'", key);
		return false;
	}

	obj->amount = 0;
	if (GetStringArg(params, "Amount", amount, sizeof(amount))) {
		obj->amount = static_cast<int32_t>(strtol(amount, nullptr, 10));
	}

	if (g_api && g_api->IsDebugLogEnabled()) {
		g_api->Log("AdjustPlotProperty: Initialize self=%p key='%s' hash=%u amount=%d",
			self, key, obj->keyHash, obj->amount);
	}
	return true;
}

bool __fastcall Adjust_Apply(void* self, const ModifierSubjects* subjects, int /*run*/) {
	auto* obj = static_cast<AdjustPlotPropertyObject*>(self);
	if (!obj) return false;
	return AdjustPlotPropertyDelta(subjects, obj->keyHash, obj->amount);
}

bool __fastcall Adjust_Remove(void* self, const ModifierSubjects* subjects, int /*run*/) {
	auto* obj = static_cast<AdjustPlotPropertyObject*>(self);
	if (!obj) return false;
	// 撤销就是反向增量。
	return AdjustPlotPropertyDelta(subjects, obj->keyHash, -obj->amount);
}

// ===========================================================================
// 注册
// ===========================================================================
void DoRegister() {
	if (!g_api) return;
	if (!g_api->RegisterModifierEffect) {
		g_api->Log("%s", "AdjustPlotProperty: RegisterModifierEffect unavailable - effect NOT registered");
		return;
	}

	static ModifierEffectDesc desc{};
	desc.structSize = sizeof(ModifierEffectDesc);
	desc.typeName   = kEffectTypeName;
	desc.objectSize = sizeof(AdjustPlotPropertyObject);
	// 只要一个接口：IPlotInterface[0] = GetPlot()。
	// Loader 进 Apply 之前 QI 好，values[0].iface 为 nullptr 就说明挂载点不是地块类对象。
	desc.subjectCount = 1;
	desc.subjects[0].guid = &Civ6SDK::Guids::kPlotInterface;

	desc.Initialize = &Adjust_Initialize;
	desc.Apply      = &Adjust_Apply;
	desc.Remove     = &Adjust_Remove;
	// 对象只含 uint32/int32，没有需要析构的资源。
	desc.Destroy    = nullptr;

	if (!g_api->RegisterModifierEffect(&desc)) {
		g_api->Log("%s", "AdjustPlotProperty: RegisterModifierEffect failed");
		return;
	}
	g_api->Log("AdjustPlotProperty: %s registration OK", kEffectTypeName);
}

}  // namespace

void AdjustPlotPropertyEffect_Init(HookAPI* api) {
	if (!api) return;
	g_api = api;
	// 引擎符号全部由 Civ6SDK 按需解析（首次调用时），这里不需要任何地址。
	// 三个入口：
	//   Plot::Instance::EditDynamicProperties()   —— 0x5EF50
	//   Game::Instance::Edit()                    —— 0x951550
	//   PlotPropertyChangedSignal::Dispatch()     —— 0x1A460
	DoRegister();
}

void AdjustPlotPropertyEffect_Shutdown() {
	// 工厂与实例由引擎 / Loader 回收；本模块只断引用。
	g_api = nullptr;
}
