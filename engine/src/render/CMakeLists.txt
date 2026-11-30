# NovaCore Render subsystem sources
target_sources(novacore_engine PRIVATE
    engine/src/render/VulkanBloom.cpp
    engine/src/render/Mesh.cpp
    engine/src/render/UiDrawData.cpp
    engine/src/render/VulkanDiagnostics.cpp
    engine/src/render/ShaderModule.cpp
    engine/src/render/VulkanUiRenderer.cpp
    engine/src/render/VulkanDirectionalShadowMap.cpp
    engine/src/render/VulkanMaterialTextures.cpp
    engine/src/render/SkyEnvironment.cpp
    engine/src/render/Renderer.cpp
    engine/src/render/VulkanBackend.cpp
    engine/src/render/vulkan/device/VulkanDeviceCapabilities.cpp
    engine/src/render/vulkan/device/VulkanDeviceContext.cpp
    engine/src/render/vulkan/pipelines/SkyPipelines.cpp
    engine/src/render/vulkan/pipelines/ShadowPipelines.cpp
    engine/src/render/vulkan/pipelines/WorldGeometryPipelines.cpp
    engine/src/render/vulkan/pipelines/MeshPipelines.cpp
    engine/src/render/vulkan/pipelines/UiPipelines.cpp
    engine/src/render/VulkanRuntime.cpp
)
