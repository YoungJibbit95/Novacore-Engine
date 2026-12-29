#pragma once

#if NOVACORE_HAS_VULKAN && NOVACORE_HAS_SDL3
#include "scene_color/SceneColorCopy.hpp"
#include "../vulkan/pipelines/VulkanPipelineBuilders.hpp"
#include "../vulkan/presentation/VulkanRenderTargets.hpp"
#include "novacore/render/Renderer.hpp"

namespace novacore::render::detail {

// Swapchain lifetime. Only the requested filters allocate, once per format/extent.
// The caller retires the device work before destroy and owns the overlay pass.
class PostProcessPass final {
public:
    PostProcessPass() = default;
    PostProcessPass(const PostProcessPass&) = delete;
    PostProcessPass& operator=(const PostProcessPass&) = delete;

    void prepare(VulkanDeviceContext&, PipelineBuildTarget, VulkanRenderTargets&, VkFormat,
                 bool readable, std::uint32_t slots, const RenderFrameInfo&);
    // Enter with world pass active. Leave one pass active for sharp HUD and UI.
    void record(VkCommandBuffer, std::uint32_t slot, VkImage scene, VkRenderPass hudPass,
                VkRenderPassBeginInfo&, const RenderFrameInfo&, bool nativeResolved, bool rawVisibility = false);
    void destroy(VkDevice);
    [[nodiscard]] bool backdropBlurActive() const { return lastBlur_; }
    [[nodiscard]] bool fxaaActive() const { return lastFxaa_; }

private:
    struct Filter {
        SceneColorCopy source;
        VkPipelineLayout layout = VK_NULL_HANDLE;
        VkPipeline pipeline = VK_NULL_HANDLE;
        bool attempted = false;
        void destroy(VkDevice);
    };
    Filter bloom_;
    Filter fxaa_;
    bool lastFxaa_ = false;
    bool lastBlur_ = false;
};
} // namespace novacore::render::detail
#endif
