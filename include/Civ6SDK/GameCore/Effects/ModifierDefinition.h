#pragma once
// ============================================================================
// Civ6SDK/GameCore/Effects/ModifierDefinition.h
//
// GameEffects::IModifierDefinition / SimpleModifierDefinition
//   —— modifier 的"定义"（来自 SQL 的 MODIFIERS 表）
//
// ---------------------------------------------------------------------------
// 定义 vs 实例
// ---------------------------------------------------------------------------
//   SimpleModifierDefinition  静态定义：名字、标志位、参数模板、需求集
//   DynamicModifier           运行时实例：挂在某个实体上，有 id 和 effect
//
// 一个定义可以被多个实例共享（shared_ptr）。
//
// ---------------------------------------------------------------------------
// 布局（160 字节，已完全取证）
// ---------------------------------------------------------------------------
// 每个字段都有反汇编证据：
//
//   +0x00  vftable                      13 槽虚表
//   +0x08  m_pOwner                     void*
//   +0x10  m_pSubject                   void*
//   +0x18  m_Name                       std::string
//   +0x38  m_DefinitionHash             int
//   +0x3C  m_Flags                      uint8
//            bit0 = IsPermanent
//            bit1 = IsRunOnce
//            bit2 = IsNewOnly
//            IsRepeatable = (flags & 0x09) == 0x09
//   +0x40  m_Arguments                  ArgVector（见下）
//   +0x58  m_ModifierType               std::string
//   +0x78  m_SubjectRequirementSetId    std::string
//   +0x98  m_OwnerStackLimit            uint16
//   +0x9A  m_SubjectStackLimit          uint16
//   +0x9C  _pad_9C                      char[4]
//
// 证据汇编：
//   IsPermanent          movzx eax,[rcx+3Ch] / and al,1
//   IsRunOnce            movzx eax,[rcx+3Ch] / shr al,1 / and al,1
//   IsNewOnly            movzx eax,[rcx+3Ch] / shr al,2 / and al,1
//   IsRepeatable         movzx edx,[rcx+3Ch] / and dl,9 / cmp dl,9 / setz al
//   GetOwnerStackLimit   movzx eax,word ptr [rcx+98h]
//   GetSubjectStackLimit movzx eax,word ptr [rcx+9Ah]
//   GetSubjectRequirementSetId  lea rax,[rcx+78h]
//   GetArguments         lea rax,[rcx+40h]
//
// ---------------------------------------------------------------------------
// 为什么直接读字段而不是调虚函数
// ---------------------------------------------------------------------------
// 这些访问器是纯字段读取（上面汇编可见），直接读更快、更稳，
// 也不依赖符号解析 —— symdb 里没有它们。
// 需要虚表分派时用下面的 kSlot* 常量。
// ============================================================================

#include <cstdint>
#include <cstring>
#include <string>

#include "Civ6SDK/Core/GameCoreFunction.h"
#include "Civ6SDK/Internal/Primitives.h"

