#pragma once

#include "novacore/animation/AnimationTypes.hpp"
#include "novacore/assets/GltfDocument.hpp"

#include <algorithm>
#include <array>
#include <cmath>
#include <cstdint>
#include <optional>
#include <span>
#include <vector>

namespace novacore::render::detail {

constexpr std::uint32_t kSkinningWorkgroupSize = 64;
constexpr std::size_t kSkinningVertexFloats = 10;

struct alignas(16) GpuBindSkinVertex final {
    std::array<float, 4> position{};
    std::array<float, 4> normal{}; // W indicates a source normal exists.
    std::array<float, 4> texcoords{}; // UV0.xy, UV1.zw.
    std::array<std::uint32_t, 4> joints{};
    std::array<float, 4> weights{};
};

static_assert(sizeof(GpuBindSkinVertex) == 80);
static_assert(sizeof(animation::Mat4) == 64);

[[nodiscard]] inline bool hasGpuSkinningInputs(const assets::GltfPrimitiveData& source) {
    return !source.positions.empty() && source.positions.size() == source.joints.size() &&
        source.positions.size() == source.weights.size();
}

[[nodiscard]] inline std::optional<std::size_t> packGpuSkinningVertices(
    const assets::GltfPrimitiveData& source, std::vector<GpuBindSkinVertex>& out) {
    if (!hasGpuSkinningInputs(source)) return std::nullopt;
    out.resize(source.positions.size());
    std::size_t requiredJointCount = 0;
    for (std::size_t vertex = 0; vertex < out.size(); ++vertex) {
        const auto position = source.positions[vertex];
        const bool hasNormal = vertex < source.normals.size();
        const auto normal = hasNormal ? source.normals[vertex] : math::Vec3{0, 1, 0};
        const auto uv0 = vertex < source.texcoords.size() ? source.texcoords[vertex] : math::Vec2{position.x, position.z};
        const auto uv1 = vertex < source.texcoords1.size() ? source.texcoords1[vertex] : math::Vec2{};
        auto& packed = out[vertex];
        packed = {{position.x, position.y, position.z, 1.0F}, {normal.x, normal.y, normal.z, hasNormal ? 1.0F : 0.0F},
                  {uv0.x, uv0.y, uv1.x, uv1.y}, {}, {}};
        for (std::size_t influence = 0; influence < packed.weights.size(); ++influence) {
            const auto weight = source.weights[vertex][influence];
            if (!std::isfinite(weight) || !(weight > 0.0F)) continue;
            const auto joint = source.joints[vertex][influence];
            packed.joints[influence] = joint;
            packed.weights[influence] = weight;
            requiredJointCount = std::max(requiredJointCount, static_cast<std::size_t>(joint) + 1U);
        }
    }
    return requiredJointCount;
}

[[nodiscard]] inline bool validGpuSkinningPalette(std::span<const animation::Mat4> palette) {
    return !palette.empty() && std::ranges::all_of(palette, [](const animation::Mat4& joint) {
        return std::ranges::all_of(joint.values, [](float value) { return std::isfinite(value); });
    });
}

} // namespace novacore::render::detail
