#include "app/EditorApplication.hpp"
#include "ui/studio/StudioDrawData.hpp"
#include "ui/studio/StudioChrome.hpp"
#include "ui/studio/StudioAssetBrowser.hpp"
#include "ui/studio/StudioReplacement.hpp"
#include "assets/AssetPreview.hpp"
#include "assets/WorldMeshResources.hpp"
#include "ui/studio/StudioTheme.hpp"
#include "ui/studio/StudioNumericField.hpp"
#include "ui/studio/StudioUi.hpp"
#include "ui/studio/StudioPanels.hpp"
#include "tests/ProjectMapUiContracts.hpp"
#include "tests/StudioAssetDragContracts.hpp"
#include "tests/StudioArrangeContracts.hpp"
#include "tests/StudioCostFlow.hpp"
#include "tests/StudioInspectionFlow.hpp"
#include "document/EditorSession.hpp"
#include "input/EditorKeymap.hpp"
#include "input/InputRouting.hpp"
#include "viewport/MeshPlacement.hpp"
#include "workspaces/StudioWorkspace.hpp"
#include "workspaces/WorkspaceTabs.hpp"
#include "workspaces/character/CharacterPreview.hpp"
#include "imgui.h"
#include <algorithm>
#include <chrono>
#include <fstream>
#include <iostream>

