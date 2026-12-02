#include "novacore/platform/Window.hpp"

#if NOVACORE_HAS_VULKAN && NOVACORE_HAS_SDL3
#include "../engine/src/render/vulkan/device/VulkanDeviceContext.hpp"
#include "../engine/src/render/vulkan/resources/VulkanBufferUploader.hpp"
#include <algorithm>
#include <array>
#include <chrono>
#include <cstdint>
#include <cstring>
#include <iostream>
#include <vector>

namespace {
using namespace novacore::render::detail;

struct Measurement {
    bool valid = false;
    BufferUploadCounters upload{};
    TransferCommandCounters commands{};
    double milliseconds = 0;
    double medianMs = 0;
    double p95Ms = 0;
};

bool readback(VulkanDeviceContext& context, VkCommandPool pool, const GpuBuffer& deviceBuffer,
              const std::vector<std::uint32_t>& pattern) {
    GpuBuffer host{};
    constexpr auto properties = VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT | VK_MEMORY_PROPERTY_HOST_COHERENT_BIT;
    if (!createGpuBuffer(context, deviceBuffer.size, VK_BUFFER_USAGE_TRANSFER_DST_BIT, properties, host)) return false;
    VulkanTransferCommands commands;
    bool ok = commands.copy(context, pool, deviceBuffer.buffer, host.buffer, deviceBuffer.size,
                            VK_PIPELINE_STAGE_HOST_BIT, VK_ACCESS_HOST_READ_BIT);
    if (ok) {
        ok = vkMapMemory(context.device(), host.memory, 0, host.size, 0,
                         &host.persistentMapping) == VK_SUCCESS &&
            std::memcmp(host.persistentMapping, pattern.data(), static_cast<std::size_t>(host.size)) == 0;
    }
    commands.destroy(context);
    destroyGpuBuffer(context, host);
    return ok;
}

// An impossible destination budget must not allocate staging, grow the cache,
// submit work, or publish a destination, on either the cold or warm path.
bool rejectsWithoutUploadWork(VulkanBufferUploader& uploader, VulkanDeviceContext& context,
                              VkCommandPool pool, const std::vector<std::uint32_t>& data,
                              VkBufferUsageFlags usage, VkDeviceSize limit) {
    const auto before = uploader.counters();
    const auto commandsBefore = uploader.commandCounters();
    const auto cacheBefore = uploader.cachedBytes();
    GpuBuffer destination{};
    const bool rejected = !uploader.upload(context, pool, data.data(),
        data.size() * sizeof(data.front()), usage, destination, limit);
    const auto after = uploader.counters();
    const auto commandsAfter = uploader.commandCounters();
    const bool valid = rejected && destination.buffer == VK_NULL_HANDLE &&
        destination.memory == VK_NULL_HANDLE && destination.persistentMapping == nullptr &&
        destination.size == 0 && destination.allocationBytes == 0 &&
        uploader.cachedBytes() == cacheBefore &&
        after.uploads == before.uploads && after.uploadedBytes == before.uploadedBytes &&
        after.stagingAllocations == before.stagingAllocations &&
        after.stagingAllocatedBytes == before.stagingAllocatedBytes &&
        after.peakLiveStagingBytes == before.peakLiveStagingBytes &&
        commandsAfter.commandAllocations == commandsBefore.commandAllocations &&
        commandsAfter.submissions == commandsBefore.submissions &&
        commandsAfter.fenceWaits == commandsBefore.fenceWaits &&
        commandsAfter.queueIdleFallbacks == commandsBefore.queueIdleFallbacks;
    destroyGpuBuffer(context, destination);
    return valid;
}

Measurement measure(VulkanDeviceContext& context, VkCommandPool pool, VkDeviceSize cache) {
    VulkanBufferUploader uploader(cache);
    Measurement result{};
    std::vector<std::uint32_t> data(16384);
    constexpr std::uint32_t samples = 24;
    constexpr VkBufferUsageFlags usage = VK_BUFFER_USAGE_VERTEX_BUFFER_BIT | VK_BUFFER_USAGE_TRANSFER_SRC_BIT;
    double elapsed = 0;
    std::array<double, samples> durations{};
    bool ok = rejectsWithoutUploadWork(uploader, context, pool, data, usage, 0) &&
        rejectsWithoutUploadWork(uploader, context, pool, data, usage, 1);
    for (std::uint32_t i = 0; ok && i < samples; ++i) {
        for (std::size_t j = 0; j < data.size(); ++j) data[j] = (i * 1315423911U) ^ static_cast<std::uint32_t>(j);
        GpuBuffer destination{};
        const auto start = std::chrono::steady_clock::now();
        ok = uploader.upload(context, pool, data.data(), data.size() * sizeof(data.front()), usage, destination);
        durations[i] = std::chrono::duration<double, std::milli>(std::chrono::steady_clock::now() - start).count();
        elapsed += durations[i];
        if (ok && (i == 0 || i + 1 == samples)) ok = readback(context, pool, destination, data);
        destroyGpuBuffer(context, destination);
    }
    result.upload = uploader.counters();
    result.commands = uploader.commandCounters();
    result.milliseconds = elapsed;
    std::ranges::sort(durations);
    result.medianMs = (durations[11] + durations[12]) * 0.5;
    result.p95Ms = durations[22]; // nearest-rank p95 for 24 samples
    if (ok) {
        ok = rejectsWithoutUploadWork(uploader, context, pool, data, usage,
                                      data.size() * sizeof(data.front()) - 1);
        // Oversized requests must not grow retained storage.
        if (ok && cache) {
            // Force replacement of the 64 KiB cache after its previous fence.
            data.resize(32768, 0xDADABEEFU);
            GpuBuffer grown{};
            ok = uploader.upload(context, pool, data.data(), data.size() * sizeof(data.front()), usage, grown) &&
                 uploader.cachedBytes() >= data.size() * sizeof(data.front()) && readback(context, pool, grown, data);
            destroyGpuBuffer(context, grown);
#if defined(NOVACORE_EXPECT_VMA_STAGING)
            ok = ok && uploader.counters().vmaCachedAllocations == 2;
#endif
            data.resize(static_cast<std::size_t>(cache / sizeof(data.front()) + 1), 0xCAFEF00DU);
            GpuBuffer large{};
            ok = ok && rejectsWithoutUploadWork(uploader, context, pool, data, usage, cache) &&
                 uploader.upload(context, pool, data.data(), data.size() * sizeof(data.front()),
                                 usage, large) && uploader.cachedBytes() <= cache &&
                 readback(context, pool, large, data);
            destroyGpuBuffer(context, large);
        }
    }
    result.valid = ok && result.upload.uploads == samples && result.commands.commandAllocations == 1 &&
        result.commands.submissions == samples && result.commands.fenceWaits == samples &&
        result.commands.queueIdleFallbacks == 0 && uploader.cachedBytes() <= cache;
    uploader.destroy(context);
    result.valid = result.valid && uploader.cachedBytes() == 0;
    return result;
}
}

