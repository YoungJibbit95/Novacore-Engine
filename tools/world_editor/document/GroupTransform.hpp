#pragma once

#include "document/EditorSession.hpp"
#include <algorithm>
#include <array>
#include <cmath>
#include <numbers>
#include <string_view>
#include <unordered_map>

namespace novacore::editor::group {
// A manual Ctrl/Shift pick can add a system object after Select hits. Guard
// the same World gestures without changing single marker or native map edits.
inline bool protectedSelection(EditorSession& editor) {
    if (editor.projectMapSource||editor.selectionOrder().size()<2) return false;
    for (const auto& o:editor.doc.objects) if (!groupGeometry(o)&&editor.selectionRank(o.id)) {
        editor.status="Selection includes a marker or reference. Use Select hits instead.";
        return true;
    }
    return false;
}

// A facade, blocking core and optional opening share one persistent ID stem.
inline constexpr std::array<std::string_view,2> colliderEnds{".collider.1",".collider.2"};
inline constexpr std::array<std::string_view,5> suffixes{
    "-core","-core.lintel","-core.jamb",colliderEnds[0],colliderEnds[1]};

// Only an untextured, blocking child of a mesh with its default collider
// explicitly disabled is a collision proxy. Unrelated boxes remain visible.
inline bool customMesh(const WorldObject& o) {
    const auto* mesh=std::get_if<world::WorldMeshInstance>(&o.data);
    return mesh&&mesh->blocksMovement==false;
}
inline std::string_view colliderStem(const WorldObject& o) {
    const auto* box=std::get_if<world::WorldBox>(&o.data);
    if (!box||!box->blocksMovement||!o.textureAssetId.empty()) return {};
    for (auto ending:colliderEnds) if (o.id.ends_with(ending))
        return std::string_view(o.id).substr(0,o.id.size()-ending.size());
    return {};
}
inline const WorldObject* colliderModel(const WorldDocument& doc,const WorldObject& part) {
    const auto stem=colliderStem(part);
    if (stem.empty()) return nullptr;
    const auto* model=world::findWorldObject(doc,stem);
    return model&&customMesh(*model)?model:nullptr;
}
using Colliders=std::array<const WorldObject*,2>;
inline Colliders colliders(const WorldDocument& doc,const WorldObject& model) {
    Colliders result{};
    if (customMesh(model)) for (std::size_t i=0;i<result.size();++i) {
        const auto* part=world::findWorldObject(doc,model.id+std::string(colliderEnds[i]));
        if (part&&colliderStem(*part)==model.id) result[i]=part;
    }
    return result;
}
inline bool hasColliders(const WorldDocument& doc,const WorldObject& model) {
    const auto parts=colliders(doc,model);
    return parts[0]||parts[1];
}

// Visit real links without treating similarly named scenery as a building.
template<class Visit>
void buildings(const world::WorldDocument& doc,Visit visit,const BodyLinks* project=nullptr) {
    std::unordered_map<std::string_view,std::size_t> models;
    for (std::size_t i=0;i<doc.objects.size();++i)
        if (std::holds_alternative<world::WorldMeshInstance>(doc.objects[i].data))
            models.emplace(doc.objects[i].id,i);
    for (std::size_t i=0;i<doc.objects.size();++i) {
        const auto& object=doc.objects[i];
        const auto* box=std::get_if<world::WorldBox>(&object.data);
        if (!box) continue;
        // An empty ending means the body owns its ID. Never derive such an
        // ID from the mesh or let a stale link fall back to a legacy suffix.
        const auto owner=body::owner(object,project);
        if (!owner.empty()||body::detached(object)) {
            if (const auto model=models.find(owner);model!=models.end())
                visit(model->second,i,std::string_view{});
            continue;
        }
        if (!box->blocksMovement) continue;
        const std::string_view id=object.id;
        for (auto ending:suffixes) if (id.ends_with(ending)) {
            const auto model=models.find(id.substr(0,id.size()-ending.size()));
            if (model!=models.end()&&(!ending.starts_with(".collider.")||
                (object.textureAssetId.empty()&&customMesh(doc.objects[model->second]))))
                visit(model->second,i,ending);
            break;
        }
    }
}

template<class Visit>
void buildings(const EditorSession& e,Visit visit) {
    buildings(e.doc,visit,e.projectLinks());
}

// World yaw is the outermost rotation in T * Ry * Rx * Rz * S. In particular
// a box remains axis aligned only at quarter turns. Start from the frozen pose
// for each preview so a return to zero restores the original bits.
inline void turn(world::WorldObject& object,math::Vec3 pivot,float degrees) {
    if (std::remainder(degrees,360.F)==0) return;
    const float radians=degrees*std::numbers::pi_v<float>/180.F;
    float c=std::cos(radians),s=std::sin(radians);
    if (std::remainder(degrees,90.F)==0) { c=std::round(c); s=std::round(s); }
    const double x=static_cast<double>(object.position.x)-pivot.x;
    const double z=static_cast<double>(object.position.z)-pivot.z;
    object.position.x=static_cast<float>(pivot.x+x*c+z*s);
    object.position.z=static_cast<float>(pivot.z+z*c-x*s);
    if (auto* mesh=std::get_if<world::WorldMeshInstance>(&object.data))
        mesh->rotationDegrees.y=std::remainder(mesh->rotationDegrees.y+degrees,360.F);
    else if (std::remainder(degrees,180.F)!=0) {
        auto& half=std::get<world::WorldBox>(object.data).halfExtents;
        std::swap(half.x,half.z);
    }
}
} // namespace novacore::editor::group
