// TerrainRebake.cpp


// 运行时改地形类型后，直接重写目标格的渲染材质槽。
//
// 完整取证见 docs/analysis/TERRAIN_TYPE_REFRESH_IMPLEMENTATION.md。
// 核心结论：重建几何会破坏地形高度消费者持有的缓存，必然崩溃；
// 而「该用哪个材质画哪一段三角形」这层信息集中在 CellRenderData+396 的
// 526 字节里，直接改它就能得到正确的画面，且不触碰任何引擎状态。

#include "pch.h"
#include "HookAPI.h"
#include "TerrainRebake.h"

// 【日志总开关】false 表示静默所有调试日志（用于排除日志互斥体导致的死锁）
static constexpr bool kVerboseLog = false;
#include <cstdint>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <algorithm>

// 函数目标全部改用 HookInfoExe（见下方 kTarget* 常量）：DX11 用符号名、
// DX12 用实测 RVA。不再需要 AOB 表 —— 定位与跨版本对齐都在 Loader 里做。
#include "TerrainHillsNoise.h"
#include "TerrainElemWindow.h"        // 4 张真实锥形窗口（TER_Hills_Continental_Element 2048^2）

// ===========================================================================
// Terrain::Cell::RenderingData —— 按 PDB 符号还原的结构（exe 里 AR 已修好，
// 结构体大小 944 字节，各成员偏移与 IDA 的 type_inspect 完全一致）。
//
// 有了这些结构体之后，代码里不再出现 rd+0x2C / rd+44+0xAC 这一类的硬编码偏移：
// 那些偏移本身没错，但它们让"我到底在改哪个字段"变得不可读，也是前面几轮
// 反复踩错（把 m_kIDGeometry 当成 desc[2..4]）的直接原因。
// ===========================================================================
namespace tcr {

struct Vec3 { float x, y, z; };                       // FGXVector3
struct BoundBox { Vec3 m_v3Min, m_v3Max; };           // FGXBoundBox，24 字节

// Terrain::Cell::BaseGeometryDesc::SubCell（32 字节）
struct SubCell {
	BoundBox m_kGeoBound;        // 0x00
	unsigned m_nFirstTri;        // 0x18  单位=三角形
	unsigned m_nTriCount;        // 0x1C
};

// Terrain::Cell::BaseGeometryDesc（176 字节）
struct BaseGeometryDesc {
	BoundBox m_kGeoBound;        // 0x00  世界坐标 min + max
	SubCell  m_aSubCells[4];     // 0x18  四象限
	unsigned m_nTris;            // 0x98
	unsigned m_iBaseIndex;       // 0x9C
	unsigned short m_hIB;        // 0xA0
	unsigned m_nVerts;           // 0xA4
	unsigned m_iBaseVertex;      // 0xA8
	unsigned short m_hVB;        // 0xAC
};

// 材质槽表项（IndexDesc / MaterialSlot 同构，8 字节）
struct IndexDesc {
	unsigned m_nTriangleCount;   // 0x0
	unsigned m_nStartIndex;      // 0x4
};

// Terrain::Cell::IDGeometryDesc（528 字节）—— 材质流，主渲染不读，只给 BakeCell
struct IDGeometryDesc {
	IndexDesc m_aMaterialIndex[64];  // 0x000  槽表，实际用 55 项
	unsigned short m_hIB;            // 0x200
	unsigned m_nVerts;               // 0x204
	unsigned m_iBaseVertex;          // 0x208
	unsigned short m_hVB;            // 0x20C
};

// Terrain::Cell::RenderingData（944 字节）
struct RenderingData {
	int m_i2CellX, m_i2CellY;        // 0x000  m_i2Cell
	unsigned char m_hiBasePos[12];   // 0x008  HEXVec_i
	BoundBox m_kCellBounds;          // 0x014  cell 世界包围盒
	BaseGeometryDesc m_aBaseGeometry[2]; // 0x02C  [0] 几何 / [1] 编辑叠加层
	IDGeometryDesc m_kIDGeometry;    // 0x18C  材质流
	void* m_apTextureSet[2];         // 0x3A0  BakedTextureSet*
};

}  // namespace tcr

static_assert(sizeof(tcr::BoundBox) == 24, "FGXBoundBox 应为 24 字节");
static_assert(sizeof(tcr::SubCell) == 32, "SubCell 应为 32 字节");
static_assert(sizeof(tcr::BaseGeometryDesc) == 176, "BaseGeometryDesc 应为 176 字节");
static_assert(sizeof(tcr::IDGeometryDesc) == 528, "IDGeometryDesc 应为 528 字节");
static_assert(sizeof(tcr::RenderingData) == 944, "RenderingData 应为 944 字节");
static_assert(offsetof(tcr::RenderingData, m_aBaseGeometry) == 0x2C, "m_aBaseGeometry 应在 0x2C");
static_assert(offsetof(tcr::RenderingData, m_kIDGeometry) == 0x18C, "m_kIDGeometry 应在 0x18C");
static_assert(offsetof(tcr::BaseGeometryDesc, m_kGeoBound) == 0x00, "bbox 应在 0");
static_assert(offsetof(tcr::BaseGeometryDesc, m_aSubCells) == 0x18, "SubCell 应在 0x18");
static_assert(offsetof(tcr::BaseGeometryDesc, m_nTris) == 0x98, "nTris 应在 0x98");
static_assert(offsetof(tcr::BaseGeometryDesc, m_hIB) == 0xA0, "hIB 应在 0xA0");
static_assert(offsetof(tcr::BaseGeometryDesc, m_hVB) == 0xAC, "hVB 应在 0xAC");
static_assert(offsetof(tcr::IDGeometryDesc, m_aMaterialIndex) == 0x000, "槽表应在 0");
static_assert(offsetof(tcr::IDGeometryDesc, m_hIB) == 0x200, "材质 hIB 应在 0x200");
static_assert(offsetof(tcr::IDGeometryDesc, m_hVB) == 0x20C, "材质 hVB 应在 0x20C");

// artdef 元素记录（88B 槽位 + 各 blob 尺寸）。定义放在文件开头，因为
// SubmitHeightEditCellDesc（匿名命名空间内）要读它的 HeightScale / BaseHeight。
struct ElemSemantic {
	char name[64];
	unsigned char raw[88];
	void* blob[9];
	unsigned blobSize[9];
	float hs;        // +80 = BaseHeight / 255
	float bh;        // +84 = HeightScale 原值
	int flag;
};
static const ElemSemantic* FindElemSemantic(const char* name);
static const char* ElemNameForTerrain(int32_t t);

