#include "ui/studio/StudioPanels.hpp"
#include "imgui.h"

#include <algorithm>
#include <cmath>

namespace novacore::editor {

bool studioShadingContract() {
    render::RenderFrameInfo scene;
    scene.materialTexturesEnabled = true;
    scene.lighting.sunDirection = {1, 0.7F, 0};
    scene.lighting.keyRadiance = {1, 0.5F, 0.25F};
    StudioShading shading;
    shading.sunYawDegrees = 90;
    shading.ambientScale = 0.5F;
    shading.fillScale = 2;
    shading.rimScale = 3;
    shading.specularScale = 0;
    shading.keyRadianceScale = 3;
    shading.sunTint = {1,0.5F,0};
    shading.materialMaps = false;
    shading.shadows.enabled = true;
    shading.shadows.resolution = 512;
    shading.shadows.distance = 70;
    auto preview = scene;
    shading.apply(preview);
    if (std::abs(preview.lighting.sunDirection.x) > 0.00001F ||
        std::abs(preview.lighting.sunDirection.z + 1) > 0.00001F ||
        preview.lighting.sunDirection.y != 0.7F ||
        preview.lighting.ambientIntensity != scene.lighting.ambientIntensity * 0.5F ||
        preview.lighting.fillIntensity != scene.lighting.fillIntensity * 2 ||
        preview.lighting.rimIntensity != scene.lighting.rimIntensity * 3 || preview.lighting.specularIntensity != 0 ||
        preview.lighting.keyRadiance.x != 3 || preview.lighting.keyRadiance.y != 0.75F ||
        preview.lighting.keyRadiance.z != 0 || preview.materialTexturesEnabled ||
        !preview.directionalShadows.enabled || preview.directionalShadows.resolution != 512 ||
        preview.directionalShadows.distance != 70) return false;

    shading.view = render::RenderDebugView::BaseColor;
    preview = scene;
    shading.apply(preview);
    if (preview.debugView != render::RenderDebugView::BaseColor || !preview.materialTexturesEnabled ||
        preview.directionalShadows.enabled || preview.lighting.fillIntensity != scene.lighting.fillIntensity)
        return false;

    shading = {};
    for (bool hasMaps : {false, true}) {
        scene.materialTexturesEnabled = hasMaps;
        preview = scene;
        shading.apply(preview);
        if (preview.debugView != render::RenderDebugView::Lit || preview.materialTexturesEnabled != hasMaps ||
            preview.directionalShadows.enabled || preview.lighting.sunDirection.x != 1 ||
            preview.lighting.sunDirection.y != 0.7F || preview.lighting.sunDirection.z != 0 ||
            preview.lighting.keyRadiance.y != 0.5F ||
            preview.lighting.ambientIntensity != scene.lighting.ambientIntensity ||
            preview.lighting.fillIntensity != scene.lighting.fillIntensity) return false;
    }
    return true;
}

bool studioShadingMenuContract() {
    StudioPanelState panels;
    panels.probe = true;
    auto& io = ImGui::GetIO();
    const auto frame = [&] {
        ImGui::NewFrame();
        panels.probes.clear();
        if (ImGui::BeginMainMenuBar()) {
            drawStudioShading(panels);
            ImGui::EndMainMenuBar();
        }
        ImGui::Render();
    };
    const auto click = [&](const char* id) {
        const auto item = std::ranges::find(panels.probes, id, &StudioWidgetProbe::id);
        if (item == panels.probes.end()) return false;
        const auto rect = item->logicalRect;
        io.AddMousePosEvent(rect.x + rect.w / 2, rect.y + rect.h / 2);
        frame();
        io.AddMouseButtonEvent(0, true);
        frame();
        io.AddMouseButtonEvent(0, false);
        frame();
        frame();
        return true;
    };
    frame();
    frame();
    if (!click("shading-menu") || !click("shading-shadows") || !panels.shading.shadows.enabled) return false;
    panels.shading.sunYawDegrees = 35;
    return click("shading-reset") && !panels.shading.shadows.enabled && panels.shading.sunYawDegrees == 0;
}

} // namespace novacore::editor
