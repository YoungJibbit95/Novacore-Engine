#include "document/EditorSession.hpp"
#include "novacore/world/WorldJson.hpp"
#include "ui/studio/StudioChrome.hpp"
#include "ui/studio/StudioPanels.hpp"

#include "imgui.h"

#include <algorithm>
#include <array>
#include <cmath>
#include <utility>

namespace novacore::editor {

bool studioLightingPreviewContract() {
    using Preset = StudioLightingPreset;
    StudioShading shading;
    render::RenderFrameInfo scene;
    scene.camera3D.enabled = true;
    scene.camera3D.position = {14, 8, 24};
    scene.camera3D.yawDegrees = 110;
    scene.camera3D.pitchDegrees = -16;
    scene.materialTexturesEnabled = true;
    scene.lighting.pointLightCount = 1;
    scene.lighting.pointLights[0].intensity = 5;

    shading.setQuality(StudioPreviewQuality::Detail);
    shading.sky.exposure = 1.28F;
    shading.sky.cloudStrength = 0.63F;
    shading.sky.cloudSeconds = 12.5F;
    shading.animateClouds = false;
    shading.hazeDensity = 0.012F;
    shading.sunYawDegrees = 10;

    const auto apply = [&](Preset preset) {
        shading.lightingPreset = preset;
        auto preview = scene;
        shading.apply(preview);
        return preview;
    };
    const auto original = apply(Preset::Scene);
    const auto day = apply(Preset::Day);
    const auto sunset = apply(Preset::Sunset);
    const auto night = apply(Preset::Night);
    for (const auto* frame : {&day, &sunset, &night}) {
        if (frame->camera3D.position.x != scene.camera3D.position.x ||
            frame->camera3D.yawDegrees != scene.camera3D.yawDegrees ||
            frame->camera3D.pitchDegrees != scene.camera3D.pitchDegrees ||
            frame->sky.exposure != original.sky.exposure || frame->sky.cloudSeconds != original.sky.cloudSeconds ||
            frame->sky.cloudStrength != original.sky.cloudStrength ||
            frame->lighting.heightFog.density != original.lighting.heightFog.density ||
            !frame->lighting.heightFog.solarScattering || !frame->sky.enabled ||
            frame->lighting.pointLightCount != 1 || frame->lighting.pointLights[0].intensity != 5 ||
            !frame->directionalShadows.enabled || frame->directionalShadows.resolution != 2048 ||
            !frame->materialTexturesEnabled || !frame->skyEnvironmentReflectionsEnabled ||
            frame->antiAliasing != original.antiAliasing || frame->bloomStrength != original.bloomStrength)
            return false;
    }

    // Same view and exposure should still produce distinct lighting and fog.
    if (day.lighting.sunDirection.y <= sunset.lighting.sunDirection.y ||
        sunset.lighting.keyRadiance.x <= sunset.lighting.keyRadiance.z ||
        sunset.lighting.heightFog.radiance.x <= sunset.lighting.heightFog.radiance.z ||
        day.sky.zenithColor[2] <= night.sky.zenithColor[2] ||
        night.lighting.keyRadiance.x >= night.lighting.keyRadiance.z ||
        night.lighting.keyRadiance.z >= day.lighting.keyRadiance.z ||
        night.lighting.heightFog.radiance.z >= day.lighting.heightFog.radiance.z) return false;

    const auto restored = apply(Preset::Scene);
    if (restored.lighting.sunDirection.x != original.lighting.sunDirection.x ||
        restored.lighting.keyRadiance.x != original.lighting.keyRadiance.x ||
        restored.sky.horizonColor != original.sky.horizonColor ||
        restored.lighting.heightFog.radiance.x != original.lighting.heightFog.radiance.x) return false;

    shading.lightingPreset = Preset::Night;
    shading.setQuality(StudioPreviewQuality::Fast);
    auto fast = scene;
    shading.apply(fast);
    if (shading.lightingPreset != Preset::Night || fast.sky.enabled ||
        fast.lighting.heightFog.density != 0 || fast.directionalShadows.enabled ||
        fast.lighting.keyRadiance.z != night.lighting.keyRadiance.z) return false;

    shading.view = render::RenderDebugView::BaseColor;
    auto inspection = scene;
    shading.apply(inspection);
    return inspection.debugView == render::RenderDebugView::BaseColor &&
        inspection.lighting.keyRadiance.z == scene.lighting.keyRadiance.z && !inspection.sky.enabled;
}

bool studioLightingButtonsContract() {
    using Preset = StudioLightingPreset;
    auto& io = ImGui::GetIO();
    io.DisplaySize = {1280, 800};
    StudioPanelState panels;
    panels.probe = true;
    panels.shading.sky.exposure = 1.35F;
    panels.shading.fxaa = false;
    EditorSession editor;
    std::string original;
    if (world::serializeWorldJson(editor.doc,original)) return false;
    const auto frame = [&] {
        ImGui::NewFrame();
        panels.probes.clear();
        drawStudioRenderBar(panels, {}, true);
        ImGui::Render();
    };
    const auto probe = [&](const char* id) {
        return std::ranges::find(panels.probes,id,&StudioWidgetProbe::id);
    };
    const auto click = [&](const char* id) {
        const auto item = probe(id);
        if (item == panels.probes.end()) return false;
        const auto rect = item->logicalRect;
        io.AddMousePosEvent(rect.x + rect.w / 2, rect.y + rect.h / 2);
        frame();
        io.AddMouseButtonEvent(0,true);
        frame();
        io.AddMouseButtonEvent(0,false);
        frame();
        frame();
        return true;
    };
    frame();
    frame();
    const auto settings = probe("render-settings");
    if (settings == panels.probes.end()) return false;
    const float row = settings->logicalRect.y;
    float right = settings->logicalRect.x + settings->logicalRect.w;
    for (const char* id : {"render-light-scene","render-light-day","render-light-sunset",
            "render-light-night","render-view","render-quality","render-reflections"}) {
        const auto item = probe(id);
        if (item == panels.probes.end()) return false;
        const auto rect = item->logicalRect;
        if (rect.x < right || rect.x + rect.w > io.DisplaySize.x || std::abs(rect.y - row) > 1)
            return false;
        right = rect.x + rect.w;
    }

    for (const auto& [id,preset] : std::array{
            std::pair{"render-light-day",Preset::Day},
            std::pair{"render-light-sunset",Preset::Sunset},
            std::pair{"render-light-night",Preset::Night},
            std::pair{"render-light-scene",Preset::Scene}}) {
        if (!click(id) || panels.shading.lightingPreset != preset ||
            panels.shading.quality != StudioPreviewQuality::Balanced ||
            panels.shading.sky.exposure != 1.35F || panels.shading.fxaa) return false;
    }

    if (!click("render-light-night") || !click("render-view") || !click("render-view-base-color") ||
        !click("render-light-day") || panels.shading.lightingPreset != Preset::Night ||
        !click("render-view") || !click("render-view-lit")) return false;

    io.DisplaySize.x = 480;
    frame();
    frame();
    const bool settingsReachable = click("render-settings") && click("render-lighting-tab") &&
        click("settings-render-light-sunset") && panels.shading.lightingPreset == Preset::Sunset &&
        panels.shading.sky.exposure == 1.35F && !panels.shading.fxaa &&
        click("render-reset") && panels.shading.lightingPreset == Preset::Scene;
    io.AddMousePosEvent(5,725);
    frame();
    io.AddMouseButtonEvent(0,true);
    frame();
    io.AddMouseButtonEvent(0,false);
    frame();
    io.DisplaySize.x = 1280;

    std::string saved;
    return settingsReachable && !world::serializeWorldJson(editor.doc,saved) && original == saved &&
        !editor.dirty && editor.revision == 0 && editor.history.empty();
}

} // namespace novacore::editor
