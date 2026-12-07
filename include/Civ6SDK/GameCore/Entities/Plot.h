#pragma once
// ============================================================================
// Civ6SDK/GameCore/Entities/Plot.h
//
// GameCore::Map::Plot::Instance —— 游戏实体。
//
// ---------------------------------------------------------------------------
// 数据来源（双重验证）
// ---------------------------------------------------------------------------
// 1. GameCore_XP2_FinalRelease.map —— 2023 版完整符号表，签名是编译器产物
// 2. tools/rva_to_symbol.exe    —— 逐个确认该符号在 Loader 的 symdb 里存在
//
// 只收【两者都有】的函数：map 里有但 symdb 认不得的，写了也只是运行时
// 静默失败，不如留白。
//
// 注释里的 0xXXXXXX 是当前版本的 RVA（symdb 结果），换版本会变，
// 只作排查参照；实际调用走符号名，跨版本由 SymbolMatch 矫正。
//
// ---------------------------------------------------------------------------
// 这是"视图"类
// ---------------------------------------------------------------------------
// 对象归引擎所有，我们只拿指针调函数。没有构造函数、没有虚函数、
// 不 sizeof-依赖。
//
// 每个方法内部有一个 static 的 GameCoreFunction —— 它是 inline 函数里的
// 静态局部变量，C++ 保证跨 TU 唯一，所以符号只解析一次。
// ============================================================================

#include "Civ6SDK/Common/Types.h"                    // GameCore::PlotCoord
#include "Civ6SDK/GameCore/Data/TypedVariantKeyedContainer.h"
#include "Civ6SDK/GameCore/Entities/Common.h"
#include "Civ6SDK/Internal/Primitives.h"                // MemberField

namespace GameCore::Map {
namespace Plot {

class Instance {
public:
    // 0x05F080  GetCachedAppeal(void) const
    int GetCachedAppeal() const {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(const GameCore::Map::Plot::Instance*)> f{
            "?GetCachedAppeal@Instance@Plot@Map@GameCore@@QEBAHXZ", 0x05F080 };
        return f(this);
    }

    // 0x05ECA0  ClearCityAttributes(void)
    void ClearCityAttributes() {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Map::Plot::Instance*)> f{
            "?ClearCityAttributes@Instance@Plot@Map@GameCore@@MEAAXXZ", 0x05ECA0 };
        f(this);
    }

    // 0x05EFD0  YieldTypes) const
    int GetAdjacencyYield(GameCore::PlayerTypes a0, unsigned int a1, GameCore::DistrictTypes a2, GameCore::YieldTypes a3) const {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(const GameCore::Map::Plot::Instance*, GameCore::PlayerTypes, unsigned int, GameCore::DistrictTypes, GameCore::YieldTypes)> f{
            "?GetAdjacencyYield@Instance@Plot@Map@GameCore@@QEBAHW4PlayerTypes@4@IW4DistrictTypes@4@W4YieldTypes@4@@Z", 0x05EFD0 };
        return f(this, a0, a1, a2, a3);
    }

    // 0x05F030  GetAppeal(void) const
    int GetAppeal() const {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(const GameCore::Map::Plot::Instance*)> f{
            "?GetAppeal@Instance@Plot@Map@GameCore@@UEBAHXZ", 0x05F030 };
        return f(this);
    }

    // 0x05F0A0  ImprovementTypes) const
    int GetCountImprovementsAdjacent(GameCore::ImprovementTypes a0) const {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(const GameCore::Map::Plot::Instance*, GameCore::ImprovementTypes)> f{
            "?GetCountImprovementsAdjacent@Instance@Plot@Map@GameCore@@QEBAHW4ImprovementTypes@4@@Z", 0x05F0A0 };
        return f(this, a0);
    }

    // 0x05F170  GetDefenseModifier(void) const
    int GetDefenseModifier() const {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(const GameCore::Map::Plot::Instance*)> f{
            "?GetDefenseModifier@Instance@Plot@Map@GameCore@@UEBAHXZ", 0x05F170 };
        return f(this);
    }

