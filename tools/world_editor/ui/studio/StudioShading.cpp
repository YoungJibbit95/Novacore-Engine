#include "ui/studio/StudioPanels.hpp"

#include "imgui.h"

#include <algorithm>
#include <cmath>
#include <cstdio>
#include <numbers>

namespace novacore::editor {

void StudioShading::setQuality(StudioPreviewQuality next) {
    if (next == StudioPreviewQuality::Custom) return;
    const auto previousView = view;
    const auto previousLighting = lightingPreset;
    const float clock = sky.cloudSeconds;
    *this = {};
    view = previousView;
    lightingPreset = previousLighting;
    quality = next;
    sky.cloudSeconds = clock;
    if (next == StudioPreviewQuality::Fast) {
        sky.enabled = false;
        heightHaze = false;
        fxaa = false;
        shadows.enabled = false;
    } else if (next == StudioPreviewQuality::Detail) {
        shadows.resolution = 2048;
        shadows.distance = 48;
        skyReflections = true;
        bloomStrength = 0.16F;
    }
}

void StudioShading::advance(float dt) {
    if (view == render::RenderDebugView::Lit && sky.enabled && animateClouds && dt > 0 && std::isfinite(dt))
        sky.cloudSeconds = std::fmod(sky.cloudSeconds + dt, 2048.0F);
}

void StudioShading::apply(render::RenderFrameInfo& frame) const {
    frame.debugView = view;
    if (view != render::RenderDebugView::Lit) return;

    auto& light = frame.lighting;
    frame.sky = sky;
    light.heightFog = {};
    if (heightHaze) {
        light.heightFog = {{0.48F, 0.58F, 0.70F}, hazeDensity, 1, 0.15F, 3, 0.38F};
        light.heightFog.solarScattering = sky.enabled && sky.solarAtmosphere;
    }
    applyStudioLightingPreset(lightingPreset, light, frame.sky);
    const auto sun = light.sunDirection;
    constexpr float radians = std::numbers::pi_v<float> / 180;
    const float yaw = sunYawDegrees * radians;
    const float c = std::cos(yaw);
    const float s = std::sin(yaw);
    light.sunDirection = {c * sun.x + s * sun.z, sun.y, -s * sun.x + c * sun.z};
    if (sunElevationDegrees != 0) {
        const float horizontal = std::hypot(sun.x, sun.z);
        const float length = std::hypot(horizontal, sun.y);
        if (length > 0) {
            const float altitude = std::clamp(std::atan2(sun.y, horizontal) + sunElevationDegrees * radians,
                -89.0F * radians, 89.0F * radians);
            const float leveled = length * std::cos(altitude);
            light.sunDirection = horizontal > 0
                ? math::Vec3{light.sunDirection.x * leveled / horizontal, length * std::sin(altitude),
                    light.sunDirection.z * leveled / horizontal}
                : math::Vec3{s * leveled, length * std::sin(altitude), c * leveled};
        }
    }

    light.ambientIntensity *= ambientScale;
    light.fillIntensity *= fillScale;
    light.rimIntensity *= rimScale;
    light.specularIntensity *= specularScale;
    light.keyRadiance = {light.keyRadiance.x * keyRadianceScale * sunTint[0],
        light.keyRadiance.y * keyRadianceScale * sunTint[1], light.keyRadiance.z * keyRadianceScale * sunTint[2]};

    frame.directionalShadows = shadows;
    frame.materialTexturesEnabled = frame.materialTexturesEnabled && materialMaps;
    frame.skyEnvironmentReflectionsEnabled = frame.materialTexturesEnabled && sky.enabled && skyReflections;
    frame.antiAliasing = fxaa ? render::RenderAntiAliasing::Fxaa : render::RenderAntiAliasing::Off;
    frame.bloomStrength = bloomStrength;
}

const char* studioMaterialImageState(const render::RenderBackendFrameStats& stats) {
    if (!stats.submittedFrames) return "Waiting";
    if (stats.lastMaterialFallbackDrawCount && stats.lastMaterialTextureDrawCount) return "Mixed";
    if (stats.lastMaterialFallbackDrawCount) return "Fallback";
    if (stats.lastMaterialTextureDrawCount) return "Mapped";
    return "Inactive";
}

namespace {
using View = render::RenderDebugView;
using Quality = StudioPreviewQuality;

constexpr struct ViewOption { View value; const char* label; const char* id; const char* description; } views[] = {
    {View::Lit, "Lit", "render-view-lit", "Preview the scene with the selected lighting and effects."},
    {View::BaseColor, "Base color", "render-view-base-color", "Surface color before lighting and emission."},
    {View::WorldNormals, "World normals", "render-view-normals", "World-space normals including active normal maps."},
    {View::Roughness, "Roughness", "render-view-roughness",
        "Darker surfaces are smoother. White is fully rough.\n"
        "Perceptual roughness includes the green channel and normal filtering (minimum 0.04).\n"
        "Meshes without maps use the roughness factor. Boxes appear white."},
    {View::Metallic, "Metallic", "render-view-metallic",
        "Black is nonmetallic. White is fully metallic.\n"
        "The blue channel scales the metallic factor. Without a map only the factor applies.\n"
        "Boxes appear black."},
    {View::Occlusion, "Occlusion", "render-view-occlusion",
        "Darker surfaces receive less indirect light. White means unoccluded.\n"
        "The red channel is blended with white using the material's occlusion strength.\n"
        "Surfaces without an occlusion map appear white."}
};
constexpr struct QualityOption { Quality value; const char* label; const char* id; const char* description; } qualities[] = {
    {Quality::Fast, "Fast", "render-quality-fast", "Material maps with the basic editor lighting."},
    {Quality::Balanced, "Balanced", "render-quality-balanced", "Animated sky, height haze, 1024 px shadows and FXAA."},
    {Quality::Detail, "Detail", "render-quality-detail", "2048 px shadows, sky reflections and highlight bloom."}
};

const ViewOption& viewOption(View view) {
    for (const auto& option : views) if (option.value == view) return option;
    return views[0];
}

const char* qualityLabel(Quality quality) {
    for (const auto& option : qualities) if (option.value == quality) return option.label;
    return "Custom";
}

struct Effect {
    const char* label;
    const char* id;
    const char* tooltip;
    bool& value;
    bool available = true;
};

auto effects(StudioShading& shading) {
    return std::array{
        Effect{"Shadows", "render-shadows", "Directional shadow map around the camera.", shading.shadows.enabled},
        Effect{"Sky", "render-sky", "Procedural sky with a sun disc and moving clouds.", shading.sky.enabled},
        Effect{"Haze", "render-haze", "Height haze on shaded materials.", shading.heightHaze},
        Effect{"FXAA", "render-fxaa", "Smooth world edges before the interface is drawn.", shading.fxaa},
        Effect{"Textures", "render-maps", "Use the material maps supplied by the mesh or map.", shading.materialMaps},
        Effect{"Reflections", "render-reflections", "Prefiltered sky reflections on textured materials.",
            shading.skyReflections, shading.sky.enabled && shading.materialMaps}
    };
}

void probeRenderControl(StudioPanelState& panels, const char* id, bool inSettings) {
    if (panels.probe) probeStudioWidget(panels, inSettings ? "settings-" + std::string(id) : std::string(id));
}

void viewCombo(StudioPanelState& panels, float width, bool inSettings = false) {
    auto& view = panels.shading.view;
    ImGui::SetNextItemWidth(width);
    const auto& selected = viewOption(view);
    const bool open = ImGui::BeginCombo("##render-view", selected.label);
    if (!open) {
        probeRenderControl(panels, "render-view", inSettings);
        ImGui::SetItemTooltip("%s", selected.description);
    } else {
        for (const auto& option : views) {
            if (ImGui::Selectable(option.label, view == option.value)) view = option.value;
            probeRenderControl(panels, option.id, inSettings);
            ImGui::SetItemTooltip("%s", option.description);
        }
        ImGui::EndCombo();
    }
}

void qualityCombo(StudioPanelState& panels, float width, bool inSettings = false) {
    auto& shading = panels.shading;
    ImGui::SetNextItemWidth(width);
    const bool open = ImGui::BeginCombo("##render-quality", qualityLabel(shading.quality));
    if (!open) probeRenderControl(panels, "render-quality", inSettings);
    if (open) {
        for (const auto& option : qualities) {
            if (ImGui::Selectable(option.label, shading.quality == option.value)) shading.setQuality(option.value);
            probeRenderControl(panels, option.id, inSettings);
            ImGui::SetItemTooltip("%s", option.description);
        }
        ImGui::EndCombo();
    }
    ImGui::SetItemTooltip("Preview quality");
}

constexpr struct LightingOption { StudioLightingPreset value; const char* id; const char* description; } lightingOptionsList[] = {
    {StudioLightingPreset::Scene, "render-light-scene", "Restore the viewport's original light."},
    {StudioLightingPreset::Day, "render-light-day", "Direct daylight and cool sky fill."},
    {StudioLightingPreset::Sunset, "render-light-sunset", "Warm, low-angle sun and longer shadows."},
    {StudioLightingPreset::Night, "render-light-night", "Low, cool light with a moonlit sky."}
};

float lightingPresetsWidth() {
    const auto& style = ImGui::GetStyle();
    float width = ImGui::CalcTextSize("Lighting").x;
    for (const auto& option : lightingOptionsList) {
        width += style.ItemSpacing.x + 2 * style.FramePadding.x +
            ImGui::CalcTextSize(studioLightingPresetLabel(option.value)).x;
    }
    return width;
}

void lightingPresets(StudioPanelState& panels, bool inSettings = false) {
    auto& shading = panels.shading;
    ImGui::BeginDisabled(shading.view != View::Lit);
    ImGui::AlignTextToFramePadding();
    ImGui::TextUnformatted("Lighting");
    for (const auto& option : lightingOptionsList) {
        ImGui::SameLine();
        const bool active = shading.lightingPreset == option.value;
        if (active) ImGui::PushStyleColor(ImGuiCol_Button, ImGui::GetStyleColorVec4(ImGuiCol_TabSelected));
        if (ImGui::Button(studioLightingPresetLabel(option.value))) shading.lightingPreset = option.value;
        if (active) ImGui::PopStyleColor();
        probeRenderControl(panels, option.id, inSettings);
        if (ImGui::IsItemHovered(ImGuiHoveredFlags_ForTooltip | ImGuiHoveredFlags_AllowWhenDisabled))
            ImGui::SetTooltip("%s", shading.view == View::Lit ? option.description : "Switch to Lit to preview lighting.");
    }
    ImGui::EndDisabled();
}

void effectCheckbox(StudioPanelState& panels, const Effect& effect, bool inSettings = false) {
    ImGui::BeginDisabled(!effect.available);
    if (ImGui::Checkbox(effect.label, &effect.value)) panels.shading.quality = Quality::Custom;
    probeRenderControl(panels, effect.id, inSettings);
    ImGui::EndDisabled();
    if (ImGui::IsItemHovered(ImGuiHoveredFlags_ForTooltip | ImGuiHoveredFlags_AllowWhenDisabled))
        ImGui::SetTooltip("%s", effect.available ? effect.tooltip : "Enable Sky and Textures to use reflections.");
}

void slider(StudioShading& shading, const char* label, float& value, float low, float high, const char* format) {
    if (ImGui::SliderFloat(label, &value, low, high, format, ImGuiSliderFlags_AlwaysClamp))
        shading.quality = Quality::Custom;
}

void shadowOptions(StudioPanelState& panels) {
    auto& shading = panels.shading;
    auto& shadow = shading.shadows;
    const auto resolution = std::to_string(shadow.resolution);
    ImGui::BeginDisabled(!shadow.enabled);
    if (ImGui::BeginCombo("Resolution", resolution.c_str())) {
        for (const unsigned size : {256U, 512U, 1024U, 2048U}) {
            if (ImGui::Selectable(std::to_string(size).c_str(), size == shadow.resolution)) {
                shadow.resolution = size;
                shading.quality = Quality::Custom;
            }
        }
        ImGui::EndCombo();
    }
    slider(shading, "Receiver distance", shadow.distance, 1, 150, "%.1f m");
    ImGui::SetItemTooltip("Shadow coverage around the camera. Shorter distances give finer detail.");
    ImGui::EndDisabled();
}

void lightingOptions(StudioPanelState& panels) {
    auto& shading = panels.shading;
    slider(shading, "Sun azimuth offset", shading.sunYawDegrees, -180, 180, "%.0f deg");
    slider(shading, "Sun elevation offset", shading.sunElevationDegrees, -75, 75, "%.0f deg");
    probeStudioWidget(panels, "render-sun-elevation");
    slider(shading, "Ambient light", shading.ambientScale, 0, 2, "%.2fx");
    slider(shading, "Fill light", shading.fillScale, 0, 2, "%.2fx");
    if (ImGui::ColorEdit3("Sun tint", shading.sunTint.data(), ImGuiColorEditFlags_NoInputs))
        shading.quality = Quality::Custom;
    slider(shading, "PBR key light", shading.keyRadianceScale, 0, 4, "%.2fx");
    ImGui::SeparatorText("Untextured mesh highlights");
    slider(shading, "Rim light", shading.rimScale, 0, 4, "%.2fx");
    slider(shading, "Specular intensity", shading.specularScale, 0, 4, "%.2fx");
}

void atmosphereOptions(StudioPanelState& panels) {
    auto& shading = panels.shading;
    ImGui::BeginDisabled(!shading.sky.enabled);
    if (ImGui::Checkbox("Animate clouds", &shading.animateClouds)) shading.quality = Quality::Custom;
    probeStudioWidget(panels, "render-animate-clouds");
    slider(shading, "Cloud coverage", shading.sky.cloudStrength, 0, 1, "%.2f");
    slider(shading, "Sky haze", shading.sky.hazeStrength, 0, 1, "%.2f");
    slider(shading, "Sky exposure", shading.sky.exposure, 0.1F, 2.5F, "%.2fx");
    slider(shading, "Sun disc intensity", shading.sky.sunIntensity, 0, 8, "%.2f");
    slider(shading, "Sun disc radius", shading.sky.sunAngularRadiusDegrees, 0.05F, 4, "%.2f deg");
    ImGui::EndDisabled();
    ImGui::BeginDisabled(!shading.heightHaze);
    slider(shading, "Height haze density", shading.hazeDensity, 0, 0.06F, "%.3f");
    ImGui::EndDisabled();
    slider(shading, "Highlight bloom", shading.bloomStrength, 0, 0.6F, "%.2f");
}

void imageResidency(StudioPanelState& panels, const render::RenderBackendFrameStats& stats, bool inSettings = false) {
    constexpr double mib = 1024.0 * 1024.0;
    char label[128];
    if (inSettings)
        std::snprintf(label, sizeof(label), "Image details###image-residency");
    else if (!stats.submittedFrames)
        std::snprintf(label, sizeof(label), "Images: Waiting###image-residency");
    else
        std::snprintf(label, sizeof(label), "Images: %s %.1f/%.1f MiB###image-residency", studioMaterialImageState(stats),
            static_cast<double>(stats.residentMaterialImageBytes) / mib,
            static_cast<double>(stats.materialImageBudgetBytes) / mib);
    if (ImGui::Button(label)) ImGui::OpenPopup("##image-residency-detail");
    probeStudioWidget(panels, inSettings ? "settings-image-residency" : "image-residency");
    ImGui::SetItemTooltip("Material image residency and controls");
    const auto viewportSize = ImGui::GetMainViewport()->Size;
    const float width = std::max(1.0F, std::min(ImGui::GetFontSize() * 25, viewportSize.x - 12));
    ImGui::SetNextWindowSizeConstraints({width, 0}, {width, viewportSize.y * 0.72F});
    if (ImGui::BeginPopup("##image-residency-detail")) {
        ImGui::TextWrapped("Material images: %s", studioMaterialImageState(stats));
        if (stats.submittedFrames) {
            if (const auto limit = stats.materialImageBudgetBytes) {
                const auto used = stats.residentMaterialImageBytes;
                const auto available = limit > used ? limit - used : 0;
                const double fraction = static_cast<double>(used) / static_cast<double>(limit);
                std::snprintf(label, sizeof(label), "%.1f%% used  /  %.1f MiB free",
                    fraction * 100.0, static_cast<double>(available) / mib);
                ImGui::ProgressBar(static_cast<float>(std::min(fraction, 1.0)), {-1, 0}, "");
                ImGui::TextWrapped("%s", label);
            }
            ImGui::TextWrapped("Resident bytes: %llu", static_cast<unsigned long long>(stats.residentMaterialImageBytes));
            ImGui::TextWrapped("Limit bytes: %llu", static_cast<unsigned long long>(stats.materialImageBudgetBytes));
            ImGui::TextWrapped("Resident images: %zu", stats.residentMaterialImageCount);
            if (stats.residentReducedMaterialImageCount)
                ImGui::TextWrapped("One mip lower: %zu images", stats.residentReducedMaterialImageCount);
            ImGui::TextWrapped("Mapped draws: %zu", stats.lastMaterialTextureDrawCount);
            ImGui::TextWrapped("Fallback draws: %zu", stats.lastMaterialFallbackDrawCount);
            ImGui::TextWrapped("Budget rejections since startup: %llu",
                static_cast<unsigned long long>(stats.materialImageBudgetRejectCount));
            ImGui::TextWrapped("Mapped and fallback counts can overlap. Fallback includes draws without maps.");
            ImGui::TextWrapped("Allocation includes shared material images and optional sky environment images. "
                "Rejections are cumulative and do not necessarily indicate current pressure.");
        } else ImGui::TextWrapped("Waiting for the first renderer submission.");
        ImGui::Separator();
        ImGui::BeginDisabled(panels.shading.view != View::Lit);
        if (ImGui::Checkbox("Material maps", &panels.shading.materialMaps))
            panels.shading.quality = Quality::Custom;
        probeStudioWidget(panels, "residency-maps");
        ImGui::EndDisabled();
        ImGui::TextWrapped("Lit preview only; does not change the map.");
        ImGui::EndPopup();
    }
}

void renderStatus(const render::RenderBackendFrameStats& stats) {
    if (!stats.submittedFrames) {
        ImGui::TextDisabled("Waiting for the first Vulkan submission");
        return;
    }
    ImGui::TextUnformatted("Latest Vulkan submission");
    ImGui::Separator();
    ImGui::Text("Sky: %s", stats.lastSkyDrawCount ? "Drawn" : "Inactive");
    if (stats.directionalShadowsReady) {
        ImGui::Text("Shadows: %u px, %zu caster draws", stats.directionalShadowResolution,
            stats.lastDirectionalShadowCasterDrawCount);
    } else {
        ImGui::TextUnformatted("Shadows: Inactive");
    }
    ImGui::Text("FXAA: %s", stats.fxaaActive ? "Active" :
        stats.fxaaRequested ? (stats.fxaaSupported ? "Inactive" : "Unsupported") : "Off");
    ImGui::Text("Material maps: %zu draws, %zu fallbacks", stats.lastMaterialTextureDrawCount,
        stats.lastMaterialFallbackDrawCount);
    ImGui::Text("Sky reflections: %zu draws", stats.lastSkyEnvironmentDrawCount);
#if defined(NOVACORE_RENDER_HAS_MATERIAL_ANISOTROPY)
    ImGui::Text("Anisotropic filtering: %gx enabled / %gx supported",
        stats.materialAnisotropyEnabled, stats.materialAnisotropySupported);
    ImGui::Text("Anisotropic material draws: %zu", stats.lastMaterialAnisotropicDrawCount);
#endif
    constexpr double mib = 1024 * 1024;
    ImGui::Text("Material images: %zu resident, %.1f / %.0f MiB", stats.residentMaterialImageCount,
        static_cast<double>(stats.residentMaterialImageBytes) / mib,
        static_cast<double>(stats.materialImageBudgetBytes) / mib);
    ImGui::Text("Image budget rejections: %llu", static_cast<unsigned long long>(stats.materialImageBudgetRejectCount));
}

void renderSettings(StudioPanelState& panels, const render::RenderBackendFrameStats& stats, float viewWidth, float qualityWidth) {
    auto& shading = panels.shading;
    viewCombo(panels, viewWidth, true);
    ImGui::SameLine();
    qualityCombo(panels, qualityWidth, true);
    ImGui::SameLine();
    if (ImGui::Button("Reset preview")) shading = {};
    probeStudioWidget(panels, "render-reset");

    ImGui::TextDisabled("Viewport preview only");
    imageResidency(panels, stats, true);
    if (ImGui::BeginTabBar("##render-settings-sections")) {
        if (ImGui::BeginTabItem("Effects")) {
            ImGui::BeginDisabled(shading.view != View::Lit);
            for (const auto& effect : effects(shading)) effectCheckbox(panels, effect, true);
            ImGui::EndDisabled();
            ImGui::EndTabItem();
        }
        const bool lightingOpen = ImGui::BeginTabItem("Lighting");
        probeStudioWidget(panels, "render-lighting-tab");
        if (lightingOpen) {
            lightingPresets(panels, true);
            ImGui::Separator();
            ImGui::BeginDisabled(shading.view != View::Lit);
            ImGui::PushItemWidth(-ImGui::GetContentRegionAvail().x * 0.46F);
            lightingOptions(panels);
            ImGui::PopItemWidth();
            ImGui::EndDisabled();
            ImGui::EndTabItem();
        }
        const bool atmosphereOpen = ImGui::BeginTabItem("Atmosphere");
        probeStudioWidget(panels, "render-atmosphere-tab");
        if (atmosphereOpen) {
            ImGui::BeginDisabled(shading.view != View::Lit);
            ImGui::PushItemWidth(-ImGui::GetContentRegionAvail().x * 0.46F);
            atmosphereOptions(panels);
            ImGui::PopItemWidth();
            ImGui::EndDisabled();
            ImGui::EndTabItem();
        }
        if (ImGui::BeginTabItem("Shadows")) {
            ImGui::BeginDisabled(shading.view != View::Lit);
            ImGui::PushItemWidth(-ImGui::GetContentRegionAvail().x * 0.46F);
            shadowOptions(panels);
            ImGui::PopItemWidth();
            ImGui::EndDisabled();
            ImGui::EndTabItem();
        }
        if (ImGui::BeginTabItem("Status")) {
            renderStatus(stats);
            ImGui::EndTabItem();
        }
        ImGui::EndTabBar();
    }
}

} // namespace

void drawStudioRenderControls(StudioPanelState& panels, const render::RenderBackendFrameStats& stats) {
    const auto& style = ImGui::GetStyle();
    const float gap = style.ItemSpacing.x;
    const float viewWidth = ImGui::CalcTextSize("World normals").x + 2 * style.FramePadding.x + ImGui::GetFrameHeight();
    const float qualityWidth = ImGui::CalcTextSize("Balanced").x + 2 * style.FramePadding.x + ImGui::GetFrameHeight();
    const float available = ImGui::GetContentRegionAvail().x;
    const float settingsWidth = ImGui::CalcTextSize("Render settings").x + 2 * style.FramePadding.x;
    constexpr double mib = 1024.0 * 1024.0;
    char imageLabel[128];
    if (!stats.submittedFrames) std::snprintf(imageLabel, sizeof(imageLabel), "Images: Waiting");
    else std::snprintf(imageLabel, sizeof(imageLabel), "Images: %s %.1f/%.1f MiB", studioMaterialImageState(stats),
        static_cast<double>(stats.residentMaterialImageBytes) / mib,
        static_cast<double>(stats.materialImageBudgetBytes) / mib);
    const float imageWidth = ImGui::CalcTextSize(imageLabel).x + 2 * style.FramePadding.x;
    const float lightWidth = 2 * gap + lightingPresetsWidth();
    float fullRowWidth = settingsWidth + lightWidth + viewWidth + qualityWidth + 2 * gap;
    for (const auto& effect : effects(panels.shading))
        fullRowWidth += gap + ImGui::GetFrameHeight() + style.ItemInnerSpacing.x + ImGui::CalcTextSize(effect.label).x;
    // Keep the existing complete render toolbar when adding this control would displace it.
    const bool preserveFullRow = available >= fullRowWidth && available < fullRowWidth + gap + imageWidth;
    const bool showImages = !preserveFullRow && available >= settingsWidth + gap + imageWidth;
    const float baseWidth = settingsWidth + (showImages ? gap + imageWidth : 0);
    const bool showLighting = available >= baseWidth + lightWidth;
    const float selectorsWidth = baseWidth + (showLighting ? lightWidth : 0) + viewWidth + qualityWidth + 2 * gap;
    float effectsWidth = selectorsWidth;
    for (const auto& effect : effects(panels.shading)) {
        effectsWidth += gap + ImGui::GetFrameHeight() + style.ItemInnerSpacing.x + ImGui::CalcTextSize(effect.label).x;
    }

    ImGui::PushStyleColor(ImGuiCol_Button, ImGui::GetStyleColorVec4(ImGuiCol_TabSelected));
    if (ImGui::Button("Render settings")) panels.openRenderSettings = true;
    ImGui::PopStyleColor();
    probeStudioWidget(panels, "render-settings");

    if (showImages) {
        ImGui::SameLine();
        imageResidency(panels, stats);
    }

    if (showLighting) {
        ImGui::SameLine(0, 2 * gap);
        lightingPresets(panels);
    }

    if (available >= selectorsWidth) {
        ImGui::SameLine();
        viewCombo(panels, viewWidth);
        ImGui::SameLine();
        qualityCombo(panels, qualityWidth);
    }
    if (available >= effectsWidth) {
        ImGui::BeginDisabled(panels.shading.view != View::Lit);
        for (const auto& effect : effects(panels.shading)) {
            ImGui::SameLine();
            effectCheckbox(panels, effect);
        }
        ImGui::EndDisabled();
    }

    if (panels.openRenderSettings) {
        ImGui::OpenPopup("##render-settings");
        panels.openRenderSettings = false;
    }
    const auto viewportSize = ImGui::GetMainViewport()->Size;
    const float width = std::min(ImGui::GetFontSize() * 29, viewportSize.x - 12);
    ImGui::SetNextWindowSizeConstraints({width, 0}, {width, viewportSize.y * 0.72F});
    if (ImGui::BeginPopup("##render-settings")) {
        renderSettings(panels, stats, viewWidth, qualityWidth);
        ImGui::EndPopup();
    }
}

void drawStudioShading(StudioPanelState& panels) {
    if (!ImGui::BeginMenu("Shading")) {
        probeStudioWidget(panels, "shading-menu");
        return;
    }
    auto& shading = panels.shading;
    for (const auto& option : views) {
        if (ImGui::MenuItem(option.label, nullptr, shading.view == option.value)) shading.view = option.value;
        ImGui::SetItemTooltip("%s", option.description);
    }
    ImGui::Separator();
    ImGui::BeginDisabled(shading.view != View::Lit);
    if (ImGui::Checkbox("Directional shadow map", &shading.shadows.enabled)) shading.quality = Quality::Custom;
    probeStudioWidget(panels, "shading-shadows");
    ImGui::EndDisabled();
    if (ImGui::MenuItem("Render settings...")) panels.openRenderSettings = true;
    if (ImGui::MenuItem("Reset preview")) shading = {};
    probeStudioWidget(panels, "shading-reset");
    ImGui::EndMenu();
}

} // namespace novacore::editor
