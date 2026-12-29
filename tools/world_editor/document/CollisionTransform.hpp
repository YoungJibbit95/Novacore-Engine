#pragma once
#include "document/GroupTransform.hpp"

namespace novacore::editor::group {
// Legacy building cores remain opt-in. Fitted proxies and explicit box IDs
// follow their owner on every model operation, including direct inspector edits.
inline bool followsModel(std::string_view ending) {
    return ending.empty()||ending.starts_with(".collider.");
}

inline const WorldObject* linkedModel(const EditorSession& e,const WorldObject& part) {
    const auto id=body::owner(part,e.projectLinks());
    if (id.empty()) return body::detached(part)?nullptr:colliderModel(e.doc,part);
    const auto* model=world::findWorldObject(e.doc,id);
    return model&&std::holds_alternative<world::WorldMeshInstance>(model->data)?model:nullptr;
}

// A custom collision shape has a single model pivot. Preserve hand edits,
// including offsets, instead of re-fitting from the source mesh on every edit.
inline std::vector<ObjectDelta> modelParts(const EditorSession& e,const WorldObject& model) {
    std::vector<ObjectDelta> result;
    if (e.projectMapSource||!std::holds_alternative<world::WorldMeshInstance>(model.data)) return result;
    const auto& objects=e.doc.objects;
    const auto index=static_cast<std::size_t>(&model-objects.data());
    buildings(e,[&](auto owner,auto row,auto ending) {
        if (owner!=index||!followsModel(ending)) return;
        if (result.empty()) result.push_back({index,model,model});
        result.push_back({row,objects[row],objects[row]});
    });
    return result;
}

inline bool resizeModel(EditorSession& editor,std::vector<ObjectDelta>& parts,math::Vec3 scale) {
    const auto& original=*parts.front().before;
    const auto& mesh=std::get<world::WorldMeshInstance>(original.data);
    math::Vec3 ratio{scale.x/mesh.scale.x,scale.y/mesh.scale.y,scale.z/mesh.scale.z};
    const auto angles=mesh.rotationDegrees;
    if (std::abs(ratio.x-ratio.y)>1.e-6F||std::abs(ratio.x-ratio.z)>1.e-6F) {
        if (angles.x!=0||angles.z!=0||std::remainder(angles.y,90.F)!=0) {
            editor.status="Use the uniform scale handle for a rotated collider model.";
            return false;
        }
        if (std::remainder(angles.y,180.F)!=0) std::swap(ratio.x,ratio.z);
    }
    const auto scaled=[&](math::Vec3 p) -> math::Vec3 { return {p.x*ratio.x,p.y*ratio.y,p.z*ratio.z}; };
    for (auto& delta:parts) {
        auto& next=*delta.after;
        next=*delta.before;
        if (auto* box=std::get_if<world::WorldBox>(&next.data)) {
            next.position=original.position+scaled(next.position-original.position);
            box->halfExtents=scaled(box->halfExtents);
        } else std::get<world::WorldMeshInstance>(next.data).scale=scale;
        if (!editor.valid(next)) return false;
    }
    return true;
}
} // namespace novacore::editor::group
