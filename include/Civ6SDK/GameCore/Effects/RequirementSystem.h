#pragma once
// ============================================================================
// Civ6SDK/GameEffects/RequirementSystem.h
//
// GameEffects::RequirementSystem —— 一个实体身上的 requirement 容器。
//
// ---------------------------------------------------------------------------
// 它跟 ModifierSystem 的关系
// ---------------------------------------------------------------------------
// 两者都是【实体级】的容器，并列挂在同一个 GameEffects::Instance 上：
//
//   ModifierSystem     "这个实体身上挂/受哪些 modifier 影响"
//   RequirementSystem  "这个实体的哪些 requirement 成立"
//
// modifier 是否生效取决于 requirement 的求值结果，所以两者经常一起用。
//
// ---------------------------------------------------------------------------
// 覆盖率
// ---------------------------------------------------------------------------
// 15 个方法，symdb 认得 15 个（100%）。这是本次覆盖最好的区域之一。
// ============================================================================

#include <cstdint>
#include <memory>
#include <string>
#include <vector>

#include "Civ6SDK/Core/GameCoreFunction.h"
#include "Civ6SDK/Internal/Sret.h"

namespace GameEffects {

class Instance;
class IModifierObject;
class IRequirement;
class IRequirementDefinition;
class IRequirementSet;
class IRequirementSetDefinition;

// ===========================================================================
// RequirementSystem
// ===========================================================================
class RequirementSystem {
public:
    RequirementSystem(const RequirementSystem&) = delete;
    RequirementSystem& operator=(const RequirementSystem&) = delete;

    // ---- 注册定义 ----

    // 0x943560  void AddRequirementDefinition(shared_ptr<IRequirementDefinition>)
    void AddRequirementDefinition(std::shared_ptr<IRequirementDefinition> def) const {
        Fn_AddDef()(this, std::move(def));
    }

    // 0x9437A0  void AddRequirementSetDefinition(shared_ptr<IRequirementSetDefinition>)
    void AddRequirementSetDefinition(std::shared_ptr<IRequirementSetDefinition> def) const {
        Fn_AddSetDef()(this, std::move(def));
    }

    // ---- 查询定义 ----

    // 0x9555E0  shared_ptr<IRequirementDefinition> GetRequirementDefinition(const string&) const
    std::shared_ptr<IRequirementDefinition> GetRequirementDefinition(
            const std::string& name) const {
        return Fn_GetDef()(this, &name);
    }

    // 0x955D70  shared_ptr<IRequirementSetDefinition> GetRequirementSetDefinition(const string&) const
    std::shared_ptr<IRequirementSetDefinition> GetRequirementSetDefinition(
            const std::string& name) const {
        return Fn_GetSetDef()(this, &name);
    }

    // ---- 查询实例 ----

    // 0x955510  shared_ptr<IRequirement> GetRequirement(int) const
    std::shared_ptr<IRequirement> GetRequirement(int id) const {
        return Fn_GetReqById()(this, id);
    }

    // 0x9550B0  shared_ptr<IRequirement> GetRequirement(const shared_ptr<IModifierObject>&) const
    std::shared_ptr<IRequirement> GetRequirement(
            const std::shared_ptr<IModifierObject>& owner) const {
        return Fn_GetReqByObj()(this, &owner);
    }

    // 0x955CA0  shared_ptr<IRequirementSet> GetRequirementSet(int) const
    std::shared_ptr<IRequirementSet> GetRequirementSet(int id) const {
        return Fn_GetSetById()(this, id);
    }

    // 0x955840  shared_ptr<IRequirementSet> GetRequirementSet(const shared_ptr<IModifierObject>&) const
    std::shared_ptr<IRequirementSet> GetRequirementSet(
            const std::shared_ptr<IModifierObject>& owner) const {
        return Fn_GetSetByObj()(this, &owner);
    }

    // ---- 枚举（sret）----
    //
    // 这几个按值返回引擎容器，用 SretBuffer 接收、SretSpan 只读迭代。
    // 详见 Civ6SDK/Internal/Sret.h。

    // 0x950700  vector<shared_ptr<IRequirement>> GetAllRequirements() const
    Civ6SDK::Internal::SretSpan<std::shared_ptr<IRequirement>> GetAllRequirementsRaw() const {
        Civ6SDK::Internal::SretBuffer buf;
        Fn_GetAllReqSret()(this, &buf);
        return Civ6SDK::Internal::SretSpan<std::shared_ptr<IRequirement>>::From(buf);
    }

