#pragma once
#include <array>
namespace novacore::editor {
struct EditorSession;
class EditorKeymap;

struct StudioPanelState {
    std::array<char,256> search{};
    bool resetLayout=false;
    bool help=false;
};

void drawStudioMenu(EditorSession& editor,const EditorKeymap& keys,
                    StudioPanelState& state,bool enabled);
void drawStudioPanels(EditorSession& editor,const EditorKeymap& keys,
                      StudioPanelState& state,bool enabled,bool navigating);
} // namespace novacore::editor
