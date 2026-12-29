#pragma once
#include "document/Assembly.hpp"
#include "ui/studio/StudioArrange.hpp"
#include <cstdio>

namespace novacore::editor {
struct StudioAssembly {
    bool open=false,editing=false;
    int pick=0;
    assembly::Settings settings;
    std::shared_ptr<const Arrangement> plan;
    std::vector<std::string> library;
    WorldDocument source;
    std::size_t part{};
    char family[41]{},variant[41]{};
    std::string error;

    void close() {
        open=false;
        plan.reset();
        pick=0;
        error.clear();
    }

    void refresh(const AssetBrowser& browser) {
        library.clear();
        error=kit::list(browser.projectRoot(),library);
        std::erase_if(library,[](const auto& id){return assembly::familyOf(id).empty();});
    }

    void load(const AssetBrowser& browser,const std::string& id) {
        source={};
        editing=false;
        error=kit::load(browser.projectRoot(),id,source);
        if (error.empty()) error=assembly::validate(source);
        if (!error.empty()) { source={}; return; }
        const auto name=assembly::familyOf(id);
        std::snprintf(family,sizeof family,"%s",name.c_str());
        variant[0]=0;
        part=source.objects.size()-1;
    }

    void save(EditorSession& e,const AssetBrowser& browser,WorldMeshResources& resources) {
        if (!assembly::label(family)||!assembly::label(variant)) {
            error="Enter family and variant. Use letters, numbers, underscores or single internal hyphens.";
            return;
        }
        auto doc=std::make_shared<WorldDocument>(source);
        doc->id="Assembly-"+std::string(family)+"--"+variant;
        error=assembly::validate(*doc);
        if (!error.empty()) return;
        if (auto invalid=world::validateWorldDocument(*doc)) { error=*invalid; return; }
        error=resources.prepareKit(browser,e,doc);
        if (!error.empty()) return;
        error=kit::store(browser.projectRoot(),*doc);
        if (!error.empty()) return;
        refresh(browser);
        load(browser,doc->id);
        e.status="Saved "+doc->id;
    }

    void rebuild(const EditorSession& e,const WorldMeshResources& resources) {
        error.clear();
        auto draft=assembly::plan(e,resources.kit(),settings,
            [&](const WorldObject& o){return resources.kitBounds(o);},
            [&](math::Vec3 p)->std::optional<float> {
                render::RenderCamera3D ray;
                ray.position=p+math::Vec3{0,.55F,0};
                ray.pitchDegrees=-90.F;
                ray.farPlane=1.1F;
                const auto hit=placementOnSupport(e,&resources,ray,2,2,1,1);
                if (!hit) return {};
                return hit->y;
            });
        // Arming the tool must not show a fictitious row at world zero.
        // Keep the budget diagnostic even before the first viewport click.
        if (pick==1) {
            draft.objects.clear();
            draft.sources.clear();
            draft.sourceBounds={};
            draft.previewBounds={};
            if (draft.requested<=e.room()) draft.error.clear();
        }
        plan=std::make_shared<Arrangement>(std::move(draft));
    }

    void begin(EditorSession& e,const AssetBrowser& browser,WorldMeshResources& resources,bool update) {
        if (!buildingEditable(e)) { error="Finish the current operation on a World map."; return; }
        assembly::Settings next;
        if (update) {
            std::vector<std::size_t> rows;
            error=assembly::selected(e,assembly::familyOf(source.id),next,rows);
            if (!error.empty()) return;
        }
        auto doc=std::make_shared<WorldDocument>();
        error=kit::load(browser.projectRoot(),source.id,*doc);
        if (!error.empty()) return;
        error=resources.prepareKit(browser,e,doc);
        if (!error.empty()) return;
        settings=next;
        pick=update?0:1;
        rebuild(e,resources);
    }

    static bool vectorField(const char* name,math::Vec3& v) {
        float values[]{v.x,v.y,v.z};
        if (!ImGui::InputFloat3(name,values,"%.3f")) return false;
        v={values[0],values[1],values[2]};
        return true;
    }

    static void assetField(const char* title,std::string& id) {
        char text[256]{};
        std::snprintf(text,sizeof text,"%s",id.c_str());
        if (ImGui::InputText(title,text,sizeof text,ImGuiInputTextFlags_AutoSelectAll)) id=text;
    }