namespace {

// ---------------------------------------------------------------------------
// exe 侧地址（RVA = VA - 0x140000000）
// ---------------------------------------------------------------------------
// g_TerrainContext 是 .data 全局，只能用 kAob_TerrainContext 现算（见 Init）。
// 不要写死 RVA：DX11 是 0x2306E20，DX12 是 0x233E4A0（差 226,944 字节）。
//
// ---------------------------------------------------------------------------
// 函数目标一律用 HookInfoExe（按当前进程是 DX11 还是 DX12 各给一份）
// ---------------------------------------------------------------------------
// DX11 与 DX12 是两个独立编译的 exe，同一函数在两边的 RVA 不同。插件若只写一份
// DX11 的 RVA，在 DX12 上会被当成 DX12 自己的坐标解释（落在别的函数中段），
// 不报错但装错位置。HookInfoExe 让 Loader 按变体选正确的那一份。
//
// DX12 侧这些函数没有可读符号名（符号库里只有 IDA 的 sub_140xxxxxx 自动名），
// 但那也是合法符号名，ResolveByName 照样能解析 —— 所以两边都走符号解析，
// 不需要 AOB 兜底。
constexpr HookInfoExe kTargetRebakeCache = {
	HookName("WorldView::TerrainContext::RebakeCache"),
	HookRva(0x60B840) };

// Terrain::Cell::Manager::GetCellRenderData(TFGXInt2)   exe RVA 0xC60200
// 签名：void* (Cell::Manager* this, int64_t coord)   coord = x | (y << 32)
constexpr HookInfoExe kTargetGetCellRenderData = {
	HookName("Terrain::Cell::Manager::GetCellRenderData"),
	HookRva(0xC6E6D0) };

// WorldView::TerrainContext::TerrainBakeUpdate(float, unsigned)
// so 符号：_ZN9WorldView14TerrainContext17TerrainBakeUpdateEfj
// exe 入口 0x14060E7A0（RVA 0x60E7A0，size 0x500）。
// 它内部会遍历格、调 GetCellRenderData、把脏格送去 BakeCell —— 正是「让改动上屏」的触发器。
// 而 RebakeCache 只置 CellStateData |= 2，全引擎没有任何人消费那个位（这也是它一直没效果的原因）。
constexpr HookInfoExe kTargetTerrainBakeUpdate = {
	HookName("WorldView::TerrainContext::TerrainBakeUpdate"),
	HookRva(0x610300) };

// WorldView::TerrainContext::ProcessUpdates(UpdateContext const*, UpdateCellData*, uint,
//                                           GPUQueueType, uint)   exe RVA 0x609AA0, size 0x465
//
// 它是唯一真正把「哪个格要重画」翻译成 GetCellRenderData + BakeCell 的地方。
// TerrainBakeUpdate 和 RebakeCache 都不改这个列表，所以只改槽表不会上屏。
// 注入办法：拦它，用真实的一项做模板、把坐标换成目标格，再用 count=1 调一次原函数。
constexpr HookInfoExe kTargetProcessUpdates = {
	HookName("WorldView::TerrainContext::ProcessUpdates"),
	HookRva(0x60B330) };

// Terrain::Cell::BakeCell(BaseRenderingData const*, ArrayWrapper<MaterialDesc const>,
//                          BakeParams const&, BakeData const&, CommandStream*, SurfaceSet*, uint)
// exe RVA 0xC5EB80。反编译确认（0x140C5EB80）：
//   for (m = 0; m != MaterialDesc.count; ++m)
//     for (each of 4 neighbor RenderingData rd)
//       if (rd->slot[m].triCount != 0) {
//           surface.triCount   = rd + 8*m + 396;
//           surface.startIndex = rd + 8*m + 400;
//           CreateLocalSurface + DrawSurface
//       }
// 也就是说槽表**就是**唯一的入口，没有额外过滤。
// 拦它是为了观察：改写后的槽到底有没有走到 DrawSurface。
constexpr uintptr_t kRvaBakeCell = 0xC5EB80;

// BakeCell 里唯一决定「画不画」的分支：
//   v47 = CommandStream::CreateLocalSurface(cmdStream, &surfaceDesc);
//   if (v47 != 0) CommandStream::DrawSurface(cmdStream, v47, cs, ...);
// 返回 0 就静默跳过 —— 这是「槽对了、BakeCell 命中了、却没上屏」的最后一个嫌疑点。
constexpr uintptr_t kRvaCreateLocalSurface = 0x9628c0;
// BakeCell 结束时把烘好的 RT 拷给主渲染用的纹理集。没被调 = 烘了但没人用。
constexpr uintptr_t kRvaCopyBakedTextureSet = 0xC5FC00;
// Graphics::CommandStream::DrawSurface(unsigned, DynamicCSPtr, u16, u16)  exe 0x962960
// BakeCell 里唯一真正提交三角形的调用。统计它就能分清「没画」和「画了但渲染成黑」。
constexpr uintptr_t kRvaDrawSurface = 0x962960;

// 对象内部偏移
constexpr uintptr_t kOffContextToUpdateGrid = 0x008;   // ctx -> UpdateGrid*
constexpr uintptr_t kOffUpdateGridToCellMgr = 0x5A0;   // exe 实测（so 是 0x580）
// Cell::Manager::GetCellStateData 反编译（exe 0xC60250）：
//   return *(QWORD*)(this + 24) + (int)coord + *(DWORD*)this * HIDWORD(coord);
// 即 manager+0x18 是「每格 1 字节」的状态数组，行宽 manager+0。
constexpr uintptr_t kOffCellMgrStateData = 0x18;
// TerrainBakeUpdate 里 *(UpdateGrid + 376) 是打包的 {int32 x0, int32 y0}，
// 配 numCellsX/Y 做双重循环（坐标取模），只烘焙状态字节 bit0 置位的格。
constexpr uintptr_t kOffUpdateGridDirtyRect = 0x178;

// CellRenderData 里 64 个材质槽的起点与长度
// ---- cell <-> plot 权威映射表（由 TerrainContext::Startup 调 BuildCellPlotLists 建立）----
// .so 反编译 0x16E8A50 得到的确切结构：
//   obj+4696 : 每 cell 32 字节 { uint32 start[4]; uint32 count[4]; }   start/count = 该 cell 的
//              4 个 2x2 象限在 plot 列表里的起止（列表是连续追加的）
//   obj+4704 : 上面的容量（元素数��
//   obj+4712 : 上面的已用数（应等于 numCellsX*numCellsY = 242）
//   obj+4720 : plot 列表，每项 8 字节 { uint32 plotX; uint32 plotY; }
//   obj+4728 : plot 列表容量
//   obj+4736 : plot 列表已用数（应等于 plot 总数 = 44*22 = 968）
// 表在 Startup 时一次性建好，之后整个对局都有效，所以运行时直接读即可，不需要 hook。
// 这些偏移由 exe 0x140607A70 WorldView::TerrainContext::BuildCellPlotLists 反编译确认，
// 结构是 { void* ptr; uint32 cap; uint32 pad; uint32 count; }，与 .so 完全同构但整体 +64：
//   .so 的 4696/4704/4712  ->  exe 的 0x1298(4760)/0x12A0(4768)/0x12A8(4776)
//   .so 的 4720/4728/4736  ->  exe 的 0x12B0(4784)/0x12B8(4792)/0x12C0(4800)
// 证据：v47 = &list[8*pad_12A0[32]]; *v47 = v27; ++pad_12A0[32]; v52 = entries + 32*count;
constexpr uintptr_t kOffCellPlotEntries = 0x1298;
constexpr uintptr_t kOffCellPlotEntryCount = 0x12A8;
constexpr uintptr_t kOffPlotList = 0x12B0;
constexpr uintptr_t kOffPlotListCount = 0x12C0;

// ---------------------------------------------------------------------------
// plot 坐标 -> Cell::Manager 坐标（唯一权威，禁止在各处重复实现）
//
// y 方向是单纯的 y/2；x 方向有一个地图级环形偏移：
// 实测 plot(1,10)（平原）按 x/2 得到 cell(0,5)=OCEAN，
// 而整行里 PLAINS 只出现在 cell x=16 与 x=17。用 (x/2 + 16) % numCellsX 反推，
// plot x=43 / 1 / 3 分别落到 cell 15(GRASSLAND) / 16(PLAINS) / 17(PLAINS)，
// 与画面（红点左邻草地、本身平原、右邻平原）完全一致。
//
// 之前只有 RewriteCellSlots 用了这个修正，MarkCellDirty / RequestRebake 仍在用
// 旧公式，导致「槽表改的是 cell(16,5)，脏矩形却设在 cell(0,5)」——
// 烘焙从 (0,5) 起步、单轮格数有限，永远轮不到 16，于是画面上什么都不会变。
// ---------------------------------------------------------------------------
constexpr int32_t kCellRingOffsetX = 16;
constexpr int32_t kMaxCellCols = 64;

inline int32_t PlotToCellX(int32_t plotX) {
	return (plotX / 2 + kCellRingOffsetX) % kMaxCellCols;
}
inline int32_t PlotToCellY(int32_t plotY) {
	return plotY / 2;
}

// ---------------------------------------------------------------------------
// 消息契约（与 GameCore 侧 TerrainTypeRefresh.cpp 必须保持一致）
// ---------------------------------------------------------------------------
// payload:
//   int32  x
//   int32  y
//   char   terrainTypeName[N]   （NUL 结尾，地形类型名，如 "TERRAIN_DESERT"）
// payload:
//   int32  x
//   int32  y
//   int32  terrainType      （TerrainTypes 枚举；与 MaterialDesc+0 的 style id 同一判据）
//   char   typeName[]       （可选，NUL 结尾；没有就只靠 terrainType 匹配）
constexpr const char* kTopicTerrainRefresh = "terrain-type-changed";
constexpr size_t kMaxTypeName = 96;

typedef void* (__fastcall* GetCellRenderDataFn)(void* cellManager, int64_t coord);
typedef void(__fastcall* RebakeCacheFn)(void* terrainContext, bool updateTimer);
typedef void(__fastcall* TerrainBakeUpdateFn)(void* terrainContext, float dt, unsigned queue);
typedef void(__fastcall* ProcessUpdatesFn)(
	void* ctx, const void* updateContext, void* cells, unsigned count,
	unsigned queue, unsigned extra);
typedef void(__fastcall* BakeCellFn)(
	void* baseRenderingData, const void* materials, void* cells,
	void* bakeParams, void* textureSet, int64_t a6, unsigned queue);
typedef unsigned(__fastcall* CreateLocalSurfaceFn)(void* cmdStream, const void* desc);
typedef void(__fastcall* CopyBakedTextureSetFn)(
	void* src, void* dst, void* cmdStream, unsigned queue);
typedef void(__fastcall* DrawSurfaceFn)(
	void* cmdStream, unsigned surface, uint64_t cs, unsigned short a, unsigned short b);

// 高度重建通道开关。
// 实测（§26）：CellDesc 的 +0x08/+0x0C 是「顶点池索引 / 顶点数」，
// 我们填 0 时 job 拿到 0 个顶点，等于什么都没做；而 +0x10 会被 Execute
// 无条件写进 DynamicGeometryManager 的 entryTable，属于隐患。
// 在找到可靠顶点来源之前，这条通道默认关闭。
// 真正改高度的总开关（渲染线程消费，见 ConsumeHeightEdit）
// 【必须打开】ConsumeHeightEdit 在这位为 false 时直接 return，连带把
// BuildDenseOverride（整格重建）一起挡掉了 —— 这就是「日志里一条 Dense 都没有」的原因。
// 打开后 ApplyCellHeightEdit 会做两件事：改原 VB 顶点（粗网格）+ 整格重建（dense 覆盖它）。
// 基准都用 origC2 原始高度，不会累积。
volatile bool g_heightApplyEnabled = true;

struct HillsETCopy {
	float bh = 0, hs = 0;
	unsigned stride = 0, W = 0, H = 0;
	unsigned char* pix = nullptr;   // 自有副本（malloc）
	size_t pixBytes = 0;
	bool valid = false;             // 描述符本身可读
};
struct HillsTypeCopy {
	float scale = 0, wmul = 0, pivot = 0, baseH = 0;
	uintptr_t fnRva = 0;            // 谓词函数 RVA（仅识别用，不调用）
	HillsETCopy et;
	// 官方权重图（记录+48）：v81 = texel/255，决定「哪个 plot 吃这块元素」的渐变
	unsigned char* wPix = nullptr;
	size_t         wBytes = 0;
	unsigned       wStride = 0, wW = 0, wH = 0;
};
// 容量常量：所有"按整数下标写这个数组"的循环都必须用它，而不是字面量 16 或别的上限。
constexpr unsigned kMaxHillsTypes = 16;
static HillsTypeCopy g_hillsTypes[kMaxHillsTypes];
// 元素 pass 的基高 E（.so TerrainElementPass::Build 里 *(v6+160)，实测 3.5）。
// 官方合成式 h = (1-w)h_old + w(E + hs*u8 + bh)，E 参与绝对高度。
static float volatile g_hillsElemBase = 3.5f;
static unsigned g_hillsTypeCount = 0;
static HillsETCopy g_flatET[5];
static volatile long g_hillsCapturing = 0;

// 下一次 GetCellRenderData 命中时把真实指针与内容打出来。
// 渲染循环里它每帧被调用很多次，所以只 dump 一次。
volatile bool g_wantDump = false;

// 前向声明：IsReadableRange 定义在文件更后面，但 GetCellRenderData 的探针要用
bool IsReadableRange(const void* ptr, size_t len);

// 按真实 cell 网格把坐标归一化。
//
// 为什么必须有：GetCellRenderData 内部是 data + 944*(x + w*y)，**完全不做边界检查**，
// 越界的 x/y 会读到别的格甚至映像外的内存，随后被当成本格的渲染数据写进去。
// updateGrid 在这两个字段上给的是网格尺寸（实测 22×22 之类的 cell 网格）。
static void NormalizeCellCoord(void* updateGrid, int32_t* x, int32_t* y) {
	if (!updateGrid) return;
	const char* const ug = static_cast<const char*>(updateGrid);
	if (!IsReadableRange(ug + kOffUpdateGridToCellMgr, 12)) return;
	const char* const mgr = ug + kOffUpdateGridToCellMgr;
	const uint32_t gw = *reinterpret_cast<const uint32_t*>(mgr);
	const uint32_t gh = *reinterpret_cast<const uint32_t*>(mgr + 4);
	if (x && gw > 0 && gw <= 4096) *x = static_cast<int32_t>(static_cast<uint32_t>(*x) % gw);
	if (y && gh > 0 && gh <= 4096) *y = static_cast<int32_t>(static_cast<uint32_t>(*y) % gh);
}
// 定义在后面，但 GetCellRenderData 的无人值守自测要提前用

bool ApplyCellHeightEdit(void* updateGrid, int32_t cx, int32_t cy, float delta, int32_t terrainType, int32_t oldTerrainType);
void ConsumeHeightEdit(void);
// 构造并提交一条 HeightEdit::CellDesc，让引擎自己重建该 cell 的地形几何。
// 返回 true 表示已入队（真正的重建发生在下一帧）。

// 记录引擎在一次会话里实际调用 GetCellRenderData 用过的所有坐标。
// 这是判定「渲染 cell 网格多大」的唯一硬证据：
//   最大值 {(21,10)} -> 网格 22x11，plot(1,19)->cell(0,9) 成立
//   最大值 {(43,21)} -> 网格 44x22，渲染 cell 与 plot 是 1:1
static uint8_t g_seenCoord[64][64];
static int g_seenMaxX = -1;
static int g_seenMaxY = -1;
static int g_seenCount = 0;
GetCellRenderDataFn g_origGetCellRenderData = nullptr;

HookAPI* g_api = nullptr;
uintptr_t g_exeBase = 0;
GetCellRenderDataFn g_getCellRenderData = nullptr;
RebakeCacheFn       g_rebakeCache = nullptr;
TerrainBakeUpdateFn g_terrainBakeUpdate = nullptr;
ProcessUpdatesFn   g_origProcessUpdates = nullptr;
BakeCellFn         g_origBakeCell = nullptr;
CreateLocalSurfaceFn  g_origCreateLocalSurface = nullptr;
CopyBakedTextureSetFn g_origCopyBakedTextureSet = nullptr;
DrawSurfaceFn      g_origDrawSurface = nullptr;

// 目标格的 RenderingData*。BakeCell 里出现它时把槽表打出来。
volatile void* g_targetRd = nullptr;
// 需要强制走 desc[0] 的目标格：渲染器在 desc[1].m_hVB != 0 时只用 desc[1]，
// 而 desc[1] 的动态几何内容拿不到（VB 创建时 pData=null，LockAndFill 又被别的补丁占住）。
// 所以对目标格直接把 rd+392 清零，让它退回 desc[0] —— 那份几何是我们自己的 DEFAULT VB。
volatile void* g_forceDesc0Rd = nullptr;
// 我们的「几何覆盖槽」：desc[1]（rd+220）被填了自建网格的 rd。
// 引擎主渲染器在 desc[1].m_hVB != 0 时整格改用 desc[1]，所以不能再把它清零。
volatile void* g_desc1Rd = nullptr;
// 【高密度网格 · desc[0] 注入】实测：把 desc[1] 整套换成自建 buffer 后画面毫无变化，
// 而改 desc[0] 所指 VB 的内容会立刻生效 —— 主地形渲染走 desc[0]。
// 所以把 desc[0] 的 hVB/hIB/nTris/nVerts/baseIndex/baseVertex 指向自建网格，
// 并在 GetCellRenderData 返回前每帧兜底重写（引擎会重置这些字段）。
// 【重要】rd = *(manager+8) + 944*idx，数组扩容会整体搬家 → 缓存 rd 指针必然失效。
// 所以用 **cell 坐标** 作为唯一 key，每帧从 GetCellRenderData 拿到最新 rd 再写。
static int64_t g_denseCoord = INT64_MIN;
static void*   g_denseRd = nullptr;   // 仅诊断用，不参与匹配
static uint8_t g_denseOrigDesc0[176] = {};
static uint8_t g_denseNewDesc0[176] = {};
static bool    g_denseDesc0Active = false;
static unsigned short g_denseVB = 0;
static unsigned short g_denseIB = 0;
static unsigned       g_denseTris = 0;   // 诊断用：自建网格的三角形数

bool     g_patchHaveQuad = false;
uint32_t g_patchQuadStart = 0;
uint32_t g_patchQuadCount = 0;
int      g_patchQuadIndex = -1;      // 目标 plot 落在 cell 的哪个象限（0..3）
float    g_plotWorldX = 0.0f;          // 目标 plot 的世界坐标（由 FindCellForPlot 填）

// 官方元素贴图结构（内嵌在 872B 源实例 +760；Initialize 压缩到 64B 实例 +40）
//   +0 像素基址  +4 BaseHeight  +8 stride  +12 HeightScale  +20 width  +24 height
struct EtInfo { const unsigned char* pix; unsigned stride; unsigned w; unsigned h; float hs; float bh; };
static EtInfo g_ets[64];
static volatile long g_etCount = 0;
// ET 像素的原始 BLP 指针（去重用）。g_ets[k].pix 保存的是自拷贝，
// 因为 Initialize 之后 BLP 的像素缓冲会被回收（实测改地形时 u8 全读成 0，
// 高度被算成 -2.52，地形看起来「没变」）。
static const void* g_etSrc[64] = {};

int32_t  g_targetPlotX = 0;
int32_t  g_targetPlotY = 0;
float    g_plotWorldY = 0.0f;

// cell 的象限区间：rd + 68 + 32*q，[+24]=起始索引，[+28]=索引数量
static void ReadQuadRange(const char* rd, int q, uint32_t* start, uint32_t* count) {
	uint32_t s = 0, c = 0;
	if (rd && q >= 0 && q < 4 && IsReadableRange(rd, sizeof(tcr::RenderingData))) {
		const tcr::SubCell& sc =
			reinterpret_cast<const tcr::RenderingData*>(rd)->m_aBaseGeometry[0].m_aSubCells[q];
		s = sc.m_nFirstTri;
		c = sc.m_nTriCount;
	}
	if (start) *start = s;
	if (count) *count = c;
}

// 待注入的重画格（cell 坐标）。ProcessUpdates 每帧都会被调，注入一次即可。
volatile bool g_injectCell = false;
int64_t       g_injectCoord = 0;

// 【已废弃 · 仅作注释保留】ExeData(rva) = g_exeBase + rva，不做任何跨版本校正。
// 它只对 "sidecar 与当前映像同版" 成立；游戏一更新就静默指向别的函数 / 全局。
// 本文件里的所有取址已改为：
//   · .text 函数   -> api->ResolveByRva（SymbolMatch 跨版本校正）
//   · .data 全局   -> ResolveDataByAob（用 AOB 现算 disp32，见下面的常量）

// ---------------------------------------------------------------------------
// .data 全局槽：用 AOB 现算绝对地址
//
// SymbolMatch 只索引 .pdata（代码），.data 的旧 RVA 它一律返回 0，
// 所以 ExeData / ResolveByRva 对全局变量都无效。这里照抄
// UnlockModelLimit 的做法：AOB 锚在"引用该全局的那条 rip 相对指令"上，
// 命中后现读 disp32 算出目标地址 —— 这样跨版本也不需要改常量。
//
// 格式要求（同 ResolveDataByAob）：目标段以 xx xx xx xx 结尾，
// 前面若干条指令的字节必须两版都不变；index 用于区分兄弟引用点。
// ---------------------------------------------------------------------------
constexpr char kAob_TerrainContext[] =
	"41 32 C5 | 48 8D 0D xx xx xx xx";
constexpr char kAob_VertexSizes[] =
	"CC CC CC CC CC CC CC CC CC 8B C1 | 48 8D 0D xx xx xx xx";
constexpr char kAob_VBList[] =
	"48 83 EC 48 44 0F B7 C1 | 4C 8D 15 xx xx xx xx";

// ---------------------------------------------------------------------------
// 函数取址：ResolveByRva 主路径 + AOB 兜底（已移除：定位已内化到 Loader 的 SymbolMatch）
//
// 只用 ResolveByRva 是不够的：SymbolMatch 对落在 .pdata 空隙里的函数直接返回 0，
// 对某些函数又会"校正到入口附近"（可读但偏移变），两种情况都不会报错。
// 所以每个目标都配一条 AOB，主路径拿不到就扫特征码。
// ---------------------------------------------------------------------------
// 按当前进程的变体（DX11 / DX12）解析一个函数目标。
//
// 用 HookInfoExe 而不是单份 RVA：两个 exe 是独立编译的，同一函数 RVA 不同。
// 传错变体的 RVA 不会报错 —— Loader 会把它当成本变体自己的坐标，落在别的函数中段。
//
// 解析失败返回 nullptr，调用方 fail-closed（该功能不启用）。
inline void* ResolveExeFn(HookAPI* api, const HookInfoExe& target, const char* name) {
	if (!api) return nullptr;
	void* p = ResolveByHookInfoExe(api, target);
	if (!p && api->IsDebugLogEnabled()) {
		api->Log("[TerrainRebake] %s 解析失败（该变体的符号不可用）", name);
	}
	return p;
}

// ---------------------------------------------------------------------------
// 地形 VB 元数据（m_VBList）：判断 UpdateSubresource 是否会被 D3D11 静默拒绝。
//
// 依据：LockAndFillStaticVB（0x140951870）反汇编
//     lea r10, Graphics::_INTERNAL::m_VBList          ; 0x142B92200
//     mov r9d, [r10 + rax*8 + 18680h]   rax = 6*handle -> extra = base + 0x18680 + 48*h
//     mov r10, [r10 + r8*8 + 8540h]                   ; resource = base + 0x8540 + 8*h
// CreateVBAtHandle 把 [extra+0]=ByteWidth、[extra+4]=Usage 写进去。
// Usage: 0=IMMUTABLE(UpdateSubresource 静默失败) 1=DEFAULT(可更新) 2=DYNAMIC
// ---------------------------------------------------------------------------
// m_VBList 的实际绝对地址（Init 时解析；0 = 未解析）
static uintptr_t g_vbListAddr = 0;
// g_TerrainContext 的实际绝对地址
static uintptr_t g_terrainContextAddr = 0;
constexpr uintptr_t kOffVBResources = 0x8540;
constexpr uintptr_t kOffVBExtraData = 0x18680;
constexpr size_t    kVBExtraStride = 48;

struct VBInfo {
	unsigned byteWidth;
	unsigned usage;
	void*    resource;
};

static VBInfo ReadVBInfo(unsigned short h) {
	VBInfo info = { 0u, 0u, nullptr };
	if (!g_exeBase) return info;
	const char* const base = reinterpret_cast<const char*>(g_vbListAddr);
	if (!base) return info;
	const char* const extra = base + kOffVBExtraData + static_cast<size_t>(h) * kVBExtraStride;
	if (!IsReadableRange(extra, 0x18)) return info;
	info.byteWidth = *reinterpret_cast<const unsigned*>(extra);
	info.usage = *reinterpret_cast<const unsigned*>(extra + 4);
	void* const resSlot = const_cast<char*>(base + kOffVBResources +
		static_cast<size_t>(h) * 8);
	if (IsReadableRange(resSlot, 8)) {
		info.resource = *reinterpret_cast<void* const*>(resSlot);
	}
	return info;
}

// BaseGeometryDesc：RenderingData + 44 起，共 5 个，步长 176。
//   +0x00 bound(24)  +0x18 SubCell[4](128)  +0x98 nTris  +0x9C baseIndex
//   +0xA0 hIB        +0xA4 nVerts           +0xA8 baseVertex  +0xAC hVB
struct GeoDesc {
	unsigned ib;
	unsigned tris;
	unsigned baseIdx;
	unsigned verts;
	unsigned baseVtx;
	unsigned vb;
};

static GeoDesc ReadGeoDesc(const char* r, int i) {
	GeoDesc g = { 0u, 0u, 0u, 0u, 0u, 0u };
	// m_aBaseGeometry 只有 [2]（PDB：BaseGeometryDesc[2]）。desc[2..4] 并不存在，
	// 读它们只会落进 m_kIDGeometry 内部 —— 之前把 m_kIDGeometry.m_hVB（rd+920）
	// 当成了 desc[4].vb，纯属偏移巧合。
	if (!r || i < 0 || i >= 2) return g;
	if (!IsReadableRange(r, sizeof(tcr::RenderingData))) return g;
	const tcr::BaseGeometryDesc& d =
		reinterpret_cast<const tcr::RenderingData*>(r)->m_aBaseGeometry[i];
	g.tris = d.m_nTris;
	g.baseIdx = d.m_iBaseIndex;
	g.ib = d.m_hIB;
	g.verts = d.m_nVerts;
	g.baseVtx = d.m_iBaseVertex;
	g.vb = d.m_hVB;
	return g;
}

// 渲染时 GetCellRenderData 会返回真正的 RenderingData*，参数里的 this 也是真正的
// Cell::Manager*。在 hook 里打一次，就能一次性确定所有偏移，不用再猜。
// 把目标格塞进「这一帧要重画」的列表。
// UpdateCellData 至少前 8 字节是打包坐标；用原数组第一项当模板，只改坐标，
// 这样后面的字段（flags 等）保持引擎自己的合法值。
void __fastcall Detour_ProcessUpdates(
	void* ctx, const void* updateContext, void* cells, unsigned count,
	unsigned queue, unsigned extra) {
	if (!g_origProcessUpdates) return;

	if (g_injectCell) {
		g_injectCell = false;
		// 【关键】UpdateCellData 的步长是 0x0C（见 exe 0x1406098BC 的 add r13, 0Ch）：
		//   +0x00 int64 coord
		//   +0x08 uint  flags
		// ProcessUpdates 开头会把 m_bakeBatchCount / count_12C8 / count_12CC 清零，
		// 所以绝对不能在它之后再补一次调用 —— 那会把第一次的结果冲掉。
		// 正确做法：把原有项 + 目标格拼成一个数组，只调一次。
		alignas(16) static char merged[12 * 64];
		unsigned n = count < 63u ? count : 63u;
		if (cells && n > 0) {
			std::memcpy(merged, cells, 12u * n);
		}
		// 【关键】ProcessUpdates 里读第一项的 flags：
		//   mov edi, [r15+8]
		//   test edi, edi
		//   jnz  loc_140609797        ; flags != 0 -> 走另一条分支
		//   ...
		//   mov rdx, [rax+3A8h]
		//   cmp [rdx+4], edi
		//   jz   loc_140609807        ; 相等 -> 跳过 BakeCell
		// 也就是说 flags 非零时可能整格被跳过。注入项用 0 强制走烘焙路径。
		const uint32_t flags = 0u;
		*reinterpret_cast<int64_t*>(merged + 12u * n) = g_injectCoord;
		*reinterpret_cast<uint32_t*>(merged + 12u * n + 8) = flags;

		if (g_api && (kVerboseLog && g_api->IsDebugLogEnabled())) {
			g_api->Log("[TerrainRebake] inject redraw coord=%lld into %u cell(s)",
				static_cast<long long>(g_injectCoord), n + 1);
		}
		g_origProcessUpdates(ctx, updateContext, merged, n + 1, queue, extra);
		return;
	}

	g_origProcessUpdates(ctx, updateContext, cells, count, queue, extra);
}

void* __fastcall Detour_GetCellRenderData(void* cellManager, int64_t coord) {
	// 渲染线程：消费挂起的高度修改请求（图形接口只能在这里调）。
	ConsumeHeightEdit();
	// 一进对局、这个函数第一次被调用时就把网格参数打出来 ——
	// 不需要玩家手动 SetTerrainType，开机即得。
	{
		static bool gridLogged = false;
		if (!gridLogged && g_terrainContextAddr && g_api && (kVerboseLog && g_api->IsDebugLogEnabled())) {
			gridLogged = true;
			void* const ug = *reinterpret_cast<void* const*>(
				reinterpret_cast<char*>(g_terrainContextAddr) +
				kOffContextToUpdateGrid);
			if (ug && IsReadableRange(ug, 0x11B0)) {
				const int32_t gi = *reinterpret_cast<const int32_t*>(
					static_cast<const char*>(ug) + 0x1190);
				const int32_t gj = *reinterpret_cast<const int32_t*>(
					static_cast<const char*>(ug) + 0x1194);
				const int32_t sh = *reinterpret_cast<const int32_t*>(
					static_cast<const char*>(ug) + 0x11A4);
				g_api->Log("[TerrainRebake] grid(auto): iGridSize=%d jGridSize=%d "
					"coordShift=%d -> cell grid %dx%d",
					gi, gj, sh, gi >> sh, gj >> sh);
			}
		}
	}
	{
		const int32_t cx = static_cast<int32_t>(coord);
		const int32_t cy = static_cast<int32_t>(coord >> 32);
		if (cx >= 0 && cx < 64 && cy >= 0 && cy < 64) {
			if (!g_seenCoord[cy][cx]) {
				g_seenCoord[cy][cx] = 1;
				++g_seenCount;
				if (cx > g_seenMaxX) g_seenMaxX = cx;
				if (cy > g_seenMaxY) g_seenMaxY = cy;
			}
		}
		// 【A 方案】hook 住 GetCellRenderData，把所有实参的坐标范围打出来。
		// 判定 plot->cell 映射只需要回答一个问题：
		//   引擎会不会用 y >= 11（numCellsY）的坐标来调它？
		//   不会 -> 渲染网格确实 22x11，plot/2 成立
		//   会   -> 网格更高，plot 坐标被直接当 cell 用（1:1）
		if (g_api && (kVerboseLog && g_api->IsDebugLogEnabled())) {
			if (cy >= 11) {
				static int bigYWarn = 0;
				if (bigYWarn < 8) {
					++bigYWarn;
					g_api->Log("[TerrainRebake] COORD y=%d >= numCellsY(11), x=%d "
						"-> render grid is NOT 22x11", cy, cx);
				}
			}
			// 只在前 5 次采样时汇报，避免把日志刷爆（实测一分钟能跑 100 万次调用）
			static long callCount = 0;
			if (++callCount % 600 == 0 && callCount <= 3000) {
				int sawY19 = 0, sawY21 = 0, sawX43 = 0;
				for (int xx = 0; xx < 64; ++xx) {
					if (xx < 64 && g_seenCoord[19][xx]) sawY19 = 1;
					if (xx < 64 && g_seenCoord[21][xx]) sawY21 = 1;
				}
				for (int yy = 0; yy < 64; ++yy) {
					if (g_seenCoord[yy][43]) { sawX43 = 1; break; }
				}
				g_api->Log("[TerrainRebake] coord stats: calls=%ld distinct=%d "
					"maxX=%d maxY=%d sawY19=%d sawY21=%d sawX43=%d",
					callCount, g_seenCount, g_seenMaxX, g_seenMaxY,
					sawY19, sawY21, sawX43);
			}
		}
	}
	void* rd = g_origGetCellRenderData
		? g_origGetCellRenderData(cellManager, coord)
		: nullptr;
	if (g_wantDump && rd && g_api && (kVerboseLog && g_api->IsDebugLogEnabled())) {
		g_wantDump = false;
		const uint32_t mgrW = *reinterpret_cast<const uint32_t*>(cellManager);
		const uint32_t mgrH = *reinterpret_cast<const uint32_t*>(
			static_cast<char*>(cellManager) + 4);
		void* mgrData = *reinterpret_cast<void* const*>(
			static_cast<char*>(cellManager) + 8);
		g_api->Log("[TerrainRebake] REAL mgr=%p w=%u h=%u data=%p | coord=%lld rd=%p",
			cellManager, mgrW, mgrH, mgrData,
			static_cast<long long>(coord), rd);
		// 在这 944 字节里扫一遍，找满足槽表不变量的 512 字节区间 —— 直接定位偏移。
		const uint8_t* bytes = static_cast<const uint8_t*>(rd);
		for (int off = 0; off + 512 <= 944; off += 4) {
			const uint64_t* q = reinterpret_cast<const uint64_t*>(bytes + off);
			uint32_t prevHi = 0;
			bool ok = true, mono = false;
			int nzLo = 0;
			for (int k = 0; k < 64; ++k) {
				const uint32_t lo = static_cast<uint32_t>(q[k] & 0xFFFFFFFFu);
				const uint32_t hi = static_cast<uint32_t>(q[k] >> 32);
				if (lo > 200000u) { ok = false; break; }
				if (hi < prevHi) { ok = false; break; }
				if (hi != prevHi) mono = true;
				if (lo) ++nzLo;
				prevHi = hi;
			}
			if (ok && mono) {
				g_api->Log("[TerrainRebake]  >> SLOT TABLE at rd+0x%X (nzLo=%d) "
					"q0=%llu/%llu q1=%llu/%llu q2=%llu/%llu",
					off, nzLo,
					q[0] & 0xFFFFFFFFu, q[0] >> 32,
					q[1] & 0xFFFFFFFFu, q[1] >> 32,
					q[2] & 0xFFFFFFFFu, q[2] >> 32);
			}
		}
	}
	// 【高密度网格】目标格：把 desc[0] 指向自建网格。引擎会在烘焙/编辑时重置这些字段，
	// 所以每次返回前都检查一次（只有指针相等的格才进这个分支，开销可忽略）。
	// rd 可能为空：g_origGetCellRenderData 对非法坐标返回 null，
	// 而这里紧接着就要按 dr + 0xAC 取值，空指针会直接崩。
	if (rd && g_denseDesc0Active && g_denseVB && coord == g_denseCoord) {
		char* const dr = static_cast<char*>(rd);
		const unsigned short curVB =
			*reinterpret_cast<const unsigned short*>(dr + 44 + 0xAC);
		const unsigned curTris =
			*reinterpret_cast<const unsigned*>(dr + 44 + 0x98);
		static int dbgHit = 0;
		if (dbgHit < 8 && g_api && (kVerboseLog && g_api->IsDebugLogEnabled())) {
			++dbgHit;
			const VBInfo vi = ReadVBInfo(g_denseVB);
			g_api->Log("[TerrainRebake] Dense hit: coord=%lld rd=%p desc0.vb=%u(want %u) "
				"tris=%u(want %u) | newVB bytes=%u usage=%u res=%p",
				static_cast<long long>(coord), rd,
				static_cast<unsigned>(curVB), static_cast<unsigned>(g_denseVB),
				curTris, g_denseTris, vi.byteWidth, vi.usage, vi.resource);
		}
		if (curVB != g_denseVB) {
			std::memcpy(dr + 44, g_denseNewDesc0, 176);
			static int dlog = 0;
			if (dlog < 5 && g_api && (kVerboseLog && g_api->IsDebugLogEnabled())) {
				++dlog;
				g_api->Log("[TerrainRebake] Dense: 重写 desc[0] (engine had vb=%u)", curVB);
			}
		}
		reinterpret_cast<tcr::RenderingData*>(dr)->m_aBaseGeometry[1].m_hVB = 0;
	}
	// 目标格强制走 m_aBaseGeometry[0]：[1].m_hVB 非 0 时渲染器会整格改用 [1]。
	if (g_forceDesc0Rd && rd == g_forceDesc0Rd && rd != g_desc1Rd) {
		unsigned short* const dv = &reinterpret_cast<tcr::RenderingData*>(rd)
			->m_aBaseGeometry[1].m_hVB;
		if (*dv != 0) {
			*dv = 0;
			static int zlog = 0;
			if (zlog < 3 && g_api && (kVerboseLog && g_api->IsDebugLogEnabled())) {
				++zlog;
				g_api->Log("[TerrainRebake] force desc[0] on rd=%p (rd+392 cleared)", rd);
			}
		}
	}
	return rd;
}

// 读之前先确认这段地址真的可读 —— 候选偏移错了的话
// GetCellRenderData 会算出野指针，直接读就 SEH 崩溃（实测 0xC0000005）。
bool IsReadableRange(const void* ptr, size_t len) {
	if (!ptr || len == 0) return false;
	const uintptr_t start = reinterpret_cast<uintptr_t>(ptr);
	const uintptr_t end = start + len;
	if (end < start) return false;
	uintptr_t cur = start;
	int guard = 0;
	while (cur < end && guard++ < 64) {
		MEMORY_BASIC_INFORMATION mbi{};
		if (!VirtualQuery(reinterpret_cast<LPCVOID>(cur), &mbi, sizeof(mbi))) return false;
		if (mbi.State != MEM_COMMIT) return false;
		if (mbi.Protect & (PAGE_NOACCESS | PAGE_GUARD)) return false;
		const uintptr_t next =
			reinterpret_cast<uintptr_t>(mbi.BaseAddress) + mbi.RegionSize;
		if (next <= cur) return false;
		cur = next;
	}
	return cur >= end;
}

// 前向声明（定义在文件更后面）
static float HalfToFloat(unsigned short v);
static unsigned short FloatToHalf(float f);
static float TerrainElevation(int32_t terrainType);

// TerrainStyle 对象（artdef 解析结果宿主）。由 Detour_SetupTerrainStyle 在
// sub_1406240D0 返回后记录；SubmitHeightEditCellDesc 用它读丘陵抬升量。
static void* volatile g_terrainStyle = nullptr;

typedef void(__fastcall* HexRoundFn)(const float* pos, int* outIJ);
typedef void(__fastcall* HexWeightsFn)(const float* frac, float* w, int* off);
static HexRoundFn g_hexRound = nullptr;
static HexWeightsFn g_hexWeights = nullptr;

// ---------------------------------------------------------------------------
// 地形顶点捕获。
//
// 为什么必须在这里抓：
//   Terrain::Cell::Init::BlockInitializer::BuildGeometry（0x140C62550）是地形顶点
//   唯一被生成的地方，它调用
//       CreateVB(FGX_BUFFERUSAGE_STATIC, Format=0x15, nVertices, pData, ..., "Terrain_Cell_VB")
//       CreateVB(FGX_BUFFERUSAGE_STATIC, Format=0x24, nVertices, pData, ..., "Terrain_Cell_Material_VB")
//   pData 就是顶点数组，此后没有任何地方再保留它：
//     - CreateVBAtHandle 里 pTempBuffer = nullptr
//     - eType == STATIC 且 pData != nullptr 时 Desc.Usage = D3D11_USAGE_IMMUTABLE
//   也就是说 buffer 之后既读不回也改不了（UpdateSubresource 对 IMMUTABLE 无效）。
//   唯一的机会是创建的那一瞬间，把 pData 拷一份出来。
//
// stride 由 CreateVBAtHandle 里的
//       Desc.ByteWidth = nVertices * Graphics::_INTERNAL::m_nVertexSizes[Format]
// 给出，m_nVertexSizes 在 0x142D03C40。
//
// 拿到副本之后就有两条路可以改形状：
//   1) 用 CreateVB(STATIC, Format, n, nullptr, ...) 建一个 DEFAULT usage 的空 buffer
//      （pData 为 null 时 CreateVBAtHandle 不会设成 IMMUTABLE），
//      再用 LockAndFillStaticVB(handle, 新数据) 填进去，替换 CellRenderData 的 handle；
//   2) 或者在 hook 里直接把 pData 换成 nullptr 建 DEFAULT buffer，再自己填。
// DX12 侧 0x945CF0（IDA 结构匹配确认）：
//   与 CreateIB 共用同一 prologue 与同一个 AddResource 实例，唯一差别是 lea 指向的
//   ResourceList 全局。按 DX11 的双向序（函数地址 VB>IB、全局地址 VB>IB）对应：
//   函数 0x945CF0 > 0x944CA0、全局 0xF2B60C0 > 0x6C73040 → 0x945CF0 即 CreateVB。
constexpr HookInfoExe kTargetCreateVB = {
	HookName("Graphics::Renderer::CreateVB"),
	HookRva(0x945CF0) };

typedef unsigned short(__fastcall* CreateVBFn)(
	unsigned eType, unsigned format, unsigned nVertices, const void* pData,
	unsigned iThread, unsigned flags, const char* pName);
static CreateVBFn g_origCreateVB = nullptr;
// 提前声明：Detour_CreateVB 里要把地形 VB 建成 DEFAULT 后立刻填数据
typedef void(__fastcall* LockAndFillVBFn)(unsigned short handle, const void* pData);
static LockAndFillVBFn g_lockAndFillVB = nullptr;

// ---------------------------------------------------------------------------
// 动态几何 VB 的内容快照
//
// desc[1] 指向的 VB（本局是 5330）由引擎用 pData=nullptr 建出来（D3D11_USAGE_DEFAULT），
// 之后通过 LockAndFillStaticVB 填入内容 —— 所以创建时抓不到数据，只能在「填充」那一刻抓。
// 61 个格共享这一个 VB，每格用 BaseGeometryDesc.m_iBaseVertex 切自己那 465 个顶点。
// ---------------------------------------------------------------------------
struct VbMeta {
	unsigned short handle;
	unsigned short fmt;
	unsigned       nVertices;
	unsigned       stride;
	unsigned       hasData;
};
static VbMeta g_vbMeta[256];
static volatile long g_vbMetaCount = 0;

struct VbFillCapture {
	unsigned short handle;
	unsigned short pad;
	unsigned       bytes;
	unsigned char* data;
};
static VbFillCapture g_fillCap[24];
static volatile long g_fillCapCount = 0;

constexpr unsigned kMaxTerrainVbBytes = 4u << 20;
static unsigned char* g_editScratch = nullptr;

static void RecordVbMeta(unsigned short h, unsigned fmt, unsigned n, unsigned stride, bool hasData) {
	const long idx = g_vbMetaCount;
	if (idx < 0 || idx >= 256) return;
	g_vbMeta[idx].handle = h;
	g_vbMeta[idx].fmt = static_cast<unsigned short>(fmt);
	g_vbMeta[idx].nVertices = n;
	g_vbMeta[idx].stride = stride ? stride : 8u;
	g_vbMeta[idx].hasData = hasData ? 1u : 0u;
	g_vbMetaCount = idx + 1;
}

static const VbMeta* FindVbMeta(unsigned short h) {
	for (long i = 0; i < g_vbMetaCount && i < 256; ++i) {
		if (g_vbMeta[i].handle == h) return &g_vbMeta[i];
	}
	return nullptr;
}

static const VbFillCapture* FindFillCapture(unsigned short h) {
	for (long i = 0; i < g_fillCapCount && i < 24; ++i) {
		if (g_fillCap[i].handle == h) return &g_fillCap[i];
	}
	return nullptr;
}

struct VbHeightEdit {
	unsigned short handle;
	unsigned short pad;
	unsigned       start;
	unsigned       count;
	float          delta;
	volatile long  active;
};
static VbHeightEdit g_vbHeightEdit = { 0, 0, 0, 0, 0.0f, 0 };

static float HalfToFloat(unsigned short v);
static unsigned short FloatToHalf(float f);

static void ApplyRangeDelta(unsigned char* base, unsigned stride, unsigned start,
	unsigned count, float delta) {
	if (!base || stride < 8) return;
	for (unsigned v = start; v < start + count; ++v) {
		short* const hp = reinterpret_cast<short*>(base + static_cast<size_t>(v) * stride + 4);
		const float h0 = HalfToFloat(static_cast<unsigned short>(*hp));
		*hp = static_cast<short>(FloatToHalf(h0 + delta));
	}
}

typedef void(__fastcall* RawLockFillFn)(unsigned short handle, const void* data);
static RawLockFillFn g_rawLockFill = nullptr;

// LockAndFillStaticVB 是引擎上传动态几何的唯一入口。这里做两件事：
//   1) 首次填充时留一份原始数据（用于「原始高度 + delta」而不是累积叠加）
//   2) 若该 VB 挂了高度修改，把这次上传的数据改掉再交给原函数 ——
//      这样即使引擎之后重建几何重新填充，我们的修改也会被自动带上去。
void __fastcall Detour_LockAndFillStaticVB(unsigned short handle, const void* data) {
	// 【探针】确认地形 VB 的锁填充是否真的经过这里（前 12 次，一次性）
	{
		static volatile long s_seen = 0;
		const long n = s_seen;
		if (n < 12) {
			s_seen = n + 1;
			if (g_api) {
				const VbMeta* const pm = FindVbMeta(handle);
				g_api->Log("[TerrainRebake] LockFill[%ld] h=%u data=%p meta=%d fmt=%u nv=%u stride=%u",
					n, handle, data, pm != nullptr,
					pm ? pm->fmt : 0u, pm ? pm->nVertices : 0u, pm ? pm->stride : 0u);
			}
		}
	}
	if (!g_rawLockFill) return;
	const void* out = data;
	if (data) {
		const VbMeta* const m = FindVbMeta(handle);
		if (m && m->nVertices && (m->fmt == 21 || m->fmt == 36)) {
			const unsigned stride = m->stride ? m->stride : 8u;
			const unsigned long long need =
				static_cast<unsigned long long>(m->nVertices) * stride;
			if (need && need <= kMaxTerrainVbBytes) {
				// 1) 原始快照（只在第一次填充时抓）
				if (!FindFillCapture(handle) && g_fillCapCount < 24) {
					unsigned char* const cp = static_cast<unsigned char*>(
						std::malloc(static_cast<size_t>(need)));
					if (cp) {
						std::memcpy(cp, data, static_cast<size_t>(need));
						const long ci = g_fillCapCount;
						g_fillCap[ci].handle = handle;
						g_fillCap[ci].pad = 0;
						g_fillCap[ci].bytes = static_cast<unsigned>(need);
						g_fillCap[ci].data = cp;
						g_fillCapCount = ci + 1;
						if (g_api && (kVerboseLog && g_api->IsDebugLogEnabled())) {
							g_api->Log("[TerrainRebake] LockFill capture h=%u fmt=%u n=%u stride=%u bytes=%u",
								static_cast<unsigned>(handle), m->fmt, m->nVertices, stride,
								static_cast<unsigned>(need));
						}
					}
				}
				// 2) 挂了高度修改 → 改写本次上传的数据
				if (g_vbHeightEdit.active && handle == g_vbHeightEdit.handle) {
					if (!g_editScratch) {
						g_editScratch = static_cast<unsigned char*>(
							std::malloc(kMaxTerrainVbBytes));
					}
					if (g_editScratch) {
						std::memcpy(g_editScratch, data, static_cast<size_t>(need));
						ApplyRangeDelta(g_editScratch, stride, g_vbHeightEdit.start,
							g_vbHeightEdit.count, g_vbHeightEdit.delta);
						out = g_editScratch;
					}
				}
			}
		}
	}
	g_rawLockFill(handle, out);
}
static const unsigned* g_vertexSizes = nullptr;

struct TerrainVBCapture {
	unsigned short handle;
	unsigned short pad;
	unsigned       nVertices;
	unsigned       stride;
	unsigned       format;
	void*          copy;
	short*         origC2;   // 原始 c2 快照（仅 fmt=21 地形 VB），避免多次 +delta 累积
};
static TerrainVBCapture g_vbCapture[128];
static volatile long g_vbCaptureCount = 0;

unsigned short __fastcall Detour_CreateVB(
	unsigned eType, unsigned format, unsigned nVertices, const void* pData,
	unsigned iThread, unsigned flags, const char* pName) {
	// 关键改造：地形 VB 必须建成 D3D11_USAGE_DEFAULT，之后才能靠
	// UpdateSubresource 改内容而不用换句柄。
	// 原因：换句柄（rd+216 = 新 handle）会被引擎在 BakeCell 之前重置回旧值
	// （实测写 5333，BakeCell 里读到 3423），所以「改内容」是唯一稳的路。
	const bool isTerrainVB = pName && std::strstr(pName, "Terrain_Cell_VB") != nullptr;
	// 材质 VB（fmt=36）也要建成 DEFAULT：它的 c3 低字节是「材质 ID」，
	// 想按象限换材质就必须能改这块顶点数据。
	const bool isMatVB = pName && std::strstr(pName, "Terrain_Cell_Material_VB") != nullptr;
	const bool convert = (isTerrainVB || isMatVB) && pData && nVertices &&
		g_lockAndFillVB != nullptr;
	unsigned short h;
	if (convert) {
		// 【重大坑·已修】反编译 CreateVBAtHandle(0x140948D70) 确认：
		//   eType=0 + pData → 置 Desc.Usage=1(D3D11_USAGE_DEFAULT) 并 CreateBuffer
		//   eType=1        → 置 Desc.Usage=0(IMMUTABLE)
		// 且 pData=nullptr 时引擎只分配句柄槽位、根本不 CreateBuffer。
		// 之前这里是 (1u, nullptr)：日志实测地形 VB 全是
		//   CreateVB terrain h=5321 conv=1 usage=0 bytes=0 res=0000000000000000
		// 句柄合法但 buffer 不存在 —— 之后所有 LockAndFill/UpdateSubresource 都写进空气，
		// 这是「改顶点始终没效果」的总根因。
		h = g_origCreateVB(0u, format, nVertices, pData, iThread, flags, pName);
	} else {
		h = g_origCreateVB(eType, format, nVertices, pData, iThread, flags, pName);
	}
	if (isTerrainVB && g_api && (kVerboseLog && g_api->IsDebugLogEnabled())) {
		// conv=1 表示已经强制建成 DEFAULT；usage 必须是 1(DEFAULT)，
		// 否则后面的 UpdateSubresource 会被 D3D11 静默拒绝。
		const VBInfo vi = ReadVBInfo(h);
		g_api->Log("[TerrainRebake] CreateVB terrain h=%u conv=%d usage=%u bytes=%u res=%p fmt=%u n=%u",
			static_cast<unsigned>(h), convert ? 1 : 0,
			vi.usage, vi.byteWidth, vi.resource, format, nVertices);
	}

	// 记录元数据：即使是 pData==null 的 VB（引擎的动态几何缓冲）也要记，
	// 否则 LockAndFillStaticVB 的 hook 不知道要拷多少字节。
	// 只记地形量级的 VB（fmt 21/36 且顶点数 > 1024）：
	// 建图期间 CreateVB 会被调用上千次（城墙、地标…），全记会把表撑爆。
	{
		unsigned st = 0;
		if (g_vertexSizes) st = g_vertexSizes[format & 0x3F];
		if (st == 0 || st > 256) st = 8;
		if ((format == 21u || format == 36u) && nVertices > 1024u) {
			RecordVbMeta(h, format, nVertices, st, pData != nullptr);
		}
	}
	if (!pData || !nVertices || !pName) return h;
	// 全量日志：确认 rd+392 指向的那个实例叫什么名字。
	if (g_api && (kVerboseLog && g_api->IsDebugLogEnabled())) {
		static int vbAllLog = 0;
		if (vbAllLog < 48) {
			++vbAllLog;
			g_api->Log("[TerrainRebake] CreateVB h=%u fmt=%u n=%u name=%s",
				static_cast<unsigned>(h), format, nVertices, pName);
		}
	}
	// 放宽过滤：凡是名字带 Terrain 的都捕获。
	// 实测渲染走 rd+392 指向的实例（如 5327），名字未必是 Terrain_Cell_VB。
	if (!std::strstr(pName, "Terrain")) return h;

	unsigned stride = 0;
	if (g_vertexSizes) stride = g_vertexSizes[format & 0x3F];
	if (stride == 0) stride = 8;
	if (stride > 256) stride = 8;

	// 【必须先判上限再分配】原来 malloc 在容量检查之前，第 128 个之后每个 1MB 的地形 VB 都分配后丢弃（泄漏）。加载存档会创建几百个 -> 内存耗尽 -> 冻结。
	const long idx = g_vbCaptureCount;
	if (idx < 0 || idx >= 128) return h;
	const size_t bytes = static_cast<size_t>(nVertices) * stride;
	void* const cp = std::malloc(bytes);   // <cstdlib>
	if (!cp) return h;
	std::memcpy(cp, pData, bytes);

	if (idx >= 0) {
		g_vbCapture[idx].handle = h;
		g_vbCapture[idx].pad = 0;
		g_vbCapture[idx].nVertices = nVertices;
		// 【勿删】这两行记录格式与步长；丢掉它们会让每条抓取都变成
		// format=0/stride=0，FindVBCapture 的 fmt==21 判定全部失败，
		// 表现为 "HeightApply: vb=NNN 没有地形快照"。
		g_vbCapture[idx].stride = stride;
		g_vbCapture[idx].format = format;
		g_vbCapture[idx].copy = cp;
		g_vbCapture[idx].origC2 = nullptr;
		// 地形 VB（fmt=21）额外存一份 c2 原始值：多次 SetTerrainType 时
		// 每次都从「原始高度 + delta」算起，而不是在上次结果上继续加。
		if (format == 21u && stride >= 8u) {
			short* const oc = static_cast<short*>(
				std::malloc(sizeof(short) * static_cast<size_t>(nVertices)));
			if (oc) {
				for (unsigned vi = 0; vi < nVertices; ++vi) {
					oc[vi] = *reinterpret_cast<const short*>(
						static_cast<const char*>(cp) +
						static_cast<size_t>(vi) * stride + 4);
				}
				g_vbCapture[idx].origC2 = oc;
			}
		}
		g_vbCaptureCount = idx + 1;
		if (g_api && (kVerboseLog && g_api->IsDebugLogEnabled())) {
			g_api->Log("[TerrainRebake] VB capture[%ld]: h=%u name=%s fmt=%u n=%u stride=%u bytes=%zu",
				idx, static_cast<unsigned>(h), pName, format, nVertices,
				stride, bytes);
			const unsigned char* const b = static_cast<const unsigned char*>(cp);
			for (unsigned k = 0; k < 4 && k < nVertices; ++k) {
				const unsigned char* const v = b + static_cast<size_t>(k) * stride;
				const short* const s = reinterpret_cast<const short*>(v);
				if (stride >= 8) {
					g_api->Log("  [TerrainRebake] cap vtx[%u] i16=[%d,%d,%d,%d]",
						k, s[0], s[1], s[2], s[3]);
				}
			}
		}
	} else {
		std::free(cp);
	}
	return h;
}

// 对捕获到的顶点数组做一次全量统计，并落盘。
//
// 8 字节顶点 = 4 个 int16，但仅凭前几个样本分不清哪个是高度：
//   cap vtx[0] i16=[0, 48, 17460,  32387]
//   cap vtx[1] i16=[0, 64, 17681,  32133]
//   cap vtx[2] i16=[0, 80, 17803, -32634]
//   cap vtx[3] i16=[0, 96, 17718, -32122]
// i16[0] 只取 {0,128}、i16[1] 在 ±128 内步进 16，很像网格坐标；
// i16[2]/i16[3] 在 ±32000 跳变，可能是法线也可能是定点高度。
// 对 13 万个顶点统计每个分量的 s[min..max]/avg 与 u[min..max]，
// 就能立刻区分：
//   - 只在小范围连续变化  -> 坐标
//   - 覆盖 ±32767 全范围  -> 大概率是法线
//   - 有明显均值偏移      -> 高度

// ---------------------------------------------------------------------------
// 索引缓冲捕获 + cell 几何映射。
//
// BuildGeometry 里 IB 也是 STATIC+IMMUTABLE，同样只存在创建瞬间：
//   CreateIB(STATIC, IF_16BIT, nIndices, item->pData, thread, 0, "Terrain_Cell_IB")
// 每个 cell 的几何范围由 CellRenderData+396 的槽表给出：
//   每项 8 字节 { u32 triCount, u32 startIndex }，共 55 项
// startIndex 是 IB 内的索引偏移，索引值是顶点下标。
// 有了 (IB, 顶点) 就能把「某个 cell 用到的顶点」精确圈出来。
// DX12 侧 0x944CA0，判别依据同 CreateVB（全局 0x6C73040 更小 → 对应 IB）。
constexpr HookInfoExe kTargetCreateIB = {
	HookName("Graphics::Renderer::CreateIB"),
	HookRva(0x944CA0) };

typedef unsigned short(__fastcall* CreateIBFn)(
	unsigned eType, unsigned eFormat, unsigned nIndices, const void* pData,
	unsigned iThread, unsigned flags, const char* pName);
static CreateIBFn g_origCreateIB = nullptr;

struct IBCapture {
	unsigned short handle;
	unsigned short pad;
	unsigned       nIndices;
	void*          copy;
};
static IBCapture g_ibCapture[128];
static volatile long g_ibCaptureCount = 0;

unsigned short __fastcall Detour_CreateIB(
	unsigned eType, unsigned eFormat, unsigned nIndices, const void* pData,
	unsigned iThread, unsigned flags, const char* pName) {
	const unsigned short h = g_origCreateIB(
		eType, eFormat, nIndices, pData, iThread, flags, pName);

	if (!pData || !nIndices || !pName) return h;
	if (!std::strstr(pName, "Terrain_Cell")) return h;

	const size_t bytes = static_cast<size_t>(nIndices) * 2u;
	const long idxI = g_ibCaptureCount;
	if (idxI < 0 || idxI >= 128) return h;
	void* const cp = std::malloc(bytes);
	if (!cp) return h;
	std::memcpy(cp, pData, bytes);

	const long idx = idxI;
	if (idx >= 0 && idx < 128) {
		g_ibCapture[idx].handle = h;
		g_ibCapture[idx].pad = 0;
		g_ibCapture[idx].nIndices = nIndices;
		g_ibCapture[idx].copy = cp;
		g_ibCaptureCount = idx + 1;
		if (g_api && (kVerboseLog && g_api->IsDebugLogEnabled())) {
			const unsigned short* const s = static_cast<const unsigned short*>(cp);
			g_api->Log("[TerrainRebake] IB capture[%ld]: h=%u name=%s n=%u | idx[0..7]=%u %u %u %u %u %u %u %u",
				idx, static_cast<unsigned>(h), pName, nIndices,
				s[0], s[1], s[2], s[3], s[4], s[5], s[6], s[7]);
		}
	} else {
		std::free(cp);
	}
	return h;
}

static const IBCapture* FindIBCapture(unsigned short handle) {
	for (long i = 0; i < g_ibCaptureCount && i < 128; ++i) {
		if (g_ibCapture[i].handle == handle) return &g_ibCapture[i];
	}
	return nullptr;
}

static float HalfToFloat(unsigned short v) {
	const int sign = (v >> 15) & 1;
	const int exp = (v >> 10) & 0x1F;
	const int mant = v & 0x3FF;
	if (exp == 31) return 0.0f;
	float f;
	if (exp == 0) {
		f = static_cast<float>(mant) * (1.0f / 16777216.0f);   // 2^-24
	} else {
		// 用查表避免 1 << (exp-15) 在 exp<15 时的未定义行为
		static const float kPow2[32] = {
			1.0f / 32768.0f, 1.0f / 16384.0f, 1.0f / 8192.0f, 1.0f / 4096.0f,
			1.0f / 2048.0f,  1.0f / 1024.0f,  1.0f / 512.0f,  1.0f / 256.0f,
			1.0f / 128.0f,   1.0f / 64.0f,    1.0f / 32.0f,   1.0f / 16.0f,
			1.0f / 8.0f,     1.0f / 4.0f,     1.0f / 2.0f,    1.0f,
			2.0f, 4.0f, 8.0f, 16.0f, 32.0f, 64.0f, 128.0f, 256.0f,
			512.0f, 1024.0f, 2048.0f, 4096.0f, 8192.0f, 16384.0f, 32768.0f, 65536.0f,
		};
// 【修正】kPow2[i] 的定义是 2^(i-15)，正确索引就是 exp，不是 exp-1。
		// 用 exp-1 会让每个值都只有真值的一半：实测 raw=0x41C2 被读成 1.439，真值是 2.879。
		// 这直接让高度编辑的基准值、以及法线梯度的 dh 全部偏小一半。
		f = (1.0f + static_cast<float>(mant) / 1024.0f) * kPow2[exp];
	}
	return sign ? -f : f;
}

static unsigned short FloatToHalf(float f) {
	unsigned int x = 0;
	std::memcpy(&x, &f, sizeof(x));
	const unsigned sign = (x >> 16) & 0x8000u;
	int e = static_cast<int>((x >> 23) & 0xFFu) - 127 + 15;
	unsigned m = x & 0x7FFFFFu;
	if (e >= 31) return static_cast<unsigned short>(sign | 0x7C00u);
	if (e <= 0) {
		if (e < -10) return static_cast<unsigned short>(sign);
		m |= 0x800000u;
		const int shift = 14 - e;
		unsigned r = m >> shift;
		if ((m >> (shift - 1)) & 1u) ++r;
		return static_cast<unsigned short>(sign | r);
	}
	unsigned r = static_cast<unsigned>(e) << 10 | (m >> 13);
	if (m & 0x1000u) ++r;
	return static_cast<unsigned short>(sign | r);
}

// 找到某个 capture 记录（按 handle 区分 VB / IB）。
static const TerrainVBCapture* FindVBCapture(unsigned short handle) {
	for (long i = 0; i < g_vbCaptureCount && i < 128; ++i) {
		if (g_vbCapture[i].handle == handle) return &g_vbCapture[i];
	}
	return nullptr;
}
// ---------------------------------------------------------------------------
// 单 plot 材质：把目标 plot 的三角形切到一个「专属槽号 s」上。
// 机制（已验证）：绘制时槽号必须等于顶点 id 才有覆盖率；所以
//   1) s = 当前材质数量（其它 cell 的槽表里该槽为 0，不会被绘制）；
//   2) 槽表 slots[s] = {目标 plot 的三角形区间}；
//   3) 目标 plot 的材质顶点 id1=id2=s、w1=255,w2=0；
//   4) 本次 BakeCell 的材质数组第 s 项 = 新材质。
// 前提：目标 plot 的三角形在这段 IB 里连续；不连续就失败（回退到整格替换）。
// ---------------------------------------------------------------------------

// 打印目标 cell 的全部 buffer 句柄与 baseVertex，并用两种索引组合验证顶点映射。
//
// RenderingData 里有两组几何：
//   +204 IB  / +216 VB              （地形几何，fmt=21）
//   +908 IB / +916 baseVertex / +920 VB（材质几何，fmt=36，BakeCell 用它 + 槽表）
// BakeCell 里 FGXSurface 的填充证实 +916 是 baseVertex：
//   v107 = *(WORD*)(rd+908);  v108 = *(WORD*)(rd+920);  v106 = *(DWORD*)(rd+916);
// 而槽表的 startIndex（+396/+400）是 IB 内的偏移，索引值是加 baseVertex 前的局部值。

// ---------------------------------------------------------------------------
// 真正改地形高度：改 VB 副本里目标 cell 顶点的 comp2(FP16)，再重建 VB 并换句柄。
//
// 依据（§28 实测）：
//   cell(0,4): terrain ib=5367 vb=5316 | mat ib=5367 vb=5317 baseVtx=0
//   - 地形与材质共享同一个 IB（拓扑相同），VB 不同
//   - FGXSurface: uVertexBuffer=rd+920(matVB) uIndexBuffer=rd+908
//                 uBaseVertexIndex=rd+916  uStartIndex=rd+400
//   - 槽表 rd+396 = {u32 triCount, u32 startIndex} × 55
//   所以该 cell 的顶点下标 = baseVtx + IB[start .. start + triCount*3]
//
// VB 是 STATIC+IMMUTABLE，只能重建：
//   CreateVB(STATIC, fmt, n, nullptr) -> pData 为 null 时保持 D3D11_USAGE_DEFAULT
//   LockAndFillStaticVB(newH, 改后的数据) 整块 UpdateSubresource
//   替换 rd+216，AddRef 新句柄 / Release 旧句柄
// ---------------------------------------------------------------------------
// 线程边界：图形接口只能在渲染线程调用。
//
// HandleTerrainRefresh 是消息处理器（非渲染线程），而
//   - CreateVB 内部走 ResourceList::AddResource（有竞争）
//   - LockAndFillStaticVB 用 Graphics::_INTERNAL 的 immediate context
// 在消息线程直接调用会 0xC0000005。所以消息线程只登记请求，
// 由 Detour_GetCellRenderData（渲染线程，每帧几十万次）消费。
// 地形类型 -> 名义高度（世界单位）。0 GRASS / 1 GRASS_HILLS / 2 GRASS_MOUNTAIN /
// 3 PLAINS / 4 PLAINS_HILLS / 5 PLAINS_MOUNTAIN / 6..8 DESERT / 9..11 TUNDRA /
// 12..14 SNOW / 15 COAST / 16 OCEAN
// 地形类型 -> 相对「平地」的高度偏置（世界单位）。
// 来源：SDK pantry 的 ArtDefs/TerrainStyle.artdef（实测值，非推测）：
//   StandardHills: HighGrass 3.75 / HighPlains 3.00 / HighDesert 3.75 / HighTundra 3.75 / HighSnow 1.50
//   StandardCoastline: ShallowsHigh -3.5（Low -10.0）、StandardOcean: OceanHeight -12.0
//   RidgelineMountain: MountainHeight 32.0（SnowHigh 26 / SnowLow 24）
//   DesertMountain: MountainHeight 24.0
//   平地基准 = 5.0（实测最高频平台 +5.0000），所以：
//     丘陵 = 5.0 + 3.75 等；海岸 = -3.5（相对平地 -8.5）；深海 = -12（相对 -17）
static float TerrainElevation(int32_t t) {
	switch (t) {
		case 15: return -8.5f;    // COAST（-3.5 绝对，相对平地 5.0）
		case 16: return -17.0f;   // OCEAN（-12 绝对）
		case 1: case 7: case 10: return 3.75f;   // GRASS/DESERT/TUNDRA_HILLS
		case 4: return 3.0f;      // PLAINS_HILLS
		case 13: return 1.5f;     // SNOW_HILLS
		case 8: return 24.0f;     // DESERT_MOUNTAIN（DesertMountain 24）
		case 2: case 5: case 11: case 14: return 32.0f;   // 其它山脉（RidgelineMountain 32）
		case 0: case 3: case 6: case 9: case 12: return 0.0f;     // 平地
		default: return 0.0f;
	}
}

// 记录每个 cell 的**原始**地形类型：多次 SetTerrainType 时，高度始终以原始地形为基准，
// 否则「山脉 -> 丘陵」会以山脉为基准再减，直接沉到地下。
struct OrigTerrainEntry { int32_t cx, cy, type; };
static OrigTerrainEntry g_origTerrain[64];
static volatile long g_origTerrainCount = 0;

static int32_t GetOriginalTerrainType(int32_t cx, int32_t cy, int32_t fallback) {
	for (long i = 0; i < g_origTerrainCount && i < 64; ++i) {
		if (g_origTerrain[i].cx == cx && g_origTerrain[i].cy == cy)
			return g_origTerrain[i].type;
	}
	const long idx = g_origTerrainCount;
	if (idx >= 0 && idx < 64) {
		g_origTerrain[idx].cx = cx;
		g_origTerrain[idx].cy = cy;
		g_origTerrain[idx].type = fallback >= 0 ? fallback : 0;
		g_origTerrainCount = idx + 1;
	}
	return fallback >= 0 ? fallback : 0;
}

struct HeightRequest {
	volatile long active;
	int32_t cx;
	int32_t cy;
	float   delta;
	int32_t terrainType;      // 目标地形类型（15=COAST 16=OCEAN 视为水）
	int32_t oldTerrainType;   // 原地形类型
};
static HeightRequest g_heightReq = { 0, 0, 0, 0.0f, 0, -1 };

static void RequestHeightEdit(int32_t cx, int32_t cy, float delta, int32_t terrainType,
	int32_t oldTerrainType) {
	g_heightReq.cx = cx;
	g_heightReq.cy = cy;
	g_heightReq.delta = delta;
	g_heightReq.terrainType = terrainType;
	g_heightReq.oldTerrainType = oldTerrainType;
	g_heightReq.active = 1;
}

static void ConsumeHeightEdit(void) {
	if (!g_heightReq.active) return;
	g_heightReq.active = 0;
	if (!g_heightApplyEnabled || !g_terrainContextAddr) return;
	if (!IsReadableRange(reinterpret_cast<char*>(g_terrainContextAddr), 0x40)) return;
	void* const ug = *reinterpret_cast<void* const*>(
		reinterpret_cast<char*>(g_terrainContextAddr) + kOffContextToUpdateGrid);
	if (!ug) return;
	if (g_api && (kVerboseLog && g_api->IsDebugLogEnabled())) {
		g_api->Log("[TerrainRebake] ConsumeHeightEdit: cell(%d,%d) delta=%.2f",
			g_heightReq.cx, g_heightReq.cy, g_heightReq.delta);
	}
	ApplyCellHeightEdit(ug, g_heightReq.cx, g_heightReq.cy, g_heightReq.delta, g_heightReq.terrainType, g_heightReq.oldTerrainType);
}

// 地形顶点写入器 sub_140C39740(a1out, a2顶点元数据, a3高度场视图)。
// a3：+0 float* heightField、+8 int stride、+20 int W、+24 int H。
// 它只在「生成/重建顶点池」时被调用，是我们唯一能拿到 **1 单位分辨率 float 高度场** 的地方。
// 拿到之后就能自己按任意密度采样，彻底摆脱「8 单位顶点 + 插值」的限制。
// 【官方六边形权重】直接从 exe 里调用，避免移植 12 个分支出错：
//   sub_140C27740(HexRound):   float pos[3] -> int out[2]
//   sub_140C31500(Weights):    float frac[2] -> float w[4], int off[4][2]
constexpr uintptr_t kRvaHexRound = 0xC32390;
constexpr uintptr_t kRvaHexWeights = 0xC313A0;
// 官方地形高度查询：Terrain::Sampler::GetWorldHeightPredicated
//   Sampler = g_TerrainContext + 0x180（TerrainContext::Startup 里 add rcx,180h 后 call）
constexpr uintptr_t kOffContextToSampler = 0x180;
constexpr uintptr_t kRvaGetWorldHeight  = 0xAB5C90;
// __m128 f(Sampler*, FGXVector2(8B by value), double, int)
typedef float (__fastcall* GetWorldHeightFn)(void* sampler, __int64 vec2, double layer, int blocks);
static GetWorldHeightFn g_getWorldHeight = nullptr;
// HillsPassJob Execute 的 scale≠1 分支用这个做缩放空间 cube 取整（float 输出）。
//
// 【2026-12-05 更正】旧值 0xC323B0 **不是函数**：rva_to_symbol -dx11 对 0xC323B0 报
// "not found"，IDA 显示它 = 0xC32390（int 输出变体，0x151 字节）的 +0x20，
// 落在指令 `movaps [rsp+38h], xmm8` 的中段（0x140C323AE..B3）。按 float* 接返回值
// 又落进 int 变体的写盘口径，两者都不成立 —— 这就是 11-20 对账数据不可信的直接原因。
// Execute 本体在 0x140C2EBAC 调的是 **0xC32250**（0x13D 字节，函数起点，float 输出，
// 与插件这里「照 xyz 取整、结果留在 float*」的用法逐字对应）。
constexpr uintptr_t kRvaHexRoundScaled = 0xC32250;
typedef void(__fastcall* HexRoundScaledFn)(const float* xyz, float* outIJ);
static HexRoundScaledFn g_hexRoundScaled = nullptr;
// 追踪版本（只为取证）：拦 0xC32250 记前若干次「输入 cube 坐标 → 输出整数」。
// 只用 xref 确认过它只被 Hills Execute（0x140C2EBAC）调用，挂上去不会污染别处。
static HexRoundScaledFn g_origHexRoundScaled = nullptr;
static volatile long g_roundTraceCount = 0;
constexpr long kRoundTraceMax = 12;
// 把前若干次的输入 (a,b) 存下来：探针扫到同一个世界点时，就能把「引擎算这一格的
// 高度」和「插件按同口径算的 target」并排打出来 —— 这才是可解释的对账点。
static float g_traceIn[kRoundTraceMax][2] = {};
static volatile long g_traceStored = 0;
static void __fastcall Detour_HexRoundScaled(const float* xyz, float* outIJ) {
	if (g_origHexRoundScaled) g_origHexRoundScaled(xyz, outIJ);
	if (!g_api) return;
	const long n = InterlockedIncrement(&g_roundTraceCount);
	if (n <= kRoundTraceMax) {
		g_api->Log("[TerrainRebake] ROUNDTRACE in=(%.4f, %.4f, %.4f) -> out=(%.0f, %.0f)",
			static_cast<double>(xyz[0]), static_cast<double>(xyz[1]), static_cast<double>(xyz[2]),
			static_cast<double>(outIJ[0]), static_cast<double>(outIJ[1]));
		const long k = InterlockedIncrement(&g_traceStored) - 1;
		if (k >= 0 && k < kRoundTraceMax) {
			g_traceIn[k][0] = xyz[0];
			g_traceIn[k][1] = xyz[1];
		}
	}
}
typedef void(__fastcall* HexRoundFn)(const float* pos, int* outIJ);
typedef void(__fastcall* HexWeightsFn)(const float* frac, float* w, int* off);
// 官方地形采样器
//   TerrainContext::Startup 里: mov rcx,[r15+8] / add rcx,180h / call Sampler::Startup
//   => Sampler = *(g_TerrainContext + 8) + 0x180        （+8 就是 m_pUpdateGrid）
static void* GetTerrainSampler() {
	// TerrainContext 是 .data 全局，只能用 AOB 解析（SymbolMatch 只索引 .pdata）。
	// 早期这里写 g_exeBase + kRvaTerrainContext：DX11 恰好对上，DX12 差 226,944 字节。
	if (!g_terrainContextAddr) return nullptr;
	const char* const ctx = reinterpret_cast<const char*>(g_terrainContextAddr);
	if (!IsReadableRange(const_cast<char*>(ctx), 16)) return nullptr;
	char* const ug = *reinterpret_cast<char* const*>(const_cast<char*>(ctx) + 8);
	if (!ug || !IsReadableRange(ug, 0x200)) return nullptr;
	char* const sp = ug + kOffContextToSampler;
	if (!IsReadableRange(sp, 0x100)) return nullptr;
	return sp;
}

constexpr HookInfoExe kTargetVertexWriter = {
	HookName("sub_140C39740"),
	HookRva(0xC47DE0) };
typedef unsigned __int64(__fastcall* VertexWriterFn)(void* a1, void* a2, void* a3);
static VertexWriterFn g_origVertexWriter = nullptr;
static const float* g_heightField = nullptr;
static int g_heightStride = 0;
static int g_heightW = 0;
static int g_heightH = 0;

// 每次 VertexWriter 调用 = 某个 cell 的一段顶点。记录 (offX, offY) 与高度场的配对，
// 这样才能把"目标 cell 的局部坐标"映射到高度场索引：
//   X = (gx<<shift) + offX      Y = (gy<<shift) + offY + (X>>1)
struct HeightFieldRef {
	const float* base;     // 引擎的临时缓冲（加载后会被释放，绝不能再读）
	float* copy;           // 自己的副本，之后一律读这个
	int stride, w, h;
	int offX, offY;
	unsigned count;
};
static HeightFieldRef g_hfRefs[64];
static volatile long g_hfRefCount = 0;

static unsigned __int64 __fastcall Detour_VertexWriter(void* a1, void* a2, void* a3) {
	// 只读缓存 a3 的四个字段，然后原样转发，不改变任何行为
	if (a3 && IsReadableRange(a3, 0x20)) {
		const float* const f = *reinterpret_cast<const float* const*>(a3);
		const int stride = *reinterpret_cast<const int*>(static_cast<const char*>(a3) + 8);
		const int w = *reinterpret_cast<const int*>(static_cast<const char*>(a3) + 20);
		const int h = *reinterpret_cast<const int*>(static_cast<const char*>(a3) + 24);
		if (f && stride > 0 && w > 0 && h > 0 && w <= 8192 && h <= 8192 && IsReadableRange(f, 4)) {
			if (f != g_heightField || stride != g_heightStride || w != g_heightW || h != g_heightH) {
				g_heightField = f;
				g_heightStride = stride;
				g_heightW = w;
				g_heightH = h;
				if (g_api && (kVerboseLog && g_api->IsDebugLogEnabled())) {
					g_api->Log("[TerrainRebake] HeightField captured: base=%p stride=%d size=%dx%d "
						"h[0]=%.3f h[mid]=%.3f",
						f, stride, w, h,
						static_cast<double>(f[0]),
						static_cast<double>(f[(stride * (h / 2) + w / 2)]));
				}
			}
			// 记录 (offX, offY) ↔ 高度场 的配对（每个 cell 组合一条，最多 64 条）
			if (a2 && IsReadableRange(a2, 0x20)) {
				const char* const ap = static_cast<const char*>(a2);
				const int offX = *reinterpret_cast<const int*>(ap + 4);
				const int offY = *reinterpret_cast<const int*>(ap + 8);
				const unsigned cnt = *reinterpret_cast<const unsigned*>(ap + 16);
				bool dup = false;
				const long n = g_hfRefCount;
				float* sharedCopy = nullptr;
				for (long k = 0; k < n && k < 64; ++k) {
					if (g_hfRefs[k].base == f) {
						if (g_hfRefs[k].offX == offX && g_hfRefs[k].offY == offY) { dup = true; break; }
						if (!sharedCopy) sharedCopy = g_hfRefs[k].copy;   // 同一张图，复用副本
					}
				}
				if (!dup && n < 64) {
					// 【必须拷贝】这个高度场属于加载期的临时缓冲，加载结束就被释放，
					// 保存裸指针到运行时再读会直接访问违例（已实测崩溃）。
					const size_t bytes = static_cast<size_t>(stride) * h * sizeof(float);
					float* cp = sharedCopy;
					if (!cp && bytes > 0 && bytes <= 8u * 1024 * 1024) {
						cp = static_cast<float*>(std::malloc(bytes));
						if (cp) std::memcpy(cp, f, bytes);
					}
					// 注意：这里绝不能 return —— 那会跳过原始 VertexWriter，导致引擎写不出顶点。
					if (!cp) { /* 拷不下来：只是不记录这条，继续走原函数 */ }
					else {
					g_hfRefs[n].base = f; g_hfRefs[n].copy = cp;
					g_hfRefs[n].stride = stride;
					g_hfRefs[n].w = w; g_hfRefs[n].h = h;
					g_hfRefs[n].offX = offX; g_hfRefs[n].offY = offY;
					g_hfRefs[n].count = cnt;
					g_hfRefCount = n + 1;
					if (g_api && (kVerboseLog && g_api->IsDebugLogEnabled()) && n < 12) {
						g_api->Log("[TerrainRebake] HFRef[%ld] off=(%d,%d) size=%dx%d count=%u copy=%p",
							n, offX, offY, w, h, cnt, cp);
					}
					}
				}
			}
		}
	}
	if (!g_origVertexWriter) return 0;
	return g_origVertexWriter(a1, a2, a3);
}

// DYNAMIC 顶点缓冲的 Map/Unmap。相比 CreateVB(pData) 一次性上传，
// 这条路径能直接拿到 CPU 可写指针 —— 拿到指针就证明 GPU buffer 真的存在，
// 是"CreateBuffer 到底成功没有"最可靠的判据。
constexpr uintptr_t kRvaLockDynamicVB = 0x951B10;
constexpr uintptr_t kRvaUnlockVB = 0x95FAF0;
// 真实签名（PDB）：LockDynamicVB(u16 h, u32 iThreadIndex) -> void*
//                 UnlockVB(u16 h, u32 iThreadIndex, u32 flags)
typedef void* (__fastcall* LockDynamicVBfn)(unsigned short h, unsigned int iThread);
typedef void (__fastcall* UnlockVBfn)(unsigned short h, unsigned int iThread, unsigned int flags);
static LockDynamicVBfn g_lockDynamicVB = nullptr;
static UnlockVBfn g_unlockVB = nullptr;
constexpr uintptr_t kRvaLockAndFillStaticVB = 0x9517d0;
constexpr uintptr_t kRvaLockAndFillStaticIB = 0x951740;
typedef void(__fastcall* LockAndFillIBfn)(unsigned short handle, const void* pData);
static LockAndFillIBfn g_lockAndFillIB = nullptr;

constexpr uintptr_t kRvaAddRefVB = 0x940550;
constexpr uintptr_t kRvaReleaseVB = 0x956B60;

typedef unsigned short(__fastcall* AddRefVBfn)(unsigned short handle);
typedef unsigned short(__fastcall* ReleaseVBfn)(unsigned short handle);
static AddRefVBfn g_addRefVB = nullptr;
static ReleaseVBfn g_releaseVB = nullptr;

static volatile long g_heightApplyCount = 0;

// 用网格 1-ring 最小二乘反解局部梯度，再按实测公式重算法线：
//     gx,gy = 局部坐标下 dh/dx, dh/dy（最小二乘）
//     dcol  = gx - 0.5*gy      （高度场列方向 = (X+1, Y-0.5)）
//     nx = -1.3795*dcol ;  ny = -1.0792*gy
//     byte = clamp(128 + trunc(50*n), 0, 255)
// 只重算「被改高度的顶点 + 它们的 1-ring 邻居」。
static void RecomputeNormalsForVerts(char* data, unsigned stride, unsigned cellStart,
	unsigned cellCount, const GeoDesc& d0, const IBCapture* ib,
	const unsigned short* sel, unsigned nSel) {
	if (!ib || !ib->copy || !data || stride < 8 || cellCount == 0 || cellCount > 2048) return;
	const unsigned short* const idx = reinterpret_cast<const unsigned short*>(ib->copy);
	const uint64_t s0 = d0.baseIdx;
	const uint64_t e0 = s0 + static_cast<uint64_t>(d0.tris) * 3ull;
	if (e0 > ib->nIndices) return;

	// 邻接表（只用本 cell 的顶点，下标减 cellStart）
	static unsigned short nb[2048][8];
	static unsigned char nbn[2048];
	std::memset(nbn, 0, cellCount);
	for (uint64_t k = s0; k + 2 < e0; k += 3) {
		for (int a = 0; a < 3; ++a) {
			const unsigned va = static_cast<unsigned>(idx[k + a]) + d0.baseVtx;
			if (va < cellStart || va >= cellStart + cellCount) continue;
			const unsigned ra = va - cellStart;
			for (int b = 0; b < 3; ++b) {
				if (a == b) continue;
				const unsigned vb2 = static_cast<unsigned>(idx[k + b]) + d0.baseVtx;
				if (vb2 < cellStart || vb2 >= cellStart + cellCount) continue;
				const unsigned rb = vb2 - cellStart;
				bool dup = false;
				for (unsigned q = 0; q < nbn[ra]; ++q) if (nb[ra][q] == rb) { dup = true; break; }
				if (!dup && nbn[ra] < 8) nb[ra][nbn[ra]++] = static_cast<unsigned short>(rb);
			}
		}
	}

	// 需要更新的集合：选中顶点 + 其 1-ring
	static unsigned char dirty[2048];
	std::memset(dirty, 0, cellCount);
	for (unsigned i = 0; i < nSel && i < 1024; ++i) {
		const unsigned v = sel[i];
		if (v < cellStart || v >= cellStart + cellCount) continue;
		const unsigned rv = v - cellStart;
		dirty[rv] = 1;
		for (unsigned q = 0; q < nbn[rv]; ++q) dirty[nb[rv][q]] = 1;
	}

	auto hOf = [&](unsigned rv) -> float {
		const char* const p = data + static_cast<size_t>(cellStart + rv) * stride;
		return HalfToFloat(static_cast<unsigned short>(*reinterpret_cast<const short*>(p + 4)));
	};

	unsigned updated = 0;
	for (unsigned rv = 0; rv < cellCount; ++rv) {
		if (!dirty[rv] || nbn[rv] < 2) continue;
		const char* const vp = data + static_cast<size_t>(cellStart + rv) * stride;
		const float x0 = static_cast<float>(*reinterpret_cast<const short*>(vp + 0));
		const float y0 = static_cast<float>(*reinterpret_cast<const short*>(vp + 2));
		const float h0 = hOf(rv);
		// 最小二乘：dh = gx*dx + gy*dy
		double sxx = 0, sxy = 0, syy = 0, sxh = 0, syh = 0;
		for (unsigned q = 0; q < nbn[rv]; ++q) {
			const unsigned rn = nb[rv][q];
			const char* const np = data + static_cast<size_t>(cellStart + rn) * stride;
			const double dx = static_cast<double>(*reinterpret_cast<const short*>(np + 0)) - x0;
			const double dy = static_cast<double>(*reinterpret_cast<const short*>(np + 2)) - y0;
			const double dh = static_cast<double>(hOf(rn)) - h0;
			// 距离太远的邻居权重低（1/r^2）
			const double w = 1.0 / (dx * dx + dy * dy + 1.0);
			sxx += w * dx * dx; sxy += w * dx * dy; syy += w * dy * dy;
			sxh += w * dx * dh;  syh += w * dy * dh;
		}
		const double det = sxx * syy - sxy * sxy;
		if (det < 1e-9 && det > -1e-9) continue;
		const double gx = (sxh * syy - syh * sxy) / det;
		const double gy = (syh * sxx - sxh * sxy) / det;
		const double dcol = gx - 0.5 * gy;
		double nx = -1.3795 * dcol;
		double ny = -1.0792 * gy;
		if (nx > 2.5) nx = 2.5; if (nx < -2.5) nx = -2.5;
		if (ny > 2.5) ny = 2.5; if (ny < -2.5) ny = -2.5;
		int b6 = 128 + static_cast<int>(50.0 * nx);
		int b7 = 128 + static_cast<int>(50.0 * ny);
		if (b6 < 0) b6 = 0; if (b6 > 255) b6 = 255;
		if (b7 < 0) b7 = 0; if (b7 > 255) b7 = 255;
		char* const wp = data + static_cast<size_t>(cellStart + rv) * stride;
		wp[6] = static_cast<char>(b6);
		wp[7] = static_cast<char>(b7);
		++updated;
	}
	if (g_api && (kVerboseLog && g_api->IsDebugLogEnabled())) {
		g_api->Log("[TerrainRebake] Normals: 重算 %u 个顶点（选中 %u + 1-ring）", updated, nSel);
	}
}

// ---------------------------------------------------------------------------
// 【复制 + 局部细分】保留原网格，只把「目标 plot 内的三角形」做 1->9 内部加点
//
// 不用「连边中点（1->4）」的原因：边中点会落在邻居三角形边的中间 -> T-junction -> 裂缝。
// 内部加点只改三角形内部，三条边 AB/BC/CA 一个字节不动，邻居完全不知情。
//
// 数据流：
//   · 原 1388 顶点原样复制（plot 外几何逐字节相同）
//   · 原 2696 三角形：重心离 plot 中心 >= 40 -> 原样复制；< 40 -> 1->9
//   · 新顶点只有内部点，高度 = 原三角形重心插值 + 形状叠加
//   · 不需要矩形网格、不需要重心重采样、不需要补洞
// ---------------------------------------------------------------------------
// 【世界↔hex 矩阵】Execute 的 128B 块描述是 **行主序 4×4**（行在 +0x00/+0x10/+0x20/+0x30，
// 每行 4 个 float）。引擎按 **列** 取用：
//   i0 = worldX, i1 = worldY - worldX/2, i2 = -(i0+i1)
//   c0 = M[0][0]*i0 + M[1][0]*i1 + M[2][0]*i2 + M[0][3]
//   c1 = M[0][1]*i0 + M[1][1]*i1 + M[2][1]*i2 + M[1][3]
// 再对 (c0,c1,-c0-c1) 做 cube 取整就是该点落在哪个 hex（Execute 的 0x140C2E484 那一步）。
// 本机实测（2026-12-05 建图取证）：c0 = X/64 - Y/96、c1 = -X/72 - Y/144。
// 每块自带一份，改地形时按世界范围挑块。
// 实测（2026-12-05 多块比对）：每个块的矩阵系数与平移**完全相同**（tx=ty=0），
// 块只是迭代窗口，变换是**全局**的。所以只存一份，不按块存。
// （旧版按块存 256 份 + 就近挑块：块数远超 256 时会静默套用错块矩阵，shape-audit 已列为最大风险。）
static float g_hillsMatrix[8] = {};      // m00,m10,m20,tx, m01,m11,m21,ty
static volatile long g_hillsMatrixValid = 0;

// 世界(1 单位分辨率) -> cube 实数坐标（未取整）
static bool WorldToHexCube(float wx, float wy, float* c0, float* c1) {
	if (!c0 || !c1) return false;
	if (g_hillsMatrixValid <= 0) return false;
	const float i0 = wx;
	const float i1 = wy - wx * 0.5f;
	const float i2 = -(i0 + i1);
	*c0 = g_hillsMatrix[0] * i0 + g_hillsMatrix[1] * i1 + g_hillsMatrix[2] * i2 + g_hillsMatrix[3];
	*c1 = g_hillsMatrix[4] * i0 + g_hillsMatrix[5] * i1 + g_hillsMatrix[6] * i2 + g_hillsMatrix[7];
	return true;
}

// 【引擎口径的 ET 采样】Execute 的 scale≠1 分支逐字（0x140C2EBD0..0x140C2ED10）：
//   输入 (worldX, worldY) 是 **1 单位分辨率的世界坐标**（不是 hex 序号）；
//   xyz = scale*(X, Y-X/2, -(X + Y-X/2)) → cube 取整 → 4 权重 + 4 组 (±1,0) 偏移
//   texel = ((Q-Δx) mod W, ((Q-Δx)>>1 + R-Δy) mod H)，h = Σ w·(u8·hs + bh)
// 【原始口径】不做任何坐标变换，直接按 (a, b) 当 Execute 的 record[6]/[7] 用。
// 上层用它来并排试几种「插件世界坐标 → 引擎世界坐标」的换算，一次实机就能定下来。
static float HillsTargetRaw(const HillsTypeCopy* hillType, float a, float b, int uShift = 0) {
	if (!hillType || !hillType->et.pix) return 0.0f;
	const HillsETCopy& e = hillType->et;
	const float s = hillType->scale;
	float xyz[3] = { a * s, b * s, -(a + b) * s };
	float ij[2] = { 0.0f, 0.0f };
	if (g_hexRoundScaled) g_hexRoundScaled(xyz, ij);
	else { ij[0] = std::floor(xyz[0] + 0.5f); ij[1] = std::floor(xyz[1] + 0.5f); }
	const float frac[2] = { xyz[0] - ij[0], xyz[1] - ij[1] };
	float w[4] = { 0.0f, 0.0f, 0.0f, 0.0f };
	int off[4][2] = {};
	if (g_hexWeights) g_hexWeights(frac, w, &off[0][0]);
	const int qi = static_cast<int>(ij[0]) + uShift, ri = static_cast<int>(ij[1]);
	const int W = static_cast<int>(e.W), H = static_cast<int>(e.H);
	if (W <= 0 || H <= 0) return 0.0f;
	float acc = 0.0f;
	// 不归一化：引擎就是 Σ w·(u8·hs+bh)，权重是重心的单位分解。
	for (int k = 0; k < 4; ++k) {
		if (w[k] <= 0.0f) continue;
		const int i = qi - off[k][0], j = ri - off[k][1];
		int tx = i % W; if (tx < 0) tx += W;
		int ty = ((i >> 1) + j) % H; if (ty < 0) ty += H;
		acc += w[k] * (e.pix[static_cast<size_t>(ty) * e.stride + tx] * e.hs + e.bh);
	}
	return acc;
}

static float HillsTargetWorld(const HillsTypeCopy* hillType, float wx, float wy) {
	// Execute 的 record[7] = worldY - worldX/2
	return HillsTargetRaw(hillType, wx, wy - wx * 0.5f);
}
// 【形状路径开关】拆成两档，便于启用时做 A/B 二分（shape-audit 2026-12-05 建议）：
//   高度与 FD 法线原本共用一个开关，翻开后混在一起，出了事故分不清是哪一半。
// 两者都为 false 时行为与 12-04 完全一致（余弦近似兜底）。
constexpr bool kHillsShapeHeight = false;   // ET 高度路径（sampleH）
constexpr bool kHillsShapeNormal = false;   // FD 中心差分法线（computeNormal）
// 兼容旧名：只要任一路径开启就算"形状路径启用"（诊断日志用）。
constexpr bool kHillsShapeEnabled = kHillsShapeHeight || kHillsShapeNormal;

// Hills pass 的权重重整（Execute 0x140C2E430 逐字）：pivot==0.5 时**不重整**（原权重直接用）；
// 否则广义 logistic：x=2w，x<1 → x/((1/p−2)(1−x)+1)；x≥1 → (x−1)/((1/(1−p)−2)(2−x)+1)+1；最后 ×0.5。
static float HillsSmoothstep(float p, float w) {
	if (w <= 0.0f) return 0.0f;
	if (w >= 1.0f) return 1.0f;
	if (p == 0.5f) return w;
	const float x = w + w;
	float r;
	if (x < 1.0f) r = x / ((1.0f / p - 2.0f) * (1.0f - x) + 1.0f);
	else r = (x - 1.0f) / ((1.0f / (1.0f - p) - 2.0f) * (1.0f - (x - 1.0f)) + 1.0f) + 1.0f;
	return r * 0.5f;
}

// 【一次性诊断】不靠公式猜「哪个 cell 拥有这个 plot」：直接扫候选 cell 的顶点缓冲，
// 数有多少顶点落在这个 plot 的世界坐标附近。命中数非零的 cell 才是真正的归属格。
// 顶点布局 8B：short x @0, short y @2（局部坐标，与 vb->copy 同源）。
static void DiagnosePlotCellsOnce(void* cellManager, int32_t cx0, int32_t cy0) {
	static bool done = false;
	if (done || !g_api || !(kVerboseLog && g_api->IsDebugLogEnabled()) || !cellManager || !g_getCellRenderData) return;
	done = true;
	for (int32_t dy = -2; dy <= 2; ++dy) {
		for (int32_t dx = -2; dx <= 2; ++dx) {
			const int32_t nx = cx0 + dx, ny = cy0 + dy;
			void* const rd = g_getCellRenderData(cellManager,
				static_cast<int64_t>(nx) | (static_cast<int64_t>(ny) << 32));
			if (!rd || !IsReadableRange(rd, 944)) continue;
			const GeoDesc d0 = ReadGeoDesc(static_cast<const char*>(rd), 0);
			const TerrainVBCapture* const vb = FindVBCapture(static_cast<unsigned short>(d0.vb));
			if (!vb || !vb->copy || vb->stride < 8 || d0.verts == 0) continue;
			// cell 世界原点 = 4 个 quad 包围盒并集的 min
			const char* const rb = static_cast<const char*>(rd);
			float mnX = 1e30f, mnY = 1e30f;
			for (int q = 0; q < 4; ++q) {
				const float* const b = reinterpret_cast<const float*>(rb + 32 * q);
				if (!IsReadableRange(const_cast<char*>(rb) + 32 * q, 96)) continue;
				if (!(b[20] > b[17])) continue;
				if (b[17] < mnX) mnX = b[17];
				if (b[18] < mnY) mnY = b[18];
			}
			if (mnX > 1e29f) continue;
			const char* const data = static_cast<const char*>(vb->copy);
			int hits = 0;
			float bestD = 1e30f, bestX = 0.0f, bestY = 0.0f;
			for (unsigned vi = 0; vi < d0.verts && vi < vb->nVertices; ++vi) {
				const char* const p = data + static_cast<size_t>(vi) * vb->stride;
				const float lx = static_cast<float>(*reinterpret_cast<const short*>(p + 0));
				const float ly = static_cast<float>(*reinterpret_cast<const short*>(p + 2));
				// 局部 → 世界：wx = mnX + lx；wy = mnY + (ly + 48) / (√3/2)
				const float wx = mnX + lx;
				const float wy = mnY + (ly + 48.0f) * 1.1547005f;
				const float ddx = wx - g_plotWorldX, ddy = wy - g_plotWorldY;
				const float d2 = ddx * ddx + ddy * ddy;
				if (d2 < 40.0f * 40.0f) ++hits;
				if (d2 < bestD) { bestD = d2; bestX = wx; bestY = wy; }
			}
			if (hits > 0 || bestD < 90.0f * 90.0f)
				g_api->Log("[TerrainRebake] CellScan: cell=(%d,%d) verts=%u hits(40u)=%d nearest=(%.1f,%.1f) d=%.1f cellMin=(%.1f,%.1f)",
					nx, ny, d0.verts, hits, static_cast<double>(bestX), static_cast<double>(bestY),
					static_cast<double>(std::sqrt(bestD)), static_cast<double>(mnX), static_cast<double>(mnY));
		}
	}
}

void MarkCellDirty(void* updateGrid, int32_t cellX, int32_t cellY);
// 【安全开关】加载存档会重放 TerrainBuilder 的编辑 -> 触发重建。
// 打开 8 邻格扫描 + 每格标脏会形成「重建→标脏→重烘→再重建」的循环，把加载卡死（实测）。


static constexpr bool kEnableNeighbourScan = false;
static constexpr bool kEnableDirtyMark = true;
// 【调试】把目标 plot 的三角形退化成一点（绕序/索引退化），画面在那一格留洞。
// 洞的位置 = 当前选中几何的位置，用来直观校验选点是否正确。
static constexpr bool kDebugHole = false;
// 【调试】把选中顶点的高度直接压到 -200 米，那一格会露出天空盒。
// 坑的位置 = 当前选中几何的位置，比调高度更好判断偏移。
static constexpr bool kDebugPit = false;
// 【调试】关掉 BuildRefinedCell（ET 采样重建）。它会在粗网格写入之后再上传一份
// 用 ET 高度算出来的顶点数据，把 kDebugPit 的深坑覆盖掉（实测 -200 完全不可见）。
static constexpr bool kEnableRefine = false;
static constexpr float kRaiseTest = 3.75f;   // 官方丘陵抬升量（ET: E=3.5 + 高度项）
// 【调试】深坑走「自建 VB + 换 desc[0] 句柄 + 标脏」这条已验证有效的路径。
static constexpr bool kDebugPitOverride = true;
static int64_t volatile g_pendingCoord = INT64_MIN;
static unsigned short volatile g_pendingVB = 0;
static int64_t volatile g_checkCoord = INT64_MIN;
static unsigned short volatile g_checkVB = 0;
static bool BuildRefinedCell(void* rd, int64_t cellCoord, void* cellManager,
	const GeoDesc& d0, const TerrainVBCapture* vb, const IBCapture* ib,
	float cxPlot, float cyPlot, int32_t terrainType, int32_t origType,
	float* outShift) {
	if (!rd || !g_origCreateVB || !g_origCreateIB || !g_lockDynamicVB || !g_unlockVB) return false;
	// 一次性：扫出真正拥有这个 plot 的 cell（不依赖任何坐标公式）
	DiagnosePlotCellsOnce(cellManager,
		static_cast<int32_t>(cellCoord), static_cast<int32_t>(cellCoord >> 32));
	// 【入口日志】记录引擎到底烘焙了哪些 cell —— 用来确认「目标 plot 所属的 cell」是否也被烘到。
	// plot(13,6) 按 odd-r 应属 cell(6,3)，若这里从没出现过 (6,3)，说明引擎根本不烘它，
	// 那就必须由我们主动标脏 / 主动取它的 render data 来重建。
	if (g_api && (kVerboseLog && g_api->IsDebugLogEnabled()))
		// 【核对 plot 身份】把四个量放一起，确认 g_plotWorldX/Y 到底对应哪个 plot。
		// 世界→plot 用实测锚点反解：py = round((wy+720.56)/55.4256)，
		// px = round((wx+1407.99-32*(py&1))/64)。若反解结果 ≠ g_targetPlotX/Y，说明
		// 「引擎给的 plot 坐标」和「世界坐标」指向不同的格子 —— 那才是一直改错地方的原因。
		{
			const float pyF = (g_plotWorldY + 720.56f) / 55.4256f;
			const int32_t pyR = static_cast<int32_t>(std::floor(pyF + 0.5f));
			const float pxF = (g_plotWorldX + 1407.99f - 32.0f * static_cast<float>(pyR & 1)) / 64.0f;
			const int32_t pxR = static_cast<int32_t>(std::floor(pxF + 0.5f));
			g_api->Log("[TerrainRebake] PlotIdentity: targetPlot=(%d,%d) world=(%.1f,%.1f) "
				"worldDecoded=(%d,%d) %s",
				g_targetPlotX, g_targetPlotY,
				static_cast<double>(g_plotWorldX), static_cast<double>(g_plotWorldY),
				pxR, pyR,
				(pxR == g_targetPlotX && pyR == g_targetPlotY) ? "一致" : "不一致<<<");
		}
		g_api->Log("[TerrainRebake] Refine enter: cell=(%d,%d) plot=(%d,%d) verts=%u tris=%u",
			static_cast<int32_t>(cellCoord), static_cast<int32_t>(cellCoord >> 32),
			g_targetPlotX, g_targetPlotY, d0.verts, d0.tris);
	if (!vb || !vb->copy || vb->stride < 8 || !ib || !ib->copy) {
		g_api->Log("[TerrainRebake] Refine skip: vb=%d vbcopy=%d stride=%u ib=%d ibcopy=%d (vbCap=%ld ibCap=%ld)",
			vb != nullptr, (vb && vb->copy) ? 1 : 0, vb ? vb->stride : 0u,
			ib != nullptr, (ib && ib->copy) ? 1 : 0, g_vbCaptureCount, g_ibCaptureCount);
		return false;
	}
	if (!d0.verts || !d0.tris || d0.verts > 16384 || d0.tris > 16384) return false;
	if (d0.baseIdx + static_cast<uint64_t>(d0.tris) * 3ull > ib->nIndices) return false;
	if (d0.baseVtx + d0.verts > vb->nVertices) return false;

	const char* const data = static_cast<const char*>(vb->copy);
	const unsigned short* const idx =
		static_cast<const unsigned short*>(ib->copy) + d0.baseIdx;

	static char vbuf[65536 * 8];
	static unsigned short ibuf[65536 * 3];
	if (d0.verts > 65536) return false;

	std::memcpy(vbuf, data + static_cast<size_t>(d0.baseVtx) * vb->stride,
		static_cast<size_t>(d0.verts) * 8u);
	unsigned nv = d0.verts;
	unsigned nIdx = 0;
	unsigned subdivCount = 0;

	// 【形状来源：官方 ET（TerrainElement 高度图），运行时读，零写死】
	//
	// 官方 Build(0x140C2C200) 的采样口径（本轮反编译）：
	//   u = P · M列0 ；  v = P · M列1 + (u>>1)
	//   M = T1(平移到 bbox 中心) · ROTATIONS[(6-rotIdx)%6] · T2(平移回 hex 中心)
	//   ⇒ rotIdx=0 时退化为「hex 中心落在 ET 的 (W/2, H/2)」，u/v ∈ [0, W-1]
	//   ⇒ clamp 到 ET 的 width/height，最近邻取 texel
	// 高度：h_elem = E + ET[+12]*u8 + ET[+4]，E = pass+176 = 3.5
	//       ET 结构：+4 BaseHeight/255、+12 HeightScale/255、+16 pixel、+24 stride、+36 W、+40 H
	//
	// 【历史坑】这里原来写的是 fabs(g_ets[k].hs - etHs*255)，
	// 而 g_ets[k].hs 已经是 HeightScale/255（0.055），etHs 是 HeightScale（14），
	// 拿 0.055 比 3570 永远不匹配 ⇒ etPick 恒空 ⇒ 退化到 2048² 图集中心，
	// 采到的是图里的过渡区（u8 ∈ [12,216]），地形才会凹下去。
	//
	// 蒙版半径：官方实测单格丘陵影响半径 37~40（TERRAIN_PROGRESS §1.5）。
	// 【官方高度采样器】GetTerrainSampler() 给出 TerrainContext+0x180 的 Sampler，
	// g_getWorldHeight 就是引擎自己的 GetWorldHeightPredicated（IsHighlandWorld 已在用）。
	// 它能直接读「任意世界坐标处的高度场值」—— 这是 ground truth，
	// 不依赖「元素图 texel 定位」这个还没对齐的环节。
	// 本轮先只做诊断：打印格心 / 半径 20 / 半径 40 的官方高度，
	// 用来判断「HDM 在 ApplyDirect 之后是否已经反映新地形」。
	void* const sampler = GetTerrainSampler();
	const char* const rdp = static_cast<const char*>(rd);
	const float cellX0 = *reinterpret_cast<const float*>(rdp + 44);
	const float cellY0 = *reinterpret_cast<const float*>(rdp + 48);
	auto sampleOfficial = [&](float px, float py) -> float {
		if (!sampler || !g_getWorldHeight) return -1e9f;
		const float wx = cellX0 + px;
		const float wy = cellY0 + (px + 2.0f * py) * 0.57735026f;
		__int64 v2 = 0;
		reinterpret_cast<float*>(&v2)[0] = wx;
		reinterpret_cast<float*>(&v2)[1] = wy;
		const float h = g_getWorldHeight(sampler, v2, 0.0, 0);
		if (h < -200.0f || h > 2000.0f) return -1e9f;
		return h;
	};
	const float kR = 40.0f;
	// TerrainStyle 基址（High*Height @+48、各元素层 @+128/+1672.. 都在里面）
	const char* const styleBase =
		static_cast<const char*>(static_cast<const void*>(g_terrainStyle));
	// 【形状来源：官方元素高度图（ET），全链路确定性，无「最接近」匹配】
	//
	//   1. terrainType → ElemNameForTerrain（依据 Terrains.artdef 的 TerrainSubType.XrefName）
	//   2. 元素名 → FindElemSemantic（strcmp 精确匹配，无模糊）
	//   3. ElemSemantic 的 88B：+80 = BaseHeight/255、+84 = HeightScale 原值
	//      （该结构里字段名 hs/bh 与实际偏移相反，这里按偏移取，注释写明）
	//   4. blob[1] = ds1 母图（草丘 2048²）、blob[2] = ds2（1024²）
	//   5. 官方 Build(0x140C2C200) 采样口径：
	//        1 texel = 1 世界单位（i2Dims=1.0 ↔ 2048 世界跨度）
	//        hex 中心落 ET 的 (W/2, H/2)
	//      ⇒ u = worldX 在 ET 上的位置，v = worldY 在 ET 上的位置
	//      世界 y 与局部 (dx,dy) 的关系：worldY = Y0 + (lx + 2*ly)/√3
	const char* const elemName = ElemNameForTerrain(terrainType);
	const ElemSemantic* const es = elemName ? FindElemSemantic(elemName) : nullptr;

	float elemHS = 0.0f;      // HeightScale 原值（14 / 10 / 12）
	float elemBH255 = 0.0f;   // BaseHeight/255（0.094 ...）
	const unsigned char* pixPtr = nullptr;
	int pixStride = 0, pixW = 0, pixH = 0;
	int blobOff = 0;
	if (es) {
		elemBH255 = es->hs;    // +80 = BaseHeight/255
		elemHS = es->bh;       // +84 = HeightScale
		const void* const entry = es->blob[1];   // ds1 = 2048²
		if (entry && IsReadableRange(const_cast<void*>(entry), 64)) {
			const char* const ep = static_cast<const char*>(entry);
			const unsigned char* const px =
				*reinterpret_cast<const unsigned char* const*>(ep + 0);
			const unsigned sz = *reinterpret_cast<const unsigned*>(ep + 0x28);
			blobOff = static_cast<int>(*reinterpret_cast<const unsigned*>(ep + 0x20));
			const int sd = static_cast<int>(std::sqrt(static_cast<double>(sz)) + 0.5);
			if (px && sd >= 64 && sd <= 4096 &&
				sz == static_cast<unsigned>(sd) * static_cast<unsigned>(sd)) {
				pixPtr = px;
				pixStride = sd;
				pixW = sd;
				pixH = sd;
			}
		}
	}
	const float kHS = elemHS / 255.0f;
	const float kBH = elemBH255 * 64.0f;

	// 【官方 Hills pass 口径】（HANDOVER §10.2；Execute 0x140C2E430）
	// 类型选择：hs×255 与 artdef HeightScale 匹配（运行时 g_hillsTypes 捕获副本），
	// 同名地形对里取 wmul 最大者（=1.0 的全高变体；0.5 变体峰值减半，与官方实测不符）。
	// 不认类型索引、不认谓词 RVA —— 换版本/换顺序都跟随数据。
	const HillsTypeCopy* hillType = nullptr;
	if (es && elemHS > 0.0f && g_hillsTypeCount && !g_hillsCapturing) {
		float bestWmul = -1.0f;
		const unsigned scan = g_hillsTypeCount < kMaxHillsTypes ? g_hillsTypeCount : kMaxHillsTypes;
		for (unsigned t = 0; t < scan; ++t) {
			const HillsTypeCopy& c = g_hillsTypes[t];
			if (!c.et.pix || c.et.W == 0 || c.et.H == 0 || c.et.stride < c.et.W) continue;
			if (std::fabs(c.et.hs * 255.0f - elemHS) > 0.5f) continue;
			if (c.wmul > bestWmul) { bestWmul = c.wmul; hillType = &c; }
		}
	}
	if (hillType && (hillType->pivot <= 0.001f || hillType->pivot >= 0.999f)) {
		static volatile long s_pivotWarn = 0;
		if (InterlockedCompareExchange(&s_pivotWarn, 1, 0) == 0 && g_api)
			g_api->Log("[TerrainRebake] WARN hills pivot=%.5f：HillsSmoothstep 会除零 → Inf → "
				"FloatToHalf 0x7C00 → HalfToFloat 读回 0（静默，日志看不出）",
				static_cast<double>(hillType->pivot));
	}
	// 编辑 hex 的**整数** hex 坐标（Execute 的 record[6]/record[7] 同口径）。
	// 编辑 hex 的 cube 整数坐标（Execute 的 0x140C2E484 那一步，用块矩阵）。
	int editQ = 0, editR = 0;
	bool editHexOk = false;
	if (hillType) {
		float c0 = 0.0f, c1 = 0.0f;
		if (WorldToHexCube(g_plotWorldX, g_plotWorldY, &c0, &c1)) {
			float cubeU[3] = { c0, c1, -c0 - c1 };
			float hij[2] = { 0.0f, 0.0f };
			if (g_hexRoundScaled) g_hexRoundScaled(cubeU, hij);
			else { hij[0] = std::floor(c0 + 0.5f); hij[1] = std::floor(c1 + 0.5f); }
			editQ = static_cast<int>(hij[0]);
			editR = static_cast<int>(hij[1]);
			editHexOk = true;
			// 【不要改成轴向坐标 (11,6)】插件里有**两套** hex 空间：
			//   - WorldToHexCube + g_hexRoundScaled 这一套（本图实测给出 (-4,-8)），
			//     ownWeightAt 内部也是用同一套算 hij 再与 editQ/editR 比对的；
			//   - odd-r 地图坐标（plot(14,6) → 轴向 q=11,r=6），只用于世界↔plot 换算。
			// 之前把 editQ/editR 换成轴向坐标后两套混用，W 恒为 0、一个顶点都不产出
			// （实测 Refine ET W=0.00、采样成功=0、新顶点=0、画面无变化）。
			// 所以这里必须保留 WorldToHexCube 的结果，它在自己的空间里是对的。
		}
	}
	// ET 采样：世界坐标 → 引擎口径（scale → cube 取整 → 4 权重/偏移 → texel）。
	auto hillsTarget = [&](float wx, float wy) -> float {
		return HillsTargetWorld(hillType, wx, wy);
	};
	// 顶点处的「本 hex 权重」：在同一 cube 格子上算重心权重，看编辑 hex 是否在 4 角内。
	// （Execute 里 w 来自元素记录的 2bit 权重；插件用「离编辑 hex 的重心权重」近似同一意图。）
	// 【统计】wOwn 分布：全为 0 就说明「编辑 hex 认错了」→ 形状一点都不会出现（不是崩）。
	float ownSum = 0.0f; int ownCalls = 0; int ownHits = 0;
	auto ownWeightAt = [&](float wx, float wy) -> float {
		if (!editHexOk) return 0.0f;
		float c0 = 0.0f, c1 = 0.0f;
		if (!WorldToHexCube(wx, wy, &c0, &c1)) return 0.0f;
		float cubeU[3] = { c0, c1, -c0 - c1 };
		float hij[2] = { 0.0f, 0.0f };
		if (g_hexRoundScaled) g_hexRoundScaled(cubeU, hij);
		else { hij[0] = std::floor(c0 + 0.5f); hij[1] = std::floor(c1 + 0.5f); }
		const float fracU[2] = { c0 - hij[0], c1 - hij[1] };
		float w4[4] = { 0.0f, 0.0f, 0.0f, 0.0f };
		int off4[4][2] = {};
		if (g_hexWeights) g_hexWeights(fracU, w4, &off4[0][0]);
		float wOwn = 0.0f;
		for (int k = 0; k < 4; ++k) {
			if (static_cast<int>(hij[0]) - off4[k][0] == editQ &&
				static_cast<int>(hij[1]) - off4[k][1] == editR) wOwn = w4[k];
		}
		++ownCalls; if (wOwn > 0.0f) { ++ownHits; ownSum += wOwn; }
		return wOwn;
	};
	// hex 坐标（Civ6 odd-r offset：列宽 64、行高 55.4249）
	const int hj = static_cast<int>(std::floor(g_plotWorldY / 55.4249f + 0.5f));
	const int hi = static_cast<int>(std::floor(
		(g_plotWorldX - static_cast<float>(hj) * 32.0f) / 64.0f + 0.5f));
	// 世界坐标 → ET 上的起点（1 texel = 1 世界单位，按图尺寸 wrap）
	auto wrapIdx = [](int v, int m) -> int {
		if (m <= 0) return 0;
		int r = v % m;
		if (r < 0) r += m;
		return r;
	};
	const int uBase = wrapIdx(static_cast<int>(std::floor(g_plotWorldX)), pixW);
	const int vBase = wrapIdx(static_cast<int>(std::floor(g_plotWorldY)), pixH);

	if (g_api && (kVerboseLog && g_api->IsDebugLogEnabled())) {
		g_api->Log("[TerrainRebake] Refine src: tType=%d elem=%s found=%d | "
			"HS=%.1f BH255=%.4f | side=%d blobOff=0x%X pix=%p | "
			"hex=(%d,%d) base=(%d,%d) world=(%.1f,%.1f)",
			terrainType, elemName ? elemName : "(none)", es ? 1 : 0,
			static_cast<double>(elemHS), static_cast<double>(elemBH255),
			pixW, blobOff, const_cast<void*>(static_cast<const void*>(pixPtr)),
			hi, hj, uBase, vBase,
			static_cast<double>(g_plotWorldX), static_cast<double>(g_plotWorldY));
		{
			const float hc = sampleOfficial(cxPlot, cyPlot);
			const float h20 = sampleOfficial(cxPlot + 20.0f, cyPlot);
			const float h40 = sampleOfficial(cxPlot + 40.0f, cyPlot);
			// 【已长着的丘就别再叠一层】官方高度场若本来就在这一格抬起来了（中心比 r=40 高 1.2 m 以上），
			// 说明引擎自己已经给了丘；再叠一个回退鼓包会变成 2 倍高度（12-05 实测 8.38 → 10.78）。

			// 判断在函数顶部用 alreadyHill 做（见 kHillsFallH 处），这里只留说明。
			// 注意：这是每次 BuildRefinedCell 的局部量，不能放 static（多 job 线程会互相覆盖）。
			const float nb0 = sampleOfficial(cxPlot - 128.0f, cyPlot);
			const float nb1 = sampleOfficial(cxPlot + 128.0f, cyPlot);
			const float nb2 = sampleOfficial(cxPlot, cyPlot - 96.0f);
			const float nb3 = sampleOfficial(cxPlot, cyPlot + 96.0f);
			const float nb4 = sampleOfficial(cxPlot - 64.0f, cyPlot - 48.0f);
			const float nb5 = sampleOfficial(cxPlot + 64.0f, cyPlot + 48.0f);
			g_api->Log("[TerrainRebake] Refine sampler: center=%.3f r20=%.3f r40=%.3f | "
				"nb=(%.2f,%.2f,%.2f,%.2f,%.2f,%.2f)",
				static_cast<double>(hc), static_cast<double>(h20), static_cast<double>(h40),
				static_cast<double>(nb0), static_cast<double>(nb1),
				static_cast<double>(nb2), static_cast<double>(nb3),
				static_cast<double>(nb4), static_cast<double>(nb5));
		}

	}
	// 【高度来源：artdef 的 High*Height】
	// TerrainStyle+48 是 5 个气候类型的丘陵高度（terrain_style.txt 实测）：
	//   [0] Grass 3.75  [1] Plains 3.0  [2] Desert 3.75  [3] Tundra 3.75  [4] Snow 1.5
	// 之前用「2048² 元素图 + E + HS*u8 + BH」是错的：那张图的语义是「当前地图高度场」，
	// 不是「丘陵模板」。采到平地低值（u8≈13）就会算出 -1.8 米，形成凹陷。
	// 实测丘陵剖面常数（见 sampleH 回退分支的注释）
	constexpr float kHillsFallR = 19.0f;   // 网格单位（≈16 世界单位）
	constexpr float kHillsFallH = 2.40f;   // 米
	// 【已长着的丘就别再叠一层】官方高度场若本就把这一格抬起来了（中心比 r=40 高 1.2 m 以上），
	// 说明引擎自己已经给了丘；再叠回退鼓包会变成 2 倍高度（2026-12-05 实测 8.38 → 10.78）。
	const bool alreadyHill =
		(sampleOfficial(cxPlot, cyPlot) - sampleOfficial(cxPlot + 40.0f, cyPlot)) > 1.2f;
	float highH = 0.0f;
	if (styleBase && IsReadableRange(const_cast<char*>(styleBase), 2200)) {
		int ci = 0;                            // 默认 Grass
		if (terrainType == 4) ci = 1;          // PLAINS
		else if (terrainType == 7) ci = 2;     // DESERT
		else if (terrainType == 10) ci = 3;    // TUNDRA
		else if (terrainType == 13) ci = 4;    // SNOW
		highH = *reinterpret_cast<const float*>(styleBase + 48 + 4 * ci);
		if (highH < 0.0f || highH > 32.0f) highH = 0.0f;
	}
	if (g_api && (kVerboseLog && g_api->IsDebugLogEnabled())) {
		g_api->Log("[TerrainRebake] Refine high: tType=%d highH=%.3f", terrainType,
			static_cast<double>(highH));
	}
	// 原几何高度（重心插值）；找不到返回 NaN。密网格与法线差分共用。
	auto baseH = [&](float px, float py) -> float {
		for (unsigned t = 0; t < d0.tris; ++t) {
			const unsigned ia = idx[t * 3 + 0], ib2 = idx[t * 3 + 1], ic = idx[t * 3 + 2];
			if (ia >= d0.verts || ib2 >= d0.verts || ic >= d0.verts) continue;
			const char* const pa = vbuf + static_cast<size_t>(ia) * 8u;
			const char* const pb = vbuf + static_cast<size_t>(ib2) * 8u;
			const char* const pc = vbuf + static_cast<size_t>(ic) * 8u;
			const float ax = static_cast<float>(*reinterpret_cast<const short*>(pa + 0));
			const float ay = static_cast<float>(*reinterpret_cast<const short*>(pa + 2));
			const float bx = static_cast<float>(*reinterpret_cast<const short*>(pb + 0));
			const float by = static_cast<float>(*reinterpret_cast<const short*>(pb + 2));
			const float cx = static_cast<float>(*reinterpret_cast<const short*>(pc + 0));
			const float cy = static_cast<float>(*reinterpret_cast<const short*>(pc + 2));
			const float den = (by - cy) * (ax - cx) + (cx - bx) * (ay - cy);
			if (den > -1e-6f && den < 1e-6f) continue;
			const float l1 = ((by - cy) * (px - cx) + (cx - bx) * (py - cy)) / den;
			if (l1 < -1e-4f || l1 > 1.0001f) continue;
			const float l2 = ((cy - ay) * (px - cx) + (ax - cx) * (py - cy)) / den;
			if (l2 < -1e-4f || l2 > 1.0001f) continue;
			const float l3 = 1.0f - l1 - l2;
			if (l3 < -1e-4f || l3 > 1.0001f) continue;
			const float ha = HalfToFloat(*reinterpret_cast<const unsigned short*>(pa + 4));
			const float hb = HalfToFloat(*reinterpret_cast<const unsigned short*>(pb + 4));
			const float hc = HalfToFloat(*reinterpret_cast<const unsigned short*>(pc + 4));
			return l1 * ha + l2 * hb + l3 * hc;
		}
		return std::nanf("");   // 原几何未覆盖标记（调用方用 h0==h0 判 NaN）
	};
	// 官方口径：H = (1−W)·h0 + W·target，W = HillsSmoothstep(pivot, wmul·w_own)，
	// w_own = 4 tap 中指向编辑 hex 的那个权重（孤立丘 hex 的唯一贡献源）。
	// 捕获缺失时回退 artdef High*Height 余弦近似（兼容性兜底，行为同旧版）。
	auto sampleH = [&](float px, float py, float h0) -> float {
		if (kHillsShapeHeight && hillType) {
			if (g_hillsMatrixValid <= 0) return h0;   // 读档/未取证：没有世界↔hex 矩阵，不动几何
			const float wx = cellX0 + px;
			const float wy = cellY0 + (px + 2.0f * py) * 0.57735026f;
			const float wOwn = ownWeightAt(wx, wy);
			const float W = HillsSmoothstep(hillType->pivot, hillType->wmul * wOwn);
			if (W <= 0.0f) return h0;
			return (1.0f - W) * h0 + W * hillsTarget(wx, wy);
		}
		const float dx = px - cxPlot, dy = py - cyPlot;
		const float de = std::sqrt(dx * dx + dy * dy);
		if (de >= kHillsFallR || alreadyHill) return h0;
		// 【实测剖面】2026-12-05 从整张高度场量得（198 个丘状局部极大做径向平均）：
		//   r=0 → +2.37 m、r=4 → +1.45、r=8 → +0.69、r=12 → +0.25、r=16 → 0
		// 拟合 rise = A·(1−r/R)²，A=2.4、R=16 世界单位（插件网格单位 ≈ 世界×1.155 ⇒ R≈19）。
		// 旧写法：artdef 的 HighHeight(=3.75) 配余弦、半径 40（网格单位）—— 比实测宽一倍、高一半，
		// 这正是「鼓包偏平偏大」的原因。
		const float uu = 1.0f - de / kHillsFallR;
		return h0 + kHillsFallH * uu * uu;
	};
	if (g_api && (kVerboseLog && g_api->IsDebugLogEnabled()) && hillType) {
		g_api->Log("[TerrainRebake] Refine hills: scale=%.3f wmul=%.3f pivot=%.3f hs=%.1f/255 bh=%.4f %ux%u "
			"editHex=(%d,%d) ok=%d basis=%d",
			static_cast<double>(hillType->scale), static_cast<double>(hillType->wmul),
			static_cast<double>(hillType->pivot), static_cast<double>(hillType->et.hs * 255.0f),
			static_cast<double>(hillType->et.bh), hillType->et.W, hillType->et.H,
			editQ, editR, editHexOk ? 1 : 0, (g_hillsMatrixValid > 0) ? 1 : 0);
		auto guarded = [&](float x, float y) -> float {
			const float b = baseH(x, y);
			return sampleH(x, y, b == b ? b : sampleOfficial(x, y));
		};
		const float c0 = guarded(cxPlot, cyPlot);
		const float c20 = guarded(cxPlot + 20.0f, cyPlot);
		const float c40 = guarded(cxPlot + 40.0f, cyPlot);
		g_api->Log("[TerrainRebake] Refine hills profile: c=%.3f r20=%.3f r40=%.3f",
			static_cast<double>(c0), static_cast<double>(c20), static_cast<double>(c40));
		// 【映射对账】6 邻居 hex 心：官方采样器读数 vs 本公式预测。
		// 邻居偏移按 hex 半径（64 列宽 / 55.4249 行高）给，不再用 128/96 那种“两格”距离。
		const float nbOx[6] = { -64.0f, 64.0f, 0.0f, 0.0f, -32.0f, 32.0f };
		const float nbOy[6] = { 0.0f, 0.0f, -48.0f, 48.0f, -24.0f, 24.0f };
		for (int k = 0; k < 6; ++k) {
			const float px = cxPlot + nbOx[k], py = cyPlot + nbOy[k];
			const float off = sampleOfficial(px, py);
			const float wx = cellX0 + px;
			const float wy = cellY0 + (px + 2.0f * py) * 0.57735026f;
			const float tgt = hillsTarget(wx, wy);
			float fq = 0.0f, fr = 0.0f;
			int nq = -999, nr = -999;
			if (WorldToHexCube(wx, wy, &fq, &fr)) {
				float cubeU[3] = { fq, fr, -fq - fr };
				float hij[2] = { 0.0f, 0.0f };
				if (g_hexRoundScaled) g_hexRoundScaled(cubeU, hij);
				nq = static_cast<int>(hij[0]);
				nr = static_cast<int>(hij[1]);
			}
			const float wOwn = ownWeightAt(wx, wy);
			const float W = HillsSmoothstep(hillType->pivot, hillType->wmul * wOwn);
			const float base = (off > -1e8f) ? off : baseH(px, py);
			const float mine = (1.0f - W) * base + W * tgt;
			g_api->Log("[TerrainRebake] Refine hills nb[%d]: hex=(%d,%d) official=%.2f mine=%.2f target=%.2f W=%.2f u8mine=%.0f u8off=%.0f%s",
				k, nq, nr, static_cast<double>(off), static_cast<double>(mine),
				static_cast<double>(tgt), static_cast<double>(W),
				static_cast<double>((tgt - hillType->et.bh) / hillType->et.hs),
				static_cast<double>((off - hillType->et.bh) / hillType->et.hs),
				(off > 2.0f) ? " LAND" : " water");
			// 【口径候选】同一个世界点，四种「插件坐标 → 引擎世界坐标」换算各给一个 u8，
			// 与官方反算 u8（u8off）对上哪个就是哪个：
			//   A=(wx, wy)  B=(wx, wy·√3/2)  C=(wx, wy-wx/2)  D=(wx, wy·√3/2-wx/2)
			{
				const float yScale = 0.8660254f;   // 48 / 55.4249
				const float hs = hillType->et.hs, bh = hillType->et.bh;
				const float u8A = (HillsTargetRaw(hillType, wx, wy) - bh) / hs;
				const float u8B = (HillsTargetRaw(hillType, wx, wy * yScale) - bh) / hs;
				const float u8C = (HillsTargetRaw(hillType, wx, wy - wx * 0.5f) - bh) / hs;
				const float u8D = (HillsTargetRaw(hillType, wx, wy * yScale - wx * 0.5f) - bh) / hs;
				g_api->Log("[TerrainRebake] Refine u8cand[%d]: official=%.0f A=%.0f B=%.0f C=%.0f D=%.0f",
					k, static_cast<double>((off - bh) / hs), static_cast<double>(u8A),
					static_cast<double>(u8B), static_cast<double>(u8C), static_cast<double>(u8D));
			}
		}
		// 编辑格自身（这一格才是真丘）：官方高度反算 u8 与四个候选并排，一次就能定口径。
		{
			const float wx = cellX0 + cxPlot;
			const float wy = cellY0 + (cxPlot + 2.0f * cyPlot) * 0.57735026f;
			const float yScale = 0.8660254f;
			const float hs = hillType->et.hs, bh = hillType->et.bh;
			const float ho = sampleOfficial(cxPlot, cyPlot);
			g_api->Log("[TerrainRebake] Refine u8center: official=%.0f (h=%.3f) A=%.0f B=%.0f C=%.0f D=%.0f",
				static_cast<double>((ho - bh) / hs), static_cast<double>(ho),
				static_cast<double>((HillsTargetRaw(hillType, wx, wy) - bh) / hs),
				static_cast<double>((HillsTargetRaw(hillType, wx, wy * yScale) - bh) / hs),
				static_cast<double>((HillsTargetRaw(hillType, wx, wy - wx * 0.5f) - bh) / hs),
				static_cast<double>((HillsTargetRaw(hillType, wx, wy * yScale - wx * 0.5f) - bh) / hs));
		}
	}
	// 【法线】h = h0 + highH*t(de)，t(de) = 0.5*(1+cos(π·de/kR))
	//   dt/dde = -0.5*sin(π·de/kR)*(π/kR)
	//   梯度 = highH * dt/dde * (dx/de, dy/de)，法线 = normalize(-gx, -gy, 1)
	// 编码（官方 fmt21）：+6/+7 = 128 + clamp(trunc(51·n), -128, 127)
	// 之前这里写死 0x80/0x80，等于告诉引擎「处处是水平面」，
	// 鼓包在光照上被完全抹平 —— 这就是「凸起来但看着不明显」的直接原因。
	auto computeNormal = [&](unsigned short v, float h0c) -> void {
		char* const p = vbuf + static_cast<size_t>(v) * 8u;
		const float lx = static_cast<float>(*reinterpret_cast<const short*>(p + 0));
		const float ly = static_cast<float>(*reinterpret_cast<const short*>(p + 2));
		float nx = 0.0f, ny = 0.0f;
		if (kHillsShapeNormal && hillType) {
			// 新高度场中心差分（§8.6）：与相邻未改几何的法线连续
			const float eps = 1.0f;
			auto Hat = [&](float x, float y) -> float {
				const float b = baseH(x, y);
				return sampleH(x, y, b == b ? b : h0c);
			};
			const float gx = (Hat(lx + eps, ly) - Hat(lx - eps, ly)) / (2.0f * eps);
			const float gy = (Hat(lx, ly + eps) - Hat(lx, ly - eps)) / (2.0f * eps);
			const float inv = 1.0f / std::sqrt(gx * gx + gy * gy + 1.0f);
			nx = -gx * inv;
			ny = -gy * inv;
		} else {
			const float ndx = lx - cxPlot, ndy = ly - cyPlot;
			const float dd = std::sqrt(ndx * ndx + ndy * ndy);
			if (!alreadyHill && dd > 0.25f && dd < kHillsFallR) {
				const float uu = 1.0f - dd / kHillsFallR;
				const float dtdd = -2.0f * uu / kHillsFallR;
				const float gx = kHillsFallH * dtdd * (ndx / dd);
				const float gy = kHillsFallH * dtdd * (ndy / dd);
				const float inv = 1.0f / std::sqrt(gx * gx + gy * gy + 1.0f);
				nx = -gx * inv;
				ny = -gy * inv;
			}
		}
		int qx = static_cast<int>(51.0f * nx);
		int qy = static_cast<int>(51.0f * ny);
		if (qx > 127) qx = 127;
		if (qx < -128) qx = -128;
		if (qy > 127) qy = 127;
		if (qy < -128) qy = -128;
		p[6] = static_cast<char>(128 + qx);
		p[7] = static_cast<char>(128 + qy);
	};

	// 【几何中心用顶点包围盒】cxPlot/cyPlot 由世界坐标换算而来（g_plotWorldX/Y - cell 原点），
	// 那个换算在当前坐标系下偏了一截 —— 12-05 实测圆盘相对地块中心偏移约 (0,-23) 局部单位，
	// 鼓包整个压在格子左下角。这里改用「原网格顶点包围盒中心」，不依赖任何世界坐标换算。
	// 【只改目标 plot 所在的 cell】cxPlot/cyPlot 是用 g_plotWorldX/Y 减**当前 cell 的 bb 原点**得到的。
	// 当被调到的 cell 不包含这个 plot 时，减的是别的 cell 的原点 —— 整片几何会偏整整一格
	// （实测：编辑 278 却改到 (12,5)，偏 2 列 1 行，正好是一个 cell）。
	if (cxPlot < -24.0f || cxPlot > 152.0f || cyPlot < -88.0f || cyPlot > 152.0f) {
		if (g_api && (kVerboseLog && g_api->IsDebugLogEnabled()))
			g_api->Log("[TerrainRebake] Refine skip: 本 cell 不含目标 plot (cxPlot=%.1f cyPlot=%.1f)",
				static_cast<double>(cxPlot), static_cast<double>(cyPlot));
		return false;
	}
	// 【按文档公式算 plot 的局部中心】docs/analysis/TERRAIN_VB_LOCAL_FRAME.md §0：
	//   lx = 64·(plotX − 2·cellX) + 32·(plotY & 1)
	//   ly = 16 + 48·(plotY − 2·cellY − 2)
	// cell 坐标来自 cellCoord：cx = (int32)coord，cy = (int32)(coord >> 32)。
	// 这套公式是拿真实顶点快照逐点验证过的（plot 中心全部落在 8 整数格点，残差 < 0.02），
	// 比用世界坐标减 bb 原点可靠 —— 后者在"邻格被调到"时会整体偏一格。
	const int32_t cellX = static_cast<int32_t>(cellCoord);
	const int32_t cellY = static_cast<int32_t>(cellCoord >> 32);
	const float docLx = 64.0f * static_cast<float>(g_targetPlotX - 2 * cellX)
		+ 32.0f * static_cast<float>(g_targetPlotY & 1);
	const float docLy = 16.0f + 48.0f * static_cast<float>(g_targetPlotY - 2 * cellY - 2);
	const bool docOk = (docLx >= -16.0f && docLx <= 144.0f && docLy >= -80.0f && docLy <= 144.0f);
	// 【用引擎自己的 plot→cell 映射确认这就是目标 plot 所在的 cell】
	// 上一版用 64*(plotX−2*cellX) 直接算，实测 plot(14,6) 落在 (128,16)，但游戏判定那个位置属于 plot(13,5)
	// —— 说明该 plot 真正所属的 cell 不是当前这个。用 PlotToCellX/Y 先对齐 cell，再算中心。
	const int32_t wantCellX = PlotToCellX(g_targetPlotX);
	const int32_t wantCellY = PlotToCellY(g_targetPlotY);
	const bool cellMatch = (cellX == wantCellX && cellY == wantCellY);
	// 【用引擎自己的 SubCell 包围盒定位 plot】Terrain::Cell::BaseGeometryDesc 里
	// m_aSubCells[4] 各带一个**世界坐标**包围盒（IDA toolhost 结构体已确认，offset 0x18，每项 32B）。
	// 找到包含目标 plot 世界坐标的那个 SubCell，它的盒中心反变换回局部坐标就是 plot 中心 ——
	// 这比任何公式都可靠，因为数据是引擎自己算的。
	float cxSub = cxPlot, cySub = cyPlot;
	bool subOk = false;
	{
		const tcr::RenderingData* const rdd = static_cast<const tcr::RenderingData*>(rd);
		if (rdd && IsReadableRange(const_cast<void*>(rd), sizeof(tcr::RenderingData))) {
			const float bbMinX = rdd->m_aBaseGeometry[0].m_kGeoBound.m_v3Min.x;
			const float bbMinY = rdd->m_aBaseGeometry[0].m_kGeoBound.m_v3Min.y;
			for (int q = 0; q < 4; ++q) {
				const tcr::SubCell& sc = rdd->m_aBaseGeometry[0].m_aSubCells[q];
				const float mnx = sc.m_kGeoBound.m_v3Min.x, mxx = sc.m_kGeoBound.m_v3Max.x;
				const float mny = sc.m_kGeoBound.m_v3Min.y, mxy = sc.m_kGeoBound.m_v3Max.y;
				if (g_api && (kVerboseLog && g_api->IsDebugLogEnabled()))
					g_api->Log("[TerrainRebake] SubCell[%d] world=[%.1f..%.1f]x[%.1f..%.1f] plot=(%.1f,%.1f)",
						q, static_cast<double>(mnx), static_cast<double>(mxx),
						static_cast<double>(mny), static_cast<double>(mxy),
						static_cast<double>(g_plotWorldX), static_cast<double>(g_plotWorldY));
				if (g_plotWorldX >= mnx - 1.0f && g_plotWorldX <= mxx + 1.0f &&
					g_plotWorldY >= mny - 1.0f && g_plotWorldY <= mxy + 1.0f) {
					const float wcx = 0.5f * (mnx + mxx);
					const float wcy = 0.5f * (mny + mxy);
					cxSub = wcx - bbMinX;
					cySub = (wcy - bbMinY) * 0.8660254f - 48.0f;
					subOk = true;
					break;
				}
			}
		}
	}
	if (subOk) { cxPlot = cxSub; cyPlot = cySub; }
	if (!cellMatch) {
		if (g_api && (kVerboseLog && g_api->IsDebugLogEnabled()))
			g_api->Log("[TerrainRebake] Refine note: cell=(%d,%d) plot=(%d,%d) PlotToCell=(%d,%d)（口径不同，不再拦截）",
				cellX, cellY, g_targetPlotX, g_targetPlotY, wantCellX, wantCellY);
	}

	// 调试开关（位置对死之前保持 true：整片圆盘压到 -500 变成"洞"，边界一眼可见）
	constexpr bool kDebugDiscFlat = false;
	constexpr float kDebugDiscH = -500.0f;

	// 【中心只用引擎数据】SubCell 的世界包围盒命中的那个象限，其盒中心反算回局部坐标。
	// 之前试过世界坐标换算 / 文档公式 / 顶点包围盒 / 中位数 / 朝上顶点，全部会偏
	// （见 2026-12-05 的几轮实测），所以这里只认引擎自己算出来的盒，命中不了就不动这个 cell。
	// 【中心 = plot 中心，用引擎公式反算（已验证）】
	// 引擎：hexVec=(q, plotY, -q-plotY)，world = M(WorldInfo+16)·hexVec；
	// 文档实测化简后 world=(64q+32r+ox, 55.43r+oy)，q=plotX-(plotY>>1)。
	// 反过来：局部 x = worldX - cellBB.min.x；局部 y = (worldY - cellBB.min.y)*(√3/2) - 48。
	// 注意：SubCell 的盒中心是"四象限 bbox 中心"，偏 46 世界单位，不能当 plot 中心。
	const tcr::RenderingData* const rdd2 = static_cast<const tcr::RenderingData*>(rd);
	// 【quad 世界包围盒】.so 0x16e8a50 BuildCellPlotLists 逐字：
	//   b = (float*)&rd[4*q]      字节偏移 32*q；qMinX=b[17] qMinY=b[18] qMaxX=b[20] qMaxY=b[21]
	//   plot 世界坐标落在 [qMin..qMax] ± 10% 容差内 → 归属该 quad
	// 之前读的是 rd+68 的 m_aBaseGeometry[0].m_kGeoBound（几何块 bbox，四格相同）
	// → plotLocal 恒为 128，patch 永远放错位置，采样率只有 15%。
	const char* const rdBytes = static_cast<const char*>(rd);
	float bbMinX = 0.0f, bbMinY = 0.0f, bbMaxX = 0.0f, bbMaxY = 0.0f;
	float allMinX = 1e30f, allMinY = 1e30f;
	int hitQuad = -1;
	const float unitTolX = 6.4f, unitTolY = 7.3901f;   // 单位六边形 bbox 的 10%（73.9008 的 10%）
	for (int q = 0; q < 4; ++q) {
		if (!IsReadableRange(const_cast<char*>(rdBytes) + 32 * q, 96)) continue;
		const float* const b = reinterpret_cast<const float*>(rdBytes + 32 * q);
		const float qMinX = b[17], qMinY = b[18], qMaxX = b[20], qMaxY = b[21];
		if (!(qMaxX > qMinX) || !(qMaxY > qMinY)) continue;
		if (qMinX < allMinX) allMinX = qMinX;
		if (qMinY < allMinY) allMinY = qMinY;
		if (hitQuad < 0 &&
			g_plotWorldX >= qMinX - unitTolX && g_plotWorldX <= qMaxX + unitTolX &&
			g_plotWorldY >= qMinY - unitTolY && g_plotWorldY <= qMaxY + unitTolY) {
			bbMinX = qMinX; bbMinY = qMinY; bbMaxX = qMaxX; bbMaxY = qMaxY;
			hitQuad = q;
		}
	}
	if (hitQuad < 0) {
		if (g_api && (kVerboseLog && g_api->IsDebugLogEnabled()))
			g_api->Log("[TerrainRebake] Refine skip: 4 个 quad 都不含 plot(%.1f,%.1f)",
				static_cast<double>(g_plotWorldX), static_cast<double>(g_plotWorldY));
		return false;
	}
	// 【局部中心 = plot 的真实位置】不用 quad 中心（实测它和 plot 中心差半格）：
	// plot 世界坐标 → 局部：x = wx − cellMinX；y = (wy − cellMinY)·(√3/2) − 48
	float cxGeo = g_plotWorldX - allMinX;
	float cyGeo = (g_plotWorldY - allMinY) * 0.8660254f - 48.0f;

	if (g_api && (kVerboseLog && g_api->IsDebugLogEnabled()))
		g_api->Log("[TerrainRebake] QuadHit: q=%d world=[%.1f..%.1f]x[%.1f..%.1f] cellMin=(%.1f,%.1f) -> local=(%.1f,%.1f)",
			hitQuad, static_cast<double>(bbMinX), static_cast<double>(bbMaxX),
			static_cast<double>(bbMinY), static_cast<double>(bbMaxY),
			static_cast<double>(allMinX), static_cast<double>(allMinY),
			static_cast<double>(cxGeo), static_cast<double>(cyGeo));
	cxPlot = cxGeo;
	cyPlot = cyGeo;
	if (g_api && (kVerboseLog && g_api->IsDebugLogEnabled())) {
		// 【诊断】odd-r 布局：一个 cell = 2×2 个 plot，plot 中心必落在 cell 边界上，
		// 因此一个 plot 的几何会被最多 4 个 cell 瓜分。这里把「本 cell 相对 plot 的位置」
		// 和「plot 中心落在哪些 cell 的哪条边」打出来，供决定重建策略。
		//   world_x = 64·plotX + 32·(plotY&1) + ox
		//   world_y = 32·√3·plotY + oy
		const int32_t px0 = static_cast<int32_t>(std::floor((g_plotWorldX + 1407.99f) / 64.0f));
		const int32_t py0 = static_cast<int32_t>(std::floor((g_plotWorldY + 720.56f) / 55.4256f));
		const int32_t cellFromPlotX = px0 >> 1;
		const int32_t cellFromPlotY = py0 >> 1;
		g_api->Log("[TerrainRebake] PlotCell: plot=(%d,%d) 由其推得 cell=(%d,%d) | 本 cell=(%d,%d) | "
			"plotLocal=(%.1f,%.1f) 边界判定: x%s y%s",
			px0, py0, cellFromPlotX, cellFromPlotY, cellX, cellY,
			static_cast<double>(cxGeo), static_cast<double>(cyGeo),
			(cxGeo <= 1.0f) ? "左边" : ((cxGeo >= 127.0f) ? "右边" : "内部"),
			(cyGeo <= -63.0f) ? "下边" : ((cyGeo >= 127.0f) ? "上边" : "内部"));
	}
	if (g_api && (kVerboseLog && g_api->IsDebugLogEnabled()))
		g_api->Log("[TerrainRebake] Refine center: subcell=(%.1f,%.1f) d0.verts=%u subOk=%d",
			static_cast<double>(cxGeo), static_cast<double>(cyGeo), d0.verts, subOk ? 1 : 0);
	unsigned dropped = 0;
	// 【绕序】原网格的三角形是引擎自己的，绕序一定对；我们自己铺的格子必须跟它一致，
	// 否则整片背面朝上被剔除 —— 从外面看就是个洞，透出天空和下面的水面（用户截图正是如此）。
	// 这里从原 IB 里量一个非退化三角形的符号，照它的绕序输出。
	int srcWinding = 0;
	for (unsigned t = 0; t < d0.tris && srcWinding == 0; ++t) {
		const unsigned ia = idx[t * 3 + 0], ib2 = idx[t * 3 + 1], ic = idx[t * 3 + 2];
		if (ia >= d0.verts || ib2 >= d0.verts || ic >= d0.verts) continue;
		const char* const pa = vbuf + static_cast<size_t>(ia) * 8u;
		const char* const pb = vbuf + static_cast<size_t>(ib2) * 8u;
		const char* const pc = vbuf + static_cast<size_t>(ic) * 8u;
		const float ax = static_cast<float>(*reinterpret_cast<const short*>(pa + 0));
		const float ay = static_cast<float>(*reinterpret_cast<const short*>(pa + 2));
		const float bx = static_cast<float>(*reinterpret_cast<const short*>(pb + 0));
		const float by = static_cast<float>(*reinterpret_cast<const short*>(pb + 2));
		const float cx = static_cast<float>(*reinterpret_cast<const short*>(pc + 0));
		const float cy = static_cast<float>(*reinterpret_cast<const short*>(pc + 2));
		const float area = (bx - ax) * (cy - ay) - (by - ay) * (cx - ax);
		if (area > 1e-3f) srcWinding = 1;
		else if (area < -1e-3f) srcWinding = -1;
	}
	// 【不复制原三角形】我们替换了 desc[0] 的 hVB/hIB，旧网格不再被引用，自然消失。
	// 所以这里不需要「复制 + 丢弃」：整格几何完全由下面的密网格重建，
	// plot 外的高度由 baseH 从原几何逐点采样，与原面一致。
	// 这样做把「删了没补」这一整类空洞从设计上消除，也省掉丢弃判定。
	{
		static constexpr bool kCopyOriginalTriangles = true;   // 必须复制：密网格只覆盖 plot 附近，其余几何靠原三角形
		if (kCopyOriginalTriangles) {
			for (unsigned t = 0; t < d0.tris; ++t) {
				const unsigned ia = idx[t * 3 + 0], ib2 = idx[t * 3 + 1], ic = idx[t * 3 + 2];
				if (ia >= d0.verts || ib2 >= d0.verts || ic >= d0.verts) continue;
				ibuf[nIdx++] = static_cast<unsigned short>(ia);
				ibuf[nIdx++] = static_cast<unsigned short>(ib2);
				ibuf[nIdx++] = static_cast<unsigned short>(ic);
			}
		}
	}

	{
		// 【整格重建】plot 中心落在这个 cell 的域角上（实测 local 为 (0,80)/(128,-48) 之类），
		// 所以网格必须覆盖整个 cell 域（x 0..128、y -64..128），而不是 plot 附近一小块。
		// 旧网格不再被引用（desc[0] 的 hVB/hIB 已换成我们自己的），因此不需要复制/丢弃原三角形。
		constexpr int kSpan = 56;    // 只覆盖 plot 附近（六边形外接圆约 37）
		constexpr int kStepG = 2;
		constexpr int kN = (2 * kSpan) / kStepG + 1;
		static short gmap[kN * kN];
		for (int ii = 0; ii < kN * kN; ++ii) gmap[ii] = -1;
		const float rOut2 = 30.0f * 30.0f;
		// 【两趟】先在格点上采样高度，缺的用邻居插值补齐，再建顶点。
		// 单趟直接 continue 的话，缺一片就是一片空洞（透出天空/水面）；
		// 而 sampleOfficial 在这个局部坐标系里会返回 0，等于把整片挖成水位坑 —— 都不能用。
		static float hbuf[kN * kN];
		static unsigned char okbuf[kN * kN];   // 0=盘外 1=采样成功 2=插值补齐
		for (int ii = 0; ii < kN * kN; ++ii) okbuf[ii] = 0;
		for (int gi = 0; gi < kN; ++gi) {
			for (int gj = 0; gj < kN; ++gj) {
				const float px = cxPlot - static_cast<float>(kSpan) + static_cast<float>(gi * kStepG);
				// 裁到本 cell 的域内：框外没有原始几何，补出来的是假的
				const float py = cyPlot - static_cast<float>(kSpan) + static_cast<float>(gj * kStepG);
				const float ddx = px - cxPlot, ddy = py - cyPlot;
				// 平行四边形域（子代理实测：矩形域被否证，par 域 4/4 全对）
				{ const float du = px, dv = px + 2.0f * py; if (du < 0.0f || du > 128.0f || dv < 0.0f || dv > 264.0f) continue; }
				// 【采样】这一行之前被误删，导致 采样成功恒为 0、整条链路拿不到任何顶点。
				const float h0s = baseH(px, py);
				if (h0s == h0s) { hbuf[gi * kN + gj] = h0s; okbuf[gi * kN + gj] = 1; }
				(void)ddx; (void)ddy;
			}
		}
		for (int it = 0; it < 4; ++it) {
			bool changed = false;
			for (int gi = 0; gi < kN; ++gi) {
				for (int gj = 0; gj < kN; ++gj) {
					const int k0 = gi * kN + gj;
					if (okbuf[k0] != 0) continue;
					float s = 0.0f; int m = 0;
					for (int dj = -1; dj <= 1; ++dj)
						for (int di = -1; di <= 1; ++di) {
							const int g2 = gi + di, h2 = gj + dj;
							if (g2 < 0 || g2 >= kN || h2 < 0 || h2 >= kN) continue;
							if (okbuf[g2 * kN + h2] == 0) continue;
							s += hbuf[g2 * kN + h2]; ++m;
						}
					if (m > 0) { hbuf[k0] = s / static_cast<float>(m); okbuf[k0] = 2; changed = true; }
				}
			}
			if (!changed) break;
		}
		{
			int n1 = 0, n2 = 0;
			for (int ii = 0; ii < kN * kN; ++ii) { if (okbuf[ii] == 1) ++n1; else if (okbuf[ii] == 2) ++n2; }
			if (g_api && (kVerboseLog && g_api->IsDebugLogEnabled()))
				g_api->Log("[TerrainRebake] Refine fill: 采样成功=%d 插值补齐=%d (格点总数=%d)", n1, n2, kN * kN);
		}
		float etMin = 1e9f, etMax = -1e9f, etSum = 0.0f; long etN = 0;
		int bestV = -1; float bestD2 = 1e30f;   // 挂载验证用：离 plot 中心最近的顶点
		float WMax = 0.0f;
		for (int gi = 0; gi < kN; ++gi) {
			for (int gj = 0; gj < kN; ++gj) {
				const int k0 = gi * kN + gj;
				if (okbuf[k0] == 0) continue;
				if (nv >= 65536) break;
				const float px = cxPlot - static_cast<float>(kSpan) + static_cast<float>(gi * kStepG);
				const float py = cyPlot - static_cast<float>(kSpan) + static_cast<float>(gj * kStepG);
				const float h0 = hbuf[k0];
				// 调试：只在圆心附近半径 12 内抬高，做一个小圆饼标记中心，便于量偏移
				const bool inMark = kDebugDiscFlat;   // 整片圆盘都下压
				// 【官方口径（.so TerrainElementPass::Build 0x2097268 逐字）】
				//   packed_new = (1/A)(B + (1-w)(A·packed_old − B) + w(E + hs·u8 + bh))
				// 化简回高度：h = (1−w)·h_old + w·(E + hs·u8 + bh)
				// E 就是元素基高（pass+176 实测 3.5），之前一直漏了它：
				//   漏 E 时 (1−w)h0+w·et 只有 3.9 m（低于地面 6）→ 凹坑；
				//   写成 h0+w·et 又变成 9.9 m → 一大块凸起。加回 E 才是 7.4 m。
				// 【官方权重（.so TerrainElementPass::Build 0x2097268）】
				//   v66 = 四个 tap 里"本元素所属 hex"的权重之和
				//   w   = smoothstep(clamp((v66 − 0.2)/0.2, 0, 1))
				// 也就是：hex 中心 v66≈1 → w=1；靠近六边形边界 v66↓ → w 平滑降到 0。
				// 形状因此由六边形本身决定（边界天然收零），而不是我之前的圆形半径衰减。
				float wRaw = ownWeightAt(bbMinX + px, bbMinY + (py + 48.0f) * 1.1547005f);
				float W = (wRaw - 0.2f) * 5.0f;
				if (W < 0.0f) W = 0.0f;
				if (W > 1.0f) W = 1.0f;
				W = W * W * (3.0f - 2.0f * W);        // smoothstep
				if (W > WMax) WMax = W;
				const float wxE = bbMinX + px;
				const float wyE = bbMinY + (py + 48.0f) * 1.1547005f;
				const float et = hillsTarget(wxE, wyE) + g_hillsElemBase;
				if (et < etMin) etMin = et;
				if (et > etMax) etMax = et;
				etSum += et; ++etN;
				// +0.02：新面略微抬高，盖在原三角形之上。这样即使不丢弃任何原三角形，
				// 补丁也能显示出来，且绝不会出现「删了没补」的洞（之前那块多边形空白就是它）。
								// 【诊断】只抬 plot 一格：以 plot 中心为圆心、半径 37 的六边形近似，峰值 +3m。
				const float rp = std::sqrt((px - cxPlot) * (px - cxPlot) + (py - cyPlot) * (py - cyPlot));
				const float bump = (rp >= 37.0f) ? 0.0f : (3.0f * (37.0f - rp) / 37.0f);
				const float hh = inMark ? kDebugDiscH : (h0 + bump);
				char* const p = vbuf + static_cast<size_t>(nv) * 8u;
				*reinterpret_cast<short*>(p + 0) = static_cast<short>(px);
				*reinterpret_cast<short*>(p + 2) = static_cast<short>(py);
				*reinterpret_cast<unsigned short*>(p + 4) = FloatToHalf(hh);
				computeNormal(static_cast<unsigned short>(nv), h0);
				gmap[k0] = static_cast<short>(nv);
				// 【挂载验证】找出离 plot 中心最近的那个顶点，稍后把它抬 20 米。
				// 若画面出现一根柱子 ⇒ desc[0] 挂载确实是渲染来源；
				// 若画面毫无变化 ⇒ 挂载不通，几何层的一切工作都无效，先解决渲染来源。
				{
					const float ddxE = px - cxPlot, ddyE = py - cyPlot;
					const float dd2 = ddxE * ddxE + ddyE * ddyE;
					if (dd2 < bestD2) { bestD2 = dd2; bestV = static_cast<int>(nv); }
				}
				++nv;
			}
		}
		if (g_api && (kVerboseLog && g_api->IsDebugLogEnabled()) && etN > 0)
			g_api->Log("[TerrainRebake] Refine ET: n=%ld min=%.2f max=%.2f mean=%.2f span=%.2f Wmax=%.2f",
				etN, static_cast<double>(etMin), static_cast<double>(etMax),
				static_cast<double>(etSum / static_cast<float>(etN)), static_cast<double>(etMax - etMin),
				static_cast<double>(WMax));
		// 【挂载验证】把最近的那个顶点抬高 20 米（明显到不可能看不见）。
		if (bestV >= 0 && bestV < static_cast<int>(nv)) {
			char* const pv = vbuf + static_cast<size_t>(bestV) * 8u;
			const float hOld = HalfToFloat(*reinterpret_cast<const unsigned short*>(pv + 4));
			*reinterpret_cast<unsigned short*>(pv + 4) = FloatToHalf(hOld + 20.0f);
			if (g_api && (kVerboseLog && g_api->IsDebugLogEnabled()))
				g_api->Log("[TerrainRebake] SpikeTest: 顶点#%d (%.1f,%.1f) 高 %.2f -> %.2f | nv=%u tris=%u",
					bestV, static_cast<double>(cxPlot), static_cast<double>(cyPlot),
					static_cast<double>(hOld), static_cast<double>(hOld + 20.0f), nv, nIdx / 3);
		} else if (g_api && (kVerboseLog && g_api->IsDebugLogEnabled())) {
			g_api->Log("[TerrainRebake] SpikeTest: 没有可用顶点 (nv=%u) —— 格点一个都没产出", nv);
		}
		for (int gi = 0; gi + 1 < kN; ++gi) {
			for (int gj = 0; gj + 1 < kN; ++gj) {
				const short a = gmap[gi * kN + gj];
				const short b = gmap[(gi + 1) * kN + gj];
				const short c = gmap[(gi + 1) * kN + (gj + 1)];
				const short d2 = gmap[gi * kN + (gj + 1)];
				if (a < 0 || b < 0 || c < 0 || d2 < 0) continue;
				if (nIdx + 6 > 65536 * 3) break;
				// 跟随原网格绕序（srcWinding==0 时按 +x→+y 的逆时针输出，即旧行为）
				if (srcWinding >= 0) {
					ibuf[nIdx++] = static_cast<unsigned short>(a);
					ibuf[nIdx++] = static_cast<unsigned short>(b);
					ibuf[nIdx++] = static_cast<unsigned short>(c);
					ibuf[nIdx++] = static_cast<unsigned short>(a);
					ibuf[nIdx++] = static_cast<unsigned short>(c);
					ibuf[nIdx++] = static_cast<unsigned short>(d2);
				} else {
					ibuf[nIdx++] = static_cast<unsigned short>(a);
					ibuf[nIdx++] = static_cast<unsigned short>(c);
					ibuf[nIdx++] = static_cast<unsigned short>(b);
					ibuf[nIdx++] = static_cast<unsigned short>(a);
					ibuf[nIdx++] = static_cast<unsigned short>(d2);
					ibuf[nIdx++] = static_cast<unsigned short>(c);
				}
			}
		}
	}
	subdivCount = dropped;
	if (nv < 256 || nIdx < 768) return false;

	const unsigned useFmt = 21u;
	// 【关键改动】把顶点数据**在创建时直接传进去**，不再用 LockDynamicVB + memcpy。
	// 原因：pData=nullptr 建出来的缓冲是 DEFAULT usage，LockDynamicVB 返回的映射
	// 可能只是临时写入、从不提交到 GPU —— 句柄挂上了但缓冲是空的，画面毫无变化
	// （SpikeTest 把顶点抬高 20 米都看不见，正是这个症状）。
	// 能看到画面的 ApplyCellHeightEdit 走的是引擎自己的 LockAndFillStaticVB（会真上传），
	// 这里改用「创建即上传」这一等价手段。
	const unsigned short hVB = g_origCreateVB(2u, useFmt, nv, vbuf, 0u, 0u, "TerrainRefine_VB");
	if (!hVB) return false;
	if (g_addRefVB) g_addRefVB(hVB);
	if (g_api && (kVerboseLog && g_api->IsDebugLogEnabled())) {
		const VBInfo vi = ReadVBInfo(hVB);
		g_api->Log("[TerrainRebake] Refine VB: h=%u byteWidth=%u usage=%u resource=%p (期望 %u 字节)",
			static_cast<unsigned>(hVB), vi.byteWidth, vi.usage, vi.resource,
			static_cast<unsigned>(nv * 8u));
	}

	const unsigned short hIB = g_origCreateIB(0u, 0u, nIdx, ibuf, 0u, 0u, "TerrainRefine_IB");
	if (!hIB) return false;

	g_denseVB = hVB;
	g_denseIB = hIB;
	g_denseTris = nIdx / 3;

	char* const r = static_cast<char*>(rd);
	if (g_denseDesc0Active && g_denseCoord != INT64_MIN && g_denseCoord != cellCoord && g_getCellRenderData) {
		void* const oldRd = g_getCellRenderData(cellManager, g_denseCoord);
		if (oldRd && IsReadableRange(oldRd, 944)) {
			std::memcpy(static_cast<char*>(oldRd) + 44, g_denseOrigDesc0, 176);
		}
		g_denseDesc0Active = false;
	}
	{
		const bool sameCell = g_denseDesc0Active && g_denseCoord == cellCoord;
		if (!sameCell) std::memcpy(g_denseOrigDesc0, r + 44, 176);
	}
	std::memcpy(g_denseNewDesc0, g_denseOrigDesc0, 176);
	float* const bb1 = reinterpret_cast<float*>(g_denseNewDesc0);
	const float* const bb0 = reinterpret_cast<const float*>(g_denseOrigDesc0);
	float wminx = 1e9f, wmaxx = -1e9f, wminy = 1e9f, wmaxy = -1e9f;
	for (unsigned v = 0; v < nv; ++v) {
		const char* const p = vbuf + static_cast<size_t>(v) * 8u;
		const float lx = static_cast<float>(*reinterpret_cast<const short*>(p + 0));
		const float ly = static_cast<float>(*reinterpret_cast<const short*>(p + 2));
		const float wx = bb0[0] + lx;
		const float wy = bb0[1] + (lx + 2.0f * ly) / 1.7320508f;
		if (wx < wminx) wminx = wx;
		if (wx > wmaxx) wmaxx = wx;
		if (wy < wminy) wminy = wy;
		if (wy > wmaxy) wmaxy = wy;
	}
	bb1[0] = wminx - 1.0f; bb1[1] = wminy - 1.0f; bb1[2] = bb0[2] - 40.0f;
	bb1[3] = wmaxx + 1.0f; bb1[4] = wmaxy + 1.0f; bb1[5] = bb0[5] + 40.0f;

	{
		tcr::BaseGeometryDesc* const nd = reinterpret_cast<tcr::BaseGeometryDesc*>(g_denseNewDesc0);
		const unsigned nTris = nIdx / 3;
		nd->m_nTris = nTris;
		nd->m_iBaseIndex = 0u;
		nd->m_hIB = hIB;
		nd->m_nVerts = nv;
		nd->m_iBaseVertex = 0u;
		nd->m_hVB = hVB;
		for (int q = 0; q < 4; ++q) {
			nd->m_aSubCells[q].m_nFirstTri = (nTris * static_cast<unsigned>(q)) / 4u;
			nd->m_aSubCells[q].m_nTriCount = ((nTris * static_cast<unsigned>(q + 1)) / 4u) - nd->m_aSubCells[q].m_nFirstTri;
			nd->m_aSubCells[q].m_kGeoBound.m_v3Min.x = bb1[0];
			nd->m_aSubCells[q].m_kGeoBound.m_v3Min.y = bb1[1];
			nd->m_aSubCells[q].m_kGeoBound.m_v3Min.z = bb1[2];
			nd->m_aSubCells[q].m_kGeoBound.m_v3Max.x = bb1[3];
			nd->m_aSubCells[q].m_kGeoBound.m_v3Max.y = bb1[4];
			nd->m_aSubCells[q].m_kGeoBound.m_v3Max.z = bb1[5];
		}
	}
	g_denseRd = rd;
	g_denseCoord = cellCoord;
	g_denseDesc0Active = true;
	std::memcpy(r + 44, g_denseNewDesc0, 176);
	reinterpret_cast<tcr::RenderingData*>(r)->m_aBaseGeometry[1].m_hVB = 0;
	g_desc1Rd = rd;
	// 【关键】换句柄只改了描述，烘焙期建立的 draw command 仍指向旧缓冲 —— 画面不会变。
	// 所以这里把该格标脏，让引擎重烘一次，draw command 才会用上我们的新 desc[0]。
	// cellManager = updateGrid + kOffUpdateGridToCellMgr，反推回 updateGrid。
	// 【只标一次】每格每次编辑只标脏一次。无条件标脏会形成
	// 「重建 → 标脏 → 引擎重烘 → 再重建」的循环，把游戏卡死（实测卡在加载画面、日志停止增长）。
	{
		static int64_t s_lastDirty = INT64_MIN;
		if (cellManager && cellCoord != s_lastDirty) {
			s_lastDirty = cellCoord;
			void* const ug = static_cast<char*>(cellManager) - kOffUpdateGridToCellMgr;
			MarkCellDirty(ug, static_cast<int32_t>(cellCoord), static_cast<int32_t>(cellCoord >> 32));
		}
	}
	// 记录本次挂的句柄，下次进来时对比它有没有被重烘覆盖掉。
	g_pendingCoord = cellCoord;
	g_pendingVB = hVB;
	if (g_api && (kVerboseLog && g_api->IsDebugLogEnabled())) {
		// 顺便检查上一次挂的句柄是否还活着（重烘可能把它改回引擎几何）。
		if (g_checkCoord != INT64_MIN && g_getCellRenderData) {
			void* const crd = g_getCellRenderData(cellManager, g_checkCoord);
			if (crd && IsReadableRange(crd, 944)) {
				const GeoDesc cd = ReadGeoDesc(static_cast<const char*>(crd), 0);
				g_api->Log("[TerrainRebake] desc0 survive check: cell=(%d,%d) 期望 hVB=%u 实际 hVB=%u %s",
					static_cast<int32_t>(g_checkCoord), static_cast<int32_t>(g_checkCoord >> 32),
					static_cast<unsigned>(g_checkVB), static_cast<unsigned>(cd.vb),
					(cd.vb == g_checkVB) ? "存活" : "被覆盖<<<");
			}
		}
		g_checkCoord = g_pendingCoord;
		g_checkVB = g_pendingVB;
	}
	if (g_api && (kVerboseLog && g_api->IsDebugLogEnabled())) {
		const unsigned short back =
			*reinterpret_cast<const unsigned short*>(static_cast<const char*>(rd) + 392);
		// 索引合法性 + 高度范围：这两项能直接区分「洞」和「数值错」
		unsigned badIdx = 0;
		for (unsigned ii = 0; ii < nIdx; ++ii) if (ibuf[ii] >= nv) ++badIdx;
		float hlo = 1e9f, hhi = -1e9f;
		for (unsigned v = d0.verts; v < nv; ++v) {
			const float hv = HalfToFloat(*reinterpret_cast<const unsigned short*>(vbuf + static_cast<size_t>(v) * 8u + 4));
			if (hv < hlo) hlo = hv;
			if (hv > hhi) hhi = hv;
		}
		g_api->Log("[TerrainRebake] Refine: desc[0] 已挂 hVB=%u hIB=%u tris=%u verts=%u "
			"细分=%u 新顶点=%u | 新顶点高=%.3f..%.3f badIdx=%u | rd+392=%u d0.vb=%u winding=%d",
			static_cast<unsigned>(hVB), static_cast<unsigned>(hIB), nIdx / 3, nv,
			subdivCount, nv - d0.verts, static_cast<double>(hlo), static_cast<double>(hhi),
			badIdx, static_cast<unsigned>(back), static_cast<unsigned>(d0.vb), srcWinding);
		g_api->Log("[TerrainRebake] Refine own: calls=%d hits=%d sum=%.3f (全 0 ⇒ 编辑 hex 认错，形状不会出现)", ownCalls, ownHits, static_cast<double>(ownSum));
	}
	if (outShift) *outShift = 0.0f;
	return true;
}

// 把某格标脏，让 TerrainBakeUpdate 重新烘焙它（重建 draw command）。
// 引擎消费的脏位是 bit0（不是 RebakeCache 置的 bit1），并把脏矩形拉到目标格上，
// 这样第一轮就轮到它，而不是排队到后面。
void MarkCellDirty(void* updateGrid, int32_t cellX, int32_t cellY) {
	if (!updateGrid) return;
	char* const mgr = static_cast<char*>(updateGrid) + kOffUpdateGridToCellMgr;
	if (!IsReadableRange(mgr, 0x40)) return;
	const uint32_t w = *reinterpret_cast<const uint32_t*>(mgr);
	const uint32_t h = *reinterpret_cast<const uint32_t*>(mgr + 4);
	if (w == 0 || h == 0 || w > 4096 || h > 4096) return;
	void* const base = *reinterpret_cast<void* const*>(mgr + kOffCellMgrStateData);
	if (!IsReadableRange(base, static_cast<size_t>(w) * h)) return;
	uint8_t* const states = static_cast<uint8_t*>(base);
	const uint32_t cx = static_cast<uint32_t>(cellX) % w;
	const uint32_t cy = static_cast<uint32_t>(cellY) % h;
	states[cx + w * cy] |= 1u;
	uint64_t* const rect = reinterpret_cast<uint64_t*>(
		static_cast<char*>(updateGrid) + kOffUpdateGridDirtyRect);
	if (IsReadableRange(rect, 8)) {
		*rect = static_cast<uint64_t>(cx) | (static_cast<uint64_t>(cy) << 32);
	}
	if (g_api && (kVerboseLog && g_api->IsDebugLogEnabled())) {
		g_api->Log("[TerrainRebake] dirty bit0 set cell(%u,%u) idx=%u state=%u rect=(%u,%u)",
			cx, cy, cx + w * cy, static_cast<unsigned>(states[cx + w * cy]), cx, cy);
	}
}

// 【调试·深坑】对单个 cell：把目标 plot 六边形内的顶点压到 -200 m，
// 自建一块 DEFAULT VB 换掉该 cell 的 desc[0]，再标脏让引擎重烘。
// 必须由相邻 4 个 cell 各改自己那份，才能拼出完整六边形
// （plot 中心正好落在 cell 角上，单格只占约 1/4）。
static volatile int32_t g_debugHillTerrain = 0;
static void DebugPitCell(void* rd, int64_t coord, void* cm, int32_t cx, int32_t cy) {
	if (!rd || !cm || !g_origCreateVB || !g_getCellRenderData) return;
	char* const r = static_cast<char*>(rd);
	const GeoDesc d0 = ReadGeoDesc(r, 0);
	const TerrainVBCapture* const vb = FindVBCapture(static_cast<unsigned short>(d0.vb));
	if (!vb || !vb->copy || vb->format != 21u || vb->stride < 8u || !d0.verts ||
		d0.baseVtx + d0.verts > vb->nVertices) {
		g_api->Log("[TerrainRebake] 深坑跳过 cell(%d,%d) vb=%u 快照=%d verts=%u",
			cx, cy, d0.vb, vb ? 1 : 0, d0.verts);
		return;
	}
	const unsigned stride = vb->stride;
	const float bbMinX = *reinterpret_cast<const float*>(r + 44);
	const float bbMinY = *reinterpret_cast<const float*>(r + 48);
	// 世界 -> 本 cell 局部帧：lx = wx - minX，ly = ((wy - minY)·√3 - lx)/2
	const float lx = g_plotWorldX - bbMinX;
	const float ly = ((g_plotWorldY - bbMinY) * 1.7320508f - lx) * 0.5f;
	if (lx < -64.0f || lx > 192.0f || ly < -128.0f || ly > 192.0f) {
		g_api->Log("[TerrainRebake] 深坑跳过 cell(%d,%d) plot 不在域内 l=(%.1f,%.1f)",
			cx, cy, lx, ly);
		return;
	}
	const unsigned cellStart = d0.baseVtx;
	const unsigned cellCount = d0.verts;
	// 【官方合成】h = (1-w)·h_old + w·(E + hs·u8 + bh)
	//   w：顶点处属于本编辑 hex 的重心权重（4 tap 里命中 edit hex 的那一项）
	//   E：g_hillsElemBase（TerrainElementPass::Build 的 pass+160，实测 3.5）
	//   hs·u8 + bh：HillsTargetWorld 按官方 ET 元素图采样得到（已含 hs/bh）
	const HillsTypeCopy* hillType = nullptr;
	// 【选型】g_hillsTypes[0] 是占位项（hs=0、无像素），真正带 ET 的是 1..7。
	// 官方按地形元素挑类型，我们拿不到那张表，就用数据自选：
	// 取「格心高度 − 格边高度」落差最大的那个 —— 丘陵的特征就是中心高、边缘低。
	{
		static int s_pick = -1;
		if (s_pick < 0 && g_hillsTypeCount > 0) {
			float best = -1e9f;
			int bestIdx = -1;
			for (unsigned t = 0; t < g_hillsTypeCount && t < kMaxHillsTypes; ++t) {
				const HillsTypeCopy& c = g_hillsTypes[t];
				if (!c.et.pix || !c.et.W || !c.et.H) continue;
				const float hc = HillsTargetWorld(&c, g_plotWorldX, g_plotWorldY);
				const float he = HillsTargetWorld(&c, g_plotWorldX + 36.0f, g_plotWorldY);
				const float contrast = hc - he;
				g_api->Log("[TerrainRebake] ET 选型: type[%u] hs=%.1f/255 中心=%.3f 边缘=%.3f 落差=%.3f",
					t, static_cast<double>(c.et.hs * 255.0f), static_cast<double>(hc),
					static_cast<double>(he), static_cast<double>(contrast));
				if (hc > best) { best = hc; bestIdx = static_cast<int>(t); }   // 取格心最高者
			}
			s_pick = bestIdx;
			if (g_api) g_api->Log("[TerrainRebake] ET 选型结果: type=%d (格心最高=%.3f)", s_pick,
				static_cast<double>(best));
		}
		if (s_pick >= 0 && static_cast<unsigned>(s_pick) < g_hillsTypeCount)
			hillType = &g_hillsTypes[s_pick];
	}
	int editQ = 0, editR = 0;
	bool editHexOk = false;
	{
		float c0 = 0.0f, c1 = 0.0f;
		if (WorldToHexCube(g_plotWorldX, g_plotWorldY, &c0, &c1)) {
			float cubeU[3] = { c0, c1, -c0 - c1 };
			float hij[2] = { 0.0f, 0.0f };
			if (g_hexRoundScaled) g_hexRoundScaled(cubeU, hij);
			else { hij[0] = std::floor(c0 + 0.5f); hij[1] = std::floor(c1 + 0.5f); }
			editQ = static_cast<int>(hij[0]);
			editR = static_cast<int>(hij[1]);
			editHexOk = true;
		}
	}
	// 顶点处「本 hex 权重」
	auto ownWeightAt = [&](float wx, float wy) -> float {
		if (!editHexOk) return 0.0f;
		float c0 = 0.0f, c1 = 0.0f;
		if (!WorldToHexCube(wx, wy, &c0, &c1)) return 0.0f;
		float cubeU[3] = { c0, c1, -c0 - c1 };
		float hij[2] = { 0.0f, 0.0f };
		if (g_hexRoundScaled) g_hexRoundScaled(cubeU, hij);
		else { hij[0] = std::floor(c0 + 0.5f); hij[1] = std::floor(c1 + 0.5f); }
		const float fracU[2] = { c0 - hij[0], c1 - hij[1] };
		float w4[4] = { 0.0f, 0.0f, 0.0f, 0.0f };
		int off4[4][2] = {};
		if (g_hexWeights) g_hexWeights(fracU, w4, &off4[0][0]);
		float wOwn = 0.0f;
		for (int k = 0; k < 4; ++k) {
			if (static_cast<int>(hij[0]) - off4[k][0] == editQ &&
				static_cast<int>(hij[1]) - off4[k][1] == editR) wOwn = w4[k];
		}
		return wOwn;
	};
	float wMaxSeen = 0.0f;
	const size_t totalBytes = static_cast<size_t>(vb->nVertices) * stride;
	char* const buf = static_cast<char*>(std::malloc(totalBytes));
	if (!buf) return;
	std::memcpy(buf, vb->copy, totalBytes);
	unsigned n = 0;
	for (unsigned v = cellStart; v < cellStart + cellCount; ++v) {
		const char* const vp = static_cast<const char*>(vb->copy) +
			static_cast<size_t>(v) * stride;
		const float vlx = static_cast<float>(*reinterpret_cast<const short*>(vp + 0));
		const float vly = static_cast<float>(*reinterpret_cast<const short*>(vp + 2));
		// 局部 -> 世界偏移：wx = Δlx，wy = (Δlx + 2·Δly)/√3
		const float wx = vlx - lx;
		const float wy = ((vlx + 2.0f * vly) - (lx + 2.0f * ly)) * 0.57735027f;
		if (wx < -32.0f || wx > 32.0f) continue;
		if (wy < -36.95f || wy > 36.95f) continue;
		if (std::fabs(wx) * 36.95f + std::fabs(wy) * 32.0f > 32.0f * 36.95f) continue;
		const short curRaw = *reinterpret_cast<const short*>(
			buf + static_cast<size_t>(v) * stride + 4);
		const float h0 = HalfToFloat(static_cast<unsigned short>(curRaw));
		// 顶点的绝对世界坐标（ET 采样用）
		const float vwx = bbMinX + vlx;
		const float vwy = bbMinY + (vlx + 2.0f * vly) * 0.57735027f;
		const float wOwn = ownWeightAt(vwx, vwy);
		if (wOwn > wMaxSeen) wMaxSeen = wOwn;
		float hTarget = h0 + TerrainElevation(g_debugHillTerrain);   // 兜底：artdef 官方台地高度
		if (hillType && hillType->et.pix) {
			const float etH = HillsTargetWorld(hillType, vwx, vwy);
			if (etH > 0.01f) hTarget = g_hillsElemBase + etH;
		}
		// etH=0 说明该类型没抓到元素图（实测 g_hillsTypes[0].et.pix 为空），
		// 此时退回 artdef 里的官方台地高度（丘陵草原 3.75 / 平原 3.0 / 雪地 1.5），
		// 仍然用官方权重 w 做混合，不是整格硬抬。
		const float wClamped = (wOwn < 0.0f) ? 0.0f : (wOwn > 1.0f ? 1.0f : wOwn);
		const float hNew = (1.0f - wClamped) * h0 + wClamped * hTarget;
		if (n == 0) {
			g_api->Log("[TerrainRebake]   首顶点: h0=%.2f etH=%.2f hTarget=%.2f w=%.3f hNew=%.2f (E=%.2f)",
				static_cast<double>(h0), static_cast<double>(hTarget - g_hillsElemBase),
				static_cast<double>(hTarget), static_cast<double>(wClamped),
				static_cast<double>(hNew), static_cast<double>(g_hillsElemBase));
		}
		*reinterpret_cast<short*>(buf + static_cast<size_t>(v) * stride + 4) =
			static_cast<short>(FloatToHalf(hNew));
		++n;
	}
	if (!n) {
		std::free(buf);
		g_api->Log("[TerrainRebake] 深坑跳过 cell(%d,%d) 六边形内无顶点 l=(%.1f,%.1f)",
			cx, cy, lx, ly);
		return;
	}
	const unsigned short nh = g_origCreateVB(0u, vb->format, vb->nVertices, buf, 0u, 0u,
		"Terrain_Debug_Pit");
	std::free(buf);
	if (!nh) {
		g_api->Log("[TerrainRebake] 深坑 cell(%d,%d) CreateVB 失败", cx, cy);
		return;
	}
	*reinterpret_cast<unsigned short*>(r + 216) = nh;   // desc[0].hVB
	g_forceDesc0Rd = rd;
	{
		void* const ug = static_cast<char*>(cm) - kOffUpdateGridToCellMgr;
		MarkCellDirty(ug, cx, cy);
	}
	g_api->Log("[TerrainRebake] 山丘 cell(%d,%d) 新VB=%u 原VB=%u 顶点=%u local=(%.1f,%.1f) Wmax=%.3f hex=(%d,%d) hills=%u",
		cx, cy, nh, d0.vb, n, lx, ly, static_cast<double>(wMaxSeen), editQ, editR, g_hillsTypeCount);
}

bool ApplyCellHeightEdit(void* updateGrid, int32_t cx, int32_t cy, float delta, int32_t terrainType, int32_t oldTerrainType) {
	if (!g_api || !updateGrid || !g_getCellRenderData) return false;
	if (!g_rawLockFill) {
		g_api->Log("%s", "[TerrainRebake] HeightApply: LockAndFillStaticVB 缺失");
		return false;
	}
	char* const cm = static_cast<char*>(updateGrid) + kOffUpdateGridToCellMgr;
	const int64_t coord = static_cast<int64_t>(cx) | (static_cast<int64_t>(cy) << 32);
	void* const rd = g_getCellRenderData(cm, coord);
	if (!rd || !IsReadableRange(rd, 944)) return false;
	char* const r = static_cast<char*>(rd);

	// 渲染器的选择规则（sub_140627790 @0x140627B35）：
	//     v39 = 44;  if (*(u16*)(rd+392) != 0) v39 = 220;   // desc[1].m_hVB 非 0 就用 desc[1]
	// desc[1] 指向的动态几何 VB 是 pData=null 建出来的，内容拿不到（LockAndFill 被别的
	// 补丁占住，hook 不上去）。所以对目标格直接把 rd+392 清零，强制渲染器退回 desc[0] ——
	// 那是 BuildGeometry 用 pData 建的静态 VB，我们已经抓到了完整副本。
	GeoDesc d0 = ReadGeoDesc(r, 0);
	// desc[0] 可能已被我们换成自建网格（Dense），这里要用引擎原始的几何描述
	if (g_denseDesc0Active && g_denseCoord == coord) {
		const uint8_t* const o = g_denseOrigDesc0;
		d0.tris = *reinterpret_cast<const unsigned*>(o + 0x98);
		d0.baseIdx = *reinterpret_cast<const unsigned*>(o + 0x9C);
		d0.ib = *reinterpret_cast<const unsigned short*>(o + 0xA0);
		d0.verts = *reinterpret_cast<const unsigned*>(o + 0xA4);
		d0.baseVtx = *reinterpret_cast<const unsigned*>(o + 0xA8);
		d0.vb = *reinterpret_cast<const unsigned short*>(o + 0xAC);
	}
	const GeoDesc d1 = ReadGeoDesc(r, 1);
	// 材质流不是 desc[4]，而是 m_kIDGeometry（PDB：IDGeometryDesc，528 字节）。
	// 它没有 nTris/baseIndex —— 三角形区间由 m_aMaterialIndex[64] 槽表表达。
	GeoDesc d4 = { 0u, 0u, 0u, 0u, 0u, 0u };
	{
		const tcr::IDGeometryDesc& idg =
			reinterpret_cast<const tcr::RenderingData*>(r)->m_kIDGeometry;
		d4.ib = idg.m_hIB;
		d4.vb = idg.m_hVB;
		d4.verts = idg.m_nVerts;
		d4.baseVtx = idg.m_iBaseVertex;
	}
	g_api->Log("[TerrainRebake] HeightApply cell(%d,%d) 用 desc[0] vb=%u ib=%u baseIdx=%u "
		"tris=%u baseVtx=%u verts=%u | d1 vb=%u (将清零 rd+392) | d4 vb=%u",
		cx, cy, d0.vb, d0.ib, d0.baseIdx, d0.tris, d0.baseVtx, d0.verts, d1.vb, d4.vb);
	g_forceDesc0Rd = rd;

	if (!d0.vb || !d0.verts) {
		g_api->Log("%s", "[TerrainRebake] HeightApply: desc[0] 没有顶点");
		return false;
	}
	const unsigned short vbh = static_cast<unsigned short>(d0.vb);
	const TerrainVBCapture* vb = FindVBCapture(vbh);
	// 【兜底】有些地形 VB 是 pData=null 建出来的（日志里 CreateVB bytes=0），
	// CreateVB 那一刻抓不到内容，它的数据只在第一次 LockAndFillStaticVB 才出现 ——
	// 而 Detour_LockAndFillStaticVB 会把那份原始数据拷进 g_fillCap。
	// 这里用 fill 快照合成一个临时只读视图，继续走后面同一条重建路径。
	TerrainVBCapture synth{};
	if (!vb || !vb->copy || vb->stride < 8 || vb->format != 21) {
		const VbFillCapture* const fc = FindFillCapture(vbh);
		const VbMeta* const meta = FindVbMeta(vbh);
		if (fc && fc->data && meta && meta->nVertices && meta->fmt == 21u) {
			const unsigned st = meta->stride ? meta->stride : 8u;
			if (st >= 8u) {
				synth.handle = vbh;
				synth.pad = 0;
				synth.nVertices = meta->nVertices;
				synth.stride = st;
				synth.format = meta->fmt;
				synth.copy = fc->data;
				synth.origC2 = nullptr;   // 没有建图期基准，用当前高度当基准
				vb = &synth;
				g_api->Log("[TerrainRebake] HeightApply: vb=%u 用 LockFill 快照兜底 nv=%u stride=%u",
					d0.vb, synth.nVertices, st);
			}
		}
	}
	if (!vb || !vb->copy || vb->stride < 8 || vb->format != 21) {
		g_api->Log("[TerrainRebake] HeightApply: vb=%u 没有地形快照 (captures=%ld fill=%ld)",
			d0.vb, g_vbCaptureCount, g_fillCapCount);
		// 【诊断】列出已抓句柄与 VbMeta 记录，判断是「没抓到」还是「句柄对不上」
		{
			char buf[512];
			int n = 0;
			for (long i = 0; i < g_vbCaptureCount && i < 128 && n < 400; ++i) {
				n += std::snprintf(buf + n, sizeof(buf) - n, " c%u/f%u/s%u",
					g_vbCapture[i].handle, g_vbCapture[i].format, g_vbCapture[i].stride);
			}
			g_api->Log("[TerrainRebake]   captured:%s", buf);
			n = 0;
			const long mc = g_vbMetaCount;
			for (long i = 0; i < mc && i < 256 && n < 400; ++i) {
				n += std::snprintf(buf + n, sizeof(buf) - n, " m%u/f%u/nv%u/d%u",
					g_vbMeta[i].handle, g_vbMeta[i].fmt, g_vbMeta[i].nVertices, g_vbMeta[i].hasData);
			}
			g_api->Log("[TerrainRebake]   meta(%ld):%s", mc, buf);
		}
		return false;
	}
	char* const data = static_cast<char*>(vb->copy);
	const unsigned stride = vb->stride;
	const unsigned total = vb->nVertices;
	const unsigned cellStart = d0.baseVtx;
	unsigned cellCount = d0.verts;
	if (cellStart >= total) {
		g_api->Log("[TerrainRebake] HeightApply: baseVtx=%u 超出 VB 顶点数 %u", cellStart, total);
		return false;
	}
	if (cellStart + cellCount > total) cellCount = total - cellStart;

	// 【标定】确认 X=lx+offX / Y=ly+offY+(X>>1) 这条映射是否精确成立（并 dump 供离线拟合）
	// 【已禁用·崩溃根因】CalibrateHeightField 会读 VertexWriter 抓的 heightField 快照，
	// 而那个快照是**建图期的临时视图**，建图完成后 buffer 已释放 → 野指针。
	// x64dbg 实测崩溃点：插件 RVA 0x9508（CalibrateHeightField 内）
	//   movss xmm0,[rsi+rcx*4]   rsi=0x9A7FE130 rcx=0x329F8 → 0x9A8C8910 不可访问。
	// 它只是离线标定用的诊断，不参与渲染，直接停用。
	// CalibrateHeightField(vb, data, stride, cellStart, cellCount, cx, cy);

	// 先把该 cell 的整段顶点恢复成原始高度（origC2），保证重复调用不累积。
	auto restore = [&](unsigned v) {
		if (v >= total) return;
		short* const hp = reinterpret_cast<short*>(
			data + static_cast<size_t>(v) * stride + 4);
		if (vb->origC2) *hp = vb->origC2[v];
	};
	for (unsigned v = cellStart; v < cellStart + cellCount; ++v) restore(v);
	// 按顶点新增高度（从原始值出发）
	auto raise = [&](unsigned v, float* hmin, float* hmax) {
		if (v >= total) return;
		short* const hp = reinterpret_cast<short*>(
			data + static_cast<size_t>(v) * stride + 4);
		const unsigned short raw = vb->origC2
			? static_cast<unsigned short>(vb->origC2[v])
			: static_cast<unsigned short>(*hp);
		const float h0 = HalfToFloat(raw);
		*hp = static_cast<short>(FloatToHalf(h0 + delta));
		if (h0 < *hmin) *hmin = h0;
		if (h0 > *hmax) *hmax = h0;
	};

	// 局部(剪切格) → 世界（已用 4 个 SubCell 世界 AABB 做 6 参数拟合验证，残差 0.001）：
	//     world_x = X0 + lx
	//     world_y = Y0 + (lx + 2*ly) / √3
	// 其中 (X0,Y0) = cell 包围盒左下角 (bb[0], bb[1])。
	// 逆变换： lx = wx - X0 ;  ly = (wy - Y0)*√3/2 - lx/2
	// plot 在局部系里是「64x64 方形切掉右上/左下两角」的六边形：
	//     |dx|<=32 && |dy|<=32 && dy <= 32-dx && dy >= -32-dx
	// desc[0] 可能已被我们换成自建网格（bbox 也被重算），这里要用原始 bbox 算 plot 局部中心
	const float* bb = reinterpret_cast<const float*>(r + 44);
	if (g_denseDesc0Active && g_denseCoord == coord) {
		bb = reinterpret_cast<const float*>(g_denseOrigDesc0);
	}
	const float X0 = bb[0];
	const float Y0 = bb[1];
	const float SQ3 = 1.7320508f;
	const float cxPlot = g_plotWorldX - X0;
	const float cyPlot = (g_plotWorldY - Y0) * (SQ3 * 0.5f) - cxPlot * 0.5f;
	// ---- 按目标地形类型决定目标高度（保留原地形起伏，只整体平移）----
	static unsigned short selV[1024];
	unsigned nSel = 0;
	double sumH = 0.0;
	// 【标定】顶点 (lx,ly) 的真实取值范围 + 本格 world bbox + 目标点在局部帧里的位置。
	// 目的：确认 cxPlot/cyPlot 到底在不在顶点坐标这个帧里（偏移问题的根）。
	float vlxMin = 1e9f, vlxMax = -1e9f, vlyMin = 1e9f, vlyMax = -1e9f;
	float bbMinX = 0.0f, bbMinY = 0.0f;
	{
		const char* const rb = static_cast<const char*>(rd);
		bbMinX = *reinterpret_cast<const float*>(rb + 44);
		bbMinY = *reinterpret_cast<const float*>(rb + 48);
		for (unsigned v = cellStart; v < cellStart + cellCount; ++v) {
			const char* const vp = data + static_cast<size_t>(v) * stride;
			const float lx = static_cast<float>(*reinterpret_cast<const short*>(vp + 0));
			const float ly = static_cast<float>(*reinterpret_cast<const short*>(vp + 2));
			if (lx < vlxMin) vlxMin = lx;
			if (lx > vlxMax) vlxMax = lx;
			if (ly < vlyMin) vlyMin = ly;
			if (ly > vlyMax) vlyMax = ly;
		}
	}
	g_api->Log("[TerrainRebake] 帧标定: cell(%d,%d) 顶点 lx=%.1f..%.1f ly=%.1f..%.1f | 目标点(%.1f,%.1f) | bbox=(%.1f,%.1f) | start=%u cnt=%u",
		cx, cy, vlxMin, vlxMax, vlyMin, vlyMax, cxPlot, cyPlot, bbMinX, bbMinY, cellStart, cellCount);
	for (unsigned v = cellStart; v < cellStart + cellCount; ++v) {
		const char* const vp = data + static_cast<size_t>(v) * stride;
		const float lx = static_cast<float>(*reinterpret_cast<const short*>(vp + 0));
		const float ly = static_cast<float>(*reinterpret_cast<const short*>(vp + 2));
		// 【必须换算到世界坐标再判六边形】
		// cell 局部 -> 世界是斜切：world_x = lx，world_y = (lx + 2·ly)/√3。
		// 原来直接在 (lx,ly) 上用 |dx|<=32 / |dy|<=32 的菱形判据，等于在世界空间里
		// 得到一个被剪切的平行四边形 —— 抬升区域整体偏到目标格右侧（实测现象）。
		const float wx = lx - cxPlot;
		const float wy = ((lx + 2.0f * ly) - (cxPlot + 2.0f * cyPlot)) * 0.57735027f;  // 1/√3
		// 尖顶六边形（顶点在上下）：半宽 w=32、半高 h=36.95（world_x 间距 64 => w=32）
		// 条件：|wx|<=w、|wy|<=h、|wx|*h + |wy|*w <= w*h
		if (wx < -32.0f || wx > 32.0f) continue;
		if (wy < -36.95f || wy > 36.95f) continue;
		if (std::fabs(wx) * 36.95f + std::fabs(wy) * 32.0f > 32.0f * 36.95f) continue;
		if (nSel >= 1024) break;
		selV[nSel++] = static_cast<unsigned short>(v);
		const unsigned short raw = vb->origC2
			? static_cast<unsigned short>(vb->origC2[v])
			: static_cast<unsigned short>(*reinterpret_cast<const short*>(vp + 4));
		sumH += HalfToFloat(raw);
	}
	if (nSel == 0) {
		g_api->Log("%s", "[TerrainRebake] HeightApply: 六边形内没有顶点");
		return false;
	}
	// 【调试·绕序】把「三个顶点都被选中」的三角形退化成一点（索引全部指向 i0），
	// 这一格在画面上就留出一个洞。洞的位置 = 当前选中几何的位置，
	// 用来直观判断选点是否真的落在目标地块上（不必再靠高度差去猜）。
	if (kDebugHole) {
		const IBCapture* const ibDbg = FindIBCapture(static_cast<unsigned short>(d0.ib));
		if (ibDbg && ibDbg->copy &&
			d0.baseIdx + static_cast<uint64_t>(d0.tris) * 3ull <= ibDbg->nIndices) {
			unsigned short* const tri =
				static_cast<unsigned short*>(ibDbg->copy) + d0.baseIdx;
			unsigned killed = 0;
			for (unsigned t = 0; t < d0.tris; ++t) {
				const unsigned short vv[3] = { tri[t * 3 + 0], tri[t * 3 + 1], tri[t * 3 + 2] };
				bool all = true;
				for (int q = 0; q < 3 && all; ++q) {
					bool found = false;
					// 索引可能是局部值（需 +baseVtx）也可能是绝对值，两种都比一遍
					const unsigned short cand[2] = {
						static_cast<unsigned short>(vv[q] + d0.baseVtx), vv[q] };
					for (unsigned k = 0; k < nSel && !found; ++k) {
						if (selV[k] == cand[0] || selV[k] == cand[1]) found = true;
					}
					if (!found) all = false;
				}
				if (all) {
					tri[t * 3 + 1] = tri[t * 3 + 0];
					tri[t * 3 + 2] = tri[t * 3 + 0];
					++killed;
				}
			}
			if (killed && g_lockAndFillIB) {
				g_lockAndFillIB(static_cast<unsigned short>(d0.ib), ibDbg->copy);
			}
			g_api->Log("[TerrainRebake] 调试绕序: cell(%d,%d) 退化三角形=%u/%u",
				cx, cy, killed, d0.tris);
		} else {
			g_api->Log("[TerrainRebake] 调试绕序: cell(%d,%d) 没有 IB 快照", cx, cy);
		}
	}
	const float plotMean = static_cast<float>(sumH / nSel);
	// 高度按「地形类型的名义高度差」整体平移：shift = elev(new) - elev(old)。
	// 用原始快照 origC2 作为基准，所以重复调用不会累积。
	const int32_t origType = GetOriginalTerrainType(cx, cy,
		oldTerrainType >= 0 ? oldTerrainType : terrainType);
	const float shift = TerrainElevation(terrainType) - TerrainElevation(origType);
	{
		FILE* fd = nullptr;
		if (fopen_s(&fd, "C:\\Users\\Sumcam\\AppData\\Local\\Temp\\terrain_elem_dbg.txt", "a") == 0 && fd) {
			std::fprintf(fd, "APPLY cell=(%d,%d) plot=(%d,%d) tType=%d origType=%d shift=%.3f nSel=%u mean=%.3f cxPlot=%.2f cyPlot=%.2f\n",
				cx, cy, g_targetPlotX, g_targetPlotY, terrainType, origType,
				static_cast<double>(shift), nSel, static_cast<double>(plotMean),
				static_cast<double>(cxPlot), static_cast<double>(cyPlot));
			std::fclose(fd);
		}
	}
	const float targetMean = plotMean + shift;
	// 丘陵/山脉要「有形状」：按到 plot 中心的距离做剖面，边缘归零（与邻格接边），峰值 = 名义高度差。
	const bool isHillType = (terrainType == 1 || terrainType == 4 || terrainType == 7 ||
		terrainType == 10 || terrainType == 13);
	const bool isMtnType = (terrainType == 2 || terrainType == 5 || terrainType == 8 ||
		terrainType == 11 || terrainType == 14);
	const bool shapedType = isHillType || isMtnType;
	const float kHexR = 36.95f;
	float hmin = 1e9f, hmax = -1e9f;
	// 【偏置验证】.so 侧称顶点 32 位字整体 ^0x80800000，即高度 fp16 的符号位也带 0x80 偏置。
	// 若成立，直接按 int16 读出来会是"取反"的值。这里对前几个顶点同时打印两种解释，
	// 用原始数据判定 exe 是否也有这个偏置，而不是凭假设去改。
	if (g_api && (kVerboseLog && g_api->IsDebugLogEnabled()) && g_heightApplyCount < 3) {
		unsigned dbg = 0;
		for (unsigned k = 0; k < nSel && dbg < 4; ++k, ++dbg) {
			const unsigned v = selV[k];
			const unsigned char* const vp =
				reinterpret_cast<const unsigned char*>(data) + static_cast<size_t>(v) * stride;
			const unsigned short rawNow = *reinterpret_cast<const unsigned short*>(vp + 4);
			const unsigned short rawOrig = vb->origC2
				? static_cast<unsigned short>(vb->origC2[v]) : rawNow;
			g_api->Log("[TerrainRebake] HDBG v=%u xy=(%d,%d) raw=0x%04X "
				"asIs=%.3f xor=%.3f | nx=%u ny=%u",
				v,
				static_cast<int>(*reinterpret_cast<const short*>(vp + 0)),
				static_cast<int>(*reinterpret_cast<const short*>(vp + 2)),
				rawOrig,
				static_cast<double>(HalfToFloat(rawOrig)),
				static_cast<double>(HalfToFloat(static_cast<unsigned short>(rawOrig ^ 0x8000u))),
				static_cast<unsigned>(vp[6]), static_cast<unsigned>(vp[7]));
		}
	}
	// 【关闭 raise】形状现在完全由 BuildRefinedCell 的元素图采样决定，
	// 这里再抬一次就是双重抬升（实测 11.39 米悬崖/蓝色锯齿的直接原因）。
	// 保留循环代码便于回退，用常量短路。
	constexpr int kApplyRaise = 1;   // 粗网格兜底：只改顶点高度，不依赖索引缓冲
	// 【调试·深坑(换句柄版)】直接改原 VB 的顶点内容这条路实测无效
	// （写入确认了 -200，画面毫无变化；g_rawLockFill 对这些 buffer 没有真正上传）。
	// 改用历史验证过有效的路径：自建一块 DEFAULT VB（内容 = 原 VB + 目标顶点压到 -200），
	// 把 cell 的 desc[0].hVB 换成它，再标脏让引擎重烘 —— 这一步能看到画面变化。
	if (kDebugPitOverride && g_getCellRenderData) {
		g_debugHillTerrain = terrainType;
		// 3×3 全窗口：plot 中心落在 cell 角上，必须由相邻 4 个 cell 各改自己那份，
		// 坑才会拼成完整六边形（单格只能挖出约 1/4）。
		for (int32_t dy = -1; dy <= 1; ++dy) {
			for (int32_t dx = -1; dx <= 1; ++dx) {
				int32_t nx = cx + dx;
				int32_t ny = cy + dy;
				// ±1 之后可能落到网格边界外（0-1 或 w），必须归一化 ——
				// GetCellRenderData 不做边界检查，越界会读到别的格并写坏它的数据。
				NormalizeCellCoord(updateGrid, &nx, &ny);
				const int64_t nc = static_cast<int64_t>(nx) | (static_cast<int64_t>(ny) << 32);
				void* const rd2 = g_getCellRenderData(cm, nc);
				if (!rd2 || !IsReadableRange(rd2, 944)) continue;
				DebugPitCell(rd2, nc, cm, nx, ny);
			}
		}
		return true;
	}
	for (unsigned k = 0; kApplyRaise && k < nSel; ++k) {
		const unsigned v = selV[k];
		short* const hp = reinterpret_cast<short*>(data + static_cast<size_t>(v) * stride + 4);
		const unsigned short raw = vb->origC2
			? static_cast<unsigned short>(vb->origC2[v])
			: static_cast<unsigned short>(*hp);
		const float h0 = HalfToFloat(raw);
		float deltaV = shift;
		if (shapedType) {
			const float lx = static_cast<float>(*reinterpret_cast<const short*>(
				data + static_cast<size_t>(v) * stride + 0));
			const float ly = static_cast<float>(*reinterpret_cast<const short*>(
				data + static_cast<size_t>(v) * stride + 2));
			const float dxw = lx - cxPlot;
			const float dyw = (ly - cyPlot) * 1.1547005f;
			float rr = std::sqrt(dxw * dxw + dyw * dyw) / kHexR;
			if (rr > 1.0f) rr = 1.0f;
			const float prof = isMtnType ? (1.0f - rr) : std::cos(rr * 1.5707963f);
			deltaV = shift * prof;
		}
		const float h1 = kDebugPit ? -200.0f : (h0 + deltaV);
		*hp = static_cast<short>(FloatToHalf(h1));
		if (h0 < hmin) hmin = h0;
		if (h0 > hmax) hmax = h0;
	}
	// 改完高度后，重算「被打改的顶点 + 1-ring 邻居」的法线（否则抬起来的地方光照是旧的）
	const IBCapture* const ibForNormals = FindIBCapture(static_cast<unsigned short>(d0.ib));
	RecomputeNormalsForVerts(data, stride, cellStart, cellCount, d0, ibForNormals, selV, nSel);
	g_rawLockFill(static_cast<unsigned short>(d0.vb), data);
	{
		// 【写入确认】打印第一个被改顶点的 half 值，确认 -200 真的进了 VB 并上传。
		const unsigned v0 = selV[0];
		const short raw0 = *reinterpret_cast<const short*>(
			data + static_cast<size_t>(v0) * stride + 4);
		// 同时读这块 VB 的 Usage：0=IMMUTABLE（UpdateSubresource 静默失败，画面不会变）
		const VBInfo vi = ReadVBInfo(static_cast<unsigned short>(d0.vb));
		g_api->Log("[TerrainRebake] 粗网格写入: cell(%d,%d) 首顶点 v=%u half=%d -> %.2f m (pit=%d refine=%d) | VB h=%u usage=%u bytes=%u res=%p",
			cx, cy, v0, static_cast<int>(raw0), HalfToFloat(static_cast<unsigned short>(raw0)),
			kDebugPit ? 1 : 0, kEnableRefine ? 1 : 0,
			d0.vb, vi.usage, vi.byteWidth, vi.resource);
		// 【交叉验证】如果整批句柄都是 usage=0/bytes=0/res=null，说明读表偏移错了，
		// 而不是这些 buffer 真的不存在。
		{
			char b[384];
			int n = 0;
			const unsigned short probe[4] = {
				static_cast<unsigned short>(d0.vb),
				static_cast<unsigned short>(d0.ib),
				static_cast<unsigned short>(d4.vb),
				static_cast<unsigned short>(d1.vb) };
			for (int q = 0; q < 4 && n < 300; ++q) {
				const VBInfo x = ReadVBInfo(probe[q]);
				n += std::snprintf(b + n, sizeof(b) - n, " h%u[u%u,b%u,r%p]",
					probe[q], x.usage, x.byteWidth, x.resource);
			}
			g_api->Log("[TerrainRebake]   VBInfo 批量:%s", b);
		}
	}
	// 【关键】到此为止就够了：上面只改了 plot 六边形内那几个顶点的高度并写回原 VB，
	// 顶点缓冲还是引擎自己那份（467 顶点 / 847 三角形 / 原句柄），
	// desc[0] 一个字节都没动，所以 plot 外的一切保持原样。
	//
	// 之前这里还调用了 BuildDenseOverride 把整格 desc[0] 换成自建高密度网格：
	// 那等于用"整格新几何"覆盖引擎几何，plot 外也被换了、cell 边界还缺一圈露出天空盒。
	// 那条路线不再默认启用（保留函数，方便以后单独做实验）。
	// 【开启】整格重建：基准曲面用原三角形的重心插值（plot 外与原曲面逐点相同），
	// 只有目标 plot 六边形内叠加官方标定的 3.75 m 台地 + 倒角。
	// 失败时不再走 InstallIdentityOverride（那同样是整格替换，只会把画面弄坏），
	// 直接保留引擎原几何 —— 此时 plot 内的顶点高度前面已经写好，粗网格版本仍然生效。
	// 【重新启用】绿板根因已定位为 c2 法线打包用了有符号 char（见 BuildDenseOverride 里
	// p[6]/p[7] 的修复）；密度退回文档 §42.4 已验证的 2 局部单位。
	// 【当前路线】复制原网格 + plot 内三角形 1->9 内部细分。
	// 放弃「矩形均匀网格 + 补洞」：cell 形状是六边形，矩形网格 36% 的点落在六边形外，
	// 补洞会造出六边形外的假几何并把高度拉成 -2.25（实测）。
	// 局部细分的边界一个字节不改，邻居完全不知情，因此不可能有 T-junction/裂缝。
	// 【当前路线】复制原网格 + plot 内三角形 1->9 内部细分（BuildRefinedCell）。
	// 整格高密度覆盖（BuildDenseOverride）已删除：它拿「整格新几何」盖掉引擎几何，
	// plot 外也被换、cell 边界还缺一圈露出天空盒。
	if (kEnableRefine) {
		BuildRefinedCell(r, coord, cm, d0, vb, ibForNormals, cxPlot, cyPlot,
			terrainType, origType, nullptr);
		// 【补烘邻格】odd-r 下 cell = 2x2 个 plot，plot 中心必然落在 cell 边界上，
		// 所以单个 cell 只掌握该 plot 的一部分几何。引擎只会烘当前这一格，
		// 因此这里主动把相邻的 3 个 cell 也取来重建：
		// 每个 cell 用自己的局部域裁剪，用同一个 h(world) 求高度 ⇒ 交界天然对齐。
		if (g_getCellRenderData) {
			// 【3×3 全窗口】之前只列了 (+1,0)/(0,+1)/(+1,+1)，等于假设 plot 必落在 cell 的
			// 右下角；实测 QuadHit 给出 (6,2) 局部 (128,80)（右边界中点），真实归属可能是
			// (cx,cy)+(cx-1,cy)，而 -x 方向根本没试过。这里改成 3×3 全扫，
			// 每个 cell 自己用 W>0（plot 六边形归属）决定要不要画，不再由我猜方向。
			for (int32_t dy = -1; dy <= 1; ++dy) {
				for (int32_t dx = -1; dx <= 1; ++dx) {
					if (dx == 0 && dy == 0) continue;   // 中心格已经处理过
					int32_t nx = cx + dx;
					int32_t ny = cy + dy;
					NormalizeCellCoord(updateGrid, &nx, &ny);   // 边界外坐标必须绕回，否则越界读写
					void* const nrd = g_getCellRenderData(cm,
						static_cast<int64_t>(nx) | (static_cast<int64_t>(ny) << 32));
					if (!nrd || !IsReadableRange(nrd, 944)) continue;
					const GeoDesc nd0 = ReadGeoDesc(static_cast<const char*>(nrd), 0);
					const IBCapture* const nib = FindIBCapture(static_cast<unsigned short>(nd0.ib));
					const TerrainVBCapture* const nvb = FindVBCapture(static_cast<unsigned short>(nd0.vb));
					if (!nib || !nvb || !nvb->copy) continue;
					const float nbbx = *reinterpret_cast<const float*>(static_cast<const char*>(nrd) + 44);
					const float nbby = *reinterpret_cast<const float*>(static_cast<const char*>(nrd) + 48);
					const float ncx = g_plotWorldX - nbbx;
					const float ncy = (g_plotWorldY - nbby) * 0.8660254f - 48.0f;
					// 只有 plot 真的落在这个 cell 的域内才重建（域外 W 恒 0，画了也是原样）
					if (ncx < -60.0f || ncx > 188.0f || ncy < -124.0f || ncy > 188.0f) continue;
					BuildRefinedCell(nrd,
						static_cast<int64_t>(nx) | (static_cast<int64_t>(ny) << 32),
						cm, nd0, nvb, nib, ncx, ncy, terrainType, origType, nullptr);
				}
			}
		}
	}
	++g_heightApplyCount;
	g_api->Log("[TerrainRebake] HeightApply hex: cell(%d,%d) localCenter=(%.1f,%.1f) 顶点=%u "
		"地形=%d(原始=%d) 原均高=%.2f -> 目标均高=%.2f (shift=%.2f) 原高范围=%.2f..%.2f",
		cx, cy, cxPlot, cyPlot, nSel, terrainType, origType, plotMean, targetMean, shift, hmin, hmax);
	return true;
}

// 用引擎自己建的映射表把 plot 坐标翻成 cell 坐标。
//
// 为什么不能用 plot/2：BuildCellPlotLists 是用六边形世界坐标做包围盒测试
// 逐个判定 plot 落在哪个 cell 的哪个象限，与算术除法没有固定关系。
//
// 这个表在 TerrainContext::Startup 里建一次，之后不变，所以可以直接查。
// 失败返回 false，调用方退回近似公式。
bool FindCellForPlot(void* updateGrid, int32_t plotX, int32_t plotY,
	int32_t* outCellX, int32_t* outCellY) {
	if (!updateGrid || !outCellX || !outCellY) return false;

	// ===== 首选：用引擎自己的 quad bbox 判定主归属 =====
	//
	// 依据 exe 0x140607A70 WorldView::TerrainContext::BuildCellPlotLists 反编译：
	//   plot 世界坐标 = 3x2 矩阵(obj+208..260) 作用于 cube 坐标
	//       q = plotX - (plotY >> 1);  r = plotY;  s = -q - r
	//       wx = m[12] + m[0]*q + m[4]*r + m[8]*s
	//       wy = m[13] + m[1]*q + m[5]*r + m[9]*s
	//   每个 cell 的每个 quad bbox 在 renderData + 68 + 32*quad
	//       float b[5] = { minX, minY, ?, maxX, maxY }   （对应 v29[17][18][20][21]）
	//
	// 引擎的归属判定是「bbox 重叠 + 10% 容差」，所以一个 plot 会进多个 cell，
	// 表因此有 6.7 倍冗余。这里改成「bbox 真正包含 plot 中心」，得到唯一主归属。
	if (g_getCellRenderData && IsReadableRange(static_cast<char*>(updateGrid) + 208, 64)) {
		const float* const m = reinterpret_cast<const float*>(
			static_cast<char*>(updateGrid) + 208);
		const float q = static_cast<float>(plotX) - static_cast<float>(plotY >> 1);
		const float rp = static_cast<float>(plotY);
		const float s = -q - rp;
		const float wx = m[12] + (m[0] * q + m[4] * rp + m[8] * s);
		const float wy = m[13] + (m[1] * q + m[5] * rp + m[9] * s);

		void* const mgr = static_cast<char*>(updateGrid) + kOffUpdateGridToCellMgr;
		if (IsReadableRange(mgr, 12)) {
			const uint32_t cw = *reinterpret_cast<const uint32_t*>(mgr);
			const uint32_t ch = *reinterpret_cast<const uint32_t*>(
				static_cast<const char*>(mgr) + 4);
			if (cw > 0 && cw <= 4096 && ch > 0 && ch <= 4096) {
				// 先找严格包含；找不到就退而求「中心距离最近」，绝不直接掉回重叠表。
				float bestDist = 1e30f;
				int32_t bestX = -1, bestY = -1, bestQuad = -1;
				float bestBox[4] = { 0, 0, 0, 0 };
				for (uint32_t cy = 0; cy < ch; ++cy) {
					for (uint32_t cx = 0; cx < cw; ++cx) {
						const int64_t coord = static_cast<int64_t>(cx) |
							(static_cast<int64_t>(cy) << 32);
						void* const rd = g_getCellRenderData(mgr, coord);
						if (!rd || !IsReadableRange(rd, 944)) continue;
						for (int quad = 0; quad < 4; ++quad) {
							const float* const b = reinterpret_cast<const float*>(
								static_cast<char*>(rd) + 68 + 32 * quad);
							if (b[3] <= b[0] || b[4] <= b[1]) continue;   // 空 bbox
							if (wx >= b[0] && wx <= b[3] && wy >= b[1] && wy <= b[4]) {
								g_plotWorldX = wx;
								g_plotWorldY = wy;
								g_targetPlotX = plotX;
								g_targetPlotY = plotY;
								{
									static int calib = 0;
									if (calib < 1 && g_api && (kVerboseLog && g_api->IsDebugLogEnabled())) {
										++calib;
										for (int dy = -1; dy <= 1; ++dy) {
											for (int dx = -1; dx <= 1; ++dx) {
												const float qq = static_cast<float>(plotX + dx) -
													static_cast<float>((plotY + dy) >> 1);
												const float rr = static_cast<float>(plotY + dy);
												const float ss = -qq - rr;
												const float xx = m[12] + (m[0] * qq + m[4] * rr + m[8] * ss);
												const float yy = m[13] + (m[1] * qq + m[5] * rr + m[9] * ss);
												g_api->Log("[TerrainRebake] CALIB plot(%d,%d) world=(%.2f,%.2f)",
													plotX + dx, plotY + dy, xx, yy);
											}
										}
										const float* const cbb = reinterpret_cast<const float*>(
											static_cast<const char*>(rd) + 44);
										g_api->Log("[TerrainRebake] CALIB cell(%u,%u) box=[%.2f..%.2f, %.2f..%.2f]",
											cx, cy, cbb[0], cbb[3], cbb[1], cbb[4]);
										for (int q = 0; q < 4; ++q) {
											const float* const b = reinterpret_cast<const float*>(
												static_cast<const char*>(rd) + 68 + 32 * q);
											const uint32_t* const u = reinterpret_cast<const uint32_t*>(b);
											g_api->Log("[TerrainRebake] CALIB quad%d box=[%.2f..%.2f, %.2f..%.2f] "
												"f5=%.2f d6=%u d7=%u",
												q, b[0], b[3], b[1], b[4], b[5], u[6], u[7]);
										}
									}
								}
								const uint32_t* const idxInfo =
									reinterpret_cast<const uint32_t*>(
										static_cast<char*>(rd) + 68 + 32 * quad);
								g_patchHaveQuad = true;
								g_patchQuadStart = idxInfo[6];   // +24 前缀和起始
								g_patchQuadCount = idxInfo[7];   // +28 数量
								g_patchQuadIndex = quad;
								*outCellX = static_cast<int32_t>(cx);
								*outCellY = static_cast<int32_t>(cy);
								if (g_api && (kVerboseLog && g_api->IsDebugLogEnabled())) {
									static int bboxLogged = 0;
									if (bboxLogged < 8) {
										++bboxLogged;
										g_api->Log("[TerrainRebake] bboxHit plot(%d,%d)->cell(%u,%u) "
											"quad=%d world=(%.1f,%.1f) box=[%.1f..%.1f, %.1f..%.1f]",
											static_cast<int>(plotX), static_cast<int>(plotY),
											cx, cy, quad, wx, wy, b[0], b[3], b[1], b[4]);
									}
								}
								return true;
							}
							const float dx = wx - (b[0] + b[3]) * 0.5f;
							const float dy = wy - (b[1] + b[4]) * 0.5f;
							const float d = dx * dx + dy * dy;
							if (d < bestDist) {
								bestDist = d;
								bestX = static_cast<int32_t>(cx);
								bestY = static_cast<int32_t>(cy);
								bestQuad = quad;
								bestBox[0] = b[0]; bestBox[1] = b[1];
								bestBox[2] = b[3]; bestBox[3] = b[4];
							}
						}
					}
				}
				if (bestX >= 0) {
					*outCellX = bestX;
					*outCellY = bestY;
					g_plotWorldX = wx;
					g_plotWorldY = wy;
					g_targetPlotX = plotX;
					g_targetPlotY = plotY;
					g_patchQuadIndex = bestQuad;
					g_patchHaveQuad = true;
					{
						uint32_t qs = 0, qc = 0;
						ReadQuadRange(static_cast<const char*>(
							g_getCellRenderData(mgr,
								static_cast<int64_t>(bestX) |
								(static_cast<int64_t>(bestY) << 32))), bestQuad, &qs, &qc);
						g_patchQuadStart = qs;
						g_patchQuadCount = qc;
					}
					if (g_api && (kVerboseLog && g_api->IsDebugLogEnabled())) {
						static int nearLogged = 0;
						if (nearLogged < 8) {
							++nearLogged;
							g_api->Log("[TerrainRebake] bboxNearest plot(%d,%d)->cell(%d,%d) quad=%d "
								"world=(%.1f,%.1f) box=[%.1f..%.1f, %.1f..%.1f] dist2=%.1f",
								static_cast<int>(plotX), static_cast<int>(plotY),
								bestX, bestY, bestQuad, wx, wy,
								bestBox[0], bestBox[2], bestBox[1], bestBox[3],
								bestDist);
						}
					}
					return true;
				}
			}
		}
	}

	// ===== 退路：旧的查表（重叠导致不可靠，仅作兜底）=====
	void* const obj = *reinterpret_cast<void* const*>(
		static_cast<char*>(reinterpret_cast<char*>(g_terrainContextAddr)) +
		kOffContextToUpdateGrid);
	if (!IsReadableRange(obj, 4800)) return false;

	// exe 与 .so 的对象布局不同：烘焙计数 .so 在 obj+4744、exe 在 obj+4812，
	// 正好差 68 字节。4696..4736 全部落在插入点之后，所以也要整体后移 68。
	// 两套偏移都试，用数量级（plot 数 ~968、cell 数 ~242）自校验挑出正确的那套。
	static const uintptr_t kEntryOff[2] = { kOffCellPlotEntries, kOffCellPlotEntries + 68 };
	static const uintptr_t kEntryCntOff[2] = { kOffCellPlotEntryCount, kOffCellPlotEntryCount + 68 };
	static const uintptr_t kPlotOff[2] = { kOffPlotList, kOffPlotList + 68 };
	static const uintptr_t kPlotCntOff[2] = { kOffPlotListCount, kOffPlotListCount + 68 };

	uint32_t plotCount = 0, cellCount = 0;
	void* plotList = nullptr;
	void* entryList = nullptr;

	for (int variant = 0; variant < 2; ++variant) {
		const uint32_t pc = *reinterpret_cast<const uint32_t*>(
			static_cast<char*>(obj) + kPlotCntOff[variant]);
		void* const pl = *reinterpret_cast<void* const*>(
			static_cast<char*>(obj) + kPlotOff[variant]);
		const uint32_t cc = *reinterpret_cast<const uint32_t*>(
			static_cast<char*>(obj) + kEntryCntOff[variant]);
		void* const el = *reinterpret_cast<void* const*>(
			static_cast<char*>(obj) + kEntryOff[variant]);
		if (!pl || !el) continue;
		if (pc < 100 || pc > 8192) continue;
		if (cc < 50 || cc > 4096) continue;
		if (!IsReadableRange(pl, static_cast<size_t>(pc) * 8)) continue;
		if (!IsReadableRange(el, static_cast<size_t>(cc) * 32)) continue;
		plotCount = pc;
		cellCount = cc;
		plotList = pl;
		entryList = el;
		if (g_api && (kVerboseLog && g_api->IsDebugLogEnabled())) {
			static int variantLogged = 0;
			if (variantLogged < 2) {
				++variantLogged;
				g_api->Log("[TerrainRebake] map table OK: variant=%d cells=%u plots=%u",
					variant, cc, pc);
			}
		}
		break;
	}
	// 第三级：两套固定偏移都不成立时，直接在 exe 的对象内存里找。
	// 依据是 .so 里两组表都长成 { void* ptr; uint32 cap; uint32 pad; uint32 count; }，
	// 即 ptr 在 count-16、cap 在 count-8。这里只按这个模式扫，
	// 用本图已知规模 242（cell）和 968（plot）作为锚点，不再依赖任何固定偏移。
	if (!plotList || !entryList) {
		static bool scanned = false;
		static void* cachedEL = nullptr;
		static void* cachedPL = nullptr;
		static uint32_t cachedCC = 0, cachedPC = 0;
		if (!scanned) {
			scanned = true;
			for (uintptr_t off = 1056 + 16; off + 4 <= 6400; off += 4) {
				const uint32_t cnt = *reinterpret_cast<const uint32_t*>(
					static_cast<char*>(obj) + off);
				if (cnt != 242u && cnt != 968u) continue;
				const uint32_t cap = *reinterpret_cast<const uint32_t*>(
					static_cast<char*>(obj) + off - 8);
				if (cap < cnt || cap > 16384u) continue;
				void* const cand = *reinterpret_cast<void* const*>(
					static_cast<char*>(obj) + off - 16);
				if (!cand) continue;
				const size_t bytes = static_cast<size_t>(cnt) * (cnt == 242u ? 32u : 8u);
				if (!IsReadableRange(cand, bytes)) continue;
				if (cnt == 242u && !cachedEL) { cachedEL = cand; cachedCC = cnt; }
				if (cnt == 968u && !cachedPL) { cachedPL = cand; cachedPC = cnt; }
			}
			if (g_api && (kVerboseLog && g_api->IsDebugLogEnabled())) {
				g_api->Log("[TerrainRebake] autoscan: entries=%p n=%u | plots=%p n=%u",
					cachedEL, cachedCC, cachedPL, cachedPC);
			}
		}
		if (cachedEL && cachedPL) {
			entryList = cachedEL;
			cellCount = cachedCC;
			plotList = cachedPL;
			plotCount = cachedPC;
		}
	}
	if (!plotList || !entryList) return false;

	// 1) 找到目标 plot 在列表里的下标
	int32_t idx = -1;
	for (uint32_t i = 0; i < plotCount; ++i) {
		const char* const e = static_cast<char*>(plotList) + 8u * i;
		const uint32_t px = *reinterpret_cast<const uint32_t*>(e);
		const uint32_t py = *reinterpret_cast<const uint32_t*>(e + 4);
		if (px == static_cast<uint32_t>(plotX) && py == static_cast<uint32_t>(plotY)) {
			idx = static_cast<int32_t>(i);
			break;
		}
	}
	if (idx < 0) return false;

	// 2) 找到哪个 cell 的哪个象限区间包含它
	//
	// 【关键】表里有 6468 条，而全图只有 968 个 plot —— 平均每个 plot 被 6.7 个 cell
	// 引用。原因是 BuildCellPlotLists 用带 10% 容差的包围盒判定归属，边缘 plot
	// 会同时落进相邻好几个 cell。所以不能取第一个匹配，必须挑「主归属」那个。
	//
	// 主归属用几何关系定：cell = (plot - 1) / 2（由实测 domain 反推，
	// plot 36->cell 17、37->cell 18、plot y 6->2 / 8->3 全部吻合）。
	void* const mgr = static_cast<char*>(updateGrid) + kOffUpdateGridToCellMgr;
	const uint32_t w = *reinterpret_cast<const uint32_t*>(mgr);
	if (w == 0 || w > 4096) return false;
	// 由实测标注反推：cell(18,2) 覆盖 plot 36~37 × 3~4，
	// 即 cellX = plotX/2、cellY = (plotY+1)/2（y 方向比 x 多半格，源于六边形行偏移）。
	const int32_t expectX = plotX / 2;
	const int32_t expectY = (plotY + 1) / 2;
	int32_t firstX = -1;
	int32_t firstY = -1;
	for (uint32_t c = 0; c < cellCount; ++c) {
		const char* const ent = static_cast<char*>(entryList) + 32u * c;
		bool hit = false;
		for (int q = 0; q < 4; ++q) {
			const uint32_t start = *reinterpret_cast<const uint32_t*>(ent + 4 * q);
			const uint32_t cnt = *reinterpret_cast<const uint32_t*>(ent + 16 + 4 * q);
			if (cnt != 0 && static_cast<uint32_t>(idx) >= start &&
				static_cast<uint32_t>(idx) < start + cnt) {
				hit = true;
				break;
			}
		}
		if (!hit) continue;
		const int32_t cx = static_cast<int32_t>(c % w);
		const int32_t cy = static_cast<int32_t>(c / w);
		if (cx == expectX && cy == expectY) {
			*outCellX = cx;
			*outCellY = cy;
			return true;
		}
		if (firstX < 0) { firstX = cx; firstY = cy; }
	}
	// 【最终结论】不要再用这张表定位，它不可信。
	// 表的规模是 6468 条 / 968 个 plot（6.7 倍重叠），包围盒带 10% 容差，
	// 同一个 plot 会落进好几个相邻 cell，取「第一个命中」必然偏。
	//
	// 直接按几何关系算，已由实测钉死：
	//   cell(18,4) 实际覆盖 plot 9~10   ->  (9-1)/2=4, (10-1)/2=4
	//   cell(18,3) 实际覆盖 plot 7~8    ->  (7-1)/2=3
	//   cell(18,2) 实际覆盖 plot 5~6    ->  (6-1)/2=2  （这就是"改37,6后37,5变白"的正解）
	//   cellX: plot 36,37 都落在 cell 18 -> 36/2=18, 37/2=18
	(void)firstX;
	(void)firstY;
	const int32_t calcX = (plotX >= 0 ? plotX : 0) / 2;
	const int32_t calcY = (plotY > 0 ? (plotY - 1) : 0) / 2;
	*outCellX = calcX;
	*outCellY = calcY;
	return true;
}

typedef __int64(__fastcall* HillsInitFn)(__int64, __int64, __int64, __int64, __int64);
static HillsInitFn g_origHillsInit = nullptr;
static volatile long g_hillsDumped = 0;

// 【捕获而非引用】Hills pass 是建图期临时对象（vtable slot3 = Release，建图后释放），
// ET 像素缓冲也可能被回收（HookElemInit 同款教训）。所以在 Initialize 里（对象存活时）
// 把类型块 + ET 描述符 + 像素 memcpy 进自有存储；改地形时只读自有副本。
// 所有参数来自运行时官方结构（pass 类型块 / TerrainStyle FlatLayer / artdef 语义），
// 代码里不写死任何 dump 数据；捕获失败时高度路径自动回退 artdef 近似。

static void FreeHillsET(HillsETCopy& e) {
	if (e.pix) { std::free(e.pix); e.pix = nullptr; }
	e.pixBytes = 0;
}

// 权重图副本的生命周期与 ET 像素副本一致：每次 CaptureHillsPass 重跑都会重新 malloc，
// 覆盖前必须先释放，否则每帧泄漏一份（单份上限 4MB）。
static void FreeHillsWeight(HillsTypeCopy& c) {
	if (c.wPix) { std::free(c.wPix); c.wPix = nullptr; }
	c.wBytes = 0;
	c.wStride = 0;
	c.wW = 0;
	c.wH = 0;
}

// 读 48B ET 描述符并拷贝像素。描述符可能在临时内存里，只现场读+拷贝，不缓存指针。
static void CaptureHillsET(HillsETCopy& out, const void* et) {
	FreeHillsET(out);
	out.valid = false;
	out.bh = out.hs = 0; out.stride = out.W = out.H = 0;
	if (!et || !IsReadableRange(et, 48)) return;
	const char* const d = static_cast<const char*>(et);
	out.bh = *reinterpret_cast<const float*>(d + 4);
	out.hs = *reinterpret_cast<const float*>(d + 12);
	void* const pix = *reinterpret_cast<void* const*>(d + 16);
	out.stride = *reinterpret_cast<const unsigned*>(d + 24);
	out.W = *reinterpret_cast<const unsigned*>(d + 36);
	out.H = *reinterpret_cast<const unsigned*>(d + 40);
	out.valid = true;
	if (!pix || out.W == 0 || out.H == 0 || out.W > 4096 || out.H > 4096 || out.stride < out.W) return;
	const size_t n = static_cast<size_t>(out.stride) * out.H;
	if (n > 4u * 1024u * 1024u || !IsReadableRange(pix, n)) return;
	unsigned char* const own = static_cast<unsigned char*>(std::malloc(n));
	if (!own) return;
	std::memcpy(own, pix, n);
	out.pix = own; out.pixBytes = n;
}

// 布局来自 .so TerrainElementPass::Build(0x2096AD4) 反编译（官方权威，不是推测）：
//   pass+40 = 元素数量
//   pass+48 = 记录数组基址，步长 64
//   记录+40 = 元素描述符指针（+4 BaseHeight、+12 HeightScale、+16 像素、+24 stride、+36 W、+40 H）
//   记录+48 = 权重图指针（+0 像素、+8 stride、+20 W、+24 H）
//   pass+160 = E（基高，实测 3.5）
// 之前这里把 pass+56 当数量、pass+64+40t 当记录，读的是错位置。
static void CaptureHillsPass(void* pass) {
	if (!pass || !IsReadableRange(pass, 0x400)) {
		if (g_api) g_api->Log("%s", "[TerrainRebake] HILLS capture: pass unreadable");
		return;
	}
	const unsigned cnt = *reinterpret_cast<const unsigned*>(static_cast<char*>(pass) + 40);
	void* const recBase = *reinterpret_cast<void* const*>(static_cast<char*>(pass) + 48);
	const float elemBase = *reinterpret_cast<const float*>(static_cast<char*>(pass) + 160);
	// 上限必须是 g_hillsTypes 的容量（16），不是 32 —— 下面的循环直接按 cnt 写数组。
	if (cnt == 0 || cnt > kMaxHillsTypes || !recBase || !IsReadableRange(recBase, 64ull * cnt)) {
		if (g_api) g_api->Log("[TerrainRebake] HILLS capture: bad count=%u rec=%p", cnt, recBase);
		return;
	}
	g_hillsElemBase = (elemBase > 0.1f && elemBase < 100.0f) ? elemBase : 3.5f;
	InterlockedExchange(&g_hillsCapturing, 1);
	for (unsigned t = 0; t < kMaxHillsTypes; ++t) {
		FreeHillsET(g_hillsTypes[t].et);
		FreeHillsWeight(g_hillsTypes[t]);
	}
	g_hillsTypeCount = 0;
	for (unsigned t = 0; t < cnt; ++t) {
		const char* const blk = static_cast<const char*>(recBase) + 64ull * t;
		if (!IsReadableRange(blk, 64)) continue;
		HillsTypeCopy& c = g_hillsTypes[t];
		void* const desc = *reinterpret_cast<void* const*>(blk + 40);
		void* const wmap = *reinterpret_cast<void* const*>(blk + 48);
		// 记录本身不带 scale/pivot，只有描述符与权重图；保留字段做展示用
		c.scale = 0.0f;
		c.wmul = 0.0f;
		c.pivot = 0.0f;
		c.baseH = 0.0f;
		c.fnRva = 0;
		CaptureHillsET(c.et, desc);
		// 权重图：+0 像素、+8 stride、+20 W、+24 H（官方 v81 = texel/255）
		FreeHillsWeight(c);   // 覆盖前先释放上一份副本（本函数每帧都可能重跑）
		if (wmap && IsReadableRange(wmap, 32)) {
			void* const wp = *reinterpret_cast<void* const*>(wmap);
			const unsigned ws = *reinterpret_cast<const unsigned*>(static_cast<char*>(wmap) + 8);
			const unsigned ww = *reinterpret_cast<const unsigned*>(static_cast<char*>(wmap) + 20);
			const unsigned wh = *reinterpret_cast<const unsigned*>(static_cast<char*>(wmap) + 24);
			if (wp && ww && wh && ww <= 4096 && wh <= 4096 && ws >= ww) {
				const size_t n = static_cast<size_t>(ws) * wh;
				if (n <= 4u * 1024u * 1024u && IsReadableRange(wp, n)) {
					unsigned char* const own = static_cast<unsigned char*>(std::malloc(n));
					if (own) {
						std::memcpy(own, wp, n);
						c.wPix = own; c.wBytes = n; c.wStride = ws; c.wW = ww; c.wH = wh;
					}
				}
			}
		}
		if (g_api) g_api->Log("[TerrainRebake] HILLS type[%u] desc=%p | ET hs=%.1f/255 bh=%.4f %ux%u pix=%s | wmap %ux%u %s | E=%.2f",
			t, desc, c.et.hs * 255.0f, c.et.bh, c.et.W, c.et.H, c.et.pix ? "copied" : "none",
			c.wW, c.wH, c.wPix ? "copied" : "none", static_cast<double>(elemBase));
	}
	g_hillsTypeCount = cnt;
	InterlockedExchange(&g_hillsCapturing, 0);
	if (g_api) g_api->Log("[TerrainRebake] HILLS captured: pass=%p types=%u", pass, cnt);
}

// FlatLayer ET 数组（TerrainStyle+1336，5×48B）。TerrainStyle 是持久对象，
// 建图时没加载的像素可以在改地形时重试。
static void CaptureFlatET() {
	void* const style = g_terrainStyle;
	if (!style || !IsReadableRange(static_cast<char*>(style) + 1336, 240)) return;
	InterlockedExchange(&g_hillsCapturing, 1);
	for (unsigned i = 0; i < 5; ++i)
		CaptureHillsET(g_flatET[i], static_cast<char*>(style) + 1336 + 48ull * i);
	InterlockedExchange(&g_hillsCapturing, 0);
}

// 【官方权威布局的捕获点】TerrainElementPass::Build(a1=pass, ...)。
// Build 执行时 pass+40（数量）与 pass+48（记录数组）必然有效；
// 之前挂在 HillsInit 上，那时还没填充，只能读到 count=0。
typedef __int64(__fastcall* ElemBuildFn)(__int64, __int64, __int64, __int64);
static ElemBuildFn g_origElemBuild = nullptr;
static volatile long g_elemBuildCaptured = 0;
static __int64 __fastcall Detour_ElemBuild(__int64 self, __int64 a2, __int64 a3, __int64 a4) {
	// 同一个 Build 被多个 pass 实例共用，第一次碰到的可能是空 pass（count=0）。
	// 因此每次调用都尝试，抓到非空就锁定，避免反复拷贝 1MB 像素。
	if (g_elemBuildCaptured == 0) {
		void* const pass = reinterpret_cast<void*>(self);
		if (pass && IsReadableRange(static_cast<char*>(pass) + 40, 16)) {
			const unsigned cnt = *reinterpret_cast<const unsigned*>(static_cast<char*>(pass) + 40);
			void* const rec = *reinterpret_cast<void* const*>(static_cast<char*>(pass) + 48);
			if (cnt > 0 && cnt <= kMaxHillsTypes && rec) {
				CaptureHillsPass(pass);
				if (g_hillsTypeCount > 0) {
					InterlockedExchange(&g_elemBuildCaptured, 1);
					if (g_api) g_api->Log("[TerrainRebake] ElemBuild: pass=%p 捕获成功 types=%u E=%.2f",
						pass, g_hillsTypeCount, static_cast<double>(g_hillsElemBase));
				}
			}
		}
	}
	return g_origElemBuild ? g_origElemBuild(self, a2, a3, a4) : 0;
}static __int64 __fastcall Detour_HillsInit(__int64 a1, __int64 a2, __int64 a3,
		__int64 a4, __int64 a5) {
	const __int64 r = g_origHillsInit ? g_origHillsInit(a1, a2, a3, a4, a5) : 0;
	if (g_api) g_api->Log("[TerrainRebake] HILLS Init: pass=%p", reinterpret_cast<void*>(a1));
	CaptureHillsPass(reinterpret_cast<void*>(a1));
	CaptureFlatET();
	InterlockedExchange(&g_hillsDumped, 0);   // 新地图允许重新 dump
	return r;
}

// ---------------------------------------------------------------------------
// 【建图期取证】HillsPassJob 的 Execute —— 0xC2E2D0（0xE08 字节）
//
// 交接文档把它记成 0xC2E430，那是**函数内偏移**（起点 +0x160）。真起点的双重证据：
//   · tools/rva_to_symbol.exe -dx11 0xC2E2D0 → kind=function，vtable_xref 0x10B16D8；
//   · 0x1410B16E0 那张 job 表里 0xC2E2D0 后面紧跟字符串 "HillsPassJob"。
//
// 为什么值得挂记录点：
//   · Hills pass 只在**建图**跑一次，改地形时对象已释放（本文档 §3.1），
//     建图期这 32×32 高度块是唯一能拿到「引擎真算出来的高度」的机会；
//   · 丘 hex 自身的重心权重 = 1、邻居 = 0 ⇒ W = 1 ⇒ h = u8·hs + bh，
//     于是 (col,row) → h 直接反解出引擎真实采到的 u8，**不需要人工改地形**；
//   · 128B 块描述里带世界↔hex 的 3×2 基与平移（+0..+52），这是把世界坐标
//     还原成引擎 (col,row) 的唯一权威来源 —— 插件现在拿世界坐标当 hex 坐标用，
//     正是 §4.1 映射对不上的根因候选。
//
// 只读：原函数先跑完再抄结果；只取前 kHillsExecDumpMax 个块，其余直通。
// ---------------------------------------------------------------------------
// DX12 侧 0xC3CA40：IDA(ida-6328) 确认是函数起点、size=0xE08，与 DX11 的
// sub_140C2E2D0 完全一致（函数体被重排，字节模式搜不到，但函数本身在）。
constexpr HookInfoExe kTargetHillsExec = {
	HookName("sub_140C2E2D0"),
	HookRva(0xC3CA40) };
typedef __int64(__fastcall* HillsExecFn)(void*, unsigned);
static HillsExecFn g_origHillsExec = nullptr;

static volatile long g_hillsExecSeq = 0;

// 记录世界↔hex 矩阵（全局一份，首次见到就存；后续块只做一致性抽查）。
static void RecordHillsXform(void* pass, unsigned blockIdx) {
	if (!pass || !IsReadableRange(pass, 0x80)) return;
	if (g_hillsMatrixValid > 0) return;             // 已是常量：只存第一份
	const char* const p = static_cast<const char*>(pass);
	const void* const blkArr = *reinterpret_cast<void* const*>(p + 72);
	if (!blkArr || !IsReadableRange(const_cast<void*>(blkArr), 128ull * (blockIdx + 1u))) return;
	const char* const bk = static_cast<const char*>(blkArr) + 128ull * blockIdx;
	const float m[8] = {
		*reinterpret_cast<const float*>(bk + 0x00),   // m00
		*reinterpret_cast<const float*>(bk + 0x10),   // m10
		*reinterpret_cast<const float*>(bk + 0x20),   // m20
		*reinterpret_cast<const float*>(bk + 0x0C),   // tx
		*reinterpret_cast<const float*>(bk + 0x04),   // m01
		*reinterpret_cast<const float*>(bk + 0x14),   // m11
		*reinterpret_cast<const float*>(bk + 0x24),   // m21
		*reinterpret_cast<const float*>(bk + 0x1C) }; // ty
	if (!(std::fabs(m[0]) + std::fabs(m[1]) + std::fabs(m[4]) + std::fabs(m[5]) > 1e-6f)) return;
	std::memcpy(g_hillsMatrix, m, sizeof(g_hillsMatrix));
	InterlockedExchange(&g_hillsMatrixValid, 1);
	if (g_api)
		g_api->Log("[TerrainRebake] HILLS matrix captured @block=%u: m00=%.6f m10=%.6f "
			"m20=%.6f tx=%.6f | m01=%.6f m11=%.6f m21=%.6f ty=%.6f",
			blockIdx, static_cast<double>(m[0]), static_cast<double>(m[1]),
			static_cast<double>(m[2]), static_cast<double>(m[3]),
			static_cast<double>(m[4]), static_cast<double>(m[5]),
			static_cast<double>(m[6]), static_cast<double>(m[7]));
}

static __int64 __fastcall Detour_HillsExec(void* pass, unsigned blockIdx) {
	const __int64 r = g_origHillsExec ? g_origHillsExec(pass, blockIdx) : 0;
	// 只做一件事：抓世界↔hex 矩阵（块描述 +0x00..+0x24）。
	// BuildRefinedCell 的 WorldToHexCube 完全依赖它，缺了就不产出几何。
	RecordHillsXform(pass, blockIdx);
	return r;
}

} // namespace

