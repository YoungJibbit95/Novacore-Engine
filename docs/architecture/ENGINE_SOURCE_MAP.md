# NovaCore engine source map

Implementation lives under [`engine/src`](../../engine/src). The public SDK stays under
[`engine/include/novacore`](../../engine/include/novacore). Add a translation unit to its
subsystem source list and run `python tools/check_engine_source_layout.py --update`.
CI checks this map and the source registrations.

[Modular architecture](MODULAR_ARCHITECTURE.md) · [Engine plan](../development/nexus/engine/README.md)

## animation

Put clip sampling in `playback`, pose scheduling in `runtime`, joint data in `skeleton` and rig profiles in `rig`. Register the optional Ozz backend through `cmake/OzzAnimation.cmake`.

- [`animation/math/`](../../engine/src/animation/math) · [AnimationTypes.cpp](../../engine/src/animation/math/AnimationTypes.cpp)
- [`animation/ozz/`](../../engine/src/animation/ozz) · [CompressedAnimation.cpp](../../engine/src/animation/ozz/CompressedAnimation.cpp), [InverseKinematics.cpp](../../engine/src/animation/ozz/InverseKinematics.cpp), [OzzPoseEvaluator.cpp](../../engine/src/animation/ozz/OzzPoseEvaluator.cpp), [PosePacking.hpp](../../engine/src/animation/ozz/PosePacking.hpp)
- [`animation/playback/`](../../engine/src/animation/playback) · [AnimationClip.cpp](../../engine/src/animation/playback/AnimationClip.cpp)
- [`animation/rig/`](../../engine/src/animation/rig) · [GripProfile.cpp](../../engine/src/animation/rig/GripProfile.cpp)
- [`animation/runtime/`](../../engine/src/animation/runtime) · [AnimationRuntime.cpp](../../engine/src/animation/runtime/AnimationRuntime.cpp)
- [`animation/skeleton/`](../../engine/src/animation/skeleton) · [Skeleton.cpp](../../engine/src/animation/skeleton/Skeleton.cpp)

## assets

Use `catalog` for asset identity and manifests, `streaming` for load scheduling and `import` for decoding. Preserve the separation between CPU assets and Vulkan uploads.

- [`assets/catalog/`](../../engine/src/assets/catalog) · [AssetManifest.cpp](../../engine/src/assets/catalog/AssetManifest.cpp), [AssetRegistry.cpp](../../engine/src/assets/catalog/AssetRegistry.cpp), [AssetTypes.cpp](../../engine/src/assets/catalog/AssetTypes.cpp), [ProjectAssetPath.hpp](../../engine/src/assets/catalog/ProjectAssetPath.hpp)
- [`assets/import/gltf/`](../../engine/src/assets/import/gltf) · [GltfAccessors.cpp](../../engine/src/assets/import/gltf/GltfAccessors.cpp), [GltfAccessors.hpp](../../engine/src/assets/import/gltf/GltfAccessors.hpp), [GltfAnimationBridge.cpp](../../engine/src/assets/import/gltf/GltfAnimationBridge.cpp), [GltfDocument.cpp](../../engine/src/assets/import/gltf/GltfDocument.cpp), [GltfMetadata.cpp](../../engine/src/assets/import/gltf/GltfMetadata.cpp), [GltfReadUtils.hpp](../../engine/src/assets/import/gltf/GltfReadUtils.hpp), [GltfSource.cpp](../../engine/src/assets/import/gltf/GltfSource.cpp), [GltfSource.hpp](../../engine/src/assets/import/gltf/GltfSource.hpp)
- [`assets/import/image/`](../../engine/src/assets/import/image) · [ImageDecoder.cpp](../../engine/src/assets/import/image/ImageDecoder.cpp), [ImageDecoder.hpp](../../engine/src/assets/import/image/ImageDecoder.hpp)
- [`assets/streaming/`](../../engine/src/assets/streaming) · [AssetStreamer.cpp](../../engine/src/assets/streaming/AssetStreamer.cpp)
- [`assets/world/`](../../engine/src/assets/world) · [StaticWorldMesh.cpp](../../engine/src/assets/world/StaticWorldMesh.cpp), [WorldSurface.cpp](../../engine/src/assets/world/WorldSurface.cpp)

