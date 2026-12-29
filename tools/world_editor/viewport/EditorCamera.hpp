#pragma once

#include "novacore/render/CameraProjection.hpp"
#include "novacore/world/WorldDocument.hpp"
#include "novacore/assets/StaticWorldMesh.hpp"
#include <cstdint>
#include <optional>
#include <span>

namespace novacore::platform { class InputSnapshot; }
namespace novacore::editor {
class EditorKeymap;
struct Rect;
// Accumulated only on a framing request. Includes rotated, scaled local mesh bounds.
struct ViewExtent {
    math::Vec3 low{},high{};
    bool populated=false;
    void include(const world::WorldObject& object,const assets::StaticMeshBounds* bounds=nullptr);
    [[nodiscard]] bool frame(render::RenderCamera3D& camera,unsigned width,unsigned height,
                             const Rect& region,bool overhead) const;
};
struct CameraMemory {
    std::uint64_t generation=0;
    std::optional<render::RenderCamera3D> bookmark,previous;
    void sync(std::uint64_t current);
    bool recall(render::RenderCamera3D& camera);
    bool back(render::RenderCamera3D& camera);
};
[[nodiscard]] render::RenderCamera3D initialCamera();
[[nodiscard]] std::optional<render::RenderCamera3D> parseStudioView(std::span<const char* const> values);
[[nodiscard]] const world::WorldObject* playerStart(const world::WorldDocument& document);
[[nodiscard]] bool framePlayerStart(render::RenderCamera3D& camera,const world::WorldDocument& document);
void moveCamera(render::RenderCamera3D& camera,const EditorKeymap& bindings,
                const platform::InputSnapshot& keys,float dt);
void focusCamera(render::RenderCamera3D& camera,const world::WorldObject& object,
                 unsigned width,unsigned height,const assets::StaticMeshBounds* bounds=nullptr,
                 const Rect* region=nullptr);
} // namespace novacore::editor
