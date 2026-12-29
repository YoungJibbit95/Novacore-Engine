#pragma once
#if NOVACORE_HAS_VULKAN && NOVACORE_HAS_SDL3
#include "MeshLodHistory.hpp"
#include "../../resources/mesh/GpuMeshResources.hpp"
#include "../../../camera/RenderMath.hpp"
#include "../shadows/VulkanDirectionalShadowMap.hpp"

namespace novacore::render::detail {
class VulkanDeviceContext;
class GpuMeshDraws;
class MeshInstanceStream;
class PoseHistory;
struct MeshHiZPacket;

struct MeshPassPipeline {
    VkPipeline pipeline;
    VkPipelineLayout layout;
    VkPipeline instanced{};
};
struct MeshPassPipelines {
    MeshPassPipeline base, shadowed, textured, texturedShadowed, environment, environmentShadowed;
};
struct MeshPassInputs {
    const RenderFrameInfo& frame;
    VkExtent2D extent;
    VkExtent2D displayExtent;
    std::uint32_t currentFrame;
    std::uint64_t frameSerial;
    bool directionalShadowsPrepared;
    bool materialTexturesPrepared;
    bool skyEnvironmentPrepared;
};
struct MeshPassResources {
    GpuMeshResourceMap& meshes;
    const VulkanMaterialTextures& textures;
    const VulkanDirectionalShadowMap& shadows;
    GpuMeshDraws* indirect{};
    MeshInstanceStream* instances{};
    MeshHiZPacket* hiZ{};
    MeshLodHistory* lodHistory{};
    PoseHistory* poses{};
};
struct MaterialDrawCounts {
    std::size_t textured = 0;
    std::size_t fallback = 0;
    std::size_t anisotropic = 0;
};
struct MeshPassDiagnostics {
    WorldMeshVisibilityStats& visibility;
    std::size_t& environmentDraws;
    MaterialDrawCounts& materials;
    bool& loggedInvalidTransform;
    bool& loggedTexturedViewModel;
};

// No allocation ownership or submission. The coordinator owns the active render
// pass and orders world, environment, viewmodel, lines and UI.
void recordMeshLayer(VkCommandBuffer commandBuffer, const MeshPassInputs& inputs,
    RenderMeshLayer layer, const Mat4& viewProjection, const MeshPassPipelines& pipelines,
    MeshPassResources resources, MeshPassDiagnostics diagnostics);
void recordViewModel(VulkanDeviceContext& deviceContext, VkCommandBuffer commandBuffer,
    const MeshPassInputs& inputs, const MeshPassPipelines& pipelines, MeshPassResources resources,
    MeshPassDiagnostics diagnostics, MeshPassPipeline lightImpulses);

} // namespace novacore::render::detail
#endif
