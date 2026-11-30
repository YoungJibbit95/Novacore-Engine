# NovaCore visual authoring direction

Status: owner-requested product direction, proposed for review. "NovaCore
Studio" is a working title only. Extend the existing World Editor, preserve
novacore_world_editor, its CLI, launcher and completed document contracts.
This is not a feature completion claim or a replacement of release gates.

## Product objective

Evolve the World Editor into NovaCore's primary visual authoring and
presentation environment. Map construction remains the first production use
case. Over time the same workspace supports worlds, assets, materials,
lighting, reusable entities, animations, gameplay configuration and
player-facing UI. Creative composition of engine features is the goal,
not parity with a large commercial engine or a second runtime.

Nemisis is the first real consumer and acceptance project. Deliver actual
authoring-to-runtime use cases as small verified increments.

## Ownership and dependency contracts

- Follow AGENTS.md, MODULAR_ARCHITECTURE.md and 00_REPOSITORY_ARCHITECTURE.md.
  Preserve Nemisis -> NovaCore; runtime/server never depends on editor code.
- Editor-only panels, selection, gestures, commands/history and tools live in
  tools/world_editor. Preserve the app/document/input/viewport/ui/platform/
  project/tests boundaries from #44 and #48; add feature modules only for
  concrete responsibilities. Do not create empty scaffolding.
- Shared runtime contracts and data loaders belong to their owning engine
  subsystems. Use public APIs and stable typed data, not private renderer
  access or copied runtime algorithms.
- Nemisis owns movement/ability policy, weapons, game UI, objectives, spawn
  rules, assets, tuning and project validation. A narrow project-facing data
  contract may expose supported definitions to the editor; the generic tool
  must not import Nemisis implementation code.
- Runtime entity and GPU handles are not persistent authored IDs. Preserve
  standards-correct asset import, versioned documents and explicit migrations.
  Reject unsupported required data rather than silently discard it.
- Reuse context-safe input and undoable edit commands. Preview simulation is
  isolated from the authored state and must not silently overwrite it.
- Preserve deterministic fixed-tick gameplay, server authority, headless
  builds and resource lifetime contracts. Start with a bounded set of typed,
  implemented and validated components/behaviors. Do not allow arbitrary
  callbacks from untrusted scene/UI data. No speculative generic graph
  interpreter, dynamic plugin system, replacement ECS or engine rewrite.

## Intended workspaces (future capability, not implementation status)

| Workspace | Authoring responsibility | Integration |
| --- | --- | --- |
| World | Geometry, assets, prefabs, snapping, modular buildings, lighting and environment | World, asset, render, physics and project runtime loader |
| Assets / materials | Real cooked model browsing, material assignments, shared resources, collision previews | Existing glTF/GLB import, registry/streaming and renderer resource ownership |
| Presentation | Cameras, saved views, lighting comparison, camera paths, capture/export as supported | Actual render and camera APIs |
| Animation | Clip preview, sockets, blends, transitions and eventually typed state graphs | Existing animation runtime; game-owned event policy |
| Gameplay | Supported components, player presets, triggers, doors, movement and ability parameters | Existing ECS and fixed-tick systems; project-specific definitions and validation |
| UI | Layout, style, anchors, widgets, menus and semantic bindings with actual runtime preview | Evaluate existing UI geometry adapter and Nemisis RmlUi/FreeType integration |

These are workspaces in one tool, not six engines or mandatory separate
executables. Reuse the content browser, hierarchy, inspector, commands,
validation, shortcuts and playtest lifecycle when the use case warrants it.
Evaluate pinned, audited Dear ImGui docking and ImGuizmo for editor chrome.
Keep editor chrome separate from player-facing UI runtime.

## Delivery priorities

1. Finish the existing greybox release gates: modular editor #44, input #48,
   game #66/#69, independent review, physical GPU/manual acceptance and actual
   main-reachable paired engine pins. Do not duplicate renderer architecture
   work underway elsewhere.
2. Real map assets: one representative cooked GLB placed, transformed,
   saved/reopened, rendered and loaded by Nemisis with verified collision
   parity. Deliberately extend schema 1 with explicit versioning/migration.
   Then expand searchable asset browsing, prefab/resource reuse, multi-select,
   snapping, modular construction and an incrementally validated docked UI.
3. Presentation: expose actual supported materials, light parameters, cameras
   and environment settings from the same authored scene.
4. Reusable authored entities: prove a prefab/component contract with a real
   door or trigger, then expose supported game-owned movement presets and
   abilities through typed fields. Prove runtime/fixed-tick behavior first;
   no universal scripting language as a prerequisite.
5. UI authoring: prove one actual menu preview and runtime-loaded layout,
   preserving GameMenu/state ownership and validated semantic events. Then
   add reusable widgets, styles and responsive preview.
6. Animation: prove clip preview and a runtime-consumed state/blend
   definition, then extend typed graph editing and movement/ability integration
   using the existing animation runtime.

Parallel work is appropriate only for genuinely independent dependencies.
A usable map-building and presentation tool stays the highest priority.
Do not delay it for speculative abstractions or a broad feature checklist.

## Acceptance

Every authoring feature must establish author -> validate -> save -> reopen ->
actual runtime consume. Require data/transform parity, actionable diagnostics,
undo/redo where editing applies, focus/resource safety, graphics evidence and
deterministic/headless gameplay tests as applicable. Preserve previous maps
and releases. Publish scoped commits/PRs; exact-head CI, independent review,
engine-first integration and verified paired game pins remain mandatory.
Software Vulkan does not substitute for physical GPU/manual acceptance.

## Baseline and related contracts

NovaCore main 4e269cfad4d5d9129bad5cc09b74c8c5387a6c42; Nemisis main
46be595ea37f61154eccb38cecf7786b6e87be66 when recorded.
Editor #44/#48 and consumer #66/#69 are ongoing; this document changes
neither their pins nor their status.

See MODULAR_ARCHITECTURE.md, ../00_REPOSITORY_ARCHITECTURE.md,
../ui/UI_GEOMETRY_ADAPTER.md and Nemisis docs/01_GAMEPLAY_ARCHITECTURE.md,
docs/ui/UI_ROADMAP.md. The existing renderer UI geometry adapter and documented
RmlUi/FreeType showcase are relevant reuse points, not completed visual UI
authoring tools.

## Detailed studio production specification

See [Studio production plan](studio/STUDIO_PRODUCTION_PLAN.md) for the shared
workspace UX, Map Design, Skeleton & Animation, Item Rigging, First Person
Design, UI/gameplay authoring and concrete phased acceptance criteria.