    // 0x9505B0  vector<shared_ptr<IRequirementSet>> GetAllRequirementSets() const
    Civ6SDK::Internal::SretSpan<std::shared_ptr<IRequirementSet>> GetAllRequirementSetsRaw() const {
        Civ6SDK::Internal::SretBuffer buf;
        Fn_GetAllSetsSret()(this, &buf);
        return Civ6SDK::Internal::SretSpan<std::shared_ptr<IRequirementSet>>::From(buf);
    }

    // 0x956350  vector<shared_ptr<IRequirement>> GetRequirementsReferencing(obj) const
    Civ6SDK::Internal::SretSpan<std::shared_ptr<IRequirement>> GetRequirementsReferencingRaw(
            const std::shared_ptr<IModifierObject>& obj) const {
        Civ6SDK::Internal::SretBuffer buf;
        Fn_GetReqRefSret()(this, &obj, &buf);
        return Civ6SDK::Internal::SretSpan<std::shared_ptr<IRequirement>>::From(buf);
    }

    // 0x955EC0  vector<shared_ptr<IRequirementSet>> GetRequirementSetsReferencing(obj) const
    Civ6SDK::Internal::SretSpan<std::shared_ptr<IRequirementSet>> GetRequirementSetsReferencingRaw(
            const std::shared_ptr<IModifierObject>& obj) const {
        Civ6SDK::Internal::SretBuffer buf;
        Fn_GetSetRefSret()(this, &obj, &buf);
        return Civ6SDK::Internal::SretSpan<std::shared_ptr<IRequirementSet>>::From(buf);
    }

    // ---- 内部维护 ----

    // 0x95B830  void Initialize(void)
    void Initialize() const { Fn_Initialize()(this); }

private:
    using Self = const RequirementSystem*;

