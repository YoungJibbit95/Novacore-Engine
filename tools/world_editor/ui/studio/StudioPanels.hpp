#pragma once
#include <array>
#include <string>
#include <vector>
#include "ui/EditorPanels.hpp"
#include "project/ProjectMaps.hpp"
#include "document/BuildingSelection.hpp"
#include "assets/MapAssetUsage.hpp"
#include "ui/studio/SceneHierarchyFilter.hpp"
#include "ui/studio/StudioShading.hpp"
namespace novacore::editor {
struct EditorSession;
class EditorKeymap;
class AssetPreview;
class AssetBrowser;
class WorldMeshResources;
struct AssetBrowserState;

struct StudioWidgetProbe { std::string id; Rect logicalRect; };

struct ProjectMapPicker {
    ProjectMapList list;
    std::array<char,128> search{};
    std::string selection;
    bool requested=false;
    bool confirmDiscard=false;
};

struct StudioPanelState {
    std::array<char,256> search{};
    SceneHierarchyFilter hierarchyFilter;
    SceneKind sceneKind=SceneKind::All;
    bool selectedOnly=false;
    bool includeLinked=false;
    bool arrangeRequested=false;
    bool inspectSurface=false;
    std::uint64_t sceneGeneration=0;
    MapAssetUsage mapUsage;
    bool revealActiveMesh=false;
    std::string lastPressedObject;
    SelectionMode pressedMode=SelectionMode::Replace;
    std::uint64_t lastPressedGeneration{};
    bool frameSelectionRequested=false;
    bool resetLayout=false;
    bool help=false;
    Passage passage;
    float buildingScale=1.F;
    StudioShading shading;
    bool openRenderSettings=false;
    bool framePlayerStartRequested=false;
    bool probe=false;
    std::vector<StudioWidgetProbe> probes;
    ProjectMapPicker maps;
};

void probeStudioWidget(StudioPanelState& state,std::string id);
void drawStudioShading(StudioPanelState& state);
void drawStudioRenderControls(StudioPanelState& state,const render::RenderBackendFrameStats& stats);
void drawWorldMenus(EditorSession& editor,const EditorKeymap& keys,
                    StudioPanelState& state,bool enabled,AssetPreview* preview=nullptr);
void drawStudioPanels(EditorSession& editor,const EditorKeymap& keys,
                      StudioPanelState& state,bool enabled,bool navigating,
                      const AssetBrowser* browser=nullptr,WorldMeshResources* resources=nullptr,
                      AssetBrowserState* assets=nullptr);
} // namespace novacore::editor
