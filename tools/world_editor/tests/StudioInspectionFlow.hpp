#pragma once
#include "ui/studio/StudioInspection.hpp"

namespace novacore::editor {
// Uses the same catalog and cooked mesh as the Content texture sample.
inline bool studioInspectionFlow(const AssetBrowser& browser,render::Renderer& renderer) {
    using namespace world;
    EditorSession e;
    e.doc={kWorldMeshSchemaVersion,"surface",{
        {"a","First",{0,0,4},WorldMeshInstance{"bench"}},
        {"b","Second",{0,0,4},WorldMeshInstance{"bench"}}}};
    e.select("b");
    e.select("a",SelectionMode::Extend);
    const auto selection=e.selectionOrder();
    WorldMeshResources meshes(renderer);
    StudioPanelState panels;
    panels.probe=panels.inspectSurface=true;
    StudioInspection inspector;
    StudioFrame frame;
    auto& io=ImGui::GetIO();
    const auto size=io.DisplaySize;
    cost::View view{{},static_cast<unsigned>(size.x),static_cast<unsigned>(size.y),{0,0,size.x,size.y}};
    view.camera.position={};
    bool costs=false;
    const auto draw=[&] {
        ImGui::NewFrame();
        panels.probes.clear();
        frame={};
        inspector.draw(e,panels,browser,meshes,view,{},frame,true,costs);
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
    if (!click("inspect-diagnostics")||widget("inspect-counters-unknown")==panels.probes.end()||
        !click("inspect-diagnostics")||!click("inspect-bounds")||inspector.bounds) return false;
    if (widget("inspect-inside")==panels.probes.end()||!click("inspect-catalog")||
        !click("inspect-texture.oak")||!meshes.showingTexture()||!frame.surfacePreview) return false;
    const auto ticket=frame.surfacePreview;
    if (!click("inspect-apply")||e.cursor||e.dirty||!click("inspect-before")||frame.surfacePreview||
        !click("inspect-after")||!frame.surfacePreview||frame.surfacePreview==ticket) return false;
    inspector.submitted=ticket;
    draw();
    if (!click("inspect-apply")||e.cursor||!click("inspect-cancel")||meshes.textureTrial()||e.dirty) return false;
    if (!click("inspect-catalog")||!click("inspect-texture.oak")) return false;
    inspector.submitted=frame.surfacePreview;
    draw();
    if (!click("inspect-apply")||meshes.textureTrial()||e.cursor!=1||e.object()->textureAssetId!="oak"||
        !e.doc.objects[1].textureAssetId.empty()||e.selectionOrder()!=selection) return false;
    e.undo(); draw();
    if (e.dirty||!e.object()->textureAssetId.empty()||e.selectionOrder()!=selection) return false;
    view.camera.yawDegrees=180;
    draw();
    if (widget("inspect-outside")==panels.probes.end()||
        widget("inspect-geometry")==panels.probes.end()) return false;
    view={}; draw();
    // The catalog fixture has one indexed triangle and no reduced streams.
    // A missing submitted frame invalidates visibility, never the source.
    const auto unprojected=cost::inspect(*e.object(),browser,meshes,view);
    if (unprojected.known||unprojected.visible||unprojected.geometryLevel()||
        unprojected.triangles!=cost::detail::Counts{1,1,1}||
        widget("inspect-unknown")==panels.probes.end()||widget("inspect-geometry")==panels.probes.end()||
        widget("inspect-reused-1")==panels.probes.end()||widget("inspect-reused-2")==panels.probes.end()||
        widget("inspect-object-gpu-unavailable")==panels.probes.end())
        return false;
    e.doc.objects.push_back({"missing","Unknown",{0,0,4},WorldMeshInstance{"absent"}});
    e.select("missing"); draw();
    return widget("inspect-geometry")==panels.probes.end()&&widget("inspect-no-geometry")!=panels.probes.end()&&
        widget("inspect-unknown")!=panels.probes.end()&&!costs&&!e.dirty&&!e.cursor&&e.request==FileRequest::None;
}
} // namespace novacore::editor
