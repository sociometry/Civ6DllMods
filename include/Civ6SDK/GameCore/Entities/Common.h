#pragma once
// ============================================================================
// Civ6SDK/GameCore/Entities/Common.h
//
// 实体头共享的前置声明与基础类型。
//
// 为什么单独一个文件：5 个实体互相引用（Unit 的方法收 City 指针，City 的
// 又收 Unit 指针），彼此 include 会成环。这里把所有前置声明集中一次，
// 各实体头只 include 本文件。
//
// 前向声明的种类（class / struct / enum）由 map 的 demangled 名统计得出，
// 不是猜的。
// ============================================================================

#include <cstdint>
#include <memory>
#include <string>
#include <vector>

#include "Civ6SDK/Core/GameCoreFunction.h"

// ---------------------------------------------------------------------------
// Types —— 引擎的基础设施类型
// ---------------------------------------------------------------------------
namespace Types {

// FixedPointT<N> —— 定点数，N 是小数位数（Civ6 里绝大多数是 8）。
//
// 布局已验证：4 字节整数，值 = 真实值 << N。
// 证据：Player::Instance::GetYieldRate 的返回值直接 mov eax,[rax+14h] —— 
// 4 字节整数，无缩放、无浮点转换。
//
// 这里给完整定义（而不是只声明），因为实体头里按值返回它 —— 
// 不完整类型无法按值传。
template <int N>
class FixedPointT {
public:
    std::int32_t raw;

    constexpr FixedPointT() : raw(0) {}
    constexpr explicit FixedPointT(std::int32_t r) : raw(r) {}

    // 转成真实值（浮点）。反向构造因子不允许小数，因为定点精度是游戏语义。
    constexpr float ToFloat() const {
        return static_cast<float>(raw) / static_cast<float>(1 << N);
    }
    static constexpr FixedPointT FromRaw(std::int32_t r) { return FixedPointT(r); }
};
static_assert(sizeof(FixedPointT<8>) == 4, "FixedPointT 必须是 4 字节");

// Types::Vector<T, A> —— 引擎自己的容器。
//
// 布局与 std::vector 相同（begin / end / capacity 三个指针），但
// **分配器不同**。所以：
//   · 可以作为【输出参数】传给引擎（引擎负责分配和析构）
//   · 绝不能当 std::vector 用 —— 我们的析构走 std::allocator，
//     引擎的走 LinearAlloc，混用必崩
template <typename T, typename Alloc = void> class Vector;

namespace LinearAlloc {
template <int A, int B> class Default;
}  // namespace LinearAlloc

namespace Platform {
// 引擎的静态堆分配器。只作模板实参，不实例化。
template <int A, int B> class StaticHeapAllocator;
}  // namespace Platform


// String::BasicT<Alloc, N> —— 引擎的定长字符串。参数表里出现时
// 等价于 Localization::String（实际布局见 Localization 头）。
namespace String {
template <typename Alloc, int N> class BasicT;
}  // namespace String

// Localization::String —— 本地化字符串句柄
namespace Localization {
class String;
}  // namespace Localization

}  // namespace Types

// ---------------------------------------------------------------------------
// GameEffects
// ---------------------------------------------------------------------------
namespace GameEffects {
// 核心接口
class IRequirementFactory;
class IModifierEffectFactory;
class IModifierCollectionFactory;
class IModifierObject;
class IModifier;
class IModifierDefinition;
class IModifierEffect;
class IRequirement;
class IRequirementSet;
class IRequirementDefinition;
class IRequirementSetDefinition;
class Instance;
class ModifierSystem;
class RequirementSystem;

// 集合与需求参数
struct ArgumentDefinition;
struct ArgumentRange;
struct AttachModifierResult;
struct CollectionParameters;
class RequirementParameters;
struct RequirementSetParameters;

// 服务类
class DatabaseUtility;
class TextProvider;
class MetaDataProvider;
class CombatProposals;
class PlotYields;
}  // namespace GameEffects

namespace Localization {
class String;
}  // namespace Localization

