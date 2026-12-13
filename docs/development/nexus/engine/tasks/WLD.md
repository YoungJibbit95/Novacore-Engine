# NovaCore Engine · Welt und Level

[Gemeinsame Integration](../../README.md) · [NovaCore Engine](../README.md) · [Nemisis](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/README.md) · [NovaCore Studio](../../studio/README.md)

27 Aufgaben · [Reihenfolge](../../ORDER.md) · [Nemisis](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/WLD.md) · [NovaCore Studio](../../studio/tasks/WLD.md)

| Aufgabe | Nexus | Stufe | Direkte Voraussetzungen |
| --- | --- | ---: | ---: |
| [WLD-00 · WLD-P01a · World-Verträge und Map-Inventar als reproduzierbare Baseline erfassen](#eng-5f82c907) | P0 · Offen | 3 | 1 |
| [WLD-01 · WLD-P02a · World-Schema- und Consumer-Capabilities explizit verhandeln](#eng-8a00365f) | P0 · Offen | 4 | 1 |
| [WLD-01 · WLD-P02b · Playable-, Collision-, Render- und Recovery-Bounds trennen](#eng-835a8343) | P0 · Offen | 8 | 2 |
| [WLD-02 · WLD-P04a · Versioniertes World Source Model und stabile Object-Indizes definieren](#eng-8a659687) | P1 · Offen | 11 | 3 |
| [WLD-02 · WLD-P04b · Authored Hierarchies und Layer an CORE-Transformgraph anbinden](#eng-b38b9832) | P1 · Offen | 12 | 3 |
| [WLD-02 · WLD-P04c · World-Settings und per-Consumer Validation Profiles kompilieren](#eng-8aec5e1e) | P1 · Offen | 12 | 3 |
| [WLD-03 · WLD-P04d · Persistente Prefab-Definitionen, lokale IDs und zulässige Overrides entwickeln](#eng-447f04cf) | P1 · Offen | 28 | 3 |
| [WLD-03 · WLD-P04e · Parametrische Construction Definitions aus Room-/Wall-Tools ableiten](#eng-0442e934) | P1 · Offen | 29 | 2 |
| [WLD-04 · WLD-P06a · World-Cook-Rezepte und fachliche Dependency-/Invalidierungsregeln festlegen](#eng-e7e7445a) | P1 · Offen | 29 | 5 |
| [WLD-04 · WLD-P09a · Gameplay-/Visual-World-Package und getrennte Revisionsverträge spezifizieren](#eng-776a2f5e) | P1 · Offen | 30 | 5 |
| [WLD-04 · WLD-P04f · Immutable WorldResource und transaktionale WorldInstance-Instanziierung schneiden](#eng-c345af49) | P1 · Offen | 31 | 4 |
| [WLD-05 · WLD-P05a · World-Bounds-Index und statische/räumliche Membership-Verträge definieren](#eng-96b21e4d) | P1 · Offen | 32 | 4 |
| [WLD-05 · WLD-P05b · Shared mesh-lokale BVH für exakte Editor-Queries evaluieren](#eng-21ba53a2) | P1 · Offen | 33 | 2 |
| [WLD-05 · WLD-P05c · World-Cook-Ranges und räumlich kohärente Geometry Clusters vorbereiten](#eng-f37a5128) | P1 · Offen | 33 | 3 |
| [WLD-06 · WLD-P06b · World-Cell-Schema, eindeutige Owner- und Overlap-Referenzen entwickeln](#eng-5a77b6a5) | P1 · Offen | 33 | 3 |
| [WLD-06 · WLD-P06c · World Cell Relevance und Prefetch als AST-Streaming-Consumer entwickeln](#eng-cf7064da) | P1 · Offen | 34 | 4 |
| [WLD-06 · WLD-P06d · Cell Residency und gemeinsame Asset-Leases über World-Lifecycle organisieren](#eng-05094b47) | P1 · Offen | 35 | 6 |
| [WLD-07 · WLD-P07a · World-Instance-Extraction an persistente RND Scene anbinden](#eng-32dc42eb) | P1 · Offen | 34 | 4 |
| [WLD-07 · WLD-P07b · World Instance Batch Compatibility und RND-Consumer-Gates definieren](#eng-99116f30) | P1 · Offen | 35 | 3 |
| [WLD-07 · WLD-P07c · World Geometry Variant Profile und LOD-/HLOD-Übergangsverträge liefern](#eng-65f06e3e) | P1 · Offen | 35 | 4 |
| [WLD-07 · WLD-P07d · Room-/Portal- und konservative Visibility-Metadaten als Kandidat prüfen](#eng-ef326fb2) | P2 · Offen | 34 | 2 |
| [WLD-08 · WLD-P08a · Terrain Tile Source, Material Layers und Seam-Verträge definieren](#eng-0794215b) | P1 · Offen | 34 | 4 |
| [WLD-08 · WLD-P08b · Deterministische Foliage Species, Placement Masks und Cell Records definieren](#eng-aa55528e) | P1 · Offen | 36 | 3 |
| [WLD-08 · WLD-P08c · Typed Environment-, Light- und Surface-Regionen als World-Verträge entwickeln](#eng-f81f8311) | P1 · Offen | 16 | 5 |
| [WLD-09 · WLD-P09b · Typed World Gameplay Markers und Archetype Mapping an GPL anbinden](#eng-f5a8d968) | P1 · Offen | 32 | 4 |
| [WLD-09 · WLD-P09c · Authored Spawn-/Traversal-Profile und Clearance-Reports bereitstellen](#eng-a094bcf2) | P1 · Offen | 33 | 4 |
| [WLD-12 · WLD-P01b · World-Contract-, Cook-, Spatial- und Resource-Acceptance durchführen](#eng-af3ecbf5) | P0 · Offen | 37 | 11 |

<a name="eng-5f82c907"></a>

## ENG · P0 | WLD-00 · WLD-P01a · World-Verträge und Map-Inventar als reproduzierbare Baseline erfassen

**Offen** · Priorität `high` · Stufe 3 · [02 · NovaCore Engine · Development-Liste](../reference/Entwicklung.md)

**Voraussetzungen**  [ENG · Nysa Benchmark-Baseline erfassen](BASE.md#eng-e0ef80a2)

**Direkte Folgeaufgaben**  [ENG · WLD-P02a · World-Schema- und Consumer-Capabilities explizit verhandeln](#eng-8a00365f) · [NEM · WLD-P03a · Prototype- und Match-Textreader mit kumulierten Budgets härten](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/WLD.md#nem-52a093a3) · [NEM · WLD-P03b · Lore-Cooker von authored Working Copies und Publish-Pfaden entkoppeln](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/WLD.md#nem-51d9a9a3) · [STU · STU-P01a · Studio Baseline und echte Editor-Workloads erfassen](../../studio/tasks/STU.md#stu-0e6eb00f)

**Bestand / Quellcode:** WorldDocument/Main v4 vs Game-Pin v3; sieben Prototype-Dateien, Frontier Yard und Nysa-Metadaten belegt. Keine neue GPU-Messung.

**Technische Umsetzung:**

- [ ] Engine/Game/UI-Pin und World-/Asset-Revisionen je Fixture erfassen. <!-- 6f4d5d06-fa01-51a3-b498-efdf64200205 -->
- [ ] Native .map/.match/JSON-Schemas, aktive Consumer und Ressourcenlimits inventarisieren. <!-- ed1ec519-b04a-5c26-95d5-428fd2a58c08 -->
- [ ] Anzahl Boxen, Instanzen, eindeutige Ressourcen, Materialvarianten und Bounds mit reproduzierbarem Scanner erfassen. <!-- 7f58cc70-cc78-56e4-ad07-7ace197f2cff -->
- [ ] Gemeinsame RND-Nysa-Kameraroute um World-Extraction, Cell-/Query-/Load-Zähler erweitern; keinen zweiten Benchmark erzeugen. <!-- a5f4ecf8-639e-5d9a-8614-5b4ef3ae37de -->
- [ ] CPU-/Headless-Tests, native CI-Fehler und manuelle Abnahme getrennt protokollieren. <!-- d6f192a2-d42f-56bd-ac8d-671ecac19622 -->

**Abnahme:** WLD-T01/T02/T35; reproduzierbarer datierter Bericht, Counts gegen Fixtures und Quellen; keine ungeprüfte Performance-Behauptung.

**Abhängigkeiten:** ENG · P0 | Nysa Benchmark-Baseline erfassen

**Quellen (gepinnt):** [`engine/include/novacore/world/WorldDocument.hpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/include/novacore/world/WorldDocument.hpp) · [`game/include/nemisis/dev/GreyboxWorld.hpp`](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/include/nemisis/dev/GreyboxWorld.hpp) · [`configs/maps/frontier-yard.world.json`](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/configs/maps/frontier-yard.world.json) · [`assets/generated/lore_maps/map_nysa_core.metadata.json`](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/assets/generated/lore_maps/map_nysa_core.metadata.json)

**Status:** geplant; keine Implementierung oder neue Abnahme. Audit 06.12.2026 · Engine `b1d639714f68d0d472e1cf8e9c56786522a390ef` · Game `2abcee7e51987c221c7bb60c9b6f2874d54ce116` · Game/UI-Consumer-Pin `4957f2de14a10a8a49c74bc18d77e3904e5375bf`. Vor Umsetzung erneut abgleichen.

`5f82c907-ca26-5719-b72c-f0543bf6d0fd` · `Novacore` · `world-level` · `WLD-00` · `aaa-plan`
<!-- Nexus 6a954263-b706-5f3d-beeb-a9e7d21af5d7 | 2026-12-06T13:18:24.828Z | 2026-12-06T13:18:24.828Z -->

<a name="eng-8a00365f"></a>

## ENG · P0 | WLD-01 · WLD-P02a · World-Schema- und Consumer-Capabilities explizit verhandeln

**Offen** · Priorität `high` · Stufe 4 · [02 · NovaCore Engine · Development-Liste](../reference/Entwicklung.md)

**Voraussetzungen**  [ENG · WLD-P01a · World-Verträge und Map-Inventar als reproduzierbare Baseline erfassen](#eng-5f82c907)

**Direkte Folgeaufgaben**  [ENG · WLD-P02b · Playable-, Collision-, Render- und Recovery-Bounds trennen](#eng-835a8343) · [NEM · WLD-P02c · World-Schema-4-Consumer-Gate am tatsächlichen Game-/Studio-Pin durchführen](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/WLD.md#nem-743e66c1) · [NEM · WLD-P03c · Persistente Nysa-Record-IDs und Promotion-Referenzen absichern](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/WLD.md#nem-d2ab168c) · [ENG · WLD-P04a · Versioniertes World Source Model und stabile Object-Indizes definieren](#eng-8a659687) · [STU · STU-P01c · Studio Capability- und Revisions-Preflight vor Authoring ergänzen](../../studio/tasks/STU.md#stu-1d0b022a)

**Bestand / Quellcode:** Main v1–4, Pin v1–3; v4 optional blocksMovement; v3 render-only. Engine-Validator strukturell, keine Playability.

**Technische Umsetzung:**

- [ ] Reader-/Writer-Capability-Matrix und unterstützte Schema-Versionen pro SDK/Consumer erfassen. <!-- f59909de-5ba1-5049-b9f2-b73de3a30121 -->
- [ ] V1–3 unverändert lesen/schreiben; v4 nur bei explizit unterstützter Semantik ausgeben. <!-- a0b4837f-33d0-5dc8-b7f5-a1758d3e133f -->
- [ ] Fehlende Collision-Unterstützung klar diagnostizieren, kein stilles Downgrade. <!-- b9c3b1c0-0c79-5ada-9071-f8288c2b34e3 -->
- [ ] Stabile Migration/Compatibility-Fassade und Schema-Grenzen mit CORE-Serialization abstimmen. <!-- bad96746-e7f4-5f94-b567-28911ba68202 -->
- [ ] Roundtrip der vier Schemas und Fehlerfälle auf gepinntem und Kandidaten-SDK prüfen. <!-- 54222f0f-8de1-5d5f-9907-88f33eafcbbe -->

**Abnahme:** WLD-T01–04; Unsupported schema ohne Datenverlust; #128-/Pin-Aktualisierung nur nach eigenem Gate.

**Abhängigkeiten:** ENG · P0 | WLD-00 · WLD-P01a · World-Verträge und Map-Inventar als reproduzierbare Baseline erfassen

**Quellen (gepinnt):** [`engine/include/novacore/world/WorldDocument.hpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/include/novacore/world/WorldDocument.hpp) · [`engine/src/world/WorldDocument.cpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/world/WorldDocument.cpp) · [`engine/src/world/WorldJson.cpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/world/WorldJson.cpp) · [`cmake/novacore-revision.txt`](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/cmake/novacore-revision.txt)

**Status:** geplant; keine Implementierung oder neue Abnahme. Audit 06.12.2026 · Engine `b1d639714f68d0d472e1cf8e9c56786522a390ef` · Game `2abcee7e51987c221c7bb60c9b6f2874d54ce116` · Game/UI-Consumer-Pin `4957f2de14a10a8a49c74bc18d77e3904e5375bf`. Vor Umsetzung erneut abgleichen.

**STU-Integration · 07.12.2026:** World schema capability in Studio Preflight für Main/Pinned Game/Editor explizit anzeigen, unsupported edit blockieren.
Gemeinsame STU-Aufgabe: STU · P0 · STU-00 · STU-P01c · Studio Capability- und Revisions-Preflight vor Authoring ergänzen (native ID `1d0b022a-8d69-5d7c-8616-1398c11bfecd`). Bestehender Fach-Scope und Status bleiben erhalten.

**Weitere Teilschritte**

- [ ] World schema capability in Studio Preflight für Main/Pinned Game/Editor explizit anzeigen, unsupported edit blockieren. <!-- c83fee83-d5f3-5179-8759-7d6deea7cf93 -->

`8a00365f-32a4-5b99-b5fb-7cc8bc6c82b7` · `Novacore` · `world-level` · `WLD-01` · `aaa-plan`
<!-- Nexus 61fd0650-67e6-54e3-b4c2-e92e6ae419d9 | 2026-12-06T13:18:24.828Z | 2026-12-07T09:36:04.950Z -->

<a name="eng-835a8343"></a>

## ENG · P0 | WLD-01 · WLD-P02b · Playable-, Collision-, Render- und Recovery-Bounds trennen

**Offen** · Priorität `high` · Stufe 8 · [02 · NovaCore Engine · Development-Liste](../reference/Entwicklung.md)

**Voraussetzungen**  [ENG · WLD-P02a · World-Schema- und Consumer-Capabilities explizit verhandeln](#eng-8a00365f) · [ENG · Formatneutrale Mesh-, Scene- und Resource-Verträge schneiden](AST.md#eng-c4143a49)

**Direkte Folgeaufgaben**  [NEM · WLD-P02d · Lokalen Playtest als abgestufte World-Validation organisieren](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/WLD.md#nem-5194d91a) · [ENG · WLD-P04c · World-Settings und per-Consumer Validation Profiles kompilieren](#eng-8aec5e1e) · [ENG · WLD-P05a · World-Bounds-Index und statische/räumliche Membership-Verträge definieren](#eng-96b21e4d)

**Bestand / Quellcode:** AuthoredWorld.cpp erweitert Box-Bounds um Extents+2; Meshes nur origin+2. Nysa sichtbarer Core ~281×238 m bei 156×124 m deklarierter horizontaler Ausdehnung.

**Technische Umsetzung:**

- [ ] Bounds-Typen und ausdrückliche Playable/Recovery-Policy definieren. <!-- c6b93276-e7fa-595f-ac78-fe6f1b65885a -->
- [ ] Lokale Asset-Bounds mit T*Ry*Rx*Rz*S bzw. validierter affiner Matrix transformieren; abs(A)*extent und off-center bounds testen. <!-- 18d4f63f-2642-54a5-9a0b-d814e36eb548 -->
- [ ] World-space Koordinaten, Größen, finite values und zulässige Skalierung auch nach Asset-Auflösung prüfen. <!-- 56e78aba-8975-53bb-a81b-ad37731518f3 -->
- [ ] Hintergrund-/dekorative Geometrie nicht automatisch zum Gameplay-Bereich erklären. <!-- 98aeddf6-2f60-5c19-8b61-0756854bb5ba -->
- [ ] Separate Bounds-Diagnosen und Fehlerfälle für riesige/off-origin/rotierte Meshes veröffentlichen. <!-- 720eeebb-fa63-5c98-9ecd-b4835ee6324a -->

**Abnahme:** WLD-T15; mathematische Referenz und validierte Recovery Bounds; keine Änderung an bewusst getrenntem Hintergrund.

**Abhängigkeiten:** ENG · P0 | WLD-01 · WLD-P02a · World-Schema- und Consumer-Capabilities explizit verhandeln; ENG · P0 | AST-02 · Formatneutrale Mesh-, Scene- und Resource-Verträge schneiden

**Quellen (gepinnt):** [`game/src/world/AuthoredWorld.cpp`](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/world/AuthoredWorld.cpp) · [`engine/src/render/CameraCulling.hpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/render/CameraCulling.hpp) · [`engine/src/assets/StaticWorldMesh.cpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/assets/StaticWorldMesh.cpp) · [`engine/src/world/WorldDocument.cpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/world/WorldDocument.cpp)

**Status:** geplant; keine Implementierung oder neue Abnahme. Audit 06.12.2026 · Engine `b1d639714f68d0d472e1cf8e9c56786522a390ef` · Game `2abcee7e51987c221c7bb60c9b6f2874d54ce116` · Game/UI-Consumer-Pin `4957f2de14a10a8a49c74bc18d77e3904e5375bf`. Vor Umsetzung erneut abgleichen.

`835a8343-e26d-5732-9f9f-0fafd278d63b` · `Novacore` · `world-level` · `WLD-01` · `aaa-plan`
<!-- Nexus 3b5f6d4f-e517-539c-8440-bd85401a2f56 | 2026-12-06T13:18:24.828Z | 2026-12-06T13:18:24.828Z -->

<a name="eng-8a659687"></a>

## ENG · P1 | WLD-02 · WLD-P04a · Versioniertes World Source Model und stabile Object-Indizes definieren

**Offen** · Priorität `mid` · Stufe 11 · [02 · NovaCore Engine · Development-Liste](../reference/Entwicklung.md)

**Voraussetzungen**  [ENG · WLD-P02a · World-Schema- und Consumer-Capabilities explizit verhandeln](#eng-8a00365f) · [ENG · CORE-P09a · Stabile Component Schema IDs und Property Reflection Registry entwickeln](CORE.md#eng-52df5ff5) · [ENG · CORE-P09b · Versionierte Component Serialization und Schema Migration bereitstellen](CORE.md#eng-e473ac1b)

**Direkte Folgeaufgaben**  [ENG · WLD-P04b · Authored Hierarchies und Layer an CORE-Transformgraph anbinden](#eng-b38b9832) · [ENG · WLD-P04c · World-Settings und per-Consumer Validation Profiles kompilieren](#eng-8aec5e1e) · [ENG · WLD-P08c · Typed Environment-, Light- und Surface-Regionen als World-Verträge entwickeln](#eng-f81f8311)

**Bestand / Quellcode:** WorldDocument flach, variant aus Box/AssetReference/Marker/Mesh; findWorldObject linear. CORE stable IDs/reflection geplant.

**Technische Umsetzung:**

- [ ] WorldGuid/PersistentEntityId und typisierte authored Component Records statt wachsender unkontrollierter Variant definieren. <!-- 3f86c6d5-253a-523d-925d-a86eaf9602d8 -->
- [ ] Runtime EntityId/GPU handles getrennt halten; index by persistent ID, generation-safe object access und invalidation. <!-- a8af79da-82e4-5143-9d33-039b67db891c -->
- [ ] WorldSettings für playable bounds, environment, gameplay profile, layers und streaming policy definieren. <!-- 7568ef29-7c05-58b8-80da-94aff538db05 -->
- [ ] Migration aus v1–4 mit original semantischer Reihenfolge/unknown-field policy und bounded serialized payload. <!-- 186bfcf9-6399-53ce-84f4-3338f4cfd68e -->
- [ ] 100/1k/10k/100k Fixture lookup/edit/save sowie schema migration messen. <!-- dd81c79b-c1be-5e2e-a281-dc347cf11fc1 -->

**Abnahme:** WLD-T03–05/T15; kein typeid-/runtime-handle im dauerhaften Format; korrektes, transaktionales Load.

**Abhängigkeiten:** ENG · P0 | WLD-01 · WLD-P02a · World-Schema- und Consumer-Capabilities explizit verhandeln; ENG · P1 | CORE-08 · CORE-P09a · Stabile Component Schema IDs und Property Reflection Registry entwickeln; ENG · P1 | CORE-08 · CORE-P09b · Versionierte Component Serialization und Schema Migration bereitstellen

**Quellen (gepinnt):** [`engine/include/novacore/world/WorldDocument.hpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/include/novacore/world/WorldDocument.hpp) · [`engine/src/world/WorldDocument.cpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/world/WorldDocument.cpp) · [`engine/src/world/WorldJson.cpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/world/WorldJson.cpp)

**Status:** geplant; keine Implementierung oder neue Abnahme. Audit 06.12.2026 · Engine `b1d639714f68d0d472e1cf8e9c56786522a390ef` · Game `2abcee7e51987c221c7bb60c9b6f2874d54ce116` · Game/UI-Consumer-Pin `4957f2de14a10a8a49c74bc18d77e3904e5375bf`. Vor Umsetzung erneut abgleichen.

`8a659687-349c-512f-ba9d-4c05bcaef4fd` · `Novacore` · `world-level` · `WLD-02` · `aaa-plan`
<!-- Nexus f8ee05d0-ee53-5766-bbfd-2e7357e71a6e | 2026-12-06T13:18:24.828Z | 2026-12-06T13:18:24.828Z -->

<a name="eng-b38b9832"></a>

## ENG · P1 | WLD-02 · WLD-P04b · Authored Hierarchies und Layer an CORE-Transformgraph anbinden

**Offen** · Priorität `mid` · Stufe 12 · [02 · NovaCore Engine · Development-Liste](../reference/Entwicklung.md)

**Voraussetzungen**  [ENG · WLD-P04a · Versioniertes World Source Model und stabile Object-Indizes definieren](#eng-8a659687) · [ENG · CORE-P06c · World-lokale Entity-Hierarchie und Dirty Transform Evaluation schneiden](CORE.md#eng-33dd1ef3) · [ENG · CORE-P06b · Bounded Entity Command Buffers und deterministischen Structural Commit entwickeln](CORE.md#eng-c6e89418)

**Direkte Folgeaufgaben**  [ENG · WLD-P04d · Persistente Prefab-Definitionen, lokale IDs und zulässige Overrides entwickeln](#eng-447f04cf)

**Bestand / Quellcode:** WorldDocument besitzt absolute Position/Rotation/Scale ohne Parents. CORE-03 ist kanonischer Runtime-Transformgraph.

**Technische Umsetzung:**

- [ ] Parent IDs und lokale Transformationen mit dem bisherigen T*Ry*Rx*Rz*S-Vertrag migrieren. <!-- 7e3c3534-5f1b-5fa1-94eb-9cd13ca7daab -->
- [ ] Reparent keep-local/keep-world und Delete Policy, Zyklen/fehlende Parents und bounded depth definieren. <!-- 506d7a2a-5c25-5e9f-818d-2368b3c1b222 -->
- [ ] Nichtuniforme Scale+Rotation und affine Scheranteile explizit prüfen; unsupported PHY transforms ablehnen. <!-- 4195f730-0dea-54fd-820e-4d22afaef291 -->
- [ ] Collections, Editor visibility/lock und Runtime enablement getrennt speichern. <!-- 60204b18-bbce-579c-ad95-c07055403ddd -->
- [ ] CORE-Dirty-Transform-Revision, Runtime Entity Mapping und serialisierte Roundtrips prüfen. <!-- ff8606c2-c7de-5983-938b-14a125063ff3 -->

**Abnahme:** WLD-T06/T07; korrekte Bounds/Render/Collision/Editor-Transforms ohne zweiten Evaluator.

**Abhängigkeiten:** ENG · P1 | WLD-02 · WLD-P04a · Versioniertes World Source Model und stabile Object-Indizes definieren; ENG · P1 | CORE-03 · CORE-P06c · World-lokale Entity-Hierarchie und Dirty Transform Evaluation schneiden; ENG · P1 | CORE-03 · CORE-P06b · Bounded Entity Command Buffers und deterministischen Structural Commit entwickeln

**Quellen (gepinnt):** [`engine/include/novacore/world/WorldDocument.hpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/include/novacore/world/WorldDocument.hpp) · [`engine/src/render/vulkan/passes/mesh/MeshDrawMath.hpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/render/vulkan/passes/mesh/MeshDrawMath.hpp) · [`tools/world_editor/viewport/MeshPicking.cpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/viewport/MeshPicking.cpp)

**Status:** geplant; keine Implementierung oder neue Abnahme. Audit 06.12.2026 · Engine `b1d639714f68d0d472e1cf8e9c56786522a390ef` · Game `2abcee7e51987c221c7bb60c9b6f2874d54ce116` · Game/UI-Consumer-Pin `4957f2de14a10a8a49c74bc18d77e3904e5375bf`. Vor Umsetzung erneut abgleichen.

`b38b9832-07d3-5ca6-85d0-e74540365934` · `Novacore` · `world-level` · `WLD-02` · `aaa-plan`
<!-- Nexus f3df2f5c-8f95-533b-af6a-249b2ca9a3b9 | 2026-12-06T13:18:24.828Z | 2026-12-06T13:18:24.828Z -->

<a name="eng-8aec5e1e"></a>

## ENG · P1 | WLD-02 · WLD-P04c · World-Settings und per-Consumer Validation Profiles kompilieren

**Offen** · Priorität `mid` · Stufe 12 · [02 · NovaCore Engine · Development-Liste](../reference/Entwicklung.md)

**Voraussetzungen**  [ENG · WLD-P04a · Versioniertes World Source Model und stabile Object-Indizes definieren](#eng-8a659687) · [ENG · WLD-P02b · Playable-, Collision-, Render- und Recovery-Bounds trennen](#eng-835a8343) · [ENG · CORE-P09a · Stabile Component Schema IDs und Property Reflection Registry entwickeln](CORE.md#eng-52df5ff5)

**Direkte Folgeaufgaben**  [STU · WLD-P10a · Abgestufte World Validation und Preview Snapshot Playtest bereitstellen](../../studio/tasks/WLD.md#stu-1bc03887)

**Bestand / Quellcode:** WorldDocument hat nur id/schema/objects; GreyboxWorld mischt bounds, prototype, night, primitives, visuals.

**Technische Umsetzung:**

- [ ] Kleine typed WorldSettings und explizite Profile für Local, Preview, Headless und Competitive definieren. <!-- 7708e522-c283-5abb-b95e-2c3a3b7da167 -->
- [ ] Struktur-, Asset-, Collision-, Spawn-, Traversal-, Gameplay- und Resource-Validation als getrennte Resultate modellieren. <!-- 03cfb4c8-79e5-5cb1-9825-1af7dbd8ea22 -->
- [ ] Fehler mit stable object ID, property path, code und severity liefern; Warnung nicht als Freigabe behandeln. <!-- bf167440-7efa-5176-9e80-546a22346c61 -->
- [ ] Budget und Capability Requirements im Manifest deklarieren; unsupported features früh erkennen. <!-- 7e5ff4a9-a399-5a47-afac-1ec2713548d8 -->
- [ ] Gültige Candidate Revision publizieren, bei Fehler letzte gültige World behalten. <!-- 17a9257b-d705-5949-92ca-73a9f5f6e4f7 -->

**Abnahme:** WLD-T02/T03/T13/T15/T32/T33; eindeutige Status statt Saved=Playable.

**Abhängigkeiten:** ENG · P1 | WLD-02 · WLD-P04a · Versioniertes World Source Model und stabile Object-Indizes definieren; ENG · P0 | WLD-01 · WLD-P02b · Playable-, Collision-, Render- und Recovery-Bounds trennen; ENG · P1 | CORE-08 · CORE-P09a · Stabile Component Schema IDs und Property Reflection Registry entwickeln

**Quellen (gepinnt):** [`engine/include/novacore/world/WorldDocument.hpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/include/novacore/world/WorldDocument.hpp) · [`game/src/world/AuthoredWorld.cpp`](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/world/AuthoredWorld.cpp) · [`game/include/nemisis/dev/GreyboxWorld.hpp`](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/include/nemisis/dev/GreyboxWorld.hpp)

**Status:** geplant; keine Implementierung oder neue Abnahme. Audit 06.12.2026 · Engine `b1d639714f68d0d472e1cf8e9c56786522a390ef` · Game `2abcee7e51987c221c7bb60c9b6f2874d54ce116` · Game/UI-Consumer-Pin `4957f2de14a10a8a49c74bc18d77e3904e5375bf`. Vor Umsetzung erneut abgleichen.

`8aec5e1e-a3ca-5a37-a0da-2f6c83bff0da` · `Novacore` · `world-level` · `WLD-02` · `aaa-plan`
<!-- Nexus 8d3e766d-7265-5482-9529-3a539df5c372 | 2026-12-06T13:18:24.828Z | 2026-12-06T13:18:24.828Z -->

<a name="eng-447f04cf"></a>

## ENG · P1 | WLD-03 · WLD-P04d · Persistente Prefab-Definitionen, lokale IDs und zulässige Overrides entwickeln

**Offen** · Priorität `mid` · Stufe 28 · [02 · NovaCore Engine · Development-Liste](../reference/Entwicklung.md)

**Voraussetzungen**  [ENG · WLD-P04b · Authored Hierarchies und Layer an CORE-Transformgraph anbinden](#eng-b38b9832) · [ENG · Prefab-, World-Cell- und HLOD-Cook-Pilot vorbereiten](AST.md#eng-ff12cd85) · [ENG · GPL-P07g · Gameplay Entity Factory und Prefab-Component-Vertrag vorbereiten](GPL.md#eng-942bb6b5)

**Direkte Folgeaufgaben**  [ENG · WLD-P04e · Parametrische Construction Definitions aus Room-/Wall-Tools ableiten](#eng-0442e934) · [ENG · WLD-P06a · World-Cook-Rezepte und fachliche Dependency-/Invalidierungsregeln festlegen](#eng-e7e7445a) · [NEM · WLD-P04g · Frontier Yard als modularen Prefab-/Material-Consumer pilotieren](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/WLD.md#nem-5d5a8248) · [STU · WLD-P04h · World Outliner, Layers und Prefab-Overrides im bestehenden World Workspace integrieren](../../studio/tasks/WLD.md#stu-b48bda7c)

**Bestand / Quellcode:** AST-09 besitzt Cook-Pilot; WorldDocument unterstützt wiederholte Meshes, noch keine Prefab-Objekte.

**Technische Umsetzung:**

- [ ] PrefabDefinition mit AssetGuid/Revision und stable local IDs, typisierten Components und exposed properties definieren. <!-- 0e7d9e4d-5c7c-5a37-9f20-a6db3a6afd82 -->
- [ ] Instance IDs deterministisch lokalen Objekten zuordnen; unabhängige Instanzen mit gemeinsamen immutable Definitions. <!-- dd2ce268-d308-5680-b1c2-e55a4a51a252 -->
- [ ] Transform-/Material-/Gameplay-Overrides nur gemäß Schema; protected Collision und invalid references ablehnen. <!-- 88001b7d-73c1-5f01-b7fb-efebc0d94c29 -->
- [ ] Nested Prefab DAG, maximale Tiefe, expanded object count und cycle check vorbereiten; zuerst einfacher Slice. <!-- aba61246-23b7-5cbe-ba51-a91566eb01a4 -->
- [ ] Reimport/Update und Unpack explizit transaktional ausführen, Save/Reopen/Undo und ID-Parität sichern. <!-- 6226bb77-e3c2-5f58-add2-e2ce09f75813 -->

**Abnahme:** WLD-T08/T09; zwei Instanzen eines Door/Room-Prefabs unabhängig; AST-09 bleibt Cooker-Owner.

**Abhängigkeiten:** ENG · P1 | WLD-02 · WLD-P04b · Authored Hierarchies und Layer an CORE-Transformgraph anbinden; ENG · P1 | AST-09 · Prefab-, World-Cell- und HLOD-Cook-Pilot vorbereiten; ENG · P1 | GPL-07 · GPL-P07g · Gameplay Entity Factory und Prefab-Component-Vertrag vorbereiten

**Quellen (gepinnt):** [`engine/include/novacore/world/WorldDocument.hpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/include/novacore/world/WorldDocument.hpp) · [`configs/maps/frontier-yard.world.json`](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/configs/maps/frontier-yard.world.json) · [`tools/world_editor/construction/RoomTool.cpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/construction/RoomTool.cpp)

**Status:** geplant; keine Implementierung oder neue Abnahme. Audit 06.12.2026 · Engine `b1d639714f68d0d472e1cf8e9c56786522a390ef` · Game `2abcee7e51987c221c7bb60c9b6f2874d54ce116` · Game/UI-Consumer-Pin `4957f2de14a10a8a49c74bc18d77e3904e5375bf`. Vor Umsetzung erneut abgleichen.

`447f04cf-3fae-5dc0-af78-b7f436f10a04` · `Novacore` · `world-level` · `WLD-03` · `aaa-plan`
<!-- Nexus 42bc72cb-a8f3-504f-9f41-9829079ee0ee | 2026-12-06T13:18:24.828Z | 2026-12-06T13:18:24.828Z -->

<a name="eng-0442e934"></a>

## ENG · P1 | WLD-03 · WLD-P04e · Parametrische Construction Definitions aus Room-/Wall-Tools ableiten

**Offen** · Priorität `mid` · Stufe 29 · [02 · NovaCore Engine · Development-Liste](../reference/Entwicklung.md)

**Voraussetzungen**  [ENG · WLD-P04d · Persistente Prefab-Definitionen, lokale IDs und zulässige Overrides entwickeln](#eng-447f04cf) · [NEM · Authored Collision Proxy Roundtrip und gemeinsamen Facility-Motor integrieren](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/PHY.md#nem-2383a676)

**Direkte Folgeaufgaben**  [NEM · WLD-P04g · Frontier Yard als modularen Prefab-/Material-Consumer pilotieren](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/WLD.md#nem-5d5a8248) · [STU · WLD-P04i · Construction-, Workplane- und Prefab-Tools in World Studio erweitern](../../studio/tasks/WLD.md#stu-1489773a)

**Bestand / Quellcode:** WallTool dominant X/Z, y=0; RoomTool flache Boxparts mit optional doorway/ceiling; atomarer appendObjects-Edit.

**Technische Umsetzung:**

- [ ] Persistente Room/Wall/Floor/Opening-Definition mit LocalTransform, dimensions und stabilen Part IDs erstellen. <!-- eab38203-8829-5b23-97fd-f5daf3e83079 -->
- [ ] Vorhandene roomGeometry/wallSegment als Referenz für alte Maße und doorway policy behalten. <!-- 860ec3db-fbed-5ce2-8103-546f507174d8 -->
- [ ] Workplane-/Stockwerk-/Yaw-Unterstützung nur für gültige Transform-/Collision-Profile; keine unsichtbaren Türblocker. <!-- b25eb768-f442-52ee-8869-560db43d0012 -->
- [ ] Regenerate Candidate mit gemeinsamem geometry/collision source, gültigen Limits und prefab linkage. <!-- 546eea4c-60af-5752-bab7-6752d50159b4 -->
- [ ] Edit/Resize/Undo/Redo/Save/Reopen und tatsächlichen KCC-Durchgang regressionsprüfen. <!-- 990a4065-9e18-5500-80ef-93829ced9bde -->

**Abnahme:** WLD-T11/T31; bisherige sieben-/achtteilige Room-Fixtures erhalten.

**Abhängigkeiten:** ENG · P1 | WLD-03 · WLD-P04d · Persistente Prefab-Definitionen, lokale IDs und zulässige Overrides entwickeln; NEM · P0 | PHY-10 · Authored Collision Proxy Roundtrip und gemeinsamen Facility-Motor integrieren

**Quellen (gepinnt):** [`tools/world_editor/construction/RoomTool.cpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/construction/RoomTool.cpp) · [`tools/world_editor/construction/WallTool.cpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/construction/WallTool.cpp) · [`tools/world_editor/tests/EditorContracts.cpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/tests/EditorContracts.cpp) · [`tests/world/authored_world_tests.cpp`](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/tests/world/authored_world_tests.cpp)

**Status:** geplant; keine Implementierung oder neue Abnahme. Audit 06.12.2026 · Engine `b1d639714f68d0d472e1cf8e9c56786522a390ef` · Game `2abcee7e51987c221c7bb60c9b6f2874d54ce116` · Game/UI-Consumer-Pin `4957f2de14a10a8a49c74bc18d77e3904e5375bf`. Vor Umsetzung erneut abgleichen.

`0442e934-3f3d-5494-b218-4cd56243bad8` · `Novacore` · `world-level` · `WLD-03` · `aaa-plan`
<!-- Nexus 066f109e-9802-5877-a30a-8fe59ab98ae8 | 2026-12-06T13:18:24.828Z | 2026-12-06T13:18:24.828Z -->

<a name="eng-e7e7445a"></a>

## ENG · P1 | WLD-04 · WLD-P06a · World-Cook-Rezepte und fachliche Dependency-/Invalidierungsregeln festlegen

**Offen** · Priorität `mid` · Stufe 29 · [02 · NovaCore Engine · Development-Liste](../reference/Entwicklung.md)

**Voraussetzungen**  [ENG · WLD-P04d · Persistente Prefab-Definitionen, lokale IDs und zulässige Overrides entwickeln](#eng-447f04cf) · [NEM · WLD-P03b · Lore-Cooker von authored Working Copies und Publish-Pfaden entkoppeln](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/WLD.md#nem-51d9a9a3) · [ENG · Bestehende Cooker in versionierte Rezepte und Build Graph integrieren](AST.md#eng-d5bcdb3e) · [ENG · Lokalen Derived Data Cache mit inkrementeller Invalidierung entwickeln](AST.md#eng-f0e79a9a) · [ENG · Prefab-, World-Cell- und HLOD-Cook-Pilot vorbereiten](AST.md#eng-ff12cd85)

**Direkte Folgeaufgaben**  [ENG · WLD-P09a · Gameplay-/Visual-World-Package und getrennte Revisionsverträge spezifizieren](#eng-776a2f5e) · [ENG · AUD-P08d · Steam Audio Acoustic Bake und versionierte Probe Cells evaluieren](AUD.md#eng-67984852)

**Bestand / Quellcode:** cook_lore_maps.py erzeugt .map, GLB layer, metadata/catalog; AST Recipes/DDC und World-Cell/HLOD-Pilot sind kanonisch.

**Technische Umsetzung:**

- [ ] Typed World source, prefab revision, placement seed, geometry/material/collision/profile dependencies als Inputs erfassen. <!-- 7015478a-fef5-5da2-a4f6-f39921e62df6 -->
- [ ] Visual, gameplay, source revisions separat; source IDs in cooked records nachvollziehbar. <!-- ca0a23e6-e79b-5d80-8b8b-9cbaa59c2d9e -->
- [ ] Änderungen an Material, Spawn, Collider, Terrain, Prefab und Cell gezielt invalidieren; DDC aus AST verwenden. <!-- 30eb7ac6-3c0b-55b3-b34c-ed23da484f97 -->
- [ ] Staging und vollständige Closure vor Manifest-Publication; stable output ordering und reproduzierbare Recipe-/Tool-Version. <!-- f6ee1a8d-b2e0-5888-a742-383566dcac3d -->
- [ ] No-op cook, einzelner Material-/Collider-Edit, Partial Failure und Clean Checkout als AST/WLD Fixture prüfen. <!-- dc36c66a-99e9-5456-95f4-e379433a4bae -->

**Abnahme:** WLD-T18/T19/T33; keine zweite AST-Cooking-/DDC-Runtime.

**Abhängigkeiten:** ENG · P1 | WLD-03 · WLD-P04d · Persistente Prefab-Definitionen, lokale IDs und zulässige Overrides entwickeln; NEM · P0 | WLD-01 · WLD-P03b · Lore-Cooker von authored Working Copies und Publish-Pfaden entkoppeln; ENG · P0 | AST-04 · Bestehende Cooker in versionierte Rezepte und Build Graph integrieren; ENG · P0 | AST-04 · Lokalen Derived Data Cache mit inkrementeller Invalidierung entwickeln; ENG · P1 | AST-09 · Prefab-, World-Cell- und HLOD-Cook-Pilot vorbereiten

**Quellen (gepinnt):** [`tools/assets/cook_lore_maps.py`](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/tools/assets/cook_lore_maps.py) · [`engine/include/novacore/world/WorldDocument.hpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/include/novacore/world/WorldDocument.hpp) · [`assets/generated/lore_maps/map_nysa_core.metadata.json`](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/assets/generated/lore_maps/map_nysa_core.metadata.json)

**Status:** geplant; keine Implementierung oder neue Abnahme. Audit 06.12.2026 · Engine `b1d639714f68d0d472e1cf8e9c56786522a390ef` · Game `2abcee7e51987c221c7bb60c9b6f2874d54ce116` · Game/UI-Consumer-Pin `4957f2de14a10a8a49c74bc18d77e3904e5375bf`. Vor Umsetzung erneut abgleichen.

**AUD-Integration (06.12.2026; offen):** Acoustic Bake als fachliches WLD/AST Recipe mit Geometry/Material/SDK-Hash definieren.
Kanonische Audio-Consumer: ENG · P2 | AUD-08 · AUD-P08d · Steam Audio Acoustic Bake und versionierte Probe Cells evaluieren (Task 67984852-e78a-571c-9fa1-2dc278099503). Bestehende fachliche Ownership und Status unverändert; dies ist keine zusätzliche harte Voraussetzung für frühere Teilabnahmen.

**Weitere Teilschritte**

- [ ] AUD-Integration: Acoustic Bake als fachliches WLD/AST Recipe mit Geometry/Material/SDK-Hash definieren. <!-- 1c8a2f85-6101-5af3-84a2-248dad58fd53 -->

`e7e7445a-3785-5f08-8de2-645063f70d98` · `Novacore` · `world-level` · `WLD-04` · `aaa-plan`
<!-- Nexus 3d208d7f-63e2-562a-b1b5-a88648a087f5 | 2026-12-06T13:18:24.828Z | 2026-12-06T16:09:41.713Z -->

<a name="eng-776a2f5e"></a>

## ENG · P1 | WLD-04 · WLD-P09a · Gameplay-/Visual-World-Package und getrennte Revisionsverträge spezifizieren

**Offen** · Priorität `mid` · Stufe 30 · [02 · NovaCore Engine · Development-Liste](../reference/Entwicklung.md)

**Voraussetzungen**  [ENG · WLD-P06a · World-Cook-Rezepte und fachliche Dependency-/Invalidierungsregeln festlegen](#eng-e7e7445a) · [ENG · Collision-/Surface-Cook-Vertrag für Render, Physics und Server](AST.md#eng-24e48618) · [ENG · Versionierte Asset-Packages und Client-/Server-Closure pilotieren](AST.md#eng-adb82a30) · [NEM · Match Compatibility Manifest und Ready-/Lifecycle-Integration](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/NET.md#nem-5f802b07) · [NEM · SRV-P05c · Expliziten Server Package Root und Gameplay-Manifest-Consumer anbinden](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/SRV.md#nem-1efc27fe)

**Direkte Folgeaufgaben**  [ENG · WLD-P04f · Immutable WorldResource und transaktionale WorldInstance-Instanziierung schneiden](#eng-c345af49) · [ENG · WLD-P06b · World-Cell-Schema, eindeutige Owner- und Overlap-Referenzen entwickeln](#eng-5a77b6a5) · [NEM · WLD-P09d · Nemisis World-Package-Adapter und Gameplay-Fingerprint-Parität integrieren](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/WLD.md#nem-b645f5f8) · [ENG · WLD-P01b · World-Contract-, Cook-, Spatial- und Resource-Acceptance durchführen](#eng-af3ecbf5) · [ENG · AUD-P08a · Akustische Material- und Geometry-Policies im World Contract ergänzen](AUD.md#eng-0f13a5fb) · [ENG · AUD-P08d · Steam Audio Acoustic Bake und versionierte Probe Cells evaluieren](AUD.md#eng-67984852)

**Bestand / Quellcode:** MatchRules.cpp FNV layout fingerprint umfasst bounds/spawns/blocks; render assets getrennt. AST package und SRV headless consumer vorhanden.

**Technische Umsetzung:**

- [ ] WorldPackage Header mit Schema, WorldGuid, source/gameplay/visual revision, bounds, counts und dependency closure definieren. <!-- 64284011-41e1-5a8c-8a2f-004b49bb4aa6 -->
- [ ] Gameplay: Shapes/Query data, spawns, surface/typed gameplay defs und traversal; Visual: cells, instances/materials/LODs/environment. <!-- 1f886564-c12f-5213-b3ce-73d8331ceaf6 -->
- [ ] Semantisch relevante Reihenfolgen im Hash erhalten; Sortierung nur nach nachgewiesener Query-/Simulation-Parität. <!-- 74ba4f84-781b-5620-968d-c153e7635b98 -->
- [ ] Bounded deserialize und immutable publication über AST/CORE; kryptografische Integrität nicht mit FNV-Kompatibilitätskennung verwechseln. <!-- d5f1ed87-8b83-5797-87e7-65dba3f8e698 -->
- [ ] Server-only Closure ohne Render Assets; visual-only change darf gameplay revision nicht ändern. <!-- 823dcdb1-a01b-5e21-9751-c60b6be860ed -->

**Abnahme:** WLD-T19/T24/T33; manifest mismatch vor Playing erkennen; AST/SRV/NET Tasks bleiben kanonisch.

**Abhängigkeiten:** ENG · P1 | WLD-04 · WLD-P06a · World-Cook-Rezepte und fachliche Dependency-/Invalidierungsregeln festlegen; ENG · P1 | AST-05 · Collision-/Surface-Cook-Vertrag für Render, Physics und Server; ENG · P0 | AST-06 · Versionierte Asset-Packages und Client-/Server-Closure pilotieren; NEM · P0 | NET-03 · Match Compatibility Manifest und Ready-/Lifecycle-Integration; NEM · P0 | SRV-06 · SRV-P05c · Expliziten Server Package Root und Gameplay-Manifest-Consumer anbinden

**Quellen (gepinnt):** [`game/src/net/MatchRules.cpp`](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/net/MatchRules.cpp) · [`engine/include/novacore/world/WorldDocument.hpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/include/novacore/world/WorldDocument.hpp) · [`game/src/net/LoreMatchLayout.cpp`](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/net/LoreMatchLayout.cpp)

**Status:** geplant; keine Implementierung oder neue Abnahme. Audit 06.12.2026 · Engine `b1d639714f68d0d472e1cf8e9c56786522a390ef` · Game `2abcee7e51987c221c7bb60c9b6f2874d54ce116` · Game/UI-Consumer-Pin `4957f2de14a10a8a49c74bc18d77e3904e5375bf`. Vor Umsetzung erneut abgleichen.

**AUD-Integration (06.12.2026; offen):** Acoustic/Audio Package getrennt von Gameplay Collision; rein kosmetischer Bake ändert Gameplay-Hash nicht automatisch.
Kanonische Audio-Consumer: ENG · P1 | AUD-08 · AUD-P08a · Akustische Material- und Geometry-Policies im World Contract ergänzen (Task 0f13a5fb-d4ae-55cb-aba0-88de0f3634ba), ENG · P2 | AUD-08 · AUD-P08d · Steam Audio Acoustic Bake und versionierte Probe Cells evaluieren (Task 67984852-e78a-571c-9fa1-2dc278099503). Bestehende fachliche Ownership und Status unverändert; dies ist keine zusätzliche harte Voraussetzung für frühere Teilabnahmen.

**Weitere Teilschritte**

- [ ] AUD-Integration: Acoustic/Audio Package getrennt von Gameplay Collision; rein kosmetischer Bake ändert Gameplay-Hash nicht automatisch. <!-- c3e5bdab-f90d-5d05-bcac-3c04cfe02f08 -->

`776a2f5e-e764-593e-b6ab-ff5b41db5b67` · `Novacore` · `world-level` · `WLD-04` · `aaa-plan`
<!-- Nexus 7ecbb5b4-1d3f-5194-88d2-756c41fec03b | 2026-12-06T13:18:24.828Z | 2026-12-06T16:09:41.713Z -->

<a name="eng-c345af49"></a>

## ENG · P1 | WLD-04 · WLD-P04f · Immutable WorldResource und transaktionale WorldInstance-Instanziierung schneiden

**Offen** · Priorität `mid` · Stufe 31 · [02 · NovaCore Engine · Development-Liste](../reference/Entwicklung.md)

**Voraussetzungen**  [ENG · WLD-P09a · Gameplay-/Visual-World-Package und getrennte Revisionsverträge spezifizieren](#eng-776a2f5e) · [ENG · CORE-P02d · Transaktionalen Entity Builder und Component-Lifetime-Contract entwickeln](CORE.md#eng-d22f47f0) · [ENG · CORE-P06b · Bounded Entity Command Buffers und deterministischen Structural Commit entwickeln](CORE.md#eng-c6e89418) · [ENG · SRV-P06d · Immutable Map Resource Cache und Warm-Load-Lifetime integrieren](SRV.md#eng-1a12182e)

**Direkte Folgeaufgaben**  [ENG · WLD-P05a · World-Bounds-Index und statische/räumliche Membership-Verträge definieren](#eng-96b21e4d) · [ENG · WLD-P06d · Cell Residency und gemeinsame Asset-Leases über World-Lifecycle organisieren](#eng-05094b47) · [ENG · WLD-P07a · World-Instance-Extraction an persistente RND Scene anbinden](#eng-32dc42eb) · [ENG · WLD-P09b · Typed World Gameplay Markers und Archetype Mapping an GPL anbinden](#eng-f5a8d968) · [STU · STU-P04f · Isolierte Preview Worlds und gemeinsame Simulation-Lifecycle etablieren](../../studio/tasks/STU.md#stu-95292489)

**Bestand / Quellcode:** GreyboxWorld hält source/collision/visual fields zusammen; CORE World-local handles/structural commit und SRV immutable map cache geplant.

**Technische Umsetzung:**

- [ ] Immutable cooked resource von mutable WorldInstance und EditorDocument trennen. <!-- e0dd4e48-d830-5849-9f2c-edd89c582a3c -->
- [ ] CORE entity builder, hierarchy und command buffer verwenden; authoritative state nicht zwischen Matches teilen. <!-- dd874ced-34b4-5bb7-b52f-5ca3def6495b -->
- [ ] Persistent→runtime entity/shape/instance mapping mit world/epoch/revision und diagnostics pflegen. <!-- 015db299-bc42-5c55-9b62-d9cca20e2a50 -->
- [ ] Candidate vollständig validieren und nötige Leases erwerben, erst dann atomar veröffentlichen. <!-- 6ca5fc19-b3cf-566c-8445-c095536514b9 -->
- [ ] Load/Unload, zwei getrennte Worlds, invalid partial load und alte worker/result leases prüfen. <!-- 832fe2ff-f8d6-5c3d-b7fa-c21e57eb8920 -->

**Abnahme:** WLD-T08/T23/T24/T36; keine veralteten handles oder partial world publication.

**Abhängigkeiten:** ENG · P1 | WLD-04 · WLD-P09a · Gameplay-/Visual-World-Package und getrennte Revisionsverträge spezifizieren; ENG · P0 | CORE-01 · CORE-P02d · Transaktionalen Entity Builder und Component-Lifetime-Contract entwickeln; ENG · P1 | CORE-03 · CORE-P06b · Bounded Entity Command Buffers und deterministischen Structural Commit entwickeln; ENG · P1 | SRV-06 · SRV-P06d · Immutable Map Resource Cache und Warm-Load-Lifetime integrieren

**Quellen (gepinnt):** [`game/include/nemisis/dev/GreyboxWorld.hpp`](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/include/nemisis/dev/GreyboxWorld.hpp) · [`game/src/world/AuthoredWorld.cpp`](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/world/AuthoredWorld.cpp) · [`engine/include/novacore/world/WorldDocument.hpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/include/novacore/world/WorldDocument.hpp)

**Status:** geplant; keine Implementierung oder neue Abnahme. Audit 06.12.2026 · Engine `b1d639714f68d0d472e1cf8e9c56786522a390ef` · Game `2abcee7e51987c221c7bb60c9b6f2874d54ce116` · Game/UI-Consumer-Pin `4957f2de14a10a8a49c74bc18d77e3904e5375bf`. Vor Umsetzung erneut abgleichen.

**STU-Integration · 07.12.2026:** Preview World instanziiert immutable WorldResource mit separatem WorldId/Runtime State; stop discards transient edits, no match authority.
Gemeinsame STU-Aufgabe: STU · P1 · STU-04 · STU-P04f · Isolierte Preview Worlds und gemeinsame Simulation-Lifecycle etablieren (native ID `95292489-92da-52eb-963d-ccd7ef51f533`). Bestehender Fach-Scope und Status bleiben erhalten.

**Weitere Teilschritte**

- [ ] Preview World instanziiert immutable WorldResource mit separatem WorldId/Runtime State; stop discards transient edits, no match authority. <!-- f13265df-8fc1-5141-a7be-03b21e5528d6 -->

`c345af49-b30e-5d10-a9cb-b3b90d85ae0c` · `Novacore` · `world-level` · `WLD-04` · `aaa-plan`
<!-- Nexus cc337a63-dae2-554a-a8c4-6a10327e01e6 | 2026-12-06T13:18:24.828Z | 2026-12-07T09:36:04.950Z -->

<a name="eng-96b21e4d"></a>

## ENG · P1 | WLD-05 · WLD-P05a · World-Bounds-Index und statische/räumliche Membership-Verträge definieren

**Offen** · Priorität `mid` · Stufe 32 · [02 · NovaCore Engine · Development-Liste](../reference/Entwicklung.md)

**Voraussetzungen**  [ENG · WLD-P04f · Immutable WorldResource und transaktionale WorldInstance-Instanziierung schneiden](#eng-c345af49) · [ENG · WLD-P02b · Playable-, Collision-, Render- und Recovery-Bounds trennen](#eng-835a8343) · [ENG · PHY-P04 · Static BVH vs. Jolt Broadphase an Legacy-KCC benchmarken](PHY.md#eng-4b08e4b2) · [ENG · CORE-P06a · Component Change Tracking und Mutation Epoch einführen](CORE.md#eng-c5e6f6d6)

**Direkte Folgeaufgaben**  [ENG · WLD-P05b · Shared mesh-lokale BVH für exakte Editor-Queries evaluieren](#eng-21ba53a2) · [ENG · WLD-P05c · World-Cook-Ranges und räumlich kohärente Geometry Clusters vorbereiten](#eng-f37a5128) · [ENG · WLD-P06b · World-Cell-Schema, eindeutige Owner- und Overlap-Referenzen entwickeln](#eng-5a77b6a5) · [ENG · WLD-P01b · World-Contract-, Cook-, Spatial- und Resource-Acceptance durchführen](#eng-af3ecbf5) · [ENG · AUD-P08b · Budgetierte Direct Sound-/Occlusion-Queries außerhalb des Audio-Pfads entwickeln](AUD.md#eng-de2be121)

**Bestand / Quellcode:** Renderer scannt worldBoxes/worldMeshes; WorldDocument find linear; PHY-03 Broadphase ist bereits eigene Aufgabe.

**Technische Umsetzung:**

- [ ] World Object Index auf persistent IDs und revisions aufsetzen; absolute transformierte Bounds je Objekt. <!-- 1b9c5ccd-4ee5-55e2-99d4-84d411667368 -->
- [ ] Static BVH oder grid candidate für World/Editor Relevance und separates dynamisches Membership prüfen. <!-- 69b9c72b-cc8b-59cd-83c2-02521ea640c3 -->
- [ ] Visual, physics und audio/query indices als Consumer aus derselben Source bauen, keine zweite PHY-Broadphase. <!-- 55830466-47fb-5364-8478-e7a262b6c865 -->
- [ ] Insert/remove/refit/dirty changes und konservative union bounds testen; keine stale references. <!-- 2fe6eaf7-5650-5e8c-a596-09d820e4a845 -->
- [ ] Brute-force Oracle für Frustum/overlap candidate coverage, 100–100k Objects und update costs. <!-- 4cc37b60-5e02-58b8-a755-a0b47d762784 -->

**Abnahme:** WLD-T15/T20/T22; kein false negative in definierten konservativen Query-Fixtures.

**Abhängigkeiten:** ENG · P1 | WLD-04 · WLD-P04f · Immutable WorldResource und transaktionale WorldInstance-Instanziierung schneiden; ENG · P0 | WLD-01 · WLD-P02b · Playable-, Collision-, Render- und Recovery-Bounds trennen; ENG · P0 | PHY-03 · PHY-P04 · Static BVH vs. Jolt Broadphase an Legacy-KCC benchmarken; ENG · P1 | CORE-03 · CORE-P06a · Component Change Tracking und Mutation Epoch einführen

**Quellen (gepinnt):** [`engine/src/world/WorldDocument.cpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/world/WorldDocument.cpp) · [`engine/src/render/CameraCulling.hpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/render/CameraCulling.hpp) · [`engine/src/render/vulkan/passes/mesh/MeshPass.cpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/render/vulkan/passes/mesh/MeshPass.cpp)

**Status:** geplant; keine Implementierung oder neue Abnahme. Audit 06.12.2026 · Engine `b1d639714f68d0d472e1cf8e9c56786522a390ef` · Game `2abcee7e51987c221c7bb60c9b6f2874d54ce116` · Game/UI-Consumer-Pin `4957f2de14a10a8a49c74bc18d77e3904e5375bf`. Vor Umsetzung erneut abgleichen.

**AUD-Integration (06.12.2026; offen):** Audio Relevance und Acoustic Geometry Queries aus gemeinsamen Bounds/World IDs ableiten.
Kanonische Audio-Consumer: ENG · P1 | AUD-08 · AUD-P08b · Budgetierte Direct Sound-/Occlusion-Queries außerhalb des Audio-Pfads entwickeln (Task de2be121-a20a-5f83-93e2-2808f0f69af5). Bestehende fachliche Ownership und Status unverändert; dies ist keine zusätzliche harte Voraussetzung für frühere Teilabnahmen.

**Weitere Teilschritte**

- [ ] AUD-Integration: Audio Relevance und Acoustic Geometry Queries aus gemeinsamen Bounds/World IDs ableiten. <!-- f8136b2f-9ef0-5a0f-98de-2b6a46006f27 -->

`96b21e4d-a6b4-5b3c-a2cc-1996f60516e4` · `Novacore` · `world-level` · `WLD-05` · `aaa-plan`
<!-- Nexus c3971a6b-2310-5498-8fdc-e5c66b01e78c | 2026-12-06T13:18:24.828Z | 2026-12-06T16:09:41.713Z -->

<a name="eng-21ba53a2"></a>

## ENG · P1 | WLD-05 · WLD-P05b · Shared mesh-lokale BVH für exakte Editor-Queries evaluieren

**Offen** · Priorität `mid` · Stufe 33 · [02 · NovaCore Engine · Development-Liste](../reference/Entwicklung.md)

**Voraussetzungen**  [ENG · WLD-P05a · World-Bounds-Index und statische/räumliche Membership-Verträge definieren](#eng-96b21e4d) · [ENG · Typisierte Asset Handles, Revisionen und CPU-Leases entwickeln](AST.md#eng-dd651d0b)

**Direkte Folgeaufgaben**  [STU · WLD-P05d · Beschleunigtes World Picking und Surface Placement integrieren](../../studio/tasks/WLD.md#stu-f1692402)

**Bestand / Quellcode:** MeshPicking.cpp world-normalized ray, inverse TRS, inverse transpose normal, linear triangle scan nach bounds; Ressourcen geteilt.

**Technische Umsetzung:**

- [ ] Existierenden meshRayHit als exakte Oracle behalten; BVH pro immutable Geometry Revision vorbereiten. <!-- 86225c4c-235a-50e6-94bd-7f3ea687d5fd -->
- [ ] Conservative bounds und robuste ray parameter bei nonuniform scale, rotation, planar/degenerate geometry prüfen. <!-- 07b2aed9-e278-597e-a74f-28e6ed55e7f5 -->
- [ ] Nearest hit, tie-break object/triangle stable IDs und surface normal Semantik festlegen. <!-- f24117ea-4659-55b1-b7f1-b1c03a9ef47c -->
- [ ] Top-level world index plus mesh-local BVH anbinden, candidate pruning ohne fehlende Treffer. <!-- ce5fd521-9270-576d-884e-1b2436d064be -->
- [ ] Reimport/retirement und 1k shared instances, Nysa-Layer, degenerate/edge fixtures gegen Oracle messen. <!-- 3badc6ba-9dfb-570c-9816-5bb276c53d19 -->

**Abnahme:** WLD-T20/T21; gleiches Ergebnis und definierte Toleranz, keine ungültige Mesh-Revision.

**Abhängigkeiten:** ENG · P1 | WLD-05 · WLD-P05a · World-Bounds-Index und statische/räumliche Membership-Verträge definieren; ENG · P0 | AST-07 · Typisierte Asset Handles, Revisionen und CPU-Leases entwickeln

**Quellen (gepinnt):** [`tools/world_editor/viewport/MeshPicking.cpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/viewport/MeshPicking.cpp) · [`tools/world_editor/assets/WorldMeshResources.cpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/assets/WorldMeshResources.cpp)

**Status:** geplant; keine Implementierung oder neue Abnahme. Audit 06.12.2026 · Engine `b1d639714f68d0d472e1cf8e9c56786522a390ef` · Game `2abcee7e51987c221c7bb60c9b6f2874d54ce116` · Game/UI-Consumer-Pin `4957f2de14a10a8a49c74bc18d77e3904e5375bf`. Vor Umsetzung erneut abgleichen.

`21ba53a2-2a36-5413-9288-ae2cb940a176` · `Novacore` · `world-level` · `WLD-05` · `aaa-plan`
<!-- Nexus 36205c33-ba57-52ee-b900-d666dab57768 | 2026-12-06T13:18:24.828Z | 2026-12-06T13:18:24.828Z -->

<a name="eng-f37a5128"></a>

## ENG · P1 | WLD-05 · WLD-P05c · World-Cook-Ranges und räumlich kohärente Geometry Clusters vorbereiten

**Offen** · Priorität `mid` · Stufe 33 · [02 · NovaCore Engine · Development-Liste](../reference/Entwicklung.md)

**Voraussetzungen**  [ENG · WLD-P05a · World-Bounds-Index und statische/räumliche Membership-Verträge definieren](#eng-96b21e4d) · [ENG · Geometry Cooker: LOD, Vertex Packing und Baking-Verträge ausbauen](AST.md#eng-06a81c27) · [ENG · Hi-Z Occlusion und fehlerbasierte LODs erweitern](RND.md#eng-60779bce)

**Bestand / Quellcode:** SpatialIndexRanges: >=6144 indices, >=24 m span, min256 triangles, max24 ranges, skip gaps>=2048, max3 draws; original index order, nur geeignete opaque full detail.

**Technische Umsetzung:**

- [ ] Vorhandenen Range-Pfad als unveränderte Baseline und Fallback behalten. <!-- 18ec37bc-625c-59cb-9588-9695c3e203f3 -->
- [ ] Beim AST Geometry Cook räumlich kohärente materialkompatible Cluster/Indexbereiche mit konservativen bounds vorbereiten. <!-- 860f2081-f704-5c40-8f02-2db7a942af11 -->
- [ ] Keine Änderung von Mesh/Collision-IDs durch rein visuelle Sortierung; color und shadow consistency prüfen. <!-- b43ab2b5-b3be-5b15-86aa-a8b4328f5236 -->
- [ ] Original ranges vs spatial sort vs cooked clusters im gleichen Nysa trace vergleichen; meshlets bleiben RND R&D. <!-- 1913796d-e8dc-52aa-ac5a-263027e31f84 -->
- [ ] Draw count, indices, bytes, upload, GPU/CPU P95/P99 und Sicht-/Seam-Parität messen. <!-- 19e6acba-374b-53a1-9aa1-73b09192c89a -->

**Abnahme:** WLD-T20/T25/T27/T35; keine abgeschnittenen sichtbaren Dreiecke; keine zweite RND visibility implementation.

**Abhängigkeiten:** ENG · P1 | WLD-05 · WLD-P05a · World-Bounds-Index und statische/räumliche Membership-Verträge definieren; ENG · P0 | AST-05 · Geometry Cooker: LOD, Vertex Packing und Baking-Verträge ausbauen; ENG · P1 | RND-03 · Hi-Z Occlusion und fehlerbasierte LODs erweitern

**Quellen (gepinnt):** [`engine/src/render/SpatialIndexRanges.hpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/render/SpatialIndexRanges.hpp) · [`engine/src/render/vulkan/resources/mesh/GpuMeshUpload.cpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/render/vulkan/resources/mesh/GpuMeshUpload.cpp) · [`tools/assets/lore_maps/geometry.py`](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/tools/assets/lore_maps/geometry.py)

**Status:** geplant; keine Implementierung oder neue Abnahme. Audit 06.12.2026 · Engine `b1d639714f68d0d472e1cf8e9c56786522a390ef` · Game `2abcee7e51987c221c7bb60c9b6f2874d54ce116` · Game/UI-Consumer-Pin `4957f2de14a10a8a49c74bc18d77e3904e5375bf`. Vor Umsetzung erneut abgleichen.

`f37a5128-cf2f-5ad0-a9af-a02167164c04` · `Novacore` · `world-level` · `WLD-05` · `aaa-plan`
<!-- Nexus 9ccf8a78-964e-5490-8e6d-67f40492338b | 2026-12-06T13:18:24.828Z | 2026-12-06T13:18:24.828Z -->

<a name="eng-5a77b6a5"></a>

## ENG · P1 | WLD-06 · WLD-P06b · World-Cell-Schema, eindeutige Owner- und Overlap-Referenzen entwickeln

**Offen** · Priorität `mid` · Stufe 33 · [02 · NovaCore Engine · Development-Liste](../reference/Entwicklung.md)

**Voraussetzungen**  [ENG · WLD-P09a · Gameplay-/Visual-World-Package und getrennte Revisionsverträge spezifizieren](#eng-776a2f5e) · [ENG · WLD-P05a · World-Bounds-Index und statische/räumliche Membership-Verträge definieren](#eng-96b21e4d) · [ENG · Prefab-, World-Cell- und HLOD-Cook-Pilot vorbereiten](AST.md#eng-ff12cd85)

**Direkte Folgeaufgaben**  [ENG · WLD-P06c · World Cell Relevance und Prefetch als AST-Streaming-Consumer entwickeln](#eng-cf7064da) · [ENG · WLD-P07a · World-Instance-Extraction an persistente RND Scene anbinden](#eng-32dc42eb) · [ENG · WLD-P07d · Room-/Portal- und konservative Visibility-Metadaten als Kandidat prüfen](#eng-ef326fb2) · [ENG · WLD-P08a · Terrain Tile Source, Material Layers und Seam-Verträge definieren](#eng-0794215b) · [ENG · AUD-P08d · Steam Audio Acoustic Bake und versionierte Probe Cells evaluieren](AUD.md#eng-67984852)

**Bestand / Quellcode:** Nysa Core/Detail große statische Mesh-Layer; kein World Partition nachgewiesen. AST-09 Cook-Pilot besitzt cell closure.

**Technische Umsetzung:**

- [ ] 16/32/64 m XZ Grid als Hypothese vergleichen; origin und negative Koordinaten explizit. <!-- 7af2516b-69c4-5916-9dda-05c23ad614ab -->
- [ ] Stable CellId, bounds, dependencies, visual/gameplay revision und optional floor/room partition definieren. <!-- 4a890be0-026e-5408-9896-3ff026bf585b -->
- [ ] Große Objekte OwnerCell+overlap refs oder cooked geometry split; keine doppelte Entity/Collider creation. <!-- aceebddc-d3e9-5359-a658-10e5ce22d1ed -->
- [ ] Globale Umgebung persistent und dynamische Entity Membership separat; Render- und Playable-Bounds nicht gleichsetzen. <!-- 62fa3b8b-16f8-5e5a-b0cb-a8252aa3710f -->
- [ ] Boundary/corner/giant object/empty cell/vertical floor fixtures und canonical cell manifest prüfen. <!-- 0842835b-95c9-5d99-ba5a-111bf7e208c7 -->

**Abnahme:** WLD-T22/T24; jede authored Instanz genau einmal logisch vorhanden.

**Abhängigkeiten:** ENG · P1 | WLD-04 · WLD-P09a · Gameplay-/Visual-World-Package und getrennte Revisionsverträge spezifizieren; ENG · P1 | WLD-05 · WLD-P05a · World-Bounds-Index und statische/räumliche Membership-Verträge definieren; ENG · P1 | AST-09 · Prefab-, World-Cell- und HLOD-Cook-Pilot vorbereiten

**Quellen (gepinnt):** [`assets/generated/lore_maps/map_nysa_core.metadata.json`](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/assets/generated/lore_maps/map_nysa_core.metadata.json) · [`game/include/nemisis/dev/GreyboxWorld.hpp`](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/include/nemisis/dev/GreyboxWorld.hpp) · [`engine/include/novacore/world/WorldDocument.hpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/include/novacore/world/WorldDocument.hpp)

**Status:** geplant; keine Implementierung oder neue Abnahme. Audit 06.12.2026 · Engine `b1d639714f68d0d472e1cf8e9c56786522a390ef` · Game `2abcee7e51987c221c7bb60c9b6f2874d54ce116` · Game/UI-Consumer-Pin `4957f2de14a10a8a49c74bc18d77e3904e5375bf`. Vor Umsetzung erneut abgleichen.

**AUD-Integration (06.12.2026; offen):** Audio Emitter/Probe Owner Cell und überlappende Referenzen eindeutig halten.
Kanonische Audio-Consumer: ENG · P2 | AUD-08 · AUD-P08d · Steam Audio Acoustic Bake und versionierte Probe Cells evaluieren (Task 67984852-e78a-571c-9fa1-2dc278099503). Bestehende fachliche Ownership und Status unverändert; dies ist keine zusätzliche harte Voraussetzung für frühere Teilabnahmen.

**Weitere Teilschritte**

- [ ] AUD-Integration: Audio Emitter/Probe Owner Cell und überlappende Referenzen eindeutig halten. <!-- df8394b5-21c9-5cb0-a205-0027b42a8bc7 -->

`5a77b6a5-af17-57b8-ae1a-b887c9f4537c` · `Novacore` · `world-level` · `WLD-06` · `aaa-plan`
<!-- Nexus 78cbfde5-c4ba-5221-be57-93be18716deb | 2026-12-06T13:18:24.828Z | 2026-12-06T16:09:41.713Z -->

<a name="eng-cf7064da"></a>

## ENG · P1 | WLD-06 · WLD-P06c · World Cell Relevance und Prefetch als AST-Streaming-Consumer entwickeln

**Offen** · Priorität `mid` · Stufe 34 · [02 · NovaCore Engine · Development-Liste](../reference/Entwicklung.md)

**Voraussetzungen**  [ENG · WLD-P06b · World-Cell-Schema, eindeutige Owner- und Overlap-Referenzen entwickeln](#eng-5a77b6a5) · [ENG · Asset-Streamer mit I/O, Decode und Residency verbinden](RND.md#eng-94def849) · [ENG · AST-P04 · Typisierten Dependency Resolver und Load Plans entwickeln](AST.md#eng-269226ed) · [ENG · CORE-P08c · Critical/Background/IO-Lanes und Thread-Affinity trennen](CORE.md#eng-b9b59ae3)

**Direkte Folgeaufgaben**  [ENG · WLD-P06d · Cell Residency und gemeinsame Asset-Leases über World-Lifecycle organisieren](#eng-05094b47) · [ENG · AUD-P09b · Audio Environment Regions und World Cell Residency anbinden](AUD.md#eng-b1f52599)

**Bestand / Quellcode:** AssetStreamer nur Request/Priority/zone/pop; GameApp asynchroner Import beim Map Loading. Kein eigener Cell IO-Backend.

**Technische Umsetzung:**

- [ ] Cell demand aus visibility, distance, Bewegung und sicheren Vorladegruppen ermitteln. <!-- 5270271b-edff-5c4e-89c0-cf9c60644088 -->
- [ ] Prefetch based on gemessene loading latency, max speed und reserve; Teleport/Respawn/Sichtwechsel berücksichtigen. <!-- b43660c4-dcdc-56a5-a3b1-72cf4356acaf -->
- [ ] Hysteresis, bounded queue/byte/CPU budget und priority aging mit AST-Load Plan abstimmen. <!-- ae10360d-dd05-54d1-b809-8c0d95feb951 -->
- [ ] World epoch/cell revision und cancellation für obsolet gewordene Requests; completion nur an gültiger World. <!-- a85bfc01-e9bd-59a8-9921-fee3c4c10ea7 -->
- [ ] Route über Cell-Grenzen, langsames IO, fehlende optional visuals und map switch prüfen. <!-- dc800597-0737-563e-870b-c3a205de0afb -->

**Abnahme:** WLD-T22/T23/T35; keine blockierende ungeplante IO während Playing; AST bleibt IO/Decode-Owner.

**Abhängigkeiten:** ENG · P1 | WLD-06 · WLD-P06b · World-Cell-Schema, eindeutige Owner- und Overlap-Referenzen entwickeln; ENG · P0 | RND-02 · Asset-Streamer mit I/O, Decode und Residency verbinden; ENG · P0 | AST-03 · AST-P04 · Typisierten Dependency Resolver und Load Plans entwickeln; ENG · P1 | CORE-05 · CORE-P08c · Critical/Background/IO-Lanes und Thread-Affinity trennen

**Quellen (gepinnt):** [`engine/src/assets/AssetStreamer.cpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/assets/AssetStreamer.cpp) · [`game/src/GameApp.cpp`](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/GameApp.cpp)

**Status:** geplant; keine Implementierung oder neue Abnahme. Audit 06.12.2026 · Engine `b1d639714f68d0d472e1cf8e9c56786522a390ef` · Game `2abcee7e51987c221c7bb60c9b6f2874d54ce116` · Game/UI-Consumer-Pin `4957f2de14a10a8a49c74bc18d77e3904e5375bf`. Vor Umsetzung erneut abgleichen.

**AUD-Integration (06.12.2026; offen):** Audio Prefetch/Relevance unabhängig von Render Visibility organisieren.
Kanonische Audio-Consumer: ENG · P1 | AUD-09 · AUD-P09b · Audio Environment Regions und World Cell Residency anbinden (Task b1f52599-ec26-59e3-8f8b-8223bab99eae). Bestehende fachliche Ownership und Status unverändert; dies ist keine zusätzliche harte Voraussetzung für frühere Teilabnahmen.

**Weitere Teilschritte**

- [ ] AUD-Integration: Audio Prefetch/Relevance unabhängig von Render Visibility organisieren. <!-- 71667a41-610b-5f3b-a297-8e2b88eba9da -->

`cf7064da-5169-5f78-a93b-e65be0360f79` · `Novacore` · `world-level` · `WLD-06` · `aaa-plan`
<!-- Nexus a4e130ff-5de1-54dc-bf4a-fc71476a4488 | 2026-12-06T13:18:24.828Z | 2026-12-06T16:09:41.713Z -->

<a name="eng-05094b47"></a>

## ENG · P1 | WLD-06 · WLD-P06d · Cell Residency und gemeinsame Asset-Leases über World-Lifecycle organisieren

**Offen** · Priorität `mid` · Stufe 35 · [02 · NovaCore Engine · Development-Liste](../reference/Entwicklung.md)

**Voraussetzungen**  [ENG · WLD-P06c · World Cell Relevance und Prefetch als AST-Streaming-Consumer entwickeln](#eng-cf7064da) · [ENG · WLD-P04f · Immutable WorldResource und transaktionale WorldInstance-Instanziierung schneiden](#eng-c345af49) · [ENG · Mip- und Geometry-Residency unter VRAM-Druck steuern](RND.md#eng-c963a833) · [ENG · Typisierte Asset Handles, Revisionen und CPU-Leases entwickeln](AST.md#eng-dd651d0b) · [ENG · GPU-Allokation, Speicherbudget und Retirement vereinheitlichen](RND.md#eng-7a184f4b) · [ENG · CORE-P07a · Gemeinsame Handle-, Borrow-, Lease- und Retirement-Konventionen definieren](CORE.md#eng-18ba151c)

**Direkte Folgeaufgaben**  [NEM · WLD-P06e · Map Loading und Visual Cell Streaming in Nemisis pilotieren](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/WLD.md#nem-6391addc) · [STU · WLD-P06g · World Cell-, Cook- und Residency-Inspector in Diagnostics integrieren](../../studio/tasks/WLD.md#stu-2e7c0d73) · [ENG · WLD-P01b · World-Contract-, Cook-, Spatial- und Resource-Acceptance durchführen](#eng-af3ecbf5) · [ENG · AUD-P08d · Steam Audio Acoustic Bake und versionierte Probe Cells evaluieren](AUD.md#eng-67984852) · [ENG · AUD-P09a · Bounded Audio Streaming und Decoder Ring Buffers integrieren](AUD.md#eng-d7425744) · [ENG · AUD-P09b · Audio Environment Regions und World Cell Residency anbinden](AUD.md#eng-b1f52599)

**Bestand / Quellcode:** GameApp cached CPU results, GPU Registrierung separat; RND retirement und AST leases kanonisch.

**Technische Umsetzung:**

- [ ] Unloaded/requested/loading/CPU ready/GPU pending/resident/active/retiring/evicted und failure states definieren. <!-- c559a0d8-adb1-5f8e-b7c5-ca53b580916f -->
- [ ] Shared dependency lease counts über alle Cells; optional visual fallback ohne authority Änderung. <!-- 0fe3c52a-c509-5073-a438-e9e2f5c861fd -->
- [ ] GPU completion/fence ausschließlich RND; logical cell retire vor physical free. <!-- cfd1da97-0da1-5fd8-85d7-f3d6c97f992c -->
- [ ] Gameplay closure vollständig pinnen, bei fehlenden kritischen Daten Match-Start ablehnen. <!-- ed5e8220-951c-5324-a1d4-729376174e5e -->
- [ ] Overlap loads, last lease release, pressure/eviction/retry und World shutdown mit in-flight jobs testen. <!-- 1c437af3-4634-55d4-89a8-3f7c22960e96 -->

**Abnahme:** WLD-T23/T24/T36; kein premature free oder unbemerkter gameplay collider unload.

**Abhängigkeiten:** ENG · P1 | WLD-06 · WLD-P06c · World Cell Relevance und Prefetch als AST-Streaming-Consumer entwickeln; ENG · P1 | WLD-04 · WLD-P04f · Immutable WorldResource und transaktionale WorldInstance-Instanziierung schneiden; ENG · P0 | RND-02 · Mip- und Geometry-Residency unter VRAM-Druck steuern; ENG · P0 | AST-07 · Typisierte Asset Handles, Revisionen und CPU-Leases entwickeln; ENG · P0 | RND-01 · GPU-Allokation, Speicherbudget und Retirement vereinheitlichen; ENG · P1 | CORE-04 · CORE-P07a · Gemeinsame Handle-, Borrow-, Lease- und Retirement-Konventionen definieren

**Quellen (gepinnt):** [`engine/include/novacore/assets/AssetStreamer.hpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/include/novacore/assets/AssetStreamer.hpp) · [`game/src/GameApp.cpp`](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/GameApp.cpp) · [`engine/include/novacore/render/Renderer.hpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/include/novacore/render/Renderer.hpp)

**Status:** geplant; keine Implementierung oder neue Abnahme. Audit 06.12.2026 · Engine `b1d639714f68d0d472e1cf8e9c56786522a390ef` · Game `2abcee7e51987c221c7bb60c9b6f2874d54ce116` · Game/UI-Consumer-Pin `4957f2de14a10a8a49c74bc18d77e3904e5375bf`. Vor Umsetzung erneut abgleichen.

**AUD-Integration (06.12.2026; offen):** Audio Cell Eviction beendet nicht gemeinsam geleaste Clips/Probe-Daten anderer Cells.
Kanonische Audio-Consumer: ENG · P2 | AUD-08 · AUD-P08d · Steam Audio Acoustic Bake und versionierte Probe Cells evaluieren (Task 67984852-e78a-571c-9fa1-2dc278099503), ENG · P1 | AUD-09 · AUD-P09a · Bounded Audio Streaming und Decoder Ring Buffers integrieren (Task d7425744-92b5-53c3-b400-c8f8e9827d04), ENG · P1 | AUD-09 · AUD-P09b · Audio Environment Regions und World Cell Residency anbinden (Task b1f52599-ec26-59e3-8f8b-8223bab99eae). Bestehende fachliche Ownership und Status unverändert; dies ist keine zusätzliche harte Voraussetzung für frühere Teilabnahmen.

**Weitere Teilschritte**

- [ ] AUD-Integration: Audio Cell Eviction beendet nicht gemeinsam geleaste Clips/Probe-Daten anderer Cells. <!-- 260b4200-92a6-5be2-ba03-4b9f3121fb35 -->

`05094b47-7650-51fe-b11c-9d3247245ab9` · `Novacore` · `world-level` · `WLD-06` · `aaa-plan`
<!-- Nexus a8ec6167-f55f-5818-8cc9-d06648ed16fb | 2026-12-06T13:18:24.828Z | 2026-12-06T16:09:41.713Z -->

<a name="eng-32dc42eb"></a>

## ENG · P1 | WLD-07 · WLD-P07a · World-Instance-Extraction an persistente RND Scene anbinden

**Offen** · Priorität `mid` · Stufe 34 · [02 · NovaCore Engine · Development-Liste](../reference/Entwicklung.md)

**Voraussetzungen**  [ENG · WLD-P04f · Immutable WorldResource und transaktionale WorldInstance-Instanziierung schneiden](#eng-c345af49) · [ENG · WLD-P06b · World-Cell-Schema, eindeutige Owner- und Overlap-Referenzen entwickeln](#eng-5a77b6a5) · [ENG · Persistente Render Scene und GPU Instance Storage einführen](RND.md#eng-c4827120) · [ENG · CORE-P06a · Component Change Tracking und Mutation Epoch einführen](CORE.md#eng-c5e6f6d6)

**Direkte Folgeaufgaben**  [ENG · WLD-P07b · World Instance Batch Compatibility und RND-Consumer-Gates definieren](#eng-99116f30) · [ENG · WLD-P07c · World Geometry Variant Profile und LOD-/HLOD-Übergangsverträge liefern](#eng-65f06e3e) · [STU · STU-P04h · WorldMeshResources auf revisionsbasierte Dirty- und Dependency-Deltas umstellen](../../studio/tasks/STU.md#stu-bb7db904)

**Bestand / Quellcode:** worldMeshDraw teilt TRS-Konvertierung zwischen Studio/Game; Game baut frame.worldMeshes neu auf; RND-03 besitzt GPU Scene.

**Technische Umsetzung:**

- [ ] World persistent IDs zu Render instance handles mappen; nur changed transform/material/visibility/LOD data extrahieren. <!-- f5a3bc00-fcdb-5d47-bb83-cf7d931e9f72 -->
- [ ] CORE dirty tracking und immutable world snapshots verwenden; statische Daten nicht jedes Frame komplett neu allokieren. <!-- 6a14a1dc-a9cb-5e13-b400-10950bd050b9 -->
- [ ] Cell activation/retirement, selection IDs und separate gameplay collision mapping erhalten. <!-- f73d67a6-42e1-5aea-a3c1-e45e160476d2 -->
- [ ] Existing RenderFrameInfo als Legacy/Debug adapter erhalten; identische TRS und shadow flags vergleichen. <!-- 067e7004-30f9-5b1b-8754-a3177a566112 -->
- [ ] CPU extraction P99, allocations/bytes und submission counts am gleichen Nysa/Frontier-Trace messen. <!-- 9eb6102c-1234-5325-9898-49dc9ed54cef -->

**Abnahme:** WLD-T22/T25/T27/T35; RND Scene ist kanonischer Render-Owner.

**Abhängigkeiten:** ENG · P1 | WLD-04 · WLD-P04f · Immutable WorldResource und transaktionale WorldInstance-Instanziierung schneiden; ENG · P1 | WLD-06 · WLD-P06b · World-Cell-Schema, eindeutige Owner- und Overlap-Referenzen entwickeln; ENG · P1 | RND-03 · Persistente Render Scene und GPU Instance Storage einführen; ENG · P1 | CORE-03 · CORE-P06a · Component Change Tracking und Mutation Epoch einführen

**Quellen (gepinnt):** [`engine/include/novacore/render/WorldMeshDraw.hpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/include/novacore/render/WorldMeshDraw.hpp) · [`game/src/dev/DevRangeRenderScene.cpp`](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/dev/DevRangeRenderScene.cpp) · [`engine/include/novacore/render/Renderer.hpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/include/novacore/render/Renderer.hpp)

**Status:** geplant; keine Implementierung oder neue Abnahme. Audit 06.12.2026 · Engine `b1d639714f68d0d472e1cf8e9c56786522a390ef` · Game `2abcee7e51987c221c7bb60c9b6f2874d54ce116` · Game/UI-Consumer-Pin `4957f2de14a10a8a49c74bc18d77e3904e5375bf`. Vor Umsetzung erneut abgleichen.

**STU-Integration · 07.12.2026:** Editor Dirty Object/Dependency Delta an WLD Render Extraction anbinden; keine full scene rebuild bei unveränderter World.
Gemeinsame STU-Aufgabe: STU · P1 · STU-05 · STU-P04h · WorldMeshResources auf revisionsbasierte Dirty- und Dependency-Deltas umstellen (native ID `bb7db904-9f80-5f06-a6cf-509abafc5e68`). Bestehender Fach-Scope und Status bleiben erhalten.

**Weitere Teilschritte**

- [ ] Editor Dirty Object/Dependency Delta an WLD Render Extraction anbinden; keine full scene rebuild bei unveränderter World. <!-- db558adc-10d7-5f57-974d-3fd938f55272 -->

`32dc42eb-1914-5890-b3d8-3d64388a1647` · `Novacore` · `world-level` · `WLD-07` · `aaa-plan`
<!-- Nexus 3d531839-06bc-52ec-b311-666fc53706a2 | 2026-12-06T13:18:24.828Z | 2026-12-07T09:36:04.950Z -->

<a name="eng-99116f30"></a>

## ENG · P1 | WLD-07 · WLD-P07b · World Instance Batch Compatibility und RND-Consumer-Gates definieren

**Offen** · Priorität `mid` · Stufe 35 · [02 · NovaCore Engine · Development-Liste](../reference/Entwicklung.md)

**Voraussetzungen**  [ENG · WLD-P07a · World-Instance-Extraction an persistente RND Scene anbinden](#eng-32dc42eb) · [ENG · GPU Frustum Culling und Multi-Draw Indirect umsetzen](RND.md#eng-68c327bc) · [ENG · AST-P03 · Shared Geometry ohne Material-/Tiling-Kopien](AST.md#eng-aff4cbc1)

**Direkte Folgeaufgaben**  [ENG · WLD-P08b · Deterministische Foliage Species, Placement Masks und Cell Records definieren](#eng-aa55528e) · [NEM · WLD-P07e · Nemisis World-Presentation auf gemeinsame Instance-/Material-/LOD-Verträge migrieren](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/WLD.md#nem-158107bc) · [ENG · WLD-P01b · World-Contract-, Cook-, Spatial- und Resource-Acceptance durchführen](#eng-af3ecbf5)

**Bestand / Quellcode:** MeshPass vkCmdDrawIndexed(...,1,...), WorldBoxPass vkCmdDraw(...,1,...); sharing nicht hardware instancing.

**Technische Umsetzung:**

- [ ] World-Instance-Records mit geometry/material/pipeline/LOD/range/pass/flags und stable ID liefern. <!-- 533238ef-b064-5f9d-ae9b-509de76f4701 -->
- [ ] RND-03 Instancing/MDI-Implementierung verwenden, nicht doppelt entwickeln; separate transparent/opaque/shadow policies. <!-- 100392a4-fe44-5572-8508-d5d3b4e88d55 -->
- [ ] Gleiche Geometry, viele Instances, Material/LOD split und conservative visibility fixture erzeugen. <!-- d3300edc-4375-5f5d-bd9b-3144559b8ce5 -->
- [ ] Color/shadow parity, previous transforms und fallback draw path prüfen. <!-- 6ede84f7-784b-5faf-8300-ba5abca9d722 -->
- [ ] 1k/10k repeated modules, CPU record time, draw counts, GPU time und bytes in RND-Benchmark integrieren. <!-- 07b57420-ec19-59f9-b511-00ba6816162c -->

**Abnahme:** WLD-T25/T27/T35; keine ausgelassenen Draws, kein behaupteter FPS-Gewinn vor Messung.

**Abhängigkeiten:** ENG · P1 | WLD-07 · WLD-P07a · World-Instance-Extraction an persistente RND Scene anbinden; ENG · P1 | RND-03 · GPU Frustum Culling und Multi-Draw Indirect umsetzen; ENG · P0 | AST-02 · AST-P03 · Shared Geometry ohne Material-/Tiling-Kopien

**Quellen (gepinnt):** [`engine/src/render/vulkan/passes/mesh/MeshPass.cpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/render/vulkan/passes/mesh/MeshPass.cpp) · [`engine/src/render/vulkan/passes/world/WorldBoxPass.cpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/render/vulkan/passes/world/WorldBoxPass.cpp) · [`tests/world/authored_world_tests.cpp`](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/tests/world/authored_world_tests.cpp)

**Status:** geplant; keine Implementierung oder neue Abnahme. Audit 06.12.2026 · Engine `b1d639714f68d0d472e1cf8e9c56786522a390ef` · Game `2abcee7e51987c221c7bb60c9b6f2874d54ce116` · Game/UI-Consumer-Pin `4957f2de14a10a8a49c74bc18d77e3904e5375bf`. Vor Umsetzung erneut abgleichen.

`99116f30-d64c-545e-b26b-6b8a0f5ec1e5` · `Novacore` · `world-level` · `WLD-07` · `aaa-plan`
<!-- Nexus 8f2f49b7-7009-57cf-a500-4ef252926dd7 | 2026-12-06T13:18:24.828Z | 2026-12-06T13:18:24.828Z -->

<a name="eng-65f06e3e"></a>

## ENG · P1 | WLD-07 · WLD-P07c · World Geometry Variant Profile und LOD-/HLOD-Übergangsverträge liefern

**Offen** · Priorität `mid` · Stufe 35 · [02 · NovaCore Engine · Development-Liste](../reference/Entwicklung.md)

**Voraussetzungen**  [ENG · WLD-P07a · World-Instance-Extraction an persistente RND Scene anbinden](#eng-32dc42eb) · [ENG · Hi-Z Occlusion und fehlerbasierte LODs erweitern](RND.md#eng-60779bce) · [ENG · Geometry Cooker: LOD, Vertex Packing und Baking-Verträge ausbauen](AST.md#eng-06a81c27) · [ENG · Prefab-, World-Cell- und HLOD-Cook-Pilot vorbereiten](AST.md#eng-ff12cd85)

**Direkte Folgeaufgaben**  [NEM · WLD-P07e · Nemisis World-Presentation auf gemeinsame Instance-/Material-/LOD-Verträge migrieren](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/WLD.md#nem-158107bc) · [ENG · WLD-P01b · World-Contract-, Cook-, Spatial- und Resource-Acceptance durchführen](#eng-af3ecbf5)

**Bestand / Quellcode:** Prototype prop16m/model22m; GeometryLod color165/80px shadow240/115px, radial distance/bounds; kein allgemeines hysteresis profile im Header.

**Technische Umsetzung:**

- [ ] Asset variants, local bounds, geometric error, screen coverage und role in einem versionierten World LOD profile ausdrücken. <!-- 64d76901-145d-5da2-a295-629ac7936118 -->
- [ ] Near/far mesh swaps und index LODs in RND Auswahl koordinieren; keine doppelte unabhängige Entscheidung. <!-- 6c93cc9b-fe65-5e7f-b856-520adf870283 -->
- [ ] Enter/exit hysteresis, resident fallback, cut/teleport reset und separate shadow policy definieren. <!-- d751d8e8-bb54-5c46-a7be-82b42eedf876 -->
- [ ] HLOD cell-local cluster und bounds/visual fidelity als AST-09 Pilot, Gameplay collision hash unverändert. <!-- 17123457-a23d-534c-bc1b-da1038d467b6 -->
- [ ] Vergleich an Nysa sample vault und Fernarchitektur mit gleicher Kameraroute, FOV/Resolution prüfen. <!-- d400825a-cd40-59d0-9fb8-93c21b402c69 -->

**Abnahme:** WLD-T28/T24/T35; keine LOD-Popping-/Visibility-Regression im definierten Profil.

**Abhängigkeiten:** ENG · P1 | WLD-07 · WLD-P07a · World-Instance-Extraction an persistente RND Scene anbinden; ENG · P1 | RND-03 · Hi-Z Occlusion und fehlerbasierte LODs erweitern; ENG · P0 | AST-05 · Geometry Cooker: LOD, Vertex Packing und Baking-Verträge ausbauen; ENG · P1 | AST-09 · Prefab-, World-Cell- und HLOD-Cook-Pilot vorbereiten

**Quellen (gepinnt):** [`engine/src/render/visibility/GeometryLod.hpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/render/visibility/GeometryLod.hpp) · [`engine/src/render/vulkan/passes/mesh/MeshDrawMath.hpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/render/vulkan/passes/mesh/MeshDrawMath.hpp) · [`game/src/dev/DevRangeRenderScene.cpp`](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/dev/DevRangeRenderScene.cpp)

**Status:** geplant; keine Implementierung oder neue Abnahme. Audit 06.12.2026 · Engine `b1d639714f68d0d472e1cf8e9c56786522a390ef` · Game `2abcee7e51987c221c7bb60c9b6f2874d54ce116` · Game/UI-Consumer-Pin `4957f2de14a10a8a49c74bc18d77e3904e5375bf`. Vor Umsetzung erneut abgleichen.

`65f06e3e-5487-5c7d-a0ce-fd2e77e61f5d` · `Novacore` · `world-level` · `WLD-07` · `aaa-plan`
<!-- Nexus d6831187-0845-5596-aab8-93f0684e6413 | 2026-12-06T13:18:24.828Z | 2026-12-06T13:18:24.828Z -->

<a name="eng-ef326fb2"></a>

## ENG · P2 | WLD-07 · WLD-P07d · Room-/Portal- und konservative Visibility-Metadaten als Kandidat prüfen

**Offen** · Priorität `low` · Stufe 34 · [02 · NovaCore Engine · Development-Liste](../reference/Entwicklung.md)

**Voraussetzungen**  [ENG · WLD-P06b · World-Cell-Schema, eindeutige Owner- und Overlap-Referenzen entwickeln](#eng-5a77b6a5) · [ENG · Hi-Z Occlusion und fehlerbasierte LODs erweitern](RND.md#eng-60779bce)

**Direkte Folgeaufgaben**  [ENG · AUD-P08c · Acoustic Rooms, Portals und Reverb Sends integrieren](AUD.md#eng-a38439a8)

**Bestand / Quellcode:** Frustum/Index-Range vorhanden; kein allgemeiner Portal-/PVS-World-Vertrag.

**Technische Umsetzung:**

- [ ] Authored RoomVolume/Portal adjacency und offene Outdoor-Regionen als optionale World metadata definieren. <!-- d41f415e-0249-5970-a107-d40a45106ae6 -->
- [ ] Mit static cell BVH und RND Hi-Z vergleichen; nicht alle Visibility-Backends gleichzeitig produktiv pflegen. <!-- 82c84a51-c86a-58e1-bfd1-0a8bf2f9d3ec -->
- [ ] Dynamische Türen/Portal state und camera cut konservativ behandeln. <!-- e85891f1-6b30-5200-aab7-c33a1fa91cd3 -->
- [ ] Shadow casters, offene Außenbereiche und nicht sichtbare Gameplay entities getrennt halten. <!-- 244a16dd-d250-5acf-a0bf-2122fddea403 -->
- [ ] Fixture mit verbundenen Räumen, offenen Türen und schnellen Kamerawechseln gegen ungecullten Oracle prüfen. <!-- 44198fc5-6a92-5ead-9635-b7d3992a8f5f -->

**Abnahme:** WLD-T20/T27/T35; Entscheidung erst nach measured benefit, kein verpflichtender PVS-Rollout.

**Abhängigkeiten:** ENG · P1 | WLD-06 · WLD-P06b · World-Cell-Schema, eindeutige Owner- und Overlap-Referenzen entwickeln; ENG · P1 | RND-03 · Hi-Z Occlusion und fehlerbasierte LODs erweitern

**Quellen (gepinnt):** [`engine/src/render/CameraCulling.hpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/render/CameraCulling.hpp) · [`engine/src/render/SpatialIndexRanges.hpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/render/SpatialIndexRanges.hpp) · [`tools/world_editor/construction/RoomTool.cpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/construction/RoomTool.cpp)

**Status:** geplant; keine Implementierung oder neue Abnahme. Audit 06.12.2026 · Engine `b1d639714f68d0d472e1cf8e9c56786522a390ef` · Game `2abcee7e51987c221c7bb60c9b6f2874d54ce116` · Game/UI-Consumer-Pin `4957f2de14a10a8a49c74bc18d77e3904e5375bf`. Vor Umsetzung erneut abgleichen.

**AUD-Integration (06.12.2026; offen):** Room-/Portal-IDs auch für akustische Verbindungen nutzbar machen; akustische und visuelle Policy getrennt.
Kanonische Audio-Consumer: ENG · P1 | AUD-08 · AUD-P08c · Acoustic Rooms, Portals und Reverb Sends integrieren (Task a38439a8-dc56-5559-909b-389a5ed71a6c). Bestehende fachliche Ownership und Status unverändert; dies ist keine zusätzliche harte Voraussetzung für frühere Teilabnahmen.

**Weitere Teilschritte**

- [ ] AUD-Integration: Room-/Portal-IDs auch für akustische Verbindungen nutzbar machen; akustische und visuelle Policy getrennt. <!-- a33c347c-869c-58b7-b6c9-972bd87dbabd -->

`ef326fb2-eee1-55ca-bc57-2a7f2bc479fe` · `Novacore` · `world-level` · `WLD-07` · `aaa-plan`
<!-- Nexus 15a1d031-5b40-535b-baf9-76e0d5498f72 | 2026-12-06T13:18:24.828Z | 2026-12-06T16:09:41.713Z -->

<a name="eng-0794215b"></a>

## ENG · P1 | WLD-08 · WLD-P08a · Terrain Tile Source, Material Layers und Seam-Verträge definieren

**Offen** · Priorität `mid` · Stufe 34 · [02 · NovaCore Engine · Development-Liste](../reference/Entwicklung.md)

**Voraussetzungen**  [ENG · WLD-P06b · World-Cell-Schema, eindeutige Owner- und Overlap-Referenzen entwickeln](#eng-5a77b6a5) · [ENG · Convex-, Compound-, Static-Mesh- und Heightfield-Shapes über Jolt anbinden](PHY.md#eng-a57e9fcc) · [ENG · Collision-/Surface-Cook-Vertrag für Render, Physics und Server](AST.md#eng-24e48618) · [ENG · Terrain Tiles und GPU-Vegetation skalierbar integrieren](RND.md#eng-3ad90626)

**Direkte Folgeaufgaben**  [ENG · WLD-P08b · Deterministische Foliage Species, Placement Masks und Cell Records definieren](#eng-aa55528e) · [NEM · WLD-P08d · Nysa-Terrain-Shelf gegen gemeinsamen Terrain-/Collision-Vertrag evaluieren](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/WLD.md#nem-c69ebf52) · [STU · WLD-P08f · Terrain- und Foliage-Authoring als kleine validierte Slices integrieren](../../studio/tasks/WLD.md#stu-7146148c) · [ENG · WLD-P01b · World-Contract-, Cook-, Spatial- und Resource-Acceptance durchführen](#eng-af3ecbf5)

**Bestand / Quellcode:** Nysa terrain Python cooks continuous crest + KCC treads; PHY-06 heightfield/static mesh und RND terrain/vegetation existieren als Tasks.

**Technische Umsetzung:**

- [ ] Heightfield für single-height XZ und static mesh für Überhänge/Höhlen als explizite Policies definieren. <!-- 2d1aaec3-a622-50be-acbe-48cb2ff4bd94 -->
- [ ] Tile IDs, spacing/resolution, height samples, bounds, layers/holes/masks und shared edge coordinates speichern. <!-- b54b6eb4-6c02-5008-82a7-cbba047f8e21 -->
- [ ] Dieselbe canonical height/collision source an PHY-/AST-Cooker geben; visual tessellation/LOD darf collision nicht ändern. <!-- d2bb187d-bfaf-5777-8907-5d1b16a45167 -->
- [ ] Tile seams, normals, border sample ownership, holes und off-origin transforms prüfen. <!-- 8e4a4ed9-4cc2-5ecc-8ca2-9422de69addd -->
- [ ] Kleine TerrainFixture mit render/physics/query/foot support Parität erstellen, vor Nysa Migration freigeben. <!-- 0dd1f3a6-6cfc-5114-91e0-ca65aa95aab8 -->

**Abnahme:** WLD-T29; keine neue RND heightfield shader oder PHY solver Implementierung.

**Abhängigkeiten:** ENG · P1 | WLD-06 · WLD-P06b · World-Cell-Schema, eindeutige Owner- und Overlap-Referenzen entwickeln; ENG · P1 | PHY-06 · Convex-, Compound-, Static-Mesh- und Heightfield-Shapes über Jolt anbinden; ENG · P1 | AST-05 · Collision-/Surface-Cook-Vertrag für Render, Physics und Server; ENG · P1 | RND-06 · Terrain Tiles und GPU-Vegetation skalierbar integrieren

**Quellen (gepinnt):** [`tools/assets/lore_maps/nysa_terrain.py`](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/tools/assets/lore_maps/nysa_terrain.py) · [`engine/include/novacore/world/WorldDocument.hpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/include/novacore/world/WorldDocument.hpp)

**Status:** geplant; keine Implementierung oder neue Abnahme. Audit 06.12.2026 · Engine `b1d639714f68d0d472e1cf8e9c56786522a390ef` · Game `2abcee7e51987c221c7bb60c9b6f2874d54ce116` · Game/UI-Consumer-Pin `4957f2de14a10a8a49c74bc18d77e3904e5375bf`. Vor Umsetzung erneut abgleichen.

`0794215b-57c6-5485-bf0b-11898df142d4` · `Novacore` · `world-level` · `WLD-08` · `aaa-plan`
<!-- Nexus 5768c5b7-4ea6-5bd6-8dd2-e33869484274 | 2026-12-06T13:18:24.828Z | 2026-12-06T13:18:24.828Z -->

<a name="eng-aa55528e"></a>

## ENG · P1 | WLD-08 · WLD-P08b · Deterministische Foliage Species, Placement Masks und Cell Records definieren

**Offen** · Priorität `mid` · Stufe 36 · [02 · NovaCore Engine · Development-Liste](../reference/Entwicklung.md)

**Voraussetzungen**  [ENG · WLD-P08a · Terrain Tile Source, Material Layers und Seam-Verträge definieren](#eng-0794215b) · [ENG · WLD-P07b · World Instance Batch Compatibility und RND-Consumer-Gates definieren](#eng-99116f30) · [ENG · Terrain Tiles und GPU-Vegetation skalierbar integrieren](RND.md#eng-3ad90626)

**Direkte Folgeaufgaben**  [NEM · WLD-P08e · Nysa-Biome und Lore Environment Profiles datengetrieben migrieren](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/WLD.md#nem-bb258076) · [STU · WLD-P08f · Terrain- und Foliage-Authoring als kleine validierte Slices integrieren](../../studio/tasks/WLD.md#stu-7146148c) · [ENG · WLD-P01b · World-Contract-, Cook-, Spatial- und Resource-Acceptance durchführen](#eng-af3ecbf5)

**Bestand / Quellcode:** nysa_biome.py seeded bands, vegetation baked in core/detail, planar puddles dekorativ; keine allgemeine Foliage runtime.

**Technische Umsetzung:**

- [ ] Species references (geometry/material/LOD/collision policy) und compacte instance records statt full ECS je Gras definieren. <!-- 39530749-6688-596a-b9b0-1889d1ea9852 -->
- [ ] Versionierte seeds, density, slope/height/material masks, exclusion volumes und spacing mit reproduzierbarer generation. <!-- 19904954-3383-5719-8759-99f213026d76 -->
- [ ] Stable per-cell placement identity, seam ownership und incremental invalidation prüfen. <!-- ec8a2b7e-bfd5-50ad-9bbc-72d404a711a0 -->
- [ ] Gameplay-relevante Stämme/Blocker explizit separat cooken; reine Deko beeinflusst gameplay hash nicht. <!-- 36431b63-ff74-553e-9a83-a8413759bae6 -->
- [ ] 1k/10k/100k instance workload an RND vegetation/instancing koppeln; Sichtbarkeit/Low-Preset-Fairness prüfen. <!-- 51325178-0208-53ee-8cce-a03bb540e707 -->

**Abnahme:** WLD-T30/T24/T35; deterministische placement und collision independence.

**Abhängigkeiten:** ENG · P1 | WLD-08 · WLD-P08a · Terrain Tile Source, Material Layers und Seam-Verträge definieren; ENG · P1 | WLD-07 · WLD-P07b · World Instance Batch Compatibility und RND-Consumer-Gates definieren; ENG · P1 | RND-06 · Terrain Tiles und GPU-Vegetation skalierbar integrieren

**Quellen (gepinnt):** [`tools/assets/lore_maps/nysa_biome.py`](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/tools/assets/lore_maps/nysa_biome.py) · [`tools/assets/lore_maps/field_kit.py`](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/tools/assets/lore_maps/field_kit.py) · [`tools/assets/cook_lore_maps.py`](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/tools/assets/cook_lore_maps.py)

**Status:** geplant; keine Implementierung oder neue Abnahme. Audit 06.12.2026 · Engine `b1d639714f68d0d472e1cf8e9c56786522a390ef` · Game `2abcee7e51987c221c7bb60c9b6f2874d54ce116` · Game/UI-Consumer-Pin `4957f2de14a10a8a49c74bc18d77e3904e5375bf`. Vor Umsetzung erneut abgleichen.

`aa55528e-256d-5162-ae0d-3a643cea708e` · `Novacore` · `world-level` · `WLD-08` · `aaa-plan`
<!-- Nexus 64ccfa16-9a98-5093-8313-81319021541b | 2026-12-06T13:18:24.828Z | 2026-12-06T13:18:24.828Z -->

<a name="eng-f81f8311"></a>

## ENG · P1 | WLD-08 · WLD-P08c · Typed Environment-, Light- und Surface-Regionen als World-Verträge entwickeln

**Offen** · Priorität `mid` · Stufe 16 · [02 · NovaCore Engine · Development-Liste](../reference/Entwicklung.md)

**Voraussetzungen**  [ENG · WLD-P04a · Versioniertes World Source Model und stabile Object-Indizes definieren](#eng-8a659687) · [ENG · Physikalische Atmosphäre, Sonne und Wetter-Datenmodell entwickeln](RND.md#eng-c574e3a4) · [ENG · Material-/Shader-Asset-Cook und Surface-Type-Referenzen definieren](AST.md#eng-89dd22b8) · [ENG · Physics Material Registry und Surface Response aus AST anbinden](PHY.md#eng-df81c9b9) · [ENG · Wasser, nasse Oberflächen, Schnee und Eis als Materialsystem ausbauen](RND.md#eng-425bb45b)

**Direkte Folgeaufgaben**  [NEM · WLD-P08e · Nysa-Biome und Lore Environment Profiles datengetrieben migrieren](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/WLD.md#nem-bb258076) · [STU · WLD-P08g · Environment-, Light- und Surface-Regions in bestehende World-Inspector-Panels integrieren](../../studio/tasks/WLD.md#stu-72c532ca) · [ENG · AUD-P07a · Gemeinsamen Surface-Audio-Contact-Vertrag definieren](AUD.md#eng-28b309d9) · [ENG · AUD-P08a · Akustische Material- und Geometry-Policies im World Contract ergänzen](AUD.md#eng-0f13a5fb) · [ENG · AUD-P08c · Acoustic Rooms, Portals und Reverb Sends integrieren](AUD.md#eng-a38439a8) · [ENG · AUD-P09b · Audio Environment Regions und World Cell Residency anbinden](AUD.md#eng-b1f52599) · [NEM · AUD-P09c · Datengetriebene Nemisis Map-Ambience-Profile pilotieren](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/AUD.md#nem-c7563f02)

**Bestand / Quellcode:** PrototypeMap profile mit day/night, ambient/haze/clouds/sun/fog; Game builder map-specific branches.

**Technische Umsetzung:**

- [ ] EnvironmentProfile mit sky/sun/ambient/fog/weather refs, persistent world light IDs und local/global volumes definieren. <!-- f556af1a-a347-52f5-9ec5-da6dec4a1fbe -->
- [ ] SurfaceType links zu MOV/PHY/Audio/FX explizit von PBR-Texturen unterscheiden. <!-- cf3c3520-665c-5ce8-b217-1bdc1c55fa07 -->
- [ ] Water/puddle/snow/ice/fire/reflection probe/footstep regions als typed metadata, eigentliche Technologie bei Fachsystemen. <!-- 8eb94a26-3e5e-54c4-bc3a-2dc35872e80f -->
- [ ] Visual-only parameters getrennt vom gameplay-relevanten weather/surface state und Manifest. <!-- 259ec429-12e3-56cb-ae95-7b246c5ae329 -->
- [ ] Day/night, region boundary, local lights und verschiedene Quality Presets gegen bestehende Map-Identität prüfen. <!-- 5a9366bc-5119-564d-bcc8-350bc51ab7b0 -->

**Abnahme:** WLD-T19/T32/T33/T35; keine zweite Atmosphere-/Material-Runtime.

**Abhängigkeiten:** ENG · P1 | WLD-02 · WLD-P04a · Versioniertes World Source Model und stabile Object-Indizes definieren; ENG · P1 | RND-06 · Physikalische Atmosphäre, Sonne und Wetter-Datenmodell entwickeln; ENG · P1 | AST-05 · Material-/Shader-Asset-Cook und Surface-Type-Referenzen definieren; ENG · P1 | PHY-07 · Physics Material Registry und Surface Response aus AST anbinden; ENG · P1 | RND-06 · Wasser, nasse Oberflächen, Schnee und Eis als Materialsystem ausbauen

**Quellen (gepinnt):** [`game/include/nemisis/dev/GreyboxWorld.hpp`](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/include/nemisis/dev/GreyboxWorld.hpp) · [`game/src/dev/DevRangeRenderScene.cpp`](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/dev/DevRangeRenderScene.cpp) · [`tools/assets/lore_maps/nysa_biome.py`](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/tools/assets/lore_maps/nysa_biome.py)

**Status:** geplant; keine Implementierung oder neue Abnahme. Audit 06.12.2026 · Engine `b1d639714f68d0d472e1cf8e9c56786522a390ef` · Game `2abcee7e51987c221c7bb60c9b6f2874d54ce116` · Game/UI-Consumer-Pin `4957f2de14a10a8a49c74bc18d77e3904e5375bf`. Vor Umsetzung erneut abgleichen.

**AUD-Integration (06.12.2026; offen):** Environment/Surface/Room Regions mit AcousticMaterial- und SoundEvent-Referenzen erweitern.
Kanonische Audio-Consumer: ENG · P1 | AUD-07 · AUD-P07a · Gemeinsamen Surface-Audio-Contact-Vertrag definieren (Task 28b309d9-ad80-5056-a5d8-3542293fdbc3), ENG · P1 | AUD-08 · AUD-P08a · Akustische Material- und Geometry-Policies im World Contract ergänzen (Task 0f13a5fb-d4ae-55cb-aba0-88de0f3634ba), ENG · P1 | AUD-08 · AUD-P08c · Acoustic Rooms, Portals und Reverb Sends integrieren (Task a38439a8-dc56-5559-909b-389a5ed71a6c), ENG · P1 | AUD-09 · AUD-P09b · Audio Environment Regions und World Cell Residency anbinden (Task b1f52599-ec26-59e3-8f8b-8223bab99eae), NEM · P1 | AUD-09 · AUD-P09c · Datengetriebene Nemisis Map-Ambience-Profile pilotieren (Task c7563f02-a932-5ec1-854d-934a03d0c546). Bestehende fachliche Ownership und Status unverändert; dies ist keine zusätzliche harte Voraussetzung für frühere Teilabnahmen.

**Weitere Teilschritte**

- [ ] AUD-Integration: Environment/Surface/Room Regions mit AcousticMaterial- und SoundEvent-Referenzen erweitern. <!-- a12cdf00-0d9e-5fa3-9882-ace18cd32997 -->

`f81f8311-8b78-5531-997d-4a02c6d27eac` · `Novacore` · `world-level` · `WLD-08` · `aaa-plan`
<!-- Nexus d71cf728-9563-5e2d-9355-9ad680898e26 | 2026-12-06T13:18:24.828Z | 2026-12-06T16:09:41.713Z -->

<a name="eng-f5a8d968"></a>

## ENG · P1 | WLD-09 · WLD-P09b · Typed World Gameplay Markers und Archetype Mapping an GPL anbinden

**Offen** · Priorität `mid` · Stufe 32 · [02 · NovaCore Engine · Development-Liste](../reference/Entwicklung.md)

**Voraussetzungen**  [ENG · WLD-P04f · Immutable WorldResource und transaktionale WorldInstance-Instanziierung schneiden](#eng-c345af49) · [ENG · GPL-P07g · Gameplay Entity Factory und Prefab-Component-Vertrag vorbereiten](GPL.md#eng-942bb6b5) · [ENG · GPL-P07e · Generische Interaction Definitions, Candidate- und Commit-Vertrag entwickeln](GPL.md#eng-5f36529c) · [ENG · PHY-P08 · Swept Trigger, Occupancy und kritische Event-Pfade entwickeln](PHY.md#eng-efb07906)

**Direkte Folgeaufgaben**  [ENG · WLD-P09c · Authored Spawn-/Traversal-Profile und Clearance-Reports bereitstellen](#eng-a094bcf2) · [NEM · WLD-P09e · Authored Gameplay Entities im Training und Match tatsächlich konsumieren](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/WLD.md#nem-0304167f) · [ENG · WLD-P01b · World-Contract-, Cook-, Spatial- und Resource-Acceptance durchführen](#eng-af3ecbf5)

**Bestand / Quellcode:** WorldMarker nur type string; standalone AuthoredWorld akzeptiert spawn; .map overlay boxes/meshes.

**Technische Umsetzung:**

- [ ] Schema IDs/required fields für Spawn, Traversal, Interaction, Trigger, Platform, Door, Objective, Camera, Effects/Audio Region definieren. <!-- 2997fcfd-8517-574b-b4af-9429f99c3e15 -->
- [ ] GPL Entity Factory und CORE Reflection nutzen; typed stable references und asset closure. <!-- f984e92a-5182-5a54-a64d-a3b4a69d4cc6 -->
- [ ] Legacy unsupported markers explizit ablehnen oder migrieren, keine stillen No-op Entities. <!-- aeaa60cf-0f9b-5271-adff-d8a3eea23bb7 -->
- [ ] Authority/preview/visual semantics pro marker und world instantiation phase festlegen. <!-- 12e3a7d7-0db7-5d3a-a2d3-865923756c26 -->
- [ ] Ein authored spawn/interaction/trigger fixture vollständig cooken und tatsächlichen Consumer nachweisen. <!-- 8999a255-1a59-5fc0-8dcb-0272a57b5f2c -->

**Abnahme:** WLD-T32/T33; neue Marker nicht automatisch als implementierte Game Mode Features deklarieren.

**Abhängigkeiten:** ENG · P1 | WLD-04 · WLD-P04f · Immutable WorldResource und transaktionale WorldInstance-Instanziierung schneiden; ENG · P1 | GPL-07 · GPL-P07g · Gameplay Entity Factory und Prefab-Component-Vertrag vorbereiten; ENG · P1 | GPL-07 · GPL-P07e · Generische Interaction Definitions, Candidate- und Commit-Vertrag entwickeln; ENG · P0 | PHY-07 · PHY-P08 · Swept Trigger, Occupancy und kritische Event-Pfade entwickeln

**Quellen (gepinnt):** [`engine/include/novacore/world/WorldDocument.hpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/include/novacore/world/WorldDocument.hpp) · [`game/src/world/AuthoredWorld.cpp`](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/world/AuthoredWorld.cpp)

**Status:** geplant; keine Implementierung oder neue Abnahme. Audit 06.12.2026 · Engine `b1d639714f68d0d472e1cf8e9c56786522a390ef` · Game `2abcee7e51987c221c7bb60c9b6f2874d54ce116` · Game/UI-Consumer-Pin `4957f2de14a10a8a49c74bc18d77e3904e5375bf`. Vor Umsetzung erneut abgleichen.

`f5a8d968-7a40-52c1-86c6-addfd75dddbf` · `Novacore` · `world-level` · `WLD-09` · `aaa-plan`
<!-- Nexus 35e4b606-35a2-5ef9-a37c-003fca202bcd | 2026-12-06T13:18:24.828Z | 2026-12-06T13:18:24.828Z -->

<a name="eng-a094bcf2"></a>

## ENG · P1 | WLD-09 · WLD-P09c · Authored Spawn-/Traversal-Profile und Clearance-Reports bereitstellen

**Offen** · Priorität `mid` · Stufe 33 · [02 · NovaCore Engine · Development-Liste](../reference/Entwicklung.md)

**Voraussetzungen**  [ENG · WLD-P09b · Typed World Gameplay Markers und Archetype Mapping an GPL anbinden](#eng-f5a8d968) · [ENG · Gemeinsame Ray-/Shape-/Overlap-Query-API mit Filter und Fehlerstatus schneiden](PHY.md#eng-d7a18692) · [ENG · Typisierte Traversal Candidates, Motion Curves und sichere Entry/Exit Contracts entwickeln](MOV.md#eng-4df24cd6) · [NEM · SRV-P06c · Autoritative Spawn- und Respawn-Validierung erweitern](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/SRV.md#nem-b346d109)

**Direkte Folgeaufgaben**  [NEM · WLD-P09d · Nemisis World-Package-Adapter und Gameplay-Fingerprint-Parität integrieren](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/WLD.md#nem-b645f5f8)

**Bestand / Quellcode:** Standalone genau ein Spawn, .match roster slots, MatchArena checks KCC. SRV Spawn-Auswahl und MOV traversal sind kanonisch.

**Technische Umsetzung:**

- [ ] SpawnDefinition mit stable id, team/group, placement/yaw, conditions und clearance profile serialisieren. <!-- 7436c037-2814-50ee-b1d6-24cdb13ab923 -->
- [ ] Traversal Anchors mit Geometry/Support/Surface references und erlaubter MOV policy verbinden. <!-- 9632da3e-b0ce-5220-b356-450f47f06d6e -->
- [ ] Mehrere Floor-Supports, seam, moving support, stance, blocked exit und ungültige Bounds per tatsächlichem PHY query validieren. <!-- 91b72bc8-7a05-580a-8acf-f3b2d4d35714 -->
- [ ] Validation report mit object id, reason, exact query state und revision speichern. <!-- 98b94fdd-2a98-5001-9439-4132b0185614 -->
- [ ] Lokales/Match-/Movement Lab fixture gegen dieselbe Geometry und Profilrevision prüfen. <!-- 7f99c20b-527b-55ef-aa2a-f20d977cd89a -->

**Abnahme:** WLD-T13/T14/T32/T33; keine unabhängige Editor-KCC-Simulation.

**Abhängigkeiten:** ENG · P1 | WLD-09 · WLD-P09b · Typed World Gameplay Markers und Archetype Mapping an GPL anbinden; ENG · P0 | PHY-03 · Gemeinsame Ray-/Shape-/Overlap-Query-API mit Filter und Fehlerstatus schneiden; ENG · P1 | MOV-06 · Typisierte Traversal Candidates, Motion Curves und sichere Entry/Exit Contracts entwickeln; NEM · P1 | SRV-04 · SRV-P06c · Autoritative Spawn- und Respawn-Validierung erweitern

**Quellen (gepinnt):** [`game/src/net/LoreMatchLayout.cpp`](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/net/LoreMatchLayout.cpp) · [`game/src/world/AuthoredWorld.cpp`](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/world/AuthoredWorld.cpp) · [`game/src/net/MatchRules.cpp`](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/net/MatchRules.cpp)

**Status:** geplant; keine Implementierung oder neue Abnahme. Audit 06.12.2026 · Engine `b1d639714f68d0d472e1cf8e9c56786522a390ef` · Game `2abcee7e51987c221c7bb60c9b6f2874d54ce116` · Game/UI-Consumer-Pin `4957f2de14a10a8a49c74bc18d77e3904e5375bf`. Vor Umsetzung erneut abgleichen.

`a094bcf2-340c-5c6c-b461-d53d0c751a1d` · `Novacore` · `world-level` · `WLD-09` · `aaa-plan`
<!-- Nexus e5c0ed25-c0ad-562b-ba94-f51dd55c5df7 | 2026-12-06T13:18:24.828Z | 2026-12-06T13:18:24.828Z -->

<a name="eng-af3ecbf5"></a>

## ENG · P0 | WLD-12 · WLD-P01b · World-Contract-, Cook-, Spatial- und Resource-Acceptance durchführen

**Offen** · Priorität `high` · Stufe 37 · [02 · NovaCore Engine · Development-Liste](../reference/Entwicklung.md)

**Voraussetzungen**  [ENG · WLD-P09a · Gameplay-/Visual-World-Package und getrennte Revisionsverträge spezifizieren](#eng-776a2f5e) · [ENG · WLD-P05a · World-Bounds-Index und statische/räumliche Membership-Verträge definieren](#eng-96b21e4d) · [ENG · WLD-P06d · Cell Residency und gemeinsame Asset-Leases über World-Lifecycle organisieren](#eng-05094b47) · [ENG · WLD-P07b · World Instance Batch Compatibility und RND-Consumer-Gates definieren](#eng-99116f30) · [ENG · WLD-P07c · World Geometry Variant Profile und LOD-/HLOD-Übergangsverträge liefern](#eng-65f06e3e) · [ENG · WLD-P08a · Terrain Tile Source, Material Layers und Seam-Verträge definieren](#eng-0794215b) · [ENG · WLD-P08b · Deterministische Foliage Species, Placement Masks und Cell Records definieren](#eng-aa55528e) · [ENG · WLD-P09b · Typed World Gameplay Markers und Archetype Mapping an GPL anbinden](#eng-f5a8d968) · [ENG · Content-Produktionsgates, Clean Checkout und Stress-Matrix abnehmen](AST.md#eng-6fbcbb19) · [ENG · Physics Production Acceptance und Server-/Movement-/SDK-Gates abnehmen](PHY.md#eng-4082939a) · [ENG · Renderer-Produktionsgates und Hardware-Matrix abnehmen](RND.md#eng-a0b24358)

**Direkte Folgeaufgaben**  [NEM · WLD-P10b · Nemisis World- und 6v6-Consumer-Acceptance abnehmen](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/WLD.md#nem-8903ddff)

**Bestand / Quellcode:** Headless CI 22/22 incl world document/surface/json und editor CPU/input/assets, installed SDK 1/1; keine neue Laufzeitmessung.

**Technische Umsetzung:**

- [ ] WLD-T01–36 mit verantwortlichen Fachtests und exact revision evidence matrix abgleichen. <!-- ec59b15a-3105-52f7-b60c-4abddbb2f193 -->
- [ ] Parser/cooker fuzz, fault injection, geometry/collision/oracle und byte/shape budgets prüfen. <!-- 31795a78-cba5-5073-9d40-ef6fbfcc30a8 -->
- [ ] ECS/Cell/Asset lifetime/eviction, load/unload stress und no partial publication testen. <!-- 802c6a7b-c013-5811-9f63-813eb7158ebe -->
- [ ] Gemeinsame RND/AST/PHY/SRV/Core acceptance, 100–100k synthetische objects und 16/32/64m cell sweep benchmarken. <!-- 6930fa03-8107-52ad-8a07-dbfe750f3ed7 -->
- [ ] SDK/headless build, profiler trace, separate hardware/visual acceptance und negative results dokumentieren. <!-- eb973882-3833-5477-a0e7-8c1b24e6ba42 -->

**Abnahme:** G1–G8; keine Produktionsfreigabe ohne alle erforderlichen fachlichen Gates.

**Abhängigkeiten:** ENG · P1 | WLD-04 · WLD-P09a · Gameplay-/Visual-World-Package und getrennte Revisionsverträge spezifizieren; ENG · P1 | WLD-05 · WLD-P05a · World-Bounds-Index und statische/räumliche Membership-Verträge definieren; ENG · P1 | WLD-06 · WLD-P06d · Cell Residency und gemeinsame Asset-Leases über World-Lifecycle organisieren; ENG · P1 | WLD-07 · WLD-P07b · World Instance Batch Compatibility und RND-Consumer-Gates definieren; ENG · P1 | WLD-07 · WLD-P07c · World Geometry Variant Profile und LOD-/HLOD-Übergangsverträge liefern; ENG · P1 | WLD-08 · WLD-P08a · Terrain Tile Source, Material Layers und Seam-Verträge definieren; ENG · P1 | WLD-08 · WLD-P08b · Deterministische Foliage Species, Placement Masks und Cell Records definieren; ENG · P1 | WLD-09 · WLD-P09b · Typed World Gameplay Markers und Archetype Mapping an GPL anbinden; ENG · P0 | AST-10 · Content-Produktionsgates, Clean Checkout und Stress-Matrix abnehmen; ENG · P0 | PHY-11 · Physics Production Acceptance und Server-/Movement-/SDK-Gates abnehmen; ENG · P1 | RND-08 · Renderer-Produktionsgates und Hardware-Matrix abnehmen

**Quellen (gepinnt):** [`cmake/Tests.cmake`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/cmake/Tests.cmake) · [`tools/world_editor/tests/EditorContracts.cpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/tests/EditorContracts.cpp) · [`tests/world/authored_world_tests.cpp`](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/tests/world/authored_world_tests.cpp)

**Status:** geplant; keine Implementierung oder neue Abnahme. Audit 06.12.2026 · Engine `b1d639714f68d0d472e1cf8e9c56786522a390ef` · Game `2abcee7e51987c221c7bb60c9b6f2874d54ce116` · Game/UI-Consumer-Pin `4957f2de14a10a8a49c74bc18d77e3904e5375bf`. Vor Umsetzung erneut abgleichen.

`af3ecbf5-446f-5192-8707-af5e9a12fdb0` · `Novacore` · `world-level` · `WLD-12` · `aaa-plan`
<!-- Nexus 7e6d7e7b-7fad-5ac6-877c-92debdb3d22c | 2026-12-06T13:18:24.828Z | 2026-12-06T13:18:24.828Z -->
