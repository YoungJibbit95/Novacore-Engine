# RND15 · Opaque world detail · December 15, 2026

Scope is a measured increment of [RND-03 to RND-05](../development/nexus/engine/tasks/RND.md).
The overall roadmap tasks remain open.

## Rendering

- Static props with authored index tiers use both projected bounding-box spans. A conservative extent handles off-axis and non-uniform transforms. Nominal actor height and the separate light-volume caster policy stay radial. No new mesh storage or draw suppression. The consumer has cooked tiers for 44 of 389 Aurelia mesh instances.
- Geometric normal derivatives contribute to the specular footprint. Shadow bias follows the surface before normal mapping. Rough sky reflections use a dominant direction and bounded multiple-scattering compensation. The existing hemisphere slope replaces a redundant diffuse environment fetch. FXAA limits texture contrast recovery to the sampled range and filters isolated high-contrast impulses before the HUD.
- Set RenderFrameInfo::gtaoStrength in [0,1] to enable short-range contact shading. Default zero. Inspection and menu frames bypass it. Vulkan uses the existing D32 image if sampleable and an SDR color format with blending. The source stores world depth. A color-only pass reads it before the viewmodel clears depth. Global depth barriers surround the pass. It restores the color and depth attachments for projected effects, particles, the viewmodel and existing postprocessing. Failures leave ordinary lighting active until the next swapchain. Check gtaoActive on the recorded frame.
- The [GTAO integral](https://www.activision.com/cdn/research/Practical_Real_Time_Strategies_for_Accurate_Indirect_Occlusion_NEW%20VERSION_COLOR.pdf) uses three fixed slices and up to 23 depth reads per pixel. The full-resolution SDR approximation attenuates the already lit opaque scene including direct light, emission and fog. There is no separate indirect buffer, depth pyramid, history, denoiser or SSR. Out-of-view geometry cannot contribute. Next evaluate indirect-only shading and bilateral half-resolution reconstruction with the same route. Monitor thin foliage, transitions without LOD hysteresis and silhouette leakage.

## Evidence

25 MSVC CPU tests passed. The native MSVC lifecycle fixture passed with
NOVACORE_TEST_REQUIRE_GTAO=1, including repeated device create, toggle,
move and destroy with FXAA and bloom. In Nemisis, Vulkan synchronization
validation reported no errors at 1280×720 and three in-place resizes to
1064×681, 1350×761 and 968×605. The market showed better separation under
the fountain and awnings. Fine foliage still breaks into specks. All 35
Release SPIR-V files passed spirv-val.

The paired test used the local Nemisis f69cefad7b57e9f60d7c8a7f0eceab192fdeff38
workspace with local Nysa and catalog edits retained. The candidate includes
Aurelia lighting and the camera response. NovaCore started at 3ca3e9c.
Concurrent terrain and Studio integrations through bfaeb1f did not change the
renderer. Timings are for the exact executables and content below, not CI
builds or the older published Nemisis pin.

Windows, Ryzen 9 5950X, RTX 3070 Ti, driver 621.47, MinGW Release, Vulkan
mailbox, 1920×1080 at native scale. 2048 sun map, contact shadows, sky
reflections, particles, fog, 16× anisotropy, FXAA, bloom, 1536 MiB image
budget. The private test advances the render camera along a 493.66 m
market–park–arcade path with first-person body and arms enabled. Simulation
stays at the start. Each run has 720 warmup and 11,009 timed frames. GPU
pass sums are joined by completed submission ID. Four drain frames excluded.
No capture during timing. Reruns after observing concurrent load in the
exploratory pass, which reached 9.94 ms P99. No competitive match guarantee.

| Run order | Wall median / P95 / P99 ms | GPU sum median / P95 / P99 ms | Within 165 / 300 FPS budgets |
|---|---|---|---|
| Baseline 1 | 2.143 / 3.729 / 4.364 | 1.407 / 2.834 / 2.971 | 99.75% / 82.94% |
| Candidate 1 | 2.236 / 3.744 / 4.047 | 1.525 / 2.970 / 3.124 | 99.99% / 83.22% |
| Same candidate, AO off | 2.251 / 3.680 / 5.090 | 1.131 / 2.739 / 2.909 | 99.51% / 89.92% |
| Candidate 2 | 2.373 / 3.841 / 4.576 | 1.486 / 2.953 / 3.110 | 99.75% / 82.00% |
| Baseline 2 | 2.253 / 3.669 / 4.017 | 1.385 / 2.826 / 2.972 | 99.94% / 83.41% |

The world GPU interval includes GTAO. Its median moved from 0.625 ms with
AO off to 0.906–0.914 ms with AO on. This comparison includes the depth
store and pass transitions. Peak submitted mesh indices increased from
21,092,049 to 21,214,956. Peak textured draws stayed at 898, shadow draws
rose from 656 to 701 under the new key direction. Resident material images
peaked at 1,006,927,872 bytes, with zero rejections and fallback frames.
The worst candidate interval reached 18.64 ms.

| Local identity | SHA-256 |
|---|---|
| Baseline probe | f3e4228a77cfd05f29b17fe42a4260c6b767846bc20b57e8d4f3d7bd0795d35b |
| Candidate probe | b04e7f9eb9d956de62e322a6daf710a90a2d473fdd4631a09ebb81057db63840 |
| Candidate engine archive | 8ff27399006bc4c6086aebb2644c47fa04e75fc7ae7d7100b968574ad2e8874e |
| GTAO SPIR-V | 7e97b5a5d94307fb063ce5fca5f83874f6ce86d727fd20585c48f3e936f0e4db |
| Map | ef369c1e44566134c597fff2edc1dc1bd73d935de735be9fe4fe942903c4821f |
| Catalog | a3600e038e2f92bdefb564f2a1c818597077f6e3ad389fd0e54fc05f46f6c8dc |
| Camera route | 84da6744d5660ceb7699021668a8239c805fe0af3f04e0d7a64abb00265145da |
