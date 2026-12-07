#pragma once
// ============================================================================
// Civ6SDK/GameCore/Effects/Modifiers.h
//
// GameEffects::Modifiers::DynamicModifier —— modifier 的运行时实例。
//
// IModifier 是抽象接口，动态 modifier 的具体实现是 DynamicModifier。
// 引擎里每个生效的 modifier 都是一个 DynamicModifier（544 字节），
// 由 shared_ptr 管理。
//
// ---------------------------------------------------------------------------
// 大小与关键字段
// ---------------------------------------------------------------------------
// operator_new(0x230) = 16 字节控制块 + 544 字节对象。
//
//   +0x0E8  m_id          int            运行时唯一 id
//   +0x168  m_Definition  shared_ptr<IModifierDefinition>._Ptr
//   +0x1B8  m_Effect      IModifierEffect*（裸指针，无引用计数）
//
// 证据：
//   13f764e3e  mov rcx, [rbp+1B8h]   ; m_Effect
//   13f764e52  call [rax+28h]        ; effect->vtable[5] = Apply
//   13f79427a  mov r8d, [rdi+0E8h]   ; m_id
//   13f7941e4  mov rcx, [rdi+168h]   ; m_Definition
//   13f794270  mov rcx, [rdi+1B8h]   ; m_Effect（RemoveEffect 里）
//
// ---------------------------------------------------------------------------
// 只收 symdb 认得的函数
// ---------------------------------------------------------------------------
// 40 个候选里 38 个能在 Loader 符号库解析（95%）。
// 缺的两个是 GetInstanceId 与 vector deleting dtor（后者被 ICF 合并掉了）。
//
// ---------------------------------------------------------------------------
// 这是"视图"类
// ---------------------------------------------------------------------------
// 不继承 IModifier（继承会引入虚表，而我们无法构造这种对象）。
// 只拿指针读字段、调成员函数。
// ============================================================================

#include <cstdint>
#include <memory>
#include <string>
#include <vector>

#include "Civ6SDK/Core/GameCoreFunction.h"
#include "Civ6SDK/Internal/Primitives.h"
#include "Civ6SDK/GameCore/Effects/ModifierDefinition.h"

namespace GameEffects {

class IModifierObject;
class IModifierEffect;
class IRequirementSet;
enum RequirementSetTypes : std::int32_t;

namespace Modifiers {

// 前向声明
class TrackedSubject;

// ===========================================================================
// DynamicModifier
// ===========================================================================
class DynamicModifier {
public:
    // ---- 直接读的字段 ----
    //
    // 这三个是反汇编确认过的偏移，可以直接解引用。
    // 其余字段（约 500 字节）语义未取证，不暴露。

    int GetId() const noexcept {
        return Civ6SDK::Internal::MemberField<int, 0x0E8>(this);
    }

    IModifierDefinition* GetDefinitionRaw() const noexcept {
        return Civ6SDK::Internal::MemberField<IModifierDefinition*, 0x168>(this);
    }

    IModifierEffect* GetEffect() const noexcept {
        return Civ6SDK::Internal::MemberField<IModifierEffect*, 0x1B8>(this);
    }

    // ---- 生命周期 ----

    // 0x942AC0  void Activate(void)
    void Activate() const {
        Fn_Activate()(this);
    }

    // 0x94C950  void Deactivate(void)
    void Deactivate() const {
        Fn_Deactivate()(this);
    }

    // 0x94CEB0  void Disable(void)
    void Disable() const {
        Fn_Disable()(this);
    }

    // 0x95C170  bool IsActivated(void) const
    bool IsActivated() const {
        return Fn_IsActivated()(this);
    }

    // 0x9792B0  bool WasActivated(void) const
    bool WasActivated() const {
        return Fn_WasActivated()(this);
    }

    // ---- effect 施加 / 撤销 ----

    // 0x944D60  void ApplyEffect(shared_ptr<IModifierObject>&)
    void ApplyEffect(std::shared_ptr<IModifierObject>& subject) const {
        Fn_ApplyEffect()(this, &subject);
    }

