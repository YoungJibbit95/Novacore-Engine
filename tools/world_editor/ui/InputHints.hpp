#pragma once
namespace novacore::render { struct RenderFrameInfo; }
namespace novacore::editor {
class EditorKeymap;
struct Layout;
void drawInputHints(render::RenderFrameInfo& frame,const Layout& layout,
                    const EditorKeymap& bindings,bool navigating,bool help);
} // namespace novacore::editor
