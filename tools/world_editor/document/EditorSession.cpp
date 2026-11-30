#include "document/EditorSession.hpp"
#include <algorithm>
#include <cmath>
#include <utility>

namespace novacore::editor {
using namespace world;
using math::Vec3;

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

void EditorSession::select(std::string id) {
    numericRow.reset(); selected=std::move(id);
}

void EditorSession::refreshDirty() { dirty=revision!=savedRevision; }

void EditorSession::apply(const Edit& edit,bool forward) {
    const auto& from=forward?edit.before:edit.after;
    const auto& to=forward?edit.after:edit.before;
    auto it=doc.objects.begin()+static_cast<std::ptrdiff_t>(edit.index);
    if (from && to) *it=*to;
    else if (from) doc.objects.erase(it);
    else if (to) doc.objects.insert(it,*to);
    select(forward?edit.afterSelection:edit.beforeSelection);
    revision=forward?edit.afterRevision:edit.beforeRevision;
    doc.schemaVersion=forward?edit.afterSchema:edit.beforeSchema;
    if (firstRow>=doc.objects.size()) firstRow=0;
    refreshDirty();
}

void EditorSession::commit(std::size_t index,std::optional<WorldObject> before,
                std::optional<WorldObject> after,std::string selection,std::string message) {
    history.erase(history.begin()+static_cast<std::ptrdiff_t>(cursor),history.end());
    const unsigned version=after&&std::holds_alternative<WorldMeshInstance>(after->data)?kWorldMeshSchemaVersion:doc.schemaVersion;
    Edit edit{index,std::move(before),std::move(after),selected,std::move(selection),revision,nextRevision++,doc.schemaVersion,version};
    apply(edit,true);
    history.push_back(std::move(edit));
    if (history.size()>historyLimit) history.erase(history.begin());
    cursor=history.size();
    status=std::move(message);
}

void EditorSession::undo() {
    if (!cursor) { status="NOTHING TO UNDO"; return; }
    apply(history[--cursor],false); status="UNDONE";
}

void EditorSession::redo() {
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
    const auto version=std::holds_alternative<WorldMeshInstance>(changed.data)?kWorldMeshSchemaVersion:doc.schemaVersion;
    if (auto error=validateWorldDocument({version,doc.id,{changed}})) {
        status=*error; return false;
    }
    return true;
}

void EditorSession::setValue(unsigned row,float amount) {
    auto* current=object();
    if (!current) return;
    auto changed=*current;
    auto* v=component(changed,row);
    if (!v || *v==amount) return;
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

std::string EditorSession::newId() {
    std::string id;
    do { id="box-"+std::to_string(nextId++); } while (findWorldObject(doc,id));
    return id;
}

void EditorSession::addBox() {
    if (doc.objects.size()>=kWorldObjectLimit) { status="OBJECT LIMIT"; return; }
    const auto id=newId();
    commit(doc.objects.size(),{},WorldObject{id,"New box",{0,0.5F,2},WorldBox{}},id,"BOX ADDED");
}

bool EditorSession::addMesh(std::string assetId,Vec3 position,Vec3 rotationDegrees) {
    if (doc.objects.size()>=kWorldObjectLimit) { status="OBJECT LIMIT"; return false; }
    const auto id=newId();
    WorldObject mesh{id,assetId,position,WorldMeshInstance{assetId,rotationDegrees}};
    if (!valid(mesh)) return false;
    commit(doc.objects.size(),{},std::move(mesh),id,"STATIC MESH PLACED - NONBLOCKING");
    pendingMesh.reset();
    return true;
}
void EditorSession::duplicateObject() {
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

void EditorSession::beginDrag(unsigned axis,float mx,float my,float dx,float dy,float metres) {
    if (auto* current=object()) {
        numericRow.reset(); drag=AxisDrag{*current,axis,mx,my,dx,dy,metres};
    }
}

void EditorSession::updateDrag(float mx,float my) {
    if (!drag) return;
    auto* current=object();
    if (!current) return;
    const auto& d=*drag;
    const float length2=d.dx*d.dx+d.dy*d.dy;
    if (length2<1) return;
    const float delta=std::round(((mx-d.mouseX)*d.dx+(my-d.mouseY)*d.dy)/length2*d.metres/snap)*snap;
    auto changed=d.original;
    *component(changed,d.axis)+=delta;
    if (valid(changed)) { *current=std::move(changed); status="TRANSLATE / RELEASE TO APPLY"; }
}

void EditorSession::finishDrag(bool cancel) {
    if (!drag) return;
    auto original=std::move(drag->original); drag.reset();
    auto* current=object();
    if (!current) return;
    auto changed=*current;
    *current=original;
    if (cancel) { status="TRANSLATION CANCELLED"; return; }
    if (math::length(changed.position-original.position)>0)
        commit(static_cast<std::size_t>(current-doc.objects.data()),std::move(original),std::move(changed),selected,"TRANSLATED");
}

} // namespace novacore::editor
