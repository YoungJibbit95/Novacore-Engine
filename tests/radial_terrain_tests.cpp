#include "novacore/world/RadialTerrain.hpp"

#include <cmath>
#include <cstdlib>
#include <iostream>
#include <limits>

using namespace novacore::world;

namespace {
void require(bool condition, const char* message) {
    if (!condition) {
        std::cerr << message << '\n';
        std::exit(1);
    }
}
bool close(float a, float b) { return std::abs(a - b) < 0.00005F; }

void checkGeometry(RadialTerrainShape shape) {
    RadialTerrainSpec spec{shape, 8, 2, shape == RadialTerrainShape::Hill ? 0.F : 0.75F, 32, 2};
    const auto patch = RadialTerrainSurface::build(spec);
    require(patch.has_value(), "valid patch rejected");
    const auto& mesh = patch->primitive();
    require(mesh.positions.size() == 33 * 33 && mesh.normals.size() == mesh.positions.size() &&
            mesh.texcoords.size() == mesh.positions.size() && mesh.indices.size() == 32 * 32 * 6,
            "grid counts");
    require(close(patch->heightAt(0, 0).value(), shape == RadialTerrainShape::Hill ? 2.F : -2.F),
            "signed center");
    if (shape == RadialTerrainShape::Crater) {
        require(close(patch->heightAt(6, 0).value(), 0.75F) &&
                close(patch->heightAt(0, -6).value(), 0.75F), "radial raised rim");
    }
    const auto middleSlope = mesh.normals[16 * 33 + 22]; // X=3, Z=0
    require((shape == RadialTerrainShape::Hill ? middleSlope.x : -middleSlope.x) > 0.2F &&
            middleSlope.z == 0.F, "normal follows radial height gradient");
    for (std::size_t i = 0; i < mesh.positions.size(); ++i) {
        const auto p = mesh.positions[i];
        const auto n = mesh.normals[i];
        require(close(n.lengthSquared(), 1.F) && n.y > 0, "finite upward unit normals");
        require(close(patch->heightAt(p.x, p.z).value(), p.y), "vertex height query");
        require(close(mesh.texcoords[i].x, (p.x + 8) / 2) &&
                close(mesh.texcoords[i].y, (p.z + 8) / 2), "metric UV tiling");
        if (std::abs(p.x) == 8 || std::abs(p.z) == 8) {
            require(p.y == 0 && n.x == 0 && n.y == 1 && n.z == 0, "flat border");
        }
    }
    // Probe an asymmetric interior point in every emitted triangle, on both sides
    // of each diagonal. Bilinear or analytical profile sampling fails this check.
    for (std::size_t i = 0; i < mesh.indices.size(); i += 3) {
        const auto a = mesh.positions.at(mesh.indices[i]);
        const auto b = mesh.positions.at(mesh.indices[i + 1]);
        const auto c = mesh.positions.at(mesh.indices[i + 2]);
        require((b.z - a.z) * (c.x - a.x) - (b.x - a.x) * (c.z - a.z) > 0,
                "upward triangle winding");
        const auto sample = a * 0.13F + b * 0.31F + c * 0.56F;
        require(close(patch->heightAt(sample.x, sample.z).value(), sample.y),
                "height diverges from mesh triangle");
    }
    require(!patch->heightAt(-8.001F, 0) && !patch->heightAt(0, 8.001F) &&
            !patch->heightAt(std::numeric_limits<float>::quiet_NaN(), 0), "invalid query bounds");
}

void checkValidation() {
    RadialTerrainSpec spec;
    for (auto cells : {0U, 15U, 33U, 258U, 4294967295U}) {
        spec.cellsPerSide = cells;
        require(!RadialTerrainSurface::build(spec), "invalid resolution accepted");
    }
    spec.cellsPerSide = 256;
    const auto largest = RadialTerrainSurface::build(spec);
    require(largest && largest->primitive().positions.size() == 66049, "maximum resolution");
    spec.cellsPerSide = 16;
    spec.rimHeightMeters = 1;
    require(!RadialTerrainSurface::build(spec), "hill rim accepted");
    spec.shape = RadialTerrainShape::Crater;
    spec.rimHeightMeters = -1;
    require(!RadialTerrainSurface::build(spec), "negative rim accepted");
    spec.rimHeightMeters = 0;
    spec.radiusMeters = std::numeric_limits<float>::infinity();
    require(!RadialTerrainSurface::build(spec), "infinite radius accepted");
    spec.radiusMeters = 1;
    spec.heightOrDepthMeters = std::numeric_limits<float>::quiet_NaN();
    require(!RadialTerrainSurface::build(spec), "NaN depth accepted");
    spec.heightOrDepthMeters = 1;
    spec.metersPerUvTile = 0;
    require(!RadialTerrainSurface::build(spec), "zero UV scale accepted");
}

void checkFractionalGrid() {
    const RadialTerrainSpec spec{RadialTerrainShape::Crater, 7.137F, 2.98F, 0.7F, 38, 1.37F};
    const auto first = RadialTerrainSurface::build(spec);
    const auto repeat = RadialTerrainSurface::build(spec);
    require(first && repeat, "fractional grid");
    const auto& mesh = first->primitive();
    require(mesh.indices == repeat->primitive().indices, "repeatable topology");
    for (std::size_t i = 0; i < mesh.indices.size(); i += 3) {
        const auto a = mesh.positions.at(mesh.indices[i]);
        const auto b = mesh.positions.at(mesh.indices[i + 1]);
        const auto c = mesh.positions.at(mesh.indices[i + 2]);
        const auto p = a * 0.63F + b * 0.31F + c * 0.06F;
        const auto h = first->heightAt(p.x, p.z);
        require(h && close(*h, p.y) && h == repeat->heightAt(p.x, p.z), "fractional cell query");
    }
}
} // namespace

int main() {
    checkGeometry(RadialTerrainShape::Hill);
    checkGeometry(RadialTerrainShape::Crater);
    checkValidation();
    checkFractionalGrid();
    std::cout << "radial terrain mesh, triangle queries, rim, normals, UVs and bounds passed\n";
}
