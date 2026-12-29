#pragma once

#include "novacore/render/LocalIrradiance.hpp"

#include <algorithm>
#include <limits>
#include <numbers>
#include <stop_token>

namespace novacore::render {
namespace irradiance_bake {

// Work on eight elevation samples together. A line through a yawed footprint
// gives both ray directions and is independent of elevation or ray slope.
inline constexpr unsigned levels = 8;
inline constexpr float verticalStep = 1.5F;
inline constexpr float skyRadius = 12.F;
inline constexpr float infinity = std::numeric_limits<float>::infinity();

struct Box {
    IrradianceBox data;
    float c, s, halfX, halfZ;
};

inline bool usable(const IrradianceBox& b) {
    const auto bounded = [](math::Vec3 p) {
        return std::abs(p.x) <= 1.e6F && std::abs(p.y) <= 1.e6F && std::abs(p.z) <= 1.e6F;
    };
    return bounded(b.center) && bounded(b.halfExtents) && std::isfinite(b.yawDegrees) &&
        b.halfExtents.x > 0 && b.halfExtents.y > 0 && b.halfExtents.z > 0;
}

inline void layout(std::span<const Box> boxes, LocalIrradianceField& out) {
    float left = infinity, right = -infinity, front = infinity, back = -infinity;
    float floor = infinity;
    for (const auto& b : boxes) {
        const auto p = b.data.center;
        left = std::min(left, p.x - b.halfX);
        right = std::max(right, p.x + b.halfX);
        front = std::min(front, p.z - b.halfZ);
        back = std::max(back, p.z + b.halfZ);
        // Start just above the lowest walkable surface. If only walls are
        // supplied, their bases must still lie inside the grid's height band.
        const float h = b.data.halfExtents.y;
        floor = std::min(floor, p.y + (h > 0.6F && h > std::min(b.halfX, b.halfZ) ? -h : h));
    }

    // Anchor to the world lattice with a one-cell margin, independent of
    // object order, camera, or changes to geometry inside the existing bounds.
    float step = 0.75F;
    for (;;) {
        const float x = std::floor(left / step) - 1.F;
        const float z = std::floor(front / step) - 1.F;
        const auto nx = static_cast<unsigned>(std::ceil(right / step) - x) + 2U;
        const auto nz = static_cast<unsigned>(std::ceil(back / step) - z) + 2U;
        if (nx <= kLocalIrradianceMaxProbes / levels / nz) {
            out.origin = {x * step, floor + 0.375F, z * step, 0.F};
            out.spacing = {step, verticalStep, step, 0.F};
            out.dimensions = {nx, levels, nz, 0};
            out.probes.resize(nx * levels * nz);
            return;
        }
        // Use centimetre-scale increments near the player. Also converge
        // quickly on large or unusually elongated scenes.
        step += std::max(0.0625F, step / 32.F);
    }
}

struct Hit {
    float distance = infinity;
    math::Vec3 color{};

