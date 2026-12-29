// The HDR source stores one half float per pixel alongside radiance. Exercise
// mesh packing, the actual shader code and the error after storage together.
#include "render/lighting/MeshLighting.hpp"

#include <algorithm>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <utility>

namespace shader {
using std::abs;
using std::clamp;
using std::max;
using std::min;
using std::round;
using std::sqrt;
#include "material_filter.glsl"
} // namespace shader

namespace {
using novacore::render::RenderMesh3D;
using novacore::render::RenderSurfaceProfile;

void check(bool valid, const char* message) {
    if (!valid) {
        std::fprintf(stderr, "%s\n", message);
        std::exit(1);
    }
}

float mix(float a, float b, float weight) { return a + weight * (b - a); }

// All tested values are normal binary16 numbers. Round to ten fraction
// bits in the current binade without depending on CPU half instructions.
float storeHalf(float value) {
    const float step = std::ldexp(1.F, std::ilogb(value) - 10);
    return std::nearbyint(value / step) * step;
}

struct Color { float r{}, g{}, b{}; };

struct Sample {
    RenderMesh3D mesh{};
    float coverage{}, hit{};
    Color emission{};
    float flow{}, v{};
    unsigned dynamic{};
    bool meshDepth{};
    unsigned mirrorFlags{};
};

float encode(const Sample& s, float roughness, float normalVariance = 0.F) {
    using namespace shader;
    const auto packed = novacore::render::detail::packMeshSurfaceResponse(s.mesh, true, 0, 0);
    const struct { float x; } v_material_response{static_cast<float>(packed & 65535U) / 65535.F};
    const struct { float y; } uv_emissive{s.v};
    const struct { struct { float y, w; } panorama; struct { unsigned w; } inspection; }
        material_frame{{s.flow, s.mesh.skyPanorama ? 1.F : 0.F}, {s.mirrorFlags}};
    const bool meshWater = s.meshDepth;
    const auto sampledEmission = s.emission;
    const unsigned v_dynamic = s.dynamic;
    const float waterCoverage = s.coverage, planarHit = s.hit;
    const float alphaSquared = materialGgxAlphaSquared(roughness, normalVariance);
#define MATERIAL_TEXTURES
#define MATERIAL_ENVIRONMENT
#define NOVACORE_WATER_LIGHTING 1
#include "mesh_hint.inc"
    return hint;
}
} // namespace

int main() {
    for (int kind = 1; kind <= 5; ++kind) {
        RenderMesh3D ground;
        ground.surfaceProfile = RenderSurfaceProfile(int(RenderSurfaceProfile::Meadow) + kind - 1);
        ground.surfaceSnow = 0.375F;
        for (int i = 0; i <= 4096; ++i) {
            ground.surfaceWetness = i / 4096.F;
            auto bits = novacore::render::detail::packMeshSurfaceResponse(ground, true, 0, 0);
            float value = float(bits & 65535U) / 65535.F;
            check(shader::terrainLayer(value) == kind && !shader::materialTerrain(value) &&
                  !shader::materialThinFoliage(value) && (bits >> 16U) == 24576U &&
                  std::abs(shader::materialProfileWetness(value) - ground.surfaceWetness) <= .001961F,
                  "terrain layer and independent precipitation masks");
        }
    }
    Sample plain{}, water{}, leaf{}, lamp{};
    Sample grass{};
    grass.emission = {1.F, 1.F, 1.F};
    grass.dynamic = 8;
    check(encode(grass, .375F) == 4.375F, "moving grass retains its history class even under bright lights");
    grass.dynamic = 9;
    check(encode(grass, .375F) == -1.F, "missing prior pose overrides grass classification");
    water.mesh.surfaceRippleSeconds = 12.F;
    water.mesh.waterDepthMeters = .85F;
    water.coverage = 1.F;
    water.meshDepth = true;
    water.mirrorFlags = 7;
    check(encode(water, .25F) == 3.F, "SSR must not refill rejected rays at a rock");
    water.mirrorFlags = 2;
    check(encode(water, .25F) == 2.25F, "allow SSR if the water capture is unavailable");
    water.meshDepth = false;
    water.mirrorFlags = 0;
    leaf.mesh.surfaceProfile = RenderSurfaceProfile::ThinFoliage;
    lamp.emission = {.05F, .85F, .2F};
    for (int step = 0; step <= 4096; ++step) {
        leaf.mesh.surfaceWetness = static_cast<float>(step) / 4096.F;
        const float r = .04F + .96F * leaf.mesh.surfaceWetness;
        for (const auto& [pixel, band] : {std::pair{&plain, 0.F}, {&water, 2.F}, {&leaf, 4.F}, {&lamp, 6.F}}) {
            const float hint = encode(*pixel, r);
            check(hint == band + r, "wrong surface class or SSR roughness");
            const float stored = storeHalf(hint);
            check(stored >= band && stored <= band + 1.F, "ambiguous half-float band");
            check(std::abs((stored - band) - r) <= 1.F / 512.F + 1e-6F, "half-float error");
        }
    }
    water.hit = .5F;
    const float filtered = std::sqrt(std::sqrt(.0625F + .025F));
    check(std::abs(encode(water, .5F, .025F) - (2.F + mix(filtered, 1.F, .5F))) < 1e-6F, "partial mirror");
    water.hit = 1.F;
    check(encode(water, .3F) == 3.F, "full mirror must still suppress SSR");
    water.coverage = water.hit = 0.F;
    check(encode(water, .3F) == .3F, "vertical bank");
    water.coverage = 1.F;
    Sample terrain{};
    terrain.mesh.surfaceProfile = RenderSurfaceProfile::Terrain;
    terrain.mesh.surfaceWetness = 1.F;
    check(encode(terrain, .5F) == .5F, "rain exposure alone is not a pool");
    terrain.coverage = .3F;
    check(encode(terrain, .5F) == 2.5F, "reflective wet film");
    terrain.emission.b = .55F;
    check(encode(terrain, .5F) == 6.5F, "emissive wet surface must keep one band");
    lamp.emission = {0, 0, .35F};
    check(encode(lamp, .5F) == .5F, "dim static decal");
    lamp.mesh.skyPanorama = true;
    lamp.flow = 1.F;
    check(encode(lamp, .5F) == 7.F, "flowing emissive panorama");
    lamp.emission = {};
    check(encode(lamp, .5F) == 1.F, "dark texel on an animated emitter");
    lamp.emission.b = .35F;
    lamp.v = .7F;
    check(encode(lamp, .5F) == 1.F, "fixed horizon");
    lamp.emission = {3.F, 0, 0};
    check(encode(lamp, .5F) == 7.F, "bright saturated light");
    for (auto sample : {water, leaf, lamp, terrain}) {
        sample.dynamic = true;
        check(encode(sample, .5F) == -1.F, "deforming vertices must override every band");
    }
    std::puts("Material history: 16,388 half-float samples, coverage, emission and dynamic overrides passed");
}
