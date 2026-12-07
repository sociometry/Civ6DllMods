# 交接文档：文明6形态键（Morph Target）动画 —— 运行时播放

> 生成时间：2026-11-20
> 工作目录：`E:\WorkSpace\Civ6\Civ6DllMods`
> 本文档供新对话接手，读完即可继续，无需回溯上文。
>
> 姊妹文档：`docs/analysis/MORPH_TARGET_ANIMATION_ANALYSIS.md`（完整调研过程与证据链，含已被更正的早期结论）
> 着色器产物：`docs/analysis/shader_dump/`

---

## 一、任务与边界

### 1.1 目标

让**形态键（Morph Target / Shape Key）动画在《文明6》运行时真正播放**。

现象：模型能带形态键导入（资产管线不报错），但游戏里形态键不参与变形。

### 1.2 边界（重要）

| 归属 | 内容 |
| --- | --- |
| **用户负责（不在本任务范围）** | 资产侧：把 morph delta、以及把形态键动画写成 **vector track**，导出成 FGX/BLP。用户明确表示"这点你不用担心" |
| **本任务负责** | 运行时：让 vector track 里的权重被求值，并驱动顶点变形 |

### 1.3 用户已明确的技术选择

* 形态键动画数据放在 **vector track**（Granny 的 `track_group` 里 `Flags & 0x8` 的 morph 组）
* 方案选 **路线 D**：GPU 侧混合（StructuredBuffer + SRV + 改 shader）
* 路线 C（CPU 侧算好顶点写回 VB，不改 shader）可行但**不采用**

---

## 二、环境

### 2.1 当前 IDA 实例（每次重启都会变，开工先 `instance_list`）

| instance_id | 模块 | base_addr |
| --- | --- | --- |
| `ida-21004` | `CivilizationVI.exe`（DX11） | `0x140000000` |
| `ida-1968` | `CivilizationVI_DX12.exe` | `0x140000000` |
| `ida-22416` | `GameCore_XP2_FinalRelease.dll` | `0x178EC0000` |

**ToolHost（`Civ6ToolHost_Win64_DX11_Release.dll`）当前未挂载。** 上一轮曾用 `ida-37668`，已失效。

### 2.2 符号工具的能力边界（务必先看）

`tools/rva_to_symbol.exe`：

| 映像 | 可用性 |
| --- | --- |
| `-gamecore` | ✅ 正常（如 `0x943110` → `GameEffects::ModifierSystem::AddModifierDefinition`） |
| `-dx11` | ⚠️ **查不到本项目需要的这些内部函数**（`LoadVertexBufferCallback` / `CreateVBAtHandle` / `RenderSurface` 等全部 `not found`） |
| `-dx12` | 未验证 |

**含义**：Civ6 渲染层的这些函数不在 symdb 里，无法通过符号名绑定，只能：
1. 在 IDA 里按 **demangled 名字**定位（`func_query` filter）
2. 或在插件里用 **AOB 特征码**（参考 `tools/aobgen.py`）

### 2.3 目标文件指纹

| 文件 | 大小 | MD5 |
| --- | --- | --- |
| `ShaderAutoGen_Windows_DX11_FinalRelease.bs` | 4,507,029 | `dbefb8fe5355f4309f6e5e8fe0a4ed4c` |
| `ShaderAutoGen_Windows_DX12_FinalRelease.bs` | 10,630,231 | 未测 |

---

## 三、⚠ 最重要：旧 RVA 全部失效

**上一轮（2026-10-23）记录的所有 RVA 基于旧构建，当前 exe 已重建，地址全部偏移。**

函数**大小完全一致**（说明代码逻辑没变，只是重排），但偏移量**不统一**，因此：

> **禁止按「旧 RVA + 固定偏移」推算新地址。必须按名字重新定位。**

### 3.1 新旧对照（可直接用来判断是否拿错文档）

| 函数 | 旧 RVA | 新 RVA | 差 |
| --- | --- | --- | --- |
| `LibraryHelpers::LoadVertexBufferCallback` | `0xA3AF40` | **`0xA3B860`** | +0x920 |
| `LibraryHelpers::LoadStructuredBufferCallback` | `0xA3AD10` | **`0xA3B630`** | +0x920 |
| `LibraryHelpers::LoadIndexBufferCallback` | `0xA3AA40` | **`0xA3B360`** | +0x920 |
| `Graphics::_INTERNAL::CreateVBAtHandle` | `0x948D40` | **`0x948D70`** | +0x30 |
| `Graphics::Renderer::CreateVB` | `0x948CB0` | **`0x948CE0`** | +0x30 |
| `Graphics::CreateStructuredBufferAtHandle` | `0x946B20` | **`0x946B50`** | +0x30 |
| `FGXModel::ModelTemplateBuilder::BuildModelTemplate` | `0xF18E00` | **`0xF186B0`** | −0x750 |
| `Graphics::_INTERNAL::RenderSurface` | `0x957970` | **`0x9579A0`** | +0x30 |
| `Graphics::_INTERNAL::SetVbIb` | `0x95C130` | **`0x95BD30`** | −0x400 |
| `ModelAnimationSetSampler::Sample` | `0x7C62C0` | **`0x7C5C30`** | −0x690 |
| `ModelAnimationSetSampler::AccumulateModelAnimations` | `0x7C5DC0` | **`0x7C5730`** | −0x690 |
| `granny::FindTrackGroupForModel` | `0xE5FE60` | **`0xE5FED0`** | +0x70 |
| `granny::FindVectorTrack` | `0xE5E8A0` | **`0xE5E910`** | +0x70 |
| `Granny::VectorTrack::Evaluate` | `0xF1B3C0` | **`0xF1AC40`** | −0x780 |
| `granny::BuildWorldPose` | `0xE7A4B0` | **`0xE7A520`** | +0x70 |

### 3.2 新构建已复核的语义（确认代码未变）

* `granny::FindTrackGroupForModel` @ `0x140E5FED0`：**仍然** `if ((*(_BYTE *)(v8 + 124) & 8) == 0 && 名字匹配)` → 主动跳过 morph 组
* `LibraryHelpers::LoadVertexBufferCallback` @ `0x140A3B860`：**仍然**是 `getEnumByHash_FGX_SM_VERTEXFORMATS(hash) → CreateVB(fmt, nVerts, ptr) → 回写句柄`

