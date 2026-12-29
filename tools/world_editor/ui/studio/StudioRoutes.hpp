#pragma once
#include "document/WalkLibrary.hpp"
#include "document/WalkProbe.hpp"
#include "document/WalkScene.hpp"
#include "ui/studio/StudioArrange.hpp"
#include "ui/studio/StudioRouteEdit.hpp"
#include "imgui.h"
#include <algorithm>
#include <cstdio>
#include <map>
#include <tuple>

namespace novacore::editor::route {

// Routes are project data. None of their edits change a map revision, its
// history, the current object ID allocator or the selected playtest file.
struct StudioRoutes {
    bool open=false;

    void pause() {
        if (visible) { edit.reset(); visible=false; }
    }

    bool draw(EditorSession& editor,StudioPanelState& panels,const AssetBrowser* browser,
              const WorldMeshResources* meshes,const std::filesystem::path& project,
              StudioFrame& frame,bool enabled) {
        const bool loaded=session!=&editor||generation!=editor.documentGeneration||
            project!=projectPath||editor.source!=sourcePath||editor.doc.id!=world;
        if (loaded||!visible) activate(editor,project);
        Library library(std::get<0>(active),world);
        if (!visible||loaded) {
            generation=editor.documentGeneration;
            edit.reset();
            visible=true;
            refresh(library);
            if (!hasDraft()&&loaded&&!names.empty()) {
                const auto it=std::ranges::find(names,current.name);
                load(library,it==names.end()?names.front():*it);
            }
            pending=true;
        }
        if (revision!=editor.revision||catalog!=(browser?browser->catalogRevision():0)||editor.drag||loaded) {
            pending=true;
            retryBounds=true;
        }
        const auto* main=ImGui::GetMainViewport();
        const float width=std::min(main->WorkSize.x-12.F,ImGui::GetFontSize()*29.F);
        const float height=std::min(main->WorkSize.y-12.F,ImGui::GetFrameHeightWithSpacing()*23.F);
        if (width<100||height<80) return false;
        ImGui::SetNextWindowSize({width,height},ImGuiCond_Appearing);
        ImGui::SetNextWindowPos({main->WorkPos.x+main->WorkSize.x-width-6.F,main->WorkPos.y+6.F},ImGuiCond_Appearing);
        ImGui::SetNextWindowSizeConstraints({std::min(425.F,width),std::min(300.F,height)},main->WorkSize);
        bool consumed=false;
        if (ImGui::Begin("Walk routes",&open,ImGuiWindowFlags_NoDocking|ImGuiWindowFlags_NoCollapse|
                         ImGuiWindowFlags_NoSavedSettings)) {
            // Text focus, open confirmations and drag state belong to this map.
            ImGui::PushID(contextId);
            ImGui::BeginDisabled(!enabled);
            controls(library,panels);
            ImGui::Separator();
            if (edit.controls(current,panels,enabled)) modified();
            ImGui::Separator();
            ImGui::BeginDisabled(current.points.size()<2);
            if (button(panels,"Check","route-check")) {
                refresh(library);
                pending=true;
                consumed=true;
            }
            ImGui::EndDisabled();
            ImGui::SameLine();
            ImGui::BeginDisabled(current.points.empty());
            if (button(panels,"Frame route","route-frame")) {
                ViewExtent bounds;
                for (auto p:current.points) bounds.include({"point","Point",p,world::WorldBox{{1,profile.standing,1}}});
                frame.frameRoute=bounds;
                consumed=true;
            }
            ImGui::EndDisabled();
            ImGui::SameLine();
            if (button(panels,"Reverse","route-reverse")&&current.points.size()>=2) {
                std::ranges::reverse(current.points);
                edit.reset();
                modified();
            }
            if (pending&&!editor.drag) evaluate(editor,browser,meshes);
            if (editor.drag) ImGui::TextDisabled("Release the transform to check again.");
            else consumed|=summary(editor,panels);
            ImGui::EndDisabled();
            if (!message.empty()) ImGui::TextWrapped("%s",message.c_str());
            windowX=ImGui::GetWindowPos().x-main->Pos.x;
            ImGui::PopID();
        }
        ImGui::End();
        if (!open) pause();
        return consumed||!open;
    }

