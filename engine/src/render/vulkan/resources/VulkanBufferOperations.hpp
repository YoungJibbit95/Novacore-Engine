#pragma once

#if NOVACORE_HAS_VULKAN && NOVACORE_HAS_SDL3
#include <vulkan/vulkan.h>
#include <limits>

namespace novacore::render::detail {
class VulkanDeviceContext;

// Explicitly owned by the caller. No implicit destruction: mesh residency,
// shared streams, frame capture and retirement determine GPU-safe lifetimes.
struct GpuBuffer final {
    VkBuffer buffer = VK_NULL_HANDLE;
    VkDeviceMemory memory = VK_NULL_HANDLE;
    VkDeviceSize size = 0;
    VkDeviceSize allocationBytes = 0;
    void* persistentMapping = nullptr;
};

void destroyGpuBuffer(VulkanDeviceContext& deviceContext, GpuBuffer& buffer);
[[nodiscard]] bool createGpuBuffer(VulkanDeviceContext& deviceContext, VkDeviceSize size,
    VkBufferUsageFlags usage, VkMemoryPropertyFlags properties, GpuBuffer& outBuffer,
    VkDeviceSize allocationLimit = std::numeric_limits<VkDeviceSize>::max());
[[nodiscard]] bool writeHostVisibleGpuBuffer(VulkanDeviceContext& deviceContext,
    const void* data, VkDeviceSize size, const GpuBuffer& buffer);

// Synchronous transfer on the borrowed graphics queue/pool. Callers retain
// existing submission ordering and resource ownership. The render thread must
// exclusively access the queue and pool. outBuffer must be empty and is only
// published after successful completion. Unconfirmed work is never retired.
[[nodiscard]] bool uploadDeviceLocalGpuBuffer(VulkanDeviceContext& deviceContext,
    VkCommandPool commandPool, const void* data, VkDeviceSize size,
    VkBufferUsageFlags finalUsage, GpuBuffer& outBuffer,
    VkDeviceSize allocationLimit = std::numeric_limits<VkDeviceSize>::max());
} // namespace novacore::render::detail
#endif
