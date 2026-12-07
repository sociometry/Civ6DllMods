#pragma once
// ============================================================================
// Civ6SDK/GameCore/Data/TypedVariantKeyedContainer.h
//
// Data::TypedVariantKeyedContainer —— Plot / City / Unit 上挂的"动态属性表"。
//
// ---------------------------------------------------------------------------
// 它是什么
// ---------------------------------------------------------------------------
// 一个 key(uint32) -> TypedVariant 的容器。Plot 的动态属性、玩家属性、
// 单位的自定义字段都走它。key 用 GameCore::Utilities::MakeHash 从名字算出来。
//
//   auto* props = plot->EditDynamicProperties();
//   std::int32_t old = props->GetInt(keyHash);
//   props->SetInt(keyHash, old + delta);
//
// ---------------------------------------------------------------------------
// 取证来源
// ---------------------------------------------------------------------------
// 全部来自 XP2 (基址 0x17F1C0000) 的 vtable + 反汇编：
//
//   Data::TypedVariantMap::vftable          RVA 0xABF160  （65 槽 / 520 字节）
//   Data::TypedVariantVectorMap::vftable    RVA 0xABF9F8
//   Data::TypedVariantVector::vftable       RVA 0xABFC60
//   Data::TypedVariantSingle::vftable       RVA 0xABF3E8
//   Data::VariantContainer::vftable         RVA 0xABF498
//
// 槽号是对照出来的：把 vtable 里每个指针换算成 RVA，再拿去 symdb 反查符号名，
// 语义与类型库里的 Data::TypedVariantKeyedContainer_vtbl 完全吻合。
//
// 关键实现（反编译确认）：
//   [11] FindVariant       rbtree 二叉搜索，查不到返回 nullptr
//   [12] FindVariant_2     const 版，同上
//   [13] GetVariant        查不到返回【全局空 variant 的地址】，不是 nullptr
//   [38] SetVariant_23     int：函数体里 *(_DWORD*)tmp = 2，即 type=kValueInt
//   [40] RemoveVariant     删除并发变更信号，返回是否真的删掉了
//   [41] CreateVariant     (key, valueType, modifierType)
//   [59] GetSize           TypedVariantMap 上是 mov eax,[rcx+0x50]；
//                          VectorMap 上是 (mpEnd - mpBegin) / 8
//   [60] Validate          检查每个 variant 的类型是否与 manager 注册的一致
//
// ---------------------------------------------------------------------------
// 分配器不同，只能读不能自己造
// ---------------------------------------------------------------------------
// 容器里的东西归引擎的 VariantManager 管，不要 new / delete / 手写 key。
// key 必须来自 MakeHash 或 VariantManager::RegisterKey。
//
// TypedVariant 内部可能持有 ArrayVariant（大数组走 VariantManager 的堆），
// 所以它是不可平凡复制的：要拷贝请走容器自己的 SetVariant / Copy，
// 由引擎处理 buffer 的所有权。
// ============================================================================

#include <cstdint>
#include <cstddef>
#include <cstring>

#include "Civ6SDK/Internal/Primitives.h"

