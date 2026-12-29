#pragma once

#if NOVACORE_HAS_VULKAN && NOVACORE_HAS_SDL3

#include "../../materials/MaterialTextureMath.hpp"

#include <vulkan/vulkan.h>

#include <cstdint>
#include <memory>
#include <vector>

namespace novacore::render::detail {

struct TextureBuffer final {
    VkDevice device{};
    VkBuffer buffer{};
    VkDeviceMemory memory{};
    VkDeviceSize allocationBytes = 0;
    void* mapped = nullptr;
    ~TextureBuffer();
};

struct TextureImage final {
    VkDevice device{};
    VkImage image{};
    VkDeviceMemory memory{};
    VkImageView view{};
    // Cache by channel contract, not the physical format of a compact backing image.
    VkFormat sourceFormat{};
    std::uint32_t mipLevels = 1;
    bool completeMipChain = false;
    MaterialImageAllocation allocation;
    std::shared_ptr<const std::vector<std::uint8_t>> source;
    ~TextureImage();
};

} // namespace novacore::render::detail

#endif
