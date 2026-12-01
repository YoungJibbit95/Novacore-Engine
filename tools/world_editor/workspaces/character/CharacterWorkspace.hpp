#pragma once
#include "workspaces/StudioWorkspace.hpp"
#include <array>
#include <string>
namespace novacore::editor {
class AssetBrowser;
class CharacterPreview;
struct StudioPanelState;
struct CharacterWorkspaceState { std::array<char,128> search{}; std::string selectedAsset; };
void drawCharacterWorkspace(Workspace workspace,const AssetBrowser* browser,CharacterPreview& preview,
    CharacterWorkspaceState& state,StudioPanelState& probes);
}
