#pragma once

#include <array>
#include <cstddef>
#include <cstdint>
#include <optional>
#include <span>
#include <vector>

namespace novacore::render::detail {

// Linear, tightly packed R8 -> BC4 or RG8 -> BC5. Offsets include full
// blocks for the sub-4x4 tail. The caller retains the original as fallback.
struct MaterialBlocks final {
    struct Level {
        std::size_t offset;
        std::uint32_t width;
        std::uint32_t height;
    };
    std::array<Level, 32> levels{};
    std::uint32_t count = 0;
    std::vector<std::uint8_t> bytes;
};

[[nodiscard]] std::optional<MaterialBlocks> compressMaterialBlocks(
    std::span<const std::uint8_t> pixels, std::uint32_t width, std::uint32_t height,
    std::uint32_t channels, bool mips);

} // namespace novacore::render::detail
