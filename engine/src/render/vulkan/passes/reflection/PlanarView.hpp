#pragma once

#include "../../../visibility/CameraCulling.hpp"
#include "novacore/render/Renderer.hpp"

#include <algorithm>
#include <array>
#include <cmath>
#include <cstdint>

namespace novacore::render::detail::planar {

inline constexpr std::uint32_t maxDraws = 128;
inline constexpr std::uint32_t maxIndices = 245760;
inline constexpr float maxReceiverHalfHeight = 0.30F;

// One texel per 4 x 4 world pixels. A minimized viewport remains inactive.
[[nodiscard]] constexpr std::uint32_t dimension(std::uint32_t n) {
    return n / 4 + (n % 4 != 0 ? 1U : 0U);
}

// Right-multiply the actual, jittered camera matrix by a reflection. This
// preserves arbitrary roll and asymmetric projections, reversing winding.
[[nodiscard]] inline Mat4 reflectView(Mat4 clip, float height) {
    for (int row = 0; row < 4; ++row) {
        clip.at(row, 3) += 2.F * height * clip.at(row, 1);
        clip.at(row, 1) = -clip.at(row, 1);
    }
    return clip;
}

[[nodiscard]] inline bool water(const RenderMesh3D& mesh) {
    return mesh.surfaceRippleSeconds >= 0.F && std::isfinite(mesh.surfaceRippleSeconds);
}

[[nodiscard]] inline bool receiver(const RenderMesh3D& mesh) {
    // At full basin retention the weather shader can first pool above 0.70/1.22.
    return mesh.layer == RenderMeshLayer::World && !mesh.skyPanorama &&
        (water(mesh) || (mesh.surfaceProfile != RenderSurfaceProfile::ThinFoliage &&
         std::isfinite(mesh.surfaceWetness) && mesh.surfaceWetness > 0.57F));
}

[[nodiscard]] inline bool usable(const CameraBounds& b) {
    return b.valid && finiteVec3(b.center) && finiteVec3(b.extent) &&
        b.extent.x >= 0 && b.extent.y >= 0 && b.extent.z >= 0;
}

// The capture vertex shader bends the same blades as the world pass.
// Expand only their world-space candidate bounds, never the water receiver.
[[nodiscard]] inline CameraBounds grassCaptureBounds(CameraBounds box, math::Vec3 eye,
                                                     bool grass, const RenderGrassMotion& motion) {
    if (!grass || !box.valid || (!motion.count && motion.wind.x == 0.F && motion.wind.y == 0.F))
        return box;
    const auto offset = box.center - eye;
    const math::Vec3 nearest{std::max(0.F, std::abs(offset.x) - box.extent.x),
                             std::max(0.F, std::abs(offset.y) - box.extent.y),
                             std::max(0.F, std::abs(offset.z) - box.extent.z)};
    if (nearest.lengthSquared() < 32.F * 32.F)
        box.extent = box.extent + math::Vec3{.23F, .23F, .23F};
    return box;
}

struct Receiver final {
    float height{};
    float score{};
    bool lake{};
    CameraBounds surface{};

    void consider(const RenderMesh3D& mesh, const CameraBounds& bounds, const CameraFrustum& frustum,
                  math::Vec3 eye) {
        if (!receiver(mesh) || !usable(bounds) || !frustum.valid || !finiteVec3(eye)) return;
        const bool isWater = water(mesh);
        const auto e = bounds.extent;
        const float h = bounds.center.y + e.y;
        if (!(eye.y > h + 0.025F) || e.y > (isWater ? 0.10F : maxReceiverHalfHeight) ||
            std::min(e.x, e.z) < 0.15F || frustum.classify(bounds) == FrustumRelation::Outside) return;
        const auto delta = bounds.center - eye;
        const float coverage = e.x * e.z / std::max(0.25F, delta.lengthSquared());
        if (!std::isfinite(coverage) || coverage < 0.00005F || (lake && !isWater)) return;
        if ((isWater && !lake) || coverage > score) {
            height = h;
            score = coverage;
            lake = isWater;
            surface = bounds;
        }
    }

