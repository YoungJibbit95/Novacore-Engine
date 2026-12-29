#include "app/EditorApplication.hpp"
#include "document/EditorSession.hpp"
#include "input/EditorCommands.hpp"
#include "input/InputRouting.hpp"
#include "viewport/EditorCamera.hpp"
#include "ui/EditorPanels.hpp"
#include <array>
#include <cmath>
#include <iostream>
#include <stdexcept>

namespace novacore::editor {
namespace {
using A=EditorAction;
using K=platform::InputControlKind;
using Keys=platform::InputSnapshot;
constexpr auto device=platform::InputDeviceKind::KeyboardMouse;
int checks=0;
void require(bool ok,const char* message) {
    ++checks;
    if (!ok) throw std::runtime_error(message);
}
void key(Keys& k,unsigned code,bool down=true) {
    k.setButton({K::KeyboardKey,static_cast<std::uint16_t>(code)},down,device);
}
void right(Keys& k,bool down) { k.setButton({K::MouseButton,3},down,device); }
bool noEdit(const InputIntent& i) {
    return !i.click&&!i.action&&!i.numeric&&!i.deselect&&!i.dragUpdate&&!i.dragFinish;
}
void release(Keys& keys,InputRouting& router,const EditorKeymap& map,InputContext c) {
    keys.clear(); (void)router.update(map,keys,c);
}
void studioViewContracts() {
    std::array values{"-8.5","2","-4","-135","-6","78"};
    const auto camera=parseStudioView(values);
    require(camera&&camera->enabled&&camera->position.x==-8.5F&&camera->position.y==2&&
        camera->position.z==-4&&camera->yawDegrees==-135&&camera->pitchDegrees==-6&&
        camera->verticalFovDegrees==78,"World view position, angles and vertical FOV");
    require(!parseStudioView(std::span(values).first(5)),"incomplete World view");
    for (const auto* invalid:{"nan","inf","2m","1e60","-10001",""}) {
        values[0]=invalid;
        require(!parseStudioView(values),"invalid World coordinate");
    }
    values[0]="0";
    values[4]="90";
    require(!parseStudioView(values),"pitch outside editor navigation limits");
    values[4]="0";
    for (const auto* invalid:{"0","180","-45"}) {
        values[5]=invalid;
        require(!parseStudioView(values),"invalid vertical FOV");
    }
}
void keymapContracts() {
    EditorKeymap map;
    require(map.label(A::Camera)=="Space"&&map.label(A::CameraAlternate)=="RMB","default navigation");
    require(map.label(A::SaveAs)=="Ctrl+Shift+S","default save as");
    Keys keys;
    key(keys,'S');
    require(!map.command(keys),"S cannot invoke an editing command");
    keys.clear(); key(keys,'W');
    require(map.command(keys)==A::TranslateTool,"W selects translate in edit context");
    keys.clear(); key(keys,'S');
    key(keys,keyCtrl);
    require(map.command(keys)==A::Save,"Ctrl S save");
    key(keys,keyShift);
    require(map.command(keys)==A::SaveAs,"exact modifiers select Save As");
    key(keys,keyAlt);
    require(!map.command(keys),"extra modifier does not trigger save");
    keys.clear(); key(keys,keyCtrl); key(keys,'Z');
    require(map.command(keys)==A::Undo,"Ctrl Z undo");
    key(keys,keyShift);
    require(map.command(keys)==A::RedoAlternate,"Ctrl Shift Z redo");
    keys.beginFrame();
    require(!map.command(keys),"held chord cannot repeat");
    key(keys,'Z',false); key(keys,'Z');
    require(map.command(keys)==A::RedoAlternate,"release and re-press");
    require(!map.parse("# overrides\ncamera=V\nfocus=G\nundo=Alt+Z\n"),"transactional custom map");
    require(map.label(A::Camera)=="V"&&map.label(A::Focus)=="G"&&map.label(A::Undo)=="Alt+Z","custom labels");
    require(map.parse("camera=W\n").has_value(),"reject activation/movement conflict");
    require(map.label(A::Camera)=="V","failed parse preserves previous map");
    require(map.parse("save=Ctrl+D\n").has_value(),"reject duplicate edit chord");
    require(map.parse("camera=Ctrl+V\n").has_value(),"reject modified hold key");
    require(map.parse("help=Esc\n").has_value(),"Escape remains reserved");
    require(map.parse("forward=W\nforward=E\n").has_value(),"reject duplicate action");
    require(map.parse("unknown=F1\n").has_value(),"reject unknown action");
    require(map.parse(std::string(16385,' ')).has_value(),"bounded input");
    require(map.parse("duplicate=RMB\n").has_value(),"mouse activation not an editing command");
    keys.clear(); key(keys,'V'); key(keys,keyShift);
    require(map.cameraHeld(keys)&&map.held(A::Boost,keys),"custom hold with speed modifier");
    key(keys,keyCtrl);
    require(map.cameraTriggerDown(keys)&&!map.cameraHeld(keys),"modifier cancels hold but retains raw trigger");
}
void routingContracts() {
    EditorKeymap map; InputRouting router; Keys keys;
    InputContext c{true,true,false,false,false,false};
    (void)router.update(map,keys,c);
    key(keys,32); auto i=router.update(map,keys,c);
    require(i.beginCamera&&noEdit(i),"Space begins camera in viewport");
    keys.beginFrame(); key(keys,'W'); key(keys,keyCtrl); key(keys,'D');
    i=router.update(map,keys,c);
    require(i.endCamera&&noEdit(i),"modifier ends capture without duplicate");
    key(keys,keyCtrl,false); keys.beginFrame();
    require(!router.update(map,keys,c).beginCamera,"modifier release cannot recapture held Space");
    release(keys,router,map,c);
    key(keys,32); require(router.update(map,keys,c).beginCamera,"fresh Space re-arms");
    keys.beginFrame(); key(keys,'W'); c.leftDown=true;
    i=router.update(map,keys,c);
    require(i.camera&&noEdit(i),"W movement and click during navigation cannot edit");
    key(keys,32,false);
    i=router.update(map,keys,c);
    require(i.endCamera&&noEdit(i),"release frame cannot select");
    require(!router.update(map,keys,c).click,"held mouse cannot select after camera");
    c.leftDown=false; (void)router.update(map,keys,c);
    c.leftDown=true;
    require(router.update(map,keys,c).click,"fresh editing click after release");
    c.leftDown=false; release(keys,router,map,c);
    c.pointerInViewport=false; key(keys,32);
    require(!router.update(map,keys,c).beginCamera,"no capture over panels");
    c.pointerInViewport=true;
    require(!router.update(map,keys,c).beginCamera,"moving into viewport while held cannot capture");
    release(keys,router,map,c);
    c.numeric=true; key(keys,32);
    i=router.update(map,keys,c);
    require(i.numeric&&!i.beginCamera&&!i.action,"numeric edit owns keyboard");
    c.numeric=false;
    require(!router.update(map,keys,c).beginCamera,"ending numeric edit cannot capture held key");
    release(keys,router,map,c);
    c.dragging=true; c.leftDown=true; key(keys,32);
    i=router.update(map,keys,c);
    require(i.dragUpdate&&!i.beginCamera,"drag owns pointer");
    key(keys,keyEscape); i=router.update(map,keys,c);
    require(i.dragCancel&&!i.beginCamera,"Escape cancels drag");
    c.dragging=false; c.leftDown=false; release(keys,router,map,c);
    right(keys,true); require(router.update(map,keys,c).beginCamera,"RMB alternative");
    c.available=false;
    i=router.update(map,keys,c);
    require(i.endCamera&&noEdit(i),"focus/dialog/resize loss ends capture");
    c.available=true;
    require(!router.update(map,keys,c).beginCamera,"held key ignored on focus regain");
    require(!router.update(map,keys,c).beginCamera,"no delayed recapture");
    release(keys,router,map,c); right(keys,true);
    require(router.update(map,keys,c).beginCamera,"fresh capture after focus restored");
    key(keys,keyEscape); require(router.update(map,keys,c).endCamera,"Escape releases camera");
    require(!router.update(map,keys,c).beginCamera,"Escape cannot recapture held RMB");
    release(keys,router,map,c); c.help=true; key(keys,keyCtrl); key(keys,'D');
    require(noEdit(router.update(map,keys,c)),"shortcut overlay suppresses edit commands");
    keys.clear(); key(keys,keyEscape);
    require(router.update(map,keys,c).action==A::Help,"Escape closes shortcut overlay");
    c.help=false; release(keys,router,map,c); key(keys,keyCtrl); key(keys,'D');
    require(router.update(map,keys,c).action==A::Duplicate,"shortcut routed in edit context");
    keys.beginFrame(); require(!router.update(map,keys,c).action,"no repeat in edit context");
    c.available=false; c.numeric=true; c.dragging=true;
    i=router.update(map,keys,c);
    require(i.cancelNumeric&&i.dragCancel,"modal/focus loss cancels transient edits");

    c={true,true,false,false,false,false,true};
    release(keys,router,map,c);
    key(keys,keyCtrl); key(keys,'S');
    require(router.update(map,keys,c).action==A::Save,"visible panel focus permits document save");
    release(keys,router,map,c); key(keys,keyCtrl); key(keys,keyShift); key(keys,'S');
    require(router.update(map,keys,c).action==A::SaveAs,"visible panel focus permits Save As");
    release(keys,router,map,c); key(keys,keyCtrl); key(keys,'Z');
    require(router.update(map,keys,c).action==A::Undo,"visible panel focus permits document history");
    release(keys,router,map,c); key(keys,keyCtrl); key(keys,'D');
    require(noEdit(router.update(map,keys,c)),"focused panel reserves scene duplication");
    release(keys,router,map,c); key(keys,32);
    require(!router.update(map,keys,c).beginCamera,"focused panel reserves Space navigation");
    release(keys,router,map,c); c.available=false; key(keys,keyCtrl); key(keys,'S');
    require(noEdit(router.update(map,keys,c)),"active field or popup retains document shortcuts");
}
void navigationContracts() {
    EditorKeymap map;
    require(map.label(A::Overview)=="Shift+F" && map.label(A::SaveView)=="Ctrl+1","navigation defaults");
    require(!map.parse("precision=Z\nlevel_flight=L\noverview=Alt+M\nsave_view=Ctrl+2\nrecall_view=2\n"),
            "custom camera profile");
    require(map.parse("precision=W\n").has_value() && map.parse("previous_view=Ctrl+S\n").has_value() &&
            map.label(A::Overview)=="Alt+M","camera conflict rollback");
    InputRouting router;
    InputContext ctx{true,true,false,false,false,false};
    Keys keys;
    release(keys,router,map,ctx);
    key(keys,keyAlt); key(keys,'M');
    require(router.update(map,keys,ctx).action==A::Overview,"custom overview command");
    keys.beginFrame();
    require(noEdit(router.update(map,keys,ctx)),"held overview cannot repeat");
    for (int blocked=0;blocked<3;++blocked) {
        ctx={true,blocked!=0,false,false,false,false,blocked==1};
        if (blocked==2) ctx.available=false;
        release(keys,router,map,ctx);
        key(keys,'2');
        require(noEdit(router.update(map,keys,ctx)),"panels and dialogs suppress recall");
    }
    keys.clear();
    auto c=initialCamera();
    c.position={}; c.pitchDegrees=-89; c.yawDegrees=0;
    key(keys,'Z'); key(keys,'L'); key(keys,keyShift); key(keys,'W');
    keys.setAxis({K::MouseAxis,0},100,device);
    moveCamera(c,map,keys,0.05F);
    require(std::abs(c.position.y)<0.0001F && std::abs(math::length(c.position)-0.045F)<0.0001F &&
            std::abs(c.yawDegrees+3.5F)<0.001F,"precision overrides boost and level flight holds altitude");
    CameraMemory memory;
    memory.sync(4);
    require(!memory.recall(c) && !memory.back(c),"empty view memory");
    memory.bookmark=c;
    const auto at=c.position;
    ViewExtent group;
    const Rect dock{116,64,331,455};
    require(!group.frame(c,1280,720,dock,true),"empty overview");
    group.include({"west","West",{-120,2,-80},world::WorldBox{{30,2,34},true}});
    group.include({"east","East",{140,10,90},world::WorldBox{{10,10,24},true}});
    require(!group.frame(c,0,720,dock,true) && group.frame(c,1280,720,dock,true),"valid framing region");
    const auto axes=render::cameraFrame(c);
    const auto projection=render::cameraProjection(c,1280,720);
    for (unsigned i=0;i<8;++i) {
        const auto v=math::Vec3{i&1?150.F:-150.F,i&2?20.F:0.F,i&4?114.F:-114.F}-c.position;
        auto dot=[&](math::Vec3 a){return v.x*a.x+v.y*a.y+v.z*a.z;};
        const float z=dot(axes.forward);
        require(z>c.nearPlane && z<c.farPlane &&
            dock.contains(640*(1+dot(axes.right)/(z*projection.horizontalRayScale)),
                          360*(1-dot(axes.up)/(z*projection.verticalRayScale))),"map fits an asymmetric dock");
    }
    const auto overview=c.position;
    require(memory.recall(c) && (c.position-at).lengthSquared()==0 &&
            memory.back(c) && (c.position-overview).lengthSquared()==0,"recall and return");
    memory.sync(5);
    require(!memory.back(c) && !memory.recall(c),"document change clears both views");
}
void cameraAndCommands() {
    EditorKeymap map; Keys keys;
    auto c=initialCamera(); c.position={}; c.yawDegrees=0; c.pitchDegrees=0;
    key(keys,'W'); moveCamera(c,map,keys,0.05F);
    require(std::abs(c.position.z-0.3F)<0.0001F,"forward movement");
    c.position={}; key(keys,'D'); moveCamera(c,map,keys,0.05F);
    require(std::abs(math::length(c.position)-0.3F)<0.0001F,"normalized diagonal movement");
    c.position={}; key(keys,keyShift); moveCamera(c,map,keys,0.05F);
    require(std::abs(math::length(c.position)-0.9F)<0.0001F,"speed boost");
    keys.clear(); c.position={}; key(keys,'E'); moveCamera(c,map,keys,0.05F);
    require(std::abs(c.position.y-0.3F)<0.0001F,"world vertical movement");
    keys.clear(); keys.setAxis({K::MouseAxis,0},100,device);
    keys.setAxis({K::MouseAxis,1},10000,device); moveCamera(c,map,keys,0);
    require(std::abs(c.yawDegrees+13)<0.001F&&c.pitchDegrees==-89,"mouse look and pitch clamp");
    EditorSession e; e.select("wall-a");
    const auto original=e.doc.objects.size();
    require(executeDocumentCommand(e,A::Duplicate)&&e.doc.objects.size()==original+1,"shared duplicate command");
    const auto id=e.selected;
    require(executeDocumentCommand(e,A::Delete)&&e.doc.objects.size()==original,"shared delete command");
    require(executeDocumentCommand(e,A::Undo)&&e.selected==id,"shared undo");
    require(executeDocumentCommand(e,A::RedoAlternate)&&e.doc.objects.size()==original,"shared alternate redo");
    e.select("wall-a"); const auto* object=e.object();
    const auto revision=e.revision;
    focusCamera(c,*object,1280,800);
    const auto direction=object->position-c.position;
    const auto forward=render::cameraFrame(c).forward;
    const auto unit=direction*(1.0F/math::length(direction));
    require(math::length(unit-forward)<0.0001F&&c.farPlane>math::length(direction),"focus selected object");
    require(e.revision==revision,"camera focus never edits world");
    // Rotate an off-centre, non-uniformly scaled mesh in a narrow portrait dock.
    WorldObject house=*object;
    world::WorldMeshInstance instance;
    instance.scale={2,3,1};
    instance.rotationDegrees={0,90,0};
    house.data=instance;
    const assets::StaticMeshBounds bounds{{1,4,0},{2,4,3}};
    focusCamera(c,house,300,800,&bounds);
    const auto center=house.position+math::Vec3{0,12,-2};
    const auto offset=center-c.position;
    const float distance=math::length(offset);
    const auto projection=render::cameraProjection(c,300,800);
    require(math::length(offset*(1.0F/distance)-forward)<0.0001F &&
            distance*projection.horizontalRayScale>math::length(math::Vec3{4,12,3}) &&
            c.farPlane>distance+13,"focus fits transformed mesh into the actual dock");
    const Rect dock{100,70,300,370};
    focusCamera(c,house,1280,800,&bounds,&dock);
    const auto full=render::cameraProjection(c,1280,800);
    const auto axes=render::cameraFrame(c);
    for (unsigned i=0;i<8;++i) {
        const auto corner=center+math::Vec3{(i&1)?3.F:-3.F,(i&2)?12.F:-12.F,(i&4)?4.F:-4.F};
        const auto relative=corner-c.position;
        const auto along=[&](math::Vec3 axis) { return relative.x*axis.x+relative.y*axis.y+relative.z*axis.z; };
        const float depth=along(axes.forward);
        const float x=640*(1+along(axes.right)/(depth*full.horizontalRayScale));
        const float y=400*(1-along(axes.up)/(depth*full.verticalRayScale));
        require(depth>c.nearPlane && depth<c.farPlane && dock.contains(x,y),"mesh corner visible in offset dock");
    }
    require(executeDocumentCommand(e,A::Save)&&e.request==FileRequest::SaveAs,"shortcut uses protected save path");
}
}
int inputTest() {
    try {
        keymapContracts(); routingContracts(); navigationContracts(); cameraAndCommands(); studioViewContracts();
        std::cout<<"World editor keymap, routing and camera: "<<checks<<" checks passed\n";
        return 0;
    } catch (const std::exception& error) {
        std::cerr<<"Input contract failed: "<<error.what()<<'\n'; return 1;
    }
}
} // namespace novacore::editor
