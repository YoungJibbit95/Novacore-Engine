# NovaCore Engine Execution Roadmap

[R54 · Rendering, 165 FPS und die zwölf Vergleichsszenarien](nexus/engine/RENDERING_165.md)

For the December architecture work, use the [engine work packages](nexus/engine/README.md)
and [shared dependency order](nexus/ORDER.md). The July audit below supplies
historical measurements for comparison.

Truth audit: 2026-07-11  
Baseline HEAD: `dbdfc38d092e018952ead43d9cb669333ebf70bc`  
Repository role: reusable C++23 FPS engine; never depends on Nemisis

## Status policy

- `verified`: production code plus current successful validation.
- `implemented-unverified`: implementation exists but the required environment/run was not validated.
- `partial`: a useful foundation exists while named production requirements remain.
- `planned`: no productive implementation yet.
- `blocked`: a concrete external or technical blocker prevents meaningful progress.

## Audited baseline

- Branch `main`, clean and aligned with `origin/main` at audit start.
- Dependency-light configure/build and 5/5 CTest passed.
- Visible Windows configure/build and 5/5 CTest passed with SDL3, Vulkan SDK, and shaders.
- Seven dependency-light sandbox scenarios passed: fixed step, ECS, loopback packets, asset manifest, movement replay, moving support, and animation blend.
- Bounded `novacore_server` process started, ticked, shut down, and exited zero; this is not evidence of authoritative gameplay.
- No Nemisis dependency was found in engine/server/sandbox/tests/CMake.

## Truth corrections

- Vulkan initialization, mesh upload, swapchain recreation, UI/sky/contact-shadow/viewmodel paths are implemented foundations, not a complete production renderer.
- Snapshot, baseline/delta, interpolation, prediction-history, and reconciliation-plan primitives exist; live UDP/session networking does not.
- Capsule sweeps and moving supports exist; triangle collision, dynamic rigid bodies, and authoritative replay validation do not.
- The dedicated server target is headless in dependency-light builds but `ServerWorld::tick` currently only advances a counter.
- Existing status/architecture prose sometimes describes target architecture as present implementation. Code and tests remain authoritative.

## Active engine dependency workstream for Nemisis Epic 1

### Goal

Provide game-agnostic, strict, testable character import and semantic-binding technology while Nemisis owns its canonical bones, sockets, clips, rigs, and content.

### Work packages

#### E1.NC.1 - Semantic skeleton binding

Status: `verified` on 2026-07-11 and integrated by the current Nemisis A1 body/arms profiles.

- Data-driven versioned contract.
- Required/optional joint and socket roles.
- Explicit accepted aliases with ambiguity rejection.
- Direct hierarchy and socket-to-joint checks.
- Stable semantic lookup and diagnostics.

Acceptance: runtime tests cover valid canonical binding, legacy aliases, missing requirements, ambiguous matches, wrong parent, wrong socket joint, and invalid contract data.

#### E1.NC.2 - Pose-correct glTF attachments

Status: `verified` for current TRS hierarchy sockets on 2026-07-11; matrix-only helper transform policy remains part of E1.NC.3 hardening.

- Follow actual socket node ancestry to the nearest skin joint.
- Compose intervening node transforms into socket-local space.
- Preserve authored offsets.
- Warn on legacy name fallback; never silently attach unknown sockets to root.
- Define matrix-transform handling explicitly.

Acceptance: a glTF fixture with a misleading socket name, real joint parent, and intermediate helper evaluates to the authored global transform.

#### E1.NC.3 - Animation import hardening

- Bounded skins, joints, tracks, keys, clips, sockets, and hierarchy depth.
- Explicit cubic-spline support decision rather than silent quality loss.
- Retarget input/output contract without game-owned names.
- Pose/socket/hitbox extraction APIs independent of rendering.

Acceptance: malformed/fuzz fixtures fail with bounded diagnostics; valid Nemisis fixtures pass through public APIs only.

#### E1.NC.4 - GPU migration preparation

- Stable skin palette layout and instance handles.
- CPU reference results retained for parity.
- Renderer consumes immutable palette/presentation data.
- No animation gameplay decisions in renderer code.

Acceptance: Epic-2 CPU/GPU parity fixture matches representative vertices and sockets within tolerance.

## Epic 0 - Engine control plane

### Required backend contract

Problem: the audit found a fake-success path when Vulkan was required but unavailable or backend creation failed.

Acceptance:

