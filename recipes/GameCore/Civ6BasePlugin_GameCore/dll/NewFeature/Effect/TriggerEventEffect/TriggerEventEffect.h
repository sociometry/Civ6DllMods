#pragma once

struct HookAPI;

// TriggerEventEffect —— 用 Loader 的 RegisterModifierEffect 注册自定义 Effect。
//
// ---------------------------------------------------------------------------
// 它做什么
// ---------------------------------------------------------------------------
// 注册 EFFECT_TRIGGER_EVENT_BY_ID。SQL 里给 Modifier 配上 EventName / Args /
// Target 三个参数，modifier 生效时向 Lua 的 GameEvents 投递一次事件。
//
//   Initialize: 从 EffectParameters 抄出 EventName / Args / Target
//   Apply     : 展开 Args 里的变量，投递 GameEvents[EventName].Call
//   Remove    : 空操作 —— Apply 不改游戏状态，没有要撤销的东西
//
// ---------------------------------------------------------------------------
// Args 支持变量
// ---------------------------------------------------------------------------
// Args 是逗号分隔的表达式，元素可以是整数或下列变量：
//
//   $iPlayer$   当前实体的玩家 ID（PlayerTypes）
//   $iX$        当前地块的 x 坐标
//   $iY$        当前地块的 y 坐标
//
// 变量在 Apply 时才展开 —— 这些值只有拿到实体才知道，而 Initialize 拿到的
// EffectParameters 是引擎栈对象，返回即失效，所以那里只存 Args 原文。
// 取不到的变量按 0 处理：事件照发，不让整个 effect 失败。
//
// 例：Args = "11,$iX$,$iY$" 投递时得到 args = {11, x, y}
//
// ---------------------------------------------------------------------------
// 谁负责什么（这次改造的重点）
// ---------------------------------------------------------------------------
// 改造前本模块自己做了整套逆向工作：解析 return_0 / operator_new /
// Registry::GetTypes、扫描控制块 vtable、建 32 槽虚表、手写工厂对象。
// 那些是"把 effect 接进引擎"的机制，与 effect 干什么无关。
//
// 现在全部交给 Loader 的 RegisterModifierEffect，本模块只剩：
//
//   一个对象结构体（+0x00 是 Loader 写的 vtable，之后是插件私有数据）
//   三个回调
//   一行 desc 装配
//
// Loader 代做：vtable、RTTI、工厂对象、shared_ptr 控制块、注册表插入。
//
// 回调坐在 effect 虚表的 [5]/[6] 上（引擎真正调用的位置），收到的是
// shared_ptr<IModifierObject> const&，**不是**实体指针 —— 原版里"QI + 尾调用
// 槽 12/13"只是部分 effect 族的写法，不是通用契约（AdjustImprovementProperty
// 就没有转发器，且转发会丢 run）。
//
// 要实体就自己 QueryInterface：本模块按接口 GUID 探测 IPlayer / IPlot，
// 不依赖具体类的结构体布局（各类的 id 偏移互不相同）。
//
// ---------------------------------------------------------------------------
// 为什么不自己写 Remove
// ---------------------------------------------------------------------------
// 引擎**会**调用 Remove（DynamicModifier::RemoveEffect 里有两处调用点，
// 两条分支都以 call [m_Effect + 0x30] 结束）。原版改状态的 effect 用它做
// Apply 的逆运算（AdjustUnitProperty::Remove 就是减去 Apply 加的量）。
//
// 本 effect 只发通知，不改任何游戏状态，所以 Remove 恒返回 true。
// 若将来改成有状态的，这里必须补逆运算，否则错误会累积。
void TriggerEventEffect_Init(HookAPI* api);
void TriggerEventEffect_Shutdown();