## core

Put lifecycle and fixed-step orchestration in `runtime`, configuration documents in `config` and logging in `diagnostics`.

- [`core/config/`](../../engine/src/core/config) · [Config.cpp](../../engine/src/core/config/Config.cpp), [ConfigDocument.cpp](../../engine/src/core/config/ConfigDocument.cpp), [ConfigRegistry.cpp](../../engine/src/core/config/ConfigRegistry.cpp)
- [`core/diagnostics/`](../../engine/src/core/diagnostics) · [Log.cpp](../../engine/src/core/diagnostics/Log.cpp)
- [`core/runtime/`](../../engine/src/core/runtime) · [Application.cpp](../../engine/src/core/runtime/Application.cpp), [FixedStep.cpp](../../engine/src/core/runtime/FixedStep.cpp)

## ecs

Add scene-independent identity and entity lifetime code in `world`. Keep game-specific components and systems in their consumer.

- [`ecs/world/`](../../engine/src/ecs/world) · [World.cpp](../../engine/src/ecs/world/World.cpp)

## io

Use `filesystem` for one-shot file operations and `watch` for remembered snapshots and change polling.

- [`io/filesystem/`](../../engine/src/io/filesystem) · [FileSystem.cpp](../../engine/src/io/filesystem/FileSystem.cpp)
- [`io/watch/`](../../engine/src/io/watch) · [FileChangeTracker.cpp](../../engine/src/io/watch/FileChangeTracker.cpp)

## net

Put framing and bit encodings in `protocol`, snapshot state in `replication`, peer coordination in `session` and datagram I/O in `transport`.

- [`net/protocol/`](../../engine/src/net/protocol) · [BitStream.cpp](../../engine/src/net/protocol/BitStream.cpp), [Protocol.cpp](../../engine/src/net/protocol/Protocol.cpp)
- [`net/replication/`](../../engine/src/net/replication) · [SnapshotReplication.cpp](../../engine/src/net/replication/SnapshotReplication.cpp)
- [`net/session/`](../../engine/src/net/session) · [Client.cpp](../../engine/src/net/session/Client.cpp), [Server.cpp](../../engine/src/net/session/Server.cpp)
- [`net/transport/`](../../engine/src/net/transport) · [LocalDatagram.cpp](../../engine/src/net/transport/LocalDatagram.cpp), [Loopback.cpp](../../engine/src/net/transport/Loopback.cpp)

## physics

Add character sweeps and contacts in `character`, rigid-body backend details in `rigidbody`, authored geometry conversion in `authoring` and stepping in `simulation`. Keep replay fixtures in `replay`.

- [`physics/authoring/`](../../engine/src/physics/authoring) · [AuthoredCollision.cpp](../../engine/src/physics/authoring/AuthoredCollision.cpp)
- [`physics/character/`](../../engine/src/physics/character) · [BoxYawFrame.hpp](../../engine/src/physics/character/BoxYawFrame.hpp), [CharacterContacts.cpp](../../engine/src/physics/character/CharacterContacts.cpp), [CharacterContacts.hpp](../../engine/src/physics/character/CharacterContacts.hpp), [CharacterController.cpp](../../engine/src/physics/character/CharacterController.cpp), [CharacterGeometry.hpp](../../engine/src/physics/character/CharacterGeometry.hpp), [CharacterProbes.cpp](../../engine/src/physics/character/CharacterProbes.cpp), [CharacterSweepFootprint.cpp](../../engine/src/physics/character/CharacterSweepFootprint.cpp), [CharacterSweepFootprint.hpp](../../engine/src/physics/character/CharacterSweepFootprint.hpp), [CharacterSweepHits.cpp](../../engine/src/physics/character/CharacterSweepHits.cpp), [CharacterSweepHits.hpp](../../engine/src/physics/character/CharacterSweepHits.hpp), [CharacterSweeps.cpp](../../engine/src/physics/character/CharacterSweeps.cpp)
- [`physics/replay/`](../../engine/src/physics/replay) · [CharacterMotorReplay.cpp](../../engine/src/physics/replay/CharacterMotorReplay.cpp), [SandboxMovementScript.cpp](../../engine/src/physics/replay/SandboxMovementScript.cpp)
- [`physics/rigidbody/`](../../engine/src/physics/rigidbody) · [RigidBodyWorld.cpp](../../engine/src/physics/rigidbody/RigidBodyWorld.cpp)
- [`physics/simulation/`](../../engine/src/physics/simulation) · [PhysicsSystem.cpp](../../engine/src/physics/simulation/PhysicsSystem.cpp)

