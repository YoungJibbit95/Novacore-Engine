#include "ui/EditorPanels.hpp"
#include "document/EditorSession.hpp"
#include "input/EditorCommands.hpp"
#include "novacore/platform/InputAction.hpp"
#include "novacore/render/Renderer.hpp"
#include <array>
#include <charconv>
#include <cstdint>
#include <limits>
#include <string>
#include <string_view>

namespace novacore::editor {
using namespace world;
using math::Vec3;

namespace {
using Color = std::array<float, 4>;
constexpr Color panel{0.075F, 0.085F, 0.11F, 1};
constexpr Color buttonColor{0.16F, 0.18F, 0.23F, 1};
constexpr Color accent{0.43F, 0.29F, 0.70F, 1};
constexpr Color textColor{0.91F, 0.93F, 0.98F, 1};
constexpr Color muted{0.65F, 0.69F, 0.76F, 1};
void rect(render::RenderFrameInfo& f, Rect r, Color c) {
    if (r.w>0 && r.h>0) f.debugRects.push_back({r.x,r.y,r.w,r.h,c});
}
std::string display(std::string_view input, std::size_t max) {
    std::string s;
    for (unsigned char c : input) {
        if (s.size() >= max) break;
        if (c >= 'a' && c <= 'z') c = static_cast<unsigned char>(c-'a'+'A');
        s.push_back(c>=32 && c<127 ? static_cast<char>(c) : '?');
    }
    return s;
}
void text(render::RenderFrameInfo& f, float x, float y, float scale, std::string_view s,
          Color color=textColor, std::size_t limit=100) {
    f.debugTexts.push_back({x,y,scale,color,display(s,limit)});
}
void button(render::RenderFrameInfo& f, Rect r, float s, std::string_view label, Color c=buttonColor) {
    rect(f,r,c);
    text(f,r.x+6*s,r.y+6*s,1.5F*s,label,textColor,
        static_cast<std::size_t>(std::max(0.0F,std::floor((r.w-10*s)/(9*s)))));
}
std::string value(float v) {
    std::array<char,32> b{};
    const auto r = std::to_chars(b.data(),b.data()+b.size(),v,std::chars_format::general,std::numeric_limits<float>::max_digits10);
    return r.ec==std::errc{} ? std::string(b.data(),r.ptr) : "?";
}

} // namespace

void beginNumeric(EditorSession& e,unsigned row) {
    if (auto* current=e.object()) if (auto* v=EditorSession::component(*current,row)) {
        e.numericRow=row; e.numericText=value(*v); e.replaceNumeric=true; e.status="TYPE VALUE / ENTER APPLY / ESC CANCEL";
    }
}

void numericInput(EditorSession& e,const platform::InputSnapshot& input) {
    if (!e.numericRow) return;
    auto pressed=[&](std::uint16_t key){return input.wasPressed({platform::InputControlKind::KeyboardKey,key});};
    if (pressed(27)) { e.numericRow.reset(); e.status="VALUE EDIT CANCELLED"; return; }
    if (pressed(13)) {
        float parsed=0;
        const auto result=std::from_chars(e.numericText.data(),e.numericText.data()+e.numericText.size(),parsed);
        if (result.ec!=std::errc{} || result.ptr!=e.numericText.data()+e.numericText.size() || !std::isfinite(parsed)) {
            e.status="INVALID NUMBER"; return;
        }
        const auto row=*e.numericRow;
        e.numericRow.reset(); e.setValue(row,parsed); return;
    }
    if (pressed(8)) {
        if (e.replaceNumeric) e.numericText.clear();
        else if (!e.numericText.empty()) e.numericText.pop_back();
        e.replaceNumeric=false;
    }
    for (char c:std::string_view("0123456789.-E")) if (pressed(static_cast<std::uint16_t>(c))) {
        if (e.replaceNumeric) e.numericText.clear();
        e.replaceNumeric=false;
        if (e.numericText.size()<24) e.numericText.push_back(c);
    }
}

bool clickPanels(EditorSession& e,const Layout& l,float x,float y,SelectionMode mode) {
    e.numericRow.reset();
    if (l.add().contains(x,y)) { (void)executeDocumentCommand(e,EditorAction::AddBox); return true; }
    if (l.duplicate().contains(x,y)) { (void)executeDocumentCommand(e,EditorAction::Duplicate); return true; }
    if (l.erase().contains(x,y)) { (void)executeDocumentCommand(e,EditorAction::Delete); return true; }
    if (l.undo().contains(x,y)) { (void)executeDocumentCommand(e,EditorAction::Undo); return true; }
    if (l.redo().contains(x,y)) { (void)executeDocumentCommand(e,EditorAction::Redo); return true; }
    if (l.open().contains(x,y)) { (void)executeDocumentCommand(e,EditorAction::Open); return true; }
    if (l.saveAs().contains(x,y)) { (void)executeDocumentCommand(e,EditorAction::SaveAs); return true; }
    if (l.play().contains(x,y)) { e.request=FileRequest::Play; return true; }
    if (l.save().contains(x,y)) { (void)executeDocumentCommand(e,EditorAction::Save); return true; }
    if (l.reload().contains(x,y)) { (void)executeDocumentCommand(e,EditorAction::Reload); return true; }
    if (l.prev().contains(x,y)) { e.firstRow = e.firstRow > l.capacity() ? e.firstRow-l.capacity() : 0; return true; }
    if (l.next().contains(x,y)) {
        if (l.capacity() && e.firstRow+l.capacity()<e.doc.objects.size()) e.firstRow+=l.capacity();
        return true;
    }
    for (std::size_t i=0; i<l.capacity() && e.firstRow+i<e.doc.objects.size(); ++i) {
        if (l.row(i).contains(x,y)) { e.select(e.doc.objects[e.firstRow+i].id,mode); return true; }
    }
    for (unsigned i=0;i<6;++i) {
        if (l.minus(i).contains(x,y)) { e.change(i,-snap); return true; }
        if (l.plus(i).contains(x,y)) { e.change(i,snap); return true; }
        if (l.numeric(i).contains(x,y)) { beginNumeric(e,i); return true; }
    }
    if (l.collision().contains(x,y)) { e.toggleCollision(); return true; }
    return !l.viewport().contains(x,y);
}

void drawPanels(render::RenderFrameInfo& f,const EditorSession& e,const Layout& l) {
    const float s=l.s;
    rect(f,{0,0,l.w,l.top},panel);
    rect(f,{0,l.top,l.left,l.h-l.top-l.bottom},panel);
    rect(f,{l.w-l.right,l.top,l.right,l.h-l.top-l.bottom},panel);
    rect(f,{0,l.h-l.bottom,l.w,l.bottom},panel);
    text(f,10*s,10*s,2*s,"NOVACORE / WORLD EDITOR",textColor);
    text(f,340*s,12*s,1.5F*s,e.doc.id+(e.dirty?" *":""),muted,32);
    button(f,l.add(),s,"ADD BOX",accent);
    button(f,l.save(),s,"SAVE");
    button(f,l.reload(),s,"RELOAD");
    button(f,l.duplicate(),s,"DUP");
    button(f,l.erase(),s,"DEL");
    button(f,l.undo(),s,"UNDO",e.cursor?buttonColor:panel);
    button(f,l.redo(),s,"REDO",e.cursor<e.history.size()?buttonColor:panel);
    button(f,l.open(),s,"OPEN");
    button(f,l.saveAs(),s,"SAVE AS");
    button(f,l.play(),s,"PLAY MAP",!e.game.empty()&&!e.dirty&&!e.source.empty()?accent:panel);
    text(f,l.w-245*s,12*s,1.0F*s,"GRID 1 M / SNAP 0.25 M",muted);
    text(f,10*s,82*s,1.5F*s,"SCENE / "+std::to_string(e.selectionOrder().size())+" SELECTED");
    for (std::size_t i=0;i<l.capacity() && e.firstRow+i<e.doc.objects.size();++i) {
        const auto& o=e.doc.objects[e.firstRow+i];
        const auto rr=l.row(i);
        const auto rank=e.selectionRank(o.id);
        rect(f,rr,o.id==e.selected?accent:rank?Color{0.25F,0.22F,0.43F,1}:buttonColor);
        const char prefix=std::holds_alternative<WorldBox>(o.data)?'B':
            (std::holds_alternative<WorldMarker>(o.data)?'M':'A');
        const auto number=rank?std::to_string(rank)+" ":std::string{};
        text(f,rr.x+5*s,rr.y+5*s,1.5F*s,number+prefix+" "+o.name,textColor,
            static_cast<std::size_t>(std::max(0.0F,std::floor((rr.w-10*s)/(9*s)))));
    }
    button(f,l.prev(),s,"PREV"); button(f,l.next(),s,"NEXT");
    const float ix=l.inspectorX();
    text(f,ix,82*s,1.5F*s,"INSPECTOR");
    if (const auto* o=findWorldObject(e.doc,e.selected)) {
        text(f,ix,108*s,1.5F*s,o->name,textColor,23);
        text(f,ix,130*s,1.0F*s,o->id,muted,32);
        text(f,ix,152*s,1.5F*s,e.selectionOrder().size()>1?"GROUP XYZ / ACTIVE SIZE":"POSITION / HALF SIZE");
        std::array<float,6> v{o->position.x,o->position.y,o->position.z,0,0,0};
        const auto* box=std::get_if<WorldBox>(&o->data);
        if (box) { v[3]=box->halfExtents.x; v[4]=box->halfExtents.y; v[5]=box->halfExtents.z; }
        constexpr std::array<std::string_view,6> names{"X","Y","Z","HX","HY","HZ"};
        for (unsigned i=0;i<(box?6U:3U);++i) {
            const bool editing=e.numericRow && *e.numericRow==i;
            button(f,l.numeric(i),s,std::string(names[i])+" "+(editing?e.numericText:value(v[i])),
                editing?accent:buttonColor);
            button(f,l.minus(i),s,"-"); button(f,l.plus(i),s,"+");
        }
        if (box) button(f,l.collision(),s,box->blocksMovement?"COLLISION ON":"COLLISION OFF");
        else if (const auto* a=std::get_if<WorldAssetReference>(&o->data)) {
            text(f,ix,300*s,1.0F*s,a->assetId,muted,32);
            text(f,ix,322*s,1.0F*s,"ASSET NOT RESOLVED",muted);
        } else text(f,ix,300*s,1.0F*s,"GENERIC MARKER",muted);
    } else text(f,ix,112*s,1.5F*s,"SELECT AN OBJECT",muted);
    text(f,8*s,l.h-l.bottom+5*s,1.0F*s,e.status,textColor,
        static_cast<std::size_t>(std::max(0.0F,std::floor((l.w-16*s)/(6*s)))));
}

} // namespace novacore::editor
