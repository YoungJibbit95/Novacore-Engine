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
    if (clip[2] == 0 || clip[3] == 0) return std::nullopt;
    const auto pixel = [](double logical, float canvasSize, std::uint32_t framebufferSize) {
        return std::clamp(logical * framebufferSize / canvasSize, 0.0, static_cast<double>(framebufferSize));
    };
    const double x = clip[0], y = clip[1];
    const auto left = static_cast<std::int32_t>(std::floor(pixel(x, canvasWidth, width)));
    const auto top = static_cast<std::int32_t>(std::floor(pixel(y, canvasHeight, height)));
    const auto right = static_cast<std::int32_t>(std::ceil(pixel(x + clip[2], canvasWidth, width)));
    const auto bottom = static_cast<std::int32_t>(std::ceil(pixel(y + clip[3], canvasHeight, height)));
    if (right <= left || bottom <= top) return std::nullopt;
    return UiScissor{left, top, static_cast<std::uint32_t>(right - left),
                     static_cast<std::uint32_t>(bottom - top)};
}

} // namespace novacore::render::detail
