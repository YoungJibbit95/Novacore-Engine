#include "../engine/src/render/vulkan/materials/MaterialFrame.hpp"
#include "../engine/src/render/vulkan/materials/LocalIrradianceStorage.hpp"
#include "../engine/src/render/postprocessing/history/WorldHistory.hpp"

#include <algorithm>
#include <array>
#include <cstddef>
#include <cstring>
#include <iostream>
#include <limits>
#include <vector>

using namespace novacore::render;

namespace {
bool checkGrassMotion() {
    RenderFrameInfo frame;
    frame.camera3D.enabled = true;
    frame.camera3D.position = {-90, 1.7F, 13};
    frame.camera3D.yawDegrees = 31.F;
    frame.camera3D.pitchDegrees = -16.F;
    auto& motion = frame.grassMotion;
    motion.wind = {.175F, .082F};
    motion.seconds = 2.5F;
    motion.count = 100;
    motion.contacts[0] = {{-90,0,14}, {-91,0,14}, .5F, .84F};
    motion.contacts[1] = {{-90,3,14}, {-91,0,14}, .5F, .84F}; // vertical cut
    motion.contacts[2] = {{-90,0,14}, {-91,0,14}, .5F, std::numeric_limits<float>::quiet_NaN()};
    motion.contacts[3] = {{90,0,14}, {91,0,14}, .5F, .9F}; // far
    for (unsigned width : {1536U,1920U}) {
        const unsigned height = width * 9 / 16;
        const std::array jitter{.24F / width,-.4F / height};
        std::array<detail::MaterialFrameUniforms,3> slots{};
        detail::writeMaterialFrame(reinterpret_cast<std::byte*>(slots.data()), sizeof(slots[0]),
                                   frame, width, height, false, false, false, jitter);
        const auto& u = slots[0];
        if (u.grassWind != std::array{.175F,.082F,2.5F,1.F} ||
            u.grassBounds != std::array{-91.5F,13.5F,-89.5F,14.5F} ||
            u.grassFeet[0] != std::array{-90.F,0.F,14.F,4.F} ||
            u.grassTrail[0] != std::array{-1.F,0.F,1.F,.84F} ||
            slots[1].grassWind != std::array<float,4>{} || slots[2].grassWind != std::array<float,4>{})
            return false;
        const auto vp = detail::jitterProjection(detail::cameraViewProjection(frame.camera3D,width,height),jitter);
        for (unsigned i=0; i<3; ++i)
            for (unsigned j=0; j<4; ++j)
                if (std::abs(vp.at(j,i)-u.grassClip[i][j]) > 1e-6F) return false;
    }
    return true;
}

bool checkIrradiance() {
    constexpr auto stride = detail::irradianceSlotStride(256);
    static_assert(stride % 256 == 0 && stride >= detail::irradianceSlotBytes);
    std::vector<std::byte> mapped(2 * stride, std::byte{0xcd});
    const auto first = std::span{mapped}.first(detail::irradianceSlotBytes);
    const auto second = std::span{mapped}.subspan(stride, detail::irradianceSlotBytes);
    detail::LocalIrradianceSlot a, b;
    RenderFrameInfo frame;
    frame.camera3D.enabled = true;
    frame.meshWaterDepthEnabled = true;
    frame.lighting.ambientIntensity = .37F;
    auto publish = [&](unsigned marker) {
        auto field = std::make_shared<LocalIrradianceField>();
        field->origin = {-24.F, 1.F, 2.F};
        field->spacing = {2.F, 1.F, 2.F};
        field->dimensions = {2, 2, 2};
        field->probes.resize(8);
        field->probes.back()[3] = marker;
        frame.localIrradiance = std::move(field);
    };
    publish(0xff102030U);
    const auto checkWorld = [&](bool active) {
        std::array<detail::MaterialFrameUniforms, 3> layers{};
        detail::writeMaterialFrame(reinterpret_cast<std::byte*>(layers.data()), sizeof(layers[0]), frame,
                                   1536, 864, false, true, true, {}, 1080, -2.F, true, true, true, active);
        return layers[0].inspection[3] == (active ? 31U : 15U) &&
               layers[0].skyZenith[3] == (active ? .37F : 0.F) &&
               !layers[1].inspection[3] && !layers[2].inspection[3] &&
               !layers[1].skyZenith[3] && !layers[2].skyZenith[3];
    };
    if (a.update(first, frame).active || !checkWorld(false)) return false;
    frame.localIrradianceEnabled = true;
    if (a.update(first.first(detail::irradianceFallbackBytes), frame).active) return false;
    const auto upload = a.update(first, frame);
    if (!localIrradianceAllowed())
        return !upload.active && !upload.bytes && checkWorld(upload.active) && first[0] == std::byte{0xcd};
    constexpr auto bytes = 48 + 8 * 16;
    if (!upload.active || upload.bytes != bytes || !checkWorld(upload.active) || first[bytes] != std::byte{0xcd} ||
        second[0] != std::byte{0xcd} || std::memcmp(first.data(), frame.localIrradiance->origin.data(), 16) ||
        std::memcmp(first.data() + 16, frame.localIrradiance->spacing.data(), 16) ||
        std::memcmp(first.data() + 32, frame.localIrradiance->dimensions.data(), 16) ||
        std::memcmp(first.data() + 48, frame.localIrradiance->probes.data(), bytes - 48)) return false;
    frame.camera3D.position = {30, 8, 24};
    const auto reuse = a.update(first, frame);
    if (!reuse.active || reuse.bytes || b.update(second, frame).bytes != bytes) return false;
    frame.localIrradianceEnabled = false;
    if (a.update(first, frame).active) return false;
    frame.localIrradianceEnabled = true;
    frame.camera3D.enabled = false;
    if (a.update(first, frame).active) return false;
    frame.camera3D.enabled = true;
    frame.camera3D.position.x = std::numeric_limits<float>::quiet_NaN();
    if (a.update(first, frame).active) return false;
    frame.camera3D.position.x = 0;
    const std::weak_ptr previous = frame.localIrradiance;
    publish(0xffabcd01U);
    if (!previous.expired() || a.update(first, frame).bytes != bytes ||
        !std::memcmp(first.data(), second.data(), bytes)) return false;
    // A replacement device needs a fresh upload even for the same world.
    b = {};
    if (b.update(second, frame).bytes != bytes || std::memcmp(first.data(), second.data(), bytes)) return false;
    auto maximum = std::make_shared<LocalIrradianceField>();
    maximum->spacing = {1.F, 1.F, 1.F};
    maximum->dimensions = {128, 12, 128};
    maximum->probes.resize(kLocalIrradianceMaxProbes);
    maximum->probes.back()[3] = 0xffffffffU;
    frame.localIrradiance = std::move(maximum);
    if (a.update(first.first(first.size() - 1), frame).active ||
        a.update(first, frame).bytes != first.size() || first.back() != std::byte{0xff} ||
        mapped[first.size()] != std::byte{0xcd}) return false;
    frame.localIrradiance = std::make_shared<LocalIrradianceField>();
    if (a.update(first, frame).active) return false;
    frame.localIrradiance.reset();
    return !b.update(second, frame).active;
}

// Match materialWorldPosition(camera_clip) against MeshPass::recordViewModel.
// The control uses the old unjittered viewmodel projection. Simulate the
// former mismatch separately to prove this test can detect the regression.
bool checkPoseProjection(unsigned width, unsigned height) {
    RenderFrameInfo frame;
    frame.camera3D.enabled = frame.temporalResolve = true;
    frame.camera3D.verticalFovDegrees = 76.F;
    frame.camera3D.position = {};
    const auto camera = detail::viewModelCamera(frame.camera3D);
    const auto projection = detail::cameraViewProjection(camera, width, height);
    const std::array<float, 4> point{.05F, -.1F, .8F, 1.F};
    float previousError = 0, correctedError = 0;
    for (unsigned phase = 0; phase < 8; ++phase) {
        const auto params = detail::historyParams(frame, {}, width, height, phase);
        const std::array jitter{params.sampling[0], params.sampling[1]};
        for (bool pose : {false, true}) {
            std::array<detail::MaterialFrameUniforms, 3> layers{};
            detail::writeMaterialFrame(reinterpret_cast<std::byte*>(layers.data()), sizeof(layers[0]), frame,
                                       width, height, false, true, true, jitter, 1080, {}, false, true, pose);
            const auto& view = layers[1];
            if (view.right[3] != (pose ? jitter[0] : 0.F) || view.down[3] != (pose ? jitter[1] : 0.F) ||
                view.inspection[3] != 0 || view.forward[3] != 0) return false;
            auto matrix = pose ? detail::jitterProjection(projection, jitter) : projection;
            std::array<float, 4> clip{};
            for (unsigned row = 0; row < 4; ++row)
                for (unsigned col = 0; col < 4; ++col)
                    clip[row] += matrix.at(row, col) * point[col];
            const auto error = [&](float dx, float dy) {
                float sum = 0;
                for (unsigned i = 0; i < 3; ++i) {
                    float diff = view.eye[i] + view.right[i] * (clip[0] - 2*dx*clip[3]) +
                                 view.down[i] * (clip[1] - 2*dy*clip[3]) + view.forward[i] * clip[3] - point[i];
                    sum += diff * diff;
                }
                return std::sqrt(sum);
            };
            if (pose) previousError = std::max(previousError, error(0,0));
            correctedError = std::max(correctedError, error(view.right[3], view.down[3]));
        }
    }
    std::cout << "FP " << width << " max error (mm), 8 phases and control " << previousError * 1000.F
              << " -> " << correctedError * 1000.F << '\n';
    return previousError > .0005F && correctedError < .000001F;
}

bool checkFrames(bool encode, bool environment, bool skyAvailable, bool textured, std::uint32_t alignment) {
    RenderFrameInfo frame;
    frame.camera3D.position = {14, 2, -3};
    frame.camera3D.verticalFovDegrees = 88;
    frame.debugView = RenderDebugView::Metallic;
    frame.materialTexturesEnabled = textured;
    frame.sky.enabled = true;
    frame.sky.solarAtmosphere = true;
    frame.sky.cloudSeconds = 12.5F;
    frame.sky.zenithColor = {0.09F, 0.3F, 0.9F, 1};
    frame.sky.groundColor = {0.64F, 0.5F, 0.14F, 1};
    frame.sky.panoramaSeconds = std::numeric_limits<float>::quiet_NaN();
    frame.sky.panoramaFlow = 1.7F;
    frame.sky.panoramaScintillation = -0.3F;
    frame.lighting.heightFog.density = 0.03F;
    frame.lighting.heightFog.solarScattering = true;
    frame.lighting.pointLightCount = 1;
    frame.lighting.pointLights[0] = {{8, 2, 1}, 9, {1, 0.4F, 0.2F}, 2.5F};

    const auto stride = detail::materialFrameStride(alignment);
    if (stride != ((1024 + alignment - 1) / alignment) * alignment ||
        detail::materialFrameOffset(RenderMeshLayer::World, false, stride) != 0 ||
        detail::materialFrameOffset(RenderMeshLayer::ViewModel, true, stride) != stride ||
        detail::materialFrameOffset(RenderMeshLayer::World, true, stride) != 2 * stride) return false;

    std::vector<std::byte> bytes(3 * stride, std::byte{0xcd});
    detail::writeMaterialFrame(bytes.data(), stride, frame, 1920, 1080, encode, environment, skyAvailable, {0.0002F, -0.0003F});
    std::array<detail::MaterialFrameUniforms, 3> layers;
    for (std::size_t i = 0; i < layers.size(); ++i) {
        const auto start = bytes.data() + i * stride;
        std::memcpy(&layers[i], start, sizeof(layers[i]));
        if (!std::all_of(start + sizeof(layers[i]), start + stride,
                         [](std::byte value) { return value == std::byte{0xcd}; })) return false;
    }
    const auto& [world, view, panorama] = layers;
    const std::array<float, 4> expected{float(encode), float(environment), environment ? 7.F : 0.F, 1.F};
    const std::array<float, 4> zero{};
    return world.parameters == expected && view.parameters == expected && panorama.parameters == expected &&
           world.eye == std::array<float, 4>{14, 2, -3, 0} && world.right != view.right &&
           world.right == panorama.right && world.right[3] == 0.0002F && world.down[3] == -0.0003F &&
           view.right[3] == 0 && view.down[3] == 0 && world.positionRadius[0] == std::array<float, 4>{8, 2, 1, 9} &&
           world.positionRadius == view.positionRadius && world.pointRadiance == panorama.pointRadiance &&
           world.inspection[0] == static_cast<unsigned>(RenderDebugView::Metallic) && world.inspection[1] == 1 &&
           world.inspection[2] == 0 && world.skyZenith == zero && world.skyHorizon == zero &&
           world.skyGround == zero && view.skyGround == zero && panorama.skyGround == zero &&
           world.inspection == view.inspection && world.inspection == panorama.inspection &&
           world.fogColorDensity[3] == 0.03F && view.fogColorDensity[3] == 0 && panorama.fogColorDensity[3] == 0 &&
           world.solarAtmosphere[0] == 12.5F && view.solarAtmosphere == world.solarAtmosphere &&
           world.panorama == zero && view.panorama == zero && panorama.panorama == std::array<float, 4>{0, 1, 0, 1} &&
           (world.hemisphereSlope != zero) == (skyAvailable && textured) &&
           view.hemisphereSlope == zero && panorama.hemisphereSlope == zero;
}
} // namespace

