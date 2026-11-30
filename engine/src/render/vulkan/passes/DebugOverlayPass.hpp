#pragma once

#if NOVACORE_HAS_VULKAN && NOVACORE_HAS_SDL3
#include "novacore/render/Renderer.hpp"
#include <vulkan/vulkan.h>
#include <span>

namespace novacore::render::detail {

class VulkanDeviceContext;

// Borrowed, already-compatible pipelines. The caller owns render-pass scope,
// command buffer, swapchain lifetime and pipeline destruction.
struct DebugOverlayPipelines final {
    VkPipeline rect;
    VkPipelineLayout rectLayout;
    VkPipeline line;
    VkPipelineLayout lineLayout;
};

// Record the existing debug rectangle, bitmap text and line overlays into the
// caller's active render pass. No upload, submission, allocation or ownership.
void recordDebugOverlay(VulkanDeviceContext& deviceContext, VkCommandBuffer commandBuffer,
                        VkExtent2D extent, const DebugOverlayPipelines& pipelines,
                        std::span<const DebugRect> rects, std::span<const DebugText> texts,
                        std::span<const DebugLine> lines, bool& loggedUiSubmission);

} // namespace novacore::render::detail
#endif
