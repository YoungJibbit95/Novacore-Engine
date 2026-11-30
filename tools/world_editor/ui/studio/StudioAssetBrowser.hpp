#pragma once
#include <array>
#include <string>

namespace novacore::editor {
class AssetBrowser;
class AssetPreview;
struct StudioPanelState;
struct AssetBrowserState {
    std::array<char,256> search{};
    std::string tag,selected;
    int kind=0;
};
void drawStudioAssets(const AssetBrowser& browser,AssetPreview& preview,
                      AssetBrowserState& state,StudioPanelState& probes,bool enabled);
} // namespace novacore::editor
