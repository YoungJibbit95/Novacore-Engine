#pragma once

#include <algorithm>
#include <cstdint>
#include <limits>
#include <new>
#include <span>
#include <vector>

namespace novacore::render::detail {

// Empty means use the original 32-bit stream. A low-detail stream may fit
// even when its full mesh does not. Triangle lists never enable restart, so
// index 65535 is data. Keep copy sizes word-aligned without drawing padding.
[[nodiscard]] inline std::vector<std::uint16_t> compactMeshIndices(std::span<const std::uint32_t> indices) noexcept {
    if (indices.empty() || std::ranges::any_of(indices, [](std::uint32_t value) {
            return value > std::numeric_limits<std::uint16_t>::max();
        })) return {};

    std::vector<std::uint16_t> compact;
    const auto padding = indices.size() & 1U;
    if (indices.size() > compact.max_size() - padding) return {};
    // Compaction is optional. On allocation failure keep the original
    // upload path and its explicit cleanup of already allocated GPU buffers.
    try {
        compact.reserve(indices.size() + padding);
    } catch (const std::bad_alloc&) {
        return {};
    }
    for (const auto index : indices) compact.push_back(static_cast<std::uint16_t>(index));
    if (compact.size() & 1U) compact.push_back(0);
    return compact;
}

} // namespace novacore::render::detail
