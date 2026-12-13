# 🛠️ Owner-Ideen · unveränderte Originalformulierungen

[Gemeinsame Integration](../../README.md) · [NovaCore Engine](../../engine/README.md) · [Nemisis](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/README.md) · [NovaCore Studio](../README.md)

Nexus-Export vom 12. Dezember 2026 · [Aktueller Abgleich](../../README.md)

Datierte Messwerte und Fortschrittsanzeigen gelten für den jeweiligen Quellstand. Die verlinkten Aufgaben enthalten die Voraussetzungen und Abnahmekriterien.

<!-- Nexus note 26c4cdae-46b7-5023-840a-04d010aea29e · 2026-12-07T09:36:04.950Z -->

- [🗂️ Asset Browser](#kapitel-1)
- [🧱 Modellierung von Map-Objekten](#kapitel-2)
- [🌿 Default Asset Auswahl](#kapitel-3)
- [🔬 Research & Priorisierung](#kapitel-4)
- [🔬 Asset-Research · Ausbau der bestehenden Owner-Ideen](#kapitel-5)
- [✍️ Neue Idee erfassen](#kapitel-6)
- [💡 PHY · Authoring-Ideen (Research)](#kapitel-7)
- [💡 MOV · Studio Character Controller UX](#kapitel-8)
- [📚 Quellen & Belege](#kapitel-9)
- [💡 NET · Architekturentscheidungen und Research](#kapitel-10)
- [💡 SRV · Ideen & noch offene Entscheidungen · 06.12.2026](#kapitel-11)
- [💡 ANM · Ideen & offene Entscheidungen · 06.12.2026](#kapitel-12)
- [🎮 Bereich 08 · Advanced Gameplay Framework](#kapitel-13)
- [💡 GPL · Forschungs- und Designentscheidungen](#kapitel-14)
- [💡 CORE Studio UX · Runtime- und Authoring-Diagnostics](#kapitel-15)
- [💡 WLD · Ideen & Evaluation](#kapitel-16)
- [🎧 AUD · Ideenparkplatz & Technologie-Evaluation](#kapitel-17)
- [💡 STU · Evaluationskandidaten und Owner-Entscheidungen · Novacore Studio](#kapitel-18)

> **🛠️ Fachanalyse 12 · STU ergänzt**
>
> 12/14 Fachbereiche analysiert und dokumentiert; kein Engine-Fertigstellungsgrad. Neuer STU-Abschnitt weiter unten. 45 neue native Tasks offen. Frühere Fachwidgets bleiben historische Momentaufnahmen.

> **🎧 Fachanalyse 11 · AUD ergänzt**
>
> 11/14 Fachbereiche analysiert und dokumentiert; kein Engine-Fertigstellungsgrad. Neuer AUD-Abschnitt weiter unten. 52 neue native Tasks offen; frühere Fachwidgets bleiben historische Momentaufnahmen.

> **🗺️ Fachanalyse 10 · WLD ergänzt**
>
> 10/14 Fachbereiche analysiert und dokumentiert; kein Engine-Fertigstellungsgrad. WLD-Abschnitt in dieser Note weiter unten. Alle neuen Tasks offen; frühere Fachwidgets bleiben historische Momentaufnahmen.

**Bedienung, Map-Authoring und eine hochwertige Asset-Bibliothek** · Stand **5. Dezember 2026**

- **Originale Owner-Ideen** · 3
- **Neue Research-Vorschläge** · 3
- **Freigabe weiterer Pläne** · ausstehend

**Owner-Idee**  **Wartet auf Freigabe**

> **Originale Ideen bleiben erhalten**
>
> Teilfunktionen sind bereits gemergt. Der weitere Umfang und die Abnahme bleiben eigene Owner-Entscheidungen.

> **🌐 Fachanalyse 05 · NET jetzt dokumentiert**
>
> Neuer NET-Abschnitt weiter unten. 5 von 14 Bereichen analysiert und dokumentiert; kein Engine-Fertigstellungsgrad. Frühere RND-/AST-/PHY-/MOV-Statuswidgets sind historische Momentaufnahmen. Alle neuen NET-Aufgaben sind offen.

> **🎮 Fachanalyse 08 · GPL ergänzt**
>
> 8/14 Fachbereiche analysiert und dokumentiert. Kein Engine-Fertigstellungsgrad. Neuer GPL-Abschnitt weiter unten; alle neuen Aufgaben offen. Frühere Fachwidgets bleiben historische Momentaufnahmen.

---

<a name="kapitel-1"></a>

## 🗂️ Asset Browser

`IDEA-5F7670A47255` · **Wartet auf Freigabe**

> Schnellen, schönen, einfach nutzbaren  Drag and Drop Asset Browser adden

**Owner-Freigabe des weiteren Plans offen.**

**Teilumsetzung:** Suche/Inspection, Ordner, reale Preview-Assets, 20 Texturen (#126 / Nemisis #135), native Platzierung.

**Nächster Schritt:** Portal anhand Bild/Name/Ordner finden, in Nysa ziehen, Undo in einem Schritt; abgebrochener Drag ändert Dokument nicht. Nur echte Lücke beheben.

### ✅ Vorgeschlagene Abnahme

- [ ] Portal anhand Bild, Name und Ordner finden
- [ ] In Nysa ziehen und in einem Undo-Schritt rückgängig machen
- [ ] Abgebrochener Drag lässt das Dokument unverändert

### 🧭 Entscheidung

↳ [STU · Entscheidung · Owner-Asset-Browser-Lücken priorisieren](../tasks/BASE.md#stu-a5299a80)
IDEA-5F7670A47255: Testresultate des Portal-Workflows auswerten, kleinste beobachtete UX-Lücke zur Freigabe vorschlagen. Vorhandene Features nicht erneut planen.

---

<a name="kapitel-2"></a>

## 🧱 Modellierung von Map-Objekten

`IDEA-6D2C5195E138` · **Wartet auf Freigabe**

> Page für Modellierung von Map Objekten zb große Trennwände für Mapabschnitte usw

**Owner-Freigabe offen.**

**Ausgangspunkt:** Bestehende Room/Door-/Wall-Basis verwenden. Trennwand mit Durchgang bearbeiten, speichern, im Spiel Öffnung und beide Wandkollisionen prüfen. Erst ein kontrolliertes Slice statt vollständigem Mesh-Modeller.

### ✅ Vorgeschlagene Abnahme

- [ ] Trennwand mit Durchgang bearbeiten und speichern
- [ ] Öffnung und beide Wandkollisionen im Spiel prüfen

### 🧭 Entscheidung

↳ [STU · Entscheidung · Trennwand-Modellierung als Slice](../tasks/BASE.md#stu-a8d765bf)
IDEA-6D2C5195E138: vorhandenen Wall/Room/Door-Test als Start. Eine editierbare Trennwand mit Durchgang, Speichern und Play Map; Freigabe vor zusätzlicher Implementierung.

---

<a name="kapitel-3"></a>

## 🌿 Default Asset Auswahl

`IDEA-FFDDB639F231` · **Wartet auf Freigabe**

> Große Default Asset Auswahl mit hochwertigen Pflanzen, Steinen, Bodentexturen, Wandtexturen, Map Design Elemente aller Art, große Vielfalt

**Owner-Freigabe offen.**

**Ausgangspunkt:** Vorhandene Katalogbasis mit 20 Surface-Texturen als Startpunkt. Bestand, Qualität, Einheiten, stabile IDs und Nutzungsrechte pro Kategorie dokumentieren. Mit je einem nutzbaren Beispiel Pflanzen/Steine/Boden/Wand und Übergang vom Nysa-Labor ins Gelände beginnen. Keine Rechte oder fertige Bibliothek behaupten.

### ✅ Vorgeschlagene Abnahme

- [ ] Bestand und Rechte je Kategorie erfassen
- [ ] Je ein nutzbares Pflanzen-, Stein-, Boden- und Wand-Beispiel bereitstellen
- [ ] Übergang vom Nysa-Labor ins Gelände prüfen

### 🧭 Entscheidung

↳ [STU · Entscheidung · Starter-Katalog & Rechte-Inventar](../tasks/BASE.md#stu-93cf8dda)
IDEA-FFDDB639F231: Bestand/Nutzungsrechte/stabile IDs je Kategorie erfassen. Je ein Pflanzen-, Stein-, Boden- und Wand-Beispiel und Labor→Gelände-Szene vorschlagen. Keine Downloads oder Lizenzzusagen.

---

<a name="kapitel-4"></a>

## 🔬 Research & Priorisierung

**Neue Vorschläge · nicht freigegeben**

- Such-/Filter-Presets und Favoriten nach einer beobachteten Kataloglücke.
- Wiederverwendbare Map-Module/Prefabs nach stabilem Gruppen-Undo.
- Guided Workspace-Review mit vorher/nachher Screenshot bei mehreren DPI.

- **Quick Wins** · Vorhandenen Asset-Browser an echtem Portal testen
- **Big Bets** · Trennwand-Modellierung und skalierbare Starter-Kataloge
- **Fill-ins** · UX-Ideenparkplatz / Rechte-Inventar
- **Avoid** · Vollständigen Modellierer ohne ersten validierten Workflow

- **Nach Workflow-Test** · Lücken und kleinste Arbeitspakete definieren

---

<a name="kapitel-5"></a>

## 🔬 Asset-Research · Ausbau der bestehenden Owner-Ideen

**Vorschlag** **Freigabe offen** · Die Originalformulierungen und IDEA-IDs oben bleiben unverändert.

- **Asset Browser** · Import Wizard, typed Inspector, Reverse Dependencies, Thumbnail Cache und Reimport als nächste vertikale Slices; vorhandene Suche/Folder/Portal-Placement zuerst belegen.
- **Starter Asset Library** · Provenance, Lizenz, Source/Cook Hash, Kategorien, Texture Density und technische Akzeptanz dokumentieren; keine Downloads oder Rechtezusagen.
- **World-Modelling** · Prefabs/Cells/HLOD und Material Overrides mit bestehenden World-Objekten; keine zweite Geometry-Pipeline.
- **Material/Character** · Unterstützte MaterialX-/Animation-Cook-Profile anhand echter Engine-Contracts, nicht reine UI-Demos.

↳ [STU · Entscheidung · Starter-Katalog & Rechte-Inventar](../tasks/BASE.md#stu-93cf8dda)
Vorhandener Rechte-Inventar-Task und Owner-IDEA bleiben kanonisch.

↳ [ENG · P1 · AST-03 · Provenance-/Lizenz-Policy und Asset-Review-Vertrag entwerfen](../../engine/tasks/AST.md#eng-a2aaf172)
Engine-Lizenz-/Provenance-Policy als Vorschlag, nach Owner-Entscheidung.

↳ [STU · P1 · AST-09 · Asset Inspector, Dependency Viewer und Thumbnail-Cache ausbauen](../tasks/AST.md#stu-7e7de28b)
Content Browser mit echten Assets und Kosten ausbauen; bestehende Owner-Abnahme nicht ersetzen.

---

<a name="kapitel-6"></a>

## ✍️ Neue Idee erfassen

**ID / Titel:** …

**Problem / Nutzen:** …

**Hypothese / Authoring-Szenario:** …

**Betroffene API / benötigte Daten:** …

**Baseline / Aufwand:** …

**Abnahmekriterium:** …

**Freigabe:** ausstehend

### ✅ Vor dem Development

- [ ] Idee mit Nutzen, Aufwand und Prüfkriterium beschreiben
- [ ] Vorhandene Teilumsetzungen abgleichen
- [ ] Owner-Freigabe dokumentieren

---

<a name="kapitel-7"></a>

## 💡 PHY · Authoring-Ideen (Research)

- **Auto Collider** · Vorschlag primitive/convex/compound; Artist bestätigt und bearbeitet
- **Physics View** · Collision only, wireframe, contact normals, BVH, sweep/path und support anchors
- **Constraint Gizmos** · Hinge/Slider/Fixed anchors/limits und Preview
- **Profile Templates** · Character Capsule, prop, kinematic platform, trigger, surface material presets

Neue Features in bestehenden Views statt eigener neuer Workspace-Tabs; fortgeschrittene Destruction/Ragdoll/Cloth nur bei realem Consumer-Bedarf. UI-Spezifikation und Owner-Freigabe bleiben offen.

↳ [STU · P1 · PHY-10 · PHY-P10b · Physics Inspector, Collision Authoring und Debug Draw in vorhandene Views integrieren](../tasks/PHY.md#stu-f1c84b48)
Kanonische Studio-Implementierung, nicht als separate Ideen-Task duplizieren.

---

<a name="kapitel-8"></a>

## 💡 MOV · Studio Character Controller UX

**Vorschlag** · Neue Controller-Authoring-Funktionen innerhalb bestehender Character, Content, World und Diagnostics Views. Kein zusätzlicher nativer Tab als bereits umgesetzt markieren.

### 🎛️ Typisierte Komponenten zuerst

Controller Profile mit Slider/Toggle, Input Trigger, Ability Components, Curve Graph und echter Engine Simulation. Jump Height/Apex, Ground/Air curves, Dash/Slide/Wallrun/Mantle, Surface/Collision und Presentation Settings. Reimport/Undo/Redo und Profile Hash aus AST/MOV. Später optional beschränkter visueller Graph: Input→Intent→Condition→Operation→Physics→Transition→Event. Erst nach deterministischem typed Pilot entscheiden; keine universelle unbounded Scripting Engine.

↳ [STU · P1 · MOV-10 · MOV-P10a · Movement Inspector und Character Controller Profile Designer integrieren](../tasks/MOV.md#stu-8dd68d5a)
In bestehendem Character Workspace Profile auswählen/editieren: Ground/Air/Jump/Stance/Slide/Dash/Wallrun/Mantle, Surface/Physics-Links; typed Komponenten statt sofort universal graph. Live validation, atomic commit/undo/reload, read-only match profiles. Capsule und preview nutzen Engine Motor; keine eigene Studio-Simulation.

↳ [STU · P1 · MOV-10 · Input Mapping Editor, Deadzone-/Sensitivity-Preview und Context Diagnostics ergänzen](../tasks/MOV.md#stu-9d15007f)
Typisierte Action Assets bearbeiten (bindings, contexts, conflict detection, triggers, curves); live device preview und cm/360 unter definierten assumptions, raw/processed stick graph, profile validation. Bindings exportieren/importieren; keine Hardwaredaten erfinden. Preview nutzt gleiche runtime modifiers.

↳ [STU · P1 · MOV-10 · MOV-P10b · Movement Laboratory, Replay Timeline und Profile A/B in Diagnostics](../tasks/MOV.md#stu-cbbad4f3)
Gemeinsame headless fixtures und Dev Range routes konsumieren: trajectory/capsule/contact overlay, speed graph, input age, requested/pre/post velocity, support/ability reason, tick-step/pause/replay, profile A/B. Graph-Compiler nur Research nach typisierten Operationen. Keine Mockmetriken im Live Inspector.

---

<a name="kapitel-9"></a>

## 📚 Quellen & Belege

- [#125](https://github.com/YoungJibbit95/Novacore-Engine/pull/125)
- [#126](https://github.com/YoungJibbit95/Novacore-Engine/pull/126)
- [#135](https://github.com/YoungJibbit95/Nemisis/pull/135)
- [tools/world_editor/README.md](https://github.com/YoungJibbit95/Novacore-Engine/blob/main/tools/world_editor/README.md)

- [Asset Browser](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/assets/AssetBrowser.cpp)
- [Catalog Thumbnails](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/assets/CatalogThumbnails.cpp)
- [Asset Preview](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/assets/AssetPreview.cpp)
- [World Mesh Resources](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/assets/WorldMeshResources.cpp)
- [World editor build/contract paths](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/CMakeLists.txt)
- [Authored Collision](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/physics/authoring/AuthoredCollision.cpp)

---

<a name="kapitel-10"></a>

## 💡 NET · Architekturentscheidungen und Research

**Entscheidungsvorschläge aus Bereich 05.** Noch keine Owner-Freigabe oder Implementierung.

### 💡 Network Laboratory

**Entscheidung offen**

Native Diagnostics mit Network-/Command-/Snapshot-Timeline und Trace Export statt separatem Workspace.

↳ [STU · P1 · NET-11 · NET-P10b · Network Diagnostics und Command-/Baseline-Timeline in Studio](../tasks/NET.md#stu-7a762ebb)
NET-P10b · Network Diagnostics und Command-/Baseline-Timeline in Studio · In bestehendem Diagnostics Workspace Connection/packet/command/snapshot/ACK/age/replay/quality inspector und CSV/JSON Trace Viewer, echte Telemetry statt Mock. Bestehendes MOV Lab und PHY Debug Draw konsumieren.

- [ ] Vergleichskandidat und bestehende Technik erfasst
- [ ] Technische und Consumer-Abnahme dokumentiert
- [ ] Owner-Entscheidung, falls Gameplay/UX betroffen

### 💡 Gameplay-Pose-History Overlay

**Entscheidung offen**

Read-only Zeitvergleich und Fehlerzustände, gemeinsamer PHY/AST-Vertrag.

↳ [STU · P1 · NET-11 · Historical Gameplay-Pose-/Collision-Overlay im Character/Diagnostics Workspace](../tasks/NET.md#stu-ffeb98e5)
Historical Gameplay-Pose-/Collision-Overlay im Character/Diagnostics Workspace · Read-only history inspection mit previous/current/queried pose, tatsächlicher sample time, life, revision, valid/missing state. Keine separate Render-Collision-Engine; gemeinsame PHY Debug API.

- [ ] Vergleichskandidat und bestehende Technik erfasst
- [ ] Technische und Consumer-Abnahme dokumentiert
- [ ] Owner-Entscheidung, falls Gameplay/UX betroffen

**🔗 NET-Quellen · feste Audit-Revisionen**

- [tools/world_editor/workspaces/diagnostics/DiagnosticsWorkspace.cpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/workspaces/diagnostics/DiagnosticsWorkspace.cpp)
- [tools/world_editor/workspaces/character/CharacterWorkspace.cpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/workspaces/character/CharacterWorkspace.cpp)
- [tools/world_editor/workspaces/WorkspaceTabs.cpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/workspaces/WorkspaceTabs.cpp)
- [game/src/net/GameAppMatch.cpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/net/GameAppMatch.cpp)
- [game/include/nemisis/dev/DebugTarget.hpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/include/nemisis/dev/DebugTarget.hpp)

---

<a name="kapitel-11"></a>

## 💡 SRV · Ideen & noch offene Entscheidungen · 06.12.2026

**Research** **Owner-Freigabe offen**

Die Vorschläge sind keine neuen Owner-Zitate, keine Feature-Zusagen und keine erfundenen Termine. Bestehende Recovery Roadmap gilt: vollständiger Zwei-Client-Match zuerst.

---

### SRV-I11 · Server Inspector in Diagnostics

Vorhandene fünf integrierte Workspaces behalten; Unteransicht für validierte Profile, Server Lifecycle, Tick/Resource Graphen und read-only World.

- [ ] Kandidaten und messbare Kriterien festlegen
- [ ] Relevante Abhängigkeiten und Referenztests prüfen
- [ ] Entscheidung und Owner-Gate dokumentieren

↳ [STU · P1 · SRV-11 · SRV-P09c · Server Inspector und Local Host Launcher in Diagnostics integrieren](../tasks/SRV.md#stu-56530bf8)
Research/Pilot, keine freigegebene Production-Implementierung.

---

### SRV-I12 · Ein gemeinsames Server Laboratory

NET Network Lab, MOV Replay und PHY Debug Draw mit Match/Tick IDs verknüpfen; keine zweiten Simulationen. Pause/Step nur isoliert.

- [ ] Kandidaten und messbare Kriterien festlegen
- [ ] Relevante Abhängigkeiten und Referenztests prüfen
- [ ] Entscheidung und Owner-Gate dokumentieren

↳ [NEM · P1 · SRV-11 · SRV-P09a · Bestehende Headless Probes zu Server Load Harness erweitern](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/SRV.md#nem-8627b62d)
Research/Pilot, keine freigegebene Production-Implementierung.

↳ [ENG · P1 · SRV-11 · SRV-P09b · Autoritativen Headless Replay Runner und Checkpoint-Contract entwickeln](../../engine/tasks/SRV.md#eng-4d679af2)
Research/Pilot, keine freigegebene Production-Implementierung.

↳ [STU · P1 · SRV-11 · SRV-P09c · Server Inspector und Local Host Launcher in Diagnostics integrieren](../tasks/SRV.md#stu-56530bf8)
Research/Pilot, keine freigegebene Production-Implementierung.

---

### SRV-I13 · Fleet-/Production-Administration

Spätere getrennte authentifizierte Management-Schnittstelle; Studio zunächst lokale Tests. Keine ungeschützte Internet-RCON oder automatische Production-Mutation.

- [ ] Kandidaten und messbare Kriterien festlegen
- [ ] Relevante Abhängigkeiten und Referenztests prüfen
- [ ] Entscheidung und Owner-Gate dokumentieren

↳ [NEM · P1 · SRV-08 · SRV-P04e · Runtime-Failure-Klassifikation und begrenzte Management-Hooks integrieren](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/SRV.md#nem-9edfc2fb)
Research/Pilot, keine freigegebene Production-Implementierung.

↳ [NEM · P2 · SRV-10 · SRV-P10b · Fleet Controller, Ready Reserve und Rolling Update als Pilot evaluieren](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/SRV.md#nem-adf68b53)
Research/Pilot, keine freigegebene Production-Implementierung.

↳ [STU · P1 · SRV-11 · SRV-P09c · Server Inspector und Local Host Launcher in Diagnostics integrieren](../tasks/SRV.md#stu-56530bf8)
Research/Pilot, keine freigegebene Production-Implementierung.

**SRV Keywords:** `dedicated-server` · `SRV` · `fixed-tick` · `headless` · `match-lifecycle` · `deployment` · `QA`

---

<a name="kapitel-12"></a>

## 💡 ANM · Ideen & offene Entscheidungen · 06.12.2026

**Research** **Owner-Freigabe offen**

Vorschläge aus Audit, keine neuen Owner-Zitate, Feature-Zusagen oder Termine.

---

### ANM-I10 · Character Rig Designer

Links hierarchy/role, zentral constraints/contact viewport, rechts limits/target/residual, unten timeline. Bestehende Tabs erhalten.

- [ ] Kandidaten und messbare Kriterien festlegen
- [ ] Asset-/Consumer-Abhängigkeiten prüfen
- [ ] Entscheidung und visuelle/technische Abnahme dokumentieren

↳ [STU · P1 · ANM-10 · ANM-P10a · Character Rig Designer mit semantischen Joints und Constraints erweitern](../tasks/ANM.md#stu-b0b70845)
Research/Pilot oder noch nicht abgenommene Implementierung.

↳ [STU · P1 · ANM-10 · ANM-P10b · Persistente Pose Library, Clip Timeline und Sync-/Event-Marker authoren](../tasks/ANM.md#stu-068e3554)
Research/Pilot oder noch nicht abgenommene Implementierung.

---

### ANM-I11 · Animation Graph und Retargeting

Typed graph & blend-space editor, source/target preview; runtime shared compiler, offline cook.

- [ ] Kandidaten und messbare Kriterien festlegen
- [ ] Asset-/Consumer-Abhängigkeiten prüfen
- [ ] Entscheidung und visuelle/technische Abnahme dokumentieren

↳ [STU · P1 · ANM-10 · ANM-P10d · Animation Graph, Blend Space und Retarget Preview in bestehenden Views integrieren](../tasks/ANM.md#stu-2dd18a4b)
Research/Pilot oder noch nicht abgenommene Implementierung.

↳ [ENG · P1 · ANM-10 · ANM-P10c · Offline Retargeting Map und Reference-Pose-Transfer entwickeln](../../engine/tasks/ANM.md#eng-b52d4ecf)
Research/Pilot oder noch nicht abgenommene Implementierung.

---

### ANM-I12 · Animation Diagnostics

Per-stage timings, actual phase, palette/IK/LOD/weight/normal debug; gemeinsame PHY/MOV/NET overlays.

- [ ] Kandidaten und messbare Kriterien festlegen
- [ ] Asset-/Consumer-Abhängigkeiten prüfen
- [ ] Entscheidung und visuelle/technische Abnahme dokumentieren

↳ [STU · P1 · ANM-10 · ANM-P10e · Gemeinsame Pose-, Skinning- und IK-Diagnostics im Character Workspace](../tasks/ANM.md#stu-8a2346e1)
Research/Pilot oder noch nicht abgenommene Implementierung.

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

## 💡 GPL · Forschungs- und Designentscheidungen

Alle Punkte sind Vorschläge, keine Owner-Freigabe. Keine Änderung der bestehenden Spielbalance ohne ausdrückliche Entscheidung.

### 💡 GPL-I-STU-01 · Unreal-artiger Gameplay Designer

**Idee · ungeprüft**

Bestehende Character-/Content-/World-/Diagnostics-Workspaces erweitern; typisierte Panels und echte Preview statt neue Shell.

- [ ] Konkretes Ziel und Scope mit Owner bestätigen
- [ ] Baseline und vorhandene Verträge prüfen
- [ ] Erst nach Entscheidung und bestandenen Gates implementieren

↳ [STU · P1 · GPL-10 · GPL-P10a · Character Archetype und Attribute/Effect Inspector integrieren](../tasks/GPL.md#stu-a0a94a52)
GPL-T16/T17/T28; keine zweite Preview-Simulation.

↳ [STU · P1 · GPL-10 · GPL-P10b · Ability Designer mit Conditions, Timing und Action Diagnostics integrieren](../tasks/GPL.md#stu-ca8f764d)
GPL-T18/T19/T20/T28; tatsächlicher Consumer-Roundtrip.

### 💡 GPL-I-STU-02 · Interaction/Scenario Authoring

**Idee · ungeprüft**

Gültige Archetype/Interaction References mit Query-/Event-Diagnostics; tatsächliche Game-/Headless-Consumer.

- [ ] Konkretes Ziel und Scope mit Owner bestätigen
- [ ] Baseline und vorhandene Verträge prüfen
- [ ] Erst nach Entscheidung und bestandenen Gates implementieren

↳ [STU · P1 · GPL-10 · GPL-P10d · Interaction- und Scenario-Authoring in World/Diagnostics integrieren](../tasks/GPL.md#stu-63211079)
GPL-T21/T22/T23/T28; keine ungestützten Marker als spielbar ausgeben.

### 💡 GPL-I-STU-03 · Equipment Inspector

**Idee · ungeprüft**

Kompatibilität, DefinitionRevision, Owner/Instance und effective metrics aus gleicher Runtime.

- [ ] Konkretes Ziel und Scope mit Owner bestätigen
- [ ] Baseline und vorhandene Verträge prüfen
- [ ] Erst nach Entscheidung und bestandenen Gates implementieren

↳ [STU · P1 · GPL-10 · GPL-P10c · Inventory- und Equipment-Kompatibilitäts-Inspector entwickeln](../tasks/GPL.md#stu-470800c5)
GPL-T06/T07/T08/T09/T28; kompatible Daten werden real konsumiert.

### 💡 GPL-I-STU-04 · Visueller Graph später

**Idee · ungeprüft**

Erst nach runtime contracts und Consumer-Gates; bounded Nodes, validierte Ports/Authority.

- [ ] Konkretes Ziel und Scope mit Owner bestätigen
- [ ] Baseline und vorhandene Verträge prüfen
- [ ] Erst nach Entscheidung und bestandenen Gates implementieren

↳ [ENG · P2 · GPL-11 · GPL-P10e · Begrenzten typisierten Gameplay Graph Compiler als Pilot evaluieren](../../engine/tasks/GPL.md#eng-1350beb2)
GPL-T18/T20/T28/T29; erst nach stabilen Runtime-Verträgen; kein universelles Scripting auf Vorrat.

↳ [STU · P1 · GPL-12 · GPL-P10f · Studio-to-Game-to-Server Gameplay Roundtrip abnehmen](../tasks/GPL.md#stu-500f11ea)
GPL-T28; keine Behauptung eines bestandenen nativen Tests ohne Ausführung.

**GPL Keywords:** `gameplay` · `GPL` · `character` · `abilities` · `attributes` · `effects` · `inventory` · `interaction` · `authority` · `studio` · `QA`

---

<a name="kapitel-15"></a>

## 💡 CORE Studio UX · Runtime- und Authoring-Diagnostics

**Vorschläge:** World Selector und Query Builder, Typ-/Property-Inspector, Active/Candidate-Schemaansicht, Memory-Domain- und Job-Timeline, System Graph mit Konfliktbegründung. Bestehende fünf Views bleiben erhalten. Visualisierung echter recorded/live Daten, keine Mock-Werte als Laufzeitmessung. Read-only Runtime vs kontrollierte Authoring-/Preview-Edits trennen; keine beliebige autoritative Mutation.

↳ [STU · P1 · CORE-10 · CORE-P10d · Entity Browser, Query Builder und Component Inspector in Studio integrieren](../tasks/CORE.md#stu-ae3351ba)
CORE-T02/T09/T12/T31/T32/T33; native Studio-/Owner-Abnahme separat.

↳ [STU · P1 · CORE-10 · CORE-P10e · Memory Inspector, Job Timeline und System Graph in Diagnostics integrieren](../tasks/CORE.md#stu-5efcc7e3)
CORE-T18/T20/T21/T22/T34; native Layout/HiDPI und Telemetry-Overhead separat abnehmen.

↳ [STU · P1 · CORE-10 · CORE-P10f · Config Candidate, Schema Errors und sichere Revisionsvorschau im Studio zeigen](../tasks/CORE.md#stu-4ab9caa9)
CORE-T24/T25/T29/T30/T31/T32; aktiver gültiger Stand bleibt sichtbar, Fehler nachvollziehbar.

- [ ] Backend-neutrale UI und zwei Preview Worlds geprüft
- [ ] Native HiDPI/Focus/Undo/Redo und Save/Reopen geprüft
- [ ] Gemeinsamer Studio-to-Game-to-Server-Consumer nachgewiesen

**CORE Keywords:** `CORE` · `studio` · `inspector` · `schema` · `diagnostics`

---

**🏷️ Keywords:** `Novacore Studio` · `studio` · `ideas` · `owner` · `ux`

---

<a name="kapitel-16"></a>

## 💡 WLD · Ideen & Evaluation

**Evaluation · keine Produktfreigabe**

Vorhandene Owner-Ideen und ihr Originalwortlaut bleiben unverändert. Neue Vorschläge sind keine bereits beschlossenen Features.

- **Parametric construction** · Workplanes/floors, rooms, stairs, ramps, door openings and prefab arrays.
- **World outliner / layers** · Hierarchies and virtualized selection, protected refs and explicit runtime state.
- **Terrain / foliage painter** · Small verified tile fixture, masks/seed/preview, actual physics and cooker.
- **Cell/Cook inspector** · Real residency / budget / manifest / candidate errors.
- **Preview Snapshot** · Validated isolated map copy, no canonical source overwrite.

- [ ] Repräsentatives Fixture und Referenzstand festlegen
- [ ] Messdaten und Qualitätsvergleich erfassen
- [ ] Owner-/Architekturentscheidung dokumentieren

↳ [STU · P1 · WLD-10 · WLD-P04i · Construction-, Workplane- und Prefab-Tools in World Studio erweitern](../tasks/WLD.md#stu-1489773a)
WLD-T11/T31/T34; kein rein kosmetischer Construction Tool-Ersatz.

↳ [STU · P1 · WLD-10 · WLD-P08f · Terrain- und Foliage-Authoring als kleine validierte Slices integrieren](../tasks/WLD.md#stu-7146148c)
WLD-T29–31/T34; kein vollständiger Landschaftseditor ohne Runtime-Consumer.

↳ [STU · P0 · WLD-10 · WLD-P10a · Abgestufte World Validation und Preview Snapshot Playtest bereitstellen](../tasks/WLD.md#stu-1bc03887)
WLD-T13/T16/T34; vorhandene #128- und native roundtrip tasks nicht ersetzen.

---

<a name="kapitel-17"></a>

## 🎧 AUD · Ideenparkplatz & Technologie-Evaluation

**Geplant** **Audit 06.12.2026**

> **💡 Evaluation statt Feature-Zusage**
>
> Diese Ideen stammen aus der Fachanalyse und sind keine neuen Owner-Freigaben. Bevorzugte Kandidaten: miniaudio, optional Steam Audio; OpenAL Soft/Opus je nach Scope. Lizenznachweise prüfen: miniaudio Public Domain/MIT-0-Option, Steam Audio Apache 2.0, OpenAL Soft LGPL 2 oder später; exakte gepinnte Lizenz und Datenrechte sind offen.

---

### AUD-I09 · Audio Event Designer

**Evaluation offen**

Kleine typisierte SoundEvent Graphs mit Surface switch, Variants und Intensity; keine zweite Gameplay-Scripting-Runtime.

- [ ] Scope und konkrete Referenz definieren
- [ ] Vergleich, Kosten und Rechte prüfen
- [ ] Entscheidung und Abnahme belegen

↳ [STU · P1 · AUD-11 · AUD-P10b · Sound Event Designer und Surface-/Action-Mapping authoren](../tasks/AUD.md#stu-0c25fcd6)
AUD-T23, T25, T35: authoring-to-runtime Parität.

---

### AUD-I10 · Acoustic Preview und Bake

**Evaluation offen**

World Emitter/Room/Portal und tatsächlicher Listener Preview; optionale Bake Tools erst nach SDK-Pilot.

- [ ] Scope und konkrete Referenz definieren
- [ ] Vergleich, Kosten und Rechte prüfen
- [ ] Entscheidung und Abnahme belegen

↳ [STU · P1 · AUD-11 · AUD-P10d · Acoustic Region-, Emitter- und Room-Authoring in World Workspace integrieren](../tasks/AUD.md#stu-b3a7c3d8)
AUD-T26–28, T35: World-/Audio-Revisionen konsistent, kein eigener Studio-Acoustic-Solver.

---

### AUD-I11 · Vollständiger Audio Workspace

**Evaluation offen**

Erst vorhandene Content/World/Diagnostics-Views ausbauen; später UX-Entscheidung für eigene Ansicht.

- [ ] Scope und konkrete Referenz definieren
- [ ] Vergleich, Kosten und Rechte prüfen
- [ ] Entscheidung und Abnahme belegen

↳ [STU · P1 · AUD-11 · AUD-P10a · Sound Browser und Waveform Preview in bestehenden Content-Bereich integrieren](../tasks/AUD.md#stu-402cb1ef)
AUD-T29–30, T35: kein unabhängiger Studio-only Decoder oder Mixer.

↳ [STU · P1 · AUD-11 · AUD-P10c · Mixer-, Attenuation- und Voice-Inspector in Studio integrieren](../tasks/AUD.md#stu-9861331c)
AUD-T18–20, T32–35: tatsächliche Daten, keine dekorativen fiktiven Live-Werte.

↳ [STU · P1 · AUD-11 · AUD-P10e · Audio Diagnostics in bestehende Trace-/Memory-Ansichten einbinden](../tasks/AUD.md#stu-cabfb3db)
AUD-T34–35: Diagnostics bis zur zuständigen Runtime-Phase nachvollziehbar.

### Quellen & Keywords (AUD)

[`vcpkg.json`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/vcpkg.json) · [`docs/integrations/README.md`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/docs/integrations/README.md) · [miniaudio Manual](https://miniaud.io/docs/manual/) · [Steam Audio C API](https://valvesoftware.github.io/steam-audio/doc/capi/) · [OpenAL Soft](https://github.com/kcat/openal-soft) · [Opus](https://opus-codec.org/)

Keywords: AUD, Audio Engine, Events, Sample Clock, Voice Lifetime, Surface Audio, Spatialization, HRTF, Acoustics, Mixer, Studio.

---

<a name="kapitel-18"></a>

## 💡 STU · Evaluationskandidaten und Owner-Entscheidungen · Novacore Studio

Keine neuen Features ohne fachliche Freigabe als beschlossen ausgeben. Vorhandene Owner-Ideen und Referenz-Views bleiben unverändert.

---

### Gemeinsame native Studio UI

**Evaluation offen**

Dear ImGui behalten und Studio Components entwickeln; Qt oder ein anderes Desktop-Framework nur bei belegtem Bedarf (Accessibility/Multiwindow/Text), Lizenz und Aufwand separat.

↳ [STU · P1 · STU-03 · STU-P03c · Studio Component Library und konsistente Design Tokens auf ImGui aufbauen](../tasks/STU.md#stu-3e298029)
STU-T13–19, T25: konsistente bedienbare Komponenten, keine Mock Controls als Runtime Feature.

- [ ] Fachliche Abhängigkeiten und begrenzten Slice festlegen
- [ ] Tatsächlichen Consumer / Benchmark / Fehlerszenarien prüfen
- [ ] Owner-Entscheidung und nachgewiesenen Umfang dokumentieren

---

### Mehrere unabhängige Viewports

**Evaluation offen**

Ein Offscreen Target zuerst. 2/4 views, dirty rendering und memory budgets messen; keine Vollauflösungs-Mehrfachviews ohne Bedarf.

↳ [STU · P2 · STU-04 · STU-P04g · Mehrere Viewports und Dirty Rendering als begrenzten Pilot evaluieren](../tasks/STU.md#stu-93f3fe4f)
STU-T24, T36: messbarer Nutzen und budgetierte Viewports; keine Produktivzusage vor Benchmark.

- [ ] Fachliche Abhängigkeiten und begrenzten Slice festlegen
- [ ] Tatsächlichen Consumer / Benchmark / Fehlerszenarien prüfen
- [ ] Owner-Entscheidung und nachgewiesenen Umfang dokumentieren

---

### Parametric Material vor Shader Graph

**Evaluation offen**

Gültige PBR Parameter und actual shader consumer zuerst. Begrenzter typisierter Shader-Graph erst nach compile/reflection/variant/last-known-good gate.

↳ [STU · P2 · STU-09 · STU-P08c · Begrenzten Material-/Shader-Graph als Research-Consumer authoren](../tasks/STU.md#stu-965926c3)
STU-T29–30: evaluierter Slice ohne produktive Zusage eines universellen Graphs.

- [ ] Fachliche Abhängigkeiten und begrenzten Slice festlegen
- [ ] Tatsächlichen Consumer / Benchmark / Fehlerszenarien prüfen
- [ ] Owner-Entscheidung und nachgewiesenen Umfang dokumentieren

---

### Vollständiger Character-Workflow

**Evaluation offen**

Drag/Drop/Toggles für echte Motor-/Rig-/Ability-/Equipment-Definitionen; keine eigenen UI-only Movement-Werte.

↳ [STU · P1 · STU-07 · STU-P06a · Character-Archetype-Assembly als gemeinsames Document und Editor Workflow integrieren](../tasks/STU.md#stu-4395fa67)
STU-T26, T31, T36: echtes zusammengesetztes Character-Archetype-Asset; kein zweiter Character Motor.

- [ ] Fachliche Abhängigkeiten und begrenzten Slice festlegen
- [ ] Tatsächlichen Consumer / Benchmark / Fehlerszenarien prüfen
- [ ] Owner-Entscheidung und nachgewiesenen Umfang dokumentieren

---

### UI & Menu Editor

**Evaluation offen**

RmlUi/FreeType Game UI und Dear ImGui Studio getrennt; echte Game Actions und Preview Consumer. Weitere Workspaces erst nach Scope/Owner-Gate.

↳ [STU · P2 · STU-09 · STU-P08e · UI Document Preview und typed RML/RCSS Authoring als Game-Consumer entwickeln](../tasks/STU.md#stu-706e3e52)
STU-T32, T36: ein reales UI-Dokument in Studio und Game, getrennte UI Frameworks.

- [ ] Fachliche Abhängigkeiten und begrenzten Slice festlegen
- [ ] Tatsächlichen Consumer / Benchmark / Fehlerszenarien prüfen
- [ ] Owner-Entscheidung und nachgewiesenen Umfang dokumentieren

---

### Embedded Play-In-Editor

**Evaluation offen**

Externer reproduzierbarer Playtest zuerst, dann isolierte Preview Worlds. Kein voll eingebetteter autoritativer Match vor Lifecycle/World-Isolation.

↳ [STU · P1 · STU-04 · STU-P04f · Isolierte Preview Worlds und gemeinsame Simulation-Lifecycle etablieren](../tasks/STU.md#stu-95292489)
STU-T14, T24, T27, T31, T36: echte gemeinsame Runtime in isolierter Preview, kein voll eingebetteter Match vor Freigabe.

- [ ] Fachliche Abhängigkeiten und begrenzten Slice festlegen
- [ ] Tatsächlichen Consumer / Benchmark / Fehlerszenarien prüfen
- [ ] Owner-Entscheidung und nachgewiesenen Umfang dokumentieren

---

### Dynamische Editor Plugins

**Evaluation offen**

Statische Extension Registry zuerst; ABI, trust, versioning und lifetime als spätere Entscheidung. Kein Marketplace beschlossen.

↳ [STU · P1 · STU-11 · STU-P10c · Statisch registrierte Editor Extensions für Projekt- und Fachadapter entwickeln](../tasks/STU.md#stu-38610f2a)
STU-T04–05, T14, T36: Projektadapter modular, bestehende Source- und Consumer-Semantik erhalten.

- [ ] Fachliche Abhängigkeiten und begrenzten Slice festlegen
- [ ] Tatsächlichen Consumer / Benchmark / Fehlerszenarien prüfen
- [ ] Owner-Entscheidung und nachgewiesenen Umfang dokumentieren

---

### Agent CLI / Nexus Reports

**Evaluation offen**

Read-only Validierung, explizite writes, versionierte JSON reports und Source Hash; keine automatische Nexus/Git-Synchronisation.

↳ [STU · P1 · STU-11 · STU-P10d · Agent-freundliche CLI- und Validation-Schnittstellen aus gemeinsamen Services bereitstellen](../tasks/STU.md#stu-7f6e914f)
STU-T04, T07–08, T28–35: identische Validierung in CLI/UI, keine automatische Nexus- oder Git-Schreibaktion.

- [ ] Fachliche Abhängigkeiten und begrenzten Slice festlegen
- [ ] Tatsächlichen Consumer / Benchmark / Fehlerszenarien prüfen
- [ ] Owner-Entscheidung und nachgewiesenen Umfang dokumentieren

### 🔗 Quellen und Keywords · STU

Fachanalyse 06.12.2026 · Engine `b1d639714f68d0d472e1cf8e9c56786522a390ef` · Game `2abcee7e51987c221c7bb60c9b6f2874d54ce116` · beide Game/UI-Pins `4957f2de14a10a8a49c74bc18d77e3904e5375bf`. Dokumentation 07.12.2026.

[`tools/world_editor/CMakeLists.txt`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/CMakeLists.txt) · [`tools/world_editor/app/EditorApplication.cpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/app/EditorApplication.cpp) · [`tools/world_editor/document/EditorSession.hpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/document/EditorSession.hpp) · [`tools/world_editor/document/WorldFile.cpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/document/WorldFile.cpp) · [`tools/world_editor/ui/studio/StudioUi.cpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/ui/studio/StudioUi.cpp) · [`tools/world_editor/ui/studio/StudioDrawData.cpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/ui/studio/StudioDrawData.cpp) · [`tools/world_editor/ui/studio/ImGui.cmake`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/ui/studio/ImGui.cmake) · [`tools/world_editor/workspaces/StudioWorkspace.hpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/workspaces/StudioWorkspace.hpp) · [`tools/studio/Run-StudioValidation.py`](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/tools/studio/Run-StudioValidation.py) · [`docs/NOVACORE_STUDIO_LAUNCHER.md`](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/docs/NOVACORE_STUDIO_LAUNCHER.md) · [`docs/ui/UI_ROADMAP.md`](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/docs/ui/UI_ROADMAP.md) · [Native CI](https://github.com/YoungJibbit95/Nemisis/actions/runs/47352905858/job/145109749214)

Keywords: STU, Studio, Editor, Document, Transactions, ImGui, Preview, RmlUi, Runtime Roundtrip, Native QA.
