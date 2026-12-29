#pragma once
#include "document/EditorSession.hpp"
#include "document/GroupTransform.hpp"
#include "viewport/EditorCamera.hpp"
#include <algorithm>
#include <array>
#include <cmath>
#include <set>
#include <unordered_set>

namespace novacore::editor {

enum class ArrangeMode { Move, Copy, Align };
enum class ArrangePivot { Active, Center, Base };

struct ArrangeSettings {
    ArrangeMode mode=ArrangeMode::Copy;
    ArrangePivot pivot=ArrangePivot::Active;
    math::Vec3 offset{};
    float yaw{};
    int copies=1;
    bool snapPivot=false;
    bool startAtWidth=false;
    int axis=0,edge=1; // world X/Y/Z and minimum/center/maximum
};

// A preview owns immutable candidates, never pointers into the document or
// catalog. The source index resolves the mesh/material for each transient draw.
struct Arrangement {
    static constexpr int repeatLimit=16;
    const EditorSession* owner{}; // Identity only. Never dereferenced.
    std::uint64_t generation{},revision{},selection{};
    unsigned firstId{},nextId{};
    ArrangeMode mode{};
    std::size_t sourceCount{},requested{};
    // A project kit is a frozen source, independent of the destination's selection.
    std::shared_ptr<const WorldDocument> kit;
    // A row of assemblies is committed in one edit. An update replaces only
    // the indicated instance, even when just one of its parts is selected.
    bool assembly=false;
    std::string instance;
    std::vector<std::size_t> replaced;
    math::Vec3 start{},end{};
    std::vector<std::size_t> sources;
    std::vector<WorldObject> objects;
    ViewExtent sourceBounds,previewBounds;
    math::Vec3 pivot{};
    std::string error;
    [[nodiscard]] bool ready() const { return error.empty()&&!objects.empty(); }
    // The preview uses the same object budget as the resulting scene.
    // Only copies add geometry. Moves and alignments replace every source.
    [[nodiscard]] bool replacesSources() const {
        return (mode!=ArrangeMode::Copy||!instance.empty())&&ready();
    }
    [[nodiscard]] bool hides(const EditorSession& e,const WorldObject& o) const {
        return replacesSources()&&(instance.empty()?e.selectionRank(o.id)!=0:o.id.starts_with(instance));
    }
    [[nodiscard]] bool current(const EditorSession& e) const {
        return owner==&e&&generation==e.documentGeneration&&revision==e.revision&&selection==e.selectionVersion()&&
            firstId==e.nextId && sourceCount==e.doc.objects.size() && !e.projectMapSource &&
            !e.drag&&!e.numericRow&&!e.pendingMesh&&!e.wall.active&&e.request==FileRequest::None;
    }
    bool apply(EditorSession& e) const {
        if (!ready()||!current(e)||objects.size()!=sources.size()) {
            e.status="Preview expired. Reopen Arrange."; return false;
        }
        const bool copy=mode==ArrangeMode::Copy;
        if (assembly&&(!kit||!copy||requested!=objects.size())) return false;
        if (kit&&!assembly&&(!copy||objects.size()!=kit->objects.size())) return false;
        const auto& source=kit?*kit:e.doc;
        const auto capacity=e.room()+replaced.size();
        if (copy&&objects.size()>capacity) {
            e.status=objectBudgetError(objects.size(),capacity); return false;
        }
        std::vector<ObjectDelta> changes;
        changes.reserve(objects.size()+replaced.size());
        // Keep stable IDs in their original rows on a variant edit. Delete
        // unmatched rows in reverse order before appending newly added parts.
        std::unordered_map<std::string_view,std::size_t> old;
        for (auto it=replaced.rbegin();it!=replaced.rend();++it) {
            if (!assembly||instance.empty()||*it>=sourceCount||!groupGeometry(e.doc.objects[*it])||
                !e.doc.objects[*it].id.starts_with(instance)) return false;
            old.emplace(e.doc.objects[*it].id,*it);
        }
        std::vector<std::size_t> added;
        SelectionOrder after;
        if (!copy) after=e.selectionOrder();
        for (std::size_t i=0;i<objects.size();++i) {
            if (sources[i]>=source.objects.size()) return false;
            const auto& original=source.objects[sources[i]];
            if ((!kit&&!e.selectionRank(original.id))||!groupGeometry(original)) return false;
            if (assembly&&!instance.empty()) {
                if (!objects[i].id.starts_with(instance)) return false;
                if (auto match=old.find(objects[i].id);match!=old.end()) {
                    changes.push_back({match->second,e.doc.objects[match->second],objects[i]});
                    old.erase(match);
                } else added.push_back(i);
                after.push_back(objects[i].id);
            } else if (copy) {
                changes.push_back({sourceCount-replaced.size()+i,{},objects[i]});
                after.push_back(objects[i].id);
            } else {
                if (original.id!=objects[i].id) return false;
                changes.push_back({sources[i],original,objects[i]});
            }
        }
        for (auto it=replaced.rbegin();it!=replaced.rend();++it)
            if (old.contains(e.doc.objects[*it].id)) changes.push_back({*it,e.doc.objects[*it],{}});
        auto row=sourceCount-old.size();
        for (auto i:added) changes.push_back({row++,{},objects[i]});
        e.nextId=nextId;
        const auto action=assembly?(instance.empty()?"Placed assemblies / ":"Updated assembly / "):
            kit?"Placed kit "+kit->id+" / ":copy?"Copied ":mode==ArrangeMode::Align?"Aligned ":"Moved ";
        e.commitOrdered(std::move(changes),std::move(after),action+std::to_string(objects.size())+" objects",
                        std::max(e.doc.schemaVersion,source.schemaVersion));
        return true;
    }
};

namespace arrange {
using math::Vec3;
inline float& component(Vec3& vector,int axis) {
    return axis==0?vector.x:axis==1?vector.y:vector.z;
}
inline float edge(ViewExtent extent,int axis,int which) {
    const auto lo=component(extent.low,axis),hi=component(extent.high,axis);
    return which==0?lo:which==2?hi:(lo+hi)*0.5F;
}
inline float normalized(float value) {
    const auto r=std::fmod(value,360.F);
    return r<0?r+360.F:r;
}

// Reject coincident geometry even when two instances have different names,
// material overrides or collision flags. This is not a physics intersection test.
using Pose=std::pair<std::string_view,std::array<float,9>>;
inline Pose pose(const WorldObject& o) {
    const auto p=o.position;
    if (const auto* box=std::get_if<world::WorldBox>(&o.data)) {
        const auto h=box->halfExtents;
        return {{},{p.x,p.y,p.z,h.x,h.y,h.z,0,0,0}};
    }
    const auto& mesh=std::get<world::WorldMeshInstance>(o.data);
    const auto s=mesh.scale,r=mesh.rotationDegrees;
    return {mesh.assetId,{p.x,p.y,p.z,s.x,s.y,s.z,normalized(r.x),normalized(r.y),normalized(r.z)}};
}

} // namespace arrange

// Bounds is a read-only catalog lookup. No file loads during planning.
// Called only when settings or the source selection change.
template<class Bounds>
[[nodiscard]] Arrangement planArrangement(const EditorSession& editor,const ArrangeSettings& settings,Bounds bounds,
                                          std::shared_ptr<const WorldDocument> kit={}) {
    using namespace world;
    using math::Vec3;
    Arrangement plan;
    plan.owner=&editor;
    plan.generation=editor.documentGeneration;
    plan.revision=editor.revision;
    plan.selection=editor.selectionVersion();
    plan.firstId=plan.nextId=editor.nextId;
    plan.sourceCount=editor.doc.objects.size();
    plan.mode=settings.mode;
    plan.kit=std::move(kit);
    const auto fail=[&](std::string error) {
        plan.error=std::move(error);
        return std::move(plan);
    };
    if (editor.projectMapSource) return fail("Group tools require a World JSON document.");
    if (!plan.current(editor)) return fail("Finish the current operation first.");
    const auto& source=plan.kit?*plan.kit:editor.doc;
    const auto count=plan.kit?source.objects.size():editor.selectionOrder().size();
    if (plan.kit&&(settings.mode!=ArrangeMode::Copy||settings.copies!=1||settings.startAtWidth))
        return fail("Place one independent kit at a time.");
    if (!count) return fail("Select boxes or meshes first.");
    const bool copy=settings.mode==ArrangeMode::Copy;
    const bool align=settings.mode==ArrangeMode::Align;
    if (align&&count<2) return fail("Align needs at least two objects.");
    const int copies=copy?settings.copies:1;
    if (copies<1||copies>Arrangement::repeatLimit) return fail("Choose 1 to 16 copies.");
    plan.requested=count*static_cast<std::size_t>(copies);
    if (copy&&plan.requested>editor.room()) return fail(objectBudgetError(plan.requested,editor.room()));
    auto offset=settings.offset;
    const float grid=editor.placement.gridStep;
    if (!std::isfinite(settings.yaw)||std::abs(settings.yaw)>360.F||!std::isfinite(offset.x)||
        !std::isfinite(offset.y)||!std::isfinite(offset.z)||!(grid>0)||!std::isfinite(grid)||
        settings.axis<0||settings.axis>2||settings.edge<0||settings.edge>2)
        return fail("Enter a finite offset and a rotation between -360 and 360 degrees.");

    const auto& all=source.objects;
    const auto rankOf=[&](std::size_t i) { return plan.kit?i+1:editor.selectionRank(all[i].id); };
    std::vector<std::size_t> rows(count,all.size());
    std::vector<ViewExtent> extents(count);
    std::unordered_set<std::string_view> byId;
    if (copy) {
        byId.reserve(editor.doc.objects.size());
        for (const auto& o:editor.doc.objects) byId.emplace(o.id);
    }
    bool boxes=false;
    for (std::size_t i=0;i<all.size();++i) {
        const auto& object=all[i];
        const auto rank=rankOf(i);
        if (!rank) continue;
        if (!groupGeometry(object)) return fail("Protected marker or reference. Use Select hits for geometry only.");
        const auto* local=bounds(object);
        if (!local&&(std::holds_alternative<WorldMeshInstance>(object.data)||!object.textureAssetId.empty()))
            return fail("Asset unavailable for "+object.id+". Resolve it before arranging.");
        boxes|=std::holds_alternative<WorldBox>(object.data);
        rows[rank-1]=i;
        extents[rank-1].include(object,local);
        plan.sourceBounds.include(object,local);
    }
    if (std::ranges::find(rows,all.size())!=rows.end()) return fail("Selection is stale.");
    if (boxes&&!align&&std::remainder(settings.yaw,90.F)!=0)
        return fail("Axis-aligned boxes support quarter turns only.");
    if (settings.startAtWidth) offset.x=plan.sourceBounds.high.x-plan.sourceBounds.low.x;
    const auto& active=all[rows.back()];
    auto pivot=active.position;
    if (settings.pivot!=ArrangePivot::Active) {
        pivot=(plan.sourceBounds.low+plan.sourceBounds.high)*0.5F;
        if (settings.pivot==ArrangePivot::Base) pivot.y=plan.sourceBounds.low.y;
    }
    // In kit mode XYZ specifies a world destination. Snap the destination
    // itself, then translate the chosen local anchor to it exactly once.
    if (!plan.kit) plan.pivot=pivot;

    // One lookup pass, including links where the selected piece is the core.
    std::vector<std::size_t> parent(count);
    std::vector<std::string_view> suffix(count);
    for (std::size_t j=0;j<count;++j) parent[j]=j;
    group::buildings(source,[&](auto model,auto part,auto ending) {
        const auto m=rankOf(model),p=rankOf(part);
        if (!m&&!p) return;
        if (!m||!p||align) {
            plan.error=align?"Linked parts cannot be aligned separately.":
                "Select the model with its collision parts. For buildings, enable Include linked parts.";
            return;
        }
        parent[p-1]=m-1;
        suffix[p-1]=ending;
    },plan.kit?nullptr:editor.projectLinks());
    if (!plan.error.empty()) return plan;

    WorldDocument batch{std::max(editor.doc.schemaVersion,source.schemaVersion),editor.doc.id,{}};
    batch.objects.reserve(plan.requested);
    plan.sources.reserve(plan.requested);
    bool changed=copy;
    for (int step=1;step<=copies;++step) {
        auto shift=offset*static_cast<float>(step);
        if (!align&&settings.snapPivot) {
            for (int axis=0;axis<3;++axis) {
                auto& delta=arrange::component(shift,axis);
                const auto anchor=arrange::component(plan.pivot,axis);
                delta=std::round((anchor+delta)/grid)*grid-anchor;
            }
        }
        if (plan.kit) shift=shift-pivot;
        const float angle=settings.yaw*static_cast<float>(step);
        std::vector<std::string> ids(count);
        if (copy) for (std::size_t j=0;j<count;++j) if (suffix[j].empty()) {
            auto& id=ids[j];
            do { id="box-"+std::to_string(plan.nextId++); }
            while (byId.contains(id)||std::ranges::any_of(group::suffixes,
                [&](auto ending){return byId.contains(id+std::string(ending));}));
        }
        for (std::size_t j=0;j<count;++j) {
            const auto& original=all[rows[j]];
            auto object=original;
            if (copy) {
                if (suffix[j].empty()) {
                    object.id=ids[j];
                    if (parent[j]!=j&&!body::setOwner(object,ids[parent[j]]))
                        return fail("Cannot store the body link for "+original.id+". Shorten its name.");
                } else object.id=ids[parent[j]]+std::string(suffix[j]);
                // A manual copy must not join its source's procedural field.
                if (object.name.starts_with("Meadow ")) object.name="Copy of "+object.name;
            }
            if (align) {
                const auto reference=arrange::edge(extents.back(),settings.axis,settings.edge);
                arrange::component(object.position,settings.axis)+=reference-arrange::edge(extents[j],settings.axis,settings.edge);
            } else {
                group::turn(object,pivot,angle);
                object.position=object.position+shift;
            }
            changed|=arrange::pose(object)!=arrange::pose(original);
            plan.previewBounds.include(object,bounds(original));
            plan.sources.push_back(rows[j]);
            batch.objects.push_back(std::move(object));
        }
    }
    if (!changed) return fail("No change. Choose an offset or a different alignment.");
    if (auto error=validateWorldDocument(batch)) return fail(*error);
    std::set<arrange::Pose> poses;
    for (const auto& candidate:batch.objects)
        if (!poses.insert(arrange::pose(candidate)).second) return fail("Two planned objects would coincide.");
    for (const auto& other:editor.doc.objects) {
        if (!groupGeometry(other)||(!copy&&editor.selectionRank(other.id))) continue;
        if (poses.contains(arrange::pose(other))) return fail("Duplicate geometry at "+other.id+". Change the offset.");
    }
    plan.objects=std::move(batch.objects);
    return plan;
}
} // namespace novacore::editor
