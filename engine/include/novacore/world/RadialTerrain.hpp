#pragma once

#include "novacore/assets/GltfDocument.hpp"

#include <cstdint>
#include <optional>

namespace novacore::world {

enum class RadialTerrainShape { Hill, Crater };

struct RadialTerrainSpec final {
    RadialTerrainShape shape = RadialTerrainShape::Hill;
    float radiusMeters = 4;
    float heightOrDepthMeters = 1;
    float rimHeightMeters = 0;
    std::uint32_t cellsPerSide = 32;
    float metersPerUvTile = 1;
};

// Centered Y-up square patch with a circular feature returning to Y=0 at the edge.
// Cells per side must be even, 16..256. Radius, height/depth, and tile size must
// be in [0.001, 100000] meters. The optional crater rim may be zero; hills have no rim.
class RadialTerrainSurface final {
public:
    [[nodiscard]] static std::optional<RadialTerrainSurface> build(const RadialTerrainSpec& spec);

    [[nodiscard]] const assets::GltfPrimitiveData& primitive() const { return primitive_; }

    // Height of the actual baked triangle at local X/Z, including border samples.
    // Returns empty outside this patch and for nonfinite coordinates.
    [[nodiscard]] std::optional<float> heightAt(float x, float z) const;

private:
    explicit RadialTerrainSurface(RadialTerrainSpec spec) : spec_(spec) {}
    RadialTerrainSpec spec_;
    assets::GltfPrimitiveData primitive_;
};

} // namespace novacore::world
