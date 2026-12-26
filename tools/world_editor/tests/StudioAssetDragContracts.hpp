#pragma once

#include "assets/WorldMeshResources.hpp"
#include "ui/studio/StudioAssetBrowserDrag.hpp"

namespace novacore::editor {

// Use the UI suite's cooked triangle and the exact controller used by the
// application. No window, presentation backend or live document required.
inline bool studioAssetDragContract(const AssetBrowser& browser,render::Renderer& renderer) {
    EditorSession editor;
    editor.doc={world::kWorldMeshSchemaVersion,"drop",{
        {"a","One",{2,0,1},world::WorldMeshInstance{"spare"}},
        {"b","Two",{4,0,2},world::WorldMeshInstance{"spare"}}
    }};
    editor.select("b");
    editor.select("a",SelectionMode::Extend);
    const auto selected=editor.selectionOrder();
    WorldMeshResources meshes(renderer);
    StudioAssetDrag drag;
    NativeInput input;
    input.focused=true;
    input.width=640; input.height=400;
    input.pixelWidth=1280; input.pixelHeight=800;
    input.mouseX=320; input.mouseY=200;
    render::RenderCamera3D camera;
    camera.position={0,4,-4}; camera.pitchDegrees=-45;
    StudioFrame frame;
    const auto update=[&](bool matched=true,bool escape=false) {
        return drag.update(editor,meshes,frame,input,camera,matched,escape);
    };
    const auto begin=[&]() {
        input.left=true;
        if (!meshes.arm(browser,editor,"spare")) return false;
        frame={};
        frame.dragAsset="spare";
        frame.workspace=Workspace::Content;
        frame.viewportPixels={240,120,700,460};
        frame.dropBlocked=false;
        if (update() || !drag.previewAllowed()) return false;
        frame.dragAsset.reset();
        frame.workspace=Workspace::World;
        frame.workspaceChanged=true;
        if (update()) return false; // still showing the catalog's viewport
        frame.workspaceChanged=false;
        return true;
    };
    const auto unchanged=[&]() {
        return !drag.active() && !editor.pendingMesh && !editor.dirty && editor.history.empty() &&
            editor.doc.objects.size()==2 && editor.selectionOrder()==selected;
    };
    enum Failure { TooEarly, Escape, Focus, Dock, Resize, Outside, NoRelease, Dialog, Workspace, NewDocument };
    for (auto reason:{TooEarly,Escape,Focus,Dock,Resize,Outside,NoRelease,Dialog,Workspace,NewDocument}) {
        if (!begin() || update(false)) return false;
        const auto point=update();
        render::RenderFrameInfo ghost;
        if (!point || !meshes.appendPlacementPreview(editor,*point,ghost) ||
            ghost.worldMeshes.size()!=1 || editor.dirty || editor.selectionOrder()!=selected) return false;
        drag.submitted(reason!=TooEarly);
        if (reason==Focus) input.focused=false;
        if (reason==Dialog) frame.cancelAssetDrag=true;
        if (reason==Workspace) frame.workspace=Workspace::Diagnostics;
        if (reason==NewDocument) ++editor.documentGeneration;
        if (reason==Escape || reason==Focus || reason==Dialog || reason==Workspace || reason==NewDocument) {
            if (update(true,reason==Escape) || !drag.active() || drag.previewAllowed() || editor.pendingMesh) return false;
            input.focused=true;
            frame.cancelAssetDrag=false;
            frame.workspace=Workspace::World;
        }
        frame.dropBlocked=reason==Dock;
        if (reason!=NoRelease) frame.assetReleasePixels=math::Vec2{reason==Outside?20.F:640.F,400};
        input.left=false;
        if (update(reason!=Resize) || !unchanged()) return false;
    }
    if (!begin() || !update()) return false;
    drag.submitted(true);
    input.left=false;
    input.mouseX=10; // a later motion must not move the release point
    frame.assetReleasePixels=math::Vec2{640,400};
    if (update() || drag.active() || editor.pendingMesh || editor.cursor!=1 || editor.history.size()!=1 ||
        editor.doc.objects.size()!=3 || !editor.object() || editor.object()->position.x!=0 ||
        editor.object()->position.z!=0 || std::get<world::WorldMeshInstance>(editor.object()->data).assetId!="spare")
        return false;
    editor.undo();
    if (editor.dirty || editor.doc.objects.size()!=2 || editor.selectionOrder()!=selected) return false;
    editor.redo();
    return editor.cursor==1 && editor.doc.objects.size()==3;
}

} // namespace novacore::editor
