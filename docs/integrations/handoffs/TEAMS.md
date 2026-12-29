# Component integration reference

The [dependency lock](../DEPENDENCY_LOCK.json) records full source revisions, license fingerprints and local directory anchors. Run the lock checker with the shared workspace root to resolve paths. The shared Obsidian checkpoint holds the machine-local evidence paths.

| Subsystem | Delivered component | Adoption step and acceptance |
|---|---|---|
| Animation and rigging | Optional Ozz backend; Blender Rigify presets; Esoterica and Eely source | Compare cooked and native palettes, event times, additive layers and GPU skinning. Esoterica separates authored state-machine graphs, compiled runtime nodes and ragdoll tasks. Eely separates graph players and immutable resources. Use typed clip handles and per-instance state for an initial two-state Studio graph. |
| Gameplay and movement | Jolt and native controller comparison | Reproduce curb discrepancy at tick 24, then add a sloped moving support. Verify deterministic inputs, replay and reconciliation before selecting a backend. See [physics contract](../contracts/physics-memory.md). |
| First-person presentation | Deform-only armature, driven socket, baked GLB, aim and two-bone IK | Verify grip/socket transforms before and after equip interruption on the actual viewmodel. Preserve animation event ownership and authored offsets. |
| Rendering and shaders | Filament preview, compiled CACAO stages, VMA device probe and reference report | Compare the Nysa prop under matched lighting; measure one native upload allocation and one AO pass independently. See [rendering report](../research/RENDERING.md). |
| Asset and world production | Offline cookers; Mesh2Motion source and pinned npm lock | Test a rigged owner-approved asset through FBX/GLB and preserve stable catalog IDs. Check individual art rights at import. Compare cache reordering, mip decode and bounds against the source. |
| Studio editors | Public engine targets, existing native inspector and offline cook tools | Preview a serialized material on a real prop; bind edits through undo/redo, save and reopen. Character, controller, graph, socket, timeline, shader and profiling workspaces each need an executable consumer and persistence test. |
| Infrastructure and QA | Portable lock verifier, optional CTest targets and per-feature gates | Build both options-off and options-on. Separate Windows/Linux, headless/software Vulkan/physical GPU. Record revision pairs, sample count, frame distribution and live allocation counts. |

## Offline character tools

Mesh2Motion's app repository contains the Three.js tool, stock rigs, retargeter, skin weights and GLB export. Acquire its locked revision with all static assets, inspect its package scripts, then run `npm ci --ignore-scripts` and `node node_modules/vite/bin/vite.js build`. Serve its dist directory on loopback. The upstream app declares MIT for its code and CC0 for designated art in separate notices. A production import needs a per-asset provenance entry. The stock library was not added to Nemisis.

The motion-matching sample's runtime database lookup and inertial pose transitions can consume a *recorded* trajectory from authoritative Nemisis movement. Its output would drive the third-person skeleton only. For a first acceptance test, replay an abrupt stop and compare foot sliding and pose latency with the same authoritative positions. ACL evaluation belongs beside Ozz with the same clip, time samples, error and memory accounting.
