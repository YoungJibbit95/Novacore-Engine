#include "ui/studio/StudioPanels.hpp"

#include "imgui.h"

namespace novacore::editor {

void drawStudioShading(StudioPanelState& panels) {
    const bool open = ImGui::BeginMenu("Shading");
    if (!open) {
        probeStudioWidget(panels, "shading-menu");
        return;
    }
    auto& preview = panels.shading;
    using View = render::RenderDebugView;
    if (ImGui::MenuItem("Lit", nullptr, preview.view == View::Lit)) preview.view = View::Lit;
    if (ImGui::MenuItem("Base color", nullptr, preview.view == View::BaseColor)) preview.view = View::BaseColor;
    if (ImGui::MenuItem("World normals", nullptr, preview.view == View::WorldNormals)) preview.view = View::WorldNormals;

    ImGui::BeginDisabled(preview.view != View::Lit);
    ImGui::SeparatorText("Lighting");
    ImGui::PushItemWidth(152);
    ImGui::SliderFloat("Sun azimuth offset", &preview.sunYawDegrees, -180, 180, "%.0f deg", ImGuiSliderFlags_AlwaysClamp);
    ImGui::SliderFloat("Ambient light", &preview.ambientScale, 0, 2, "%.2fx", ImGuiSliderFlags_AlwaysClamp);
    ImGui::SliderFloat("Fill light", &preview.fillScale, 0, 2, "%.2fx", ImGuiSliderFlags_AlwaysClamp);
    if (ImGui::BeginMenu("Light and highlights")) {
        ImGui::ColorEdit3("PBR sun tint", preview.sunTint.data(), ImGuiColorEditFlags_NoInputs);
        ImGui::SeparatorText("Untextured mesh highlights");
        ImGui::SliderFloat("Rim light", &preview.rimScale, 0, 4, "%.2fx", ImGuiSliderFlags_AlwaysClamp);
        ImGui::SliderFloat("Specular intensity", &preview.specularScale, 0, 4, "%.2fx", ImGuiSliderFlags_AlwaysClamp);
        ImGui::EndMenu();
    }
    ImGui::SeparatorText("Materials");
    ImGui::Checkbox("Material maps", &preview.materialMaps);
    ImGui::BeginDisabled(!preview.materialMaps);
    ImGui::SliderFloat("PBR key light", &preview.keyRadianceScale, 0, 4, "%.2fx", ImGuiSliderFlags_AlwaysClamp);
    ImGui::SetItemTooltip("Sun radiance on meshes using the textured PBR shader.");
    ImGui::EndDisabled();
    ImGui::SeparatorText("Shadows");
    ImGui::Checkbox("Directional shadow map", &preview.shadows.enabled);
    probeStudioWidget(panels, "shading-shadows");
    ImGui::BeginDisabled(!preview.shadows.enabled);
    const auto resolution = std::to_string(preview.shadows.resolution);
    if (ImGui::BeginCombo("Resolution", resolution.c_str())) {
        for (const unsigned size : {256U, 512U, 1024U, 2048U}) {
            if (ImGui::Selectable(std::to_string(size).c_str(), size == preview.shadows.resolution))
                preview.shadows.resolution = size;
        }
        ImGui::EndCombo();
    }
    ImGui::SliderFloat("Receiver distance", &preview.shadows.distance, 1, 150, "%.1f m", ImGuiSliderFlags_AlwaysClamp);
    ImGui::EndDisabled();
    ImGui::PopItemWidth();
    ImGui::EndDisabled();
    ImGui::Separator();
    if (ImGui::MenuItem("Reset preview")) preview = {};
    probeStudioWidget(panels, "shading-reset");
    ImGui::EndMenu();
}

} // namespace novacore::editor