// ---------------------------------------------------------------------------
// GameCore 实体
// ---------------------------------------------------------------------------
namespace GameCore {

namespace Unit     { class Instance; }
namespace Player   { class Instance; }
namespace City     { class Instance; }
namespace District { class Instance; }
namespace Map {
namespace Plot   { class Instance; }
namespace Area   { class Instance; }
}
namespace Combat    { class Results; }
namespace Game      { class Instance; }
namespace Formation { class Instance; }
namespace Definition { class District; }
namespace DefinitionTypes { class TypeHash; }
namespace Player    { class InitializationParameters; struct ComponentID; class DistrictID; }
namespace City      { class DynamicAdjacencyBonus; class IInitializationParameters; }
namespace Map {
namespace Plot     { class CityAttributes; }
namespace Properties { class Types; }
}

// GameAttribute / TrackedValue —— 产出聚合结构，布局未取证，
// 只作返回值占位。真要用时按实际用途查引擎实现。
struct GameAttribute;
struct TrackedValue;

// 序列化流（引擎自带，与 std 的流无关）
namespace Serialization { class IStream; class OStream; }

// Plot 的完整路径是 GameCore::Map::Plot，但代码里习惯写 GameCore::Plot。
namespace Plot = Map::Plot;

// ---------------------------------------------------------------------------
// 枚举
//
// 名字取自 map 的 demangled（"enum GameCore::Xxx"），共 156 个。
//
// 为什么都必须带 : std::int32_t ——
//   1. 只有完整类型才能作函数参数、按值返回、进容器
//   2. 不带底层类型的 enum 前向声明是"不完整类型"，
//      std::vector<它> 会直接编译失败
//
// 具体取值未取证（这些枚举在 SQL 的 Types 表里）。需要具体值时查表，
// 不要在本 DLL 里硬编码数字 —— 换版本会变。
// ---------------------------------------------------------------------------
enum ActionTypes : std::int32_t;
enum ActivityTypes : std::int32_t;
enum AdjacencyBonusTypes : std::int32_t;
enum AgendaTypes : std::int32_t;
enum AiTypes : std::int32_t;
enum AllianceTypes : std::int32_t;
enum AllowanceTypes : std::int32_t;
enum AutomationTypes : std::int32_t;
enum BarbarianNameTypes : std::int32_t;
enum BarbarianTribeTypes : std::int32_t;
enum BeliefClassTypes : std::int32_t;
enum BeliefTypes : std::int32_t;
enum BeliefYieldTypes : std::int32_t;
enum BoostSource : std::int32_t;
enum BuildingTypes : std::int32_t;
enum CalendarTypes : std::int32_t;
enum CityCommandTypes : std::int32_t;
enum CityOperationTypes : std::int32_t;
enum CityTransferTypes : std::int32_t;
enum CityTypes : std::int32_t;
enum CivicTypes : std::int32_t;
enum CivilizationLevelTypes : std::int32_t;
enum CivilizationTypes : std::int32_t;
enum CoastalLowlandTypes : std::int32_t;
enum CombatResultTypes : std::int32_t;
enum CombatTypes : std::int32_t;
enum CombatVersusTypes : std::int32_t;
enum CommemorationTypes : std::int32_t;
enum CongressTypes : std::int32_t;
enum ContinentTypes : std::int32_t;
enum CostProgressionModels : std::int32_t;
enum CultureTypes : std::int32_t;
enum DefeatTypes : std::int32_t;
enum DefenseTypes : std::int32_t;
enum DeforestationTypes : std::int32_t;
enum DiplomaticSourceTypes : std::int32_t;
enum DiplomaticStateTypes : std::int32_t;
enum DiplomaticVisibilitySources : std::int32_t;
enum DiplomaticVisibilityTypes : std::int32_t;
enum DiplomaticYieldSources : std::int32_t;
enum DirectionTypes : std::int32_t;
enum DiscussionTypes : std::int32_t;
enum DistrictTypes : std::int32_t;
enum DomainTypes : std::int32_t;
enum EmergencyTypes : std::int32_t;
enum EndTurnBlockingTypes : std::int32_t;
enum EraTypes : std::int32_t;
enum FavorChangeReason : std::int32_t;
enum FeatureTypes : std::int32_t;
enum FlowDirectionTypes : std::int32_t;
enum FormationClassTypes : std::int32_t;
enum FormationTypes : std::int32_t;
enum FreePowerSourceTypes : std::int32_t;
enum GameSpeedTypes : std::int32_t;
enum GameSpeed_ScalingTypes : std::int32_t;
enum GenderTypes : std::int32_t;
enum GoodyHutTypes : std::int32_t;
enum GossipTypes : std::int32_t;
enum GovernmentBonusTypes : std::int32_t;
enum GovernmentSlotTypes : std::int32_t;
enum GovernmentTypes : std::int32_t;
enum GovernorPromotionTypes : std::int32_t;
enum GovernorTypes : std::int32_t;
enum GreatPersonActionAttachmentTargetTypes : std::int32_t;
enum GreatPersonClassTypes : std::int32_t;
enum GreatPersonIndividualTypes : std::int32_t;
enum GreatWorkObjectTypes : std::int32_t;
enum GreatWorkSlotTypes : std::int32_t;
enum GreatWorkTypes : std::int32_t;
enum HandicapTypes : std::int32_t;
enum HappinessTypes : std::int32_t;
enum HeroClassTypes : std::int32_t;
enum HiddenVisibilityTypes : std::int32_t;
enum IdentityConversionOutcome : std::int32_t;
enum ImprovementTypes : std::int32_t;
enum LeaderRandomPoolTypes : std::int32_t;
enum LeaderTypes : std::int32_t;
enum LoyaltyLevels : std::int32_t;
enum MapSizeTypes : std::int32_t;
enum MilitaryFormationTypes : std::int32_t;
enum MinorCivBonusTypes : std::int32_t;
enum MomentDataTypes : std::int32_t;
enum MomentTypes : std::int32_t;
enum MovementTypes : std::int32_t;
enum NamedDesertTypes : std::int32_t;
enum NamedLakeTypes : std::int32_t;
enum NamedMountainTypes : std::int32_t;
enum NamedOceanTypes : std::int32_t;
enum NamedRiverTypes : std::int32_t;
enum NamedSeaTypes : std::int32_t;
enum NamedVolcanoTypes : std::int32_t;
enum NotificationTypes : std::int32_t;
enum OperationTypes : std::int32_t;
enum OrderTypes : std::int32_t;
enum PlayerColorTypes : std::int32_t;
enum PlayerControlTypes : std::int32_t;
enum PlayerIntroductionTypes : std::int32_t;
enum PlayerTypes : std::int32_t;
enum PlotTypes : std::int32_t;
enum PlunderTypes : std::int32_t;
enum PolicyTypes : std::int32_t;
enum ProjectTypes : std::int32_t;
enum PromiseTypes : std::int32_t;
enum ProposalRestrictionReasons : std::int32_t;
enum PseudoYieldTypes : std::int32_t;
enum QuestTypes : std::int32_t;
enum RandomEventSeverityTypes : std::int32_t;
enum RandomEventTypes : std::int32_t;
enum RealismSettingTypes : std::int32_t;
enum RelicSource : std::int32_t;
enum ReligionTypes : std::int32_t;
enum ResolutionTypes : std::int32_t;
enum ResourceClassTypes : std::int32_t;
enum ResourceOwnershipTypes : std::int32_t;
enum ResourceTypes : std::int32_t;
enum ResourceUsageType : std::int32_t;
enum RevealedState : std::int32_t;
enum RockBandResultTypes : std::int32_t;
enum RouteTypes : std::int32_t;
enum SecretSocietyTypes : std::int32_t;
enum SlotStatus : std::int32_t;
enum SnapshotTypes : std::int32_t;
enum TeamTypes : std::int32_t;
enum TechTypes : std::int32_t;
enum TerrainClassTypes : std::int32_t;
enum TerrainTypes : std::int32_t;
enum TerritoryTypes : std::int32_t;
enum TourismSourceTypes : std::int32_t;
enum TradeRouteTypes : std::int32_t;
enum TurnLimitTypes : std::int32_t;
enum TurnModeTypes : std::int32_t;
enum TurnPhaseTypes : std::int32_t;
enum TurnSegmentTypes : std::int32_t;
enum TurnTimerTypes : std::int32_t;
enum Tutorial : std::int32_t;
enum UnitAITypes : std::int32_t;
enum UnitAbilityTypes : std::int32_t;
enum UnitActivityTypes : std::int32_t;
enum UnitAutomateTypes : std::int32_t;
enum UnitCommandTypes : std::int32_t;
enum UnitDamageTypes : std::int32_t;
enum UnitDeathTypes : std::int32_t;
enum UnitOperationDirective : std::int32_t;
enum UnitOperationTypes : std::int32_t;
enum UnitPromotionClassTypes : std::int32_t;
enum UnitPromotionTypes : std::int32_t;
enum UnitTypes : std::int32_t;
enum VictoryTypes : std::int32_t;
enum VisibilityLayerTypes : std::int32_t;
enum VoteTypes : std::int32_t;
enum VotingRestrictionReasons : std::int32_t;
enum WMDTypes : std::int32_t;
enum WarTypes : std::int32_t;
enum WorldBuilder : std::int32_t;
enum YieldTypes : std::int32_t;

}  // namespace GameCore