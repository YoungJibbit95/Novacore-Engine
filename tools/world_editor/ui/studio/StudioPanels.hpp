#pragma once
#include <array>
#include <string>
#include <vector>
#include "ui/EditorPanels.hpp"
namespace novacore::editor {
struct EditorSession;
class EditorKeymap;

struct StudioWidgetProbe { std::string id; Rect logicalRect; };

struct StudioPanelState {
    std::array<char,256> search{};
    bool resetLayout=false;
    bool help=false;
    bool probe=false;
    std::vector<StudioWidgetProbe> probes;
};

void drawStudioMenu(EditorSession& editor,const EditorKeymap& keys,
                    StudioPanelState& state,bool enabled);
void drawStudioPanels(EditorSession& editor,const EditorKeymap& keys,
                      StudioPanelState& state,bool enabled,bool navigating);
} // namespace novacore::editor
