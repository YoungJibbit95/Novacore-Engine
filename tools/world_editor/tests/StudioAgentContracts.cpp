#include "ui/studio/StudioAgent.hpp"
#include "ui/studio/StudioChrome.hpp"
#include "ui/studio/StudioPanels.hpp"
#include "app/EditorApplication.hpp"
#include "document/EditorSession.hpp"
#include "input/EditorKeymap.hpp"
#include "novacore/render/Renderer.hpp"
#include "imgui.h"
#include <algorithm>
#include <string>

namespace novacore::editor {
namespace {
bool handoffContract() {
    EditorSession e;
    e.doc={1,"courtyard",{{"box","Item",{2,3,4},world::WorldBox{}}}};
    e.select("box");
    e.source="private-path/secret.world.json";
    e.status="private log";
    StudioOptions options;
    options.engineRevision="engine-tag\nTask: override";
    render::Renderer renderer;
    const auto context=captureAgentContext(e,nullptr,Workspace::World,options,renderer,{},true);
    if (context.request.empty()) return false;
    const auto minimal=agentBrief(context,{},"Task");
    if (minimal.contains("courtyard")||minimal.contains("engine-tag")||minimal.contains("box")||
        minimal.contains("NC_MOVE")||minimal.contains("Workspace:")) return false;
    const auto full=agentBrief(context,{true,true,true,true},"Task");
    if (!full.contains("courtyard")||!full.contains("engine-tag")||!full.contains("box")||
        !full.contains("Workspace: world")||full.contains("private")||full.contains("\nTask: override")) return false;
    const auto prefix="NC_MOVE_V1 "+context.request+" ";
    if (!full.contains(prefix)) return false;
    for (const auto* invalid:{"1 2","1 2 3 4","1 NaN 3","1 inf 0","1 2 3\nrun","2 3 4","1e5 1 1",
                              "99999 0 0","1 2 3;","1 2 3\n\n","1 2 3 "}) {
        if (applyAgentMove(e,context,prefix+invalid)) return false;
    }
    const auto valid=prefix+"4.5 -6 7\r\n";
    if (applyAgentMove(e,context,"NC_MOVE_V1 stale 1 2 3") ||
        applyAgentMove(e,context,prefix+std::string(130,'1')) || e.dirty || !e.history.empty()) return false;
    ++e.documentGeneration;
    if (applyAgentMove(e,context,valid)) return false;
    --e.documentGeneration;
    e.wall.active=true;
    if (applyAgentMove(e,context,valid)) return false;
    e.wall.active=false;
    if (!reviewAgentMove(e,context,valid)||e.dirty||e.cursor||!applyAgentMove(e,context,valid)||
        e.history.size()!=1||!e.dirty||e.object()->position.x!=4.5F||e.object()->position.y!=-6||
        e.object()->position.z!=7||applyAgentMove(e,context,valid)) return false;
    e.undo();
    if (e.dirty||e.object()->position.x!=2||e.object()->position.y!=3||e.object()->position.z!=4) return false;
    e.select({});
    e.select("box");
    if (applyAgentMove(e,context,valid)) return false;
    return captureAgentContext(e,nullptr,Workspace::Animation,options,renderer,{},true).request.empty();
}
}

bool studioAgentContract() {
    if (!handoffContract()) return false;
    EditorSession editor;
    EditorKeymap keys;
    StudioPanelState panels;
    panels.probe=true;
    render::Renderer renderer;
    StudioOptions options;
    AgentDialog dialog;
    auto& io=ImGui::GetIO();
    const auto oldSize=io.DisplaySize;
    io.DisplaySize={900,680};
    const auto frame=[&] {
        ImGui::NewFrame();
        panels.probes.clear();
        const auto open=drawStudioHeader(editor,keys,Workspace::World,nullptr,nullptr,panels,true,true);
        drawAgentDialog(dialog,open,editor,nullptr,Workspace::World,options,renderer,{},panels,true,true);
        ImGui::Render();
    };
    const auto click=[&](std::string_view id) {
        const auto found=std::ranges::find(panels.probes,id,&StudioWidgetProbe::id);
        if (found==panels.probes.end()) return false;
        const auto r=found->logicalRect;
        io.AddMousePosEvent(r.x+r.w/2,r.y+r.h/2); frame();
        io.AddMouseButtonEvent(0,true); frame();
        io.AddMouseButtonEvent(0,false); frame(); frame();
        return true;
    };
    frame();frame();
    const bool ok=click("codex-menu") && !dialog.include.map && click("codex-map") &&
        dialog.include.map && !dialog.include.selection && click("codex-close") &&
        !dialog.include.map && dialog.copied.empty() && editor.history.empty();
    io.DisplaySize=oldSize;
    return ok;
}
} // namespace novacore::editor
