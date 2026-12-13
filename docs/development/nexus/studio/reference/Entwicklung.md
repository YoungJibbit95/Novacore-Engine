# 🛠️ NovaCore Studio · Development

[Gemeinsame Integration](../../README.md) · [NovaCore Engine](../../engine/README.md) · [Nemisis](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/README.md) · [NovaCore Studio](../README.md)

Nexus-Export vom 12. Dezember 2026 · [Aktueller Abgleich](../../README.md)

Datierte Messwerte und Fortschrittsanzeigen gelten für den jeweiligen Quellstand. Die verlinkten Aufgaben enthalten die Voraussetzungen und Abnahmekriterien.

<!-- Nexus note 598181b7-c312-5dc0-8f38-5ef6a4801f1e · 2026-12-07T09:36:04.950Z -->

- [📊 Development · Fortschritt](#kapitel-1)
- [🎛️ Native Shell & UX](#kapitel-2)
- [🗺️ World & Content Browser](#kapitel-3)
- [🦴 Character, Rigging & Animation](#kapitel-4)
- [💡 Materials & weitere Authoring-Views](#kapitel-5)
- [🎨 Renderer-Authoring & Diagnostics · RND-Plan](#kapitel-6)
- [📦 Content Technology · AST-Plan](#kapitel-7)
- [🗂️ Arbeitsstand & Review](#kapitel-8)
- [📌 Projektkontext & Navigation](#kapitel-9)
- [🧱 PHY · Collision Authoring & Character Physics](#kapitel-10)
- [🎮 Fachanalyse 04 · Movement Designer im nativen Studio](#kapitel-11)
- [📚 Quellen & Belege](#kapitel-12)
- [🌐 NET · Networking & Hit Registration — Deep Dive 05](#kapitel-13)
- [🖥️ Bereich 06 · SRV — Dedicated Server Technology](#kapitel-14)
- [🦴 Bereich 07 · ANM — Advanced Animation & Rigging Technology](#kapitel-15)
- [🎮 Bereich 08 · Advanced Gameplay Framework](#kapitel-16)
- [🛠️ GPL · Gameplay Designer im vorhandenen Studio](#kapitel-17)
- [🧩 Native GPL-Arbeitspakete](#kapitel-18)
- [🧩 Fachanalyse 09 · Core Engine & ECS Technology](#kapitel-19)
- [🗺️ WLD · World & Level Technology – Development](#kapitel-20)
- [🎧 AUD · Development · Advanced Audio Engine](#kapitel-21)
- [🛠️ Fachanalyse 12 · Novacore Studio](#kapitel-22)

> **🛠️ Fachanalyse 12 · STU ergänzt**
>
> 12/14 Fachbereiche analysiert und dokumentiert; kein Engine-Fertigstellungsgrad. Neuer STU-Abschnitt weiter unten. 45 neue native Tasks offen. Frühere Fachwidgets bleiben historische Momentaufnahmen.

> **🎧 Fachanalyse 11 · AUD ergänzt**
>
> 11/14 Fachbereiche analysiert und dokumentiert; kein Engine-Fertigstellungsgrad. Neuer AUD-Abschnitt weiter unten. 52 neue native Tasks offen; frühere Fachwidgets bleiben historische Momentaufnahmen.

> **🗺️ Fachanalyse 10 · WLD ergänzt**
>
> 10/14 Fachbereiche analysiert und dokumentiert; kein Engine-Fertigstellungsgrad. WLD-Abschnitt in dieser Note weiter unten. Alle neuen Tasks offen; frühere Fachwidgets bleiben historische Momentaufnahmen.

**Native Werkzeuge für Worlds, Content, Charaktere und Animation** · Stand **5. Dezember 2026**

- **Native Shell-Workspaces** · 5
- **Weitere Referenz-Workspaces** · 5
- **Owner-Ideen** · 3

**Idee**  **Geplant**  **In Development**  **In Prüfung**  **Merge belegt**

> **🔗 Engine-Merge und Consumer trennen**
>
> Studio-Funktionen können auf Engine main bereits vorhanden sein, ohne im gepinnten Nemisis-Launcher verfügbar zu sein.

> **🏃 Fachanalyse 04 · MOV jetzt dokumentiert**
>
> Der neue MOV-Abschnitt steht weiter unten in dieser Note. Frühere RND-/AST-/PHY-Metriken und Fortschrittsbalken bleiben dokumentierte Momentaufnahmen; der aktuelle Analysefortschritt ist 4/14. Umsetzung und technische/Owner-Abnahme offen.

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

## 📊 Development · Fortschritt

- **🎛️ Native Shell (#108, Merge)** · 100 %
- **🏗️ Nysa-3 Roundtrip (Nemisis #135, Merge)** · 100 %
- **🦴 Grip-/Mesh-Kollision (#128, Engine-Merge)** · 100 %
- **🔗 Grip-/Mesh-Kollision am neuen Consumer-Pin (Nachweis offen)** · 0 %
- **🖥️ Owner-/HiDPI-Abnahme (Nachweis offen)** · 0 %

> **📏 So liest du die Prozentbalken**
>
> 100 % · Der hier benannte Merge ist dokumentiert.
> 0 % · Der benannte Abnahmenachweis liegt noch nicht vor.
> Die Werte sind Momentaufnahmen, keine Schätzung des Gesamtfortschritts. Native Task-Karten zeigen den tatsächlichen Aufgabenstatus; Checklisten sind separate, editierbare Prüfprotokolle.

---

<a name="kapitel-2"></a>

## 🎛️ Native Shell & UX

- **🎛️ Native Shell · #108 / Nemisis #106** · Fünf Views integriert
- **🖥️ Owner- und HiDPI-Abnahme** · Offen

Fünf native Views sind integriert. Lesbarkeit, Bedienung und physisches HiDPI bleiben gesonderte Abnahmen.

### ✅ Nächste konkrete Aufgaben

↳ [STU · P0 · Native Owner-/HiDPI-Abnahme durchführen](../tasks/BASE.md#stu-01348655)
Fünf native Views auf 1280×800 und 1920×1080 plus physischer HiDPI prüfen. Inspector, Skeleton, Timeline, Fokus, Save/Undo und echte Daten. Owner-Freigabe separat protokollieren.

---

<a name="kapitel-3"></a>

## 🗺️ World & Content Browser

- **🗺️ Nysa-Roundtrip, Raum/Wand und Transform** · Basis vorhanden
- **🧱 Oberflächen · #125** · Merge belegt
- **🏗️ Nysa-3 · #126 / Nemisis #135; große Skybox · #127** · Merge belegt
- **🗂️ Katalogsuche, Live-Inspection, Ordner und reale Vorschauen** · Teilumsetzung vorhanden
- **🖱️ Drag/Drop mit echtem Nysa-Portal** · Owner-Abnahme offen

Vorhandene Authoring-Funktionen mit echten Katalogdaten prüfen. Jede Änderung muss speicherbar sein und im Spiel funktionieren.

### ✅ Nächste konkrete Aufgaben

↳ [STU · P1 · World: geordnete Multi-Selection mit Gruppen-Undo](../tasks/BASE.md#stu-abaf3bf8)
Aktiver Roadmap-Schritt: deterministische Auswahlreihenfolge und ein gemeinsamer Undo-/Redo-Transaction. Abbruch unverändert, stabile IDs, Save/Reopen und Consumer belegen. Bestehende History/Transform-Contracts erhalten.

↳ [STU · P1 · Content Browser: Portal Drag/Cancel/Undo abnehmen](../tasks/BASE.md#stu-61ae9cc1)
IDEA-5F7670A47255: vorhandene Suche, Folder, Thumbnails, Placement mit echtem Nemisis-Katalog prüfen. Portal finden, ziehen, platzieren, Undo/Redo; Cancel verändert Karte nicht.

---

<a name="kapitel-4"></a>

## 🦴 Character, Rigging & Animation

- **🧍 A1-Helper-Sichtbarkeit und Clip-Scrub** · Basis vorhanden
- **🦴 Gelenkpose im Viewport · #117** · Merge belegt
- **🤲 Grip-Editing · #128** · Engine-Merge; noch nicht im Game-/Studio-Pin

Grip-Editing und Mesh-Kollision sind als Engine-Merge dokumentiert; der gepinnte Consumer nutzt noch die ältere Revision.

### ✅ Nächste konkrete Aufgaben

↳ [STU · P0 · #128 Grip-Offsets am Kandidaten prüfen](../tasks/BASE.md#stu-d356f998)
[#128](https://github.com/YoungJibbit95/Novacore-Engine/pull/128): animierter A1 Weapon-Mount, lokale Offsets speichern/reopen, Socket-/Profilvertrag und tatsächliche Spielpose. Nur Kandidaten-Test, noch keine Produktionspin-Änderung.

---

<a name="kapitel-5"></a>

## 💡 Materials & weitere Authoring-Views

- **💡 Preview-Shading, Rim/Specular und PBR-Sun-Tint** · Vorhanden
- **🎨 Materials / Lighting als kompletter Authoring-Workspace** · Designziel
- **🦴 Rigging & Attachment** · Designziel
- **🎥 First Person** · Designziel
- **🧩 Gameplay Studio und UI/Menu** · Designziele mit speicherbaren Workflows

Die übrigen Design-Referenzen bleiben Ziele für konkrete gespeicherte Workflows, keine vollständigen Implementierungsclaims.

---

<a name="kapitel-6"></a>

## 🎨 Renderer-Authoring & Diagnostics · RND-Plan

**Geplant**  **Keine zusätzlichen Workspace-Tabs freigegeben**

Bestehende Studio-Workspaces erweitern, keine parallele Engine, keine Mock-Metriken. Engine API und Asset-Daten bleiben die gemeinsame Quelle von Editor und Spiel.

- **World/Environment** · Sonne, Sky/Atmosphere, Fog, Wetter, lokale Lichter, Probes, Terrain/Vegetation/Water
- **Materials** · PBR Templates/Instances, Texturen/UV/Alpha, Wetness/Snow, Preview unter Referenzlicht
- **Content Browser** · LOD/Bounds/Texture Mips/Compression/Dependency Inspection und Cooker-Status
- **Diagnostics** · CPU/GPU Pass Timings, Draw/Indirect Counts, Overdraw, VRAM, Streaming/Uploads/Evictions
- **Settings** · Supported/Enabled/Active, Quality Tiers, Fallbacks, AA/Upscale/Exposure
- **Map Validator** · Fehlende LODs/Materials, GPU Budget, Content/Collision-Konsistenz, Save/Open/Play Map

Ein nodebasierter Shader Graph bleibt ein späterer Vorschlag nach stabilen Materialverträgen. Alle Regler müssen echte Engine-Daten lesen/schreiben und per Map/Asset-Format versioniert werden.

↳ [STU · P2 · RND-08 · Renderer-Diagnostik und Authoring in bestehende Studio-Views integrieren](../tasks/RND.md#stu-e064ae8e)
Keine neuen Workspace-Tabs ohne Entscheidung. In vorhandenen World/Materials/Content/Diagnostics-Views echte Engine Settings, GPU Pass Times, VRAM, Upload/Residency, LOD/Overdraw und Supported/Enabled/Active anzeigen. Lighting/Environment/Water/Vegetation/Material-Instanzen über Engine Assets; Shader Graph erst nach Materialverträgen.

---

<a name="kapitel-7"></a>

## 📦 Content Technology · AST-Plan

- **AssetBrowser.cpp** · Katalog/Suche, 4 MiB Manifest, 20.000 Records, Projektpfade abgesichert.
- **CatalogThumbnails.cpp** · Thumbnail-Basis vorhanden; echtes Cache-/Job-Budget ausbauen.
- **AssetPreview.cpp** · Echte Engine Mesh Handles, bisher synchroner Preview-Import; unmittelbarer Fehler erhält vorherige Ressource.
- **WorldMeshResources.cpp** · Source-Geometry cache; Texture/Tiling-Varianten kopieren GltfMeshData.
- **StudioAssetBrowser.cpp** · Native UI-Grundlage; keinen zweiten Browser und keine neuen Tabs ohne Entscheidung.

### 🛠️ Import Wizard / Reimport

- **Source** · GLB/FBX/Blender/Textur auswählen, Typ und Profil erkennen.
- **Inspect** · Maßeinheiten, Axis/Pivot, Bounds, Materials, Skeleton/Clips, Rechte und Fehlermeldungen.
- **Optimize** · LOD/Compression/Collision/Baking Settings als versioniertes Recipe.
- **Preview** · Source/Cooked vergleichen, Normals/Tangents/UV Density/LOD/Collision und Animation.
- **Register** · Validierter Cook atomar in gemeinsame Registry übernehmen; Cancel lässt Map und alte Revision intakt.
- **Reimport** · Reverse Deps, DDC und Revision Swap; Save/Open/Play Map am exakten Pin.

### 🔍 Asset Inspector & Browser

GUID/Name/Source/Revision, Triangle/Vertex/Section/Bounds, LOD Error, Texture Mip/Format/Compression, Material Instances, Skeleton/Bones/Clips, Collision Shapes, Dependencies/Reverse-Dependencies, Disk/CPU/GPU/Peak Decode Size, Priority/Residency und Validation Errors. Echte Messdaten, keine Mock-KPIs. Thumbnail-Jobs bounded und per Cook-Key invalidiert; vorhandene Folder/Tag/Typ-Suche und Portal-Placement erhalten.

**Preview:** Static wireframe/normals/collision, skinned skeleton/timeline, Material HDRI/Lighting, Texture channels/mips und später Audio/Prefab/Particle. Physics/Animation/World benötigen ihre Engine-Verträge; keine UI allein als Implementierung ausgeben.

↳ [STU · P1 · AST-09 · Content Import Wizard und transaktionalen Reimport integrieren](../tasks/AST.md#stu-c12af618)
Import Wizard und transaktionaler Reimport in bestehenden Views.

↳ [STU · P1 · AST-09 · Asset Inspector, Dependency Viewer und Thumbnail-Cache ausbauen](../tasks/AST.md#stu-7e7de28b)
Inspector, Dependency Viewer und Thumbnail Cache mit echter Registry.

↳ [ENG · P0 · AST-02 · AST-P03 · Shared Geometry ohne Material-/Tiling-Kopien](../../engine/tasks/AST.md#eng-aff4cbc1)
Shared Geometry/Material Instance · WorldMeshResources und Nemisis nutzen denselben Vertrag.

↳ [STU · P1 · Content Browser: Portal Drag/Cancel/Undo abnehmen](../tasks/BASE.md#stu-61ae9cc1)
Bestehendes Portal Drag/Cancel/Undo Gate bleibt separat erhalten.

---

<a name="kapitel-8"></a>

## 🗂️ Arbeitsstand & Review

- **Backlog** · Multi-Selection
- **Backlog** · 5 Referenz-Workspaces
- **Backlog** · Owner-Ideen
- **Doing** · Kein verifizierter offener Studio-PR
- **Review** · HiDPI
- **Review** · #128 Consumer
- **Review** · Content-Browser-Abnahme
- **Done** · #108 Shell
- **Done** · #117 Joint-Pose
- **Done** · #125–#127 World/Katalog/Skybox
- **Done** · #128 Engine-Merge

*Momentaufnahme. Die nativen Task-Karten in den Fachbereichen sind das operative Statusregister.*

### ✅ Board pflegen

- [ ] Offene Abnahmen mit aktuellen Pins abgleichen
- [ ] Nächste begrenzte Aufgabe priorisieren
- [ ] Devlog und Status nach Review aktualisieren

---

<a name="kapitel-9"></a>

## 📌 Projektkontext & Navigation

Engine-eigener nativer Editor in `tools/world_editor/`; kein drittes Repository. Nemisis liefert Projektkatalog, Launcher, Pins und Spiel-Consumer. Ziel: ein konsistenter nativer Authoring-Workflow.

**Priorität:** Owner-Review und Multi-Selection; Grip-/Kollisionsintegration an exaktem Consumer; die drei Originalideen anhand vorhandener Teilfunktionen neu zuschneiden. Keine Test-Pins in Produktion.

- 🗺️ World / Map
- 🗂️ Content Browser
- 🦴 Character / Animation
- 📊 Diagnostics
- 🎛️ Weitere Authoring-Views
- 🧪 Native QA

---

<a name="kapitel-10"></a>

## 🧱 PHY · Collision Authoring & Character Physics

**Ziel:** vorhandene World/Character/Content/Diagnostics-Views an die tatsächlichen Engine-Physics-Verträge anbinden, kein neuer Preview-Solver und keine zusätzliche Shell-Struktur ohne Freigabe.

- **Collider Inspector** · Primitive / OBB / convex / compound / static mesh / heightfield, Transform und lokale Shape-Offsets
- **Collision Matrix** · Logische Channels, Block/Overlap/Ignore und Query-Masks; engine filter mapping
- **Character Profile** · radius, standing/crouch height, step/snap/slope, padding, CCD, support/recovery limits
- **Surface Editor** · Shared AST SurfaceType, PhysicsMaterial/CharacterResponse, TraversalFlags und Audio/FX-Refs
- **Constraint / Trigger** · Fixed/Hinge/Slider, limits/motors, sensor volumes und swept event policy
- **Physics Preview / Debug** · echte Engine queries/simulation, bounds, normals, swept path, BVH candidates, penetration, support anchors, tick/revision

**Bestand:** Engine `AuthoredCollision.cpp` besitzt Box-Proxies und orthogonale/yaw-Transforms; #128-Kandidaten-Gate bleibt bestehende Aufgabe. Im geprüften Nemisis authored-world path sind MeshInstances dekorativ. Engine-Contract ≠ bereits vollständig integrierter Game-Consumer. Kollisionslose Deko bewusst erhalten; Asset-Cooker AST-05, Runtime/Shape-Adapter PHY-10 und Renderer DebugDraw RND-08 koordinieren. UI zeigt echte Daten, keine Mock-Performance oder erfundenen Preview-Status.

**Editor-Workflow:** Typ/Profile wählen → Shape hinzufügen/bearbeiten → Preview mit tatsächlichem Collider/Query → Validate/Cook → atomar speichern (Undo/Redo) → Play Map am exakten Consumer-Pin. Bounds, ID/Surface/Filter/Transform, Collider Revision und Spawn Clearance müssen übereinstimmen. Physik hat keinen Vulkan-Aufruf; Renderer visualisiert bestätigte Debug-Daten.

↳ [STU · P0 · #128 Mesh-Box-Kollision am Kandidaten prüfen](../tasks/BASE.md#stu-a7d8fd76)
Gemeinsame kanonische Aufgabe · vorhandenen Status und zugehörige Abnahmekriterien erhalten.

↳ [ENG · P1 · PHY-10 · PHY-P10a · Cooked Collision Shapes laden und World/Server anbinden](../../engine/tasks/PHY.md#eng-f1fec137)
Gemeinsamer Engine-Loader, AST besitzt Producer.

↳ [STU · P1 · PHY-10 · PHY-P10b · Physics Inspector, Collision Authoring und Debug Draw in vorhandene Views integrieren](../tasks/PHY.md#stu-f1c84b48)
Bestehende World/Character/Diagnostics/Content-Views erweitern: Collider/Compound/Convex/Mesh, Surface Types, Query Matrix, trigger/joint inspector, Capsule Profiles/clearance, support/step/sweep/normal/penetration overlays, native serialisierte edits/undo, real engine physics preview. Generische PhysicsDebugDraw extrahiert Daten, Renderer visualisiert ohne Vulkan-Abhängigkeit in Physics. Keine Mockmetriken.
Abnahme: Collider Create/Edit/Undo/Redo/Save/Open und versionierte Schema-Migration; Native HiDPI/Owner-/Roundtrip und Headless Contract Tests getrennt.

↳ [STU · P2 · RND-08 · Renderer-Diagnostik und Authoring in bestehende Studio-Views integrieren](../tasks/RND.md#stu-e064ae8e)
Bestehende Renderer-Diagnostics für die Visualisierung verwenden.

---

<a name="kapitel-11"></a>

## 🎮 Fachanalyse 04 · Movement Designer im nativen Studio

**Ziel:** Character Controller aus typisierten Engine-Operationen und versionierten Profiles authoren, testen und im realen Nemisis-Consumer wiederverwenden. Vorhandene Character-/Animation-/Content-/World-/Diagnostics-Workspaces erhalten. `CharacterWorkspace.cpp` besitzt Skeleton Hierarchy, Pose Inspection, Character Preview und Grip/Socket-Grundlage; `WorkspaceTabs.cpp` zeigt fünf native Tabs; `DiagnosticsWorkspace.cpp` zeigt Render-/Resources-/Project-Informationen. Kein vollständiger Movement Designer im untersuchten Stand nachgewiesen.

**Geplant**  **Native UX- und Owner-Abnahme offen**

- 🧍 Character · Movement Inspector
- 🎮 Content · Profile / Action Assets
- 🧪 Diagnostics · Replay Timeline
- 🗺️ World · Movement Laboratory

### 🧰 MOV-10 · Inspector und Authoring

- Ground/Air: Walk/Sprint/Tactical, Acceleration, Braking, Turning, Friction, Air Wish Speed, Air Control, soft/hard cap, Surface response. Live Curve aus echten Profile Werten, kein dekoratives Mock-Diagramm im implementierten Editor.
- Jump: Höhe / Time-to-apex als editierbare Designgrößen mit diskreter Simulationsvorschau, Coyote/Buffer, Support Inheritance, Stance Dimensions und PHY Clearance. Engine-Vorschau ohne Game-spezifische HoloStep-Assets, Game-Plugin/Ability referenzieren.
- Slide/Dash/Wallrun/Mantle: Availability, duration, cooldown, Entry/Exit, Motion Curves, collision policy, movement transitions, traversal candidate, support anchors. Show actual reason codes, Fehlermeldungen, Profile Version.
- Camera/Input: FOV vertical/horizontal, cm/360 (mit DPI/Backend-Annahme), Motion Scale, Bob/Roll, Deadzones/response curves, physical/logical controls, Context stack, Tap/DoubleTap/Hold/Toggle und conflicts.
- **Persistenz:** AST Registry/GUID/Revision, validierter schema version, Profile editor Undo/Redo, atomarer Save/Reimport, last-known-good bei Fehler. Match profile read-only/frozen; keine lokale Änderung autoritativer Game-Regeln. PHY Inspector/Collision authoring und RND diagnostics wiederverwenden, nicht duplizieren.

↳ [STU · P1 · MOV-10 · MOV-P10a · Movement Inspector und Character Controller Profile Designer integrieren](../tasks/MOV.md#stu-8dd68d5a)
In bestehendem Character Workspace Profile auswählen/editieren: Ground/Air/Jump/Stance/Slide/Dash/Wallrun/Mantle, Surface/Physics-Links; typed Komponenten statt sofort universal graph. Live validation, atomic commit/undo/reload, read-only match profiles. Capsule und preview nutzen Engine Motor; keine eigene Studio-Simulation.

↳ [STU · P1 · MOV-10 · Input Mapping Editor, Deadzone-/Sensitivity-Preview und Context Diagnostics ergänzen](../tasks/MOV.md#stu-9d15007f)
Typisierte Action Assets bearbeiten (bindings, contexts, conflict detection, triggers, curves); live device preview und cm/360 unter definierten assumptions, raw/processed stick graph, profile validation. Bindings exportieren/importieren; keine Hardwaredaten erfinden. Preview nutzt gleiche runtime modifiers.

### 📈 MOV-10 · Movement Laboratory & Diagnostics

| Ansicht | Inhalt |
| --- | --- |
| Trajectory / Capsule | echte swept path, ground support, contacts/normals, desired vs confirmed motion |
| Velocity Graph | Input, pre/post collision, momentum, caps, accel/braking, slide speed |
| Jump Graph | Höhe, Apex, Flight time, HoloStep contact / cancel |
| Transition Timeline | Support, Locomotion, Traversal, Ability, timer, reason, Input ID |
| Input Diagnostics | raw/processed axes, device ID, event age, queue, context, focus epoch |
| Camera Diagnostics | confirmed pose, presentation pose, correction age, frame/tick ids |
| Replay A/B | Profile hash, map revision, same input trace, erster abweichender Tick |

Simulate/Play/Pause/Step, Auswahl vorhandener Fixtures (Acceleration Track, Direction Change Course, Jump Lab, Slide/Ramp, Wallrun, Traversal, Input Lab). Engine CPU/Headless und Native viewport verwenden denselben Motor und dieselben Collision Assets. Shared PHY Debug Draw (keine Vulkan-Aufrufe in Movement/Physics); RND extrahiert tatsächlich dargestellte Pose. Für Code/Agents CSV/JSON Trace mit stable IDs und messbaren Werten; Native UX/HiDPI und reale Gamepads separat prüfen.

↳ [STU · P1 · MOV-10 · MOV-P10b · Movement Laboratory, Replay Timeline und Profile A/B in Diagnostics](../tasks/MOV.md#stu-cbbad4f3)
Gemeinsame headless fixtures und Dev Range routes konsumieren: trajectory/capsule/contact overlay, speed graph, input age, requested/pre/post velocity, support/ability reason, tick-step/pause/replay, profile A/B. Graph-Compiler nur Research nach typisierten Operationen. Keine Mockmetriken im Live Inspector.

### 💡 Movement Graph als späterer Pilot

Input Action → Movement Intent → Condition → Movement Operation → Physics Validation → State Transition → Event Output. Erst typed Profiles und bounded deterministische Operationen, danach optional Graph-Compiler. Keine universelle visuelle Scripting-Engine vor konkretem Bedarf; keine unbeschränkten Schleifen. Game besitzt konkrete HoloStep/GravityBoots-Policy. Nutzer soll Controller mit Drag/Drop und Toggles zusammenstellen können, ohne Simulation, Preview und Game auseinanderlaufen zu lassen.

- [ ] Character Profile erstellen, editieren und nach Save/Open identisch laden
- [ ] Capsule/Collision aus PHY, Profile/Action Assets aus AST/MOV
- [ ] Echte Replay-Timeline, Speed Graph und A/B Vergleich
- [ ] Game- und Studio-Consumer mit gleicher Engine und Profile Hash
- [ ] Native Bedienbarkeit und physische Geräteprüfung

---

<a name="kapitel-12"></a>

## 📚 Quellen & Belege

- [tools/world_editor/README.md](https://github.com/YoungJibbit95/Novacore-Engine/blob/main/tools/world_editor/README.md)
- [docs/recovery/ROADMAP.md](https://github.com/YoungJibbit95/Novacore-Engine/blob/main/docs/recovery/ROADMAP.md)
- [#128](https://github.com/YoungJibbit95/Novacore-Engine/pull/128)
- [#136](https://github.com/YoungJibbit95/Nemisis/pull/136)

- [Asset Browser](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/assets/AssetBrowser.cpp)
- [Catalog Thumbnails](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/assets/CatalogThumbnails.cpp)
- [Asset Preview](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/assets/AssetPreview.cpp)
- [World Mesh Resources](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/assets/WorldMeshResources.cpp)
- [Studio Editor Sources/Tests](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/CMakeLists.txt)
- [Offline Asset Technology](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/cmake/AssetTechnology.cmake)
- [World editor build/contract paths](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/CMakeLists.txt)
- [Authored Collision](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/physics/authoring/AuthoredCollision.cpp)

**MOV · Quellcode-Audit (05.12.2026, feste Revisionen)**

- [CharacterWorkspace.cpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/workspaces/character/CharacterWorkspace.cpp)
- [WorkspaceTabs.cpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/workspaces/WorkspaceTabs.cpp)
- [DiagnosticsWorkspace.cpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/workspaces/diagnostics/DiagnosticsWorkspace.cpp)
- [MovementTuning.hpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/include/nemisis/movement/MovementTuning.hpp)
- [FacilityMotor.cpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/movement/FacilityMotor.cpp)

---

<a name="kapitel-13"></a>

## 🌐 NET · Networking & Hit Registration — Deep Dive 05

**Bereich 05/14 · 06.12.2026 · Technische Zielplanung, keine Implementierungsfreigabe.**

- **Neue native NET-Tasks · Novacore Studio** · 2
- **Analysebereiche dokumentiert** · 5 / 14
- **NET-Phasen gesamt** · 13
- **Neu ausgeführte Engine-/WAN-Tests** · keine

- **NET-Implementierung · Novacore Studio · 0 von 2 neu angelegten Tasks erledigt** · 0 %

### 🛠️ NET Diagnostics in vorhandenen Workspaces

Kein zusätzlicher Shell-Tab oder zweiter Editor. `tools/world_editor/workspaces/diagnostics/DiagnosticsWorkspace.cpp` ist vorhandene Diagnostics-Basis, Character Workspace besitzt Preview und Skeleton Inspection. Ziel: Connection Inspector, Packet/Message Inspector, Replication/Component Inspector, Baseline Inspector, Command Timeline, Prediction Inspector, History/Gameplay-Pose Overlay, Network Simulator und CSV/JSON Trace Export in den bestehenden Workspaces. MOV-10 Replay/Laboratory und PHY-10 Debug Draw wiederverwenden. Keine kosmetische Pose als autoritative Query-Geometrie.

- **Connection** · RTT, jitter, loss, reordering, queue age/depth, session/epoch
- **Timeline** · input sequence, receive time, execute tick, snapshot/baseline, playback fraction
- **Prediction** · replay steps, first divergence, correction distance, resync reason
- **History inspector** · previous / queried / current pose, valid/missing state, world revision, life
- **Replication** · actual payload bytes, component priorities, baseline ack, recovery
- **Trace export** · immutable records, bounded memory, redact tokens and secrets

### 👁️ Authoring und QA

AST/PHY-Hitbox-Rig mit Joint-/Shape-IDs und Collision Revision verwenden, nicht eigenes Shape-System. In Character Preview sichtbare Pose und vereinfachte autoritative Pose als zwei klar beschriftete Overlays; Animation LOD und Renderframerate verändern Gameplay Pose nicht. Historische Snapshots nur read-only inspizieren, keinen Live-World-Rollback aus Studio. In Diagnostics tatsächliche Network-Trace-Daten, klare Unavailable-/Stale-Anzeige; keine fiktiven Live-RTT- oder Loss-Werte. Filter und scrubben auf bestehender Replay-Timeline, aktuelle Session und Life sichtbar. Input-/Network-Impairment über kontrollierte lokale Tests, keine Produktions-Sessions verändern. Native Windows/Linux/HiDPI und reale Studio-Owner-Abnahme getrennt vom Headless Contract Test.

### 🧭 Nächste konkrete Tasks

- **NET-11 · Network Laboratory** · 2 neue Tasks · offen

### NET-11 · Network Laboratory

↳ [STU · P1 · NET-11 · NET-P10b · Network Diagnostics und Command-/Baseline-Timeline in Studio](../tasks/NET.md#stu-7a762ebb)
NET-P10b · Network Diagnostics und Command-/Baseline-Timeline in Studio

↳ [STU · P1 · NET-11 · Historical Gameplay-Pose-/Collision-Overlay im Character/Diagnostics Workspace](../tasks/NET.md#stu-ffeb98e5)
Historical Gameplay-Pose-/Collision-Overlay im Character/Diagnostics Workspace

### 🔗 Vorhandene Studio-Werkzeuge weiterverwenden

↳ [STU · P1 · MOV-10 · MOV-P10b · Movement Laboratory, Replay Timeline und Profile A/B in Diagnostics](../tasks/MOV.md#stu-cbbad4f3)
Gemeinsamer kanonischer Task; NET nutzt dieselbe ID und ergänzt die Consumer-Abnahme.

↳ [STU · P1 · PHY-10 · PHY-P10b · Physics Inspector, Collision Authoring und Debug Draw in vorhandene Views integrieren](../tasks/PHY.md#stu-f1c84b48)
Gemeinsamer kanonischer Task; NET nutzt dieselbe ID und ergänzt die Consumer-Abnahme.

**🔗 NET-Quellen · feste Audit-Revisionen**

- [tools/world_editor/workspaces/diagnostics/DiagnosticsWorkspace.cpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/workspaces/diagnostics/DiagnosticsWorkspace.cpp)
- [tools/world_editor/workspaces/character/CharacterWorkspace.cpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/workspaces/character/CharacterWorkspace.cpp)
- [tools/world_editor/workspaces/WorkspaceTabs.cpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/workspaces/WorkspaceTabs.cpp)
- [game/src/net/GameAppMatch.cpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/net/GameAppMatch.cpp)
- [game/include/nemisis/dev/DebugTarget.hpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/include/nemisis/dev/DebugTarget.hpp)

---

<a name="kapitel-14"></a>

## 🖥️ Bereich 06 · SRV — Dedicated Server Technology

**Technische Bestandsanalyse und Zielarchitektur · 06.12.2026.**

> **🖥️ Bereich 06 · Dedicated Server Technology**
>
> Stand 06.12.2026 · Novacore-Scaffold ≠ Nemisis echter Host. 60 Hz und ein Match pro Prozess bleiben Baseline; Linux Release, Shutdown/Recovery, sichere Kapazität und Fleet sind neue offene Abnahmen. Keine Umdeutung von Headless CI in Production-Reife.

- **SRV-Arbeitspakete (eigener Bereich)** · 1
- **Entwicklungsphasen gesamt** · 13
- **Prüfrisiken gesamt** · 20
- **Neue Regressionen** · 28
- **Neue Abnahmen** · offen

- **Neue Novacore Studio SRV Tasks (0/1, Status-Snapshot)** · 0 %

### 🖥️ Dedicated Server Inspector im vorhandenen Diagnostics Workspace

Kein sechster zwingender Workspace und kein neues Produkt-Silo. Die bestehende Character-/World-/Content-/Animation-/Diagnostics-Struktur sowie NET Network Diagnostics, MOV Replay und PHY Debug Draw bleiben Grundlage. SRV besitzt im Studio lediglich die Host-/Lifecycle-/Tick-/Ressourcen-Darstellung und kontrollierten Local Launcher. Fiktive UI-Beispielwerte der Analyse (60 Hz, P99 5,8 ms, 12/12) sind kein Live-Nachweis.

- **Server Launcher** · gültiges lokales Profile und Package Root auswählen; Prozessstart/Exit anzeigen
- **Match Inspector** · Match ID, Roster, Phase, Rules und Revision
- **Tick Profiler** · scheduled/actual start, work/finish, missed deadlines, rebases, P50/P95/P99
- **Resource Inspector** · CPU, RSS/PSS, Map/History/Queue Bytes, Worker und Cache
- **World Inspector** · read-only autoritative Entity-/Collider-Snapshots
- **Lifecycle Timeline** · Boot, Load, Ready, Allocation, Waiting, Playing, Finish, Drain, Error
- **Bot Workload Designer** · bestehende Headless-Probes, Seed und Profile; kein eigener Bot-Motor
- **Network Lab** · NET-Impairment und Command/Baseline Timeline korrelieren
- **Replay Viewer** · gleicher Headless Replay; Pause/Step nur im isolierten Replay/Development-Pfad
- **Deployment Validator** · Package/Manifest/Hash/Compatibility und Fehlerzustände vor Start prüfen

**Datenvertrag:** MatchInstanceId/Epoch/Tick, monotone Schedule-/Actual-/Completion-Time, Build/Manifest, Health/Readiness, Resource High-Water, Result Reason. Read-only Snapshot und begrenzte autorisierte Development Management Hooks. Live World niemals direkt mutieren. Kein separater Transport und keine echten Credentials in Workspace/Logs. Stop/Drain folgt Runtime-Vertrag; Fehler explizit anzeigen, kein falsches Healthy bei hängendem Tick oder fehlendem Host. CSV/JSON-Export mit exakter Revision/Hardware/Workload/Seed für Agents.

### 🧪 Abnahme

- [ ] Local Host aus validiertem Package/Profil starten und Exit erfassen
- [ ] Fehlendes Asset, ungültige Profile und unerreichbaren Host sichtbar ablehnen
- [ ] Tick Trace und NET/PHY/MOV-Daten auf derselben Match-/Tick-Identität vergleichen
- [ ] Stop/Drain und read-only Live World prüfen
- [ ] Replay, Export und Ressourcengrenzen mit echten Daten prüfen
- [ ] Native HiDPI/Owner-Abnahme und separate Software-Vulkan-/GPU-Nachweise

Die bestehende native Studio-/Software-Vulkan-Roundtrip-CI am Game-Stand ist fehlgeschlagen (Editor exited before construction); kein nachgewiesener SRV-Fehler, aber keine native Studio-Abnahme ableitbar. Der neue Inspector bleibt vollständig geplant.

---

### 🧭 Eigene native SRV-Aufgaben

- **SRV-11 · Server Inspector und Local Host Launcher in Diagnostics integrieren** · geplant

↳ [STU · P1 · SRV-11 · SRV-P09c · Server Inspector und Local Host Launcher in Diagnostics integrieren](../tasks/SRV.md#stu-56530bf8)
SRV-T06/T15/T19/T27: echte Hostdaten und Fehlerzustände, kein vorgetäuschter Status oder ungeschützte Runtime-Mutation.

---

### 🔗 Kanonische Consumer-Abhängigkeiten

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

**Quellen:**
- [game/src/net/FacilityMatch.cpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/net/FacilityMatch.cpp)
- [game/src/GameApp.cpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/GameApp.cpp)
- [game/src/net/GameAppMatch.cpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/net/GameAppMatch.cpp)
- [docs/HOSTING.md](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/docs/HOSTING.md)
- [.github/workflows/ci.yml](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/.github/workflows/ci.yml)
- [cmake/novacore-revision.txt](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/cmake/novacore-revision.txt)
- [cmake/novacore-ui-revision.txt](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/cmake/novacore-ui-revision.txt)

**SRV Keywords:** `dedicated-server` · `SRV` · `fixed-tick` · `headless` · `match-lifecycle` · `deployment` · `QA`

---

<a name="kapitel-15"></a>

## 🦴 Bereich 07 · ANM — Advanced Animation & Rigging Technology

**Technische Bestandsanalyse und Zielarchitektur · 06.12.2026.**

> **🦴 Bereich 07 · Advanced Animation & Rigging**
>
> Stand 06.12.2026 · Native Skeleton/Clip Runtime, Ozz optional, gemeinsame Project FPS Pose, Hand-IK, Compute Skinning und Studio Preview sind vorhanden. Ziel: allgemeine datengetriebene Rig-/Graph-/Pose-Verträge. Alle neuen ANM-Aufgaben offen. Keine visuelle oder Hardware-Produktionsfreigabe.

- **Neue eigene ANM Tasks** · 5
- **Phasen gesamt** · 13
- **Audit-Befunde** · 18 + 4 zusätzliche Prüfstellen
- **Neue Tests** · 28 · offen

### 🛠️ Ist-Zustand und Ziel · Character / Animation Workspace

Der Native Editor besitzt fünf Workspace-Tabs; Character und Animation verwenden CharacterPreview, CharacterWorkspace, CharacterTimeline, CharacterGrip, CharacterGripInspector. Asset öffnen, skeleton search/hierarchy, joint selection, Local/Global transforms, Socket inspection, Bind Pose, Play/Pause, Loop, clip seek, Track/Key-Inspection und temporäre Joint-Translation (WorkingPose) sind vorhanden. GripProfile v1 wird aus `configs/characters/*.grip.json` entdeckt; Save/Revert, hand anchor (joint/socket), item marker, per-clip correction, translation/rotation edit. Das ist keine vollständige persistente Control Rig-/Graph-/Retargeting-Engine. Preview verwendet CPU skinGltfMesh; Game verwendet dieselbe native Grundtechnologie, aber spezielle Constraints und GPU Consumer.

- **Content** · Vorhandenen AST Import Wizard mit rig/clip/skin validation, source hash, required socket coverage erweitern
- **Character** · Semantische Joint Roles, rest axes, weighted helper chain, socket/constraint editor
- **Pose Library** · Nondestruktive poses, grip and finger profiles, Undo/Redo, revisioned save/revert
- **Animation** · Timeline keys/curves, Sync/Contact markers, notify ranges und Action clock
- **Graph** · Typed Clip/Blend/State/Layer/PoseCache/Aim/IK nodes, cycle/asset validation
- **Retarget** · Source/target side-by-side, reference poses, mapping, global/contact error
- **Preview / Export** · Native/Ozz/CPU/GPU gemeinsame Runtime, AST cook und Game consumer roundtrip

**Layout-Konzept:** links Character/Skeleton Hierarchy mit role/filter/search; zentral live rig viewport, skeleton overlay, joint/IK target gizmos, foot/palm/support anchors und mesh/weight/normal/tangent visualization; rechts Inspector (joint semantics, rest transforms, chain, pole, limits, target, weight, iterations, residual mm/deg und error state); unten Timeline (Locomotion, UpperBody, contact weight, equipment action und event tracks). Keine Behauptung, dass dieser vollständige UI-Entwurf bereits implementiert ist.

**Rig Designer:** bestehende WorkingPose zu persistentem nondestruktivem Pose Library/Constraint Profile weiterführen, niemals ungefragt Source GLB überschreiben. Stable Joint/Socket IDs und schema validation. Scene/mesh-space vs joint-local coordinate controls, save/reopen, Undo/Redo, dirty selection protection, cancellation. Rigify multi-segment/nonuniform scale und A1 direct chain beide unterstützen. Geometry-/Joint-/Contact-oracle neben visueller Ansicht; kein willkürliches Reparenting/Entfernen gewichteter helper. Gemeinsame Engine GripProfile v1 Migration und neuer Game-Consumer. Preview zeigt missing/invalid required marker, no silent fallback.

**Timeline & Graph:** imported Key-Inspection beibehalten, nondestruktive edit/resampling, Step/Linear/Cubic-Referenz, key/marker validation und time domains. Sync group und absolute sample phase, event dedup preview. Graph compiler typisiert und bounded; evaluation DAG, State-Loops explizit. BlendSpace 1D speed, 2D strafe/forward, sample weights und phase. Retarget Preview mit unterschiedlicher rest pose, bone axes und proportions; offline cook/report statt Editor-only Runtime. Keine zusätzlichen Top-Level-Workspaces, vorhandene Character/Animation/Content/Diagnostics nutzen.

**Diagnostics:** animation revision, shared asset bytes vs per-Actor context, selected actual clip/fallback, transition, sample time, pose age, constraints residual/iterations und failure reason; CPU sampling/blend/global/IK/skin, palette submission, GPU dispatch/memory/fallback, LOD. Existing NET-213 History overlay und MOV-178 Replay Lab, PHY query overlay, SRV Headless Pose gemeinsam nutzen; keine zweite Physics-/Network-/Animation-Engine. Actual Game/Studio same cooked asset, same sampler and pose contract. Preview CPU reference und GPU optional an RND; native UI/HiDPI/focus/save/reimport/owner acceptance separat.

**End-to-end gate:** Import → semantic mapping → RigDefinition → IK/Grip → Pose/Clip/Sync → Graph/Retarget → AST cooked package → Game + Studio load same revision → Headless gameplay pose where needed → numerische und sichtbare Abnahme. #128 Grip-Editing gemergt (historischer Workspace-Status), native/Consumer-Abnahme offen. Separater Software-Vulkan-Roundtrip fehlgeschlagen; Ursache nicht ohne Repro ANM zuschreiben. Keine automatische Pin-Migration.

---

### 🔗 Arbeitspakete (native Links; Details in Roadmap)

↳ [STU · P1 · ANM-10 · ANM-P10a · Character Rig Designer mit semantischen Joints und Constraints erweitern](../tasks/ANM.md#stu-b0b70845)
Neuer ANM-Arbeitsauftrag; Status geplant, technische Details und Abnahme im nativen Task.

↳ [STU · P1 · ANM-10 · ANM-P10b · Persistente Pose Library, Clip Timeline und Sync-/Event-Marker authoren](../tasks/ANM.md#stu-068e3554)
Neuer ANM-Arbeitsauftrag; Status geplant, technische Details und Abnahme im nativen Task.

↳ [STU · P1 · ANM-10 · ANM-P10d · Animation Graph, Blend Space und Retarget Preview in bestehenden Views integrieren](../tasks/ANM.md#stu-2dd18a4b)
Neuer ANM-Arbeitsauftrag; Status geplant, technische Details und Abnahme im nativen Task.

↳ [STU · P1 · ANM-10 · ANM-P10e · Gemeinsame Pose-, Skinning- und IK-Diagnostics im Character Workspace](../tasks/ANM.md#stu-8a2346e1)
Neuer ANM-Arbeitsauftrag; Status geplant, technische Details und Abnahme im nativen Task.

↳ [STU · P1 · ANM-12 · ANM-P10h · Studio-to-Game Rig-/Animation-Authoring-Acceptance durchführen](../tasks/ANM.md#stu-e47c85dd)
Neuer ANM-Arbeitsauftrag; Status geplant, technische Details und Abnahme im nativen Task.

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

**Quellen:**
- [tools/world_editor/workspaces/character/CharacterPreview.cpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/workspaces/character/CharacterPreview.cpp)
- [tools/world_editor/workspaces/character/CharacterWorkspace.cpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/workspaces/character/CharacterWorkspace.cpp)
- [tools/world_editor/workspaces/character/CharacterGrip.cpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/workspaces/character/CharacterGrip.cpp)
- [tools/world_editor/workspaces/character/CharacterGripInspector.cpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/workspaces/character/CharacterGripInspector.cpp)
- [tools/world_editor/CMakeLists.txt](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/CMakeLists.txt)
- [tools/world_editor/workspaces/character/CharacterTimeline.cpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/workspaces/character/CharacterTimeline.cpp)
- [engine/src/animation/AnimationClip.cpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/animation/AnimationClip.cpp)
- [game/src/player/PlayerAnimation.cpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/player/PlayerAnimation.cpp)
- [engine/src/render/vulkan/resources/mesh/GpuMeshSkinningResources.cpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/render/vulkan/resources/mesh/GpuMeshSkinningResources.cpp)
- [tools/world_editor/tests/CharacterPoseContracts.cpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/tests/CharacterPoseContracts.cpp)

**ANM Keywords:** `animation` · `rigging` · `ANM` · `ozz` · `skinning` · `pose` · `constraints` · `studio` · `QA`

---

---

<a name="kapitel-16"></a>

## 🎮 Bereich 08 · Advanced Gameplay Framework

**Stand: Analyse 06.12.2026, Planung offen.** Audit 06.12.2026 · Novacore `b1d639714f68d0d472e1cf8e9c56786522a390ef` · Nemisis `2abcee7e51987c221c7bb60c9b6f2874d54ce116` · Game-Consumer-Pin `4957f2de14a10a8a49c74bc18d77e3904e5375bf` (aus bisherigen Pin-Prüfungen; Engine main ≠ Consumer).

- **Neue Tasks in Novacore Studio** · 5
- **GPL gesamt** · 47 Tasks · 20 Befunde · 30 Regressionen
- **Neue GPL-Tasks erledigt** · 0/47 · Status-Momentaufnahme

- **GPL · neue Tasks Novacore Studio (0/5)** · 0 %

**Keine neuen Builds, Gameplay-Replays, Performance-/WAN-/Owner-Abnahmen.** Bestehende Nachweise und Status bleiben erhalten.

<a name="kapitel-17"></a>

## 🛠️ GPL · Gameplay Designer im vorhandenen Studio

**Vorgeschlagen** **Keine neue Workspace-Shell**

Die vorhandenen World-, Character-, Animation-, Content- und Diagnostics-Workspaces bleiben bestehen. Die bereits geplanten MOV-Controller-, ANM-Rig-/Grip- und NET-/SRV-Inspectors werden erweitert; keine zusätzliche konkurrierende Character Runtime. Gameplay Graph, allgemeine Effect-/Ability- und Inventory-Authoring-Funktionen sind Zieltechnologien, keine nachgewiesenen bestehenden Studio-Features.

- Character · Archetype, Definition, Attribute, Abilities
- Content · Item-/Attachment-Definitions, Compatibility und Asset Closure
- World · Interactable, Station, Pickup und später Objective
- Diagnostics · Trace, Event Timeline, State/Authority, Replay und Capacity

### Character / Ability / Attribute

Archetype Inspector zeigt Referenzen auf validierte AST/PHY/MOV/ANM-Profile, nicht einen zweiten Character Controller. Attribute Editor zeigt Base/Current/Effective, Modifier Source/Stack/Expiry und Domain-Fehler. Ability Designer: DefinitionId, required/forbidden tags, Activation/Cost/Charge, Cooldown, Cancellation, vorhandene MOV-Operation; Status und RejectReason aus echter Runtime. Authoring in Sekunden, Runtime anhand SRV Tick Profile. Action-Timeline mit ANM und NET verbinden. Keine neue Movement-Policy ohne Freigabe.

### Equipment / Inventory / Interactions

Slot- und Instance-Inspector zeigt Owner/Location, DefinitionRevision, zulässige Attachments und konkrete Validation Reasons. Configured/Effective/Simulated separat; vorhandene Grip-/Socket-Authoring-Verträge aus ANM referenzieren. Unbekannte oder nicht unterstützte Definition nicht als spielbar ausgeben. World Inspector kann künftig Gameplay Archetype und Interaction Profile referenzieren, räumliche Candidates und Trigger aus PHY Preview. Gegenwärtig akzeptiert Nemisis AuthoredWorld nur spawn marker; neue Typen sind erst nach Consumer Roundtrip gültig.

### Szenarien und Graph

Scenario Preview nutzt tatsächliche Runtime: initial state, participant definitions, allowed actions/abilities, equipment rules, score, timed events, reset. Debug Trace zeigt Tick, DefinitionRevision, Life/Item/Action, RejectReason und confirmed result. Typisierte visuelle Gameplay Operations (Event, Condition, Request existing MOV operation, Effect, Transfer, Timer, Output) sind späterer bounded Graph-Pilot. Compiler prüft Node-/Port-Typen, References, Cycles, Authority, Side Effects, Instruction Budget und SchemaVersion. Kein universelles Blueprint/Scripting-System vor stabiler Runtime; ANM Graph und MOV Profile bleiben eigene fachliche Views.

- **1** · Archetype auswählen und gültige Gameplay Components konfigurieren.
- **2** · Bestehende Ability und Conditions zuweisen; Equipment-/Rig-Profile referenzieren.
- **3** · Validierte Preview mit derselben GPL/MOV/PHY Runtime ausführen.
- **4** · Result Events, Reject Reasons und tatsächliche State Changes prüfen.
- **5** · Speichern, Undo/Redo, Reopen, cooken; fehlgeschlagene Candidate-Publication testen.
- **6** · Identische Revision im echten Game und Headless Server konsumieren.
- **7** · Native UI/HiDPI/Focus, Owner- und Consumer-Abnahme separat dokumentieren.

Ein vorheriger nativer Studio-/Software-Vulkan-Roundtrip war fehlgeschlagen; nicht ohne Beleg als GPL-Regression behandeln. GPL-Authoring-Tests bleiben offen. Bestehende Character-/Grip-/World-/Diagnostics-Workflows erhalten. Keine Desktop-App in diesem Dokumentationsschritt gestartet.

---

<a name="kapitel-18"></a>

## 🧩 Native GPL-Arbeitspakete

Die kanonischen Tasks enthalten vollständige fünf Umsetzungsschritte, Quellen, Dependencies und Abnahmen. Die kurzen Anzeigen verweisen auf dieselben IDs.

### GPL-10 · Studio Gameplay Tools

↳ [STU · P1 · GPL-10 · GPL-P10a · Character Archetype und Attribute/Effect Inspector integrieren](../tasks/GPL.md#stu-a0a94a52)
Vorhandene World/Character/Content/Diagnostics Workspaces und Rig Designer sind Basis; kein GPL-Editor nachgewiesen. **Abnahme:** GPL-T16/T17/T28; keine zweite Preview-Simulation.

↳ [STU · P1 · GPL-10 · GPL-P10b · Ability Designer mit Conditions, Timing und Action Diagnostics integrieren](../tasks/GPL.md#stu-ca8f764d)
MOV Controller Designer und ANM Timeline geplant; GPL Ability/Action-Verträge ergänzen sie. **Abnahme:** GPL-T18/T19/T20/T28; tatsächlicher Consumer-Roundtrip.

↳ [STU · P1 · GPL-10 · GPL-P10c · Inventory- und Equipment-Kompatibilitäts-Inspector entwickeln](../tasks/GPL.md#stu-470800c5)
Vorhandene Grip-/Rig-Authoring-Planung; Gameplay Attachment-Validation und Effective Definitions fehlen als Studio-Consumer. **Abnahme:** GPL-T06/T07/T08/T09/T28; kompatible Daten werden real konsumiert.

↳ [STU · P1 · GPL-10 · GPL-P10d · Interaction- und Scenario-Authoring in World/Diagnostics integrieren](../tasks/GPL.md#stu-63211079)
Authored World akzeptiert aktuell nur spawn marker; vorhandenes Movement Lab und NET Diagnostics bleiben Basis. **Abnahme:** GPL-T21/T22/T23/T28; keine ungestützten Marker als spielbar ausgeben.

### GPL-12 · Production Acceptance

↳ [STU · P1 · GPL-12 · GPL-P10f · Studio-to-Game-to-Server Gameplay Roundtrip abnehmen](../tasks/GPL.md#stu-500f11ea)
Native Studio Roundtrip war separat fehlgeschlagen; vorhandene Character-/World-/Grip-Authoring- und Owner-Gates bleiben offen. **Abnahme:** GPL-T28; keine Behauptung eines bestandenen nativen Tests ohne Ausführung.

**Quellen:**
- [tools/world_editor/CMakeLists.txt](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/CMakeLists.txt)
- [game/include/nemisis/player/PlayerComponents.hpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/include/nemisis/player/PlayerComponents.hpp)
- [game/include/nemisis/movement/MovementTech.hpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/include/nemisis/movement/MovementTech.hpp)
- [game/include/nemisis/weapons/WeaponAttachments.hpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/include/nemisis/weapons/WeaponAttachments.hpp)
- [game/src/world/AuthoredWorld.cpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/world/AuthoredWorld.cpp)
- [game/src/dev/DevRangeSession.cpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/dev/DevRangeSession.cpp)
- [docs/recovery/ROADMAP.md](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/docs/recovery/ROADMAP.md)

**GPL Keywords:** `gameplay` · `GPL` · `character` · `abilities` · `attributes` · `effects` · `inventory` · `interaction` · `authority` · `studio` · `QA`

---

<a name="kapitel-19"></a>

## 🧩 Fachanalyse 09 · Core Engine & ECS Technology

**Novacore Studio · Entwicklungsvertrag** · Stand **6. Dezember 2026**

**Geplant** · **Quellcode-Audit** · **Abnahme offen**

Audit 06.12.2026 · Engine Main `b1d639714f68d0d472e1cf8e9c56786522a390ef` · Game Main `2abcee7e51987c221c7bb60c9b6f2874d54ce116` · beide Nemisis-Pins `4957f2de14a10a8a49c74bc18d77e3904e5375bf`. Codebasis der unmittelbar vorausgegangenen Fachanalyse; keine neue Implementierung oder Testausführung. Vor Arbeit erneut Revisionen/Consumer prüfen.

- **Native CORE Tasks dieses Projekts** · 4
- **Neue CORE Tasks insgesamt** · 47
- **Dokumentierte Fachbereiche** · 9/14
- **Neue Abnahmen** · offen

- **CORE-Tasks dieses Projekts abgeschlossen (0/4, Snapshot)** · 0 %

**Nächste Schritte:** [03 · NovaCore Studio | Roadmap & 10 Workspaces](Roadmap.md) · [00 · Gemeinsame Integration & Revisionsregister](../../reference/Revisionsregister.md); alle technischen Arbeitsschritte und Abhängigkeiten stehen in den verknüpften nativen Tasks.

↳ [STU · P1 · CORE-10 · CORE-P10d · Entity Browser, Query Builder und Component Inspector in Studio integrieren](../tasks/CORE.md#stu-ae3351ba)
CORE-T02/T09/T12/T31/T32/T33; native Studio-/Owner-Abnahme separat.

↳ [STU · P1 · CORE-10 · CORE-P10e · Memory Inspector, Job Timeline und System Graph in Diagnostics integrieren](../tasks/CORE.md#stu-5efcc7e3)
CORE-T18/T20/T21/T22/T34; native Layout/HiDPI und Telemetry-Overhead separat abnehmen.

↳ [STU · P1 · CORE-10 · CORE-P10f · Config Candidate, Schema Errors und sichere Revisionsvorschau im Studio zeigen](../tasks/CORE.md#stu-4ab9caa9)
CORE-T24/T25/T29/T30/T31/T32; aktiver gültiger Stand bleibt sichtbar, Fehler nachvollziehbar.

### 🛠️ Backendneutraler ECS- und Runtime-Inspector

Die bisherige native Studio-Struktur und die vorhandenen World-, Character-, Content- und Diagnostics-Views bleiben erhalten. CORE-Tools erweitern diese Views, keine neue Top-Level-Hierarchie. Der Code besitzt noch keinen nachgewiesenen allgemeinen Query-/Reflection-/Job-Inspector. Die Zielansichten der Core-Analyse mit Beispielzahlen sind konzeptionelle UI, keine echte Live-Telemetrie oder Screenshots.

- **World Selector** · Game / Preview / Test; WorldId, Epoch, Isolation und gültiger Owner
- **Entity Browser** · Alive/Generation, stable entity refs, persistent ID getrennt vom runtime slot
- **Component Inspector** · Typisierte Properties, Unit/Range/Default, Validation, read-only/authoring permissions
- **Query Builder** · Required/Exclude/Changed, matched entities, storage pages/chunks je gewähltem Backend
- **Structural History** · Create/Add/Remove/Destroy, Deferred Token und Commit-Status, keine Mutation im Inspector
- **Hierarchy** · Parent-/Child, Local/World Transform und Dirty Revision; WORLD besitzt spätere Prefab-/Scene-Serialisierung

Zwei Preview Worlds mit derselben lokalen EntityId dürfen nie gegenseitig bearbeitet werden. Studio erhält `EntityRef`, keine bloßen lokalen IDs über World-Grenzen. Inspector liest öffentliche Read-only Views/Snapshots; Authoring-Edits erzeugen validierte Candidate/Commands. Kein direkter Zugriff auf private Hash Maps oder EnTT/Flecs-Store. Stable/Pinned vs Packed Storage nicht als feste UI-Eigenschaft annehmen; erst Backend-Entscheidung. Typed Reflection mit ComponentTypeId/FieldId/schemaVersion, Unit/Range und edit permissions; Inspect/Author/PreviewEdit/RuntimeCommand/InternalState trennen. Live autoritativer Match State nicht beliebig editierbar. Save/Reopen, Undo/Redo, invalid candidate und Schema Migration müssen echte Runtime-Contracts nutzen.

---

### 📊 Memory Inspector, Job Timeline und System Graph

- **Memory** · CPU-Domains, current/peak bytes, alloc/free count, alignment, scratch high-water, capacity/fallback
- **Lifetime** · Active/retired Resources, Scope, Lease und Completion; GPU Completion aus RND
- **Jobs** · Queue Age, Execution Time, Dependency/Fence, Thread-/Lane-Affinity, Scope, Cancel/Failure
- **System Graph** · Registrierte Systems, Phase, read/write access, barriers, Konfliktgründe, critical path
- **Trace** · Frame/Tick/World/Match/Job/ResourceRevision; recorded und live klar unterscheiden

RND GPU-Profiler, PHY Inspector, MOV replay timeline, NET command/packet diagnostics, SRV tick/health, ANM pose/IK und GPL event inspector bleiben fachliche Consumer derselben Core-Telemetrie. GPU/CPU-Zeit getrennt; parallele Job-Zeiten nicht addieren und als Frame Time ausgeben. Bounded recorded export (CSV/JSON), Sampling und deaktivierter Trace-Overhead messen. Kein erfundener Livewert. Studio liest immutable Trace/State Revisions; fehlende Sample/failed job und über Budget ausdrücklich anzeigen.

---

### 📄 Config/Schema-Workflow und Failure Recovery

Current active revision vs Candidate revision + ErrorStatus. Typed field path, offset, schema version, required/unknown/duplicate/type/domain errors darstellen. Fehlgeschlagene Candidate darf aktive gültige Runtime nicht verbergen. AST Content/Import Wizard und GPL/ANM/MOV Authoring verwenden dieselbe Config/Reflection-Fassade, keine zweite Datenbank. FileSubscription/rewatch, partial write, missing file, same path mehrere Consumer, stale candidate, save/reopen, Undo/Redo und Last Known Good testen. Competitive Definitionen bleiben eingefroren. WORLD-Authoring später auf stabilem Component Schema aufbauen.

- [ ] Zwei Preview Worlds und veraltete EntityRef können keine fremde World mutieren.
- [ ] Component- und Query-Inspector zeigen echte registrierte Daten und erlauben nur definierte Edits.
- [ ] Candidate Fehler, Undo/Redo, Save/Reopen und Schema-Migration funktionieren über denselben Runtime-Vertrag.
- [ ] Memory-/Job-/System Graph zeigt aufgezeichnete oder echte Daten mit korrektem Timing und Budget.
- [ ] Studio-to-Game-to-Headless-Roundtrip am exakten SDK-/Consumer-Pin und native HiDPI/Focus/Owner-Abnahme liegen vor.

Vorheriger nativer Studio-/Software-Vulkan-Roundtrip ist ein separat fehlgeschlagener Workflow, kein Core-Failure-Nachweis. Neue Desktop-, Hardware- und Owner-Abnahmen bleiben offen. Native fünf Workspace-Tabs/Views nicht ohne ausdrückliche Entscheidung erweitern. Ziel ist dieselbe Runtime wie Nemisis und Dedicated Server, nicht eine zweite Vorschau-Simulation.

### 🔗 Quellen und Arbeitsverweise

- [`tools/world_editor/CMakeLists.txt`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/CMakeLists.txt)
- [`engine/include/novacore/ecs/World.hpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/include/novacore/ecs/World.hpp)
- [`engine/src/world/WorldJson.cpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/world/WorldJson.cpp)
- [`engine/src/core/ConfigRegistry.cpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/core/ConfigRegistry.cpp)

**CORE Keywords:** `CORE` · `ECS` · `WorldId` · `JobScope` · `Memory` · `Reflection` · `Runtime` · `consumer`

---

**🏷️ Keywords:** `Novacore Studio` · `studio` · `board` · `development`

---

<a name="kapitel-20"></a>

## 🗺️ WLD · World & Level Technology – Development

**Planung offen** · Audit 06.12.2026 · Engine `b1d639714f68d0d472e1cf8e9c56786522a390ef` · Game `2abcee7e51987c221c7bb60c9b6f2874d54ce116` · Game/UI-Consumer-Pin `4957f2de14a10a8a49c74bc18d77e3904e5375bf`. Vor Umsetzung erneut abgleichen.

- **Native WLD-Aufgaben in diesem Projekt** · 9
- **Abnahme neue WLD-Aufgaben** · offen

- **Neue WLD-Tasks 🛠️ Studio · 0 von 9 abgeschlossen** · 0 %

Fortschritt = native Task-Momentaufnahme beim Export, keine Engine-Fertigstellung.

### 🛠️ Tatsächliche native World Authoring-Basis

Editor CMake registriert `EditorApplication`, `EditorSession`, `TransformEdit`, `WorldFile`, `EditorViewport`, `MeshPlacement`, `MeshPicking`, `TransformGizmo`, `WallTool`, `RoomTool`, `AssetBrowser`, `WorldMeshResources`, `PlaytestLaunch`, Editor-/Input-/Asset-Contracts. Optional ImGui native shell. Bestehende World-Tools erhalten, keine zweite Editor-Shell. Standard grid .25m, angle 15°. Object selection über ID, `find_if`; move/rotate/scale typabhängig; surface placement, collision toggle, texture/tiling, Save As, Undo/Redo. `WorldMeshResources` tracks catalog revision, documentGeneration/revision/pending; refresh full wanted set, frees unused handles via renderer, shares source mesh/bounds, copies GltfMeshData surface variant; 256 resource keys. Failed ensure may fallback to base geometry, error remains sichtbar. Source+material binding über AST/RND vereinheitlichen. Existing shader/material and physics inspectors reuse. `worldMeshDraw` shared TRS conversion for actual game and studio.

### 🧪 Nysa Projection und Consumer-Parität

Nysa `NysaEditorMap.cpp` projiziert 414 expected objects: 363 collision boxes, 17 native models/props, 24 lights, 1 local spawn, 5 baked/sky references, 4 network slots from .match. No-edit bytes exact test, fixed source refs (cooked layer, sky, roster) read-only. Move native collision box independent of native model; position and yaw supported for model, native prop pos, point light pos. Texture/scale/non-yaw/etc promotion to studio-world mesh, new ID studio.<id>, overlay supports boxes/mesh only. Ordinal IDs may shift after delete/promotion, new persisted mapping and explicit reference migration. Do not silently drop unsupported native changes. V4 collision field in Engine Main, actual game pin v3; #128 candidate task canonical. Current Game mesh render-only. Show actual generated shapes from PHY/AST rather than just checkbox; `None/Inherit/Box/Compound/...` only supported profiles. Do not imply catalog tag alone activates Game collider. Protected assets and layers remain read-only until actual migration.

### 🧱 World Workspace – Zielaufteilung

- World Outliner: virtualized hierarchy, stable selection, search/filter, layers visibility/lock vs runtime enablement, prefab instances and override badge, reparent/duplicate/unpack transactions. CORE component inspector and existing Multi-Selection group-undo reused.
- Viewport: actual lit/debug renderer, grid/angle/surface snap, workplane, selected geometry and collision overlay, layer/cell/room visualization. Exact picking currently ray transformed T*Ry*Rx*Rz*S inverse, bounds then linear triangles; proposed top-level world BVH and shared mesh-local BVH per immutable geometry revision. Keep exact old oracle and normal inverse transpose. Test off-origin, scaled, edge ties, current geometry revision after reload. No UI-only simulation.
- Construction: Wall currently dominant X/Z y=0, RoomTool generates floor + walls + optional doorway/ceiling as flat objects, batch appended as single edit. Persist Room/Wall definition with workplane/floor, dimensions, openings, material, stable part IDs. Use actual cooked collision for doorway, floor/stair/ramp; unsupported transform reject; preview/cancel doesn't mutate source. Group-Undo stays canonical.
- Inspector: typed components, prefab exposed fields, real validation status, material instance params, collision policy, spawn/traversal query and gameplay archetype. Environment sky/sun/fog/weather/local lights and typed surface regions, terrain layers/holes, foliage species/masks/seeds. Render shader and physics behavior from existing RND/PHY, no second implementation.
- Cell/Cook/Diagnostics: owner/overlap refs, dirty cells, dependency closure, source/gameplay/visual revision, resident bytes and queue state; actual data from AST/RND/CORE; separate pinned gameplay closure. Error report per object/field, last valid revision remains active. Distinct states saved/structural/assets/local/multiplayer/release.

### 💾 Editor Transactions und Playtest

Current `Edit`: index + before/after WorldObject, selection/revision/schema; historyLimit128 edits; memory budget not explicit. Add byte cap, grouped transactions/coalescing, stable IDs/expected revision, external file revision check, explicit conflict/recovery. `WorldFile::save` stages in unique sibling directory, writes/closes then rename; previous file not intentionally removed on failure. Cross-platform replacement, interruption/full disk, autosave recovery tests still open. Dirty reload reject. No canonical source overwrite. `preparePlaytest`: valid game exe, savedMap, !dirty; existing Play Saved Map path remains reproducible. Add Play Preview Snapshot as validated isolated temporary copy, explicit source revision and same actual consumer. Validate spawn/asset/collision/multiplayer before launch, no bypass loader. Existing --check-map CPU and bounded --vulkan-smoke are distinct tests, native CI previously exited before construction; root cause unknown. Native UI/HiDPI/focus/physical GPU/owner acceptance separate from CPU and lavapipe.

- **Blockout** · Actual Character clearance and traversal from PHY/MOV
- **Prefab / Dress** · Stable IDs, modules, materials, terrain & foliage
- **Validate** · Structure, asset closure, actual collision and spawns
- **Cook** · Staged visual and complete gameplay packages
- **Play** · Saved revision or validated snapshot in actual game/server
- **Profile / Review** · Real timings, native/physical GPU and owner acceptance

### 📐 Terrain-, Foliage- und Environment-Authoring

First small TerrainTile fixture with raise/lower/smooth/flatten/slope; typed spacing, edge samples and bounds, paint material/hole/foliage masks; shared border edits atomic and incremental cook. Preview actual generated collision and visual LOD separately. Foliage painter sets species/density/seed/exclusions/slope/height/spacing; deterministic placement and no duplicate at Cell seams; no full ECS per grass. Environment inspector uses actual RND lighting/material profiles, day/night and fog, local volumes, water/puddle/snow/ice/FX/audio metadata; no gameplay authority change through visual UI. Nysa shelf/biome working copy only after small fixture; keep original cook source. Frontier Yard first prefab and construction pilot; Nysa complex authoring and cell diagnostics; Helion second match consumer. Map art/technical/owner acceptance explicit.

### 🚦 Native Arbeitsaufträge nach Phase

### WLD-10 · Studio World Authoring

Outliner, prefab/construction, picking, history, cell/terrain/environment inspectors, playtest.

- [ ] World Outliner, Layers und Prefab-Overrides im bestehenden World Workspace integrieren
- [ ] Beschleunigtes World Picking und Surface Placement integrieren
- [ ] Byte-bounded Editor History, sichere Source Revision und Recovery ergänzen
- [ ] Construction-, Workplane- und Prefab-Tools in World Studio erweitern
- [ ] World Cell-, Cook- und Residency-Inspector in Diagnostics integrieren
- [ ] Terrain- und Foliage-Authoring als kleine validierte Slices integrieren
- [ ] Environment-, Light- und Surface-Regions in bestehende World-Inspector-Panels integrieren
- [ ] Abgestufte World Validation und Preview Snapshot Playtest bereitstellen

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

- [ ] World Studio-to-Game-to-Server Roundtrip und Owner-Abnahme durchführen

↳ [STU · P0 · WLD-12 · WLD-P10c · World Studio-to-Game-to-Server Roundtrip und Owner-Abnahme durchführen](../tasks/WLD.md#stu-f389b34c)
WLD-T31–36; keine Desktop- oder Hardware-Abnahme aus statischer Prüfung ableiten.

### 🔗 Kanonische vorhandene Arbeit

Die folgenden bestehenden Tasks bleiben erhalten und wurden um WLD-Consumer-Verträge ergänzt. Vollständige Beschreibungen in Runtime; keine zweite Implementierung.

↳ [STU · P0 · Native Owner-/HiDPI-Abnahme durchführen](../tasks/BASE.md#stu-01348655)
World Outliner, actual collision overlay, Terrain/Cell/Prefab inspector und Preview Snapshot in nativer Owner-/HiDPI-Abnahme prüfen; CI-Failure before construction getrennt.

↳ [STU · P1 · World: geordnete Multi-Selection mit Gruppen-Undo](../tasks/BASE.md#stu-abaf3bf8)
Stable authored IDs, layer visibility vs runtime, reparent/override und byte-bounded group undo nach großen edits/reopen prüfen; WLD-T05/T31.

↳ [STU · P0 · #128 Mesh-Box-Kollision am Kandidaten prüfen](../tasks/BASE.md#stu-a7d8fd76)
Per-instance v4 collision override am Candidate Pin explizit none/inherit/true/false und proxy metadata prüfen; nicht mit render-only v3 verwechseln.

↳ [STU · Entscheidung · Trennwand-Modellierung als Slice](../tasks/BASE.md#stu-a8d765bf)
Parametrische Room/Wall Source, workplane und actual KCC doorway/compound als kleiner Slice, keine vollständige Gebäudeeditor-Zusage.

↳ [STU · P2 · RND-08 · Renderer-Diagnostik und Authoring in bestehende Studio-Views integrieren](../tasks/RND.md#stu-e064ae8e)
Existing Studio diagnostics mit World cell/LOD/actual residency/visibility counters aus gemeinsamer RND API speisen.

↳ [STU · P1 · AST-09 · Asset Inspector, Dependency Viewer und Thumbnail-Cache ausbauen](../tasks/AST.md#stu-7e7de28b)
World prefab/cell dependency viewer, actual geometry/material resource keys and cook revisions in bestehendem Asset Inspector.

↳ [STU · P1 · PHY-10 · PHY-P10b · Physics Inspector, Collision Authoring und Debug Draw in vorhandene Views integrieren](../tasks/PHY.md#stu-f1c84b48)
World Studio actual cooked collider shapes, prefab transforms, terrain seam/support und spawn/traversal clearance overlay aus PHY queries.

↳ [STU · P1 · MOV-10 · MOV-P10b · Movement Laboratory, Replay Timeline und Profile A/B in Diagnostics](../tasks/MOV.md#stu-cbbad4f3)
Reproduzierbares World-Fixture + Movement Profile + initial player state + inputs + invariants im vorhandenen Movement Lab speichern und abnehmen.

↳ [STU · P1 · GPL-10 · GPL-P10d · Interaction- und Scenario-Authoring in World/Diagnostics integrieren](../tasks/GPL.md#stu-63211079)
World marker/interaction/scenario authoring an shared prefab and actual gameplay consumer, not editor-only state.

↳ [STU · P1 · CORE-10 · CORE-P10d · Entity Browser, Query Builder und Component Inspector in Studio integrieren](../tasks/CORE.md#stu-ae3351ba)
World Outliner/Prefab Inspector uses public reflection/query, not backend-private ECS stores.

### 🔎 Quellen / Keywords
[`tools/world_editor/document/EditorSession.hpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/document/EditorSession.hpp) · [`tools/world_editor/ui/EditorPanels.cpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/ui/EditorPanels.cpp) · [`tools/world_editor/ui/studio/StudioPanels.cpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/ui/studio/StudioPanels.cpp) · [`tools/world_editor/viewport/MeshPicking.cpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/viewport/MeshPicking.cpp) · [`tools/world_editor/viewport/EditorViewport.cpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/viewport/EditorViewport.cpp) · [`tools/world_editor/assets/WorldMeshResources.cpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/assets/WorldMeshResources.cpp) · [`tools/world_editor/document/EditorSession.cpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/document/EditorSession.cpp) · [`tools/world_editor/document/WorldFile.cpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/document/WorldFile.cpp) · [`tools/world_editor/tests/EditorContracts.cpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/tests/EditorContracts.cpp) · [`tools/world_editor/construction/WallTool.cpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/construction/WallTool.cpp) · [`tools/world_editor/construction/RoomTool.cpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/construction/RoomTool.cpp) · [`tools/world_editor/workspaces/diagnostics/DiagnosticsWorkspace.cpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/workspaces/diagnostics/DiagnosticsWorkspace.cpp) · [`engine/include/novacore/assets/AssetStreamer.hpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/include/novacore/assets/AssetStreamer.hpp) · [`tools/assets/lore_maps/nysa_terrain.py`](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/tools/assets/lore_maps/nysa_terrain.py) · [`tools/assets/lore_maps/nysa_biome.py`](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/tools/assets/lore_maps/nysa_biome.py) · [`tools/world_editor/ui/studio/StudioShading.cpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/ui/studio/StudioShading.cpp) · [`game/src/dev/DevRangeRenderScene.cpp`](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/dev/DevRangeRenderScene.cpp) · [`game/src/world/NysaEditorMap.cpp`](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/world/NysaEditorMap.cpp) · [`tools/world_editor/project/PlaytestLaunch.cpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/project/PlaytestLaunch.cpp) · [`docs/NOVACORE_STUDIO_LAUNCHER.md`](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/docs/NOVACORE_STUDIO_LAUNCHER.md) · [`tests/nysa_editor_map_tests.cpp`](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/tests/nysa_editor_map_tests.cpp)

Keywords: WLD, WorldDocument, Prefab, World Cells, Scene Hierarchy, Mesh Collision, Source Protection, Nysa, Frontier, Helion, Terrain, Foliage, Studio.

---

<a name="kapitel-21"></a>

## 🎧 AUD · Development · Advanced Audio Engine

**Geplant** **Audit 06.12.2026**

> **📌 Arbeitsstand**
>
> 6 neue kanonische Novacore Studio-Tasks · 0/6 abgeschlossen. Sämtliche Implementierungs-/Abnahmeaufgaben offen; die bereits vorhandenen Audio Contracts sind separate Evidenz.

- **Neue Tasks** · 6
- **Neue Subtasks** · 30
- **Offene neue Tasks** · 6

- **AUD Aufgaben dieses Projekts · 0/6** · 0 %

### 🛠️ Gemeinsames Audio Authoring statt zweitem Editor-Mixer

Tatsächlicher `tools/world_editor/CMakeLists.txt` registriert bestehende Character- und Diagnostics-Workspace-Module, keinen eigenständigen Audio Workspace. Zunächst Content Browser, Character/Animation Timeline, World Inspector und Diagnostics erweitern. Ein späterer vollständiger Audio Workspace bleibt ein UX-Kandidat und erfindet keine zusätzliche Top-Level-Hierarchie im Nexus. Preview nutzt dieselbe Novacore AudioEngine/Decoder/Mixer/Spatializer und dieselben AST Revisionen wie Game; eigener Preview Scope/Bus, Stop/Cancel bei Auswahlwechsel/Shutdown. Kein neuer Studio-only Mixer oder Acoustic Solver.

- Content: Sound Browser, echte Waveform/Peak/Duration, Source/rights/codec/rate/channels/loop/load policy, Variant-/Loop-Point-Authoring, Import/Reimport via AST, sichere Preview.
- Sound Event Designer: versioniertes `SoundEvent` (id, bus, playback, spatialProfile, variants, typisierte Parameter), SurfaceType- und ANM/GPL-Marker-Referenzen, Graph Compiler/Schema-Prüfung, kein beliebiger unsicherer Runtime-Code. Beispiel `character.footstep.concrete` → `world.character` → one_shot → contact profile → zwei authored Varianten; nur Vorschlag, nicht vorhandene Definition.
- Mixer/Spatial: Bus-Tree, Gain/Mute, Sends, DSP Chain, Peak/RMS, Distance Curve, Listener-/Emitter-Preview, Stereo/HRTF/Mono. Kein fiktives Live-Meter; unbekannte Werte ausdrücklich als nicht gemessen.
- World: Emitter, Acoustic Region/Material, Room/Portal/Reverb, Door State, Ambience; tatsächliche Geometry/Query Results separat von Collision anzeigen. Optional Bake/Probe Revision und Cell Residency. WLD/PHY-Verträge und CORE Reflection nutzen.
- Diagnostics: Event ID/Source/Life, accepted/queued/scheduled/mixed/dropped, Voice/Virtual/Tail, Device State, Underrun, Queue High Water, DSP/Acoustic/Decode Time und Memory, Export mit Revisionen/Hardware. Audio-Settings und Accessibility im tatsächlichen Game prüfen.

**Roundtrip:** Sound importieren → Event/Surface/Bus/Spatial Profile anlegen → Emitter in World platzieren → Preview → Undo/Redo → Save/Reopen → AST Cook → Game mit derselben Revision und event identity starten → reale Ausgabe/Trace/Hörtest prüfen. Existing native roundtrip failure bleibt offen, nicht als Audio-Bug behaupten. Native Windows/Linux, HiDPI, focus/device selection und Owner-Gates gesondert.

### 🔬 Belegte Ausgangslage und Revisionskette

Engine `b1d639714f68d0d472e1cf8e9c56786522a390ef` · Game `2abcee7e51987c221c7bb60c9b6f2874d54ce116` · Game/UI-Pin `4957f2de14a10a8a49c74bc18d77e3904e5375bf` · Audit 06.12.2026. Nur Quellcode-/vorhandene CI-Evidenz, keine neue Implementierung, Geräte- oder Hörabnahme.

- Engine-Audio-Header und CPP sind auf Main und dem Game-Pin **bytegleich**: `AudioOutput.hpp` Blob `253e504ecf81dcf761dcdb0fb8534741096e1815`, `AudioOutput.cpp` Blob `0b5865fa7849234542309f0ed90511e84930484c`. Das bestätigt nur diese Dateien, nicht identische SDL-/Build-/Hardware-Konfigurationen.
- `nemisis_game_audio_tests` bestand in den veröffentlichten Headless-Job-Logs vom **04.12.2026** unter Ubuntu Clang (0,01 s) und Windows MSVC (0,04 s); beide Suites 59/59. Laufzeit des Tests ist keine Audiolatenz. Quellen: [CI Ubuntu Job 145109750763](https://github.com/YoungJibbit95/Nemisis/actions/runs/47352905805/job/145109750763) · [CI Windows Job 145109750548](https://github.com/YoungJibbit95/Nemisis/actions/runs/47352905805/job/145109750548).
- CMake registriert `nemisis_game_audio_tests` ohne `--device`. `deviceSmoke()` ist separater Testpfad: Open, vier Silence-Voices, gleichpriorisierte Ablehnung, höhere Priority, Play/Close/Reopen. Er wurde hier nicht neu ausgeführt; auch die CI-Nachweise bestätigen ihn nicht.
- Native Studio CI bleibt gesondert offen: [Run 47352905858](https://github.com/YoungJibbit95/Nemisis/actions/runs/47352905858), „Editor exited before construction“. Keine Audio-Ursache daraus ableiten.
- `vcpkg.json` deklariert miniaudio; Integrations-README beschreibt Paketverfügbarkeit, nicht laufenden Consumer. Kein produktiver miniaudio-, HRTF-, Acoustic- oder Voice-Chat-Consumer nachgewiesen. [`vcpkg.json`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/vcpkg.json) · [`docs/integrations/README.md`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/docs/integrations/README.md).

---

### AUD-11 · Studio Audio Authoring

Content-/World-/Diagnostics-Views, SoundEvent und tatsächliche Preview.

- **Neue Aufgaben · 0/5** · 0 %

↳ [STU · P1 · AUD-11 · AUD-P10a · Sound Browser und Waveform Preview in bestehenden Content-Bereich integrieren](../tasks/AUD.md#stu-402cb1ef)
Kein Audio Workspace in Editor-CMake nachgewiesen. Bestehende Content-/Diagnostics-Views erweitern.
Abnahme: AUD-T29–30, T35: kein unabhängiger Studio-only Decoder oder Mixer.

**Konkrete Schritte:**
- AST SoundAsset Types und Provenance/Format/Memory/Revision im vorhandenen Browser anzeigen
- Preview über dieselbe AudioEngine und eigene Preview Scope/Bus steuern
- Waveform, Clipdauer, Loop Points und Peak aus tatsächlichen Assetdaten ableiten
- Stop/Cancel bei Auswahlwechsel und Editor Shutdown testen
- Invalid Import/Reimport und Save/Reopen mit tatsächlicher Audio Revision prüfen

↳ [STU · P1 · AUD-11 · AUD-P10b · Sound Event Designer und Surface-/Action-Mapping authoren](../tasks/AUD.md#stu-0c25fcd6)
SoundEvent Asset ist Zielvertrag; vorhandene Animation Timeline/Inspector erweitern.
Abnahme: AUD-T23, T25, T35: authoring-to-runtime Parität.

**Konkrete Schritte:**
- Typisierte SoundEvent Definition mit Bus/Variants/Spatial/Profile/Parameters über CORE Schema bearbeiten
- Surface- und Action-Marker-Referenzen zu ANM/GPL/PHY sichtbar machen
- Unbekannte IDs, ungültige Graph-Zyklen und Parameter ablehnen
- Undo/Redo und Save/Reopen mit AST Candidate Revision organisieren
- Echtes Preview-/Game-Event mit derselben Definition und ID abspielen

↳ [STU · P1 · AUD-11 · AUD-P10c · Mixer-, Attenuation- und Voice-Inspector in Studio integrieren](../tasks/AUD.md#stu-9861331c)
Keine Audio-spezifischen Mixer Tools im untersuchten Editor-CMake.
Abnahme: AUD-T18–20, T32–35: tatsächliche Daten, keine dekorativen fiktiven Live-Werte.

**Konkrete Schritte:**
- Bus Tree, Gain/Mute/Send und DSP-Profile mit Schema-Validation anzeigen
- Distance Curve und Stereo/HRTF Preview im sicheren eigenen Scope konfigurieren
- Tatsächliche Physical/Virtual Voice Counts, Drop-Gründe und Metering anzeigen
- Preview-Gain-Ramps und Graph-Publication an Blockgrenzen prüfen
- Persistenz, Undo und Game-Consumer der Mixer-Definition testen

↳ [STU · P1 · AUD-11 · AUD-P10d · Acoustic Region-, Emitter- und Room-Authoring in World Workspace integrieren](../tasks/AUD.md#stu-b3a7c3d8)
Bestehender World Workspace und geplante WLD Region-/Room-Verträge bleiben kanonisch.
Abnahme: AUD-T26–28, T35: World-/Audio-Revisionen konsistent, kein eigener Studio-Acoustic-Solver.

**Konkrete Schritte:**
- Emitter, AcousticMaterial, Room, Portal und Ambience Region über World Inspector konfigurieren
- Akustische Geometry separat von Physics Collision visualisieren
- Listener Preview, Türzustand und tatsächliche Reverb/Direct Results anzeigen
- Bake/Probe-Revision und Residency-Diagnostics bei optionalem SDK-Pilot anbinden
- World Save/Reopen und tatsächlichen Playtest mit validierten Audio Definitions prüfen

↳ [STU · P1 · AUD-11 · AUD-P10e · Audio Diagnostics in bestehende Trace-/Memory-Ansichten einbinden](../tasks/AUD.md#stu-cabfb3db)
Audio_queued ist nur Queue Acceptance; Editor besitzt bereits Diagnostics Workspace.
Abnahme: AUD-T34–35: Diagnostics bis zur zuständigen Runtime-Phase nachvollziehbar.

**Konkrete Schritte:**
- Event Timeline mit Source/Life und scheduled sample time anzeigen
- Device State/Block Size, Voice Pools, Queue High-Water und Underruns darstellen
- CPU/DSP/Acoustic/Decode und Memory getrennt anzeigen
- Trace Export mit exakten Revisions- und Hardwaredaten integrieren
- Unverfügbare Messdaten ausdrücklich als nicht gemessen markieren

---

### AUD-12 · Production Acceptance

Offline/Device/Hörtests, 6v6, Soak, Performance, Studio-to-Game.

- **Neue Aufgaben · 0/1** · 0 %

↳ [STU · P0 · AUD-12 · AUD-P10g · Audio Studio-to-Game-Roundtrip und native Owner-Abnahme durchführen](../tasks/AUD.md#stu-9c036666)
Native Studio Roundtrip war separat fehlgeschlagen (Editor exited before construction); kein nachgewiesener Audio-Roundtrip.
Abnahme: AUD-T35–36: kein grünes UI-/Hardware-Gate allein durch statische Workspace-Validierung.

**Konkrete Schritte:**
- Bestehenden nativen Roundtrip-Blocker mit kanonischen Studio-Tasks klären
- Sound importieren, Event/Surface/Bus/Spatial Profile und World Emitter authoren
- Save/Reopen, Cook und tatsächlichen Playtest über identische Runtime durchführen
- Preview und Spiel per Event-Trace, Asset Revision und physischer Wiedergabe vergleichen
- Native Windows/Linux, HiDPI, Device-Lifetime, Undo und Owner-Gate dokumentieren

### Pflegecheck

- [ ] Exakte Engine-/Game-/Backend-Revision vor Implementierung aktualisieren
- [ ] Keine allgemeine Zweitregistry / Worker-/Event-Runtime erzeugen
- [ ] Neue Tests ausführen und tatsächliche Evidenz im Devlog erfassen
- [ ] Device-/Hör-/Owner-Abnahme ausdrücklich getrennt halten

### Quellen & Keywords (AUD)

[`tools/world_editor/CMakeLists.txt`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/CMakeLists.txt) · [`game/src/audio/GameAudio.cpp`](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/audio/GameAudio.cpp) · [`game/include/nemisis/audio/GameAudio.hpp`](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/include/nemisis/audio/GameAudio.hpp) · [`engine/include/novacore/platform/AudioOutput.hpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/include/novacore/platform/AudioOutput.hpp) · [miniaudio Manual](https://miniaud.io/docs/manual/) · [Steam Audio C API](https://valvesoftware.github.io/steam-audio/doc/capi/) · [`tests/game_audio_tests.cpp`](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/tests/game_audio_tests.cpp)

Keywords: AUD, Audio Engine, Events, Sample Clock, Voice Lifetime, Surface Audio, Spatialization, HRTF, Acoustics, Mixer, Studio.

---

<a name="kapitel-22"></a>

## 🛠️ Fachanalyse 12 · Novacore Studio

**Ziel:** Native, hochwertige Entwicklungsumgebung auf den tatsächlichen Novacore-/Nemisis-Verträgen. Nicht nur neue Panels, sondern bearbeitbare, versionierte Daten, die das Spiel wirklich lädt und auswertet. Fachanalyse 06.12.2026; Dokumentation 07.12.2026. Alle STU-Implementierungs- und Abnahmeaufgaben sind offen.

> **Leitentscheidung · gemeinsame Infrastruktur statt Editor-Rewrite**
>
> Dear ImGui behalten und über Studio Components, DocumentManager, Transaktionen, Preview- und Playtest-Services erweitern. Nemisis behält seine eigenen Game UI/Gameplay Owners. CORE, AST, PHY, MOV, NET, SRV, ANM, GPL, WLD, AUD und RND bleiben kanonisch; Studio ist deren Authoring- und Diagnostics-Consumer. Kein zweiter Motor, Mixer, Renderer oder Cooker.

### 🔎 Tatsächlicher Stand und Revisionsvertrag

Engine Main `b1d639714f68d0d472e1cf8e9c56786522a390ef` · Game Main `2abcee7e51987c221c7bb60c9b6f2874d54ce116` · beide Game/UI-Pins `4957f2de14a10a8a49c74bc18d77e3904e5375bf`. Code-Audit, keine neue Ausführung. Main, gepinnter Consumer und tatsächliche Abnahme getrennt halten.

- **Unterstützte aktive Workspaces** · 5
- **Sample Bay World Objects** · 17
- **Asset Catalog Records** · 171
- **Native CI erfolgreich beendete Schritte** · 6/8

C++23, SDL3, Vulkan, optionales Dear ImGui 1.91.9b-docking (immutable Pin `4806a1924ff6181180bf5e4b8b79ab4394118875`). Engine-Target `novacore_world_editor`, standardmäßig `NOVACORE_BUILD_WORLD_EDITOR=OFF`; `NOVACORE_EDITOR_IMGUI=OFF` default, bei Aktivierung SDL3/Vulkan/glslc erforderlich; `NOVACORE_REQUIRE_EDITOR_NATIVE` striktes Capability-Gate. Native Studio verweigert Null-Renderer. SDL3-ImGui-Platform-Backend, kein ImGui-Vulkan-Backend; Engine rendert validiertes UiDrawData. Initial Window 1280×800, Minimum 960×540. Native Workspaces/Keys: World `world`, Character `character`, Skeleton & Animation `animation`, Content `content`, Engine Diagnostics `diagnostics`.

- **Map & World** · WorldDoc, Box/Mesh/Marker, TRS, Gizmo, Surface Placement, Construction, Texture, Save/Play Map
- **Character** · Import eines Skins, Rig/Joint/Socket Inspection, Working Pose, Grip Profile, Orbit/Stage
- **Animation** · Importierte Clips/Tracks, Bind Pose, Play/Pause/Loop/Scrub, Key-Marker-Inspection
- **Content** · Manifest View, Filter, Folder, Thumbnails, Dependencies, echte Mesh Preview und Placement
- **Diagnostics** · 180 Frameintervalle, CPU/GPU timings, resources und project/device
- **Planned workspaces** · Sechs Labels in Roadmap-Popup, nicht sechs funktionierende Editoren: Rigging & Item Attachment, First Person Editor, Third Person Presentation, Materials & Lighting, Gameplay Studio, UI & Menu Editor

Frühere Owner-Referenz-Views bleiben erhalten. Die fünf unterstützten Workspaces sind nicht mit fünf vollständig abgenommenen Produktionswerkzeugen gleichzusetzen. Zusätzliche Tabs erst nach Consumer-Slice und Owner-Entscheidung; Audio-/Physics-/Network-Werkzeuge zunächst in vorhandene Views integrieren.

### 🚨 Native CI · konkreter P0-Befund

**Startup-Blocker offen**

CI 04.12.2026, Nemisis [Run 47352905858 / Job 145109749214](https://github.com/YoungJibbit95/Nemisis/actions/runs/47352905858/job/145109749214), `tools/studio/Run-StudioValidation.py` führt Linux/X11/Xvfb + lavapipe Suites sequentiell aus, bricht beim ersten Fehler ab. Sechs Schritte erfolgreich beendet, Construction beim Start abgebrochen, Workspace-Suite nicht erreicht. Aus Runner-Code und Log-Reihenfolge abgeleitet, nicht neu ausgeführt.

- [x] studio-project-smoke · historischer erfolgreicher Schritt
- [x] studio-project-roundtrip · historischer erfolgreicher Schritt
- [x] editor-roundtrip · historischer erfolgreicher Schritt
- [x] studio-roundtrip · historischer erfolgreicher Schritt
- [x] studio-asset-preview · historischer erfolgreicher Schritt
- [x] studio-placement · historischer erfolgreicher Schritt
- [ ] studio-construction · Startup fehlgeschlagen
- [ ] studio-workspaces · nicht erreicht

```text
[error][platform] x11 not available
A real SDL3/Vulkan backend is required. No fallback editor.
RuntimeError: Editor exited before construction
```

Fehler vor Window-/Readiness-Phase und vor Construction-Interaktion; kein nachgewiesener Wall-/Room-Algorithmusfehler. Endgültige Ursache für fehlendes X11 ist offen. Reproduzieren mit identischer Revision, Xvfb/DISPLAY/Xauthority, SDL-Driver, Vulkan ICD, Device und Validation Layer. Startup-Phasen, Exit, Timeout, Logs und vorhandenes Diagnose-Artefakt [15850853756](https://github.com/YoungJibbit95/Nemisis/actions/runs/47352905858/artifacts/15850853756) getrennt erfassen. Keine Tests durch Null-Renderer, reduzierte Ready-Bedingungen oder verdeckte Skips grün machen.

### 🔗 Main vs. tatsächlich gestarteter Consumer

`StudioDrawData.cpp` bytegleich auf Main und Pin. `EditorSession.cpp` Main ergänzt setMeshCollision und Schema-4-Vertrag. `StudioPanels.cpp` Main ergänzt Movement Collision (Asset Default, Box Collider, Off). `EditorApplication.cpp` Main ergänzt indexedDraws>0 im Character-Probe. Schema-4 Export auf Main beweist keine Game-Pin-Unterstützung; WLD-F01, vorhandene #128-Kandidaten- und Pin-Aufgaben bleiben kanonisch. Keine automatische Pin-Migration. `Launch-NovaCoreStudio.ps1` und `Launch-WorldEditor.ps1` schützen durch exakte SHAs, gleiche Engine/UI-Pins, Reachability, clean detached worktrees, Build-Stamps, Executable SHA256 und Offline-/Candidate-Labels. Game- und Engine-Source nicht unkontrolliert ersetzen.

---

### 🧱 STU-01–02 · Lifecycle, Documents und Transaktionen

`EditorApplication.cpp` (379 physische Zeilen) ist der tatsächliche native App Loop. Er erzeugt Window, Renderer, StudioUi, AssetBrowser, AssetPreview, CharacterPreview, WorldMeshResources, Controls und NativeServices. Frame: Platform Poll → File Dialogs/Playtest/Close → UI/Docking/Capture → Input/Gestures → Resource Refresh → RenderFrameInfo → Vulkan Submit → Readiness/Probes. Vorhandenes Executable/CLI beibehalten, schrittweise Services extrahieren. CORE-Service-/Job-/Shutdown-Verträge konsumieren, kein neuer Core. `EditorSession.hpp` ist SDL-/Renderer-unabhängig, aber öffentlich veränderlich: WorldDoc, selected, status, source/output/game, original project map source, request, history/cursor/revisions, numeric, drag, pendingMesh, gizmo/wall/placement, documentGeneration. Ziel: ProjectService, DocumentManager, CommandService, WorkspaceRegistry, ViewportService, PreviewService, AssetService, PlaytestService und DiagnosticsService.

Document ≠ Workspace ≠ Preview. DocumentId/DocumentTypeId/AssetGuid + source/working/saved revision. Dieselbe Character Definition in mehreren Workspaces referenzieren statt kopieren. Persistent: World, Prefab, Character, Rig, Animation, Material, Gameplay, Audio, UI. View: Layout, Selection, Search, Camera, Tool state. Transient: Working pose, runtime preview state, pending drag. EditorCommand: command ID, document ID, expected revision, typed payload, transaction group. CORE Reflection liefert stable field IDs, unit, range, type, default, read-only, asset kind und Schema Validation. Inspect/Author/PreviewEdit/RuntimeCommand trennen; keine direkte Mutation autoritativen Match-State.

- **Begin** · Ausgangswert, Selection und DocumentRevision erfassen
- **Preview** · Vorläufige sichtbare Änderung, kein persistenter Commit
- **Validate** · Fachliche Schema-/Dependency-/Capability-Prüfung
- **Commit** · Genau eine zusammengehörige Transaktion mit Undo/Redo
- **Publish** · Neue Working Revision, betroffene Views und Dependency Deltas aktualisieren

Heute World Edit mit ObjectDelta (index, before/after), Selection, Schema/Revision; 128 History Edits. appendObjects() speichert vollständige Raumgruppe als einen Edit. executeDocumentCommand() dispatcht einige Aktionen, weitere UI-Pfade mutieren State direkt. WLD-10 · WLD-P03d bleibt für Save/Source-Revisionsprüfung, History Bytebudget und Recovery kanonisch. STU generalisiert den Vertrag über Document Types; keine zweite History-Datenbank. Große atomare Änderungen explizit budgetieren, keinen Teilcommit; Undo branch, redo, coalescing und cancellation testen. Multi-Selection-Task bleibt dieselbe ID.

**Dirty/Safe Save:** WorldFile bounded reader (64 MiB World JSON), Candidate doc, sibling staging directory und vollständig geschlossene Datei vor Rename. Kein externer Source-Revision-Check. `NativeServices::mayClose()` prüft nur Map dirty; Grip besitzt eigenen dirty_. Catalog revision in `CharacterGrip::discover()` kann working/dirty zurücksetzen. P0: Map clean + Grip dirty, Close/Open/Projectwechsel und Save Failure testen. Save/Discard/Cancel pro Dokument, keine silent discard/overwrite. Temporäre Working Pose explizit transient. Canonical source / working copy / autosave / cooked output / preview output / immutable published package trennen. Source Hash/Revision vergleichen; Konflikt über Save Copy, Reload oder späteren kontrollierten Merge. Recovery in separate Datei; keine heimliche Wiederherstellung. SDL Dialog Callback in Mailbox kopieren, RequestId + DocumentId + expected revision prüfen, nie fremde Thread-Mutation.

---

### 🎨 STU-03 · UI Framework, Design System, Layout und Input

**Entscheidungskandidat:** Dear ImGui als technische native Editor-Oberfläche behalten. Eigene wiederverwendbare Components statt Framework-Rewrite. Qt nur später bei belegtem Bedarf (Desktop-/Accessibility-/Multiwindow-Contract, Lizenzprüfung); kein sofortiger Web-/Qt-Rewrite. ImGui-Types bleiben editor-only. Pinned internal DockBuilder in Layout-Modul isoliert. ImGui-Version erst nach eigenen Tests aktualisieren.

Heutiges Theme: Font 16 px (Windows Segoe UI, Linux DejaVu Sans, macOS Arial, Default-Fallback), Window Padding 10×8, Frame Padding 8×4, Item Spacing 7×5, Indent 16, Scrollbar 12, Docking Separator 3, Rounding 3. Näherungsweise Palette #1A1A22 Background, #14141C Panel, #22232C Raised, #383647 Hover, #4E2F74 Active, #B582F5 Accent. Gemeinsame Typography/Spacing, kompakte Chrome/Toolbar, klare Focus/Hover/Disabled/Selection/Error/Empty States. PropertyRow (unit/default/reset/error), NumericField (from_chars, vollständige endliche Zahlen, max 63 chars, Enter commit), VectorField, AssetPicker, ComponentSection, SearchableTree, virtualized list, TaskProgress, Graph/Timeline. Keine Statusfarbe als einzige Information; keine Mockwerte oder dekorative Controls als echte Funktionen. Designreview am echten native Editor.

Dockspaces pro Workspace mit festen IDs, KeepAlive inaktiver Layouts. World Default 20% links, 28% der verbleibenden Fläche rechts, 24% der mittleren Höhe unten; Animation 36% unten. Explizite persönliche ini, keine Projektdaten. Versionierte Layoutprofile: stable workspace/panel IDs, visibility, sizes, UI scale, migrations, corrupt/missing panel fallback. Logische Window- und Drawable-Pixelgröße getrennt; Viewport input erst nach erfolgreicher Submission neuer Region. Dynamic DPI/FontAtlas/Style-Rebuild nicht vollständig nachgewiesen; keine blinde Übernahme neuer ImGui APIs auf altem Pin. 960×540, 1280×800, 1920×1080, 1440p, Ultrawide/4K, 100/125/150/200% DPI und echte Monitorwechsel prüfen. Fonts/IME/Unicode/Fallback, Scissor und Picking zusammen prüfen.

InputRouting kennt camera, dragging, numeric, help, panel navigation. Focusverlust cancelt/suspendiert, Workspace-Switch und Asset Preview blockieren World-Input, resized dock region erst nach Submit gültig. StudioEventQueue: 2048 pending, consecutive motion coalescing, kopierter text input, mutex, Watch filtert Engine Queue nicht. Overflow beendet UI build. Ziel: sichere Recovery mit cancel, release capture, resync held state, stale input discard nach Kategorien, frischer gesture begin; kein Datenverlust oder stilles Weitereditieren. Gemeinsame Gesture State Machine Idle/Select/Navigate/Transform/Placement/Graph/Timeline/Modal, exklusiver Owner, Begin/Update/End/Cancel. Bestehende Keymap und InputContracts erhalten.

---

### 🖼️ STU-03–04 · UI Geometry, GPU Lifetime und Preview Runtime

`StudioDrawData.cpp` übersetzt ImDrawData in `render::UiDrawData`: premultiplied RGBA8, positions/UV, 32-bit indices, VtxOffset, ordered draw commands und clip rects. Reject unknown texture IDs/callbacks/invalid indices/nonfinite data. Nur Font- und Thumbnail-Atlas-ID. Engine `UiDrawData::valid` zusätzlich prüft bounds. Limits 1.000.000 vertices / 3.000.000 indices / 10.000 commands / 4096² texture; Vulkan UI descriptor pool 256. Kein Nachweis akzeptabler Performance bei Limits. Modell `20 B vertex + 4 B index` (tatsächliches sizeof noch prüfen) × frame slots; ohne Kapazitätsreserve und Texture memory. Shared_ptr Texture Sources je Frame Slot bis Fence; GPU-Ressourcen nur im Renderer. `VulkanUiRenderer::upload` temp staging + submit + `vkQueueWaitIdle(queue)`; per-slot buffers wachsen und map/unmap copies. RND-02 Scheduler und RND Retirement für UI Texture/Target handles integrieren. Cold/Warm upload, descriptor exhaustion, font rebuild, invalid draw/texture, fractional scissor, swapchain/device loss prüfen.

Aktuell ein zentraler 3D-Viewport pro aktivem Workspace. AssetPreview::makePreviewFrame passt Camera an Dockregion im gesamten Fenster an; keine allgemein unabhängigen Offscreen-Szenen. Ziel: ViewportId, PreviewWorldHandle, Camera, projection, target/extent, shading profile, input + shown revision. Erst ein echter offscreen Asset Preview, danach Orthographic/First Person/Material/Thumbnail/UI-Preview; 2/4 views nur budgetiert. 1080p RGBA16F ~15,8 MiB + D32 ~7,9 MiB = ~23,7 MiB je View, vier ~95 MiB reine Bufferdaten; ohne MSAA, history, post/Gbuffer, zusätzliche slots/allocator. Keine gemessenen VRAM-Werte. Dirty rendering, inactive suspension, passende extent, korrekte target sampling/clip. RND besitzt GPU-Targets und Completion, Studio nur Requests und Presentation.

Preview Runtime verwendet immutable authoring snapshot + isolierte Runtime World, World/Entity IDs und Lease. Preview Clock/Step/Pause getrennt, transient runtime changes nicht automatisch in authored doc übernehmen. Kein vollständiges Embedded Match PIE als P0; externen Playtest zuerst absichern. Preview darf nur tatsächliche gemeinsame PHY/MOV/ANM/GPL-Systeme verwenden.

---

### 📦 STU-05 · Content und asynchrone Preview Requests

`AssetBrowser` ist View auf bestehendes `AssetManifest`, kein zweiter Asset Registry. Root/path validation, 4 MiB manifest, 20.000 records limit, filter cache nach catalog revision/query/kind/tag/folder, ImGuiListClipper, Dependency links. NCTH1 Thumbnail sidecar: 40×40 RGB tiles, max 1024, 32 cols, 1280×1280 RGBA8 atlas max 6,25 MiB (reiner Payload). 171 tatsächliche Catalog Records: 148 Mesh, 20 Texture, 2 Material, 1 Scene. Import/preview synchron in AssetPreview::open und CharacterPreview::open; `WorldMeshResources::refresh` im Frame scannt World Objects und ensure lädt fehlende Ressourcen. Limit 256 distinct resource keys, material/tiling variants. Import/Freeze-Risiko, nicht gemessen.

- **Request** · Asset GUID, ContentRevision, Document/Project/PreviewSession und RequestId
- **Background** · AST IO/Decode/Validation über CORE Job Scope, Cancellation
- **GPU Ready** · RND Upload am affinen Publish Point mit Byte-/Zeitbudget
- **Publish** · Nur noch aktuelle Resultate; vorherige gültige Preview bis Erfolg behalten
- **Retire** · CPU Leases und GPU Completion; stale Ergebnisse und Jobs kontrolliert verwerfen

AssetPreview::open same ID early return; CharacterPreview resume same ID poseReady; vollständigen ContentRevision-Contract ergänzen. A→B→A, Reimport gleicher GUID, workspace/project switch, close, stale completion und GPU error. WorldMeshResources Dirty Dependency Delta statt full scan; vollständigen Refresh als Referenz behalten. AST Geometry/Material-Trennung und RND Scene Extraction verwenden. AST-09 Import Wizard und Inspector bleiben bestehende Tasks. Content Actions für Import/Reimport/Cook/Validate, progress, missing/dependency/provenance, GUID-rename/redirector, bounded thumbnail cache; keine zweite Source Registry. Save/Reopen, Cook und echter Game Consumer sind Abnahme.

---

### 🌍 STU-06 · World & Construction Authoring

Nysa Sample Bay `configs/maps/nysa-sample-bay.world.json`, Schema 2, 17 Objects = 12 Boxen + 4 Meshes + 1 Marker; Default Launcher Sample. WLD-Piloten Frontier Yard (68 Meshes, 24 IDs, 12 blocking boxes, 1 spawn) und Nysa (414 projected objects laut Testvertrag) behalten. World Designer besitzt bereits TRS, Gizmos, Drag/Drop, Surface Placement, Wall/Room, Undo/Redo, Texture und Play Map; keine neue unabhängige Map Runtime. WLD bleibt Owner für Hierarchy/Prefab/Construction Definitions, Terrain/Foliage, Cells, Gameplay Markers und schema-aware Save. CORE Transform/Reflection, PHY tatsächliche Collider, AST Cooker, RND instances/targets. STU gemeinsame UI Components/Selection/Transactions, echte Collider-/Cell-/Validation-Views. Vorhandene WLD-10 und WLD-12 Aufgaben verknüpfen. Kein Auto-Overwrite kanonischer `.map` beim Cook. Exakte World-Package-Revision und getrennte Playable/Visual Bounds. Physische Gameplay-Clearance prüfen.

### 🧍 STU-07 · Character Controller Designer, Rigging und First Person

Character Workspace kann importiertes Rig/Clips, Skeleton search, materials, Sockets, Working Pose und Grip Preview. CharacterPreview Session hält imported data immutable; Drag ändert lokale Joint Translation in temporärer Working Pose, bind/clip reset kann diese zurücksetzen. Genau ein Skin, multiple skin palettes werden abgelehnt. `skinGltfMesh()` CPU + updateMeshResourceVertices; suspend stoppt Playback, gibt GPU handle frei, behält CPU Session; resume registriert erneut. ANM GPU-Palette/PoseRevision als gemeinsamer Consumer, CPU-Referenz/Fallback erhalten. Keine ungeprüfte Multi-Skin-Freigabe. Clip-/Joint-/Skinning-Diagnostics aus echter Runtime.

**Owner-Ziel:** Character Controller technisch über Drag/Drop, Toggles, Presets und Slider zusammensetzen. Typisierte Character Document references: Archetype, Render Mesh, Rig, Character Motor, Capsule/Stance, Ground/Air Profile, Movement Abilities, Attributes/Effects, Equipment Slots, Animation Graph, First-/Third-Person, Audio Profiles. Required/exclusive constraints (Motor braucht Collision, nur ein Owner, gültige Ability/Animation/Authority Profiles), CORE Reflection und GPL definitions. Keine eigenständigen UI-Werte, die der Motor ignoriert. Gemeinsame MOV-10 und GPL-10 Aufgaben behalten; Profile A/B im Movement Laboratory mit tatsächlichem Motor, Input sequence und contacts/state/replay vergleichen. Erst existierendes Profil ohne Verhaltenänderung migrieren.

Grip: `CharacterGrip::discover` liest `configs/characters/*.grip.json`, gemeinsamer `loadGripProfile`, hand joint/socket, item marker, clip, translation/rotation, Save/Revert; `gripAttachmentPose()` gemeinsam. Kein allgemeiner Game-Consumer nachgewiesen; ANM-P07b und #128 Grip-Consumer-Gate bleiben maßgeblich. First-Person-Preview über tatsächlichen Gameplay-/Presentation Eye Frame, Mesh Subsets, Sockets, Action Timeline, IK residuals und PHY clearance; kein zweites Mount-/IK-System. Rig/constraint authoring (joint limits, bind pose, retarget map, finger/pose library) über ANM Schema. Persistent save/reopen/cook und echter Nemisis-Rig/Pose-Roundtrip, physische/Owner-Abnahme.

### 🎞️ STU-08 · Animation Timeline und gemeinsame Graph UI

`CharacterTimeline.cpp`: importierte clip Auswahl, Bind pose, Play/Pause/Loop, scrub, translation/rotation/scale key markers, clipper. Noch kein allgemeiner Keyframe editor. Gemeinsamer TimelineCanvas mit stable track/key/marker IDs, zoom/pan, range select, snap, time units, virtualized rows + visible key range; ANM besitzt interpolation, layers, sync/event, retarget, clip cooking und evaluation. Importierte Clips bleiben immutable, authored Pose/Clip separates Document; Preview transient. GraphCanvas: stable node/port/edge IDs, selection, pan/zoom, search, typed ports, multi-edit, transactions; Adapter für fachliche validation/compiler diagnostics/runtime node identity. Kein generischer UI Graph Interpreter. Erster ANM consumer, danach GPL/Material/AUD nur auf gültigen Schemas. Runtime highlighting bezieht sich auf tatsächliche Evaluation/Reject Reason. 50/250/1000/5000 synthetische nodes, invalid edges, cycles nach jeweiligem Domain Contract, undo/cancel/save/reopen.

---

### 🧪 STU-09 · Material, Shader, Gameplay, Audio und Game UI

StudioShading wirkt auf echten Preview-State: Lit/BaseColor/WorldNormals, Sun azimuth, ambient/fill, PBR tint/key, rim/specular, maps, directional shadow, resolution 256/512/1024/2048, distance 1–150m. Noch kein allgemeiner persistenter Material-/Environment-Editor. RND-/AST MaterialDefinition + parameter schema, MaterialInstance overrides, WorldObject reference. Parameter-basierter Editor zuerst (tatsächlich unterstützte BaseColor, Normal, Roughness, Metallic, Emissive, UV, Surface Type). Offscreen Sphere/Asset-Preview mit echtem PBR. Preview-only state klar kennzeichnen; Save/Reopen/Cook/Shader/Game Consumer. Shader Graph erst nach stabilen typed ports, GLSL/SPIR-V compile, reflection, variant budget/DDC, pipeline publication, last-known-good hot reload. Compiler errors nicht als Erfolg darstellen; kein unbegrenzter Graph beschlossen.

Gameplay Studio: GPL Attributes/Effects, Ability Conditions, Inventory/Equipment, Interactions und Action Events über fachlich erlaubte Operations. Kein beliebiger C++-Code, keine direkte autoritative State-Mutation. Graph- und Runtime-Trace verbindet request → conditions → validation → commit/reject → actual event. Audio Authoring übernimmt AUD-11: Sound Browser, Event/Surface, mixer, Acoustic regions, diagnostics und tatsächlicher AUD Consumer. Keine zweite DSP-/Gameplay-Runtime. Vorhandene Fachaufgaben behalten.

**Game UI ≠ Studio UI:** Nemisis `cmake/RmlUi.cmake`: optional RmlUi 6.1 (Pin `58c751531f4c1a1eb2dc56f409b8e8a323a0c9ad`) + FreeType 2.13.3 (`42608f77f20749dd6ddc9e0536788eaad70ea4b5`), `NEMISIS_ENABLE_RMLUI=OFF`. Regulärer GameMenu/GameApp/UiCanvas Pfad und separate echte Component Gallery, gemeinsame Novacore UiDrawData. Studio bleibt ImGui; Game UI RML/RCSS/typed ViewModels und erlaubte Game Actions, vorhandene settings/loadout owners. Erster realer Screen nach Scope-Entscheidung, nicht Gallery als shipping screen ausgeben. Studio UI Document preview über tatsächlichen RmlUi Consumer und Offscreen Target, resolution/input, focus, reduced motion, fallback glyphs/locales, supported effects. Kein eigener Game HUD in ImGui. Dokumentierte RmlUi Grenzen (rectangular clips, fehlende offscreen layer/filters/masks/backdrop blur) nicht als vollständig unterstützt ausgeben.

### 📊 Historische RmlUi Gallery-Messwerte · keine Studio-Messung

Repository `docs/ui/UI_ROADMAP.md`, 04.12.2026. 1080p CPU (Ryzen 9 5950X Release): idle P50/P95/P99 0,0348/0,0551/0,1111 ms; tab cycling 0,0642/0,3443/0,5518 ms. Separate RTX 3070 Ti GPU overlay runs: idle 0,045056/0,046080/0,047104 ms; tab cycling 0,045056/0,052224/0,054272 ms. CPU 300 frames nach 60 warmup, GPU 900 matched submissions je workload in drei Läufen, getrennte CPU-/GPU-Runs. Historischer Facility HUD trace anderer workload. Keine neue Messung und kein Schluss auf 165-FPS vollständigen Studio-/HUD-/Match-Workload. Eigene native UI, offscreen, upload, first-load, production screen und 4K Kosten messen.

---

### 📈 STU-10 · Gemeinsame Diagnostics und Laboratories

`DiagnosticsWorkspaceState`: 180 frameIntervals, pause/clear, 60Hz guide, CPU/GPU timing validity, resources, project/device. observeSubmission und chart nur Diagnostics Workspace, keine lückenlose zuvor betrachtete World/Character Timeline. Gemeinsame CORE Trace-/Metrics-API unabhängig von sichtbarem Workspace abonnieren. Process, World, Match, Frame/Tick, revision, device, timing validity und source namespace. Studio GPU timings nicht mit Game/Server mischen. Bounded history/export, pause display vs. stop capture, unavailable statt erfundenem 0; delayed GPU timestamps korrekt zuordnen.

- **RND** · Passes, draws, GPU/CPU, VRAM, upload, LOD
- **AST** · Import/cook jobs, DDC, dependencies, residency
- **PHY/MOV** · Contacts, query cost, constraints, motor state, input/replay, first divergence
- **NET/SRV** · RTT/jitter/reconciliation, snapshot/commands, tick deadlines, health und session
- **ANM/GPL** · Pose/IK/skin, ability events, ownership und action reject reason
- **CORE** · ECS, jobs, graph, memory und logs
- **WLD/AUD** · World cells, visibility, stream, voices/DSP/underruns und acoustics

Gemeinsamer Fixture Runner mit IDs, exact revision, initial world/profile, input sequence und expected invariants. Headless/Preview/externer Prozess je fachlichem Consumer; Run/Stop/Step/Compare/Export und correlation. Keine zweite Physics-/Movement-/Network Runtime. Mindestens je ein reales Problem reproduzierbar diagnostizieren.

### 🖥️ STU-11 · Project, Playtest und Agent Tools

`preparePlaytest`: existierende Game-/Map-Datei, kein dirty world; kein vollständiger Manifest-/Readiness-Vertrag. SDL_CreateProcessWithProperties bekommt argv (keine Shell String-Verkettung), NativeServices pollt Exit/2048 Byte stderr tail. `SDL_DestroyProcess` beendet Child nicht automatisch. Explizite Stop/Detach/Confirm, graceful shutdown, bounded wait und kontrollierte Eskalation nur eigener Prozesse. PlaytestSessionId + Project/Build/World/GameplayManifest/mode/ownership. WLD validierte saved map oder temporäre Working-Copy Preview; Game bestätigt tatsächlich geladene Revision und readiness. Kein unbemerkter source overwrite. Externer Playtest zuerst; embedded PIE erst mit isolierter Preview World. NET-/SRV-Mehrprozess-Harness: local host + zwei clients, isolierte paths/ports/user profiles, logs, health, cancel/reconnect/cleanup; keine automatischen externen Deployments.

Project Manifest (vorgeschlagen): schemaVersion, projectId, name, assetManifest, worldRoot, gameAdapter, supported documents/workspaces und capability policy. Vorhandene Pin-Dateien/Launcher bleiben maßgeblich. `main.cpp` setzt process cwd auf projectRoot; zukünftige explizite Project paths/child cwd statt globaler implicit identity. Nemisis CMake injiziert NysaEditorMap.cpp und `NOVACORE_EDITOR_PROJECT_MAP`; statische Extension Registry für Document Types, Property Editor, Importer, Preview, Validation, Workspace und Playtest Adapter. Nysa erster Adapter, byte-preserving roundtrip erhalten. Dynamische Plugins/ABI/Marketplace spätere R&D, kein untrusted code load im ersten Slice. `tools/world_editor` und `novacore_world_editor` nicht sofort umbenennen; bestehende Launcher/Tests erhalten.

Agent CLI: Validate Document, List Dependencies, Import/Reimport/Cook (explizite Ziele), Inspect Rig, Validate Graph, Run Preview Test, Export Diagnostics. Versioniertes maschinenlesbares JSON, errors/exit code, exact revision/hash. Dieselbe Service-Logik wie UI. Echte UI-Tests bleiben separat (native pointer, focus, drag/drop, dialogs, docking/gizmos). Widget Probes liefern IDs/Rect; keine reine fixed pixel automation. Nexus = Planung und Task-Nachweise, Git = Source, Studio = Authoring, CI = Tests, Runtime = Verhalten. Keine behauptete automatische Nexus-Synchronisierung, keine Git-/Nexus-Schreibaktionen ohne Auftrag.

---

### 🎯 STU-12 · Performance und Produktionskriterien

165 FPS im Spiel = 6,06 ms Frameintervall; Studio zunächst 60 FPS als vorgeschlagenes interaktives Referenzprofil. UI Build/Geometry Conversion CPU P99 ≤1,0 ms, unveränderte World Resource Update P99 ≤0,25 ms; Import außerhalb UI hot path, ungeplante blocking GPU uploads im Warm Path vermeiden, null ungültige publizierte Document Revisions, bounded history/preview memory. Nicht gemessen; Hardware/Build/Map/Profile vor Benchmark festlegen. Spätere 120/165Hz Studio-Ziele erst nach Baseline. CPU/GPU/critical path nicht blind summieren. Pointer/Camera/Gizmo latency, cold vs. warm loads, save/undo, startup, cancel und tail latency getrennt.

Benchmark Matrix: World Objects 17/100/1k/10k/50k synthetisch; Catalog 171/1k/10k/20k; Props bis Nysa Layers; rigs verschiedener joints/vertices; Graphs 50/250/1k/5k; tracks/keys; 1/2/4 viewports; 1080p/1440p/ultrawide/4K; DPI 100–200%; Windows/Linux; repeated workspace/load/unload und project switching. Synthetische Größen sind keine heute akzeptierte Leistungskapazität. Headless CPU, native software Vulkan, physische GPU, manuelle Owner-Abnahme getrennt. Bestehende #128, WLD/ANM/GPL/CORE/AUD-Gates bleiben kanonisch.

### 🧭 Zielstruktur (Vorschlag, keine vorhandenen neuen Dateien)

```text
tools/studio/ (spätere Extraktion aus tools/world_editor; aktuelles Executable behalten)
  app/                 StudioApplication, Lifecycle, Services
  project/             Manifest, ProjectService, RevisionCompatibility, Extensions
  documents/           DocumentManager, Transaction, CommandHistory, SaveCoordinator, Recovery
  ui/                  components, inspector, docking, graphs, timeline, theme
  viewport/            ViewportService, Camera, Gizmo, Selection, Input
  assets/              ContentBrowser, ImportService, PreviewRequest, Thumbnail, Dependencies
  workspaces/          world, character, rigging, animation, materials, gameplay, audio, ui_authoring, diagnostics
  laboratories/        movement, physics, network, server
  playtest/            Session, ProcessSupervisor, PreviewSnapshot, Diagnostics
  tests/               CPU contracts, native interaction, consumer fixtures
```

Jede Extraktion hat eine tatsächliche Verantwortung und Consumer-Regression. Keine leeren Dateien, kein Big Bang. Keine neuen UI-/Simulation-Frameworks als Parallelentwicklung. Priorität: Native Reliability → World/Content → Character/First Person → Animation/Material → weitere freigegebene Authoring-Workflows. Weitere Referenz-Views und Owner-Ideen bleiben offen bis Freigabe.

- **Neue native Aufgaben · Novacore Studio** · 38
- **Neue STU-Aufgaben gesamt** · 45
- **Neue STU-Aufgaben abgeschlossen** · 0

---

### STU-00 · Baseline & Native Validation

CI-Blocker, tatsächliche Features, Revisionsnachweise und Cold/Warm-Messungen.

- **Neue Novacore Studio-Aufgaben in dieser Phase · 0/3** · 0 %

↳ [STU · P0 · STU-00 · STU-P01a · Studio Baseline und echte Editor-Workloads erfassen](../tasks/STU.md#stu-0e6eb00f)
EditorApplication.cpp (379 Zeilen), fünf aktive Workspaces; Sample Bay 17 Objekte und Projektkatalog 171 Records. Keine neue Desktop- oder Hardware-Abnahme.
Abnahme: STU-T01–05, T25, T36: belegte Baseline inklusive fehlender Messungen; keine Gallery-Zahlen als Studio-Benchmark.

**Konkrete Schritte:**
- Exakte Engine-/Game-/UI-Pins, ImGui-Pin, Build, Device, Map- und Asset-Hashes erfassen
- CPU UI Build/Conversion, Resource Refresh, Import, Pose/Vertex Update und GPU Pass getrennt instrumentieren
- Kaltstart und Warm Path in Sample Bay, Frontier Yard, Nysa und Character Preview messen
- Native-/Headless-/Software-Vulkan-/physische Geräte-/Owner-Nachweise separat auflisten
- Reproduzierbare Fixtures und maschinenlesbaren Baseline-Report archivieren

**Quellen:** [`tools/world_editor/app/EditorApplication.cpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/app/EditorApplication.cpp) · [`tools/studio/Run-StudioValidation.py`](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/tools/studio/Run-StudioValidation.py) · [`docs/ui/UI_ROADMAP.md`](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/docs/ui/UI_ROADMAP.md)

↳ [STU · P0 · STU-00 · STU-P01b · SDL-/X11-Startup-Abbruch des nativen Construction-Gates diagnostizieren](../tasks/STU.md#stu-a1b082a7)
CI 04.12.2026 Job 145109749214: sechs Schritte erfolgreich beendet, Construction meldet x11 not available vor Readiness; Workspace-Suite nicht erreicht. Ursache der X11-Nichtverfügbarkeit offen.
Abnahme: STU-T01–03: reproduzierbarer grüner vollständiger Native-Lauf; kein Beweis eines Wall-/Room-Algorithmusfehlers aus dem bisherigen Abbruch.

**Konkrete Schritte:**
- Fehler am exakten gepinnten Build mit Original-Runner, Xvfb und lavapipe reproduzieren
- Pro Suite DISPLAY/Xauthority, Xvfb-PID/Exit, SDL Video Driver und Vulkan ICD/Device/Validation protokollieren
- Startup-Phasen Window, Renderer, Font, Catalog und Readiness mit separatem Timeout diagnostizieren
- Nur belegte Ursache korrigieren; kein Null-Renderer und keine abgesenkte Frame-/UI-/Geometry-Prüfung
- Alle acht nativen Schritte einschließlich Construction und Workspace ausführen, Report/Logs/Failure-Artefakt sichern

**Quellen:** [`tools/world_editor/app/EditorApplication.cpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/app/EditorApplication.cpp) · [`tools/world_editor/platform/EditorPlatform.cpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/platform/EditorPlatform.cpp) · [`tools/studio/Run-StudioValidation.py`](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/tools/studio/Run-StudioValidation.py) · [`tests/world/studio_wall_construction.py`](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/tests/world/studio_wall_construction.py) · [`tests/world/studio_workspace_roundtrip.py`](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/tests/world/studio_workspace_roundtrip.py)

↳ [STU · P0 · STU-00 · STU-P01c · Studio Capability- und Revisions-Preflight vor Authoring ergänzen](../tasks/STU.md#stu-1d0b022a)
Beide Game-Pins 4957f2d; Engine Main b1d6397. StudioPanels/EditorSession auf Main mit Schema-4 Mesh-Collision, gepinnter Consumer noch Schema 3. StudioDrawData bytegleich; Character-Probe Main prüft zusätzlich indexedDraws.
Abnahme: STU-T04–05: inkompatibler Consumer sichtbar abgelehnt; kein automatischer Repin.

**Konkrete Schritte:**
- Bestehende Launcher-/WLD-Schema-Gates statt separatem Pin-Wechsel nutzen
- Editor-/Engine-/Game-/Cooker-Build Identity und unterstützte Schema-/Workspace-Features abfragen
- Read-only/kompatible Arbeitskopie oder explizite Migration für nicht unterstützte Feature-Kombination anbieten
- Schema-4 Save/Reopen und echte Collision im Game-Pin-Consumer mit #128-Gates verknüpfen
- Im Studio Supported/Enabled/Validated unterscheiden, Revision und fehlenden Nachweis anzeigen

**Quellen:** [`tools/world_editor/main.cpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/main.cpp) · [`tools/world_editor/ui/studio/StudioPanels.cpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/ui/studio/StudioPanels.cpp) · [`tools/world_editor/document/EditorSession.cpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/document/EditorSession.cpp) · [`tools/Launch-WorldEditor.ps1`](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/tools/Launch-WorldEditor.ps1) · [`cmake/novacore-ui-revision.txt`](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/cmake/novacore-ui-revision.txt)

---

### STU-01 · Correctness Foundation

Dirty State, Safe Save, Input Recovery und Playtest Ownership; WLD-10 Source Protection wiederverwenden.

- **Neue Novacore Studio-Aufgaben in dieser Phase · 0/4** · 0 %

↳ [STU · P0 · STU-01 · STU-P02a · Projektweiten Dirty State für Map, Grip und weitere Dokumente absichern](../tasks/STU.md#stu-5174cdbe)
NativeServices::mayClose prüft editor.dirty; CharacterGripInspector hält eigenen dirty_ State. CharacterGrip::discover setzt bei neuer Katalogrevision dirty_ zurück. Datenverlust-Risiko, nicht interaktiv reproduziert.
Abnahme: STU-T06, T08–09, T26–27: Dirty Grip bleibt erhalten bis bestätigtem Save/Discard; Source-Konflikt über WLD-10.

**Konkrete Schritte:**
- Alle bearbeitbaren Dokumente inklusive Grip-Profile mit Save-/Discard-/Cancel-Provider registrieren
- Close, Open, Project-/Catalog-Change und Profile-Selection gegen alle betroffenen Dirty Documents prüfen
- Bei Save-Fehler oder Cancel keine Session freigeben; Working Pose bewusst als transient markieren
- Map clean plus Grip dirty, mehrere dirty Docs und Katalogwechsel mit Fehler-Injection testen
- Dialog und Status zeigen die konkret betroffene Datei; kein Auto-Overwrite oder stiller Discard

**Quellen:** [`tools/world_editor/platform/EditorPlatform.cpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/platform/EditorPlatform.cpp) · [`tools/world_editor/workspaces/character/CharacterGrip.cpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/workspaces/character/CharacterGrip.cpp) · [`tools/world_editor/workspaces/character/CharacterGripInspector.cpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/workspaces/character/CharacterGripInspector.cpp) · [`tools/world_editor/document/WorldFile.cpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/document/WorldFile.cpp)

↳ [STU · P0 · STU-01 · STU-P02b · Native Dialog Requests und Cancellation an Document-Lifetime binden](../tasks/STU.md#stu-14473a58)
EditorPlatform.cpp besitzt globalen DialogMailbox mit Mutex; asynchroner SDL-Callback kann nach einer Session-Änderung zurückkehren. Derzeit ein Editor-Fenster und einzelne Dialog-Ownership.
Abnahme: STU-T06–09, T15: nur aktuelle autorisierte Dialogantwort ändert Dokument oder Zielpfad.

**Konkrete Schritte:**
- Request-ID, DocumentId, expectedRevision und Window-Ownership für Open/SaveAs erfassen
- Callback kopiert nur Result; keine unmittelbare Document-Mutation auf fremdem Thread
- Stale Result, Cancel und verspäteten Callback nach Close/Projectwechsel sicher ablehnen
- Dirty-Entscheidung und Source-Conflict-Check vor Commit durchführen, Pfade explizit normalisieren
- Fokusrestore, mehrere Dialogversuche, leere Pfade und Shutdown mit ausstehendem Dialog testen

**Quellen:** [`tools/world_editor/platform/EditorPlatform.cpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/platform/EditorPlatform.cpp) · [`tools/world_editor/document/EditorSession.hpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/document/EditorSession.hpp) · [`tools/world_editor/document/WorldFile.cpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/document/WorldFile.cpp)

↳ [STU · P0 · STU-01 · STU-P02c · Expliziten Stop-/Detach- und Exit-Vertrag für externe Playtests entwickeln](../tasks/STU.md#stu-805d50cc)
NativeServices::~NativeServices zerstört SDL_Process-Objekt; das beendet den Prozess nicht zwingend. Poll liest stderr und Exit Code; keine bestätigte Orphan-Reproduktion.
Abnahme: STU-T34: nachvollziehbarer Prozesszustand, kein unbeabsichtigter orphaned Prozess; bewusstes Detach bleibt erlaubt.

**Konkrete Schritte:**
- PlaytestSessionId und Prozessownership getrennt vom SDL-Objekt modellieren
- Close-Policy Stop/Detach/Confirm einschließlich Startfehler, Exit und laufender Prozesse definieren
- Graceful Shutdown, begrenztes Warten und explizite Eskalation für eigene gestartete Prozesse implementieren
- Bounded stdout/stderr, Exit Reason und vollständigen Session-Report erfassen
- Crash, Cancel, Editor Close, Detach, doppelte Startanforderung und Aufräumen eigener Prozessgruppen testen

**Quellen:** [`tools/world_editor/platform/EditorPlatform.cpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/platform/EditorPlatform.cpp) · [`tools/world_editor/project/PlaytestLaunch.cpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/project/PlaytestLaunch.cpp)

↳ [STU · P0 · STU-01 · STU-P03a · Input Queue Overflow und Gesture Recovery sicher behandeln](../tasks/STU.md#stu-7ed621df)
StudioEventQueue: 2048 Events, Motion-Coalescing, kopierter Text, drain false bei Overflow; UI-Build bricht ab. InputRouting und bestehende Focus-Schutzmechanismen bleiben Referenz.
Abnahme: STU-T14–16: keine ungewollte Mutation, kein stuck capture, geeigneter Recovery statt Session-Abbruch.

**Konkrete Schritte:**
- Überlauf, Event-Kategorie und verlorene Eingaben als Diagnose erfassen
- Aktive Drag-/Camera-/Text-Gesture kontrolliert abbrechen und relative Mouse Capture lösen
- Veraltete Events verwerfen, reale held keys/buttons synchronisieren, Release-/Text-Semantik absichern
- Erst nach frischem gültigem Gesture Begin wieder editieren; Engine-Queue niemals filtern
- 2048er-Grenze, Fokusverlust, Textinput, Popup, Button-Up, gehaltene Tasten und Workspace-Wechsel regressionsprüfen

**Quellen:** [`tools/world_editor/platform/StudioEventQueue.cpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/platform/StudioEventQueue.cpp) · [`tools/world_editor/input/InputRouting.cpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/input/InputRouting.cpp) · [`tools/world_editor/ui/studio/StudioUi.cpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/ui/studio/StudioUi.cpp) · [`tools/world_editor/app/EditorApplication.cpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/app/EditorApplication.cpp)

---

### STU-02 · Studio Application Architecture

Lifecycle, Services, allgemeine Documents und Commands; existierende World-/Grip-Adapter erhalten.

- **Neue Novacore Studio-Aufgaben in dieser Phase · 0/3** · 0 %

↳ [STU · P1 · STU-02 · STU-P02d · EditorApplication in Lifecycle und spezialisierte Services extrahieren](../tasks/STU.md#stu-eacf4150)
run() orchestriert Platform Poll, File Dialogs, UI, Gestures, Resources, Preview, Rendering und Probe-Protokolle in einem Loop. EditorSession ist bereits SDL-/Renderer-unabhängig.
Abnahme: STU-T14, T24, T34, T36: kleiner koordinierender Loop ohne konkurrierenden Engine Core.

**Konkrete Schritte:**
- Ist-Phasen und Thread-/Lifetime-Ownership erfassen, vorhandenes Executable/CLI erhalten
- Document, Project, Command, Viewport, Preview, Playtest und Diagnostics Services mit kleinen Interfaces schneiden
- CORE Service Registry, Cancellation und Shutdown-Reihenfolge verwenden; GPU-Owner bleibt Renderer
- Readiness/Probe Protocol aus Hot Path isolieren und bestehende Tests unverändert weiterführen
- World und Character als reale Consumer schrittweise migrieren, jeden Slice separat validieren

**Quellen:** [`tools/world_editor/app/EditorApplication.cpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/app/EditorApplication.cpp) · [`tools/world_editor/document/EditorSession.hpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/document/EditorSession.hpp) · [`tools/world_editor/ui/studio/StudioUi.hpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/ui/studio/StudioUi.hpp)

↳ [STU · P1 · STU-02 · STU-P02e · Gemeinsamen EditorDocumentManager und stabile Document-Identitäten bereitstellen](../tasks/STU.md#stu-dc5f94ce)
EditorSession bündelt WorldDocument, Paths, Selection, History, Revision, Tool- und Gesture-State. Grip, Working Pose, Shading besitzen andere State-Verträge.
Abnahme: STU-T06, T10, T14, T26–27: gemeinsames Dokument, mehrere Views, keine unabhängigen widersprüchlichen Kopien.

**Konkrete Schritte:**
- DocumentId, DocumentTypeId, AssetGuid, source/working/saved revision und Validierungsstatus definieren
- World als ersten Adapter registrieren; Grip/Character-Profile als zweiten persistenten Typ anbinden
- Workspace View State, Document Working Data und temporäre Preview State getrennt verwalten
- Gleiche DocumentId bei mehreren Views, Isolation zwischen Documents und explizite Close/Save Provider gewährleisten
- Save/Open/Undo und Projektwechsel mit zwei Dokumenttypen und stabilen IDs prüfen

**Quellen:** [`tools/world_editor/document/EditorSession.hpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/document/EditorSession.hpp) · [`tools/world_editor/document/WorldFile.cpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/document/WorldFile.cpp) · [`tools/world_editor/workspaces/character/CharacterPreview.hpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/workspaces/character/CharacterPreview.hpp) · [`tools/world_editor/workspaces/character/CharacterGrip.cpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/workspaces/character/CharacterGrip.cpp)

↳ [STU · P1 · STU-02 · STU-P02f · Typisierte Editor Commands und generische Transaktionen entwickeln](../tasks/STU.md#stu-cbb189ab)
World Edit enthält ObjectDelta, Selection, Schema und Revision, HistoryLimit 128. executeDocumentCommand zentralisiert einen Teil der Aktionen; andere Widgets ändern eigenen State. WLD-10 Safe Save/History bleibt kanonisch.
Abnahme: STU-T07–13, T27–31: transaktionale Änderungen, vollständiges Rollback; bestehende World History bleibt kompatibel.

**Konkrete Schritte:**
- CommandId, DocumentId, expectedRevision, Payload, TransactionGroup und Fehlervertrag definieren
- Begin/Preview/Validate/Commit/Cancel von Slider, Gizmo, Graph und Timeline auf gemeinsame API führen
- Bestehende World Object Deltas, IDs, Undo/Redo und Gruppen-Append als Referenzadapter erhalten
- WLD-10 Bytebudget/Conflict/Recovery über gemeinsamen SaveCoordinator nutzen, keine zweite History-Datenbank
- Fehler-Injection, invalid revisions, Multi-Object Commit, Cancel und exakt ein Undo pro Gesture testen

**Quellen:** [`tools/world_editor/document/EditorSession.cpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/document/EditorSession.cpp) · [`tools/world_editor/input/EditorCommands.cpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/input/EditorCommands.cpp) · [`tools/world_editor/document/TransformEdit.cpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/document/TransformEdit.cpp) · [`tools/world_editor/ui/studio/StudioNumericField.cpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/ui/studio/StudioNumericField.cpp)

---

### STU-03 · UI Framework & Design System

Dear ImGui behalten, gemeinsame Components/Properties, Docking, DPI, Draw-Packet-Verträge.

- **Neue Novacore Studio-Aufgaben in dieser Phase · 0/5** · 0 %

↳ [STU · P1 · STU-03 · STU-P03b · Workspace Registry und gemeinsames Command Routing einführen](../tasks/STU.md#stu-8793b3d9)
StudioWorkspace.hpp enum mit fünf unterstützten Workspaces und sechs geplanten Labels. StudioUi::build schaltet die aktiven Panels und Preview-Dienste per Branch.
Abnahme: STU-T14–15, T19: Workspace-Wechsel ändert keine unbeteiligten Dokumente und erhält Layouts.

**Konkrete Schritte:**
- Stable WorkspaceId, Document-Type-Kompatibilität, Panel Descriptors und Aktivierungs-/Suspend-Hooks definieren
- Fünf vorhandene Views mit ihren IDs, CLI keys und Dockspaces erhalten
- Command Context und Enabled-/Blocked-Reason zentral verfügbar machen; World Save nicht in fremde View leaken
- Geplante Panels als nicht verfügbar markieren, weitere Tabs nur nach Owner-/Scope-Entscheidung
- Wechsel mit aktiver Gesture, Dirty Doc, Preview Job und laufendem Playtest prüfen

**Quellen:** [`tools/world_editor/workspaces/StudioWorkspace.hpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/workspaces/StudioWorkspace.hpp) · [`tools/world_editor/workspaces/WorkspaceTabs.cpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/workspaces/WorkspaceTabs.cpp) · [`tools/world_editor/ui/studio/StudioUi.cpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/ui/studio/StudioUi.cpp) · [`tools/world_editor/ui/studio/StudioDockLayout.cpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/ui/studio/StudioDockLayout.cpp)

↳ [STU · P1 · STU-03 · STU-P03c · Studio Component Library und konsistente Design Tokens auf ImGui aufbauen](../tasks/STU.md#stu-3e298029)
ImGui 1.91.9b-docking (4806a1924ff6181180bf5e4b8b79ab4394118875), StudioTheme: 16 px Font, Padding/Spacing und violetter Accent. Kein vollständiges Design System.
Abnahme: STU-T13–19, T25: konsistente bedienbare Komponenten, keine Mock Controls als Runtime Feature.

**Konkrete Schritte:**
- Vorhandene Theme-Farben, Typografie, Spacing, Panel-/Toolbar-Hierarchie und Interaction States inventarisieren
- Wiederverwendbare StudioPanel, PropertyRow, AssetPicker, SearchableTree, virtualized list, Empty/Error und Progress Controls erstellen
- Native Focus, Keyboard Navigation, Disabled Reason, Tooltip, Units und klare Statusdarstellung standardisieren
- Existierende World/Content/Character Panels schrittweise migrieren und Probe IDs erhalten
- Component Gallery mit echten Preview-/Validation-Zuständen und Owner-Designreview erstellen

**Quellen:** [`tools/world_editor/ui/studio/StudioTheme.cpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/ui/studio/StudioTheme.cpp) · [`tools/world_editor/ui/studio/StudioNumericField.cpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/ui/studio/StudioNumericField.cpp) · [`tools/world_editor/ui/studio/StudioPanels.cpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/ui/studio/StudioPanels.cpp) · [`tools/world_editor/ui/studio/StudioAssetBrowser.cpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/ui/studio/StudioAssetBrowser.cpp)

↳ [STU · P1 · STU-03 · STU-P03d · Typisierten Property Editor an CORE Reflection und Document Commands anbinden](../tasks/STU.md#stu-4445964b)
parseStudioNumber akzeptiert endliche vollständige Zahlen bis 63 Zeichen; World Inspector arbeitet typabhängig direkt mit EditorSession. CORE Schema Registry und Component Inspector sind vorhandene Planungen.
Abnahme: STU-T12–13, T29–31: validierte Property erreicht tatsächliches Document/Runtime-Schema, keine freie Autoritätsmutation.

**Konkrete Schritte:**
- PropertySchema (stable field ID, type, unit, range, default, read-only, asset kind) aus CORE konsumieren
- Draft, Commit, Reset, Mixed Value und Error für numerische/vector/enum/asset Properties implementieren
- Multi-Selection nur auf kompatiblen Fields und atomarer Command Transaction erlauben
- Inspect/Author/PreviewEdit/RuntimeCommand als getrennte Zugriffsmodi anzeigen
- Invalid numeric, stale schema, unsupported field, Cancel und Save/Reopen mit echten Components testen

**Quellen:** [`tools/world_editor/ui/studio/StudioNumericField.cpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/ui/studio/StudioNumericField.cpp) · [`tools/world_editor/ui/studio/StudioPanels.cpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/ui/studio/StudioPanels.cpp) · [`tools/world_editor/document/EditorSession.cpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/document/EditorSession.cpp)

↳ [STU · P1 · STU-03 · STU-P03e · Versionierte persönliche Docking- und Layout-Profile entwickeln](../tasks/STU.md#stu-71acc880)
Separate Dockspace IDs und KeepAlive, explizite .ini; Default World links 20%, rechts 28% der Restfläche, unten 24%; Animation unten 36%. Internes DockBuilder API ist weitgehend isoliert.
Abnahme: STU-T17–19: persönliche Layouts bleiben nutzbar und ändern keinen Gameplay-Fingerprint.

**Konkrete Schritte:**
- Layout Schema, stabile Panel-/Workspace-IDs, persönliche vs. Projektdateien trennen
- Bestehende .ini als kompatiblen Import behandeln; keine stillschweigende Überschreibung
- Missing/renamed panels, corrupt layout, min size und Reset-Fallback definieren
- DockBuilder intern isoliert lassen, ImGui-Pin-Update nur nach Regression
- Dock/Undock, Switch, Reopen, Resize und 960x540/1280x800/1920x1080 prüfen

**Quellen:** [`tools/world_editor/ui/studio/StudioDockLayout.cpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/ui/studio/StudioDockLayout.cpp) · [`tools/world_editor/ui/studio/StudioUi.cpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/ui/studio/StudioUi.cpp) · [`tools/world_editor/main.cpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/main.cpp)

↳ [STU · P1 · STU-03 · STU-P03f · DPI-, Font- und Coordinate-Contracts für Studio absichern](../tasks/STU.md#stu-826499dc)
Logische SDL Window Size und Drawable Size getrennt, region scaling vorhanden. Theme feste 16-px Font und feste Style-Werte; Systemfont-Fallback Segoe UI/Arial/DejaVu/Default. Physische HiDPI-Abnahme offen.
Abnahme: STU-T17–19: lesbarer, korrekt bedienbarer Editor; numerische Scissor-Tests ersetzen kein HiDPI-Hardware-Gate.

**Konkrete Schritte:**
- Logical/UI scale/framebuffer spaces, pixel ratio und Input/Scissor-Konvertierung zentral dokumentieren
- Font Atlas und Style bei DPI-/Monitorwechsel revisionssicher neu vorbereiten, kein kumulatives Skalieren
- Fallback Glyphs, Unicode/IME, Navigation, Kontrast und kleinste Fenstergröße validieren
- Aktuelle erfolgreiche Frame-Region für Picking verwenden; Resize/Stale Region und Drag abbrechen
- 100/125/150/200%, Ultrawide und physischer Windows/Linux-Monitorwechsel mit Owner-Task 43 prüfen

**Quellen:** [`tools/world_editor/ui/studio/StudioTheme.cpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/ui/studio/StudioTheme.cpp) · [`tools/world_editor/ui/studio/StudioUi.cpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/ui/studio/StudioUi.cpp) · [`tools/world_editor/platform/EditorPlatform.cpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/platform/EditorPlatform.cpp) · [`tools/world_editor/ui/studio/StudioDrawData.cpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/ui/studio/StudioDrawData.cpp)

---

### STU-04 · Viewport & Preview Runtime

Offscreen Targets, Camera/Input Revision, cancellable Jobs, Resource Leases, Preview Worlds.

- **Neue Novacore Studio-Aufgaben in dieser Phase · 0/5** · 0 %

↳ [STU · P1 · STU-04 · STU-P04c · Cancellable Preview Request Service über AST und CORE aufbauen](../tasks/STU.md#stu-30e0c0f1)
AssetPreview::open und CharacterPreview::open importieren synchron und registrieren Meshes im Aufrufer. Candidate-Pfade erhalten bei vielen Fehlern vorherige gültige Preview.
Abnahme: STU-T22–24: UI bleibt bedienbar, stale Results ersetzen nie die gültige Preview.

**Konkrete Schritte:**
- RequestId, Project/Document/Asset GUID und Revision, Scope und Cancellation erfassen
- CPU Import/Decode/Validation über AST/CORE Background-/IO-Lanes ausführen
- GPU Registrierung am Renderer-affinen Publish Point mit begrenztem Upload Budget
- A→B→A, Reimport, Close, Projectwechsel und verspätete Results eindeutig abweisen
- Progress, cancel, failure und Last Known Good im UI anzeigen; keine fiktive Preview bei Fehler

**Quellen:** [`tools/world_editor/assets/AssetPreview.cpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/assets/AssetPreview.cpp) · [`tools/world_editor/assets/AssetBrowser.cpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/assets/AssetBrowser.cpp) · [`tools/world_editor/workspaces/character/CharacterPreview.cpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/workspaces/character/CharacterPreview.cpp) · [`tools/world_editor/app/EditorApplication.cpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/app/EditorApplication.cpp)

↳ [STU · P1 · STU-04 · STU-P04d · Preview-Session- und Asset-Revision-Lifetime vereinheitlichen](../tasks/STU.md#stu-1732e40b)
AssetPreview::open early return bei gleicher ID; CharacterPreview resume gleicher ID und poseReady. suspend erhält CPU Working State, gibt GPU Handles frei. Vollständige ContentRevision fehlt.
Abnahme: STU-T22–24, T27: richtige Revision, keine verwaisten Handles oder unerwarteten Working-State-Verluste.

**Konkrete Schritte:**
- PreviewSessionId, Asset GUID/Revision, Document revision und GPU lease getrennt speichern
- Reimport derselben ID invalidiert exakt alte Preview/thumbnail/pose; alte CPU/GPU-User sicher auslaufen lassen
- Workspace Suspend/Resume, failure und device recreate als explizite Zustände definieren
- Transiente Pose nicht als persisted Document markieren; Dirty Grip über gemeinsamen Manager schützen
- Repeated open/close, revision swap, delayed completion und Frame-fence Retirement testen

**Quellen:** [`tools/world_editor/assets/AssetPreview.cpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/assets/AssetPreview.cpp) · [`tools/world_editor/workspaces/character/CharacterPreview.cpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/workspaces/character/CharacterPreview.cpp) · [`tools/world_editor/workspaces/character/CharacterGrip.cpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/workspaces/character/CharacterGrip.cpp)

↳ [STU · P1 · STU-04 · STU-P04e · Viewport Service mit unabhängiger Camera und gültiger Input-Revision integrieren](../tasks/STU.md#stu-c35f0efd)
EditorApplication wählt einen zentralen Frame, Dockregion wird in Pixel umgerechnet und erst nach Frame Submission für Input freigegeben.
Abnahme: STU-T17–18, T22–24: unabhängige Preview mit exakter Input-Zuordnung.

**Konkrete Schritte:**
- ViewportId, PreviewWorldHandle, Camera, projection, extent, target und shown revision definieren
- Perspektiv-/Orthographic Views mit klarer local/world Gizmo-Ownership vorbereiten
- Picking gegen tatsächlich gezeigte Camera/target generation; stale resize und unzulässigen Drag abbrechen
- Ersten Offscreen Asset Preview in bestehendem Dock darstellen; bestehende World/Character Views erhalten
- Multiple view input, selection, clipping, target resize und Overlay-Parität testen

**Quellen:** [`tools/world_editor/viewport/EditorViewport.cpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/viewport/EditorViewport.cpp) · [`tools/world_editor/viewport/EditorCamera.cpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/viewport/EditorCamera.cpp) · [`tools/world_editor/app/EditorApplication.cpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/app/EditorApplication.cpp) · [`tools/world_editor/assets/AssetPreview.cpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/assets/AssetPreview.cpp)

↳ [STU · P1 · STU-04 · STU-P04f · Isolierte Preview Worlds und gemeinsame Simulation-Lifecycle etablieren](../tasks/STU.md#stu-95292489)
Heute World/Asset/Character spezialisierte RenderFrameInfo-Pfade; kein allgemeiner eingebetteter Play-in-Editor-Vertrag. CORE World Isolation und WLD immutable WorldResource sind geplant.
Abnahme: STU-T14, T24, T27, T31, T36: echte gemeinsame Runtime in isolierter Preview, kein voll eingebetteter Match vor Freigabe.

**Konkrete Schritte:**
- PreviewWorldId und immutable authoring snapshot mit explicit local runtime state anlegen
- Gemeinsame CORE/PHY/MOV/ANM/GPL Runtime APIs statt Editor-Simulation verwenden
- Runtime edits von persistenten Authoring-Commands trennen; Stop verwirft transienten State
- Preview Clock, pause/step und Resource leases kontrollieren, keine Match-Autorität oder Live-World-Mutation
- Isolation zweier Previews und Game/Server Consumer, teardown bei World-/Projectwechsel testen

**Quellen:** [`tools/world_editor/app/EditorApplication.cpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/app/EditorApplication.cpp) · [`tools/world_editor/workspaces/character/CharacterPreview.cpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/workspaces/character/CharacterPreview.cpp) · [`tools/world_editor/document/EditorSession.hpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/document/EditorSession.hpp)

↳ [STU · P2 · STU-04 · STU-P04g · Mehrere Viewports und Dirty Rendering als begrenzten Pilot evaluieren](../tasks/STU.md#stu-93f3fe4f)
Offscreen-Targets sind Zielplanung. Modell: 1080p RGBA16F ~15,8 MiB + 32-bit depth ~7,9 MiB je View, vier Views ~95 MiB ohne weitere Buffers.
Abnahme: STU-T24, T36: messbarer Nutzen und budgetierte Viewports; keine Produktivzusage vor Benchmark.

**Konkrete Schritte:**
- Ein, zwei und vier Views mit definierten Camera/World-Revisionen vergleichen
- Dirty Render, inactive viewport suspension und dynamische Preview extent evaluieren
- Target Memory, descriptor budget, UI cost und GPU critical path getrennt messen
- First-person/orthographic/material preview priorisieren, keine permanenten vier Vollauflösungs-Views
- Owner-Entscheidung anhand tatsächlich gemessener Kosten dokumentieren

**Quellen:** [`tools/world_editor/viewport/EditorViewport.cpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/viewport/EditorViewport.cpp) · [`tools/world_editor/assets/AssetPreview.cpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/assets/AssetPreview.cpp) · [`engine/include/novacore/render/Renderer.hpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/include/novacore/render/Renderer.hpp)

---

### STU-05 · Content & Asset Management

AST Import/Reimport/Cook, revisionsbasierte World Refreshes, echte Job-/Dependency-/Asset-Status.

- **Neue Novacore Studio-Aufgaben in dieser Phase · 0/2** · 0 %

↳ [STU · P1 · STU-05 · STU-P04h · WorldMeshResources auf revisionsbasierte Dirty- und Dependency-Deltas umstellen](../tasks/STU.md#stu-bb7db904)
refresh() läuft im World Frame, iteriert Objekte und ruft ensure() für fehlende Resource Keys; 256 distinct keys, Surface Variants. AST Geometry/Material-Trennung und WLD Render Extraction bleiben kanonisch.
Abnahme: STU-T22–25: gültige Resource Counts und messbarer Warm-Path ohne redundanten Import.

**Konkrete Schritte:**
- Vollständiges refresh als Vergleichspfad behalten und tatsächliche Import/scan times messen
- Document Command Delta auf affected object/asset dependencies abbilden
- Resource Requests/Release als refcounted Delta über AST leases und PreviewJobs ausführen
- Unveränderte World ohne vollständigen neuen Scan; Reimport und Surface Variant an AST/RND anbinden
- 17/100/1000/10000 Objects, Mesh placement/cancel/delete und Undo gegen Referenz prüfen

**Quellen:** [`tools/world_editor/assets/WorldMeshResources.cpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/assets/WorldMeshResources.cpp) · [`tools/world_editor/app/EditorApplication.cpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/app/EditorApplication.cpp) · [`tools/world_editor/document/EditorSession.cpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/document/EditorSession.cpp)

↳ [STU · P1 · STU-05 · STU-P04i · Content Manager Actions und Asset-Status an AST-Workflow anbinden](../tasks/STU.md#stu-a7ac7e28)
AssetBrowser ist Sicht auf AssetManifest, Filtercache/Clipper, Dependencies, NCTH1 Thumbnail-Atlas. AST-09 Import Wizard und Inspector bleiben kanonisch; fehlende Projekt-Actions sind STU-Scope.
Abnahme: STU-T22–25, T36: Status ist echte Asset-Revision und tatsächliches Job-Ergebnis.

**Konkrete Schritte:**
- Import/Reimport/Cook/Validate Actions der bestehenden AST Tasks über gemeinsames Command-/Job UI registrieren
- Pending/Failed/Ready, Missing dependencies und Rechte-/Provenance-Status aus AST anzeigen
- Asset Move/Rename nur als validierte GUID/Redirector-Operation mit betroffenen Referenzen
- Thumbnail/Preview jobs mit Revision, Budget und Cancel; keine zweite Registry
- Katalog 171/1000/10000/20000, Filter-/Folder- und Dependency-Navigation mit realen Assets testen

**Quellen:** [`tools/world_editor/assets/AssetBrowser.cpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/assets/AssetBrowser.cpp) · [`tools/world_editor/assets/CatalogThumbnails.cpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/assets/CatalogThumbnails.cpp) · [`tools/world_editor/ui/studio/StudioAssetBrowser.cpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/ui/studio/StudioAssetBrowser.cpp)

---

### STU-06 · World & Construction Tools

CORE-/WLD-Hierarchy, Prefabs, Construction, Terrain, Collision, Cells im vorhandenen Workspace.

- **Neue Novacore Studio-Aufgaben in dieser Phase · 0/1** · 0 %

↳ [STU · P1 · STU-06 · STU-P05a · Gemeinsamen World-/Content-Authoring-Workflow als integrierten Slice abnehmen](../tasks/STU.md#stu-927c54c5)
World, Surface Placement, Construction und Nysa Projection sind vorhanden. WLD-10 Outliner/Prefabs/Picking/Terrain/Cells und WLD-12 Roundtrip sind kanonisch.
Abnahme: STU-T05, T10–13, T24, T36 und WLD-Gates: ein durchgängiger Workflow; eigentliche WLD-Funktion bleibt im Fachteam.

**Konkrete Schritte:**
- World-Dokument an gemeinsame Property-/Command-/Selection-Services anbinden
- Frontier Yard und Nysa Working Copy über Prefab/Construction/Collision/Material Fachaufgaben prüfen
- Source Protection bei Save/Reopen/Cook sowie tatsächliche Collider-Preview erhalten
- Preview Snapshot und validierter externer Playtest mit identischen Revisions-IDs nutzen
- Ergebnisse mit WLD-12 und bestehender Owner-Abnahme zusammenführen, keine doppelten Cooker/Query-Implementierungen

**Quellen:** [`tools/world_editor/document/EditorSession.cpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/document/EditorSession.cpp) · [`tools/world_editor/construction/RoomTool.cpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/construction/RoomTool.cpp) · [`tools/world_editor/construction/WallTool.cpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/construction/WallTool.cpp) · [`game/src/world/NysaEditorMap.cpp`](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/world/NysaEditorMap.cpp) · [`tests/world/studio_project_roundtrip.py`](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/tests/world/studio_project_roundtrip.py)

---

### STU-07 · Character & Rig Designer

Character Archetype, Movement Controller, Rig/IK, Attachments und First-/Third-Person.

- **Neue Novacore Studio-Aufgaben in dieser Phase · 0/3** · 0 %

↳ [STU · P1 · STU-07 · STU-P06a · Character-Archetype-Assembly als gemeinsames Document und Editor Workflow integrieren](../tasks/STU.md#stu-4395fa67)
Character Preview kann Rig/Clip/Sockets/Grip; kein vollständiger visueller Character Controller. MOV-10 und GPL-10 Authoring Tasks bleiben kanonisch.
Abnahme: STU-T26, T31, T36: echtes zusammengesetztes Character-Archetype-Asset; kein zweiter Character Motor.

**Konkrete Schritte:**
- Character Document referenziert gültige Rig-, Motor-, Collision-, Movement-, Gameplay-, Equipment-, Audio- und Presentation-Profile
- Drag/drop und Toggles auf typisierte Component-/Definition-Commands abbilden, required/exclusive constraints prüfen
- Ein bestehendes Nemisis-Profil ohne Verhaltensänderung in die gemeinsame Darstellung übernehmen
- Character Preview und MOV Laboratory über tatsächlichen Motor und dieselben Profile ausführen
- Save/Reopen, Invalid combinations, Profile A/B und Nemisis Consumer-Replay belegen

**Quellen:** [`tools/world_editor/workspaces/character/CharacterWorkspace.cpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/workspaces/character/CharacterWorkspace.cpp) · [`tools/world_editor/workspaces/character/CharacterPreview.cpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/workspaces/character/CharacterPreview.cpp) · [`game/src/player/PlayerSpawn.cpp`](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/player/PlayerSpawn.cpp) · [`game/src/movement/MovementConfig.cpp`](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/movement/MovementConfig.cpp)

↳ [STU · P1 · STU-07 · STU-P06b · First-/Third-Person Preview-Perspektiven auf gemeinsamen Rig- und Camera-Vertrag anbinden](../tasks/STU.md#stu-46c2d39c)
Heute Character Orbit Preview, Sockets und GripProfile v1; kein allgemeiner First-Person Workspace. ANM-07 Equipment Consumer, ANM-10 Rig/Constraints und echte FP-Review bleiben zuständig.
Abnahme: STU-T26–27, T36: tatsächlicher Studio-to-Nemisis-Rig-Roundtrip, keine Mock-Pose.

**Konkrete Schritte:**
- Gemeinsame gameplayEyePosition/Presentation Camera und Mesh Visibility Subsets als Preview Parameter konsumieren
- Hand-/Item-Sockets, Action phases, IK residuals und Clearance-Diagnostics aus ANM/PHY anzeigen
- Preview World mit First-/Third-Person Perspektivwechsel und gemeinsamer PoseRevision bereitstellen
- Grip-Offset Save/Reopen gegen tatsächlichen Game-Consumer vergleichen; keine eigene Mount- oder IK-Lösung
- Owner-Freigabe für Bildausschnitt, Hands/Item, Kameraverhalten und Movement-Presentation dokumentieren

**Quellen:** [`tools/world_editor/workspaces/character/CharacterGrip.cpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/workspaces/character/CharacterGrip.cpp) · [`tools/world_editor/workspaces/character/CharacterGripInspector.cpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/workspaces/character/CharacterGripInspector.cpp) · [`tools/world_editor/workspaces/character/CharacterPreview.cpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/workspaces/character/CharacterPreview.cpp) · [`game/src/player/PlayerFirstPersonRig.cpp`](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/player/PlayerFirstPersonRig.cpp) · [`game/src/player/PlayerCameraRig.cpp`](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/player/PlayerCameraRig.cpp)

↳ [STU · P1 · STU-07 · STU-P06c · Character Preview auf gemeinsame GPU-Palette und CPU-Referenz integrieren](../tasks/STU.md#stu-3b66a4d5)
CharacterPreview::updateMesh nutzt skinGltfMesh und dynamic vertices, genau ein Skin; Game besitzt GPU-palette Consumer. ANM-08/RND-06 bleiben Owner.
Abnahme: STU-T24, T27–28, T36: echter gemeinsamer Skinning Consumer, CPU-Referenz bleibt erhalten.

**Konkrete Schritte:**
- Preview source/skin/clip/camera und deform hash als CPU-Referenz erfassen
- Shared PoseRevision und Palette Mapping aus ANM-08 mit Renderer Resource Handle konsumieren
- CPU fallback und GPU capability explicit anzeigen, Single-/Multi-Skin Grenze nicht still aufheben
- Bind pose, scrub, joint drag, pause/resume und suspend/restore bei identischer Revision vergleichen
- CPU-/GPU-Timing, vertex updates, numerical/visual parity und memory soak messen

**Quellen:** [`tools/world_editor/workspaces/character/CharacterPreview.cpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/workspaces/character/CharacterPreview.cpp) · [`engine/include/novacore/render/Renderer.hpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/include/novacore/render/Renderer.hpp) · [`game/src/player/PlayerSkeletalAnimator.cpp`](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/player/PlayerSkeletalAnimator.cpp)

---

### STU-08 · Animation & Graph Authoring

Gemeinsamer Graph Canvas und Timeline, persistente Animation Assets, Retarget Preview.

- **Neue Novacore Studio-Aufgaben in dieser Phase · 0/2** · 0 %

↳ [STU · P1 · STU-08 · STU-P07a · Wiederverwendbaren typisierten Studio Graph Canvas entwickeln](../tasks/STU.md#stu-c3d984be)
Animation Timeline existiert, kein allgemeiner Node-Editor. ANM/GPL/RND/AUD besitzen fachliche Graph-/Definitionsverträge. Keine generische Graph-Execution im UI.
Abnahme: STU-T28–31, T36: UI ist Authoring und Debugging, keine zweite Graph Runtime.

**Konkrete Schritte:**
- Stable Node/Port/Edge IDs, GraphDocument adapter, selection, pan/zoom, search und viewport clipping definieren
- Typed ports, connect/disconnect, multi-select, copy/paste und Command History über gemeinsamen Service
- GraphCompiler-Adapter liefert fachliche Validation, cycles je Domäne, diagnostics und runtime node identity
- ANM-Graph als erster Consumer; GPL/Material/Audio nur auf jeweiligen freigegebenen Schemas
- 50/250/1000/5000 synthetische Nodes, invalid edges, undo/redo und save/reopen testen

**Quellen:** [`tools/world_editor/workspaces/character/CharacterTimeline.cpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/workspaces/character/CharacterTimeline.cpp) · [`tools/world_editor/ui/studio/StudioPanels.cpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/ui/studio/StudioPanels.cpp)

↳ [STU · P1 · STU-08 · STU-P07b · Gemeinsame Timeline- und Track-Editor-Komponenten entwickeln](../tasks/STU.md#stu-890f43f9)
CharacterTimeline: echte imported tracks, Play/Pause/Loop/Scrub, list clipper; noch kein allgemeines persistentes Keyframe Editing. ANM-P10b bleibt fachlicher Owner.
Abnahme: STU-T10, T27–28: echte persistente Timeline über ANM-Schema; kein direkter Source-Clip-Overwrite.

**Konkrete Schritte:**
- Zeitbasis, track/key/marker IDs und read-only vs. authored tracks definieren
- Zoom/pan, range selection, snap, scrub, play transport und virtualized rows vereinheitlichen
- Keyframe edit über generische Command transaction; ANM interpolation/marker validation verwenden
- Große Key Counts per visible time range begrenzen; Runtime trace timelines read-only unterstützen
- Imported clip bleibt immutable, authored Pose/Clip save/reopen und cancellation gegen ANM-Runtime testen

**Quellen:** [`tools/world_editor/workspaces/character/CharacterTimeline.cpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/workspaces/character/CharacterTimeline.cpp) · [`tools/world_editor/workspaces/character/CharacterPreview.cpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/workspaces/character/CharacterPreview.cpp)

---

### STU-09 · Materials, Gameplay, Audio & UI

Parameterbasierte Material- und fachliche Authoring-Tools, gemeinsame Graph UI, RmlUi Preview.

- **Neue Novacore Studio-Aufgaben in dieser Phase · 0/3** · 0 %

↳ [STU · P1 · STU-09 · STU-P08a · Persistenten parameterbasierten Material-Instance-Editor integrieren](../tasks/STU.md#stu-ecd7e21b)
StudioShading wirkt auf Preview State (Lit/BaseColor/Normals, Sun, maps, shadows); WorldSurface Texture Overrides vorhanden. Keine allgemeine persistente Material Instance UI.
Abnahme: STU-T29, T36: gültiger persistenter Parameter erreicht tatsächlichen Shader; RND/AST besitzen Fachsystem.

**Konkrete Schritte:**
- RND/AST MaterialDefinition, Texture references und ParameterSchema aus bestehenden Tasks konsumieren
- Property Editor für tatsächlich unterstützte BaseColor, Normal, Metallic/Roughness, emissive und UV parameters
- Offscreen Sphere/Asset-Preview mit gemeinsamem PBR shader, Environment Profile und Fehlerstatus
- Shared Geometry/Material Instance getrennt halten; Preview-only shading nicht unbemerkt persistieren
- Save/Reopen/Cook und tatsächliches Nemisis Material-/World-Render-Ergebnis vergleichen

**Quellen:** [`tools/world_editor/ui/studio/StudioShading.cpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/ui/studio/StudioShading.cpp) · [`tools/world_editor/ui/studio/StudioPanels.cpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/ui/studio/StudioPanels.cpp) · [`engine/src/assets/WorldSurface.cpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/assets/WorldSurface.cpp)

↳ [STU · P2 · STU-09 · STU-P08c · Begrenzten Material-/Shader-Graph als Research-Consumer authoren](../tasks/STU.md#stu-965926c3)
Gemeinsamer GraphCanvas und parameterbasierter Material Editor sind vorgelagert. Kein unbeschränkter Shader Graph beschlossen.
Abnahme: STU-T29–30: evaluierter Slice ohne produktive Zusage eines universellen Graphs.

**Konkrete Schritte:**
- Kleine freigegebene Node Library aus echtem Shader Compile-Vertrag auswählen
- Port-/Type-Validation und Compile Errors im Graph Canvas darstellen
- Compile/Preview als cancellable Candidate; last-known-good Material anzeigen
- Graph Undo/Redo, revisioned source und cook result testen
- Material-/GPU-Qualität und Variantenkosten dokumentieren; Erweiterung nur nach Review

**Quellen:** [`tools/world_editor/ui/studio/StudioShading.cpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/ui/studio/StudioShading.cpp) · [`cmake/Shaders.cmake`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/cmake/Shaders.cmake)

↳ [STU · P2 · STU-09 · STU-P08e · UI Document Preview und typed RML/RCSS Authoring als Game-Consumer entwickeln](../tasks/STU.md#stu-706e3e52)
Planned Workspaces nennt UI & Menu Editor. Game besitzt optionalen RmlUi Showcase und echte UI Geometry API; Studio ImGui bleibt getrennt.
Abnahme: STU-T32, T36: ein reales UI-Dokument in Studio und Game, getrennte UI Frameworks.

**Konkrete Schritte:**
- UI Document references, RML/RCSS structure, styles, assets, actions und typed bindings in Document Manager integrieren
- Tatsächlichen RmlUi-Consumer in Offscreen Preview mit definiertem ViewModel und zulässigen actions starten
- Supported/unsupported shader effects, layout, assets, focus, reduced motion und locale errors anzeigen
- Preview resolution 720p/1080p/1440p/ultrawide/4K und input mapping testen
- Save/reopen/cook und realen Game-Screen-Roundtrip belegen; kein Ersatz durch ImGui-Mock-HUD

**Quellen:** [`cmake/RmlUi.cmake`](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/cmake/RmlUi.cmake) · [`docs/ui/UI_DESIGN_SYSTEM.md`](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/docs/ui/UI_DESIGN_SYSTEM.md) · [`game/src/ui/RmlRenderBridge.cpp`](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/ui/RmlRenderBridge.cpp) · [`tools/world_editor/ui/studio/StudioUi.cpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/ui/studio/StudioUi.cpp)

---

### STU-10 · Laboratories & Diagnostics

CORE Metrics und fachliche Diagnostics, reproduzierbare Fixture Runner.

- **Neue Novacore Studio-Aufgaben in dieser Phase · 0/2** · 0 %

↳ [STU · P1 · STU-10 · STU-P09a · Workspace-unabhängigen Diagnostics Capture und Source-Identität integrieren](../tasks/STU.md#stu-fc29c453)
DiagnosticsWorkspaceState besitzt 180 frameIntervals; observeSubmission läuft in Diagnostics View. CPU/GPU/Residency und project/device real, aber keine kontinuierliche allgemeine Profiling-Aufzeichnung.
Abnahme: STU-T25, T36: echte vergleichbare traces mit Source Identity, keine Mock-Metriken.

**Konkrete Schritte:**
- CORE Trace-/Metrics-API unabhängig von sichtbarem Workspace abonnieren
- Process/World/Match/Frame/Tick/Revision/Device als Source Namespace und Sample-validity führen
- Bounded Ring-/Export-Buffer, pause view vs. stop capture und unavailable state unterscheiden
- Studio Renderer und externes Game/Server nicht als dieselbe Messreihe mischen
- World/Character→Diagnostics Wechsel, delayed GPU timestamps und trace export gegen reale Logs prüfen

**Quellen:** [`tools/world_editor/workspaces/diagnostics/DiagnosticsWorkspace.cpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/workspaces/diagnostics/DiagnosticsWorkspace.cpp) · [`tools/world_editor/workspaces/diagnostics/DiagnosticsWorkspace.hpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/workspaces/diagnostics/DiagnosticsWorkspace.hpp) · [`tools/world_editor/app/EditorApplication.cpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/app/EditorApplication.cpp)

↳ [STU · P1 · STU-10 · STU-P09b · Gemeinsamen Laboratory Fixture Runner und Trace-Navigation integrieren](../tasks/STU.md#stu-a2d46810)
MOV-Lab, PHY Inspector, NET/SRV Diagnostics und AUD Diagnostics sind bereits fachlich geplant. STU organisiert Ausführung und gemeinsame Ansicht statt zweiter Simulation.
Abnahme: STU-T31, T35–36: gemeinsame Laboratory Infrastruktur, Fachsimulationen bleiben kanonisch.

**Konkrete Schritte:**
- Fixture ID, World/Profile/Build Revision, input sequence und expected invariants registrieren
- Headless Replay oder isolierte Preview über tatsächlichen Fachsystem-Consumer starten
- Gemeinsame Run/Stop/Step/Compare/Export UI mit tatsächlichem Status und Cancellation
- First divergence, contact/ability/prediction events und resource trace zeitlich korrelieren
- Je ein Movement-, Physics- und Multiplayer-Problem mit reproduzierbarer Fixture und Nachweis diagnostizieren

**Quellen:** [`tools/world_editor/workspaces/diagnostics/DiagnosticsWorkspace.cpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/workspaces/diagnostics/DiagnosticsWorkspace.cpp) · [`tests/editor_native_roundtrip.py`](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/tests/editor_native_roundtrip.py) · [`tools/studio/Run-StudioValidation.py`](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/tools/studio/Run-StudioValidation.py)

---

### STU-11 · Project & Playtest Technology

Project Manifest, statische Extensions, Prozess-Sessions, sichere CLI und Agent-Tools.

- **Neue Novacore Studio-Aufgaben in dieser Phase · 0/4** · 0 %

↳ [STU · P1 · STU-11 · STU-P10a · Versionierte Playtest Sessions und Preview-Snapshot Consumer organisieren](../tasks/STU.md#stu-aea6faca)
Externer Play Map über SDL process ist real; WLD-10a validierter Preview Snapshot vorgesehen. Embedded PIE erst nach isolierter Preview Runtime.
Abnahme: STU-T05, T34–36: externer stabiler Playtest vor allgemeinem Embedded PIE.

**Konkrete Schritte:**
- PlaytestSessionDescriptor mit Project, Build, World, Gameplay Manifest, mode und ownership erfassen
- Saved Map und validierte temporäre Arbeitskopie mit WLD-10a nutzen, source nie heimlich überschreiben
- Handshake und Admission aus Game Consumer prüfen, Log/Exit/Health in UI anzeigen
- Session-scoped working paths, user settings und cleanup kontrollieren
- Save/dirty conflict, fail/cancel/stop/detach sowie reproducible reopen/test nachweisen

**Quellen:** [`tools/world_editor/project/PlaytestLaunch.cpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/project/PlaytestLaunch.cpp) · [`tools/world_editor/platform/EditorPlatform.cpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/platform/EditorPlatform.cpp) · [`tools/Launch-WorldEditor.ps1`](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/tools/Launch-WorldEditor.ps1)

↳ [STU · P1 · STU-11 · STU-P10b · Versionierten Project Service und explizite Pfad-/Build-Kontexte entwickeln](../tasks/STU.md#stu-c55645ae)
main.cpp setzt current_path auf ProjectRoot; Launch-NovaCoreStudio/WorldEditor nutzt clean detached Worktrees, exakte Pins, Build Stamp und SHA256. Kein allgemeines Project Manifest.
Abnahme: STU-T04–09, T14, T36: reproduzierbarer isolierter Projektkontext ohne automatische Pin- oder Source-Änderung.

**Konkrete Schritte:**
- ProjectManifest mit ID, roots, asset manifest, adapter, supported docs/workspaces und schema version definieren
- Bestehende Pin-Dateien/Launcher als autoritative Compatibility Source bewahren
- Projekt-relative Pfade und persönliche Layout/Save-Pfade explizit auflösen; process cwd nicht als globale Identität
- Build/validation status, stale/offline label, source/working/generated roots und capability checks anzeigen
- Switch/close dirty project, invalid path, offline cache und candidate branch ohne silent fallback prüfen

**Quellen:** [`tools/world_editor/main.cpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/main.cpp) · [`tools/Launch-NovaCoreStudio.ps1`](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/tools/Launch-NovaCoreStudio.ps1) · [`tools/Launch-WorldEditor.ps1`](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/tools/Launch-WorldEditor.ps1) · [`docs/NOVACORE_STUDIO_LAUNCHER.md`](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/docs/NOVACORE_STUDIO_LAUNCHER.md)

↳ [STU · P1 · STU-11 · STU-P10c · Statisch registrierte Editor Extensions für Projekt- und Fachadapter entwickeln](../tasks/STU.md#stu-38610f2a)
Nemisis CMake injiziert NysaEditorMap.cpp in novacore_world_editor und NOVACORE_EDITOR_PROJECT_MAP. Ein allgemeines Extension-System ist nicht nachgewiesen.
Abnahme: STU-T04–05, T14, T36: Projektadapter modular, bestehende Source- und Consumer-Semantik erhalten.

**Konkrete Schritte:**
- Registry für Document Type, Importer, Property Editor, Preview, Validation, Workspace Contribution und Playtest Adapter definieren
- Nysa ProjectMapFormat als ersten statischen Adapter ohne Verhaltensänderung migrieren
- Plugin-/Adapter capability, version und dependency validation beim Startup prüfen
- Generische Studio-Buildgrenze und bestehendes executable/CLI erhalten; keine dynamischen untrusted DLLs im ersten Slice
- Standalone Engine und Nemisis Consumer mit vorhandenen Nysa byte-preserving roundtrip tests prüfen

**Quellen:** [`tools/world_editor/CMakeLists.txt`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/CMakeLists.txt) · [`CMakeLists.txt`](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/CMakeLists.txt) · [`game/src/world/NysaEditorMap.cpp`](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/world/NysaEditorMap.cpp) · [`tests/nysa_editor_map_tests.cpp`](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/tests/nysa_editor_map_tests.cpp)

↳ [STU · P1 · STU-11 · STU-P10d · Agent-freundliche CLI- und Validation-Schnittstellen aus gemeinsamen Services bereitstellen](../tasks/STU.md#stu-7f6e914f)
main.cpp besitzt --self-test, --input-test, --asset-test, --studio-ui-test, --pose-test, smoke/probe und CLI paths. Test-Runner erzeugt JSON-Report; keine allgemeine Authoring-Batch-API.
Abnahme: STU-T04, T07–08, T28–35: identische Validierung in CLI/UI, keine automatische Nexus- oder Git-Schreibaktion.

**Konkrete Schritte:**
- Validate Document, List Dependencies, Inspect Rig, Cook World und Validate Graph über bestehende Services anbieten
- Typed input/output, versioned JSON result, exit codes und klare error categories festlegen
- Read-only Default; Schreib-/Cook-/Publish-Operation nur mit explizitem Ziel und SourceRevision
- Keine GUI-Klicksimulation für fachliche Validierung, aber vorhandene native interaction suites behalten
- Reproduzierbare Agent-Fixture mit revision manifest, diagnostics und Output-Hash für Nexus-Dokumentation erzeugen

**Quellen:** [`tools/world_editor/main.cpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/main.cpp) · [`tools/studio/Run-StudioValidation.py`](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/tools/studio/Run-StudioValidation.py) · [`docs/NOVACORE_STUDIO_LAUNCHER.md`](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/docs/NOVACORE_STUDIO_LAUNCHER.md)

---

### STU-12 · Production Acceptance

Native UI, Hardware, Runtime-Roundtrips, Soak, Recovery und Owner-Abnahme.

- **Neue Novacore Studio-Aufgaben in dieser Phase · 0/1** · 0 %

↳ [STU · P0 · STU-12 · STU-P10e · Gemeinsame Studio Production Acceptance über tatsächliche Workflows durchführen](../tasks/STU.md#stu-6b57d20b)
Historische native 6/8 completed, Construction Startup failed, Workspace not run. Headless/Software-Vulkan/physische GPU/Owner getrennt. Bestehende WLD/ANM/GPL/CORE/AUD-Gates bleiben kanonisch.
Abnahme: STU-T01–36: Nachweise für tatsächlich freigegebenen Umfang; optionale Shader Graph/Multi-Viewport/Embedded PIE nicht automatisch Release-Pflicht.

**Konkrete Schritte:**
- Alle bisherigen CPU-, Native- und Game-Consumer-Gates auf exakter Revision zusammenführen
- World/Content, Character/Rig/First Person, Timeline/Material und tatsächliche freigegebene GPL/AUD/UI Dokumente als Save-Reopen-Cook-Playtest Slices prüfen
- Windows/Linux, 960x540 bis 4K, 100–200% DPI, Fokus/Drag/Dock/Recovery und Hardware-Trace getrennt belegen
- Langzeit-Soak, wiederholte Preview-/Projectwechsel, Memory, Process Cleanup und Source-Hashes prüfen
- Owner-Abnahme und verbleibende optionale Workspaces/Research-Gates explizit dokumentieren; keine Fake-Freigabe

**Quellen:** [`tools/world_editor/CMakeLists.txt`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/CMakeLists.txt) · [`tools/world_editor/app/EditorApplication.cpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/app/EditorApplication.cpp) · [`tools/studio/Run-StudioValidation.py`](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/tools/studio/Run-StudioValidation.py) · [`tests/world/studio_workspace_roundtrip.py`](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/tests/world/studio_workspace_roundtrip.py)

### ♻️ Kanonische fachliche Consumer-Tasks (keine Dubletten)

Die folgenden vorhandenen Tasks behalten ihre IDs, Status und bisherigen Inhalte. Neue STU-Verträge sind zusätzliche Prüfschritte, keine abgeschlossene Implementierung.

↳ [STU · P0 · Native Owner-/HiDPI-Abnahme durchführen](../tasks/BASE.md#stu-01348655)
Physisches Owner-/HiDPI-Gate 960×540 bis 4K, 100/125/150/200%, Fokus, Drag, Dock, Font und tatsächliches Picking; historische native Software-Vulkan-Evidenz getrennt.

↳ [STU · P1 · World: geordnete Multi-Selection mit Gruppen-Undo](../tasks/BASE.md#stu-abaf3bf8)
Geordnete Multi-Selection über gemeinsame EditorTransaction; Mixed Values und compatible property schema, atomarer Undo/Cancel bei ungültiger Teiloperation.

↳ [STU · P1 · Content Browser: Portal Drag/Cancel/Undo abnehmen](../tasks/BASE.md#stu-61ae9cc1)
Portal Drag mit delayed Asset Result, A→B→A, Cancel/Undo und gültiger AssetRevision prüfen; keine veraltete Preview Publication.

↳ [STU · P0 · #128 Grip-Offsets am Kandidaten prüfen](../tasks/BASE.md#stu-d356f998)
Grip Dirty State bei sauberer Map, Close/Open, Catalog Revision und Save Failure prüfen; keine unbemerkte Verwerfung. Tatsächlicher ANM Game-Consumer separat.

↳ [STU · P0 · #128 Mesh-Box-Kollision am Kandidaten prüfen](../tasks/BASE.md#stu-a7d8fd76)
Engine Main Schema 4 vs. gepinnter Game Schema 3 sichtbar prüfen; Preview Inspector allein gilt nicht als KCC-Nachweis.

↳ [STU · P1 · PNG/JPEG, Tiling, Shading und Skybox regressionsprüfen](../tasks/BASE.md#stu-689f6bb0)
Preview-only Shading von persistenter Material Instance trennen; Tiling/Texture/actual shader/Save-Reopen-Consumer prüfen.

↳ [STU · P1 · Launcher, Focus und Workspace-Wechsel regressionsprüfen](../tasks/BASE.md#stu-fbce8b99)
Native CI 04.12.: sechs vorherige Schritte bestanden, Construction x11 not available vor Readiness, Workspace nicht erreicht. Fehler isolieren und alle acht Suites ohne Null-Fallback ausführen.

↳ [STU · P2 · RND-08 · Renderer-Diagnostik und Authoring in bestehende Studio-Views integrieren](../tasks/RND.md#stu-e064ae8e)
Vorhandene RND Authoring-Task nutzt STU Property/Document/Viewport/Diagnostics; tatsächlicher Material-/Lighting-Consumer, keine separate Renderer-UI-Runtime.

↳ [STU · P1 · AST-09 · Content Import Wizard und transaktionalen Reimport integrieren](../tasks/AST.md#stu-c12af618)
Import Wizard nutzt gemeinsamen Preview Request/CORE Job Scope und typed Document Commit; stale/cancel result nicht veröffentlichen.

↳ [STU · P1 · AST-09 · Asset Inspector, Dependency Viewer und Thumbnail-Cache ausbauen](../tasks/AST.md#stu-7e7de28b)
Vorhandener Asset Inspector/Thumbnail Cache verwendet STU Component Library, echte Job-/Revision-/Dependency-Status und bounded cache; filter/clipper erhalten.

↳ [STU · P1 · PHY-10 · PHY-P10b · Physics Inspector, Collision Authoring und Debug Draw in vorhandene Views integrieren](../tasks/PHY.md#stu-f1c84b48)
Collider-/Constraint-/Query Inspector nutzt gemeinsame Document/Property Commands und tatsächliche PHY Fixture Runner; sichtbare erzeugte Shape statt nur Wunschparameter.

↳ [STU · P1 · MOV-10 · MOV-P10a · Movement Inspector und Character Controller Profile Designer integrieren](../tasks/MOV.md#stu-8dd68d5a)
Character Controller Profile Designer nutzt gemeinsames Character Document und required/exclusive component constraints; echte MOV Motor-/Replay-Parität.

↳ [STU · P1 · MOV-10 · Input Mapping Editor, Deadzone-/Sensitivity-Preview und Context Diagnostics ergänzen](../tasks/MOV.md#stu-9d15007f)
Input Binding Editor nutzt gemeinsame validierte Property Controls und Context/Gesture Ownership; keine parallele Binding-Registry.

↳ [STU · P1 · MOV-10 · MOV-P10b · Movement Laboratory, Replay Timeline und Profile A/B in Diagnostics](../tasks/MOV.md#stu-cbbad4f3)
Movement Laboratory an gemeinsamen Fixture/Trace Runner, actual motor/profile revisions und first divergence; nicht eigene Preview-Simulation.

↳ [STU · P1 · NET-11 · NET-P10b · Network Diagnostics und Command-/Baseline-Timeline in Studio](../tasks/NET.md#stu-7a762ebb)
Network Timeline nutzt Process/World/Match/Frame/Tick/Revision namespaces und kontinuierliche CORE Metrics; keine gemischten Editor/Game-Werte.

↳ [STU · P1 · NET-11 · Historical Gameplay-Pose-/Collision-Overlay im Character/Diagnostics Workspace](../tasks/NET.md#stu-ffeb98e5)
Historical pose/physics inspection über read-only shared trace/timeline; keine autoritativen State-Edits.

↳ [STU · P1 · SRV-11 · SRV-P09c · Server Inspector und Local Host Launcher in Diagnostics integrieren](../tasks/SRV.md#stu-56530bf8)
Local Host Launcher als Studio PlaytestSession mit kontrollierter ProcessGroup, Build/World/Manifest, isolate user profiles/ports und Exit Reason.

↳ [STU · P1 · ANM-10 · ANM-P10a · Character Rig Designer mit semantischen Joints und Constraints erweitern](../tasks/ANM.md#stu-b0b70845)
Rig Designer verwendet gemeinsames Character/Rig Document, typisierte Constraint-Properties und Runtime Preview; keine zweite IK-Lösung.

↳ [STU · P1 · ANM-10 · ANM-P10b · Persistente Pose Library, Clip Timeline und Sync-/Event-Marker authoren](../tasks/ANM.md#stu-068e3554)
Persistente ANM Pose/Clip/Sync-Marker über gemeinsame TimelineCanvas und DocumentTransactions; imported data immutable, working pose transient.

↳ [STU · P1 · ANM-10 · ANM-P10d · Animation Graph, Blend Space und Retarget Preview in bestehenden Views integrieren](../tasks/ANM.md#stu-2dd18a4b)
ANM Graph/Blend Space benutzt gemeinsamen typisierten GraphCanvas; fachliche Compilation/Evaluation bleibt ANM, actual node diagnostics.

↳ [STU · P1 · ANM-10 · ANM-P10e · Gemeinsame Pose-, Skinning- und IK-Diagnostics im Character Workspace](../tasks/ANM.md#stu-8a2346e1)
Pose-/IK-/Skinning-Metriken aus tatsächlicher Preview- und Game-Revision; CPU/GPU-Fallback getrennt messen.

↳ [STU · P1 · ANM-12 · ANM-P10h · Studio-to-Game Rig-/Animation-Authoring-Acceptance durchführen](../tasks/ANM.md#stu-e47c85dd)
Studio-to-Game Rig-/Animation-Owner-Gate mit First-/Third-Person Perspektive, Grip Save/Reopen und actual consumer pose; native CI Startup separat.

↳ [STU · P1 · GPL-10 · GPL-P10a · Character Archetype und Attribute/Effect Inspector integrieren](../tasks/GPL.md#stu-a0a94a52)
Archetype/Attributes/Effects über shared Character Document und CORE PropertySchema; Required/Exclusive Dependencies validieren.

↳ [STU · P1 · GPL-10 · GPL-P10b · Ability Designer mit Conditions, Timing und Action Diagnostics integrieren](../tasks/GPL.md#stu-ca8f764d)
Ability Designer nutzt gemeinsame GraphCanvas UI nur für freigegebene GPL Operations; actual request/condition/commit/reject Event-Trace.

↳ [STU · P1 · GPL-10 · GPL-P10c · Inventory- und Equipment-Kompatibilitäts-Inspector entwickeln](../tasks/GPL.md#stu-470800c5)
Equipment/Inventory-Inspector verwendet typisierte shared property/asset picker und validation; keine freie Runtime Ownership-Mutation.

↳ [STU · P1 · GPL-10 · GPL-P10d · Interaction- und Scenario-Authoring in World/Diagnostics integrieren](../tasks/GPL.md#stu-63211079)
Interaction/Scenario Authoring als WLD typed markers + GPL Definitions; gemeinsame World Document Commands, actual playtest admission.

↳ [STU · P1 · GPL-12 · GPL-P10f · Studio-to-Game-to-Server Gameplay Roundtrip abnehmen](../tasks/GPL.md#stu-500f11ea)
GPL Studio-to-Game-to-Server Gate bleibt kanonisch; gemeinsamer Document/Playtest/Manifest-Vertrag und tatsächliche Consumer-Evidenz in STU-G05/06.

↳ [STU · P1 · CORE-10 · CORE-P10d · Entity Browser, Query Builder und Component Inspector in Studio integrieren](../tasks/CORE.md#stu-ae3351ba)
Entity Browser/Component Inspector konsumiert shared Studio Property/Document Commands und CORE Reflection, kein Zugriff auf private Storage Pools.

↳ [STU · P1 · CORE-10 · CORE-P10e · Memory Inspector, Job Timeline und System Graph in Diagnostics integrieren](../tasks/CORE.md#stu-5efcc7e3)
Memory/Job/System Graph Diagnostics beobachtet auch inaktive Workspaces, tatsächliche source/time validity erhalten.

↳ [STU · P1 · CORE-10 · CORE-P10f · Config Candidate, Schema Errors und sichere Revisionsvorschau im Studio zeigen](../tasks/CORE.md#stu-4ab9caa9)
Config Candidate als registrierter Document-Type; Last Known Good und typed schema errors, dirty/source conflict sichtbar.

↳ [STU · P1 · CORE-12 · CORE-P10h · Core-/ECS-Inspector und Studio-to-Game-to-Headless-Roundtrip abnehmen](../tasks/CORE.md#stu-e6c1caa3)
CORE Roundtrip als eigener Gate im Studio Acceptance; tatsächliche Runtime-Publikation, kein statischer UI/Formatnachweis als Consumer-Erfolg.

↳ [STU · P1 · WLD-10 · WLD-P04h · World Outliner, Layers und Prefab-Overrides im bestehenden World Workspace integrieren](../tasks/WLD.md#stu-b48bda7c)
World Outliner/Hierarchy/Layers/Prefab Overrides nutzen gemeinsame Document Commands, stable Object IDs und selection.

↳ [STU · P1 · WLD-10 · WLD-P05d · Beschleunigtes World Picking und Surface Placement integrieren](../tasks/WLD.md#stu-f1692402)
Beschleunigtes Picking muss dieselbe tatsächlich gezeigte Camera/ViewportRevision und exakten Referenzhit verwenden, DPI/resize testen.

↳ [STU · P0 · WLD-10 · WLD-P03d · Byte-bounded Editor History, sichere Source Revision und Recovery ergänzen](../tasks/WLD.md#stu-1b36d65b)
Kanonischer Save-/History-/Recovery-Owner; byte budget, external SourceRevision und SaveConflict auch für Grip/weitere Document Types als gemeinsamer Service.

↳ [STU · P1 · WLD-10 · WLD-P04i · Construction-, Workplane- und Prefab-Tools in World Studio erweitern](../tasks/WLD.md#stu-1489773a)
Room/Wall/Workplane-Tools in gemeinsame Gesture/Transaction UI einbinden; Preview ohne Source Mutation, atomic grouped undo und real collider roundtrip.

↳ [STU · P1 · WLD-10 · WLD-P06g · World Cell-, Cook- und Residency-Inspector in Diagnostics integrieren](../tasks/WLD.md#stu-2e7c0d73)
Cell/Cook/Residency Status in gemeinsamer Diagnostics Capture mit WorldRevision/actual result; kein Mock Fortschritt.

↳ [STU · P1 · WLD-10 · WLD-P08f · Terrain- und Foliage-Authoring als kleine validierte Slices integrieren](../tasks/WLD.md#stu-7146148c)
Terrain/Foliage Editing über gemeinsame DocumentTransactions und echte WLD/PHY/RND validation; große History payload budgetieren.

↳ [STU · P1 · WLD-10 · WLD-P08g · Environment-, Light- und Surface-Regions in bestehende World-Inspector-Panels integrieren](../tasks/WLD.md#stu-72c532ca)
Environment/Light/Surface authoring nutzt gemeinsame Property schema und persistente Profile, getrennt von Preview-only Shading.

↳ [STU · P0 · WLD-10 · WLD-P10a · Abgestufte World Validation und Preview Snapshot Playtest bereitstellen](../tasks/WLD.md#stu-1bc03887)
Preview Snapshot als validierte immutable Playtest Revision mit Build/Manifest handshake, kein normales Source Save nötig und kein versteckter overwrite.

↳ [STU · P0 · WLD-12 · WLD-P10c · World Studio-to-Game-to-Server Roundtrip und Owner-Abnahme durchführen](../tasks/WLD.md#stu-f389b34c)
WLD World Roundtrip: Native Construction aktuell Startup x11 not available; sechs vorherige Schritte bestanden, Workspace nicht erreicht. Kein Construction-Algorithmusfehler belegt.

↳ [STU · P1 · AUD-11 · AUD-P10a · Sound Browser und Waveform Preview in bestehenden Content-Bereich integrieren](../tasks/AUD.md#stu-402cb1ef)
Sound Browser/Waveform Preview verwendet cancellable revision-aware Preview Service und tatsächliche AUD/AST assets, keine zweite Audio Runtime.

↳ [STU · P1 · AUD-11 · AUD-P10b · Sound Event Designer und Surface-/Action-Mapping authoren](../tasks/AUD.md#stu-0c25fcd6)
Sound Event/Surface/Action Authoring über gemeinsamen Document/Property/Graph UI-Vertrag und tatsächliche AUD evaluation; imported samples immutable.

↳ [STU · P1 · AUD-11 · AUD-P10c · Mixer-, Attenuation- und Voice-Inspector in Studio integrieren](../tasks/AUD.md#stu-9861331c)
Mixer Inspector verwendet shared typed property controls, actual bus gain/meter/voice diagnostics und AUD block publication.

↳ [STU · P1 · AUD-11 · AUD-P10d · Acoustic Region-, Emitter- und Room-Authoring in World Workspace integrieren](../tasks/AUD.md#stu-b3a7c3d8)
Acoustic Regions/Emitters/Rooms über gemeinsame World Documents, Preview World und echte AUD/PHY/WLD contracts authoren.

↳ [STU · P1 · AUD-11 · AUD-P10e · Audio Diagnostics in bestehende Trace-/Memory-Ansichten einbinden](../tasks/AUD.md#stu-cabfb3db)
Audio metrics (device/voice/queue/DSP/underrun) an kontinuierliche source-namespaced Trace/Diagnostics UI; queue accepted ≠ hörbar.

↳ [STU · P0 · AUD-12 · AUD-P10g · Audio Studio-to-Game-Roundtrip und native Owner-Abnahme durchführen](../tasks/AUD.md#stu-9c036666)
AUD Studio-to-Game Roundtrip als kanonisches Domain-Gate; shared Documents/Playtest und separate physische Hör-/Owner-Evidenz im STU-G06/G08.

### 🔗 Quellen und Keywords · STU

Fachanalyse 06.12.2026 · Engine `b1d639714f68d0d472e1cf8e9c56786522a390ef` · Game `2abcee7e51987c221c7bb60c9b6f2874d54ce116` · beide Game/UI-Pins `4957f2de14a10a8a49c74bc18d77e3904e5375bf`. Dokumentation 07.12.2026.

[`tools/world_editor/CMakeLists.txt`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/CMakeLists.txt) · [`tools/world_editor/app/EditorApplication.cpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/app/EditorApplication.cpp) · [`tools/world_editor/document/EditorSession.hpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/document/EditorSession.hpp) · [`tools/world_editor/document/WorldFile.cpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/document/WorldFile.cpp) · [`tools/world_editor/ui/studio/StudioUi.cpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/ui/studio/StudioUi.cpp) · [`tools/world_editor/ui/studio/StudioDrawData.cpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/ui/studio/StudioDrawData.cpp) · [`tools/world_editor/ui/studio/ImGui.cmake`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/ui/studio/ImGui.cmake) · [`tools/world_editor/workspaces/StudioWorkspace.hpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/workspaces/StudioWorkspace.hpp) · [`tools/studio/Run-StudioValidation.py`](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/tools/studio/Run-StudioValidation.py) · [`docs/NOVACORE_STUDIO_LAUNCHER.md`](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/docs/NOVACORE_STUDIO_LAUNCHER.md) · [`docs/ui/UI_ROADMAP.md`](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/docs/ui/UI_ROADMAP.md) · [Native CI](https://github.com/YoungJibbit95/Nemisis/actions/runs/47352905858/job/145109749214)

Keywords: STU, Studio, Editor, Document, Transactions, ImGui, Preview, RmlUi, Runtime Roundtrip, Native QA.
