#pragma once
#include "assets/AssetBrowser.hpp"
#include "assets/SurfacePreview.hpp"
#include "document/MeshReplacement.hpp"
#include "novacore/assets/WorldSurface.hpp"
#include "viewport/MeshPicking.hpp"
#include "novacore/render/Renderer.hpp"
#include "novacore/world/WorldDocument.hpp"
#include <cstdint>
#include <optional>
#include <unordered_map>

namespace novacore::editor {
struct EditorSession;
struct MeadowPlan;

// Shares static geometry and texture variants across authored instances.
// The renderer still owns actual GPU lifetime/synchronization.
class WorldMeshResources final {
public:
    explicit WorldMeshResources(render::Renderer& renderer):renderer_(renderer) {}
    ~WorldMeshResources();
    WorldMeshResources(const WorldMeshResources&)=delete;
    WorldMeshResources& operator=(const WorldMeshResources&)=delete;
    bool prepareMeadow(const AssetBrowser& browser,EditorSession& editor,const MeadowPlan& plan);
    bool arm(const AssetBrowser& browser,EditorSession& editor,std::string_view id);
    bool previewReplacement(const AssetBrowser& browser,EditorSession& editor,const std::string& id,
                            std::string_view onlySource={});
    bool applyReplacement(const AssetBrowser& browser,EditorSession& editor);
    void cancelReplacement();
    [[nodiscard]] const MeshReplacement* replacement() const { return trial_?&*trial_:nullptr; }
    [[nodiscard]] bool showingReplacement() const { return trial_.has_value() && showTrial_; }
    void showReplacement(bool visible) { showTrial_=visible; }
    bool applyTexture(const AssetBrowser& browser,EditorSession& editor,std::string_view id,float tiling);
    bool previewTexture(const AssetBrowser& browser,EditorSession& editor,std::string_view id,float tiling);
    bool commitTexture(const AssetBrowser& browser,EditorSession& editor);
    void cancelTexture();
    [[nodiscard]] const world::WorldObject* textureTrial() const { return texture_?&*texture_:nullptr; }
    [[nodiscard]] bool showingTexture() const { return texture_&&showTexture_; }
    void showTexture(bool visible) { showTexture_=visible; }
    [[nodiscard]] std::optional<SurfaceInfo> surfaceInfo(const world::WorldObject& object) const;
    [[nodiscard]] SurfacePreview& surfacePreview() { return preview_; }
    void refresh(const AssetBrowser& browser,EditorSession& editor);
    // Keep only the selected kit resident. Source IDs live in a different
    // document, so its variants must be looked up by material, never by ID.
    std::string prepareKit(const AssetBrowser& browser,EditorSession& editor,
                           std::shared_ptr<const world::WorldDocument> source);
    void clearKit();
    [[nodiscard]] static std::string kitAssetsError(const AssetBrowser& browser,const world::WorldDocument& source);
    [[nodiscard]] std::string kitAssetsError(bool verifySource=false) const;
    [[nodiscard]] const auto& kit() const { return kit_; }
    [[nodiscard]] const PreviewBounds* kitBounds(const world::WorldObject& object) const;
    [[nodiscard]] render::RenderFrameInfo kitFrame(const class AssetPreview& view,unsigned width,
                                                  unsigned height,const struct Rect& region) const;
    void append(const EditorSession& editor,render::RenderFrameInfo& frame,bool hideSelection=false,
                const struct Arrangement* draft=nullptr) const;
    bool appendArrangement(const EditorSession& editor,const struct Arrangement& plan,
                           render::RenderFrameInfo& frame) const;
    [[nodiscard]] bool appendTexturedBox(const world::WorldObject& object,render::RenderFrameInfo& frame) const;
    [[nodiscard]] bool appendPlacementPreview(const EditorSession& editor,math::Vec3 position,
        render::RenderFrameInfo& frame) const;
    [[nodiscard]] std::optional<WorldSurfaceHit> pickMeshSurface(const world::WorldDocument& doc,
        math::Vec3 origin,math::Vec3 direction,double maxDistance) const;
    [[nodiscard]] std::optional<world::WorldBoxHit> pickMesh(const world::WorldDocument& doc,
        math::Vec3 origin,math::Vec3 direction,double maxDistance) const;
    [[nodiscard]] std::size_t count() const { return entries_.size(); }
    // Borrow for this UI call only. Never load a mesh just to inspect it.
    [[nodiscard]] const assets::GltfMeshData* sourceMesh(const AssetBrowser& browser,const std::string& id) const {
        if (catalog_!=&browser || catalogRevision_!=browser.catalogRevision()) return nullptr;
        const auto it=sources_.find(id);
        return it==sources_.end()?nullptr:it->second.mesh.get();
    }
    // Unlike localBounds(), this lookup is independent of the A/B switch.
    [[nodiscard]] const PreviewBounds* sourceBounds(const AssetBrowser& browser,const std::string& id) const {
        if (catalog_!=&browser || catalogRevision_!=browser.catalogRevision()) return nullptr;
        const auto it=sources_.find(id);
        return it==sources_.end()?nullptr:&it->second.bounds;
    }
    [[nodiscard]] const PreviewBounds* localBounds(const world::WorldObject& object) const;
    // A fallback mesh may be fine for inspection, but do not replicate a
    // broken texture reference when planning an arrangement.
    [[nodiscard]] const PreviewBounds* arrangementBounds(const world::WorldObject& object) const {
        if (!object.textureAssetId.empty()&&!texturedObjects_.contains(object.id)) return nullptr;
        return localBounds(object);
    }
    [[nodiscard]] const std::string& error() const { return error_; }
private:
    struct Entry {
        render::MeshResourceHandle handle;
        render::RenderSurfaceProfile profile;
        PreviewBounds bounds;
        std::shared_ptr<const assets::GltfMeshData> geometry;
    };
    struct Source {
        std::shared_ptr<const assets::GltfMeshData> mesh;
        PreviewBounds bounds;
    };
    std::shared_ptr<const world::WorldDocument> kit_;
    PreviewBounds kitExtent_{};
    [[nodiscard]] const Entry* variant(const world::WorldObject& object) const;
    bool appendGroup(const world::WorldDocument& source,const struct Arrangement* plan,
                     render::RenderFrameInfo& frame) const;
    void applyPreview(render::RenderMesh3D& draw,const Entry& entry,std::string_view id) const;
    SurfacePreview preview_;
    std::string previewTarget_;
    std::optional<world::WorldObject> texture_;
    std::uint64_t textureSelection_{};
    bool showTexture_=false,pruneTexture_=false;
    void resetForCatalog(const AssetBrowser& browser);
    bool ensure(const AssetBrowser& browser,const std::string& geometry,const std::string& texture={},float tiling=1);
    [[nodiscard]] const Entry* findMesh(const world::WorldObject& object,const world::WorldObject** displayed=nullptr) const;
    struct TrialDraw {
        std::size_t change{};
        const Entry* entry{};
    };
    std::optional<MeshReplacement> trial_;
    std::unordered_map<std::string,TrialDraw> trialDraws_;
    bool showTrial_=false;
    const AssetBrowser* catalog_{};
    render::Renderer& renderer_;
    std::unordered_map<std::string,Entry> entries_;
    std::unordered_map<std::string,const Entry*> texturedObjects_;
    std::unordered_map<std::string,Source> sources_;
    std::unordered_map<std::string,assets::WorldSurfaceMaterial> surfaces_;
    std::size_t catalogRevision_=~std::size_t{};
    std::uint64_t generation_=~std::uint64_t{},revision_=~std::uint64_t{};
    std::string pending_,error_;
};
} // namespace novacore::editor
