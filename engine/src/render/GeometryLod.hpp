#pragma once

#include "novacore/math/Types.hpp"

#include <cmath>
#include <cstdint>

namespace novacore::render::detail {

enum class GeometryLod : std::uint8_t { Full, Medium, Far };

// Radial distance keeps caster LOD defined off-screen and stable when the
// camera rotates. Pixel coverage follows camera zoom and output resolution.
[[nodiscard]] inline GeometryLod geometryLodForCoverage(math::Vec3 toCenter, float heightMeters,
                                                        float pixelsAtOneMeter, bool shadow) {
    if (!(heightMeters > 0.0F && pixelsAtOneMeter > 0.0F)) return GeometryLod::Full;
    const float distanceSquared = toCenter.lengthSquared();
    if (!(distanceSquared > 0.0F) || !std::isfinite(distanceSquared)) return GeometryLod::Full;
    const float projectedHeight = heightMeters * pixelsAtOneMeter;
    const float fullPixels = shadow ? 240.0F : 165.0F;
    const float mediumPixels = shadow ? 115.0F : 80.0F;
    if (projectedHeight * projectedHeight >= distanceSquared * fullPixels * fullPixels) return GeometryLod::Full;
    if (projectedHeight * projectedHeight >= distanceSquared * mediumPixels * mediumPixels) return GeometryLod::Medium;
    return GeometryLod::Far;
}

} // namespace novacore::render::detail