// 供 dllmain.cpp 的 OnMessage 调用。
static void HandleTerrainRefresh(const void* data, size_t len) {
	int32_t x = -1;
	int32_t y = -1;
	int32_t terrainType = -1;
	int32_t oldTerrainType = -1;
	char typeName[kMaxTypeName] = {};

	if (data && len >= 3 * sizeof(int32_t)) {
		std::memcpy(&x, data, sizeof(x));
		std::memcpy(&y, static_cast<const uint8_t*>(data) + sizeof(x), sizeof(y));
		std::memcpy(&terrainType,
			static_cast<const uint8_t*>(data) + 2 * sizeof(int32_t), sizeof(terrainType));
		// 第 4 个字段是原地形（GameCore 在调用原函数前读的）。
		// 旧版 GameCore 只发 3 个字段，这里保持向后兼容。
		if (len >= 4 * sizeof(int32_t)) {
			std::memcpy(&oldTerrainType,
				static_cast<const uint8_t*>(data) + 3 * sizeof(int32_t),
				sizeof(oldTerrainType));
		}
		const size_t nameOffset = 3 * sizeof(int32_t);
		if (len > nameOffset) {
			const size_t avail = len - nameOffset;
			const size_t copy = avail < (kMaxTypeName - 1) ? avail : (kMaxTypeName - 1);
			std::memcpy(typeName, static_cast<const uint8_t*>(data) + nameOffset, copy);
			typeName[copy] = 0;
		}
	}

	const uintptr_t pContext = g_terrainContextAddr;
	if (!pContext) return;
	void* ctx = reinterpret_cast<void*>(pContext);

	// 先让下一帧的 GetCellRenderData 报一次真实布局（一次就够）。
	g_wantDump = true;

	// 打印「引擎实际用过的 coord 网格」—— 用来判定 plot->cell 的映射是否成立
	if (g_api && (kVerboseLog && g_api->IsDebugLogEnabled())) {
		g_api->Log("[TerrainRebake] coord grid seen: count=%d maxX=%d maxY=%d",
			g_seenCount, g_seenMaxX, g_seenMaxY);
	}
	// UpdateGrid 的网格字段（反汇编 UpdateTerrainEdits 得到的确切偏移）：
	//   +0x1190 m_iGridSize / +0x1194 m_jGridSize / +0x11A4 m_nCoordShift
	//   cell 列数 = m_iGridSize >> m_nCoordShift，行数同理。
	// 若 m_iGridSize=44、shift=1 -> cell 网格 22（plot/2 成立）；
	// 若 m_iGridSize=44、shift=0 -> cell 网格 44（渲染 cell 与 plot 1:1）。
	{
		void* const ug = *reinterpret_cast<void* const*>(
			static_cast<char*>(ctx) + kOffContextToUpdateGrid);
		if (IsReadableRange(ug, 0x11B0)) {
			const int32_t gi = *reinterpret_cast<const int32_t*>(
				static_cast<const char*>(ug) + 0x1190);
			const int32_t gj = *reinterpret_cast<const int32_t*>(
				static_cast<const char*>(ug) + 0x1194);
			const int32_t sh = *reinterpret_cast<const int32_t*>(
				static_cast<const char*>(ug) + 0x11A4);
			g_api->Log("[TerrainRebake] grid: iGridSize=%d jGridSize=%d coordShift=%d "
				"-> cell grid %dx%d",
				gi, gj, sh, gi >> sh, gj >> sh);
		}
	}

	// 用引擎自己建的 quad bbox 映射表定出「目标 plot 属于哪个 cell」，同时把
	// g_plotWorldX/Y 与 g_targetPlotX/Y 填好 —— BuildRefinedCell 的世界→hex 取样
	// 完全依赖这两个世界坐标，所以这一步必须排在登记高度请求之前。
	void* const ug = *reinterpret_cast<void* const*>(static_cast<char*>(ctx) + kOffContextToUpdateGrid);
	int32_t cellX = PlotToCellX(x);
	int32_t cellY = PlotToCellY(y);
	bool exact = false;
	if (ug && IsReadableRange(ug, 0x400)) {
		exact = FindCellForPlot(ug, x, y, &cellX, &cellY);
	}
	// GetCellRenderData 内部是 data + 944*(x + w*y)，完全不做边界检查，
	// 所以这里必须按真实网格取模，否则读到别的格甚至越界。
	NormalizeCellCoord(ug, &cellX, &cellY);
	if (g_api && (kVerboseLog && g_api->IsDebugLogEnabled())) {
		g_api->Log("[TerrainRebake] refresh: plot(%d,%d)->cell(%d,%d) map=%s tType=%d old=%d",
			static_cast<int>(x), static_cast<int>(y),
			static_cast<int>(cellX), static_cast<int>(cellY),
			exact ? "exact" : "approx",
			static_cast<int>(terrainType), static_cast<int>(oldTerrainType));
	}
	// 真正改高度：只登记请求，图形操作留到渲染线程（见 ConsumeHeightEdit）。
	if (terrainType >= 0 && g_heightApplyEnabled) {
		RequestHeightEdit(cellX, cellY, 0.0f, terrainType, oldTerrainType);
	}
}