    bool overlay(EditorSession& editor,const WorldMeshResources* meshes,const StudioArrange& view,
                 StudioFrame& frame,StudioPanelState& panels,bool enabled) {
        if (frame.frameRoute) {
            auto& area=frame.routeRegion=frame.viewportPixels;
            const auto sx=ImGui::GetIO().DisplayFramebufferScale.x;
            const auto free=windowX*sx-area.x-10.F;
            if (free>100) area.w=std::min(area.w,free);
        }
        if (editor.drag) return false;
        const auto editing=edit.active();
        if (edit.overlay(current,report,editor,meshes,view,frame,enabled,&panels)) modified();
        return editing||edit.active();
    }

private:
    RouteEdit edit;
    Route current;
    Profile profile;
    Report report;
    std::vector<std::string> names;
    using Path=std::filesystem::path;
    using Key=std::tuple<Path,Path,std::string>;
    struct Draft {
        Route route;
        std::string title;
    };
    std::map<Key,Draft> drafts;
    Key active;
    Path projectPath,sourcePath;
    int contextId{};
    std::string world,message,profileError;
    const EditorSession* session{};
    std::uint64_t generation{},revision{};
    std::size_t catalog{};
    bool visible=false,pending=true,dirty=false,retryBounds=true;
    float windowX{};
    char title[129]{};

    bool hasDraft() const { return dirty||current.name!=title; }

    static Path identity(const Path& path) {
        if (path.empty()) return {};
        std::error_code ec;
        const auto canonical=std::filesystem::weakly_canonical(path,ec);
        return ec?path.lexically_normal():canonical;
    }

    // Keep only inactive, unsaved points and their pending Save As title.
    // A copy may share a world ID with the original. Never share its draft.
    void activate(const EditorSession& editor,const Path& project) {
        session=&editor;
        projectPath=project;
        sourcePath=editor.source;
        world=editor.doc.id;
        auto base=identity(project);
        Key next{base,identity(sourcePath.empty()?Path{}:base/sourcePath),world};
        if (next==active) return;
        if (hasDraft()) drafts.insert_or_assign(active,Draft{std::move(current),title});
        active=std::move(next);
        ++contextId;
        reset({});
        if (auto draft=drafts.extract(active);!draft.empty()) {
            current=std::move(draft.mapped().route);
            std::snprintf(title,sizeof(title),"%s",draft.mapped().title.c_str());
            dirty=true;
        }
    }

