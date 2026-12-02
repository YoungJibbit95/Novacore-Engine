# Measurements on the integration candidate

MSVC x64 Release, RTX 3070 Ti, NVIDIA 616.92. Nemisis `8b9424f46c6aaca748d391e801f8b934c555b1d7` ran the native Vulkan Facility south-gate route for 360 fixed ticks at 60 Hz. Both private-desktop runs rendered at 1920 × 1080 with the Vulkan-enabled SDL 3.4.10 DLL. Both reached the same endpoint, recorded eight simulated shots and four hits, reported zero skipped frames and ended with zero foreground violations.

| Measured quantity | Existing upload path | Optional VMA staging |
|---|---:|---:|
| Game executable SHA-256 | `5ec971669d6d790a1e5c00f9bc49efbf10cfd6a78348dbfbb848e7bcec5dfb73` | `c3a3948cd6a0de3b7ad1dd809f9c269d999f3b9278dc629bedd4cec9da193ee6` |
| Frames after warmup | 7,822 | 8,304 |
| CPU frame wall time, median / p95 | 0.612 / 1.258 ms | 0.598 / 1.227 ms |
| Timed GPU passes, median / p95 | 0.433 / 0.456 ms | 0.431 / 0.453 ms |
| Indexed draws, median / p95 | 49 / 58 | 56 / 60 |
| Submitted indexed triangles, median / p95 | 329,344 / 329,932 | 329,596 / 330,268 |
| Resident material bytes | 493,100,032 | 493,100,032 |

The GPU column sums the shadow, world, post and UI timestamps of each measured frame. The route advances by simulation time; the two runs sampled different frame counts and draw distributions on a shared workstation. These are single-run workload measurements. The transfer microbenchmark in the [staging contract](contracts/vma-staging.md) directly tests allocation reuse. Neither measurement establishes sustained competitive-match performance.

The stock Release engine CPU benchmark measured 3,814 ns per KCC fixed tick on the default sandbox workload. For the Nysa spectrometer, seven warm invocations of the headless asset inspector measured 66.89 ms median and 17,350,656 bytes median peak process working set. Timing includes process launch, file open, parse, inspection and exit. It excludes GPU upload. Device heap budgets and the two-resource allocation test are recorded in the [physics and memory contract](contracts/physics-memory.md).

The [animation handoff](contracts/animation-rigging.md) records real GLB sampling, GPU palette parity and Rigify export. The [ACL report](research/acl/README.md) compares 423 poses at a common 1 mm limit. The [asset handoff](contracts/asset-cooking.md) records mesh-cache simulation and FBX deformation parity. Hardware families beyond the RTX 3070 Ti, full-match memory peaks, KTX streaming residency, equivalent Filament/native camera timings and device-loss injection remain unmeasured.
