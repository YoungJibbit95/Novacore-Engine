# Recovery progress

## Physics · Stable character sweep contacts · 16 December 2026

MOV27-PHYS advances PHY-P01a on cb0e209. CharacterSweepHits owns narrow
phase and the early contact window. CharacterSweeps retains stepping and
clipping. The private split leaves the public SDK unchanged. The earliest
fraction now anchors all simultaneous contacts. World corners retain both
sweep planes even when the collider ID is shared. Corrected contacts can
change hashes, so run prediction and authority against the same revision.

The focused GCC run reproduced 15 failed checks before the fix. All six
permutations at two spacings and both world-boundary planes passed after
it. The 18 existing KCC_TRACE lines matched across extraction and fix.
The standalone Windows MSVC Debug build without SDL, Vulkan or sandbox
passed 32/32. Before advancing either consumer pin, verify Nemisis movement
replay, collision and authoritative match tests on this candidate.

## Assets · Attributed glTF records · 15 December 2026

AST08 extends the glTF metadata validator from #161 (daeef38) for
CC BY 4.0 sources and project meshes incorporating credited material.
Use the exact license label CC BY 4.0 or original_project_asset + CC BY 4.0.
The validator requires attribution, the canonical license_url,
an HTTPS link in external_assets[0] and a modifications note. Use
"none" for an unchanged source. Unknown labels remain rejected.
Credit validation is local. The publisher still reviews provenance
and carries the original notices with any distributed files.

The four appended metadata fields require clients to rebuild.
The standalone MinGW Debug suite passed 30/30, including parsed scalar
and malformed link cases. Next, pin the merged revision in Nemisis for
the Iris presentation and repeat the Ready and deployment smoke tests.

## Vulkan · Mesh visibility and presentation · 15 December 2026

RND18 adds RenderFrameInfo.gpuDrivenMeshes (off by default). A single compute
dispatch builds indexed indirect commands for world geometry, view models
and directional mesh shadows. The GPU tests trustworthy primitive and range
bounds in local space. Animated geometry without reliable bounds and the
view model stay visible. A rejected command has zero instances. CPU work
still includes coarse visibility, material and geometry binding, LOD choice
and recording. This is a hybrid renderer. It does not compact or globally
sort the stream, and has no depth-based occlusion pass.

Two fence-retired slots hold up to 16,384 commands each (about 4.25 MiB
before allocation alignment). Capability, allocation or capacity limits
keep direct drawing available. Profiled rejection counts cover color and
shadows together. Join completed GPU frame IDs to submitted serials before
comparing counts. The GPU shadow timer includes the shared culling dispatch.

With CPU profiling enabled the renderer reports long accepted Present calls
at shutdown. It retains up to 32 longest calls at or above 6.06 ms and
samples the graphics fence after each such call without waiting. These are
CPU timings. A signaled fence does not measure display scan-out.
NOVACORE_PRESENT_MODE=mailbox4 requests an optional fourth image on eligible
mailbox surfaces and keeps two graphics slots. Automatic selection keeps
the existing image count. The immediate mode is an explicit tearing tradeoff.

The direct and GPU validation probe produced identical 16-frame captures.
On the frozen Nemisis Aurelia #176 route with new plant LODs, the indirect
and direct Balanced captures were identical at eight viewpoints. The ninth
differed in 63 pixels by at most two channel levels. Use independent timing
runs without capture and validation to decide which path to enable.

## Vulkan · Optional linear world rendering · 15 December 2026

RND17 is opt-in. The existing SDR path is the default. RendererCreateInfo
selects linearHdr, linearHdrScale, materialBlockCompression and a
materialStreamImagesPerFrame quota. Query the actual dimensions and
linearHdrActive before enabling frame effects. The SDR presentation,
UI, game simulation and public content format remain unchanged.

* The world renders to RGBA16F with a shared final tone curve. A five-tap
  spatial filter resolves a smaller world target to native output. This
  is not HDR display signaling. The existing post filters are separate.
* WorldHistoryPass keeps two images and reprojects camera motion from
  depth with a centered eight-step jitter. A cut, resize, disabled pass
  or explicit reset invalidates reuse. Dynamic vertex draws tag the
  opaque output and invalidate both current and previous reprojection.
  This prevents stale skinned history. Independent object velocity
  buffers and pose motion vectors remain future work.
* The same compute pass adds a bounded six-sample diffuse bounce and
  roughness-weighted local screen reflections. Depth normals, visibility
  and receiver color are estimates. Geometry behind the camera and
  thin occluders can be missing. Existing sky lighting remains available.
* A compute pass filters and compacts eligible box batches in source
  order, then submits indirect draws. Mesh and shadow paths retain
  their existing visibility policies. In the 257-box visibility probe,
  all six Vulkan frames matched the CPU reference byte for byte with
  three instead of six color draws and three unchanged shadow draws.
* BC4 and BC5 store eligible linear images after a CPU quality check.
  A resumable material cursor limits new image work per frame. An
  individual upload still waits on the queue. The tracked material
  budget excludes world and temporal attachments.

The native RTX 3070 Ti validation fixture exercised a moving dynamic
mesh, camera pan, history toggles, native resize, HDR, GTAO and FXAA.
Both the covered and vacated regions matched the same-jitter reset
control exactly on the two comparison frames. Synchronization validation
and SPIR-V validation passed. Recheck the integrated game route and
the real A1 model on each profile before raising defaults.

## World surfaces and Vulkan material storage · 15 December 2026

RND16 adds a `surface-pbr` opt-in for a catalog texture. A cooked
`surface.jpg` or `surface.png` then requires `surface.normal.png` (tangent
XYZ, OpenGL +Y) and `surface.orm.png` (visibility, roughness, metallic).
The companions use the same project-root, type and 16 MiB per-image
checks as the base. Missing or invalid inputs leave the previous
material intact. The game and Studio use the same box construction API.
The UV repeat is applied once to all three images. Imported meshes keep
the existing color-only override and their authored data maps.

The packed ORM shares one linear sample. Vulkan can store linear RGBA
images in filtered RG8 when B and A are each identically zero or one
across the entire image. A view swizzle reconstructs the missing channels.
Unsupported devices or other channel patterns retain the existing paths.
The upload cache retains the logical format. No descriptor layout,
shader, collision or world schema change is required.

The standalone MSVC Debug build passed 29 checks with the optional
World Editor, including transactional placement, per-face UV repeats,
shared ORM sampling and lossless storage boundaries. Native acceptance
uses matching Nemisis Aurelia views with the tag enabled and disabled.
Check both reduced image counts and fallbacks under the chosen image
budget. The material changes lighting without changing the silhouette.

## Vulkan · Directional shadow recording · 15 December 2026

RND-SH04B remembers the last command buffer and depth pipeline during
serial caster recording. A new command buffer, a mesh/box change or a new
pass always gets a bind. Both pass boundaries clear the state. Every
caster still receives its original constants, buffers and draw commands.
An intervening graphics pipeline bind would require invalidation here.

The standalone MinGW build passed 25 tests including interleaved command
buffers, handle reuse, empty passes and pipeline changes. A Release game
and World Studio also linked against the changed Vulkan implementation.

On a private desktop an instrumented Aurelia camera run counted 686,731
caster calls across 1,113 directional passes including warm-up. The previous
path bound the pipeline on each call. The candidate recorded one bind in
843 passes and two in 270 (1,383 total). The 13 sampled 1920 × 1080 frames
at intervals of 30 from frame 740 to 1,100 were byte-identical to the
reference, with the same 2,084-object content, animation and 2,048 shadow
resolution. Instrumentation and camera overrides are local to the test.
These counts measure redundant CPU commands. They do not measure a gain
in GPU time. Repeat on the dressed park route before attributing any
frame time change to this optimization.

## Studio · Inspector to catalog · 15 December 2026

STU05 adds **Find in Assets** to the World inspector. A mesh reveals its
asset. A textured box reveals its surface. Successful reveals reset
conflicting browser filters, select the catalog record, and scroll to it.
Missing or empty references disable the action. It changes no transform,
world selection or document history.

The five MinGW editor commands passed. On MSVC Release, two ImGui probes
started with a query matching nothing, selected a [fluted column](studio-reveal-15.jpg)
or the main ground box in the 1,981-object Nemisis study, pressed the real
inspector button and found the exact mesh or paving texture row in a catalog
of 350. Both kept the selected object's transform controls. Private desktop,
injected ImGui events, no OS input certification. A separate local capture
using mismatched player headers and objects required a rebuild. The rebuilt
pair passed. No runtime resource or serialization change.

## World · Radial surfaces · 15 December 2026

WLD04 adds a headless C++23 terrain patch and an offline OBJ bridge. A
radius-six crater uses a smooth bowl to 75% of radius, then rolls down
from a raised rim. The outer edge meets adjacent flat tiles at y = 0.
The CPU query samples the actual triangles, including the shared diagonal.
The engine stores no scene-specific recipes or textures.

Build target `novacore_terrain_mesh` in a standalone checkout, then run

```text
novacore_terrain_mesh crater 6 1.8 0.65 64 2 crater.obj
novacore_terrain_mesh hill 6 1.6 0 64 2 hill.obj
```

Arguments after shape are radius, depth or height, rim height, even grid
size (16–256), meters per tile and destination. Values are in meters with
Y up. Keep the patch centered on the unmodified ground plane. The square
footprint replaces its ground tile. An existing plane would hide the bowl.

MinGW Release passed 25 standalone tests including the CLI and invalid grid.
Both 64-cell exports passed import as 4,225-vertex / 8,192-triangle meshes
in a [native Vulkan authoring study](radial-surface-15.jpg) with the Nemisis
f69cefa schema-3 loader and separate unshipped assets. Each terrain mesh
uses 233,504 bytes of position, normal, UV and index data before upload.
This does not change player collision, replication, navigation or world
serialization. Authoritative terrain collision needs separate acceptance.

## Studio · Asset search · 15 December 2026

STU04 lets Map & World and Content Browser combine search words in any
order. It preserves category counts, the existing ASCII case folding and
the indexed fields. Try `FOUNtain  aur  landmarks` with Nemisis f69cefa.
The query selected only env_aur_fountain from 341 assets in both workspaces.
[Native Content Browser capture](studio-search-15.jpg).

The five editor commands passed on MinGW Release. MSVC Release probes sent
ImGui input on a private desktop and verified the Content preview with 4,850
vertices and 27,648 indices. World showed the same mesh and Return to Map.
These checks do not cover OS text input or add Unicode case folding.
No consumer pin, schema or runtime changes. Next check larger plant selections.

## Material frame layout and packing · 15 December 2026

RND165-M2 extracts the private [Vulkan material frame](../../engine/src/render/vulkan/materials/MaterialFrame.hpp)
from material image management and shared math. The existing texture owner
retains memory allocation, mapping, descriptor sets, slot lifetime and binds.
No shader or API change. Compare against 2ee1066d9a2beefdb6968680ed78a970b3818b5b.

The original writer and extracted code produced identical bytes across
48 cases covering the world, viewmodel, panorama and alignment gaps.
The standalone Debug suite passed 22/22. On RTX 3070 Ti, three raw
1280 × 720 game frames were bit-identical before and after the extraction
with the same Aurelia market content from Nemisis 41aa02f and local Release
consumer. This capture holds the game code constant on the earlier e324f70
development build. The Studio viewport advances clouds using elapsed time.
Its three-frame launch is a smoke check. Use the fixed renderer replay for
pixel parity. Continue to treat residency and in-flight upload state as
separate responsibilities when reviewing the remaining texture code.

## Directional diffuse sky fill · 15 December 2026

