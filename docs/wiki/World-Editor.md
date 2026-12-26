# World Editor · Map Editor

Choose **All objects** in the Content Browser or the map drawer to filter by what the item represents. Trees, bushes, hedges, other plants, rocks, props, paving, walls and facade pieces are separate from file kinds. Combine that filter with search or **In map**. Clear filters before looking for an asset in another family.

## Open a project map

In **Map & World**, choose **Project → Project Maps**. Search by path or world ID. **Refresh** rescans `configs/maps` and `assets/maps`. Select a read-only row for its diagnostic. World JSON and supported project layouts open at their real paths. The Nemisis adapter accepts Nysa layouts and leaves other prototypes and match settings read-only.

**Open map** makes that file the Save destination. Use **Save As** for a separate copy. If you already edited a JSON map opened with `--map` alone, select its **Current** row and choose **Save to source**.

Save current edits before switching, or explicitly enable **Discard on open**. Cancel keeps the current document. **File → Reload** requires a clean map. If Studio detects an external change or deletion, use **Save As** with a new filename to keep your work before inspecting the changed original.

## Find a mesh, change it and play

Start from an editable copy. Inspect the selected mesh and its uses before replacing it. Undo the operation, repeat it, save and reopen the world. Start the consumer game to validate collisions and markers.

### Compare models from the catalog

1. Select the objects you want to edit in World. In the Inspector, choose **Find in Assets** to open the active object's cooked model in Content. **From map** also lets you choose its base color override. On a narrow dock, switch between **Assets** and **Details**.
2. Choose **Pin A to compare**. Search by name, path or tags, then select a second mesh for **B**. Change the search or filters to try more candidates. The pinned model stays available.
3. Use **A** and **B** to switch the 3D view and the asset used by **Place** and **Try on** together. Drag with the right mouse button to orbit and use the wheel to zoom. The camera keeps its angle and relative zoom. Each model fits the preview separately. Compare the X, Y and Z dimensions in metres, catalog size estimates when available and default movement collision before placing. World instance scale and overrides are separate.
4. **Back to World** preserves the current World camera and ordered selection. **Focus in map**, **Prev** and **Next in map** deliberately select and frame another instance. **Unpin** ends the comparison. Reloading the catalog clears both comparison slots.

### Place or replace

Drag a cooked mesh tile or row from the World drawer or Content Browser. Keep holding while Content switches to World. Move into the viewport and wait for the placement preview. Release on the grid or a valid surface to add one mesh. Undo restores the previous selection. Escape, losing focus or dropping on a panel cancels. Alternatively, choose **Place in World** and click the destination. A new mesh inherits the catalog's movement setting. Construction groups wall or stair placement into one undo step.

Choose **Try on** to preview a replacement on the selected meshes. Compare **Original** and **Replacement** in World. **Cancel** or Escape leaves the map untouched. **Apply** keeps names, transforms, texture overrides, tiling and explicit blocking settings in one undo step. Non-mesh objects and instances already using the target are skipped.

If the new model would change inherited movement blocking, choose **Keep blocking state** to write overrides only on affected instances. This requires map schema 4. **Use default** adopts the new model's catalog setting. When an original catalog entry is missing, its prior default is unknown and **Keep blocking state** is unavailable. **Back to preview** returns without committing.

The replacement model supplies its collision bounds and project-defined surface properties under either choice. Nemisis uses the new asset's `wallrun` tag to determine whether a blocking surface supports a wall run. Verify clearances and movement in the game.

**Saving object IDs.** World JSON preserves the object IDs across replacement and reopening. Project-specific map formats may convert records on save. In a Nysa `.map`, replacing a native model moves it to the Studio overlay with an ID such as `studio.nysa.model.3`. Other native IDs can be renumbered when the map reopens.

Hold the right mouse button or Space for camera navigation. Use WASD and Q/E, Shift for speed and C for fine movement. Release navigation before pressing F to frame a selection or Shift+F to see the map. Ctrl+1 stores a view and 1 recalls it. The Codex panel supports an explicit clipboard handoff and reviewable position changes.

<p align="center"><img src="../branding/documentation.svg" alt="NovaCore technical reference" width="1040"></p>

<p align="center"><img src="../branding/diagrams/world-editor.svg" alt="World authoring lifecycle: Edit → Document → Save → Playtest" width="1040"></p>

<sub>The game adapter validates marker semantics and actual playability.</sub>

> Author a small world using the native editor candidate without putting game policy into the engine.

[Handbook home](./Home.md) · [Getting started](./Getting-Started.md) · [Architecture](./Architecture.md) · [Validation](./Validation.md)

---

<sub>STATUS: DEVELOPMENT CANDIDATE · Native visual and interaction acceptance is separate.</sub>

## What the editor owns

