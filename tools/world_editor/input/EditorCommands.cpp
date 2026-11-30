#include "input/EditorCommands.hpp"
#include "document/EditorSession.hpp"

namespace novacore::editor {

bool executeDocumentCommand(EditorSession& e,EditorAction action) {
    switch (action) {
    case EditorAction::SelectTool: e.gizmo.mode=GizmoMode::Select; break;
    case EditorAction::TranslateTool: e.gizmo.mode=GizmoMode::Translate; break;
    case EditorAction::RotateTool: e.gizmo.mode=GizmoMode::Rotate; break;
    case EditorAction::ScaleTool: e.gizmo.mode=GizmoMode::Scale; break;
    case EditorAction::AddBox: e.addBox(); break;
    case EditorAction::Duplicate: e.duplicateObject(); break;
    case EditorAction::Delete: e.deleteObject(); break;
    case EditorAction::Undo: e.undo(); break;
    case EditorAction::Redo:
    case EditorAction::RedoAlternate: e.redo(); break;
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
