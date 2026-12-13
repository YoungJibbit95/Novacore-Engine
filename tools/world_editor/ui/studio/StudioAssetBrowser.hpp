#pragma once
#include "assets/AssetBrowser.hpp"
#include <array>
#include <optional>
#include <string>
#include <vector>

namespace novacore::editor {
class AssetPreview;
class WorldMeshResources;
struct EditorSession;
struct StudioPanelState;
struct AssetBrowserState {
    std::array<char,256> search{};
    std::string tag,folder,category,selected,inspected;
    AssetCategoryCounts categoryCounts;
    int kind=0;
    std::string queryUsed,tagUsed,folderUsed,categoryUsed;
    int kindUsed=-1;
    std::size_t revisionUsed=0;
    std::vector<std::size_t> matches;
    bool revealSelected=false;
};
// True only on the frame a Place command successfully arms the selected mesh.
bool drawStudioAssets(const AssetBrowser& browser,AssetPreview& preview,WorldMeshResources& resources,EditorSession& editor,
                      AssetBrowserState& state,StudioPanelState& probes,bool enabled,
                      std::optional<std::string>& dragAsset,bool catalogWorkspace=false);
} // namespace novacore::editor
