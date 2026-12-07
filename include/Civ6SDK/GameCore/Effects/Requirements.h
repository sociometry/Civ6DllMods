#pragma once
// ============================================================================
// Civ6SDK/GameCore/Effects/Requirements.h
//
// GameEffects::Requirements / RequirementSets —— 条件的运行时实例。
//
// ---------------------------------------------------------------------------
// 三层结构
// ---------------------------------------------------------------------------
//   SimpleRequirementDefinition   静态定义（SQL 的 REQUIREMENTS 行）
//   SimpleRequirement             运行时实例（挂在实体上，有状态）
//   SimpleRequirementSet          一组 requirement 的集合（AND / OR）
//
// RequirementSystem 是容器，这三个是被装的东西。
//
// ---------------------------------------------------------------------------
// IsMet 读缓存，不是实时算
// ---------------------------------------------------------------------------
// requirement 会缓存求值结果，状态变化时由引擎通过信号通知重算。
//
// 所以 IsMet() 慢半拍是正常现象 —— 这正是「用击败对手的方式回到和平
// 状态、req 不刷新」那个 bug 的根源：游戏状态变了，但没人通知重算。
//
// 修法是找到触发点主动通知，而不是反复读 IsMet 期望它自己变：
//   SimpleRequirement::Invalidate()          标记单个条件缓存失效
//   SimpleRequirementSet::RequirementChangedState(...)  通知集合重算
//
// ---------------------------------------------------------------------------
// mangled name 是从 symdb 抄的，不是猜的
// ---------------------------------------------------------------------------
// 本轮教训：同一个方法名，访问级别不同 mangled 就不同：
//
//   ?IsMet@...@@UEBA_NXZ     UEBA = public virtual const
//   ?IsMet@...@@QEBA_NXZ     QEBA = public 非虚 const   ← 猜错就是这个
//
//   ?SetState@...@@IEAAX...  IEAA = protected
//   ?Invalidate@...@@QEAA... QEAA = public 非虚
//
// 差了将来解析失败，而且 [W3] 不报警 —— 只有运行时才炸。
// 所以必须 tools/rva_to_symbol.exe -gamecore rva <RVA> 把 mangled 抄下来。
// ============================================================================

#include <cstdint>
#include <memory>
#include <string>
#include <vector>

#include "Civ6SDK/Core/GameCoreFunction.h"
#include "Civ6SDK/GameCore/Effects/ModifierDefinition.h"  // ArgumentDefinition / Internal 原语

namespace GameEffects {

class IModifierObject;
class IRequirement;
class IRequirementDefinition;
class IRequirementSet;
class IRequirementSetDefinition;
class RequirementParameters;
struct RequirementSetParameters;

// 条件求值状态。具体取值语义未完全取证。
enum RequirementState : std::int32_t {
    kRequirementStateUnknown = 0,
};

// ===========================================================================
// IRequirementDefinition —— requirement 的静态定义（SQL 的 REQUIREMENTS 行）
//
// 虚表槽位由 SimpleRequirementDefinition 的 vtable（RVA 0xAA4FE8）标定：
//   [1] GetName()      -> const std::string&
//   [2] GetTypeId()    -> uint32_t
//   [3] GetArguments() -> const ArgVector&   (lea rax,[rcx+30h])
// 这里只绑定读参数所需的 GetArguments；其余槽位需要时再补。
// ===========================================================================
class IRequirementDefinition {
public:
    // [3] GetArguments() -> 参数表。返回引擎容器，仅作不透明引用传递，
    // 不要当 std::vector 用（分配器不同）。
    const void* GetArguments() const noexcept {
        using Fn = const void*(__fastcall*)(const IRequirementDefinition*);
        auto fn = reinterpret_cast<Fn>(Civ6SDK::Internal::VTableSlot<3>(this));
        return fn ? fn(this) : nullptr;
    }
};

// ===========================================================================
// RequirementParameters —— requirement 工厂 Create 的入参
//
// 与 EffectParameters 对称（见 ModifierDefinition.h）。只在 Create / Initialize
// 期间有效（引擎栈对象，返回即析构）。
//
// 布局：+0x08 = IRequirementDefinition*（shared_ptr 的对象指针）。
// ⚠️ 不要持有它、不要把内部指针存进对象 —— 返回后全部失效，需要什么当场抄走。
// ===========================================================================
class RequirementParameters {
public:
    // +0x08  IRequirementDefinition*
    const IRequirementDefinition* GetDefinition() const noexcept {
        return Civ6SDK::Internal::MemberField<const IRequirementDefinition*, 0x08>(this);
    }

