#include "document/EditorSession.hpp"
#include "input/EditorKeymap.hpp"
#include "novacore/world/WorldJson.hpp"
#include "ui/studio/StudioChrome.hpp"
#include "ui/studio/StudioPanels.hpp"
#include "imgui.h"

#include <algorithm>
#include <cmath>
#include <string_view>

namespace novacore::editor {

bool studioShadingContract() {
    render::RenderBackendFrameStats stats;
    const auto state = [&] { return std::string_view(studioMaterialImageState(stats)); };
    if (state() != "Waiting") return false;
    stats.submittedFrames = 1;
    if (state() != "Inactive") return false;
    stats.lastMaterialFallbackDrawCount = 1;
    if (state() != "Fallback") return false;
    stats.lastMaterialTextureDrawCount = 2;
    if (state() != "Mixed") return false; // Both counters are active, even if they overlap.
    stats.lastMaterialFallbackDrawCount = 0;
    if (state() != "Mapped") return false;
    stats.lastMaterialTextureDrawCount = 0;
    stats.materialTexturesReady = true;
    if (state() != "Inactive") return false;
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
    shading.setQuality(StudioPreviewQuality::Fast);
    for (bool hasMaps : {false, true}) {
        scene.materialTexturesEnabled = hasMaps;
        preview = scene;
        shading.apply(preview);
        if (preview.debugView != render::RenderDebugView::Lit || preview.materialTexturesEnabled != hasMaps ||
            preview.directionalShadows.enabled || preview.sky.enabled || preview.lighting.heightFog.density != 0 ||
            preview.antiAliasing != render::RenderAntiAliasing::Off || preview.lighting.sunDirection.x != 1 ||
            preview.lighting.sunDirection.y != 0.7F || preview.lighting.sunDirection.z != 0 ||
            preview.lighting.keyRadiance.y != 0.5F ||
            preview.lighting.ambientIntensity != scene.lighting.ambientIntensity ||
            preview.lighting.fillIntensity != scene.lighting.fillIntensity) return false;
    }

    shading.setQuality(StudioPreviewQuality::Detail);
    shading.advance(0.125F);
    shading.sunElevationDegrees = -35;
    preview = scene;
    shading.apply(preview);
    if (!preview.sky.enabled || !preview.sky.solarAtmosphere || preview.sky.cloudSeconds != 0.125F ||
        !preview.skyEnvironmentReflectionsEnabled || !preview.materialTexturesEnabled ||
        preview.lighting.heightFog.density <= 0 || !preview.lighting.heightFog.solarScattering ||
        preview.antiAliasing != render::RenderAntiAliasing::Fxaa || preview.bloomStrength <= 0 ||
        !preview.directionalShadows.enabled || preview.directionalShadows.resolution != 2048 ||
        std::abs(preview.lighting.sunDirection.y) > 0.01F) return false;

    shading.animateClouds = false;
    shading.advance(1);
    shading.sky.enabled = false;
    preview = scene;
    shading.apply(preview);
    if (preview.sky.enabled || preview.sky.cloudSeconds != 0.125F ||
        preview.skyEnvironmentReflectionsEnabled || preview.lighting.heightFog.solarScattering ||
        preview.lighting.heightFog.density <= 0) return false;

    shading.sky.enabled = true;
    preview = scene;
    preview.materialTexturesEnabled = false;
    shading.apply(preview);
    if (preview.skyEnvironmentReflectionsEnabled || preview.materialTexturesEnabled) return false;

    shading.view = render::RenderDebugView::WorldNormals;
    shading.advance(1);
    preview = scene;
    shading.apply(preview);
    if (preview.debugView != render::RenderDebugView::WorldNormals || preview.sky.enabled ||
        preview.directionalShadows.enabled || preview.bloomStrength != 0 || preview.skyEnvironmentReflectionsEnabled ||
        preview.antiAliasing != render::RenderAntiAliasing::Off || shading.sky.cloudSeconds != 0.125F)
        return false;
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
    if (!click("shading-menu") || !click("shading-shadows") || panels.shading.shadows.enabled) return false;
    panels.shading.sunYawDegrees = 35;
    return click("shading-reset") && panels.shading.shadows.enabled && panels.shading.sunYawDegrees == 0;
}

bool studioRenderBarContract() {
    StudioPanelState panels;
    panels.probe = true;
    EditorSession editor;
    EditorKeymap keys;
    std::string before;
    if (world::serializeWorldJson(editor.doc, before)) return false;

    auto& io = ImGui::GetIO();
    io.DisplaySize = {1600, 800};
    bool enabled = true;
    render::RenderBackendFrameStats stats{};
    stats.submittedFrames = 1;
    stats.materialTexturesReady = true;
    stats.residentMaterialImageBytes = 12 * 1024 * 1024;
    stats.materialImageBudgetBytes = 256 * 1024 * 1024;
    stats.lastMaterialTextureDrawCount = 3;
    stats.materialImageBudgetRejectCount = 1;
    const auto frame = [&] {
        ImGui::NewFrame();
        panels.probes.clear();
        drawStudioHeader(editor, keys, Workspace::World, nullptr, nullptr, panels, enabled, enabled);
        drawStudioRenderBar(panels, stats, enabled);
        ImGui::Render();
    };
    const auto probe = [&](const char* id) {
        return std::ranges::find(panels.probes, id, &StudioWidgetProbe::id);
    };
    const auto click = [&](const char* id) {
        const auto item = probe(id);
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
    float rowY = -1;
    float right = 0;
    for (const char* id : {"render-settings", "image-residency", "render-view", "render-quality", "render-shadows", "render-sky",
            "render-haze", "render-fxaa", "render-maps", "render-reflections"}) {
        const auto item = probe(id);
        if (item == panels.probes.end()) return false;
        const auto rect = item->logicalRect;
        if (rowY < 0) rowY = rect.y;
        if (std::abs(rect.y - rowY) > 1 || rect.x < right || rect.w <= 0 || rect.h <= 0 ||
            rect.x + rect.w > io.DisplaySize.x || rect.y + rect.h > io.DisplaySize.y)
            return false;
        right = rect.x + rect.w;
    }

    // The residency popup uses the same preview setting as the render tools.
    if (!click("image-residency") || !click("residency-maps") || panels.shading.materialMaps ||
        panels.shading.quality != StudioPreviewQuality::Custom) return false;
    if (!click("residency-maps") || !panels.shading.materialMaps) return false;
    io.AddMousePosEvent(5, 725);
    frame();
    io.AddMouseButtonEvent(0, true); frame();
    io.AddMouseButtonEvent(0, false); frame();

    // Click through the normal widget path and assemble the resulting frame.
    if (!click("render-quality") || !click("render-quality-detail") ||
        panels.shading.quality != StudioPreviewQuality::Detail) return false;
    if (!click("render-shadows") || !click("render-fxaa") || panels.shading.quality != StudioPreviewQuality::Custom)
        return false;
    render::RenderFrameInfo preview;
    preview.materialTexturesEnabled = true;
    panels.shading.apply(preview);
    if (preview.directionalShadows.enabled || preview.antiAliasing != render::RenderAntiAliasing::Off ||
        !preview.skyEnvironmentReflectionsEnabled) return false;

    if (!click("render-maps") || !click("render-reflections") || !panels.shading.skyReflections) return false;
    preview = {};
    preview.materialTexturesEnabled = true;
    panels.shading.apply(preview);
    if (preview.materialTexturesEnabled || preview.skyEnvironmentReflectionsEnabled) return false;

    if (!click("render-view") || !click("render-view-base-color") ||
        panels.shading.view != render::RenderDebugView::BaseColor) return false;
    if (!click("render-sky") || !panels.shading.sky.enabled) return false;
    constexpr struct { const char* id; render::RenderDebugView view; } materialViews[] = {
        {"render-view-roughness", render::RenderDebugView::Roughness},
        {"render-view-metallic", render::RenderDebugView::Metallic},
        {"render-view-occlusion", render::RenderDebugView::Occlusion}
    };
    for (const auto& option : materialViews) {
        if (!click("render-view") || !click(option.id)) return false;
        preview = {};
        preview.materialTexturesEnabled = true;
        panels.shading.apply(preview);
        if (preview.debugView != option.view || !preview.materialTexturesEnabled || preview.sky.enabled ||
            preview.skyEnvironmentReflectionsEnabled || preview.bloomStrength != 0 ||
            preview.antiAliasing != render::RenderAntiAliasing::Off) return false;
    }
    if (!click("render-view") || !click("render-view-lit")) return false;
    if (!click("render-settings") || probe("settings-render-shadows") == panels.probes.end()) return false;
    for (const auto& widget : panels.probes)
        if (std::ranges::count(panels.probes, widget.id, &StudioWidgetProbe::id) != 1) return false;
    if (!click("render-atmosphere-tab") || !click("render-animate-clouds") ||
        panels.shading.animateClouds) return false;
    if (!click("render-reset") || panels.shading.quality != StudioPreviewQuality::Balanced ||
        !panels.shading.materialMaps || !panels.shading.shadows.enabled || !panels.shading.animateClouds) return false;
    io.AddMousePosEvent(5, 725);
    frame();
    io.AddMouseButtonEvent(0, true);
    frame();
    io.AddMouseButtonEvent(0, false);
    frame();

    const float previousWidth = io.DisplaySize.x;
    io.DisplaySize.x = 480;
    frame();
    frame();
    const auto settings = probe("render-settings");
    const auto images = probe("image-residency");
    const bool compact = settings != panels.probes.end() && images != panels.probes.end() &&
        settings->logicalRect.x + settings->logicalRect.w <= images->logicalRect.x &&
        images->logicalRect.x + images->logicalRect.w <= io.DisplaySize.x &&
        probe("render-reflections") == panels.probes.end();
    stats.lastMaterialFallbackDrawCount = 2;
    frame();
    const auto fallback = probe("image-residency");
    if (fallback == panels.probes.end() || fallback->logicalRect.x + fallback->logicalRect.w > io.DisplaySize.x ||
        !click("image-residency") || probe("residency-maps") == panels.probes.end()) return false;
    io.AddMousePosEvent(5, 725); frame();
    io.AddMouseButtonEvent(0, true); frame();
    io.AddMouseButtonEvent(0, false); frame();
    stats.submittedFrames = 0;
    frame();
    if (probe("image-residency") == panels.probes.end()) return false;
    // Scaled and narrow layouts may move the indicator into Render settings.
    for (const float scale : {1.0F, 1.5F}) {
        io.FontGlobalScale = scale;
        for (const float width : {320.0F, 480.0F, 720.0F}) {
            io.DisplaySize.x = width;
            frame(); frame();
            const auto renderSettings = probe("render-settings");
            if (renderSettings == panels.probes.end() ||
                renderSettings->logicalRect.x + renderSettings->logicalRect.w > width) return false;
            const auto indicator = probe("image-residency");
            if (indicator != panels.probes.end() &&
                (indicator->logicalRect.x < renderSettings->logicalRect.x + renderSettings->logicalRect.w ||
                 indicator->logicalRect.x + indicator->logicalRect.w > width)) return false;
        }
    }
    io.FontGlobalScale = 1.0F;
    io.DisplaySize.x = previousWidth;
    enabled = false;
    frame();
    if (!compact || !click("render-sky") || !panels.shading.sky.enabled) return false;

    std::string after;
    return !world::serializeWorldJson(editor.doc, after) && before == after &&
        !editor.dirty && editor.revision == 0 && editor.history.empty() && editor.request == FileRequest::None;
}

} // namespace novacore::editor
