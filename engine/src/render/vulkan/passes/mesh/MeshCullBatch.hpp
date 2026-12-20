#pragma once

#include "../../../visibility/SpatialIndexRanges.hpp"

#include <array>
#include <algorithm>
#include <cstddef>
#include <cstdint>

namespace novacore::render::detail {

// Indexed commands for both layers and the light volume share one bounded
// stream per frame slot. A primitive either fits in full or draws directly.
inline constexpr std::uint32_t kMeshCommandCapacity = 16384;
inline constexpr std::uint32_t kMeshCullGroupSize = 64;
inline constexpr std::size_t kMeshRunMaskWords = kMeshCommandCapacity / 32;
using MeshRunStarts = std::array<std::uint32_t, kMeshRunMaskWords>;
static_assert(sizeof(MeshRunStarts) % 16 == 0 && kMeshCommandCapacity % kMeshCullGroupSize == 0);

// Each workgroup compacts an ordered piece of the stream independently.
// A slice never crosses a graphics state change or a device draw-count limit.
[[nodiscard]] constexpr std::uint32_t meshDrawSlice(std::uint32_t first, std::uint32_t remaining,
        std::uint32_t maxDrawCount, bool compact) {
    const auto limit = std::min(maxDrawCount, remaining);
    return compact ? std::min(limit, kMeshCullGroupSize - first % kMeshCullGroupSize) : limit;
}

constexpr void markMeshRun(MeshRunStarts& mask, std::uint32_t first) {
    mask[first / 32] |= std::uint32_t{1} << (first % 32);
}

[[nodiscard]] constexpr bool meshBatchFits(std::size_t used, std::size_t commands) {
    return commands && used < kMeshCommandCapacity && commands <= kMeshCommandCapacity - used;
}

// The first 12 bytes double as VkDispatchIndirectCommand.
struct MeshCullHeader {
    std::uint32_t x, y, z, count;
};
static_assert(sizeof(MeshCullHeader) == 16 && offsetof(MeshCullHeader, count) == 12);

[[nodiscard]] constexpr MeshCullHeader meshCullHeader(std::uint32_t count) {
    return {(count + kMeshCullGroupSize - 1) / kMeshCullGroupSize, 1, 1, count};
}

// std430 layout in mesh_cull.comp. Clip is the exact matrix pushed to the
// vertex shader, including jitter. Untrusted bounds never suppress a draw.
struct MeshCullCandidate {
    Mat4 clip;
    std::array<float, 4> center;
    std::array<float, 4> extent;
    std::uint32_t firstIndex, indexCount, firstInstance, cull;
};
static_assert(sizeof(MeshCullCandidate) == 112 && offsetof(MeshCullCandidate, center) == 64 &&
              offsetof(MeshCullCandidate, extent) == 80 && offsetof(MeshCullCandidate, firstIndex) == 96);

[[nodiscard]] inline MeshCullCandidate meshCullCandidate(const Mat4& clip, const CameraBounds& bounds,
        MeshIndexRange indices, std::uint32_t firstInstance, bool allowHiZ = false) {
    const auto& c = bounds.center;
    const auto& e = bounds.extent;
    const bool usable = bounds.valid && finiteVec3(c) && finiteVec3(e) && e.x >= 0 && e.y >= 0 && e.z >= 0;
    return {clip, {c.x, c.y, c.z, 1}, {e.x, e.y, e.z, 0},
        indices.firstIndex, indices.indexCount, firstInstance, usable ? (allowHiZ ? 3U : 1U) : 0U};
}

} // namespace novacore::render::detail