---

## 四、已实证的结论

> 以下每条都在当前或上一轮 IDB 里用 `decompile` / `disasm` / `type_inspect` 核过。标注「ToolHost」的**只作语义参考**，不能当作 exe 行为。

### 4.1 Windows 版 Granny 缺 morph 运行时 API

| 符号 | Windows（exe/ToolHost） | Android arm64 |
| --- | --- | --- |
| `GrannyGetMeshMorphTargetCount` | ❌ 0 | ✅ `0x2700C20` |
| `GrannyGetMeshMorphVertexType` | ❌ 0 | ✅ |
| `GrannyGetMeshMorphVertexCount` | ❌ 0 | ✅ |
| `GrannyGetMeshMorphVertices` | ❌ 0 | ✅ |
| `GrannyCopyMeshMorphVertices` | ❌ 0 | ✅ |
| `GrannyFindMorphTrackGroupForMesh` | ❌ 0 | ✅ |

**但数据结构在**（Windows 与 Android 逐成员一致）：

```c
struct granny::mesh {          // sizeof = 76
  const char            *Name;                 // 0x00
  granny::vertex_data   *PrimaryVertexData;    // 0x08
  int                    MorphTargetCount;     // 0x10  ← 形态键数量
  granny::morph_target  *MorphTargets;         // 0x14  ← 形态键数组
  granny::tri_topology  *PrimaryTopology;      // 0x1C
  int                    MaterialBindingCount; // 0x24
  granny::material_binding *MaterialBindings;  // 0x28
  int                    BoneBindingCount;     // 0x30
  granny::bone_binding  *BoneBindings;         // 0x34
  granny::variant        ExtendedData;         // 0x3C
};

struct granny::morph_target {  // sizeof = 20
  const char          *ScalarName;    // 0x00  ← 与 vector_track::Name 对应
  granny::vertex_data *VertexData;    // 0x08
  int                  DataIsDeltas;  // 0x10
};
```

### 4.2 动画与轨道结构

```c
struct granny::animation {       // sizeof = 56
  const char          *Name;              // 0x00
  float                Duration;          // 0x08
  float                TimeStep;          // 0x0C
  float                Oversampling;      // 0x10
  int                  TrackGroupCount;   // 0x14
  granny::track_group **TrackGroups;      // 0x18
  int                  DefaultLoopCount;  // 0x20
  int                  Flags;             // 0x24
  granny::variant      ExtendedData;      // 0x28
};

struct granny::track_group {     // sizeof = 164
  const char           *Name;              // 0x00
  int                   VectorTrackCount;  // 0x08
  granny::vector_track *VectorTracks;      // 0x0C  ← morph 权重曲线
  int                   TransformTrackCount; // 0x14
  granny::transform_track *TransformTracks;  // 0x18
  ...
  int                   Flags;             // 0x7C  ← bit3 (0x8) = MorphTrackGroup
  ...
};

struct granny::vector_track {    // sizeof = 32
  const char     *Name;          // 0x00  ← 必须 == morph_target::ScalarName
  unsigned        TrackKey;      // 0x08
  int             Dimension;     // 0x0C
  granny::curve2  ValueCurve;    // 0x10
};

struct FGXModelFramework::ModelAnimationSetSampler {  // sizeof = 64
  granny::local_pose  *m_pkResultLocalPose;       // 0x00
  granny::pose_cache  *m_pkPoseCache;             // 0x08
  float                m_fTime;                   // 0x10  ← 当前时间，每帧有效
  granny::local_pose  *m_pkWeightedLocalPose;     // 0x18
  granny::local_pose  *m_pkAdditiveLocalPose;     // 0x20
  const ModelAnimationSet *m_pkModelAnimationSet; // 0x28
  granny_skeleton     *m_pkSkeleton;              // 0x30
  int                  m_nBoneCount;              // 0x38
  bool                 m_bAccumulatingResultLocalPose;   // 0x3C
  bool                 m_bAccumulatingWeightedLocalPose; // 0x3D
  bool                 m_bAccumulatingAdditiveLocalPose; // 0x3E
};

struct FGXModelFramework::ModelAnimationSet {  // sizeof = 24
  granny_skeleton *Skeleton;              // 0x00
  ModelAnimation  *Animations;            // 0x08
  unsigned         AnimationCount;        // 0x10
};

struct FGXModelFramework::ModelAnimationSet::ModelAnimation {  // sizeof = 16
  float Duration;                       // 0x00
  float TimeStep;                       // 0x04
  granny_animation_binding *ModelAnimBinding;  // 0x08  ← 从这里拿 animation
};
```

**取 `granny_animation*` 的路径**：
```
sampler->m_pkModelAnimationSet (0x28)
  → ModelAnimationSet::Animations (0x08) → ModelAnimation[]
    → ModelAnimation::ModelAnimBinding (0x08) → granny_animation_binding
      → binding->ID.Animation (0x00) → granny_animation*
```

### 4.3 运行时几何链路（全部 exe 实测）

```
BLP big data
  ↓ ModelPrimGroupData::AddBigDataDependencies（m_VertexBuffer / m_IndexBuffer 就是 bigdata 索引，type 0=VB / 1=IB）
LibraryHelpers::LoadVertexBufferCallback（0x140A3B860）
  ↓ fmt = getEnumByHash_FGX_SM_VERTEXFORMATS(*((DWORD*)this + 16))
  ↓ ptr = this[1]（BLP 原始顶点字节，零转换）
  ↓ nVerts = *((DWORD*)this + 17)
  ↓ hVB = Graphics::Renderer::CreateVB(fmt, nVerts, ptr, ...)
  ↓ *((DWORD*)this + 14) = hVB
Graphics::_INTERNAL::CreateVBAtHandle（0x140948D70）
  ↓ Desc.ByteWidth = nVertices * m_nVertexSizes[Format]
  ↓ CreateBuffer(Desc, pData)
FGXModel::ModelTemplateBuilder::BuildModelTemplate（0x140F186B0，4798 字节）
  ↓ 只读 ContainerDesc 的 m_Models / m_Meshes / m_PrimGroups / m_Materials
  ↓ 反编译文本里 "Granny" / "Morph" / "m_UserData" / "FindFirst" 全部 = 0
Graphics::_INTERNAL::RenderSurface（0x1409579A0，2006 字节）
  ↓ SetVbIb → IASetVertexBuffers(0, 1, ...)
  ↓ VSSetConstantBuffers
  ↓ DrawIndexedInstanced(IndexCount, InstanceCount, uStartIndex, uBaseVertexIndex, uInstanceOffs)
```

