#include "novacore/world/RadialTerrain.hpp"

#include <algorithm>
#include <cmath>
#include <utility>

namespace novacore::world {
namespace {

bool validMeters(float value) {
    return value >= 0.001F && value <= 100000.F;
}

struct HeightSlope {
    double height;
    double radialDerivative;
};

// Cubic Hermite segment with horizontal tangents at each end. The derivative
// is per unit of normalized radius, converted to meters when shading the mesh.
HeightSlope segment(double radius, double start, double end, double y0, double y1) {
    const double t = (radius - start) / (end - start);
    const double delta = y1 - y0;
    return {y0 + delta * t * t * (3 - 2 * t), delta * 6 * t * (1 - t) / (end - start)};
}

HeightSlope profile(const RadialTerrainSpec& spec, double radius) {
    if (radius >= 1.0) return {0, 0};
    if (spec.shape == RadialTerrainShape::Hill) {
        return segment(radius, 0, 1, spec.heightOrDepthMeters, 0);
    }
    constexpr double rimRadius = 0.75;
    if (radius <= rimRadius) {
        return segment(radius, 0, rimRadius, -spec.heightOrDepthMeters, spec.rimHeightMeters);
    }
    return segment(radius, rimRadius, 1, spec.rimHeightMeters, 0);
}

} // namespace

std::optional<RadialTerrainSurface> RadialTerrainSurface::build(const RadialTerrainSpec& spec) {
    if ((spec.shape != RadialTerrainShape::Hill && spec.shape != RadialTerrainShape::Crater) ||
        spec.cellsPerSide < 16 || spec.cellsPerSide > 256 || spec.cellsPerSide % 2 != 0 ||
        !validMeters(spec.radiusMeters) || !validMeters(spec.heightOrDepthMeters) ||
        !validMeters(spec.metersPerUvTile) || !(spec.rimHeightMeters >= 0 && spec.rimHeightMeters <= 100000) ||
        (spec.shape == RadialTerrainShape::Hill && spec.rimHeightMeters != 0)) {
        return std::nullopt;
    }

    RadialTerrainSurface patch(spec);
    auto& p = patch.primitive_;
    const auto cells = spec.cellsPerSide;
    const auto stride = cells + 1;
    p.positions.reserve(stride * stride);
    p.normals.reserve(stride * stride);
    p.texcoords.reserve(stride * stride);
    p.indices.reserve(cells * cells * 6);

    for (std::uint32_t row = 0; row <= cells; ++row) {
        const double nz = (2.0 * row - cells) / cells;
        for (std::uint32_t column = 0; column <= cells; ++column) {
            const double nx = (2.0 * column - cells) / cells;
            const double r = std::hypot(nx, nz);
            const auto [height, derivative] = profile(spec, r);
            const double slope = derivative / spec.radiusMeters;
            const double up = 1.0 / std::hypot(1.0, slope);
            const double radial = r == 0 ? 0 : -slope * up / r;
            const float x = static_cast<float>(nx * spec.radiusMeters);
            const float z = static_cast<float>(nz * spec.radiusMeters);
            p.positions.push_back({x, static_cast<float>(height), z});
            p.normals.push_back({static_cast<float>(nx * radial), static_cast<float>(up),
                                 static_cast<float>(nz * radial)});
            p.texcoords.push_back({(x + spec.radiusMeters) / spec.metersPerUvTile,
                                   (z + spec.radiusMeters) / spec.metersPerUvTile});

            if (column < cells && row < cells) {
                const auto a = row * stride + column;
                const auto b = a + 1;
                const auto c = a + stride;
                const auto d = c + 1;
                p.indices.insert(p.indices.end(), {a, c, b, b, c, d});
            }
        }
    }
    return patch;
}

std::optional<float> RadialTerrainSurface::heightAt(float x, float z) const {
    const auto& vertices = primitive_.positions;
    if (vertices.empty() || !(std::abs(x) <= spec_.radiusMeters && std::abs(z) <= spec_.radiusMeters)) {
        return std::nullopt;
    }
    const auto stride = spec_.cellsPerSide + 1;
    // Both axes use the same coordinates. Search actual float vertices to select
    // the correct triangle even when the grid spacing is not exactly representable.
    const auto interval = [&](float coordinate) {
        const auto first = vertices.begin();
        const auto end = first + stride;
        auto upper = std::upper_bound(first, end, coordinate,
                                      [](float value, math::Vec3 p) { return value < p.x; });
        if (upper == end) --upper;
        const auto lower = upper - 1;
        const double t = (static_cast<double>(coordinate) - lower->x) /
                         (static_cast<double>(upper->x) - lower->x);
        return std::pair{static_cast<std::size_t>(lower - first), t};
    };
    const auto [ix, u] = interval(x);
    const auto [iz, v] = interval(z);
    const auto i = iz * stride + ix;
    const double b = vertices[i + 1].y;
    const double c = vertices[i + stride].y;
    if (u + v <= 1) {
        return static_cast<float>((1 - u - v) * vertices[i].y + u * b + v * c);
    }
    return static_cast<float>((1 - v) * b + (1 - u) * c + (u + v - 1) * vertices[i + stride + 1].y);
}

} // namespace novacore::world
