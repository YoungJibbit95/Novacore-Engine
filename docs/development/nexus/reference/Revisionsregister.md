# 🚀 Gemeinsames Revisionsregister

[Gemeinsame Integration](../README.md) · [NovaCore Engine](../engine/README.md) · [Nemisis](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/README.md) · [NovaCore Studio](../studio/README.md)

Nexus-Export vom 12. Dezember 2026 · [Aktueller Abgleich](../README.md)

Datierte Messwerte und Fortschrittsanzeigen gelten für den jeweiligen Quellstand. Die verlinkten Aufgaben enthalten die Voraussetzungen und Abnahmekriterien.

## Prüfpaar für Server und Animation · 13. Dezember 2026

[hq-3d61414d](../INTEGRATION.md#hq-3d61414d) · Vor dem ersten lokalen Lauf gegen den neuen Hauptzweig geprüft. Die ursprünglichen Befunde folgen unverändert.

| Quelle | Revision und Nachweis |
| --- | --- |
| Engine und Studio | `416737bb236b6f10d0f6f68149af12780fa1532d` auf main. [Headless](https://github.com/YoungJibbit95/Novacore-Engine/actions/runs/49098320909) Ubuntu Clang 151030388095 und Windows MSVC 151030388344 sowie [Jolt](https://github.com/YoungJibbit95/Novacore-Engine/actions/runs/49098320932) auf beiden Plattformen erfolgreich. |
| Spiel | `59e8611e53c3c2eb9e72a0391fee8cc0439d63f3` auf main. [CI mit Produktionspins](https://github.com/YoungJibbit95/Nemisis/actions/runs/49099078496) Ubuntu Clang 151032801839, Windows MSVC 151032802052 und beide nativen UI-Jobs erfolgreich. Alle drei Läufe vom 13. Dezember. |
| Spiel und UI | Beide Dateien verweisen auf `4957f2de14a10a8a49c74bc18d77e3904e5375bf`, als Vorfahr von Engine main bestätigt. Schema 1–3. [#128](https://github.com/YoungJibbit95/Novacore-Engine/pull/128) mit Schema 4 ist separat zu prüfen. Griffversatz, Mesh-Kollision und Freigabe der Pin-Migration bleiben offen. |
| Lokaler Vergleich | Windows x64, MSVC 19.44.35228, C++23, windows-vs2022-no-deps Debug, /Ob0 /Od /RTC1, SDL3, Vulkan, Jolt und Ozz aus. 18/18 Engine-Tests. ECS mit unordered_map, kein separater Jobdienst, schemaspezifischer WorldJson-Reader. |
| Spielinhalte | Git-Blobs aus dem sauberen Spielstand. A1-Operator mit Clips `c6b85ca7bd2986d0ab4d86d9e722babd8ce79b0a`, Arme `32df494a08b580d651642aeb7b5f075767d2e788`, Katalog `d239c1bad66c85f8da54dbde022ea976398248d3`. Ozz-Tests auf dem optionalen Backend separat bewerten. |
| Welt und Studio | Nysa-Sample-Bay (Schema 2) `ac945cfab0d7905b40eead5461e6ed70087aeb86`, Nysa-Projektkarte `9eb2602e285fd13f8454e55bd9f95930fa3ba6fd`. Das sind Quellstände. Gesonderte Gameplay- und Visual-Revisionen wurden hier nicht gemessen. ImGui `4806a1924ff6181180bf5e4b8b79ab4394118875`. Nach sechs Schritten im [früheren Lauf](https://github.com/YoungJibbit95/Nemisis/actions/runs/47352905858) scheiterte Construction beim X11-Start, Workspaces blieb ungeprüft. [Wiederholung am Produktionspin](https://github.com/YoungJibbit95/Nemisis/actions/runs/49102127581). |

<!-- Nexus note 4006d0a8-cead-5221-bfb6-2aa96100f4c6 · 2026-12-07T09:36:04.950Z -->

**Teil 1** · [Teil 2](Revisionsregister-2.md)

- [📌 Aktuelle Revisionen](#kapitel-1)
- [🧪 Gemeinsamer Prüfpfad](#kapitel-2)
- [🎨 Renderer-Consumer-Vertrag · RND-00–08](#kapitel-3)
- [📦 Asset-Consumer-Vertrag · AST-00–10 × RND-00–08](#kapitel-4)
- [🔗 Physics-Consumer-Vertrag · PHY-00–11 × RND × AST](#kapitel-5)
- [🚦 Abnahme und Migration](#kapitel-6)
- [🗓️ Review-Verlauf](#kapitel-7)
- [🔗 Fachplan 04 · MOV × RND / AST / PHY / NET](#kapitel-8)
- [📚 Quellen & Belege](#kapitel-9)
- [🔗 NET · Gemeinsame Integration und Revisionsregister](#kapitel-10)
- [🔗 SRV · Integration & Revisionsregister · 06.12.2026](#kapitel-11)
- [🔗 ANM · Integration & Revisionsregister · 06.12.2026](#kapitel-12)
- [🔗 GPL · Kanonische Systemgrenzen und Integrationsverträge](#kapitel-13)
- [🔗 CORE · gemeinsames Architektur- und Revisionsregister](#kapitel-14)
- [🔗 WLD · Gemeinsame World-Verträge & Revisionsregister](#kapitel-15)
- [🎧 AUD · Integration & Revisionsregister](#kapitel-16)
- [🔗 STU · Gemeinsame Revisions-, Ownership- und Consumer-Verträge](Revisionsregister-2.md#kapitel-17)

> **🛠️ Fachanalyse 12 · STU ergänzt**
>
> 12/14 Fachbereiche analysiert und dokumentiert; kein Engine-Fertigstellungsgrad. Neuer STU-Abschnitt weiter unten. 45 neue native Tasks offen. Frühere Fachwidgets bleiben historische Momentaufnahmen.

> **🎧 Fachanalyse 11 · AUD ergänzt**
>
> 11/14 Fachbereiche analysiert und dokumentiert; kein Engine-Fertigstellungsgrad. Neuer AUD-Abschnitt weiter unten. 52 neue native Tasks offen; frühere Fachwidgets bleiben historische Momentaufnahmen.

> **🗺️ Fachanalyse 10 · WLD ergänzt**
>
> 10/14 Fachbereiche analysiert und dokumentiert; kein Engine-Fertigstellungsgrad. WLD-Abschnitt in dieser Note weiter unten. Alle neuen Tasks offen; frühere Fachwidgets bleiben historische Momentaufnahmen.

**Engine-Pins, gemeinsame Prüfpfade und sichere Übergaben** · Stand **5. Dezember 2026**

- **Engine-Consumer-Pins** · 2
- **Verknüpfte Integrationsaufgaben** · 3
- **Gemeinsame Referenz** · Nysa / Nysa-3

**Integration**  **Pin-Gate offen**

> **Hinweis**
>
> Aktuelle Engine main und Game-/Studio-Pins unterscheiden sich. #128 ist gemergt, Consumer-Abnahme am neuen Stand ist nicht belegt.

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

## 📌 Aktuelle Revisionen

Stand des GitHub-Abrufs am 05.12.2026.

| Bezug | Commit |
| --- | --- |
| Engine main | `b1d639714f68d0d472e1cf8e9c56786522a390ef` |
| Nemisis main | `2abcee7e51987c221c7bb60c9b6f2874d54ce116` |
| Nemisis `cmake/novacore-revision.txt` | `4957f2de14a10a8a49c74bc18d77e3904e5375bf` |
| Nemisis `cmake/novacore-ui-revision.txt` | `4957f2de14a10a8a49c74bc18d77e3904e5375bf` |

### 🔄 Engine #128 und Consumer-Pins

Engine [#128](https://github.com/YoungJibbit95/Novacore-Engine/pull/128) ist neu gemergt (Grip-Offset-Authoring + Mesh-Box-Kollision), aber **nicht der aktuelle Nemisis-/Studio-Consumer-Pin**. Beide Pins verweisen auf den integrierten Skybox-/Highlight-Stand aus [#127](https://github.com/YoungJibbit95/Novacore-Engine/pull/127) und [#136](https://github.com/YoungJibbit95/Nemisis/pull/136). Erst bei verifizierter Erreichbarkeit, exaktem Candidate-/Consumer-Test und Freigabe gemeinsam migrieren. Niemals temporäre Validierungspins blind mergen.

### ✅ Revisionsabgleich

↳ [HQ · P0 · Revisionsregister vor Consumer-Test aktualisieren](../INTEGRATION.md#hq-3d61414d)
Beide Main-Branches, beide Game-Pins und Erreichbarkeit prüfen. Aktueller beobachteter Stand: Engine b1d639714f68d0d472e1cf8e9c56786522a390ef, Game 2abcee7e51987c221c7bb60c9b6f2874d54ce116, Pins 4957f2de14a10a8a49c74bc18d77e3904e5375bf. Keine Änderungen ohne Freigabe.

---

<a name="kapitel-2"></a>

## 🧪 Gemeinsamer Prüfpfad

### 🗺️ Nysa und Nysa-3

Historische Referenz (02.12): 17 Dokumentobjekte, 4 Mesh-Instanzen/3 GLBs und 12 Collider. Belege: [#98](https://github.com/YoungJibbit95/Nemisis/pull/98), Recovery. Neuere Integration: Nysa-3 Multiplayer-Layout, kategorisierte Vorschauen und Texturen ([#135](https://github.com/YoungJibbit95/Nemisis/pull/135)); nicht mit alten Objektzahlen gleichsetzen. Separat Facility als Zwei-Client-Match abnehmen. Helion: ursprüngliches Ziel 165 FPS bei 1080p (~6,06 ms), kein gemessener Istwert.

- **02.12 · Nysa** · Referenz-Roundtrip und native Shell dokumentiert
- **04.12 · Nysa-3** · Oberflächen, Katalog, Skybox und Pins integriert
- **05.12 · Engine #128** · Grip-Editing und Mesh-Kollision gemergt; Consumer-Pin älter

### 🧩 Zuständigkeit

Spiel owns Policy/Content; Engine owns Mechanismus; Studio owns Authoring. Meldet eine Studio-Karte einen Game-KCC-Fehler, bleibt die Repro im Studio-Register verlinkt; Fix-Verantwortung liegt beim Mechanismus-Eigentümer. Keine identischen Fix-Aufgaben in mehreren Bereichen.

- **Ownership** · Engine: generisch; Nemisis: Policy und Content; Studio: Authoring
- **Pin-Gate** · Beide Pins gemeinsam, nur nach Review und Tests

---

<a name="kapitel-3"></a>

## 🎨 Renderer-Consumer-Vertrag · RND-00–08

- **Engine** · Vulkan, Memory/Streaming, GPU Scene, generische Materials/Lighting/Decals/VFX, Renderer API
- **Nemisis** · Gameplay/Map/Content, Camera Policy, Operator/Weapon Presentation, Graphics UI und Competitive-Regeln
- **Studio** · Authoring/Asset Inspection/Diagnostics auf denselben Engine-Verträgen

Game `GameApp.cpp` (~2.877 Zeilen) und `DevRangeRenderScene.cpp` (~2.432 Zeilen) bündeln im Audit viele Präsentationsaufgaben. `RenderTuning.cpp` steuert Material-/Shadow-/Sky-Optionen; `DevAssetBindings.cpp` lädt CPU-Meshes via glTF. Renderer API kompatibel erweitern, Game-Adapter schrittweise migrieren. Engine darf niemals von Nemisis abhängen; Studio verwendet dieselben Assets und Render Settings. Keine Pin-Änderung durch Planung.

- [ ] Exakte Game- und beide Engine-Pins vor jedem Consumer-Test lesen
- [ ] Änderung zuerst im Engine-Sandbox-Contract, dann Nemisis Nysa/Match und Studio Play Map prüfen
- [ ] Performance-/Visual-Gate von Headless und Merge trennen
- [ ] Produktion erst nach Freigabe, beide Pins gemeinsam migrieren

---

<a name="kapitel-4"></a>

## 📦 Asset-Consumer-Vertrag · AST-00–10 × RND-00–08

**Audit 05.12.2026** · Engine `b1d6397` und Game `2abcee7` erneut abgefragt; keine Änderung an den vorhandenen Pins oder Merge-/Abnahmestatus. Der Asset-Fachplan ist in den bestehenden Development-/Roadmap-/QA-Notes dokumentiert.

- **AST → RND** · Formatneutrale Mesh-/Texture-/Material-/Instance-Daten, LOD Error, Mip/Chunk Directory, immutable CPU revisions.
- **RND → AST** · Capabilities, Heap Budget, Upload Completion, Resource Handle, visibility/texel feedback.
- **AST → Physics/Animation** · Cooked Collision/Query, Skeleton/Clip/Rig/Sockets; autoritativ unabhängig von Render-LOD.
- **AST → Server** · Hard/Server Dependency Closure, Match-critical T0 und Content-Compatibility-Hash.
- **Studio/Nemisis → AST** · Import profiles, typed LoadPlan/Leases, material override, save/open/play und sichere Revisionswechsel.

**Kanonische gemeinsame Tasks:** RND-02 GPU-Uploads (AST-07), Runtime-Chunks/KTX2 (AST-P05), AssetStreamer (AST-07/08), Mip-/Geometry-Residency (AST-08). Die Native IDs bleiben identisch; AST-Roadmap zeigt dieselben Tasks. RND-03/04 GPU Scene und Material Binding nutzen AST-02/05-Daten. AST-10 und RND-08 teilen Hardware-/Frame-Time-Berichte, prüfen jeweils ihren eigenen Scope.

- **Contract Freeze** · Asset/Resource/Geometry/Material IDs, Revision und Lifetime definieren.
- **Vertical Slice** · Ein GLB/Texture → validated chunk → async read/decode → RND upload → sichtbare Map.
- **Consumer** · Dieselbe Revision in Studio und Nemisis; Collision/Surface/Socket- und Material-Parität.
- **Acceptance** · Cold/Warm, Cancel, memory pressure und Server-only Package; exakte Pins, keine automatische Migration.

↳ [ENG · P0 · RND-02 · Runtime-Chunks und komprimierte Texturen pilotieren](../engine/tasks/RND.md#eng-9c01f91b)
Gemeinsamer KTX2/Chunk-Pilot, bestehende ID.

↳ [ENG · P0 · RND-02 · Asset-Streamer mit I/O, Decode und Residency verbinden](../engine/tasks/RND.md#eng-94def849)
Gemeinsamer Load-Scheduler, bestehende ID.

↳ [NEM · P0 · AST-09 · AST-P06 · Game-Asset-Loading an gemeinsame Engine-Verträge migrieren](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/AST.md#nem-04d2ce63)
Nemisis nutzt dieselben Runtime-Verträge.

↳ [STU · P1 · AST-09 · Content Import Wizard und transaktionalen Reimport integrieren](../studio/tasks/AST.md#stu-c12af618)
Studio importiert und registriert über dieselben Engine-Verträge.

↳ [ENG · P0 · AST-10 · Content-Produktionsgates, Clean Checkout und Stress-Matrix abnehmen](../engine/tasks/AST.md#eng-6fbcbb19)
AST-10 · Nachweise vor Produktionsabnahme, Pin separat freigeben.

---

<a name="kapitel-5"></a>

## 🔗 Physics-Consumer-Vertrag · PHY-00–11 × RND × AST

**Audit 03/14 · 05.12.2026** · **Planung** **Abnahme offen**

Die Engine besitzt derzeit einen spezialisierten KCC und optionalen Jolt-RigidBody-Adapter. Der Game-Pfad verwendet `FacilityMotor`/`GreyboxCollision` und `MatchArena`, nicht direkt `stepCharacterMotor`; Matchserver 60 Hz, historische Pose-Query (12 Ticks) vorhanden. Gemeinsame Query Geometry, dt-/Support-Vertrag, tatsächliche Capsule-Narrowphase und Shape/Collider-IDs bilden das PHY-Fundament. Keine Pin-Migration, kein Backend-Wechsel durch diesen Dokumentationsstand.

- **PHY-01/03/04/05 → MOV** · Desired Motion / Resolved Collision, Ground State, Stance, Support Anchor, Recovery, klare Tick-Semantik; Movement-/Ability-Tuning im Game
- **AST-02/03/05/06 → PHY-02/06/07/10** · Typed asset GUID/revision, Collision-/Surface-Cook, client/server package closure; PHY besitzt native shapes/solver/load, kein zweiter Cooker
- **RND-03/04/06/08 ↔ PHY-07/10** · Shared SurfaceType, Physics Snapshot, DebugDraw, decals/audio/FX über bestätigte contacts; Render LOD niemals authority
- **PHY-09 → NET/Server** · Canonical State, read-only historical query revision, pose/shape IDs, support history; Match-/Timing-/Fairness-Policy separat
- **AST Skeleton / Animation ↔ PHY-09** · Stable bone IDs und Physics Pose, getrennt von cosmetic render pose/LOD
- **PHY-08 → CORE** · Shared CPU jobs, per-worker scratch, barriers, budget und determinism; keine unkoordinierten Pools
- **World/Studio ↔ PHY-10** · Authored shape/proxy transforms, collision channels, Joint/Surface/CharacterProfile, save/open roundtrip
- **Audio ↔ PHY-07** · Surface IDs und bestätigte Ereignisse, pre-solve depth nicht als impulse

### 🚦 Reihenfolge und parallele Arbeit

- Zuerst bestehendes KCC/Jolt/Sandbox-Gate + neue instrumentierte Baseline, Correctness-Slices PHY-01; keine semantische Umstellung ohne Legacy-Replay. Danach Registry/Query/Broadphase und A/B/C-Vergleich; 32-cm-Curb-Mismatch als offenes Gate.
- Jolt-Refactor unabhängig in kleinem Slice möglich, nach stabiler API. Threads erst nach sicherer Capture-Implementierung, gemeinsame Core-Job-Architektur später. General solver bleibt Jolt, no-Jolt-Build bleibt verfügbar.
- AST-05 Collision-Cook und Surface-Type, AST-06 Packages, RND-08 Diagnostics und bestehende #128/Nysa-Roundtrip-Gates verwenden. Engine produziert technische Mechanismen, Nemisis besitzt gameplay-/match-policy, Studio bearbeitet Engine-Verträge.
- PHY-09 liefert geometrische State/History/Query-Verträge; Netzwerk und Movement erhalten separate spätere Fachpläne. Keine Änderung von Rewind-Fenster, Player collision policy, Simulation rate oder Gameplay-Tuning ohne Entscheidung und Consumer-Tests.

- [ ] Engine-/Game-Revision und tatsächliche Pins vor Implementierung abgleichen
- [ ] Kanonische Collision-/Surface-/Skeleton-/World-Revision dokumentieren
- [ ] Bestehende Tests/Owner-Gates erhalten und neue PHY-Nachweise zuordnen
- [ ] Headless/server-only Cook ohne GPU-Ressourcen belegen
- [ ] Kein konkurrierendes Asset-/Renderer-/Movement-/Physics-System entwickeln

↳ [ENG · P1 · AST-05 · Collision-/Surface-Cook-Vertrag für Render, Physics und Server](../engine/tasks/AST.md#eng-24e48618)
Gemeinsamer Contract; native Abhängigkeiten in Roadmap und Task prüfen.

↳ [ENG · P1 · AST-05 · Material-/Shader-Asset-Cook und Surface-Type-Referenzen definieren](../engine/tasks/AST.md#eng-89dd22b8)
Gemeinsamer Contract; native Abhängigkeiten in Roadmap und Task prüfen.

↳ [ENG · P0 · AST-06 · Versionierte Asset-Packages und Client-/Server-Closure pilotieren](../engine/tasks/AST.md#eng-adb82a30)
Gemeinsamer Contract; native Abhängigkeiten in Roadmap und Task prüfen.

↳ [ENG · P0 · PHY-04 · Desired Motion / Resolved Collision als generischen Character-Vertrag schneiden](../engine/tasks/PHY.md#eng-e8930e09)
Gemeinsamer Contract; native Abhängigkeiten in Roadmap und Task prüfen.

↳ [ENG · P0 · PHY-03 · Gemeinsame Ray-/Shape-/Overlap-Query-API mit Filter und Fehlerstatus schneiden](../engine/tasks/PHY.md#eng-d7a18692)
Gemeinsamer Contract; native Abhängigkeiten in Roadmap und Task prüfen.

↳ [ENG · P0 · PHY-09 · Canonical Physics State, deterministische Hashes und historische Query-Snapshots](../engine/tasks/PHY.md#eng-146543f4)
Gemeinsamer Contract; native Abhängigkeiten in Roadmap und Task prüfen.

↳ [ENG · P1 · PHY-10 · PHY-P10a · Cooked Collision Shapes laden und World/Server anbinden](../engine/tasks/PHY.md#eng-f1fec137)
Gemeinsamer Contract; native Abhängigkeiten in Roadmap und Task prüfen.

↳ [STU · P2 · RND-08 · Renderer-Diagnostik und Authoring in bestehende Studio-Views integrieren](../studio/tasks/RND.md#stu-e064ae8e)
Gemeinsamer Contract; native Abhängigkeiten in Roadmap und Task prüfen.

↳ [ENG · P0 · PHY-11 · Physics Production Acceptance und Server-/Movement-/SDK-Gates abnehmen](../engine/tasks/PHY.md#eng-4082939a)
Gemeinsamer Contract; native Abhängigkeiten in Roadmap und Task prüfen.

---

<a name="kapitel-6"></a>

## 🚦 Abnahme und Migration

- **Integrationsaufgaben abgeschlossen (0/3)** · 0 %

*Momentaufnahme der verknüpften Tasks; kein Gesamtfortschritt. Bei Statusänderungen abgleichen.*

- **1 · Gate** · Exakte Engine-/Spiel-SHA und ggf. Build-Hash erfassen.
- **2 · Gate** · Eigenständige Engine-Contract-Tests und passende Spieltests mit demselben Pin.
- **3 · Gate** · Native Studio-Interaktion und Karte speichern → neu öffnen → Play Map testen.
- **4 · Gate** · Bei sichtbaren Änderungen: Hardware/Backend, Auflösung, DPI, Szene, Kamera und Bilder/Trace.
- **5 · Gate** · Unabhängige Prüfung und bei Produktentscheidungen Owner-Freigabe; erst dann Produktionsmigration.
- **6 · Gate** · Post-Merge-Tests und aktuelle Pins festhalten.

### 🧪 Kandidat prüfen

↳ [HQ · P0 · #128-Kandidat gegen Game und Studio validieren](../INTEGRATION.md#hq-d697e9b8)
Nur isolierter Checkout bzw. Kandidat mit exakt gepaarten Pins; Engine-Contracts, SDK, Game/Studio-Gates und native #128-Workflows. [#128](https://github.com/YoungJibbit95/Novacore-Engine/pull/128). Bei Fehler zuerst Ursache und Owner klären.

### 📦 Produktionspin freigeben

↳ [HQ · P0 · Produktionspin nach Freigabe migrieren](../INTEGRATION.md#hq-b7530974)
Nur nach bestandenen Candidate-Gates und ausdrücklicher Freigabe beide Pin-Dateien gemeinsam auf den tatsächlich integrierten und erreichbaren Engine-Commit migrieren; Post-Merge-Tests und Register aktualisieren.

### ✅ Gemeinsame Definition of Done

- [ ] Engine SHA und beide Game-Pins erneut lesen
- [ ] Exakten Consumer builden und relevante Gates laufen lassen
- [ ] Nysa-/Nysa-3-Roundtrip mit Versionsangabe
- [ ] Owner-/Review-Freigabe und Post-Merge-Gates

---

<a name="kapitel-7"></a>

## 🗓️ Review-Verlauf

- **05.12** · Revisionsregister initialisiert
- **Nächster Review** · Consumer-Kompatibilität bewerten

---

<a name="kapitel-8"></a>

## 🔗 Fachplan 04 · MOV × RND / AST / PHY / NET

**Auditbasis:** Engine `b1d639714f68d0d472e1cf8e9c56786522a390ef`, Game `2abcee7e51987c221c7bb60c9b6f2874d54ce116`. Beide in der Bereich-04-Analyse erneut abgefragte veröffentlichte Main-Stände (05.12.2026). Bestehende Engine-/UI-Pins und #128-Gates bleiben unverändert. Kein Repin, kein PR, kein neuer Build. Weitere lokale Agent-Änderungen nicht enthalten.

- **PHY-01/04/05 → MOV** · dt, confirmed support/stance/velocity, normalbasierte Response, moving support; keine zweite Collision-Technologie
- **PHY-07 + AST-05 → MOV-03/05** · SurfaceType, traction/friction, slide/Wallrun flags, Audio/FX getrennt
- **AST-03/07 → MOV-09/10** · stabile Profile/Action-IDs, schema/hash, atomic reimport, last-known-good
- **RND-05/06 → MOV-08** · Frame Pacing, Motion Vectors, Camera/FP Pose Extraction; Input cursors bleiben MOV
- **PHY-09 → MOV-09 → NET** · vollständiger Sim-State, support/collision revision, profile fingerprint, restore/replay; Packet-/Rewind-Policy folgt NET
- **MOV → Animation/Audio** · confirmed movement events, predicted/confirmed/cancelled IDs, keine doppelte Presentation
- **Core / PHY-08 / MOV-08** · gemeinsame Tick-/Catch-up-/Job-Policy; kein separater unkoordinierter Scheduler
- **Studio → Game/Engine** · gleiche Profile, Input Assets und Movement Runtime, CPU/native/Owner-Roundtrip

### 📌 Verbindliche Eigentümer und nächste Integrationsgates

| Vertrag | Owner | Consumer / Gate |
| --- | --- | --- |
| Collision / Support / Stance | PHY | MOV berechnet desired motion, konsumiert resolved result |
| Movement Policy / Profile | MOV Engine + Game | Training, Match, Studio gleiche Revisionen |
| HoloStep / Gravity Boots | Nemisis | generischer Ability-Vertrag, bestätigte Events |
| Input Device, Action, Clock | MOV / Core | Game/Studio contexts, command timeline |
| GPU Render / Present | RND | Camera pose & timing trace, kein Gameplay-State |
| Asset GUID / Cook / Reload | AST | validierte Movement/Action Profiles |
| Historical state / packets | NET später + PHY-09/MOV-09 | kein Rewind-/Transport-Rewrite vor Audit |

**Profile-Fingerprint** muss schema/version/tickrate/capsule/collision revision/ability params berücksichtigen, nicht lokale Sensitivity oder rein kosmetische Settings. **Owner-Entscheidungen** (neue Ability Chains, Momentum balance, 120/128 Hz, Vault, Reduced Motion Defaults) bleiben offen. Prioritätsklassen P0/P1/P2 sind fachliche Vorschläge, keine Termine. Abnahme bestehender Engine-/Game-/Studio-Pins wird nicht durch diese Dokumentation ersetzt.

↳ [ENG · P0 · PHY-04 · Desired Motion / Resolved Collision als generischen Character-Vertrag schneiden](../engine/tasks/PHY.md#eng-e8930e09)
Bestehende native Aufgabe bleibt kanonisch; siehe ergänzten MOV-Integrationsvertrag im Task.

↳ [ENG · P0 · PHY-04 · Multi-Plane Sweep-and-Slide und bounded Contact Recovery stabilisieren](../engine/tasks/PHY.md#eng-6e50306f)
Bestehende native Aufgabe bleibt kanonisch; siehe ergänzten MOV-Integrationsvertrag im Task.

↳ [ENG · P0 · PHY-01 · PHY-P02b · Gemeinsame Stance- und Stand-up-Clearance implementieren](../engine/tasks/PHY.md#eng-75b2a527)
Bestehende native Aufgabe bleibt kanonisch; siehe ergänzten MOV-Integrationsvertrag im Task.

↳ [ENG · P1 · PHY-07 · Physics Material Registry und Surface Response aus AST anbinden](../engine/tasks/PHY.md#eng-df81c9b9)
Bestehende native Aufgabe bleibt kanonisch; siehe ergänzten MOV-Integrationsvertrag im Task.

↳ [ENG · P1 · RND-05 · Frame Pacing, Dynamic Resolution und Postprocessing härten](../engine/tasks/RND.md#eng-055604f3)
Bestehende native Aufgabe bleibt kanonisch; siehe ergänzten MOV-Integrationsvertrag im Task.

↳ [ENG · P1 · AST-07 · Transaktionalen Reimport und Hot Reload mit Revision Swap entwickeln](../engine/tasks/AST.md#eng-b3510e93)
Bestehende native Aufgabe bleibt kanonisch; siehe ergänzten MOV-Integrationsvertrag im Task.

↳ [ENG · P0 · PHY-09 · Canonical Physics State, deterministische Hashes und historische Query-Snapshots](../engine/tasks/PHY.md#eng-146543f4)
Bestehende native Aufgabe bleibt kanonisch; siehe ergänzten MOV-Integrationsvertrag im Task.

↳ [ENG · P0 · MOV-02 · Generisches Movement Framework auf PHY Desired Motion / Resolved Collision aufbauen](../engine/tasks/MOV.md#eng-d1d900a6)
Kompatible Engine-API für MovementIntent, MovementProfile, MotorState, desired motion und bestätigte Bewegung. Reusable operation math und Extension Points für Spiel-Policy; Physics bleibt Geometrie/Support/clearance. Kein zweiter KCC. Bestehende Engine Sandbox- und Installed-SDK-Consumer als Adapter erhalten.

↳ [ENG · P0 · MOV-09 · MOV-P07a · Versioniertes, validiertes Movement Profile Asset definieren](../engine/tasks/MOV.md#eng-baf0d5d9)
Canonical profile schema mit eindeutigen SI-Einheiten, schema/revision/hash, bounds/finite/cross-field checks, ability refs und tickrate. Seconds in Authoring, kanonische Tick deadlines mit dokumentierter rounding policy. AST Registry/Hot Reload nutzen; last-known-good bei Fehler. Keine neuen Defaults ohne Freigabe.

↳ [NEM · P0 · MOV-09 · MOV-P07b · Gemeinsame Training-/Match-Profile und Compatibility Gate anbinden](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/MOV.md#nem-7f40aa9a)
Explizite gemeinsame, validierte Profile-Quelle in GameApp, MatchArena, PrivateMatch und server. Fingerprint aus profile/schema/tickrate/capsule/collision revision/ability params; Client mismatch ablehnen, live Match frozen. Development hot reload nur kontrolliert. Keine Änderung des bestehenden network protocol ohne koordinierte Migration.

↳ [NEM · P0 · MOV-09 · Kanonischen Movement State und vollständige Prediction Serialization migrieren](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/MOV.md#nem-9b0d04d7)
Ein versioniertes Schema für alle Sim-relevanten Felder, support anchor/revision, consumed intent IDs, timers/ability, tick/profile hash. Remote Präsentationsdaten separat. Roundtrip-/new-field completeness tests. Pending queue full/input gap semantics mit NET definieren; keine zweite Replay-Engine und keine dekorativen Daten als Authority.

↳ [NEM · P0 · MOV-11 · Movement Production Acceptance mit Input-, Camera-, Match- und Owner-Gates abnehmen](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/MOV.md#nem-9c8f3d71)
Vollständige Regression, Software Input Latency und physische Input-to-Photon-Messung, echte Keyboard/Maus/Gamepad, 30/60/144/165/240 render, 60 baseline und 120/128 candidates; 12-player Match mit PHY/NET Gates. Hardware/Build/Map/Profile exact, P50/P95/P99 und first divergence. Owner-Spielgefühl separat.

---

<a name="kapitel-9"></a>

## 📚 Quellen & Belege

- [#128](https://github.com/YoungJibbit95/Novacore-Engine/pull/128)
- [#127](https://github.com/YoungJibbit95/Novacore-Engine/pull/127)
- [#136](https://github.com/YoungJibbit95/Nemisis/pull/136)
- [#98](https://github.com/YoungJibbit95/Nemisis/pull/98)
- [#135](https://github.com/YoungJibbit95/Nemisis/pull/135)
- [Engine main](https://github.com/YoungJibbit95/Novacore-Engine/commit/b1d639714f68d0d472e1cf8e9c56786522a390ef)
- [Nemisis main](https://github.com/YoungJibbit95/Nemisis/commit/2abcee7e51987c221c7bb60c9b6f2874d54ce116)
- [cmake/novacore-revision.txt](https://github.com/YoungJibbit95/Nemisis/blob/main/cmake/novacore-revision.txt)
- [cmake/novacore-ui-revision.txt](https://github.com/YoungJibbit95/Nemisis/blob/main/cmake/novacore-ui-revision.txt)
- [docs/recovery/PROGRESS.md](https://github.com/YoungJibbit95/Novacore-Engine/blob/main/docs/recovery/PROGRESS.md)
- [docs/recovery/PROGRESS.md](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/recovery/PROGRESS.md)

- [Asset Audit Engine Main](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/docs/12_ASSET_PIPELINE_STREAMING.md)
- [Nemisis Loading Worker](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/GameApp.cpp#L1915-L2021)
- [World Mesh Resources](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/assets/WorldMeshResources.cpp)
- [Physics CMake](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/physics/CMakeLists.txt)
- [CharacterController API](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/include/novacore/physics/CharacterController.hpp)
- [PhysicsSystem API](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/include/novacore/physics/PhysicsSystem.hpp)
- [RigidBodyWorld API](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/include/novacore/physics/RigidBodyWorld.hpp)
- [Character Controller](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/physics/CharacterController.cpp)
- [Character Sweeps](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/physics/character/CharacterSweeps.cpp)
- [Contact Handling](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/physics/character/CharacterContacts.cpp)
- [Sweep Footprint](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/physics/character/CharacterSweepFootprint.cpp)
- [Character Probes](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/physics/character/CharacterProbes.cpp)
- [Geometry helpers](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/physics/character/CharacterGeometry.hpp)
- [Motor](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/physics/PhysicsSystem.cpp)
- [Jolt Adapter](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/physics/RigidBodyWorld.cpp)
- [AuthoredCollision](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/physics/authoring/AuthoredCollision.cpp)
- [Jolt Build](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/cmake/Physics.cmake)
- [CharacterVirtual Test](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tests/character_virtual_comparison.cpp)
- [KCC Tests](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tests/physics_kcc_tests.cpp)
- [RigidBody Tests](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tests/rigid_body_tests.cpp)
- [Physics Adoption · historische Evidenz](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/docs/recovery/PHYSICS_ADOPTION.md)
- [Modular Architecture](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/docs/architecture/MODULAR_ARCHITECTURE.md)

- [Facility Motor](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/movement/FacilityMotor.cpp)
- [GreyboxCollision](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/dev/GreyboxCollision.cpp)
- [Greybox Query API](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/include/nemisis/dev/GreyboxCollision.hpp)
- [Movement System](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/movement/MovementSystem.cpp)
- [GameApp fixed tick](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/GameApp.cpp#L456-L588)
- [DevRange Rigid Bodies](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/dev/DevRangeRigidBodies.cpp)
- [AuthoredWorld](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/world/AuthoredWorld.cpp)
- [MatchRules](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/net/MatchRules.cpp)
- [Match History API](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/include/nemisis/net/MatchRules.hpp)
- [MatchSimulation](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/net/MatchSimulation.cpp)
- [Matchserver timing](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/net/FacilityMatch.cpp)
- [FacilityMatchClient](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/net/FacilityMatchClient.cpp)
- [Range Query Geometry](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/dev/DevTargetRange.cpp)
- [PrivateMatch](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/net/PrivateMatch.cpp)

**MOV · Quellcode-Audit (05.12.2026, feste Revisionen)**

- [Application.cpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/core/Application.cpp)
- [Application.hpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/include/novacore/core/Application.hpp)
- [FixedStep.cpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/core/FixedStep.cpp)
- [Window.cpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/platform/Window.cpp)
- [InputAction.hpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/include/novacore/platform/InputAction.hpp)
- [InputAction.cpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/platform/InputAction.cpp)
- [Input.cpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/platform/Input.cpp)
- [PhysicsSystem.hpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/include/novacore/physics/PhysicsSystem.hpp)
- [MovementSystem.cpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/movement/MovementSystem.cpp)
- [MovementSystem.hpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/include/nemisis/movement/MovementSystem.hpp)
- [MovementTuning.hpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/include/nemisis/movement/MovementTuning.hpp)
- [MovementTech.hpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/include/nemisis/movement/MovementTech.hpp)
- [MovementConfig.cpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/movement/MovementConfig.cpp)
- [player_movement.json](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/configs/movement/player_movement.json)
- [FacilityMotor.cpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/movement/FacilityMotor.cpp)

---

<a name="kapitel-10"></a>

## 🔗 NET · Gemeinsame Integration und Revisionsregister

**Revisions- und Ownership-Stand 06.12.2026.** [Engine main](https://github.com/YoungJibbit95/Novacore-Engine/tree/b1d639714f68d0d472e1cf8e9c56786522a390ef/) `b1d639714f68d0d472e1cf8e9c56786522a390ef` · [Game main](https://github.com/YoungJibbit95/Nemisis/tree/2abcee7e51987c221c7bb60c9b6f2874d54ce116/) `2abcee7e51987c221c7bb60c9b6f2874d54ce116` · Game Pins [Engine](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/cmake/novacore-revision.txt) und [UI](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/cmake/novacore-ui-revision.txt): beide `4957f2de14a10a8a49c74bc18d77e3904e5375bf`. Audit main und installierter Consumer-Pin unterscheiden. Nexus-Format gegen [Nexus-Ecosystem 919a1e8](https://github.com/YoungJibbit95/Nexus-Ecosystem/tree/919a1e899f260cda216d3f4384155dcf13507ccd) abgeglichen. Keine neuen Build-/Merge-Nachweise.

- **AST** · Gameplay assets, Skeleton/Rig revisions, Server Package Closure, leases
- **PHY** · Unified Queries, shape identities, collision revision, immutable historical world
- **MOV** · timestamped Input Events, movement state/profile, replay und camera correction
- **NET** · transport, clocks, ACK, snapshot baselines, rewind policy contract
- **RND / Animation** · presentation timing, gameplay pose vs render pose, debug draw
- **Core / Server** · fixed tick / bounded jobs und später Hosting/Lifecycle

### 🧬 Gemeinsame technische Übergaben

| Vertrag | Verantwortlich | NET-Verwendung |
| --- | --- | --- |
| Collision / historical query | PHY-03/09 | NET-09/10 konsumiert, kein zweiter Solver |
| Gameplay rig / cooked assets | AST-05/06 + PHY-09 | versionierte headless Pose und History |
| Input identity | MOV-07 | target tick und apply/skip ACK |
| Owner prediction | MOV-09 + PHY-09 | canonical schema und bounded replay |
| Presentation correction | MOV-08/RND | net correction results, kein zweiter Camera Rig |
| Events | MOV-09 | stable IDs/confirmed state |
| Production transport | NET-02/03 | Server Lifecycle in Bereich 06 |

### 🔗 Kanonische bestehende Tasks / native Links

↳ [NEM · P0 · Reproduzierbaren vollständigen Match-Test erstellen/prüfen](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/BASE.md#nem-7893fa02)
Gemeinsamer kanonischer Task; NET nutzt dieselbe ID und ergänzt die Consumer-Abnahme.

↳ [NEM · P0 · Facility mit zwei echten Clients manuell abnehmen](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/BASE.md#nem-e09692a3)
Gemeinsamer kanonischer Task; NET nutzt dieselbe ID und ergänzt die Consumer-Abnahme.

↳ [NEM · P1 · HUD & Match-Replikation vergleichen](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/BASE.md#nem-bf5967c0)
Gemeinsamer kanonischer Task; NET nutzt dieselbe ID und ergänzt die Consumer-Abnahme.

↳ [NEM · P2 · 6v6 und weitere Modi entscheiden](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/BASE.md#nem-41c6f3f3)
Gemeinsamer kanonischer Task; NET nutzt dieselbe ID und ergänzt die Consumer-Abnahme.

↳ [NEM · P2 · Match-Gate auf Nysa / Helion übertragen](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/BASE.md#nem-78b178e8)
Gemeinsamer kanonischer Task; NET nutzt dieselbe ID und ergänzt die Consumer-Abnahme.

↳ [ENG · P0 · PHY-03 · PHY-P03 · Kanonische statische Query-Geometrie für Movement und virtuelle Trefferprüfungen](../engine/tasks/PHY.md#eng-52135e30)
Gemeinsamer kanonischer Task; NET nutzt dieselbe ID und ergänzt die Consumer-Abnahme.

↳ [NEM · P0 · PHY-09 · PHY-P03 Consumer · Range/Match auf gemeinsame World Queries migrieren](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/PHY.md#nem-f82fb27b)
Gemeinsamer kanonischer Task; NET nutzt dieselbe ID und ergänzt die Consumer-Abnahme.

↳ [ENG · P0 · PHY-09 · Canonical Physics State, deterministische Hashes und historische Query-Snapshots](../engine/tasks/PHY.md#eng-146543f4)
Gemeinsamer kanonischer Task; NET nutzt dieselbe ID und ergänzt die Consumer-Abnahme.

↳ [ENG · P1 · PHY-09 · Historischen Hitbox-Asset-/Physics-Pose-Vertrag vorbereiten](../engine/tasks/PHY.md#eng-87e1a6ed)
Gemeinsamer kanonischer Task; NET nutzt dieselbe ID und ergänzt die Consumer-Abnahme.

↳ [ENG · P0 · PHY-05 · Moving-/Rotating-Support mit Start-/Target-Pose und lokalen Anchors](../engine/tasks/PHY.md#eng-e4f9a8ba)
Gemeinsamer kanonischer Task; NET nutzt dieselbe ID und ergänzt die Consumer-Abnahme.

↳ [ENG · P1 · AST-05 · Skeleton-/Animation-Assets separat cooken und Kompression prüfen](../engine/tasks/AST.md#eng-5060b20d)
Gemeinsamer kanonischer Task; NET nutzt dieselbe ID und ergänzt die Consumer-Abnahme.

↳ [ENG · P0 · AST-06 · Versionierte Asset-Packages und Client-/Server-Closure pilotieren](../engine/tasks/AST.md#eng-adb82a30)
Gemeinsamer kanonischer Task; NET nutzt dieselbe ID und ergänzt die Consumer-Abnahme.

↳ [ENG · P0 · AST-07 · Typisierte Asset Handles, Revisionen und CPU-Leases entwickeln](../engine/tasks/AST.md#eng-dd651d0b)
Gemeinsamer kanonischer Task; NET nutzt dieselbe ID und ergänzt die Consumer-Abnahme.

↳ [NEM · P0 · MOV-07 · MOV-P02b · Game Command Timeline auf Event-Sequenzen migrieren](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/MOV.md#nem-649efa77)
Gemeinsamer kanonischer Task; NET nutzt dieselbe ID und ergänzt die Consumer-Abnahme.

↳ [NEM · P0 · MOV-09 · Kanonischen Movement State und vollständige Prediction Serialization migrieren](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/MOV.md#nem-9b0d04d7)
Gemeinsamer kanonischer Task; NET nutzt dieselbe ID und ergänzt die Consumer-Abnahme.

↳ [NEM · P0 · MOV-09 · MOV-P07b · Gemeinsame Training-/Match-Profile und Compatibility Gate anbinden](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/MOV.md#nem-7f40aa9a)
Gemeinsamer kanonischer Task; NET nutzt dieselbe ID und ergänzt die Consumer-Abnahme.

↳ [ENG · P1 · MOV-09 · Movement Events, Presentation Dedup und Animation-/Audio-Vertrag definieren](../engine/tasks/MOV.md#eng-fc60e4e4)
Gemeinsamer kanonischer Task; NET nutzt dieselbe ID und ergänzt die Consumer-Abnahme.

↳ [NEM · P1 · MOV-08 · MOV-P09b · Collision-aware Camera Travel und visuelle Reconciliation verbessern](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/MOV.md#nem-6c46614c)
Gemeinsamer kanonischer Task; NET nutzt dieselbe ID und ergänzt die Consumer-Abnahme.

↳ [STU · P1 · MOV-10 · MOV-P10b · Movement Laboratory, Replay Timeline und Profile A/B in Diagnostics](../studio/tasks/MOV.md#stu-cbbad4f3)
Gemeinsamer kanonischer Task; NET nutzt dieselbe ID und ergänzt die Consumer-Abnahme.

↳ [STU · P1 · PHY-10 · PHY-P10b · Physics Inspector, Collision Authoring und Debug Draw in vorhandene Views integrieren](../studio/tasks/PHY.md#stu-f1c84b48)
Gemeinsamer kanonischer Task; NET nutzt dieselbe ID und ergänzt die Consumer-Abnahme.

↳ [ENG · P1 · RND-05 · Frame Pacing, Dynamic Resolution und Postprocessing härten](../engine/tasks/RND.md#eng-055604f3)
Gemeinsamer kanonischer Task; NET nutzt dieselbe ID und ergänzt die Consumer-Abnahme.

### 🔗 Neue NET-Gates

↳ [NEM · P0 · NET-03 · Match Compatibility Manifest und Ready-/Lifecycle-Integration](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/NET.md#nem-5f802b07)
Match Compatibility Manifest und Ready-/Lifecycle-Integration

↳ [ENG · P0 · NET-05 · NET-P07a · Generisches Reconciliation-/Replay-Framework begrenzen](../engine/tasks/NET.md#eng-259fd190)
NET-P07a · Generisches Reconciliation-/Replay-Framework begrenzen

↳ [NEM · P0 · NET-09 · NET-P04b · Serverseitig validierte Rewind-Time- und Fairness-Policy](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/NET.md#nem-240b4e32)
NET-P04b · Serverseitig validierte Rewind-Time- und Fairness-Policy

↳ [NEM · P1 · NET-10 · NET-P09 · Gameplay-Hitbox-Rig/Gameplay-Pose als Match-Consumer integrieren](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/NET.md#nem-62c563a0)
NET-P09 · Gameplay-Hitbox-Rig/Gameplay-Pose als Match-Consumer integrieren

↳ [ENG · P0 · NET-12 · NET-P10c · Transport-/Replication-/History-Contract Acceptance](../engine/tasks/NET.md#eng-4214c5aa)
NET-P10c · Transport-/Replication-/History-Contract Acceptance

↳ [NEM · P0 · NET-12 · NET-P10d · Match/WAN/Fairness- und Langzeit-Abnahme durchführen](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/NET.md#nem-ab36ad4a)
NET-P10d · Match/WAN/Fairness- und Langzeit-Abnahme durchführen

- [ ] Gemeinsame Datenverträge und exakte Pin-Version vor Implementierung bestätigt
- [ ] Kein doppelter Collision-/Movement-/Asset-/Transport-Stack
- [ ] CI/Headless, Consumer und WAN/Owner getrennt abgenommen
- [ ] Nächster Bereich 06 Dedicated Server: Hosting, Matchmaking, Recovery, Monitoring separat

**🔗 NET-Quellen · feste Audit-Revisionen**

- [engine/src/net/CMakeLists.txt](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/net/CMakeLists.txt)
- [engine/src/net/LocalDatagram.cpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/net/LocalDatagram.cpp)
- [engine/include/novacore/net/LocalDatagram.hpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/include/novacore/net/LocalDatagram.hpp)
- [engine/src/net/Client.cpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/net/Client.cpp)
- [engine/src/net/Server.cpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/net/Server.cpp)
- [engine/src/net/Protocol.cpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/net/Protocol.cpp)
- [engine/include/novacore/net/Protocol.hpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/include/novacore/net/Protocol.hpp)
- [engine/src/net/BitStream.cpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/net/BitStream.cpp)
- [engine/src/net/SnapshotReplication.cpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/net/SnapshotReplication.cpp)
- [engine/include/novacore/net/SnapshotReplication.hpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/include/novacore/net/SnapshotReplication.hpp)
- [engine/include/novacore/net/SequenceBuffer.hpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/include/novacore/net/SequenceBuffer.hpp)
- [engine/include/novacore/net/InterpolationBuffer.hpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/include/novacore/net/InterpolationBuffer.hpp)
- [tests/netcode_tests.cpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tests/netcode_tests.cpp)
- [docs/recovery/ROADMAP.md](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/docs/recovery/ROADMAP.md)
- [cmake/FacilityMatch.cmake](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/cmake/FacilityMatch.cmake)
- [game/src/net/FacilityMatch.cpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/net/FacilityMatch.cpp)
- [game/src/net/FacilityMatchClient.cpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/net/FacilityMatchClient.cpp)
- [game/src/net/FacilityMatchCodec.cpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/net/FacilityMatchCodec.cpp)
- [game/src/net/MatchSimulation.cpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/net/MatchSimulation.cpp)
- [game/src/net/MatchRules.cpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/net/MatchRules.cpp)
- [game/include/nemisis/net/MatchRules.hpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/include/nemisis/net/MatchRules.hpp)
- [game/src/net/GameAppMatch.cpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/net/GameAppMatch.cpp)
- [game/include/nemisis/net/RemoteMatchPlayback.hpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/include/nemisis/net/RemoteMatchPlayback.hpp)
- [game/src/net/SnapshotInterpolation.cpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/net/SnapshotInterpolation.cpp)
- [game/include/nemisis/net/PredictionHistory.hpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/include/nemisis/net/PredictionHistory.hpp)
- [game/src/net/CommandMessages.cpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/net/CommandMessages.cpp)
- [game/src/net/SnapshotMessages.cpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/net/SnapshotMessages.cpp)
- [game/src/net/LoopbackCommandBridge.cpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/net/LoopbackCommandBridge.cpp)
- [game/src/net/PrivateMatch.cpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/net/PrivateMatch.cpp)
- [game/include/nemisis/dev/DebugTarget.hpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/include/nemisis/dev/DebugTarget.hpp)
- [game/src/dev/DebugTarget.cpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/dev/DebugTarget.cpp)
- [game/src/dev/DevTargetRange.cpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/dev/DevTargetRange.cpp)
- [game/src/dev/GreyboxCollision.cpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/dev/GreyboxCollision.cpp)
- [tools/match_test_network.py](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/tools/match_test_network.py)
- [tests/match_rules_tests.cpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/tests/match_rules_tests.cpp)
- [tests/match_codec_tests.cpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/tests/match_codec_tests.cpp)
- [tests/match_lobby_timeout_tests.cpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/tests/match_lobby_timeout_tests.cpp)
- [tests/hosted_match.py](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/tests/hosted_match.py)
- [tests/local_facility_duel.py](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/tests/local_facility_duel.py)
- [tests/prediction_history_tests.cpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/tests/prediction_history_tests.cpp)
- [docs/recovery/PROGRESS.md#L1449-L1467](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/docs/recovery/PROGRESS.md#L1449-L1467)
- [cmake/novacore-revision.txt](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/cmake/novacore-revision.txt)
- [cmake/novacore-ui-revision.txt](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/cmake/novacore-ui-revision.txt)

---

<a name="kapitel-11"></a>

## 🔗 SRV · Integration & Revisionsregister · 06.12.2026

> **🖥️ Bereich 06 · Dedicated Server Technology**
>
> Stand 06.12.2026 · Novacore-Scaffold ≠ Nemisis echter Host. 60 Hz und ein Match pro Prozess bleiben Baseline; Linux Release, Shutdown/Recovery, sichere Kapazität und Fleet sind neue offene Abnahmen. Keine Umdeutung von Headless CI in Production-Reife.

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

### 🧩 Ownership und gemeinsame technische Datenverträge

- **RND** · Client Readiness, Debug Visualization; Presentation keine Server-Autorität
- **AST** · Server Closure, Cooked Collision/Surface, Gameplay Manifeste und immutable Asset Leases
- **PHY** · KCC/Dynamics, Query Geometry, Spawn Clearance, History und Solver/Job-Budgets
- **MOV** · Desired Motion, bestätigte Stance, Profile/Timer und Prediction-State
- **NET** · Transport, Command/ACK, Session/Epoch, Compatibility, Replication, Rewind und Event Identity
- **SRV** · Runtime Clock, MatchInstance, Process/Match/Allocation Lifecycle, Health, Result Outbox, Release und Kapazität
- **Animation (07)** · CPU Gameplay Pose/Hitbox unabhängig von Render LOD/GPU
- **Gameplay (08)** · Roster/Spawn-/End-/Abandon-/Overtime-Policy und Result Schema
- **Core/ECS (09)** · Allocator, Job Scheduler, World Mutation/Read-only Snapshots
- **World (10)** · Map revisions, Spawn Regions, Dynamic Objects
- **Studio (12)** · Vorhandene Diagnostics, Local Launcher und QA Inspector
- **Build/Platform (13)** · Headless Release, ABI, SDK und Deployment
- **QA (14)** · Replays, WAN, Soak und Production Gates

- **Input / Transport** · NET und MOV liefern validierte Commands
- **Simulation Clock** · SRV Schedule/Actual Start, Tick und dt
- **Physics / Movement** · gemeinsame PHY-/MOV-Verträge
- **Gameplay / History** · NET Event Commit, AST/PHY revisions, CPU Gameplay Pose
- **Publish / Lifecycle** · immutable Snapshots, SRV Health und Result
- **Betrieb** · getrennte Supervisor/Control Plane; keine externen Requests im Tick

**Compatibility:** Build SHA, Dependency/FP/ABI, Protocol, Movement Profile, Physics Config, Collision/Surface, Gameplay Hitbox Rig, Equipment, Ability Definitions, Match Rules und Rate. Keine automatische Pin-Migration. Gameplay State darf nicht von Renderer, UI, Audio, Netz-/Service-Wartezeit oder grafischem Asset Streaming abhängen. Native Links unten zeigen echte bestehende Aufgaben; neue SRV-Tasks referenzieren deren IDs.

↳ [HQ · P0 · Revisionsregister vor Consumer-Test aktualisieren](../INTEGRATION.md#hq-3d61414d)
Gemeinsame kanonische Aufgabe; SRV ergänzt den Server-Consumer und dessen Abnahme, kein neues Konkurrenzsystem.

↳ [NEM · P0 · Reproduzierbaren vollständigen Match-Test erstellen/prüfen](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/BASE.md#nem-7893fa02)
Gemeinsame kanonische Aufgabe; SRV ergänzt den Server-Consumer und dessen Abnahme, kein neues Konkurrenzsystem.

↳ [NEM · P0 · Facility mit zwei echten Clients manuell abnehmen](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/BASE.md#nem-e09692a3)
Gemeinsame kanonische Aufgabe; SRV ergänzt den Server-Consumer und dessen Abnahme, kein neues Konkurrenzsystem.

↳ [NEM · P2 · 6v6 und weitere Modi entscheiden](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/BASE.md#nem-41c6f3f3)
Gemeinsame kanonische Aufgabe; SRV ergänzt den Server-Consumer und dessen Abnahme, kein neues Konkurrenzsystem.

↳ [ENG · P1 · AST-05 · Collision-/Surface-Cook-Vertrag für Render, Physics und Server](../engine/tasks/AST.md#eng-24e48618)
Gemeinsame kanonische Aufgabe; SRV ergänzt den Server-Consumer und dessen Abnahme, kein neues Konkurrenzsystem.

↳ [ENG · P0 · AST-06 · Versionierte Asset-Packages und Client-/Server-Closure pilotieren](../engine/tasks/AST.md#eng-adb82a30)
Gemeinsame kanonische Aufgabe; SRV ergänzt den Server-Consumer und dessen Abnahme, kein neues Konkurrenzsystem.

↳ [ENG · P0 · AST-07 · Typisierte Asset Handles, Revisionen und CPU-Leases entwickeln](../engine/tasks/AST.md#eng-dd651d0b)
Gemeinsame kanonische Aufgabe; SRV ergänzt den Server-Consumer und dessen Abnahme, kein neues Konkurrenzsystem.

↳ [ENG · P0 · AST-10 · Content-Produktionsgates, Clean Checkout und Stress-Matrix abnehmen](../engine/tasks/AST.md#eng-6fbcbb19)
Gemeinsame kanonische Aufgabe; SRV ergänzt den Server-Consumer und dessen Abnahme, kein neues Konkurrenzsystem.

↳ [ENG · P0 · PHY-00 · Query- und Tick-Kosten im echten KCC/6v6 messen](../engine/tasks/PHY.md#eng-16e1c113)
Gemeinsame kanonische Aufgabe; SRV ergänzt den Server-Consumer und dessen Abnahme, kein neues Konkurrenzsystem.

↳ [ENG · P1 · PHY-08 · PHY-P09 · Thread-sichere Jolt Contact Capture und Job-System-Integration](../engine/tasks/PHY.md#eng-ad0bb793)
Gemeinsame kanonische Aufgabe; SRV ergänzt den Server-Consumer und dessen Abnahme, kein neues Konkurrenzsystem.

↳ [ENG · P1 · PHY-08 · Fixed-Tick-, Substep- und Physics-Snapshot-Scheduler evaluieren](../engine/tasks/PHY.md#eng-1986e358)
Gemeinsame kanonische Aufgabe; SRV ergänzt den Server-Consumer und dessen Abnahme, kein neues Konkurrenzsystem.

↳ [ENG · P0 · PHY-09 · Canonical Physics State, deterministische Hashes und historische Query-Snapshots](../engine/tasks/PHY.md#eng-146543f4)
Gemeinsame kanonische Aufgabe; SRV ergänzt den Server-Consumer und dessen Abnahme, kein neues Konkurrenzsystem.

↳ [ENG · P1 · PHY-10 · PHY-P10a · Cooked Collision Shapes laden und World/Server anbinden](../engine/tasks/PHY.md#eng-f1fec137)
Gemeinsame kanonische Aufgabe; SRV ergänzt den Server-Consumer und dessen Abnahme, kein neues Konkurrenzsystem.

↳ [ENG · P0 · PHY-11 · Physics Production Acceptance und Server-/Movement-/SDK-Gates abnehmen](../engine/tasks/PHY.md#eng-4082939a)
Gemeinsame kanonische Aufgabe; SRV ergänzt den Server-Consumer und dessen Abnahme, kein neues Konkurrenzsystem.

↳ [ENG · P0 · MOV-09 · MOV-P07a · Versioniertes, validiertes Movement Profile Asset definieren](../engine/tasks/MOV.md#eng-baf0d5d9)
Gemeinsame kanonische Aufgabe; SRV ergänzt den Server-Consumer und dessen Abnahme, kein neues Konkurrenzsystem.

↳ [NEM · P0 · MOV-09 · MOV-P07b · Gemeinsame Training-/Match-Profile und Compatibility Gate anbinden](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/MOV.md#nem-7f40aa9a)
Gemeinsame kanonische Aufgabe; SRV ergänzt den Server-Consumer und dessen Abnahme, kein neues Konkurrenzsystem.

↳ [ENG · P0 · NET-00 · NET-P01 · Packet-/Command-/Snapshot-Trace und Network-Metriken etablieren](../engine/tasks/NET.md#eng-74e479b8)
Gemeinsame kanonische Aufgabe; SRV ergänzt den Server-Consumer und dessen Abnahme, kein neues Konkurrenzsystem.

↳ [NEM · P0 · NET-00 · NET-P01 · Historische 6v6-Baseline mit heutiger Revision wiederholen](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/NET.md#nem-801e51af)
Gemeinsame kanonische Aufgabe; SRV ergänzt den Server-Consumer und dessen Abnahme, kein neues Konkurrenzsystem.

↳ [ENG · P0 · NET-01 · NET-P02a · Command Sequence, Target Tick und Deadline-Vertrag](../engine/tasks/NET.md#eng-412261b0)
Gemeinsame kanonische Aufgabe; SRV ergänzt den Server-Consumer und dessen Abnahme, kein neues Konkurrenzsystem.

↳ [ENG · P0 · NET-02 · Datagram-Socket Status, Payload Budget und begrenzte Receive-Batches härten](../engine/tasks/NET.md#eng-6ee955f2)
Gemeinsame kanonische Aufgabe; SRV ergänzt den Server-Consumer und dessen Abnahme, kein neues Konkurrenzsystem.

↳ [ENG · P1 · NET-03 · Geschützte Session-, Connection- und Epoch-Verträge integrieren](../engine/tasks/NET.md#eng-19ca9db9)
Gemeinsame kanonische Aufgabe; SRV ergänzt den Server-Consumer und dessen Abnahme, kein neues Konkurrenzsystem.

↳ [NEM · P0 · NET-03 · Match Compatibility Manifest und Ready-/Lifecycle-Integration](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/NET.md#nem-5f802b07)
Gemeinsame kanonische Aufgabe; SRV ergänzt den Server-Consumer und dessen Abnahme, kein neues Konkurrenzsystem.

↳ [NEM · P1 · NET-05 · Autoritative Gameplay Event IDs und Prediction-/Feedback-Dedup integrieren](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/NET.md#nem-281b54ec)
Gemeinsame kanonische Aufgabe; SRV ergänzt den Server-Consumer und dessen Abnahme, kein neues Konkurrenzsystem.

↳ [NEM · P1 · NET-10 · NET-P09 · Gameplay-Hitbox-Rig/Gameplay-Pose als Match-Consumer integrieren](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/NET.md#nem-62c563a0)
Gemeinsame kanonische Aufgabe; SRV ergänzt den Server-Consumer und dessen Abnahme, kein neues Konkurrenzsystem.

↳ [NEM · P0 · NET-10 · Simultaneous Gameplay Resolution als explizite Match-Regel definieren](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/NET.md#nem-3202f4a6)
Gemeinsame kanonische Aufgabe; SRV ergänzt den Server-Consumer und dessen Abnahme, kein neues Konkurrenzsystem.

↳ [NEM · P0 · NET-11 · NET-P10a · Bestehenden UDP-Impairment-Relay für reproduzierbare Profile ausbauen](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/NET.md#nem-ef396702)
Gemeinsame kanonische Aufgabe; SRV ergänzt den Server-Consumer und dessen Abnahme, kein neues Konkurrenzsystem.

↳ [STU · P1 · NET-11 · NET-P10b · Network Diagnostics und Command-/Baseline-Timeline in Studio](../studio/tasks/NET.md#stu-7a762ebb)
Gemeinsame kanonische Aufgabe; SRV ergänzt den Server-Consumer und dessen Abnahme, kein neues Konkurrenzsystem.

↳ [NEM · P0 · NET-12 · NET-P10d · Match/WAN/Fairness- und Langzeit-Abnahme durchführen](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/NET.md#nem-ab36ad4a)
Gemeinsame kanonische Aufgabe; SRV ergänzt den Server-Consumer und dessen Abnahme, kein neues Konkurrenzsystem.

↳ [ENG · P0 · SRV-01 · SRV-P02b · Generische Dedicated Runtime mit Simulation Delegate entwickeln](../engine/tasks/SRV.md#eng-ecf5761f)
Neuer SRV-Vertrag mit kanonischen Abhängigkeiten und konkreten Abnahmeschritten.

↳ [ENG · P0 · SRV-02 · SRV-P07a · Gemeinsames Simulation Timing Profile mit Sekunden-zu-Ticks-Vertrag](../engine/tasks/SRV.md#eng-6579f5ae)
Neuer SRV-Vertrag mit kanonischen Abhängigkeiten und konkreten Abnahmeschritten.

↳ [ENG · P0 · SRV-03 · SRV-P06a · Isolierte MatchInstance und immutable Simulation Snapshots definieren](../engine/tasks/SRV.md#eng-eaff4db6)
Neuer SRV-Vertrag mit kanonischen Abhängigkeiten und konkreten Abnahmeschritten.

↳ [NEM · P0 · SRV-03 · SRV-P06b · Nemisis advanceMatch an einen deterministischen Tick-Systemgraph anbinden](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/SRV.md#nem-b86f2ba5)
Neuer SRV-Vertrag mit kanonischen Abhängigkeiten und konkreten Abnahmeschritten.

↳ [ENG · P0 · SRV-04 · SRV-P03b · Process-, Match- und Session-Lifecycle mit validierten Transitionen trennen](../engine/tasks/SRV.md#eng-446cbe16)
Neuer SRV-Vertrag mit kanonischen Abhängigkeiten und konkreten Abnahmeschritten.

↳ [NEM · P0 · SRV-06 · SRV-P05c · Expliziten Server Package Root und Gameplay-Manifest-Consumer anbinden](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/SRV.md#nem-1efc27fe)
Neuer SRV-Vertrag mit kanonischen Abhängigkeiten und konkreten Abnahmeschritten.

↳ [ENG · P0 · SRV-08 · SRV-P03d · Server Health, Readiness und Simulation Liveness definieren](../engine/tasks/SRV.md#eng-a324c1a7)
Neuer SRV-Vertrag mit kanonischen Abhängigkeiten und konkreten Abnahmeschritten.

↳ [ENG · P0 · SRV-08 · SRV-P03e · Stop-Token, Drain und RAII-Shutdown-Vertrag implementieren](../engine/tasks/SRV.md#eng-cbdaae7b)
Neuer SRV-Vertrag mit kanonischen Abhängigkeiten und konkreten Abnahmeschritten.

↳ [NEM · P1 · SRV-09 · SRV-P05d · Eigenständiges Linux-x86-64 Release Package und Clean-Install-Test herstellen](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/SRV.md#nem-5668f6c4)
Neuer SRV-Vertrag mit kanonischen Abhängigkeiten und konkreten Abnahmeschritten.

↳ [NEM · P0 · SRV-12 · SRV-P01c · Server Production Readiness, Capacity/Soak/Recovery und Owner-Gates abnehmen](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/SRV.md#nem-c9fdbf0f)
Neuer SRV-Vertrag mit kanonischen Abhängigkeiten und konkreten Abnahmeschritten.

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

**Quellen:**
- [server/src/main.cpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/server/src/main.cpp)
- [engine/src/net/Server.cpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/net/Server.cpp)
- [engine/include/novacore/net/Server.hpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/include/novacore/net/Server.hpp)
- [engine/include/novacore/core/Application.hpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/include/novacore/core/Application.hpp)
- [engine/src/core/Application.cpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/core/Application.cpp)
- [engine/src/core/FixedStep.cpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/core/FixedStep.cpp)
- [engine/src/core/Log.cpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/core/Log.cpp)
- [engine/include/novacore/ecs/World.hpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/include/novacore/ecs/World.hpp)
- [CMakeLists.txt](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/CMakeLists.txt)
- [CMakePresets.json](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/CMakePresets.json)
- [cmake/NovacoreConfig.cmake.in](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/cmake/NovacoreConfig.cmake.in)
- [cmake/Physics.cmake](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/cmake/Physics.cmake)
- [.github/workflows/ci.yml](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/.github/workflows/ci.yml)
- [game/src/net/MatchServerMain.cpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/net/MatchServerMain.cpp)
- [game/src/net/MatchCommandLine.cpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/net/MatchCommandLine.cpp)
- [game/src/net/FacilityMatch.cpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/net/FacilityMatch.cpp)
- [game/src/net/MatchSimulation.cpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/net/MatchSimulation.cpp)
- [game/src/net/MatchRules.cpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/net/MatchRules.cpp)
- [game/include/nemisis/net/MatchRules.hpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/include/nemisis/net/MatchRules.hpp)
- [game/include/nemisis/net/FacilityMatch.hpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/include/nemisis/net/FacilityMatch.hpp)
- [game/src/net/FacilityMatchClient.cpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/net/FacilityMatchClient.cpp)
- [game/src/net/FacilityMatchCodec.cpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/net/FacilityMatchCodec.cpp)
- [game/include/nemisis/net/RemoteMatchPlayback.hpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/include/nemisis/net/RemoteMatchPlayback.hpp)
- [game/src/net/GameAppMatch.cpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/net/GameAppMatch.cpp)
- [game/src/GameApp.cpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/GameApp.cpp)
- [game/src/net/LoreMatchLayout.cpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/net/LoreMatchLayout.cpp)
- [game/src/dev/GreyboxWorld.cpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/dev/GreyboxWorld.cpp)
- [assets/maps/multiplayer/helion.match](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/assets/maps/multiplayer/helion.match)
- [assets/maps/multiplayer/nysa.match](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/assets/maps/multiplayer/nysa.match)
- [game/src/net/PrivateMatch.cpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/net/PrivateMatch.cpp)
- [game/src/net/LoreProfile.cpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/net/LoreProfile.cpp)
- [cmake/FacilityMatch.cmake](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/cmake/FacilityMatch.cmake)
- [CMakeLists.txt](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/CMakeLists.txt)
- [CMakePresets.json](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/CMakePresets.json)
- [cmake/StageRuntimeData.cmake](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/cmake/StageRuntimeData.cmake)
- [.github/workflows/ci.yml](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/.github/workflows/ci.yml)
- [docs/HOSTING.md](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/docs/HOSTING.md)
- [docs/recovery/ROADMAP.md](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/docs/recovery/ROADMAP.md)
- [docs/recovery/PROGRESS.md#L1447-L1472](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/docs/recovery/PROGRESS.md#L1447-L1472)
- [tests/hosted_match.py](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/tests/hosted_match.py)
- [tests/match_lobby_timeout_tests.cpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/tests/match_lobby_timeout_tests.cpp)
- [tools/match_test_network.py](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/tools/match_test_network.py)
- [tests/local_facility_duel.py](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/tests/local_facility_duel.py)
- [tests/match_rules_tests.cpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/tests/match_rules_tests.cpp)
- [tests/match_codec_tests.cpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/tests/match_codec_tests.cpp)
- [cmake/novacore-revision.txt](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/cmake/novacore-revision.txt)
- [cmake/novacore-ui-revision.txt](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/cmake/novacore-ui-revision.txt)

**SRV Keywords:** `dedicated-server` · `SRV` · `fixed-tick` · `headless` · `match-lifecycle` · `deployment` · `QA`

---

<a name="kapitel-12"></a>

## 🔗 ANM · Integration & Revisionsregister · 06.12.2026

> **🦴 Bereich 07 · Advanced Animation & Rigging**
>
> Stand 06.12.2026 · Native Skeleton/Clip Runtime, Ozz optional, gemeinsame Project FPS Pose, Hand-IK, Compute Skinning und Studio Preview sind vorhanden. Ziel: allgemeine datengetriebene Rig-/Graph-/Pose-Verträge. Alle neuen ANM-Aufgaben offen. Keine visuelle oder Hardware-Produktionsfreigabe.

### ✅ Vorhandene veröffentlichte CI-Nachweise (keine neuen Tests)

- **Novacore Optional Ozz Windows** · success · Run 47498348277, Job 145606474060
- **Novacore Optional Ozz Ubuntu** · success · Run 47498348277, Job 145606474432
- **Nemisis Ubuntu / Windows Headless** · 59/59 je Plattform · Run 47352905805 (04.12.2026)
- **Novacore Ubuntu Headless** · 22/22 + installed SDK 1/1 · Run 47498348281 (05.12.2026)
- **Native Studio / software Vulkan Roundtrip** · separater fehlgeschlagener Run 47352905858; keine bewiesene ANM-Ursache

- [Optional Ozz CI](https://github.com/YoungJibbit95/Novacore-Engine/actions/runs/47498348277) · [Engine headless](https://github.com/YoungJibbit95/Novacore-Engine/actions/runs/47498348281)
- [Nemisis headless](https://github.com/YoungJibbit95/Nemisis/actions/runs/47352905805) · [Separater Studio-Roundtrip](https://github.com/YoungJibbit95/Nemisis/actions/runs/47352905858)

Engine main `b1d639714f68d0d472e1cf8e9c56786522a390ef`, Nemisis `2abcee7e51987c221c7bb60c9b6f2874d54ce116`; tatsächlicher Game-Pin `4957f2de14a10a8a49c74bc18d77e3904e5375bf`. Nicht automatisch auf Main repinnen. Ozz optional CI testet Contracts, nicht sämtliche reale Rigs/visual/GPU/Studio. Keine neuen Build-/Hardware-/Owner-Nachweise.

### 🧩 Gemeinsame Ownership und Datenverträge

- **RND** · GPU Skinning, dynamic buffers, residency, previous/current pose, motion vectors und render passes
- **AST** · Source provenance, Rig/Skeleton/Clip cook, GUID/revision, leases, server closure, retarget bake
- **PHY** · Query, support anchors, collision/shape contracts, keine visuelle Capsule-Mutation
- **MOV** · Confirmed locomotion/ability/stance, traversal progress, events, aim/view timeline
- **NET** · Eine remote timeline, event identity, history/life/generation, hitbox consumer
- **SRV** · Fixed tick, immutable snapshot publication, headless CPU gameplay pose
- **ANM** · Skeleton/Rig Definitions, pose evaluation, graph/layers/sampling/constraints, palette mapping, gameplay pose sampler
- **Gameplay (08)** · Authoritative item/ability state und action duration, cancel/switch policy
- **Core/ECS (09)** · Jobs, scratch allocator, entity ownership
- **World (10)** · Contact/support/anchor revisions
- **Audio (11)** · Authored notifies und confirmed gameplay events
- **Studio (12)** · Vorhandene Character/Animation/Content/Diagnostics, persistentes authoring
- **Build/Platform (13)** · Ozz optional SDK und CPU/GPU dependency closure
- **QA (14)** · Exact revisions, real asset/visual/hardware gates

- **Asset Revision** · AST immutable skeleton/clip/rig leases, stable IDs und source hash
- **Gameplay** · MOV/PHY/SRV confirmed state, NET life/epoch/tick; authoritative action
- **Pose Eval** · ANM graph/clip/constraint candidate, native/Ozz sample; commit/abort
- **Gameplay Pose** · CPU reduced joint map; NET/PHY Shape History, kein Render-LOD
- **Presentation** · Local latest aim, remote fractional timeline, same pose/action/root sample
- **Render** · RND palette revision/previous/current, GPU output/CPU fallback, same render passes
- **Studio** · Authoring und preview derselben runtime contracts, AST cook/reimport

**Compatibility:** SkeletonFingerprint, RigDefinition, DeformationPaletteMapping, ClipLibrary, Event/Action schema, GameplayPose profile, Engine/Game/Studio pins; optional Ozz exact commit. No repin, no duplicate solver, collision history, transport, job pool or cooker.
### Kanonische Ergänzungen bestehender Tasks

↳ [HQ · P0 · Revisionsregister vor Consumer-Test aktualisieren](../INTEGRATION.md#hq-3d61414d)
Gemeinsame kanonische Aufgabe; ANM ergänzt ausschließlich seinen Consumer-Vertrag.

↳ [NEM · Draft #129 · Native Observer-Landung belegen](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/BASE.md#nem-0e21a7a3)
Gemeinsame kanonische Aufgabe; ANM ergänzt ausschließlich seinen Consumer-Vertrag.

↳ [NEM · Draft #130 · First-Person Wallrun-Kontakt prüfen](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/BASE.md#nem-d018da23)
Gemeinsame kanonische Aufgabe; ANM ergänzt ausschließlich seinen Consumer-Vertrag.

↳ [NEM · P1 · Issue #6 auf verbleibende FP-Anforderungen triagieren](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/BASE.md#nem-d4a591ad)
Gemeinsame kanonische Aufgabe; ANM ergänzt ausschließlich seinen Consumer-Vertrag.

↳ [NEM · P1 · FP26 und Weapon-Sockets im Spiel reviewen](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/BASE.md#nem-c9666f3f)
Gemeinsame kanonische Aufgabe; ANM ergänzt ausschließlich seinen Consumer-Vertrag.

↳ [STU · P0 · Native Owner-/HiDPI-Abnahme durchführen](../studio/tasks/BASE.md#stu-01348655)
Gemeinsame kanonische Aufgabe; ANM ergänzt ausschließlich seinen Consumer-Vertrag.

↳ [STU · P0 · #128 Grip-Offsets am Kandidaten prüfen](../studio/tasks/BASE.md#stu-d356f998)
Gemeinsame kanonische Aufgabe; ANM ergänzt ausschließlich seinen Consumer-Vertrag.

↳ [ENG · P0 · RND-01 · GPU-Allokation, Speicherbudget und Retirement vereinheitlichen](../engine/tasks/RND.md#eng-7a184f4b)
Gemeinsame kanonische Aufgabe; ANM ergänzt ausschließlich seinen Consumer-Vertrag.

↳ [ENG · P0 · RND-02 · Mesh- und Textur-Uploads asynchron batchen](../engine/tasks/RND.md#eng-484037e2)
Gemeinsame kanonische Aufgabe; ANM ergänzt ausschließlich seinen Consumer-Vertrag.

↳ [ENG · P1 · RND-03 · Hi-Z Occlusion und fehlerbasierte LODs erweitern](../engine/tasks/RND.md#eng-60779bce)
Gemeinsame kanonische Aufgabe; ANM ergänzt ausschließlich seinen Consumer-Vertrag.

↳ [ENG · P1 · RND-05 · Motion Vectors, AA und Upscaling-Vertrag implementieren](../engine/tasks/RND.md#eng-93094eac)
Gemeinsame kanonische Aufgabe; ANM ergänzt ausschließlich seinen Consumer-Vertrag.

↳ [ENG · P1 · RND-06 · First-/Third-Person Rendering und Skinning-Presentation optimieren](../engine/tasks/RND.md#eng-f7ba1998)
Gemeinsame kanonische Aufgabe; ANM ergänzt ausschließlich seinen Consumer-Vertrag.

↳ [ENG · P1 · RND-08 · Renderer-Produktionsgates und Hardware-Matrix abnehmen](../engine/tasks/RND.md#eng-a0b24358)
Gemeinsame kanonische Aufgabe; ANM ergänzt ausschließlich seinen Consumer-Vertrag.

↳ [ENG · P0 · AST-01 · AST-P01 · Node-Normalen und Transformketten korrigieren](../engine/tasks/AST.md#eng-b5676c68)
Gemeinsame kanonische Aufgabe; ANM ergänzt ausschließlich seinen Consumer-Vertrag.

↳ [ENG · P0 · AST-01 · glTF Capability-Matrix und unterstützte Datenpfade definieren](../engine/tasks/AST.md#eng-3d81b39d)
Gemeinsame kanonische Aufgabe; ANM ergänzt ausschließlich seinen Consumer-Vertrag.

↳ [ENG · P0 · AST-03 · GUID, Revision und atomare Registry-Mounts einführen](../engine/tasks/AST.md#eng-73a3d481)
Gemeinsame kanonische Aufgabe; ANM ergänzt ausschließlich seinen Consumer-Vertrag.

↳ [ENG · P0 · AST-04 · Bestehende Cooker in versionierte Rezepte und Build Graph integrieren](../engine/tasks/AST.md#eng-d5bcdb3e)
Gemeinsame kanonische Aufgabe; ANM ergänzt ausschließlich seinen Consumer-Vertrag.

↳ [ENG · P0 · AST-05 · Geometry Cooker: LOD, Vertex Packing und Baking-Verträge ausbauen](../engine/tasks/AST.md#eng-06a81c27)
Gemeinsame kanonische Aufgabe; ANM ergänzt ausschließlich seinen Consumer-Vertrag.

↳ [ENG · P1 · AST-05 · Skeleton-/Animation-Assets separat cooken und Kompression prüfen](../engine/tasks/AST.md#eng-5060b20d)
Gemeinsame kanonische Aufgabe; ANM ergänzt ausschließlich seinen Consumer-Vertrag.

↳ [ENG · P0 · AST-06 · Versionierte Asset-Packages und Client-/Server-Closure pilotieren](../engine/tasks/AST.md#eng-adb82a30)
Gemeinsame kanonische Aufgabe; ANM ergänzt ausschließlich seinen Consumer-Vertrag.

↳ [ENG · P0 · AST-07 · Typisierte Asset Handles, Revisionen und CPU-Leases entwickeln](../engine/tasks/AST.md#eng-dd651d0b)
Gemeinsame kanonische Aufgabe; ANM ergänzt ausschließlich seinen Consumer-Vertrag.

↳ [ENG · P1 · AST-07 · Transaktionalen Reimport und Hot Reload mit Revision Swap entwickeln](../engine/tasks/AST.md#eng-b3510e93)
Gemeinsame kanonische Aufgabe; ANM ergänzt ausschließlich seinen Consumer-Vertrag.

↳ [STU · P1 · AST-09 · Content Import Wizard und transaktionalen Reimport integrieren](../studio/tasks/AST.md#stu-c12af618)
Gemeinsame kanonische Aufgabe; ANM ergänzt ausschließlich seinen Consumer-Vertrag.

↳ [ENG · P0 · PHY-03 · Gemeinsame Ray-/Shape-/Overlap-Query-API mit Filter und Fehlerstatus schneiden](../engine/tasks/PHY.md#eng-d7a18692)
Gemeinsame kanonische Aufgabe; ANM ergänzt ausschließlich seinen Consumer-Vertrag.

↳ [ENG · P0 · PHY-05 · Moving-/Rotating-Support mit Start-/Target-Pose und lokalen Anchors](../engine/tasks/PHY.md#eng-e4f9a8ba)
Gemeinsame kanonische Aufgabe; ANM ergänzt ausschließlich seinen Consumer-Vertrag.

↳ [ENG · P1 · PHY-09 · Historischen Hitbox-Asset-/Physics-Pose-Vertrag vorbereiten](../engine/tasks/PHY.md#eng-87e1a6ed)
Gemeinsame kanonische Aufgabe; ANM ergänzt ausschließlich seinen Consumer-Vertrag.

↳ [ENG · P1 · MOV-06 · Typisierte Traversal Candidates, Motion Curves und sichere Entry/Exit Contracts entwickeln](../engine/tasks/MOV.md#eng-4df24cd6)
Gemeinsame kanonische Aufgabe; ANM ergänzt ausschließlich seinen Consumer-Vertrag.

↳ [NEM · P0 · MOV-08 · MOV-P09a · Predicted Aim und High-frequency Presentation Look trennen](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/MOV.md#nem-62b6d493)
Gemeinsame kanonische Aufgabe; ANM ergänzt ausschließlich seinen Consumer-Vertrag.

↳ [ENG · P1 · MOV-09 · Movement Events, Presentation Dedup und Animation-/Audio-Vertrag definieren](../engine/tasks/MOV.md#eng-fc60e4e4)
Gemeinsame kanonische Aufgabe; ANM ergänzt ausschließlich seinen Consumer-Vertrag.

↳ [NEM · P1 · NET-06 · NET-P06b · Remote Root, Animation und Equipment auf eine Timeline bringen](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/NET.md#nem-1a21371b)
Gemeinsame kanonische Aufgabe; ANM ergänzt ausschließlich seinen Consumer-Vertrag.

↳ [NEM · P1 · NET-10 · NET-P09 · Gameplay-Hitbox-Rig/Gameplay-Pose als Match-Consumer integrieren](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/NET.md#nem-62c563a0)
Gemeinsame kanonische Aufgabe; ANM ergänzt ausschließlich seinen Consumer-Vertrag.

↳ [STU · P1 · NET-11 · Historical Gameplay-Pose-/Collision-Overlay im Character/Diagnostics Workspace](../studio/tasks/NET.md#stu-ffeb98e5)
Gemeinsame kanonische Aufgabe; ANM ergänzt ausschließlich seinen Consumer-Vertrag.

↳ [ENG · P1 · SRV-05 · SRV-P05a · Engine Target-Abhängigkeiten und Server-only Build-Grenzen schneiden](../engine/tasks/SRV.md#eng-3e317ec3)
Gemeinsame kanonische Aufgabe; ANM ergänzt ausschließlich seinen Consumer-Vertrag.

↳ [ENG · P1 · SRV-07 · SRV-P08b · Single-writer Server Job- und Snapshot-Publish-Vertrag evaluieren](../engine/tasks/SRV.md#eng-fede2200)
Gemeinsame kanonische Aufgabe; ANM ergänzt ausschließlich seinen Consumer-Vertrag.

↳ [ENG · P0 · ANM-02 · ANM-P03a · Versioniertes Skeleton-/RigDefinition-Schema und semantische IDs definieren](../engine/tasks/ANM.md#eng-baeefb6c)
Gemeinsame kanonische Aufgabe; ANM ergänzt ausschließlich seinen Consumer-Vertrag.

↳ [ENG · P1 · ANM-03 · ANM-P04b · Immutable AnimationAsset und per-Actor Sampling/Pose State implementieren](../engine/tasks/ANM.md#eng-298a29e9)
Gemeinsame kanonische Aufgabe; ANM ergänzt ausschließlich seinen Consumer-Vertrag.

↳ [ENG · P0 · ANM-01 · ANM-P01d · Native Pose-Auswertung transaktional und revisionssicher machen](../engine/tasks/ANM.md#eng-dcb03efd)
Gemeinsame kanonische Aufgabe; ANM ergänzt ausschließlich seinen Consumer-Vertrag.

↳ [ENG · P0 · ANM-04 · ANM-P02a · Interruptible Crossfade vom aktuellen Pose-Zustand entwickeln](../engine/tasks/ANM.md#eng-23d9f9cf)
Gemeinsame kanonische Aufgabe; ANM ergänzt ausschließlich seinen Consumer-Vertrag.

↳ [ENG · P1 · ANM-07 · ANM-P07a · GripProfile zu versioniertem Attachment-/Constraint-Asset erweitern](../engine/tasks/ANM.md#eng-7f64a097)
Gemeinsame kanonische Aufgabe; ANM ergänzt ausschließlich seinen Consumer-Vertrag.

↳ [ENG · P1 · ANM-08 · ANM-P08a · Skinned PoseRevision, Palette Mapping und GPU-Fallback-Consumer härten](../engine/tasks/ANM.md#eng-40870f5e)
Gemeinsame kanonische Aufgabe; ANM ergänzt ausschließlich seinen Consumer-Vertrag.

↳ [ENG · P1 · ANM-09 · ANM-P09a · Reduzierten Headless Gameplay-Pose-Compiler und Sampler bereitstellen](../engine/tasks/ANM.md#eng-082833bf)
Gemeinsame kanonische Aufgabe; ANM ergänzt ausschließlich seinen Consumer-Vertrag.

↳ [NEM · P1 · ANM-09 · ANM-P09b · ANM Consumer der gemeinsamen NET Presentation Timeline implementieren](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/ANM.md#nem-64f89cf9)
Gemeinsame kanonische Aufgabe; ANM ergänzt ausschließlich seinen Consumer-Vertrag.

↳ [STU · P1 · ANM-10 · ANM-P10a · Character Rig Designer mit semantischen Joints und Constraints erweitern](../studio/tasks/ANM.md#stu-b0b70845)
Gemeinsame kanonische Aufgabe; ANM ergänzt ausschließlich seinen Consumer-Vertrag.

↳ [ENG · P0 · ANM-12 · ANM-P01f · Animation-/Rigging-Contract und SDK-/GPU-Acceptance abnehmen](../engine/tasks/ANM.md#eng-d251e29a)
Gemeinsame kanonische Aufgabe; ANM ergänzt ausschließlich seinen Consumer-Vertrag.

**Quellen:**
- [engine/src/animation/AnimationRuntime.cpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/animation/AnimationRuntime.cpp)
- [engine/include/novacore/animation/AnimationRuntime.hpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/include/novacore/animation/AnimationRuntime.hpp)
- [engine/src/animation/AnimationClip.cpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/animation/AnimationClip.cpp)
- [engine/src/animation/Skeleton.cpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/animation/Skeleton.cpp)
- [engine/include/novacore/animation/Skeleton.hpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/include/novacore/animation/Skeleton.hpp)
- [engine/src/animation/AnimationTypes.cpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/animation/AnimationTypes.cpp)
- [engine/src/assets/GltfAnimationBridge.cpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/assets/GltfAnimationBridge.cpp)
- [engine/include/novacore/assets/GltfDocument.hpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/include/novacore/assets/GltfDocument.hpp)
- [engine/include/novacore/assets/GltfAnimationBridge.hpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/include/novacore/assets/GltfAnimationBridge.hpp)
- [engine/src/animation/ozz/CompressedAnimation.cpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/animation/ozz/CompressedAnimation.cpp)
- [engine/src/animation/ozz/OzzPoseEvaluator.cpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/animation/ozz/OzzPoseEvaluator.cpp)
- [engine/src/animation/ozz/InverseKinematics.cpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/animation/ozz/InverseKinematics.cpp)
- [engine/include/novacore/animation/CompressedAnimation.hpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/include/novacore/animation/CompressedAnimation.hpp)
- [cmake/OzzAnimation.cmake](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/cmake/OzzAnimation.cmake)
- [tests/ozz_animation_tests.cpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tests/ozz_animation_tests.cpp)
- [engine/src/animation/GripProfile.cpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/animation/GripProfile.cpp)
- [engine/include/novacore/animation/GripProfile.hpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/include/novacore/animation/GripProfile.hpp)
- [engine/src/animation/CMakeLists.txt](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/animation/CMakeLists.txt)
- [cmake/Tests.cmake](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/cmake/Tests.cmake)
- [tests/animation_runtime_tests.cpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tests/animation_runtime_tests.cpp)
- [tests/gltf_animation_import_tests.cpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tests/gltf_animation_import_tests.cpp)
- [shaders/vulkan/skin_mesh.comp](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/shaders/vulkan/skin_mesh.comp)
- [engine/src/render/GpuSkinningData.hpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/render/GpuSkinningData.hpp)
- [engine/src/render/vulkan/resources/mesh/GpuMeshSkinningResources.cpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/render/vulkan/resources/mesh/GpuMeshSkinningResources.cpp)
- [engine/src/render/vulkan/passes/compute/SkinningPass.cpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/render/vulkan/passes/compute/SkinningPass.cpp)
- [engine/src/render/vulkan/pipelines/SkinningPipeline.cpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/render/vulkan/pipelines/SkinningPipeline.cpp)
- [tests/vulkan_skinning_parity_tests.cpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tests/vulkan_skinning_parity_tests.cpp)
- [engine/include/novacore/render/Renderer.hpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/include/novacore/render/Renderer.hpp)
- [tools/world_editor/workspaces/character/CharacterPreview.cpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/workspaces/character/CharacterPreview.cpp)
- [tools/world_editor/workspaces/character/CharacterWorkspace.cpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/workspaces/character/CharacterWorkspace.cpp)
- [tools/world_editor/workspaces/character/CharacterGrip.cpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/workspaces/character/CharacterGrip.cpp)
- [tools/world_editor/workspaces/character/CharacterGripInspector.cpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/workspaces/character/CharacterGripInspector.cpp)
- [tools/world_editor/workspaces/character/CharacterTimeline.cpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/workspaces/character/CharacterTimeline.cpp)
- [tools/world_editor/CMakeLists.txt](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/CMakeLists.txt)
- [tools/world_editor/tests/CharacterPoseContracts.cpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/tests/CharacterPoseContracts.cpp)
- [game/src/player/PlayerSkeletalAnimator.cpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/player/PlayerSkeletalAnimator.cpp)
- [game/include/nemisis/player/PlayerSkeletalAnimator.hpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/include/nemisis/player/PlayerSkeletalAnimator.hpp)
- [game/src/player/PlayerAnimation.cpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/player/PlayerAnimation.cpp)
- [game/include/nemisis/player/PlayerAnimation.hpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/include/nemisis/player/PlayerAnimation.hpp)
- [game/src/player/PlayerHandConstraints.cpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/player/PlayerHandConstraints.cpp)
- [game/src/player/ProjectHandConstraints.cpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/player/ProjectHandConstraints.cpp)
- [game/src/player/PlayerFirstPersonRig.cpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/player/PlayerFirstPersonRig.cpp)
- [game/src/dev/DevRangeRenderScene.cpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/dev/DevRangeRenderScene.cpp)
- [game/src/GameApp.cpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/GameApp.cpp)
- [game/src/net/GameAppMatch.cpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/net/GameAppMatch.cpp)
- [game/include/nemisis/net/RemotePoseCadence.hpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/include/nemisis/net/RemotePoseCadence.hpp)
- [game/src/net/MatchRules.cpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/net/MatchRules.cpp)
- [CMakeLists.txt](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/CMakeLists.txt)
- [cmake/novacore-revision.txt](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/cmake/novacore-revision.txt)
- [tools/assets/cook_project_fps_candidate.py](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/tools/assets/cook_project_fps_candidate.py)
- [tools/assets/cook_project_rifle_ready.py](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/tools/assets/cook_project_rifle_ready.py)
- [tools/assets/author_project_rifle_ready.py](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/tools/assets/author_project_rifle_ready.py)
- [docs/recovery/FIRST_PERSON_RECOVERY.md](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/docs/recovery/FIRST_PERSON_RECOVERY.md)
- [docs/recovery/PHASE5_M4_ARMED_IDLE.md](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/docs/recovery/PHASE5_M4_ARMED_IDLE.md)
- [docs/recovery/ASSET_COORDINATE_CONTRACT.md](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/docs/recovery/ASSET_COORDINATE_CONTRACT.md)
- [docs/recovery/PROGRESS.md](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/docs/recovery/PROGRESS.md)
- [tests/player_hand_constraints_tests.cpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/tests/player_hand_constraints_tests.cpp)
- [tests/player_animation_tests.cpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/tests/player_animation_tests.cpp)
- [tests/player_skeletal_animator_tests.cpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/tests/player_skeletal_animator_tests.cpp)
- [tests/player_first_person_rig_tests.cpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/tests/player_first_person_rig_tests.cpp)
- [tests/project_fps_cook_tests.py](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/tests/project_fps_cook_tests.py)
- [tests/project_rifle_ready_cook_tests.py](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/tests/project_rifle_ready_cook_tests.py)

**ANM Keywords:** `animation` · `rigging` · `ANM` · `ozz` · `skinning` · `pose` · `constraints` · `studio` · `QA`

---

---

<a name="kapitel-13"></a>

## 🔗 GPL · Kanonische Systemgrenzen und Integrationsverträge

**08/14 – Advanced Gameplay Framework**. Novacore stellt allgemeine Runtime; Nemisis konkrete Gameplay-/Balance-Policies; Studio authoring/preview. Keine konkurrierenden Tasks für bereits geplante Systeme.

| Owner | Gemeinsamer Vertrag |
| --- | --- |
| RND | Read-only Presentation/Debug State; keine autoritative Mutation. |
| AST | IDs, immutable Definition Leases, Cooking, Reimport und Gameplay-only Package Closure. GPL validiert domänenspezifische Schemas. |
| PHY | Query geometry, Filter/Status, Trigger/Occupancy, Spawn/Support. GPL interpretiert Result. |
| MOV | Motor, State/Support, Intent, tatsächliche Ability-Operation; GPL allgemeiner Activation-/Action-Lifecycle. |
| NET | Transport, Prediction, Event Identity, Replay, History und Replication; GPL Schema/State/Effects/Manifest. |
| SRV | Authority, gemeinsame Clock, Single Writer, Match/Session/Roster, Spawn Candidate und Result Lifecycle. GPL Game Rules/Character Init. |
| ANM | Rig, Socket, Grip, Pose, Action Timeline und Presentation; GPL liefert Action/Item/Life/Progress/CancelReason. |
| Core/ECS | Generative Entity, Data Access, Allocation, Jobs, Systemgraph. Kein zweiter ECS. |
| World | Authored Objects, Scene-/Prefab-Serialisierung; GPL Archetype Components und Interaction Factory. |
| Audio/UI | Typisierte read-only Gameplay Result Events und deduplizierte Presentation. |
| Studio/QA | Gemeinsame Preview-Runtime, Replays, Invariants, tatsächliche Consumer- und Owner-Gates. |

### Integrationsreihenfolge

- **A** · Bestehende 1v1-/Gameplay-Baseline und Definition Validation zuerst; keine Balance-Änderung.
- **B** · AST/MOV/NET/SRV Contracts wiederverwenden; Character Life und Runtime State konsolidieren.
- **C** · Attributes/Effects/Ability/Inventory/Interaction als bounded Vertical Slices.
- **D** · Gemeinsame Evaluation/Commit und Manifest/Replication; Gameplay Events aus derselben Identity.
- **E** · Studio-to-Game-to-Server Consumer, 6v6, WAN/Soak und Owner-Abnahme.
- **F** · Control, zusätzliche Ressourcen und Graph-/Objective-Pilot nur nach Gate/Entscheidung.

Keine neue Deadline, kein neuer Statusnachweis. Bestehende Recovery Roadmap (kleine PR-Slices, keine automatischen Merges) bleibt maßgeblich; bestehende Tasks behalten IDs, Status, Prioritäten und bisherige Abhängigkeiten. GPL nutzt die tatsächlichen nativen Task IDs, auch bei Cross-Project-Links.

Audit 06.12.2026 · Novacore `b1d639714f68d0d472e1cf8e9c56786522a390ef` · Nemisis `2abcee7e51987c221c7bb60c9b6f2874d54ce116` · Game-Consumer-Pin `4957f2de14a10a8a49c74bc18d77e3904e5375bf` (aus bisherigen Pin-Prüfungen; Engine main ≠ Consumer).

### 🔗 Kanonische Task-Referenzen

↳ [NEM · P0 · Reproduzierbaren vollständigen Match-Test erstellen/prüfen](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/BASE.md#nem-7893fa02)
GPL-T01/T30: bestehende Match-Tests um gleiche Definition-/Policy-Profile, Item-/Effect-/Life-Invariants und eindeutige Result Events erweitern.

↳ [NEM · P0 · Facility mit zwei echten Clients manuell abnehmen](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/BASE.md#nem-e09692a3)
Manuelle 1v1-Abnahme bleibt Voraussetzung vor zusätzlichem Mode/Arsenal; Gameplay- und Presentation-Revisions belegen.

↳ [NEM · P1 · HUD & Match-Replikation vergleichen](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/BASE.md#nem-bf5967c0)
HUD-/Match-Compare um autoritative Effective Definition, configured/effective/simulated Werte und Predicted/Confirmed View Model ergänzen.

↳ [NEM · P2 · 6v6 und weitere Modi entscheiden](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/BASE.md#nem-41c6f3f3)
Control, zusätzliche Ressourcen und Modes nur nach bestehendem Match-Gate und Owner-Entscheidung evaluieren.

↳ [ENG · P0 · AST-03 · GUID, Revision und atomare Registry-Mounts einführen](../engine/tasks/AST.md#eng-73a3d481)
GPL Definition IDs und immutable Revisionen als AST-Consumer aufnehmen; keine parallele allgemeine Asset Registry.

↳ [ENG · P0 · AST-03 · AST-P04 · Typisierten Dependency Resolver und Load Plans entwickeln](../engine/tasks/AST.md#eng-269226ed)
Character/Ability/Item/Effect/Mode-Referenzen in typisierte Gameplay Closure aufnehmen und invalid dependencies prüfen.

↳ [ENG · P0 · AST-06 · Versionierte Asset-Packages und Client-/Server-Closure pilotieren](../engine/tasks/AST.md#eng-adb82a30)
Gameplay-only Server Package enthält alle gültigen Definition Revisions, ohne kosmetische Runtime-Abhängigkeit.

↳ [ENG · P0 · AST-07 · Typisierte Asset Handles, Revisionen und CPU-Leases entwickeln](../engine/tasks/AST.md#eng-dd651d0b)
GPL Definition-/Item-Handles nutzen AST-Leases und Generationen; Lifetime über Match und Reimport prüfen.

↳ [ENG · P1 · AST-07 · Transaktionalen Reimport und Hot Reload mit Revision Swap entwickeln](../engine/tasks/AST.md#eng-b3510e93)
Semantischen Gameplay Candidate vollständig validieren und an Tick Boundary veröffentlichen; letzter gültiger Stand und Match-Pin bleiben.

↳ [ENG · P1 · AST-09 · Prefab-, World-Cell- und HLOD-Cook-Pilot vorbereiten](../engine/tasks/AST.md#eng-ff12cd85)
Gameplay-Archetype/Interaction-Referenzen im bestehenden Prefab-Cook-Vertrag zulassen; World/AST bleibt Owner.

↳ [ENG · P0 · PHY-03 · Gemeinsame Ray-/Shape-/Overlap-Query-API mit Filter und Fehlerstatus schneiden](../engine/tasks/PHY.md#eng-d7a18692)
GPL Interaction Candidates konsumieren gemeinsames Query API inklusive Fehlerstatus, Filter und stabile Collider-IDs.

↳ [ENG · P0 · PHY-07 · PHY-P08 · Swept Trigger, Occupancy und kritische Event-Pfade entwickeln](../engine/tasks/PHY.md#eng-efb07906)
Trigger/Occupancy für Interactable/Objective als bestätigte Events aus PHY liefern; GPL bewertet Gameplay Policy.

↳ [NEM · P0 · PHY-09 · PHY-P03 Consumer · Range/Match auf gemeinsame World Queries migrieren](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/PHY.md#nem-f82fb27b)
Range/Match gemeinsame Query-Geometrie für GPL Effect Context nutzen; keine zweite Damage Query Library.

↳ [NEM · P0 · MOV-02 · MOV-P04 · Support, Locomotion, Stance, Traversal und Ability State entkoppeln](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/MOV.md#nem-386832c1)
Support/Traversal bleibt MOV-Authority; GPL Derived Tags und Action Channels daraus ableiten.

↳ [ENG · P0 · MOV-02 · Deterministischen Movement Intent-/Transition-Resolver entwickeln](../engine/tasks/MOV.md#eng-3abe4eb1)
GPL allgemeine Action Arbitration ruft den MOV Transition Resolver auf, ohne Bewegungsoperationen zu duplizieren.

↳ [NEM · P1 · MOV-04 · MOV-P08b · HoloStep als eigene bestätigte Movement Ability extrahieren](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/MOV.md#nem-e3422e53)
HoloStep bleibt MOV-Consumer; Activation/Cancel/Identity mit GPL-Vertrag koppeln, vorhandenes Feel-Gate erhalten.

↳ [ENG · P0 · MOV-09 · MOV-P07a · Versioniertes, validiertes Movement Profile Asset definieren](../engine/tasks/MOV.md#eng-baf0d5d9)
Gameplay Modifier nur über validierten Movement Profile-Vertrag; Mobility-Policy erst nach Owner-Freigabe.

↳ [NEM · P0 · MOV-09 · MOV-P07b · Gemeinsame Training-/Match-Profile und Compatibility Gate anbinden](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/MOV.md#nem-7f40aa9a)
Training-/Match-Compatibility um GPL Definitions und identische beabsichtigte Policies ergänzen.

↳ [ENG · P1 · MOV-09 · Movement Events, Presentation Dedup und Animation-/Audio-Vertrag definieren](../engine/tasks/MOV.md#eng-fc60e4e4)
Gameplay Action-/Effect-Result an vorhandene MOV/NET Event Identity und Dedup anbinden.

↳ [NEM · P0 · NET-03 · Match Compatibility Manifest und Ready-/Lifecycle-Integration](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/NET.md#nem-5f802b07)
Match Compatibility Manifest um Character, Item, Ability, Effect und Mode Definition Closure ergänzen.

↳ [NEM · P1 · NET-05 · Autoritative Gameplay Event IDs und Prediction-/Feedback-Dedup integrieren](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/NET.md#nem-281b54ec)
Gameplay ItemInstance/Life/Action/Effect-Kontext in bestehende Event IDs und Feedback-Dedup aufnehmen.

↳ [ENG · P1 · NET-07 · Network Entity-/Component-Registry und versionierte Owner-/Remote-Schemas](../engine/tasks/NET.md#eng-eeca9008)
GPL Component Schemas klassifizieren Authority, Owner/Remote, Prediction/History und bounded counts.

↳ [NEM · P1 · NET-07 · NET-P08c · Nemisis Match-Snapshots auf generische Replication migrieren](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/NET.md#nem-8c24caf5)
GPL State über vorhandene Snapshot-Replication konsumieren; keine parallele GPL Codec-Runtime.

↳ [NEM · P0 · NET-10 · Simultaneous Gameplay Resolution als explizite Match-Regel definieren](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/NET.md#nem-3202f4a6)
Gleichzeitige Item-/Effect-/Score-Konflikte als explizite Gameplay-Policy am bestehenden Evaluation/Commit-Gate prüfen.

↳ [ENG · P0 · SRV-02 · SRV-P07a · Gemeinsames Simulation Timing Profile mit Sekunden-zu-Ticks-Vertrag](../engine/tasks/SRV.md#eng-6579f5ae)
GPL Action-/Ability-/Effect-Zeitwerte aus gemeinsamem Timing Profile; Rundung und Lifetime-Policy explizit.

↳ [NEM · P0 · SRV-03 · SRV-P06b · Nemisis advanceMatch an einen deterministischen Tick-Systemgraph anbinden](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/SRV.md#nem-b86f2ba5)
GPL Intent/Action/Effect/Rules Commit in vorhandene Tick-Systemphasen integrieren, keine zweite Clock.

↳ [NEM · P1 · SRV-04 · SRV-P04b · Match Roster, Slot Reservation und Team-Zuordnung validieren](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/SRV.md#nem-7fc66a8b)
Explizite Participant-/Team-Identity in Game Mode Rules konsumieren; bestehendes Roster bleibt kanonisch.

↳ [NEM · P1 · SRV-04 · SRV-P06c · Autoritative Spawn- und Respawn-Validierung erweitern](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/SRV.md#nem-b346d109)
Spawn Candidate bleibt SRV/PHY; GPL Character-Life/Inventory-Init wird erst nach gültigem Candidate committed.

↳ [NEM · P0 · SRV-06 · SRV-P05c · Expliziten Server Package Root und Gameplay-Manifest-Consumer anbinden](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/SRV.md#nem-1efc27fe)
GPL Gameplay Closure im Package Root und Manifest-Consumer prüfen; kein Content-Schema duplizieren.

↳ [NEM · P1 · SRV-11 · SRV-P09a · Bestehende Headless Probes zu Server Load Harness erweitern](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/SRV.md#nem-8627b62d)
Headless Load Harness um definierte Gameplay-Scenarios, Effect-/Inventory-/Action-Traces ergänzen.

↳ [ENG · P1 · SRV-11 · SRV-P09b · Autoritativen Headless Replay Runner und Checkpoint-Contract entwickeln](../engine/tasks/SRV.md#eng-4d679af2)
Replay Package um accepted action decisions, Item-/Life-IDs, Effect Results und GPL State Hash erweitern.

↳ [ENG · P1 · ANM-07 · ANM-P07a · GripProfile zu versioniertem Attachment-/Constraint-Asset erweitern](../engine/tasks/ANM.md#eng-7f64a097)
Gameplay AttachmentCompatibility referenziert RigSocket-/Grip-Definition; ANM bleibt Pose-/Attachment-Owner.

↳ [NEM · P1 · ANM-07 · ANM-P07c · Pose Library und gemeinsame Equipment Action Timeline integrieren](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/ANM.md#nem-ecea89c4)
Gemeinsame Action Identity, Phase, Fortschritt und Cancellation Reason aus GPL an ANM Action Timeline anbinden.

↳ [STU · P1 · ANM-10 · ANM-P10a · Character Rig Designer mit semantischen Joints und Constraints erweitern](../studio/tasks/ANM.md#stu-b0b70845)
Character Rig Designer referenziert GPL Character Archetype statt zweiter Character-Definition.

↳ [STU · P1 · ANM-12 · ANM-P10h · Studio-to-Game Rig-/Animation-Authoring-Acceptance durchführen](../studio/tasks/ANM.md#stu-e47c85dd)
Rig-/Animation-Roundtrip mit GPL Character/Item/Action-Definition verknüpfen; native Owner-Abnahme getrennt.

### GPL Consumer Gates

↳ [ENG · P0 · GPL-02 · GPL-P02d · Typisierte Gameplay Definition Schemas und AST-Handles definieren](../engine/tasks/GPL.md#eng-edcdf338)
GPL-T02/T03/T04/T26; immutable, rendererfreie Gameplay Definition Sets.

↳ [ENG · P0 · GPL-03 · GPL-P01b · Schmalen GameplayTickContext und gemeinsame System-Ports definieren](../engine/tasks/GPL.md#eng-fa7adce2)
GPL-T01/T30; gemeinsame Simulationsfunktionen, keine zweite World/Clock.

↳ [NEM · P0 · GPL-09 · GPL-P09a · GPL Definition Closure in vorhandenes Match Compatibility Manifest integrieren](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/GPL.md#nem-ae86e681)
GPL-T26; Game-Pin und tatsächliche Gameplay Closure vor Ready kompatibel.

↳ [ENG · P1 · GPL-09 · GPL-P09b · Gameplay Component Schemas auf gemeinsamer NET Registry definieren](../engine/tasks/GPL.md#eng-af20ce34)
GPL-T27; keine separate GPL Replication Runtime.

↳ [ENG · P1 · GPL-08 · GPL-P08a · Typisierte Gameplay Result Events und immutable Commit Batches definieren](../engine/tasks/GPL.md#eng-d1c73144)
GPL-T24/T25/T29; ein autoritativer Commit, mehrere read-only Consumer.

↳ [ENG · P0 · GPL-12 · GPL-P01d · Gameplay Framework Contract und Headless SDK Acceptance abnehmen](../engine/tasks/GPL.md#eng-16ac0c02)
GPL-T01–30 relevante Engine-Contracts; keine Hardware-/Owner-Abnahme erfinden.

↳ [NEM · P0 · GPL-12 · GPL-P01e · Nemisis Gameplay Production Acceptance mit 1v1 und 6v6 abnehmen](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/GPL.md#nem-a0306746)
GPL-T01/T14/T15/T24–30; keine neue Balance-/Mode-Freigabe aus grüner CI ableiten.

↳ [STU · P1 · GPL-12 · GPL-P10f · Studio-to-Game-to-Server Gameplay Roundtrip abnehmen](../studio/tasks/GPL.md#stu-500f11ea)
GPL-T28; keine Behauptung eines bestandenen nativen Tests ohne Ausführung.

**Quellen:**
- [docs/recovery/ROADMAP.md](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/docs/recovery/ROADMAP.md)
- [cmake/FacilityMatch.cmake](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/cmake/FacilityMatch.cmake)
- [game/src/net/MatchRules.cpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/net/MatchRules.cpp)
- [game/src/net/FacilityMatchCodec.cpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/net/FacilityMatchCodec.cpp)
- [engine/src/core/ConfigRegistry.cpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/core/ConfigRegistry.cpp)
- [engine/include/novacore/world/WorldDocument.hpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/include/novacore/world/WorldDocument.hpp)
- [engine/include/novacore/ecs/World.hpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/include/novacore/ecs/World.hpp)

**GPL Keywords:** `gameplay` · `GPL` · `character` · `abilities` · `attributes` · `effects` · `inventory` · `interaction` · `authority` · `studio` · `QA`

---

<a name="kapitel-14"></a>

## 🔗 CORE · gemeinsames Architektur- und Revisionsregister

Audit 06.12.2026 · Engine Main `b1d639714f68d0d472e1cf8e9c56786522a390ef` · Game Main `2abcee7e51987c221c7bb60c9b6f2874d54ce116` · beide Nemisis-Pins `4957f2de14a10a8a49c74bc18d77e3904e5375bf`. Codebasis der unmittelbar vorausgegangenen Fachanalyse; keine neue Implementierung oder Testausführung. Vor Arbeit erneut Revisionen/Consumer prüfen.

**Consumer-Pins separat:** `cmake/novacore-revision.txt` und `cmake/novacore-ui-revision.txt` laut erneuter Prüfung im Core-Audit beide `4957f2de14a10a8a49c74bc18d77e3904e5375bf`. Analysierte Engine Main ist neuerer Stand; nicht als bereits abgenommener Consumer behandeln.

### 🔗 Kanonischer CORE-Vertrag für alle acht bisherigen Fachbereiche

> **Gemeinsame Infrastruktur statt paralleler Systeme**
>
> CORE besitzt die generische ECS-/Job-/Memory-/Lifetime-/Time-/Reflection-Infrastruktur. Bestehende fachliche Tasks bleiben zuständig für konkrete Policy, Query, GPU-Resource, Gameplay- oder Network-Integration. Die folgenden Verknüpfungen sind additive Consumer-Gates, keine ersetzten Aufgaben oder neuen Deadlines.

| Fachbereich | CORE liefert | Bestehender fachlicher Owner bleibt |
| --- | --- | --- |
| RND | CPU Job, extraction snapshots, resource lifetime/retirement convention, diagnostics | GPU allocation, Vulkan fences, upload/submit/present, GPU budgets |
| AST | bounded Reader, job scopes, structured config, memory/lease convention | VFS/URI/Range read, checked glTF accessors, cooking/DDC, asset registry/revision/CPU leases |
| PHY | World identity, worker scratch, safe system access, scheduler adapter | Collision shape/handle, KCC, Jolt solver/contact capture, physics substeps/queries |
| MOV | finite clock, Tick/PresentationContext, safe Application phases | timestamped Input Events, pre-simulation poll, command mapping, movement motor und feel |
| NET | stable schema IDs, CPU jobs/queue budgets, immutable snapshot boundary | wire schemas, replication baseline, transport, prediction/rewind, event identity |
| SRV | generic system graph, memory domains, service/stop contracts | absolute deadlines, simulation timing profile, match instance/lifecycle, server drain, headless build/package |
| ANM | per-worker scratch, jobs/lifetime and publication | rig/sampling/pose state, safe pose transactions, GPU skinning consumer |
| GPL | ECS/EntityBuilder, reflection/commands, bounded event queues/system phases | character/ability/effect/inventory semantics, gameplay conflict resolution and event IDs |
| WORLD (folgt) | Entity hierarchy/IDs, stable component schema, publication | authored Scenes, Prefabs, World Partition, map/scene cooking |
| Audio (folgt) | bounded queues, thread/lifetime/clock contracts | real-time mixer/audio-specific policy |
| Studio | public reflection/query/trace APIs | Authoring/Undo/Redo, native UI/owner review |
| Build / QA (folgt) | dependency boundaries, contracts, telemetry | release/CI/platform and production performance gates |

**Kritische Reihenfolge:** Korrektheit vor Storage-Wechsel, Backend-Auswahl vor dauerhafter Integration; generic job/arena scope vor Fachparallelisierung, Jolt erst nach PHY-P09 Contact Capture; SRV tick graph und GPL commit bleiben autoritativ; NET event identity und wire schemas nicht aus typeid ableiten. AST- und RND-Resource-Retirement nur bei realer Completion (CPU job/lease und GPU fence getrennt). Kein Cycle durch allgemeines CORE-Produktionsgate als Voraussetzung jeder Fachaufgabe; nur konkrete Schnittstellen-Prerequisites verknüpfen, vorhandene fachliche Gates erhalten.

**Runtime Contracts:** Local EntityId + WorldId/Epoch an externen Grenzen; getrennte Persistent/Network/Life/Asset IDs. Typed Read/Write access und Structural Commit. Immutable revisions, scope/lease/retirement. Bounded IO + typed document + schema validation + safe publication. Shared System Graph und Clock; Client vs Dedicated Policy getrennt. Command vs Event vs Snapshot und deterministische stable keys. Reflection nur zugelassene Property-Operationen. Error/Capacity/Fallback ausdrücklich differenzieren.

- **G0 – Revision** · Vor jedem Slice Engine, Game, Consumer-Pins und Build-Flags vergleichen
- **Korrektheit** · CORE-F01–F19 und Lifetime-Invariants absichern
- **Backend / Jobs** · Reproduzierbarer EnTT/Flecs und enkiTS/Taskflow Vergleich; Kandidat erst nach Gate auswählen
- **Consumer** · RND/AST/PHY/MOV/NET/SRV/ANM/GPL nutzen konkrete API, keine doppelte Infrastruktur
- **Abnahme** · Native SDK, Headless, Game/Studio, sanitizer, replay, memory/worker/scale; reale Hardware und Owner separat

### 🧷 Native kanonische Integrationsaufgaben

↳ [HQ · P0 · Revisionsregister vor Consumer-Test aktualisieren](../INTEGRATION.md#hq-3d61414d)
Vor CORE-Consumer-Abnahme die exakten Engine-/Game- und UI-Pins plus gewähltes ECS-/Job-/JSON-Backend, Build-/Compiler-Flags und Revisionsnachweise erfassen; kein automatischer Repin.

↳ [ENG · P2 · B5/B6 Pass- und Frame-Orchestrierung schneiden](../engine/tasks/BASE.md#eng-0b67fe15)
Core Runtime Phasen und immutable Render Extraction an bestehenden Pass-/Frame-Slice anbinden; GPU Barriers/Submission bleiben RND, keine zweite Rendergraph-Runtime.

↳ [ENG · P0 · RND-01 · GPU-Allokation, Speicherbudget und Retirement vereinheitlichen](../engine/tasks/RND.md#eng-7a184f4b)
CPU Handle/Lease/Retirement-Konvention mit CORE-04 abgleichen; reale GPU Fence/Timeline Completion bleibt RND-Owner, kein Freigeben nur aufgrund von Frame Counter.

↳ [ENG · P0 · RND-02 · Mesh- und Textur-Uploads asynchron batchen](../engine/tasks/RND.md#eng-484037e2)
Upload-Preparation nutzt gemeinsame CPU Job/IO-Lanes und bounded scratch; Vulkan-Queue und completion ausschließlich beim Renderer.

↳ [ENG · P0 · RND-02 · Asset-Streamer mit I/O, Decode und Residency verbinden](../engine/tasks/RND.md#eng-94def849)
Core Background-/IO-Lane und Scope/Bytebudget konsumieren; AST besitzt decode/load plan und RND upload/residency. Keine konkurrierenden Pools.

↳ [ENG · P1 · RND-03 · Persistente Render Scene und GPU Instance Storage einführen](../engine/tasks/RND.md#eng-c4827120)
Render Scene aus immutable ECS/Transform-Revisions extrahieren, Dirty Tracking nur bei gültigem Write-Vertrag; Render Instance Storage bleibt RND.

↳ [ENG · P1 · RND-05 · Frame Pacing, Dynamic Resolution und Postprocessing härten](../engine/tasks/RND.md#eng-055604f3)
Client Timing und dropped-time/catch-up Telemetry mit CORE-07/MOV-08 verknüpfen; Frame Pacing und GPU/Present Policy bleiben RND.

↳ [ENG · P1 · RND-06 · First-/Third-Person Rendering und Skinning-Presentation optimieren](../engine/tasks/RND.md#eng-f7ba1998)
Palette/Skinning-Arbeit konsumiert gemeinsame Job-/Scratch-/Lease-Verträge; GPU-Skinning und sichere GPU-Ressourcen bleiben RND/ANM.

↳ [STU · P2 · RND-08 · Renderer-Diagnostik und Authoring in bestehende Studio-Views integrieren](../studio/tasks/RND.md#stu-e064ae8e)
RND GPU-Profiler als fachliche Ansicht mit gemeinsamen CORE Trace IDs, CPU/VRAM getrennt und native Diagnostics View erhalten.

↳ [ENG · P0 · AST-01 · AST-P02a · Checked Accessors und bounded File Reads](../engine/tasks/AST.md#eng-e7594006)
Allgemeinen CORE bounded File Reader und typed Config Parser nutzen; AST checked accessor arithmetic/stride/range und glTF consumer tests bleiben hier. Keine doppelte File-Reader-Implementierung.

↳ [ENG · P0 · AST-01 · AST-P02b · Gemeinsame sichere Source- und URI-Auflösung](../engine/tasks/AST.md#eng-8a0b275c)
CORE File Error/Path Identity mit sicherer AST URI-/VFS-Policy verbinden; lexically_normal allein ist keine sichere canonical Pfadprüfung.

↳ [ENG · P0 · AST-06 · Bounded VFS und asynchrones Range-Read-Interface entwickeln](../engine/tasks/AST.md#eng-6abdf634)
VFS/Range-Read verwendet gemeinsamen bounded IO/Job-Lane-Vertrag mit Cancel/Bytebudget; AST bleibt Owner für Packages, Mounts und URI.

↳ [ENG · P0 · AST-07 · Typisierte Asset Handles, Revisionen und CPU-Leases entwickeln](../engine/tasks/AST.md#eng-dd651d0b)
AST konkrete Asset Handles/Leases auf gemeinsamen CORE Handle/Weak/Borrow/Retire-Konventionen aufbauen; Revisionsbesitz bleibt AST.

↳ [ENG · P1 · AST-07 · Transaktionalen Reimport und Hot Reload mit Revision Swap entwickeln](../engine/tasks/AST.md#eng-b3510e93)
Config Candidate vs ActiveRevision und Core safe publication/Job scopes konsumieren; AST transaktionaler Reimport, CPU-Leases und DDC bleiben Owner.

↳ [NEM · P0 · AST-09 · AST-P06 · Game-Asset-Loading an gemeinsame Engine-Verträge migrieren](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/AST.md#nem-04d2ce63)
Bestehenden GameApp CPU-only jthread-Pfad zuerst als CORE Job-/IO-Consumer pilotieren; Stop/Join, release/acquire, abandoned cache und Main GPU Registrierung erhalten.

↳ [STU · P1 · AST-09 · Asset Inspector, Dependency Viewer und Thumbnail-Cache ausbauen](../studio/tasks/AST.md#stu-7e7de28b)
Thumbnail-/Dependency-/Asset-Inspector an Core Job/Memory Trace und typed Error-Vertrag anbinden; keine Live-Mockwerte und keine zweite Asset Registry.

↳ [ENG · P0 · PHY-02 · Collider Store, generative Handles und World-Revisionsverträge entwickeln](../engine/tasks/PHY.md#eng-7e494cde)
World identity/generation/epoch-Konvention aus CORE-01 verwenden, konkrete Collider Handle/WorldRevision bleiben PHY; EntityRef nicht mit Native Jolt ID vermischen.

↳ [ENG · P1 · PHY-08 · Physics Hot Data, Query Scratch und Batch-Queries benchmarken](../engine/tasks/PHY.md#eng-5fbcd0c4)
Core PMR Tracking und bounded Tick-/Worker Scratch konsumieren; PHY query hot data und konkrete Batch-Query-Metriken bleiben hier.

↳ [ENG · P1 · PHY-08 · PHY-P09 · Thread-sichere Jolt Contact Capture und Job-System-Integration](../engine/tasks/PHY.md#eng-ad0bb793)
Core Scheduler/Job Scope erst nach thread-safe raw contact capture und stabiler Merge-/Overflow-Policy anbinden. JobSystemSingleThreaded bis Abnahme beibehalten; kein direkter Switch.

↳ [ENG · P1 · PHY-08 · Fixed-Tick-, Substep- und Physics-Snapshot-Scheduler evaluieren](../engine/tasks/PHY.md#eng-1986e358)
Finite Tick-/Clock-Konvention aus CORE nutzen; PHY Substeps und PhysicsSnapshot, SRV deadlines und MOV Client-Recovery bleiben getrennte Policies.

↳ [ENG · P0 · PHY-09 · Canonical Physics State, deterministische Hashes und historische Query-Snapshots](../engine/tasks/PHY.md#eng-146543f4)
CORE World/Epoch/immutable snapshot und deterministic commit contracts nutzen; Same-build hash nicht mit cross-platform bitwise determinism gleichsetzen.

↳ [STU · P1 · PHY-10 · PHY-P10b · Physics Inspector, Collision Authoring und Debug Draw in vorhandene Views integrieren](../studio/tasks/PHY.md#stu-f1c84b48)
Physics Inspector nutzt EntityRef/World Selector und Core trace correlation; Collider/Shape authoring und PHY Debug Draw bleiben zuständig.

↳ [ENG · P0 · MOV-08 · MOV-P02c · Pre-Simulation-Input-Phase und Catch-up-Timing-Vertrag integrieren](../engine/tasks/MOV.md#eng-eef2b91b)
CORE-07 Tick/PresentationContext und finite validation verwenden; MOV behält kanonischen Pre-Simulation-Input-Poll, event mapping und Client Catch-up. Kein zweiter PrePoll-/Scheduler-Task.

↳ [ENG · P0 · MOV-09 · MOV-P07a · Versioniertes, validiertes Movement Profile Asset definieren](../engine/tasks/MOV.md#eng-baf0d5d9)
Movement Profile über typisierte Config/Schema Candidate-Validierung und safe publication anbinden, fachliche Movement-Werte und Match Compatibility bleiben MOV.

↳ [ENG · P1 · MOV-09 · Movement Events, Presentation Dedup und Animation-/Audio-Vertrag definieren](../engine/tasks/MOV.md#eng-fc60e4e4)
CORE bounded Event-/Snapshot-Queues nutzen; MOV/NET Gameplay-/Presentation Event Identity und Dedup bleiben kanonisch.

↳ [STU · P1 · MOV-10 · MOV-P10b · Movement Laboratory, Replay Timeline und Profile A/B in Diagnostics](../studio/tasks/MOV.md#stu-cbbad4f3)
Movement Lab Trace mit CORE clock/tick/world/job revision verbinden; fachliche replay/trajectory diagnostics bleiben MOV.

↳ [ENG · P0 · NET-00 · NET-P01 · Packet-/Command-/Snapshot-Trace und Network-Metriken etablieren](../engine/tasks/NET.md#eng-74e479b8)
Gemeinsame Core Trace Correlation und bounded Export nutzen; NET packet/command/snapshot metrics nicht mit Core Job-Zeiten verwechseln.

↳ [ENG · P1 · NET-07 · Network Entity-/Component-Registry und versionierte Owner-/Remote-Schemas](../engine/tasks/NET.md#eng-eeca9008)
Stabile CORE ComponentTypeId/FieldId und versionierte Schema Registry referenzieren; Network ID und explizite owner/remote Wire Schemas bleiben NET. Keine automatische Reflection-Replication.

↳ [ENG · P1 · NET-07 · NET-P08b · Field-level Deltas, Packetization und bounded Snapshot Buffers](../engine/tasks/NET.md#eng-1060967d)
Snapshot payloads/encode jobs verwenden Core bounded CPU memory und immutable publication; NET baseline/delta/packetization bleibt Owner.

↳ [STU · P1 · NET-11 · NET-P10b · Network Diagnostics und Command-/Baseline-Timeline in Studio](../studio/tasks/NET.md#stu-7a762ebb)
NET Diagnostics an Core Trace IDs und bounded recorded export anbinden; Network timing/clock/ACK Semantik bleibt NET.

↳ [ENG · P0 · SRV-01 · SRV-P02b · Generische Dedicated Runtime mit Simulation Delegate entwickeln](../engine/tasks/SRV.md#eng-ecf5761f)
Core sichere Service-/Stop-Lifetime und generische Systemphasen verwenden; Dedicated Simulation Delegate bleibt SRV, kein Renderloop.

↳ [ENG · P0 · SRV-02 · SRV-P02c · Absoluten Fixed-Tick Scheduler mit bounded Catch-up entwickeln](../engine/tasks/SRV.md#eng-8755321e)
CORE-01 finite dt und fake clock validation nutzen; SRV bleibt Owner für absolute deadlines, bounded catch-up und overload policy; keine zweite Server Clock.

↳ [ENG · P0 · SRV-02 · SRV-P07a · Gemeinsames Simulation Timing Profile mit Sekunden-zu-Ticks-Vertrag](../engine/tasks/SRV.md#eng-6579f5ae)
Core TickContext und time domain Verträge mit diesem kanonischen Timing Profile koppeln; Sekunden-zu-Ticks und SRV/NET/MOV-Semantik nicht duplizieren.

↳ [ENG · P0 · SRV-03 · SRV-P06a · Isolierte MatchInstance und immutable Simulation Snapshots definieren](../engine/tasks/SRV.md#eng-eaff4db6)
WorldId/Epoch und Core immutable state/lease conventions für MatchInstance verwenden; Map Cache/Match ownership bleibt SRV.

↳ [NEM · P0 · SRV-03 · SRV-P06b · Nemisis advanceMatch an einen deterministischen Tick-Systemgraph anbinden](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/SRV.md#nem-b86f2ba5)
Kanonischen SRV Tick-Systemgraph über CORE SystemDescriptor/Access/Execution und Structural Commit ausführen; advanceMatch-Fachreihenfolge bleibt SRV/GPL/NET.

↳ [ENG · P1 · SRV-05 · SRV-P05a · Engine Target-Abhängigkeiten und Server-only Build-Grenzen schneiden](../engine/tasks/SRV.md#eng-3e317ec3)
Core/ECS/IO Target-Slices und private Backend-Adapter mit bestehender SRV Headless-Build-Grenze abstimmen; Novacore::Engine und installed SDK erhalten. Kein paralleler Headless-Target-Rewrite.

↳ [ENG · P1 · SRV-06 · SRV-P08a · Server Memory Scope, Allocator-Budgets und High-Water Telemetrie definieren](../engine/tasks/SRV.md#eng-612691ea)
Server/Match Memory Domain konsumiert Core TrackingResource, Arena/worker scratch und bounded upstream; SRV definiert konkrete budgets/RSS/soak.

↳ [ENG · P1 · SRV-07 · SRV-P08b · Single-writer Server Job- und Snapshot-Publish-Vertrag evaluieren](../engine/tasks/SRV.md#eng-fede2200)
Gemeinsame Core Job-Fassade, single-writer system graph und immutable snapshot publication verwenden; SRV koordiniert Host-Scheduling, PHY-P09 bleibt Pflicht vor Jolt parallel.

↳ [ENG · P1 · SRV-08 · SRV-P08d · Structured Server Logs, bounded Exporter und aggregierbare Metriken anbinden](../engine/tasks/SRV.md#eng-41304189)
Core structured log/trace und bounded sinks nutzen; SRV Exporter/health/SLO/aggregierbare Histogramme und Match Result Persistenz bleiben SRV.

↳ [ENG · P0 · SRV-08 · SRV-P03e · Stop-Token, Drain und RAII-Shutdown-Vertrag implementieren](../engine/tasks/SRV.md#eng-cbdaae7b)
Core threadsafe Application Stop und exception-safe service lifetime nutzen; SRV besitzt Signal-/Drain-/Match Result-Policy, worker drain vor resource release.

↳ [ENG · P1 · SRV-11 · SRV-P09b · Autoritativen Headless Replay Runner und Checkpoint-Contract entwickeln](../engine/tasks/SRV.md#eng-4d679af2)
Replay verwendet stable schema/World/Life IDs und Core deterministic system commit traces; SRV besitzt checkpoint/result und fachliche accepted commands.

↳ [STU · P1 · SRV-11 · SRV-P09c · Server Inspector und Local Host Launcher in Diagnostics integrieren](../studio/tasks/SRV.md#stu-56530bf8)
Server Inspector nutzt Core Job/Memory/System Graph trace mit SRV Health/Deadline/Lifecycle- und NET Timeline; keine neue View oder erfundene Livewerte.

↳ [ENG · P1 · ANM-03 · ANM-P04b · Immutable AnimationAsset und per-Actor Sampling/Pose State implementieren](../engine/tasks/ANM.md#eng-298a29e9)
Immutable AnimationAsset und per-Actor contexts auf AST-Leases plus Core Borrow/Scope/Retire-Vertrag; Clip ownership bleibt ANM/AST.

↳ [ENG · P1 · ANM-08 · ANM-P08b · Pose Scratch, vorbereitete Indices und Dirty Subtree Evaluation benchmarken](../engine/tasks/ANM.md#eng-2dd29127)
Pose Scratch, allocation metrics und per-worker resource nutzen CORE Memory-Domains; ANM besitzt vorbereitete Indices und Dirty Pose-Subtrees.

↳ [ENG · P1 · ANM-08 · ANM-P08d · Actor-basierte Animation Jobs an gemeinsamen Core-Scheduler anbinden](../engine/tasks/ANM.md#eng-57ac8d86)
Kanonische ANM Actor Jobs konsumieren CORE JobScope/Dependency/parallelFor und Scratch; mutable actor context nicht teilen, keine konkurrierenden Worker Pools.

↳ [ENG · P0 · GPL-01 · GPL-P02b · Semantisch transaktionalen Gameplay-Reload an AST/Core anbinden](../engine/tasks/GPL.md#eng-916b29a5)
Core typed Config/Last Known Good Publication verwenden; GPL fachliche Definition Validation und AST Revision-Swap bleiben separat.

↳ [ENG · P0 · GPL-02 · GPL-P02d · Typisierte Gameplay Definition Schemas und AST-Handles definieren](../engine/tasks/GPL.md#eng-edcdf338)
Gameplay Definition Schemas und archetypes referenzieren stabile Component/Field IDs und Property metadata aus Core Reflection; AST handles und GPL semantics bleiben Owner.

↳ [ENG · P0 · GPL-03 · GPL-P01b · Schmalen GameplayTickContext und gemeinsame System-Ports definieren](../engine/tasks/GPL.md#eng-fa7adce2)
GameplayTickContext mit CORE TickContext und System Access Descriptors verbinden; bestehende ECS- und kompakte Match-State-Adapter zulassen.

↳ [ENG · P0 · GPL-03 · GPL-P03c · Character-Archetype, Possession und Life-Generation-Vertrag schneiden](../engine/tasks/GPL.md#eng-8652600d)
Core EntityBuilder/WorldId/Epoch und stable refs nutzen; Character LifeGeneration, Possession, Inventory-/Respawn-Regeln bleiben GPL/SRV.

↳ [NEM · P0 · GPL-03 · GPL-P01c · Gemeinsame Gameplay-Systeme aus GameApp und MatchArena extrahieren](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/GPL.md#nem-63d5e887)
Gemeinsame Gameplay-Systeme über Core Ports und validierte World-/Component Access nutzen, nicht Duelist allein wegen Storage-Wechsel komplett neu schreiben.

↳ [ENG · P1 · GPL-07 · GPL-P07g · Gameplay Entity Factory und Prefab-Component-Vertrag vorbereiten](../engine/tasks/GPL.md#eng-942bb6b5)
Core EntityBuilder/Structural Command und Reflection Schema für Gameplay Factory verwenden; WORLD/AST besitzen authored Prefabs, GPL Semantik.

↳ [ENG · P1 · GPL-08 · GPL-P08a · Typisierte Gameplay Result Events und immutable Commit Batches definieren](../engine/tasks/GPL.md#eng-d1c73144)
CORE generische bounded queue/commit publication nutzen; GPL und NET besitzen typisierte semantische Events und Action IDs, kein zweiter Event Identity Contract.

↳ [ENG · P1 · GPL-09 · GPL-P09b · Gameplay Component Schemas auf gemeinsamer NET Registry definieren](../engine/tasks/GPL.md#eng-af20ce34)
Gameplay Component Schemas auf Core stable Component/Field IDs und NET expliziten wire mappings aufbauen, nicht typeid/Memory layout serialisieren.

↳ [ENG · P1 · GPL-09 · GPL-P09d · Gameplay Runtime Hot Paths und bounded Ressourcenbudgets messen](../engine/tasks/GPL.md#eng-5b452559)
Gameplay hot paths/active effects mit Core memory-domain/trace/queue metrics messen; GPL owns gameplay budgets and semantics.

↳ [STU · P1 · GPL-10 · GPL-P10a · Character Archetype und Attribute/Effect Inspector integrieren](../studio/tasks/GPL.md#stu-a0a94a52)
Character Archetype/Attributes/Effects verwenden Core Reflection Metadata, typed validation und zulässige authoring/preview commands; keine direkten Authority Writes.

↳ [STU · P1 · GPL-12 · GPL-P10f · Studio-to-Game-to-Server Gameplay Roundtrip abnehmen](../studio/tasks/GPL.md#stu-500f11ea)
Core schema/EntityBuilder/preview isolation im Studio-to-Game-to-Server Roundtrip nachweisen; separate native Owner-Abnahme bleibt erforderlich.

### 📚 Quellen

- [`engine/src/core/CMakeLists.txt`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/core/CMakeLists.txt)
- [`engine/src/ecs/CMakeLists.txt`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/ecs/CMakeLists.txt)
- [`engine/include/novacore/ecs/World.hpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/include/novacore/ecs/World.hpp)
- [`engine/src/ecs/World.cpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/ecs/World.cpp)
- [`engine/src/core/Application.cpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/core/Application.cpp)
- [`engine/src/core/FixedStep.cpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/core/FixedStep.cpp)
- [`engine/src/core/ConfigDocument.cpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/core/ConfigDocument.cpp)
- [`engine/src/core/ConfigRegistry.cpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/core/ConfigRegistry.cpp)
- [`engine/src/io/FileSystem.cpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/io/FileSystem.cpp)
- [`tests/novacore_smoke_tests.cpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tests/novacore_smoke_tests.cpp)
- [`game/src/player/PlayerSpawn.cpp`](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/player/PlayerSpawn.cpp)
- [`game/src/GameApp.cpp`](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/GameApp.cpp)
- [`game/src/net/GameAppMatch.cpp`](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/net/GameAppMatch.cpp)
- [`cmake/novacore-revision.txt`](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/cmake/novacore-revision.txt)
- [`cmake/novacore-ui-revision.txt`](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/cmake/novacore-ui-revision.txt)
- Nexus Formatbasis: [Nexus-Ecosystem @ 919a1e899f260cda216d3f4384155dcf13507ccd](https://github.com/YoungJibbit95/Nexus-Ecosystem/tree/919a1e899f260cda216d3f4384155dcf13507ccd); Runtime-/Canvas-/Task-Magic-Verträge für diese Workspace-Erweiterung erneut gelesen.

**CORE Keywords:** `CORE` · `integration` · `consumer` · `world identity` · `job scope` · `memory` · `schemas` · `pins`

---

**🏷️ Keywords:** `Novacore` · `hq` · `integration` · `revisions` · `qa`

---

<a name="kapitel-15"></a>

## 🔗 WLD · Gemeinsame World-Verträge & Revisionsregister

Audit 06.12.2026 · Engine `b1d639714f68d0d472e1cf8e9c56786522a390ef` · Game `2abcee7e51987c221c7bb60c9b6f2874d54ce116` · Game/UI-Consumer-Pin `4957f2de14a10a8a49c74bc18d77e3904e5375bf`. Vor Umsetzung erneut abgleichen.

- **Analysierte und dokumentierte Bereiche** · 10/14
- **Neue WLD-Aufgaben** · 51
- **WLD-Befunde** · 24
- **Neue Test-IDs** · 36

### 🧬 Ownership / Dependency Contracts

| Owner | WLD-Integration, keine konkurrierende Infrastruktur |
| --- | --- |
| RND | GPU Scene, actual instanced/MDI batches, conservative visibility, LOD/HLOD, terrain/foliage shading, environment and GPU retirement |
| AST | Versioned recipe/DDC/Asset Registry, geometry/material identity, cooked closure, IO/Decode, CPU leases |
| PHY | Explicit proxy/shape/surface canonical query data, BVH/broadphase, terrain heightfield/static mesh, actual KCC clearance |
| MOV | Traversal anchor, movement/stance/support profiles, lab fixtures |
| NET | Compatibility manifest, historical gameplay collider revisions, relevance; not visual cell state |
| SRV | Gameplay-only package root, immutable map resource/WorldInstance, complete preload, spawn/roster lifecycle |
| ANM | Foot placement, support/terrain contact, attachment and traversal anchors |
| GPL | Typed archetype/marker semantics, entity factory, interaction/objective and mode authority |
| CORE | Stable schema IDs, world/epoch handles, EntityBuilder, Transformgraph, reflection/commands, jobs and memory |
| WLD | Persistent authored source, hierarchy/layers/prefabs/settings, spatial membership, cell policies, World cook semantics, package revisions and actual consumer integration |
| Studio | Existing World workspace, actual tools/inspector, safe save/cook/playtest; no private renderer/ECS mutation |
| Audio (11) | Surface types, acoustic/room/portal zones and ambience refs prepared, actual audio later |
| Build/QA (13/14) | Reproducible packages, CI, measured hardware and visual/owner gates |

**Source→Runtime:** WorldSourceDocument + prefab/recipes/overrides → AST Cook/Validation → complete Gameplay Package + optional Visual Cells → immutable WorldResource → separate WorldInstance + RenderWorld. Stable authored IDs, source/gameplay/visual revisions and shared leases. Explicit schema compatibility; v4 main vs v3 consumer. Legacy import remains until verified. Gameplay collision and required data fully pinned pre-match. Visual-only changes do not affect gameplay manifest, semantic ordering retained until proven safe.
**Veröffentlichte CI-Evidenz, im vorangegangenen World-Audit anhand Job-Logs überprüft:**

| Lauf / Datum | Ergebnis | Beleg |
| --- | --- | --- |
| Novacore Ubuntu Headless · 05.12.2026 | 22/22; WorldDocument, WorldSurface, WorldJSON, Editor CPU/Input/Assets bestanden; Installed SDK Consumer 1/1 | [Job 145606474150](https://github.com/YoungJibbit95/Novacore-Engine/actions/runs/47498348281/job/145606474150) |
| Nemisis Ubuntu Headless · 04.12.2026 | 59/59 inkl. authored world | [Job 145109750763](https://github.com/YoungJibbit95/Nemisis/actions/runs/47352905805/job/145109750763) |
| Nemisis Windows Headless · 04.12.2026 | 59/59 inkl. authored world | [Job 145109750548](https://github.com/YoungJibbit95/Nemisis/actions/runs/47352905805/job/145109750548) |
| Nemisis Native Studio · 04.12.2026 | fehlgeschlagen: `Editor exited before construction`; Ursache offen | [Job 145109749214](https://github.com/YoungJibbit95/Nemisis/actions/runs/47352905858/job/145109749214) |

Kein neu ausgeführter Build oder Test. Native Software-Vulkan-/GPU-/Owner-Gates getrennt. Nysa Editor Map Test ist im CMake registriert, sein aktueller grüner nativer Lauf wurde nicht nachgewiesen. Headless Game verwendet Consumer-Pin; nicht automatisch mit Engine Main gleichsetzen.

**Benchmark-Matrix (Vorschläge, nicht gemessen):** Objects 100/1k/10k/50k/100k; static colliders vorhandene Maps +512/4096/16384 synthetisch; XZ cells16/32/64m; foliage1k/10k/100k; 1/2/12 players; 1080/1440/2160p; 60/144/165fps; Windows/Linux Release, definierte Referenz-CPU/GPU/Treiber, exact pins, fixed camera route day/night, cold/warm cache. Synthetische Workloads überschreiten teilweise bestehende 4096/Physics limits; erst passende neue Profile erlauben. Metriken: p50/p95/p99, GPU pass timestamps, CPU critical path, submitted/culled instances/indices/draws, unique CPU/GPU bytes/peak/residency, queue age, map load-to-ready, cancellation latency, cache hit, allocated/retired resources. Ziele zur Evaluation: world scene update P99 <=0,20ms; extraction <=0,25ms; visibility/batch prep <=0,30ms; keine ungeplante synchrone IO während Playing. RND-Zeiten nicht doppelt zählen; 165 FPS = 6,06 ms Frameintervall, kein gemessener FPS. Visual-only edits ändern gameplay hash nicht; actual collision/manifest fully resident before Playing. Hardware und Owner-Abnahme offen.
### 🔗 Erweiterte bestehende kanonische Tasks

↳ [HQ · P0 · Revisionsregister vor Consumer-Test aktualisieren](../INTEGRATION.md#hq-3d61414d)
WLD Revisionsregister um World-Schema 1–4, exakten Game/UI-Pin und getrennte World Source/Gameplay/Visual-Revisions ergänzen; kein Repin ohne Freigabe.

↳ [HQ · P0 · #128-Kandidat gegen Game und Studio validieren](../INTEGRATION.md#hq-d697e9b8)
Schema-4-Editor→Game-Consumer und explizite Mesh-Collision im exakten #128-Kandidatenpaar prüfen; WLD-T01/02/10/34.

↳ [HQ · P0 · Produktionspin nach Freigabe migrieren](../INTEGRATION.md#hq-b7530974)
Vor einem Produktionspin die tatsächliche v4 World-Kompatibilität und bestehende authored v1–3 Maps prüfen; kein stilles Upgrade.

↳ [NEM · P1 · Nysa-3 Authoring-Roundtrip am Consumer prüfen](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/BASE.md#nem-49af50ae)
Nysa no-edit bytes, 414 projected objects, stable Record-ID/Promotion und tatsächlichen local/multiplayer Validation Report im selben Roundtrip prüfen; WLD-T05/T16/T17/T34.

↳ [NEM · P2 · Match-Gate auf Nysa / Helion übertragen](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/BASE.md#nem-78b178e8)
WLD Gameplay-/Visual-Package und canonical spawn/collision manifest für Nysa/Helion prüfen, 2-player Gate vor 6v6; WLD-T33/T35.

↳ [ENG · P0 · Nysa Benchmark-Baseline erfassen](../engine/tasks/BASE.md#eng-e0ef80a2)
WLD map/cell/object count, visibility/LOD, extraction, cold/warm load, unique CPU/GPU bytes und frame stalls zur bestehenden identischen Nysa-Kameraroute erfassen; keine neue Benchmark-Baseline.

↳ [ENG · P1 · LOD und Culling visuell/performancebezogen abnehmen](../engine/tasks/BASE.md#eng-be0c88b2)
16/22m near/far und 165/80px color, 240/115px shadow LOD Übergänge bei FOV/Resolution und Cell-Pressure visuell/performancebezogen prüfen; WLD-T28.

↳ [STU · P0 · Native Owner-/HiDPI-Abnahme durchführen](../studio/tasks/BASE.md#stu-01348655)
World Outliner, actual collision overlay, Terrain/Cell/Prefab inspector und Preview Snapshot in nativer Owner-/HiDPI-Abnahme prüfen; CI-Failure before construction getrennt.

↳ [STU · P1 · World: geordnete Multi-Selection mit Gruppen-Undo](../studio/tasks/BASE.md#stu-abaf3bf8)
Stable authored IDs, layer visibility vs runtime, reparent/override und byte-bounded group undo nach großen edits/reopen prüfen; WLD-T05/T31.

↳ [STU · P0 · #128 Mesh-Box-Kollision am Kandidaten prüfen](../studio/tasks/BASE.md#stu-a7d8fd76)
Per-instance v4 collision override am Candidate Pin explizit none/inherit/true/false und proxy metadata prüfen; nicht mit render-only v3 verwechseln.

↳ [STU · Entscheidung · Trennwand-Modellierung als Slice](../studio/tasks/BASE.md#stu-a8d765bf)
Parametrische Room/Wall Source, workplane und actual KCC doorway/compound als kleiner Slice, keine vollständige Gebäudeeditor-Zusage.

↳ [ENG · P0 · RND-01 · GPU-Allokation, Speicherbudget und Retirement vereinheitlichen](../engine/tasks/RND.md#eng-7a184f4b)
Cell Retiring vs Asset physical free: shared leases, GPU fence/timeline completion, no premature free bei overlapping cells; WLD-T23/T24/T36.

↳ [ENG · P0 · RND-02 · Runtime-Chunks und komprimierte Texturen pilotieren](../engine/tasks/RND.md#eng-9c01f91b)
World visual cell chunks und shared dependencies mit canonical gameplay-only closure abgrenzen; kein implizites .map overwrite.

↳ [ENG · P0 · RND-02 · Asset-Streamer mit I/O, Decode und Residency verbinden](../engine/tasks/RND.md#eng-94def849)
WLD cell demand/prefetch/epoch/cancel inputs aufnehmen; IO/Decode/Upload bleibt AST/RND, AssetStreamer queue allein ist keine Residency.

↳ [ENG · P0 · RND-02 · Mip- und Geometry-Residency unter VRAM-Druck steuern](../engine/tasks/RND.md#eng-c963a833)
Shared assets mehrerer Cells, hysteresis, optional visual fallback, Eviction/Retry unter pressure; autoritative Collision bleibt pinned.

↳ [ENG · P1 · RND-03 · Persistente Render Scene und GPU Instance Storage einführen](../engine/tasks/RND.md#eng-c4827120)
WLD persistent object→render instance IDs, dirty transforms/materials/cell activity und actual RenderFrameInfo parity integrieren.

↳ [ENG · P1 · RND-03 · GPU Frustum Culling und Multi-Draw Indirect umsetzen](../engine/tasks/RND.md#eng-68c327bc)
WLD Batch Keys geometry/material/LOD/range/pass/flags, 1k/10k repeated modules, shadow parity und fallback separate draw tests.

↳ [ENG · P1 · RND-03 · Hi-Z Occlusion und fehlerbasierte LODs erweitern](../engine/tasks/RND.md#eng-60779bce)
WLD Cell- und Geometry LOD profile/HLOD/portal metadata; preserve conservative frustum/range behavior, invalidation on cuts, no gameplay collision changes.

↳ [ENG · P1 · RND-06 · Physikalische Atmosphäre, Sonne und Wetter-Datenmodell entwickeln](../engine/tasks/RND.md#eng-c574e3a4)
Typed World EnvironmentProfile / sky sun fog local regions aus WLD konsumieren, visuelle vs gameplay-affecting state explizit.

↳ [ENG · P1 · RND-06 · Terrain Tiles und GPU-Vegetation skalierbar integrieren](../engine/tasks/RND.md#eng-3ad90626)
WLD TerrainTile edge ownership, FoliageSpecies and deterministic per-cell seed/placement, PHY heightfield/mesh and low-preset parity verwenden.

↳ [ENG · P1 · RND-06 · Wasser, nasse Oberflächen, Schnee und Eis als Materialsystem ausbauen](../engine/tasks/RND.md#eng-425bb45b)
WLD surface/water/puddle/snow/ice regions und SurfaceType links, keine Änderung an gameplay collision durch purely visual material.

↳ [ENG · P1 · RND-08 · Renderer-Produktionsgates und Hardware-Matrix abnehmen](../engine/tasks/RND.md#eng-a0b24358)
Frontier/Nysa/Helion exact route/manifest, WLD visibility/extraction/residency/LOD/Terrain budgets im selben Hardware Gate messen.

↳ [NEM · P1 · RND-08 · Nemisis-Render-Consumer schrittweise auf Engine-Verträge umstellen](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/RND.md#nem-c7c82d17)
World Presentation migrations auf gemeinsame RenderWorld/geometry/material/LOD contracts, legacy TRS/lighting/near-far parity erhalten.

↳ [STU · P2 · RND-08 · Renderer-Diagnostik und Authoring in bestehende Studio-Views integrieren](../studio/tasks/RND.md#stu-e064ae8e)
Existing Studio diagnostics mit World cell/LOD/actual residency/visibility counters aus gemeinsamer RND API speisen.

↳ [ENG · P0 · AST-02 · Formatneutrale Mesh-, Scene- und Resource-Verträge schneiden](../engine/tasks/AST.md#eng-c4143a49)
World authored hierarchy und transform bounds T*Ry*Rx*Rz*S, nonuniform scale/shear policy und stable geometry references absichern.

↳ [ENG · P0 · AST-02 · AST-P03 · Shared Geometry ohne Material-/Tiling-Kopien](../engine/tasks/AST.md#eng-aff4cbc1)
WorldSurfaceResourceKey enthält texture + tiling bits; kompatible overrides müssen shared Geometry behalten, CPU/GPU unique bytes und UV-Varianten prüfen.

↳ [ENG · P0 · AST-03 · AST-P04 · Typisierten Dependency Resolver und Load Plans entwickeln](../engine/tasks/AST.md#eng-269226ed)
WorldPackage dependencies aus Cell/Prefab/Gameplay Marker/Surface/Environment refs resolven; getrennte gameplay-/visual closure.

↳ [ENG · P0 · AST-04 · Bestehende Cooker in versionierte Rezepte und Build Graph integrieren](../engine/tasks/AST.md#eng-d5bcdb3e)
Lore-Cooker recipe/source/working copy/generated outputs trennen; partial layer cook darf .map nicht überschreiben, staged publish.

↳ [ENG · P0 · AST-04 · Lokalen Derived Data Cache mit inkrementeller Invalidierung entwickeln](../engine/tasks/AST.md#eng-f0e79a9a)
Material, collider, spawn, prefab, terrain/cell edits mit granularen WLD dependency invalidation keys; no-op and failed candidate recovery.

↳ [ENG · P0 · AST-05 · Geometry Cooker: LOD, Vertex Packing und Baking-Verträge ausbauen](../engine/tasks/AST.md#eng-06a81c27)
Cooked spatial clusters, cell-local HLOD, bounds/error/LOD variants; compare current original-index-range path, no second GPU selector.

↳ [ENG · P1 · AST-05 · Material-/Shader-Asset-Cook und Surface-Type-Referenzen definieren](../engine/tasks/AST.md#eng-89dd22b8)
World material instance overrides und SurfaceType linkage, texture tiling ohne unnötige geometry copy; Environment metadata separate.

↳ [ENG · P1 · AST-05 · Collision-/Surface-Cook-Vertrag für Render, Physics und Server](../engine/tasks/AST.md#eng-24e48618)
WorldMesh None/inherit/explicit local proxies und terrain seam geometry, stable shape IDs; actual authoring→server closure und visual independence.

↳ [ENG · P0 · AST-06 · Versionierte Asset-Packages und Client-/Server-Closure pilotieren](../engine/tasks/AST.md#eng-adb82a30)
Gameplay-/Visual-World-Package headers, bounds, counts, source/gameplay/visual revisions und server-only closure gemeinsam validieren.

↳ [ENG · P0 · AST-07 · Typisierte Asset Handles, Revisionen und CPU-Leases entwickeln](../engine/tasks/AST.md#eng-dd651d0b)
WorldResource and Cell dependency leases, retirement across overlapping Cells, revision-safe mesh-local BVH and active gameplay pinned.

↳ [ENG · P1 · AST-07 · Transaktionalen Reimport und Hot Reload mit Revision Swap entwickeln](../engine/tasks/AST.md#eng-b3510e93)
World hot reload as candidate revision; stale Cell/Prefab/mesh-BVH result ablehnen, old valid World erhalten.

↳ [ENG · P1 · AST-09 · Prefab-, World-Cell- und HLOD-Cook-Pilot vorbereiten](../engine/tasks/AST.md#eng-ff12cd85)
WLD Source/Prefab/Cell semantics und 16/32/64m Nysa pilot nutzen; AST bleibt Producer von Rezept/DDC/HLOD/closure; keine zweite Cooker-Runtime.

↳ [NEM · P0 · AST-09 · AST-P06 · Game-Asset-Loading an gemeinsame Engine-Verträge migrieren](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/AST.md#nem-04d2ce63)
Existing Game import/cancel/cache and upload consumer an world epoch und cell requests anbinden; complete gameplay closure before Playing.

↳ [STU · P1 · AST-09 · Asset Inspector, Dependency Viewer und Thumbnail-Cache ausbauen](../studio/tasks/AST.md#stu-7e7de28b)
World prefab/cell dependency viewer, actual geometry/material resource keys and cook revisions in bestehendem Asset Inspector.

↳ [ENG · P0 · PHY-03 · Gemeinsame Ray-/Shape-/Overlap-Query-API mit Filter und Fehlerstatus schneiden](../engine/tasks/PHY.md#eng-d7a18692)
World spawn seam/support, editor validation and typed interaction/traversal query nutzen common PHY query/error contract.

↳ [ENG · P0 · PHY-03 · PHY-P04 · Static BVH vs. Jolt Broadphase an Legacy-KCC benchmarken](../engine/tasks/PHY.md#eng-4b08e4b2)
World static spatial index and PHY broadphase getrennte consumers derselben canonical source; BVH oracle und 512/4096/16384 collider tests gemeinsam.

↳ [ENG · P0 · PHY-03 · PHY-P03 · Kanonische statische Query-Geometrie für Movement und virtuelle Trefferprüfungen](../engine/tasks/PHY.md#eng-52135e30)
WLD canonical collider/query geometry für alle map adapters und terrain; render cells/LOD beeinflussen Gameplay-Queries nicht.

↳ [ENG · P1 · PHY-06 · Convex-, Compound-, Static-Mesh- und Heightfield-Shapes über Jolt anbinden](../engine/tasks/PHY.md#eng-a57e9fcc)
TerrainTile heightfield/static mesh source und explicit compound modules, seam/rotation/scale contracts mit WLD; no duplicate solver.

↳ [ENG · P1 · PHY-07 · Physics Material Registry und Surface Response aus AST anbinden](../engine/tasks/PHY.md#eng-df81c9b9)
WLD SurfaceType regions mit physics/movement/audio/FX references; visual textures nicht direkt als friction interpretieren.

↳ [ENG · P1 · PHY-10 · PHY-P10a · Cooked Collision Shapes laden und World/Server anbinden](../engine/tasks/PHY.md#eng-f1fec137)
WLD gameplay package canonical shapes/surface/spawn closure laden und im Game/Server vollständig vor Match pinnen.

↳ [NEM · P0 · PHY-10 · Authored Collision Proxy Roundtrip und gemeinsamen Facility-Motor integrieren](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/PHY.md#nem-2383a676)
World schema v4 adoption, standalone and Nysa overlay, collision tags vs explicit proxies, actual KCC door/clearance, exact candidate pin.

↳ [STU · P1 · PHY-10 · PHY-P10b · Physics Inspector, Collision Authoring und Debug Draw in vorhandene Views integrieren](../studio/tasks/PHY.md#stu-f1c84b48)
World Studio actual cooked collider shapes, prefab transforms, terrain seam/support und spawn/traversal clearance overlay aus PHY queries.

↳ [ENG · P1 · MOV-06 · Typisierte Traversal Candidates, Motion Curves und sichere Entry/Exit Contracts entwickeln](../engine/tasks/MOV.md#eng-4df24cd6)
Typed WLD traversal anchors aus actual geometry/support/Surface refs, same MOV candidates und blocked exit check in Studio/Movement Lab.

↳ [STU · P1 · MOV-10 · MOV-P10b · Movement Laboratory, Replay Timeline und Profile A/B in Diagnostics](../studio/tasks/MOV.md#stu-cbbad4f3)
Reproduzierbares World-Fixture + Movement Profile + initial player state + inputs + invariants im vorhandenen Movement Lab speichern und abnehmen.

↳ [NEM · P0 · NET-03 · Match Compatibility Manifest und Ready-/Lifecycle-Integration](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/NET.md#nem-5f802b07)
WLD gameplay revision aus collision/spawn/typed marker/surface and relevant profiles; visual-only edits independent, semantic ordering nicht blind sortieren.

↳ [NEM · P1 · NET-10 · Historische kinematische und kritische World-Collider im Match nutzen](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/NET.md#nem-cfe5a12a)
World dynamic/kinematic gameplay collider revisions und history pins unabhängig von visual cell eviction, no stale rewind resource.

↳ [NEM · P1 · SRV-04 · SRV-P06c · Autoritative Spawn- und Respawn-Validierung erweitern](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/SRV.md#nem-b346d109)
WLD SpawnDefinition/team/group/clearance profile und actual seam/overlap/respawn validation aus canonical gameplay package konsumieren.

↳ [NEM · P0 · SRV-06 · SRV-P05c · Expliziten Server Package Root und Gameplay-Manifest-Consumer anbinden](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/SRV.md#nem-1efc27fe)
Gameplay closure aus WLD/AST, no render assets, exact package root and map revision; missing critical file fails before readiness.

↳ [ENG · P1 · SRV-06 · SRV-P06d · Immutable Map Resource Cache und Warm-Load-Lifetime integrieren](../engine/tasks/SRV.md#eng-1a12182e)
Immutable WorldResource/MapSimulationAsset plus separate WorldInstance, complete active gameplay pinned; visual residency independent.

↳ [ENG · P1 · GPL-07 · GPL-P07g · Gameplay Entity Factory und Prefab-Component-Vertrag vorbereiten](../engine/tasks/GPL.md#eng-942bb6b5)
WLD typed marker/Prefab source refs und CORE schema nutzen; GPL besitzt factory semantics; unsupported modes reject.

↳ [STU · P1 · GPL-10 · GPL-P10d · Interaction- und Scenario-Authoring in World/Diagnostics integrieren](../studio/tasks/GPL.md#stu-63211079)
World marker/interaction/scenario authoring an shared prefab and actual gameplay consumer, not editor-only state.

↳ [ENG · P0 · CORE-01 · CORE-P03a · Allgemeines readTextFile gegen Seek-/Größen-/Short-Read-Fehler härten](../engine/tasks/CORE.md#eng-984fca49)
Bounded Prototype/.match reader mit maximalen line/record/byte budgets und checked reads unterstützen; WLD-F16.

↳ [ENG · P1 · CORE-03 · CORE-P06a · Component Change Tracking und Mutation Epoch einführen](../engine/tasks/CORE.md#eng-c5e6f6d6)
World dirty hierarchy/object index/render extraction revision tracking; no unmarked mutable pointer change.

↳ [ENG · P1 · CORE-03 · CORE-P06b · Bounded Entity Command Buffers und deterministischen Structural Commit entwickeln](../engine/tasks/CORE.md#eng-c6e89418)
WorldInstance candidate spawn/instantiate and unload commits, stable persistent→runtime mapping, no partial entity/shape.

↳ [ENG · P1 · CORE-03 · CORE-P06c · World-lokale Entity-Hierarchie und Dirty Transform Evaluation schneiden](../engine/tasks/CORE.md#eng-33dd1ef3)
WLD authored parent IDs, keep-local/world and affine/shear contracts; CORE owns evaluation and world-local identity.

↳ [ENG · P1 · CORE-04 · CORE-P07a · Gemeinsame Handle-, Borrow-, Lease- und Retirement-Konventionen definieren](../engine/tasks/CORE.md#eng-18ba151c)
World/cell/mesh BVH leases and epoch/revision-safe retirement; GPU completion remains RND.

↳ [NEM · P1 · CORE-05 · CORE-P08d · Bestehenden Asset-jthread als gemeinsamen Job-/IO-Consumer pilotieren](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/CORE.md#nem-494bd76f)
Existing Nemisis jthread migration include cell scope/cancel and shared cache; do not publish stale world completion.

↳ [ENG · P1 · CORE-08 · CORE-P09a · Stabile Component Schema IDs und Property Reflection Registry entwickeln](../engine/tasks/CORE.md#eng-52df5ff5)
WLD typed authored components and prefab exposed properties, units/limits/read-only and validation; no automatic runtime handle serialization.

↳ [ENG · P1 · CORE-08 · CORE-P09b · Versionierte Component Serialization und Schema Migration bereitstellen](../engine/tasks/CORE.md#eng-e473ac1b)
WorldSchema v1–4 migration, stable authored IDs and source/gameplay/visual serialization profiles; preserve old schemas.

↳ [STU · P1 · CORE-10 · CORE-P10d · Entity Browser, Query Builder und Component Inspector in Studio integrieren](../studio/tasks/CORE.md#stu-ae3351ba)
World Outliner/Prefab Inspector uses public reflection/query, not backend-private ECS stores.

### 🧭 Neue Integrationsaufträge

↳ [ENG · P0 · WLD-00 · WLD-P01a · World-Verträge und Map-Inventar als reproduzierbare Baseline erfassen](../engine/tasks/WLD.md#eng-5f82c907)
WLD-T01/T02/T35; reproduzierbarer datierter Bericht, Counts gegen Fixtures und Quellen; keine ungeprüfte Performance-Behauptung.

↳ [ENG · P0 · WLD-01 · WLD-P02a · World-Schema- und Consumer-Capabilities explizit verhandeln](../engine/tasks/WLD.md#eng-8a00365f)
WLD-T01–04; Unsupported schema ohne Datenverlust; #128-/Pin-Aktualisierung nur nach eigenem Gate.

↳ [NEM · P0 · WLD-01 · WLD-P03b · Lore-Cooker von authored Working Copies und Publish-Pfaden entkoppeln](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/WLD.md#nem-51d9a9a3)
WLD-T18/T19; Originaldatei bleibt bei Teilcook/Failure bytegleich; keine fehlenden Artefakte in publizierter Revision.

↳ [ENG · P1 · WLD-04 · WLD-P09a · Gameplay-/Visual-World-Package und getrennte Revisionsverträge spezifizieren](../engine/tasks/WLD.md#eng-776a2f5e)
WLD-T19/T24/T33; manifest mismatch vor Playing erkennen; AST/SRV/NET Tasks bleiben kanonisch.

↳ [ENG · P1 · WLD-04 · WLD-P04f · Immutable WorldResource und transaktionale WorldInstance-Instanziierung schneiden](../engine/tasks/WLD.md#eng-c345af49)
WLD-T08/T23/T24/T36; keine veralteten handles oder partial world publication.

↳ [ENG · P1 · WLD-06 · WLD-P06d · Cell Residency und gemeinsame Asset-Leases über World-Lifecycle organisieren](../engine/tasks/WLD.md#eng-05094b47)
WLD-T23/T24/T36; kein premature free oder unbemerkter gameplay collider unload.

↳ [NEM · P0 · WLD-09 · WLD-P09d · Nemisis World-Package-Adapter und Gameplay-Fingerprint-Parität integrieren](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/WLD.md#nem-b645f5f8)
WLD-T24/T32/T33; client/server identische gameplay-relevante Inputs, ohne Render-Pflicht.

↳ [ENG · P0 · WLD-12 · WLD-P01b · World-Contract-, Cook-, Spatial- und Resource-Acceptance durchführen](../engine/tasks/WLD.md#eng-af3ecbf5)
G1–G8; keine Produktionsfreigabe ohne alle erforderlichen fachlichen Gates.

↳ [NEM · P0 · WLD-12 · WLD-P10b · Nemisis World- und 6v6-Consumer-Acceptance abnehmen](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/WLD.md#nem-8903ddff)
WLD-T24/T33–36; kein Freigabeversprechen bei fehlender Consumer-/Owner-Abnahme.

↳ [STU · P0 · WLD-12 · WLD-P10c · World Studio-to-Game-to-Server Roundtrip und Owner-Abnahme durchführen](../studio/tasks/WLD.md#stu-f389b34c)
WLD-T31–36; keine Desktop- oder Hardware-Abnahme aus statischer Prüfung ableiten.

### Quellen
[`engine/include/novacore/world/WorldDocument.hpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/include/novacore/world/WorldDocument.hpp) · [`engine/include/novacore/world/WorldDocument.hpp` · Consumer-Pin](https://github.com/YoungJibbit95/Novacore-Engine/blob/4957f2de14a10a8a49c74bc18d77e3904e5375bf/engine/include/novacore/world/WorldDocument.hpp) · [`cmake/novacore-revision.txt`](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/cmake/novacore-revision.txt) · [`game/src/net/MatchRules.cpp`](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/net/MatchRules.cpp) · [`tools/assets/cook_lore_maps.py`](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/tools/assets/cook_lore_maps.py) · [`docs/NOVACORE_STUDIO_LAUNCHER.md`](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/docs/NOVACORE_STUDIO_LAUNCHER.md)

---

<a name="kapitel-16"></a>

## 🎧 AUD · Integration & Revisionsregister

**Geplant** **Audit 06.12.2026**

### 🔬 Belegte Ausgangslage und Revisionskette

Engine `b1d639714f68d0d472e1cf8e9c56786522a390ef` · Game `2abcee7e51987c221c7bb60c9b6f2874d54ce116` · Game/UI-Pin `4957f2de14a10a8a49c74bc18d77e3904e5375bf` · Audit 06.12.2026. Nur Quellcode-/vorhandene CI-Evidenz, keine neue Implementierung, Geräte- oder Hörabnahme.

- Engine-Audio-Header und CPP sind auf Main und dem Game-Pin **bytegleich**: `AudioOutput.hpp` Blob `253e504ecf81dcf761dcdb0fb8534741096e1815`, `AudioOutput.cpp` Blob `0b5865fa7849234542309f0ed90511e84930484c`. Das bestätigt nur diese Dateien, nicht identische SDL-/Build-/Hardware-Konfigurationen.
- `nemisis_game_audio_tests` bestand in den veröffentlichten Headless-Job-Logs vom **04.12.2026** unter Ubuntu Clang (0,01 s) und Windows MSVC (0,04 s); beide Suites 59/59. Laufzeit des Tests ist keine Audiolatenz. Quellen: [CI Ubuntu Job 145109750763](https://github.com/YoungJibbit95/Nemisis/actions/runs/47352905805/job/145109750763) · [CI Windows Job 145109750548](https://github.com/YoungJibbit95/Nemisis/actions/runs/47352905805/job/145109750548).
- CMake registriert `nemisis_game_audio_tests` ohne `--device`. `deviceSmoke()` ist separater Testpfad: Open, vier Silence-Voices, gleichpriorisierte Ablehnung, höhere Priority, Play/Close/Reopen. Er wurde hier nicht neu ausgeführt; auch die CI-Nachweise bestätigen ihn nicht.
- Native Studio CI bleibt gesondert offen: [Run 47352905858](https://github.com/YoungJibbit95/Nemisis/actions/runs/47352905858), „Editor exited before construction“. Keine Audio-Ursache daraus ableiten.
- `vcpkg.json` deklariert miniaudio; Integrations-README beschreibt Paketverfügbarkeit, nicht laufenden Consumer. Kein produktiver miniaudio-, HRTF-, Acoustic- oder Voice-Chat-Consumer nachgewiesen. [`vcpkg.json`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/vcpkg.json) · [`docs/integrations/README.md`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/docs/integrations/README.md).

> **🔗 Ownership**
>
> CORE besitzt gemeinsame Queue/Lifetime/Job-Verträge; der zeitkritische Audio Callback bleibt AUD/Backend. AST besitzt Cook/Registry/Lease; PHY Surface/Query, WLD akustische Regionen, MOV/ANM Kontakt-/Action-Timing, NET/GPL semantische Events, SRV Headless. Keine konkurrierenden Systeme. Kein vorhandener Status geändert.

| Bereich | Vertrag |
| --- | --- |
| RND | Presentation Time, Frame Profiling und Diagnostics; Audio-Relevanz ist nicht Render Cone. |
| AST | SoundAsset/SoundEvent, Decoder, Cook/Recipe/DDC, Provenance, VFS, Leases/Streaming. |
| PHY | Bestätigte Contact Identity/Surface, akustische Query-Filter und read-only Snapshot. |
| MOV | Kontakt, Landing Impact, Ability/Loop Lifecycle, stabile Eye-/Look-Perspektive. |
| NET | Stable Event IDs, Prediction/Replay-Dedup, Remote Presentation, Delivery/Relevance. |
| SRV | Headless Events, kein Device, kein PCM/HRTF-Package-Zwang. |
| ANM | Foot Contact / Sync Marker, Action Timeline, Socket Pose. |
| GPL | Authority, Life/Action Identity, immutable Result Events. |
| CORE | Bounded Queues, Memory/Lease, Worker Lanes, Runtime Services und Diagnostics. |
| WLD | Environment/Acoustic Regions, Rooms/Portals, Cells und Bake-Revisions. |
| Studio | Dieselbe Runtime, AST/CORE Authoring und QA. |

### Native Integrationsaufgaben · vorhandene kanonische IDs

Die folgenden bestehenden Tasks wurden um je einen konkreten AUD-Consumer-Prüfschritt ergänzt. Ihre bisherigen Abhängigkeiten, Titel, Status, Fristen und ursprünglichen Subtasks bleiben erhalten. Die neuen AUD-Tasks referenzieren diese bestehenden IDs als Voraussetzungen; keine Rückkante auf neue Tasks.

### AST · Consumer-Verträge

↳ [ENG · P0 · AST-01 · AST-P02a · Checked Accessors und bounded File Reads](../engine/tasks/AST.md#eng-e7594006)
Audio-Dateiheader, kumuliertes Byte-/Framebudget und Short Read in gemeinsamen bounded Reader-Vertrag aufnehmen.

↳ [ENG · P0 · AST-03 · GUID, Revision und atomare Registry-Mounts einführen](../engine/tasks/AST.md#eng-73a3d481)
SoundAsset und SoundEvent mit stabiler AST GUID/Revision registrieren; keine Audio-Zweitregistry.

↳ [ENG · P0 · AST-03 · AST-P04 · Typisierten Dependency Resolver und Load Plans entwickeln](../engine/tasks/AST.md#eng-269226ed)
SoundEvent-, Bus-, Surface- und Clip-Dependencies validieren; Gameplay-/Visual-/Audio-Closure trennen.

↳ [ENG · P1 · AST-03 · Provenance-/Lizenz-Policy und Asset-Review-Vertrag entwerfen](../engine/tasks/AST.md#eng-a2aaf172)
Soundaufnahmen, Codec-/SDK-Pins, Impulse Responses und HRTF/SOFA-Dataset-Rechte gesondert nachweisen.

↳ [ENG · P0 · AST-04 · Bestehende Cooker in versionierte Rezepte und Build Graph integrieren](../engine/tasks/AST.md#eng-d5bcdb3e)
Audio Decode/Resample/Compression und Acoustic Bake als versionierte AST Rezepte anschließen.

↳ [ENG · P0 · AST-04 · Lokalen Derived Data Cache mit inkrementeller Invalidierung entwickeln](../engine/tasks/AST.md#eng-f0e79a9a)
Audio-Cook-Key aus Source Hash, Encoding, Rate/Channels, Loop-Metadata und Toolrevision bilden.

↳ [ENG · P1 · AST-05 · Material-/Shader-Asset-Cook und Surface-Type-Referenzen definieren](../engine/tasks/AST.md#eng-89dd22b8)
SurfaceTypeId auf SoundEvent-/AcousticMaterial-Referenzen abbildbar machen; Visual Roughness nicht als akustische Eigenschaft interpretieren.

↳ [ENG · P1 · AST-05 · Collision-/Surface-Cook-Vertrag für Render, Physics und Server](../engine/tasks/AST.md#eng-24e48618)
Gameplay Collision, Contact Surface und Acoustic Geometry separat deklarieren; unsichtbare Grenzen nicht automatisch akustisch blockierend.

↳ [ENG · P0 · AST-06 · Bounded VFS und asynchrones Range-Read-Interface entwickeln](../engine/tasks/AST.md#eng-6abdf634)
Audio Stream Range Read, Cancellation und Byte-Limits außerhalb des Mixers bereitstellen.

↳ [ENG · P0 · AST-06 · Versionierte Asset-Packages und Client-/Server-Closure pilotieren](../engine/tasks/AST.md#eng-adb82a30)
Server Closure enthält nur notwendige semantische Gameplay-Events; PCM/HRTF/Device und rein visuelle Acoustic Assets optional halten.

↳ [ENG · P0 · AST-07 · Typisierte Asset Handles, Revisionen und CPU-Leases entwickeln](../engine/tasks/AST.md#eng-dd651d0b)
Audio Voice-/DSP-Tail-Leases bis tatsächlichem Playback-Ende validieren.

↳ [ENG · P1 · AST-07 · Transaktionalen Reimport und Hot Reload mit Revision Swap entwickeln](../engine/tasks/AST.md#eng-b3510e93)
Sound Reimport/Revision Swap ohne dangling Voice/Decoder References prüfen.

↳ [NEM · P0 · AST-09 · AST-P06 · Game-Asset-Loading an gemeinsame Engine-Verträge migrieren](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/AST.md#nem-04d2ce63)
Nemisis Audio Assets über vorhandene AST Registry und sichere Load Plans konsumieren.

↳ [STU · P1 · AST-09 · Content Import Wizard und transaktionalen Reimport integrieren](../studio/tasks/AST.md#stu-c12af618)
Sound Import/Preview als AST Wizard Consumer integrieren, Source nicht überschreiben.

↳ [STU · P1 · AST-09 · Asset Inspector, Dependency Viewer und Thumbnail-Cache ausbauen](../studio/tasks/AST.md#stu-7e7de28b)
Sound Format, Frame Count, Loop Points, Rechte und tatsächlich residenten Payload anzeigen.

↳ [ENG · P1 · WLD-06 · WLD-P06c · World Cell Relevance und Prefetch als AST-Streaming-Consumer entwickeln](../engine/tasks/WLD.md#eng-cf7064da)
Audio Prefetch/Relevance unabhängig von Render Visibility organisieren.

### PHY · Consumer-Verträge

↳ [ENG · P1 · PHY-07 · Physics Material Registry und Surface Response aus AST anbinden](../engine/tasks/PHY.md#eng-df81c9b9)
SurfaceKind von SurfaceType/Acoustic Material trennen; Audio erhält bestätigte Contact Identity.

↳ [ENG · P1 · PHY-08 · Physics Hot Data, Query Scratch und Batch-Queries benchmarken](../engine/tasks/PHY.md#eng-5fbcd0c4)
Akustische Query-Arbeit außerhalb Callback budgetieren; gemeinsame read-only Spatial-/Collision-Verträge prüfen.

### MOV · Consumer-Verträge

↳ [NEM · P0 · MOV-04 · Bestätigte Stance Height und Landing Events in Nemisis übernehmen](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/MOV.md#nem-9a71f2a1)
Bestätigten Landing Impact und Support Surface vor Velocity Clip für AUD-Consumer publizieren.

↳ [NEM · P1 · MOV-08 · Camera Feel, FOV/ADS und Reduced-Motion Profile ausbauen](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/MOV.md#nem-92a725c2)
Audio Listener aus stabiler Eye Pose/Look-Richtung ableiten; Camera Bob/Shake-Policy explizit halten.

↳ [ENG · P1 · MOV-09 · Movement Events, Presentation Dedup und Animation-/Audio-Vertrag definieren](../engine/tasks/MOV.md#eng-fc60e4e4)
Footstep/Land/Ability Event ID, Side, Contact Surface, Intensity und Lifecycle an AUD übergeben; keine Cue-Dopplung.

↳ [NEM · P0 · MOV-11 · Movement Production Acceptance mit Input-, Camera-, Match- und Owner-Gates abnehmen](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/MOV.md#nem-9c8f3d71)
Movement-Acceptance um Loop-Cancel, Respawn und Audio-/Animation-Contact-Sync ergänzen.

### NET · Consumer-Verträge

↳ [NEM · P0 · NET-00 · NET-P01 · Historische 6v6-Baseline mit heutiger Revision wiederholen](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/NET.md#nem-801e51af)
6v6-Baseline mit separatem Audio Command-/Mixer-/Underrun-Trace wiederholen; keine CPU-Zeiten addieren.

↳ [ENG · P0 · NET-03 · Message Delivery Classes und getrennte ACK-Ebenen schneiden](../engine/tasks/NET.md#eng-6dc80feb)
Semantische Audio Events und optionale Voice Media Delivery getrennt budgetieren; keine PCM-Replication für normale Cues.

↳ [ENG · P1 · NET-03 · Geschützte Session-, Connection- und Epoch-Verträge integrieren](../engine/tasks/NET.md#eng-19ca9db9)
Voice Chat nur nach separater Privacy-/Team-/Capture-Freigabe in geschützte Session-Verträge integrieren.

↳ [NEM · P0 · NET-03 · Match Compatibility Manifest und Ready-/Lifecycle-Integration](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/NET.md#nem-5f802b07)
Gameplay-relevante Audio Event Schemas in Compatibility prüfen, persönliche Gains/HRTF und rein kosmetische Assets nicht unnötig koppeln.

↳ [ENG · P0 · NET-04 · Fractional Simulation Time und gemeinsame Presentation-/Command-Zeitreferenzen](../engine/tasks/NET.md#eng-f8cab6ad)
Remote Presentation Time an Audio Sample Clock abbilden; keine zweite autoritative Clock.

↳ [NEM · P0 · NET-05 · NET-P07b · Match Prediction auf gemeinsame Replay-/ACK-Verträge migrieren](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/NET.md#nem-5043cff8)
Pending Replay erzeugt keine neuen Playback-Events; nur neue bestätigte/predicted Actions an AUD.

↳ [NEM · P1 · NET-05 · Autoritative Gameplay Event IDs und Prediction-/Feedback-Dedup integrieren](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/NET.md#nem-281b54ec)
Audio Event Identity/Prediction-Dedup als konkreten Consumer abnehmen, Counter-Differenz nicht als Event-ID behandeln.

↳ [NEM · P1 · NET-06 · NET-P06b · Remote Root, Animation und Equipment auf eine Timeline bringen](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/NET.md#nem-1a21371b)
Remote Root/Action/Audio Event Time gemeinsam publizieren; Audio nicht an Camera Cone oder Skinning Cadence binden.

↳ [ENG · P1 · NET-07 · Network Entity-/Component-Registry und versionierte Owner-/Remote-Schemas](../engine/tasks/NET.md#eng-eeca9008)
Semantische Remote Audio Schema-Felder mit Source/Life und Event-Time typisieren; unnötige Positionsdaten vermeiden.

↳ [NEM · P1 · NET-07 · NET-P08c · Nemisis Match-Snapshots auf generische Replication migrieren](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/NET.md#nem-8c24caf5)
Audio Presentation Fields in vorhandene Replication aufnehmen, nicht separates Protokoll erfinden.

↳ [ENG · P1 · NET-08 · Connection Quality, Send Pacing und adaptive Snapshot Budgets](../engine/tasks/NET.md#eng-c46aafb8)
Optionalen Media Stream getrennt von kritischer Gameplay Delivery budgetieren.

↳ [NEM · P0 · NET-11 · NET-P10a · Bestehenden UDP-Impairment-Relay für reproduzierbare Profile ausbauen](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/NET.md#nem-ef396702)
Audio-Trace unter Packet Loss/Reorder/Jitter und verspäteten Snapshots als bestehende Relay-Regression ergänzen.

↳ [NEM · P0 · NET-12 · NET-P10d · Match/WAN/Fairness- und Langzeit-Abnahme durchführen](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/NET.md#nem-ab36ad4a)
WAN-/Fairness-Abnahme um räumliche Audio-Relevanz, Stereo-/HRTF-Fallback und Event-Konsistenz ergänzen.

### SRV · Consumer-Verträge

↳ [ENG · P0 · SRV-02 · SRV-P07a · Gemeinsames Simulation Timing Profile mit Sekunden-zu-Ticks-Vertrag](../engine/tasks/SRV.md#eng-6579f5ae)
Simulation Tick Time, Presentation Time und Audio Sample Clock als verschiedene Zeitdomänen führen.

↳ [ENG · P0 · SRV-04 · SRV-P03b · Process-, Match- und Session-Lifecycle mit validierten Transitionen trennen](../engine/tasks/SRV.md#eng-446cbe16)
World-/Match-Scope-Ende erzeugt Audio Cancellation/Retire, keine Device-Arbeit auf dem Server.

↳ [ENG · P1 · SRV-05 · SRV-P05a · Engine Target-Abhängigkeiten und Server-only Build-Grenzen schneiden](../engine/tasks/SRV.md#eng-3e317ec3)
Server-only Targets ohne Audio Device/SDK- oder PCM-Pflicht; semantische Event-Publication bleibt verfügbar.

↳ [ENG · P0 · SRV-12 · SRV-P05g · Server Runtime-, Scheduler- und unabhängige SDK-/Package-Gates abnehmen](../engine/tasks/SRV.md#eng-e6e28aaf)
Headless SDK Consumer mit optionalen Audio Dependencies und Null Sink prüfen.

### ANM · Consumer-Verträge

↳ [NEM · P0 · ANM-04 · ANM-P02b · Logische Character Animation und tatsächliche Clip-Zeit zusammenführen](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/ANM.md#nem-df47d112)
Gait-/Clip-Sync Marker an Audio weitergeben; visuelle Pose Cadence bestimmt keine akustische Event-Frequenz.

↳ [NEM · P1 · ANM-05 · ANM-P05e · Nemisis Locomotion-/Traversal-Pose-Policy an Movement States anbinden](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/ANM.md#nem-94bc8fab)
Bestätigte Movement-/Traversal-Phasen als Audio Loop Start/Update/Stop/Cancel nutzbar machen.

↳ [NEM · P0 · ANM-06 · ANM-P06c · Gemeinsame Body-/Arms-/Eye-/Equipment Pose Publication konsolidieren](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/ANM.md#nem-99a2caad)
Gemeinsame Eye-/Socket-Revision für Audio Listener/Emitter ohne kosmetische Gameplay-Mutation nutzen.

↳ [ENG · P1 · ANM-06 · ANM-P06d · Foot Contact, Pelvis Compensation und Support-relative IK entwickeln](../engine/tasks/ANM.md#eng-a76ecc1a)
Support-relative Foot Contact und bestätigte Surface Identity an Audio Consumer publizieren.

↳ [NEM · P1 · ANM-07 · ANM-P07c · Pose Library und gemeinsame Equipment Action Timeline integrieren](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/ANM.md#nem-ecea89c4)
Action Identity/Phase/Marker für SoundEvent Mapping und lokale/entfernte Perspective bereitstellen.

↳ [NEM · P1 · ANM-09 · ANM-P09b · ANM Consumer der gemeinsamen NET Presentation Timeline implementieren](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/ANM.md#nem-64f89cf9)
Audio Emitter und Remote Pose aus derselben Presentation-Time-Projektion versorgen.

↳ [STU · P1 · ANM-10 · ANM-P10b · Persistente Pose Library, Clip Timeline und Sync-/Event-Marker authoren](../studio/tasks/ANM.md#stu-068e3554)
Audio Event Marker mit stabiler ID und Runtime-Consumer statt isoliertem Studio Playback authoren.

### GPL · Consumer-Verträge

↳ [NEM · P0 · GPL-00 · GPL-P01a · Gemeinsame Gameplay-Baseline für Training, Private Match und Host erfassen](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/GPL.md#nem-50be4ffe)
Lokale und Match-Audio Event Inputs im gemeinsamen Gameplay Baseline Trace mit erfassen.

↳ [ENG · P0 · GPL-03 · GPL-P03c · Character-Archetype, Possession und Life-Generation-Vertrag schneiden](../engine/tasks/GPL.md#eng-8652600d)
Life Generation und Actor/World Identity für Audio Events und Loop Lifetime bereitstellen.

↳ [NEM · P0 · GPL-03 · GPL-P03d · Lokale Reset- und Match-Respawn-Operationen zusammenführen](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/GPL.md#nem-f18c2241)
Reset/Respawn invalidiert alte World-/Life-Voice-Scopes; UI/Music getrennt behandeln.

↳ [ENG · P1 · GPL-05 · GPL-P06a · Allgemeinen Ability Lifecycle mit validierten Activation Results entwickeln](../engine/tasks/GPL.md#eng-d645a23c)
Ability Activation/Cancel/Completion liefert Events für kontrollierte Audio-Loops.

↳ [NEM · P1 · GPL-05 · GPL-P06c · Bestehende Movement-Abilities schrittweise an gemeinsamen GPL-Lifecycle anbinden](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/GPL.md#nem-87322bb4)
Vorhandene Movement-Ability Cues als AUD-Consumer des gemeinsamen Lifecycle erhalten.

↳ [ENG · P0 · GPL-06 · GPL-P04c · Individuelle Item Instance IDs und Ownership-State definieren](../engine/tasks/GPL.md#eng-e84dfc0f)
Item Instance Identity mit Action Audio Events verknüpfen; keine Definition ID als individuelle Event-Identity.

↳ [NEM · P1 · GPL-06 · GPL-P07d · Gemeinsame Equipment View Models für Menü, HUD und Presentation bereitstellen](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/GPL.md#nem-a793ab41)
Bestätigte Action-/Presentation-Infos für Audio und UI aus derselben Definition beziehen.

↳ [ENG · P1 · GPL-08 · GPL-P08a · Typisierte Gameplay Result Events und immutable Commit Batches definieren](../engine/tasks/GPL.md#eng-d1c73144)
Audio konsumiert immutable typisierte Result Batches und erfindet keine Gameplay Outcomes.

↳ [NEM · P1 · GPL-09 · GPL-P09c · GPL-States und Events in vorhandene Prediction/Reconciliation integrieren](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/GPL.md#nem-b1abe8d7)
Prediction-/Confirmation-Event-Ablauf für Audio abnehmen; stummes Replay und stabile Event IDs.

### CORE · Consumer-Verträge

↳ [ENG · P1 · CORE-03 · CORE-P06c · World-lokale Entity-Hierarchie und Dirty Transform Evaluation schneiden](../engine/tasks/CORE.md#eng-33dd1ef3)
Listener-/Emitter-Transform aus gültiger gemeinsamer World-/Entity-Hierarchie bereitstellen.

↳ [ENG · P1 · CORE-04 · CORE-P07a · Gemeinsame Handle-, Borrow-, Lease- und Retirement-Konventionen definieren](../engine/tasks/CORE.md#eng-18ba151c)
Audio Voice/Emitter/Asset-/DSP-Tail-Handles und Retirement-Scopes in gemeinsamen Lifetime-Vertrag aufnehmen.

↳ [ENG · P1 · CORE-04 · CORE-P07b · CPU Memory Domains und Tracking Resource als gemeinsame Basis etablieren](../engine/tasks/CORE.md#eng-68e98823)
Resident Clips, Decoder, Mix Scratch und DSP Tail Memory als getrennte CPU-Domänen messen.

↳ [ENG · P1 · CORE-04 · CORE-P07c · Bounded Tick-/Frame-/Worker Scratch und Pool-/Page-Verträge implementieren](../engine/tasks/CORE.md#eng-d4d6f9a2)
Vorallokierte Audio Scratch-/Command-Budgets als eigenen zeitkritischen Scope vorsehen.

↳ [ENG · P1 · CORE-05 · CORE-P08a · Gemeinsame Job-Fassade und enkiTS-/Taskflow-Pilot benchmarken](../engine/tasks/CORE.md#eng-1832aa39)
Background Decode und Acoustic Jobs über gemeinsamen Scheduler; Device Callback bleibt backendgebunden.

↳ [ENG · P1 · CORE-05 · CORE-P08c · Critical/Background/IO-Lanes und Thread-Affinity trennen](../engine/tasks/CORE.md#eng-b9b59ae3)
Blocking Audio IO/Decode und Acoustic Worker außerhalb kritischer Simulation und Audio Callback planen.

↳ [ENG · P1 · CORE-06 · CORE-P06f · Generische bounded Command-/Event-/Snapshot-Übergabe definieren](../engine/tasks/CORE.md#eng-b695ac21)
Bounded Audio Command-/Snapshot-/Metrics-Übergabe, Producer-Ownership und Overflow Policy abdecken.

↳ [ENG · P0 · CORE-07 · CORE-P04b · Tick-/Presentation-Kontexte und Client-Phasen kompatibel trennen](../engine/tasks/CORE.md#eng-9a59dc87)
Audio Sample Clock Mapping und Listener/Emitter Publication als Client Presentation Phase einplanen.

↳ [ENG · P0 · CORE-07 · CORE-P04c · Threadsicheren Application Stop und exception-safe Lifecycle sicherstellen](../engine/tasks/CORE.md#eng-0f5666b1)
Audio Callback/Worker sicher beenden, bevor DSP/Assets zerstört werden; Reopen außerhalb Callback.

↳ [ENG · P1 · CORE-07 · CORE-P04d · Runtime Service Registry und Startup-/Shutdown-Dependencies organisieren](../engine/tasks/CORE.md#eng-c076a1cd)
Audio Service optional initialisieren und in Dependency-/Shutdown-Reihenfolge integrieren.

↳ [ENG · P0 · CORE-08 · CORE-P03e · ConfigRegistry Last Known Good und transaktionale Publication einführen](../engine/tasks/CORE.md#eng-98b3b884)
AudioSettings und Mixer Candidate Revisions transaktional validieren und Last Known Good behalten.

↳ [ENG · P1 · CORE-08 · CORE-P09a · Stabile Component Schema IDs und Property Reflection Registry entwickeln](../engine/tasks/CORE.md#eng-52df5ff5)
SoundEvent, Bus, Spatial, Acoustic Material und Region Schemas mit editierbaren Properties typisieren.

↳ [ENG · P1 · CORE-09 · CORE-P10a · Core-/ECS-Buildgrenzen und öffentliche Backend-Fassade vorbereiten](../engine/tasks/CORE.md#eng-6a0def20)
AudioEngine-Fassade mit privaten Backend-Abhängigkeiten; Null/Offline ohne Device prüfen.

↳ [ENG · P1 · CORE-10 · CORE-P10b · Gemeinsame Trace-/Metrics-API und CPU Critical Path messen](../engine/tasks/CORE.md#eng-1fb8628e)
Audio Block P50/P95/P99/max, Queue, DSP, Underrun und physische Loopback-Latenz separat erfassen.

↳ [ENG · P1 · CORE-10 · CORE-P10c · Strukturierte Logs, Error-Kategorien und bounded Sinks entwickeln](../engine/tasks/CORE.md#eng-40169011)
Audio Callback schreibt keine synchronen Logs; bounded Metrics/Diagnostics an Service übergeben.

↳ [STU · P1 · CORE-10 · CORE-P10e · Memory Inspector, Job Timeline und System Graph in Diagnostics integrieren](../studio/tasks/CORE.md#stu-5efcc7e3)
Audio Voice/Bus/Device/Queue Trace in bestehende Diagnostics integrieren, keine fiktiven Live-Werte.

↳ [ENG · P0 · CORE-12 · CORE-P01c · Core-/ECS-Contract, Benchmark, Sanitizer und SDK-Acceptance durchführen](../engine/tasks/CORE.md#eng-ca416fc3)
Audio-Adapter auf Core Lifetime, Queue und Memory-Budget inklusive geeigneter Sanitizer-Tests prüfen.

### WLD · Consumer-Verträge

↳ [ENG · P1 · WLD-04 · WLD-P06a · World-Cook-Rezepte und fachliche Dependency-/Invalidierungsregeln festlegen](../engine/tasks/WLD.md#eng-e7e7445a)
Acoustic Bake als fachliches WLD/AST Recipe mit Geometry/Material/SDK-Hash definieren.

↳ [ENG · P1 · WLD-04 · WLD-P09a · Gameplay-/Visual-World-Package und getrennte Revisionsverträge spezifizieren](../engine/tasks/WLD.md#eng-776a2f5e)
Acoustic/Audio Package getrennt von Gameplay Collision; rein kosmetischer Bake ändert Gameplay-Hash nicht automatisch.

↳ [ENG · P1 · WLD-05 · WLD-P05a · World-Bounds-Index und statische/räumliche Membership-Verträge definieren](../engine/tasks/WLD.md#eng-96b21e4d)
Audio Relevance und Acoustic Geometry Queries aus gemeinsamen Bounds/World IDs ableiten.

↳ [ENG · P1 · WLD-06 · WLD-P06b · World-Cell-Schema, eindeutige Owner- und Overlap-Referenzen entwickeln](../engine/tasks/WLD.md#eng-5a77b6a5)
Audio Emitter/Probe Owner Cell und überlappende Referenzen eindeutig halten.

↳ [ENG · P1 · WLD-06 · WLD-P06c · World Cell Relevance und Prefetch als AST-Streaming-Consumer entwickeln](../engine/tasks/WLD.md#eng-cf7064da)
Audio Prefetch/Relevance unabhängig von Render Visibility organisieren.

↳ [ENG · P1 · WLD-06 · WLD-P06d · Cell Residency und gemeinsame Asset-Leases über World-Lifecycle organisieren](../engine/tasks/WLD.md#eng-05094b47)
Audio Cell Eviction beendet nicht gemeinsam geleaste Clips/Probe-Daten anderer Cells.

↳ [ENG · P2 · WLD-07 · WLD-P07d · Room-/Portal- und konservative Visibility-Metadaten als Kandidat prüfen](../engine/tasks/WLD.md#eng-ef326fb2)
Room-/Portal-IDs auch für akustische Verbindungen nutzbar machen; akustische und visuelle Policy getrennt.

↳ [ENG · P1 · WLD-08 · WLD-P08c · Typed Environment-, Light- und Surface-Regionen als World-Verträge entwickeln](../engine/tasks/WLD.md#eng-f81f8311)
Environment/Surface/Room Regions mit AcousticMaterial- und SoundEvent-Referenzen erweitern.

↳ [NEM · P1 · WLD-08 · WLD-P08e · Nysa-Biome und Lore Environment Profiles datengetrieben migrieren](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/WLD.md#nem-bb258076)
Nysa-Environment als datengesteuerten Audio-Ambience-Consumer vorbereiten.

↳ [NEM · P1 · WLD-11 · WLD-P06f · Nysa als komplexen World-Cell-/Terrain-/Render-Pilot migrieren](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/WLD.md#nem-10b73d3e)
Nysa-Pilot um Audio Emitter, akustischen Raum und relevante Cell Residency ergänzen.

↳ [NEM · P1 · WLD-11 · WLD-P09f · Helion als zweiten World-Package- und Multiplayer-Consumer prüfen](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/WLD.md#nem-d1565fe4)
Helion als zweiten Acoustic-/Remote-Audio-Consumer prüfen.

↳ [STU · P1 · WLD-10 · WLD-P06g · World Cell-, Cook- und Residency-Inspector in Diagnostics integrieren](../studio/tasks/WLD.md#stu-2e7c0d73)
Audio Asset-/Probe-Residency und Emitter Counts im World Cell Inspector anzeigen.

↳ [STU · P1 · WLD-10 · WLD-P08g · Environment-, Light- und Surface-Regions in bestehende World-Inspector-Panels integrieren](../studio/tasks/WLD.md#stu-72c532ca)
Acoustic Regions, Emitter und Room Profile im vorhandenen Environment-/World-Inspector authoren.

↳ [STU · P0 · WLD-10 · WLD-P10a · Abgestufte World Validation und Preview Snapshot Playtest bereitstellen](../studio/tasks/WLD.md#stu-1bc03887)
Audio Definition/Revision und sichere Preview Scope in abgestufte World Validation aufnehmen.

↳ [NEM · P0 · WLD-12 · WLD-P10b · Nemisis World- und 6v6-Consumer-Acceptance abnehmen](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/WLD.md#nem-8903ddff)
Map-/6v6-Acceptance um getrennte Audio-CPU-/Device-/Hörtest-Lane ergänzen.

↳ [STU · P0 · WLD-12 · WLD-P10c · World Studio-to-Game-to-Server Roundtrip und Owner-Abnahme durchführen](../studio/tasks/WLD.md#stu-f389b34c)
Studio Audio Roundtrip mit tatsächlich konsumierter Sound Definition prüfen; native UI-Abnahme nicht aus CPU-CI ableiten.

### STU · Consumer-Verträge

↳ [STU · P0 · Native Owner-/HiDPI-Abnahme durchführen](../studio/tasks/BASE.md#stu-01348655)
Audio Preview/Device-Lifetime und native Audio-Controls in Owner-/HiDPI-Abnahme einbeziehen.

↳ [STU · Entscheidung · Starter-Katalog & Rechte-Inventar](../studio/tasks/BASE.md#stu-93cf8dda)
Audio-Quellen, Sample Libraries, IR- und HRTF-Datasets mit eigenen Lizenz-/Provenance-Nachweisen aufnehmen.

### Priorisierte erste AUD-Gates

↳ [ENG · P0 · AUD-00 · AUD-P01a · AudioOutput-Baseline und Offline-/Device-Diagnostik erfassen](../engine/tasks/AUD.md#eng-45c1446c)
AUD-T01–05, T06–08: Baseline reproduzierbar, keine behauptete Hardwareabnahme aus Headless-CI.

↳ [NEM · P0 · AUD-00 · AUD-P01b · Lokale und Match-Audio-Cues und Replay-Differenzen inventarisieren](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/AUD.md#nem-d40a32e9)
AUD-T11–16, T21–25: konkrete Trace-Fixtures mit erwarteten Event-IDs und Status.

↳ [ENG · P0 · AUD-01 · AUD-P02a · Audio Event Request als typisierten Consumer gemeinsamer Gameplay-Events definieren](../engine/tasks/AUD.md#eng-edc58c6e)
AUD-T11–16: eindeutige Event-Identität, kein zweiter Gameplay-Event-Bus.

↳ [ENG · P0 · AUD-02 · AUD-P03c · Allgemeine AudioEngine-Fassade und Null-/Offline-Backend bereitstellen](../engine/tasks/AUD.md#eng-9ef30fbf)
AUD-T01–05, T09: optionale Audio-Hardware, stabile Fassade, kein SDL-/SDK-Typ im Gameplay.

↳ [ENG · P0 · AUD-03 · AUD-P04c · Bounded Audio Command Queue und Echtzeit-Ownership umsetzen](../engine/tasks/AUD.md#eng-0e6f016a)
AUD-T16, T34: bounded Workload, keine Blockierung der autoritativen Simulation durch Mixer.

↳ [ENG · P0 · AUD-03 · AUD-P04d · Audio Device State Machine und Formatwechsel im neuen Backend integrieren](../engine/tasks/AUD.md#eng-96bee80a)
AUD-T03–05, T15: reproduzierbare Recovery ohne Hänger oder Replay alter One-shots.

↳ [ENG · P1 · AUD-07 · AUD-P07a · Gemeinsamen Surface-Audio-Contact-Vertrag definieren](../engine/tasks/AUD.md#eng-28b309d9)
AUD-T22–24: korrekte gemeinsame Surface Identity, kein Audio-eigener Physics State.

↳ [NEM · P1 · AUD-10 · AUD-P09e · Remote Audio Events in vorhandene NET-/GPL-Presentation-Verträge integrieren](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/AUD.md#nem-435c104c)
AUD-T12–16, T21: gemeinsame Timeline und keine doppelte Replication.

↳ [STU · P0 · AUD-12 · AUD-P10g · Audio Studio-to-Game-Roundtrip und native Owner-Abnahme durchführen](../studio/tasks/AUD.md#stu-9c036666)
AUD-T35–36: kein grünes UI-/Hardware-Gate allein durch statische Workspace-Validierung.

### Quellen & Keywords (AUD)

[`engine/src/platform/AudioOutput.cpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/platform/AudioOutput.cpp) · [`engine/include/novacore/platform/AudioOutput.hpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/include/novacore/platform/AudioOutput.hpp) · [`game/src/audio/GameAudio.cpp`](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/audio/GameAudio.cpp) · [`game/include/nemisis/audio/GameAudio.hpp`](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/include/nemisis/audio/GameAudio.hpp) · [`cmake/novacore-revision.txt`](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/cmake/novacore-revision.txt) · [`cmake/novacore-ui-revision.txt`](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/cmake/novacore-ui-revision.txt) · [CI Ubuntu Job 145109750763](https://github.com/YoungJibbit95/Nemisis/actions/runs/47352905805/job/145109750763) · [CI Windows Job 145109750548](https://github.com/YoungJibbit95/Nemisis/actions/runs/47352905805/job/145109750548) · [`vcpkg.json`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/vcpkg.json) · [`docs/integrations/README.md`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/docs/integrations/README.md) · [`tools/world_editor/CMakeLists.txt`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/CMakeLists.txt)

Keywords: AUD, Audio Engine, Events, Sample Clock, Voice Lifetime, Surface Audio, Spatialization, HRTF, Acoustics, Mixer, Studio.

---

[Weiter zu Teil 2](Revisionsregister-2.md)
