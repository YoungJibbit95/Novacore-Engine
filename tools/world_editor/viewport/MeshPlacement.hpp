#pragma once
#include "novacore/render/CameraProjection.hpp"
#include <optional>

namespace novacore::editor {
// First placement tool: intersect the actual framebuffer ray with the
// construction plane Y=0 and snap X/Z. Surface snapping is a later tool.
[[nodiscard]] std::optional<math::Vec3> meshPlacementOnGrid(
    const render::RenderCamera3D& camera,unsigned width,unsigned height,
    float x,float y,float originHeight);
} // namespace novacore::editor
