#include "../engine/src/render/lighting/MeshLighting.hpp"
#include "../engine/src/render/vulkan/passes/reflection/PlanarView.hpp"
#include "../engine/src/render/vulkan/passes/mesh/MeshDrawConstants.hpp"
#include "../engine/src/render/vulkan/passes/mesh/MeshDrawMath.hpp"

#include <bit>

#include <algorithm>
#include <array>
#include <cfenv>
#include <cmath>
#include <cstring>
#include <cstdlib>
#include <iostream>
#include <limits>
#include <string_view>

namespace {
using novacore::math::Vec3;
using novacore::render::RenderMesh3D;
int failures = 0;
float maximumDirectionErrorDegrees = 0;
float maximumScalarError = 0;

void expect(bool condition, std::string_view message) {
    if (!condition) {
        ++failures;
        std::cerr << "[fail] " << message << '\n';
    }
}

float dot(Vec3 a, Vec3 b) { return a.x * b.x + a.y * b.y + a.z * b.z; }
Vec3 cross(Vec3 a, Vec3 b) { return {a.y * b.z - a.z * b.y, a.z * b.x - a.x * b.z, a.x * b.y - a.y * b.x}; }
Vec3 unit(Vec3 a) { return a * (1.0F / std::sqrt(dot(a, a))); }
bool near(Vec3 a, Vec3 b) { return (a - b).lengthSquared() < 0.0000000001F; }

// Independent explicit axis rotations in the renderer's documented Z-X-Y order.
Vec3 rotate(Vec3 value, const RenderMesh3D& mesh) {
    constexpr float radians = 3.14159265358979323846F / 180.0F;
    const float z = mesh.rollDegrees * radians;
    value = {std::cos(z) * value.x - std::sin(z) * value.y, std::sin(z) * value.x + std::cos(z) * value.y, value.z};
    const float x = mesh.pitchDegrees * radians;
    value = {value.x, std::cos(x) * value.y - std::sin(x) * value.z, std::sin(x) * value.y + std::cos(x) * value.z};
    const float y = mesh.yawDegrees * radians;
    return {std::cos(y) * value.x + std::sin(y) * value.z, value.y, -std::sin(y) * value.x + std::cos(y) * value.z};
}

// Evaluate the uploaded quaternion through a rotation matrix, independently of
// the vertex shader's cross-product quaternion implementation.
Vec3 transformNormal(Vec3 normal, const novacore::render::detail::MeshNormalTransform& transform) {
    normal = {normal.x * transform.inverseScale[0], normal.y * transform.inverseScale[1],
              normal.z * transform.inverseScale[2]};
    const auto q = transform.rotation;
    return unit({
        (1 - 2 * (q[1] * q[1] + q[2] * q[2])) * normal.x + 2 * (q[0] * q[1] - q[2] * q[3]) * normal.y +
            2 * (q[0] * q[2] + q[1] * q[3]) * normal.z,
        2 * (q[0] * q[1] + q[2] * q[3]) * normal.x + (1 - 2 * (q[0] * q[0] + q[2] * q[2])) * normal.y +
            2 * (q[1] * q[2] - q[0] * q[3]) * normal.z,
        2 * (q[0] * q[2] - q[1] * q[3]) * normal.x + 2 * (q[1] * q[2] + q[0] * q[3]) * normal.y +
            (1 - 2 * (q[0] * q[0] + q[1] * q[1])) * normal.z,
    });
}

void testInverseTransposeInstanceNormals() {
    for (const Vec3 scale : {Vec3{1, 1, 1}, Vec3{2, 0.5F, 3}, Vec3{0.001F, 4, 0.1F}, Vec3{-2, 0.5F, 3}}) {
        for (const float yaw : {0.0F, 90.0F, 180.0F, 37.0F}) {
            for (const float pitch : {0.0F, 21.0F, -48.0F}) {
                for (const float roll : {0.0F, 33.0F, 89.0F}) {
                    RenderMesh3D mesh{};
                    mesh.scale = scale;
                    mesh.yawDegrees = yaw;
                    mesh.pitchDegrees = pitch;
                    mesh.rollDegrees = roll;
                    const auto transform = novacore::render::detail::meshNormalTransform(mesh);
                    expect(transform.has_value(), "finite nonsingular instance normal transform is accepted");
                    if (!transform) {
                        continue;
                    }
                    for (const Vec3 source : {Vec3{1, 2, 3}, Vec3{-2, 1, -1}, Vec3{0, 1, 0}}) {
                        const auto normal = unit(source);
                        const auto tangent = unit(cross(normal, {1, 0, 0}));
                        const auto bitangent = cross(normal, tangent);
                        const auto instanceTangent =
                            rotate({tangent.x * scale.x, tangent.y * scale.y, tangent.z * scale.z}, mesh);
                        const auto instanceBitangent =
                            rotate({bitangent.x * scale.x, bitangent.y * scale.y, bitangent.z * scale.z}, mesh);
                        const auto actual = transformNormal(normal, *transform);
                        const auto expected =
                            unit(rotate({normal.x / scale.x, normal.y / scale.y, normal.z / scale.z}, mesh));
                        expect(near(actual, expected),
                               "uploaded rotation/inverse-scale equals world inverse transpose");
                        expect(std::abs(dot(actual, unit(instanceTangent))) < 0.00002F &&
                                   std::abs(dot(actual, unit(instanceBitangent))) < 0.00002F,
                               "world normal remains perpendicular to both transformed geometric tangents");
                        mesh.position = {71, -12, 5};
                        const auto translated = novacore::render::detail::meshNormalTransform(mesh);
                        expect(translated && near(actual, transformNormal(normal, *translated)),
                               "translation cannot change instance normal lighting");
                    }
                }
            }
        }
    }
}

void testMeshTransformEquivalence() {
    using namespace novacore::render::detail;
    using namespace mesh_draw;
    MeshYawCache<2> headings;
    RenderMesh3D mesh{};
    mesh.position = {-0.0F, 3.125F, -71.5F};
    for (auto size : {Vec3{1, 1, 1}, Vec3{-2, 3, 0.125F}, Vec3{1.25F, -7, -0.003F},
                      Vec3{-1.0e-37F, 2.0F, 1.0e37F}, Vec3{1.0e-37F, -2.0F, -1.0e37F}}) {
        mesh.scale = size;
        for (auto yaw : {-360.0F, -90.0F, -0.0F, 0.0F, 1.0e-8F, 37.25F, 90.0F, 180.0F,
                         2791.125F, std::numeric_limits<float>::max()}) {
            mesh.yawDegrees = yaw;
            for (auto pitch : {-0.0F, 0.0F, 10.0F}) {
                mesh.pitchDegrees = pitch;
                for (auto roll : {-0.0F, 0.0F, -17.5F}) {
                    mesh.rollDegrees = roll;
                    const auto reference = multiply(translation(mesh.position), multiply(meshRotation(mesh), scale(size)));
                    const auto actual = modelMatrixForMesh(mesh);
                    using Bits = std::array<std::uint32_t, 16>;
                    expect(std::bit_cast<Bits>(actual.value) == std::bit_cast<Bits>(reference.value),
                           "model transform matches full matrix multiplication bit for bit");
                    expect(std::bit_cast<Bits>(modelMatrixForMesh(mesh, &headings).value) ==
                           std::bit_cast<Bits>(reference.value), "cached model retains full TRS bits");
                }
            }
        }
    }

    mesh = {};
    mesh.scale.x = std::numeric_limits<float>::denorm_min();
    expect(!meshInverseScale(mesh) && !meshNormalTransform(mesh), "both passes reject an overflowing inverse scale");
    mesh.scale.x = 1;
    mesh.rollDegrees = std::numeric_limits<float>::quiet_NaN();
    expect(!meshInverseScale(mesh) && !meshNormalTransform(mesh), "both passes reject nonfinite rotations");
}

void testRepeatedHeadings() {
    using namespace novacore::render::detail;
    using namespace mesh_draw;
    // Prove the number of computations independently of clock timings. A
    // second recording must start cold even on the same thread.
    for (int recording = 0; recording < 2; ++recording) {
        MeshYawCache<2> probe;
        int evaluations = 0;
        const auto read = [&](float angle) {
            return probe.resolve(angle, [&] {
                ++evaluations;
                return std::array{angle, -angle};
            });
        };
        for (int repeat = 0; repeat < 5; ++repeat) {
            for (int i = 1; i < 360; ++i) {
                const float angle = static_cast<float>(i);
                expect(read(angle) == std::array{angle, -angle}, "unique heading cache entry");
            }
        }
        expect(evaluations == 359, "five passes over 359 headings evaluate each rotation once");
        for (const auto angle : {0.0F, -0.0F, -19.0F, 360.0F, 37.25F, std::nextafter(37.0F, 38.0F),
                                 std::numeric_limits<float>::max(), std::numeric_limits<float>::infinity(),
                                 std::numeric_limits<float>::quiet_NaN()}) {
            const auto before = evaluations;
            (void)read(angle);
            (void)read(angle);
            expect(evaluations == before + 2, "non-key angles never alias an integer heading");
        }
    }

    MeshYawCache<2> headings;
    MeshYawCache<4> rotations;
    using MatrixBits = std::array<std::uint32_t, 16>;
    using QuaternionBits = std::array<std::uint32_t, 4>;
    for (int i = 1; i < 360; ++i) {
        RenderMesh3D mesh{};
        mesh.yawDegrees = static_cast<float>(i);
        for (int variant = 0; variant < 5; ++variant) {
            mesh.scale = variant == 0 ? Vec3{1.14F, 1.14F, 1.14F} : Vec3{-0.7167F, 1.3662F, 0.9009F};
            mesh.position = variant == 0 ? Vec3{-71.83F, 0, -17.55F} : Vec3{-140.0606F, 0, -57.20477F};
            mesh.pitchDegrees = variant == 1 ? 17.0F : 0.0F;
            mesh.rollDegrees = variant == 2 ? -0.0F : 0.0F;
            if (variant == 3) mesh.yawDegrees += 0.25F;
            if (variant == 4) mesh.yawDegrees = static_cast<float>(i);
            const auto expected = meshNormalTransform(mesh).value();
            const auto actual = drawNormalTransform(mesh, meshInverseScale(mesh).value(), rotations);
            expect(std::bit_cast<QuaternionBits>(actual.rotation) == std::bit_cast<QuaternionBits>(expected.rotation) &&
                   actual.inverseScale == expected.inverseScale, "cached quaternion excludes tilt and instance scale");
            expect(std::bit_cast<MatrixBits>(modelMatrixForMesh(mesh, &headings).value) ==
                   std::bit_cast<MatrixBits>(modelMatrixForMesh(mesh).value),
                   "model cache does not retain scale, tilt or translation");
        }
    }
}

void testRotationLightingAndBakedVertices() {
    RenderMesh3D mesh{};
    const auto original = novacore::render::detail::meshNormalTransform(mesh);
    expect(original && dot(transformNormal({1, 0, 0}, *original), {1, 0, 0}) > 0.9999F,
           "surface facing the world key light receives key diffuse");
    mesh.yawDegrees = 180;
    const auto opposite = novacore::render::detail::meshNormalTransform(mesh);
    expect(opposite && std::max(dot(transformNormal({1, 0, 0}, *opposite), {1, 0, 0}), 0.0F) == 0.0F,
           "180-degree instance rotation turns a surface away from the same world light");
    mesh.yawDegrees = 0;
    const Vec3 bakedNodeNormal = unit({2, -3, 1});
    const auto identity = novacore::render::detail::meshNormalTransform(mesh);
    expect(identity && near(transformNormal(bakedNodeNormal, *identity), bakedNodeNormal),
           "identity render instance preserves normals already transformed by the glTF importer or skinning");
    for (const Vec3 invalid : {Vec3{0, 1, 1}, Vec3{1, std::numeric_limits<float>::quiet_NaN(), 1},
                               Vec3{1, 1, std::numeric_limits<float>::infinity()}}) {
        mesh.scale = invalid;
        expect(!novacore::render::detail::meshNormalTransform(mesh),
               "singular or non-finite normal transforms are rejected");
    }
    mesh.scale = {0.000000001F, 1, 1};
    expect(novacore::render::detail::meshNormalTransform(mesh).has_value(),
           "small finite nonsingular scale is not rejected by an arbitrary epsilon");
}

Vec3 decodeDirection(std::uint32_t packed) {
    const float x = static_cast<float>(packed & 65535U) / 65535.0F * 2 - 1;
    const float y = static_cast<float>(packed >> 16U) / 65535.0F * 2 - 1;
    Vec3 decoded{x, y, 1 - std::abs(x) - std::abs(y)};
    const float t = std::clamp(-decoded.z, 0.0F, 1.0F);
    decoded.x += decoded.x >= 0 ? -t : t;
    decoded.y += decoded.y >= 0 ? -t : t;
    return unit(decoded);
}

namespace material {
using std::abs;
using std::clamp;
using std::max;
using std::min;
using std::round;
using std::sqrt;
#include "../shaders/vulkan/material_filter.glsl"
} // namespace material

void testOutdoorSurfaceResponse() {
    using namespace novacore::render;
    using namespace material;
    RenderMesh3D mesh{};
    const auto packed = [&] { return detail::packMeshSurfaceResponse(mesh, true, 0, 0); };
    for (auto profile : {RenderSurfaceProfile::Standard, RenderSurfaceProfile::Terrain,
                         RenderSurfaceProfile::ThinFoliage}) {
        mesh.surfaceProfile = profile;
        mesh.surfaceSnow = 0.75F;
        for (int step = 0; step <= 4096; ++step) {
            mesh.surfaceWetness = step / 4096.F;
            const auto code = packed();
            const float response = float(code & 65535U) / 65535.F;
            expect(materialTerrain(response) == (profile == RenderSurfaceProfile::Terrain) &&
                   materialThinFoliage(response) == (profile == RenderSurfaceProfile::ThinFoliage) &&
                   response < 0.5F && (code >> 16U) == 49151U,
                   "only the selected profile is active and snow stays independent");
            expect(std::abs(materialProfileWetness(response) - mesh.surfaceWetness) < 0.00013F,
                   "all solid profiles preserve dry, wet and intermediate exposures");
        }
        mesh.skyPanorama = true;
        expect(packed() == 0, "sky has no outdoor profile");
        mesh.skyPanorama = false;
        mesh.surfaceRippleSeconds = 8;
        expect(packed() == 0x4000ffffU, "water overrides terrain and foliage");
        mesh.surfaceRippleSeconds = -1;
    }
    expect(materialRoughnessVariance(.5F, 0.F) == 0.F &&
           materialRoughnessVariance(.5F, 2.F / (255.F * 255.F)) == 0.F &&
           materialRoughnessVariance(.5F, 2.F) == .04F, "constant maps stay neutral and edges stay bounded");
    expect(materialNormalMapVariance(1.F, 1.F) == 0 && materialNormalMapVariance(.4F, 0.F) == 0 &&
           materialFallbackDetailWeight(.03F) == 1 && materialFallbackDetailWeight(.36F) == 0 &&
           materialHorizonVisibility(1.F) == 1 && materialSchlickWeight(1.F) == 0,
           "neutral normals and head-on lighting stay unchanged and distant terrain detail vanishes");
    const float gradient = .10F, roughness = .53F;
    const float variance = materialRoughnessVariance(roughness, gradient * gradient);
    const float lobe = materialGgxAlphaSquared(roughness, variance);
    double integrated = 0;
    for (int sample = 0; sample < 256; ++sample)
        integrated += std::pow(roughness + gradient * ((sample + .5) / 256. - .5), 4.) / 256.;
    expect(std::abs(lobe - integrated) < .00001 &&
           std::abs(std::pow(materialEffectiveRoughness(roughness, variance, lobe), 4.) - lobe) < .000001,
           "GGX, environment, inspection and history share the integrated roughness lobe");
    const float fraction = materialLeafTransmission(.8F, 0, 0);
    materialTransmittedSun = materialBacklight(-1.F, fraction);
    expect(fraction > materialLeafTransmission(.2F, 0, 0) && fraction <= .3F &&
           materialLeafTransmission(.8F, 1, 0) == 0 && materialLeafTransmission(.8F, 0, 1) == 0 &&
           materialBacklight(1, fraction) == 0 && materialTransmittedSun > 0 &&
           std::abs((1.F - fraction) * (1.F + materialTransmittedSun * 3.14159265F / .96F) - 1.F) < .000001F,
           "leaf sun shares the diffuse budget and respects incident side, snow and metal");
}

void testPlanarReflection() {
    using namespace novacore::render;
    namespace planar = detail::planar;
    static_assert(planar::dimension(0) == 0 && planar::dimension(1) == 1 &&
                  planar::dimension(1921) == 481 && planar::dimension(1080) == 270);
    RenderCamera3D camera{};
    camera.position = {-114, 1.7F, -48};
    camera.pitchDegrees = -12;
    RenderMesh3D lake;
    lake.surfaceRippleSeconds = 12.F;
    const auto phase = detail::packMeshSurfaceResponse(lake, true, 0, 0) >> 16;
    for (float depth : {-1.F, 0.F, .42F, .85F, 4.F, std::numeric_limits<float>::infinity()}) {
        lake.waterDepthMeters = depth;
        const auto word = detail::packMeshSurfaceResponse(lake, true, 0, 0);
        const auto expected = std::isfinite(depth) ? std::clamp(depth, 0.F, 3.75F) : 0.F;
        expect((word >> 16) == phase && (word & 65535) > 32768 &&
               std::abs(8.F * (1.F - float(word & 65535) / 65535.F) - expected) < 0.00007F,
               "optical depth stays in the water band and never changes the clock");
    }
    const detail::CameraBounds pond{{-114, .03318F, -29}, {18.0324F, .01418F, 10.508F}, true};
    const auto frustum = detail::cameraFrustum(detail::cameraViewProjection(camera, 1921, 1081));
    planar::Receiver receiver;
    receiver.consider(lake, {}, frustum, camera.position);
    receiver.consider(lake, pond, frustum, {-114, 0, -48});
    auto hidden = pond;
    hidden.center.z = -80;
    receiver.consider(lake, hidden, frustum, camera.position);
    expect(receiver.score == 0, "missing, hidden and underwater receivers skip capture");
    RenderMesh3D wet;
    wet.surfaceWetness = 1;
    wet.surfaceProfile = RenderSurfaceProfile::ThinFoliage;
    expect(!planar::receiver(wet), "leaves never select a rain mirror");
    wet.surfaceProfile = RenderSurfaceProfile::Terrain;
    receiver.consider(wet, pond, frustum, camera.position);
    expect(receiver.score > 0 && !receiver.lake, "wet paving can request one plane");
    receiver.consider(lake, pond, frustum, camera.position);
    receiver.consider(wet, pond, frustum, camera.position);
    expect(receiver.lake && std::abs(receiver.height - .04736F) < .00001F,
           "visible water has priority and uses transformed top");
    lake.layer = RenderMeshLayer::ViewModel;
    expect(!planar::receiver(lake), "camera models excluded");
    lake.layer = RenderMeshLayer::World;
    lake.skyPanorama = true;
    expect(!planar::receiver(lake), "sky excluded");

    expect(!receiver.overlaps({{-114, 1, -46}, {1, 1, 1}, true}, camera.position) &&
           receiver.overlaps({{-97, .132F, -29}, {1.834F, .132F, 6.02F}, true}, camera.position),
           "foreground shrub misses the lake and bridge intersects it");
    planar::Candidates visible;
    const float h = receiver.height;
    const auto mirror = planar::reflectView(detail::cameraViewProjection(camera, 1921, 1081), h);
    const auto reflected = detail::cameraFrustum(mirror);
    RenderMesh3D solid;
    {
        RenderGrassMotion motion{};
        motion.wind = {.175F, .082F};
        detail::CameraBounds tuft{{-114.F, .18F, -42.F}, {.14F, .17F, .13F}, true};
        // Find the first rejected position and push another 3 cm outside.
        for (int i=0; i<2000 && reflected.classify(tuft)!=detail::FrustumRelation::Outside; ++i)
            tuft.center.x += .01F;
        tuft.center.x += .03F;
        auto rain = receiver;
        rain.lake = false;
        planar::Candidates batch;
        auto consider = [&](bool grass, const RenderGrassMotion& input) {
            batch.consider(solid, planar::grassCaptureBounds(tuft, camera.position, grass, input),
                           reflected, camera.position, rain);
        };
        consider(false,motion);
        consider(true,{});
        expect(batch.count == 0, "still tuft and adjacent paving stay outside the reflection");
        consider(true,motion);
        expect(batch.count == 1, "wind reaches a tuft just beyond the reflection frustum");
        tuft.center.z += 50.F;
        expect(planar::grassCaptureBounds(tuft,camera.position,true,motion).extent.x == tuft.extent.x,
               "no extra reflection candidates beyond the wind cutoff");
    }
    visible.consider(solid, {{-114, -3, -29}, {1, 1, 1}, true}, reflected, camera.position, receiver);
    visible.consider(lake, pond, reflected, camera.position, receiver);
    expect(visible.count == 0, "no submerged geometry or recursion");
    for (int i = 0; i < 6174; ++i) {
        const float radius = 0.5F + i * 0.0001F;
        visible.consider(solid, {{-114, 2, -29}, {radius, 1, 1}, true}, reflected, camera.position, receiver);
    }
    visible.prioritize();
    expect(visible.count == planar::maxDraws && visible.items.front().order == 6173 &&
           visible.items.back().order == 6174 - planar::maxDraws, "bounded stable selection retains largest projections");

    // The thin glass fixture normally loses to the larger scenery. Only
    // a selected, exposed source on this mesh should promote it.
    RenderMesh3D pole;
    const detail::CameraBounds lamp{{-114, 1.525F, -29}, {.453F, 1.525F, .21F}, true};
    novacore::render::RenderWorldLighting lights;
    lights.pointLightCount = 1;
    lights.pointLights[0] = {{-114, 2.57F, -29}, 9.F, {1, .53F, .19F}, 16.F, true, .18F};
    for (int mode = 0; mode < 3; ++mode) {
        planar::Candidates batch;
        for (unsigned j = 0; j < planar::maxDraws; ++j)
            batch.consider(solid, {{-114, 2, -29}, {2, 1, 2}, true}, reflected, camera.position, receiver);
        lights.pointLights[0].position.x = mode == 1 ? -112.F : -114.F;
        lights.pointLights[0].emitterHalfHeight = mode == 0 ? 0.F : .18F;
        batch.consider(pole, lamp, reflected, camera.position, receiver, 7128, &lights);
        batch.prioritize();
        expect(batch.count == planar::maxDraws && (batch.items[0].mesh == &pole) == (mode == 2),
               "only the visible fixture is prioritised in a full mirror queue");
    }

    for (int i = 0; i < 120; ++i) {
        camera.position.x += .03F;
        camera.pitchDegrees = i * 1.5F - 90.F;
        camera.rollDegrees = i * 3.F;
        camera.yawDegrees = 125.F - i * 2.F;
        auto vp = detail::cameraViewProjection(camera, 1919, 1079);
        for (int j = 0; j < 4; ++j) vp.at(0, j) += .00023F * vp.at(3, j);
        const auto reflectedVp = planar::reflectView(vp, h);
        const Vec3 point{-110.F, 2.3F, -33.F};
        const Vec3 virtualPoint{point.x, 2 * h - point.y, point.z};
        for (int row = 0; row < 4; ++row) {
            const auto clip = [row](const detail::Mat4& projection, Vec3 p) {
                return projection.at(row, 0) * p.x + projection.at(row, 1) * p.y +
                       projection.at(row, 2) * p.z + projection.at(row, 3);
            };
            expect(std::abs(clip(reflectedVp, point) - clip(vp, virtualPoint)) < .00005F,
                   "the reflected camera preserves roll, jitter and homogeneous depth");
        }
    }
}

void testSurfaceRipplePacking() {
    using namespace novacore::render;
    RenderMesh3D mesh;
    const auto packed = [&] { return detail::packMeshSurfaceResponse(mesh, true, 1, 1); };
    expect(packed() == 0, "ordinary PBR draws stay still even at full legacy rim and specular intensity");
    mesh.surfaceWetness = 5;
    mesh.surfaceSnow = 2;
    expect(packed() == 0xffff4000U, "full wet and snow solid stays below ripple threshold");
    mesh.surfaceWetness = std::numeric_limits<float>::quiet_NaN();
    mesh.surfaceSnow = std::numeric_limits<float>::infinity();
    expect(packed() == 0, "nonfinite exposure is dry");
    mesh.surfaceWetness = 0.5F;
    mesh.surfaceSnow = 0.25F;
    expect(packed() == 0x40002000U, "each exposure occupies a distinct lane");
    mesh.skyPanorama = true;
    expect(packed() == 0, "the sky has no material weather");
    mesh.skyPanorama = false;
    mesh.layer = RenderMeshLayer::ViewModel;
    expect(packed() == 0, "camera models do not collect weather");
    mesh.layer = RenderMeshLayer::World;
    mesh.surfaceRippleSeconds = 0;
    expect(packed() == 0x0000ffffU, "a paused clock at zero explicitly enables surface ripples");
    mesh.surfaceSnow = mesh.surfaceWetness = 0;
    mesh.surfaceRippleSeconds = 8.0F;
    const auto phase = packed();
    expect(phase == 0x4000ffffU, "one quarter of the surface cycle fits the existing unorm pair");
    mesh.surfaceRippleSeconds += 32.0F;
    mesh.position = {30, 2, -17};
    expect(packed() == phase, "adjacent instances share a presentation clock and its exact wrap");
    expect(detail::packMeshSurfaceResponse(mesh, false, .25F, .75F) == detail::packUnitPair(.25F, .75F),
           "missing PBR pipelines preserve the fallback rim and specular parameters");
    mesh.layer = RenderMeshLayer::ViewModel;
    expect(packed() == 0, "camera models do not ripple");
    mesh.layer = RenderMeshLayer::World;
    mesh.skyPanorama = true;
    expect(packed() == 0, "sky panoramas do not ripple");
    mesh.skyPanorama = false;
    for (float invalid : {-0.1F, std::numeric_limits<float>::quiet_NaN(), std::numeric_limits<float>::infinity()}) {
        mesh.surfaceRippleSeconds = invalid;
        expect(packed() == 0, "negative and nonfinite presentation clocks disable ripples");
    }
}

void testMeshDrawConstants() {
    using namespace novacore::render;
    using namespace novacore::render::detail;
    constexpr float nan = std::numeric_limits<float>::quiet_NaN();
    constexpr float inf = std::numeric_limits<float>::infinity();
    RenderMesh3D mesh{};
    mesh_draw::MeshYawCache<4> rotations;
    for (float angle : {0.0F, -0.0F, 13.0F, inf, nan}) {
        for (float scale : {-2.0F, 0.0F, 1.0F, std::numeric_limits<float>::denorm_min(), inf, nan}) {
            mesh.scale = {scale, 0.5F, 3.0F};
            for (int axis = 0; axis < 3; ++axis) {
                mesh.yawDegrees = axis == 0 ? angle : 0.0F;
                mesh.pitchDegrees = axis == 1 ? angle : 0.0F;
                mesh.rollDegrees = axis == 2 ? angle : 0.0F;
                const auto ref = meshNormalTransform(mesh);
                const auto inverseScale = meshInverseScale(mesh);
                expect(ref.has_value() == inverseScale.has_value(), "normal fast path retains transform admission");
                if (ref && inverseScale) {
                    const auto got = mesh_draw::drawNormalTransform(mesh, *inverseScale, rotations);
                    expect(std::memcmp(ref->rotation.data(), got.rotation.data(), sizeof(ref->rotation)) == 0 &&
                           ref->inverseScale == got.inverseScale, "normal fast path preserves quaternion bits and scale");
                }
            }
        }
    }

    mesh = {};
    mesh.scale = {-2.0F, 4.0F, 8.0F};
    mesh.material.rimScale = 9.0F;
    mesh.material.specularScale = -1.0F;
    const auto normal = meshNormalTransform(mesh).value();
    RenderWorldLighting lighting{};
    lighting.rimIntensity = 0.125F;
    lighting.specularIntensity = 0.5F;
    const auto layer = packMeshLayerLighting(lighting);
    auto clip = identity();
    clip.at(0, 3) = -12.0F;
    novacore::assets::GltfMaterialData material{};
    const auto check = [&](const novacore::assets::GltfMaterialData* source, bool textured) {
        const auto actual = mesh_draw::pushConstantsForMesh(clip, mesh, normal, lighting, layer,
                                                            mesh.color, source, textured);
        const auto response = packMeshSurfaceResponse(mesh, textured, 0.375F, 0.0F);
        const auto factors = packUnitPair(source ? std::clamp(source->metallicFactor, 0.0F, 1.0F) : 0.08F,
                                          source ? std::clamp(source->roughnessFactor, 0.04F, 1.0F) : 0.72F);
        const WorldMeshPushConstants expected{clip.value, mesh.color, normal.rotation, normal.inverseScale,
            layer.sunDirection, {layer.fillDirection, layer.ambientFill, response, factors}};
        expect(std::memcmp(&actual, &expected, sizeof(expected)) == 0,
               "instance and push payloads match general packing byte for byte");
    };
    for (float roughness : {1.0F, 0.0F, 0.04F, 0.72F, std::nextafter(1.0F, 0.0F), -inf, inf, nan}) {
        material.roughnessFactor = roughness;
        for (float metallic : {0.0F, -0.0F, 1.0F, 0.4F, 0.999F, -inf, inf, nan}) {
            material.metallicFactor = metallic;
            mesh.surfaceRippleSeconds = -1.0F;
            check(&material, true);
            mesh.surfaceRippleSeconds = 40.0F;
            check(&material, true);
            check(&material, false);
        }
    }
    mesh.layer = RenderMeshLayer::ViewModel;
    check(nullptr, true);
    check(nullptr, false);
}

void testMeshLayerLighting() {
    using namespace novacore::render;
    RenderWorldLighting lighting{};
    lighting.sunDirection = {1, 0, 0};
    lighting.fillDirection = {0, -1, 0};
    lighting.ambientIntensity = -0.5F;
    lighting.fillIntensity = 3.0F;
    const auto first = detail::packMeshLayerLighting(lighting);
    expect(first.sunDirection == 0x8000ffffU && first.fillDirection == 0x00008000U,
           "layer uses the shader's separate octahedral sun and fill words");
    expect(first.ambientFill == detail::packUnitPair(0.02F, 1.0F),
           "ambient minimum and fill maximum occupy the original lanes");

    lighting.sunDirection = {};
    lighting.fillDirection = {-0.3F, 0.2F, -0.8F};
    lighting.ambientIntensity = 1.0F;
    lighting.fillIntensity = 0.375F;
    const auto second = detail::packMeshLayerLighting(lighting);
    expect(second.sunDirection == detail::packLightDirection({}) &&
           second.fillDirection == detail::packLightDirection(lighting.fillDirection) &&
           second.ambientFill == detail::packUnitPair(0.95F, 0.375F),
           "a new layer reflects changed directions and intensities");
}

void testBoundedPushPacking() {
    for (int x = -10; x <= 10; ++x) {
        for (int y = -10; y <= 10; ++y) {
            for (int z = -10; z <= 10; ++z) {
                if (x == 0 && y == 0 && z == 0) {
                    continue;
                }
                const Vec3 direction{static_cast<float>(x), static_cast<float>(y), static_cast<float>(z)};
                const auto decoded = decodeDirection(novacore::render::detail::packLightDirection(direction));
                const double chord = std::sqrt(static_cast<double>((decoded - unit(direction)).lengthSquared()));
                const float angle = static_cast<float>(2 * std::asin(chord * 0.5) * 180 / 3.14159265358979323846);
                maximumDirectionErrorDegrees = std::max(maximumDirectionErrorDegrees, angle);
                expect(angle < 0.01F, "packed world light direction stays within 0.01 degree in both hemispheres");
            }
        }
    }
    for (int i = 0; i <= 10000; ++i) {
        const float first = static_cast<float>(i) / 10000.0F;
        const float second = 1 - first;
        const auto packed = novacore::render::detail::packUnitPair(first, second);
        const float a = static_cast<float>(packed & 65535U) / 65535.0F;
        const float b = static_cast<float>(packed >> 16U) / 65535.0F;
        maximumScalarError = std::max({maximumScalarError, std::abs(a - first), std::abs(b - second)});
        expect(std::abs(a - first) <= 0.0000077F && std::abs(b - second) <= 0.0000077F,
               "packed light/material factors retain unorm16 precision");
    }
    expect(novacore::render::detail::packUnitPair(-1, 2) == 0xffff0000U, "packing clamps scalar endpoints");
    std::feclearexcept(FE_ALL_EXCEPT);
    expect(novacore::render::detail::packUnitPair(std::numeric_limits<float>::quiet_NaN(),
                                                  std::numeric_limits<float>::infinity()) == 0U,
           "non-finite scalar factors use a deterministic zero before integer conversion");
    expect((std::fetestexcept(FE_INVALID) & FE_INVALID) == 0,
           "non-finite factor handling does not perform an invalid float-to-integer conversion");
    expect(novacore::render::detail::packUnitPair(-std::numeric_limits<float>::infinity(), 0.5F) == 0x80000000U,
           "non-finite first factor does not affect the independent valid second factor");
    expect((decodeDirection(novacore::render::detail::packLightDirection({})) - Vec3{0, 0, 1}).lengthSquared() <
               0.00000001F,
           "zero light direction retains the renderer's +Z fallback within octahedral precision");
}
} // namespace

int main() {
    testInverseTransposeInstanceNormals();
    testMeshTransformEquivalence();
    testRepeatedHeadings();
    testRotationLightingAndBakedVertices();
    testBoundedPushPacking();
    testMeshLayerLighting();
    testMeshDrawConstants();
    testSurfaceRipplePacking();
    testPlanarReflection();
    testOutdoorSurfaceResponse();
    std::cout << "maximum packed direction error: " << maximumDirectionErrorDegrees
              << " degrees; scalar error: " << maximumScalarError << '\n';
    return failures == 0 ? EXIT_SUCCESS : EXIT_FAILURE;
}
