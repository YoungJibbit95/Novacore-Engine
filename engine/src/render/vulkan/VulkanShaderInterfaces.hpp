#pragma once

#include "resources/mesh/GpuSkinningData.hpp"

#include <array>
#include <cstddef>
#include <cstdint>

namespace novacore::render::detail {

// Shared host/shader binary contracts. Used by recording, mesh upload and
// pipeline construction; keep field order, size and offsets in sync with GLSL.
struct SkyPushConstants final {
    std::array<float, 4> zenithColor{};
    std::array<float, 4> horizonColor{};
    std::array<float, 4> groundColor{};
    std::array<float, 4> parameters{};
    std::array<float, 4> sunDirectionSize{};
    std::array<float, 4> rayForwardHaze{};
    std::array<float, 4> rayRightCloud{};
    std::array<float, 4> rayDown{};
};

struct TranslucentQuadPushConstants final {
    std::array<float, 16> viewProjection{};
    std::array<float, 4> centerSoftness{}; // Negative softness selects additive emission.
    std::array<float, 4> right{};
    std::array<float, 4> up{};
    std::array<float, 4> color{};
};

struct WorldBoxPushConstants final {
    std::array<float, 16> viewProjection{};
    std::array<float, 4> center{};
    std::array<float, 4> halfExtents{};
    std::array<float, 4> color{};
    std::array<float, 4> lightDirectionAmbient{};
};

struct WorldMeshPushConstants final {
    std::array<float, 16> worldViewProjection{};
    std::array<float, 4> color{};
    std::array<float, 4> normalRotation{};
    std::array<float, 3> inverseScale{};
    std::uint32_t sunDirection = 0;
    std::array<std::uint32_t, 4> lightingMaterial{};
};

struct WorldLinePushConstants final {
    std::array<float, 16> viewProjection{};
    std::array<float, 4> start{};
    std::array<float, 4> end{};
    std::array<float, 4> color{};
};

struct UiPushConstants final {
    std::array<float, 2> viewport{};
    std::array<std::uint32_t, 2> glyphRows{};
    std::array<float, 4> rectOrLine{};
    std::array<float, 4> color{};
    std::array<float, 4> endColor{};
    std::uint32_t surface{};
};

struct VulkanMeshVertex final {
    float position[3]{};
    float normal[3]{0.0F, 1.0F, 0.0F};
    float texcoord[2]{};
    float texcoord1[2]{};
};
static_assert(sizeof(VulkanMeshVertex) == detail::kSkinningVertexFloats * sizeof(float));

static_assert(sizeof(SkyPushConstants) <= 128, "Sky push constants must stay under the Vulkan minimum limit");
static_assert(sizeof(TranslucentQuadPushConstants) == 128);
static_assert(sizeof(WorldBoxPushConstants) <= 128, "World box push constants must stay under the Vulkan minimum limit");
static_assert(sizeof(WorldMeshPushConstants) <= 128, "World mesh push constants must stay under the Vulkan minimum limit");
static_assert(offsetof(WorldMeshPushConstants, normalRotation) == 80);
static_assert(offsetof(WorldMeshPushConstants, inverseScale) == 96);
static_assert(offsetof(WorldMeshPushConstants, sunDirection) == 108);
static_assert(offsetof(WorldMeshPushConstants, lightingMaterial) == 112);
static_assert(sizeof(WorldLinePushConstants) <= 128, "World line push constants must stay under the Vulkan minimum limit");
static_assert(offsetof(UiPushConstants, endColor) == 48 && offsetof(UiPushConstants, surface) == 64);
static_assert(sizeof(UiPushConstants) <= 128, "UI push constants must stay under the Vulkan minimum limit");
static_assert(offsetof(UiPushConstants, glyphRows) == 8 && offsetof(UiPushConstants, rectOrLine) == 16);

} // namespace novacore::render::detail
