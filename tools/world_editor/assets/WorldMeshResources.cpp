#include "assets/WorldMeshResources.hpp"
#include "assets/AssetPreview.hpp"
#include "document/EditorSession.hpp"
#include "document/ArrangeSelection.hpp"
#include "document/CollisionIndex.hpp"
#include "document/CollisionTransform.hpp"
#include "document/KitLibrary.hpp"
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
    clearKit();
    cancelReplacement();
    cancelTexture();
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
    cancelTexture();
    resetForCatalog(browser);
    error_.clear();
    generation_=~std::uint64_t{};
    for (const auto& id:plan.assets) {
        if (!ensure(browser,id)) { e.status=error_; return false; }
    }
    return !plan.assets.empty();
}

bool WorldMeshResources::arm(const AssetBrowser& browser,EditorSession& e,std::string_view id) {
    if (!e.room()) { error_=e.status=objectBudgetError(1,0); return false; }
    cancelReplacement();
    cancelTexture();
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
    const std::string texture(id);
    cancelReplacement();
    cancelTexture();
    const auto* object=editor.object();
    if (!object||(!std::holds_alternative<world::WorldBox>(object->data)&&
        !std::holds_alternative<world::WorldMeshInstance>(object->data))) {
        editor.status="Select a box or mesh";
        return false;
    }
    resetForCatalog(browser);
    error_.clear();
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

void WorldMeshResources::cancelTexture() {
    if (!texture_) return;
    texture_.reset();
    showTexture_=false;
    // Evict the speculative variant without resetting the inspector's
    // independent rain, snow and surface-profile controls.
    pruneTexture_=true;
}

bool WorldMeshResources::previewTexture(const AssetBrowser& browser,EditorSession& e,std::string_view id,float tiling) {
    // Copy first. The caller may be adjusting tiling on the previous trial.
    const std::string texture(id);
    cancelTexture();
    refresh(browser,e);
    const auto* object=e.object();
    if (!object||e.projectMapSource||e.pendingMesh||e.drag||e.wall.active||trial_||
        !groupGeometry(*object)||
        group::linkedModel(e,*object)||group::colliderModel(e.doc,*object)) {
        e.status="Select an editable model or a visible box";
        return false;
    }
    auto candidate=*object;
    candidate.textureAssetId=texture;
    candidate.textureTiling=texture.empty()?1.F:tiling;
    if (!e.valid(candidate)) return false;
    if (candidate.textureAssetId==object->textureAssetId&&candidate.textureTiling==object->textureTiling) {
        e.status="Already using this surface";
        return false;
    }
    const auto& geometry=geometryId(candidate);
    if ((!geometry.empty()||!texture.empty())&&!ensure(browser,geometry,texture,candidate.textureTiling)) {
        const auto reason=error_;
        pruneTexture_=true;
        refresh(browser,e);
        e.status="Cannot preview surface: "+reason;
        return false;
    }
    texture_=std::move(candidate);
    textureSelection_=e.selectionVersion();
    showTexture_=true;
    e.status="Surface preview only. Apply or cancel.";
    return true;
}

bool WorldMeshResources::commitTexture(const AssetBrowser& browser,EditorSession& e) {
    refresh(browser,e);
    if (!showingTexture()||!e.setTexture(texture_->textureAssetId,texture_->textureTiling)) return false;
    cancelTexture();
    refresh(browser,e);
    return true;
}

void WorldMeshResources::refresh(const AssetBrowser& browser,EditorSession& e) {
    resetForCatalog(browser);
    if (texture_&&(textureSelection_!=e.selectionVersion()||previewTarget_!=e.selected||
        generation_!=e.documentGeneration||revision_!=e.revision||
        e.pendingMesh||e.drag||e.wall.active||e.projectMapSource)) cancelTexture();
    if (previewTarget_!=e.selected || generation_!=e.documentGeneration || revision_!=e.revision) {
        previewTarget_=e.selected;
        preview_={};
    }
    if (trial_ && !trial_->current(e)) cancelReplacement();
    const auto pending=e.pendingMesh?e.pendingMesh->assetId:std::string{};
    if (!pruneTexture_&&generation_==e.documentGeneration&&revision_==e.revision&&pending_==pending) return;
    pruneTexture_=false;
    // Drop borrowed entries before any resource can be evicted.
    cancelReplacement();
    generation_=e.documentGeneration; revision_=e.revision; pending_=pending;
    error_.clear();
    texturedObjects_.clear();
    std::unordered_map<std::string,const world::WorldObject*> wanted;
    std::unordered_set<std::string> geometryIds,textureIds;
    const auto collect=[&](const world::WorldDocument& doc) {
        for (const auto& object:doc.objects) {
            const auto& geometry=geometryId(object);
            if (geometry.empty()&&(object.textureAssetId.empty()||!std::holds_alternative<world::WorldBox>(object.data))) continue;
            wanted.try_emplace(assets::worldSurfaceResourceKey(geometry,object.textureAssetId,object.textureTiling),&object);
            geometryIds.insert(geometry);
            if (!object.textureAssetId.empty()) textureIds.insert(object.textureAssetId);
        }
    };
    collect(e.doc);
    if (kit_) collect(*kit_);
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

const WorldMeshResources::Entry* WorldMeshResources::variant(const world::WorldObject& object) const {
    const auto key=assets::worldSurfaceResourceKey(geometryId(object),object.textureAssetId,object.textureTiling);
    const auto it=entries_.find(key);
    return it==entries_.end()?nullptr:&it->second;
}

void WorldMeshResources::clearKit() {
    if (kit_) generation_=~std::uint64_t{};
    kit_.reset();
}

std::string WorldMeshResources::kitAssetsError(bool verifySource) const {
    if (!kit_||!catalog_||catalog_->catalogRevision()!=catalogRevision_) return "Reopen the kit in Content.";
    if (verifySource) {
        WorldDocument current;
        if (auto error=kit::load(catalog_->projectRoot(),kit_->id,current);!error.empty())
            return kit_->id+": "+error;
        std::string previous,latest;
        if (world::serializeWorldJson(*kit_,previous)||world::serializeWorldJson(current,latest)||previous!=latest)
            return "Kit changed on disk. Refresh the palette before placement.";
    }
    return kitAssetsError(*catalog_,*kit_);
}

std::string WorldMeshResources::kitAssetsError(const AssetBrowser& browser,const WorldDocument& source) {
    // Cached meshes may outlive their cooked files. Check again on placement,
    // including the two required sidecars of a PBR texture.
    std::unordered_set<std::string_view> checked;
    for (const auto& o:source.objects) {
        for (const auto* id:{&geometryId(o),&o.textureAssetId}) {
            if (id->empty()||!checked.emplace(*id).second) continue;
            const auto* asset=browser.find(*id);
            if (!asset) return "Missing catalog asset: "+*id;
            auto path=browser.projectRoot()/asset->cookedPath;
            std::error_code ec;
            if (!std::filesystem::is_regular_file(path,ec)) return "Missing cooked asset: "+*id;
            if (std::ranges::find(asset->tags,"surface-pbr")!=asset->tags.end())
                for (auto ext:{".normal.png",".orm.png"}) {
                    auto layer=path;
                    if (!std::filesystem::is_regular_file(layer.replace_extension(ext),ec))
                        return "Missing texture: "+*id+ext;
                }
        }
    }
    return {};
}

std::string WorldMeshResources::prepareKit(const AssetBrowser& browser,EditorSession& editor,
                                           std::shared_ptr<const world::WorldDocument> source) {
    resetForCatalog(browser);
    kit_=std::move(source);
    generation_=~std::uint64_t{};
    if (auto error=kitAssetsError();!error.empty()) { clearKit(); return error; }
    refresh(browser,editor);
    ViewExtent extent;
    std::string unavailable;
    for (const auto& object:kit_->objects) {
        const auto* bounds=kitBounds(object);
        if (!bounds&&(!geometryId(object).empty()||!object.textureAssetId.empty())) {
            unavailable=error_.empty()?"Unavailable kit mesh or surface":error_;
            break;
        }
        extent.include(object,bounds);
    }
    if (!unavailable.empty()) {
        clearKit();
        return unavailable;
    }
    kitExtent_.center=(extent.high+extent.low)*.5F;
    kitExtent_.halfExtents=(extent.high-extent.low)*.5F;
    return {};
}

const PreviewBounds* WorldMeshResources::kitBounds(const world::WorldObject& object) const {
    const auto* entry=variant(object);
    return entry?&entry->bounds:nullptr;
}

render::RenderFrameInfo WorldMeshResources::kitFrame(const AssetPreview& view,unsigned width,unsigned height,
                                                     const Rect& region) const {
    auto frame=makePreviewFrame(kitExtent_,view.yaw,view.pitch,view.zoom,width,height,region);
    if (kit_) appendGroup(*kit_,nullptr,frame);
    return frame;
}

const PreviewBounds* WorldMeshResources::localBounds(const world::WorldObject& object) const {
    const auto* entry=findMesh(object);
    return entry?&entry->bounds:nullptr;
}
const WorldMeshResources::Entry* WorldMeshResources::findMesh(const world::WorldObject& object,
                                                            const world::WorldObject** displayed) const {
    if (showingTexture()&&texture_->id==object.id) {
        if (displayed) *displayed=&*texture_;
        return variant(*texture_);
    }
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
    const auto* visible=&object;
    const auto* entry=findMesh(object,&visible);
    if (!entry || (std::holds_alternative<world::WorldBox>(object.data) &&
                   (visible->textureAssetId.empty()||entry!=variant(*visible)))) return {};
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
    const bool trial=showingTexture()&&texture_->id==object.id;
    const auto& visible=trial?*texture_:object;
    if (visible.textureAssetId.empty()) return false;
    const auto* box=std::get_if<world::WorldBox>(&object.data);
    const auto found=texturedObjects_.find(object.id);
    const auto* entry=trial?variant(visible):found==texturedObjects_.end()?nullptr:found->second;
    if (!box||!entry) return false;
    render::RenderMesh3D draw;
    draw.mesh=entry->handle;
    applyPreview(draw,*entry,object.id);
    draw.assetId=visible.textureAssetId;
    draw.position=object.position;
    draw.scale=box->halfExtents*2.0F;
    draw.color={1,1,1,1};
    draw.geometryLodFromBounds=true;
    frame.worldMeshes.push_back(std::move(draw));
    frame.materialTexturesEnabled=true;
    return true;
}

void WorldMeshResources::append(const EditorSession& e,render::RenderFrameInfo& frame,bool hideSelection,
                                const Arrangement* draft) const {
    for (const auto& o:e.doc.objects) {
        if (!std::holds_alternative<world::WorldMeshInstance>(o.data)) continue;
        if (draft?draft->hides(e,o):hideSelection&&e.selectionRank(o.id)) continue;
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
bool WorldMeshResources::appendArrangement(const EditorSession& editor,const Arrangement& plan,
                                           render::RenderFrameInfo& frame) const {
    if (!plan.current(editor)||!plan.ready()||replacement()) return false;
    if (plan.kit&&kit_!=plan.kit) return false;
    return appendGroup(plan.kit?*plan.kit:editor.doc,&plan,frame);
}

bool WorldMeshResources::appendGroup(const world::WorldDocument& document,const Arrangement* plan,
                                     render::RenderFrameInfo& frame) const {
    const auto meshStart=frame.worldMeshes.size(),boxStart=frame.worldBoxes.size();
    const auto linesStart=frame.worldLines.size();
    const bool textures=frame.materialTexturesEnabled;
    const auto rollback=[&] {
        frame.worldMeshes.resize(meshStart);
        frame.worldBoxes.resize(boxStart);
        frame.worldLines.resize(linesStart);
        frame.materialTexturesEnabled=textures;
        return false;
    };
    // The catalog preview and the in-place ghost share the same draw path.
    std::size_t outlines=0;
    group::CollisionIndex colliders(document);
    const auto& objects=plan?plan->objects:document.objects;
    for (std::size_t i=0;i<objects.size();++i) {
        const auto& object=objects[i];
        const auto& source=plan?document.objects[plan->sources[i]]:object;
        if (const auto* box=std::get_if<world::WorldBox>(&object.data)) {
            if (colliders.contains(source)) {
                drawSelectionBounds(frame,object,{},box->halfExtents);
                continue;
            } else if (object.textureAssetId.empty()) {
                frame.worldBoxes.push_back({object.position,box->halfExtents,{.31F,.88F,.70F,1.F}});
            } else {
                const auto* entry=variant(source);
                if (!entry) return rollback();
                auto& draw=frame.worldMeshes.emplace_back();
                draw.mesh=entry->handle;
                draw.assetId=object.textureAssetId;
                draw.surfaceProfile=entry->profile;
                draw.geometryLodFromBounds=true;
                draw.position=object.position;
                draw.scale=box->halfExtents*2.F;
                draw.color={1,1,1,1};
                if (plan) draw.color={.42F,1.F,.73F,1.F};
            }
            if (box->blocksMovement&&outlines<EditorSession::outlineLimit) {
                drawSelectionBounds(frame,object,{},box->halfExtents);
                ++outlines;
            }
            continue;
        }
        const auto* entry=variant(source);
        auto draw=entry?render::worldMeshDraw(object,entry->handle):std::nullopt;
        if (!draw) return rollback();
        draw->surfaceProfile=entry->profile;
        if (plan) draw->color={.42F,1.F,.73F,1.F};
        frame.worldMeshes.push_back(std::move(*draw));
    }
    if (frame.worldMeshes.size()!=meshStart) frame.materialTexturesEnabled=true;
    return true;
}

bool WorldMeshResources::appendPlacementPreview(const EditorSession& e,math::Vec3 position,
    render::RenderFrameInfo& frame) const {
    if (!e.pendingMesh||!e.room()) return false;
    if (const auto& meadow=e.pendingMesh->meadow) {
        if (meadow->parts.size()>e.room()||meadow->parts.size()+e.doc.objects.size()>meadow->limit) return false;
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
