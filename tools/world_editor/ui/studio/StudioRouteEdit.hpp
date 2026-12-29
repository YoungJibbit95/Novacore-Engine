#pragma once

#include "document/WalkRoute.hpp"
#include "ui/studio/StudioArrange.hpp"
#include "viewport/MeshPlacement.hpp"
#include "imgui.h"
#include <algorithm>
#include <cmath>
#include <cstdio>
#include <optional>
#include <string>

namespace novacore::editor::route {

inline ImU32 routeColor(Kind kind) {
    switch (kind) {
    case Kind::Walk:    return IM_COL32(92,237,151,255);
    case Kind::Crouch:  return IM_COL32(72,207,255,255);
    case Kind::Step:    return IM_COL32(255,198,65,255);
    case Kind::Fall:    return IM_COL32(206,139,255,255);
    case Kind::Blocked: return IM_COL32(255,91,84,255);
    }
    return IM_COL32_WHITE;
}

class RouteEdit {
    enum class Mode { Idle, Draw, Move, Insert };
    Mode mode=Mode::Idle;
    std::size_t selected{};
    bool plane=false,reveal=false;
    float height{};

    static constexpr ImU32 ink=IM_COL32(13,20,30,240);
    static constexpr ImU32 highlight=IM_COL32(255,255,255,255);
    static constexpr float limit=world::kWorldCoordinateLimit;

    // The World dock crops the submitted framebuffer. The ray, the overlay
    // and its hit targets all use the same camera and pixel-to-UI scale.
    struct Projection {
        const StudioArrange& view;
        const ImGuiViewport& main;
        render::CameraFrame axes=render::cameraFrame(view.shownCamera);
        render::CameraProjection clip=render::cameraProjection(view.shownCamera,view.shownWidth,view.shownHeight);
        float sx=main.Size.x/view.shownWidth,sy=main.Size.y/view.shownHeight;
        const Rect& region=view.shownRegion;
        ImVec2 low{main.Pos.x+region.x*sx,main.Pos.y+region.y*sy};
        ImVec2 high{low.x+region.w*sx,low.y+region.h*sy};

        Vec3 project(Vec3 point) const {
            const auto v=point-view.shownCamera.position;
            const auto dot=[v](Vec3 n){return v.x*n.x+v.y*n.y+v.z*n.z;};
            return {dot(axes.right)/clip.horizontalRayScale,-dot(axes.up)/clip.verticalRayScale,dot(axes.forward)};
        }
        ImVec2 screen(Vec3 p) const {
            return {main.Pos.x+main.Size.x*.5F*(1+p.x/p.z),main.Pos.y+main.Size.y*.5F*(1+p.y/p.z)};
        }
        std::optional<ImVec2> marker(Vec3 point) const {
            const auto p=project(point);
            if (p.z<clip.nearPlane||p.z>clip.farPlane) return {};
            const auto s=screen(p);
            if (s.x>=low.x&&s.y>=low.y&&s.x<high.x&&s.y<high.y) return s;
            return {};
        }
        void line(ImDrawList& draw,Vec3 from,Vec3 to,ImU32 color,float width) const {
            auto a=project(from),b=project(to);
            // Clip before dividing by depth. A segment can span the whole
            // viewport even if neither of its endpoints is visible.
            const auto cut=[&](float x,float y) {
                if (x<0&&y<0) return false;
                if (x<0) a=a+(b-a)*(x/(x-y));
                else if (y<0) b=b+(a-b)*(y/(y-x));
                return true;
            };
            const float left=2*region.x/view.shownWidth-1,right=2*(region.x+region.w)/view.shownWidth-1;
            const float top=2*region.y/view.shownHeight-1,bottom=2*(region.y+region.h)/view.shownHeight-1;
            if (cut(a.z-clip.nearPlane,b.z-clip.nearPlane)&&cut(clip.farPlane-a.z,clip.farPlane-b.z)&&
                cut(a.x-left*a.z,b.x-left*b.z)&&cut(right*a.z-a.x,right*b.z-b.x)&&
                cut(a.y-top*a.z,b.y-top*b.z)&&cut(bottom*a.z-a.y,bottom*b.z-b.y))
                draw.AddLine(screen(a),screen(b),color,width);
        }
    };

