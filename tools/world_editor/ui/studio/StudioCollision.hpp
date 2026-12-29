#pragma once
#include "assets/WorldMeshResources.hpp"
#include "document/CollisionFit.hpp"
#include "ui/studio/StudioPanels.hpp"
#include "imgui.h"

namespace novacore::editor {
// Return immediately on an edit. Applying a fit can invalidate every pointer
// into the current document, including the inspector's active object.
inline bool drawCollisionTools(EditorSession& editor,StudioPanelState& panels,const WorldObject& active,
                               const AssetBrowser* browser,const WorldMeshResources* resources) {
    using namespace collision;
    if (editor.projectMapSource||!browser||!resources) return false;
    const auto* parent=group::colliderModel(editor.doc,active);
    const auto& model=parent?*parent:active;
    const auto* mesh=std::get_if<world::WorldMeshInstance>(&model.data);
    if (!mesh||buildingParts(editor.doc,model)) return false;
    const auto parts=group::colliders(editor.doc,model);
    const bool linked=parts[0]||parts[1];
    if (!parent&&editor.selectionOrder().size()!=1U+bool(parts[0])+bool(parts[1])) return false;
    const auto button=[&](const char* text,const char* id) {
        const bool pressed=ImGui::Button(text);
        probeStudioWidget(panels,id);
        return pressed;
    };
    ImGui::SeparatorText("Collision bodies");
    ImGui::BeginDisabled(!buildingEditable(editor)||resources->replacement());
    const WorldObject* select=nullptr;
    if (linked) {
        if (button("Model","body-model")) select=&model;
        if (parts[0]) { ImGui::SameLine(); if (button("Edit 1","body-edit-1")) select=parts[0]; }
        if (parts[1]) { ImGui::SameLine(); if (button("Edit 2","body-edit-2")) select=parts[1]; }
    }
    std::optional<Shape> fit;
    const auto* source=resources->sourceMesh(*browser,mesh->assetId);
    if (parent) {
        const auto half=std::get<world::WorldBox>(active.data).halfExtents;
        ImGui::TextColored({1.F,.79F,.33F,1.F},"Top %.3f m   |   %.3f x %.3f m",active.position.y+half.y,2*half.x,2*half.z);
        if (button("Move body","body-move")) editor.gizmo.mode=GizmoMode::Translate;
        ImGui::SameLine();
        if (button("Resize body","body-size")) editor.gizmo.mode=GizmoMode::Scale;
        ImGui::TextWrapped("Drag the handles or enter exact values below. Delete removes this body.");
    } else {
        ImGui::BeginDisabled(!source);
        if (button(linked?"Refit box":"Fit box","body-fit")) fit=Shape::Box;
        if (ImGui::IsItemHovered()) ImGui::SetTooltip("Replace the model's collision with one box around the visible triangles.");
        ImGui::SameLine();
        if (button("Two steps","body-steps")) fit=Shape::Treads;
        if (ImGui::IsItemHovered()) ImGui::SetTooltip("Fit the upper pair of broad horizontal treads. Replaces existing bodies.");
        ImGui::SameLine();
        if (button("Rise","body-direction")) ImGui::OpenPopup("Rise");
        if (ImGui::IsItemHovered()) ImGui::SetTooltip("Split the bounds into two equal steps along a world axis.");
        if (ImGui::BeginPopup("Rise")) {
            ImGui::TextDisabled("Split bounds into two steps");
            if (ImGui::MenuItem("Rise toward +X")) fit=Shape::UpX;
            if (ImGui::MenuItem("Rise toward -X")) fit=Shape::DownX;
            if (ImGui::MenuItem("Rise toward +Z")) fit=Shape::UpZ;
            if (ImGui::MenuItem("Rise toward -Z")) fit=Shape::DownZ;
            ImGui::EndPopup();
        }
        ImGui::EndDisabled();
        if (linked) ImGui::TextWrapped("Cyan handles select individual bodies. The model moves and turns with them.");
        else if (!source) ImGui::TextDisabled("Waiting for mesh geometry.");
    }
    ImGui::EndDisabled();
    if (select) {
        editor.select(select->id);
        if (select!=&model) editor.gizmo.mode=GizmoMode::Translate;
        return true;
    }
    if (fit&&source) { collision::apply(editor,*source,*fit); return true; }
    return false;
}
} // namespace novacore::editor
