#pragma once
#include "document/BuildingSelection.hpp"
#include "document/GroupTransform.hpp"
#include "novacore/assets/GltfDocument.hpp"
#include <map>

namespace novacore::editor::collision {
enum class Shape { Box, Treads, UpX, DownX, UpZ, DownZ };

struct Bounds {
    math::Vec3 low{},high{};
    bool populated=false;
    void add(math::Vec3 p) {
        if (!populated) { low=high=p; populated=true; return; }
        low={std::min(low.x,p.x),std::min(low.y,p.y),std::min(low.z,p.z)};
        high={std::max(high.x,p.x),std::max(high.y,p.y),std::max(high.z,p.z)};
    }
};

// Fit only indexed triangle vertices, using the exact same basis as picking.
// Rotating the eight corners of a local AABB exaggerates irregular rocks.
inline bool fit(const WorldObject& model,const assets::GltfMeshData& geometry,
                Shape shape,std::array<Bounds,2>& out) {
    const auto* mesh=std::get_if<world::WorldMeshInstance>(&model.data);
    if (!mesh) return false;
    const auto axes=gizmoBasis(model,true);
    const auto point=[&](math::Vec3 p) {
        return model.position+axes[0]*(p.x*mesh->scale.x)+axes[1]*(p.y*mesh->scale.y)+axes[2]*(p.z*mesh->scale.z);
    };
    struct Level { Bounds bounds; double area{}; };
    std::map<int,Level> levels;
    Bounds all;
    for (const auto& primitive:geometry.primitives) {
        if (primitive.indices.size()%3) return false;
        for (std::size_t i=0;i<primitive.indices.size();i+=3) {
            std::array<math::Vec3,3> tri;
            for (std::size_t k=0;k<3;++k) {
                const auto ix=primitive.indices[i+k];
                if (ix>=primitive.positions.size()) return false;
                const auto p=tri[k]=point(primitive.positions[ix]);
                if (!(std::abs(p.x)<=world::kWorldCoordinateLimit&&std::abs(p.y)<=world::kWorldCoordinateLimit&&
                      std::abs(p.z)<=world::kWorldCoordinateLimit)) return false;
                all.add(p);
            }
            if (shape!=Shape::Treads) continue;
            const auto a=tri[1]-tri[0],b=tri[2]-tri[0];
            const double area=(a.z*b.x-a.x*b.z)*.5;
            if (area<=0||std::abs(a.y)>.001F||std::abs(b.y)>.001F) continue;
            auto& level=levels[static_cast<int>(std::round(tri[0].y*1000.F))];
            level.area+=area;
            for (auto v:tri) level.bounds.add(v);
        }
    }
    if (!all.populated) return false;
    out={all,all};
    if (shape==Shape::Box) return true;
    if (shape==Shape::Treads) {
        // Prefer broad upward faces over bevels or a railing. On a longer
        // flight take the uppermost pair, independent of triangulation noise.
        double largest=0;
        for (const auto& entry:levels) largest=std::max(largest,entry.second.area);
        unsigned found=0;
        for (auto it=levels.rbegin();it!=levels.rend();++it) {
            const auto& level=it->second;
            if (level.area<largest*.25||level.bounds.high.y-all.low.y<.002F) continue;
            if (found==2) { ++found; break; }
            out[1-found++]=level.bounds;
        }
        if (found<2) return false;
        const auto& l=out[0]; const auto& h=out[1];
        const auto rise=h.high.y-l.high.y;
        const float overlapX=std::min(l.high.x,h.high.x)-std::max(l.low.x,h.low.x);
        const float overlapZ=std::min(l.high.z,h.high.z)-std::max(l.low.z,h.low.z);
        const float width=std::min(l.high.x-l.low.x,h.high.x-h.low.x);
        const float depth=std::min(l.high.z-l.low.z,h.high.z-h.low.z);
        const auto adjacent=[](float overlap,float length){return overlap<=.002F&&overlap>=-.35F*length;};
        if (rise<.002F||!((adjacent(overlapX,width)&&overlapZ>.5F*depth)||
                         (adjacent(overlapZ,depth)&&overlapX>.5F*width))) return false;
        const auto base=found>2?std::max(all.low.y,l.high.y-rise):all.low.y;
        for (auto& tread:out) tread.low.y=base;
        return true;
    }
    const auto mid=(all.low+all.high)*.5F;
    out[0].high.y=mid.y;
    if (shape==Shape::UpX) out[0].high.x=out[1].low.x=mid.x;
    if (shape==Shape::DownX) out[0].low.x=out[1].high.x=mid.x;
    if (shape==Shape::UpZ) out[0].high.z=out[1].low.z=mid.z;
    if (shape==Shape::DownZ) out[0].low.z=out[1].high.z=mid.z;
    return true;
}

inline bool apply(EditorSession& editor,const assets::GltfMeshData& geometry,Shape shape) {
    const auto* model=editor.object();
    if (!buildingEditable(editor)||!model||!std::holds_alternative<world::WorldMeshInstance>(model->data)||
        buildingParts(editor.doc,*model)) return false;
    const auto& doc=editor.doc;
    const auto parts=group::colliders(doc,*model);
    const std::size_t count=shape==Shape::Box?1:2;
    std::size_t previous=0;
    for (std::size_t i=0;i<parts.size();++i) {
        if (parts[i]) ++previous;
        else if (world::findWorldObject(doc,model->id+std::string(group::colliderEnds[i]))) {
            editor.status="Collision ID is already in use.";
            return false;
        }
    }
    if (editor.selectionOrder().size()!=previous+1) {
        editor.status="Select just the model and its bodies."; return false;
    }
    if (count>previous+editor.room()) {
        editor.status=objectBudgetError(count-previous,editor.room()); return false;
    }
    std::array<Bounds,2> bounds;
    if (!fit(*model,geometry,shape,bounds)) {
        editor.status=shape==Shape::Treads?"No clear pair of treads. Choose a rise direction.":"Cannot fit this mesh.";
        return false;
    }
    auto owner=*model;
    std::get<world::WorldMeshInstance>(owner.data).blocksMovement=false;
    const auto index=[&](const WorldObject* o){return static_cast<std::size_t>(o-doc.objects.data());};
    std::vector<ObjectDelta> changes{{index(model),*model,owner}};
    std::size_t end=doc.objects.size();
    for (std::size_t i=0;i<count;++i) {
        const auto& b=bounds[i];
        WorldObject next{model->id+std::string(group::colliderEnds[i]),"Collision "+std::to_string(i+1),
                         (b.low+b.high)*.5F,world::WorldBox{(b.high-b.low)*.5F,true}};
        if (!editor.valid(next)) return false;
        if (parts[i]) changes.push_back({index(parts[i]),*parts[i],next});
        else changes.push_back({end++,{},next});
    }
    if (count==1&&parts[1]) changes.push_back({index(parts[1]),*parts[1],{}});
    editor.commitChanges(std::move(changes),model->id,count==1?"Fitted one collision box":"Fitted two collision steps",
                         world::kWorldMeshCollisionSchemaVersion);
    return true;
}
} // namespace novacore::editor::collision
