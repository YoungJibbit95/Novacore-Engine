#pragma once

#if NOVACORE_HAS_VULKAN && NOVACORE_HAS_SDL3
#include "AdaptiveHdrPass.hpp"

namespace novacore::render::detail {

// Single graphics queue, shared source like the world's D32 attachment.
// All image and binding handles remain immutable until swapchain recreation.
class HdrResolvePass final {
public:
    HdrResolvePass() = default;
    HdrResolvePass(const HdrResolvePass&) = delete;
    HdrResolvePass& operator=(const HdrResolvePass&) = delete;
    static constexpr VkFormat format = VK_FORMAT_R16G16B16A16_SFLOAT;
    [[nodiscard]] bool create(VulkanDeviceContext&, PipelineBuildTarget display,
                              VkFormat swapchainFormat, VkExtent2D world);
    void record(VkCommandBuffer, VkRenderPassBeginInfo& begin, bool inspection);
    void prepare(VulkanDeviceContext&, PipelineBuildTarget, VkExtent2D, const RenderFrameInfo&, float, float);
    void submitted() { adaptive_.submitted(); }
    [[nodiscard]] const AdaptiveHdrPass& adaptive() const { return adaptive_; }
    void destroy(VkDevice);

    [[nodiscard]] VkImage image() const { return image_; }
    [[nodiscard]] VkImageView view() const { return view_; }
    [[nodiscard]] VkSampler sampler() const { return sampler_; }

private:
    AdaptiveHdrPass adaptive_;
    std::uint32_t bloomFlags_ = 0;
    std::uint32_t detail_ = 0;
    bool createImage(VulkanDeviceContext&, VkExtent2D);
    bool createBinding(VkDevice);
    VkImage image_ = VK_NULL_HANDLE;
    VkDeviceMemory memory_ = VK_NULL_HANDLE;
    VkImageView view_ = VK_NULL_HANDLE;
    VkSampler sampler_ = VK_NULL_HANDLE;
    VkDescriptorSetLayout binding_ = VK_NULL_HANDLE;
    VkDescriptorPool pool_ = VK_NULL_HANDLE;
    VkDescriptorSet set_ = VK_NULL_HANDLE;
    VkPipelineLayout layout_ = VK_NULL_HANDLE;
    VkPipeline pipeline_ = VK_NULL_HANDLE;
    bool unorm_ = false;
    bool scaled_ = false;
};
} // namespace novacore::render::detail
#endif