int main() {
    if (!checkGrassMotion()) {
        std::cerr << "Grass motion projection, contacts or slot isolation failure\n";
        return 1;
    }
    if (!checkIrradiance()) {
        std::cerr << "Local irradiance slot, packing or material flag failure\n";
        return 1;
    }
    if (!checkPoseProjection(1536,864) || !checkPoseProjection(1920,1080)) return 1;
    {
        RenderFrameInfo frame;
        auto& lights = frame.lighting;
        lights.pointLightCount = 3;
        lights.pointLights[0] = {{1,2,3}, 8, {1,.5F,.2F}, 12, true, .18F};
        lights.pointLights[1] = {{2,3,4}, 6, {1,1,1}, 7, true, 0};
        lights.pointLights[2] = {{3,4,5}, 5, {1,1,1}, 4};
        detail::MaterialFrameUniforms u{};
        detail::setMaterialFrameLights(u, lights);
        if (u.parameters[3] != 3 || u.pointRadiance[0][3] != .18F || u.pointRadiance[1][3] != -1.F ||
            u.pointRadiance[2][3] != 0.F || u.pointRadiance[0][1] != 6.F) return 1;
        lights.pointLights[0].emitterUp = {1.F,0,0};
        lights.duskBlend = .6F;
        detail::setMaterialFrameLights(u, lights);
        if (u.pointRadiance[0][3] != float(0xfe7f7f) || u.ambientRadiance[3] != .6F) return 1;
        lights.duskBlend = std::numeric_limits<float>::quiet_NaN();
        detail::setMaterialFrameLights(u, lights);
        if (u.ambientRadiance[3] != 0.F) return 1;
    }
    std::array<detail::MaterialFrameUniforms, 3> layers{};
    RenderFrameInfo park;
    park.terrain.enabled = park.terrain.hasMeadow = true;
    park.terrain.pathCount = 99;
    park.terrain.meadowHeight = 0.022F;
    park.terrain.paths[0] = {0, 0, std::numeric_limits<float>::infinity(), 2};
    park.terrain.paths[1] = {-99.F, 12.F, 39.F, 2.F};
    park.terrain.bank = {-114.F, -29.F, 18.F, 10.5F};
    detail::writeMaterialFrame(reinterpret_cast<std::byte*>(layers.data()), sizeof(layers[0]), park,
                               1920, 1080, false, true, true);
    if (layers[0].terrainPaths[0] != park.terrain.paths[1] || layers[0].terrainBank != park.terrain.bank ||
        layers[0].terrainInfo != std::array<float,4>{1, .022F, 1, 1} ||
        layers[1].terrainInfo[3] || layers[2].terrainInfo[3]) return 1;
    for (const auto plane : {std::optional<float>(-2.F), std::optional<float>{},
                             std::optional<float>(std::numeric_limits<float>::infinity())}) {
        for (bool ready : {false, true}) {
            detail::writeMaterialFrame(reinterpret_cast<std::byte*>(layers.data()), sizeof(layers[0]), {},
                                       1921, 1081, false, ready, true, {}, 1081, plane);
            const bool active = ready && plane && *plane == -2.F;
            if (layers[0].inspection[3] != unsigned(active) || layers[0].eye[3] != (active ? -2.F : 0.F) ||
                layers[1].inspection[3] || layers[2].inspection[3] || layers[1].eye[3] || layers[2].eye[3]) return 1;
            RenderFrameInfo lake;
            lake.meshWaterDepthEnabled = true;
            for (bool tagged : {false, true}) {
                detail::writeMaterialFrame(reinterpret_cast<std::byte*>(layers.data()), sizeof(layers[0]), lake,
                                           1921, 1081, false, ready, true, {}, 1081, plane, tagged);
                const unsigned expected = active ? (tagged ? 7U : 3U) : 2U;
                if (layers[0].inspection[3] != expected || layers[1].inspection[3] ||
                    layers[2].inspection[3] || layers[0].eye[3] != (active ? -2.F : 0.F)) return 1;
                detail::writeMaterialFrame(reinterpret_cast<std::byte*>(layers.data()), sizeof(layers[0]), lake,
                                           1921, 1081, false, ready, true, {}, 1081, plane, tagged, true);
                if (layers[0].inspection[3] != (expected | 8U) || layers[1].inspection[3] ||
                    layers[2].inspection[3]) return 1;
                lake.enhancedMaterialLighting = true;
                detail::writeMaterialFrame(reinterpret_cast<std::byte*>(layers.data()), sizeof(layers[0]), lake,
                                           1921, 1081, false, ready, true, {}, 1081, plane, tagged, true);
                if (layers[0].inspection[3] != (expected | 8U | 32U) || layers[1].inspection[3] ||
                    layers[2].inspection[3]) return 1;
                lake.enhancedMaterialLighting = false;
            }
        }
    }
    const auto bias = [&](unsigned height, std::array<float, 2> jitter) {
        detail::writeMaterialFrame(reinterpret_cast<std::byte*>(layers.data()), sizeof(layers[0]), {},
                                   1536, height, false, false, true, jitter, 1080);
        return layers[0].forward[3];
    };
    const std::array jitter{0.0002F, -0.0003F};
    if (bias(1080, jitter) != 0 || bias(864, {}) != 0 || bias(540, jitter) != -0.5F ||
        bias(864, jitter) < -0.323F || bias(864, jitter) > -0.321F ||
        layers[1].forward[3] != 0 || layers[2].forward[3] != 0) return 1;
    for (unsigned flags = 0; flags < 16; ++flags) {
        for (const auto alignment : {1U, 64U, 256U}) {
            if (!checkFrames(flags & 1, flags & 2, flags & 4, flags & 8, alignment)) {
                std::cerr << "Material frame packing failed for flags " << flags << ", alignment " << alignment << '\n';
                return 1;
            }
        }
    }
}
