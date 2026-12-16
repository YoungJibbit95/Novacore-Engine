#pragma once
#if NOVACORE_HAS_VULKAN && NOVACORE_HAS_SDL3

#include "../../../postprocessing/WorldHistory.hpp"
#include "../../pipelines/VulkanPipelineBuilders.hpp"
#include "../../presentation/VulkanRenderTargets.hpp"

namespace novacore::render::detail {

// Two immutable descriptor sets alternate on the graphics queue. The color and
// depth views belong to the HDR target and outlive all references held here.
class WorldHistoryPass final {
public:
    WorldHistoryPass() = default;
    WorldHistoryPass(const WorldHistoryPass&) = delete;
    WorldHistoryPass& operator=(const WorldHistoryPass&) = delete;
    void prepare(VulkanDeviceContext&, const VulkanRenderTargets&, PipelineBuildCounters&, const RenderFrameInfo&);
    [[nodiscard]] Mat4 projection(Mat4 original) const;
    [[nodiscard]] std::array<float, 2> jitter() const { return temporal_ ? current_.jitter : std::array<float, 2>{}; }
    void record(VkCommandBuffer, const VulkanRenderTargets&, VkRenderPassBeginInfo world);
    void destroy(VkDevice);
    void report(RenderBackendFrameStats&) const;

private:
    struct Buffer {
        VkImage image{};
        VkDeviceMemory memory{};
        VkImageView view{};
        VkDescriptorSet set{};
    };
    bool create(VulkanDeviceContext&, const VulkanRenderTargets&, PipelineBuildCounters&);
    bool createImage(VulkanDeviceContext&, Buffer&, VkExtent2D);
    bool createBindings(VkDevice, const VulkanRenderTargets&);
    std::array<Buffer, 2> buffers_{};
    VkSampler point_{};
    VkDescriptorSetLayout binding_{};
    VkDescriptorPool pool_{};
    VkPipelineLayout layout_{};
    VkPipeline pipeline_{};
    bool attempted_ = false;
    bool enabled_ = false;
    bool temporal_ = false;
    bool initialized_ = false;
    std::uint32_t sequence_ = 0;
    WorldHistoryParams params_{};
    WorldHistoryCamera current_{};
    WorldHistoryCamera previous_{};
};

} // namespace novacore::render::detail
#endif
