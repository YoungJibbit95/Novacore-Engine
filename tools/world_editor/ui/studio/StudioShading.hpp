#pragma once

#include "novacore/render/Renderer.hpp"
#include "ui/studio/StudioLightingPreview.hpp"

#include <array>

namespace novacore::editor {

// Counts describe the last submission, not renderer capability or a failure.
[[nodiscard]] const char* studioMaterialImageState(const render::RenderBackendFrameStats& stats);

enum class StudioPreviewQuality { Fast, Balanced, Detail, Custom };

// Applied once to the freshly assembled viewport frame. Preview settings never
// change the document, imported material or registered mesh.
struct StudioShading {
    render::RenderDebugView view = render::RenderDebugView::Lit;
    StudioPreviewQuality quality = StudioPreviewQuality::Balanced;
    StudioLightingPreset lightingPreset = StudioLightingPreset::Scene;
    float sunYawDegrees = 0;
    float sunElevationDegrees = 0;
    float ambientScale = 1;
    float fillScale = 1;
    float keyRadianceScale = 1;
    float rimScale = 1;
    float specularScale = 1;
    std::array<float, 3> sunTint{1, 1, 1};
    bool materialMaps = true;
    render::RenderDirectionalShadows shadows{.enabled = true};
    render::RenderSky sky{
        .enabled = true, .sunAngularRadiusDegrees = 0.6F, .sunIntensity = 3.2F,
        .hazeStrength = 0.24F, .cloudStrength = 0.55F, .solarAtmosphere = true
    };
    bool animateClouds = true;
    bool heightHaze = true;
    float hazeDensity = 0.008F;
    bool skyReflections = false;
    bool fxaa = true;
    float bloomStrength = 0;

    void setQuality(StudioPreviewQuality next);
    void advance(float dt);
    void apply(render::RenderFrameInfo& frame) const;
};

} // namespace novacore::editor
