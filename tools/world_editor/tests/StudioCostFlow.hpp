#pragma once
#include "ui/studio/StudioCostController.hpp"
#include "ui/studio/StudioInspection.hpp"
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
    StudioInspection inspector;
    bool enabled=true;
    controller.panel.open=true;
    StudioFrame frame;
    const auto draw=[&] {
        ImGui::NewFrame();
        panels.probes.clear();
        frame={};
        if (panels.inspectSurface)
            inspector.draw(e,panels,browser,meshes,view,{},frame,enabled,controller.panel.open);
        else controller.draw(e,browser,meshes,view,panels,frame,enabled);
        ImGui::Render();
    };
    const auto widget=[&](std::string_view key) {
        return std::ranges::find(panels.probes,key,&StudioWidgetProbe::id);
    };
    const auto click=[&](std::string_view key) {
        const auto it=widget(key);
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
    if (e.cursor||e.dirty||e.selectionOrder()!=selection||asset(0)!="source"||asset(2)!="source"||
        asset(3)!="extra"||!group::colliderModel(e.doc,e.doc.objects[1])) return false;

    // Both rows use the same source. A held press cannot migrate to a new pivot.
    e.output=root/"cost-inspection.world.json";
    if (!e.save()) return false;
    draw(); draw();
    enabled=false;
    if (!click("cost-inspect")||panels.inspectSurface||!controller.panel.open) return false;
    enabled=true;
    draw();
    const auto inspect=widget("cost-inspect");
    if (inspect==panels.probes.end()) return false;
    const auto press=inspect->logicalRect;
    io.AddMousePosEvent(press.x+press.w/2,press.y+press.h/2); draw();
    io.AddMouseButtonEvent(0,true); draw();
    e.select("b");
    io.AddMouseButtonEvent(0,false); draw(); draw();
    // Project .map meshes can be ranked and focused, but their material
    // editor is unavailable. Do not offer an action that would do nothing.
    e.projectMapSource="project mesh";
    draw();
    if (widget("cost-focus")==panels.probes.end()||widget("cost-inspect")!=panels.probes.end()||
        !controller.panel.open||panels.inspectSurface||e.selected!="b") return false;
    e.projectMapSource.reset(); draw();
    if (panels.inspectSurface||!click("cost-pick-a")||e.selected!="a"||
        !click("cost-inspect")||controller.panel.open||widget("inspect-instance-a")==panels.probes.end()||
        !e.selectionRank("a.collider.1")||panels.frameSelectionRequested) return false;
    if (!click("inspect-costs")||panels.inspectSurface||!click("cost-pick-b")||e.selected!="b"||
        !click("cost-inspect")||widget("inspect-instance-b")==panels.probes.end()||
        widget("inspect-instance-a")!=panels.probes.end()||controller.panel.open||e.dirty||e.cursor) return false;
    e.select({}); draw();
    if (panels.inspectSurface||widget("inspect-geometry")!=panels.probes.end()) return false;
    io.DisplaySize={1280,720};
    controller.panel.open=true; draw(); draw();
    if (!click("cost-pick-a")||!click("cost-inspect")||!panels.inspectSurface) return false;
    // At 720p the return path stays keyboard-operable. The sidebar can
    // request inspection while the costs window is already showing.
    controller.panel.open=true;
    draw(); draw();
    if (controller.panel.open||!click("inspect-costs")) return false;
    // A mouse click hides the navigation cursor. Navigate away from the
    // default item and back before exercising keyboard activation.
    const auto focused=ImGui::GetCurrentContext()->NavId;
    io.AddKeyEvent(ImGuiMod_Shift,true);
    io.AddKeyEvent(ImGuiKey_Tab,true); draw();
    io.AddKeyEvent(ImGuiKey_Tab,false);
    io.AddKeyEvent(ImGuiMod_Shift,false); draw(); draw();
    if (!focused||ImGui::GetCurrentContext()->NavId==focused) return false;
    io.AddKeyEvent(ImGuiKey_Tab,true); draw();
    io.AddKeyEvent(ImGuiKey_Tab,false); draw(); draw();
    if (ImGui::GetCurrentContext()->NavId!=focused||!ImGui::GetCurrentContext()->NavCursorVisible) return false;
    io.AddKeyEvent(ImGuiKey_Enter,true); draw();
    io.AddKeyEvent(ImGuiKey_Enter,false); draw(); draw(); draw();
    io.DisplaySize=size;
    if (!panels.inspectSurface||controller.panel.open||widget("inspect-instance-a")==panels.probes.end()||
        widget("inspect-geometry")==panels.probes.end()||panels.frameSelectionRequested) return false;
    const auto generation=e.documentGeneration;
    e.reload(); draw();
    return e.documentGeneration>generation&&e.selected.empty()&&!panels.inspectSurface&&!controller.panel.open&&
        widget("inspect-geometry")==panels.probes.end()&&!e.dirty&&!e.cursor&&!meshes.replacement()&&!meshes.textureTrial();
}
} // namespace novacore::editor
