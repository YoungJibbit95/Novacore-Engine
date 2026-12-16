#include "DebugOverlayPass.hpp"

#if NOVACORE_HAS_VULKAN && NOVACORE_HAS_SDL3
#include "../VulkanShaderInterfaces.hpp"
#include "../device/VulkanDeviceContext.hpp"
#include "novacore/core/Log.hpp"

#include <algorithm>
#include <array>
#include <cctype>
#include <cstdint>
#include <string>

namespace novacore::render::detail {
namespace {

[[nodiscard]] std::array<std::uint8_t, 7> glyphRows(char raw) {
    const char c = static_cast<char>(std::toupper(static_cast<unsigned char>(raw)));
    switch (c) {
    case 'A': return {0x0E, 0x11, 0x11, 0x1F, 0x11, 0x11, 0x11};
    case 'B': return {0x1E, 0x11, 0x11, 0x1E, 0x11, 0x11, 0x1E};
    case 'C': return {0x0E, 0x11, 0x10, 0x10, 0x10, 0x11, 0x0E};
    case 'D': return {0x1E, 0x11, 0x11, 0x11, 0x11, 0x11, 0x1E};
    case 'E': return {0x1F, 0x10, 0x10, 0x1E, 0x10, 0x10, 0x1F};
    case 'F': return {0x1F, 0x10, 0x10, 0x1E, 0x10, 0x10, 0x10};
    case 'G': return {0x0E, 0x11, 0x10, 0x17, 0x11, 0x11, 0x0F};
    case 'H': return {0x11, 0x11, 0x11, 0x1F, 0x11, 0x11, 0x11};
    case 'I': return {0x0E, 0x04, 0x04, 0x04, 0x04, 0x04, 0x0E};
    case 'J': return {0x07, 0x02, 0x02, 0x02, 0x12, 0x12, 0x0C};
    case 'K': return {0x11, 0x12, 0x14, 0x18, 0x14, 0x12, 0x11};
    case 'L': return {0x10, 0x10, 0x10, 0x10, 0x10, 0x10, 0x1F};
    case 'M': return {0x11, 0x1B, 0x15, 0x15, 0x11, 0x11, 0x11};
    case 'N': return {0x11, 0x19, 0x15, 0x13, 0x11, 0x11, 0x11};
    case 'O': return {0x0E, 0x11, 0x11, 0x11, 0x11, 0x11, 0x0E};
    case 'P': return {0x1E, 0x11, 0x11, 0x1E, 0x10, 0x10, 0x10};
    case 'Q': return {0x0E, 0x11, 0x11, 0x11, 0x15, 0x12, 0x0D};
    case 'R': return {0x1E, 0x11, 0x11, 0x1E, 0x14, 0x12, 0x11};
    case 'S': return {0x0F, 0x10, 0x10, 0x0E, 0x01, 0x01, 0x1E};
    case 'T': return {0x1F, 0x04, 0x04, 0x04, 0x04, 0x04, 0x04};
    case 'U': return {0x11, 0x11, 0x11, 0x11, 0x11, 0x11, 0x0E};
    case 'V': return {0x11, 0x11, 0x11, 0x11, 0x11, 0x0A, 0x04};
    case 'W': return {0x11, 0x11, 0x11, 0x15, 0x15, 0x15, 0x0A};
    case 'X': return {0x11, 0x11, 0x0A, 0x04, 0x0A, 0x11, 0x11};
    case 'Y': return {0x11, 0x11, 0x0A, 0x04, 0x04, 0x04, 0x04};
    case 'Z': return {0x1F, 0x01, 0x02, 0x04, 0x08, 0x10, 0x1F};
    case '0': return {0x0E, 0x11, 0x13, 0x15, 0x19, 0x11, 0x0E};
    case '1': return {0x04, 0x0C, 0x04, 0x04, 0x04, 0x04, 0x0E};
    case '2': return {0x0E, 0x11, 0x01, 0x02, 0x04, 0x08, 0x1F};
    case '3': return {0x1E, 0x01, 0x01, 0x0E, 0x01, 0x01, 0x1E};
    case '4': return {0x02, 0x06, 0x0A, 0x12, 0x1F, 0x02, 0x02};
    case '5': return {0x1F, 0x10, 0x10, 0x1E, 0x01, 0x01, 0x1E};
    case '6': return {0x0E, 0x10, 0x10, 0x1E, 0x11, 0x11, 0x0E};
    case '7': return {0x1F, 0x01, 0x02, 0x04, 0x08, 0x08, 0x08};
    case '8': return {0x0E, 0x11, 0x11, 0x0E, 0x11, 0x11, 0x0E};
    case '9': return {0x0E, 0x11, 0x11, 0x0F, 0x01, 0x01, 0x0E};
    case ':': return {0x00, 0x04, 0x04, 0x00, 0x04, 0x04, 0x00};
    case '.': return {0x00, 0x00, 0x00, 0x00, 0x00, 0x0C, 0x0C};
    case '-': return {0x00, 0x00, 0x00, 0x1F, 0x00, 0x00, 0x00};
    case '/': return {0x01, 0x01, 0x02, 0x04, 0x08, 0x10, 0x10};
    case '>': return {0x10, 0x08, 0x04, 0x02, 0x04, 0x08, 0x10};
    case '<': return {0x01, 0x02, 0x04, 0x08, 0x04, 0x02, 0x01};
    case '+': return {0x00, 0x04, 0x04, 0x1F, 0x04, 0x04, 0x00};
    case '%': return {0x18, 0x19, 0x02, 0x04, 0x08, 0x13, 0x03};
    case '_': return {0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x1F};
    default: return {0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00};
    }
}

[[nodiscard]] UiPushConstants uiConstants(VkExtent2D extent, std::array<float, 4> rectOrLine, std::array<float, 4> color) {
    return UiPushConstants{
        {
            static_cast<float>(std::max<std::uint32_t>(extent.width, 1U)),
            static_cast<float>(std::max<std::uint32_t>(extent.height, 1U)),
        },
        {},
        rectOrLine,
        color,
    };
}

void drawUiRect(VkCommandBuffer commandBuffer, VkExtent2D extent, VkPipelineLayout layout,
                const DebugRect& rect, std::array<std::uint32_t, 2> glyphMask = {}) {
    if (rect.width <= 0.0F || rect.height <= 0.0F) {
        return;
    }
    auto constants = uiConstants(extent, {rect.x, rect.y, rect.width, rect.height}, rect.color);
    constants.glyphRows = glyphMask;
    constants.endColor = rect.endColor;
    constants.surface = static_cast<std::uint32_t>(rect.surface);
    vkCmdPushConstants(
        commandBuffer,
        layout,
        VK_SHADER_STAGE_VERTEX_BIT | VK_SHADER_STAGE_FRAGMENT_BIT,
        0,
        static_cast<std::uint32_t>(sizeof(UiPushConstants)),
        &constants);
    const auto instances = (glyphMask[0] | glyphMask[1]) != 0 ? 35U : 1U;
    vkCmdDraw(commandBuffer, 6, instances, 0, 0);
}

void drawUiLine(VkCommandBuffer commandBuffer, VkExtent2D extent, VkPipelineLayout layout,
                const DebugLine& line) {
    const auto constants = uiConstants(extent, {line.x0, line.y0, line.x1, line.y1}, line.color);
    vkCmdPushConstants(
        commandBuffer,
        layout,
        VK_SHADER_STAGE_VERTEX_BIT | VK_SHADER_STAGE_FRAGMENT_BIT,
        0,
        static_cast<std::uint32_t>(sizeof(UiPushConstants)),
        &constants);
    vkCmdDraw(commandBuffer, 2, 1, 0, 0);
}

void drawUiText(VkCommandBuffer commandBuffer, VkExtent2D extent, VkPipelineLayout layout,
                const DebugText& text) {
    const float pixel = std::max(1.0F, text.scale);
    const float step = pixel * 6.0F;
    float cursorX = text.x;

    for (const char c : text.text) {
        if (c == ' ') {
            cursorX += step;
            continue;
        }

        const auto rows = glyphRows(c);
        std::array<std::uint32_t, 2> mask{};
        for (std::size_t row = 0; row < rows.size(); ++row) {
            mask[row / 4] |= static_cast<std::uint32_t>(rows[row]) << (5 * (row % 4));
        }
        if ((mask[0] | mask[1]) != 0) {
            drawUiRect(commandBuffer, extent, layout, {cursorX, text.y, pixel, pixel, text.color}, mask);
        }
        cursorX += step;
    }
}

} // namespace

void recordDebugOverlay(VulkanDeviceContext& deviceContext, VkCommandBuffer commandBuffer,
                        VkExtent2D extent, const DebugOverlayPipelines& pipelines,
                        std::span<const DebugRect> rects, std::span<const DebugText> texts,
                        std::span<const DebugLine> lines, bool& loggedUiSubmission) {
    if (pipelines.rect != VK_NULL_HANDLE && (!rects.empty() || !texts.empty())) {
        if (!loggedUiSubmission) {
            core::logInfo(
                "render",
                "Vulkan UI draw submission active: rects=" + std::to_string(rects.size()) +
                    " texts=" + std::to_string(texts.size()) +
                    " lines=" + std::to_string(lines.size()));
            loggedUiSubmission = true;
        }

        deviceContext.beginDebugRegion(commandBuffer, "UI Rects Text", {0.84F, 0.84F, 0.18F, 1.0F});
        vkCmdBindPipeline(commandBuffer, VK_PIPELINE_BIND_POINT_GRAPHICS, pipelines.rect);
        for (const auto& rect : rects) {
            drawUiRect(commandBuffer, extent, pipelines.rectLayout, rect);
        }
        for (const auto& text : texts) {
            drawUiText(commandBuffer, extent, pipelines.rectLayout, text);
        }
        deviceContext.endDebugRegion(commandBuffer);
    }

    if (pipelines.line != VK_NULL_HANDLE && !lines.empty()) {
        deviceContext.beginDebugRegion(commandBuffer, "UI Lines", {0.90F, 0.46F, 0.28F, 1.0F});
        vkCmdBindPipeline(commandBuffer, VK_PIPELINE_BIND_POINT_GRAPHICS, pipelines.line);
        for (const auto& line : lines) {
            drawUiLine(commandBuffer, extent, pipelines.lineLayout, line);
        }
        deviceContext.endDebugRegion(commandBuffer);
    }
}

} // namespace novacore::render::detail
#endif
