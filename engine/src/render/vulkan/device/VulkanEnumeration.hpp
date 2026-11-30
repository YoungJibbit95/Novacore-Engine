#pragma once

#include <cstdint>
#include <optional>
#include <vector>

namespace novacore::render::detail {

enum class EnumerationStatus { Complete, Incomplete, Failed };

// Vulkan's count/fill protocol permits the list to change between calls.
// Return only a complete snapshot; never expose a partially filled buffer.
template <typename Item, typename Query>
[[nodiscard]] std::optional<std::vector<Item>> enumerateVulkanItems(Query&& query) {
    constexpr int maxAttempts = 4;
    for (int attempt = 0; attempt < maxAttempts; ++attempt) {
        std::uint32_t count = 0;
        const auto countStatus = query(&count, nullptr);
        if (countStatus == EnumerationStatus::Failed) return std::nullopt;
        if (countStatus == EnumerationStatus::Incomplete) continue;
        if (count == 0) return std::vector<Item>{};

        std::vector<Item> items(count);
        const auto fillStatus = query(&count, items.data());
        if (fillStatus == EnumerationStatus::Failed) return std::nullopt;
        if (fillStatus == EnumerationStatus::Incomplete) continue;
        if (count > items.size()) return std::nullopt;
        items.resize(count);
        return items;
    }
    return std::nullopt;
}

} // namespace novacore::render::detail
