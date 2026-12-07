// PeaceOnElimination.cpp
// 玩家被消灭时补发「战争状态改变」信号 —— 让和平类 requirement 恢复刷新。
//
// ---------------------------------------------------------------------------
// 一句话
// ---------------------------------------------------------------------------
// 原版在「玩家出局」这条路上只改了战争状态数据（SetAtWar NO_WAR），却漏发了
// 那条唯一能通知 requirement 的信号；本模块把它补上，参数与「手动和谈」
// 逐字节一致。
//
// ---------------------------------------------------------------------------
// 缺陷链
// ---------------------------------------------------------------------------
//   玩家 Y 出局
//     -> GameCore::Player::Diplomacy::OnPlayerDestroyed(this = X 的 Diplomacy,
//                                                       a2 = Y)      RVA 0x2AB490
//          DiplomaticRelations::SetAtWar(X, Y, NO_WAR)               RVA 0x1D3870
//          ClearPromiseData(Y) / ClearLastPromiseData(Y) / ClearIncursionData(Y)
//          【没有 Dispatch】
//
//   而 requirement 的状态是缓存值（SimpleRequirement::this+0x68），只有
//   Test() / SetState() / Invalidate() / ForceState() 会改它。和平类
//   requirement 的刷新入口全部挂在「战争状态改变」信号上：
//
//     Game::Signals + 0xCD8
//       ProtoSignal<void(Player::Instance*, Player::Instance*)>
//       -> Requirements::PlayerIsAtPeace::OnWarDeclared              RVA 0x96F400
//       -> Requirements::PlayerIsAtPeaceWithAllMajors::OnWarDeclared RVA 0x96F4E0
//       -> 另有 11 个同族 requirement（PlayerIsAtWar / PlayerDeclaredWar /
//          PlayerAtWarWithNeighbor / CityOwnerAllyIsAtWar / ...）
//
//   全二进制只有一个派发点：
//
//     Player::Diplomacy::IndividualMakePeaceWith                      RVA 0x2A7000
//       0x2A7848: Signals[0xCD8].Dispatch(X 实例, Y 实例)
//
//   于是「击败对手结束战争」这条路上，数据变成了和平，缓存却永远是旧的。
//   用户看到的就是：REQUIREMENT_PLAYER_IS_AT_PEACE_WITH_ALL_MAJORS 不刷新，
//   必须再跟某个 AI 正式签一次和平才会变。
//
//   而且 requirement 状态是**进存档的**（vtable[56] GetState 写、vtable[64]
//   ForceState 读），所以被污染的对局读档后依旧是错的。
//
// ---------------------------------------------------------------------------
// 修法
// ---------------------------------------------------------------------------
// InstallHook 包住 Diplomacy::OnPlayerDestroyed：
//   1) 先调原函数 —— SetAtWar(NO_WAR) 与三条 Clear* 照常执行，语义不变；
//   2) 原函数自己会因 a2 == 本方实例 提前返回（自己消失，不是和解），
//      这种情况不补发；
//   3) 否则 Signals[0xCD8].Dispatch(本方实例, 被消灭实例)。
//
// 参数顺序取自 IndividualMakePeaceWith 的反编译：
//     Dispatch(this: &Signals[0xCD8], a2: this[144]/*本方*/, a3: 对方)
//
// ---------------------------------------------------------------------------
// 为什么不需要自己遍历 requirement
// ---------------------------------------------------------------------------
// 每个 requirement handler 都自带过滤：
//
//   PlayerIsAtPeaceWithAllMajors::OnWarDeclared(this, a, b)
//     v = 自己绑定的玩家实例
//     if ((v == *a || v == *b) && this+0x1C) SetState(Test())
//
// 所以一次派发只会重算「这两个玩家」名下的实例，别人的实例一个字节都不动。
// 这也正是为什么不能用「遍历 GetAllRequirements + 全局 Invalidate」那种做法 ——
// 那个才会误伤。
//
// ---------------------------------------------------------------------------
// 关于 +0xCD8 里的 AI 订阅者
// ---------------------------------------------------------------------------
// 订阅者不只是 requirement，还有 AI::Diplomatic 的 lambda，它转发到
// AI::Diplomatic::MakePeaceWith（RVA 0x433B40）：
//     DiplomaticState::Trigger(state, 1)
//     AI::Military::EndOperationsAgainst(pid)
//
// 也就是说每次有玩家出局，AI 会额外收到一次「与该玩家谈和」。这是**正确**
// 的：那个玩家已经死了，AI 终止对他的军事行动本来就该发生，原版只是漏了。
// 唯一"新增"的可见影响是 AI 外交状态机多一次 peace 触发，方向与既成事实一致。
//
// 线程模型：全部在游戏主线程。