    static Civ6SDK::GameCoreFunction<void(__fastcall*)(Self, std::shared_ptr<IRequirementDefinition>)>&
    Fn_AddDef() {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(Self, std::shared_ptr<IRequirementDefinition>)> f{
            "?AddRequirementDefinition@RequirementSystem@GameEffects@@QEAAXV?$shared_ptr@VIRequirementDefinition@GameEffects@@@std@@@Z", 0x9435a0 };
        return f;
    }
    static Civ6SDK::GameCoreFunction<void(__fastcall*)(Self, std::shared_ptr<IRequirementSetDefinition>)>&
    Fn_AddSetDef() {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(Self, std::shared_ptr<IRequirementSetDefinition>)> f{
            "?AddRequirementSetDefinition@RequirementSystem@GameEffects@@QEAAXV?$shared_ptr@VIRequirementSetDefinition@GameEffects@@@std@@@Z", 0x9437e0 };
        return f;
    }
    static Civ6SDK::GameCoreFunction<std::shared_ptr<IRequirementDefinition>(__fastcall*)(
            Self, const std::string*)>& Fn_GetDef() {
        static Civ6SDK::GameCoreFunction<std::shared_ptr<IRequirementDefinition>(__fastcall*)(
            Self, const std::string*)> f{
            "?GetRequirementDefinition@RequirementSystem@GameEffects@@QEBA?AV?$shared_ptr@VIRequirementDefinition@GameEffects@@@std@@AEBV?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@4@@Z", 0x955620 };
        return f;
    }
    static Civ6SDK::GameCoreFunction<std::shared_ptr<IRequirementSetDefinition>(__fastcall*)(
            Self, const std::string*)>& Fn_GetSetDef() {
        static Civ6SDK::GameCoreFunction<std::shared_ptr<IRequirementSetDefinition>(__fastcall*)(
            Self, const std::string*)> f{
            "?GetRequirementSetDefinition@RequirementSystem@GameEffects@@QEBA?AV?$shared_ptr@VIRequirementSetDefinition@GameEffects@@@std@@AEBV?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@4@@Z", 0x955db0 };
        return f;
    }
    static Civ6SDK::GameCoreFunction<std::shared_ptr<IRequirement>(__fastcall*)(Self, int)>&
    Fn_GetReqById() {
        static Civ6SDK::GameCoreFunction<std::shared_ptr<IRequirement>(__fastcall*)(Self, int)> f{
            "?GetRequirement@RequirementSystem@GameEffects@@QEAA?AV?$shared_ptr@VIRequirement@GameEffects@@@std@@H@Z", 0x955550 };
        return f;
    }
    static Civ6SDK::GameCoreFunction<std::shared_ptr<IRequirement>(__fastcall*)(
            Self, const std::shared_ptr<IModifierObject>*)>& Fn_GetReqByObj() {
        static Civ6SDK::GameCoreFunction<std::shared_ptr<IRequirement>(__fastcall*)(
            Self, const std::shared_ptr<IModifierObject>*)> f{
            "?GetRequirement@RequirementSystem@GameEffects@@QEAA?AV?$shared_ptr@VIRequirement@GameEffects@@@std@@AEBV?$shared_ptr@VIModifierObject@GameEffects@@@4@0AEBV?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@4@@Z", 0x9550f0 };
        return f;
    }
    static Civ6SDK::GameCoreFunction<std::shared_ptr<IRequirementSet>(__fastcall*)(Self, int)>&
    Fn_GetSetById() {
        static Civ6SDK::GameCoreFunction<std::shared_ptr<IRequirementSet>(__fastcall*)(Self, int)> f{
            "?GetRequirementSet@RequirementSystem@GameEffects@@QEAA?AV?$shared_ptr@VIRequirementSet@GameEffects@@@std@@H@Z", 0x955ce0 };
        return f;
    }
    static Civ6SDK::GameCoreFunction<std::shared_ptr<IRequirementSet>(__fastcall*)(
            Self, const std::shared_ptr<IModifierObject>*)>& Fn_GetSetByObj() {
        static Civ6SDK::GameCoreFunction<std::shared_ptr<IRequirementSet>(__fastcall*)(
            Self, const std::shared_ptr<IModifierObject>*)> f{
            "?GetRequirementSet@RequirementSystem@GameEffects@@QEAA?AV?$shared_ptr@VIRequirementSet@GameEffects@@@std@@AEBV?$shared_ptr@VIModifierObject@GameEffects@@@4@0AEBV?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@4@@Z", 0x955880 };
        return f;
    }
    static Civ6SDK::GameCoreFunction<void(__fastcall*)(Self, Civ6SDK::Internal::SretBuffer*)>&
    Fn_GetAllReqSret() {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(Self, Civ6SDK::Internal::SretBuffer*)> f{
            "?GetAllRequirements@RequirementSystem@GameEffects@@QEBA?AV?$vector@V?$shared_ptr@VIRequirement@GameEffects@@@std@@U?$Allocator@V?$shared_ptr@VIRequirement@GameEffects@@@std@@@Memory@GameEffects@@@std@@XZ", 0x950730 };
        return f;
    }
    static Civ6SDK::GameCoreFunction<void(__fastcall*)(Self, Civ6SDK::Internal::SretBuffer*)>&
    Fn_GetAllSetsSret() {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(Self, Civ6SDK::Internal::SretBuffer*)> f{
            "?GetAllRequirementSets@RequirementSystem@GameEffects@@QEBA?AV?$vector@V?$shared_ptr@VIRequirementSet@GameEffects@@@std@@U?$Allocator@V?$shared_ptr@VIRequirementSet@GameEffects@@@std@@@Memory@GameEffects@@@std@@XZ", 0x9505e0 };
        return f;
    }
    static Civ6SDK::GameCoreFunction<void(__fastcall*)(Self, const std::shared_ptr<IModifierObject>*, Civ6SDK::Internal::SretBuffer*)>&
    Fn_GetReqRefSret() {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(Self, const std::shared_ptr<IModifierObject>*, Civ6SDK::Internal::SretBuffer*)> f{
            "?GetRequirementsReferencing@RequirementSystem@GameEffects@@QEBA?AV?$vector@V?$shared_ptr@VIRequirement@GameEffects@@@std@@U?$Allocator@V?$shared_ptr@VIRequirement@GameEffects@@@std@@@Memory@GameEffects@@@std@@AEBV?$shared_ptr@VIModifierObject@GameEffects@@@4@@Z", 0x956390 };
        return f;
    }
    static Civ6SDK::GameCoreFunction<void(__fastcall*)(Self, const std::shared_ptr<IModifierObject>*, Civ6SDK::Internal::SretBuffer*)>&
    Fn_GetSetRefSret() {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(Self, const std::shared_ptr<IModifierObject>*, Civ6SDK::Internal::SretBuffer*)> f{
            "?GetRequirementSetsReferencing@RequirementSystem@GameEffects@@QEBA?AV?$vector@V?$shared_ptr@VIRequirementSet@GameEffects@@@std@@U?$Allocator@V?$shared_ptr@VIRequirementSet@GameEffects@@@std@@@Memory@GameEffects@@@std@@AEBV?$shared_ptr@VIModifierObject@GameEffects@@@4@@Z", 0x955f00 };
        return f;
    }

    static Civ6SDK::GameCoreFunction<void(__fastcall*)(Self)>& Fn_Initialize() {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(Self)> f{
            "?Initialize@RequirementSystem@GameEffects@@QEAAXXZ", 0x95b870 };
        return f;
    }
};

// ===========================================================================
// IRequirementDefinition 虚表槽位 → 见 Requirements.h
// 这里只前向声明，避免循环依赖。
// ===========================================================================

}  // namespace GameEffects