void TerrainRebake_OnMessage(const char* topic, const void* data, size_t len) {
	if (!topic || std::strcmp(topic, kTopicTerrainRefresh) != 0) return;
	HandleTerrainRefresh(data, len);
}

// ---- m_Blobs 全量 dump（直接用 exe 已加载的官方元素图）----
// PackageFile+0x38 = BLP::Package*
// Package+0x88      = m_Blobs (BLPVector<BlobEntry>, 24B)
//   +0x00 = 数据基址指针, +0x10 = m_nCurrSize
// BlobEntry = 64B: +0x10 storage  +0x20 offset  +0x28 size  +0x30 nameHash
constexpr uintptr_t kRvaLoadPersistent2 = 0;   // 占位，复用已有 hook
static volatile long g_blobsDumped = 0;
static const char* const kBlobsPath =
	"C:\\Users\\Sumcam\\AppData\\Local\\Temp\\terrain_blobs.bin";

// ---- BLP BigData 加载追踪（定位元素图来自哪个 .blp）----
// BLP::BigDataLoader::LoadPersistent(private) 0x76DE20
//   (this, PackageFile* pFile, BigDataRequest* reqs, uint64 n)
// BigDataRequest = 32B { +0 pFile, +8 pBigData, ... }
// BigDataEntry   = 56B
// PackageFile+0x10 -> const wchar_t* 路径
constexpr HookInfoExe kTargetLoadPersistent = {
	HookName("BLP::BigDataLoader::LoadPersistent"),
	HookRva(0x76F3D0) };
