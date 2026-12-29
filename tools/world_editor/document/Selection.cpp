#include "document/EditorSession.hpp"
#include "document/CollisionTransform.hpp"
#include <algorithm>
#include <utility>
#include <unordered_set>

namespace novacore::editor {

std::size_t EditorSession::selectionRank(const std::string& id) const {
    const auto it=ranks_.find(id);
    return it==ranks_.end()?0:it->second;
}

void EditorSession::restoreSelection(const SelectionOrder& order) {
    ++selectionVersion_;
    numericRow.reset();
    order_=order;
    // Include a model's custom bodies even after a filtered selection or a
    // history edit. A body alone stays editable. Keep the active pivot last.
    if (!projectMapSource&&!order_.empty()) {
        std::unordered_set<std::string_view> chosen(order.begin(),order.end());
        SelectionOrder missing;
        group::buildings(*this,[&](auto model,auto part,auto ending) {
            if (group::followsModel(ending)&&chosen.contains(doc.objects[model].id)&&
                !chosen.contains(doc.objects[part].id)) missing.push_back(doc.objects[part].id);
        });
        order_.insert(order_.end()-1,missing.begin(),missing.end());
    }
    ranks_.clear();
    for (std::size_t i=0;i<order_.size();++i) ranks_.emplace(order_[i],i+1);
    selected=order_.empty()?std::string{}:order_.back();
}

void EditorSession::select(std::string id,SelectionMode mode) {
    if (id.empty() && mode!=SelectionMode::Replace) return;
    if (!id.empty() && !world::findWorldObject(doc,id)) return;
    finishDrag(true);
    numericRow.reset();
    if (mode==SelectionMode::Extend && selectionRank(id)) return;
    ++selectionVersion_;
    if (mode==SelectionMode::Replace) {
        order_.clear();
        ranks_.clear();
    } else if (selectionRank(id)) {
        // Toggling off a model also removes the boxes selected with it.
        // Otherwise the next gesture would act on a split group.
        std::unordered_set<std::string_view> removed{id};
        if (!projectMapSource) group::buildings(*this,[&](auto model,auto part,auto ending) {
            if (group::followsModel(ending)&&doc.objects[model].id==id)
                removed.insert(doc.objects[part].id);
        });
        std::erase_if(order_,[&](const auto& member){return removed.contains(member);});
        restoreSelection(order_);
        return;
    }
    if (!id.empty()) {
        order_.push_back(id);
        ranks_.emplace(id,order_.size());
    }
    selected=std::move(id);
    if (!selected.empty()&&!projectMapSource&&std::holds_alternative<world::WorldMeshInstance>(object()->data))
        restoreSelection(order_);
}

bool EditorSession::selectGeometry(std::span<const std::size_t> rows,bool extend,bool includeLinked) {
    if (drag||numericRow||pendingMesh||wall.active||request!=FileRequest::None||projectMapSource) {
        status="Finish the current operation or open a World JSON document"; return false;
    }
    SelectionOrder result;
    result.reserve(rows.size()+(extend?order_.size():0));
    std::size_t skipped=0,matched=0;
    bool keepPivot=false;
    const auto include=[&](const WorldObject& o) {
        if (!groupGeometry(o)) { ++skipped; return; }
        if (o.id==selected) keepPivot=true;
        else result.push_back(o.id);
    };
    if (extend) {
        // Keep the existing order and pivot. Never carry a system selection
        // into a geometry-only operation.
        for (const auto& id:order_) result.push_back(id);
        for (const auto& o:doc.objects) if (selectionRank(o.id)&&!groupGeometry(o)) {
            status="Selection includes a marker or reference. Use Select hits instead."; return false;
        }
    }
    std::size_t last=0;
    bool first=true;
    for (const auto row:rows) {
        if (row>=doc.objects.size()||(!first&&row<=last)) {
            status="Refresh the hierarchy before selecting"; return false;
        }
        first=false;
        last=row;
        const auto& object=doc.objects[row];
        if (groupGeometry(object)) ++matched;
        if (!extend||!selectionRank(object.id)) include(object);
    }
    if (!matched) { status="No editable boxes or meshes matched"; return false; }
    std::size_t linked=0;
    if (includeLinked) {
        std::vector<bool> chosen(doc.objects.size());
        for (auto row:rows) chosen[row]=true;
        if (extend) for (std::size_t i=0;i<doc.objects.size();++i)
            chosen[i]=chosen[i]||selectionRank(doc.objects[i].id);
        std::vector<std::pair<std::size_t,std::size_t>> parts;
        group::buildings(*this,[&](auto model,auto part,auto) {
            parts.emplace_back(model,part);
            if (chosen[part]&&!chosen[model]) {
                include(doc.objects[model]); chosen[model]=true; ++linked;
            }
        });
        for (const auto& [model,part]:parts) if (chosen[model]&&!chosen[part]) {
            include(doc.objects[part]); ++linked;
        }
        // Leave the last actual hit as pivot, even if its hidden core followed it.
        if (!keepPivot&&(!extend||order_.empty())&&linked) {
            const auto pivot=result.end()-static_cast<std::ptrdiff_t>(linked+1);
            std::rotate(pivot,pivot+1,result.end());
        }
    }
    if (extend&&!order_.empty()) {
        const auto pivot=result.begin()+static_cast<std::ptrdiff_t>(order_.size()-1);
        std::rotate(pivot,pivot+1,result.end());
    } else if (keepPivot) result.push_back(selected);
    if (order_!=result) restoreSelection(result);
    status=std::to_string(order_.size())+" selected";
    if (linked) status+=" / "+std::to_string(linked)+" linked";
    if (skipped) status+=" / "+std::to_string(skipped)+" protected";
    return true;
}

bool EditorSession::selectMeshInstances(std::string_view assetId) {
    if (assetId.empty() || drag) return false;
    SelectionOrder matches;
    bool keepActive=false;
    for (const auto& object:doc.objects) {
        const auto* mesh=std::get_if<world::WorldMeshInstance>(&object.data);
        if (!mesh || mesh->assetId!=assetId) continue;
        if (object.id==selected) keepActive=true;
        else matches.push_back(object.id);
    }
    // Stable document order with the current pivot last, if it belongs.
    if (keepActive) matches.push_back(selected);
    if (matches.empty()) return false;
    pendingMesh.reset();
    wall.leave();
    restoreSelection(matches);
    status="SELECTED "+std::to_string(matches.size())+" MESH INSTANCE(S)";
    return true;
}

// Resolve persistent IDs once per gesture in document order. The transaction
// itself follows selection order, independent of filtering or object indices.
std::vector<ObjectDelta> EditorSession::translationTargets() {
    if (!projectMapSource) {
        bool split=false;
        group::buildings(*this,[&](auto model,auto part,auto) {
            split|=bool(selectionRank(doc.objects[model].id))!=bool(selectionRank(doc.objects[part].id));
        });
        if (split) {
            status="Select the whole model including its collision parts";
            return {};
        }
    }
    std::vector<ObjectDelta> targets(order_.size());
    for (std::size_t i=0;i<doc.objects.size();++i) {
        const auto& object=doc.objects[i];
        const auto rank=selectionRank(object.id);
        if (!rank) continue;
        auto& target=targets[rank-1];
        if (target.before) { status="AMBIGUOUS SELECTION"; return {}; }
        target={i,object,object};
    }
    if (std::ranges::any_of(targets,[](const auto& t){return !t.before;})) {
        status="SELECTION NO LONGER IN DOCUMENT";
        return {};
    }
    return targets;
}

bool EditorSession::prepareTranslation(std::vector<ObjectDelta>& group,math::Vec3 to,math::Vec3 from) {
    if (group.empty()) return false;
    // Subtract the active pivot first. A small inspector value must survive
    // even when moving a selection from the edge of the world to the origin.
    const auto translate=[](float initial,float pivot,float destination) {
        return static_cast<float>((static_cast<double>(initial)-pivot)+destination);
    };
    for (auto& delta:group) {
        // Always start at pointer-down, even after multiple snapped previews.
        const auto start=delta.before->position;
        const math::Vec3 p{translate(start.x,from.x,to.x),translate(start.y,from.y,to.y),translate(start.z,from.z,to.z)};
        auto& previous=delta.after->position;
        if (p.x==previous.x && p.y==previous.y && p.z==previous.z) continue;
        previous=p;
        if (!valid(*delta.after)) return false;
    }
    return true;
}

void EditorSession::commitTranslation(std::vector<ObjectDelta> group) {
    const bool moved=std::ranges::any_of(group,[](const auto& delta) {
        const auto a=delta.before->position,b=delta.after->position;
        return a.x!=b.x || a.y!=b.y || a.z!=b.z;
    });
    if (!moved) { status="POSITION UNCHANGED"; return; }
    commitChanges(std::move(group),selected,"SELECTION MOVED",doc.schemaVersion);
}

} // namespace novacore::editor
