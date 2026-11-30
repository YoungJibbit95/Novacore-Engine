#pragma once
#include <array>
#include <optional>
#include <string>

namespace novacore::editor {
class AssetBrowser;
class AssetPreview;
class WorldMeshResources;
struct EditorSession;
struct StudioPanelState;
struct AssetBrowserState {
    std::array<char,256> search{};
    std::string tag,selected;
    int kind=0;
};
void drawStudioAssets(const AssetBrowser& browser,AssetPreview& preview,WorldMeshResources& resources,EditorSession& editor,
                      AssetBrowserState& state,StudioPanelState& probes,bool enabled,
                      std::optional<std::string>& dragAsset);
} // namespace novacore::editor
