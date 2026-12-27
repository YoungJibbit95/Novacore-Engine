# AGENTS.md

## Studio planning and owner communication

When the NEMISIS Studio Vault is available, read its agent entry, Idea Inbox,
linked owner lists, Planning Desk, Development Queue and latest checkpoint at
the start of Studio work. Give each new owner idea a single linked plan with
its source, owning subsystem, first implementation step and observable
acceptance. Record suggestions, decisions, tested revisions, PRs and remaining
work in the vault at each package boundary. Keep repository recovery records
and test results as the technical evidence.

Develop locally on `main`. Publish each verified package as a scoped GitHub
PR to `main`, keep unrelated local commits out of the PR, and have the
integration lead merge it once its checks and reviews pass.

On the shared Windows workstation, launch automated windowed tests and recordings through the sibling Nemisis private-desktop runner. From the shared root use `py -3 -B Nemisis/tools/run_background_test.py --cwd <working-directory> --log <log> --audit <audit.json> -- <absolute executable> <arguments>`. This keeps test windows off the user's active desktop.

## Shared studio

The integration lead serializes public API and consumer changes and verifies the exact engine and game working trees together. NovaCore builds independently.

## Independent studio assignments and Graphify

In the paired workspace read the shared AGENTS.md, Studio-Workflow/BOARD.md
and Studio-Workflow/ROSTER.md from the parent directory. Use the live files,
not archived startup scripts. The lead schedules heavy builds, integration,
independent review, shared records and publication. Work through the assigned
outcome, consumer checks and fixes autonomously. Report blocking decisions,
collisions or safety issues promptly and return one consolidated handoff.
Respect the higher of the owner-specified reserve and the standing reserve,
including all in-flight work.

Before assigning or revising work, compare the plan with local code, pending
changes and active assignments. Drop completed or duplicate scope. Each team
owns one or two substantial features per run, integrated through the actual
game or editor. Require observable improvement against the baseline. Time,
line counts and isolated tests cannot establish delivery. Team and
subagent briefs contain only the technical goal and current behavior, the
specific gap, owned paths and task-specific constraints, and measurable
acceptance at the consumer. Leave implementation choices to the assigned specialist.
Keep standing instructions out of briefs. Research, planning and documentation
must support a technical decision or implementation check.

For substantive development and review, use Graphify to find the affected
symbol, callers or impact and linked tests. Query each repository separately
for shared contracts. In a paired workspace follow the parent directory's
Studio-Workflow/skills/graphify-development/SKILL.md and run
Studio-Workflow/Check-Graph.ps1 with the repository and graph commitSha.
In a standalone checkout compare commitSha with `git rev-parse HEAD`, inspect
`git status --short`, and diff relevant paths from the graph revision when
available. Verify local callers, build switches, assets and tests directly.
Continue locally when the index is missing, partial or stale. Record the
revision, relevant dependency, actual tests and any gap in the handoff.
Never upload private changes to refresh the graph.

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

At the beginning and end of every significant subsystem package, inspect the
implementation files, public/private headers, dependency direction and directory
ownership. Make justified structural improvements in the same work package as
the technical advancement; do not reserve them for a separate endless rewrite.
Group related source, headers, shaders, tests, tools and build registration by
actual responsibility in subsystem-owned directories; avoid both oversized
monoliths and overcrowded flat folders. Create no speculative empty scaffolding.
Use the 300–800 line advisory range and investigate files above roughly 1,000
lines or combining substantial responsibilities, not as arbitrary split quotas.
Keep coherent algorithms together, implementation detail private, and use
consistent descriptive names. Preserve explicit lifetimes, borrowed views,
stable handles, contiguous data, immutable sharing, batching and compiler
optimization; avoid unnecessary copies, allocations, virtual calls,
synchronization and conversions. Record justified deferred decomposition,
CMake registration, dependencies, public compatibility and regression evidence.
Separate reviewable mechanical moves from deliberate behavior/performance
changes in commits. Keep the actual development roadmap moving.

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

Before implementing a significant new engine feature:

1. Identify its owning subsystem.
2. Inspect existing modules and extension points.
3. Determine whether the feature belongs in an existing component or requires a
   new coherent component.
4. Document new ownership and dependency boundaries.
5. Implement the feature in the appropriate module.
6. Establish characterization tests and a reproducible performance baseline.
7. Keep mechanical extraction separate from intentional correctness or performance changes.
8. Verify exact-revision consumers, runtime behavior and relevant measurements.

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