    // 参数表的迭代器区间。容器布局就是 {begin, end, capacity} 三指针，取前两个。
    struct ArgumentSpan {
        const ArgumentDefinition* begin;
        const ArgumentDefinition* end;
    };

    ArgumentSpan GetArguments() const noexcept {
        const IRequirementDefinition* def = GetDefinition();
        if (!def) return { nullptr, nullptr };
        const void* raw = def->GetArguments();
        if (!raw) return { nullptr, nullptr };
        struct Span { const ArgumentDefinition* b; const ArgumentDefinition* e; };
        const auto* s = static_cast<const Span*>(raw);
        return { s->b, s->e };
    }

    // 按名字找参数（大小写敏感，与 SQL 一致）。找不到返回 nullptr。
    const ArgumentDefinition* FindArgument(const char* name) const noexcept {
        if (!name) return nullptr;
        const ArgumentSpan span = GetArguments();
        for (const ArgumentDefinition* p = span.begin; p && p != span.end; ++p) {
            if (std::strcmp(p->name.c_str(), name) == 0) return p;
        }
        return nullptr;
    }

    // 便捷取值：找不到或为空返回 false，不写 out。
    // 只读引擎已有的 ArgumentDefinition.value 并拷贝，不构造引擎 string、不释放引擎堆。
    bool GetString(const char* name, std::string& out) const {
        const ArgumentDefinition* p = FindArgument(name);
        if (!p || p->value.empty()) return false;
        out = p->value;
        return true;
    }
};

namespace Requirements {

// ===========================================================================
// SimpleRequirement —— 单个条件的运行时实例
// ===========================================================================
class SimpleRequirement {
public:
    // 0x8EF260  bool Initialize(const RequirementParameters&)
    bool Initialize(const RequirementParameters& params) const {
        return Fn_Initialize()(this, &params);
    }

    // ---- 求值 ----

    // 0x8F2060  bool IsMet(void) const
    //
    // 读缓存。要强制重算见 Invalidate / SetState。
    bool IsMet() const { return Fn_IsMet()(this); }

    // 0x8F2B30  bool GetProgress(int& current, int& target) const
    bool GetProgress(int& current, int& target) const {
        return Fn_GetProgress()(this, &current, &target);
    }

    // ---- 缓存与状态 ----

    // 0x95C140  void Invalidate(void)
    //
    // 标记缓存失效，下次 IsMet 重算。比 SetState 温和，优先用它。
    void Invalidate() const { Fn_Invalidate()(this); }

    // 0x9755E0  void SetState(RequirementState, bool)     [protected]
    void SetState(RequirementState state, bool force) const {
        Fn_SetState2()(this, state, force);
    }

    // 0x975700  void SetState(bool)                        [protected]
    void SetState(bool met) const { Fn_SetState1()(this, met); }

    // ---- 生命周期 ----

    // 0x8F3030  void Activate(void)
    void Activate() const { Fn_Activate()(this); }

    // 0x8F3110  void Deactivate(void)
    void Deactivate() const { Fn_Deactivate()(this); }

    // 0x8F3390  bool IsActive(void) const
    bool IsActive() const { return Fn_IsActive()(this); }

    // ---- 关联 ----

    // 0x8F4E40  bool References(const shared_ptr<IModifierObject>&) const
    bool References(const std::shared_ptr<IModifierObject>& obj) const {
        return Fn_References()(this, &obj);
    }

