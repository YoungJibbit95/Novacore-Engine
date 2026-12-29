# NovaCore World Editor — first native candidate

<p align="center"><img src="../../docs/branding/documentation.svg" alt="NovaCore Engine technical reference" width="1040"></p>

<sub>[Engine handbook](../../docs/wiki/Home.md) · [Repository home](../../README.md)</sub>

<p align="center"><img src="../../docs/branding/diagrams/world-editor.svg" alt="Conceptual world-editor system flow; see detailed technical text below" width="1040"></p>

The native Studio workspace combines a docked map viewport with project maps,
the content catalog and editing tools. Use the project build for the game's
map adapter and asset catalog. The older standalone sample and its graphical
acceptance instructions below cover the primitive editor.

## Inspect geometry in the World viewport

1. Choose **View costs** in the World toolbar. Click a numbered label in
   the dock or an object in the ranked list. **By model** combines instances
   of the same catalog model. **Focus** frames the active part and **Group**
   selects the assembly, linked collision parts or authored meadow group.
2. Use **Visible** to select matching instances in the current dock or **All**
   to include offscreen instances. In a mixed group, only meshes with the active
   model ID participate in a swap. Check the affected count before applying.
3. Filter the catalog alternatives and click one for a preview. **Before** and
   **After** show the original and proposed geometry at the same camera pose.
   **Apply** requires a submitted replacement frame and creates a single undo
   step. **Cancel** or Esc leaves the map untouched. A change to implicit
   movement bounds requires explicit collision authoring first.

The CPU estimate counts the triangles of static mesh instances whose projected
bounds intersect the dock. It uses imported index detail levels when available.
The picker lists full-detail counts. Occluded meshes may contribute. Boxes,
generated detail levels, secondary passes and GPU timings are outside this
estimate. Use Diagnostics and a recorded playtest to check frame cost.

Projects can suggest alternatives with an optional `configs/studio/mesh-variants.json`
file. Use a flat JSON object mapping source catalog IDs to preferred target IDs.
The editor also looks for related models by catalog category and object tag.

## Assembly rows in Studio

1. Open a copy of a World JSON map. Select boxes and catalog models, including
   their blocking parts. **World → Assemblies → From selection** uses the last
   part as the anchor. Choose an independent box or model with **Make anchor**
   to change the origin. Enter a family and a variant, then **Save variant**.
2. Select a saved variant and choose **Edit variant**. Edit local offsets,
   model or texture IDs, tiling and box sizes. Save under a fresh variant name.
   The project keeps each revision in `configs/studio/kits/Assembly-Family--Variant.kit.json`.
3. Use **Draw segment**, click the first and last points in World and check the
   preview. The start is included. Spacing measures anchor to anchor in the
   horizontal plane. An incomplete interval leaves space at the end. Use
   **Use fields** for exact coordinates or set equal endpoints for one unit.
   Positive uniform scale affects all geometry and collision. Yaw is in world
   degrees. Use **R** for a quarter turn. Boxes require multiples of 90°.
4. Bottom alignment places the lowest part at the requested height. Flat
   support checks each anchor within about half a metre of the interpolated
   segment height. Disable it for explicit heights. The reported gap uses
   projected bounds. Check obstacles and walking clearance in Play Map.
5. **Apply** commits the displayed row in one undo step. **Esc** cancels.
   For an existing unit, select any member, choose another variant of that
   family and use **Update selected**. Confirm the preview with **Apply**.
   The other units remain unchanged. Preserve the `asm.` IDs and the anchor
   name suffix when editing World JSON externally. They identify the unit and
   its placement settings across saves. The game loads ordinary World objects.
   Placing a kit through the generic kit browser creates independent geometry.

## Windows graphical build

From the engine checkout, with Visual Studio 2022 C++ tools, Vulkan SDK including
glslc, and SDL3 available (or FetchContent access):

    cmake --preset windows-msvc-debug -DNOVACORE_BUILD_WORLD_EDITOR=ON
    cmake --build --preset windows-msvc-debug --target novacore_world_editor
    .\build\windows-msvc-debug\Debug\novacore_world_editor.exe --save-as .\room.world.json

For a headless compile and CPU contract check (not a graphical test):

    cmake --preset local-debug-no-deps -DNOVACORE_BUILD_WORLD_EDITOR=ON
    cmake --build --preset local-debug-no-deps --target novacore_world_editor
    ctest --test-dir build/local-debug-no-deps -R novacore_world_editor --output-on-failure

## Standalone primitive editor acceptance

1. Launch the candidate. Confirm the actual Vulkan backend is logged, the
   floor, wall, partition, crate and marker are visible, and the grid is drawn.
