#pragma once

#if NOVACORE_HAS_VULKAN && NOVACORE_HAS_SDL3
#include "VulkanPipelineBuilders.hpp"

namespace novacore::render::detail {

// Sibling of the push-constant pipeline. Both use identical descriptor
// layouts and push ranges, so the existing material bindings remain valid.
class MeshInstancePipelines final {
public:
    MeshInstancePipelines() = default;
    MeshInstancePipelines(const MeshInstancePipelines&) = delete;
    MeshInstancePipelines& operator=(const MeshInstancePipelines&) = delete;

    void prepare(PipelineBuildTarget target, bool shadowed, bool textured, bool environment,
                 const std::array<VkDescriptorSetLayout, 3>& layouts) {
        auto& variant = entries_[index(shadowed, textured, environment)];
        if (variant.attempted) return;
        variant.attempted = true;
        VkPipelineLayout compatible{};
        VkPipeline pipeline{};
        if (createWorldMeshPipeline(target, shadowed, textured, environment, layouts,
                                    compatible, pipeline, true)) {
            variant.pipeline = pipeline;
            variant.layout = compatible;
        }
    }

    [[nodiscard]] VkPipeline get(bool shadowed, bool textured, bool environment) const {
        return entries_[index(shadowed, textured, environment)].pipeline;
    }

    void destroy(VkDevice device) {
        for (auto& entry : entries_) {
            if (entry.pipeline) vkDestroyPipeline(device, entry.pipeline, nullptr);
            if (entry.layout) vkDestroyPipelineLayout(device, entry.layout, nullptr);
            entry = {};
        }
    }

private:
    struct Variant {
        VkPipeline pipeline{};
        VkPipelineLayout layout{};
        bool attempted{};
    };
    static constexpr unsigned index(bool shadowed, bool textured, bool environment) {
        return (environment ? 4U : textured ? 2U : 0U) + unsigned(shadowed);
    }
    std::array<Variant, 6> entries_{};
};
} // namespace novacore::render::detail
#endif
