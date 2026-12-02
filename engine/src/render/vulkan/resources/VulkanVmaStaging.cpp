#include "VulkanBufferUploader.hpp"
#include "VulkanTransferResult.hpp"
#include "../VulkanObjectHandle.hpp"

#define VMA_IMPLEMENTATION
#include <vk_mem_alloc.h>

namespace novacore::render::detail {
bool VulkanBufferUploader::createVmaStaging(VulkanDeviceContext& context, VkDeviceSize capacity) {
    if (!vmaAllocator_) {
        VmaAllocatorCreateInfo info{};
        // Only core Vulkan 1.0 functions are needed for this coherent buffer.
        info.instance = context.instance();
        info.physicalDevice = context.physicalDevice();
        info.device = context.device();
        info.vulkanApiVersion = VK_API_VERSION_1_0;
        if (!bufferOperationOk(context, vmaCreateAllocator(&info, &vmaAllocator_), "vmaCreateAllocator(staging)"))
            return false;
    }
    VkBufferCreateInfo info{};
    info.sType = VK_STRUCTURE_TYPE_BUFFER_CREATE_INFO;
    info.size = capacity;
    info.usage = VK_BUFFER_USAGE_TRANSFER_SRC_BIT;
    VkBuffer buffer = VK_NULL_HANDLE;
    if (!bufferOperationOk(context, vkCreateBuffer(context.device(), &info, nullptr, &buffer), "vkCreateBuffer(staging)"))
        return false;
    VkMemoryRequirements requirements{};
    vkGetBufferMemoryRequirements(context.device(), buffer, &requirements);
    if (requirements.size > cacheLimit_) {
        vkDestroyBuffer(context.device(), buffer, nullptr);
        return false;
    }

    VmaAllocationCreateInfo request{};
    // A dedicated allocation preserves the strict physical byte cap. A VMA
    // default block could otherwise reserve much more than the uploader retains.
    request.flags = VMA_ALLOCATION_CREATE_DEDICATED_MEMORY_BIT | VMA_ALLOCATION_CREATE_MAPPED_BIT;
    request.requiredFlags = VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT | VK_MEMORY_PROPERTY_HOST_COHERENT_BIT;
    VmaAllocationInfo placement{};
    VmaAllocation allocation{};
    const auto allocated = vmaAllocateMemoryForBuffer(vmaAllocator_, buffer, &request, &allocation, &placement);
    if (!bufferOperationOk(context, allocated, "vmaAllocateMemoryForBuffer(staging)")) {
        vkDestroyBuffer(context.device(), buffer, nullptr);
        return false;
    }
    if (!placement.pMappedData || placement.size > cacheLimit_ ||
        !bufferOperationOk(context, vmaBindBufferMemory(vmaAllocator_, allocation, buffer), "vmaBindBufferMemory(staging)")) {
        vmaDestroyBuffer(vmaAllocator_, buffer, allocation);
        return false;
    }
    context.setObjectName(vulkanObjectHandle(buffer), VK_OBJECT_TYPE_BUFFER, "NovaCore cached upload buffer");
    context.setObjectName(vulkanObjectHandle(placement.deviceMemory), VK_OBJECT_TYPE_DEVICE_MEMORY, "NovaCore cached upload memory");
    staging_ = {buffer, VK_NULL_HANDLE, capacity, placement.size, placement.pMappedData};
    vmaAllocation_ = allocation;
    return true;
}

void VulkanBufferUploader::releaseVmaStaging() noexcept {
    vmaDestroyBuffer(vmaAllocator_, staging_.buffer, vmaAllocation_);
    vmaAllocation_ = nullptr;
    staging_ = {};
}

void VulkanBufferUploader::destroyVmaAllocator() noexcept {
    if (vmaAllocator_) {
        vmaDestroyAllocator(vmaAllocator_);
        vmaAllocator_ = nullptr;
    }
}
} // namespace novacore::render::detail