2. Hold Space or RMB inside the viewport to look and fly (WASD, Q/E); Shift boosts speed; release to select.
   LMB a box and check the hierarchy/inspector selection. Click hierarchy rows.
3. Click Add Box, use inspector +/- for XYZ position and half extents (0.25 m
   per step), and toggle the collision flag. Click an inspector value, type a number, and press Enter (Esc cancels).
   Drag a coloured axis tip to translate with 0.25 m snap. Test Undo/Redo,
   Duplicate and Delete. Rotation is deliberately unsupported.
4. Click Save, verify the file, then click Reload. Close and relaunch with
   --map .\room.world.json --save-as .\room.world.json, confirming stable IDs
   and saved transforms. Save replaces only the explicit --save-as path,
   after writing a temporary sibling file. Reload refuses dirty documents.
5. Resize, minimize/restore, switch focus and close. Verify pointer selection
   stays aligned with the Vulkan framebuffer, including HiDPI.
6. Capture screenshots and run with Vulkan validation layers. Confirm no
   validation errors, failed resource lifetime operations or input capture leaks.

The generic marker is drawn as a cross; unresolved asset references appear in
the hierarchy with an explicit status, not as fake meshes. No Blender import,
asset placement, rotation gizmos, Unicode bitmap UI or true docked viewport is
implemented. Native dialogs and subprocess launch require actual interactive acceptance. Do not publish as usable
release until independent visual/technical review and real GPU acceptance.


## Project maps in Studio

1. Start the project editor from the project root. For Nemisis, build
   `nemisis_studio_dev` with the CLion `playtest-vulkan` preset and run
   `Launch/Aurelia - World Studio.cmd`. Use **Map & World → Project → Project Maps**.
   The same picker is in **File** and the **Project** dock.
2. Filter by path or world ID. **Refresh** scans `configs/maps` and `assets/maps`,
   including subdirectories. Select a row to check its path and access.
   **Read only** explains why a file cannot open for editing. The project
   build supports World JSON and the layouts recognized by its map adapter.
   In Nemisis those include the Nysa prototype and development layouts.
   Match settings and the other prototype layouts stay read-only.
3. **Open map** loads the file and authorizes **Save** at that exact path.
   **Save As** creates a separate copy and switches future saves to it.
   If a JSON file was opened with `--map` alone or the native picker, edit
   it and select its **Current** row to enable **Save to source**.
4. Save the current document before switching maps, or check **Discard on open**
   and then choose **Open map**. Cancel and failed opens keep the current edits.
   **File → Reload** reads the latest disk version of a clean document.
5. Studio compares the source bytes with the last open or successful save.
   If the file changed or disappeared, save your edits to a *new* file.
   Reopen the original to inspect the external version. There is no automatic
   merge or inter-process lock. Play Map validates the saved path using the
   configured game.

## Save/open and Play Map

Open and Save As use the native SDL file chooser. Opening another map or closing
with unsaved changes requires an explicit discard confirmation. Cancelling
either leaves the existing document intact. Save As confirms replacing an
existing file. Save stages a sibling file before renaming it to the authorized
destination. Reload refuses dirty documents. Opening a different map clears
the prior save authorization.

