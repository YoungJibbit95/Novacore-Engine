#pragma once
#include "novacore/render/UiDrawData.hpp"
#include <filesystem>
#include <string>
#include <unordered_map>

namespace novacore::editor {
// Optional baked contact sheet next to a catalog. Missing previews remain absent.
struct CatalogThumbnails {
    std::shared_ptr<const render::UiTexture> atlas;
    std::unordered_map<std::string,std::array<float,4>> uv;
    static CatalogThumbnails load(const std::filesystem::path& path);
};
} // namespace novacore::editor