typedef void(__fastcall* LoadPersistentFn)(void*, void*, void*, unsigned long long);
static LoadPersistentFn g_origLoadPersistent = nullptr;

static void __fastcall HookLoadPersistent(void* loader, void* pFile, void* reqs,
		unsigned long long n) {
	if (g_origLoadPersistent) g_origLoadPersistent(loader, pFile, reqs, n);
}

// ---- 元素类型表 dump（hook TerrainElementPass::Initialize 入口）----
// a2 里 +428 = 类型表 count，+432 = 类型表指针（400B/项）。
// 目的：拿到"丘陵定义"的 HeightScale/BaseHeight/Dims 与 m_ahHeightData 原始 12 字节，
//       与 SDK 的 2048² DDS 对照，确定官方到底用哪张图、哪一块。
constexpr HookInfoExe kTargetElemInit = {
	HookName("Synthesis::Map::TerrainElementPass::Initialize"),
	HookRva(0xC42370) };
typedef __int64(__fastcall* ElemInitFn)(void*, void*, void*, void*, void*);
static ElemInitFn g_origElemInit = nullptr;
static volatile long g_elemInitDumps = 0;

static __int64 __fastcall HookElemInit(void* a1, void* a2, void* a3, void* a4, void* a5) {
	if (g_api && a2 && IsReadableRange(a2, 0x1C0) && InterlockedCompareExchange(&g_elemInitDumps, 1, 0) == 0) {
		const unsigned cnt = *reinterpret_cast<const unsigned*>(static_cast<char*>(a2) + 428);
		void* const tbl = *reinterpret_cast<void* const*>(static_cast<char*>(a2) + 432);
		if (cnt > 0 && cnt < 4096 && tbl && IsReadableRange(tbl, 400ull * cnt)) {
			FILE* f = nullptr;
			const char* const path = "C:\\Users\\Sumcam\\AppData\\Local\\Temp\\terrain_typedefs.bin";
			if (fopen_s(&f, path, "wb") == 0 && f) {
				const int hdr[4] = { 0x54454454, 1, static_cast<int>(cnt), 400 };
				std::fwrite(hdr, sizeof(hdr), 1, f);
				std::fwrite(tbl, 400, cnt, f);
				std::fclose(f);
				g_api->Log("[TerrainRebake] TYPEDEFS: %s | count=%u", path, cnt);
			}
		}
	}
	const __int64 r = g_origElemInit ? g_origElemInit(a1, a2, a3, a4, a5) : 0;

	// a1 = TerrainElementPass 对象：+56 实例数，+64 实例数组（64B/项），+40 = ET[0]
	if (g_api && a1 && IsReadableRange(a1, 128)) {
		const unsigned n = *reinterpret_cast<const unsigned*>(static_cast<char*>(a1) + 56);
		void* const insts = *reinterpret_cast<void* const*>(static_cast<char*>(a1) + 64);
		if (n > 0 && n < 4096 && insts && IsReadableRange(insts, static_cast<size_t>(n) * 64u)) {
			for (unsigned i = 0; i < n && g_etCount < 64; ++i) {
				const char* const et = *reinterpret_cast<const char* const*>(
					static_cast<const char*>(insts) + static_cast<size_t>(i) * 64u + 40u);
				if (!et || !IsReadableRange(const_cast<char*>(et), 48)) continue;
				// ET[0] 布局（Build 0x140C2C200 实证）：
				//   +4 BaseHeight  +12 HeightScale  +16 pixel  +24 stride  +36 width  +40 height
				const unsigned char* const pix =
					*reinterpret_cast<const unsigned char* const*>(et + 16);
				const unsigned stride = *reinterpret_cast<const unsigned*>(et + 24);
				const unsigned w = *reinterpret_cast<const unsigned*>(et + 36);
				const unsigned h = *reinterpret_cast<const unsigned*>(et + 40);
				const float hs = *reinterpret_cast<const float*>(et + 12);
				const float bh = *reinterpret_cast<const float*>(et + 4);
				if (!pix || w == 0 || h == 0 || w > 4096 || h > 4096 || stride < w) continue;
				if (!IsReadableRange(const_cast<unsigned char*>(pix),
						static_cast<size_t>(stride) * static_cast<size_t>(h))) continue;
				if (hs < 0.0f || hs > 64.0f || bh < -64.0f || bh > 64.0f) continue;
				bool dup = false;
				for (long k = 0; k < g_etCount; ++k)
					if (g_etSrc[k] == pix) { dup = true; break; }
				if (dup) continue;
				// 【必须拷贝】像素来自 BLP 加载缓冲，Initialize 之后会被回收；
				// 缓存裸指针会让改地形时读到全 0（实测 content=-2.52，地形等于没抬）。
				const size_t nbytes = static_cast<size_t>(stride) * static_cast<size_t>(h);
				unsigned char* const own = static_cast<unsigned char*>(std::malloc(nbytes));
				if (!own) continue;
				std::memcpy(own, pix, nbytes);
				const long idx = g_etCount;
				if (idx >= 0 && idx < 64) {
					g_ets[idx].pix = own; g_ets[idx].stride = stride;
					g_ets[idx].w = w; g_ets[idx].h = h;
					g_ets[idx].hs = hs; g_ets[idx].bh = bh;
					g_etSrc[idx] = pix;
					g_etCount = idx + 1;   // 不在此处 Log：Initialize 栈已用 28KB，再格式化易爆栈
				} else {
					std::free(own);
				}
			}
		}
	}
	return r;
}

