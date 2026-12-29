#pragma once

#include "CameraCulling.hpp"
#include "../lighting/DirectionalShadowMath.hpp"

#include <algorithm>
#include <cmath>
#include <cstddef>
#include <cstdint>
#include <limits>

namespace novacore::render::detail {

// Surface shadow sampling stops at receiverDistance. Solar fog also stops
// there, even when the end of the fog segment is more distant. Under the
// orthographic light both regions project inside a disk around the projected
// eye. Extruding a receiver towards the sun changes only light Z. Never use
// distance to the eye in 3D or distance to the snapped map centre here.
class ShadowReceiverFootprint final {
public:
    enum class Decision { Keep, Refine, Reject };

    ShadowReceiverFootprint(const RenderCamera3D& eye, std::uint32_t width, std::uint32_t height,
                            const DirectionalShadowCamera& light) {
        if (!eye.enabled || !width || !height || !validShadowReceiverCamera(eye) ||
            !(light.texelWorldSize > 0) || !(light.receiverDistance > 0) || !(light.radius > 0) ||
            !std::isfinite(light.radius) || !finiteVec3(light.right) || !finiteVec3(light.up)) return;
        origin_ = eye.position;
        right_ = light.right;
        up_ = light.up;
        clipEye_ = transformAffinePoint(light.viewProjection, origin_);
        // A 4x4 PCF gather reaches two texels per axis (fog uses 2x2).
        // Six radial texels also cover raster rounding and subpixel offsets.
        radius_ = light.receiverDistance + 6.0F * light.texelWorldSize +
            roundoff * (1.0F + magnitude(origin_) + light.radius);
        clipRadius_ = radius_ / light.radius;
        enabled_ = finiteVec3(clipEye_) && std::isfinite(radius_) && std::isfinite(clipRadius_);
    }

    // Test the placement before any TRS or light matrix construction.
    // The L1 norm of the farthest scaled corner bounds its Euclidean radius
    // about the pivot for every rotation, including off-centre mirrored props.
    // A pivot in the disk is an inexpensive conservative accept, not proof
    // that the bound is wholly inside the disk.
    [[nodiscard]] Decision classifyPivot(const CameraBounds& local, math::Vec3 position, math::Vec3 scale) const {
        if (!enabled_ || !local.valid) return Decision::Keep;
        const auto delta = position - origin_;
        const float x = dotVec3(right_, delta);
        const float y = dotVec3(up_, delta);
        const float distanceSquared = x * x + y * y;
        if (!(distanceSquared > radius_ * radius_) || !std::isfinite(distanceSquared) ||
            !usable(local) || !finiteVec3(scale)) return Decision::Keep;
        const float reach = (std::abs(local.center.x) + local.extent.x) * std::abs(scale.x) +
                            (std::abs(local.center.y) + local.extent.y) * std::abs(scale.y) +
                            (std::abs(local.center.z) + local.extent.z) * std::abs(scale.z);
        const float limit = radius_ + reach + roundoff * (magnitude(position) + reach);
        if (!std::isfinite(limit)) return Decision::Keep;
        return distanceSquared > limit * limit ? Decision::Reject : Decision::Refine;
    }

    // At the rim use the existing caster matrix. The projected box lies
    // inside these two intervals. Its enclosing rectangle's closest point
    // must miss the entire padded disk before any geometry can be dropped.
    [[nodiscard]] bool intersects(const Mat4& lightFromLocal, const CameraBounds& box) const {
        if (!enabled_ || !usable(box)) return true;
        const auto gap = [&](std::size_t row, float eye) {
            const float a = lightFromLocal.at(row, 0), b = lightFromLocal.at(row, 1);
            const float c = lightFromLocal.at(row, 2), t = lightFromLocal.at(row, 3);
            const float x = a * box.center.x, y = b * box.center.y, z = c * box.center.z;
            const float support = std::abs(a) * box.extent.x + std::abs(b) * box.extent.y +
                                  std::abs(c) * box.extent.z;
            const float pad = roundoff * (1.0F + std::abs(x) + std::abs(y) + std::abs(z) +
                                           std::abs(t) + support + std::abs(eye));
            const float separation = std::abs(x + y + z + t - eye) - support - pad;
            return std::isfinite(separation) ? std::max(separation, 0.0F) :
                                               std::numeric_limits<float>::infinity();
        };
        const float x = gap(0, clipEye_.x), y = gap(1, clipEye_.y);
        const float distanceSquared = x * x + y * y;
        return !std::isfinite(distanceSquared) || distanceSquared <= clipRadius_ * clipRadius_;
    }

private:
    [[nodiscard]] static float magnitude(math::Vec3 p) {
        return std::abs(p.x) + std::abs(p.y) + std::abs(p.z);
    }

    [[nodiscard]] static bool usable(const CameraBounds& box) {
        return box.valid && finiteVec3(box.center) && finiteVec3(box.extent) &&
            box.extent.x >= 0 && box.extent.y >= 0 && box.extent.z >= 0;
    }

    static constexpr float roundoff = 128.0F * std::numeric_limits<float>::epsilon();
    math::Vec3 origin_{}, right_{}, up_{}, clipEye_{};
    float radius_{}, clipRadius_{};
    bool enabled_{};
};

} // namespace novacore::render::detail