    // 0x9741C0  void RemoveEffect(shared_ptr<IModifierObject>&)
    //
    // 引擎一定会调 effect 的 Remove（两个调用点，见 HANDOFF 文档），
    // 所以改状态的 effect 必须写逆运算，否则累积错误。
    void RemoveEffect(std::shared_ptr<IModifierObject>& subject) const {
        Fn_RemoveEffect()(this, &subject);
    }

    // 0x974400  void RemoveEffects(TrackedSubject&)
    void RemoveEffects(TrackedSubject& tracked) const {
        Fn_RemoveEffects()(this, &tracked);
    }

    // ---- 主体跟踪 ----

    // 0x943CD0  void AddTrackedSubject(shared_ptr<IModifierObject>&)
    void AddTrackedSubject(std::shared_ptr<IModifierObject>& obj) const {
        Fn_AddTrackedSubject()(this, &obj);
    }

    // 0x9747A0  void RemoveTrackedSubject(shared_ptr<IModifierObject>&)
    void RemoveTrackedSubject(std::shared_ptr<IModifierObject>& obj) const {
        Fn_RemoveTrackedSubject()(this, &obj);
    }

    // 0x977C20  void TrackSubjectsFromCollection(void)
    void TrackSubjectsFromCollection() const {
        Fn_TrackSubjectsFromCollection()(this);
    }

    // 0x979020  void UpdateTrackedSubjects(vector<shared_ptr<IModifierObject>>&)
    void UpdateTrackedSubjects(std::vector<std::shared_ptr<IModifierObject>>& objs) const {
        Fn_UpdateTrackedSubjects()(this, &objs);
    }

    // ---- 查询 ----

    // 0x973790  bool References(const shared_ptr<IModifierObject>&) const
    bool References(const std::shared_ptr<IModifierObject>& obj) const {
        return Fn_References()(this, &obj);
    }

    // 0x951980  bool GetMetaDataValue(const string&, bool&) const
    bool GetMetaDataValue(const std::string& key, bool& out) const {
        return Fn_GetMetaDataBool()(this, &key, &out);
    }

    // 0x951B10  bool GetMetaDataValue(const string&, int&) const
    bool GetMetaDataValue(const std::string& key, int& out) const {
        return Fn_GetMetaDataInt()(this, &key, &out);
    }

    // 0x976880  string ToString(void) const
    std::string ToString() const {
        return Fn_ToString()(this);
    }

    // ---- 内部维护（一般不需要直接调）----

    // 0x95F2E0  void ObjectDestroyed(const shared_ptr<IModifierObject>&)
    void ObjectDestroyed(const std::shared_ptr<IModifierObject>& obj) const {
        Fn_ObjectDestroyed()(this, &obj);
    }

    // 0x962FF0  void OnCollectionChanged(void)
    void OnCollectionChanged() const { Fn_OnCollectionChanged()(this); }

    // 0x963080  void OnCollectionItemAddedOrRemoved(shared_ptr<IModifierObject>&, bool)
    void OnCollectionItemAddedOrRemoved(std::shared_ptr<IModifierObject>& obj, bool added) const {
        Fn_OnCollectionItem()(this, &obj, added);
    }

    // 0x9693C0  void OnOwnerRequirementSetStateChanged(void)
    void OnOwnerRequirementSetStateChanged() const {
        Fn_OnOwnerReqSet()(this);
    }

    // 0x975DA0  void SubscribeToDesyncCallbacks(void)
    void SubscribeToDesyncCallbacks() const {
        Fn_SubscribeDesync()(this);
    }

    // 0x9754B0  void SetInstanceId(int)
    void SetInstanceId(int id) const { Fn_SetInstanceId()(this, id); }

private:
    using Self = const DynamicModifier*;