```mermaid
flowchart LR
    U["Hierarchy · inspector · viewport"] --> W["WorldDocument"]
    W --> J["WorldJson / saved .world.json"]
    W --> R["NovaCore renderer preview"]
    J --> A["Game map adapter"]
    A --> S["Game collision · spawn · presentation"]
```

The reusable world schema owns stable authored object IDs. Those IDs are not runtime ECS or GPU handles. Game adapters decide the meaning of markers and resolve assets.

## Build a graphical candidate

On Windows from the engine checkout, with Visual Studio, Vulkan SDK including glslc, and SDL3 available or fetchable:

```powershell
cmake --preset windows-msvc-debug -DNOVACORE_BUILD_WORLD_EDITOR=ON -DNOVACORE_REQUIRE_EDITOR_NATIVE=ON
cmake --build --preset windows-msvc-debug --target novacore_world_editor
.\build\windows-msvc-debug\Debug\novacore_world_editor.exe --save-as .\my-room.world.json
```

For an existing example, use `--map tools/world_editor/examples/room.world.json` plus an explicit new `--save-as` path. Use an isolated worktree/build if editing while other agents work. The [editor guide](https://github.com/YoungJibbit95/Novacore-Engine/blob/main/tools/world_editor/README.md) describes candidate branch pairing and acceptance.

## First map workflow

| Step | Action |
| :--- | :--- |
| 01 · Navigate | Hold right mouse in the viewport, look with mouse, fly with WASD and Q/E in the inspected main candidate. |
| 02 · Select | Release camera capture; left-click a box or its hierarchy row. |
| 03 · Edit | Add boxes, change position/half extents, toggle movement collision, use axis translation and snap. |
| 04 · Iterate | Undo, redo, duplicate or delete; numerical values support typed editing. |
| 05 · Save | Save or Save As to an authorized path; reopen to check stable IDs and transforms. |
| 06 · Playtest | Use Play Map only with the matching Nemisis adapter/executable, working directory and a saved compatible world. |

> [!NOTE]
> Space-hold navigation, configurable keybinds and further editor modularization are being developed separately. They are not presented as already merged features. Rotation, polished docked UI, resolved asset placement and large-world authoring are not certified by this candidate.

## World file example

```json
{
  "schemaVersion": 1,
  "id": "training-room",
  "objects": [
    {
      "id": "floor",
      "name": "Floor",
      "position": [0, -0.15, 1],
      "kind": "box",
      "halfExtents": [5, 0.15, 5],
      "blocksMovement": true
    },
    {
      "id": "spawn",
      "name": "Spawn",
      "position": [0, 0, -1],
      "kind": "marker",
      "markerType": "spawn"
    }
  ]
}
```

This illustrates the inspected v1 format; structural validity does not prove spawn clearance, asset resolution or playability. Use [the versioned room example](https://github.com/YoungJibbit95/Novacore-Engine/blob/main/tools/world_editor/examples/room.world.json) as the starting fixture.

## Modular tool organization

The current tool separates application orchestration, document/history, UI, viewport, platform, project-neutral playtest validation and contract tests into private modules under `tools/world_editor`. Camera selection and drawing reuse the public [CameraProjection API](https://github.com/YoungJibbit95/Novacore-Engine/blob/main/engine/include/novacore/render/CameraProjection.hpp). This is not a claim that the graphical acceptance checklist has been completed.

## Developer entry points

| Entry point | Ownership |
| :--- | :--- |
| [WorldDocument.hpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/main/engine/include/novacore/world/WorldDocument.hpp) | Schema, object data and box picking |
| [WorldJson.hpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/main/engine/include/novacore/world/WorldJson.hpp) | JSON serialization boundary |
| [tools/world_editor](https://github.com/YoungJibbit95/Novacore-Engine/tree/main/tools/world_editor) | Native editor application |
| [world_document_tests.cpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/main/tests/world_document_tests.cpp) · [world_json_tests.cpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/main/tests/world_json_tests.cpp) | Data contract tests |

## Acceptance checklist

- [ ] Actual Vulkan backend and readable scene, grid and panels.
- [ ] Camera capture/release, viewport picking, hierarchy selection, snapped translation and undo/redo.
- [ ] Save/open with cancel and unsaved-change behavior; stable identity after restart.
- [ ] Resize, minimize, focus and HiDPI alignment.
- [ ] Compatible game adapter launches the saved map without recompiling.
- [ ] Validation layers, physical-GPU visual review and real playtest.

The checklist is an acceptance target, not a completed test report. See [the editor's current acceptance notes](https://github.com/YoungJibbit95/Novacore-Engine/blob/main/tools/world_editor/README.md).

---

← [Engine architecture](./Architecture.md) · [Handbook home](./Home.md) · [Rendering](./Rendering.md) →
