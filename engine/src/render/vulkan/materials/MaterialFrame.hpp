#pragma once

#include "novacore/render/Renderer.hpp"
#include <array>
#include <cstddef>
#include <cstdint>
#include <optional>

namespace novacore::render::detail {

// std140 layout shared by textured shaders at set 1, binding 0.
struct MaterialFrameUniforms final {
    std::array<float, 4> right{};
    std::array<float, 4> down{};
    std::array<float, 4> forward{};
    std::array<float, 4> eye{}; // w: horizontal reflection plane height
    std::array<float, 4> parameters{}; // manual sRGB encoding, sky IBL enabled, maximum sky mip, local light count
    std::array<float, 4> keyRadiance{1,1,1,0};
    std::array<float, 4> fillRadiance{1,1,1,0};
    std::array<float, 4> ambientRadiance{1,1,1,0};
    std::array<std::array<float, 4>, 8> positionRadius{};
    std::array<std::array<float, 4>, 8> pointRadiance{};
    std::array<float,4> fogColorDensity{};
    std::array<float,4> fogHeightStartPhase{};
    std::array<float,4> panorama{};
    std::array<std::uint32_t,4> inspection{}; // w: planar, mesh depth, capture depth, contacts, irradiance, enhanced lighting.
    std::array<float,4> solarAtmosphere{-1, 0, 0, 0};
    std::array<float,4> hemisphereSlope{};
    // Linear radiance coefficients of the dynamic, prefiltered sky.
    std::array<float,4> skyZenith{}; // w is the box ambient intensity
    std::array<float,4> skyHorizon{};
    std::array<float,4> skyGround{}; // w is the cloud layer reference height
    std::array<std::array<float, 4>, 8> terrainPaths{};
    std::array<float,4> terrainBank{};
    std::array<float,4> terrainInfo{}; // path count, meadow height, meadow present, enabled
    std::array<float,4> grassWind{}; // slope XZ, phase, contact count
    std::array<float,4> grassBounds{}; // union of contact rectangles, min XZ / max XZ
    std::array<std::array<float,4>,3> grassClip{}; // jittered VP columns for world vectors
    std::array<std::array<float,4>,8> grassFeet{};
    std::array<std::array<float,4>,8> grassTrail{};
};
static_assert(sizeof(MaterialFrameUniforms) == 1024);
static_assert(offsetof(MaterialFrameUniforms, grassWind) == 688);
static_assert(offsetof(MaterialFrameUniforms, grassBounds) == 704);
static_assert(offsetof(MaterialFrameUniforms, grassClip) == 720);
static_assert(offsetof(MaterialFrameUniforms, grassFeet) == 768);
static_assert(offsetof(MaterialFrameUniforms, grassTrail) == 896);
static_assert(offsetof(MaterialFrameUniforms, terrainPaths) == 528);
static_assert(offsetof(MaterialFrameUniforms, terrainBank) == 656);
static_assert(offsetof(MaterialFrameUniforms, terrainInfo) == 672);
static_assert(offsetof(MaterialFrameUniforms, skyZenith) == 480);
static_assert(offsetof(MaterialFrameUniforms, skyHorizon) == 496);
static_assert(offsetof(MaterialFrameUniforms, skyGround) == 512);
static_assert(offsetof(MaterialFrameUniforms, hemisphereSlope) == 464);
static_assert(offsetof(MaterialFrameUniforms, solarAtmosphere) == 448);
static_assert(offsetof(MaterialFrameUniforms, inspection) == 432);
static_assert(offsetof(MaterialFrameUniforms, fogColorDensity) == 384);
static_assert(offsetof(MaterialFrameUniforms, keyRadiance) == 80);
static_assert(offsetof(MaterialFrameUniforms, positionRadius) == 128);
static_assert(offsetof(MaterialFrameUniforms, pointRadiance) == 256);
static_assert(offsetof(MaterialFrameUniforms, parameters) == 64);
static_assert(offsetof(MaterialFrameUniforms, parameters) + sizeof(float) == 68);
static_assert(offsetof(MaterialFrameUniforms, parameters) + 2 * sizeof(float) == 72);

inline constexpr std::uint32_t materialFrameLayerCount = 3;

// The device limit supplied by the backend is at least one.
[[nodiscard]] constexpr std::uint32_t materialFrameStride(std::uint64_t alignment) {
    return static_cast<std::uint32_t>((sizeof(MaterialFrameUniforms) + alignment - 1) / alignment * alignment);
}

[[nodiscard]] constexpr std::uint32_t materialFrameOffset(RenderMeshLayer layer, bool skyPanorama, std::uint32_t stride) {
    const std::uint32_t slot = layer == RenderMeshLayer::ViewModel ? 1U : skyPanorama ? 2U : 0U;
    return slot * stride;
}

[[nodiscard]] MaterialFrameUniforms materialFrameUniforms(const RenderCamera3D& camera, std::uint32_t width,
                                                         std::uint32_t height, bool encodeSrgb);
void setMaterialFrameLights(MaterialFrameUniforms& frame, const RenderWorldLighting& lighting);

// The caller owns a mapped range of materialFrameLayerCount * stride bytes.
// Only shader-visible bytes are written. Alignment gaps belong to the caller.
void writeMaterialFrame(std::byte* destination, std::uint32_t stride, const RenderFrameInfo& frame,
                        std::uint32_t width, std::uint32_t height, bool encode, bool environmentPrepared,
                        bool skyAvailable, std::array<float, 2> worldJitter = {}, std::uint32_t outputHeight = 0,
                        std::optional<float> reflectionHeight = {}, bool depthReceiver = false, bool contacts = false,
                        bool poseProjection = false, bool localIrradianceActive = false);

} // namespace novacore::render::detail
