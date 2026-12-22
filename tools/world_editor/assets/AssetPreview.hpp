#pragma once

#include "assets/AssetBrowser.hpp"
#include "novacore/render/Renderer.hpp"

namespace novacore::editor {
struct Rect;
[[nodiscard]] render::RenderFrameInfo makePreviewFrame(const PreviewBounds& bounds,float yaw,float pitch,float zoom,
    unsigned width,unsigned height,const Rect& region);

// One actual static GPU mesh resource owned by the preview workspace.
// Preview data never enters the authored document or game collision state.
class AssetPreview final {
public:
    explicit AssetPreview(render::Renderer& renderer):renderer_(renderer) {}
    ~AssetPreview();
    AssetPreview(const AssetPreview&)=delete;
    AssetPreview& operator=(const AssetPreview&)=delete;
    bool open(const AssetBrowser& browser,std::string_view id);
    void close();
    [[nodiscard]] bool active() const { return handle_.isValid(); }
    [[nodiscard]] bool surfaceSample() const { return surface_; }
    [[nodiscard]] auto sourceMesh() const { return renderer_.staticMeshData(handle_); }
    [[nodiscard]] std::string_view assetId() const { return id_; }
    [[nodiscard]] std::string_view error() const { return error_; }
    [[nodiscard]] const PreviewBounds& bounds() const { return bounds_; }
    [[nodiscard]] render::RenderFrameInfo frame(unsigned width,unsigned height,const Rect& region) const;
    float yaw=-36,pitch=-20,zoom=1.0F;
private:
    render::Renderer& renderer_;
    render::MeshResourceHandle handle_{};
    bool surface_=false;
    PreviewBounds bounds_{};
    std::string id_,error_;
};
} // namespace novacore::editor
