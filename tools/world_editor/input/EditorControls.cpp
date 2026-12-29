#include "input/EditorControls.hpp"
#include "input/EditorCommands.hpp"
#include "document/EditorSession.hpp"
#include "platform/EditorPlatform.hpp"
#include "ui/EditorPanels.hpp"
#include "viewport/EditorCamera.hpp"
#include "assets/WorldMeshResources.hpp"
#include "viewport/EditorViewport.hpp"
#include "viewport/MeshPlacement.hpp"
#include "viewport/gizmos/TransformGizmo.hpp"
#include "novacore/platform/Window.hpp"
#include <iostream>

namespace novacore::editor {
namespace {
void reportCapture(bool active,const render::RenderCamera3D& c) {
    // One explicit event per capture transition, useful for diagnostics and
    // real native interaction tests. No per-frame logging.
    std::cout<<"NOVACORE_EDITOR_CAMERA "<<(active?"BEGIN":"END")
             <<" x="<<c.position.x<<" y="<<c.position.y<<" z="<<c.position.z
             <<" yaw="<<c.yawDegrees<<" pitch="<<c.pitchDegrees<<'\n'<<std::flush;
}
}
void EditorControls::release(platform::Window& window,const render::RenderCamera3D& camera) {
    if (window.relativeMouseMode() && !window.setRelativeMouseMode(false)) return;
    if (captured_) {
        reportCapture(false,camera);
        captured_=false;
    }
}
void EditorControls::suspend(platform::Window& window,EditorSession& e,const render::RenderCamera3D& camera) {
    routing_.stop();
    release(window,camera);
    e.finishDrag(true); e.numericRow.reset(); e.pendingMesh.reset(); e.wall.cancel();
}
void EditorControls::update(platform::Window& window,EditorSession& e,render::RenderCamera3D& camera,
    const render::RenderCamera3D& shownCamera,const NativeInput& n,
    const platform::InputSnapshot& keys,const Layout& layout,
    bool available,unsigned shownWidth,unsigned shownHeight,float dt,EditorUiCapture ui,
    const WorldMeshResources* meshes) {
    groupCopyRequested_=false;
    views_.sync(e.documentGeneration);
    if (captured_&&!n.relative) { routing_.stop(); release(window,camera); }
    const bool valid=available&&!ui.keyboardBlocked&&n.focused&&n.width&&n.height&&n.pixelWidth&&n.pixelHeight&&
                     shownWidth==n.pixelWidth&&shownHeight==n.pixelHeight;
    const float mx=n.width?n.mouseX*static_cast<float>(n.pixelWidth)/static_cast<float>(n.width):0;
    const float my=n.height?n.mouseY*static_cast<float>(n.pixelHeight)/static_cast<float>(n.height):0;
    const InputContext context{valid,valid&&!ui.pointerBlocked&&layout.viewport().contains(mx,my),n.left,
        e.numericRow.has_value(),e.drag.has_value(),help_,ui.keyboardNavigation};
    const auto intent=routing_.update(bindings_,keys,context);
    e.wall.hover.reset();
    // Modal/focus/resize loss cancels an unfinished wall. Merely hovering
    // a panel or editing a dimension is not a document mutation.
    if (!available||!n.focused) e.wall.cancel();
    if (e.wall.active&&valid&&!ui.pointerBlocked&&!help_&&!captured_&&!n.relative&&
        !bindings_.cameraTriggerDown(keys)&&layout.viewport().contains(mx,my))
        e.wall.hover=e.wall.run?runGridPoint(*e.wall.run,shownCamera,shownWidth,shownHeight,mx,my):
            meshPlacementOnGrid(shownCamera,shownWidth,shownHeight,mx,my,0,e.placement.gridStep);
    if (intent.dragCancel) e.finishDrag(true);
    if (intent.cancelNumeric) e.numericRow.reset();
    if (intent.endCamera || !valid) release(window,camera);
    if (!valid) return;
    if (intent.beginCamera) {
        if (window.relativeMouseMode() || n.relative) {
            routing_.stop(); release(window,camera); return;
        }
        if (window.setRelativeMouseMode(true)) {
            captured_=true; rememberFlight_=true; reportCapture(true,camera);
        } else { routing_.stop(); e.status="CAMERA CAPTURE FAILED - RELEASE AND RETRY"; }
        return; // discard pre-capture mouse delta
    }
    if (intent.camera) {
        if (captured_) {
            const auto before=camera;
            moveCamera(camera,bindings_,keys,dt);
            if (rememberFlight_ && ((camera.position-before.position).lengthSquared()>0 ||
                camera.yawDegrees!=before.yawDegrees || camera.pitchDegrees!=before.pitchDegrees)) {
                views_.previous=before;
                rememberFlight_=false;
            }
        }
        return;
    }
    // A platform capture-release failure must not turn a relative pointer
    // into an accidental scene edit. Retry release instead.
    if (window.relativeMouseMode()||n.relative) {
        release(window,camera); return;
    }
    // The comparison overlay owns document actions. Camera movement above
    // and the usual Focus command still use the real preview bounds.
    if (meshes && meshes->replacement() &&
        (intent.action!=EditorAction::Focus || intent.click || intent.deselect)) return;
    if (intent.dragUpdate||intent.dragFinish) updateGizmo(e,shownCamera,layout,mx,my);
    if (intent.dragFinish) e.finishDrag(false);
    if (intent.numeric) numericInput(e,keys);
    if (intent.deselect) {
        if (e.pendingMesh) { e.pendingMesh.reset(); e.status="PLACEMENT CANCELLED"; }
        else if (e.wall.active) { e.wall.leave(); e.status="CONSTRUCTION CANCELLED"; }
        else e.select({});
    }
    if (intent.click && !ui.pointerBlocked) {
        using Kind=platform::InputControlKind;
        const auto mode=selectionMode(keys.isDown({Kind::KeyboardKey,keyShift}),keys.isDown({Kind::KeyboardKey,keyCtrl}));
        const bool sceneClick=ui.legacyPanels?!clickPanels(e,layout,mx,my,mode):layout.viewport().contains(mx,my);
        if (sceneClick&&e.wall.active) {
            if (e.wall.hover) (void)wallClick(e,*e.wall.hover);
            else e.status="CLICK A VISIBLE POINT ON THE CONSTRUCTION GRID";
            return;
        }
        if (sceneClick&&e.pendingMesh) {
            if (const auto point=meshPlacementPosition(e,meshes,shownCamera,shownWidth,shownHeight,mx,my))
                (void)e.addMesh(e.pendingMesh->assetId,*point,e.placement.rotation());
            else e.status=e.placement.surface?"NO VISIBLE HORIZONTAL SUPPORT SURFACE":"CLICK A VISIBLE POINT ON THE CONSTRUCTION GRID";
            return;
        }
        // A modified pick must reach the object even under an active handle.
        if (sceneClick && (mode!=SelectionMode::Replace || !hitAxis(e,shownCamera,layout,mx,my))) {
            auto hit=pick(e.doc,shownCamera,shownWidth,shownHeight,mx,my,meshes);
            e.select(hit?hit->objectId:std::string{},mode);
        }
    }
    if (intent.action==EditorAction::Help) {
        help_=!help_;
        e.status=help_?"SHORTCUTS - ESC TO CLOSE":"EDIT MODE";
    } else if (intent.action==EditorAction::SaveView) {
        views_.bookmark=camera;
        e.status="VIEW STORED / "+bindings_.label(EditorAction::RecallView)+" TO RETURN";
    } else if (intent.action==EditorAction::RecallView) {
        e.status=views_.recall(camera)?"VIEW RECALLED":"STORE A VIEW WITH "+bindings_.label(EditorAction::SaveView);
    } else if (intent.action==EditorAction::PreviousView) {
        e.status=views_.back(camera)?"SWAPPED CAMERA VIEWS":"NO PREVIOUS VIEW";
    } else if (intent.action==EditorAction::PlayerView) {
        const auto before=camera;
        if (framePlayerStart(camera,e.doc)) {
            views_.previous=before;
            e.status="PLAYER START";
        } else e.status="NO VISIBLE PLAYER START";
    } else if (intent.action==EditorAction::Overview || intent.action==EditorAction::Focus) {
        const bool all=intent.action==EditorAction::Overview;
        const auto region=layout.viewport();
        const auto before=camera;
        if (!all && e.selectionOrder().size()==1) {
            const auto* object=e.object();
            if (!object) { e.status="SELECT AN OBJECT TO FOCUS"; return; }
            focusCamera(camera,*object,shownWidth,shownHeight,meshes?meshes->localBounds(*object):nullptr,&region);
        } else {
            ViewExtent extent;
            for (const auto& object:e.doc.objects) {
                if (!all && !e.selectionRank(object.id)) continue;
                extent.include(object,meshes?meshes->localBounds(object):nullptr);
            }
            if (!extent.frame(camera,shownWidth,shownHeight,region,all)) {
                e.status=all?"NOTHING TO FRAME":"SELECT AN OBJECT TO FOCUS";
                return;
            }
        }
        views_.previous=before;
        e.status=all?"MAP OVERVIEW":"FOCUSED SELECTION";
    } else if (intent.action==EditorAction::Duplicate&&!ui.legacyPanels&&!e.projectMapSource&&
               e.selectionOrder().size()>1) {
        groupCopyRequested_=true;
    } else if (intent.action) {
        (void)executeDocumentCommand(e,*intent.action);
    }
}

} // namespace novacore::editor
