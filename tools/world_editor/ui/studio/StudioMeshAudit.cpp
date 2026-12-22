#include "ui/studio/StudioMeshAudit.hpp"
#include "ui/studio/StudioAssetBrowser.hpp"
#include "ui/studio/StudioPanels.hpp"
#include "assets/WorldMeshResources.hpp"
#include "document/EditorSession.hpp"
#include "novacore/assets/GltfDocument.hpp"
#include "imgui.h"

namespace novacore::editor {
namespace {
constexpr ImVec4 warning{1.0F,0.73F,0.35F,1.0F};

void assetLink(const std::string& id,const AssetBrowser* browser,AssetBrowserState* state) {
    const auto* record=browser?browser->find(id):nullptr;
    if (!record) {
        ImGui::TextColored(warning,"%s",browser?"Missing from catalog":"No catalog");
        ImGui::TextWrapped("%s",id.c_str());
        return;
    }
    const auto type=assets::assetKindName(record->kind);
    ImGui::TextDisabled("%.*s",static_cast<int>(type.size()),type.data());
    ImGui::TextWrapped("%s",id.c_str());
    if (state && ImGui::TextLink("Show in Assets") && revealStudioAsset(*browser,*state,id))
        ImGui::SetWindowFocus("Asset Browser");
}

void sourceTexture(const assets::GltfMeshData& mesh,const char* channel,int slot) {
    if (slot<0) return;
    if (static_cast<std::size_t>(slot)>=mesh.textures.size()) {
        ImGui::TextColored(warning,"%s / missing texture %d",channel,slot);
        return;
    }
    const auto image=mesh.textures[static_cast<std::size_t>(slot)].imageIndex;
    if (image<0 || static_cast<std::size_t>(image)>=mesh.images.size()) {
        ImGui::TextColored(warning,"%s / missing image",channel);
        return;
    }
    const auto& data=mesh.images[static_cast<std::size_t>(image)];
    ImGui::TextWrapped("%s / texture %d / image %d",channel,slot,image);
    if (!data.name.empty()) ImGui::TextWrapped("%s",data.name.c_str());
    else if (!data.uri.empty() && !data.uri.starts_with("data:")) ImGui::TextWrapped("%s",data.uri.c_str());
}

} // namespace

void drawSourceMaterials(const assets::GltfMeshData& mesh) {
    ImGui::TextDisabled("%zu materials / %zu textures",mesh.materials.size(),mesh.textures.size());
    if (mesh.materials.empty()) ImGui::TextWrapped("No materials in the imported mesh.");
    for (const auto& m:mesh.materials) {
        ImGui::Separator();
        ImGui::TextWrapped("%zu  %s",m.materialIndex,m.name.empty()?"Unnamed material":m.name.c_str());
        ImGui::TextWrapped("Roughness %.2f   /   Metal %.2f",m.roughnessFactor,m.metallicFactor);
        ImGui::TextWrapped("%s%s",m.alphaMode.c_str(),m.doubleSided?"   /   Two-sided":"");
        sourceTexture(mesh,"Base color",m.baseColorTextureIndex);
        sourceTexture(mesh,"Normal",m.normalTextureIndex);
        sourceTexture(mesh,"Metal / roughness",m.metallicRoughnessTextureIndex);
        sourceTexture(mesh,"Occlusion",m.occlusionTextureIndex);
        sourceTexture(mesh,"Emissive",m.emissiveTextureIndex);
    }
}

void drawAssetEstimate(std::uint64_t bytes) {
    if (!bytes) ImGui::TextDisabled("No catalog estimate");
    else if (bytes<1024) ImGui::TextDisabled("%llu B estimated",static_cast<unsigned long long>(bytes));
    else if (bytes<1024*1024) ImGui::TextDisabled("%.1f KiB estimated",bytes/1024.0);
    else ImGui::TextDisabled("%.1f MiB estimated",bytes/(1024.0*1024.0));
}

void drawMapBudget(const MapAssetUsage& usage) {
    const auto& totals=usage.budget();
    ImGui::TextWrapped("Map / %zu unique asset IDs",usage.size());
    if (totals.overflow) ImGui::TextColored(warning,"Estimate exceeds range");
    else drawAssetEstimate(totals.knownBytes);
    ImGui::TextWrapped("%zu priced, %zu unknown, %zu missing",totals.known,totals.unpriced,totals.missing);
    if (totals.mismatched) ImGui::TextColored(warning,"%zu type mismatches",totals.mismatched);
    ImGui::TextWrapped("Counts each mesh, surface override and catalog dependency once. "
                       "Only known catalog estimates are summed. GPU residency is unavailable.");
}

bool drawSelectInstances(EditorSession& editor,StudioPanelState& panels,const std::string& id) {
    const auto* uses=panels.mapUsage.find(id);
    if (!uses || !uses->meshInstances) return false;
    ImGui::Text("%zu %s in map",uses->meshInstances,uses->meshInstances==1?"instance":"instances");
    const bool select=ImGui::Button("Select all instances",{-1,0});
    if (panels.probe) probeStudioWidget(panels,"select-instances."+id);
    if (ImGui::IsItemHovered(ImGuiHoveredFlags_ForTooltip))
        ImGui::SetTooltip("Select matching meshes across the whole map, including texture variants.\n"
                          "Clears the hierarchy search and cancels placement. Use Focus in World to frame the active instance.");
    if (!select || !editor.selectMeshInstances(id)) return false;
    panels.search[0]='\0';
    panels.revealActiveMesh=true;
    panels.lastPressedObject.clear();
    return true;
}

void drawMeshAudit(EditorSession& editor,StudioPanelState& panels,const world::WorldObject& object,
                   const AssetBrowser* browser,AssetBrowserState* browserState,const WorldMeshResources* resources) {
    const auto* mesh=std::get_if<world::WorldMeshInstance>(&object.data);
    if (!mesh) return;
    panels.mapUsage.update(editor,browser?&browser->manifest():nullptr,browser?browser->catalogRevision():0);
    const auto& id=mesh->assetId;
    const auto* record=browser?browser->find(id):nullptr;
    ImGui::SeparatorText("Mesh asset");
    ImGui::TextWrapped("%s",id.c_str());
    if (!browser || !browser->loaded()) ImGui::TextColored(warning,"No catalog loaded");
    else if (!record) ImGui::TextColored(warning,"Missing from catalog");
    else if (record->kind!=assets::AssetKind::Mesh) ImGui::TextColored(warning,"Expected a mesh");
    else {
        const auto category=AssetBrowser::categoryPath(*record);
        ImGui::TextWrapped("%.*s",static_cast<int>(category.size()),category.data());
        if (record->cookedPath.empty()) ImGui::TextColored(warning,"No cooked file listed");
        else if (resources && !resources->localBounds(object))
            ImGui::TextColored(warning,"Map preview unavailable");
        drawAssetEstimate(record->estimatedBytes);
    }
    if (panels.probe) probeStudioWidget(panels,"mesh-audit."+id);
    drawSelectInstances(editor,panels,id);
    if (ImGui::TreeNode("Materials & textures")) {
        if (!object.textureAssetId.empty()) {
            ImGui::TextWrapped("Authored base color / %.2fx",object.textureTiling);
            assetLink(object.textureAssetId,browser,browserState);
        } else ImGui::TextDisabled("Original surface");
        if (record && !record->dependencies.empty()) {
            ImGui::SeparatorText("Catalog dependencies");
            for (std::size_t i=0;i<record->dependencies.size();++i) {
                ImGui::PushID(static_cast<int>(i));
                assetLink(record->dependencies[i],browser,browserState);
                ImGui::PopID();
            }
        }
        ImGui::SeparatorText("Source mesh");
        const auto* source=browser&&resources?resources->sourceMesh(*browser,id):nullptr;
        if (source) drawSourceMaterials(*source);
        else ImGui::TextWrapped("Source material data unavailable in the map preview.");
        ImGui::TreePop();
    }
    if (ImGui::TreeNode("Map estimates")) {
        drawMapBudget(panels.mapUsage);
        ImGui::TreePop();
    }
}
} // namespace novacore::editor
