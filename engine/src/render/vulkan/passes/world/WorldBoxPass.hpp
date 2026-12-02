#pragma once

#if NOVACORE_HAS_VULKAN && NOVACORE_HAS_SDL3
#include <vulkan/vulkan.h>
#include <cstddef>
#include <cstdint>

namespace novacore::render {
struct RenderFrameInfo;
class VulkanDirectionalShadowMap;
class VulkanMaterialTextures;

namespace detail {
struct Mat4;
[[nodiscard]] std::size_t recordWorldBoxes(VkCommandBuffer command, const Mat4& viewProjection,
    VkPipeline pipeline, VkPipelineLayout layout, std::uint32_t frameSlot, const RenderFrameInfo& frame,
    const VulkanMaterialTextures& textures, const VulkanDirectionalShadowMap* shadows);
}
} // namespace novacore::render
#endif
