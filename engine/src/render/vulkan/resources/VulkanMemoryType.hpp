#pragma once

#if NOVACORE_HAS_VULKAN && NOVACORE_HAS_SDL3
#include <vulkan/vulkan.h>
#include <cstdint>
#include <optional>

namespace novacore::render::detail {

// Select the first permitted memory type with all requested properties.
[[nodiscard]] inline std::optional<std::uint32_t> findVulkanMemoryType(
    VkPhysicalDevice physicalDevice, std::uint32_t typeFilter, VkMemoryPropertyFlags properties) {
    VkPhysicalDeviceMemoryProperties memoryProperties{};
    vkGetPhysicalDeviceMemoryProperties(physicalDevice, &memoryProperties);

    for (std::uint32_t index = 0; index < memoryProperties.memoryTypeCount; ++index) {
        if ((typeFilter & (1U << index)) != 0 &&
            (memoryProperties.memoryTypes[index].propertyFlags & properties) == properties) {
            return index;
        }
    }
    return std::nullopt;
}
} // namespace novacore::render::detail
#endif
