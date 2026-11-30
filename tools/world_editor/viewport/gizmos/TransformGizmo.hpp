#pragma once
namespace novacore::render { struct RenderCamera3D; struct RenderFrameInfo; }
namespace novacore::editor {
struct EditorSession;
struct Layout;
bool hitGizmo(EditorSession& editor,const render::RenderCamera3D& camera,const Layout& layout,float x,float y);
void updateGizmo(EditorSession& editor,const render::RenderCamera3D& camera,const Layout& layout,float x,float y);
void drawGizmo(const EditorSession& editor,const render::RenderCamera3D& camera,const Layout& layout,
    render::RenderFrameInfo& frame,float mouseX,float mouseY);
} // namespace novacore::editor
