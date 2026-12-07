#pragma once
// ============================================================================
// Civ6SDK/GameCore/Effects/ModifierSystem.h
//
// GameEffects::ModifierSystem —— 一个实体身上的 modifier 容器。
//
// ---------------------------------------------------------------------------
// 归属
// ---------------------------------------------------------------------------
// 每个实体（Unit / City / Player / Plot ...）都通过
// GameEffects::Instance::GetModifierSystem() 拿自己的 ModifierSystem。
// 所以 ModifierSystem 是【实体级】的，不是全局的。
//
// ---------------------------------------------------------------------------
// 签名来源
// ---------------------------------------------------------------------------
// 全部来自 GameCore_XP2_FinalRelease.map（编译器产物），并用
// tools/rva_to_symbol.exe 逐个验证存在于 Loader 的符号库。
// 覆盖度：27/27 = 100%，所以本文件里的每个函数都能真正解析到。
//
// 对比：GameCore::Unit::Instance 只有 73% 覆盖，所以实体头文件里
// 只收 symdb 认得的那部分 —— 见各文件自己的说明。
//
// ---------------------------------------------------------------------------
// 用法
// ---------------------------------------------------------------------------
//   auto mods = entity->GetModifierSystem();
//   auto r = mods->AttachModifier(subject, "MODIFIER_XXX", /*runOnce=*/false);
//   if (r.code != AttachModifierResultCode::Success) { ... }
// ============================================================================

#include <cstdint>
#include <memory>
#include <string>
#include <vector>

#include "Civ6SDK/Core/GameCoreFunction.h"
#include "Civ6SDK/Internal/Sret.h"
#include "Civ6SDK/GameCore/Effects/ModifierDefinition.h"

namespace GameEffects {

class Instance;
class IModifier;
class IModifierObject;
class IModifierDefinition;

// ===========================================================================
// AttachModifierResult —— 24 字节
//
// 布局由 AttachModifier 的失败路径反汇编反推（同一行 3 处写入）：
//
//     LODWORD(output->_Ptr) = 2;   // +0x00  code（失败码 2）
//     output->_Rep          = nullptr;  // +0x08  shared_ptr<IModifier>::ptr
//     output[1]._Ptr        = nullptr;  // +0x10  shared_ptr<IModifier>::rep
//
// 即 { int code; uint32 pad; shared_ptr<IModifier> modifier; }
// ===========================================================================
enum class AttachModifierResultCode : std::uint32_t {
    Success        = 0,
    // 已验证的只有失败路径里的 2；其余取值未取证，用到时以实测为准。
    Unknown        = 1,
    InvalidArgument = 2,
};

struct AttachModifierResult {
    AttachModifierResultCode code;
    std::uint32_t            reserved;
    std::shared_ptr<IModifier> modifier;

    bool ok() const noexcept { return code == AttachModifierResultCode::Success; }
    explicit operator bool() const noexcept { return ok(); }
};
static_assert(sizeof(AttachModifierResult) == 24,
              "AttachModifierResult 必须是 24 字节（4 code + 4 pad + 16 shared_ptr）");

// ===========================================================================
// ModifierSystem
// ===========================================================================
class ModifierSystem {
public:
    ModifierSystem(const ModifierSystem&) = delete;
    ModifierSystem& operator=(const ModifierSystem&) = delete;

    // ---- 注册定义 ----
    // RVA 0x943150 (symdb)
    // void AddModifierDefinition(std::shared_ptr<IModifierDefinition>)
    void AddModifierDefinition(std::shared_ptr<IModifierDefinition> def) const {
        Fn_AddModifierDefinition()(this, std::move(def));
    }

