#pragma once

#include "novacore/math/Types.hpp"

#include <algorithm>
#include <array>
#include <cmath>
#include <cstddef>

namespace novacore::render::detail::daylight {

// Three independent column depths. The spherical shell model keeps slant
// paths finite at the horizon, unlike a plane-parallel 1 / sin(elevation).
struct AirMass final {
    float molecular;
    float aerosol;
    float ozone;
};

constexpr std::size_t columnIntervals = 128;
using ColumnTable = std::array<AirMass, columnIntervals + 1>;

// Shell distances in km, with thinner shells near the ground. Density
// integrals are relative to a vertical ray, so optical coefficients below
// describe vertical depths. The immutable table is independent of weather.
[[nodiscard]] inline ColumnTable buildColumns() noexcept {
    constexpr double radius = 6371.0;
    constexpr int shells = 96;
    std::array<double, shells> molecular{}, aerosol{}, ozone{};
    const auto altitude = [](int i) {
        const double t = static_cast<double>(i) / shells;
        return 80.0 * t * t;
    };
    for (int i = 0; i < shells; ++i) {
        const double h = 0.5 * (altitude(i) + altitude(i + 1));
        molecular[i] = std::exp(-h / 8.0);
        aerosol[i] = std::exp(-h / 1.2);
        ozone[i] = std::max(0.0, 1.0 - std::abs(h - 25.0) / 15.0);
    }
    ColumnTable table{};
    for (std::size_t k = 0; k < table.size(); ++k) {
        const double t = static_cast<double>(k) / columnIntervals;
        const double projectedRadius = radius * t * t;
        double previous = 0, rayleigh = 0, mie = 0, absorption = 0;
        for (int i = 0; i < shells; ++i) {
            const double h = altitude(i + 1);
            const double distance = std::sqrt(projectedRadius * projectedRadius + h * (2 * radius + h))
                                    - projectedRadius;
            const double path = distance - previous;
            previous = distance;
            rayleigh += molecular[i] * path;
            mie += aerosol[i] * path;
            absorption += ozone[i] * path;
        }
        table[k] = {static_cast<float>(rayleigh), static_cast<float>(mie), static_cast<float>(absorption)};
    }
    const auto overhead = table.back();
    for (auto& sample : table) {
        sample.molecular /= overhead.molecular;
        sample.aerosol /= overhead.aerosol;
        sample.ozone /= overhead.ozone;
    }
    return table;
}

[[nodiscard]] inline AirMass airMass(float sunY) noexcept {
    static const ColumnTable table = buildColumns();
    const float index = std::sqrt(std::clamp(sunY, 0.F, 1.F)) * static_cast<float>(columnIntervals);
    const auto k = std::min(static_cast<std::size_t>(index), columnIntervals - 1);
    const float t = index - static_cast<float>(k);
    const auto& a = table[k];
    const auto& b = table[k + 1];
    return {std::lerp(a.molecular, b.molecular, t), std::lerp(a.aerosol, b.aerosol, t),
            std::lerp(a.ozone, b.ozone, t)};
}

// Effective RGB samples in linear space. Aerosols are less selective
// than molecular scattering. The ozone layer absorbs mostly green here.
struct LightTransport final {
    math::Vec3 beam;
    math::Vec3 scatter;
};

[[nodiscard]] inline LightTransport transport(AirMass column, float turbidity) noexcept {
    const float aerosolDepth = (0.014F + 0.16F * turbidity) * column.aerosol;
    const auto channel = [&](float rayleigh, float mie, float ozone) {
        const float molecules = rayleigh * column.molecular;
        const float particles = mie * aerosolDepth;
        const float opticalDepth = molecules + particles + ozone * column.ozone;
        const float beam = std::exp(-opticalDepth);
        // Ozone only absorbs. A small fraction of aerosol extinction also
        // absorbs, so the scattered field cannot exceed the removed energy.
        const float albedo = (molecules + .92F * particles) / opticalDepth;
        return std::array{beam, (1.F - beam) * albedo};
    };
    const auto red = channel(.046F, .91F, .012F);
    const auto green = channel(.109F, 1.F, .033F);
    const auto blue = channel(.257F, 1.15F, .002F);
    return {{red[0], green[0], blue[0]}, {red[1], green[1], blue[1]}};
}

// Diffuse escape approximation. Each additional bounce returns at most
// 22% of the scattered field to the same column. Discard its direction
// after the first event and sum the convergent geometric series.
[[nodiscard]] inline math::Vec3 skyColumn(float elevationSine, float haze, math::Vec3 incident) noexcept {
    const auto scattered = transport(airMass(elevationSine), haze).scatter;
    const auto source = [](float light, float fraction) {
        return light * fraction / (1.F - .22F * fraction);
    };
    return {source(incident.x, scattered.x), source(incident.y, scattered.y), source(incident.z, scattered.z)};
}

} // namespace novacore::render::detail::daylight