    // 0x05F2D0  GetIndex(void) const
    int GetIndex() const {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(const GameCore::Map::Plot::Instance*)> f{
            "?GetIndex@Instance@Plot@Map@GameCore@@QEBAHXZ", 0x05F2D0 };
        return f(this);
    }

    // ---- 坐标 ----
    //
    // Plot::Instance 的坐标不在虚表上，是两个内联字段：+0x28 x / +0x2A y（int16）。
    //
    // 证据（三处独立反汇编同款）：
    //   GameEffects::Objects::Improvement::GetPlotLocation (0x954A60)：
    //       movsx ecx, word ptr [rax+28h]
    //       movsx eax, word ptr [rax+2Ah]
    //   TerrainTypeRefresh.cpp / AdjustPlotProperty.cpp 里也用同一对偏移。
    //
    // ⚠️ 与 IPlotInterface[2]（GetPlotLocation）返回的 GameCore::PlotCoord 不是
    // 同一个东西 —— 那个是 2×int32 的按值返回结构。这里读的是 Plot 内部字段。
    static constexpr std::size_t kOffsetX = 0x28;
    static constexpr std::size_t kOffsetY = 0x2A;

    std::int16_t GetX() const noexcept {
        return Civ6SDK::Internal::MemberField<std::int16_t, kOffsetX>(this);
    }
    std::int16_t GetY() const noexcept {
        return Civ6SDK::Internal::MemberField<std::int16_t, kOffsetY>(this);
    }
    // 组装成引擎惯用的 PlotCoord（2×int32）。
    GameCore::PlotCoord GetLocation() const noexcept {
        return GameCore::PlotCoord{ static_cast<std::int32_t>(GetX()),
                                    static_cast<std::int32_t>(GetY()) };
    }

    // ---- 动态属性 ----
    //
    // Plot 的动态属性容器。两个入口的差别只是"取可写还是只读"：
    //
    //   EditDynamicProperties()  0x05EF50  有则返回、无则创建（可写）
    //   GetDynamicProperties()   0x05F220  只读，无则返回 nullptr
    //
    // 走符号名而不是虚表槽：这两个都是 UEAA / UEBAA 的实函数，
    // symdb 里有，不需要猜槽位。
    Data::TypedVariantKeyedContainer* EditDynamicProperties() const {
        static Civ6SDK::GameCoreFunction<Data::TypedVariantKeyedContainer*(__fastcall*)(
            const GameCore::Map::Plot::Instance*)> f{
            "?EditDynamicProperties@Instance@Plot@Map@GameCore@@UEAAAEAVTypedVariantKeyedContainer@Data@@XZ", 0x05EF50 };
        return f(this);
    }

    // 注意签名：这个函数带一个 Properties::Types 参数（枚举），不是无参。
    // 原 SDK 里漏写了参数，mangled 少了 W4Types@Properties@34@，导致查不到符号。
    // 0x05F270 是无 mangled 的 _0 版本，走不了符号名，只作 RVA 兜底。
    const Data::TypedVariantKeyedContainer* GetDynamicProperties(
        std::int32_t types) const {
        static Civ6SDK::GameCoreFunction<const Data::TypedVariantKeyedContainer*(__fastcall*)(
            const GameCore::Map::Plot::Instance*, std::int32_t)> f{
            "?GetDynamicProperties@Instance@Plot@Map@GameCore@@UEBAAEBVTypedVariantKeyedContainer@Data@@W4Types@Properties@34@@Z", 0x05F220 };
        return f(this, types);
    }

    // 0x05F300  GetMovementCost(void) const
    int GetMovementCost() const {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(const GameCore::Map::Plot::Instance*)> f{
            "?GetMovementCost@Instance@Plot@Map@GameCore@@UEBAHXZ", 0x05F300 };
        return f(this);
    }