    // ---- 挂载 modifier ----
    //
    // 四个重载（按"用名字还是用定义" × "带不带参数表" 两两组合）：
    //
    // RVA 0x945690 (symdb)   按名字，无参数 —— 最常用
    // RVA 0x945480 (symdb)   按名字，带参数
    // RVA 0x945AB0 (symdb)   按定义，无参数
    // RVA 0x945810 (symdb)   按定义，带参数
    AttachModifierResult AttachModifier(const std::shared_ptr<IModifierObject>& subject,
                                       const std::string& name,
                                       bool runOnce = false) const {
        return Fn_AttachByName()(this, subject, name, runOnce);
    }

    AttachModifierResult AttachModifier(const std::shared_ptr<IModifierObject>& subject,
                                       const std::string& name,
                                       std::vector<ArgumentDefinition> args,
                                       bool runOnce = false) const {
        return Fn_AttachByNameArgs()(this, subject, name, std::move(args), runOnce);
    }

    AttachModifierResult AttachModifier(const std::shared_ptr<IModifierObject>& subject,
                                       const std::shared_ptr<IModifierDefinition>& def,
                                       bool runOnce = false) const {
        return Fn_AttachByDef()(this, subject, def, runOnce);
    }

    AttachModifierResult AttachModifier(const std::shared_ptr<IModifierObject>& subject,
                                       const std::shared_ptr<IModifierDefinition>& def,
                                       std::vector<ArgumentDefinition> args,
                                       bool runOnce = false) const {
        return Fn_AttachByDefArgs()(this, subject, def, std::move(args), runOnce);
    }

    // ---- 清除 ----
    // RVA 0x94AF10 (symdb)  void ClearAllModifiers()
    void ClearAllModifiers() const { Fn_ClearAll()(this); }

    // RVA 0x94B050 (symdb)  void ClearModifier(const shared_ptr<IModifier>&)
    void ClearModifier(const std::shared_ptr<IModifier>& m) const { Fn_ClearOne()(this, m); }

    // RVA 0x94B080 (symdb)  bool ClearModifier(int id)
    bool ClearModifier(int id) const { return Fn_ClearById()(this, id); }

    // RVA 0x94B140 (symdb)  void ClearModifiers(const shared_ptr<IModifierObject>&)
    void ClearModifiers(const std::shared_ptr<IModifierObject>& obj) const { Fn_ClearByObj()(this, obj); }

    // RVA 0x94CF20 (symdb)  void DisableAllModifiers()
    void DisableAllModifiers() const { Fn_DisableAll()(this); }

    // ---- 查询 ----
    // RVA 0x950450 (symdb)  vector<shared_ptr<IModifier>> GetAllModifiers() const
    std::vector<std::shared_ptr<IModifier>> GetAllModifiers() const { return Fn_GetAll()(this); }

    // RVA 0x951CD0 (symdb)  shared_ptr<IModifier> GetModifier(int id) const
    std::shared_ptr<IModifier> GetModifier(int id) const { return Fn_GetModifier()(this, id); }

    // RVA 0x951DC0 (symdb)  shared_ptr<IModifierDefinition> GetModifierDefinition(const string&) const
    std::shared_ptr<IModifierDefinition> GetModifierDefinition(const std::string& name) const {
        return Fn_GetDef()(this, name);
    }

    // RVA 0x952280 (symdb)  vector<shared_ptr<IModifierDefinition>> GetModifierDefinitions() const
    std::vector<std::shared_ptr<IModifierDefinition>> GetModifierDefinitions() const {
        return Fn_GetDefs()(this);
    }

    // RVA 0x952830 (symdb)  某对象受到哪些 modifier 影响
    std::vector<std::shared_ptr<IModifier>> GetModifiersAffecting(
            const std::shared_ptr<IModifierObject>& obj) const {
        return Fn_Affecting()(this, obj);
    }

    // RVA 0x952AC0 (symdb)  某对象拥有哪些 modifier
    std::vector<std::shared_ptr<IModifier>> GetModifiersOwnedBy(
            const std::shared_ptr<IModifierObject>& obj) const {
        return Fn_OwnedBy()(this, obj);
    }

