#pragma once

#include "novacore/math/Types.hpp"

#include <array>
#include <cmath>
#include <cstdint>
#include <cstdlib>
#include <memory>
#include <span>
#include <string_view>
#include <vector>

namespace novacore::render {

// Immutable after publication. A new world, including edits that keep the
// object count unchanged, publishes a different field. No GPU handles here.
struct IrradianceBox final {
    math::Vec3 center{}, halfExtents{}, albedo{};
    float yawDegrees{};
};

inline constexpr std::uint32_t kLocalIrradianceMaxProbes = 196608;

// Immutable process override for a repeatable comparison including preparation.
[[nodiscard]] inline bool localIrradianceAllowed() noexcept {
    static const bool allowed = [] {
#if defined(_MSC_VER)
        std::size_t length{};
        if (getenv_s(&length, nullptr, 0, "NOVACORE_LOCAL_IRRADIANCE") || length != 2) return true;
        char value[2]{};
        return getenv_s(&length, value, sizeof(value), "NOVACORE_LOCAL_IRRADIANCE") || value[0] != '0';
#else
        const char* value = std::getenv("NOVACORE_LOCAL_IRRADIANCE");
        return !value || std::string_view(value) != "0";
#endif
    }();
    return allowed;
}

struct LocalIrradianceField final {
    std::array<float, 4> origin{}; // World metres at probe (0,0,0).
    std::array<float, 4> spacing{};
    std::array<std::uint32_t, 4> dimensions{};
    // x + nx * (y + ny * z). Each word has four UNORM8 lanes, low byte first.
    // Sky (+X,-X,+Z,-Z), sky and clearance (+Y,-Y), clearance (+X,-X,+Z,-Z),
    // then linear reflected RGB and validity. Clearance spans three grid steps.
    std::vector<std::array<std::uint32_t, 4>> probes;
};

[[nodiscard]] inline bool validLocalIrradiance(const LocalIrradianceField& field) noexcept {
    std::uint32_t count = 1;
    for (unsigned axis = 0; axis < 3; ++axis) {
        const auto n = field.dimensions[axis];
        if (n < 2 || n > kLocalIrradianceMaxProbes / count ||
            !std::isfinite(field.origin[axis]) || !std::isfinite(field.spacing[axis]) ||
            field.spacing[axis] < 0.001F || !std::isfinite(field.origin[axis] + field.spacing[axis] * (n - 1)))
            return false;
        count *= n;
    }
    return count == field.probes.size();
}

} // namespace novacore::render