namespace novacore::editor {

bool studioAgentContract();
bool studioShadingContract();
bool studioShadingMenuContract();
bool studioRenderBarContract();
bool studioLightingPreviewContract();
bool studioLightingButtonsContract();
bool sceneHierarchyFilterContract();
bool sceneHierarchyInteractionContract();
bool studioConstructionContract();
bool takeInspectorContract();
void writeStudioTriangleFixture(const std::filesystem::path& file);
void writeStudioWideFixture(const std::filesystem::path& file);
void writeStudioSurfaceFixture(const std::filesystem::path& root);

namespace {
bool workspaceTabPressContract() {
    auto& io=ImGui::GetIO();
    WorkspaceState workspace;
    workspace.active=Workspace::Character;
    StudioPanelState panels;
    panels.probe=true;
    const auto frame=[&](bool enabled=true) {
        ImGui::NewFrame();
        panels.probes.clear();
        drawWorkspaceTabs(workspace,panels,enabled);
        ImGui::Render();
    };
    // Let ImGui measure the tabs and apply the requested initial workspace.
    for (int i=0;i<3;++i) frame();
    const auto animation=std::ranges::find(panels.probes,"workspace.animation",&StudioWidgetProbe::id);
    if (animation==panels.probes.end()||workspace.active!=Workspace::Character) return false;
    const auto rect=animation->logicalRect;
    const auto clickFromOutside=[&](bool enabled) {
        io.AddMousePosEvent(rect.x,rect.y+rect.h+40);
        frame(enabled);
        // A fast pointer can arrive over the tab on the same frame as down.
        io.AddMousePosEvent(rect.x+rect.w/2,rect.y+rect.h/2);
        io.AddMouseButtonEvent(0,true);
        frame(enabled);
        io.AddMouseButtonEvent(0,false);
        frame(enabled);
    };
    clickFromOutside(false);
    frame();
    if (workspace.active!=Workspace::Character) return false;
    clickFromOutside(true);
    return workspace.active==Workspace::Animation;
}

bool toolbarHistoryContract() {
    EditorSession editor;
    EditorKeymap keys;
    render::Renderer renderer;
    CharacterPreview character(renderer);
    AssetPreview preview(renderer);
    bool costs=false;
    StudioPanelState panels;
    panels.probe=true;
    auto& io=ImGui::GetIO();
    const auto frame=[&](Workspace workspace,bool enabled) {
        ImGui::NewFrame();
        panels.probes.clear();
        drawStudioHeader(editor,keys,workspace,nullptr,nullptr,panels,enabled,enabled);
        drawStudioToolbar(editor,workspace,&preview,character,panels,enabled,enabled,nullptr,&costs);
        drawStudioStatus(editor,workspace,"null");
        ImGui::Render();
    };
    const auto count=editor.doc.objects.size();
    editor.addBox();
    frame(Workspace::World,true);
    frame(Workspace::World,true);
    const auto undo=std::ranges::find(panels.probes,"toolbar-undo",&StudioWidgetProbe::id);
    if (undo==panels.probes.end()) return false;
    const auto click=[&](Rect target,bool enabled) {
        io.AddMousePosEvent(target.x+target.w/2,target.y+target.h/2);
        frame(Workspace::World,enabled);
        io.AddMouseButtonEvent(0,true);
        frame(Workspace::World,enabled);
        io.AddMouseButtonEvent(0,false);
        frame(Workspace::World,enabled);
    };
    const auto undoButton=undo->logicalRect;
    click(undoButton,false);
    if (editor.doc.objects.size()!=count+1||!editor.dirty) return false;
    click(undoButton,true);
    if (editor.doc.objects.size()!=count||editor.dirty||editor.cursor!=0) return false;
    panels.inspectSurface=true;
    const auto open=std::ranges::find(panels.probes,"cost-open",&StudioWidgetProbe::id);
    if (open==panels.probes.end()) return false;
    const auto costButton=open->logicalRect;
    click(costButton,false);
    if (!panels.inspectSurface||costs) return false;
    click(costButton,true);
    if (panels.inspectSurface||!costs) return false;
    frame(Workspace::Character,true);
    return std::ranges::find(panels.probes,"toolbar-undo",&StudioWidgetProbe::id)==panels.probes.end();
}

bool buildingInspectorContract() {
    EditorSession editor;
    editor.doc={world::kWorldMeshSchemaVersion,"studio",{
        {"shop","Store",{},world::WorldMeshInstance{"house"}},
        {"shop-core","Wall",{0,2,0},world::WorldBox{{4,2,2},true}}
    }};
    editor.select("shop");
    EditorKeymap keys;
    StudioPanelState panels;
    panels.probe=true;
    auto& io=ImGui::GetIO();
    const auto frame=[&] {
        ImGui::NewFrame();
        panels.probes.clear();
        ImGui::SetWindowPos("Inspector",{650,10});
        ImGui::SetWindowSize("Inspector",{450,770});
        drawStudioPanels(editor,keys,panels,true,false);
        ImGui::Render();
    };
    const auto click=[&](const char* id) {
        const auto item=std::ranges::find(panels.probes,id,&StudioWidgetProbe::id);
        if (item==panels.probes.end()) { std::cerr<<"Missing "<<id<<'\n'; return false; }
        const auto rect=item->logicalRect;
        io.AddMousePosEvent(rect.x+rect.w/2,rect.y+rect.h/2);
        frame();
        io.AddMouseButtonEvent(0,true);
        frame();
        io.AddMouseButtonEvent(0,false);
        frame();
        frame();
        return true;
    };
    frame();
    frame();
    if (!click("building-core") || editor.selected!="shop-core" ||
        !click("building-select") || editor.selected!="shop" || editor.selectionOrder().size()!=2 ||
        !click("building-transform-menu") || !click("building-turn") || editor.cursor!=1 ||
        std::get<world::WorldMeshInstance>(editor.object()->data).rotationDegrees.y!=90 ||
        !click("building-passage-menu") || !click("building-passage") ||
        editor.cursor!=2 || editor.selectionOrder().size()!=4) return false;
    editor.undo();
    return editor.doc.objects.size()==2 && editor.selectionOrder().size()==2;
}

bool framePlayerStartMenuContract() {
    EditorSession editor;
    EditorKeymap keys;
    StudioPanelState panels;
    panels.probe=true;
    auto& io=ImGui::GetIO();
    const auto frame=[&] {
        ImGui::NewFrame();
        panels.probes.clear();
        drawStudioHeader(editor,keys,Workspace::World,nullptr,nullptr,panels,true,true);
        ImGui::Render();
    };
    const auto click=[&](const char* id) {
        const auto item=std::ranges::find(panels.probes,id,&StudioWidgetProbe::id);
        if (item==panels.probes.end()) return false;
        const auto rect=item->logicalRect;
        io.AddMousePosEvent(rect.x+rect.w/2,rect.y+rect.h/2);
        frame();
        io.AddMouseButtonEvent(0,true);
        frame();
        io.AddMouseButtonEvent(0,false);
        frame();
        frame();
        return true;
    };
    frame();
    frame();
    if (!click("window-menu")||!click("frame-player-start")||!panels.framePlayerStartRequested||
        editor.dirty||editor.revision!=0||!editor.selected.empty()) return false;

    panels.framePlayerStartRequested=false;
    std::erase_if(editor.doc.objects,[](const WorldObject& o) {
        const auto* marker=std::get_if<world::WorldMarker>(&o.data);
        return marker&&marker->type=="spawn";
    });
    frame();
    const bool disabled=click("window-menu")&&click("frame-player-start")&&!panels.framePlayerStartRequested;
    io.AddMousePosEvent(5,725);
    frame();
    io.AddMouseButtonEvent(0,true);
    frame();
    io.AddMouseButtonEvent(0,false);
    frame();
    return disabled;
}

bool committedFieldShortcutContract() {
    auto& io=ImGui::GetIO();
    io.ConfigFlags|=ImGuiConfigFlags_NavEnableKeyboard;
    io.ConfigNavCaptureKeyboard=false;
    EditorKeymap bindings;
    InputRouting router;
    platform::InputSnapshot keys;
    StudioFrame capture;
    InputIntent intent;
    ImVec2 row{};
    float position=1.0F;
    bool editing=false;
    const auto frame=[&]() {
        ImGui::NewFrame();
        ImGui::SetNextWindowPos({40,40});
        ImGui::SetNextWindowSize({300,150});
        ImGui::Begin("Keyboard contract");
        if (const auto value=studioNumericField("Position X",position)) position=*value;
        editing=ImGui::IsItemActive();
        const auto min=ImGui::GetItemRectMin(),max=ImGui::GetItemRectMax();
        row={min.x+10,(min.y+max.y)*0.5F};
        ImGui::End();
        capture.readKeyboardCapture(false,false,false);
        const InputContext context{!capture.keyboardBlocked,true,io.MouseDown[0],false,false,false,capture.keyboardNavigation};
        intent=router.update(bindings,keys,context);
        ImGui::Render();
        keys.beginFrame();
    };
    const auto key=[&](unsigned code,bool down) {
        keys.setButton({platform::InputControlKind::KeyboardKey,static_cast<std::uint16_t>(code)},down,platform::InputDeviceKind::KeyboardMouse);
    };
    const auto saveChord=[&]() {
        key(keyCtrl,true);key('S',true);
        io.AddKeyEvent(ImGuiMod_Ctrl,true);io.AddKeyEvent(ImGuiKey_S,true);frame();
        const bool saved=intent.action==EditorAction::Save;
        key('S',false);key(keyCtrl,false);
        io.AddKeyEvent(ImGuiKey_S,false);io.AddKeyEvent(ImGuiMod_Ctrl,false);frame();
        return saved;
    };
    frame();frame();
    io.AddMousePosEvent(row.x,row.y);frame();
    io.AddMouseButtonEvent(0,true);frame();
    io.AddMouseButtonEvent(0,false);frame();
    io.AddKeyEvent(ImGuiKey_Enter,true);frame();
    io.AddKeyEvent(ImGuiKey_Enter,false);frame();frame();
    io.AddKeyEvent(ImGuiKey_Tab,true);frame();
    io.AddKeyEvent(ImGuiKey_Tab,false);frame();frame();
    if (!editing||!capture.keyboardBlocked||saveChord()) {
        std::cerr<<"Tab field active="<<editing<<" captured="<<capture.keyboardBlocked<<'\n';
        return false;
    }
    io.AddInputCharactersUTF8("7.5");frame();
    io.AddKeyEvent(ImGuiKey_Enter,true);frame();
    io.AddKeyEvent(ImGuiKey_Enter,false);frame();
    io.AddMousePosEvent(630,460);frame();frame();
    if (position!=7.5F||editing||!capture.keyboardNavigation||capture.keyboardBlocked||!saveChord()) {
        std::cerr<<"After Enter position="<<position<<" active="<<editing<<" navigation="<<capture.keyboardNavigation
                 <<" captured="<<capture.keyboardBlocked<<" world="<<(capture.workspace==Workspace::World)
                 <<" changed="<<capture.workspaceChanged<<" help="<<capture.help<<" ImGui nav="<<io.NavVisible
                 <<" want="<<io.WantCaptureKeyboard<<" text="<<io.WantTextInput<<" anyActive="<<ImGui::IsAnyItemActive()<<'\n';
        return false;
    }
    key('B',true);frame();
    if (intent.action) return false;
    key('B',false);key(32,true);io.AddKeyEvent(ImGuiKey_Space,true);frame();
    if (intent.beginCamera) return false;
    key(32,false);io.AddKeyEvent(ImGuiKey_Space,false);frame();
    capture.workspace=Workspace::Character;frame();
    return capture.keyboardBlocked&&!saveChord();
}

bool assetInspectorContract() {
    namespace fs=std::filesystem;
    std::error_code ec;
    const auto root=fs::temp_directory_path(ec)/("novacore-studio-ui-"+std::to_string(std::chrono::steady_clock::now().time_since_epoch().count()));
    if (ec||!fs::create_directory(root,ec)) return false;
    struct Fixture {
        fs::path root;
        ~Fixture(){
            std::error_code e;
            fs::remove(root/"configs/studio/palettes.json",e);
            fs::remove(root/"configs/studio/kits/Benches.kit.json",e);
            fs::remove(root/"configs/studio/kits",e);
            fs::remove(root/"configs/studio",e);
            fs::remove(root/"configs",e);
            for (const auto* file:{"catalog.json","catalog.thumbnails","spare.glb","wide.glb","surface.png",
                                   "costs.json","cost-wide.glb","cost-inspection.world.json"}) fs::remove(root/file,e);
            fs::remove(root,e);
        }
    } fixture{root};
    std::ofstream(root/"catalog.json")<<R"({"assets":[
        {"id":"crate","kind":"mesh","cooked":"crate.glb","dependencies":["paint"],"tags":["object:Storage"]},
        {"id":"paint","kind":"material","source":"paint.json","tags":["surface","object:Walls","category:Surfaces/Paint"],"estimated_bytes":128}
    ]})";
    std::ofstream(root/"catalog.thumbnails",std::ios::binary)<<"NCTH1\npaint\n"<<std::string(40*40*3,'a');
    AssetBrowser browser;
    if (browser.load("catalog.json",root)) return false;

    EditorSession editor;
    const auto initialRevision=editor.revision;
    render::Renderer renderer;
    AssetPreview preview(renderer);
    WorldMeshResources resources(renderer);
    AssetBrowserState state;
    state.objectTag="object:Walls"; state.category="Surfaces/Paint"; state.tag="surface"; state.folder="hidden"; state.kind=2;
    state.search[0]='x'; state.selected="paint";
    if (revealStudioAsset(browser,state,"missing") || state.selected!="paint" || state.category.empty()) return false;
    if (!revealStudioAsset(browser,state,"crate") || state.selected!="crate" || !state.revealSelected ||
        state.kind || !state.objectTag.empty() || !state.category.empty() || !state.folder.empty() || !state.tag.empty() || state.search[0]) return false;
    StudioPanelState panels;
    panels.probe=true;
    std::optional<std::string> drag;
    auto& io=ImGui::GetIO();
    io.ConfigFlags|=ImGuiConfigFlags_NavEnableKeyboard;
    io.ConfigNavCaptureKeyboard=false;
    MeshPlacementGesture gesture;
    auto drop=MeshPlacementGesture::Result::Idle;
    StudioFrame capture;
    ImVec2 dock{728,172};
    bool catalogWorkspace=false,placed=false,operation=false,closed=false;
    const auto frame=[&]() {
        ImGui::NewFrame();
        panels.probes.clear();
        drag.reset();
        if (operation) {
            closed=drawMeshOperation(editor,browser,resources,panels,{0,0,dock.x,dock.y},true);
        } else {
            ImGui::SetNextWindowPos({0,0});
            ImGui::SetNextWindowSize(dock);
            placed=drawStudioAssets(browser,preview,resources,editor,state,panels,!gesture.active(),drag,catalogWorkspace);
            if (catalogWorkspace) navigateStudioAssetPreview(preview,{dock.x,0,io.DisplaySize.x-dock.x,dock.y});
        }
        if (drag) gesture.begin(true);
        if (gesture.active()) drop=gesture.advance(io.MouseDown[0],true,ImGui::IsKeyPressed(ImGuiKey_Escape,false));
        capture.workspace=catalogWorkspace?Workspace::Content:Workspace::World;
        capture.readKeyboardCapture(false,false,false);
        ImGui::Render();
    };
    const auto widget=[&](std::string_view id)->std::optional<Rect> {
        const auto it=std::ranges::find(panels.probes,id,&StudioWidgetProbe::id);
        if (it==panels.probes.end()) return {};
        const auto r=it->logicalRect;
        if (r.x<0||r.y<0||r.x+r.w>dock.x||r.y+r.h>dock.y) return {};
        return r;
    };
    const auto click=[&](std::string_view id) {
        const auto r=widget(id);
        if (!r) return false;
        io.AddMousePosEvent(r->x+r->w/2,r->y+r->h/2);frame();
        io.AddMouseButtonEvent(0,true);frame();
        io.AddMouseButtonEvent(0,false);frame();
        return true;
    };
    io.DisplaySize={1280,800};
    frame();frame();
    // Exercise both representations and prove the texture comes from the
    // real catalog atlas. No platform backend or clipboard access required.
    dock={940,490}; frame();frame();
    if (!click("asset-tiles")) return false;
    const auto crate=widget("asset.crate"),paint=widget("asset.paint");
    if (!crate||!paint||crate->h<80||paint->x<=crate->x||paint->y!=crate->y) return false;
    bool atlasUsed=false;
    for (const auto* list:ImGui::GetDrawData()->CmdLists)
        for (const auto& cmd:list->CmdBuffer)
            atlasUsed|=cmd.GetTexID()==studioThumbnailTextureId&&cmd.ElemCount>0;
    if (!atlasUsed||!click("asset.paint")||state.selected!="paint") return false;
    io.AddMousePosEvent(crate->x+20,crate->y+20); frame();
    io.AddMouseButtonEvent(0,true);frame();
    io.AddMousePosEvent(crate->x+40,crate->y+20);frame();
    if (!gesture.previewAllowed()||state.selected!="crate") return false;
    io.AddKeyEvent(ImGuiKey_Escape,true);frame();
    io.AddKeyEvent(ImGuiKey_Escape,false);frame();
    io.AddMouseButtonEvent(0,false);frame();frame();
    if (!click("asset-rows")||!widget("asset.crate")||widget("asset.crate")->h>=80||
        !click("asset-search")) return false;
    io.AddInputCharactersUTF8("unfindable");frame();frame();
    if (!state.matches.empty()||!click("asset-reset-empty")) return false;
    frame();
    if (state.matches.size()!=2) return false;
    state.view=AssetBrowserState::View::Adaptive;
    dock={728,172}; frame();frame();
    const auto pick=[&](std::string_view menu,std::string_view row) {
        if (!click(menu)) return false;
        frame();
        if (!click(row)) return false;
        frame();
        return true;
    };
    if (!pick("asset-objects","asset-objects.Walls")||state.matches.size()!=1||
        state.objectTag!="object:Walls"||!widget("asset.paint")) return false;
    if (!pick("asset-category","asset-category.Surfaces")||state.matches.size()!=1||
        !pick("asset-subcategory","asset-category.Surfaces/Paint")||state.category!="Surfaces/Paint"||
        !widget("asset.paint")||!click("asset-clear")||state.matches.size()!=2||!state.category.empty()) {
        std::cerr<<"Category selection or reset failed in World\n";
        return false;
    }
    frame();
    if (!widget("asset-preview")||!widget("asset-place")||!click("asset-search")) return false;
    io.AddInputCharactersUTF8("crate");
    frame();frame();
    if (state.matches.size()!=1||!click("asset.crate")||state.selected!="crate") return false;
    const auto meshRow=widget("asset.crate");
    if (!meshRow) return false;
    const float rowX=meshRow->x+meshRow->w/2,rowY=meshRow->y+meshRow->h/2;
    io.AddMousePosEvent(rowX,rowY);frame();
    io.AddMouseButtonEvent(0,true);frame();
    io.AddMousePosEvent(rowX+18,rowY);frame();
    if (!gesture.previewAllowed()) { std::cerr<<"Asset row drag did not start\n";return false; }
    io.AddMousePosEvent(640,400);frame();
    io.AddKeyEvent(ImGuiKey_Escape,true);frame();
    io.AddKeyEvent(ImGuiKey_Escape,false);frame();
    if (!gesture.active()||gesture.previewAllowed()) { std::cerr<<"Escape did not cancel held asset drag\n";return false; }
    io.AddMouseButtonEvent(0,false);frame();
    io.AddMousePosEvent(650,410);frame();frame();
    if (drop!=MeshPlacementGesture::Result::Cancel||capture.keyboardBlocked) {
        std::cerr<<"After Escape drop="<<static_cast<int>(drop)<<" captured="<<capture.keyboardBlocked
                 <<" nav="<<capture.keyboardNavigation<<" active="<<ImGui::IsAnyItemActive()
                 <<" want="<<io.WantCaptureKeyboard<<" text="<<io.WantTextInput<<'\n';
        return false;
    }
    if (!click("asset-dependency.paint")||state.selected!="paint") return false;
    frame();
    if (state.matches.size()!=2||!widget("asset.paint")) return false;
    io.DisplaySize={1920,1080};
    dock={1100,232};frame();frame();
    if (!widget("asset-preview")||!widget("asset-place")||state.selected!="paint") return false;
    catalogWorkspace=true;
    dock={1024,800};frame();frame();
    if (!pick("asset-objects","asset-objects.Storage")||state.matches.size()!=1||
        !widget("asset.crate")||!pick("asset-objects","asset-objects.all")||state.matches.size()!=2) return false;
    if (!pick("asset-category","asset-category.Uncategorized")||state.matches.size()!=1||
        !widget("asset.crate")||!pick("asset-category","asset-category.all")||state.matches.size()!=2) return false;
    if (!click("asset.crate")||!click("asset-place")||placed||resources.error().empty()) return false;
    const auto source=widget("asset.crate");
    if (!source) return false;
    const float x=source->x+source->w*0.5F,y=source->y+source->h*0.5F;
    io.AddMousePosEvent(x,y);frame();
    io.AddMouseButtonEvent(0,true);frame();
    io.AddMousePosEvent(x+18,y);frame();
    // Native Content now emits the same payload as the World drawer. A
    // missing cooked file must still fail validation before World opens.
    if (drag!="crate" || resources.arm(browser,editor,*drag) || editor.pendingMesh || resources.error().empty())
        return false;
    io.AddMouseButtonEvent(0,false);frame();
    if (!pick("asset-category","asset-category.Surfaces")) return false;
    // Replacing a catalog under unchanged filters must invalidate the result indices.
    std::ofstream(root/"catalog.json")<<R"({"assets":[{"id":"wood","kind":"material"}]})";
    if (browser.load("catalog.json",root)) return false;
    frame();
    if (!state.category.empty()||state.matches.size()!=1||!widget("asset.wood")||drag||preview.active()||
        editor.pendingMesh||editor.revision!=initialRevision) return false;

    // World and Content use the same live document, even for an uncooked
    // catalog entry. Include a dependency that is not itself a mesh instance.
    std::ofstream(root/"catalog.json")<<R"({"assets":[
        {"id":"bench","kind":"mesh","dependencies":["wood"],"estimated_bytes":128},
        {"id":"wood","kind":"material","estimated_bytes":32},
        {"id":"spare","kind":"mesh","cooked":"spare.glb","estimated_bytes":64}
    ]})";
    if (browser.load("catalog.json",root)) return false;
    editor.doc={world::kWorldMeshSchemaVersion,"map",{
        {"a","Bench",{1,0,0},world::WorldMeshInstance{"bench"}},
        {"b","Bench",{2,0,0},world::WorldMeshInstance{"bench"}},
        {"c","Bench",{3,0,0},world::WorldMeshInstance{"absent"}}
    }};
    ++editor.documentGeneration;
    editor.select("a");
    panels.search[0]='x';
    frame();frame();
    // Resolve the map selection even when the catalog is filtered to zero.
    // The dependency "wood" has no direct map occurrence.
    // A one-letter query can also match the indexed file path or category.
    constexpr char missing[]="__absent_mesh_4f920__";
    std::copy_n(missing,sizeof(missing),state.search.begin());
    frame();frame();
    if (!state.matches.empty() || !click("asset-from-map") || state.search[0] ||
        state.selected!="bench" || state.matches.size()!=3 || !widget("asset.bench")) return false;
    frame();frame();
    if (!click("asset-focus-map") || !placed || editor.selected!="b" || panels.search[0] ||
        !panels.revealActiveMesh || !panels.frameSelectionRequested || preview.active()) return false;
    panels.frameSelectionRequested=false;
    catalogWorkspace=false;
    frame();frame();
    if (!click("asset-focus-map") || placed || editor.selected!="a" ||
        !panels.frameSelectionRequested || editor.dirty || !editor.history.empty()) return false;
    panels.frameSelectionRequested=false;
    frame();frame();
    if (!click("asset-previous-map") || editor.selected!="b" || !panels.frameSelectionRequested ||
        !click("asset-previous-map") || editor.selected!="a" || editor.dirty) return false;
    panels.frameSelectionRequested=false;
    frame();frame();
    if (!click("asset.wood") || widget("asset-focus-map")) return false;
    catalogWorkspace=true;
    panels.search[0]='x';
    frame();frame();
    if (!click("asset-in-map") || state.matches.size()!=2 || widget("asset.spare") ||
        !widget("asset.wood") || !click("asset.bench")) return false;
    if (!click("select-instances.bench") || !placed || panels.search[0] || !panels.revealActiveMesh ||
        editor.selectionOrder()!=SelectionOrder{"b","a"} || editor.dirty || !editor.history.empty() ||
        panels.mapUsage.budget().knownBytes!=160 || panels.mapUsage.budget().missing!=1) return false;
    // Deleting the last match must invalidate the filtered index, then undo
    // must recover the same two IDs in the catalog and only one map instance.
    catalogWorkspace=false;
    editor.deleteObject();
    editor.deleteObject();
    frame();frame();
    if (!state.matches.empty() || widget("select-instances.bench")) return false;
    editor.undo();
    frame();frame();
    if (state.matches.size()!=2 || !click("select-instances.bench") || placed ||
        editor.selectionOrder()!=SelectionOrder{"b"}) return false;
    editor.undo();
    frame();
    if (editor.dirty || editor.selectionOrder()!=SelectionOrder{"b","a"} ||
        panels.mapUsage.budget().knownBytes!=160 || editor.pendingMesh) return false;

    // At narrow widths the list and details each have a full row. An
    // unavailable file cannot consume redo or enter comparison mode.
    dock={260,470}; frame();frame();
    if (!click("asset-list-tab") || !click("asset-in-map") || !click("asset.spare")) return false;
    frame();frame();
    if (!state.details || state.replaceable!=2 || !widget("asset-place") || !widget("asset-preview") ||
        !click("asset-try-selection") || state.replacementError.empty() || resources.replacement() ||
        editor.cursor || editor.dirty || editor.history.size()!=2) return false;
    writeStudioTriangleFixture(root/"spare.glb");
    if (!studioAssetDragContract(browser,renderer)) {
        std::cerr<<"Content drag changed the map on cancel or lost the single placement edit\n";
        return false;
    }
    if (!studioArrangeContract(browser,renderer)) {
        std::cerr<<"World group placement lost its submitted pose, collision or history\n";
        return false;
    }
    writeStudioWideFixture(root/"cost-wide.glb");
    if (!studioCostFlow(root,renderer)) {
        std::cerr<<"World cost comparison lost its reviewed selection or collision link\n";
        return false;
    }
    if (!click("asset-preview") || !preview.active() || !click("asset-place") || !editor.pendingMesh ||
        preview.active() || !placed) return false;
    operation=true;
    dock={540,400};frame();frame();frame();
    if (!click("placement-support") || !editor.placement.surface || !click("placement-right") ||
        editor.placement.yawDegrees!=editor.placement.angleStep || !click("placement-stop") || !closed ||
        editor.pendingMesh || editor.dirty) return false;
    operation=false;
    catalogWorkspace=true;
    dock={260,470};frame();frame();
    if (!click("asset-try-selection") || !placed || !resources.showingReplacement() || preview.active()) return false;
    operation=true;
    catalogWorkspace=false;
    dock={540,400};frame();frame();frame();
    if (!click("replace-focus") || !panels.frameSelectionRequested ||
        !click("replace-before") || resources.showingReplacement() || !click("replace-apply") ||
        closed || editor.dirty || !click("replace-after") || !resources.showingReplacement()) return false;
    io.AddKeyEvent(ImGuiKey_Escape,true);frame();
    if (!closed || resources.replacement() || editor.cursor || editor.dirty) return false;
    io.AddKeyEvent(ImGuiKey_Escape,false);frame();
    operation=false;
    dock={260,470};frame();frame();
    if (!click("asset-try-selection") || placed || !resources.showingReplacement()) return false;
    operation=true;
    dock={540,400};frame();frame();frame();
    if (!click("replace-apply") || !closed || resources.replacement() || !editor.dirty ||
        editor.cursor!=1 || editor.history.size()!=1 || editor.history.front().changes.size()!=2 ||
        std::get<world::WorldMeshInstance>(editor.object()->data).assetId!="spare") return false;
    editor.undo();
    operation=false;
    dock={260,470};frame();frame();
    if (editor.dirty || editor.selectionOrder()!=SelectionOrder{"b","a"} ||
        state.replaceable!=2 || panels.mapUsage.budget().knownBytes!=160 ||
        !click("asset-list-tab") || !widget("asset.spare") || !widget("asset-filters")) return false;
    // Surface samples are real World boxes. Applying a texture remains a
    // single active-object edit, even with multiple instances selected.
    writeStudioSurfaceFixture(root);
    std::ofstream(root/"catalog.json")<<R"({"assets":[
        {"id":"bench","kind":"mesh","cooked":"spare.glb"},
        {"id":"oak","kind":"texture","cooked":"surface.png"}
    ]})";
    if (browser.load("catalog.json",root)) return false;
    if (!studioInspectionFlow(browser,renderer)) {
        std::cerr<<"World material inspection lost its submitted preview, visibility or undo selection\n";
        return false;
    }
    frame();frame();
    if (!click("asset.oak")) return false;
    frame();frame();
    if (!click("asset-preview") || !preview.surfaceSample() || editor.dirty ||
        !click("asset-apply-texture") || preview.active() || editor.cursor!=1 ||
        editor.doc.objects[0].textureAssetId!="oak" || !editor.doc.objects[1].textureAssetId.empty()) return false;
    frame();frame();
    if (state.activeMesh!="bench" || state.activeTexture!="oak" ||
        !click("asset-focus-map") || editor.selectionOrder()!=SelectionOrder{"a"} ||
        !panels.frameSelectionRequested || editor.history.size()!=1) return false;
    panels.frameSelectionRequested=false;
    editor.undo();
    // Keep an ordered World selection while inspecting differently sized,
    // differently tagged GLBs through the narrow Content dock.
    writeStudioWideFixture(root/"wide.glb");
    std::ofstream(root/"catalog.json")<<R"({"assets":[
        {"id":"bench","kind":"mesh","cooked":"spare.glb","estimated_bytes":128},
        {"id":"wall","kind":"mesh","cooked":"wide.glb","tags":["collision-box"],"estimated_bytes":512},
        {"id":"broken","kind":"mesh","cooked":"missing.glb"}
    ]})";
    if (browser.load("catalog.json",root)) return false;
    const auto selection=editor.selectionOrder();
    const auto failComparison=[&](const char* step) {
        std::cerr<<"Content comparison failed at "<<step<<", selected "<<state.selected<<", preview "
                 <<preview.assetId()<<", status "<<editor.status<<", error "<<state.previewError<<'\n';
        return false;
    };
    dock={260,660};
    frame();frame();
    state.previewInContent=false;
    if (!click("asset-list-tab") || !click("asset-from-map") || !state.previewInContent ||
        state.selected!="bench" || editor.selectionOrder()!=selection) return failComparison("World link");
    state.previewInContent=false;
    state.inspected.clear();
    catalogWorkspace=true;
    frame();frame();
    if (preview.assetId()!="bench" || !click("asset-pin-a") || state.reference.id!="bench" ||
        state.reference.blocks || state.reference.size.x!=2) return failComparison("pin");
    io.AddMousePosEvent(630,320);frame();frame();
    io.AddMouseButtonEvent(ImGuiMouseButton_Right,true);frame();
    io.AddMousePosEvent(660,340);frame();
    io.AddMouseButtonEvent(ImGuiMouseButton_Right,false);frame();
    io.AddMouseWheelEvent(0,1);frame();
    const auto yaw=preview.yaw,pitch=preview.pitch,zoom=preview.zoom;
    if (yaw==-36 || pitch==-20 || zoom>=1) return failComparison("viewport orbit");
    if (!click("asset-list-tab") || !click("asset-search")) return failComparison("search");
    io.AddInputCharactersUTF8("wall");frame();frame();
    if (state.matches.size()!=1 || !click("asset.wall")) return failComparison("filtered result");
    frame();frame();
    if (state.candidate.id!="wall" || !state.candidate.blocks || state.candidate.size.x!=4 ||
        state.candidate.estimatedBytes!=512 || state.movement.changed!=2 ||
        preview.assetId()!="wall" || preview.bounds().halfExtents.x!=2 || preview.yaw!=yaw ||
        preview.pitch!=pitch || preview.zoom!=zoom || editor.dirty) return failComparison("candidate");
    const auto registered=renderer.meshResourceStats().registeredResources;
    if (!click("asset-compare-a") || preview.assetId()!="bench" || preview.bounds().halfExtents.x!=1 ||
        state.selected!="bench" || std::string_view(state.search.data())!="wall" ||
        !click("asset-compare-b") || preview.assetId()!="wall" || preview.bounds().halfExtents.x!=2 ||
        preview.yaw!=yaw || preview.pitch!=pitch || preview.zoom!=zoom ||
        renderer.meshResourceStats().registeredResources!=registered) return failComparison("toggle");
    if (!click("asset-list-tab") || !click("asset-clear") || !click("asset.broken")) return failComparison("missing row");
    frame();frame();
    if (preview.active() || state.previewError.empty() || state.candidate.id!="wall" ||
        !click("asset-compare-b") || !state.previewError.empty() || preview.assetId()!="wall" ||
        !click("asset-back-world") || !placed || preview.active() || editor.selectionOrder()!=selection ||
        editor.cursor || editor.dirty) return failComparison("recover and return");
    catalogWorkspace=false;
    frame();frame();
    if (!click("asset-try-selection") || !resources.showingReplacement()) return failComparison("trial");
    operation=true;
    // Both the World notice and the review dialog must wrap without hiding
    // the choices or the route back to the trial on a narrow display.
    const auto previousDisplay=io.DisplaySize;
    dock=io.DisplaySize={320,560};
    frame();frame();frame();
    if (!click("replace-apply") || editor.cursor || closed) return failComparison("choice");
    frame();frame();
    if (!widget("replace-keep") || !widget("replace-inherit") || !widget("replace-review-back"))
        return failComparison("narrow review controls");
    if (!click("replace-review-back") || !resources.showingReplacement() || editor.cursor)
        return failComparison("decline");
    frame();frame();
    if (!click("replace-apply")) return failComparison("reopen");
    frame();frame();
    if (!click("replace-keep") || !closed || resources.replacement() || editor.cursor!=1 ||
        editor.history.size()!=1 || editor.history.front().changes.size()!=2 ||
        editor.doc.schemaVersion!=world::kWorldMeshCollisionSchemaVersion ||
        std::get<world::WorldMeshInstance>(editor.object()->data).blocksMovement!=false)
        return failComparison("keep inherited movement");
    editor.undo();
    if (editor.dirty || editor.selectionOrder()!=selection || editor.doc.schemaVersion!=world::kWorldMeshSchemaVersion)
        return failComparison("undo");
    io.DisplaySize=previousDisplay;
    operation=false;
    catalogWorkspace=true;
    state.inspected.clear();
    dock={260,660};frame();frame();
    if (preview.assetId()!="wall" || browser.load("catalog.json",root)) return failComparison("reload");
    frame();frame();
    if (!state.reference.id.empty() || !state.candidate.id.empty() || widget("asset-compare-a") ||
        preview.assetId()!="wall" || !click("asset-pin-a"))
        return failComparison("reset catalog");
    frame();frame();
    if (!click("asset-unpin") || !state.reference.id.empty()) return failComparison("unpin");
    const auto historySize=editor.history.size();
    if (!click("kit-tab")||!click("kit-name")) return failComparison("open kit library");
    io.AddInputCharactersUTF8("Benches");frame();frame();
    if (!click("kit-save")||!state.kits.error.empty()||!state.kits.saveError.empty()||
        !resources.kit()||preview.active()||resources.kit()->objects.size()!=2||
        !click("kit-item-Benches")) return failComparison("save kit");
    const auto kitView=resources.kitFrame(preview,1280,800,{260,0,1020,660});
    if (!kitView.camera3D.enabled||kitView.worldMeshes.size()!=2||!click("kit-place")||!placed||
        editor.cursor||editor.history.size()!=historySize||editor.dirty||editor.selectionOrder()!=selection)
        return failComparison("preview kit without editing");
    std::filesystem::remove(root/"spare.glb");
    if (!click("kit-place")||placed||state.kits.error.find("bench")==std::string::npos||
        editor.cursor||editor.history.size()!=historySize||editor.dirty) return failComparison("missing kit mesh");
    writeStudioTriangleFixture(root/"spare.glb");
    if (!click("kit-refresh")||!resources.kit()||!state.kits.error.empty()) return failComparison("recover kit");
    const auto paletteStep=[&](std::string_view id) {
        if (!click(id)) return false;
        frame();frame();
        return true;
    };
    if (!paletteStep("palette-tab")||!paletteStep("palette-new")||!paletteStep("palette-name"))
        return failComparison("open project palettes");
    io.AddInputCharactersUTF8("Park");frame();frame();
    if (!paletteStep("palette-save")||!paletteStep("palette-add")||!paletteStep("palette-pick-Benches")||
        !resources.kit()||resources.kit()->objects.size()!=2||
        !paletteStep("palette-add")||!paletteStep("palette-pick-wall")||!resources.kit()||
        resources.kit()->objects.size()!=1) return failComparison("mixed project palette");
    state.palettes={};
    frame();frame();
    if (!paletteStep("palette-tab")||!paletteStep("palette-row-Benches")||!click("palette-place")||!placed||
        !resources.kit()||resources.kit()->objects.size()!=2||editor.dirty||editor.cursor||
        editor.history.size()!=historySize||editor.selectionOrder()!=selection)
        return failComparison("reopen palette without editing");
    if (!click("kit-catalog")||resources.kit()) return failComparison("return to assets");
    {
        std::ofstream many(root/"catalog.json");
        many<<R"({"assets":[)";
        for (int i=0;i<1200;++i)
            many<<(i?",":"")<<R"({"id":"item_)"<<i<<R"(","kind":"material"})";
        many<<"]}";
    }
    if (browser.load("catalog.json",root)||!revealStudioAsset(browser,state,"item_1199")) return false;
    state.view=AssetBrowserState::View::Tiles;
    dock={900,440};frame();frame();frame();
    const auto visible=std::ranges::count_if(panels.probes,[](const auto& probe){return probe.id.starts_with("asset.");});
    if (state.matches.size()!=1200 || visible<1 || visible>40 || !widget("asset.item_1199")) return false;
    if (editor.dirty || editor.selectionOrder()!=SelectionOrder{"b","a"} || !editor.object()->textureAssetId.empty())
        return false;
    // Use one physical test fixture for all roles. The real browser must arm,
    // preview, commit, and resize the same grid through native controls.
    std::ofstream(root/"catalog.json")<<R"({"assets":[
        {"id":"bench","kind":"mesh","cooked":"spare.glb","tags":[
          "meadow:base4","meadow:mat1","meadow:patch","meadow:herb","meadow:tuft","meadow:limit:8192"]},
        {"id":"oak","kind":"texture","cooked":"surface.png"}
    ]})";
    if (auto err=browser.load("catalog.json",root)) {std::cerr<<*err;return false;}
    dock=io.DisplaySize;catalogWorkspace=false;frame();frame();
    if (state.meadowPalette.limit!=8192 || !click("grass-menu")) {std::cerr<<"No Grass "<<state.meadowPalette.limit; return false;}
    frame();frame();
    if (!click("grass-open")) return false;
    frame();frame();
    if (!click("grass-place")||!editor.pendingMesh||
        !editor.pendingMesh->meadow||!editor.placement.surface||editor.dirty) {std::cerr<<"Arm failed "<<editor.status<<" "<<state.meadow.density;return false;}
    resources.refresh(browser,editor);
    render::RenderFrameInfo ghost;
    const auto objects=editor.doc.objects.size();
    if (!resources.appendPlacementPreview(editor,{0,0,0},ghost) || ghost.worldMeshes.size()!=48 ||
        !editor.addMesh(editor.pendingMesh->assetId,{0,0,0}) || editor.doc.objects.size()!=objects+48) {std::cerr<<"Placement error "<<ghost.worldMeshes.size()<<" "<<editor.status;return false;}
    frame();frame();
    if (!click("grass-menu")) {std::cerr<<"Reopen failed";return false;}
    frame();frame();
    if (!click("grass-dense")) return false;
    frame();frame();
    if (!click("grass-resize")||editor.doc.objects.size()!=objects+112) {std::cerr<<"Resize error "<<editor.doc.objects.size()<<" "<<editor.status;return false;}
    editor.undo();editor.undo();
    return !editor.dirty&&editor.doc.objects.size()==objects;
}
}

