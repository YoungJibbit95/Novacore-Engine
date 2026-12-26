#pragma once

#include "document/EditorSession.hpp"
#include "platform/EditorPlatform.hpp"
#include "ui/studio/StudioUi.hpp"
#include "viewport/MeshPlacement.hpp"

namespace novacore::editor {

// Keep pointer ownership through the Content -> World switch, including the
// release after an abort. A placement must have had a submitted World ghost.
class StudioAssetDrag final {
public:
    [[nodiscard]] bool active() const { return gesture_.active(); }
    [[nodiscard]] bool previewAllowed() const { return gesture_.previewAllowed(); }
    void submitted(bool ghost) { shown_=previewAllowed() && ghost; }

    void cancel(EditorSession& editor,bool held) {
        if (previewAllowed()) {
            editor.pendingMesh.reset();
            editor.status="ASSET DRAG CANCELLED";
        }
        (void)gesture_.advance(held,false,true);
        shown_=false;
    }

    [[nodiscard]] std::optional<math::Vec3> update(EditorSession& editor,
        const WorldMeshResources& meshes,const StudioFrame& frame,const NativeInput& native,
        const render::RenderCamera3D& camera,bool matchingRegion,bool escape) {
        const bool start=frame.dragAsset && !active();
        if (start) {
            generation_=editor.documentGeneration;
            shown_=false;
            gesture_.begin(!frame.cancelAssetDrag && editor.pendingMesh && editor.pendingMesh->assetId==*frame.dragAsset);
        }
        if (!active()) return {};
        const bool world=frame.workspace==Workspace::World;
        if (!native.focused || native.relative || escape || frame.cancelAssetDrag || frame.help ||
            generation_!=editor.documentGeneration || (!world && !(start && frame.workspace==Workspace::Content))) {
            cancel(editor,native.left);
            return {};
        }
        std::optional<math::Vec3> point;
        if (previewAllowed() && editor.pendingMesh && world && !frame.workspaceChanged &&
            matchingRegion && !frame.dropBlocked && native.width && native.height &&
            (native.left || (shown_ && frame.assetReleasePixels))) {
            const auto cursor=native.left?math::Vec2{
                native.mouseX*static_cast<float>(native.pixelWidth)/native.width,
                native.mouseY*static_cast<float>(native.pixelHeight)/native.height}:*frame.assetReleasePixels;
            if (frame.viewportPixels.contains(cursor.x,cursor.y))
                point=meshPlacementPosition(editor,&meshes,camera,native.pixelWidth,native.pixelHeight,cursor.x,cursor.y);
        }
        const bool armed=previewAllowed();
        const auto result=gesture_.advance(native.left,point.has_value(),false);
        if (result==MeshPlacementGesture::Result::Hold) return point;
        if (armed && editor.pendingMesh) {
            if (result==MeshPlacementGesture::Result::Place && point)
                (void)editor.addMesh(editor.pendingMesh->assetId,*point,editor.placement.rotation());
            else editor.status="ASSET DROP CANCELLED - NO VALID PLACEMENT TARGET";
            editor.pendingMesh.reset();
        }
        return {};
    }
private:
    MeshPlacementGesture gesture_;
    std::uint64_t generation_{};
    bool shown_=false;
};

} // namespace novacore::editor
