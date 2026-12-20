#include "novacore/render/CameraProjection.hpp"
#include "../engine/src/render/camera/CameraMath.hpp"
#include "../engine/src/render/postprocessing/PostProcessPlan.hpp"
#include <type_traits>

static_assert(std::is_same_v<novacore::render::CameraProjection, novacore::render::detail::CameraProjection>);
static_assert(std::is_same_v<novacore::render::CameraFrame, novacore::render::detail::CameraFrame>);
static_assert(std::is_same_v<novacore::render::SkyRayBasis, novacore::render::detail::SkyRayBasis>);
#include "../engine/src/render/visibility/CameraCulling.hpp"
#include "../engine/src/render/vulkan/materials/MaterialFrame.hpp"
#include "../engine/src/render/visibility/SpatialIndexRanges.hpp"
#include "../engine/src/render/ui/UiScissor.hpp"

#include <array>
#include <cmath>
#include <cstdlib>
#include <iostream>
#include <limits>
#include <string_view>

namespace {
using novacore::math::Vec3;
using novacore::render::RenderCamera3D;
using novacore::render::detail::Mat4;
int failures = 0;

void expect(bool condition, std::string_view message) {
    if (!condition) {
        ++failures;
        std::cerr << "[fail] " << message << '\n';
    }
}

float dot(Vec3 a, Vec3 b) { return a.x * b.x + a.y * b.y + a.z * b.z; }

void testUiFramebufferScissors() {
    using novacore::render::detail::projectUiScissor;
    expect(!projectUiScissor({12.25F, 4, 0, 9}, 100, 100, 125, 150),
           "fractional zero-width clip remains empty");
    expect(!projectUiScissor({4, 12.25F, 9, 0}, 100, 100, 125, 150),
           "fractional zero-height clip remains empty");
    expect(!projectUiScissor({-4, 10, 4, 8}, 100, 100, 125, 150),
           "clip touching the outside edge stays empty");
    const auto cropped = projectUiScissor({-2, 98.5F, 5, 6}, 100, 100, 125, 150);
    expect(cropped && cropped->x == 0 && cropped->y == 147 &&
           cropped->width == 4 && cropped->height == 3,
           "partially visible clip rounds outward and clamps to the framebuffer");
    const auto narrow = projectUiScissor({10.25F, 2.25F, 0.125F, 0.125F}, 100, 100, 100, 100);
    expect(narrow && narrow->x == 10 && narrow->y == 2 && narrow->width == 1 && narrow->height == 1,
           "positive subpixel clip retains the intersecting pixel");
    const float tiny = std::numeric_limits<float>::min();
    const auto full = projectUiScissor({0, 0, tiny, tiny}, tiny, tiny, 640, 360);
    expect(full && full->x == 0 && full->y == 0 && full->width == 640 && full->height == 360,
           "finite positive canvas projects its entire logical clip");
}
Vec3 unit(Vec3 a) { return a * (1.0F / std::sqrt(dot(a, a))); }
bool near(float a, float b) { return std::abs(a - b) < 0.00005F; }
bool near(Vec3 a, Vec3 b) { return near(a.x, b.x) && near(a.y, b.y) && near(a.z, b.z); }

std::array<float, 3> project(const Mat4& matrix, Vec3 point) {
    const std::array<float, 4> input{point.x, point.y, point.z, 1.0F};
    std::array<float, 4> clip{};
    for (std::size_t row = 0; row < 4; ++row) {
        for (std::size_t column = 0; column < 4; ++column) {
            clip[row] += matrix.at(row, column) * input[column];
        }
    }
    return {clip[0] / clip[3], clip[1] / clip[3], clip[2] / clip[3]};
}

void testSpatialIndexRanges() {
    namespace detail = novacore::render::detail;
    using detail::BoundedMeshIndexRange;
    using detail::CameraBounds;
    const std::array<Vec3, 6> vertices{{{-81,0,10}, {-80,1,10}, {-79,0,10}, {-1,0,10}, {0,1,10}, {1,0,10}}};
    detail::MeshBounds bounds;
    for (const auto vertex : vertices) bounds.include(vertex);
    std::vector<std::uint32_t> indices(6144);
    for (std::size_t i = 0; i < indices.size(); ++i) {
        const auto base = i >= 1536 && i < 3072 ? 3U : 0U;
        indices[i] = base + static_cast<std::uint32_t>(i % 3);
    }
    const auto ranges = detail::buildSpatialIndexRanges(vertices, indices, bounds);
    expect(ranges.size() == 8, "large coherent primitive gets capped, triangle-aligned index ranges");
    std::size_t nextFirst = 0;
    for (const auto& range : ranges) {
        expect(range.indices.firstIndex == nextFirst && range.indices.indexCount % 3 == 0,
               "range partition preserves original triangle order and coverage");
        nextFirst = range.indices.end();
    }
    expect(nextFirst == indices.size(), "range partition covers the final triangle");

    RenderCamera3D camera{};
    camera.verticalFovDegrees = 90;
    const auto frustum = detail::cameraFrustum(detail::cameraViewProjection(camera, 512, 512));
    const auto visible = detail::selectVisibleIndexRanges(ranges, frustum);
    expect(visible.drawCount == 1 && visible.submittedIndices == 1536 && visible.ranges[0].firstIndex == 1536,
           "adjacent visible ranges merge into one draw with a nonzero first index");
    camera.yawDegrees = 180;
    const auto behind = detail::cameraFrustum(detail::cameraViewProjection(camera, 512, 512));
    expect(detail::selectVisibleIndexRanges(ranges, behind).drawCount == 0, "wholly offscreen ranges emit no draw");
    auto invalidFrustum = frustum;
    invalidFrustum.valid = false;
    expect(detail::selectVisibleIndexRanges(ranges, invalidFrustum).submittedIndices == indices.size(),
           "invalid frustum conservatively keeps all indices");
    expect(detail::buildSpatialIndexRanges(vertices, std::span(indices).first(100), bounds).empty(),
           "small primitives keep the original draw path");
    indices.back() = static_cast<std::uint32_t>(vertices.size());
    expect(detail::buildSpatialIndexRanges(vertices, indices, bounds).empty(),
           "out-of-bounds indices abort range construction");

    const CameraBounds inside{{0,0,10}, {}, true};
    const CameraBounds outside{{-80,0,10}, {}, true};
    const std::array<BoundedMeshIndexRange, 9> disjoint{{
        {{0,768}, outside}, {{768,768}, inside}, {{1536,3072}, outside}, {{4608,768}, inside},
        {{5376,2304}, outside}, {{7680,768}, inside}, {{8448,3840}, outside},
        {{12288,768}, inside}, {{13056,768}, outside},
    }};
    const auto budgeted = detail::selectVisibleIndexRanges(disjoint, frustum);
    expect(budgeted.drawCount == 3 && budgeted.submittedIndices == 5376 &&
           budgeted.ranges[0].firstIndex == 768 && budgeted.ranges[0].end() == 1536 &&
           budgeted.ranges[1].firstIndex == 4608 && budgeted.ranges[1].end() == 8448 &&
           budgeted.ranges[2].firstIndex == 12288 && budgeted.ranges[2].end() == 13056,
           "largest gaps earn at most two extra draws while both outside ends trim for free");
}

void testPostProcessPlan() {
    using namespace novacore::render;
    RenderFrameInfo frame;
    frame.camera3D.enabled = true;
    auto plan = detail::postProcessPlan(frame);
    expect(!plan.fxaa && plan.bloom == 0 && plan.gtao == 0, "no implicit world processing");
    expect(plan.backdropBlur == 0, "backdrop sampling is opt-in");
    frame.menuBackdropBlur = std::numeric_limits<float>::quiet_NaN();
    expect(detail::postProcessPlan(frame).backdropBlur == 0, "invalid blur is ignored");
    frame.menuBackdropBlur = -0.5F;
    expect(detail::postProcessPlan(frame).backdropBlur == 0, "negative blur is disabled");
    frame.menuBackdropBlur = 2.0F;
    expect(detail::postProcessPlan(frame).backdropBlur == 1, "blur is bounded and independent of FXAA");
    frame.antiAliasing = RenderAntiAliasing::Fxaa;
    frame.gtaoStrength = std::numeric_limits<float>::infinity();
    expect(detail::postProcessPlan(frame).gtao == 0, "invalid AO is disabled");
    frame.gtaoStrength = -0.5F;
    expect(detail::postProcessPlan(frame).gtao == 0, "AO has a zero floor");
    frame.gtaoStrength = 1.5F;
    expect(detail::postProcessPlan(frame).gtao == 1, "AO cannot invert color");
    frame.gtaoStrength = 0.55F;
    frame.bloomStrength = 1.5F;
    frame.bloomThreshold = -1;
    plan = detail::postProcessPlan(frame);
    expect(plan.fxaa && plan.bloom == 1 && plan.threshold == 0, "both filters and bounded bloom");
    frame.bloomStrength = std::numeric_limits<float>::quiet_NaN();
    plan = detail::postProcessPlan(frame);
    expect(plan.fxaa && plan.bloom == 0 && plan.gtao == 0.55F, "invalid bloom does not suppress AA");
    frame.bloomStrength = 1;
    for (auto view : {RenderDebugView::BaseColor, RenderDebugView::WorldNormals, RenderDebugView::Roughness,
                      RenderDebugView::Metallic, RenderDebugView::Occlusion}) {
        frame.debugView = view;
        plan = detail::postProcessPlan(frame);
        expect(!plan.fxaa && plan.bloom == 0 && plan.gtao == 0 && plan.backdropBlur == 0,
               "inspection colour remains unchanged");
    }
    frame.debugView = RenderDebugView::Lit;
    frame.camera3D.enabled = false;
    plan = detail::postProcessPlan(frame);
    expect(!plan.fxaa && plan.bloom == 0 && plan.gtao == 0, "no processing for menu-only frames");
}

void testCameraFrustumBounds() {
    namespace detail = novacore::render::detail;
    using detail::CameraBounds;
    using detail::FrustumRelation;
    RenderCamera3D camera{};
    camera.position = {};
    camera.nearPlane = 1;
    camera.farPlane = 40;
    camera.verticalFovDegrees = 90;
    const auto vp = detail::cameraViewProjection(camera, 512, 512);
    const auto frustum = detail::cameraFrustum(vp);
    // Thin editor planes are expanded to the same minimum thickness as the
    // box vertex shader. Raw, negative extents must never hide an edge pixel.
    const auto thin = detail::worldBoxCameraBounds({0, 0, 0.9995F}, {-1.0F, 0.0F, 0.0F});
    expect(near(thin.extent, {.001F, .001F, .001F}) && frustum.classify(thin) == FrustumRelation::Intersecting,
        "minimum-size world box straddling the near plane remains visible");
    const auto behind = detail::worldBoxCameraBounds({0, 0, -2}, {.5F, .5F, .5F});
    expect(frustum.classify(behind) == FrustumRelation::Outside,
        "camera rejects an authored box entirely behind the eye");
    const Vec3 radius{.25F, .25F, .25F};
    for (const auto center : {Vec3{-12,0,10}, Vec3{12,0,10}, Vec3{0,-12,10}, Vec3{0,12,10},
                              Vec3{0,0,-10}, Vec3{0,0,.5F}, Vec3{0,0,41}}) {
        expect(frustum.classify({center, radius, true}) == FrustumRelation::Outside,
            "offscreen prop is culled on each Vulkan clip plane");
    }
    expect(frustum.classify({{0,0,10}, radius, true}) == FrustumRelation::Inside,
        "onscreen prop can submit all its primitives without another test");
    for (const auto z : {1.F, 40.F}) {
        expect(frustum.classify({{0,0,z}, {}, true}) == FrustumRelation::Intersecting,
            "point tangent to a depth boundary stays visible");
    }
    expect(frustum.classify({{0,0,5}, {100,100,100}, true}) == FrustumRelation::Intersecting,
        "a building enclosing the camera survives even when every corner projects offscreen");
    expect(frustum.classify({}) == FrustumRelation::Intersecting, "missing bounds fail open");
    auto invalid = vp;
    invalid.at(0,0) = std::numeric_limits<float>::quiet_NaN();
    expect(detail::cameraFrustum(invalid).classify({{0,0,-100}, radius, true}) == FrustumRelation::Intersecting,
        "invalid projection cannot accidentally hide geometry");

    // Coarse world AABB and fine local planes must preserve any corner
    // within the actual clip matrix, even for a mirrored, rotated instance.
    const CameraBounds local{{.5F,-.3F,.7F}, {.9F,.7F,1.1F}, true};
    camera.position = {7,-2,11};
    camera.yawDegrees = 32;
    camera.pitchDegrees = 12;
    camera.rollDegrees = -24;
    const auto movedVp = detail::cameraViewProjection(camera, 1920, 1080);
    const auto movedFrustum = detail::cameraFrustum(movedVp);
    int observedVisible = 0, observedOutside = 0;
    auto model = detail::identity();
    model.at(0,0) = -1.6F; model.at(2,0) = 1.2F;
    model.at(1,1) = .3F; model.at(0,2) = .6F; model.at(2,2) = .8F;
    for (int x = -30; x <= 30; x += 3) {
        for (int z = -20; z <= 60; z += 3) {
            model.at(0,3) = static_cast<float>(x);
            model.at(2,3) = static_cast<float>(z);
            const auto clip = detail::multiply(movedVp, model);
            const auto coarse = movedFrustum.classify(detail::worldCameraBounds(local, model));
            const auto fine = detail::cameraFrustum(clip).classify(local);
            bool anyCornerVisible = false;
            for (int mask = 0; mask < 8; ++mask) {
                const auto corner = local.center + Vec3{mask & 1 ? local.extent.x : -local.extent.x,
                    mask & 2 ? local.extent.y : -local.extent.y, mask & 4 ? local.extent.z : -local.extent.z};
                const auto ndc = project(clip, corner);
                anyCornerVisible |= std::abs(ndc[0]) <= 1 && std::abs(ndc[1]) <= 1 && ndc[2] >= 0 && ndc[2] <= 1;
            }
            if (anyCornerVisible) {
                ++observedVisible;
                expect(coarse != FrustumRelation::Outside && fine != FrustumRelation::Outside,
                    "coarse and fine culling preserve signed-scale meshes with a visible corner");
            }
            observedOutside += coarse == FrustumRelation::Outside && fine == FrustumRelation::Outside;
        }
    }
    expect(observedOutside > 50 && observedVisible > 50, "sweep exercises both rejected and retained instances");
}

void testViewModelMaterialProjection() {
    namespace detail = novacore::render::detail;
    RenderCamera3D world{};
    world.position = {5, 2, -8};
    world.yawDegrees = 32;
    world.pitchDegrees = -14;
    world.rollDegrees = 7;
    const auto xyz = [](const std::array<float, 4>& value) { return Vec3{value[0], value[1], value[2]}; };
    for (const auto worldFov : {55.0F, 74.0F, 105.0F}) {
        world.verticalFovDegrees = worldFov;
        const auto weapon = detail::viewModelCamera(world);
        const auto basis = detail::cameraFrame(world);
        const auto vertex = world.position + basis.forward * .7F + basis.right * .16F + basis.up * .08F;
        const auto pixel = project(detail::cameraViewProjection(weapon, 1920, 1080), vertex);
        const auto frame = detail::materialFrameUniforms(weapon, 1920, 1080, false);
        const auto position = xyz(frame.eye) +
            (xyz(frame.forward) + xyz(frame.right) * pixel[0] + xyz(frame.down) * pixel[1]) * .7F;
        expect(near(position, vertex), "viewmodel material reconstructs the same off-axis world point as its draw");
        expect(near(weapon.nearPlane, .004F) && near(weapon.farPlane, 8) && pixel[2] > 0 && pixel[2] < 1,
               "textured viewmodels retain the dedicated weapon depth range");
    }
}

void testSkyWorldProjectionAgreement() {
    const std::array<std::array<unsigned, 2>, 4> extents{{{1280, 720}, {720, 1280}, {1920, 1080}, {0, 0}}};
    const std::array<std::array<float, 2>, 5> points{{{0, 0}, {-1, -1}, {1, -1}, {-0.6F, 0.8F}, {1, 1}}};
    for (const auto extent : extents) {
        for (const float fov : {40.0F, 74.0F, 110.0F}) {
            for (const float yaw : {0.0F, 37.0F, 180.0F, -113.0F}) {
                for (const float pitch : {-90.0F, -21.0F, 43.0F, 90.0F}) {
                    for (const float roll : {0.0F, 31.0F, 90.0F}) {
                        RenderCamera3D camera{};
                        camera.yawDegrees = yaw;
                        camera.pitchDegrees = pitch;
                        camera.rollDegrees = roll;
                        camera.verticalFovDegrees = fov;
                        const auto before = novacore::render::detail::skyRayBasis(camera, extent[0], extent[1]);
                        for (const Vec3 position : {Vec3{}, Vec3{12.0F, -7.0F, 31.0F}}) {
                            camera.position = position;
                            const auto rays = novacore::render::detail::skyRayBasis(camera, extent[0], extent[1]);
                            expect(near(before.forward, rays.forward) && near(before.right, rays.right) &&
                                       near(before.down, rays.down),
                                   "sky ray basis is independent of camera translation");
                            const auto vp =
                                novacore::render::detail::cameraViewProjection(camera, extent[0], extent[1]);
                            for (const auto ndc : points) {
                                // Same linear basis consumed by sky.frag, independently projected
                                // through the exact matrix submitted to world mesh/box/line passes.
                                const auto ray = unit(rays.forward + rays.right * ndc[0] + rays.down * ndc[1]);
                                const auto projected = project(vp, position + ray * 20.0F);
                                expect(near(projected[0], ndc[0]) && near(projected[1], ndc[1]),
                                       "sky ray projects to the same framebuffer pixel as world geometry");
                            }
                        }
                    }
                }
            }
        }
    }
}

void testCameraAxesAndDepth() {
    RenderCamera3D camera{};
    camera.position = {};
    auto basis = novacore::render::detail::skyRayBasis(camera, 1280, 720);
    expect(near(basis.forward, {0, 0, 1}), "zero yaw/pitch looks along world +Z");
    expect(basis.right.x < 0, "physical camera right is world -X when a right-handed camera looks along +Z");
    expect(basis.down.y < 0, "positive framebuffer Y points below the world horizon");
    camera.rollDegrees = 90;
    basis = novacore::render::detail::skyRayBasis(camera, 1280, 720);
    expect(basis.right.y > 0 && near(basis.right.x, 0), "positive camera roll rotates right toward world up");
    camera.rollDegrees = 0;
    camera.yawDegrees = 90;
    basis = novacore::render::detail::skyRayBasis(camera, 1280, 720);
    expect(near(basis.forward, {1, 0, 0}), "positive yaw looks along world +X");
    camera.yawDegrees = 0;
    camera.pitchDegrees = 90;
    basis = novacore::render::detail::skyRayBasis(camera, 1280, 720);
    expect(near(basis.forward, {0, 1, 0}), "vertical pitch remains defined and looks up");
    camera.pitchDegrees = 0;
    const auto vp = novacore::render::detail::cameraViewProjection(camera, 1280, 720);
    expect(near(project(vp, {0, 0, camera.nearPlane})[2], 0), "Vulkan near depth is zero");
    expect(near(project(vp, {0, 0, camera.farPlane})[2], 1), "Vulkan far depth is one");
}

void testWorldSunAndLowElevation() {
    // Proposed Dev Range sun: 20-degree elevation, 25-degree azimuth.
    novacore::render::RenderWorldLighting lighting{};
    lighting.sunDirection = {0.397131F, 0.342020F, 0.851651F};
    const Vec3 towardSun = unit(lighting.sunDirection);
    RenderCamera3D camera{};
    camera.position = {};
    camera.yawDegrees = 25;
    const auto vp = novacore::render::detail::cameraViewProjection(camera, 1280, 720);
    const auto sunNdc = project(vp, towardSun * 50.0F);
    expect(near(sunNdc[0], 0) && sunNdc[1] < 0 && sunNdc[1] > -1,
           "low-elevation world sun appears above the horizon in a level 74-degree view");
    auto rays = novacore::render::detail::skyRayBasis(camera, 1280, 720);
    const auto discRay = unit(rays.forward + rays.right * sunNdc[0] + rays.down * sunNdc[1]);
    expect(dot(discRay, towardSun) > 0.99999F, "sun disc ray agrees with the directional light toward-sun vector");
    camera.position = {30, 2, -19};
    const auto movedVp = novacore::render::detail::cameraViewProjection(camera, 1280, 720);
    const auto moved = project(movedVp, camera.position + towardSun * 50);
    expect(near(sunNdc[0], moved[0]) && near(sunNdc[1], moved[1]), "world sun does not move under translation");
    camera.pitchDegrees = 20;
    rays = novacore::render::detail::skyRayBasis(camera, 1280, 720);
    expect(dot(rays.forward, towardSun) > 0.99999F,
           "camera aligned to sun azimuth/elevation centers the real direction");
    camera.yawDegrees = 50;
    const auto rotated =
        project(novacore::render::detail::cameraViewProjection(camera, 1280, 720), camera.position + towardSun * 50);
    expect(rotated[0] > 0.1F,
           "positive logical yaw turns left, moving the lower-azimuth world sun toward physical right");
    camera.yawDegrees = 25;
    camera.pitchDegrees = 0;
    camera.verticalFovDegrees = 40;
    const auto narrow =
        project(novacore::render::detail::cameraViewProjection(camera, 1280, 720), camera.position + towardSun * 50);
    expect(std::abs(narrow[1]) > std::abs(sunNdc[1]), "narrow FOV enlarges the sun's distance from the screen center");
}

Vec3 cross(Vec3 a, Vec3 b) { return {a.y * b.z - a.z * b.y, a.z * b.x - a.x * b.z, a.x * b.y - a.y * b.x}; }

void testProperRightHandedCameraRotation() {
    for (const float yaw : {0.0F, 37.0F, 180.0F, -143.0F}) {
        for (const float pitch : {-90.0F, -21.0F, 0.0F, 47.0F, 90.0F}) {
            for (const float roll : {-90.0F, -17.0F, 0.0F, 31.0F, 90.0F}) {
                RenderCamera3D camera{};
                camera.position = {3, 1.7F, -7};
                camera.yawDegrees = yaw;
                camera.pitchDegrees = pitch;
                camera.rollDegrees = roll;
                const auto frame = novacore::render::detail::cameraFrame(camera);
                // A physical glTF camera looks along local -Z. Its actual
                // rotation is (right,up,backward), not (right,up,logical forward).
                expect(near(dot(cross(frame.right, frame.up), frame.forward * -1), 1),
                       "camera view rotation has determinant +1 and preserves right-handed content chirality");
                expect(near(dot(frame.right, frame.right), 1) && near(dot(frame.up, frame.up), 1) &&
                           near(dot(frame.forward, frame.forward), 1),
                       "physical camera basis remains orthonormal at all pitch/roll angles");
                const auto vp = novacore::render::detail::cameraViewProjection(camera, 1280, 720);
                const auto right = project(vp, camera.position + frame.forward * 5 + frame.right);
                const auto up = project(vp, camera.position + frame.forward * 5 + frame.up);
                expect(right[0] > 0 && near(right[1], 0), "physical camera right projects right after yaw/pitch/roll");
                expect(up[1] < 0 && near(up[0], 0), "physical camera up projects upward in Vulkan's framebuffer");
                const auto front = camera.position + frame.forward * 5;
                const float clipW = vp.at(3, 0) * front.x + vp.at(3, 1) * front.y + vp.at(3, 2) * front.z + vp.at(3, 3);
                expect(near(clipW, 5),
                       "standard RH projection gives positive clip W for the unchanged logical look direction");
            }
        }
    }
}

void testAnatomicalHandAndFingerChiralityAgainstGltfCamera() {
    // Asymmetric physical fixture, independently authored in a RH glTF frame:
    // the character faces -Z, its actual right hand is +X, each thumb lies on
    // the medial side, and index fingertips extend farther toward -Z. These
    // are geometric landmarks, not socket/bone names or a weapon-X assertion.
    const std::array<Vec3, 8> source{
        Vec3{0.30F, -0.25F, -2.00F},  // right wrist
        Vec3{0.32F, -0.22F, -2.20F},  // right index fingertip
        Vec3{0.20F, -0.18F, -2.08F},  // right thumb, toward the body centre
        Vec3{-0.30F, -0.25F, -2.00F}, // left wrist
        Vec3{-0.34F, -0.23F, -2.23F}, // left index fingertip
        Vec3{-0.19F, -0.16F, -2.07F}, // left thumb, toward the body centre
        Vec3{0, 0.20F, -2.60F},       // physical front/nose
        Vec3{0, 0.20F, -2.20F},       // rear landmark
    };
    RenderCamera3D camera{};
    camera.position = {};
    const auto vp = novacore::render::detail::cameraViewProjection(camera, 1280, 720);
    constexpr float radians = 3.14159265358979323846F / 180;
    const float f = 1.0F / std::tan(74.0F * radians * 0.5F);
    const float aspect = 1280.0F / 720;
    std::array<std::array<float, 3>, source.size()> actual{};
    std::array<std::array<float, 2>, source.size()> reference{};
    for (std::size_t i = 0; i < source.size(); ++i) {
        // Existing offline canonical frame is a proper +180-degree Y rotation,
        // determinant +1: source front -Z -> +Z and true right +X -> -X.
        const Vec3 canonical{-source[i].x, source[i].y, -source[i].z};
        actual[i] = project(vp, canonical);
        // Independent standard glTF camera at origin: lens -Z, local +X right;
        // only Vulkan's framebuffer Y convention changes its screen Y sign.
        reference[i] = {(f / aspect) * source[i].x / -source[i].z, -f * source[i].y / -source[i].z};
        expect(near(actual[i][0], reference[i][0]) && near(actual[i][1], reference[i][1]),
               "proper source-to-world rotation preserves anatomical hand/finger/front projection against a standard "
               "glTF camera");
    }
    expect(actual[0][0] > 0 && actual[3][0] < 0,
           "actual right and left wrists retain anatomical screen sides from behind");
    expect(actual[2][0] < actual[0][0] && actual[5][0] > actual[3][0],
           "physical medial thumbs stay toward the body centre rather than appearing on the wrong hand");
    const auto signedArea = [](const auto& a, const auto& b, const auto& c) {
        return (b[0] - a[0]) * (c[1] - a[1]) - (b[1] - a[1]) * (c[0] - a[0]);
    };
    expect(signedArea(actual[0], actual[1], actual[2]) * signedArea(reference[0], reference[1], reference[2]) > 0 &&
               signedArea(actual[3], actual[4], actual[5]) * signedArea(reference[3], reference[4], reference[5]) > 0,
           "asymmetric wrist/index/thumb triangles preserve image chirality on both hands");
    expect(-source[6].z > -source[7].z, "proper canonical character still faces logical world +Z");

    camera.yawDegrees = 180;
    const auto opposite = novacore::render::detail::cameraViewProjection(camera, 1280, 720);
    const auto oppositeRight = project(opposite, source[0]);
    expect(near(oppositeRight[0], reference[0][0]) && near(oppositeRight[1], reference[0][1]),
           "opposite logical yaw preserves the same actual right-hand image using the original -Z-facing fixture");
}
} // namespace

int main() {
    testPostProcessPlan();
    testUiFramebufferScissors();
    testCameraFrustumBounds();
    testSpatialIndexRanges();
    testViewModelMaterialProjection();
    testSkyWorldProjectionAgreement();
    testCameraAxesAndDepth();
    testWorldSunAndLowElevation();
    testProperRightHandedCameraRotation();
    testAnatomicalHandAndFingerChiralityAgainstGltfCamera();
    if (failures == 0) {
        std::cout << "render projection contracts passed\n";
    }
    return failures == 0 ? EXIT_SUCCESS : EXIT_FAILURE;
}
