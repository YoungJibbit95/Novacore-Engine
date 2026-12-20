#pragma once

#if NOVACORE_HAS_VULKAN && NOVACORE_HAS_SDL3

#include "../../materials/MaterialTextureMath.hpp"

#include <vulkan/vulkan.h>

#include <cstdint>
#include <memory>
#include <optional>
#include <span>
#include <vector>

namespace novacore::render::detail {

struct TextureBuffer final {
    VkDevice device{};
    VkBuffer buffer{};
    VkDeviceMemory memory{};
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
    std::uint64_t hash = 0;
    MaterialImageAllocation allocation;
    std::shared_ptr<const std::vector<std::uint8_t>> source;
    ~TextureImage();
};

// Device and queue handles are borrowed. The caller must retire submitted
// uploads before destroying the command pool or device.
class MaterialImageUploader final {
public:
    void initialize(VkPhysicalDevice physical, VkDevice device, std::uint64_t budgetLimit);
    bool retirePendingUpload();
    [[nodiscard]] bool hasPendingUpload() const { return pendingUpload.has_value(); }
    [[nodiscard]] const MaterialImageBudget* imageBudget() const { return budget.get(); }

    [[nodiscard]] std::unique_ptr<TextureBuffer> buffer(VkDeviceSize size, VkBufferUsageFlags usage);
    [[nodiscard]] bool supportsFilteredTexture(VkFormat format, bool generateMips) const;
    [[nodiscard]] bool supportsSampledImage(VkFormat format, std::uint32_t size, std::uint32_t levels, bool cube) const;
    [[nodiscard]] std::shared_ptr<TextureImage> uploadPixels(
        std::uint32_t width, std::uint32_t height, std::span<const std::uint8_t> pixels, VkFormat format,
        bool generateMips, VkCommandPool pool, VkQueue queue, VkComponentMapping components = {},
        std::uint32_t layers = 1, std::uint32_t suppliedMipLevels = 0,
        std::span<const VkBufferImageCopy> suppliedCopies = {});

private:
    struct PendingTextureUpload final {
        VkCommandPool pool{};
        VkQueue queue{};
        VkCommandBuffer command{};
        std::unique_ptr<TextureBuffer> staging;
        std::shared_ptr<TextureImage> image;
    };

    [[nodiscard]] std::optional<std::uint32_t> memoryType(std::uint32_t mask, VkMemoryPropertyFlags flags) const;
    [[nodiscard]] bool allocate(const VkMemoryRequirements& requirements, VkMemoryPropertyFlags flags,
                                VkDeviceMemory& result);

    VkPhysicalDevice physical{};
    VkDevice device{};
    std::shared_ptr<MaterialImageBudget> budget;
    // A failed wait retains submitted objects without allocating host storage.
    std::optional<PendingTextureUpload> pendingUpload;
};

} // namespace novacore::render::detail

#endif
