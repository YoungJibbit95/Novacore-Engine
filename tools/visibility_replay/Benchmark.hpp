#pragma once

#include "Replay.hpp"

#include <chrono>
#include <cmath>
#include <numeric>

namespace novacore::render::replay {

// The first block preserves every authored placement and its order. Later
// blocks shift the whole scene on XZ, without duplicating mesh resources.
// A coprime stride distributes the final partial block across the source
// instead of oversampling the first group in a sorted world document.
struct Placement {
    std::size_t source;
    math::Vec3 offset;
};

inline constexpr std::array<std::size_t, 3> stressCounts{10'000, 50'000, 100'000};

[[nodiscard]] inline std::vector<Placement> placements(std::size_t sources, std::size_t count,
                                                       float spacingMeters = 1.5F) {
    if (!sources || count < sources || count > stressCounts.back())
        throw std::invalid_argument("Expected 1..100000 placements, including the complete source");
    if (!(spacingMeters > 0) || !std::isfinite(spacingMeters * std::sqrt(static_cast<float>(count))))
        throw std::invalid_argument("Invalid copy spacing");
    auto stride = std::max<std::size_t>(1, sources * 5 / 8);
    while (std::gcd(sources, stride) != 1) ++stride;
    std::vector<Placement> result;
    result.reserve(count);
    for (std::size_t block = 0; result.size() < count; ++block) {
        const auto angle = static_cast<float>(block) * 2.39996323F;
        const auto radius = spacingMeters * std::sqrt(static_cast<float>(block));
        const math::Vec3 offset{std::cos(angle) * radius, 0, std::sin(angle) * radius};
        for (std::size_t i = 0, source = 0; i < sources && result.size() < count; ++i) {
            result.push_back({source, offset});
            source = (source + (block ? stride : 1)) % sources;
        }
    }
    return result;
}

struct Measurement {
    Result counts;
    std::vector<double> milliseconds;

    [[nodiscard]] double percentile(unsigned p) const {
        if (milliseconds.empty() || !p || p > 100) throw std::invalid_argument("Invalid percentile");
        return milliseconds[(milliseconds.size() * p - 1) / 100];
    }
};

// Measure only the static mesh replay. Game-side extraction, load, route
// generation, allocations for reporting, sorting and I/O are excluded.
[[nodiscard]] inline Measurement measure(const Scene& scene, std::span<const RenderMesh3D> draws,
                                         const RenderCamera3D& camera, VkExtent2D extent,
                                         Scene::Scratch& scratch, unsigned samples = 101) {
    if (!samples || samples > 10000) throw std::invalid_argument("Invalid sample count");
    Measurement result;
    result.milliseconds.reserve(samples);
    result.counts = scene.sample(draws, camera, extent, scratch);
    using Clock = std::chrono::steady_clock;
    for (unsigned i = 0; i < samples + 3; ++i) {
        const auto start = Clock::now();
        const auto counts = scene.sample(draws, camera, extent, scratch);
        const auto elapsed = Clock::now() - start;
        if (counts != result.counts) throw std::runtime_error("Replay counts changed at a fixed camera");
        if (i >= 3) result.milliseconds.push_back(std::chrono::duration<double, std::milli>(elapsed).count());
    }
    std::ranges::sort(result.milliseconds);
    return result;
}

} // namespace novacore::render::replay
