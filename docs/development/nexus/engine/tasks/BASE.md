# NovaCore Engine · Bestand und erste Abnahmen

[Gemeinsame Integration](../../README.md) · [NovaCore Engine](../README.md) · [Nemisis](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/README.md) · [NovaCore Studio](../../studio/README.md)

17 Aufgaben · [Reihenfolge](../../ORDER.md) · [Nemisis](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/BASE.md) · [NovaCore Studio](../../studio/tasks/BASE.md)

| Aufgabe | Nexus | Stufe | Direkte Voraussetzungen |
| --- | --- | ---: | ---: |
| [KCC unter Plattform und Rampen](#eng-a3150862) | Done · Erledigt | 1 | 0 |
| [LOD aus transformierten Bounds](#eng-c0557c3d) | Done · Erledigt | 1 | 0 |
| [PBR authored Basisfarbe](#eng-5c084fb9) | Done · Erledigt | 1 | 0 |
| [Weltbox-Culling](#eng-691c83fd) | Done · Erledigt | 1 | 0 |
| [glTF Accessors & Material-Transform-Index](#eng-7fa48a5c) | Done · Erledigt | 1 | 0 |
| [Motor-Tickbudget & Replay-Module](#eng-2b826b1c) | Done · Erledigt | 1 | 0 |
| [Engine Issue #6 in Contracts schneiden](#eng-02760448) | P0 · Offen | 1 | 0 |
| [Nysa Benchmark-Baseline erfassen](#eng-e0ef80a2) | P0 · Offen | 2 | 1 |
| [LOD und Culling visuell/performancebezogen abnehmen](#eng-be0c88b2) | P1 · Offen | 3 | 1 |
| [PBR-/Licht-/Schatten-Vergleich erstellen](#eng-b8045f6e) | P1 · Offen | 3 | 1 |
| [Scene-Node-/Matrix-Extraktion planen und testen](#eng-4947baab) | P1 · Offen | 2 | 1 |
| [B3 Presentation / Targets: Resize-Lifetime-Gate](#eng-b7f1b167) | P1 · Offen | 2 | 1 |
| [B4 GPU-Ressourcen & Residency messen](#eng-3b345e40) | P1 · Offen | 3 | 2 |
| [B5/B6 Pass- und Frame-Orchestrierung schneiden](#eng-0b67fe15) | P2 · Offen | 4 | 1 |
| [KCC/Jolt/Sandbox-Regression prüfen](#eng-bfb8e6c0) | P1 · Offen | 2 | 2 |
| [Owner-Idee LOD/Culling weiter schneiden](#eng-5dbac5ee) | Entscheidung · Offen | 4 | 1 |
| [Owner-Idee Render Pipeline weiter schneiden](#eng-783b4fca) | Entscheidung · Offen | 4 | 1 |

<a name="eng-a3150862"></a>

## ENG · Done | KCC unter Plattform und Rampen

**Erledigt** · Priorität `high` · Stufe 1 · [02 · NovaCore Engine · Devlog & Quellen](../reference/Verlauf.md)

**Voraussetzungen**  Keine eingetragen

[#99](https://github.com/YoungJibbit95/Novacore-Engine/pull/99) gemergt; historischer Contract-Nachweis im Bugregister.

`a3150862-6f5c-5ee0-ba81-97875ab695ae` · `Novacore` · `engine` · `physics`
<!-- Nexus 1a888d8b-b988-5ac2-8158-ba5b2e24bb72 | 2026-12-05T08:55:26.360Z | 2026-12-05T08:55:26.360Z -->

<a name="eng-c0557c3d"></a>

## ENG · Done | LOD aus transformierten Bounds

**Erledigt** · Priorität `mid` · Stufe 1 · [02 · NovaCore Engine · Devlog & Quellen](../reference/Verlauf.md)

**Voraussetzungen**  Keine eingetragen

[#104](https://github.com/YoungJibbit95/Novacore-Engine/pull/104) gemergt. Vorhandene Indexstufen nach Mesh-Grenzen, Instanzmaßstab und Entfernung; visuelle Akzeptanz separat.

`c0557c3d-cc77-5928-b65d-5b660c2dd2f3` · `Novacore` · `engine` · `renderer`
<!-- Nexus c4287bb0-3118-5132-b8a2-f98ee7130ae7 | 2026-12-05T08:55:26.360Z | 2026-12-05T08:55:26.360Z -->

<a name="eng-5c084fb9"></a>

## ENG · Done | PBR authored Basisfarbe

**Erledigt** · Priorität `mid` · Stufe 1 · [02 · NovaCore Engine · Devlog & Quellen](../reference/Verlauf.md)

**Voraussetzungen**  Keine eingetragen

[#105](https://github.com/YoungJibbit95/Novacore-Engine/pull/105) gemergt. Visuelle Vergleichsaufnahmen noch separat führen.

`5c084fb9-4ae6-553b-ba53-08439b090590` · `Novacore` · `engine` · `renderer`
<!-- Nexus 70c0862c-4652-5b4a-8610-3ea8e38012f1 | 2026-12-05T08:55:26.360Z | 2026-12-05T08:55:26.360Z -->

<a name="eng-691c83fd"></a>

## ENG · Done | Weltbox-Culling

**Erledigt** · Priorität `mid` · Stufe 1 · [02 · NovaCore Engine · Devlog & Quellen](../reference/Verlauf.md)

**Voraussetzungen**  Keine eingetragen

[#107](https://github.com/YoungJibbit95/Novacore-Engine/pull/107) gemergt. Sichtgrenzen und Schattenwerfer als eigene QA behandeln.

`691c83fd-a6b6-579b-bf03-daee4ff20ef7` · `Novacore` · `engine` · `renderer`
<!-- Nexus 559d6efe-baef-5a03-800b-fecb44923322 | 2026-12-05T08:55:26.360Z | 2026-12-05T08:55:26.360Z -->

<a name="eng-7fa48a5c"></a>

## ENG · Done | glTF Accessors & Material-Transform-Index

**Erledigt** · Priorität `mid` · Stufe 1 · [02 · NovaCore Engine · Devlog & Quellen](../reference/Verlauf.md)

**Voraussetzungen**  Keine eingetragen

**Direkte Folgeaufgaben**  [ENG · AST-P02a · Checked Accessors und bounded File Reads](AST.md#eng-e7594006)

[#118](https://github.com/YoungJibbit95/Novacore-Engine/pull/118), [#123](https://github.com/YoungJibbit95/Novacore-Engine/pull/123) gemergt. Recovery: 17/17 Dependency-light je Build, SDK und GLTF_TRACE-Parität für Accessor-Slice.

`7fa48a5c-187f-5a6f-89a4-52ca43bdef3e` · `Novacore` · `engine` · `assets`
<!-- Nexus dcfe4f43-dcf1-540e-bcac-cf1f69a9acb4 | 2026-12-05T08:55:26.360Z | 2026-12-05T08:55:26.360Z -->

<a name="eng-2b826b1c"></a>

## ENG · Done | Motor-Tickbudget & Replay-Module

**Erledigt** · Priorität `mid` · Stufe 1 · [02 · NovaCore Engine · Devlog & Quellen](../reference/Verlauf.md)

**Voraussetzungen**  Keine eingetragen

[#121](https://github.com/YoungJibbit95/Novacore-Engine/pull/121), [#124](https://github.com/YoungJibbit95/Novacore-Engine/pull/124) gemergt; generische Simulation und reproduzierbare Replays.

`2b826b1c-f294-5c3e-97ed-aa723218f3a3` · `Novacore` · `engine` · `physics`
<!-- Nexus 4d47c102-3ec2-545d-9b9c-398ef4316e55 | 2026-12-05T08:55:26.360Z | 2026-12-05T08:55:26.360Z -->

<a name="eng-02760448"></a>

## ENG · P0 | Engine Issue #6 in Contracts schneiden

**Offen** · Priorität `high` · Stufe 1 · [02 · NovaCore Engine · Roadmap & Architecture](../reference/Roadmap.md)

**Voraussetzungen**  Keine eingetragen

**Direkte Folgeaufgaben**  [ENG · B3 Presentation / Targets: Resize-Lifetime-Gate](#eng-b7f1b167) · [ENG · KCC/Jolt/Sandbox-Regression prüfen](#eng-bfb8e6c0)

[Issue #6](https://github.com/YoungJibbit95/Novacore-Engine/issues/6): Sandbox-Physik, KCC-Movement und Renderer-Produktivität. Abgleich gegen gemergte #99/#109/#121/#124, vorhandene Telemetrie; Restscope mit Tests und Owner trennen.

Physics Deep Dive 05.12.2026 · Ergänzung:
PHY-01–11 · Konkrete PHY-F01–F18 Prüfpunkte in Bugregister/Tasks triagieren; vorhandene Issue- und Merge-Evidenz bleibt erhalten.

**Weitere Teilschritte**

- [ ] Physics/Sandbox-Lücken bestimmen <!-- 5ca629b1-572a-5e84-9d75-7bbbb080c798 -->
- [ ] Renderer-Produktivitätslücken bestimmen <!-- f04e829e-2998-51a7-a052-1d3ca54f4212 -->
- [ ] Contracts und Repro-Presets festlegen <!-- 2dce8d53-d927-530f-9331-91096d491b37 -->

`02760448-308d-580e-93fb-e999aa5b8480` · `Novacore` · `engine` · `triage` · `P0`
<!-- Nexus a6db5929-7be7-54c6-b053-c8e97d3981d2 | 2026-12-05T08:55:26.360Z | 2026-12-05T17:35:04.126Z -->

<a name="eng-e0ef80a2"></a>

## ENG · P0 | Nysa Benchmark-Baseline erfassen

**Offen** · Priorität `high` · Stufe 2 · [02 · NovaCore Engine · QA, Benchmarks & Contracts](../reference/Abnahme.md)

**Voraussetzungen**  [HQ · Revisionsregister vor Consumer-Test aktualisieren](../../INTEGRATION.md#hq-3d61414d)

**Direkte Folgeaufgaben**  [ENG · LOD und Culling visuell/performancebezogen abnehmen](#eng-be0c88b2) · [ENG · PBR-/Licht-/Schatten-Vergleich erstellen](#eng-b8045f6e) · [ENG · B4 GPU-Ressourcen & Residency messen](#eng-3b345e40) · [ENG · Device-Feature- und Queue-Negotiation modernisieren](RND.md#eng-cdd8133d) · [ENG · Runtime-Chunks und komprimierte Texturen pilotieren](RND.md#eng-9c01f91b) · [ENG · Query- und Tick-Kosten im echten KCC/6v6 messen](PHY.md#eng-16e1c113) · [ENG · WLD-P01a · World-Verträge und Map-Inventar als reproduzierbare Baseline erfassen](WLD.md#eng-5f82c907) · [NEM · WLD-P06f · Nysa als komplexen World-Cell-/Terrain-/Render-Pilot migrieren](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/WLD.md#nem-10b73d3e) · [NEM · WLD-P10b · Nemisis World- und 6v6-Consumer-Acceptance abnehmen](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/WLD.md#nem-8903ddff)

Nysa Tag/Nacht, Portal und Analyse-Station, exakt gleiche Hardware/Kamera/Resolution/Pin. Draws, Indizes, CPU/GPU Median/P95, Allocations/Bytes und Screenshot/Trace sichern.

Renderer-Audit 05.12.2026 – Ergänzung:

- [ ] GPU/CPU Median, P95/P99, 1% lows, pass timestamps, queue depth, allocated/resident/peak bytes; exakt gleiche Nysa Tag/Nacht-Kamera und 1080p erfassen. <!-- f3f2cbd3-e838-57dc-820a-0e852e75965a -->
- [ ] Cold/Warm Cache und Streaming-Route separat erfassen; tatsächliche Treiber-/Hardware-/Build-/Preset-Daten sichern. <!-- 95ad7e67-ce15-5875-8f79-a6367615095d -->

Asset Deep Dive 05.12.2026 · Ergänzung:
AST-00 · Gemeinsame GPU/Frame-Baseline; AST ergänzt CPU-Import/Cook/Cache-Messungen. Dieselbe Kameraroute, keine neue GPU-Benchmark-Aufgabe.

World Deep Dive 06.12.2026 · Ergänzung (WLD, offen):
WLD map/cell/object count, visibility/LOD, extraction, cold/warm load, unique CPU/GPU bytes und frame stalls zur bestehenden identischen Nysa-Kameraroute erfassen; keine neue Benchmark-Baseline.

**Weitere Teilschritte**

- [ ] Nysa Tag-/Nacht-Kamerafahrt einfrieren <!-- b2f75521-519f-5eef-a39c-85b645508668 -->
- [ ] Gerät, Pin und Sample-Methode festhalten <!-- 4ef5baf7-3d2e-53e2-8dbe-f86d2ff96417 -->
- [ ] Counters und visuelle Belege erfassen <!-- 6b8fc37d-5f69-5e4a-ae34-dae9a36a3f44 -->
- [ ] Cold/Warm Asset-Baseline mit AST-00 und Nysa-Frame-Trace verknüpfen <!-- 72095efe-8b45-5d18-8a79-36c00e808a33 -->
- [ ] WLD map/cell/object count, visibility/LOD, extraction, cold/warm load, unique CPU/GPU bytes und frame stalls zur bestehenden identischen Nysa-Kameraroute erfassen; keine neue Benchmark-Baseline. <!-- df5556d7-5c37-50ec-8d96-d87db841e742 -->

`e0ef80a2-6a65-55a7-a2f4-5185c818e717` · `Novacore` · `engine` · `renderer` · `benchmark` · `P0`
<!-- Nexus 5fde41e6-dcf1-509d-87bf-5fa6c7778a5a | 2026-12-05T08:55:26.360Z | 2026-12-06T13:18:24.828Z -->

<a name="eng-be0c88b2"></a>

## ENG · P1 | LOD und Culling visuell/performancebezogen abnehmen

**Offen** · Priorität `high` · Stufe 3 · [02 · NovaCore Engine · QA, Benchmarks & Contracts](../reference/Abnahme.md)

**Voraussetzungen**  [ENG · Nysa Benchmark-Baseline erfassen](#eng-e0ef80a2)

**Direkte Folgeaufgaben**  [ENG · Owner-Idee LOD/Culling weiter schneiden](#eng-5dbac5ee) · [ENG · GPU Frustum Culling und Multi-Draw Indirect umsetzen](RND.md#eng-68c327bc)

Near/Far-Indices, transformierte/scaled Instances, LOD-Übergänge, sichtbare Weltboxen und relevante Schattenwerfer prüfen. Alte Pixelvergleichslücke schließen.

Renderer-Audit 05.12.2026 – Ergänzung:

- [ ] Projektion/FOV, 180°-Blickwechsel, Bounds/Skalierung, sichtbare Gegner und Offscreen Shadow Caster vergleichen. Bestehende LODs und Range-Culling als Referenz für RND-03. <!-- 7215e7b3-abbe-5d1d-b371-6687a6368344 -->

World Deep Dive 06.12.2026 · Ergänzung (WLD, offen):
16/22m near/far und 165/80px color, 240/115px shadow LOD Übergänge bei FOV/Resolution und Cell-Pressure visuell/performancebezogen prüfen; WLD-T28.

**Weitere Teilschritte**

- [ ] 16/22m near/far und 165/80px color, 240/115px shadow LOD Übergänge bei FOV/Resolution und Cell-Pressure visuell/performancebezogen prüfen; WLD-T28. <!-- ad102d74-5e7b-5d54-b9bb-9b220bb6aefe -->

`be0c88b2-8a55-588f-b2ea-0910c5f915a3` · `Novacore` · `engine` · `renderer` · `qa`
<!-- Nexus f1ec5b53-0d55-5958-b7d8-071fa59dc133 | 2026-12-05T08:55:26.360Z | 2026-12-06T13:18:24.828Z -->

<a name="eng-b8045f6e"></a>

## ENG · P1 | PBR-/Licht-/Schatten-Vergleich erstellen

**Offen** · Priorität `mid` · Stufe 3 · [02 · NovaCore Engine · QA, Benchmarks & Contracts](../reference/Abnahme.md)

**Voraussetzungen**  [ENG · Nysa Benchmark-Baseline erfassen](#eng-e0ef80a2)

**Direkte Folgeaufgaben**  [ENG · Owner-Idee Render Pipeline weiter schneiden](#eng-783b4fca) · [ENG · Lineares HDR und gemeinsame PBR-Materialverträge schaffen](RND.md#eng-751ff853)

Am Nysa-Portal und der Analyse-Station Basisfarbe, Shadow/Light und Material-Preview am selben Asset vergleichen. Isoliert einen tatsächlich belegten Mangel vorschlagen.

Renderer-Audit 05.12.2026 – Ergänzung:

- [ ] GGX/Smith/Schlick, Sky Specular IBL, Base Color, Normal-/MR-Maps, Shadow- und SDR-Bloom-Pfad als Baseline dokumentieren; tatsächlichen HDR/GI-/Reflection-Ausbau getrennt messen. <!-- fc0c812d-c043-5e76-9b02-87341397da1d -->

`b8045f6e-9e93-5962-bad5-dd38f4337c76` · `Novacore` · `engine` · `renderer` · `qa`
<!-- Nexus 7a60ffab-6f52-5755-b53f-f81353f05efb | 2026-12-05T08:55:26.360Z | 2026-12-05T10:26:56.556Z -->

<a name="eng-4947baab"></a>

## ENG · P1 | Scene-Node-/Matrix-Extraktion planen und testen

**Offen** · Priorität `mid` · Stufe 2 · [02 · NovaCore Engine · Roadmap & Architecture](../reference/Roadmap.md)

**Voraussetzungen**  [HQ · Revisionsregister vor Consumer-Test aktualisieren](../../INTEGRATION.md#hq-3d61414d)

**Direkte Folgeaufgaben**  [ENG · Runtime-Chunks und komprimierte Texturen pilotieren](RND.md#eng-9c01f91b) · [ENG · AST-P01 · Node-Normalen und Transformketten korrigieren](AST.md#eng-b5676c68)

Nächster dokumentierter Import-Boundary nach #118/#123. Repräsentative GLTF_TRACE-Parität, Transformketten, Diagnose und Datenlayout einfrieren; kleinster Slice mit stabiler API. SDK und Consumer erneut prüfen.

Asset Deep Dive 05.12.2026 · Ergänzung:
AST-01 · Vorhandenen Scene-Node-/Matrix-Slice mit AST-P01/P03 koordinieren; mechanische Extraktion separat vom Inverse-Transpose-Fix. Kein zweiter Extraktions-Task.

**Weitere Teilschritte**

- [ ] Baseline Fixtures und Diagnose einfrieren <!-- 288d9601-2718-5b47-a005-1ddf7c593a3b -->
- [ ] Scene-Node Boundary spezifizieren <!-- dc09053e-3fa0-5dbe-a755-696d3dd0921a -->
- [ ] Parity + SDK + Consumer verifizieren <!-- da75f2d3-6bf2-57ca-836d-5eb871660c6c -->
- [ ] Characterization für Node-Hierarchie, instanced/static/skinned und Marker vor Extraktion sichern <!-- f43cd577-c617-5267-8a97-d3c411c13d8e -->

`4947baab-fcee-51ce-822a-5e6afbdda6e3` · `Novacore` · `engine` · `assets` · `architecture`
<!-- Nexus 6d33d3da-bf00-5a5b-990f-36429f0a110d | 2026-12-05T08:55:26.360Z | 2026-12-05T11:33:03.994Z -->

<a name="eng-b7f1b167"></a>

## ENG · P1 | B3 Presentation / Targets: Resize-Lifetime-Gate

**Offen** · Priorität `mid` · Stufe 2 · [02 · NovaCore Engine · Roadmap & Architecture](../reference/Roadmap.md)

**Voraussetzungen**  [ENG · Engine Issue #6 in Contracts schneiden](#eng-02760448)

**Direkte Folgeaufgaben**  [ENG · B4 GPU-Ressourcen & Residency messen](#eng-3b345e40) · [ENG · Device-Feature- und Queue-Negotiation modernisieren](RND.md#eng-cdd8133d) · [ENG · Frame Pacing, Dynamic Resolution und Postprocessing härten](RND.md#eng-055604f3) · [STU · STU-P03f · DPI-, Font- und Coordinate-Contracts für Studio absichern](../../studio/tasks/STU.md#stu-826499dc) · [ENG · STU-P03g · UI Texture Handles und Draw-Packet-Budgets für echte Preview-Ressourcen erweitern](STU.md#eng-ed2e9def) · [ENG · STU-P04b · Backendneutrale Offscreen Preview Render Targets als RND-Consumer bereitstellen](STU.md#eng-04ea9a16)

Swapchain, Depth/Views/Framebuffers und Per-image-Semaphore-Lifetime; erst vorhandene Resize/Recreate-Stresspfade charakterisieren, dann begrenzten Slice mit stabilem Renderer API.

Renderer-Audit 05.12.2026 – Ergänzung:

- [ ] Per-image Present Semaphore, Frame-Fence, Depth/Offscreen Targets, Resize, Minimize und Device Loss prüfen; kein neuer globaler Wait im Gameplay. <!-- 35284e1e-39f9-574f-a405-fcaaa1d09369 -->

**STU-Integration · 07.12.2026:** Offscreen Preview Target als RND-Consumer mit Color/Depth/Resize/Frame-slot-Leases und UI Sampling prüfen; keine separaten Vulkan Devices.
Gemeinsame STU-Aufgabe: ENG · P1 · STU-04 · STU-P04b · Backendneutrale Offscreen Preview Render Targets als RND-Consumer bereitstellen (native ID `04ea9a16-6d8f-5a36-b99d-8d9293ea8778`). Bestehender Fach-Scope und Status bleiben erhalten.

**Weitere Teilschritte**

- [ ] Offscreen Preview Target als RND-Consumer mit Color/Depth/Resize/Frame-slot-Leases und UI Sampling prüfen; keine separaten Vulkan Devices. <!-- 778d1120-d40b-5620-a826-66e35c8b149f -->

`b7f1b167-8093-5c34-90d9-7937f462a203` · `Novacore` · `engine` · `renderer` · `gpu`
<!-- Nexus 9199092d-2184-566a-9311-e0121492d9ae | 2026-12-05T08:55:26.360Z | 2026-12-07T09:36:04.950Z -->

<a name="eng-3b345e40"></a>

## ENG · P1 | B4 GPU-Ressourcen & Residency messen

**Offen** · Priorität `mid` · Stufe 3 · [02 · NovaCore Engine · Roadmap & Architecture](../reference/Roadmap.md)

**Voraussetzungen**  [ENG · B3 Presentation / Targets: Resize-Lifetime-Gate](#eng-b7f1b167) · [ENG · Nysa Benchmark-Baseline erfassen](#eng-e0ef80a2)

**Direkte Folgeaufgaben**  [ENG · B5/B6 Pass- und Frame-Orchestrierung schneiden](#eng-0b67fe15) · [ENG · GPU-Allokation, Speicherbudget und Retirement vereinheitlichen](RND.md#eng-7a184f4b)

Staging, Sharing, Upload-Budget, Descriptor-/Lifetime und Deferred Destruction anhand vorhandener Telemetrie messen. #113 optionalen VMA-Pfad berücksichtigen; eine belegte Lücke isolieren.

Renderer-Audit 05.12.2026 – Ergänzung:

- [ ] 32 Mesh-Requests pro Frame, Transfer-Fence-Waits und QueueWaitIdle pro Texture als Quellcode-Befunde messen; VMA ist optionales Staging, nicht globale Residency. <!-- 70f7e7d1-afa8-5fc3-9197-c3c396a61804 -->
- [ ] Staging/CPU-Kopien/Allokationszählung und VRAM pro Ressourcentyp erfassen; B4 bleibt Messung, Implementierung liegt in RND-01/02. <!-- 9084bdea-ff81-5325-920a-818fb8572ad5 -->

`3b345e40-fb30-5c72-85a0-e815d7056c0e` · `Novacore` · `engine` · `renderer` · `gpu`
<!-- Nexus adfda590-122a-5b8e-a281-43ac8af9d584 | 2026-12-05T08:55:26.360Z | 2026-12-05T10:26:56.556Z -->

<a name="eng-0b67fe15"></a>

## ENG · P2 | B5/B6 Pass- und Frame-Orchestrierung schneiden

**Offen** · Priorität `low` · Stufe 4 · [02 · NovaCore Engine · Roadmap & Architecture](../reference/Roadmap.md)

**Voraussetzungen**  [ENG · B4 GPU-Ressourcen & Residency messen](#eng-3b345e40)

**Direkte Folgeaufgaben**  [ENG · Persistente Render Scene und GPU Instance Storage einführen](RND.md#eng-c4827120) · [ENG · Lineares HDR und gemeinsame PBR-Materialverträge schaffen](RND.md#eng-751ff853)

Nach B3/B4 einzelne Pässe mit expliziten Daten/Transitions und stabilem API-Vertrag planen. Keine Wholesale-Rendergraph-Umstellung.

Renderer-Audit 05.12.2026 – Ergänzung:

- [ ] VulkanBackend.cpp (ca. 1292 physische Zeilen im Audit) nach FrameScheduler, Material Prep, Capture, Command Recording und Present-Verantwortung schneiden. Kleiner Pass Scheduler mit expliziten Reads/Writes und Barriers; Render Graph erst bei konkretem Multi-Pass-Bedarf. <!-- 08d1a7c1-fef7-5fbb-bb24-6e9030d20320 -->

**CORE Consumer-Ergänzung · 06.12.2026:** Core Runtime Phasen und immutable Render Extraction an bestehenden Pass-/Frame-Slice anbinden; GPU Barriers/Submission bleiben RND, keine zweite Rendergraph-Runtime.

**Weitere Teilschritte**

- [ ] Core Runtime Phasen und immutable Render Extraction an bestehenden Pass-/Frame-Slice anbinden; GPU Barriers/Submission bleiben RND, keine zweite Rendergraph-Runtime. <!-- d6861709-9c4d-590b-a101-b9df6ef0ae57 -->

`0b67fe15-be5c-5d40-a6c0-d6b3f26a3e43` · `Novacore` · `engine` · `renderer` · `architecture`
<!-- Nexus a5b468e4-b121-59e1-b222-fa0741b9fc4a | 2026-12-05T08:55:26.360Z | 2026-12-06T11:26:50.395Z -->

<a name="eng-bfb8e6c0"></a>

## ENG · P1 | KCC/Jolt/Sandbox-Regression prüfen

**Offen** · Priorität `high` · Stufe 2 · [02 · NovaCore Engine · QA, Benchmarks & Contracts](../reference/Abnahme.md)

**Voraussetzungen**  [ENG · Engine Issue #6 in Contracts schneiden](#eng-02760448) · [HQ · Revisionsregister vor Consumer-Test aktualisieren](../../INTEGRATION.md#hq-3d61414d)

**Direkte Folgeaufgaben**  [ENG · Query- und Tick-Kosten im echten KCC/6v6 messen](PHY.md#eng-16e1c113) · [ENG · PHY-P01a · Contact Keys, Manifold-Dedup und Sortierung härten](PHY.md#eng-830fc422) · [ENG · PHY-P01b · Collision-Toleranzen, TOI und begrenzte Recovery validieren](PHY.md#eng-fac0bbd3) · [NEM · PHY-P02a · dt und Support-Informationen durch Facility/Greybox reichen](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/PHY.md#nem-5cb2cd1d) · [ENG · PHY-P06 · RigidBodyWorld in private Jolt-Module aufteilen](PHY.md#eng-55df9e9e) · [NEM · MOV-P01 · Movement-/Input-/Camera-Baseline mit echten Tick-Traces erfassen](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/MOV.md#nem-82340e6a)

Fixed-Tick-Replays, Support-Kontakte, Sweeps, Tickbudget, Jolt-Lifecycle und Consumer am exakten Pin; generic policy sauber von Nemisis-Movement abgrenzen.

Physics Deep Dive 05.12.2026 · Ergänzung:
PHY-00 · Bestehendes Gate wiederverwenden: KCC/rigid_body/authored_collision/CharacterVirtual Tests in dependency-light und optional Jolt Builds am exakten Pin ausführen. Curb-Mismatch 0,32 m (Referenz-Endpositionen 4,000 vs 3,865 m) nicht mit Parität verwechseln. Historische hashes nur Vergleichsdaten. Neue Profiling-Aufgabe misst Kosten getrennt.

MOV-Integration (05.12.2026): MOV-00/02: bestehende KCC/Jolt/Sandbox-Gate bleibt führend für geometrische Replays; generische Motor-Extraktion und 60-Hz-Default getrennt prüfen.

**Weitere Teilschritte**

- [ ] KCC, RigidBody, AuthoredCollision und CharacterVirtual Contract-Suite (Jolt an/aus) am exakten Pin <!-- 659d8310-3e1c-57ca-b641-80dc66b9e11d -->
- [ ] Bekannte Curb-Abweichung und historische Replays mit Logs charakterisieren <!-- 742f6981-55db-5651-ae5a-7d7b0a28a48b -->
- [ ] Gemeinsame Desired Motion / Resolved Collision API in Engine und Nemisis mit bisherigen Replay-Fixtures prüfen <!-- 1a5b17d7-8a21-532d-826d-939d7dfdffbf -->

`bfb8e6c0-492b-5a49-8672-7b7dd27e18a1` · `Novacore` · `engine` · `physics` · `qa`
<!-- Nexus 8f56ce02-e04a-56a0-8d20-cabf0240aafb | 2026-12-05T08:55:26.360Z | 2026-12-05T18:16:44.732Z -->

<a name="eng-5dbac5ee"></a>

## ENG · Entscheidung | Owner-Idee LOD/Culling weiter schneiden

**Offen** · Priorität `low` · Stufe 4 · [02 · NovaCore Engine · Owner-Ideen & Research](../reference/Ideen.md)

**Voraussetzungen**  [ENG · LOD und Culling visuell/performancebezogen abnehmen](#eng-be0c88b2)

**Direkte Folgeaufgaben**  [ENG · Hi-Z Occlusion und fehlerbasierte LODs erweitern](RND.md#eng-60779bce)

IDEA-0EB1DFF3F650: vorhandene #104/#107 und Vergleichsbelege auswerten. Nur verbleibende belegte Lücke zur Freigabe vorschlagen, keine erneute Umsetzung bereits gemergter Features.

`5dbac5ee-82a9-5769-b79f-f7a49c859f9e` · `Novacore` · `engine` · `ideas` · `owner`
<!-- Nexus e08df818-55c2-5279-a818-ef99d60be222 | 2026-12-05T08:55:26.360Z | 2026-12-05T08:55:26.360Z -->

<a name="eng-783b4fca"></a>

## ENG · Entscheidung | Owner-Idee Render Pipeline weiter schneiden

**Offen** · Priorität `low` · Stufe 4 · [02 · NovaCore Engine · Owner-Ideen & Research](../reference/Ideen.md)

**Voraussetzungen**  [ENG · PBR-/Licht-/Schatten-Vergleich erstellen](#eng-b8045f6e)

**Direkte Folgeaufgaben**  [ENG · Lineares HDR und gemeinsame PBR-Materialverträge schaffen](RND.md#eng-751ff853)

IDEA-57869FC6F967: Messungen und sichtbare Mängel auswerten; kleinstes Renderpaket zur Owner-Freigabe. Helion-Ziel 165 FPS/1080p nicht als garantiert darstellen.

`783b4fca-0e38-51f1-a1bc-f9e037c275cd` · `Novacore` · `engine` · `ideas` · `owner`
<!-- Nexus 67cb855f-0338-5026-b2bf-222fe4c89dd6 | 2026-12-05T08:55:26.360Z | 2026-12-05T08:55:26.360Z -->
