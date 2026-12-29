#pragma once

#if NOVACORE_HAS_VULKAN && NOVACORE_HAS_SDL3

#include "LocalIrradianceStorage.hpp"
#include "MaterialImageUploader.hpp"
#include "novacore/core/Log.hpp"
#include <algorithm>

namespace novacore::render::detail {

// One coherent allocation per device. All material sets keep their original
// descriptors across map changes, resize and option toggles. Release after
// the corresponding frame and material pools, once the device is idle.
class VulkanLocalIrradiance final {
public:
    static constexpr VkDescriptorSetLayoutBinding layout{
        7, VK_DESCRIPTOR_TYPE_STORAGE_BUFFER, 1, VK_SHADER_STAGE_FRAGMENT_BIT, nullptr};

    [[nodiscard]] bool create(MaterialImageUploader& uploader, const VkPhysicalDeviceLimits& limits,
                              std::uint32_t slotCount) {
        const auto alignment = std::max<VkDeviceSize>(1, limits.minStorageBufferOffsetAlignment);
        const auto stride = irradianceSlotStride(alignment);
        if (limits.maxStorageBufferRange >= irradianceSlotBytes) {
            buffer_ = uploader.buffer(stride * slotCount, VK_BUFFER_USAGE_STORAGE_BUFFER_BIT);
        }
        if (buffer_) {
            stride_ = stride;
            slots_.resize(slotCount);
            return true;
        }
        buffer_ = uploader.buffer(irradianceFallbackBytes, VK_BUFFER_USAGE_STORAGE_BUFFER_BIT);
        if (!buffer_) return false;
        std::memset(buffer_->mapped, 0, irradianceFallbackBytes);
        core::logWarning("render", "Local irradiance storage unavailable; retaining ambient lighting");
        return true;
    }

    [[nodiscard]] VkWriteDescriptorSet write(VkDescriptorSet set, std::uint32_t slot,
                                              VkDescriptorBufferInfo& info) const {
        info = {buffer_->buffer, slot * stride_, stride_ ? irradianceSlotBytes : irradianceFallbackBytes};
        VkWriteDescriptorSet descriptor{};
        descriptor.sType = VK_STRUCTURE_TYPE_WRITE_DESCRIPTOR_SET;
        descriptor.dstSet = set;
        descriptor.dstBinding = layout.binding;
        descriptor.descriptorCount = 1;
        descriptor.descriptorType = layout.descriptorType;
        descriptor.pBufferInfo = &info;
        return descriptor;
    }

    // The slot fence has completed. The coherent writes become visible on
    // submit, including for reflection commands already recorded this frame.
    [[nodiscard]] IrradianceUpload update(std::uint32_t slot, const RenderFrameInfo& frame) {
        if (!stride_) return {};
        auto* start = static_cast<std::byte*>(buffer_->mapped) + slot * stride_;
        return slots_[slot].update({start, irradianceSlotBytes}, frame);
    }

    [[nodiscard]] VkDeviceSize bytes() const { return buffer_ ? buffer_->allocationBytes : 0; }

private:
    std::unique_ptr<TextureBuffer> buffer_;
    std::size_t stride_ = 0;
    std::vector<LocalIrradianceSlot> slots_;
};

} // namespace novacore::render::detail
#endif
