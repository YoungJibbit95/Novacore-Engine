#include "VulkanBufferOperations.hpp"

#if NOVACORE_HAS_VULKAN && NOVACORE_HAS_SDL3
#include "../device/VulkanDeviceContext.hpp"
#include "../VulkanObjectHandle.hpp"
#include "VulkanMemoryType.hpp"
#include "TransferCompletion.hpp"
#include "../../VulkanDiagnostics.hpp"
#include "novacore/core/Log.hpp"

#include <cstddef>
#include <cstring>
#include <cstdio>
#include <exception>
#include <optional>

namespace novacore::render::detail {
namespace {

// No throwing logging or allocation after a submission may be pending.
void logTransferFailure(const char* operation, VkResult result) noexcept {
    std::fprintf(stderr, "%s returned %d\n", operation, static_cast<int>(result));
}
bool bufferOperationOk(VulkanDeviceContext& context, VkResult result, const char* operation) noexcept {
    if (result == VK_SUCCESS) return true;
    if (result == VK_ERROR_DEVICE_LOST) context.markDeviceLost();
    logTransferFailure(operation, result);
    return false;
}

[[nodiscard]] TransferSubmission classifySubmission(VkResult result) noexcept {
    switch (result) {
    case VK_SUCCESS: return TransferSubmission::Accepted;
    case VK_ERROR_OUT_OF_HOST_MEMORY:
    case VK_ERROR_OUT_OF_DEVICE_MEMORY:
        // Vulkan guarantees these submission failures leave referenced state unchanged.
        return TransferSubmission::Rejected;
    case VK_ERROR_DEVICE_LOST: return TransferSubmission::DeviceLost;
    default: return TransferSubmission::Unknown;
    }
}

[[nodiscard]] TransferWait classifyWait(VkResult result) noexcept {
    if (result == VK_SUCCESS) return TransferWait::Complete;
    if (result == VK_ERROR_DEVICE_LOST) return TransferWait::DeviceLost;
    return TransferWait::Unknown;
}

} // namespace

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
    if (deviceContext.deviceLost()) return false;
    if (size == 0) {
        core::logWarning("render", "Refusing to create zero-byte Vulkan buffer");
        return false;
    }

    VkBufferCreateInfo bufferInfo{};
    bufferInfo.sType = VK_STRUCTURE_TYPE_BUFFER_CREATE_INFO;
    bufferInfo.size = size;
    bufferInfo.usage = usage;
    bufferInfo.sharingMode = VK_SHARING_MODE_EXCLUSIVE;