**关键结论**：运行时创建顶点缓冲**只认原始字节 + 顶点格式 ID**，不经过 granny，不做任何语义映射。

### 4.4 扩展槽机制（官方支持，可用来携带自定义数据）

```c
struct BLP::ExtensibleCollection {   // sizeof = 24
  BLPVector<BLPPtr<ICollectionEntry>> m_Data;  // 0x00
};
struct BLP::ICollectionEntry {       // sizeof = 8，纯虚基类
  vftable;   // 唯一抽象方法 GetInstanceTypeInfo()
};
```

挂载点：

| 宿主 | 字段 | 偏移 |
| --- | --- | --- |
| `FGXModel::ContainerDesc` | `m_UserData` | 0x68 |
| `FGXModel::ContainerDesc::Model` | `m_UserData` | 0x00 |
| `FGXModel::ContainerDesc::Mesh` | `m_UserData` | 0x00 |
| `FGXModel::ContainerDesc::PrimGroup` | `m_UserData` | 0x08 |

exe 里已登记 20+ 种 `ICollectionEntry` 子类（`ModelPrimGroupData` 32B、`ModelMiscParams_EntryV1` 16B、`AssetAABBData` 32B、`BaseModelData_Entry` 448B …），说明这是**引擎设计好、且随 BLP 序列化**的扩展点。

**但 `BuildModelTemplate` 不读 `m_UserData`**，所以放进去的数据引擎不会自动用，必须插件自己 `FindFirst` 取出。

### 4.5 每帧动画主循环

`0x1407C1EE0`（`BehaviorInstanceSet` 每帧更新，`0x5E1` 字节，旧地址；新构建需按名重定位）：

```c
ModelAnimationSetSampler::ModelAnimationSetSampler(&v80);
for (每个 AssetInstance)
  for (每个 ModelInstance)
  {
    ModelAnimationSet v61 = { Skeleton, Animations, AnimationCount };
    v80.m_pkResultLocalPose = ...;
    v80.m_pkPoseCache      = ...;
    v80.m_fTime            = a2[11];
    if ( Sample(&v80, v27, &v61, &v81) )
      GrannyBuildWorldPose(v61.Skeleton, 0, BoneCount, ..., worldPose);
    ...
    if (mesh.method == 3) GrannyBuildIndexedCompositeBufferTransposed(...);
    else if (mesh.method == 4) GrannyBuildIndexedCompositeBuffer(...);
  }
```

**这条循环只处理骨骼**。morph 求值需要插件自己插进去。

### 4.6 取 vector track 权重的三个坑

**坑 1：`FindTrackGroupForModel` 主动跳过 morph 组**

```asm
; exe 0x140E5FED0（新构建）
test byte ptr [rcx+7Ch], 8      ; track_group->Flags & 0x8 == MorphTrackGroup
jnz  skip                       ; 是 morph 组 → 跳过
```

必须自己遍历 `animation->TrackGroups[i]`。

**坑 2：TrackKey 算法**

`granny::VectorTrackKeyForBone(skeleton, boneIdx, trackName)` = `CRC32(骨骼名 + 沿父链累积 + trackName)`。

Windows 版只有带 boneIdx 的构造；**morph 没有骨骼**，要用 Android 版那个重载的算法：`VectorTrackKeyForBone(skeleton, /* boneIdx */ 0, trackName)` 且**不拼接 "骨骼名_" 前缀**。

**坑 3：`VectorTrack::Evaluate` 的可用性**

`Granny::VectorTrack::Evaluate` 在 exe 里存在（新构建 `0x140F1AC40`，`0xC8` 字节），签名：

```c
void Evaluate(VectorTrack *this, int trackIdx, char a3,
              const granny_sample_context *ctx, float *const out, const float *in);
```

内部就是 `GrannyCurveIsKeyframed` → `GrannyCurveExtractKnotValue` 或 `GrannyEvaluateCurveAtT`。但它是 `Granny::VectorTrack` 类的成员，需要先 `Initialize`（有 4 个重载，Windows 版只有 2 个带 boneIdx 的）。

**替代方案**：直接用 `granny::FindVectorTrack`（新 `0x140E5E910`）+ `GrannyEvaluateCurveAtT`，绕过 `Granny::VectorTrack` 类。

### 4.7 模型顶点着色器（`.bs` 实测）

三个变体，逻辑完全相同，只有着色器模型版本不同：

| 段偏移 | 大小 | 格式 | 说明 |
| --- | --- | --- | --- |
| `0x0EC850` | 2436 | `SHDR` (`vs_4_0`) | 旧 SM4 |
| `0x0ED1D8` | 2440 | `SHDR` (`vs_4_1`) | SM4.1 + `dcl_globalFlags refactoringAllowed` |
| `0x0EDB60` | 2596 | `SHEX` (`vs_5_0`) | SM5 |

**资源布局（反汇编实测）**：

```
cb0  SimpleShaderSkinnedDynamics  2048 B   row_major float4x4 BoneMatrices[32]
cb1  SimpleShaderGlobals            64 B   row_major float4x4 ViewProjectionMatrix
SRV  无
```

**输入签名**：
```
POSITION(xyz) / BLENDWEIGHT(xyz) / BLENDINDICES(uint3) / NORMAL(xyz) / TEXCOORD(xy)
```

**输出签名**：
```
SV_POSITION(xyzw) / TEXCOORD0(xy) / TEXCOORD1(xyzw = 变换后法线)
```

**逻辑（38 条指令）**：3 骨骼蒙皮（注意是 **3** 不是 4，权重/索引只用 xyz）+ 投影 + 法线旋转（无平移项）。

完整 HLSL 还原见 `docs/analysis/shader_dump/SimpleShaderSkinnedDynamics.hlsl`。

---

## 五、踩过的坑与错误结论（避免重蹈）

### 5.1 ❌ 用 ToolHost 的 AssetCooker 论证 exe 行为

