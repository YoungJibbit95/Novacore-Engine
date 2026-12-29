#pragma once

#include "ui/studio/StudioArrange.hpp"
#include "viewport/EditorViewport.hpp"

namespace novacore::editor {

// The outline budget must never truncate the objects in the preview.
inline bool largeMoveContract(const WorldMeshResources& meshes) {
    EditorSession e;
    e.doc={world::kWorldMeshSchemaVersion,"large-move",{}};
    std::vector<std::size_t> rows;
    for (std::size_t i=0;i<EditorSession::outlineLimit+2;++i) {
        rows.push_back(i);
        e.doc.objects.push_back({"part-"+std::to_string(i),"Wall",{2.F*static_cast<float>(i),0,0},
                                 world::WorldBox{{.5F,1,.5F},true}});
    }
    if (!e.selectGeometry(rows,false)) return false;
    StudioArrange draft;
    draft.settings.mode=ArrangeMode::Move;
    draft.settings.offset.y=3;
    draft.rebuild(e,&meshes);
    const auto& plan=*draft.plan;
    if (!plan.replacesSources()) return false;
    auto frame=frameFor(e,{},Layout(1280,720),false,-1,-1,&meshes,&plan);
    if (!frame.worldBoxes.empty()||!meshes.appendArrangement(e,plan,frame)||frame.worldBoxes.size()!=rows.size())
        return false;
    for (const auto i:rows) {
        const auto center=frame.worldBoxes[i].center;
        if (center.x!=e.doc.objects[i].position.x||center.y!=3.F||e.doc.objects[i].position.y!=0.F) return false;
    }
    // The mouse-follow option is off. Numeric Apply has to wait for the
    // viewport acknowledgment as well, even when the candidate is valid.
    StudioPanelState panels;
    panels.probe=true;
    StudioFrame ui;
    auto& io=ImGui::GetIO();
    const auto draw=[&] {
        ImGui::NewFrame();
        panels.probes.clear();
        const bool closed=draft.draw(e,panels,&meshes,0,true,ui);
        ImGui::Render();
        return closed;
    };
    const auto apply=[&] {
        const auto button=std::ranges::find(panels.probes,"arrange-apply",&StudioWidgetProbe::id);
        if (button==panels.probes.end()) return false;
        const auto r=button->logicalRect;
        io.AddMousePosEvent(r.x+r.w/2,r.y+r.h/2); draw();
        io.AddMouseButtonEvent(0,true); draw();
        io.AddMouseButtonEvent(0,false);
        return draw();
    };
    draw(); draw();
    if (apply()||e.cursor||e.dirty||!draft.plan) return false;
    draft.shown=draft.plan;
    draw();
    if (!apply()||e.cursor!=1||e.history.back().changes.size()!=rows.size()) return false;
    e.undo();
    return !e.cursor&&!e.dirty&&e.doc.objects.back().position.y==0;
}

// Use the UI suite's real cooked mesh, a 2x framebuffer and a raised plane.
// The accepted copy must be the same immutable draft used for both draws.
inline bool studioArrangeContract(const AssetBrowser& browser,render::Renderer& renderer) {
    using namespace world;
    EditorSession e;
    e.doc={kWorldMeshSchemaVersion,"placement",{
        {"shop","Store",{1,2,3},WorldMeshInstance{"spare"}},
        {"shop-core","Wall",{4,3,2},WorldBox{{2,1,.5F},true}},
        {"start","Start",{},WorldMarker{"spawn"}}
    }};
    const std::size_t rows[]{0,2};
    if (!e.selectGeometry(rows,false,true)||e.selectionOrder()!=SelectionOrder{"shop-core","shop"}) return false;
    WorldMeshResources meshes(renderer);
    if (!largeMoveContract(meshes)) return false;
    meshes.refresh(browser,e);
    StudioArrange draft;
    draft.follow=true;
    draft.settings.snapPivot=true;
    draft.shownCamera.position={8,6,-5};
    draft.shownCamera.pitchDegrees=-45;
    NativeInput native;
    native.focused=true;
    native.width=640; native.height=400;
    native.pixelWidth=draft.shownWidth=1280;
    native.pixelHeight=draft.shownHeight=800;
    StudioFrame frame;
    frame.viewportPixels=draft.shownRegion={240,120,700,460};
    frame.pointerBlocked=frame.keyboardBlocked=false;
    draft.rebuild(e,&meshes);
    const auto initial=draft.plan;
    auto& io=ImGui::GetIO();
    const auto tick=[&] {
        ImGui::NewFrame();
        const bool committed=draft.track(e,&meshes,native,frame);
        ImGui::Render();
        return committed;
    };
    io.AddMousePosEvent(320,200);
    if (tick()||draft.plan!=initial) return false; // over an overlapping window
    frame.dropBlocked=false;
    native.pixelWidth=960;
    if (tick()||draft.plan!=initial) return false;
    native.pixelWidth=1280;
    io.AddKeyEvent(ImGuiKey_R,true);
    if (tick()) return false;
    io.AddKeyEvent(ImGuiKey_R,false);
    if (tick()||!draft.plan||!draft.plan->ready()||draft.plan==initial) return false;
    const auto active=draft.plan;
    render::RenderFrameInfo draws;
    if (!meshes.appendArrangement(e,*active,draws)||draws.worldBoxes.size()!=1||
        draws.worldMeshes.size()!=1||draws.worldLines.size()!=12) return false;
    const auto& mesh=draws.worldMeshes.front();
    const auto& core=active->objects.front();
    if (mesh.yawDegrees!=90||mesh.position.x!=8||mesh.position.y!=2||mesh.position.z!=-1||
        core.position.x!=7||core.position.y!=3||core.position.z!=-4||
        std::get<WorldBox>(core.data).halfExtents.x!=.5F) return false;
    const auto click=[&] {
        io.AddMouseButtonEvent(0,true);
        const bool accepted=tick();
        io.AddMouseButtonEvent(0,false);
        (void)tick();
        return accepted;
    };
    draft.shown=initial;
    if (click()||e.cursor||e.dirty||e.nextId!=1||e.doc.objects.size()!=3) return false;
    draft.shown=active;
    if (!click()||draft.plan||e.cursor!=1||e.doc.objects.size()!=5||e.selectionOrder().size()!=2||
        e.selected!=active->objects.back().id||e.doc.objects[3].id!=e.selected+"-core") return false;
    e.undo();
    if (e.dirty||e.doc.objects.size()!=3||e.selected!="shop") return false;
    e.redo();
    if (e.doc.objects.size()!=5||e.object()->position.x!=mesh.position.x||
        std::get<WorldMeshInstance>(e.object()->data).rotationDegrees.y!=mesh.yawDegrees) return false;

    // Missing references stay inspectable, without suppressing a valid
    // neighbor. Use the same submitted-preview check for each repeat.
    palettes::State library;
    library.library.palettes.push_back({"Garden",{{true,"absent"},{false,"unknown"},{false,"spare"}}});
    palettes::inspect(library,browser,meshes,e);
    if (library.rows.size()!=3||library.rows[0].error.empty()||library.rows[1].error.empty()||
        !library.rows[2].error.empty()||library.rows[2].count!=1) return false;
    if (palettes::select(library,0,browser,meshes,e)||meshes.kit()||
        !palettes::select(library,2,browser,meshes,e)||!meshes.kit()||e.cursor!=1) return false;
    draft.painting=draft.repeat=true;
    draft.settings.pivot=ArrangePivot::Base;
    draft.settings.offset={0,0,0};
    draft.rebuild(e,&meshes,true);
    for (int i=0;i<2;++i) {
        io.AddMousePosEvent(i?282.F:268.F,200.F);
        if (tick()||!draft.plan||!draft.plan->ready()||draft.plan->objects.size()!=1) return false;
        const auto candidate=draft.plan;
        if (click()||e.cursor!=static_cast<std::size_t>(i+1)) return false;
        draft.shown=candidate;
        if (!click()||!draft.plan||draft.plan==candidate||
            e.cursor!=static_cast<std::size_t>(i+2)||e.selected!=candidate->objects.front().id) return false;
    }
    const auto selection=e.selected;
    e.undo();
    if (e.cursor!=2||e.doc.objects.size()!=6||e.selected==selection) return false;
    e.redo();
    return e.cursor==3&&e.doc.objects.size()==7&&e.selected==selection;
}
} // namespace novacore::editor
