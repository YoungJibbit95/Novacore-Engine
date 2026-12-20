# 02 Renderer Vulkan

<p align="center"><img src="branding/documentation.svg" alt="NovaCore Engine technical reference" width="1040"></p>

<sub>[Engine handbook](wiki/Home.md) · [Repository home](../README.md)</sub>

<p align="center"><img src="branding/diagrams/rendering.svg" alt="Conceptual rendering system flow; see the technical text below" width="1040"></p>

## Renderer Goal

NovaCore uses Vulkan as its primary graphics API and is optimized for deterministic performance, high frame rates, and scalability rather than maximum visual complexity. The renderer is designed around explicit resource ownership and minimizes hidden state.

The initial milestones focus on correctness and stability before advanced rendering techniques. Every frame should remain debuggable and reproducible.

## Design Principles

* Rendering is presentation only and never owns gameplay state.
* The RenderWorld is a read-only extraction of ECS state.
* CPU asset loading and GPU resource creation are separate phases.
* GPU resources are immutable except through explicit upload commands.
* Draw submission should minimize pipeline and descriptor changes.
* Renderer failures must never compromise dedicated server execution.
* Client launches may require Vulkan explicitly so legacy debug renderers do not mask backend failures.

## Backend Layers

* Renderer API
* RenderWorld extraction
* VulkanDevice
* Swapchain
* Frame Context
* RenderGraph
* GPU Resource Manager
* Descriptor Manager
* Material System
* Pipeline Cache
* Debug GPU Layer

Each layer owns only its own resources and communicates through explicit interfaces.

## RenderWorld Extraction

Before rendering, gameplay state is converted into a presentation-only structure.

Extraction includes:

* Visible transforms
* Mesh references
* Material handles
* Camera state
* Lighting state
* Debug primitives
* UI commands

Rendering never reads ECS data directly during draw submission.

## CPU → GPU Asset Flow

All mesh assets follow the same pipeline:

```
GLB / glTF
    ↓
Importer
    ↓
CPU Mesh Representation
    ↓
Validation
    ↓
Staging Buffer
    ↓
vkCmdCopyBuffer
    ↓
Device Local Vertex Buffer
    ↓
Renderable GPU Handle
```

CPU mesh data may be released after successful upload unless explicitly retained for tooling.

## Frame Lifecycle

Every rendered frame executes in the following order:

1. Wait for current frame fence.
2. Acquire swapchain image.
3. Reset per-frame allocators.
4. Process pending GPU uploads.
5. Extract RenderWorld.
6. Perform visibility culling.
7. Build render graph.
8. Record command buffers.
9. Submit graphics queue.
10. Present swapchain image.
11. Schedule deferred destruction.

## Frames In Flight

Support two or three concurrent frame contexts.

Each frame owns:

* Fence
* Command pool
* Primary command buffer
* Descriptor allocator
* Temporary upload allocations
* Deferred destruction queue

Resources must never be destroyed until all referencing frames have completed.

## Descriptor Layout

Descriptor organization:

### Set 0 (Global)

* Camera
* Frame constants
* Lighting
* Time

### Set 1 (Material)

* Base color
* Normal
* Roughness
* Metallic
* Emissive

### Set 2 (Object)

* Transform
* Skinning matrices
* Object-specific parameters

Layouts should remain stable to reduce pipeline churn.

## Visibility Pipeline

Before issuing draw calls:

```
RenderWorld
      ↓
Frustum Culling
      ↓
Optional Occlusion
      ↓
Pipeline Sort
      ↓
Material Sort
      ↓
Mesh Sort
      ↓
Draw Submission
```

Invisible objects should never consume GPU draw calls.

## Render Graph

The render graph describes:

* Pass dependencies
* Resource reads
* Resource writes
* Load/store operations
* Queue ownership
* Synchronization barriers

Planned passes:

* Shadow map
* Optional depth prepass
* Opaque geometry
* Sky rendering
* Transparent geometry
* Particles
* Debug rendering
* UI composition
* Presentation

## Material Model

Initial physically based parameters:

* Base Color
* Normal
* Roughness
* Metallic
* Ambient Occlusion
* Emissive

Missing textures resolve to deterministic fallback assets.

## Shader System

Development:

* GLSL compiled with glslc
* Debug names preserved
* Validation enabled

Production:

* DXC-authored HLSL preferred
* Reflection-generated descriptor layouts
* Cooked SPIR-V binaries
* Cached pipeline objects

## Synchronization

The acquire semaphore and graphics fence belong to the frame slot. Wait for that
fence before writing its persistently mapped dynamic vertices. The semaphore
signalled by graphics and waited on by presentation belongs to the acquired
swapchain image. Allocate this set from the actual image count on each recreation.

The opaque world, optional bloom continuation and subsequent frames share a
depth image. Keep early and late depth operations and attachment writes in the
render-pass dependency, including stores with `DONT_CARE`. Check changes to
these lifetimes in a live scene with bloom enabled, frames in flight and a window
resize under Khronos synchronization validation.

For a presentation benchmark, `NOVACORE_PRESENT_MODE=immediate` requests
Immediate when supported. The default preference is Mailbox with FIFO fallback.
The swapchain creation log records both the request and the selected mode.

### Diagnosing long presentation calls

With CPU timings enabled, NovaCore keeps the 32 longest accepted calls
to `vkQueuePresentKHR` lasting at least 6.06 ms. At shutdown, match
`PRESENT_STALL` to a graphics submission by `submitted` and to its
swapchain image by `image`. `graphics_fence` reports the status observed
on return.

