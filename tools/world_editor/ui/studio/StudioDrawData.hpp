#pragma once

#include "novacore/render/UiDrawData.hpp"
#include <memory>
#include <string>

struct ImDrawData;
struct ImFontAtlas;

namespace novacore::editor {

// The pinned ImGui version uses an immutable font-atlas texture ID. Extend
// this adapter with explicit engine-owned texture references for previews;
// never interpret arbitrary ImTextureIDs as native GPU handles.
inline constexpr unsigned long long studioFontTextureId=1;
inline constexpr unsigned long long studioThumbnailTextureId=2;
[[nodiscard]] std::shared_ptr<const render::UiTexture> createStudioFontAtlas(ImFontAtlas& fonts);
[[nodiscard]] bool convertStudioDrawData(const ImDrawData& input,
    const std::shared_ptr<const render::UiTexture>& font,render::UiDrawData& output,std::string& error,
    const std::shared_ptr<const render::UiTexture>& thumbnails={});

} // namespace novacore::editor
