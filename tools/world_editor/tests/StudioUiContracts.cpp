#include "app/EditorApplication.hpp"
#include "ui/studio/StudioDrawData.hpp"
#include "ui/studio/StudioChrome.hpp"
#include "ui/studio/StudioAssetBrowser.hpp"
#include "assets/AssetPreview.hpp"
#include "assets/WorldMeshResources.hpp"
#include "ui/studio/StudioTheme.hpp"
#include "ui/studio/StudioNumericField.hpp"
#include "ui/studio/StudioPanels.hpp"
#include "document/EditorSession.hpp"
#include "input/EditorKeymap.hpp"
#include "workspaces/StudioWorkspace.hpp"
#include "workspaces/WorkspaceTabs.hpp"
#include "workspaces/character/CharacterPreview.hpp"
#include "imgui.h"
#include <algorithm>
#include <chrono>
#include <fstream>
#include <iostream>

namespace novacore::editor {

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
    StudioPanelState panels;
    panels.probe=true;
    auto& io=ImGui::GetIO();
    const auto frame=[&](Workspace workspace,bool enabled) {
        ImGui::NewFrame();
        panels.probes.clear();
        drawStudioHeader(editor,keys,workspace,nullptr,nullptr,panels,enabled,enabled);
        drawStudioToolbar(editor,workspace,nullptr,character,panels,enabled,enabled);
        drawStudioStatus(editor,workspace,"null");
        ImGui::Render();
    };
    const auto count=editor.doc.objects.size();
    editor.addBox();
    frame(Workspace::World,true);
    frame(Workspace::World,true);
    const auto undo=std::ranges::find(panels.probes,"toolbar-undo",&StudioWidgetProbe::id);
    if (undo==panels.probes.end()) return false;
    const auto target=undo->logicalRect;
    const auto clickUndo=[&](bool enabled) {
        io.AddMousePosEvent(target.x+target.w/2,target.y+target.h/2);
        frame(Workspace::World,enabled);
        io.AddMouseButtonEvent(0,true);
        frame(Workspace::World,enabled);
        io.AddMouseButtonEvent(0,false);
        frame(Workspace::World,enabled);
    };
    clickUndo(false);
    if (editor.doc.objects.size()!=count+1||!editor.dirty) return false;
    clickUndo(true);
    if (editor.doc.objects.size()!=count||editor.dirty||editor.cursor!=0) return false;
    frame(Workspace::Character,true);
    return std::ranges::find(panels.probes,"toolbar-undo",&StudioWidgetProbe::id)==panels.probes.end();
}

bool assetInspectorContract() {
    namespace fs=std::filesystem;
    std::error_code ec;
    const auto root=fs::temp_directory_path(ec)/("novacore-studio-ui-"+std::to_string(std::chrono::steady_clock::now().time_since_epoch().count()));
    if (ec||!fs::create_directory(root,ec)) return false;
    struct Fixture {
        fs::path root;
        ~Fixture(){std::error_code e;fs::remove(root/"catalog.json",e);fs::remove(root,e);}
    } fixture{root};
    std::ofstream(root/"catalog.json")<<R"({"assets":[{"id":"crate","kind":"mesh","cooked":"crate.glb","dependencies":["paint"]},{"id":"paint","kind":"material","source":"paint.json","tags":["surface"],"estimated_bytes":128}]})";
    AssetBrowser browser;
    if (browser.load("catalog.json",root)) return false;

    EditorSession editor;
    const auto initialRevision=editor.revision;
    render::Renderer renderer;
    AssetPreview preview(renderer);
    WorldMeshResources resources(renderer);
    AssetBrowserState state;
    StudioPanelState panels;
    panels.probe=true;
    std::optional<std::string> drag;
    auto& io=ImGui::GetIO();
    ImVec2 dock{728,172};
    bool catalogWorkspace=false,placed=false;
    const auto frame=[&]() {
        ImGui::NewFrame();
        panels.probes.clear();
        ImGui::SetNextWindowPos({0,0});
        ImGui::SetNextWindowSize(dock);
        placed=drawStudioAssets(browser,preview,resources,editor,state,panels,true,drag,catalogWorkspace);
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
    if (!widget("asset-preview")||!widget("asset-place")||!click("asset-search")) return false;
    io.AddInputCharactersUTF8("crate");
    frame();frame();
    if (state.matches.size()!=1||!click("asset.crate")||state.selected!="crate") return false;
    if (!click("asset-dependency.paint")||state.selected!="paint") return false;
    frame();
    if (state.matches.size()!=2||!widget("asset.paint")) return false;
    io.DisplaySize={1920,1080};
    dock={1100,232};frame();frame();
    if (!widget("asset-preview")||!widget("asset-place")||state.selected!="paint") return false;
    catalogWorkspace=true;
    dock={1024,800};frame();frame();
    if (!click("asset.crate")||!click("asset-place")||placed||resources.error().empty()) return false;
    const auto source=widget("asset.crate");
    if (!source) return false;
    const float x=source->x+source->w*0.5F,y=source->y+source->h*0.5F;
    io.AddMousePosEvent(x,y);frame();
    io.AddMouseButtonEvent(0,true);frame();
    io.AddMousePosEvent(x+18,y);frame();
    if (drag) return false;
    io.AddMouseButtonEvent(0,false);frame();
    // Replacing a catalog under unchanged filters must invalidate the result indices.
    std::ofstream(root/"catalog.json")<<R"({"assets":[{"id":"wood","kind":"material"}]})";
    if (browser.load("catalog.json",root)) return false;
    frame();
    return state.matches.size()==1&&widget("asset.wood").has_value()&&!drag&&!preview.active()&&
        !editor.pendingMesh&&editor.revision==initialRevision;
}
}

int studioUiTest() {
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
    if (!workspaceTabPressContract()) {
        std::cerr<<"Workspace tab lost a same-frame pointer press or accepted a disabled press\n";
        return 11;
    }
    if (!toolbarHistoryContract()) {
        std::cerr<<"Workspace toolbar lost document history or accepted an unavailable command\n";
        return 12;
    }
    if (!assetInspectorContract()) {
        std::cerr<<"Asset browser selection, dependency navigation or dock sizing failed\n";
        return 13;
    }
    std::cout<<"Studio UI: real ImGui draw conversion, font alpha, clip and texture validation passed\n";
    return 0;
}

} // namespace novacore::editor
