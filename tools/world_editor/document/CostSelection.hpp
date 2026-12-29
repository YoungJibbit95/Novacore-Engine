#pragma once
#include "assets/Meadow.hpp"
#include "document/Assembly.hpp"
#include "viewport/WorldCost.hpp"
#include <algorithm>

namespace novacore::editor::cost {

// Keep the chosen model active, even if a linked box was the previous pivot.
// selectGeometry adds the complete building or custom collision set.
inline bool selectGroup(EditorSession& editor,const std::string& worldId) {
    if (!buildingEditable(editor)) {
        editor.status="Finish the current operation or open a World JSON document.";
        return false;
    }
    const auto& objects=editor.doc.objects;
    const auto* pivot=world::findWorldObject(editor.doc,worldId);
    if (!pivot||!groupGeometry(*pivot)) {
        editor.status="Choose an existing model or a linked part.";
        return false;
    }
    if (std::holds_alternative<world::WorldBox>(pivot->data)) {
        group::buildings(editor,[&](auto model,auto body,auto) {
            if (objects[body].id==worldId) pivot=&objects[model];
        });
    }
    std::vector<std::size_t> rows;
    const auto prefix=assembly::instanceOf(pivot->id);
    if (!prefix.empty()&&assembly::partKey(std::string_view(pivot->id).substr(prefix.size()))) {
        for (std::size_t i=0;i<objects.size();++i) {
            const auto& o=objects[i];
            if (!groupGeometry(o)||!o.id.starts_with(prefix)||
                !assembly::partKey(std::string_view(o.id).substr(prefix.size()))) continue;
            rows.push_back(i);
            if (std::holds_alternative<world::WorldBox>(pivot->data)&&
                std::holds_alternative<world::WorldMeshInstance>(o.data)) pivot=&o;
        }
    } else if (meadowSelection(*pivot)) {
        for (std::size_t i=0;i<objects.size();++i)
            if (objects[i].name==pivot->name&&std::holds_alternative<world::WorldMeshInstance>(objects[i].data))
                rows.push_back(i);
    } else rows.push_back(static_cast<std::size_t>(pivot-objects.data()));
    if (editor.selected!=pivot->id) editor.select(pivot->id);
    return editor.selectGeometry(rows,false,true);
}

// A cost report is ranked by expense. Resolve its hits back to document
// order, checking both identities before changing the current selection.
inline bool selectInstances(EditorSession& editor,std::string_view asset,const Report* visible=nullptr) {
    if (!buildingEditable(editor)||asset.empty()) {
        editor.status="Finish the current operation and choose a model in World.";
        return false;
    }
    const auto& objects=editor.doc.objects;
    std::vector<bool> included(objects.size(),!visible);
    if (visible) for (const auto& hit:visible->items) {
        if (hit.asset!=asset) continue;
        const auto* mesh=hit.row<objects.size()?std::get_if<world::WorldMeshInstance>(&objects[hit.row].data):nullptr;
        if (!mesh||mesh->assetId!=asset||objects[hit.row].id!=hit.id) {
            editor.status="World geometry changed. Refresh the cost view.";
            return false;
        }
        included[hit.row]=true;
    }
    std::vector<std::size_t> rows;
    bool keepActive=false;
    for (std::size_t i=0;i<objects.size();++i) {
        if (!included[i]) continue;
        const auto* mesh=std::get_if<world::WorldMeshInstance>(&objects[i].data);
        if (!mesh||mesh->assetId!=asset) continue;
        rows.push_back(i);
        keepActive|=objects[i].id==editor.selected;
    }
    if (rows.empty()) {
        editor.status=visible?"No matching instances in view.":"No matching instances in this map.";
        return false;
    }
    if (!keepActive) editor.select(objects[rows.back()].id);
    return editor.selectGeometry(rows,false,true);
}
} // namespace novacore::editor::cost