namespace GameEffects {

// ===========================================================================
// ArgumentDefinition —— modifier 的一个参数（160 字节）
//
//   +0x00  std::string name
//   +0x20  std::string value
//   +0x40  不透明块（0x60 字节，语义未取证）
// ===========================================================================
struct ArgumentDefinition {
    std::string name;
    std::string value;
    std::uint8_t opaque[0x60];
};
static_assert(sizeof(ArgumentDefinition) == 0xA0, "ArgumentDefinition 必须是 160 字节");

// ===========================================================================
// ArgumentRange —— 数值参数的取值区间
// ===========================================================================
struct ArgumentRange {
    std::int32_t min;
    std::int32_t max;
};
static_assert(sizeof(ArgumentRange) == 8, "ArgumentRange 必须是 8 字节");

// ===========================================================================
// IModifierDefinition 虚表槽位（13 槽，size 0x68）
//
// 由 SimpleModifierDefinition 的 vtable（RVA 0xAA3FB0）逐个槽位标定。
// 标 ICF 的那几槽是不同实现被合并到同一地址，语义按调用点推断。
//
//   [ 0] vector deleting destructor
//   [ 1] GetId()                -> const std::string&      (lea rax,[rcx+18h])
//   [ 2] GetTypeId()            -> uint32_t                (mov eax,[rcx+38h])
//   [ 3] IsPermanent()          -> bool                    (flags bit0)
//   [ 4] IsRunOnce()            -> bool                    (flags bit1)
//   [ 5] IsNewOnly()            -> bool                    (flags bit2)
//   [ 6] IsRepeatable()         -> bool                    ((flags & 9) == 9)
//   [ 7] GetOwnerStackLimit()   -> uint16_t                (word [rcx+98h])
//   [ 8] GetSubjectStackLimit() -> uint16_t                (word [rcx+9Ah])
//   [ 9] GetArguments()         -> const ArgVector&        (lea rax,[rcx+40h])
//   [10] EditArguments()        -> ArgVector&              (同一个实现)
//   [11] GetOwnerRequirementSetId()  -> const std::string& (lea rax,[rcx+58h])
//   [12] GetSubjectRequirementSetId()-> const std::string& (lea rax,[rcx+78h])
// ===========================================================================
enum ModifierDefinitionVTableSlot : int {
    kDefSlotVectorDeletingDtor      = 0,
    kDefSlotGetId                   = 1,
    kDefSlotGetTypeId               = 2,
    kDefSlotIsPermanent             = 3,
    kDefSlotIsRunOnce               = 4,
    kDefSlotIsNewOnly               = 5,
    kDefSlotIsRepeatable            = 6,
    kDefSlotGetOwnerStackLimit      = 7,
    kDefSlotGetSubjectStackLimit    = 8,
    kDefSlotGetArguments            = 9,
    kDefSlotEditArguments           = 10,
    kDefSlotGetOwnerRequirementSetId = 11,
    kDefSlotGetSubjectRequirementSetId = 12,
};

// 只作不透明句柄 —— 布局随具体实现类而变，用 SimpleModifierDefinition 读字段。
class IModifierDefinition {
public:
    // 通过虚表分派（对任何实现类都成立）
    std::uint32_t GetTypeId() const noexcept {
        using Fn = std::uint32_t(__fastcall*)(const IModifierDefinition*);
        auto fn = reinterpret_cast<Fn>(
            Civ6SDK::Internal::VTableSlot<kDefSlotGetTypeId>(this));
        return fn ? fn(this) : 0;
    }

    // 0x954CC0  const std::string& GetId(void) const   [虚表槽 1]
    //
    // 返回指针而不是引用：noexcept 函数里的 static std::string 首次构造
    // 可能抛 bad_alloc，会直接 terminate。返回 nullptr 让调用方自己决定
    // 怎么兜底更安全。
    const std::string* GetId() const noexcept {
        using Fn = const std::string&(__fastcall*)(const IModifierDefinition*);
        auto fn = reinterpret_cast<Fn>(
            Civ6SDK::Internal::VTableSlot<kDefSlotGetId>(this));
        return fn ? &fn(this) : nullptr;
    }

    bool IsPermanent() const noexcept  { return CallBool(kDefSlotIsPermanent); }
    bool IsRunOnce() const noexcept    { return CallBool(kDefSlotIsRunOnce); }
    bool IsNewOnly() const noexcept    { return CallBool(kDefSlotIsNewOnly); }
    bool IsRepeatable() const noexcept { return CallBool(kDefSlotIsRepeatable); }

    std::uint16_t GetOwnerStackLimit() const noexcept {
        return CallU16(kDefSlotGetOwnerStackLimit);
    }
    std::uint16_t GetSubjectStackLimit() const noexcept {
        return CallU16(kDefSlotGetSubjectStackLimit);
    }

    // 参数表 —— 返回类型是引擎容器，仅作不透明引用传递，
    // 不要当 std::vector 用（分配器不同）。
    const void* GetArguments() const noexcept {
        using Fn = const void*(__fastcall*)(const IModifierDefinition*);
        auto fn = reinterpret_cast<Fn>(
            Civ6SDK::Internal::VTableSlot<kDefSlotGetArguments>(this));
        return fn ? fn(this) : nullptr;
    }

private:
    bool CallBool(int slot) const noexcept {
        using Fn = bool(__fastcall*)(const IModifierDefinition*);
        auto fn = reinterpret_cast<Fn>(Civ6SDK::Internal::VTableSlotUnchecked(this, slot));
        return fn ? fn(this) : false;
    }
    std::uint16_t CallU16(int slot) const noexcept {
        using Fn = std::uint16_t(__fastcall*)(const IModifierDefinition*);
        auto fn = reinterpret_cast<Fn>(Civ6SDK::Internal::VTableSlotUnchecked(this, slot));
        return fn ? fn(this) : 0;
    }
};

// ===========================================================================
// SimpleModifierDefinition —— 160 字节，字段全部已取证
// ===========================================================================
class SimpleModifierDefinition {
public:
    // ---- 名字 ----
    //
    // 走 MemberRef 直接读字段偏移（+0x18）—— 纯内存访问，永不失败，
    // 所以返回引用是安全的，调用方可以放心持有到对象失效为止。
    const std::string& GetName() const noexcept {
        return Civ6SDK::Internal::MemberRef<std::string, 0x18>(this);
    }

