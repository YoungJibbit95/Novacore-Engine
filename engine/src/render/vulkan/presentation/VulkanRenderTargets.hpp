#pragma once

#if NOVACORE_HAS_VULKAN && NOVACORE_HAS_SDL3
#include "../../postprocessing/resolve/HdrResolvePass.hpp"
#include <span>
#include <vector>

namespace novacore::render::detail {

// Owns render passes, the existing shared depth attachment and framebuffers.
// Borrow the presentation color views; they must outlive these framebuffers.
// The coordinator destroys compatible graphics pipelines before retiring passes.
class VulkanRenderTargets final {
public:
    VulkanRenderTargets() = default;
    VulkanRenderTargets(const VulkanRenderTargets&) = delete;
    VulkanRenderTargets& operator=(const VulkanRenderTargets&) = delete;
    [[nodiscard]] bool create(VulkanDeviceContext& deviceContext, VkFormat colorFormat,
                              VkExtent2D extent, std::span<const VkImageView> colorViews,
                              PipelineBuildCounters&, bool requestHdr, float scale);
    [[nodiscard]] bool linearHdr() const { return displayPass_ != VK_NULL_HANDLE; }
    [[nodiscard]] VkExtent2D worldExtent() const { return worldExtent_; }
    [[nodiscard]] VkRenderPass displayPass() const { return linearHdr() ? displayPass_ : renderPass; }
    [[nodiscard]] VkImage hdrImage() const { return hdr_.image(); }
    [[nodiscard]] VkImageView hdrView() const { return hdr_.view(); }
    [[nodiscard]] VkSampler hdrSampler() const { return hdr_.sampler(); }
    void prepareHdr(VulkanDeviceContext& device, PipelineBuildTarget display, const RenderFrameInfo& frame,
                    float strength, float threshold) {
        hdr_.prepare(device, display, worldExtent_, frame, strength, threshold);
    }
    void resolveHdr(VkCommandBuffer, std::uint32_t imageIndex, VkRenderPassBeginInfo&, bool inspection);
    void hdrSubmitted() { if (linearHdr()) hdr_.submitted(); }
    [[nodiscard]] const AdaptiveHdrPass& adaptiveHdr() const { return hdr_.adaptive(); }
    [[nodiscard]] bool createOverlayPass(VulkanDeviceContext& deviceContext, VkFormat colorFormat);
    [[nodiscard]] bool createOcclusionPasses(VulkanDeviceContext&, VkFormat);
    [[nodiscard]] VkRenderPass occlusionSource() const { return linearHdr() ? renderPass : beforeOcclusion; }
    [[nodiscard]] VkRenderPass occlusionResume() const { return afterOcclusion; }
    [[nodiscard]] VkImageView sampledDepth() const { return sampleable ? depthImageView : VK_NULL_HANDLE; }
    [[nodiscard]] VkImage depth() const { return depthImage; }
    void destroyOverlayPass(VulkanDeviceContext& deviceContext);
    void destroy(VulkanDeviceContext& deviceContext);
    [[nodiscard]] VkRenderPass worldPass() const { return renderPass; }
    [[nodiscard]] VkRenderPass hudPass() const { return overlayPass; }
    [[nodiscard]] VkFramebuffer framebuffer(std::size_t index) const { return framebuffers[linearHdr() ? 0 : index]; }

private:
    enum class Pass { World, Overlay, BeforeOcclusion, AfterOcclusion, Display };
    [[nodiscard]] bool createRenderPass(VulkanDeviceContext&, VkFormat, Pass, VkRenderPass&);
    [[nodiscard]] bool createDepthResources(VulkanDeviceContext& deviceContext, VkExtent2D swapchainExtent);
    [[nodiscard]] bool createFramebuffers(VulkanDeviceContext& deviceContext, VkExtent2D swapchainExtent,
                                          std::span<const VkImageView> colorViews, bool display = false);
    HdrResolvePass hdr_;
    VkExtent2D worldExtent_{};
    VkExtent2D displayExtent_{};
    VkRenderPass displayPass_ = VK_NULL_HANDLE;
    std::vector<VkFramebuffer> displayFramebuffers_;
    VkRenderPass renderPass = VK_NULL_HANDLE;
    VkRenderPass overlayPass = VK_NULL_HANDLE;
    VkRenderPass beforeOcclusion = VK_NULL_HANDLE;
    VkRenderPass afterOcclusion = VK_NULL_HANDLE;
    bool sampleable = false;
    VkFormat depthFormat = VK_FORMAT_D32_SFLOAT;
    VkImage depthImage = VK_NULL_HANDLE;
    VkDeviceMemory depthMemory = VK_NULL_HANDLE;
    VkImageView depthImageView = VK_NULL_HANDLE;
    std::vector<VkFramebuffer> framebuffers;
};
} // namespace novacore::render::detail
#endif