    // Intersect the rays from the virtual eye to an above-water box with
    // the finite receiver. Near grass between eye and shore should not
    // displace the bridge or opposite bank from the capture budget.
    [[nodiscard]] bool overlaps(const CameraBounds& box, math::Vec3 eye) const {
        if (!lake) return true; // Many rain patches may share the same plane.
        const float altitude = eye.y - height;
        const float top = box.center.y + box.extent.y - height;
        const float bottom = std::max(0.F, box.center.y - box.extent.y - height);
        const float nearT = altitude / (altitude + top);
        const float farT = altitude / (altitude + bottom);
        const auto axis = [&](float offset, float radius, float center, float extent) {
            const float lo = offset - radius;
            const float hi = offset + radius;
            // Pad the footprint for normal-map displacement and ripples.
            const float padded = extent + 0.6F + 0.04F * std::abs(center);
            return std::min(lo * nearT, lo * farT) <= center + padded &&
                   std::max(hi * nearT, hi * farT) >= center - padded;
        };
        return axis(box.center.x - eye.x, box.extent.x, surface.center.x - eye.x, surface.extent.x) &&
               axis(box.center.z - eye.z, box.extent.z, surface.center.z - eye.z, surface.extent.z);
    }

    [[nodiscard]] float relevance(const CameraBounds& box, math::Vec3 eye) const {
        if (!lake) return 1.F;
        // A tree can touch the mirror cone with a single branch. Prefer
        // silhouettes whose centres land on the finite water surface.
        const float altitude = eye.y - height;
        const float t = altitude / (altitude + std::max(0.F, box.center.y - height));
        const auto offset = (eye - surface.center) + (box.center - eye) * t;
        const float dx = std::max(0.F, std::abs(offset.x) - surface.extent.x);
        const float dz = std::max(0.F, std::abs(offset.z) - surface.extent.z);
        return 1.F / (1.F + 4.F * (dx * dx + dz * dz));
    }
};

// Keep the largest apparent contributors with stable ties. No scene-size
// allocations or full-map sort. A second limit caps submitted geometry.
struct Candidate final {
    const RenderMesh3D* mesh{};
    float score{};
    std::size_t order{};
    [[nodiscard]] bool operator<(const Candidate& other) const {
        return score > other.score || (score == other.score && order < other.order);
    }
};

struct Candidates final {
    std::array<Candidate, maxDraws> items{};
    std::size_t count{};
    std::size_t serial{};

    void consider(const RenderMesh3D& mesh, const CameraBounds& bounds, const CameraFrustum& frustum,
                  math::Vec3 eye, const Receiver& receiver, std::size_t indexCount = 0,
                  const RenderWorldLighting* lighting = nullptr) {
        if (mesh.layer != RenderMeshLayer::World || mesh.skyPanorama || water(mesh) || mesh.color[3] < 1 ||
            !usable(bounds) || bounds.center.y + bounds.extent.y <= receiver.height + 0.005F ||
            frustum.classify(bounds) == FrustumRelation::Outside || !receiver.overlaps(bounds, eye)) return;
        const float relevance = receiver.relevance(bounds, eye);
        eye.y = 2.F * receiver.height - eye.y;
        const float coverage = bounds.extent.lengthSquared() /
                               std::max(0.25F, (bounds.center - eye).lengthSquared());
        if (!std::isfinite(coverage) || coverage < 0.0001F) return;
        // Give inexpensive geometry a chance to fill holes between very
        // dense meshes. The hard submission cap uses the actual LOD below.
        float score = coverage * relevance / (1.F + static_cast<float>(indexCount) / 16384.F);
        // A small luminous shade is much more visible than its projected
        // area suggests. Keep its actual geometry in the depth-tested pass
        // ahead of distant scenery, within the same draw and index limits.
        if (lighting && receiver.lake && bounds.extent.y > std::max(bounds.extent.x, bounds.extent.z)) {
            const auto lightCount = std::min<std::size_t>(lighting->pointLightCount, lighting->pointLights.size());
            for (std::size_t i = 0; i < lightCount; ++i) {
                const auto& light = lighting->pointLights[i];
                if (!light.downlight || !(light.emitterHalfHeight > 0) || !(light.intensity > 0)) continue;
                const auto offset = light.position - bounds.center;
                if (std::abs(offset.x) <= bounds.extent.x && std::abs(offset.y) <= bounds.extent.y &&
                    std::abs(offset.z) <= bounds.extent.z)
                    score = std::max(score, relevance * std::min(.15F, .02F * light.intensity));
            }
        }
        Candidate entry{&mesh, score, serial++};
        if (count == items.size()) {
            if (!(entry < items.front())) return;
            std::pop_heap(items.begin(), items.end());
            --count;
        }
        items[count++] = entry;
        std::push_heap(items.begin(), items.begin() + count);
    }

    void prioritize() {
        std::sort_heap(items.begin(), items.begin() + count);
    }
};

} // namespace novacore::render::detail::planar
