#include "ui/InputHints.hpp"
#include "input/EditorKeymap.hpp"
#include "ui/EditorPanels.hpp"
#include "novacore/render/Renderer.hpp"
#include <array>
#include <string>
#include <string_view>
#include <utility>

namespace novacore::editor {
namespace {
using Color=std::array<float,4>;
constexpr Color white{0.91F,0.93F,0.98F,1}, muted{0.65F,0.69F,0.76F,1};
constexpr Color accent{0.43F,0.29F,0.70F,1}, panel{0.075F,0.085F,0.11F,1};
void text(render::RenderFrameInfo& f,float x,float y,float scale,Color color,std::string value) {
    for (auto& ch:value) if (ch>='a'&&ch<='z') ch=static_cast<char>(ch-'a'+'A');
    f.debugTexts.push_back({x,y,scale,color,std::move(value)});
}
}
void drawInputHints(render::RenderFrameInfo& f,const Layout& l,const EditorKeymap& keys,bool navigating,bool help) {
    using A=EditorAction;
    const float s=l.s;
    const auto hold=keys.label(A::Camera)+" / "+keys.label(A::CameraAlternate);
    if (navigating) {
        text(f,8*s,l.h-l.bottom+20*s,s,white,"CAMERA | RELEASE "+hold+" TO EDIT | "+keys.label(A::Boost)+" FAST | "+keys.label(A::Precision)+" FINE | "+keys.label(A::LevelFlight)+" LEVEL");
    } else {
        text(f,8*s,l.h-l.bottom+20*s,s,muted,"EDIT | HOLD "+hold+" TO FLY | "+keys.label(A::Focus)+" FOCUS | "+keys.label(A::Help)+" SHORTCUTS");
    }
    if (!help) return;
    // Bitmap UI batches rectangles before text; clear underlying labels so
    // they cannot bleed through the modal shortcut guide.
    f.debugRects.clear(); f.debugTexts.clear(); f.debugLines.clear();
    f.debugRects.push_back({0,0,l.w,l.h,{0.045F,0.052F,0.075F,0.96F}});
    const float width=std::min(l.w-32*s,680*s),height=424*s;
    const float x=(l.w-width)*0.5F,y=(l.h-height)*0.5F;
    f.debugRects.push_back({x,y,width,height,panel});
    f.debugRects.push_back({x,y,width,40*s,accent});
    text(f,x+16*s,y+12*s,2*s,white,"EDITOR SHORTCUTS");
    text(f,x+16*s,y+54*s,1.5F*s,white,"NAVIGATION - HOLD "+hold);
    text(f,x+16*s,y+78*s,1.5F*s,muted,"MOUSE LOOK");
    text(f,x+16*s,y+102*s,1.5F*s,white,keys.label(A::Forward)+"/"+keys.label(A::Left)+"/"+keys.label(A::Backward)+"/"+keys.label(A::Right)+" MOVE");
    text(f,x+16*s,y+126*s,1.5F*s,white,keys.label(A::Down)+"/"+keys.label(A::Up)+" DOWN/UP");
    text(f,x+16*s,y+150*s,s,white,keys.label(A::Boost)+" FAST / "+keys.label(A::Precision)+" FINE / "+keys.label(A::LevelFlight)+" LEVEL");
    text(f,x+width*0.52F,y+78*s,s,white,keys.label(A::Overview)+" MAP / "+keys.label(A::PlayerView)+" START");
    text(f,x+width*0.52F,y+102*s,s,white,keys.label(A::SaveView)+" STORE / "+keys.label(A::RecallView)+" RECALL");
    text(f,x+width*0.52F,y+126*s,s,white,keys.label(A::PreviousView)+" PREVIOUS VIEW");
    text(f,x+16*s,y+184*s,1.5F*s,white,"EDITING - RELEASE CAMERA");
    const std::array<std::pair<A,std::string_view>,6> edit{{
        {A::Focus,"FOCUS SELECTION"},{A::AddBox,"ADD BOX"},{A::Duplicate,"DUPLICATE"},
        {A::Delete,"DELETE"},{A::Undo,"UNDO"},{A::Redo,"REDO"}}};
    for (std::size_t i=0;i<edit.size();++i)
        text(f,x+16*s,y+(210+24*static_cast<float>(i))*s,1.5F*s,white,keys.label(edit[i].first)+"  "+std::string(edit[i].second));
    const std::array<std::pair<A,std::string_view>,5> file{{
        {A::Open,"OPEN"},{A::Save,"SAVE"},{A::SaveAs,"SAVE AS"},{A::Reload,"RELOAD"},{A::RedoAlternate,"REDO"}}};
    for (std::size_t i=0;i<file.size();++i)
        text(f,x+width*0.52F,y+(210+24*static_cast<float>(i))*s,1.5F*s,white,keys.label(file[i].first)+"  "+std::string(file[i].second));
    text(f,x+16*s,y+366*s,s,muted,"LMB SELECT / DRAG AXIS TIP | ESC CANCEL OR DESELECT");
    text(f,x+16*s,y+390*s,1.5F*s,white,"ESC OR "+keys.label(A::Help)+" CLOSE HELP");
}

} // namespace novacore::editor
