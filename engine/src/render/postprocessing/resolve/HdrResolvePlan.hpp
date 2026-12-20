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
    std::uint32_t encodeSrgb;
    std::uint32_t flags;
    static constexpr std::uint32_t inspect = 1U;
    static constexpr std::uint32_t upscale = 2U;
};

[[nodiscard]] constexpr HdrResolveSettings hdrResolveSettings(bool unorm, bool inspection, bool scaled) {
    return {unorm ? 1U : 0U,
            (inspection ? HdrResolveSettings::inspect : 0U) |
            (scaled ? HdrResolveSettings::upscale : 0U)};
}
} // namespace novacore::render::detail