namespace Data {

// ===========================================================================
// VariantValueType —— Data::VariantValueTypeToString (RVA 0x9A4930) 的 switch
// 逐条还原，21 个枚举值一个不差。
// ===========================================================================
enum VariantValueType : std::uint16_t {
    kValueNone                 = 0,
    kValueBool                 = 1,
    kValueInt                  = 2,
    kValueUInt                 = 3,
    kValueFloat                = 4,
    kValueChar                 = 5,
    kValueChar16               = 6,
    kValueGUID                 = 7,
    kValueVariantMap           = 8,
    kValueVariantVector        = 9,
    kValueTypedVariantMap      = 10,
    kValueTypedVariantVector   = 11,
    kValueCoord2DInt16         = 12,
    kValueCoord2DInt32         = 13,
    kValueCoord2DFloat         = 14,
    kValueCoord3DInt16         = 15,
    kValueCoord3DInt32         = 16,
    kValueCoord3DFloat         = 17,
    kValuePairInt16            = 18,
    kValuePairInt32            = 19,
    kValueInt64                = 20,
    kValueUInt64               = 21,
};

// ---------------------------------------------------------------------------
// VariantModifierType —— 数组修饰符。CreateVariant 里判定 a4 == dvt_Array
// 才把 modifiers 置 1，所以这里只保留确认过的两个值。
// ---------------------------------------------------------------------------
enum VariantModifierType : std::uint16_t {
    kModifierNone  = 0,
    kModifierArray = 1,
};

// ---------------------------------------------------------------------------
// VariantContainerTypes —— 各容器 GetType()（vtable 槽 1）的返回值，
// 直接从各 vtable 槽 1 的机器码 "mov eax, imm32; retn" 读出。
//
// TypedVariantMap 的槽 1 指向 RVA 0x4041d0（机器码 b8 02 00 00 00 c3），
// IDA 把它标成了某个 std::function lambda —— 那是自动分析的误标，
// 机器码就是返回 2，语义上等于 kContainerTypedVariantMap。
// ---------------------------------------------------------------------------
enum VariantContainerTypes : std::uint32_t {
    kContainerNone                  = 0,
    kContainerVariantVector         = 1,
    kContainerTypedVariantMap       = 2,
    kContainerTypedVariantVectorMap = 3,
    kContainerTypedVariantVector    = 4,
    kContainerTypedVariantSingle    = 5,
};

// ===========================================================================
// TypedVariant —— 带类型标签的值（24 字节）
//
//   +0x00  VariantValueType     type
//   +0x02  VariantModifierType  modifiers
//   +0x04  保留
//   +0x08  值；数组 / 字符串 / 容器时这里放指针
//   +0x0C  保留
//   +0x10  元素个数
//   +0x14  flags
//
// 布局取证：
//   TypedVariant::DestroySelf (RVA 0x9A15C0) 读 [this+20] 的 0x1000000 /
//   0x20000000 位、读 [this+8] 的指针、读 [this+16]；
//   TypedVariant::TypedVariant_3 (0x9A1250) 是清零 + 拷 dword[0] +
//   拷 xmmword[8..24]，恰好 24 字节。
//
// flags 的 0x20000000 位 = "这不是可参与算术的标量"（数组 / 映射 / 字符串）。
// 这个位在 TypedVariantManager::CreateVariant_5 里被显式写入
// （*(_DWORD *)&a2[20] = a6 | 0x20000000），所以不是猜的。
// ===========================================================================
struct TypedVariant {
    VariantValueType    type;         // +0x00
    VariantModifierType modifiers;    // +0x02
    std::uint32_t       reserved0;    // +0x04
    std::int32_t        value;        // +0x08  整数视图（float / bool 复用这 4 字节）
    std::uint32_t       reserved1;    // +0x0C
    std::uint32_t       elementCount; // +0x10
    std::uint32_t       flags;        // +0x14
};
static_assert(offsetof(TypedVariant, type) == 0x00, "type 必须在 +0x00");
static_assert(offsetof(TypedVariant, value) == 0x08, "值必须在 +0x08");
static_assert(offsetof(TypedVariant, elementCount) == 0x10, "元素个数在 +0x10");
static_assert(offsetof(TypedVariant, flags) == 0x14, "flags 在 +0x14");
static_assert(sizeof(TypedVariant) == 24, "TypedVariant 必须是 24 字节");

// ===========================================================================
// VariantContainer —— 基类（40 字节），槽 0..10
//
//   +0x00  vtable
//   +0x08  m_pkParent
//   +0x10  std::shared_ptr<VariantChangedSignal>   （16 字节）
//   +0x20  m_pkManager
//
// ---------------------------------------------------------------------------
// 槽 0..10 全表（按 TypedVariantMap::vftable 的 65 个指针逐个反查得到）
// ---------------------------------------------------------------------------
//   [0]  dtr_Data::VariantContainer              标量删除析构
//        **绝不调用**。容器的生命周期归引擎，谁 new 的谁管；手动调等于双重释放。
//
//   [1]  GetType                                  -> VariantContainerTypes
//   [2]  SetManager(VariantManager*)              **不要调用**。manager 由引擎
//        在构造/反序列化时注入，换掉它会让已有 variant 的 key 校验全错。
//
//   [3]  GetManager()                             const 视图，返回 +0x20
//   [4]  GetManager_2()                           与 [3] 同址（RVA 0x0989D0）
//   [5]  EditManager()                            与 [3] 同址
//        三个槽实现完全相同，只是名字不同（const / 非 const 重载在 vtable 里
//        各占一格）。这里按符号名各留一个包装，语义上等价。
//
//   [6]  SignalKeyValueChanged(key, const Variant*)         -> 主动发通知
//   [7]  SignalKeyValueChanged(key, const TypedVariant*)    同上，typed 版
//        反编译（RVA 0x9A4470 / 0x9A44C0）：
//          若本容器有 VariantChangedSignal -> 调用它的 Changed
//          否则若 m_pkParent 非空        -> 向上转发
//        正常通过 SetVariant_xx 改值时会自动发；只有绕过那些函数直接写
//        TypedVariant 内容时，才需要自己补一次。
//
//   [8]  BeginChanges                            RVA 0x9A2680（与 [9] 同址）
//   [9]  EndChanges                              RVA 0x9A2680
//   [10] SetChangedSignalState(bool)             关掉信号后再批量改，最后开回来
// ===========================================================================
class VariantContainer {
public:
    // ---- [0] / [2]：存在但故意不包装 ----
    //
    // [0] 是标量删除析构：调用即释放 this，插件永远不该走。
    // [2] 是 SetManager：manager 决定每个 key 的合法类型，引擎自己管。
    // 两者都保留在注释里，是为了让"65 槽齐全"这个说法站得住 ——
    // 看到编号跳过时能查到原因，而不是以为漏了。