    // 0x8D6450  const std::string& ToString(void) const
    //
    // 引擎返回 const 引用，这里按值返回 —— GameCoreFunction 解析失败时
    // 要返回默认值，引用类型会悬垂（局部临时对象的引用）。
    std::string ToString() const {
        // 引擎返回 const 引用；这里按值返回。
        // 不能直接用 Fn_ToString()(this) —— GameCoreFunction 解析失败时
        // 要返回 Ret{}，而引用类型的默认值会悬垂（C4172）。
        // 所以取裸函数指针自己处理失败路径。
        auto fn = Fn_ToString().Get();
        if (!fn) return std::string();
        return fn(this);
    }

private:
    using Self = const SimpleRequirement*;
    static Civ6SDK::GameCoreFunction<bool(__fastcall*)(Self, const RequirementParameters*)>&
    Fn_Initialize() {
        static Civ6SDK::GameCoreFunction<bool(__fastcall*)(Self, const RequirementParameters*)> f{
            "?Initialize@SimpleRequirement@Requirements@GameEffects@@UEAA_NAEBURequirementParameters@3@@Z", 0x8ef2a0 };
        return f;
    }
    static Civ6SDK::GameCoreFunction<bool(__fastcall*)(Self)>& Fn_IsMet() {
        static Civ6SDK::GameCoreFunction<bool(__fastcall*)(Self)> f{
            "?IsMet@SimpleRequirement@Requirements@GameEffects@@UEBA_NXZ", 0x8f20a0 };
        return f;
    }
    static Civ6SDK::GameCoreFunction<bool(__fastcall*)(Self, int*, int*)>& Fn_GetProgress() {
        static Civ6SDK::GameCoreFunction<bool(__fastcall*)(Self, int*, int*)> f{
            "?GetProgress@SimpleRequirement@Requirements@GameEffects@@UEBA_NAEAH0@Z", 0x8f2b70 };
        return f;
    }
    static Civ6SDK::GameCoreFunction<void(__fastcall*)(Self)>& Fn_Invalidate() {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(Self)> f{
            "?Invalidate@SimpleRequirement@Requirements@GameEffects@@QEAAXXZ", 0x95c180 };
        return f;
    }
    static Civ6SDK::GameCoreFunction<void(__fastcall*)(Self, RequirementState, bool)>&
    Fn_SetState2() {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(Self, RequirementState, bool)> f{
            "?SetState@SimpleRequirement@Requirements@GameEffects@@IEAAXW4RequirementState@3@_N@Z", 0x975620 };
        return f;
    }
    static Civ6SDK::GameCoreFunction<void(__fastcall*)(Self, bool)>& Fn_SetState1() {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(Self, bool)> f{
            "?SetState@SimpleRequirement@Requirements@GameEffects@@IEAAX_N@Z", 0x975740 };
        return f;
    }
    static Civ6SDK::GameCoreFunction<void(__fastcall*)(Self)>& Fn_Activate() {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(Self)> f{
            "?Activate@SimpleRequirement@Requirements@GameEffects@@UEAAXXZ", 0x8f3070 };
        return f;
    }
    static Civ6SDK::GameCoreFunction<void(__fastcall*)(Self)>& Fn_Deactivate() {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(Self)> f{
            "?Deactivate@SimpleRequirement@Requirements@GameEffects@@UEAAXXZ", 0x8f3150 };
        return f;
    }
    static Civ6SDK::GameCoreFunction<bool(__fastcall*)(Self)>& Fn_IsActive() {
        static Civ6SDK::GameCoreFunction<bool(__fastcall*)(Self)> f{
            "?IsActive@SimpleRequirement@Requirements@GameEffects@@UEBA_NXZ", 0x8f33d0 };
        return f;
    }
    static Civ6SDK::GameCoreFunction<bool(__fastcall*)(Self, const std::shared_ptr<IModifierObject>*)>&
    Fn_References() {
        static Civ6SDK::GameCoreFunction<bool(__fastcall*)(Self, const std::shared_ptr<IModifierObject>*)> f{
            "?References@SimpleRequirement@Requirements@GameEffects@@UEBA_NAEBV?$shared_ptr@VIModifierObject@GameEffects@@@std@@@Z", 0x8f4e80 };
        return f;
    }
    static Civ6SDK::GameCoreFunction<const std::string&(__fastcall*)(Self)>& Fn_ToString() {
        // 引擎返回 const 引用，但这里保留引用签名 —— 见 ToString() 的说明：
        // 只读取内容，不保存。GameCoreFunction 失败时会返回 Ret{} 造成悬垂，
        // 所以调用方（ToString）在失败路径上必须自己兜底。
        static Civ6SDK::GameCoreFunction<const std::string&(__fastcall*)(Self)> f{
            "?ToString@SimpleRequirement@Requirements@GameEffects@@UEBAAEBV?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@XZ", 0x8d6460 };
        return f;
    }
};

}  // namespace Requirements

namespace RequirementSets {

// ===========================================================================
// SimpleRequirementSet —— 一组条件的集合
// ===========================================================================
class SimpleRequirementSet {
public:
    // 0x84C2B0  bool Initialize(const RequirementSetParameters&)
    bool Initialize(const RequirementSetParameters& params) const {
        return Fn_Initialize()(this, &params);
    }

