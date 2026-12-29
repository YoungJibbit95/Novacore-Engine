#pragma once

#include "novacore/render/Renderer.hpp"
#include <vulkan/vulkan.h>

#include <array>
#include <cstdint>
#include <limits>
#include <vector>

namespace novacore::render::detail {

// Query ranges follow the command-buffer slots. Read a slot only after its fence.
template <std::uint32_t FrameSlots>
class VulkanGpuTimers final {
public:
    enum Marker : std::uint32_t { Start, AfterSkinning, AfterShadow, AfterReflection, BeforeOcclusion, BeforeHistory, AfterHistory, AfterWorld, AfterHdr, AfterPost, End, MarkerCount };

    void initialize(VkPhysicalDevice physical, VkDevice device, std::uint32_t family) {
        if (attempted_) return;
        attempted_ = true;
        std::uint32_t count = 0;
        vkGetPhysicalDeviceQueueFamilyProperties(physical, &count, nullptr);
        std::vector<VkQueueFamilyProperties> queues(count);
        vkGetPhysicalDeviceQueueFamilyProperties(physical, &count, queues.data());
        if (family >= count || queues[family].timestampValidBits == 0) return;
        VkPhysicalDeviceProperties properties{};
        vkGetPhysicalDeviceProperties(physical, &properties);
        const auto bits = queues[family].timestampValidBits;
        mask_ = bits == 64 ? std::numeric_limits<std::uint64_t>::max() : (std::uint64_t{1} << bits) - 1;
        millisecondsPerTick_ = static_cast<double>(properties.limits.timestampPeriod) / 1'000'000.0;
        VkQueryPoolCreateInfo info{};
        info.sType = VK_STRUCTURE_TYPE_QUERY_POOL_CREATE_INFO;
        info.queryType = VK_QUERY_TYPE_TIMESTAMP;
        info.queryCount = FrameSlots * MarkerCount;
        VkQueryPool pool = VK_NULL_HANDLE;
        if (vkCreateQueryPool(device, &info, nullptr, &pool) == VK_SUCCESS) pool_ = pool;
    }

    [[nodiscard]] bool available() const { return pool_ != VK_NULL_HANDLE; }

    void begin(VkCommandBuffer command, std::uint32_t slot, bool enabled) {
        recording_ = enabled && pool_ != VK_NULL_HANDLE;
        if (!recording_) return;
        base_ = slot * MarkerCount;
        vkCmdResetQueryPool(command, pool_, base_, MarkerCount);
        vkCmdWriteTimestamp(command, VK_PIPELINE_STAGE_TOP_OF_PIPE_BIT, pool_, base_ + Start);
    }

    void mark(VkCommandBuffer command, Marker marker) const {
        if (recording_) vkCmdWriteTimestamp(command, VK_PIPELINE_STAGE_BOTTOM_OF_PIPE_BIT, pool_, base_ + marker);
    }

    void submitted(std::uint32_t slot, std::uint64_t submission) {
        submissions_[slot] = recording_ ? submission : 0;
    }

    void retire(VkDevice device, std::uint32_t slot) {
        latest = {};
        const auto submission = submissions_[slot];
        if (submission == 0) return;
        submissions_[slot] = 0;
        std::array<std::uint64_t, MarkerCount> ticks{};
        if (vkGetQueryPoolResults(device, pool_, slot * MarkerCount, MarkerCount, sizeof(ticks), ticks.data(),
                                  sizeof(ticks[0]), VK_QUERY_RESULT_64_BIT) != VK_SUCCESS) return;
        const auto elapsed = [&](Marker first, Marker last) {
            return static_cast<double>((ticks[last] - ticks[first]) & mask_) * millisecondsPerTick_;
        };
        latest = {submission, elapsed(AfterSkinning, AfterShadow), elapsed(AfterShadow, AfterWorld),
                  elapsed(AfterWorld, AfterPost), elapsed(AfterPost, End), elapsed(Start, AfterSkinning),
                  elapsed(AfterShadow, AfterReflection), elapsed(BeforeOcclusion, BeforeHistory),
                  elapsed(BeforeHistory, AfterHistory)};
        latest.opaqueMs = elapsed(AfterReflection, BeforeOcclusion);
        latest.hdrResolveMs = elapsed(AfterWorld, AfterHdr);
    }

    void shutdown(VkDevice device) {
        if (pool_) vkDestroyQueryPool(device, pool_, nullptr);
        *this = {};
    }

    RenderGpuTimings latest{};
private:
    VkQueryPool pool_ = VK_NULL_HANDLE;
    std::array<std::uint64_t, FrameSlots> submissions_{};
    std::uint64_t mask_ = 0;
    double millisecondsPerTick_ = 0.0;
    std::uint32_t base_ = 0;
    bool attempted_ = false;
    bool recording_ = false;
};

} // namespace novacore::render::detail
