#pragma once
#include "workspaces/StudioWorkspace.hpp"

namespace novacore::editor {
class CharacterPreview;
struct StudioPanelState;
void drawCharacterTimeline(Workspace workspace,CharacterPreview& preview,StudioPanelState& probes);
}