    void component(StudioPanelState& panels) {
        auto& all=source.objects;
        const auto title=[](const WorldObject& o){return o.id+" / "+o.name;};
        if (ImGui::BeginCombo("Part",title(all[part]).c_str())) {
            for (std::size_t i=0;i<all.size();++i)
                if (ImGui::Selectable(title(all[i]).c_str(),i==part)) part=i;
            ImGui::EndCombo();
        }
        const WorldObject* owner=nullptr;
        std::vector<std::size_t> linked;
        group::buildings(source,[&](auto model,auto body,auto) {
            if (body==part) owner=&all[model];
            if (model==part) linked.push_back(body);
        });
        auto& o=all[part];
        if (owner) ImGui::TextDisabled("Linked model  /  %s",owner->id.c_str());
        if (!linked.empty()) ImGui::TextDisabled("Linked bodies  /  %zu",linked.size());
        ImGui::TextDisabled("Anchor  /  %s",all.back().id.c_str());
        ImGui::SameLine();
        ImGui::BeginDisabled(owner||part+1==all.size());
        const bool change=ImGui::Button("Make anchor");
        probeStudioWidget(panels,"assembly-anchor");
        ImGui::EndDisabled();
        if (change) {
            assembly::anchor(source,part);
            part=all.size()-1;
            return;
        }
        ImGui::BeginDisabled(part+1==all.size());
        auto offset=o.position;
        if (vectorField("Local m",offset)) {
            for (auto index:linked) all[index].position=all[index].position+(offset-o.position);
            o.position=offset;
        }
        ImGui::EndDisabled();
        if (auto* mesh=std::get_if<world::WorldMeshInstance>(&o.data)) {
            assetField("Model",mesh->assetId);
            probeStudioWidget(panels,"assembly-model");
            if (linked.empty()) vectorField("Scale",mesh->scale);
            else ImGui::TextDisabled("Linked bodies follow position and unit scale.");
        } else {
            auto& box=std::get<world::WorldBox>(o.data);
            vectorField("Half size",box.halfExtents);
            if (!owner) ImGui::Checkbox("Blocking",&box.blocksMovement);
        }
        if (group::colliderStem(o).empty()) {
            assetField("Texture",o.textureAssetId);
            probeStudioWidget(panels,"assembly-texture");
            if (!o.textureAssetId.empty()) {
                source.schemaVersion=std::max(source.schemaVersion,3U);
                ImGui::InputFloat("Tiling",&o.textureTiling,.25F,1.F,"%.2f");
            } else o.textureTiling=1.F;
        }
    }

    void libraryPanel(EditorSession& e,StudioPanelState& panels,const AssetBrowser& browser,WorldMeshResources& resources) {
        if (!editing) {
            if (ImGui::Button("From selection")) {
                error=assembly::capture(e,source);
                if (error.empty()) {
                    editing=true;
                    family[0]=variant[0]=0;
                    part=source.objects.size()-1;
                }
            }
            probeStudioWidget(panels,"assembly-capture");
            ImGui::SameLine();
            if (ImGui::Button("Refresh")) refresh(browser);
            ImGui::TextDisabled("Last selected part becomes the anchor.");
            ImGui::SeparatorText("Project variants");
            if (ImGui::BeginListBox("##library",{-1,ImGui::GetTextLineHeightWithSpacing()*6.F})) {
                for (const auto& id:library) {
                    const auto name=assembly::familyOf(id);
                    const auto label=name+"  /  "+id.substr(assembly::prefix.size()+name.size()+2);
                    if (ImGui::Selectable(label.c_str(),source.id==id)) load(browser,id);
                    probeStudioWidget(panels,"assembly-"+id);
                }
                ImGui::EndListBox();
            }
            if (!editing&&!source.objects.empty()) {
                ImGui::TextWrapped("%s",source.id.c_str());
                ImGui::TextDisabled("%zu objects  /  anchor %s",source.objects.size(),source.objects.back().id.c_str());
                if (ImGui::Button("Edit variant")) editing=true;
                probeStudioWidget(panels,"assembly-edit");
                ImGui::SeparatorText("World");
                if (ImGui::Button("Draw segment")) begin(e,browser,resources,false);
                probeStudioWidget(panels,"assembly-draw");
                ImGui::SameLine();
                if (ImGui::Button("Update selected")) begin(e,browser,resources,true);
                probeStudioWidget(panels,"assembly-update");
                ImGui::TextWrapped("To change one existing unit, select any of its parts and choose a variant of the same family.");
            }
        } else {
            ImGui::SeparatorText("New variant");
            ImGui::InputText("Family",family,sizeof family);
            probeStudioWidget(panels,"assembly-family");
            ImGui::InputText("Variant",variant,sizeof variant);
            probeStudioWidget(panels,"assembly-variant");
            component(panels);
            if (ImGui::Button("Save variant")) save(e,browser,resources);
            probeStudioWidget(panels,"assembly-save");
            ImGui::SameLine();
            if (ImGui::Button("Discard")) { editing=false; source={}; error.clear(); }
            ImGui::TextDisabled("Existing variants are kept unchanged.");
        }
    }

