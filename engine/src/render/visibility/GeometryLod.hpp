#pragma once

#include "novacore/math/Types.hpp"
#include "../CameraCulling.hpp"

#include <cmath>
#include <cstdint>

namespace novacore::render::detail {

enum class GeometryLod : std::uint8_t { Full, Medium, Far };

[[nodiscard]] inline GeometryLod geometryLodForProjectedSize(float projectedSquared, float distanceSquared, bool shadow) {
    if (!(projectedSquared > 0.0F && distanceSquared > 0.0F) || !std::isfinite(distanceSquared)) return GeometryLod::Full;
    const float fullPixels = shadow ? 240.0F : 165.0F;
    const float mediumPixels = shadow ? 115.0F : 80.0F;
    if (projectedSquared >= distanceSquared * fullPixels * fullPixels) return GeometryLod::Full;
    if (projectedSquared >= distanceSquared * mediumPixels * mediumPixels) return GeometryLod::Medium;
    return GeometryLod::Far;
}

// Radial distance keeps off-screen caster LOD stable as the camera rotates.
[[nodiscard]] inline GeometryLod geometryLodForCoverage(math::Vec3 toCenter, float heightMeters,
                                                        float pixelsAtOneMeter, bool shadow) {
    if (!(heightMeters > 0.0F && pixelsAtOneMeter > 0.0F)) return GeometryLod::Full;
    const float projectedHeight = heightMeters * pixelsAtOneMeter;
    return geometryLodForProjectedSize(projectedHeight * projectedHeight, toCenter.lengthSquared(), shadow);
}

// Use the enclosing sphere of the scaled box. Its diameter stays constant
// as an instance turns and also covers long, thin or off-origin meshes.
[[nodiscard]] inline GeometryLod geometryLodForBounds(const CameraBounds& local, const Mat4& model,
    math::Vec3 scale, math::Vec3 eye, float pixelsAtOneMeter, bool shadow) {
    if (!local.valid || !(pixelsAtOneMeter > 0.0F)) return GeometryLod::Full;
    const math::Vec3 radius{local.extent.x * scale.x, local.extent.y * scale.y, local.extent.z * scale.z};
    const auto toCenter = transformAffinePoint(model, local.center) - eye;
    const float radiusSquared = radius.lengthSquared();
    const float distanceSquared = toCenter.lengthSquared();
    if (!std::isfinite(radiusSquared) || distanceSquared <= radiusSquared) return GeometryLod::Full;
    return geometryLodForProjectedSize(4.0F * radiusSquared * pixelsAtOneMeter * pixelsAtOneMeter,
                                       distanceSquared, shadow);
}

} // namespace novacore::render::detail