    // RVA 0x952C00 (symdb)  哪些 modifier 引用了某对象
    std::vector<std::shared_ptr<IModifier>> GetModifiersReferencing(
            const std::shared_ptr<IModifierObject>& obj) const {
        return Fn_Referencing()(this, obj);
    }

    // ---- 引擎容器返回（sret）----
    //
    // 这几个按值返回 std::vector<T, Memory::Allocator<T>>，不能当 std::vector
    // 接管（分配器不同，析构会崩）。用 SretBuffer 接收，只在本次调用内读。
    //
    // 详细说明见 Civ6SDK/Internal/Sret.h。

    // RVA 0x950450 (symdb)  vector<shared_ptr<IModifier>> GetAllModifiers() const
    Civ6SDK::Internal::SretSpan<std::shared_ptr<IModifier>> GetAllModifiersRaw() const {
        Civ6SDK::Internal::SretBuffer buf;
        Fn_GetAllSret()(this, &buf);
        return Civ6SDK::Internal::SretSpan<std::shared_ptr<IModifier>>::From(buf);
    }

    // RVA 0x952830 (symdb)  vector<shared_ptr<IModifier>> GetModifiersAffecting(obj) const
    Civ6SDK::Internal::SretSpan<std::shared_ptr<IModifier>> GetModifiersAffectingRaw(
            const std::shared_ptr<IModifierObject>& obj) const {
        Civ6SDK::Internal::SretBuffer buf;
        Fn_AffectingSret()(this, &obj, &buf);
        return Civ6SDK::Internal::SretSpan<std::shared_ptr<IModifier>>::From(buf);
    }

    // RVA 0x952AC0 (symdb)  vector<shared_ptr<IModifier>> GetModifiersOwnedBy(obj) const
    Civ6SDK::Internal::SretSpan<std::shared_ptr<IModifier>> GetModifiersOwnedByRaw(
            const std::shared_ptr<IModifierObject>& obj) const {
        Civ6SDK::Internal::SretBuffer buf;
        Fn_OwnedBySret()(this, &obj, &buf);
        return Civ6SDK::Internal::SretSpan<std::shared_ptr<IModifier>>::From(buf);
    }

    // RVA 0x952C00 (symdb)  vector<shared_ptr<IModifier>> GetModifiersReferencing(obj) const
    Civ6SDK::Internal::SretSpan<std::shared_ptr<IModifier>> GetModifiersReferencingRaw(
            const std::shared_ptr<IModifierObject>& obj) const {
        Civ6SDK::Internal::SretBuffer buf;
        Fn_ReferencingSret()(this, &obj, &buf);
        return Civ6SDK::Internal::SretSpan<std::shared_ptr<IModifier>>::From(buf);
    }

    // RVA 0x952280 (symdb)  vector<shared_ptr<IModifierDefinition>> GetModifierDefinitions() const
    Civ6SDK::Internal::SretSpan<std::shared_ptr<IModifierDefinition>> GetModifierDefinitionsRaw() const {
        Civ6SDK::Internal::SretBuffer buf;
        Fn_GetDefsSret()(this, &buf);
        return Civ6SDK::Internal::SretSpan<std::shared_ptr<IModifierDefinition>>::From(buf);
    }

    // RVA 0x951D50 (symdb)  int GetModifierAffectedByCount(const string&, const shared_ptr<IModifierObject>&) const
    int GetModifierAffectedByCount(const std::string& name,
                                   const std::shared_ptr<IModifierObject>& obj) const {
        return Fn_AffectedByCount()(this, name, obj);
    }

    // RVA 0x952420 (symdb)  int GetModifierOwnedByCount(const string&, const shared_ptr<IModifierObject>&) const
    int GetModifierOwnedByCount(const std::string& name,
                                const std::shared_ptr<IModifierObject>& obj) const {
        return Fn_OwnedByCount()(this, name, obj);
    }

private:
    // -----------------------------------------------------------------------
    // 函数对象。每个符号一个 static，首次调用解析并缓存。
    //
    // 名字是 map 里的 mangled 名（编译器产物），RVA 是 map 的旧值 —— 
    // 仅作符号解析失败时的最后兜底，正常情况下用不到。
    // -----------------------------------------------------------------------
    using Ms = const ModifierSystem*;

