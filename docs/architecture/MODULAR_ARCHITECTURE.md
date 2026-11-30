# NovaCore Modular Architecture

<p align="center"><img src="../branding/documentation.svg" alt="NovaCore Engine technical reference" width="1040"></p>

<sub>[Engine handbook](../wiki/Home.md) · [Repository home](../../README.md)</sub>

<p align="center"><img src="../branding/diagrams/architecture.svg" alt="Conceptual architecture system flow; see detailed technical text below" width="1040"></p>

## Purpose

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

## Dependency Discipline

Dependencies follow explicit, understandable directions.

- Prevent circular subsystem dependencies.
- Keep implementation details private.
- Use forward declarations where appropriate.
- Avoid unnecessary transitive includes.
- Keep public headers focused and independently compilable where practical.
- Do not introduce service locators, global managers, event buses, or speculative interfaces without a concrete need.

## Feature Development Rule

Before implementing a significant new engine feature:

1. Identify its owning subsystem.
2. Inspect existing modules and extension points.
3. Determine whether the feature belongs in an existing component or requires a new coherent component.
4. Document new ownership and dependency boundaries.
5. Implement the feature in the appropriate module.
6. Add or update contract tests.
7. Verify integration and performance where relevant.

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
| Render | `engine/src/render`, `engine/include/novacore/render` | Renderer, Mesh, UiDrawData, VulkanRuntime | Renderer.cpp, VulkanBackend.cpp, VulkanRuntime.cpp, Mesh.cpp, UiDrawData.cpp, VulkanUiRenderer.cpp, VulkanMaterialTextures.cpp, VulkanDirectionalShadowMap.cpp, SkyEnvironment.cpp, VulkanBloom.cpp |
| Physics | `engine/src/physics`, `engine/include/novacore/physics` | PhysicsSystem, RigidBodyWorld, CharacterController, MovementSimulation | PhysicsSystem.cpp, RigidBodyWorld.cpp, CharacterController.cpp, MovementSimulation.cpp |
| Net | `engine/src/net`, `engine/include/novacore/net` | Client, Server, BitStream, Protocol, LocalDatagram, Loopback, SequenceBuffer, SnapshotReplication, Reconciliation, InterpolationBuffer, Types | Client.cpp, Server.cpp, BitStream.cpp, Protocol.cpp, LocalDatagram.cpp, Loopback.cpp, SnapshotReplication.cpp |
| Sandbox | `engine/src/sandbox`, `engine/include/novacore/sandbox` | EngineSandbox | EngineSandbox.cpp |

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
- Do not introduce a render graph as part of the initial refactor.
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