    // 0x05F400  GetNearestLandPlot(int) const
    GameCore::Map::Plot::Instance const* GetNearestLandPlot(int a0) const {
        static Civ6SDK::GameCoreFunction<GameCore::Map::Plot::Instance const*(__fastcall*)(const GameCore::Map::Plot::Instance*, int)> f{
            "?GetNearestLandPlot@Instance@Plot@Map@GameCore@@IEBAPEBV1234@H@Z", 0x05F400 };
        return f(this, a0);
    }

    // 0x05F610  GetWorkerCount(void) const
    int GetWorkerCount() const {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(const GameCore::Map::Plot::Instance*)> f{
            "?GetWorkerCount@Instance@Plot@Map@GameCore@@QEBAHXZ", 0x05F610 };
        return f(this);
    }

    // 0x05F680  YieldTypes) const
    int GetYield(GameCore::YieldTypes a0) const {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(const GameCore::Map::Plot::Instance*, GameCore::YieldTypes)> f{
            "?GetYield@Instance@Plot@Map@GameCore@@QEBAHW4YieldTypes@4@@Z", 0x05F680 };
        return f(this, a0);
    }

    // 0x05F6D0  PlayerTypes, bool) const
    int GetYield(GameCore::YieldTypes a0, GameCore::PlayerTypes a1, bool a2) const {
        static Civ6SDK::GameCoreFunction<int(__fastcall*)(const GameCore::Map::Plot::Instance*, GameCore::YieldTypes, GameCore::PlayerTypes, bool)> f{
            "?GetYield@Instance@Plot@Map@GameCore@@QEBAHW4YieldTypes@4@W4PlayerTypes@4@_N@Z", 0x05F6D0 };
        return f(this, a0, a1, a2);
    }

    // 0x05F720  HasCityAttributes(void) const
    bool HasCityAttributes() const {
        static Civ6SDK::GameCoreFunction<bool(__fastcall*)(const GameCore::Map::Plot::Instance*)> f{
            "?HasCityAttributes@Instance@Plot@Map@GameCore@@UEBA_NXZ", 0x05F720 };
        return f(this);
    }

    // 0x05F7A0  InitializeCityAttributes(void)
    void InitializeCityAttributes() {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Map::Plot::Instance*)> f{
            "?InitializeCityAttributes@Instance@Plot@Map@GameCore@@MEAAXXZ", 0x05F7A0 };
        f(this);
    }

    // 0x05F7B0  Instance const *) const
    bool IsAdjacent(GameCore::Map::Plot::Instance const* a0) const {
        static Civ6SDK::GameCoreFunction<bool(__fastcall*)(const GameCore::Map::Plot::Instance*, GameCore::Map::Plot::Instance const*)> f{
            "?IsAdjacent@Instance@Plot@Map@GameCore@@QEBA_NPEBV1234@@Z", 0x05F7B0 };
        return f(this, a0);
    }

    // 0x05F890  PlayerTypes) const
    bool IsAdjacentNotOwnedByPlayer(GameCore::PlayerTypes a0) const {
        static Civ6SDK::GameCoreFunction<bool(__fastcall*)(const GameCore::Map::Plot::Instance*, GameCore::PlayerTypes)> f{
            "?IsAdjacentNotOwnedByPlayer@Instance@Plot@Map@GameCore@@QEBA_NW4PlayerTypes@4@@Z", 0x05F890 };
        return f(this, a0);
    }

    // 0x05F960  IsAdjacentOwned(void) const
    bool IsAdjacentOwned() const {
        static Civ6SDK::GameCoreFunction<bool(__fastcall*)(const GameCore::Map::Plot::Instance*)> f{
            "?IsAdjacentOwned@Instance@Plot@Map@GameCore@@QEBA_NXZ", 0x05F960 };
        return f(this);
    }

    // 0x05FA30  PlayerTypes, bool) const
    bool IsAdjacentPlayer(GameCore::PlayerTypes a0, bool a1) const {
        static Civ6SDK::GameCoreFunction<bool(__fastcall*)(const GameCore::Map::Plot::Instance*, GameCore::PlayerTypes, bool)> f{
            "?IsAdjacentPlayer@Instance@Plot@Map@GameCore@@QEBA_NW4PlayerTypes@4@_N@Z", 0x05FA30 };
        return f(this, a0, a1);
    }

