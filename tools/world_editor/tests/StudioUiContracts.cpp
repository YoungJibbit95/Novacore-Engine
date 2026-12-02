#include "app/EditorApplication.hpp"
#include "ui/studio/StudioDrawData.hpp"
#include "ui/studio/StudioTheme.hpp"
#include "ui/studio/StudioNumericField.hpp"
#include "ui/studio/StudioPanels.hpp"
#include "document/EditorSession.hpp"
#include "input/EditorKeymap.hpp"
#include "workspaces/StudioWorkspace.hpp"
#include "workspaces/WorkspaceTabs.hpp"
#include "imgui.h"
#include <algorithm>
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
    std::cout<<"Studio UI: real ImGui draw conversion, font alpha, clip and texture validation passed\n";
    return 0;
}

} // namespace novacore::editor
