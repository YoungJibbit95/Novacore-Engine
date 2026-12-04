#pragma once

#include <algorithm>
#include <array>
#include <cmath>
#include <cstdint>
#include <optional>

namespace novacore::render::detail {

struct UiScissor final {
    std::int32_t x, y;
    std::uint32_t width, height;
};

// Draw data is validated before recording. Framebuffer dimensions are native
// Vulkan extents, whose scissor endpoints must fit signed 32-bit coordinates.
inline std::optional<UiScissor> projectUiScissor(const std::array<float, 4>& clip,
        float canvasWidth, float canvasHeight, std::uint32_t width, std::uint32_t height) {
    const float sx = static_cast<float>(width) / canvasWidth;
    const float sy = static_cast<float>(height) / canvasHeight;
    const auto left = static_cast<std::int32_t>(std::clamp(std::floor(clip[0] * sx), 0.0F, static_cast<float>(width)));
    const auto top = static_cast<std::int32_t>(std::clamp(std::floor(clip[1] * sy), 0.0F, static_cast<float>(height)));
    const auto right = static_cast<std::int32_t>(std::clamp(std::ceil((clip[0] + clip[2]) * sx), 0.0F, static_cast<float>(width)));
    const auto bottom = static_cast<std::int32_t>(std::clamp(std::ceil((clip[1] + clip[3]) * sy), 0.0F, static_cast<float>(height)));
    if (right <= left || bottom <= top) return std::nullopt;
    return UiScissor{left, top, static_cast<std::uint32_t>(right - left),
                     static_cast<std::uint32_t>(bottom - top)};
}

} // namespace novacore::render::detail
