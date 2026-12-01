# Native Studio workspace shell — CP04

First functional tabs: Map & World and Engine Diagnostics. Persistent native
tab strip in the existing pinned ImGui docking shell, with stable independent
dock IDs and KeepAliveOnly for inactive layouts. All other workspaces are
explicitly listed as planned; no fake editor buttons. Switching is disabled
during active camera/gizmo/asset gestures; switching cancels transient armed
placement/wall/numeric state. The live EditorSession is never replaced, and
map input is gated while a non-world tab is selected, preserving history,
selection, dirty state and camera. World static asset preview is released on
leaving. Diagnostics shows actual renderer counters and opt-in timing samples
with unavailable fields marked; no performance claim. Optional CLI workspace
and revision/build labels supplied by launcher (not guessed). No extra renderer.
Native workspace switch/dirty state consumer test required before merge.
