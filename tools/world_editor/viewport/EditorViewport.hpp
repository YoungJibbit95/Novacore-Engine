#pragma once
#include "novacore/world/WorldDocument.hpp"
#include <optional>

namespace novacore::render { struct RenderFrameInfo; struct RenderCamera3D; }
namespace novacore::editor {
struct EditorSession;
struct Layout;
class WorldMeshResources;

render::RenderFrameInfo frameFor(const EditorSession& editor, const render::RenderCamera3D& camera, const Layout& layout,
                                 bool legacyPanels=true,float mouseX=-1,float mouseY=-1,const WorldMeshResources* meshes=nullptr,
                                 const struct Arrangement* draft=nullptr);
void drawSelectionBounds(render::RenderFrameInfo& frame,const world::WorldObject& object,
                         math::Vec3 localCenter,math::Vec3 localHalfExtents);
bool hitAxis(EditorSession& editor, const render::RenderCamera3D& camera, const Layout& layout, float x, float y);
std::optional<world::WorldBoxHit> pick(const world::WorldDocument& document, const render::RenderCamera3D& camera,
                                     unsigned width, unsigned height, float x, float y,
                                     const WorldMeshResources* meshes=nullptr);
} // namespace novacore::editor