**这是上一轮最严重的错误。** ToolHost（`Civ6ToolHost_Win64_DX11_Release.dll`）是 FireTuner 附带的**工具合集**（图形相关代码的超级大合集），它的 AssetCooker 是**完整的离线 cooker**，游戏进程里没有。

核对结果（函数数 exe / ToolHost）：

| 符号 | exe | ToolHost |
| --- | --- | --- |
| `GrannyGeoData::Build` | **0** | 1 |
| `GrannyVertexTypeToFGX` | **0** | 1 |
| `GrannyFileModule` | **0** | 3 |
| `SerializeAnimation` | **0** | 1 |
| `granny::TransformMesh` | **0** | 1 |
| `GeometryInstance::FindMesh` | **0** | 1 |
| `GrannyGeoData` 全部 | **4**（只剩 3 个访问器） | 18 |
| `CookUtilities` 全部 | 33 | 115 |

**因此以下说法作废**：
* 「`GrannyGeoData::Build` 不搬 morph → cook 阶段丢数据」——该函数不在 exe 里
* 「`SerializeAnimation` 不筛 track group → morph 轨道在 BLP 里」——ToolHost 代码，不能代表 exe 加载行为

**教训**：ToolHost 只能用来**读结构定义和语义**，任何"运行时行为"结论必须在 exe 里复核。

### 5.2 ❌ 说「必须改 shader」

过度断言。exe 里有 `Graphics::Renderer::LockAndFillStaticVB`（新构建 `0x140951870`，整块 `UpdateSubresource`），CPU 算好顶点写回 VB 也能实现，不需要改 shader。

只是用户选了路线 D（GPU 混合，性能更好）。**不要把路线 D 描述成"唯一可行"。**

### 5.3 ❌ 概念混淆：`.bs` 不是几何

`.bs` 是 ShaderAutoGen 着色器包：932 段 DXBC 字节码 + HLSL 反射信息，**不含任何几何数据**。导进 Blender 没有意义。

用户澄清后确认：他要的就是 shader 的导入导出。

### 5.4 ⚠️ `.fsl` 不在游戏里

exe 里有 63 个 `.fsl` 源文件路径字符串，但 **`FSL::` 命名空间的函数数 = 0**，游戏只读编译好的 `.bs`。改 shader 只能走「反汇编 → 改 → 重编译 → 替换 `.bs` 段」。

---

## 六、选定方案（路线 D）详解

### 6.1 核心公式

```
最终位置 = 骨骼蒙皮位置 + Σ (w_i × delta_i)
```

* `w_i`：每帧从 vector track 求值（CPU 侧），写入 GPU 缓冲
* `delta_i`：每顶点固定（资产侧导出），放 StructuredBuffer

### 6.2 资源约束（关键，决定了实现形态）

| 资源 | 状态 |
| --- | --- |
| `cb0` (2048 B) | **已满** —— `BoneMatrices[32]` 正好 32×64 = 2048 |
| `cb1` (64 B) | **已满** —— `ViewProjectionMatrix` 64 B |
| SRV (`t0`+) | **完全空闲** |

→ **权重和 delta 必须走 SRV（`t0`），不能塞常量缓冲。**

### 6.3 ⚠️ 着色器模型问题（必须决策）

`StructuredBuffer` **需要 SM5**。当前三个变体里：
* `0x0EC850` = `vs_4_0` → **不支持**
* `0x0ED1D8` = `vs_4_1` → **不支持**
* `0x0EDB60` = `vs_5_0` → 支持

两条路：

| 路 | 做法 | 代价 |
| --- | --- | --- |
| **A（推荐）** | 把三个变体统一升级到 `vs_5_0` | 需重编译；逻辑简单，风险低 |
| B | 用 `Texture2D` 存 delta（SM4 支持） | 需要打包成纹理 + `tex2Dlod` 查表 |

### 6.4 Shader 改动（骨架）

```hlsl
// 新增 SRV
StructuredBuffer<float4> g_MorphData : register(t0);
// [0]        = { targetCount, vertexCount, baseVertexIndex, 0 }
// [1 .. ]    = 权重（float4 打包，每 4 个 target 一组）
// [1+N .. ]  = delta（target-major，每顶点一个 float4）

struct VS_INPUT
{
    float3 Position     : POSITION;
    float3 BlendWeights : BLENDWEIGHT;
    uint3  BlendIndices : BLENDINDICES;
    float3 Normal       : NORMAL;
    float2 TexCoord     : TEXCOORD0;
    uint   VertexID     : SV_VertexID;   // ← 新增
};

// 插在骨骼蒙皮之后、投影之前
float3 skinnedPos = ...;   // 原有逻辑不变
float3 skinnedNrm = ...;

uint nTargets = (uint)g_MorphData[0].x;
uint vCount   = (uint)g_MorphData[0].y;
uint vid      = IN.VertexID - (uint)g_MorphData[0].z;   // 校正 baseVertex

for (uint i = 0; i < nTargets; ++i)
{
    float w = g_MorphData[1 + (i >> 2)][i & 3];
    if (w != 0.0)
    {
        float4 d = g_MorphData[1 + ((nTargets + 3) >> 2) + i * vCount + vid];
        skinnedPos += w * d.xyz;
        skinnedNrm += w * d.w * float3(0,0,0);   // 若 delta 只有位置，这行删掉
    }
}
```

**注意 `SV_VertexID` 与 `uBaseVertexIndex`**：`DrawIndexedInstanced` 传 `StartIndexLocation = uStartIndex`、`BaseVertexLocation = uBaseVertexIndex`。索引绘制时 `SV_VertexID` 返回的是**索引值本身**（不含 base）。若多个 primGroup 共享一个大 VB，必须用 `uBaseVertexIndex` 校正 —— 建议把它塞进 `g_MorphData[0].z`。

### 6.5 数据流

```
① 资产（用户负责）
     morph delta → BLP::StructuredBufferEntry（m_nElementSize@0x40 / m_nElementCount@0x44）
     morph 权重曲线 → granny animation 的 track_group (Flags & 8) → vector_track

② BLP 加载（引擎现成）
     LoadStructuredBufferCallback（0x140A3B630）
       → Graphics::Renderer::CreateStructuredBuffer → 回写句柄
     LoadVertexBufferCallback（0x140A3B860）→ CreateVB

③ 每帧（插件）
     遍历 animation->TrackGroups 找 Flags & 8
       → VectorTrackKeyForBone(skeleton, 0, target->ScalarName)
       → granny::FindVectorTrack（0x140E5E910）
       → GrannyEvaluateCurveAtT
       → LockStructuredBuffer → 写权重区 → Unlock

④ 绘制（插件 hook）
     Graphics::_INTERNAL::RenderSurface（0x1409579A0）
       在 SetVbIb 之后、DrawIndexedInstanced 之前
       → VSSetShaderResources(t0, 1, &srv)
```

