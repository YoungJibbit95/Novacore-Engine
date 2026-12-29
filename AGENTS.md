# AGENTS.md

## Studio planning and owner communication

Use the current owner request and the active plan. In the paired workspace follow the parent AGENTS.md and Studio-Workflow/ROSTER.md. Check the owning recovery record and relevant pending changes once. Reuse that context until the scope or working state changes. The lead consolidates planning, vault and release records at integration or handoff.

## Independent studio assignments and Graphify

For a clear fix, go directly from the affected code to implementation and a focused check. No separate plan, delegation, full build or status document is required for a routine edit. For a larger assignment give the technical goal and current behavior, gap, ownership and constraints, and observable acceptance. Keep corrections with the same owner. Teams choose the implementation and can run isolated builds and local checks independently. Coordinate shared outputs and heavy jobs.

Use Graphify for substantive work and review. Reuse relevant lookups for the same scope and revision. Verify symbols, callers and tests against local changes. Check both repos for shared contracts. In the paired workspace use Studio-Workflow/Check-Graph.ps1 and the Graphify guide. In an isolated checkout compare commitSha with HEAD and the affected paths. Continue locally on missing or stale results. Never upload private changes to refresh the graph.

Automated windowed tests on the shared Windows workstation use the Nemisis private-desktop runner. GPU use requires an active owner-approved window.

From the shared root use `py -3 -B Nemisis/tools/run_background_test.py --cwd <working-directory> --log <log> --audit <audit.json> -- <absolute executable> <arguments>`. This keeps test windows off the user's active desktop.

NovaCore is a reusable C++23 engine consumed by Nemisis. Engine development serves production needs, stability, measured performance, and
the owner-approved capability roadmap in docs/architecture/MODULAR_ARCHITECTURE.md.
Ship bounded, validated improvements; do not postpone all modernization until
modularization is complete.

## Ownership

Dependency direction is always `Nemisis -> NovaCore`. NovaCore owns runtime and
fixed-step simulation, configuration/logging, platform/input, math, ECS, rendering
and GPU resources, generic assets/import/streaming, physics/KCC mechanics,
animation runtime, networking primitives, and headless server runtime.

Nemisis owns movement policy/tuning, weapons/damage/TTK, teams/matches/scoring,
spawn rules, gameplay UI, maps, asset mounts, input tuning, and presentation.
Do not add Nemisis headers, content, balance data, or per-asset axis repairs.

Public API lives in `engine/include/novacore`; implementation in `engine/src`.
Keep headers dependency-light, use forward declarations when practical, and do
not leak private headers or Vulkan/SDL internals into game-facing APIs. Preserve
working APIs unless a demonstrated production or roadmap need justifies changing
them. No replacement render graph during B1–B6; evaluate a later incremental graph
only with measured need, explicit lifetimes, compatible consumers and review.

## Contracts to preserve

* Deterministic fixed-step simulation, explicit ticks, headless/dedicated-server
  support without window/audio/GPU dependencies, and shared simulation behavior.
* Explicit ownership and stable handles; generation/liveness validation, deferred
  entity destruction, data components, behavior systems, and no actor inheritance.
* Camera presentation separate from authoritative physics; capsule sweeps,
  contacts, grounding, slopes, step/snap, moving supports, and mantle geometry.
  Game-specific ability policy stays in Nemisis.
* GPU synchronization, destruction order, deferred release, dynamic meshes, and
  swapchain recreation. Rendering consumes extracted data, not ECS/game state.
  Keep CPU assets separate from GPU resources and retain null/tool render paths.
* Standards-correct glTF/GLB hierarchy, TRS/matrix, accessors, skins, and animation.
  Assets flow manifest -> registry -> CPU load -> GPU upload -> stable handle.
  Keep source/cooked/metadata distinct; invalid required data must report errors.
* Strict deterministic packet serialization, bounds checks, sequence invariants,
  and existing prediction/reconciliation. Clients never decide authoritative
  damage, score, spawns, objectives, or match results. Transport paths share logic.

After engine implementation changes, build/test Nemisis against the exact changed
engine revision and record it. Tests for TTK, weapon tuning, objective scoring,
and spawn safety belong in Nemisis.
## Modular Architecture Workflow

NovaCore follows a permanent modular engine architecture workflow defined in
`docs/architecture/MODULAR_ARCHITECTURE.md`. The agent skill
`.agents/skills/novacore-modular-architecture/SKILL.md` encodes the same rules
for tool-assisted work. These rules apply to all future engine feature
development, not only the current modularization initiative. They supplement,
and do not replace, the existing ownership, contract, and recovery rules below.

Mandatory principles:

### Responsibility-based decomposition

Each source file, class, and internal module has a clearly identifiable primary
responsibility. Separate subsystem orchestration from detailed implementation.
Avoid adding unrelated functionality to already oversized files. Prefer
meaningful, cohesive implementation units over giant monolithic classes.

### File size guidelines

Use approximately 300–800 lines as an advisory range for ordinary
implementation files. Investigate files approaching or exceeding 1,000 lines for
possible responsibility boundaries. These are review guidelines, not hard
limits. Do not split coherent algorithms, tables, template implementations, or
tightly coupled code merely to satisfy a line-count metric. Do not create
hundreds of trivial files or one-function wrappers without architectural value.

### Continuous source and directory modernization

Improve structure where the feature benefits. Keep related sources, headers, shaders, tests and build registration together. Keep mechanical moves distinguishable from behavior changes. Review the affected boundaries when they change. Unrelated restructuring can wait.

### Dependency discipline

