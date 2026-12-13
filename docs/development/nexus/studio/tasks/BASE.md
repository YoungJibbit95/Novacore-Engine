# NovaCore Studio · Bestand und erste Abnahmen

[Gemeinsame Integration](../../README.md) · [NovaCore Engine](../../engine/README.md) · [Nemisis](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/README.md) · [NovaCore Studio](../README.md)

17 Aufgaben · [Reihenfolge](../../ORDER.md) · [NovaCore Engine](../../engine/tasks/BASE.md) · [Nemisis](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/BASE.md)

| Aufgabe | Nexus | Stufe | Direkte Voraussetzungen |
| --- | --- | ---: | ---: |
| [Native fünf-Workspace-Shell](#stu-c6f9a20e) | Done · Erledigt | 1 | 0 |
| [A1 Helper-Visibility & Joint-Pose](#stu-4fc0faa0) | Done · Erledigt | 1 | 0 |
| [Surface-Texturen und Preview-Shading](#stu-b5a7e6cd) | Done · Erledigt | 1 | 0 |
| [Folder/Thumbnails & Nysa-3](#stu-532248e4) | Done · Erledigt | 1 | 0 |
| [Große Skybox & Highlight-Regler](#stu-dd3ad1ae) | Done · Erledigt | 1 | 0 |
| [Grip-Editing & Mesh-Kollision im Engine-main](#stu-48e39820) | Done · Erledigt | 1 | 0 |
| [Native Owner-/HiDPI-Abnahme durchführen](#stu-01348655) | P0 · Offen | 2 | 1 |
| [World: geordnete Multi-Selection mit Gruppen-Undo](#stu-abaf3bf8) | P1 · Offen | 1 | 0 |
| [Content Browser: Portal Drag/Cancel/Undo abnehmen](#stu-61ae9cc1) | P1 · Offen | 2 | 1 |
| [#128 Grip-Offsets am Kandidaten prüfen](#stu-d356f998) | P0 · Offen | 2 | 1 |
| [#128 Mesh-Box-Kollision am Kandidaten prüfen](#stu-a7d8fd76) | P0 · Offen | 2 | 1 |
| [PNG/JPEG, Tiling, Shading und Skybox regressionsprüfen](#stu-689f6bb0) | P1 · Offen | 2 | 1 |
| [Trennwand-Modellierung als Slice](#stu-a8d765bf) | Entscheidung · Offen | 2 | 1 |
| [Starter-Katalog & Rechte-Inventar](#stu-93cf8dda) | Entscheidung · Offen | 3 | 1 |
| [Owner-Asset-Browser-Lücken priorisieren](#stu-a5299a80) | Entscheidung · Offen | 3 | 1 |
| [Fünf weitere Referenz-Views spezifizieren](#stu-98b9333c) | P2 · Offen | 3 | 1 |
| [Launcher, Focus und Workspace-Wechsel regressionsprüfen](#stu-fbce8b99) | P1 · Offen | 6 | 2 |

<a name="stu-c6f9a20e"></a>

## STU · Done | Native fünf-Workspace-Shell

**Erledigt** · Priorität `high` · Stufe 1 · [03 · NovaCore Studio · Devlog & Quellen](../reference/Verlauf.md)

**Voraussetzungen**  Keine eingetragen

[#108](https://github.com/YoungJibbit95/Novacore-Engine/pull/108), [#106](https://github.com/YoungJibbit95/Nemisis/pull/106) gemergt. Interaktionsnachweise im Devlog; keine vollständige Owner-/HiDPI-Freigabe.

`c6f9a20e-fea0-52dc-8590-7f43d52b9854` · `Novacore Studio` · `studio` · `native` · `ux`
<!-- Nexus 1fd5c50e-f5a2-54c7-8765-0589a3efb043 | 2026-12-05T08:55:26.360Z | 2026-12-05T08:55:26.360Z -->

<a name="stu-4fc0faa0"></a>

## STU · Done | A1 Helper-Visibility & Joint-Pose

**Erledigt** · Priorität `mid` · Stufe 1 · [03 · NovaCore Studio · Devlog & Quellen](../reference/Verlauf.md)

**Voraussetzungen**  Keine eingetragen

[#103](https://github.com/YoungJibbit95/Novacore-Engine/pull/103), [#100](https://github.com/YoungJibbit95/Nemisis/pull/100), [#117](https://github.com/YoungJibbit95/Novacore-Engine/pull/117) gemergt; realer GLB, Sichtbarkeit, Joint-Edit und Cancel/Reset. Native Restabnahme separat.

`4fc0faa0-574f-5fe6-a17d-cc169cfb1be5` · `Novacore Studio` · `studio` · `animation`
<!-- Nexus 88bbcd0f-d723-5e8b-a58c-2f7acb9873de | 2026-12-05T08:55:26.360Z | 2026-12-05T08:55:26.360Z -->

<a name="stu-b5a7e6cd"></a>

## STU · Done | Surface-Texturen und Preview-Shading

**Erledigt** · Priorität `mid` · Stufe 1 · [03 · NovaCore Studio · Devlog & Quellen](../reference/Verlauf.md)

**Voraussetzungen**  Keine eingetragen

[#125](https://github.com/YoungJibbit95/Novacore-Engine/pull/125) und [#134](https://github.com/YoungJibbit95/Nemisis/pull/134) gemergt; PNG, Tiling und projektsicherer Play Map Start.

`b5a7e6cd-6c12-55bd-a2ed-bafcef68fba4` · `Novacore Studio` · `studio` · `materials`
<!-- Nexus 65200261-c30a-5e41-baac-b8843cb00642 | 2026-12-05T08:55:26.360Z | 2026-12-05T08:55:26.360Z -->

<a name="stu-532248e4"></a>

## STU · Done | Folder/Thumbnails & Nysa-3

**Erledigt** · Priorität `mid` · Stufe 1 · [03 · NovaCore Studio · Devlog & Quellen](../reference/Verlauf.md)

**Voraussetzungen**  Keine eingetragen

[#126](https://github.com/YoungJibbit95/Novacore-Engine/pull/126) und [#135](https://github.com/YoungJibbit95/Nemisis/pull/135) gemergt; PNG/JPEG, echte Previews, Katalog und Roundtrip.

`532248e4-0522-50d1-994b-0493b422c21d` · `Novacore Studio` · `studio` · `content-browser`
<!-- Nexus ad7279fa-9438-5edb-95ea-3c5ecd77de13 | 2026-12-05T08:55:26.360Z | 2026-12-05T08:55:26.360Z -->

<a name="stu-dd3ad1ae"></a>

## STU · Done | Große Skybox & Highlight-Regler

**Erledigt** · Priorität `mid` · Stufe 1 · [03 · NovaCore Studio · Devlog & Quellen](../reference/Verlauf.md)

**Voraussetzungen**  Keine eingetragen

[#127](https://github.com/YoungJibbit95/Novacore-Engine/pull/127) und [#136](https://github.com/YoungJibbit95/Nemisis/pull/136) gemergt; 250× Boreas-Test dokumentiert. Beide Pins auf 4957f2de.

`dd3ad1ae-7bd6-524e-9708-4feb44483168` · `Novacore Studio` · `studio` · `materials`
<!-- Nexus 6704edf3-1a1b-55b0-985a-8fe3e385bcf5 | 2026-12-05T08:55:26.360Z | 2026-12-05T08:55:26.360Z -->

<a name="stu-48e39820"></a>

## STU · Done | Grip-Editing & Mesh-Kollision im Engine-main

**Erledigt** · Priorität `high` · Stufe 1 · [03 · NovaCore Studio · Devlog & Quellen](../reference/Verlauf.md)

**Voraussetzungen**  Keine eingetragen

[#128](https://github.com/YoungJibbit95/Novacore-Engine/pull/128) gemergt. Animierte Weapon-Mounts, lokale Grip-Offsets und per-instance Box-Kollision. Nicht als Consumer-integriert markieren.

`48e39820-3dab-5bfa-b136-42981b2c5fe9` · `Novacore Studio` · `studio` · `rigging` · `collision`
<!-- Nexus c55e06e5-dabf-58e8-8bc3-5ee02d495941 | 2026-12-05T08:55:26.360Z | 2026-12-05T08:55:26.360Z -->

<a name="stu-01348655"></a>

## STU · P0 | Native Owner-/HiDPI-Abnahme durchführen

**Offen** · Priorität `high` · Stufe 2 · [03 · NovaCore Studio · Native QA & Design-Abnahme](../reference/Abnahme.md)

**Voraussetzungen**  [HQ · Revisionsregister vor Consumer-Test aktualisieren](../../INTEGRATION.md#hq-3d61414d)

**Direkte Folgeaufgaben**  [STU · Fünf weitere Referenz-Views spezifizieren](#stu-98b9333c) · [STU · ANM-P10h · Studio-to-Game Rig-/Animation-Authoring-Acceptance durchführen](ANM.md#stu-e47c85dd) · [STU · GPL-P10f · Studio-to-Game-to-Server Gameplay Roundtrip abnehmen](GPL.md#stu-500f11ea) · [STU · CORE-P10h · Core-/ECS-Inspector und Studio-to-Game-to-Headless-Roundtrip abnehmen](CORE.md#stu-e6c1caa3) · [STU · WLD-P10c · World Studio-to-Game-to-Server Roundtrip und Owner-Abnahme durchführen](WLD.md#stu-f389b34c) · [STU · AUD-P10g · Audio Studio-to-Game-Roundtrip und native Owner-Abnahme durchführen](AUD.md#stu-9c036666) · [STU · STU-P10e · Gemeinsame Studio Production Acceptance über tatsächliche Workflows durchführen](STU.md#stu-6b57d20b)

Fünf native Views auf 1280×800 und 1920×1080 plus physischer HiDPI prüfen. Inspector, Skeleton, Timeline, Fokus, Save/Undo und echte Daten. Owner-Freigabe separat protokollieren.

**ANM Consumer-Ergänzung · 06.12.2026:** ANM: native Character/Animation Workspace, Rig Mapping, Timeline/Grip save-reopen, viewport HiDPI und matching Game-Pose getrennt visuell abnehmen.

World Deep Dive 06.12.2026 · Ergänzung (WLD, offen):
World Outliner, actual collision overlay, Terrain/Cell/Prefab inspector und Preview Snapshot in nativer Owner-/HiDPI-Abnahme prüfen; CI-Failure before construction getrennt.

**AUD-Integration (06.12.2026; offen):** Audio Preview/Device-Lifetime und native Audio-Controls in Owner-/HiDPI-Abnahme einbeziehen.
Kanonische Audio-Consumer: STU · P0 | AUD-12 · AUD-P10g · Audio Studio-to-Game-Roundtrip und native Owner-Abnahme durchführen (Task 9c036666-faaa-5f28-a306-4bba3883f090). Bestehende fachliche Ownership und Status unverändert; dies ist keine zusätzliche harte Voraussetzung für frühere Teilabnahmen.

**STU-Integration · 07.12.2026:** Physisches Owner-/HiDPI-Gate 960×540 bis 4K, 100/125/150/200%, Fokus, Drag, Dock, Font und tatsächliches Picking; historische native Software-Vulkan-Evidenz getrennt.
Gemeinsame STU-Aufgabe: STU · P1 · STU-03 · STU-P03f · DPI-, Font- und Coordinate-Contracts für Studio absichern (native ID `826499dc-4a3e-52ce-b247-4baea9ca6154`). Bestehender Fach-Scope und Status bleiben erhalten.

**Weitere Teilschritte**

- [ ] DPI/Skalierung/GPU protokollieren <!-- 1f5fabb5-46c7-5109-8c5d-224b1ff5dc4d -->
- [ ] Alle 5 Workspaces an echten Daten öffnen <!-- 2e4ad6e4-c997-5b6e-844b-606eaf693c20 -->
- [ ] Bedienung / Inspector / Timeline prüfen <!-- be2ce89c-36b0-5b05-b5b3-9b489e1da272 -->
- [ ] Bugs dokumentieren und Owner-Freigabe erfassen <!-- 6503c948-2fa6-5b72-ae25-e3ee99ea9cc4 -->
- [ ] ANM: native Character/Animation Workspace, Rig Mapping, Timeline/Grip save-reopen, viewport HiDPI und matching Game-Pose getrennt visuell abnehmen. <!-- 5acd2adf-70ff-510d-ae21-562bad6d4df2 -->
- [ ] World Outliner, actual collision overlay, Terrain/Cell/Prefab inspector und Preview Snapshot in nativer Owner-/HiDPI-Abnahme prüfen; CI-Failure before construction getrennt. <!-- b95835dd-13c6-522e-8be5-d97f81256e59 -->
- [ ] AUD-Integration: Audio Preview/Device-Lifetime und native Audio-Controls in Owner-/HiDPI-Abnahme einbeziehen. <!-- a49e6715-cb16-55ea-90e8-fa8f5b63adf6 -->
- [ ] Physisches Owner-/HiDPI-Gate 960×540 bis 4K, 100/125/150/200%, Fokus, Drag, Dock, Font und tatsächliches Picking; historische native Software-Vulkan-Evidenz getrennt. <!-- 63592a0d-d111-5b12-a34e-367279eb4f2c -->

`01348655-231d-5ac7-b7fc-cf7264ac9c9a` · `Novacore Studio` · `studio` · `ux` · `qa` · `P0`
<!-- Nexus d3288971-6f8d-5b6c-bfaf-1988a912afa6 | 2026-12-05T08:55:26.360Z | 2026-12-07T09:36:04.950Z -->

<a name="stu-abaf3bf8"></a>

## STU · P1 | World: geordnete Multi-Selection mit Gruppen-Undo

**Offen** · Priorität `high` · Stufe 1 · [03 · NovaCore Studio · Roadmap & 10 Workspaces](../reference/Roadmap.md)

**Voraussetzungen**  Keine eingetragen

**Direkte Folgeaufgaben**  [STU · Trennwand-Modellierung als Slice](#stu-a8d765bf) · [STU · WLD-P04h · World Outliner, Layers und Prefab-Overrides im bestehenden World Workspace integrieren](WLD.md#stu-b48bda7c) · [STU · WLD-P03d · Byte-bounded Editor History, sichere Source Revision und Recovery ergänzen](WLD.md#stu-1b36d65b) · [STU · STU-P02f · Typisierte Editor Commands und generische Transaktionen entwickeln](STU.md#stu-cbb189ab)

Aktiver Roadmap-Schritt: deterministische Auswahlreihenfolge und ein gemeinsamer Undo-/Redo-Transaction. Abbruch unverändert, stabile IDs, Save/Reopen und Consumer belegen. Bestehende History/Transform-Contracts erhalten.

World Deep Dive 06.12.2026 · Ergänzung (WLD, offen):
Stable authored IDs, layer visibility vs runtime, reparent/override und byte-bounded group undo nach großen edits/reopen prüfen; WLD-T05/T31.

**STU-Integration · 07.12.2026:** Geordnete Multi-Selection über gemeinsame EditorTransaction; Mixed Values und compatible property schema, atomarer Undo/Cancel bei ungültiger Teiloperation.
Gemeinsame STU-Aufgabe: STU · P1 · STU-02 · STU-P02f · Typisierte Editor Commands und generische Transaktionen entwickeln (native ID `cbb189ab-e6c3-5d59-ad9a-ff70fe86265d`). Bestehender Fach-Scope und Status bleiben erhalten.

**Weitere Teilschritte**

- [ ] Auswahlmodell und aktive Selektion definieren <!-- a54c8bce-d2db-5c69-98c1-01308173a18a -->
- [ ] Gruppentransaktion / Cancel testen <!-- 52e80220-2f57-5b63-9793-355475b53910 -->
- [ ] Save/Reopen und Gameplay-Roundtrip <!-- 7d122bdd-42cf-52ca-b098-4f7f9a138e31 -->
- [ ] Stable authored IDs, layer visibility vs runtime, reparent/override und byte-bounded group undo nach großen edits/reopen prüfen; WLD-T05/T31. <!-- e03f96f7-8247-5d0d-9d5b-7f46e867e687 -->
- [ ] Geordnete Multi-Selection über gemeinsame EditorTransaction; Mixed Values und compatible property schema, atomarer Undo/Cancel bei ungültiger Teiloperation. <!-- 506450b2-2d11-508e-91c2-97cb28ea6ee2 -->

`abaf3bf8-e544-5a18-b3e6-55b7dcf1bb24` · `Novacore Studio` · `studio` · `world` · `authoring`
<!-- Nexus 855d771b-1785-519d-b0ca-73d54ed73b93 | 2026-12-05T08:55:26.360Z | 2026-12-07T09:36:04.950Z -->

<a name="stu-61ae9cc1"></a>

## STU · P1 | Content Browser: Portal Drag/Cancel/Undo abnehmen

**Offen** · Priorität `high` · Stufe 2 · [03 · NovaCore Studio · Native QA & Design-Abnahme](../reference/Abnahme.md)

**Voraussetzungen**  [HQ · Revisionsregister vor Consumer-Test aktualisieren](../../INTEGRATION.md#hq-3d61414d)

**Direkte Folgeaufgaben**  [STU · Starter-Katalog & Rechte-Inventar](#stu-93cf8dda) · [STU · Owner-Asset-Browser-Lücken priorisieren](#stu-a5299a80) · [STU · Content Import Wizard und transaktionalen Reimport integrieren](AST.md#stu-c12af618) · [STU · Asset Inspector, Dependency Viewer und Thumbnail-Cache ausbauen](AST.md#stu-7e7de28b)

IDEA-5F7670A47255: vorhandene Suche, Folder, Thumbnails, Placement mit echtem Nemisis-Katalog prüfen. Portal finden, ziehen, platzieren, Undo/Redo; Cancel verändert Karte nicht.

Asset Deep Dive 05.12.2026 · Ergänzung:
AST-09 · Vorhandenes Portal Drag/Cancel/Undo Gate bleibt bestehen. Import Wizard und Inspector ergänzen es; kein zweiter Browser.

**STU-Integration · 07.12.2026:** Portal Drag mit delayed Asset Result, A→B→A, Cancel/Undo und gültiger AssetRevision prüfen; keine veraltete Preview Publication.
Gemeinsame STU-Aufgabe: STU · P1 · STU-04 · STU-P04c · Cancellable Preview Request Service über AST und CORE aufbauen (native ID `30e0c0f1-0381-50f6-bfef-92f52a981f71`). Bestehender Fach-Scope und Status bleiben erhalten.

**Weitere Teilschritte**

- [ ] Portal Drag mit delayed Asset Result, A→B→A, Cancel/Undo und gültiger AssetRevision prüfen; keine veraltete Preview Publication. <!-- dee66e52-92b8-5ea4-ac65-f50fadd5ace9 -->

`61ae9cc1-29c8-5959-9752-5a5b3f31a3c4` · `Novacore Studio` · `studio` · `content-browser` · `owner`
<!-- Nexus bb523f6a-0711-547e-8a2d-679154b42200 | 2026-12-05T08:55:26.360Z | 2026-12-07T09:36:04.950Z -->

<a name="stu-d356f998"></a>

## STU · P0 | #128 Grip-Offsets am Kandidaten prüfen

**Offen** · Priorität `high` · Stufe 2 · [03 · NovaCore Studio · Native QA & Design-Abnahme](../reference/Abnahme.md)

**Voraussetzungen**  [HQ · Revisionsregister vor Consumer-Test aktualisieren](../../INTEGRATION.md#hq-3d61414d)

**Direkte Folgeaufgaben**  [HQ · #128-Kandidat gegen Game und Studio validieren](../../INTEGRATION.md#hq-d697e9b8) · [NEM · ANM-P07b · Nemisis Equipment-Presentation auf gemeinsame Grip-/Socket-Verträge umstellen](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/ANM.md#nem-001124b9) · [STU · ANM-P10a · Character Rig Designer mit semantischen Joints und Constraints erweitern](ANM.md#stu-b0b70845) · [STU · ANM-P10h · Studio-to-Game Rig-/Animation-Authoring-Acceptance durchführen](ANM.md#stu-e47c85dd) · [STU · STU-P06b · First-/Third-Person Preview-Perspektiven auf gemeinsamen Rig- und Camera-Vertrag anbinden](STU.md#stu-46c2d39c)

[#128](https://github.com/YoungJibbit95/Novacore-Engine/pull/128): animierter A1 Weapon-Mount, lokale Offsets speichern/reopen, Socket-/Profilvertrag und tatsächliche Spielpose. Nur Kandidaten-Test, noch keine Produktionspin-Änderung.

**ANM Consumer-Ergänzung · 06.12.2026:** ANM: bestehenden Grip-v1-#128-Kandidaten als Regression erhalten; neue Rig/Attachment schema roundtrip und echten Game-Consumer nachweisen, nicht als bereits integriert markieren.

**STU-Integration · 07.12.2026:** Grip Dirty State bei sauberer Map, Close/Open, Catalog Revision und Save Failure prüfen; keine unbemerkte Verwerfung. Tatsächlicher ANM Game-Consumer separat.
Gemeinsame STU-Aufgabe: STU · P0 · STU-01 · STU-P02a · Projektweiten Dirty State für Map, Grip und weitere Dokumente absichern (native ID `5174cdbe-ba7d-52b9-9b27-94f76d2b7eca`). Bestehender Fach-Scope und Status bleiben erhalten.

**Weitere Teilschritte**

- [ ] A1-Rig und Weapon asset laden <!-- 411b401e-f7d6-5111-a868-2453991ed8cb -->
- [ ] Grip-Offset an animierter Hand verändern <!-- fb36bb94-e559-51d7-92f2-60f78c2b2e0e -->
- [ ] Profil speichern/reopen und Consumer prüfen <!-- ca5aec87-ee95-528a-a0a8-2b531d0375ec -->
- [ ] ANM: bestehenden Grip-v1-#128-Kandidaten als Regression erhalten; neue Rig/Attachment schema roundtrip und echten Game-Consumer nachweisen, nicht als bereits integriert markieren. <!-- ce9a35c1-a1db-54f9-b62f-43e1947b38b7 -->
- [ ] Grip Dirty State bei sauberer Map, Close/Open, Catalog Revision und Save Failure prüfen; keine unbemerkte Verwerfung. Tatsächlicher ANM Game-Consumer separat. <!-- 6efe93e6-a6b5-5583-9257-ee20ca171a2f -->

`d356f998-bab7-5a46-b6e3-11718f8be835` · `Novacore Studio` · `studio` · `rigging` · `integration` · `P0`
<!-- Nexus 0baa2e90-8b64-55fe-98c8-25a6cabe775a | 2026-12-05T08:55:26.360Z | 2026-12-07T09:36:04.950Z -->

<a name="stu-a7d8fd76"></a>

## STU · P0 | #128 Mesh-Box-Kollision am Kandidaten prüfen

**Offen** · Priorität `high` · Stufe 2 · [03 · NovaCore Studio · Native QA & Design-Abnahme](../reference/Abnahme.md)

**Voraussetzungen**  [HQ · Revisionsregister vor Consumer-Test aktualisieren](../../INTEGRATION.md#hq-3d61414d)

**Direkte Folgeaufgaben**  [HQ · #128-Kandidat gegen Game und Studio validieren](../../INTEGRATION.md#hq-d697e9b8) · [STU · PHY-P10b · Physics Inspector, Collision Authoring und Debug Draw in vorhandene Views integrieren](PHY.md#stu-f1c84b48) · [NEM · WLD-P02c · World-Schema-4-Consumer-Gate am tatsächlichen Game-/Studio-Pin durchführen](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/WLD.md#nem-743e66c1) · [STU · WLD-P10a · Abgestufte World Validation und Preview Snapshot Playtest bereitstellen](WLD.md#stu-1bc03887)

Per-instance Box-Kollision editieren, persistieren, alte World-Dokumente unverändert kompatibel öffnen. Nysa-KCC Sweep, Wand/Öffnung, Maße und Runtime-Kollision gegen Studio vergleichen.

Physics Deep Dive 05.12.2026 · Ergänzung:
PHY-10 · Diese Aufgabe bleibt #128-Kandidatenabnahme, kein neues allgemeines Shape-System. Aktueller Game-Audit-Pfad behandelt MeshInstances dekorativ; tatsächliche Consumer-Integration und Transform-Contracts getrennt prüfen.

World Deep Dive 06.12.2026 · Ergänzung (WLD, offen):
Per-instance v4 collision override am Candidate Pin explizit none/inherit/true/false und proxy metadata prüfen; nicht mit render-only v3 verwechseln.

**STU-Integration · 07.12.2026:** Engine Main Schema 4 vs. gepinnter Game Schema 3 sichtbar prüfen; Preview Inspector allein gilt nicht als KCC-Nachweis.
Gemeinsame STU-Aufgabe: STU · P0 · STU-00 · STU-P01c · Studio Capability- und Revisions-Preflight vor Authoring ergänzen (native ID `1d0b022a-8d69-5d7c-8616-1398c11bfecd`). Bestehender Fach-Scope und Status bleiben erhalten.

**Weitere Teilschritte**

- [ ] Altes und neues World-Dokument laden <!-- 6ff32ded-b0b2-5b5f-a441-0deec2e1c94a -->
- [ ] Mesh-Proxy ändern, Undo/Redo, Save/Reopen <!-- 3697ac0a-4693-51a5-812d-640f590f606f -->
- [ ] Runtime- und KCC-Übereinstimmung prüfen <!-- 738c95b6-8e87-5914-bc10-9dfb9d742b23 -->
- [ ] Mesh-Box-/Yaw-Candidate im tatsächlichen Game-Pin und authored Roundtrip prüfen <!-- a0f29131-1a88-5f5d-8760-2d74200ce1f9 -->
- [ ] Per-instance v4 collision override am Candidate Pin explizit none/inherit/true/false und proxy metadata prüfen; nicht mit render-only v3 verwechseln. <!-- 7383f854-6737-5898-95ba-5bb97458098b -->
- [ ] Engine Main Schema 4 vs. gepinnter Game Schema 3 sichtbar prüfen; Preview Inspector allein gilt nicht als KCC-Nachweis. <!-- f163afd5-67ee-5ebd-ae89-98f8c438712f -->

`a7d8fd76-30ef-5ae7-a984-683a61783cd8` · `Novacore Studio` · `studio` · `world` · `collision` · `P0`
<!-- Nexus e5ab03a4-0498-58f5-a639-5c69793bb761 | 2026-12-05T08:55:26.360Z | 2026-12-07T09:36:04.950Z -->

<a name="stu-689f6bb0"></a>

## STU · P1 | PNG/JPEG, Tiling, Shading und Skybox regressionsprüfen

**Offen** · Priorität `mid` · Stufe 2 · [03 · NovaCore Studio · Native QA & Design-Abnahme](../reference/Abnahme.md)

**Voraussetzungen**  [HQ · Revisionsregister vor Consumer-Test aktualisieren](../../INTEGRATION.md#hq-3d61414d)

**Direkte Folgeaufgaben**  [STU · Renderer-Diagnostik und Authoring in bestehende Studio-Views integrieren](RND.md#stu-e064ae8e)

Identische Nysa-3 Karte/Kamera: katalogisierte Texturen, authored Basisfarbe, Tiling, Rim/Specular, finite große Skybox. Native UI-Eingabe und Runtime-Consumer am exakten Pin.

**STU-Integration · 07.12.2026:** Preview-only Shading von persistenter Material Instance trennen; Tiling/Texture/actual shader/Save-Reopen-Consumer prüfen.
Gemeinsame STU-Aufgabe: STU · P1 · STU-09 · STU-P08a · Persistenten parameterbasierten Material-Instance-Editor integrieren (native ID `ecd7e21b-2e7a-55f7-b705-f2aa186ed95e`). Bestehender Fach-Scope und Status bleiben erhalten.

**Weitere Teilschritte**

- [ ] Preview-only Shading von persistenter Material Instance trennen; Tiling/Texture/actual shader/Save-Reopen-Consumer prüfen. <!-- 418f1918-f480-51a6-8ba9-bbb556ebe906 -->

`689f6bb0-7a34-562b-a91c-c61f259622db` · `Novacore Studio` · `studio` · `materials` · `qa`
<!-- Nexus 7609ebc1-3cb2-5777-8df8-287ed30626f3 | 2026-12-05T08:55:26.360Z | 2026-12-07T09:36:04.950Z -->

<a name="stu-a8d765bf"></a>

## STU · Entscheidung | Trennwand-Modellierung als Slice

**Offen** · Priorität `low` · Stufe 2 · [03 · NovaCore Studio · Owner-Ideen & UX Research](../reference/Ideen.md)

**Voraussetzungen**  [STU · World: geordnete Multi-Selection mit Gruppen-Undo](#stu-abaf3bf8)

**Direkte Folgeaufgaben**  [STU · WLD-P08g · Environment-, Light- und Surface-Regions in bestehende World-Inspector-Panels integrieren](WLD.md#stu-72c532ca)

IDEA-6D2C5195E138: vorhandenen Wall/Room/Door-Test als Start. Eine editierbare Trennwand mit Durchgang, Speichern und Play Map; Freigabe vor zusätzlicher Implementierung.

World Deep Dive 06.12.2026 · Ergänzung (WLD, offen):
Parametrische Room/Wall Source, workplane und actual KCC doorway/compound als kleiner Slice, keine vollständige Gebäudeeditor-Zusage.

**Weitere Teilschritte**

- [ ] Parametrische Room/Wall Source, workplane und actual KCC doorway/compound als kleiner Slice, keine vollständige Gebäudeeditor-Zusage. <!-- 4688ce49-f6bd-5944-be11-13066ec48b4f -->

`a8d765bf-e70c-53dd-9688-07d17508b24a` · `Novacore Studio` · `studio` · `owner` · `ideas` · `world`
<!-- Nexus 2ee346e7-6808-564f-a5b8-0ab52da6e29f | 2026-12-05T08:55:26.360Z | 2026-12-06T13:18:24.828Z -->

<a name="stu-93cf8dda"></a>

## STU · Entscheidung | Starter-Katalog & Rechte-Inventar

**Offen** · Priorität `low` · Stufe 3 · [03 · NovaCore Studio · Owner-Ideen & UX Research](../reference/Ideen.md)

**Voraussetzungen**  [STU · Content Browser: Portal Drag/Cancel/Undo abnehmen](#stu-61ae9cc1)

**Direkte Folgeaufgaben**  [ENG · Provenance-/Lizenz-Policy und Asset-Review-Vertrag entwerfen](../../engine/tasks/AST.md#eng-a2aaf172) · [NEM · AUD-P05d · Synthetische Referenz-Cues und authored Sound Library über AST konsumieren](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/AUD.md#nem-665d458e)

IDEA-FFDDB639F231: Bestand/Nutzungsrechte/stabile IDs je Kategorie erfassen. Je ein Pflanzen-, Stein-, Boden- und Wand-Beispiel und Labor→Gelände-Szene vorschlagen. Keine Downloads oder Lizenzzusagen.

Asset Deep Dive 05.12.2026 · Ergänzung:
AST-03 · Bestehendes Owner-Rechte-Inventar als Eingang zur vorgeschlagenen Provenance-/License-Policy verwenden. Keine Downloads oder Lizenzzusagen.

**AUD-Integration (06.12.2026; offen):** Audio-Quellen, Sample Libraries, IR- und HRTF-Datasets mit eigenen Lizenz-/Provenance-Nachweisen aufnehmen.
Kanonische Audio-Consumer: NEM · P1 | AUD-04 · AUD-P05d · Synthetische Referenz-Cues und authored Sound Library über AST konsumieren (Task 665d458e-cc0f-5598-9dc4-c5df4701173c). Bestehende fachliche Ownership und Status unverändert; dies ist keine zusätzliche harte Voraussetzung für frühere Teilabnahmen.

**Weitere Teilschritte**

- [ ] AUD-Integration: Audio-Quellen, Sample Libraries, IR- und HRTF-Datasets mit eigenen Lizenz-/Provenance-Nachweisen aufnehmen. <!-- 13685125-32c4-5149-a596-43699111a45d -->

`93cf8dda-afcc-58f7-b089-fd0ce4164eeb` · `Novacore Studio` · `studio` · `owner` · `ideas` · `assets`
<!-- Nexus bd16e9db-8c98-5c1a-9703-f184b8d5bfa9 | 2026-12-05T08:55:26.360Z | 2026-12-06T16:09:41.713Z -->

<a name="stu-a5299a80"></a>

## STU · Entscheidung | Owner-Asset-Browser-Lücken priorisieren

**Offen** · Priorität `low` · Stufe 3 · [03 · NovaCore Studio · Owner-Ideen & UX Research](../reference/Ideen.md)

**Voraussetzungen**  [STU · Content Browser: Portal Drag/Cancel/Undo abnehmen](#stu-61ae9cc1)

IDEA-5F7670A47255: Testresultate des Portal-Workflows auswerten, kleinste beobachtete UX-Lücke zur Freigabe vorschlagen. Vorhandene Features nicht erneut planen.

`a5299a80-96c5-54fc-b2ed-f0a24751e860` · `Novacore Studio` · `studio` · `owner` · `ideas` · `content-browser`
<!-- Nexus 365a6fdf-b250-53c6-9710-263710b32f23 | 2026-12-05T08:55:26.360Z | 2026-12-05T08:55:26.360Z -->

<a name="stu-98b9333c"></a>

## STU · P2 | Fünf weitere Referenz-Views spezifizieren

**Offen** · Priorität `low` · Stufe 3 · [03 · NovaCore Studio · Roadmap & 10 Workspaces](../reference/Roadmap.md)

**Voraussetzungen**  [STU · Native Owner-/HiDPI-Abnahme durchführen](#stu-01348655)

Rigging/Attachment, First Person, Materials/Lighting, Gameplay Studio und UI/Menu je einen speicherbaren Authoring-Workflow definieren. Vorhandene Grip-/Preview-Teile berücksichtigen. Keine fünf Mockups als Umsetzung.

**Weitere Teilschritte**

- [ ] Rigging/Attachment: Profil an realer Pose <!-- b5383735-2035-579b-8773-3f36fd07d93f -->
- [ ] First Person: tatsächliches Rig und gespeicherte Daten <!-- 53fceca1-a760-55c3-b598-d4365dd0c944 -->
- [ ] Materials: Asset vor/nach Änderung <!-- e26bed7d-2158-5129-a13e-158fd7212c1b -->
- [ ] Gameplay: ein persistenter Datenablauf <!-- c59778b2-c64d-5f86-84cf-d59917e6e685 -->
- [ ] UI/Menu: gespeicherte Daten im Spiel <!-- e4a6dc24-cc6b-5365-9c09-99ddb7b25bca -->

`98b9333c-a416-57d7-9f75-61532c8c15a4` · `Novacore Studio` · `studio` · `authoring` · `design` · `ideas`
<!-- Nexus 2618fcfc-3913-5fe1-ae7c-e5909a414cdc | 2026-12-05T08:55:26.360Z | 2026-12-05T08:55:26.360Z -->

<a name="stu-fbce8b99"></a>

## STU · P1 | Launcher, Focus und Workspace-Wechsel regressionsprüfen

**Offen** · Priorität `mid` · Stufe 6 · [03 · NovaCore Studio · Bugs & Regressionen](../reference/Befunde.md)

**Voraussetzungen**  [HQ · Revisionsregister vor Consumer-Test aktualisieren](../../INTEGRATION.md#hq-3d61414d) · [STU · STU-P01b · SDL-/X11-Startup-Abbruch des nativen Construction-Gates diagnostizieren](STU.md#stu-a1b082a7)

Aktueller dokumentierter Launcher, isolierter Pin, sauberer Start/Exit, Cold-start-Zeit protokollieren. Cancel/Tab/Keyboard-Commit, dirty map/history und persistent layout prüfen; nur Repro als Bug.

**STU-Integration · 07.12.2026:** Native CI 04.12.: sechs vorherige Schritte bestanden, Construction x11 not available vor Readiness, Workspace nicht erreicht. Fehler isolieren und alle acht Suites ohne Null-Fallback ausführen.
Gemeinsame STU-Aufgabe: STU · P0 · STU-00 · STU-P01b · SDL-/X11-Startup-Abbruch des nativen Construction-Gates diagnostizieren (native ID `a1b082a7-359d-55ee-9eb5-c01c651ca46c`). Bestehender Fach-Scope und Status bleiben erhalten.
Zusätzliche gemeinsame native Voraussetzung(en): STU · P0 · STU-00 · STU-P01b · SDL-/X11-Startup-Abbruch des nativen Construction-Gates diagnostizieren.

**Weitere Teilschritte**

- [ ] Native CI 04.12.: sechs vorherige Schritte bestanden, Construction x11 not available vor Readiness, Workspace nicht erreicht. Fehler isolieren und alle acht Suites ohne Null-Fallback ausführen. <!-- 0586a921-25d6-593f-9673-7d026e372229 -->

`fbce8b99-3252-58a3-9df3-23ed39540e15` · `Novacore Studio` · `studio` · `native` · `regression`
<!-- Nexus b202eb37-8874-5b02-90cb-af3bfd0fa12a | 2026-12-05T08:55:26.360Z | 2026-12-07T09:36:04.950Z -->