    static Civ6SDK::GameCoreFunction<void(__fastcall*)(Ms, std::shared_ptr<IModifierDefinition>)>&
    Fn_AddModifierDefinition() {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(Ms, std::shared_ptr<IModifierDefinition>)> f{
            "?AddModifierDefinition@ModifierSystem@GameEffects@@QEAAXV?$shared_ptr@VIModifierDefinition@GameEffects@@@std@@@Z", 0x943150 };
        return f;
    }

    static Civ6SDK::GameCoreFunction<AttachModifierResult(__fastcall*)(
            Ms, const std::shared_ptr<IModifierObject>&, const std::string&, bool)>&
    Fn_AttachByName() {
        static Civ6SDK::GameCoreFunction<AttachModifierResult(__fastcall*)(
            Ms, const std::shared_ptr<IModifierObject>&, const std::string&, bool)> f{
            "?AttachModifier@ModifierSystem@GameEffects@@QEAA?AUAttachModifierResult@2@AEBV?$shared_ptr@VIModifierObject@GameEffects@@@std@@AEBV?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@5@_N@Z", 0x945690 };
        return f;
    }

    static Civ6SDK::GameCoreFunction<AttachModifierResult(__fastcall*)(
            Ms, const std::shared_ptr<IModifierObject>&, const std::string&,
            std::vector<ArgumentDefinition>, bool)>&
    Fn_AttachByNameArgs() {
        static Civ6SDK::GameCoreFunction<AttachModifierResult(__fastcall*)(
            Ms, const std::shared_ptr<IModifierObject>&, const std::string&,
            std::vector<ArgumentDefinition>, bool)> f{
            "?AttachModifier@ModifierSystem@GameEffects@@QEAA?AUAttachModifierResult@2@AEBV?$shared_ptr@VIModifierObject@GameEffects@@@std@@AEBV?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@5@V?$vector@UArgumentDefinition@GameEffects@@U?$Allocator@UArgumentDefinition@GameEffects@@@Memory@2@@5@_N@Z", 0x945480 };
        return f;
    }

    static Civ6SDK::GameCoreFunction<AttachModifierResult(__fastcall*)(
            Ms, const std::shared_ptr<IModifierObject>&,
            const std::shared_ptr<IModifierDefinition>&, bool)>&
    Fn_AttachByDef() {
        static Civ6SDK::GameCoreFunction<AttachModifierResult(__fastcall*)(
            Ms, const std::shared_ptr<IModifierObject>&,
            const std::shared_ptr<IModifierDefinition>&, bool)> f{
            "?AttachModifier@ModifierSystem@GameEffects@@QEAA?AUAttachModifierResult@2@AEBV?$shared_ptr@VIModifierObject@GameEffects@@@std@@AEBV?$shared_ptr@VIModifierDefinition@GameEffects@@@5@_N@Z", 0x945ab0 };
        return f;
    }

    static Civ6SDK::GameCoreFunction<AttachModifierResult(__fastcall*)(
            Ms, const std::shared_ptr<IModifierObject>&,
            const std::shared_ptr<IModifierDefinition>&,
            std::vector<ArgumentDefinition>, bool)>&
    Fn_AttachByDefArgs() {
        static Civ6SDK::GameCoreFunction<AttachModifierResult(__fastcall*)(
            Ms, const std::shared_ptr<IModifierObject>&,
            const std::shared_ptr<IModifierDefinition>&,
            std::vector<ArgumentDefinition>, bool)> f{
            "?AttachModifier@ModifierSystem@GameEffects@@QEAA?AUAttachModifierResult@2@AEBV?$shared_ptr@VIModifierObject@GameEffects@@@std@@AEBV?$shared_ptr@VIModifierDefinition@GameEffects@@@5@V?$vector@UArgumentDefinition@GameEffects@@U?$Allocator@UArgumentDefinition@GameEffects@@@Memory@2@@5@_N@Z", 0x945810 };
        return f;
    }

