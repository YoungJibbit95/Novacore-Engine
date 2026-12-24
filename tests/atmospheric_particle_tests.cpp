#include "novacore/render/AtmosphericEffects.hpp"
#include "../engine/src/render/visibility/CameraCulling.hpp"
#include "../engine/src/render/camera/CameraMath.hpp"
#include "../engine/src/render/effects/AtmosphericParticles.hpp"

#include <algorithm>
#include <array>
#include <cmath>
#include <cstdlib>
#include <functional>
#include <iostream>
#include <limits>
#include <span>
#include <string_view>
#include <vector>

namespace {

using novacore::render::RenderAtmosphericEffect;
using novacore::render::RenderAtmosphericEffectKind;
using novacore::render::RenderCamera3D;
using namespace novacore::render::detail;

int failures = 0;

void expect(bool condition, std::string_view message) {
    if (!condition) {
        ++failures;
        std::cerr << "[fail] " << message << '\n';
    }
}

[[nodiscard]] RenderCamera3D visibleCamera() {
    RenderCamera3D camera;
    camera.enabled = true;
    return camera;
}

[[nodiscard]] std::vector<AtmosphericParticle> render(std::span<const RenderAtmosphericEffect> effects,
    const RenderCamera3D& camera = visibleCamera()) {
    const auto projection = cameraProjection(camera, 1280, 800);
    const auto frustum = cameraFrustum(cameraViewProjection(camera, 1280, 800));
    std::vector<AtmosphericParticle> particles;
    sampleAtmosphericParticles(effects, camera, projection, frustum, particles);
    return particles;
}

[[nodiscard]] bool hasShape(const std::vector<AtmosphericParticle>& particles, AtmosphericParticleShape shape) {
    return std::ranges::any_of(particles,
        [shape](const auto& particle) { return particle.colourShape[3] == static_cast<float>(shape); });
}

[[nodiscard]] bool sameParticle(const AtmosphericParticle& a, const AtmosphericParticle& b) {
    return a.centreOpacity == b.centreOpacity && a.colourShape == b.colourShape &&
        a.radiiAnglePhase == b.radiiAnglePhase && a.viewDepth == b.viewDepth && a.order == b.order;
}

void testPrecipitation() {
    for (auto kind : {RenderAtmosphericEffectKind::Rain, RenderAtmosphericEffectKind::Snow}) {
        std::array effects{RenderAtmosphericEffect{
            .kind = kind, .position = {0, 0, 5}, .halfExtents = {5, 4, 5}, .seconds = 0, .seed = 3}};
        const auto first = render(effects);
        expect(!first.empty() && first.size() < kMaxAtmosphericParticles, "bounded precipitation");
        if (first.empty()) continue;
        const auto radii = first.front().radiiAnglePhase;
        expect((radii[1] > 4 * radii[0]) == (kind == RenderAtmosphericEffectKind::Rain),
               "elongate only rain streaks");
        effects[0].seconds = 0.125F;
        expect(!std::ranges::equal(first, render(effects), sameParticle), "drops move over time");
        effects[0].seconds = 120.F;
        expect(std::ranges::equal(first, render(effects), sameParticle), "seamless precipitation wrap");
        effects[0].intensity = 0.F;
        expect(render(effects).empty(), "no residual precipitation when dry");
    }
}

void testDustClockAndBounds() {
    std::array effects{RenderAtmosphericEffect{
        .position = {1, 2, 4}, .halfExtents = {3, 0.6F, 2}, .scale = 1.8F, .seconds = 0.125F, .seed = 19,
    }};
    const auto first = render(effects);
    expect(first.size() == 72, "visible volume submits all dust motes");
    expect(std::ranges::equal(first, render(effects), sameParticle), "repeated sampling produces identical records");
    expect(std::ranges::is_sorted(first, std::greater{}, &AtmosphericParticle::viewDepth),
        "translucent instances are sorted back to front");

    const auto& volume = effects[0];
    expect(std::ranges::all_of(first, [&](const auto& mote) {
        const auto& centre = mote.centreOpacity;
        return std::abs(centre[0] - volume.position.x) <= volume.halfExtents.x &&
            std::abs(centre[1] - volume.position.y) <= volume.halfExtents.y &&
            std::abs(centre[2] - volume.position.z) <= volume.halfExtents.z &&
            centre[3] > 0.0F && centre[3] <= 1.0F;
    }), "dust centres stay inside the authored metre-space extents at any scale");

    effects[0].seconds += 120.0F;
    expect(std::ranges::equal(first, render(effects), sameParticle), "continuous preset clock loops at 120 seconds");
    effects[0].seconds += 1.0F;
    expect(!std::ranges::equal(first, render(effects), sameParticle), "dust moves with the supplied clock");
    effects[0].seconds = 0.125F;
    effects[0].seed += 1;
    expect(!std::ranges::equal(first, render(effects), sameParticle), "changing the seed changes mote placements");
}

void testFireAndBurstShapes() {
    std::array effects{RenderAtmosphericEffect{
        .kind = RenderAtmosphericEffectKind::Fire, .position = {0, 0, 2.5F}, .seconds = 7.25F, .seed = 25,
    }};
    const auto fire = render(effects);
    expect(hasShape(fire, AtmosphericParticleShape::Flame), "fire includes flame tongues");
    expect(hasShape(fire, AtmosphericParticleShape::Smoke), "fire includes a rising smoke layer");
    expect(hasShape(fire, AtmosphericParticleShape::Spark), "fire includes drifting embers");
    expect(hasShape(fire, AtmosphericParticleShape::Glow), "fire includes a soft halo");
    effects[0].seconds += 120.0F;
    expect(std::ranges::equal(fire, render(effects), sameParticle), "fire loops at the same clock boundary as dust");

    effects[0].kind = RenderAtmosphericEffectKind::EnergyBurst;
    effects[0].seconds = 0.0F;
    const auto start = render(effects);
    expect(start.size() == 1 && hasShape(start, AtmosphericParticleShape::Glow), "burst starts with its core flash");

    effects[0].seconds = 0.15F;
    const auto expansion = render(effects);
    expect(hasShape(expansion, AtmosphericParticleShape::Ring) && hasShape(expansion, AtmosphericParticleShape::Spark),
        "expansion includes a ring and outward streaks");
    expect(hasShape(expansion, AtmosphericParticleShape::Smoke), "expansion starts the residual wisps");

    effects[0].seconds = 1.03F;
    const auto fading = render(effects);
    expect(!fading.empty() && std::ranges::all_of(fading, [](const auto& part) {
        return part.colourShape[3] == static_cast<float>(AtmosphericParticleShape::Smoke);
    }), "only fading smoke remains late in the burst");

    effects[0].seconds = kAtmosphericBurstSeconds;
    expect(render(effects).empty(), "burst expires at its documented lifetime");
    effects[0].seconds = -0.02F;
    expect(render(effects).empty(), "negative burst age leaves the event pending");
}

void testInvalidInputsAndFrameBudget() {
    std::vector<RenderAtmosphericEffect> effects(kMaxAtmosphericEffects + 1);
    for (auto& effect : effects) effect.position = {0, 1, 5};
    const auto limited = render(effects);
    expect(limited.size() == kMaxAtmosphericParticles, "particle cap bounds a crowded scene");
    expect(std::ranges::is_sorted(limited, [](const auto& a, const auto& b) {
        return a.viewDepth != b.viewDepth ? a.viewDepth > b.viewDepth : a.order < b.order;
    }), "equal-depth particles keep submitted order");

    for (auto& effect : effects) effect.intensity = 0.0F;
    effects.back().intensity = 1.0F;
    expect(render(effects).empty(), "entries beyond the authored placement budget are skipped");

    constexpr auto inf = std::numeric_limits<float>::infinity();
    constexpr auto nan = std::numeric_limits<float>::quiet_NaN();
    effects = {
        {.position = {0, 0, 10}, .halfExtents = {0, nan, 0}},
        {.position = {0, 0, inf}},
        {.position = {0, 0, 10}, .tint = {nan, 1, 1}},
        {.position = {0, 0, 10}, .scale = inf},
        {.position = {0, 0, 10}, .seconds = nan},
        {.position = {0, 0, 10}, .intensity = inf},
        {.position = {0, 0, 10}, .intensity = -1},
        {.position = {0, 0, -30}},
        {.position = {800, 0, 5}},
        {.position = {0, 0, 3000}},
        {.kind = static_cast<RenderAtmosphericEffectKind>(255), .position = {0, 1, 5}},
    };
    expect(render(effects).empty(), "non-finite, disabled, out-of-frustum and unknown placements are ignored");

    effects = {{.position = visibleCamera().position, .halfExtents = {0.05F, 0.05F, 0.05F}, .scale = 8.0F}};
    expect(render(effects).empty(), "large motes fade out at close quarters");

    auto camera = visibleCamera();
    effects = {{.position = {0, 1, 5}}};
    auto reusable = render(effects, camera);
    expect(!reusable.empty(), "valid effects still render after invalid submissions");
    camera.enabled = false;
    sampleAtmosphericParticles(effects, camera, cameraProjection(camera, 1280, 800),
        cameraFrustum(cameraViewProjection(camera, 1280, 800)), reusable);
    expect(reusable.empty(), "disabling the camera clears previous instances");
}

} // namespace

int main() {
    testPrecipitation();
    testDustClockAndBounds();
    testFireAndBurstShapes();
    testInvalidInputsAndFrameBudget();
    return failures == 0 ? EXIT_SUCCESS : EXIT_FAILURE;
}