    // ---- [1] 类型 ----
    VariantContainerTypes GetType() const noexcept {
        using Fn = VariantContainerTypes(__fastcall*)(const VariantContainer*);
        auto fn = reinterpret_cast<Fn>(Civ6SDK::Internal::VTableSlot<1>(this));
        return fn ? fn(this) : kContainerNone;
    }

    // ---- [3] / [4] / [5] manager ----
    //
    // 三个槽在 vtable 里各占一格，但指向同一个实现（RVA 0x0989D0）：
    //     const Data::TypedVariantManager *GetManager(...) { return this->m_pkManager; }
    // 按符号名分开包装，语义等价。

    const void* GetManager() const noexcept {
        using Fn = const void*(__fastcall*)(const VariantContainer*);
        auto fn = reinterpret_cast<Fn>(Civ6SDK::Internal::VTableSlot<3>(this));
        return fn ? fn(this) : nullptr;
    }

    const void* GetManager_2() const noexcept {
        using Fn = const void*(__fastcall*)(const VariantContainer*);
        auto fn = reinterpret_cast<Fn>(Civ6SDK::Internal::VTableSlot<4>(this));
        return fn ? fn(this) : nullptr;
    }

    const void* EditManager() const noexcept {
        using Fn = const void*(__fastcall*)(const VariantContainer*);
        auto fn = reinterpret_cast<Fn>(Civ6SDK::Internal::VTableSlot<5>(this));
        return fn ? fn(this) : nullptr;
    }

    // ---- [6] / [7] 主动发变更通知 ----
    //
    // 自己直接改过 TypedVariant 内容（没走 SetVariant_xx）之后调用，
    // 让监听者与 UI 重新取值。有 parent 时实现会自动向上转发。
    //
    // [6] 收 const Variant*（基础 variant），[7] 收 const TypedVariant*。
    // 两者是不同 Event 参数的 payload 类型，不要混用。

    void SignalKeyValueChanged(std::uint32_t key, const void* variant) noexcept {
        using Fn = void(__fastcall*)(VariantContainer*, std::uint32_t, const void*);
        auto fn = reinterpret_cast<Fn>(Civ6SDK::Internal::VTableSlot<6>(this));
        if (fn) fn(this, key, variant);
    }

