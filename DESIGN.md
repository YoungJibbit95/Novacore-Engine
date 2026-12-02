# NovaCore Studio design guide

## Overview

The selected document is the visual priority. Keep its identity and unsaved state legible when switching workspaces. Put frequently used actions beside the content they affect. Navigation between workspaces belongs in the shared tab strip.

## Colors

The native [Studio theme](tools/world_editor/ui/studio/StudioTheme.cpp) owns the color values. Charcoal surfaces frame the viewport. Raised control backgrounds, a lighter hover and violet selection distinguish interaction states. Keep an additional visible cue for state, such as a selected-tab overline, check mark or explicit dirty label. Use text to identify unavailable measurements and explain errors.

## Typography

Studio currently builds its atlas from ImGui's default font at 16 pixels. Identifiers, clip times and numeric values must remain readable beside their labels. At narrow inspector widths, wrap long summaries and keep labels visible while editing a value. Review the rendered result at the actual desktop scaling.

## Layout

World uses a left hierarchy, central viewport, right inspector and bottom project panel. Character uses the same spatial relationships for its asset list, model, properties and clip controls. Docking must preserve the user's layout. A keyboard or pointer gesture belongs to the field, viewport or tool where it started until it completes or is cancelled.

## Native review

In the 1280 × 800 Linux software-Vulkan captures from the workspace validation candidate, the World hierarchy search, selected wall and matching inspector are visible together. The Character inspector cuts off the bind dimensions and triangle count at its right edge. Its green collision proxy also obscures the operator. Both details need a repeat capture after repair. In Diagnostics, the unsaved map label remains visible and missing revision values are explicit. [CI screenshots in the diagnostic artifact](https://github.com/YoungJibbit95/Nemisis/actions/runs/46759519476/artifacts/15549240022)

For changes to these surfaces, repeat the task with the real desktop executable at 1280 × 800, 1920 × 1080 and a supported high-DPI configuration. Capture the selected tab, focused field, document state and viewport content. Test keyboard navigation and release/cancel behavior with actual input. Record the OS, pixel dimensions, scale, backend and source revisions with the captures. The CI images above cover the first size at one scale.
