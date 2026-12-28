#pragma once

#include "../../VulkanShaderInterfaces.hpp"
#include "../../../visibility/SpatialIndexRanges.hpp"

#include <algorithm>
#include <array>
#include <cmath>
#include <cstdint>
#include <vector>

namespace novacore::render::detail {

// Upload-time addition to the existing static vertex and index buffers.
// All tiers share one binding, so a change of LOD cannot split an indirect run.
struct RibbonLods final {
    std::array<MeshIndexRange, 2> levels{};
    std::vector<std::uint32_t> indices;
};

// Recognise independent, tapered strips: three vertices per cross section,
// a raised centre seam and a final tip fan. Only accept the entire primitive.
// No material names, path conventions or placement IDs are required.
[[nodiscard]] inline RibbonLods buildRibbonLods(const assets::GltfPrimitiveData& source,
    const assets::GltfMaterialData* material, const MeshBounds& bounds, std::vector<VulkanMeshVertex>& vertices) {
    const auto& points = source.positions;
    if (!material || !material->doubleSided || material->alphaMode != "OPAQUE" ||
        !(material->baseColorFactor[3] >= 1.0F) || source.indexLods || source.skinIndex >= 0 ||
        !source.joints.empty() || !source.weights.empty() || !bounds.valid ||
        points.size() != vertices.size() || points.size() > 54000) return {};

    // Keep 16-bit indices, including the two new side vertices per strip.
    std::uint32_t rows = 3;
    while (rows <= 4 && (points.size() % (3 * rows + 1) != 0 ||
        (points.size() / (3 * rows + 1)) * (12 * rows - 6) != source.indices.size())) ++rows;
    if (rows > 4) return {};
    const auto stride = 3 * rows + 1;
    const auto count = static_cast<std::uint32_t>(points.size()) / stride;
    const auto span = bounds.maximum - bounds.minimum;
    const float groundSpan = std::min(span.x, span.z);
    if (count < 64 || !(groundSpan > 0 && span.y < groundSpan * 0.5F)) return {};

    // Validate before writing any additional vertices. Reordered triangles,
    // a broken seam, a reversed section or a folded-back strip fail closed.
    std::size_t cursor = 0;
    for (std::uint32_t start = 0; start < points.size(); start += stride) {
        const auto tip = start + stride - 1;
        const auto axis = points[tip] - points[start + 1];
        const float length2 = axis.lengthSquared();
        if (!(length2 > 0 && length2 < 0.16F * groundSpan * groundSpan && axis.y > 0)) return {};
        const auto base = points[start + 2] - points[start];
        float previous = -1;
        for (auto v = start; v < tip; v += 3) {
            const auto across = points[v + 2] - points[v];
            const auto seam = points[v + 1] - points[v];
            const float distance = dotVec3(points[v + 1] - points[start + 1], axis);
            if (!(distance > previous && distance < length2 && dotVec3(base, across) > 0 &&
                  across.lengthSquared() < length2 * 0.36F && dotVec3(across, seam) > 0 &&
                  dotVec3(across, seam) < across.lengthSquared())) return {};
            previous = distance;
            for (auto left : {v, v + 1}) {
                if (source.indices[cursor++] != left || source.indices[cursor++] != left + 1 ||
                    source.indices[cursor++] != (v + 3 == tip ? tip : left + 3)) return {};
                if (v + 3 != tip && (source.indices[cursor++] != left + 1 ||
                    source.indices[cursor++] != left + 4 || source.indices[cursor++] != left + 3)) return {};
            }
        }
    }

    RibbonLods result;
    result.indices.reserve(source.indices.size() + count * 21);
    result.indices = source.indices;
    const auto medium = static_cast<std::uint32_t>(result.indices.size());
    for (std::uint32_t start = 0; start < points.size(); start += stride) {
        const auto t = start + stride - 1;
        result.indices.insert(result.indices.end(), {start, start+2, t-6, start+2, t-4, t-6,
            t-6, t-4, t-3, t-4, t-1, t-3, t-3, t-1, t});
    }
    const auto far = static_cast<std::uint32_t>(result.indices.size());
    result.levels[0] = {medium, far - medium};

    // Retain every root and tip. Use one triangle only for a nearly straight
    // blade. Otherwise follow the bend with two. Widen the proxy to match the
    // original surface area, clamped to the original conservative cull box.
    vertices.reserve(points.size() + 2 * count);
    auto area2 = [](auto a, auto b, auto c) {
        return std::sqrt(crossVec3(b - a, c - a).lengthSquared());
    };
    cursor = 0;
    for (std::uint32_t start = 0; start < points.size(); start += stride) {
        const auto root = start + 1;
        const auto tip = start + stride - 1;
        const auto axis = points[tip] - points[root];
        float bend2 = 0, area = 0;
        for (auto v = root + 3; v < tip; v += 3)
            bend2 = std::max(bend2, crossVec3(points[v] - points[root], axis).lengthSquared());
        for (std::uint32_t i = 0; i < 4 * rows - 2; ++i, cursor += 3)
            area += area2(points[source.indices[cursor]], points[source.indices[cursor+1]], points[source.indices[cursor+2]]);

        const auto width2 = (points[tip-4] - points[tip-6]).lengthSquared();
        const bool straight = bend2 <= axis.lengthSquared() * std::min(groundSpan * groundSpan * 0.0001F, 2.25F * width2);
        const auto edge = straight ? start : tip - 6;
        const auto left = points[edge], right = points[edge + 2];
        const float proxy = area2(left, right, points[tip]) + (straight ? 0.0F : area2(left, right, points[root]));
        if (!(proxy > 0.0F)) {
            vertices.resize(points.size());
            return {};
        }
        const float scale = area / proxy;
        if (!(scale >= 0.5F && scale <= 3.5F)) {
            vertices.resize(points.size());
            return {};
        }
        const auto center = (left + right) * 0.5F;
        const auto index = static_cast<std::uint32_t>(vertices.size());
        for (auto side : {edge, edge + 2}) {
            auto vertex = vertices[side];
            const auto p = center + (points[side] - center) * scale;
            vertex.position[0] = std::clamp(p.x, bounds.minimum.x, bounds.maximum.x);
            vertex.position[1] = std::clamp(p.y, bounds.minimum.y, bounds.maximum.y);
            vertex.position[2] = std::clamp(p.z, bounds.minimum.z, bounds.maximum.z);
            vertices.push_back(vertex);
        }
        if (!straight) result.indices.insert(result.indices.end(), {root, index+1, index});
        result.indices.insert(result.indices.end(), {index, index+1, tip});
    }
    result.levels[1] = {far, static_cast<std::uint32_t>(result.indices.size()) - far};
    return result;
}

} // namespace novacore::render::detail
