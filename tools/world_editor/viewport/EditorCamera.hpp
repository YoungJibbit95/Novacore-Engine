#pragma once

#include "novacore/render/CameraProjection.hpp"
#include "novacore/world/WorldDocument.hpp"

namespace novacore::platform { class InputSnapshot; }
namespace novacore::editor {
class EditorKeymap;
[[nodiscard]] render::RenderCamera3D initialCamera();
void moveCamera(render::RenderCamera3D& camera,const EditorKeymap& bindings,
                const platform::InputSnapshot& keys,float dt);
void focusCamera(render::RenderCamera3D& camera,const world::WorldObject& object,
                 unsigned width,unsigned height);
} // namespace novacore::editor
