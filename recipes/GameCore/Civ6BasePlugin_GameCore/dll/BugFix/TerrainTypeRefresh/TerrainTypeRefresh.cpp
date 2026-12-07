// TerrainTypeRefresh.cpp
// 给 TerrainBuilder.SetTerrainType 补发地形状态事件 —— 让 3D 地形与水面材质真正刷新。
//
// ---------------------------------------------------------------------------
// 背景（完整取证见 docs/analysis/SET_TERRAIN_TYPE_NO_MODEL_REFRESH.md；该目录不入库）
// ---------------------------------------------------------------------------
// Lua TerrainBuilder.SetTerrainType（RVA 0x23080）
//   -> GameCore::Map::Terrain::Builder::SetTerrainType（RVA 0x5DC730）
//   -> GameCore::Map::Terrain::Builder::_SetTerrainType（RVA 0x5DD130）
//
// SetTerrainType 对外只发一条 TERRAIN_TYPE_CHANGED(0x13AE3A55)，exe 侧译成
// GameCoreEvent #149，只喂战略视图（StrategicView::UpdateCoveredBlendTiles）。
// 渲染端的 WorldView::TerrainState_Changed（exe RVA 0x547330）订阅的是 #151，
// 只由低 32 位 0xFC5EAC6E 的报告事件驱动。SetTerrainType 从不发它，所以
// TerrainContext 永远不知道这个格子变了。
//
// ---------------------------------------------------------------------------
// 本模块做什么
// ---------------------------------------------------------------------------
// hook Builder::_SetTerrainType（RVA 0x5DD130）：
//   1) 调原函数，拿到 bool 结果；
//   2) 只有 true（确实改了地形）才继续；
//   3) 生成期（IsGenerating）跳过 —— 与 SetSubmerged 的门控一致，
//      地图生成阶段整个世界还没渲染，补发事件纯属浪费且可能踩到未初始化状态；
//   4) 按 SetSubmerged 的写法构造三个 Reporting::Value，发
//      0x9FA0D089FC5EAC6E（低 32 位 0xFC5EAC6E -> Translate::TerrainStateChanged
//      -> GameCoreEvent #151 -> WorldView::TerrainState_Changed）。
//
// 发完之后：ScriptTracker 置地形层脏位(0x1000) -> Terrain::UpdateGrid::SetDirty
// -> TerrainContext::ProcessUpdates -> Terrain::Cell::BakeCell 重烘；
// 同时 WaterSystem::Context::SetWaterType 重算水面材质。
//
// ---------------------------------------------------------------------------
// 为什么 hook 在 _SetTerrainType 而不是 SetTerrainType
// ---------------------------------------------------------------------------
//   * SetTerrainType 有两个重载（RVA 0x5DC730 / 0x5DC780），WorldBuilder 编辑器
//     路径（CommandSetTerrain::Do）也走它们；hook _SetTerrainType 只装一个点，
//     三种入口全覆盖。
//   * _SetTerrainType 返回 bool，是"地形真的变了"的唯一权威信号。
//     SetTerrainType 里还夹着 EditPlayerVisibility 门控，晚于它再判断反而更绕。
//   * _SetTerrainType 不接收 player 参数，补发事件不需要它。
//
// ---------------------------------------------------------------------------
// 为什么可以安全地"借道淹没状态事件"
// ---------------------------------------------------------------------------
// exe 侧 TerrainState_Changed 的结构是：三个**与子类型无关**的公共步骤
// （ScriptTracker::TerrainState_Changed 置脏位 / WaterSystem::Context::SetWaterType
// 换材质 / LandmarkManager::Plot_StateChanged 刷地标），之后才按 hashHigh 分支
// 做 flooded 与 submerged 各自的附加处理。
//
// 我们要的正是那三个公共步骤，所以任何一个合法子类型都能触发它们。选
// 0x9FA0D089(submerged) 是因为它在 exe 侧的附加分支只做两件事：
//   sub_140599D70(...)                           —— 淹没专属的额外地块处理
//   SetClutterSuppressed(layer 0, <submerged>)   —— 按 submerged 字段决定是否抑制植被
//
// 【关键】submerged 字段必须填 false。填 true 会让引擎把这块地当作"真的被海水
// 淹了"，从而抑制 clutter —— 那是淹没语义，不是地形类型变化的语义。
// 填 false 时 SetClutterSuppressed(..., false) 就是"不抑制"，等价于什么都不做，
// 干净地跳过淹没专属逻辑，只保留三个公共步骤。这正是我们要的效果。
//
// visibility 同理：它只参与 flooded/submerged 分支里的可见性判断，三个公共步骤
// 不读它，因此填 0。
//
// 线程模型：全部在游戏主线程。