---

## 七、实施步骤与验收

> 每步都可独立验证，**不要跳步**。

| 步 | 内容 | 验收标准 | 状态 |
| --- | --- | --- | --- |
| 0 | 在 IDA 里按名字重新定位所有目标函数，填入新 RVA 表 | 每个地址 `lookup_funcs` 返回的 label 以 `?` 开头（真函数起点） | ⬜ |
| 1 | 加 `SV_VertexID`，把 `VertexID` 输出成颜色（改 `0x0EDB60` 那一份） | 画面出现**渐变**（不是纯色） | ⬜ |
| 2 | 加 `StructuredBuffer<float4> g_MorphData : register(t0)`，读 `[0].x` 输出成颜色 | 画面变成**固定灰度**（说明 SRV 绑定成功） | ⬜ |
| 3 | 插件每帧写 `g_MorphData[0].x`，让它随时间变化 | 画面颜色**随时间变化** | ⬜ |
| 4 | 接真实 delta，做位置混合 | 模型顶点**可见位移** | ⬜ |
| 5 | 接 vector track 求权重 | 形态键**按动画播放** | ⬜ |

**第 1、2 步是整个方案的可行性判据。** 它们各自只需要几行 shader + 一次 `bs_edit.py replace`。

---

## 八、风险

| 风险 | 说明 | 应对 |
| --- | --- | --- |
| **旧 RVA 失效** | 已在 §三 详述 | 一律按名字重定位；插件用 AOB |
| SM4 → SM5 升级 | `vs_4_0`/`vs_4_1` 不支持 StructuredBuffer | 先只改 `vs_5_0` 那份验证；再决定是否统一升级 |
| `SV_VertexID` 语义 | 索引绘制时是索引值，不含 baseVertex | 第 1 步就会暴露；把 base 传进常量/SRV |
| `.bs` 变长替换破坏其他 shader | — | `bs_edit.py` 已自检：等长替换逐字节一致、变长替换 932 段全完好 |
| `RenderSurface` hook 时机 | SRV 可能在别的 draw 被覆盖 | 在 `SetVbIb` 之后、Draw 之前绑；注意 `CurrentTextures` 状态缓存 |
| DX12 路径 | 上述全部是 DX11；DX12 是另一套 | 先做 DX11，DX12 单独评估 |
| `ShaderPackage` 缓存 | 换 `.bs` 后是否重新加载 | 用 `reload shaders` 控制台命令或重启 |

---

## 九、待确认问题

1. **先改哪个变体？** 建议先只改 `0x0EDB60`（`vs_5_0`，SM5 原生支持 StructuredBuffer），验证通过再考虑另外两个
2. **SM4 两个变体是否必须保留？** 如果游戏实际只用 SM5 那一份，可以直接放弃 SM4 路径
3. **morph delta 的存储格式**（用户负责）：总量 = `targetCount × vertexCount × 3 float`，是否压缩？
4. **形态键挂在哪些模型上？** lead head（`LeaderHeadLibraryEntry`）还是普通 unit？影响 hook 范围

---

## 十、工具与产物清单

### 10.1 常驻工具

| 路径 | 用途 |
| --- | --- |
| `tools/bs_edit.py` | `.bs` 容器解析/替换。`list` / `find` / `dump` / `replace` |
| `tools/rva_to_symbol.exe` | GameCore 符号反查（DX11 对本项目内部函数无效） |
| `tools/aobgen.py` | AOB 特征码生成（渲染层函数只能靠这个绑定） |

`bs_edit.py` 用法：

```bash
BS="Base/Binaries/Win64Steam/ShaderAutoGen_Windows_DX11_FinalRelease.bs"
python tools/bs_edit.py list    "$BS"
python tools/bs_edit.py find    "$BS" SimpleShaderSkinnedDynamics
python tools/bs_edit.py dump    "$BS" 0x0EDB60 vs_skinned_2.dxbc
python tools/bs_edit.py replace "$BS" 0x0EDB60 new_vs.dxbc out.bs
```

自检结果：等长替换（2436→2436）输出与原文件**MD5 一致**；变长替换（+16B）932 段全完好、0 异常。

### 10.2 资料产物

| 路径 | 内容 |
| --- | --- |
| `docs/analysis/MORPH_TARGET_ANIMATION_ANALYSIS.md` | 完整调研过程、14 章证据链（含勘误章节） |
| `docs/analysis/shader_dump/SimpleShaderSkinnedDynamics.hlsl` | 三个 VS 的 HLSL 还原（198 行，含逐行反汇编对照） |
| `docs/analysis/shader_dump/vs_skinned_{0,1,2}.dxbc` | 三个 VS 的原始 DXBC |
| `docs/analysis/shader_dump/vs_skinned_{0,1,2}.asm` | fxc 反汇编输出（各约 100 行） |

导出/反汇编复现：

```powershell
$fxc = 'C:\Program Files (x86)\Windows Kits\10\bin\10.0.22621.0\x64\fxc.exe'
& $fxc /dumpbin /nologo vs_skinned_0.dxbc
```

### 10.3 `.bs` 容器格式速查

```
CIVBSF 包（4,507,029 字节）
├─ +0x00  magic 'CIVBSF'
├─ +0x08  u32 变体数 = 4376
├─ +0x0C  u32 文件大小
├─ +0x20  u64 元数据区偏移 = 0x90
├─ 变体表（0x90 起，每条 0x48）
│    +0x00 u64 → 子表
│    +0x08 u64 → 子表（别名）
│    +0x10 u32   stage 数
│    +0x28 u32   flags（0x104 普通 / 0x504 instanced）
├─ 子表（每条 16 字节）
│    +0x00 u32 → DXBC 偏移
│    +0x08 u32   size（只有 stage 0 有值）
│    +0x0C u32   stageIdx
└─ DXBC 区（0xD610 起，932 段，4,346,616 字节）
     +0x14 u32 version = 1
     +0x18 u32 totalSize   ← 用它切分
     +0x1C u32 chunkCount = 5
```

