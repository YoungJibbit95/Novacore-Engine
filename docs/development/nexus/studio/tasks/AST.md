# NovaCore Studio · Assets und Content-Pipeline

[Gemeinsame Integration](../../README.md) · [NovaCore Engine](../../engine/README.md) · [Nemisis](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/README.md) · [NovaCore Studio](../README.md)

2 Aufgaben · [Reihenfolge](../../ORDER.md) · [NovaCore Engine](../../engine/tasks/AST.md) · [Nemisis](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/AST.md)

| Aufgabe | Nexus | Stufe | Direkte Voraussetzungen |
| --- | --- | ---: | ---: |
| [AST-09 · Content Import Wizard und transaktionalen Reimport integrieren](#stu-c12af618) | P1 · Offen | 14 | 6 |
| [AST-09 · Asset Inspector, Dependency Viewer und Thumbnail-Cache ausbauen](#stu-7e7de28b) | P1 · Offen | 15 | 7 |

<a name="stu-c12af618"></a>

## STU · P1 | AST-09 · Content Import Wizard und transaktionalen Reimport integrieren

**Offen** · Priorität `mid` · Stufe 14 · [03 · NovaCore Studio · Roadmap & 10 Workspaces](../reference/Roadmap.md)

**Voraussetzungen**  [ENG · Bestehende Cooker in versionierte Rezepte und Build Graph integrieren](../../engine/tasks/AST.md#eng-d5bcdb3e) · [ENG · Provenance-/Lizenz-Policy und Asset-Review-Vertrag entwerfen](../../engine/tasks/AST.md#eng-a2aaf172) · [ENG · Transaktionalen Reimport und Hot Reload mit Revision Swap entwickeln](../../engine/tasks/AST.md#eng-b3510e93) · [ENG · AST-P03 · Shared Geometry ohne Material-/Tiling-Kopien](../../engine/tasks/AST.md#eng-aff4cbc1) · [STU · Content Browser: Portal Drag/Cancel/Undo abnehmen](BASE.md#stu-61ae9cc1) · [STU · STU-P04c · Cancellable Preview Request Service über AST und CORE aufbauen](STU.md#stu-30e0c0f1)

**Direkte Folgeaufgaben**  [ENG · Content-Produktionsgates, Clean Checkout und Stress-Matrix abnehmen](../../engine/tasks/AST.md#eng-6fbcbb19) · [STU · MOV-P10a · Movement Inspector und Character Controller Profile Designer integrieren](MOV.md#stu-8dd68d5a) · [STU · ANM-P10a · Character Rig Designer mit semantischen Joints und Constraints erweitern](ANM.md#stu-b0b70845) · [STU · AUD-P10a · Sound Browser und Waveform Preview in bestehenden Content-Bereich integrieren](AUD.md#stu-402cb1ef) · [STU · STU-P04i · Content Manager Actions und Asset-Status an AST-Workflow anbinden](STU.md#stu-a7ac7e28)

Bestehende Content/World/Character/Materials/Diagnostics-Views, AssetBrowser.cpp und AssetPreview.cpp erhalten; keine neuen Tabs ohne Entscheidung. Source auswählen, Typ/Profile, Inspection (units/material/skin), Settings/LOD/Collision, Preview Original/Cooked, Validation/Fehler und atomare Register/Publish. Rechte-Policy und Cancel/Undo, generische Engine-Cooker API. Existing Owner Portal Drag/Cancel/Undo Gate nicht ersetzen.

Abnahme:

- [ ] Ein statisches GLB/FBX und eine Texture ohne C++-Änderung importieren <!-- 51b67dff-dec3-501d-a876-65096acafeef -->
- [ ] Source/Cook-Preview mit Einheiten, Bounds, Materials und Fehlern <!-- b0cf5262-c91b-5cd9-84d7-34ddfa173126 -->
- [ ] Cancel/Failure verändert bestehende Map/Registry nicht <!-- fec9f230-065c-5552-af43-91ab90a16bd9 -->
- [ ] Reimport aktualisiert kompatible Referenzen atomar; alter Stand bei Fehler <!-- 1d5b0550-b627-568a-9cbd-6e76916dad9e -->
- [ ] Save/Open/Play Map am exakten Consumer-Pin und HiDPI <!-- 836a76da-9a04-5422-92a0-ff896b2c684e -->

Planung 05.12.2026 · Quellcode-Audit, keine neue Implementierung oder Abnahme. Vor Umsetzung Scope, tatsächliche Revisionen und gemeinsame RND-Verträge abgleichen.

**ANM Consumer-Ergänzung · 06.12.2026:** ANM: import wizard zeigt semantic mapping, clip coverage, helper/skin palette, missing socket/curve errors und source/target retarget profile; keine zweite Importpipeline.

**AUD-Integration (06.12.2026; offen):** Sound Import/Preview als AST Wizard Consumer integrieren, Source nicht überschreiben.
Kanonische Audio-Consumer: STU · P1 | AUD-11 · AUD-P10a · Sound Browser und Waveform Preview in bestehenden Content-Bereich integrieren (Task 402cb1ef-e134-5714-8a3d-73087c9ac61a). Bestehende fachliche Ownership und Status unverändert; dies ist keine zusätzliche harte Voraussetzung für frühere Teilabnahmen.

**STU-Integration · 07.12.2026:** Import Wizard nutzt gemeinsamen Preview Request/CORE Job Scope und typed Document Commit; stale/cancel result nicht veröffentlichen.
Gemeinsame STU-Aufgabe: STU · P1 · STU-04 · STU-P04c · Cancellable Preview Request Service über AST und CORE aufbauen (native ID `30e0c0f1-0381-50f6-bfef-92f52a981f71`). Bestehender Fach-Scope und Status bleiben erhalten.
Zusätzliche gemeinsame native Voraussetzung(en): STU · P1 · STU-04 · STU-P04c · Cancellable Preview Request Service über AST und CORE aufbauen.

**Weitere Teilschritte**

- [ ] ANM: import wizard zeigt semantic mapping, clip coverage, helper/skin palette, missing socket/curve errors und source/target retarget profile; keine zweite Importpipeline. <!-- cb9fff1d-9766-5afa-ad3f-c71dd6b7c9c3 -->
- [ ] AUD-Integration: Sound Import/Preview als AST Wizard Consumer integrieren, Source nicht überschreiben. <!-- fc584113-9e02-56bd-84c2-9ee37653de7a -->
- [ ] Import Wizard nutzt gemeinsamen Preview Request/CORE Job Scope und typed Document Commit; stale/cancel result nicht veröffentlichen. <!-- 2826d8e8-b929-5a24-a2b0-09a60282a70e -->

`c12af618-fbd0-5cc8-9446-11a8e1093269` · `Novacore Studio` · `assets` · `AST-09` · `aaa-plan`
<!-- Nexus 5915194b-ec03-5cbe-a14a-030ead9ee08d | 2026-12-05T11:33:03.994Z | 2026-12-07T09:36:04.950Z -->

<a name="stu-7e7de28b"></a>

## STU · P1 | AST-09 · Asset Inspector, Dependency Viewer und Thumbnail-Cache ausbauen

**Offen** · Priorität `mid` · Stufe 15 · [03 · NovaCore Studio · Roadmap & 10 Workspaces](../reference/Roadmap.md)

**Voraussetzungen**  [ENG · GUID, Revision und atomare Registry-Mounts einführen](../../engine/tasks/AST.md#eng-73a3d481) · [ENG · AST-P04 · Typisierten Dependency Resolver und Load Plans entwickeln](../../engine/tasks/AST.md#eng-269226ed) · [ENG · Lokalen Derived Data Cache mit inkrementeller Invalidierung entwickeln](../../engine/tasks/AST.md#eng-f0e79a9a) · [ENG · AST-P03 · Shared Geometry ohne Material-/Tiling-Kopien](../../engine/tasks/AST.md#eng-aff4cbc1) · [STU · Renderer-Diagnostik und Authoring in bestehende Studio-Views integrieren](RND.md#stu-e064ae8e) · [STU · Content Browser: Portal Drag/Cancel/Undo abnehmen](BASE.md#stu-61ae9cc1) · [STU · STU-P04d · Preview-Session- und Asset-Revision-Lifetime vereinheitlichen](STU.md#stu-1732e40b)

**Direkte Folgeaufgaben**  [ENG · Content-Produktionsgates, Clean Checkout und Stress-Matrix abnehmen](../../engine/tasks/AST.md#eng-6fbcbb19) · [STU · GPL-P10a · Character Archetype und Attribute/Effect Inspector integrieren](GPL.md#stu-a0a94a52) · [STU · WLD-P06g · World Cell-, Cook- und Residency-Inspector in Diagnostics integrieren](WLD.md#stu-2e7c0d73) · [STU · AUD-P10a · Sound Browser und Waveform Preview in bestehenden Content-Bereich integrieren](AUD.md#stu-402cb1ef) · [STU · STU-P04i · Content Manager Actions und Asset-Status an AST-Workflow anbinden](STU.md#stu-a7ac7e28)

AssetBrowser/CatalogThumbnails/AssetPreview/WorldMeshResources/StudioAssetBrowser auf echte Registry/Runtime-Daten anbinden. GUID/Source/Revision, triangles/bounds, LOD error, texture mips/format, materials, skeleton/clips, collision, dependency and reverse lookup, disk/CPU/GPU/peak/decode bytes, residency/errors. Bounded Thumbnail Jobs und DDC; Wireframe/Normals/UV density/LOD/Collision, material/HDRI, skinned timeline und texture channels. Kein Mockwert, RND-08 Diagnostics-Vertrag wiederverwenden.

Abnahme:

- [ ] Folder/Tag/Type/ID-Suche und Reverse Dependencies an realem Katalog <!-- b3e93555-9eef-56da-8f17-2b6018dc4e37 -->
- [ ] Thumbnail Cache mit Budget, Cancel und Invalidierung testen <!-- 80bbe4cf-44c8-5940-92ea-5a68166613d8 -->
- [ ] Static/Skeletal/Texture/Material-Preview gegen echte Asset-Metadaten <!-- cca0b46b-8621-5350-b5c3-e057952df4a0 -->
- [ ] Geometry-/Materialvarianten, LOD/Collision und Residency nachvollziehbar <!-- d1278ea7-766f-5537-aacd-ed3d64ef804f -->
- [ ] HiDPI/Scroll/Drag/Undo und Save/Open/Play Map prüfen <!-- fa081252-9433-5e3a-9bef-b4010b3b8cb0 -->

Planung 05.12.2026 · Quellcode-Audit, keine neue Implementierung oder Abnahme. Vor Umsetzung Scope, tatsächliche Revisionen und gemeinsame RND-Verträge abgleichen.

**CORE Consumer-Ergänzung · 06.12.2026:** Thumbnail-/Dependency-/Asset-Inspector an Core Job/Memory Trace und typed Error-Vertrag anbinden; keine Live-Mockwerte und keine zweite Asset Registry.

World Deep Dive 06.12.2026 · Ergänzung (WLD, offen):
World prefab/cell dependency viewer, actual geometry/material resource keys and cook revisions in bestehendem Asset Inspector.

**AUD-Integration (06.12.2026; offen):** Sound Format, Frame Count, Loop Points, Rechte und tatsächlich residenten Payload anzeigen.
Kanonische Audio-Consumer: STU · P1 | AUD-11 · AUD-P10a · Sound Browser und Waveform Preview in bestehenden Content-Bereich integrieren (Task 402cb1ef-e134-5714-8a3d-73087c9ac61a). Bestehende fachliche Ownership und Status unverändert; dies ist keine zusätzliche harte Voraussetzung für frühere Teilabnahmen.

**STU-Integration · 07.12.2026:** Vorhandener Asset Inspector/Thumbnail Cache verwendet STU Component Library, echte Job-/Revision-/Dependency-Status und bounded cache; filter/clipper erhalten.
Gemeinsame STU-Aufgabe: STU · P1 · STU-05 · STU-P04i · Content Manager Actions und Asset-Status an AST-Workflow anbinden (native ID `a7ac7e28-8736-55a1-a3d5-c43471c1f5e3`). Bestehender Fach-Scope und Status bleiben erhalten.
Zusätzliche gemeinsame native Voraussetzung(en): STU · P1 · STU-04 · STU-P04d · Preview-Session- und Asset-Revision-Lifetime vereinheitlichen.

**Weitere Teilschritte**

- [ ] Thumbnail-/Dependency-/Asset-Inspector an Core Job/Memory Trace und typed Error-Vertrag anbinden; keine Live-Mockwerte und keine zweite Asset Registry. <!-- 4bc1fa15-c15b-589b-95d7-3523f0529f0a -->
- [ ] World prefab/cell dependency viewer, actual geometry/material resource keys and cook revisions in bestehendem Asset Inspector. <!-- 916f904b-f62a-52e9-a727-16de627d643c -->
- [ ] AUD-Integration: Sound Format, Frame Count, Loop Points, Rechte und tatsächlich residenten Payload anzeigen. <!-- 4462530a-ce43-577b-8b55-d7ea7fb90ccf -->
- [ ] Vorhandener Asset Inspector/Thumbnail Cache verwendet STU Component Library, echte Job-/Revision-/Dependency-Status und bounded cache; filter/clipper erhalten. <!-- a443264b-5392-58e8-b28c-5f3add021429 -->

`7e7de28b-1697-5589-a487-5da8bc189ed6` · `Novacore Studio` · `assets` · `AST-09` · `aaa-plan`
<!-- Nexus f0be59a6-ad3c-5d90-893c-4b064a6e9065 | 2026-12-05T11:33:03.994Z | 2026-12-07T09:36:04.950Z -->
