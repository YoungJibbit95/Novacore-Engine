# ⚙️ Bugregister · Engine · Teil 2

[Gemeinsame Integration](../../README.md) · [NovaCore Engine](../README.md) · [Nemisis](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/README.md) · [NovaCore Studio](../../studio/README.md)

Nexus-Export vom 12. Dezember 2026 · [Aktueller Abgleich](../../README.md)

Datierte Messwerte und Fortschrittsanzeigen gelten für den jeweiligen Quellstand. Die verlinkten Aufgaben enthalten die Voraussetzungen und Abnahmekriterien.

<!-- Nexus note e40b6edd-b58c-5fc6-a97e-49568678b9bc · 2026-12-07T09:36:04.950Z -->

[Teil 1](Befunde.md) · **Teil 2**

- [🐛 WLD · Risikoregister und konkrete Prüfstellen](#kapitel-16)
- [🎧 AUD · Bugtracking & konkrete Prüfrisiken](#kapitel-17)
- [🐛 STU · Prüfrisiken und Codebefunde · Novacore](#kapitel-18)

<a name="kapitel-16"></a>

## 🐛 WLD · Risikoregister und konkrete Prüfstellen

**Offene Prüfrisiken** · Quellcode-Eigenschaften belegt, abgeleitete Laufzeiteffekte nicht als reproduziert ausgeben. Audit 06.12.2026 · Engine `b1d639714f68d0d472e1cf8e9c56786522a390ef` · Game `2abcee7e51987c221c7bb60c9b6f2874d54ce116` · Game/UI-Consumer-Pin `4957f2de14a10a8a49c74bc18d77e3904e5375bf`. Vor Umsetzung erneut abgleichen.

- **WLD-Befunde im gemeinsamen Register** · 24
- **Primär in diesem Projekt** · 12

### Gesamtregister (Owner und zuständige Tasks)

| ID | Priorität | Owner | Kurzbeschreibung |
| --- | --- | --- | --- |
| WLD-F01 | P0 | ⚙️ Novacore | Schema-Versionen Main vs Consumer |
| WLD-F02 | P0 | 🎮 Nemisis | Authored Mesh Collision Consumer fehlt |
| WLD-F03 | P0 | 🎮 Nemisis | Strukturvalidierung ist keine Playability |
| WLD-F04 | P0 | ⚙️ Novacore | World Bounds aus Mesh-Ursprüngen |
| WLD-F05 | P0 | ⚙️ Novacore | Drei separate Map-Datenpfade |
| WLD-F06 | P0 | 🛠️ Studio | Native Map Save prüft nicht vollständige Playability |
| WLD-F07 | P1 | 🎮 Nemisis | Native IDs aus Record-Reihenfolge |
| WLD-F08 | P1 | ⚙️ Novacore | Lineare Object-Suche |
| WLD-F09 | P1 | 🛠️ Studio | Linearer Triangle Scan beim Picking |
| WLD-F10 | P1 | ⚙️ Novacore | Keine persistente Hierarchie oder Prefabs |
| WLD-F11 | P1 | ⚙️ Novacore | Resource Sharing ohne Hardware Instancing |
| WLD-F12 | P1 | ⚙️ Novacore | Materialvarianten können Geometrie duplizieren |
| WLD-F13 | P1 | ⚙️ Novacore | Große Core-/Detail-Layer statt Cells |
| WLD-F14 | P1 | ⚙️ Novacore | Unkoordinierte LOD-Auswahl |
| WLD-F15 | P1 | ⚙️ Novacore | Flache Draw-Iteration statt globalem Spatial Index |
| WLD-F16 | P1 | 🎮 Nemisis | Prototype Textparser ohne Gesamtlitätsbudget |
| WLD-F17 | P1 | 🛠️ Studio | Construction flacht parametric room data ab |
| WLD-F18 | P1 | 🛠️ Studio | Undo History nur nach Edit Count begrenzt |
| WLD-F19 | P1 | 🎮 Nemisis | Async Map Loading noch kein Cell Lifecycle |
| WLD-F20 | P1 | ⚙️ Novacore | Terrain/Foliage/Environment map-specific |
| WLD-F21 | P1 | 🎮 Nemisis | Typed Gameplay Markers noch ohne allgemeinen Consumer |
| WLD-F22 | P2 | ⚙️ Novacore | Allgemeiner World Cooker/Incremental Acceptance fehlt |
| WLD-F23 | P0 | 🎮 Nemisis | Teilcook kann authored .map überschreiben |
| WLD-F24 | P1 | 🎮 Nemisis | Terrain-Collision bewusst approximiert |

Die fachlichen Detailberichte sind in den Bugs-&-Regressionen-Notes des jeweils genannten Owners verteilt.

### WLD-F01 · Schema-Versionen Main vs Consumer

**P0 · Prüfbedarf**

**Beobachtung:** Main WorldDocument akzeptiert v1–4, der Game-Pin 4957f2d nur v1–3. v4 adds optional blocksMovement; v3 Meshes ausdrücklich render-only.

**Auswirkung / Risiko:** Ein neuer Editor kann Daten ausgeben, die der ältere tatsächliche Game-Consumer nicht versteht.

**Reproduktion (offen):** V1/2/3/4 minimal World in beiden SDKs lesen und schreiben; Editor Save → tatsächlicher Game Reader.

**Lösung und Abnahme:** Capability negotiation, explizite Schema-Migration und Pin Gate; kein ungeprüftes Herabstufen oder Repin. WLD-T01/02/03 (siehe QA).

**Quellen:** [`engine/include/novacore/world/WorldDocument.hpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/include/novacore/world/WorldDocument.hpp) · [`engine/include/novacore/world/WorldDocument.hpp` · Consumer-Pin](https://github.com/YoungJibbit95/Novacore-Engine/blob/4957f2de14a10a8a49c74bc18d77e3904e5375bf/engine/include/novacore/world/WorldDocument.hpp) · [`cmake/novacore-revision.txt`](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/cmake/novacore-revision.txt)

- [ ] Repro/Oracle und genaue Revision sichern
- [ ] Minimalen Fix bzw. Vertragsentscheidung prüfen
- [ ] Regression und Consumer-Gate belegen

↳ [ENG · P0 · WLD-01 · WLD-P02a · World-Schema- und Consumer-Capabilities explizit verhandeln](../tasks/WLD.md#eng-8a00365f)
WLD-F01: World-Schema- und Consumer-Capabilities explizit verhandeln. WLD-T01–04; Unsupported schema ohne Datenverlust; #128-/Pin-Aktualisierung nur nach eigenem Gate.

↳ [NEM · P0 · WLD-01 · WLD-P02c · World-Schema-4-Consumer-Gate am tatsächlichen Game-/Studio-Pin durchführen](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/WLD.md#nem-743e66c1)
WLD-F01: World-Schema-4-Consumer-Gate am tatsächlichen Game-/Studio-Pin durchführen. WLD-T01/T02/T10/T12/T34; aktuelle v3-Policy bleibt bis zur freigegebenen v4-Adoption erhalten.

### WLD-F04 · World Bounds aus Mesh-Ursprüngen

**P0 · Prüfbedarf**

**Beobachtung:** AuthoredWorld bounds initial 2, Boxen abs(center)+halfExtents+2, Meshes abs(origin)+2; Nysa metadata visuelle Ausdehnung größer als Gameplay bounds.

**Auswirkung / Risiko:** Off-origin oder große Meshes liegen außerhalb der errechneten Envelope. Render- und Recovery-Bounds sind semantisch verschieden; keine nachgewiesene Respawn-Fehlfunktion.

**Reproduktion (offen):** Rotiertes nichtuniform skaliertes Mesh mit versetztem Ursprung, bewusst entfernte Sky/Hinterland-Geometrie und definierte Recovery-Region laden.

**Lösung und Abnahme:** Explizite Bounds-Klassen, konservative Transform-Bounds und independent gameplay envelope; keine Ableitung begehbarer Fläche aus visuellen Assets. WLD-T15 (siehe QA).

**Quellen:** [`game/src/world/AuthoredWorld.cpp`](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/world/AuthoredWorld.cpp) · [`engine/src/render/CameraCulling.hpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/render/CameraCulling.hpp) · [`assets/generated/lore_maps/map_nysa_core.metadata.json`](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/assets/generated/lore_maps/map_nysa_core.metadata.json)

- [ ] Repro/Oracle und genaue Revision sichern
- [ ] Minimalen Fix bzw. Vertragsentscheidung prüfen
- [ ] Regression und Consumer-Gate belegen

↳ [ENG · P0 · WLD-01 · WLD-P02b · Playable-, Collision-, Render- und Recovery-Bounds trennen](../tasks/WLD.md#eng-835a8343)
WLD-F04: Playable-, Collision-, Render- und Recovery-Bounds trennen. WLD-T15; mathematische Referenz und validierte Recovery Bounds; keine Änderung an bewusst getrenntem Hintergrund.

↳ [NEM · P0 · WLD-01 · WLD-P02d · Lokalen Playtest als abgestufte World-Validation organisieren](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/WLD.md#nem-5194d91a)
WLD-F04: Lokalen Playtest als abgestufte World-Validation organisieren. WLD-T03/T13/T14/T15/T32; alte Positiv-/Negativtests erhalten; Output bei Fehler unverändert.

### WLD-F05 · Drei separate Map-Datenpfade

**P0 · Prüfbedarf**

**Beobachtung:** WorldJSON, Prototype .map und .match roster; GreyboxWorld bündelt render/collision/authoring; MatchRules mapSlugs 4 und FNV fingerprint aus selected gameplay fields.

**Auswirkung / Risiko:** Editor, Game, Server und Match-Rotation können unterschiedliche Revisions-/Formatverträge nutzen.

**Reproduktion (offen):** Gleiche authored map und entsprechende gameplay layout laden; visual-only change, collider/roster change und missing dependency prüfen.

**Lösung und Abnahme:** Gemeinsame versionierte World Source/Gameplay-/Visual-Packages via AST; SRV/NET bestehende closure/manifest tasks verwenden. WLD-T19/24/33 (siehe QA).

**Quellen:** [`engine/include/novacore/world/WorldDocument.hpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/include/novacore/world/WorldDocument.hpp) · [`game/src/dev/GreyboxWorld.cpp`](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/dev/GreyboxWorld.cpp) · [`game/src/net/MatchRules.cpp`](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/net/MatchRules.cpp) · [`game/src/net/LoreMatchLayout.cpp`](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/net/LoreMatchLayout.cpp)

- [ ] Repro/Oracle und genaue Revision sichern
- [ ] Minimalen Fix bzw. Vertragsentscheidung prüfen
- [ ] Regression und Consumer-Gate belegen

↳ [ENG · P1 · WLD-04 · WLD-P06a · World-Cook-Rezepte und fachliche Dependency-/Invalidierungsregeln festlegen](../tasks/WLD.md#eng-e7e7445a)
WLD-F05: World-Cook-Rezepte und fachliche Dependency-/Invalidierungsregeln festlegen. WLD-T18/T19/T33; keine zweite AST-Cooking-/DDC-Runtime.

↳ [ENG · P1 · WLD-04 · WLD-P09a · Gameplay-/Visual-World-Package und getrennte Revisionsverträge spezifizieren](../tasks/WLD.md#eng-776a2f5e)
WLD-F05: Gameplay-/Visual-World-Package und getrennte Revisionsverträge spezifizieren. WLD-T19/T24/T33; manifest mismatch vor Playing erkennen; AST/SRV/NET Tasks bleiben kanonisch.

↳ [NEM · P0 · WLD-09 · WLD-P09d · Nemisis World-Package-Adapter und Gameplay-Fingerprint-Parität integrieren](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/WLD.md#nem-b645f5f8)
WLD-F05: Nemisis World-Package-Adapter und Gameplay-Fingerprint-Parität integrieren. WLD-T24/T32/T33; client/server identische gameplay-relevante Inputs, ohne Render-Pflicht.

### WLD-F08 · Lineare Object-Suche

**P1 · Prüfbedarf**

**Beobachtung:** findWorldObject und EditorSession::object suchen in doc.objects; verschiedene refresh/append loops über alle objects.

**Auswirkung / Risiko:** Bei großen Worlds skalieren wiederholte Selection/lookup/dirty-Operationen mit gesamter Liste. Aktueller Engpass nicht gemessen.

**Reproduktion (offen):** 100/1k/10k/100k Fixture lookup, selection, edit, resource refresh messen; stable IDs bei reorder prüfen.

**Lösung und Abnahme:** Persistent-ID index und revision-aware views; CORE change tracking, virtualisierte Outliner-Liste. WLD-T05/20/35 (siehe QA).

**Quellen:** [`engine/src/world/WorldDocument.cpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/world/WorldDocument.cpp) · [`tools/world_editor/document/EditorSession.cpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/document/EditorSession.cpp) · [`tools/world_editor/assets/WorldMeshResources.cpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/assets/WorldMeshResources.cpp)

- [ ] Repro/Oracle und genaue Revision sichern
- [ ] Minimalen Fix bzw. Vertragsentscheidung prüfen
- [ ] Regression und Consumer-Gate belegen

↳ [ENG · P1 · WLD-02 · WLD-P04a · Versioniertes World Source Model und stabile Object-Indizes definieren](../tasks/WLD.md#eng-8a659687)
WLD-F08: Versioniertes World Source Model und stabile Object-Indizes definieren. WLD-T03–05/T15; kein typeid-/runtime-handle im dauerhaften Format; korrektes, transaktionales Load.

↳ [ENG · P1 · WLD-05 · WLD-P05a · World-Bounds-Index und statische/räumliche Membership-Verträge definieren](../tasks/WLD.md#eng-96b21e4d)
WLD-F08: World-Bounds-Index und statische/räumliche Membership-Verträge definieren. WLD-T15/T20/T22; kein false negative in definierten konservativen Query-Fixtures.

↳ [STU · P1 · WLD-10 · WLD-P04h · World Outliner, Layers und Prefab-Overrides im bestehenden World Workspace integrieren](../../studio/tasks/WLD.md#stu-b48bda7c)
WLD-F08: World Outliner, Layers und Prefab-Overrides im bestehenden World Workspace integrieren. WLD-T05–09/T31; backendneutrale Editor-API, keine private ECS Store-Mutation.

### WLD-F10 · Keine persistente Hierarchie oder Prefabs

**P1 · Prüfbedarf**

**Beobachtung:** WorldDocument flach vector<WorldObject> und variant; keine parents/prefab instance.

**Auswirkung / Risiko:** Mehrteilige modulare Räume müssen einzeln bearbeitet werden; keine stabilen subobject overrides.

**Reproduktion (offen):** Zwei Raum-/Türmodule, Parent move, reparent, Save/Reopen und protected Collision Override modellieren.

**Lösung und Abnahme:** WLD authored hierarchy/prefab source; CORE transformgraph/Reflection/structural commit; AST Cook/leases. WLD-T06/07/08/09 (siehe QA).

**Quellen:** [`engine/include/novacore/world/WorldDocument.hpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/include/novacore/world/WorldDocument.hpp) · [`tools/world_editor/construction/RoomTool.cpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/construction/RoomTool.cpp)

- [ ] Repro/Oracle und genaue Revision sichern
- [ ] Minimalen Fix bzw. Vertragsentscheidung prüfen
- [ ] Regression und Consumer-Gate belegen

↳ [ENG · P1 · WLD-02 · WLD-P04a · Versioniertes World Source Model und stabile Object-Indizes definieren](../tasks/WLD.md#eng-8a659687)
WLD-F10: Versioniertes World Source Model und stabile Object-Indizes definieren. WLD-T03–05/T15; kein typeid-/runtime-handle im dauerhaften Format; korrektes, transaktionales Load.

↳ [ENG · P1 · WLD-02 · WLD-P04b · Authored Hierarchies und Layer an CORE-Transformgraph anbinden](../tasks/WLD.md#eng-b38b9832)
WLD-F10: Authored Hierarchies und Layer an CORE-Transformgraph anbinden. WLD-T06/T07; korrekte Bounds/Render/Collision/Editor-Transforms ohne zweiten Evaluator.

↳ [ENG · P1 · WLD-03 · WLD-P04d · Persistente Prefab-Definitionen, lokale IDs und zulässige Overrides entwickeln](../tasks/WLD.md#eng-447f04cf)
WLD-F10: Persistente Prefab-Definitionen, lokale IDs und zulässige Overrides entwickeln. WLD-T08/T09; zwei Instanzen eines Door/Room-Prefabs unabhängig; AST-09 bleibt Cooker-Owner.

### WLD-F11 · Resource Sharing ohne Hardware Instancing

**P1 · Prüfbedarf**

**Beobachtung:** AuthoredMeshes teilt CPU asset und resource handle, MeshPass vkCmdDrawIndexed instanceCount=1, WorldBoxPass vkCmdDraw(...,1,...).

**Auswirkung / Risiko:** Viele Props erzeugen weiterhin separate Submission-Arbeit; kein gemessener FPS-Verlust.

**Reproduktion (offen):** 1k/10k kompatible Props/Boxen in identischer Kamera und pass state; count draw calls, CPU recording, GPU time.

**Lösung und Abnahme:** WLD instance/extraction contracts für vorhandene RND Scene/MDI; geometry/material/LOD/pass compatibility. WLD-T25/27/35 (siehe QA).

**Quellen:** [`game/src/world/AuthoredMeshes.cpp`](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/world/AuthoredMeshes.cpp) · [`engine/src/render/vulkan/passes/mesh/MeshPass.cpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/render/vulkan/passes/mesh/MeshPass.cpp) · [`engine/src/render/vulkan/passes/world/WorldBoxPass.cpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/render/vulkan/passes/world/WorldBoxPass.cpp)

- [ ] Repro/Oracle und genaue Revision sichern
- [ ] Minimalen Fix bzw. Vertragsentscheidung prüfen
- [ ] Regression und Consumer-Gate belegen

↳ [ENG · P1 · WLD-07 · WLD-P07a · World-Instance-Extraction an persistente RND Scene anbinden](../tasks/WLD.md#eng-32dc42eb)
WLD-F11: World-Instance-Extraction an persistente RND Scene anbinden. WLD-T22/T25/T27/T35; RND Scene ist kanonischer Render-Owner.

↳ [ENG · P1 · WLD-07 · WLD-P07b · World Instance Batch Compatibility und RND-Consumer-Gates definieren](../tasks/WLD.md#eng-99116f30)
WLD-F11: World Instance Batch Compatibility und RND-Consumer-Gates definieren. WLD-T25/T27/T35; keine ausgelassenen Draws, kein behaupteter FPS-Gewinn vor Messung.

↳ [NEM · P1 · WLD-07 · WLD-P07e · Nemisis World-Presentation auf gemeinsame Instance-/Material-/LOD-Verträge migrieren](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/WLD.md#nem-158107bc)
WLD-F11: Nemisis World-Presentation auf gemeinsame Instance-/Material-/LOD-Verträge migrieren. WLD-T25–28/T35; historische visuelle Identität erhalten; Owner review offen.

### WLD-F12 · Materialvarianten können Geometrie duplizieren

**P1 · Prüfbedarf**

**Beobachtung:** worldSurfaceResourceKey enthält geometry ID, texture ID, exakte tiling float bits. Studio shared source, kopiert GltfMeshData variant; Game import per key.

**Auswirkung / Risiko:** Mehr CPU data/resource keys, möglicher GPU duplicate; tatsächliche GPU bytes separat messen.

**Reproduktion (offen):** Eine Geometry mit 8 texture/tiling Varianten; unique geometry, images, material bindings, CPU/GPU bytes erfassen.

**Lösung und Abnahme:** AST-02 shared geometry und RND material contract nutzen; World material instance parameters, nur echte UV topology change braucht geometry variant. WLD-T25/26 (siehe QA).

**Quellen:** [`engine/src/assets/WorldSurface.cpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/assets/WorldSurface.cpp) · [`tools/world_editor/assets/WorldMeshResources.cpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/assets/WorldMeshResources.cpp) · [`game/src/world/AuthoredMeshes.cpp`](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/world/AuthoredMeshes.cpp)

- [ ] Repro/Oracle und genaue Revision sichern
- [ ] Minimalen Fix bzw. Vertragsentscheidung prüfen
- [ ] Regression und Consumer-Gate belegen

↳ [NEM · P1 · WLD-07 · WLD-P07e · Nemisis World-Presentation auf gemeinsame Instance-/Material-/LOD-Verträge migrieren](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/WLD.md#nem-158107bc)
WLD-F12: Nemisis World-Presentation auf gemeinsame Instance-/Material-/LOD-Verträge migrieren. WLD-T25–28/T35; historische visuelle Identität erhalten; Owner review offen.

↳ [ENG · P1 · WLD-07 · WLD-P07b · World Instance Batch Compatibility und RND-Consumer-Gates definieren](../tasks/WLD.md#eng-99116f30)
WLD-F12: World Instance Batch Compatibility und RND-Consumer-Gates definieren. WLD-T25/T27/T35; keine ausgelassenen Draws, kein behaupteter FPS-Gewinn vor Messung.

### WLD-F13 · Große Core-/Detail-Layer statt Cells

**P1 · Prüfbedarf**

**Beobachtung:** Nysa core/detail GLB jeweils ein mesh laut metadata; cooker material batches; renderer frustum/ranges reduzieren draws, Ressource bleibt zusammenhängend.

**Auswirkung / Risiko:** Lade-/Residency-Granularität unflexibel; Teilbereiche lassen sich nicht unabhängig laden.

**Reproduktion (offen):** Nysa gleiche Route und 16/32/64m cell recipes, count unique geometry/chunks, load bytes, draws, seam.

**Lösung und Abnahme:** Cell Cook via AST, static cluster/index bounds; canonical gameplay preloaded, optional visuals separieren. WLD-T19/22/24/35 (siehe QA).

**Quellen:** [`tools/assets/cook_lore_maps.py`](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/tools/assets/cook_lore_maps.py) · [`assets/generated/lore_maps/map_nysa_core.metadata.json`](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/assets/generated/lore_maps/map_nysa_core.metadata.json) · [`assets/generated/lore_maps/map_nysa_detail.metadata.json`](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/assets/generated/lore_maps/map_nysa_detail.metadata.json)

- [ ] Repro/Oracle und genaue Revision sichern
- [ ] Minimalen Fix bzw. Vertragsentscheidung prüfen
- [ ] Regression und Consumer-Gate belegen

↳ [ENG · P1 · WLD-06 · WLD-P06b · World-Cell-Schema, eindeutige Owner- und Overlap-Referenzen entwickeln](../tasks/WLD.md#eng-5a77b6a5)
WLD-F13: World-Cell-Schema, eindeutige Owner- und Overlap-Referenzen entwickeln. WLD-T22/T24; jede authored Instanz genau einmal logisch vorhanden.

↳ [ENG · P1 · WLD-05 · WLD-P05c · World-Cook-Ranges und räumlich kohärente Geometry Clusters vorbereiten](../tasks/WLD.md#eng-f37a5128)
WLD-F13: World-Cook-Ranges und räumlich kohärente Geometry Clusters vorbereiten. WLD-T20/T25/T27/T35; keine abgeschnittenen sichtbaren Dreiecke; keine zweite RND visibility implementation.

↳ [NEM · P1 · WLD-11 · WLD-P06f · Nysa als komplexen World-Cell-/Terrain-/Render-Pilot migrieren](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/WLD.md#nem-10b73d3e)
WLD-F13: Nysa als komplexen World-Cell-/Terrain-/Render-Pilot migrieren. WLD-T16–19/T22–24/T29/T30/T35; kein gemessener FPS-Gewinn vor Abnahme.

### WLD-F14 · Unkoordinierte LOD-Auswahl

**P1 · Prüfbedarf**

**Beobachtung:** Prototype props switch 16m, models 22m. Renderer full/medium/far color165/80px shadow240/115px wenn index lod vorhanden; no hysteresis in inspected selector.

**Auswirkung / Risiko:** Zwei Wechselmechanismen können gemeinsam sichtbare Übergänge oder unnötige Residency erzeugen.

**Reproduktion (offen):** Kamera entlang 16/22m und coverage thresholds bewegen, FOV/Resolution wechseln, shadow/color vergleichen.

**Lösung und Abnahme:** World geometry variants/error/bounds an RND LOD profile und hysteresis, previous/cut/fallback; visual LOD nie Collider ändern. WLD-T28/35 (siehe QA).

**Quellen:** [`game/src/dev/DevRangeRenderScene.cpp`](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/dev/DevRangeRenderScene.cpp) · [`engine/src/render/visibility/GeometryLod.hpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/render/visibility/GeometryLod.hpp) · [`engine/src/render/vulkan/passes/mesh/MeshDrawMath.hpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/render/vulkan/passes/mesh/MeshDrawMath.hpp)

- [ ] Repro/Oracle und genaue Revision sichern
- [ ] Minimalen Fix bzw. Vertragsentscheidung prüfen
- [ ] Regression und Consumer-Gate belegen

↳ [ENG · P1 · WLD-07 · WLD-P07c · World Geometry Variant Profile und LOD-/HLOD-Übergangsverträge liefern](../tasks/WLD.md#eng-65f06e3e)
WLD-F14: World Geometry Variant Profile und LOD-/HLOD-Übergangsverträge liefern. WLD-T28/T24/T35; keine LOD-Popping-/Visibility-Regression im definierten Profil.

↳ [NEM · P1 · WLD-07 · WLD-P07e · Nemisis World-Presentation auf gemeinsame Instance-/Material-/LOD-Verträge migrieren](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/WLD.md#nem-158107bc)
WLD-F14: Nemisis World-Presentation auf gemeinsame Instance-/Material-/LOD-Verträge migrieren. WLD-T25–28/T35; historische visuelle Identität erhalten; Owner review offen.

### WLD-F15 · Flache Draw-Iteration statt globalem Spatial Index

**P1 · Prüfbedarf**

**Beobachtung:** MeshPass worldMeshes/WorldBoxPass worldBoxes full scan; conservative bounds, primitive frustum und bounded range culling existieren.

**Auswirkung / Risiko:** Bei dichtem Level Submission/visibility work wächst mit eingereichten Objekten, auch wenn sie nicht sichtbar sind.

**Reproduktion (offen):** Nysa, synthetic 10k/50k objects, same camera frustum/occlusion reference; candidate counts und critical path.

**Lösung und Abnahme:** WLD object/cell bounds und RND hierarchische visibility; static/dynamic indices, optional portals nur nach Vergleich. WLD-T20/27/35 (siehe QA).

**Quellen:** [`engine/src/render/vulkan/passes/mesh/MeshPass.cpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/render/vulkan/passes/mesh/MeshPass.cpp) · [`engine/src/render/SpatialIndexRanges.hpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/render/SpatialIndexRanges.hpp) · [`engine/src/render/vulkan/passes/world/WorldBoxPass.cpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/render/vulkan/passes/world/WorldBoxPass.cpp)

- [ ] Repro/Oracle und genaue Revision sichern
- [ ] Minimalen Fix bzw. Vertragsentscheidung prüfen
- [ ] Regression und Consumer-Gate belegen

↳ [ENG · P1 · WLD-05 · WLD-P05a · World-Bounds-Index und statische/räumliche Membership-Verträge definieren](../tasks/WLD.md#eng-96b21e4d)
WLD-F15: World-Bounds-Index und statische/räumliche Membership-Verträge definieren. WLD-T15/T20/T22; kein false negative in definierten konservativen Query-Fixtures.

↳ [ENG · P1 · WLD-05 · WLD-P05c · World-Cook-Ranges und räumlich kohärente Geometry Clusters vorbereiten](../tasks/WLD.md#eng-f37a5128)
WLD-F15: World-Cook-Ranges und räumlich kohärente Geometry Clusters vorbereiten. WLD-T20/T25/T27/T35; keine abgeschnittenen sichtbaren Dreiecke; keine zweite RND visibility implementation.

↳ [ENG · P2 · WLD-07 · WLD-P07d · Room-/Portal- und konservative Visibility-Metadaten als Kandidat prüfen](../tasks/WLD.md#eng-ef326fb2)
WLD-F15: Room-/Portal- und konservative Visibility-Metadaten als Kandidat prüfen. WLD-T20/T27/T35; Entscheidung erst nach measured benefit, kein verpflichtender PVS-Rollout.

↳ [ENG · P1 · WLD-07 · WLD-P07a · World-Instance-Extraction an persistente RND Scene anbinden](../tasks/WLD.md#eng-32dc42eb)
WLD-F15: World-Instance-Extraction an persistente RND Scene anbinden. WLD-T22/T25/T27/T35; RND Scene ist kanonischer Render-Owner.

### WLD-F20 · Terrain/Foliage/Environment map-specific

**P1 · Prüfbedarf**

**Beobachtung:** Nysa terrain/biome cooks into core/detail, fixed seeds; PrototypeMap day/night and custom presentation branches.

**Auswirkung / Risiko:** Neue Maps benötigen weitere spezialisierte Python-/C++-Pfade, keine allgemeinen typed Tiles/Species/Environment definitions.

**Reproduktion (offen):** Repräsentatives Terrain/vegetation region und day/night Profile extrahieren, same seed/visual/collision parity prüfen.

**Lösung und Abnahme:** Typed terrain, foliage and environment source metadata; existing AST/PHY/RND technologies consume; visual-only vs gameplay surface separate. WLD-T29/30/32 (siehe QA).

**Quellen:** [`tools/assets/lore_maps/nysa_terrain.py`](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/tools/assets/lore_maps/nysa_terrain.py) · [`tools/assets/lore_maps/nysa_biome.py`](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/tools/assets/lore_maps/nysa_biome.py) · [`game/src/dev/DevRangeRenderScene.cpp`](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/dev/DevRangeRenderScene.cpp)

- [ ] Repro/Oracle und genaue Revision sichern
- [ ] Minimalen Fix bzw. Vertragsentscheidung prüfen
- [ ] Regression und Consumer-Gate belegen

↳ [ENG · P1 · WLD-08 · WLD-P08a · Terrain Tile Source, Material Layers und Seam-Verträge definieren](../tasks/WLD.md#eng-0794215b)
WLD-F20: Terrain Tile Source, Material Layers und Seam-Verträge definieren. WLD-T29; keine neue RND heightfield shader oder PHY solver Implementierung.

↳ [ENG · P1 · WLD-08 · WLD-P08b · Deterministische Foliage Species, Placement Masks und Cell Records definieren](../tasks/WLD.md#eng-aa55528e)
WLD-F20: Deterministische Foliage Species, Placement Masks und Cell Records definieren. WLD-T30/T24/T35; deterministische placement und collision independence.

↳ [ENG · P1 · WLD-08 · WLD-P08c · Typed Environment-, Light- und Surface-Regionen als World-Verträge entwickeln](../tasks/WLD.md#eng-f81f8311)
WLD-F20: Typed Environment-, Light- und Surface-Regionen als World-Verträge entwickeln. WLD-T19/T32/T33/T35; keine zweite Atmosphere-/Material-Runtime.

↳ [NEM · P1 · WLD-08 · WLD-P08d · Nysa-Terrain-Shelf gegen gemeinsamen Terrain-/Collision-Vertrag evaluieren](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/WLD.md#nem-c69ebf52)
WLD-F20: Nysa-Terrain-Shelf gegen gemeinsamen Terrain-/Collision-Vertrag evaluieren. WLD-T29/T35; dokumentierter Vergleich, keine ungeprüfte Collision-Änderung.

↳ [NEM · P1 · WLD-08 · WLD-P08e · Nysa-Biome und Lore Environment Profiles datengetrieben migrieren](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/WLD.md#nem-bb258076)
WLD-F20: Nysa-Biome und Lore Environment Profiles datengetrieben migrieren. WLD-T30/T33/T35; reproduzierbare Profile, keine ungewollte Map-Identitätsänderung.

### WLD-F22 · Allgemeiner World Cooker/Incremental Acceptance fehlt

**P2 · Prüfbedarf**

**Beobachtung:** World CMake nur WorldDocument/WorldJson; spezialisierter lore cooker existiert; AST recipes/ddc geplant.

**Auswirkung / Risiko:** Keine allgemeine wiederholbare Map Compilation mit vollständiger dependency invalidation und closure nachgewiesen.

**Reproduktion (offen):** No-op cook, texture/placement/collider/spawn/prefab/terrain edit, failure und clean-checkout build vergleichen.

**Lösung und Abnahme:** WLD recipe semantics/manifest, AST execution/cache; technische QA und Map Perf separate Gates. WLD-T19/33/35/36 (siehe QA).

**Quellen:** [`engine/src/world/CMakeLists.txt`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/world/CMakeLists.txt) · [`tools/assets/cook_lore_maps.py`](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/tools/assets/cook_lore_maps.py)

- [ ] Repro/Oracle und genaue Revision sichern
- [ ] Minimalen Fix bzw. Vertragsentscheidung prüfen
- [ ] Regression und Consumer-Gate belegen

↳ [ENG · P1 · WLD-04 · WLD-P06a · World-Cook-Rezepte und fachliche Dependency-/Invalidierungsregeln festlegen](../tasks/WLD.md#eng-e7e7445a)
WLD-F22: World-Cook-Rezepte und fachliche Dependency-/Invalidierungsregeln festlegen. WLD-T18/T19/T33; keine zweite AST-Cooking-/DDC-Runtime.

↳ [ENG · P1 · WLD-04 · WLD-P09a · Gameplay-/Visual-World-Package und getrennte Revisionsverträge spezifizieren](../tasks/WLD.md#eng-776a2f5e)
WLD-F22: Gameplay-/Visual-World-Package und getrennte Revisionsverträge spezifizieren. WLD-T19/T24/T33; manifest mismatch vor Playing erkennen; AST/SRV/NET Tasks bleiben kanonisch.

↳ [ENG · P0 · WLD-12 · WLD-P01b · World-Contract-, Cook-, Spatial- und Resource-Acceptance durchführen](../tasks/WLD.md#eng-af3ecbf5)
WLD-F22: World-Contract-, Cook-, Spatial- und Resource-Acceptance durchführen. G1–G8; keine Produktionsfreigabe ohne alle erforderlichen fachlichen Gates.

---

<a name="kapitel-17"></a>

## 🎧 AUD · Bugtracking & konkrete Prüfrisiken

**Geplant** **Audit 06.12.2026**

> **⚠️ Einordnung**
>
> Direkte Codebefunde und daraus abgeleitete Prüfrisiken; noch keine neu reproduzierten hörbaren Fehler. P0/P1/P2 sind vorgeschlagene Engineering-Prioritäten. Vollständiges Register in Novacore/Notes/03-Bugtracking.md.

- **AUD-Befunde gesamt** · 24
- **Relevante Befunde in dieser Note** · 24
- **Neu ausgeführte Repros** · 0

---

### AUD-F01 · Kurze monophone PCM-Ausgabe

**P0** **Prüfung offen**

**Ist / Nachweis:** AudioOutput::play akzeptiert nur S16-Mono bei 24 kHz und maximal 24.000 Samples; kein Clip- oder Voice-Handle.

**Repro / Testidee:** Offline Fixture mit leerem, 24.000- und 24.001-Sample-Clip; verschiedene Quellformate und Loop-Anforderung gegen aktuelle API prüfen.

**Soll / Lösung:** AudioEngine-Fassade mit validiertem Format, Backend Adapter, individuellen Voices und Null-/Offline-Consumer; vorhandene Ausgabe als Referenz.

**Regression:** AUD-T01, AUD-T02, AUD-T05, AUD-T09.

- [ ] Repro auf exakter Revision ausführen
- [ ] Ist/Soll und Trace dokumentieren
- [ ] Fix/Consumer-Test und Abnahme belegen

↳ [ENG · P0 · AUD-02 · AUD-P03c · Allgemeine AudioEngine-Fassade und Null-/Offline-Backend bereitstellen](../tasks/AUD.md#eng-9ef30fbf)
AUD-T01–05, T09: optionale Audio-Hardware, stabile Fassade, kein SDL-/SDK-Typ im Gameplay.

↳ [ENG · P0 · AUD-02 · AUD-P03b · SDL-Referenz und miniaudio-Backend-Piloten vergleichen](../tasks/AUD.md#eng-db361d92)
Backend-Entscheidung mit AUD-T01–05, T32, T34 und nachvollziehbaren Messwerten, nicht Paketpräsenz.

↳ [ENG · P1 · AUD-05 · AUD-P05e · Generational Voice Handles und vollständigen Playback-Lifecycle implementieren](../tasks/AUD.md#eng-ce4abf24)
AUD-T08–10, T15: kontrolliertes individuelles Playback ohne stale handles.

**Quelle:** [`engine/include/novacore/platform/AudioOutput.hpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/include/novacore/platform/AudioOutput.hpp) · [`engine/src/platform/AudioOutput.cpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/platform/AudioOutput.cpp) · [`game/include/nemisis/audio/GameAudio.hpp`](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/include/nemisis/audio/GameAudio.hpp) · [`CMakeLists.txt`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/CMakeLists.txt) · [`vcpkg.json`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/vcpkg.json) · [`docs/integrations/README.md`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/docs/integrations/README.md)

---

### AUD-F02 · Nur vier SDL Voices / strikte Priorität

**P0** **Prüfung offen**

**Ist / Nachweis:** Bei belegtem Pool nimmt der Algorithmus nur eine Voice mit strikt kleinerer Priority; gleiche Priorität wird verworfen.

**Repro / Testidee:** Vier 1-s-Testclips, danach gleich- und höherpriorisierte Anfrage; Device Dummy und physisch getrennt testen.

**Soll / Lösung:** Explizite Admission Results, Gruppenlimits, Reserven und deterministische Tie-break-Policy; 32/64/128 physische Voices nur als Kandidaten.

**Regression:** AUD-T06, AUD-T07.

- [ ] Repro auf exakter Revision ausführen
- [ ] Ist/Soll und Trace dokumentieren
- [ ] Fix/Consumer-Test und Abnahme belegen

↳ [ENG · P0 · AUD-01 · AUD-P03a · Bestehenden SDL-Voice-Pfad gegen falsche Idle-Erkennung und harte Preemption absichern](../tasks/AUD.md#eng-e14bd59e)
AUD-T06–09: klare Admission-Resultate, keine falsche Behauptung über hörbares Ende.

↳ [ENG · P1 · AUD-05 · AUD-P05f · Voice Admission, Concurrency Groups und kontrolliertes Stealing entwickeln](../tasks/AUD.md#eng-5fc1c954)
AUD-T06–10, T34: nachvollziehbare bounded Voice Selection, keine Fairnessänderung durch bloße Quality-Stufe.

**Quelle:** [`engine/src/platform/AudioOutput.cpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/platform/AudioOutput.cpp) · [`engine/include/novacore/platform/AudioOutput.hpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/include/novacore/platform/AudioOutput.hpp) · [SDL_GetAudioStreamQueued](https://wiki.libsdl.org/SDL3/SDL_GetAudioStreamQueued) · [SDL_ClearAudioStream](https://wiki.libsdl.org/SDL3/SDL_ClearAudioStream) · [`tests/game_audio_tests.cpp`](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/tests/game_audio_tests.cpp) · [`game/src/audio/GameAudio.cpp`](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/audio/GameAudio.cpp)

---

### AUD-F03 · Queue Empty ist kein Playback Finished

**P0** **Prüfung offen**

**Ist / Nachweis:** SDL_GetAudioStreamQueued zählt verbleibende Input Bytes, nicht konvertierte/Hardware-Samples. Freie Voice wird nach queued==0 gewählt.

**Repro / Testidee:** Konvertierungs-/Device-Puffer mit unterschiedlichen Formaten und Größe beobachten; Trace Input Queue gegen Offline Rendered Frame Cursor und Loopback.

**Soll / Lösung:** Eigener samplebasierter Voice-Lifecycle mit getrennten Completion-Begriffen; Legacy-Pfad bewusst als eingeschränkten Fallback behandeln.

**Regression:** AUD-T05, AUD-T06, AUD-T09.

- [ ] Repro auf exakter Revision ausführen
- [ ] Ist/Soll und Trace dokumentieren
- [ ] Fix/Consumer-Test und Abnahme belegen

↳ [ENG · P0 · AUD-01 · AUD-P03a · Bestehenden SDL-Voice-Pfad gegen falsche Idle-Erkennung und harte Preemption absichern](../tasks/AUD.md#eng-e14bd59e)
AUD-T06–09: klare Admission-Resultate, keine falsche Behauptung über hörbares Ende.

↳ [ENG · P1 · AUD-05 · AUD-P05e · Generational Voice Handles und vollständigen Playback-Lifecycle implementieren](../tasks/AUD.md#eng-ce4abf24)
AUD-T08–10, T15: kontrolliertes individuelles Playback ohne stale handles.

↳ [ENG · P1 · AUD-11 · AUD-P01c · Audio Trace, Mixer-Metriken und blockbasierte Echtzeit-Diagnostics bereitstellen](../tasks/AUD.md#eng-d23fe0df)
AUD-T34, T36: keine Audio-Performance-Behauptung nur aus CTest-Zeit oder Queue Acceptance.

**Quelle:** [`engine/src/platform/AudioOutput.cpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/platform/AudioOutput.cpp) · [`engine/include/novacore/platform/AudioOutput.hpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/include/novacore/platform/AudioOutput.hpp) · [SDL_GetAudioStreamQueued](https://wiki.libsdl.org/SDL3/SDL_GetAudioStreamQueued) · [SDL_ClearAudioStream](https://wiki.libsdl.org/SDL3/SDL_ClearAudioStream) · [`tests/game_audio_tests.cpp`](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/tests/game_audio_tests.cpp)

---

### AUD-F04 · Harte Stream-Preemption

**P0** **Prüfung offen**

**Ist / Nachweis:** SDL_ClearAudioStream verwirft ausstehende Daten vor Put/Flush; synthetische Fade-out-Kante kann bei Unterbrechung entfallen.

**Repro / Testidee:** Ein laufendes Testsignal bei nichtnull Sample verdrängen; Diskontinuität im Offline-Mixer und hörbaren Device-Output untersuchen.

**Soll / Lösung:** Begrenzte Fade/Tail-Reserve und deterministisches Stealing; 5–10 ms als Testkandidat, keine fixierte Produktionskonstante.

**Regression:** AUD-T07, AUD-T08.

- [ ] Repro auf exakter Revision ausführen
- [ ] Ist/Soll und Trace dokumentieren
- [ ] Fix/Consumer-Test und Abnahme belegen

↳ [ENG · P0 · AUD-01 · AUD-P03a · Bestehenden SDL-Voice-Pfad gegen falsche Idle-Erkennung und harte Preemption absichern](../tasks/AUD.md#eng-e14bd59e)
AUD-T06–09: klare Admission-Resultate, keine falsche Behauptung über hörbares Ende.

↳ [ENG · P1 · AUD-05 · AUD-P05f · Voice Admission, Concurrency Groups und kontrolliertes Stealing entwickeln](../tasks/AUD.md#eng-5fc1c954)
AUD-T06–10, T34: nachvollziehbare bounded Voice Selection, keine Fairnessänderung durch bloße Quality-Stufe.

**Quelle:** [`engine/src/platform/AudioOutput.cpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/platform/AudioOutput.cpp) · [`engine/include/novacore/platform/AudioOutput.hpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/include/novacore/platform/AudioOutput.hpp) · [SDL_GetAudioStreamQueued](https://wiki.libsdl.org/SDL3/SDL_GetAudioStreamQueued) · [SDL_ClearAudioStream](https://wiki.libsdl.org/SDL3/SDL_ClearAudioStream) · [`tests/game_audio_tests.cpp`](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/tests/game_audio_tests.cpp) · [`game/src/audio/GameAudio.cpp`](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/audio/GameAudio.cpp)

---

### AUD-F05 · Bitset verliert Event-Details

**P0** **Prüfung offen**

**Ist / Nachweis:** collectCues gibt bitset<12> zurück; mehrere gleiche Cues kollabieren, Position/Source/Seite/Timing fehlen.

**Repro / Testidee:** Zwei unterschiedliche Footstep-Events und derselbe Landing-Kontakt über PHY und ANM im gleichen Tick einspeisen.

**Soll / Lösung:** Individuelle gemeinsame Event-Identität beibehalten, nur semantisch identisches Ereignis deduplizieren.

**Regression:** AUD-T11, AUD-T12, AUD-T22.

- [ ] Repro auf exakter Revision ausführen
- [ ] Ist/Soll und Trace dokumentieren
- [ ] Fix/Consumer-Test und Abnahme belegen

↳ [ENG · P0 · AUD-01 · AUD-P02a · Audio Event Request als typisierten Consumer gemeinsamer Gameplay-Events definieren](../tasks/AUD.md#eng-edc58c6e)
AUD-T11–16: eindeutige Event-Identität, kein zweiter Gameplay-Event-Bus.

↳ [NEM · P0 · AUD-01 · AUD-P02b · Lokalen Cue Mapper auf echte Event-Identitäten migrieren](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/AUD.md#nem-f58ae0fd)
AUD-T01, T11–12, T22–24: Referenzverhalten erhalten, Datenverlust entfernt.

**Quelle:** [`game/include/nemisis/audio/GameAudio.hpp`](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/include/nemisis/audio/GameAudio.hpp) · [`game/src/audio/GameAudio.cpp`](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/audio/GameAudio.cpp) · [`game/src/player/PlayerAnimation.cpp`](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/player/PlayerAnimation.cpp) · [`game/src/GameApp.cpp`](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/GameApp.cpp) · [`tests/game_audio_tests.cpp`](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/tests/game_audio_tests.cpp)

---

### AUD-F06 · Dedup nur lastTick und Dry Latch

**P0** **Prüfung offen**

**Ist / Nachweis:** CueHistory speichert lastTick und dryLatched. input.tick<=lastTick wird ignoriert; kein Entity-, Life- oder Event-Kontext.

**Repro / Testidee:** Mehrere Source IDs im selben Tick, verspätete Events, Respawn und Reconciliation bei identischer Ticknummer testen.

**Soll / Lösung:** NET/GPL/MOV Event Identity und begrenzte History übernehmen; Dry-Latch-Policy als bisherigen Vertrag erhalten.

**Regression:** AUD-T11, AUD-T12, AUD-T13, AUD-T15.

- [ ] Repro auf exakter Revision ausführen
- [ ] Ist/Soll und Trace dokumentieren
- [ ] Fix/Consumer-Test und Abnahme belegen

↳ [ENG · P0 · AUD-01 · AUD-P02a · Audio Event Request als typisierten Consumer gemeinsamer Gameplay-Events definieren](../tasks/AUD.md#eng-edc58c6e)
AUD-T11–16: eindeutige Event-Identität, kein zweiter Gameplay-Event-Bus.

↳ [NEM · P0 · AUD-01 · AUD-P02c · Match-Audio von Counter-Differenzen auf tatsächliche neue Presentation-Events umstellen](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/AUD.md#nem-3c13ef57)
AUD-T12–15: keine doppelten oder aus Reconciliation erfundenen Cues.

↳ [NEM · P0 · AUD-01 · AUD-P02d · Audio-World-/Life-Reset und alte Voice-Lifetimes kontrollieren](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/AUD.md#nem-7ed6d641)
AUD-T15: kein unbeabsichtigter alter World-/Life-Sound nach Wechsel.

**Quelle:** [`game/include/nemisis/audio/GameAudio.hpp`](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/include/nemisis/audio/GameAudio.hpp) · [`game/src/audio/GameAudio.cpp`](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/audio/GameAudio.cpp) · [`game/src/player/PlayerAnimation.cpp`](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/player/PlayerAnimation.cpp) · [`game/src/net/GameAppMatch.cpp`](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/net/GameAppMatch.cpp) · [`game/src/net/FacilityMatchClient.cpp`](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/net/FacilityMatchClient.cpp) · [`game/src/net/FacilityMatchCodec.cpp`](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/net/FacilityMatchCodec.cpp)

---

### AUD-F07 · Match rekonstruiert Audio aus State-Differenzen

**P0** **Prüfung offen**

**Ist / Nachweis:** Local nutzt echtes FireResult; Match vergleicht shotIndex, reloading, confirmed.hits und score; dryFire wird dort nicht gesetzt. FacilityMatchClient rekonstruiert pending commands.

**Repro / Testidee:** Snapshot-Korrektur, Counter-Sprung, Wechsel der aktiven Definition, alte Life und echtes neues Result getrennt auslösen.

**Soll / Lösung:** Nur neue Prediction Events bzw. bestätigte Results publizieren, Replay stumm rekonstruieren; Match Dry Feedback explizit entscheiden.

**Regression:** AUD-T13, AUD-T14, AUD-T15.

- [ ] Repro auf exakter Revision ausführen
- [ ] Ist/Soll und Trace dokumentieren
- [ ] Fix/Consumer-Test und Abnahme belegen

↳ [NEM · P0 · AUD-00 · AUD-P01b · Lokale und Match-Audio-Cues und Replay-Differenzen inventarisieren](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/AUD.md#nem-d40a32e9)
AUD-T11–16, T21–25: konkrete Trace-Fixtures mit erwarteten Event-IDs und Status.

↳ [NEM · P0 · AUD-01 · AUD-P02c · Match-Audio von Counter-Differenzen auf tatsächliche neue Presentation-Events umstellen](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/AUD.md#nem-3c13ef57)
AUD-T12–15: keine doppelten oder aus Reconciliation erfundenen Cues.

↳ [NEM · P1 · AUD-10 · AUD-P09e · Remote Audio Events in vorhandene NET-/GPL-Presentation-Verträge integrieren](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/AUD.md#nem-435c104c)
AUD-T12–16, T21: gemeinsame Timeline und keine doppelte Replication.

**Quelle:** [`game/src/audio/GameAudio.cpp`](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/audio/GameAudio.cpp) · [`game/include/nemisis/audio/GameAudio.hpp`](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/include/nemisis/audio/GameAudio.hpp) · [`game/src/GameApp.cpp`](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/GameApp.cpp) · [`game/src/net/GameAppMatch.cpp`](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/net/GameAppMatch.cpp) · [`game/src/net/FacilityMatchClient.cpp`](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/net/FacilityMatchClient.cpp) · [`game/src/player/PlayerAnimation.cpp`](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/player/PlayerAnimation.cpp) · [`tests/game_audio_tests.cpp`](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/tests/game_audio_tests.cpp)

---

### AUD-F08 · Keine Remote Character Audio-Ausgabe

**P0** **Prüfung offen**

**Ist / Nachweis:** updateRemoteMatchPoses erkennt Remote Counter und aktualisiert Pose, übergibt jedoch keinen räumlichen Audio-Event pro Remote Entity.

**Repro / Testidee:** Entfernten Actor innerhalb und außerhalb Camera Cone mit derselben gültigen Event-History beobachten.

**Soll / Lösung:** NET Presentation Sample + separate Audio-Relevance/Emitter-Lifetime; kein PCM für normale Gameplay Events, keine Render-Cone-Abhängigkeit.

**Regression:** AUD-T21, AUD-T36.

- [ ] Repro auf exakter Revision ausführen
- [ ] Ist/Soll und Trace dokumentieren
- [ ] Fix/Consumer-Test und Abnahme belegen

↳ [NEM · P1 · AUD-10 · AUD-P09e · Remote Audio Events in vorhandene NET-/GPL-Presentation-Verträge integrieren](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/AUD.md#nem-435c104c)
AUD-T12–16, T21: gemeinsame Timeline und keine doppelte Replication.

↳ [NEM · P1 · AUD-10 · AUD-P09f · Entfernte Character Emitter unabhängig von Render Visibility betreiben](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/AUD.md#nem-bb737a4c)
AUD-T21–25, T36: Audio unabhängig von Render LOD, kein unzulässiger Informationsgewinn gegenüber vereinbarter Spielregel.

**Quelle:** [`game/src/net/GameAppMatch.cpp`](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/net/GameAppMatch.cpp) · [`game/src/net/FacilityMatchClient.cpp`](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/net/FacilityMatchClient.cpp) · [`game/src/net/FacilityMatchCodec.cpp`](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/net/FacilityMatchCodec.cpp) · [`game/src/player/PlayerAnimation.cpp`](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/player/PlayerAnimation.cpp)

---

### AUD-F09 · Device Failure beendet Audio

**P0** **Prüfung offen**

**Ist / Nachweis:** AudioOutput::play schließt bei Queue-/Put-/Flush-Fehler das gesamte Playback. GameApp öffnet beim Startup; keine aktive Retry-Runtime gefunden.

**Repro / Testidee:** Fehler an jeder SDL-Stufe und Device Removal im Testbackend injizieren; Status nach Recovery prüfen.

**Soll / Lösung:** Device-State-Machine, kontrollierter Reopen außerhalb Callback, resident Assets erhalten, abgelaufene One-shots nicht nachholen.

**Regression:** AUD-T03, AUD-T04, AUD-T05, AUD-T15.

- [ ] Repro auf exakter Revision ausführen
- [ ] Ist/Soll und Trace dokumentieren
- [ ] Fix/Consumer-Test und Abnahme belegen

↳ [ENG · P0 · AUD-01 · AUD-P04a · Device Failure und sicheren SDL-Startup-/Shutdown-Vertrag härten](../tasks/AUD.md#eng-6fe64d77)
AUD-T02–05: kontrollierter Ausfall und Recovery; kein blockierender Retry im Tick.

↳ [ENG · P0 · AUD-03 · AUD-P04d · Audio Device State Machine und Formatwechsel im neuen Backend integrieren](../tasks/AUD.md#eng-96bee80a)
AUD-T03–05, T15: reproduzierbare Recovery ohne Hänger oder Replay alter One-shots.

**Quelle:** [`engine/src/platform/AudioOutput.cpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/platform/AudioOutput.cpp) · [`engine/include/novacore/platform/AudioOutput.hpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/include/novacore/platform/AudioOutput.hpp) · [`game/src/GameApp.cpp`](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/GameApp.cpp) · [SDL_GetAudioDeviceFormat](https://wiki.libsdl.org/SDL3/SDL_GetAudioDeviceFormat) · [SDL_OpenAudioDevice](https://wiki.libsdl.org/SDL3/SDL_OpenAudioDevice)

---

### AUD-F10 · Gameplay Tick ruft Device-Operationen direkt auf

**P0** **Prüfung offen**

**Ist / Nachweis:** onTick -> play -> GetQueued/Clear/Put/Flush auf App-Thread; keine getrennte samplebasierte Command Queue.

**Repro / Testidee:** Fixed-Step Catch-up und langsam antwortendes Testbackend; Tick-Zeit und Audio-Schedule trace getrennt erfassen.

**Soll / Lösung:** Bounded Commands, Echtzeit-Ownership, Sample Clock; keine blockierenden Device-/IO-Operationen im Tick/Callback.

**Regression:** AUD-T16, AUD-T34.

- [ ] Repro auf exakter Revision ausführen
- [ ] Ist/Soll und Trace dokumentieren
- [ ] Fix/Consumer-Test und Abnahme belegen

↳ [ENG · P0 · AUD-03 · AUD-P04b · Sample Clock und blockgenaues Audio Scheduling entwickeln](../tasks/AUD.md#eng-6f69b357)
AUD-T05, T16, T34: kein Gameplay-Zeitdrift, reproduzierbare Sample Scheduling Resultate.

↳ [ENG · P0 · AUD-03 · AUD-P04c · Bounded Audio Command Queue und Echtzeit-Ownership umsetzen](../tasks/AUD.md#eng-0e6f016a)
AUD-T16, T34: bounded Workload, keine Blockierung der autoritativen Simulation durch Mixer.

**Quelle:** [`engine/src/platform/AudioOutput.cpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/platform/AudioOutput.cpp) · [`game/src/GameApp.cpp`](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/GameApp.cpp) · [`game/src/net/FacilityMatchClient.cpp`](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/net/FacilityMatchClient.cpp) · [SDL_GetAudioDeviceFormat](https://wiki.libsdl.org/SDL3/SDL_GetAudioDeviceFormat) · [`game/src/audio/GameAudio.cpp`](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/audio/GameAudio.cpp)

---

### AUD-F11 · Footstep ohne Surface Mapping

**P1** **Prüfung offen**

**Ist / Nachweis:** Beide Footstep-Marker werden Cue::Step; Greybox/PHY Ground-ID existiert, wird nicht an Audio gereicht.

**Repro / Testidee:** Gleiche Gait-Kontakte auf zwei explizit unterschiedlichen SurfaceType-Fixtures.

**Soll / Lösung:** Gemeinsame AST/PHY/WLD SurfaceTypeId und per-Contact Audio Profile; keine Ableitung aus bloßer Visual Roughness oder SurfaceKind.

**Regression:** AUD-T22, AUD-T23.

- [ ] Repro auf exakter Revision ausführen
- [ ] Ist/Soll und Trace dokumentieren
- [ ] Fix/Consumer-Test und Abnahme belegen

↳ [ENG · P1 · AUD-07 · AUD-P07a · Gemeinsamen Surface-Audio-Contact-Vertrag definieren](../tasks/AUD.md#eng-28b309d9)
AUD-T22–24: korrekte gemeinsame Surface Identity, kein Audio-eigener Physics State.

↳ [NEM · P1 · AUD-07 · AUD-P07b · Footstep- und Landing-Cues mit Surface und bestätigter Intensität verbinden](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/AUD.md#nem-cff70c1c)
AUD-T22–24: bestätigte Kontakte stimmen mit Audio-Event und Surface überein.

**Quelle:** [`engine/include/novacore/physics/CharacterController.hpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/include/novacore/physics/CharacterController.hpp) · [`game/include/nemisis/dev/GreyboxCollision.hpp`](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/include/nemisis/dev/GreyboxCollision.hpp) · [`game/src/movement/FacilityMotor.cpp`](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/movement/FacilityMotor.cpp) · [`game/src/player/PlayerAnimation.cpp`](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/player/PlayerAnimation.cpp) · [`game/src/audio/GameAudio.cpp`](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/audio/GameAudio.cpp) · [`game/include/nemisis/player/PlayerAnimation.hpp`](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/include/nemisis/player/PlayerAnimation.hpp)

---

### AUD-F12 · Contact Weight/Impact wird nicht konsumiert

**P1** **Prüfung offen**

**Ist / Nachweis:** Step Marker weight >0,02 ist Gate, Landing Marker/landedThisTick setzt Land-Bit; Gewicht ändert Clip/Gain nicht.

**Repro / Testidee:** Kontaktmarker mit 0, 0,02, 0,5 und 1; Landings mit unterschiedlichen bestätigten Impact-Parametern.

**Soll / Lösung:** Validierte Intensität und geeignete authored Soundparameter, PHY/MOV Impact vor Velocity-Korrektur erhalten.

**Regression:** AUD-T23, AUD-T24.

- [ ] Repro auf exakter Revision ausführen
- [ ] Ist/Soll und Trace dokumentieren
- [ ] Fix/Consumer-Test und Abnahme belegen

↳ [ENG · P1 · AUD-07 · AUD-P07a · Gemeinsamen Surface-Audio-Contact-Vertrag definieren](../tasks/AUD.md#eng-28b309d9)
AUD-T22–24: korrekte gemeinsame Surface Identity, kein Audio-eigener Physics State.

↳ [NEM · P1 · AUD-07 · AUD-P07b · Footstep- und Landing-Cues mit Surface und bestätigter Intensität verbinden](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/AUD.md#nem-cff70c1c)
AUD-T22–24: bestätigte Kontakte stimmen mit Audio-Event und Surface überein.

**Quelle:** [`engine/include/novacore/physics/CharacterController.hpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/include/novacore/physics/CharacterController.hpp) · [`game/include/nemisis/dev/GreyboxCollision.hpp`](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/include/nemisis/dev/GreyboxCollision.hpp) · [`game/src/movement/FacilityMotor.cpp`](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/movement/FacilityMotor.cpp) · [`game/src/player/PlayerAnimation.cpp`](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/player/PlayerAnimation.cpp) · [`game/src/audio/GameAudio.cpp`](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/audio/GameAudio.cpp) · [`game/include/nemisis/player/PlayerAnimation.hpp`](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/include/nemisis/player/PlayerAnimation.hpp)

---

### AUD-F13 · Prozedurale Gait Phase vs. Clip Timeline

**P1** **Prüfung offen**

**Ist / Nachweis:** PlayerAnimation erzeugt Marker an Phase 0 und 0,5, bei passenden Locomotion-Zuständen und TransitionAlpha >0,35; Skeletal Playback getrennte Zeit (ANM-F03/F15).

**Repro / Testidee:** Gleiche Locomotion mit Crossfade/LOD/Hitch: Markerzeit gegen tatsächlichen bestätigten Kontakt prüfen.

**Soll / Lösung:** ANM Sync Groups und Contact Marker nutzen; Audio logisch von Skinning unabhängig, Surface aus bestätigtem Kontakt.

**Regression:** AUD-T21, AUD-T22.

- [ ] Repro auf exakter Revision ausführen
- [ ] Ist/Soll und Trace dokumentieren
- [ ] Fix/Consumer-Test und Abnahme belegen

↳ [NEM · P1 · AUD-07 · AUD-P07b · Footstep- und Landing-Cues mit Surface und bestätigter Intensität verbinden](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/AUD.md#nem-cff70c1c)
AUD-T22–24: bestätigte Kontakte stimmen mit Audio-Event und Surface überein.

↳ [NEM · P1 · AUD-10 · AUD-P09f · Entfernte Character Emitter unabhängig von Render Visibility betreiben](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/AUD.md#nem-bb737a4c)
AUD-T21–25, T36: Audio unabhängig von Render LOD, kein unzulässiger Informationsgewinn gegenüber vereinbarter Spielregel.

**Quelle:** [`game/src/audio/GameAudio.cpp`](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/audio/GameAudio.cpp) · [`game/src/player/PlayerAnimation.cpp`](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/player/PlayerAnimation.cpp) · [`game/include/nemisis/player/PlayerAnimation.hpp`](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/include/nemisis/player/PlayerAnimation.hpp) · [`game/src/movement/FacilityMotor.cpp`](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/movement/FacilityMotor.cpp) · [`game/include/nemisis/dev/GreyboxCollision.hpp`](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/include/nemisis/dev/GreyboxCollision.hpp) · [`game/src/net/GameAppMatch.cpp`](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/net/GameAppMatch.cpp) · [`game/src/net/FacilityMatchCodec.cpp`](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/net/FacilityMatchCodec.cpp)

---

### AUD-F14 · Unvollständige Movement-/Action Coverage

**P1** **Prüfung offen**

**Ist / Nachweis:** WallLatch und Arc existieren; Gravity Boots Loop, Plattformflug, Detach, Mantle und weitere vorhandene Animation Marker werden nicht als eigene Cues ausgewertet.

**Repro / Testidee:** Vollständige Transition-Matrix über Start/Ende/Cancel für existierende Movement States; Coverage protokollieren.

**Soll / Lösung:** SoundEvent Profiles, gemeinsame Action-/Movement-Identity und kontinuierliche Start/Update/Stop-Lifetimes.

**Regression:** AUD-T25, AUD-T36.

- [ ] Repro auf exakter Revision ausführen
- [ ] Ist/Soll und Trace dokumentieren
- [ ] Fix/Consumer-Test und Abnahme belegen

↳ [NEM · P1 · AUD-07 · AUD-P07c · Movement-Abilities und kontinuierliche Surface Loops konsumieren](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/AUD.md#nem-39d645e1)
AUD-T25, T12–16: genau eine gültige Loop-Instance je Scope, keine Änderung von Movement-Regeln.

↳ [NEM · P1 · AUD-07 · AUD-P07d · Equipment- und Action-Audio an gemeinsame ANM-/GPL-Timeline anbinden](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/AUD.md#nem-a1fe0df9)
AUD-T12–15, T25, T35: konsistente Action Timeline und keine doppelte Wiedergabe.

**Quelle:** [`game/include/nemisis/movement/MovementTech.hpp`](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/include/nemisis/movement/MovementTech.hpp) · [`game/src/player/PlayerAnimation.cpp`](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/player/PlayerAnimation.cpp) · [`game/src/audio/GameAudio.cpp`](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/audio/GameAudio.cpp) · [`game/src/net/GameAppMatch.cpp`](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/net/GameAppMatch.cpp)

---

### AUD-F15 · Keine individuellen Handles/Loop-Lifetimes

**P1** **Prüfung offen**

**Ist / Nachweis:** play liefert bool; kein Update/Stop/Loop/Emitter-Vertrag.

**Repro / Testidee:** Eine laufende Loop-Voice mit stale Handle nach Slot-Reuse ansprechen und World Reset testen.

**Soll / Lösung:** Generational Handles, Scope, Logical/Physical/Tail, validierte Parameter Commands.

**Regression:** AUD-T09, AUD-T10, AUD-T15, AUD-T25.

- [ ] Repro auf exakter Revision ausführen
- [ ] Ist/Soll und Trace dokumentieren
- [ ] Fix/Consumer-Test und Abnahme belegen

↳ [ENG · P1 · AUD-05 · AUD-P05e · Generational Voice Handles und vollständigen Playback-Lifecycle implementieren](../tasks/AUD.md#eng-ce4abf24)
AUD-T08–10, T15: kontrolliertes individuelles Playback ohne stale handles.

↳ [ENG · P1 · AUD-05 · AUD-P05g · Logische Sound Instances und Virtualized Loop Playback entwickeln](../tasks/AUD.md#eng-5cb17e29)
AUD-T10, T15, T34: Loop-Kontinuität und bounded Lifetime.

↳ [NEM · P0 · AUD-01 · AUD-P02d · Audio-World-/Life-Reset und alte Voice-Lifetimes kontrollieren](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/AUD.md#nem-7ed6d641)
AUD-T15: kein unbeabsichtigter alter World-/Life-Sound nach Wechsel.

**Quelle:** [`engine/include/novacore/platform/AudioOutput.hpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/include/novacore/platform/AudioOutput.hpp) · [`engine/src/platform/AudioOutput.cpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/platform/AudioOutput.cpp) · [`game/src/audio/GameAudio.cpp`](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/audio/GameAudio.cpp) · [`game/src/GameApp.cpp`](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/GameApp.cpp) · [`game/src/net/GameAppMatch.cpp`](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/net/GameAppMatch.cpp)

---

### AUD-F16 · Kein Audio Decoder/Cooker im produktiven Pfad

**P1** **Prüfung offen**

**Ist / Nachweis:** 12 Clips werden bei GameAudio::open synthetisiert; miniaudio ist in vcpkg und Integrationsdoku deklariert, nicht als laufender Consumer belegt.

**Repro / Testidee:** Gültiges WAV/FLAC und beschädigten Header über einen geplanten Decoder-Piloten laden; tatsächliche Buildabhängigkeiten kontrollieren.

**Soll / Lösung:** AST Audio Asset Types, bounded Decoder, Recipe/DDC, Provenance, immutable Leases; synthetische Bank als Referenz erhalten.

**Regression:** AUD-T01, AUD-T29, AUD-T30.

- [ ] Repro auf exakter Revision ausführen
- [ ] Ist/Soll und Trace dokumentieren
- [ ] Fix/Consumer-Test und Abnahme belegen

↳ [ENG · P1 · AUD-04 · AUD-P05a · SoundAsset- und SoundEvent-Schemas in AST integrieren](../tasks/AUD.md#eng-8f890544)
AUD-T29–30, T35: keine parallele Registry, versionierte validierte Audio Assets.

↳ [ENG · P1 · AUD-04 · AUD-P05b · Bounded Audio Decoder und Offline-Cook-Rezepte entwickeln](../tasks/AUD.md#eng-b16f5a2b)
AUD-T29–30: kein Partial Publish, unterstützte Formate und Limits dokumentiert.

↳ [ENG · P1 · AUD-04 · AUD-P05c · Shared Audio-Clip-Cache und revisionssichere Leases anbinden](../tasks/AUD.md#eng-e78a0f0c)
AUD-T09, T15, T30, T31: keine veralteten Pointer, keine unnötigen Clipkopien.

↳ [NEM · P1 · AUD-04 · AUD-P05d · Synthetische Referenz-Cues und authored Sound Library über AST konsumieren](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/AUD.md#nem-665d458e)
AUD-T01, T29–30, T35: funktionierende Bank mit klarer Provenance; keine erfundene Art-Abnahme.

**Quelle:** [`game/src/audio/GameAudio.cpp`](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/audio/GameAudio.cpp) · [`game/include/nemisis/audio/GameAudio.hpp`](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/include/nemisis/audio/GameAudio.hpp) · [`vcpkg.json`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/vcpkg.json) · [miniaudio Manual](https://miniaud.io/docs/manual/)

---

### AUD-F17 · Keine Audio Settings im Game-Vertrag

**P1** **Prüfung offen**

**Ist / Nachweis:** GameSettings enthält Mouse, Controller, Gameplay und Video; UserSettingsPersistence hat keine Audio-Parameter.

**Repro / Testidee:** Alte Settings laden, neue Audio-Optionen speichern und erneut laden, tatsächlichen Mixer-Gain prüfen.

**Soll / Lösung:** Bestehende Settings/Persistenz erweitern; finite Werte, alte Defaults, Device/Mode, Mute und Dynamic Range.

**Regression:** AUD-T32, AUD-T33.

- [ ] Repro auf exakter Revision ausführen
- [ ] Ist/Soll und Trace dokumentieren
- [ ] Fix/Consumer-Test und Abnahme belegen

↳ [NEM · P1 · AUD-05 · AUD-P05j · Audio Settings in GameSettings und bestehende Persistenz integrieren](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/AUD.md#nem-2632c508)
AUD-T33: gespeicherte Einstellungen wirken tatsächlich im Mixer; keine Audio-Settings im autoritativen Gameplay-Manifest.

↳ [ENG · P1 · AUD-05 · AUD-P05h · Hierarchische Audio Busse und typisierten DSP Graph entwickeln](../tasks/AUD.md#eng-71b80897)
AUD-T32, T34: korrekter Mix, bounded Graph und keine unerlaubten Callback-Allokationen.

**Quelle:** [`game/include/nemisis/settings/GameSettings.hpp`](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/include/nemisis/settings/GameSettings.hpp) · [`game/src/settings/UserSettingsPersistence.cpp`](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/settings/UserSettingsPersistence.cpp) · [`game/src/GameApp.cpp`](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/GameApp.cpp) · [`engine/src/platform/AudioOutput.cpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/platform/AudioOutput.cpp) · [miniaudio Manual](https://miniaud.io/docs/manual/)

---

### AUD-F18 · Reset löscht nur Cue History

**P1** **Prüfung offen**

**Ist / Nachweis:** GameAudio::resetEvents() setzt history_={} und stoppt keine Streams; bei Range-/Match-Wechsel aufgerufen.

**Repro / Testidee:** Langen Referenzclip/Loop starten, World/Life wechseln, alte Commands nachreichen.

**Soll / Lösung:** World/Match/Life Scope, kontrollierte Retire/Fade Policy; UI/Music getrennt, keine veralteten One-shots.

**Regression:** AUD-T09, AUD-T15.

- [ ] Repro auf exakter Revision ausführen
- [ ] Ist/Soll und Trace dokumentieren
- [ ] Fix/Consumer-Test und Abnahme belegen

↳ [NEM · P0 · AUD-01 · AUD-P02d · Audio-World-/Life-Reset und alte Voice-Lifetimes kontrollieren](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/AUD.md#nem-7ed6d641)
AUD-T15: kein unbeabsichtigter alter World-/Life-Sound nach Wechsel.

↳ [ENG · P1 · AUD-05 · AUD-P05e · Generational Voice Handles und vollständigen Playback-Lifecycle implementieren](../tasks/AUD.md#eng-ce4abf24)
AUD-T08–10, T15: kontrolliertes individuelles Playback ohne stale handles.

↳ [ENG · P0 · AUD-03 · AUD-P04d · Audio Device State Machine und Formatwechsel im neuen Backend integrieren](../tasks/AUD.md#eng-96bee80a)
AUD-T03–05, T15: reproduzierbare Recovery ohne Hänger oder Replay alter One-shots.

**Quelle:** [`game/src/audio/GameAudio.cpp`](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/audio/GameAudio.cpp) · [`game/src/GameApp.cpp`](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/GameApp.cpp) · [`game/src/net/GameAppMatch.cpp`](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/net/GameAppMatch.cpp) · [`engine/include/novacore/platform/AudioOutput.hpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/include/novacore/platform/AudioOutput.hpp) · [`engine/src/platform/AudioOutput.cpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/platform/AudioOutput.cpp) · [SDL_GetAudioDeviceFormat](https://wiki.libsdl.org/SDL3/SDL_GetAudioDeviceFormat)

---

### AUD-F19 · audio_queued ist kein Hörnachweis

**P1** **Prüfung offen**

**Ist / Nachweis:** GameAppMatch MATCH_FEEDBACK meldet bitset der erfolgreichen play-Aufrufe.

**Repro / Testidee:** Queue Acceptance, Mixer Cursor, Device Submission und physische Ausgabe mit separaten Tracepunkten vergleichen.

**Soll / Lösung:** Eindeutige Statusnamen, Software-Trace und Loopback getrennt; keine Audio-Latenz aus CTest-Laufzeit.

**Regression:** AUD-T34, AUD-T36.

- [ ] Repro auf exakter Revision ausführen
- [ ] Ist/Soll und Trace dokumentieren
- [ ] Fix/Consumer-Test und Abnahme belegen

↳ [ENG · P0 · AUD-00 · AUD-P01a · AudioOutput-Baseline und Offline-/Device-Diagnostik erfassen](../tasks/AUD.md#eng-45c1446c)
AUD-T01–05, T06–08: Baseline reproduzierbar, keine behauptete Hardwareabnahme aus Headless-CI.

↳ [ENG · P1 · AUD-11 · AUD-P01c · Audio Trace, Mixer-Metriken und blockbasierte Echtzeit-Diagnostics bereitstellen](../tasks/AUD.md#eng-d23fe0df)
AUD-T34, T36: keine Audio-Performance-Behauptung nur aus CTest-Zeit oder Queue Acceptance.

↳ [NEM · P0 · AUD-12 · AUD-P10f · Nemisis 6v6 Spatial-/Movement-Audio und Consumer-Abnahme durchführen](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/AUD.md#nem-253bc594)
AUD-T21–28, T33–36: tatsächliche Spielabnahme; 165 FPS nicht aus Audiobudget ableiten.

**Quelle:** [`engine/src/platform/AudioOutput.cpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/platform/AudioOutput.cpp) · [`engine/include/novacore/platform/AudioOutput.hpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/include/novacore/platform/AudioOutput.hpp) · [`tests/game_audio_tests.cpp`](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/tests/game_audio_tests.cpp) · [`CMakeLists.txt`](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/CMakeLists.txt) · [CI Ubuntu Job 145109750763](https://github.com/YoungJibbit95/Nemisis/actions/runs/47352905805/job/145109750763) · [CI Windows Job 145109750548](https://github.com/YoungJibbit95/Nemisis/actions/runs/47352905805/job/145109750548) · [`game/src/audio/GameAudio.cpp`](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/audio/GameAudio.cpp)

---

### AUD-F20 · Fehlende Audio-Performance-Diagnostics

**P1** **Prüfung offen**

**Ist / Nachweis:** Keine gemeinsame Callback-, Underrun-, Voice-, Decode- oder Device-Latenz-Metrik in AudioOutput/GameAudio.

**Repro / Testidee:** Saturierte Voice Pool/Decoder-Hitch und Device Reconfig im Trace mit festen Budgets testen.

**Soll / Lösung:** CORE Trace API, RT-geeignete Counter-Übergabe, P50/P95/P99/max, Queue High Water und Fehlerklassifizierung.

**Regression:** AUD-T31, AUD-T34, AUD-T36.

- [ ] Repro auf exakter Revision ausführen
- [ ] Ist/Soll und Trace dokumentieren
- [ ] Fix/Consumer-Test und Abnahme belegen

↳ [ENG · P1 · AUD-11 · AUD-P01c · Audio Trace, Mixer-Metriken und blockbasierte Echtzeit-Diagnostics bereitstellen](../tasks/AUD.md#eng-d23fe0df)
AUD-T34, T36: keine Audio-Performance-Behauptung nur aus CTest-Zeit oder Queue Acceptance.

↳ [ENG · P0 · AUD-12 · AUD-P01d · Audio Engine Contract-, Device- und Real-time-Soak-Gates abnehmen](../tasks/AUD.md#eng-0ddfb433)
Production Gate: Offline Contracts, Device Functionality und Performance einzeln belegt; optionale HRTF nur bei tatsächlicher Abnahme.

↳ [STU · P1 · AUD-11 · AUD-P10e · Audio Diagnostics in bestehende Trace-/Memory-Ansichten einbinden](../../studio/tasks/AUD.md#stu-cabfb3db)
AUD-T34–35: Diagnostics bis zur zuständigen Runtime-Phase nachvollziehbar.

**Quelle:** [`engine/src/platform/AudioOutput.cpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/platform/AudioOutput.cpp) · [`game/src/audio/GameAudio.cpp`](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/audio/GameAudio.cpp) · [`game/src/net/GameAppMatch.cpp`](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/net/GameAppMatch.cpp) · [`tests/game_audio_tests.cpp`](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/tests/game_audio_tests.cpp) · [`CMakeLists.txt`](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/CMakeLists.txt) · [CI Ubuntu Job 145109750763](https://github.com/YoungJibbit95/Nemisis/actions/runs/47352905805/job/145109750763) · [CI Windows Job 145109750548](https://github.com/YoungJibbit95/Nemisis/actions/runs/47352905805/job/145109750548) · [`tools/world_editor/CMakeLists.txt`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/CMakeLists.txt)

---

### AUD-F21 · Keine Acoustic World

**P1** **Prüfung offen**

**Ist / Nachweis:** Kein Listener/Emitter, Occlusion, Acoustic Material, Room, Reverb oder Probe Consumer im Audio-Pfad nachgewiesen.

**Repro / Testidee:** Outdoor, geschlossener Raum, verbundene Räume und dynamischer Türwechsel; falsche World Revision und unsichtbare Gameplay Boundary prüfen.

**Soll / Lösung:** Separate Acoustic Geometry Policy; PHY/WLD Queries außerhalb Callback, Reverb Sends, optional Steam Audio/Bake.

**Regression:** AUD-T26, AUD-T27, AUD-T28, AUD-T34.

- [ ] Repro auf exakter Revision ausführen
- [ ] Ist/Soll und Trace dokumentieren
- [ ] Fix/Consumer-Test und Abnahme belegen

↳ [ENG · P1 · AUD-08 · AUD-P08a · Akustische Material- und Geometry-Policies im World Contract ergänzen](../tasks/AUD.md#eng-0f13a5fb)
AUD-T26–28: keine implizite akustische Wand aus reinem Gameplay Collider.

↳ [ENG · P1 · AUD-08 · AUD-P08b · Budgetierte Direct Sound-/Occlusion-Queries außerhalb des Audio-Pfads entwickeln](../tasks/AUD.md#eng-de2be121)
AUD-T26, T34: gültige akustische Updates ohne blockierende Mixer-Arbeit.

↳ [ENG · P1 · AUD-08 · AUD-P08c · Acoustic Rooms, Portals und Reverb Sends integrieren](../tasks/AUD.md#eng-a38439a8)
AUD-T27, T34: kontrollierte Raumübergänge und bounded DSP-Tails.

↳ [ENG · P2 · AUD-08 · AUD-P08d · Steam Audio Acoustic Bake und versionierte Probe Cells evaluieren](../tasks/AUD.md#eng-67984852)
AUD-T28, T34: optionale Adoption erst nach Bake-/Runtime-/Licensing-Gate.

**Quelle:** [`engine/include/novacore/physics/CharacterController.hpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/include/novacore/physics/CharacterController.hpp) · [Steam Audio C API](https://valvesoftware.github.io/steam-audio/doc/capi/)

---

### AUD-F22 · Keine Streaming-/Music-/Ambient-Residency

**P2** **Prüfung offen**

**Ist / Nachweis:** Aktuelle API maximal 1 s PCM; keine allgemeinen Loop-/Streaming-/Region-Contracts.

**Repro / Testidee:** Längere Testdatei, künstliche Storage-Hitches, Map-Wechsel und Cell Eviction testen.

**Soll / Lösung:** AST/VFS Range Reads, Decoder Ring Buffer, bounded Underrun Policy, gemeinsame WLD Cells/Leases; Music optional.

**Regression:** AUD-T10, AUD-T15, AUD-T30, AUD-T31.

- [ ] Repro auf exakter Revision ausführen
- [ ] Ist/Soll und Trace dokumentieren
- [ ] Fix/Consumer-Test und Abnahme belegen

↳ [ENG · P1 · AUD-09 · AUD-P09a · Bounded Audio Streaming und Decoder Ring Buffers integrieren](../tasks/AUD.md#eng-d7425744)
AUD-T31, T34: bounded IO und kontrollierter Underrun mit Telemetry.

↳ [ENG · P1 · AUD-09 · AUD-P09b · Audio Environment Regions und World Cell Residency anbinden](../tasks/AUD.md#eng-b1f52599)
AUD-T15, T27–31: keine zweite World Clock oder Asset-Residency.

↳ [NEM · P2 · AUD-09 · AUD-P09d · Optionalen Music-/Menu-Audio-Consumer entwickeln und validieren](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/AUD.md#nem-f3e8315b)
AUD-T31–33: Music getrennt vom Gameplay, Produkt-/Sound-Design-Freigabe offen.

**Quelle:** [miniaudio Manual](https://miniaud.io/docs/manual/) · [`engine/include/novacore/platform/AudioOutput.hpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/include/novacore/platform/AudioOutput.hpp) · [`game/src/audio/GameAudio.cpp`](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/audio/GameAudio.cpp) · [`game/include/nemisis/settings/GameSettings.hpp`](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/include/nemisis/settings/GameSettings.hpp)

---

### AUD-F23 · Studio Audio Authoring nicht nachgewiesen

**P2** **Prüfung offen**

**Ist / Nachweis:** World Editor CMake registriert Character und Diagnostics, kein Audio Workspace; vorhandene UI-/Runtime-Werkzeuge erweitern.

**Repro / Testidee:** Audio Asset -> Sound Event -> World Emitter -> Save/Reopen -> tatsächlicher Game Playtest; Native UI getrennt prüfen.

**Soll / Lösung:** Content Browser, Event/Surface Editor, Mixer, Spatial-/Acoustic Inspector und gemeinsame Preview Runtime.

**Regression:** AUD-T35, AUD-T36.

- [ ] Repro auf exakter Revision ausführen
- [ ] Ist/Soll und Trace dokumentieren
- [ ] Fix/Consumer-Test und Abnahme belegen

↳ [STU · P1 · AUD-11 · AUD-P10a · Sound Browser und Waveform Preview in bestehenden Content-Bereich integrieren](../../studio/tasks/AUD.md#stu-402cb1ef)
AUD-T29–30, T35: kein unabhängiger Studio-only Decoder oder Mixer.

↳ [STU · P1 · AUD-11 · AUD-P10b · Sound Event Designer und Surface-/Action-Mapping authoren](../../studio/tasks/AUD.md#stu-0c25fcd6)
AUD-T23, T25, T35: authoring-to-runtime Parität.

↳ [STU · P1 · AUD-11 · AUD-P10c · Mixer-, Attenuation- und Voice-Inspector in Studio integrieren](../../studio/tasks/AUD.md#stu-9861331c)
AUD-T18–20, T32–35: tatsächliche Daten, keine dekorativen fiktiven Live-Werte.

↳ [STU · P1 · AUD-11 · AUD-P10d · Acoustic Region-, Emitter- und Room-Authoring in World Workspace integrieren](../../studio/tasks/AUD.md#stu-b3a7c3d8)
AUD-T26–28, T35: World-/Audio-Revisionen konsistent, kein eigener Studio-Acoustic-Solver.

↳ [STU · P1 · AUD-11 · AUD-P10e · Audio Diagnostics in bestehende Trace-/Memory-Ansichten einbinden](../../studio/tasks/AUD.md#stu-cabfb3db)
AUD-T34–35: Diagnostics bis zur zuständigen Runtime-Phase nachvollziehbar.

↳ [STU · P0 · AUD-12 · AUD-P10g · Audio Studio-to-Game-Roundtrip und native Owner-Abnahme durchführen](../../studio/tasks/AUD.md#stu-9c036666)
AUD-T35–36: kein grünes UI-/Hardware-Gate allein durch statische Workspace-Validierung.

**Quelle:** [`tools/world_editor/CMakeLists.txt`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/CMakeLists.txt) · [miniaudio Manual](https://miniaud.io/docs/manual/) · [`game/include/nemisis/audio/GameAudio.hpp`](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/include/nemisis/audio/GameAudio.hpp) · [Steam Audio C API](https://valvesoftware.github.io/steam-audio/doc/capi/)

---

### AUD-F24 · Voice Chat ist ein separater offener Medienpfad

**P2** **Prüfung offen**

**Ist / Nachweis:** Kein Voice Chat Consumer im untersuchten Code; keine bereits beschlossene Produktfunktion.

**Repro / Testidee:** Nur nach Scope-/Privacy-Freigabe isolierte Capture-/Codec-/Transport-/Jitter-Fixtures und Mute/Block/Report testen.

**Soll / Lösung:** Opus als optionaler Kandidat mit geschützter NET Session, erlaubter Capture, sichtbarer Aktivität, PTT und Moderation; kein Blocker für normales Gameplay Audio.

**Regression:** AUD-T34, AUD-T36.

- [ ] Repro auf exakter Revision ausführen
- [ ] Ist/Soll und Trace dokumentieren
- [ ] Fix/Consumer-Test und Abnahme belegen

↳ [NEM · P2 · AUD-10 · AUD-P09g · Separaten optionalen Voice-Chat-Medienpfad evaluieren](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/AUD.md#nem-0a70d43d)
Optionale R&D-Abnahme, keine Voice-Chat-Freigabe als Bedingung für reguläre Audio-Production Acceptance.

**Quelle:** [Opus](https://opus-codec.org/) · [miniaudio Manual](https://miniaud.io/docs/manual/)

### Quellen & Keywords (AUD)

[`engine/src/platform/AudioOutput.cpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/platform/AudioOutput.cpp) · [`engine/include/novacore/platform/AudioOutput.hpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/include/novacore/platform/AudioOutput.hpp) · [`game/src/audio/GameAudio.cpp`](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/audio/GameAudio.cpp) · [`game/include/nemisis/audio/GameAudio.hpp`](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/include/nemisis/audio/GameAudio.hpp) · [`tests/game_audio_tests.cpp`](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/tests/game_audio_tests.cpp) · [`CMakeLists.txt`](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/CMakeLists.txt) · [CI Ubuntu Job 145109750763](https://github.com/YoungJibbit95/Nemisis/actions/runs/47352905805/job/145109750763) · [CI Windows Job 145109750548](https://github.com/YoungJibbit95/Nemisis/actions/runs/47352905805/job/145109750548) · [miniaudio Manual](https://miniaud.io/docs/manual/) · [Steam Audio C API](https://valvesoftware.github.io/steam-audio/doc/capi/)

Keywords: AUD, Audio Engine, Events, Sample Clock, Voice Lifetime, Surface Audio, Spatialization, HRTF, Acoustics, Mixer, Studio.

---

<a name="kapitel-18"></a>

## 🐛 STU · Prüfrisiken und Codebefunde · Novacore

Fachanalyse 06.12.2026 · Engine `b1d639714f68d0d472e1cf8e9c56786522a390ef` · Game `2abcee7e51987c221c7bb60c9b6f2874d54ce116` · beide Game/UI-Pins `4957f2de14a10a8a49c74bc18d77e3904e5375bf`. Dokumentation 07.12.2026.

**Offene Prüfpunkte** · Vollständiges Register STU-F01–24 in Novacore Studio / Bugs & Regressionen. 8 für diese Note relevante Befunde. Keine pauschale Behauptung, dass alle Risiken bereits in der App reproduziert wurden.

| ID | Priorität | Art | Thema |
| --- | --- | --- | --- |
| STU-F02 | P0 | belegte Revisionsdifferenz | Main/Pinned Studio Schema-Parität |
| STU-F14 | P1 | Codebefund / Performance-Risiko | UI-Texture Upload QueueWaitIdle |
| STU-F15 | P1 | Architekturgrenze | Ein zentraler Viewport |
| STU-F16 | P1 | Codebefund / Stale Preview | Preview ID ohne vollständige Content Revision |
| STU-F17 | P1 | Codebefund / Skalierung | WorldMeshResources Refresh im Frame |
| STU-F19 | P1 | Codebefund / Performance-Risiko | CPU Skinning im Character Preview |
| STU-F21 | P1 | Consumer-Lücke | Grip-Profile nicht durchgehend im Game konsumiert |
| STU-F22 | P1 | Messlücke | Diagnostics nur Teil-Profiler |

---

### STU-F02 · Main/Pinned Studio Schema-Parität

**P0** · belegte Revisionsdifferenz · offen

**Beobachtung / Auswirkung:** Engine Main unterstützt Schema 4 / optionalen Mesh blocksMovement Override; Game/UI-Pin nur Schema 1–3. Main StudioPanels und EditorSession unterscheiden sich; StudioDrawData identisch; Character-Probe fordert auf Main indexedDraws.

**Reproduktion / Prüfschritt:** Dateien an beiden SHAs vergleichen, Schema-3 und Schema-4 Working Copy am tatsächlich gepinnten Consumer öffnen und check-map/Collision prüfen.

**Lösungsvorschlag:** Capability Preflight, WLD-01 und #128-Gates verwenden; kein stiller Pinwechsel, kein falsches Supported/Active.

**Regression:** STU-T04–05.

↳ [STU · P0 · STU-00 · STU-P01c · Studio Capability- und Revisions-Preflight vor Authoring ergänzen](../../studio/tasks/STU.md#stu-1d0b022a)
STU-T04–05: inkompatibler Consumer sichtbar abgelehnt; kein automatischer Repin.

↳ [ENG · P0 · WLD-01 · WLD-P02a · World-Schema- und Consumer-Capabilities explizit verhandeln](../tasks/WLD.md#eng-8a00365f)
World schema capability in Studio Preflight für Main/Pinned Game/Editor explizit anzeigen, unsupported edit blockieren.

↳ [NEM · P0 · WLD-01 · WLD-P02c · World-Schema-4-Consumer-Gate am tatsächlichen Game-/Studio-Pin durchführen](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/WLD.md#nem-743e66c1)
Schema-4 Gate auch als geladene World/GameplayManifest Identity im tatsächlichen Playtest melden, kein stiller Pinwechsel.

↳ [STU · P0 · #128 Mesh-Box-Kollision am Kandidaten prüfen](../../studio/tasks/BASE.md#stu-a7d8fd76)
Engine Main Schema 4 vs. gepinnter Game Schema 3 sichtbar prüfen; Preview Inspector allein gilt nicht als KCC-Nachweis.

---

### STU-F14 · UI-Texture Upload QueueWaitIdle

**P1** · Codebefund / Performance-Risiko · offen

**Beobachtung / Auswirkung:** VulkanUiRenderer::upload erzeugt staging/command buffer und wartet auf vkQueueWaitIdle. 256 descriptors, per-slot retention und buffers vorhanden. Kein gemessener Studio-Hitch.

**Reproduktion / Prüfschritt:** Cold Font/Thumbnail/Preview Upload und warm unchanged frame messen, Texture churn, resize und fence lifetime stressen.

**Lösungsvorschlag:** RND-02 Upload Scheduler und bounded descriptor/texture budgets nutzen; kein zweiter GPU-Uploader.

**Regression:** STU-T20–21,24.

↳ [ENG · P1 · STU-03 · STU-P04a · Vulkan UI-Texturen an gemeinsamen RND Upload Scheduler anbinden](../tasks/STU.md#eng-aab411d4)
STU-T21, T24: kein ungeplanter QueueWaitIdle im vereinbarten Warm Path; RND bleibt GPU-Owner.

↳ [ENG · P1 · STU-03 · STU-P03g · UI Texture Handles und Draw-Packet-Budgets für echte Preview-Ressourcen erweitern](../tasks/STU.md#eng-ed2e9def)
STU-T20–21, T24, T32: gemeinsame UI API ohne Vulkan-Typen in Studio/Game.

↳ [ENG · P0 · RND-02 · Mesh- und Textur-Uploads asynchron batchen](../tasks/RND.md#eng-484037e2)
VulkanUiRenderer::upload als spezifischen UI-Consumer des gemeinsamen Schedulers migrieren: vkQueueWaitIdle im vereinbarten Warm Path eliminieren, cold/warm separat messen.

↳ [ENG · P0 · RND-01 · GPU-Allokation, Speicherbudget und Retirement vereinheitlichen](../tasks/RND.md#eng-7a184f4b)
UI Texture und Offscreen RenderTarget Leases bis tatsächlicher Slot-Fence; Descriptor-/Texture-/VRAM-Budget getrennt erfassen.

---

### STU-F15 · Ein zentraler Viewport

**P1** · Architekturgrenze · offen

**Beobachtung / Auswirkung:** EditorApplication wählt einen RenderFrameInfo für aktiven Workspace; AssetPreview camera berücksichtigt Position der zentralen Dockregion, keine allgemeine unabhängige Multi-target Preview.

**Reproduktion / Prüfschritt:** World/Asset/Character view mit resize und shown revision; einzelnes offscreen target gegen Referenz vergleichen.

**Lösungsvorschlag:** RND RenderTarget API + Studio ViewportService; zunächst ein unabhängiges Asset Preview, später 2/4 views budgetiert evaluieren.

**Regression:** STU-T17–18,20–24.

↳ [ENG · P1 · STU-04 · STU-P04b · Backendneutrale Offscreen Preview Render Targets als RND-Consumer bereitstellen](../tasks/STU.md#eng-04ea9a16)
STU-T20–24, T32: ein echter unabhängiger Preview Target ohne eigenen Vulkan-Renderer.

↳ [STU · P1 · STU-04 · STU-P04e · Viewport Service mit unabhängiger Camera und gültiger Input-Revision integrieren](../../studio/tasks/STU.md#stu-c35f0efd)
STU-T17–18, T22–24: unabhängige Preview mit exakter Input-Zuordnung.

↳ [STU · P2 · STU-04 · STU-P04g · Mehrere Viewports und Dirty Rendering als begrenzten Pilot evaluieren](../../studio/tasks/STU.md#stu-93f3fe4f)
STU-T24, T36: messbarer Nutzen und budgetierte Viewports; keine Produktivzusage vor Benchmark.

---

### STU-F16 · Preview ID ohne vollständige Content Revision

**P1** · Codebefund / Stale Preview · offen

**Beobachtung / Auswirkung:** AssetPreview open gleicher ID early return; CharacterPreview resume gleicher ID mit poseReady. Reimport derselben ID kann alte Preview behalten.

**Reproduktion / Prüfschritt:** Asset unveränderte ID mit neuer Revision, in-flight Import, suspend/resume, close und device recreate prüfen.

**Lösungsvorschlag:** Asset GUID/ContentRevision + Request/PreviewSession/DocumentRevision, Lease und Cancellation; keine alte Publication.

**Regression:** STU-T22–24.

↳ [STU · P1 · STU-04 · STU-P04d · Preview-Session- und Asset-Revision-Lifetime vereinheitlichen](../../studio/tasks/STU.md#stu-1732e40b)
STU-T22–24, T27: richtige Revision, keine verwaisten Handles oder unerwarteten Working-State-Verluste.

↳ [STU · P1 · STU-04 · STU-P04c · Cancellable Preview Request Service über AST und CORE aufbauen](../../studio/tasks/STU.md#stu-30e0c0f1)
STU-T22–24: UI bleibt bedienbar, stale Results ersetzen nie die gültige Preview.

↳ [ENG · P1 · AST-07 · Transaktionalen Reimport und Hot Reload mit Revision Swap entwickeln](../tasks/AST.md#eng-b3510e93)
Cancellable Reimport/Preview A→B→A und same GUID/new revision; Kandidat erst nach CPU/GPU-Validation publizieren.

---

### STU-F17 · WorldMeshResources Refresh im Frame

**P1** · Codebefund / Skalierung · offen

**Beobachtung / Auswirkung:** refresh scannt World Objects, bildet wanted keys und ensure kann importieren; maximal 256 distinct resource keys. Material-/Tiling-Varianten können extra Ressourcen erzeugen.

**Reproduktion / Prüfschritt:** Unveränderte World, Transform-only edit, texture edit, placement, delete und undo bei 17/100/1000/10000 Objekten profilieren.

**Lösungsvorschlag:** Dirty Dependency Deltas, AST shared Geometry und Lease, RND persistent Render Scene; vollständiger Refresh als Referenz.

**Regression:** STU-T22–25.

↳ [STU · P1 · STU-05 · STU-P04h · WorldMeshResources auf revisionsbasierte Dirty- und Dependency-Deltas umstellen](../../studio/tasks/STU.md#stu-bb7db904)
STU-T22–25: gültige Resource Counts und messbarer Warm-Path ohne redundanten Import.

↳ [ENG · P0 · AST-02 · AST-P03 · Shared Geometry ohne Material-/Tiling-Kopien](../tasks/AST.md#eng-aff4cbc1)
Studio Surface/Tiling-Varianten und Mesh Resource Keys auf shared geometry/material handles migrieren; tatsächliche Geometry copies messen.

↳ [ENG · P1 · WLD-07 · WLD-P07a · World-Instance-Extraction an persistente RND Scene anbinden](../tasks/WLD.md#eng-32dc42eb)
Editor Dirty Object/Dependency Delta an WLD Render Extraction anbinden; keine full scene rebuild bei unveränderter World.

---

### STU-F19 · CPU Skinning im Character Preview

**P1** · Codebefund / Performance-Risiko · offen

**Beobachtung / Auswirkung:** CharacterPreview nutzt skinGltfMesh und dynamic vertex updates; genau ein importierter Skin. Game hat gemeinsamen GPU-Palette-Pfad, Editor nutzt ihn noch nicht allgemein.

**Reproduktion / Prüfschritt:** Bind pose, scrub, playback, drag und suspend/resume CPU vs. GPU unter identischen Asset-/Pose-Revisionsdaten vergleichen.

**Lösungsvorschlag:** ANM PoseRevision/Palette und RND-06 verwenden; CPU als Referenz/Fallback; Single-Skin-Limit explizit anzeigen.

**Regression:** STU-T24,27–28,36.

↳ [STU · P1 · STU-07 · STU-P06c · Character Preview auf gemeinsame GPU-Palette und CPU-Referenz integrieren](../../studio/tasks/STU.md#stu-3b66a4d5)
STU-T24, T27–28, T36: echter gemeinsamer Skinning Consumer, CPU-Referenz bleibt erhalten.

↳ [ENG · P1 · ANM-08 · ANM-P08a · Skinned PoseRevision, Palette Mapping und GPU-Fallback-Consumer härten](../tasks/ANM.md#eng-40870f5e)
Studio Character Preview nutzt gleiche Palette Mapping/PoseRevision, CPU skinGltfMesh als numerische Referenz; verify suspend/resume and vertex update.

↳ [STU · P1 · ANM-10 · ANM-P10e · Gemeinsame Pose-, Skinning- und IK-Diagnostics im Character Workspace](../../studio/tasks/ANM.md#stu-8a2346e1)
Pose-/IK-/Skinning-Metriken aus tatsächlicher Preview- und Game-Revision; CPU/GPU-Fallback getrennt messen.

---

### STU-F21 · Grip-Profile nicht durchgehend im Game konsumiert

**P1** · Consumer-Lücke · offen

**Beobachtung / Auswirkung:** CharacterGrip sucht configs/characters/*.grip.json, handJoint/socket, marker, clip, offset und rotation, Save/Revert real; allgemeiner loadGripProfile-Consumer im Game nicht nachgewiesen.

**Reproduktion / Prüfschritt:** A1/Project Rig und passende Item Definition im Studio editieren, save/reopen, Game mit exakt gleicher Asset/Grip/pose revision vergleichen.

**Lösungsvorschlag:** ANM-07/10 und #128-Consumer-Gate wiederverwenden, gemeinsamer First-/Third-Person Preview und actual Game Consumer.

**Regression:** STU-T26–27,36.

↳ [STU · P1 · STU-07 · STU-P06b · First-/Third-Person Preview-Perspektiven auf gemeinsamen Rig- und Camera-Vertrag anbinden](../../studio/tasks/STU.md#stu-46c2d39c)
STU-T26–27, T36: tatsächlicher Studio-to-Nemisis-Rig-Roundtrip, keine Mock-Pose.

↳ [STU · P1 · STU-07 · STU-P06a · Character-Archetype-Assembly als gemeinsames Document und Editor Workflow integrieren](../../studio/tasks/STU.md#stu-4395fa67)
STU-T26, T31, T36: echtes zusammengesetztes Character-Archetype-Asset; kein zweiter Character Motor.

↳ [STU · P0 · #128 Grip-Offsets am Kandidaten prüfen](../../studio/tasks/BASE.md#stu-d356f998)
Grip Dirty State bei sauberer Map, Close/Open, Catalog Revision und Save Failure prüfen; keine unbemerkte Verwerfung. Tatsächlicher ANM Game-Consumer separat.

↳ [ENG · P1 · ANM-07 · ANM-P07a · GripProfile zu versioniertem Attachment-/Constraint-Asset erweitern](../tasks/ANM.md#eng-7f64a097)
Grip/Attachment Schema über registrierten persistenten Document-Type mit shared Dirty/Save/Undo und source revision authoren.

---

### STU-F22 · Diagnostics nur Teil-Profiler

**P1** · Messlücke · offen

**Beobachtung / Auswirkung:** 180 Frameintervalle, CPU/GPU, Resources, Project/Device. Chart misst aufeinanderfolgende Submissions im Diagnostics Workspace; kein kontinuierlicher gesamter Game-/Server-Trace.

**Reproduktion / Prüfschritt:** World/Character workload aufzeichnen, wechseln, Source und timestamp/validity vergleichen; Game/Server separat.

**Lösungsvorschlag:** CORE Trace-/Metrics-API, bounded history und source namespaces; Labs auf gemeinsamen Fixtures, keine fiktiven Werte.

**Regression:** STU-T25,35–36.

↳ [STU · P1 · STU-10 · STU-P09a · Workspace-unabhängigen Diagnostics Capture und Source-Identität integrieren](../../studio/tasks/STU.md#stu-fc29c453)
STU-T25, T36: echte vergleichbare traces mit Source Identity, keine Mock-Metriken.

↳ [STU · P1 · STU-10 · STU-P09b · Gemeinsamen Laboratory Fixture Runner und Trace-Navigation integrieren](../../studio/tasks/STU.md#stu-a2d46810)
STU-T31, T35–36: gemeinsame Laboratory Infrastruktur, Fachsimulationen bleiben kanonisch.

↳ [ENG · P1 · CORE-10 · CORE-P10b · Gemeinsame Trace-/Metrics-API und CPU Critical Path messen](../tasks/CORE.md#eng-1fb8628e)
Workspace-unabhängige bounded Metrics und traces mit Prozess/World/Frame/Tick/Revision/Device, unavailable statt erfundenem 0.

↳ [STU · P1 · CORE-10 · CORE-P10e · Memory Inspector, Job Timeline und System Graph in Diagnostics integrieren](../../studio/tasks/CORE.md#stu-5efcc7e3)
Memory/Job/System Graph Diagnostics beobachtet auch inaktive Workspaces, tatsächliche source/time validity erhalten.

### 🔗 Quellen und Keywords · STU

Fachanalyse 06.12.2026 · Engine `b1d639714f68d0d472e1cf8e9c56786522a390ef` · Game `2abcee7e51987c221c7bb60c9b6f2874d54ce116` · beide Game/UI-Pins `4957f2de14a10a8a49c74bc18d77e3904e5375bf`. Dokumentation 07.12.2026.

[`tools/world_editor/CMakeLists.txt`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/CMakeLists.txt) · [`tools/world_editor/app/EditorApplication.cpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/app/EditorApplication.cpp) · [`tools/world_editor/document/EditorSession.hpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/document/EditorSession.hpp) · [`tools/world_editor/document/WorldFile.cpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/document/WorldFile.cpp) · [`tools/world_editor/ui/studio/StudioUi.cpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/ui/studio/StudioUi.cpp) · [`tools/world_editor/ui/studio/StudioDrawData.cpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/ui/studio/StudioDrawData.cpp) · [`tools/world_editor/ui/studio/ImGui.cmake`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/ui/studio/ImGui.cmake) · [`tools/world_editor/workspaces/StudioWorkspace.hpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/workspaces/StudioWorkspace.hpp) · [`tools/studio/Run-StudioValidation.py`](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/tools/studio/Run-StudioValidation.py) · [`docs/NOVACORE_STUDIO_LAUNCHER.md`](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/docs/NOVACORE_STUDIO_LAUNCHER.md) · [`docs/ui/UI_ROADMAP.md`](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/docs/ui/UI_ROADMAP.md) · [Native CI](https://github.com/YoungJibbit95/Nemisis/actions/runs/47352905858/job/145109749214)

Keywords: STU, Studio, Editor, Document, Transactions, ImGui, Preview, RmlUi, Runtime Roundtrip, Native QA.
