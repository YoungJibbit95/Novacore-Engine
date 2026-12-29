#pragma once

#include <algorithm>
#include <cmath>
#include <cstdint>

namespace novacore::render::detail {

// Internal world resolution is fixed for the swapchain lifetime. Keep odd
// dimensions well defined and avoid falling below one pixel in either axis.
[[nodiscard]] inline std::uint32_t hdrDimension(std::uint32_t native, float requested) {
    if (!std::isfinite(requested) || native == 0) return native;
    const auto scale = std::clamp(static_cast<double>(requested), 0.5, 1.0);
    return static_cast<std::uint32_t>(std::round(native * scale));
}

// Fragment constant layout shared with hdr_resolve.frag. Linear output to an
// sRGB attachment is encoded by hardware. Debug values bypass tone mapping.
struct HdrResolveSettings final {
    std::uint32_t encodeSrgb; // bit 0 selects encoding, bits 8..15 carry the detail level.
    std::uint32_t flags;
    static constexpr std::uint32_t inspect = 1U;
    static constexpr std::uint32_t upscale = 2U;
};

// The display threshold is authored against the neutral filmic curve. Invert
// the curve once per frame to extract the corresponding scene-linear radiance.
// Keep the low two bits for inspection/upscale in the existing 8-byte layout.
[[nodiscard]] inline std::uint32_t hdrBloomFlags(float strength, float threshold) {
    if (!std::isfinite(strength) || strength <= 0.0F || !std::isfinite(threshold)) return 0;
    const float t = std::clamp(threshold, 0.0F, 0.99F);
    const float a = 1.46F * (1.0F - t);
    const float b = 0.37F - 0.98F * t;
    const float radiance = (std::sqrt(b * b + 4.0F * a * 0.54F * t) - b) / (2.0F * a);
    const auto gain = static_cast<std::uint32_t>(std::min(strength, 1.0F) * 4095.0F + 0.5F);
    const auto thresholdFixed = static_cast<std::uint32_t>(radiance * 1024.0F + 0.5F);
    return (gain << 4U) | (thresholdFixed << 16U);
}

[[nodiscard]] constexpr HdrResolveSettings hdrResolveSettings(bool unorm, bool inspection, bool scaled,
                                                               std::uint32_t detail = 0) {
    return {(unorm ? 1U : 0U) | (inspection ? 0U : std::min(detail, 255U) << 8U),
            (inspection ? HdrResolveSettings::inspect : 0U) |
            (scaled ? HdrResolveSettings::upscale : 0U)};
}
} // namespace novacore::render::detail
