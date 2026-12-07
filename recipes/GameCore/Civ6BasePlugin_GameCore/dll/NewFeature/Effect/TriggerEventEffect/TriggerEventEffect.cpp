// TriggerEventEffect.cpp
// 用 Loader 的 RegisterModifierEffect 注册自定义 Effect —— 插件只写三个回调。
//
// 完整取证见 TriggerEventEffect.h 与 docs/HANDOFF_EffectTemplate.md。

#include "pch.h"
#include "HookAPI.h"
#include "TriggerEventEffect.h"

#include "Civ6SDK/Common/Guid.h"
#include "Civ6SDK/GameCore/Effects/Interfaces.h"
#include "Civ6SDK/GameCore/Effects/ModifierDefinition.h"
#include "Civ6SDK/GameCore/Effects/ModifierObject.h"
#include "Civ6SDK/GameCore/Entities/Plot.h"

#include <cstdint>
#include <cstdio>
#include <cstring>
#include <cstdlib>

namespace {

HookAPI* g_api = nullptr;
long     g_applyCount = 0;

// ===========================================================================
// 对象
//
// +0x00 的 vtable 由 Loader 写，插件只读。+0x08 之后全是插件私有。
// Args 保留原文，因为 $iX$ / $iY$ 这类变量要到 Apply 拿到实体才能展开。
// ===========================================================================
struct TriggerEffectObject {
	void**   vtable;          // +0x00  Loader 写，不要动
	int32_t  target;          // +0x08
	uint32_t argCount;        // +0x0C
	char     eventName[64];   // +0x10
	char     argsExpr[192];   // +0x50
};
static_assert(offsetof(TriggerEffectObject, target) == 0x08, "Loader 只碰 +0x00，其余归插件");

constexpr int kMaxArgs = 8;

struct EventPayload {
	int32_t run;
	int32_t target;
	int32_t argCount;
	int32_t args[kMaxArgs];
};
EventPayload g_payload{};

// ===========================================================================
// 参数读取 —— 全部走 Civ6SDK，不再自己算 ArgumentDefinition 的步长与字段偏移
//
// EffectParameters 是引擎栈对象，+0x08 是 IModifierDefinition*；后者的虚表槽 9
// 返回参数表。SDK 把这一串封成 FindArgument / GetString。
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
constexpr int kMaxEvents = 8;
char g_registeredNames[kMaxEvents][64]{};
int  g_registeredCount = 0;

// 往 Lua 栈压参数：run, target, args...
int __cdecl PushEventArgs(void* L, const void* payload) {
	if (!g_api || !payload) return 0;
	const auto* pl = static_cast<const EventPayload*>(payload);
	g_api->LuaPushInteger(L, static_cast<int>(pl->run));
	g_api->LuaPushInteger(L, static_cast<int>(pl->target));
	int n = 2;
	for (int i = 0; i < pl->argCount && i < kMaxArgs; ++i) {
		g_api->LuaPushInteger(L, static_cast<int>(pl->args[i]));
		++n;
	}
	return n;
}

bool EnsureEventRegistered(const char* name) {
	if (!name || !*name) return false;
	if (!g_api || !g_api->RegisterGameEvent) return false;
	for (int i = 0; i < g_registeredCount; ++i) {
		if (strcmp(g_registeredNames[i], name) == 0) return true;
	}
	if (g_registeredCount >= kMaxEvents) return false;
	if (!g_api->RegisterGameEvent(name, &PushEventArgs)) return false;
	strncpy_s(g_registeredNames[g_registeredCount], name, _TRUNCATE);
	g_registeredNames[g_registeredCount][63] = 0;
	++g_registeredCount;
	if (g_api->IsDebugLogEnabled()) {
		g_api->Log("[TriggerEventEffect] RegisterGameEvent(%s) -> ok", name);
	}
	return true;
}

// ===========================================================================
// 实体取值：$iPlayer$ / $iX$ / $iY$
//
// 这些值只有拿到实体才知道，所以放在 Apply 而不是 Initialize ——
// Initialize 的 params 是栈对象，返回即失效，只存 args 原文。
// 取不到时按 0 处理：事件照发，不让整个 effect 失败。
//
// 【转换在 Loader 里做】本模块在 RegisterModifierEffect 时声明了两个 GUID，
// Loader 进 Apply 之前已经把 QI 做完，这里拿到的 subjects 就是结果：
//
//   subjects[0]  kPlotInterface    -> IPlotInterface*，取 [0] GetPlot()
//   subjects[1]  kPlayerInterface  -> IPlayerInterface*，取 [2] GetPlayerId()
//
// 挂在 ImprovementModifiers 上时两个都命中；挂在 TraitModifiers 上时
// subject 是 Objects::Player，没有 IPlotInterface，subjects[0].iface 就是 nullptr。
// ===========================================================================
struct EntityValues {
	int32_t player = 0;
	int32_t x = 0;
	int32_t y = 0;
};

void ResolveEntityValues(const ModifierSubjects* subjects, EntityValues& out) {
	if (!subjects) return;

	// 玩家 id：任何带 IPlayerInterface 的 subject（Player / Improvement / City / Unit…）
	if (subjects->count > 1 && subjects->values[1].iface) {
		auto* iface = static_cast<const GameEffects::IPlayerInterface*>(subjects->values[1].iface);
		out.player = static_cast<int32_t>(iface->GetPlayerId());
	}

	// 地块：IPlotInterface[0] = GetPlot() -> Plot::Instance*
	if (subjects->count > 0 && subjects->values[0].iface) {
		auto* iface = static_cast<const GameEffects::IPlotInterface*>(subjects->values[0].iface);
		if (auto* plot = iface->GetPlot()) {
			out.x = plot->GetX();
			out.y = plot->GetY();
		}
	}
}

// 日志用：把命中情况压成 "PI" 这样两位（P=Plot 命中, I=Player 命中）。
// 调试挂载点问题时一眼就能看出"这个 subject 到底响应了哪几个接口"。
const char* DescribeHits(const ModifierSubjects* subjects) {
	static char buf[16];
	if (!subjects) return "(null)";
	uint32_t n = 0;
	for (uint32_t i = 0; i < subjects->count && i < HOOK_MAX_SUBJECTS && n < sizeof(buf) - 1; ++i) {
		buf[n++] = subjects->values[i].iface ? ('0' + static_cast<char>(i % 10)) : '-';
	}
	buf[n] = 0;
	return n ? buf : "(none)";
}

// ===========================================================================
// Initialize：把 SQL 参数抄进对象（params 是栈对象，返回即失效）
// ===========================================================================
bool __fastcall Trigger_Initialize(void* self, const void* params) {
	auto* obj = static_cast<TriggerEffectObject*>(self);
	if (!obj) return false;

	obj->target = 0;
	obj->argCount = 0;
	obj->eventName[0] = 0;
	obj->argsExpr[0] = 0;

	GetStringArg(params, "EventName", obj->eventName, sizeof(obj->eventName));

	char targetBuf[32]{};
	if (GetStringArg(params, "Target", targetBuf, sizeof(targetBuf))) {
		if (strcmp(targetBuf, "Player") == 0) obj->target = 1;
		else if (strcmp(targetBuf, "Team") == 0) obj->target = 2;
		else if (strcmp(targetBuf, "Game") == 0) obj->target = 3;
	}

	// Args 存原文：$iPlayer$ 这类变量要等 Apply 拿到实体才能展开。
	GetStringArg(params, "Args", obj->argsExpr, sizeof(obj->argsExpr));

	if (g_api && g_api->IsDebugLogEnabled()) {
		g_api->Log("[TriggerEventEffect] Initialize self=%p event='%s' args='%s' target=%d",
			self, obj->eventName[0] ? obj->eventName : "(none)",
			obj->argsExpr[0] ? obj->argsExpr : "", obj->target);
	}
	return true;
}

// 把 "11,22,$iX$" 这样的表达式展开成整数数组。
// 支持 $iPlayer$ / $iX$ / $iY$（大小写不敏感，也接受 ${...}）。
int ExpandArgs(const char* expr, const EntityValues& vals, int32_t* out, int maxOut) {
	if (!expr || !*expr) return 0;
	int n = 0;
	const char* q = expr;
	while (*q && n < maxOut) {
		while (*q == ' ' || *q == ',' || *q == '\t') ++q;
		if (!*q) break;

		if (*q == '$') {
			++q;
			char name[32]{};
			int len = 0;
			if (*q == '{') ++q;
			while (*q && *q != '$' && *q != '}' && *q != ',' && len < 31) name[len++] = *q++;
			if (*q == '$') ++q;
			else if (*q == '}') ++q;
			name[len] = 0;

			int v = 0;
			if (_stricmp(name, "iPlayer") == 0) v = vals.player;
			else if (_stricmp(name, "iX") == 0) v = vals.x;
			else if (_stricmp(name, "iY") == 0) v = vals.y;
			else if (g_api && g_api->IsDebugLogEnabled()) {
				g_api->Log("[TriggerEventEffect] unknown arg variable '$%s$' -> 0", name);
			}
			out[n++] = v;
			continue;
		}

		char* endp = nullptr;
		const long v = strtol(q, &endp, 10);
		if (endp == q) break;
		out[n++] = static_cast<int32_t>(v);
		q = endp;
	}
	return n;
}

bool __fastcall Trigger_Apply(void* self, const ModifierSubjects* subjects, int run) {
	auto* obj = static_cast<TriggerEffectObject*>(self);
	if (!obj) return false;

	++g_applyCount;

	// 只有真的写了 $xxx$ 才去读 —— 纯数字参数的调用点不该付这个成本。
	EntityValues vals;
	if (obj->argsExpr[0] && std::strchr(obj->argsExpr, '$')) {
		ResolveEntityValues(subjects, vals);
	}

	const int argCount = ExpandArgs(obj->argsExpr, vals, g_payload.args, kMaxArgs);
	g_payload.run = run;
	g_payload.target = obj->target;
	g_payload.argCount = argCount;

	bool delivered = false;
	if (obj->eventName[0] && EnsureEventRegistered(obj->eventName) && g_api->TriggerGameEvent) {
		delivered = g_api->TriggerGameEvent(obj->eventName, &g_payload);
	}

	if (g_api && g_api->IsDebugLogEnabled()) {
		g_api->Log("[TriggerEventEffect] Apply #%ld event='%s' run=%d target=%d player=%d xy=(%d,%d) args=%d hits=%s -> %s",
			g_applyCount, obj->eventName[0] ? obj->eventName : "(none)", run,
			obj->target, vals.player, vals.x, vals.y, argCount,
			DescribeHits(subjects),
			delivered ? "delivered" : "FAILED");
	}
	return delivered;
}

bool __fastcall Trigger_Remove(void* self, const ModifierSubjects* subjects, int run) {
	// 纯通知型 effect：Apply 不改游戏状态，所以没有要撤销的东西。
	// 若将来改成有状态的，这里必须写逆运算。
	if (g_api && g_api->IsDebugLogEnabled()) {
		g_api->Log("[TriggerEventEffect] Remove self=%p run=%d hits=%s",
			self, run, DescribeHits(subjects));
	}
	return true;
}

}  // namespace

