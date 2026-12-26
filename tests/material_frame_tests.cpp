#include "../engine/src/render/vulkan/materials/MaterialFrame.hpp"

#include <algorithm>
#include <array>
#include <cstddef>
#include <cstring>
#include <iostream>
#include <limits>
#include <vector>

using namespace novacore::render;

namespace {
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
    if (stride != ((528 + alignment - 1) / alignment) * alignment ||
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
    std::array<detail::MaterialFrameUniforms, 3> layers{};
    for (const auto plane : {std::optional<float>(-2.F), std::optional<float>{},
                             std::optional<float>(std::numeric_limits<float>::infinity())}) {
        for (bool ready : {false, true}) {
            detail::writeMaterialFrame(reinterpret_cast<std::byte*>(layers.data()), sizeof(layers[0]), {},
                                       1921, 1081, false, ready, true, {}, 1081, plane);
            const bool active = ready && plane && *plane == -2.F;
            if (layers[0].inspection[3] != unsigned(active) || layers[0].eye[3] != (active ? -2.F : 0.F) ||
                layers[1].inspection[3] || layers[2].inspection[3] || layers[1].eye[3] || layers[2].eye[3]) return 1;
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