---

## 十一、新构建地址速查表（2026-11-20 实测）

> 全部来自 `ida-21004`（base `0x140000000`），已用 `func_query` 按名字定位，函数大小与旧构建一致。
> **写进插件前必须再用 `lookup_funcs` 确认 label 是函数起点。**

### 11.1 资源加载

| 函数 | RVA | 大小 |
| --- | --- | --- |
| `LibraryHelpers::LoadVertexBufferCallback` | `0xA3B860` | 0x8A |
| `LibraryHelpers::UnloadVertexBufferCallback` | `0xA3D050` | 0x24 |
| `LibraryHelpers::LoadIndexBufferCallback` | `0xA3B360` | 0x86 |
| `LibraryHelpers::LoadStructuredBufferCallback` | `0xA3B630` | 0x56 |
| `LibraryHelpers::UnloadStructuredBufferCallback` | `0xA3D020` | 0x24 |
| `LibraryHelpers::LoadGPUResources` | `0xA3ACC0` | — |

### 11.2 图形资源创建

| 函数 | RVA | 大小 |
| --- | --- | --- |
| `Graphics::Renderer::CreateVB` | `0x948CE0` | 0x89 |
| `Graphics::_INTERNAL::CreateVBAtHandle` | `0x948D70` | 0x301 |
| `Graphics::Renderer::CreateStructuredBuffer` | `0x946AC0` | 0x89 |
| `Graphics::CreateStructuredBufferAtHandle` | `0x946B50` | 0x3D7 |
| `Graphics::Renderer::RecreateStructuredBuffer` | `0x955A20` | 0x149 |
| `Graphics::Renderer::LockAndFillStaticVB` | `0x951870` | 0x85 |
| `Graphics::Renderer::LockDynamicVB` | `0x951BB0` | 0x17 |
| `Graphics::Renderer::UnlockVB` | `0x95FB90` | 0x193 |

### 11.3 模型与绘制

| 函数 | RVA | 大小 |
| --- | --- | --- |
| `FGXModel::ModelTemplateBuilder::BuildModelTemplate` | `0xF186B0` | 0x12BE |
| `FGXModel::ModelTemplateBuilder::CreateShaderPackageInstance` | `0xF19970` | 0x2A7 |
| `Graphics::_INTERNAL::RenderSurface` | `0x9579A0` | 0x7D6 |
| `Graphics::_INTERNAL::SetVbIb` | `0x95BD30` | 0x41E |
| `Graphics::_INTERNAL::SetVbIb_0` | `0x95C160` | 0xF5 |
| `Graphics::RenderInternal` | `0x9577C0` | 0x1DC |

### 11.4 动画采样

| 函数 | RVA | 大小 |
| --- | --- | --- |
| `ModelAnimationSetSampler::ModelAnimationSetSampler` | `0x7C5700` | 0x2A |
| `ModelAnimationSetSampler::AccumulateModelAnimations` | `0x7C5730` | 0x286 |
| `ModelAnimationSetSampler::AccumulateWeightedAndAdditiveLocalPose` | `0x7C59C0` | 0x129 |
| `ModelAnimationSetSampler::Sample` | `0x7C5C30` | 0x210 |
| `granny::BuildWorldPose` | `0xE7A520` | 0x2F |
| `GrannyGetWorldPose4x4Array` | `0xE525A0` | 0x6E |

### 11.5 Granny 轨道查询

| 函数 | RVA | 大小 |
| --- | --- | --- |
| `GrannyFindTrackGroupForModel` | `0xE51EE0` | 0x80 |
| `granny::FindTrackGroupForModel` | `0xE5FED0` | 0x83 |
| `GrannyFindVectorTrack` | `0xE51F60` | 0x90 |
| `granny::FindVectorTrack` | `0xE5E910` | 0x8B |
| `Granny::VectorTrack::VectorTrack`（track_group+skeleton+boneIdx+name） | `0xF1AC00` | 0x28 |
| `Granny::VectorTrack::Evaluate` | `0xF1AC40` | 0xC8 |

### 11.6 着色器包

| 函数 | RVA | 大小 |
| --- | --- | --- |
| `Graphics::ShaderInit::InitFromShaderDef` | `0x960FE0` | 0x1A |
| `Graphics::_INTERNAL::ReloadFromShaderDef` | `0x956ED0` | 0x254 |
| `Graphics::ShaderInit::RegisterCustomVertexFormat` | `0x960FC0` | 0x10 |
| `Graphics::InitVertexFormats` | `0xDC10F0` | 0x434 |
| `Graphics::_INTERNAL::SetupInputLayouts` | `0x95C260` | 0x72A |
| `Graphics::getEnumByHash_FGX_SM_VERTEXFORMATS` | `0xDC1720` | 0x239 |

---

## 十二、开工检查清单

1. `mcp__ida__instance_list` —— 确认 `CivilizationVI.exe` 实例 id（每次重启都变）
2. `md5sum ShaderAutoGen_Windows_DX11_FinalRelease.bs` —— 确认是 `dbefb8fe...`（若不是，`.bs` 段偏移要重新扫）
3. 用 `func_query` 按名字核对 §十一 的地址是否仍然成立（exe 再更新就又变了）
4. 读 `docs/analysis/MORPH_TARGET_ANIMATION_ANALYSIS.md` §12（运行时真实链路）
5. 读 `docs/analysis/shader_dump/SimpleShaderSkinnedDynamics.hlsl`

**不要做的事**：
* ❌ 不要用 ToolHost 的 AssetCooker 论证 exe 行为
* ❌ 不要按旧 RVA 加减固定偏移推算
* ❌ 不要把 `.bs` 当几何文件
* ❌ 不要在没有第 1、2 步验证的情况下直接写 morph 混合

---

## 十三、2026-11-20 复核结果与确认方案（lead，ida-21004 实测）

> 本节是对 §三 / §十一 的独立复核 + 方案确认。所有地址均在当前 IDB（ida-21004，base 0x140000000）
> 用 lookup_funcs / decompile 重新验证，**不是**从旧文档抄的。

### 13.1 复核结论