    // ---- 求值 ----

    // 0x84E4D0  bool IsMet(void) const
    //
    // **判断"条件是否满足"的主入口。** 读缓存。
    bool IsMet() const { return Fn_IsMet()(this); }

    // 0x84F690  bool IsTriggered(void) const
    bool IsTriggered() const { return Fn_IsTriggered()(this); }

    // 0x850150  void ResetTrigger(void)
    void ResetTrigger() const { Fn_ResetTrigger()(this); }

    // ---- 组成 ----

    // 0x8510C0  bool Has(shared_ptr<IRequirement>) const     [按值传，不是引用]
    bool Has(std::shared_ptr<IRequirement> req) const {
        return Fn_Has()(this, std::move(req));
    }

    // 0x9746C0  void RemoveRequirement(const shared_ptr<IRequirement>&)    [protected]
    void RemoveRequirement(const std::shared_ptr<IRequirement>& req) const {
        Fn_RemoveReq()(this, &req);
    }

    // 0x974050  void RemoveAllRequirements(void)             [protected]
    void RemoveAllRequirements() const { Fn_RemoveAll()(this); }

    // 0x851940  bool References(const shared_ptr<IModifierObject>&) const
    bool References(const std::shared_ptr<IModifierObject>& obj) const {
        return Fn_References()(this, &obj);
    }

    // ---- 状态通知（刷新链路的入口）----

    // 0x974A30  void RequirementChangedState(RequirementState)   [protected]
    //
    // 某个 requirement 状态变了，通知它的所属集合重算。
    // 不调这个，IsMet 就永远停在旧值 —— 这正是本 SDK 诞生的那个 bug。
    void RequirementChangedState(RequirementState state) const {
        Fn_ChangedState()(this, state);
    }

    // ---- 生命周期 ----

    // 0x84C880  void Attach(void)
    void Attach() const { Fn_Attach()(this); }

    // 0x84CC10  void Detach(void)
    void Detach() const { Fn_Detach()(this); }

    // 0x8909C0  const shared_ptr<IModifierObject>& GetSubject(void) const
    //
    // 按值返回（理由同 ToString）。
    std::shared_ptr<IModifierObject> GetSubject() const {
        auto fn = Fn_GetSubject().Get();
        if (!fn) return std::shared_ptr<IModifierObject>();
        return fn(this);
    }

