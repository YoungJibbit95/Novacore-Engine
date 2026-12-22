#pragma once
#include "novacore/world/WorldDocument.hpp"
#include <cstdint>
#include <string>

namespace novacore::assets { struct GltfMeshData; }
namespace novacore::editor {
class AssetBrowser;
class WorldMeshResources;
struct AssetBrowserState;
struct EditorSession;
struct StudioPanelState;
class MapAssetUsage;

void drawAssetEstimate(std::uint64_t bytes);
void drawSourceMaterials(const assets::GltfMeshData& mesh);
void drawMapBudget(const MapAssetUsage& usage);
bool drawSelectInstances(EditorSession& editor,StudioPanelState& panels,const std::string& id);
void drawMeshAudit(EditorSession& editor,StudioPanelState& panels,const world::WorldObject& object,
                   const AssetBrowser* browser,AssetBrowserState* browserState,const WorldMeshResources* resources);
} // namespace novacore::editor
