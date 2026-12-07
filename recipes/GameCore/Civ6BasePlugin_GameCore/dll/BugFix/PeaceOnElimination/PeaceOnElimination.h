#pragma once

struct HookAPI;

// PeaceOnElimination —— 玩家被消灭时补发「战争状态改变」信号（BugFix 分类）
//
// ---------------------------------------------------------------------------
// 缺陷
// ---------------------------------------------------------------------------
// 玩家 Y 被消灭（征服 / 其它出局条件）时，每个存活玩家 X 的
// Player::Diplomacy 都会收到 OnPlayerDestroyed(Y)：
//
//   GameCore::Player::Diplomacy::OnPlayerDestroyed（RVA 0x2AB490）
//     DiplomaticRelations::SetAtWar(X, Y, NO_WAR)   <- 战争状态被改成"和平"
//     ClearPromiseData(Y) / ClearLastPromiseData(Y) / ClearIncursionData(Y)
//
// **它到此为止，不发任何信号。**
//
// 而 requirement 的状态是缓存值（SimpleRequirement::this+0x68），只有
// Test() / SetState() / Invalidate() / ForceState() 会动它。和平类
// requirement 的全部刷新入口都挂在「战争状态改变」信号上：
//
//   Game::Signals + 0xCD8 —— ProtoSignal<void(Player::Instance*, Player::Instance*)>
//     -> Requirements::PlayerIsAtPeace::OnWarDeclared
//     -> Requirements::PlayerIsAtPeaceWithAllMajors::OnWarDeclared
//     -> （另有 11 个同族 requirement）
//
// 全二进制**只有一个**派发点：
//
//   Player::Diplomacy::IndividualMakePeaceWith（RVA 0x2A7000）
//     0x2A7848: Game::Signals[0xCD8].Dispatch(本方实例, 对方实例)
//
// 于是用户看到的现象：**用击败对手的方式结束战争，requirement 不刷新**；
// 只有走「手动和谈」才会刷新。典型受害者
// REQUIREMENT_PLAYER_IS_AT_PEACE_WITH_ALL_MAJORS —— 明明所有主要文明都
// 已经不在战争状态，勾选却一直是 false，直到和某个 AI 正式签一次和平。
//
// 更糟的是 requirement 状态**是进存档的**（vtable[56] GetState 存、
// vtable[64] ForceState 读），所以已经被污染的对局读档后依然是错的。
//
// ---------------------------------------------------------------------------
// 修法：在 OnPlayerDestroyed 之后补发同一信号
// ---------------------------------------------------------------------------
// hook GameCore::Player::Diplomacy::OnPlayerDestroyed：
//   1) 调原函数（让 SetAtWar(NO_WAR) 与三条 Clear* 照常执行）；
//   2) 原函数因 a2 == 本方实例 提前返回时不补发（那是自己消失，不是和解）；
//   3) 否则以 (本方实例, 被消灭实例) 补发 Game::Signals[0xCD8].Dispatch(...)。
//
// 【为什么这就是"和谈"该有的语义】
// IndividualMakePeaceWith 在 SetAtWar(NO_WAR) 之后做的唯一一件相关的事，
// 就是这条 Dispatch。本模块补的正是那一步 —— 参数顺序、参数个数、目标
// 信号槽全部与它逐字节一致（本方实例先、对方实例后）。
//
// 【为什么不会误伤别的玩家】
// requirement 的 handler 自带过滤：
//
//   Requirements::PlayerIsAtPeaceWithAllMajors::OnWarDeclared
//     if (自己绑定的玩家 == 信号里的 a 或 b) 才 SetState(Test())
//
// 所以一次派发只会重算「这两个玩家」名下的 requirement 实例，其余实例
// 一个字节都不动。不需要自己遍历 requirement 容器。
//
// 【副作用：AI 外交链也会收到】
// +0xCD8 的订阅者里还有 AI::Diplomatic 的 lambda，它转发到
// AI::Diplomatic::MakePeaceWith -> DiplomaticState::Trigger(1) +
// AI::Military::EndOperationsAgainst(...)。也就是说每次有玩家出局，
// AI 会额外收到一次"与该玩家谈和"的通知。
// 这是**可接受且方向正确**的：那个玩家已经死了，AI 终止对他的军事行动
// 本来就是应当发生的事；原版漏了这一步，只是和平类 requirement 受害最明显。
//
// 线程模型：全部在游戏主线程。
void PeaceOnElimination_Init(HookAPI* api);
void PeaceOnElimination_Shutdown();
