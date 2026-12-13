# NovaCore Studio — integrated game-development environment

## Authoring priorities · 13 December 2026

Start with the [Studio development plan](../../development/nexus/studio/README.md).
It connects the existing five workspaces to the planned document, transaction,
preview and playtest services. The first independent editing task is ordered
multi-selection with one group undo. Before adopting schema 4, verify the
[game and editor revisions](../../development/nexus/README.md#revisionen).
The older checkpoints below record the capabilities available at each review.

## Native workspaces after the reference review

The functioning surfaces in [#108](https://github.com/YoungJibbit95/Novacore-Engine/pull/108)
use the existing document, renderer, asset manifest and imported animation
runtime. The Content Browser owns an independent dock and a real mesh
preview. Place in World hands the selected resource to the existing placement
gesture. Diagnostics samples consecutive submissions and reports availability
for CPU and GPU timings. Animation renders actual channel keys and seeks
through the runtime on a track click. Imported clip editing, attachment
authoring and the five additional design-reference views remain planned.

For the next design review, compare the ten originals in the Studio Vault to
the same task on a real project. Prioritize a thumbnail-backed modular asset
grid, ordered World selection and group undo, then authoring of saved clip and
socket data. Keep the 1280 × 800 interaction suite and Windows acceptance.

## Checkpoint 05 · native workflow

Engine #100 repairs same-frame pointer entry and mouse-down on the workspace
tabs. Nemisis #97 runs the six native suites against the integrated engine,
including unsaved World edits, room construction and the real imported walk
clip. Engine #103 adds optional authored guide-node visibility to the
character preview. The exact-name filter preserves rigid attachments and the
source GLB. The native A1 comparison and follow-up are in
[recovery progress](../../recovery/PROGRESS.md).

Use the studio vault for owner ideas, proposals and checkpoint updates. The
five current wishes cover the Content Browser, modular map-object construction,
a starter asset library, LOD/culling and renderer quality/performance. Each
has its own owning department and acceptance task in the vault.

Status: product and engineering specification; implementation proceeds in
verified slices. This extends the existing World Editor (Map Design Studio),
not a new engine or a claim that the following tools already exist. Keep the
existing native executable, CLI and project launch workflow until a separately
validated migration warrants a rename. Follow AGENTS.md, the permanent modular
architecture rules and the existing Phase A-F acceptance/release gates.

## 1. Product experience

NovaCore Studio is one native project workspace for creating, editing, previewing
and validating actual game content. It is neither a replacement for Blender's
mesh-authoring/DCC features nor a second simulation/runtime implementation.
Nemisis is the first production project. A designer should be able to go from
an empty room to a detailed level, equip an animated character, tune a movement
preset and inspect the actual in-game view without recreating content between
tools. Code-authored features remain first-class; visual authoring exposes
supported runtime data and registered project-owned behaviors.

### Shared workspace shell

Use the original starter UI reference: dark charcoal panels, restrained violet
selection, central real 3D view, left hierarchy, right inspector, bottom content
area and an obvious Play Map action. Prefer readable fonts, 8-12 px spacing,
clear selected/hover/focus/error states and tooltips. Do not show fake buttons
for unsupported features. Start with a single-window docking shell and
persistent optional user layout; multiple OS viewports are not required.
Workspace switcher must open only supported workspaces, with inactive areas
clearly marked as roadmap rather than clickable fake implementations.
Each workspace has appropriate panels but shares the project, content IDs,
selection model, command history and validation conventions where useful.

- **Map Design:** scene hierarchy, viewport, inspector, content browser, build
  palette, spatial organization, layer/group/prefab views.
- **Skeleton & Animation:** bone hierarchy, skinned-model preview, local/world
  transform inspector, timeline, curves, clips, layers and pose controls.
- **Item Rigging:** character/item previews, anchor and socket lists, grip
  alignment, attachment inspector, constraints and diagnostic overlays.
- **First Person Design:** actual first-person camera preview with adjacent
  external rig view when a supported render-target API exists; hip/ADS and
  movement/reload poses, camera/FOV and attachment offsets.
- **Gameplay:** supported component/preset inspector, triggers, doors, movement
  and ability parameters; typed event/condition/action graph only after a
  concrete runtime behavior contract is proven.
- **UI & Menu Design:** runtime UI preview, hierarchy, style/layout properties,
  reusable widgets, resolution and aspect-ratio previews and semantic actions.
- **Presentation:** lighting, materials, camera bookmarks, scene comparison and
  eventual sequenced camera paths/capture. Use actual renderer data.

### Interaction rules

Space or RMB held over a 3D view activates camera movement; release returns
to editing. WASD/QE/Shift, focus selection and existing configurable shortcuts
are shared where appropriate. Separate contexts for text entry, timeline
scrubbing, transform drags, UI drags, popups, camera navigation and playtest.
An active gesture owns input until release/cancel; no global shortcut may
delete a bone/object while a text field is active. Esc cancels the current
transaction first. Pointer interaction must use the actual rendered viewport
coordinates and DPI mapping. Support keyboard access, visible focus, usable
hit targets and meaningful feedback without relying solely on color.

Every edit is reversible; one drag = one committed history operation, Esc
restores its exact starting state. Numeric entry is a precise alternative to
dragging. Multi-selection changes should be transactional. Never serialize
temporary preview state or ephemeral runtime/GPU handles. Preserve maps and
profiles on invalid input. Save/Save As/reload/dirty warnings and project
playtest behavior should be consistent; autosave and recovery remain distinct
from explicit saves. Persist personal keymaps/layouts outside shipped content.

## 2. Shared architecture and data boundaries

Runtime-neutral contracts remain in engine/include/novacore and engine/src,
under their actual owning subsystems: world, assets, animation, math, render,
physics, ECS and input. Tool-only implementation remains under tools/world_editor.
Existing modules app, document, input, platform, project, viewport and ui
continue to own cross-workspace mechanics. Introduce workspace-specific
map/animation/rigging/first_person/gameplay/ui_authoring modules only when their
first real feature exists. Keep their files cohesive, with explicit target
sources; no service locator, global plugin manager or speculative base class
hierarchy. Avoid duplicating source registries or render/physics/pose evaluators.

Use versioned authoring documents with persistent object/asset/joint/socket/
clip IDs or stable scoped names; distinguish imported skeleton/clip IDs from
runtime index/palette positions. Preserve authored metadata and source/cooked
asset boundaries. Resolve references through existing asset manifest/registry
and runtime adapters. Define compatibility/migrations and bounded validation
before accepting new persisted fields. The runtime can be built/validated
headless; no editor, ImGui, or editor-only dependencies in shipped gameplay.

Project-specific adapters are owned by Nemisis. NovaCore must never import
Nemisis headers. Game-side definitions expose typed fields/ranges, supported
asset roles and behavior names, not raw memory pointers or arbitrary code
callbacks. Game runtime validates and applies the same authored values with
server authority. Engine and game pin exact integrated revisions.

## 3. Map and environment studio

1. Preserve existing greybox round-trip, editing and input gates.
2. Replace the bitmap shell incrementally with a native docked UI. First
   milestone: real hierarchy/search, inspector, command toolbar, view region,
   status and protected file/playtest actions. Use existing public
   UiDrawData geometry and renderer; a transparent central dock area is not
   yet a dedicated render target. Preview cameras/render targets are a later
   renderer feature with a concrete editor use case and independent validation.
3. Asset placement: actual GLB via existing AssetManifest/AssetRegistry/
   GltfDocument importer and renderer mesh handles. Catalog search/category/
   tag filtering; shared mesh/material resources; collision visualization.
   Drag/drop uses world ray/surface or grid, supports exact TRS and constraints,
   saves/reopens stable IDs, and loads actual Nemisis assets with parity.
   No unsupported rotated/scaled collider silently converted to wrong physics.
4. Construction: reusable kits with consistent meter units, origins, module
   sizes, connectors, openings, LODs/material slots/collision. Floor-plan
   mode, walls, windows, doors, stairs, ceilings, roofs, levels, prefab
   composition, snapping and undo. Blender stays source mesh editor.
5. World art/presentation: renderer-supported materials and lights, environment,
   vegetation/terrain/water only as actual engine features become available;
   camera bookmarks, lighting comparisons, performance overlays and eventually
   cinematic paths. Never substitute fake preview lighting for runtime.

Acceptance: build a representative multi-room kit with several real assets,
move/rotate/scale, duplicate, group, undo, save/reopen, run actual game and
verify same transforms/collision, asset resource reuse, unchanged executable.

## 4. Skeleton & Animation Studio

Existing reuse points: animation/Skeleton.hpp (joints, sockets, bind/local
pose, global pose and socket evaluation), AnimationClip.hpp (TRS tracks,
linear/step, wrap and sampling), AnimationRuntime.hpp (layers, blend,
crossfade, root motion), assets/GltfAnimationBridge.hpp (glTF skeleton/clip
bridge and skinGltfMesh). Do not fork the evaluator or invent a competing
coordinate convention. Current engine APIs do not establish an IK editor,
curve editor, animation graph serializer or GPU skinning feature.

Production increments:
- A1 real imported skinned character, joint tree and skeleton overlay;
  scrub actual clips in local preview with the existing sampler and evaluate
  global pose; bind pose reset and skin output from the actual asset.
- A2 pose editing: select joints by bone tree or viewport picking; local/world
  FK translate/rotate as appropriate, precise fields, bone-length preserving
  defaults, rest-pose safety, mirror only after validated left/right mapping.
  Drag a joint/control, cancel or commit a single undoable edit. Distinguish
  bind pose edits (deliberate asset operation) from ordinary animation poses.
- A3 anchor-based posing: explicit IK goal with stable ID and chain, pole/
  elbow/knee control, pin/unpin position and orientation, weight, joint limits,
  reachability and singularity diagnostics. First implement a bounded
  two-bone chain for hand/foot targets, with unreachable target clamping and
  predictable bend plane; test finite transforms and bone lengths. Do not
  claim general full-body IK until validated. FK and IK composition must have
  explicit evaluation order.
- A4 timeline: frame/time snapping, play/pause/scrub, insert/move/delete keys,
  selected channels, interpolation, range/loop markers, undo/redo and
  deterministic export to supported clips. Preserve imported data; store
  authored clips separately. Quaternion sign/normalization and sampling
  continuity need tests. Curves and richer interpolation only as runtime
  supports them. Root motion remains a separate preview/runtime policy.
- A5 runtime animation: actual typed states, transitions, blend parameters,
  layers/masks, event markers, locomotion/upper-body composition. Verify
  fixed-step events and runtime clip sampling; game owns movement/weapon policy.

Acceptance: import one actual rig, drag a hand target with elbow control,
key two poses, scrub, save/reopen, evaluate the same clip in Nemisis. Compare
joint/socket transforms at sampled times, ensure no NaNs/bone length drift,
validate wrong rig and invalid keys. Add visual evidence from multiple poses.

## 5. Item Rigging Studio

A reusable attachment is not a baked world transform. Define an item-side
local anchor and a character-side joint/socket. The default rigid mount uses
a properly composed transform: joint global * socket local * inverse(item
anchor local), with an explicit optional authored offset. Use the engine's
existing transform and socket math; verify handedness, units, axis convention
and invertibility. Nonuniform/reflected/singular scale must be rejected or
supported explicitly rather than silently distorted.

- R1 socket editor: select an actual bone, create/name/drag a socket,
  orient with axis gizmo, view in local/world coordinates and verify
  attachment remains aligned when the pose changes. Persist only supported
  data with stable identifiers and validate missing/duplicate references.
- R2 item anchor editor: show an actual asset and named grip, mount, muzzle,
  ejection or holster anchors as appropriate. Allow precise placement and
  orientation with snap; inspect preview axis and distance/orientation error.
- R3 alignment workflow: pick target character socket and item anchor,
  align primary attachment exactly, optionally edit offsets. For two-handed
  items the primary mount determines the item transform; the secondary
  grip supplies a target for the support-hand IK chain, not a second rigid
  parent. Expose unreachable targets, elbow/pole controls and hand orientation.
  Preview across representative idle, locomotion and reload poses.
- R4 runtime consumption: explicit rig profile references skeleton/item
  asset IDs and role-based anchor mapping. Game-side adapter uses existing
  PlayerFirstPersonRig/PlayerAnimation evaluation and asset metadata.
  Use same rig profile in first-person and external preview as applicable;
  inspect actual transforms, no hand-authored per-editor hacks. Preserve
  existing equipment defaults until parity passes.

Acceptance: attach a real item at hand and body/holster socket, rotate/drag
anchor, preview moving skeleton, save/reopen, consume same profile in game.
Measure primary socket alignment and secondary hand target error; reject
wrong asset/skeleton/missing anchor. Validate mirroring and scale edge cases.

## 6. First Person View Design & Animation Studio

Nemisis already has FirstPersonRigMountDesc (hip/ADS offsets, scale,
yaw/pitch/roll corrections and recoil/reload values), FirstPersonRigSocketLayout
(muzzle, ejection and grip positions), FirstPersonRigInput/Frame and
evaluateFirstPersonRig / firstPersonAttachmentMatrix. These are game-owned
integration points; the generic tool must not reimplement them.

- FP1 preview: actual project adapter supplies supported first-person rig
  profile and runtime pose, true camera/FOV and external rig inspection.
  Display hands, held item, optional body, grip anchors and camera frustum.
  Separate viewmodel FOV only if renderer/runtime supports it.
- FP2 adjust: drag item/hand/socket anchors or numeric transforms, tune
  hip/ADS poses with blend preview, inspect look-down body alignment and
  clipping. Preview recoil/reload/sway/head-bob only through the real runtime
  evaluation or approved deterministic fixture; show explicit state.
- FP3 animation timeline and state preview: integrate existing clip/pose
  workspace, expose movement/ADS/reload/action parameters through project
  adapter. Preview representative speeds/transitions; ability to compare
  first/third person, not duplicate pose authoring.
- FP4 persist profile with stable asset roles, animation references, version,
  validated ranges and project application. Same data loads in game. Test
  actual alignment and runtime profile transitions; no editor-only camera
  offsets written into authoritative simulation state.

Acceptance: adjust one real weapon/hand profile in hip and ADS, verify
secondary grip in motion, save/reopen, run Nemisis at representative aspect
ratios/FOV, capture actual frames and compare socket/attachment transforms.
Keep hit registration and server movement authority unchanged.

## 7. UI, gameplay and cross-workspace composition

UI chrome: evaluate pinned Dear ImGui docking and ImGuizmo. Use a public
render adapter; never create a second Vulkan device or depend on private
renderer internals. Game UI: existing public UiDrawData and Nemisis RmlUi/
FreeType path are reuse points. First prove a real menu document in the
actual game UI backend with semantic event bindings, responsive layout and
keyboard/controller focus. Then add hierarchy, style/property controls,
visual editing and reusable widgets. Do not serialize ImGui widgets as
shipping menus. Project event IDs are validated, not arbitrary scripts.

Gameplay: prove a typed authored door/trigger/prefab first. Then expose
existing movement tuning and supported abilities through typed definitions,
compatible components, validation and runtime deterministic tests. Visual
nodes may compose supported event/condition/action recipes once real runtime
bindings exist. Preserve server authority, command ticks, prediction and
reconciliation. Preview edits do not grant runtime authority.

Cross-workspace example: author modular room, place prefab interactive door,
rig its item/anchor, author open clip, bind trigger action and a UI prompt,
configure player movement/ability preset, preview and playtest actual game
without rebuilding the data-only changes. This is a long-term acceptance
scenario, not an available feature today.

## 8. Delivery, UX and performance gates

Sequence: finish Phase A integration; UI shell and real asset vertical slice;
modular building/presentation; first real skeletal/rig/first-person authoring
slices; gameplay and UI authoring in parallel only where dependencies permit.
Each milestone delivers real runtime behavior, not placeholder pages. Use
isolated worktrees, focused PRs and exact-head CI. Require independent review,
real software/native checks and separate physical GPU/manual acceptance,
correct game pins and legacy compatibility before merging. Keep benchmarks
for large hierarchies/content search, resource reuse, viewport and pose
sampling; no performance claims without measured evidence. Respect the
existing 5% usage reserve; report unavailable account reading.

Current references: NovaCore #44/#48, Nemisis #66/#69; the starter package
Phase A-F acceptance and original UI concept. Existing animation and game
rig interfaces were inspected at NovaCore 8c08b3e and Nemisis 7b13554.
No new runtime contracts are implied merely by this specification.

## 9. Checkpoint 04 implementation status (2026-12-01)

Published candidates, not a release claim. See [recovery progress](../../recovery/PROGRESS.md)
for exact commits and CI. Repair the wall candidate's Main reachability first
(Engine #94), then use a clean game pin migration to verified Main. Nemisis #92
implements the canonical update/build/test launcher and shared native suite.
Engine #95 establishes native workspace IDs and docking/state/input boundaries;
#96 adds real catalog GLB character/animation preview via existing animation
runtime; #97 adds atomic rectangular room/floor/doorway construction. These
are independent scoped slices with native consumer gates, not a completed
Studio. Keep planned workspaces explicitly unavailable; do not regress world
editing during workspace switches. Next priorities remain multi-selection and
transactional group transforms, collision proxy authoring with the actual game
adapter, validated animation editing, rigging and First Person. Preserve all
existing UX/runtime, independent-review and hardware acceptance rules.
