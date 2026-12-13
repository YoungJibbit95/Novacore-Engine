# NovaCore Studio · Welt und Level

[Gemeinsame Integration](../../README.md) · [NovaCore Engine](../../engine/README.md) · [Nemisis](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/README.md) · [NovaCore Studio](../README.md)

9 Aufgaben · [Reihenfolge](../../ORDER.md) · [NovaCore Engine](../../engine/tasks/WLD.md) · [Nemisis](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/WLD.md)

| Aufgabe | Nexus | Stufe | Direkte Voraussetzungen |
| --- | --- | ---: | ---: |
| [WLD-10 · WLD-P04h · World Outliner, Layers und Prefab-Overrides im bestehenden World Workspace integrieren](#stu-b48bda7c) | P1 · Offen | 29 | 3 |
| [WLD-10 · WLD-P05d · Beschleunigtes World Picking und Surface Placement integrieren](#stu-f1692402) | P1 · Offen | 34 | 2 |
| [WLD-10 · WLD-P03d · Byte-bounded Editor History, sichere Source Revision und Recovery ergänzen](#stu-1b36d65b) | P0 · Offen | 11 | 4 |
| [WLD-10 · WLD-P04i · Construction-, Workplane- und Prefab-Tools in World Studio erweitern](#stu-1489773a) | P1 · Offen | 30 | 4 |
| [WLD-10 · WLD-P06g · World Cell-, Cook- und Residency-Inspector in Diagnostics integrieren](#stu-2e7c0d73) | P1 · Offen | 36 | 3 |
| [WLD-10 · WLD-P08f · Terrain- und Foliage-Authoring als kleine validierte Slices integrieren](#stu-7146148c) | P1 · Offen | 37 | 4 |
| [WLD-10 · WLD-P08g · Environment-, Light- und Surface-Regions in bestehende World-Inspector-Panels integrieren](#stu-72c532ca) | P1 · Offen | 30 | 4 |
| [WLD-10 · WLD-P10a · Abgestufte World Validation und Preview Snapshot Playtest bereitstellen](#stu-1bc03887) | P0 · Offen | 13 | 5 |
| [WLD-12 · WLD-P10c · World Studio-to-Game-to-Server Roundtrip und Owner-Abnahme durchführen](#stu-f389b34c) | P0 · Offen | 41 | 10 |

<a name="stu-b48bda7c"></a>

## STU · P1 | WLD-10 · WLD-P04h · World Outliner, Layers und Prefab-Overrides im bestehenden World Workspace integrieren

**Offen** · Priorität `mid` · Stufe 29 · [03 · NovaCore Studio · Development-Liste](../reference/Entwicklung.md)

**Voraussetzungen**  [ENG · WLD-P04d · Persistente Prefab-Definitionen, lokale IDs und zulässige Overrides entwickeln](../../engine/tasks/WLD.md#eng-447f04cf) · [STU · World: geordnete Multi-Selection mit Gruppen-Undo](BASE.md#stu-abaf3bf8) · [STU · CORE-P10d · Entity Browser, Query Builder und Component Inspector in Studio integrieren](CORE.md#stu-ae3351ba)

**Direkte Folgeaufgaben**  [STU · WLD-P05d · Beschleunigtes World Picking und Surface Placement integrieren](#stu-f1692402) · [STU · WLD-P04i · Construction-, Workplane- und Prefab-Tools in World Studio erweitern](#stu-1489773a) · [STU · WLD-P08g · Environment-, Light- und Surface-Regions in bestehende World-Inspector-Panels integrieren](#stu-72c532ca) · [STU · STU-P05a · Gemeinsamen World-/Content-Authoring-Workflow als integrierten Slice abnehmen](STU.md#stu-927c54c5)

**Bestand / Quellcode:** EditorSession flat doc/selection; vorhandene Multi-Selection-/CORE-Inspector-Aufgaben; kein allgemeines hierarchy/prefab editor.

**Technische Umsetzung:**

- [ ] CORE reflection/property metadata und WLD authored hierarchy für virtualized outliner verwenden. <!-- d355ff98-c021-5084-a8dc-1b6474032d40 -->
- [ ] Layers visibility/lock/Runtime enablement klar unterscheiden; stable selection bei Reorder/Reopen. <!-- 7a3cf469-2d56-5358-b086-9c46aad708b8 -->
- [ ] Prefab Instance/Override/Reset/Unpack als kontrollierte Transaktionen anzeigen. <!-- d32fa961-cf66-511b-bb54-8bcbdd66e667 -->
- [ ] Multi-selection und grouped edits aus bestehendem Task erhalten; protected references respektieren. <!-- 0c1adef5-5ce1-568d-8aae-5417b4872951 -->
- [ ] 1k/10k objects, search/filter, valid reparent, undo/redo und save/reopen prüfen. <!-- 87f6c15a-fc45-5bc1-b2fa-98e29733543c -->

**Abnahme:** WLD-T05–09/T31; backendneutrale Editor-API, keine private ECS Store-Mutation.

**Abhängigkeiten:** ENG · P1 | WLD-03 · WLD-P04d · Persistente Prefab-Definitionen, lokale IDs und zulässige Overrides entwickeln; STU · P1 | World: geordnete Multi-Selection mit Gruppen-Undo; STU · P1 | CORE-10 · CORE-P10d · Entity Browser, Query Builder und Component Inspector in Studio integrieren

**Quellen (gepinnt):** [`tools/world_editor/document/EditorSession.hpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/document/EditorSession.hpp) · [`tools/world_editor/ui/EditorPanels.cpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/ui/EditorPanels.cpp) · [`tools/world_editor/ui/studio/StudioPanels.cpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/ui/studio/StudioPanels.cpp)

**Status:** geplant; keine Implementierung oder neue Abnahme. Audit 06.12.2026 · Engine `b1d639714f68d0d472e1cf8e9c56786522a390ef` · Game `2abcee7e51987c221c7bb60c9b6f2874d54ce116` · Game/UI-Consumer-Pin `4957f2de14a10a8a49c74bc18d77e3904e5375bf`. Vor Umsetzung erneut abgleichen.

**STU-Integration · 07.12.2026:** World Outliner/Hierarchy/Layers/Prefab Overrides nutzen gemeinsame Document Commands, stable Object IDs und selection.
Gemeinsame STU-Aufgabe: STU · P1 · STU-02 · STU-P02f · Typisierte Editor Commands und generische Transaktionen entwickeln (native ID `cbb189ab-e6c3-5d59-ad9a-ff70fe86265d`). Bestehender Fach-Scope und Status bleiben erhalten.

**Weitere Teilschritte**

- [ ] World Outliner/Hierarchy/Layers/Prefab Overrides nutzen gemeinsame Document Commands, stable Object IDs und selection. <!-- e63cc84d-df66-5826-9946-43190230758a -->

`b48bda7c-fd76-5839-9af4-5c2a789323ec` · `Novacore Studio` · `world-level` · `WLD-10` · `aaa-plan`
<!-- Nexus afd4f18b-7d81-5ee1-83d6-68cbde5e8ceb | 2026-12-06T13:18:24.828Z | 2026-12-07T09:36:04.950Z -->

<a name="stu-f1692402"></a>

## STU · P1 | WLD-10 · WLD-P05d · Beschleunigtes World Picking und Surface Placement integrieren

**Offen** · Priorität `mid` · Stufe 34 · [03 · NovaCore Studio · Development-Liste](../reference/Entwicklung.md)

**Voraussetzungen**  [ENG · WLD-P05b · Shared mesh-lokale BVH für exakte Editor-Queries evaluieren](../../engine/tasks/WLD.md#eng-21ba53a2) · [STU · WLD-P04h · World Outliner, Layers und Prefab-Overrides im bestehenden World Workspace integrieren](#stu-b48bda7c)

**Direkte Folgeaufgaben**  [STU · WLD-P10c · World Studio-to-Game-to-Server Roundtrip und Owner-Abnahme durchführen](#stu-f389b34c) · [STU · STU-P04e · Viewport Service mit unabhängiger Camera und gültiger Input-Revision integrieren](STU.md#stu-c35f0efd) · [STU · STU-P05a · Gemeinsamen World-/Content-Authoring-Workflow als integrierten Slice abnehmen](STU.md#stu-927c54c5)

**Bestand / Quellcode:** WorldMeshResources pickMeshSurface linear per object, meshRayHit exact ray-triangle; current grid/angle placement.

**Technische Umsetzung:**

- [ ] World instance index und shared mesh-local BVH nutzen, exact old path als Fallback. <!-- 73434f58-2360-543f-b40f-2495fe6cfdb8 -->
- [ ] Selected ID und geometry revision über resource reload/undo/reparent halten. <!-- 449b8175-ae0f-5e19-8a10-2ecfd76365f0 -->
- [ ] Surface normal, off-center bounds, nonuniform scale, nearest/tie policy in actual viewport prüfen. <!-- e1956faf-23cd-58f0-b425-1e60664794cd -->
- [ ] Query time und candidate/triangle tests für große Nysa-Layer und viele Props messen. <!-- dd2a0468-18ce-58a1-9127-762253fc581c -->
- [ ] Grid/surface placement, gizmos, protected layer selection und invalid resource handling regressionsprüfen. <!-- bfab77e6-2dbf-53f2-aac5-eda1a9738004 -->

**Abnahme:** WLD-T21/T34; gleiche genaue Auswahl, messbare P95/P99 erst nach Benchmark.

**Abhängigkeiten:** ENG · P1 | WLD-05 · WLD-P05b · Shared mesh-lokale BVH für exakte Editor-Queries evaluieren; STU · P1 | WLD-10 · WLD-P04h · World Outliner, Layers und Prefab-Overrides im bestehenden World Workspace integrieren

**Quellen (gepinnt):** [`tools/world_editor/viewport/MeshPicking.cpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/viewport/MeshPicking.cpp) · [`tools/world_editor/viewport/EditorViewport.cpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/viewport/EditorViewport.cpp) · [`tools/world_editor/assets/WorldMeshResources.cpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/assets/WorldMeshResources.cpp)

**Status:** geplant; keine Implementierung oder neue Abnahme. Audit 06.12.2026 · Engine `b1d639714f68d0d472e1cf8e9c56786522a390ef` · Game `2abcee7e51987c221c7bb60c9b6f2874d54ce116` · Game/UI-Consumer-Pin `4957f2de14a10a8a49c74bc18d77e3904e5375bf`. Vor Umsetzung erneut abgleichen.

**STU-Integration · 07.12.2026:** Beschleunigtes Picking muss dieselbe tatsächlich gezeigte Camera/ViewportRevision und exakten Referenzhit verwenden, DPI/resize testen.
Gemeinsame STU-Aufgabe: STU · P1 · STU-04 · STU-P04e · Viewport Service mit unabhängiger Camera und gültiger Input-Revision integrieren (native ID `c35f0efd-b080-5e1d-b9db-dc82f8889496`). Bestehender Fach-Scope und Status bleiben erhalten.

**Weitere Teilschritte**

- [ ] Beschleunigtes Picking muss dieselbe tatsächlich gezeigte Camera/ViewportRevision und exakten Referenzhit verwenden, DPI/resize testen. <!-- e9978031-5630-566c-aa3a-8b22bdfd701b -->

`f1692402-f9df-582d-ac33-bbcf05856c0a` · `Novacore Studio` · `world-level` · `WLD-10` · `aaa-plan`
<!-- Nexus 761311af-a2b5-5a72-a012-e4f9078e8cc2 | 2026-12-06T13:18:24.828Z | 2026-12-07T09:36:04.950Z -->

<a name="stu-1b36d65b"></a>

## STU · P0 | WLD-10 · WLD-P03d · Byte-bounded Editor History, sichere Source Revision und Recovery ergänzen

**Offen** · Priorität `high` · Stufe 11 · [03 · NovaCore Studio · Development-Liste](../reference/Entwicklung.md)

**Voraussetzungen**  [NEM · WLD-P03c · Persistente Nysa-Record-IDs und Promotion-Referenzen absichern](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/WLD.md#nem-d2ab168c) · [STU · World: geordnete Multi-Selection mit Gruppen-Undo](BASE.md#stu-abaf3bf8) · [ENG · CORE-P03a · Allgemeines readTextFile gegen Seek-/Größen-/Short-Read-Fehler härten](../../engine/tasks/CORE.md#eng-984fca49) · [ENG · CORE-P03e · ConfigRegistry Last Known Good und transaktionale Publication einführen](../../engine/tasks/CORE.md#eng-98b3b884)

**Direkte Folgeaufgaben**  [STU · WLD-P04i · Construction-, Workplane- und Prefab-Tools in World Studio erweitern](#stu-1489773a) · [STU · WLD-P08f · Terrain- und Foliage-Authoring als kleine validierte Slices integrieren](#stu-7146148c) · [STU · WLD-P10a · Abgestufte World Validation und Preview Snapshot Playtest bereitstellen](#stu-1bc03887) · [STU · STU-P02f · Typisierte Editor Commands und generische Transaktionen entwickeln](STU.md#stu-cbb189ab)

**Bestand / Quellcode:** EditorSession historyLimit=128 edits; index-based ObjectDelta; WorldFile saves via sibling staging dir+rename, dirty reload reject.

**Technische Umsetzung:**

- [ ] Payload byte budget, count limit und coalescing für große Edit batches definieren. <!-- c95bf467-bb46-5291-ba4a-5c4edac4ba58 -->
- [ ] Stable object identity/expected revision und transaction grouping, keine ungültige Vector index mutation. <!-- c22e9b24-ee22-5772-a5e9-1c00ef5f1a1b -->
- [ ] Externe Dateiänderung seit load erkennen; sichere Save As und conflict/last-known-good/recovery policy. <!-- 5bbbc666-a7b5-5435-b006-9e8014d92786 -->
- [ ] Native Windows/Linux replacement und interruption/permission/full-disk failure injection; source nie löschen. <!-- 7f4cb8e3-623f-56b8-a5f1-99f94e8fe8f8 -->
- [ ] No-op Save, grouped undo/redo, large batch und autosave candidate separat validieren. <!-- e61dc077-eeda-5920-b2b1-90c37ee81b51 -->

**Abnahme:** WLD-T05/T16/T18/T31/T36; alte History-/Save-Tests bleiben gültig.

**Abhängigkeiten:** NEM · P0 | WLD-02 · WLD-P03c · Persistente Nysa-Record-IDs und Promotion-Referenzen absichern; STU · P1 | World: geordnete Multi-Selection mit Gruppen-Undo; ENG · P0 | CORE-01 · CORE-P03a · Allgemeines readTextFile gegen Seek-/Größen-/Short-Read-Fehler härten; ENG · P0 | CORE-08 · CORE-P03e · ConfigRegistry Last Known Good und transaktionale Publication einführen

**Quellen (gepinnt):** [`tools/world_editor/document/EditorSession.cpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/document/EditorSession.cpp) · [`tools/world_editor/document/WorldFile.cpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/document/WorldFile.cpp) · [`tools/world_editor/tests/EditorContracts.cpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/tests/EditorContracts.cpp)

**Status:** geplant; keine Implementierung oder neue Abnahme. Audit 06.12.2026 · Engine `b1d639714f68d0d472e1cf8e9c56786522a390ef` · Game `2abcee7e51987c221c7bb60c9b6f2874d54ce116` · Game/UI-Consumer-Pin `4957f2de14a10a8a49c74bc18d77e3904e5375bf`. Vor Umsetzung erneut abgleichen.

**STU-Integration · 07.12.2026:** Kanonischer Save-/History-/Recovery-Owner; byte budget, external SourceRevision und SaveConflict auch für Grip/weitere Document Types als gemeinsamer Service.
Gemeinsame STU-Aufgabe: STU · P1 · STU-02 · STU-P02f · Typisierte Editor Commands und generische Transaktionen entwickeln (native ID `cbb189ab-e6c3-5d59-ad9a-ff70fe86265d`). Bestehender Fach-Scope und Status bleiben erhalten.

**Weitere Teilschritte**

- [ ] Kanonischer Save-/History-/Recovery-Owner; byte budget, external SourceRevision und SaveConflict auch für Grip/weitere Document Types als gemeinsamer Service. <!-- fa572824-4f4b-5beb-b4d3-d7b5c8048517 -->

`1b36d65b-0480-5197-8c12-0ca3ee5ece00` · `Novacore Studio` · `world-level` · `WLD-10` · `aaa-plan`
<!-- Nexus 52e88fd5-c57d-5817-9900-f8a261c7dd64 | 2026-12-06T13:18:24.828Z | 2026-12-07T09:36:04.950Z -->

<a name="stu-1489773a"></a>

## STU · P1 | WLD-10 · WLD-P04i · Construction-, Workplane- und Prefab-Tools in World Studio erweitern

**Offen** · Priorität `mid` · Stufe 30 · [03 · NovaCore Studio · Development-Liste](../reference/Entwicklung.md)

**Voraussetzungen**  [ENG · WLD-P04e · Parametrische Construction Definitions aus Room-/Wall-Tools ableiten](../../engine/tasks/WLD.md#eng-0442e934) · [STU · WLD-P03d · Byte-bounded Editor History, sichere Source Revision und Recovery ergänzen](#stu-1b36d65b) · [STU · WLD-P04h · World Outliner, Layers und Prefab-Overrides im bestehenden World Workspace integrieren](#stu-b48bda7c) · [STU · PHY-P10b · Physics Inspector, Collision Authoring und Debug Draw in vorhandene Views integrieren](PHY.md#stu-f1c84b48)

**Direkte Folgeaufgaben**  [STU · WLD-P10c · World Studio-to-Game-to-Server Roundtrip und Owner-Abnahme durchführen](#stu-f389b34c) · [STU · STU-P05a · Gemeinsamen World-/Content-Authoring-Workflow als integrierten Slice abnehmen](STU.md#stu-927c54c5)

**Bestand / Quellcode:** Wall/Room auf y0, vorhandene atomare appendObjects, snap .25m/15°.

**Technische Umsetzung:**

- [ ] Bestehende Wall/Room Tools auf parametrische Source und prefab instance mapping umstellen. <!-- 0103eefc-c86d-5d1d-9033-3cb3e1f95c88 -->
- [ ] Workplane/Floor/Ramp/Stair/Array nur unterstützte Profile, preview und validation feedback. <!-- bbb95d4b-bcf6-5842-9886-6e4870bc2f02 -->
- [ ] Room dimensions/openings/material parameters mit actual generated geometry und collision preview zeigen. <!-- 1ef3740b-3017-5f1e-979a-8409a321b1b2 -->
- [ ] Commit/Cancel, selection, multi-object undo, identity retention und Save/Reopen prüfen. <!-- 773cec01-0b13-5056-bebc-6d907fb931f4 -->
- [ ] Actual KCC clearance und door fixture über bestehenden PHY inspector/consumer abnehmen. <!-- 946474c2-0a57-58f7-bf4f-748dd3302d3a -->

**Abnahme:** WLD-T11/T31/T34; kein rein kosmetischer Construction Tool-Ersatz.

**Abhängigkeiten:** ENG · P1 | WLD-03 · WLD-P04e · Parametrische Construction Definitions aus Room-/Wall-Tools ableiten; STU · P0 | WLD-10 · WLD-P03d · Byte-bounded Editor History, sichere Source Revision und Recovery ergänzen; STU · P1 | WLD-10 · WLD-P04h · World Outliner, Layers und Prefab-Overrides im bestehenden World Workspace integrieren; STU · P1 | PHY-10 · PHY-P10b · Physics Inspector, Collision Authoring und Debug Draw in vorhandene Views integrieren

**Quellen (gepinnt):** [`tools/world_editor/construction/WallTool.cpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/construction/WallTool.cpp) · [`tools/world_editor/construction/RoomTool.cpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/construction/RoomTool.cpp) · [`tools/world_editor/tests/EditorContracts.cpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/tests/EditorContracts.cpp)

**Status:** geplant; keine Implementierung oder neue Abnahme. Audit 06.12.2026 · Engine `b1d639714f68d0d472e1cf8e9c56786522a390ef` · Game `2abcee7e51987c221c7bb60c9b6f2874d54ce116` · Game/UI-Consumer-Pin `4957f2de14a10a8a49c74bc18d77e3904e5375bf`. Vor Umsetzung erneut abgleichen.

**STU-Integration · 07.12.2026:** Room/Wall/Workplane-Tools in gemeinsame Gesture/Transaction UI einbinden; Preview ohne Source Mutation, atomic grouped undo und real collider roundtrip.
Gemeinsame STU-Aufgabe: STU · P1 · STU-06 · STU-P05a · Gemeinsamen World-/Content-Authoring-Workflow als integrierten Slice abnehmen (native ID `927c54c5-1aa8-52dc-a8d8-b4da116d419f`). Bestehender Fach-Scope und Status bleiben erhalten.

**Weitere Teilschritte**

- [ ] Room/Wall/Workplane-Tools in gemeinsame Gesture/Transaction UI einbinden; Preview ohne Source Mutation, atomic grouped undo und real collider roundtrip. <!-- d045623a-a372-5394-9f41-0442333bf0a8 -->

`1489773a-67e7-561c-9493-fe7b66e772fd` · `Novacore Studio` · `world-level` · `WLD-10` · `aaa-plan`
<!-- Nexus 83fef0a0-f1d4-5ad7-9b6c-9ba45dc5073c | 2026-12-06T13:18:24.828Z | 2026-12-07T09:36:04.950Z -->

<a name="stu-2e7c0d73"></a>

## STU · P1 | WLD-10 · WLD-P06g · World Cell-, Cook- und Residency-Inspector in Diagnostics integrieren

**Offen** · Priorität `mid` · Stufe 36 · [03 · NovaCore Studio · Development-Liste](../reference/Entwicklung.md)

**Voraussetzungen**  [ENG · WLD-P06d · Cell Residency und gemeinsame Asset-Leases über World-Lifecycle organisieren](../../engine/tasks/WLD.md#eng-05094b47) · [STU · Asset Inspector, Dependency Viewer und Thumbnail-Cache ausbauen](AST.md#stu-7e7de28b) · [STU · CORE-P10e · Memory Inspector, Job Timeline und System Graph in Diagnostics integrieren](CORE.md#stu-5efcc7e3)

**Direkte Folgeaufgaben**  [STU · WLD-P10c · World Studio-to-Game-to-Server Roundtrip und Owner-Abnahme durchführen](#stu-f389b34c) · [STU · AUD-P10d · Acoustic Region-, Emitter- und Room-Authoring in World Workspace integrieren](AUD.md#stu-b3a7c3d8)

**Bestand / Quellcode:** Current editor revision refresh, 256 resource keys; keine allgemeine World Cell Ansicht.

**Technische Umsetzung:**

- [ ] Cell overlay mit bounds/owner/overlap/source revision und tatsächlichem state. <!-- c7931371-61cc-5742-98e6-0720f68feba6 -->
- [ ] Asset Dependency Viewer aus AST und RND actual resident bytes/queue status integrieren. <!-- a85d75b0-cafb-5bdd-95c4-aee56c9cfb44 -->
- [ ] Cook Candidate report, dirty cells, cache hits, validation errors und stale results sichtbar machen. <!-- 7f02e999-2d4c-5e12-806c-eec018a2e4b5 -->
- [ ] Gameplay pinned closure getrennt von visual residency anzeigen; keine fiktiven Metriken. <!-- f2647817-9766-5999-b4b0-e7301f7afd63 -->
- [ ] Nysa cell route, cancellation/pressure, reload und source save über echte Daten prüfen. <!-- cfc99886-4aa1-5a37-938d-0f1bcb08f2da -->

**Abnahme:** WLD-T19/T22–24/T34; visual overlay entspricht tatsächlichem Cell State.

**Abhängigkeiten:** ENG · P1 | WLD-06 · WLD-P06d · Cell Residency und gemeinsame Asset-Leases über World-Lifecycle organisieren; STU · P1 | AST-09 · Asset Inspector, Dependency Viewer und Thumbnail-Cache ausbauen; STU · P1 | CORE-10 · CORE-P10e · Memory Inspector, Job Timeline und System Graph in Diagnostics integrieren

**Quellen (gepinnt):** [`tools/world_editor/assets/WorldMeshResources.cpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/assets/WorldMeshResources.cpp) · [`tools/world_editor/workspaces/diagnostics/DiagnosticsWorkspace.cpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/workspaces/diagnostics/DiagnosticsWorkspace.cpp) · [`engine/include/novacore/assets/AssetStreamer.hpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/include/novacore/assets/AssetStreamer.hpp)

**Status:** geplant; keine Implementierung oder neue Abnahme. Audit 06.12.2026 · Engine `b1d639714f68d0d472e1cf8e9c56786522a390ef` · Game `2abcee7e51987c221c7bb60c9b6f2874d54ce116` · Game/UI-Consumer-Pin `4957f2de14a10a8a49c74bc18d77e3904e5375bf`. Vor Umsetzung erneut abgleichen.

**AUD-Integration (06.12.2026; offen):** Audio Asset-/Probe-Residency und Emitter Counts im World Cell Inspector anzeigen.
Kanonische Audio-Consumer: STU · P1 | AUD-11 · AUD-P10d · Acoustic Region-, Emitter- und Room-Authoring in World Workspace integrieren (Task b3a7c3d8-5279-524a-899b-55f806e5ddf2). Bestehende fachliche Ownership und Status unverändert; dies ist keine zusätzliche harte Voraussetzung für frühere Teilabnahmen.

**STU-Integration · 07.12.2026:** Cell/Cook/Residency Status in gemeinsamer Diagnostics Capture mit WorldRevision/actual result; kein Mock Fortschritt.
Gemeinsame STU-Aufgabe: STU · P1 · STU-10 · STU-P09a · Workspace-unabhängigen Diagnostics Capture und Source-Identität integrieren (native ID `fc29c453-9325-56dc-9186-fb07b9619899`). Bestehender Fach-Scope und Status bleiben erhalten.

**Weitere Teilschritte**

- [ ] AUD-Integration: Audio Asset-/Probe-Residency und Emitter Counts im World Cell Inspector anzeigen. <!-- 9922a1e8-7ef3-5673-b1e1-b0e409a8068b -->
- [ ] Cell/Cook/Residency Status in gemeinsamer Diagnostics Capture mit WorldRevision/actual result; kein Mock Fortschritt. <!-- e92b4a2d-edf0-5655-81bd-1ba4935f9b48 -->

`2e7c0d73-7969-5a83-81fe-01a8997ca90d` · `Novacore Studio` · `world-level` · `WLD-10` · `aaa-plan`
<!-- Nexus bd2f5d35-d3ce-5e7e-b806-2d35728ecdea | 2026-12-06T13:18:24.828Z | 2026-12-07T09:36:04.950Z -->

<a name="stu-7146148c"></a>

## STU · P1 | WLD-10 · WLD-P08f · Terrain- und Foliage-Authoring als kleine validierte Slices integrieren

**Offen** · Priorität `mid` · Stufe 37 · [03 · NovaCore Studio · Development-Liste](../reference/Entwicklung.md)

**Voraussetzungen**  [ENG · WLD-P08a · Terrain Tile Source, Material Layers und Seam-Verträge definieren](../../engine/tasks/WLD.md#eng-0794215b) · [ENG · WLD-P08b · Deterministische Foliage Species, Placement Masks und Cell Records definieren](../../engine/tasks/WLD.md#eng-aa55528e) · [STU · WLD-P03d · Byte-bounded Editor History, sichere Source Revision und Recovery ergänzen](#stu-1b36d65b) · [STU · PHY-P10b · Physics Inspector, Collision Authoring und Debug Draw in vorhandene Views integrieren](PHY.md#stu-f1c84b48)

**Direkte Folgeaufgaben**  [STU · WLD-P10c · World Studio-to-Game-to-Server Roundtrip und Owner-Abnahme durchführen](#stu-f389b34c)

**Bestand / Quellcode:** Nysa Terrain/Biome offline Python; kein allgemeines Heightfield-/Foliage-Tool im geprüften Editor.

**Technische Umsetzung:**

- [ ] Kleine TerrainTile-Preview mit raise/lower/smooth/flatten/slope und kontrollierter height range. <!-- 80c9e54f-c24b-532d-bc79-7862ded51dee -->
- [ ] Material/hole/foliage masks und deterministic seed/density/species/exclusion controls. <!-- c0922d24-3c8a-5c9c-a14c-1629d0ed2ab4 -->
- [ ] Shared tile edge edit und incremental cook; undo/redo und stable tile IDs. <!-- 12e3cd93-1867-5ab3-a6d0-b6d65930bd7e -->
- [ ] Tatsächlich erzeugte Collision und visual LODs im bestehenden PHY/RND Inspector anzeigen. <!-- a6eb27e4-15a0-5726-a3fc-ae8efe38eaf6 -->
- [ ] Kleine tile fixture und Nysa shelf/vegetation working copy save/cook/playtest prüfen. <!-- 5567a9e6-844b-51ad-a4b0-7f052d88f3cb -->

**Abnahme:** WLD-T29–31/T34; kein vollständiger Landschaftseditor ohne Runtime-Consumer.

**Abhängigkeiten:** ENG · P1 | WLD-08 · WLD-P08a · Terrain Tile Source, Material Layers und Seam-Verträge definieren; ENG · P1 | WLD-08 · WLD-P08b · Deterministische Foliage Species, Placement Masks und Cell Records definieren; STU · P0 | WLD-10 · WLD-P03d · Byte-bounded Editor History, sichere Source Revision und Recovery ergänzen; STU · P1 | PHY-10 · PHY-P10b · Physics Inspector, Collision Authoring und Debug Draw in vorhandene Views integrieren

**Quellen (gepinnt):** [`tools/assets/lore_maps/nysa_terrain.py`](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/tools/assets/lore_maps/nysa_terrain.py) · [`tools/assets/lore_maps/nysa_biome.py`](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/tools/assets/lore_maps/nysa_biome.py) · [`tools/world_editor/document/EditorSession.hpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/document/EditorSession.hpp)

**Status:** geplant; keine Implementierung oder neue Abnahme. Audit 06.12.2026 · Engine `b1d639714f68d0d472e1cf8e9c56786522a390ef` · Game `2abcee7e51987c221c7bb60c9b6f2874d54ce116` · Game/UI-Consumer-Pin `4957f2de14a10a8a49c74bc18d77e3904e5375bf`. Vor Umsetzung erneut abgleichen.

**STU-Integration · 07.12.2026:** Terrain/Foliage Editing über gemeinsame DocumentTransactions und echte WLD/PHY/RND validation; große History payload budgetieren.
Gemeinsame STU-Aufgabe: STU · P1 · STU-06 · STU-P05a · Gemeinsamen World-/Content-Authoring-Workflow als integrierten Slice abnehmen (native ID `927c54c5-1aa8-52dc-a8d8-b4da116d419f`). Bestehender Fach-Scope und Status bleiben erhalten.

**Weitere Teilschritte**

- [ ] Terrain/Foliage Editing über gemeinsame DocumentTransactions und echte WLD/PHY/RND validation; große History payload budgetieren. <!-- 0cfb0aa3-98bf-528f-a427-340dea799d51 -->

`7146148c-ee4b-534c-b8cf-b095a73cf123` · `Novacore Studio` · `world-level` · `WLD-10` · `aaa-plan`
<!-- Nexus 55721231-6372-5298-8407-8d8b36094efd | 2026-12-06T13:18:24.828Z | 2026-12-07T09:36:04.950Z -->

<a name="stu-72c532ca"></a>

## STU · P1 | WLD-10 · WLD-P08g · Environment-, Light- und Surface-Regions in bestehende World-Inspector-Panels integrieren

**Offen** · Priorität `mid` · Stufe 30 · [03 · NovaCore Studio · Development-Liste](../reference/Entwicklung.md)

**Voraussetzungen**  [ENG · WLD-P08c · Typed Environment-, Light- und Surface-Regionen als World-Verträge entwickeln](../../engine/tasks/WLD.md#eng-f81f8311) · [STU · WLD-P04h · World Outliner, Layers und Prefab-Overrides im bestehenden World Workspace integrieren](#stu-b48bda7c) · [STU · Renderer-Diagnostik und Authoring in bestehende Studio-Views integrieren](RND.md#stu-e064ae8e) · [STU · Trennwand-Modellierung als Slice](BASE.md#stu-a8d765bf)

**Direkte Folgeaufgaben**  [STU · WLD-P10c · World Studio-to-Game-to-Server Roundtrip und Owner-Abnahme durchführen](#stu-f389b34c) · [STU · AUD-P10d · Acoustic Region-, Emitter- und Room-Authoring in World Workspace integrieren](AUD.md#stu-b3a7c3d8)

**Bestand / Quellcode:** Native Nysa Light Marker nur position edit; Prototype Profiles in game; existing shading/surface UI.

**Technische Umsetzung:**

- [ ] Typed EnvironmentProfile und light properties über Reflection editieren; baked layers als read-only zeigen. <!-- 2d09cc11-d3ab-5fe4-9b67-0a3454f64b95 -->
- [ ] Visual material/surface type, fog/light/water/FX/audio region refs unterscheiden. <!-- 27081b3c-3b6e-51dc-854b-dd61aa0c97fd -->
- [ ] Day/night preview mit shared runtime renderer und realen values; kein eigener shader. <!-- 4748cf88-8ceb-5dc1-98c4-f4cfe8f6300a -->
- [ ] Invalid asset/unsupported gameplay parameter vor publication melden; source revision und undo/redo. <!-- c35f34eb-24ef-52cd-82f3-c1a1751ae1da -->
- [ ] Nysa environment profile und local light roundtrip gegen actual Game consumer prüfen. <!-- 4897d42a-c6a9-5d3d-8981-dfa5d9094a3c -->

**Abnahme:** WLD-T32/T34; Änderungen wirken über tatsächlich konsumierte Definitions.

**Abhängigkeiten:** ENG · P1 | WLD-08 · WLD-P08c · Typed Environment-, Light- und Surface-Regionen als World-Verträge entwickeln; STU · P1 | WLD-10 · WLD-P04h · World Outliner, Layers und Prefab-Overrides im bestehenden World Workspace integrieren; STU · P2 | RND-08 · Renderer-Diagnostik und Authoring in bestehende Studio-Views integrieren; STU · Entscheidung | Trennwand-Modellierung als Slice

**Quellen (gepinnt):** [`tools/world_editor/ui/studio/StudioShading.cpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/ui/studio/StudioShading.cpp) · [`game/src/dev/DevRangeRenderScene.cpp`](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/dev/DevRangeRenderScene.cpp) · [`game/src/world/NysaEditorMap.cpp`](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/world/NysaEditorMap.cpp)

**Status:** geplant; keine Implementierung oder neue Abnahme. Audit 06.12.2026 · Engine `b1d639714f68d0d472e1cf8e9c56786522a390ef` · Game `2abcee7e51987c221c7bb60c9b6f2874d54ce116` · Game/UI-Consumer-Pin `4957f2de14a10a8a49c74bc18d77e3904e5375bf`. Vor Umsetzung erneut abgleichen.

**AUD-Integration (06.12.2026; offen):** Acoustic Regions, Emitter und Room Profile im vorhandenen Environment-/World-Inspector authoren.
Kanonische Audio-Consumer: STU · P1 | AUD-11 · AUD-P10d · Acoustic Region-, Emitter- und Room-Authoring in World Workspace integrieren (Task b3a7c3d8-5279-524a-899b-55f806e5ddf2). Bestehende fachliche Ownership und Status unverändert; dies ist keine zusätzliche harte Voraussetzung für frühere Teilabnahmen.

**STU-Integration · 07.12.2026:** Environment/Light/Surface authoring nutzt gemeinsame Property schema und persistente Profile, getrennt von Preview-only Shading.
Gemeinsame STU-Aufgabe: STU · P1 · STU-09 · STU-P08a · Persistenten parameterbasierten Material-Instance-Editor integrieren (native ID `ecd7e21b-2e7a-55f7-b705-f2aa186ed95e`). Bestehender Fach-Scope und Status bleiben erhalten.

**Weitere Teilschritte**

- [ ] AUD-Integration: Acoustic Regions, Emitter und Room Profile im vorhandenen Environment-/World-Inspector authoren. <!-- 1b65ddb1-a5bb-50a6-8257-9f0f0fb746fe -->
- [ ] Environment/Light/Surface authoring nutzt gemeinsame Property schema und persistente Profile, getrennt von Preview-only Shading. <!-- 877e8f1b-a962-5b64-9393-727a498a49b7 -->

`72c532ca-b39a-5e1e-b93e-2cdcafeb0cc6` · `Novacore Studio` · `world-level` · `WLD-10` · `aaa-plan`
<!-- Nexus 5ba05a73-2820-5854-b5ca-63253d50a154 | 2026-12-06T13:18:24.828Z | 2026-12-07T09:36:04.950Z -->

<a name="stu-1bc03887"></a>

## STU · P0 | WLD-10 · WLD-P10a · Abgestufte World Validation und Preview Snapshot Playtest bereitstellen

**Offen** · Priorität `high` · Stufe 13 · [03 · NovaCore Studio · Development-Liste](../reference/Entwicklung.md)

**Voraussetzungen**  [ENG · WLD-P04c · World-Settings und per-Consumer Validation Profiles kompilieren](../../engine/tasks/WLD.md#eng-8aec5e1e) · [STU · WLD-P03d · Byte-bounded Editor History, sichere Source Revision und Recovery ergänzen](#stu-1b36d65b) · [NEM · WLD-P02d · Lokalen Playtest als abgestufte World-Validation organisieren](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/WLD.md#nem-5194d91a) · [NEM · Nysa-3 Authoring-Roundtrip am Consumer prüfen](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/BASE.md#nem-49af50ae) · [STU · #128 Mesh-Box-Kollision am Kandidaten prüfen](BASE.md#stu-a7d8fd76)

**Direkte Folgeaufgaben**  [STU · WLD-P10c · World Studio-to-Game-to-Server Roundtrip und Owner-Abnahme durchführen](#stu-f389b34c) · [STU · AUD-P10d · Acoustic Region-, Emitter- und Room-Authoring in World Workspace integrieren](AUD.md#stu-b3a7c3d8) · [STU · STU-P05a · Gemeinsamen World-/Content-Authoring-Workflow als integrierten Slice abnehmen](STU.md#stu-927c54c5) · [NEM · STU-P02g · Game Playtest Admission mit Build-/World-/Manifest-Handshake absichern](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/STU.md#nem-9704e6a4) · [STU · STU-P10a · Versionierte Playtest Sessions und Preview-Snapshot Consumer organisieren](STU.md#stu-aea6faca)

**Bestand / Quellcode:** preparePlaytest fordert savedMap und !dirty, valid exe/files. Native roundtrip 04.12.2026 failed before construction. Ursache nicht belegt.

**Technische Umsetzung:**

- [ ] Vorhandenen native CI-Fehler im exakten gepaarten Build reproduzieren und Logs/exit reason sichern, keine erfundene Ursache. <!-- 02e8b351-36ea-5230-9965-2cd636d5762c -->
- [ ] Saved/structural/assets/local/multiplayer/release statuses aus tatsächlichem validation report darstellen. <!-- 0633ae48-cac7-5d86-9ab0-d57acd9a07a0 -->
- [ ] Saved Map und temporären validierten Preview Snapshot als getrennte modes, source unverändert. <!-- da691405-ef65-5cc8-bb06-80dfc00ca9a4 -->
- [ ] Echte CPU check-map/consumer load, Cook Closure, spawn/physics checks und process lifecycle prüfen. <!-- e3ae0453-564d-5cbd-8e76-04996c6290de -->
- [ ] Save/Reopen/Play, invalid candidate, failure recovery und actual native/Vulkan/Owner gates getrennt erfassen. <!-- 80c02af1-53f8-555b-a1cb-519cb82766f3 -->

**Abnahme:** WLD-T13/T16/T34; vorhandene #128- und native roundtrip tasks nicht ersetzen.

**Abhängigkeiten:** ENG · P1 | WLD-02 · WLD-P04c · World-Settings und per-Consumer Validation Profiles kompilieren; STU · P0 | WLD-10 · WLD-P03d · Byte-bounded Editor History, sichere Source Revision und Recovery ergänzen; NEM · P0 | WLD-01 · WLD-P02d · Lokalen Playtest als abgestufte World-Validation organisieren; NEM · P1 | Nysa-3 Authoring-Roundtrip am Consumer prüfen; STU · P0 | #128 Mesh-Box-Kollision am Kandidaten prüfen

**Quellen (gepinnt):** [`tools/world_editor/project/PlaytestLaunch.cpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/project/PlaytestLaunch.cpp) · [`tools/world_editor/document/WorldFile.cpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/document/WorldFile.cpp) · [`docs/NOVACORE_STUDIO_LAUNCHER.md`](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/docs/NOVACORE_STUDIO_LAUNCHER.md)

**Status:** geplant; keine Implementierung oder neue Abnahme. Audit 06.12.2026 · Engine `b1d639714f68d0d472e1cf8e9c56786522a390ef` · Game `2abcee7e51987c221c7bb60c9b6f2874d54ce116` · Game/UI-Consumer-Pin `4957f2de14a10a8a49c74bc18d77e3904e5375bf`. Vor Umsetzung erneut abgleichen.

**AUD-Integration (06.12.2026; offen):** Audio Definition/Revision und sichere Preview Scope in abgestufte World Validation aufnehmen.
Kanonische Audio-Consumer: STU · P1 | AUD-11 · AUD-P10d · Acoustic Region-, Emitter- und Room-Authoring in World Workspace integrieren (Task b3a7c3d8-5279-524a-899b-55f806e5ddf2). Bestehende fachliche Ownership und Status unverändert; dies ist keine zusätzliche harte Voraussetzung für frühere Teilabnahmen.

**STU-Integration · 07.12.2026:** Preview Snapshot als validierte immutable Playtest Revision mit Build/Manifest handshake, kein normales Source Save nötig und kein versteckter overwrite.
Gemeinsame STU-Aufgabe: STU · P1 · STU-11 · STU-P10a · Versionierte Playtest Sessions und Preview-Snapshot Consumer organisieren (native ID `aea6faca-c61b-5e08-a2e5-fa37bf2ee30f`). Bestehender Fach-Scope und Status bleiben erhalten.

**Weitere Teilschritte**

- [ ] AUD-Integration: Audio Definition/Revision und sichere Preview Scope in abgestufte World Validation aufnehmen. <!-- 64bcc40b-cebb-56f3-93f1-96ddf315ebda -->
- [ ] Preview Snapshot als validierte immutable Playtest Revision mit Build/Manifest handshake, kein normales Source Save nötig und kein versteckter overwrite. <!-- 13f5fae9-56c1-555c-aa6b-cf97f3fc55b9 -->

`1bc03887-3b00-5994-b8cc-41c11eee0ad6` · `Novacore Studio` · `world-level` · `WLD-10` · `aaa-plan`
<!-- Nexus a379c6aa-99dc-58ae-aa00-012549b3fea6 | 2026-12-06T13:18:24.828Z | 2026-12-07T09:36:04.950Z -->

<a name="stu-f389b34c"></a>

## STU · P0 | WLD-12 · WLD-P10c · World Studio-to-Game-to-Server Roundtrip und Owner-Abnahme durchführen

**Offen** · Priorität `high` · Stufe 41 · [03 · NovaCore Studio · Development-Liste](../reference/Entwicklung.md)

**Voraussetzungen**  [STU · WLD-P10a · Abgestufte World Validation und Preview Snapshot Playtest bereitstellen](#stu-1bc03887) · [STU · WLD-P04i · Construction-, Workplane- und Prefab-Tools in World Studio erweitern](#stu-1489773a) · [STU · WLD-P05d · Beschleunigtes World Picking und Surface Placement integrieren](#stu-f1692402) · [STU · WLD-P06g · World Cell-, Cook- und Residency-Inspector in Diagnostics integrieren](#stu-2e7c0d73) · [STU · WLD-P08f · Terrain- und Foliage-Authoring als kleine validierte Slices integrieren](#stu-7146148c) · [STU · WLD-P08g · Environment-, Light- und Surface-Regions in bestehende World-Inspector-Panels integrieren](#stu-72c532ca) · [NEM · WLD-P10b · Nemisis World- und 6v6-Consumer-Acceptance abnehmen](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/WLD.md#nem-8903ddff) · [STU · Native Owner-/HiDPI-Abnahme durchführen](BASE.md#stu-01348655) · [STU · CORE-P10h · Core-/ECS-Inspector und Studio-to-Game-to-Headless-Roundtrip abnehmen](CORE.md#stu-e6c1caa3) · [STU · STU-P01b · SDL-/X11-Startup-Abbruch des nativen Construction-Gates diagnostizieren](STU.md#stu-a1b082a7)

**Direkte Folgeaufgaben**  [STU · AUD-P10g · Audio Studio-to-Game-Roundtrip und native Owner-Abnahme durchführen](AUD.md#stu-9c036666) · [STU · STU-P05a · Gemeinsamen World-/Content-Authoring-Workflow als integrierten Slice abnehmen](STU.md#stu-927c54c5) · [STU · STU-P10e · Gemeinsame Studio Production Acceptance über tatsächliche Workflows durchführen](STU.md#stu-6b57d20b)

**Bestand / Quellcode:** Native Studio CI failed before construction; CPU editor fixtures pass. Existing Owner/HiDPI and roundtrip tasks canonical.

**Technische Umsetzung:**

- [ ] Native CI failure mit bestehenden Workflow-/Launcher-Tests beheben oder Blocker belegen; no false green. <!-- 17810c32-ab07-5721-9b13-7843539fc04d -->
- [ ] Create/Edit Prefab, hierarchy, material, collision, room, terrain and typed marker; undo/redo, source conflict, Save/Reopen. <!-- 112b8dcf-3514-5b02-a3f7-5161707254c7 -->
- [ ] Cook exact source revision und launch actual local/Headless consumer via existing adapters; verify IDs/shape/manifest. <!-- 1bd1974e-2ff6-5347-a99d-ad7cad256315 -->
- [ ] Cell/picking/validation diagnostics mit real data und map switch/pressure prüfen. <!-- c877f1d6-1322-537c-8bf1-5241c662db45 -->
- [ ] Native Windows/Linux/physical GPU/HiDPI/focus/owner review separat dokumentieren. <!-- 9564ebd3-1d11-5006-8558-8a3e45130ead -->

**Abnahme:** WLD-T31–36; keine Desktop- oder Hardware-Abnahme aus statischer Prüfung ableiten.

**Abhängigkeiten:** STU · P0 | WLD-10 · WLD-P10a · Abgestufte World Validation und Preview Snapshot Playtest bereitstellen; STU · P1 | WLD-10 · WLD-P04i · Construction-, Workplane- und Prefab-Tools in World Studio erweitern; STU · P1 | WLD-10 · WLD-P05d · Beschleunigtes World Picking und Surface Placement integrieren; STU · P1 | WLD-10 · WLD-P06g · World Cell-, Cook- und Residency-Inspector in Diagnostics integrieren; STU · P1 | WLD-10 · WLD-P08f · Terrain- und Foliage-Authoring als kleine validierte Slices integrieren; STU · P1 | WLD-10 · WLD-P08g · Environment-, Light- und Surface-Regions in bestehende World-Inspector-Panels integrieren; NEM · P0 | WLD-12 · WLD-P10b · Nemisis World- und 6v6-Consumer-Acceptance abnehmen; STU · P0 | Native Owner-/HiDPI-Abnahme durchführen; STU · P1 | CORE-12 · CORE-P10h · Core-/ECS-Inspector und Studio-to-Game-to-Headless-Roundtrip abnehmen

**Quellen (gepinnt):** [`tools/world_editor/tests/EditorContracts.cpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/tests/EditorContracts.cpp) · [`tests/nysa_editor_map_tests.cpp`](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/tests/nysa_editor_map_tests.cpp) · [`docs/NOVACORE_STUDIO_LAUNCHER.md`](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/docs/NOVACORE_STUDIO_LAUNCHER.md)

**Status:** geplant; keine Implementierung oder neue Abnahme. Audit 06.12.2026 · Engine `b1d639714f68d0d472e1cf8e9c56786522a390ef` · Game `2abcee7e51987c221c7bb60c9b6f2874d54ce116` · Game/UI-Consumer-Pin `4957f2de14a10a8a49c74bc18d77e3904e5375bf`. Vor Umsetzung erneut abgleichen.

**AUD-Integration (06.12.2026; offen):** Studio Audio Roundtrip mit tatsächlich konsumierter Sound Definition prüfen; native UI-Abnahme nicht aus CPU-CI ableiten.
Kanonische Audio-Consumer: STU · P0 | AUD-12 · AUD-P10g · Audio Studio-to-Game-Roundtrip und native Owner-Abnahme durchführen (Task 9c036666-faaa-5f28-a306-4bba3883f090). Bestehende fachliche Ownership und Status unverändert; dies ist keine zusätzliche harte Voraussetzung für frühere Teilabnahmen.

**STU-Integration · 07.12.2026:** WLD World Roundtrip: Native Construction aktuell Startup x11 not available; sechs vorherige Schritte bestanden, Workspace nicht erreicht. Kein Construction-Algorithmusfehler belegt.
Gemeinsame STU-Aufgabe: STU · P0 · STU-00 · STU-P01b · SDL-/X11-Startup-Abbruch des nativen Construction-Gates diagnostizieren (native ID `a1b082a7-359d-55ee-9eb5-c01c651ca46c`). Bestehender Fach-Scope und Status bleiben erhalten.
Zusätzliche gemeinsame native Voraussetzung(en): STU · P0 · STU-00 · STU-P01b · SDL-/X11-Startup-Abbruch des nativen Construction-Gates diagnostizieren.

**Weitere Teilschritte**

- [ ] AUD-Integration: Studio Audio Roundtrip mit tatsächlich konsumierter Sound Definition prüfen; native UI-Abnahme nicht aus CPU-CI ableiten. <!-- 21fe6ba2-3570-5b74-8445-e1858bb4fab2 -->
- [ ] WLD World Roundtrip: Native Construction aktuell Startup x11 not available; sechs vorherige Schritte bestanden, Workspace nicht erreicht. Kein Construction-Algorithmusfehler belegt. <!-- a2e19d68-231b-5ae9-8bb5-c22176f44a07 -->

`f389b34c-d991-5cce-881b-101c5e203853` · `Novacore Studio` · `world-level` · `WLD-12` · `aaa-plan`
<!-- Nexus f0878da2-2035-5467-8a48-40568d361ecd | 2026-12-06T13:18:24.828Z | 2026-12-07T09:36:04.950Z -->