int studioUiTest() {
    if (!sceneHierarchyFilterContract()) {
        std::cerr<<"Scene hierarchy search failed document invalidation or multi-term matching\n";
        return 40;
    }
    if (!studioLightingPreviewContract()) {
        std::cerr << "World lighting presets did not produce distinct frames at fixed exposure\n";
        return 22;
    }
    if (!studioShadingContract()) {
        std::cerr << "World shading preview or reset did not produce the expected render frame\n";
        return 16;
    }
    IMGUI_CHECKVERSION();
    auto* context=ImGui::CreateContext();
    struct Cleanup {
        ImGuiContext* context;
        ~Cleanup(){ImGui::DestroyContext(context);}
    } cleanup{context};
    auto& io=ImGui::GetIO();
    io.IniFilename=nullptr; io.LogFilename=nullptr;
    io.DisplaySize={640,480}; io.DeltaTime=1.0F/60;
    applyStudioTheme();
    loadStudioFont(*io.Fonts);
    const auto font=createStudioFontAtlas(*io.Fonts);
    if (!font||!font->valid()||io.Fonts->TexID!=studioFontTextureId) return 1;
    for (std::size_t i=0;i<font->rgba.size();i+=4)
        for (std::size_t j=0;j<3;++j) if (font->rgba[i+j]>font->rgba[i+3]) return 2;
    ImGui::NewFrame();
    auto* draw=ImGui::GetForegroundDrawList();
    draw->PushClipRect({-10,-10},{120,130});
    draw->AddRectFilled({10,10},{90,90},IM_COL32(200,100,50,128));
    draw->AddText({12,18},IM_COL32_WHITE,"Studio");
    draw->PopClipRect();
    ImGui::Render();
    render::UiDrawData out;
    std::string error;
    if (!convertStudioDrawData(*ImGui::GetDrawData(),font,out,error)||
        !out.valid()||out.commands.empty()||out.vertices.empty()) {
        std::cerr<<error<<'\n'; return 3;
    }
    const auto tinted=std::ranges::any_of(out.vertices,[](const auto& v){
        return v.color==std::array<std::uint8_t,4>{100,50,25,128};
    });
    if (!tinted) return 4;
    for (const auto& c:out.commands)
        if (c.clip[0]<0||c.clip[1]<0||c.clip[0]+c.clip[2]>640||
            c.clip[1]+c.clip[3]>480||c.texture!=font) return 5;
    auto* data=ImGui::GetDrawData();
    auto& command=data->CmdLists[0]->CmdBuffer[0];
    const auto original=command.TextureId;
    command.TextureId=999;
    const auto vertexCount=out.vertices.size();
    if (convertStudioDrawData(*data,font,out,error)||error.empty()||
        out.vertices.size()!=vertexCount) return 6;
    command.TextureId=studioThumbnailTextureId;
    if (convertStudioDrawData(*data,font,out,error)) return 17;
    auto thumb=std::make_shared<render::UiTexture>();
    thumb->width=thumb->height=1; thumb->rgba={200,100,50,255};
    if (!convertStudioDrawData(*data,font,out,error,thumb)||out.commands.front().texture!=thumb) return 18;
    command.TextureId=original;
    if (parseStudioNumber("-2.75")!=-2.75F||parseStudioNumber("+1.25e1")!=12.5F||
        parseStudioNumber("nan")||parseStudioNumber("1e99")||parseStudioNumber("1.0x")||
        parseStudioNumber("+-2")||parseStudioNumber("")||parseStudioNumber("1,25")) return 7;

    // Regression: constructing the selected-object inspector must execute
    // real widgets (the earlier startup-only test missed InputScalar assert).
    EditorSession editor;
    EditorKeymap keys;
    StudioPanelState panels;
    editor.select("wall-a");
    const auto before=editor.revision;
    io.DisplaySize={1280,800};
    ImGui::NewFrame();
    drawStudioPanels(editor,keys,panels,true,false);
    ImGui::Render();
    if (editor.revision!=before||!convertStudioDrawData(*ImGui::GetDrawData(),font,out,error)) return 8;
    WorkspaceState workspace;
    if (workspace.select(Workspace::Diagnostics,true)||workspace.active!=Workspace::World||
        !workspace.select(Workspace::Diagnostics,false)||workspace.active!=Workspace::Diagnostics||
        workspace.select(Workspace::Diagnostics,false)||parseWorkspace("planned")||
        parseWorkspace("world")!=Workspace::World||workspaceKey(workspace.active)!="diagnostics") return 9;
    if (editor.revision!=before||editor.selected!="wall-a") return 10;
    const std::string longId(100,'W');
    editor.object()->name=longId;
    editor.object()->id=longId;
    editor.select(longId);
    panels.probe=true;
    ImGui::NewFrame();
    ImGui::SetWindowPos("Inspector",{660,20});
    ImGui::SetWindowSize("Inspector",{200,500});
    drawStudioPanels(editor,keys,panels,true,false);
    ImGui::Render();
    for (const auto* label:{"inspector-name","inspector-id"}) {
        const auto item=std::ranges::find(panels.probes,label,&StudioWidgetProbe::id);
        if (item==panels.probes.end()||item->logicalRect.w>200||item->logicalRect.h<32) {
            std::cerr<<"Long World Inspector identifier did not wrap at a 200 px dock width\n";
            return 15;
        }
    }
    if (!buildingInspectorContract()) {
        std::cerr<<"Building inspector did not select, turn, cut and undo a passage\n";
        return 47;
    }
    if (!workspaceTabPressContract()) {
        std::cerr<<"Workspace tab lost a same-frame pointer press or accepted a disabled press\n";
        return 11;
    }
    if (!studioConstructionContract()) {
        std::cerr<<"Partition Inspector lost cancellation, placement or collision selection\n";
        return 36;
    }
    if (!takeInspectorContract()) {
        std::cerr<<"Joint key inspector failed scrub, edit or undo contract\n";
        return 37;
    }
    if (!toolbarHistoryContract()) {
        std::cerr<<"Workspace toolbar lost document history or accepted an unavailable command\n";
        return 12;
    }
    if (!framePlayerStartMenuContract()) {
        std::cerr<<"Frame Player Start did not dispatch without editing or activate only with a start marker\n";
        return 21;
    }
    if (!studioShadingMenuContract()) {
        std::cerr << "World shading menu did not toggle shadows and restore its defaults\n";
        return 17;
    }
    if (!studioRenderBarContract()) {
        std::cerr << "World render bar layout, input or preview frame contract failed\n";
        return 20;
    }
    if (!studioLightingButtonsContract()) {
        std::cerr << "World lighting controls lost preview state or did not fit the render toolbar\n";
        return 23;
    }
    if (!studioAgentContract()) {
        std::cerr<<"Codex dialog, context or local move contract failed\n";
        return 57;
    }
    if (!assetInspectorContract()) {
        std::cerr<<"Asset browser selection, dependency navigation or dock sizing failed\n";
        return 13;
    }
    if (!committedFieldShortcutContract()) {
        std::cerr<<"Keyboard navigation swallowed a document shortcut or leaked a scene command\n";
        return 14;
    }
    if (!projectMapUiContract()) {
        std::cerr<<"Project map picker, filtering or dirty-document guard failed\n";
        return 54;
    }
    if (!sceneHierarchyInteractionContract()) {
        std::cerr<<"Scene hierarchy filtering, clearing or double-click framing failed\n";
        return 41;
    }
    std::cout<<"Studio UI: real ImGui draw conversion, font alpha, clip and texture validation passed\n";
    return 0;
}

} // namespace novacore::editor
