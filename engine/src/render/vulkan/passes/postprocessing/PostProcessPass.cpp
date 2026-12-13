#include "PostProcessPass.hpp"
#if NOVACORE_HAS_VULKAN && NOVACORE_HAS_SDL3
#include <algorithm>
#include <cmath>
namespace novacore::render::detail {
void recordBloom(VkCommandBuffer commandBuffer, SceneColorCopy& bloom, VkPipeline bloomPipeline,
    VkPipelineLayout bloomPipelineLayout, std::uint32_t currentFrame, VkImage sceneImage,
    VkRenderPass hudPass, VkRenderPassBeginInfo& renderPassInfo, const RenderFrameInfo& frame) {
    if (bloomPipeline && frame.debugView == RenderDebugView::Lit && frame.camera3D.enabled && std::isfinite(frame.bloomStrength) &&
        frame.bloomStrength > 0.0F && std::isfinite(frame.bloomThreshold)) {
        vkCmdEndRenderPass(commandBuffer);
        bloom.downsample(commandBuffer, currentFrame, sceneImage, VK_IMAGE_LAYOUT_PRESENT_SRC_KHR);
        renderPassInfo.renderPass = hudPass;
        renderPassInfo.clearValueCount = 0;
        renderPassInfo.pClearValues = nullptr;
        vkCmdBeginRenderPass(commandBuffer, &renderPassInfo, VK_SUBPASS_CONTENTS_INLINE);
        bloom.composite(commandBuffer, currentFrame, bloomPipeline, bloomPipelineLayout,
                       std::clamp(frame.bloomStrength, 0.0F, 1.0F), std::clamp(frame.bloomThreshold, 0.0F, 0.99F));
    }
}
} // namespace novacore::render::detail
#endif
