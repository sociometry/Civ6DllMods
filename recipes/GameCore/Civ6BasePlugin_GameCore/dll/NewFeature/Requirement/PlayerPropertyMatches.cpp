// PlayerPropertyMatches.cpp
// REQUIREMENT_PLAYER_PROPERTY_MATCHES —— 按玩家动态属性阈值匹配。
//
// 走 Loader 的 RegisterRequirement（新模板）：插件只写参数解析 + 判断。
// 工厂虚表、实例虚表、shared_ptr 控制块、注册表插入全部由 Loader 代做。
//
// 判定：从 subject 上下文 QI 出 IPlayerInterface → Player::Instance → 动态属性容器，
// 按 key 取出值，与 SQL 里的 PropertyMinimum 比较。0 = Met、1 = NotMet。
//
// 刷新：玩家属性变化（Dispatch / Lua SetProperty）后主动 Invalidate，
// 否则要等下一次自然重算。

#include "pch.h"
#include "PlayerPropertyMatches.h"

#include "Civ6SDK/Common/Guid.h"
#include "Civ6SDK/Core/GameCoreFunction.h"
#include "Civ6SDK/GameCore/Effects/Interfaces.h"
#include "Civ6SDK/GameCore/Effects/Requirements.h"
#include "Civ6SDK/GameCore/Entities/Player.h"

#include <cstdint>
#include <cstring>
#include <string>

namespace {

HookAPI* g_api = nullptr;

// Player::Instance 里动态属性容器的位置。
constexpr int kPlayerPropsOffset = 0x518;
// 基类 subject 上下文（第三个 shared_ptr 的对象指针）。
constexpr int kOffModifierContext = 0x40;
// Loader 把私有数据放在实例 +0xA8 起。
constexpr size_t kStateOffset = 0xA8;

// 插件私有状态：SQL 里的 PropertyName 哈希与 PropertyMinimum。
struct PlayerPropState {
	uint32_t keyHash;
	int32_t  minimum;
};

PlayerPropState* StateOf(void* self) {
	return reinterpret_cast<PlayerPropState*>(static_cast<uint8_t*>(self) + kStateOffset);
}

using GameEffects::RequirementParameters;

// 属性容器：按 key 取 cell。
// 布局与取值语义照抄旧实现（属性 cell 的 type / flags / payload 偏移），
// 只把「怎么拿到容器」换成 SDK 的接口调用。
void* EditPlayerProperties(void* player) {
	if (!player) return nullptr;
	using FAutoEditFn = void*(__fastcall*)(void*);
	static Civ6SDK::GameCoreFunction<FAutoEditFn> fautoEdit{
		"FAutoVariable<Data::VariantMap,GameCore::Game::Instance>::edit", 0x72A920};
	if (!fautoEdit.IsAvailable()) return nullptr;
	return fautoEdit(static_cast<uint8_t*>(player) + kPlayerPropsOffset);
}

// 从 subject 上下文拿 Player::Instance。
void* TrackedPlayer(void* self) {
	void* context = *reinterpret_cast<void**>(static_cast<uint8_t*>(self) + kOffModifierContext);
	if (!context) return nullptr;

	auto** vt = *reinterpret_cast<void***>(context);
	if (!vt || !vt[2]) return nullptr;
	using QueryInterfaceFn = void*(__fastcall*)(void*, const void*, bool);
	void* qi = reinterpret_cast<QueryInterfaceFn>(vt[2])(context, &Civ6SDK::Guids::kPlayerInterface, true);
	if (!qi || qi == reinterpret_cast<void*>(8)) return nullptr;

	auto* iface = reinterpret_cast<const GameEffects::IPlayerInterface*>(
		static_cast<uint8_t*>(qi) - 8);
	return const_cast<GameCore::Player::Instance*>(iface->GetPlayer());
}

// 槽 [21]：Initialize 在第一次 Test 之前调用。
bool Initialize(void* self, const void* params) {
	PlayerPropState* state = StateOf(self);
	state->keyHash = 0;
	state->minimum = 0;

	const auto* p = static_cast<const RequirementParameters*>(params);
	std::string name;
	if (p->GetString("PropertyName", name) && !name.empty()) {
		state->keyHash = Civ6SDK::Core::Api()->MakeHash(name.c_str());
	}
	std::string minimum;
	if (p->GetString("PropertyMinimum", minimum) && !minimum.empty()) {
		state->minimum = std::atoi(minimum.c_str());
	}
	if (g_api) {
		g_api->Log("PlayerPropertyMatches: Initialize req=%p PropertyName=%s key=%08X minimum=%d",
			self, name.empty() ? "(none)" : name.c_str(), state->keyHash, state->minimum);
	}
	return state->keyHash != 0;
}

// 槽 [22]：0 = Met、1 = NotMet。
int Evaluate(void* self) {
	const PlayerPropState* state = StateOf(self);
	if (!state->keyHash) return 1;

	void* player = TrackedPlayer(self);
	if (!player) return 1;
	void* props = EditPlayerProperties(player);
	if (!props) return 1;

	uint16_t* cell = nullptr;
	if (auto** vt = *reinterpret_cast<void***>(props)) {
		using GetPropFn = uint16_t*(__fastcall*)(void*, uint32_t);
		if (vt[13]) cell = reinterpret_cast<GetPropFn>(vt[13])(props, state->keyHash);
	}
	if (!cell) return 1;

	const uint32_t flags = reinterpret_cast<uint32_t*>(cell)[5];
	const unsigned type = cell[0];
	constexpr LONG kScalarTypes = 3145774;
	bool below;
	if ((flags & 0x20000000u) != 0 || type > 0x15u || !_bittest(&kScalarTypes, static_cast<LONG>(type))) {
		// 非数值型：只看阈值正负（与旧实现一致）
		below = state->minimum > 0;
	} else {
		const int32_t value = static_cast<int32_t>(reinterpret_cast<uint32_t*>(cell)[2]);
		below = value < state->minimum;
	}
	return below ? 1 : 0;
}

const RequirementDesc kPlayerProp{
	sizeof(RequirementDesc),
	"REQUIREMENT_PLAYER_PROPERTY_MATCHES",
	static_cast<uint32_t>(sizeof(PlayerPropState)),
	0,
	&Initialize,
	&Evaluate,
	nullptr,
};

}  // namespace

void CustomRequirement_InitPlayerProperty(HookAPI* api) {
	if (!api) return;
	g_api = api;
	if (!api->RegisterRequirement) {
		api->Log("PlayerPropertyMatches: loader has no RegisterRequirement (runtime too old)");
		return;
	}
	api->RegisterRequirement(&kPlayerProp);
}

void CustomRequirement_ShutdownPlayerProperty() {
	g_api = nullptr;
}
