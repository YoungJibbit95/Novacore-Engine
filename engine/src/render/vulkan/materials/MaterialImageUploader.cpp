#include "MaterialImageUploader.hpp"

#if NOVACORE_HAS_VULKAN && NOVACORE_HAS_SDL3

#include "novacore/core/Log.hpp"

#include <algorithm>
#include <bit>
#include <cstring>
#include <string>
#include <utility>

namespace novacore::render::detail {

TextureBuffer::~TextureBuffer() {
    if (mapped) {
        vkUnmapMemory(device, memory);
    }
    if (buffer) {
        vkDestroyBuffer(device, buffer, nullptr);
    }
    if (memory) {
        vkFreeMemory(device, memory, nullptr);
    }
}

TextureImage::~TextureImage() {
    if (view) {
        vkDestroyImageView(device, view, nullptr);
    }
    if (image) {
        vkDestroyImage(device, image, nullptr);
    }
    if (memory) {
        vkFreeMemory(device, memory, nullptr);
    }
}

void MaterialImageUploader::initialize(VkPhysicalDevice physicalDevice, VkDevice logicalDevice,
                                      std::uint64_t budgetLimit) {
    physical = physicalDevice;
    device = logicalDevice;
    budget = std::make_shared<MaterialImageBudget>();
    budget->limit = budgetLimit;
}

bool MaterialImageUploader::retirePendingUpload() {
    if (!pendingUpload) {
        return true;
    }
    const auto completion = vkQueueWaitIdle(pendingUpload->queue);
    if (completion != VK_SUCCESS && completion != VK_ERROR_DEVICE_LOST) {
        return false;
    }
    vkFreeCommandBuffers(device, pendingUpload->pool, 1, &pendingUpload->command);
    pendingUpload.reset();
    return true;
}

std::optional<std::uint32_t> MaterialImageUploader::memoryType(std::uint32_t mask, VkMemoryPropertyFlags flags) const {
    VkPhysicalDeviceMemoryProperties properties{};
    vkGetPhysicalDeviceMemoryProperties(physical, &properties);
    for (std::uint32_t i = 0; i < properties.memoryTypeCount; ++i) {
        if ((mask & (1U << i)) && (properties.memoryTypes[i].propertyFlags & flags) == flags) {
            return i;
        }
    }
    return std::nullopt;
}
bool MaterialImageUploader::allocate(const VkMemoryRequirements& requirements, VkMemoryPropertyFlags flags,
                                     VkDeviceMemory& result) {
    const auto type = memoryType(requirements.memoryTypeBits, flags);
    if (!type) {
        return false;
    }
    VkMemoryAllocateInfo info{};
    info.sType = VK_STRUCTURE_TYPE_MEMORY_ALLOCATE_INFO;
    info.allocationSize = requirements.size;
    info.memoryTypeIndex = *type;
    return vkAllocateMemory(device, &info, nullptr, &result) == VK_SUCCESS;
}
std::unique_ptr<TextureBuffer> MaterialImageUploader::buffer(VkDeviceSize size, VkBufferUsageFlags usage) {
    auto result = std::make_unique<TextureBuffer>();
    result->device = device;
    VkBufferCreateInfo info{};
    info.sType = VK_STRUCTURE_TYPE_BUFFER_CREATE_INFO;
    info.size = size;
    info.usage = usage;
    info.sharingMode = VK_SHARING_MODE_EXCLUSIVE;
    if (vkCreateBuffer(device, &info, nullptr, &result->buffer) != VK_SUCCESS) {
        return {};
    }
    VkMemoryRequirements requirements{};
    vkGetBufferMemoryRequirements(device, result->buffer, &requirements);
    if (!allocate(requirements, VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT | VK_MEMORY_PROPERTY_HOST_COHERENT_BIT,
                  result->memory) ||
        vkBindBufferMemory(device, result->buffer, result->memory, 0) != VK_SUCCESS ||
        vkMapMemory(device, result->memory, 0, VK_WHOLE_SIZE, 0, &result->mapped) != VK_SUCCESS) {
        return {};
    }
    return result;
}

bool MaterialImageUploader::supportsFilteredTexture(VkFormat format, bool generateMips) const {
    VkFormatProperties properties{};
    vkGetPhysicalDeviceFormatProperties(physical, format, &properties);
    auto required = VK_FORMAT_FEATURE_SAMPLED_IMAGE_BIT | VK_FORMAT_FEATURE_SAMPLED_IMAGE_FILTER_LINEAR_BIT;
    if (generateMips) {
        required |= VK_FORMAT_FEATURE_BLIT_SRC_BIT | VK_FORMAT_FEATURE_BLIT_DST_BIT;
    }
    return (properties.optimalTilingFeatures & required) == static_cast<VkFormatFeatureFlags>(required);
}

std::shared_ptr<TextureImage> MaterialImageUploader::uploadPixels(
    std::uint32_t width, std::uint32_t height, std::span<const std::uint8_t> pixels, VkFormat format,
    bool generateMips, VkCommandPool pool, VkQueue queue, VkComponentMapping components,
    std::uint32_t layers, std::uint32_t suppliedMipLevels, std::span<const VkBufferImageCopy> suppliedCopies) {
    if (pendingUpload || !supportsFilteredTexture(format, generateMips)) {
        return {};
    }
    auto result = std::make_shared<TextureImage>();
    result->device = device;
    result->sourceFormat = format;
    result->mipLevels =
        suppliedMipLevels
            ? suppliedMipLevels
            : (generateMips ? static_cast<std::uint32_t>(std::bit_width(std::max(width, height))) : 1);
    result->completeMipChain = generateMips || (width == 1 && height == 1);
    VkImageCreateInfo image{};
    image.sType = VK_STRUCTURE_TYPE_IMAGE_CREATE_INFO;
    image.imageType = VK_IMAGE_TYPE_2D;
    image.flags = layers == 6 ? VkImageCreateFlags{VK_IMAGE_CREATE_CUBE_COMPATIBLE_BIT} : VkImageCreateFlags{0};
    image.format = format;
    image.extent = {width, height, 1};
    image.mipLevels = result->mipLevels;
    image.arrayLayers = layers;
    image.samples = VK_SAMPLE_COUNT_1_BIT;
    image.tiling = VK_IMAGE_TILING_OPTIMAL;
    image.usage = VK_IMAGE_USAGE_TRANSFER_DST_BIT | VK_IMAGE_USAGE_SAMPLED_BIT |
                  (generateMips ? VkImageUsageFlags{VK_IMAGE_USAGE_TRANSFER_SRC_BIT} : VkImageUsageFlags{0});
    image.sharingMode = VK_SHARING_MODE_EXCLUSIVE;
    if (vkCreateImage(device, &image, nullptr, &result->image) != VK_SUCCESS) {
        return {};
    }
    VkMemoryRequirements requirements{};
    vkGetImageMemoryRequirements(device, result->image, &requirements);
    if (!result->allocation.reserve(budget, requirements.size)) {
        core::logWarning("render", "Material image budget rejected " + std::to_string(requirements.size) +
                                       " bytes (used " + std::to_string(budget ? budget->used : 0) + ", limit " +
                                       std::to_string(budget ? budget->limit : 0) + "); explicit texture fallback");
        return {};
    }
    if (!allocate(requirements, VK_MEMORY_PROPERTY_DEVICE_LOCAL_BIT, result->memory) ||
        vkBindImageMemory(device, result->image, result->memory, 0) != VK_SUCCESS) {
        return {};
    }
    auto staging = buffer(pixels.size(), VK_BUFFER_USAGE_TRANSFER_SRC_BIT);
    if (!staging) {
        return {};
    }
    std::memcpy(staging->mapped, pixels.data(), pixels.size());
    VkCommandBufferAllocateInfo allocation{};
    allocation.sType = VK_STRUCTURE_TYPE_COMMAND_BUFFER_ALLOCATE_INFO;
    allocation.commandPool = pool;
    allocation.level = VK_COMMAND_BUFFER_LEVEL_PRIMARY;
    allocation.commandBufferCount = 1;
    VkCommandBuffer command{};
    if (vkAllocateCommandBuffers(device, &allocation, &command) != VK_SUCCESS) {
        return {};
    }
    VkCommandBufferBeginInfo begin{};
    begin.sType = VK_STRUCTURE_TYPE_COMMAND_BUFFER_BEGIN_INFO;
    begin.flags = VK_COMMAND_BUFFER_USAGE_ONE_TIME_SUBMIT_BIT;
    bool success = vkBeginCommandBuffer(command, &begin) == VK_SUCCESS;
    const auto transition = [&](std::uint32_t first, std::uint32_t count, VkImageLayout before, VkImageLayout after,
                                VkAccessFlags sourceAccess, VkAccessFlags targetAccess,
                                VkPipelineStageFlags sourceStage, VkPipelineStageFlags targetStage) {
        VkImageMemoryBarrier barrier{};
        barrier.sType = VK_STRUCTURE_TYPE_IMAGE_MEMORY_BARRIER;
        barrier.srcAccessMask = sourceAccess;
        barrier.dstAccessMask = targetAccess;
        barrier.oldLayout = before;
        barrier.newLayout = after;
        barrier.srcQueueFamilyIndex = VK_QUEUE_FAMILY_IGNORED;
        barrier.dstQueueFamilyIndex = VK_QUEUE_FAMILY_IGNORED;
        barrier.image = result->image;
        barrier.subresourceRange = {VK_IMAGE_ASPECT_COLOR_BIT, first, count, 0, layers};
        vkCmdPipelineBarrier(command, sourceStage, targetStage, 0, 0, nullptr, 0, nullptr, 1, &barrier);
    };
    if (success) {
        transition(0, result->mipLevels, VK_IMAGE_LAYOUT_UNDEFINED, VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL, 0,
                   VK_ACCESS_TRANSFER_WRITE_BIT, VK_PIPELINE_STAGE_TOP_OF_PIPE_BIT, VK_PIPELINE_STAGE_TRANSFER_BIT);
        VkBufferImageCopy copy{};
        copy.imageSubresource = {VK_IMAGE_ASPECT_COLOR_BIT, 0, 0, 1};
        copy.imageExtent = {width, height, 1};
        vkCmdCopyBufferToImage(command, staging->buffer, result->image, VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL,
                               suppliedCopies.empty() ? 1U : static_cast<std::uint32_t>(suppliedCopies.size()),
                               suppliedCopies.empty() ? &copy : suppliedCopies.data());
        auto previousWidth = static_cast<std::int32_t>(width);
        auto previousHeight = static_cast<std::int32_t>(height);
        for (std::uint32_t level = 1; generateMips && level < result->mipLevels; ++level) {
            transition(level - 1, 1, VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL, VK_IMAGE_LAYOUT_TRANSFER_SRC_OPTIMAL,
                       VK_ACCESS_TRANSFER_WRITE_BIT, VK_ACCESS_TRANSFER_READ_BIT, VK_PIPELINE_STAGE_TRANSFER_BIT,
                       VK_PIPELINE_STAGE_TRANSFER_BIT);
            const auto nextWidth = std::max(1, previousWidth / 2);
            const auto nextHeight = std::max(1, previousHeight / 2);
            VkImageBlit blit{};
            blit.srcSubresource = {VK_IMAGE_ASPECT_COLOR_BIT, level - 1, 0, 1};
            blit.srcOffsets[1] = {previousWidth, previousHeight, 1};
            blit.dstSubresource = {VK_IMAGE_ASPECT_COLOR_BIT, level, 0, 1};
            blit.dstOffsets[1] = {nextWidth, nextHeight, 1};
            vkCmdBlitImage(command, result->image, VK_IMAGE_LAYOUT_TRANSFER_SRC_OPTIMAL, result->image,
                           VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL, 1, &blit, VK_FILTER_LINEAR);
            transition(level - 1, 1, VK_IMAGE_LAYOUT_TRANSFER_SRC_OPTIMAL, VK_IMAGE_LAYOUT_SHADER_READ_ONLY_OPTIMAL,
                       VK_ACCESS_TRANSFER_READ_BIT, VK_ACCESS_SHADER_READ_BIT, VK_PIPELINE_STAGE_TRANSFER_BIT,
                       VK_PIPELINE_STAGE_FRAGMENT_SHADER_BIT);
            previousWidth = nextWidth;
            previousHeight = nextHeight;
        }
        transition(generateMips ? result->mipLevels - 1 : 0, generateMips ? 1 : result->mipLevels,
                   VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL, VK_IMAGE_LAYOUT_SHADER_READ_ONLY_OPTIMAL,
                   VK_ACCESS_TRANSFER_WRITE_BIT, VK_ACCESS_SHADER_READ_BIT, VK_PIPELINE_STAGE_TRANSFER_BIT,
                   VK_PIPELINE_STAGE_FRAGMENT_SHADER_BIT);
        success = vkEndCommandBuffer(command) == VK_SUCCESS;
        if (success) {
            VkSubmitInfo submit{};
            submit.sType = VK_STRUCTURE_TYPE_SUBMIT_INFO;
            submit.commandBufferCount = 1;
            submit.pCommandBuffers = &command;
            success = vkQueueSubmit(queue, 1, &submit, VK_NULL_HANDLE) == VK_SUCCESS;
            if (success) {
                const auto completion = vkQueueWaitIdle(queue);
                success = completion == VK_SUCCESS;
                if (!success && completion != VK_ERROR_DEVICE_LOST) {
                    pendingUpload.emplace(PendingTextureUpload{pool, queue, command, std::move(staging), result});
                    core::logWarning("render", "Material upload completion unconfirmed; retaining "
                                               "command/staging/image until queue completion");
                    return {};
                }
            }
        }
    }
    vkFreeCommandBuffers(device, pool, 1, &command);
    if (!success) {
        return {};
    }
    VkImageViewCreateInfo view{};
    view.sType = VK_STRUCTURE_TYPE_IMAGE_VIEW_CREATE_INFO;
    view.image = result->image;
    view.viewType = layers == 6 ? VK_IMAGE_VIEW_TYPE_CUBE : VK_IMAGE_VIEW_TYPE_2D;
    view.format = format;
    view.components = components;
    view.subresourceRange = {VK_IMAGE_ASPECT_COLOR_BIT, 0, result->mipLevels, 0, layers};
    if (vkCreateImageView(device, &view, nullptr, &result->view) != VK_SUCCESS) {
        return {};
    }
    return result;
}

bool MaterialImageUploader::supportsSampledImage(VkFormat format, std::uint32_t size, std::uint32_t levels,
                                                  bool cube) const {
    VkFormatProperties properties{};
    vkGetPhysicalDeviceFormatProperties(physical, format, &properties);
    constexpr auto required =
        VK_FORMAT_FEATURE_SAMPLED_IMAGE_BIT | VK_FORMAT_FEATURE_SAMPLED_IMAGE_FILTER_LINEAR_BIT;
    if ((properties.optimalTilingFeatures & required) != required) {
        return false;
    }
    VkImageFormatProperties image{};
    return vkGetPhysicalDeviceImageFormatProperties(physical, format, VK_IMAGE_TYPE_2D, VK_IMAGE_TILING_OPTIMAL,
                                                    VK_IMAGE_USAGE_TRANSFER_DST_BIT | VK_IMAGE_USAGE_SAMPLED_BIT,
                                                    cube ? VkImageCreateFlags{VK_IMAGE_CREATE_CUBE_COMPATIBLE_BIT}
                                                         : VkImageCreateFlags{0},
                                                    &image) == VK_SUCCESS &&
           image.maxExtent.width >= size && image.maxExtent.height >= size && image.maxMipLevels >= levels &&
           image.maxArrayLayers >= (cube ? 6U : 1U);
}

} // namespace novacore::render::detail

#endif
