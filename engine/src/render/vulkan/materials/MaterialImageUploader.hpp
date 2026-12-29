#pragma once

#if NOVACORE_HAS_VULKAN && NOVACORE_HAS_SDL3

#include "MaterialTextureResources.hpp"
#include "streaming/MaterialUploadQueue.hpp"

#include <vulkan/vulkan.h>

#include <cstdint>
#include <memory>
#include <optional>
#include <span>
#include <vector>

namespace novacore::render::detail {

// Device and queue handles are borrowed. The caller must retire submitted
// uploads before destroying the command pool or device.
class MaterialImageUploader final {
public:
    void initialize(VkPhysicalDevice physical, VkDevice device, std::uint64_t budgetLimit, bool pipelined);
    [[nodiscard]] bool finishUploads() noexcept { return uploads.retire(true); }
    [[nodiscard]] bool beginFrame() noexcept { return uploads.retire(false) && !uploads.blocked(); }
    [[nodiscard]] bool canDecode() noexcept { return uploads.canDecode(); }
    [[nodiscard]] bool budgetReady() noexcept { return uploads.budgetReady(); }
    [[nodiscard]] bool uploadBlocked() const noexcept { return uploads.blocked(); }
    [[nodiscard]] MaterialUploadStats uploadStats() const noexcept { return uploads.stats(); }
    void reportUploads() const noexcept { uploads.report(); }
    [[nodiscard]] const MaterialImageBudget* imageBudget() const { return budget.get(); }

    [[nodiscard]] std::unique_ptr<TextureBuffer> buffer(VkDeviceSize size, VkBufferUsageFlags usage);
    [[nodiscard]] bool supportsFilteredTexture(VkFormat format, bool generateMips) const;
    [[nodiscard]] bool supportsSampledImage(VkFormat format, std::uint32_t size, std::uint32_t levels, bool cube) const;
    [[nodiscard]] std::shared_ptr<TextureImage> uploadPixels(
        std::uint32_t width, std::uint32_t height, std::span<const std::uint8_t> pixels, VkFormat format,
        bool generateMips, VkCommandPool pool, VkQueue queue, UploadScope scope = UploadScope::Shared,
        VkComponentMapping components = {},
        std::uint32_t layers = 1, std::uint32_t suppliedMipLevels = 0,
        std::span<const VkBufferImageCopy> suppliedCopies = {});

private:
    [[nodiscard]] std::optional<std::uint32_t> memoryType(std::uint32_t mask, VkMemoryPropertyFlags flags) const;
    [[nodiscard]] bool allocate(const VkMemoryRequirements& requirements, VkMemoryPropertyFlags flags,
                                VkDeviceMemory& result);

    VkPhysicalDevice physical{};
    VkDevice device{};
    std::shared_ptr<MaterialImageBudget> budget;
    MaterialUploadQueue uploads;
};

} // namespace novacore::render::detail

#endif
