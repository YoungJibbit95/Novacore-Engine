#pragma once
#include "novacore/render/Renderer.hpp"
#include <optional>
#include <string_view>

namespace novacore::editor {
// The embedding project owns catalog semantics. Standalone Studio has no
// asset-specific assumptions. Resolve once per resource, outside the draw loop.
#ifdef NOVACORE_EDITOR_PROJECT_SURFACES
[[nodiscard]] render::RenderSurfaceProfile projectSurfaceProfile(std::string_view geometry,
                                                                std::string_view texture);
#else
[[nodiscard]] inline render::RenderSurfaceProfile projectSurfaceProfile(std::string_view,std::string_view) {
    return render::RenderSurfaceProfile::Standard;
}
#endif

struct SurfacePreview {
    std::optional<render::RenderSurfaceProfile> profile;
    float rain{},snow{};
    bool enabled{};
};
struct SurfaceInfo {
    render::RenderSurfaceProfile profile{};
    std::size_t materials{},normalMaps{},roughnessMaps{},occlusionMaps{};
};
} // namespace novacore::editor
