#include "../engine/src/render/lighting/DirectionalShadowMath.hpp"
#include "../engine/src/render/visibility/ShadowReceiverFootprint.hpp"
#include "../engine/src/render/visibility/ShadowReceiverVolume.hpp"
#include "../engine/src/render/visibility/SpatialIndexRanges.hpp"
#include "../engine/src/render/vulkan/passes/mesh/MeshDrawMath.hpp"
#include "../engine/src/render/vulkan/passes/shadows/ShadowCasterBindings.hpp"

#include <algorithm>
#include <array>
#include <cmath>
#include <cstdlib>
#include <initializer_list>
#include <iostream>
#include <limits>
#include <string_view>
#include <utility>
#include <vector>

namespace {
using novacore::math::Vec3;
namespace render = novacore::render;
namespace detail = novacore::render::detail;
int failures = 0;

void expect(bool condition, std::string_view message) {
    if (!condition) {
        ++failures;
        std::cerr << "[fail] " << message << '\n';
    }
}

bool near(float a, float b, float tolerance = 0.00005F) { return std::abs(a - b) < tolerance; }
bool near(Vec3 a, Vec3 b, float tolerance = 0.00005F) {
    return near(a.x, b.x, tolerance) && near(a.y, b.y, tolerance) && near(a.z, b.z, tolerance);
}

template <typename Sample>
float boxVisibility(Sample sample, int x, int y) {
    float visibility = 0;
    for (int row = -1; row <= 1; ++row) {
        for (int column = -1; column <= 1; ++column) visibility += sample(x + column, y + row);
    }
    return visibility / 9.0F;
}

template <typename Sample>
float gatheredVisibility(Sample sample, float x, float y) {
    const int ix = static_cast<int>(std::floor(x));
    const int iy = static_cast<int>(std::floor(y));
    const float fx = x - static_cast<float>(ix), fy = y - static_cast<float>(iy);
    const float dx = 1 - fx, dy = 1 - fy;
    const auto gather = [sample](int u, int v, std::array<float, 4> weights) {
        return sample(u, v + 1) * weights[0] + sample(u + 1, v + 1) * weights[1]
            + sample(u + 1, v) * weights[2] + sample(u, v) * weights[3];
    };
    return (gather(ix - 1, iy - 1, {dx, 1, dy, dx * dy})
        + gather(ix + 1, iy - 1, {1, fx, fx * dy, dy})
        + gather(ix - 1, iy + 1, {dx * fy, fy, 1, dx})
        + gather(ix + 1, iy + 1, {fy, fx * fy, fx, 1})) / 9.0F;
}

void testBilinearShadowFilter() {
    // Independently blend four original 3x3 box results. The asymmetric map
    // and white border exercise the component ordering of all four gathers.
    const auto asymmetric = [](int x, int y) {
        return x < 0 || x > 7 || y < 0 || y > 7 || ((x + 3 * y + x * y) % 7) < 2 ? 1.0F : 0.0F;
    };
    for (int y = -1; y <= 8; ++y) {
        for (int x = -1; x <= 8; ++x) {
            for (float fy : {0.0F, 0.125F, 0.45F, 0.875F}) {
                for (float fx : {0.0F, 0.25F, 0.55F, 0.9375F}) {
                    const auto left = std::lerp(boxVisibility(asymmetric, x, y), boxVisibility(asymmetric, x, y + 1), fy);
                    const auto right = std::lerp(boxVisibility(asymmetric, x + 1, y),
                                                 boxVisibility(asymmetric, x + 1, y + 1), fy);
                    expect(near(gatheredVisibility(asymmetric, x + fx, y + fy), std::lerp(left, right, fx), 1e-6F),
                           "four gathers exactly blend the original 3x3 PCF, including texture borders");
                }
            }
        }
    }

    constexpr int resolution = 1024;
    const auto light = detail::directionalShadowCamera({}, {0, 1, 0}, 35, resolution);
    expect(light.has_value(), "light camera initializes for thin-occluder sweep");
    if (!light) return;
    expect(light->viewProjection.at(3, 0) == 0 && light->viewProjection.at(3, 1) == 0 &&
           light->viewProjection.at(3, 2) == 0 && light->viewProjection.at(3, 3) == 1,
           "directional light matrix has homogeneous W=1 and needs no perspective divide");
    const auto thinOccluder = [](int x, int) { return x == resolution / 2 ? 0.0F : 1.0F; };
    float nearestStep = 0, smoothStep = 0, lastNearest = 1, lastSmooth = 1, minimum = 1;
    for (int i = -256; i <= 256; ++i) {
        const auto world = light->right * (i * light->texelWorldSize / 64.0F);
        const auto position = detail::transformAffinePoint(light->viewProjection, world);
        const float texel = (position.x * 0.5F + 0.5F) * resolution - 0.5F;
        const auto nearest = boxVisibility(thinOccluder, static_cast<int>(std::floor(texel + 0.5F)), resolution / 2);
        const auto smooth = gatheredVisibility(thinOccluder, texel, resolution * 0.5F - 0.5F);
        nearestStep = std::max(nearestStep, std::abs(nearest - lastNearest));
        smoothStep = std::max(smoothStep, std::abs(smooth - lastSmooth));
        lastNearest = nearest;
        lastSmooth = smooth;
        minimum = std::min(minimum, smooth);
    }
    expect(near(nearestStep, 1.0F / 3) && smoothStep <= 1.0F / (3 * 64) + 0.0001F,
           "fractional camera samples trade the one-texel stair step for continuous coverage");
    expect(near(minimum, 2.0F / 3), "a one-texel caster still reaches the original maximum shadow coverage");
}

void testReceiverPlaneAndSolarPenumbra() {
    render::RenderCamera3D camera{};
    constexpr float angularRadius = 0.52F;
    const Vec3 normal{0, 1, 0};
    for (unsigned resolution : {256U, 1024U, 2048U}) {
        const auto light = detail::directionalShadowCamera({}, {-0.87F, 0.54F, -0.46F}, 35.0F, resolution);
        if (!light) {
            expect(false, "Aurelia directional projection is valid");
            continue;
        }
        const auto constants = detail::directionalShadowUniforms(
            *light, camera, 1536, 864, 0.00006F, 0.00022F, true, angularRadius);
        const float texel = light->texelWorldSize;
        expect(near(constants.cameraRight[3], texel), "receiver plane offset uses the rendered world texel");
        const auto alongPlane = light->up
            - light->towardSun * (detail::dotVec3(light->up, normal) / detail::dotVec3(light->towardSun, normal));
        const auto origin = detail::transformAffinePoint(light->viewProjection, {});
        const auto next = detail::transformAffinePoint(light->viewProjection, alongPlane * -texel);
        const float gradientY = light->viewProjection.at(1, 1) * (0.25F * constants.cameraRight[3])
            / detail::dotVec3(light->towardSun, normal);
        expect(near(next.y - origin.y, 2.0F / resolution, 1e-6F)
                && near(next.z - origin.z, gradientY, 1e-6F),
               "receiver depth advances along the sloped projection by one texel with the Vulkan Y sign");
        // A 0.52 degree disk subtends a ~9.08 cm radius at ten metres.
        const float tenMetresOfDepth = 10.0F / (4.0F * light->radius);
        expect(near(tenMetresOfDepth * constants.towardSun[3] * texel, 0.09076F, 0.00002F),
               "solar penumbra width in metres is independent of shadow resolution");
        const auto fallback = detail::directionalShadowUniforms(
            *light, camera, 1536, 864, 0, 0, true, std::numeric_limits<float>::quiet_NaN());
        expect(std::isfinite(fallback.towardSun[3]) && fallback.towardSun[3] > 0,
               "invalid sun disk uses a finite penumbra scale");
    }
}

void testSettingsAndInvalidInputs() {
    const render::RenderFrameInfo defaults{};
    expect(!defaults.directionalShadows.enabled, "existing frame extraction keeps shadow resources opt-in");
    expect(render::RenderMesh3D{}.castsShadow && render::RenderMesh3D{}.receivesShadow &&
               render::RenderBox3D{}.castsShadow && render::RenderBox3D{}.receivesShadow,
           "ordinary world geometry participates unless the extractor explicitly opts out");
    auto camera = defaults.camera3D;
    expect(detail::validShadowReceiverCamera(camera), "default receiver camera is finite");
    camera.rollDegrees = std::numeric_limits<float>::quiet_NaN();
    expect(!detail::validShadowReceiverCamera(camera), "non-finite camera orientation cannot poison shadow UBOs");
    for (const unsigned resolution : {256U, 512U, 1024U, 2048U}) {
        expect(detail::validDirectionalShadowSettings(resolution, 35, 0.0007F, 0.002F),
               "supported bounded resolution and finite bias/distance are accepted");
    }
    for (const unsigned resolution : {0U, 128U, 513U, 4096U, std::numeric_limits<unsigned>::max()}) {
        expect(!detail::validDirectionalShadowSettings(resolution, 35, 0, 0), "unsupported resolutions are rejected");
    }
    for (const float value :
         {-1.0F, 0.0F, 151.0F, std::numeric_limits<float>::infinity(), std::numeric_limits<float>::quiet_NaN()}) {
        expect(!detail::validDirectionalShadowSettings(1024, value, 0, 0),
               "invalid/non-finite receiver distances are rejected");
    }
    expect(!detail::validDirectionalShadowSettings(1024, 35, -0.001F, 0), "negative depth bias is rejected");
    expect(!detail::validDirectionalShadowSettings(1024, 35, 0, 0.051F), "excessive normal bias is rejected");
    expect(!detail::validDirectionalShadowSettings(1024, 35, std::numeric_limits<float>::quiet_NaN(), 0),
           "non-finite depth bias is rejected before uniform upload");
    expect(!detail::directionalShadowCamera({}, {}, 35, 1024), "zero sun direction is rejected");
    expect(!detail::directionalShadowCamera({0, std::numeric_limits<float>::infinity(), 0}, {0, 1, 0}, 35, 1024),
           "non-finite camera position is rejected");
}

void testInstanceBoundsAndIndependentOcclusion() {
    detail::MeshBounds bounds{};
    bounds.include({-2, -1, -3});
    bounds.include({4, 5, 7});
    // Independently written affine instance: Y +90 degrees, scale (2,.5,-3),
    // translation (10,20,30). Its world center is (-6+10,1+20,-2+30).
    auto instance = detail::identity();
    instance.at(0, 0) = 0;
    instance.at(0, 2) = -3;
    instance.at(1, 1) = 0.5F;
    instance.at(2, 0) = -2;
    instance.at(2, 2) = 0;
    instance.at(0, 3) = 10;
    instance.at(1, 3) = 20;
    instance.at(2, 3) = 30;
    auto clipFromWorld = detail::identity();
    clipFromWorld.at(0, 0) = 0.01F;
    clipFromWorld.at(1, 1) = 0.25F;
    clipFromWorld.at(1, 3) = -7.0F; // lower Y plane at world height 24
    clipFromWorld.at(2, 2) = 0.01F;
    const auto lightFromLocal = detail::multiply(clipFromWorld, instance);
    expect(!detail::shadowCasterBoundsVisible(lightFromLocal, bounds),
           "signed nonuniform scale, rotation and translation place the entire bind pose below the light volume");
    expect(!detail::shadowCasterBoundsVisible(lightFromLocal, {}), "empty primitives produce no phantom caster bounds");
    // A moving CPU-skinned surface must move its conservative bound, rather
    // than retaining the bind-pose AABB. The backend updates each safe slot
    // together with the corresponding successful vertex-buffer write.
    detail::MeshBounds animated{};
    animated.include({-2, -1, -3});
    animated.include({4, 15, 7});
    expect(detail::shadowCasterBoundsVisible(lightFromLocal, animated),
           "a limb added by the current skinned pose reaches above the lower light plane");
    auto invalid = lightFromLocal;
    invalid.at(0, 0) = std::numeric_limits<float>::infinity();
    expect(!detail::shadowCasterBoundsVisible(invalid, animated), "non-finite affine transforms are rejected");

    // Sun at +Y: the horizontal occluder y=4 is closer to the light than the
    // receiver y=0. Verify numeric depth independently of the helper's basis.
    const auto light = detail::directionalShadowCamera({}, {0, 1, 0}, 35, 1024);
    expect(light.has_value(), "independent planar occlusion fixture has a valid light camera");
    if (light) {
        const auto receiver = detail::transformAffinePoint(light->viewProjection, {0, 0, 0});
        const auto occluder = detail::transformAffinePoint(light->viewProjection, {0, 4, 0});
        expect(near(receiver.z, 0.5F) && near(occluder.z, 0.5F - 4 / (4 * light->radius)),
               "light depth follows world sun elevation with a known four-metre blocker");
        const auto frontReceiver = detail::transformAffinePoint(light->viewProjection, {0, 5, 0});
        expect(occluder.z < receiver.z - 0.0007F && frontReceiver.z - 0.0007F <= occluder.z,
               "LESS_OR_EQUAL comparison shadows behind the blocker and keeps the front surface lit");
    }
}

void testWorldLightProjectionAndCoverage() {
    const Vec3 camera{3.123F, 1.71F, -8.975F};
    for (const auto sun : {Vec3{0, 1, 0}, Vec3{0, -1, 0}, Vec3{0, 0, 1}, Vec3{0.397131F, 0.342020F, 0.851651F}}) {
        const auto light = detail::directionalShadowCamera(camera, sun, 35, 1024);
        expect(light.has_value(), "sun light basis is defined at vertical sun angles");
        if (!light) {
            continue;
        }
        expect(near(light->towardSun.lengthSquared(), 1), "world toward-sun direction is normalized");
        expect(near(detail::dotVec3(light->right, light->up), 0) &&
                   near(detail::dotVec3(light->up, light->forward), 0),
               "light frame is orthogonal");
        const auto center = detail::transformAffinePoint(light->viewProjection, light->center);
        const auto nearSun = detail::transformAffinePoint(light->viewProjection, light->center + light->towardSun * 5);
        expect(near(center.x, 0) && near(center.y, 0) && near(center.z, 0.5F), "light center projects to mid depth");
        expect(near(nearSun.x, center.x) && near(nearSun.y, center.y) && nearSun.z < center.z,
               "surface toward the world sun occludes a receiver behind it");
        const auto upper = detail::transformAffinePoint(light->viewProjection, light->center + light->up * 1);
        expect(upper.y < 0, "light projection uses Vulkan's downward framebuffer Y");
        for (int i = 0; i <= 20; ++i) {
            for (int j = 0; j <= 20; ++j) {
                const float theta = static_cast<float>(i) * 3.14159265358979323846F / 20;
                const float phi = static_cast<float>(j) * 6.28318530717958647692F / 20;
                const Vec3 direction{std::sin(theta) * std::cos(phi), std::cos(theta), std::sin(theta) * std::sin(phi)};
                const auto edge = detail::transformAffinePoint(light->viewProjection, camera + direction * 35);
                expect(std::abs(edge.x) <= 1.00001F && std::abs(edge.y) <= 1.00001F && edge.z >= 0 && edge.z <= 1,
                       "texel-snapped map contains the entire configured camera-centred receiver sphere");
            }
        }
    }
}

void testTexelStabilityAndConservativeCasterCulling() {
    const auto light = detail::directionalShadowCamera({}, {0.4F, 0.3F, 0.85F}, 35, 1024);
    expect(light.has_value(), "light camera initializes for stability tests");
    if (!light) {
        return;
    }
    const auto moved =
        detail::directionalShadowCamera(light->right * (light->texelWorldSize * 0.2F), light->towardSun, 35, 1024);
    expect(moved.has_value(), "sub-texel translated light camera initializes");
    if (moved) {
        for (std::size_t column = 0; column < 4; ++column) {
            expect(near(light->viewProjection.at(0, column), moved->viewProjection.at(0, column)) &&
                       near(light->viewProjection.at(1, column), moved->viewProjection.at(1, column)),
                   "sub-texel camera movement leaves the snapped shadow footprint unchanged");
        }
    }
    const auto& lightFromWorld = light->viewProjection;
    expect(detail::shadowCasterBoxVisible(lightFromWorld, {}, {}), "receiver center is a visible caster candidate");
    expect(detail::shadowCasterBoxVisible(lightFromWorld, light->towardSun * 50, {1, 1, 1}),
           "off-camera caster toward sun remains eligible to shadow the receiver sphere");
    const Vec3 halfExtents{0.5F, 0.5F, 0.5F};
    const auto projectedHalf = [halfExtents](Vec3 axis) {
        return std::abs(axis.x) * halfExtents.x + std::abs(axis.y) * halfExtents.y + std::abs(axis.z) * halfExtents.z;
    };
    for (const Vec3 axis : {light->right, light->up}) {
        for (const float sign : {-1.0F, 1.0F}) {
            const float tangent = light->radius + projectedHalf(axis);
            expect(detail::shadowCasterBoxVisible(lightFromWorld, axis * (tangent * sign), halfExtents),
                   "caster tangent to a light XY plane is conservatively retained");
            expect(!detail::shadowCasterBoxVisible(lightFromWorld, axis * ((tangent + 0.01F) * sign), halfExtents),
                   "caster wholly beyond a light XY plane is culled");
        }
    }
    for (const float sign : {-1.0F, 1.0F}) {
        const float tangent = 2 * light->radius + projectedHalf(light->forward);
        expect(!detail::shadowCasterBoxVisible(lightFromWorld, light->forward * ((tangent + 0.01F) * sign), halfExtents),
               "caster beyond the finite light-depth extrusion is culled");
    }
    expect(!detail::shadowCasterBoxVisible(lightFromWorld, {}, {0, 0, std::numeric_limits<float>::infinity()}),
           "invalid box extents are rejected");
}

void testLongThinCastersOutsideTheLightVolume() {
    const auto light = detail::directionalShadowCamera({}, {0, 1, 0}, 35, 1024);
    if (!light) {
        expect(false, "overhead light for the narrow wall fixture initializes");
        return;
    }
    const Vec3 halfExtents{0.15F, 0.55F, 22.0F};
    const auto outside = light->center + light->right * (light->radius + 0.25F);
    const auto inside = light->center + light->right * (light->radius + 0.10F);
    expect(!detail::shadowCasterBoxVisible(light->viewProjection, outside, halfExtents),
           "the narrow wall outside the light volume is culled even though its 22 m bounding sphere intersects");
    expect(detail::shadowCasterBoxVisible(light->viewProjection, inside, halfExtents),
           "an edge of the long wall touching the light volume still casts a shadow");
}

void testWorldReconstructionAndUniformContract() {
    for (const float fov : {40.0F, 55.0F, 74.0F, 105.0F, 110.0F}) {
        for (const auto extent : {std::array<unsigned, 2>{1280, 720}, std::array<unsigned, 2>{720, 1280}}) {
            render::RenderCamera3D camera{};
            camera.position = {12, 1.7F, -9};
            camera.yawDegrees = 37;
            camera.pitchDegrees = -21;
            camera.rollDegrees = 15;
            camera.verticalFovDegrees = fov;
            const auto light = detail::directionalShadowCamera(camera.position, {0.4F, 0.3F, 0.85F}, 35, 1024);
            if (!light) {
                expect(false, "light camera initializes for uniform test");
                continue;
            }
            const auto constants =
                detail::directionalShadowUniforms(*light, camera, extent[0], extent[1], 0.0007F, 0.002F, true);
            const auto disabled =
                detail::directionalShadowUniforms(*light, camera, extent[0], extent[1], 0.0007F, 0.002F, false);
            expect(constants.parameters[3] == 1 && disabled.parameters[3] == 0,
                   "per-draw receiver opt-out has an explicit disabled uniform entry");
            expect(near(constants.parameters[2], 1.0F / 1024) && constants.cameraPositionDistance[3] == 35,
                   "PCF texel size and receiver distance describe the real map");
            const auto vp = detail::cameraViewProjection(camera, extent[0], extent[1]);
            for (const Vec3 world : {Vec3{0, 0, 0}, Vec3{33, 4, 21}, Vec3{-17, 2, 120}, Vec3{4, -3, -2}}) {
                const std::array<float, 4> input{world.x, world.y, world.z, 1};
                std::array<float, 4> clip{};
                for (std::size_t row = 0; row < 4; ++row) {
                    for (std::size_t column = 0; column < 4; ++column) {
                        clip[row] += vp.at(row, column) * input[column];
                    }
                }
                const Vec3 reconstructed{
                    camera.position.x + constants.cameraRight[0] * clip[0] + constants.cameraDown[0] * clip[1] +
                        constants.cameraForward[0] * clip[3],
                    camera.position.y + constants.cameraRight[1] * clip[0] + constants.cameraDown[1] * clip[1] +
                        constants.cameraForward[1] * clip[3],
                    camera.position.z + constants.cameraRight[2] * clip[0] + constants.cameraDown[2] * clip[1] +
                        constants.cameraForward[2] * clip[3],
                };
                expect(near(world, reconstructed, 0.0003F),
                       "shadow receiver reconstructs actual world geometry under FOV/aspect/yaw/pitch/roll without "
                       "reapplying a node/model transform");
                expect(near(detail::transformAffinePoint(light->viewProjection, world),
                            detail::transformAffinePoint(light->viewProjection, reconstructed)),
                       "caster and receiver use the same light projection");
            }
        }
    }
    detail::MeshBounds bounds{};
    expect(!bounds.valid, "empty mesh has no caster bounds");
    bounds.include({2, -1, 3});
    bounds.include({-3, 2, 1});
    expect(bounds.valid && near(bounds.minimum, {-3, -1, 1}) && near(bounds.maximum, {2, 2, 3}),
           "caster bounds preserve actual cooked/current skinned vertex positions");
}
void testDirectionalCasterIndexRanges() {
    // A vertical sun can see a blocker behind a forward-looking player's eye.
    const auto light = detail::directionalShadowCamera({}, {0, 1, 0}, 12.0F, 512);
    const auto clip = detail::cameraFrustum(light->viewProjection);
    const detail::CameraBounds behindEye{{0, 1, -3}, {.5F,.5F,.5F}, true};
    const detail::CameraBounds outsideLight{{30, 1, -3}, {.5F,.5F,.5F}, true};
    const detail::CameraBounds crossingEdge{{light->radius, 1, -3}, {1,.5F,.5F}, true};
    const std::array<detail::BoundedMeshIndexRange, 4> ranges{{
        {{0,768}, outsideLight}, {{768,768}, behindEye}, {{1536,768}, crossingEdge}, {{2304,768}, outsideLight}
    }};
    const auto selected = detail::selectVisibleIndexRanges(ranges, clip);
    expect(selected.drawCount == 1 && selected.ranges[0].firstIndex == 768 && selected.submittedIndices == 1536,
           "light-volume index trimming preserves off-camera casters and boundary-crossing triangles");
}

void testSweptShadowReceivers() {
    render::RenderCamera3D eye{};
    eye.enabled = true;
    eye.position = {14, 1, -22};
    eye.verticalFovDegrees = 74;
    const auto overhead = *detail::directionalShadowCamera(eye.position, {0, 1, 0}, 35, 2048);
    const detail::ShadowReceiverVolume cone(eye, 1920, 1080, overhead);
    const auto forward = detail::cameraFrame(eye).forward;
    detail::CameraBounds rear{eye.position - forward * 5, {1, 1, 1}, true};
    expect(!cone.intersects(rear), "reject a caster behind the eye under overhead sunlight");
    const auto rearSun = *detail::directionalShadowCamera(eye.position, forward * -1, 35, 2048);
    expect(detail::ShadowReceiverVolume(eye, 1920, 1080, rearSun).intersects(rear),
           "the same caster projects into view with sunlight from behind");
    expect(detail::ShadowReceiverVolume(eye, 0, 0, overhead).intersects(rear), "empty viewport fails open");
    rear.extent = {6, 6, 6};
    expect(cone.intersects(rear), "a large bound straddling a plane stays visible");
    rear.valid = false;
    rear.extent = {};
    expect(cone.intersects(rear), "uncertified bounds fail open");

    eye.yawDegrees = 37;
    eye.pitchDegrees = -18;
    eye.rollDegrees = 15;
    const auto basis = detail::cameraFrame(eye);
    for (const auto width : {480U, 1920U}) for (const auto resolution : {256U, 512U, 2048U}) {
        const auto scale = detail::cameraProjection(eye, width, 1080);
        for (auto sun : {Vec3{-0.87F, 0.54F, -0.46F}, Vec3{0, 1, 0}, basis.forward,
                         basis.forward * -1, basis.right, basis.up}) {
            const auto light = *detail::directionalShadowCamera(eye.position, sun, 35, resolution);
            const detail::ShadowReceiverVolume volume(eye, width, 1080, light);
            const detail::ShadowReceiverFootprint footprint(eye, width, 1080, light);
            for (float x : {-1.0F, 0.0F, 1.0F}) for (float y : {-1.0F, 0.0F, 1.0F}) {
                const auto ray = detail::normalizedRenderDirection(basis.forward +
                    basis.right * (x * scale.horizontalRayScale) + basis.up * (y * scale.verticalRayScale));
                for (float depth : {0.01F, 12.0F, 35.0F}) for (float travel : {0.0F, 8.0F, 60.0F}) {
                    const auto caster = eye.position + ray * depth + light.towardSun * travel;
                    const auto tap = (light.right * x + light.up * y) * (2 * light.texelWorldSize);
                    expect(volume.intersects({caster + tap, {}, true}),
                           "keep filtered offscreen casters along every corner and fog ray");
                    expect(footprint.classifyPivot({{}, {}, true}, caster + tap, {1, 1, 1}) !=
                               detail::ShadowReceiverFootprint::Decision::Reject &&
                           footprint.intersects(light.viewProjection, {caster + tap, {}, true}),
                           "both disk tests retain offscreen and filtered fog witnesses");
                }
            }
        }
    }
}

void testReceiverFootprintCorners() {
    using Footprint = detail::ShadowReceiverFootprint;
    using Decision = Footprint::Decision;
    render::RenderCamera3D eye{};
    eye.enabled = true;
    eye.position = {0.016F, 1.7F, -8.016F};
    const auto light = *detail::directionalShadowCamera(eye.position, {0, 1, 0}, 35, 2048);
    const detail::ShadowReceiverVolume cone(eye, 1920, 1080, light);
    const Footprint footprint(eye, 1920, 1080, light);
    const Vec3 unit{1, 1, 1};
    // A small shrub in a front corner passes both the old square and the
    // extruded viewing cone. No receiver or fog sample can see its shadow.
    const detail::CameraBounds shrub{{0, 0.47F, 0}, {0.694F, 0.47F, 0.691F}, true};
    const auto pivot = eye.position + Vec3{28, 0, 28};
    const auto model = detail::mesh_draw::translation(pivot);
    const auto clip = detail::multiply(light.viewProjection, model);
    expect(detail::shadowCasterBoxVisible(clip, shrub.center, shrub.extent) &&
           cone.intersects(detail::worldCameraBounds(shrub, model)), "corner survives old caster tests");
    expect(footprint.classifyPivot(shrub, pivot, unit) == Decision::Reject &&
           !footprint.intersects(clip, shrub), "corner can be removed before its model matrix");

    const detail::CameraBounds pole{{}, {0.1F, 16, 0.1F}, true};
    expect(footprint.classifyPivot(pole, pivot, unit) == Decision::Refine &&
           !footprint.intersects(clip, pole), "light-axis height needs interval refinement");
    const detail::CameraBounds wide{{}, {9, 0.1F, 0.1F}, true};
    expect(footprint.classifyPivot(wide, pivot, unit) == Decision::Refine && footprint.intersects(clip, wide),
           "edge of wide caster reaches the disk despite its pivot");
    const detail::CameraBounds enclosing{{}, {9, 16, 1}, true};
    expect(footprint.intersects(clip, enclosing) && footprint.intersects(clip, wide) &&
           !footprint.intersects(clip, pole), "only the disjoint child may be dropped");
    const auto remote = eye.position + light.towardSun * 59.0F;
    expect(footprint.classifyPivot(shrub, remote, unit) == Decision::Keep &&
           footprint.intersects(light.viewProjection, {remote, {}, true}),
           "casters farther than the receiver distance along the sun ray remain");

    const auto failOpen = [&](const Footprint& candidate) {
        return candidate.classifyPivot(shrub, pivot, unit) == Decision::Keep && candidate.intersects(clip, shrub);
    };
    expect(failOpen(Footprint(eye, 0, 1080, light)), "zero width bypasses the disk");
    auto invalidEye = eye;
    invalidEye.enabled = false;
    expect(failOpen(Footprint(invalidEye, 1920, 1080, light)), "disabled camera bypasses the disk");
    invalidEye = eye;
    invalidEye.yawDegrees = std::numeric_limits<float>::quiet_NaN();
    expect(failOpen(Footprint(invalidEye, 1920, 1080, light)), "invalid camera bypasses the disk");
    auto invalidLight = light;
    invalidLight.texelWorldSize = 0;
    expect(failOpen(Footprint(eye, 1920, 1080, invalidLight)), "missing texel size bypasses the disk");
    auto broken = shrub;
    broken.valid = false;
    expect(footprint.classifyPivot(broken, pivot, unit) == Decision::Keep && footprint.intersects(clip, broken),
           "uncertified bounds cannot remove an instance");
    broken.valid = true;
    for (float extent : {-1.0F, std::numeric_limits<float>::infinity(), std::numeric_limits<float>::quiet_NaN()}) {
        broken.extent.y = extent;
        expect(footprint.classifyPivot(broken, pivot, unit) == Decision::Keep && footprint.intersects(clip, broken),
               "malformed extents fail open");
    }
    auto invalidClip = clip;
    invalidClip.at(0, 0) = std::numeric_limits<float>::quiet_NaN();
    expect(footprint.intersects(invalidClip, shrub), "nonfinite projection fails open");
}

void testObliqueCanopyFootprint() {
    // Frozen approach pose and four observed placements. Full-detail source
    // counts only, independent of residency, actual shadow LOD and MDI.
    // Keep this numerical fixture independent of any game or asset loader.
    render::RenderCamera3D eye{};
    eye.enabled = true;
    eye.position = {-55.71328F, 1.65F, -42.5F};
    eye.yawDegrees = -50.24206F;
    eye.pitchDegrees = -3.0F;
    eye.verticalFovDegrees = 74.0F;
    eye.farPlane = 240.0F;
    const auto light = *detail::directionalShadowCamera(eye.position, {-0.87F, 0.54F, -0.46F}, 35, 2048);
    const detail::ShadowReceiverVolume cone(eye, 1920, 1080, light);
    const detail::ShadowReceiverFootprint footprint(eye, 1920, 1080, light);
    const auto a = detail::cameraBounds(detail::MeshBounds{
        {-0.693667F, 0, -0.690700F}, {0.693667F, 0.939388F, 0.690700F}, true});
    const auto b = detail::cameraBounds(detail::MeshBounds{
        {-0.558885F, 0, -0.553025F}, {0.556226F, 1.090101F, 0.563974F}, true});
    struct Placement {
        Vec3 position;
        float yaw, scale;
        detail::CameraBounds local;
        unsigned indices;
        bool reject;
    };
    const std::array<Placement, 4> placements{{
        {{-120.0F, 0.01F, -48.0F}, 68, 0.94F, a, 41400, true},
        {{-123.81F, 0.009F, -40.91F}, 176, 0.55F, b, 56604, true},
        {{-121.79F, 0.009F, -41.55F}, 131, 1.25F, a, 41400, true},
        {{-102.88F, 0.009F, -41.18F}, -137, 0.97F, a, 41400, false},
    }};
    unsigned before = 0, after = 0;
    for (const auto& p : placements) {
        render::RenderMesh3D mesh{};
        mesh.position = p.position;
        mesh.scale = {p.scale, p.scale, p.scale};
        mesh.yawDegrees = p.yaw;
        const auto model = detail::mesh_draw::modelMatrixForMesh(mesh);
        const auto clip = detail::multiply(light.viewProjection, model);
        if (detail::shadowCasterBoxVisible(clip, p.local.center, p.local.extent) &&
            cone.intersects(detail::worldCameraBounds(p.local, model))) before += p.indices;
        const auto decision = footprint.classifyPivot(p.local, mesh.position, mesh.scale);
        const bool rejected = decision == detail::ShadowReceiverFootprint::Decision::Reject;
        expect(rejected == p.reject && footprint.intersects(clip, p.local) == !p.reject,
               "pivot rejection agrees with projected intervals at the oblique corner");
        if (!rejected) after += p.indices;
    }
    expect(before == 180804 && after == 41400, "remove only three unreachable full-detail canopy candidates");
}

void testReceiverFootprintWitnesses() {
    // Place a known point of a local box exactly on a possible PCF ray. The
    // pivot can be outside the map. The receiver is constructed independently
    // of the bound tests, including at the unsnapped edge of the disk.
    using Footprint = detail::ShadowReceiverFootprint;
    const detail::CameraBounds bounds{{3, -1, 2}, {1, 2, 0.5F}, true};
    render::RenderCamera3D eye{};
    eye.enabled = true;
    eye.rollDegrees = 29;
    for (auto position : {Vec3{11.17F, 1.71F, -89.59F}, Vec3{-14512.43F, 301.25F, 10043.51F}}) {
        eye.position = position;
        for (auto sun : {Vec3{0, 1, 0}, Vec3{1, 0, 0}, Vec3{-0.83F, 0.36F, 0.2F}}) {
            for (auto resolution : {256U, 512U, 1024U, 2048U}) {
                for (float distance : {1.0F, 35.0F, 150.0F}) {
                    const auto light = *detail::directionalShadowCamera(position, sun, distance, resolution);
                    const Footprint footprint(eye, 1920, 1080, light);
                    for (float sign : {-1.0F, 1.0F}) {
                        const auto radial = light.right * (0.6F * sign) + light.up * 0.8F;
                        const auto tap = (light.right * sign + light.up) * (2.0F * light.texelWorldSize);
                        const auto target = position + radial * distance + light.towardSun * (1.8F * distance) + tap;
                        for (auto point : {bounds.center, bounds.center + bounds.extent, bounds.center - bounds.extent}) {
                            render::RenderMesh3D mesh{};
                            mesh.position = {};
                            mesh.yawDegrees = 127.0F;
                            mesh.pitchDegrees = sign * 27.0F;
                            mesh.rollDegrees = -16.0F;
                            mesh.scale = {-3.5F, 0.75F, sign * 1.4F};
                            const auto linear = detail::mesh_draw::modelMatrixForMesh(mesh);
                            mesh.position = target - detail::transformAffinePoint(linear, point);
                            const auto clip = detail::multiply(light.viewProjection,
                                                               detail::mesh_draw::modelMatrixForMesh(mesh));
                            expect(footprint.classifyPivot(bounds, mesh.position, mesh.scale) !=
                                       Footprint::Decision::Reject && footprint.intersects(clip, bounds),
                                   "off-centre, rotated and mirrored boxes preserve every constructed witness");
                        }
                    }
                }
            }
        }
    }
}

void testShadowCasterPipelineBindings() {
    constexpr int first = 1, second = 2, box = 3, mesh = 4;
    using Bind = std::pair<int, int>;
    detail::ShadowCasterBindings<int, int> bindings;
    std::vector<Bind> recorded;
    const auto draw = [&](int command, int pipeline) {
        bindings.bind(command, pipeline, [&](int cmd, int handle) { recorded.emplace_back(cmd, handle); });
    };
    const auto expectBinds = [&](std::initializer_list<Bind> expected, std::string_view message) {
        expect(std::ranges::equal(recorded, expected), message);
        recorded.clear();
    };
    bindings.reset(); // begin
    bindings.reset(); // end
    expectBinds({}, "empty pass records no caster binds");
    bindings.reset(); // begin
    draw(first, box);
    draw(first, box);
    draw(first, mesh);
    draw(first, mesh);
    expectBinds({{first, box}, {first, mesh}}, "consecutive casters sharing a pipeline bind it once per run");
    bindings.reset(); // end
    draw(first, mesh);
    expectBinds({{first, mesh}}, "ending a pass invalidates the remembered binding");
    bindings.reset(); // begin with the same command buffer (it can be reused after a discarded recording)
    draw(first, mesh);
    draw(second, mesh);
    draw(second, mesh);
    draw(first, mesh);
    expectBinds({{first, mesh}, {second, mesh}, {first, mesh}},
                "serially interleaving command buffers cannot reuse another buffer's pipeline binding");
    draw(first, box);
    draw(first, mesh);
    expectBinds({{first, box}, {first, mesh}}, "changing pipelines requires rebinding even on one command buffer");
    bindings.reset();
}
} // namespace

int main() {
    testBilinearShadowFilter();
    testReceiverPlaneAndSolarPenumbra();
    testSettingsAndInvalidInputs();
    testWorldLightProjectionAndCoverage();
    testTexelStabilityAndConservativeCasterCulling();
    testLongThinCastersOutsideTheLightVolume();
    testWorldReconstructionAndUniformContract();
    testInstanceBoundsAndIndependentOcclusion();
    testDirectionalCasterIndexRanges();
    testSweptShadowReceivers();
    testReceiverFootprintCorners();
    testObliqueCanopyFootprint();
    testReceiverFootprintWitnesses();
    testShadowCasterPipelineBindings();
    return failures == 0 ? EXIT_SUCCESS : EXIT_FAILURE;
}
