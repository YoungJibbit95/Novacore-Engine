#pragma once

#include "novacore/render/Renderer.hpp"
#include <algorithm>
#include <cmath>

namespace novacore::render::detail {
struct PostProcessPlan final {
    bool fxaa = false;
    float bloom = 0.0F;
    float threshold = 0.0F;
    float gtao = 0.0F;
    float backdropBlur = 0.0F;
};

// Resolve authored settings separately from device/format availability.
// A malformed bloom value must not suppress antialiasing or affect debug views.
[[nodiscard]] inline PostProcessPlan postProcessPlan(const RenderFrameInfo& frame) {
    if (!frame.camera3D.enabled || frame.debugView != RenderDebugView::Lit) return {};
    PostProcessPlan plan{frame.antiAliasing == RenderAntiAliasing::Fxaa};
    if (std::isfinite(frame.bloomStrength) && std::isfinite(frame.bloomThreshold)) {
        plan.bloom = std::clamp(frame.bloomStrength, 0.0F, 1.0F);
        plan.threshold = std::clamp(frame.bloomThreshold, 0.0F, 0.99F);
    }
    if (std::isfinite(frame.gtaoStrength) && std::isfinite(frame.camera3D.verticalFovDegrees) &&
        std::isfinite(frame.camera3D.nearPlane) && std::isfinite(frame.camera3D.farPlane)) {
        plan.gtao = std::clamp(frame.gtaoStrength, 0.0F, 1.0F);
    }
    if (std::isfinite(frame.menuBackdropBlur)) {
        plan.backdropBlur = std::clamp(frame.menuBackdropBlur, 0.0F, 1.0F);
    }
    return plan;
}
} // namespace novacore::render::detail
