# Rendering candidate report

The comparison uses the Nysa spectrometer from Nemisis `8b9424f46c6aaca748d391e801f8b934c555b1d7`. The external source revisions, component licenses and workspace paths are in the [technology lock](../DEPENDENCY_LOCK.json). Reference checkouts contain selected component directories. Use `git sparse-checkout add <directory>` to inspect another part of the same revision.

## Wicked Engine candidates

| Candidate | Upstream evidence in WickedEngine/ | NovaCore integration and acceptance |
|---|---|---|
| Forward+ lighting | shaders/lightCullingCS.hlsl | First profile the CPU-visible light count in a dense Nysa view. Build view-space tile lists in one compute dispatch; compare pixels, GPU timestamps and worst tile occupancy against the current per-object light path. |
| Material/PBR, IBL and decals | wiRenderer.cpp and shaders | Translate only surface parameters supported by the native world material. Preview the same roughness sweep and normal map under fixed lighting. A decal path needs explicit ordering and depth bias. |
| SSR and AO | shaders/ssr_depthHierarchyCS.hlsl, ssr_raytraceCS.hlsl, ssr_resolveCS.hlsl, ssr_temporalCS.hlsl | Share a depth pyramid only after its layout and lifetime are explicit. Validate reflections on screen edges and invalidate history on teleports. AO can be evaluated independently with the CACAO stages below. |
| Fog and volumetric light | shaders/fogHF.hlsli and volumetricLight_DirectionalPS.hlsl | Trial a bounded directional volume against the authored fog profile. Record a matched camera, silhouette contrast and incremental GPU time at 1080p. |
| Lightmaps and surfel GI | shaders/surfel_binningCS.hlsl, surfel_raytraceCS.hlsl, surfel_integrateCS.hlsl | Evaluate baked lighting for static geometry first. Dynamic GI needs scene acceleration data, memory estimates and a temporal validity contract. |
| GPU particles | wiEmittedParticle.cpp and shaders/emittedparticle_simulateCS.hlsl | Prototype cosmetic particles with an explicit capacity and a fixed CPU fallback. Multiplayer simulation remains independent. |
| GPU visibility, geometry streaming | shaders/visibility_analyzeCS.hlsl, visibility_resolveCS.hlsl, visibility_velocityCS.hlsl | Keep stable asset handles across upload and eviction. First measure a native culling route, then try one indirect batch with frustum tests, group-level bounds and deferred destruction. |
| Pass and shader organization | wiRenderer.cpp, shader interop headers | Port concepts per pass. Wicked's bindless indices, HLSL resource layout and queue assumptions require explicit mappings to NovaCore pipelines. Track lifetime and synchronization per resource. |

Wicked's MIT notice covers the engine source; its third-party inventory applies to bundled shader, codec and utility code. No Wicked assets or shaders are distributed here.

## Filament asset preview

The upstream Windows SDK from release v1.81.0 has SHA-256 `c0181617a3056501fe9c987d1de99c9f112a5b27db3f8a155821eb613b25010e`. Verify the archive before extracting its viewer, assets and license. Use the same-revision upstream source for inspecting gltfio, the Vulkan driver and material compiler.

```text
gltf_viewer --api vulkan --headless --ibl <sdk>/bin/assets/ibl/lightroom_14b --window-size 1280x720 --screenshot <output>.tif <game>/assets/generated/studio/env_nysa_spectrometer_01.glb
```

The verified viewer loaded the original GLB and produced an 840 × 720 image of the instrument. The viewer omits the sidebar from the requested window size. The private-desktop audit recorded exit 0 and zero foreground violations. The log identified the native NVIDIA RTX 3070 Ti, Vulkan 1.4 and driver 616.92. A separate unconstrained run selected Mesa Dozen on the same board. Record the ICD with every comparison.

Filament handles material compilation, glTF loading, image-based lighting and renderer lifetimes inside its own Engine. A preview process can share the asset file with Studio today. Embedding it would require ownership of a second device or an interop contract for imported images, synchronization and reset. The preview proves asset compatibility. A quality ranking and FPS delta require identical cameras, materials, lighting, exposure, resolution and warmed frame series from both engines.

## FidelityFX

The [shader cook](cook_cacao.py) compiles five native-resolution Q2 compute stages from the pinned CACAO checkout. Run it with Python, DXC and spirv-val on PATH. It preserves the upstream descriptor shifts and validates each binary against Vulkan 1.1. On the Windows SDK the depth/mips, normals, generation, blur and apply binaries measured 8,544, 12,600, 16,028, 29,908 and 6,560 bytes. An optional runtime pass still needs resolved depth, constants, storage image formats, barriers and image-based evidence. Material set 1 is already occupied by the native renderer; isolate AO descriptors in its own pipeline layout.

The pinned current SDK identifies itself as AMD FSR SDK 2.4.0. Its top-level redistribution terms distinguish binary redistribution from explicitly enumerated source exceptions. Audit the selected kit and file list before copying code. Legacy FSR2 exposes a Vulkan implementation. Its temporal pass expects consistent render/display dimensions, depth conventions, exposure, motion-vector scale, jitter and history reset. Preserve the native-resolution competitive preset until a moving-camera and HUD-exclusion test meets budget. The legacy AO and upscaler sources remain research inputs; no second SDK is linked.

## NRD and NVRHI

NRD requires suitable noisy lighting, normal/roughness, view depth, motion and consecutive-frame state. NovaCore lacks an accepted ray-traced input workload. The pinned checkout and NVIDIA RTX SDK license are retained for research. NVRHI exposes resource, binding layout, pipeline and command-list abstractions. Replaying a single deferred-release case would test its value without altering the public engine renderer. Neither reference is linked.
