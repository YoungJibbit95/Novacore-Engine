# VMA-backed mesh upload staging

`NOVACORE_ENABLE_VMA_STAGING=ON` selects Vulkan Memory Allocator 3.4.0 for the bounded, persistent CPU staging buffer used by `VulkanBufferUploader`. This is a private renderer feature. Nemisis mesh upload code keeps using NovaCore's existing API. The feature defaults off and requires the native SDL3/Vulkan backend and the exact VMA CMake package. Upstream commit `3aa921224c154a0d2c43912bc88e1c42ce1f7607` is MIT licensed; the install step includes the notice.

On the first cache allocation the uploader creates its VMA allocator for the borrowed instance/device. It checks Vulkan's required allocation bytes against the original cache cap before allocating. A dedicated host-visible, coherent VMA allocation keeps the physical backing within that cap and provides persistent mapping. Cache growth drops the previous allocation after the synchronous upload fence. Device loss propagates through the existing transfer error handling. Cache misses and oversized uploads use the existing transient staging path; destinations keep their own allocation and retirement contracts. The uploader's `destroy` retires the transfer command/fence, releases the cache, then releases the allocator before the Vulkan device is destroyed.

```sh
cmake -S . -B build/vma-staging -DNOVACORE_ENABLE_SDL3=ON -DNOVACORE_ENABLE_VULKAN=ON -DNOVACORE_ENABLE_VMA_STAGING=ON -DVulkanMemoryAllocator_DIR=/path/to/share/VulkanMemoryAllocator
cmake --build build/vma-staging --config Release --target novacore_studio_upload_probe
```

Run the resulting probe on a Vulkan-capable device. On the shared Windows workstation use the private desktop runner in the sibling Nemisis checkout. The probe verifies destination bytes by copying them back from the GPU. It checks 24 synchronous transfers with cache reuse, byte-budget rejection before submission, replacement of a 64 KiB cache by a 128 KiB cache, an oversized transient upload and release. A VMA build fails the probe if it only used the transient raw fallback. The test's printed timings describe the transfer fixture; it does not measure Nemisis frame times.