// 后置 dump：passes 跑完之后，把「元素 pass 的元素记录 / hex 映射 / ET 元数据」
// 和「该 tile 的合成高度网格 / 地形 ID 网格」原文落盘。

// ---------------------------------------------------------------------------
// artdef 语义取证（2026-10-29）
// ---------------------------------------------------------------------------
// 目的：把「改地形后该用哪套 HS/BH/高度图」从「按 hs255 区间猜」换成读官方
//       artdef 解析结果。artdef / 贴图改了，这里自动跟随。
//
// 链路（IDA 反编译 0x1406240D0 / 0x140620180 / 0x140620640 / 0x14061E890 逐指令）：
//   sub_1406240D0(a1 = TerrainStyle 对象)      ← 解析 Terrains.artdef / TerrainStyle.artdef
//     ├─ sub_140620180(a1 + 1336)  FlatLayer   → 5 个 88B 元素槽位（Grass/Plains/Desert/Tundra/Snow）
//     ├─ sub_140620640(a1)         HillsLayer  → HillElement 88B + 5 个 High*Height(float)
//     ├─ sub_14061F570(a1 + 216)   MountainLayer
//     ├─ sub_14061F3E0(a1 + 808)   DesertHillsLayer
//     └─ sub_14061E890(out88, ..., name)       ← 按 artdef 名字取元素
//
// 88B 元素结构（sub_14061E890 填充）：
//   +0/+8/+16   3 个 BlobEntry 指针 ← TerrainElementPackageEntry +0x48（m_ahHeightData[3]）
//   +24/+32/+40 3 个 BlobEntry 指针 ← +0x54
//   +48/+56/+64 3 个 BlobEntry 指针 ← +0x60
//   +72         8 字节（来自 PackageEntry +0x84）
//   +80         HeightScale = *(float*)(PackageEntry + 0x7C) / 255
//   +84         BaseHeight  = *(float*)(PackageEntry + 0x80)
// BlobEntry（BLP，64B）：+0x10 storage  +0x20 offset  +0x28 size
//
// 另 hook GenerateElementSetStructure（0x140C43E80）：ElementSetParams+16 = 864B 元素定义数组，
//   每条 +0x48 = m_ahHeightData[3]，+752/+800/+832 = ET0/ET1/ET2 模板 —— 与上面的 blob 指针互相印证。
constexpr HookInfoExe kTargetFindElemByName = {
	HookName("sub_14061ECE0"),
	HookRva(0x620850) };
