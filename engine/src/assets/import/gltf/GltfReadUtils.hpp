#pragma once

#include "novacore/core/ConfigDocument.hpp"
#include <algorithm>
#include <cctype>
#include <cstdint>
#include <cstring>
#include <optional>
#include <ranges>
#include <string>
#include <string_view>
#include <unordered_set>
#include <vector>

namespace novacore::assets::detail::gltf {
// Callers retain existing accessor/chunk range checks before binary reads.
[[nodiscard]] inline std::uint32_t readU32(std::string_view bytes, std::size_t offset) {
    const auto* data = reinterpret_cast<const unsigned char*>(bytes.data() + offset);
    return static_cast<std::uint32_t>(data[0]) |
        (static_cast<std::uint32_t>(data[1]) << 8U) |
        (static_cast<std::uint32_t>(data[2]) << 16U) |
        (static_cast<std::uint32_t>(data[3]) << 24U);
}

[[nodiscard]] inline std::uint16_t readU16(std::string_view bytes, std::size_t offset) {
    const auto* data = reinterpret_cast<const unsigned char*>(bytes.data() + offset);
    return static_cast<std::uint16_t>(data[0]) |
        static_cast<std::uint16_t>(static_cast<std::uint16_t>(data[1]) << 8U);
}

[[nodiscard]] inline float readF32(std::string_view bytes, std::size_t offset) {
    float value = 0.0F;
    std::memcpy(&value, bytes.data() + offset, sizeof(float));
    return value;
}

[[nodiscard]] inline std::optional<std::size_t> sizeValue(
    const core::ConfigDocument& document,
    const std::string& key) {
    const auto value = document.intValue(key);
    if (!value.has_value() || *value < 0) {
        return std::nullopt;
    }
    return static_cast<std::size_t>(*value);
}

[[nodiscard]] inline std::vector<std::size_t> arrayIndicesFromKeys(
    const auto& keys, std::string_view keyPrefix) {
    std::unordered_set<std::size_t> uniqueIndices;

    for (const std::string_view key : keys) {
        if (!key.starts_with(keyPrefix)) {
            continue;
        }

        std::size_t cursor = keyPrefix.size();
        if (cursor >= key.size() || !std::isdigit(static_cast<unsigned char>(key[cursor]))) {
            continue;
        }

        std::size_t index = 0;
        while (cursor < key.size() && std::isdigit(static_cast<unsigned char>(key[cursor]))) {
            index = (index * 10U) + static_cast<std::size_t>(key[cursor] - '0');
            ++cursor;
        }
        uniqueIndices.insert(index);
    }

    std::vector<std::size_t> indices(uniqueIndices.begin(), uniqueIndices.end());
    std::ranges::sort(indices);
    return indices;
}

[[nodiscard]] inline std::vector<std::size_t> collectArrayIndices(
    const core::ConfigDocument& document, std::string_view prefix) {
    return arrayIndicesFromKeys(std::views::keys(document.values()), std::string(prefix) + ".");
}

[[nodiscard]] inline std::size_t countArrayEntries(
    const core::ConfigDocument& document,
    std::string_view prefix) {
    return collectArrayIndices(document, prefix).size();
}


} // namespace novacore::assets::detail::gltf
