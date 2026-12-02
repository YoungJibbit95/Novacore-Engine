#pragma once
#include "workspaces/StudioWorkspace.hpp"
#include <string_view>

namespace novacore::editor {
class AssetBrowser;
class AssetPreview;
class CharacterPreview;
class EditorKeymap;
struct EditorSession;
struct StudioPanelState;

void drawStudioHeader(EditorSession& editor,const EditorKeymap& keys,Workspace workspace,
    const AssetBrowser* browser,AssetPreview* preview,StudioPanelState& panels,bool enabled,bool mapEditing);
void drawStudioToolbar(EditorSession& editor,Workspace workspace,AssetPreview* preview,
    CharacterPreview& character,StudioPanelState& panels,bool enabled,bool mapEditing);
void drawStudioStatus(const EditorSession& editor,Workspace workspace,std::string_view backend);
}
