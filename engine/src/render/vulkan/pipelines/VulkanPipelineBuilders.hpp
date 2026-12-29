#pragma once

#if NOVACORE_HAS_VULKAN && NOVACORE_HAS_SDL3

#include "../device/VulkanDeviceContext.hpp"

#include <array>
#include <cstdint>
#include <string_view>

namespace novacore::render::detail {

struct PipelineBuildCounters final {
    std::uint64_t attempts = 0;
    std::uint64_t successes = 0;
    std::uint64_t failures = 0;
    std::uint64_t skipped = 0;
};

// A synchronous, borrowed creation target, not a resource owner or a renderer
// context. The caller chooses the render pass, extent, variant and output handles;
// only the builder may write the supplied pipeline/layout outputs.
class PipelineBuildTarget final {
public:
    PipelineBuildTarget(VulkanDeviceContext& context, VkRenderPass pass, VkExtent2D extent,
                        PipelineBuildCounters& counters, bool hdr = false)
        : renderPass(pass), swapchainExtent(extent), linearHdr(hdr), context_(context), counters_(counters) {}

    const VkRenderPass renderPass;
    const VkExtent2D swapchainExtent;
    const bool linearHdr;

    [[nodiscard]] VkDevice device() const { return context_.device(); }
    [[nodiscard]] PipelineBuildTarget forPass(VkRenderPass pass, VkExtent2D extent) const {
        return {context_, pass, extent, counters_, linearHdr};
    }
    void setObjectName(std::uint64_t handle, VkObjectType type, std::string_view name) {
        context_.setObjectName(handle, type, name);
    }
    void beginPipelineCreate() { ++counters_.attempts; }
    void skipPipelineCreate() { ++counters_.skipped; }
    void finishPipelineCreate(bool success) {
        if (success) ++counters_.successes;
        else ++counters_.failures;
    }

private:
    VulkanDeviceContext& context_;
    PipelineBuildCounters& counters_;
};

// Constant ID 0 is shared only by the opaque world and sky fragment stages.
// Keeping the false default also keeps legacy pipelines on their original path.
struct WorldOutputSpecialization final {
    const VkBool32 enabled = VK_TRUE;
    const VkSpecializationMapEntry entry{0, 0, sizeof(enabled)};
    const VkSpecializationInfo info{1, &entry, sizeof(enabled), &enabled};
};

enum class FullscreenPass { Sky, Bloom, Fxaa, Gtao, HdrResolve, HdrReduce, HdrExposure, HdrComposite };
[[nodiscard]] bool createFullscreenPipeline(PipelineBuildTarget build, FullscreenPass pass, VkDescriptorSetLayout descriptor,
    VkPipelineLayout& layout, VkPipeline& pipeline);
[[nodiscard]] bool createContactShadowPipeline(PipelineBuildTarget build, VkPipelineLayout& contactShadowPipelineLayout, VkPipeline& contactShadowPipeline);
[[nodiscard]] bool createWorldBoxPipeline(PipelineBuildTarget build, bool shadowed, const std::array<VkDescriptorSetLayout, 2>& layouts,
    VkPipelineLayout& outputLayout, VkPipeline& outputPipeline, bool instanced = false);
[[nodiscard]] bool createWorldLinePipeline(PipelineBuildTarget build, VkPipelineLayout& worldLinePipelineLayout, VkPipeline& worldLinePipeline);
[[nodiscard]] bool createWorldMeshPipeline(PipelineBuildTarget build, bool shadowed, bool textured, bool environment,
    const std::array<VkDescriptorSetLayout, 3>& layouts, VkPipelineLayout& outputLayout, VkPipeline& outputPipeline,
    bool instanced = false, bool reflection = false);
[[nodiscard]] bool createUiRectPipeline(PipelineBuildTarget build, VkPipelineLayout& uiRectPipelineLayout, VkPipeline& uiRectPipeline);
[[nodiscard]] bool createUiLinePipeline(PipelineBuildTarget build, VkPipelineLayout& uiLinePipelineLayout, VkPipeline& uiLinePipeline);

} // namespace novacore::render::detail

#endif // NOVACORE_HAS_VULKAN && NOVACORE_HAS_SDL3