#include "pch.h"
#include "HookAPI.h"
#include "PeaceOnElimination.h"
#include "../../Common/GameCoreResolve.h"

#include <cstdint>
#include <cstring>

namespace {

// ---------------------------------------------------------------------------
// 目标：Diplomacy::OnPlayerDestroyed
//   void __fastcall (Diplomacy* this, Player::Instance* destroyed)
// ---------------------------------------------------------------------------
constexpr HookInfo kTargetOnPlayerDestroyed = HookName("?OnPlayerDestroyed@Diplomacy@Player@GameCore@@AEAAXPEAVInstance@23@@Z");

// ---------------------------------------------------------------------------
// 依赖：Game::Instance::Edit()  —— 返回 ms_pkCurrentGame（RVA 0x951580）
//   48 8B 05 rel32 C3 | 14 字节 CC 填充 | 48 8D 05 rel32 C3
// 两个 thunk 相邻，AOB 把后面的 14 字节填充一起写死，才能在 .text 内唯一。
// ---------------------------------------------------------------------------
constexpr HookInfo kTargetGameEdit = HookName("?Edit@Instance@Game@GameCore@@SAAEAV123@XZ");

// ---------------------------------------------------------------------------
// 依赖：Signals[0xCD8].Dispatch(Player::Instance*, Player::Instance*)
//
// 【符号库里为什么挂着 Unit/Plot 的名字】
// MSVC 的 ICF（相同代码折叠）把多个 ProtoSignal<...>::Dispatch 实例化合成了
// 同一份机器码 —— 函数体只走 ProtoSignal 自身的环形链表，与信号签名无关。
// 于是「二参 Player 版」没有独立符号，和谈点的 call 直接落到
// 0x1CF540，而该地址在符号库里记的名字是 Unit/Plot 那一份。
// 这不是笔误：值是从和谈点 0x2A7867 的 rel32 反解出来、并核对过 AOB 的。
//
// 正确性不受影响：Dispatch 只用 rcx（信号对象本身）取环；rcx 由本模块按
// &Signals[0xCD8] 传进去，参数类型只影响 rdx/r8 的解释，而这里两者都是
// Player::Instance*，与和谈点逐字节一致。
// ---------------------------------------------------------------------------
constexpr HookInfo kTargetDispatch = HookName("?Dispatch@?$ProtoSignal@$$A6AXPEBVInstance@Unit@GameCore@@PEBV1Plot@Map@3@@ZU?$CollectorDefault@X@SignalBase@Message@3@@SignalBase@Message@GameCore@@QEAAXPEBVInstance@Unit@4@PEBV5Plot@Map@4@@Z");

// ---------------------------------------------------------------------------
// Game::Instance 里信号块的偏移，以及「战争状态改变」信号在该块内的偏移。
// 两者都直接取自 IndividualMakePeaceWith @ 0x2A7848 的指令：
//   mov rax, cs:?ms_pkCurrentGame  ; mov rcx, [rax+280h] ; add rcx, 0CD8h
// ---------------------------------------------------------------------------
constexpr size_t kGameOffsetSignals = 0x280;
constexpr size_t kSignalsOffsetWarStateChanged = 0xCD8;

// Diplomacy::OnPlayerDestroyed 里本的实例指针偏移：
//   mov rax, [rcx+90h]      ; 本方 Player::Instance*
//   cmp rdx, rax / jz ret   ; a2 == 本方 -> 直接返回
constexpr size_t kDiplomacyOffsetOwner = 0x90;

// ---------------------------------------------------------------------------
// 函数指针
// ---------------------------------------------------------------------------
typedef void(__fastcall* OnPlayerDestroyedFn)(void* self, void* destroyed);
typedef void*(__fastcall* GameEditFn)();
typedef void(__fastcall* DispatchFn)(void* signal, void* a2, void* a3);

HookAPI* g_api = nullptr;

OnPlayerDestroyedFn g_origOnPlayerDestroyed = nullptr;
GameEditFn           g_gameEdit = nullptr;
DispatchFn           g_dispatch = nullptr;

long g_dispatchCount = 0;

// ---------------------------------------------------------------------------
// Detour
// ---------------------------------------------------------------------------
void __fastcall Hook_OnPlayerDestroyed(void* self, void* destroyed) {
	if (!g_origOnPlayerDestroyed) return;

	g_origOnPlayerDestroyed(self, destroyed);

	// 原函数在 a2 == 本方实例 时直接返回（自己消失，不是和解），别补发。
	if (!self || !destroyed) return;
	void* owner = nullptr;
	std::memcpy(&owner,
		static_cast<const uint8_t*>(self) + kDiplomacyOffsetOwner, sizeof(owner));
	if (!owner || destroyed == owner) return;

	// 依赖不全就安静降级：战争状态数据已经改好了，只是 requirement 仍旧不刷新，
	// 与修复前的行为完全一致，不会让游戏出错。
	if (!g_gameEdit || !g_dispatch) return;

	void* game = g_gameEdit();
	if (!game) return;
	void* signals = nullptr;
	std::memcpy(&signals,
		static_cast<const uint8_t*>(game) + kGameOffsetSignals, sizeof(signals));
	if (!signals) return;

	void* signal = static_cast<uint8_t*>(signals) + kSignalsOffsetWarStateChanged;

	// 与 IndividualMakePeaceWith 的调用形态一致：本方实例先，对方实例后。
	g_dispatch(signal, owner, destroyed);

	++g_dispatchCount;
	if (g_api && g_api->IsDebugLogEnabled() && (g_dispatchCount & 0x1F) == 1) {
		g_api->Log("[PeaceOnElimination] dispatched war-state-changed (owner=%d, destroyed=%d) [total=%ld]",
			*reinterpret_cast<const int*>(static_cast<const uint8_t*>(owner) + 0xD8),
			*reinterpret_cast<const int*>(static_cast<const uint8_t*>(destroyed) + 0xD8),
			g_dispatchCount);
	}
}

} // namespace