    static Civ6SDK::GameCoreFunction<void(__fastcall*)(Ms)>& Fn_ClearAll() {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(Ms)> f{
            "?ClearAllModifiers@ModifierSystem@GameEffects@@QEAAXXZ", 0x94af10 };
        return f;
    }
    static Civ6SDK::GameCoreFunction<void(__fastcall*)(Ms, const std::shared_ptr<IModifier>&)>&
    Fn_ClearOne() {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(Ms, const std::shared_ptr<IModifier>&)> f{
            "?ClearModifier@ModifierSystem@GameEffects@@QEAAXAEBV?$shared_ptr@VIModifier@GameEffects@@@std@@@Z", 0x94b050 };
        return f;
    }
    static Civ6SDK::GameCoreFunction<bool(__fastcall*)(Ms, int)>& Fn_ClearById() {
        static Civ6SDK::GameCoreFunction<bool(__fastcall*)(Ms, int)> f{
            "?ClearModifier@ModifierSystem@GameEffects@@QEAA_NH@Z", 0x94b080 };
        return f;
    }
    static Civ6SDK::GameCoreFunction<void(__fastcall*)(Ms, const std::shared_ptr<IModifierObject>&)>&
    Fn_ClearByObj() {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(Ms, const std::shared_ptr<IModifierObject>&)> f{
            "?ClearModifiers@ModifierSystem@GameEffects@@QEAAXAEBV?$shared_ptr@VIModifierObject@GameEffects@@@std@@@Z", 0x94b140 };
        return f;
    }
    static Civ6SDK::GameCoreFunction<void(__fastcall*)(Ms)>& Fn_DisableAll() {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(Ms)> f{
            "?DisableAllModifiers@ModifierSystem@GameEffects@@QEAAXXZ", 0x94cf20 };
        return f;
    }
    static Civ6SDK::GameCoreFunction<std::vector<std::shared_ptr<IModifier>>(__fastcall*)(Ms)>&
    Fn_GetAll() {
        static Civ6SDK::GameCoreFunction<std::vector<std::shared_ptr<IModifier>>(__fastcall*)(Ms)> f{
            "?GetAllModifiers@ModifierSystem@GameEffects@@QEBA?AV?$vector@V?$shared_ptr@VIModifier@GameEffects@@@std@@U?$Allocator@V?$shared_ptr@VIModifier@GameEffects@@@std@@@Memory@GameEffects@@@std@@XZ", 0x950450 };
        return f;
    }
    static Civ6SDK::GameCoreFunction<std::shared_ptr<IModifier>(__fastcall*)(Ms, int)>&
    Fn_GetModifier() {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(Ms, int, std::shared_ptr<IModifier>*)> f{
            "?GetModifier@ModifierSystem@GameEffects@@QEBA?AV?$shared_ptr@VIModifier@GameEffects@@@std@@H@Z", 0x951cd0 };
        return &f;
    }
    static Civ6SDK::GameCoreFunction<std::shared_ptr<IModifierDefinition>(__fastcall*)(
            Ms, const std::string&)>& Fn_GetDef() {
        static Civ6SDK::GameCoreFunction<std::shared_ptr<IModifierDefinition>(__fastcall*)(
            Ms, const std::string&)> f{
            "?GetModifierDefinition@ModifierSystem@GameEffects@@QEBA?AV?$shared_ptr@VIModifierDefinition@GameEffects@@@std@@AEBV?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@4@@Z", 0x951dc0 };
        return f;
    }
    static Civ6SDK::GameCoreFunction<std::vector<std::shared_ptr<IModifierDefinition>>(__fastcall*)(Ms)>&
    Fn_GetDefs() {
        static Civ6SDK::GameCoreFunction<std::vector<std::shared_ptr<IModifierDefinition>>(__fastcall*)(Ms)> f{
            "?GetModifierDefinitions@ModifierSystem@GameEffects@@QEBA?AV?$vector@V?$shared_ptr@VIModifierDefinition@GameEffects@@@std@@U?$Allocator@V?$shared_ptr@VIModifierDefinition@GameEffects@@@std@@@Memory@GameEffects@@@std@@XZ", 0x952280 };
        return f;
    }
    static Civ6SDK::GameCoreFunction<std::vector<std::shared_ptr<IModifier>>(__fastcall*)(
            Ms, const std::shared_ptr<IModifierObject>&)>& Fn_Affecting() {
        static Civ6SDK::GameCoreFunction<std::vector<std::shared_ptr<IModifier>>(__fastcall*)(
            Ms, const std::shared_ptr<IModifierObject>&)> f{
            "?GetModifiersAffecting@ModifierSystem@GameEffects@@QEBA?AV?$vector@V?$shared_ptr@VIModifier@GameEffects@@@std@@U?$Allocator@V?$shared_ptr@VIModifier@GameEffects@@@std@@@Memory@GameEffects@@@std@@AEBV?$shared_ptr@VIModifierObject@GameEffects@@@4@@Z", 0x952830 };
        return f;
    }
    static Civ6SDK::GameCoreFunction<std::vector<std::shared_ptr<IModifier>>(__fastcall*)(
            Ms, const std::shared_ptr<IModifierObject>&)>& Fn_OwnedBy() {
        static Civ6SDK::GameCoreFunction<std::vector<std::shared_ptr<IModifier>>(__fastcall*)(
            Ms, const std::shared_ptr<IModifierObject>&)> f{
            "?GetModifiersOwnedBy@ModifierSystem@GameEffects@@QEBA?AV?$vector@V?$shared_ptr@VIModifier@GameEffects@@@std@@U?$Allocator@V?$shared_ptr@VIModifier@GameEffects@@@std@@@Memory@GameEffects@@@std@@AEBV?$shared_ptr@VIModifierObject@GameEffects@@@4@@Z", 0x952ac0 };
        return f;
    }
    static Civ6SDK::GameCoreFunction<std::vector<std::shared_ptr<IModifier>>(__fastcall*)(
            Ms, const std::shared_ptr<IModifierObject>&)>& Fn_Referencing() {
        static Civ6SDK::GameCoreFunction<std::vector<std::shared_ptr<IModifier>>(__fastcall*)(
            Ms, const std::shared_ptr<IModifierObject>&)> f{
            "?GetModifiersReferencing@ModifierSystem@GameEffects@@QEBA?AV?$vector@V?$shared_ptr@VIModifier@GameEffects@@@std@@U?$Allocator@V?$shared_ptr@VIModifier@GameEffects@@@std@@@Memory@GameEffects@@@std@@AEBV?$shared_ptr@VIModifierObject@GameEffects@@@4@@Z", 0x952c00 };
        return f;
    }
    // sret 版本：声明成 void(Self*, void*) —— this 在 RCX，隐藏返回槽在 RDX。
    static Civ6SDK::GameCoreFunction<void(__fastcall*)(Ms, Civ6SDK::Internal::SretBuffer*)>&
    Fn_GetAllSret() {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(Ms, Civ6SDK::Internal::SretBuffer*)> f{
            "?GetAllModifiers@ModifierSystem@GameEffects@@QEBA?AV?$vector@V?$shared_ptr@VIModifier@GameEffects@@@std@@U?$Allocator@V?$shared_ptr@VIModifier@GameEffects@@@std@@@Memory@GameEffects@@@std@@XZ", 0x950450 };
        return f;
    }
    static Civ6SDK::GameCoreFunction<void(__fastcall*)(Ms, const std::shared_ptr<IModifierObject>*, Civ6SDK::Internal::SretBuffer*)>&
    Fn_AffectingSret() {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(Ms, const std::shared_ptr<IModifierObject>*, Civ6SDK::Internal::SretBuffer*)> f{
            "?GetModifiersAffecting@ModifierSystem@GameEffects@@QEBA?AV?$vector@V?$shared_ptr@VIModifier@GameEffects@@@std@@U?$Allocator@V?$shared_ptr@VIModifier@GameEffects@@@std@@@Memory@GameEffects@@@std@@AEBV?$shared_ptr@VIModifierObject@GameEffects@@@4@@Z", 0x952830 };
        return f;
    }
    static Civ6SDK::GameCoreFunction<void(__fastcall*)(Ms, const std::shared_ptr<IModifierObject>*, Civ6SDK::Internal::SretBuffer*)>&
    Fn_OwnedBySret() {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(Ms, const std::shared_ptr<IModifierObject>*, Civ6SDK::Internal::SretBuffer*)> f{
            "?GetModifiersOwnedBy@ModifierSystem@GameEffects@@QEBA?AV?$vector@V?$shared_ptr@VIModifier@GameEffects@@@std@@U?$Allocator@V?$shared_ptr@VIModifier@GameEffects@@@std@@@Memory@GameEffects@@@std@@AEBV?$shared_ptr@VIModifierObject@GameEffects@@@4@@Z", 0x952ac0 };
        return f;
    }
    static Civ6SDK::GameCoreFunction<void(__fastcall*)(Ms, const std::shared_ptr<IModifierObject>*, Civ6SDK::Internal::SretBuffer*)>&
    Fn_ReferencingSret() {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(Ms, const std::shared_ptr<IModifierObject>*, Civ6SDK::Internal::SretBuffer*)> f{
            "?GetModifiersReferencing@ModifierSystem@GameEffects@@QEBA?AV?$vector@V?$shared_ptr@VIModifier@GameEffects@@@std@@U?$Allocator@V?$shared_ptr@VIModifier@GameEffects@@@std@@@Memory@GameEffects@@@std@@AEBV?$shared_ptr@VIModifierObject@GameEffects@@@4@@Z", 0x952c00 };
        return f;
    }
    static Civ6SDK::GameCoreFunction<void(__fastcall*)(Ms, Civ6SDK::Internal::SretBuffer*)>&
    Fn_GetDefsSret() {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(Ms, Civ6SDK::Internal::SretBuffer*)> f{
            "?GetModifierDefinitions@ModifierSystem@GameEffects@@QEBA?AV?$vector@V?$shared_ptr@VIModifierDefinition@GameEffects@@@std@@U?$Allocator@V?$shared_ptr@VIModifierDefinition@GameEffects@@@std@@@Memory@GameEffects@@@std@@XZ", 0x952280 };
        return f;
    }

    static Civ6SDK::GameCoreFunction<int(__fastcall*)(
            Ms, const std::string&, const std::shared_ptr<IModifierObject>&)>& Fn_AffectedByCount() {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(
            Ms, const std::string&, const std::shared_ptr<IModifierObject>&)> f{
            "?GetModifierAffectedByCount@ModifierSystem@GameEffects@@QEBAHAEBV?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@AEBV?$shared_ptr@VIModifierObject@GameEffects@@@4@@Z", 0x951d50 };
        return f;
    }
    static Civ6SDK::GameCoreFunction<int(__fastcall*)(
            Ms, const std::string&, const std::shared_ptr<IModifierObject>&)>& Fn_OwnedByCount() {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(
            Ms, const std::string&, const std::shared_ptr<IModifierObject>&)> f{
            "?GetModifierOwnedByCount@ModifierSystem@GameEffects@@QEBAHAEBV?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@AEBV?$shared_ptr@VIModifierObject@GameEffects@@@4@@Z", 0x952420 };
        return f;
    }
};

}  // namespace GameEffects