Dependencies follow explicit, understandable directions. Prevent circular
subsystem dependencies. Keep implementation details private. Use forward
declarations where appropriate. Avoid unnecessary transitive includes. Keep
public headers focused and independently compilable where practical. Do not
introduce service locators, global managers, event buses, or speculative
interfaces without a concrete need.

### Performance, scalability and extensibility by design

Consider CPU/GPU time, RAM/VRAM, cache locality, allocations, copies,
synchronization and blocking before choosing boundaries. Preserve hot-loop
efficiency and reuse immutable data, buffers and descriptors. Use batching,
contiguous storage, bounded pools and parallel preparation only for demonstrated
workloads. Do not introduce universal managers or speculative abstractions.
Keep essential simulation independent of optional visual quality, choose
hardware-supported paths with explicit fallbacks and measure representative
quality tiers. Define authority, ownership, data contracts and dependency
direction across ECS, physics, animation, rendering, assets, network and editor.

### Feature development rule

Choose the owning module and extend it or introduce a cohesive component. Implement through the real consumer. Document new public boundaries when they change. Measure performance-sensitive paths against a reproducible baseline.

New rendering features must not automatically accumulate inside
`VulkanBackend.cpp`. New physics features must not automatically accumulate
inside `CharacterController.cpp`. New asset formats must not automatically
accumulate inside a single importer implementation.

### Preserve existing architectural contracts

NovaCore remains reusable and independent of Nemisis. Nemisis depends on
NovaCore, never the reverse. Preserve deterministic simulation, public API
compatibility, resource ownership, headless support, standards-correct asset
import, and server authority. The updated workflow replaces only conflicting
restrictions on owner-authorized modularization; it does not weaken unrelated
safeguards.

## Recovery workflow

Work on local main. Preserve other contributors' edits, source assets and the last working build. Size the change to the requested outcome. Combine related implementation, integration and fixes across subsystems where useful. Keep unrelated work separate. Check open PRs and dependencies before publication or when ownership overlaps.

## Renderer changes

Keep camera visibility, light-volume visibility, GPU command recording and
resource lifetime in separately testable units. Share bounds and transform
conventions between passes. Compute static bounds at upload and publish dynamic
bounds together with the vertex buffer for that frame slot. Keep material and
lighting policy in extracted frame data so maps can share the same renderer.

For an optimization that suppresses draws, exercise the boundary cases in the
CPU suite, compare the same camera frames on Vulkan with the optimization on
and off, and record submitted work. For timing claims use an optimized build,
the same map, resolution and route. Attribute timestamp results to the completed
submission and report frame-time percentiles separately from GPU pass times.

## Validation and Git discipline

Choose checks by impact. Documentation or workflow edits need a consistency and diff check. For code, start with the affected target and existing tests. Add focused regression coverage for new behavior or reproduced failures. Expand to affected consumers for shared contracts. Run the full applicable build at integration or earlier when the risk warrants it. Reuse valid results for unchanged inputs.

Optional dependency-light commands:

```powershell
cmake --preset local-debug-no-deps
cmake --build --preset local-debug-no-deps
ctest --test-dir build/local-debug-no-deps --output-on-failure
```

On MSVC use `windows-vs2022-no-deps` and CTest with `-C Debug`. For visible
Windows validation use `windows-msvc-debug`; use `windows-ninja-vcpkg-debug`
only when its toolchain is available. Missing GPU/SDK support is not a successful
Vulkan test. Preserve graphics code when the environment cannot validate it.

Keep existing coverage. Verify replacements before retiring obsolete tests. Never hide failures to obtain green CI. Report relevant gaps or failures. Require runtime evidence for visible results and comparable measurements for performance claims.

## Continuous studio delivery

For YoungJibbit95/Novacore-Engine and YoungJibbit95/Nemisis the owner authorizes studio development, local integration, topic commits, pushes, pull requests and individually gated merges. The integration lead owns publication and final merges. Keep all other projects and user edits outside that authority.

The lead checks actual account limits before dispatch, on increasing concurrency and near the reserve. Account for all workers and in-flight work. Respect the owner's limit and at least 5% reserve. Use the lowest remaining allowance across applicable windows. Never buy credits, reset the account or change billing.

| Remaining allowance | Studio action |
| --- | --- |
| Above 30% | Coordinate normal production and checkpoint regularly. |
| Above 15% through 30% | Reduce package size and publish verified increments continuously. |
| Above 10% through 15% | Finish existing increments, collect reviews and prepare releases. |
| Above 5% through 10% | Enter shutdown. Start no new agents. Preserve unfinished branches, complete essential validation and publish eligible work. |
| 5% reserve | Return the final checkpoint before reaching the reserve. Allow for concurrent use and reporting delays. |

Publish each verified package as a scoped PR to main. Check the public base, exact diff, dependencies, rights and private or generated files. Keep unpublished local work separate. Record the revisions, relevant checks and open risks once per package.

Only the lead may merge after independent review, relevant local suites, real Vulkan and visual acceptance where applicable, successful current-head CI, clean scope, mergeability, satisfied dependencies and compatibility with the target. Preserve branch protection, reviews and tests. Avoid force-pushes, duplicate aggregate integration and history rewrites. For engine changes, validate NovaCore independently and its exact candidate in Nemisis. For dependent releases merge the engine first, pin Nemisis to the reachable integrated commit and repeat consumer validation. Verify main revisions and post-merge CI. At shutdown record pending CI, open PRs, exact identities, unfinished work and the next executable action.

Preserve irreplaceable source assets and existing communication safeguards.

Update the lightweight recovery record with commits/PRs, exact engine revisions,
validation, baseline failures, blockers, and the next executable step. Keep
ownership, architecture, and build instructions accurate. Do not describe plans
as implemented or add large competing documentation systems.
