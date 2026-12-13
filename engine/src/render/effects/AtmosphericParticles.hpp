#pragma once

#include "novacore/render/AtmosphericEffects.hpp"
#include "novacore/render/CameraProjection.hpp"

#include <array>
#include <cstddef>
#include <span>
#include <vector>

namespace novacore::render::detail {

struct CameraFrustum;

inline constexpr std::size_t kMaxAtmosphericEffects = 32;
inline constexpr std::size_t kMaxAtmosphericParticles = 1024;
inline constexpr float kAtmosphericBurstSeconds = 1.5F;

enum class AtmosphericParticleShape : std::uint8_t { Dust, Flame, Smoke, Spark, Glow, Ring };

// The first three fields are Vulkan instance attributes. Depth and order
// sort the same records in place and are never fetched by the vertex shader.
struct AtmosphericParticle final {
    std::array<float, 4> centreOpacity;
    std::array<float, 4> colourShape;
    std::array<float, 4> radiiAnglePhase;
    float viewDepth;
    std::uint32_t order;
};

void sampleAtmosphericParticles(std::span<const RenderAtmosphericEffect> effects,
    const RenderCamera3D& camera, const CameraProjection& projection, const CameraFrustum& frustum,
    std::vector<AtmosphericParticle>& particles);

} // namespace novacore::render::detail
