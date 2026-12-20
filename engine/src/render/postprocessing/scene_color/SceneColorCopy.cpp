#include "SceneColorCopy.hpp"

#if NOVACORE_HAS_VULKAN && NOVACORE_HAS_SDL3
#include "../../vulkan/resources/CreateDeviceObject.hpp"
#include <algorithm>
#include <array>
#include <cmath>

namespace novacore::render {
namespace {
VkImageMemoryBarrier barrier(VkImage image, VkImageLayout from, VkImageLayout to,
                             VkAccessFlags src, VkAccessFlags dst) {
    VkImageMemoryBarrier b{};
    b.sType = VK_STRUCTURE_TYPE_IMAGE_MEMORY_BARRIER;
    b.image = image;
    b.oldLayout = from;
    b.newLayout = to;
    b.srcAccessMask = src;
    b.dstAccessMask = dst;
    b.srcQueueFamilyIndex = b.dstQueueFamilyIndex = VK_QUEUE_FAMILY_IGNORED;
    b.subresourceRange = {VK_IMAGE_ASPECT_COLOR_BIT, 0, 1, 0, 1};
    return b;
}
}

bool SceneColorCopy::supports(VkPhysicalDevice physical, VkFormat format, bool fullResolution) {
    if (format != VK_FORMAT_B8G8R8A8_UNORM && format != VK_FORMAT_R8G8B8A8_UNORM &&
        format != VK_FORMAT_B8G8R8A8_SRGB && format != VK_FORMAT_R8G8B8A8_SRGB) return false;
    VkFormatProperties properties{};
    vkGetPhysicalDeviceFormatProperties(physical, format, &properties);
    VkFormatFeatureFlags required = VK_FORMAT_FEATURE_SAMPLED_IMAGE_BIT |
        VK_FORMAT_FEATURE_SAMPLED_IMAGE_FILTER_LINEAR_BIT;
    if (!fullResolution) {
        required |= VK_FORMAT_FEATURE_BLIT_SRC_BIT | VK_FORMAT_FEATURE_BLIT_DST_BIT |
                    VK_FORMAT_FEATURE_COLOR_ATTACHMENT_BLEND_BIT;
    }
    return (properties.optimalTilingFeatures & required) == required;
}

bool SceneColorCopy::create(VkPhysicalDevice physical, VkDevice device, VkFormat format, VkExtent2D extent,
                            std::uint32_t frameSlots, bool fullResolution) {
    if (!supports(physical, format, fullResolution)) return false;
    fullExtent_ = extent;
    fullResolution_ = fullResolution;
    sampleExtent_ = fullResolution ? extent : VkExtent2D{std::max(1U, (extent.width + 3) / 4), std::max(1U, (extent.height + 3) / 4)};
    displayEncoded_ = format == VK_FORMAT_B8G8R8A8_UNORM || format == VK_FORMAT_R8G8B8A8_UNORM;

    VkDescriptorSetLayoutBinding binding{0, VK_DESCRIPTOR_TYPE_COMBINED_IMAGE_SAMPLER, 1, VK_SHADER_STAGE_FRAGMENT_BIT, nullptr};
    VkDescriptorSetLayoutCreateInfo layout{};
    layout.sType = VK_STRUCTURE_TYPE_DESCRIPTOR_SET_LAYOUT_CREATE_INFO;
    layout.bindingCount = 1;
    layout.pBindings = &binding;
    if (detail::createDeviceObject(device, layout, descriptorLayout_, vkCreateDescriptorSetLayout) != VK_SUCCESS) return false;
    VkDescriptorPoolSize capacity{binding.descriptorType, frameSlots};
    VkDescriptorPoolCreateInfo pool{};
    pool.sType = VK_STRUCTURE_TYPE_DESCRIPTOR_POOL_CREATE_INFO;
    pool.maxSets = frameSlots;
    pool.poolSizeCount = 1;
    pool.pPoolSizes = &capacity;
    if (detail::createDeviceObject(device, pool, descriptorPool_, vkCreateDescriptorPool) != VK_SUCCESS) return false;
    VkSamplerCreateInfo sampler{};
    sampler.sType = VK_STRUCTURE_TYPE_SAMPLER_CREATE_INFO;
    sampler.magFilter = sampler.minFilter = VK_FILTER_LINEAR;
    sampler.addressModeU = sampler.addressModeV = sampler.addressModeW = VK_SAMPLER_ADDRESS_MODE_CLAMP_TO_EDGE;
    if (detail::createDeviceObject(device, sampler, sampler_, vkCreateSampler) != VK_SUCCESS) return false;
    VkPhysicalDeviceMemoryProperties memoryTypes{};
    vkGetPhysicalDeviceMemoryProperties(physical, &memoryTypes);
    slots_.resize(frameSlots);
    for (auto& slot : slots_) {
        VkImageCreateInfo image{};
        image.sType = VK_STRUCTURE_TYPE_IMAGE_CREATE_INFO;
        image.imageType = VK_IMAGE_TYPE_2D;
        image.format = format;
        image.extent = {sampleExtent_.width, sampleExtent_.height, 1};
        image.mipLevels = image.arrayLayers = 1;
        image.samples = VK_SAMPLE_COUNT_1_BIT;
        image.usage = VK_IMAGE_USAGE_TRANSFER_DST_BIT | VK_IMAGE_USAGE_SAMPLED_BIT;
        if (detail::createDeviceObject(device, image, slot.image, vkCreateImage) != VK_SUCCESS) return false;
        VkMemoryRequirements requirements{};
        vkGetImageMemoryRequirements(device, slot.image, &requirements);
        VkMemoryAllocateInfo memory{};
        memory.sType = VK_STRUCTURE_TYPE_MEMORY_ALLOCATE_INFO;
        memory.allocationSize = requirements.size;
        for (; memory.memoryTypeIndex < memoryTypes.memoryTypeCount; ++memory.memoryTypeIndex) {
            if ((requirements.memoryTypeBits & (1U << memory.memoryTypeIndex)) &&
                (memoryTypes.memoryTypes[memory.memoryTypeIndex].propertyFlags & VK_MEMORY_PROPERTY_DEVICE_LOCAL_BIT)) break;
        }
        if (memory.memoryTypeIndex == memoryTypes.memoryTypeCount ||
            detail::createDeviceObject(device, memory, slot.memory, vkAllocateMemory) != VK_SUCCESS ||
            vkBindImageMemory(device, slot.image, slot.memory, 0) != VK_SUCCESS) return false;
        VkImageViewCreateInfo view{};
        view.sType = VK_STRUCTURE_TYPE_IMAGE_VIEW_CREATE_INFO;
        view.image = slot.image;
        view.viewType = VK_IMAGE_VIEW_TYPE_2D;
        view.format = format;
        view.subresourceRange = {VK_IMAGE_ASPECT_COLOR_BIT, 0, 1, 0, 1};
        if (detail::createDeviceObject(device, view, slot.view, vkCreateImageView) != VK_SUCCESS) return false;
        VkDescriptorSetAllocateInfo allocate{};
        allocate.sType = VK_STRUCTURE_TYPE_DESCRIPTOR_SET_ALLOCATE_INFO;
        allocate.descriptorPool = descriptorPool_;
        allocate.descriptorSetCount = 1;
        allocate.pSetLayouts = &descriptorLayout_;
        if (vkAllocateDescriptorSets(device, &allocate, &slot.descriptor) != VK_SUCCESS) return false;
        VkDescriptorImageInfo sample{sampler_, slot.view, VK_IMAGE_LAYOUT_SHADER_READ_ONLY_OPTIMAL};
        VkWriteDescriptorSet write{};
        write.sType = VK_STRUCTURE_TYPE_WRITE_DESCRIPTOR_SET;
        write.dstSet = slot.descriptor;
        write.descriptorCount = 1;
        write.descriptorType = binding.descriptorType;
        write.pImageInfo = &sample;
        vkUpdateDescriptorSets(device, 1, &write, 0, nullptr);
    }
    return true;
}

void SceneColorCopy::capture(VkCommandBuffer cmd, std::uint32_t slot, VkImage source, VkImageLayout sourceLayout) const {
    const auto image = slots_[slot].image;
    const std::array before{
        barrier(source, sourceLayout, VK_IMAGE_LAYOUT_TRANSFER_SRC_OPTIMAL,
                VK_ACCESS_COLOR_ATTACHMENT_WRITE_BIT, VK_ACCESS_TRANSFER_READ_BIT),
        barrier(image, VK_IMAGE_LAYOUT_UNDEFINED, VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL, 0, VK_ACCESS_TRANSFER_WRITE_BIT)};
    vkCmdPipelineBarrier(cmd, VK_PIPELINE_STAGE_COLOR_ATTACHMENT_OUTPUT_BIT, VK_PIPELINE_STAGE_TRANSFER_BIT,
                         0, 0, nullptr, 0, nullptr, 2, before.data());
    if (fullResolution_) {
        VkImageCopy copy{};
        copy.srcSubresource = copy.dstSubresource = {VK_IMAGE_ASPECT_COLOR_BIT, 0, 0, 1};
        copy.extent = {fullExtent_.width, fullExtent_.height, 1};
        vkCmdCopyImage(cmd, source, VK_IMAGE_LAYOUT_TRANSFER_SRC_OPTIMAL, image,
                       VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL, 1, &copy);
    } else {
        VkImageBlit blit{};
        blit.srcSubresource = blit.dstSubresource = {VK_IMAGE_ASPECT_COLOR_BIT, 0, 0, 1};
        blit.srcOffsets[1] = {static_cast<int>(fullExtent_.width), static_cast<int>(fullExtent_.height), 1};
        blit.dstOffsets[1] = {static_cast<int>(sampleExtent_.width), static_cast<int>(sampleExtent_.height), 1};
        vkCmdBlitImage(cmd, source, VK_IMAGE_LAYOUT_TRANSFER_SRC_OPTIMAL, image, VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL,
                       1, &blit, VK_FILTER_LINEAR);
    }
    const std::array after{
        barrier(source, VK_IMAGE_LAYOUT_TRANSFER_SRC_OPTIMAL, VK_IMAGE_LAYOUT_COLOR_ATTACHMENT_OPTIMAL,
                VK_ACCESS_TRANSFER_READ_BIT, VK_ACCESS_COLOR_ATTACHMENT_READ_BIT | VK_ACCESS_COLOR_ATTACHMENT_WRITE_BIT),
        barrier(image, VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL, VK_IMAGE_LAYOUT_SHADER_READ_ONLY_OPTIMAL,
                VK_ACCESS_TRANSFER_WRITE_BIT, VK_ACCESS_SHADER_READ_BIT)};
    vkCmdPipelineBarrier(cmd, VK_PIPELINE_STAGE_TRANSFER_BIT, VK_PIPELINE_STAGE_COLOR_ATTACHMENT_OUTPUT_BIT |
                         VK_PIPELINE_STAGE_FRAGMENT_SHADER_BIT, 0, 0, nullptr, 0, nullptr, 2, after.data());
}

void SceneColorCopy::composite(VkCommandBuffer cmd, std::uint32_t slot, VkPipeline pipeline, VkPipelineLayout layout,
                            float intensity, float threshold) const {
    vkCmdBindPipeline(cmd, VK_PIPELINE_BIND_POINT_GRAPHICS, pipeline);
    vkCmdBindDescriptorSets(cmd, VK_PIPELINE_BIND_POINT_GRAPHICS, layout, 0, 1, &slots_[slot].descriptor, 0, nullptr);
    // SRGB textures are decoded by the sampler. With UNORM output the scene
    // shader already applied the display curve. Convert the cutoff once per draw.
    const float cutoff = !displayEncoded_ ? threshold :
        threshold <= 0.0031308F ? 12.92F * threshold : 1.055F * std::pow(threshold, 1.0F / 2.4F) - 0.055F;
    const std::array params = fullResolution_
        ? std::array{displayEncoded_ ? 1.0F : 0.0F, intensity}
        : std::array{intensity, cutoff};
    vkCmdPushConstants(cmd, layout, VK_SHADER_STAGE_FRAGMENT_BIT, 0, sizeof(params), params.data());
    vkCmdDraw(cmd, 3, 1, 0, 0);
}

void SceneColorCopy::destroy(VkDevice device) {
    vkDestroyDescriptorPool(device, descriptorPool_, nullptr);
    for (const auto& slot : slots_) {
        vkDestroyImageView(device, slot.view, nullptr);
        vkDestroyImage(device, slot.image, nullptr);
        vkFreeMemory(device, slot.memory, nullptr);
    }
    vkDestroySampler(device, sampler_, nullptr);
    vkDestroyDescriptorSetLayout(device, descriptorLayout_, nullptr);
    *this = {};
}
} // namespace novacore::render
#endif
