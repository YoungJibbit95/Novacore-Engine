#pragma once

namespace novacore::render {
struct RenderSky;
struct RenderWorldLighting;
}

namespace novacore::editor {

enum class StudioLightingPreset { Scene, Day, Sunset, Night };

[[nodiscard]] const char* studioLightingPresetLabel(StudioLightingPreset preset);

// Change only the light and sky sources for the current viewport frame.
void applyStudioLightingPreset(StudioLightingPreset preset,render::RenderWorldLighting& lights,render::RenderSky& sky);

} // namespace novacore::editor
