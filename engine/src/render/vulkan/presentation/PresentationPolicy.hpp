#pragma once

#include <vulkan/vulkan.h>

#include <algorithm>
#include <array>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <optional>
#include <string_view>

namespace novacore::render::detail {

struct PresentationPolicy final {
    VkPresentModeKHR mode;
    const char* requested;
    std::uint32_t normalImages;
    std::uint32_t images;
};

// Keep the normal min+1 policy and two graphics slots. Only an explicit
// mailbox experiment may add a fourth image for presentation ownership.
[[nodiscard]] constexpr PresentationPolicy choosePresentation(
    std::string_view request, bool mailbox, bool immediate, std::uint32_t minimum, std::uint32_t maximum) {
    const auto limit = maximum ? maximum : std::numeric_limits<std::uint32_t>::max();
    const auto normal = minimum < limit ? minimum + 1U : minimum;
    const auto mode = request == "immediate" && immediate ? VK_PRESENT_MODE_IMMEDIATE_KHR :
                      mailbox ? VK_PRESENT_MODE_MAILBOX_KHR : VK_PRESENT_MODE_FIFO_KHR;
    const bool fourth = request == "mailbox4" && mode == VK_PRESENT_MODE_MAILBOX_KHR && normal == 3 && limit >= 4;
    return {mode, request == "immediate" ? "immediate" : request == "mailbox4" ? "mailbox4" : "auto",
            normal, fourth ? 4U : normal};
}

// Drop at most one optional request per retry. Creation uses only timing
// flags, and a lost device or surface needs the caller's recovery path.
enum class SwapchainRetry { Stop, NormalImages, WithoutTiming };

[[nodiscard]] inline SwapchainRetry retrySwapchain(VkResult result, VkSwapchainCreateInfoKHR& info,
                                                   std::uint32_t normalImages) {
    if (result == VK_SUCCESS || result == VK_ERROR_DEVICE_LOST || result == VK_ERROR_SURFACE_LOST_KHR ||
        result == VK_ERROR_NATIVE_WINDOW_IN_USE_KHR) return SwapchainRetry::Stop;
    if (info.minImageCount > normalImages &&
        (result == VK_ERROR_OUT_OF_DEVICE_MEMORY || result == VK_ERROR_OUT_OF_HOST_MEMORY)) {
        info.minImageCount = normalImages;
        return SwapchainRetry::NormalImages;
    }
    if (!info.flags) return SwapchainRetry::Stop;
    info.flags = 0;
    return SwapchainRetry::WithoutTiming;
}

// Retain the longest CPU-side Present calls. The same submission's graphics
// fence can bracket the call in diagnostic runs. Neither poll proves scan-out.
struct PresentStalls final {
    struct Sample {
        std::uint64_t submitted;
        double ms;
        std::uint32_t image;
        VkResult fence;
        std::optional<VkResult> before;
    };
    std::array<Sample, 32> samples{};
    std::uint64_t count = 0;
    std::size_t stored = 0;

    bool traceEntry = false;

    template<class GetStatus>
    [[nodiscard]] std::optional<VkResult> beforePresent(bool measured, GetStatus getStatus) const {
        if (!traceEntry || !measured) return std::nullopt;
        return getStatus();
    }

    template<class GetStatus>
    void observe(std::uint64_t submitted, double ms, std::uint32_t image, GetStatus getStatus,
                 std::optional<VkResult> before = std::nullopt) {
        if (ms < 6.06) return;
        ++count;
        const Sample sample{submitted, ms, image, getStatus(), before};
        if (stored < samples.size()) {
            samples[stored++] = sample;
        } else {
            auto shortest = std::ranges::min_element(samples, {}, &Sample::ms);
            if (ms > shortest->ms) *shortest = sample;
        }
    }

    void writeAndReset();
};

} // namespace novacore::render::detail
