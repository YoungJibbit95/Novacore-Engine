#pragma once

#include "novacore/math/Types.hpp"

#include <cstdint>

#define NOVACORE_RENDER_HAS_ATMOSPHERIC_EFFECTS 1
#define NOVACORE_RENDER_HAS_PRECIPITATION 1

namespace novacore::render {

enum class RenderAtmosphericEffectKind : std::uint8_t { Dust, Fire, EnergyBurst, Rain, Snow };

// A visual-only placement, sampled independently for each rendered frame.
// Coordinates and extents are in world metres. Inputs must be finite.
struct RenderAtmosphericEffect final {
    RenderAtmosphericEffectKind kind = RenderAtmosphericEffectKind::Dust;
    math::Vec3 position{}; // Volume centre for Dust, Rain and Snow, base for Fire, origin for EnergyBurst.
    math::Vec3 halfExtents{2.0F, 1.0F, 2.0F}; // Dust, Rain and Snow.
    math::Vec3 tint{1.0F, 1.0F, 1.0F}; // Linear RGB multiplier of the preset.
    float scale = 1.0F; // Particle size for Dust, overall preset size otherwise.
    float intensity = 1.0F; // 0..1, with zero disabling this placement.
    // Dust, Fire, Rain and Snow share a repeating 120 second clock. EnergyBurst uses
    // elapsed age and expires at 1.5 seconds. Negative clocks are hidden.
    float seconds = 0.0F;
    std::uint32_t seed = 0; // Stable across consecutive frames for a given placement.
};

} // namespace novacore::render