* §十一 的 **15 个关键 RVA 全部正确**（函数名、大小逐一吻合）。
* `.bs` MD5 = `dbefb8fe5355f4309f6e5e8fe0a4ed4c`，与 §2.3 一致。
* 三个 VS 段（0x0EC850 / 0x0ED1D8 / 0x0EDB60）与 `shader_dump/vs_skinned_{0,1,2}.dxbc` **逐字节一致**；
  fxc /dumpbin 确认 profile 为 **vs_4_0 / vs_4_1 / vs_5_0**（§4.7 正确）。

### 13.2 发现的错误 / 不精确之处（修正清单）

| # | 原文 | 修正 |
| --- | --- | --- |
| 1 | `bs_edit.py find` 显示 "SHDR(SM5) / SHEX(SM5.1)" | **工具标签是错的**：bs_edit.py 85–88 行只是 FourCC 子串启发式，不解析版本 token。真实 profile 以 fxc /dumpbin 为准（vs_4_0 / vs_4_1 / vs_5_0）。替换功能本身不受影响 |
| 2 | §4.3 / §10.4 "SetVbIb → IASetVertexBuffers(0,1,...)" | **SetVbIb（0x95BD30）实际是 SRV/资源绑定**：读 surface+24 的资源句柄数、surface+28 的 u16 句柄数组，经 pDst_0（stride 5）映射，按 **每 VS 的槽位掩码 m_pVSResources（0x142C0BC80，[2*vsIdx]）** 调 VSSetShaderResources（vtable+200）；PS/GS/HS/DS 同理（+64/+248/+472/+504）。**VB/IB 绑定在 SetVbIb_0（0x95C160）**：IB 句柄 = surface+20，**VB 句柄 = surface+22**（均 u16），IASetVertexBuffers(0,1,...) = vtable+144 |
| 3 | §10.4 路线1 用 `LockStructuredBuffer / UnlockStructuredBuffer` | **exe 里不存在这两个函数**（func_query 全空）。Renderer 只有 LockConstantSet(0x951900) / LockDynamicVB(0x951BB0) / LockDynamicIB(0x951970) / UnlockConstantSet(0x95F7A0) / UnlockVB(0x95FB90) / UnlockIB(0x95F870) / UnlockTSBuffer(0x95FA10)。structured buffer 的创建 = CreateStructuredBufferAtHandle（**同时建 Buffer + SRV + 可选 UAV**，存 g_TextureList 区）。**建议插件用 ppDevice（0x1423AF2D8）自建 D3D11 Buffer+SRV**，权重缓冲用 dynamic + Map/Unmap（ppImmediateContext = 0x1423AF2E0），不依赖引擎句柄表 |
| 4 | §10.1 / §10.3 的旧 RVA（0xE5E980 / 0xE5E8A0 / 0xE5FE60 / 0xF1B3C0 "36字节"） | 当前构建：VectorTrackKeyForBone = **0xE5E9F0**（C 包装 GrannyVectorTrackKeyForBone = 0xE52EC0）；FindVectorTrack = **0xE5E910**（包装 0xE51F60）；Evaluate = **0xF1AC40，0xC8 字节**（不是 36） |
| 5 | §4.5 每帧主循环 "0x1407C1EE0（旧地址）" | 新地址 = **0x7C19C0**（sub_1407C19C0，0x5E1 字节，大小与旧构建一致；0x7C1D1A 处调 Sample）。已反编译确认：循环内有 asset instance 数组（a1+24，stride 56）、model 数据（stride 40）、栈上 ModelAnimationSet v62、时间 *(a2+44)、每实例 local pose 缓冲 |
| 6 | §6.4 "索引绘制时 SV_VertexID 返回索引值本身（不含 base）" | **存疑**：D3D11 文档口径是 index + BaseVertexLocation（D3D12 语义不同）。未实测，**第 1 步裁定**；shader 保留 baseVertex 校正项（header.z），两种语义都能适配 |
| 7 | §4.6 坑2/坑3（TrackKey 算法 / VectorTrack 类初始化） | **可以整个绕开**：FindVectorTrack 要求 key+name 双匹配，但插件**不必用它**——直接线性扫 morph group->VectorTracks[0..Count)，按 Name == 目标名匹配（组内 track 数 = morph target 数，很小）。已确认 Granny::VectorTrack::Initialize（0xF1AD10）拼 "BoneName_TrackName" 再算 CRC，是骨骼专用，morph 不可用 |
| 8 | （新发现）目标 shader 范围 | **Leader 头部用的是 LeaderDynamics / LeaderGlobals / LeaderRenderTargetGlobals 族**（SHEX、SM5、10–18KB，如 0x396516 / 0x39A6F6 / 0x39E7FE），**不是** SimpleShaderSkinnedDynamics。后者（3 段小 VS）适合做机制验证原型；最终改哪个族取决于形态键挂在什么模型上（§九 问题4，待用户确认） |
| 9 | shader_dump/SimpleShaderSkinnedDynamics.hlsl 逐行还原 | **该 HLSL 原样编译不过**：`BoneMatrices[bi.x + k].xyz` 把 DXBC 的 cb0 行索引误写成矩阵数组索引——HLSL 里 `M[i]` 是整个矩阵（X3018 invalid subscript / X3017）。正确写法 **`BoneMatrices[m][k].xyz`**（[矩阵号][行号]）。逻辑对照本身没错，只是语法不可编译。第 1 步 shader 已用修正写法编译通过 |

### 13.3 确认可行的方案（路线 D 细化，全部锚点已实测）

**核心公式不变**：`最终位置 = 骨骼蒙皮位置 + Σ w_i × delta_i`。

**对 §6.4 单缓冲布局的细化：拆成两个 SRV**（delta 静态大缓冲不必每帧重写）：

* `t0` = **权重+header**（dynamic structured buffer，小，每实例/每模板一份）：
  `[0] = { targetCount, vertexCount, baseVertexCorr, 0 }`，`[1..] = float4 打包权重`
* `t1` = **delta**（static structured buffer，大，每模板一份，target-major，每顶点 float4）

**数据流与 hook 点（全部已验证存在）**：