void PeaceOnElimination_Init(HookAPI* api) {
	if (!api) return;
	g_api = api;

	g_origOnPlayerDestroyed = nullptr;
	g_gameEdit = nullptr;
	g_dispatch = nullptr;

	// 依赖先解析完。任何一个缺失都直接放弃 —— 绝不装一个会崩的钩子。
	g_gameEdit = gc::ResolveVerified<GameEditFn>(api, kHookImageGameCoreXP2,
		kTargetGameEdit, nullptr, 0, "PeaceOnElimination/Game::Instance::Edit");
	g_dispatch = gc::ResolveVerified<DispatchFn>(api, kHookImageGameCoreXP2,
		kTargetDispatch, nullptr, 0, "PeaceOnElimination/Signals[0xCD8]::Dispatch");

	if (!g_gameEdit || !g_dispatch) {
		api->Log("%s", "[PeaceOnElimination] signal dependencies incomplete - "
			"peace requirements keep their original (no-refresh) behaviour");
		return;
	}

	void* target = gc::ResolveVerified<void*>(api, kHookImageGameCoreXP2,
		kTargetOnPlayerDestroyed, nullptr, 0, "PeaceOnElimination/OnPlayerDestroyed");
	if (!target) {
		api->Log("%s", "[PeaceOnElimination] OnPlayerDestroyed unresolved - skipped");
		return;
	}

	void* original = nullptr;
	if (!api->InstallHook(target, reinterpret_cast<void*>(&Hook_OnPlayerDestroyed), &original)) {
		api->Log("%s", "[PeaceOnElimination] InstallHook failed");
		return;
	}
	g_origOnPlayerDestroyed = reinterpret_cast<OnPlayerDestroyedFn>(original);

	api->Log("[PeaceOnElimination] hooked OnPlayerDestroyed at %p; war-state-changed "
		"signal is now re-dispatched when a player is eliminated", target);
}

void PeaceOnElimination_Shutdown() {
	// 钩子由 Loader 按 owner 自动摘除；这里只断引用，避免 detour 跳回已卸载模块。
	g_origOnPlayerDestroyed = nullptr;
	g_gameEdit = nullptr;
	g_dispatch = nullptr;
	g_api = nullptr;
}