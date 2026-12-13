# 🛠️ Studio-Roadmap

[Gemeinsame Integration](../../README.md) · [NovaCore Engine](../../engine/README.md) · [Nemisis](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/README.md) · [NovaCore Studio](../README.md)

Nexus-Export vom 12. Dezember 2026 · [Aktueller Abgleich](../../README.md)

Datierte Messwerte und Fortschrittsanzeigen gelten für den jeweiligen Quellstand. Die verlinkten Aufgaben enthalten die Voraussetzungen und Abnahmekriterien.

<!-- Nexus note 598d0fcd-5f86-5b3b-9ccb-23ce08bb3936 · 2026-12-07T09:36:04.950Z -->

- [🧭 Roadmap](#kapitel-1)
- [🛠️ Die zehn Workspaces](#kapitel-2)
- [📦 AST-09 · Content-Workflow in vorhandenen Workspaces](#kapitel-3)
- [✅ Owner- und Design-Abnahme](#kapitel-4)
- [🔀 Abhängigkeiten & Querverweise](#kapitel-5)
- [🧱 PHY · Studio Consumer-Roadmap](#kapitel-6)
- [🧭 MOV · Roadmap & native Arbeitspakete](#kapitel-7)
- [📚 Quellen & Belege](#kapitel-8)
- [🧭 NET · Roadmap / native Arbeitspakete](#kapitel-9)
- [🧭 SRV · Roadmap / Development Packages (06.12.2026)](#kapitel-10)
- [🧭 ANM · Advanced Animation & Rigging Roadmap · 06.12.2026](#kapitel-11)
- [🎮 Bereich 08 · Advanced Gameplay Framework](#kapitel-12)
- [🧭 GPL-00–12 · Entwicklungsreihenfolge](#kapitel-13)
- [🔗 Bereits vorhandene Aufgaben (erweitert, nicht ersetzt)](#kapitel-14)
- [🧭 CORE-00 bis CORE-12 · Entwicklungsroadmap](#kapitel-15)
- [🧭 WLD-00–12 · World & Level Roadmap](#kapitel-16)
- [🎧 AUD · Roadmap & Agent-Packages](#kapitel-17)
- [🧭 STU · Roadmap und Agent-Packages · Novacore Studio](#kapitel-18)

> **🛠️ Fachanalyse 12 · STU ergänzt**
>
> 12/14 Fachbereiche analysiert und dokumentiert; kein Engine-Fertigstellungsgrad. Neuer STU-Abschnitt weiter unten. 45 neue native Tasks offen. Frühere Fachwidgets bleiben historische Momentaufnahmen.

> **🎧 Fachanalyse 11 · AUD ergänzt**
>
> 11/14 Fachbereiche analysiert und dokumentiert; kein Engine-Fertigstellungsgrad. Neuer AUD-Abschnitt weiter unten. 52 neue native Tasks offen; frühere Fachwidgets bleiben historische Momentaufnahmen.

> **🗺️ Fachanalyse 10 · WLD ergänzt**
>
> 10/14 Fachbereiche analysiert und dokumentiert; kein Engine-Fertigstellungsgrad. WLD-Abschnitt in dieser Note weiter unten. Alle neuen Tasks offen; frühere Fachwidgets bleiben historische Momentaufnahmen.

**Von fünf integrierten Views zu zehn produktionsnahen Workspaces** · Stand **5. Dezember 2026**

- **Native Workspaces** · 5
- **Weitere Authoring-Ziele** · 5
- **Verknüpfte Roadmap-Aufgaben** · 2

**Native Basis**  **Authoring-Ziele**  **Owner-Abnahme offen**

> **Zehn Views, reale Daten**
>
> Die fünf integrierten Views werden weiter abgenommen. Die übrigen fünf Referenzen benötigen je einen produktionsnahen Ablauf mit gespeicherten Projektdaten.

> **🌐 Fachanalyse 05 · NET jetzt dokumentiert**
>
> Neuer NET-Abschnitt weiter unten. 5 von 14 Bereichen analysiert und dokumentiert; kein Engine-Fertigstellungsgrad. Frühere RND-/AST-/PHY-/MOV-Statuswidgets sind historische Momentaufnahmen. Alle neuen NET-Aufgaben sind offen.

> **🖥️ Fachanalyse 06 · SRV ergänzt**
>
> Neuer SRV-Abschnitt weiter unten. 6/14 Fachbereiche dokumentiert. Alle neuen Tasks offen; ältere RND/AST/PHY/MOV/NET-Widgets sind historische Momentaufnahmen.

> **🦴 Fachanalyse 07 · ANM ergänzt**
>
> Neuer ANM-Abschnitt weiter unten. 7/14 Fachbereiche dokumentiert; neue Aufgaben offen. Frühere RND/AST/PHY/MOV/NET/SRV-Widgets sind historische Momentaufnahmen.

> **🎮 Fachanalyse 08 · GPL ergänzt**
>
> 8/14 Fachbereiche analysiert und dokumentiert. Kein Engine-Fertigstellungsgrad. Neuer GPL-Abschnitt weiter unten; alle neuen Aufgaben offen. Frühere Fachwidgets bleiben historische Momentaufnahmen.

> **🧩 Fachanalyse 09 · CORE ergänzt**
>
> 9/14 Fachbereiche analysiert und dokumentiert; kein Engine-Fertigstellungsgrad. Neuer CORE-Abschnitt in dieser Note weiter unten. Alle neuen Tasks offen, bisherige Fachwidgets bleiben historische Momentaufnahmen. CORE ist gemeinsamer ECS-/Job-/Memory-/Lifecycle-Unterbau.

---

<a name="kapitel-1"></a>

## 🧭 Roadmap

- **S0** · Shell / native Owner- & HiDPI-Abnahme
- **S1** · World Multi-Selection
- **S2** · Content-Browser Workflow
- **S3** · Grip/Collision Consumer
- **S4** · Modellierung / Startbibliothek
- **S5** · Fünf Authoring-Views

### 🖥️ S0 · Native Basis

**S0** · Fünf integrierte Workspaces sauber abnehmen und die aktuelle Consumer-Revision sichern.

### 🗺️ S1 · World Multi-Selection

**S1** · World: geordnete Mehrfachauswahl mit genau einem Undo-Schritt; Save/Reopen und Laufzeit-Kollision erhalten.

↳ [STU · P1 · World: geordnete Multi-Selection mit Gruppen-Undo](../tasks/BASE.md#stu-abaf3bf8)
Aktiver Roadmap-Schritt: deterministische Auswahlreihenfolge und ein gemeinsamer Undo-/Redo-Transaction. Abbruch unverändert, stabile IDs, Save/Reopen und Consumer belegen. Bestehende History/Transform-Contracts erhalten.

### 🗂️ S2–S4 · Katalog, Grip und Modellierung

**S2** · Content Browser: bestehende Suche/Folder/Thumbnails/Placement gegen den Owner-Plan testen; beobachtete Lücken priorisieren.

**S3** · Grip/Collision: Engine #128 mit realen A1-Rig-, Weapon- und Map-Assets am exakten Consumer validieren.

**S4** · Modellierungsbereich / Startbibliothek nach Freigabe aus der vorhandenen Room/Door-/Katalogbasis entwickeln.

---

<a name="kapitel-2"></a>

## 🛠️ Die zehn Workspaces

### 🎛️ Fünf integrierte Workspaces

**Basis vorhanden**

- **World / Map** · Native Basis; Auswahl, Transform, Mehrfachauswahl, Undo, Save/Reopen, Play Map
- **Character** · Realer A1/GLB, Gelenkpose, Bind-Pose-Reset, Sockets und lesbarer Inspector
- **Skeleton & Animation** · Joint wählen, realen Clip scrubben, Pose/Playback/Cancel verifizieren
- **Engine Diagnostics** · Realen CPU/GPU-Verlauf mit Einheiten und fehlenden Messwerten korrekt darstellen
- **Content Browser** · Nysa-Instrument/Portal über Name, Ordner und Bild finden; Drag/Cancel/Undo

### 💡 Fünf weitere Referenz-Views

**Designziel**

- **Rigging & Attachment** · Grip-/Socket-/Offset-Profil an echter Pose speichern und im Consumer wiederverwenden
- **First Person** · Kamera-/Hand-/Waffen-Authoring mit realem FP-Rig; gespeicherte Daten im Spiel
- **Materials & Lighting** · Asset und Materialparameter vor/nach Änderung am selben Objekt vergleichen
- **Gameplay Studio** · Ein begrenzter Gameplay-Datenablauf speichern, laden und im Spiel prüfen
- **UI & Menu** · Einen nativen UI-Entwurf als reale Projektdaten speichern und im Spiel prüfen

**S5** · Fünf weitere Referenz-Views jeweils über einen real gespeicherten, reproduzierbaren Ablauf statt reinem UI-Mockup.

↳ [STU · P2 · Fünf weitere Referenz-Views spezifizieren](../tasks/BASE.md#stu-98b9333c)
Rigging/Attachment, First Person, Materials/Lighting, Gameplay Studio und UI/Menu je einen speicherbaren Authoring-Workflow definieren. Vorhandene Grip-/Preview-Teile berücksichtigen. Keine fünf Mockups als Umsetzung.

Vorhandene Teilfunktionen (z.B. #128) nicht mit kompletten Workspaces verwechseln. Die einzelnen Designvorlagen waren nicht im Export.

---

<a name="kapitel-3"></a>

## 📦 AST-09 · Content-Workflow in vorhandenen Workspaces

- **Content** · Echten Source-Import, Profile, Preview/Validation und atomic Register vorbereiten.
- **World** · Geometry/Material Overrides, Collider/Surface, Prefab/Cell Roundtrip.
- **Character / Materials** · Asset-Typ-Inspektoren, Skeleton/Clip, Texture/Mip und Material/Shader-Verträge.
- **Diagnostics** · Tatsächliche Cook-/Cache-/Read-/Decode-/Residency-/VRAM-Metriken; gemeinsames RND-08.
- **Review** · Native HiDPI, Cancel/Undo, Fehlerzustände und Save/Open/Play Map.

Keine elfte Workspace-Shell, kein paralleler Browser. Bestehende Owner-Ideen, zehn Referenz-Views und ihre ursprünglichen Gates bleiben unverändert.

↳ [STU · P1 · AST-09 · Content Import Wizard und transaktionalen Reimport integrieren](../tasks/AST.md#stu-c12af618)
AST-09 · Import und Reimport, keine neue C++-Sonderlösung pro Asset.

↳ [STU · P1 · AST-09 · Asset Inspector, Dependency Viewer und Thumbnail-Cache ausbauen](../tasks/AST.md#stu-7e7de28b)
AST-09 · Asset Inspector, Preview und Dependency Viewer.

↳ [ENG · P1 · AST-09 · Prefab-, World-Cell- und HLOD-Cook-Pilot vorbereiten](../../engine/tasks/AST.md#eng-ff12cd85)
Engine Prefab/Cell/HLOD-Pilot mit World Consumer.

↳ [STU · P2 · RND-08 · Renderer-Diagnostik und Authoring in bestehende Studio-Views integrieren](../tasks/RND.md#stu-e064ae8e)
RND-08 bleibt Renderer-Diagnostics/Authoring-Task; AST nutzt denselben Vertrag.

---

<a name="kapitel-4"></a>

## ✅ Owner- und Design-Abnahme

- **Verknüpfte Roadmap-Aufgaben abgeschlossen (0/2)** · 0 %

*Momentaufnahme der verknüpften Tasks; kein Gesamtfortschritt. Bei Statusänderungen abgleichen.*

- [ ] Die fünf integrierten Views an realen Daten prüfen
- [ ] Fünf weitere Authoring-Szenarien mit Owner abstimmen
- [ ] Jede neue View speichert wiederverwendbare Projektdaten

---

<a name="kapitel-5"></a>

## 🔀 Abhängigkeiten & Querverweise

- **Pin-Register abgleichen → #128 Consumer-Gate** · vor Validierung
- **#128 Consumer-Gate → Produktionspin nach Freigabe** · nach Abnahme
- **5 native Workspaces → Owner / HiDPI-Gate** · native Abnahme
- **5 weitere Authoring-Views → 5 weitere Authoring-Views** · spezifizieren
- **Portal · Drag/Cancel/Undo → IDEA · Asset Browser** · beobachtete Lücken
- **Portal · Drag/Cancel/Undo → IDEA · Starter Asset Library** · Katalog-Basis
- **World · Multi-Selection → IDEA · Trennwand-Modellierung** · History-Contract
- **#128 · Grip-Offset → #128 Consumer-Gate** · Gate
- **#128 · Box-Kollision → #128 Consumer-Gate** · Gate
- **🎮 Nemisis → #128 · Box-Kollision** · Runtime-Abgleich
- **⚙️ NovaCore Engine → Texturen / Shading / Skybox** · Render-Contract

---

<a name="kapitel-6"></a>

## 🧱 PHY · Studio Consumer-Roadmap

- **Bestehendes #128-Gate** · Box-Proxies und Consumer-Pin abnehmen
- **PHY-02/03/07** · Shape, Query, Surface/Layer Contracts stabilisieren
- **PHY-04/05/06** · CharacterProfile, supports, joints und physics preview APIs
- **PHY-10** · Bestehende World/Character/Diagnostics-Views erweitern; AST-Cook/Undo/Redo/Save/Open
- **PHY-11** · Studio → Nemisis → server-only collision roundtrip, native Owner/HiDPI separat

↳ [STU · P0 · #128 Mesh-Box-Kollision am Kandidaten prüfen](../tasks/BASE.md#stu-a7d8fd76)
Gemeinsame kanonische Aufgabe · vorhandenen Status und zugehörige Abnahmekriterien erhalten.

↳ [STU · P1 · PHY-10 · PHY-P10b · Physics Inspector, Collision Authoring und Debug Draw in vorhandene Views integrieren](../tasks/PHY.md#stu-f1c84b48)
Bestehende World/Character/Diagnostics/Content-Views erweitern: Collider/Compound/Convex/Mesh, Surface Types, Query Matrix, trigger/joint inspector, Capsule Profiles/clearance, support/step/sweep/normal/penetration overlays, native serialisierte edits/undo, real engine physics preview. Generische PhysicsDebugDraw extrahiert Daten, Renderer visualisiert ohne Vulkan-Abhängigkeit in Physics. Keine Mockmetriken.
Abnahme: Collider Create/Edit/Undo/Redo/Save/Open und versionierte Schema-Migration; Native HiDPI/Owner-/Roundtrip und Headless Contract Tests getrennt.

↳ [NEM · P1 · Nysa-3 Authoring-Roundtrip am Consumer prüfen](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/BASE.md#nem-49af50ae)
Gemeinsamer Game-Consumer, keine zweite Roundtrip-Aufgabe.

↳ [STU · P0 · Native Owner-/HiDPI-Abnahme durchführen](../tasks/BASE.md#stu-01348655)
Bestehendes native Owner-/HiDPI-Gate.

---

<a name="kapitel-7"></a>

## 🧭 MOV · Roadmap & native Arbeitspakete

**MOV-00 bis MOV-11** · Quellcode-Audit 05.12.2026 · **Geplant** · Alle neuen Tasks offen, keine Deadlines. Phasen sind Planungsstruktur, keine starren Kalenderfristen. PHY/AST/RND-Verträge bleiben bei ihren Eigentümern.

Die P01–P10-Einstiegspakete sind in den Phasen aufgeteilt; mehrere Slices desselben Pakets sind keine unabhängigen parallelen Systeme. Zuerst Baseline und abgegrenzte Fixes, dann modulare Migration, anschließend optionale Balance-/Backend-Piloten und Acceptance. Abhängigkeiten stehen nativ in `state.tasks` und sind in den Task-Details benannt.

- **MOV-00 · Baseline & Movement Diagnostics** · Replays, tatsächliche Tuning-Werte, Input Age und messbare Ausgangswerte
- **MOV-01 · Movement Correctness** · Speed Cap, Richtungsfehler, Timer und gemeinsame Collision Response
- **MOV-02 · Motor Architecture** · Mechanische Extraktion, orthogonale States, generische Engine-Verträge
- **MOV-03 · Ground & Air Movement** · Acceleration, Braking, Friction, Momentum und Surface Response
- **MOV-04 · Jump & Stance** · Coyote, Buffer, HoloStep, bestätigter Support und Clearance
- **MOV-05 · Advanced Abilities** · Slide, Dash, Wallrun, Walljump und Ability Chains
- **MOV-06 · Traversal Framework** · Candidate, sichere Motion Curves, Mantle und optionaler Vault
- **MOV-07 · Input System 2.0** · Event Queue, SDL Devices, Bindings, Triggers, Contexts, Deadzones
- **MOV-08 · Camera & Responsiveness** · Pre-Simulation Pump, Late Look, Camera Timeline und Motion Settings
- **MOV-09 · Prediction & State Contracts** · Profile Hash, vollständiger Sim-State und Event Dedup
- **MOV-10 · Studio Movement Designer** · Inspector, Input Editor, Replay/A-B und Roundtrip
- **MOV-11 · Production Acceptance** · Regression, Hardware, 6v6, SDK und Owner-Gates

- **MOV-Implementierungs- und Abnahme-Tasks abgeschlossen (0/37)** · 0 %

Momentaufnahme nur der neu geplanten Tasks, kein Engine-Fertigstellungsgrad.

---

### 🛠️ MOV-10 · Studio Movement Designer

Inspector, Input Editor, Replay/A-B und Roundtrip

- **MOV-10 · MOV-P10a · Movement Inspector und Character Controller Profile Designer integrieren** · offen
- **MOV-10 · Input Mapping Editor, Deadzone-/Sensitivity-Preview und Context Diagnostics ergänzen** · offen
- **MOV-10 · MOV-P10b · Movement Laboratory, Replay Timeline und Profile A/B in Diagnostics** · offen

↳ [STU · P1 · MOV-10 · MOV-P10a · Movement Inspector und Character Controller Profile Designer integrieren](../tasks/MOV.md#stu-8dd68d5a)
In bestehendem Character Workspace Profile auswählen/editieren: Ground/Air/Jump/Stance/Slide/Dash/Wallrun/Mantle, Surface/Physics-Links; typed Komponenten statt sofort universal graph. Live validation, atomic commit/undo/reload, read-only match profiles. Capsule und preview nutzen Engine Motor; keine eigene Studio-Simulation.

Abnahme: Native Owner/HiDPI und CPU contracts getrennt abnehmen

**Quellcode / Bestand:** tools/world_editor/workspaces/character/CharacterWorkspace.cpp, WorkspaceTabs.cpp (World/Character/Animation/Content/Diagnostics), Character Preview/Skeleton/Grip vorhanden; Movement Designer nicht nachgewiesen.

**Technische Schritte / Gate:**

- [ ] Profile editor, create/edit/undo/redo/save/reopen, validation and error display
- [ ] Walk/Sprint/Acceleration, separate braking, jump h/apex, ability curves sichtbar
- [ ] PHY Inspector und AST Registry/Hot Reload wiederverwenden
- [ ] Echte Engine-Simulation und Nemisis consumer roundtrip
- [ ] Native Owner/HiDPI und CPU contracts getrennt abnehmen

**Native Abhängigkeiten:** MOV-09 · MOV-P07a · Versioniertes, validiertes Movement Profile Asset definieren; MOV-02 · Generisches Movement Framework auf PHY Desired Motion / Resolved Collision aufbauen; PHY-10 · PHY-P10b · Physics Inspector, Collision Authoring und Debug Draw in vorhandene Views integrieren; AST-09 · Content Import Wizard und transaktionalen Reimport integrieren

↳ [STU · P1 · MOV-10 · Input Mapping Editor, Deadzone-/Sensitivity-Preview und Context Diagnostics ergänzen](../tasks/MOV.md#stu-9d15007f)
Typisierte Action Assets bearbeiten (bindings, contexts, conflict detection, triggers, curves); live device preview und cm/360 unter definierten assumptions, raw/processed stick graph, profile validation. Bindings exportieren/importieren; keine Hardwaredaten erfinden. Preview nutzt gleiche runtime modifiers.

Abnahme: Native Controller/HiDPI/Owner-Gate mit realem Gerät

**Quellcode / Bestand:** Bestehende native Character/Diagnostics/Content Views; Input Action Assets sind MOV-07-Aufgabe, kein separates Binding-Format im Editor.

**Technische Schritte / Gate:**

- [ ] Keyboard layout/scancode/logical binding und conflicts sichtbar
- [ ] Device instance/hotplug/raw→processed axis und deadzone graph
- [ ] Double tap / hold / toggle / context preview
- [ ] Save/open/rebind defaults, input epoch und undo prüfen
- [ ] Native Controller/HiDPI/Owner-Gate mit realem Gerät

**Native Abhängigkeiten:** MOV-07 · Versionierte Input Action Assets, Modifier, Trigger und Context Stack entwickeln; MOV-07 · Radiale Deadzones, Response Curves und tickrate-unabhängigen Stick Look einführen; MOV-10 · MOV-P10a · Movement Inspector und Character Controller Profile Designer integrieren

↳ [STU · P1 · MOV-10 · MOV-P10b · Movement Laboratory, Replay Timeline und Profile A/B in Diagnostics](../tasks/MOV.md#stu-cbbad4f3)
Gemeinsame headless fixtures und Dev Range routes konsumieren: trajectory/capsule/contact overlay, speed graph, input age, requested/pre/post velocity, support/ability reason, tick-step/pause/replay, profile A/B. Graph-Compiler nur Research nach typisierten Operationen. Keine Mockmetriken im Live Inspector.

Abnahme: Studio→Nemisis→Server consumer trace parity + native usability review

**Quellcode / Bestand:** DiagnosticsWorkspace.cpp zeigt bisher Render-/Resources-/Project-Daten; existing Movement-Lab ist Game-Task und PHY Debug Draw vorhanden.

**Technische Schritte / Gate:**

- [ ] Echte Movement Trace-Daten, Tick/Revision/Profile hash und first divergence sichtbar
- [ ] Acceleration, jump, slide, wallrun, traversal lab aus gemeinsamen fixtures
- [ ] Play/pause/single tick und A/B replay mit gleichen inputs
- [ ] RND/PHY debug draw und vorhandenen Diagnostics Workspace nutzen
- [ ] Studio→Nemisis→Server consumer trace parity + native usability review

**Native Abhängigkeiten:** MOV-10 · MOV-P10a · Movement Inspector und Character Controller Profile Designer integrieren; MOV-00 · MOV-P01 · Movement-/Input-/Camera-Baseline mit echten Tick-Traces erfassen; MOV-09 · Movement Events, Presentation Dedup und Animation-/Audio-Vertrag definieren; RND-08 · Renderer-Diagnostik und Authoring in bestehende Studio-Views integrieren

Bereits vorhandene Studio-Gates:

↳ [STU · P1 · PHY-10 · PHY-P10b · Physics Inspector, Collision Authoring und Debug Draw in vorhandene Views integrieren](../tasks/PHY.md#stu-f1c84b48)
Bestehende native Aufgabe bleibt kanonisch; siehe ergänzten MOV-Integrationsvertrag im Task.

↳ [STU · P0 · Native Owner-/HiDPI-Abnahme durchführen](../tasks/BASE.md#stu-01348655)
Bestehende native Aufgabe bleibt kanonisch; siehe ergänzten MOV-Integrationsvertrag im Task.

---

### 🔗 Einstiegspakete MOV-P01 bis P10

- **MOV-P01** · Baseline / Movement Lab
- **MOV-P02a/b/c** · InputEvent Queue, Command Timeline und Pre-Sim Pump
- **MOV-P03a/b/c** · Speed Cap, Diagonal Input und PHY Response Consumer
- **MOV-P04** · Support-/Ability-State und Transition
- **MOV-P05** · Sprint-/Tactical-Sprint-Bindings
- **MOV-P06** · Gamepad Mapping und Lifecycle
- **MOV-P07a/b** · Movement Profile Asset und Match Compatibility
- **MOV-P08a/b/c/d** · mechanische Extraktion, HoloStep, Slide, Wallrun
- **MOV-P09a/b** · High-frequency Look und sichere Camera Presentation
- **MOV-P10a/b** · Studio Inspector / Movement Laboratory

---

<a name="kapitel-8"></a>

## 📚 Quellen & Belege

- [docs/recovery/ROADMAP.md](https://github.com/YoungJibbit95/Novacore-Engine/blob/main/docs/recovery/ROADMAP.md)
- [tools/world_editor/README.md](https://github.com/YoungJibbit95/Novacore-Engine/blob/main/tools/world_editor/README.md)
- [#108](https://github.com/YoungJibbit95/Novacore-Engine/pull/108)
- [#117](https://github.com/YoungJibbit95/Novacore-Engine/pull/117)
- [#128](https://github.com/YoungJibbit95/Novacore-Engine/pull/128)
- [#106](https://github.com/YoungJibbit95/Nemisis/pull/106)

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

<a name="kapitel-9"></a>

## 🧭 NET · Roadmap / native Arbeitspakete

**NET-00 bis NET-12 · Entwicklungsreihenfolge und Abnahme.** Reihenfolge ist eine fachliche Gliederung, keine Deadline. Unabhängige ready Slices können parallel arbeiten; native Abhängigkeiten sind verbindlich, offene spätere Core/Animation/Server-Verträge nicht fiktiv als Tasks anlegen.

- **NET-00 · Baseline & Diagnostics** · Reproduzierbare Network- und Match-Messungen
- **NET-01 · Command Correctness** · Input Scheduling, Gaps und Recovery
- **NET-02 · Transport Foundation** · UDP-Verträge und Backend-Evaluation
- **NET-03 · Protocol & Security** · Message Channels, Session Lifecycle und Validation
- **NET-04 · Network Timing** · Clock Sync, Input Time und Presentation Timeline
- **NET-05 · Prediction & Reconciliation** · State Schema, Replay und Correction
- **NET-06 · Remote Presentation** · Snapshot History, Interpolation und Animation
- **NET-07 · Snapshot Replication** · Baselines, Deltas und Lifecycle
- **NET-08 · Bandwidth & Relevance** · Quantization, Interest und Pacing
- **NET-09 · Lag Compensation** · Validated Time und Fractional History
- **NET-10 · Hitbox & Query Technology** · Gameplay Pose und gemeinsame Collision
- **NET-11 · Network Laboratory** · Impairment, Studio und Trace Tools
- **NET-12 · Production Acceptance** · 6v6, WAN, Performance und Fairness

- **NET-11 · Network Laboratory · 0/2 neue lokale Tasks** · 0 %

### NET-11 · Network Laboratory

**Ziel:** Impairment, Studio und Trace Tools. **Geplant**

**P1** **NET-P10b · Network Diagnostics und Command-/Baseline-Timeline in Studio**

**Ist:** DiagnosticsWorkspace.cpp hat vorhandene native Diagnostics; kein nachgewiesener Network Inspector.

**Umsetzung:** In bestehendem Diagnostics Workspace Connection/packet/command/snapshot/ACK/age/replay/quality inspector und CSV/JSON Trace Viewer, echte Telemetry statt Mock. Bestehendes MOV Lab und PHY Debug Draw konsumieren.

**Abhängigkeiten:** ENG · P0 | NET-00 · NET-P01 · Packet-/Command-/Snapshot-Trace und Network-Metriken etablieren; NEM · P0 | NET-11 · NET-P10a · Bestehenden UDP-Impairment-Relay für reproduzierbare Profile ausbauen; STU · P1 | MOV-10 · MOV-P10b · Movement Laboratory, Replay Timeline und Profile A/B in Diagnostics

↳ [STU · P1 · NET-11 · NET-P10b · Network Diagnostics und Command-/Baseline-Timeline in Studio](../tasks/NET.md#stu-7a762ebb)
Technischer Task mit nativen Subtasks; vollständige Abnahme im Task-Detail.

- [ ] Echte Live-/Recorded-Daten mit session epoch
- [ ] Filter je entity/message
- [ ] Queue/RTT/loss und correction trace
- [ ] Keine unmaskierten secrets
- [ ] Native UI/HiDPI und Headless Export getrennt

**P1** **Historical Gameplay-Pose-/Collision-Overlay im Character/Diagnostics Workspace**

**Ist:** PHY-10 Physics Inspector und MOV-10 Replay Timeline geplant; Hitbox Rig folgt AST/PHY.

**Umsetzung:** Read-only history inspection mit previous/current/queried pose, tatsächlicher sample time, life, revision, valid/missing state. Keine separate Render-Collision-Engine; gemeinsame PHY Debug API.

**Abhängigkeiten:** NEM · P1 | NET-10 · NET-P09 · Gameplay-Hitbox-Rig/Gameplay-Pose als Match-Consumer integrieren; NEM · P1 | NET-10 · Historische kinematische und kritische World-Collider im Match nutzen; STU · P1 | NET-11 · NET-P10b · Network Diagnostics und Command-/Baseline-Timeline in Studio; STU · P1 | PHY-10 · PHY-P10b · Physics Inspector, Collision Authoring und Debug Draw in vorhandene Views integrieren

↳ [STU · P1 · NET-11 · Historical Gameplay-Pose-/Collision-Overlay im Character/Diagnostics Workspace](../tasks/NET.md#stu-ffeb98e5)
Technischer Task mit nativen Subtasks; vollständige Abnahme im Task-Detail.

- [ ] Standing/crouch/traversal Samples
- [ ] History epoch und unavailable anzeigen
- [ ] Headless-vs-visual pose parity
- [ ] keine kosmetische Authority
- [ ] Native Owner-Abnahme separat

**🔗 NET-Quellen · feste Audit-Revisionen**

- [tools/world_editor/workspaces/diagnostics/DiagnosticsWorkspace.cpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/workspaces/diagnostics/DiagnosticsWorkspace.cpp)
- [tools/world_editor/workspaces/character/CharacterWorkspace.cpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/workspaces/character/CharacterWorkspace.cpp)
- [tools/world_editor/workspaces/WorkspaceTabs.cpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/workspaces/WorkspaceTabs.cpp)
- [game/src/net/GameAppMatch.cpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/net/GameAppMatch.cpp)
- [game/include/nemisis/dev/DebugTarget.hpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/include/nemisis/dev/DebugTarget.hpp)

---

<a name="kapitel-10"></a>

## 🧭 SRV · Roadmap / Development Packages (06.12.2026)

**13 Phasen, 10 übergeordnete Packages.** Neue Tasks sind offen; keine neuen Deadlines. Abhängigkeiten sind native Task-IDs. Phase ist eine fachliche Gruppierung, kein künstlicher Terminplan. Fleet/Online bleibt hinter Single-Host/Release/Owner-Gates.

- **SRV-00 · Baseline & Server Diagnostics** · Messbare Ausgangsdaten statt historische Zahlen als aktuelle Leistung zu verwenden
- **SRV-01 · Dedicated Runtime Foundation** · Funktionsfähigen Nemisis-Host als Consumer erhalten; generisches Engine-Scaffold ausbauen
- **SRV-02 · Fixed-Tick Scheduling** · Deadline, Wake-up, Catch-up und Timing Profile getrennt vom Netzwerktakt definieren
- **SRV-03 · Authoritative Simulation** · World Ownership und Tick-Phasen aus bestehenden Physics/MOV/NET-Verträgen aufbauen
- **SRV-04 · Match Lifecycle & Sessions** · Prozess, Allocation, Roster, Spieler-Session, Match und Result trennen
- **SRV-05 · Headless Build Architecture** · Server-only Target-Grenzen schaffen, gemeinsame Simulationsbibliothek erhalten
- **SRV-06 · Gameplay Packages & Resources** · AST/PHY Server Closure tatsächlich im Host verwenden
- **SRV-07 · Server Performance & Scaling** · Single-Match-Kosten messen, erst danach Worker und Multi-Process-Last erhöhen
- **SRV-08 · Operational Reliability** · Health, Stop/Drain, Logging und Failure Recovery kontrolliert ausführen
- **SRV-09 · Linux Deployment** · Eigenständiges versioniertes Server Release ohne IDE/Checkout
- **SRV-10 · Fleet & Online Infrastructure** · Spätere Allocation und Regionen als getrennte Control Plane evaluieren
- **SRV-11 · Server Laboratory** · Vorhandene Headless Probes und Studio Diagnostics als gemeinsame Tests nutzen
- **SRV-12 · Production Acceptance** · Echte Release-, WAN-, Capacity-, Recovery- und Soak-Nachweise zusammenführen

- **SRV-Tasks gesamt** · 39
- **Neue Tasks Novacore Studio** · 1
- **Neue Gate-Nachweise** · offen

### 🎯 Die 10 Agent-Packages

**SRV-P01 — Baseline und Deadline Telemetry**

Gemeinsam mit NET-P01, vorhandene Benchmark- und Trace-Tasks nicht duplizieren.

- **SRV-00 · Deadline-, Tick- und Clock-Telemetrie definieren** · ENG · P0
- **SRV-00 · Server-Ressourcenbaseline und System-Slices erfassen** · NEM · P0
- **SRV-12 · Server Production Readiness, Capacity/Soak/Recovery und Owner-Gates abnehmen** · NEM · P0

**SRV-P02 — Generische Headless Runtime und Fixed-Tick Scheduler**

Fake Clock, kein variabler Gameplay-dt, 60-Hz-Legacy erhalten.

- **SRV-01 · Novacore Server-Scaffold als tickbasierten Headless Smoke korrigieren** · ENG · P0
- **SRV-01 · Generische Dedicated Runtime mit Simulation Delegate entwickeln** · ENG · P0
- **SRV-02 · Absoluten Fixed-Tick Scheduler mit bounded Catch-up entwickeln** · ENG · P0
- **SRV-02 · Host-Überlastungs- und Deadline-Recovery-Policy anbinden** · NEM · P0

**SRV-P03 — HostedRound-Lifecycle und Shutdown**

Mechanische Extraktion, eindeutige Prozess-/Match-/Result-Verträge.

- **SRV-01 · HostedRound mechanisch in Runtime-, Match- und Transport-Verantwortungen schneiden** · NEM · P0
- **SRV-04 · Process-, Match- und Session-Lifecycle mit validierten Transitionen trennen** · ENG · P0
- **SRV-04 · Immutable Match Result und terminale Zustandszustellung definieren** · NEM · P0
- **SRV-08 · Server Health, Readiness und Simulation Liveness definieren** · ENG · P0
- **SRV-08 · Stop-Token, Drain und RAII-Shutdown-Vertrag implementieren** · ENG · P0

**SRV-P04 — Server-/Match-/Session-Recovery**

NET-Session/Transport nutzen; Reconnect und Persistenz separat.

- **SRV-04 · Allocation-, Lobby- und Ready-Deadlines ergänzen** · NEM · P0
- **SRV-04 · Match Roster, Slot Reservation und Team-Zuordnung validieren** · NEM · P1
- **SRV-04 · Playing Disconnect und Reconnect als Match-Policy integrieren** · NEM · P0
- **SRV-04 · Bounded Result Outbox und idempotente Übergabe vorbereiten** · ENG · P1
- **SRV-08 · Runtime-Failure-Klassifikation und begrenzte Management-Hooks integrieren** · NEM · P1

**SRV-P05 — Headless Linux Release Package**

AST Closure; clean install, kein Checkout, minimale Dependencies.

- **SRV-05 · Engine Target-Abhängigkeiten und Server-only Build-Grenzen schneiden** · ENG · P1
- **SRV-05 · Gameplay Eye Geometry von Camera Presentation isolieren** · NEM · P1
- **SRV-06 · Expliziten Server Package Root und Gameplay-Manifest-Consumer anbinden** · NEM · P0
- **SRV-09 · Eigenständiges Linux-x86-64 Release Package und Clean-Install-Test herstellen** · NEM · P1
- **SRV-09 · systemd Host Supervisor, Berechtigungs- und Shutdown-Profil pilotieren** · NEM · P1
- **SRV-09 · OCI Container und versionierte Release-/Rollback-Runbooks evaluieren** · NEM · P2
- **SRV-12 · Server Runtime-, Scheduler- und unabhängige SDK-/Package-Gates abnehmen** · ENG · P0

**SRV-P06 — Immutable Map Assets und Match Isolation**

Shared immutable Ressourcen; mutable Scope pro Match.

- **SRV-03 · Isolierte MatchInstance und immutable Simulation Snapshots definieren** · ENG · P0
- **SRV-03 · Nemisis advanceMatch an einen deterministischen Tick-Systemgraph anbinden** · NEM · P0
- **SRV-04 · Autoritative Spawn- und Respawn-Validierung erweitern** · NEM · P1
- **SRV-06 · Immutable Map Resource Cache und Warm-Load-Lifetime integrieren** · ENG · P1

**SRV-P07 — Server Profile und Gameplay Manifest**

MOV-09/NET-03 als kanonische Profile/Manifest Tasks nutzen.

- **SRV-02 · Gemeinsames Simulation Timing Profile mit Sekunden-zu-Ticks-Vertrag** · ENG · P0
- **SRV-06 · Expliziten Server Package Root und Gameplay-Manifest-Consumer anbinden** · NEM · P0

**SRV-P08 — Performance, Job- und Memory-Verträge**

Erst messen, dann parallelisieren; keine Hostdichte aus historischem P99.

- **SRV-06 · Server Memory Scope, Allocator-Budgets und High-Water Telemetrie definieren** · ENG · P1
- **SRV-07 · Single-writer Server Job- und Snapshot-Publish-Vertrag evaluieren** · ENG · P1
- **SRV-07 · CPU Scheduling und Multi-Process Capacity Benchmark durchführen** · NEM · P1
- **SRV-08 · Structured Server Logs, bounded Exporter und aggregierbare Metriken anbinden** · ENG · P1

**SRV-P09 — Server Laboratory und Diagnostics**

Bestehende Probes, NET Relay und Diagnostics Views weiterverwenden.

- **SRV-11 · Bestehende Headless Probes zu Server Load Harness erweitern** · NEM · P1
- **SRV-11 · Autoritativen Headless Replay Runner und Checkpoint-Contract entwickeln** · ENG · P1
- **SRV-11 · Server Inspector und Local Host Launcher in Diagnostics integrieren** · STU · P1

**SRV-P10 — Fleet-/Allocation-Technologie**

Research und Pilot nach Single-Host/1v1/6v6- und Owner-Gates, keine Vorwegnahme von Matchmaking.

- **SRV-10 · Server Instance Inventory und Allocation Lifecycle entwerfen** · ENG · P2
- **SRV-10 · Fleet Controller, Ready Reserve und Rolling Update als Pilot evaluieren** · NEM · P2
- **SRV-10 · Regionale QoS- und Matchmaking-/Online-Service-Verträge spezifizieren** · NEM · P2

---

### SRV-00 · Baseline & Server Diagnostics

**Ziel:** Messbare Ausgangsdaten statt historische Zahlen als aktuelle Leistung zu verwenden.

**Gate:** Revisions-, Hardware-, Clock- und Ressourcenprotokoll für denselben 6v6-Workload.

- **SRV-00 · neue Aufgaben im angezeigten Scope (0/1, Momentaufnahme)** · 0 %

**ENG · P0 · SRV-00 · SRV-P01a · Deadline-, Tick- und Clock-Telemetrie definieren** · **Offen**

RoundStats misst Playing-Work inklusive Receive/Simulation/Encoding/Send, aber nicht separat Wake-up-Lateness, Finish-Deadline und Rebase. NET-00 besitzt bereits Packet/Command/Snapshot Trace; hier wird ausschließlich die Server-Runtime-Zeitdomäne ergänzt.

- **1** · Monotone scheduledStart, actualStart und completion pro Pulse mit Tick/Epoch erfassen.
- **2** · Work Time, Start Lateness, Deadline Miss und Rebase Count/Duration getrennt berechnen; CPU-Zeit separat.
- **3** · Histograms mit festen Einheiten, Overflow-Bucket und 64-bit Zählern; Perzentile nicht mitteln.
- **4** · Bestehendes MATCH_STATS-Format als kompatible Zusammenfassung erhalten und strukturierten Export hinzufügen.
- **5** · Injizierte Clock mit künstlichem Wake-up-Jitter und Work Overrun testen.

**Abnahme:** SRV-T03/T04/T05: Clock-Trace erklärt verspäteten Start auch bei kurzer Work Time; historische und neue Messwerte bleiben getrennt.

**Abhängigkeiten:** ENG · P0 · NET-00 · NET-P01 · Packet-/Command-/Snapshot-Trace und Network-Metriken etablieren

**Quelle:** [game/src/net/FacilityMatch.cpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/net/FacilityMatch.cpp) · [engine/src/core/Application.cpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/core/Application.cpp) · [engine/src/core/FixedStep.cpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/core/FixedStep.cpp) · [engine/src/core/Log.cpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/core/Log.cpp)

↳ [ENG · P0 · SRV-00 · SRV-P01a · Deadline-, Tick- und Clock-Telemetrie definieren](../../engine/tasks/SRV.md#eng-5bb76e9b)
SRV-T03/T04/T05: Clock-Trace erklärt verspäteten Start auch bei kurzer Work Time; historische und neue Messwerte bleiben getrennt.

---

### SRV-06 · Gameplay Packages & Resources

**Ziel:** AST/PHY Server Closure tatsächlich im Host verwenden.

**Gate:** Expliziter Package Root, validierte Gameplay-Daten, getrennte immutable und mutable Lebensdauer.

- **SRV-06 · neue Aufgaben im angezeigten Scope (0/1, Momentaufnahme)** · 0 %

**NEM · P0 · SRV-06 · SRV-P05c · Expliziten Server Package Root und Gameplay-Manifest-Consumer anbinden** · **Offen**

Helion/Nysa nutzen relative assets/maps/prototypes/*.map und multiplayer/*.match. CMake kopiert vier Gameplay-Dateien. Alle Rotation Maps werden vor Socket-Bind geladen; fehlendes Nysa-Asset muss vor MATCH_LISTEN scheitern. AST besitzt bereits Cooking/Closure, NET das Compatibility Manifest.

- **1** · Expliziten Package Root und versionierten Gameplay Closure aus AST lesen, CWD nicht als implizite Autorität.
- **2** · Map, Spawns, Surface Types, Collision, Hitbox Rig, Movement, Abilities und Rules validieren und Hash prüfen.
- **3** · Aktuelle Legacy-Map-Pfade als kontrollierten Development-Modus erhalten; keine Render-Assets als Serverpflicht.
- **4** · File-/Shape-/Collider-/Grid-/Memory-Limits vor Loading/Allocation prüfen; transaktionale Ablehnung.
- **5** · Clean-CWD, missing/corrupt/mismatch package und unsupported Rotation ohne falsches Ready testen.

**Abnahme:** SRV-T06/T07/T19: Host startet unabhängig vom Checkout mit passender Closure; alle Negativfälle scheitern eindeutig.

**Abhängigkeiten:** ENG · P0 · AST-06 · Versionierte Asset-Packages und Client-/Server-Closure pilotieren; ENG · P1 · PHY-10 · PHY-P10a · Cooked Collision Shapes laden und World/Server anbinden; NEM · P0 · NET-03 · Match Compatibility Manifest und Ready-/Lifecycle-Integration; NEM · P0 · MOV-09 · MOV-P07b · Gemeinsame Training-/Match-Profile und Compatibility Gate anbinden

**Quelle:** [cmake/FacilityMatch.cmake](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/cmake/FacilityMatch.cmake) · [game/src/net/LoreMatchLayout.cpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/net/LoreMatchLayout.cpp) · [game/src/dev/GreyboxWorld.cpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/dev/GreyboxWorld.cpp) · [game/src/net/MatchRules.cpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/net/MatchRules.cpp) · [game/src/net/MatchCommandLine.cpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/net/MatchCommandLine.cpp) · [cmake/StageRuntimeData.cmake](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/cmake/StageRuntimeData.cmake) · [tests/hosted_match.py](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/tests/hosted_match.py)

↳ [NEM · P0 · SRV-06 · SRV-P05c · Expliziten Server Package Root und Gameplay-Manifest-Consumer anbinden](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/SRV.md#nem-1efc27fe)
SRV-T06/T07/T19: Host startet unabhängig vom Checkout mit passender Closure; alle Negativfälle scheitern eindeutig.

---

### SRV-08 · Operational Reliability

**Ziel:** Health, Stop/Drain, Logging und Failure Recovery kontrolliert ausführen.

**Gate:** Fehler sichtbar, keine neue Allocation bei Degraded/Draining, keine blockierende externe I/O im Tick.

- **SRV-08 · neue Aufgaben im angezeigten Scope (0/3, Momentaufnahme)** · 0 %

**ENG · P0 · SRV-08 · SRV-P03d · Server Health, Readiness und Simulation Liveness definieren** · **Offen**

MATCH_LISTEN folgt derzeit Map-Validierung und Bind; keine allgemeine Health API. Prozess lebendig bedeutet nicht simulierend; Ready des Servers ist nicht Ready der Spieler.

- **1** · Startup, Process Liveness, Simulation Progress, Match Health, Readiness und Drain separat definieren.
- **2** · Health anhand last progress, Deadline Misses, Ressourcen und expliziter Lifecycle-Reasons ableiten.
- **3** · Supervisor Readiness nur nach validiertem Package/Bind; keine neue Allocation in Degraded/Draining.
- **4** · Watchdog darf nicht nur unabhängigen Monitoring-Thread als Healthy melden.
- **5** · Read-only Management Snapshot mit Fake-Clock Hangs, Load Fail und Degraded Recovery testen.

**Abnahme:** SRV-T05/T07/T16/T27: kein falsch gesunder Host bei blockierter Simulation; Readiness und Spieler-Ready getrennt.

**Abhängigkeiten:** ENG · P0 · SRV-04 · Process-, Match- und Session-Lifecycle mit validierten Transitionen trennen; ENG · P0 · SRV-00 · Deadline-, Tick- und Clock-Telemetrie definieren

**Quelle:** [game/src/net/FacilityMatch.cpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/net/FacilityMatch.cpp) · [engine/include/novacore/net/Server.hpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/include/novacore/net/Server.hpp) · [engine/src/core/Application.cpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/core/Application.cpp) · [engine/src/core/Log.cpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/core/Log.cpp)

↳ [ENG · P0 · SRV-08 · SRV-P03d · Server Health, Readiness und Simulation Liveness definieren](../../engine/tasks/SRV.md#eng-a324c1a7)
SRV-T05/T07/T16/T27: kein falsch gesunder Host bei blockierter Simulation; Readiness und Spieler-Ready getrennt.

**ENG · P1 · SRV-08 · SRV-P08d · Structured Server Logs, bounded Exporter und aggregierbare Metriken anbinden** · **Offen**

Logger::write hält Mutex und schreibt synchron auf std::cout; Host verwendet teilweise std::endl. RoundStats erst am Matchende. Datagramm-Zähler zählen Versuche, nicht bestätigte Zustellung. NET definiert Send Status; SRV ergänzt Betriebsdaten.

- **1** · Strukturierte Records mit Build/Match/Epoch/Tick/Event/Reason/Correlation ID und Redaction definieren.
- **2** · Tick Work/Start Lateness/Finish Miss, Memory, Health und Lifecycle als aggregierbare Histogramme/Counter exportieren.
- **3** · Send Attempt, Socket Accepted, Transport Delivered und Application Applied getrennt protokollieren.
- **4** · Bounded Log Queue mit Sampling/Drop Counters; Result Records nicht als gewöhnlichen Debug Log behandeln.
- **5** · Langsamen/fehlgeschlagenen Log Sink, Counter Wrap, Output Pressure und exporter-ausfall testen.

**Abnahme:** SRV-T23/T27: Telemetry-Fehler blockieren nicht unkontrolliert den Tick; bestehende MATCH_STATS weiterhin lesbar.

**Abhängigkeiten:** ENG · P0 · SRV-00 · Deadline-, Tick- und Clock-Telemetrie definieren; ENG · P0 · NET-00 · NET-P01 · Packet-/Command-/Snapshot-Trace und Network-Metriken etablieren; ENG · P0 · NET-02 · Datagram-Socket Status, Payload Budget und begrenzte Receive-Batches härten; ENG · P0 · SRV-08 · Server Health, Readiness und Simulation Liveness definieren

**Quelle:** [engine/src/core/Log.cpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/core/Log.cpp) · [game/src/net/FacilityMatch.cpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/net/FacilityMatch.cpp) · [docs/recovery/PROGRESS.md#L1447-L1472](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/docs/recovery/PROGRESS.md#L1447-L1472)

↳ [ENG · P1 · SRV-08 · SRV-P08d · Structured Server Logs, bounded Exporter und aggregierbare Metriken anbinden](../../engine/tasks/SRV.md#eng-41304189)
SRV-T23/T27: Telemetry-Fehler blockieren nicht unkontrolliert den Tick; bestehende MATCH_STATS weiterhin lesbar.

**ENG · P0 · SRV-08 · SRV-P03e · Stop-Token, Drain und RAII-Shutdown-Vertrag implementieren** · **Offen**

Unbegrenzte Host Rotation, Ctrl+C laut Hosting Guide; kein vollständiger Stop-/Drain-Vertrag. Application::requestStop schreibt bool; bei cross-thread Nutzung muss Synchronisation definiert werden. Kein Signal Handler mit komplexer Bereinigung.

- **1** · Threadsichere Stop-Anforderung und Signal-to-runtime Übergabe definieren (Windows/Linux separat).
- **2** · Neue Allocations ablehnen, laufende Matches nach Betriebspolicy drainen oder explizit abbrechen.
- **3** · Immutable Result sichern; begrenzte Flush/Shutdown Deadline ohne unendliches Warten.
- **4** · Worker stoppen und joinen, dann World/History/Asset Leases, Socket und Logs freigeben.
- **5** · Stop in Startup/Waiting/Playing/Finished, wiederholte Stop-Anforderung und erzwungenes Ende testen.

**Abnahme:** SRV-T15/T16/T17: vorhersehbare Exit-Gründe, keine referenzierten Ressourcen nach Freigabe und kein verlorener finalisierter Zustand im definierten Graceful-Pfad.

**Abhängigkeiten:** ENG · P0 · SRV-01 · Generische Dedicated Runtime mit Simulation Delegate entwickeln; ENG · P0 · SRV-04 · Process-, Match- und Session-Lifecycle mit validierten Transitionen trennen; NEM · P0 · SRV-04 · Immutable Match Result und terminale Zustandszustellung definieren

**Quelle:** [game/src/net/FacilityMatch.cpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/net/FacilityMatch.cpp) · [server/src/main.cpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/server/src/main.cpp) · [engine/include/novacore/core/Application.hpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/include/novacore/core/Application.hpp) · [engine/src/core/Application.cpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/core/Application.cpp) · [engine/src/core/Log.cpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/core/Log.cpp)

↳ [ENG · P0 · SRV-08 · SRV-P03e · Stop-Token, Drain und RAII-Shutdown-Vertrag implementieren](../../engine/tasks/SRV.md#eng-cbdaae7b)
SRV-T15/T16/T17: vorhersehbare Exit-Gründe, keine referenzierten Ressourcen nach Freigabe und kein verlorener finalisierter Zustand im definierten Graceful-Pfad.

---

### SRV-09 · Linux Deployment

**Ziel:** Eigenständiges versioniertes Server Release ohne IDE/Checkout.

**Gate:** Clean-install Test, Supervisor, Ressourcen- und Berechtigungsprofil sowie Rollback.

- **SRV-09 · neue Aufgaben im angezeigten Scope (0/1, Momentaufnahme)** · 0 %

**NEM · P1 · SRV-09 · SRV-P05d · Eigenständiges Linux-x86-64 Release Package und Clean-Install-Test herstellen** · **Offen**

Linux-Clang Headless Debug CI besteht, aber kein eigenständiges server-linux-release Preset/Release-Installationsgate nachgewiesen. Headless Release enthält nur erforderliche CPU-Libraries, Gameplay-Daten und Lizenzen. AST Closure verwenden.

- **1** · Server-only Release Preset auf vorhandenen CMake-Optionen aufbauen; exakte Engine-/Game- und Third-Party Pins prüfen.
- **2** · Binary, Manifest, server config, Gameplay Closure, Lizenzen und separat archivierte Debug Symbols paketieren.
- **3** · Tatsächliche Linker-/Laufzeitabhängigkeiten und Binary Size dokumentieren; keine Vulkan/SDL/UI-Pflicht.
- **4** · Paket in sauberer Linux-Umgebung ohne Checkout/IDE installieren und alle unterstützten Maps starten.
- **5** · Hosted 1v1/6v6, fehlendes Asset, unzulässiges Profil, Versionsmismatch und Windows Consumer prüfen.

**Abnahme:** SRV-T19/T20/T21: installierbares Package startet und spielt vollständigen Match außerhalb des Build Trees; keine ungeprüfte Repin-/Release-Freigabe.

**Abhängigkeiten:** ENG · P1 · SRV-05 · Engine Target-Abhängigkeiten und Server-only Build-Grenzen schneiden; NEM · P0 · SRV-06 · Expliziten Server Package Root und Gameplay-Manifest-Consumer anbinden; NEM · P1 · SRV-05 · Gameplay Eye Geometry von Camera Presentation isolieren

**Quelle:** [CMakeLists.txt](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/CMakeLists.txt) · [CMakePresets.json](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/CMakePresets.json) · [cmake/FacilityMatch.cmake](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/cmake/FacilityMatch.cmake) · [cmake/StageRuntimeData.cmake](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/cmake/StageRuntimeData.cmake) · [.github/workflows/ci.yml](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/.github/workflows/ci.yml) · [docs/HOSTING.md](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/docs/HOSTING.md)

↳ [NEM · P1 · SRV-09 · SRV-P05d · Eigenständiges Linux-x86-64 Release Package und Clean-Install-Test herstellen](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/SRV.md#nem-5668f6c4)
SRV-T19/T20/T21: installierbares Package startet und spielt vollständigen Match außerhalb des Build Trees; keine ungeprüfte Repin-/Release-Freigabe.

---

### SRV-11 · Server Laboratory

**Ziel:** Vorhandene Headless Probes und Studio Diagnostics als gemeinsame Tests nutzen.

**Gate:** Reproduzierbare Workloads, Replay und korrelierte Trace-Exporte.

- **SRV-11 · neue Aufgaben im angezeigten Scope (0/3, Momentaufnahme)** · 0 %

**NEM · P1 · SRV-11 · SRV-P09a · Bestehende Headless Probes zu Server Load Harness erweitern** · **Offen**

PrivateMatch nutzt gemeinsame advanceMatch; Navigation 1,25 m Grid und vier Distance Fields. Externe Probes nutzen echte UDP und Prediction; Profile-/Combat-Bots existieren. Nicht die KI selbst neu bauen. Grid-Dimensionen/Multiplikation bei großen Maps begrenzen.

- **1** · In-process, externe Headless, grafische und getrennte WAN-Workloads explizit unterscheiden.
- **2** · Idle/Locomotion/Advanced Movement/Dense Collision/Active Match/Dynamic World/Churn/Soak Profile definieren.
- **3** · Vorhandene Probes und NET Impairment Relay mit Seed/Duration/Map/Rate wiederverwenden.
- **4** · Private Navigation bounds/checked width*height und gesamtes Grid-/Distance-Field-Budget vor Allokation testen.
- **5** · Process Launcher, Result Consensus, CPU/RSS/Deadline-Export und bounded cleanup implementieren.

**Abnahme:** SRV-T21–24: reproduzierbare echte Workload-Klassen, Negativtests für Grid/Process Failure, keine Vermischung von Client-/Server-CPU.

**Abhängigkeiten:** NEM · P0 · SRV-00 · Server-Ressourcenbaseline und System-Slices erfassen; NEM · P0 · NET-11 · NET-P10a · Bestehenden UDP-Impairment-Relay für reproduzierbare Profile ausbauen; ENG · P1 · PHY-10 · PHY-P10a · Cooked Collision Shapes laden und World/Server anbinden

**Quelle:** [game/src/net/FacilityMatch.cpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/net/FacilityMatch.cpp) · [game/src/net/PrivateMatch.cpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/net/PrivateMatch.cpp) · [game/src/net/LoreProfile.cpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/net/LoreProfile.cpp) · [tests/hosted_match.py](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/tests/hosted_match.py) · [tools/match_test_network.py](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/tools/match_test_network.py)

↳ [NEM · P1 · SRV-11 · SRV-P09a · Bestehende Headless Probes zu Server Load Harness erweitern](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/SRV.md#nem-8627b62d)
SRV-T21–24: reproduzierbare echte Workload-Klassen, Negativtests für Grid/Process Failure, keine Vermischung von Client-/Server-CPU.

**ENG · P1 · SRV-11 · SRV-P09b · Autoritativen Headless Replay Runner und Checkpoint-Contract entwickeln** · **Offen**

Vorhandene MOV-/PHY-/NET-Replays sind Grundlage. SRV speichert tatsächlich akzeptierte Commands und Zeitentscheidungen samt initialem Manifest/State, nicht noch eine unabhängige Prediction-Simulation.

- **1** · Replay Header mit exakten Revisionen, Match Profile, Initial State und deterministischem Random State definieren.
- **2** · Applied/Skipped Commands, Tick-/Rebase-Entscheidungen, World Revision und bestätigte Events korrelieren.
- **3** · Periodische State Hashes/Checkpoints und Endresult speichern; Größe, Retention und sensitive Daten begrenzen.
- **4** · Headless Runner nutzt dieselbe Simulation, meldet ersten abweichenden Tick und Phase.
- **5** · Windows/Linux Replay, Round Reset, Reconnect und Fault Trace nachspielen; Checkpoint Recovery zunächst Research.

**Abnahme:** SRV-T12/T17/T20/T24: nachvollziehbarer autoritativer Replay mit identischem Ergebnis innerhalb definierter Parity-Grenzen.

**Abhängigkeiten:** NEM · P0 · SRV-03 · Nemisis advanceMatch an einen deterministischen Tick-Systemgraph anbinden; ENG · P0 · PHY-09 · Canonical Physics State, deterministische Hashes und historische Query-Snapshots; NEM · P0 · MOV-09 · Kanonischen Movement State und vollständige Prediction Serialization migrieren; ENG · P0 · NET-05 · NET-P07a · Generisches Reconciliation-/Replay-Framework begrenzen; NEM · P1 · NET-05 · Autoritative Gameplay Event IDs und Prediction-/Feedback-Dedup integrieren; ENG · P0 · SRV-00 · Deadline-, Tick- und Clock-Telemetrie definieren

**Quelle:** [game/src/net/MatchSimulation.cpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/net/MatchSimulation.cpp) · [game/include/nemisis/net/MatchRules.hpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/include/nemisis/net/MatchRules.hpp) · [game/include/nemisis/net/FacilityMatch.hpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/include/nemisis/net/FacilityMatch.hpp) · [game/src/net/FacilityMatch.cpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/net/FacilityMatch.cpp)

↳ [ENG · P1 · SRV-11 · SRV-P09b · Autoritativen Headless Replay Runner und Checkpoint-Contract entwickeln](../../engine/tasks/SRV.md#eng-4d679af2)
SRV-T12/T17/T20/T24: nachvollziehbarer autoritativer Replay mit identischem Ergebnis innerhalb definierter Parity-Grenzen.

**STU · P1 · SRV-11 · SRV-P09c · Server Inspector und Local Host Launcher in Diagnostics integrieren** · **Offen**

Vorhandene fünf Studio Views bleiben unverändert. NET Network Diagnostics und MOV Replay Timeline weiterverwenden. Ziel ist read-only Tick/Health/World/Resource/Lifecycle-Inspection und kontrollierter lokaler Hoststart, nicht ein neuer Editor oder eigener Transport.

- **1** · Diagnostics-Unteransicht mit validierter Package-/Profile-Auswahl und kontrolliertem Local Host Launcher.
- **2** · Tick Work, Start Lateness, Deadline Miss, P99, Systemkosten, CPU/RSS und Match/Process Health visualisieren.
- **3** · NET Packet/Command Timeline und PHY Debug Draw anhand gleicher Match/Tick IDs verknüpfen.
- **4** · Bot Workload/Replay Inspector mit Pause/Step nur im Development-Fake- oder Replay-Pfad; Live World read-only.
- **5** · Start/Stop/Drain, invalide Profile, nicht erreichbaren Host, Export und Owner-/HiDPI-Abnahme prüfen.

**Abnahme:** SRV-T06/T15/T19/T27: echte Hostdaten und Fehlerzustände, kein vorgetäuschter Status oder ungeschützte Runtime-Mutation.

**Abhängigkeiten:** ENG · P0 · SRV-08 · Server Health, Readiness und Simulation Liveness definieren; ENG · P1 · SRV-08 · Structured Server Logs, bounded Exporter und aggregierbare Metriken anbinden; NEM · P1 · SRV-11 · Bestehende Headless Probes zu Server Load Harness erweitern; ENG · P1 · SRV-11 · Autoritativen Headless Replay Runner und Checkpoint-Contract entwickeln; STU · P1 · NET-11 · NET-P10b · Network Diagnostics und Command-/Baseline-Timeline in Studio; STU · P1 · MOV-10 · MOV-P10b · Movement Laboratory, Replay Timeline und Profile A/B in Diagnostics

**Quelle:** [game/src/net/FacilityMatch.cpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/net/FacilityMatch.cpp) · [docs/HOSTING.md](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/docs/HOSTING.md) · [game/src/net/GameAppMatch.cpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/net/GameAppMatch.cpp)

↳ [STU · P1 · SRV-11 · SRV-P09c · Server Inspector und Local Host Launcher in Diagnostics integrieren](../tasks/SRV.md#stu-56530bf8)
SRV-T06/T15/T19/T27: echte Hostdaten und Fehlerzustände, kein vorgetäuschter Status oder ungeschützte Runtime-Mutation.

---

### SRV-12 · Production Acceptance

**Ziel:** Echte Release-, WAN-, Capacity-, Recovery- und Soak-Nachweise zusammenführen.

**Gate:** Gates mit exakten Revisionen, Lastprofilen, gemessenen Grenzen und Owner-Abnahme.

- **SRV-12 · neue Aufgaben im angezeigten Scope (0/1, Momentaufnahme)** · 0 %

**NEM · P0 · SRV-12 · SRV-P01c · Server Production Readiness, Capacity/Soak/Recovery und Owner-Gates abnehmen** · **Offen**

NET-P10d bleibt kanonische Match/WAN/Fairness-Abnahme; SRV ergänzt betriebliche Kapazität, Release, Shutdown, Result Outbox, Supervisor und mehrstündige Last. Erste Zielwerte sind Planung, nicht heutige SLO-Messung.

- **1** · G1–G8 inklusive bestehendem 1v1-Gate, danach autorisiertem 6v6 auf unterstützten Maps; NET WAN/Security/Fairness verlinken.
- **2** · Referenzhardware, getrennte Clients, 10min/1h/4h/24h Soak und 1/2/4/8 Match-Prozesse stufenweise prüfen.
- **3** · SRV-T01–28 mit realen Logs, Budget/Queue/Memory/Results, CPU Stall, Dienstfehler, Stop/Crash, Rollback und Reconnect.
- **4** · 60 Hz zunächst P99 ≤8 ms, Start Lateness P99 ≤1 ms, Deadline Miss <0,1% als vorgeschlagene Engineering Gates evaluieren.
- **5** · Sichere Kapazität und Betriebsreserve, Rollback Runbook, bekannte Risiken und separate Owner-Freigabe dokumentieren.

**Abnahme:** G6–G8: gemessene Betriebsstabilität und bestätigte Result Integrity; keine ungeplanten Abbrüche oder unbounded Leaks im definierten Soak; Fleet erst danach.

**Abhängigkeiten:** ENG · P0 · SRV-12 · Server Runtime-, Scheduler- und unabhängige SDK-/Package-Gates abnehmen; NEM · P1 · SRV-07 · CPU Scheduling und Multi-Process Capacity Benchmark durchführen; NEM · P1 · SRV-09 · systemd Host Supervisor, Berechtigungs- und Shutdown-Profil pilotieren; NEM · P1 · SRV-08 · Runtime-Failure-Klassifikation und begrenzte Management-Hooks integrieren; NEM · P0 · SRV-04 · Playing Disconnect und Reconnect als Match-Policy integrieren; ENG · P1 · SRV-04 · Bounded Result Outbox und idempotente Übergabe vorbereiten; NEM · P1 · SRV-11 · Bestehende Headless Probes zu Server Load Harness erweitern; STU · P1 · SRV-11 · Server Inspector und Local Host Launcher in Diagnostics integrieren; NEM · P0 · NET-12 · NET-P10d · Match/WAN/Fairness- und Langzeit-Abnahme durchführen; NEM · P0 · Reproduzierbaren vollständigen Match-Test erstellen/prüfen; NEM · P0 · Facility mit zwei echten Clients manuell abnehmen; NEM · P2 · 6v6 und weitere Modi entscheiden

**Quelle:** [game/src/net/FacilityMatch.cpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/net/FacilityMatch.cpp) · [tests/hosted_match.py](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/tests/hosted_match.py) · [docs/recovery/PROGRESS.md#L1447-L1472](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/docs/recovery/PROGRESS.md#L1447-L1472) · [docs/recovery/ROADMAP.md](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/docs/recovery/ROADMAP.md) · [.github/workflows/ci.yml](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/.github/workflows/ci.yml)

↳ [NEM · P0 · SRV-12 · SRV-P01c · Server Production Readiness, Capacity/Soak/Recovery und Owner-Gates abnehmen](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/SRV.md#nem-c9fdbf0f)
G6–G8: gemessene Betriebsstabilität und bestätigte Result Integrity; keine ungeplanten Abbrüche oder unbounded Leaks im definierten Soak; Fleet erst danach.

---

### 🏁 Release Gates (vorgeschlagen, neue Abnahme offen)

- [ ] G1 · Exact Revision: Engine/Game/Consumer-Pin, Build/Dependencies und Gameplay Manifest
- [ ] G2 · Simulation Contracts: PHY/MOV/NET/AST, gemeinsame Replay-Parität
- [ ] G3 · Hosted Match: externe Clients, vollständiger 1v1/6v6 Result Consensus
- [ ] G4 · Independent Package: clean Linux Release, echte Link-/Runtime-Abhängigkeiten
- [ ] G5 · Failure Recovery: Lobby/Disconnect/Shutdown/Result/Restart
- [ ] G6 · Performance: isolierte Referenzhardware, CPU/RSS/Tick/Scheduler und Capacity
- [ ] G7 · WAN Acceptance: unabhängige Maschinen, reale und reproduzierbare Bedingungen
- [ ] G8 · Production Review: Security, Betrieb, Gameplay-Fairness und Owner-Freigabe

**Benchmark-Matrix:** 2/4/12 Spieler (unterstützter Roster), 60/90/120/128 Hz (getrennt, 60 Baseline), 1/2/4/8 parallele Prozesse, Dev Range/Outer Facility/Helion/Nysa, Greybox bis komplexe gekochte Collision, NET Condition Matrix, 10min/1h/4h/24h, lokale Entwicklung/Dedicated VM/Bare Metal, Linux/Windows Release, CPU Stall/Dienst-/Prozessfehler. Nicht jede Kombination in PR-CI: Unit/Determinism/Process Integration schnell; Hardware-/WAN-/Soak-/Deployment-Gates separat. `hosted_match.py` prüft sechs Runden inklusive 12 Spieler, Ready withholding, kontrollierte Loss/Delay, negative CLI, fehlende Map und Layout Mismatch. `over_budget` wird dort auf gültige Zählergrenzen geprüft, nicht auf Production-SLO. Bestehende Tests erhalten; keine erfolgreichen funktionalen Checks in Performance- oder Owner-Nachweise umdeuten.

| Metrik | Vorgeschlagener 60-Hz-Gate-Kandidat |
| --- | --- |
| Gesamt-Tick-Work P99 | ≤8 ms |
| Start Lateness P99 | ≤1 ms |
| Deadline-Miss-Rate | <0,1 % |
| Unbehandelte Rebases | 0 |
| Ungeplante Abbrüche im definierten Soak | 0 |
| Verlorene finalisierte Results | 0 |
| Unbounded Queue-/Memory-Wachstum | 0 |

Diese Ziele sind nicht gemessen; konkrete Hardware, Map, Workload, Failure Conditions, Measurement Window und zulässige Betriebsreserve festlegen. 120/128 Hz erst nach neu gemessenen Gates. Keine ungeprüfte öffentliche Deployment-Freigabe. Vorhandenes NET-P10d Match/WAN/Fairness Gate und manuelle 1v1-Abnahme bleiben kanonisch; SRV fügt betriebliche Nachweise hinzu.

### 🔗 Gemeinsame Arbeitspakete (bereits vorhanden)

↳ [ENG · P0 · AST-06 · Versionierte Asset-Packages und Client-/Server-Closure pilotieren](../../engine/tasks/AST.md#eng-adb82a30)
Gemeinsame kanonische Aufgabe; SRV ergänzt den Server-Consumer und dessen Abnahme, kein neues Konkurrenzsystem.

↳ [ENG · P1 · PHY-10 · PHY-P10a · Cooked Collision Shapes laden und World/Server anbinden](../../engine/tasks/PHY.md#eng-f1fec137)
Gemeinsame kanonische Aufgabe; SRV ergänzt den Server-Consumer und dessen Abnahme, kein neues Konkurrenzsystem.

↳ [STU · P1 · PHY-10 · PHY-P10b · Physics Inspector, Collision Authoring und Debug Draw in vorhandene Views integrieren](../tasks/PHY.md#stu-f1c84b48)
Gemeinsame kanonische Aufgabe; SRV ergänzt den Server-Consumer und dessen Abnahme, kein neues Konkurrenzsystem.

↳ [STU · P1 · MOV-10 · MOV-P10b · Movement Laboratory, Replay Timeline und Profile A/B in Diagnostics](../tasks/MOV.md#stu-cbbad4f3)
Gemeinsame kanonische Aufgabe; SRV ergänzt den Server-Consumer und dessen Abnahme, kein neues Konkurrenzsystem.

↳ [NEM · P0 · NET-03 · Match Compatibility Manifest und Ready-/Lifecycle-Integration](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/NET.md#nem-5f802b07)
Gemeinsame kanonische Aufgabe; SRV ergänzt den Server-Consumer und dessen Abnahme, kein neues Konkurrenzsystem.

↳ [NEM · P1 · NET-10 · NET-P09 · Gameplay-Hitbox-Rig/Gameplay-Pose als Match-Consumer integrieren](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/NET.md#nem-62c563a0)
Gemeinsame kanonische Aufgabe; SRV ergänzt den Server-Consumer und dessen Abnahme, kein neues Konkurrenzsystem.

↳ [NEM · P0 · NET-11 · NET-P10a · Bestehenden UDP-Impairment-Relay für reproduzierbare Profile ausbauen](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/NET.md#nem-ef396702)
Gemeinsame kanonische Aufgabe; SRV ergänzt den Server-Consumer und dessen Abnahme, kein neues Konkurrenzsystem.

↳ [STU · P1 · NET-11 · NET-P10b · Network Diagnostics und Command-/Baseline-Timeline in Studio](../tasks/NET.md#stu-7a762ebb)
Gemeinsame kanonische Aufgabe; SRV ergänzt den Server-Consumer und dessen Abnahme, kein neues Konkurrenzsystem.

↳ [STU · P1 · NET-11 · Historical Gameplay-Pose-/Collision-Overlay im Character/Diagnostics Workspace](../tasks/NET.md#stu-ffeb98e5)
Gemeinsame kanonische Aufgabe; SRV ergänzt den Server-Consumer und dessen Abnahme, kein neues Konkurrenzsystem.

↳ [NEM · P0 · NET-12 · NET-P10d · Match/WAN/Fairness- und Langzeit-Abnahme durchführen](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/NET.md#nem-ab36ad4a)
Gemeinsame kanonische Aufgabe; SRV ergänzt den Server-Consumer und dessen Abnahme, kein neues Konkurrenzsystem.

**SRV Keywords:** `dedicated-server` · `SRV` · `fixed-tick` · `headless` · `match-lifecycle` · `deployment` · `QA`

---

<a name="kapitel-11"></a>

## 🧭 ANM · Advanced Animation & Rigging Roadmap · 06.12.2026

> **🦴 Bereich 07 · Advanced Animation & Rigging**
>
> Stand 06.12.2026 · Native Skeleton/Clip Runtime, Ozz optional, gemeinsame Project FPS Pose, Hand-IK, Compute Skinning und Studio Preview sind vorhanden. Ziel: allgemeine datengetriebene Rig-/Graph-/Pose-Verträge. Alle neuen ANM-Aufgaben offen. Keine visuelle oder Hardware-Produktionsfreigabe.

- **ANM-00 · Baseline & Diagnostics** · Aktuelle Pose-, Asset- und Performance-Nachweise
- **ANM-01 · Correctness Foundation** · Transformräume, Curves und transaktionale Pose-Auswertung
- **ANM-02 · Skeleton & Rig Assets** · Stable IDs, Mapping, Joint Roles und Constraint-Profile
- **ANM-03 · Sampling & Shared Resources** · Shared immutable Assets und Native/Ozz-Adoption
- **ANM-04 · Animation Graph** · States, Layers, Interruptions, Sync Groups und Events
- **ANM-05 · Advanced Locomotion** · Directional Blend Spaces und vollständige Traversal-Coverage
- **ANM-06 · First-Person Rigging** · Gemeinsame Body-/Arms-Pose, Camera, Hand-IK
- **ANM-07 · Equipment Animation** · Attachments, Grip Profiles, Finger und Action Timeline
- **ANM-08 · Skinning & Performance** · LOD, Pose Scheduling, GPU-Consumer und Scratch
- **ANM-09 · Gameplay & Network Pose** · Headless Pose und gemeinsame NET-Zeitbasis
- **ANM-10 · Studio Animation Tools** · Rig Designer, Timeline, Retargeting, Graph
- **ANM-11 · Advanced Technology R&D** · Warping, Inertialization, Motion Matching
- **ANM-12 · Production Acceptance** · Technische, visuelle, Hardware- und Consumer-Gates

- **ANM neue eigene Tasks (0/5, Status-Momentaufnahme)** · 0 %

### 🧩 Zehn übergeordnete Agent-Packages

**ANM-P01 — Pose Correctness & Failure Recovery**

Transform, curves, transactional runtime und Game sample abort zuerst.

- **ANM-00 · First-/Third-Person Asset- und Contact-Baseline sichern** · NEM · P0
- **ANM-01 · Skinning Transformräume und Normal-/Tangent-Vertrag absichern** · ENG · P0
- **ANM-01 · Cubic-Spline-Treue und segmentbezogene Clip Validation herstellen** · ENG · P0
- **ANM-01 · Native Pose-Auswertung transaktional und revisionssicher machen** · ENG · P0
- **ANM-01 · SamplePending-Lifecycle und Remote Failure Recovery korrigieren** · NEM · P0
- **ANM-12 · Animation-/Rigging-Contract und SDK-/GPU-Acceptance abnehmen** · ENG · P0

**ANM-P02 — Interruptible Transitions**

Aktive Fades sauber unterbrechen und Zeit/Events vereinheitlichen.

- **ANM-04 · Interruptible Crossfade vom aktuellen Pose-Zustand entwickeln** · ENG · P0
- **ANM-04 · Logische Character Animation und tatsächliche Clip-Zeit zusammenführen** · NEM · P0

**ANM-P03 — Rig Profile Foundation**

Semantische Mapping-/Palette-/Asset-Definitionen, zwei reale Rig-Varianten.

- **ANM-02 · Versioniertes Skeleton-/RigDefinition-Schema und semantische IDs definieren** · ENG · P0
- **ANM-02 · Pose Hierarchy von Deformation Palette und Skin Mapping trennen** · ENG · P1
- **ANM-02 · A1- und Project-Rig-spezifische Daten in Rig Profiles migrieren** · NEM · P0

**ANM-P04 — Shared Clip Assets & Ozz Adoption**

Messbare Native/Ozz-Parität, shared leases, AST Cooker.

- **ANM-00 · Animation Asset-, Pose- und Backend-Baseline erfassen** · ENG · P0
- **ANM-03 · Immutable AnimationAsset und per-Actor Sampling/Pose State implementieren** · ENG · P1
- **ANM-03 · Native/Ozz-Sampling-Fassade und Qualitätsbenchmark integrieren** · ENG · P1
- **ANM-03 · Bestehende Character-Cooker an AST Animation-Cook-Vertrag anbinden** · NEM · P1

**ANM-P05 — Locomotion Blend Spaces & Sync**

Typisierte Graphs/Layers/Sync und echte authored Movement Coverage.

- **ANM-04 · Typisierten Animation Graph mit State Machine und Pose Cache entwickeln** · ENG · P1
- **ANM-04 · Override/Additive Layers, Sync Groups und Joint Masks kompilieren** · ENG · P1
- **ANM-05 · Explizite Animation Clip Semantics und fehlende Traversal Assets inventarisieren** · NEM · P1
- **ANM-05 · 1D/2D Locomotion Blend Spaces und Phase-Sync entwickeln** · ENG · P1
- **ANM-05 · Nemisis Locomotion-/Traversal-Pose-Policy an Movement States anbinden** · NEM · P1

**ANM-P06 — First-Person Constraints**

General Limb/IK, shared FPS pose, feet/contacts, tatsächliche Visual Acceptance.

- **ANM-06 · Generischen Limb-/Aim-Constraint-Vertrag auf bestehender IK aufbauen** · ENG · P0
- **ANM-06 · Project-/A1-Hand-Constraints auf gemeinsamen Rig-Vertrag migrieren** · NEM · P0
- **ANM-06 · Gemeinsame Body-/Arms-/Eye-/Equipment Pose Publication konsolidieren** · NEM · P0
- **ANM-06 · Foot Contact, Pelvis Compensation und Support-relative IK entwickeln** · ENG · P1
- **ANM-12 · Nemisis First-/Third-Person und 6v6 Animation Production Acceptance** · NEM · P0

**ANM-P07 — Grip-/Equipment-Asset-Integration**

Gemeinsame mount/contact profiles, action/pose library.

- **ANM-07 · GripProfile zu versioniertem Attachment-/Constraint-Asset erweitern** · ENG · P1
- **ANM-07 · Nemisis Equipment-Presentation auf gemeinsame Grip-/Socket-Verträge umstellen** · NEM · P1
- **ANM-07 · Pose Library und gemeinsame Equipment Action Timeline integrieren** · NEM · P1

**ANM-P08 — GPU Skinning & Animation LOD**

RND-Consumer, scratch, budget scheduler und Jobs.

- **ANM-08 · Skinned PoseRevision, Palette Mapping und GPU-Fallback-Consumer härten** · ENG · P1
- **ANM-08 · Pose Scratch, vorbereitete Indices und Dirty Subtree Evaluation benchmarken** · ENG · P1
- **ANM-08 · Animation LOD und budgetierten Actor-Scheduler definieren** · ENG · P1
- **ANM-08 · Actor-basierte Animation Jobs an gemeinsamen Core-Scheduler anbinden** · ENG · P1
- **ANM-08 · Local/Remote Animation Budgets und GPU-/CPU-Fallbacks im Game messen** · NEM · P1

**ANM-P09 — Gameplay Pose & Network Timeline**

Canonical headless sampler und bestehende NET-197/208 Consumer.

- **ANM-09 · Reduzierten Headless Gameplay-Pose-Compiler und Sampler bereitstellen** · ENG · P1
- **ANM-09 · ANM Consumer der gemeinsamen NET Presentation Timeline implementieren** · NEM · P1
- **ANM-09 · Gameplay Pose in NET Hitbox-/SRV-Consumer anbinden** · NEM · P1

**ANM-P10 — Studio Authoring & Advanced R&D**

Bestehende Workspaces erweitern; Retarget/Graph; Warping/Motion Matching nur Pilot.

- **ANM-10 · Character Rig Designer mit semantischen Joints und Constraints erweitern** · STU · P1
- **ANM-10 · Persistente Pose Library, Clip Timeline und Sync-/Event-Marker authoren** · STU · P1
- **ANM-10 · Offline Retargeting Map und Reference-Pose-Transfer entwickeln** · ENG · P1
- **ANM-10 · Animation Graph, Blend Space und Retarget Preview in bestehenden Views integrieren** · STU · P1
- **ANM-10 · Gemeinsame Pose-, Skinning- und IK-Diagnostics im Character Workspace** · STU · P1
- **ANM-11 · Stride-/Orientation-/Motion-Warping und Inertialization als bounded Pilot prüfen** · ENG · P2
- **ANM-11 · Motion Matching und weitere Rig-Technologien als getrennte Research-Kandidaten evaluieren** · ENG · P2
- **ANM-12 · Studio-to-Game Rig-/Animation-Authoring-Acceptance durchführen** · STU · P1

---

### ANM-02 · Skeleton & Rig Assets

**Ziel:** Stable IDs, Mapping, Joint Roles und Constraint-Profile.

**Gate:** Zwei reale Rig-Varianten ohne neue Solver-Sondernamen.

**Projektübergreifende Consumer / Foundation:**

↳ [ENG · P0 · ANM-02 · ANM-P03a · Versioniertes Skeleton-/RigDefinition-Schema und semantische IDs definieren](../../engine/tasks/ANM.md#eng-baeefb6c)
Gemeinsamer nativer ANM Task; Umsetzung beim ausgewiesenen Owner.

---

### ANM-04 · Animation Graph

**Ziel:** States, Layers, Interruptions, Sync Groups und Events.

**Gate:** Responsive, kontinuierliche Übergänge und gemeinsame Zeitbasis.

**Projektübergreifende Consumer / Foundation:**

↳ [ENG · P1 · ANM-04 · ANM-P05a · Typisierten Animation Graph mit State Machine und Pose Cache entwickeln](../../engine/tasks/ANM.md#eng-7a8e7934)
Gemeinsamer nativer ANM Task; Umsetzung beim ausgewiesenen Owner.

↳ [ENG · P1 · ANM-04 · ANM-P05b · Override/Additive Layers, Sync Groups und Joint Masks kompilieren](../../engine/tasks/ANM.md#eng-432dd483)
Gemeinsamer nativer ANM Task; Umsetzung beim ausgewiesenen Owner.

---

### ANM-05 · Advanced Locomotion

**Ziel:** Directional Blend Spaces und vollständige Traversal-Coverage.

**Gate:** Authoring-Nachweise, Foot Contacts und Movement-Parität.

**Projektübergreifende Consumer / Foundation:**

↳ [ENG · P1 · ANM-05 · ANM-P05d · 1D/2D Locomotion Blend Spaces und Phase-Sync entwickeln](../../engine/tasks/ANM.md#eng-fc48d878)
Gemeinsamer nativer ANM Task; Umsetzung beim ausgewiesenen Owner.

---

### ANM-06 · First-Person Rigging

**Ziel:** Gemeinsame Body-/Arms-Pose, Camera, Hand-IK.

**Gate:** Gültige Kontakte und visuell abgenommene schnelle Zustandswechsel.

**Projektübergreifende Consumer / Foundation:**

↳ [ENG · P0 · ANM-06 · ANM-P06a · Generischen Limb-/Aim-Constraint-Vertrag auf bestehender IK aufbauen](../../engine/tasks/ANM.md#eng-78637942)
Gemeinsamer nativer ANM Task; Umsetzung beim ausgewiesenen Owner.

---

### ANM-07 · Equipment Animation

**Ziel:** Attachments, Grip Profiles, Finger und Action Timeline.

**Gate:** Wiederverwendbare Datenverträge und keine unabhängigen Action Clocks.

**Projektübergreifende Consumer / Foundation:**

↳ [ENG · P1 · ANM-07 · ANM-P07a · GripProfile zu versioniertem Attachment-/Constraint-Asset erweitern](../../engine/tasks/ANM.md#eng-7f64a097)
Gemeinsamer nativer ANM Task; Umsetzung beim ausgewiesenen Owner.

---

### ANM-08 · Skinning & Performance

**Ziel:** LOD, Pose Scheduling, GPU-Consumer und Scratch.

**Gate:** 6v6-Budget, korrekte GPU-/CPU-Fallbacks.

**Projektübergreifende Consumer / Foundation:**

↳ [ENG · P1 · ANM-08 · ANM-P08a · Skinned PoseRevision, Palette Mapping und GPU-Fallback-Consumer härten](../../engine/tasks/ANM.md#eng-40870f5e)
Gemeinsamer nativer ANM Task; Umsetzung beim ausgewiesenen Owner.

↳ [ENG · P1 · ANM-08 · ANM-P08c · Animation LOD und budgetierten Actor-Scheduler definieren](../../engine/tasks/ANM.md#eng-7a32ba31)
Gemeinsamer nativer ANM Task; Umsetzung beim ausgewiesenen Owner.

---

### ANM-09 · Gameplay & Network Pose

**Ziel:** Headless Pose und gemeinsame NET-Zeitbasis.

**Gate:** Gameplay unabhängig von Render-LOD, Framerate und kosmetischen Layers.

**Projektübergreifende Consumer / Foundation:**

↳ [ENG · P1 · ANM-09 · ANM-P09a · Reduzierten Headless Gameplay-Pose-Compiler und Sampler bereitstellen](../../engine/tasks/ANM.md#eng-082833bf)
Gemeinsamer nativer ANM Task; Umsetzung beim ausgewiesenen Owner.

---

### ANM-10 · Studio Animation Tools

**Ziel:** Rig Designer, Timeline, Retargeting, Graph.

**Gate:** Validierter nondestruktiver Studio-to-Game-Roundtrip.

- **Neue eigene ANM-10 Tasks (0/4, Momentaufnahme)** · 0 %

**STU · P1 · ANM-10 · ANM-P10a · Character Rig Designer mit semantischen Joints und Constraints erweitern** · **Offen**

Studio besitzt Character Preview, Hierarchy/Joint Search, temporäre Translation, sockets und grip editor; keine vollständige persistente Control Rig Runtime.

- **1** · Vorhandene Character-/Animation-Tabs nutzen, keine neue Top-Level-Workspace-Shell.
- **2** · Semantic Joint/Role, Limb Chain, Pole/Joint Limits, Palm-/Socket-Frames und residual overlay bearbeiten.
- **3** · Rig validation und reference pose/skin weights anzeigen; keine zerstörerische Mutation des Source GLB.
- **4** · Undo/Redo, revisioned save/revert, dirty-state Schutz und invalid/missing constraint diagnostics ergänzen.
- **5** · Zwei reale Rig Profiles in Studio authoren und mit Game Runtime Roundtrip validieren.

**Abnahme:** ANM-T15/T17/T28; editierbare persistente RigDefinition mit gemeinsamem Consumer.

**Abhängigkeiten:** ENG · P0 · ANM-02 · Versioniertes Skeleton-/RigDefinition-Schema und semantische IDs definieren; ENG · P0 · ANM-06 · Generischen Limb-/Aim-Constraint-Vertrag auf bestehender IK aufbauen; ENG · P1 · ANM-07 · GripProfile zu versioniertem Attachment-/Constraint-Asset erweitern; STU · P0 · #128 Grip-Offsets am Kandidaten prüfen; STU · P1 · AST-09 · Content Import Wizard und transaktionalen Reimport integrieren

**Quellen:** [tools/world_editor/workspaces/character/CharacterPreview.cpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/workspaces/character/CharacterPreview.cpp) · [tools/world_editor/workspaces/character/CharacterWorkspace.cpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/workspaces/character/CharacterWorkspace.cpp) · [tools/world_editor/workspaces/character/CharacterGrip.cpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/workspaces/character/CharacterGrip.cpp) · [tools/world_editor/workspaces/character/CharacterGripInspector.cpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/workspaces/character/CharacterGripInspector.cpp) · [tools/world_editor/CMakeLists.txt](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/CMakeLists.txt)

↳ [STU · P1 · ANM-10 · ANM-P10a · Character Rig Designer mit semantischen Joints und Constraints erweitern](../tasks/ANM.md#stu-b0b70845)
ANM-T15/T17/T28; editierbare persistente RigDefinition mit gemeinsamem Consumer.

**STU · P1 · ANM-10 · ANM-P10b · Persistente Pose Library, Clip Timeline und Sync-/Event-Marker authoren** · **Offen**

Timeline zeigt imported Tracks und scrubbt; WorkingPose temporär. Keyframe-/Marker-Authoring ist Ziel, kein vorhandenes vollständiges Feature.

- **1** · Pose Edits nondestruktiv als versionierte Pose Library speichern, Local/Global spaces explizit wählen.
- **2** · Timeline track editing, normalized marker/notify, interpolation preview und undo/redo hinzufügen.
- **3** · Authored und Gameplay-Events unterscheiden; event identity und invalid range sichtbar machen.
- **4** · Clip/Mask/Action Profile export mit AST-Cook-Rezept und stable Joint IDs verbinden.
- **5** · Save/reopen/reimport, Cancel, invalid curves und Game playback gegen dieselbe Revision testen.

**Abnahme:** ANM-T05/T09/T11/T25/T28; persistenter Authoring-Roundtrip statt nur Preview-Edit.

**Abhängigkeiten:** ENG · P1 · ANM-04 · Override/Additive Layers, Sync Groups und Joint Masks kompilieren; NEM · P0 · ANM-04 · Logische Character Animation und tatsächliche Clip-Zeit zusammenführen; STU · P1 · ANM-10 · Character Rig Designer mit semantischen Joints und Constraints erweitern

**Quellen:** [tools/world_editor/workspaces/character/CharacterTimeline.cpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/workspaces/character/CharacterTimeline.cpp) · [tools/world_editor/workspaces/character/CharacterPreview.cpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/workspaces/character/CharacterPreview.cpp) · [engine/src/animation/AnimationClip.cpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/animation/AnimationClip.cpp) · [game/src/player/PlayerAnimation.cpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/player/PlayerAnimation.cpp)

↳ [STU · P1 · ANM-10 · ANM-P10b · Persistente Pose Library, Clip Timeline und Sync-/Event-Marker authoren](../tasks/ANM.md#stu-068e3554)
ANM-T05/T09/T11/T25/T28; persistenter Authoring-Roundtrip statt nur Preview-Edit.

**STU · P1 · ANM-10 · ANM-P10d · Animation Graph, Blend Space und Retarget Preview in bestehenden Views integrieren** · **Offen**

Graph Editor, Blend Space und Retargeting sind Zieltechnologie. Bestehende Character-/Animation-Workspaces und Content Browser bleiben.

- **1** · Typed node palette, connection validation, graph compiler diagnostics und graph parameters im Inspector.
- **2** · 1D/2D Blend Space mit sample points, weights, synced phase und live locomotion preview.
- **3** · Source/target side-by-side, semantic mapping, rest pose alignment und contact error overlay.
- **4** · Graph/Retarget profile save/reopen/undo mit AST cooking und tatsächlichem runtime backend.
- **5** · Invalid cycles, missing assets, stale revisions und UI/Native-Roundtrip-Gates testen.

**Abnahme:** ANM-T10/T13/T28; keine editor-only graph/sampler-Implementierung neben der Runtime.

**Abhängigkeiten:** STU · P1 · ANM-10 · Character Rig Designer mit semantischen Joints und Constraints erweitern; STU · P1 · ANM-10 · Persistente Pose Library, Clip Timeline und Sync-/Event-Marker authoren; ENG · P1 · ANM-04 · Typisierten Animation Graph mit State Machine und Pose Cache entwickeln; ENG · P1 · ANM-05 · 1D/2D Locomotion Blend Spaces und Phase-Sync entwickeln; ENG · P1 · ANM-10 · Offline Retargeting Map und Reference-Pose-Transfer entwickeln

**Quellen:** [tools/world_editor/workspaces/character/CharacterWorkspace.cpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/workspaces/character/CharacterWorkspace.cpp) · [tools/world_editor/workspaces/character/CharacterTimeline.cpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/workspaces/character/CharacterTimeline.cpp) · [tools/world_editor/workspaces/character/CharacterPreview.cpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/workspaces/character/CharacterPreview.cpp) · [tools/world_editor/CMakeLists.txt](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/CMakeLists.txt)

↳ [STU · P1 · ANM-10 · ANM-P10d · Animation Graph, Blend Space und Retarget Preview in bestehenden Views integrieren](../tasks/ANM.md#stu-2dd18a4b)
ANM-T10/T13/T28; keine editor-only graph/sampler-Implementierung neben der Runtime.

**STU · P1 · ANM-10 · ANM-P10e · Gemeinsame Pose-, Skinning- und IK-Diagnostics im Character Workspace** · **Offen**

Studio skinnt CPU-Preview; soll gemeinsame Runtime und RND-Consumer nutzen. NET-213 besitzt historische Gameplay Pose Overlay, MOV-178 Replay Lab.

- **1** · Preview-CPU-Pfad als Referenz erhalten und optional gemeinsamen GPU-Palette-Consumer nutzen.
- **2** · Joint/palette/pose revision, clip phase, IK residual/iterations, fallback/LOD und per-system timings anzeigen.
- **3** · Normal/tangent, weights, invalid socket/scale und temporal pose preview overlays integrieren.
- **4** · Gemeinsame NET/MOV Replay/History-Inspectors referenzieren statt doppelte Tools.
- **5** · Native viewport/HiDPI/focus/save-roundtrip und matching Game capture auf tatsächlichem Kandidat prüfen.

**Abnahme:** ANM-T22/T23/T28; gemeinsame Engine-Consumer und getrennte visuelle Studio-Abnahme.

**Abhängigkeiten:** STU · P1 · ANM-10 · Character Rig Designer mit semantischen Joints und Constraints erweitern; ENG · P1 · ANM-08 · Skinned PoseRevision, Palette Mapping und GPU-Fallback-Consumer härten; ENG · P1 · ANM-08 · Animation LOD und budgetierten Actor-Scheduler definieren; STU · P1 · NET-11 · Historical Gameplay-Pose-/Collision-Overlay im Character/Diagnostics Workspace; STU · P1 · MOV-10 · MOV-P10b · Movement Laboratory, Replay Timeline und Profile A/B in Diagnostics

**Quellen:** [tools/world_editor/workspaces/character/CharacterPreview.cpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/workspaces/character/CharacterPreview.cpp) · [tools/world_editor/workspaces/character/CharacterWorkspace.cpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/workspaces/character/CharacterWorkspace.cpp) · [tools/world_editor/workspaces/character/CharacterGrip.cpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/workspaces/character/CharacterGrip.cpp) · [engine/src/render/vulkan/resources/mesh/GpuMeshSkinningResources.cpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/render/vulkan/resources/mesh/GpuMeshSkinningResources.cpp)

↳ [STU · P1 · ANM-10 · ANM-P10e · Gemeinsame Pose-, Skinning- und IK-Diagnostics im Character Workspace](../tasks/ANM.md#stu-8a2346e1)
ANM-T22/T23/T28; gemeinsame Engine-Consumer und getrennte visuelle Studio-Abnahme.

**Projektübergreifende Consumer / Foundation:**

↳ [ENG · P1 · ANM-10 · ANM-P10c · Offline Retargeting Map und Reference-Pose-Transfer entwickeln](../../engine/tasks/ANM.md#eng-b52d4ecf)
Gemeinsamer nativer ANM Task; Umsetzung beim ausgewiesenen Owner.

---

### ANM-12 · Production Acceptance

**Ziel:** Technische, visuelle, Hardware- und Consumer-Gates.

**Gate:** Keine behauptete AAA-Freigabe ohne alle erforderlichen Nachweise.

- **Neue eigene ANM-12 Tasks (0/1, Momentaufnahme)** · 0 %

**STU · P1 · ANM-12 · ANM-P10h · Studio-to-Game Rig-/Animation-Authoring-Acceptance durchführen** · **Offen**

Bestehendes #128 Grip-Editing gemergt, Consumer-/Native-Gates getrennt. Separater Software-Vulkan-Roundtrip fehlgeschlagen; nicht automatisch ANM-Regression.

- **1** · Import→Rig Mapping→Constraint→Pose/Clip→Graph→Cook→Game Preview vollständigen Roundtrip testen.
- **2** · Save/reopen/reimport, dirty/undo/cancel, incompatible revision und invalid mapping negativ prüfen.
- **3** · Native UI, viewport/HiDPI, focus, timeline und grip inspector auf tatsächlicher Hardware prüfen.
- **4** · Bestehenden fehlgeschlagenen Studio-Roundtrip separat reproduzieren und Ursache nicht ohne Beleg ANM zuschreiben.
- **5** · Game/Studio gemeinsame Pose-/Socket-/Contact-Oracles und Owner-Review dokumentieren.

**Abnahme:** ANM-T17/T28; funktionaler und nativer visueller Roundtrip an exakt gepinntem Consumer.

**Abhängigkeiten:** STU · P1 · ANM-10 · Animation Graph, Blend Space und Retarget Preview in bestehenden Views integrieren; STU · P1 · ANM-10 · Gemeinsame Pose-, Skinning- und IK-Diagnostics im Character Workspace; ENG · P0 · ANM-12 · Animation-/Rigging-Contract und SDK-/GPU-Acceptance abnehmen; STU · P0 · Native Owner-/HiDPI-Abnahme durchführen; STU · P0 · #128 Grip-Offsets am Kandidaten prüfen

**Quellen:** [tools/world_editor/workspaces/character/CharacterPreview.cpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/workspaces/character/CharacterPreview.cpp) · [tools/world_editor/workspaces/character/CharacterTimeline.cpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/workspaces/character/CharacterTimeline.cpp) · [tools/world_editor/workspaces/character/CharacterGripInspector.cpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/workspaces/character/CharacterGripInspector.cpp) · [tools/world_editor/CMakeLists.txt](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/CMakeLists.txt)

↳ [STU · P1 · ANM-12 · ANM-P10h · Studio-to-Game Rig-/Animation-Authoring-Acceptance durchführen](../tasks/ANM.md#stu-e47c85dd)
ANM-T17/T28; funktionaler und nativer visueller Roundtrip an exakt gepinntem Consumer.

**Projektübergreifende Consumer / Foundation:**

↳ [ENG · P0 · ANM-12 · ANM-P01f · Animation-/Rigging-Contract und SDK-/GPU-Acceptance abnehmen](../../engine/tasks/ANM.md#eng-d251e29a)
Gemeinsamer nativer ANM Task; Umsetzung beim ausgewiesenen Owner.

---

### 🏁 Technische Abnahme und Performance · offene Planung

> **Keine bereits erreichten Budgets**
>
> Ziel 165 FPS = 6,06 ms/frame. Folgende Werte sind ambitionierte Planungskandidaten für definierte 6v6-Release-Hardware, echte Asset/Map-Revision, CPU/GPU- und NET-Workload. Keine P99-Summen als gemessene Frame Time. Historische Belege getrennt; die tatsächliche aktuelle Baseline muss noch erfasst werden.

- **Local Presentation Pose + wichtige IK CPU P99** · ≤ 0,40 ms (Ziel)
- **Remote Animation Jobs critical path CPU P99** · ≤ 0,70 ms (Ziel)
- **Palette prep/submission CPU P99** · ≤ 0,15 ms (Ziel)
- **GPU skinning 6v6** · ≤ 0,35 ms (Ziel)
- **Unbeabsichtigte doppelte Evaluations / ungültige published revisions** · 0 im definierten Test
- **Fehlende required sockets / dauerhaft pending samples** · 0 im definierten Test

- [ ] G1 · Exact revision & Asset Manifest: Engine/Game/Studio-Pin, rig/skeleton/clip/cook/source hashes, hardware/build/seed
- [ ] G2 · Transform/Curve/Transaction Contracts: native, glTF, analytic CPU/GPU, invalid and reimport
- [ ] G3 · Native/Ozz & Constraint Parity: joint/socket/vertex/contact errors, runtimeBytes, P99
- [ ] G4 · Movement and First-/Third-Person: authored coverage, rapid transitions, real A1/Project contact and visual owner gate
- [ ] G5 · 6v6 GPU/CPU & LOD: measured current/previous pose, pressure/fallback, near/far/offscreen, frame hitches
- [ ] G6 · Headless/NET Gameplay Pose: shared tick/life/revision, LOD-independent history, common PHY queries
- [ ] G7 · Studio-to-Game: persistent rig/clip/graph/retarget/grip, clean cook/reopen/native UI acceptance
- [ ] G8 · Production Review: actual matched hardware/visual/runtime/SDK gates and documented limitations

Matrix: local FPS, 1v1, 6v6, dense synthetic actors; 30/60/144/165/240 render FPS, normal/hitch/catch-up; same fixed tick (60 Hz baseline), local/remote 30/15 Hz cadence, near/far/offscreen, A1/Project/source/target/observer, in-place/traversal, native/Ozz optional OFF/ON, CPU/GPU and pressure, Windows/Linux Release, clean SDK, NET impairment profiles. Benchmarks: sampling, blending, hierarchy, IK (residual/iterations), palette, CPU skin, upload, GPU dispatch, vertex count/allocated bytes, update/age/duplicate calls, P50/P95/P99/max and actual hardware; matched content and quality, no unbounded memory. Separate technical, artist/owner, physical GPU and headless tests.

### 🔗 Kanonische gemeinsame Arbeitspakete

↳ [STU · P0 · Native Owner-/HiDPI-Abnahme durchführen](../tasks/BASE.md#stu-01348655)
Gemeinsame kanonische Aufgabe; ANM ergänzt ausschließlich seinen Consumer-Vertrag.

↳ [STU · P0 · #128 Grip-Offsets am Kandidaten prüfen](../tasks/BASE.md#stu-d356f998)
Gemeinsame kanonische Aufgabe; ANM ergänzt ausschließlich seinen Consumer-Vertrag.

↳ [ENG · P1 · RND-06 · First-/Third-Person Rendering und Skinning-Presentation optimieren](../../engine/tasks/RND.md#eng-f7ba1998)
Gemeinsame kanonische Aufgabe; ANM ergänzt ausschließlich seinen Consumer-Vertrag.

↳ [ENG · P1 · AST-05 · Skeleton-/Animation-Assets separat cooken und Kompression prüfen](../../engine/tasks/AST.md#eng-5060b20d)
Gemeinsame kanonische Aufgabe; ANM ergänzt ausschließlich seinen Consumer-Vertrag.

↳ [ENG · P0 · AST-07 · Typisierte Asset Handles, Revisionen und CPU-Leases entwickeln](../../engine/tasks/AST.md#eng-dd651d0b)
Gemeinsame kanonische Aufgabe; ANM ergänzt ausschließlich seinen Consumer-Vertrag.

↳ [ENG · P1 · AST-07 · Transaktionalen Reimport und Hot Reload mit Revision Swap entwickeln](../../engine/tasks/AST.md#eng-b3510e93)
Gemeinsame kanonische Aufgabe; ANM ergänzt ausschließlich seinen Consumer-Vertrag.

↳ [STU · P1 · AST-09 · Content Import Wizard und transaktionalen Reimport integrieren](../tasks/AST.md#stu-c12af618)
Gemeinsame kanonische Aufgabe; ANM ergänzt ausschließlich seinen Consumer-Vertrag.

↳ [ENG · P0 · PHY-03 · Gemeinsame Ray-/Shape-/Overlap-Query-API mit Filter und Fehlerstatus schneiden](../../engine/tasks/PHY.md#eng-d7a18692)
Gemeinsame kanonische Aufgabe; ANM ergänzt ausschließlich seinen Consumer-Vertrag.

↳ [ENG · P1 · MOV-09 · Movement Events, Presentation Dedup und Animation-/Audio-Vertrag definieren](../../engine/tasks/MOV.md#eng-fc60e4e4)
Gemeinsame kanonische Aufgabe; ANM ergänzt ausschließlich seinen Consumer-Vertrag.

↳ [STU · P1 · MOV-10 · MOV-P10b · Movement Laboratory, Replay Timeline und Profile A/B in Diagnostics](../tasks/MOV.md#stu-cbbad4f3)
Gemeinsame kanonische Aufgabe; ANM ergänzt ausschließlich seinen Consumer-Vertrag.

↳ [NEM · P1 · NET-06 · NET-P06b · Remote Root, Animation und Equipment auf eine Timeline bringen](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/NET.md#nem-1a21371b)
Gemeinsame kanonische Aufgabe; ANM ergänzt ausschließlich seinen Consumer-Vertrag.

↳ [STU · P1 · NET-11 · Historical Gameplay-Pose-/Collision-Overlay im Character/Diagnostics Workspace](../tasks/NET.md#stu-ffeb98e5)
Gemeinsame kanonische Aufgabe; ANM ergänzt ausschließlich seinen Consumer-Vertrag.

**ANM Keywords:** `animation` · `rigging` · `ANM` · `ozz` · `skinning` · `pose` · `constraints` · `studio` · `QA`

---

---

<a name="kapitel-12"></a>

## 🎮 Bereich 08 · Advanced Gameplay Framework

**Stand: Analyse 06.12.2026, Planung offen.** Audit 06.12.2026 · Novacore `b1d639714f68d0d472e1cf8e9c56786522a390ef` · Nemisis `2abcee7e51987c221c7bb60c9b6f2874d54ce116` · Game-Consumer-Pin `4957f2de14a10a8a49c74bc18d77e3904e5375bf` (aus bisherigen Pin-Prüfungen; Engine main ≠ Consumer).

- **Neue Tasks in Novacore Studio** · 5
- **GPL gesamt** · 47 Tasks · 20 Befunde · 30 Regressionen
- **Neue GPL-Tasks erledigt** · 0/47 · Status-Momentaufnahme

- **GPL · neue Tasks Novacore Studio (0/5)** · 0 %

**Keine neuen Builds, Gameplay-Replays, Performance-/WAN-/Owner-Abnahmen.** Bestehende Nachweise und Status bleiben erhalten.

<a name="kapitel-13"></a>

## 🧭 GPL-00–12 · Entwicklungsreihenfolge

- **GPL-00** · Baseline & Gameplay Diagnostics
- **GPL-01** · Correctness Foundation
- **GPL-02** · Gameplay Definitions
- **GPL-03** · Character Framework
- **GPL-04** · Attributes & Effects
- **GPL-05** · Ability Framework
- **GPL-06** · Inventory & Equipment
- **GPL-07** · World Interaction
- **GPL-08** · Gameplay Rules & Events
- **GPL-09** · Prediction & Replication
- **GPL-10** · Studio Gameplay Tools
- **GPL-11** · Advanced Gameplay R&D
- **GPL-12** · Production Acceptance

- **GPL-P01 · P0** · Baseline und Local-/Match-Parität
- **GPL-P02 · P0** · Definition Validation und transaktionale Registry
- **GPL-P03 · P0** · Character Lifecycle und Action Permissions
- **GPL-P04 · P0** · Equipment Correctness und Instance Identity
- **GPL-P05 · P1** · Gameplay Tags, Attributes und Effects
- **GPL-P06 · P1** · Generalisierte Ability Runtime
- **GPL-P07 · P1** · Inventory, Attachments und Interaktionen
- **GPL-P08 · P1** · Gameplay Events und Match Rules
- **GPL-P09 · P1** · Prediction- und Replication-Integration
- **GPL-P10 · P2** · Studio Authoring und Production Acceptance

Die Packages sind in kleine native Slices zerlegt; P2 Research nicht vor bestandenem Baseline-/Competitive-Gate. Fachfremde Abhängigkeiten über bestehende IDs.

---

### GPL-00 · Baseline & Gameplay Diagnostics

**Gate:** Identische Regeln und Inputs, getrennte Policy-Unterschiede; Replays mit exakten Pins.

**Gemeinsame Consumer / Abhängigkeiten:** NEM GPL-P01a Gemeinsame Gameplay-Baseline für Training, Private Match und Host erfassen

↳ [NEM · P0 · GPL-00 · GPL-P01a · Gemeinsame Gameplay-Baseline für Training, Private Match und Host erfassen](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/GPL.md#nem-50be4ffe)
Kanonische Cross-Project-Aufgabe; keine Duplikatanlage.

- [ ] Vorbedingungen und Revision prüfen
- [ ] Vertrag implementieren und Regression ausführen
- [ ] Consumer-Gate und offene Owner-Fragen dokumentieren

---

### GPL-01 · Correctness Foundation

**Gate:** Config-/Health-Domäne, transaktionaler Reload, Attachment-Slots, Life-Permissions und Timing.

**Gemeinsame Consumer / Abhängigkeiten:** NEM GPL-P02a Gameplay-Definitionen vor Registry-Mutation vollständig validieren, ENG GPL-P02b Semantisch transaktionalen Gameplay-Reload an AST/Core anbinden, NEM GPL-P02c Attachment-Slots und Host-Kompatibilität lückenlos prüfen, NEM GPL-P04a Gültige Nullwerte im virtuellen Action-State ausdrücklich repräsentieren, NEM GPL-P03a Health-/Damage-Domäne und gültige Life-State-Übergänge absichern, NEM GPL-P03b Explizite Life-State-Action-Permissions im lokalen und Match-Pfad prüfen, NEM GPL-P04b Zeitabhängige virtuelle Equipment-Aktionen an gemeinsamen Tick-Vertrag anbinden

↳ [NEM · P0 · GPL-01 · GPL-P02a · Gameplay-Definitionen vor Registry-Mutation vollständig validieren](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/GPL.md#nem-b942ecc2)
Kanonische Cross-Project-Aufgabe; keine Duplikatanlage.

- [ ] Vorbedingungen und Revision prüfen
- [ ] Vertrag implementieren und Regression ausführen
- [ ] Consumer-Gate und offene Owner-Fragen dokumentieren

---

### GPL-02 · Gameplay Definitions

**Gate:** Versionierte Schemas, kompakte IDs, Tags und AST-Revisionen.

**Gemeinsame Consumer / Abhängigkeiten:** ENG GPL-P02d Typisierte Gameplay Definition Schemas und AST-Handles definieren, ENG GPL-P05a Gameplay Tags und Conditions mit eindeutiger Source-Ownership entwickeln

↳ [ENG · P0 · GPL-02 · GPL-P02d · Typisierte Gameplay Definition Schemas und AST-Handles definieren](../../engine/tasks/GPL.md#eng-edcdf338)
Kanonische Cross-Project-Aufgabe; keine Duplikatanlage.

- [ ] Vorbedingungen und Revision prüfen
- [ ] Vertrag implementieren und Regression ausführen
- [ ] Consumer-Gate und offene Owner-Fragen dokumentieren

---

### GPL-03 · Character Framework

**Gate:** Session/Controller/Life trennen; gemeinsame Gameplay-Systeme in ECS und Match.

**Gemeinsame Consumer / Abhängigkeiten:** ENG GPL-P01b Schmalen GameplayTickContext und gemeinsame System-Ports definieren, ENG GPL-P03c Character-Archetype, Possession und Life-Generation-Vertrag schneiden, NEM GPL-P03d Lokale Reset- und Match-Respawn-Operationen zusammenführen, NEM GPL-P01c Gemeinsame Gameplay-Systeme aus GameApp und MatchArena extrahieren

↳ [ENG · P0 · GPL-03 · GPL-P01b · Schmalen GameplayTickContext und gemeinsame System-Ports definieren](../../engine/tasks/GPL.md#eng-fa7adce2)
Kanonische Cross-Project-Aufgabe; keine Duplikatanlage.

- [ ] Vorbedingungen und Revision prüfen
- [ ] Vertrag implementieren und Regression ausführen
- [ ] Consumer-Gate und offene Owner-Fragen dokumentieren

---

### GPL-04 · Attributes & Effects

**Gate:** Base/Current/Effective, Modifier, Lifetime und Stacking.

**Gemeinsame Consumer / Abhängigkeiten:** ENG GPL-P05b Attribute Set und deterministische Modifier-Aggregation entwickeln, ENG GPL-P05c Bounded Gameplay Effects, Lifetime und Stacking implementieren, NEM GPL-P05d Training- und Match-Health über gemeinsame Effect-Commit-Verträge führen

↳ [ENG · P1 · GPL-04 · GPL-P05b · Attribute Set und deterministische Modifier-Aggregation entwickeln](../../engine/tasks/GPL.md#eng-03908cbf)
Kanonische Cross-Project-Aufgabe; keine Duplikatanlage.

- [ ] Vorbedingungen und Revision prüfen
- [ ] Vertrag implementieren und Regression ausführen
- [ ] Consumer-Gate und offene Owner-Fragen dokumentieren

---

### GPL-05 · Ability Framework

**Gate:** Activation, Cancellation, Cooldowns und Action Arbitration über MOV.

**Gemeinsame Consumer / Abhängigkeiten:** ENG GPL-P06a Allgemeinen Ability Lifecycle mit validierten Activation Results entwickeln, ENG GPL-P06b Deterministische Action Arbitration und Channel-Policies definieren, NEM GPL-P06c Bestehende Movement-Abilities schrittweise an gemeinsamen GPL-Lifecycle anbinden

↳ [ENG · P1 · GPL-05 · GPL-P06a · Allgemeinen Ability Lifecycle mit validierten Activation Results entwickeln](../../engine/tasks/GPL.md#eng-d645a23c)
Kanonische Cross-Project-Aufgabe; keine Duplikatanlage.

- [ ] Vorbedingungen und Revision prüfen
- [ ] Vertrag implementieren und Regression ausführen
- [ ] Consumer-Gate und offene Owner-Fragen dokumentieren

---

### GPL-06 · Inventory & Equipment

**Gate:** Instance IDs, Ownership, Slots, Effective Definition und UI-Vertrag.

**Gemeinsame Consumer / Abhängigkeiten:** ENG GPL-P04c Individuelle Item Instance IDs und Ownership-State definieren, ENG GPL-P07a Slot-basiertes Inventory und atomare Transfers entwickeln, NEM GPL-P04d Bestehende Equipment States auf Item Instances migrieren, ENG GPL-P07b Attachment Compatibility und revisionsbasierte Effective Definition kompilieren, NEM GPL-P07c Mobility Modifier über vereinbarten MOV-Attributvertrag entscheiden, NEM GPL-P07d Gemeinsame Equipment View Models für Menü, HUD und Presentation bereitstellen

↳ [ENG · P0 · GPL-06 · GPL-P04c · Individuelle Item Instance IDs und Ownership-State definieren](../../engine/tasks/GPL.md#eng-e84dfc0f)
Kanonische Cross-Project-Aufgabe; keine Duplikatanlage.

- [ ] Vorbedingungen und Revision prüfen
- [ ] Vertrag implementieren und Regression ausführen
- [ ] Consumer-Gate und offene Owner-Fragen dokumentieren

---

### GPL-07 · World Interaction

**Gate:** Query, Prompt, validierter Transfer und Gameplay Entity Factory.

**Gemeinsame Consumer / Abhängigkeiten:** ENG GPL-P07e Generische Interaction Definitions, Candidate- und Commit-Vertrag entwickeln, NEM GPL-P07f Training Station und konsumierbare Item-Pickup als gemeinsame Consumer pilotieren, ENG GPL-P07g Gameplay Entity Factory und Prefab-Component-Vertrag vorbereiten

↳ [ENG · P1 · GPL-07 · GPL-P07e · Generische Interaction Definitions, Candidate- und Commit-Vertrag entwickeln](../../engine/tasks/GPL.md#eng-5f36529c)
Kanonische Cross-Project-Aufgabe; keine Duplikatanlage.

- [ ] Vorbedingungen und Revision prüfen
- [ ] Vertrag implementieren und Regression ausführen
- [ ] Consumer-Gate und offene Owner-Fragen dokumentieren

---

### GPL-08 · Gameplay Rules & Events

**Gate:** Event Batches, deterministische Commits, Teams, Modes und Training Scenarios.

**Gemeinsame Consumer / Abhängigkeiten:** ENG GPL-P08a Typisierte Gameplay Result Events und immutable Commit Batches definieren, NEM GPL-P08b Gemeinsame GPL-Commit-Phasen in Nemisis Match/Training integrieren, ENG GPL-P08c Game Mode Interface und explizite Team Identity schneiden, NEM GPL-P08d Tatsächliche Match-Mode-Config und unterstützte Regeln vereinheitlichen, NEM GPL-P08e Dev Range Session als eigenständigen Gameplay Scenario Consumer organisieren

↳ [ENG · P1 · GPL-08 · GPL-P08a · Typisierte Gameplay Result Events und immutable Commit Batches definieren](../../engine/tasks/GPL.md#eng-d1c73144)
Kanonische Cross-Project-Aufgabe; keine Duplikatanlage.

- [ ] Vorbedingungen und Revision prüfen
- [ ] Vertrag implementieren und Regression ausführen
- [ ] Consumer-Gate und offene Owner-Fragen dokumentieren

---

### GPL-09 · Prediction & Replication

**Gate:** GPL-State-Schema, gemeinsames Manifest, NET Replay und Ressourcenbudgets.

**Gemeinsame Consumer / Abhängigkeiten:** NEM GPL-P09a GPL Definition Closure in vorhandenes Match Compatibility Manifest integrieren, ENG GPL-P09b Gameplay Component Schemas auf gemeinsamer NET Registry definieren, NEM GPL-P09c GPL-States und Events in vorhandene Prediction/Reconciliation integrieren, ENG GPL-P09d Gameplay Runtime Hot Paths und bounded Ressourcenbudgets messen

↳ [NEM · P0 · GPL-09 · GPL-P09a · GPL Definition Closure in vorhandenes Match Compatibility Manifest integrieren](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/GPL.md#nem-ae86e681)
Kanonische Cross-Project-Aufgabe; keine Duplikatanlage.

- [ ] Vorbedingungen und Revision prüfen
- [ ] Vertrag implementieren und Regression ausführen
- [ ] Consumer-Gate und offene Owner-Fragen dokumentieren

---

### GPL-10 · Studio Gameplay Tools

**Gate:** Character/Content/World/Diagnostics: validierte Assets und echte Runtime Preview.

**Eigene Slices:**

↳ [STU · P1 · GPL-10 · GPL-P10a · Character Archetype und Attribute/Effect Inspector integrieren](../tasks/GPL.md#stu-a0a94a52)
GPL-T16/T17/T28; keine zweite Preview-Simulation.

↳ [STU · P1 · GPL-10 · GPL-P10b · Ability Designer mit Conditions, Timing und Action Diagnostics integrieren](../tasks/GPL.md#stu-ca8f764d)
GPL-T18/T19/T20/T28; tatsächlicher Consumer-Roundtrip.

↳ [STU · P1 · GPL-10 · GPL-P10c · Inventory- und Equipment-Kompatibilitäts-Inspector entwickeln](../tasks/GPL.md#stu-470800c5)
GPL-T06/T07/T08/T09/T28; kompatible Daten werden real konsumiert.

↳ [STU · P1 · GPL-10 · GPL-P10d · Interaction- und Scenario-Authoring in World/Diagnostics integrieren](../tasks/GPL.md#stu-63211079)
GPL-T21/T22/T23/T28; keine ungestützten Marker als spielbar ausgeben.

- [ ] Vorbedingungen und Revision prüfen
- [ ] Vertrag implementieren und Regression ausführen
- [ ] Consumer-Gate und offene Owner-Fragen dokumentieren

---

### GPL-11 · Advanced Gameplay R&D

**Gate:** Objective-/Graph-Pilot erst hinter vorhandenen Match- und Owner-Gates.

**Gemeinsame Consumer / Abhängigkeiten:** NEM GPL-P08f Objective- und Control-Verträge als späteren Research-Pilot evaluieren, ENG GPL-P10e Begrenzten typisierten Gameplay Graph Compiler als Pilot evaluieren

↳ [NEM · P2 · GPL-11 · GPL-P08f · Objective- und Control-Verträge als späteren Research-Pilot evaluieren](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/GPL.md#nem-e0abd7ad)
Kanonische Cross-Project-Aufgabe; keine Duplikatanlage.

- [ ] Vorbedingungen und Revision prüfen
- [ ] Vertrag implementieren und Regression ausführen
- [ ] Consumer-Gate und offene Owner-Fragen dokumentieren

---

### GPL-12 · Production Acceptance

**Gate:** Contract, 1v1 vor 6v6, WAN/Soak, Headless und Studio-to-Game-to-Server.

**Eigene Slices:**

↳ [STU · P1 · GPL-12 · GPL-P10f · Studio-to-Game-to-Server Gameplay Roundtrip abnehmen](../tasks/GPL.md#stu-500f11ea)
GPL-T28; keine Behauptung eines bestandenen nativen Tests ohne Ausführung.

**Gemeinsame Consumer / Abhängigkeiten:** ENG GPL-P01d Gameplay Framework Contract und Headless SDK Acceptance abnehmen, NEM GPL-P01e Nemisis Gameplay Production Acceptance mit 1v1 und 6v6 abnehmen

↳ [ENG · P0 · GPL-12 · GPL-P01d · Gameplay Framework Contract und Headless SDK Acceptance abnehmen](../../engine/tasks/GPL.md#eng-16ac0c02)
Kanonische Cross-Project-Aufgabe; keine Duplikatanlage.

- [ ] Vorbedingungen und Revision prüfen
- [ ] Vertrag implementieren und Regression ausführen
- [ ] Consumer-Gate und offene Owner-Fragen dokumentieren

<a name="kapitel-14"></a>

## 🔗 Bereits vorhandene Aufgaben (erweitert, nicht ersetzt)

↳ [STU · P1 · ANM-10 · ANM-P10a · Character Rig Designer mit semantischen Joints und Constraints erweitern](../tasks/ANM.md#stu-b0b70845)
Character Rig Designer referenziert GPL Character Archetype statt zweiter Character-Definition.

↳ [STU · P1 · ANM-12 · ANM-P10h · Studio-to-Game Rig-/Animation-Authoring-Acceptance durchführen](../tasks/ANM.md#stu-e47c85dd)
Rig-/Animation-Roundtrip mit GPL Character/Item/Action-Definition verknüpfen; native Owner-Abnahme getrennt.

**GPL Keywords:** `gameplay` · `GPL` · `character` · `abilities` · `attributes` · `effects` · `inventory` · `interaction` · `authority` · `studio` · `QA`

---

<a name="kapitel-15"></a>

## 🧭 CORE-00 bis CORE-12 · Entwicklungsroadmap

**9. Fachbereich · offene Implementierungsplanung**

Audit 06.12.2026 · Engine Main `b1d639714f68d0d472e1cf8e9c56786522a390ef` · Game Main `2abcee7e51987c221c7bb60c9b6f2874d54ce116` · beide Nemisis-Pins `4957f2de14a10a8a49c74bc18d77e3904e5375bf`. Codebasis der unmittelbar vorausgegangenen Fachanalyse; keine neue Implementierung oder Testausführung. Vor Arbeit erneut Revisionen/Consumer prüfen.

- **CORE-00 · 📊 Baseline & Architecture Audit** · Reproduzierbare Ausgangsdaten, Contracts und tatsächliche Consumer
- **CORE-01 · 🛡️ Correctness Foundation** · World Identity, Lifetime, IO, Config und finite Zeit
- **CORE-02 · 🗃️ ECS Storage Technology** · Hash Map / EnTT / Flecs und kompatible Backend-Fassade
- **CORE-03 · 🔎 Queries & Structural Changes** · Read-/Write-Views, Change Tracking, Command Buffer, Hierarchie
- **CORE-04 · 🧠 Lifetime & Memory** · Handle/Lease, PMR, Tracking Resource, bounded Scratch
- **CORE-05 · ⚙️ Job System** · Scheduler-Pilot, Dependencies, Scope, Lanes und erste Worker
- **CORE-06 · 🔀 System Graph** · Resource Access, Dependency Graph, deterministischer Commit
- **CORE-07 · ⏱️ Application Runtime** · Tick/Frame Context, Phase, Lifecycle, Services
- **CORE-08 · 📄 Config & Serialization** · Typed Documents, Watcher, Last Known Good, Reflection
- **CORE-09 · 🧱 Engine Module Boundaries** · Core/ECS Targets, private Backend Dependencies
- **CORE-10 · 🛠️ Studio & Diagnostics** · Trace, Memory, Job, ECS und Schema Inspector
- **CORE-11 · 🔗 Subsystem Integration** · Gemeinsame Fachsystem-Ports und Consumer-Migration
- **CORE-12 · 🏁 Production Acceptance** · Regression, Sanitizer, Benchmark, SDK, Game und Studio

- **CORE-P01 · P0** · Baseline und Core-Invariant Tests
- **CORE-P02 · P0** · Entity Identity und sichere Component-Zugriffe
- **CORE-P03 · P0** · Bounded IO und Config Correctness
- **CORE-P04 · P0** · Application Timing und Lifecycle
- **CORE-P05 · P1** · ECS Backend Evaluation und Queries
- **CORE-P06 · P1** · Command Buffers und System Graph
- **CORE-P07 · P1** · Memory Domains, Allocators und Lifetime
- **CORE-P08 · P1** · Gemeinsames Job System
- **CORE-P09 · P1** · Reflection und versionierte Serialization
- **CORE-P10 · P2** · Studio Diagnostics und Production Integration

Packages sind übergreifende Arbeitsgruppen, keine zusätzlichen nativen Duplikat-Tasks. Reihenfolge der Phasen ist Orientierung; der native Dependency-DAG ist verbindlich für technische Prerequisites. P0/P1/P2 sind Planprioritäten; einzelne Production-/Consumer-Gates können höher priorisiert sein.

---

### CORE-10 · 🛠️ Studio & Diagnostics

**Ziel:** Trace, Memory, Job, ECS und Schema Inspector.

**Abnahme:** Echte Daten, kontrollierte Edit-Policy, native Studio-Abnahme separat.

↳ [STU · P1 · CORE-10 · CORE-P10d · Entity Browser, Query Builder und Component Inspector in Studio integrieren](../tasks/CORE.md#stu-ae3351ba)
Vorhandener Diagnostics-/World-/Character-Bereich; kein allgemeiner ECS Query Inspector nachgewiesen. Keine neue Top-Level-View ohne Entscheidung.
Abnahme: CORE-T02/T09/T12/T31/T32/T33; native Studio-/Owner-Abnahme separat.

**Benötigt:** `CORE-03 · CORE-P05c · Typisierte ECS Queries, Read-/Write-Views und Filter implementieren` · `CORE-08 · CORE-P09a · Stabile Component Schema IDs und Property Reflection Registry entwickeln` · `CORE-08 · CORE-P09b · Versionierte Component Serialization und Schema Migration bereitstellen` · `CORE-03 · CORE-P06c · World-lokale Entity-Hierarchie und Dirty Transform Evaluation schneiden`

↳ [STU · P1 · CORE-10 · CORE-P10e · Memory Inspector, Job Timeline und System Graph in Diagnostics integrieren](../tasks/CORE.md#stu-5efcc7e3)
Bestehende RND/PHY/MOV/NET/SRV/ANM/GPL Diagnostics-Aufgaben bleiben kanonisch; Core zeigt generische Infrastruktur in derselben View.
Abnahme: CORE-T18/T20/T21/T22/T34; native Layout/HiDPI und Telemetry-Overhead separat abnehmen.

**Benötigt:** `CORE-10 · CORE-P10b · Gemeinsame Trace-/Metrics-API und CPU Critical Path messen` · `CORE-06 · CORE-P06d · System Registry und typisierte Component-/Resource-Access-Descriptors entwickeln` · `CORE-10 · CORE-P10c · Strukturierte Logs, Error-Kategorien und bounded Sinks entwickeln` · `CORE-04 · CORE-P07b · CPU Memory Domains und Tracking Resource als gemeinsame Basis etablieren`

↳ [STU · P1 · CORE-10 · CORE-P10f · Config Candidate, Schema Errors und sichere Revisionsvorschau im Studio zeigen](../tasks/CORE.md#stu-4ab9caa9)
Bestehende Character-/Content-/World-Inspector und Config Hot Reload; CORE-08 hält gültige aktive Daten bei invalid candidate. Kein neuer AST-Reimport-Wizard.
Abnahme: CORE-T24/T25/T29/T30/T31/T32; aktiver gültiger Stand bleibt sichtbar, Fehler nachvollziehbar.

**Benötigt:** `CORE-08 · CORE-P03e · ConfigRegistry Last Known Good und transaktionale Publication einführen` · `CORE-08 · CORE-P09a · Stabile Component Schema IDs und Property Reflection Registry entwickeln` · `CORE-08 · CORE-P09b · Versionierte Component Serialization und Schema Migration bereitstellen` · `CORE-10 · CORE-P10d · Entity Browser, Query Builder und Component Inspector in Studio integrieren`

---

### CORE-12 · 🏁 Production Acceptance

**Ziel:** Regression, Sanitizer, Benchmark, SDK, Game und Studio.

**Abnahme:** Alle definierten G1–G8 nachweisbar; keine ungemessene FPS-Zusage.

↳ [STU · P1 · CORE-12 · CORE-P10h · Core-/ECS-Inspector und Studio-to-Game-to-Headless-Roundtrip abnehmen](../tasks/CORE.md#stu-e6c1caa3)
Vorhandene native Studio-Roundtrip-Prüfung fehlgeschlagen (separater Workflow in SRV); bisherige Owner-/HiDPI-Gates bleiben offen. Core-Tools müssen echte Daten konsumieren.
Abnahme: CORE-T02/T09/T12/T13/T19/T21/T30–T33; G7/G8; kein behaupteter Desktop-Test ohne Ausführung.

**Benötigt:** `CORE-10 · CORE-P10d · Entity Browser, Query Builder und Component Inspector in Studio integrieren` · `CORE-10 · CORE-P10e · Memory Inspector, Job Timeline und System Graph in Diagnostics integrieren` · `CORE-10 · CORE-P10f · Config Candidate, Schema Errors und sichere Revisionsvorschau im Studio zeigen` · `CORE-12 · CORE-P01c · Core-/ECS-Contract, Benchmark, Sanitizer und SDK-Acceptance durchführen` · `Native Owner-/HiDPI-Abnahme durchführen`

---

### 🔗 Bereits vorhandene kanonische Tasks (CORE Consumer-Ergänzungen)

Die Aufgaben behalten native IDs, Status, Prioritäten und bisherige Abhängigkeiten. Nur konkrete zusätzliche Prüfschritte bzw. notwendige neue CORE-Prerequisites sind ergänzt.

↳ [STU · P2 · RND-08 · Renderer-Diagnostik und Authoring in bestehende Studio-Views integrieren](../tasks/RND.md#stu-e064ae8e)
RND GPU-Profiler als fachliche Ansicht mit gemeinsamen CORE Trace IDs, CPU/VRAM getrennt und native Diagnostics View erhalten.

↳ [STU · P1 · AST-09 · Asset Inspector, Dependency Viewer und Thumbnail-Cache ausbauen](../tasks/AST.md#stu-7e7de28b)
Thumbnail-/Dependency-/Asset-Inspector an Core Job/Memory Trace und typed Error-Vertrag anbinden; keine Live-Mockwerte und keine zweite Asset Registry.

↳ [STU · P1 · PHY-10 · PHY-P10b · Physics Inspector, Collision Authoring und Debug Draw in vorhandene Views integrieren](../tasks/PHY.md#stu-f1c84b48)
Physics Inspector nutzt EntityRef/World Selector und Core trace correlation; Collider/Shape authoring und PHY Debug Draw bleiben zuständig.

↳ [STU · P1 · MOV-10 · MOV-P10b · Movement Laboratory, Replay Timeline und Profile A/B in Diagnostics](../tasks/MOV.md#stu-cbbad4f3)
Movement Lab Trace mit CORE clock/tick/world/job revision verbinden; fachliche replay/trajectory diagnostics bleiben MOV.

↳ [STU · P1 · NET-11 · NET-P10b · Network Diagnostics und Command-/Baseline-Timeline in Studio](../tasks/NET.md#stu-7a762ebb)
NET Diagnostics an Core Trace IDs und bounded recorded export anbinden; Network timing/clock/ACK Semantik bleibt NET.

↳ [STU · P1 · SRV-11 · SRV-P09c · Server Inspector und Local Host Launcher in Diagnostics integrieren](../tasks/SRV.md#stu-56530bf8)
Server Inspector nutzt Core Job/Memory/System Graph trace mit SRV Health/Deadline/Lifecycle- und NET Timeline; keine neue View oder erfundene Livewerte.

↳ [STU · P1 · GPL-10 · GPL-P10a · Character Archetype und Attribute/Effect Inspector integrieren](../tasks/GPL.md#stu-a0a94a52)
Character Archetype/Attributes/Effects verwenden Core Reflection Metadata, typed validation und zulässige authoring/preview commands; keine direkten Authority Writes.

↳ [STU · P1 · GPL-12 · GPL-P10f · Studio-to-Game-to-Server Gameplay Roundtrip abnehmen](../tasks/GPL.md#stu-500f11ea)
Core schema/EntityBuilder/preview isolation im Studio-to-Game-to-Server Roundtrip nachweisen; separate native Owner-Abnahme bleibt erforderlich.

↳ [ENG · P1 · NET-07 · Network Entity-/Component-Registry und versionierte Owner-/Remote-Schemas](../../engine/tasks/NET.md#eng-eeca9008)
Stabile CORE ComponentTypeId/FieldId und versionierte Schema Registry referenzieren; Network ID und explizite owner/remote Wire Schemas bleiben NET. Keine automatische Reflection-Replication.

↳ [ENG · P0 · AST-07 · Typisierte Asset Handles, Revisionen und CPU-Leases entwickeln](../../engine/tasks/AST.md#eng-dd651d0b)
AST konkrete Asset Handles/Leases auf gemeinsamen CORE Handle/Weak/Borrow/Retire-Konventionen aufbauen; Revisionsbesitz bleibt AST.

↳ [ENG · P1 · AST-07 · Transaktionalen Reimport und Hot Reload mit Revision Swap entwickeln](../../engine/tasks/AST.md#eng-b3510e93)
Config Candidate vs ActiveRevision und Core safe publication/Job scopes konsumieren; AST transaktionaler Reimport, CPU-Leases und DDC bleiben Owner.

↳ [NEM · P0 · SRV-03 · SRV-P06b · Nemisis advanceMatch an einen deterministischen Tick-Systemgraph anbinden](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/SRV.md#nem-b86f2ba5)
Kanonischen SRV Tick-Systemgraph über CORE SystemDescriptor/Access/Execution und Structural Commit ausführen; advanceMatch-Fachreihenfolge bleibt SRV/GPL/NET.

↳ [ENG · P1 · ANM-08 · ANM-P08d · Actor-basierte Animation Jobs an gemeinsamen Core-Scheduler anbinden](../../engine/tasks/ANM.md#eng-57ac8d86)
Kanonische ANM Actor Jobs konsumieren CORE JobScope/Dependency/parallelFor und Scratch; mutable actor context nicht teilen, keine konkurrierenden Worker Pools.

↳ [ENG · P0 · GPL-02 · GPL-P02d · Typisierte Gameplay Definition Schemas und AST-Handles definieren](../../engine/tasks/GPL.md#eng-edcdf338)
Gameplay Definition Schemas und archetypes referenzieren stabile Component/Field IDs und Property metadata aus Core Reflection; AST handles und GPL semantics bleiben Owner.

**Gate-Details:** [03 · NovaCore Studio | Native QA & Design-Abnahme](Abnahme.md) · [00 · Gemeinsame Integration & Revisionsregister](../../reference/Revisionsregister.md)

**CORE Keywords:** `CORE` · `roadmap` · `packages` · `native tasks` · `dependencies` · `production gates`

---

**🏷️ Keywords:** `Novacore Studio` · `studio` · `roadmap` · `workspaces`

---

<a name="kapitel-16"></a>

## 🧭 WLD-00–12 · World & Level Roadmap

**Geplant** · Die Phasen sind Planungsreihenfolge, keine Fristen. Abhängigkeiten werden über native Task-IDs gepflegt. 10 Agent-Packages, alle offenen Tasks (0 abgeschlossen).

- **WLD-00 · Baseline & World Diagnostics** · Inventar, exact revisions, limits, CI und gemeinsame Nysa-Trace-Baseline.
- **WLD-01 · Correctness Foundation** · Schema-/Pin-Parität, Collision, bounds, spawn, bounded reader und source protection.
- **WLD-02 · World Source & Hierarchy** · Persistent IDs, typed components, settings, parents, layers und migration.
- **WLD-03 · Prefab Technology** · Local IDs, instance overrides, nested DAG und parametric construction.
- **WLD-04 · World Cooking** · Shared AST recipes/DDC, staged gameplay/visual packages und immutable WorldResource.
- **WLD-05 · Spatial World Technology** · World bounds index, mesh-local BVH, cooked spatial ranges und exact query oracle.
- **WLD-06 · Partition & Streaming** · Cells, owner/overlap, prefetch, cancellation, leases und visual residency.
- **WLD-07 · Render World Integration** · Persistent RND scene, batch compatibility, material sharing, LOD/HLOD und optional room visibility.
- **WLD-08 · Terrain & Environment** · Tiles, seam, heightfield/mesh, species/seed, environment and surface regions.
- **WLD-09 · Gameplay World** · Typed markers, spawn/traversal profiles, manifest und actual headless consumer.
- **WLD-10 · Studio World Authoring** · Outliner, prefab/construction, picking, history, cell/terrain/environment inspectors, playtest.
- **WLD-11 · Map Migration & Pilots** · Frontier, Nysa, Helion mit source/consumer parity und working copies.
- **WLD-12 · Production Acceptance** · World contract, native roundtrip, 6v6 performance, lifecycle soak und owner gates.

### 🧩 Agent-Packages

| Package | Priorität | Auftrag |
| --- | --- | --- |
| WLD-P01 | P0 | Baseline und World Diagnostics |
| WLD-P02 | P0 | Schema-/Consumer-Parität und Collision |
| WLD-P03 | P0 | Authoring Source Protection und sichere Migration |
| WLD-P04 | P1 | Persistent World Objects und Prefabs |
| WLD-P05 | P1 | Spatial Structures und Picking |
| WLD-P06 | P1 | World Cell Cooking und Streaming |
| WLD-P07 | P1 | Geometry Instancing, Materials und LOD |
| WLD-P08 | P1 | Terrain, Foliage und Environment |
| WLD-P09 | P1 | Gameplay World und Match Compatibility |
| WLD-P10 | P2 | Studio Authoring und Production Acceptance |

### 🔗 Verantwortliche Arbeitspakete

### WLD-10 · Studio World Authoring

Outliner, prefab/construction, picking, history, cell/terrain/environment inspectors, playtest.

↳ [STU · P1 · WLD-10 · WLD-P04h · World Outliner, Layers und Prefab-Overrides im bestehenden World Workspace integrieren](../tasks/WLD.md#stu-b48bda7c)
WLD-T05–09/T31; backendneutrale Editor-API, keine private ECS Store-Mutation.

↳ [STU · P1 · WLD-10 · WLD-P05d · Beschleunigtes World Picking und Surface Placement integrieren](../tasks/WLD.md#stu-f1692402)
WLD-T21/T34; gleiche genaue Auswahl, messbare P95/P99 erst nach Benchmark.

↳ [STU · P0 · WLD-10 · WLD-P03d · Byte-bounded Editor History, sichere Source Revision und Recovery ergänzen](../tasks/WLD.md#stu-1b36d65b)
WLD-T05/T16/T18/T31/T36; alte History-/Save-Tests bleiben gültig.

↳ [STU · P1 · WLD-10 · WLD-P04i · Construction-, Workplane- und Prefab-Tools in World Studio erweitern](../tasks/WLD.md#stu-1489773a)
WLD-T11/T31/T34; kein rein kosmetischer Construction Tool-Ersatz.

↳ [STU · P1 · WLD-10 · WLD-P06g · World Cell-, Cook- und Residency-Inspector in Diagnostics integrieren](../tasks/WLD.md#stu-2e7c0d73)
WLD-T19/T22–24/T34; visual overlay entspricht tatsächlichem Cell State.

↳ [STU · P1 · WLD-10 · WLD-P08f · Terrain- und Foliage-Authoring als kleine validierte Slices integrieren](../tasks/WLD.md#stu-7146148c)
WLD-T29–31/T34; kein vollständiger Landschaftseditor ohne Runtime-Consumer.

↳ [STU · P1 · WLD-10 · WLD-P08g · Environment-, Light- und Surface-Regions in bestehende World-Inspector-Panels integrieren](../tasks/WLD.md#stu-72c532ca)
WLD-T32/T34; Änderungen wirken über tatsächlich konsumierte Definitions.

↳ [STU · P0 · WLD-10 · WLD-P10a · Abgestufte World Validation und Preview Snapshot Playtest bereitstellen](../tasks/WLD.md#stu-1bc03887)
WLD-T13/T16/T34; vorhandene #128- und native roundtrip tasks nicht ersetzen.

### WLD-12 · Production Acceptance

World contract, native roundtrip, 6v6 performance, lifecycle soak und owner gates.

↳ [STU · P0 · WLD-12 · WLD-P10c · World Studio-to-Game-to-Server Roundtrip und Owner-Abnahme durchführen](../tasks/WLD.md#stu-f389b34c)
WLD-T31–36; keine Desktop- oder Hardware-Abnahme aus statischer Prüfung ableiten.

### 🏁 Production Gates

- [ ] G1 · Baseline / Revisions
- [ ] G2 · Schema / Collision / Source
- [ ] G3 · Hierarchy / Prefab / Cook
- [ ] G4 · Spatial / Render / Residency
- [ ] G5 · Terrain / Environment
- [ ] G6 · Gameplay / Headless
- [ ] G7 · Native Studio / Roundtrip
- [ ] G8 · Scale / Production

**G1 · Baseline / Revisions:** Exact Engine/Game/UI pins, seven .map counts, Nysa metadata, Frontier fixture, existing CI evidence; WLD-T01/02/35.

**G2 · Schema / Collision / Source:** WLD-T01–05/T10–18; supported schema, explicit proxies, spawn/clearance and protected source.

**G3 · Hierarchy / Prefab / Cook:** WLD-T06–09/T19/T31; stable IDs, typed properties, reproducible staged outputs and closure.

**G4 · Spatial / Render / Residency:** WLD-T20–28; conservative oracle, no stale publication, shared geometry, RND batch/LOD and gameplay fully resident.

**G5 · Terrain / Environment:** WLD-T29/30; seam, support/feel, seed stability, visual parity, no unintended collision change.

**G6 · Gameplay / Headless:** WLD-T13/14/24/32/33; exact manifest, no render assets, server-ready, actual local/match consumer.

**G7 · Native Studio / Roundtrip:** WLD-T16/17/31/34; reproduce current native failure, save/reopen/cook/play actual executable, HiDPI/Owner separate.

**G8 · Scale / Production:** WLD-T35/36; 1/2/12 players, actual CPU/GPU/bytes, 165 FPS target and world load/unload soak; no release claim from static tests.

WLD-P10 Gesamtpaket späterer Ausbau P2; konkrete native Roundtrip-/Production-Blocker P0, ohne Änderung bereits bestehender Status. Frontier als kleiner modularer Pilot, Nysa komplexer Cell/Terrain Pilot, Helion zweiter Multiplayer-Consumer. Vollständige Collision vor Matchbeginn; visual streaming nur presentation. Kein Big-Bang-Rewrite.

---

<a name="kapitel-17"></a>

## 🎧 AUD · Roadmap & Agent-Packages

**Geplant** **Audit 06.12.2026**

> **🧭 Reihenfolge**
>
> Phasen sind technische Abhängigkeiten, keine Termine. P0 Legacy-Korrektheit und Baseline zuerst. Neue Runtime-Tasks nutzen bestehende AST/CORE/MOV/NET/PHY/WLD-Verträge; optionale HRTF/Voice/Acoustics R&D haben eigene Evaluations-Gates.

- **AUD-00 · Baseline & Diagnostics** · Reproduzierbare aktuelle Code-/Device-/Cue-Baseline, Trace und offene Hardware-Gates.
- **AUD-01 · Correctness Foundation** · Event-Identity, Legacy Voice Selection, Preemption, Reset und Device Failure absichern.
- **AUD-02 · Audio Runtime & Backend** · SDL Referenz, miniaudio Evaluation, Backend-Fassade und Null/Offline.
- **AUD-03 · Real-time Processing** · Sample Clock, Bounded Queues, vorallokierte Buffers, Callback und Device State Machine.
- **AUD-04 · Audio Asset Pipeline** · Decoder, SoundEvent, Provenance, AST Cooking und gemeinsame Resident Clips.
- **AUD-05 · Voice Management & Mixing** · Voice Handles, Concurrency, Virtualisierung, Buses, DSP und Settings.
- **AUD-06 · Spatial Audio** · Listener/Emitters, Coordinate Adapter, Attenuation, Stereo und optional HRTF.
- **AUD-07 · Gameplay & Movement Audio** · Surface, bestätigte Kontakte, Movement Loops und Action Timeline.
- **AUD-08 · Acoustic World** · Acoustic Materials, Queries, Rooms, Reverb und optionale Probe Bakes.
- **AUD-09 · Environment & Streaming** · Ambient Regions, Decoder Streaming, Cell Residency, optionale Music.
- **AUD-10 · Network Audio** · Gemeinsame NET Events/Timeline, Remote Emitters, später separater Voice Chat.
- **AUD-11 · Studio Audio Authoring** · Content-/World-/Diagnostics-Views, SoundEvent und tatsächliche Preview.
- **AUD-12 · Production Acceptance** · Offline/Device/Hörtests, 6v6, Soak, Performance, Studio-to-Game.

### Agent-Packages
| Package | Priorität | Scope |
| --- | --- | --- |
| AUD-P01 | P0 | Baseline, Device Smoke & Diagnostics |
| AUD-P02 | P0 | Event Correctness & Prediction |
| AUD-P03 | P0 | Runtime & Backend Evaluation |
| AUD-P04 | P0 | Real-time Processing & Device Recovery |
| AUD-P05 | P1 | Assets, Mixer & Voice Management |
| AUD-P06 | P1 | 3D Spatialization & HRTF |
| AUD-P07 | P1 | Movement, Surface & Character Audio |
| AUD-P08 | P1 | Acoustic World & Environment |
| AUD-P09 | P1 | Remote Audio & Streaming |
| AUD-P10 | P2 | Studio & Production Acceptance |

---

### AUD-00 · Baseline & Diagnostics

Reproduzierbare aktuelle Code-/Device-/Cue-Baseline, Trace und offene Hardware-Gates.

- **Owner-Aufgaben dieses Projekts** · 0
- **Fachphase gesamt** · 2
- **Status** · Offen; keine Frist

**Gemeinsame Consumer-Gates:** ENG · P0 | AUD-00 · AUD-P01a · AudioOutput-Baseline und Offline-/Device-Diagnostik erfassen, NEM · P0 | AUD-00 · AUD-P01b · Lokale und Match-Audio-Cues und Replay-Differenzen inventarisieren; kanonische Karten im jeweiligen Projekt.

---

### AUD-01 · Correctness Foundation

Event-Identity, Legacy Voice Selection, Preemption, Reset und Device Failure absichern.

- **Owner-Aufgaben dieses Projekts** · 0
- **Fachphase gesamt** · 6
- **Status** · Offen; keine Frist

**Gemeinsame Consumer-Gates:** ENG · P0 | AUD-01 · AUD-P03a · Bestehenden SDL-Voice-Pfad gegen falsche Idle-Erkennung und harte Preemption absichern, ENG · P0 | AUD-01 · AUD-P02a · Audio Event Request als typisierten Consumer gemeinsamer Gameplay-Events definieren, NEM · P0 | AUD-01 · AUD-P02b · Lokalen Cue Mapper auf echte Event-Identitäten migrieren, NEM · P0 | AUD-01 · AUD-P02c · Match-Audio von Counter-Differenzen auf tatsächliche neue Presentation-Events umstellen, NEM · P0 | AUD-01 · AUD-P02d · Audio-World-/Life-Reset und alte Voice-Lifetimes kontrollieren, ENG · P0 | AUD-01 · AUD-P04a · Device Failure und sicheren SDL-Startup-/Shutdown-Vertrag härten; kanonische Karten im jeweiligen Projekt.

---

### AUD-02 · Audio Runtime & Backend

SDL Referenz, miniaudio Evaluation, Backend-Fassade und Null/Offline.

- **Owner-Aufgaben dieses Projekts** · 0
- **Fachphase gesamt** · 2
- **Status** · Offen; keine Frist

**Gemeinsame Consumer-Gates:** ENG · P0 | AUD-02 · AUD-P03b · SDL-Referenz und miniaudio-Backend-Piloten vergleichen, ENG · P0 | AUD-02 · AUD-P03c · Allgemeine AudioEngine-Fassade und Null-/Offline-Backend bereitstellen; kanonische Karten im jeweiligen Projekt.

---

### AUD-03 · Real-time Processing

Sample Clock, Bounded Queues, vorallokierte Buffers, Callback und Device State Machine.

- **Owner-Aufgaben dieses Projekts** · 0
- **Fachphase gesamt** · 3
- **Status** · Offen; keine Frist

**Gemeinsame Consumer-Gates:** ENG · P0 | AUD-03 · AUD-P04b · Sample Clock und blockgenaues Audio Scheduling entwickeln, ENG · P0 | AUD-03 · AUD-P04c · Bounded Audio Command Queue und Echtzeit-Ownership umsetzen, ENG · P0 | AUD-03 · AUD-P04d · Audio Device State Machine und Formatwechsel im neuen Backend integrieren; kanonische Karten im jeweiligen Projekt.

---

### AUD-04 · Audio Asset Pipeline

Decoder, SoundEvent, Provenance, AST Cooking und gemeinsame Resident Clips.

- **Owner-Aufgaben dieses Projekts** · 0
- **Fachphase gesamt** · 4
- **Status** · Offen; keine Frist

**Gemeinsame Consumer-Gates:** ENG · P1 | AUD-04 · AUD-P05a · SoundAsset- und SoundEvent-Schemas in AST integrieren, ENG · P1 | AUD-04 · AUD-P05b · Bounded Audio Decoder und Offline-Cook-Rezepte entwickeln, ENG · P1 | AUD-04 · AUD-P05c · Shared Audio-Clip-Cache und revisionssichere Leases anbinden, NEM · P1 | AUD-04 · AUD-P05d · Synthetische Referenz-Cues und authored Sound Library über AST konsumieren; kanonische Karten im jeweiligen Projekt.

---

### AUD-05 · Voice Management & Mixing

Voice Handles, Concurrency, Virtualisierung, Buses, DSP und Settings.

- **Owner-Aufgaben dieses Projekts** · 0
- **Fachphase gesamt** · 6
- **Status** · Offen; keine Frist

**Gemeinsame Consumer-Gates:** ENG · P1 | AUD-05 · AUD-P05e · Generational Voice Handles und vollständigen Playback-Lifecycle implementieren, ENG · P1 | AUD-05 · AUD-P05f · Voice Admission, Concurrency Groups und kontrolliertes Stealing entwickeln, ENG · P1 | AUD-05 · AUD-P05g · Logische Sound Instances und Virtualized Loop Playback entwickeln, ENG · P1 | AUD-05 · AUD-P05h · Hierarchische Audio Busse und typisierten DSP Graph entwickeln, ENG · P1 | AUD-05 · AUD-P05i · Master Processing, Metering und Dynamic-Range-Profile evaluieren, NEM · P1 | AUD-05 · AUD-P05j · Audio Settings in GameSettings und bestehende Persistenz integrieren; kanonische Karten im jeweiligen Projekt.

---

### AUD-06 · Spatial Audio

Listener/Emitters, Coordinate Adapter, Attenuation, Stereo und optional HRTF.

- **Owner-Aufgaben dieses Projekts** · 0
- **Fachphase gesamt** · 4
- **Status** · Offen; keine Frist

**Gemeinsame Consumer-Gates:** ENG · P1 | AUD-06 · AUD-P06a · Listener-/Emitter-Handles und Coordinate Adapter definieren, ENG · P1 | AUD-06 · AUD-P06b · Stereo Spatializer und validierte räumliche Sound Profiles entwickeln, ENG · P1 | AUD-06 · AUD-P06c · Optionalen HRTF-Spatializer mit Steam Audio evaluieren, NEM · P1 | AUD-06 · AUD-P06d · Lokale Audio-Perspektive aus Camera-/Character-Vertrag publizieren; kanonische Karten im jeweiligen Projekt.

---

### AUD-07 · Gameplay & Movement Audio

Surface, bestätigte Kontakte, Movement Loops und Action Timeline.

- **Owner-Aufgaben dieses Projekts** · 0
- **Fachphase gesamt** · 4
- **Status** · Offen; keine Frist

**Gemeinsame Consumer-Gates:** ENG · P1 | AUD-07 · AUD-P07a · Gemeinsamen Surface-Audio-Contact-Vertrag definieren, NEM · P1 | AUD-07 · AUD-P07b · Footstep- und Landing-Cues mit Surface und bestätigter Intensität verbinden, NEM · P1 | AUD-07 · AUD-P07c · Movement-Abilities und kontinuierliche Surface Loops konsumieren, NEM · P1 | AUD-07 · AUD-P07d · Equipment- und Action-Audio an gemeinsame ANM-/GPL-Timeline anbinden; kanonische Karten im jeweiligen Projekt.

---

### AUD-08 · Acoustic World

Acoustic Materials, Queries, Rooms, Reverb und optionale Probe Bakes.

- **Owner-Aufgaben dieses Projekts** · 0
- **Fachphase gesamt** · 5
- **Status** · Offen; keine Frist

**Gemeinsame Consumer-Gates:** ENG · P1 | AUD-08 · AUD-P08a · Akustische Material- und Geometry-Policies im World Contract ergänzen, ENG · P1 | AUD-08 · AUD-P08b · Budgetierte Direct Sound-/Occlusion-Queries außerhalb des Audio-Pfads entwickeln, ENG · P1 | AUD-08 · AUD-P08c · Acoustic Rooms, Portals und Reverb Sends integrieren, ENG · P2 | AUD-08 · AUD-P08d · Steam Audio Acoustic Bake und versionierte Probe Cells evaluieren, NEM · P1 | AUD-08 · AUD-P08e · Nysa-/Helion-Raumabschnitt als Acoustic Consumer pilotieren; kanonische Karten im jeweiligen Projekt.

---

### AUD-09 · Environment & Streaming

Ambient Regions, Decoder Streaming, Cell Residency, optionale Music.

- **Owner-Aufgaben dieses Projekts** · 0
- **Fachphase gesamt** · 4
- **Status** · Offen; keine Frist

**Gemeinsame Consumer-Gates:** ENG · P1 | AUD-09 · AUD-P09a · Bounded Audio Streaming und Decoder Ring Buffers integrieren, ENG · P1 | AUD-09 · AUD-P09b · Audio Environment Regions und World Cell Residency anbinden, NEM · P1 | AUD-09 · AUD-P09c · Datengetriebene Nemisis Map-Ambience-Profile pilotieren, NEM · P2 | AUD-09 · AUD-P09d · Optionalen Music-/Menu-Audio-Consumer entwickeln und validieren; kanonische Karten im jeweiligen Projekt.

---

### AUD-10 · Network Audio

Gemeinsame NET Events/Timeline, Remote Emitters, später separater Voice Chat.

- **Owner-Aufgaben dieses Projekts** · 0
- **Fachphase gesamt** · 3
- **Status** · Offen; keine Frist

**Gemeinsame Consumer-Gates:** NEM · P1 | AUD-10 · AUD-P09e · Remote Audio Events in vorhandene NET-/GPL-Presentation-Verträge integrieren, NEM · P1 | AUD-10 · AUD-P09f · Entfernte Character Emitter unabhängig von Render Visibility betreiben, NEM · P2 | AUD-10 · AUD-P09g · Separaten optionalen Voice-Chat-Medienpfad evaluieren; kanonische Karten im jeweiligen Projekt.

---

### AUD-11 · Studio Audio Authoring

Content-/World-/Diagnostics-Views, SoundEvent und tatsächliche Preview.

- **Owner-Aufgaben dieses Projekts** · 5
- **Fachphase gesamt** · 6
- **Status** · Offen; keine Frist

↳ [STU · P1 · AUD-11 · AUD-P10a · Sound Browser und Waveform Preview in bestehenden Content-Bereich integrieren](../tasks/AUD.md#stu-402cb1ef)
AUD-T29–30, T35: kein unabhängiger Studio-only Decoder oder Mixer.

↳ [STU · P1 · AUD-11 · AUD-P10b · Sound Event Designer und Surface-/Action-Mapping authoren](../tasks/AUD.md#stu-0c25fcd6)
AUD-T23, T25, T35: authoring-to-runtime Parität.

↳ [STU · P1 · AUD-11 · AUD-P10c · Mixer-, Attenuation- und Voice-Inspector in Studio integrieren](../tasks/AUD.md#stu-9861331c)
AUD-T18–20, T32–35: tatsächliche Daten, keine dekorativen fiktiven Live-Werte.

↳ [STU · P1 · AUD-11 · AUD-P10d · Acoustic Region-, Emitter- und Room-Authoring in World Workspace integrieren](../tasks/AUD.md#stu-b3a7c3d8)
AUD-T26–28, T35: World-/Audio-Revisionen konsistent, kein eigener Studio-Acoustic-Solver.

↳ [STU · P1 · AUD-11 · AUD-P10e · Audio Diagnostics in bestehende Trace-/Memory-Ansichten einbinden](../tasks/AUD.md#stu-cabfb3db)
AUD-T34–35: Diagnostics bis zur zuständigen Runtime-Phase nachvollziehbar.

---

### AUD-12 · Production Acceptance

Offline/Device/Hörtests, 6v6, Soak, Performance, Studio-to-Game.

- **Owner-Aufgaben dieses Projekts** · 1
- **Fachphase gesamt** · 3
- **Status** · Offen; keine Frist

↳ [STU · P0 · AUD-12 · AUD-P10g · Audio Studio-to-Game-Roundtrip und native Owner-Abnahme durchführen](../tasks/AUD.md#stu-9c036666)
AUD-T35–36: kein grünes UI-/Hardware-Gate allein durch statische Workspace-Validierung.

### Gemeinsame Gates

- **AUD-G01 · Offline / compatibility** · Vorhandene Synthese-/Cue-Tests, Null/Offline, Headless/SDK; exakte Pins und Backend-Flags.
- **AUD-G02 · Device & lifecycle** · Separate --device Lane, physische Geräte/Formatwechsel, Fault Injection, Reopen/Shutdown.
- **AUD-G03 · Event / timeline** · Local/Match parity, Replay, Counter corrections, Life/World/late events und sample scheduling.
- **AUD-G04 · Assets / mixer / real-time** · Decode, Cook, Cache, Voice budget, DSP, Queue, Streaming, 1h/4h Soak und Loopback.
- **AUD-G05 · Spatial / acoustic** · Stereo math, Coordinate adapter, Hörtests, optionaler HRTF, Outdoor/Indoor/Connected Rooms, Nysa/Helion.
- **AUD-G06 · Gameplay / network** · Surface/Footsteps, Movement/Action Loops, Remote-Relevance und NET impairment.
- **AUD-G07 · Studio-to-game** · Import/Event/Surface/World/Mixer Preview, Save/Reopen/Cook, tatsächlicher Runtime-Consumer; nativer Blocker separat.
- **AUD-G08 · Production & owner** · 6v6, Hardware, Accessibility/Fairness, echte Hör- und Owner-Abnahme, dokumentierte Budgets; Voice Chat optional.

- [ ] P0: Device/Events/Timing
- [ ] Backend-Entscheidung mit Testnachweis
- [ ] Surface und Remote Timeline
- [ ] Offline/Device/Hörtests getrennt
- [ ] Studio-to-Game und Owner-Abnahme

### Quellen & Keywords (AUD)

[`tools/world_editor/CMakeLists.txt`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/CMakeLists.txt) · [`game/src/audio/GameAudio.cpp`](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/audio/GameAudio.cpp) · [`game/include/nemisis/audio/GameAudio.hpp`](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/include/nemisis/audio/GameAudio.hpp) · [`engine/include/novacore/platform/AudioOutput.hpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/include/novacore/platform/AudioOutput.hpp) · [miniaudio Manual](https://miniaud.io/docs/manual/) · [Steam Audio C API](https://valvesoftware.github.io/steam-audio/doc/capi/) · [`tests/game_audio_tests.cpp`](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/tests/game_audio_tests.cpp)

Keywords: AUD, Audio Engine, Events, Sample Clock, Voice Lifetime, Surface Audio, Spatialization, HRTF, Acoustics, Mixer, Studio.

---

<a name="kapitel-18"></a>

## 🧭 STU · Roadmap und Agent-Packages · Novacore Studio

**13 Phasen, 10 übergeordnete Packages.** Keine erfundenen Termine. Neue Aufgaben offen; P0/P1/P2 sind Planungsprioritäten. Frühere Fachaufgaben bleiben kanonisch.

- **STU-00 · Baseline & Native Validation** · CI-Blocker, tatsächliche Features, Revisionsnachweise und Cold/Warm-Messungen.
- **STU-01 · Correctness Foundation** · Dirty State, Safe Save, Input Recovery und Playtest Ownership; WLD-10 Source Protection wiederverwenden.
- **STU-02 · Studio Application Architecture** · Lifecycle, Services, allgemeine Documents und Commands; existierende World-/Grip-Adapter erhalten.
- **STU-03 · UI Framework & Design System** · Dear ImGui behalten, gemeinsame Components/Properties, Docking, DPI, Draw-Packet-Verträge.
- **STU-04 · Viewport & Preview Runtime** · Offscreen Targets, Camera/Input Revision, cancellable Jobs, Resource Leases, Preview Worlds.
- **STU-05 · Content & Asset Management** · AST Import/Reimport/Cook, revisionsbasierte World Refreshes, echte Job-/Dependency-/Asset-Status.
- **STU-06 · World & Construction Tools** · CORE-/WLD-Hierarchy, Prefabs, Construction, Terrain, Collision, Cells im vorhandenen Workspace.
- **STU-07 · Character & Rig Designer** · Character Archetype, Movement Controller, Rig/IK, Attachments und First-/Third-Person.
- **STU-08 · Animation & Graph Authoring** · Gemeinsamer Graph Canvas und Timeline, persistente Animation Assets, Retarget Preview.
- **STU-09 · Materials, Gameplay, Audio & UI** · Parameterbasierte Material- und fachliche Authoring-Tools, gemeinsame Graph UI, RmlUi Preview.
- **STU-10 · Laboratories & Diagnostics** · CORE Metrics und fachliche Diagnostics, reproduzierbare Fixture Runner.
- **STU-11 · Project & Playtest Technology** · Project Manifest, statische Extensions, Prozess-Sessions, sichere CLI und Agent-Tools.
- **STU-12 · Production Acceptance** · Native UI, Hardware, Runtime-Roundtrips, Soak, Recovery und Owner-Abnahme.

| Package | Priorität | Auftrag |
| --- | --- | --- |
| STU-P01 | P0 | Native Validation, CI und Revision Compatibility |
| STU-P02 | P0 | Document Lifecycle, Save Safety und Playtest Ownership |
| STU-P03 | P0 | Studio UI Framework, Input und Design System |
| STU-P04 | P1 | Asynchronous Assets und Preview Runtime |
| STU-P05 | P1 | World-, Prefab- und Construction-Authoring |
| STU-P06 | P1 | Character Designer, Rigging und First Person |
| STU-P07 | P1 | Timeline und allgemeine Graph-Authoring-Technologie |
| STU-P08 | P2 | Material-, Gameplay-, Audio- und UI-Editor |
| STU-P09 | P1 | Diagnostics und Engine Laboratories |
| STU-P10 | P2 | Project Services, Agent Tools und Production Acceptance |

---

### STU-00 · Baseline & Native Validation

CI-Blocker, tatsächliche Features, Revisionsnachweise und Cold/Warm-Messungen.

**Gate:** Exakte Source-/Build-/Device-Identität, acht native Prüfschritte mit separater physischer/Owner-Abnahme.

- **Neue native Tasks · 0/3** · 0 %

↳ [STU · P0 · STU-00 · STU-P01a · Studio Baseline und echte Editor-Workloads erfassen](../tasks/STU.md#stu-0e6eb00f)
STU-T01–05, T25, T36: belegte Baseline inklusive fehlender Messungen; keine Gallery-Zahlen als Studio-Benchmark.

↳ [STU · P0 · STU-00 · STU-P01b · SDL-/X11-Startup-Abbruch des nativen Construction-Gates diagnostizieren](../tasks/STU.md#stu-a1b082a7)
STU-T01–03: reproduzierbarer grüner vollständiger Native-Lauf; kein Beweis eines Wall-/Room-Algorithmusfehlers aus dem bisherigen Abbruch.

↳ [STU · P0 · STU-00 · STU-P01c · Studio Capability- und Revisions-Preflight vor Authoring ergänzen](../tasks/STU.md#stu-1d0b022a)
STU-T04–05: inkompatibler Consumer sichtbar abgelehnt; kein automatischer Repin.

**Vorhandene kanonische Fachaufgaben / gemeinsame Abhängigkeiten:**

↳ [HQ · P0 · Revisionsregister vor Consumer-Test aktualisieren](../../INTEGRATION.md#hq-3d61414d)
Studio Main vs. tatsächliche Game/UI-Pins, Schema 4 / 3, ImGui-Pin und sechs erfolgreiche native Schritte plus X11-Abbruch und nicht erreichten Workspace-Test getrennt dokumentieren.

↳ [HQ · P0 · #128-Kandidat gegen Game und Studio validieren](../../INTEGRATION.md#hq-d697e9b8)
#128-Kandidat auf exakt gepinntem Game/Editor prüfen; Save Grip und Mesh-Collision-Inspector sind kein tatsächlicher Runtime-Nachweis.

↳ [HQ · P0 · Produktionspin nach Freigabe migrieren](../../INTEGRATION.md#hq-b7530974)
Vor Repin STU-T04–05, WLD Schema-4 und vollständige native Consumer-Gates belegen; kein automatischer Pinwechsel.

↳ [STU · P0 · #128 Mesh-Box-Kollision am Kandidaten prüfen](../tasks/BASE.md#stu-a7d8fd76)
Engine Main Schema 4 vs. gepinnter Game Schema 3 sichtbar prüfen; Preview Inspector allein gilt nicht als KCC-Nachweis.

↳ [STU · P1 · Launcher, Focus und Workspace-Wechsel regressionsprüfen](../tasks/BASE.md#stu-fbce8b99)
Native CI 04.12.: sechs vorherige Schritte bestanden, Construction x11 not available vor Readiness, Workspace nicht erreicht. Fehler isolieren und alle acht Suites ohne Null-Fallback ausführen.

↳ [NEM · P0 · WLD-01 · WLD-P02c · World-Schema-4-Consumer-Gate am tatsächlichen Game-/Studio-Pin durchführen](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/WLD.md#nem-743e66c1)
Schema-4 Gate auch als geladene World/GameplayManifest Identity im tatsächlichen Playtest melden, kein stiller Pinwechsel.

---

### STU-01 · Correctness Foundation

Dirty State, Safe Save, Input Recovery und Playtest Ownership; WLD-10 Source Protection wiederverwenden.

**Gate:** Keine unbemerkten Source-Verluste, alten Dialogantworten, ungültigen Gesten oder unbeabsichtigten Prozesse.

- **Neue native Tasks · 0/4** · 0 %

↳ [STU · P0 · STU-01 · STU-P02a · Projektweiten Dirty State für Map, Grip und weitere Dokumente absichern](../tasks/STU.md#stu-5174cdbe)
STU-T06, T08–09, T26–27: Dirty Grip bleibt erhalten bis bestätigtem Save/Discard; Source-Konflikt über WLD-10.

↳ [STU · P0 · STU-01 · STU-P02b · Native Dialog Requests und Cancellation an Document-Lifetime binden](../tasks/STU.md#stu-14473a58)
STU-T06–09, T15: nur aktuelle autorisierte Dialogantwort ändert Dokument oder Zielpfad.

↳ [STU · P0 · STU-01 · STU-P02c · Expliziten Stop-/Detach- und Exit-Vertrag für externe Playtests entwickeln](../tasks/STU.md#stu-805d50cc)
STU-T34: nachvollziehbarer Prozesszustand, kein unbeabsichtigter orphaned Prozess; bewusstes Detach bleibt erlaubt.

↳ [STU · P0 · STU-01 · STU-P03a · Input Queue Overflow und Gesture Recovery sicher behandeln](../tasks/STU.md#stu-7ed621df)
STU-T14–16: keine ungewollte Mutation, kein stuck capture, geeigneter Recovery statt Session-Abbruch.

**Vorhandene kanonische Fachaufgaben / gemeinsame Abhängigkeiten:**

↳ [STU · P0 · WLD-10 · WLD-P03d · Byte-bounded Editor History, sichere Source Revision und Recovery ergänzen](../tasks/WLD.md#stu-1b36d65b)
Kanonischer Save-/History-/Recovery-Owner; byte budget, external SourceRevision und SaveConflict auch für Grip/weitere Document Types als gemeinsamer Service.

↳ [STU · P1 · World: geordnete Multi-Selection mit Gruppen-Undo](../tasks/BASE.md#stu-abaf3bf8)
Geordnete Multi-Selection über gemeinsame EditorTransaction; Mixed Values und compatible property schema, atomarer Undo/Cancel bei ungültiger Teiloperation.

↳ [STU · P0 · #128 Grip-Offsets am Kandidaten prüfen](../tasks/BASE.md#stu-d356f998)
Grip Dirty State bei sauberer Map, Close/Open, Catalog Revision und Save Failure prüfen; keine unbemerkte Verwerfung. Tatsächlicher ANM Game-Consumer separat.

↳ [STU · P0 · WLD-10 · WLD-P10a · Abgestufte World Validation und Preview Snapshot Playtest bereitstellen](../tasks/WLD.md#stu-1bc03887)
Preview Snapshot als validierte immutable Playtest Revision mit Build/Manifest handshake, kein normales Source Save nötig und kein versteckter overwrite.

---

### STU-02 · Studio Application Architecture

Lifecycle, Services, allgemeine Documents und Commands; existierende World-/Grip-Adapter erhalten.

**Gate:** Mehrere Document Types mit stabilen IDs, transaktionaler Bearbeitung und kontrolliertem Shutdown.

- **Neue native Tasks · 0/3** · 0 %

↳ [STU · P1 · STU-02 · STU-P02d · EditorApplication in Lifecycle und spezialisierte Services extrahieren](../tasks/STU.md#stu-eacf4150)
STU-T14, T24, T34, T36: kleiner koordinierender Loop ohne konkurrierenden Engine Core.

↳ [STU · P1 · STU-02 · STU-P02e · Gemeinsamen EditorDocumentManager und stabile Document-Identitäten bereitstellen](../tasks/STU.md#stu-dc5f94ce)
STU-T06, T10, T14, T26–27: gemeinsames Dokument, mehrere Views, keine unabhängigen widersprüchlichen Kopien.

↳ [STU · P1 · STU-02 · STU-P02f · Typisierte Editor Commands und generische Transaktionen entwickeln](../tasks/STU.md#stu-cbb189ab)
STU-T07–13, T27–31: transaktionale Änderungen, vollständiges Rollback; bestehende World History bleibt kompatibel.

**Vorhandene kanonische Fachaufgaben / gemeinsame Abhängigkeiten:**

↳ [ENG · P1 · CORE-08 · CORE-P09a · Stabile Component Schema IDs und Property Reflection Registry entwickeln](../../engine/tasks/CORE.md#eng-52df5ff5)
PropertySchema mit field ID, units, range, defaults, read-only, asset kind und validation; Inspect/Author/PreviewEdit/RuntimeCommand unterscheiden.

↳ [ENG · P1 · CORE-08 · CORE-P09b · Versionierte Component Serialization und Schema Migration bereitstellen](../../engine/tasks/CORE.md#eng-e473ac1b)
Stabile Component Schema IDs und Migrationsfehler in Editor Document Manager anzeigen; save only valid candidate.

↳ [STU · P1 · CORE-10 · CORE-P10d · Entity Browser, Query Builder und Component Inspector in Studio integrieren](../tasks/CORE.md#stu-ae3351ba)
Entity Browser/Component Inspector konsumiert shared Studio Property/Document Commands und CORE Reflection, kein Zugriff auf private Storage Pools.

↳ [STU · P1 · CORE-10 · CORE-P10f · Config Candidate, Schema Errors und sichere Revisionsvorschau im Studio zeigen](../tasks/CORE.md#stu-4ab9caa9)
Config Candidate als registrierter Document-Type; Last Known Good und typed schema errors, dirty/source conflict sichtbar.

---

### STU-03 · UI Framework & Design System

Dear ImGui behalten, gemeinsame Components/Properties, Docking, DPI, Draw-Packet-Verträge.

**Gate:** Konsistente native Input-/Layout-/GPU-Verträge, tatsächliche Interaktion auf unterstützten Plattformen.

- **Neue native Tasks · 0/5** · 0 %

↳ [STU · P1 · STU-03 · STU-P03b · Workspace Registry und gemeinsames Command Routing einführen](../tasks/STU.md#stu-8793b3d9)
STU-T14–15, T19: Workspace-Wechsel ändert keine unbeteiligten Dokumente und erhält Layouts.

↳ [STU · P1 · STU-03 · STU-P03c · Studio Component Library und konsistente Design Tokens auf ImGui aufbauen](../tasks/STU.md#stu-3e298029)
STU-T13–19, T25: konsistente bedienbare Komponenten, keine Mock Controls als Runtime Feature.

↳ [STU · P1 · STU-03 · STU-P03d · Typisierten Property Editor an CORE Reflection und Document Commands anbinden](../tasks/STU.md#stu-4445964b)
STU-T12–13, T29–31: validierte Property erreicht tatsächliches Document/Runtime-Schema, keine freie Autoritätsmutation.

↳ [STU · P1 · STU-03 · STU-P03e · Versionierte persönliche Docking- und Layout-Profile entwickeln](../tasks/STU.md#stu-71acc880)
STU-T17–19: persönliche Layouts bleiben nutzbar und ändern keinen Gameplay-Fingerprint.

↳ [STU · P1 · STU-03 · STU-P03f · DPI-, Font- und Coordinate-Contracts für Studio absichern](../tasks/STU.md#stu-826499dc)
STU-T17–19: lesbarer, korrekt bedienbarer Editor; numerische Scissor-Tests ersetzen kein HiDPI-Hardware-Gate.

**Vorhandene kanonische Fachaufgaben / gemeinsame Abhängigkeiten:**

↳ [STU · P0 · Native Owner-/HiDPI-Abnahme durchführen](../tasks/BASE.md#stu-01348655)
Physisches Owner-/HiDPI-Gate 960×540 bis 4K, 100/125/150/200%, Fokus, Drag, Dock, Font und tatsächliches Picking; historische native Software-Vulkan-Evidenz getrennt.

↳ [ENG · P1 · B3 Presentation / Targets: Resize-Lifetime-Gate](../../engine/tasks/BASE.md#eng-b7f1b167)
Offscreen Preview Target als RND-Consumer mit Color/Depth/Resize/Frame-slot-Leases und UI Sampling prüfen; keine separaten Vulkan Devices.

↳ [STU · P1 · Launcher, Focus und Workspace-Wechsel regressionsprüfen](../tasks/BASE.md#stu-fbce8b99)
Native CI 04.12.: sechs vorherige Schritte bestanden, Construction x11 not available vor Readiness, Workspace nicht erreicht. Fehler isolieren und alle acht Suites ohne Null-Fallback ausführen.

---

### STU-04 · Viewport & Preview Runtime

Offscreen Targets, Camera/Input Revision, cancellable Jobs, Resource Leases, Preview Worlds.

**Gate:** Ein tatsächlicher unabhängiger Preview-Viewport mit Rendering-/Input-/Lifetime-Parität.

- **Neue native Tasks · 0/5** · 0 %

↳ [STU · P1 · STU-04 · STU-P04c · Cancellable Preview Request Service über AST und CORE aufbauen](../tasks/STU.md#stu-30e0c0f1)
STU-T22–24: UI bleibt bedienbar, stale Results ersetzen nie die gültige Preview.

↳ [STU · P1 · STU-04 · STU-P04d · Preview-Session- und Asset-Revision-Lifetime vereinheitlichen](../tasks/STU.md#stu-1732e40b)
STU-T22–24, T27: richtige Revision, keine verwaisten Handles oder unerwarteten Working-State-Verluste.

↳ [STU · P1 · STU-04 · STU-P04e · Viewport Service mit unabhängiger Camera und gültiger Input-Revision integrieren](../tasks/STU.md#stu-c35f0efd)
STU-T17–18, T22–24: unabhängige Preview mit exakter Input-Zuordnung.

↳ [STU · P1 · STU-04 · STU-P04f · Isolierte Preview Worlds und gemeinsame Simulation-Lifecycle etablieren](../tasks/STU.md#stu-95292489)
STU-T14, T24, T27, T31, T36: echte gemeinsame Runtime in isolierter Preview, kein voll eingebetteter Match vor Freigabe.

↳ [STU · P2 · STU-04 · STU-P04g · Mehrere Viewports und Dirty Rendering als begrenzten Pilot evaluieren](../tasks/STU.md#stu-93f3fe4f)
STU-T24, T36: messbarer Nutzen und budgetierte Viewports; keine Produktivzusage vor Benchmark.

**Vorhandene kanonische Fachaufgaben / gemeinsame Abhängigkeiten:**

↳ [ENG · P0 · RND-02 · Mesh- und Textur-Uploads asynchron batchen](../../engine/tasks/RND.md#eng-484037e2)
VulkanUiRenderer::upload als spezifischen UI-Consumer des gemeinsamen Schedulers migrieren: vkQueueWaitIdle im vereinbarten Warm Path eliminieren, cold/warm separat messen.

↳ [ENG · P0 · RND-01 · GPU-Allokation, Speicherbudget und Retirement vereinheitlichen](../../engine/tasks/RND.md#eng-7a184f4b)
UI Texture und Offscreen RenderTarget Leases bis tatsächlicher Slot-Fence; Descriptor-/Texture-/VRAM-Budget getrennt erfassen.

↳ [ENG · P0 · AST-07 · Typisierte Asset Handles, Revisionen und CPU-Leases entwickeln](../../engine/tasks/AST.md#eng-dd651d0b)
Preview- und Document-Leases schützen alte AssetRevision bis Background Job und tatsächliche GPU Completion beendet sind.

↳ [ENG · P1 · AST-07 · Transaktionalen Reimport und Hot Reload mit Revision Swap entwickeln](../../engine/tasks/AST.md#eng-b3510e93)
Cancellable Reimport/Preview A→B→A und same GUID/new revision; Kandidat erst nach CPU/GPU-Validation publizieren.

↳ [STU · P1 · WLD-10 · WLD-P05d · Beschleunigtes World Picking und Surface Placement integrieren](../tasks/WLD.md#stu-f1692402)
Beschleunigtes Picking muss dieselbe tatsächlich gezeigte Camera/ViewportRevision und exakten Referenzhit verwenden, DPI/resize testen.

---

### STU-05 · Content & Asset Management

AST Import/Reimport/Cook, revisionsbasierte World Refreshes, echte Job-/Dependency-/Asset-Status.

**Gate:** Neue gültige Assets importieren, prüfen, speichern und tatsächlich im Spiel konsumieren.

- **Neue native Tasks · 0/2** · 0 %

↳ [STU · P1 · STU-05 · STU-P04h · WorldMeshResources auf revisionsbasierte Dirty- und Dependency-Deltas umstellen](../tasks/STU.md#stu-bb7db904)
STU-T22–25: gültige Resource Counts und messbarer Warm-Path ohne redundanten Import.

↳ [STU · P1 · STU-05 · STU-P04i · Content Manager Actions und Asset-Status an AST-Workflow anbinden](../tasks/STU.md#stu-a7ac7e28)
STU-T22–25, T36: Status ist echte Asset-Revision und tatsächliches Job-Ergebnis.

**Vorhandene kanonische Fachaufgaben / gemeinsame Abhängigkeiten:**

↳ [STU · P1 · AST-09 · Content Import Wizard und transaktionalen Reimport integrieren](../tasks/AST.md#stu-c12af618)
Import Wizard nutzt gemeinsamen Preview Request/CORE Job Scope und typed Document Commit; stale/cancel result nicht veröffentlichen.

↳ [STU · P1 · AST-09 · Asset Inspector, Dependency Viewer und Thumbnail-Cache ausbauen](../tasks/AST.md#stu-7e7de28b)
Vorhandener Asset Inspector/Thumbnail Cache verwendet STU Component Library, echte Job-/Revision-/Dependency-Status und bounded cache; filter/clipper erhalten.

↳ [STU · P1 · Content Browser: Portal Drag/Cancel/Undo abnehmen](../tasks/BASE.md#stu-61ae9cc1)
Portal Drag mit delayed Asset Result, A→B→A, Cancel/Undo und gültiger AssetRevision prüfen; keine veraltete Preview Publication.

---

### STU-06 · World & Construction Tools

CORE-/WLD-Hierarchy, Prefabs, Construction, Terrain, Collision, Cells im vorhandenen Workspace.

**Gate:** Frontier Yard und Nysa als echte Working-Copy-Roundtrips, mit Source Protection und PHY-Parität.

- **Neue native Tasks · 0/1** · 0 %

↳ [STU · P1 · STU-06 · STU-P05a · Gemeinsamen World-/Content-Authoring-Workflow als integrierten Slice abnehmen](../tasks/STU.md#stu-927c54c5)
STU-T05, T10–13, T24, T36 und WLD-Gates: ein durchgängiger Workflow; eigentliche WLD-Funktion bleibt im Fachteam.

**Vorhandene kanonische Fachaufgaben / gemeinsame Abhängigkeiten:**

↳ [STU · P1 · WLD-10 · WLD-P04h · World Outliner, Layers und Prefab-Overrides im bestehenden World Workspace integrieren](../tasks/WLD.md#stu-b48bda7c)
World Outliner/Hierarchy/Layers/Prefab Overrides nutzen gemeinsame Document Commands, stable Object IDs und selection.

↳ [STU · P1 · WLD-10 · WLD-P04i · Construction-, Workplane- und Prefab-Tools in World Studio erweitern](../tasks/WLD.md#stu-1489773a)
Room/Wall/Workplane-Tools in gemeinsame Gesture/Transaction UI einbinden; Preview ohne Source Mutation, atomic grouped undo und real collider roundtrip.

↳ [STU · P1 · WLD-10 · WLD-P08f · Terrain- und Foliage-Authoring als kleine validierte Slices integrieren](../tasks/WLD.md#stu-7146148c)
Terrain/Foliage Editing über gemeinsame DocumentTransactions und echte WLD/PHY/RND validation; große History payload budgetieren.

↳ [STU · P1 · WLD-10 · WLD-P08g · Environment-, Light- und Surface-Regions in bestehende World-Inspector-Panels integrieren](../tasks/WLD.md#stu-72c532ca)
Environment/Light/Surface authoring nutzt gemeinsame Property schema und persistente Profile, getrennt von Preview-only Shading.

↳ [STU · P1 · WLD-10 · WLD-P06g · World Cell-, Cook- und Residency-Inspector in Diagnostics integrieren](../tasks/WLD.md#stu-2e7c0d73)
Cell/Cook/Residency Status in gemeinsamer Diagnostics Capture mit WorldRevision/actual result; kein Mock Fortschritt.

↳ [STU · P0 · WLD-10 · WLD-P10a · Abgestufte World Validation und Preview Snapshot Playtest bereitstellen](../tasks/WLD.md#stu-1bc03887)
Preview Snapshot als validierte immutable Playtest Revision mit Build/Manifest handshake, kein normales Source Save nötig und kein versteckter overwrite.

↳ [STU · P0 · WLD-12 · WLD-P10c · World Studio-to-Game-to-Server Roundtrip und Owner-Abnahme durchführen](../tasks/WLD.md#stu-f389b34c)
WLD World Roundtrip: Native Construction aktuell Startup x11 not available; sechs vorherige Schritte bestanden, Workspace nicht erreicht. Kein Construction-Algorithmusfehler belegt.

↳ [STU · P1 · PHY-10 · PHY-P10b · Physics Inspector, Collision Authoring und Debug Draw in vorhandene Views integrieren](../tasks/PHY.md#stu-f1c84b48)
Collider-/Constraint-/Query Inspector nutzt gemeinsame Document/Property Commands und tatsächliche PHY Fixture Runner; sichtbare erzeugte Shape statt nur Wunschparameter.

---

### STU-07 · Character & Rig Designer

Character Archetype, Movement Controller, Rig/IK, Attachments und First-/Third-Person.

**Gate:** Gespeichertes Character-/Rig-Profile tatsächlich im Nemisis-Consumer; gemeinsame Pose und Motor.

- **Neue native Tasks · 0/3** · 0 %

↳ [STU · P1 · STU-07 · STU-P06a · Character-Archetype-Assembly als gemeinsames Document und Editor Workflow integrieren](../tasks/STU.md#stu-4395fa67)
STU-T26, T31, T36: echtes zusammengesetztes Character-Archetype-Asset; kein zweiter Character Motor.

↳ [STU · P1 · STU-07 · STU-P06b · First-/Third-Person Preview-Perspektiven auf gemeinsamen Rig- und Camera-Vertrag anbinden](../tasks/STU.md#stu-46c2d39c)
STU-T26–27, T36: tatsächlicher Studio-to-Nemisis-Rig-Roundtrip, keine Mock-Pose.

↳ [STU · P1 · STU-07 · STU-P06c · Character Preview auf gemeinsame GPU-Palette und CPU-Referenz integrieren](../tasks/STU.md#stu-3b66a4d5)
STU-T24, T27–28, T36: echter gemeinsamer Skinning Consumer, CPU-Referenz bleibt erhalten.

**Vorhandene kanonische Fachaufgaben / gemeinsame Abhängigkeiten:**

↳ [STU · P1 · MOV-10 · MOV-P10a · Movement Inspector und Character Controller Profile Designer integrieren](../tasks/MOV.md#stu-8dd68d5a)
Character Controller Profile Designer nutzt gemeinsames Character Document und required/exclusive component constraints; echte MOV Motor-/Replay-Parität.

↳ [STU · P1 · MOV-10 · Input Mapping Editor, Deadzone-/Sensitivity-Preview und Context Diagnostics ergänzen](../tasks/MOV.md#stu-9d15007f)
Input Binding Editor nutzt gemeinsame validierte Property Controls und Context/Gesture Ownership; keine parallele Binding-Registry.

↳ [STU · P1 · MOV-10 · MOV-P10b · Movement Laboratory, Replay Timeline und Profile A/B in Diagnostics](../tasks/MOV.md#stu-cbbad4f3)
Movement Laboratory an gemeinsamen Fixture/Trace Runner, actual motor/profile revisions und first divergence; nicht eigene Preview-Simulation.

↳ [ENG · P1 · ANM-07 · ANM-P07a · GripProfile zu versioniertem Attachment-/Constraint-Asset erweitern](../../engine/tasks/ANM.md#eng-7f64a097)
Grip/Attachment Schema über registrierten persistenten Document-Type mit shared Dirty/Save/Undo und source revision authoren.

↳ [NEM · P1 · ANM-07 · ANM-P07b · Nemisis Equipment-Presentation auf gemeinsame Grip-/Socket-Verträge umstellen](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/ANM.md#nem-001124b9)
Echte Nemisis Equipment-Presentation mit gespeichertem Studio-Grip/Rig und shared pose/camera/clip identity abgleichen.

↳ [STU · P1 · ANM-10 · ANM-P10a · Character Rig Designer mit semantischen Joints und Constraints erweitern](../tasks/ANM.md#stu-b0b70845)
Rig Designer verwendet gemeinsames Character/Rig Document, typisierte Constraint-Properties und Runtime Preview; keine zweite IK-Lösung.

↳ [STU · P1 · ANM-10 · ANM-P10e · Gemeinsame Pose-, Skinning- und IK-Diagnostics im Character Workspace](../tasks/ANM.md#stu-8a2346e1)
Pose-/IK-/Skinning-Metriken aus tatsächlicher Preview- und Game-Revision; CPU/GPU-Fallback getrennt messen.

↳ [STU · P1 · ANM-12 · ANM-P10h · Studio-to-Game Rig-/Animation-Authoring-Acceptance durchführen](../tasks/ANM.md#stu-e47c85dd)
Studio-to-Game Rig-/Animation-Owner-Gate mit First-/Third-Person Perspektive, Grip Save/Reopen und actual consumer pose; native CI Startup separat.

↳ [STU · P1 · GPL-10 · GPL-P10a · Character Archetype und Attribute/Effect Inspector integrieren](../tasks/GPL.md#stu-a0a94a52)
Archetype/Attributes/Effects über shared Character Document und CORE PropertySchema; Required/Exclusive Dependencies validieren.

↳ [STU · P1 · GPL-10 · GPL-P10c · Inventory- und Equipment-Kompatibilitäts-Inspector entwickeln](../tasks/GPL.md#stu-470800c5)
Equipment/Inventory-Inspector verwendet typisierte shared property/asset picker und validation; keine freie Runtime Ownership-Mutation.

---

### STU-08 · Animation & Graph Authoring

Gemeinsamer Graph Canvas und Timeline, persistente Animation Assets, Retarget Preview.

**Gate:** Fachlich validierte Graphs und Clips durch ANM Runtime reproduzierbar auswerten.

- **Neue native Tasks · 0/2** · 0 %

↳ [STU · P1 · STU-08 · STU-P07a · Wiederverwendbaren typisierten Studio Graph Canvas entwickeln](../tasks/STU.md#stu-c3d984be)
STU-T28–31, T36: UI ist Authoring und Debugging, keine zweite Graph Runtime.

↳ [STU · P1 · STU-08 · STU-P07b · Gemeinsame Timeline- und Track-Editor-Komponenten entwickeln](../tasks/STU.md#stu-890f43f9)
STU-T10, T27–28: echte persistente Timeline über ANM-Schema; kein direkter Source-Clip-Overwrite.

**Vorhandene kanonische Fachaufgaben / gemeinsame Abhängigkeiten:**

↳ [STU · P1 · ANM-10 · ANM-P10b · Persistente Pose Library, Clip Timeline und Sync-/Event-Marker authoren](../tasks/ANM.md#stu-068e3554)
Persistente ANM Pose/Clip/Sync-Marker über gemeinsame TimelineCanvas und DocumentTransactions; imported data immutable, working pose transient.

↳ [STU · P1 · ANM-10 · ANM-P10d · Animation Graph, Blend Space und Retarget Preview in bestehenden Views integrieren](../tasks/ANM.md#stu-2dd18a4b)
ANM Graph/Blend Space benutzt gemeinsamen typisierten GraphCanvas; fachliche Compilation/Evaluation bleibt ANM, actual node diagnostics.

↳ [STU · P1 · ANM-10 · ANM-P10e · Gemeinsame Pose-, Skinning- und IK-Diagnostics im Character Workspace](../tasks/ANM.md#stu-8a2346e1)
Pose-/IK-/Skinning-Metriken aus tatsächlicher Preview- und Game-Revision; CPU/GPU-Fallback getrennt messen.

---

### STU-09 · Materials, Gameplay, Audio & UI

Parameterbasierte Material- und fachliche Authoring-Tools, gemeinsame Graph UI, RmlUi Preview.

**Gate:** Mindestens ein vollständiger Runtime-Roundtrip je freigegebenem Dokumenttyp; optionale Graph R&D separat.

- **Neue native Tasks · 0/3** · 0 %

↳ [STU · P1 · STU-09 · STU-P08a · Persistenten parameterbasierten Material-Instance-Editor integrieren](../tasks/STU.md#stu-ecd7e21b)
STU-T29, T36: gültiger persistenter Parameter erreicht tatsächlichen Shader; RND/AST besitzen Fachsystem.

↳ [STU · P2 · STU-09 · STU-P08c · Begrenzten Material-/Shader-Graph als Research-Consumer authoren](../tasks/STU.md#stu-965926c3)
STU-T29–30: evaluierter Slice ohne produktive Zusage eines universellen Graphs.

↳ [STU · P2 · STU-09 · STU-P08e · UI Document Preview und typed RML/RCSS Authoring als Game-Consumer entwickeln](../tasks/STU.md#stu-706e3e52)
STU-T32, T36: ein reales UI-Dokument in Studio und Game, getrennte UI Frameworks.

**Vorhandene kanonische Fachaufgaben / gemeinsame Abhängigkeiten:**

↳ [STU · P2 · RND-08 · Renderer-Diagnostik und Authoring in bestehende Studio-Views integrieren](../tasks/RND.md#stu-e064ae8e)
Vorhandene RND Authoring-Task nutzt STU Property/Document/Viewport/Diagnostics; tatsächlicher Material-/Lighting-Consumer, keine separate Renderer-UI-Runtime.

↳ [ENG · P1 · AST-05 · Material-/Shader-Asset-Cook und Surface-Type-Referenzen definieren](../../engine/tasks/AST.md#eng-89dd22b8)
Material-/Shader-Cook als gemeinsame Compile-/Reflection- und Last-Known-Good Pipeline; STU zeigt nur fachlich gültige Parameter/Errors.

↳ [STU · P1 · GPL-10 · GPL-P10a · Character Archetype und Attribute/Effect Inspector integrieren](../tasks/GPL.md#stu-a0a94a52)
Archetype/Attributes/Effects über shared Character Document und CORE PropertySchema; Required/Exclusive Dependencies validieren.

↳ [STU · P1 · GPL-10 · GPL-P10b · Ability Designer mit Conditions, Timing und Action Diagnostics integrieren](../tasks/GPL.md#stu-ca8f764d)
Ability Designer nutzt gemeinsame GraphCanvas UI nur für freigegebene GPL Operations; actual request/condition/commit/reject Event-Trace.

↳ [STU · P1 · GPL-10 · GPL-P10c · Inventory- und Equipment-Kompatibilitäts-Inspector entwickeln](../tasks/GPL.md#stu-470800c5)
Equipment/Inventory-Inspector verwendet typisierte shared property/asset picker und validation; keine freie Runtime Ownership-Mutation.

↳ [STU · P1 · GPL-10 · GPL-P10d · Interaction- und Scenario-Authoring in World/Diagnostics integrieren](../tasks/GPL.md#stu-63211079)
Interaction/Scenario Authoring als WLD typed markers + GPL Definitions; gemeinsame World Document Commands, actual playtest admission.

↳ [STU · P1 · AUD-11 · AUD-P10a · Sound Browser und Waveform Preview in bestehenden Content-Bereich integrieren](../tasks/AUD.md#stu-402cb1ef)
Sound Browser/Waveform Preview verwendet cancellable revision-aware Preview Service und tatsächliche AUD/AST assets, keine zweite Audio Runtime.

↳ [STU · P1 · AUD-11 · AUD-P10b · Sound Event Designer und Surface-/Action-Mapping authoren](../tasks/AUD.md#stu-0c25fcd6)
Sound Event/Surface/Action Authoring über gemeinsamen Document/Property/Graph UI-Vertrag und tatsächliche AUD evaluation; imported samples immutable.

↳ [STU · P1 · AUD-11 · AUD-P10c · Mixer-, Attenuation- und Voice-Inspector in Studio integrieren](../tasks/AUD.md#stu-9861331c)
Mixer Inspector verwendet shared typed property controls, actual bus gain/meter/voice diagnostics und AUD block publication.

↳ [STU · P1 · AUD-11 · AUD-P10d · Acoustic Region-, Emitter- und Room-Authoring in World Workspace integrieren](../tasks/AUD.md#stu-b3a7c3d8)
Acoustic Regions/Emitters/Rooms über gemeinsame World Documents, Preview World und echte AUD/PHY/WLD contracts authoren.

↳ [STU · P0 · AUD-12 · AUD-P10g · Audio Studio-to-Game-Roundtrip und native Owner-Abnahme durchführen](../tasks/AUD.md#stu-9c036666)
AUD Studio-to-Game Roundtrip als kanonisches Domain-Gate; shared Documents/Playtest und separate physische Hör-/Owner-Evidenz im STU-G06/G08.

---

### STU-10 · Laboratories & Diagnostics

CORE Metrics und fachliche Diagnostics, reproduzierbare Fixture Runner.

**Gate:** Echte Movement-/Physics-/Multiplayer-Probleme diagnostizieren, keine zweite fachliche Runtime.

- **Neue native Tasks · 0/2** · 0 %

↳ [STU · P1 · STU-10 · STU-P09a · Workspace-unabhängigen Diagnostics Capture und Source-Identität integrieren](../tasks/STU.md#stu-fc29c453)
STU-T25, T36: echte vergleichbare traces mit Source Identity, keine Mock-Metriken.

↳ [STU · P1 · STU-10 · STU-P09b · Gemeinsamen Laboratory Fixture Runner und Trace-Navigation integrieren](../tasks/STU.md#stu-a2d46810)
STU-T31, T35–36: gemeinsame Laboratory Infrastruktur, Fachsimulationen bleiben kanonisch.

**Vorhandene kanonische Fachaufgaben / gemeinsame Abhängigkeiten:**

↳ [STU · P1 · NET-11 · NET-P10b · Network Diagnostics und Command-/Baseline-Timeline in Studio](../tasks/NET.md#stu-7a762ebb)
Network Timeline nutzt Process/World/Match/Frame/Tick/Revision namespaces und kontinuierliche CORE Metrics; keine gemischten Editor/Game-Werte.

↳ [STU · P1 · NET-11 · Historical Gameplay-Pose-/Collision-Overlay im Character/Diagnostics Workspace](../tasks/NET.md#stu-ffeb98e5)
Historical pose/physics inspection über read-only shared trace/timeline; keine autoritativen State-Edits.

↳ [STU · P1 · SRV-11 · SRV-P09c · Server Inspector und Local Host Launcher in Diagnostics integrieren](../tasks/SRV.md#stu-56530bf8)
Local Host Launcher als Studio PlaytestSession mit kontrollierter ProcessGroup, Build/World/Manifest, isolate user profiles/ports und Exit Reason.

↳ [STU · P1 · CORE-10 · CORE-P10e · Memory Inspector, Job Timeline und System Graph in Diagnostics integrieren](../tasks/CORE.md#stu-5efcc7e3)
Memory/Job/System Graph Diagnostics beobachtet auch inaktive Workspaces, tatsächliche source/time validity erhalten.

↳ [STU · P1 · AUD-11 · AUD-P10e · Audio Diagnostics in bestehende Trace-/Memory-Ansichten einbinden](../tasks/AUD.md#stu-cabfb3db)
Audio metrics (device/voice/queue/DSP/underrun) an kontinuierliche source-namespaced Trace/Diagnostics UI; queue accepted ≠ hörbar.

↳ [STU · P1 · MOV-10 · MOV-P10b · Movement Laboratory, Replay Timeline und Profile A/B in Diagnostics](../tasks/MOV.md#stu-cbbad4f3)
Movement Laboratory an gemeinsamen Fixture/Trace Runner, actual motor/profile revisions und first divergence; nicht eigene Preview-Simulation.

↳ [STU · P1 · PHY-10 · PHY-P10b · Physics Inspector, Collision Authoring und Debug Draw in vorhandene Views integrieren](../tasks/PHY.md#stu-f1c84b48)
Collider-/Constraint-/Query Inspector nutzt gemeinsame Document/Property Commands und tatsächliche PHY Fixture Runner; sichtbare erzeugte Shape statt nur Wunschparameter.

---

### STU-11 · Project & Playtest Technology

Project Manifest, statische Extensions, Prozess-Sessions, sichere CLI und Agent-Tools.

**Gate:** Isoliertes Projekt mit exakten Revisionsverträgen bauen, prüfen und spielen.

- **Neue native Tasks · 0/4** · 0 %

↳ [STU · P1 · STU-11 · STU-P10a · Versionierte Playtest Sessions und Preview-Snapshot Consumer organisieren](../tasks/STU.md#stu-aea6faca)
STU-T05, T34–36: externer stabiler Playtest vor allgemeinem Embedded PIE.

↳ [STU · P1 · STU-11 · STU-P10b · Versionierten Project Service und explizite Pfad-/Build-Kontexte entwickeln](../tasks/STU.md#stu-c55645ae)
STU-T04–09, T14, T36: reproduzierbarer isolierter Projektkontext ohne automatische Pin- oder Source-Änderung.

↳ [STU · P1 · STU-11 · STU-P10c · Statisch registrierte Editor Extensions für Projekt- und Fachadapter entwickeln](../tasks/STU.md#stu-38610f2a)
STU-T04–05, T14, T36: Projektadapter modular, bestehende Source- und Consumer-Semantik erhalten.

↳ [STU · P1 · STU-11 · STU-P10d · Agent-freundliche CLI- und Validation-Schnittstellen aus gemeinsamen Services bereitstellen](../tasks/STU.md#stu-7f6e914f)
STU-T04, T07–08, T28–35: identische Validierung in CLI/UI, keine automatische Nexus- oder Git-Schreibaktion.

**Vorhandene kanonische Fachaufgaben / gemeinsame Abhängigkeiten:**

↳ [NEM · P0 · Reproduzierbaren vollständigen Match-Test erstellen/prüfen](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/BASE.md#nem-7893fa02)
Bestehenden Match-Test als gemeinsamen Studio PlaytestSession-Consumer nutzen: Build-/World-/Manifest-Handshake und isolierte Prozesse/Profiles.

↳ [NEM · P1 · Nysa-3 Authoring-Roundtrip am Consumer prüfen](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/BASE.md#nem-49af50ae)
Nysa Working Copy über gemeinsame Document Transaction und versionierten Playtest öffnen; kanonische .map und Cook Sources erhalten.

↳ [NEM · P0 · WLD-01 · WLD-P02d · Lokalen Playtest als abgestufte World-Validation organisieren](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/WLD.md#nem-5194d91a)
Abgestufte World Validation mit actual Game readiness/loaded revision verbinden; save/existence nicht allein playable.

↳ [STU · P0 · WLD-10 · WLD-P10a · Abgestufte World Validation und Preview Snapshot Playtest bereitstellen](../tasks/WLD.md#stu-1bc03887)
Preview Snapshot als validierte immutable Playtest Revision mit Build/Manifest handshake, kein normales Source Save nötig und kein versteckter overwrite.

↳ [NEM · P0 · WLD-02 · WLD-P03c · Persistente Nysa-Record-IDs und Promotion-Referenzen absichern](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/WLD.md#nem-d2ab168c)
Nysa Record identity und byte-preserving no-edit roundtrip beim statischen ProjectMapFormat-Adapter erhalten.

↳ [STU · P1 · SRV-11 · SRV-P09c · Server Inspector und Local Host Launcher in Diagnostics integrieren](../tasks/SRV.md#stu-56530bf8)
Local Host Launcher als Studio PlaytestSession mit kontrollierter ProcessGroup, Build/World/Manifest, isolate user profiles/ports und Exit Reason.

---

### STU-12 · Production Acceptance

Native UI, Hardware, Runtime-Roundtrips, Soak, Recovery und Owner-Abnahme.

**Gate:** Nachvollziehbare Akzeptanz des freigegebenen Umfangs; keine automatische Freigabe durch Merge/CPU-CI.

- **Neue native Tasks · 0/1** · 0 %

↳ [STU · P0 · STU-12 · STU-P10e · Gemeinsame Studio Production Acceptance über tatsächliche Workflows durchführen](../tasks/STU.md#stu-6b57d20b)
STU-T01–36: Nachweise für tatsächlich freigegebenen Umfang; optionale Shader Graph/Multi-Viewport/Embedded PIE nicht automatisch Release-Pflicht.

**Vorhandene kanonische Fachaufgaben / gemeinsame Abhängigkeiten:**

↳ [STU · P0 · Native Owner-/HiDPI-Abnahme durchführen](../tasks/BASE.md#stu-01348655)
Physisches Owner-/HiDPI-Gate 960×540 bis 4K, 100/125/150/200%, Fokus, Drag, Dock, Font und tatsächliches Picking; historische native Software-Vulkan-Evidenz getrennt.

↳ [STU · P1 · ANM-12 · ANM-P10h · Studio-to-Game Rig-/Animation-Authoring-Acceptance durchführen](../tasks/ANM.md#stu-e47c85dd)
Studio-to-Game Rig-/Animation-Owner-Gate mit First-/Third-Person Perspektive, Grip Save/Reopen und actual consumer pose; native CI Startup separat.

↳ [STU · P1 · GPL-12 · GPL-P10f · Studio-to-Game-to-Server Gameplay Roundtrip abnehmen](../tasks/GPL.md#stu-500f11ea)
GPL Studio-to-Game-to-Server Gate bleibt kanonisch; gemeinsamer Document/Playtest/Manifest-Vertrag und tatsächliche Consumer-Evidenz in STU-G05/06.

↳ [STU · P1 · CORE-12 · CORE-P10h · Core-/ECS-Inspector und Studio-to-Game-to-Headless-Roundtrip abnehmen](../tasks/CORE.md#stu-e6c1caa3)
CORE Roundtrip als eigener Gate im Studio Acceptance; tatsächliche Runtime-Publikation, kein statischer UI/Formatnachweis als Consumer-Erfolg.

↳ [STU · P0 · WLD-12 · WLD-P10c · World Studio-to-Game-to-Server Roundtrip und Owner-Abnahme durchführen](../tasks/WLD.md#stu-f389b34c)
WLD World Roundtrip: Native Construction aktuell Startup x11 not available; sechs vorherige Schritte bestanden, Workspace nicht erreicht. Kein Construction-Algorithmusfehler belegt.

↳ [STU · P0 · AUD-12 · AUD-P10g · Audio Studio-to-Game-Roundtrip und native Owner-Abnahme durchführen](../tasks/AUD.md#stu-9c036666)
AUD Studio-to-Game Roundtrip als kanonisches Domain-Gate; shared Documents/Playtest und separate physische Hör-/Owner-Evidenz im STU-G06/G08.

### 🚦 Fünf integrierte Vertical Slices

- **1 · Reliable Studio Foundation** · Native CI, Save, Dirty State, Input, Document Transactions und Diagnostics
- **2 · World & Content Workflow** · Frontier Yard/Nysa bearbeiten, Save/Reopen/Cook/Playtest
- **3 · Character & First Person** · Import, Motor/Abilities, Rig, Equipment, tatsächlicher Game-Consumer
- **4 · Animation & Material** · Persistente Timeline/Graph/Material Instance und echte Preview
- **5 · Full Game Development Environment** · Freigegebene GPL/AUD/UI Authoring-Tools, Laboratories, Production-Gates

Nicht alle Phasen sind rein sequentiell. Native Task-Abhängigkeiten sind maßgeblich; fachliche Consumer und Pilot-Reihenfolge koordinieren. Optionale Research-Aufgaben (mehrere Viewports, Shader Graph, UI Authoring, dynamische Plugins, Embedded PIE) sind nicht automatisch Release-Pflicht.

### 🔗 Quellen und Keywords · STU

Fachanalyse 06.12.2026 · Engine `b1d639714f68d0d472e1cf8e9c56786522a390ef` · Game `2abcee7e51987c221c7bb60c9b6f2874d54ce116` · beide Game/UI-Pins `4957f2de14a10a8a49c74bc18d77e3904e5375bf`. Dokumentation 07.12.2026.

[`tools/world_editor/CMakeLists.txt`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/CMakeLists.txt) · [`tools/world_editor/app/EditorApplication.cpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/app/EditorApplication.cpp) · [`tools/world_editor/document/EditorSession.hpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/document/EditorSession.hpp) · [`tools/world_editor/document/WorldFile.cpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/document/WorldFile.cpp) · [`tools/world_editor/ui/studio/StudioUi.cpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/ui/studio/StudioUi.cpp) · [`tools/world_editor/ui/studio/StudioDrawData.cpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/ui/studio/StudioDrawData.cpp) · [`tools/world_editor/ui/studio/ImGui.cmake`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/ui/studio/ImGui.cmake) · [`tools/world_editor/workspaces/StudioWorkspace.hpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/workspaces/StudioWorkspace.hpp) · [`tools/studio/Run-StudioValidation.py`](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/tools/studio/Run-StudioValidation.py) · [`docs/NOVACORE_STUDIO_LAUNCHER.md`](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/docs/NOVACORE_STUDIO_LAUNCHER.md) · [`docs/ui/UI_ROADMAP.md`](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/docs/ui/UI_ROADMAP.md) · [Native CI](https://github.com/YoungJibbit95/Nemisis/actions/runs/47352905858/job/145109749214)

Keywords: STU, Studio, Editor, Document, Transactions, ImGui, Preview, RmlUi, Runtime Roundtrip, Native QA.