| 阶段 | 做什么 | 锚点（当前构建 RVA） |
| --- | --- | --- |
| 资产（用户） | delta → BLP StructuredBufferEntry；权重曲线 → morph track group（Flags&8）的 vector track，Name == morph 目标名 | — |
| 加载 | hook LoadVertexBufferCallback / LoadStructuredBufferCallback，捕获 BLP 原始字节与 VB 句柄的对应；插件用 ppDevice 自建 static delta SB+SRV | 0xA3B860 / 0xA3B630；ppDevice 0x1423AF2D8 |
| 每帧求值 | hook **AccumulateModelAnimations**：叶节点（selector type==2）处有 Animations[i].ModelAnimBinding（→granny_animation*）、InitializeSampleContext 建好的 ctx、BlendWeight。在此按名找 morph track → 求值 → 乘 BlendWeight 累加进每实例 staging | 0x7C5730；InitializeSampleContext 0x7B8650；每帧循环 0x7C19C0 |
| 求值方法 | 手工构造 `struct { granny_vector_track* t; }` 指向找到的 track，调 **Granny::VectorTrack::Evaluate(&vt, 1, 0, ctx, &w, &one)**（one=1.0f）。用法模板 = CameraAttributes::Evaluate（0xB22D70，实测）。内部自动分支 keyframed/continuous | Evaluate 0xF1AC40；CurveIsKeyframed 0xE51B10；CurveExtractKnotValue 0xE51A80；EvaluateCurveAtT 包装 0xE51D20 |
| 绘制绑定 | **包裹 RenderSurface**：原函数前——surface+22 的 VB 句柄查 morph 表，命中则 VSSetShaderResources(t0权重, t1 delta)（vtable+200）并写 header；原函数后——**按状态缓存 a5+160 恢复槽位**，保持引擎冗余消除缓存一致 | RenderSurface 0x9579A0（a1=context，a2=surface，a5=state cache；draw 参数：primCount=*(a2+4)，startIndex=*(a2+8)，**baseVertex=*(a2+12)**，instanceCount=a6） |
| shader | 还原 HLSL（shader_dump 已有）+ SV_VertexID + 两个 StructuredBuffer，fxc 重编译 vs_5_0，bs_edit.py replace 0x0EDB60 段 | fxc 已确认在 Windows Kits 10.0.22621.0 |

**安全性（已论证）**：

* 未绑定的 SRV 读取返回 0 → header.targetCount=0 → 循环跳过 → **非 morph 模型零影响**。
* RenderSurface 本体**不调 VSSetShaderResources**（实测反编译），插件在原函数前绑 t0/t1 不会被原函数覆盖；
  但 SetVbIb 会按 m_pVSResources 掩码绑资源——改了 shader 的 RDEF 后该 VS 掩码会含 t0/t1，
  若 surface 自带资源数组（skinned 模型通常为 0 个）需核对不冲突；恢复槽位以缓存值为准。
* granny API 有 ThreadAllowedToCallGranny 检查 → **权重求值只能在动画线程**（sampler hook 内天然满足）；
  渲染侧可能是多线程/deferred context（RenderInternal 0x9577C0 有 FGX_THREADMODE_* 分支）→
  Map/Unmap 必须在 immediate context；实现时两个 hook 各 log 一次线程 ID 确认。

**实例关联（实现期唯一需要再逆向的点）**：

* 模板级：VB 句柄（surface+22）→ LoadVertexBufferCallback 捕获的 BLP 条目 → delta SRV。已闭环。
* 每实例权重：sampler 侧可用 m_pkResultLocalPose（每实例唯一）做 key；绘制侧的实例身份需沿
  SubmitWork_Immediate（0x95F070）→ RenderSurface 调用链再追一层。
* **单实例快速路径**：若目标是 leader 屏（同模板同屏一个实例），权重缓冲按模板 keyed 即可，
  无需追渲染队列——建议第一阶段走这条。

**插件落点**：recipes/Global/Civ6BasePlugin/dll/NewFeature/MorphTarget/（exe 域，HookAPI 现成：
InstallHook / ResolveByPattern / Patch / Log）。绑定按仓库约定用 **AOB 兜底**（symdb 不含这些内部函数，
§2.2 已证），RVA 只作当前构建参考；AOB 用 tools/aobgen.py 生成。

### 13.4 验收步骤（§七 不变，状态更新）

| 步 | 内容 | 状态 |
| --- | --- | --- |
| 0 | 按名字重新定位所有目标函数 | ✅ 完成（本节 13.1–13.3，含修正） |
| 1 | SV_VertexID 输出成颜色（改 0x0EDB60） | 🟡 **shader 已就绪**：编译通过（vs_5_0，dcl_input_sgv vertex_id，约 30 指令），替换产物全段校验 PASS（932/932 完好，仅目标段 2596→2236）。**未部署、未进游戏实测** |
| 2 | StructuredBuffer 读 [0].x 输出成颜色 | ⬜ |
| 3 | 插件每帧写 header，颜色随时间变化 | ⬜ |
| 4 | 接真实 delta，可见位移 | ⬜ |
| 5 | 接 vector track，按动画播放 | ⬜ |

**第 1 步产物**（`docs/analysis/shader_dump/morph_steps/`）：

| 文件 | 说明 |
| --- | --- |
| `step1_vertexid.hlsl` | 修正矩阵索引后的完整 VS + SV_VertexID 双频渐变（写法线槽，经 PS 光照呈色） |
| `step1_vertexid.dxbc` / `.asm` | fxc vs_5_0 编译产物与反汇编（/O3；CB0 声明 116 行 ≤ 实际 128，运行时无碍） |
| `ShaderAutoGen_DX11_step1.bs` | 替换好的完整包（4,506,669 B）。部署 = 覆盖游戏目录同名文件；游戏原文件 MD5 dbefb8fe… 未动，随时可恢复 |

部署后需找到使用 SimpleShaderSkinnedDynamics 的可见模型（尚未确认哪些模型用该 shader——
若找不到可见目标，第 1 步改在 LeaderDynamics 族或 unit 实际使用的 shader 上重做）。

### 13.5 待用户决策

1. **形态键挂在哪些模型上**（leader 头部 / 普通 unit / 两者）——决定最终目标 shader 族与实例关联复杂度。
2. SM4 两个变体：先只改 vs_5_0 验证（推荐）；若游戏实际选 SM4 变体，再统一升级 vs_5_0（DX11 硬件全部支持 SM5，风险低）。

