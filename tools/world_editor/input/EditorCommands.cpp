#include "input/EditorCommands.hpp"
#include "document/EditorSession.hpp"

namespace novacore::editor {

bool executeDocumentCommand(EditorSession& e,EditorAction action) {
    // Tool switches leave no hidden construction anchor or armed asset.
    switch (action) {
    case EditorAction::SelectTool: e.wall.leave(); e.pendingMesh.reset(); e.gizmo.mode=GizmoMode::Select; break;
    case EditorAction::TranslateTool: e.wall.leave(); e.pendingMesh.reset(); e.gizmo.mode=GizmoMode::Translate; break;
    case EditorAction::RotateTool: e.wall.leave(); e.pendingMesh.reset(); e.gizmo.mode=GizmoMode::Rotate; break;
    case EditorAction::ScaleTool: e.wall.leave(); e.pendingMesh.reset(); e.gizmo.mode=GizmoMode::Scale; break;
    case EditorAction::AddBox: e.addBox(); break;
    case EditorAction::Duplicate: e.duplicateObject(); break;
    case EditorAction::Delete: e.deleteObject(); break;
    case EditorAction::Undo: e.wall.cancel(); e.undo(); break;
    case EditorAction::Redo:
    case EditorAction::RedoAlternate: e.wall.cancel(); e.redo(); break;
    case EditorAction::Save:
        if (e.output.empty()) e.request=FileRequest::SaveAs;
        else (void)e.save();
        break;
    case EditorAction::SaveAs: e.request=FileRequest::SaveAs; break;
    case EditorAction::Open: e.request=FileRequest::Open; break;
    case EditorAction::Reload: e.reload(); break;
    default: return false;
    }
    return true;
}

} // namespace novacore::editor