Set `NOVACORE_TRACE_PRESENT_FENCES=1` before renderer creation for a separate
diagnostic run. The optional `before` sample queries the same submission's
fence just before each measured present. Both polls are outside `present_ms`.
Leave tracing off for reference measurements, since the extra driver call
can affect pacing. A `pending` to `signaled` transition places completion
somewhere between polls. If both polls show `signaled`, graphics had already
completed before the call. Neither observation establishes when the monitor
displayed the image or why the driver waited.

## Swapchain Recreation

Window resize triggers:

* Device idle
* Destroy framebuffers
* Destroy image views
* Recreate swapchain
* Recreate dependent resources
* Resume rendering

Application state must survive swapchain recreation.

Current implementation:

* Window resize and pixel-size events refresh the platform window extent.
* Swapchain acquire and present paths detect out-of-date/suboptimal presentation.
* Swapchain image views, render pass, depth resources, framebuffers, world pipelines, and UI primitive pipelines are recreated as one dependent-resource group.
* Submitted frames, skipped frames, recreate count, swapchain readiness, swapchain size, last world box/mesh/line counts, and last UI rect/line/text counts are exposed through renderer backend stats for game-side diagnostics.
* The sky pass is camera-oriented and renders a configurable sun disc, atmospheric haze, horizon response, and light procedural cloud breakup.
  Its world-space ray basis shares the world camera's vertical FOV, swapchain
  aspect, yaw/pitch/roll and Vulkan projection Y flip. Camera translation is
  omitted from sky rays. `RenderWorldLighting::sunDirection` points from the
  shaded surface toward the sun; both diffuse lighting and the sky disc consume
  this same normalized direction. It is not the direction in which photons travel.
  `RenderSky::horizonHeight` remains an artistic gradient control, not a screen
  coordinate or a replacement for the world horizon. The sky push block is
  exactly 128 bytes and needs no descriptor or GPU-resource lifetime changes.
* Soft sun-aligned contact shadows are submitted as a dedicated blended depth-tested pass and reported through backend frame statistics.
* World meshes upload cooked UV0 data and use per-fragment metallic/roughness response with deterministic micro-surface variation.
* Viewmodel meshes use an isolated short-range projection and depth clear so held weapons and arms do not disappear into world geometry.

## Phase 4 visual targets and evidence

### Physical camera chirality (Phase 5)

