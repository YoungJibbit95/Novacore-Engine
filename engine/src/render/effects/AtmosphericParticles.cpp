#include "AtmosphericParticles.hpp"

#include "../visibility/CameraCulling.hpp"
#include "../camera/RenderMath.hpp"

#include <algorithm>
#include <cmath>
#include <numbers>

namespace novacore::render::detail {
namespace {

using Shape = AtmosphericParticleShape;
using math::Vec2;
using math::Vec3;

constexpr float tau = std::numbers::pi_v<float> * 2.0F;

[[nodiscard]] float sample(std::uint32_t key, std::uint32_t lane) {
    // All arithmetic before conversion is specified unsigned wraparound.
    std::uint32_t bits = key + 0x9e3779b9U * (lane + 1U);
    bits = (bits ^ (bits >> 16U)) * 0x7feb352dU;
    bits = (bits ^ (bits >> 15U)) * 0x846ca68bU;
    bits ^= bits >> 16U;
    return static_cast<float>(bits >> 8U) * (1.0F / 16777216.0F);
}

[[nodiscard]] float fract(float value) {
    return value - std::floor(value);
}

[[nodiscard]] float smooth(float low, float high, float value) {
    const float unit = std::clamp((value - low) / (high - low), 0.0F, 1.0F);
    return unit * unit * (3.0F - 2.0F * unit);
}

[[nodiscard]] float envelope(float age, float attack, float decay) {
    return smooth(0.0F, attack, age) * (1.0F - smooth(decay, 1.0F, age));
}

[[nodiscard]] Vec3 product(Vec3 a, Vec3 b) {
    return {a.x * b.x, a.y * b.y, a.z * b.z};
}

[[nodiscard]] Vec3 palette(Vec3 a, Vec3 b, float amount) {
    return a + (b - a) * amount;
}

struct Placement final {
    const RenderAtmosphericEffect& effect;
    const RenderCamera3D& camera;
    const CameraFrame& cameraBasis;
    const CameraProjection& projection;
    std::vector<AtmosphericParticle>& particles;
    float scale;
    float intensity;
    Vec3 tint;

    // Spiral/trajectory angles rotate the long local Y axis toward the
    // direction projected on the billboard plane.
    [[nodiscard]] float angleFor(Vec3 direction) const {
        return std::atan2(-dotVec3(direction, cameraBasis.right), dotVec3(direction, cameraBasis.up));
    }

