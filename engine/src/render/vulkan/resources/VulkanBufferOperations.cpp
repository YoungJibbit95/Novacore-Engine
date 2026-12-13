#include "VulkanBufferOperations.hpp"

#if NOVACORE_HAS_VULKAN && NOVACORE_HAS_SDL3
#include "../device/VulkanDeviceContext.hpp"
#include "../VulkanObjectHandle.hpp"
#include "VulkanMemoryType.hpp"
#include "VulkanTransferResult.hpp"
#include "novacore/core/Log.hpp"

#include <cstddef>
#include <cstring>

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
    if (deviceContext.deviceLost()) return false;
    if (size == 0) {
        core::logWarning("render", "Refusing to create zero-byte Vulkan buffer");
        return false;
    }

    // A smaller allocation budget cannot satisfy even the logical buffer size.
    // Keep the actual aligned memory-requirement check below as well.
    if (size > allocationLimit) return false;

    VkBufferCreateInfo bufferInfo{};
    bufferInfo.sType = VK_STRUCTURE_TYPE_BUFFER_CREATE_INFO;
    bufferInfo.size = size;
    bufferInfo.usage = usage;
    bufferInfo.sharingMode = VK_SHARING_MODE_EXCLUSIVE;

    VkBuffer buffer = VK_NULL_HANDLE;
    if (!bufferOperationOk(deviceContext, vkCreateBuffer(deviceContext.device(), &bufferInfo, nullptr, &buffer), "vkCreateBuffer")) {
        return false;
    }
    GpuBuffer candidate;
    candidate.buffer = buffer;
    deviceContext.setObjectName(vulkanObjectHandle(buffer), VK_OBJECT_TYPE_BUFFER, "NovaCore GPU Buffer");

    VkMemoryRequirements memoryRequirements{};
    vkGetBufferMemoryRequirements(deviceContext.device(), buffer, &memoryRequirements);
    if (memoryRequirements.size > allocationLimit) {
        destroyGpuBuffer(deviceContext, candidate);
        return false;
    }
    const auto memoryType = detail::findVulkanMemoryType(deviceContext.physicalDevice(), memoryRequirements.memoryTypeBits, properties);
    if (!memoryType.has_value()) {
        core::logWarning("render", "No suitable memory type for Vulkan buffer");
        destroyGpuBuffer(deviceContext, candidate);
        return false;
    }

    VkMemoryAllocateInfo allocateInfo{};
    allocateInfo.sType = VK_STRUCTURE_TYPE_MEMORY_ALLOCATE_INFO;
    allocateInfo.allocationSize = memoryRequirements.size;
    allocateInfo.memoryTypeIndex = *memoryType;

    VkDeviceMemory memory = VK_NULL_HANDLE;
    if (!bufferOperationOk(deviceContext, vkAllocateMemory(deviceContext.device(), &allocateInfo, nullptr, &memory), "vkAllocateMemory(buffer)")) {
        destroyGpuBuffer(deviceContext, candidate);
        return false;
    }
    candidate.memory = memory;
    deviceContext.setObjectName(vulkanObjectHandle(memory), VK_OBJECT_TYPE_DEVICE_MEMORY, "NovaCore GPU Buffer Memory");
    if (!bufferOperationOk(deviceContext, vkBindBufferMemory(deviceContext.device(), buffer, memory, 0), "vkBindBufferMemory")) {
        destroyGpuBuffer(deviceContext, candidate);
        return false;
    }

    candidate.size = size;
    candidate.allocationBytes = memoryRequirements.size;
    outBuffer = candidate;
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


} // namespace novacore::render::detail
#endif