RND165-L1 is an incremental material improvement on 371cfa2. The broader
[RND-04 lighting work](../development/nexus/engine/tasks/RND.md#eng-b302726c)
remains open. A private lighting policy estimates a bounded vertical gradient
from the authored sky and ground. Textured surfaces use this gradient while
the environment cube is inactive. The material frame grows from 464 to 480
bytes. Rebuild shaders and runtime together. The public API stays unchanged.

An instrumented local Windows Release build used the Aurelia solo study from
Nemisis c3003ed with local gameplay edits held constant. The same 11,009
camera samples ran twice per version after 720 warmup frames, from market to
north court, pavilion, court and gallery. RTX 3070 Ti at 1920 × 1080 with
FXAA, 4x anisotropy, 1024 shadows, 1 GiB image limit and sky reflections off.
The comparison replaced the two affected objects and shader binaries.

| Frame interval in ms | p50 | p95 | p99 | Peak | Over 6.06 ms |
| --- | ---: | ---: | ---: | ---: | ---: |
| Baseline A | 2.375 | 3.066 | 3.804 | 6.124 | 1 |
| Baseline B | 2.309 | 2.995 | 3.623 | 7.400 | 1 |
| Sky fill A | 2.320 | 3.065 | 3.763 | 13.515 | 1 |
| Sky fill B | 2.317 | 3.064 | 3.791 | 7.394 | 2 |

World GPU time at p95 was 1.469/1.480 ms before and 1.479/1.477 ms after.
All runs used up to 504,537,088 tracked image bytes without budget rejects or
fallback draws. The 13.515 ms frame included 10.783 ms waiting on a fence.
This isolated spike did not repeat at the same sample. Investigate fence and
presentation tails under a populated workload before claiming sustained 165
FPS. The captures use a fixed camera path, without live multiplayer load.

## Dense scenes on small texture budgets · 14 December 2026

[RND-02](../development/nexus/engine/tasks/RND.md#eng-c963a833) remains open.
A 512 MiB match can consume most of its space on 1K materials before 2K
character and environment assets arrive. At up to 512 MiB, once 64 images
are cached and at least three eighths of the budget is used, eligible new
images of at least one megapixel may start one mip lower. Smaller, odd-sized
and original-level-zero inputs keep their previous behavior. The original
headroom rule also applies. Resident textures are never rewritten.

In the local 245-placement Nysa private match on Nemisis 5974e30, a MinGW
Release RTX 3070 Ti comparison at 1280 × 720 recorded 51 rejected allocations
before the change and zero after it. Tracked image memory fell from
536,745,472 to 481,205,760 bytes with 152 cached images instead of 136.
Both runs reached tick 960 with three remote operators. This is a trade of
some near detail for more complete materials. It cannot guarantee that
arbitrary layouts or a sequence of different maps will fit.

## Late material uploads on Nysa · 14 December 2026

[RND-02](../development/nexus/engine/tasks/RND.md#eng-c963a833) remains open.
The 1 GiB and larger tiers now use one coarser base on eligible first uploads
when less than eight RGBA bases remain, capped at 128 MiB of headroom.
Smaller tiers retain their earlier threshold. Skip downsampling when even a
single-channel reduced base could not fit. Vulkan allocation requirements
still determine admission. No forced eviction or automatic promotion.

A local MinGW Release comparison on RTX 3070 Ti, 1280 × 720, used the edited
Nysa layout with 219 Studio placements and the private 2v2 menu flow. Compared
with the prior policy at the same 1 GiB cap, rejected allocations fell from
14 to zero, resident images rose from 149 to 152 and tracked image memory
fell from 1,073,639,936 to 1,014,242,816 bytes. Both runs presented three
remote operators through tick 960 and released them on exit. The local map
overlay is excluded from distribution. Results depend on content and order.

## Material budgets · 14 December 2026

[RND-01](../development/nexus/engine/tasks/RND.md#eng-7a184f4b) and
[RND-02](../development/nexus/engine/tasks/RND.md#eng-c963a833) remain open.
The first upload of an eligible material may use a single coarser mip on
effective budgets below 1 GiB. Keep non-mipmapped consumers at their original
level zero, including shared occlusion and metallic/roughness images. Charge
the real allocation and retain the explicit fallback on exhaustion. The choice
depends on load order and lasts for the image's lifetime. Dynamic eviction,
re-promotion and geometry streaming remain future work.

On RTX 3070 Ti at 512 MiB the Nemisis development menu flow retained 69 images
with 461.5 MiB allocated and zero rejected requests. The same flow previously
rejected 49 requests. Verify with a 512 MiB start, then Automatic. Compare the
active cap and reduced-image count in Graphics. Run the glTF material tests
and inspect a mixed-sampler scene under Vulkan validation before changing the
policy. The default 1 GiB tier keeps full detail after [#142](https://github.com/YoungJibbit95/Novacore-Engine/pull/142).

[#143](https://github.com/YoungJibbit95/Novacore-Engine/pull/143) handles one
transient device loss during creation. Runtime loss remains a separate failure.
[#144](https://github.com/YoungJibbit95/Novacore-Engine/pull/144) exposes current
image use in Studio. [#145](https://github.com/YoungJibbit95/Novacore-Engine/pull/145)
adds approximate cloud attenuation to direct sunlight in the opt-in solar sky.

## Native pose publication · 13 December 2026

[eng-dcb03efd](../development/nexus/engine/tasks/ANM.md#eng-dcb03efd) on
[server main #130](https://github.com/YoungJibbit95/Novacore-Engine/pull/130)
(`f2c757d52db159d2b83022d6c142bb0fb7770622`). Native playback commits
validated local and global buffers together. The runtime and pose revision
identify that publication. Callers must still validate derived palettes
before exposing them. This is a source-compatible change requiring a rebuild.

The first fix reproduced 13 failed assertions on the original code. Independent
review of `1928336` found two more paths. Commit `0d8dc8b` rejects global
overflow in corrected poses and loop motion outside the supported cycle range.
The focused C++23 suite passed under GCC and Clang ASan/UBSan. A 32-step
60 Hz idle-to-aim comparison on the A1 observer and arms matched the original
palette and socket hashes. The const correction API uses a temporary global
buffer to protect caller output. Regular updates reuse runtime-owned storage.
The PR records exact consumer results. Pending-sample recovery in the game
and interruptible transitions are separate tasks.

## Dedicated server smoke · 13 December 2026

[eng-a91d1c42](../development/nexus/engine/tasks/SRV.md#eng-a91d1c42) at
`c0537a88e06440591c07a517b0cf4f67bd8d5f8a` bounds the headless sample by
completed world ticks, including catch-up batches. On MSVC Debug the standalone
process fixture failed on `416737b` and passed at 3 and 120 ticks on the change.
Seven invalid invocations returned 2. A separate Windows Ctrl+C run stopped
after 138 ticks with status 0. No shared application or match-host changes.
[Consumer register](../development/nexus/reference/Revisionsregister.md)
records the starting revisions. The PR tracks exact-head suites and review.
Next, investigate the server-only build boundary (SRV-P05a). Scheduler
telemetry still needs NET-P01.

## Architecture planning · 13 December 2026

The [development plan](../development/nexus/README.md) connects 288 engine,
94 Studio and four integration tasks to 155 game tasks. The source export
contains 2,940 subtasks and 1,863 acyclic dependencies. At intake engine
`b1d639714f68d0d472e1cf8e9c56786522a390ef` supports schema 4. Nemisis
`2abcee7e51987c221c7bb60c9b6f2874d54ce116` still consumes
`4957f2de14a10a8a49c74bc18d77e3904e5375bf` for both targets. Next, record
candidate results for both consumers before considering a pin update.

## glTF accessor decoding - 4 December 2026

Runtime commit `a20cf8152498edf8a33cda89867d2a9ceed0f1ee` moves the shared
buffer-view and typed accessor readers into `engine/src/assets/import/gltf/`.
The mesh, image, LOD, skin and animation importers still use the same readers.
The public headers, fixture inputs, diagnostics and decoded layouts are unchanged.
Scene hierarchy and material assembly remain in `GltfDocument.cpp` (1,422 lines).

The dependency-light Windows Release baseline (GCC 13.1, tree identical to
`b5ac8148a1fc7d7dc8e4014be1ab71a1562840df`) and candidate (MSVC 19.44)
each passed all 17 CTests, including materials, skinning, animation and malformed
input. The candidate SDK also installed successfully. Running
`novacore_gltf_animation_import_tests` on both builds gave the same three
`GLTF_TRACE` lines: `16334335841493916149` twice and `source-errors-preserved`.
Use `[gltf-import-parity]` in the PR body to run the matched Linux replay.
The next import boundary is scene-node hierarchy and matrix evaluation.

## Native reference shell and verified interaction

[Studio shell #108](https://github.com/YoungJibbit95/Novacore-Engine/pull/108)
merged as `1840b84df4c4dc142f5645c4b5833ca9e6eb7fd2`. World, Character,
Skeleton & Animation, Engine Diagnostics and Content Browser now run in the
native project shell. The visual comparison enlarged the default Animation
timeline and restored readable bounds and identifiers in narrow inspectors.

Two interaction regressions were reproduced during review. A cancelled mesh
drag and a keyboard-confirmed numeric field could leave document shortcuts
blocked by the navigation highlight. The unchanged native placement suite
passed after the routing fix. The X11 focus-order test now sends a discrete
Tab stroke because holding Tab advances through multiple fields. It verifies
the edited Y value, keyboard save and undo after reopen.
[Nemisis native gate 46848505400](https://github.com/YoungJibbit95/Nemisis/actions/runs/46848505400)
tested engine `02205e10` and game `ac065ce2`. The two production pins and
reference captures are in [Nemisis #106](https://github.com/YoungJibbit95/Nemisis/pull/106).
The shared vault tracks owner review, the remaining workspaces and physical
HiDPI coverage.

## 2026-12-02 · Studio checkpoint 05

The original consumer #93 timed out after loading the A1 operator. The
combined unfixed consumer reproduced the missed tab press in run
46828162762. The ImGui regression reproduced pointer entry and mouse-down
in the same frame and exercised disabled input. [Engine #100](https://github.com/YoungJibbit95/Novacore-Engine/pull/100)
merged as `492e19cfbad6d39029aec1a1c747a8e48a2c3a70`. [Engine #101](https://github.com/YoungJibbit95/Novacore-Engine/pull/101)
added the native design review and skill registry at
`d99cc6819f53046b87ddee5a4153648ddd60567f`.

[Nemisis #97](https://github.com/YoungJibbit95/Nemisis/pull/97) merged as
`3a4cf4c24d18ad163377cca5afd4d9820e2bbe2a` with both pins on `d99cc68`.
All six X11/lavapipe interaction suites passed, including dirty-map
save/reopen, the seven-piece room and clip playback.
[Merged-main run 46833818319](https://github.com/YoungJibbit95/Nemisis/actions/runs/46833818319).
On Windows the exact PR consumer `69ad48c` passed eight full-tier checks.
The RTX 3070 Ti also opened the selected saved room in Animation, preserved
the input map hash and closed through the normal window interface.

The separate visual defect was reproduced in a native capture. The green
collision capsule and three hitboxes obscured the model. [Engine #103](https://github.com/YoungJibbit95/Novacore-Engine/pull/103)
merged as `10c780194e9228b44760ab93d090035fea1c6702`. Native consumer
`b5a8ab8023d449b9fc55f8c66682c64df1a6ebc0` and engine `21f30f22`
show seven submitted primitives, 31,177 vertices and 80,754 indices. The
reviewer compared bind and walk captures at 1280 × 800. The three clip
deformation hashes matched the unfiltered import.
[Visual consumer run 46833498722](https://github.com/YoungJibbit95/Nemisis/actions/runs/46833498722).
Follow up on clipped numeric inspector fields and depth-obscured skeleton
lines. Owner visual acceptance and high-DPI review remain open.

## 2026-12-01 Studio production checkpoint 04

Observed Main: NovaCore `786884bc59a87d11fad54572be7e723fb23d1861`,
Nemisis `ac1bdda5b4596dcebb297e0ebcf801a356c84db6`; both game Main pins
remain `569e1b62e6fe00d15b335e1a5f54b99dee027013`. The latter wall commit
is not an ancestor of Engine Main: Engine #91 was merged to the gizmo
dependency branch, not Main. Do not treat the game validation merge as a
production pin migration. Main was unchanged by this checkpoint.

- Engine [#94](https://github.com/YoungJibbit95/Novacore-Engine/pull/94),
  `312e517b5f5c99ebe6c49ad23412fec0c886968a`: Main tree plus exact 13
  wall blobs and original wall history as second parent. Compared both
  branches from common base 5f834ba; no overlap with 31 Main-side changed
  paths. Exact-head engine runs 46757090489/46757090444/46757090441 all
  succeeded. Nemisis validation-only [#91](https://github.com/YoungJibbit95/Nemisis/pull/91),
  `d148299a48390bc3f24eac77d25b4120d191acc2`, two candidate pins only,
  all three runs 46757157553/46757157385/46757157643 succeeded.
  Engine #94 is ready for independent review; not merged.
- Nemisis [#92](https://github.com/YoungJibbit95/Nemisis/pull/92),
  `b39dec8da71c3198cdb862ab5e009db886bdc2f0`: canonical
  tools/Launch-NovaCoreStudio.ps1 resolves exact paired engine pins from
  latest game revision, uses isolated worktrees, MSVC x64 Debug build,
  verified executable/build stamp, fail-closed validation and persistent
  personal layout. Explicit candidate refs and cached NoUpdate mode;
  no silent pin updates or stale executable fallback. Shared
  tools/studio/Run-StudioValidation.py runs the five existing native X11
  suites in CI with logs and revision/hash JSON reports. Local Windows
  full tier adds CPU/KCC and game Vulkan checks, not the X11 suite.
  Main-push CI verifies engine Main ancestry. Windows launcher safety
  contract 46759262970, shared native roundtrip 46759263003 (job
  143043192153), and physics 46759262968 succeeded. Headless 46759262955
  was still running. No complete local Windows launch claimed.
- Engine [#95](https://github.com/YoungJibbit95/Novacore-Engine/pull/95),
  `e2a7d4f20c4b6e9fefa659463351b7a7bdce909b`: native World and Engine
  Diagnostics workspaces, stable docking IDs, retained world state and
  independent UI/input ownership, cancellation/gesture guards, explicit
  roadmap labels. Diagnostics reads real available renderer counters and
  timings; absent samples remain unavailable. All three exact-head CI
  runs 46758379295/46758379004/46758378831 succeeded.
- Engine [#96](https://github.com/YoungJibbit95/Novacore-Engine/pull/96),
  `dee7d329fda67d161d3d76dd6d3b19c7e012c82e`: Character and Skeleton &
  Animation workspace candidate. Catalog-backed single-skin GLB import,
  immutable skeleton/clip assets, existing AnimationRuntime evaluation,
  CPU skinGltfMesh into reusable dynamic renderer output, joint/pose,
  material, dimensions and socket inspection, bind/clip/play/pause/scrub/
  loop controls. Release character GPU handle outside these workspaces;
  resume from evaluated CPU pose. No keyframe/rig authoring or FPS adapter
  claim. Headless 46759157804 and Jolt 46759157541 succeeded; native
  46759157706 pending. Exact Nemisis validation-only [#93](https://github.com/YoungJibbit95/Nemisis/pull/93),
  `42680b38b1d1ab6ef6d79c8326af73a3cdecca01`: new real X11 workspace suite
  tests dirty map/history isolation, actual operator chr_a1_stylized_operator_01,
  clip deformation hashes, pause/scrub, bind pose, return to World and
  persisted layout. Windows 46759519413 passed; native 46759519476,
  physics 46759519496 and headless 46759519490 pending at observation.
- Engine [#97](https://github.com/YoungJibbit95/Novacore-Engine/pull/97),
  `e86575f4cce1a7d86126199634091fc76deb2bf9`: two-corner grid-snapped
  rectangular room, floor, optional ceiling, real doorway with lintel and
  separate blocking walls. Preview and commit use the same validated
  geometry. Ordered object delta batch appends all pieces in one undo/redo
  transaction; IDs remain stable, invalid batch leaves state unchanged.
  Existing world schema; independently editable boxes, not full selection
  grouping. Engine runs 46760499297/46760499462/46760499282 pending.
  Nemisis validation-only [#94](https://github.com/YoungJibbit95/Nemisis/pull/94),
  `7ba385e5cb96316bd3f81be22a4732dbf1a90f24`: native room interaction,
  exact bounds/undo/reopen and game map validation, plus matching geometry
  KCC doorway and adjoining-wall sweep. Windows 46760718373 passed;
  native 46760718368, physics 46760718202, headless 46760718291 pending.

Next: finish exact-head CI, fix actual failures, independent review and
physical/manual acceptance. Merge Engine #94 using history-preserving
merge, verify the wall source files and ancestry on actual Main, then make
a fresh game production pin PR setting both pins to the verified reachable
revision and rerun game CI. Never merge validation-only Nemisis #91/#93/#94
with temporary candidate pins. Integrate launcher and workspace/room slices
after their prerequisites and reviews, then migrate native regression test
changes without candidate pins. Multi-selection, generalized group edits,
collision proxy metadata authoring/runtime agreement, rigging, First Person
and richer animation authoring remain open. No account usage reading or
local Windows/physical GPU available; direct git network unavailable in
the sandbox, remote GitHub connector used. No fabricated acceptance.

Owner start command after launcher and production pins are integrated:
`.\tools\Launch-NovaCoreStudio.ps1`. Until then use an isolated checkout of
the published game validation branch and explicit candidate refs as
documented in Nemisis docs/NOVACORE_STUDIO_LAUNCHER.md; do not overwrite
owner's working tree or treat a candidate as a release.

## 2026-11-30 Studio production checkpoint 03

Observed Main: NovaCore `5ec6f3ec783fc0e35bb7176429969a8c5e68acdc`,
Nemisis `fed5a71dac62bd59a55daa05d88277689d4f6983`. Both actual game
main pins still `d8dbcbccd8c7409ed4507acb3cb35152c5563ef5`.
Engine #82–85 integrated; game #80/#81 integrated. Surface validation #84
and obsolete migration #86 all three workflows green; do not merge obsolete
or temporary pins. No Main writes or merges initiated by this checkpoint.

- Nemisis [#87](https://github.com/YoungJibbit95/Nemisis/pull/87),
  `0825482c813498b3e1afcbfe9c742790fdeaab18`: clean production migration
  on actual Main, both pins to reachable integrated engine 5ec6f3e, exact
  surface test blob `6cb945ce436c1b42149b938bfecef0bab398c1bd`. Only three
  files changed. CI 46421572446/46421572576/46421572329 all passed; ready
  for independent review. Preserve with playable #82 reconciliation
  (73ddcad native/physics passed, headless failed at observation); no map,
  gameplay or asset modifications. Supersede #84/#86 after production acceptance.
- Engine [#89](https://github.com/YoungJibbit95/Novacore-Engine/pull/89),
  `5f834ba1486830f45a6278eab4e8736c0b18f325`: native transform module
  (document/TransformEdit and viewport/gizmos/TransformGizmo). Q/W/E/R
  edit modes; axis/plane translation, true local/world rotation composition,
  ray-plane rings, local/uniform scale, snapping, hover/active overlay and
  single history transaction with exact cancellation. 18 paths. ImGui
  v1.91.9b-docking inspected, external ImGuizmo pin not verifiable locally;
  no extra renderer/dependency. Translation projected basis, X-ray overlays,
  no depth occlusion or world-axis shear scaling. All three hosted workflows
  46422402969/46422403012/46422403108 passed.
- Exact native consumer Nemisis [#88](https://github.com/YoungJibbit95/Nemisis/pull/88),
  `b4d3401129802e8412303116278de7cdbb9e989b`, stacked on #87. All three
  workflows 46422721647/46422721553/46422721511 passed. Native job
  141861736396 confirms actual X translation, Y ring rotation, uniform scale,
  Save/Space isolation, Escape, one-step undo/redo, reopen and runtime
  check; preserves earlier picking, grid and surface tests. Software Vulkan
  only; no physical GPU/manual or independent review claim. Never merge
  temporary pins.
- Engine [#91](https://github.com/YoungJibbit95/Novacore-Engine/pull/91),
  `569e1b62e6fe00d15b335e1a5f54b99dee027013`, stacked on #89. First native
  two-click wall tool in construction/WallTool, snapped dominant X/Z,
  height/thickness controls, exact wireframe, cancellation, repeated walls,
  one blocking WorldBox/history edit, no new schema or runtime. 13 paths;
  all three workflows 46423316877/46423316975/46423316970 passed.
  Nemisis [#90](https://github.com/YoungJibbit95/Nemisis/pull/90)
  `33d5607367cda84b32189d9f91eb319224e08937` adds separate real X11 wall
  construction/save/reopen/game smoke and actual KCC sweep fixture of
  identical dimensions. CI 46423605858/46423605715/46423605788 pending at
  checkpoint. Temporary validation pins; do not merge.
- C3.1 public AuthoredCollision.hpp and canonical builder inspected;
  C3.2 #87 candidate upright yaw is separate engine-owner work. Coordinate
  one versioned metadata/persistence contract with engine/game/artist
  (PR comment 7279206361). Scientific asset IDs not found on current game
  Main code search; no fabricated files or registration. Mesh proxies
  remain non-persisted/non-integrated; do not infer blocking from visuals.
  Multi-selection, active drag rotation, rooms, doors, modular kits and
  mesh collision authoring remain open. Wall primitives already use actual
  supported authored box contract.
- Next executable steps: read #90 full logs and fix actual failures; obtain
  independent review and local/physical acceptance, integrate #87 and
  engine #89 then #91 in gated order, migrate exact consumer tests/pins to
  integrated Main, and verify post-merge CI. Advance transactional group
  editing and collision authoring after shared metadata/C3.2 agreement.
  Local Windows workspace unavailable; direct git ls-remote failed DNS.
  Account allowance unavailable; no fabricated remaining percentage.
  Manual isolated candidate launch from Nemisis worktree at #90 head:
  `tools/Launch-WorldEditor.ps1 -StudioUi -CandidateRef "editor/studio-wall-construction-cp03" -SaveAs "studio-cp03.world.json"`.

## 2026-11-30 Principal engineering checkpoint 06

Observed Main: `0189ac26fd9598414f6bea82ef62d9bfdb773443`, including R4 #80 at
`0d4c978aa55debed41f4ce155a1adb886a81960c` and Physics C2 #81. Git compare
against studio/local-sync-20261129 reports 29 Studio-side and 110 Main-side
commits; this is divergence, not a count of missing features. Parallel
integration merged #73–77 and #79–81; no force-push or production game pin
migration initiated here. Nemisis #82 is still a draft playable-integration
candidate and its owner continues updating it.

- R4 [#80](https://github.com/YoungJibbit95/Novacore-Engine/pull/80): extended
  actual playable integration #79 (`5d191122efb95f7d4a80eb49cc57419d6830532b`)
  with 34 exact modern Studio blobs from df7c1acce94064474c5cbf3d7792bc37564e213a,
  plus five integration files. Preserved Main editor, public projection/picking
  and SDK contracts. Backend 3510 -> 2526 split lines. First candidate
  0396fcf75768b3030fbd7248d1817dd599703285 passed all four workflows; exact
  Main-ancestry head 3b23a22cbea1f84ca426c01b4011a3635a8b1103 also passed
  all four (46417563361, 46417563320, 46417563336, 46417563294). Integrated as
  0d4c978aa55debed41f4ce155a1adb886a81960c. Native job 141844044507: 32-frame
  capture, seven surface checks, 33 pipeline frames, 608 skinning bytes,
  1280 material bytes, 12 successful pipelines. Same-run staging cache
  24 -> 1 allocation, 1572864 -> 65536 cumulative allocated bytes,
  4.00115 -> 2.76667 ms software Vulkan diagnostic; no new historical FPS,
  physical-GPU or peak-VRAM claim.
- C2 [#81](https://github.com/YoungJibbit95/Novacore-Engine/pull/81), exact
  head e2f88bd4248d7cf3d20df05a444feb146fb5ecc0: CharacterSweeps.cpp (592
  lines), CharacterProbes.cpp (278); controller 1390 -> 534 split lines.
  Existing arithmetic/API preserved. Reusable explicit PR opt-in or dispatch
  replaces hardcoded replay branch/commit. All four workflows passed
  (46417210377, 46417210460, 46417210392, 46417210390). Same-run matched job
  141842838640: rounded high-speed sweep hash 4092116806120523479, corner
  11442399152544984025, 120-tick replay 2230666197585992907, motor state
  4062779871168109563, moving supports 45/45 ticks, steps, ramps, wall and
  mantle queries and authored ground matched exactly. Integrated at Main above.
- B5.3 [#83](https://github.com/YoungJibbit95/Novacore-Engine/pull/83), runtime
  head b5ee8e538dfa9c56a4bf274b7ab688264a8f6602: private MeshPass,
  MeshDrawMath and shared GpuMeshResources, borrowed pass inputs, unchanged
  resource allocation/lifetime ownership; backend 2526 -> 2127 split lines.
  Same resident mesh exercises world and textured viewmodel; native job
  141845054168 confirms actual draw. All four original-head workflows passed
  (46417861289, 46417861268, 46417861333, 46417861263). Cross-run RGB hashes
  for normals/base colour match R4 exactly; Lit phases 7/19/31 are stable
  within each run but differ across revisions (R4 28a5e267a2cab4686c0deb21978a32878146cc9ab0d32a8e6fe9f34b3e9c5919,
  B5.3 fd5a92431bfe78731bff8e0822f25e826aa37b229f7863fa1116ccfaff79379d).
  DO NOT infer visual parity or merge. Reported in PR comment 7278466731.
  Exact new head 427e65b0579afd0b2fcaee2750b00edb49d77a33 adds opt-in
  [renderer-pixel-parity] same-run baseline/candidate RGB comparison,
  changed-pixel counts/max RGB delta/SHA and artifacts; identical surface
  and mesh/viewmodel fixtures. Runs 46419015117/46419019531 pending; new
  head's other workflows pending. Diagnose any matched Lit mismatch before
  B5.4 shadow/compute/post execution or B6 lifetime ownership extraction.
- C3 [#84](https://github.com/YoungJibbit95/Novacore-Engine/pull/84), head
  0bc5c0e7d429151c14cd217af6e6dfec7595fbf5: public AuthoredCollision.hpp,
  private physics/authoring/AuthoredCollision.cpp, authored collision test.
  Explicit compound local boxes, positive nonuniform scale, offsets, exact
  signed-axis quarter-turn rotations T*Ry*Rx*Rz*S, stable identity,
  transactional invalid-input rejection; no arbitrary-angle AABB approximation.
  Canonical boxes feed KCC and optional Jolt fixture; not yet an editor/game
  metadata integration. Native editor workflow 46418713724 green, headless
  46418713633, Jolt 46418713788, modern renderer 46418713694 pending.
  Mechanical replay intentionally skipped for this additive behavior package.
  Require actual Jolt test execution and metadata-owner agreement; C3.2
  arbitrary yaw needs true narrow-phase, not a visual-mesh collider shortcut.
- Nemisis [#82](https://github.com/YoungJibbit95/Nemisis/pull/82) original
  head baf7d12d1e0a186da15c9fce9267908e2c9b6ac1 restores real map assets
  (132 GLBs in tree vs 47 on preserved Studio), owner reports local seven-map
  play evidence. Observer LOD Git blob 1265e644deeadf06eaba9fdb81d512d95229446a
  and graphite blob 02104e5ffe43e814b3c407324b11ca4fed491a28 match recovery;
  normal PNG differs from regenerated candidate (14044 vs 14160 bytes).
  Original native UI and round-trip passed; headless 55/57, Jolt 46/47,
  failed hosted match due missing Python module and headless rifle-ready
  projection/hand-occlusion assertions. No asset-binding failure in that run.
  Game [#83](https://github.com/YoungJibbit95/Nemisis/pull/83) head
  f02d53ed9812d793fd7db050e5b4c328db86c9ee restores exact original
  tools/match_test_network.py blob f657ad318c337237b761192d40b65c12cf4983df,
  both original pins unchanged; runs 46418200352/46418200363 pending.
  Game [#85](https://github.com/YoungJibbit95/Nemisis/pull/85) head
  537da8fb072e5b0008e17bc9588644debaea2c9b changes only both temporary pins
  to exact R4 head 3b23a22cbea1f84ca426c01b4011a3635a8b1103; native
  round-trip 46418221751 passed, headless/Jolt 46418221917/46418221767 pending.
  Compare against #83, not the moving #82 owner branch. Never merge #85
  as a production pin migration. #82 advanced independently to
  73ddcad76b87c89ebfade52ce7e4dbd1c035e8a2, new CI pending.
- Gates: direct local Git DNS blocked (exit 128); actual repository writes
  via authorized GitHub operations, hosted checks via Actions. No independently
  commissioned review, physical GPU run by this agent, or account-wide usage
  meter. Preserve original tests, no manufactured placeholders, no blind merge.
  Next: resolve B5.3 matched pixels; finish C3 actual KCC/Jolt/metadata gates;
  compare repaired exact Nemisis consumers including rifle-ready regression;
  then B5.4/B6 and C3.2 true oriented collision. Preserve existing main
  contracts and review concurrent branch changes before each package.

Independent physical validation: use a clean checkout of the exact candidate
on a workstation with SDL3, Vulkan validation layers and an actual hardware ICD.
Configure with `cmake --preset linux-clang-debug -DNOVACORE_ENABLE_SDL3=ON -DNOVACORE_ENABLE_VULKAN=ON`.
Build the existing native pipeline/surface probes and run them without a
software-ICD override; use the matched replay workflow's capture settings
for equal baseline/candidate fixtures. Record physical device/driver,
validation errors, capture hashes/deltas and timing separately; then run
the actual game on both repaired exact consumer pins. Hosted software
Vulkan success does not replace these gates.

## 2026-11-30 Principal engineering checkpoint 05

Observed integrated main `472d7cc0845aa7acf1985f9fc360cd84506fe92a` (includes #69 and #71); integrated studio `df7c1acce94064474c5cbf3d7792bc37564e213a` (includes #68, #70, #72). Git common ancestor fbbbfb3a18e945c28c2dc0bc7c5a8d8f8d541f56; studio 25 ahead, main 93 ahead, 123 changed Studio-side files. Not one renderer yet. Nemisis main 45bc31abbbbde4147e2de2dce8ba4e39b1f3e467; no production pin change by this checkpoint.

- #68 integrated at effad797890a4e47da6e1bfe1cd8803008517d4b. #70 refreshed head 53f378b27936929346aac89b9a5b01ca8ac88287: all 3 hosted workflows passed; integrated at e926d7b747940dbb6439c0ad3a20549e1909aab0. #69 merged at 5e415f636cc6551b2600c6152a5dce89fb3ed938: existing policy heading consolidated, not a new rule system. #71 merged at main above; studio editor lead owns Nemisis #78/#80.
- B5.2 [#72](https://github.com/YoungJibbit95/Novacore-Engine/pull/72), head 67f41d0f62475a58e693bb26c75a779b6b623d14, all 3 hosted workflows green (46413542371, 46413542375, 46413542381). Integrated into studio during checkpoint at df7c1ac above by parallel integration lead. Private vulkan/passes/environment/EnvironmentPass.cpp/.hpp: sky, projected contact shadows and world/viewmodel light impulse recording; borrowed inputs, exact original math via RenderMath, same shader/order/depth reset. Backend 2674 -> 2526 physical split-line count on candidate. Native software-Vulkan fixture exercised actual passes; no measured FPS or matched physical visual evidence.
- R1 [#73](https://github.com/YoungJibbit95/Novacore-Engine/pull/73), 76b3ff2c578e1df27a22076ab1964bbc8ee329ca: exact eight Studio animation/skin-palette source/header/test blobs forward-ported to main base f9f584b9c8fb3718262f0c580f091146f2a94ff9; main had not modified these paths since common ancestor. Prepared poses, immutable skeleton binding and palette reuse, no editor/render/shader/CMake changes. Hosted headless/Jolt/native editor green (46413754364, 46413754420, 46413754409); independent review/exact compatible game consumer pending.
- Physics C1 [#74](https://github.com/YoungJibbit95/Novacore-Engine/pull/74), b600e84ce91b9d88c903b478ee8b3d88345d7d24: private physics/character/CharacterGeometry.hpp (inline canonical AABB/ramp math), CharacterContacts.hpp/.cpp (contact normalization, deduplication, stable ordering and hash). Controller 1647 -> 1390 split-line count; no rotated collider support or physics policy change. All 4 workflows green (46413989927, 46413989965, 46413989959, 46413990059). Matched same Ubuntu Clang fixture built on baseline f9f584b9 and candidate: sweep hash 11442399152544984025, resolve hash 13598206875794621714, 120-tick replay hash 2230666197585992907, final motor-state hash 4062779871168109563, maximum contact count 2; exact equality and reverse insertion parity. Job 141831877724. Keep evidence, generalize/remove branch-specific comparison workflow before merge; rerun exact CI/review/consumer gates. No performance claim.
- R2 [#75](https://github.com/YoungJibbit95/Novacore-Engine/pull/75), 8babfdf8d6e747a73799c6b9b6e881a0a15a9606: exact Main public CameraProjection.hpp blob 6cafeb2a233197ce3ecd764658ae92a83f568d49, verified matching struct and math; replace Studio private duplicate with aliases, retain Studio viewmodel projection. 46 private lines removed, compile-time type identity. Hosted CI green (46414227834, 46414227893, 46414227700); candidate pending gates.
- R3 [#76](https://github.com/YoungJibbit95/Novacore-Engine/pull/76), 57ba2c252766bdeaf3b5e35295010737e39ba3b2: same Main surface inspection probe and seven-phase pixel checker, Studio's existing BGRA capture converted losslessly to P6 RGB. Validate exact repeated Lit frame within the run, textured/fallback normals, base colour and magenta HUD; no renderer replacement or shader changes. Hosted runs 46414504741, 46414504750, 46414504848 pending at record time. This is the gate for preserving the Studio material-frame inspection instead of Main's instance-bit path during renderer reconciliation.
- Nemisis #78 exact head 172c2964ff5f875780f956f3c69114cd1c590331 all four workflows green; #80 remains temporary validation, Studio lead owns both. #74/#77 closed unmerged; original pin failed missing APIs before runtime. #79 still open; verified artifacts do not constitute clean-checkout asset recovery. Nearest pre-B1 Studio renderer baseline to evaluate is eab92c55c9b9f71ded5b4e9cb7748816d0278b44 (actual #51 base), not assumed runtime-compatible until identical repaired consumer build/test. Remaining original map assets required; do not weaken tests.
- Next executable sequence: finish #73/#74/#75/#76 reviews and exact applicable CI/consumer gates, rebase or merge latest shared dependencies without force-push, confirm R3 pixel test before a main-based renderer cluster integration. Preserve Main editor/picking/WorldMeshDraw and modular CMake/SDK, use Studio device/pipeline/presentation/resources/lighting/skin/LOD/bloom/capture/timing implementations, reconcile shader and render ABI as one tested contract. Preserve both test sets. Then B5.3 mesh/viewmodel extraction, B5.4 compute/shadow/post execution and C2 character sweep/probe decomposition. Local git DNS blocked (git ls-remote exit 128); no physical GPU, independent agent review or account-wide usage telemetry available. Work remains candidate-only unless confirmed integrated by GitHub.

## 2026-11-30 Principal engineering checkpoint 04

Actual remote state: engine main `cac2d00b112a4585019ba2595d2dd692829d30fd`
includes editor #62 and #63 (asset browser, static GLB preview and placement);
main still has the public B2 renderer. Engine studio
`f191bc9843892da53d728c78e99e6ec873eca22f` includes B1–B4.3; its tree is
identical to validated #65 head `80924d9d24487dd2d7baa83310dcf24237f49a91`
(tree `486c9e1d19904d797dedf43eddf3e0451687c785`). Integration lead merged
#64 at `74b7e5a7b5cbf8e86160b17840bb418e847d4d74` and #65 at f191bc9
during this checkpoint. No merge or shared pin change was initiated by this
agent. Nemisis main `45bc31abbbbde4147e2de2dce8ba4e39b1f3e467`, production
pins observed at `b46eb7e589469374a6a2fe4a40467c202d59c679`; original game
studio `0a268c8e7c55a5e9417900d1429fc85429efb5bd`, original pins
`413f73997f6f498a6793fb999a104bd39f49c515`. Main/studio renderer unification
and full consumer, independent and physical-GPU gates remain open.

- B4.2 [#64](https://github.com/YoungJibbit95/Novacore-Engine/pull/64), exact
  `835d77cc090ae2feeb3a8c512c04400da466d95b`: private TransferCompletion
  policy separates accepted, rejected, device-lost and unknown submit/wait.
  Never publish before confirmed completion. Retry unexpected wait results
  (three attempts, not a bounded wall-clock wait); retain resources and
  fail-stop on unresolved completion, consistent with existing texture
  upload policy. Device loss is terminal, not successful publication.
  Context/renderer/shutdown guards; fault-injected CPU policy tests.
  Initial standalone exact test passed Clang 17 warnings-as-errors/ASan/UBSan.
  Hosted green: 46406714239, 46406714195, 46406714296.
- B4.3 [#65](https://github.com/YoungJibbit95/Novacore-Engine/pull/65), runtime
  `4f555b4f157b6fcc16e0764822d3cdf4d97d697a`, head 80924d9 above: private
  vulkan/resources buffer operations, transfer commands (reused command
  buffer/fence), upload owner (geometrically grown coherent staging cache,
  actual retained allocation cap 4 MiB), explicit visibility and error
  handling. Oversized requests use transient staging; no asynchronous queue,
  new thread or public API. All four previous buffer transfer call sites
  migrated. Green: 46408800351, 46408800266, 46408800282. Native llvmpipe
  (LLVM 20.1.2) run: 24 x 64 KiB, same fence implementation, cache off/on;
  allocations 24/1, cumulative allocated bytes 1572864/65536; total ms
  2.76596/1.92964, p50 ms 0.096775/0.0718795, p95 ms 0.125858/0.111601.
  Exact device readback, one command allocation, 24 fence waits, zero
  normal queue-idle fallbacks, budget and cleanup checks passed. This is
  95.8% fewer staging allocations, not historical/hardware FPS or peak VRAM
  evidence; sample ordering/warmup confounds latency.
- B5.1 [#68](https://github.com/YoungJibbit95/Novacore-Engine/pull/68),
  runtime `3631dfde8ef494e87410a478e425455dd9cfb75f`,
  fixture head `4b02b838a4de73a7f206168ed01f18de852b899e`: first private
  vulkan/passes/DebugOverlayPass, borrowed pipeline/layout/extent and
  spans for rectangles, bitmap text and lines; preserves glyph table,
  push constants, order, bloom, native UI and render-pass ownership.
  Backend 2817 -> 2673 physical lines (not a performance metric).
  Mechanical and test commits separate. Native 46410551818 and headless
  46410552029 green; Jolt 46410551864 must be checked at exact head.
  Native fixture exercises all three debug overlay inputs; no physical-GPU
  image comparison. Remaining oversized backend/GLB parser/KCC ownership
  boundaries are real follow-up packages, not arbitrary size quotas.
- Nemisis #75 historic exact consumer c80302f1886385ca7e59fc4df09609193029326b
  green. #74 original head c3418a04f521c5f1d098387ef3e972ba39b2ec90
  failed missing observer index LOD payload and missing generated lore
  map GLBs (runs 46402288859/46402288860). Unchanged-source/original-pin
  control [#77](https://github.com/YoungJibbit95/Nemisis/pull/77)
  fb68da3b78130b4fdcd628112a4a8917db9fc6e9 also failed
  (46406341089/46406341090): missing LOD plus old engine API gaps in
  animation, audio and renderer; cannot run the same Jolt fixture with
  that stale pin. Missing assets are proven absent from the source tree.
- Asset restoration [Nemisis #79](https://github.com/YoungJibbit95/Nemisis/pull/79),
  head `64689a5ccc0376e1d302f32af2a26be935d95f62`: original normalized
  observer and meshoptimizer v0.25 revision
  6daea4695c48338363b08022d2fb15deaef6ac09 regenerate exact recorded
  228303-byte zlib payload (SHA-256
  aee3ef83baa3b748d730e394e0bbcca3956c807c34020c25f4c65cdacd6ef336).
  Metadata unchanged. After this restore #74 B4.2 head 88e89b5436ef2523bbbf48a3e6d2233965e5f09e
  exposed missing rifle finish; Jolt Ubuntu 44/45 tests passed, dev asset
  bindings failed. Existing rifle bake recipe reproduced twice with
  NumPy 2.2.6/Pillow 11.3.0 (reproducible chosen toolchain, historical
  output hashes unavailable). Authored source blob 0cccde5bc5fe17eeec25bf99a12d648c0999c84b.
  Restored normal PNG 1024x1024 SHA-256
  1c0918d2e6e00bcf6a30f39771b4218e1d1037fa114c9e17146a53f03b3d31fe,
  graphite JPG 2048x2048 SHA-256
  28a423039a405233ca8ed6d552518c6f64cf517cce86b71139d309cda9c33351.
  Recovery verification green 46410737779/46410737866. Consumer and
  asset-owner visual acceptance still required. Validation-only #74 now
  `95de5cbf81996ad52980ecc895aa0b9675871636` with B4.3 candidate pin and
  all three restored binary blobs; rerun 46410883299/46410883285.
  No test disabled, no placeholders, no production migration.
- Remaining asset owner blocker: 81 lore-map metadata records and zero
  corresponding GLBs in the preserved game studio Git tree; source texture
  directories assets/source/textures/lore_industrial and lore_surfaces have
  README only. Restore original source images/GLBs from the artist's local
  archive (including leaf-spray inputs), run the existing
  tools/assets/cook_lore_maps.py pipeline, verify stable IDs, metadata,
  transforms/materials/triangle counts, near/far LOD and native dev asset
  bindings. Do not regenerate substitute art from metadata.
- Permanent continuous structural modernization rules are now recorded in
  AGENTS.md, modular architecture, skill and executable roadmap on this
  main-based documentation candidate. Sync into the unified studio baseline
  alongside reconciliation without overwriting studio-only ownership rules.

### Next local integration gate (checkpoint 04)

No access to the studio workstation, physical GPU, independent reviewer or
account-wide usage readings. Use bounded work, preserve the 5% reserve.
On an independent clean checkout, fetch and check out the exact B5.1 head
above. On Linux with SDL3/Vulkan dependencies and an actual hardware ICD:

```sh
git fetch origin architecture/studio-b51-debug-overlay-pass
git switch --detach 4b02b838a4de73a7f206168ed01f18de852b899e
cmake --preset linux-clang-debug -DNOVACORE_ENABLE_SDL3=ON -DNOVACORE_ENABLE_VULKAN=ON -DNOVACORE_BUILD_TESTS=ON
cmake --build --preset linux-clang-debug --target novacore_vulkan_backend_lifetime_tests novacore_vulkan_skinning_parity_tests novacore_studio_pipeline_probe novacore_studio_swapchain_probe novacore_studio_upload_probe --parallel 2
export VK_INSTANCE_LAYERS=VK_LAYER_KHRONOS_validation
build/linux-clang-debug/novacore_vulkan_backend_lifetime_tests --native
build/linux-clang-debug/novacore_studio_pipeline_probe
build/linux-clang-debug/novacore_studio_swapchain_probe
build/linux-clang-debug/novacore_studio_upload_probe
```

Run in a real desktop session, select/record the hardware device (not
llvmpipe), repeat the skinning test with the compiled shader path from
studio-renderer-native.yml, check zero validation messages and manually
compare fixed scene/bloom/overlay/resize/capture on the same hardware.
Compare repeated p50/p95/p99 frame and upload timings, bytes, allocation
counts and resident memory under matched settings. Validate exact candidate
consumer in both dependency-light configurations, optional Jolt, installed
SDK and native editor-to-game round trip after restoring authored maps;
preserve existing tests and coordinate both pins only on reachable
integrated engine revision. Next executable renderer package after gates:
B5 world primitive/sky or skinning recording pass with explicit inputs;
continue texture/resource retirement separately and then B6 coordination.
No render-graph replacement. Reassess independent KCC/importer candidates
with their owners, not a speculative parallel rewrite.

## 2026-11-30 Principal checkpoint 04 — initial historical observations (superseded above)

- Observed main cac2d00b112a4585019ba2595d2dd692829d30fd, studio fdd7cbc658245c2028e5cad4fcb7368d0902c434; #56/#60/#61 integrated into studio, #58/#59/#62 into main. Nemisis main 45bc31abbbbde4147e2de2dce8ba4e39b1f3e467 and studio 0a268c8e7c55a5e9417900d1429fc85429efb5bd.
- B4.2 #66 candidate 876a05b764c39d8b83afa0dffbeb5c146e532949 checks transfer completion with bounded retries; success alone permits publication, device loss rejects upload, persistent unknown completion terminates without freeing pending objects. Backend shutdown follows same terminal policy. Five injected completion-state cases registered; fresh CI and independent review pending. No asynchronous staging or speedup claimed.
- Nemisis #74 original runs 46402288859/46402288860 failed missing project_observer_index_lods.bin.zlib and 30 asset binding assertions; updated head 88e89b5436ef2523bbbf48a3e6d2233965e5f09e adds LOD file but runs 46408054780/46408054794 still fail missing rifle_graphite.jpg/rifle_normal.png and asset bindings. Previous studio pin 413f73997f6f498a6793fb999a104bd39f49c515; current #74 pin 835d77cc090ae2feeb3a8c512c04400da466d95b. Missing-file failures precede Vulkan; baseline reproduction and legitimate asset cook/publishing remain required. No fabricated asset or weakened test.
- Next: check #66 exact CI, independently review submission/device-loss and teardown policy, perform controlled prior-pin vs new-pin consumer runs, restore real missing assets with studio owner. Then implement bounded fence-based staging with actual readback, fault injection and measured latency/memory; B5/B6 and independent subsystems remain on roadmap. Local hardware and usage monitoring unavailable.

## 2026-11-30 Principal engineering checkpoint 03

Actual remote state at checkpoint: engine main `f7be8ff4bb60773a59efe4e090e4fb38b18302ca`;
Nemisis main `c27059d792fecdf50bc364803326d79460336085`. Other leads integrated
editor #44 and capability #45, but renderer #46/#47/#49 merged on the stacked
line, not main. Editor input #48 is on the editor line; both game main pins
were observed at `8c08b3e60e79e03329d1c809e7b50f7f77f0724f`. Studio B1 #51
was merged by the studio lead at `b630d09976235c96d3563cacdcbae91e950a4835`
(tree identical to validated B1 candidate d0468426). No shared ref or production
pin was changed by this checkpoint. Do not treat a merged stacked PR as main reachability.

- Public stack reachability: [#58](https://github.com/YoungJibbit95/Novacore-Engine/pull/58),
  `ac9af2f550d28500df350d08ef38739df6268875`, carries the validated renderer
  stack dc014c3b1a2cfbb92f33b8082ddadb795d34b0e3 onto the editor-compatible main.
  All hosted workflows passed: 46400263535, 46400263538, 46400263695.
  Recheck current main documentation changes and coordinate #55; no docking
  shell was pulled in ahead of its owner.
- Studio [#56](https://github.com/YoungJibbit95/Novacore-Engine/pull/56), exact
  head `980be2a10594bb9e0fa32903d67620fa48fc1273`: B2 graphics and compute
  forward-port preserving studio shader and public ABI, fullscreen sky/bloom,
  overlays, frame/material/shadow/mesh variants, actual skinning limits and
  descriptors. All hosted workflows passed (46399878936, 46399878942,
  46399878933). Native fixture exercises actual compute dispatch, material/shadow
  and bloom pipeline creation, plus original compute parity and device lifetime.
- Studio [#60](https://github.com/YoungJibbit95/Novacore-Engine/pull/60), exact
  head `95376709079214b5dafdafce4c894a4a0ef90e9d`: B3 swapchain/per-image
  semaphore, image-view and render-target/framebuffer/depth ownership; retains
  original coordinator wait and recreation sequence, overlay and present-timing
  paths. All hosted workflows passed (46401386722, 46401386763, 46401386620).
  Native fixture exercises real resize, WM minimize/restore and resumed frames;
  acquisition is suspended while minimized.
- Studio [#61](https://github.com/YoungJibbit95/Novacore-Engine/pull/61), exact
  implementation `fe5423e5a1f5e5c65f2a0fc19e25b481f974b72e`: B4 buffer
  allocation, mapped writes, allocation-limit rollback, explicit destruction,
  synchronous staging and one-time transfer commands. Native test checks
  coherent bytes, mapping cleanup and repeat teardown; existing native compute
  and graphics coverage retained. All three hosted workflows passed (46402157564,
  46402157546, 46402157594), including expanded swapchain probe. Backend physical
  lines 4989 (original studio) -> 4598 -> 3428 -> 2987 -> 2794. This is a
  decomposition metric, not measured speedup.
- [Nemisis #74](https://github.com/YoungJibbit95/Nemisis/pull/74), validation
  head `c3418a04f521c5f1d098387ef3e972ba39b2ec90`, preserved studio game
  0a268c8e7c55a5e9417900d1429fc85429efb5bd with both temporary pins on exact
  studio B4. [Nemisis #75](https://github.com/YoungJibbit95/Nemisis/pull/75),
  validation head `c80302f1886385ca7e59fc4df09609193029326b`, pins public
  combined validation tree `66c351bd29bb5d35c63317e67279ca16a7098767`
  (#58 + exact #48 code/config/build blobs, only additive docs reconciled).
  Both are validation-only, never merge. Check head-specific workflow results;
  after integration validate and pin the actual remotely reachable engine revision.
- [#59](https://github.com/YoungJibbit95/Novacore-Engine/pull/59) expands the
  existing rules, architecture skill and roadmap with modular/performance/
  scalability/modernization principles, concrete subsystem requirements and
  comparable hardware acceptance. No claim that planned capabilities exist.

### Next local integration gate (independent reviewer / physical GPU)

From an authorized local clone, fetch, inspect unpublished studio/editor changes
and use isolated worktrees; do not reset or modify a lead's active worktree.
For studio validation, `git worktree add --detach ../NovaCore-cp03 fe5423e5a1f5e5c65f2a0fc19e25b481f974b72e`.
In that worktree, on Linux with installed native deps use `cmake --preset linux-clang-debug`;
build the preset and the `novacore_studio_pipeline_probe` and
`novacore_studio_swapchain_probe` targets; execute with a physical GPU ICD,
`VK_INSTANCE_LAYERS=VK_LAYER_KHRONOS_validation`, and a normal desktop WM
(not lavapipe/Xvfb). Record driver/device, validation output, real frame counts,
resize/restore, compute, allocation/cleanup, material/shadow/bloom and timing.
Use the exact consumer commits and separate real game/editor capture of identical
scenes, warm-up and settings; report frame-time percentiles and CPU/GPU memory,
not LOC as performance. Check both pins, review dependency order #56 -> #60 -> #61
and public #58, coordinate the lead for one main-reachable studio/editor renderer
baseline; no aggregate unreviewed studio merge. Local clone/native SDK, usage
counter, independent reviewer and physical GPU were unavailable in this session.

B4 next: keep residency and retirement owners explicit; design failure-safe
transfer completion (existing synchronous `vkQueueWaitIdle` return is ignored),
then bounded staging and fence-based retirement with failure injection and
matched transfer latency/peak staging memory. Do not free in-flight resources
on unconfirmed completion, and do not replace the allocator or promise an
upload performance gain without measured evidence. Remaining B4 texture/image
and residency boundaries, then B5 recording and B6 coordinator reduction;
progress physics/ECS/animation/network/asset/editor according to measured needs.

## 2026-11-30 Principal architecture — renderer B1 capability discovery candidate

- Baseline: engine main `644355222ba622b6bd6d4383053d1dfb3d4d11a3` (merged PR #43).
  PR head `8431702702d0a655b714cece119923d403a7f448` passed headless and Jolt
  MSVC/Clang (runs 46387792924 and 46387792934) and native SDL3/software Vulkan
  editor (46387792986, including shader build, submitted frames and validation
  layer gate). Exact integrated main also passed headless and Jolt MSVC/Clang
  (46387809503, 46387809582). No physical GPU, matched screenshots, installed
  package or exact-pin consumer acceptance established in this session.
- Candidate implementation `e2ce17318d2bbf85001811790b9af234429c395b`, branch
  `architecture/renderer-b1-device-capabilities`. Private
  `render/vulkan/device/VulkanDeviceCapabilities.{hpp,cpp}` owns instance-extension
  discovery, graphics/present queue selection, swapchain support queries,
  eligibility, scoring and physical-device selection. The backend accepts a
  non-owning value result and retains instance/surface/device/queue lifetimes,
  existing diagnostic counters and initialization/shutdown ordering.
  Backend 4,007 -> 3,859 physical lines; module 174 + 44 lines; explicit render
  CMake registration. No public header, shader, pipeline state, test or wire
  contract changed. No performance improvement claimed.
- Static extraction audit: eight original definition blocks matched verbatim
  on main and studio `eab92c55c9b9f71ded5b4e9cb7748816d0278b44`. Seven definitions
  moved verbatim; physical-device selection preserves eligibility, call order,
  scores, tie policy and log messages while returning a private value. Instance,
  surface, logical-device, swapchain creation and recreation bodies unchanged.
  Existing Vulkan enumeration/error handling limitations are retained rather
  than mixing fixes into extraction. Candidate native/CPU CI, local builds,
  exact Nemisis consumer validation and independent review are not yet established.
- Studio branch `studio/local-sync-20261129` diverges from engine main and
  changes renderer initialization, pipelines and top-level CMake; no studio
  branch or local workspace modified. Nemisis main
  `46be595ea37f61154eccb38cecf7786b6e87be66` pins both engine revisions to
  `c64506061390e0bf55343a3101ba7e601b2df533`; editor/local-main-integration pins
  `962c3e97bf1f619054a2c1193af4535eb02a57e5`, editor/phase-a-roundtrip-validation
  pins `d73a657efc814cf85035638e846918be5e9b422d`, studio/local-sync-20261129 pins
  `413f73997f6f498a6793fb999a104bd39f49c515`. Do not overwrite these
  independent pins or integrate against stale studio work.
- Architecture skill now has the required YAML name/description metadata;
  actual discovery in a Codex session remains unverified. Account-wide
  Codex allowance, local Git checkout/worktree, native local dependencies and
  independent agent review were unavailable from this session. A bounded remote
  topic branch is preserved; do not merge until all repository gates pass.
- Exact next executable task: check candidate PR head CI and recheck remote/local
  studio overlap; in an isolated worktree run clean dependency-light, native
  SDL3/Vulkan with validation layers and Jolt configurations, installed package
  consumption, and both current relevant Nemisis and editor consumers against
  the exact candidate. Review the diff independently and obtain applicable
  physical-GPU/visual and lifecycle evidence before integration. Update both
  consumer pins only after verified engine integration.
- Backlog: B1 remaining instance/logical-device/debug initialization after studio
  reconciliation; B2 pipeline construction; B3 presentation/swapchain lifetimes;
  B4 GPU resources/uploads/deferred release; B5 command recording; B6 backend
  coordination. Follow with physics, asset importer, networking, ECS, animation,
  world, core and platform bounded packages. No render graph or parallel engine.

## 2026-11-22 IPv4 match transport

## 2026-11-27 · Operator skin residency and native Vulkan recording

The engine shares immutable GPU input geometry across eleven independently skinned Helion opponents. The measured allocation fell by 59.86 MiB on one client, with identical pixels on the six compared submissions. A bounded opt-in staging queue now records completed Vulkan frames, with exact per-tick capture for the offline sequence and timestamped samples for real-time playback. The first paced 6v6 recording used 123 individually identified gameplay images over 2.03 seconds. [Renderer measurements](../../../Nemisis/docs/recovery/studio/round-3/renderer.md) · [Capture and lifecycle checks](../../../Nemisis/docs/recovery/studio/round-3/capture.md) · [Multiplayer film evidence](../../../recovery/studio-round-3/network/paced-m4-preview/summary.json)

## 2026-11-27 · Directional shadow range culling

The local Vulkan renderer now rejects index ranges outside the light's clip volume for eligible opaque, full-detail static casters. On the paired Nysa route the shadow pass submitted about 19% fewer indices and its median GPU duration fell in all three day and all three night comparisons. The ten 1080p reference captures remained pixel-identical. The standalone suite passed 11/11. [Measurements, tradeoffs and device evidence](../../../Nemisis/docs/recovery/studio/round-2/renderer/HANDOFF.md) · [Integrated release](../../../Nemisis/docs/recovery/studio/round-2/ROUND.md)

## 2026-11-27 · Studio baseline and native asset inspection

The optional `novacore_asset_inspect` command exercises the public glTF loader and reports primitive, texture, skin, clip and optional index-tier data. The standalone MSVC Debug suite passed 11/11. The paired MinGW Release uses the dirty engine based on `fbbbfb3a18e945c28c2dc0bc7c5a8d8f8d541f56`. [Exact consumer inputs, workload and results](../../../Nemisis/docs/recovery/studio/BASELINE.md)

## 2026-11-20 Skeleton hierarchy validation hot path

- [NovaCore #29](https://github.com/YoungJibbit95/Novacore-Engine/pull/29),
  runtime `7a987212022ba34962bf3fe2d40c97185bd20bad` on `50eb844`, reuses
  dense visit storage across ancestor walks. The animation test checks the
  exact diagnostics for cycles, invalid parents, and depth cutoffs.
- GNU 13.2 on Ryzen 5 5500 ran CPU benchmarks with cooked M4 Ready assets.
  Median validation of the 86-joint arms skeleton fell from 0.122 to 0.019 ms
  in Release and from 0.657 to 0.167 ms with unoptimized animation and skinning
  code. The Release mixed-locomotion pose, hand IK, and skinning median went
  from 5.07 to 3.20 ms. The Debug run still spent more than a 60 FPS frame
  interval on a pose. These measurements exclude uploads and Vulkan.
- The standard dependency-light Debug engine build passed all 70 steps and
  11 CTests. Nemisis `4338fe2` passed the Release scene and both 350-tick Ready
  sequences linked with the candidate skeleton implementation and unchanged
  base objects. Both sequences retained the prior palm-contact results.
- The game still pins `50eb844`. Recheck frame presentation on an authorized
  Vulkan build when the candidate is selected for integration.

## 2026-10-19 Combined Armed Idle consumer and PH-7 evidence

- Public runtime `383505fbf283c14ded424dc7a1d6c1be47ee09e9` now has a complete
  Nemisis consumer gate at `7d6b9a57a3091bfb014d455b2aec4811d482e8d4`
  ([Draft game #37](https://github.com/YoungJibbit95/Nemisis/pull/37)). Full
  212-step Release/native-UI game build and all48 non-GPU suites pass in131.64s.
  The separate actual SDL3/Vulkan game target builds completely in310 steps.
  Combined headless Ready/material/shadow/props smoke exits0 with111 pose/skin/
  CPU-update samples per subset, one owner, zero invalid/unreachable IK and six
  props/111 native ticks. Null-backend GPU readiness remains zero.
- Merge `a211cb4` imports test-only PH-7 #27 (`c649c86`). Runtime, API, shaders
  and CMake are unchanged from383505f. Incremental complete headless build and
  all10 CPU suites pass in10.72s. Concurrent compilation makes these elapsed
  durations unsuitable as performance acceptance. Frozen public383 packages
  and the approved game EXE were not reinstalled or overwritten.
- All four hosted default/Jolt MSVC/Clang jobs pass at prior documentation head
  `4e5d7ba`; PH-7 component #27 also passes all four. Final combined test/doc
  head checks follow publication. The user granted the exact frozen game launch
  and is inspecting manually; automation is paused again at their request.
  The single uncontrolled movement/firing capture does not establish Idle,
  material, shadow, device-validation or timing acceptance. R5 is separate.

## 2026-11-20 CPU skinning of the Ready rig

Compared with engine `50eb84408f6c8e8401ff37967aee8561f419cf36`, each
positive influence now reads one palette matrix and applies its three rows to
the source position and normal together. Positions retain translation, normals
use the linear part, and both preserve the original weighted accumulation order.

On the Nemisis cooked Ready arms and body (50,068 skinned vertices), repeated
GNU x64 runs gave debug median skinning time of 34.14–36.62 ms before and
13.00–13.14 ms after. Release medians were 3.25–4.18 ms before and 1.85–2.25 ms
after. Each run used 12 warmups and 96 measured updates with reusable outputs,
alternating bind and deformed poses. Compilation elsewhere on the host ran
concurrently. These timings cover the CPU skinning call only.

All four geometry dumps (before/after, debug/release) produced the same SHA-256
for positions, normals and indices over both poses. The Nemisis Ready direct
and production-input gates each passed 350 samples. The integration playtest
still needs a full-frame CPU and GPU measurement.

## 2026-10-19 Combined material-texture candidate

- R3 final `22a421010d2e1329db54329464e1775f3f3b9f57` is integrated with #21's
  sensor/contact stack and refreshed upstream main `06d813f`. GitHub now shows
  engine #14..#18 merged externally; #19/#20/#21/#22 remain open Drafts.
  The main merge duplicated one UI include; retain its existing single include.
- Independent source review found and closed two real R3 defects: valid emission
  disappeared on unsupported-material fallback; failed upload waits could free
  pending resources. Retention now precedes child teardown, only confirmed
  completion/device loss permits release, and unattempted assets remain retryable.
  Real OOM injection, GPU resize/validation and performance remain open gates.
- The initial combined runtime `a54050e` builds engine/server/sandbox completely
  and passes all10 CPU suites in1.05s. The final upstream/caller-recovery delta is
  undergoing fresh headless and separate Vulkan builds before game pin migration.
  Existing frozen `cca45a41` shader/runtime paths are not changed.

## 2026-10-19 Combined public sensor package

- Local combined runtime `130c4fdadd05d7cb0e7d8f808deeec35f29f10fa` adds the
  reviewed #20 API to #19's UI, proper camera, R2 and Jolt integration. The merge
  retains both recovery records; no runtime conflict resolution was needed.
- Complete Release headless engine/server/sandbox build and all nine CPU suites
  pass in 1.91s. A separate installed public package builds/runs the real Nemisis
  sensor/material/impact fixture: six props, tagged floor contacts, native player
  Enter/Exit, physical closest-hit tags, reset and a 1.21828m walked crate push.
  Full game regression is running. This record-only commit changes no API/runtime.
- The prior `cca45a41` Vulkan runtime/shader/package paths remain frozen during
  user inspection. No new sensor Vulkan build or GPU acceptance is claimed.

## 2026-10-19 Phase 5 PH-7 bounded replay/measurement tests

- Branch `recovery/phase5-physics-ph7-acceptance` starts at final query head
  `87f9d77b3e06708f1ae0be00f847df4bc1628e75` (#24). Only the existing rigid-body
  test and recovery records change. Runtime/API, KCC, game, CMake, network and
  frozen packages remain unchanged.
- Same-build replay compares full position/quaternion and linear/angular velocity
  at three fixed checkpoints, plus motion/sleep/canonical/sensor flags and tags.
  A fixed off-centre impulse exercises real Z/angular motion. Owned world IDs
  deliberately differ. No cross-platform determinism or network claim.
- `grid_v2` separates awake/no-sleep and verified native-sleep scenes with the
  same 32/128/256-box placements. Thirty warmup/270 measured steps log actual
  active counts and zero static resync. The historical mixed-stack measurements
  are retained but are not directly comparable. There are no timing pass limits.
- Bounded hit-only ray and three-shape cast/overlap batches run on the 32-body
  scene in both modes: all 512 timed calls/group hit, without moving/waking the
  target. Logs report per-call median/p95 batch averages, including owned result
  costs. Miss/initial-overlap-cast performance and game-fixture timing stay open.
- Local GCC13.2/O2: exactly two testtarget build steps, first native run plus five
  serial repetitions pass, full cached 8/8 CPU suites pass in2.05s. KCC720 stays
  17925562298706474255. No new local default-off build was scheduled; prior
  disabled binary is baseline evidence only. Exact-source hosted default-off and
  Jolt MSVC/Clang gates follow publication. No GUI/graphics test or package edit.
- [Conditions and measured ranges](PHYSICS_ADOPTION.md#ph-7-local-replay-and-measurement-acceptance)
  distinguish local physics evidence from still-unimplemented prop replication.

## 2026-10-19 Phase 5 native shape query slice

- Published Draft [engine PR #24](https://github.com/YoungJibbit95/Novacore-Engine/pull/24),
  runtime `765da36906ef0c69581a6c928f7f4c3c16d2f1a2`. Exact runtime complete
  default-off MSVC/Clang [run 39176871616](https://github.com/YoungJibbit95/Novacore-Engine/actions/runs/39176871616)
  and Jolt MSVC/Clang [run 39176871535](https://github.com/YoungJibbit95/Novacore-Engine/actions/runs/39176871535)
  all pass. Main-agent source review found no actionable issue. This following
  record-only commit changes no runtime, API or frozen package.
- Isolated `recovery/phase5-physics-shape-queries` starts at exact sensor head
  `778f64a4930e786d077fe4ef5728760cb382c893` (#20). Only RigidBodyWorld,
  its existing tests and recovery documentation change; no CMake, renderer,
  game, canonical-source, ray or KCC implementation edits.
- Append native translation-only closest box/sphere/capsule casts and bounded
  unique-body overlap queries. Reuse body shape/pose validation and the same
  Jolt world; owned results include material/surface tags, stable identities,
  current world/tick, native contact points, depth and outward body normals.
- Start contacts are explicitly included even when casting out; the deepest
  initial penetration has priority. Overlaps sort by application ID/handle,
  and explicit maxHits=1..8192 fails with no partial subset on overflow while
  leaving the read-only world valid. Sensors remain excluded unless requested;
  target-category filtering matches the unchanged closest ray.
- Complete local GCC 13.2/O2 headless build and final 8/8 tests pass in 1.19 s.
  Added native coverage checks all shapes, floor/wall/dynamic/rotated targets,
  outward initial-overlap normals, sensor/filter/tags, sleeping, current
  kinematic integration timing, stable bounded extraction, reset/stale handles
  and unchanged tick ownership. KCC720 hash remains 17925562298706474255.
- Jolt-disabled adapter compiles/links/runs without Jolt. A separate public
  installed consumer runs real casts, sorted overlaps, fail-closed overflow and
  owned stale results against unchanged installed Jolt. C: query variant keeps
  all earlier frozen packages intact. Hosted CI passes; exact game revision
  remains a separate gate. No GUI or graphical application was launched.

## 2026-10-19 Phase 5 bounded sensor and tagged-contact slice

- Published Draft [engine PR #20](https://github.com/YoungJibbit95/Novacore-Engine/pull/20),
  runtime `34e87207f0219e1e8901e5b192703fa2adbb2d31`. Exact runtime complete
  default-off MSVC/Clang [run 39174235581](https://github.com/YoungJibbit95/Novacore-Engine/actions/runs/39174235581)
  and Jolt MSVC/Clang [run 39174235602](https://github.com/YoungJibbit95/Novacore-Engine/actions/runs/39174235602)
  all pass. This following record-only commit changes no runtime or API.
- Branch `recovery/phase5-physics-sensors` starts at immutable adoption head
  `0da8ba32eed6617238c6a8f45553c7e5ec037c23`, stacked on Draft PR #17.
  Only RigidBodyWorld, its tests and recovery records change; CMake, canonical
  derivation, KCC, renderer and game source remain unchanged.
- Append application material/surface IDs to descriptions/snapshots/rays; allow
  live tag edits, retaining tags across canonical geometry replacement.
  Game-owned presets still supply the explicit friction/restitution values.
- Optional bounded extraction uses native Jolt Added/Persisted contact callbacks
  and active kinematic sensor bodies. Extract sorted owned pre-solve contact
  records and Enter/Stay/Exit after fixed Update. Sensor target poses are sampled
  on the following tick; no continuous sensor/CCD or solved impulse is claimed.
- Removal/replacement exits retain old world/generation identity, reset clears
  queues, symmetric filters remain explicit, default rays skip sensors, and any
  capture overflow invalidates the world without a partial successful packet.
  Event capture remains disabled by default; no implicit canonical triggers.
- Local GCC 13.2/O2 complete headless build plus 8/8 suites pass in 1.18 s,
  including sleeping overlap, actual kinematic-player detection, removal/reuse,
  tags, replacement/reset, stable ordering and both overflow paths. Final
  Jolt-disabled adapter compiles/links/runs without Jolt. KCC720 hash remains
  17925562298706474255 with capture off/on and after dynamics.
- New C: variant public CMake package configures/builds/links/runs native sensor
  Enter/Exit and tagged rays against unchanged installed Jolt. Earlier installed
  artifacts remain untouched. Hosted CI passes; exact Nemisis combined revision
  remains a separate acceptance gate. No graphical application was launched.

## 2026-10-19 Main integration: UI, proper camera, shadows and rigid bodies

- Exact combined source `cca45a41aded8b13171943553e27f85071c76ed3` retains
  UI #15, proper camera #16, R2 #18 and the optional Jolt adapter #17.
  Integration merges changed no runtime implementation or shared API by hand.
- Complete Release engine/server/sandbox builds pass with Jolt enabled, both
  headless and SDL3/Vulkan. All nine CPU suites pass in 1.80s; all 23 shader
  modules compile and pass SPIR-V validation for Vulkan 1.0.
- Installed public packages were used for the real Nemisis Dev Range fixture
  test: six bodies settle, accept a closest-hit impulse, render the existing
  crate geometry with physical rotation, respond to bounded KCC walking and
  reset safely. The real headless game fixture smoke also passes after fixing
  its pre-existing mismatch between spawn transform and movement position.
- Full game regression and combined hosted CI are pending. GUI was not started;
  Vulkan execution, shadow/contact quality, resource resizing and GPU timing
  remain separate acceptance gates. R3 texture sampling is a subsequent branch.

## 2026-10-19 Phase 5 optional rigid-body adoption

- Published Draft [engine PR #17](https://github.com/YoungJibbit95/Novacore-Engine/pull/17),
  runtime `b17ff125f9d0b6a0a5150155f067e9e92ed6ed91`. Exact runtime head passes
  complete default-off MSVC/Clang [run 39171464412](https://github.com/YoungJibbit95/Novacore-Engine/actions/runs/39171464412)
  and optional Jolt MSVC/Clang [run 39171464486](https://github.com/YoungJibbit95/Novacore-Engine/actions/runs/39171464486).
  This following record-only commit changes no runtime or API. No automatic merge.
- Isolated `recovery/phase5-physics-adoption` starts at exact main
  `38e718bad65001879b482f8039bff338855e5f0b`. No original dirty worktree,
  character/KCC source, renderer/UI source or existing tests changed.
- PH-1 gate adopts MIT Jolt 5.6.0 at immutable
  `e77f175595e64cb44218cc9d9d56fc365ad0e36a` for optional CPU dynamics.
  See [capability audit and authority contract](PHYSICS_ADOPTION.md).
- New public PIMPL `RigidBodyWorld` supports real boxes/spheres/capsules,
  oriented boxes, mass/inertia/angular motion, gravity, contact friction,
  restitution/damping, sleeping/waking, CCD, generation/world-owned handles,
  static/kinematic/dynamic modes, symmetrical 8-layer masks and closest rays.
  Canonical blocking boxes/four ramp wedges derive from existing StaticCollider
  data; unchanged fixtures persist, changed/removed support wakes nearby bodies.
  A real kinematic capsule pushes dynamic props without applying impulses to
  the unchanged competitive motor. Prop-blocked KCC movement is not implemented.
- Complete local GCC 13.2/O2 default-off 8/8 pass in 1.67 s and Jolt-on 8/8 pass in 2.74 s.
  Existing 720-tick KCC replay hash remains 17925562298706474255 in both configs
  and after dynamic-world simulation. Jolt default 2 cm slop caused measured
  two-box penetration 0.229792/0.709549 m; explicit 5 mm slop improves centres to
  0.244805/0.739578 m without weakening the original 2.5 cm test assertion.
- Single-thread 60 Hz CPU benchmark (30 warmup/270 samples), median/p95 us:
  32 props 6.2/76.9, 128 props 87.7/431.1, 256 props 726.2/1184.5. One local run;
  no GPU/frame-time or cross-platform determinism claim.
- Installed public CMake consumer actually builds/links/runs a dropped box
  using only NovaCore headers/target (Y=0.245 m, sleeping). Jolt static dependency
  and MIT notice install correctly. Hosted default-off plus opt-in MSVC/Clang
  workflows pass; exact Nemisis Dev Range integration and visual review remain gates.
- Final trigger-kind exclusion retains the existing KCC's nonblocking semantics
  even for inconsistent trigger flags; closest-ray regression covers this.
  Complete final Jolt-on 8/8 suites pass in 5.03 s. Final disabled adapter also
  compiles/runs without linking Jolt. No existing suite/assertion was removed.
- No GUI launched. Next executable step: main-agent exact-pin Dev Range
  integration/tests against the existing UI/camera engine changes;
  preserve default-off adoption until accepted. Trigger events, shape casts,
  two-way KCC contact, materials/impact event tags and prop replication remain
  explicit later slices. No general solver/constraint engine was reinvented.

## 2026-10-18 Phase 2B dynamic mesh frame slots

- Published DRAFT https://github.com/YoungJibbit95/Novacore-Engine/pull/11;
  implementation/published Nemisis pin a687c8816fbcc8a7f4d313cf092c6dc17a59f8f7.
  Hosted MSVC and Clang full builds/5 suites pass at that exact runtime commit:
  https://github.com/YoungJibbit95/Novacore-Engine/actions/runs/39139271352.
  This following record-only commit does not change runtime or the tested pin.
- Nemisis draft #16 https://github.com/YoungJibbit95/Nemisis/pull/16 implements
  real-grip constraints at10610e7, stacked after shared-pose #15 and the exact
  combined #12/#13/#14 base5baab6137dc5e0a3a81a2b0e9ec62ac4f8a78fa0.
  Against exact engine a687c88: full opt-in build/37 CPU cases, default-off
  build/34 cases and full real SDL3 3.2.22/Vulkan SDK1.4.350.0 conditional
  backend/game compilation pass. Headless productive IK confirms4 samples,
  constraints, skins and accepted vertex updates; no invalid/unreachable frames.
  These CPU requests do not prove GPU execution. No graphical app was launched.

- Separate worktree F:/Coding/Project/recovery/phase2b/dynamic-mesh/Novacore-Engine,
  branch recovery/06-dynamic-mesh-frames, based on exact engine PR #10 HEAD
  e22d39708f09a80472c185ab52cc59b90a3f8c14. Existing PRs and dirty original
  checkout remain untouched. No automatic merge.
- Concrete Nemisis hand-IK integration blocker: fixed ticks queue one skinned
  pose, but Vulkan wrote only the current frame's dynamic vertex buffer and
  cleared the pending payload. The next render without another fixed tick
  selected the other frame buffer's old arm pose while the weapon was current.
- A small private scheduling helper retains the latest positions/normals until
  both frame slots consume them. Replacements coalesce by full handle/generation
  and dirty both slots; release discards exactly that generation. Queued meshes
  awaiting residency and failed writes retain their payload for a safe retry.
- Vulkan still writes only the current slot after its fence completes. A slot
  already holding this pose does not upload again. No public API, new manager,
  shader, animation sampling, asset transform or game policy change.
  Each new payload needs two frame-slot copies, without extra game uploads,
  sampling or skinning. Existing stats distinguish backend queue-request attempts
  from successful safe-slot copies (which can exceed requests); failure counts
  include rejected requests and failed/discarded slot attempts.
- Existing smoke suite uses the same payload scheduler called by Vulkan, with
  simulated safe-slot uploads: pose A on both slots without another tick, newer
  pose superseding partly consumed A, repeated-slot suppression, residency/write
  retry, handle-generation release, discard and invalid slot. Existing tests and
  assertions remain. Test inventory is 60 called functions, still five suites.
- Complete fresh local GCC 13.2/Ninja dependency-light build passes; all five
  CTest suites pass (1.53 seconds). Commands: `cmake --preset local-debug-no-deps
  -DCMAKE_CXX_COMPILER=C:/Strawberry/c/bin/g++.exe`, `cmake --build --preset
  local-debug-no-deps --parallel 4`, `ctest --test-dir build/local-debug-no-deps
  --output-on-failure --timeout 120`. Existing unused sandbox helper warning
  remains visible. `git diff --check` passes.
  Nemisis pin was updated only after exact a687c88 cross-repo validation;
  its former 15c1b684a430bb70235ea9407f78106d958812b6 did not contain this fix.
- No GUI automation, Vulkan execution or visual acceptance performed. Compile
  the SDL3/Vulkan path and run hosted MSVC/Clang checks before accepting the PR;
  actual GPU hand-contact acceptance remains a separate explicit gate.

Next executable step: recheck the published PR heads/hosted checks and the exact
Nemisis pin, then perform the documented Vulkan image matrix only after actual
manual evidence/fresh GUI authorization. Do not auto-merge or replace the game
legacy/default-off gates without visual acceptance. The old next-step note below
is superseded by the published/cross-validated state above:

Historical pre-publication step: finish CPU tests, review/commit this focused engine change,
build Nemisis hand constraints against that exact SHA, and compile its graphics
target. Preserve legacy placement/default-off migration until visual acceptance.

## 2026-10-18 Phase 2 authored socket hierarchy

- GitHub rechecked: recovery PRs #7/#8/#9 merged; current main is
  a727930568bb5e5e60830dad6fe52ba2d7d3c074. Nemisis #7 through #11 merged;
  main 741aeae2edeb2df67564ae0b2379ab06a3df5505 still pins dbdfc38.
- Separate worktree F:/Coding/Project/recovery/phase2/Novacore-Engine; original
  dirty user checkout and previous recovery worktrees are preserved.
- Confirmed two bridge bugs: name-hint socket attachment discarded authored local
  TRS, and nearest-skin-joint parenting omitted non-joint ancestor transforms.
  Actual Nemisis FP arms and the selected chr_project_male1 both have a required
  non-joint Y180 ancestor. Do not compensate with new per-weapon Euler repairs.
- Bridge now follows node parentage. Static sockets retain authored local TRS;
  missing selected-skin ancestry produces an explicit warning and no guessed
  attachment. Invalid/multiple parents, duplicate node IDs and cycles diagnose.
- Non-deforming ancestors/intermediates are appended to the existing pose as
  ordinary joints. Original skin palette slots/JOINTS_0 and inverse binds remain
  first and unchanged; helper inverse binds are identity and unused by weights.
  Node animation channels, including animated socket nodes, use this one runtime.
  Animated socket locals live in their pose node rather than being applied twice.
  No public signature, new animation runtime or renderer/KCC change.
- Added four small functions in existing glTF import tests: exact authored socket
  translation/rotation/scale in bind and animated poses, misleading socket names,
  scene ancestors, matrix/TRS intermediates between sockets AND skin joints,
  animated non-joint/socket channels, instance order and malformed ancestry.
  Existing binary writer reused; no checked-in GLB or test framework added.
- Fresh baseline complete GCC 13.2/Ninja headless build: 5/5 suites pass. Complete
  post-change build and 5/5 suites also pass. No existing function/assertion removed.
- Published PR https://github.com/YoungJibbit95/Novacore-Engine/pull/10; runtime
  fix 455869c3229dc39f665a5958d727a7daaf4c9d21, published/tested/pinned revision
  15c1b684a430bb70235ea9407f78106d958812b6 (following commit changes docs only).
- Hosted complete Windows/MSVC and Ubuntu/Clang builds and 5/5 suites pass:
  https://github.com/YoungJibbit95/Novacore-Engine/actions/runs/39126715016.
- Nemisis e48c6e38605a3c3abf971646ffd8901c63583c16 built against exact 15c1b68:
  all 34 CPU cases pass locally and on both hosted platforms in game PR #12:
  https://github.com/YoungJibbit95/Nemisis/actions/runs/39127318199.
  Actual arms/selected-character bind socket parity and skinning now pass; old pin
  reproduced 24 failures. Separate geometry-cleanup PR #13 also passes 34/34.
- Local acceptance branch recovery/phase2-review combines only published #12/#13,
  commit259755f; combined full CPU build/34 tests and SDL3/Vulkan game build pass.
  This is an unpublished review branch, not a merge to main. No GUI actions or
  visual validation: the previous Escape boundary remains in force pending the
  explicit new GUI question. No PR merged automatically.

Next: visually inspect the combined existing Dev Range only after renewed user
authorization. Then solve hand contact after animation and before final
skinning; the existing whole-mesh average translation is not IK. ozz TwoBoneIK is
a validated CPU-prototype candidate for that separate game blocker; parser migration does not fix this
bridge bug. Preserve the user's chosen chr_project_male1 and unmodified GLBs.

## 2026-10-18 baseline and rules

- Published baseline: dbdfc38d092e018952ead43d9cb669333ebf70bc.
- Rules commit: f769998; PR: https://github.com/YoungJibbit95/Novacore-Engine/pull/7.
- Worktree: F:/Coding/Project/recovery/Novacore-Engine. The original main checkout
  contains user changes (including untracked CI/benchmarks); none were imported.
- Executed: `cmake --preset local-debug-no-deps -DCMAKE_CXX_COMPILER=C:/Strawberry/c/bin/g++.exe`,
  `cmake --build --preset local-debug-no-deps --parallel 4`,
  `ctest --test-dir build/local-debug-no-deps --output-on-failure --timeout 120`.
- Result: complete C++23 engine/server/sandbox/test build; 5/5 suites pass.
  GCC 13.2 / Ninja / Windows; SDL3 and Vulkan disabled. Logs: build/baseline-*.log.
- Cross-repo baseline: Nemisis 6b0f411eab1a717656adfd7f70f10e2f76a5dcbf also
  builds against this engine revision, with 37/37 registered tests passing.
  Its three Vulkan-named smokes currently pass in headless mode: this is a
  pre-existing validation gap, not evidence of GPU rendering.
- Pre-existing compiler warning: unused buildSummary in EngineSandbox.cpp when
  SDL3 is disabled. No baseline test failures observed on this toolchain.
- Not run: Linux/Clang, Windows/MSVC, GPU/Vulkan and playable visual validation.
  No MSVC installation was found locally. GitHub access: ADMIN; push/PR succeeded.
- Removed: contradictory large-patch/silence rules and historical feature queues.
  No runtime code, assets, or tests removed. PR remains unmerged.

Next: branch recovery/01-ci-baseline from the rules PR, add minimal headless
Windows/MSVC and Ubuntu/Clang CI, and record real hosted results. Keep all
existing tests; do not promote a no-GPU run into graphics validation.

## 2026-10-18 CI baseline implementation

- Added shared `ci-headless` configure/build/test presets plus Linux/Clang and
  Windows/MSVC variants. GitHub workflow runs on PRs, main pushes and manual
  dispatch, with read-only permissions, cancellation/timeouts and failure logs.
- Action releases resolved through GitHub and pinned to verified commits:
  checkout v7.0.1 / 3d3c42e5aac5ba805825da76410c181273ba90b1;
  upload-artifact v7.0.2 / cf430e030ddbb5b0abf93d22962f4752f3646cd9.
- Executed: configure with `--preset ci-headless -B build/local-debug-no-deps
  -DCMAKE_CXX_COMPILER=C:/Strawberry/c/bin/g++.exe`, complete incremental build,
  all 5 CTest suites (pass), `cmake --list-presets=all`, actionlint and
  `git diff --check` (pass). Reused the baseline binary directory locally;
  hosted jobs will validate fresh platform-specific preset directories.
- No runtime code, API, assets or tests removed. The unused sandbox helper warning
  remains visible; CI does not disguise it by claiming warnings-as-errors.
- Nemisis remains pinned to the published dbdfc38 runtime; this PR changes only
  CI/presets/docs, so no engine API compatibility dependency is introduced.
- Hosted MSVC/Clang results pending publication; GPU rendering intentionally not
  covered by this CPU-only workflow. Do not mark Phase 0 complete until results
  are recorded. Next: inspect hosted runs, then classify tests/ownership in Phase 1.
- Hosted first run: Ubuntu/Clang builds and all 5 suites pass
  (https://github.com/YoungJibbit95/Novacore-Engine/actions/runs/39120015726).
  Windows-2025 could not resolve a Visual Studio 2022 instance at configure time.
  Selected the explicitly documented Windows-2022 / VS2022 runner instead;
  no tests or compiler checks were disabled. Fresh validation pending.

## Phase 0 validation complete

- Rules: f769998 / tracking 28dca6f, PR #7.
- CI: 49740d4 plus runner correction 9c87ef2, PR
  https://github.com/YoungJibbit95/Novacore-Engine/pull/8 (base: recovery/00-agent-rules).
- Fresh hosted run at 9c87ef2 passed on both platforms:
  https://github.com/YoungJibbit95/Novacore-Engine/actions/runs/39120124857.
  Ubuntu 24.04 / Clang 18.1.3: complete build, 5/5 suites pass.
  Windows 2022 / MSVC 19.44: complete build, 5/5 suites pass.
- Windows-2025 had resolved to windows-2025-vs2026, explaining the first
  VS2022-generator configure failure. Windows-2022 matches the existing toolchain.
- Actionlint and the final diff whitespace check pass. No merge performed.
- No GPU/visual validation performed. No runtime API or code changed; Nemisis CI
  continues to validate the identical published runtime at dbdfc38.

Next executable step: classify each existing test contract, then correct
`docs/13_TESTING_ACCEPTANCE.md` so weapon TTK/objective scoring/spawn safety are
Nemisis acceptance. Do this as a separate bounded PR after the CI stack. Keep
all existing coverage until its replacement/ownership is verified. Renderer,
importer and KCC extractions remain deferred behind real product needs.

## 2026-10-18 Phase 1 test architecture audit

Current status correction: GitHub confirms PR #7 merged as 9c2566d and PR #8 as
aca50b8. Earlier unmerged/pending statements above describe their original dates;
they are historical, not current instructions. Phase 1 starts from
aca50b8c1c4bec920aa4255575bb7591ca825bb0 in the clean recovery worktree. Original
user checkout remains dirty and untouched. Nemisis main is ff88eb0; its runtime
pin remains dbdfc38d092e018952ead43d9cb669333ebf70bc.

- Read all 54 test functions/assertions and CMake registrations; TEST_AUDIT.md
  records group/function categories, invariants, overlap, decisions and risk.
- Removed only four assignment-only material assertions. Neutral defaults,
  validator preservation, diagnostics and all clamp checks remain in that test.
- Corrected a no-op canonical snapshot fixture: reverse the multi-component
  entity after reversing entity order. Existing component-order checks now test
  unsorted input. No runtime code, public API, test function or suite removed.
- Updated testing acceptance to separate verified CPU behavior, missing coverage,
  real GPU requirements and Nemisis combat/movement/match ownership.
- Before changes: complete local C++23 build and 5/5 suites pass (GCC 13.2/Ninja).
  Post-change build/test and hosted MSVC/Clang results will be recorded below.
- Next: validate/publish this bounded PR; game audit and coordinate contract are
  independent Nemisis PRs. Engine pin change is unnecessary for test/doc edits.
- Post-change: complete local build passes; all 5/5 CTest suites pass with
  GCC 13.2/Ninja. `git diff --check` passes. No GPU rendering is claimed.
- Coordinate analysis also closed one engine-owned test gap: mixed parent TRS /
  child matrix plus nonuniform scale and marker forward/up. Existing tiny GLB
  writer reused; resulting function count is 55 (54 baseline + one contract).
  No importer implementation or public API changes. Independent game contract
  tests still run against the exact old pin, whose runtime behavior is unchanged.
- The added nested-transform contract also passes the complete local build and
  5/5 suites. It is engine-owned; no parser/socket repair code was introduced.
- Published PR https://github.com/YoungJibbit95/Novacore-Engine/pull/9 from main
  aca50b8. Cleanup commit 6689cfd5fe1fab50543e71d042c5774003f775f5; added hierarchy
  test at 59929d6c6941f62ea20dd48424119811d37b0afe.
- Hosted complete builds and all 5/5 suites pass on Windows/MSVC and Ubuntu/Clang
  at 59929d6c6941f62ea20dd48424119811d37b0afe:
  https://github.com/YoungJibbit95/Novacore-Engine/actions/runs/39123953218.
  This evidence follow-up changes documentation only. No merge performed.
- Independent Nemisis audit PR #10 retains 177 functions; contract PR #11 adds
  two game functions against unchanged pin dbdfc38. A separate graphical build
  reached the RTX 3070 Ti backend and one live hipfire image; physical Escape
  stopped Computer Use. Held ADS, muzzle/grips and animation are not fully
  visually validated; GPU CTest smokes were not run. CPU CI is not graphics proof.

Next executable step: inspect the current/candidate M4A1 image matrix in Nemisis
PR #11 using the existing Dev Range, then consider a separate visually reviewed
cook/catalog migration. Preserve active offline fixups and both GLBs until CPU
contracts plus hip/held ADS/muzzle/grips/scale/procedural-motion review pass.
The documented authored glTF socket-offset gap needs a separate engine fixture/
fix and exact cross-repo validation if pursued; do not mix it into this audit.

## 2026-10-18 UI geometry adapter (UI-0)

Separate worktree/branch `ui/00-overlay-adapter`, based on Nemisis' compatible
engine pin a687c8816fbcc8a7f4d313cf092c6dc17a59f8f7. Adds a public indexed UI draw
packet and an isolated Vulkan renderer recorded after legacy overlays in the
existing render pass. No new instance/device/swapchain/fence owner. Shared
VulkanBackend integration is limited to lifecycle, prepare, record and stats.

CPU textures are immutable premultiplied RGBA8 sources; completed frame slots
retain them until safe release. Host-visible vertex/index buffers are reused
per slot. First-time atlas upload currently waits for the existing graphics
queue. Advanced filters, offscreen layers and backdrop blur are not provided.
Window's existing snapshot adds wheel delta on mouse axis 2 for UI scrolling.

Validation: full GCC13.2 Release SDL3/Vulkan build, new shaders compiled by SDK
1.4.350.0 glslc, all 5 engine suites pass, including malformed UI packet tests.
Game integration and visual evidence are recorded in the dependent Nemisis UI
PR after its native RmlUi build. No gameplay, PBR, lighting or weapon changes.


## 2026-10-18 Phase 4 R0 sky/sun projection

- Isolated renderer worktree starts from clean engine main d4eee3a. Its runtime
  matches Nemisis's a687c88 pin; the intervening changes are merged history/docs.
  Original dirty checkouts and the pinned engine worktrees remain untouched.
- Root causes: sky rays used fixed 0.92/0.58 projection factors, opposite vertical
  screen convention to the world projection, and only yaw/pitch. The old world
  look-at also omitted camera roll and was singular at exactly vertical pitch.
- World view/projection and sky rays now share one private camera math helper:
  actual FOV, swapchain aspect, analytic yaw/pitch/roll basis and Vulkan Y flip.
  Appended optional RenderCamera3D::rollDegrees defaults to zero. No projection
  handedness, model coordinates or mesh transforms are changed.
- Sky uses the same normalized world-space toward-sun vector as existing world
  lighting/contact shadows. Translation does not enter its 128-byte push block.
  No shadow map, material/PBR or texture changes are mixed into R0.
- Proposed isolated Nemisis config handoff: sun direction
  (0.397131, 0.342020, 0.851651), approximately azimuth 25/elevation 20 degrees.
  The old vector's 62.7-degree elevation is outside a level 74-degree VFOV;
  correcting projection alone cannot make that sun visible at horizontal pitch.
- Added CPU sky/world pixel round trips across translation, yaw, vertical pitch,
  roll, portrait/landscape/zero extents and three FOVs; explicit world-sun,
  low-elevation, light-direction and Vulkan depth conventions are covered.
- Validation results and exact implementation revision follow after execution.
  No new GUI authorization exists after the user's physical Escape stop: no
  Vulkan pixels, GPU timings or visual acceptance are claimed for this step.
- Executed GCC 13.2 / Ninja Release dependency-light full build (engine,
  dedicated server, sandbox and tests): pass. All 6/6 CTest suites pass in
  1.49 seconds, including the new projection suite. Existing unused sandbox
  buildSummary warning is unchanged. Public headless package installed for
  exact-revision Nemisis validation. Vulkan compilation is recorded next.
- Compiled the actual SDL3/Vulkan backend object with Vulkan SDK 1.4.350.0 and
  all 15 GLSL shaders with glslc. All 15 modules pass spirv-val for Vulkan 1.0;
  sky push-member offsets are 0/16/32/48/64/80/96/112 (128 bytes total).
  No Vulkan device was started; visual/GPU acceptance remains pending.
- User's later visual-reference addon incorporated without restarting work:
  inspected actual local S01-S03, M01-M02, P01-P02 and L01-L03 images, the
  README, reference JSON and original board. Renderer docs now identify original
  source URLs, concrete targets, package boundaries and a reproducible R0/R1
  before/after matrix. Reference binaries remain outside the repository/assets.
- Full SDL3/Vulkan Release static library also built and installed successfully.
  Both public candidate packages have runtime f0c90b7. The following commit is
  documentation-only; cross-repo and visual evidence are still separate gates.

## 2026-10-18 Phase 4 R1 render-instance normals

- Separate branch recovery/phase4-instance-normals is based on R0 fa37f17.
  World meshes previously uploaded instance WVP only and left normals in input
  mesh space while key/fill lighting was world space. Rotation and nonuniform
  instance scale therefore produced incorrect diffuse orientation.
- Implemented actual world-space inverse-transpose instance normals using the
  existing T*Ry*Rx*Rz*S contract, quaternion rotation and reciprocal scale.
  Imported/skinned node transforms are not repeated. Invalid singular/non-finite
  instance scales/rotations skip draws with a bounded diagnostic.
- Kept the 128-byte minimum push block and existing GPU lifetimes: WVP/RGBA and
  normal transforms remain float; world key/fill directions use octahedral
  unorm16 pairs, six bounded intensity/material factors use unorm16 pairs.
  Non-finite scalar factors are replaced before integer conversion; finite
  values retain prior clamp behavior. Tests bound quantization, independent
  transformed-tangent orthogonality, rotation/180-degree lighting and identity
  instance preservation of already-baked normals.
- Scoped limitations: importer applyNodeTransform still incorrectly uses its
  linear node matrix for baked nonuniform normal transforms; document and fix
  separately with an independent slanted-triangle hierarchy regression. The
  fragment shader's fixed view-vector specular/rim approximation is retained
  and explicitly deferred to R4. No PBR/shadow/texture completion is claimed.
- Inspected reference criteria and original S/M/P/L source URLs are retained in
  renderer docs. R1 matched visual matrix holds camera/light fixed while mesh
  rotation/scales change; historical screenshots are not a matched baseline.
- Validation pending coordinated heavy slot; R0 generated shader binaries and
  both installed R0 packages remain unchanged for exact game integration.
- Final tiny-scale robustness check: accept finite nonzero scales without an
  arbitrary epsilon, reject a non-finite reciprocal, and remove common normal
  magnitude in the vertex shader before rotation/normalization to avoid overflow.
- Executed final complete incremental Release build and 7/7 engine CTest suites
  (1.63 seconds), including NaN/Inf/FE_INVALID, tiny scale and independent
  nonuniform transformed-tangent checks. Across 9,260 sampled directions,
  maximum packed light error is 0.00371697 degrees; across 10,001 factor pairs,
  maximum scalar error is 7.62939e-06. All 45 public headers hash-identical to R0.
- Actual SDL3/Vulkan backend object and all 15 GLSL shaders compile in the separate
  phase4-r1-vulkan directory. All 15 modules pass Vulkan 1.0 spirv-val. World-mesh
  push offsets are 0/64/80/96/108/112 and size remains 128 bytes, matching C++
  offset assertions. R0 generated shader files remain frozen and untouched.
- Full R1 Vulkan static library/install and exact-revision Nemisis checks follow;
  no device launch, GPU timing or visual acceptance is claimed.
- Completed full separate SDL3/Vulkan Release static-library build and public
  package install for implementation a68ea79de2c97b8b46e773da856d12f8886593e2.
  Package: recovery/phase4/engine-r1-vulkan; library SHA-256:
  92cf9b49a03d4fed0020bb3e722e1ccd4557a7524abaf33cf1e7f115b5a58428.
  Headless package: recovery/phase4/engine-r1-headless; library SHA-256:
  18361aa242c768e27042fc74086b6a603822f7f299d611e01b62c0b78fd64952.
  Existing unused sandbox helper warning remains; no warnings/tests disabled.
- Clarified visual capture matrix: Nemisis clamps FOV to 55..105 degrees, so
  actual game comparisons use 55/74/105; engine CPU/sandbox cases 40/110 are
  additional math coverage, not reported game camera settings.
- Main-agent R0 cross-repo evidence: complete Nemisis build and 45/45 CPU suites
  pass against exact R0 fa37f17 (133.77 seconds); engine R0 PR #12 Windows/MSVC
  and Ubuntu/Clang checks pass, run 39166870602. This is CPU/compilation evidence.
- R1 cross-repo integration/hosted CI and both packages' actual matched Vulkan
  screenshots remain separate next gates. No GUI permission or device launch
  occurred in this rendering subagent. Main owns publication/game pin changes;
  no R2 resources or further rendering features started.
## 2026-10-18 UI geometry adapter (UI-0)

Separate worktree/branch `ui/00-overlay-adapter`, based on Nemisis' compatible
engine pin a687c8816fbcc8a7f4d313cf092c6dc17a59f8f7. Adds a public indexed UI draw
packet and an isolated Vulkan renderer recorded after legacy overlays in the
existing render pass. No new instance/device/swapchain/fence owner. Shared
VulkanBackend integration is limited to lifecycle, prepare, record and stats.

CPU textures are immutable premultiplied RGBA8 sources; completed frame slots
retain them until safe release. Host-visible vertex/index buffers are reused
per slot. First-time atlas upload currently waits for the existing graphics
queue. Advanced filters, offscreen layers and backdrop blur are not provided.
Window's existing snapshot adds wheel delta on mouse axis 2 for UI scrolling.

Validation: full GCC13.2 Release SDL3/Vulkan build, new shaders compiled by SDK
1.4.350.0 glslc, all 5 engine suites pass, including malformed UI packet tests.
Game integration and visual evidence are recorded in the dependent Nemisis UI
PR after its native RmlUi build. No gameplay, PBR, lighting or weapon changes.

## 2026-10-19 Phase 5 physical camera chirality

- Branch recovery/phase5-camera-chirality starts at combined UI/render base
  5518818a6b89f20b0ad2ddb3c959116786dd9189 (merged main 38e718 plus UI fb33cb5).
  The UI adapter code, packet API and pass/lifetime hooks remain unchanged.
- Independent source audit confirms the projection seam: glTF RH geometry and
  proper source Y180 rotation produce physical front +Z/right -X. The old
  camera used +Z view depth with screen right +X, horizontally reversing that
  anatomy. Renaming bones or swapping grip targets cannot repair this seam.
- Use a proper RH physical camera frame (right,up,-logicalForward), standard
  RH perspective clip W=-viewZ, unchanged Vulkan depth 0..1/Y flip, and the same
  shared basis for sky rays. Logical yaw/pitch/forward API and public headers
  remain unchanged. No asset, Euler mount repair, mirror flag or mesh edit.
- Added independent asymmetric wrist/thumb/index/front geometry against a
  standard glTF -Z-camera reference, proper determinant, opposite yaw and
  pole/roll tests. Kept all existing sky/world projection/depth/FOV/aspect
  coverage. Corrected the earlier sun-yaw screen-sign assumption to match the
  physical RH basis, while preserving its world-direction/rotation contract.
- Standalone C++23 projection suite passes (GCC 13.2, no SDL/Vulkan launch).
  The same current tests compiled against the untouched 551 camera fail with
  112 assertions, including wrist/medial-thumb/finger-triangle parity and
  opposite yaw. Negative control log: recovery/phase5/render-validation/
  old_projection_tests.log. This is CPU evidence, not a GPU visual review.
- Full engine/headless/Vulkan and Nemisis compatibility checks are pending
  integration-lead build scheduling. Matching Nemisis strafe/input-yaw and
  camera-relative basis changes are required before a production pin migration.
  UI pixel-space geometry remains independent. No new GUI permission exists.
- Prior R2 isolated math/tests/shader work is preserved only on local branch
  recovery/phase5-shadow-maps at 4e31fd461a7d13558caee5548146b39d5856132e;
  it is unbuilt, unregistered and unpublished. Camera/content correctness takes
  precedence. R2 lifecycle/backend work and R3 textures have not been started.

## 2026-10-19 Phase 5 R2 source candidate

- Isolated branch recovery/phase5-directional-shadows starts at RH camera
  f4d7c99b0c522ae872ae05a6eb42818629b16607 (stacked on UI base 5518818).
  Preserved the earlier math-only WIP as 4e31fd4 and cherry-picked it as 96da1c5.
- Implemented the real source path: lazy per-frame-slot depth maps, depth-only
  mesh/box caster pass, world receiver shader variants, 3x3 comparison PCF,
  finite configurable bias/resolution/distance, conservative light-frustum
  culling and per-slot bounds from successful dynamic vertex-buffer writes.
  Explicit cast/receive flags include World-layer first-person opt-out. Legacy
  ViewModel stays on its existing camera/pipeline; UI hooks and resources remain
  unchanged. No new queue, submission, fence or render graph ownership.
- Default disabled creates no shadow Vulkan handles. World push blocks stay
  128 bytes; the private aligned shadow UBO is 160 bytes. Resource replacement
  waits for idle; ordinary updates follow the existing slot fence. Stats count
  recorded depth draws and current dynamic caster draws.
- Standalone GCC 13.2 C++23 shadow math suite passes: finite inputs, world-sun
  depth, whole receiver-sphere coverage, texel stability, off-camera casters,
  six-plane conservative culling, RH camera reconstruction across FOV/aspect/
  rotation/roll, signed nonuniform instance bounds and changed skinned bounds.
  Six new shader modules compile with SDK 1.4.350.0 glslc and pass Vulkan 1.0
  spirv-val. Small outputs are in C:/Users/Administrator/.codex/tmp/phase5-render-r2.
- Full C++ backend/library, engine suites, hosted MSVC/Clang and exact-revision
  Nemisis integration are pending coordinated build resources. The frozen
  Phase 4 and Phase 5 camera shader directories have not been modified. This
  source candidate is not a production pin or a completed GPU/visual gate.
- Renderer docs define matched L01/L03/S02 visual criteria and an explicit
  validation-layer/resize/two-slot matrix. No GUI permission or graphical launch
  exists. R3 actual textures and subsequent PBR/reflection/LOD work remain next
  bounded packages after R2 technical and integration checks.
- Completed full separate GCC 13.2 Release builds in C:/Users/Administrator/
  .codex/tmp/phase5-render-r2/{headless,vulkan}, leaving every frozen prior shader
  directory intact. Exact tested source/test head d1dab476ec2201346b4a675cec711632abff5365;
  runtime implementation is 5af5c830868ef5f3f6db06310fb03ba5ab22cd81. Full engine,
  server, sandbox and all 8/8 CPU CTest suites pass (1.42 seconds). The separate
  actual SDL3/Vulkan static library builds and installs; all 23 generated shader
  modules pass Vulkan 1.0 spirv-val. Only the existing unused sandbox helper
  warning remains. No tests/warnings were disabled.
- Installed packages: C:/Users/Administrator/.codex/tmp/phase5-render-r2/
  package-headless and package-vulkan. SHA-256 for lib/libnovacore_engine.a:
  headless 2a8d3bc2749ab83460b81819f5ce0fea23107289787b93136d698dc8eb4a85a6;
  Vulkan 6f49c386def5c79345af3c131cac743a22b2bf30c279937398ae191414f0e82d.
  Hosted checks and exact-revision Nemisis extraction/build/tests remain next
  integration gates. No GPU launch, validation-layer execution, timing or visual
  acceptance is claimed. R3 was audited read-only; no R3 source was implemented.
- Published [Draft PR #18](https://github.com/YoungJibbit95/Novacore-Engine/pull/18),
  stacked on recovery/phase5-camera-chirality. No remote merge. Integration lead
  owns the matching Nemisis extraction, exact engine pin and consumer gates.

## 2026-10-19 Phase 5 R3 texture source candidate

- Isolated recovery/phase5-gltf-material-textures starts at R2 75b27d140332378413ebcac587bc8839311eeaea.
  Added a default-OFF real opaque glTF texture path, shared encoded payloads,
  UV1 through skinning/dynamic uploads, authored samplers/mips, base color/MR/
  normal/emissive sampling and explicit unsupported alpha/transform fallbacks.
  UI ownership/order is unchanged; R2 set 0 and 128-byte push constants remain.
- Vendored unchanged official pinned stb_image PNG/JPEG decoding in one private
  translation unit with MIT provenance/hashes. Lazy material preparation avoids
  decoding/upload when disabled. Per-image/scene/decode limits and a bounded
  actual-allocation image budget protect CPU/VRAM use; content/color-space
  identity shares GPU images across separately loaded mesh copies.
- Early read-only audit of all 36 required Nemisis sources found one NCAR
  KHR_texture_transform material. Its exact transform metadata is retained with
  explicit material fallback, preserving default-OFF loading. Existing BLEND
  character hair and FR17 glass/rubber remain visibly unsupported transparency.
- Targeted initial importer/decoder tests passed before the final backend and
  skin/budget additions. Complete fresh C: headless and Vulkan builds, all tests,
  36 actual asset imports, shader validation, hosted CI and exact combined game
  integration are pending. Frozen previous shaders/packages remain unchanged.
  No device execution, GUI control or visual quality claim is made. Renderer
  docs record M01/M02 criteria and the pending matched material capture matrix.
- Completed fresh GCC 13.2 Release engine/server/sandbox and all 9/9 CPU
  suites (final run 5.76 seconds), then a separate complete actual SDL3/Vulkan
  static-library build/install. All 27 generated modules pass Vulkan 1.0
  spirv-val. Disassembly confirms set 1 material/frame offsets 0/16/32 and
  0/16/32/48/64, R2 set 0 offsets through 144, and the unchanged 128-byte push
  block. Only the inherited unused sandbox helper warning remains.
- Sequential actual-game probe using this new library loaded all 36 required
  asset paths and decoded all 79 retained images without failure, retaining UV1
  in 39 primitives and the one NCAR texture transform. No game assets changed.
  This is an importer/decoder compatibility check, not a complete game build.
- Separate packages are C:/Users/Administrator/.codex/tmp/phase5-render-r3/
  package-headless and package-vulkan. lib/libnovacore_engine.a SHA-256:
  headless e06937dd1e79ec45f181e3ce4971e43367078c6baef45bb49d1b9b46fa3836f8;
  Vulkan 2acc2a9bcc056d50fc0730e4cc7a61494bb972782a29d644348e2e59cc059933.
  Previous frozen packages/builds were not overwritten. Hosted CI, the exact
  combined physics/UI/camera/R2/R3 consumer and actual device/visual gates remain
  pending integration ownership. The material flag stays default OFF.
- Published [Draft PR #22](https://github.com/YoungJibbit95/Novacore-Engine/pull/22),
  stacked on recovery/phase5-directional-shadows. Exact tested runtime/source
  head is 9ff8ea038c2f21f242bd8af9920bc78c7123b420. The separate integration
  branch must combine the physics APIs before a full Nemisis consumer gate;
  public glTF/renderer aggregate changes require a full consumer rebuild.
- Independent source review found and closed two R3 issues: 6e150e910e58f2d2b44e1b1bb497b63375aa19fa
  preserves finite nonnegative factor emission in unsupported-material UBOs;
  b65cbf61103589891c58d0c0b39fc2caec3a313f retains a submitted command/staging/image
  after unconfirmed queue waits. One inline pending entry needs no error-path
  allocation. Preparation retries even when disabled; recreation/shutdown
  guards run before any child destruction. Only SUCCESS/DEVICE_LOST permits
  release; three unconfirmed teardown waits terminate without unwinding.
  Review of the corrected lifetime placement found no remaining actionable
  issue. Actual GPU OOM injection remains unrun.
- At final runtime head b65cbf6, complete incremental headless build and all
  9/9 CPU suites pass (1.30 seconds), as does the actual Vulkan library build.
  The 27 shader binaries are unchanged from the prior validated R3 build;
  all 23 prior R2 modules are byte-identical. Reinstalled own R3 packages now
  have lib SHA-256 headless 37e0fa6aadfc4945dd3b8e2bb602d4e4e5e8210f5ebbb69b7a57688950bedcdc
  and Vulkan 6e664ad38f3182466a53ba8b2f28ce5df625bfe914a20f31a1c36a95e2e1b691.
  These supersede the initial candidate hashes above. No frozen earlier build
  or game executable was changed. Full combined consumer and real-device gates
  remain with the integration lead; hosted checks run on the final PR head.
- The final caller follow-up stops mesh material preparation after a failed
  asset upload, leaving later unattempted assets retryable after a pending
  upload drains. Independent bounded review of all three corrections is closed
  with no remaining actionable finding. Final incremental engine/server/sandbox
  build, 9/9 CPU suites (1.34 seconds), actual Vulkan library build and both
  package installs pass. Importer/decoder/shaders did not change in the fixes.
  Final package lib hashes supersede the intermediate hashes above:
  headless 566a5aba40c10b3f54a283966808e7fb9d7b05b2b749e084000ccbd0737f2f34;
  Vulkan d493c60db46fdea131bb926b6190de7429b44e7d97517ea68b83e9b6073cd337.

## 2026-10-19 Phase 5 R4 direct light source candidate

- Isolated recovery/phase5-material-direct-light starts at frozen R3
  22a421010d2e1329db54329464e1775f3f3b9f57. Changed only the opt-in textured
  fragment light response: actual world-space eye direction, GGX/correlated
  Smith/Schlick/Lambert dielectric-metal mixture, existing unitless sun/fill,
  diffuse ambient approximation and R2 whole-sun visibility. MR/UV/normal,
  emission, Reinhard and sRGB contracts stay intact. No public API/resource/
  layout/asset/lifetime rewrite or renderer framework.
- Initial small SDK shader gate passes all 27 modules with Vulkan 1.0
  spirv-val. Compared with frozen R3, all 23 legacy modules and two textured
  vertex modules are byte-identical; only the two textured fragments change.
  Separate CPU reference calculations agree with analytic normal-incidence
  endpoint values and reciprocal BRDF examples; they are not GPU execution.
- Complete new C: CPU/Vulkan builds and hosted gates wait for the coordinated
  build slot. Combined consumer/device/readback/visual acceptance remain open.
  No R3 package or shader output was overwritten, and no GUI action occurred.
- Completed full fresh GCC 13.2 Release headless engine/server/sandbox and
  9/9 CPU suites (1.38 seconds), plus the complete separate actual SDL3/Vulkan
  engine/server/sandbox 73-step build/install at runtime
  92394956a26d74dd18c9bb2e00292bc02ea169ad. All 27 generated modules validate
  for Vulkan 1.0; all 23 legacy and two textured vertex modules remain byte-
  identical to frozen R3. Only the two opt-in textured fragments change.
  Source review found no actionable issue. No C++/public header/test source
  changed, and no test/warning was disabled; the inherited unused sandbox
  helper warning remains.
- Separate frozen packages: C:/Users/Administrator/.codex/tmp/phase5-render-r4/
  package-headless and package-vulkan, lib/libnovacore_engine.a SHA-256:
  headless 33a61fb9baa0b36dddc157ce46e8494dfb674b442787a13be2400beb5dab5c6a;
  Vulkan cc295cb11259f4bec891d6ed62ba01afcd7ced64c146df38e093c30ea8029f58.
  These are standalone R3/R4 packages; the integration lead combines physics
  before the full consumer gate. Actual shader numerical/device execution,
  visual response and GPU timing remain open after the paused GUI gate.
- Published [Draft PR #25](https://github.com/YoungJibbit95/Novacore-Engine/pull/25),
  stacked on R3 recovery/phase5-gltf-material-textures. Exact tested runtime is
  92394956a26d74dd18c9bb2e00292bc02ea169ad; subsequent commits only record
  evidence. Hosted checks run on the final PR head. No remote merge or GUI action.

### Phase 5 R5a source handoff: global specular sky IBL (default off)

- Isolated recovery/phase5-sky-specular-ibl starts from frozen R4 68bc16d.
  Appends only the approved opt-in frame flag and two actual draw/readiness
  stats. A fixed CPU GGX-prefiltered float cubemap and correlated-Smith BRDF
  LUT feed a private global two-binding set 2; existing material UBO/push
  layouts, UI/R2 ownership and public aggregate prefixes remain intact.
- Source is the actually active procedural world sky before display mapping,
  including exposure once, gradient, haze and clouds, excluding direct solar
  disc/glow. Two equal snapshots plus a fixed two-second attempt interval
  prevent per-frame generation. Changed/invalid/unavailable maps use R4;
  existing pending-upload completion and actual allocation budgets are reused.
- Small standalone GCC 13.2 production generator/contracts test passes with
  -Wall -Wextra -Wpedantic -Werror, about 1.53 seconds for two generations.
  All 29 SDK shaders compile/spirv-val for Vulkan 1.0; all 27 previous modules
  are byte-identical to frozen R4. SPIR-V confirms set 2 bindings 0/1, cube
  sampling and the existing material frame member offset 64 (y/z 68/72).
- This source handoff has not run a full engine/consumer/hosted build or actual
  Vulkan device. Lifecycle/source review and the resource-coordinated fresh
  C: builds are next. No frozen package was overwritten and no GUI was used.
  Device/visual/timing/OOM acceptance is open. R6 remains a separate slice.
- Independent source/lifetime review found no additional ownership, budget,
  descriptor, pending-upload or teardown issue. Root identified two functional
  boundaries: retrying a transient failed unchanged source, and avoiding a cube
  lookup at nonpositive NdotV/zero view. Follow-up adds explicit successful
  attempt completion, three-attempt/two-second bounded retry, suspension versus
  actual off transitions, and a pre-lookup shader guard. Functional CPU tests
  cover failure/cooldown/success, pending-camera suspension, exhausted retries,
  explicit off/on recovery and successful-cache reuse. Typed Vulkan cube flags
  also avoid enum/non-enum conditional warnings. Device fault injection stays open.
- A final fail-closed guard passes actual optional sky-pipeline availability
  through the private material prepare call. Enabled settings alone cannot
  generate/use reflections when the sky graphics pipeline failed to create;
  R4 remains active and failure-attempt limits are preserved. Public API and
  all shader layouts stay unchanged. Missing-pipeline device injection is open.
- Final runtime 58752506783976541f78fad47a0dd09e4350791f passes complete fresh
  GCC 13.2 Release headless engine/server/sandbox build/install and 10/10 CPU
  suites (2.99 seconds), plus the complete separate actual SDL3/Vulkan engine/
  server/sandbox 76-step build/install. All 29 generated modules validate for
  Vulkan 1.0; all 27 prior modules are byte-identical to frozen R4. No new
  warnings; inherited unused sandbox helper warning remains.
- Frozen C:/Users/Administrator/.codex/tmp/phase5-render-r5/package-headless and
  package-vulkan lib/libnovacore_engine.a SHA-256 values:
  be05b8428ea808a796db59628adf5634f6e90e305c6c85a0f2df3daa685ab358 and
  280a92e97f6f62bf0dec8b20254ddc0ca3191f52e8a7c7190f4613f93826e52f.
  frozen-candidate.json records runtime, paths, all shader hashes and open
  gates. Hosted/combined-consumer, real device sampling/readback, visual,
  GPU timing and fault-injection gates remain open. No GUI/device was launched
  by this rendering subagent and frozen R3/R4/root review packages stay intact.
- Published [Draft PR #28](https://github.com/YoungJibbit95/Novacore-Engine/pull/28),
  stacked on R4 #25. Exact tested runtime is 58752506783976541f78fad47a0dd09e4350791f;
  later commits only record evidence. Final tiny private sky-availability guard
  passed root review; no remaining actionable source/lifetime finding. Hosted
  checks run on the final PR head. The exact combined consumer and actual
  device/visual/timing/fault-injection gates remain open. No automatic merge.

## 2026-11-30 Studio docking candidate reconciliation

- #44 is present on main. #48 was merged to its dependency branch, but its keybind
  files are not yet present in main. #55 preserves those exact input changes and
  adds the opt-in Studio shell, using main as the tree baseline and retaining the
  previous candidate history. No private renderer or gameplay changes. Exact
  head engine and game CI, independent review and physical GPU gates required.

## World Studio · Scene hierarchy · 15 December 2026

STU07 follows the [asset search](https://github.com/YoungJibbit95/Novacore-Engine/pull/152).
Search hierarchy names and object IDs in any word order. Double-click one
result to frame its transformed bounds in the area between docks. The
[private Vulkan check](studio-hierarchy-15.jpg) used injected ImGui input
and the 2,109-object Aurelia candidate. The two matches were the house
and its separate collision core. Framing the rotated house left the
document unchanged. Occluding geometry can still hide parts of a selection.

All 25 standalone checks and five editor CLI suites passed. An adjacent-row
test reproduced a cross-row double click before the same-ID guard was added.
The document generation, revision and search query invalidate the cached
match list. The filter keeps the existing ASCII case policy.

## RND07 · Shared mesh lighting · 15 December 2026

The Vulkan mesh pass packs the two light directions and fill intensities
once per layer. Material response, transforms, shader layouts and descriptor
lifetime are unchanged. The render-normal tests compare the fields with
the existing operations. After the material and hierarchy merges, all
25 standalone tests and five editor CLI suites passed.

A matched 1920 × 1080 Release replay on a 3070 Ti isolated this change
against e885600 in the 2,109-object Aurelia scene. The 34 captured images
were byte-identical across 1,024 samples. The observed rounding calls fell
from 8,405,864 to 2,111,930 for the same 1,050,733 mesh pushes. The
counter experiment measures CPU work. Subsequent
material and map changes require separate performance measurements.