    void consider(float d, const Box& b) {
        if (d < distance) {
            distance = d;
            color = b.data.albedo;
        } else if (d == distance) {
            // Coplanar overlaps have no unique front face. Keep the lower
            // reflectance, independent of authoring or streaming order.
            color.x = std::min(color.x, b.data.albedo.x);
            color.y = std::min(color.y, b.data.albedo.y);
            color.z = std::min(color.z, b.data.albedo.z);
        }
    }
    [[nodiscard]] math::Vec3 bounce() const {
        // Finite patches occupy less solid angle as the receiver recedes.
        const float falloff = std::max(0.F, 1.F - distance / skyRadius);
        return color * (falloff * falloff);
    }
};

struct Probe {
    bool solid = false;
    Hit above, below;
    std::array<Hit, 4> horizon{};
    std::array<Hit, 4> lower{};
    std::array<bool, 8> rising{};
    std::array<bool, 4> shallow{};
    std::array<bool, 4> steep{};
};

inline bool intersectSlab(float position, float direction, float extent, float& nearT, float& farT) {
    if (std::abs(direction) < 1.e-6F) return std::abs(position) <= extent;
    const float a = (-extent - position) / direction;
    const float b = ( extent - position) / direction;
    nearT = std::max(nearT, std::min(a, b));
    farT = std::min(farT, std::max(a, b));
    return nearT <= farT;
}

using Column = std::array<Probe, levels>;

inline void trace(Column& column, const Box& b, float x, float y, float z, float radius) {
    const auto h = b.data.halfExtents;
    const float dx = x - b.data.center.x, dz = z - b.data.center.z;
    const float u = dx * b.c - dz * b.s;
    const float v = dx * b.s + dz * b.c;
    const float bottom = b.data.center.y - h.y - y, top = b.data.center.y + h.y - y;
    if (std::abs(u) <= h.x && std::abs(v) <= h.z) {
        for (unsigned i = 0; i < levels; ++i) {
            const float height = verticalStep * static_cast<float>(i);
            if (bottom > height) column[i].above.consider(bottom - height, b);
            else if (top < height) column[i].below.consider(height - top, b);
            else column[i].solid = true;
        }
    }

    constexpr float diagonal = 0.70710678F;
    // Paired order: X, Z, X+Z, X-Z. All lengths are in horizontal metres.
    constexpr float vx[] = {1, 0, diagonal, diagonal};
    constexpr float vz[] = {0, 1, diagonal, -diagonal};
    for (unsigned axis = 0; axis < 4; ++axis) {
        float a = -radius, end = radius;
        if (!intersectSlab(u, vx[axis] * b.c - vz[axis] * b.s, h.x, a, end) ||
            !intersectSlab(v, vx[axis] * b.s + vz[axis] * b.c, h.z, a, end)) continue;
        for (unsigned sign = 0; sign < 2; ++sign) {
            const unsigned ray = axis * 2 + sign;
            const float nearT = std::max(0.F, sign ? -end : a);
            const float farT = sign ? -a : end;
            if (farT < nearT) continue;
            const float reach = std::min(farT, skyRadius);
            for (unsigned i = 0; i < levels; ++i) {
                auto& p = column[i];
                const float height = verticalStep * static_cast<float>(i);
                const float lo = bottom - height, hi = top - height;
                if (nearT <= reach && lo <= 0.75F * reach && hi >= 0.75F * nearT)
                    p.rising[ray] = true;
                if (ray >= 4) continue;
                if (lo <= 0 && hi >= 0) p.horizon[ray].consider(nearT, b);
                if (nearT > reach) continue;
                if (lo <= 0.34F * reach && hi >= 0.34F * nearT) p.shallow[ray] = true;
                if (lo <= 2.F * reach && hi >= 2.F * nearT) p.steep[ray] = true;
                if (lo <= -nearT && hi >= -reach)
                    p.lower[ray].consider(std::max(nearT, -hi), b);
            }
        }
    }
}

inline std::uint32_t pack(float x, float y, float z, float w) {
    const auto byte = [](float f) {
        return static_cast<std::uint32_t>(std::clamp(f, 0.F, 1.F) * 255.F + 0.5F);
    };
    return byte(x) | (byte(y) << 8U) | (byte(z) << 16U) | (byte(w) << 24U);
}

inline std::array<std::uint32_t, 4> encode(const Probe& p, float step) {
    if (p.solid) return {};
    const auto open = [](const Hit& h) { return h.distance > skyRadius ? 1.F : 0.F; };
    const auto visible = [](bool blocked) { return blocked ? 0.F : 1.F; };
    // A compact cosine-weighted quadrature. Each side lobe shares its two
    // neighbouring diagonal samples to soften boundaries at oblique walls.
    constexpr unsigned neighbors[4][2] = {{4, 6}, {5, 7}, {4, 7}, {5, 6}};
    float side[4]{};
    float up = 0.25F * visible(std::isfinite(p.above.distance));
    float down = 0.5F * open(p.below);
    auto bounce = p.below.bounce() * 0.18F;
    for (unsigned i = 0; i < 4; ++i) {
        const float diagonals = visible(p.rising[neighbors[i][0]]) + visible(p.rising[neighbors[i][1]]);
        side[i] = 0.30F * open(p.horizon[i]) + 0.30F * visible(p.rising[i]) +
                  0.125F * diagonals + 0.15F * visible(p.steep[i]);
        up += 0.10F * visible(p.steep[i]) + 0.04375F * (visible(p.rising[i]) + visible(p.rising[i + 4]));
        down += 0.125F * open(p.lower[i]);
        // Only first intersections contribute. Use local sky access as the
        // incident energy approximation so a sealed room emits no bounce.
        bounce = bounce + p.horizon[i].bounce() * 0.13F + p.lower[i].bounce() * 0.075F;
    }
    // The lowest 20 degrees carry about 12% of the cosine integral. Rays
    // under the eaves matter at head height even when the zenith is closed.
    up *= 0.88F;
    for (bool blocked : p.shallow) up += 0.03F * visible(blocked);
    bounce = bounce * (0.65F * up + 0.0875F * (side[0] + side[1] + side[2] + side[3]));
    const auto clearance = [step](const Hit& h) { return h.distance / (3.F * step); };
    return {pack(side[0], side[1], side[2], side[3]),
            pack(up, down, p.above.distance / (3.F * verticalStep), p.below.distance / (3.F * verticalStep)),
            pack(clearance(p.horizon[0]), clearance(p.horizon[1]),
                 clearance(p.horizon[2]), clearance(p.horizon[3])),
            pack(bounce.x, bounce.y, bounce.z, 1.F)};
}

} // namespace irradiance_bake

// CPU-only. Build once from static opaque architecture on world publication.
[[nodiscard]] inline std::shared_ptr<const LocalIrradianceField>
bakeLocalIrradiance(std::span<const IrradianceBox> input, std::stop_token cancel = {}) {
    using namespace irradiance_bake;
    if (cancel.stop_requested()) return {};
    std::vector<Box> boxes;
    boxes.reserve(input.size());
    for (auto b : input) {
        if (!usable(b)) continue;
        const auto reflectance = [](float f) { return std::isfinite(f) ? std::clamp(f, 0.F, 1.F) : 0.F; };
        b.albedo = {reflectance(b.albedo.x), reflectance(b.albedo.y), reflectance(b.albedo.z)};
        const float yaw = b.yawDegrees * (std::numbers::pi_v<float> / 180.F);
        const float c = std::cos(yaw), s = std::sin(yaw);
        boxes.push_back({b, c, s, std::abs(c) * b.halfExtents.x + std::abs(s) * b.halfExtents.z,
                                  std::abs(s) * b.halfExtents.x + std::abs(c) * b.halfExtents.z});
    }
    if (boxes.empty()) return {};
    auto field = std::make_shared<LocalIrradianceField>();
    layout(boxes, *field);
    const auto nx = field->dimensions[0], nz = field->dimensions[2];
    const float step = field->spacing[0], radius = std::max(skyRadius, 3.F * step);
    // Rasterize expanded footprints into one row of columns at a time.
    // Scratch scales with row width and box count, not probes * rays.
    std::vector<Column> row(nx);
    for (unsigned z = 0; z < nz; ++z) {
        if (cancel.stop_requested()) return {};
        const float wz = field->origin[2] + static_cast<float>(z) * step;
        std::fill(row.begin(), row.end(), Column{});
        for (const auto& b : boxes) {
            if (std::abs(wz - b.data.center.z) > radius + b.halfZ) continue;
            const float cx = b.data.center.x - field->origin[0], reach = b.halfX + radius;
            const auto first = static_cast<unsigned>(std::max(0.F, std::ceil((cx - reach) / step)));
            const auto last = std::min(nx - 1, static_cast<unsigned>(std::floor((cx + reach) / step)));
            for (unsigned x = first; x <= last; ++x)
                trace(row[x], b, field->origin[0] + static_cast<float>(x) * step, field->origin[1], wz, radius);
        }
        for (unsigned y = 0; y < levels; ++y)
            for (unsigned x = 0; x < nx; ++x)
                field->probes[x + nx * (y + levels * z)] = encode(row[x][y], step);
    }
    return field;
}

} // namespace novacore::render
