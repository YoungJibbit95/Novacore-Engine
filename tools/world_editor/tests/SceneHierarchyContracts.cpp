#include "ui/studio/SceneHierarchyFilter.hpp"
#include "document/EditorSession.hpp"
#include "ui/studio/StudioPanels.hpp"
#include "input/EditorKeymap.hpp"
#include "imgui.h"

namespace novacore::editor {
bool sceneHierarchyFilterContract() {
    EditorSession editor;
    SceneHierarchyFilter filter;
    const auto refresh=[&](std::string_view query) {
        return filter.update(editor.doc,editor.documentGeneration,editor.revision,query);
    };
    const auto leftWall=[&] {
        return filter.size(editor.doc)==1 && editor.doc.objects[filter.index(0)].id=="wall-a";
    };
    if (!refresh("  A  LEFT\tWaL  ") || !leftWall() || refresh("  A  LEFT\tWaL  ")) return false;
    editor.select("wall-a");
    editor.deleteObject();
    if (!refresh("  A  LEFT\tWaL  ") || filter.size(editor.doc)!=0) return false;
    editor.undo();
    if (!refresh("  A  LEFT\tWaL  ") || !leftWall()) return false;
    // Loading a different document can reset the revision to its original value.
    editor.doc.objects[1].name="Park gate";
    ++editor.documentGeneration;
    if (!refresh("  A  LEFT\tWaL  ") || filter.size(editor.doc)!=0) return false;
    if (!refresh(" \t ") || filter.size(editor.doc)!=editor.doc.objects.size()) return false;
    for (std::size_t i=0;i<filter.size(editor.doc);++i)
        if (filter.index(i)!=i) return false;
    return editor.selected=="wall-a" && !editor.dirty;
}
bool sceneHierarchyInteractionContract() {
    EditorSession editor;
    EditorKeymap keys;
    StudioPanelState panels;
    panels.probe=true;
    auto& io=ImGui::GetIO();
    const auto frame=[&](bool enabled=true) {
        ImGui::NewFrame();
        ImGui::SetWindowPos("Scene Hierarchy",{10,30});
        ImGui::SetWindowSize("Scene Hierarchy",{320,330});
        ImGui::SetWindowFocus("Scene Hierarchy");
        panels.probes.clear();
        drawStudioPanels(editor,keys,panels,enabled,false);
        ImGui::Render();
    };
    const auto row=[&](const char* id) {
        return std::ranges::find(panels.probes,id,&StudioWidgetProbe::id);
    };
    const auto hover=[&](const char* id) {
        const auto item=row(id);
        if (item==panels.probes.end()) return false;
        const auto r=item->logicalRect;
        io.AddMousePosEvent(r.x+r.w/2,r.y+r.h/2);
        frame();
        return true;
    };
    const auto click=[&](bool enabled=true) {
        io.AddMouseButtonEvent(0,true);
        frame(enabled);
        io.AddMouseButtonEvent(0,false);
        frame(enabled);
    };
    editor.select("spawn");
    frame();
    frame();
    if (!hover("hierarchy-search")) return false;
    click();
    io.AddInputCharactersUTF8("left WALL-a");
    frame();
    if (editor.selected!="spawn" || row("object.wall-a")==panels.probes.end() ||
        row("object.wall-b")!=panels.probes.end()) return false;
    io.AddKeyEvent(ImGuiKey_Escape,true);
    frame();
    io.AddKeyEvent(ImGuiKey_Escape,false);
    frame();
    if (panels.search[0] || editor.selected!="spawn" || row("object.wall-b")==panels.probes.end()) return false;
    if (!hover("object.wall-a")) return false;
    click();
    if (editor.selected!="wall-a" || panels.frameSelectionRequested) return false;
    click();
    if (!panels.frameSelectionRequested) return false;
    panels.frameSelectionRequested=false;
    click(false);
    click(false);
    if (panels.frameSelectionRequested || editor.selected!="wall-a") return false;
    // Click opposite sides of the boundary, two pixels apart and within the
    // double-click interval. Both rows should select, neither should frame.
    const auto first=row("object.wall-a");
    const auto second=row("object.wall-b");
    if (first==panels.probes.end() || second==panels.probes.end()) return false;
    const auto r=second->logicalRect;
    const float x=r.x+r.w/2;
    io.AddMousePosEvent(x,r.y-1);
    frame();
    click();
    if (editor.selected!="wall-a" || panels.frameSelectionRequested) return false;
    io.AddMousePosEvent(x,r.y+1);
    frame();
    click();
    if (panels.frameSelectionRequested || editor.selected!="wall-b" || editor.dirty) return false;
    // Hold Shift only through pointer-down. The release must still extend.
    if (!hover("object.wall-a")) return false;
    io.AddKeyEvent(ImGuiMod_Shift,true);
    frame();
    io.AddMouseButtonEvent(0,true);
    frame();
    io.AddKeyEvent(ImGuiMod_Shift,false);
    frame();
    io.AddMouseButtonEvent(0,false);
    frame();
    if (editor.selectionOrder()!=SelectionOrder{"wall-b","wall-a"} ||
        editor.selected!="wall-a" || panels.frameSelectionRequested) return false;
    io.AddKeyEvent(ImGuiMod_Ctrl,true);
    frame();
    if (!hover("object.wall-b")) return false;
    click();
    io.AddKeyEvent(ImGuiMod_Ctrl,false);
    frame();
    return !panels.frameSelectionRequested && editor.selected=="wall-a" &&
        editor.selectionOrder()==SelectionOrder{"wall-a"} && !editor.dirty && editor.history.empty();
}
}
