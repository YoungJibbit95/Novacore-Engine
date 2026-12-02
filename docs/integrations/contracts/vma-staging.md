# VMA-backed mesh upload staging

`NOVACORE_ENABLE_VMA_STAGING=ON` selects Vulkan Memory Allocator 3.4.0 for the bounded, persistent CPU staging buffer used by `VulkanBufferUploader`. This is a private renderer feature. Nemisis mesh upload code keeps using NovaCore's existing API. The feature defaults off and requires the native SDL3/Vulkan backend and the exact VMA CMake package. Upstream commit `3aa921224c154a0d2c43912bc88e1c42ce1f7607` is MIT licensed; the install step includes the notice.

On the first cache allocation the uploader creates its VMA allocator for the borrowed instance/device. It checks Vulkan's required allocation bytes against the original cache cap before allocating. A dedicated host-visible, coherent VMA allocation keeps the physical backing within that cap and provides persistent mapping. Cache growth drops the previous allocation after the synchronous upload fence. Device loss propagates through the existing transfer error handling. Cache misses and oversized uploads use the existing transient staging path; destinations keep their own allocation and retirement contracts. The uploader's `destroy` retires the transfer command/fence, releases the cache, then releases the allocator before the Vulkan device is destroyed.

```sh
cmake -S . -B build/vma-staging -DNOVACORE_ENABLE_SDL3=ON -DNOVACORE_ENABLE_VULKAN=ON -DNOVACORE_ENABLE_VMA_STAGING=ON -DVulkanMemoryAllocator_DIR=/path/to/share/VulkanMemoryAllocator
cmake --build build/vma-staging --config Release --target novacore_studio_upload_probe
```

Run the resulting probe on a Vulkan-capable device. On the shared Windows workstation use the private desktop runner in the sibling Nemisis checkout. The probe verifies destination bytes by copying them back from the GPU. It checks 24 synchronous transfers with cache reuse, byte-budget rejection before submission, replacement of a 64 KiB cache by a 128 KiB cache, an oversized transient upload and release. A VMA build fails the probe if it only used the transient raw fallback. The test's printed timings describe the transfer fixture; it does not measure Nemisis frame times.

## Physical validation

MSVC 19.44 Release, NVIDIA GeForce RTX 3070 Ti and Vulkan SDK 1.4.350.0. Two private-desktop runs passed. The second run independently observed the loaded SDL3 3.4.10 module with SHA-256 `acc5fc03ddde802a970df06579a5422d40f09527c50568933275da050140bf47`. SDL's Vulkan backend was enabled. The installed vcpkg SDL3 on this host had Vulkan disabled and stopped at window creation on the initial attempt.

The tested probe's SHA-256 was `fadf1d5a53c5361bfc07633277035b6f2a14b5e5ddc9075a54bac5b70e1a39dc`. Twenty-four 65,536-byte destination uploads passed byte comparison, with 24 uncached staging allocations (1,572,864 cumulative allocation bytes) and one VMA-backed reusable cache allocation (65,536 bytes). Both took 24 submits and 24 completed fence waits with zero idle fallbacks. Cache growth obtained a second VMA allocation and verified its GPU contents, then the oversized transient path passed readback while retained bytes stayed below the 4 MiB cap. Final cached bytes were zero.

On the repeated run, per-upload p50/p95 times were 0.6561/1.2584 ms uncached and 0.3579/0.6381 ms cached. This comparison varies caching and allocation behavior together, so it cannot isolate an allocator-only speed change. A configuration with staging enabled and both graphics backends disabled failed with the expected diagnostic. Reconfiguration with staging disabled succeeded.

Driver fault injection, rendered-frame comparison, other GPU vendors and Linux remain open for adoption.
