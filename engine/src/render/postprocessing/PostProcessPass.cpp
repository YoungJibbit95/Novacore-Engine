#include "PostProcessPass.hpp"
#if NOVACORE_HAS_VULKAN && NOVACORE_HAS_SDL3
#include "PostProcessPlan.hpp"
#include "novacore/core/Log.hpp"

namespace novacore::render::detail {

void PostProcessPass::Filter::destroy(VkDevice device) {
    vkDestroyPipeline(device, pipeline, nullptr);
    vkDestroyPipelineLayout(device, layout, nullptr);
    pipeline = VK_NULL_HANDLE;
    layout = VK_NULL_HANDLE;
    source.destroy(device);
    attempted = false;
}

void PostProcessPass::destroy(VkDevice device) {
    fxaa_.destroy(device);
    bloom_.destroy(device);
    lastFxaa_ = false;
    lastBlur_ = false;
}

void PostProcessPass::prepare(VulkanDeviceContext& context, PipelineBuildTarget build,
    VulkanRenderTargets& targets, VkFormat format, bool readable, std::uint32_t slots,
    const RenderFrameInfo& frame) {
    const auto plan = postProcessPlan(frame);
    // Format support, scratch images and pipelines are independent. A failed
    // filter stays off until swapchain recreation, without per-frame retries.
    const auto ensure = [&]<FullscreenPass type>(Filter& filter) {
        if (filter.attempted) return;
        constexpr bool aa = type == FullscreenPass::Fxaa;
        if (!readable || !filter.source.create(context.physicalDevice(), context.device(), format,
                                                build.swapchainExtent, slots, aa) ||
            (!targets.hudPass() && !targets.createOverlayPass(context, format)) ||
            !createFullscreenPipeline(build, type, filter.source.descriptorLayout(), filter.layout, filter.pipeline)) {
            filter.destroy(context.device());
            core::logWarning("render", aa ? "FXAA unavailable on this swapchain" :
                                           "SDR bloom unavailable on this swapchain");
        }
        filter.attempted = true;
    };
    if (plan.fxaa || plan.backdropBlur > 0) ensure.template operator()<FullscreenPass::Fxaa>(fxaa_);
    if (targets.linearHdr()) targets.prepareHdr(context, build, frame, plan.bloom, plan.threshold);
    else if (plan.bloom > 0) ensure.template operator()<FullscreenPass::Bloom>(bloom_);
}

void PostProcessPass::record(VkCommandBuffer cmd, std::uint32_t slot, VkImage scene, VkRenderPass hudPass,
    VkRenderPassBeginInfo& begin, const RenderFrameInfo& frame, bool nativeResolved, bool rawVisibility) {
    if (rawVisibility) {
        lastFxaa_ = lastBlur_ = false;
        return;
    }
    const auto plan = postProcessPlan(frame);
    // Blur and FXAA share the same native-sized scene capture and fullscreen draw.
    const bool nativeFilter = (plan.fxaa || plan.backdropBlur > 0) && fxaa_.pipeline;
    lastBlur_ = nativeFilter && plan.backdropBlur > 0;
    lastFxaa_ = nativeFilter && plan.fxaa && !lastBlur_;
    const bool bloom = plan.bloom > 0 && bloom_.pipeline;
    if (!nativeFilter && !bloom) return;

    vkCmdEndRenderPass(cmd);
    // Both samples derive from the unfiltered scene. Each capture returns the
    // source in color attachment layout. Only the first starts in present.
    if (nativeFilter) fxaa_.source.capture(cmd, slot, scene, VK_IMAGE_LAYOUT_PRESENT_SRC_KHR);
    if (bloom) bloom_.source.capture(cmd, slot, scene, nativeFilter ?
        VK_IMAGE_LAYOUT_COLOR_ATTACHMENT_OPTIMAL : VK_IMAGE_LAYOUT_PRESENT_SRC_KHR);

    begin.renderPass = hudPass;
    begin.clearValueCount = 0;
    begin.pClearValues = nullptr;
    vkCmdBeginRenderPass(cmd, &begin, VK_SUBPASS_CONTENTS_INLINE);
    if (nativeFilter) {
        // Positive values are menu blur, zero is standalone FXAA. Reuse
        // the idle blur parameter for residual edges after native TAA.
        const float mode = lastFxaa_ && nativeResolved ? -1.F : plan.backdropBlur;
        fxaa_.source.composite(cmd, slot, fxaa_.pipeline, fxaa_.layout, mode, 0);
    }
    if (bloom) bloom_.source.composite(cmd, slot, bloom_.pipeline, bloom_.layout, plan.bloom, plan.threshold);
}

} // namespace novacore::render::detail
#endif
