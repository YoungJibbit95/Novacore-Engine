#pragma once
#include "novacore/world/WorldDocument.hpp"
#include <array>
#include <cstddef>
#include <optional>
#include <vector>

namespace novacore::editor {
enum class GizmoMode { Select, Translate, Rotate, Scale };
struct GizmoSettings {
    GizmoMode mode=GizmoMode::Translate;
    bool local=false;
    float translationStep=0.25F,angleStep=15.0F,scaleStep=0.1F;
};
struct GizmoConstraint {
    GizmoMode mode=GizmoMode::Translate;
    unsigned axis=0,secondary=3; // axis 3 means uniform scale, secondary 3 means no plane
    bool local=false;
    math::Vec3 direction{1,0,0},secondDirection{},radial{};
    float dx{},dy{},dx2{},dy2{},units=1,increment=0.25F;
};
struct ObjectDelta {
    std::size_t index{};
    std::optional<world::WorldObject> before, after;
};
struct AxisDrag {
    world::WorldObject original;
    GizmoConstraint constraint;
    float mouseX{},mouseY{};
    // Frozen once at pointer-down. Only a group translation needs these.
    std::vector<ObjectDelta> group;
};
// Columns of the renderer's T * Ry * Rx * Rz * S orientation.
[[nodiscard]] std::array<math::Vec3,3> gizmoBasis(const world::WorldObject& object,bool local);
[[nodiscard]] math::Vec3 rotatedEuler(math::Vec3 original,unsigned axis,float degrees,bool local);
} // namespace novacore::editor
