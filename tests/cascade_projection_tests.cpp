#include "../engine/src/render/lighting/DirectionalShadowMath.hpp"
#include "../engine/src/render/visibility/ShadowReceiverFootprint.hpp"
#include "../engine/src/render/visibility/ShadowReceiverVolume.hpp"

#include <algorithm>
#include <array>
#include <cmath>
#include <cstdlib>
#include <iostream>
#include <limits>

namespace {
using novacore::math::Vec3;
using novacore::render::RenderCamera3D;
namespace detail = novacore::render::detail;

void require(bool condition, const char* message) {
    if (!condition) {
        std::cerr << "Cascade projection failure: " << message << '\n';
        std::exit(EXIT_FAILURE);
    }
}

void checkSnap(Vec3 sun, unsigned side) {
    const auto farMap = detail::directionalShadowCamera({}, sun, 60, side).value();
    const auto nearMap = detail::nearShadowCamera(farMap, {}, side).value();
    const float step = nearMap.texelWorldSize;
    require(4 * step == farMap.texelWorldSize && 4 * nearMap.radius == farMap.radius,
            "near XY must resolve four times as many samples per metre");
    for (float movement : {-0.51F, -0.49F, 0.49F, 0.51F}) {
        const auto eye = (farMap.right + farMap.up) * (movement * step) + farMap.forward * 3;
        const auto farMoved = detail::directionalShadowCamera(eye, sun, 60, side).value();
        const auto nearMoved = detail::nearShadowCamera(farMoved, eye, side).value();
        const float delta = std::round(movement) * 2 / static_cast<float>(side);
        require(nearMoved.viewProjection.at(0, 3) == -delta && nearMoved.viewProjection.at(1, 3) == delta,
                "near centre must snap independently of far texels and light-space depth");
        for (auto axis : {farMap.right, farMap.up}) {
            for (float sign : {-1.F, 1.F}) {
                const auto edge = eye + axis * (sign * nearMoved.receiverDistance);
                const auto clip = detail::transformAffinePoint(nearMoved.viewProjection, edge);
                const float guard = (1 - std::max(std::abs(clip.x), std::abs(clip.y))) * static_cast<float>(side) * .5F;
                require(guard >= 2.45F, "4x4 filter must stay inside the near map after centre snapping");
            }
        }
    }
}

void checkMovingEye(Vec3 sun, unsigned side, float range) {
    RenderCamera3D eye{};
    eye.enabled = true;
    eye.verticalFovDegrees = 82;
    for (int frame = 0; frame < 32; ++frame) {
        const float t = static_cast<float>(frame);
        eye.position = {-43.22F + .29F * t, 1.72F - .03F * t, 18.F + .1F * t};
        eye.yawDegrees = 35.F + 7.F * t;
        eye.pitchDegrees = -25.F + t;
        eye.rollDegrees = 12.F - t;
        const auto farMap = detail::directionalShadowCamera(eye.position, sun, range, side).value();
        const auto nearMap = detail::nearShadowCamera(farMap, eye.position, side).value();
        for (std::size_t column = 0; column < 4; ++column) {
            require(nearMap.viewProjection.at(2, column) == farMap.viewProjection.at(2, column),
                    "depth row must be identical, including the offset");
        }
        auto u = detail::directionalShadowUniforms(farMap, eye, 1920, 1080, .0001F, .0002F, true);
        u.cameraDown[3] = .25F;
        require(u.cascade == std::array<float, 4>{}, "single map must leave cascade disabled");
        detail::setNearShadow(u, farMap, nearMap);
        const auto [scale, dx, dy, end] = u.cascade;
        require(scale == 4 && end == nearMap.receiverDistance && end > .24F * range && end <= .25F * range,
                "resolution gain and guarded split must agree with caster culling");
        require(u.cameraPositionDistance[3] == range && u.lightViewProjection == farMap.viewProjection.value &&
                u.cameraDown[3] == .25F, "far map, range and wind must be preserved");

        const detail::ShadowReceiverVolume volume(eye, 1920, 1080, nearMap);
        const detail::ShadowReceiverFootprint footprint(eye, 1920, 1080, nearMap);
        const auto rays = detail::skyRayBasis(eye, 1920, 1080);
        for (float x : {-1.F, 0.F, 1.F}) for (float y : {-1.F, 0.F, 1.F}) {
            const auto ray = detail::normalizedRenderDirection(rays.forward + rays.right * x + rays.down * y);
            for (float radial : {.8F, .9F, 1.F}) {
                const auto receiver = eye.position + ray * (end * radial);
                const auto farClip = detail::transformAffinePoint(farMap.viewProjection, receiver);
                const auto nearClip = detail::transformAffinePoint(nearMap.viewProjection, receiver);
                const float error = std::max(std::abs(nearClip.x - (scale * farClip.x + dx)),
                                             std::abs(nearClip.y - (scale * farClip.y + dy)));
                require(error * static_cast<float>(side) * .5F < .01F,
                        "shader transform must match caster within 0.01 texel");
                require(std::abs(farClip.x) < 1 && std::abs(farClip.y) < 1 && farClip.z > 0 && farClip.z < 1 &&
                        std::abs(nearClip.x) < 1 && std::abs(nearClip.y) < 1 && nearClip.z == farClip.z,
                        "both maps must cover the whole blend zone");

                // This blocker can be behind the eye or outside the view.
                // A light frustum shortened along Z would lose it.
                const detail::CameraBounds blocker{receiver + farMap.towardSun * (1.6F * range),
                                                    {.03F, .05F, .03F}, true};
                require(detail::shadowCasterBoxVisible(nearMap.viewProjection, blocker.center, blocker.extent) &&
                        volume.intersects(blocker) && footprint.intersects(nearMap.viewProjection, blocker),
                        "a distant caster projecting onto a visible receiver must survive all light tests");
            }
        }
        const auto remote = nearMap.center + nearMap.right * (2 * nearMap.radius);
        constexpr Vec3 extents{.05F, .05F, .05F};
        require(!detail::shadowCasterBoxVisible(nearMap.viewProjection, remote, extents) &&
                detail::shadowCasterBoxVisible(farMap.viewProjection, remote, extents),
                "lateral casters outside the near map must remain far-only");
    }
}
} // namespace

int main() {
    const auto shortMap = detail::directionalShadowCamera({}, {0, 1, 0}, 3.99F, 512).value();
    require(!detail::nearShadowCamera(shortMap, {}, 512), "sub-metre split falls back to one map");
    const auto farMap = detail::directionalShadowCamera({}, {0, 1, 0}, 60, 512).value();
    require(!detail::nearShadowCamera(farMap, {}, 1024) &&
            !detail::nearShadowCamera(farMap, {0, std::numeric_limits<float>::infinity(), 0}, 512),
            "invalid resolution pair or camera must fall back to one map");
    for (unsigned side : {256U, 512U, 1024U, 2048U}) {
        for (Vec3 sun : {Vec3{1, .015F, -.37F}, Vec3{0, 1, 0}, Vec3{-.87F, .54F, -.46F}}) {
            checkSnap(sun, side);
            for (float range : {4.F, 35.F, 60.F, 150.F}) checkMovingEye(sun, side, range);
        }
    }
    std::cout << "Cascade projection checks passed\n";
}
