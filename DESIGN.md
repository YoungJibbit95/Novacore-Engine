# NovaCore Studio design guide

## Overview

The selected document is the visual priority. Keep its identity and unsaved state legible when switching workspaces. Put frequently used actions beside the content they affect. Navigation between workspaces belongs in the shared tab strip.

## Colors

The native [Studio theme](tools/world_editor/ui/studio/StudioTheme.cpp) owns the color values. Charcoal surfaces frame the viewport. Raised control backgrounds, a lighter hover and violet selection distinguish interaction states. Keep an additional visible cue for state, such as a selected-tab overline, check mark or explicit dirty label. Use text to identify unavailable measurements and explain errors.

## Typography

The native atlas uses a 16 px system sans face when available (Segoe UI on Windows, DejaVu Sans on Linux and Arial on macOS), with an embedded fallback. Identifiers, clip times and numeric values must remain readable beside their labels. At narrow inspector widths, wrap long summaries and keep labels visible while editing a value. Review the rendered result at the actual desktop scaling.

## Layout

World uses a left hierarchy, central viewport, right inspector and bottom project panel. Character uses the same spatial relationships for its asset list, model, properties and clip controls. Docking must preserve the user's layout. A keyboard or pointer gesture belongs to the field, viewport or tool where it started until it completes or is cancelled.

## Owner reference set, 2 December 2026

The ten source images and review scenarios live in the Studio Vault under **Studio-Designvorlagen vom Owner**. Use the actual project and selected document in the top menu, a horizontal workspace strip, contextual actions below it and one document status line. Keep the viewport, inspector and lower content panel visible together. Violet marks selection, with a second cue for keyboard focus or an active tab. Show build and timing states only when the running application supplies them.

| View | Interaction to compare with the reference |
| --- | --- |
| Map & World | Pick a real wall, change a transform, undo and reopen. |
| Content Browser | Find a registered mesh, inspect its metadata, preview or place it. |
| Character | Frame the complete operator, orbit and read dimensions at a narrow width. |
| Skeleton & Animation | Select a joint, locate a real imported key on the timeline and scrub to its pose. |
| Engine Diagnostics | Inspect a captured interval, pause and clear the graph, navigate to resource residency. |
| Rigging & Attachment | Locate a runtime socket and verify a saved attachment against the animated pose. |
| First Person | Change a project camera profile and reproduce that framing in the runtime. |
| Materials & Lighting | Adjust an authored material and compare the result on its real mesh. |
| Gameplay Studio | Inspect an authored object and validate its behavior in a playtest. |
| UI & Menu Editor | Edit a named game widget and verify saved layout, focus and navigation in the game. |

The final five rows specify future editor acceptance. Current navigation exposes supported operations. The game and engine own their respective data and rendering.

## Native review

In the 1280 Ã— 800 Linux software-Vulkan captures from the workspace validation candidate, the World hierarchy search, selected wall and matching inspector are visible together. The Character inspector cuts off the bind dimensions and triangle count at its right edge. Its green collision proxy also obscures the operator. Both details need a repeat capture after repair. In Diagnostics, the unsaved map label remains visible and missing revision values are explicit. [CI screenshots in the diagnostic artifact](https://github.com/YoungJibbit95/Nemisis/actions/runs/46759519476/artifacts/15549240022)

For changes to these surfaces, repeat the task with the real desktop executable at 1280 Ã— 800, 1920 Ã— 1080 and a supported high-DPI configuration. Capture the selected tab, focused field, document state and viewport content. Test keyboard navigation and release/cancel behavior with actual input. Record the OS, pixel dimensions, scale, backend and source revisions with the captures. The CI images above cover the first size at one scale.