    static Civ6SDK::GameCoreFunction<void(__fastcall*)(Self)>& Fn_Activate() {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(Self)> f{
            "?Activate@DynamicModifier@Modifiers@GameEffects@@UEAAXXZ", 0x942b00 };
        return f;
    }
    static Civ6SDK::GameCoreFunction<void(__fastcall*)(Self)>& Fn_Deactivate() {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(Self)> f{
            "?Deactivate@DynamicModifier@Modifiers@GameEffects@@UEAAXXZ", 0x94c990 };
        return f;
    }
    static Civ6SDK::GameCoreFunction<void(__fastcall*)(Self)>& Fn_Disable() {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(Self)> f{
            "?Disable@DynamicModifier@Modifiers@GameEffects@@UEAAXXZ", 0x94cef0 };
        return f;
    }
    static Civ6SDK::GameCoreFunction<bool(__fastcall*)(Self)>& Fn_IsActivated() {
        static Civ6SDK::GameCoreFunction<bool(__fastcall*)(Self)> f{
            "?IsActivated@DynamicModifier@Modifiers@GameEffects@@UEBA_NXZ", 0x95c1b0 };
        return f;
    }
    static Civ6SDK::GameCoreFunction<bool(__fastcall*)(Self)>& Fn_WasActivated() {
        static Civ6SDK::GameCoreFunction<bool(__fastcall*)(Self)> f{
            "?WasActivated@DynamicModifier@Modifiers@GameEffects@@UEBA_NXZ", 0x9792f0 };
        return f;
    }
    static Civ6SDK::GameCoreFunction<void(__fastcall*)(Self, std::shared_ptr<IModifierObject>*)>&
    Fn_ApplyEffect() {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(Self, std::shared_ptr<IModifierObject>*)> f{
            "?ApplyEffect@DynamicModifier@Modifiers@GameEffects@@AEAAXAEAV?$shared_ptr@VIModifierObject@GameEffects@@@std@@@Z", 0x944da0 };
        return f;
    }
    static Civ6SDK::GameCoreFunction<void(__fastcall*)(Self, std::shared_ptr<IModifierObject>*)>&
    Fn_RemoveEffect() {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(Self, std::shared_ptr<IModifierObject>*)> f{
            "?RemoveEffect@DynamicModifier@Modifiers@GameEffects@@AEAAXAEAV?$shared_ptr@VIModifierObject@GameEffects@@@std@@@Z", 0x974200 };
        return f;
    }
    static Civ6SDK::GameCoreFunction<void(__fastcall*)(Self, TrackedSubject*)>& Fn_RemoveEffects() {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(Self, TrackedSubject*)> f{
            "?RemoveEffects@DynamicModifier@Modifiers@GameEffects@@AEAAXAEAVTrackedSubject@23@@Z", 0x974440 };
        return f;
    }
    static Civ6SDK::GameCoreFunction<void(__fastcall*)(Self, std::shared_ptr<IModifierObject>*)>&
    Fn_AddTrackedSubject() {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(Self, std::shared_ptr<IModifierObject>*)> f{
            "?AddTrackedSubject@DynamicModifier@Modifiers@GameEffects@@AEAAXAEAV?$shared_ptr@VIModifierObject@GameEffects@@@std@@@Z", 0x943d10 };
        return f;
    }
    static Civ6SDK::GameCoreFunction<void(__fastcall*)(Self, std::shared_ptr<IModifierObject>*)>&
    Fn_RemoveTrackedSubject() {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(Self, std::shared_ptr<IModifierObject>*)> f{
            "?RemoveTrackedSubject@DynamicModifier@Modifiers@GameEffects@@AEAAXAEAV?$shared_ptr@VIModifierObject@GameEffects@@@std@@@Z", 0x9747e0 };
        return f;
    }
    static Civ6SDK::GameCoreFunction<void(__fastcall*)(Self)>& Fn_TrackSubjectsFromCollection() {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(Self)> f{
            "?TrackSubjectsFromCollection@DynamicModifier@Modifiers@GameEffects@@AEAAXXZ", 0x977c60 };
        return f;
    }
    static Civ6SDK::GameCoreFunction<void(__fastcall*)(Self, std::vector<std::shared_ptr<IModifierObject>>*)>&
    Fn_UpdateTrackedSubjects() {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(Self, std::vector<std::shared_ptr<IModifierObject>>*)> f{
            "?UpdateTrackedSubjects@DynamicModifier@Modifiers@GameEffects@@AEAAXAEAV?$vector@V?$shared_ptr@VIModifierObject@GameEffects@@@std@@U?$Allocator@V?$shared_ptr@VIModifierObject@GameEffects@@@std@@@Memory@GameEffects@@@std@@@Z", 0x979060 };
        return f;
    }
    static Civ6SDK::GameCoreFunction<bool(__fastcall*)(Self, const std::shared_ptr<IModifierObject>*)>&
    Fn_References() {
        static Civ6SDK::GameCoreFunction<bool(__fastcall*)(Self, const std::shared_ptr<IModifierObject>*)> f{
            "?References@DynamicModifier@Modifiers@GameEffects@@UEBA_NAEBV?$shared_ptr@VIModifierObject@GameEffects@@@std@@@Z", 0x9737d0 };
        return f;
    }
    static Civ6SDK::GameCoreFunction<bool(__fastcall*)(Self, const std::string*, bool*)>&
    Fn_GetMetaDataBool() {
        static Civ6SDK::GameCoreFunction<bool(__fastcall*)(Self, const std::string*, bool*)> f{
            "?GetMetaDataValue@DynamicModifier@Modifiers@GameEffects@@UEBA_NAEBV?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@V?$shared_ptr@VIModifierObject@GameEffects@@@5@AEAV45@@Z", 0x9519b0 };
        return f;
    }
    static Civ6SDK::GameCoreFunction<bool(__fastcall*)(Self, const std::string*, int*)>&
    Fn_GetMetaDataInt() {
        static Civ6SDK::GameCoreFunction<bool(__fastcall*)(Self, const std::string*, int*)> f{
            "?GetMetaDataValue@DynamicModifier@Modifiers@GameEffects@@UEBA_NAEBV?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@V?$shared_ptr@VIModifierObject@GameEffects@@@5@AEAV?$FixedPointT@$07@@@Z", 0x951b40 };
        return f;
    }
    static Civ6SDK::GameCoreFunction<std::string(__fastcall*)(Self)>& Fn_ToString() {
        static Civ6SDK::GameCoreFunction<std::string(__fastcall*)(Self)> f{
            "?ToString@DynamicModifier@Modifiers@GameEffects@@UEBAAEBV?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@XZ", 0x9768c0 };
        return f;
    }
    static Civ6SDK::GameCoreFunction<void(__fastcall*)(Self, const std::shared_ptr<IModifierObject>*)>&
    Fn_ObjectDestroyed() {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(Self, const std::shared_ptr<IModifierObject>*)> f{
            "?ObjectDestroyed@DynamicModifier@Modifiers@GameEffects@@UEAAXAEBV?$shared_ptr@VIModifierObject@GameEffects@@@std@@@Z", 0x95f320 };
        return f;
    }
    static Civ6SDK::GameCoreFunction<void(__fastcall*)(Self)>& Fn_OnCollectionChanged() {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(Self)> f{
            "?OnCollectionChanged@DynamicModifier@Modifiers@GameEffects@@AEAAXXZ", 0x963030 };
        return f;
    }
    static Civ6SDK::GameCoreFunction<void(__fastcall*)(Self, std::shared_ptr<IModifierObject>*, bool)>&
    Fn_OnCollectionItem() {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(Self, std::shared_ptr<IModifierObject>*, bool)> f{
            "?OnCollectionItemAddedOrRemoved@DynamicModifier@Modifiers@GameEffects@@AEAAXAEAV?$shared_ptr@VIModifierObject@GameEffects@@@std@@_N@Z", 0x9630c0 };
        return f;
    }
    static Civ6SDK::GameCoreFunction<void(__fastcall*)(Self)>& Fn_OnOwnerReqSet() {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(Self)> f{
            "?OnOwnerRequirementSetStateChanged@DynamicModifier@Modifiers@GameEffects@@AEAAXXZ", 0x969400 };
        return f;
    }
    static Civ6SDK::GameCoreFunction<void(__fastcall*)(Self)>& Fn_SubscribeDesync() {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(Self)> f{
            "?SubscribeToDesyncCallbacks@DynamicModifier@Modifiers@GameEffects@@AEAAXXZ", 0x975de0 };
        return f;
    }
    static Civ6SDK::GameCoreFunction<void(__fastcall*)(Self, int)>& Fn_SetInstanceId() {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(Self, int)> f{
            "?SetInstanceId@DynamicModifier@Modifiers@GameEffects@@UEAAXH@Z", 0x9754f0 };
        return f;
    }
};

}  // namespace Modifiers
}  // namespace GameEffects