    void SignalKeyValueChanged(std::uint32_t key, const TypedVariant* variant) noexcept {
        using Fn = void(__fastcall*)(VariantContainer*, std::uint32_t, const TypedVariant*);
        auto fn = reinterpret_cast<Fn>(Civ6SDK::Internal::VTableSlot<7>(this));
        if (fn) fn(this, key, variant);
    }

    // ---- [8] / [9] 批量修改的包裹 ----
    //
    // 两个槽指向同一实现（RVA 0x9A2680）。Begin/End 成对使用，
    // 中间的所有改动只发一次通知。
    void BeginChanges() noexcept { CallSlot<8>(); }
    void EndChanges() noexcept { CallSlot<9>(); }

    // ---- [10] 信号开关 ----
    bool SetChangedSignalState(bool enabled) noexcept {
        using Fn = bool(__fastcall*)(VariantContainer*, bool);
        auto fn = reinterpret_cast<Fn>(Civ6SDK::Internal::VTableSlot<10>(this));
        return fn ? fn(this, enabled) : false;
    }

private:
    template <std::size_t Slot>
    void CallSlot() noexcept {
        using Fn = void(__fastcall*)(VariantContainer*);
        auto fn = reinterpret_cast<Fn>(Civ6SDK::Internal::VTableSlot<Slot>(this));
        if (fn) fn(this);
    }

protected:
    void*        m_vtable;        // +0x00
    void*        m_pkParent;      // +0x08
    void*        m_pSignal;       // +0x10  std::shared_ptr<VariantChangedSignal>
    void*        m_pSignalCtrl;   // +0x18
    void*        m_pkManager;     // +0x20
};
static_assert(sizeof(VariantContainer) == 40, "VariantContainer 必须是 40 字节");

// ===========================================================================
// TypedVariantKeyedContainer —— 「key -> TypedVariant」视图（槽 11..64）
//
// 前 11 个槽（0..10）在 VariantContainer 里，这里从 [11] 接上 —— 不是漏了，
// 是两个类共用一条 vtable：VariantContainer 管类型 / manager / 变更信号，
// TypedVariantKeyedContainer 管按 key 存取。派生类（TypedVariantMap 等）在
// 布局上先放 40 字节的 VariantContainer，再接自己的存储。
//
// 想用基类那 11 个槽时，把指针转成 VariantContainer* 即可：
//
//   auto* base = reinterpret_cast<Data::VariantContainer*>(props);
//   base->BeginChanges();
//   props->SetInt(k, v);
//   base->EndChanges();
//
// ---------------------------------------------------------------------------
// 槽 11..64 全表
// ---------------------------------------------------------------------------
//   [11] FindVariant             查不到 -> nullptr
//   [12] FindVariant (const)     同上
//   [13] GetVariant              查不到 -> **全局空 variant 的地址**，不是 nullptr
//   [14] GetVariantAtIndex       按序遍历，越界返回同一个空 variant
//   [15] GetVariantAtIndex (const)
//   [16] SetVariant(TypedVariant*)          拷入
//   [17] SetVariant(const TypedVariant*)
//   [18..21] SetVariant(VariantMap / TypedVariantVectorMap /
//                       TypedVariantVector / TypedVariantMap)
//   [22] SetVariant(type, data, count, elemSize, flags)   ← 通用入口
//   [23..31] SetVariant 的定长指针重载
//            23 float*  24 uint64*  25 int64*  26 uint*  27 int*  28 bool*
//            29 uint8*  30 char*    31 char16*
//   [32..43] SetVariant 的按值重载 + Create*
//            32 char16* 33 char* 34 uint64 35 int64 36 float 37 uint 38 int 39 bool
//            40 RemoveVariant  41 CreateVariant  42 CreateVariantType
//            43 CreateRegisteredVariant
//   [44] Clear
//   [45..52] Copy / MoveFrom（容器整体或单项，分 typed/basic 两套）
//   [53..58] operator=（同类型 / 跨类型容器）
//   [59] GetSize
//   [60] Validate
//   [61..64] 序列化（Unserialize / Serialize / SerializeHeader / SerializeMember）
//
// 本文件只包装了日常会用到的那些；[14]/[16..21]/[43]/[45..58]/[61..64]
// 未包装 —— 它们的参数是 eastl 容器或序列化流，需要额外引入对应类型定义。
// 槽号都写在上面，要用时按 VTableSlot<N> 自己接。
// ===========================================================================
class TypedVariantKeyedContainer {
public:
    // ---- 读 ----

