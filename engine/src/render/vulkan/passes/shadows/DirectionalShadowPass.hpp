#pragma once
#if NOVACORE_HAS_VULKAN && NOVACORE_HAS_SDL3
#include "../../resources/mesh/GpuMeshResources.hpp"
#include "../../../VulkanDirectionalShadowMap.hpp"
namespace novacore::render::detail {
class VulkanDeviceContext;
class GpuMeshDraws;
class MeshInstanceStream;
struct ShadowPassDiagnostics {
    bool& ready;
    std::size_t& casters;
    std::size_t& dynamicCasters;
    std::uint64_t& indices;
    std::uint64_t& lodReducedIndices;
};
// Record the depth pass using already prepared resources; ownership stays with the caller.
void recordDirectionalShadows(VulkanDeviceContext&, VkCommandBuffer, VulkanDirectionalShadowMap&,
    GpuMeshResourceMap&, const RenderFrameInfo&, VkExtent2D, std::uint32_t, std::uint64_t,
    bool prepared, ShadowPassDiagnostics, GpuMeshDraws* indirect, MeshInstanceStream* instances = nullptr);
} // namespace novacore::render::detail
#endif
