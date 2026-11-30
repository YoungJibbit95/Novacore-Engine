#include "VulkanBufferOperations.hpp"
#include "TransferCompletion.hpp"

#if NOVACORE_HAS_VULKAN && NOVACORE_HAS_SDL3
#include "../device/VulkanDeviceContext.hpp"
#include "../VulkanObjectHandle.hpp"
#include "VulkanMemoryType.hpp"
#include "../../VulkanDiagnostics.hpp"
#include "novacore/core/Log.hpp"

#include <cstddef>
#include <cstring>
#include <optional>
#include <cstdio>
#include <exception>

namespace novacore::render::detail {
void destroyGpuBuffer(VulkanDeviceContext& deviceContext, GpuBuffer& buffer) {
    if (buffer.persistentMapping != nullptr) {
        vkUnmapMemory(deviceContext.device(), buffer.memory);
        buffer.persistentMapping = nullptr;
    }
    if (buffer.buffer != VK_NULL_HANDLE) {
        vkDestroyBuffer(deviceContext.device(), buffer.buffer, nullptr);
        buffer.buffer = VK_NULL_HANDLE;
    }
    if (buffer.memory != VK_NULL_HANDLE) {
        vkFreeMemory(deviceContext.device(), buffer.memory, nullptr);
        buffer.memory = VK_NULL_HANDLE;
    }
    buffer.size = 0;
    buffer.allocationBytes = 0;
}

[[nodiscard]] bool createGpuBuffer(VulkanDeviceContext& deviceContext, 
    VkDeviceSize size,
    VkBufferUsageFlags usage,
    VkMemoryPropertyFlags properties,
    GpuBuffer& outBuffer,
    VkDeviceSize allocationLimit) {
    if (size == 0) {
        core::logWarning("render", "Refusing to create zero-byte Vulkan buffer");
        return false;
    }

    VkBufferCreateInfo bufferInfo{};
    bufferInfo.sType = VK_STRUCTURE_TYPE_BUFFER_CREATE_INFO;
    bufferInfo.size = size;
    bufferInfo.usage = usage;
    bufferInfo.sharingMode = VK_SHARING_MODE_EXCLUSIVE;

    if (!vkOk(vkCreateBuffer(deviceContext.device(), &bufferInfo, nullptr, &outBuffer.buffer), "vkCreateBuffer")) {
        return false;
    }
    deviceContext.setObjectName(vulkanObjectHandle(outBuffer.buffer), VK_OBJECT_TYPE_BUFFER, "NovaCore GPU Buffer");

    VkMemoryRequirements memoryRequirements{};
    vkGetBufferMemoryRequirements(deviceContext.device(), outBuffer.buffer, &memoryRequirements);
    if (memoryRequirements.size > allocationLimit) {
        destroyGpuBuffer(deviceContext, outBuffer);
        return false;
    }
    const auto memoryType = detail::findVulkanMemoryType(deviceContext.physicalDevice(), memoryRequirements.memoryTypeBits, properties);
    if (!memoryType.has_value()) {
        core::logWarning("render", "No suitable memory type for Vulkan buffer");
        destroyGpuBuffer(deviceContext, outBuffer);
        return false;
    }

    VkMemoryAllocateInfo allocateInfo{};
    allocateInfo.sType = VK_STRUCTURE_TYPE_MEMORY_ALLOCATE_INFO;
    allocateInfo.allocationSize = memoryRequirements.size;
    allocateInfo.memoryTypeIndex = *memoryType;

    if (!vkOk(vkAllocateMemory(deviceContext.device(), &allocateInfo, nullptr, &outBuffer.memory), "vkAllocateMemory(buffer)")) {
        destroyGpuBuffer(deviceContext, outBuffer);
        return false;
    }
    deviceContext.setObjectName(vulkanObjectHandle(outBuffer.memory), VK_OBJECT_TYPE_DEVICE_MEMORY, "NovaCore GPU Buffer Memory");
    if (!vkOk(vkBindBufferMemory(deviceContext.device(), outBuffer.buffer, outBuffer.memory, 0), "vkBindBufferMemory")) {
        destroyGpuBuffer(deviceContext, outBuffer);
        return false;
    }

    outBuffer.size = size;
    outBuffer.allocationBytes = memoryRequirements.size;
    return true;
}

[[nodiscard]] bool writeHostVisibleGpuBuffer(VulkanDeviceContext& deviceContext, const void* data, VkDeviceSize size, const GpuBuffer& buffer) {
    void* mapped = nullptr;
    if (!vkOk(vkMapMemory(deviceContext.device(), buffer.memory, 0, size, 0, &mapped), "vkMapMemory")) {
        return false;
    }

    std::memcpy(mapped, data, static_cast<std::size_t>(size));
    vkUnmapMemory(deviceContext.device(), buffer.memory);
    return true;
}

namespace {
[[nodiscard]] std::optional<VkCommandBuffer> beginSingleTimeCommands(VulkanDeviceContext& deviceContext, VkCommandPool commandPool) {
    VkCommandBufferAllocateInfo allocateInfo{};
    allocateInfo.sType = VK_STRUCTURE_TYPE_COMMAND_BUFFER_ALLOCATE_INFO;
    allocateInfo.level = VK_COMMAND_BUFFER_LEVEL_PRIMARY;
    allocateInfo.commandPool = commandPool;
    allocateInfo.commandBufferCount = 1;

    VkCommandBuffer commandBuffer = VK_NULL_HANDLE;
    if (!vkOk(vkAllocateCommandBuffers(deviceContext.device(), &allocateInfo, &commandBuffer), "vkAllocateCommandBuffers(singleTime)")) {
        return std::nullopt;
    }

    VkCommandBufferBeginInfo beginInfo{};
    beginInfo.sType = VK_STRUCTURE_TYPE_COMMAND_BUFFER_BEGIN_INFO;
    beginInfo.flags = VK_COMMAND_BUFFER_USAGE_ONE_TIME_SUBMIT_BIT;
    if (!vkOk(vkBeginCommandBuffer(commandBuffer, &beginInfo), "vkBeginCommandBuffer(singleTime)")) {
        vkFreeCommandBuffers(deviceContext.device(), commandPool, 1, &commandBuffer);
        return std::nullopt;
    }
    return commandBuffer;
}

[[nodiscard]] bool endSingleTimeCommands(VulkanDeviceContext& deviceContext, VkCommandPool commandPool, VkCommandBuffer commandBuffer) {
    if (!vkOk(vkEndCommandBuffer(commandBuffer), "vkEndCommandBuffer(singleTime)")) {
        vkFreeCommandBuffers(deviceContext.device(), commandPool, 1, &commandBuffer);
        return false;
    }

    VkSubmitInfo submitInfo{};
    submitInfo.sType = VK_STRUCTURE_TYPE_SUBMIT_INFO;
    submitInfo.commandBufferCount = 1;
    submitInfo.pCommandBuffers = &commandBuffer;

    // The renderer serializes all access to this borrowed graphics queue and
    // command pool on its render thread. Do not move this path to a worker.
    const auto submission = vkQueueSubmit(deviceContext.graphicsQueue(), 1, &submitInfo, VK_NULL_HANDLE);
    if (!vkOk(submission, "vkQueueSubmit(singleTime)")) {
        vkFreeCommandBuffers(deviceContext.device(), commandPool, 1, &commandBuffer);
        return false;
    }

    const auto completion = confirmTransfer([&] {
        const auto result = vkQueueWaitIdle(deviceContext.graphicsQueue());
        if (result == VK_SUCCESS) return TransferResult::Complete;
        (void)vkOk(result, "vkQueueWaitIdle(singleTime)");
        return result == VK_ERROR_DEVICE_LOST ? TransferResult::DeviceLost : TransferResult::Unconfirmed;
    });
    if (completion == TransferResult::Unconfirmed) {
        // Match the material upload terminal policy. Unwinding would allow
        // the caller to destroy staging and destination while still pending.
        std::fputs("Fatal: buffer transfer completion unconfirmed; retaining resources and terminating.\n", stderr);
        std::terminate();
    }
    vkFreeCommandBuffers(deviceContext.device(), commandPool, 1, &commandBuffer);
    return completion == TransferResult::Complete;
}

[[nodiscard]] bool copyBuffer(VulkanDeviceContext& deviceContext, VkCommandPool commandPool, VkBuffer source, VkBuffer destination, VkDeviceSize size, bool computeInput) {
    const auto commandBuffer = beginSingleTimeCommands(deviceContext, commandPool);
    if (!commandBuffer.has_value()) {
        return false;
    }

    VkBufferCopy copyRegion{};
    copyRegion.size = size;
    vkCmdCopyBuffer(*commandBuffer, source, destination, 1, &copyRegion);
    if (computeInput) {
        VkBufferMemoryBarrier barrier{};
        barrier.sType = VK_STRUCTURE_TYPE_BUFFER_MEMORY_BARRIER;
        barrier.srcAccessMask = VK_ACCESS_TRANSFER_WRITE_BIT;
        barrier.dstAccessMask = VK_ACCESS_SHADER_READ_BIT;
        barrier.srcQueueFamilyIndex = VK_QUEUE_FAMILY_IGNORED;
        barrier.dstQueueFamilyIndex = VK_QUEUE_FAMILY_IGNORED;
        barrier.buffer = destination;
        barrier.size = size;
        vkCmdPipelineBarrier(*commandBuffer, VK_PIPELINE_STAGE_TRANSFER_BIT, VK_PIPELINE_STAGE_COMPUTE_SHADER_BIT,
                             0, 0, nullptr, 1, &barrier, 0, nullptr);
    }
    return endSingleTimeCommands(deviceContext, commandPool, *commandBuffer);
}
} // namespace

[[nodiscard]] bool uploadDeviceLocalGpuBuffer(VulkanDeviceContext& deviceContext, VkCommandPool commandPool, 
    const void* data,
    VkDeviceSize size,
    VkBufferUsageFlags finalUsage,
    GpuBuffer& outBuffer,
    VkDeviceSize allocationLimit) {
    GpuBuffer staging{};
    if (!createGpuBuffer(deviceContext, 
            size,
            VK_BUFFER_USAGE_TRANSFER_SRC_BIT,
            VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT | VK_MEMORY_PROPERTY_HOST_COHERENT_BIT,
            staging)) {
        return false;
    }

    if (!writeHostVisibleGpuBuffer(deviceContext, data, size, staging)) {
        destroyGpuBuffer(deviceContext, staging);
        return false;
    }

    if (!createGpuBuffer(deviceContext, 
            size,
            finalUsage | VK_BUFFER_USAGE_TRANSFER_DST_BIT,
            VK_MEMORY_PROPERTY_DEVICE_LOCAL_BIT,
            outBuffer, allocationLimit)) {
        destroyGpuBuffer(deviceContext, staging);
        return false;
    }

    const bool copied = copyBuffer(deviceContext, commandPool, staging.buffer, outBuffer.buffer, size,
                                   (finalUsage & VK_BUFFER_USAGE_STORAGE_BUFFER_BIT) != 0);
    destroyGpuBuffer(deviceContext, staging);
    if (!copied) {
        destroyGpuBuffer(deviceContext, outBuffer);
        return false;
    }
    return true;
}
} // namespace novacore::render::detail
#endif