    // [11] 查不到返回 nullptr
    TypedVariant* Find(std::uint32_t key) noexcept {
        using Fn = TypedVariant*(__fastcall*)(TypedVariantKeyedContainer*, std::uint32_t);
        auto fn = reinterpret_cast<Fn>(Civ6SDK::Internal::VTableSlot<11>(this));
        return fn ? fn(this, key) : nullptr;
    }

    // [12] const 版，查不到返回 nullptr
    const TypedVariant* Find(std::uint32_t key) const noexcept {
        using Fn = const TypedVariant*(__fastcall*)(const TypedVariantKeyedContainer*, std::uint32_t);
        auto fn = reinterpret_cast<Fn>(Civ6SDK::Internal::VTableSlot<12>(this));
        return fn ? fn(this, key) : nullptr;
    }

    // [13] ⚠️ 永不返回 nullptr —— 查不到时给的是全局空 variant 的地址
    //      （RVA 0xB90808〔旧版坐标，新版未定位〕，24 字节全 0，type = kValueNone）。
    const TypedVariant* Get(std::uint32_t key) const noexcept {
        using Fn = const TypedVariant*(__fastcall*)(const TypedVariantKeyedContainer*, std::uint32_t);
        auto fn = reinterpret_cast<Fn>(Civ6SDK::Internal::VTableSlot<13>(this));
        return fn ? fn(this, key) : nullptr;
    }

    // ---- 写 ----
    //
    // 每个 SetVariant_NN 都是"先把类型标签写死，再写值"。
    // 槽号 -> 类型的对应关系是从各槽目标函数里反编译读出来的，
    // 例如 [38] 的函数体里有 *(_DWORD *)tmp = 2，即 kValueInt。

    TypedVariant* SetBool(std::uint32_t key, bool v) noexcept {          // [39] type=1
        using Fn = TypedVariant*(__fastcall*)(TypedVariantKeyedContainer*, std::uint32_t, bool);
        auto fn = reinterpret_cast<Fn>(Civ6SDK::Internal::VTableSlot<39>(this));
        return fn ? fn(this, key, v) : nullptr;
    }

    TypedVariant* SetInt(std::uint32_t key, std::int32_t v) noexcept {   // [38] type=2
        using Fn = TypedVariant*(__fastcall*)(TypedVariantKeyedContainer*, std::uint32_t, std::int32_t);
        auto fn = reinterpret_cast<Fn>(Civ6SDK::Internal::VTableSlot<38>(this));
        return fn ? fn(this, key, v) : nullptr;
    }

    TypedVariant* SetUInt(std::uint32_t key, std::uint32_t v) noexcept {  // [37] type=3
        using Fn = TypedVariant*(__fastcall*)(TypedVariantKeyedContainer*, std::uint32_t, std::uint32_t);
        auto fn = reinterpret_cast<Fn>(Civ6SDK::Internal::VTableSlot<37>(this));
        return fn ? fn(this, key, v) : nullptr;
    }

    TypedVariant* SetFloat(std::uint32_t key, float v) noexcept {         // [36] type=4
        using Fn = TypedVariant*(__fastcall*)(TypedVariantKeyedContainer*, std::uint32_t, float);
        auto fn = reinterpret_cast<Fn>(Civ6SDK::Internal::VTableSlot<36>(this));
        return fn ? fn(this, key, v) : nullptr;
    }