    // 0x8520B0  const std::string& ToString(void) const
    std::string ToString() const {
        auto fn = Fn_ToString().Get();
        if (!fn) return std::string();
        return fn(this);
    }

private:
    using Self = const SimpleRequirementSet*;
    static Civ6SDK::GameCoreFunction<bool(__fastcall*)(Self, const RequirementSetParameters*)>&
    Fn_Initialize() {
        static Civ6SDK::GameCoreFunction<bool(__fastcall*)(Self, const RequirementSetParameters*)> f{
            "?Initialize@SimpleRequirementSet@RequirementSets@GameEffects@@UEAA_NAEBURequirementSetParameters@3@@Z", 0x84c2c0 };
        return f;
    }
    static Civ6SDK::GameCoreFunction<bool(__fastcall*)(Self)>& Fn_IsMet() {
        static Civ6SDK::GameCoreFunction<bool(__fastcall*)(Self)> f{
            "?IsMet@SimpleRequirementSet@RequirementSets@GameEffects@@UEBA_NXZ", 0x84e4e0 };
        return f;
    }
    static Civ6SDK::GameCoreFunction<bool(__fastcall*)(Self)>& Fn_IsTriggered() {
        static Civ6SDK::GameCoreFunction<bool(__fastcall*)(Self)> f{
            "?IsTriggered@SimpleRequirementSet@RequirementSets@GameEffects@@UEBA_NXZ", 0x84f6a0 };
        return f;
    }
    static Civ6SDK::GameCoreFunction<void(__fastcall*)(Self)>& Fn_ResetTrigger() {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(Self)> f{
            "?ResetTrigger@SimpleRequirementSet@RequirementSets@GameEffects@@UEAAXXZ", 0x850160 };
        return f;
    }
    static Civ6SDK::GameCoreFunction<bool(__fastcall*)(Self, std::shared_ptr<IRequirement>)>&
    Fn_Has() {
        static Civ6SDK::GameCoreFunction<bool(__fastcall*)(Self, std::shared_ptr<IRequirement>)> f{
            "?Has@SimpleRequirementSet@RequirementSets@GameEffects@@UEBA_NV?$shared_ptr@VIRequirement@GameEffects@@@std@@@Z", 0x8510d0 };
        return f;
    }
    static Civ6SDK::GameCoreFunction<void(__fastcall*)(Self, const std::shared_ptr<IRequirement>*)>&
    Fn_RemoveReq() {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(Self, const std::shared_ptr<IRequirement>*)> f{
            "?RemoveRequirement@SimpleRequirementSet@RequirementSets@GameEffects@@IEAAXAEBV?$shared_ptr@VIRequirement@GameEffects@@@std@@@Z", 0x974700 };
        return f;
    }
    static Civ6SDK::GameCoreFunction<void(__fastcall*)(Self)>& Fn_RemoveAll() {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(Self)> f{
            "?RemoveAllRequirements@SimpleRequirementSet@RequirementSets@GameEffects@@IEAAXXZ", 0x974090 };
        return f;
    }
    static Civ6SDK::GameCoreFunction<bool(__fastcall*)(Self, const std::shared_ptr<IModifierObject>*)>&
    Fn_References() {
        static Civ6SDK::GameCoreFunction<bool(__fastcall*)(Self, const std::shared_ptr<IModifierObject>*)> f{
            "?References@SimpleRequirementSet@RequirementSets@GameEffects@@UEBA_NAEBV?$shared_ptr@VIModifierObject@GameEffects@@@std@@@Z", 0x851950 };
        return f;
    }
    static Civ6SDK::GameCoreFunction<void(__fastcall*)(Self, RequirementState)>& Fn_ChangedState() {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(Self, RequirementState)> f{
            "?RequirementChangedState@SimpleRequirementSet@RequirementSets@GameEffects@@IEAAXW4RequirementState@3@@Z", 0x974a70 };
        return f;
    }
    static Civ6SDK::GameCoreFunction<void(__fastcall*)(Self)>& Fn_Attach() {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(Self)> f{
            "?Attach@SimpleRequirementSet@RequirementSets@GameEffects@@UEAAXXZ", 0x84c890 };
        return f;
    }
    static Civ6SDK::GameCoreFunction<void(__fastcall*)(Self)>& Fn_Detach() {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(Self)> f{
            "?Detach@SimpleRequirementSet@RequirementSets@GameEffects@@UEAAXXZ", 0x84cc20 };
        return f;
    }
    static Civ6SDK::GameCoreFunction<const std::shared_ptr<IModifierObject>&(__fastcall*)(Self)>&
    Fn_GetSubject() {
        static Civ6SDK::GameCoreFunction<const std::shared_ptr<IModifierObject>&(__fastcall*)(Self)> f{
            "?GetSubject@SimpleRequirementSet@RequirementSets@GameEffects@@UEBAAEBV?$shared_ptr@VIModifierObject@GameEffects@@@std@@XZ", 0x890a20 };
        return f;
    }
    static Civ6SDK::GameCoreFunction<const std::string&(__fastcall*)(Self)>& Fn_ToString() {
        static Civ6SDK::GameCoreFunction<const std::string&(__fastcall*)(Self)> f{
            "?ToString@SimpleRequirementSet@RequirementSets@GameEffects@@UEBAAEBV?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@XZ", 0x8520c0 };
        return f;
    }
};

}  // namespace RequirementSets

}  // namespace GameEffects