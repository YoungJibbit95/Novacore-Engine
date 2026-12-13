#include "ui/studio/StudioLightingPreview.hpp"

#include "novacore/render/Renderer.hpp"

#include <array>

namespace novacore::editor {
namespace {

struct LightingProfile {
    math::Vec3 direction, key, fill, ambient, fog;
    std::array<float, 4> zenith, horizon, ground;
    float fillIntensity, ambientIntensity, discScale;
};

constexpr LightingProfile day{
    .direction = {-0.42F, 0.84F, -0.30F},
    .key = {1.90F, 1.77F, 1.57F},
    .fill = {0.72F, 0.85F, 1.05F},
    .ambient = {0.72F, 0.87F, 1.04F},
    .fog = {0.45F, 0.59F, 0.76F},
    .zenith = {0.052F, 0.22F, 0.48F, 1},
    .horizon = {0.48F, 0.65F, 0.80F, 1},
    .ground = {0.086F, 0.11F, 0.14F, 1},
    .fillIntensity = 0.24F, .ambientIntensity = 0.40F, .discScale = 1.0F
};
constexpr LightingProfile sunset{
    .direction = {0.80F, 0.14F, -0.58F},
    .key = {2.30F, 1.18F, 0.48F},
    .fill = {0.40F, 0.57F, 0.89F},
    .ambient = {0.56F, 0.55F, 0.79F},
    .fog = {0.54F, 0.33F, 0.21F},
    .zenith = {0.076F, 0.12F, 0.31F, 1},
    .horizon = {0.76F, 0.36F, 0.17F, 1},
    .ground = {0.13F, 0.068F, 0.051F, 1},
    .fillIntensity = 0.22F, .ambientIntensity = 0.29F, .discScale = 1.25F
};
constexpr LightingProfile night{
    .direction = {0.67F, 0.27F, -0.69F},
    .key = {0.18F, 0.28F, 0.48F},
    .fill = {0.21F, 0.29F, 0.48F},
    .ambient = {0.20F, 0.28F, 0.47F},
    .fog = {0.038F, 0.065F, 0.125F},
    .zenith = {0.008F, 0.017F, 0.046F, 1},
    .horizon = {0.029F, 0.057F, 0.116F, 1},
    .ground = {0.008F, 0.014F, 0.029F, 1},
    .fillIntensity = 0.16F, .ambientIntensity = 0.22F, .discScale = 0.28F
};

} // namespace

const char* studioLightingPresetLabel(StudioLightingPreset preset) {
    switch (preset) {
    case StudioLightingPreset::Scene: return "Scene";
    case StudioLightingPreset::Day: return "Day";
    case StudioLightingPreset::Sunset: return "Sunset";
    case StudioLightingPreset::Night: return "Night";
    }
    return "Scene";
}

void applyStudioLightingPreset(StudioLightingPreset preset,render::RenderWorldLighting& lights,render::RenderSky& sky) {
    const LightingProfile* profile=nullptr;
    switch (preset) {
    case StudioLightingPreset::Scene: return;
    case StudioLightingPreset::Day: profile=&day; break;
    case StudioLightingPreset::Sunset: profile=&sunset; break;
    case StudioLightingPreset::Night: profile=&night; break;
    }
    if (!profile) return;

    lights.sunDirection=profile->direction;
    lights.fillDirection={-profile->direction.x,0.36F,-profile->direction.z};
    lights.keyRadiance=profile->key;
    lights.fillRadiance=profile->fill;
    lights.ambientRadiance=profile->ambient;
    lights.fillIntensity=profile->fillIntensity;
    lights.ambientIntensity=profile->ambientIntensity;
    if (lights.heightFog.density>0) lights.heightFog.radiance=profile->fog;

    sky.zenithColor=profile->zenith;
    sky.horizonColor=profile->horizon;
    sky.groundColor=profile->ground;
    // Keep the artist's exposure and disc settings as comparison controls.
    sky.sunIntensity*=profile->discScale;
}

} // namespace novacore::editor
