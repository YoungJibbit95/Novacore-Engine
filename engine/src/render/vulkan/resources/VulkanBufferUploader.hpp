#pragma once

#if NOVACORE_HAS_VULKAN && NOVACORE_HAS_SDL3
#include "VulkanBufferOperations.hpp"
#include "VulkanTransferCommands.hpp"
#include <cstdint>

struct VmaAllocator_T;
struct VmaAllocation_T;

namespace novacore::render::detail {

struct BufferUploadCounters final {
    std::uint64_t uploads = 0;
    std::uint64_t uploadedBytes = 0;
    std::uint64_t stagingAllocations = 0;
    std::uint64_t stagingAllocatedBytes = 0;
    VkDeviceSize peakLiveStagingBytes = 0;
    std::uint64_t vmaCachedAllocations = 0;
};

// Synchronous readiness, bounded reusable coherent staging, one transfer
// command/fence. Destinations remain caller-owned; no residency policy here.
// An oversized request uses transient storage, never enlarges the cache.
// Destroy after retirement and before the borrowed command pool/device.
class VulkanBufferUploader final {
public:
    static constexpr VkDeviceSize defaultCacheLimit = 4ULL * 1024 * 1024;
    explicit VulkanBufferUploader(VkDeviceSize cacheLimit = defaultCacheLimit) noexcept
        : cacheLimit_(cacheLimit) {}
    VulkanBufferUploader(const VulkanBufferUploader&) = delete;
    VulkanBufferUploader& operator=(const VulkanBufferUploader&) = delete;

    [[nodiscard]] bool upload(VulkanDeviceContext& context, VkCommandPool pool,
        const void* data, VkDeviceSize size, VkBufferUsageFlags usage, GpuBuffer& destination,
        VkDeviceSize allocationLimit = std::numeric_limits<VkDeviceSize>::max());
    void destroy(VulkanDeviceContext& context) noexcept;

    [[nodiscard]] VkDeviceSize cachedBytes() const noexcept { return staging_.allocationBytes; }
    [[nodiscard]] BufferUploadCounters counters() const noexcept { return counters_; }
    [[nodiscard]] TransferCommandCounters commandCounters() const noexcept { return commands_.counters(); }

private:
    [[nodiscard]] bool prepareCachedStaging(VulkanDeviceContext& context, VkDeviceSize size);
    void recordStagingAllocation(const GpuBuffer& buffer, VkDeviceSize otherLiveBytes) noexcept;
    const VkDeviceSize cacheLimit_;
    void releaseCachedStaging(VulkanDeviceContext& context) noexcept;
    [[nodiscard]] bool createVmaStaging(VulkanDeviceContext& context, VkDeviceSize capacity);
    void releaseVmaStaging() noexcept;
    void destroyVmaAllocator() noexcept;
    // Keep ownership private and the class layout identical for renderer probes.
    VmaAllocator_T* vmaAllocator_ = nullptr;
    VmaAllocation_T* vmaAllocation_ = nullptr;
    GpuBuffer staging_{};
    VulkanTransferCommands commands_;
    BufferUploadCounters counters_{};
};
} // namespace novacore::render::detail
#endif
