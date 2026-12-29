#pragma once
#include "document/BodyLinks.hpp"
#include "document/BuildingSelection.hpp"
#include "document/GroupTransform.hpp"
#include <unordered_map>
#include <unordered_set>
#include <utility>

namespace novacore::editor::body {
// Resolve the complete request before submitting a single history edit.
// In particular, never turn a fitted, invisible .collider into a normal box.
inline bool editLinks(EditorSession& e,const std::string& modelId,const std::vector<std::string>& bodyIds) {
    const auto fail=[&](std::string message) { e.status=std::move(message); return false; };
    if (!buildingEditable(e)) return fail("Finish editing or open a World JSON document.");
    if (bodyIds.empty()) return fail("Choose one or more collision boxes.");
    const auto& objects=e.doc.objects;
    std::unordered_map<std::string_view,std::size_t> rows;
    rows.reserve(objects.size());
    for (std::size_t i=0;i<objects.size();++i)
        if (!rows.emplace(objects[i].id,i).second) return fail("Ambiguous object ID: "+objects[i].id);
    const bool release=modelId.empty();
    if (!release) {
        const auto model=rows.find(modelId);
        if (model==rows.end()||!std::holds_alternative<world::WorldMeshInstance>(objects[model->second].data))
            return fail("Choose a model to own the collision boxes.");
    }

    std::unordered_set<std::string_view> requested;
    std::vector<ObjectDelta> changes;
    changes.reserve(bodyIds.size());
    for (const auto& id:bodyIds) {
        const auto row=rows.find(id);
        if (row==rows.end()||!requested.insert(id).second) return fail("Missing or repeated box: "+id);
        const auto& box=objects[row->second];
        const auto* shape=std::get_if<world::WorldBox>(&box.data);
        if (!shape||(!release&&!shape->blocksMovement)) return fail("Expected a blocking box: "+id);
        for (auto ending:group::colliderEnds)
            if (id.ends_with(ending)) return fail("Fitted collision IDs are protected: "+id);
        const auto previous=owner(box,e.projectLinks());
        if (release) {
            if (previous.empty()) return fail("Box is not linked: "+id);
        } else {
            if (previous==modelId) continue;
            if (!previous.empty()) return fail("Detach "+id+" from "+std::string(previous)+" first.");
        }
        auto next=box;
        if (!setOwner(next,modelId)) return fail("Cannot store the link. Check the name length of "+id+".");
        if (!e.valid(next)) return false;
        changes.push_back({row->second,box,std::move(next)});
    }
    if (changes.empty()) return fail("All chosen boxes already belong to this model.");
    if (!release) {
        bool structure=false;
        group::buildings(e,[&](auto,auto part,auto ending) {
            if (!ending.empty()&&requested.contains(objects[part].id)) structure=true;
        });
        if (structure) return fail("A building part cannot be reassigned separately.");
    }
    const auto count=std::to_string(changes.size());
    e.commitChanges(std::move(changes),release?e.selected:modelId,
        (release?"Detached ":"Linked ")+count+" collision box(es)",e.doc.schemaVersion);
    return true;
}

inline bool assign(EditorSession& e,const std::string& modelId,const std::vector<std::string>& bodyIds) {
    if (modelId.empty()) { e.status="Choose a model first."; return false; }
    return editLinks(e,modelId,bodyIds);
}
inline bool detach(EditorSession& e,const std::vector<std::string>& bodyIds) {
    return editLinks(e,{},bodyIds);
}
} // namespace novacore::editor::body
