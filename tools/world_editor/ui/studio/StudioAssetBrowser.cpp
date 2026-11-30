#include "ui/studio/StudioAssetBrowser.hpp"
#include "assets/AssetBrowser.hpp"
#include "assets/AssetPreview.hpp"
#include "assets/WorldMeshResources.hpp"
#include "document/EditorSession.hpp"
#include "ui/studio/StudioPanels.hpp"
#include "imgui.h"
#include <algorithm>
#include <array>
#include <optional>

namespace novacore::editor {

void drawStudioAssets(const AssetBrowser& browser,AssetPreview& preview,WorldMeshResources& resources,EditorSession& editor,
    AssetBrowserState& state,StudioPanelState& probes,bool enabled,std::optional<std::string>& dragAsset) {
    if (ImGui::Begin("Asset Browser",nullptr,ImGuiWindowFlags_NoCollapse)) {
        ImGui::BeginDisabled(!enabled);
        const auto kinds=std::array{assets::AssetKind::Mesh,assets::AssetKind::Material,assets::AssetKind::Texture,
            assets::AssetKind::Scene,assets::AssetKind::Animation,assets::AssetKind::Audio,
            assets::AssetKind::Shader,assets::AssetKind::Data};
        ImGui::SetNextItemWidth(std::max(100.0F,ImGui::GetContentRegionAvail().x*0.36F));
        ImGui::InputTextWithHint("##asset-search","Search assets or tags...",state.search.data(),state.search.size());
        probeStudioWidget(probes,"asset-search");
        ImGui::SameLine();
        ImGui::SetNextItemWidth(100);
        const auto kindLabel=state.kind==0?std::string("All types"):
            std::string(assets::assetKindName(kinds[static_cast<std::size_t>(state.kind-1)]));
        if (ImGui::BeginCombo("##kind",kindLabel.c_str())) {
            if (ImGui::Selectable("All types",state.kind==0)) state.kind=0;
            for (std::size_t i=0;i<kinds.size();++i)
                if (ImGui::Selectable(std::string(assets::assetKindName(kinds[i])).c_str(),state.kind==static_cast<int>(i+1)))
                    state.kind=static_cast<int>(i+1);
            ImGui::EndCombo();
        }
        ImGui::SameLine();
        ImGui::SetNextItemWidth(115);
        if (ImGui::BeginCombo("##tag",state.tag.empty()?"All tags":state.tag.c_str())) {
            if (ImGui::Selectable("All tags",state.tag.empty())) state.tag.clear();
            for (const auto& tag:browser.tags())
                if (ImGui::Selectable(tag.c_str(),state.tag==tag)) state.tag=tag;
            ImGui::EndCombo();
        }
        ImGui::SameLine();
        const auto* selected=browser.find(state.selected);
        ImGui::BeginDisabled(!selected||selected->kind!=assets::AssetKind::Mesh||selected->cookedPath.empty());
        if (ImGui::Button("Preview mesh")&&selected) (void)preview.open(browser,selected->id);
        probeStudioWidget(probes,"asset-preview");
        ImGui::SameLine();
        if (ImGui::Button("Place")&&selected&&resources.arm(browser,editor,selected->id)) preview.close();
        probeStudioWidget(probes,"asset-place");
        ImGui::EndDisabled();
        const std::optional<assets::AssetKind> kind=state.kind==0?std::nullopt:
            std::optional<assets::AssetKind>{kinds[static_cast<std::size_t>(state.kind-1)]};
        const auto matches=browser.filter(state.search.data(),kind,state.tag);
        ImGui::TextDisabled("%zu / %zu assets",matches.size(),browser.records().size());
        if (ImGui::BeginChild("##asset-list",{ImGui::GetContentRegionAvail().x*0.49F,0},ImGuiChildFlags_Borders)) {
            ImGuiListClipper clip;
            clip.Begin(static_cast<int>(matches.size()));
            while (clip.Step()) for (int i=clip.DisplayStart;i<clip.DisplayEnd;++i) {
                const auto& item=browser.records()[matches[static_cast<std::size_t>(i)]];
                ImGui::PushID(item.id.c_str());
                auto name=item.id; std::replace(name.begin(),name.end(),'#','?');
                if (ImGui::Selectable(name.c_str(),item.id==state.selected)) state.selected=item.id;
                if (probes.probe) probeStudioWidget(probes,"asset."+item.id);
                // Latch a source row only after the native left-button drag
                // threshold. Application-side gesture ownership outlives
                // ImGui's active item when the pointer leaves this list.
                if (enabled&&item.kind==assets::AssetKind::Mesh&&!item.cookedPath.empty()&&
                    ImGui::IsItemActive()&&ImGui::IsMouseDragging(ImGuiMouseButton_Left)) {
                    state.selected=item.id;
                    dragAsset=item.id;
                }
                if (ImGui::IsItemHovered()) ImGui::SetTooltip("%s",item.id.c_str());
                ImGui::PopID();
            }
        }
        ImGui::EndChild();
        ImGui::SameLine();
        if (ImGui::BeginChild("##asset-details",{0,0},ImGuiChildFlags_Borders)) {
            if (const auto* item=browser.find(state.selected)) {
                ImGui::TextWrapped("%s",item->id.c_str());
                ImGui::TextDisabled("Type: %s",std::string(assets::assetKindName(item->kind)).c_str());
                const auto file=item->cookedPath.filename().u8string();
                const std::string filename(file.begin(),file.end());
                ImGui::TextWrapped("%s",filename.empty()?"No cooked file":filename.c_str());
            } else ImGui::TextWrapped("Select a catalog asset to inspect it.");
            ImGui::TextWrapped("Drag a mesh row into the viewport, or use Place. Esc cancels. Meshes are nonblocking.");
            ImGui::TextDisabled("%s | Yaw %.0f deg",editor.placement.surface?"Surface":"Grid",editor.placement.yawDegrees);
            ImGui::TextWrapped("Use the Placement menu to change mode, grid size or rotation.");
            if (editor.pendingMesh) ImGui::TextWrapped("Placement ready; select a valid target.");
            if (!resources.error().empty()) ImGui::TextWrapped("%s",resources.error().c_str());
            if (!preview.error().empty()) ImGui::TextWrapped("%s",std::string(preview.error()).c_str());
            if (preview.active()) {
                ImGui::Separator();
                ImGui::TextColored({0.70F,0.60F,0.98F,1},"Preview only - map unchanged");
                ImGui::TextWrapped("%s",std::string(preview.assetId()).c_str());
                const auto size=preview.bounds().halfExtents*2;
                ImGui::Text("Size: %.2f x %.2f x %.2f m",size.x,size.y,size.z);
                ImGui::SetNextItemWidth(-1); ImGui::SliderFloat("##yaw",&preview.yaw,-180,180,"Yaw %.0f deg");
                ImGui::SetNextItemWidth(-1); ImGui::SliderFloat("##pitch",&preview.pitch,-80,80,"Pitch %.0f deg");
                ImGui::SetNextItemWidth(-1); ImGui::SliderFloat("##zoom",&preview.zoom,0.6F,3.0F,"Distance %.2fx");
                if (ImGui::Button("Return to Map")) preview.close();
            }
        }
        ImGui::EndChild();
        ImGui::EndDisabled();
    }
    ImGui::End();
}

} // namespace novacore::editor
