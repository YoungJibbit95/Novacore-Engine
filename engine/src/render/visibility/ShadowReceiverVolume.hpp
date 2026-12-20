#pragma once

#include "CameraCulling.hpp"
#include "../lighting/DirectionalShadowMath.hpp"

namespace novacore::render::detail {

// A visible point can be shadowed by anything between it and the sun,
// including geometry behind the eye. Bound the cone swept towards the
// light, rather than testing casters against the viewing frustum.
class ShadowReceiverVolume final {
public:
    ShadowReceiverVolume(const RenderCamera3D& eye, std::uint32_t width, std::uint32_t height,
                         const DirectionalShadowCamera& light) : origin_(eye.position) {
        if (!eye.enabled || !width || !height || !validShadowReceiverCamera(eye) ||
            !(light.texelWorldSize > 0) || !(light.receiverDistance > 0)) return;
        const auto basis = cameraFrame(eye);
        const auto projection = cameraProjection(eye, width, height);
        const auto sun = light.towardSun;
        const auto forward = basis.forward;
        const auto x = basis.right * projection.horizontalRayScale;
        const auto y = basis.up * projection.verticalRayScale;
        const std::array corners{forward + x + y, forward + x - y, forward - x + y, forward - x - y};

        // Four texels enclose the 4x4 PCF footprint including rasterization.
        // Expand by a pixel in both axes for temporal projection jitter.
        margin_ = 4 * light.texelWorldSize + 2 * light.receiverDistance *
            (projection.horizontalRayScale / static_cast<float>(width) +
             projection.verticalRayScale / static_cast<float>(height));
        auto side = [&](math::Vec3 n) {
            if (dotVec3(n, sun) >= 0) append(normalizedRenderDirection(n));
        };
        side(forward * projection.horizontalRayScale + basis.right);
        side(forward * projection.horizontalRayScale - basis.right);
        side(forward * projection.verticalRayScale + basis.up);
        side(forward * projection.verticalRayScale - basis.up);
        // Each silhouette edge generates a new plane parallel to the
        // extrusion. Keep it only if all four rays are on its inside.
        for (auto corner : corners) {
            auto n = crossVec3(corner, sun);
            if (n.lengthSquared() <= 0.00001F) continue;
            n = normalizedRenderDirection(n);
            if (dotVec3(n, forward) < 0) n = n * -1.0F;
            if (std::all_of(corners.begin(), corners.end(),
                            [n](auto ray) { return dotVec3(n, ray) >= -0.00001F; })) append(n);
        }
        // Neither the surface filter nor volumetric sun shafts read
        // receivers farther from the eye than the shadow radius.
        append(sun, light.receiverDistance);
    }

    [[nodiscard]] bool intersects(const CameraBounds& box) const {
        if (!count_ || !box.valid || !finiteVec3(box.center) || !finiteVec3(box.extent)) return true;
        const auto delta = box.center - origin_;
        const auto tolerance = margin_ + 16 * std::numeric_limits<float>::epsilon() *
            (std::abs(box.center.x) + std::abs(box.center.y) + std::abs(box.center.z));
        for (std::size_t i = 0; i < count_; ++i) {
            const auto& plane = planes_[i];
            if (dotVec3(plane.normal, delta) + dotVec3(plane.absolute, box.extent)
                    + plane.offset < -tolerance) return false;
        }
        return true;
    }

private:
    void append(math::Vec3 n, float offset = 0) {
        planes_[count_++] = {n, {std::abs(n.x), std::abs(n.y), std::abs(n.z)}, offset};
    }

    std::array<CameraFrustum::Plane, 9> planes_{};
    std::size_t count_{};
    math::Vec3 origin_{};
    float margin_{};
};

} // namespace novacore::render::detail