    // 0x05FB60  IsAdjacentToArea(int) const
    bool IsAdjacentToArea(int a0) const {
        static Civ6SDK::GameCoreFunction<bool(__fastcall*)(const GameCore::Map::Plot::Instance*, int)> f{
            "?IsAdjacentToArea@Instance@Plot@Map@GameCore@@QEBA_NH@Z", 0x05FB60 };
        return f(this, a0);
    }

    // 0x05FC30  IsAdjacentToLand(void) const
    bool IsAdjacentToLand() const {
        static Civ6SDK::GameCoreFunction<bool(__fastcall*)(const GameCore::Map::Plot::Instance*)> f{
            "?IsAdjacentToLand@Instance@Plot@Map@GameCore@@QEBA_NXZ", 0x05FC30 };
        return f(this);
    }

    // 0x05FD30  IsAdjacentToShallowWater(void) const
    bool IsAdjacentToShallowWater() const {
        static Civ6SDK::GameCoreFunction<bool(__fastcall*)(const GameCore::Map::Plot::Instance*)> f{
            "?IsAdjacentToShallowWater@Instance@Plot@Map@GameCore@@QEBA_NXZ", 0x05FD30 };
        return f(this);
    }

    // 0x05FE00  IsCoastalLand(int) const
    bool IsCoastalLand(int a0) const {
        static Civ6SDK::GameCoreFunction<bool(__fastcall*)(const GameCore::Map::Plot::Instance*, int)> f{
            "?IsCoastalLand@Instance@Plot@Map@GameCore@@QEBA_NH@Z", 0x05FE00 };
        return f(this, a0);
    }

    // 0x05FFA0  IsForcedWorkedState(void) const
    bool IsForcedWorkedState() const {
        static Civ6SDK::GameCoreFunction<bool(__fastcall*)(const GameCore::Map::Plot::Instance*)> f{
            "?IsForcedWorkedState@Instance@Plot@Map@GameCore@@QEBA_NXZ", 0x05FFA0 };
        return f(this);
    }

    // 0x060010  IsFreshWater(void) const
    bool IsFreshWater() const {
        static Civ6SDK::GameCoreFunction<bool(__fastcall*)(const GameCore::Map::Plot::Instance*)> f{
            "?IsFreshWater@Instance@Plot@Map@GameCore@@QEBA_NXZ", 0x060010 };
        return f(this);
    }

    // 0x060180  IsGoodyHut(void) const
    bool IsGoodyHut() const {
        static Civ6SDK::GameCoreFunction<bool(__fastcall*)(const GameCore::Map::Plot::Instance*)> f{
            "?IsGoodyHut@Instance@Plot@Map@GameCore@@QEBA_NXZ", 0x060180 };
        return f(this);
    }

    // 0x0601D0  IsGoodyNotify(void) const
    bool IsGoodyNotify() const {
        static Civ6SDK::GameCoreFunction<bool(__fastcall*)(const GameCore::Map::Plot::Instance*)> f{
            "?IsGoodyNotify@Instance@Plot@Map@GameCore@@QEBA_NXZ", 0x0601D0 };
        return f(this);
    }

    // 0x05F5D0  IsHills(void) const
    bool IsHills() const {
        static Civ6SDK::GameCoreFunction<bool(__fastcall*)(const GameCore::Map::Plot::Instance*)> f{
            "?IsHills@Instance@Plot@Map@GameCore@@QEBA_NXZ", 0x05F5D0 };
        return f(this);
    }

    // 0x060280  IsNaturalWonder(void) const
    bool IsNaturalWonder() const {
        static Civ6SDK::GameCoreFunction<bool(__fastcall*)(const GameCore::Map::Plot::Instance*)> f{
            "?IsNaturalWonder@Instance@Plot@Map@GameCore@@QEBA_NXZ", 0x060280 };
        return f(this);
    }

