#pragma once
#include "ui/studio/StudioCostController.hpp"
#include <fstream>

namespace novacore::editor {

// Integrated ImGui + real cooked geometry. An unreviewed draw cannot enter
// history, even if a different trial on the same selection was submitted.
inline bool studioCostFlow(const std::filesystem::path& root,render::Renderer& renderer) {
    using namespace world;
    std::ofstream(root/"costs.json")<<R"({"assets":[
        {"id":"source","kind":"mesh","cooked":"spare.glb","tags":["object:Market"]},
        {"id":"target","kind":"mesh","cooked":"spare.glb","tags":["object:Market"]},
        {"id":"wide","kind":"mesh","cooked":"cost-wide.glb","tags":["object:Market"]},
        {"id":"extra","kind":"mesh","cooked":"spare.glb","tags":["object:Plants"]}
    ]})";
    AssetBrowser browser;
    if (browser.load("costs.json",root)) return false;
    EditorSession e;
    e.doc={kWorldMeshCollisionSchemaVersion,"market",{
        {"a","Frame",{0,0,6},WorldMeshInstance{"source",{},{1,1,1},false}},
        {"a.collider.1","Post",{0,0,6},WorldBox{{.2F,1,.2F},true}},
        {"b","Roof",{1,0,6},WorldMeshInstance{"source",{},{1,1,1},true}},
        {"c","Flower",{-2,0,6},WorldMeshInstance{"extra"}}
    }};
    e.select("c");
    e.select("b",SelectionMode::Extend);
    e.select("a",SelectionMode::Extend);
    const auto selection=e.selectionOrder();
    if (selection.size()!=4) return false;
    auto& io=ImGui::GetIO();
    const auto size=io.DisplaySize;
    cost::View view{{},static_cast<unsigned>(size.x),static_cast<unsigned>(size.y),{0,0,size.x,size.y}};
    view.camera.position={};
    WorldMeshResources meshes(renderer);
    StudioPanelState panels;
    panels.probe=true;
    cost::StudioCostController controller;
    controller.panel.open=true;
    StudioFrame frame;
    const auto draw=[&] {
        ImGui::NewFrame();
        panels.probes.clear();
        frame={};
        controller.draw(e,browser,meshes,view,panels,frame,true);
        ImGui::Render();
    };
    const auto click=[&](std::string_view key) {
        const auto it=std::ranges::find(panels.probes,key,&StudioWidgetProbe::id);
        if (it==panels.probes.end()) return false;
        const auto r=it->logicalRect;
        io.AddMousePosEvent(r.x+r.w/2,r.y+r.h/2); draw();
        io.AddMouseButtonEvent(0,true); draw();
        io.AddMouseButtonEvent(0,false); draw(); draw(); draw();
        return true;
    };
    draw(); draw();
    // The second model has an implicit blocking shape. Replacing it with
    // a wider mesh would silently change collision even with the same flag.
    if (!click("cost-option-wide")||meshes.replacement()||e.cursor||
        e.status.find("Movement bounds differ")==std::string::npos) return false;
    if (!click("cost-option-target")||!meshes.showingReplacement()||
        meshes.replacement()->changes().size()!=2||!frame.costPreview) return false;
    const auto ticket=frame.costPreview;
    if (!click("cost-apply")||e.cursor||!click("cost-before")||frame.costPreview||
        meshes.showingReplacement()||!click("cost-after")||!meshes.showingReplacement()||
        frame.costPreview==ticket||!click("cost-cancel")||e.dirty||e.cursor||meshes.replacement()) return false;
    controller.submitted=ticket;
    if (!click("cost-option-target")||!click("cost-apply")||e.cursor||!frame.costPreview) return false;
    controller.submitted=frame.costPreview;
    draw();
    if (!click("cost-apply")||e.cursor!=1||e.history.back().changes.size()!=2||meshes.replacement()||
        e.selectionOrder()!=selection||!group::colliderModel(e.doc,e.doc.objects[1])) return false;
    const auto asset=[&](std::size_t row){return std::get<WorldMeshInstance>(e.doc.objects[row].data).assetId;};
    if (asset(0)!="target"||asset(2)!="target"||asset(3)!="extra") return false;
    e.undo();
    return !e.cursor&&!e.dirty&&e.selectionOrder()==selection&&asset(0)=="source"&&asset(2)=="source"&&
        asset(3)=="extra"&&group::colliderModel(e.doc,e.doc.objects[1]);
}
} // namespace novacore::editor
