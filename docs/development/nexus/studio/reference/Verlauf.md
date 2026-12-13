# 🛠️ Development Log · Studio

[Gemeinsame Integration](../../README.md) · [NovaCore Engine](../../engine/README.md) · [Nemisis](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/README.md) · [NovaCore Studio](../README.md)

Nexus-Export vom 12. Dezember 2026 · [Aktueller Abgleich](../../README.md)

Datierte Messwerte und Fortschrittsanzeigen gelten für den jeweiligen Quellstand. Die verlinkten Aufgaben enthalten die Voraussetzungen und Abnahmekriterien.

<!-- Nexus note 5904e68b-1aaa-5adc-a2c9-fc6c6f378a4b · 2026-12-07T09:36:04.950Z -->

- [📌 5. Dezember · Grip-Editing und Mesh-Kollision](#kapitel-1)
- [🎛️ 2. Dezember · Shell und Referenzprojekt](#kapitel-2)
- [🦴 3. Dezember · Character und Joint-Pose](#kapitel-3)
- [🗺️ 4. Dezember · World, Content und Shading](#kapitel-4)
- [📅 05.12.2026 · Asset Authoring Audit (Planung)](#kapitel-5)
- [✍️ Neuen Devlog-Eintrag erfassen](#kapitel-6)
- [📅 05.12.2026 · Physics-Authoring-Plan ergänzt](#kapitel-7)
- [📅 05.12.2026 · Fachanalyse 04 / MOV Planning](#kapitel-8)
- [📚 Quellen & Belege](#kapitel-9)
- [📅 NET · Analyse- und Planungscheckpoint](#kapitel-10)
- [📅 06.12.2026 · Fachanalyse 06 — Dedicated Server Technology](#kapitel-11)
- [📅 06.12.2026 · Fachanalyse 07 — Advanced Animation & Rigging](#kapitel-12)
- [🎮 Bereich 08 · Advanced Gameplay Framework](#kapitel-13)
- [📅 06.12.2026 · GPL-Audit und Planungsübergabe](#kapitel-14)
- [📅 06.12.2026 · CORE-Audit und Planungsstand (Novacore Studio)](#kapitel-15)
- [📅 06.12.2026 · Fachanalyse 10 – World & Level Technology](#kapitel-16)
- [🎧 AUD · Devlog & Quellcode-/CI-Nachweise](#kapitel-17)
- [📅 07.12.2026 · Fachanalyse 12 · STU in Nexus dokumentiert](#kapitel-18)

> **🛠️ Fachanalyse 12 · STU ergänzt**
>
> 12/14 Fachbereiche analysiert und dokumentiert; kein Engine-Fertigstellungsgrad. Neuer STU-Abschnitt weiter unten. 45 neue native Tasks offen. Frühere Fachwidgets bleiben historische Momentaufnahmen.

> **🎧 Fachanalyse 11 · AUD ergänzt**
>
> 11/14 Fachbereiche analysiert und dokumentiert; kein Engine-Fertigstellungsgrad. Neuer AUD-Abschnitt weiter unten. 52 neue native Tasks offen; frühere Fachwidgets bleiben historische Momentaufnahmen.

> **🗺️ Fachanalyse 10 · WLD ergänzt**
>
> 10/14 Fachbereiche analysiert und dokumentiert; kein Engine-Fertigstellungsgrad. WLD-Abschnitt in dieser Note weiter unten. Alle neuen Tasks offen; frühere Fachwidgets bleiben historische Momentaufnahmen.

**Native Studio-Features, Authoring und Consumer-Integration** · Stand **5. Dezember 2026**

- **Dokumentierte Merge-Aufgaben** · 6
- **GitHub-Abgleich** · 05.12.2026
- **Freigaben** · separat prüfen

**Historie**  **Merge belegt**  **Abnahme separat**

- **02.12** · Nysa-Referenz, Shell und A1-Preview
- **03.12** · Gelenk-Pose (#117)
- **04.12** · Surface, Katalog, Nysa-3, Skybox
- **05.12** · #128 Grip-/Mesh-Kollision (Engine-Merge)

> **🌐 Fachanalyse 05 · NET jetzt dokumentiert**
>
> Neuer NET-Abschnitt weiter unten. 5 von 14 Bereichen analysiert und dokumentiert; kein Engine-Fertigstellungsgrad. Frühere RND-/AST-/PHY-/MOV-Statuswidgets sind historische Momentaufnahmen. Alle neuen NET-Aufgaben sind offen.

> **🎮 Fachanalyse 08 · GPL ergänzt**
>
> 8/14 Fachbereiche analysiert und dokumentiert. Kein Engine-Fertigstellungsgrad. Neuer GPL-Abschnitt weiter unten; alle neuen Aufgaben offen. Frühere Fachwidgets bleiben historische Momentaufnahmen.

---

<a name="kapitel-1"></a>

## 📌 5. Dezember · Grip-Editing und Mesh-Kollision

Engine #128 gemergt: animierte Weapon-Mounts, lokale Grip-Offsets speichern, per-instance Box-Kollision, kompatible World-Dokumente. Main `b1d63971`, Consumer-Pins `4957f2de`. Kein Nachweis der #128-Integration im gepinnten Launcher.

↳ [STU · Done · Grip-Editing & Mesh-Kollision im Engine-main](../tasks/BASE.md#stu-48e39820)
[#128](https://github.com/YoungJibbit95/Novacore-Engine/pull/128) gemergt. Animierte Weapon-Mounts, lokale Grip-Offsets und per-instance Box-Kollision. Nicht als Consumer-integriert markieren.

---

<a name="kapitel-2"></a>

## 🎛️ 2. Dezember · Shell und Referenzprojekt

- Nysa-Roundtrip #98 Nemisis (17 historische Objekte, 4 Instanzen aus 3 GLBs, 12 Collider); Workspace-Wechsel und Undo-Historie, Helper-Visibility (#103 Engine / #100 Nemisis).

- #108 Engine / #106 Nemisis: native fünf Workspaces; sieben native Consumer-Suiten dokumentiert. Timeline vergrößert, Inspector-Lesbarkeit verbessert; Shortcut-Focus-Regressionsfix. Owner/physisches HiDPI-Gate noch offen.

### 📎 Belegte Merge-Aufgaben

↳ [STU · Done · Native fünf-Workspace-Shell](../tasks/BASE.md#stu-c6f9a20e)
[#108](https://github.com/YoungJibbit95/Novacore-Engine/pull/108), [#106](https://github.com/YoungJibbit95/Nemisis/pull/106) gemergt. Interaktionsnachweise im Devlog; keine vollständige Owner-/HiDPI-Freigabe.

---

<a name="kapitel-3"></a>

## 🦴 3. Dezember · Character und Joint-Pose

- #117 Engine: direkte Gelenk-Pose in Character- und Animation-Viewport, Cancel/Bind-Pose.

### 📎 Belegte Merge-Aufgaben

↳ [STU · Done · A1 Helper-Visibility & Joint-Pose](../tasks/BASE.md#stu-4fc0faa0)
[#103](https://github.com/YoungJibbit95/Novacore-Engine/pull/103), [#100](https://github.com/YoungJibbit95/Nemisis/pull/100), [#117](https://github.com/YoungJibbit95/Novacore-Engine/pull/117) gemergt; realer GLB, Sichtbarkeit, Joint-Edit und Cancel/Reset. Native Restabnahme separat.

---

<a name="kapitel-4"></a>

## 🗺️ 4. Dezember · World, Content und Shading

- #125 Engine / #134 Nemisis: PNG Surface-Texturen, Tiling und native Shading Preview; projektsicherer Play Map Start.

- #126 Engine / #135 Nemisis: JPEG/PNG, Ordner- und Preview-Browser, Nysa-3 native Roundtrip; 20 katalogisierte Surface-Texturen.

- #127 Engine / #136 Nemisis: Skybox-Skalierung >100, Rim/Specular Preview, PBR-Sun-Tint; beide Consumer-Pins auf `4957f2de`. 250× Boreas-Test am Map-Copy dokumentiert.

### 📎 Belegte Merge-Aufgaben

↳ [STU · Done · Surface-Texturen und Preview-Shading](../tasks/BASE.md#stu-b5a7e6cd)
[#125](https://github.com/YoungJibbit95/Novacore-Engine/pull/125) und [#134](https://github.com/YoungJibbit95/Nemisis/pull/134) gemergt; PNG, Tiling und projektsicherer Play Map Start.

↳ [STU · Done · Folder/Thumbnails & Nysa-3](../tasks/BASE.md#stu-532248e4)
[#126](https://github.com/YoungJibbit95/Novacore-Engine/pull/126) und [#135](https://github.com/YoungJibbit95/Nemisis/pull/135) gemergt; PNG/JPEG, echte Previews, Katalog und Roundtrip.

↳ [STU · Done · Große Skybox & Highlight-Regler](../tasks/BASE.md#stu-dd3ad1ae)
[#127](https://github.com/YoungJibbit95/Novacore-Engine/pull/127) und [#136](https://github.com/YoungJibbit95/Nemisis/pull/136) gemergt; 250× Boreas-Test dokumentiert. Beide Pins auf 4957f2de.

---

<a name="kapitel-5"></a>

## 📅 05.12.2026 · Asset Authoring Audit (Planung)

- **Engine b1d6397** · AssetBrowser/Preview/Thumbnail/WorldMeshResources und CMake überprüft.
- **Bestand** · Native Katalog-/Preview-Ressourcen, abgesicherte Pfade und Source-Cache vorhanden.
- **Lücke** · End-to-end Import Wizard, typisierter Inspector, materialunabhängige Geometry und safe Revision Swap geplant.
- **Integration** · AST-09-Tasks in bestehende Views/Notes/Canvas eingebunden, RND-08 Renderer-Diagnostics bleibt erhalten.

Kein neuer Desktop-, GPU- oder UI-Test und keine Codeänderung. Owner-Ideen unverändert; Umsetzung am exakten Consumer-Pin und ohne neue Workspace-Tabs.

↳ [STU · P1 · AST-09 · Content Import Wizard und transaktionalen Reimport integrieren](../tasks/AST.md#stu-c12af618)
Offener Studio Import-/Reimport-Slice.

↳ [STU · P1 · AST-09 · Asset Inspector, Dependency Viewer und Thumbnail-Cache ausbauen](../tasks/AST.md#stu-7e7de28b)
Offener Inspector-/Thumbnail-Slice.

---

<a name="kapitel-6"></a>

## ✍️ Neuen Devlog-Eintrag erfassen

**Datum / Paket:** …

**Vorher → Nachher:** …

**PR / Branch / SHA und Consumer-Pin:** …

**Test / Preset / Gerät / Ergebnis:** …

**Offene Abnahme / nächste Aktion:** …

> **📋 Felder für einen vollständigen Eintrag**
>
> Datum · Workspace/Tool · Aufgabe · PR/SHA · Consumer-Pin · Workflow vorher/nachher · Screenshot/Run · offene UX- oder Runtime-Gates · nächste Aktion.

- **Editor Code** · tools/world_editor
- **Game-Consumer** · Nemisis Launcher + Katalog + Pins
- **Nächste Gates** · HiDPI / Owner / Multi-Selection / #128 Consumer

### ✅ Eintrag abschließen

- [ ] PR und exakte Revision verlinkt
- [ ] Vorher/Nachher mit echten Belegen dokumentiert
- [ ] Offene Tests und Abhängigkeiten benannt
- [ ] Nächsten konkreten Schritt festgelegt

---

<a name="kapitel-7"></a>

## 📅 05.12.2026 · Physics-Authoring-Plan ergänzt

PHY-10 verbindet bestehende #128 Box-Collision-Prüfung, AST Collision-/Surface-Cook, generische Shape-/Query-/Profile-Verträge und RND DebugDraw. Native Physics Inspector in bestehenden Views vorgeschlagen. Engine-Audit `b1d639714f68d0d472e1cf8e9c56786522a390ef`, Game-Consumer `2abcee7e51987c221c7bb60c9b6f2874d54ce116`. Keine native App-/Game-/Owner-Abnahme oder Codeänderung erfolgt. Neue PHY-Tasks offen.

↳ [STU · P1 · PHY-10 · PHY-P10b · Physics Inspector, Collision Authoring und Debug Draw in vorhandene Views integrieren](../tasks/PHY.md#stu-f1c84b48)
Geplanter Consumer-Slice.

---

<a name="kapitel-8"></a>

## 📅 05.12.2026 · Fachanalyse 04 / MOV Planning

**Analyse dokumentiert**  **Implementierung und Abnahme offen**

**Quelle:** Quellcode-Audit an [Engine main b1d6397](https://github.com/YoungJibbit95/Novacore-Engine/commit/b1d639714f68d0d472e1cf8e9c56786522a390ef) und [Nemisis main 2abcee7](https://github.com/YoungJibbit95/Nemisis/commit/2abcee7e51987c221c7bb60c9b6f2874d54ce116) in vorangegangener Bereich-04-Analyse; SDL3 offizielle API-Referenzen. Hier dokumentiert: vorhandene Character/Animation/Content/Diagnostics Views; Movement Inspector, Input Editor, echte Replay Timeline als Planung, nicht als implementiertes UI. Keine neuen Builds/Benchmarks/Controller-Tests, keine GitHub-Änderungen oder Status-/Pin-Migration. Historische Devlogs bleiben unverändert.

- **05.12.2026** · veröffentlichte Revisionen und tatsächliche MOV-/Input-/Camera-/Match-Implementierungen analysiert
- **05.12.2026** · neue MOV-Roadmap, native Tasks, Befunde, QA-Gates und Integrationsverträge dokumentiert
- **Nächster Gate** · Baseline und Repro-Traces auf exakt kompatibler Engine/Game-Version; keine Produktionsabnahme bisher

**Native Arbeitspakete dieses Projektbereichs:** 3 neu (alle offen). Gemeinsame Tasks verknüpft statt dupliziert. Vorhandene RND-/AST-/PHY-Planungen und historische Merge-Belege erhalten.

↳ [STU · P1 · MOV-10 · MOV-P10a · Movement Inspector und Character Controller Profile Designer integrieren](../tasks/MOV.md#stu-8dd68d5a)
In bestehendem Character Workspace Profile auswählen/editieren: Ground/Air/Jump/Stance/Slide/Dash/Wallrun/Mantle, Surface/Physics-Links; typed Komponenten statt sofort universal graph. Live validation, atomic commit/undo/reload, read-only match profiles. Capsule und preview nutzen Engine Motor; keine eigene Studio-Simulation.

↳ [STU · P1 · MOV-10 · Input Mapping Editor, Deadzone-/Sensitivity-Preview und Context Diagnostics ergänzen](../tasks/MOV.md#stu-9d15007f)
Typisierte Action Assets bearbeiten (bindings, contexts, conflict detection, triggers, curves); live device preview und cm/360 unter definierten assumptions, raw/processed stick graph, profile validation. Bindings exportieren/importieren; keine Hardwaredaten erfinden. Preview nutzt gleiche runtime modifiers.

↳ [STU · P1 · MOV-10 · MOV-P10b · Movement Laboratory, Replay Timeline und Profile A/B in Diagnostics](../tasks/MOV.md#stu-cbbad4f3)
Gemeinsame headless fixtures und Dev Range routes konsumieren: trajectory/capsule/contact overlay, speed graph, input age, requested/pre/post velocity, support/ability reason, tick-step/pause/replay, profile A/B. Graph-Compiler nur Research nach typisierten Operationen. Keine Mockmetriken im Live Inspector.

---

<a name="kapitel-9"></a>

## 📚 Quellen & Belege

- [tools/world_editor/README.md](https://github.com/YoungJibbit95/Novacore-Engine/blob/main/tools/world_editor/README.md)
- [docs/recovery/ROADMAP.md](https://github.com/YoungJibbit95/Novacore-Engine/blob/main/docs/recovery/ROADMAP.md)
- [docs/recovery/PROGRESS.md](https://github.com/YoungJibbit95/Novacore-Engine/blob/main/docs/recovery/PROGRESS.md)
- [docs/recovery/PROGRESS.md](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/recovery/PROGRESS.md)
- [docs/NOVACORE_STUDIO_LAUNCHER.md](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/NOVACORE_STUDIO_LAUNCHER.md)
- [#108](https://github.com/YoungJibbit95/Novacore-Engine/pull/108)
- [#117](https://github.com/YoungJibbit95/Novacore-Engine/pull/117)
- [#125](https://github.com/YoungJibbit95/Novacore-Engine/pull/125)
- [#126](https://github.com/YoungJibbit95/Novacore-Engine/pull/126)
- [#127](https://github.com/YoungJibbit95/Novacore-Engine/pull/127)
- [#128](https://github.com/YoungJibbit95/Novacore-Engine/pull/128)
- [#135](https://github.com/YoungJibbit95/Nemisis/pull/135)
- [#136](https://github.com/YoungJibbit95/Nemisis/pull/136)
- [#106](https://github.com/YoungJibbit95/Nemisis/pull/106)
- [#103](https://github.com/YoungJibbit95/Novacore-Engine/pull/103)
- [#100](https://github.com/YoungJibbit95/Nemisis/pull/100)
- [#134](https://github.com/YoungJibbit95/Nemisis/pull/134)

- [Asset Browser](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/assets/AssetBrowser.cpp)
- [Catalog Thumbnails](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/assets/CatalogThumbnails.cpp)
- [Asset Preview](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/assets/AssetPreview.cpp)
- [World Mesh Resources](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/assets/WorldMeshResources.cpp)
- [Studio Editor Sources/Tests](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/CMakeLists.txt)
- [World editor build/contract paths](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/CMakeLists.txt)
- [Authored Collision](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/physics/authoring/AuthoredCollision.cpp)

**MOV · Quellcode-Audit (05.12.2026, feste Revisionen)**

- [CharacterWorkspace.cpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/workspaces/character/CharacterWorkspace.cpp)
- [WorkspaceTabs.cpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/workspaces/WorkspaceTabs.cpp)
- [DiagnosticsWorkspace.cpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/workspaces/diagnostics/DiagnosticsWorkspace.cpp)
- [MovementTuning.hpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/include/nemisis/movement/MovementTuning.hpp)
- [FacilityMotor.cpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/movement/FacilityMotor.cpp)

---

<a name="kapitel-10"></a>

## 📅 NET · Analyse- und Planungscheckpoint

**06.12.2026 · Bereich 05 dokumentiert (read-only Audit).** Engine main `b1d639714f68d0d472e1cf8e9c56786522a390ef`; Nemisis main `2abcee7e51987c221c7bb60c9b6f2874d54ce116`; Nemisis Engine-/UI-Pins separat gelesen: beide `4957f2de14a10a8a49c74bc18d77e3904e5375bf`. Keine Repins, keine Commits, keine neuen Builds/WAN-/Security-/Owner-Tests.

- **22.11.2026** · Historischer dokumentierter 12-Client lokaler Benchmark (nicht neu ausgeführt)
- **02.12.2026** · Recovery dokumentiert frühere 46 non-GPU Consumer Tests, nicht heutige Revision
- **05./06.12.2026** · veröffentlichte Codebasis gelesen; NET-F01–18, NET-00–12 und NET-T01–24 geplant
- **06.12.2026** · native Workspace-Dokumentation · 2 neue lokale NET-Tasks

> **🔍 Evidenz getrennt halten**
>
> Historischer Benchmark, tatsächlicher Quellcode und neue Engineering-Ziele sind drei verschiedene Ebenen. Alle neuen Tasks todo, keine neuen Termine/Statusfreigaben.

**Nächster Fokus:** Network Trace und History Overlay auf vorhandene native Workspaces.

↳ [STU · P1 · NET-11 · NET-P10b · Network Diagnostics und Command-/Baseline-Timeline in Studio](../tasks/NET.md#stu-7a762ebb)
NET-P10b · Network Diagnostics und Command-/Baseline-Timeline in Studio

↳ [STU · P1 · NET-11 · Historical Gameplay-Pose-/Collision-Overlay im Character/Diagnostics Workspace](../tasks/NET.md#stu-ffeb98e5)
Historical Gameplay-Pose-/Collision-Overlay im Character/Diagnostics Workspace

**🔗 NET-Quellen · feste Audit-Revisionen**

- [tools/world_editor/workspaces/diagnostics/DiagnosticsWorkspace.cpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/workspaces/diagnostics/DiagnosticsWorkspace.cpp)
- [tools/world_editor/workspaces/character/CharacterWorkspace.cpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/workspaces/character/CharacterWorkspace.cpp)
- [tools/world_editor/workspaces/WorkspaceTabs.cpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/workspaces/WorkspaceTabs.cpp)
- [game/src/net/GameAppMatch.cpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/net/GameAppMatch.cpp)
- [game/include/nemisis/dev/DebugTarget.hpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/include/nemisis/dev/DebugTarget.hpp)

---

<a name="kapitel-11"></a>

## 📅 06.12.2026 · Fachanalyse 06 — Dedicated Server Technology

**Dokumentationsstand, keine Implementierung.**

- **22.11.2026** · Historischer 12-Client-Host-Test laut PROGRESS.md
- **04.12.2026** · Game Headless CI: 59/59 Ubuntu und Windows am gepinnten Consumer
- **05.12.2026** · Engine Headless CI: 22/22 Ubuntu + installed SDK Consumer 1/1; Windows grün
- **06.12.2026** · SRV-Audit und native Workspace-Roadmap ergänzt; neue Abnahmen offen

### 🧾 Verifizierter veröffentlichter CI-Stand · Audit 06.12.2026

- Engine main `b1d639714f68d0d472e1cf8e9c56786522a390ef` · [Headless CI 47498348281](https://github.com/YoungJibbit95/Novacore-Engine/actions/runs/47498348281) · 05.12.2026: Ubuntu Clang 22/22 + installierter SDK Consumer 1/1; Windows MSVC Run erfolgreich, Anzahl nicht separat aus Log entnommen. Optionale Jolt- und Ozz-CI-Läufe ebenfalls erfolgreich (Run IDs 47498348271 und 47498348277, jeweiliger Scope).
- Game main `2abcee7e51987c221c7bb60c9b6f2874d54ce116` · [Headless CI 47352905805](https://github.com/YoungJibbit95/Nemisis/actions/runs/47352905805) · 04.12.2026: Ubuntu Clang 59/59, Windows MSVC 59/59. `nemisis_local_facility_duel` 3,83 s / 3,89 s; `nemisis_hosted_match` 29,98 s / 31,32 s. Native UI Jobs grün im jeweiligen Scope.
- Beide Game-Pins (`cmake/novacore-revision.txt`, `cmake/novacore-ui-revision.txt`) = `4957f2de14a10a8a49c74bc18d77e3904e5375bf`. Game-CI testet diesen Engine-Consumer, NICHT automatisch Engine main. Keine Repin-/Merge-Aktion.
- [Native authored world roundtrip 47352905858](https://github.com/YoungJibbit95/Nemisis/actions/runs/47352905858) fehlgeschlagen: Job 145109749214, `RuntimeError: Editor exited before construction`. Kein nachgewiesener Dedicated-Server-Fehler; Studio/GPU-/Owner-Gate bleibt separat.

- **Game Ubuntu Headless** · 59/59 · belegt
- **Game Windows Headless** · 59/59 · belegt
- **Engine Ubuntu Headless** · 22/22 · belegt
- **Engine Ubuntu Installed SDK** · 1/1 · belegt
- **Linux Production Release** · offen
- **WAN / Dauerlast / Capacity** · offen

Nur vorhandene CI-Logs aus dem vorangegangenen Audit. Kein neuer Build, keine neue Lastmessung, keine Linux-Installation, keine Security- oder Desktop-Abnahme durch dieses Dokument.

### 📊 Historischer Benchmark (22.11.2026) · keine neue Messung

Repository-Dokumentation `docs/recovery/PROGRESS.md#L1447-L1472`: Windows 11 / Ryzen 5 5500 / MSVC Release, Dev Range, 12 lokale geskriptete Clients, 1200 Ticks. Host-Work inklusive Network I/O, ohne geplantes Sleep; nicht unabhängiger WAN- oder Produktionsserver. Damaliger Transport-Pin `413f73997f6f498a6793fb999a104bd39f49c515` (Engine PR #33) laut Dokumentation. Keine heutige Hardware-Kapazitätsaussage.

- **Tick Work P50** · 0,6 ms
- **Tick Work P95** · 3,0 ms
- **Tick Work P99** · 7,4 ms
- **Max Work** · 36,406 ms
- **Über 16,67 ms** · 7 / 1200 (ca. 0,58 %)
- **Snapshot Payload pro Client** · 29.443 B/s
- **Max Datagram** · 982 B

P99 nutzt rund 44,4 % des 60-Hz-Budgets. Historische Work Time ist nicht CPU-Zeit, Startlatenz oder echte Deadline-Miss-Rate. 29.443 B/s pro Client sind ~235,5 kbit/s Payload; zwölf Clients ~2,83 Mbit/s ohne IP/UDP/Transport-Overhead. NET-P01 bleibt kanonischer Wiederholungs-Benchmark; SRV ergänzt Clock-/CPU-/Memory-Metriken.

**Erkenntnis:** Engine-Scaffold zählt Ticks, echter Nemisis-Host besitzt 60-Hz-Scheduler, Ready Barrier, Rotation und autoritative Simulation. SRV-F01–20 und T01–28 dokumentiert. Keine Source-Code-Änderung, kein neuer Test, kein Deployment und kein Repin.

- **Neue native Tasks Novacore Studio** · 1
- **SRV-Phasen gesamt** · 13
- **Aktuelle Abnahmen** · offen
- **Nächster Fokus** · Baseline, Scheduler, Headless Runtime und Match-Lifecycle

↳ [STU · P1 · SRV-11 · SRV-P09c · Server Inspector und Local Host Launcher in Diagnostics integrieren](../tasks/SRV.md#stu-56530bf8)
Gemeinsame kanonische Aufgabe; SRV ergänzt den Server-Consumer und dessen Abnahme, kein neues Konkurrenzsystem.

↳ [ENG · P0 · SRV-08 · SRV-P03d · Server Health, Readiness und Simulation Liveness definieren](../../engine/tasks/SRV.md#eng-a324c1a7)
Gemeinsame kanonische Aufgabe; SRV ergänzt den Server-Consumer und dessen Abnahme, kein neues Konkurrenzsystem.

↳ [ENG · P1 · SRV-08 · SRV-P08d · Structured Server Logs, bounded Exporter und aggregierbare Metriken anbinden](../../engine/tasks/SRV.md#eng-41304189)
Gemeinsame kanonische Aufgabe; SRV ergänzt den Server-Consumer und dessen Abnahme, kein neues Konkurrenzsystem.

↳ [NEM · P1 · SRV-11 · SRV-P09a · Bestehende Headless Probes zu Server Load Harness erweitern](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/SRV.md#nem-8627b62d)
Gemeinsame kanonische Aufgabe; SRV ergänzt den Server-Consumer und dessen Abnahme, kein neues Konkurrenzsystem.

↳ [ENG · P1 · SRV-11 · SRV-P09b · Autoritativen Headless Replay Runner und Checkpoint-Contract entwickeln](../../engine/tasks/SRV.md#eng-4d679af2)
Gemeinsame kanonische Aufgabe; SRV ergänzt den Server-Consumer und dessen Abnahme, kein neues Konkurrenzsystem.

**Quellen:**
- [server/src/main.cpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/server/src/main.cpp)
- [engine/src/net/Server.cpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/net/Server.cpp)
- [game/src/net/FacilityMatch.cpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/net/FacilityMatch.cpp)
- [game/src/net/MatchSimulation.cpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/net/MatchSimulation.cpp)
- [cmake/FacilityMatch.cmake](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/cmake/FacilityMatch.cmake)
- [docs/HOSTING.md](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/docs/HOSTING.md)
- [docs/recovery/PROGRESS.md#L1447-L1472](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/docs/recovery/PROGRESS.md#L1447-L1472)
- [.github/workflows/ci.yml](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/.github/workflows/ci.yml)
- [.github/workflows/ci.yml](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/.github/workflows/ci.yml)
- [cmake/novacore-revision.txt](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/cmake/novacore-revision.txt)
- [cmake/novacore-ui-revision.txt](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/cmake/novacore-ui-revision.txt)
- [docs/recovery/ROADMAP.md](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/docs/recovery/ROADMAP.md)

**SRV Keywords:** `dedicated-server` · `SRV` · `fixed-tick` · `headless` · `match-lifecycle` · `deployment` · `QA`

---

<a name="kapitel-12"></a>

## 📅 06.12.2026 · Fachanalyse 07 — Advanced Animation & Rigging

**Dokumentationsstand, keine Implementierung.**

- **18.10.2026** · Project FPS subset CPU benchmark und affine hand adapter · historisch
- **20.11.2026** · Catch-up visible-pose coalescing Debug · historisch
- **04.–05.12.2026** · Gepinnte headless CI und optionale Engine Ozz Jobs erfolgreich; Studio native Roundtrip separat fehlgeschlagen
- **06.12.2026** · ANM Audit und native Workspace-Roadmap ergänzt; neue Abnahmen offen

### ✅ Vorhandene veröffentlichte CI-Nachweise (keine neuen Tests)

- **Novacore Optional Ozz Windows** · success · Run 47498348277, Job 145606474060
- **Novacore Optional Ozz Ubuntu** · success · Run 47498348277, Job 145606474432
- **Nemisis Ubuntu / Windows Headless** · 59/59 je Plattform · Run 47352905805 (04.12.2026)
- **Novacore Ubuntu Headless** · 22/22 + installed SDK 1/1 · Run 47498348281 (05.12.2026)
- **Native Studio / software Vulkan Roundtrip** · separater fehlgeschlagener Run 47352905858; keine bewiesene ANM-Ursache

- [Optional Ozz CI](https://github.com/YoungJibbit95/Novacore-Engine/actions/runs/47498348277) · [Engine headless](https://github.com/YoungJibbit95/Novacore-Engine/actions/runs/47498348281)
- [Nemisis headless](https://github.com/YoungJibbit95/Nemisis/actions/runs/47352905805) · [Separater Studio-Roundtrip](https://github.com/YoungJibbit95/Nemisis/actions/runs/47352905858)

Engine main `b1d639714f68d0d472e1cf8e9c56786522a390ef`, Nemisis `2abcee7e51987c221c7bb60c9b6f2874d54ce116`; tatsächlicher Game-Pin `4957f2de14a10a8a49c74bc18d77e3904e5375bf`. Nicht automatisch auf Main repinnen. Ozz optional CI testet Contracts, nicht sämtliche reale Rigs/visual/GPU/Studio. Keine neuen Build-/Hardware-/Owner-Nachweise.

Vollständige historische Benchmarks stehen in Novacore QA und Devlog. Keine neue Messung.

- **Neue native Tasks Novacore Studio** · 5
- **Audit-IDs** · ANM-F01–18 + F19–22 (zusätzliche Prüfstellen)
- **Test-IDs** · ANM-T01–28 · offen
- **Nächster Fokus** · Correctness, Rig Profiles, Interruptions, Shared Assets

**Quellen:**
- [engine/src/animation/AnimationRuntime.cpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/animation/AnimationRuntime.cpp)
- [engine/src/assets/GltfAnimationBridge.cpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/assets/GltfAnimationBridge.cpp)
- [cmake/OzzAnimation.cmake](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/cmake/OzzAnimation.cmake)
- [game/src/player/PlayerSkeletalAnimator.cpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/player/PlayerSkeletalAnimator.cpp)
- [game/src/player/ProjectHandConstraints.cpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/player/ProjectHandConstraints.cpp)
- [game/src/dev/DevRangeRenderScene.cpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/dev/DevRangeRenderScene.cpp)
- [tools/world_editor/workspaces/character/CharacterPreview.cpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/workspaces/character/CharacterPreview.cpp)
- [docs/recovery/FIRST_PERSON_RECOVERY.md](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/docs/recovery/FIRST_PERSON_RECOVERY.md)
- [docs/recovery/PHASE5_M4_ARMED_IDLE.md](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/docs/recovery/PHASE5_M4_ARMED_IDLE.md)
- [docs/recovery/PROGRESS.md](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/docs/recovery/PROGRESS.md)
- [cmake/novacore-revision.txt](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/cmake/novacore-revision.txt)

**ANM Keywords:** `animation` · `rigging` · `ANM` · `ozz` · `skinning` · `pose` · `constraints` · `studio` · `QA`

---

---

<a name="kapitel-13"></a>

## 🎮 Bereich 08 · Advanced Gameplay Framework

**Stand: Analyse 06.12.2026, Planung offen.** Audit 06.12.2026 · Novacore `b1d639714f68d0d472e1cf8e9c56786522a390ef` · Nemisis `2abcee7e51987c221c7bb60c9b6f2874d54ce116` · Game-Consumer-Pin `4957f2de14a10a8a49c74bc18d77e3904e5375bf` (aus bisherigen Pin-Prüfungen; Engine main ≠ Consumer).

- **Neue Tasks in Novacore Studio** · 5
- **GPL gesamt** · 47 Tasks · 20 Befunde · 30 Regressionen
- **Neue GPL-Tasks erledigt** · 0/47 · Status-Momentaufnahme

- **GPL · neue Tasks Novacore Studio (0/5)** · 0 %

**Keine neuen Builds, Gameplay-Replays, Performance-/WAN-/Owner-Abnahmen.** Bestehende Nachweise und Status bleiben erhalten.

<a name="kapitel-14"></a>

## 📅 06.12.2026 · GPL-Audit und Planungsübergabe

- **Analyse** · Tatsächliche Engine-/Game-Quellen, Configs, Gameplay Consumer und Tests untersucht
- **Dokumentation** · Native GPL-Tasks, Risk Register, Testmatrix und Canvas-Verknüpfungen ergänzt
- **Offen** · Implementierung, neue Builds/Replays, Performance/Owner- und Studio-Abnahme

**Nachweis:** Audit 06.12.2026 · Novacore `b1d639714f68d0d472e1cf8e9c56786522a390ef` · Nemisis `2abcee7e51987c221c7bb60c9b6f2874d54ce116` · Game-Consumer-Pin `4957f2de14a10a8a49c74bc18d77e3904e5375bf` (aus bisherigen Pin-Prüfungen; Engine main ≠ Consumer).

Studio: bestehende fünf Workspaces bleiben; GPL-Inspectors und Runtime-Roundtrip als neue offene Planung; vorheriges natives Gate nicht umdeuten.

**Keine Repository-Änderung, kein Merge, kein neuer Test, kein neuer Live-Status.**

↳ [STU · P1 · GPL-12 · GPL-P10f · Studio-to-Game-to-Server Gameplay Roundtrip abnehmen](../tasks/GPL.md#stu-500f11ea)
GPL-T28; keine Behauptung eines bestandenen nativen Tests ohne Ausführung.

**Quellen (gepinnt):**
- [tools/world_editor/CMakeLists.txt](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/CMakeLists.txt)
- [game/include/nemisis/player/PlayerComponents.hpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/include/nemisis/player/PlayerComponents.hpp)
- [game/include/nemisis/movement/MovementTech.hpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/include/nemisis/movement/MovementTech.hpp)
- [game/include/nemisis/weapons/WeaponAttachments.hpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/include/nemisis/weapons/WeaponAttachments.hpp)
- [game/src/world/AuthoredWorld.cpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/world/AuthoredWorld.cpp)
- [game/src/dev/DevRangeSession.cpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/dev/DevRangeSession.cpp)
- [docs/recovery/ROADMAP.md](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/docs/recovery/ROADMAP.md)

**GPL Keywords:** `gameplay` · `GPL` · `character` · `abilities` · `attributes` · `effects` · `inventory` · `interaction` · `authority` · `studio` · `QA`

---

<a name="kapitel-15"></a>

## 📅 06.12.2026 · CORE-Audit und Planungsstand (Novacore Studio)

Audit 06.12.2026 · Engine Main `b1d639714f68d0d472e1cf8e9c56786522a390ef` · Game Main `2abcee7e51987c221c7bb60c9b6f2874d54ce116` · beide Nemisis-Pins `4957f2de14a10a8a49c74bc18d77e3904e5375bf`. Codebasis der unmittelbar vorausgegangenen Fachanalyse; keine neue Implementierung oder Testausführung. Vor Arbeit erneut Revisionen/Consumer prüfen.

- **Analyse** · Tatsächliche Core/ECS/IO/Config/Threading- und Consumer-Implementierungen gelesen
- **Plan** · CORE-F01–24, CORE-00–12, CORE-P01–10, CORE-T01–34 dokumentiert
- **Umsetzung** · Alle neuen Aufgaben offen, bestehende Status unverändert
- **Abnahme** · Neue Benchmarks, Sanitizer, Worker-/SDK-/Game-/Studio-Gates noch offen

**Nachweis:** vorhandene native Editor-CMake-/Workspace-Struktur und bisherige fachliche Diagnostics; kein nachgewiesener allgemeiner Core Inspector. Native Studio-Roundtrip blieb in separatem früheren Workflow fehlgeschlagen. Neue UI-Beispiele sind Konzepte, keine Screenshots.

- [`tools/world_editor/CMakeLists.txt`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/CMakeLists.txt)
- [`engine/include/novacore/ecs/World.hpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/include/novacore/ecs/World.hpp)
- [`engine/src/world/WorldJson.cpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/world/WorldJson.cpp)

**Vorhandene CI-Links:** [Engine Headless](https://github.com/YoungJibbit95/Novacore-Engine/actions/runs/47498348281) · [Game Headless](https://github.com/YoungJibbit95/Nemisis/actions/runs/47352905805) · [Studio Roundtrip](https://github.com/YoungJibbit95/Nemisis/actions/runs/47352905858).

↳ [STU · P1 · CORE-12 · CORE-P10h · Core-/ECS-Inspector und Studio-to-Game-to-Headless-Roundtrip abnehmen](../tasks/CORE.md#stu-e6c1caa3)
CORE-T02/T09/T12/T13/T19/T21/T30–T33; G7/G8; kein behaupteter Desktop-Test ohne Ausführung.

**Nächster Review:** exakte Revisionen, Status und konkrete neue Test-/Messdateien ergänzen; keine GitHub- oder Pin-Schreibaktion ohne Freigabe.

**CORE Keywords:** `CORE` · `devlog` · `source audit` · `revision` · `open gates`

---

**🏷️ Keywords:** `Novacore Studio` · `studio` · `devlog` · `docs`

---

<a name="kapitel-16"></a>

## 📅 06.12.2026 · Fachanalyse 10 – World & Level Technology

Audit 06.12.2026 · Engine `b1d639714f68d0d472e1cf8e9c56786522a390ef` · Game `2abcee7e51987c221c7bb60c9b6f2874d54ce116` · Game/UI-Consumer-Pin `4957f2de14a10a8a49c74bc18d77e3904e5375bf`. Vor Umsetzung erneut abgleichen.

**Veröffentlichte CI-Evidenz, im vorangegangenen World-Audit anhand Job-Logs überprüft:**

| Lauf / Datum | Ergebnis | Beleg |
| --- | --- | --- |
| Novacore Ubuntu Headless · 05.12.2026 | 22/22; WorldDocument, WorldSurface, WorldJSON, Editor CPU/Input/Assets bestanden; Installed SDK Consumer 1/1 | [Job 145606474150](https://github.com/YoungJibbit95/Novacore-Engine/actions/runs/47498348281/job/145606474150) |
| Nemisis Ubuntu Headless · 04.12.2026 | 59/59 inkl. authored world | [Job 145109750763](https://github.com/YoungJibbit95/Nemisis/actions/runs/47352905805/job/145109750763) |
| Nemisis Windows Headless · 04.12.2026 | 59/59 inkl. authored world | [Job 145109750548](https://github.com/YoungJibbit95/Nemisis/actions/runs/47352905805/job/145109750548) |
| Nemisis Native Studio · 04.12.2026 | fehlgeschlagen: `Editor exited before construction`; Ursache offen | [Job 145109749214](https://github.com/YoungJibbit95/Nemisis/actions/runs/47352905858/job/145109749214) |

Kein neu ausgeführter Build oder Test. Native Software-Vulkan-/GPU-/Owner-Gates getrennt. Nysa Editor Map Test ist im CMake registriert, sein aktueller grüner nativer Lauf wurde nicht nachgewiesen. Headless Game verwendet Consumer-Pin; nicht automatisch mit Engine Main gleichsetzen.

**Neu dokumentiert:** 24 WLD-Befunde (einschließlich F23 Source Protection und F24 bewusst approximierte Terrain-Collision), 13 Phasen, 10 Agent-Packages, 36 geplante Regressionstests. 9 neue native Tasks in Novacore Studio; alle offen. Keine neuen Repo-Änderungen, Builds, Cooks, Benchmarks oder Editor-Starts.

- **Analyse** · Tatsächliche Source/Map/Metadata/CI-Logs ausgewertet
- **Planung** · WLD-Integration und native Abhängigkeiten dokumentiert
- **Nächster Schritt** · Baseline / Correctness und bestehende CI-Blocker reproduzieren

### Quellen
[`tools/world_editor/document/EditorSession.hpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/document/EditorSession.hpp) · [`tools/world_editor/ui/EditorPanels.cpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/ui/EditorPanels.cpp) · [`tools/world_editor/ui/studio/StudioPanels.cpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/ui/studio/StudioPanels.cpp) · [`tools/world_editor/viewport/MeshPicking.cpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/viewport/MeshPicking.cpp) · [`tools/world_editor/viewport/EditorViewport.cpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/viewport/EditorViewport.cpp) · [`tools/world_editor/assets/WorldMeshResources.cpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/assets/WorldMeshResources.cpp) · [`tools/world_editor/document/EditorSession.cpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/document/EditorSession.cpp) · [`tools/world_editor/document/WorldFile.cpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/document/WorldFile.cpp) · [`tools/world_editor/tests/EditorContracts.cpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/tests/EditorContracts.cpp) · [`tools/world_editor/construction/WallTool.cpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/construction/WallTool.cpp) · [`tools/world_editor/construction/RoomTool.cpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/construction/RoomTool.cpp) · [`tools/world_editor/workspaces/diagnostics/DiagnosticsWorkspace.cpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/workspaces/diagnostics/DiagnosticsWorkspace.cpp) · [`engine/include/novacore/assets/AssetStreamer.hpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/include/novacore/assets/AssetStreamer.hpp) · [`tools/assets/lore_maps/nysa_terrain.py`](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/tools/assets/lore_maps/nysa_terrain.py) · [`tools/assets/lore_maps/nysa_biome.py`](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/tools/assets/lore_maps/nysa_biome.py) · [`tools/world_editor/ui/studio/StudioShading.cpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/ui/studio/StudioShading.cpp) · [`game/src/dev/DevRangeRenderScene.cpp`](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/dev/DevRangeRenderScene.cpp) · [`game/src/world/NysaEditorMap.cpp`](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/world/NysaEditorMap.cpp) · [`tools/world_editor/project/PlaytestLaunch.cpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/project/PlaytestLaunch.cpp) · [`docs/NOVACORE_STUDIO_LAUNCHER.md`](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/docs/NOVACORE_STUDIO_LAUNCHER.md) · [`tests/nysa_editor_map_tests.cpp`](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/tests/nysa_editor_map_tests.cpp)

Historische Logs unverändert. Nächste Fachanalyse: 11 – Advanced Audio Engine.

---

<a name="kapitel-17"></a>

## 🎧 AUD · Devlog & Quellcode-/CI-Nachweise

**Geplant** **Audit 06.12.2026**

- **04.12.2026** · Ubuntu/Windows Headless Audio Contracts bestanden; 59/59 je Suite
- **06.12.2026** · Quellcode-Audit 11 und Main-/Pin-Blobvergleich
- **06.12.2026** · AUD-Planung in bestehende Runtime ergänzt; alle neuen Aufgaben offen

### 🔬 Belegte Ausgangslage und Revisionskette

Engine `b1d639714f68d0d472e1cf8e9c56786522a390ef` · Game `2abcee7e51987c221c7bb60c9b6f2874d54ce116` · Game/UI-Pin `4957f2de14a10a8a49c74bc18d77e3904e5375bf` · Audit 06.12.2026. Nur Quellcode-/vorhandene CI-Evidenz, keine neue Implementierung, Geräte- oder Hörabnahme.

- Engine-Audio-Header und CPP sind auf Main und dem Game-Pin **bytegleich**: `AudioOutput.hpp` Blob `253e504ecf81dcf761dcdb0fb8534741096e1815`, `AudioOutput.cpp` Blob `0b5865fa7849234542309f0ed90511e84930484c`. Das bestätigt nur diese Dateien, nicht identische SDL-/Build-/Hardware-Konfigurationen.
- `nemisis_game_audio_tests` bestand in den veröffentlichten Headless-Job-Logs vom **04.12.2026** unter Ubuntu Clang (0,01 s) und Windows MSVC (0,04 s); beide Suites 59/59. Laufzeit des Tests ist keine Audiolatenz. Quellen: [CI Ubuntu Job 145109750763](https://github.com/YoungJibbit95/Nemisis/actions/runs/47352905805/job/145109750763) · [CI Windows Job 145109750548](https://github.com/YoungJibbit95/Nemisis/actions/runs/47352905805/job/145109750548).
- CMake registriert `nemisis_game_audio_tests` ohne `--device`. `deviceSmoke()` ist separater Testpfad: Open, vier Silence-Voices, gleichpriorisierte Ablehnung, höhere Priority, Play/Close/Reopen. Er wurde hier nicht neu ausgeführt; auch die CI-Nachweise bestätigen ihn nicht.
- Native Studio CI bleibt gesondert offen: [Run 47352905858](https://github.com/YoungJibbit95/Nemisis/actions/runs/47352905858), „Editor exited before construction“. Keine Audio-Ursache daraus ableiten.
- `vcpkg.json` deklariert miniaudio; Integrations-README beschreibt Paketverfügbarkeit, nicht laufenden Consumer. Kein produktiver miniaudio-, HRTF-, Acoustic- oder Voice-Chat-Consumer nachgewiesen. [`vcpkg.json`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/vcpkg.json) · [`docs/integrations/README.md`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/docs/integrations/README.md).

### 📌 Dokumentationsupdate 06.12.2026

6 neue native Novacore Studio-Tasks, jeweils fünf konkrete Subtasks. Die neue Planung enthält 24 AUD-Befunde, 36 geplante Regressionen und 13 Phasen. Kanonische fachübergreifende Aufgaben weiterverwendet. Kein Engine-Code, Repo, Nutzerkalender oder vorhandener Status verändert. Keine neue Build-/Device-/Hörmessung; alle neuen Gate-Tasks offen.

↳ [STU · P1 · AUD-11 · AUD-P10a · Sound Browser und Waveform Preview in bestehenden Content-Bereich integrieren](../tasks/AUD.md#stu-402cb1ef)
AUD-T29–30, T35: kein unabhängiger Studio-only Decoder oder Mixer.

↳ [STU · P0 · AUD-12 · AUD-P10g · Audio Studio-to-Game-Roundtrip und native Owner-Abnahme durchführen](../tasks/AUD.md#stu-9c036666)
AUD-T35–36: kein grünes UI-/Hardware-Gate allein durch statische Workspace-Validierung.

### Quellen & Keywords (AUD)

[`tools/world_editor/CMakeLists.txt`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/CMakeLists.txt) · [`game/src/audio/GameAudio.cpp`](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/audio/GameAudio.cpp) · [`game/include/nemisis/audio/GameAudio.hpp`](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/include/nemisis/audio/GameAudio.hpp) · [`engine/include/novacore/platform/AudioOutput.hpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/include/novacore/platform/AudioOutput.hpp) · [miniaudio Manual](https://miniaud.io/docs/manual/) · [Steam Audio C API](https://valvesoftware.github.io/steam-audio/doc/capi/) · [`tests/game_audio_tests.cpp`](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/tests/game_audio_tests.cpp)

Keywords: AUD, Audio Engine, Events, Sample Clock, Voice Lifetime, Surface Audio, Spatialization, HRTF, Acoustics, Mixer, Studio.

---

<a name="kapitel-18"></a>

## 📅 07.12.2026 · Fachanalyse 12 · STU in Nexus dokumentiert

Fachanalyse 06.12.2026 · Engine `b1d639714f68d0d472e1cf8e9c56786522a390ef` · Game `2abcee7e51987c221c7bb60c9b6f2874d54ce116` · beide Game/UI-Pins `4957f2de14a10a8a49c74bc18d77e3904e5375bf`. Dokumentation 07.12.2026.

**Dokumentationsstand:** 45 neue native Tasks offen, 24 Befunde, 13 Phasen, 10 Packages, 36 geplante Regressionen. Kein Engine-/Studio-Commit oder neuer Testlauf. Die bisherigen Tasks und historischen Devlogs werden nicht umgeschrieben.

- **04.12.2026 · Native CI** · Sechs erfolgreiche Schritte; Construction SDL x11 not available vor Readiness; Workspace nicht erreicht
- **06.12.2026 · Quellcode-Audit** · Main/Pin, Editor/Launcher/UI/Preview/Grip/Tests und vorhandene CI-Logs geprüft
- **07.12.2026 · Planungsstand** · STU in bestehenden Nexus Runtime/Notes/Canvases ergänzt; alle neuen Arbeitspakete offen

- **Engine Main** · b1d639714f68d0d472e1cf8e9c56786522a390ef
- **Game Main** · 2abcee7e51987c221c7bb60c9b6f2874d54ce116
- **Game und UI-Pin** · 4957f2de14a10a8a49c74bc18d77e3904e5375bf
- **ImGui** · 1.91.9b-docking · 4806a1924ff6181180bf5e4b8b79ab4394118875
- **RmlUi / FreeType** · 6.1 / 2.13.3, optionaler Game Consumer

**Nächste Handlung:** Native Startup isoliert reproduzieren (STU · P0 · STU-00 · STU-P01b · SDL-/X11-Startup-Abbruch des nativen Construction-Gates diagnostizieren); P0 Dirty/Source/Process/Input und Capability-Gates angehen. Keine neue visuelle oder Hardware-Abnahme.

↳ [STU · P0 · STU-00 · STU-P01b · SDL-/X11-Startup-Abbruch des nativen Construction-Gates diagnostizieren](../tasks/STU.md#stu-a1b082a7)
STU-T01–03: reproduzierbarer grüner vollständiger Native-Lauf; kein Beweis eines Wall-/Room-Algorithmusfehlers aus dem bisherigen Abbruch.

↳ [STU · P0 · STU-00 · STU-P01c · Studio Capability- und Revisions-Preflight vor Authoring ergänzen](../tasks/STU.md#stu-1d0b022a)
STU-T04–05: inkompatibler Consumer sichtbar abgelehnt; kein automatischer Repin.

### 🔗 Quellen und Keywords · STU

Fachanalyse 06.12.2026 · Engine `b1d639714f68d0d472e1cf8e9c56786522a390ef` · Game `2abcee7e51987c221c7bb60c9b6f2874d54ce116` · beide Game/UI-Pins `4957f2de14a10a8a49c74bc18d77e3904e5375bf`. Dokumentation 07.12.2026.

[`tools/world_editor/CMakeLists.txt`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/CMakeLists.txt) · [`tools/world_editor/app/EditorApplication.cpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/app/EditorApplication.cpp) · [`tools/world_editor/document/EditorSession.hpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/document/EditorSession.hpp) · [`tools/world_editor/document/WorldFile.cpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/document/WorldFile.cpp) · [`tools/world_editor/ui/studio/StudioUi.cpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/ui/studio/StudioUi.cpp) · [`tools/world_editor/ui/studio/StudioDrawData.cpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/ui/studio/StudioDrawData.cpp) · [`tools/world_editor/ui/studio/ImGui.cmake`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/ui/studio/ImGui.cmake) · [`tools/world_editor/workspaces/StudioWorkspace.hpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/workspaces/StudioWorkspace.hpp) · [`tools/studio/Run-StudioValidation.py`](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/tools/studio/Run-StudioValidation.py) · [`docs/NOVACORE_STUDIO_LAUNCHER.md`](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/docs/NOVACORE_STUDIO_LAUNCHER.md) · [`docs/ui/UI_ROADMAP.md`](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/docs/ui/UI_ROADMAP.md) · [Native CI](https://github.com/YoungJibbit95/Nemisis/actions/runs/47352905858/job/145109749214)

Keywords: STU, Studio, Editor, Document, Transactions, ImGui, Preview, RmlUi, Runtime Roundtrip, Native QA.
