#pragma once

#include "novacore/render/Renderer.hpp"

#include <array>
#include <cmath>
#include <numbers>

namespace novacore::editor {

// Applied once to the freshly assembled viewport frame. Preview settings never
// change the document, imported material or registered mesh.
struct StudioShading {
    render::RenderDebugView view = render::RenderDebugView::Lit;
    float sunYawDegrees = 0;
    float ambientScale = 1;
    float fillScale = 1;
    float keyRadianceScale = 1;
    float rimScale = 1;
    float specularScale = 1;
    std::array<float,3> sunTint{1,1,1};
    bool materialMaps = true;
    render::RenderDirectionalShadows shadows{};

    void apply(render::RenderFrameInfo& frame) const {
        frame.debugView = view;
        if (view != render::RenderDebugView::Lit) return;
        auto& light = frame.lighting;
        const auto sun = light.sunDirection;
        const float yaw = sunYawDegrees * std::numbers::pi_v<float> / 180;
        const float c = std::cos(yaw), s = std::sin(yaw);
        light.sunDirection = {c * sun.x + s * sun.z, sun.y, -s * sun.x + c * sun.z};
        light.ambientIntensity *= ambientScale;
        light.fillIntensity *= fillScale;
        light.rimIntensity *= rimScale;
        light.specularIntensity *= specularScale;
        light.keyRadiance = light.keyRadiance * keyRadianceScale;
        light.keyRadiance.x *= sunTint[0];
        light.keyRadiance.y *= sunTint[1];
        light.keyRadiance.z *= sunTint[2];
        frame.materialTexturesEnabled = frame.materialTexturesEnabled && materialMaps;
        frame.directionalShadows = shadows;
    }
};

} // namespace novacore::editor
