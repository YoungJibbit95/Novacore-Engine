#pragma once
#include "workspaces/StudioWorkspace.hpp"
#include <array>
#include <string>
#include <vector>
namespace novacore::editor {
class AssetBrowser;
class CharacterPreview;
struct StudioPanelState;
struct CharacterWorkspaceState {
    std::array<char,128> search{},jointSearch{};
    std::array<char,49> takeName{};
    float turnDegrees=5;
    std::string selectedAsset;
    std::vector<std::size_t> defaultCandidates;
    std::size_t catalogRevision=0,nextCandidate=0;
    int hierarchySelection=-1;
    bool characterOverlay=true,animationOverlay=true;
    Workspace previousView=Workspace::World;
};
void drawCharacterWorkspace(Workspace workspace,const AssetBrowser* browser,CharacterPreview& preview,
    CharacterWorkspaceState& state,StudioPanelState& probes);
}