constexpr HookInfoExe kTargetSetupTerrainStyle = {
	HookName("sub_140624520"),
	HookRva(0x626090) };
constexpr HookInfoExe kTargetGenElemSet = {
	HookName("Synthesis::Structure::GenerateElementSetStructure"),
	HookRva(0xC524A0) };SetStructure
// "Standard Hills" pass（job 名 "HillsPassJob"，vtable 0xFFD508）：
//   slot1 = Initialize 0xC324F0，slot4 = Build 0xC2A620。
//   两个 RVA 均经 rva_to_symbol -dx11 核验（vtable_xrefs [0xFFD508:0x8] / [0xFFD508:0x20]），
//   并与 IDA ida-21004 的 vtable 槽位逐字对照。函数无符号名（sub_），只作 RVA 兜底。
//   注意：SetupMapPasses 起点 0x625E00 在 symdb 中 not found，不可用于 hook。
// DX12 侧 0xC3A810：DX11 前 32 字节在 DX12 唯一命中。
constexpr HookInfoExe kTargetElemBuild = {
	HookName("Synthesis::Map::TerrainElementPass::Build"),
	HookRva(0xC3A810) };
constexpr HookInfoExe kTargetHillsInit = {
	HookName("Synthesis::Map::TerrainElementPass::Initialize"),
	HookRva(0xC42370) };   // 与 kTargetElemInit 同一函数（Initialize）