glTF scene coordinates are right handed. Its camera lens faces local -Z;
camera-local +X describes screen right. See the
[Khronos glTF coordinate/camera specification](https://registry.khronos.org/glTF/specs/2.0/glTF-2.0.html).
Imported geometry and node transforms retain that scene convention.

NovaCore keeps its logical look-direction API: zero yaw/pitch looks toward
world +Z, positive yaw points toward +X, and positive pitch looks up. The
physical camera frame now uses `(right, up, backward)` as a proper rotation
with determinant +1, with `backward = -forward`. At zero yaw/pitch, physical
right is world -X. View rows are right/up/backward; the standard RH perspective
uses clip W = -view Z, Vulkan depth 0..1 and the existing framebuffer Y flip.
Sky rays consume the same physical camera basis.

The previous +Z-depth camera displayed right-handed scene geometry with the
opposite horizontal chirality. A proper offline Y180 character rotation cannot
repair that view/content mismatch. Correcting the camera preserves the
anatomical sides and asymmetric thumb/index geometry without changing meshes,
bone identities, sockets, normal transforms, asset scales or winding.

Consumer migration is required before changing a production game pin:
camera-relative placements/strafe must use the physical right basis, and
human-right mouse/gamepad yaw input must account for logical positive yaw now
turning physically left. Existing game-world look directions remain unchanged
for the same supplied yaw/pitch. Input policy belongs to Nemisis. Pixel-space
UI geometry and its final overlay pass do not use this 3D camera transform.

The independent CPU fixture projects actual right/left wrists, medial thumbs,
distal index points and front/rear markers through a proper source Y180
rotation, comparing them with a separate standard glTF -Z-camera formula.
It also checks both camera yaw directions, view determinant, poles/roll and
existing sky/world/FOV/aspect/depth contracts. The untouched previous camera
fails 112 assertions with this fixture; the RH camera passes the standalone
suite. Full engine/cross-repo/Vulkan and visual gates are recorded separately.

Future shadow receivers can still reconstruct world coordinates from clip
X/Y/W and the shared physical ray basis: visible clip W remains the positive
logical forward distance. The isolated R2 work is held behind this camera/game
migration gate; no shadow map or texture feature is claimed by this fix.

### Instance normal foundation (R1)

The world mesh vertex shader applies the render instance inverse transpose to
normals: for `T * Ry * Rx * Rz * S`, this is the unit rotation quaternion times
the reciprocal scale. Normals and key/fill directions meet in world space and
the fragment shader renormalizes interpolated normals. Instance translation
does not affect shading; rotating a mesh by 180 degrees changes the surface's
orientation toward the fixed world light. A singular/non-finite instance scale
or non-finite rotation skips the draw with a once-per-session diagnostic.

The push block remains 128 bytes without adding GPU buffers/descriptors:
WVP and RGBA retain float precision, rotation/reciprocal scale use floats,
the two unit light directions use octahedral unorm16 pairs, and six bounded
light/material factors use unorm16 pairs (absolute scalar error at most
approximately 7.7e-6). CPU tests bound the directional error below 0.01 degree.
Invalid non-finite scalar factors become zero before integer conversion;
finite values preserve their existing clamp intervals.

Only the submitted `RenderMesh3D` instance transform is applied here. The glTF
importer or CPU skinning has already produced input vertices/normals; no node
transform is applied again by this change. An independent existing importer
defect remains: `GltfDocument.cpp::applyNodeTransform` currently transforms
baked normals with the linear node matrix instead of its inverse transpose.
R1 cannot repair those already incorrect inputs. A separate importer followup
needs a slanted triangle with mixed parent/child TRS, nonuniform scale and a
normal perpendicular to both transformed tangents, plus preserved skin/node
behavior. Identity-instance preservation tests do not establish importer
correctness under baked nonuniform scale.

The current material shader still uses a fixed world view vector for specular
and rim approximation. Camera-relative specular/Fresnel, real texture normal
maps, BRDF/IBL, cast shadows and reflections remain separate R2-R4 work; R1
does not claim physically based or complete material response.

### Reference criteria

The supplied reference archive is an art/technical review board. Its actual
downloaded S01-S03, M01-M02, P01-P02 and L01-L03 images were inspected locally.
No reference image is imported into runtime assets or redistributed in this
repository. Reference appearance is a target, not evidence that NovaCore
already implements the depicted rendering techniques.

| References and original sources | Concrete review target | Current package boundary |
| --- | --- | --- |
| [S01 clear daylight](https://polyhaven.com/a/hausdorf_clear_sky) | A bounded sun disc/halo above a pale horizon, a deeper blue zenith, and a horizon tied to world up. Translating the camera must not drag any sky feature. | R0 corrects projection and world direction; existing artistic colors remain a separate visual review. |
| [S02 low sun](https://polyhaven.com/a/bambanani_sunset) | The low disc is visible in a level view looking toward its azimuth; pitching/yawing moves its screen position without changing its world elevation. Warm low light/cool sky separation is a later artistic lighting target. | R0 proposes 20-degree elevation for the Dev Range; sunset color transport and HDRI lighting are not implemented here. |
| [S03 clouds and haze](https://80.lv/articles/creating-clouds-in-horizon-zero-dawn) | Distant silhouettes remain legible through horizon haze; sky breakup stays world-oriented under camera movement. Large clouds should ultimately show depth and soft illumination. | R0 preserves the existing procedural cloud/haze approximation; volumetric clouds are deferred. |
| [M01 concrete](https://polyhaven.com/textures/concrete), [M02 metal](https://polyhaven.com/textures/metal) | Concrete remains matte with resolved relief; painted metal, exposed metal and rust retain distinct surface response under rotation. Shading must follow the same world light on every instance. | R1 establishes correct instance normals. Actual albedo/normal/MR textures and detailed surfaces belong to R3. |
| [P01 glTF metal/rough spheres](https://github.com/KhronosGroup/glTF-Sample-Viewer/issues/210), [P02 metal/rough chart](https://devforum.roblox.com/t/how-to-make-a-realistic-bubble/4029860) | A fixed metal/roughness grid separates dielectric from metal and broadens/dims highlights continuously with roughness. Rotating an object must not rotate the world light with it. | R1 validates the orientation foundation; physically based BRDF/IBL/reflections remain R4. P01's visible dark/faceted patches are not a quality target. |
| [L01 character shadow](https://forums.unrealengine.com/t/dynamic-shadows-disappear-on-low-settings-look-ugly-on-medium/137375) | Character and box silhouettes project actual cast shadows onto the floor with a consistent world sun direction. | R2 target; existing analytic contact shadows do not satisfy this criterion. |
| [L02 industrial lighting](https://en.gamegpu.com/test-gpu/test-video-cards/cyberpunk-2077-effekty-trassirovki-luchej-podderzhka-dlss-2-0-dostup-v-geforce-now), [L03 industrial interior](https://creativeshrimp.gumroad.com/l/Cinematic-Lighting-in-Blender) | Window/roof light produces coherent sunlit patches, readable shadowed structures and material-dependent dry/wet reflections, without washing out gameplay silhouettes. | Later R2-R4 targets; no ray tracing, wet reflections, indirect light or light shafts are claimed by R0/R1. |

R0 comparison matrix after renewed GUI permission or user-supplied manual
captures: record exact game/engine commits, executable SHA-256, render-config
hash, camera pose/FOV, viewport, fixed scene/animation tick, GPU and backend.
Use the same game/assets/config to compare engine main `d4eee3a` with the R0
candidate; first keep the proposed 20-degree sun identical on both engines to
isolate projection changes, then separately record the original 62.7-degree
sun as a configuration control. Historical user screenshots span different
builds and are not a matched baseline.

Capture a level view toward sun azimuth 25 degrees, yaw +/-45 degrees, pitch
-30/0/20/70 degrees and roll 0/+15/-15 degrees. Pair translation with unchanged
angles; compare game VFOV 55/74/105 and 1280x720/720x1280/1920x1080 extents. The sun
must project at the world direction, the horizon must rotate with camera roll,
and changing FOV/aspect must produce the same projection as world geometry.
Changing FOV is expected to change the disc's pixel size, not its angular size.
Nemisis render tuning clamps FOV to 55..105 degrees. The separate engine CPU
and sandbox math cases at 40/110 remain valid but must not be labelled actual
Nemisis capture settings; the original R0 matrix used those engine cases.

R1's separate matrix keeps camera/light/materials fixed while rotating the same
mesh through 0/90/180 degrees and applying identity/nonuniform instance scales
(2, 0.5, 3), with a baked glTF-node fixture and an animated mesh. The sun-facing
surface must brighten and the opposite surface darken consistently; normals
must remain perpendicular to transformed geometry without lighting snaps or
applying baked node transforms twice. Material-grid/highlight observations are
recorded as foundation checks, not as completion of R3/R4.

CPU mathematics and compiled/validated SPIR-V are technical checks only. Before
and after Vulkan images, real device validation, frame timings and final visual
acceptance remain open until those captures are actually produced. No GUI was
started for this Phase 4 renderer work after the previous physical Escape stop.

## Phase 5 bounded directional shadow map (R2)

`RenderFrameInfo::directionalShadows` is opt-in and defaults to disabled. Disabled
frames allocate no shadow images, descriptors or pipelines. A valid enabled
frame lazily creates one depth-only pass and one sampled depth map per in-flight
slot. Both static meshes and the current slot's CPU-skinned vertex buffers cast
onto world boxes and meshes. This is one camera-centred directional map, not
cascades, point-light shadows, transparency shadows or world-wide coverage.

Settings accept resolutions 256/512/1024/2048, receiver distance 1..150 metres and
finite normalized depth/slope-bias values 0..0.05. Invalid settings, sun or camera
data retain baseline world rendering with a bounded diagnostic. The map covers
a receiver sphere of radius `distance`; visibility fades to fully lit over
0.8..1.0 times that radius. Outside the map or light-depth extrusion, surfaces
are fully lit. Casters are conservatively culled against the light frustum, not
the receiver sphere: an off-camera caster toward the sun can still occlude it.
The finite extrusion extends two map half-extents in each light-depth direction.

Light-space XY texel snapping and a one-texel border stabilize translation while
covering the entire receiver sphere. A 3x3 comparison PCF kernel filters the
sampled depth; raster depth bias plus configurable receiver depth/slope bias
reduce acne. Bias values require scene/device validation to avoid detached
shadows and lost small details. Ambient/fill remain lit; visibility attenuates
the sun's diffuse/specular terms. Existing procedural material variation and
fixed view vectors remain separate R3/R4 work.

`castsShadow` and `receivesShadow` are independent extraction flags on boxes and
meshes. Camera-attached first-person meshes in the World layer require explicit
opt-out from the consuming game; layer membership alone does not identify them.
Legacy ViewModel geometry stays on its existing camera/pipeline and never casts.
The existing contact-shadow approximation remains separately configurable and
must be compared with it disabled when evaluating the real map.

The existing 128-byte world push blocks remain unchanged. A private 160-byte
std140 UBO reconstructs mesh world positions from the actual shared RH camera
clip coordinates. Two aligned UBO entries per slot support receiver opt-out.
Depth images use sampled D32 float, with sampled D16 fallback, nearest comparison
sampling and a white border. No stencil or UI descriptor layout is shared.
Preparation follows the existing slot fence and dynamic vertex update. The
depth pass precedes the world pass in the same command buffer; full-frame
read-to-depth-write and depth-write-to-fragment-read dependencies cover image
layout transitions. These are not framebuffer-local BY_REGION dependencies.
Resolution changes wait for device idle before replacing all slot resources.
Swapchain teardown destroys receiver pipelines/layouts before shadow resources.
The UI adapter retains its existing prepare, last-in-pass record and teardown.
See the [Vulkan render-pass specification](https://docs.vulkan.org/spec/latest/chapters/renderpass.html).

Validation at source/test head d1dab476: complete GCC 13.2 Release engine, server,
sandbox and 8/8 engine CTest suites pass; the separate SDL3/Vulkan library builds
and installs successfully. All 23 shader modules compile and pass Vulkan 1.0
SPIR-V validation, including the six new shadow modules. Exact-revision Nemisis
integration, hosted CI and real-device validation remain separate gates.
Counters report the recorded map and actual caster draw
calls, including dynamic caster draws; requested mesh counts are not evidence.

The matched visual matrix holds camera, sun and material fixed for shadows
off/on, then varies sun azimuth 0/90/180 and elevation 20/60 degrees, animated
character pose, rigid object position, mesh yaw 0/90/180, signed/nonuniform scale,
receiver/caster opt-outs, map resolution and distance. Repeat translation across
texel boundaries, camera yaw/pitch/roll, game FOV 55/74/105, portrait/landscape,
two in-flight slots and resize. Record validation-layer output and GPU timings
for each resolution after a fresh GUI grant. No GPU launch or visual approval
has occurred for this change.

Reference criteria: [L01](https://forums.unrealengine.com/t/dynamic-shadows-disappear-on-low-settings-look-ugly-on-medium/137375)
requires an animated character silhouette attached to the ground and projected
onto nearby objects; [L03](https://creativeshrimp.gumroad.com/l/Cinematic-Lighting-in-Blender)
requires directional geometric occlusion across walls/floor/props. Look for
consistent shadow direction, contact, moving-limb changes and stable edges,
without rectangular halos, acne or visibly detached feet. The atmosphere in
[S02](https://polyhaven.com/a/bambanani_sunset) motivates the low-sun case.
[L02](https://en.gamegpu.com/test-gpu/test-video-cards/cyberpunk-2077-effekty-trassirovki-luchej-podderzhka-dlss-2-0-dostup-v-geforce-now)
contains industrial reflections and lighting beyond this sun-shadow scope; those
features are not claimed. Reference images remain local style/technical
references, never redistributed game assets. Historical user screenshots are
not matched before/after evidence for this revision.

## Phase 5 R3 opaque glTF texture candidate

`RenderFrameInfo::materialTexturesEnabled` defaults to false. Enabling it
selects real image-backed world-mesh variants for base color, metallic/roughness,
normal and emissive maps. Boxes and the legacy ViewModel path retain their
existing rendering. This is an opaque material slice, not completed PBR,
transparency, reflections or environment lighting.

The generic CPU importer now retains immutable shared PNG/JPEG encoded payloads,
image/texture/sampler linkage, UV0/UV1, independent per-map UV selection,
normal scale, alpha metadata and emissive strength. External percent-encoded
file URIs, data URIs and GLB bufferViews use the existing URI/buffer path.
Invalid indices, sampler enums and unsupported requested UV sets report import
errors. KHR_texture_transform offset/scale/rotation/UV override metadata is
retained; its material receives an explicit renderer fallback in this slice.
This preserves the existing NCAR asset's default-OFF loadability. BLEND/MASK
materials also receive an explicit opaque factor fallback: alpha-aware depth,
shadow casters, sorting and blending remain open. UV sets beyond 1 used by a
supported map are rejected rather than silently replaced with UV0.

The private decoder is unchanged upstream stb_image 2.30, pinned to the official
[nothings/stb commit](https://github.com/nothings/stb/tree/2c980bb59875b0d32144a71867fbdebb2f77cd20),
with the MIT alternative and exact file hashes under third_party/stb. Only
PNG/JPEG memory decoding is compiled, in one private translation unit. Encoded
images are limited to 64 MiB each / 256 MiB per scene / 512 images. Decoding
limits either axis to 8192 and the image to 16 million pixels. One image is
decoded at a time; decoder/output copies or output/staging may briefly total
128 MiB for the largest permitted RGBA image, plus the decoder's working memory.
Registration with the flag OFF
performs no pixel decoding, material image upload or descriptor allocation.

Base-color/emissive maps use Vulkan sRGB image formats; metallic/roughness and
normal maps use linear UNORM. MR uses green roughness / blue metallic multiplied
by the factors once. Normal maps use a derivative tangent frame from the
selected UV set and actual reconstructed world positions; no image-name axis
corrections are applied. Authored wrap/min/mag/mipmap filters are honored with
full generated mip chains when requested. Unsupported format/blit capability
causes a diagnostic fallback. Shader output is manually sRGB encoded only on
supported UNORM SDR presentation; an sRGB attachment performs hardware encoding.
The old lighting/tone curve and fixed specular view vector remain R4 work.

Material descriptors use private set 1 (frame UBO 80 bytes, material UBO 48
bytes, four image/samplers); R2 retains set 0 and its 160-byte block. World push
constants remain 128 bytes. UV1 extends the mesh vertex stride to 40 bytes in
both world and depth pipelines, including safe-slot dynamic updates. No public
Vulkan types are exposed. CPU skinning/subset copies share encoded payloads;
the animation bridge's existing whole-mesh copy preserves the appended data.

The device-lifetime material owner survives swapchain recreation. Its immutable
per-material descriptors are created once per mesh residency and frame slot;
frame UBO writes follow the existing safe-slot fence. Image identity includes
encoded content hash, byte equality, color space and compatible mip coverage,
so separately loaded body/arm/companion subsets can share images. Weak cache
entries do not keep retired meshes resident. Image allocations reserve their
actual Vulkan memory requirements against min(1 GiB, largest local heap / 4),
with rollback on upload/registration failure and deferred mesh retirement.
Counters expose resident source images/bytes, budget/rejections and actual
textured/fallback draws. A requested boolean is never readiness evidence.
The first upload uses the existing graphics queue with a synchronous idle wait;
asynchronous streaming/performance optimization remains open. UI descriptors,
pixel geometry, last-in-pass order and teardown are unchanged.

A successful upload submit followed by an unconfirmed idle wait retains its
command, staging buffer and image in one inline pending entry. No further image
upload is started; preparation retries completion even when texturing is OFF.
Only SUCCESS or DEVICE_LOST permits release. Before any backend recreation or
teardown destroys children, a private guard retries three times; persistent
unconfirmed completion terminates without unwinding the pending resources.
See [queue completion](https://docs.vulkan.org/refpages/latest/refpages/source/vkQueueWaitIdle.html)
and [command-buffer lifetime](https://docs.vulkan.org/refpages/latest/refpages/source/vkFreeCommandBuffers.html).
This is a source-reviewed lifetime fix; actual GPU OOM fault injection remains
open. Unsupported materials also retain finite nonnegative emissive factors in
the real fallback UBO, covered by the CPU regression test.

CPU tests cover exact PNG channels/straight alpha/row order, JPEG tolerance,
invalid/truncated/oversized inputs, three image source forms, normalized UV1,
texture/sampler linkage, material metadata, unsupported transforms/alpha,
image sharing through two actual skinning frames, content identity and budget
rollback/overflow. The original animation import test's texture-index-2 contract
remains; its previously dangling texture reference now has a valid embedded PNG
and three texture records. No assertion was removed or weakened.

The matched visual gate uses [M01 concrete](https://polyhaven.com/textures/concrete)
and [M02 metal](https://polyhaven.com/textures/metal) to require authored local
color/roughness detail that follows UVs and geometry instead of screen-space
noise. Compare texture OFF/ON at fixed camera/sun: character clothing/skin,
M4 receiver/grip, FR17 UV1 materials, emissive on/off, normal on/off and camera
yaw/pitch/roll, game FOV 55/74/105, portrait/landscape, resize and two in-flight
slots. Verify supported OPAQUE maps, explicit BLEND/MASK/transform fallback,
shared-resource retirement/re-registration, budget exhaustion, and R2 shadows
OFF/ON without changing UI. Record validation-layer output, resident bytes,
upload cost and frame timing. Metallic reflections from P01/P02 are future
criteria, not a claim for this slice. Reference images remain local references.
Historical screenshots are not a matched baseline. Full exact-source engine,
consumer, hosted CI and real-device visual gates must be recorded separately;
no graphical launch or visual acceptance is claimed here.

Local technical validation: complete separate GCC 13.2 Release headless
engine/server/sandbox and 9/9 CPU tests pass, as do the complete SDL3/Vulkan
library build/install and all 27 Vulkan 1.0 SPIR-V module checks. A sequential
consumer-content probe loads all 36 required Nemisis assets and decodes all 79
images with this importer, preserving UV1 in 39 primitives and the one NCAR
transform. Full game integration and real-device validation remain separate.

Known inherited boundary: baked nonuniform glTF node normal transforms still
use the old importer behavior. The instance inverse-transpose correction is
preserved; this slice does not claim a repair to baked nonuniform source nodes.

## Phase 5 R4 bounded direct material light candidate

The opt-in MATERIAL_TEXTURES fragment path now derives the surface-to-eye
direction from the existing frame eye and actual world position. It evaluates
isotropic GGX distribution, height-correlated Smith visibility, Schlick Fresnel
and Lambert diffuse for the existing sun/fill directions. The dielectric/metal
mixture uses dielectric F0 0.04, base-color metal F0, squared perceptual
roughness, and zero metal diffuse. Its formula references are the official
[glTF Appendix B at 521a91d](https://github.com/KhronosGroup/glTF/blob/521a91d491f02bb7db7d445b35f591d09d2a64ce/specification/2.0/Specification.adoc#appendix-b-brdf-implementation)
and [Khronos BRDF reference at 74aaf40](https://github.com/KhronosGroup/glTF-Sample-Renderer/blob/74aaf40853dd92c554101e4f9f17ba1a13d12367/source/Renderer/shaders/brdf.glsl).
This is a direct single-scattering approximation, not an exact energy-conserving
or complete environment/reflection model.

The existing 0.04 perceptual roughness floor remains a numerical approximation.
Safe normalization rejects zero/nonfinite eye and half vectors; negative/zero
view/light cosines produce no direct response. An equivalent GGX denominator
avoids cancellation near the sharp peak. The incident cosine is folded into
Smith visibility before multiplication, avoiding an unnecessary grazing-angle
intermediate overflow. Sharp ideal directional highlights can still be very
bright before the existing tone curve; antialiasing/filtering remains separate.

Sun incoming strength remains the existing unitless 1-ambient control; fill uses
its existing intensity. R2 visibility attenuates the whole direct sun response,
including diffuse and specular; it does not shadow fill, ambient or emission.
Ambient stays a documented nonmetal diffuse approximation. The old artistic
rim/specular scalars remain active in the legacy path and are unused by this
opt-in BRDF. Sky exposure/sun intensity do not become calibrated mesh radiance.
Existing sampled MR/normal/UV, factor fallback, emissive-before-Reinhard and
single sRGB output conversion contracts are unchanged. No new renderer API,
UBO, push layout, descriptor, upload, pipeline owner, asset or queue is added.

The new private GLSL include is the only additional CMake shader dependency.
The complete fresh SDK compile/spirv-val gate passes all 27 modules: all
23 baseline modules and both textured vertex modules are byte-identical to
frozen R3; only the two textured fragment modules change. At exact runtime
92394956a26d74dd18c9bb2e00292bc02ea169ad, complete new-directory Release
headless engine/server/sandbox and all 9/9 CPU suites pass (1.38 seconds).
The complete separate actual SDL3/Vulkan engine/server/sandbox build/install
also passes. Hosted checks, the combined consumer and real GPU numerical/visual
gates remain separate.

Independent CPU design calculations use Smith's lambda form rather than the
shader's visibility expression. For unit front-facing light/view, base red 0.5
and roughness 0.5, the reference cosine-weighted red response is 0.2037183272
for dielectric and 0.6366197724 for metal, matching their analytic values.
Swapping light/view preserves the BRDF after dividing out the incident cosine.
Rough metal has a broader lobe than sharp metal, and the grazing/zero-vector
reference cases remain finite. These are reference calculations only: no C++
formula copy or source-pattern check is registered as a shader execution test.
Actual GPU evaluation/readback is still open.
Comparisons must account for the existing UNORM16 roughness/metallic packing.

After the combined R3 gate, matched captures should hold light/material/exposure
fixed while moving the eye: highlights must follow eye and roughness, not world
Z. Sweep dielectric/metallic endpoints and roughness, camera yaw/pitch/roll,
180-degree mesh rotation, nonuniform scale, normal maps, R2 shadows and SDR
presentation formats; preserve UI output. Existing M01/M02 references motivate
surface response differences; P01/P02 reflections remain future work. Very dark
metals without environment illumination are a limitation of this direct-only
step. IBL, probes, material extensions, transparency, two-sided normal policy,
baked nonuniform source normals and HDR/exposure redesign are outside scope.

## R5a: opt-in scene-global specular sky IBL

`RenderFrameInfo.skyEnvironmentReflectionsEnabled` is appended and defaults to
false. It requires the existing material texture path, a valid perspective
camera, SDR attachment and an enabled finite procedural sky with its actual
graphics pipeline available. A missing/failed sky pipeline suspends generation
and uses R4, without resetting failed-attempt limits. This bounded step
adds global sky reflections to the R4 material BRDF; it supplies no local-object
reflections, transmission/glass, diffuse irradiance, reflection probes or LOD.

The immutable source reproduces the actual sky's world-direction gradient,
horizon height/power, haze and directional cloud function **before** display
mapping. RGB inputs are linear, finite, nonnegative and bounded to 64; values
outside that slice limit explicitly fall back to R4. Horizon/power/haze/cloud
and exposure use exactly the existing sky clamps. Sky exposure multiplies this
radiance once. The sky's exponential display mapping is excluded; material
lighting still uses its existing Reinhard and single sRGB conversion. The entire
direct sun disc/glow term is excluded to avoid adding R4 sun lighting twice.
Camera position/yaw/pitch/roll and sun motion cannot invalidate this sun-free
source. The source is a global distant sky, so objects and nearby covers cannot
appear in these reflections or occlude this environment term.

Fixed CPU generation produces a 128-square six-face RGBA32F cube with eight
GGX-prefiltered roughness mips, 64 Hammersley samples per filtered texel, and a
64-square RG32F BRDF LUT using 128 samples per texel. The LUT integrates the
same height-correlated Smith GGX/Schlick response as R4. The shader evaluates
prefiltered radiance along `reflect(-V,N)` at roughness times maximum mip,
multiplied by the split-sum `F0*A+B`. No image codec, third-party asset,
additional queue or new renderer framework is involved. The established
[Khronos sample IBL path](https://github.com/KhronosGroup/glTF-Sample-Renderer/blob/74aaf40853dd92c554101e4f9f17ba1a13d12367/source/Renderer/shaders/ibl.glsl)
and [Khronos IBL sampler](https://github.com/KhronosGroup/glTF-IBL-Sampler)
provide the primary method references. This slice does not include their
multiple-scattering compensation or additional material lobes.

The source must match on two consecutive prepares. Attempts are separated by
at least two seconds, including failures. Successful matching sources never
regenerate. Transient failures get at most three attempts per source activation;
after that R4 remains until a source change or explicit feature/source off/on.
Pending-upload or camera suspension only breaks consecutive observation and
cannot reset/bypass that attempt limit. A changed/invalid source immediately
stops using a cached map that does not match. There is no per-frame generation
or retry. The first LUT is reused across source changes. Raw generated data is
2,129,888 bytes with LUT (under 2.1 MiB),
and work/sample counts are fixed. Generation and synchronous upload can stall
the opt-in/configuration frame; runtime logging records their combined CPU
elapsed time and actual shared image residency. These logs are not GPU timings.

Float cube/LUT sampled-image and linear-filter capabilities, image dimensions,
mip/layer limits and image-format support are checked before generation.
Unsupported formats use R4 without a fake LDR/HDR substitute. All image memory
uses the existing actual `VkMemoryRequirements.size` budget with rollback;
`residentMaterialImageBytes` and budget/reject counters include environment
allocations and retained pending uploads. `residentMaterialImageCount` still
counts cached glTF source images. The last valid cube/LUT remain cached while
the feature is off, bounded to one of each plus at most one replacement/pending
upload. Old images/sets are replaced only after a successful graphics-queue
completion wait. A submitted upload with an unconfirmed wait retains its image,
staging and command in the existing pending owner, stops subsequent uploads,
and uses the existing early resize/shutdown completion guard. No UI or R2
descriptor/lifetime ownership changes.

Two additional fragment variants reuse the existing textured vertices and the
unchanged 128-byte push constants. Private global set 2 has exactly two sampled
bindings. Existing 80-byte frame UBO offsets stay intact; previously unused
parameters y/z at byte offsets 68/72 carry readiness/maximum mip.
`skyEnvironmentReflectionsReady` is true only when an indexed draw was actually
recorded with the matching sky pipeline/descriptors; its draw counter measures
those commands, not requested instances or proof of GPU execution.

The small initial gate passes the production CPU generator/contracts and all
29 compiled Vulkan 1.0 SPIR-V modules. All 27 existing modules are byte-identical
to frozen R4, including both textured fragments. The production CPU tests cover
world cube axes/shared edges, exact pre-tone sky poles/exposure, immutable
source rejection and rate limits, constant-radiance conservation at every mip,
finite LUT endpoints and roughness broadening. Their measured total was about
1.53 seconds on this machine; this includes two complete CPU cube generations
and is not a GPU/real-frame timing. Full engine/hosted/consumer builds and actual
device sampling, validation layers, OOM injection, GPU numerical comparison and
visual/timing gates are still pending at this source handoff.

At final runtime 58752506783976541f78fad47a0dd09e4350791f, the complete fresh
GCC 13.2 Release headless engine/server/sandbox build and all 10/10 CPU suites
pass (2.99 seconds). The complete separate actual SDL3/Vulkan engine/server/
sandbox build/install passes all 76 steps. All 29 generated modules validate
for Vulkan 1.0 and all 27 previous modules remain byte-identical to frozen R4.
There are no new compiler warnings; the inherited unused sandbox helper warning
remains. Source/lifetime review covered ownership/budget/pending/descriptor/
teardown, retry transitions and the shader's nonpositive-NdotV guard. These
checks do not execute a Vulkan device or sample a cube on the GPU.

Frozen standalone packages are under
`C:/Users/Administrator/.codex/tmp/phase5-render-r5/package-headless` and
`package-vulkan`; their `lib/libnovacore_engine.a` SHA-256 values are respectively
`be05b8428ea808a796db59628adf5634f6e90e305c6c85a0f2df3daa685ab358` and
`280a92e97f6f62bf0dec8b20254ddc0ca3191f52e8a7c7190f4613f93826e52f`.
Hosted final-head checks and the combined consumer gate remain separate. No R3,
R4 or integration review package/shader directory was overwritten.

Matched future captures must hold geometry, material tint, lighting, camera and
exposure fixed while toggling R4/R5a. Neutral-tint metal/dielectric patches and
actual weapon materials should show the authored sky/ground directions,
eye-dependent Fresnel and broader rough reflections without arbitrary white
metal boosts. Check yaw/pitch/roll, 180-degree mesh rotation, nonuniform scale,
normal maps, R2 shadows, sky changes/off, resize and both SDR output formats;
the UI must remain stable. Reference S01
([clear sky](https://polyhaven.com/a/hausdorf_clear_sky)), S02
([sunset](https://polyhaven.com/a/bambanani_sunset)) and M02
([metal](https://polyhaven.com/textures/metal)) motivate sky orientation and
roughness contrast. No reference image is copied into assets. Historical
screenshots are not a matched baseline, and sky IBL cannot meet local-object or
glass aspirations in P01/P02. GPU/visual gates remain open while GUI is paused.

## Performance Goals

Target hardware:

* 1080p and 1440p
* Stable 144 FPS on mid-range GPUs

Renderer should expose profiling for:

* Frame time
* GPU pass timings
* CPU extraction
* Culling
* Upload cost
* Draw submission
* Presentation latency

Vulkan frame profiling is opt-in through `RenderFrameInfo::cpuTimingEnabled`
and `RenderFrameInfo::gpuTimingEnabled`. After `endFrame()`, `cpuTimings`
reports CPU wall time in the backend, the frame fence, resource preparation,
image acquire, command recording, queue submit, present and any swapchain
recreation. Application frame preparation and the gap between `beginFrame()`
and `endFrame()` are outside `backendMs`. Present timing measures the driver
call. `presentAccepted` means Vulkan accepted the request, while display scanout
is unobserved. A sampled attempt that skips submission has `submittedFrame == 0`.
Use `attemptedFrame` to count each sampled attempt once. Match individual CPU
and GPU samples by `submittedFrame` because GPU timestamps arrive when the
submission's frame slot retires. Timing is unavailable on the debug and null
backends.

Vulkan GPU skinning accepts a mesh-space palette for a registered dynamic mesh
with its original glTF bind geometry. Initial use prepares immutable bind
buffers and independent palette and vertex buffers for each frame slot. Steady
updates copy only the palette. Computed vertices feed both the color and depth
passes. GPU poses use conservative submission until animated bounds are
available. The renderer retains CPU updates as a fallback for unavailable
compute, unsupported meshes and exhausted storage. Skinning buffers can use up
to 192 MiB or one thirty-second of the largest device-local heap, whichever is
smaller. `gpuSkinningResidentBytes` includes buffers still awaiting safe release.
`lastGpuSkinningDispatchCount`, `lastGpuSkinnedVertexCount` and the retired
`skinningMs` GPU interval report work for profiling.

Build the optional `novacore_vulkan_skinning_parity_tests` target with Vulkan and
glslc, then run it with the generated `skin_mesh.comp.spv` path as its argument.
It uses a compute queue and reads back the results without opening a window.

Triangle primitives can declare two optional reduced index accessors in
`extras.novacoreIndexLods` in medium-to-far order. All tiers retain the original
vertex storage, skin and material. The backend shares the additional index
buffers across instances of the same imported primitive. Set a world instance's
`geometryLodHeightMeters` to its nominal visible height to enable the selection.
The world pass switches around 165 and 80 pixels of projected height and the
shadow pass around 240 and 115 pixels. Both use radial camera distance so caster
selection also works off-screen. Missing or invalid optional data falls back to
the closest available detailed tier.

## Future Roadmap

M2:

* Depth-tested world box primitives
* Camera push constants
* Mesh uploads
* Indexed drawing
* First synchronous device-local GLB upload path
* Renderer-owned mesh resources
* Mesh upload queue
* Mesh residency stats
* Deferred mesh destruction
* Resize-safe swapchain recreation
* Backend frame stats for debug UI integration
* Compact per-frame world lighting controls
* Depth-tested world debug lines
* Vulkan UI rect, line, and bitmap debug text primitive submission
* Uniform buffers

M3:

* Descriptor-backed texture and material resources
* Streaming upload budgets
* Expanded directional lighting
* Shadow mapping
* Frustum culling
* GPU resource streaming

M4:

* Forward+
* Clustered lighting
* Compute-driven culling
* Reflection probes
* GPU-driven rendering

## Acceptance Criteria

The renderer is considered production-ready for its milestone when:

* Vulkan initializes successfully.
* A 3D greybox primitive scene renders through the Vulkan path.
* Swapchain recreation is stable.
* Meshes upload correctly into device-local memory.
* Camera movement updates without artifacts.
* Descriptor allocation remains leak-free.
* Multiple frames in flight execute correctly.
* Debug overlays and menu/HUD primitive UI coexist with world rendering.
* Dedicated servers continue functioning without renderer initialization.
