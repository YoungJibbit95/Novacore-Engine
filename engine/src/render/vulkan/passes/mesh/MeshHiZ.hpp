#pragma once

#include "../../../camera/RenderMath.hpp"
#include "novacore/render/Renderer.hpp"

#include <array>
#include <bit>
#include <cstddef>
#include <cstdint>
#include <span>

namespace novacore::render::detail {

// std430 binding 3 in mesh_hiz.glsl. Powers of two make every parent cover
// a complete group of children, including the final 2x1 -> 1x1 reduction.
inline constexpr unsigned kMeshHiZWidth = 128;
inline constexpr unsigned kMeshHiZHeight = 64;
inline constexpr unsigned kMeshHiZMaxBoxes = 128;
// Query selection stops no later than 2x1. Every queried parent therefore
// has four children. The final 1x1 reduction remains part of the packet.
static_assert(std::has_single_bit(kMeshHiZWidth) && kMeshHiZWidth == 2 * kMeshHiZHeight);
inline constexpr unsigned kMeshHiZValues = [] {
    unsigned values = 1; // root
    for (unsigned w = kMeshHiZWidth; w > 1; w /= 2) values += w * (w / 2);
    return values;
}();
static_assert(kMeshHiZValues == 10923);
struct MeshHiZPacket {
    std::array<std::uint32_t, 4> header; // ready, viewport width, height, contributing boxes
    std::array<float, kMeshHiZValues> depth;
};
static_assert(offsetof(MeshHiZPacket, depth) == 16);
static_assert(sizeof(MeshHiZPacket) == 16 + kMeshHiZValues * sizeof(float));

[[nodiscard]] bool isSolidUnitBox(std::span<const math::Vec3> positions, std::span<const std::uint32_t> indices);
void beginMeshHiZ(MeshHiZPacket& packet, std::uint32_t viewportWidth, std::uint32_t viewportHeight);
void addMeshHiZWorldBoxes(MeshHiZPacket& packet, const Mat4& viewProjection, std::span<const RenderBox3D> boxes);
// Only an accepted opaque base-index draw of verified static cube topology
// may contribute. clip is the matrix actually submitted with that draw.
void addMeshHiZUnitBox(MeshHiZPacket& packet, const Mat4& clip);
// Returns the number of fully covered base tiles for frame diagnostics.
unsigned finishMeshHiZ(MeshHiZPacket& packet);

} // namespace novacore::render::detail