    void add(Shape shape, Vec3 centre, Vec2 halfSize, float angle, float phase, Vec3 colour, float opacity) const {
        if (particles.size() == kMaxAtmosphericParticles) return;
        const Vec3 position = effect.position + centre * scale;
        const float depth = dotVec3(position - camera.position, cameraBasis.forward);
        if (!finiteVec3(position) || !std::isfinite(depth) || depth <= projection.nearPlane ||
            depth >= projection.farPlane) return;

        halfSize = {halfSize.x * scale, halfSize.y * scale};
        // Ease quads away when walking through an emitter. Also limit the
        // area of a single billboard relative to the viewport.
        const float radius = std::max(halfSize.x, halfSize.y);
        const float visible = smooth(0.0F, std::max(0.12F, radius * 2.6F), depth - projection.nearPlane);
        const float screenRadius = radius / (depth * projection.verticalRayScale);
        const float alpha = intensity * opacity * visible * (1.0F - smooth(0.32F, 0.65F, screenRadius));
        if (alpha <= 0.001F) return;

        colour = product(colour, tint);
        particles.push_back({
            {position.x, position.y, position.z, alpha},
            {colour.x, colour.y, colour.z, static_cast<float>(shape)},
            {halfSize.x, halfSize.y, angle, phase},
            depth, static_cast<std::uint32_t>(particles.size()),
        });
    }
};

[[nodiscard]] Vec3 dustExtents(const RenderAtmosphericEffect& effect) {
    return {
        std::clamp(effect.halfExtents.x, 0.05F, 32.0F),
        std::clamp(effect.halfExtents.y, 0.05F, 32.0F),
        std::clamp(effect.halfExtents.z, 0.05F, 32.0F),
    };
}

// Keep trajectories in world space even if the caller follows the camera.
// Only the outer fade band wraps. Integral cycles keep the 120 s seam continuous.
void samplePrecipitation(const Placement& placement, Vec3 extent, float clock, bool snow) {
    constexpr std::uint32_t count = 880;
    const auto origin = placement.effect.position;
    const auto axis = [](float anchor, float centre, float radius) {
        return (2.0F * fract(anchor - centre / (2.0F * radius)) - 1.0F) * radius;
    };
    for (std::uint32_t i = 0; i < count; ++i) {
        const auto key = placement.effect.seed ^ (0x85ebca6bU * (i + 1U));
        // Quantize the number of traversals, not the particle positions.
        const float speed = (snow ? 1.15F : 12.0F) * (0.78F + 0.52F * sample(key, 3));
        const float fall = std::max(1.0F, std::round(speed * 60.0F / extent.y));
        const float wind = std::round((snow ? 0.45F : 1.7F) * 60.0F / extent.x);
        const float phase = sample(key, 5);
        const float flutter = snow ? 0.14F * std::sin(tau * (phase + clock * 37.0F)) : 0.0F;
        const Vec3 offset{
            axis(sample(key, 0) + clock * wind + flutter / (2 * extent.x), origin.x, extent.x),
            axis(sample(key, 1) - clock * fall, origin.y, extent.y),
            axis(sample(key, 2), origin.z, extent.z)};
        const float edge = std::max({std::abs(offset.x / extent.x), std::abs(offset.y / extent.y),
                                     std::abs(offset.z / extent.z)});
        const float alpha = (1.0F - smooth(0.78F, 1.0F, edge)) *
            (0.5F + 0.5F * sample(key, 6));
        if (alpha <= 0.001F) continue;
        const float size = (snow ? 0.022F : 0.008F) * (0.72F + sample(key, 4));
        const Vec2 radii{size, snow ? size * 0.88F : speed * 0.010F};
        const float angle = snow ? phase * tau : placement.angleFor({wind * extent.x, -fall * extent.y, 0});
        placement.add(Shape::Dust, offset * (1.0F / placement.scale), radii, angle,
            phase, snow ? Vec3{1.0F, 1.0F, 1.0F} : Vec3{0.72F, 0.83F, 0.94F}, alpha);
    }
}

void sampleDust(const Placement& placement, Vec3 extents, float clock) {
    for (std::uint32_t i = 0; i < 72; ++i) {
        const auto key = placement.effect.seed ^ (0x85ebca6bU * (i + 1U));
        const Vec3 anchor{sample(key, 0) * 2 - 1, sample(key, 1) * 2 - 1, sample(key, 2) * 2 - 1};
        const float orbit = tau * (sample(key, 3) + clock * static_cast<float>(4U + i % 5U));
        const auto centre = product(extents, anchor * 0.86F + Vec3{
            0.12F * std::sin(orbit),
            0.09F * std::sin(orbit * 2.0F + sample(key, 4) * tau),
            0.12F * std::cos(orbit),
        });
        const float pulse = 0.5F + 0.5F * std::sin(orbit * 3.0F + sample(key, 5) * tau);
        const float size = 0.011F + 0.027F * sample(key, 6);
        const auto colour = palette({0.82F, 0.71F, 0.52F}, {1.0F, 0.93F, 0.78F}, sample(key, 7));
        placement.add(Shape::Dust, centre * (1.0F / placement.scale), {size, size * 0.84F},
            orbit, sample(key, 8), colour, (0.25F + 0.67F * pulse * pulse));
    }
}

void sampleFire(const Placement& placement, float clock) {
    const float upright = placement.angleFor({0, 1, 0});
    const auto seed = placement.effect.seed;
    const float flicker = 0.86F + 0.14F * std::sin(tau * (clock * 193.0F + sample(seed, 0)));
    placement.add(Shape::Glow, {0, 0.22F, 0}, {0.64F, 0.52F}, upright,
        sample(seed, 1), {1.0F, 0.43F, 0.115F}, 0.42F * flicker);

    for (std::uint32_t i = 0; i < 16; ++i) {
        const auto key = seed ^ (0x27d4eb2dU * (i + 1U));
        const float age = fract(clock * static_cast<float>(127U + i % 5U * 13U) + sample(key, 0));
        const float azimuth = tau * sample(key, 1);
        const float spread = (0.08F + 0.26F * sample(key, 2)) * (0.95F - 0.57F * age);
        const float wobble = 0.16F * std::sin(azimuth + age * 5.0F);
        const Vec3 centre{std::cos(azimuth) * spread, 0.15F + age * (0.70F + 0.30F * sample(key, 3)),
            std::sin(azimuth) * spread};
        const Vec2 size{(0.14F + 0.10F * sample(key, 4)) * (1.0F - 0.46F * age), 0.24F + 0.20F * age};
        const auto colour = palette({1.0F, 0.53F, 0.14F}, {1.0F, 0.19F, 0.025F}, age);
        placement.add(Shape::Flame, centre, size, upright + wobble, sample(key, 5) + age * 0.45F,
            colour, 0.72F * envelope(age, 0.12F, 0.57F));
    }

    for (std::uint32_t i = 0; i < 12; ++i) {
        const auto key = seed ^ (0x9e3779b9U * (i + 9U));
        const float age = fract(clock * static_cast<float>(39U + i % 4U * 7U) + sample(key, 0));
        const float spread = 0.23F + 0.40F * age;
        const float azimuth = tau * sample(key, 1) + age * 1.2F;
        const Vec3 centre{std::cos(azimuth) * spread + age * age * 0.85F, 0.55F + age * 2.55F,
            std::sin(azimuth) * spread};
        const float size = 0.25F + age * 0.55F;
        const auto colour = palette({0.17F, 0.108F, 0.075F}, {0.24F, 0.26F, 0.29F}, age);
        placement.add(Shape::Smoke, centre, {size, size * 1.14F}, azimuth,
            sample(key, 2) + age * 0.25F, colour, 0.44F * envelope(age, 0.19F, 0.48F));
    }

    for (std::uint32_t i = 0; i < 17; ++i) {
        const auto key = seed ^ (0x165667b1U * (i + 17U));
        const float age = fract(clock * static_cast<float>(62U + i % 7U * 7U) + sample(key, 0));
        const float azimuth = tau * sample(key, 1);
        const float travel = 0.20F + 0.73F * sample(key, 2);
        const Vec3 velocity{std::cos(azimuth) * travel, 0.65F + 1.70F * sample(key, 3),
            std::sin(azimuth) * travel};
        const Vec3 centre = Vec3{0.12F * std::cos(azimuth), 0.25F, 0.12F * std::sin(azimuth)} + velocity * age;
        const auto colour = palette({1.0F, 0.82F, 0.44F}, {1.0F, 0.30F, 0.085F}, age);
        placement.add(Shape::Spark, centre, {0.009F + sample(key, 4) * 0.010F, 0.036F + age * 0.050F},
            placement.angleFor(velocity), sample(key, 5), colour, 0.92F * envelope(age, 0.10F, 0.60F));
    }
}

void sampleBurst(const Placement& placement, float seconds) {
    const auto seed = placement.effect.seed;
    const float flash = (1.0F - smooth(0.015F, 0.23F, seconds));
    const float ring = envelope(seconds / 0.40F, 0.13F, 0.37F);
    const float inner = 0.50F + seconds * 1.8F;
    const float outer = 0.36F + seconds * 3.5F;
    placement.add(Shape::Glow, {}, {inner, inner}, 0.0F, sample(seed, 0),
        {0.61F, 0.84F, 1.0F}, flash * 1.0F);
    placement.add(Shape::Ring, {}, {outer, outer}, tau * sample(seed, 1), sample(seed, 2),
        {0.48F, 0.78F, 1.0F}, ring * 0.85F);

    for (std::uint32_t i = 0; i < 34; ++i) {
        const auto key = seed ^ (0x85ebca6bU * (i + 19U));
        const float age = seconds / (0.35F + 0.51F * sample(key, 0));
        if (age >= 1.0F) continue;

        const float azimuth = tau * sample(key, 1);
        const float height = sample(key, 2) * 1.6F - 0.57F;
        const float horizontal = std::sqrt(1.0F - std::min(height * height, 1.0F));
        const auto direction = Vec3{std::cos(azimuth) * horizontal, height, std::sin(azimuth) * horizontal};
        const float reach = 0.42F + 1.81F * sample(key, 3);
        const Vec3 centre = direction * (reach * (0.04F + 1.4F * age - 0.56F * age * age)) +
            Vec3{0, -0.36F * age * age, 0};
        const Vec3 velocity = direction * (reach * (1.4F - 1.12F * age)) + Vec3{0, -0.72F * age, 0};
        const auto colour = palette({0.62F, 0.92F, 1.0F}, {0.58F, 0.28F, 1.0F}, sample(key, 4));
        placement.add(Shape::Spark, centre, {0.014F + sample(key, 5) * 0.019F, 0.052F + 0.14F * (1 - age)},
            placement.angleFor(velocity), sample(key, 6), colour, 0.96F * envelope(age, 0.075F, 0.63F));
    }

    for (std::uint32_t i = 0; i < 10; ++i) {
        const auto key = seed ^ (0x27d4eb2dU * (i + 41U));
        const float age = seconds / (1.09F + 0.41F * sample(key, 0));
        if (age >= 1.0F) continue;

        const float azimuth = tau * sample(key, 1) + age * 0.84F;
        const float spread = (0.24F + age * 0.86F) * (0.54F + sample(key, 2));
        const Vec3 centre{std::cos(azimuth) * spread, age * (0.28F + sample(key, 3)),
            std::sin(azimuth) * spread};
        const float size = 0.19F + 0.37F * age;
        const auto colour = palette({0.32F, 0.52F, 0.69F}, {0.18F, 0.17F, 0.31F}, age);
        placement.add(Shape::Smoke, centre, {size, size * 0.85F}, azimuth, sample(key, 4) + age * 0.4F,
            colour, 0.36F * envelope(age, 0.10F, 0.53F));
    }
}

} // namespace

void sampleAtmosphericParticles(std::span<const RenderAtmosphericEffect> effects,
    const RenderCamera3D& camera, const CameraProjection& projection, const CameraFrustum& frustum,
    std::vector<AtmosphericParticle>& particles) {
    particles.clear();
    if (effects.empty() || !camera.enabled || !finiteVec3(camera.position) ||
        !std::isfinite(projection.verticalRayScale) || projection.verticalRayScale <= 0.0F ||
        !std::isfinite(projection.nearPlane) || !std::isfinite(projection.farPlane)) return;

    const auto basis = cameraFrame(camera);
    if (!finiteVec3(basis.forward) || !finiteVec3(basis.right) || !finiteVec3(basis.up)) return;

    for (const auto& effect : effects.first(std::min(effects.size(), kMaxAtmosphericEffects))) {
        if (!finiteVec3(effect.position) || !finiteVec3(effect.tint) || !std::isfinite(effect.scale) ||
            !std::isfinite(effect.seconds) || !std::isfinite(effect.intensity) || effect.scale <= 0.0F ||
            effect.intensity <= 0.0F || effect.seconds < 0.0F) continue;
        const bool falling = effect.kind == RenderAtmosphericEffectKind::Rain ||
            effect.kind == RenderAtmosphericEffectKind::Snow;
        const bool volume = falling || effect.kind == RenderAtmosphericEffectKind::Dust;
        if (volume && !finiteVec3(effect.halfExtents)) continue;
        const float scale = std::clamp(effect.scale, 0.05F, 8.0F);
        const Vec3 extents = volume ? dustExtents(effect) : Vec3{};
        const float radius = (falling ? 0.20F : (volume ? 0.065F : 4.2F)) * scale;
        const CameraBounds bounds{effect.position, extents + Vec3{radius, radius, radius}, true};
        if (frustum.classify(bounds) == FrustumRelation::Outside) continue;
        const Vec3 tint{std::clamp(effect.tint.x, 0.0F, 4.0F), std::clamp(effect.tint.y, 0.0F, 4.0F),
            std::clamp(effect.tint.z, 0.0F, 4.0F)};
        const Placement placement{effect, camera, basis, projection, particles, scale,
            std::min(effect.intensity, 1.0F), tint};
        const float clock = std::fmod(effect.seconds, 120.0F) / 120.0F;
        switch (effect.kind) {
            case RenderAtmosphericEffectKind::Rain:
            case RenderAtmosphericEffectKind::Snow:
                samplePrecipitation(placement, extents, clock, effect.kind == RenderAtmosphericEffectKind::Snow);
                break;
            case RenderAtmosphericEffectKind::Dust: sampleDust(placement, extents, clock); break;
            case RenderAtmosphericEffectKind::Fire: sampleFire(placement, clock); break;
            case RenderAtmosphericEffectKind::EnergyBurst:
                if (effect.seconds < kAtmosphericBurstSeconds) sampleBurst(placement, effect.seconds);
                break;
        }
        if (particles.size() == kMaxAtmosphericParticles) break;
    }

    std::ranges::sort(particles, [](const AtmosphericParticle& a, const AtmosphericParticle& b) {
        if (a.viewDepth != b.viewDepth) return a.viewDepth > b.viewDepth;
        return a.order < b.order;
    });
}

} // namespace novacore::render::detail