    static bool valid(float v) { return std::isfinite(v)&&std::abs(v)<=limit; }
    static bool replace(Vec3& target,Vec3 p) {
        if (!valid(p.x)||!valid(p.y)||!valid(p.z)||(target.x==p.x&&target.y==p.y&&target.z==p.z))
            return false;
        target=p;
        return true;
    }
    bool place(Route& route,Vec3 p) {
        auto& points=route.points;
        reveal=true;
        if (mode==Mode::Move) {
            mode=Mode::Idle;
            return selected<points.size()&&replace(points[selected],p);
        }
        if (points.size()>=maxPoints) return false;
        selected=mode==Mode::Draw?points.size():std::min(selected+1,points.size());
        points.insert(points.begin()+selected,p);
        if (mode==Mode::Insert||points.size()>=maxPoints) mode=Mode::Idle;
        return true;
    }

    static void path(ImDrawList& draw,const Projection& projection,const Route& route,const Report& report) {
        const auto& points=route.points;
        for (std::size_t i=1;i<points.size();++i)
            projection.line(draw,points[i-1],points[i],IM_COL32(182,197,213,170),2.F);
        // Draw the tested contacts over the intended path. Leave any
        // untested remainder neutral after the first obstruction.
        const auto& samples=report.samples;
        for (std::size_t i=1;i<samples.size();) {
            const auto& a=samples[i-1];
            const auto& b=samples[i];
            // Samples on a flat leg are collinear. One outlined stroke
            // avoids both excessive vertices and seams at close zoom.
            if (a.feet.y==b.feet.y) {
                while (i+1<samples.size()&&samples[i+1].segment==b.segment&&
                    samples[i+1].kind==b.kind&&samples[i+1].feet.y==b.feet.y) ++i;
            }
            projection.line(draw,a.feet,samples[i].feet,ink,6.F);
            projection.line(draw,a.feet,samples[i].feet,routeColor(b.kind),3.5F);
            ++i;
        }
    }

    static void events(ImDrawList& draw,const Projection& projection,const Report& report) {
        const auto& samples=report.samples;
        for (std::size_t i=0;i<samples.size();++i) {
            const auto& s=samples[i];
            if (s.kind==Kind::Walk||(i&&samples[i-1].kind==s.kind)) continue;
            const auto pos=projection.marker(s.feet);
            if (!pos) continue;
            // Short events (one stair riser or a single blocked sample)
            // must remain visible even between subpixel samples.
            const auto color=routeColor(s.kind);
            draw.AddCircleFilled(*pos,6.F,ink);
            draw.AddCircleFilled(*pos,4.F,color);
            if (s.kind==Kind::Fall||s.kind==Kind::Blocked) {
                draw.AddCircle(*pos,11,ink,24,5);
                draw.AddCircle(*pos,11,color,24,3);
            }
            if (s.kind==Kind::Blocked) {
                const ImVec2 a{pos->x-8,pos->y-8},b{pos->x+8,pos->y+8};
                draw.AddLine(a,b,color,4);
                draw.AddLine({a.x,b.y},{b.x,a.y},color,4);
            }
        }
    }

public:
    [[nodiscard]] bool active() const { return mode!=Mode::Idle; }
    void reset() { *this=RouteEdit{}; }