typedef void* (__fastcall* FindElemByNameFn)(void*, void*, void*, const char*, int);
static FindElemByNameFn g_origFindElemByName = nullptr;

typedef __int64(__fastcall* SetupTerrainStyleFn)(__int64, __int64);
static SetupTerrainStyleFn g_origSetupTerrainStyle = nullptr;

typedef __int64(__fastcall* GenElemSetFn)(__int64, __int64, __int64, __int64, __int64,
	__int64, __int64);
static GenElemSetFn g_origGenElemSet = nullptr;

// g_terrainStyle 定义在文件前半段（SubmitHeightEditCellDesc 需要它）
static volatile long g_styleDumps = 0;
static volatile long g_elemSemCount = 0;
static volatile long g_genElemSetCount = 0;

// ElemSemantic 定义见文件开头（SubmitHeightEditCellDesc 需要读它的字段）
static ElemSemantic g_elemSem[32];

// 元素定义本体（TerrainElementPackageEntry，864B）的查找函数。
// 0x14070F6A0 = AssetObjects::ValueSet::FindBLPEntry(ValueSet*, const char*)
// 0x1407691F0 = BLP::LibraryAssetEntry::FindPackageEntry()
// sub_14061E890 内部就是这两个调用；88B 槽位只是它的摘要，
// 图集块位置/UV 都在 864B 里，所以这里复制它的一次查找把原文落盘。
constexpr HookInfoExe kTargetFindBLPEntryVS = {
	HookName("AssetObjects::ValueSet::FindBLPEntry"),
	HookRva(0x711FB0) };
constexpr HookInfoExe kTargetFindPackageEntry = {
	HookName("BLP::LibraryAssetEntry::FindPackageEntry"),
	HookRva(0x76B5C0) };
typedef void* (__fastcall* FindBLPEntryVSFn)(void*, const char*);
typedef void* (__fastcall* FindPackageEntryFn)(void*);
static FindBLPEntryVSFn g_findBLPEntryVS = nullptr;
static FindPackageEntryFn g_findPackageEntry = nullptr;

// sub_14061E890 返回后记录：名字 + 88B + 9 个 blob 指针
static void RecordElemSemantic(void* out88, const char* name, int flag, void* valueSet) {
	if (!out88 || !IsReadableRange(out88, 88)) return;
	const long n = InterlockedIncrement(&g_elemSemCount);
	if (n > 32) return;
	ElemSemantic& s = g_elemSem[n - 1];
	std::memset(&s, 0, sizeof(s));
	if (name && IsReadableRange(name, 4)) {
		size_t i = 0;
		for (; i + 1 < sizeof(s.name) && name[i]; ++i) s.name[i] = name[i];
		s.name[i] = 0;
	}
	std::memcpy(s.raw, out88, 88);
	for (int i = 0; i < 9; ++i) {
		s.blob[i] = *reinterpret_cast<void* const*>(static_cast<char*>(out88) + 8 * i);
		if (s.blob[i] && IsReadableRange(s.blob[i], 64)) {
			s.blobSize[i] = *reinterpret_cast<const unsigned*>(
				static_cast<char*>(s.blob[i]) + 0x28);
		}
	}
	s.hs = *reinterpret_cast<const float*>(static_cast<char*>(out88) + 80);
	s.bh = *reinterpret_cast<const float*>(static_cast<char*>(out88) + 84);
	s.flag = flag;

	FILE* fd = nullptr;
	if (fopen_s(&fd, "C:\\Users\\Sumcam\\AppData\\Local\\Temp\\terrain_elem_semantics.txt", "a") == 0 && fd) {
		std::fprintf(fd, "[%ld] name=%s flag=%d hs=%.6f hs255=%.3f bh=%.6f\n",
			n, s.name, flag, static_cast<double>(s.hs),
			static_cast<double>(s.hs) * 255.0, static_cast<double>(s.bh));
		std::fclose(fd);
	}

	// 元素定义本体：sub_14061E890 内部就是 (FindBLPEntry → FindPackageEntry)，
	// 这里用同样两个函数再查一次，把 864B 原文落盘（+0x48 起的索引、+0x7C/+0x80 的 HS/BH、
	// 以及图集块位置都在这 864B 里）。
	if (g_findBLPEntryVS && g_findPackageEntry && valueSet && name &&
			IsReadableRange(valueSet, 32)) {
		void* const be = g_findBLPEntryVS(static_cast<char*>(valueSet) + 24, name);
		if (be && IsReadableRange(be, 0x40)) {
			void* const pe = g_findPackageEntry(be);
			if (pe && IsReadableRange(pe, 864)) {
				char pkgPath[256] = {};
				std::snprintf(pkgPath, sizeof(pkgPath),
					"C:\\Users\\Sumcam\\AppData\\Local\\Temp\\terrain_elem_pkg_%ld.bin", n);
				FILE* pf = nullptr;
				if (fopen_s(&pf, pkgPath, "wb") == 0 && pf) {
					const uint32_t ph[4] = { 0x474B5045u, 1u, 864u, 0u };
					std::fwrite(ph, sizeof(ph), 1, pf);
					std::fwrite(pe, 1, 864, pf);
					std::fclose(pf);
				}
			}
		}
	}
}

static void* __fastcall Detour_FindElemByName(void* out88, void* a2, void* a3,
		const char* name, int flag) {
	return g_origFindElemByName ? g_origFindElemByName(out88, a2, a3, name, flag) : nullptr;
}

static __int64 __fastcall Detour_SetupTerrainStyle(__int64 a1, __int64 a2) {
	const __int64 r = g_origSetupTerrainStyle ? g_origSetupTerrainStyle(a1, a2) : 0;
	// 只记录 TerrainStyle 基址：BuildRefinedCell 要读 TerrainStyle+48 的 High*Height。
	// 任务链里"地形样式基址"就靠这一步。
	if (a1) g_terrainStyle = reinterpret_cast<void*>(a1);
	return r;
}

static __int64 __fastcall Detour_GenElemSet(__int64 a1, __int64 a2, __int64 a3,
		__int64 a4, __int64 a5, __int64 a6, __int64 a7) {
	return g_origGenElemSet ? g_origGenElemSet(a1, a2, a3, a4, a5, a6, a7) : 0;
}

// ---------------------------------------------------------------------------
// "Standard Hills" pass 取证（2026-11-19）
// ---------------------------------------------------------------------------
// 机制（HillsPassJob Execute 0x140C2E430 逐字反编译）：
//   pass+56 = 类型数（本局实测 8），pass+64 起每类 40B：
//     +0 scale  +4 wmul  +8 pivot  +12 baseH  +16 ET*  +24 ctx  +32 谓词fn
//   ET 描述符 48B：+4 bh  +12 hs  +16 pix  +24 stride  +36 W  +40 H
//   高度 = Σ_k w[k]·(u8_k·hs + bh)，u8 按世界坐标取模平铺采样，
//   再用 pivot 广义 smoothstep 把权重 w 重映射后与旧高度混合。
//   地形对参数 scale=0.25 wmul=0.5/1.0 pivot=0.5（SetupMapPasses 0x140625E00 构造）。
// ET 描述符数组另挂在 TerrainStyle+1336（FlatLayer 前 240B = 5×48B，
//   sub_140620180 写材质到 FlatLayer+240 = 绝对 +1576、元素到 +336 = 绝对 +1672，
//   与 §2.2 实测吻合；SetupMapPasses 的门控 *(+1352) = desc0+16 = pix 指针）。
// 按名字取 artdef 元素（供高度计算用的语义键）
static const ElemSemantic* FindElemSemantic(const char* name) {
	for (long i = 0; i < g_elemSemCount && i < 32; ++i) {
		if (std::strcmp(g_elemSem[i].name, name) == 0) return &g_elemSem[i];
	}
	return nullptr;
}

// 地形类型 -> StandardFlat 的 artdef 元素名。
// 依据 Terrains.artdef 的 TerrainSubType.XrefName：
//   GRASS->Grass, PLAINS->Plains, DESERT->Desert, TUNDRA->Tundra, SNOW->Snow
static const char* ElemNameForTerrain(int32_t t) {
	switch (t) {
	case 0: case 1: return "GrasslandElement";
	case 3: case 4: return "PlainsElement";
	case 6: case 7: return "DesertElement";
	case 9: case 10: return "TundraElement";
	case 12: case 13: return "SnowElement";
	default: return nullptr;
	}
}

// 改地形时打印「artdef 语义值 vs 当前 ET」，一次跑就能核对映射是否成立。
// 88B 槽位：+80 = m_fBaseHeight/255，+84 = m_fHeightScale 原值，+72 = m_i2Dims。

void TerrainRebake_Init(HookAPI* api) {
	if (!api) return;
	g_api = api;
	g_exeBase = 0;
	g_getCellRenderData = nullptr;
	g_rebakeCache = nullptr;
	g_terrainBakeUpdate = nullptr;

	HookImageInfo imageInfo{};
	imageInfo.structSize = sizeof(imageInfo);
	const HookImageId image = HookCurrentExeImage(api);
	if (image == kHookImageInvalid) {
		api->Log("%s", "[TerrainRebake] exe image unresolved - module disabled");
		return;
	}
	if (api->GetImageInfo(image, &imageInfo)) {
		g_exeBase = imageInfo.base;
	}

	// -----------------------------------------------------------------------
	// 前置完整性检查：**装任何钩子之前**确认核心目标全部可解析
	// -----------------------------------------------------------------------
	// 为什么必须前置：HookAPI 没有提供"摘掉已装 detour"的入口（Loader 在插件卸载时
	// 按 owner 统一处理），所以一旦装了一半再想回滚是做不到的。半装状态下有些格被
	// 改了、有些没改，比完全不启用更难排查。
	//
	// 核心项：GetCellRenderData（唯一入口）+ CreateVB + CreateIB（顶点/索引副本来源）。
	// 这三项任何一项拿不到，重建路径就必然走不通。
	{
		void* const probeCrd = ResolveExeFn(api, kTargetGetCellRenderData, "GetCellRenderData");
		void* const probeCvb = ResolveExeFn(api, kTargetCreateVB, "CreateVB");
		void* const probeCib = ResolveExeFn(api, kTargetCreateIB, "CreateIB");
		if (!probeCrd || !probeCvb || !probeCib) {
			api->Log("[TerrainRebake] 核心目标不全（gCRD=%p createVB=%p createIB=%p）——"
				"整个模块不启用，避免装一半后无法回滚",
				probeCrd, probeCvb, probeCib);
			g_api = nullptr;
			return;
		}
	}

	void* gcrdTarget = ResolveExeFn(api, kTargetGetCellRenderData, "GetCellRenderData");
	void* gcrdOriginal = nullptr;
	if (gcrdTarget && api->InstallHook(gcrdTarget,
			reinterpret_cast<void*>(&Detour_GetCellRenderData), &gcrdOriginal)) {
		g_origGetCellRenderData = reinterpret_cast<GetCellRenderDataFn>(gcrdOriginal);
		}
	// 拦 ProcessUpdates：用来把目标格塞进「这一帧要重画」的列表。
	void* puTarget = ResolveExeFn(api, kTargetProcessUpdates, "ProcessUpdates");
	void* puOriginal = nullptr;
	if (puTarget && api->InstallHook(puTarget,
			reinterpret_cast<void*>(&Detour_ProcessUpdates), &puOriginal)) {
		g_origProcessUpdates = reinterpret_cast<ProcessUpdatesFn>(puOriginal);
		}
	g_getCellRenderData = g_origGetCellRenderData;
	g_rebakeCache = reinterpret_cast<RebakeCacheFn>(
		ResolveExeFn(api, kTargetRebakeCache, "RebakeCache"));
	g_terrainBakeUpdate = reinterpret_cast<TerrainBakeUpdateFn>(
		ResolveExeFn(api, kTargetTerrainBakeUpdate, "TerrainBakeUpdate"));
	// -----------------------------------------------------------------------
	// .data 全局：SymbolMatch 只索引 .pdata，.data 的旧 RVA 一律返回 0，
	// 所以必须用 AOB 现算（三个槽的 AOB 都在旧新版上验证过唯一、解出同一目标）。
	// -----------------------------------------------------------------------
	// 解不出就是 nullptr，绝不再回退到"未校验的旧 RVA"—— 那样调用方会拿到一个
	// 看似有效、实际指向别处的地址，紧接着解引用就崩。功能整体降级比误用地址更安全。
	g_terrainContextAddr = reinterpret_cast<uintptr_t>(
		ResolveDataByAob(api, image, kAob_TerrainContext, 1));
	g_vbListAddr = reinterpret_cast<uintptr_t>(
		ResolveDataByAob(api, image, kAob_VBList, 2));   // index=2 = VB（1 是 IB）
	g_vertexSizes = reinterpret_cast<const unsigned*>(
		ResolveDataByAob(api, image, kAob_VertexSizes, 1));
	// 高度重建要交给引擎释放缓冲区，必须用 exe 自己的对齐分配器
	// （本 DLL 是 /MT 静态 CRT，Platform::Free 走的是 exe 的 _aligned_free）。
	// 这是 .text 函数，下面统一走 ResolveByRva。
	// -----------------------------------------------------------------------
	// 【必须走 ResolveByRva，不能用 ExeData】
	//
	// ExeData(rva) = g_exeBase + rva，完全不经过 SymbolMatch 校正。
	// 它只适合【当前版本就是 sidecar 那一版】的情况；一旦游戏更新，
	// 这些常量会静默指向别的函数 —— 不会有任何日志，调用时就崩。
	//
	// 全局数据（m_VBList / m_TerrainContext / g_VertexSizes）是另一回事：
	// SymbolMatch 只索引 .pdata（代码），.data 的 RVA 它一律返回 0，
	// 所以那几个必须用 AOB 现算（见 kAob_* 与上面的 ResolveDataByAob 调用）。
	//
	// 下面全部是 .text 里的函数，改走 ResolveByRva 由 Loader 做跨版本校正；
	// 解析失败就是 nullptr，调用点自带空判断（fail-closed）。
	// -----------------------------------------------------------------------
	// 这几个是"取函数指针但不装 hook"的场景，且没有 DX12 变体差异需求
	// （只在 DX11 路径用到 / 或两个变体 RVA 恰好一致），走 ResolveByRva 即可。
	auto resolveFn = [api, image](uintptr_t rva) -> void* {
		if (!api || image == kHookImageInvalid || !rva) return nullptr;
		return api->ResolveByRva(image, rva);
	};
	// 注意：0x140951870 已被其他补丁登记（InstallHook 会返回
	// "overlaps a registered patch"），所以这里不装 hook，直接取函数指针。
	if (g_api && (kVerboseLog && g_api->IsDebugLogEnabled())) {
		g_api->Log("[TerrainRebake] LockAndFillStaticVB = %p (direct, no hook)",
			resolveFn(kRvaLockAndFillStaticVB));
	}
	g_hexWeights = reinterpret_cast<HexWeightsFn>(resolveFn(kRvaHexWeights));
	{
		// 0xC32250：挂追踪钩子（只记前 12 次），插件自己走原函数不被计数。
		void* const hrTarget = resolveFn(kRvaHexRoundScaled);
		void* hrOrig = nullptr;
		if (hrTarget && api->InstallHook(hrTarget,
				reinterpret_cast<void*>(&Detour_HexRoundScaled), &hrOrig)) {
			g_origHexRoundScaled = reinterpret_cast<HexRoundScaledFn>(hrOrig);
			g_hexRoundScaled = g_origHexRoundScaled;
			api->Log("[TerrainRebake] HexRoundScaled traced at %p (orig=%p)", hrTarget, hrOrig);
		} else {
			g_hexRoundScaled = reinterpret_cast<HexRoundScaledFn>(hrTarget);
			api->Log("[TerrainRebake] HexRoundScaled = %p (no trace)", hrTarget);
		}
	}
	if (g_api) {
		g_api->Log("[TerrainRebake] HEXFN hexWeights=%p exeBase=%p rvaW=0x%X",
			reinterpret_cast<void*>(g_hexWeights),
			reinterpret_cast<void*>(g_exeBase),
			static_cast<unsigned>(kRvaHexWeights));
	}
	g_getWorldHeight = reinterpret_cast<GetWorldHeightFn>(resolveFn(kRvaGetWorldHeight));
	g_rawLockFill = reinterpret_cast<RawLockFillFn>(resolveFn(kRvaLockAndFillStaticVB));
	g_lockAndFillVB = reinterpret_cast<LockAndFillVBFn>(resolveFn(kRvaLockAndFillStaticVB));
	g_lockDynamicVB = reinterpret_cast<LockDynamicVBfn>(resolveFn(kRvaLockDynamicVB));
	g_unlockVB = reinterpret_cast<UnlockVBfn>(resolveFn(kRvaUnlockVB));
	g_addRefVB = reinterpret_cast<AddRefVBfn>(resolveFn(kRvaAddRefVB));
	g_releaseVB = reinterpret_cast<ReleaseVBfn>(resolveFn(kRvaReleaseVB));
	// 地形顶点只在创建那一刻存在（之后 IMMUTABLE 且无 CPU 镜像），在这里抓副本。
	// 抓 1 单位分辨率 float 高度场（只读缓存，纯转发）
	{
		void* vwTarget = ResolveExeFn(api, kTargetVertexWriter, "VertexWriter");
		void* vwOriginal = nullptr;
		if (vwTarget && api->InstallHook(vwTarget,
				reinterpret_cast<void*>(&Detour_VertexWriter), &vwOriginal)) {
			g_origVertexWriter = reinterpret_cast<VertexWriterFn>(vwOriginal);
			if (api->IsDebugLogEnabled()) {
				api->Log("[TerrainRebake] VertexWriter hooked at %p", vwTarget);
		}
		} else if (api->IsDebugLogEnabled()) {
			api->Log("%s", "[TerrainRebake] VertexWriter hook FAILED (overlap?)");
		}
	}
	void* lpTarget = ResolveExeFn(api, kTargetLoadPersistent, "LoadPersistent");
	if (lpTarget) {
		void* lpOriginal = nullptr;
		if (api->InstallHook(lpTarget, reinterpret_cast<void*>(&HookLoadPersistent), &lpOriginal)) {
			g_origLoadPersistent = reinterpret_cast<LoadPersistentFn>(lpOriginal);
			api->Log("[TerrainRebake] LoadPersistent hooked at %p", lpTarget);
		}
	}
	void* eiTarget = ResolveExeFn(api, kTargetElemInit, "ElemInit");
	if (eiTarget) {
		void* eiOriginal = nullptr;
		if (api->InstallHook(eiTarget, reinterpret_cast<void*>(&HookElemInit), &eiOriginal)) {
			g_origElemInit = reinterpret_cast<ElemInitFn>(eiOriginal);
			api->Log("[TerrainRebake] ElemInit hooked at %p", eiTarget);
		}
	}
	// artdef 语义链路：TerrainStyle 解析 → 元素 88B 槽位；元素集生成 → 864B 定义
	{
		g_findBLPEntryVS = reinterpret_cast<FindBLPEntryVSFn>(
			ResolveExeFn(api, kTargetFindBLPEntryVS, "FindBLPEntry"));
		g_findPackageEntry = reinterpret_cast<FindPackageEntryFn>(
			ResolveExeFn(api, kTargetFindPackageEntry, "FindPackageEntry"));
		void* feTarget = ResolveExeFn(api, kTargetFindElemByName, "FindElemByName");
		if (feTarget) {
			void* feOriginal = nullptr;
			if (api->InstallHook(feTarget, reinterpret_cast<void*>(&Detour_FindElemByName), &feOriginal)) {
				g_origFindElemByName = reinterpret_cast<FindElemByNameFn>(feOriginal);
				api->Log("[TerrainRebake] FindElemByName hooked at %p", feTarget);
			}
		}
		void* tsTarget = ResolveExeFn(api, kTargetSetupTerrainStyle, "SetupTerrainStyle");
		if (tsTarget) {
			void* tsOriginal = nullptr;
			if (api->InstallHook(tsTarget, reinterpret_cast<void*>(&Detour_SetupTerrainStyle), &tsOriginal)) {
				g_origSetupTerrainStyle = reinterpret_cast<SetupTerrainStyleFn>(tsOriginal);
				api->Log("[TerrainRebake] SetupTerrainStyle hooked at %p", tsTarget);
			}
		}
		void* gesTarget = ResolveExeFn(api, kTargetGenElemSet, "GenElemSet");
		if (gesTarget) {
			void* gesOriginal = nullptr;
			if (api->InstallHook(gesTarget, reinterpret_cast<void*>(&Detour_GenElemSet), &gesOriginal)) {
				g_origGenElemSet = reinterpret_cast<GenElemSetFn>(gesOriginal);
				api->Log("[TerrainRebake] GenElemSet hooked at %p", gesTarget);
			}
		}
		// TerrainElementPass::Build：此时 pass 已填充，是唯一可靠的捕获点
		void* ebTarget = ResolveExeFn(api, kTargetElemBuild, "ElemBuild");
		if (ebTarget) {
			void* ebOriginal = nullptr;
			if (api->InstallHook(ebTarget, reinterpret_cast<void*>(&Detour_ElemBuild), &ebOriginal)) {
				g_origElemBuild = reinterpret_cast<ElemBuildFn>(ebOriginal);
				api->Log("[TerrainRebake] ElemBuild hooked at %p", ebTarget);
			}
		}		// "Standard Hills" pass Initialize：只存 pass 指针，改地形时一次性抓类型块/ET
		void* hiTarget = ResolveExeFn(api, kTargetHillsInit, "HillsInit");
		if (hiTarget) {
			void* hiOriginal = nullptr;
			if (api->InstallHook(hiTarget, reinterpret_cast<void*>(&Detour_HillsInit), &hiOriginal)) {
				g_origHillsInit = reinterpret_cast<HillsInitFn>(hiOriginal);
				api->Log("[TerrainRebake] HillsInit hooked at %p", hiTarget);
			}
		}
		// Hills Execute（0xC2E2D0）：建图期取证，只读。交接文档写的 0xC2E430 是函数内偏移。
		void* heTarget = ResolveExeFn(api, kTargetHillsExec, "HillsExec");
		if (heTarget) {
			void* heOriginal = nullptr;
			if (api->InstallHook(heTarget, reinterpret_cast<void*>(&Detour_HillsExec), &heOriginal)) {
				g_origHillsExec = reinterpret_cast<HillsExecFn>(heOriginal);
				api->Log("[TerrainRebake] HillsExec hooked at %p", heTarget);
			} else {
				api->Log("[TerrainRebake] HillsExec hook REJECTED at %p (overlap/lease)", heTarget);
			}
		} else {
			api->Log("[TerrainRebake] HillsExec RVA 0x%X unresolved - capture disabled",
				static_cast<unsigned>(kRvaHillsExec));
		}
	}
	void* cvbTarget = ResolveExeFn(api, kTargetCreateVB, "CreateVB");
	void* cvbOriginal = nullptr;
	if (cvbTarget && api->InstallHook(cvbTarget,
			reinterpret_cast<void*>(&Detour_CreateVB), &cvbOriginal)) {
		g_origCreateVB = reinterpret_cast<CreateVBFn>(cvbOriginal);
		}
	void* cibTarget = ResolveExeFn(api, kTargetCreateIB, "CreateIB");
	void* cibOriginal = nullptr;
	if (cibTarget && api->InstallHook(cibTarget,
			reinterpret_cast<void*>(&Detour_CreateIB), &cibOriginal)) {
		g_origCreateIB = reinterpret_cast<CreateIBFn>(cibOriginal);
		}

	api->Log("[TerrainRebake] ready (height edit + cell refit); listening for %s "
		"[gCRD=%p bakeUpdate=%p processUpdates=%p base=%p]",
		kTopicTerrainRefresh,
		reinterpret_cast<void*>(g_getCellRenderData),
		reinterpret_cast<void*>(g_terrainBakeUpdate),
		reinterpret_cast<void*>(g_origProcessUpdates),
		reinterpret_cast<void*>(g_exeBase));
}

// 注意：这里**不摘 detour**，因为 HookAPI 没有提供这个入口 —— Loader 在插件卸载时
// 按 owner 统一处理（PluginRegistry 的 RemovePluginHooks）。所以"装到一半再回滚"
// 这条路走不通，完整性必须在**安装之前**判掉：见 Init 开头的前置解析。
void TerrainRebake_Shutdown() {
	g_origHillsInit = nullptr;
	g_origHillsExec = nullptr;
	for (unsigned t = 0; t < kMaxHillsTypes; ++t) {
		FreeHillsET(g_hillsTypes[t].et);
		FreeHillsWeight(g_hillsTypes[t]);
	}
	for (unsigned i = 0; i < 5; ++i) FreeHillsET(g_flatET[i]);
	g_hillsTypeCount = 0;
	g_getCellRenderData = nullptr;
	g_rebakeCache = nullptr;
	g_terrainBakeUpdate = nullptr;
	g_exeBase = 0;
	g_api = nullptr;
}