## platform

Keep the window and its backend integration in `window`. Put device input in `input` and output-device handling in `audio`.

- [`platform/audio/`](../../engine/src/platform/audio) · [AudioOutput.cpp](../../engine/src/platform/audio/AudioOutput.cpp)
- [`platform/input/`](../../engine/src/platform/input) · [Input.cpp](../../engine/src/platform/input/Input.cpp), [InputAction.cpp](../../engine/src/platform/input/InputAction.cpp)
- [`platform/window/`](../../engine/src/platform/window) · [Window.cpp](../../engine/src/platform/window/Window.cpp)

## render

Compose frames through `Renderer.cpp` and `vulkan/backend`. Give a postprocess effect a named folder under `postprocessing` and register its source there. GPU resource lifetime belongs to `vulkan/resources` or the subsystem that owns the resource. The optional VMA staging source is registered through `cmake/VmaStaging.cmake`.

- [`render/`](../../engine/src/render) · [Renderer.cpp](../../engine/src/render/Renderer.cpp)
- [`render/camera/`](../../engine/src/render/camera) · [CameraMath.hpp](../../engine/src/render/camera/CameraMath.hpp), [RenderMath.hpp](../../engine/src/render/camera/RenderMath.hpp)
- [`render/effects/`](../../engine/src/render/effects) · [AtmosphericParticles.cpp](../../engine/src/render/effects/AtmosphericParticles.cpp), [AtmosphericParticles.hpp](../../engine/src/render/effects/AtmosphericParticles.hpp)
- [`render/environment/`](../../engine/src/render/environment) · [DaylightOptics.hpp](../../engine/src/render/environment/DaylightOptics.hpp), [DaylightWeather.cpp](../../engine/src/render/environment/DaylightWeather.cpp), [SkyEnvironment.cpp](../../engine/src/render/environment/SkyEnvironment.cpp), [SkyEnvironment.hpp](../../engine/src/render/environment/SkyEnvironment.hpp)
- [`render/geometry/`](../../engine/src/render/geometry) · [Mesh.cpp](../../engine/src/render/geometry/Mesh.cpp), [MeshBounds.hpp](../../engine/src/render/geometry/MeshBounds.hpp)
- [`render/lighting/`](../../engine/src/render/lighting) · [DirectionalShadowMath.hpp](../../engine/src/render/lighting/DirectionalShadowMath.hpp), [HemisphereAmbient.hpp](../../engine/src/render/lighting/HemisphereAmbient.hpp), [MeshLighting.hpp](../../engine/src/render/lighting/MeshLighting.hpp)
- [`render/materials/`](../../engine/src/render/materials) · [MaterialBaseMip.hpp](../../engine/src/render/materials/MaterialBaseMip.hpp), [MaterialScalarPacking.hpp](../../engine/src/render/materials/MaterialScalarPacking.hpp), [MaterialTextureMath.hpp](../../engine/src/render/materials/MaterialTextureMath.hpp)
- [`render/postprocessing/`](../../engine/src/render/postprocessing) · [PostProcessPass.cpp](../../engine/src/render/postprocessing/PostProcessPass.cpp), [PostProcessPass.hpp](../../engine/src/render/postprocessing/PostProcessPass.hpp), [PostProcessPlan.hpp](../../engine/src/render/postprocessing/PostProcessPlan.hpp)
- [`render/postprocessing/gtao/`](../../engine/src/render/postprocessing/gtao) · [GtaoPass.cpp](../../engine/src/render/postprocessing/gtao/GtaoPass.cpp), [GtaoPass.hpp](../../engine/src/render/postprocessing/gtao/GtaoPass.hpp)
- [`render/postprocessing/history/`](../../engine/src/render/postprocessing/history) · [PoseHistory.hpp](../../engine/src/render/postprocessing/history/PoseHistory.hpp), [PoseHistory.inl](../../engine/src/render/postprocessing/history/PoseHistory.inl), [WorldHistory.hpp](../../engine/src/render/postprocessing/history/WorldHistory.hpp), [WorldHistoryPass.cpp](../../engine/src/render/postprocessing/history/WorldHistoryPass.cpp), [WorldHistoryPass.hpp](../../engine/src/render/postprocessing/history/WorldHistoryPass.hpp)
- [`render/postprocessing/resolve/`](../../engine/src/render/postprocessing/resolve) · [AdaptiveHdrPass.cpp](../../engine/src/render/postprocessing/resolve/AdaptiveHdrPass.cpp), [AdaptiveHdrPass.hpp](../../engine/src/render/postprocessing/resolve/AdaptiveHdrPass.hpp), [AdaptiveHdrPlan.hpp](../../engine/src/render/postprocessing/resolve/AdaptiveHdrPlan.hpp), [HdrResolvePass.cpp](../../engine/src/render/postprocessing/resolve/HdrResolvePass.cpp), [HdrResolvePass.hpp](../../engine/src/render/postprocessing/resolve/HdrResolvePass.hpp), [HdrResolvePlan.hpp](../../engine/src/render/postprocessing/resolve/HdrResolvePlan.hpp)
- [`render/postprocessing/scene_color/`](../../engine/src/render/postprocessing/scene_color) · [SceneColorCopy.cpp](../../engine/src/render/postprocessing/scene_color/SceneColorCopy.cpp), [SceneColorCopy.hpp](../../engine/src/render/postprocessing/scene_color/SceneColorCopy.hpp)
- [`render/ui/`](../../engine/src/render/ui) · [UiDrawData.cpp](../../engine/src/render/ui/UiDrawData.cpp), [UiScissor.hpp](../../engine/src/render/ui/UiScissor.hpp)
- [`render/visibility/`](../../engine/src/render/visibility) · [CameraCulling.hpp](../../engine/src/render/visibility/CameraCulling.hpp), [GeometryLod.hpp](../../engine/src/render/visibility/GeometryLod.hpp), [ShadowReceiverFootprint.hpp](../../engine/src/render/visibility/ShadowReceiverFootprint.hpp), [ShadowReceiverVolume.hpp](../../engine/src/render/visibility/ShadowReceiverVolume.hpp), [SpatialIndexRanges.hpp](../../engine/src/render/visibility/SpatialIndexRanges.hpp)
- [`render/vulkan/`](../../engine/src/render/vulkan) · [VulkanObjectHandle.hpp](../../engine/src/render/vulkan/VulkanObjectHandle.hpp), [VulkanShaderInterfaces.hpp](../../engine/src/render/vulkan/VulkanShaderInterfaces.hpp)
- [`render/vulkan/backend/`](../../engine/src/render/vulkan/backend) · [VulkanBackend.cpp](../../engine/src/render/vulkan/backend/VulkanBackend.cpp), [VulkanBackend.hpp](../../engine/src/render/vulkan/backend/VulkanBackend.hpp)
- [`render/vulkan/device/`](../../engine/src/render/vulkan/device) · [VulkanDeviceCapabilities.cpp](../../engine/src/render/vulkan/device/VulkanDeviceCapabilities.cpp), [VulkanDeviceCapabilities.hpp](../../engine/src/render/vulkan/device/VulkanDeviceCapabilities.hpp), [VulkanDeviceContext.cpp](../../engine/src/render/vulkan/device/VulkanDeviceContext.cpp), [VulkanDeviceContext.hpp](../../engine/src/render/vulkan/device/VulkanDeviceContext.hpp), [VulkanDeviceCreation.hpp](../../engine/src/render/vulkan/device/VulkanDeviceCreation.hpp), [VulkanEnumeration.hpp](../../engine/src/render/vulkan/device/VulkanEnumeration.hpp), [VulkanRuntime.cpp](../../engine/src/render/vulkan/device/VulkanRuntime.cpp)
- [`render/vulkan/diagnostics/`](../../engine/src/render/vulkan/diagnostics) · [HistoryProfile.hpp](../../engine/src/render/vulkan/diagnostics/HistoryProfile.hpp), [VulkanDiagnostics.cpp](../../engine/src/render/vulkan/diagnostics/VulkanDiagnostics.cpp), [VulkanDiagnostics.hpp](../../engine/src/render/vulkan/diagnostics/VulkanDiagnostics.hpp), [VulkanFrameCapture.hpp](../../engine/src/render/vulkan/diagnostics/VulkanFrameCapture.hpp), [VulkanGpuTimers.hpp](../../engine/src/render/vulkan/diagnostics/VulkanGpuTimers.hpp)
- [`render/vulkan/materials/`](../../engine/src/render/vulkan/materials) · [LocalIrradianceStorage.hpp](../../engine/src/render/vulkan/materials/LocalIrradianceStorage.hpp), [MaterialBlockCompression.cpp](../../engine/src/render/vulkan/materials/MaterialBlockCompression.cpp), [MaterialBlockCompression.hpp](../../engine/src/render/vulkan/materials/MaterialBlockCompression.hpp), [MaterialFrame.cpp](../../engine/src/render/vulkan/materials/MaterialFrame.cpp), [MaterialFrame.hpp](../../engine/src/render/vulkan/materials/MaterialFrame.hpp), [MaterialImageCache.hpp](../../engine/src/render/vulkan/materials/MaterialImageCache.hpp), [MaterialImageUploader.cpp](../../engine/src/render/vulkan/materials/MaterialImageUploader.cpp), [MaterialImageUploader.hpp](../../engine/src/render/vulkan/materials/MaterialImageUploader.hpp), [MaterialStreaming.hpp](../../engine/src/render/vulkan/materials/MaterialStreaming.hpp), [MaterialTextureResources.hpp](../../engine/src/render/vulkan/materials/MaterialTextureResources.hpp), [MeshMaterialPreparation.hpp](../../engine/src/render/vulkan/materials/MeshMaterialPreparation.hpp), [VulkanLocalIrradiance.hpp](../../engine/src/render/vulkan/materials/VulkanLocalIrradiance.hpp), [VulkanMaterialTextures.cpp](../../engine/src/render/vulkan/materials/VulkanMaterialTextures.cpp), [VulkanMaterialTextures.hpp](../../engine/src/render/vulkan/materials/VulkanMaterialTextures.hpp)
- [`render/vulkan/materials/streaming/`](../../engine/src/render/vulkan/materials/streaming) · [MaterialUploadQueue.hpp](../../engine/src/render/vulkan/materials/streaming/MaterialUploadQueue.hpp), [UploadWindow.hpp](../../engine/src/render/vulkan/materials/streaming/UploadWindow.hpp)
- [`render/vulkan/passes/`](../../engine/src/render/vulkan/passes) · [DebugOverlayPass.cpp](../../engine/src/render/vulkan/passes/DebugOverlayPass.cpp), [DebugOverlayPass.hpp](../../engine/src/render/vulkan/passes/DebugOverlayPass.hpp)
- [`render/vulkan/passes/compute/`](../../engine/src/render/vulkan/passes/compute) · [SkinningPass.cpp](../../engine/src/render/vulkan/passes/compute/SkinningPass.cpp), [SkinningPass.hpp](../../engine/src/render/vulkan/passes/compute/SkinningPass.hpp)
- [`render/vulkan/passes/effects/`](../../engine/src/render/vulkan/passes/effects) · [AtmosphericParticlePass.cpp](../../engine/src/render/vulkan/passes/effects/AtmosphericParticlePass.cpp), [AtmosphericParticlePass.hpp](../../engine/src/render/vulkan/passes/effects/AtmosphericParticlePass.hpp)
- [`render/vulkan/passes/environment/`](../../engine/src/render/vulkan/passes/environment) · [EnvironmentPass.cpp](../../engine/src/render/vulkan/passes/environment/EnvironmentPass.cpp), [EnvironmentPass.hpp](../../engine/src/render/vulkan/passes/environment/EnvironmentPass.hpp), [SkyParameters.hpp](../../engine/src/render/vulkan/passes/environment/SkyParameters.hpp)
- [`render/vulkan/passes/mesh/`](../../engine/src/render/vulkan/passes/mesh) · [GpuMeshDraws.cpp](../../engine/src/render/vulkan/passes/mesh/GpuMeshDraws.cpp), [GpuMeshDraws.hpp](../../engine/src/render/vulkan/passes/mesh/GpuMeshDraws.hpp), [MeshCullBatch.hpp](../../engine/src/render/vulkan/passes/mesh/MeshCullBatch.hpp), [MeshDrawConstants.hpp](../../engine/src/render/vulkan/passes/mesh/MeshDrawConstants.hpp), [MeshDrawMath.hpp](../../engine/src/render/vulkan/passes/mesh/MeshDrawMath.hpp), [MeshHiZ.cpp](../../engine/src/render/vulkan/passes/mesh/MeshHiZ.cpp), [MeshHiZ.hpp](../../engine/src/render/vulkan/passes/mesh/MeshHiZ.hpp), [MeshInstanceBatch.hpp](../../engine/src/render/vulkan/passes/mesh/MeshInstanceBatch.hpp), [MeshInstanceStream.cpp](../../engine/src/render/vulkan/passes/mesh/MeshInstanceStream.cpp), [MeshInstanceStream.hpp](../../engine/src/render/vulkan/passes/mesh/MeshInstanceStream.hpp), [MeshLodHistory.hpp](../../engine/src/render/vulkan/passes/mesh/MeshLodHistory.hpp), [MeshPass.cpp](../../engine/src/render/vulkan/passes/mesh/MeshPass.cpp), [MeshPass.hpp](../../engine/src/render/vulkan/passes/mesh/MeshPass.hpp), [MeshYawCache.hpp](../../engine/src/render/vulkan/passes/mesh/MeshYawCache.hpp), [StaticMeshBatch.hpp](../../engine/src/render/vulkan/passes/mesh/StaticMeshBatch.hpp), [VulkanMeshBindings.hpp](../../engine/src/render/vulkan/passes/mesh/VulkanMeshBindings.hpp)
- [`render/vulkan/passes/reflection/`](../../engine/src/render/vulkan/passes/reflection) · [PlanarReflectionPass.cpp](../../engine/src/render/vulkan/passes/reflection/PlanarReflectionPass.cpp), [PlanarReflectionPass.hpp](../../engine/src/render/vulkan/passes/reflection/PlanarReflectionPass.hpp), [PlanarView.hpp](../../engine/src/render/vulkan/passes/reflection/PlanarView.hpp)
- [`render/vulkan/passes/shadows/`](../../engine/src/render/vulkan/passes/shadows) · [DirectionalShadowPass.cpp](../../engine/src/render/vulkan/passes/shadows/DirectionalShadowPass.cpp), [DirectionalShadowPass.hpp](../../engine/src/render/vulkan/passes/shadows/DirectionalShadowPass.hpp), [ShadowCasterBindings.hpp](../../engine/src/render/vulkan/passes/shadows/ShadowCasterBindings.hpp), [ShadowCasterLod.hpp](../../engine/src/render/vulkan/passes/shadows/ShadowCasterLod.hpp), [VulkanDirectionalShadowMap.cpp](../../engine/src/render/vulkan/passes/shadows/VulkanDirectionalShadowMap.cpp), [VulkanDirectionalShadowMap.hpp](../../engine/src/render/vulkan/passes/shadows/VulkanDirectionalShadowMap.hpp)
- [`render/vulkan/passes/ui/`](../../engine/src/render/vulkan/passes/ui) · [VulkanUiRenderer.cpp](../../engine/src/render/vulkan/passes/ui/VulkanUiRenderer.cpp), [VulkanUiRenderer.hpp](../../engine/src/render/vulkan/passes/ui/VulkanUiRenderer.hpp)
- [`render/vulkan/passes/world/`](../../engine/src/render/vulkan/passes/world) · [GpuWorldBoxes.cpp](../../engine/src/render/vulkan/passes/world/GpuWorldBoxes.cpp), [GpuWorldBoxes.hpp](../../engine/src/render/vulkan/passes/world/GpuWorldBoxes.hpp), [WorldBoxBatch.hpp](../../engine/src/render/vulkan/passes/world/WorldBoxBatch.hpp), [WorldBoxPass.cpp](../../engine/src/render/vulkan/passes/world/WorldBoxPass.cpp), [WorldBoxPass.hpp](../../engine/src/render/vulkan/passes/world/WorldBoxPass.hpp)
- [`render/vulkan/pipelines/`](../../engine/src/render/vulkan/pipelines) · [FullscreenPipelines.cpp](../../engine/src/render/vulkan/pipelines/FullscreenPipelines.cpp), [MeshInstancePipelines.hpp](../../engine/src/render/vulkan/pipelines/MeshInstancePipelines.hpp), [MeshPipelines.cpp](../../engine/src/render/vulkan/pipelines/MeshPipelines.cpp), [ShaderModule.cpp](../../engine/src/render/vulkan/pipelines/ShaderModule.cpp), [ShaderModule.hpp](../../engine/src/render/vulkan/pipelines/ShaderModule.hpp), [ShadowPipelines.cpp](../../engine/src/render/vulkan/pipelines/ShadowPipelines.cpp), [SkinningPipeline.cpp](../../engine/src/render/vulkan/pipelines/SkinningPipeline.cpp), [SkinningPipeline.hpp](../../engine/src/render/vulkan/pipelines/SkinningPipeline.hpp), [UiPipelines.cpp](../../engine/src/render/vulkan/pipelines/UiPipelines.cpp), [VulkanPipelineBuilders.hpp](../../engine/src/render/vulkan/pipelines/VulkanPipelineBuilders.hpp), [WorldGeometryPipelines.cpp](../../engine/src/render/vulkan/pipelines/WorldGeometryPipelines.cpp)
- [`render/vulkan/presentation/`](../../engine/src/render/vulkan/presentation) · [PresentationPolicy.hpp](../../engine/src/render/vulkan/presentation/PresentationPolicy.hpp), [SwapchainPresentSemaphores.hpp](../../engine/src/render/vulkan/presentation/SwapchainPresentSemaphores.hpp), [VulkanPresentTiming.hpp](../../engine/src/render/vulkan/presentation/VulkanPresentTiming.hpp), [VulkanRenderTargets.cpp](../../engine/src/render/vulkan/presentation/VulkanRenderTargets.cpp), [VulkanRenderTargets.hpp](../../engine/src/render/vulkan/presentation/VulkanRenderTargets.hpp), [VulkanSwapchain.cpp](../../engine/src/render/vulkan/presentation/VulkanSwapchain.cpp), [VulkanSwapchain.hpp](../../engine/src/render/vulkan/presentation/VulkanSwapchain.hpp)
- [`render/vulkan/rayquery/`](../../engine/src/render/vulkan/rayquery) · [ContactCasters.hpp](../../engine/src/render/vulkan/rayquery/ContactCasters.hpp), [ContactGeometry.hpp](../../engine/src/render/vulkan/rayquery/ContactGeometry.hpp), [ContactScene.cpp](../../engine/src/render/vulkan/rayquery/ContactScene.cpp), [ContactScene.hpp](../../engine/src/render/vulkan/rayquery/ContactScene.hpp), [ContactStorage.hpp](../../engine/src/render/vulkan/rayquery/ContactStorage.hpp), [RayContactPass.cpp](../../engine/src/render/vulkan/rayquery/RayContactPass.cpp), [RayContactPass.hpp](../../engine/src/render/vulkan/rayquery/RayContactPass.hpp)
- [`render/vulkan/resources/`](../../engine/src/render/vulkan/resources) · [CreateDeviceObject.hpp](../../engine/src/render/vulkan/resources/CreateDeviceObject.hpp), [TransferCompletion.hpp](../../engine/src/render/vulkan/resources/TransferCompletion.hpp), [VulkanBufferOperations.cpp](../../engine/src/render/vulkan/resources/VulkanBufferOperations.cpp), [VulkanBufferOperations.hpp](../../engine/src/render/vulkan/resources/VulkanBufferOperations.hpp), [VulkanBufferUploader.cpp](../../engine/src/render/vulkan/resources/VulkanBufferUploader.cpp), [VulkanBufferUploader.hpp](../../engine/src/render/vulkan/resources/VulkanBufferUploader.hpp), [VulkanMemoryType.hpp](../../engine/src/render/vulkan/resources/VulkanMemoryType.hpp), [VulkanTransferCommands.cpp](../../engine/src/render/vulkan/resources/VulkanTransferCommands.cpp), [VulkanTransferCommands.hpp](../../engine/src/render/vulkan/resources/VulkanTransferCommands.hpp), [VulkanTransferResult.hpp](../../engine/src/render/vulkan/resources/VulkanTransferResult.hpp), [VulkanVmaStaging.cpp](../../engine/src/render/vulkan/resources/VulkanVmaStaging.cpp)
- [`render/vulkan/resources/mesh/`](../../engine/src/render/vulkan/resources/mesh) · [DynamicMeshUpdates.hpp](../../engine/src/render/vulkan/resources/mesh/DynamicMeshUpdates.hpp), [GpuMeshResidency.hpp](../../engine/src/render/vulkan/resources/mesh/GpuMeshResidency.hpp), [GpuMeshResources.hpp](../../engine/src/render/vulkan/resources/mesh/GpuMeshResources.hpp), [GpuMeshSkinningResources.cpp](../../engine/src/render/vulkan/resources/mesh/GpuMeshSkinningResources.cpp), [GpuMeshStore.cpp](../../engine/src/render/vulkan/resources/mesh/GpuMeshStore.cpp), [GpuMeshStore.hpp](../../engine/src/render/vulkan/resources/mesh/GpuMeshStore.hpp), [GpuMeshUpload.cpp](../../engine/src/render/vulkan/resources/mesh/GpuMeshUpload.cpp), [GpuSkinningData.hpp](../../engine/src/render/vulkan/resources/mesh/GpuSkinningData.hpp), [MeshIndexPacking.hpp](../../engine/src/render/vulkan/resources/mesh/MeshIndexPacking.hpp), [RibbonLods.hpp](../../engine/src/render/vulkan/resources/mesh/RibbonLods.hpp), [RibbonRanges.hpp](../../engine/src/render/vulkan/resources/mesh/RibbonRanges.hpp)

## sandbox

Put execution and scenario orchestration in `runtime` and result formatting in `reporting`. Keep these diagnostics above the runtime subsystems they exercise.

- [`sandbox/reporting/`](../../engine/src/sandbox/reporting) · [SandboxReport.cpp](../../engine/src/sandbox/reporting/SandboxReport.cpp)
- [`sandbox/runtime/`](../../engine/src/sandbox/runtime) · [EngineSandbox.cpp](../../engine/src/sandbox/runtime/EngineSandbox.cpp)

## world

Use `document` for the shared world model, `serialization` for formats and `terrain` for geometry generation.

- [`world/document/`](../../engine/src/world/document) · [WorldDocument.cpp](../../engine/src/world/document/WorldDocument.cpp)
- [`world/serialization/`](../../engine/src/world/serialization) · [WorldJson.cpp](../../engine/src/world/serialization/WorldJson.cpp)
- [`world/terrain/`](../../engine/src/world/terrain) · [RadialTerrain.cpp](../../engine/src/world/terrain/RadialTerrain.cpp)