    if (!bufferOperationOk(deviceContext, vkCreateBuffer(deviceContext.device(), &bufferInfo, nullptr, &outBuffer.buffer), "vkCreateBuffer")) {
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

    if (!bufferOperationOk(deviceContext, vkAllocateMemory(deviceContext.device(), &allocateInfo, nullptr, &outBuffer.memory), "vkAllocateMemory(buffer)")) {
        destroyGpuBuffer(deviceContext, outBuffer);
        return false;
    }
    deviceContext.setObjectName(vulkanObjectHandle(outBuffer.memory), VK_OBJECT_TYPE_DEVICE_MEMORY, "NovaCore GPU Buffer Memory");
    if (!bufferOperationOk(deviceContext, vkBindBufferMemory(deviceContext.device(), outBuffer.buffer, outBuffer.memory, 0), "vkBindBufferMemory")) {
        destroyGpuBuffer(deviceContext, outBuffer);
        return false;
    }

    outBuffer.size = size;
    outBuffer.allocationBytes = memoryRequirements.size;
    return true;
}

[[nodiscard]] bool writeHostVisibleGpuBuffer(VulkanDeviceContext& deviceContext, const void* data, VkDeviceSize size, const GpuBuffer& buffer) {
    if (deviceContext.deviceLost()) return false;
    void* mapped = nullptr;
    if (!bufferOperationOk(deviceContext, vkMapMemory(deviceContext.device(), buffer.memory, 0, size, 0, &mapped), "vkMapMemory")) {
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
    if (!bufferOperationOk(deviceContext, vkAllocateCommandBuffers(deviceContext.device(), &allocateInfo, &commandBuffer), "vkAllocateCommandBuffers(singleTime)")) {
        return std::nullopt;
    }

    VkCommandBufferBeginInfo beginInfo{};
    beginInfo.sType = VK_STRUCTURE_TYPE_COMMAND_BUFFER_BEGIN_INFO;
    beginInfo.flags = VK_COMMAND_BUFFER_USAGE_ONE_TIME_SUBMIT_BIT;
    if (!bufferOperationOk(deviceContext, vkBeginCommandBuffer(commandBuffer, &beginInfo), "vkBeginCommandBuffer(singleTime)")) {
        vkFreeCommandBuffers(deviceContext.device(), commandPool, 1, &commandBuffer);
        return std::nullopt;
    }
    return commandBuffer;
}

[[nodiscard]] bool endSingleTimeCommands(VulkanDeviceContext& deviceContext, VkCommandPool commandPool, VkCommandBuffer commandBuffer) {
    if (!bufferOperationOk(deviceContext, vkEndCommandBuffer(commandBuffer), "vkEndCommandBuffer(singleTime)")) {
        vkFreeCommandBuffers(deviceContext.device(), commandPool, 1, &commandBuffer);
        return false;
    }

    VkSubmitInfo submitInfo{};
    submitInfo.sType = VK_STRUCTURE_TYPE_SUBMIT_INFO;
    submitInfo.commandBufferCount = 1;
    submitInfo.pCommandBuffers = &commandBuffer;

    // The render thread exclusively accesses this queue and command pool.
    // Do not introduce a worker submitter without a shared synchronization contract.
    const auto submitted = vkQueueSubmit(deviceContext.graphicsQueue(), 1, &submitInfo, VK_NULL_HANDLE);
    if (submitted != VK_SUCCESS) logTransferFailure("vkQueueSubmit(singleTime)", submitted);
    const auto outcome = resolveTransferSubmission(classifySubmission(submitted), [&]() noexcept {
        const auto result = vkQueueWaitIdle(deviceContext.graphicsQueue());
        if (result != VK_SUCCESS) logTransferFailure("vkQueueWaitIdle(singleTime)", result);
        return classifyWait(result);
    });
    if (!transferMayRetire(outcome)) {
        // The caller still owns both allocations. Never unwind through their
        // destruction or free the potentially pending command buffer.
        std::fputs("Fatal: Vulkan buffer transfer completion unconfirmed after three waits; retaining resources and terminating.\n",
                   stderr);
        std::terminate();
    }
    if (outcome == TransferOutcome::DeviceLost) deviceContext.markDeviceLost();
    vkFreeCommandBuffers(deviceContext.device(), commandPool, 1, &commandBuffer);
    return transferMayPublish(outcome);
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
    if (deviceContext.deviceLost() || outBuffer.buffer != VK_NULL_HANDLE ||
        outBuffer.memory != VK_NULL_HANDLE || outBuffer.persistentMapping != nullptr) return false;
    GpuBuffer staging{};
    GpuBuffer destination{};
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
            destination, allocationLimit)) {
        destroyGpuBuffer(deviceContext, staging);
        return false;
    }

    const bool copied = copyBuffer(deviceContext, commandPool, staging.buffer, destination.buffer, size,
                                   (finalUsage & VK_BUFFER_USAGE_STORAGE_BUFFER_BIT) != 0);
    // copyBuffer returns only after confirmed retirement or device loss.
    destroyGpuBuffer(deviceContext, staging);
    if (!copied) {
        destroyGpuBuffer(deviceContext, destination);
        return false;
    }
    outBuffer = destination; // transfer explicit ownership only on completion
    return true;
}
} // namespace novacore::render::detail
#endif