Build the Nemisis authored-world candidate (#63) against its exact pinned
engine candidate (#40). In the Nemisis worktree, run the editor executable
using absolute paths, for example:

    & $editorExe --map .\configs\maps\editor-room.world.json --save-as .\configs\maps\my-room.world.json --game $gameExe

Save the map first, then click Play Map. The child process receives only
the configured executable and the saved document via --map, with no shell or
game recompilation. The working directory must be the selected project's root; the Nemisis
launcher supplies its checkout and validates its asset catalog.
The editor will not launch a second playtest until the first exits. Closing
the editor does not terminate a running game. Unsupported assets, missing
spawn or invalid spawn clearance are diagnosed by the actual game loader.

The CPU self-test verifies actual save, overwrite, reopen and rejection of a
malformed file in an isolated temporary directory. Native dialogs, window close
confirmation and launching/playing the game have not been validated here.


## Native smoke (not interactive acceptance)

Configure with -DNOVACORE_REQUIRE_EDITOR_NATIVE=ON in addition to the editor
option to reject a missing SDL3/Vulkan/glslc dependency. Launch with
--vulkan-smoke to require three actual submitted frames with world geometry,
grid lines and UI draw counts. CI runs this on a virtual X11 display with
Mesa lavapipe (software Vulkan), and enables the Khronos validation layer.
This is not physical-GPU, visual, input, HiDPI or Nemisis round-trip acceptance.


## Process readiness contract

When the real Vulkan editor has submitted at least three frames and verified
the current framebuffer extent, scene geometry/grid and UI draw counts, it
emits exactly one explicitly flushed line:

    NOVACORE_EDITOR_READY backend=vulkan-world frames=3 boxes=... lines=... extent=1280x800

Consumers must wait for this line while the process is alive, not a renderer
initialization message (which can remain buffered when redirected to a file).
A Play Map child that exits is reaped by the editor and reports an explicitly
flushed `NOVACORE_PLAYTEST_EXIT code=N` line. These signals do not certify
physical-GPU or human visual acceptance.


## Source organization

The editor is an optional tool, not a runtime subsystem. Its private modules
live exclusively under tools/world_editor; the runtime-neutral WorldDocument
and WorldJson remain in NovaCore's public world subsystem.

| Module | Ownership |
| --- | --- |
| main.cpp | command-line dispatch |
| app/ | frame loop, input/focus orchestration, renderer lifetime and readiness |
| document/ | session state, edit history, selection, transform transactions, file persistence |
| ui/ | panel layout, hit testing, numeric input, inspector/hierarchy/toolbar drawing |
| input/ | action bindings, context routing, shared edit commands and input controller |
| viewport/ | scene extraction, camera navigation/focus, picking, grid and gizmo handles |
| platform/ | SDL input sampling, file dialogs, close confirmation, child process lifetime |
| project/ | project-neutral playtest path validation |
| tests/ | CPU contract checks using the same production modules |

CMakeLists.txt registers the existing optional target from the engine root so
the previous executable paths and command-line/test contracts do not change.
The editor uses public engine headers, including render/CameraProjection.hpp
for the exact renderer camera basis and projection (no copied math or private
header access). The editor remains independent of game source code. Project
content, asset catalog semantics and gameplay loading belong to the game.
The project-neutral launcher validates the saved map and executable; the
project-specific wrapper supplies the working directory and verifies its
own asset catalog. No Nemisis path or header is required by the tool. Future browser/asset placement and docked UI implementations must
extend the owning modules instead of accumulating in the application loop.

The public CameraProjection header now depends only on the engine math types
and standard headers. Renderer.hpp continues to expose RenderCamera3D via
that header. The CPU contracts also verify generic playtest path preparation
without needing a Nemisis checkout or launching a fixture executable.


## Editor controls and personal keymap

Hold Space or RMB with the pointer over the 3D viewport. Move the mouse
to look, use WASD to fly, Q/E down/up, and Shift for faster movement. Release
to return to editing. Esc cancels camera capture, an active drag or numeric
edit; otherwise it deselects. F centers the camera on the selected object.
LMB selects geometry/hierarchy or drags the axis tip; click inspector values
to enter numeric transforms. B adds a box, Ctrl+D duplicates, Delete removes,
Ctrl+Z undoes, Ctrl+Y or Ctrl+Shift+Z redoes. Ctrl+S saves, Ctrl+Shift+S opens
Save As, Ctrl+O opens, Ctrl+R reloads. F1 toggles the in-editor shortcut guide.

Copy config/default.keymap to a personal file outside the tracked checkout,
modify the desired action=chord entries, then launch with --keymap FILE.
Unspecified actions use defaults; invalid/duplicate/conflicting bindings
are rejected before launch. Rebinding changes the displayed hints too.
Camera activation and movement use unmodified hold keys; Shift can boost,
editing chords support exact Ctrl/Shift/Alt modifiers. LMB and Esc remain
fixed. There is no in-app rebinding dialog yet. The CLI works without a
keymap file and retains the existing --map/--save-as/--game protocol.

Capture is mutually exclusive with edit commands, numeric editing, active
gizmo drag and the help overlay. A hold over the panels does not capture,
and returning from focus loss/dialog/resize never captures an already held
key. The editor-local physical-state sampler uses SDL's logical keyboard
layout for shortcuts and the engine snapshot for mouse deltas/short taps.
The native controller emits a flushed NOVACORE_EDITOR_CAMERA BEGIN/END
line once per capture transition; actual camera motion is tested separately
from the CPU routing contracts. No game keymap is modified.

The new novacore_world_editor_input CTest covers the same production action
map, context router, camera and document command paths without SDL/Vulkan.
Native software CI still runs the existing startup smoke; the consumer
round-trip exercises the real editor with these bindings. Physical GPU,
HiDPI and human visual/interaction acceptance remain separate.


## Optional NovaCore Studio docking shell

The first Studio UI increment is opt-in. Configure the existing editor target
with -DNOVACORE_EDITOR_IMGUI=ON (native SDL3/Vulkan/glslc required), then use
--studio-ui in addition to the existing map/game/keymap arguments. The old
bitmap UI remains the default while the new interaction path is validated.
The pinned Dear ImGui docking dependency is linked only to the editor.
See ui/studio/THIRD_PARTY.md.

    cmake --preset windows-msvc-debug -DNOVACORE_BUILD_WORLD_EDITOR=ON -DNOVACORE_REQUIRE_EDITOR_NATIVE=ON -DNOVACORE_EDITOR_IMGUI=ON
    cmake --build --preset windows-msvc-debug --target novacore_world_editor
    .\build\windows-msvc-debug\Debug\novacore_world_editor.exe --studio-ui

Pass --studio-layout <personal.ini> to explicitly enable layout persistence
(the parent directory must already exist; the specified file may be replaced).
Without this flag the editor does not write ImGui settings. File/Edit/View
menus, dock layout reset, searchable/clipped hierarchy, numeric position/half
size fields, collision checkbox, real Add Box/Duplicate/Delete, status and Play
Map share the existing session and command APIs. Space/RMB navigation and
the existing configurable shortcuts remain; active UI fields/popups suppress
scene input. The existing renderer draws the world behind a transparent
central docking region. This is not a separate render target: camera
projection still spans the framebuffer, and only the visible dock region is
interactive. The workspace strip opens Map & World, Character, Skeleton &
Animation, Engine Diagnostics and Content Browser. The roadmap menu lists
planned workspaces.

--studio-smoke runs the actual renderer until three successful frames with
the real UI geometry submission and reports NOVACORE_STUDIO_READY. The
native CI job runs both old and new smoke profiles plus the adapter contract.
Physical-GPU visual acceptance, manual dock/HiDPI/IME tests and full new
UI-to-game interaction are separate required gates.

For automated native UI tests, explicit --studio-probe emits the actual visible
widget rectangles in window-logical coordinates once they change, after a
successful submitted frame. It never invokes a command or injects input.
Ordinary launches do not produce these diagnostics. Tests drive real native
pointer/keyboard events and verify saved authored data.

Inspector regression: the first native Studio interaction run exposed an
InputScalar assertion from unsupported EnterReturnsTrue. Numeric inputs now
use actual InputText validation, exact finite float parsing and the existing
undoable session command. Only Enter commits; Escape or leaving a field
without validation discards the draft. The CPU UI contract constructs the
selected-object inspector so startup-only smoke cannot miss this again.


## Project Asset Browser and static mesh preview

With the optional Studio build, supply the actual trusted project manifest
and root:

    novacore_world_editor --studio-ui --project-root . --asset-manifest configs/assets/nemisis_assets.json

Use the four-square and three-line buttons beside **In map** to switch
between thumbnail tiles and the compact list. The initial view adapts to
available height. An explicit choice lasts for the Studio session across
both browsers. The drawer uses the catalog's optional `.thumbnails` atlas
and shows a placeholder when no tile exists. Hover for the full ID. Search
and filters apply to both views. **Clear filters** restores an empty search.
Small docks separate Assets and Details. Both the World drawer and Content
Browser support dragging a cooked static mesh into the map.

Open Content Browser from the workspace strip or pass `--workspace content`.
The World workspace also retains its Asset Browser drawer. Filter by asset ID,
type or tag. Search terms may be entered in any order and are matched across the asset ID, cooked path, type, category and tags. Selecting a record reveals its paths, tags and dependencies.
Choose Preview to inspect the registered static mesh in the native 3D viewport.
Place in World arms placement, which can be cancelled with Esc before clicking
a target. Dragging a mesh uses the same placement rules.


## Static mesh placement (schema 2)

Choose a registered static GLB and press Place, or hold the left mouse button
and drag a tile or list row. Content switches to World while you hold.
Move into the map viewport and wait for the ghost at a grid or surface target.
Release on a valid target to commit one undoable placement. Escape, losing
focus, releasing before a preview appears or releasing over a panel cancels it. Click placement uses the same grid and surface
rules. The first mesh placement upgrades the document to schema 2 in the
existing undo history. Position, pitch/yaw/roll, scale, duplicate, delete
and the transform gizmo operate on the selected instance. The viewport and
scene hierarchy share the same persistent object selection.
Meshes sharing one catalog ID share one renderer resource. Collision remains
explicit WorldBox geometry; no automatic collision is inferred from a mesh.
Missing/unsupported assets report diagnostics; Studio needs the project manifest.
Legacy primitive-only documents retain their exact schema and JSON.

## Surface textures (schema 3)

Select a box or a static mesh in Map & World. Choose a catalog PNG or JPEG under
**Inspector → Base color texture**, or select a texture in the Asset Browser
and click **Apply to selection**. Set **UV tiling** to 1 for the original
UV scale, or 4 for four repeats along each UV axis. Press Enter to apply.
Choose **Original surface** to restore the object's default appearance.
Texture edits support Undo and Redo. Save the map to keep the selection
and tiling for the next Studio session and for Play Map.

### Compare a placed surface in World

1. Drag a cooked mesh into World or select an existing model or visible box.
   Open **Inspector → Material & LOD** and choose **Frame selection**.
2. Pick a catalog texture and press Enter after editing **UV tiling**.
   Switch between **Before** and **Preview** at the same camera. A mesh keeps
   its imported material maps and uses the new base color. A box can also
   use the catalog normal and packed material maps. **Light & view** opens
   the existing viewport controls. Lighting changes stay in Studio.
3. **Apply** becomes available after a preview submission. It changes only
   the active object in one undo step. **Cancel**, Escape outside a field,
   or closing the comparison drops the preview. Use **Save as...** for a
   map copy. **Play Map** checks the saved file through the project launcher.

**Screen bounds** marks the projected extent in the last submitted World
view. The CPU estimate shares the **View costs** projection and counts the
available index streams. The LOD target uses the full framebuffer span before
cropping to the dock. The label shows the estimated geometry level after
falling back to finer streams. Bounds can include hidden objects. History and GPU
occlusion can change the final draw. **Renderer diagnostics** separates
whole-frame counters from per-object data and labels missing data as unknown.

## Map & World render preview

The render toolbar opens in **Lit** mode with **Balanced** quality, which enables
the animated sky, height haze, 1024-pixel directional shadows and FXAA. Choose
**Detail** for 2048-pixel shadows, more receiver coverage, sky reflections and
highlight bloom. **Fast** shows the basic editor lighting with material maps.
Use **Base color** or **World normals** to inspect surfaces.

The toolbar toggles shadows, sky, height haze, FXAA, material maps and sky
reflections. **Render settings** opens the same controls on narrow windows.
Choose **Day**, **Sunset** or **Night** next to **Lighting** to compare surfaces
with different directional light, sky and haze colors at the same camera and
sky exposure. **Scene** restores the original lighting for the viewport.
The lighting selection keeps the current quality and effect settings.
Use **Lighting** for the sun's azimuth, elevation and radiance and **Atmosphere**
for cloud animation, sun disc, sky exposure and fog density. Use **Shadows**
to adjust the resolution and receiver distance independently. Sky reflections
require an active sky and textured materials. The renderer can fall back while
preparing reflection textures or when a pass is unavailable. **Status** reports
the latest Vulkan submission, including actual draws, FXAA and image residency.

Changing the preview leaves the document, imported materials and Play Map
settings intact. **Reset preview** restores Lit mode and Balanced quality.
The **Shading** menu also links to the render settings.

When Studio opens a native project map with a player start, the viewport frames
the approach to the playable area from near that marker. If a nearby box proxy
obstructs the overview, Studio tries alternatives including player height.
Decorative meshes do not participate in this camera check.
Use **Window → Frame Player Start** to return to this view while editing.
Reload keeps the current camera.

In **Engine Diagnostics → Project & device**, the selected adapter reports its
Vulkan acceleration-structure and ray-tracing-pipeline feature bits. The active
Studio shading path uses rasterization.

## Posing a character in Studio

Open Character or Skeleton & Animation with a project manifest. Studio loads a
character from the catalog. Click another character in Character Assets to switch
models. With Skeleton overlay enabled, click a joint in the viewport or select
it in the hierarchy. Drag its visible point with the left mouse button to translate
it in the camera plane. The mesh and attached joints follow the edited pose.
For coincident controls, select a specific joint in the hierarchy before dragging.

Release the mouse to keep the preview pose. Press Escape during a drag to return
to the position at the start of that gesture. Choose Bind pose in the clip
selector to restore the imported pose. Selecting or playing a clip evaluates
the animation again. These edits are transient and preserve the source asset.

To check viewport picking, deformation and restoration on a Vulkan device, run
`novacore_world_editor --pose-test <project-root> <manifest> <asset-id> <joint-name>`.

In Map & World, select a mesh or textured box and choose **Find in Assets** in the Inspector to reveal its catalog entry. This clears browser filters and keeps the selected world object unchanged. The button is disabled for missing records.
