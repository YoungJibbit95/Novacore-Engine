#pragma once

#include "../../camera/CameraMath.hpp"
#include <algorithm>
#include <cmath>

namespace novacore::render::detail {
inline constexpr std::uint32_t hdrLevels = 5;
inline constexpr std::uint32_t hdrMeter = 4U, hdrScatter = 8U;

inline std::uint32_t adaptiveHdrFlags(const RenderFrameInfo& frame, std::uint32_t bloomFlags) {
    if (!frame.camera3D.enabled || frame.debugView != RenderDebugView::Lit || frame.menuBackdropBlur > 0) return 0;
    return (frame.adaptiveExposure ? hdrMeter : 0U) |
        (frame.multiscaleBloom && (bloomFlags & 0xfff0U) ? hdrScatter : 0U);
}

struct HdrExposureView final {
    RenderCamera3D camera{};
    std::uint64_t scene{};
    bool valid{};
    bool reset{};
};

inline float exposureStep(const HdrExposureView& prior, const HdrExposureView& now, float seconds) {
    if (!prior.valid || now.reset || prior.scene != now.scene || !std::isfinite(seconds) ||
        seconds < 0.F || seconds > 0.25F) return -1.F;
    const auto& a = prior.camera;
    const auto& b = now.camera;
    const auto axes = cameraFrame(a), next = cameraFrame(b);
    if ((a.position - b.position).lengthSquared() >= 4.F ||
        dotVec3(axes.forward, next.forward) < .94F || dotVec3(axes.up, next.up) < .94F ||
        std::abs(a.verticalFovDegrees - b.verticalFovDegrees) >= 5.F) return -1.F;
    return seconds;
}

// Pixel payload. Vulkan allocation sizes including tiling and alignment are
// measured separately. Two independent 1x1 targets avoid feedback loops.
inline constexpr std::uint64_t adaptiveHdrPayload(std::uint32_t width, std::uint32_t height) {
    std::uint64_t pixels = 2;
    for (unsigned i = 0; i < hdrLevels; ++i) {
        width = std::max(width / 2U, 1U);
        height = std::max(height / 2U, 1U);
        pixels += std::uint64_t(width) * height;
    }
    return pixels * 8U;
}
} // namespace novacore::render::detail