    bool preview(EditorSession& e,StudioPanelState& panels,WorldMeshResources& resources,
                 const StudioArrange& view,StudioFrame& frame) {
        const bool update=!settings.target.empty();
        ImGui::TextWrapped("%s",plan->kit->id.c_str());
        bool changed=false;
        if (update) ImGui::TextDisabled("Updating %s",settings.target.c_str());
        else {
            if (ImGui::Button("Pick start")) { pick=1; changed=true; }
            ImGui::SameLine();
            if (ImGui::Button("Pick end")) pick=2;
            ImGui::SameLine();
            if (ImGui::Button("Use fields")) { pick=0; changed=true; }
            probeStudioWidget(panels,"assembly-fields");
            ImGui::TextColored({.46F,.90F,.72F,1},"%s",pick==1?"Click start in World":pick==2?
                "Click end in World":"Adjust the row or apply.");
        }
        changed|=vectorField("Start m",settings.start);
        if (!update) {
            changed|=vectorField("End m",settings.end);
            changed|=ImGui::InputFloat("Spacing m",&settings.spacing,.25F,1.F,"%.2f");
            probeStudioWidget(panels,"assembly-spacing");
            changed|=ImGui::Checkbox("Find flat support per unit",&settings.ground);
        } else settings.end=settings.start;
        changed|=ImGui::Checkbox("Use bottom as ground reference",&settings.base);
        changed|=ImGui::InputFloat("Unit scale",&settings.scale,.1F,.5F,"%.3f");
        probeStudioWidget(panels,"assembly-scale");
        changed|=ImGui::InputFloat("Yaw",&settings.yaw,0,0,"%.2f");
        if (ImGui::Button("-90")) { settings.yaw=std::remainder(settings.yaw-90.F,360.F); changed=true; }
        ImGui::SameLine();
        if (ImGui::Button("+90")) { settings.yaw=std::remainder(settings.yaw+90.F,360.F); changed=true; }
        probeStudioWidget(panels,"assembly-right");
        if (changed) rebuild(e,resources);
        ImGui::SameLine();
        ImGui::BeginDisabled(!plan->ready());
        if (ImGui::Button("Frame")) frame.frameArrangement=true;
        ImGui::EndDisabled();
        ImGui::SameLine();
        if (ImGui::Button("Map")) frame.arrangementOverview=true;
        ImGui::Separator();
        if (plan->sourceBounds.populated) {
            const auto v=plan->sourceBounds.high-plan->sourceBounds.low;
            ImGui::Text("Unit  %.2f x %.2f x %.2f m",v.x,v.y,v.z);
            const auto length=settings.length();
            if (length>0) {
                const auto delta=settings.end-settings.start;
                ImGui::Text("Run %.2f m  /  gap %.2f m",length,
                    settings.spacing-(std::abs(delta.x)*v.x+std::abs(delta.z)*v.z)/length);
            }
        }
        if (plan->ready())
            ImGui::TextColored({.46F,.90F,.72F,1},"%zu units  /  %zu objects  /  %zu total",
                plan->objects.size()/plan->kit->objects.size(),plan->objects.size(),
                plan->sourceCount-plan->replaced.size()+plan->objects.size());
        else ImGui::TextWrapped("%s",plan->error.c_str());
        bool applied=false;
        ImGui::BeginDisabled(pick||!plan->ready()||view.shown.lock()!=plan);
        if (ImGui::Button("Apply")) {
            error=resources.kitAssetsError(true);
            if (error.empty()) applied=plan->apply(e);
            else e.status=error;
        }
        probeStudioWidget(panels,"assembly-apply");
        ImGui::EndDisabled();
        ImGui::SameLine();
        if (ImGui::Button("Cancel")) open=false;
        probeStudioWidget(panels,"assembly-cancel");
        return applied;
    }