int main() {
    novacore::platform::Window window;
    if (!window.create({"NovaCore bounded upload fixture", 320, 240, true}) || window.isHeadless()) return 1;
    VulkanDeviceContext context;
    if (!context.initialize(window)) return 2;
    VkCommandPoolCreateInfo info{};
    info.sType = VK_STRUCTURE_TYPE_COMMAND_POOL_CREATE_INFO;
    info.queueFamilyIndex = context.graphicsFamily();
    info.flags = VK_COMMAND_POOL_CREATE_RESET_COMMAND_BUFFER_BIT;
    VkCommandPool pool = VK_NULL_HANDLE;
    if (vkCreateCommandPool(context.device(), &info, nullptr, &pool) != VK_SUCCESS) return 3;

    const auto uncached = measure(context, pool, 0);
    const auto cached = measure(context, pool, VulkanBufferUploader::defaultCacheLimit);
    vkDestroyCommandPool(context.device(), pool, nullptr);
    context.shutdown();
    if (!uncached.valid || !cached.valid || uncached.upload.stagingAllocations != 24 ||
        cached.upload.stagingAllocations != 1 || cached.upload.peakLiveStagingBytes > VulkanBufferUploader::defaultCacheLimit) return 4;
#if defined(NOVACORE_EXPECT_VMA_STAGING)
    if (uncached.upload.vmaCachedAllocations != 0 || cached.upload.vmaCachedAllocations != 1) return 5;
    std::cout << "VMA cached staging allocations=" << cached.upload.vmaCachedAllocations << '\n';
#endif
    std::cout << "Upload comparison (24 x 65536 bytes, same driver, synchronous fence path): "
              << "uncached staging allocations=" << uncached.upload.stagingAllocations
              << " allocatedBytes=" << uncached.upload.stagingAllocatedBytes
              << " elapsedMs=" << uncached.milliseconds << " p50Ms=" << uncached.medianMs << " p95Ms=" << uncached.p95Ms
              << "; cached staging allocations=" << cached.upload.stagingAllocations
              << " allocatedBytes=" << cached.upload.stagingAllocatedBytes
              << " elapsedMs=" << cached.milliseconds << " p50Ms=" << cached.medianMs << " p95Ms=" << cached.p95Ms << '\n';
    std::cout << "Bounded buffer upload contracts passed\n";
    return 0;
}
#else
int main() { return 77; }
#endif
