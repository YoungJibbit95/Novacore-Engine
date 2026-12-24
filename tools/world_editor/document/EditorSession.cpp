#include "document/EditorSession.hpp"
#include "assets/Meadow.hpp"
#include <algorithm>
#include <cmath>
#include <utility>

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
    const auto it = std::find_if(doc.objects.begin(), doc.objects.end(),
        [&](const WorldObject& o) { return o.id == selected; });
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
    if (selection==selected) after=order_;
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
    if (objects.empty()||doc.objects.size()>=kWorldObjectLimit||objects.size()>kWorldObjectLimit-doc.objects.size()) {
        status="OBJECT LIMIT OR EMPTY BATCH"; return false;
    }
    const auto previousId=nextId;
    unsigned version=doc.schemaVersion;
    for (auto& object:objects) {
        object.id=newId();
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
    commit(static_cast<std::size_t>(current-doc.objects.data()),*current,changed,selected,"TRANSFORM CHANGED");
}

void EditorSession::change(unsigned row,float amount) {
    if (auto* current=object()) if (auto* v=component(*current,row)) setValue(row,*v+amount);
}

void EditorSession::toggleCollision() {
    if (auto* current=object()) {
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
    mesh->blocksMovement=blocks;
    if (valid(changed)) commit(static_cast<std::size_t>(current-doc.objects.data()),*current,std::move(changed),selected,"MESH COLLISION UPDATED");
}

bool EditorSession::setTexture(std::string assetId,float tiling) {
    if (drag) return false;
    auto* current=object();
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
    std::string id;
    do { id="box-"+std::to_string(nextId++); } while (findWorldObject(doc,id));
    return id;
}

void EditorSession::addBox() {
    if (drag) return;
    if (doc.objects.size()>=kWorldObjectLimit) { status="OBJECT LIMIT"; return; }
    const auto id=newId();
    commit(doc.objects.size(),{},WorldObject{id,"New box",{0,0.5F,2},WorldBox{}},id,"BOX ADDED");
}

bool EditorSession::addMesh(std::string assetId,Vec3 position,Vec3 rotationDegrees) {
    if (pendingMesh&&pendingMesh->meadow&&pendingMesh->assetId==assetId) {
        const auto plan=pendingMesh->meadow;
        return applyMeadow(*plan,position,rotationDegrees.y);
    }
    if (drag) return false;
    if (doc.objects.size()>=kWorldObjectLimit) { status="OBJECT LIMIT"; return false; }
    const auto id=newId();
    WorldObject mesh{id,assetId,position,WorldMeshInstance{assetId,rotationDegrees}};
    if (!valid(mesh)) return false;
    commit(doc.objects.size(),{},std::move(mesh),id,"STATIC MESH PLACED - NONBLOCKING");
    pendingMesh.reset();
    return true;
}
void EditorSession::duplicateObject() {
    if (drag) return;
    const auto* current=object();
    if (!current) { status="SELECT AN OBJECT"; return; }
    if (doc.objects.size()>=kWorldObjectLimit) { status="OBJECT LIMIT"; return; }
    auto copy=*current;
    copy.id=newId();
    copy.position.x+=snap;
    if (!valid(copy)) return;
    const auto id=copy.id;
    commit(doc.objects.size(),{},std::move(copy),id,"OBJECT DUPLICATED");
}

void EditorSession::deleteObject() {
    if (auto* current=object())
        commit(static_cast<std::size_t>(current-doc.objects.data()),*current,{},{},"OBJECT DELETED");
}

} // namespace novacore::editor
