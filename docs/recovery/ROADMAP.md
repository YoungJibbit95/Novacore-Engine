# Recovery roadmap

The five-workspace native Studio shell is integrated in
[engine #108](https://github.com/YoungJibbit95/Novacore-Engine/pull/108).
The next World task is ordered multi-selection with one group undo. For the
owner's Content Browser plan, the Nysa instrument already supports lookup
and live inspection. The next visual step is a thumbnail grid built from
real, bounded asset previews. The remaining five reference workspaces each
have an authoring acceptance scenario in the vault.

Current production priorities are on the shared [studio board](../../../Nemisis/docs/recovery/studio/BOARD.md). It admits measured rendering, character, network and KCC improvements alongside existing recovery milestones. Keep NovaCore APIs reusable and prove engine changes in the standalone suite and an actual consumer.

Work in bounded PRs. Historical status/feature lists are reference. See PROGRESS.md
before resuming; never repeat completed work or merge without approval.

| Step | Acceptance criteria |
| --- | --- |
| 0a Rules | Replace large-feature priorities; retain ownership, determinism, lifetime and validation rules. |
| 0b CI baseline | Windows/MSVC and Ubuntu/Clang configure/build; all dependency-light core, ECS, glTF, animation, networking and KCC suites run; failures preserve logs. |
| 1 Test/assets | Classify tests by contract/regression/integration/scaffolding/game; preserve standard glTF behavior and move game acceptance to Nemisis. No deletion without a recorded contract/replacement. |
| 2 Game support | Change engine APIs only for a concrete product/approved roadmap need with a real consumer; build/test both repos at an exact engine revision. |
| 3 Vertical slice support | Keep deterministic authoritative primitives sufficient for a complete two-player match; no speculative engine expansion. |
| 4 Consolidation | Extract renderer/importer/KCC responsibilities individually behind stable APIs, with lifetime and behavioral validation. No render graph or rewrite. |
| 5 Hygiene | Remove proven obsolete paths/artifacts; keep source assets recoverable and revalidate compatibility. |

## Executable modernization backlog

Use PROGRESS.md for actual states and exact revisions; the following are ordered
work packages, not completed features. Coordinate with the studio and editor
before touching overlapping implementations. Resolve actual branch reachability
and validate exact consumers before production pin changes.

| Package | Next production boundary |
| --- | --- |
| P0 Integration | Reconcile B1/B2 stack, studio variants and current editor; exact-head CI, independent review, hardware/consumer gates; merge reachable dependencies in order. |
| B3 Presentation / targets | Swapchain, views, depth, framebuffers, per-image semaphore lifetime, resize/recreation; prepare explicit offscreen target boundary. |
| B4 GPU resources | Buffers/images, allocations, staging/residency, mesh/texture sharing, descriptors, bounded async uploads and deferred destruction. Measure bytes/allocations/stalls. |
| B5 Recording / execution | Sky/world/mesh/shadow/UI/debug/compute/post passes; explicit inputs/outputs/transitions; no wholesale render graph. |
| B6 Coordination | Focus backend on lifecycle/frame orchestration; keep Renderer API stable. |
| C Physics | Geometry/query/contact, KCC and Jolt lifecycle; fixed-tick replay and real movement fixtures. |
| D Assets / world | glTF parser/accessor/mesh/node/material/skin/animation extraction, streaming and bounded residency; editor/runtime parity. |
| E Networking | Transport/protocol/snapshots/deltas/baselines/prediction/history, authoritative lag compensation infrastructure; controlled network simulation. |
| F ECS | Measure lifecycle/storage/queries before targeted storage/scheduling improvements; no speculative replacement. |
| G Animation / core / platform | Pose/clip/blend/IK/retarget/socket/skinning ownership, measured multicore/runtime scheduling, public editor and diagnostics contracts. |

Independent ready packages may proceed concurrently only without conflicts.
Each package uses the production capability requirements and reproducible
performance acceptance in docs/architecture/MODULAR_ARCHITECTURE.md. Advance
features in separate commits where justified, not after an arbitrary complete
engine rewrite. Preserve the usage reserve, tests, release artifacts and
integration-lead review gates.

## Continuous structural review

Every backlog package includes a beginning/end ownership, source/header and
directory review. Implement justified responsibility-owned folder changes
alongside the capability or correctness work, with independently reviewable
mechanical and semantic commits; verify CMake/API/dependencies and tests and
record any deferred extraction. Use the permanent criteria in
MODULAR_ARCHITECTURE.md rather than starting a separate cleanup phase.

B4 sequence: confirm submission/completion and retirement; then bounded reuse
and explicit fence-backed transfer ownership; measure and validate before
async batching or wider residency changes. B5 sequence: private recording
passes with borrowed inputs and explicit resource dependencies; preserve
pass ordering, transitions, native UI and studio-specific capabilities.
B6 follows actual remaining orchestration responsibilities, not a line quota.
P0 must preserve the latest editor asset preview/placement/serialization work
while reconciling the actual studio renderer and asset-owning game tree.

## Ownership

| Responsibility | NovaCore | Nemisis |
| --- | --- | --- |
| Simulation | Fixed-step runtime, ECS/lifetime, collision/KCC mechanics | Movement/ability policy, tuning, player sequencing |
| Rendering/assets | GPU lifecycle, generic submission, standards-correct import | Maps, cooked assets/sockets, mounts, camera and art poses |
| Network | Packets, sequences, generic replication/reconciliation | Game commands, authoritative combat and match schemas/rules |
| Acceptance | Reusable engine contracts | TTK, weapons, objectives, spawn safety, complete match |

No broad Vulkan/KCC refactor before its required coverage and a concrete product
or roadmap requirement, measured bottleneck or identified stability risk. Never remove per-asset fixes until the
replacement cook path has been validated in Nemisis.
