#pragma once

#if NOVACORE_HAS_VULKAN && NOVACORE_HAS_SDL3
#include "AdaptiveHdrPlan.hpp"
#include "HdrResolvePlan.hpp"
#include "../../vulkan/pipelines/VulkanPipelineBuilders.hpp"
#include <array>
#include <chrono>

namespace novacore::render::detail {

// Single graphics queue. The mip chain contains only this frame's light.
// Only the two one-pixel exposure targets survive as temporal input.
class AdaptiveHdrPass final {
public:
    AdaptiveHdrPass() = default;
    AdaptiveHdrPass(const AdaptiveHdrPass&) = delete;
    AdaptiveHdrPass& operator=(const AdaptiveHdrPass&) = delete;

    void prepare(VulkanDeviceContext&, PipelineBuildTarget, VkExtent2D world, VkImageView,
                 VkSampler, const RenderFrameInfo&, std::uint32_t bloomFlags);
    bool record(VkCommandBuffer, const VkRenderPassBeginInfo&, HdrResolveSettings);
    void submitted();
    void destroy(VkDevice);
    [[nodiscard]] std::uint64_t bytes() const { return bytes_; }
    [[nodiscard]] std::uint32_t active() const { return active_; }

private:
    using Clock = std::chrono::steady_clock;
    struct Image { VkImage handle{}; VkDeviceMemory memory{}; };
    struct Target { VkImageView view{}; VkFramebuffer framebuffer{}; VkExtent2D extent{}; };
    struct Pipeline { VkPipelineLayout layout{}; VkPipeline handle{}; };
    static constexpr unsigned slots = hdrLevels + 2;
    // Two feedback choices and a valid non-history binding for the first
    // exposure frame. The same three choices exist for display composition.
    static constexpr unsigned exposureBase = hdrLevels;
    static constexpr unsigned compositeBase = exposureBase + 3;
    bool create(VulkanDeviceContext&, PipelineBuildTarget, VkExtent2D, VkImageView, VkSampler);
    bool createTargets(VulkanDeviceContext&, Image&, VkExtent2D, unsigned count, Target*);
    bool createSets(VkDevice, VkImageView, VkSampler);
    VkRenderPass pass_{};
    Image pyramid_{};
    std::array<Image, 2> exposure_{};
    std::array<Target, slots> targets_{};
    VkDescriptorSetLayout binding_{};
    VkDescriptorPool pool_{};
    std::array<VkDescriptorSet, compositeBase + 3> sets_{};
    Pipeline reduce_{}, meter_{}, composite_{};
    std::uint64_t bytes_{};
    bool attempted_{};
    std::uint32_t requested_{}, active_{};
    HdrExposureView previous_{}, pending_{};
    Clock::time_point last_{}, time_{};
    unsigned write_{};
};

} // namespace novacore::render::detail
#endif
