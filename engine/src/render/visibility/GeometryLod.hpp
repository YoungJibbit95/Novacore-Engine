#pragma once

#include "novacore/math/Types.hpp"
#include "CameraCulling.hpp"

#include <algorithm>
#include <cmath>
#include <cstdint>

namespace novacore::render::detail {

enum class GeometryLod : std::uint8_t { Full, Medium, Far };

[[nodiscard]] inline GeometryLod geometryLodForProjectedSize(float projectedSquared, float distanceSquared,
    float fullPixels, float mediumPixels) {
    if (!(projectedSquared > 0.0F && distanceSquared > 0.0F) || !std::isfinite(distanceSquared)) return GeometryLod::Full;
    if (projectedSquared >= distanceSquared * fullPixels * fullPixels) return GeometryLod::Full;
    if (projectedSquared >= distanceSquared * mediumPixels * mediumPixels) return GeometryLod::Medium;
    return GeometryLod::Far;
}

// Radial distance keeps off-screen caster LOD stable as the camera rotates.
[[nodiscard]] inline GeometryLod geometryLodForCoverage(math::Vec3 toCenter, float heightMeters,
                                                        float pixelsAtOneMeter, bool shadow) {
    if (!(heightMeters > 0.0F && pixelsAtOneMeter > 0.0F)) return GeometryLod::Full;
    const float projectedHeight = heightMeters * pixelsAtOneMeter;
    return geometryLodForProjectedSize(projectedHeight * projectedHeight, toCenter.lengthSquared(),
                                       shadow ? 240.0F : 165.0F, shadow ? 115.0F : 80.0F);
}

struct ScreenLodChoice final {
    GeometryLod target = GeometryLod::Full;
    GeometryLod finest = GeometryLod::Full;
    bool valid = false;

    [[nodiscard]] GeometryLod withPrevious(GeometryLod previous) const {
        return std::clamp(previous, finest, target);
    }
};

// A radial sphere underestimates coverage near the edge of a wide view
// and overestimates it along the length of a narrow prop. Bound both
// projected spans directly in the same clip transform used for drawing.
[[nodiscard]] inline ScreenLodChoice screenLodChoice(const CameraBounds& local, const Mat4& clip,
    std::uint32_t displayWidth, std::uint32_t displayHeight) {
    if (!local.valid || !displayWidth || !displayHeight ||
        !(local.extent.x >= 0 && local.extent.y >= 0 && local.extent.z >= 0)) return {};
    const auto row = [&](int axis) { return math::Vec3{clip.at(axis,0), clip.at(axis,1), clip.at(axis,2)}; };
    const auto support = [&](math::Vec3 v) {
        return dotVec3({std::abs(v.x), std::abs(v.y), std::abs(v.z)}, local.extent);
    };
    const auto depthAxis = row(3);
    const float w = dotVec3(depthAxis, local.center) + clip.at(3,3);
    const float depthExtent = support(depthAxis);
    if (!std::isfinite(w) || !std::isfinite(depthExtent)) return {};
    if (w + depthExtent <= 0.0F) return {GeometryLod::Far, GeometryLod::Far, false};

    // Protect small props and foliage through close approaches, measured
    // from the front of the transformed bound. In the perspective clip
    // matrix W is camera-space depth in metres. This includes eye crossings.
    constexpr float fullDetailDepth = 5.0F;
    const float nearest = w - depthExtent;
    if (nearest <= fullDetailDepth) return {GeometryLod::Full, GeometryLod::Full, true};

    // For center (x,w) and any box offset (dx,dw), the NDC offset is
    // (w*dx - x*dw) / (w*(w+dw)). Bound the numerator over the box and
    // take the nearest denominator. The factor 2 cancels the half viewport.
    const auto span = [&](int axis, std::uint32_t pixels) {
        const auto direction = row(axis);
        const float center = dotVec3(direction, local.center) + clip.at(axis,3);
        return static_cast<float>(pixels) * support(direction * w - depthAxis * center);
    };
    // Choose the same geometry when rendering below display resolution.
    const float x = span(0, displayWidth);
    const float y = span(1, displayHeight);
    if (!std::isfinite(x) || !std::isfinite(y)) return {};
    const float projected = std::max(x, y);
    const float denominator = w * nearest;
    if (!(projected > 0) || !std::isfinite(denominator * denominator)) return {};
    const auto target = geometryLodForProjectedSize(projected * projected, denominator * denominator, 105.0F, 52.0F);
    // Promote immediately. Only delay demotion by about 6% of each
    // threshold, including the close-approach guard for small props.
    const auto finest = nearest <= 5.3F || projected >= denominator * 99.0F ? GeometryLod::Full :
                        projected >= denominator * 49.0F ? GeometryLod::Medium : GeometryLod::Far;
    return {target, std::min(finest, target), true};
}

[[nodiscard]] inline GeometryLod geometryLodForScreenBounds(const CameraBounds& local, const Mat4& clip,
    std::uint32_t displayWidth, std::uint32_t displayHeight) {
    return screenLodChoice(local, clip, displayWidth, displayHeight).target;
}

// Off-screen casters retain a rotation-independent scaled sphere.
[[nodiscard]] inline GeometryLod geometryLodForShadowBounds(const CameraBounds& local, const Mat4& model,
    math::Vec3 scale, math::Vec3 eye, float pixelsAtOneMeter) {
    if (!local.valid || !(pixelsAtOneMeter > 0.0F)) return GeometryLod::Full;
    const math::Vec3 radius{local.extent.x * scale.x, local.extent.y * scale.y, local.extent.z * scale.z};
    const auto toCenter = transformAffinePoint(model, local.center) - eye;
    const float radiusSquared = radius.lengthSquared();
    const float distanceSquared = toCenter.lengthSquared();
    if (!std::isfinite(radiusSquared) || distanceSquared <= radiusSquared) return GeometryLod::Full;
    return geometryLodForProjectedSize(4.0F * radiusSquared * pixelsAtOneMeter * pixelsAtOneMeter,
                                       distanceSquared, 240.0F, 115.0F);
}

} // namespace novacore::render::detail