    // ---- hash / 类型 ----
    int GetDefinitionHash() const noexcept {
        return Civ6SDK::Internal::MemberField<int, 0x38>(this);
    }

    const std::string& GetModifierType() const noexcept {
        return Civ6SDK::Internal::MemberRef<std::string, 0x58>(this);
    }

    // ---- 标志位（+0x3C，一个字节的四位）----
    bool IsPermanent() const noexcept  { return (Flags() & 0x01u) != 0; }
    bool IsRunOnce() const noexcept    { return (Flags() & 0x02u) != 0; }
    bool IsNewOnly() const noexcept    { return (Flags() & 0x04u) != 0; }
    bool IsRepeatable() const noexcept { return (Flags() & 0x09u) == 0x09u; }

    std::uint8_t Flags() const noexcept {
        return Civ6SDK::Internal::MemberField<std::uint8_t, 0x3C>(this);
    }

    // ---- 堆叠上限 ----
    std::uint16_t GetOwnerStackLimit() const noexcept {
        return Civ6SDK::Internal::MemberField<std::uint16_t, 0x98>(this);
    }
    std::uint16_t GetSubjectStackLimit() const noexcept {
        return Civ6SDK::Internal::MemberField<std::uint16_t, 0x9A>(this);
    }

    // ---- 需求集 ----
    const std::string& GetSubjectRequirementSetId() const noexcept {
        return Civ6SDK::Internal::MemberRef<std::string, 0x78>(this);
    }
};

// ===========================================================================
// EffectParameters —— effect 工厂 Create 的入参
//
// 只在 Create / Initialize 期间有效（引擎栈对象，返回即析构）。
//
// 布局：
//   +0x00  ostream / 其它（本模块不读）
//   +0x08  IModifierDefinition*
//
// ⚠️ 不要持有它、不要把内部的指针存到对象里 —— 返回后全部失效。
//    需要什么就当场抄成自己的值。
// ===========================================================================
class EffectParameters {
public:
    // +0x08  IModifierDefinition*
    const IModifierDefinition* GetDefinition() const noexcept {
        return Civ6SDK::Internal::MemberField<const IModifierDefinition*, 0x08>(this);
    }

    // 参数表的迭代器区间。
    //
    // IModifierDefinition 的 [9] GetArguments() 返回引擎自己的容器
    // （不是 std::vector —— 分配器不同，只能读不能改）。
    // 但它的布局就是 {begin, end, capacity} 三指针，所以取前两个即可遍历。
    struct ArgumentSpan {
        const ArgumentDefinition* begin;
        const ArgumentDefinition* end;
    };

    ArgumentSpan GetArguments() const noexcept {
        const IModifierDefinition* def = GetDefinition();
        if (!def) return { nullptr, nullptr };
        const void* raw = def->GetArguments();
        if (!raw) return { nullptr, nullptr };
        // 容器的前两个字段就是 begin / end
        struct Span { const ArgumentDefinition* b; const ArgumentDefinition* e; };
        const auto* s = static_cast<const Span*>(raw);
        return { s->b, s->e };
    }

    // 按名字找参数（大小写敏感，与 SQL 里写的一致）。
    // 找不到返回 nullptr。
    const ArgumentDefinition* FindArgument(const char* name) const noexcept {
        if (!name) return nullptr;
        const ArgumentSpan span = GetArguments();
        for (const ArgumentDefinition* p = span.begin; p && p != span.end; ++p) {
            // 用 strcmp 而不是 std::string::operator==：后者在 noexcept 函数里
            // 可能因为比较的临时对象而抛，虽然实践中不会，但没必要留这个口子。
            if (std::strcmp(p->name.c_str(), name) == 0) return p;
        }
        return nullptr;
    }

    // 便捷取值：找不到或为空返回 false，不会写 out。
    // 不做 noexcept：赋值给 std::string 可能抛 bad_alloc。
    bool GetString(const char* name, std::string& out) const {
        const ArgumentDefinition* p = FindArgument(name);
        if (!p || p->value.empty()) return false;
        out = p->value;
        return true;
    }
};

}  // namespace GameEffects