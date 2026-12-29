#include "document/EditorSession.hpp"
#include "document/CollisionTransform.hpp"
#include "assets/Meadow.hpp"
#include <algorithm>
#include <cmath>
#include <utility>
#include <unordered_set>

namespace novacore::editor {
using namespace world;
using math::Vec3;

namespace {
unsigned schemaFor(const WorldObject& object,unsigned current) {
    if (const auto* mesh=std::get_if<WorldMeshInstance>(&object.data);mesh&&mesh->blocksMovement.has_value())
        return std::max(current,kWorldMeshCollisionSchemaVersion);
    if (!object.textureAssetId.empty()) return std::max(current,kWorldSurfaceSchemaVersion);
    if (std::holds_alternative<WorldMeshInstance>(object.data)) return std::max(current,kWorldMeshSchemaVersion);
    return current;
}
}

WorldDocument example() {
    return {kWorldSchemaVersion, "editor-room", {
        {"floor", "Floor", {0,-0.15F,1}, WorldBox{{5,0.15F,5},true}},
        {"wall-a", "Left wall", {4.9F,1.4F,1}, WorldBox{{0.1F,1.4F,5},true}},
        {"wall-b", "Back wall", {0,1.4F,5.9F}, WorldBox{{5,1.4F,0.1F},true}},
        {"partition", "Partition", {-1.8F,1.2F,2}, WorldBox{{0.12F,1.2F,2},true}},
        {"crate", "Greybox crate", {1,0.5F,0.5F}, WorldBox{{0.5F,0.5F,0.5F},true}},
        {"spawn", "Spawn", {0,0,-1}, WorldMarker{"spawn"}}
    }};
}

WorldObject* EditorSession::object() {
    if (selected.empty()) return nullptr;
    if (activeIndex_<doc.objects.size()&&doc.objects[activeIndex_].id==selected)
        return &doc.objects[activeIndex_];
    const auto it = std::find_if(doc.objects.begin(), doc.objects.end(),
        [&](const WorldObject& o) { return o.id == selected; });
    activeIndex_=static_cast<std::size_t>(it-doc.objects.begin());
    return it == doc.objects.end() ? nullptr : &*it;
}

void EditorSession::refreshDirty() { dirty=revision!=savedRevision; }

void EditorSession::apply(const Edit& edit,bool forward) {
    auto change=[&](const ObjectDelta& delta) {
        const auto& from=forward?delta.before:delta.after;
        const auto& to=forward?delta.after:delta.before;
        auto it=doc.objects.begin()+static_cast<std::ptrdiff_t>(delta.index);
        if (from&&to) *it=*to;
        else if (from) doc.objects.erase(it);
        else if (to) doc.objects.insert(it,*to);
    };
    if (forward) for (const auto& delta:edit.changes) change(delta);
    else for (auto it=edit.changes.rbegin();it!=edit.changes.rend();++it) change(*it);
    restoreSelection(forward?edit.afterSelection:edit.beforeSelection);
    revision=forward?edit.afterRevision:edit.beforeRevision;
    doc.schemaVersion=forward?edit.afterSchema:edit.beforeSchema;
    if (firstRow>=doc.objects.size()) firstRow=0;
    refreshDirty();
}

void EditorSession::commit(std::size_t index,std::optional<WorldObject> before,
                std::optional<WorldObject> after,std::string selection,std::string message) {
    const unsigned version=after?schemaFor(*after,doc.schemaVersion):doc.schemaVersion;
    std::vector<ObjectDelta> changes;
    changes.push_back({index,std::move(before),std::move(after)});
    commitChanges(std::move(changes),std::move(selection),std::move(message),version);
}
void EditorSession::commitChanges(std::vector<ObjectDelta> changes,std::string selection,std::string message,unsigned version) {
    if (changes.empty()||drag) return;
    SelectionOrder after;
    if (selection==selected) {
        after=order_;
        // A deleted or released child must not move again on the next model
        // gesture. A body selected on its own stays active for hand edits.
        std::unordered_set<std::string_view> removed;
        for (const auto& change:changes) if (change.before) {
            if (!change.after) removed.insert(change.before->id);
            else if (body::detached(*change.after)) {
                const auto owner=body::owner(*change.before,projectLinks());
                if (!owner.empty()&&selectionRank(std::string(owner))) removed.insert(change.before->id);
            }
        }
        if (!removed.empty()) std::erase_if(after,[&](const auto& id){return removed.contains(id);});
    }
    else if (!selection.empty()) after.push_back(std::move(selection));
    else if (!order_.empty()) {
        // Delete acts on the active object, leaving the preceding member active.
        after=order_;
        after.pop_back();
    }
    commitOrdered(std::move(changes),std::move(after),std::move(message),version);
}
void EditorSession::commitOrdered(std::vector<ObjectDelta> changes,SelectionOrder after,std::string message,unsigned version) {
    history.erase(history.begin()+static_cast<std::ptrdiff_t>(cursor),history.end());
    Edit edit{std::move(changes),order_,std::move(after),revision,nextRevision++,doc.schemaVersion,version};
    apply(edit,true);
    history.push_back(std::move(edit));
    if (history.size()>historyLimit) history.erase(history.begin());
    cursor=history.size();
    status=std::move(message);
}

bool EditorSession::appendObjects(std::vector<WorldObject> objects,std::string message,BatchSelection selection) {
    if (drag) return false;
    if (objects.empty()) { status="EMPTY BATCH"; return false; }
    if (objects.size()>room()) { status=objectBudgetError(objects.size(),room()); return false; }
    const auto previousId=nextId;
    // A dense map can already contain thousands of generated IDs. Scan those
    // names once per transaction, not once per candidate in every copy.
    std::unordered_set<std::string_view> used;
    used.reserve(doc.objects.size());
    for (const auto& current:doc.objects) used.insert(current.id);
    unsigned version=doc.schemaVersion;
    for (auto& object:objects) {
        do { object.id="box-"+std::to_string(nextId++); } while (used.contains(object.id));
        version=schemaFor(object,version);
    }
    if (auto error=validateWorldDocument({version,doc.id,objects})) {
        nextId=previousId; status=*error; return false;
    }
    SelectionOrder after;
    after.reserve(selection==BatchSelection::All?objects.size():1);
    std::vector<ObjectDelta> changes;
    changes.reserve(objects.size());
    const auto first=doc.objects.size();
    for (auto& object:objects) {
        if (after.empty() || selection==BatchSelection::All) after.push_back(object.id);
        changes.push_back({first+changes.size(),{},std::move(object)});
    }
    commitOrdered(std::move(changes),std::move(after),std::move(message),version);
    return true;
}

void EditorSession::undo() {
    finishDrag(true);
    if (!cursor) { status="NOTHING TO UNDO"; return; }
    apply(history[--cursor],false); status="UNDONE";
}

void EditorSession::redo() {
    finishDrag(true);
    if (cursor>=history.size()) { status="NOTHING TO REDO"; return; }
    apply(history[cursor++],true); status="REDONE";
}

float* EditorSession::component(WorldObject& object,unsigned row) {
    Vec3* v=&object.position;
    if (row>=3) {
        auto* box=std::get_if<WorldBox>(&object.data);
        if (box) { v=&box->halfExtents; row-=3; }
        else if (auto* mesh=std::get_if<WorldMeshInstance>(&object.data)) {
            if (row<6) { v=&mesh->rotationDegrees; row-=3; }
            else { v=&mesh->scale; row-=6; }
        } else return nullptr;
    }
    if (row==0) return &v->x;
    if (row==1) return &v->y;
    if (row==2) return &v->z;
    return nullptr;
}

bool EditorSession::valid(const WorldObject& changed) {
    const auto version=schemaFor(changed,doc.schemaVersion);
    if (auto error=validateWorldDocument({version,doc.id,{changed}})) {
        status=*error; return false;
    }
    return true;
}

void EditorSession::setValue(unsigned row,float amount) {
    if (drag) return;
    auto* current=object();
    if (!current) return;
    auto changed=*current;
    auto* v=component(changed,row);
    if (!v || *v==amount) return;
    if (row<3 && order_.size()>1) {
        math::Vec3 from{},to{};
        if (row==0) { from.x=*v; to.x=amount; }
        else if (row==1) { from.y=*v; to.y=amount; }
        else { from.z=*v; to.z=amount; }
        auto group=translationTargets();
        if (prepareTranslation(group,to,from)) commitTranslation(std::move(group));
        return;
    }
    *v=amount;
    if (!valid(changed)) return;
    if (auto parts=group::modelParts(*this,*current);!parts.empty()) {
        if (row==4) {
            const auto turn=amount-std::get<WorldMeshInstance>(current->data).rotationDegrees.y;
            if (std::remainder(turn,90.F)!=0) { status="Collision boxes require quarter turns."; return; }
            for (auto& part:parts) {
                group::turn(*part.after,current->position,turn);
                if (!valid(*part.after)) return;
            }
        } else if (row>=6) {
            if (!group::resizeModel(*this,parts,std::get<WorldMeshInstance>(changed.data).scale)) return;
        } else {
            status="Select the model and its bodies. Only upright quarter turns are supported.";
            return;
        }
        commitChanges(std::move(parts),selected,"MODEL AND COLLISION CHANGED",doc.schemaVersion);
        return;
    }
    commit(static_cast<std::size_t>(current-doc.objects.data()),*current,changed,selected,"TRANSFORM CHANGED");
}

void EditorSession::change(unsigned row,float amount) {
    if (auto* current=object()) if (auto* v=component(*current,row)) setValue(row,*v+amount);
}

void EditorSession::toggleCollision() {
    if (auto* current=object()) {
        if (group::linkedModel(*this,*current)) { status="Detach or delete the body to remove its collision."; return; }
        auto changed=*current;
        if (auto* box=std::get_if<WorldBox>(&changed.data)) {
            box->blocksMovement=!box->blocksMovement;
            commit(static_cast<std::size_t>(current-doc.objects.data()),*current,changed,selected,"COLLISION FLAG CHANGED");
        }
    }
}

void EditorSession::setMeshCollision(std::optional<bool> blocks) {
    auto* current=object();
    if (!current) return;
    auto changed=*current;
    auto* mesh=std::get_if<WorldMeshInstance>(&changed.data);
    if (!mesh||mesh->blocksMovement==blocks) return;
    if (group::hasColliders(doc,*current)) { status="Remove the custom bodies first."; return; }
    mesh->blocksMovement=blocks;
    if (valid(changed)) commit(static_cast<std::size_t>(current-doc.objects.data()),*current,std::move(changed),selected,"MESH COLLISION UPDATED");
}

bool EditorSession::setTexture(std::string assetId,float tiling) {
    if (drag) return false;
    auto* current=object();
    if (current&&group::colliderModel(doc,*current)) { status="Apply the texture to the model."; return false; }
    if (!current||(!std::holds_alternative<WorldBox>(current->data)&&
                   !std::holds_alternative<WorldMeshInstance>(current->data))) return false;
    if (assetId.empty()) tiling=1.0F;
    if (current->textureAssetId==assetId&&current->textureTiling==tiling) return true;
    auto changed=*current;
    changed.textureAssetId=std::move(assetId);
    changed.textureTiling=tiling;
    if (!valid(changed)) return false;
    const auto message=changed.textureAssetId.empty()?"ORIGINAL SURFACE RESTORED":"TEXTURE APPLIED";
    commit(static_cast<std::size_t>(current-doc.objects.data()),*current,std::move(changed),selected,message);
    return true;
}

std::string EditorSession::newId() {
    std::string id="box-"+std::to_string(nextId++);
    if (!findWorldObject(doc,id)) return id;
    std::unordered_set<std::string_view> used;
    used.reserve(doc.objects.size());
    for (const auto& current:doc.objects) used.insert(current.id);
    do { id="box-"+std::to_string(nextId++); } while (used.contains(id));
    return id;
}

void EditorSession::addBox() {
    if (drag) return;
    if (!room()) { status=objectBudgetError(1,0); return; }
    const auto id=newId();
    commit(doc.objects.size(),{},WorldObject{id,"New box",{0,0.5F,2},WorldBox{}},id,"BOX ADDED");
}

bool EditorSession::addMesh(std::string assetId,Vec3 position,Vec3 rotationDegrees) {
    if (pendingMesh&&pendingMesh->meadow&&pendingMesh->assetId==assetId) {
        const auto plan=pendingMesh->meadow;
        return applyMeadow(*plan,position,rotationDegrees.y);
    }
    if (drag) return false;
    if (!room()) { status=objectBudgetError(1,0); return false; }
    const auto id=newId();
    WorldObject mesh{id,assetId,position,WorldMeshInstance{assetId,rotationDegrees}};
    if (!valid(mesh)) return false;
    commit(doc.objects.size(),{},std::move(mesh),id,"STATIC MESH PLACED");
    pendingMesh.reset();
    return true;
}
void EditorSession::duplicateObject() {
    if (drag) return;
    const auto* current=object();
    if (!current) { status="SELECT AN OBJECT"; return; }
    if (!room()) { status=objectBudgetError(1,0); return; }
    if (const auto* model=group::linkedModel(*this,*current)) current=model;
    if (auto parts=group::modelParts(*this,*current);!parts.empty()) {
        if (parts.size()>room()) { status=objectBudgetError(parts.size(),room()); return; }
        const auto first=nextId;
        std::unordered_set<std::string_view> used;
        used.reserve(doc.objects.size());
        for (const auto& o:doc.objects) used.insert(o.id);
        const auto allocate=[&] {
            std::string fresh;
            do { fresh="box-"+std::to_string(nextId++); } while (used.contains(fresh));
            return fresh;
        };
        std::string id;
        do { id=allocate(); } while (std::ranges::any_of(group::suffixes,[&](auto ending) {
            return used.contains(id+std::string(ending));
        }));
        for (std::size_t i=0;i<parts.size();++i) {
            auto& delta=parts[i];
            if (!body::owner(*delta.before,projectLinks()).empty()) {
                delta.after->id=allocate();
                if (!body::setOwner(*delta.after,id)) {
                    nextId=first;
                    status="Cannot store copied link for "+delta.before->id;
                    return;
                }
            } else delta.after->id=id+delta.before->id.substr(current->id.size());
            delta.after->position.x+=snap;
            if (!valid(*delta.after)) { nextId=first; return; }
            delta.index=doc.objects.size()+i;
            delta.before.reset();
        }
        commitChanges(std::move(parts),id,"MODEL AND COLLISION DUPLICATED",doc.schemaVersion);
        return;
    }
    auto copy=*current;
    copy.id=newId();
    copy.position.x+=snap;
    if (!valid(copy)) return;
    const auto id=copy.id;
    commit(doc.objects.size(),{},std::move(copy),id,"OBJECT DUPLICATED");
}

void EditorSession::deleteObject() {
    auto* current=object();
    if (!current||drag) return;
    if (auto parts=group::modelParts(*this,*current);!parts.empty()) {
        std::ranges::sort(parts,std::greater{},&ObjectDelta::index);
        for (auto& item:parts) item.after.reset();
        commitOrdered(std::move(parts),{},"MODEL AND COLLISION DELETED",doc.schemaVersion);
        return;
    }
    const auto* model=group::linkedModel(*this,*current);
    commit(static_cast<std::size_t>(current-doc.objects.data()),*current,{},model?model->id:std::string{},"OBJECT DELETED");
}

} // namespace novacore::editor
