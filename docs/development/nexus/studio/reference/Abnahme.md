# 🛠️ Studio Acceptance Lab

[Gemeinsame Integration](../../README.md) · [NovaCore Engine](../../engine/README.md) · [Nemisis](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/README.md) · [NovaCore Studio](../README.md)

Nexus-Export vom 12. Dezember 2026 · [Aktueller Abgleich](../../README.md)

Datierte Messwerte und Fortschrittsanzeigen gelten für den jeweiligen Quellstand. Die verlinkten Aufgaben enthalten die Voraussetzungen und Abnahmekriterien.

<!-- Nexus note 5a446f60-0290-5419-b21f-d15d9e793a48 · 2026-12-07T09:36:04.950Z -->

- [🖥️ Native Matrix & Lesbarkeit](#kapitel-1)
- [🗺️ World & Content Browser](#kapitel-2)
- [🦴 Character, Animation & Grip](#kapitel-3)
- [🎨 Diagnostics, Materials & Skybox](#kapitel-4)
- [🧪 Renderer-Authoring · gemeinsame Abnahme](#kapitel-5)
- [📦 Content Acceptance · AST-09](#kapitel-6)
- [🧪 Weitere Views & Owner-Review](#kapitel-7)
- [🧪 PHY · Native Physics Authoring Acceptance](#kapitel-8)
- [🧪 MOV · Regression, Movement Lab & Acceptance](#kapitel-9)
- [📚 Quellen & Belege](#kapitel-10)
- [🧪 NET · QA, Network Laboratory und Regression Gates](#kapitel-11)
- [🧪 SRV · Dedicated Server QA & Acceptance · 06.12.2026](#kapitel-12)
- [🧪 ANM · Animation QA, Benchmarks & Acceptance · 06.12.2026](#kapitel-13)
- [🎮 Bereich 08 · Advanced Gameplay Framework](#kapitel-14)
- [🧪 GPL · Regression und Production Gates](#kapitel-15)
- [🧪 CORE-T01–T34 · Regressionen, Benchmarks und Production Gates](#kapitel-16)
- [🧪 WLD · QA, Regressionen und Production Gates](#kapitel-17)
- [🎧 AUD · QA, Regression & Production Gates](#kapitel-18)
- [🧪 STU · QA, Regressionen und Production Gates · Novacore Studio](#kapitel-19)

> **🛠️ Fachanalyse 12 · STU ergänzt**
>
> 12/14 Fachbereiche analysiert und dokumentiert; kein Engine-Fertigstellungsgrad. Neuer STU-Abschnitt weiter unten. 45 neue native Tasks offen. Frühere Fachwidgets bleiben historische Momentaufnahmen.

> **🎧 Fachanalyse 11 · AUD ergänzt**
>
> 11/14 Fachbereiche analysiert und dokumentiert; kein Engine-Fertigstellungsgrad. Neuer AUD-Abschnitt weiter unten. 52 neue native Tasks offen; frühere Fachwidgets bleiben historische Momentaufnahmen.

> **🗺️ Fachanalyse 10 · WLD ergänzt**
>
> 10/14 Fachbereiche analysiert und dokumentiert; kein Engine-Fertigstellungsgrad. WLD-Abschnitt in dieser Note weiter unten. Alle neuen Tasks offen; frühere Fachwidgets bleiben historische Momentaufnahmen.

**Editor-Workflows mit echten Projektdaten und sichtbaren Ergebnissen abnehmen** · Stand **5. Dezember 2026**

- **Verknüpfte QA-Aufgaben** · 5
- **Native Shell-Workspaces** · 5
- **Owner-/HiDPI-Gate** · offen

**Native QA**  **Owner-Abnahme offen**

> **Hinweis**
>
> Native Software-Vulkan-Tests, physische GPU-Tests und Owner-Designfreigabe getrennt protokollieren.

> **🌐 Fachanalyse 05 · NET jetzt dokumentiert**
>
> Neuer NET-Abschnitt weiter unten. 5 von 14 Bereichen analysiert und dokumentiert; kein Engine-Fertigstellungsgrad. Frühere RND-/AST-/PHY-/MOV-Statuswidgets sind historische Momentaufnahmen. Alle neuen NET-Aufgaben sind offen.

> **🎮 Fachanalyse 08 · GPL ergänzt**
>
> 8/14 Fachbereiche analysiert und dokumentiert. Kein Engine-Fertigstellungsgrad. Neuer GPL-Abschnitt weiter unten; alle neuen Aufgaben offen. Frühere Fachwidgets bleiben historische Momentaufnahmen.

---

<a name="kapitel-1"></a>

## 🖥️ Native Matrix & Lesbarkeit

**1280×800** und **1920×1080** plus physische HiDPI-Skalierung, DPI/OS/GPU/Backend exakt nennen. Aktueller Produktionspin getrennt von Engine-main-Kandidat. Bestehende Belege: sieben native Interaktionssuiten am Paar `ac065ce2 / 02205e10`, X11/lavapipe, reale Katalogdaten; Windows RTX 3070 Ti acht Checks an vorherigem Shell-Paar, kein allgemeines Hardware-Zertifikat.

- [ ] 1280×800 und 1920×1080 + reale HiDPI-Skalierung
- [ ] Owner bestätigt Bedienung und Lesbarkeit

↳ [STU · P0 · Native Owner-/HiDPI-Abnahme durchführen](../tasks/BASE.md#stu-01348655)
Fünf native Views auf 1280×800 und 1920×1080 plus physischer HiDPI prüfen. Inspector, Skeleton, Timeline, Fokus, Save/Undo und echte Daten. Owner-Freigabe separat protokollieren.

---

<a name="kapitel-2"></a>

## 🗺️ World & Content Browser

**World / Katalog:** echte Nysa-3 Karte öffnen; Portal/Instrument nach Name, Bild, Ordner suchen. Platzieren, Cancel, Transform, Undo/Redo, Save/Reopen und Play Map; dirty-map und History bei Workspace-Wechsel erhalten. Räume/Türen, Öffnung und beide Wandkollisionen im Spiel prüfen. Multi-Selection erst mit einem atomaren Undo und stabilen IDs akzeptieren.

- [ ] Katalog Drag/Cancel, Auswahl und History
- [ ] Save/Reopen, Play Map, Runtime-Kollision

↳ [STU · P1 · Content Browser: Portal Drag/Cancel/Undo abnehmen](../tasks/BASE.md#stu-61ae9cc1)
IDEA-5F7670A47255: vorhandene Suche, Folder, Thumbnails, Placement mit echtem Nemisis-Katalog prüfen. Portal finden, ziehen, platzieren, Undo/Redo; Cancel verändert Karte nicht.

---

<a name="kapitel-3"></a>

## 🦴 Character, Animation & Grip

**Character / Animation:** realer A1/GLB; helper visibility, joint selection, pose drag/Cancel, Bind-Pose-Reset, Clip-Scrub/Loop, lesbare Skeleton/Inspector-Werte.

**Grip/Collision (#128):** Weapon an animierter Hand mounten, lokale Offsets speichern/reopen, Profil im Consumer wiederverwenden; per-instance Box-Kollision, alte Dokumente ohne Schema-Bruch öffnen und Spieler-Kollision prüfen.

- [ ] A1 Joint-Edit/Cancel/Reset und Clip-Scrub
- [ ] Grip-/Mesh-Kollisionsprofil am exakten #128-Consumer

### 🔗 #128 Consumer-Gate

↳ [STU · P0 · #128 Grip-Offsets am Kandidaten prüfen](../tasks/BASE.md#stu-d356f998)
[#128](https://github.com/YoungJibbit95/Novacore-Engine/pull/128): animierter A1 Weapon-Mount, lokale Offsets speichern/reopen, Socket-/Profilvertrag und tatsächliche Spielpose. Nur Kandidaten-Test, noch keine Produktionspin-Änderung.

↳ [STU · P0 · #128 Mesh-Box-Kollision am Kandidaten prüfen](../tasks/BASE.md#stu-a7d8fd76)
Per-instance Box-Kollision editieren, persistieren, alte World-Dokumente unverändert kompatibel öffnen. Nysa-KCC Sweep, Wand/Öffnung, Maße und Runtime-Kollision gegen Studio vergleichen.

---

<a name="kapitel-4"></a>

## 🎨 Diagnostics, Materials & Skybox

**Diagnostics / Materials:** echte CPU-/GPU-Counters, fehlende Werte sichtbar als nicht verfügbar; Preview-Rim/Specular, PBR-Farbe, PNG/JPEG-Tiling und große Skybox mit identischer Kamera. 250× Boreas-Test in Nemisis #136 dokumentiert.

- [ ] Echte CPU-/GPU-Counter mit Einheiten prüfen
- [ ] PNG/JPEG, Tiling und PBR-Farbe am selben Asset vergleichen
- [ ] Große Skybox und Rim/Specular-Regler am exakten Pin testen

↳ [STU · P1 · PNG/JPEG, Tiling, Shading und Skybox regressionsprüfen](../tasks/BASE.md#stu-689f6bb0)
Identische Nysa-3 Karte/Kamera: katalogisierte Texturen, authored Basisfarbe, Tiling, Rim/Specular, finite große Skybox. Native UI-Eingabe und Runtime-Consumer am exakten Pin.

---

<a name="kapitel-5"></a>

## 🧪 Renderer-Authoring · gemeinsame Abnahme

- [ ] GPU-Capability und tatsächlichen aktiven Pfad unterscheiden; keine künstlichen Timings
- [ ] Material/Lighting/Environment Preview nutzt dieselben Engine Assets wie Game
- [ ] LOD/Mip/Residency/Overdraw-Inspector meldet tatsächliche Werte und Fallbacks
- [ ] Settings und Material-Instanzen speichern, erneut öffnen und Play Map prüfen
- [ ] Native Interaktion/HiDPI und exakter Consumer-Pin nachweisen

↳ [STU · P2 · RND-08 · Renderer-Diagnostik und Authoring in bestehende Studio-Views integrieren](../tasks/RND.md#stu-e064ae8e)
Derselbe native Studio-Task wie in Development; kein zusätzliches Aufgaben-Duplikat.

---

<a name="kapitel-6"></a>

## 📦 Content Acceptance · AST-09

- [ ] Echtes statisches GLB/FBX und Texture importieren, Profile/Source/Recipe/Hash und Validation sichtbar; keine manuelle C++-Änderung.
- [ ] Original vs. cooked Preview, Transform/Normals/UV Density/LOD/Collision sowie Skeleton/Clip im jeweiligen bestehenden Workspace prüfen.
- [ ] Material/Tiling ändern, gleiche Geometry-Ressource erhalten und korrekte Surface/Collision im Game bestätigen.
- [ ] Cancel bei Import/Preview/Drag, fehlerhafter Reimport und konkurrierender Thumbnail Job: kein Map-/Registry-Verlust.
- [ ] Stabile GUIDs/IDs, Dependency Viewer und Reverse Lookup an realen Projekt-Assets; tatsächliche Cook/Cache/Memory-Metriken.
- [ ] Save/Open/Play Map am exakten Pin; Nysa/Facility-Roundtrip, HiDPI/Scroll/Undo und native Owner-Review.

↳ [STU · P1 · AST-09 · Content Import Wizard und transaktionalen Reimport integrieren](../tasks/AST.md#stu-c12af618)
Studio Import Wizard/Reimport Acceptance.

↳ [STU · P1 · AST-09 · Asset Inspector, Dependency Viewer und Thumbnail-Cache ausbauen](../tasks/AST.md#stu-7e7de28b)
Inspector/Thumbnail/Dependency/Preview Acceptance.

↳ [STU · P1 · Content Browser: Portal Drag/Cancel/Undo abnehmen](../tasks/BASE.md#stu-61ae9cc1)
Vorhandene Portal Drag/Cancel/Undo Prüfung erneut verwenden.

---

<a name="kapitel-7"></a>

## 🧪 Weitere Views & Owner-Review

- **Verknüpfte QA-Aufgaben abgeschlossen (0/5)** · 0 %

*Momentaufnahme der verknüpften Tasks; kein Gesamtfortschritt. Bei Statusänderungen abgleichen.*

**Weitere Views:** je eine gespeicherte produktionsnahe Aktion, kein UI-Mockup als Abnahme.

> **Asset-Kriterien**
>
> Stabile IDs, Nutzungsrechte, Maße/Einheiten, Vorschau, Dateiformat, Materialien, Kollision, Reopen und Runtime. Keine automatische Kollisionsannahme aus sichtbarer Geometrie.

Datum · Workspace · Game/Engine-Pin · DPI · OS/Device · Daten/Asset-ID · Aktion · Ergebnis · Bild/Video · Bug-ID · Owner-Freigabe (ja/nein/ausstehend).

### ✅ Review abschließen

- [ ] Pin und tatsächliche Testumgebung erfasst
- [ ] Gespeicherte Daten im Spiel geprüft
- [ ] Screenshots / Run verlinkt
- [ ] Owner-Freigabe oder verbleibende Lücke dokumentiert

---

<a name="kapitel-8"></a>

## 🧪 PHY · Native Physics Authoring Acceptance

- [ ] Collider create/edit/remove, compound children, local transform/positive scale, undo/redo
- [ ] Collision layer/response, surface refs und character profile roundtrip
- [ ] Physics debug overlay aus tatsächlicher Engine Query, tick/revision sichtbar
- [ ] Constraint/trigger preview, invalid input und overflow sichtbar
- [ ] Nysa/Helion Save/Open → Game, explicit proxy geometry und Deko ohne Kollision
- [ ] Spawn-/Wand-/Öffnungs-/Stance-/Step-/Support-Fixtures im Consumer
- [ ] Native Owner-/HiDPI-Review getrennt von headless contract test

↳ [STU · P0 · #128 Mesh-Box-Kollision am Kandidaten prüfen](../tasks/BASE.md#stu-a7d8fd76)
Gemeinsame kanonische Aufgabe · vorhandenen Status und zugehörige Abnahmekriterien erhalten.

↳ [STU · P1 · PHY-10 · PHY-P10b · Physics Inspector, Collision Authoring und Debug Draw in vorhandene Views integrieren](../tasks/PHY.md#stu-f1c84b48)
Bestehende World/Character/Diagnostics/Content-Views erweitern: Collider/Compound/Convex/Mesh, Surface Types, Query Matrix, trigger/joint inspector, Capsule Profiles/clearance, support/step/sweep/normal/penetration overlays, native serialisierte edits/undo, real engine physics preview. Generische PhysicsDebugDraw extrahiert Daten, Renderer visualisiert ohne Vulkan-Abhängigkeit in Physics. Keine Mockmetriken.
Abnahme: Collider Create/Edit/Undo/Redo/Save/Open und versionierte Schema-Migration; Native HiDPI/Owner-/Roundtrip und Headless Contract Tests getrennt.

↳ [NEM · P1 · Nysa-3 Authoring-Roundtrip am Consumer prüfen](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/BASE.md#nem-49af50ae)
Gemeinsame kanonische Aufgabe · vorhandenen Status und zugehörige Abnahmekriterien erhalten.

↳ [STU · P0 · Native Owner-/HiDPI-Abnahme durchführen](../tasks/BASE.md#stu-01348655)
Gemeinsame kanonische Aufgabe · vorhandenen Status und zugehörige Abnahmekriterien erhalten.

---

<a name="kapitel-9"></a>

## 🧪 MOV · Regression, Movement Lab & Acceptance

**Baseline und Zielbudgets getrennt.** Die folgenden Tests sind geplant. Vorhandene Tests sind im Audit gelesen, nicht frisch ausgeführt. Historische Testnachweise bleiben unberührt.

- **Vorhandene Movement-Replay-Datei** · ~921 Zeilen
- **Simulations-Baseline** · 60 Hz
- **Renderer-Ziel** · 165 FPS
- **Neue Repros ausgeführt** · 0

### 🔎 Bestehende Tests erhalten und erneut ausführen

`movement_replay_tests.cpp` deckt Sprint, Ground Acceleration, Friction, Jump/DoubleJump/HoloStep, Coyote, Jump Buffer, Landing Jump, Dash Cooldown, Slide Duration/Steering/Boost, Wallrun/Grace/mirrored panels, Mantle, Crouch, Air Control, buffered Landing Slide, Replay Stability und Config ab. `input_command_tests.cpp` enthält Mouse Counts über 30/60/144/240 FPS, edge carry, mixed look, short trigger taps und slot policy. `player_camera_rig_tests.cpp` prüft confirmed camera travel, eye height, immediate view, FOV/ADS, bounded sway, landing/roll/reduced motion. `greybox_collision_tests.cpp` testet low passage, wall, ramp, fast sweeps und support. Prediction History und Match Tests gesondert. Bestehende Sprint-Slide-Jump Replay 30/60/144 nutzt nextTick-basierte synthetische Eingaben; kein realer zeitgestempelter Hardwaretest.

↳ [NEM · P1 · Movement-Lab: Mantle, Slide, Rampen und Kamera](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/BASE.md#nem-f70610b7)
Bestehende native Aufgabe bleibt kanonisch; siehe ergänzten MOV-Integrationsvertrag im Task.

↳ [ENG · P1 · KCC/Jolt/Sandbox-Regression prüfen](../../engine/tasks/BASE.md#eng-bfb8e6c0)
Bestehende native Aufgabe bleibt kanonisch; siehe ergänzten MOV-Integrationsvertrag im Task.

↳ [NEM · P0 · MOV-00 · MOV-P01 · Movement-/Input-/Camera-Baseline mit echten Tick-Traces erfassen](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/MOV.md#nem-82340e6a)
Auf unverändertem Build die vorhandenen Replays und Dev-Range-Routen erfassen. Tickweise Input-ID/Alter, gewünschte/Pre-Collision/Confirmed Velocity, Mode/Support, Ability-Timer, Collision-Korrektur, Kamera-Pose und Profile-Hash aufzeichnen. Separat Legacy Floor, authored und Match vergleichen. Baseline ohne Tuningänderung.

---

### 🧬 Konkrete Testmatrix MOV-T01 bis MOV-T25

**MOV-T24 · Studio Roundtrip / Replay**

Authoring, Undo/Redo, Save/Open, invalid profiles, real replay A/B, gleiche Engine/Map/Profile Revision.

- [ ] Baseline/Repro
- [ ] Kandidat/Regression
- [ ] Ergebnis und Trace dokumentiert

↳ [STU · P1 · MOV-10 · MOV-P10b · Movement Laboratory, Replay Timeline und Profile A/B in Diagnostics](../tasks/MOV.md#stu-cbbad4f3)
Zu prüfender Fall: Authoring, Undo/Redo, Save/Open, invalid profiles, real replay A/B, gleiche Engine/Map/Profile Revision.

---

### 📊 Hardware- und Workload-Matrix

| Dimension | Stufen |
| --- | --- |
| Render | 30, 60, 144, 165, 240 FPS |
| Simulation | 60 Baseline, 120/128 Hz Kandidaten |
| Frame Hitches | 0, 100, 250 ms definierte Injektion |
| Devices | Maus, Keyboard, mehrere Gamepads, Focus/Disconnect |
| World | Legacy, Greybox, authored, gekochte Collision |
| Surface | Flat, Ramp, Low Traction, Moving Support |
| Network | Local, loss/jitter/latency (NET-Gates) |
| Build | MSVC, Clang, GCC soweit unterstützt; headless/native |
| Presentation | Full / Reduced / Disabled FX |

Movement Lab: Acceleration Track, Direction Change Course, Jump Lab, Slide/Ramp, Wallrun, Traversal Course und Input Laboratory. Dieselben Fixtures in Headless und Studio, realer Dev Range/Facility/Nysa/Helion-Consumer zusätzlich. Keine zweite Test-World ohne gemeinsamen Collision/Profile Hash.

- **Input Processing** · ≤0,10 ms | P99/pump, Ziel
- **Local Motor Policy** · ≤0,10 ms | P99/tick, ohne collision
- **PHY Local Character** · ≤0,20 ms | vorhandenes PHY-Ziel
- **Camera Update** · ≤0,10 ms | P99, Ziel
- **Lost valid Input Edges / duplicate counts** · 0 | definierte Trace-Fälle
- **Duplicate Ability Events** · 0 | definierte Replay-Fälle

Budgets sind Vorschläge; referenzhardware und Workload festlegen, Median/P95/P99/max und CPU/GPU getrennt messen. 165 FPS ≈6,06 ms pro dargestelltem Frame, 60 Hz≈16,67 ms pro Tick. 120/128 Hz separat messen, nicht aus FPS ableiten. Software Trace: SDL timestamp → pump → consume → Movement/Physics → Camera → submit/present. Physisches Input-to-Photon mit Hochgeschwindigkeitskamera oder Messhardware, kein Ersatz durch GPU-Timestamp.

- [ ] Exakte Revision, Compiler, Profile, Map, Hardware, Render-/Tickrate sichern
- [ ] Synthetische und echte Input-Ereignisse getrennt prüfen
- [ ] 6v6 / Netzfehler / Snapshot- und Queue-Gates mit NET abstimmen
- [ ] Native Studio/SDK/Headless und Hardware getrennt belegen
- [ ] Owner-Spielgefühl und visuelle FP-Akzeptanz

↳ [NEM · P0 · MOV-11 · Movement Production Acceptance mit Input-, Camera-, Match- und Owner-Gates abnehmen](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/MOV.md#nem-9c8f3d71)
Vollständige Regression, Software Input Latency und physische Input-to-Photon-Messung, echte Keyboard/Maus/Gamepad, 30/60/144/165/240 render, 60 baseline und 120/128 candidates; 12-player Match mit PHY/NET Gates. Hardware/Build/Map/Profile exact, P50/P95/P99 und first divergence. Owner-Spielgefühl separat.

↳ [ENG · P0 · PHY-11 · Physics Production Acceptance und Server-/Movement-/SDK-Gates abnehmen](../../engine/tasks/PHY.md#eng-4082939a)
Bestehende native Aufgabe bleibt kanonisch; siehe ergänzten MOV-Integrationsvertrag im Task.

↳ [NEM · P0 · Reproduzierbaren vollständigen Match-Test erstellen/prüfen](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/BASE.md#nem-7893fa02)
Bestehende native Aufgabe bleibt kanonisch; siehe ergänzten MOV-Integrationsvertrag im Task.

### 🧰 Studio-spezifische Acceptance

- [ ] Native Character/Content/Diagnostics Views und HiDPI prüfen
- [ ] Controller Profile und Binding Asset Save/Open Undo/Redo
- [ ] Echte Device/Focus-Recovery, Deadzone/Response Curve
- [ ] Engine-/Game-Preview-Parität, gleiche Collision Revision
- [ ] Replay A/B, Trace-Export, keine Mockdaten

↳ [STU · P1 · MOV-10 · MOV-P10a · Movement Inspector und Character Controller Profile Designer integrieren](../tasks/MOV.md#stu-8dd68d5a)
In bestehendem Character Workspace Profile auswählen/editieren: Ground/Air/Jump/Stance/Slide/Dash/Wallrun/Mantle, Surface/Physics-Links; typed Komponenten statt sofort universal graph. Live validation, atomic commit/undo/reload, read-only match profiles. Capsule und preview nutzen Engine Motor; keine eigene Studio-Simulation.

↳ [STU · P1 · MOV-10 · Input Mapping Editor, Deadzone-/Sensitivity-Preview und Context Diagnostics ergänzen](../tasks/MOV.md#stu-9d15007f)
Typisierte Action Assets bearbeiten (bindings, contexts, conflict detection, triggers, curves); live device preview und cm/360 unter definierten assumptions, raw/processed stick graph, profile validation. Bindings exportieren/importieren; keine Hardwaredaten erfinden. Preview nutzt gleiche runtime modifiers.

↳ [STU · P1 · MOV-10 · MOV-P10b · Movement Laboratory, Replay Timeline und Profile A/B in Diagnostics](../tasks/MOV.md#stu-cbbad4f3)
Gemeinsame headless fixtures und Dev Range routes konsumieren: trajectory/capsule/contact overlay, speed graph, input age, requested/pre/post velocity, support/ability reason, tick-step/pause/replay, profile A/B. Graph-Compiler nur Research nach typisierten Operationen. Keine Mockmetriken im Live Inspector.

↳ [STU · P0 · Native Owner-/HiDPI-Abnahme durchführen](../tasks/BASE.md#stu-01348655)
Bestehende native Aufgabe bleibt kanonisch; siehe ergänzten MOV-Integrationsvertrag im Task.

---

<a name="kapitel-10"></a>

## 📚 Quellen & Belege

- [tools/world_editor/README.md](https://github.com/YoungJibbit95/Novacore-Engine/blob/main/tools/world_editor/README.md)
- [docs/recovery/PROGRESS.md](https://github.com/YoungJibbit95/Novacore-Engine/blob/main/docs/recovery/PROGRESS.md)
- [docs/recovery/PROGRESS.md](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/recovery/PROGRESS.md)
- [#117](https://github.com/YoungJibbit95/Novacore-Engine/pull/117)
- [#128](https://github.com/YoungJibbit95/Novacore-Engine/pull/128)
- [#136](https://github.com/YoungJibbit95/Nemisis/pull/136)

- [Asset Browser](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/assets/AssetBrowser.cpp)
- [Catalog Thumbnails](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/assets/CatalogThumbnails.cpp)
- [Asset Preview](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/assets/AssetPreview.cpp)
- [World Mesh Resources](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/assets/WorldMeshResources.cpp)
- [Studio Editor Sources/Tests](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/CMakeLists.txt)
- [World editor build/contract paths](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/CMakeLists.txt)
- [Authored Collision](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/physics/authoring/AuthoredCollision.cpp)

**MOV · Quellcode-Audit (05.12.2026, feste Revisionen)**

- [movement_replay_tests.cpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/tests/movement_replay_tests.cpp)
- [input_command_tests.cpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/tests/input_command_tests.cpp)
- [player_camera_rig_tests.cpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/tests/player_camera_rig_tests.cpp)
- [greybox_collision_tests.cpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/tests/greybox_collision_tests.cpp)
- [prediction_history_tests.cpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/tests/prediction_history_tests.cpp)
- [CharacterMotorReplay.cpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/physics/replay/CharacterMotorReplay.cpp)
- [physics_kcc_tests.cpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tests/physics_kcc_tests.cpp)
- [CharacterWorkspace.cpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/workspaces/character/CharacterWorkspace.cpp)
- [WorkspaceTabs.cpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/workspaces/WorkspaceTabs.cpp)
- [DiagnosticsWorkspace.cpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/workspaces/diagnostics/DiagnosticsWorkspace.cpp)
- [MovementTuning.hpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/include/nemisis/movement/MovementTuning.hpp)
- [FacilityMotor.cpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/movement/FacilityMotor.cpp)

---

<a name="kapitel-11"></a>

## 🧪 NET · QA, Network Laboratory und Regression Gates

**Testplan · kein neuer ausgeführter Lauf.** Alle nachfolgenden Checkboxen sind neue offene Prüfschritte, nicht bestehender GitHub-Status.

- **Neue NET-Regressionen gesamt** · 24
- **Neue Testausführungen** · 0
- **Historische Match-Baseline** · 22.11.2026

### 🧪 Native Diagnostics & History View

- [ ] Echte Live-/Recorded-Trace-Quelle, keine Demo-Werte
- [ ] RTT, Loss, Queue Age, Baseline und ACK unterscheiden
- [ ] Fractional Timeline und Life-/Epoch-Reset
- [ ] History unavailable vs. Miss / invalid context sichtbar
- [ ] Root und Gameplay-/Presentation Pose bei Traversal prüfen
- [ ] CSV/JSON ohne Session-Token und native HiDPI-Abnahme

↳ [STU · P1 · NET-11 · NET-P10b · Network Diagnostics und Command-/Baseline-Timeline in Studio](../tasks/NET.md#stu-7a762ebb)
NET-P10b · Network Diagnostics und Command-/Baseline-Timeline in Studio

↳ [STU · P1 · NET-11 · Historical Gameplay-Pose-/Collision-Overlay im Character/Diagnostics Workspace](../tasks/NET.md#stu-ffeb98e5)
Historical Gameplay-Pose-/Collision-Overlay im Character/Diagnostics Workspace

↳ [STU · P1 · MOV-10 · MOV-P10b · Movement Laboratory, Replay Timeline und Profile A/B in Diagnostics](../tasks/MOV.md#stu-cbbad4f3)
Gemeinsamer kanonischer Task; NET nutzt dieselbe ID und ergänzt die Consumer-Abnahme.

↳ [STU · P1 · PHY-10 · PHY-P10b · Physics Inspector, Collision Authoring und Debug Draw in vorhandene Views integrieren](../tasks/PHY.md#stu-f1c84b48)
Gemeinsamer kanonischer Task; NET nutzt dieselbe ID und ergänzt die Consumer-Abnahme.

### 🌐 Network Condition Matrix · Vorschlag

| Profil | RTT | Jitter | Loss |
| --- | ---: | ---: | ---: |
| Local | lokal | minimal | 0 % |
| LAN | 5 ms | 1 ms | 0 % |
| Good | 30 ms | 5 ms | 0,1 % |
| Typical candidate | 60 ms | 10 ms | 1 % |
| High | 120 ms | 20 ms | 2 % |
| Congested | 150 ms | 40 ms | 5 % |
| Burst / asymmetric / outage | variabel | variabel | kontrolliert |

Diese Werte sind synthetische Testprofile, keine Aussage über reale Nutzerverbindungen.

- [ ] Headless und lokale UDP-Tests getrennt von physischem LAN/WAN
- [ ] Exakte Engine/Game-/Consumer-Pin und Build-Konfiguration
- [ ] Mehrstündige Sessions, Memory Pressure, Cross-platform, Security Review
- [ ] Echte zwei Clients, Map/6v6-Scope und Owner-Fairness separat

**🔗 NET-Quellen · feste Audit-Revisionen**

- [tools/world_editor/workspaces/diagnostics/DiagnosticsWorkspace.cpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/workspaces/diagnostics/DiagnosticsWorkspace.cpp)
- [tools/world_editor/workspaces/character/CharacterWorkspace.cpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/workspaces/character/CharacterWorkspace.cpp)
- [tools/world_editor/workspaces/WorkspaceTabs.cpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/workspaces/WorkspaceTabs.cpp)
- [game/src/net/GameAppMatch.cpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/net/GameAppMatch.cpp)
- [game/include/nemisis/dev/DebugTarget.hpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/include/nemisis/dev/DebugTarget.hpp)

---

<a name="kapitel-12"></a>

## 🧪 SRV · Dedicated Server QA & Acceptance · 06.12.2026

**Vorhandene Nachweise und geplante Tests strikt trennen.**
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

### 📋 SRV-T01–28 · Reproduktionsmatrix (neue Tests offen)

---

### SRV-T01 · Engine Headless Runtime

**Fixture:** Scaffold N Ticks, Fake Clock und echter Consumer ohne Renderframe; prüfen onStartup/onShutdown exakt einmal.

**Oracle / Soll:** Exakte Tickzahl, kontrollierter Exit, kein Window/GPU; Legacy-Consumer weiterhin gültig.

- [ ] Fixture und exakte Revision/Hardware/Seed festhalten
- [ ] Positiv- und Negativkontrolle ausführen
- [ ] Log/State/Deadline/Resource Evidence speichern und reviewen

↳ [ENG · P0 · SRV-01 · SRV-P02a · Novacore Server-Scaffold als tickbasierten Headless Smoke korrigieren](../../engine/tasks/SRV.md#eng-a91d1c42)
SRV-T01 · Exakte Tickzahl, kontrollierter Exit, kein Window/GPU; Legacy-Consumer weiterhin gültig.

↳ [ENG · P0 · SRV-01 · SRV-P02b · Generische Dedicated Runtime mit Simulation Delegate entwickeln](../../engine/tasks/SRV.md#eng-ecf5761f)
SRV-T01 · Exakte Tickzahl, kontrollierter Exit, kein Window/GPU; Legacy-Consumer weiterhin gültig.

↳ [NEM · P0 · SRV-01 · SRV-P03a · HostedRound mechanisch in Runtime-, Match- und Transport-Verantwortungen schneiden](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/SRV.md#nem-d028d569)
SRV-T01 · Exakte Tickzahl, kontrollierter Exit, kein Window/GPU; Legacy-Consumer weiterhin gültig.

---

### SRV-T03 · Scheduler Wake-up Delay

**Fixture:** Fake Clock verschiebt Wake-up bei unveränderter Work Duration.

**Oracle / Soll:** Start Lateness separat von Work gemessen; tatsächlicher Deadline Miss korrekt.

- [ ] Fixture und exakte Revision/Hardware/Seed festhalten
- [ ] Positiv- und Negativkontrolle ausführen
- [ ] Log/State/Deadline/Resource Evidence speichern und reviewen

↳ [ENG · P0 · SRV-00 · SRV-P01a · Deadline-, Tick- und Clock-Telemetrie definieren](../../engine/tasks/SRV.md#eng-5bb76e9b)
SRV-T03 · Start Lateness separat von Work gemessen; tatsächlicher Deadline Miss korrekt.

↳ [ENG · P0 · SRV-02 · SRV-P02c · Absoluten Fixed-Tick Scheduler mit bounded Catch-up entwickeln](../../engine/tasks/SRV.md#eng-8755321e)
SRV-T03 · Start Lateness separat von Work gemessen; tatsächlicher Deadline Miss korrekt.

---

### SRV-T05 · Persistent Overload

**Fixture:** Wiederholte Work/Deadline-Überschreitung mit gültigen Clients.

**Oracle / Soll:** Degraded/Drain oder kontrollierter Abort gemäß Policy; kritische Simulation nicht still ausgelassen.

- [ ] Fixture und exakte Revision/Hardware/Seed festhalten
- [ ] Positiv- und Negativkontrolle ausführen
- [ ] Log/State/Deadline/Resource Evidence speichern und reviewen

↳ [NEM · P0 · SRV-02 · SRV-P02d · Host-Überlastungs- und Deadline-Recovery-Policy anbinden](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/SRV.md#nem-7ac8578b)
SRV-T05 · Degraded/Drain oder kontrollierter Abort gemäß Policy; kritische Simulation nicht still ausgelassen.

↳ [ENG · P0 · SRV-08 · SRV-P03d · Server Health, Readiness und Simulation Liveness definieren](../../engine/tasks/SRV.md#eng-a324c1a7)
SRV-T05 · Degraded/Drain oder kontrollierter Abort gemäß Policy; kritische Simulation nicht still ausgelassen.

---

### SRV-T06 · Ungültiges Server Profile

**Fixture:** Ungültige Tick-/Snapshotrate, Duration, Maps, Revision oder widersprüchliche CLI/Config.

**Oracle / Soll:** Validierung vor Publish/Ready; alte gültige Profile erhalten.

- [ ] Fixture und exakte Revision/Hardware/Seed festhalten
- [ ] Positiv- und Negativkontrolle ausführen
- [ ] Log/State/Deadline/Resource Evidence speichern und reviewen

↳ [ENG · P0 · SRV-01 · SRV-P02b · Generische Dedicated Runtime mit Simulation Delegate entwickeln](../../engine/tasks/SRV.md#eng-ecf5761f)
SRV-T06 · Validierung vor Publish/Ready; alte gültige Profile erhalten.

↳ [ENG · P0 · SRV-02 · SRV-P07a · Gemeinsames Simulation Timing Profile mit Sekunden-zu-Ticks-Vertrag](../../engine/tasks/SRV.md#eng-6579f5ae)
SRV-T06 · Validierung vor Publish/Ready; alte gültige Profile erhalten.

↳ [NEM · P0 · SRV-06 · SRV-P05c · Expliziten Server Package Root und Gameplay-Manifest-Consumer anbinden](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/SRV.md#nem-1efc27fe)
SRV-T06 · Validierung vor Publish/Ready; alte gültige Profile erhalten.

---

### SRV-T07 · Fehlendes Gameplay Package

**Fixture:** Fehlende oder beschädigte Helion/Nysa .map/.match, Cooked Collision/Hash/Manifest in clean CWD.

**Oracle / Soll:** Kein MATCH_LISTEN/Ready für ungültige Daten; klare Diagnose; alte Lease gültig.

- [ ] Fixture und exakte Revision/Hardware/Seed festhalten
- [ ] Positiv- und Negativkontrolle ausführen
- [ ] Log/State/Deadline/Resource Evidence speichern und reviewen

↳ [NEM · P0 · SRV-06 · SRV-P05c · Expliziten Server Package Root und Gameplay-Manifest-Consumer anbinden](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/SRV.md#nem-1efc27fe)
SRV-T07 · Kein MATCH_LISTEN/Ready für ungültige Daten; klare Diagnose; alte Lease gültig.

↳ [ENG · P1 · SRV-06 · SRV-P06d · Immutable Map Resource Cache und Warm-Load-Lifetime integrieren](../../engine/tasks/SRV.md#eng-1a12182e)
SRV-T07 · Kein MATCH_LISTEN/Ready für ungültige Daten; klare Diagnose; alte Lease gültig.

↳ [ENG · P0 · SRV-08 · SRV-P03d · Server Health, Readiness und Simulation Liveness definieren](../../engine/tasks/SRV.md#eng-a324c1a7)
SRV-T07 · Kein MATCH_LISTEN/Ready für ungültige Daten; klare Diagnose; alte Lease gültig.

---

### SRV-T09 · Verspätetes Ready

**Fixture:** Vorhandenes hosted_match Ready withholding und langsamer graphical roster prep.

**Oracle / Soll:** Keine frühe Simulation; vollständiger kompatibler Roster und Ready vor Countdown/Playing.

- [ ] Fixture und exakte Revision/Hardware/Seed festhalten
- [ ] Positiv- und Negativkontrolle ausführen
- [ ] Log/State/Deadline/Resource Evidence speichern und reviewen

↳ [NEM · P0 · SRV-04 · SRV-P04a · Allocation-, Lobby- und Ready-Deadlines ergänzen](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/SRV.md#nem-a6cd608d)
SRV-T09 · Keine frühe Simulation; vollständiger kompatibler Roster und Ready vor Countdown/Playing.

↳ [ENG · P0 · SRV-04 · SRV-P03b · Process-, Match- und Session-Lifecycle mit validierten Transitionen trennen](../../engine/tasks/SRV.md#eng-446cbe16)
SRV-T09 · Keine frühe Simulation; vollständiger kompatibler Roster und Ready vor Countdown/Playing.

↳ [NEM · P0 · NET-03 · Match Compatibility Manifest und Ready-/Lifecycle-Integration](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/NET.md#nem-5f802b07)
SRV-T09 · Keine frühe Simulation; vollständiger kompatibler Roster und Ready vor Countdown/Playing.

---

### SRV-T12 · Alte Match Session

**Fixture:** Verzögerte Nachrichten/History über Runde, Respawn und neue Match Instance.

**Oracle / Soll:** Keine alte Epoch/Life oder Result auf neue Runde anwenden; alte Leases korrekt freigeben.

- [ ] Fixture und exakte Revision/Hardware/Seed festhalten
- [ ] Positiv- und Negativkontrolle ausführen
- [ ] Log/State/Deadline/Resource Evidence speichern und reviewen

↳ [ENG · P0 · SRV-03 · SRV-P06a · Isolierte MatchInstance und immutable Simulation Snapshots definieren](../../engine/tasks/SRV.md#eng-eaff4db6)
SRV-T12 · Keine alte Epoch/Life oder Result auf neue Runde anwenden; alte Leases korrekt freigeben.

↳ [ENG · P0 · SRV-04 · SRV-P03b · Process-, Match- und Session-Lifecycle mit validierten Transitionen trennen](../../engine/tasks/SRV.md#eng-446cbe16)
SRV-T12 · Keine alte Epoch/Life oder Result auf neue Runde anwenden; alte Leases korrekt freigeben.

↳ [NEM · P0 · SRV-04 · SRV-P04c · Playing Disconnect und Reconnect als Match-Policy integrieren](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/SRV.md#nem-8c137f18)
SRV-T12 · Keine alte Epoch/Life oder Result auf neue Runde anwenden; alte Leases korrekt freigeben.

---

### SRV-T15 · Graceful Shutdown

**Fixture:** Stop in Boot/Loading/Waiting/Playing/Finished, mehrfacher Stop und Ablauf Stop Deadline.

**Oracle / Soll:** Keine neue Allocation; definierte Result/Worker/Sockets/Leases-Cleanup-Reihenfolge; Exit-Grund.

- [ ] Fixture und exakte Revision/Hardware/Seed festhalten
- [ ] Positiv- und Negativkontrolle ausführen
- [ ] Log/State/Deadline/Resource Evidence speichern und reviewen

↳ [ENG · P0 · SRV-08 · SRV-P03e · Stop-Token, Drain und RAII-Shutdown-Vertrag implementieren](../../engine/tasks/SRV.md#eng-cbdaae7b)
SRV-T15 · Keine neue Allocation; definierte Result/Worker/Sockets/Leases-Cleanup-Reihenfolge; Exit-Grund.

↳ [NEM · P1 · SRV-09 · SRV-P05e · systemd Host Supervisor, Berechtigungs- und Shutdown-Profil pilotieren](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/SRV.md#nem-1ee53831)
SRV-T15 · Keine neue Allocation; definierte Result/Worker/Sockets/Leases-Cleanup-Reihenfolge; Exit-Grund.

↳ [STU · P1 · SRV-11 · SRV-P09c · Server Inspector und Local Host Launcher in Diagnostics integrieren](../tasks/SRV.md#stu-56530bf8)
SRV-T15 · Keine neue Allocation; definierte Result/Worker/Sockets/Leases-Cleanup-Reihenfolge; Exit-Grund.

---

### SRV-T16 · Server Crash

**Fixture:** Unerwarteter Exit oder blockierter Simulationsfortschritt; kontrollierter Supervisor-Test.

**Oracle / Soll:** Health/Watchdog erkennen Fehler; neue Instanz, infrastruktureller Abbruch und erhaltene finalisierte Results.

- [ ] Fixture und exakte Revision/Hardware/Seed festhalten
- [ ] Positiv- und Negativkontrolle ausführen
- [ ] Log/State/Deadline/Resource Evidence speichern und reviewen

↳ [ENG · P0 · SRV-08 · SRV-P03d · Server Health, Readiness und Simulation Liveness definieren](../../engine/tasks/SRV.md#eng-a324c1a7)
SRV-T16 · Health/Watchdog erkennen Fehler; neue Instanz, infrastruktureller Abbruch und erhaltene finalisierte Results.

↳ [NEM · P1 · SRV-08 · SRV-P04e · Runtime-Failure-Klassifikation und begrenzte Management-Hooks integrieren](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/SRV.md#nem-9edfc2fb)
SRV-T16 · Health/Watchdog erkennen Fehler; neue Instanz, infrastruktureller Abbruch und erhaltene finalisierte Results.

↳ [NEM · P1 · SRV-09 · SRV-P05e · systemd Host Supervisor, Berechtigungs- und Shutdown-Profil pilotieren](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/SRV.md#nem-1ee53831)
SRV-T16 · Health/Watchdog erkennen Fehler; neue Instanz, infrastruktureller Abbruch und erhaltene finalisierte Results.

---

### SRV-T19 · Headless Package Installation

**Fixture:** Linux Release aus isoliertem Paket, ohne Checkout, SDL/Vulkan/IDE und grafische Assets; tatsächliche Dependencies prüfen.

**Oracle / Soll:** Start, validierte Gameplay Closure, complete Match; missing asset/schema als Negativkontrolle.

- [ ] Fixture und exakte Revision/Hardware/Seed festhalten
- [ ] Positiv- und Negativkontrolle ausführen
- [ ] Log/State/Deadline/Resource Evidence speichern und reviewen

↳ [ENG · P1 · SRV-05 · SRV-P05a · Engine Target-Abhängigkeiten und Server-only Build-Grenzen schneiden](../../engine/tasks/SRV.md#eng-3e317ec3)
SRV-T19 · Start, validierte Gameplay Closure, complete Match; missing asset/schema als Negativkontrolle.

↳ [NEM · P1 · SRV-05 · SRV-P05b · Gameplay Eye Geometry von Camera Presentation isolieren](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/SRV.md#nem-666daea3)
SRV-T19 · Start, validierte Gameplay Closure, complete Match; missing asset/schema als Negativkontrolle.

↳ [NEM · P0 · SRV-06 · SRV-P05c · Expliziten Server Package Root und Gameplay-Manifest-Consumer anbinden](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/SRV.md#nem-1efc27fe)
SRV-T19 · Start, validierte Gameplay Closure, complete Match; missing asset/schema als Negativkontrolle.

---

### SRV-T21 · Zwölf externe Clients

**Fixture:** Dev Range/Helion 6v6 (unterstützter Roster), separate Probeprozesse, identischer Seed/Map/Duration.

**Oracle / Soll:** Vollständiges Result Consensus, positive ACKs, Telemetry und konkrete P99/CPU/RSS/Bandwidth.

- [ ] Fixture und exakte Revision/Hardware/Seed festhalten
- [ ] Positiv- und Negativkontrolle ausführen
- [ ] Log/State/Deadline/Resource Evidence speichern und reviewen

↳ [NEM · P0 · SRV-00 · SRV-P01b · Server-Ressourcenbaseline und System-Slices erfassen](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/SRV.md#nem-9b86fe40)
SRV-T21 · Vollständiges Result Consensus, positive ACKs, Telemetry und konkrete P99/CPU/RSS/Bandwidth.

↳ [NEM · P1 · SRV-11 · SRV-P09a · Bestehende Headless Probes zu Server Load Harness erweitern](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/SRV.md#nem-8627b62d)
SRV-T21 · Vollständiges Result Consensus, positive ACKs, Telemetry und konkrete P99/CPU/RSS/Bandwidth.

↳ [NEM · P1 · SRV-07 · SRV-P08c · CPU Scheduling und Multi-Process Capacity Benchmark durchführen](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/SRV.md#nem-923f7317)
SRV-T21 · Vollständiges Result Consensus, positive ACKs, Telemetry und konkrete P99/CPU/RSS/Bandwidth.

---

### SRV-T24 · Mehrstündiger Soak

**Fixture:** 10 min, 1 h, 4 h, 24 h stufenweise; Rotation und Churn.

**Oracle / Soll:** Stabile RSS/PSS/Threads/Handles/History/Cache; Result Konsens und gemessene Abbruch-/Deadline-Rate.

- [ ] Fixture und exakte Revision/Hardware/Seed festhalten
- [ ] Positiv- und Negativkontrolle ausführen
- [ ] Log/State/Deadline/Resource Evidence speichern und reviewen

↳ [ENG · P1 · SRV-06 · SRV-P06d · Immutable Map Resource Cache und Warm-Load-Lifetime integrieren](../../engine/tasks/SRV.md#eng-1a12182e)
SRV-T24 · Stabile RSS/PSS/Threads/Handles/History/Cache; Result Konsens und gemessene Abbruch-/Deadline-Rate.

↳ [ENG · P1 · SRV-06 · SRV-P08a · Server Memory Scope, Allocator-Budgets und High-Water Telemetrie definieren](../../engine/tasks/SRV.md#eng-612691ea)
SRV-T24 · Stabile RSS/PSS/Threads/Handles/History/Cache; Result Konsens und gemessene Abbruch-/Deadline-Rate.

↳ [NEM · P1 · SRV-07 · SRV-P08c · CPU Scheduling und Multi-Process Capacity Benchmark durchführen](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/SRV.md#nem-923f7317)
SRV-T24 · Stabile RSS/PSS/Threads/Handles/History/Cache; Result Konsens und gemessene Abbruch-/Deadline-Rate.

---

### SRV-T25 · Versioned Rolling Update

**Fixture:** Alte laufende Runde, Canary der neuen validierten Version, Drain und Rollback.

**Oracle / Soll:** Aktive Matches nicht unnötig unterbrechen, neue Allocations nur zu kompatiblem Build.

- [ ] Fixture und exakte Revision/Hardware/Seed festhalten
- [ ] Positiv- und Negativkontrolle ausführen
- [ ] Log/State/Deadline/Resource Evidence speichern und reviewen

↳ [NEM · P1 · SRV-09 · SRV-P05e · systemd Host Supervisor, Berechtigungs- und Shutdown-Profil pilotieren](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/SRV.md#nem-1ee53831)
SRV-T25 · Aktive Matches nicht unnötig unterbrechen, neue Allocations nur zu kompatiblem Build.

↳ [NEM · P2 · SRV-09 · SRV-P05f · OCI Container und versionierte Release-/Rollback-Runbooks evaluieren](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/SRV.md#nem-ded0b173)
SRV-T25 · Aktive Matches nicht unnötig unterbrechen, neue Allocations nur zu kompatiblem Build.

↳ [NEM · P2 · SRV-10 · SRV-P10b · Fleet Controller, Ready Reserve und Rolling Update als Pilot evaluieren](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/SRV.md#nem-adf68b53)
SRV-T25 · Aktive Matches nicht unnötig unterbrechen, neue Allocations nur zu kompatiblem Build.

---

### SRV-T27 · Telemetry Failure

**Fixture:** Langsamer/ausgefallener Exporter, blockierter Simulation Thread und separate Health API.

**Oracle / Soll:** Keine falsche Readiness, kontrollierte Queue und Drop-Policy, Simulation nicht unbounded blockiert.

- [ ] Fixture und exakte Revision/Hardware/Seed festhalten
- [ ] Positiv- und Negativkontrolle ausführen
- [ ] Log/State/Deadline/Resource Evidence speichern und reviewen

↳ [ENG · P0 · SRV-08 · SRV-P03d · Server Health, Readiness und Simulation Liveness definieren](../../engine/tasks/SRV.md#eng-a324c1a7)
SRV-T27 · Keine falsche Readiness, kontrollierte Queue und Drop-Policy, Simulation nicht unbounded blockiert.

↳ [ENG · P1 · SRV-08 · SRV-P08d · Structured Server Logs, bounded Exporter und aggregierbare Metriken anbinden](../../engine/tasks/SRV.md#eng-41304189)
SRV-T27 · Keine falsche Readiness, kontrollierte Queue und Drop-Policy, Simulation nicht unbounded blockiert.

↳ [NEM · P1 · SRV-08 · SRV-P04e · Runtime-Failure-Klassifikation und begrenzte Management-Hooks integrieren](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/SRV.md#nem-9edfc2fb)
SRV-T27 · Keine falsche Readiness, kontrollierte Queue und Drop-Policy, Simulation nicht unbounded blockiert.

### 🧪 Vorhandene Tests weiterverwenden
- [tests/hosted_match.py](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/tests/hosted_match.py)
- [tests/local_facility_duel.py](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/tests/local_facility_duel.py)
- [tests/match_rules_tests.cpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/tests/match_rules_tests.cpp)
- [tests/match_codec_tests.cpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/tests/match_codec_tests.cpp)
- [tests/match_lobby_timeout_tests.cpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/tests/match_lobby_timeout_tests.cpp)
- [tools/match_test_network.py](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/tools/match_test_network.py)
- [game/src/net/PrivateMatch.cpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/net/PrivateMatch.cpp)
- [game/src/net/LoreProfile.cpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/net/LoreProfile.cpp)
- [.github/workflows/ci.yml](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/.github/workflows/ci.yml)
- [.github/workflows/ci.yml](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/.github/workflows/ci.yml)

**SRV Keywords:** `dedicated-server` · `SRV` · `fixed-tick` · `headless` · `match-lifecycle` · `deployment` · `QA`

---

<a name="kapitel-13"></a>

## 🧪 ANM · Animation QA, Benchmarks & Acceptance · 06.12.2026

### ✅ Vorhandene veröffentlichte CI-Nachweise (keine neuen Tests)

- **Novacore Optional Ozz Windows** · success · Run 47498348277, Job 145606474060
- **Novacore Optional Ozz Ubuntu** · success · Run 47498348277, Job 145606474432
- **Nemisis Ubuntu / Windows Headless** · 59/59 je Plattform · Run 47352905805 (04.12.2026)
- **Novacore Ubuntu Headless** · 22/22 + installed SDK 1/1 · Run 47498348281 (05.12.2026)
- **Native Studio / software Vulkan Roundtrip** · separater fehlgeschlagener Run 47352905858; keine bewiesene ANM-Ursache

- [Optional Ozz CI](https://github.com/YoungJibbit95/Novacore-Engine/actions/runs/47498348277) · [Engine headless](https://github.com/YoungJibbit95/Novacore-Engine/actions/runs/47498348281)
- [Nemisis headless](https://github.com/YoungJibbit95/Nemisis/actions/runs/47352905805) · [Separater Studio-Roundtrip](https://github.com/YoungJibbit95/Nemisis/actions/runs/47352905858)

Engine main `b1d639714f68d0d472e1cf8e9c56786522a390ef`, Nemisis `2abcee7e51987c221c7bb60c9b6f2874d54ce116`; tatsächlicher Game-Pin `4957f2de14a10a8a49c74bc18d77e3904e5375bf`. Nicht automatisch auf Main repinnen. Ozz optional CI testet Contracts, nicht sämtliche reale Rigs/visual/GPU/Studio. Keine neuen Build-/Hardware-/Owner-Nachweise.

Historische CPU-Skinning- und Catch-up-Messungen stehen in Novacore/Nemisis QA; Studio benötigt separate Preview-/Native-Tests.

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

### 📋 ANM-T01–28 · Reproduktionsmatrix (neue Tests offen)

---

### ANM-T01 · glTF Joint Hierarchy

**Fixture:** Nicht-parent-ordered Skin, gewichtete .001 helper, animierte nicht-deformierende Ancestors, Socket Node, Companion-Split.

**Oracle / Soll:** Analytische globals und original Source Node IDs/Palette closure; keine verlorenen weighted helper.

- [ ] Exakte Revision, Asset-Hash, Seed und Backend erfassen
- [ ] Positiv-/Negativkontrolle ausführen
- [ ] Trace/Contact/Geometry/Performance-Nachweis speichern; visuelle Abnahme getrennt

↳ [ENG · P0 · ANM-02 · ANM-P03a · Versioniertes Skeleton-/RigDefinition-Schema und semantische IDs definieren](../../engine/tasks/ANM.md#eng-baeefb6c)
ANM-T01 · Analytische globals und original Source Node IDs/Palette closure; keine verlorenen weighted helper.

↳ [ENG · P1 · ANM-02 · ANM-P03b · Pose Hierarchy von Deformation Palette und Skin Mapping trennen](../../engine/tasks/ANM.md#eng-80253252)
ANM-T01 · Analytische globals und original Source Node IDs/Palette closure; keine verlorenen weighted helper.

---

### ANM-T03 · Nonuniform Scale

**Fixture:** Schräge Oberfläche, rotation/scale/shear, mehrere gewichtete joints; CPU und GPU.

**Oracle / Soll:** Geometrisch korrekte Normalen und Tangents im unterstützten affine-Vertrag; finite und normalisiert.

- [ ] Exakte Revision, Asset-Hash, Seed und Backend erfassen
- [ ] Positiv-/Negativkontrolle ausführen
- [ ] Trace/Contact/Geometry/Performance-Nachweis speichern; visuelle Abnahme getrennt

↳ [ENG · P0 · ANM-01 · ANM-P01b · Skinning Transformräume und Normal-/Tangent-Vertrag absichern](../../engine/tasks/ANM.md#eng-6e9c8ae3)
ANM-T03 · Geometrisch korrekte Normalen und Tangents im unterstützten affine-Vertrag; finite und normalisiert.

↳ [ENG · P1 · ANM-08 · ANM-P08a · Skinned PoseRevision, Palette Mapping und GPU-Fallback-Consumer härten](../../engine/tasks/ANM.md#eng-40870f5e)
ANM-T03 · Geometrisch korrekte Normalen und Tangents im unterstützten affine-Vertrag; finite und normalisiert.

---

### ANM-T04 · Invalid Scale Segment

**Fixture:** NaN/Inf, zero key, +1→−1 über lineares Segment, near singular parent.

**Oracle / Soll:** Abgelehnt oder ausdrücklich definierter gültiger Fallback; keine teilweise neue Publication.

- [ ] Exakte Revision, Asset-Hash, Seed und Backend erfassen
- [ ] Positiv-/Negativkontrolle ausführen
- [ ] Trace/Contact/Geometry/Performance-Nachweis speichern; visuelle Abnahme getrennt

↳ [ENG · P0 · ANM-01 · ANM-P01c · Cubic-Spline-Treue und segmentbezogene Clip Validation herstellen](../../engine/tasks/ANM.md#eng-34915099)
ANM-T04 · Abgelehnt oder ausdrücklich definierter gültiger Fallback; keine teilweise neue Publication.

↳ [ENG · P0 · ANM-01 · ANM-P01d · Native Pose-Auswertung transaktional und revisionssicher machen](../../engine/tasks/ANM.md#eng-dcb03efd)
ANM-T04 · Abgelehnt oder ausdrücklich definierter gültiger Fallback; keine teilweise neue Publication.

---

### ANM-T05 · Cubic Spline

**Fixture:** Synthetische Hermite Curves und Quaternion-Cubic mit unterschiedlichen Segmentdauern, reale glTF clips.

**Oracle / Soll:** Native reference vs adaptive resample innerhalb vereinbarter global/socket/vertex Fehlergrenzen; step exact.

- [ ] Exakte Revision, Asset-Hash, Seed und Backend erfassen
- [ ] Positiv-/Negativkontrolle ausführen
- [ ] Trace/Contact/Geometry/Performance-Nachweis speichern; visuelle Abnahme getrennt

↳ [ENG · P0 · ANM-01 · ANM-P01c · Cubic-Spline-Treue und segmentbezogene Clip Validation herstellen](../../engine/tasks/ANM.md#eng-34915099)
ANM-T05 · Native reference vs adaptive resample innerhalb vereinbarter global/socket/vertex Fehlergrenzen; step exact.

↳ [NEM · P1 · ANM-03 · ANM-P04d · Bestehende Character-Cooker an AST Animation-Cook-Vertrag anbinden](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/ANM.md#nem-2a4882e0)
ANM-T05 · Native reference vs adaptive resample innerhalb vereinbarter global/socket/vertex Fehlergrenzen; step exact.

---

### ANM-T07 · Asset Reimport

**Fixture:** Aktive Clips/constraints mit altem Lease, kompatibler und inkompatibler reimport.

**Oracle / Soll:** Kein stale pointer; alte Revision bleibt gültig bis atomic commit, mapping revalidation und rollback.

- [ ] Exakte Revision, Asset-Hash, Seed und Backend erfassen
- [ ] Positiv-/Negativkontrolle ausführen
- [ ] Trace/Contact/Geometry/Performance-Nachweis speichern; visuelle Abnahme getrennt

↳ [ENG · P1 · ANM-03 · ANM-P04b · Immutable AnimationAsset und per-Actor Sampling/Pose State implementieren](../../engine/tasks/ANM.md#eng-298a29e9)
ANM-T07 · Kein stale pointer; alte Revision bleibt gültig bis atomic commit, mapping revalidation und rollback.

↳ [ENG · P0 · ANM-02 · ANM-P03a · Versioniertes Skeleton-/RigDefinition-Schema und semantische IDs definieren](../../engine/tasks/ANM.md#eng-baeefb6c)
ANM-T07 · Kein stale pointer; alte Revision bleibt gültig bis atomic commit, mapping revalidation und rollback.

---

### ANM-T09 · Additive Layer

**Fixture:** Analytische Quaternion/TRS relative reference; masks über control/deform branch; layers mit zero/full weight.

**Oracle / Soll:** Correct order, exact neutral delta, unmasked channels erhalten; ein committed evaluate.

- [ ] Exakte Revision, Asset-Hash, Seed und Backend erfassen
- [ ] Positiv-/Negativkontrolle ausführen
- [ ] Trace/Contact/Geometry/Performance-Nachweis speichern; visuelle Abnahme getrennt

↳ [ENG · P1 · ANM-04 · ANM-P05b · Override/Additive Layers, Sync Groups und Joint Masks kompilieren](../../engine/tasks/ANM.md#eng-432dd483)
ANM-T09 · Correct order, exact neutral delta, unmasked channels erhalten; ein committed evaluate.

↳ [ENG · P1 · ANM-04 · ANM-P05a · Typisierten Animation Graph mit State Machine und Pose Cache entwickeln](../../engine/tasks/ANM.md#eng-7a8e7934)
ANM-T09 · Correct order, exact neutral delta, unmasked channels erhalten; ein committed evaluate.

---

### ANM-T10 · Directional Blend Space

**Fixture:** Idle→forward/back/strafe/diagonal, sample edges, degenerate points, start/stop und missing clip.

**Oracle / Soll:** Gewichte gültig, kontinuierliche Pose, semantisch korrektes sample, declared fallback.

- [ ] Exakte Revision, Asset-Hash, Seed und Backend erfassen
- [ ] Positiv-/Negativkontrolle ausführen
- [ ] Trace/Contact/Geometry/Performance-Nachweis speichern; visuelle Abnahme getrennt

↳ [ENG · P1 · ANM-05 · ANM-P05d · 1D/2D Locomotion Blend Spaces und Phase-Sync entwickeln](../../engine/tasks/ANM.md#eng-fc48d878)
ANM-T10 · Gewichte gültig, kontinuierliche Pose, semantisch korrektes sample, declared fallback.

↳ [NEM · P1 · ANM-05 · ANM-P05c · Explizite Animation Clip Semantics und fehlende Traversal Assets inventarisieren](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/ANM.md#nem-06fb8072)
ANM-T10 · Gewichte gültig, kontinuierliche Pose, semantisch korrektes sample, declared fallback.

---

### ANM-T11 · Foot Contact Sync

**Fixture:** Walk/run/strafe transitions, ramp/stairs, moving platform, hitch über mehrere markers.

**Oracle / Soll:** FootDown/Up und authored phase konsistent; drift/penetration und anchor revision messen.

- [ ] Exakte Revision, Asset-Hash, Seed und Backend erfassen
- [ ] Positiv-/Negativkontrolle ausführen
- [ ] Trace/Contact/Geometry/Performance-Nachweis speichern; visuelle Abnahme getrennt

↳ [NEM · P0 · ANM-04 · ANM-P02b · Logische Character Animation und tatsächliche Clip-Zeit zusammenführen](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/ANM.md#nem-df47d112)
ANM-T11 · FootDown/Up und authored phase konsistent; drift/penetration und anchor revision messen.

↳ [ENG · P1 · ANM-06 · ANM-P06d · Foot Contact, Pelvis Compensation und Support-relative IK entwickeln](../../engine/tasks/ANM.md#eng-a76ecc1a)
ANM-T11 · FootDown/Up und authored phase konsistent; drift/penetration und anchor revision messen.

---

### ANM-T13 · Retargeting

**Fixture:** Source/target rest axes, andere Limb-Längen, helper chains und fehlendes mapping.

**Oracle / Soll:** Gültige relative motion, joint ranges, foot/hand/vertex error gegen vereinbarte tolerances.

- [ ] Exakte Revision, Asset-Hash, Seed und Backend erfassen
- [ ] Positiv-/Negativkontrolle ausführen
- [ ] Trace/Contact/Geometry/Performance-Nachweis speichern; visuelle Abnahme getrennt

↳ [ENG · P1 · ANM-10 · ANM-P10c · Offline Retargeting Map und Reference-Pose-Transfer entwickeln](../../engine/tasks/ANM.md#eng-b52d4ecf)
ANM-T13 · Gültige relative motion, joint ranges, foot/hand/vertex error gegen vereinbarte tolerances.

↳ [STU · P1 · ANM-10 · ANM-P10d · Animation Graph, Blend Space und Retarget Preview in bestehenden Views integrieren](../tasks/ANM.md#stu-2dd18a4b)
ANM-T13 · Gültige relative motion, joint ranges, foot/hand/vertex error gegen vereinbarte tolerances.

---

### ANM-T14 · Two-Bone Reach

**Fixture:** Analytische direct chain, min/max reach, degenerate pole, soft limit und invalid transforms.

**Oracle / Soll:** Finite bounded pose, correct reachable/unreachable/invalid und original state bei invalid.

- [ ] Exakte Revision, Asset-Hash, Seed und Backend erfassen
- [ ] Positiv-/Negativkontrolle ausführen
- [ ] Trace/Contact/Geometry/Performance-Nachweis speichern; visuelle Abnahme getrennt

↳ [ENG · P0 · ANM-06 · ANM-P06a · Generischen Limb-/Aim-Constraint-Vertrag auf bestehender IK aufbauen](../../engine/tasks/ANM.md#eng-78637942)
ANM-T14 · Finite bounded pose, correct reachable/unreachable/invalid und original state bei invalid.

↳ [NEM · P0 · ANM-06 · ANM-P06b · Project-/A1-Hand-Constraints auf gemeinsamen Rig-Vertrag migrieren](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/ANM.md#nem-749096b0)
ANM-T14 · Finite bounded pose, correct reachable/unreachable/invalid und original state bei invalid.

---

### ANM-T15 · Rigify Multi-segment Chain

**Fixture:** Project fünf deform segments + nonuniform scales; A1 direct chain; Source oracle.

**Oracle / Soll:** Original TRS/weights/IBM erhalten, no bone stretch/axis swap; same actual weighted geometry.

- [ ] Exakte Revision, Asset-Hash, Seed und Backend erfassen
- [ ] Positiv-/Negativkontrolle ausführen
- [ ] Trace/Contact/Geometry/Performance-Nachweis speichern; visuelle Abnahme getrennt

↳ [ENG · P0 · ANM-02 · ANM-P03a · Versioniertes Skeleton-/RigDefinition-Schema und semantische IDs definieren](../../engine/tasks/ANM.md#eng-baeefb6c)
ANM-T15 · Original TRS/weights/IBM erhalten, no bone stretch/axis swap; same actual weighted geometry.

↳ [NEM · P0 · ANM-02 · ANM-P03c · A1- und Project-Rig-spezifische Daten in Rig Profiles migrieren](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/ANM.md#nem-d7abcfcd)
ANM-T15 · Original TRS/weights/IBM erhalten, no bone stretch/axis swap; same actual weighted geometry.

---

### ANM-T16 · Hand Target Error

**Fixture:** Tatsächliche authored R/L palm frames, mixed movement, stance/ADS, near reach boundary.

**Oracle / Soll:** Residual m/deg und iterations; bestehendes Project-Profil 1 mm/0,5° (nur erreichbare fixtures), Artist review getrennt.

- [ ] Exakte Revision, Asset-Hash, Seed und Backend erfassen
- [ ] Positiv-/Negativkontrolle ausführen
- [ ] Trace/Contact/Geometry/Performance-Nachweis speichern; visuelle Abnahme getrennt

↳ [NEM · P0 · ANM-06 · ANM-P06b · Project-/A1-Hand-Constraints auf gemeinsamen Rig-Vertrag migrieren](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/ANM.md#nem-749096b0)
ANM-T16 · Residual m/deg und iterations; bestehendes Project-Profil 1 mm/0,5° (nur erreichbare fixtures), Artist review getrennt.

↳ [NEM · P0 · ANM-00 · ANM-P01a · First-/Third-Person Asset- und Contact-Baseline sichern](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/ANM.md#nem-3facc224)
ANM-T16 · Residual m/deg und iterations; bestehendes Project-Profil 1 mm/0,5° (nur erreichbare fixtures), Artist review getrennt.

---

### ANM-T17 · Grip Profile Roundtrip

**Fixture:** Engine v1 JSON, neues Rig/Attachment Profile, Studio save/reopen, Game load.

**Oracle / Soll:** Identische Asset-/Socket-ID/Revision und final contact frames; invalid mapping rollback.

- [ ] Exakte Revision, Asset-Hash, Seed und Backend erfassen
- [ ] Positiv-/Negativkontrolle ausführen
- [ ] Trace/Contact/Geometry/Performance-Nachweis speichern; visuelle Abnahme getrennt

↳ [ENG · P1 · ANM-07 · ANM-P07a · GripProfile zu versioniertem Attachment-/Constraint-Asset erweitern](../../engine/tasks/ANM.md#eng-7f64a097)
ANM-T17 · Identische Asset-/Socket-ID/Revision und final contact frames; invalid mapping rollback.

↳ [NEM · P1 · ANM-07 · ANM-P07b · Nemisis Equipment-Presentation auf gemeinsame Grip-/Socket-Verträge umstellen](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/ANM.md#nem-001124b9)
ANM-T17 · Identische Asset-/Socket-ID/Revision und final contact frames; invalid mapping rollback.

---

### ANM-T18 · Equipment Attachment

**Fixture:** Body+arms+eye+item, two-hand targets, switch, multiple mesh subsets, previous/current pose.

**Oracle / Soll:** Eine konsistente Revision für alle Outputs, no cyclic ownership oder stale mount.

- [ ] Exakte Revision, Asset-Hash, Seed und Backend erfassen
- [ ] Positiv-/Negativkontrolle ausführen
- [ ] Trace/Contact/Geometry/Performance-Nachweis speichern; visuelle Abnahme getrennt

↳ [NEM · P0 · ANM-06 · ANM-P06c · Gemeinsame Body-/Arms-/Eye-/Equipment Pose Publication konsolidieren](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/ANM.md#nem-99a2caad)
ANM-T18 · Eine konsistente Revision für alle Outputs, no cyclic ownership oder stale mount.

↳ [NEM · P1 · ANM-07 · ANM-P07b · Nemisis Equipment-Presentation auf gemeinsame Grip-/Socket-Verträge umstellen](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/ANM.md#nem-001124b9)
ANM-T18 · Eine konsistente Revision für alle Outputs, no cyclic ownership oder stale mount.

---

### ANM-T20 · Pose Transaction Failure

**Fixture:** Missing eye/mount/grip nach sample, invalid layer/global, fehlende companion resource, failed submit.

**Oracle / Soll:** Abort/rollback eindeutig, no pending deadlock; nachfolgend gültiges sample commit.

- [ ] Exakte Revision, Asset-Hash, Seed und Backend erfassen
- [ ] Positiv-/Negativkontrolle ausführen
- [ ] Trace/Contact/Geometry/Performance-Nachweis speichern; visuelle Abnahme getrennt

↳ [ENG · P0 · ANM-01 · ANM-P01d · Native Pose-Auswertung transaktional und revisionssicher machen](../../engine/tasks/ANM.md#eng-dcb03efd)
ANM-T20 · Abort/rollback eindeutig, no pending deadlock; nachfolgend gültiges sample commit.

↳ [NEM · P0 · ANM-01 · ANM-P01e · SamplePending-Lifecycle und Remote Failure Recovery korrigieren](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/ANM.md#nem-6711b053)
ANM-T20 · Abort/rollback eindeutig, no pending deadlock; nachfolgend gültiges sample commit.

---

### ANM-T21 · Native/Ozz Parity

**Fixture:** Step/linear/cubic-resampled, loop/clamp/reverse, 30° arcs, high scale, real GLB; identical times.

**Oracle / Soll:** Joint/socket/vertex/contact error, runtime bytes und P50/P95/P99; Ozz adoption nur bei agreed quality.

- [ ] Exakte Revision, Asset-Hash, Seed und Backend erfassen
- [ ] Positiv-/Negativkontrolle ausführen
- [ ] Trace/Contact/Geometry/Performance-Nachweis speichern; visuelle Abnahme getrennt

↳ [ENG · P1 · ANM-03 · ANM-P04c · Native/Ozz-Sampling-Fassade und Qualitätsbenchmark integrieren](../../engine/tasks/ANM.md#eng-339c1330)
ANM-T21 · Joint/socket/vertex/contact error, runtime bytes und P50/P95/P99; Ozz adoption nur bei agreed quality.

↳ [ENG · P0 · ANM-00 · ANM-P04a · Animation Asset-, Pose- und Backend-Baseline erfassen](../../engine/tasks/ANM.md#eng-7bd2cb4b)
ANM-T21 · Joint/socket/vertex/contact error, runtime bytes und P50/P95/P99; Ozz adoption nur bei agreed quality.

---

### ANM-T22 · CPU/GPU Skinning Parity

**Fixture:** 64-thread group tail, weight normalization/zero, multiple skin, nonuniform scale, frame slots und previous pose.

**Oracle / Soll:** Analytische unabhängige geometry oracle plus CPU/GPU parity; no overwrite, stable revision.

- [ ] Exakte Revision, Asset-Hash, Seed und Backend erfassen
- [ ] Positiv-/Negativkontrolle ausführen
- [ ] Trace/Contact/Geometry/Performance-Nachweis speichern; visuelle Abnahme getrennt

↳ [ENG · P0 · ANM-01 · ANM-P01b · Skinning Transformräume und Normal-/Tangent-Vertrag absichern](../../engine/tasks/ANM.md#eng-6e9c8ae3)
ANM-T22 · Analytische unabhängige geometry oracle plus CPU/GPU parity; no overwrite, stable revision.

↳ [ENG · P1 · ANM-08 · ANM-P08a · Skinned PoseRevision, Palette Mapping und GPU-Fallback-Consumer härten](../../engine/tasks/ANM.md#eng-40870f5e)
ANM-T22 · Analytische unabhängige geometry oracle plus CPU/GPU parity; no overwrite, stable revision.

---

### ANM-T23 · GPU Skinning Pressure

**Fixture:** Limited VRAM, rejected palette, temporary/permanent failure, CPU fallback in 6v6.

**Oracle / Soll:** Bounded allocations, explicit reason, last valid output, no unbounded retry/permanent unnecessary CPU path.

- [ ] Exakte Revision, Asset-Hash, Seed und Backend erfassen
- [ ] Positiv-/Negativkontrolle ausführen
- [ ] Trace/Contact/Geometry/Performance-Nachweis speichern; visuelle Abnahme getrennt

↳ [ENG · P1 · ANM-08 · ANM-P08a · Skinned PoseRevision, Palette Mapping und GPU-Fallback-Consumer härten](../../engine/tasks/ANM.md#eng-40870f5e)
ANM-T23 · Bounded allocations, explicit reason, last valid output, no unbounded retry/permanent unnecessary CPU path.

↳ [ENG · P1 · ANM-08 · ANM-P08c · Animation LOD und budgetierten Actor-Scheduler definieren](../../engine/tasks/ANM.md#eng-7a32ba31)
ANM-T23 · Bounded allocations, explicit reason, last valid output, no unbounded retry/permanent unnecessary CPU path.

---

### ANM-T24 · Remote Pose Resumption

**Fixture:** Offscreen 1s, 15/30 Hz cadence, jitter, spawn/switch/hitch, variable render FPS.

**Oracle / Soll:** Absolute playback sample phase and life, no latest-state-vs-old-root mismatch, bounded pose age.

- [ ] Exakte Revision, Asset-Hash, Seed und Backend erfassen
- [ ] Positiv-/Negativkontrolle ausführen
- [ ] Trace/Contact/Geometry/Performance-Nachweis speichern; visuelle Abnahme getrennt

↳ [NEM · P1 · ANM-09 · ANM-P09b · ANM Consumer der gemeinsamen NET Presentation Timeline implementieren](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/ANM.md#nem-64f89cf9)
ANM-T24 · Absolute playback sample phase and life, no latest-state-vs-old-root mismatch, bounded pose age.

↳ [ENG · P1 · ANM-08 · ANM-P08c · Animation LOD und budgetierten Actor-Scheduler definieren](../../engine/tasks/ANM.md#eng-7a32ba31)
ANM-T24 · Absolute playback sample phase and life, no latest-state-vs-old-root mismatch, bounded pose age.

---

### ANM-T26 · Gameplay Pose History

**Fixture:** Same manifest tick/life/revision across headless, native/GPU render LOD, standing/crouch/traversal.

**Oracle / Soll:** Canonical gameplay shape transforms within agreed tolerance; PHY/NET read-only query and history unchanged by visual pose.

- [ ] Exakte Revision, Asset-Hash, Seed und Backend erfassen
- [ ] Positiv-/Negativkontrolle ausführen
- [ ] Trace/Contact/Geometry/Performance-Nachweis speichern; visuelle Abnahme getrennt

↳ [ENG · P1 · ANM-09 · ANM-P09a · Reduzierten Headless Gameplay-Pose-Compiler und Sampler bereitstellen](../../engine/tasks/ANM.md#eng-082833bf)
ANM-T26 · Canonical gameplay shape transforms within agreed tolerance; PHY/NET read-only query and history unchanged by visual pose.

↳ [NEM · P1 · ANM-09 · ANM-P09c · Gameplay Pose in NET Hitbox-/SRV-Consumer anbinden](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/ANM.md#nem-807e4596)
ANM-T26 · Canonical gameplay shape transforms within agreed tolerance; PHY/NET read-only query and history unchanged by visual pose.

---

### ANM-T28 · Studio-to-Game Asset

**Fixture:** Import→mapping→constraints→pose/clip→graph→cook→preview/game, save/reopen/cancel, native UI.

**Oracle / Soll:** Stable IDs and compatible runtime consumer; authored contact, visuals, physical GPU and owner acceptance separately documented.

- [ ] Exakte Revision, Asset-Hash, Seed und Backend erfassen
- [ ] Positiv-/Negativkontrolle ausführen
- [ ] Trace/Contact/Geometry/Performance-Nachweis speichern; visuelle Abnahme getrennt

↳ [STU · P1 · ANM-10 · ANM-P10a · Character Rig Designer mit semantischen Joints und Constraints erweitern](../tasks/ANM.md#stu-b0b70845)
ANM-T28 · Stable IDs and compatible runtime consumer; authored contact, visuals, physical GPU and owner acceptance separately documented.

↳ [STU · P1 · ANM-10 · ANM-P10d · Animation Graph, Blend Space und Retarget Preview in bestehenden Views integrieren](../tasks/ANM.md#stu-2dd18a4b)
ANM-T28 · Stable IDs and compatible runtime consumer; authored contact, visuals, physical GPU and owner acceptance separately documented.

**Vorhandene Tests weiterverwenden:**
- [tests/animation_runtime_tests.cpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tests/animation_runtime_tests.cpp)
- [tests/gltf_animation_import_tests.cpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tests/gltf_animation_import_tests.cpp)
- [tests/ozz_animation_tests.cpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tests/ozz_animation_tests.cpp)
- [tests/vulkan_skinning_parity_tests.cpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tests/vulkan_skinning_parity_tests.cpp)
- [tests/player_animation_tests.cpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/tests/player_animation_tests.cpp)
- [tests/player_skeletal_animator_tests.cpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/tests/player_skeletal_animator_tests.cpp)
- [tests/player_first_person_rig_tests.cpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/tests/player_first_person_rig_tests.cpp)
- [tests/player_hand_constraints_tests.cpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/tests/player_hand_constraints_tests.cpp)
- [tests/project_fps_cook_tests.py](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/tests/project_fps_cook_tests.py)
- [tests/project_rifle_ready_cook_tests.py](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/tests/project_rifle_ready_cook_tests.py)
- [tools/world_editor/tests/CharacterPoseContracts.cpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/tests/CharacterPoseContracts.cpp)

**ANM Keywords:** `animation` · `rigging` · `ANM` · `ozz` · `skinning` · `pose` · `constraints` · `studio` · `QA`

---

---

<a name="kapitel-14"></a>

## 🎮 Bereich 08 · Advanced Gameplay Framework

**Stand: Analyse 06.12.2026, Planung offen.** Audit 06.12.2026 · Novacore `b1d639714f68d0d472e1cf8e9c56786522a390ef` · Nemisis `2abcee7e51987c221c7bb60c9b6f2874d54ce116` · Game-Consumer-Pin `4957f2de14a10a8a49c74bc18d77e3904e5375bf` (aus bisherigen Pin-Prüfungen; Engine main ≠ Consumer).

- **Neue Tasks in Novacore Studio** · 5
- **GPL gesamt** · 47 Tasks · 20 Befunde · 30 Regressionen
- **Neue GPL-Tasks erledigt** · 0/47 · Status-Momentaufnahme

- **GPL · neue Tasks Novacore Studio (0/5)** · 0 %

**Keine neuen Builds, Gameplay-Replays, Performance-/WAN-/Owner-Abnahmen.** Bestehende Nachweise und Status bleiben erhalten.

<a name="kapitel-15"></a>

## 🧪 GPL · Regression und Production Gates

**Vorhandene Tests** (im Audit gelesen, nicht neu ausgeführt): `player_spawn_tests.cpp`, `player_health_tests.cpp`, `weapon_simulation_tests.cpp`, `weapon_shot_tests.cpp`, `weapon_metrics_tests.cpp`, `weapon_attachments_tests.cpp`, `dev_range_session_tests.cpp`, `match_rules_tests.cpp`, `match_codec_tests.cpp`, `hosted_match.py`, `local_facility_duel.py`. Bestehende Holster-, Health-/Damage-, Spawn-/Rewind- und Drill-Policies erhalten.

- **Neue GPL-Testfälle** · 30 · geplant
- **Neu ausgeführt** · 0
- **Hardware-/Owner-Abnahme** · offen

- [ ] G1 · Exakte Engine-/Game-/Consumer-Pins und gültige Gameplay Definition Closure
- [ ] G2 · Config-/Health-/Lifecycle-/Item-/Ability-/Effect-Contracts und Negative Tests
- [ ] G3 · Gemeinsame Policy-Replays, deterministische State-/Event-Invariants
- [ ] G4 · 1v1 vollständiger Match und manuelle Owner-Abnahme vor Expansion
- [ ] G5 · 6v6, NET WAN/Reconciliation und SRV Soak/Capacity
- [ ] G6 · 1,2-ms-Planungsbudget messen; bounded Ressourcen, kein unbeabsichtigter Cache-Rebuild
- [ ] G7 · Headless SDK/Package und Gameplay Manifest Gate
- [ ] G8 · Studio Save/Reopen/Cook/Preview und Game/Server Roundtrip, native Owner/HiDPI

### 🧪 GPL-T28 · Studio Roundtrip

**Fixture:** Archetype, bestehende Ability, Item und Station authoren, validieren, speichern, erneut öffnen, cooken und in Game/Headless starten.

**Oracle / Abnahme:** Tatsächliche Runtime konsumiert gleiche Revision; Undo/Redo/invalid candidate; native Owner-Gate getrennt.

- [ ] Fixture und exakte Definition-/Build-Revisions erfassen
- [ ] Test ausführen, Result Trace archivieren
- [ ] Oracle und Regression vergleichen

↳ [STU · P1 · GPL-10 · GPL-P10a · Character Archetype und Attribute/Effect Inspector integrieren](../tasks/GPL.md#stu-a0a94a52)
GPL-T16/T17/T28; keine zweite Preview-Simulation.

↳ [STU · P1 · GPL-10 · GPL-P10b · Ability Designer mit Conditions, Timing und Action Diagnostics integrieren](../tasks/GPL.md#stu-ca8f764d)
GPL-T18/T19/T20/T28; tatsächlicher Consumer-Roundtrip.

↳ [STU · P1 · GPL-10 · GPL-P10c · Inventory- und Equipment-Kompatibilitäts-Inspector entwickeln](../tasks/GPL.md#stu-470800c5)
GPL-T06/T07/T08/T09/T28; kompatible Daten werden real konsumiert.

↳ [STU · P1 · GPL-10 · GPL-P10d · Interaction- und Scenario-Authoring in World/Diagnostics integrieren](../tasks/GPL.md#stu-63211079)
GPL-T21/T22/T23/T28; keine ungestützten Marker als spielbar ausgeben.

↳ [STU · P1 · GPL-12 · GPL-P10f · Studio-to-Game-to-Server Gameplay Roundtrip abnehmen](../tasks/GPL.md#stu-500f11ea)
GPL-T28; keine Behauptung eines bestandenen nativen Tests ohne Ausführung.

---

### 📌 Weitere kanonische Tests in den Partnerprojekten

- **GPL-T01** · Nemisis · Local/Match Parity
- **GPL-T02** · Novacore · Invalid Definition
- **GPL-T03** · Novacore · Config Reload Failure
- **GPL-T04** · Novacore · Duplicate Definition ID
- **GPL-T05** · Nemisis · Unknown Class
- **GPL-T06** · Nemisis · Wrong Attachment Slot
- **GPL-T07** · Nemisis · Duplicate Attachment
- **GPL-T08** · Novacore · Effective Definition Cache
- **GPL-T09** · Novacore · Identische Item Definitions
- **GPL-T10** · Novacore · Inventory Transfer
- **GPL-T11** · Nemisis · Holster Policy
- **GPL-T12** · Nemisis · Action Scheduling
- **GPL-T13** · Nemisis · Gültiger Nullwert
- **GPL-T14** · Nemisis · Eliminated Character
- **GPL-T15** · Nemisis · Character Respawn
- **GPL-T16** · Novacore · Health Validation
- **GPL-T17** · Novacore · Effect Stacking
- **GPL-T18** · Novacore · Ability Activation
- **GPL-T19** · Novacore · Ability Cancellation
- **GPL-T20** · Novacore · Action Conflict
- **GPL-T21** · Nemisis · Interaction Candidate
- **GPL-T22** · Nemisis · Simultaneous Pickup
- **GPL-T23** · Nemisis · Game Mode Definition
- **GPL-T24** · Nemisis · Simultaneous Events
- **GPL-T25** · Nemisis · Event Replay
- **GPL-T26** · Nemisis · Definition Mismatch
- **GPL-T27** · Nemisis · Gameplay Replication
- **GPL-T29** · Novacore · Gameplay Memory Pressure
- **GPL-T30** · Nemisis · Vollständiger Match Replay

**Studio Cross-Gates:** T02/T03/T06–T10/T17–T23/T25–T27/T29 sind bei Inspector/Preview-Roundtrip zu konsumieren. Kein Ersatz durch UI-Mockup.

↳ [NEM · P0 · GPL-01 · GPL-P02a · Gameplay-Definitionen vor Registry-Mutation vollständig validieren](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/GPL.md#nem-b942ecc2)
GPL-T02/T04/T05; keine ungültige Definition veröffentlicht; bisherige gültige Assets weiterhin ladbar.

↳ [ENG · P0 · GPL-01 · GPL-P02b · Semantisch transaktionalen Gameplay-Reload an AST/Core anbinden](../../engine/tasks/GPL.md#eng-916b29a5)
GPL-T03/T26: letzte gültige Revision bleibt verfügbar; keine Teilpublikation.

↳ [NEM · P0 · GPL-01 · GPL-P02c · Attachment-Slots und Host-Kompatibilität lückenlos prüfen](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/GPL.md#nem-c4cc6e7c)
GPL-T06/T07; valide bestehende Kombinationen bleiben erhalten, keine ungültige Modifier-Anwendung.

↳ [ENG · P1 · GPL-06 · GPL-P07b · Attachment Compatibility und revisionsbasierte Effective Definition kompilieren](../../engine/tasks/GPL.md#eng-194c07da)
GPL-T06/T07/T08; unveränderte Definition wird nicht erneut kompiliert.

↳ [ENG · P1 · GPL-07 · GPL-P07e · Generische Interaction Definitions, Candidate- und Commit-Vertrag entwickeln](../../engine/tasks/GPL.md#eng-5f36529c)
GPL-T21/T22; kein eigener Collision Layer, keine Teilmutation.

↳ [NEM · P1 · GPL-09 · GPL-P09c · GPL-States und Events in vorhandene Prediction/Reconciliation integrieren](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/GPL.md#nem-b1abe8d7)
GPL-T25/T26/T27/T30; keine doppelte Mutation/Feedback bei Replay.

### 📊 Workload und Invariants

Vergleiche gleiche Profile bei 60 Hz; 120/128 Hz sind kontrollierte Evaluationskandidaten, keine neue Tickrate. 1v1 vor 6v6; Local, Bot, PrivateMatch und Hosted; Replays mit Manifest, accepted inputs, stable Entity/Life/Item IDs, Action decisions, Effect Results und State Hash. NET Loss/Jitter/WAN und SRV CPU/Memory/Soak als bestehende Gates. Keine kosmetische Änderung beeinflusst autoritative State Hashes. Finite/Domain, genau ein Item Owner, keine doppelte Mutation, alte Life ungültig, failed reload preserves revision. Gameplay CPU P99 ≤1,2 ms als vorgeschlagenes Budget im definierten 6v6-Workload, keine Messung.

↳ [STU · P1 · GPL-12 · GPL-P10f · Studio-to-Game-to-Server Gameplay Roundtrip abnehmen](../tasks/GPL.md#stu-500f11ea)
GPL-T28; keine Behauptung eines bestandenen nativen Tests ohne Ausführung.

**Historische CI (aus vorherigen SRV/ANM-Audits):** [Nemisis Headless CI](https://github.com/YoungJibbit95/Nemisis/actions/runs/47352905805) Ubuntu/Windows 59/59; [Novacore Headless](https://github.com/YoungJibbit95/Novacore-Engine/actions/runs/47498348281) Ubuntu 22/22 + installierter SDK Consumer; [Studio-Roundtrip](https://github.com/YoungJibbit95/Nemisis/actions/runs/47352905858) separat fehlgeschlagen. Game-Pin ist nicht aktueller Engine-main. Keine neuen GPL-Testläufe.

**GPL Keywords:** `gameplay` · `GPL` · `character` · `abilities` · `attributes` · `effects` · `inventory` · `interaction` · `authority` · `studio` · `QA`

---

<a name="kapitel-16"></a>

## 🧪 CORE-T01–T34 · Regressionen, Benchmarks und Production Gates

**Testplanung, noch nicht ausgeführt.**

Audit 06.12.2026 · Engine Main `b1d639714f68d0d472e1cf8e9c56786522a390ef` · Game Main `2abcee7e51987c221c7bb60c9b6f2874d54ce116` · beide Nemisis-Pins `4957f2de14a10a8a49c74bc18d77e3904e5375bf`. Codebasis der unmittelbar vorausgegangenen Fachanalyse; keine neue Implementierung oder Testausführung. Vor Arbeit erneut Revisionen/Consumer prüfen.

- **Geplante CORE-Regressionsfälle** · 34
- **Davon für diese Note relevant** · 18
- **Neue bestandene Tests** · keine
- **Production Gates** · 8

- **Neue CORE-T-Abnahmen dokumentiert (0/18)** · 0 %

---

### CORE-T02 · Cross-World Reference

**Fixture / Szenario:** World A/B mit gleichem local index/gen, reset/move und external ref.

**Soll:** Falsche World vor Lookup/Mutation ablehnen; keine Änderung in B.

- [ ] CORE-T02 · Fixture und Revision dokumentiert
- [ ] CORE-T02 · Soll-Ergebnis und Trace nachgewiesen

↳ [ENG · P0 · CORE-01 · CORE-P02a · World-übergreifende Entity-Referenzen und World Epoch absichern](../../engine/tasks/CORE.md#eng-a709d97f)
CORE-T02: Falsche World vor Lookup/Mutation ablehnen; keine Änderung in B.

---

### CORE-T09 · Query Matching

**Fixture / Szenario:** Seeded mixed components, required/excluded/missing/empty pool; cached/changed queries.

**Soll:** Ergebnismenge identisch zur Referenz, keine unzulässigen Writes, query diagnostics messbar.

- [ ] CORE-T09 · Fixture und Revision dokumentiert
- [ ] CORE-T09 · Soll-Ergebnis und Trace nachgewiesen

↳ [ENG · P1 · CORE-03 · CORE-P05c · Typisierte ECS Queries, Read-/Write-Views und Filter implementieren](../../engine/tasks/CORE.md#eng-c5d59d76)
CORE-T09: Ergebnismenge identisch zur Referenz, keine unzulässigen Writes, query diagnostics messbar.

---

### CORE-T12 · Invalid Parent

**Fixture / Szenario:** Missing/dead/cross-world parent, reparent keep-local/keep-world und singular affine case.

**Soll:** Ungültige Referenz abgelehnt; local/world transform contract und dirty update korrekt.

- [ ] CORE-T12 · Fixture und Revision dokumentiert
- [ ] CORE-T12 · Soll-Ergebnis und Trace nachgewiesen

↳ [ENG · P1 · CORE-03 · CORE-P06c · World-lokale Entity-Hierarchie und Dirty Transform Evaluation schneiden](../../engine/tasks/CORE.md#eng-33dd1ef3)
CORE-T12: Ungültige Referenz abgelehnt; local/world transform contract und dirty update korrekt.

---

### CORE-T13 · Hierarchy Cycle

**Fixture / Szenario:** Self-parent und längerer Zyklus, depth limit, parent removal.

**Soll:** Vor Veröffentlichung ablehnen; alte gültige Hierarchie bleibt.

- [ ] CORE-T13 · Fixture und Revision dokumentiert
- [ ] CORE-T13 · Soll-Ergebnis und Trace nachgewiesen

↳ [ENG · P1 · CORE-03 · CORE-P06c · World-lokale Entity-Hierarchie und Dirty Transform Evaluation schneiden](../../engine/tasks/CORE.md#eng-33dd1ef3)
CORE-T13: Vor Veröffentlichung ablehnen; alte gültige Hierarchie bleibt.

---

### CORE-T17 · Callback Exception

**Fixture / Szenario:** Injected startup/tick/frame/shutdown exception bei teilweise gestarteten services.

**Soll:** Geeignete RAII-Cleanup und Shutdown genau für gestartete Phasen; ursprünglicher Fehler nachvollziehbar.

- [ ] CORE-T17 · Fixture und Revision dokumentiert
- [ ] CORE-T17 · Soll-Ergebnis und Trace nachgewiesen

↳ [ENG · P0 · CORE-07 · CORE-P04c · Threadsicheren Application Stop und exception-safe Lifecycle sicherstellen](../../engine/tasks/CORE.md#eng-0f5666b1)
CORE-T17: Geeignete RAII-Cleanup und Shutdown genau für gestartete Phasen; ursprünglicher Fehler nachvollziehbar.

---

### CORE-T18 · Job Dependency Cycle

**Fixture / Szenario:** Cycle, missing predecessor, conflicting read/write, affinity, saturated wait.

**Soll:** Ungültiger Graph vor Ausführung reject; keine Deadlocks; Dependency/diagnostic nachvollziehbar.

- [ ] CORE-T18 · Fixture und Revision dokumentiert
- [ ] CORE-T18 · Soll-Ergebnis und Trace nachgewiesen

↳ [ENG · P1 · CORE-05 · CORE-P08a · Gemeinsame Job-Fassade und enkiTS-/Taskflow-Pilot benchmarken](../../engine/tasks/CORE.md#eng-1832aa39)
CORE-T18: Ungültiger Graph vor Ausführung reject; keine Deadlocks; Dependency/diagnostic nachvollziehbar.

---

### CORE-T19 · Job Cancellation

**Fixture / Szenario:** Cancel-before-start, during work, stale asset/world revision und error propagation.

**Soll:** Kein stale publish, gültige leases bis completion; korrekter result status.

- [ ] CORE-T19 · Fixture und Revision dokumentiert
- [ ] CORE-T19 · Soll-Ergebnis und Trace nachgewiesen

↳ [ENG · P1 · CORE-05 · CORE-P08b · Job Dependencies, Scope, Cancellation und Completion sicher ausführen](../../engine/tasks/CORE.md#eng-a02c2206)
CORE-T19: Kein stale publish, gültige leases bis completion; korrekter result status.

---

### CORE-T20 · Worker Shutdown

**Fixture / Szenario:** Slow disk/import, queued sky/capture work, shutdown during failure, world reset.

**Soll:** Join/drain vor release, kein worker use-after-free; capture backpressure semantics erhalten.

- [ ] CORE-T20 · Fixture und Revision dokumentiert
- [ ] CORE-T20 · Soll-Ergebnis und Trace nachgewiesen

↳ [ENG · P1 · CORE-05 · CORE-P08b · Job Dependencies, Scope, Cancellation und Completion sicher ausführen](../../engine/tasks/CORE.md#eng-a02c2206)
CORE-T20: Join/drain vor release, kein worker use-after-free; capture backpressure semantics erhalten.

---

### CORE-T21 · Memory Budget Exhaustion

**Fixture / Szenario:** Bounded pmr/upstream, queue payload, OOM, fallback, trace sink pressure.

**Soll:** Typed capacity/error, kein unbounded growth; peak/current/alloc count und fallback sichtbar.

- [ ] CORE-T21 · Fixture und Revision dokumentiert
- [ ] CORE-T21 · Soll-Ergebnis und Trace nachgewiesen

↳ [ENG · P1 · CORE-04 · CORE-P07b · CPU Memory Domains und Tracking Resource als gemeinsame Basis etablieren](../../engine/tasks/CORE.md#eng-68e98823)
CORE-T21: Typed capacity/error, kein unbounded growth; peak/current/alloc count und fallback sichtbar.

---

### CORE-T22 · Scratch Lifetime

**Fixture / Szenario:** Worker scratch, aligned alloc, nontrivial destructor und scope reset vor/nach completion.

**Soll:** Kein read nach reset; destructor/ownership korrekt, keine ungeplanten Fallbacks im vereinbarten Normalprofil.

- [ ] CORE-T22 · Fixture und Revision dokumentiert
- [ ] CORE-T22 · Soll-Ergebnis und Trace nachgewiesen

↳ [ENG · P1 · CORE-04 · CORE-P07c · Bounded Tick-/Frame-/Worker Scratch und Pool-/Page-Verträge implementieren](../../engine/tasks/CORE.md#eng-d4d6f9a2)
CORE-T22: Kein read nach reset; destructor/ownership korrekt, keine ungeplanten Fallbacks im vereinbarten Normalprofil.

---

### CORE-T24 · Unicode JSON

**Fixture / Szenario:** UTF-8, gültige \u-escapes und surrogate pair, invalid surrogate/control/UTF-8.

**Soll:** Gültige Unicode-Werte korrekt; ungültige kontrolliert ablehnen.

- [ ] CORE-T24 · Fixture und Revision dokumentiert
- [ ] CORE-T24 · Soll-Ergebnis und Trace nachgewiesen

↳ [ENG · P0 · CORE-01 · CORE-P03b · JSON-Grammatik, Unicode, Limits und numerische Konvertierung absichern](../../engine/tasks/CORE.md#eng-5335fc4a)
CORE-T24: Gültige Unicode-Werte korrekt; ungültige kontrolliert ablehnen.

---

### CORE-T25 · JSON Path Collision

**Fixture / Szenario:** Dotted key vs nested key, duplicate key, array indices, empty array/object und typed leaves.

**Soll:** Eindeutige strukturierte Identität; Legacy ambiguous path reject; Typen erhalten.

- [ ] CORE-T25 · Fixture und Revision dokumentiert
- [ ] CORE-T25 · Soll-Ergebnis und Trace nachgewiesen

↳ [ENG · P0 · CORE-08 · CORE-P03c · Typisierte Config Documents mit kollisionsfreier Legacy-Path-Fassade entwickeln](../../engine/tasks/CORE.md#eng-f11a56a6)
CORE-T25: Eindeutige strukturierte Identität; Legacy ambiguous path reject; Typen erhalten.

---

### CORE-T29 · Shared File Subscription

**Fixture / Szenario:** Zwei Config-Namen gleicher Pfad; unwatch einen, rewatch anderes Ziel, delete/recreate.

**Soll:** Verbleibender Watch erhält Änderungen; alte unnötige Subscription weg; error differenziert.

- [ ] CORE-T29 · Fixture und Revision dokumentiert
- [ ] CORE-T29 · Soll-Ergebnis und Trace nachgewiesen

↳ [ENG · P1 · CORE-08 · CORE-P03d · File Change Tracker mit Subscription Ownership und bounded Polling härten](../../engine/tasks/CORE.md#eng-26824f5a)
CORE-T29: Verbleibender Watch erhält Änderungen; alte unnötige Subscription weg; error differenziert.

---

### CORE-T30 · Invalid Config Reload

**Fixture / Szenario:** Valid A, invalid candidate B (syntax/schema/read), danach gültiges C, stale completion.

**Soll:** Active A bleibt verfügbar; error sichtbar; C erst nach safe commit; Competitive-Pin bleibt.

- [ ] CORE-T30 · Fixture und Revision dokumentiert
- [ ] CORE-T30 · Soll-Ergebnis und Trace nachgewiesen

↳ [ENG · P0 · CORE-08 · CORE-P03e · ConfigRegistry Last Known Good und transaktionale Publication einführen](../../engine/tasks/CORE.md#eng-98b3b884)
CORE-T30: Active A bleibt verfügbar; error sichtbar; C erst nach safe commit; Competitive-Pin bleibt.

---

### CORE-T31 · Schema Migration

**Fixture / Szenario:** Golden vN/vN+1 und unknown/duplicate IDs, invalid references, serialized Runtime vs authored IDs.

**Soll:** Validierte reproduzierbare Migration; output unchanged on error; NET wire bleibt explizit.

- [ ] CORE-T31 · Fixture und Revision dokumentiert
- [ ] CORE-T31 · Soll-Ergebnis und Trace nachgewiesen

↳ [ENG · P1 · CORE-08 · CORE-P09a · Stabile Component Schema IDs und Property Reflection Registry entwickeln](../../engine/tasks/CORE.md#eng-52df5ff5)
CORE-T31: Validierte reproduzierbare Migration; output unchanged on error; NET wire bleibt explizit.

---

### CORE-T32 · Reflection Roundtrip

**Fixture / Szenario:** Property metadata unit/range/readonly, typed edit/undo/redo/save/reopen, runtime authority denial.

**Soll:** Studio-Edits entsprechen Schema; keine unautorisierte Runtime-Mutation.

- [ ] CORE-T32 · Fixture und Revision dokumentiert
- [ ] CORE-T32 · Soll-Ergebnis und Trace nachgewiesen

↳ [ENG · P1 · CORE-08 · CORE-P09a · Stabile Component Schema IDs und Property Reflection Registry entwickeln](../../engine/tasks/CORE.md#eng-52df5ff5)
CORE-T32: Studio-Edits entsprechen Schema; keine unautorisierte Runtime-Mutation.

---

### CORE-T33 · World Isolation

**Fixture / Szenario:** Zwei Preview/Match Worlds, entity/asset refs, deferred job während Reset.

**Soll:** Keine Cross-World-/Cross-Match-Mutation, sichere Epoch und immutable leases.

- [ ] CORE-T33 · Fixture und Revision dokumentiert
- [ ] CORE-T33 · Soll-Ergebnis und Trace nachgewiesen

↳ [ENG · P0 · CORE-01 · CORE-P02a · World-übergreifende Entity-Referenzen und World Epoch absichern](../../engine/tasks/CORE.md#eng-a709d97f)
CORE-T33: Keine Cross-World-/Cross-Match-Mutation, sichere Epoch und immutable leases.

---

### CORE-T34 · Replay Under Parallelism

**Fixture / Szenario:** Gleiche accepted commands/manifest/seed, serial vs 1/2/4/8 workers, shuffled completion.

**Soll:** Same-build kanonischer State/Events reproduzierbar; first divergence bei Abweichung; cross-compiler separat.

- [ ] CORE-T34 · Fixture und Revision dokumentiert
- [ ] CORE-T34 · Soll-Ergebnis und Trace nachgewiesen

↳ [ENG · P1 · CORE-06 · CORE-P06e · System Graph Execution, Parallel Batches und deterministischen Publish-Vertrag implementieren](../../engine/tasks/CORE.md#eng-9f23abff)
CORE-T34: Same-build kanonischer State/Events reproduzierbar; first divergence bei Abweichung; cross-compiler separat.

---

### 📈 Consumer-Abnahme

Core-Messmatrix und Rechenmodelle im kanonischen [02 · NovaCore Engine | QA, Benchmarks & Contracts](../../engine/reference/Abnahme.md). Echte Game-/Studio-Workloads separat von synthetischen Entities und historischen CI-Nachweisen erfassen. Native UI/GPU/Owner und WAN nicht durch Headless ersetzen.

---

### 🚦 Acht Production Gates

- **G1 · Revision / Baseline** · Engine, Game, zwei Pins, compiler/hardware und funktionale Ausgangstests; neue Benchmarks getrennt.
- **G2 · Core Correctness** · CORE-T01–T17, T23–T30, fault injection und bounded parser/IO; keine partial commits.
- **G3 · ECS Backend Decision** · Identischer workload, query correctness, pointer/constructor/destructor/membership, measured decision.
- **G4 · Jobs / Concurrency** · CORE-T11/T18–T22/T34, serial vs workers, cycle/cancel/scope/race, keine Jolt-Parallelisierung ohne PHY-Gate.
- **G5 · Schema / Memory** · CORE-T21/T22/T25/T31/T32, memory high-water, leases, typed schema migrations.
- **G6 · SDK / Headless** · Private dependencies, minimal Core/ECS, installed SDK, actual link dependencies, Game-Pin compatibility.
- **G7 · Game / Studio Consumer** · Local/Private/Hosted 1v1/6v6, real loading/stop/config, Studio-to-Game-to-Headless; native/GPU/Owner separat.
- **G8 · Scale / Production** · Synthetische 12–100k Entities plus tatsächlicher Workload, P99/alloc/peak/worker traces, soak, sanitizers und replay; keine offene ungeklärte Invariant.

- [ ] G1 · Revision / Baseline · Nachweis offen
- [ ] G2 · Core Correctness · Nachweis offen
- [ ] G3 · ECS Backend Decision · Nachweis offen
- [ ] G4 · Jobs / Concurrency · Nachweis offen
- [ ] G5 · Schema / Memory · Nachweis offen
- [ ] G6 · SDK / Headless · Nachweis offen
- [ ] G7 · Game / Studio Consumer · Nachweis offen
- [ ] G8 · Scale / Production · Nachweis offen

↳ [STU · P1 · CORE-12 · CORE-P10h · Core-/ECS-Inspector und Studio-to-Game-to-Headless-Roundtrip abnehmen](../tasks/CORE.md#stu-e6c1caa3)
CORE-T02/T09/T12/T13/T19/T21/T30–T33; G7/G8; kein behaupteter Desktop-Test ohne Ausführung.

**Vorhandene CI (früher geprüft, nicht neu ausgeführt):**
- [Novacore Headless CI 22/22 + installed SDK 1/1](https://github.com/YoungJibbit95/Novacore-Engine/actions/runs/47498348281)
- [Nemisis Headless CI 59/59 Ubuntu und Windows](https://github.com/YoungJibbit95/Nemisis/actions/runs/47352905805)
- [Separat fehlgeschlagener nativer Studio-/Software-Vulkan-Roundtrip](https://github.com/YoungJibbit95/Nemisis/actions/runs/47352905858)

**Testquellen:**
- [`tests/novacore_smoke_tests.cpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tests/novacore_smoke_tests.cpp)
- [`cmake/Tests.cmake`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/cmake/Tests.cmake)
- [`tests/hosted_match.py`](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/tests/hosted_match.py)
- [`game/src/player/PlayerSpawn.cpp`](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/player/PlayerSpawn.cpp)

**CORE Keywords:** `CORE` · `QA` · `ASan` · `UBSan` · `TSan` · `fuzzing` · `fault injection` · `replay` · `benchmark`

---

**🏷️ Keywords:** `Novacore Studio` · `studio` · `qa` · `ux` · `design-review`

---

<a name="kapitel-17"></a>

## 🧪 WLD · QA, Regressionen und Production Gates

**Veröffentlichte CI-Evidenz, im vorangegangenen World-Audit anhand Job-Logs überprüft:**

| Lauf / Datum | Ergebnis | Beleg |
| --- | --- | --- |
| Novacore Ubuntu Headless · 05.12.2026 | 22/22; WorldDocument, WorldSurface, WorldJSON, Editor CPU/Input/Assets bestanden; Installed SDK Consumer 1/1 | [Job 145606474150](https://github.com/YoungJibbit95/Novacore-Engine/actions/runs/47498348281/job/145606474150) |
| Nemisis Ubuntu Headless · 04.12.2026 | 59/59 inkl. authored world | [Job 145109750763](https://github.com/YoungJibbit95/Nemisis/actions/runs/47352905805/job/145109750763) |
| Nemisis Windows Headless · 04.12.2026 | 59/59 inkl. authored world | [Job 145109750548](https://github.com/YoungJibbit95/Nemisis/actions/runs/47352905805/job/145109750548) |
| Nemisis Native Studio · 04.12.2026 | fehlgeschlagen: `Editor exited before construction`; Ursache offen | [Job 145109749214](https://github.com/YoungJibbit95/Nemisis/actions/runs/47352905858/job/145109749214) |

Kein neu ausgeführter Build oder Test. Native Software-Vulkan-/GPU-/Owner-Gates getrennt. Nysa Editor Map Test ist im CMake registriert, sein aktueller grüner nativer Lauf wurde nicht nachgewiesen. Headless Game verwendet Consumer-Pin; nicht automatisch mit Engine Main gleichsetzen.

**Benchmark-Matrix (Vorschläge, nicht gemessen):** Objects 100/1k/10k/50k/100k; static colliders vorhandene Maps +512/4096/16384 synthetisch; XZ cells16/32/64m; foliage1k/10k/100k; 1/2/12 players; 1080/1440/2160p; 60/144/165fps; Windows/Linux Release, definierte Referenz-CPU/GPU/Treiber, exact pins, fixed camera route day/night, cold/warm cache. Synthetische Workloads überschreiten teilweise bestehende 4096/Physics limits; erst passende neue Profile erlauben. Metriken: p50/p95/p99, GPU pass timestamps, CPU critical path, submitted/culled instances/indices/draws, unique CPU/GPU bytes/peak/residency, queue age, map load-to-ready, cancellation latency, cache hit, allocated/retired resources. Ziele zur Evaluation: world scene update P99 <=0,20ms; extraction <=0,25ms; visibility/batch prep <=0,30ms; keine ungeplante synchrone IO während Playing. RND-Zeiten nicht doppelt zählen; 165 FPS = 6,06 ms Frameintervall, kein gemessener FPS. Visual-only edits ändern gameplay hash nicht; actual collision/manifest fully resident before Playing. Hardware und Owner-Abnahme offen.

- **Neue WLD-Testnachweise · 0 von 4 in diesem Projekt ausgeführt** · 0 %

Die Progress-Bar bezeichnet ausschließlich die neuen Prüffälle aus dieser Planung; historische CI nicht als neu ausgeführt zählen.

### WLD-T11 · Compound Geometry

**Szenario:** Room doorway, adjacent wall, rotated prefab, KCC sweep.

**Erwartung / Abnahme:** Öffnung nach actual clearance frei, angrenzende wall blockiert; bestehende fixture bleibt gültig.

- [ ] WLD-T11 Fixture / Revision festlegen
- [ ] Test ausführen, Resultat und Artefakte sichern
- [ ] Abnahme bzw. Failure reproduzierbar dokumentieren

↳ [ENG · P1 · WLD-03 · WLD-P04e · Parametrische Construction Definitions aus Room-/Wall-Tools ableiten](../../engine/tasks/WLD.md#eng-0442e934)
Zugehöriger Auftrag für WLD-T11. WLD-T11/T31; bisherige sieben-/achtteilige Room-Fixtures erhalten.

↳ [STU · P1 · WLD-10 · WLD-P04i · Construction-, Workplane- und Prefab-Tools in World Studio erweitern](../tasks/WLD.md#stu-1489773a)
Zugehöriger Auftrag für WLD-T11. WLD-T11/T31/T34; kein rein kosmetischer Construction Tool-Ersatz.

### WLD-T21 · Accelerated Picking

**Szenario:** Exact old ray-triangle oracle, 1000 shared instances, Nysa, nonuniform scale, tie/edges.

**Erwartung / Abnahme:** Nearest object/point/normal im definierten Toleranzprofil identisch; stale geometry refs abgelehnt.

- [ ] WLD-T21 Fixture / Revision festlegen
- [ ] Test ausführen, Resultat und Artefakte sichern
- [ ] Abnahme bzw. Failure reproduzierbar dokumentieren

↳ [ENG · P1 · WLD-05 · WLD-P05b · Shared mesh-lokale BVH für exakte Editor-Queries evaluieren](../../engine/tasks/WLD.md#eng-21ba53a2)
Zugehöriger Auftrag für WLD-T21. WLD-T20/T21; gleiches Ergebnis und definierte Toleranz, keine ungültige Mesh-Revision.

↳ [STU · P1 · WLD-10 · WLD-P05d · Beschleunigtes World Picking und Surface Placement integrieren](../tasks/WLD.md#stu-f1692402)
Zugehöriger Auftrag für WLD-T21. WLD-T21/T34; gleiche genaue Auswahl, messbare P95/P99 erst nach Benchmark.

### WLD-T31 · Construction Undo/Redo

**Szenario:** Wall/room/door/roof, invalid dimensions, multi-object edit, large history, Save/Reopen.

**Erwartung / Abnahme:** Eine vollständige transaktionale Änderung, stable IDs und keine unvollständige history.

- [ ] WLD-T31 Fixture / Revision festlegen
- [ ] Test ausführen, Resultat und Artefakte sichern
- [ ] Abnahme bzw. Failure reproduzierbar dokumentieren

↳ [STU · P0 · WLD-10 · WLD-P03d · Byte-bounded Editor History, sichere Source Revision und Recovery ergänzen](../tasks/WLD.md#stu-1b36d65b)
Zugehöriger Auftrag für WLD-T31. WLD-T05/T16/T18/T31/T36; alte History-/Save-Tests bleiben gültig.

↳ [STU · P1 · WLD-10 · WLD-P04i · Construction-, Workplane- und Prefab-Tools in World Studio erweitern](../tasks/WLD.md#stu-1489773a)
Zugehöriger Auftrag für WLD-T31. WLD-T11/T31/T34; kein rein kosmetischer Construction Tool-Ersatz.

### WLD-T34 · Native Studio Roundtrip

**Szenario:** Reproduce 04.12 native failure before construction; edit/save/reopen/cook/play actual consumer at exact pins.

**Erwartung / Abnahme:** Native test, actual Vulkan, headless und Owner/HW getrennt belegt; failure not hidden.

- [ ] WLD-T34 Fixture / Revision festlegen
- [ ] Test ausführen, Resultat und Artefakte sichern
- [ ] Abnahme bzw. Failure reproduzierbar dokumentieren

↳ [STU · P0 · WLD-10 · WLD-P10a · Abgestufte World Validation und Preview Snapshot Playtest bereitstellen](../tasks/WLD.md#stu-1bc03887)
Zugehöriger Auftrag für WLD-T34. WLD-T13/T16/T34; vorhandene #128- und native roundtrip tasks nicht ersetzen.

↳ [STU · P0 · WLD-12 · WLD-P10c · World Studio-to-Game-to-Server Roundtrip und Owner-Abnahme durchführen](../tasks/WLD.md#stu-f389b34c)
Zugehöriger Auftrag für WLD-T34. WLD-T31–36; keine Desktop- oder Hardware-Abnahme aus statischer Prüfung ableiten.

### 🚦 G1–G8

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

↳ [STU · P0 · WLD-12 · WLD-P10c · World Studio-to-Game-to-Server Roundtrip und Owner-Abnahme durchführen](../tasks/WLD.md#stu-f389b34c)
Kanonische native Aufgabe; vollständiger Auftrag, Abnahmekriterien, Subtasks und Abhängigkeiten im Task.

---

<a name="kapitel-18"></a>

## 🎧 AUD · QA, Regression & Production Gates

**Geplant** **Audit 06.12.2026**

### 🔬 Belegte Ausgangslage und Revisionskette

Engine `b1d639714f68d0d472e1cf8e9c56786522a390ef` · Game `2abcee7e51987c221c7bb60c9b6f2874d54ce116` · Game/UI-Pin `4957f2de14a10a8a49c74bc18d77e3904e5375bf` · Audit 06.12.2026. Nur Quellcode-/vorhandene CI-Evidenz, keine neue Implementierung, Geräte- oder Hörabnahme.

- Engine-Audio-Header und CPP sind auf Main und dem Game-Pin **bytegleich**: `AudioOutput.hpp` Blob `253e504ecf81dcf761dcdb0fb8534741096e1815`, `AudioOutput.cpp` Blob `0b5865fa7849234542309f0ed90511e84930484c`. Das bestätigt nur diese Dateien, nicht identische SDL-/Build-/Hardware-Konfigurationen.
- `nemisis_game_audio_tests` bestand in den veröffentlichten Headless-Job-Logs vom **04.12.2026** unter Ubuntu Clang (0,01 s) und Windows MSVC (0,04 s); beide Suites 59/59. Laufzeit des Tests ist keine Audiolatenz. Quellen: [CI Ubuntu Job 145109750763](https://github.com/YoungJibbit95/Nemisis/actions/runs/47352905805/job/145109750763) · [CI Windows Job 145109750548](https://github.com/YoungJibbit95/Nemisis/actions/runs/47352905805/job/145109750548).
- CMake registriert `nemisis_game_audio_tests` ohne `--device`. `deviceSmoke()` ist separater Testpfad: Open, vier Silence-Voices, gleichpriorisierte Ablehnung, höhere Priority, Play/Close/Reopen. Er wurde hier nicht neu ausgeführt; auch die CI-Nachweise bestätigen ihn nicht.
- Native Studio CI bleibt gesondert offen: [Run 47352905858](https://github.com/YoungJibbit95/Nemisis/actions/runs/47352905858), „Editor exited before construction“. Keine Audio-Ursache daraus ableiten.
- `vcpkg.json` deklariert miniaudio; Integrations-README beschreibt Paketverfügbarkeit, nicht laufenden Consumer. Kein produktiver miniaudio-, HRTF-, Acoustic- oder Voice-Chat-Consumer nachgewiesen. [`vcpkg.json`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/vcpkg.json) · [`docs/integrations/README.md`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/docs/integrations/README.md).

### 🧪 Benchmarks und Production Gates (Planungsannahmen)

- 48 kHz: 128/256/512 Frames = 2,67/5,33/10,67 ms; nominell 256×2/48.000 = 10,67 ms für zwei Blöcke, **nicht** gesamte End-to-End-Latenz. 165 FPS ≈6,06 ms Renderintervall; separate Critical Paths. Audio Command Prep CPU P99 ≤0,10 ms/Frame, Listener/Emitter Update ≤0,15 ms/Frame, Acoustic Queries separates begrenztes Budget. Mixer P99 ≤25 % Blockdauer als erster Kandidat (1,33 ms bei 256/48k); max/Jitter/Deadline/Underrun zusätzlich. Keine ungeplanten Heap Allocations im vereinbarten Callback-Normalprofil, 0 Underruns im definierten Soak, keine unbeabsichtigten doppelten bestätigten Events; keine unbounded Queues. Nicht gemessen, Referenzhardware und Szenario noch festlegen; nicht einfach zu Render-FPS addieren.
- Matrix: 4/16/32/64/128 physical voices, 64/256/1024 logical, 1/2/12 Spieler, Stereo/HRTF, direct/occlusion/room/baked probes, 0/2/8/16 Streams synthetisch, 30/60/144/165/240 FPS, 60/120/128 Hz, 128/256/512 frames, kurz/1h/4h, Windows/Linux, Kabel/USB/Bluetooth. Hohe Profile sind synthetische Evaluationsworkloads, keine gemessenen Szenen.
- Trace: Event create → queue → scheduled sample → DSP/mix → device buffer → OS/driver → physical output. Separate monotonic software timing und physischer Loopback (nicht CTest-Zeit). Requested/active/virtual/preempted/rejected, Queue High Water, P50/P95/P99/max block work und jitter, underruns, device format/change, decode memory, acoustic query time, tail memory. Reproduzierbare exact revisions, build flags, sample rate, device, hardware, duration, workload, test outputs und drop reasons archivieren.

- **AUD Testfälle gesamt** · 36
- **Neue Tests ausgeführt** · 0
- **Production Gates** · 8

- **Neue AUD-Gates belegt · 0/8** · 0 %

---

### AUD-T04 · Device removal / recovery

**Fixture / Ausführung:** Testbackend und physische Gerätewechsel/Suspend; Reopen bei laufendem Loop.

**Abnahme:** Kontrollierter Retry, kein Hänger, alte One-shots nicht wiederholen.

- [ ] Fixture implementiert und Revision dokumentiert
- [ ] Test tatsächlich ausgeführt
- [ ] Trace/Log und Abnahme archiviert

↳ [ENG · P0 · AUD-03 · AUD-P04d · Audio Device State Machine und Formatwechsel im neuen Backend integrieren](../../engine/tasks/AUD.md#eng-96bee80a)
AUD-T03–05, T15: reproduzierbare Recovery ohne Hänger oder Replay alter One-shots.

---

### AUD-T05 · Output format change

**Fixture / Ausführung:** 44,1/48/96 kHz, Mono/Stereo, variable Callbackgröße und Resampling.

**Abnahme:** Korrekte Frames/Channels, endliche Samples, explizite Clock-Discontinuity.

- [ ] Fixture implementiert und Revision dokumentiert
- [ ] Test tatsächlich ausgeführt
- [ ] Trace/Log und Abnahme archiviert

↳ [ENG · P0 · AUD-03 · AUD-P04b · Sample Clock und blockgenaues Audio Scheduling entwickeln](../../engine/tasks/AUD.md#eng-6f69b357)
AUD-T05, T16, T34: kein Gameplay-Zeitdrift, reproduzierbare Sample Scheduling Resultate.

---

### AUD-T09 · Voice handle reuse

**Fixture / Ausführung:** Stop/Update nach Retire, Slot-Reuse und World Reset.

**Abnahme:** Stale Handle ändert keine neue Voice; Leases bis DSP-Tail-Ende gültig.

- [ ] Fixture implementiert und Revision dokumentiert
- [ ] Test tatsächlich ausgeführt
- [ ] Trace/Log und Abnahme archiviert

↳ [ENG · P1 · AUD-05 · AUD-P05e · Generational Voice Handles und vollständigen Playback-Lifecycle implementieren](../../engine/tasks/AUD.md#eng-ce4abf24)
AUD-T08–10, T15: kontrolliertes individuelles Playback ohne stale handles.

---

### AUD-T15 · Life / World change

**Fixture / Ausführung:** Respawn, Round Start, Map Change mit laufenden World Voices und alten Commands.

**Abnahme:** Alte World/Life nicht aktiv; UI/Music nur nach expliziter Policy erhalten.

- [ ] Fixture implementiert und Revision dokumentiert
- [ ] Test tatsächlich ausgeführt
- [ ] Trace/Log und Abnahme archiviert

↳ [NEM · P0 · AUD-01 · AUD-P02d · Audio-World-/Life-Reset und alte Voice-Lifetimes kontrollieren](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/AUD.md#nem-7ed6d641)
AUD-T15: kein unbeabsichtigter alter World-/Life-Sound nach Wechsel.

---

### AUD-T17 · Listener orientation

**Fixture / Ausführung:** Achsenfixture links/rechts/vorne/hinten/oben, Rotation, degenerate Up/Forward, Teleport.

**Abnahme:** Korrekte Adapter-Konvention und gültiger Listener Snapshot; Discontinuity kontrolliert.

- [ ] Fixture implementiert und Revision dokumentiert
- [ ] Test tatsächlich ausgeführt
- [ ] Trace/Log und Abnahme archiviert

↳ [ENG · P1 · AUD-06 · AUD-P06a · Listener-/Emitter-Handles und Coordinate Adapter definieren](../../engine/tasks/AUD.md#eng-6347fb28)
AUD-T17, T21: Links/Rechts/Oben/Hinten korrekt, keine Cross-World-Emitter.

---

### AUD-T18 · Distance attenuation

**Fixture / Ausführung:** Referenzkurve, Randpunkte, ungültige Distanzen/Parameter und Directivity.

**Abnahme:** Endliche begrenzte Gains und definierte Kurve; keine zufällige Backend-Policy.

- [ ] Fixture implementiert und Revision dokumentiert
- [ ] Test tatsächlich ausgeführt
- [ ] Trace/Log und Abnahme archiviert

↳ [ENG · P1 · AUD-06 · AUD-P06b · Stereo Spatializer und validierte räumliche Sound Profiles entwickeln](../../engine/tasks/AUD.md#eng-4f4921e3)
AUD-T17–19: korrekte Kanäle, endliche Gains, klarer Stereo-Fallback.

---

### AUD-T19 · Stereo spatialization

**Fixture / Ausführung:** Equal-power Pan an -1, 0, +1 und Zwischenwerten; analytische Kanalenergie.

**Abnahme:** gL²+gR²≈1 im Referenzpfad; Kanalzuordnung korrekt.

- [ ] Fixture implementiert und Revision dokumentiert
- [ ] Test tatsächlich ausgeführt
- [ ] Trace/Log und Abnahme archiviert

↳ [ENG · P1 · AUD-06 · AUD-P06b · Stereo Spatializer und validierte räumliche Sound Profiles entwickeln](../../engine/tasks/AUD.md#eng-4f4921e3)
AUD-T17–19: korrekte Kanäle, endliche Gains, klarer Stereo-Fallback.

---

### AUD-T20 · HRTF directional test

**Fixture / Ausführung:** Numerische impulse response und reale Kopfhörertests mit mehreren Richtungen/Listener Rotation.

**Abnahme:** Keine doppelte Spatialization; dokumentierte SDK-/Hörtest-Ergebnisse, Stereo-Fallback verfügbar.

- [ ] Fixture implementiert und Revision dokumentiert
- [ ] Test tatsächlich ausgeführt
- [ ] Trace/Log und Abnahme archiviert

↳ [ENG · P1 · AUD-06 · AUD-P06c · Optionalen HRTF-Spatializer mit Steam Audio evaluieren](../../engine/tasks/AUD.md#eng-c84a83fb)
AUD-T20, T34, T36: numerische und getrennte tatsächliche Hörabnahme, keine garantierte Verbesserung für jedes Gehör.

---

### AUD-T23 · Surface audio

**Fixture / Ausführung:** Metall/Beton und unbekannte Surface-ID, dekoratives Material vs. PHY Contact.

**Abnahme:** Gemeinsame SurfaceType-Referenz und ausdrücklicher Fallback; keine Audio-eigene Kollisionsentscheidung.

- [ ] Fixture implementiert und Revision dokumentiert
- [ ] Test tatsächlich ausgeführt
- [ ] Trace/Log und Abnahme archiviert

↳ [ENG · P1 · AUD-07 · AUD-P07a · Gemeinsamen Surface-Audio-Contact-Vertrag definieren](../../engine/tasks/AUD.md#eng-28b309d9)
AUD-T22–24: korrekte gemeinsame Surface Identity, kein Audio-eigener Physics State.

---

### AUD-T26 · Dynamic occlusion

**Fixture / Ausführung:** Offen/geschlossen, dynamische Tür, invalidierte World Revision und Audio-only Geometry.

**Abnahme:** Gültige aktualisierte Direct-/Filterdaten, kein Callback-World-Lock, geglättete Transition.

- [ ] Fixture implementiert und Revision dokumentiert
- [ ] Test tatsächlich ausgeführt
- [ ] Trace/Log und Abnahme archiviert

↳ [ENG · P1 · AUD-08 · AUD-P08b · Budgetierte Direct Sound-/Occlusion-Queries außerhalb des Audio-Pfads entwickeln](../../engine/tasks/AUD.md#eng-de2be121)
AUD-T26, T34: gültige akustische Updates ohne blockierende Mixer-Arbeit.

---

### AUD-T27 · Room transition

**Fixture / Ausführung:** Outdoor/Indoor/Connected Rooms, dynamische Region-Änderung und schnelle Übergänge.

**Abnahme:** Kontrollierte Reverb-/Send-Überblendung und begrenzte Tails.

- [ ] Fixture implementiert und Revision dokumentiert
- [ ] Test tatsächlich ausgeführt
- [ ] Trace/Log und Abnahme archiviert

↳ [ENG · P1 · AUD-08 · AUD-P08c · Acoustic Rooms, Portals und Reverb Sends integrieren](../../engine/tasks/AUD.md#eng-a38439a8)
AUD-T27, T34: kontrollierte Raumübergänge und bounded DSP-Tails.

---

### AUD-T28 · Acoustic bake revision

**Fixture / Ausführung:** Probe mit falschem Geometry/Material/SDK Hash, Cell Eviction und fehlende Bake-Daten.

**Abnahme:** Revision abgelehnt bzw. definierter Fallback; Bake-/Runtime-Leases konsistent.

- [ ] Fixture implementiert und Revision dokumentiert
- [ ] Test tatsächlich ausgeführt
- [ ] Trace/Log und Abnahme archiviert

↳ [ENG · P2 · AUD-08 · AUD-P08d · Steam Audio Acoustic Bake und versionierte Probe Cells evaluieren](../../engine/tasks/AUD.md#eng-67984852)
AUD-T28, T34: optionale Adoption erst nach Bake-/Runtime-/Licensing-Gate.

---

### AUD-T29 · Invalid audio asset

**Fixture / Ausführung:** Leere/truncated WAV/FLAC, große Dauer/Channels, invalid loop, über Budget, fehlende Referenzen.

**Abnahme:** Keine Partial Publish oder unkontrollierte Decoder Allocation; verständlicher Error.

- [ ] Fixture implementiert und Revision dokumentiert
- [ ] Test tatsächlich ausgeführt
- [ ] Trace/Log und Abnahme archiviert

↳ [ENG · P1 · AUD-04 · AUD-P05b · Bounded Audio Decoder und Offline-Cook-Rezepte entwickeln](../../engine/tasks/AUD.md#eng-b16f5a2b)
AUD-T29–30: kein Partial Publish, unterstützte Formate und Limits dokumentiert.

---

### AUD-T30 · Shared sound assets

**Fixture / Ausführung:** Mehrere Voices/Worlds mit gleicher Clip Revision, Reimport und Device Reopen.

**Abnahme:** Eine gemeinsame immutable Revision, alte Lease gültig bis Retire.

- [ ] Fixture implementiert und Revision dokumentiert
- [ ] Test tatsächlich ausgeführt
- [ ] Trace/Log und Abnahme archiviert

↳ [ENG · P1 · AUD-04 · AUD-P05c · Shared Audio-Clip-Cache und revisionssichere Leases anbinden](../../engine/tasks/AUD.md#eng-e78a0f0c)
AUD-T09, T15, T30, T31: keine veralteten Pointer, keine unnötigen Clipkopien.

---

### AUD-T32 · Mixer gain / clipping

**Fixture / Ausführung:** Analytische Summe, Bus Gain/Mute/Send, ungültige Graph-Zyklen, Peak/NaN und Limiter.

**Abnahme:** Gültiger endlicher Output, richtige Routing-/Gain-Policy, dokumentierter Limiter Delay.

- [ ] Fixture implementiert und Revision dokumentiert
- [ ] Test tatsächlich ausgeführt
- [ ] Trace/Log und Abnahme archiviert

↳ [ENG · P1 · AUD-05 · AUD-P05h · Hierarchische Audio Busse und typisierten DSP Graph entwickeln](../../engine/tasks/AUD.md#eng-71b80897)
AUD-T32, T34: korrekter Mix, bounded Graph und keine unerlaubten Callback-Allokationen.

---

### AUD-T33 · Audio settings roundtrip

**Fixture / Ausführung:** Alte Config laden, Master/Bus/Output/Mono/Device ändern, Save/Reopen und malformed reload.

**Abnahme:** Gültige persistierte Einstellungen tatsächlich konsumiert, Last Known Good erhalten.

- [ ] Fixture implementiert und Revision dokumentiert
- [ ] Test tatsächlich ausgeführt
- [ ] Trace/Log und Abnahme archiviert

↳ [NEM · P1 · AUD-05 · AUD-P05j · Audio Settings in GameSettings und bestehende Persistenz integrieren](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/AUD.md#nem-2632c508)
AUD-T33: gespeicherte Einstellungen wirken tatsächlich im Mixer; keine Audio-Settings im autoritativen Gameplay-Manifest.

---

### AUD-T34 · Real-time stress

**Fixture / Ausführung:** 4–128 physische Voices, bis 1024 logische, 0–16 Streams, 128/256/512 Blocks, Fault Injection und 1h/4h Soak.

**Abnahme:** P99/max/Jitter und Underruns protokolliert, bounded Arbeit und keine ungeplanten Callback Allocations im vereinbarten Profil.

- [ ] Fixture implementiert und Revision dokumentiert
- [ ] Test tatsächlich ausgeführt
- [ ] Trace/Log und Abnahme archiviert

↳ [ENG · P1 · AUD-11 · AUD-P01c · Audio Trace, Mixer-Metriken und blockbasierte Echtzeit-Diagnostics bereitstellen](../../engine/tasks/AUD.md#eng-d23fe0df)
AUD-T34, T36: keine Audio-Performance-Behauptung nur aus CTest-Zeit oder Queue Acceptance.

---

### AUD-T35 · Studio-to-Game roundtrip

**Fixture / Ausführung:** Import, Preview, Event/Surface/Bus/Emitter Edit, Undo, Save/Reopen, Cook und actual Game Consumer.

**Abnahme:** Identische Asset-/Event-Revision und tatsächliches Audio; native UI/Owner-Abnahme getrennt.

- [ ] Fixture implementiert und Revision dokumentiert
- [ ] Test tatsächlich ausgeführt
- [ ] Trace/Log und Abnahme archiviert

↳ [STU · P0 · AUD-12 · AUD-P10g · Audio Studio-to-Game-Roundtrip und native Owner-Abnahme durchführen](../tasks/AUD.md#stu-9c036666)
AUD-T35–36: kein grünes UI-/Hardware-Gate allein durch statische Workspace-Validierung.

---

### AUD-T36 · Full 6v6 audio acceptance

**Fixture / Ausführung:** 1/2/12 Spieler, reale Map-Piloten, Stereo/HRTF, Netzimpairment, schnelle States, Device-Matrix und Hörtests.

**Abnahme:** Vereinbarte Budgets, Event-/Surface-/Timeline-/Accessibility-/Fairness-Abnahme; kein automatisch freigegebener Voice Chat.

- [ ] Fixture implementiert und Revision dokumentiert
- [ ] Test tatsächlich ausgeführt
- [ ] Trace/Log und Abnahme archiviert

↳ [NEM · P0 · AUD-12 · AUD-P10f · Nemisis 6v6 Spatial-/Movement-Audio und Consumer-Abnahme durchführen](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/AUD.md#nem-253bc594)
AUD-T21–28, T33–36: tatsächliche Spielabnahme; 165 FPS nicht aus Audiobudget ableiten.

---

### 🏁 Acht Production Gates

**AUD-G01 · Offline / compatibility**

Vorhandene Synthese-/Cue-Tests, Null/Offline, Headless/SDK; exakte Pins und Backend-Flags.

- [ ] Nachweis vorhanden
- [ ] Abnahme dokumentiert

↳ [ENG · P0 · AUD-12 · AUD-P01d · Audio Engine Contract-, Device- und Real-time-Soak-Gates abnehmen](../../engine/tasks/AUD.md#eng-0ddfb433)
Production Gate: Offline Contracts, Device Functionality und Performance einzeln belegt; optionale HRTF nur bei tatsächlicher Abnahme.

**AUD-G02 · Device & lifecycle**

Separate --device Lane, physische Geräte/Formatwechsel, Fault Injection, Reopen/Shutdown.

- [ ] Nachweis vorhanden
- [ ] Abnahme dokumentiert

↳ [ENG · P0 · AUD-12 · AUD-P01d · Audio Engine Contract-, Device- und Real-time-Soak-Gates abnehmen](../../engine/tasks/AUD.md#eng-0ddfb433)
Production Gate: Offline Contracts, Device Functionality und Performance einzeln belegt; optionale HRTF nur bei tatsächlicher Abnahme.

**AUD-G03 · Event / timeline**

Local/Match parity, Replay, Counter corrections, Life/World/late events und sample scheduling.

- [ ] Nachweis vorhanden
- [ ] Abnahme dokumentiert

↳ [NEM · P1 · AUD-10 · AUD-P09e · Remote Audio Events in vorhandene NET-/GPL-Presentation-Verträge integrieren](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/AUD.md#nem-435c104c)
AUD-T12–16, T21: gemeinsame Timeline und keine doppelte Replication.

**AUD-G04 · Assets / mixer / real-time**

Decode, Cook, Cache, Voice budget, DSP, Queue, Streaming, 1h/4h Soak und Loopback.

- [ ] Nachweis vorhanden
- [ ] Abnahme dokumentiert

↳ [ENG · P0 · AUD-12 · AUD-P01d · Audio Engine Contract-, Device- und Real-time-Soak-Gates abnehmen](../../engine/tasks/AUD.md#eng-0ddfb433)
Production Gate: Offline Contracts, Device Functionality und Performance einzeln belegt; optionale HRTF nur bei tatsächlicher Abnahme.

**AUD-G05 · Spatial / acoustic**

Stereo math, Coordinate adapter, Hörtests, optionaler HRTF, Outdoor/Indoor/Connected Rooms, Nysa/Helion.

- [ ] Nachweis vorhanden
- [ ] Abnahme dokumentiert

↳ [NEM · P1 · AUD-08 · AUD-P08e · Nysa-/Helion-Raumabschnitt als Acoustic Consumer pilotieren](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/AUD.md#nem-8bade2f5)
AUD-T26–28, T36: tatsächlicher Map-Consumer; keine vollständige Map-Hörabnahme aus Fixture ableiten.

**AUD-G06 · Gameplay / network**

Surface/Footsteps, Movement/Action Loops, Remote-Relevance und NET impairment.

- [ ] Nachweis vorhanden
- [ ] Abnahme dokumentiert

↳ [NEM · P0 · AUD-12 · AUD-P10f · Nemisis 6v6 Spatial-/Movement-Audio und Consumer-Abnahme durchführen](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/AUD.md#nem-253bc594)
AUD-T21–28, T33–36: tatsächliche Spielabnahme; 165 FPS nicht aus Audiobudget ableiten.

**AUD-G07 · Studio-to-game**

Import/Event/Surface/World/Mixer Preview, Save/Reopen/Cook, tatsächlicher Runtime-Consumer; nativer Blocker separat.

- [ ] Nachweis vorhanden
- [ ] Abnahme dokumentiert

↳ [STU · P0 · AUD-12 · AUD-P10g · Audio Studio-to-Game-Roundtrip und native Owner-Abnahme durchführen](../tasks/AUD.md#stu-9c036666)
AUD-T35–36: kein grünes UI-/Hardware-Gate allein durch statische Workspace-Validierung.

**AUD-G08 · Production & owner**

6v6, Hardware, Accessibility/Fairness, echte Hör- und Owner-Abnahme, dokumentierte Budgets; Voice Chat optional.

- [ ] Nachweis vorhanden
- [ ] Abnahme dokumentiert

↳ [STU · P0 · AUD-12 · AUD-P10g · Audio Studio-to-Game-Roundtrip und native Owner-Abnahme durchführen](../tasks/AUD.md#stu-9c036666)
AUD-T35–36: kein grünes UI-/Hardware-Gate allein durch statische Workspace-Validierung.

### Quellen & Keywords (AUD)

[`tools/world_editor/CMakeLists.txt`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/CMakeLists.txt) · [`game/src/audio/GameAudio.cpp`](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/audio/GameAudio.cpp) · [`game/include/nemisis/audio/GameAudio.hpp`](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/include/nemisis/audio/GameAudio.hpp) · [`engine/include/novacore/platform/AudioOutput.hpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/include/novacore/platform/AudioOutput.hpp) · [miniaudio Manual](https://miniaud.io/docs/manual/) · [Steam Audio C API](https://valvesoftware.github.io/steam-audio/doc/capi/) · [`tests/game_audio_tests.cpp`](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/tests/game_audio_tests.cpp)

Keywords: AUD, Audio Engine, Events, Sample Clock, Voice Lifetime, Surface Audio, Spatialization, HRTF, Acoustics, Mixer, Studio.

---

<a name="kapitel-19"></a>

## 🧪 STU · QA, Regressionen und Production Gates · Novacore Studio

**36 neue geplante Tests, nicht ausgeführt.** STU-T01–36 sind Planungs-IDs. Native CI, Headless, Software-Vulkan, physische GPU und Owner-Abnahme bleiben getrennt.

- **Neue Regressionstests** · 36
- **Neue Production Gates** · 8
- **Neu ausgeführte Studio-/Hardware-Tests** · 0

### 📌 Vorhandene Evidenz

[Native CI 04.12.2026](https://github.com/YoungJibbit95/Nemisis/actions/runs/47352905858/job/145109749214): sechs vorherige Schritte erfolgreich, Construction **x11 not available** vor Readiness, Workspace nicht erreicht. [Headless Engine 22/22](https://github.com/YoungJibbit95/Novacore-Engine/actions/runs/47498348281) und [Game 59/59 Ubuntu/Windows](https://github.com/YoungJibbit95/Nemisis/actions/runs/47352905805) sind historische Nachweise, nicht neu ausgeführt. Optionale ImGui UI-/pose-tests nur bei entsprechendem Build; keine Behauptung, diese seien in Headless-Läufen enthalten.

- **CPU contracts** · novacore_world_editor_cpu/help/input/assets; optional studio_ui, --pose-test
- **Smoke** · --studio-smoke / --vulkan-smoke, real backend und matching submitted extent
- **Full** · CPU + AuthoredWorld KCC + Game Vulkan
- **Native** · Linux X11/Xvfb + lavapipe: automatisierte Interaction Suites
- **Physical / Owner** · Windows/Linux, echte GPU/Device/HiDPI und Designer-/Walking-Abnahme offen

### Regressionstest-Matrix

| Test-ID | Szenario | Abnahmekriterium |
| --- | --- | --- |
| STU-T01 | Native SDL Startup | Original CI-Umgebung und lokales natives Fenster mit dokumentiertem Driver; verfügbare Window und Backend nachweisen. |
| STU-T02 | Native Vulkan Startup | Echter vulkan-world Backend, swapchain, extent, mindestens 3 submissions, actual UI/scene draws, keine pipeline failures. |
| STU-T03 | Xvfb Lifecycle | Alle acht Native Suites isoliert starten; DISPLAY/Xauthority/SDL driver/ICD, Exit/Timeout und report.json vollständig. |
| STU-T04 | Engine-/Game-Pin-Mismatch | Main und exakten Game/UI-Pin vergleichen; schema-/build mismatch sichtbar, keine stille Substitution. |
| STU-T05 | World Schema Compatibility | Schema 1–3 und Main Schema 4 in unterstütztem Consumer, save/reopen/check-map/Collision; unsupported ablehnen. |
| STU-T06 | Multi-Document Dirty State | Map clean/Grip dirty, mehrere dirty Docs, Close/Open/Projectwechsel und catalog reload; Save/Discard/Cancel explizit. |
| STU-T07 | External Source Change | Nach Laden Source extern ändern, Save verweigert ohne explizite Konfliktauflösung; Save Copy erhält beide Revisionen. |
| STU-T08 | Safe Save Failure | Read-only, write/rename fault, unerreichbarer Pfad; alte gültige Datei und Working Revision bleiben erhalten. |
| STU-T09 | Document Recovery | Separaten Autosave-Kandidaten nach unterbrochenem Prozess identifizieren, validieren und ausdrücklich wiederherstellen. |
| STU-T10 | Transaction Undo/Redo | Room batch, multi-property, slider/gizmo/graph; exakt ein Edit und korrektes rollback/redo samt IDs und schema. |
| STU-T11 | History Memory Budget | Große Payloads und 128 kleine Edits, Budgetgrenze und redo branch; kein stiller Teilcommit. |
| STU-T12 | Multi-Object Editing | Kompatible gemeinsame Felder, Mixed Value und stable ordered selection; invalide Kombination atomar abweisen. |
| STU-T13 | Invalid Property Value | NaN/Inf, trailing chars, out of range, stale field/asset/schema; Draft erhalten, kein invalid commit. |
| STU-T14 | Workspace Isolation | World Save in Content/Diagnostics blockieren, dirty state erhalten, gesture und preview jobs bei Switch absichern. |
| STU-T15 | Input Focus Loss | Focus/Alt-Tab, Popup, Escape, held mouse/keys, relative capture; Gesture kontrolliert beenden. |
| STU-T16 | Input Queue Overflow | 2048er Overflow mit motion/text/release, no mutation, input resync und fresh gesture; keine unkontrollierte Session-Aufgabe. |
| STU-T17 | Dock Resize | Umzug/Resize zwischen Frames; Picking nur gegen tatsächlich gezeigte Region/Camera revision, kein stale hit. |
| STU-T18 | HiDPI / Monitor Change | 100/125/150/200% DPI, 960×540 bis 4K/ultrawide, echte Auswahl, Font, clipping und physische Monitorwechsel. |
| STU-T19 | Layout Migration | Persönliche .ini laden, fehlende Panels und schema migration/reset; Document bytes unverändert. |
| STU-T20 | UI Geometry Limits | 1 Mio/3 Mio/10k Grenzen, invalid index, NaN, callback, unknown texture und fractional scissor; sichere Ablehnung. |
| STU-T21 | UI Texture Upload | Cold vs. warm texture upload, actual queue wait und descriptor budget; warm editing ohne ungeplanten globalen wait. |
| STU-T22 | Preview Cancellation | A→B→A, cancel, close und project change; altes Job Result wird nicht veröffentlicht. |
| STU-T23 | Preview Reimport | Gleiche Asset ID mit neuer ContentRevision; neue Preview, gültiger last-known-good state bei Fehler. |
| STU-T24 | Preview Resource Lifetime | Repeated open/suspend/resume/close, resize, offscreen and GPU fence completion; keine premature frees. |
| STU-T25 | Asset Browser Scaling | 171/1k/10k/20k Records, filter/cache/clipper, thumbnail budgets, dependency view und warm resource update messen. |
| STU-T26 | Rig Profile Roundtrip | Grip/Socket/clip/offset ändern, save/reopen, tatsächliches Nemisis Item/Rig auf identischer revision vergleichen. |
| STU-T27 | Pose Editing | Working pose vs. persistent asset unterscheiden; cancel/bind reset/imported bytes erhalten; CPU/GPU pose parity. |
| STU-T28 | Animation Graph | Typed graph, invalid edge/cycle nach fachlichem Vertrag, compile, save/reopen und ANM runtime actual output. |
| STU-T29 | Material Instance | Persistente PBR-Parameter und Asset References im echten Shader und Nemisis Consumer; kein preview-only Wert als gespeichert. |
| STU-T30 | Shader Compile Failure | Invalid source/ports/bindings/variant pressure; keine ungültige Pipeline publizieren, letzte gültige weiterhin rendern. |
| STU-T31 | Gameplay Authoring | Character/Ability Component dependencies prüfen, gemeinsamer Motor/GPL simulation, Save/Reopen und Server-Manifest. |
| STU-T32 | UI Document Preview | RML/RCSS und tatsächliche Action/Settings-Bindings mit RmlUi, focus/input/resolution/reduced-motion; game roundtrip. |
| STU-T33 | Audio Event Authoring | Sound/Surface/Bus/Spatial Profile in gemeinsamer AUD Runtime, actual event und device/preview roundtrip. |
| STU-T34 | Playtest Process Lifecycle | Saved/preview snapshot, invalid manifest, stop/exit/detach, failure/timeout und ownership/cleanup prüfen. |
| STU-T35 | Multiplayer Playtest | Lokale Host + zwei Clients, isolierte paths/ports, manifest identity, join/cancel/reconnect und teardown mit NET/SRV. |
| STU-T36 | Studio Production Soak | Wiederholte Projekt/Workspace/Previewwechsel, native UI/Hardware/Owner, memory/resource/process stability und source hashes. |

---

### STU-G01 · Native Startup & Compatibility

**Tests:** STU-T01–05. Exakte Pins, 8/8 native Schritte, real SDL/Vulkan; physische Gates separat.

- [ ] Exakte Revision, Fixture und Testumgebung festgehalten
- [ ] Vorgesehene Prüfungen tatsächlich ausgeführt und Resultate archiviert
- [ ] Fehler-/Skip-/Capability-Grenzen separat dokumentiert
- [ ] Consumer- beziehungsweise Owner-Abnahme nachgewiesen

↳ [STU · P0 · STU-00 · STU-P01b · SDL-/X11-Startup-Abbruch des nativen Construction-Gates diagnostizieren](../tasks/STU.md#stu-a1b082a7)
STU-T01–03: reproduzierbarer grüner vollständiger Native-Lauf; kein Beweis eines Wall-/Room-Algorithmusfehlers aus dem bisherigen Abbruch.

↳ [STU · P0 · STU-00 · STU-P01c · Studio Capability- und Revisions-Preflight vor Authoring ergänzen](../tasks/STU.md#stu-1d0b022a)
STU-T04–05: inkompatibler Consumer sichtbar abgelehnt; kein automatischer Repin.

↳ [STU · P1 · Launcher, Focus und Workspace-Wechsel regressionsprüfen](../tasks/BASE.md#stu-fbce8b99)
Native CI 04.12.: sechs vorherige Schritte bestanden, Construction x11 not available vor Readiness, Workspace nicht erreicht. Fehler isolieren und alle acht Suites ohne Null-Fallback ausführen.

↳ [STU · P0 · #128 Mesh-Box-Kollision am Kandidaten prüfen](../tasks/BASE.md#stu-a7d8fd76)
Engine Main Schema 4 vs. gepinnter Game Schema 3 sichtbar prüfen; Preview Inspector allein gilt nicht als KCC-Nachweis.

---

### STU-G02 · Document Reliability

**Tests:** STU-T06–13. Map/Grip Dirty, source conflict, recovery, bounded history, transactions ohne Teilcommit.

- [ ] Exakte Revision, Fixture und Testumgebung festgehalten
- [ ] Vorgesehene Prüfungen tatsächlich ausgeführt und Resultate archiviert
- [ ] Fehler-/Skip-/Capability-Grenzen separat dokumentiert
- [ ] Consumer- beziehungsweise Owner-Abnahme nachgewiesen

↳ [STU · P0 · STU-01 · STU-P02a · Projektweiten Dirty State für Map, Grip und weitere Dokumente absichern](../tasks/STU.md#stu-5174cdbe)
STU-T06, T08–09, T26–27: Dirty Grip bleibt erhalten bis bestätigtem Save/Discard; Source-Konflikt über WLD-10.

↳ [STU · P0 · STU-01 · STU-P02b · Native Dialog Requests und Cancellation an Document-Lifetime binden](../tasks/STU.md#stu-14473a58)
STU-T06–09, T15: nur aktuelle autorisierte Dialogantwort ändert Dokument oder Zielpfad.

↳ [STU · P1 · STU-02 · STU-P02e · Gemeinsamen EditorDocumentManager und stabile Document-Identitäten bereitstellen](../tasks/STU.md#stu-dc5f94ce)
STU-T06, T10, T14, T26–27: gemeinsames Dokument, mehrere Views, keine unabhängigen widersprüchlichen Kopien.

↳ [STU · P1 · STU-02 · STU-P02f · Typisierte Editor Commands und generische Transaktionen entwickeln](../tasks/STU.md#stu-cbb189ab)
STU-T07–13, T27–31: transaktionale Änderungen, vollständiges Rollback; bestehende World History bleibt kompatibel.

↳ [STU · P0 · WLD-10 · WLD-P03d · Byte-bounded Editor History, sichere Source Revision und Recovery ergänzen](../tasks/WLD.md#stu-1b36d65b)
Kanonischer Save-/History-/Recovery-Owner; byte budget, external SourceRevision und SaveConflict auch für Grip/weitere Document Types als gemeinsamer Service.

↳ [STU · P1 · World: geordnete Multi-Selection mit Gruppen-Undo](../tasks/BASE.md#stu-abaf3bf8)
Geordnete Multi-Selection über gemeinsame EditorTransaction; Mixed Values und compatible property schema, atomarer Undo/Cancel bei ungültiger Teiloperation.

---

### STU-G03 · Native UI & Input

**Tests:** STU-T14–19. Fokus, Overflow, Docking, DPI, layout, echte Pointer/Keyboard/Gesture-Interaktion.

- [ ] Exakte Revision, Fixture und Testumgebung festgehalten
- [ ] Vorgesehene Prüfungen tatsächlich ausgeführt und Resultate archiviert
- [ ] Fehler-/Skip-/Capability-Grenzen separat dokumentiert
- [ ] Consumer- beziehungsweise Owner-Abnahme nachgewiesen

↳ [STU · P0 · STU-01 · STU-P03a · Input Queue Overflow und Gesture Recovery sicher behandeln](../tasks/STU.md#stu-7ed621df)
STU-T14–16: keine ungewollte Mutation, kein stuck capture, geeigneter Recovery statt Session-Abbruch.

↳ [STU · P1 · STU-03 · STU-P03c · Studio Component Library und konsistente Design Tokens auf ImGui aufbauen](../tasks/STU.md#stu-3e298029)
STU-T13–19, T25: konsistente bedienbare Komponenten, keine Mock Controls als Runtime Feature.

↳ [STU · P1 · STU-03 · STU-P03e · Versionierte persönliche Docking- und Layout-Profile entwickeln](../tasks/STU.md#stu-71acc880)
STU-T17–19: persönliche Layouts bleiben nutzbar und ändern keinen Gameplay-Fingerprint.

↳ [STU · P1 · STU-03 · STU-P03f · DPI-, Font- und Coordinate-Contracts für Studio absichern](../tasks/STU.md#stu-826499dc)
STU-T17–19: lesbarer, korrekt bedienbarer Editor; numerische Scissor-Tests ersetzen kein HiDPI-Hardware-Gate.

↳ [STU · P0 · Native Owner-/HiDPI-Abnahme durchführen](../tasks/BASE.md#stu-01348655)
Physisches Owner-/HiDPI-Gate 960×540 bis 4K, 100/125/150/200%, Fokus, Drag, Dock, Font und tatsächliches Picking; historische native Software-Vulkan-Evidenz getrennt.

↳ [STU · P1 · Launcher, Focus und Workspace-Wechsel regressionsprüfen](../tasks/BASE.md#stu-fbce8b99)
Native CI 04.12.: sechs vorherige Schritte bestanden, Construction x11 not available vor Readiness, Workspace nicht erreicht. Fehler isolieren und alle acht Suites ohne Null-Fallback ausführen.

---

### STU-G04 · Renderer, Preview & Content

**Tests:** STU-T20–25. Geometry/texture validation, async upload, cancellation, correct revisions und memory/fence lifecycle.

- [ ] Exakte Revision, Fixture und Testumgebung festgehalten
- [ ] Vorgesehene Prüfungen tatsächlich ausgeführt und Resultate archiviert
- [ ] Fehler-/Skip-/Capability-Grenzen separat dokumentiert
- [ ] Consumer- beziehungsweise Owner-Abnahme nachgewiesen

↳ [ENG · P1 · STU-03 · STU-P03g · UI Texture Handles und Draw-Packet-Budgets für echte Preview-Ressourcen erweitern](../../engine/tasks/STU.md#eng-ed2e9def)
STU-T20–21, T24, T32: gemeinsame UI API ohne Vulkan-Typen in Studio/Game.

↳ [ENG · P1 · STU-03 · STU-P04a · Vulkan UI-Texturen an gemeinsamen RND Upload Scheduler anbinden](../../engine/tasks/STU.md#eng-aab411d4)
STU-T21, T24: kein ungeplanter QueueWaitIdle im vereinbarten Warm Path; RND bleibt GPU-Owner.

↳ [ENG · P1 · STU-04 · STU-P04b · Backendneutrale Offscreen Preview Render Targets als RND-Consumer bereitstellen](../../engine/tasks/STU.md#eng-04ea9a16)
STU-T20–24, T32: ein echter unabhängiger Preview Target ohne eigenen Vulkan-Renderer.

↳ [STU · P1 · STU-04 · STU-P04c · Cancellable Preview Request Service über AST und CORE aufbauen](../tasks/STU.md#stu-30e0c0f1)
STU-T22–24: UI bleibt bedienbar, stale Results ersetzen nie die gültige Preview.

↳ [STU · P1 · STU-04 · STU-P04d · Preview-Session- und Asset-Revision-Lifetime vereinheitlichen](../tasks/STU.md#stu-1732e40b)
STU-T22–24, T27: richtige Revision, keine verwaisten Handles oder unerwarteten Working-State-Verluste.

↳ [STU · P1 · STU-05 · STU-P04h · WorldMeshResources auf revisionsbasierte Dirty- und Dependency-Deltas umstellen](../tasks/STU.md#stu-bb7db904)
STU-T22–25: gültige Resource Counts und messbarer Warm-Path ohne redundanten Import.

↳ [STU · P1 · STU-05 · STU-P04i · Content Manager Actions und Asset-Status an AST-Workflow anbinden](../tasks/STU.md#stu-a7ac7e28)
STU-T22–25, T36: Status ist echte Asset-Revision und tatsächliches Job-Ergebnis.

↳ [STU · P1 · AST-09 · Content Import Wizard und transaktionalen Reimport integrieren](../tasks/AST.md#stu-c12af618)
Import Wizard nutzt gemeinsamen Preview Request/CORE Job Scope und typed Document Commit; stale/cancel result nicht veröffentlichen.

↳ [STU · P1 · AST-09 · Asset Inspector, Dependency Viewer und Thumbnail-Cache ausbauen](../tasks/AST.md#stu-7e7de28b)
Vorhandener Asset Inspector/Thumbnail Cache verwendet STU Component Library, echte Job-/Revision-/Dependency-Status und bounded cache; filter/clipper erhalten.

---

### STU-G05 · World & Character

**Tests:** STU-T05,10–13,26–27,31. Frontier/Nysa working copies und Character/First Person gegen tatsächliche Runtime; vorhandene WLD/ANM/MOV/GPL-Gates.

- [ ] Exakte Revision, Fixture und Testumgebung festgehalten
- [ ] Vorgesehene Prüfungen tatsächlich ausgeführt und Resultate archiviert
- [ ] Fehler-/Skip-/Capability-Grenzen separat dokumentiert
- [ ] Consumer- beziehungsweise Owner-Abnahme nachgewiesen

↳ [STU · P1 · STU-06 · STU-P05a · Gemeinsamen World-/Content-Authoring-Workflow als integrierten Slice abnehmen](../tasks/STU.md#stu-927c54c5)
STU-T05, T10–13, T24, T36 und WLD-Gates: ein durchgängiger Workflow; eigentliche WLD-Funktion bleibt im Fachteam.

↳ [STU · P1 · STU-07 · STU-P06a · Character-Archetype-Assembly als gemeinsames Document und Editor Workflow integrieren](../tasks/STU.md#stu-4395fa67)
STU-T26, T31, T36: echtes zusammengesetztes Character-Archetype-Asset; kein zweiter Character Motor.

↳ [STU · P1 · STU-07 · STU-P06b · First-/Third-Person Preview-Perspektiven auf gemeinsamen Rig- und Camera-Vertrag anbinden](../tasks/STU.md#stu-46c2d39c)
STU-T26–27, T36: tatsächlicher Studio-to-Nemisis-Rig-Roundtrip, keine Mock-Pose.

↳ [STU · P1 · STU-07 · STU-P06c · Character Preview auf gemeinsame GPU-Palette und CPU-Referenz integrieren](../tasks/STU.md#stu-3b66a4d5)
STU-T24, T27–28, T36: echter gemeinsamer Skinning Consumer, CPU-Referenz bleibt erhalten.

↳ [STU · P0 · WLD-12 · WLD-P10c · World Studio-to-Game-to-Server Roundtrip und Owner-Abnahme durchführen](../tasks/WLD.md#stu-f389b34c)
WLD World Roundtrip: Native Construction aktuell Startup x11 not available; sechs vorherige Schritte bestanden, Workspace nicht erreicht. Kein Construction-Algorithmusfehler belegt.

↳ [STU · P1 · ANM-12 · ANM-P10h · Studio-to-Game Rig-/Animation-Authoring-Acceptance durchführen](../tasks/ANM.md#stu-e47c85dd)
Studio-to-Game Rig-/Animation-Owner-Gate mit First-/Third-Person Perspektive, Grip Save/Reopen und actual consumer pose; native CI Startup separat.

↳ [STU · P1 · MOV-10 · MOV-P10a · Movement Inspector und Character Controller Profile Designer integrieren](../tasks/MOV.md#stu-8dd68d5a)
Character Controller Profile Designer nutzt gemeinsames Character Document und required/exclusive component constraints; echte MOV Motor-/Replay-Parität.

↳ [STU · P1 · GPL-12 · GPL-P10f · Studio-to-Game-to-Server Gameplay Roundtrip abnehmen](../tasks/GPL.md#stu-500f11ea)
GPL Studio-to-Game-to-Server Gate bleibt kanonisch; gemeinsamer Document/Playtest/Manifest-Vertrag und tatsächliche Consumer-Evidenz in STU-G05/06.

---

### STU-G06 · Graph / Material / UI / Audio

**Tests:** STU-T28–33. Je freigegebenem Typ Save/Reopen/Cook/Actual Consumer; optionale Research-Kandidaten nicht als fertig behandeln.

- [ ] Exakte Revision, Fixture und Testumgebung festgehalten
- [ ] Vorgesehene Prüfungen tatsächlich ausgeführt und Resultate archiviert
- [ ] Fehler-/Skip-/Capability-Grenzen separat dokumentiert
- [ ] Consumer- beziehungsweise Owner-Abnahme nachgewiesen

↳ [STU · P1 · STU-08 · STU-P07a · Wiederverwendbaren typisierten Studio Graph Canvas entwickeln](../tasks/STU.md#stu-c3d984be)
STU-T28–31, T36: UI ist Authoring und Debugging, keine zweite Graph Runtime.

↳ [STU · P1 · STU-08 · STU-P07b · Gemeinsame Timeline- und Track-Editor-Komponenten entwickeln](../tasks/STU.md#stu-890f43f9)
STU-T10, T27–28: echte persistente Timeline über ANM-Schema; kein direkter Source-Clip-Overwrite.

↳ [STU · P1 · STU-09 · STU-P08a · Persistenten parameterbasierten Material-Instance-Editor integrieren](../tasks/STU.md#stu-ecd7e21b)
STU-T29, T36: gültiger persistenter Parameter erreicht tatsächlichen Shader; RND/AST besitzen Fachsystem.

↳ [NEM · P1 · STU-09 · STU-P08d · Einen realen Nemisis-Screen über vorhandenen RmlUi-Consumer migrieren](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/STU.md#nem-e9266f5d)
STU-T32: tatsächlicher Game-Screen konsumiert gültige UI-Daten; historische Gallery-Werte kein Produktionsnachweis.

↳ [STU · P2 · STU-09 · STU-P08e · UI Document Preview und typed RML/RCSS Authoring als Game-Consumer entwickeln](../tasks/STU.md#stu-706e3e52)
STU-T32, T36: ein reales UI-Dokument in Studio und Game, getrennte UI Frameworks.

↳ [STU · P1 · ANM-10 · ANM-P10d · Animation Graph, Blend Space und Retarget Preview in bestehenden Views integrieren](../tasks/ANM.md#stu-2dd18a4b)
ANM Graph/Blend Space benutzt gemeinsamen typisierten GraphCanvas; fachliche Compilation/Evaluation bleibt ANM, actual node diagnostics.

↳ [STU · P1 · GPL-10 · GPL-P10b · Ability Designer mit Conditions, Timing und Action Diagnostics integrieren](../tasks/GPL.md#stu-ca8f764d)
Ability Designer nutzt gemeinsame GraphCanvas UI nur für freigegebene GPL Operations; actual request/condition/commit/reject Event-Trace.

↳ [STU · P1 · AUD-11 · AUD-P10b · Sound Event Designer und Surface-/Action-Mapping authoren](../tasks/AUD.md#stu-0c25fcd6)
Sound Event/Surface/Action Authoring über gemeinsamen Document/Property/Graph UI-Vertrag und tatsächliche AUD evaluation; imported samples immutable.

↳ [STU · P0 · AUD-12 · AUD-P10g · Audio Studio-to-Game-Roundtrip und native Owner-Abnahme durchführen](../tasks/AUD.md#stu-9c036666)
AUD Studio-to-Game Roundtrip als kanonisches Domain-Gate; shared Documents/Playtest und separate physische Hör-/Owner-Evidenz im STU-G06/G08.

---

### STU-G07 · Project, Laboratories & Playtests

**Tests:** STU-T34–35. Exakte Sessions, safe preview snapshot, source protection, local host/2 clients, trace namespaces.

- [ ] Exakte Revision, Fixture und Testumgebung festgehalten
- [ ] Vorgesehene Prüfungen tatsächlich ausgeführt und Resultate archiviert
- [ ] Fehler-/Skip-/Capability-Grenzen separat dokumentiert
- [ ] Consumer- beziehungsweise Owner-Abnahme nachgewiesen

↳ [STU · P0 · STU-01 · STU-P02c · Expliziten Stop-/Detach- und Exit-Vertrag für externe Playtests entwickeln](../tasks/STU.md#stu-805d50cc)
STU-T34: nachvollziehbarer Prozesszustand, kein unbeabsichtigter orphaned Prozess; bewusstes Detach bleibt erlaubt.

↳ [NEM · P0 · STU-11 · STU-P02g · Game Playtest Admission mit Build-/World-/Manifest-Handshake absichern](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/STU.md#nem-9704e6a4)
STU-T04–05, T34–35: Start einer gültigen Datei allein reicht nicht; echte geladene Revision wird belegt.

↳ [STU · P1 · STU-11 · STU-P10a · Versionierte Playtest Sessions und Preview-Snapshot Consumer organisieren](../tasks/STU.md#stu-aea6faca)
STU-T05, T34–36: externer stabiler Playtest vor allgemeinem Embedded PIE.

↳ [NEM · P1 · STU-11 · STU-P09c · Mehrprozess-Playtest mit isolierten Profiles und echten Match-Identitäten bereitstellen](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/STU.md#nem-9e4fa61b)
STU-T34–35: echte Prozessgruppen und gemeinsame Manifest-Identitäten, keine zweite Netzwerkruntime.

↳ [STU · P1 · STU-10 · STU-P09a · Workspace-unabhängigen Diagnostics Capture und Source-Identität integrieren](../tasks/STU.md#stu-fc29c453)
STU-T25, T36: echte vergleichbare traces mit Source Identity, keine Mock-Metriken.

↳ [STU · P1 · STU-10 · STU-P09b · Gemeinsamen Laboratory Fixture Runner und Trace-Navigation integrieren](../tasks/STU.md#stu-a2d46810)
STU-T31, T35–36: gemeinsame Laboratory Infrastruktur, Fachsimulationen bleiben kanonisch.

↳ [STU · P1 · STU-11 · STU-P10c · Statisch registrierte Editor Extensions für Projekt- und Fachadapter entwickeln](../tasks/STU.md#stu-38610f2a)
STU-T04–05, T14, T36: Projektadapter modular, bestehende Source- und Consumer-Semantik erhalten.

↳ [STU · P1 · STU-11 · STU-P10d · Agent-freundliche CLI- und Validation-Schnittstellen aus gemeinsamen Services bereitstellen](../tasks/STU.md#stu-7f6e914f)
STU-T04, T07–08, T28–35: identische Validierung in CLI/UI, keine automatische Nexus- oder Git-Schreibaktion.

↳ [STU · P1 · SRV-11 · SRV-P09c · Server Inspector und Local Host Launcher in Diagnostics integrieren](../tasks/SRV.md#stu-56530bf8)
Local Host Launcher als Studio PlaytestSession mit kontrollierter ProcessGroup, Build/World/Manifest, isolate user profiles/ports und Exit Reason.

---

### STU-G08 · Production & Owner

**Tests:** STU-T36. Physical Windows/Linux, DPI/interaction, profile/memory/soak, manuelle Designer-Workflows und freigegebener Umfang.

- [ ] Exakte Revision, Fixture und Testumgebung festgehalten
- [ ] Vorgesehene Prüfungen tatsächlich ausgeführt und Resultate archiviert
- [ ] Fehler-/Skip-/Capability-Grenzen separat dokumentiert
- [ ] Consumer- beziehungsweise Owner-Abnahme nachgewiesen

↳ [STU · P0 · STU-12 · STU-P10e · Gemeinsame Studio Production Acceptance über tatsächliche Workflows durchführen](../tasks/STU.md#stu-6b57d20b)
STU-T01–36: Nachweise für tatsächlich freigegebenen Umfang; optionale Shader Graph/Multi-Viewport/Embedded PIE nicht automatisch Release-Pflicht.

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

### ⚡ Benchmark- und Soak-Matrix

- **World Objects** · 17, 100, 1.000, 10.000, 50.000 synthetisch
- **Asset Catalog** · 171, 1.000, 10.000, 20.000
- **Graph nodes** · 50, 250, 1.000, 5.000 synthetisch
- **Views** · 1, 2, 4 (spätere Evaluation)
- **Resolution / DPI** · 960×540 bis 4K und Ultrawide, 100/125/150/200 Prozent
- **Lifecycle** · Cold/warm, cancel/reimport, resize/minimize, workspace/project switch, close/stop/detach
- **Hardware** · Windows/Linux, definierte CPU/GPU/Driver/Display; physische Owner-Abnahme getrennt

Vorgeschlagene Zielbudgets: interaktives Studio zunächst 60 FPS; UI Build + Conversion CPU P99 ≤1,0 ms; unveränderte World Resource Update P99 ≤0,25 ms; Import außerhalb UI Hot Path; kein ungeplanter blocking GPU upload im vereinbarten Warm Path; null ungültige publizierte Document Revisionen; begrenzte History/Preview memory. Noch keine Messung. 165 FPS Game = 6,06 ms; keine Übertragung historischer Gallery-Werte auf Studio/Spiel. Capture CPU/GPU/critical path, startup/cold/warm, input latency, resource memory, queue waits, source hashes und soak.

### 🔗 Quellen und Keywords · STU

Fachanalyse 06.12.2026 · Engine `b1d639714f68d0d472e1cf8e9c56786522a390ef` · Game `2abcee7e51987c221c7bb60c9b6f2874d54ce116` · beide Game/UI-Pins `4957f2de14a10a8a49c74bc18d77e3904e5375bf`. Dokumentation 07.12.2026.

[`tools/world_editor/CMakeLists.txt`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/CMakeLists.txt) · [`tools/world_editor/app/EditorApplication.cpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/app/EditorApplication.cpp) · [`tools/world_editor/document/EditorSession.hpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/document/EditorSession.hpp) · [`tools/world_editor/document/WorldFile.cpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/document/WorldFile.cpp) · [`tools/world_editor/ui/studio/StudioUi.cpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/ui/studio/StudioUi.cpp) · [`tools/world_editor/ui/studio/StudioDrawData.cpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/ui/studio/StudioDrawData.cpp) · [`tools/world_editor/ui/studio/ImGui.cmake`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/ui/studio/ImGui.cmake) · [`tools/world_editor/workspaces/StudioWorkspace.hpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/workspaces/StudioWorkspace.hpp) · [`tools/studio/Run-StudioValidation.py`](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/tools/studio/Run-StudioValidation.py) · [`docs/NOVACORE_STUDIO_LAUNCHER.md`](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/docs/NOVACORE_STUDIO_LAUNCHER.md) · [`docs/ui/UI_ROADMAP.md`](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/docs/ui/UI_ROADMAP.md) · [Native CI](https://github.com/YoungJibbit95/Nemisis/actions/runs/47352905858/job/145109749214)

Keywords: STU, Studio, Editor, Document, Transactions, ImGui, Preview, RmlUi, Runtime Roundtrip, Native QA.
