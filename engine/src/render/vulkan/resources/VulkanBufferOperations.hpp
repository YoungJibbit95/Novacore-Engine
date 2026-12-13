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
// Fills an empty output on success and leaves it untouched on failure.
[[nodiscard]] bool createGpuBuffer(VulkanDeviceContext& deviceContext, VkDeviceSize size,
    VkBufferUsageFlags usage, VkMemoryPropertyFlags properties, GpuBuffer& outBuffer,
    VkDeviceSize allocationLimit = std::numeric_limits<VkDeviceSize>::max());
[[nodiscard]] bool writeHostVisibleGpuBuffer(VulkanDeviceContext& deviceContext,
    const void* data, VkDeviceSize size, const GpuBuffer& buffer);

} // namespace novacore::render::detail
#endif
