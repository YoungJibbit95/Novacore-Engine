#include "assets/WorldMeshResources.hpp"
#include "document/EditorSession.hpp"
#include "assets/Meadow.hpp"
#include "viewport/EditorViewport.hpp"
#include "novacore/assets/WorldSurface.hpp"
#include "novacore/render/WorldMeshDraw.hpp"
#include <algorithm>
#include <unordered_set>
#include <utility>

namespace novacore::editor {
namespace {
const std::string unitBoxGeometry;
const std::string& geometryId(const world::WorldObject& object) {
    const auto* mesh=std::get_if<world::WorldMeshInstance>(&object.data);
    return mesh?mesh->assetId:unitBoxGeometry;
}
}

WorldMeshResources::~WorldMeshResources() {
    for (const auto& [id,entry]:entries_) renderer_.releaseMeshResource(entry.handle);
}

void WorldMeshResources::resetForCatalog(const AssetBrowser& browser) {
    if (catalog_==&browser && catalogRevision_==browser.catalogRevision()) return;
    cancelReplacement();
    for (const auto& [id,entry]:entries_) renderer_.releaseMeshResource(entry.handle);
    texturedObjects_.clear();
    entries_.clear();
    sources_.clear();
    surfaces_.clear();
    catalog_=&browser;
    catalogRevision_=browser.catalogRevision();
    generation_=~std::uint64_t{};
}

bool WorldMeshResources::ensure(const AssetBrowser& browser,const std::string& geometry,const std::string& texture,float tiling) {
    const auto key=assets::worldSurfaceResourceKey(geometry,texture,tiling);
    if (entries_.contains(key)) return true;
    if (entries_.size()>=256) { error_="Map preview exceeds 256 distinct mesh resources"; return false; }
    auto source=sources_.find(geometry);
    if (source==sources_.end()) {
        auto mesh=std::make_shared<assets::GltfMeshData>();
        PreviewBounds bounds{};
        if (geometry.empty()) {
            *mesh=assets::makeWorldUnitBox();
            bounds.halfExtents={0.5F,0.5F,0.5F};
        } else if (auto error=browser.loadStaticPreview(geometry,*mesh,bounds)) {
            error_=geometry+": "+*error;
            return false;
        }
        source=sources_.emplace(geometry,Source{std::move(mesh),bounds}).first;
    }
    auto renderMesh=source->second.mesh;
    if (!texture.empty()) {
        auto surface=surfaces_.find(texture);
        if (surface==surfaces_.end()) {
            assets::WorldSurfaceMaterial data;
            if (auto error=browser.loadSurfaceMaterial(texture,data)) { error_=texture+": "+*error; return false; }
            surface=surfaces_.emplace(texture,std::move(data)).first;
        }
        auto variant=std::make_shared<assets::GltfMeshData>();
        if (!geometry.empty()) *variant=*renderMesh;
        const auto error=geometry.empty()
            ? assets::makeTexturedWorldBox(surface->second,tiling,*variant)
            : assets::applyWorldSurfaceTexture(*variant,surface->second.baseColor,tiling);
        if (error) { error_=texture+": "+*error; return false; }
        renderMesh=std::move(variant);
    }
    const auto handle=renderer_.registerSharedStaticMesh("authored:"+key,renderMesh);
    if (!handle.isValid()) { error_=key+": renderer rejected mesh"; return false; }
    entries_.emplace(key,Entry{handle,projectSurfaceProfile(geometry,texture),source->second.bounds,source->second.mesh});
    return true;
}

bool WorldMeshResources::prepareMeadow(const AssetBrowser& browser,EditorSession& e,const MeadowPlan& plan) {
    cancelReplacement();
    resetForCatalog(browser);
    error_.clear();
    generation_=~std::uint64_t{};
    for (const auto& id:plan.assets) {
        if (!ensure(browser,id)) { e.status=error_; return false; }
    }
    return !plan.assets.empty();
}

bool WorldMeshResources::arm(const AssetBrowser& browser,EditorSession& e,std::string_view id) {
    cancelReplacement();
    resetForCatalog(browser);
    error_.clear();
    const std::string geometry(id);
    if (geometry.empty()||!ensure(browser,geometry)) { e.status=geometry.empty()?"Select a catalog mesh":error_; return false; }
    const auto& b=entries_.at(geometry).bounds;
    e.wall.leave();
    e.pendingMesh=PendingMesh{geometry,b.halfExtents.y-b.center.y};
    e.status="CLICK GRID TO PLACE MESH / ESC CANCEL";
    return true;
}

bool WorldMeshResources::applyTexture(const AssetBrowser& browser,EditorSession& editor,std::string_view id,float tiling) {
    cancelReplacement();
    const auto* object=editor.object();
    if (!object||(!std::holds_alternative<world::WorldBox>(object->data)&&
        !std::holds_alternative<world::WorldMeshInstance>(object->data))) {
        editor.status="Select a box or mesh";
        return false;
    }
    resetForCatalog(browser);
    error_.clear();
    const std::string texture(id);
    if (!texture.empty()&&!ensure(browser,geometryId(*object),texture,tiling)) {
        editor.status=error_;
        generation_=~std::uint64_t{};
        return false;
    }
    if (editor.setTexture(texture,tiling)) return true;
    generation_=~std::uint64_t{};
    editor.status="Invalid surface texture";
    return false;
}

void WorldMeshResources::refresh(const AssetBrowser& browser,EditorSession& e) {
    resetForCatalog(browser);
    if (previewTarget_!=e.selected || generation_!=e.documentGeneration || revision_!=e.revision) {
        previewTarget_=e.selected;
        preview_={};
    }
    if (trial_ && !trial_->current(e)) cancelReplacement();
    const auto pending=e.pendingMesh?e.pendingMesh->assetId:std::string{};
    if (generation_==e.documentGeneration&&revision_==e.revision&&pending_==pending) return;
    // Drop borrowed entries before any resource can be evicted.
    cancelReplacement();
    generation_=e.documentGeneration; revision_=e.revision; pending_=pending;
    error_.clear();
    texturedObjects_.clear();
    std::unordered_map<std::string,const world::WorldObject*> wanted;
    std::unordered_set<std::string> geometryIds,textureIds;
    for (const auto& object:e.doc.objects) {
        const auto& geometry=geometryId(object);
        if (geometry.empty()&&(object.textureAssetId.empty()||!std::holds_alternative<world::WorldBox>(object.data))) continue;
        wanted.try_emplace(assets::worldSurfaceResourceKey(geometry,object.textureAssetId,object.textureTiling),&object);
        geometryIds.insert(geometry);
        if (!object.textureAssetId.empty()) textureIds.insert(object.textureAssetId);
    }
    const auto* meadow=e.pendingMesh?e.pendingMesh->meadow.get():nullptr;
    if (meadow) geometryIds.insert(meadow->assets.begin(),meadow->assets.end());
    if (!pending.empty()) geometryIds.insert(pending);
    std::erase_if(sources_,[&](const auto& it){return !geometryIds.contains(it.first);});
    std::erase_if(surfaces_,[&](const auto& it){return !textureIds.contains(it.first);});
    for (auto it=entries_.begin();it!=entries_.end();) {
        if (it->first!=pending&&!wanted.contains(it->first)&&
            !(meadow&&geometryIds.contains(it->first))) {
            renderer_.releaseMeshResource(it->second.handle); it=entries_.erase(it);
        } else ++it;
    }
    if (meadow) for (const auto& id:meadow->assets) ensure(browser,id);
    if (!pending.empty()) ensure(browser,pending);
    for (const auto& [key,object]:wanted) {
        const auto& geometry=geometryId(*object);
        if (!ensure(browser,geometry,object->textureAssetId,object->textureTiling)&&
            !geometry.empty()&&!object->textureAssetId.empty()) ensure(browser,geometry);
    }
    for (const auto& object:e.doc.objects) {
        if (object.textureAssetId.empty()) continue;
        const auto key=assets::worldSurfaceResourceKey(geometryId(object),object.textureAssetId,object.textureTiling);
        if (auto found=entries_.find(key);found!=entries_.end()) texturedObjects_.emplace(object.id,&found->second);
    }
    if (!error_.empty()) e.status=error_;
}

const PreviewBounds* WorldMeshResources::localBounds(const world::WorldObject& object) const {
    const auto* entry=findMesh(object);
    return entry?&entry->bounds:nullptr;
}
const WorldMeshResources::Entry* WorldMeshResources::findMesh(const world::WorldObject& object,
                                                            const world::WorldObject** displayed) const {
    if (showingReplacement()) {
        const auto it=trialDraws_.find(object.id);
        if (it!=trialDraws_.end()) {
            if (displayed) *displayed=&*trial_->changes()[it->second.change].after;
            return it->second.entry;
        }
    }
    if (!object.textureAssetId.empty()) {
        if (auto found=texturedObjects_.find(object.id);found!=texturedObjects_.end()) return found->second;
    }
    const auto found=entries_.find(geometryId(object));
    return found==entries_.end()?nullptr:&found->second;
}

std::optional<WorldSurfaceHit> WorldMeshResources::pickMeshSurface(const world::WorldDocument& doc,
    math::Vec3 origin,math::Vec3 direction,double maxDistance) const {
    std::optional<WorldSurfaceHit> best;
    for (const auto& object:doc.objects) {
        if (!std::holds_alternative<world::WorldMeshInstance>(object.data)) continue;
        const auto* entry=findMesh(object);
        if (!entry) continue;
        const auto hit=meshRayHit(object,*entry->geometry,entry->bounds,origin,direction,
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

std::optional<SurfaceInfo> WorldMeshResources::surfaceInfo(const world::WorldObject& object) const {
    // Inspect the material actually registered for the draw, including
    // texture overrides and an in-progress replacement, not just its source.
    const auto* entry=findMesh(object);
    if (!entry || (std::holds_alternative<world::WorldBox>(object.data) &&
                   !texturedObjects_.contains(object.id))) return {};
    const auto mesh=renderer_.staticMeshData(entry->handle);
    if (!mesh) return {};
    SurfaceInfo info{entry->profile,mesh->materials.size()};
    for (const auto& m:mesh->materials) {
        info.normalMaps+=m.normalTextureIndex>=0;
        info.roughnessMaps+=m.metallicRoughnessTextureIndex>=0;
        info.occlusionMaps+=m.occlusionTextureIndex>=0;
    }
    return info;
}

void WorldMeshResources::applyPreview(render::RenderMesh3D& draw,const Entry& entry,std::string_view id) const {
    draw.surfaceProfile=entry.profile;
    if (!preview_.enabled || id!=previewTarget_) return;
    draw.surfaceProfile=preview_.profile.value_or(entry.profile);
    draw.surfaceWetness=std::clamp(preview_.rain,0.F,1.F);
    draw.surfaceSnow=std::clamp(preview_.snow,0.F,1.F);
}

bool WorldMeshResources::appendTexturedBox(const world::WorldObject& object,render::RenderFrameInfo& frame) const {
    if (object.textureAssetId.empty()) return false;
    const auto* box=std::get_if<world::WorldBox>(&object.data);
    const auto found=texturedObjects_.find(object.id);
    if (!box||found==texturedObjects_.end()) return false;
    render::RenderMesh3D draw;
    draw.mesh=found->second->handle;
    applyPreview(draw,*found->second,object.id);
    draw.assetId=object.textureAssetId;
    draw.position=object.position;
    draw.scale=box->halfExtents*2.0F;
    draw.color={1,1,1,1};
    draw.geometryLodFromBounds=true;
    frame.worldMeshes.push_back(std::move(draw));
    frame.materialTexturesEnabled=true;
    return true;
}

void WorldMeshResources::append(const EditorSession& e,render::RenderFrameInfo& frame) const {
    for (const auto& o:e.doc.objects) {
        if (!std::holds_alternative<world::WorldMeshInstance>(o.data)) continue;
        const auto* visible=&o;
        const auto* entry=findMesh(o,&visible);
        if (!entry) continue;
        if (auto draw=render::worldMeshDraw(*visible,entry->handle)) {
            applyPreview(*draw,*entry,o.id);
            frame.worldMeshes.push_back(std::move(*draw));
            if (o.id==e.selected) drawSelectionBounds(frame,o,entry->bounds.center,entry->bounds.halfExtents);
        }
    }
    if (!frame.worldMeshes.empty()) frame.materialTexturesEnabled=true;
}
bool WorldMeshResources::appendPlacementPreview(const EditorSession& e,math::Vec3 position,
    render::RenderFrameInfo& frame) const {
    if (!e.pendingMesh||e.doc.objects.size()>=world::kWorldObjectLimit) return false;
    if (const auto& meadow=e.pendingMesh->meadow) {
        if (meadow->parts.size()+e.doc.objects.size()>meadow->limit) return false;
        const auto start=frame.worldMeshes.size();
        for (auto part:meadow->parts) {
            positionMeadowPart(part,position,e.placement.yawDegrees);
            const auto* entry=findMesh(part);
            auto draw=entry?render::worldMeshDraw(part,entry->handle):std::nullopt;
            if (!draw) {frame.worldMeshes.resize(start);return false;}
            draw->surfaceProfile=entry->profile;
            draw->color={.68F,1.F,.76F,1.F};
            frame.worldMeshes.push_back(std::move(*draw));
        }
        frame.materialTexturesEnabled=true;
        return true;
    }
    const auto& id=e.pendingMesh->assetId;
    const auto found=entries_.find(id);
    if (found==entries_.end()) return false;
    // Transient draw only: no authored ID allocation, schema change,
    // document mutation, extra import or extra mesh resource.
    const world::WorldObject ghost{"placement-preview",id,position,world::WorldMeshInstance{id,e.placement.rotation()}};
    auto draw=render::worldMeshDraw(ghost,found->second.handle);
    if (!draw) return false;
    draw->surfaceProfile=found->second.profile;
    draw->color={0.62F,1.0F,0.70F,1.0F};
    frame.worldMeshes.push_back(std::move(*draw));
    frame.materialTexturesEnabled=true;
    return true;
}

} // namespace novacore::editor
