#pragma once
#if NOVACORE_HAS_VULKAN && NOVACORE_HAS_SDL3

#include "../../pipelines/VulkanPipelineBuilders.hpp"
#include "../../resources/mesh/GpuMeshResources.hpp"
#include <optional>

namespace novacore::render::detail {

// A single graphics queue owns the image through capture and opaque shading.
// A missing result means bind the permanent sky-only descriptor for this frame.
class PlanarReflectionPass final {
public:
    [[nodiscard]] std::optional<float> record(VulkanDeviceContext& context, PipelineBuildCounters& counters,
        VkCommandBuffer command, VkExtent2D extent, const RenderFrameInfo& frame, const Mat4& clip,
        GpuMeshResourceMap& meshes, VulkanMaterialTextures& textures, std::uint32_t slot,
        std::uint64_t serial, bool environmentReady);
    void destroy(VkDevice device, VulkanMaterialTextures& textures);

    [[nodiscard]] auto draws() const { return draws_; }
    [[nodiscard]] auto indices() const { return indices_; }
    [[nodiscard]] bool depthReceiver() const { return draws_ && depthReceiver_; }
    [[nodiscard]] auto bytes() const { return color_.bytes + depth_.bytes; }

private:
    struct Attachment final {
        VkImage image{};
        VkDeviceMemory memory{};
        VkImageView view{};
        VkDeviceSize bytes{};
    };
    bool createAttachment(VulkanDeviceContext& context, Attachment& target, VkFormat format, bool depth);
    bool create(VulkanDeviceContext& context, PipelineBuildCounters& counters, VkExtent2D extent,
                VulkanMaterialTextures& textures);
    VkExtent2D extent_{};
    Attachment color_{}, depth_{};
    VkRenderPass pass_{};
    VkFramebuffer framebuffer_{};
    VkPipelineLayout layout_{};
    VkPipeline pipeline_{};
    bool attempted_{};
    bool depthReceiver_{};
    std::uint32_t draws_{}, indices_{};
};

} // namespace novacore::render::detail
#endif
