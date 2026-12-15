#pragma once

#include "novacore/render/CameraProjection.hpp"
#include "novacore/world/WorldDocument.hpp"
#include "novacore/assets/StaticWorldMesh.hpp"

namespace novacore::platform { class InputSnapshot; }
namespace novacore::editor {
class EditorKeymap;
struct Rect;
[[nodiscard]] render::RenderCamera3D initialCamera();
[[nodiscard]] const world::WorldObject* playerStart(const world::WorldDocument& document);
[[nodiscard]] bool framePlayerStart(render::RenderCamera3D& camera,const world::WorldDocument& document);
void moveCamera(render::RenderCamera3D& camera,const EditorKeymap& bindings,
                const platform::InputSnapshot& keys,float dt);
void focusCamera(render::RenderCamera3D& camera,const world::WorldObject& object,
                 unsigned width,unsigned height,const assets::StaticMeshBounds* bounds=nullptr,
                 const Rect* region=nullptr);
} // namespace novacore::editor