    static bool button(StudioPanelState& panels,const char* label,const char* probe) {
        const bool result=ImGui::Button(label);
        probeStudioWidget(panels,probe);
        return result;
    }
    void modified() {
        pending=dirty=true;
        report={};
        message.clear();
    }
    void reset(Route replacement) {
        current=std::move(replacement);
        std::snprintf(title,sizeof(title),"%s",current.name.c_str());
        edit.reset();
        modified();
        dirty=false;
    }
    void refresh(const Library& library) {
        names.clear();
        message=library.list(names);
        profile={};
        profileError=library.profile(profile);
    }
    void load(const Library& library,const std::string& name) {
        Route next;
        message=library.load(name,next);
        if (message.empty()) reset(std::move(next));
    }
    void controls(const Library& library,StudioPanelState& panels) {
        const bool named=!current.name.empty();
        ImGui::SetNextItemWidth(std::max(80.F,ImGui::GetContentRegionAvail().x-165.F));
        ImGui::BeginDisabled(hasDraft());
        const bool select=ImGui::BeginCombo("##routes",named?current.name.c_str():"Choose a route");
        probeStudioWidget(panels,"route-list");
        if (select) {
            if (names.empty()) ImGui::TextDisabled("No saved routes in this world");
            for (const auto& name:names) {
                if (ImGui::Selectable(name.c_str(),name==current.name)) load(library,name);
                if (panels.probe) probeStudioWidget(panels,"route-load-"+name);
            }
            ImGui::EndCombo();
        }
        ImGui::SameLine();
        if (button(panels,"New","route-new")) reset({});
        ImGui::EndDisabled();
        ImGui::SameLine();
        if (button(panels,hasDraft()?"Discard...":"Reload","route-reload")) {
            if (hasDraft()) ImGui::OpenPopup("Discard route edits?");
            else {
                refresh(library);
                if (named) load(library,current.name);
                pending=true;
            }
        }
        if (ImGui::BeginPopup("Discard route edits?")) {
            ImGui::TextUnformatted("Discard unsaved route edits?");
            if (button(panels,"Discard","route-discard")) {
                const auto saved=current.name;
                reset({});
                if (!saved.empty()) load(library,saved);
                ImGui::CloseCurrentPopup();
            }
            ImGui::SameLine();
            if (ImGui::Button("Keep editing")) ImGui::CloseCurrentPopup();
            ImGui::EndPopup();
        }
        ImGui::SetNextItemWidth(std::max(70.F,ImGui::GetContentRegionAvail().x-176.F));
        ImGui::InputTextWithHint("##route-name","Route name",title,sizeof(title));
        probeStudioWidget(panels,"route-name");
        ImGui::SameLine();
        const bool update=title==current.name;
        ImGui::BeginDisabled(!*title||current.points.size()<2);
        if (button(panels,update?"Save":"Save as","route-save")) {
            auto next=current;
            next.name=title;
            message=library.save(next,update);
            if (message.empty()) {
                current.name=next.name;
                dirty=false;
                refresh(library);
                pending=true;
                if (message.empty()) message="Saved "+current.name;
            }
        }
        ImGui::EndDisabled();
        ImGui::SameLine();
        ImGui::BeginDisabled(!update||!named||hasDraft());
        if (button(panels,"Delete...","route-remove")) ImGui::OpenPopup("Delete route?");
        ImGui::EndDisabled();
        if (ImGui::BeginPopup("Delete route?")) {
            ImGui::Text("Delete %s?",current.name.c_str());
            if (button(panels,"Delete","route-confirm-remove")) {
                message=library.remove(current.name);
                if (message.empty()) {reset({}); refresh(library);}
                ImGui::CloseCurrentPopup();
            }
            ImGui::SameLine();
            if (ImGui::Button("Cancel")) ImGui::CloseCurrentPopup();
            ImGui::EndPopup();
        }
        if (hasDraft()) {
            ImGui::TextDisabled("Unsaved route  /  Kept in this session until saved or discarded.");
            probeStudioWidget(panels,"route-draft");
        }
    }
    void evaluate(const EditorSession& editor,const AssetBrowser* browser,const WorldMeshResources* meshes) {
        report={};
        revision=editor.revision;
        catalog=browser?browser->catalogRevision():0;
        pending=false;
        if (!profileError.empty()) { report.error=profileError; return; }
        if (current.points.size()<2) return;
        std::vector<Obstacle> scene;
        bool missing=false;
        report.error=obstacles(editor.doc,
            [&](const std::string& id){return browser?browser->find(id):nullptr;},
            [&](const std::string& id){
                const auto* bounds=browser&&meshes?meshes->sourceBounds(*browser,id):nullptr;
                missing|=!bounds;
                return bounds;
            },scene);
        // The application refreshes imported geometry after building this
        // frame. Retry once for a newly opened map or a catalog replacement.
        pending=missing&&retryBounds;
        retryBounds=false;
        if (report.error.empty()) report=probe(current,profile,scene);
    }
    bool summary(EditorSession& e,StudioPanelState& panels) {
        ImGui::TextDisabled("Radius %.2f   Stand %.2f   Duck %.2f   Step %.2f m",
            profile.radius,profile.standing,profile.crouching,profile.step);
        const auto label=[](Kind kind,const char* text) {
            ImGui::TextColored(ImGui::ColorConvertU32ToFloat4(routeColor(kind)),"%s",text);
        };
        label(Kind::Walk,"Walk"); ImGui::SameLine(); label(Kind::Crouch,"Duck"); ImGui::SameLine();
        label(Kind::Step,"Step"); ImGui::SameLine(); label(Kind::Fall,"Fall"); ImGui::SameLine();
        label(Kind::Blocked,"Blocked");
        bool focus=false;
        if (!report.error.empty()) {
            ImGui::TextWrapped("%s",report.error.c_str());
            probeStudioWidget(panels,"route-error");
        } else if (report.samples.empty()) ImGui::TextDisabled("Draw at least two points to check.");
        else {
            const auto& last=report.samples.back();
            const auto has=[&](Kind kind){return std::ranges::find(report.samples,kind,&Sample::kind)!=report.samples.end();};
            const bool stopped=last.kind==Kind::Blocked||last.kind==Kind::Fall;
            ImGui::Text("%.2f m  /  %zu points",report.distance,current.points.size());
            ImGui::SameLine();
            if (stopped) {
                ImGui::Text("Leg %zu: %s",last.segment+1,last.kind==Kind::Fall?"Free fall":"Blocked");
                probeStudioWidget(panels,last.kind==Kind::Fall?"route-fall":"route-blocked");
            } else {
                ImGui::TextUnformatted("Passable");
                probeStudioWidget(panels,"route-clear");
            }
            if (has(Kind::Crouch)) {
                ImGui::SameLine(); label(Kind::Crouch,"Duck required");
                probeStudioWidget(panels,"route-crouch");
            }
            if (has(Kind::Step)) {
                ImGui::SameLine(); label(Kind::Step,"Steps");
                probeStudioWidget(panels,"route-step");
            }
            if (!report.firstBlocker.empty()) {
                ImGui::TextWrapped("First blocker  %s",report.firstBlocker.c_str());
                if (panels.probe) probeStudioWidget(panels,"route-hit-"+report.firstBlocker);
                if (button(panels,"Focus blocker","route-focus")&&world::findWorldObject(e.doc,report.firstBlocker)) {
                    edit.reset();
                    e.select(report.firstBlocker);
                    focus=panels.frameSelectionRequested=true;
                }
            }
        }
        ImGui::TextWrapped("Static capsule sweeps on boxes and mesh proxies. No jumps, momentum or fall prediction.");
        return focus;
    }
};
} // namespace novacore::editor::route
