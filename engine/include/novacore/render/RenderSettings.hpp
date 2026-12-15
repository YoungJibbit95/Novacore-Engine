#pragma once

#include <cstdint>

#define NOVACORE_RENDER_HAS_FXAA 1
#define NOVACORE_RENDER_HAS_GTAO 1

namespace novacore::render {
enum class RenderAntiAliasing : std::uint8_t { Off, Fxaa };
} // namespace novacore::render
