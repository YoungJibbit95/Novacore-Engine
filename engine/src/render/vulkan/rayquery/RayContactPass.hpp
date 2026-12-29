#pragma once
#if NOVACORE_HAS_VULKAN && NOVACORE_HAS_SDL3

#include "ContactScene.hpp"
#include "../pipelines/VulkanPipelineBuilders.hpp"
#include "../presentation/VulkanRenderTargets.hpp"
#include "../resources/mesh/GpuMeshResources.hpp"

namespace novacore::render::detail {

// Two screen-sized images follow the shared HDR/depth target on the graphics
// queue. Only the live TLAS descriptor and timestamp range vary by fence slot.
class RayContactPass final {
public:
    RayContactPass() = default;
    RayContactPass(const RayContactPass&) = delete;
    RayContactPass& operator=(const RayContactPass&) = delete;

    [[nodiscard]] bool ensure(VulkanDeviceContext&, const VulkanRenderTargets&, PipelineBuildCounters&);
    [[nodiscard]] VkDescriptorSetLayout receiverLayout() const { return receiverLayout_; }
    [[nodiscard]] VkDescriptorSet receiver() const { return receiver_; }

    // After skinning preparation. Every successful prepare must be recorded,
    // including the BLAS builds the scene will reuse on the next submission.
    [[nodiscard]] bool prepare(VulkanDeviceContext&, const RenderFrameInfo&, const GpuMeshResourceMap&,
                               std::uint32_t slot, std::array<float, 2> jitter, unsigned quality);
    void record(VkCommandBuffer, std::uint32_t slot);
    void submitted(std::uint32_t slot, std::uint64_t submission);
    void retire(VkDevice, std::uint32_t slot, bool requested, RenderGpuTimings&);
    void report(RenderBackendFrameStats&) const;
    void destroy(VkDevice);

private:
    struct Image { VkImage handle{}; VkDeviceMemory memory{}; VkImageView view{}; };
    struct Parameters {
        std::array<float, 4> eye, right, down, forward, projection, sampling, sun;
    };
    static_assert(sizeof(Parameters) == 112);
    enum Stamp : std::uint32_t { Start, AfterBlas, AfterTlas, AfterTrace, AfterFilter, Count };
    bool create(VulkanDeviceContext&, const VulkanRenderTargets&, PipelineBuildCounters&);
    bool createImage(VulkanDeviceContext&, Image&);
    bool createProgram(VkDevice, PipelineBuildCounters&, const char*, VkPipeline&);
    void createTimers(VulkanDeviceContext&);

    ContactScene scene_;
    VkExtent2D extent_{};
    Image raw_{}, filtered_{};
    VkSampler point_{};
    VkDescriptorSetLayout layout_{}, receiverLayout_{};
    VkDescriptorPool pool_{};
    std::array<VkDescriptorSet, kDynamicMeshFrameCount> sets_{};
    VkDescriptorSet receiver_{};
    VkPipelineLayout pipelineLayout_{};
    VkPipeline trace_{}, filter_{};
    VkQueryPool queries_{};
    std::array<std::uint64_t, kDynamicMeshFrameCount> serials_{};
    std::uint64_t timestampMask_{}, imageBytes_{};
    double msPerTick_{};
    Parameters params_{};
    bool attempted_{};
    bool active_{};
};

} // namespace novacore::render::detail
#endif
