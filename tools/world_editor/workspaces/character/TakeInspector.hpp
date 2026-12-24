#pragma once
#include "novacore/animation/Skeleton.hpp"

namespace novacore::editor {
class AssetBrowser;
class CharacterPreview;
struct CharacterWorkspaceState;
struct StudioPanelState;

class PoseTake;
bool drawTakeKeys(PoseTake& take,const animation::Skeleton& skeleton,const animation::LocalPose& pose,
                  int selected,CharacterWorkspaceState& state,StudioPanelState& probes);
void drawTakeInspector(CharacterPreview& preview,const AssetBrowser* browser,
                       CharacterWorkspaceState& state,StudioPanelState& probes);
} // namespace novacore::editor
