#pragma once

#include "../camera/RenderMath.hpp"

#include <algorithm>
#include <limits>

namespace novacore::render::detail {

struct MeshBounds final {
    math::Vec3 minimum{std::numeric_limits<float>::max(), std::numeric_limits<float>::max(),
                       std::numeric_limits<float>::max()};
    math::Vec3 maximum{-std::numeric_limits<float>::max(), -std::numeric_limits<float>::max(),
                       -std::numeric_limits<float>::max()};
    bool valid = false;

    void include(math::Vec3 point) {
        if (!finiteVec3(point)) {
            return;
        }
        minimum = {std::min(minimum.x, point.x), std::min(minimum.y, point.y), std::min(minimum.z, point.z)};
        maximum = {std::max(maximum.x, point.x), std::max(maximum.y, point.y), std::max(maximum.z, point.z)};
        valid = true;
    }

    [[nodiscard]] math::Vec3 center() const { return minimum * 0.5F + maximum * 0.5F; }
    [[nodiscard]] math::Vec3 halfExtents() const { return maximum * 0.5F - minimum * 0.5F; }
};

} // namespace novacore::render::detail
