#pragma once
#include "ui/studio/StudioProjectMaps.hpp"
#include <chrono>
#include <fstream>

namespace novacore::editor {
inline bool projectMapUiContract() {
    namespace fs=std::filesystem;
    std::error_code ec;
    const auto temp=fs::temp_directory_path(ec)/("studio-maps-"+std::to_string(std::chrono::steady_clock::now().time_since_epoch().count()));
    if (ec||!fs::create_directory(temp,ec)) return false;
    struct Cleanup {
        fs::path path;
        ~Cleanup() { std::error_code error; fs::remove_all(path,error); }
    } cleanup{temp};
    const auto root=fs::canonical(temp,ec);
    if (ec||!fs::create_directories(root/"configs/maps",ec)) return false;
    EditorSession seed,editor;
    seed.output=root/"configs/maps/test.world.json";
    if (!seed.save()) return false;
    { std::ofstream(root/"configs/maps/locked.match")<<"settings"; }
    auto& io=ImGui::GetIO();
    StudioPanelState panels;
    panels.probe=panels.maps.requested=true;
    const auto frame=[&] {
        ImGui::NewFrame();
        panels.probes.clear();
        drawProjectMaps(editor,panels,true,root);
        ImGui::Render();
    };
    const auto probe=[&](const char* id){return std::ranges::find(panels.probes,id,&StudioWidgetProbe::id);};
    const auto click=[&](const char* id) {
        const auto item=probe(id);
        if (item==panels.probes.end()) return false;
        const auto r=item->logicalRect;
        io.AddMousePosEvent(r.x+r.w/2,r.y+r.h/2); frame();
        io.AddMouseButtonEvent(0,true); frame();
        io.AddMouseButtonEvent(0,false); frame(); frame();
        return true;
    };
    editor.addBox();
    frame(); frame(); frame();
    const auto* locked="map:configs/maps/locked.match";
    const auto* valid="map:configs/maps/test.world.json";
    if (!click(locked)||!click("maps-open")||!editor.source.empty()) return false;
    if (!click("maps-search")) return false;
    io.AddInputCharactersUTF8("TEST.WORLD"); frame(); frame();
    if (probe(locked)!=panels.probes.end()||!click(valid)||!click("maps-open")||
        !editor.source.empty()||!editor.dirty||!click("maps-cancel")) return false;
    if (!editor.dirty||!editor.source.empty()) return false;
    panels.maps.requested=true;
    frame(); frame(); frame();
    if (!click(valid)||!click("maps-discard")||!click("maps-open")) return false;
    if (editor.output!=seed.output||editor.source!=seed.output||editor.dirty||!editor.history.empty()) return false;
    editor.output.clear(); // Same authorization state as JSON opened with --map.
    editor.addBox();
    panels.maps.requested=true;
    frame(); frame(); frame();
    if (probe("maps-save")!=panels.probes.end()||!click(valid)||!click("maps-save")||editor.dirty||
        editor.output!=seed.output||!click("maps-open")) return false;
    return editor.doc.objects.size()==seed.doc.objects.size()+1;
}
} // namespace novacore::editor