    // 0x0602D0  IsRiverAdjacent(void) const
    bool IsRiverAdjacent() const {
        static Civ6SDK::GameCoreFunction<bool(__fastcall*)(const GameCore::Map::Plot::Instance*)> f{
            "?IsRiverAdjacent@Instance@Plot@Map@GameCore@@QEBA_NXZ", 0x0602D0 };
        return f(this);
    }

    // 0x060440  DirectionTypes) const
    bool IsRiverCrossingFlowClockwise(GameCore::DirectionTypes a0) const {
        static Civ6SDK::GameCoreFunction<bool(__fastcall*)(const GameCore::Map::Plot::Instance*, GameCore::DirectionTypes)> f{
            "?IsRiverCrossingFlowClockwise@Instance@Plot@Map@GameCore@@QEBA_NW4DirectionTypes@4@@Z", 0x060440 };
        return f(this, a0);
    }

    // 0x060610  IsRiverSide(void) const
    bool IsRiverSide() const {
        static Civ6SDK::GameCoreFunction<bool(__fastcall*)(const GameCore::Map::Plot::Instance*)> f{
            "?IsRiverSide@Instance@Plot@Map@GameCore@@QEBA_NXZ", 0x060610 };
        return f(this);
    }

    // 0x060780  IsShallowWater(void) const
    bool IsShallowWater() const {
        static Civ6SDK::GameCoreFunction<bool(__fastcall*)(const GameCore::Map::Plot::Instance*)> f{
            "?IsShallowWater@Instance@Plot@Map@GameCore@@QEBA_NXZ", 0x060780 };
        return f(this);
    }

    // 0x060820  IsWater(void) const
    bool IsWater() const {
        static Civ6SDK::GameCoreFunction<bool(__fastcall*)(const GameCore::Map::Plot::Instance*)> f{
            "?IsWater@Instance@Plot@Map@GameCore@@QEBA_NXZ", 0x060820 };
        return f(this);
    }

    // 0x061280  PlayerTypes)
    void SetImprovementOwner(GameCore::PlayerTypes a0) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Map::Plot::Instance*, GameCore::PlayerTypes)> f{
            "?SetImprovementOwner@Instance@Plot@Map@GameCore@@IEAAXW4PlayerTypes@4@@Z", 0x061280 };
        f(this, a0);
    }

    // 0x0616A0  PlayerTypes, unsigned int)
    void SetOwner(GameCore::PlayerTypes a0, unsigned int a1) {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Map::Plot::Instance*, GameCore::PlayerTypes, unsigned int)> f{
            "?SetOwner@Instance@Plot@Map@GameCore@@QEAAXW4PlayerTypes@4@I@Z", 0x0616A0 };
        f(this, a0, a1);
    }

    // 0x061C20  Instance const *) const
    bool SharesAdjacentArea(GameCore::Map::Plot::Instance const* a0) const {
        static Civ6SDK::GameCoreFunction<bool(__fastcall*)(const GameCore::Map::Plot::Instance*, GameCore::Map::Plot::Instance const*)> f{
            "?SharesAdjacentArea@Instance@Plot@Map@GameCore@@QEBA_NPEBV1234@@Z", 0x061C20 };
        return f(this, a0);
    }

    // 0x061D10  UpdateCliffCrossing(void)
    void UpdateCliffCrossing() {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Map::Plot::Instance*)> f{
            "?UpdateCliffCrossing@Instance@Plot@Map@GameCore@@IEAAXXZ", 0x061D10 };
        f(this);
    }

    // 0x061F40  UpdateRiverCrossing(void)
    void UpdateRiverCrossing() {
        static Civ6SDK::GameCoreFunction<void(__fastcall*)(GameCore::Map::Plot::Instance*)> f{
            "?UpdateRiverCrossing@Instance@Plot@Map@GameCore@@IEAAXXZ", 0x061F40 };
        f(this);
    }
};

}  // namespace Plot
}  // namespace GameCore::Map
