#include "HdrResolvePass.hpp"

#if NOVACORE_HAS_VULKAN && NOVACORE_HAS_SDL3
#include "HdrResolvePlan.hpp"
#include "../../vulkan/resources/CreateDeviceObject.hpp"
#include "../../vulkan/resources/VulkanMemoryType.hpp"
#include "../../vulkan/VulkanObjectHandle.hpp"

namespace novacore::render::detail {

bool HdrResolvePass::create(VulkanDeviceContext& context, PipelineBuildTarget display,
                            VkFormat swapchainFormat, VkExtent2D world) {
    unorm_ = swapchainFormat == VK_FORMAT_B8G8R8A8_UNORM || swapchainFormat == VK_FORMAT_R8G8B8A8_UNORM;
    if (!unorm_ && swapchainFormat != VK_FORMAT_B8G8R8A8_SRGB && swapchainFormat != VK_FORMAT_R8G8B8A8_SRGB)
        return false;
    scaled_ = display.swapchainExtent.width != world.width || display.swapchainExtent.height != world.height;
    return createImage(context, world) && createBinding(context.device()) &&
           createFullscreenPipeline(display, FullscreenPass::HdrResolve, binding_, layout_, pipeline_);
}

bool HdrResolvePass::createImage(VulkanDeviceContext& context, VkExtent2D extent) {
    constexpr VkFormatFeatureFlags required = VK_FORMAT_FEATURE_COLOR_ATTACHMENT_BIT |
        VK_FORMAT_FEATURE_COLOR_ATTACHMENT_BLEND_BIT | VK_FORMAT_FEATURE_SAMPLED_IMAGE_BIT |
        VK_FORMAT_FEATURE_SAMPLED_IMAGE_FILTER_LINEAR_BIT |
        VK_FORMAT_FEATURE_TRANSFER_SRC_BIT | VK_FORMAT_FEATURE_TRANSFER_DST_BIT;
    VkFormatProperties props{};
    const auto physical = context.physicalDevice();
    const auto device = context.device();
    vkGetPhysicalDeviceFormatProperties(physical, format, &props);
    if ((props.optimalTilingFeatures & required) != required) return false;

    VkImageCreateInfo image{};
    image.sType = VK_STRUCTURE_TYPE_IMAGE_CREATE_INFO;
    image.imageType = VK_IMAGE_TYPE_2D;
    image.format = format;
    image.extent = {extent.width, extent.height, 1};
    image.mipLevels = image.arrayLayers = 1;
    image.samples = VK_SAMPLE_COUNT_1_BIT;
    image.tiling = VK_IMAGE_TILING_OPTIMAL;
    image.usage = VK_IMAGE_USAGE_COLOR_ATTACHMENT_BIT | VK_IMAGE_USAGE_SAMPLED_BIT |
                  VK_IMAGE_USAGE_TRANSFER_SRC_BIT | VK_IMAGE_USAGE_TRANSFER_DST_BIT;
    VkImageFormatProperties support{};
    if (vkGetPhysicalDeviceImageFormatProperties(physical, format, image.imageType, image.tiling,
            image.usage, 0, &support) != VK_SUCCESS || support.maxExtent.width < extent.width ||
        support.maxExtent.height < extent.height || !(support.sampleCounts & image.samples)) return false;
    if (createDeviceObject(device, image, image_, vkCreateImage) != VK_SUCCESS) return false;
    context.setObjectName(vulkanObjectHandle(image_), VK_OBJECT_TYPE_IMAGE, "NovaCore linear scene color");

    VkMemoryRequirements requirements{};
    vkGetImageMemoryRequirements(device, image_, &requirements);
    const auto type = findVulkanMemoryType(physical, requirements.memoryTypeBits, VK_MEMORY_PROPERTY_DEVICE_LOCAL_BIT);
    if (!type) return false;
    VkMemoryAllocateInfo memory{};
    memory.sType = VK_STRUCTURE_TYPE_MEMORY_ALLOCATE_INFO;
    memory.allocationSize = requirements.size;
    memory.memoryTypeIndex = *type;
    if (createDeviceObject(device, memory, memory_, vkAllocateMemory) != VK_SUCCESS ||
        vkBindImageMemory(device, image_, memory_, 0) != VK_SUCCESS) return false;

    VkImageViewCreateInfo view{};
    view.sType = VK_STRUCTURE_TYPE_IMAGE_VIEW_CREATE_INFO;
    view.image = image_;
    view.viewType = VK_IMAGE_VIEW_TYPE_2D;
    view.format = image.format;
    view.subresourceRange = {VK_IMAGE_ASPECT_COLOR_BIT, 0, 1, 0, 1};
    return createDeviceObject(device, view, view_, vkCreateImageView) == VK_SUCCESS;
}

bool HdrResolvePass::createBinding(VkDevice device) {
    VkSamplerCreateInfo sampler{};
    sampler.sType = VK_STRUCTURE_TYPE_SAMPLER_CREATE_INFO;
    sampler.magFilter = sampler.minFilter = VK_FILTER_LINEAR;
    sampler.addressModeU = sampler.addressModeV = sampler.addressModeW = VK_SAMPLER_ADDRESS_MODE_CLAMP_TO_EDGE;
    if (createDeviceObject(device, sampler, sampler_, vkCreateSampler) != VK_SUCCESS) return false;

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
    VkDescriptorSetAllocateInfo alloc{};
    alloc.sType = VK_STRUCTURE_TYPE_DESCRIPTOR_SET_ALLOCATE_INFO;
    alloc.descriptorPool = pool_;
    alloc.descriptorSetCount = 1;
    alloc.pSetLayouts = &binding_;
    if (vkAllocateDescriptorSets(device, &alloc, &set_) != VK_SUCCESS) return false;
    VkDescriptorImageInfo source{sampler_, view_, VK_IMAGE_LAYOUT_SHADER_READ_ONLY_OPTIMAL};
    VkWriteDescriptorSet update{};
    update.sType = VK_STRUCTURE_TYPE_WRITE_DESCRIPTOR_SET;
    update.dstSet = set_;
    update.descriptorType = slot.descriptorType;
    update.descriptorCount = 1;
    update.pImageInfo = &source;
    vkUpdateDescriptorSets(device, 1, &update, 0, nullptr);
    return true;
}

void HdrResolvePass::prepare(VulkanDeviceContext& context, PipelineBuildTarget display, VkExtent2D extent,
                             const RenderFrameInfo& frame, float strength, float threshold) {
    bloomFlags_ = hdrBloomFlags(strength, threshold);
    detail_ = std::isfinite(frame.detailRecovery)
        ? static_cast<std::uint32_t>(std::clamp(frame.detailRecovery, 0.F, 1.F) * 255.F + 0.5F) : 0U;
    adaptive_.prepare(context, display, extent, view_, sampler_, frame, bloomFlags_);
}

void HdrResolvePass::record(VkCommandBuffer cmd, VkRenderPassBeginInfo& begin, bool inspection) {
    vkCmdEndRenderPass(cmd);
    VkImageMemoryBarrier barrier{};
    barrier.sType = VK_STRUCTURE_TYPE_IMAGE_MEMORY_BARRIER;
    barrier.image = image_;
    barrier.subresourceRange = {VK_IMAGE_ASPECT_COLOR_BIT, 0, 1, 0, 1};
    barrier.oldLayout = VK_IMAGE_LAYOUT_COLOR_ATTACHMENT_OPTIMAL;
    barrier.newLayout = VK_IMAGE_LAYOUT_SHADER_READ_ONLY_OPTIMAL;
    barrier.srcQueueFamilyIndex = barrier.dstQueueFamilyIndex = VK_QUEUE_FAMILY_IGNORED;
    barrier.srcAccessMask = VK_ACCESS_COLOR_ATTACHMENT_WRITE_BIT;
    barrier.dstAccessMask = VK_ACCESS_SHADER_READ_BIT;
    vkCmdPipelineBarrier(cmd, VK_PIPELINE_STAGE_COLOR_ATTACHMENT_OUTPUT_BIT,
                         VK_PIPELINE_STAGE_FRAGMENT_SHADER_BIT, 0, 0, nullptr, 0, nullptr, 1, &barrier);

    auto settings = hdrResolveSettings(unorm_, inspection, scaled_, detail_);
    if (!inspection) settings.flags |= bloomFlags_;
    if (adaptive_.record(cmd, begin, settings)) return;
    vkCmdBeginRenderPass(cmd, &begin, VK_SUBPASS_CONTENTS_INLINE);
    vkCmdBindPipeline(cmd, VK_PIPELINE_BIND_POINT_GRAPHICS, pipeline_);
    vkCmdBindDescriptorSets(cmd, VK_PIPELINE_BIND_POINT_GRAPHICS, layout_, 0, 1, &set_, 0, nullptr);
    vkCmdPushConstants(cmd, layout_, VK_SHADER_STAGE_FRAGMENT_BIT, 0, sizeof(settings), &settings);
    vkCmdDraw(cmd, 3, 1, 0, 0);
    // Display pass remains open for optional SDR post processing and UI.
}

void HdrResolvePass::destroy(VkDevice device) {
    adaptive_.destroy(device);
    bloomFlags_ = 0;
    vkDestroyPipeline(device, pipeline_, nullptr);
    vkDestroyPipelineLayout(device, layout_, nullptr);
    vkDestroyDescriptorPool(device, pool_, nullptr);
    vkDestroyDescriptorSetLayout(device, binding_, nullptr);
    vkDestroySampler(device, sampler_, nullptr);
    vkDestroyImageView(device, view_, nullptr);
    vkDestroyImage(device, image_, nullptr);
    vkFreeMemory(device, memory_, nullptr);
    pipeline_ = VK_NULL_HANDLE;
    layout_ = VK_NULL_HANDLE;
    pool_ = VK_NULL_HANDLE;
    set_ = VK_NULL_HANDLE;
    binding_ = VK_NULL_HANDLE;
    sampler_ = VK_NULL_HANDLE;
    view_ = VK_NULL_HANDLE;
    image_ = VK_NULL_HANDLE;
    memory_ = VK_NULL_HANDLE;
}
} // namespace novacore::render::detail
#endif
