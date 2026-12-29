#pragma once

#include "../../../visibility/CameraCulling.hpp"
#include "novacore/render/Renderer.hpp"

#include <array>
#include <cstddef>
#include <cstdint>

namespace novacore::render::detail {

// Each dispatch group owns a contiguous range in both buffers. Small scenes
// retain direct draws. Larger than capacity also falls back, never truncates.
inline constexpr std::uint32_t kWorldBoxGroupSize = 128;
inline constexpr std::uint32_t kWorldBoxCapacity = 8192;
inline constexpr std::uint32_t kMinIndirectBoxes = 32;

[[nodiscard]] constexpr std::uint32_t worldBoxGroupCount(std::size_t count) {
    if (count < kMinIndirectBoxes || count > kWorldBoxCapacity) return 0;
    return (static_cast<std::uint32_t>(count) + kWorldBoxGroupSize - 1) / kWorldBoxGroupSize;
}

// std430 storage and the graphics pipeline's instance vertex stream.
struct WorldBoxInstance final {
    std::array<float, 4> centerReceiver;
    std::array<float, 4> extent;
    std::array<float, 4> color;
};
static_assert(sizeof(WorldBoxInstance) == 48 && offsetof(WorldBoxInstance, extent) == 16 &&
              offsetof(WorldBoxInstance, color) == 32);

// Shared by push constants and instances. The culler only uses xyz.
// Bit 0 excludes contact casting, bit 1 local irradiance. Default is zero.
[[nodiscard]] inline std::array<float, 4> worldBoxExtent(math::Vec3 extent, const RenderBox3D& box) {
    const unsigned flags = (box.castsShadow ? 0U : 1U) | (box.receivesLocalIrradiance ? 0U : 2U);
    return {extent.x, extent.y, extent.z, static_cast<float>(flags)};
}

[[nodiscard]] inline WorldBoxInstance worldBoxInstance(const RenderBox3D& box) {
    const auto extent = worldBoxCameraBounds(box.center, box.halfExtents).extent;
    return {{box.center.x, box.center.y, box.center.z, box.receivesShadow ? 1.0F : 0.0F},
            worldBoxExtent(extent, box), box.color};
}

// Same planes and conservative roundoff scale as CameraFrustum::classify.
struct WorldBoxCullConstants final {
    std::array<std::array<float, 4>, 6> planes{};
    std::array<float, 4> coefficientScale{};
    std::uint32_t count{};
    std::uint32_t cull{};
};
static_assert(sizeof(WorldBoxCullConstants) == 120 && offsetof(WorldBoxCullConstants, count) == 112);

[[nodiscard]] inline WorldBoxCullConstants worldBoxCullConstants(const Mat4& viewProjection,
        std::uint32_t count, bool cull) {
    WorldBoxCullConstants data;
    data.count = count;
    if (!cull) return data;
    const auto frustum = cameraFrustum(viewProjection);
    if (!frustum.valid) return data;
    data.cull = 1;
    data.coefficientScale = frustum.coefficientScale;
    for (std::size_t i = 0; i < data.planes.size(); ++i) {
        const auto& p = frustum.planes[i];
        data.planes[i] = {p.normal.x, p.normal.y, p.normal.z, p.offset};
    }
    return data;
}

} // namespace novacore::render::detail
