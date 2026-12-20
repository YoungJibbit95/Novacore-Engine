# NovaCore Modular Architecture

<p align="center"><img src="../branding/documentation.svg" alt="NovaCore Engine technical reference" width="1040"></p>

<sub>[Engine handbook](../wiki/Home.md) · [Repository home](../../README.md)</sub>

<p align="center"><img src="../branding/diagrams/architecture.svg" alt="Conceptual architecture system flow; see detailed technical text below" width="1040"></p>

## Purpose

The [engine implementation plan](../development/nexus/engine/README.md) maps
these module boundaries to concrete work packages and acceptance tests.
The [integration register](../development/nexus/README.md#revisionen) records
the versions used by the game and editor.
The [source map](ENGINE_SOURCE_MAP.md) lists the current private folders, files and extension points.

This document defines the permanent modular engine architecture workflow for NovaCore. It applies to all future engine feature development, not only the current modularization initiative. It supplements, and does not replace, the existing repository architecture, ownership, and contract rules in `docs/00_REPOSITORY_ARCHITECTURE.md`, `docs/01_ENGINE_ARCHITECTURE.md`, and `AGENTS.md`.

NovaCore remains a reusable C++23 engine consumed by Nemisis. Dependency direction is always `Nemisis -> NovaCore`. NovaCore must never depend on Nemisis or any game-specific logic.

## Responsibility-Based Decomposition

Each source file, class, and internal module has a clearly identifiable primary responsibility.

- Separate subsystem orchestration from detailed implementation.
- Do not add unrelated functionality to already oversized files.
- Prefer meaningful, cohesive implementation units over giant monolithic classes.
- Reuse existing structures before adding files, classes, or interfaces.
- Add abstractions only for real, current ownership boundaries. Do not create managers, registries, frameworks, service locators, event buses, or generic interfaces for one-off problems.

## File Size Guidelines

Use approximately 300–800 lines as an advisory range for ordinary implementation files.

- Investigate files approaching or exceeding 1,000 lines for possible responsibility boundaries.
- These are review guidelines, not hard limits.
- Do not split coherent algorithms, tables, template implementations, or tightly coupled code merely to satisfy a line-count metric.
- Do not create hundreds of trivial files or one-function wrappers without architectural value.

Measured baseline (clean `main` at 962c3e9):

| File | Lines | Primary responsibility |
|------|-------|------------------------|
| `engine/src/render/VulkanBackend.cpp` | 3,641 | Vulkan backend lifecycle and frame orchestration |
| `engine/src/assets/GltfDocument.cpp` | 2,166 | glTF/GLB document parsing and interpretation |
| `engine/src/physics/CharacterController.cpp` | 1,495 | Character controller physics |
| `engine/src/render/VulkanMaterialTextures.cpp` | 914 | Vulkan material texture resources |
| `engine/src/sandbox/EngineSandbox.cpp` | 870 | Engine sandbox application |
| `engine/src/physics/RigidBodyWorld.cpp` | 821 | Rigid-body world backend |
| `engine/src/net/SnapshotReplication.cpp` | 574 | Snapshot replication |
| `engine/src/render/VulkanDirectionalShadowMap.cpp` | 520 | Directional shadow map rendering |
| `engine/src/render/Renderer.cpp` | 494 | Public renderer facade |
| `engine/src/physics/PhysicsSystem.cpp` | 493 | Physics system orchestration |

## Continuous Structural Modernization

This is a permanent rule for every significant engine feature, correctness fix,
optimization or modernization package, not a separate prerequisite phase.
Review at package entry and exit: identify affected ownership and responsibilities;
inspect source files, public/private headers, dependencies and directory layout;
extract justified boundaries alongside the technical work; verify CMake
registration, API compatibility and regression tests; document the resulting
structure and intentionally deferred decomposition. Preserve reviewable
mechanical restructuring separately from semantic changes.

Keep orchestration, algorithms, resource lifetime, data definitions and
platform-specific implementation separate when they genuinely have independent
responsibilities. Keep frequently changing implementation details out of broad
public headers. Do not relocate oversized implementation into private header
monoliths, create meaningless wrappers, arbitrary numbered files or fragment
coherent algorithms. The 300–800 line advisory range and roughly 1,000-line
investigation trigger are review guidance, not quotas.

### Responsibility-owned directories

Use coherent subsystem folders and subfolders as real implementation grows.
The following are naming/ownership examples, not a mandate to create empty
directories or to relocate everything at once.

| Area | Candidate responsibility folders |
| --- | --- |
| Rendering | device, presentation, resources, pipelines, synchronization, commands, passes, lighting, materials, visibility, postprocessing, diagnostics |
| Physics | collision, geometry, character, queries, rigidbody, constraints, backends |
| ECS | entity, storage, queries, systems |
| Networking | transport, protocol, serialization, replication, prediction, interpolation |
| Animation | skeleton, pose, playback, blending, graph, IK, skinning |
| Assets | import, glTF, registry, textures, materials, streaming |
| World | document, serialization, validation, runtime, scene representation |

Apply the same organization to shaders, tests, tools and build configuration
where justified. Do not replace a single large source file with an overcrowded
flat folder. Preserve existing public include paths or explicit compatibility
during migrations.

### Low-overhead module connections

Choose narrow interfaces with explicit owners and lifetime dependencies,
borrowed spans/views where safe, stable handles, contiguous data, shared
immutable resources, batch processing and minimal copying. Do not add
per-frame allocation, virtual dispatch, synchronization or conversions merely
for a cleaner-looking interface. Preserve appropriate inline/template
optimization and measure real hot-path changes. Continue concrete capability
development rather than spending a whole session on structural cleanup.

## Dependency Discipline

Dependencies follow explicit, understandable directions.

- Prevent circular subsystem dependencies.
- Keep implementation details private.
- Use forward declarations where appropriate.
- Avoid unnecessary transitive includes.
- Keep public headers focused and independently compilable where practical.
- Do not introduce service locators, global managers, event buses, or speculative interfaces without a concrete need.

## Performance, Scalability and Integration by Design

Modularity is one means to production readiness, not the sole goal. Every
major package considers CPU/GPU time, memory, allocations and copies, cache
behavior, synchronization, blocking and subsystem conversion costs. Prefer
contiguous data, reusable storage, immutable resource sharing, bounded
residency/upload work, batching and measured parallelism where useful; avoid
per-frame allocations/resource creation and virtual dispatch in hot loops.
Do not add a generic framework without an immediate consumer.

Separate authoritative simulation from presentation snapshots and optional
effects. Define read/write ownership and deterministic ordering before
parallelizing. Hardware capabilities, quality tiers and budgets control
optional work; do not make high-end effects essential to gameplay or promise
identical FPS on different hardware. Public editor/runtime contracts must
represent the same engine assets, transforms, materials and collisions.

## Feature Development Rule

Before implementing a significant new engine feature:

1. Identify its owning subsystem.
2. Inspect existing modules and extension points.
3. Determine whether the feature belongs in an existing component or requires a new coherent component.
4. Document new ownership and dependency boundaries.
5. Implement the feature in the appropriate module.
6. Establish characterization tests and relevant before/after workloads.
7. Separate mechanical extraction from deliberate behavior or performance changes.
8. Validate exact runtime consumers and measure the affected path; report limitations.

Specific rules:
- New rendering features must not automatically accumulate inside `VulkanBackend.cpp`.
- New physics features must not automatically accumulate inside `CharacterController.cpp`.
- New asset formats must not automatically accumulate inside a single importer implementation.

## Preserve Existing Architectural Contracts

- NovaCore remains reusable and independent of Nemisis.
- Nemisis depends on NovaCore, never the reverse.
- Preserve deterministic simulation, public API compatibility, resource ownership, headless support, standards-correct asset import, and server authority.
- Public API lives in `engine/include/novacore`; implementation in `engine/src`.
- Preserve the existing public CMake target: `Novacore::Engine`.
- Initially preserve the existing linkable engine library and introduce internal modular organization.
- Consider separate static libraries or object-library targets only when they solve an actual build, dependency, or ownership requirement.
- Do not introduce C++ language modules, dynamic plugins, a replacement ECS framework, a render graph, or a new physics backend simply to make the project appear more sophisticated.
- Use compatibility headers or forwarding APIs when a public-header migration is necessary.
- Do not duplicate implementations across old and new paths.
- Remove obsolete code only after its replacement is validated.

## Build Target Structure

Primary target: `novacore_engine` (alias `Novacore::Engine`).

Executable targets:
- `novacore_server` — dedicated server
- `novacore_engine_sandbox` — standalone engine sandbox
- `novacore_asset_inspect` — asset inspection tool
- `novacore_world_editor` — optional native World Editor candidate

Test targets are organized by subsystem under `tests/`.

## Module Ownership and Boundaries

| Subsystem | Directory | Public headers | Implementation |
|-----------|-----------|----------------|----------------|
| Core | `engine/src/core`, `engine/include/novacore/core` | Application, Config, FixedStep, Log, Time, Assert | Application.cpp, Config*.cpp, FixedStep.cpp, Log.cpp, Time.cpp |
| ECS | `engine/src/ecs`, `engine/include/novacore/ecs` | World, Entity, Components | World.cpp |
| Platform | `engine/src/platform`, `engine/include/novacore/platform` | Window, Input, InputAction, AudioOutput | Window.cpp, Input.cpp, InputAction.cpp, AudioOutput.cpp |
| Math | `engine/include/novacore/math` | Types | (header-only) |
| IO | `engine/src/io`, `engine/include/novacore/io` | FileSystem | FileSystem.cpp |
| Assets | `engine/src/assets`, `engine/include/novacore/assets` | AssetTypes, AssetRegistry, AssetStreamer, AssetManifest, GltfDocument, GltfAnimationBridge, GltfMetadata | Asset*.cpp, Gltf*.cpp, ImageDecoder.cpp |
| World | `engine/src/world`, `engine/include/novacore/world` | WorldDocument, WorldJson | WorldDocument.cpp, WorldJson.cpp |
| Animation | `engine/src/animation`, `engine/include/novacore/animation` | AnimationClip, AnimationTypes, AnimationRuntime, Skeleton | AnimationClip.cpp, AnimationTypes.cpp, AnimationRuntime.cpp, Skeleton.cpp |
| Render | `engine/src/render`, `engine/include/novacore/render` | Renderer, Mesh, UiDrawData, VulkanRuntime | The facade composes `vulkan/backend`. Passes depend on camera, geometry, visibility, materials and lighting. `postprocessing` owns GTAO, temporal history, HDR resolve and scene-color copies. |
| Physics | `engine/src/physics`, `engine/include/novacore/physics` | PhysicsSystem, RigidBodyWorld, CharacterController, MovementSimulation | `character/` handles sweeps, probes and contacts. `authoring/` converts authored collision. `replay/` runs fixed-tick motor commands and builds the sandbox scenario. |
| Net | `engine/src/net`, `engine/include/novacore/net` | Client, Server, BitStream, Protocol, LocalDatagram, Loopback, SequenceBuffer, SnapshotReplication, Reconciliation, InterpolationBuffer, Types | Client.cpp, Server.cpp, BitStream.cpp, Protocol.cpp, LocalDatagram.cpp, Loopback.cpp, SnapshotReplication.cpp |
| Sandbox | `engine/src/sandbox`, `engine/include/novacore/sandbox` | EngineSandbox | EngineSandbox.cpp |

## Follow GTAO from a frame to the shader

1. The World Editor builds `RenderFrameInfo` in `EditorApplication.cpp` and submits it through `Renderer::beginFrame`. Its current viewport leaves `gtaoStrength` at the default zero. Nemisis `game/src/render/ShowcaseAtmosphere.cpp` provides a positive Aurelia example, `game/src/render/RenderTuning.cpp` applies the video setting and `game/src/GameApp.cpp` submits the frame. [Editor frame submission](../../tools/world_editor/app/EditorApplication.cpp) · [Public frame contract](../../engine/include/novacore/render/Renderer.hpp)
2. The renderer facade hands the frame to `VulkanBackend`. The backend prepares the pass per frame and calls `GtaoPass::record` during world command recording. `PostProcessPlan` gates the request, while `GtaoPass` owns the sampled-depth transition, descriptors and draw. [Renderer facade](../../engine/src/render/Renderer.cpp) · [Vulkan backend](../../engine/src/render/vulkan/backend/VulkanBackend.cpp) · [GTAO pass](../../engine/src/render/postprocessing/gtao/GtaoPass.cpp)
3. `FullscreenPass::Gtao` selects `gtao.frag.spv`. The shader build maps the GLSL source basename to that binary in `NOVACORE_SHADER_BINARY_DIR`. [Pipeline builder](../../engine/src/render/vulkan/pipelines/FullscreenPipelines.cpp) · [Shader source](../../shaders/vulkan/postprocessing/occlusion/gtao.frag) · [Shader build](../../cmake/Shaders.cmake)

Add new code beside the owner of its policy and resources. Register a new `.cpp` in the nearest subsystem CMake list and regenerate the [source map](ENGINE_SOURCE_MAP.md). A future frame pacing policy belongs in `vulkan/presentation` beside `PresentationPolicy` and `VulkanPresentTiming`. Keep frame-slot advancement and queue submission coordinated by `VulkanBackend` while that boundary is evaluated.

## Renderer capability boundary

The first Phase B slice introduces a private capability-discovery module at
`engine/src/render/vulkan/device/VulkanDeviceCapabilities.{hpp,cpp}`. It owns
instance-extension queries, queue-family discovery, device eligibility and
ranking, and surface capability/format/present-mode queries. Its selection
result contains borrowed handles and values only, not backend state. Checked
enumeration returns complete snapshots or fails closed.

The private `vulkan/device/VulkanDeviceContext` owns instance, SDL-created
surface, logical device and debug dispatch/counters; physical device and queues
are borrowed Vulkan handles. The window remains externally owned. The backend
must wait for GPU completion and retire swapchain, resource, synchronization and
command-pool children before context shutdown. Partial initialization follows
the same ordered cleanup. Context destruction is an idempotent fallback.
Pending studio optional device-feature negotiation must be preserved when
integrating its renderer checkpoint.

### Graphics pipeline creation

`vulkan/VulkanShaderInterfaces.hpp` defines the private host/shader binary
contracts used by recording, uploads and builders. `vulkan/pipelines/` owns
sky, contact-shadow, world geometry, mesh and UI graphics construction.
A short-lived `PipelineBuildTarget` borrows only device/name access,
render pass, extent and counters. The backend selects variant/output handles
and descriptor layouts and retains pipeline lifetime/destruction. Builders
must not access the backend implementation or mutate frame/swapchain state.
Future bloom/overlay and compute skinning paths must preserve their own pass,
layout, dispatch and lifetime semantics when joining this boundary.

See `docs/recovery/PROGRESS.md` for exact implementation revisions, integration
status, verification evidence and the next executable package.

## Public and Private API Boundaries

Public headers (`engine/include/novacore/`):
- Expose stable game-facing and editor-facing interfaces.
- Minimize implementation details.
- Avoid leaking Vulkan/SDL internals into game-facing APIs.
- Remain dependency-light; use forward declarations when practical.

Private implementation (`engine/src/`):
- May change freely provided public interfaces remain stable.
- Private headers are not included by external projects.
- Vulkan-specific types are confined to the render backend boundary.

## Runtime Lifecycle

1. Platform events are polled.
2. Raw device state is updated.
3. Input actions are built.
4. Elapsed time is accumulated.
5. Zero or more fixed simulation ticks execute.
6. Asynchronous streaming tasks update.
7. Render data is built from current world state.
8. Rendering executes.
9. The completed frame is presented.
10. Deferred destruction and housekeeping execute.

The renderer executes at variable frequency; simulation always executes at a fixed timestep.

## Resource Lifetime

- CPU-side and GPU-side resources are treated as separate lifetimes.
- GPU resources are never accessed directly from importer code.
- Rendering consumes extracted data, not ECS/game state.
- Deferred destruction preserves GPU synchronization and teardown contracts.
- Destruction order, fence waits, memory visibility, and frame indexing are preserved during extraction.

## World Editor Tool Boundary

The optional World Editor lives under tools/world_editor, with its own CMake
source list and private app, document, ui, viewport, platform and tests modules.
It consumes Novacore::Engine only, including public world persistence and camera
projection APIs. The project module validates generic playtest paths; project
launchers own asset catalog checks and working-directory selection. Runtime
world document types remain engine-owned and do not
depend on editor state, UI, dialogs or game code. Game repositories own authored
content, asset catalog semantics and runtime loading. Preserve the executable
target/path and the native readiness and subprocess protocols during extraction.

## Adding New Engine Features

Follow the Feature Development Rule above. Document ownership and dependency boundaries in this document or the relevant subsystem document before implementation.

## Adding New Renderer Passes

- New passes are extracted as coherent implementation units, not accumulated inside `VulkanBackend.cpp`.
- Maintain existing pass ordering and render behavior.
- Do not introduce a render graph as part of the initial refactor. A later incremental graph requires concrete measured pass/resource complexity, explicit transition/lifetime contracts, working consumers and review.
- Preserve shader interfaces, descriptor layouts, push constants, attachment formats, shader filenames, and compiled shader discovery.

## Extending Physics

- New physics features are separated by responsibility: geometry/collision, collision queries, character controller, rigid bodies.
- Keep Jolt-specific implementation private to its backend boundary.
- Preserve builds without Jolt.
- Preserve fixed-timestep determinism, collision ordering, contact identity, and state/contact hashes.

## Adding an Asset Importer

- Preserve existing public glTF import entry points.
- Retain original asset coordinate conventions.
- Maintain strict validation of offsets, ranges, sizes, indices, data types, external references, and untrusted input.
- Do not change mesh or animation output merely because implementation files move.

## Extending Networking and ECS

- Preserve wire format, protocol versions, byte ordering, packet bounds, sequence wrapping, and deterministic snapshot ordering.
- Keep game-specific authority, combat, match rules, and player policy in Nemisis.
- Do not force template implementations into incompatible translation-unit boundaries.
- Preserve existing entity validity, component ownership, and generation behavior.

## Long-term production capability requirements

These are planned extension requirements and acceptance targets, not a claim
that every listed capability exists. Evolve existing implementations in
bounded packages when the dependency and concrete consumer are ready.

| Area | Required extension boundaries and planned capabilities | Evidence |
|---|---|---|
| Rendering / shaders | Device capabilities, swapchain/render targets/offscreen viewports, resource residency and uploads, pass input/output/transitions, pipeline variants. PBR, linear lighting/color spaces, HDR/tone mapping, reusable material instances, mipmaps/compression, detailed meshes; directional/point/spot lights, IBL/reflections, scalable indirect lighting; cascaded or alternative shadows, soft/local/contact shadows, stable filtering, caster LOD/budgets; bloom, atmospheric/height fog, practical volumetrics, AO, AA, grading, optional advanced reflections/ray tracing. Evaluate forward/clustered/tiled/deferred against measured workloads. Frustum/spatial/optional occlusion culling, instancing, batching, LOD, pipeline cache, optional GPU-driven submission, resolution scaling and effect budgets. | Same-scene visual captures, validation layers, CPU/GPU frame percentiles, draw/geometry counts, RAM/VRAM, upload stalls, capability/quality fallbacks. Preserve studio features before replacing them. |
| Physics / KCC | Collision shapes, broad/narrow phase, ray/sweep/overlap, contact filtering/response, grounding, slopes/steps, penetration, motor, kinematic/dynamic bodies, moving platforms, constraints/joints, triggers/sensors and surface materials. Reusable acceleration, momentum, ground/air control, slide/wallrun/mantle/vault mechanics, high-speed collision and rotated authored geometry; game owns ability/tuning policy. | Fixed-tick replays, position/velocity/contact hashes, high-speed/rotated geometry and multi-body fixtures, step time and latency, optional Jolt and headless parity. |
| ECS | Stable generational entities, lifecycle, typed storage, cache-friendly iteration, multi-component queries, deferred structural changes, explicit read/write access, safe scheduling. Transform/render/physics/animation/replication/world/light/camera/hierarchy extraction; no duplicate authoritative transforms. Sparse/dense/archetype choices require measured benefit. | Entity-count/access-pattern benchmarks, invalid handle and lifecycle contracts, deterministic ordering, allocations/memory/iteration cost. |
| Networking | Transport, serialization/validation, connection/sequence state, snapshot deltas/baselines, interpolation/prediction/reconciliation, clocks and diagnostics, bounded historical state, timestamped commands, generic historical hitbox/transform queries, lag compensation and interest management. Server authority; Nemisis owns damage, hitbox definitions, combat and scoring. | Latency/jitter/loss/reorder and multi-player controlled replay; tick cost, bandwidth, prediction/reconciliation errors and historical query/hit discrepancies. No claim of perfect hit registration under arbitrary networks. |
| Animation / rigging | Skeleton validation, poses/clips/sampling/playback, blend layers/masks, states/graphs/blend spaces/additive/aim offsets, IK/constraints, retargeting, sockets, root motion boundaries, compression/cache/LOD, CPU/GPU skinning. Coherent FPS hand/weapon/camera transforms and third-person locomotion from authoritative state; visual evaluation not required on server. | Actual Nemisis rigs and cooked clips, matched poses/socket/IK captures, CPU/GPU parity, per-character and multi-character frame cost. Preserve coordinate conventions. |
| Assets / world | glTF container/buffer/accessor/mesh/node/material/image/skin/animation/metadata validation, stable registry and cooked/CPU/GPU lifetime separation, Blender-exported detailed geometry/texture/LOD/collision proxies, reusable prefabs/instances, bounded async asset and world-section streaming as justified. Never ship direct Blender authoring-file loads. | Malformed/import parity, actual cooked fixtures, shared identity/residency budgets, load/upload latency and editor-to-game round trip. |
| Editor / platform / shared runtime | Reusable world, assets, materials, lights, physics, hierarchy, markers, animation/rig/socket preview and diagnostics APIs; editor cannot depend on private Vulkan. Profiling scopes, allocation/timing telemetry, scratch storage and scheduling only with real consumers. | Native viewport and input, public installed SDK, exact editor/game round trip, headless simulation, real frame and resource lifecycle gates. |

### Reproducible performance acceptance

Record exact revisions, scene/cooked assets, hardware/driver, build flags,
resolution/quality, warm-up and sample counts. Report CPU/GPU frame p50/p95/p99
and consistency, peak/resident RAM, VRAM, draws/visible geometry, resource
residency/allocations/uploads, animation/physics/server tick cost, bandwidth
and streaming/loading latency as relevant. Compare matched scenes and separate
profiling overhead from production timing. Representative workloads: empty
baseline, detailed outdoor and indoor spaces, many repeated assets, dynamic
lights/shadows, multiple animated characters, Nemisis 6v6 and native editor.
Define low/medium/high capability-based profiles and budgets from real hardware
measurements; no invented thresholds. Unknown hardware/metrics remain unknown.
Never infer visual correctness, deterministic physics or speed from compilation
alone. Preserve optional/headless paths and production releases.

## Validation Protocol

For each work package:

1. Establish the exact baseline revision.
2. Identify the intended responsibilities and allowed file scope.
3. Run or collect the applicable baseline tests.
4. Add missing characterization tests when required.
5. Extract or reorganize a coherent responsibility.
6. Verify public API compatibility.
7. Run focused tests.
8. Run applicable full engine suites.
9. Validate the exact engine candidate against Nemisis.
10. Obtain independent review.
11. Publish the PR.
12. Merge only after required gates pass.

Prefer mechanical movement commits before separate semantic changes. Use `git mv` where appropriate, but do not rely on rename detection alone as proof of behavior preservation.

## Quality and Maintainability Targets

Record before and after:
- Source-file sizes
- Largest implementation files
- Responsibilities extracted
- Public-header dependencies
- Circular dependencies identified and removed
- Build configuration complexity
- Test coverage and contract preservation
- Clean build duration where measurable
- Incremental compilation cost
- Runtime performance for affected subsystems

Do not use file count as the primary success metric. Do not sacrifice runtime performance, readability, or coherent ownership merely to reduce lines per file.

## Studio UI and input ownership

The editor-local input module owns configurable chords, context routing and shared
commands. The optional docked UI lives in tools/world_editor/ui/studio; it uses
public UiDrawData and a pinned editor-only Dear ImGui dependency. SDL event
observation is isolated in the tool platform module. Runtime and game binaries
do not link ImGui. Follow the Studio production plan in studio/STUDIO_PRODUCTION_PLAN.md.