    TypedVariant* SetInt64(std::uint32_t key, std::int64_t v) noexcept {  // [35] type=20
        using Fn = TypedVariant*(__fastcall*)(TypedVariantKeyedContainer*, std::uint32_t, std::int64_t);
        auto fn = reinterpret_cast<Fn>(Civ6SDK::Internal::VTableSlot<35>(this));
        return fn ? fn(this, key, v) : nullptr;
    }

    TypedVariant* SetUInt64(std::uint32_t key, std::uint64_t v) noexcept { // [34] type=21
        using Fn = TypedVariant*(__fastcall*)(TypedVariantKeyedContainer*, std::uint32_t, std::uint64_t);
        auto fn = reinterpret_cast<Fn>(Civ6SDK::Internal::VTableSlot<34>(this));
        return fn ? fn(this, key, v) : nullptr;
    }

    // [27] SetVariant_12 —— 裸 int 指针版（别和 [23] 的 float* 混）
    TypedVariant* SetIntPtr(std::uint32_t key, const std::int32_t* v, std::uint32_t count) noexcept {
        using Fn = TypedVariant*(__fastcall*)(TypedVariantKeyedContainer*, std::uint32_t,
                                             const std::int32_t*, std::uint32_t);
        auto fn = reinterpret_cast<Fn>(Civ6SDK::Internal::VTableSlot<27>(this));
        return fn ? fn(this, key, v, count) : nullptr;
    }

    // [22] 通用入口：上面的便捷函数最终都落到这里。
    // 参数顺序对照 TypedVariantManager::CreateVariant_5：
    //   type / data / count / elemSize / flags
    TypedVariant* SetVariant(std::uint32_t key, VariantValueType type, const void* data,
                             std::uint32_t count, std::uint32_t elemSize,
                             std::uint32_t flags = 0) noexcept {
        using Fn = TypedVariant*(__fastcall*)(TypedVariantKeyedContainer*, std::uint32_t,
                                             VariantValueType, const void*,
                                             std::uint32_t, std::uint32_t, std::uint32_t);
        auto fn = reinterpret_cast<Fn>(Civ6SDK::Internal::VTableSlot<22>(this));
        return fn ? fn(this, key, type, data, count, elemSize, flags) : nullptr;
    }

    // ---- 创建 / 删除 ----

    // [41] 只建不赋值
    TypedVariant* Create(std::uint32_t key, VariantValueType type,
                         VariantModifierType modifier = kModifierNone) noexcept {
        using Fn = TypedVariant*(__fastcall*)(TypedVariantKeyedContainer*, std::uint32_t,
                                             VariantValueType, VariantModifierType);
        auto fn = reinterpret_cast<Fn>(Civ6SDK::Internal::VTableSlot<41>(this));
        return fn ? fn(this, key, type, modifier) : nullptr;
    }

    // [42] 同上，modifier 固定为 0
    TypedVariant* CreateType(std::uint32_t key, VariantValueType type) noexcept {
        using Fn = TypedVariant*(__fastcall*)(TypedVariantKeyedContainer*, std::uint32_t, VariantValueType);
        auto fn = reinterpret_cast<Fn>(Civ6SDK::Internal::VTableSlot<42>(this));
        return fn ? fn(this, key, type) : nullptr;
    }

    // [40] 返回"确实删掉了"（不存在时返回 false）
    bool Remove(std::uint32_t key) noexcept {
        using Fn = bool(__fastcall*)(TypedVariantKeyedContainer*, std::uint32_t);
        auto fn = reinterpret_cast<Fn>(Civ6SDK::Internal::VTableSlot<40>(this));
        return fn ? fn(this, key) : false;
    }

    // [44] 清空（传 nullptr = 全清）
    void Clear() noexcept {
        using Fn = void(__fastcall*)(TypedVariantKeyedContainer*, const void*);
        auto fn = reinterpret_cast<Fn>(Civ6SDK::Internal::VTableSlot<44>(this));
        if (fn) fn(this, nullptr);
    }

    // ---- 元信息 ----

    std::uint32_t GetSize() const noexcept {                              // [59]
        using Fn = std::uint32_t(__fastcall*)(const TypedVariantKeyedContainer*);
        auto fn = reinterpret_cast<Fn>(Civ6SDK::Internal::VTableSlot<59>(this));
        return fn ? fn(this) : 0;
    }

