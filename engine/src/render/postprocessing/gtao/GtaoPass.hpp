#pragma once
#if NOVACORE_HAS_VULKAN && NOVACORE_HAS_SDL3
#include "../../vulkan/presentation/VulkanRenderTargets.hpp"
#include "../../vulkan/presentation/VulkanSwapchain.hpp"
#include "../../vulkan/pipelines/VulkanPipelineBuilders.hpp"
#include "novacore/render/Renderer.hpp"

namespace novacore::render::detail {

// One immutable descriptor borrows the shared D32 image. No history or
// intermediate color copy. Retire before the depth or swapchain views.
class GtaoPass final {
public:
    GtaoPass() = default;
    GtaoPass(const GtaoPass&) = delete;
    GtaoPass& operator=(const GtaoPass&) = delete;
    void prepare(VulkanDeviceContext&, VulkanRenderTargets&, const VulkanSwapchain&,
                 PipelineBuildCounters&, const RenderFrameInfo&);
    void record(VkCommandBuffer, std::uint32_t image, const VulkanRenderTargets&,
                VkRenderPassBeginInfo world, const RenderCamera3D&) const;
    void destroy(VkDevice);
    [[nodiscard]] bool active() const { return strength_ > 0.0F; }

private:
    bool create(VulkanDeviceContext&, VulkanRenderTargets&, const VulkanSwapchain&, PipelineBuildCounters&);
    bool bindDepth(VkDevice, VkImageView);
    VkRenderPass pass_ = VK_NULL_HANDLE;
    VkDescriptorSetLayout binding_ = VK_NULL_HANDLE;
    VkDescriptorPool pool_ = VK_NULL_HANDLE;
    VkDescriptorSet set_ = VK_NULL_HANDLE;
    VkSampler sampler_ = VK_NULL_HANDLE;
    VkPipelineLayout layout_ = VK_NULL_HANDLE;
    VkPipeline pipeline_ = VK_NULL_HANDLE;
    std::vector<VkFramebuffer> buffers_;
    bool attempted_ = false;
    bool encoded_ = false;
    float strength_ = 0;
};
} // namespace novacore::render::detail
#endif
