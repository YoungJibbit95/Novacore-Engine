#pragma once
#if NOVACORE_HAS_VULKAN && NOVACORE_HAS_SDL3
#include "../../../VulkanBloom.hpp"
#include "novacore/render/Renderer.hpp"
namespace novacore::render::detail {
// When enabled, close the world pass, downsample, and begin the HUD pass.
// On return exactly one render pass remains active; caller records UI/capture.
void recordBloom(VkCommandBuffer, VulkanBloom&, VkPipeline, VkPipelineLayout, std::uint32_t slot,
    VkImage sceneImage, VkRenderPass hudPass, VkRenderPassBeginInfo&, const RenderFrameInfo&);
} // namespace novacore::render::detail
#endif