    bool Validate() const noexcept {                                      // [60]
        using Fn = bool(__fastcall*)(const TypedVariantKeyedContainer*);
        auto fn = reinterpret_cast<Fn>(Civ6SDK::Internal::VTableSlot<60>(this));
        return fn ? fn(this) : false;
    }

    VariantContainerTypes GetType() const noexcept {                      // [1]
        using Fn = VariantContainerTypes(__fastcall*)(const TypedVariantKeyedContainer*);
        auto fn = reinterpret_cast<Fn>(Civ6SDK::Internal::VTableSlot<1>(this));
        return fn ? fn(this) : kContainerNone;
    }

    // =======================================================================
    // 便捷读（值语义）
    //
    // 不存在 / 类型不匹配 -> 返回 fallback。
    // 需要区分"真的是 0"和"没有这一项"时用 Find() 自己判 nullptr。
    // =======================================================================

    std::int32_t GetInt(std::uint32_t key, std::int32_t fallback = 0) const noexcept {
        const TypedVariant* v = Find(key);
        if (!v || !IsNumeric(*v)) return fallback;
        return v->value;
    }

    float GetFloat(std::uint32_t key, float fallback = 0.0f) const noexcept {
        const TypedVariant* v = Find(key);
        if (!v || v->type != kValueFloat) return fallback;
        float out = fallback;
        std::memcpy(&out, &v->value, sizeof(out));
        return out;
    }

    bool GetBool(std::uint32_t key, bool fallback = false) const noexcept {
        const TypedVariant* v = Find(key);
        if (!v || v->type != kValueBool) return fallback;
        return v->value != 0;
    }

    // 这一项是不是可参与算术的标量。
    //
    // 判据来自 CreateVariant_5 写入的 flags 位 0x20000000（数组 / 映射 /
    // 字符串），再叠加 VariantValueType 白名单。
    static bool IsNumeric(const TypedVariant& v) noexcept {
        if ((v.flags & 0x20000000u) != 0) return false;
        switch (v.type) {
        case kValueBool:
        case kValueInt:
        case kValueUInt:
        case kValueFloat:
        case kValueChar:
        case kValueInt64:
        case kValueUInt64:
            return true;
        default:
            return false;
        }
    }
};

// ===========================================================================
// 具体容器
//
// 它们共享同一套虚表布局，只是存储结构不同。列出来是为了让 sizeof 正确
// （有些调用点按 sizeof 做 memcpy / memmove）。
//
//   TypedVariantMap        +0x28  eastl::map<key, TypedVariant>      48 字节
//   TypedVariantVectorMap  +0x28  eastl::vector<KeyedTypedVariant>   24 字节
//   TypedVariantSingle     +0x28  TypedVariant                       24 字节
//
// 这三个 sizeof 与 IDA 类型库里的 Data::TypedVariantMap /
// Data::TypedVariantVectorMap / Data::TypedVariantSingle 完全一致。
// ===========================================================================
class TypedVariantMap : public TypedVariantKeyedContainer {
public:
    VariantContainer base;          // +0x00  40 字节
    std::uint8_t     m_mVariants[48]; // +0x28  eastl::map（48 字节）
};
static_assert(sizeof(TypedVariantMap) == 88, "TypedVariantMap 必须是 88 字节");

class TypedVariantVectorMap : public TypedVariantKeyedContainer {
public:
    VariantContainer base;          // +0x00  40 字节
    std::uint8_t     m_mVariants[32]; // +0x28  eastl::vector（32 字节）
};
static_assert(sizeof(TypedVariantVectorMap) == 72, "TypedVariantVectorMap 必须是 72 字节");

class TypedVariantSingle : public TypedVariantKeyedContainer {
public:
    VariantContainer base;          // +0x00  40 字节
    TypedVariant     m_kVariant;    // +0x28  24 字节
};
static_assert(sizeof(TypedVariantSingle) == 64, "TypedVariantSingle 必须是 64 字节");

}  // namespace Data