    bool controls(Route& route,StudioPanelState& panels,bool enabled) {
        auto& points=route.points;
        if (selected>=points.size()) selected=points.empty()?0:points.size()-1;
        bool changed=false;
        ImGui::PushID("walk-route-edit");
        ImGui::BeginDisabled(!enabled);
        const auto button=[&](const char* title,const char* id,bool disabled=false) {
            ImGui::BeginDisabled(disabled);
            const bool hit=ImGui::Button(title);
            probeStudioWidget(panels,id);
            ImGui::EndDisabled();
            return hit;
        };
        if (button("Draw","route-draw",points.size()>=maxPoints)) mode=Mode::Draw;
        ImGui::SameLine();
        if (button("Move","route-move",points.empty())) mode=Mode::Move;
        ImGui::SameLine();
        if (button("Insert after","route-insert",points.empty()||points.size()>=maxPoints)) mode=Mode::Insert;
        ImGui::SameLine();
        if (button("Delete","route-delete",points.empty())) {
            points.erase(points.begin()+selected);
            if (selected&&selected==points.size()) --selected;
            mode=Mode::Idle;
            changed=reveal=true;
        }
        ImGui::SameLine();
        if (button("Stop","route-stop",!active())) mode=Mode::Idle;
        if (ImGui::Checkbox("Fixed Y",&plane)&&plane&&!points.empty()) height=points[selected].y;
        probeStudioWidget(panels,"route-plane");
        ImGui::SameLine();
        if (plane) {
            ImGui::SetNextItemWidth(120);
            auto y=height;
            if (ImGui::DragFloat("m##plane",&y,.02F,-limit,limit,"%.3f",ImGuiSliderFlags_AlwaysClamp)&&valid(y))
                height=y;
            probeStudioWidget(panels,"route-height");
        } else ImGui::TextDisabled("Pick visible ground or slopes");
        switch (mode) {
        case Mode::Idle:
            if (points.size()>=maxPoints) ImGui::TextDisabled("Point limit reached (%zu)",maxPoints);
            else ImGui::TextDisabled("Draw on the map or select a row to edit.");
            break;
        case Mode::Draw: ImGui::TextUnformatted("Click to add. Pick a marker to move. Esc stops."); break;
        case Mode::Move: ImGui::Text("Click to move point %zu. Esc cancels.",selected+1); break;
        case Mode::Insert: ImGui::Text("Click to insert after point %zu. Esc cancels.",selected+1); break;
        }
        if (ImGui::BeginChild("points",{0,3.8F*ImGui::GetTextLineHeightWithSpacing()},ImGuiChildFlags_Borders)) {
            if (points.empty()) ImGui::TextDisabled("Two or more points define a walk.");
            for (std::size_t i=0;i<points.size();++i) {
                const auto p=points[i];
                char label[100];
                std::snprintf(label,sizeof(label),"%3zu     %.2f,  %.2f,  %.2f m###point%zu",i+1,p.x,p.y,p.z,i);
                if (ImGui::Selectable(label,selected==i)) selected=i;
                if (panels.probe) probeStudioWidget(panels,"route-point."+std::to_string(i));
                if (selected==i&&reveal) ImGui::SetScrollHereY();
            }
            reveal=false;
        }
        ImGui::EndChild();
        if (!points.empty()) {
            ImGui::PushID(static_cast<int>(selected));
            const auto p=points[selected];
            float xyz[]{p.x,p.y,p.z};
            ImGui::SetNextItemWidth(-ImGui::CalcTextSize(" X Y Z (m)").x);
            if (ImGui::DragFloat3("X Y Z (m)",xyz,.02F,-limit,limit,"%.3f",ImGuiSliderFlags_AlwaysClamp))
                changed|=replace(points[selected],{xyz[0],xyz[1],xyz[2]});
            probeStudioWidget(panels,"route-xyz");
            ImGui::PopID();
        }
        ImGui::EndDisabled();
        ImGui::PopID();
        return changed;
    }

