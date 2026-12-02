#include "assets/WorldMeshResources.hpp"
#include "document/EditorSession.hpp"
#include "viewport/MeshPicking.hpp"
#include "viewport/EditorViewport.hpp"
#include "novacore/assets/GltfDocument.hpp"
#include "novacore/render/WorldMeshDraw.hpp"
#include <unordered_set>
#include <utility>

namespace novacore::editor {
WorldMeshResources::~WorldMeshResources() {
    for (const auto& [id,entry]:entries_) renderer_.releaseMeshResource(entry.handle);
}
bool WorldMeshResources::ensure(const AssetBrowser& browser,std::string_view id) {
    const std::string key(id);
    if (entries_.contains(key)) return true;
    if (entries_.size()>=256) { error_="Map preview exceeds 256 distinct mesh assets"; return false; }
    assets::GltfMeshData mesh;
    PreviewBounds bounds;
    if (auto error=browser.loadStaticPreview(id,mesh,bounds)) { error_=key+": "+*error; return false; }
    const auto handle=renderer_.registerMeshResource("authored:"+key,mesh);
    if (!handle.isValid()) { error_=key+": renderer rejected mesh"; return false; }
    auto geometry=renderer_.staticMeshData(handle);
    if (!geometry) {
        renderer_.releaseMeshResource(handle);
        error_=key+": static CPU mesh resource unavailable"; return false;
    }
    entries_.emplace(key,Entry{handle,bounds,std::move(geometry)});
    return true;
}
bool WorldMeshResources::arm(const AssetBrowser& browser,EditorSession& e,std::string_view id) {
    error_.clear();
    if (!ensure(browser,id)) { e.status=error_; return false; }
    const auto& b=entries_.at(std::string(id)).bounds;
    e.wall.leave();
    e.pendingMesh=PendingMesh{std::string(id),b.halfExtents.y-b.center.y};
    e.status="CLICK GRID TO PLACE MESH / ESC CANCEL";
    return true;
}
void WorldMeshResources::refresh(const AssetBrowser& browser,EditorSession& e) {
    const auto pending=e.pendingMesh?e.pendingMesh->assetId:std::string{};
    if (generation_==e.documentGeneration&&revision_==e.revision&&pending_==pending) return;
    generation_=e.documentGeneration; revision_=e.revision; pending_=pending;
    error_.clear();
    std::unordered_set<std::string> wanted;
    if (!pending.empty()) wanted.insert(pending);
    for (const auto& o:e.doc.objects) {
        if (const auto* mesh=std::get_if<world::WorldMeshInstance>(&o.data)) wanted.insert(mesh->assetId);
    }
    for (auto it=entries_.begin();it!=entries_.end();) {
        if (!wanted.contains(it->first)) {
            renderer_.releaseMeshResource(it->second.handle); it=entries_.erase(it);
        } else ++it;
    }
    for (const auto& id:wanted) {
        if (!ensure(browser,id)) { e.status=error_; break; }
    }
}
std::optional<WorldSurfaceHit> WorldMeshResources::pickMeshSurface(const world::WorldDocument& doc,
    math::Vec3 origin,math::Vec3 direction,double maxDistance) const {
    std::optional<WorldSurfaceHit> best;
    for (const auto& object:doc.objects) {
        const auto* instance=std::get_if<world::WorldMeshInstance>(&object.data);
        if (!instance) continue;
        const auto found=entries_.find(instance->assetId);
        if (found==entries_.end()) continue;
        const auto& entry=found->second;
        const auto hit=meshRayHit(object,*entry.geometry,entry.bounds,origin,direction,
            best?best->distance:maxDistance);
        if (hit&&(!best||hit->distance<best->distance||
            (hit->distance==best->distance&&object.id<best->objectId)))
            best=WorldSurfaceHit{object.id,hit->distance,hit->normal};
    }
    return best;
}
std::optional<world::WorldBoxHit> WorldMeshResources::pickMesh(const world::WorldDocument& doc,
    math::Vec3 origin,math::Vec3 direction,double maxDistance) const {
    if (const auto hit=pickMeshSurface(doc,origin,direction,maxDistance))
        return world::WorldBoxHit{hit->objectId,hit->distance};
    return {};
}

void WorldMeshResources::append(const EditorSession& e,render::RenderFrameInfo& frame) const {
    for (const auto& o:e.doc.objects) {
        const auto* mesh=std::get_if<world::WorldMeshInstance>(&o.data);
        if (!mesh) continue;
        const auto found=entries_.find(mesh->assetId);
        if (found==entries_.end()) continue; // refresh reports unresolved assets explicitly
        if (auto draw=render::worldMeshDraw(o,found->second.handle)) {
            frame.worldMeshes.push_back(std::move(*draw));
            if (o.id==e.selected) drawSelectionBounds(frame,o,found->second.bounds.center,found->second.bounds.halfExtents);
        }
    }
    if (!frame.worldMeshes.empty()) frame.materialTexturesEnabled=true;
}
bool WorldMeshResources::appendPlacementPreview(const EditorSession& e,math::Vec3 position,
    render::RenderFrameInfo& frame) const {
    if (!e.pendingMesh||e.doc.objects.size()>=world::kWorldObjectLimit) return false;
    const auto& id=e.pendingMesh->assetId;
    const auto found=entries_.find(id);
    if (found==entries_.end()) return false;
    // Transient draw only: no authored ID allocation, schema change,
    // document mutation, extra import or extra mesh resource.
    const world::WorldObject ghost{"placement-preview",id,position,world::WorldMeshInstance{id,e.placement.rotation()}};
    auto draw=render::worldMeshDraw(ghost,found->second.handle);
    if (!draw) return false;
    draw->color={0.62F,1.0F,0.70F,1.0F};
    frame.worldMeshes.push_back(std::move(*draw));
    frame.materialTexturesEnabled=true;
    return true;
}

} // namespace novacore::editor