#include "pch.h"
#include "HookAPI.h"
#include "TerrainTypeRefresh.h"
#include "../../Common/GameCoreResolve.h"

#include <cstdint>
#include <cstdio>
#include <cstring>

namespace {

// ---------------------------------------------------------------------------
// 目标：Builder::_SetTerrainType
//   bool __fastcall (Builder* this, Plot::Instance* plot, TerrainTypes terrain)
// ---------------------------------------------------------------------------
constexpr HookInfo kTargetSetTerrainType = HookName("?_SetTerrainType@Builder@Terrain@Map@GameCore@@AEAA_NPEAVInstance@Plot@34@W4TerrainTypes@4@@Z");

// ---------------------------------------------------------------------------
// 依赖：Reporting 事件的构造与发送（全部按 SetSubmerged 的用法）
//
//   Value::Value_1(int key, int  value)          QEAA 成员：rcx=this, rdx=key, r8d=value
//   Value::Value_5(int key, bool value)          同上
//   Value::Value  (int key, PlotCoord const&)    QEAA 成员：rcx=this, rdx=key, r8=&coord
//   Value::~Value()                              QEAA 成员：rcx=this
//   Event::Send(uint64 hash, V const&, V const&, V const&)
//                                                YAH **静态**函数：rcx=hash, rdx/r8/r9=三个 Value
// ---------------------------------------------------------------------------
// AOB 兜底（已移除：定位已内化到 Loader 的 SymbolMatch）里把 [rcx+8] 的常量也写死（Value_1 是 2、Value_5 是 1），
// 否则 Value_1 与 Value_2 的字节完全相同，兜底会随机落到其中一个：
// 两者只差"变体类型"，落错会让 Send 收到一个类型不对的 Value。
// 【注意符号名】这两个构造器在映像里有两个"同签名副本"（新版坐标，工具已核对）：
//   Value_1 @0x5FD730 —— key+ComponentID 版（mangled 是
//                        ??0Value@...@IAEBVComponentID@Player@2@@Z）
//   key+int 版 @0x5FD7B0 —— 6 条指令的短版本，正是本模块要的（mangled 是
//                        ??0Value@Reporting@GameCore@@QEAA@IH@Z，demangled 编号 Value_2）
// AOB 命中的是后者（0x5FD7B0），所以主路径必须写 IH 修饰名；
// 写 Value_1 会让主路径拿到 0x5FD730（参数类型不同！）而 AOB 兜底（已移除：定位已内化到 Loader 的 SymbolMatch）拿到 0x5FD7B0，
// 两条路指向不同的函数，属于最坏的一种"看起来能跑"。
constexpr HookInfo kTargetValueInt = HookName("??0Value@Reporting@GameCore@@QEAA@IH@Z");
constexpr HookInfo kTargetValueBool = HookName("GameCore::Reporting::Value::Value_5");
constexpr HookInfo kTargetValueCoord = HookName("??0Value@Reporting@GameCore@@QEAA@IAEBUPlotCoord@2@@Z");
constexpr HookInfo kTargetValueDtor = HookName("??1Value@Reporting@GameCore@@QEAA@XZ");
// Event::Send 有 5 个重载，前 40 字节（保存寄存器 + ms_bEnabled 检查 + 尾部跳转）
// 完全同构，只有后面 SetVariant 的调用次数不同。取 AOB 兜底（已移除：定位已内化到 Loader 的 SymbolMatch）时必须显式指定序位：
// 按地址升序，3-Value 版（本模块要用的 `(Type, Value const&, Value const&, Value const&)`）
// 排第 5 —— 与 SetSubmerged 反编译里调用的那个一致。
constexpr HookInfo kTargetSend = HookName("?Send@Event@Reporting@GameCore@@YAHUType@123@AEBVValue@23@11@Z");

// 生成期门控（与 SetSubmerged 里那道 if 同源）
constexpr HookInfo kTargetIsGenerating = HookName("?IsGenerating@Globals@Context@GameCore@@SA_NXZ");


// ---------------------------------------------------------------------------
// 事件常量与键（数值取自 SetSubmerged / SetFlooded / SetProtected 的实机反编译）
//
// Send 内部会自己写 0xA1E5A149（类型/版本键）= HIDWORD(eventHash)，
// 因此调用方只需提供三个数据 Value。
// ---------------------------------------------------------------------------
constexpr uint64_t kEventTerrainStateSubmerged = 0x9FA0D089FC5EAC6EuLL;

// ---------------------------------------------------------------------------
// 跨域协作（PLUGIN_GUIDE §A.3 消息总线）
//
// 本模块只管 GameCore 域：改数据 + 补发报告事件。
// exe 域的地形网格重烘由 Global 插件负责 —— 它常驻进程、生命周期覆盖整个游戏，
// 而本插件退出对局就卸载，不能持有 exe 域的任何地址。
//
// 对方插件名 = 其 DLL 主文件名（去扩展名，UTF-8 区分大小写）。
//----------------------------------------------------------------------------
constexpr const char* kGlobalPluginName = "Civ6BasePlugin_Global";
constexpr const char* kTopicTerrainRefresh = "terrain-type-changed";

constexpr uint32_t kKeySubmerged  = 360746564u;    // 0x15808E44  bool
constexpr uint32_t kKeyVisibility = 4084156712u;   // 0xF36F4928（= -210810584）int
constexpr uint32_t kKeyCoord      = 2353434172u;   // 0x8C468E3C（= -1941533124）PlotCoord

// Plot::Instance 里坐标的内联偏移（SetTerrainType 自己也是这么读的：movsx word ptr [rbx+28h]）
constexpr size_t kPlotOffsetX = 40;
constexpr size_t kPlotOffsetY = 42;
// Plot::Instance + 44 = terrainType（int32）。
// 必须在 _SetTerrainType 之前读，因为它就是把这里改掉的那个函数。
constexpr size_t kPlotOffsetTerrain = 44;

// ---------------------------------------------------------------------------
// Reporting::Value 的实际大小是 32 字节（反编译里最大写入偏移是 +24 的 QWORD）。
// 栈上按 40 字节分配：只多不亏，避免将来布局变化时踩到相邻对象。
// 构造/析构全部走原函数，本模块不直接读写任何字段。
// ---------------------------------------------------------------------------
struct alignas(8) ReportingValue {
	uint8_t raw[40];
};

// ---------------------------------------------------------------------------
// 函数指针
// ---------------------------------------------------------------------------
typedef bool(__fastcall* SetTerrainTypeFn)(void* self, void* plot, int terrainType);

typedef void(__fastcall* ValueIntFn)(void* self, int key, int value);
typedef void(__fastcall* ValueBoolFn)(void* self, int key, bool value);
typedef void(__fastcall* ValueCoordFn)(void* self, int key, const void* plotCoord);
typedef void(__fastcall* ValueDtorFn)(void* self);
typedef int(__fastcall* SendFn)(
	uint64_t eventHash, const void* v1, const void* v2, const void* v3);

typedef bool(__fastcall* IsGeneratingFn)();


HookAPI* g_api = nullptr;

SetTerrainTypeFn g_origSetTerrainType = nullptr;
ValueIntFn       g_valueInt = nullptr;
ValueBoolFn      g_valueBool = nullptr;
ValueCoordFn     g_valueCoord = nullptr;
ValueDtorFn      g_valueDtor = nullptr;
SendFn           g_send = nullptr;
IsGeneratingFn   g_isGenerating = nullptr;

// 累计补发次数：只在 debug 日志打开时按 32 次一条输出，避免刷屏。
long g_refreshCount = 0;

// ---------------------------------------------------------------------------
// Detour：包住 _SetTerrainType，成功后补发地形状态事件
// ---------------------------------------------------------------------------
bool __fastcall Hook_SetTerrainType(void* self, void* plot, int terrainType) {
	if (!g_origSetTerrainType) return false;

	// 原地形必须在调用原函数之前读 —— _SetTerrainType 会把它改掉。
	// Global 侧要靠它判断「这个 plot 原本是什么地形」，从而只替换对应的材质槽。
	int32_t oldTerrainType = -1;
	if (plot) {
		std::memcpy(&oldTerrainType,
			static_cast<const uint8_t*>(plot) + kPlotOffsetTerrain,
			sizeof(oldTerrainType));
	}

	const bool changed = g_origSetTerrainType(self, plot, terrainType);
	if (!changed || !plot) return changed;

	// 生成期不补发（与 SetSubmerged 的门控一致）
	if (g_isGenerating && g_isGenerating()) return changed;

	// 依赖不全就安静降级：地形数据已经改好了，只是外观不刷新，
	// 与修复前的行为完全一致，不会让游戏出错。
	if (!g_valueInt || !g_valueBool || !g_valueCoord || !g_valueDtor || !g_send) {
		return changed;
	}

	// 坐标：plot+40 / plot+42 是两个 int16
	int16_t x = 0;
	int16_t y = 0;
	const uint8_t* plotBytes = static_cast<const uint8_t*>(plot);
	std::memcpy(&x, plotBytes + kPlotOffsetX, sizeof(x));
	std::memcpy(&y, plotBytes + kPlotOffsetY, sizeof(y));

	// 每次调用都 dump Plot::Instance 的前 24 个 DWORD，并 diff 出发生变化的字段。
	// 目的：定位 terrainType 究竟存在哪个偏移 —— 改一次地形类型，跟着变的那个
	// 就是它。拿到它就能确认 (x,y) 这个 plot 在 gameplay 层的真实地形，
	// 从而判定 「cell 是水、plot 是陆地」这个矛盾到底出在哪一侧。
	if (g_api && g_api->IsDebugLogEnabled() && plot) {
		static uint32_t prevDump[24] = {};
		static bool hasPrev = false;
		uint32_t cur[24] = {};
		std::memcpy(cur, plotBytes, sizeof(cur));
		char buf[1000];
		int n = std::snprintf(buf, sizeof(buf),
			"[TerrainTypeRefresh] plot(%d,%d) diff:", static_cast<int>(x), static_cast<int>(y));
		bool any = false;
		for (int i = 0; i < 24 && n > 0 && n < 900; ++i) {
			if (hasPrev && prevDump[i] == cur[i]) continue;
			any = true;
			if (hasPrev) {
				n += std::snprintf(buf + n, sizeof(buf) - n,
					" d[%d]=%08X->%08X", i, prevDump[i], cur[i]);
			} else {
				n += std::snprintf(buf + n, sizeof(buf) - n,
					" d[%d]=%08X", i, cur[i]);
			}
		}
		if (!any && n > 0 && n < 960) {
			n += std::snprintf(buf + n, sizeof(buf) - n, " (no change)");
		}
		g_api->Log("%s", buf);
		std::memcpy(prevDump, cur, sizeof(cur));
		hasPrev = true;
	}

	// PlotCoord 的内存形态就是两个 int32（x, y）—— SetSubmerged 里
	// Value(key=2353434172, PlotCoord const&) 直接读 8 字节。
	struct PlotCoordPacked {
		int32_t x;
		int32_t y;
	} coord{ static_cast<int32_t>(x), static_cast<int32_t>(y) };

	ReportingValue vVisibility{};
	ReportingValue vSubmerged{};
	ReportingValue vCoord{};

	// 顺序与 SetSubmerged 一致：先 visibility(int)，再 submerged(bool)，最后 coord。
	// 三者都会在 Send 返回后逐个析构（反编译里是 v28=coord, v29=submerged,
	// v30=visibility 依次 ~Value，顺序无关但保持对称更稳）。
	g_valueInt(&vVisibility, static_cast<int>(kKeyVisibility), 0);
	g_valueBool(&vSubmerged, static_cast<int>(kKeySubmerged), false);
	g_valueCoord(&vCoord, static_cast<int>(kKeyCoord), &coord);

	// 【已停用】不再补发 submerged 事件。
	//
	// 原来借道 0x9FA0D089FC5EAC6E（submerged 子类型）来触发那三个公共步骤
	// （ScriptTracker 置脏位 / WaterSystem 换材质 / LandmarkManager 刷新）。
	// 但 exe 侧该分支里还有一个 sub_140599D70(...) 属于「淹没专属」的块处理，
	// 它无条件执行、并不看 submerged 字段填的是什么 —— 每发一次就把这块地
	// 往水下推一档，地形几何随即被剔除。实测连发十余次之后，整片区域在
	// 「terrain toggle cell wireframe」下连 cell 都不存在了（纯黑，边界锯齿状
	// 地贴着海岸线推进）。
	//
	// 地形刷新本来就不需要它：Global 侧的 槽表改写 + CellStateData bit0 +
	// DirtyRect + TerrainBakeUpdate 已独立完成重烘 —— 实测 PLAlINS -> GRASSLAND
	// 能把那一块真的变绿（同 MaterialDesc+16 tiling 组内切换）。
	//
	// 代价：水面材质与地标不再随 SetTerrainType 刷新。
//	g_send(kEventTerrainStateSubmerged, &vCoord, &vSubmerged, &vVisibility);

	g_valueDtor(&vCoord);
	g_valueDtor(&vSubmerged);
	g_valueDtor(&vVisibility);

	// ---------------------------------------------------------------------
	// 第二步：请 Global 插件改 exe 侧该格的渲染材质槽
	//
	// 只发事件不够 —— 上面的 Send 能刷新水面材质与地标，但改变不了地形 mesh 的
	// 材质归属。而重建几何会破坏 TerrainView / ClutterSystem 等地形高度消费者
	// 持有的缓存（11 次尝试的结论，见 docs/analysis/TERRAIN_TYPE_REFRESH_IMPLEMENTATION.md §8.6）。
	//
	// 现在的做法是：Global 侧直接改该格 CellRenderData+396 的 64 个材质槽
	// （每槽 {三角形数, 起始索引}）。地形类型变化不改变索引缓冲的内容与顺序，
	// 只需要把整段三角形从「旧材质的槽」搬到「新材质的槽」。
	//
	// 【为什么不是本模块直接改】
	// CellRenderData / MaterialDesc 都在 exe（WorldView）域，而本插件是 GameCore
	// 类：退出对局就卸载，只负责 GameCore 域。跨域调用既违反插件分工，
	// 也会随本模块卸载变成悬垂引用。按 PLUGIN_GUIDE §A.3 走消息总线。
	//
	// payload = { int32 x, int32 y, int32 terrainType }
	//   terrainType 与 MaterialDesc+0 的「地形样式 ID」同一判据，
	//   Global 侧据此遍历 MaterialDesc[] 找出目标材质号。
	// ---------------------------------------------------------------------
	if (g_api && g_api->SendMessageTo) {
		// payload = { int32 x, int32 y, int32 newTerrainType, int32 oldTerrainType }
		// oldTerrainType 让 Global 能只替换「原本是这种地形」的材质槽，
		// 而不是把整个 cell 的所有槽都换掉。
		const int32_t payload[4] = { coord.x, coord.y, terrainType, oldTerrainType };
		g_api->SendMessageTo(kGlobalPluginName, kTopicTerrainRefresh, payload, sizeof(payload));
	}

	++g_refreshCount;

	if (g_api && g_api->IsDebugLogEnabled() && (g_refreshCount & 0x1F) == 1) {
		g_api->Log("[TerrainTypeRefresh] refreshed terrain at (%d,%d) [total=%ld]",
			static_cast<int>(x), static_cast<int>(y), g_refreshCount);
	}
	return changed;
}

} // namespace

