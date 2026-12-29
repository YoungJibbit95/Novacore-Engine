#pragma once
#include "workspaces/StudioWorkspace.hpp"
#include <string_view>

namespace novacore::render { struct RenderBackendFrameStats; }
namespace novacore::editor {
class AssetBrowser;
class AssetPreview;
class CharacterPreview;
class EditorKeymap;
struct EditorSession;
struct StudioPanelState;

// Returns true only for an explicit Codex handoff request.
bool drawStudioHeader(EditorSession& editor,const EditorKeymap& keys,Workspace workspace,
    const AssetBrowser* browser,AssetPreview* preview,StudioPanelState& panels,bool enabled,bool mapEditing);
void drawStudioToolbar(EditorSession& editor,Workspace workspace,AssetPreview* preview,
    CharacterPreview& character,StudioPanelState& panels,bool enabled,bool mapEditing,
    bool* assemblies=nullptr,bool* costs=nullptr,bool* links=nullptr,bool* routes=nullptr);
void drawStudioRenderBar(StudioPanelState& panels,const render::RenderBackendFrameStats& stats,bool enabled);
void drawStudioStatus(const EditorSession& editor,Workspace workspace,std::string_view backend);
}
