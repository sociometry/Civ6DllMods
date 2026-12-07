#pragma once
// ============================================================================
// Civ6SDK/GameCore/Collections/Collections.h
//
// GameEffects::Collections —— SQL 集合（COLLECTIONS）的运行时视图。
//
// ---------------------------------------------------------------------------
// 集合是干什么的
// ---------------------------------------------------------------------------
// modifier 和 requirement 都要"对一组对象生效"。这个"一组"就是 Collection。
// SQL 里写作 <Row CollectionType="COLLECTION_PLAYER_UNITS">，引擎在运行时把
// 它求值成一组 IModifierObject。
//
// 所有集合共有的接口是虚表里的这几槽：
//
//   Items(out, requester)  求值，把结果填进 out
//   References(obj)        这个对象在不在集合里
//   AddItem / RemoveItem   手动增删（少数可变集合）
//   Initialize(params)     用 SQL 参数初始化
//   Invalidate            标记缓存失效，下次求值重算
//
// 具体子类（PlayerUnits / CityDistricts / AllianceTradeRoutes ...）只覆写
// OnInitialize（怎么根据参数求值），其余继承 SimpleCollection。
//
// ---------------------------------------------------------------------------
// 只收 symdb 认得的
// ---------------------------------------------------------------------------
// Collections 是本次覆盖最差的区域：37 个类里多数只有 1-3 个方法可解析。
// 因为母类 SimpleCollection 的几个关键方法（OnInitialize / IsStreamingCollection）
// 在 symdb 里缺失。
//
// 这里只放能解析的那些，并把「缺什么」写清楚 —— 不要让人以为集合 API 是完整的。
// ============================================================================

#include <cstdint>
#include <memory>
#include <string>
#include <vector>

#include "Civ6SDK/Core/GameCoreFunction.h"
#include "Civ6SDK/Internal/Sret.h"
#include "Civ6SDK/GameCore/Entities/Common.h"
#include "Civ6SDK/GameCore/Effects/ModifierObject.h"

namespace GameEffects {

// 集合参数（SQL 里 CollectionType + 参数）。布局未取证，只作不透明引用。
struct CollectionParameters;

namespace Collections {

// ===========================================================================
// SimpleCollection —— 所有集合的基类
//
// 注意：UpdateCollection / OnInitialize / IsStreamingCollection /
//       GetOnItemsAddedOrRemoved 这几个在 symdb 里【没有】，
//       所以这里不声明 —— 声明了也只是运行时静默失败。
//       需要它们时用虚表槽号直接调（见下方 kCollSlot* 常量）。
// ===========================================================================
class SimpleCollection {
public:
    // ---- 求值 ----

    // 0x88AB30  求值：把集合当前的内容填进 out
    //
    // 引擎的签名是 bool Items(std::vector<shared_ptr<IModifierObject>,
    //   Memory::Allocator<...>>& out) —— 输出参数，不是返回值。
    // 所以可以直接用 SretBuffer 接收（布局同为 24 字节），
    // 但整个 vector 由【引擎】分配，我们只读。
    //
    // 返回值 = 求值是否成功。失败时 out 内容未定义。
    Civ6SDK::Internal::SretSpan<std::shared_ptr<IModifierObject>> Items() const {
        Civ6SDK::Internal::SretBuffer buf;
        Fn_Items()(this, &buf);
        return Civ6SDK::Internal::SretSpan<std::shared_ptr<IModifierObject>>::From(buf);
    }

    // 这个对象在不在集合里（走符号名）
    bool References(const std::shared_ptr<IModifierObject>& obj) const {
        return Fn_References()(this, &obj);
    }

    // 手动增删（可变集合才有效果，只读集合是空实现）
    void AddItem(std::shared_ptr<IModifierObject> obj) const {
        Fn_AddItem()(this, std::move(obj));
    }
    void RemoveItem(std::shared_ptr<IModifierObject> obj) const {
        Fn_RemoveItem()(this, std::move(obj));
    }

    // 标记缓存失效
    void Invalidate() const { Fn_Invalidate()(this); }

private:
    using Self = const SimpleCollection*;

    static Civ6SDK::GameCoreFunction<bool(__fastcall*)(Self, Civ6SDK::Internal::SretBuffer*)>&
    Fn_Items() {
        static Civ6SDK::GameCoreFunction<bool(__fastcall*)(Self, Civ6SDK::Internal::SretBuffer*)> f{
            "?Items@SimpleCollection@Collections@GameEffects@@UEAA_NAEAV?$vector@V?$shared_ptr@VIModifierObject@GameEffects@@@std@@U?$Allocator@V?$shared_ptr@VIModifierObject@GameEffects@@@std@@@Memory@GameEffects@@@std@@@Z", 0x88ab90 };
        return f;
    }

    static Civ6SDK::GameCoreFunction<bool(__fastcall*)(Self, const std::shared_ptr<IModifierObject>*)>&
    Fn_References() {
        static Civ6SDK::GameCoreFunction<bool(__fastcall*)(Self, const std::shared_ptr<IModifierObject>*)> f{
            "?References@SimpleCollection@Collections@GameEffects@@UEBA_NAEBV?$shared_ptr@VIModifierObject@GameEffects@@@std@@@Z", 0x88ee00 };
        return f;
    }
    static Civ6SDK::GameCoreFunction<void(__fastcall*)(Self, std::shared_ptr<IModifierObject>)>&
    Fn_AddItem() {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(Self, std::shared_ptr<IModifierObject>)> f{
            "?AddItem@SimpleCollection@Collections@GameEffects@@MEAAXV?$shared_ptr@VIModifierObject@GameEffects@@@std@@@Z", 0x891890 };
        return f;
    }
    static Civ6SDK::GameCoreFunction<void(__fastcall*)(Self, std::shared_ptr<IModifierObject>)>&
    Fn_RemoveItem() {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(Self, std::shared_ptr<IModifierObject>)> f{
            "?RemoveItem@SimpleCollection@Collections@GameEffects@@MEAAXV?$shared_ptr@VIModifierObject@GameEffects@@@std@@@Z", 0x891d90 };
        return f;
    }
    static Civ6SDK::GameCoreFunction<void(__fastcall*)(Self)>& Fn_Invalidate() {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(Self)> f{
            "?Invalidate@SimpleCollection@Collections@GameEffects@@IEAAXXZ", 0x95c0c0 };
        return f;
    }
};

// ===========================================================================
// 集合虚表槽位（未全部取证，仅列已确认的）
//
// 说明：因为几个关键方法在 symdb 里缺失，这里保留槽号常量作为逃生口 ——
// 需要调它们时用 Civ6SDK::Internal::VTableSlot<N>(collection) 直接取。
// ===========================================================================
enum CollectionVTableSlot : int {
    kCollectionSlotItems          = 9,    // bool Items(out, requester)
    kCollectionSlotReferences     = 10,   // bool References(obj)
    kCollectionSlotAddItem        = 11,
    kCollectionSlotRemoveItem     = 12,
    kCollectionSlotInitialize     = 13,
    kCollectionSlotInvalidate     = 14,
};

}  // namespace Collections
}  // namespace GameEffects