- `Renderer::create` returns false.
- `Renderer::isReady` remains false.
- A stable diagnostic is available to the caller.
- Null/SDL fallback remains available only when Vulkan was not required.
- Nemisis required-backend smokes propagate non-zero.

### CI and sanitizers

- Windows dependency-light warnings-as-errors build/test.
- Linux Clang warnings-as-errors ASan/UBSan build/test.
- Visible Windows Vulkan compile gate separate from live hardware smoke.
- Workflow status remains `implemented-unverified` until observed remotely.

### Benchmark spine

- Machine-readable fixed-step, KCC, and packet-envelope results are implemented with conservative catastrophe gates.
- Nemisis adds movement and snapshot-roundtrip gates; animation state/pose and authoritative server-tick benchmarks remain `planned` and are never reported as zero.
- Conservative catastrophe ceilings in portable CI.
- Stable-hardware baselines later use p50/p95/p99 variance gates.
- Missing instrumentation is `unknown`, never reported as zero.

### Server isolation

- Dedicated target should not initialize or require renderer/window/audio.
- Shared game simulation remains Nemisis-owned.
- Headless host tests validate ticks/state rather than only process exit.

### Epic-0 engine exit gate

- Required-renderer negative contract passes.
- Dependency-light full build/test/sandbox passes.
- Visible compile and hardware smoke evidence are reported separately.
- Sanitizer/CI/benchmark definitions exist with honest verification status.
- Documentation no longer labels target server/network/renderer architecture as current implementation.

## Capability roadmap

### Core/runtime - `verified` foundation

Next: phase timers, frame/transient allocation telemetry, job-system decision, startup/soak/crash gates.

### ECS - `partial`

Next: deferred structural commands, view iteration, packed storage migration benchmark, hierarchy/dirty propagation, replication metadata.

### Renderer - `partial`

Next order after Epic-1 dependency work:

1. Texture decode and image upload.
2. Sampler/descriptor/material instance cache.
3. glTF image/material residency and failure policy.
4. GPU joint palettes and per-instance animation buffers.
5. Culling, sorting, instancing, and frame allocator.
6. MSDF UI text, clipping, and batching.
7. Shadow maps and GPU timestamps/debug labels.

Exit: repeatable Client-1080p-144 profile meets the cross-repository budget and live GPU evidence covers create/resize/submit/present/recreate.

### Asset pipeline - `partial`

Next: cooker format/versioning, dependency graph, async request lifecycle, residency/eviction, zone ownership, hot reload, import fuzz gates.

### Physics/KCC - `partial`

Next: capsule-vs-triangle fixtures, broadphase, moving-platform rotation, dynamic body boundary, server replay validation, query/time budgets.

### Netcode - primitives `verified`, live transport `planned`

Next: production MTU limits, UDP, challenge/session state, reliable events, packet simulator, relevance/bandwidth, lag compensation, decoder fuzzing.

Security invariant: checksum is diagnostic integrity only, never authentication.

### Dedicated server - `partial`

Next: minimal engine host API plus Nemisis shared simulation integration; sessions/commands/physics/snapshots; 12-player p50/p95/p99 tick benchmark and soak.

## Validation commands

Dependency-light baseline:

```powershell
cmake --preset windows-vs2022-no-deps
cmake --build --preset windows-vs2022-no-deps --config Debug
ctest --test-dir build/windows-vs2022-no-deps -C Debug --output-on-failure
.\build\windows-vs2022-no-deps\Debug\novacore_engine_sandbox.exe --ticks 96 --json --no-telemetry --no-preview
.\build\windows-vs2022-no-deps\Debug\novacore_server.exe
```

Visible Windows compile/test:

```powershell
cmake --preset windows-msvc-debug
cmake --build --preset windows-msvc-debug --config Debug
ctest --test-dir build/windows-msvc-debug -C Debug --output-on-failure
```

The visible command proves a live Vulkan path only when runtime output asserts the Vulkan backend and submitted/presented frame stats.

## Current resume point

E1.NC.1/E1.NC.2 are integrated and locally verified (warnings-as-errors 6/6, MSVC ASan 6/6, and Nemisis visible 40/40). Return to Nemisis `E1.M2.WP1`; open only the bounded E1.NC.3 dependency work needed for canonical generator/clip import, malformed limits, explicit matrix/cubic-spline policy, retarget inputs, or animation/pose benchmarks, then return to the game ledger.
