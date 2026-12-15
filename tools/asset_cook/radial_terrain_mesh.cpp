#include "novacore/world/RadialTerrain.hpp"

#include <charconv>
#include <chrono>
#include <filesystem>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <limits>
#include <string>
#include <string_view>

namespace {

template <typename Number>
bool number(std::string_view text, Number& value) {
    const auto end = text.data() + text.size();
    const auto result = std::from_chars(text.data(), end, value);
    return result.ec == std::errc{} && result.ptr == end;
}

} // namespace

int main(int argc, char** argv) {
    using namespace novacore::world;
    if (argc != 8) {
        std::cerr << "usage: novacore_terrain_mesh hill|crater radius_m height_or_depth_m "
                     "rim_height_m even_cells uv_tile_m output.obj\n";
        return 2;
    }
    RadialTerrainSpec spec;
    const std::string_view shape = argv[1];
    if (shape == "crater") spec.shape = RadialTerrainShape::Crater;
    else if (shape != "hill") {
        std::cerr << "shape must be hill or crater\n";
        return 2;
    }
    if (!number(argv[2], spec.radiusMeters) || !number(argv[3], spec.heightOrDepthMeters) ||
        !number(argv[4], spec.rimHeightMeters) || !number(argv[5], spec.cellsPerSide) ||
        !number(argv[6], spec.metersPerUvTile)) {
        std::cerr << "invalid numeric parameter\n";
        return 2;
    }
    const auto surface = RadialTerrainSurface::build(spec);
    if (!surface) {
        std::cerr << "invalid terrain dimensions, rim or cell count (even, 16..256)\n";
        return 2;
    }
    const std::filesystem::path destination = argv[7];
    // Reserve a sibling staging directory so concurrent cooks cannot share a partial mesh.
    auto staging = destination;
    staging += ".writing-" + std::to_string(std::chrono::steady_clock::now().time_since_epoch().count());
    std::error_code error;
    if (!std::filesystem::create_directory(staging, error)) {
        std::cerr << "could not reserve staging directory: " << staging << '\n';
        return 1;
    }
    const auto temporary = staging / "terrain.obj";
    std::ofstream out(temporary);

    const auto& p = surface->primitive();
    out << std::setprecision(std::numeric_limits<float>::max_digits10);
    out << "# NovaCore terrain, Y up, meters\no " << shape << '\n';
    for (const auto& v : p.positions) out << "v " << v.x << ' ' << v.y << ' ' << v.z << '\n';
    for (const auto& uv : p.texcoords) out << "vt " << uv.x << ' ' << uv.y << '\n';
    for (const auto& n : p.normals) out << "vn " << n.x << ' ' << n.y << ' ' << n.z << '\n';
    for (std::size_t i = 0; i < p.indices.size(); i += 3) {
        out << "f";
        for (std::size_t k = 0; k < 3; ++k) {
            const auto index = p.indices[i + k] + 1;
            out << ' ' << index << '/' << index << '/' << index;
        }
        out << '\n';
    }
    out.close();
    if (out) std::filesystem::rename(temporary, destination, error);
    const bool saved = out && !error;
    std::filesystem::remove(temporary, error);
    std::filesystem::remove(staging, error);
    if (!saved) std::cerr << "failed to publish terrain mesh: " << destination << '\n';
    return saved ? 0 : 1;
}
