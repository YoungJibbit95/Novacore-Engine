#pragma once

#include "../environment/SkyEnvironment.hpp"

namespace novacore::render::detail {

// Approximate the directional part of diffuse irradiance from the authored
// gradient. The mean elevation cosine under a cosine-weighted hemisphere is
// 2/3. Omit clouds from these two samples so a single azimuth cannot bias an
// entire hemisphere. The direct light already accounts for cloud shadows.
[[nodiscard]] inline std::array<float, 4> hemisphereAmbientSlope(const RenderSky& sky) {
    auto gradient = skyRadianceSnapshot(sky);
    if (!gradient || gradient->exposure <= 0.F) return {};
    gradient->clouds = 0.F;
    constexpr float horizontal = 0.74535599F; // sqrt(1 - (2/3)^2)
    const auto upper = skyRadiance(*gradient, {horizontal, 2.F / 3.F, 0});
    const auto lower = skyRadiance(*gradient, {horizontal, -2.F / 3.F, 0});
    // Keep walls at authored ambient and preserve the hemispheric mean.
    // The soft floor suppresses color shifts from very dim sky channels.
    const auto slope = [](float up, float down) {
        return 0.5F * (up - down) / (up + down + 0.12F);
    };
    return {slope(upper.x, lower.x), slope(upper.y, lower.y), slope(upper.z, lower.z), 0};
}

} // namespace novacore::render::detail
