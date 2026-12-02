#include "VulkanBufferUploader.hpp"

#if NOVACORE_HAS_VULKAN && NOVACORE_HAS_SDL3
#include "VulkanTransferResult.hpp"
#include <algorithm>
#include <cstddef>
#include <cstring>
#include <limits>

namespace novacore::render::detail {
namespace {
constexpr VkMemoryPropertyFlags hostCoherent =
    VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT | VK_MEMORY_PROPERTY_HOST_COHERENT_BIT;

struct ConsumerScope {
    VkPipelineStageFlags stages = 0;
    VkAccessFlags access = 0;
};

// Existing vertex/index and compute-bind streams, plus transfer readback.
ConsumerScope scopeFor(VkBufferUsageFlags usage) {
    ConsumerScope scope;
    if (usage & VK_BUFFER_USAGE_VERTEX_BUFFER_BIT) {
        scope.stages |= VK_PIPELINE_STAGE_VERTEX_INPUT_BIT;
        scope.access |= VK_ACCESS_VERTEX_ATTRIBUTE_READ_BIT;
    }
    if (usage & VK_BUFFER_USAGE_INDEX_BUFFER_BIT) {
        scope.stages |= VK_PIPELINE_STAGE_VERTEX_INPUT_BIT;
        scope.access |= VK_ACCESS_INDEX_READ_BIT;
    }
    if (usage & VK_BUFFER_USAGE_STORAGE_BUFFER_BIT) {
        scope.stages |= VK_PIPELINE_STAGE_COMPUTE_SHADER_BIT;
        scope.access |= VK_ACCESS_SHADER_READ_BIT;
    }
    if (usage & VK_BUFFER_USAGE_TRANSFER_SRC_BIT) {
        scope.stages |= VK_PIPELINE_STAGE_TRANSFER_BIT;
        scope.access |= VK_ACCESS_TRANSFER_READ_BIT;
    }
    return scope;
}
}

void VulkanBufferUploader::recordStagingAllocation(const GpuBuffer& buffer, VkDeviceSize otherLiveBytes) noexcept {
    ++counters_.stagingAllocations;
    counters_.stagingAllocatedBytes += buffer.allocationBytes;
    counters_.peakLiveStagingBytes = std::max(counters_.peakLiveStagingBytes, otherLiveBytes + buffer.allocationBytes);
}

void VulkanBufferUploader::releaseCachedStaging(VulkanDeviceContext& context) noexcept {
#if defined(NOVACORE_ENABLE_VMA_STAGING)
    if (vmaAllocation_) {
        releaseVmaStaging();
        return;
    }
#endif
    destroyGpuBuffer(context, staging_);
}

bool VulkanBufferUploader::prepareCachedStaging(VulkanDeviceContext& context, VkDeviceSize size) {
    if (size > cacheLimit_ || !cacheLimit_ || context.deviceLost()) return false;
    if (staging_.persistentMapping && staging_.size >= size) return true;
    // Earlier copy is retired. Drop the old cache before growth to keep actual
    // retained allocation bytes within the cap, even on aligned devices.
    releaseCachedStaging(context);
    VkDeviceSize capacity = std::min<VkDeviceSize>(4096, cacheLimit_);
    while (capacity < size) {
        capacity = capacity > cacheLimit_ / 2 ? cacheLimit_ : capacity * 2;
    }
#if defined(NOVACORE_ENABLE_VMA_STAGING)
    if (!createVmaStaging(context, capacity)) return false;
    ++counters_.vmaCachedAllocations;
    recordStagingAllocation(staging_, 0);
#else
    if (!createGpuBuffer(context, capacity, VK_BUFFER_USAGE_TRANSFER_SRC_BIT, hostCoherent,
                         staging_, cacheLimit_)) return false;
    recordStagingAllocation(staging_, 0);
    void* mapped = nullptr;
    if (!bufferOperationOk(context, vkMapMemory(context.device(), staging_.memory, 0, staging_.size,
                                                0, &mapped), "vkMapMemory(cached staging)")) {
        destroyGpuBuffer(context, staging_);
        return false;
    }
    staging_.persistentMapping = mapped;
#endif
    return true;
}

bool VulkanBufferUploader::upload(VulkanDeviceContext& context, VkCommandPool pool, const void* data,
    VkDeviceSize size, VkBufferUsageFlags usage, GpuBuffer& destination, VkDeviceSize allocationLimit) {
    // Buffer memory requirements cannot be smaller than the requested bytes.
    // Reject impossible residency budgets before touching the staging cache,
    // copying CPU data or allocating/submitting transfer commands. The actual
    // (possibly larger) Vulkan memory requirements remain checked on creation.
    if (!data || !size || size > allocationLimit ||
        size > std::numeric_limits<std::size_t>::max() || context.deviceLost() ||
        destination.buffer != VK_NULL_HANDLE || destination.memory != VK_NULL_HANDLE ||
        destination.persistentMapping != nullptr) return false;

    GpuBuffer temporary{};
    const GpuBuffer* source = &staging_;
    if (prepareCachedStaging(context, size)) {
        std::memcpy(staging_.persistentMapping, data, static_cast<std::size_t>(size));
    } else {
        if (context.deviceLost() ||
            !createGpuBuffer(context, size, VK_BUFFER_USAGE_TRANSFER_SRC_BIT, hostCoherent, temporary)) return false;
        recordStagingAllocation(temporary, staging_.allocationBytes);
        source = &temporary;
        if (!writeHostVisibleGpuBuffer(context, data, size, temporary)) {
            destroyGpuBuffer(context, temporary);
            return false;
        }
    }

    GpuBuffer candidate{};
    if (!createGpuBuffer(context, size, usage | VK_BUFFER_USAGE_TRANSFER_DST_BIT,
                         VK_MEMORY_PROPERTY_DEVICE_LOCAL_BIT, candidate, allocationLimit)) {
        destroyGpuBuffer(context, temporary);
        return false;
    }
    const auto scope = scopeFor(usage);
    const bool completed = commands_.copy(context, pool, source->buffer, candidate.buffer,
                                           size, scope.stages, scope.access);
    // If completion is unconfirmed copy() does not return. Otherwise it is
    // safe to retire transient staging even on failure/device loss.
    destroyGpuBuffer(context, temporary);
    if (!completed) {
        destroyGpuBuffer(context, candidate);
        return false;
    }
    destination = candidate;
    ++counters_.uploads;
    counters_.uploadedBytes += size;
    return true;
}

void VulkanBufferUploader::destroy(VulkanDeviceContext& context) noexcept {
    commands_.destroy(context);
    releaseCachedStaging(context);
#if defined(NOVACORE_ENABLE_VMA_STAGING)
    destroyVmaAllocator();
#endif
    counters_ = {};
}
} // namespace novacore::render::detail
#endif
