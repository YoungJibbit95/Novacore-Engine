# Character controller comparison and Vulkan memory probe

## Movement and physics

The movement team can run the optional comparison through CTest. NovaCore owns the foot-space capsule queries and the fixed-step Jolt rigid-body adapter. Nemisis injects the gameplay velocity commands and retains authority over movement and reconciliation. The test drives both controllers against the same boxes without changing either game path.

Use Jolt 5.6.0 at `e77f175595e64cb44218cc9d9d56fc365ad0e36a`, MIT. The engine already checks Jolt's header/library ABI at initialization. The reference build used the existing Release GCC 13.2 Jolt package with `JPH_CROSS_PLATFORM_DETERMINISTIC`, and the tested engine archive had SHA-256 `8b73aa679deec7fc1eba63319f343e1060cf55d854949738d3679f35d4b6155b`. Use a matching package/configuration for the compiler or pass the verified source to the engine's existing FetchContent configuration. Full Jolt target options are in [Physics.cmake](../../../cmake/Physics.cmake). Public engine methods for rigid-body stepping, kinematic movement, shape casts, overlaps, contact events and sensors are declared in [RigidBodyWorld.hpp](../../../engine/include/novacore/physics/RigidBodyWorld.hpp).

```sh
cmake -S . -B build/jolt-comparison -DCMAKE_BUILD_TYPE=Release -DNOVACORE_ENABLE_SDL3=OFF -DNOVACORE_ENABLE_VULKAN=OFF -DNOVACORE_ENABLE_JOLT=ON -DFETCHCONTENT_SOURCE_DIR_JOLTPHYSICS=/path/to/verified/jolt
cmake --build build/jolt-comparison --config Release --target novacore_character_virtual_comparison novacore_physics_kcc_tests novacore_rigid_body_tests
ctest --test-dir build/jolt-comparison -C Release -R 'character_virtual|physics_kcc|rigid_body' --no-tests=error -V
```

Measured on engine base `a9ff13870e1cbdc722fc78eaa08a3e3e5fe53639`, 60 Hz with a 0.42 m radius, 1.80 m tall capsule and 0.003 m skin/padding. Initial foot position is (0,0,0). Each tick both solvers receive the same velocity including a 1 m/s downward contact bias. Ground snap and the Jolt extended stair helper are paired on the step courses.

| Route | Ticks | Native endpoint (m) | Jolt endpoint (m, rounded) | Peak separation (m) |
| --- | ---: | --- | --- | ---: |
| Level floor | 30 | 1, 0, 0 | 1, 0, 0 | 0.000000154 |
| Normal wall impact | 60 | 2.474, 0, 0 | 2.477, 0, 0 | 0.003000 |
| Glancing wall | 60 | 2.47415, 0, 2 | 2.477, 0, 2 | 0.002846 |
| 0.32 m curb | 60 | 0, 0.32, 4 | 0, 0.32, 3.86501 | 0.320000 |
| 1 m barrier | 60 | 0, 0, 1.574 | 0, 0, 1.577 | 0.003000 |

Both controllers reported ground support at each endpoint. All three CPU suites passed. The curb first exceeded the 35 mm comparison tolerance at tick 24. Its 13.5 cm horizontal endpoint difference blocks controller substitution. The test records the distinct stair endpoint so a behavior change prompts investigation. The game consumer at `8b9424f46c6aaca748d391e801f8b934c555b1d7` linked the installed engine package and passed `nemisis_movement_replay_tests`, `nemisis_greybox_collision_tests` and `nemisis_outer_facility_tests`. The consumer uses the existing NovaCore controller.

The movement owner should replay the same curb against real Nemisis input and compare contact timing, then add ramp seams, moving supports, reconciliation and traversal-specific courses. Constraints, ragdolls, and physics debug rendering have no new implementation in this package.

## Renderer and memory

`NOVACORE_BUILD_VMA_PROBE=ON` adds a hardware CTest to the engine test build. Rendering and performance QA own use of this evidence. The test requires Vulkan 1.1 and the VMA 3.4.0 CMake package. Use the existing vcpkg manifest's `vulkan-memory-allocator` or set `VulkanMemoryAllocator_DIR` to that package's config directory. The pinned upstream v3.4.0 revision is `3aa921224c154a0d2c43912bc88e1c42ce1f7607`, MIT. The tested vcpkg header SHA-256 is `8487b7995ad3b263eb73bc5b9a77d71aa69b6bef5d58a715c02d2663afd81f1a`.

```sh
cmake -S . -B build/vma-probe -DNOVACORE_ENABLE_SDL3=OFF -DNOVACORE_ENABLE_VULKAN=OFF -DNOVACORE_BUILD_VMA_PROBE=ON -DVulkanMemoryAllocator_DIR=/path/to/share/VulkanMemoryAllocator
cmake --build build/vma-probe --config Release --target novacore_vma_allocation_tests
ctest --test-dir build/vma-probe -C Release -R novacore_vma_allocation_tests --no-tests=error -V
```

A surface-free MSVC 19.44 Release run on the NVIDIA GeForce RTX 3070 Ti allocated and flushed a mapped 65,536-byte buffer from a 1 MiB pool. It allocated and bound a 128 × 128 RGBA8 image using another 65,536 bytes. VMA's live allocation counts and bytes matched the per-heap totals and returned to zero on release. The device reported `VK_EXT_memory_budget` heap budgets of 7,601,127,424, 16,309,391,360 and 206,331,904 bytes during this run. On devices without that extension the log identifies VMA estimates. A missing hardware device fails this explicitly selected test.

The shipping renderer still owns its existing Vulkan allocations. Before replacing its first upload allocator, the renderer owner should route a frame-slot staging buffer through the tested pool, verify fence-backed deferred release, exercise swapchain recreation and measure matching Nemisis frames. This probe records no frame timings, GPU command submission, fault-injection coverage or performance improvement.