Prioritize stability, simplification, playability, and shipping. Prefer small to
medium, coherent, validated changes with one responsibility per PR. Simplifying
code and deleting unnecessary complexity are valuable outcomes. Historical
feature lists are reference, not the active backlog.

At every session start check Git status, branches/remotes, open PRs, and
`docs/recovery/PROGRESS.md` plus `ROADMAP.md` when present. Preserve uncommitted
user changes and isolate work in a separate worktree when needed.

* Preserve behavior during refactoring; avoid full rewrites.
* Reuse existing structures before adding files/classes or interfaces.
* Add abstractions only for real, current ownership boundaries. Do not create
  managers, registries, frameworks, service locators, event buses, or generic
  interfaces for one-off problems.
* Add features for a concrete product need, measured limitation, stability blocker
  or approved capability-roadmap requirement with a real consumer and acceptance gate.
* After implementation, search for obsolete code, duplicate paths, workarounds,
  tests, and documentation. Verify replacements before removing old behavior.
* Do not combine broad renderer, KCC, networking, assets, and gameplay changes.
* Give concise progress updates for meaningful findings; keep routine edits quiet.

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

Start with the dependency-light build:

```powershell
cmake --preset local-debug-no-deps
cmake --build --preset local-debug-no-deps
ctest --test-dir build/local-debug-no-deps --output-on-failure
```

On MSVC use `windows-vs2022-no-deps` and CTest with `-C Debug`. For visible
Windows validation use `windows-msvc-debug`; use `windows-ninja-vcpkg-debug`
only when its toolchain is available. Missing GPU/SDK support is not a successful
Vulkan test. Preserve graphics code when the environment cannot validate it.

Run relevant existing tests and the available full build. Add/update tests for
new behavior or real bugs, not merely to justify an AI-generated workaround.
Refactors retain behavior coverage. Before deleting/substantially changing a
test, record its original contract, current validity, and replacement coverage.
Never disable failures merely to obtain green CI. Separate passed, failed before
the change, not run, and environment-blocked checks in reports.

## Continuous studio delivery

For YoungJibbit95/Novacore-Engine and YoungJibbit95/Nemisis the owner authorizes studio development, local integration, topic commits, pushes, pull requests and individually gated merges. The integration lead owns publication and final merges. Keep all other projects and user edits outside that authority.

Read the supported Codex account rate limits at start, at package boundaries, before increasing concurrency and before shutdown. Record the reported windows, remaining percentages and reset times. Use the lowest remaining percentage across applicable windows. When a window is unavailable, record that, work in small checkpoints and request a reading if needed. Context capacity is a different measurement. Never buy credits, reset the account or change billing.

| Remaining allowance | Studio action |
| --- | --- |
| Above 30% | Coordinate normal production and checkpoint regularly. |
| Above 15% through 30% | Reduce package size and publish verified increments continuously. |
| Above 10% through 15% | Finish existing increments, collect reviews and prepare releases. |
| Above 5% through 10% | Enter shutdown. Start no new agents. Preserve unfinished branches, complete essential validation and publish eligible work. |
| 5% reserve | Return the final checkpoint before reaching the reserve. Allow for concurrent use and reporting delays. |

Inspect local changes, existing aggregate PRs, the reachable engine pin and the last verified playable baseline before new production. Audit the intended diff, asset rights, large files, credentials, private paths and generated output. Publish validated packages through focused topic PRs. Record both revisions, the department, dependencies, local tests, head-specific CI, reproducible evidence and limitations. Use repository-accessible images, motion evidence or matched performance measurements as applicable.

Only the lead may merge after independent review, relevant local suites, real Vulkan and visual acceptance where applicable, successful current-head CI, clean scope, mergeability, satisfied dependencies and compatibility with the target. Preserve branch protection, reviews and tests. Avoid force-pushes, duplicate aggregate integration and history rewrites. Validate NovaCore independently and its exact candidate in Nemisis. Merge the engine first, pin Nemisis to the reachable integrated commit and repeat consumer validation. Verify main revisions and post-merge CI. At shutdown record pending CI, open PRs, exact identities, unfinished work and the next executable action.

Preserve irreplaceable source assets and existing communication safeguards.

Update the lightweight recovery record with commits/PRs, exact engine revisions,
validation, baseline failures, blockers, and the next executable step. Keep
ownership, architecture, and build instructions accurate. Do not describe plans
as implemented or add large competing documentation systems.
