#pragma once
#include "novacore/math/Types.hpp"
#include <array>
#include <cstddef>
#include <optional>
#include <string_view>

namespace novacore::editor {
struct RoomOptions {
    bool doorway=true,ceiling=false;
    float doorWidth=1.2F,doorHeight=2.2F,floorThickness=0.2F;
};
struct RoomPart {
    std::string_view name;
    math::Vec3 center,halfExtents;
};
struct RoomGeometry {
    std::array<RoomPart,8> parts{};
    std::size_t count{};
    float width{},depth{};
};
// Opposite exterior footprint corners on Y=0. Door is a real opening on
// min-Z wall. Every returned part is an exact axis-aligned blocking box.
[[nodiscard]] std::optional<RoomGeometry> roomGeometry(math::Vec3 start,math::Vec3 target,
    float height,float thickness,const RoomOptions& options);
}
