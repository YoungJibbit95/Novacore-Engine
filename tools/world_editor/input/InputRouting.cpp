#include "input/InputRouting.hpp"

namespace novacore::editor {

namespace {
std::optional<EditorAction> panelDocumentShortcut(const EditorKeymap& bindings,const platform::InputSnapshot& keys) {
    using K=platform::InputControlKind;
    if (!keys.isDown({K::KeyboardKey,keyCtrl})&&!keys.isDown({K::KeyboardKey,keyAlt})) return {};
    const auto action=bindings.command(keys);
    if (!action) return {};
    switch (*action) {
    case EditorAction::Undo: case EditorAction::Redo: case EditorAction::RedoAlternate:
    case EditorAction::Save: case EditorAction::SaveAs: case EditorAction::Open: case EditorAction::Reload:
        return action;
    default: return {};
    }
}
}

InputIntent InputRouting::update(const EditorKeymap& bindings,
    const platform::InputSnapshot& keys,const InputContext& c) {
    InputIntent intent;
    const bool held=bindings.cameraHeld(keys);
    const bool trigger=bindings.cameraTriggerDown(keys);
    const bool fresh=trigger&&!previousHold_;
    const bool click=c.leftDown&&!previousLeft_;
    const bool armed=c.available&&previousAvailable_;
    const bool escape=keys.wasPressed({platform::InputControlKind::KeyboardKey,keyEscape});
    previousAvailable_=c.available; previousHold_=trigger; previousLeft_=c.leftDown;
    if (!c.available) {
        intent.endCamera=camera_; camera_=false;
        intent.dragCancel=c.dragging; intent.cancelNumeric=c.numeric;
        return intent;
    }
    if (camera_ && (!held || escape || c.numeric || c.dragging || c.help)) {
        camera_=false; intent.endCamera=true; return intent;
    }
    if (!armed) return intent;
    if (c.help) {
        const auto action=bindings.command(keys);
        if (escape || action==EditorAction::Help) intent.action=EditorAction::Help;
        return intent;
    }
    if (c.dragging) {
        intent.dragCancel=escape;
        intent.dragUpdate=!escape&&c.leftDown;
        intent.dragFinish=!escape&&!c.leftDown;
        return intent;
    }
    if (c.numeric) {
        intent.numeric=true;
        intent.click=click&&!held;
        return intent;
    }
    if (camera_) { intent.camera=true; return intent; }
    if (c.keyboardNavigation&&!click) {
        if (!c.leftDown&&!trigger&&!escape) intent.action=panelDocumentShortcut(bindings,keys);
        return intent;
    }
    if (trigger) {
        if (held && fresh && c.pointerInViewport && !c.leftDown && !escape) {
            camera_=true; intent.beginCamera=true;
        }
        return intent;
    }
    if (escape) { intent.deselect=true; return intent; }
    if (click) { intent.click=true; return intent; }
    if (!c.leftDown) {
        intent.action=bindings.command(keys);
        // A number typed over an inspector or popup must never jump the view.
        // Focus keeps its existing hierarchy shortcut.
        if (!c.pointerInViewport && intent.action && *intent.action>=EditorAction::Overview)
            intent.action.reset();
    }
    return intent;
}
void InputRouting::stop() {
    camera_=false;
    previousAvailable_=false;
}

} // namespace novacore::editor