// ===========================================================================
// 对外
// ===========================================================================
void TriggerEventEffect_Init(HookAPI* api) {
	if (!api) return;
	g_api = api;

	if (!api->RegisterModifierEffect) {
		api->Log("%s", "[TriggerEventEffect] RegisterModifierEffect unavailable - effect NOT registered");
		return;
	}
	if (!api->RegisterGameEvent || !api->TriggerGameEvent) {
		api->Log("%s", "[TriggerEventEffect] GameEvent API unavailable - events will not fire");
	}

	static ModifierEffectDesc desc{};
	desc.structSize = sizeof(ModifierEffectDesc);
	desc.typeName   = "EFFECT_TRIGGER_EVENT_BY_ID";
	desc.objectSize = sizeof(TriggerEffectObject);
	// Loader 在进 Apply 之前会把这两个 GUID 都 QI 一遍，结果按这个顺序交回来。
	// 顺序即契约：ResolveEntityValues 里按 values[0]=Plot / values[1]=Player 取用。
	desc.subjectCount = 2;
	desc.subjects[0].guid = &Civ6SDK::Guids::kPlotInterface;
	desc.subjects[1].guid = &Civ6SDK::Guids::kPlayerInterface;

	desc.Initialize = &Trigger_Initialize;
	desc.Apply      = &Trigger_Apply;
	desc.Remove     = &Trigger_Remove;
	// 本对象全是 int / 定长字符数组，没有需要析构的资源 —— 显式置空表明这是有意的，
	// 不是漏写。将来若加了 std::string 之类成员，必须换成真正的析构函数。
	desc.Destroy    = nullptr;

	if (!api->RegisterModifierEffect(&desc)) {
		api->Log("%s", "[TriggerEventEffect] RegisterModifierEffect failed");
		return;
	}
	api->Log("%s", "[TriggerEventEffect] registration OK (EFFECT_TRIGGER_EVENT_BY_ID)");
}

void TriggerEventEffect_Shutdown() {
	// 工厂与对象由引擎 / Loader 在 GameCore 拆卸时回收；本模块无主动撤销。
	g_api = nullptr;
}