    bool draw(EditorSession& e,StudioPanelState& panels,const AssetBrowser& browser,
              WorldMeshResources& resources,const StudioArrange& view,StudioFrame& frame,bool enabled) {
        if (!open) return false;
        if (plan&&(!plan->current(e)||plan->kit!=resources.kit())) {
            e.status="Assembly preview expired.";
            close();
            return true;
        }
        const auto* main=ImGui::GetMainViewport();
        const auto width=std::min(main->WorkSize.x-16.F,ImGui::GetFontSize()*24.F);
        ImGui::SetNextWindowSize({width,std::min(main->WorkSize.y-32.F,ImGui::GetFrameHeightWithSpacing()*21.F)},ImGuiCond_Appearing);
        ImGui::SetNextWindowPos({main->WorkPos.x+main->WorkSize.x-width-8.F,main->WorkPos.y+16.F},ImGuiCond_Appearing);
        bool applied=false;
        if (ImGui::Begin("Assemblies",&open,ImGuiWindowFlags_NoDocking|ImGuiWindowFlags_NoCollapse|ImGuiWindowFlags_NoSavedSettings)) {
            if (ImGui::IsWindowAppearing()) refresh(browser);
            ImGui::BeginDisabled(!enabled);
            if (enabled&&ImGui::IsKeyPressed(ImGuiKey_Escape,false)) open=false;
            if (open) {
                if (plan) applied=preview(e,panels,resources,view,frame);
                else libraryPanel(e,panels,browser,resources);
                if (!error.empty()) ImGui::TextWrapped("%s",error.c_str());
            }
            ImGui::EndDisabled();
        }
        ImGui::End();
        if (open&&!applied) return false;
        if (plan&&!applied) e.status="Assembly preview cancelled.";
        close();
        return true;
    }

    void track(const EditorSession& e,const WorldMeshResources& resources,const StudioArrange& view,
               const NativeInput& native,const StudioFrame& frame) {
        const auto& io=ImGui::GetIO();
        const auto& v=frame.viewportPixels;
        if (!native.focused||native.relative||frame.dropBlocked||frame.pointerBlocked||io.WantTextInput||
            ImGui::IsAnyItemActive()||!native.width||!native.height||
            view.shownWidth!=native.pixelWidth||view.shownHeight!=native.pixelHeight||
            v.x!=view.shownRegion.x||v.y!=view.shownRegion.y||v.w!=view.shownRegion.w||v.h!=view.shownRegion.h) return;
        const auto origin=ImGui::GetMainViewport()->Pos;
        const auto mouse=io.MousePos;
        const float x=(mouse.x-origin.x)*view.shownWidth/native.width;
        const float y=(mouse.y-origin.y)*view.shownHeight/native.height;
        if (!v.contains(x,y)) return;
        if (!frame.keyboardBlocked&&ImGui::IsKeyPressed(ImGuiKey_R,false)&&!io.KeyCtrl&&!io.KeyAlt&&!io.KeySuper) {
            settings.yaw=std::remainder(settings.yaw+(io.KeyShift?-90.F:90.F),360.F);
            rebuild(e,resources);
        }
        if (!pick) return;
        const auto point=settings.ground?placementOnSupport(e,&resources,view.shownCamera,view.shownWidth,view.shownHeight,x,y):
            placementOnPlane(view.shownCamera,view.shownWidth,view.shownHeight,x,y,settings.start.y);
        auto* overlay=ImGui::GetForegroundDrawList();
        const auto color=point?IM_COL32(97,249,183,255):IM_COL32(255,103,87,255);
        overlay->AddCircle(mouse,8.F,color,16,2.F);
        if (!point) {
            overlay->AddText({mouse.x+12,mouse.y},color,"No flat surface");
            return;
        }
        const auto grid=e.placement.gridStep;
        const math::Vec3 snapped{std::round(point->x/grid)*grid,point->y,std::round(point->z/grid)*grid};
        if (pick==2) {
            const auto delta=snapped-settings.start;
            const auto measure=std::format("End   {:.2f} m",std::hypot(delta.x,delta.z));
            overlay->AddText({mouse.x+12,mouse.y},color,measure.c_str());
        } else overlay->AddText({mouse.x+12,mouse.y},color,"Start");
        if (!ImGui::IsMouseClicked(ImGuiMouseButton_Left)) return;
        settings.end=snapped;
        if (pick==1) { settings.start=settings.end; pick=2; }
        else pick=0;
        rebuild(e,resources);
    }
};
} // namespace novacore::editor
