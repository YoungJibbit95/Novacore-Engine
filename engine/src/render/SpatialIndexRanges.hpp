#pragma once

#include "CameraCulling.hpp"

#include <algorithm>
#include <array>
#include <cstdint>
#include <limits>
#include <span>
#include <vector>

namespace novacore::render::detail {

struct MeshIndexRange final {
    std::uint32_t firstIndex = 0;
    std::uint32_t indexCount = 0;

    [[nodiscard]] std::uint32_t end() const { return firstIndex + indexCount; }
};

struct BoundedMeshIndexRange final {
    MeshIndexRange indices;
    CameraBounds bounds;
};

[[nodiscard]] inline std::vector<BoundedMeshIndexRange> buildSpatialIndexRanges(
    std::span<const math::Vec3> positions, std::span<const std::uint32_t> indices, const MeshBounds& primitiveBounds) {
    constexpr std::size_t minIndices = 6144;
    constexpr std::size_t minTrianglesPerRange = 256;
    constexpr std::size_t maxRanges = 24;
    constexpr float minPrimitiveSpan = 24.0F;
    if (indices.size() < minIndices || indices.size() > std::numeric_limits<std::uint32_t>::max() ||
        indices.size() % 3 != 0 || !primitiveBounds.valid) {
        return {};
    }

    const auto extent = primitiveBounds.halfExtents();
    const float longest = std::max({extent.x, extent.y, extent.z});
    if (longest < minPrimitiveSpan * 0.5F) {
        return {};
    }
    const auto dominantExtent = [extent, longest](math::Vec3 v) {
        if (longest == extent.x) return v.x;
        return longest == extent.y ? v.y : v.z;
    };
    const std::size_t triangleCount = indices.size() / 3;
    const std::size_t indicesPerRange = 3 * std::max(minTrianglesPerRange, (triangleCount + maxRanges - 1) / maxRanges);
    std::vector<BoundedMeshIndexRange> ranges;
    ranges.reserve((indices.size() + indicesPerRange - 1) / indicesPerRange);
    bool useful = false;
    // Preserve the original triangle order and share the same index buffer with the shadow pass.
    for (std::size_t first = 0; first < indices.size(); first += indicesPerRange) {
        const std::size_t end = std::min(first + indicesPerRange, indices.size());
        MeshBounds bounds;
        for (std::size_t i = first; i < end; ++i) {
            const auto vertex = indices[i];
            if (vertex >= positions.size() || !finiteVec3(positions[vertex])) {
                return {};
            }
            bounds.include(positions[vertex]);
        }
        const auto box = cameraBounds(bounds);
        useful |= dominantExtent(box.extent) <= longest * 0.75F;
        ranges.push_back({{static_cast<std::uint32_t>(first), static_cast<std::uint32_t>(end - first)}, box});
    }
    if (!useful) {
        ranges.clear();
    }
    return ranges;
}

struct VisibleMeshIndexRanges final {
    std::array<MeshIndexRange, 3> ranges{};
    std::size_t drawCount = 0;
    std::uint32_t submittedIndices = 0;

    [[nodiscard]] static VisibleMeshIndexRanges full(std::uint32_t count) {
        VisibleMeshIndexRanges result;
        result.ranges.front() = {0, count};
        result.drawCount = 1;
        result.submittedIndices = count;
        return result;
    }
};

[[nodiscard]] inline VisibleMeshIndexRanges selectVisibleIndexRanges(
    std::span<const BoundedMeshIndexRange> boundedRanges, const CameraFrustum& frustum) {
    constexpr std::uint32_t minGapIndices = 2048;
    std::array<MeshIndexRange, 2> gaps{};
    std::uint32_t firstVisible = 0;
    std::uint32_t endVisible = 0;
    for (const auto& range : boundedRanges) {
        if (frustum.classify(range.bounds) == FrustumRelation::Outside) {
            continue;
        }

        const auto first = range.indices.firstIndex;
        if (endVisible == 0) {
            firstVisible = first;
        } else if (const MeshIndexRange gap{endVisible, first - endVisible}; gap.indexCount >= minGapIndices) {
            // Trim both ends for free. Only the two largest interior holes can add a draw.
            if (gap.indexCount > gaps[0].indexCount) {
                gaps[1] = gaps[0];
                gaps[0] = gap;
            } else if (gap.indexCount > gaps[1].indexCount) {
                gaps[1] = gap;
            }
        }
        endVisible = range.indices.end();
    }

    VisibleMeshIndexRanges visible;
    if (endVisible == 0) {
        return visible;
    }
    if (gaps[1].firstIndex < gaps[0].firstIndex) {
        std::swap(gaps[0], gaps[1]);
    }
    auto first = firstVisible;
    for (const auto& gap : gaps) {
        if (gap.indexCount != 0) {
            visible.ranges[visible.drawCount++] = {first, gap.firstIndex - first};
            first = gap.end();
        }
    }
    visible.ranges[visible.drawCount++] = {first, endVisible - first};
    visible.submittedIndices = endVisible - firstVisible - gaps[0].indexCount - gaps[1].indexCount;
    return visible;
}

} // namespace novacore::render::detail
