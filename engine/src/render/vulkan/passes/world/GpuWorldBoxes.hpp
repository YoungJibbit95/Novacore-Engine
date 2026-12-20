#pragma once

#if NOVACORE_HAS_VULKAN && NOVACORE_HAS_SDL3
#include "WorldBoxPass.hpp"
#include "../../resources/VulkanBufferOperations.hpp"
#include "../../resources/mesh/DynamicMeshUpdates.hpp"

#include <array>

namespace novacore::render::detail {
class PipelineBuildTarget;

// Color pass only. Dispatch after the frame slot fence, outside a render pass.
// On success draw in that frame's world pass with the same frame and bindings.
// Retire at the swapchain's normal GPU-safe teardown point.
class GpuWorldBoxes final {
public:
    GpuWorldBoxes() = default;
    GpuWorldBoxes(const GpuWorldBoxes&) = delete;
    GpuWorldBoxes& operator=(const GpuWorldBoxes&) = delete;

    [[nodiscard]] bool dispatch(VulkanDeviceContext& context, PipelineBuildTarget build,
        VkCommandBuffer command, std::uint32_t slot, const RenderFrameInfo& frame, const Mat4& viewProjection,
        const VulkanMaterialTextures& textures, const VulkanDirectionalShadowMap* shadows);
    [[nodiscard]] std::size_t draw(VkCommandBuffer command, std::uint32_t slot,
        const RenderFrameInfo& frame, const Mat4& viewProjection, const VulkanMaterialTextures& textures,
        const VulkanDirectionalShadowMap* shadows) const;
    void destroy(VulkanDeviceContext& context);

private:
    struct FrameBuffers {
        GpuBuffer candidates, visible, indirect;
        VkDescriptorSet set{};
    };
    struct Graphics {
        VkPipeline pipeline{};
        VkPipelineLayout layout{};
        bool attempted{};
    };
    [[nodiscard]] bool create(VulkanDeviceContext& context);
    [[nodiscard]] bool createBuffers(VulkanDeviceContext& context, FrameBuffers& buffers);

    bool attempted_{};
    VkPipeline compute_{};
    VkPipelineLayout computeLayout_{};
    VkDescriptorSetLayout setLayout_{};
    VkDescriptorPool pool_{};
    std::array<FrameBuffers, kDynamicMeshFrameCount> frames_{};
    Graphics lit_, shadowed_;
};

} // namespace novacore::render::detail
#endif
