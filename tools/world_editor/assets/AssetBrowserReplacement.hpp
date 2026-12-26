#pragma once
#include "document/MeshReplacement.hpp"

namespace novacore::editor {
class AssetBrowser;
class WorldMeshResources;
struct EditorSession;

// Resolve a movement change on the existing World trial. A stale trial can
// never be applied after its catalog, document or selection was replaced.
[[nodiscard]] bool applyReviewedReplacement(WorldMeshResources& resources,const AssetBrowser& browser,
                                             EditorSession& editor,MovementChoice choice);
} // namespace novacore::editor
