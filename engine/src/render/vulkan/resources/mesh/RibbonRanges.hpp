#pragma once

#include "../../../visibility/SpatialIndexRanges.hpp"

#include <algorithm>
#include <array>
#include <cmath>
#include <cstdint>

namespace novacore::render::detail {

// Each tier stores blades in identical dispersed order. A suffix of one
// tier followed by a prefix of the next is one contiguous indexed draw.
// Every blade is present once, with no fade pass or per-frame index upload.
struct RibbonRanges final {
    static constexpr unsigned steps = 64;
    std::array<std::array<std::uint32_t, steps + 1>, 3> cuts{};

    [[nodiscard]] MeshIndexRange select(float heightPixels) const noexcept {
        // Use the blade height, not the width of the whole patch. Saturated
        // ends also allow distant neighbours to share an indirect run.
        const unsigned level = heightPixels > 16.0F ? 0 : 1;
        const float fraction = level == 0 ? (40.0F - heightPixels) / 24.0F : (16.0F - heightPixels) / 10.0F;
        const auto step = std::isfinite(heightPixels) && heightPixels >= 0.0F
            ? static_cast<unsigned>(std::clamp(fraction, 0.0F, 1.0F) * steps + 0.5F) : 0U;
        const auto tier = std::isfinite(heightPixels) && heightPixels >= 0.0F ? level : 0U;
        const auto first = cuts[tier][step];
        return {first, cuts[tier + 1][step] - first};
    }
};

} // namespace novacore::render::detail