void TerrainTypeRefresh_Init(HookAPI* api) {
	if (!api) return;
	g_api = api;

	g_origSetTerrainType = nullptr;
	g_valueInt = nullptr;
	g_valueBool = nullptr;
	g_valueCoord = nullptr;
	g_valueDtor = nullptr;
	g_send = nullptr;
	g_isGenerating = nullptr;

	// 依赖先解析完。任何一个缺失都直接降级 —— 绝不装一个会崩的钩子。
	g_valueInt = gc::ResolveVerified<ValueIntFn>(api, kHookImageGameCoreXP2,
		kTargetValueInt, nullptr, 0, "TerrainTypeRefresh/Value_1");
	g_valueBool = gc::ResolveVerified<ValueBoolFn>(api, kHookImageGameCoreXP2,
		kTargetValueBool, nullptr, 0, "TerrainTypeRefresh/Value_5");
	g_valueCoord = gc::ResolveVerified<ValueCoordFn>(api, kHookImageGameCoreXP2,
		kTargetValueCoord, nullptr, 0, "TerrainTypeRefresh/Value(PlotCoord)");
	g_valueDtor = gc::ResolveVerified<ValueDtorFn>(api, kHookImageGameCoreXP2,
		kTargetValueDtor, nullptr, 0, "TerrainTypeRefresh/~Value");
	g_send = gc::ResolveVerified<SendFn>(api, kHookImageGameCoreXP2,
		kTargetSend, nullptr, 0, "TerrainTypeRefresh/Send");

	if (!g_valueInt || !g_valueBool || !g_valueCoord || !g_valueDtor || !g_send) {
		api->Log("%s", "[TerrainTypeRefresh] Reporting API incomplete - "
			"SetTerrainType keeps its original (no-refresh) behaviour");
		return;
	}

	// 可选依赖：拿不到就只是少了"生成期跳过"这一层保护，功能仍可用。
	g_isGenerating = gc::ResolveVerified<IsGeneratingFn>(api, kHookImageGameCoreXP2,
		kTargetIsGenerating, nullptr, 0, "TerrainTypeRefresh/IsGenerating");
	if (!g_isGenerating) {
		api->Log("%s", "[TerrainTypeRefresh] IsGenerating unresolved - "
			"will re-broadcast during map generation too");
	}

	// 跨域协作依赖：消息总线。缺了它就只能补发事件（水面会刷新，网格不会）。
	if (!api->SendMessageTo) {
		api->Log("%s", "[TerrainTypeRefresh] SendMessageTo unavailable - "
			"terrain mesh will NOT be rebuilt (water material still refreshes)");
	}

	void* target = gc::ResolveVerified<void*>(api, kHookImageGameCoreXP2,
		kTargetSetTerrainType, nullptr, 0, "TerrainTypeRefresh/_SetTerrainType");
	if (!target) {
		api->Log("%s", "[TerrainTypeRefresh] _SetTerrainType unresolved - skipped");
		return;
	}

	void* original = nullptr;
	if (!api->InstallHook(target, reinterpret_cast<void*>(&Hook_SetTerrainType), &original)) {
		api->Log("%s", "[TerrainTypeRefresh] InstallHook failed");
		return;
	}
	g_origSetTerrainType = reinterpret_cast<SetTerrainTypeFn>(original);

	api->Log("[TerrainTypeRefresh] hooked _SetTerrainType at %p; terrain-state "
		"(submerged) event is now re-broadcast after successful terrain changes", target);
}

void TerrainTypeRefresh_Shutdown() {
	// 钩子由 Loader 按 owner 自动摘除；这里只断引用，避免 detour 跳回已卸载模块。
	g_origSetTerrainType = nullptr;
	g_valueInt = nullptr;
	g_valueBool = nullptr;
	g_valueCoord = nullptr;
	g_valueDtor = nullptr;
	g_send = nullptr;
	g_isGenerating = nullptr;
	g_api = nullptr;
}