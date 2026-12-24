#pragma once
#include "workspaces/StudioWorkspace.hpp"
#include "imgui.h"

namespace novacore::editor {
void applyStudioTheme();
void loadStudioFont(ImFontAtlas& atlas);
ImFont* studioHeading();
ImVec4 workspaceAccent(Workspace workspace);
void studioRibbon(Workspace workspace, float strength=1.0F);
void studioHalo(ImDrawList& draw, ImVec2 min, ImVec2 max, ImU32 color, float rounding);
} // namespace novacore::editor
