#pragma once

#include "input/EditorKeymap.hpp"

namespace novacore::editor {

struct InputContext {
    bool available=false, pointerInViewport=false, leftDown=false;
    bool numeric=false, dragging=false, help=false;
    bool keyboardNavigation=false;
};
struct InputIntent {
    bool beginCamera=false, camera=false, endCamera=false;
    bool click=false, numeric=false, cancelNumeric=false;
    bool dragUpdate=false, dragFinish=false, dragCancel=false, deselect=false;
    std::optional<EditorAction> action;
};

// Single owner of capture and command priority. Never start capture from an
// already held key when focus returns or a dialog closes. Camera and editing
// are mutually exclusive, including the frame that releases capture.
class InputRouting final {
public:
    [[nodiscard]] InputIntent update(const EditorKeymap& bindings,
        const platform::InputSnapshot& keys,const InputContext& context);
    void stop();
private:
    bool previousAvailable_=false, previousHold_=false, previousLeft_=false;
    bool camera_=false;
};

} // namespace novacore::editor
