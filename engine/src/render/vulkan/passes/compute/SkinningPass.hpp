#pragma once
#if NOVACORE_HAS_VULKAN && NOVACORE_HAS_SDL3
#include "../../resources/mesh/GpuMeshResources.hpp"
#include "../../pipelines/SkinningPipeline.hpp"
namespace novacore::render::detail {
class VulkanDeviceContext;
// Caller has waited for the frame slot; writes palette and records compute-to-vertex barrier.
void recordGpuSkinning(VulkanDeviceContext&, VkCommandBuffer, const SkinningPipeline&,
    GpuMeshResourceMap&, std::vector<MeshResourceHandle>& pending, std::uint32_t slot,
    std::size_t& dispatchCount, std::size_t& skinnedVertices);
} // namespace novacore::render::detail
#endif
