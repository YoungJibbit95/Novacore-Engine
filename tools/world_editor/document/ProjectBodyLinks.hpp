#pragma once
#include "document/BodyLinks.hpp"
#include "novacore/core/ConfigDocument.hpp"
#include <filesystem>
#include <fstream>

namespace novacore::editor {
// Optional project defaults. Missing objects are normal for map copies.
// Never accept a partially parsed mapping.
inline BodyLinks loadBodyLinks(const std::filesystem::path& root) {
    if (root.empty()) return {};
    const auto path=root/"configs"/"studio"/"body-links.json";
    std::error_code ec;
    const auto size=std::filesystem::file_size(path,ec);
    if (ec||!size||size>4*1024*1024) return {};
    std::ifstream input(path,std::ios::binary);
    std::string bytes(size,'\0');
    if (!input.read(bytes.data(),static_cast<std::streamsize>(size))) return {};
    core::ConfigDocument config;
    if (!core::parseJsonConfig(bytes,config).ok()) return {};
    BodyLinks result{config.stringOr("world",{}),{}};
    if (!body::validId(result.world)) return {};
    constexpr std::string_view prefix="bodies.";
    for (const auto& [key,model]:config.values()) {
        if (key=="world") continue;
        if (!key.starts_with(prefix)||!body::validId(model)) return {};
        auto id=key.substr(prefix.size());
        if (!body::validId(id)||id==model) return {};
        result.owners.emplace(std::move(id),model);
    }
    return result;
}
} // namespace novacore::editor
