#include "GtaoPass.hpp"
#if NOVACORE_HAS_VULKAN && NOVACORE_HAS_SDL3
#include "../../../postprocessing/PostProcessPlan.hpp"
#include "../../resources/CreateDeviceObject.hpp"
#include "novacore/core/Log.hpp"
#include <array>

namespace novacore::render::detail {
namespace {
// Samples can cross tile boundaries. These barriers must be framebuffer-global.
// The return transition also orders the depth LOAD before any viewmodel clear.
void depthBarrier(VkCommandBuffer cmd, VkImage depth, bool sample) {
    constexpr auto tests = VK_PIPELINE_STAGE_EARLY_FRAGMENT_TESTS_BIT | VK_PIPELINE_STAGE_LATE_FRAGMENT_TESTS_BIT;
    constexpr auto shader = VK_PIPELINE_STAGE_FRAGMENT_SHADER_BIT;
    constexpr auto write = VK_ACCESS_DEPTH_STENCIL_ATTACHMENT_WRITE_BIT;
    constexpr auto read = VK_ACCESS_SHADER_READ_BIT;
    constexpr auto attachment = VK_IMAGE_LAYOUT_DEPTH_STENCIL_ATTACHMENT_OPTIMAL;
    constexpr auto sampled = VK_IMAGE_LAYOUT_DEPTH_STENCIL_READ_ONLY_OPTIMAL;
    VkImageMemoryBarrier barrier{};
    barrier.sType = VK_STRUCTURE_TYPE_IMAGE_MEMORY_BARRIER;
    barrier.image = depth;
    barrier.subresourceRange = {VK_IMAGE_ASPECT_DEPTH_BIT, 0, 1, 0, 1};
    barrier.oldLayout = sample ? attachment : sampled;
    barrier.newLayout = sample ? sampled : attachment;
    barrier.srcQueueFamilyIndex = barrier.dstQueueFamilyIndex = VK_QUEUE_FAMILY_IGNORED;
    barrier.srcAccessMask = sample ? write : read;
    barrier.dstAccessMask = sample ? read : write | VK_ACCESS_DEPTH_STENCIL_ATTACHMENT_READ_BIT;
    vkCmdPipelineBarrier(cmd, sample ? tests : shader, sample ? shader : tests,
                         0, 0, nullptr, 0, nullptr, 1, &barrier);
}
} // namespace

bool GtaoPass::bindDepth(VkDevice device, VkImageView depth) {
    VkDescriptorSetLayoutBinding slot{0, VK_DESCRIPTOR_TYPE_COMBINED_IMAGE_SAMPLER, 1, VK_SHADER_STAGE_FRAGMENT_BIT, nullptr};
    VkDescriptorSetLayoutCreateInfo layout{};
    layout.sType = VK_STRUCTURE_TYPE_DESCRIPTOR_SET_LAYOUT_CREATE_INFO;
    layout.bindingCount = 1;
    layout.pBindings = &slot;
    if (createDeviceObject(device, layout, binding_, vkCreateDescriptorSetLayout) != VK_SUCCESS) return false;
    VkDescriptorPoolSize size{slot.descriptorType, 1};
    VkDescriptorPoolCreateInfo pool{};
    pool.sType = VK_STRUCTURE_TYPE_DESCRIPTOR_POOL_CREATE_INFO;
    pool.poolSizeCount = pool.maxSets = 1;
    pool.pPoolSizes = &size;
    if (createDeviceObject(device, pool, pool_, vkCreateDescriptorPool) != VK_SUCCESS) return false;
    VkSamplerCreateInfo sampler{};
    sampler.sType = VK_STRUCTURE_TYPE_SAMPLER_CREATE_INFO;
    sampler.addressModeU = sampler.addressModeV = sampler.addressModeW = VK_SAMPLER_ADDRESS_MODE_CLAMP_TO_EDGE;
    if (createDeviceObject(device, sampler, sampler_, vkCreateSampler) != VK_SUCCESS) return false;
    VkDescriptorSetAllocateInfo alloc{};
    alloc.sType = VK_STRUCTURE_TYPE_DESCRIPTOR_SET_ALLOCATE_INFO;
    alloc.descriptorPool = pool_;
    alloc.descriptorSetCount = 1;
    alloc.pSetLayouts = &binding_;
    if (vkAllocateDescriptorSets(device, &alloc, &set_) != VK_SUCCESS) return false;
    VkDescriptorImageInfo image{sampler_, depth, VK_IMAGE_LAYOUT_DEPTH_STENCIL_READ_ONLY_OPTIMAL};
    VkWriteDescriptorSet update{};
    update.sType = VK_STRUCTURE_TYPE_WRITE_DESCRIPTOR_SET;
    update.dstSet = set_;
    update.descriptorType = slot.descriptorType;
    update.descriptorCount = 1;
    update.pImageInfo = &image;
    vkUpdateDescriptorSets(device, 1, &update, 0, nullptr);
    return true;
}

bool GtaoPass::create(VulkanDeviceContext& context, VulkanRenderTargets& targets,
                      const VulkanSwapchain& swap, PipelineBuildCounters& counters) {
    const auto device = context.device();
    const auto format = targets.linearHdr() ? HdrResolvePass::format : swap.format();
    encoded_ = format == VK_FORMAT_B8G8R8A8_UNORM || format == VK_FORMAT_R8G8B8A8_UNORM;
    if (!targets.linearHdr() && !encoded_ && format != VK_FORMAT_B8G8R8A8_SRGB && format != VK_FORMAT_R8G8B8A8_SRGB) return false;
    VkFormatProperties props{};
    vkGetPhysicalDeviceFormatProperties(context.physicalDevice(), format, &props);
    if (!(props.optimalTilingFeatures & VK_FORMAT_FEATURE_COLOR_ATTACHMENT_BLEND_BIT) ||
        !targets.sampledDepth() || !bindDepth(device, targets.sampledDepth())) return false;

    // Color-only pass: depth is not simultaneously bound as a writable attachment.
    VkAttachmentDescription color{};
    color.format = format;
    color.samples = VK_SAMPLE_COUNT_1_BIT;
    color.loadOp = VK_ATTACHMENT_LOAD_OP_LOAD;
    color.storeOp = VK_ATTACHMENT_STORE_OP_STORE;
    color.stencilLoadOp = VK_ATTACHMENT_LOAD_OP_DONT_CARE;
    color.stencilStoreOp = VK_ATTACHMENT_STORE_OP_DONT_CARE;
    color.initialLayout = color.finalLayout = VK_IMAGE_LAYOUT_COLOR_ATTACHMENT_OPTIMAL;
    VkAttachmentReference ref{0, color.initialLayout};
    VkSubpassDescription subpass{};
    subpass.pipelineBindPoint = VK_PIPELINE_BIND_POINT_GRAPHICS;
    subpass.colorAttachmentCount = 1;
    subpass.pColorAttachments = &ref;
    VkSubpassDependency dependency{};
    dependency.srcSubpass = VK_SUBPASS_EXTERNAL;
    dependency.srcStageMask = dependency.dstStageMask = VK_PIPELINE_STAGE_COLOR_ATTACHMENT_OUTPUT_BIT;
    dependency.srcAccessMask = VK_ACCESS_COLOR_ATTACHMENT_WRITE_BIT;
    dependency.dstAccessMask = VK_ACCESS_COLOR_ATTACHMENT_READ_BIT | VK_ACCESS_COLOR_ATTACHMENT_WRITE_BIT;
    dependency.dependencyFlags = VK_DEPENDENCY_BY_REGION_BIT;
    VkRenderPassCreateInfo info{};
    info.sType = VK_STRUCTURE_TYPE_RENDER_PASS_CREATE_INFO;
    info.attachmentCount = info.subpassCount = info.dependencyCount = 1;
    info.pAttachments = &color;
    info.pSubpasses = &subpass;
    info.pDependencies = &dependency;
    if (createDeviceObject(device, info, pass_, vkCreateRenderPass) != VK_SUCCESS) return false;

    const auto extent = targets.worldExtent();
    VkFramebufferCreateInfo buffer{};
    buffer.sType = VK_STRUCTURE_TYPE_FRAMEBUFFER_CREATE_INFO;
    buffer.renderPass = pass_;
    buffer.attachmentCount = buffer.layers = 1;
    buffer.width = extent.width;
    buffer.height = extent.height;
    const VkImageView hdr = targets.hdrView();
    const auto views = targets.linearHdr() ? std::span<const VkImageView>{&hdr, 1} : swap.views();
    buffers_.resize(views.size());
    for (std::size_t i = 0; i < views.size(); ++i) {
        buffer.pAttachments = &views[i];
        if (createDeviceObject(device, buffer, buffers_[i], vkCreateFramebuffer) != VK_SUCCESS) return false;
    }
    return targets.createOcclusionPasses(context, format) &&
        createFullscreenPipeline({context, pass_, extent, counters}, FullscreenPass::Gtao, binding_, layout_, pipeline_);
}

void GtaoPass::prepare(VulkanDeviceContext& context, VulkanRenderTargets& targets, const VulkanSwapchain& swap,
                       PipelineBuildCounters& counters, const RenderFrameInfo& frame) {
    const auto requested = postProcessPlan(frame).gtao;
    if (requested > 0 && !attempted_) {
        if (!create(context, targets, swap, counters)) {
            destroy(context.device());
            core::logWarning("render", "GTAO unavailable for this swapchain, retaining world lighting");
        }
        attempted_ = true;
    }
    strength_ = pipeline_ ? requested : 0;
}

void GtaoPass::record(VkCommandBuffer cmd, std::uint32_t image, const VulkanRenderTargets& targets,
                      VkRenderPassBeginInfo world, const RenderCamera3D& camera) const {
    if (!active()) return;
    vkCmdEndRenderPass(cmd);
    depthBarrier(cmd, targets.depth(), true);
    world.clearValueCount = 0;
    world.pClearValues = nullptr;
    auto composite = world;
    composite.renderPass = pass_;
    composite.framebuffer = buffers_[targets.linearHdr() ? 0 : image];
    vkCmdBeginRenderPass(cmd, &composite, VK_SUBPASS_CONTENTS_INLINE);
    const auto extent = world.renderArea.extent;
    const auto p = cameraProjection(camera, extent.width, extent.height);
    const std::array<float, 6> settings{p.horizontalRayScale, p.verticalRayScale,
        p.nearPlane, p.farPlane, strength_, encoded_ ? 1.0F : 0.0F};
    vkCmdBindPipeline(cmd, VK_PIPELINE_BIND_POINT_GRAPHICS, pipeline_);
    vkCmdBindDescriptorSets(cmd, VK_PIPELINE_BIND_POINT_GRAPHICS, layout_, 0, 1, &set_, 0, nullptr);
    vkCmdPushConstants(cmd, layout_, VK_SHADER_STAGE_FRAGMENT_BIT, 0, sizeof(settings), settings.data());
    vkCmdDraw(cmd, 3, 1, 0, 0);
    vkCmdEndRenderPass(cmd);
    depthBarrier(cmd, targets.depth(), false);
    world.renderPass = targets.occlusionResume();
    vkCmdBeginRenderPass(cmd, &world, VK_SUBPASS_CONTENTS_INLINE);
}

void GtaoPass::destroy(VkDevice device) {
    vkDestroyPipeline(device, pipeline_, nullptr);
    vkDestroyPipelineLayout(device, layout_, nullptr);
    for (auto buffer : buffers_) vkDestroyFramebuffer(device, buffer, nullptr);
    buffers_.clear();
    vkDestroyRenderPass(device, pass_, nullptr);
    vkDestroyDescriptorPool(device, pool_, nullptr);
    vkDestroyDescriptorSetLayout(device, binding_, nullptr);
    vkDestroySampler(device, sampler_, nullptr);
    pipeline_ = VK_NULL_HANDLE;
    layout_ = VK_NULL_HANDLE;
    pass_ = VK_NULL_HANDLE;
    set_ = VK_NULL_HANDLE;
    pool_ = VK_NULL_HANDLE;
    binding_ = VK_NULL_HANDLE;
    sampler_ = VK_NULL_HANDLE;
    strength_ = 0;
    attempted_ = false;
}
} // namespace novacore::render::detail
#endif
