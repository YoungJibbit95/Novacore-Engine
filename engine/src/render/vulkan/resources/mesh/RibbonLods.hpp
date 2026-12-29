#pragma once

#include "../../VulkanShaderInterfaces.hpp"
#include "RibbonRanges.hpp"

#include <algorithm>
#include <array>
#include <cmath>
#include <cstdint>
#include <memory>
#include <numeric>
#include <vector>

namespace novacore::render::detail {

struct RibbonLods final {
    std::unique_ptr<RibbonRanges> ranges;
    std::vector<std::uint32_t> indices;
};

namespace ribbon {

inline constexpr float heightTag = -8192.0F;

// Folded blades have three vertices per cross section and a tip fan.
// Flat blades have two and must also have compatible authored index tiers.
// Keep arbitrary authored geometry, cutouts, skinning and secondary UVs intact.
[[nodiscard]] inline unsigned bladeStride(const assets::GltfPrimitiveData& source, const MeshBounds& bounds) {
    const auto& points = source.positions;
    const auto span = bounds.maximum - bounds.minimum;
    const float ground = std::min(span.x, span.z);
    if (!(ground > 0 && span.y > 0 && span.y < ground * 0.5F)) return 0;
    const bool flat = bool(source.indexLods);
    unsigned stride = flat ? 7 : 10;
    if (!flat && (points.size() % stride || points.size() / stride * 30 != source.indices.size())) stride = 13;
    const auto count = points.size() / stride;
    const unsigned perBlade = flat ? 15 : (stride == 10 ? 30 : 42);
    // Up to four proxy sides, one centre and one extra tip per blade.
    if (count < 64 || count * stride != points.size() || count * perBlade != source.indices.size() ||
        count * (stride + 6) > 65536) return 0;
    if (flat) {
        if (source.texcoords.size() != points.size()) return 0;
        auto previous = source.indices.size();
        for (const auto& level : *source.indexLods) {
            if (level.empty() || level.size() % 3 || level.size() >= previous) return 0;
            previous = level.size();
            for (std::size_t i = 0; i < level.size(); i += 3) {
                if (level[i] >= points.size() || level[i] / 7 != level[i+1] / 7 ||
                    level[i] / 7 != level[i+2] / 7) return 0;
            }
        }
    }

    std::size_t cursor = 0;
    for (unsigned start = 0; start < points.size(); start += stride) {
        const auto tip = start + stride - 1;
        if (flat) {
            constexpr unsigned strip[]{0,1,2,2,1,3,2,3,4,4,3,5,4,5,6};
            for (auto v : strip)
                if (source.indices[cursor++] != start + v) return 0;
            // Flat strips may curl back down. Require a common root plane,
            // three nondegenerate sections and longitudinal texture mapping.
            const float root = source.texcoords[start].y;
            const float delta = source.texcoords[tip].y - root;
            if (!(finiteVec3(points[tip]) && points[tip].y > points[start].y && std::abs(delta) > 0)) return 0;
            float last = -1;
            for (auto v = start; v < tip; v += 2) {
                const auto width = (points[v+1] - points[v]).lengthSquared();
                const float t = (source.texcoords[v].y - root) / delta;
                if (!(width > 0 && width < ground * ground * 0.01F && t > last && t < 1 &&
                    source.texcoords[v].y == source.texcoords[v+1].y &&
                    (v != start || (points[v].y == bounds.minimum.y && points[v+1].y == bounds.minimum.y)))) return 0;
                last = t;
            }
            continue;
        }
        const auto axis = points[tip] - points[start + 1];
        const float length2 = axis.lengthSquared();
        if (!(length2 > 0 && length2 < 0.16F * ground * ground && axis.y > 0)) return 0;
        const auto base = points[start + 2] - points[start];
        float previous = -1;
        for (auto v = start; v < tip; v += 3) {
            const auto across = points[v + 2] - points[v];
            const auto seam = points[v + 1] - points[v];
            const float distance = dotVec3(points[v + 1] - points[start + 1], axis);
            if (!(distance > previous && distance < length2 && dotVec3(base, across) > 0 &&
                  across.lengthSquared() < length2 * 0.36F && dotVec3(across, seam) > 0 &&
                  dotVec3(across, seam) < across.lengthSquared())) return 0;
            previous = distance;
            for (auto left : {v, v + 1}) {
                if (source.indices[cursor++] != left || source.indices[cursor++] != left + 1 ||
                    source.indices[cursor++] != (v + 3 == tip ? tip : left + 3)) return 0;
                if (v + 3 != tip && (source.indices[cursor++] != left + 1 ||
                    source.indices[cursor++] != left + 4 || source.indices[cursor++] != left + 3)) return 0;
            }
        }
    }
    return stride;
}

inline void mark(VulkanMeshVertex& vertex, float t) {
    // Shared with the world material vertex stage. No TEXCOORD_1
    // stream is present on accepted primitives.
    vertex.texcoord1[0] = heightTag;
    vertex.texcoord1[1] = t;
}

inline float area2(math::Vec3 a, math::Vec3 b, math::Vec3 c) {
    return math::length(crossVec3(b - a, c - a));
}

} // namespace ribbon

[[nodiscard]] inline RibbonLods buildRibbonLods(const assets::GltfPrimitiveData& source,
    const assets::GltfMaterialData* material, const MeshBounds& bounds, std::vector<VulkanMeshVertex>& vertices) {
    const auto& points = source.positions;
    if (!material || !material->doubleSided || material->alphaMode != "OPAQUE" ||
        !(material->baseColorFactor[3] >= 1.0F) || source.skinIndex >= 0 ||
        !source.joints.empty() || !source.weights.empty() || !source.texcoords1.empty() ||
        material->baseColorTexCoord || material->metallicRoughnessTexCoord || material->occlusionTexCoord ||
        material->normalTexCoord || material->emissiveTexCoord ||
        !bounds.valid || points.size() != vertices.size() || points.size() > 54000) return {};
    const auto stride = ribbon::bladeStride(source, bounds);
    if (!stride) return {};
    const bool flat = stride == 7;
    const unsigned step = flat ? 2 : 3;
    const unsigned count = static_cast<unsigned>(points.size()) / stride;
    const unsigned perBlade = static_cast<unsigned>(source.indices.size()) / count;

    // Distribute each transition over the whole bed. A coprime stride is
    // bijective even for non-power-of-two clump counts.
    unsigned hop = static_cast<unsigned>(count * 0.618034F);
    while (std::gcd(hop, count) != 1) ++hop;
    RibbonLods result;
    result.ranges = std::make_unique<RibbonRanges>();
    auto& cuts = result.ranges->cuts;
    vertices.reserve(points.size() + count * 6);
    auto& output = result.indices;
    output.reserve(source.indices.size() + count * 27);
    output = source.indices;
    std::vector<std::uint32_t> middle, far;
    middle.reserve(count * 8);
    far.reserve(count * 3);
    auto append = [&](unsigned from, math::Vec3 p) {
        auto vertex = vertices[from];
        vertex.position[0] = std::clamp(p.x, bounds.minimum.x, bounds.maximum.x);
        vertex.position[1] = std::clamp(p.y, bounds.minimum.y, bounds.maximum.y);
        vertex.position[2] = std::clamp(p.z, bounds.minimum.z, bounds.maximum.z);
        vertices.push_back(vertex);
        return static_cast<unsigned>(vertices.size() - 1);
    };
    unsigned blade = 0;
    for (unsigned group = 0; group <= RibbonRanges::steps; ++group) {
        cuts[0][group] = static_cast<unsigned>(output.size());
        cuts[1][group] = static_cast<unsigned>(middle.size());
        cuts[2][group] = static_cast<unsigned>(far.size());
        if (group == RibbonRanges::steps) break;
        const auto end = count * (group + 1) / RibbonRanges::steps;
        for (; blade < end; ++blade) {
            const auto id = (blade * hop) % count;
            const auto start = id * stride;
            const auto right = start + step - 1;
            const auto tip = start + stride - 1;
            const auto shoulder = tip - 2 * step;
            const auto center = (points[start] + points[right]) * 0.5F;
            const auto axis = points[tip] - center;
            const auto side = (points[right] - points[start]) * 0.5F;
            const auto rootV = source.texcoords.size() == points.size() ? source.texcoords[start].y : 0.0F;
            const auto spanV = source.texcoords.size() == points.size() ? source.texcoords[tip].y - rootV : 0.0F;
            for (auto v = start; v < tip; v += step) {
                const float u = spanV != 0 ? (source.texcoords[v].y - rootV) / spanV : -1;
                const float t = u >= 0 && u < 1 ? u : float(v - start) / float(stride - 1);
                for (auto j = v; j < v + step; ++j) ribbon::mark(vertices[j], t);
            }
            ribbon::mark(vertices[tip], 1);
            // Preserve both upper sections on folded blades. Flat blades
            // keep their upper bend and reuse a widened base on single shoots.
            if (!flat) output.insert(output.end(), {start, right, shoulder, right, shoulder+2, shoulder,
                shoulder, shoulder+2, tip-3, shoulder+2, tip-1, tip-3, tip-3, tip-1, tip});

            float area = 0;
            for (auto i = id * perBlade; i < (id + 1) * perBlade; i += 3)
                area += ribbon::area2(points[source.indices[i]], points[source.indices[i+1]], points[source.indices[i+2]]);
            // At distance restore surface area lost to the narrow crown and
            // the extra shoots. Clamp all generated positions to source bounds.
            const auto baseArea = ribbon::area2(points[start], points[right], points[tip]);
            const float width = baseArea > 0 ? std::clamp(1.10F * area / baseArea, 1.0F, 4.0F) : 1.0F;
            const auto a = append(start, center - side * width);
            const auto b = append(right, center + side * width);
            far.insert(far.end(), {a,b,tip});
            const bool extraShoot = id % 2 == 0;
            if (flat) {
                const auto l = extraShoot ? start : a;
                const auto r = extraShoot ? right : b;
                output.insert(output.end(), {l,r,tip-2, r,tip-1,tip-2, tip-2,tip-1,tip});
            }

            const auto outer = shoulder + step - 1;
            const auto mid = (points[shoulder] + points[outer]) * 0.5F;
            const auto half = (points[outer] - points[shoulder]) * 0.5F;
            const float bend2 = crossVec3(mid - center, axis).lengthSquared();
            const float proxy = ribbon::area2(points[shoulder], points[outer], points[tip]) +
                                ribbon::area2(points[shoulder], points[outer], center);
            if (bend2 > axis.lengthSquared() * half.lengthSquared() && proxy > 0) {
                const auto root = flat ? append(start, center) : start + 1;
                if (flat) vertices[root].texcoord[0] = (vertices[start].texcoord[0] + vertices[right].texcoord[0]) * 0.5F;
                const auto spread = half * std::clamp(area / proxy, 0.65F, 3.5F);
                const auto left = append(shoulder, mid - spread);
                const auto r = append(outer, mid + spread);
                middle.insert(middle.end(), {root,r,left,left,r,tip});
            } else {
                middle.insert(middle.end(), {a,b,tip});
            }

            // A shorter, divergent shoot shares the planted edge. Alternate
            // handedness so a regular bed does not lean in one direction.
            if (extraShoot) {
                const float turn = id % 4 ? -1.0F : 1.0F;
                const float reach = axis.y * (0.18F + 0.02F * float(id % 7)) / math::length(side);
                const auto newTip = append(tip, center + axis * 0.81F + math::Vec3{side.z,0,-side.x} * (turn * reach));
                output.insert(output.end(), {start,right,newTip});
                middle.insert(middle.end(), {start,right,newTip});
            }
        }
    }
    for (auto& i : cuts[1]) i += static_cast<unsigned>(output.size());
    output.insert(output.end(), middle.begin(), middle.end());
    for (auto& i : cuts[2]) i += static_cast<unsigned>(output.size());
    output.insert(output.end(), far.begin(), far.end());
    return result;
}

} // namespace novacore::render::detail