    bool overlay(Route& route,const Report& report,EditorSession& editor,const WorldMeshResources* meshes,
                 const StudioArrange& view,StudioFrame& frame,bool enabled,StudioPanelState* panels=nullptr) {
        const auto& io=ImGui::GetIO();
        if (enabled&&active()&&!io.WantTextInput&&!ImGui::IsAnyItemActive()&&
            !ImGui::IsPopupOpen(nullptr,ImGuiPopupFlags_AnyPopupId|ImGuiPopupFlags_AnyPopupLevel)&&
            ImGui::IsKeyPressed(ImGuiKey_Escape,false)) mode=Mode::Idle;
        const auto& v=frame.viewportPixels;
        const auto& main=*ImGui::GetMainViewport();
        if (!view.shownWidth||!view.shownHeight||main.Size.x<=0||main.Size.y<=0||v.w<=0||v.h<=0||
            v.x!=view.shownRegion.x||v.y!=view.shownRegion.y||v.w!=view.shownRegion.w||v.h!=view.shownRegion.h)
            return false;
        const Projection projection{view,main};
        auto& draw=*ImGui::GetBackgroundDrawList();
        draw.PushClipRect(projection.low,projection.high,true);
        path(draw,projection,route,report);
        const auto mouse=io.MousePos;
        const float x=(mouse.x-main.Pos.x)/projection.sx,y=(mouse.y-main.Pos.y)/projection.sy;
        const bool input=enabled&&active()&&!frame.dropBlocked&&!frame.pointerBlocked&&!frame.workspaceChanged&&
            !frame.help&&!io.WantTextInput&&!ImGui::IsAnyItemActive()&&v.contains(x,y);
        const auto& points=route.points;
        std::optional<std::size_t> hovered;
        float nearest=6.F*6.F;
        for (std::size_t i=0;i<points.size();++i) {
            const auto s=projection.marker(points[i]);
            if (!s) continue;
            if (panels&&panels->probe)
                panels->probes.push_back({"route-marker."+std::to_string(i),{s->x-main.Pos.x-6,s->y-main.Pos.y-6,12,12}});
            const float dx=s->x-mouse.x,dy=s->y-mouse.y,d=dx*dx+dy*dy;
            if (input&&mode==Mode::Draw&&d<nearest) { hovered=i; nearest=d; }
            draw.AddCircleFilled(*s,6.F,ink);
            draw.AddCircleFilled(*s,4.F,highlight);
            if (i==selected) draw.AddCircle(*s,9.F,highlight,20,2);
            const auto label=std::to_string(i+1);
            const auto size=ImGui::CalcTextSize(label.c_str());
            const ImVec2 pos{s->x-size.x*.5F,s->y-size.y-12};
            draw.AddRectFilled({pos.x-4,pos.y-1},{pos.x+size.x+4,pos.y+size.y+1},ink,3);
            draw.AddText(pos,highlight,label.c_str());
        }
        events(draw,projection,report);
        bool changed=false;
        if (input) {
            const bool clicked=ImGui::IsMouseClicked(ImGuiMouseButton_Left);
            if (hovered) {
                ImGui::SetMouseCursor(ImGuiMouseCursor_Hand);
                if (clicked) {
                    selected=*hovered;
                    mode=Mode::Move;
                    reveal=true;
                }
            } else {
                const auto hit=plane?placementOnPlane(view.shownCamera,view.shownWidth,view.shownHeight,x,y,height):
                    placementOnSupport(editor,meshes,view.shownCamera,view.shownWidth,view.shownHeight,x,y,0,
                                       physics::CharacterSweepQuery{}.walkableSlopeCosine);
                draw.AddCircle(mouse,8,hit?highlight:routeColor(Kind::Blocked),16,2);
                if (hit) {
                    const auto i=mode==Mode::Draw?points.size():mode==Mode::Insert?selected+1:selected;
                    if (i&&i<=points.size()) projection.line(draw,points[i-1],*hit,highlight,2);
                    const auto next=i+(mode==Mode::Move?1:0);
                    if (next<points.size()) projection.line(draw,*hit,points[next],highlight,2);
                    if (clicked) changed=place(route,*hit);
                } else draw.AddText({mouse.x+12,mouse.y},highlight,plane?"Aim at the Y plane":"No walkable surface");
            }
        }
        draw.PopClipRect();
        return changed;
    }
};

} // namespace novacore::editor::route
