# ⚙️ Development Log · Engine

[Gemeinsame Integration](../../README.md) · [NovaCore Engine](../README.md) · [Nemisis](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/README.md) · [NovaCore Studio](../../studio/README.md)

Nexus-Export vom 12. Dezember 2026 · [Aktueller Abgleich](../../README.md)

Datierte Messwerte und Fortschrittsanzeigen gelten für den jeweiligen Quellstand. Die verlinkten Aufgaben enthalten die Voraussetzungen und Abnahmekriterien.

<!-- Nexus note e1caa07c-1208-5bc9-9de6-c73c803b606f · 2026-12-07T09:36:04.950Z -->

- [📌 Revisionsstand · 5. Dezember 2026](#kapitel-1)
- [🎨 2. Dezember · KCC, Renderer und Ressourcen](#kapitel-2)
- [📦 4. Dezember · Import und Motor-Replays](#kapitel-3)
- [🔗 4.–5. Dezember · Studio und nächste Grenze](#kapitel-4)
- [📅 05.12.2026 · Renderer Deep Dive (Planung, keine Implementierung)](#kapitel-5)
- [📅 05.12.2026 · Asset & Content Pipeline Deep Dive (Planung, keine Implementierung)](#kapitel-6)
- [✍️ Neuen Devlog-Eintrag erfassen](#kapitel-7)
- [📅 05.12.2026 · Fachanalyse 03 – Physics & Collision](#kapitel-8)
- [📅 05.12.2026 · Fachanalyse 04 / MOV Planning](#kapitel-9)
- [📚 Quellen & Belege](#kapitel-10)
- [📅 NET · Analyse- und Planungscheckpoint](#kapitel-11)
- [📅 06.12.2026 · Fachanalyse 06 — Dedicated Server Technology](#kapitel-12)
- [📅 06.12.2026 · Fachanalyse 07 — Advanced Animation & Rigging](#kapitel-13)
- [🎮 Bereich 08 · Advanced Gameplay Framework](#kapitel-14)
- [📅 06.12.2026 · GPL-Audit und Planungsübergabe](#kapitel-15)
- [📅 06.12.2026 · CORE-Audit und Planungsstand (Novacore)](#kapitel-16)
- [📅 06.12.2026 · Fachanalyse 10 – World & Level Technology](#kapitel-17)
- [🎧 AUD · Devlog & Quellcode-/CI-Nachweise](#kapitel-18)
- [📅 07.12.2026 · Fachanalyse 12 · STU in Nexus dokumentiert](#kapitel-19)

> **🛠️ Fachanalyse 12 · STU ergänzt**
>
> 12/14 Fachbereiche analysiert und dokumentiert; kein Engine-Fertigstellungsgrad. Neuer STU-Abschnitt weiter unten. 45 neue native Tasks offen. Frühere Fachwidgets bleiben historische Momentaufnahmen.

> **🎧 Fachanalyse 11 · AUD ergänzt**
>
> 11/14 Fachbereiche analysiert und dokumentiert; kein Engine-Fertigstellungsgrad. Neuer AUD-Abschnitt weiter unten. 52 neue native Tasks offen; frühere Fachwidgets bleiben historische Momentaufnahmen.

> **🗺️ Fachanalyse 10 · WLD ergänzt**
>
> 10/14 Fachbereiche analysiert und dokumentiert; kein Engine-Fertigstellungsgrad. WLD-Abschnitt in dieser Note weiter unten. Alle neuen Tasks offen; frühere Fachwidgets bleiben historische Momentaufnahmen.

**Technische Entwicklung · PRs, Revisionen und Contract-Nachweise** · Stand **5. Dezember 2026**

- **Dokumentierte Merge-Aufgaben** · 6
- **GitHub-Abgleich** · 05.12.2026
- **Freigaben** · separat prüfen

**Historie**  **Merge belegt**  **Abnahme separat**

- **02.12** · LOD/PBR/Culling, KCC und Ressourcen
- **04.12** · glTF, Scissor, Replay und Jolt-Parität
- **05.12** · Studio #128 Engine-main; Consumer-Pin prüfen

> **🌐 Fachanalyse 05 · NET jetzt dokumentiert**
>
> Neuer NET-Abschnitt weiter unten. 5 von 14 Bereichen analysiert und dokumentiert; kein Engine-Fertigstellungsgrad. Frühere RND-/AST-/PHY-/MOV-Statuswidgets sind historische Momentaufnahmen. Alle neuen NET-Aufgaben sind offen.

> **🎮 Fachanalyse 08 · GPL ergänzt**
>
> 8/14 Fachbereiche analysiert und dokumentiert. Kein Engine-Fertigstellungsgrad. Neuer GPL-Abschnitt weiter unten; alle neuen Aufgaben offen. Frühere Fachwidgets bleiben historische Momentaufnahmen.

---

<a name="kapitel-1"></a>

## 📌 Revisionsstand · 5. Dezember 2026

Main `b1d639714f68d0d472e1cf8e9c56786522a390ef`. Neuester Merge #128 (Studio-Grip-/Mesh-Kollision); Nemisis-Pin `4957f2de14a10a8a49c74bc18d77e3904e5375bf`. Keine offenen PRs im abgerufenen Stand; Issue #6 offen.

---

<a name="kapitel-2"></a>

## 🎨 2. Dezember · KCC, Renderer und Ressourcen

- 02.12: KCC unter Plattform (#99), LOD (#104), Material (#105), Culling (#107), Sweep-Optimierung (#109), Jolt/Vulkan-Lifetimes (#110), Offline Cooks (#111), optional Ozz/Rigify (#112), optional VMA Upload-Cache (#113) gemergt.

### 📎 Belegte Merge-Aufgaben

↳ [ENG · Done · KCC unter Plattform und Rampen](../tasks/BASE.md#eng-a3150862)
[#99](https://github.com/YoungJibbit95/Novacore-Engine/pull/99) gemergt; historischer Contract-Nachweis im Bugregister.

↳ [ENG · Done · LOD aus transformierten Bounds](../tasks/BASE.md#eng-c0557c3d)
[#104](https://github.com/YoungJibbit95/Novacore-Engine/pull/104) gemergt. Vorhandene Indexstufen nach Mesh-Grenzen, Instanzmaßstab und Entfernung; visuelle Akzeptanz separat.

↳ [ENG · Done · PBR authored Basisfarbe](../tasks/BASE.md#eng-5c084fb9)
[#105](https://github.com/YoungJibbit95/Novacore-Engine/pull/105) gemergt. Visuelle Vergleichsaufnahmen noch separat führen.

↳ [ENG · Done · Weltbox-Culling](../tasks/BASE.md#eng-691c83fd)
[#107](https://github.com/YoungJibbit95/Novacore-Engine/pull/107) gemergt. Sichtgrenzen und Schattenwerfer als eigene QA behandeln.

---

<a name="kapitel-3"></a>

## 📦 4. Dezember · Import und Motor-Replays

- 04.12: typed glTF accessors (#118), UI scissor (#120), Motor-Tickbudget (#121), Paritätsdoku (#122), Texture-Transform-Index (#123), modulare Replays (#124) gemergt.

### 📎 Belegte Merge-Aufgaben

↳ [ENG · Done · glTF Accessors & Material-Transform-Index](../tasks/BASE.md#eng-7fa48a5c)
[#118](https://github.com/YoungJibbit95/Novacore-Engine/pull/118), [#123](https://github.com/YoungJibbit95/Novacore-Engine/pull/123) gemergt. Recovery: 17/17 Dependency-light je Build, SDK und GLTF_TRACE-Parität für Accessor-Slice.

↳ [ENG · Done · Motor-Tickbudget & Replay-Module](../tasks/BASE.md#eng-2b826b1c)
[#121](https://github.com/YoungJibbit95/Novacore-Engine/pull/121), [#124](https://github.com/YoungJibbit95/Novacore-Engine/pull/124) gemergt; generische Simulation und reproduzierbare Replays.

---

<a name="kapitel-4"></a>

## 🔗 4.–5. Dezember · Studio und nächste Grenze

- 04.–05.12: World-/Studio-Features #125–128 in Engine-main; separat im Studio-Devlog.

- Nächste technische Grenze laut Recovery: Scene-Node-Hierarchie und Matrixauswertung.

---

<a name="kapitel-5"></a>

## 📅 05.12.2026 · Renderer Deep Dive (Planung, keine Implementierung)

- **Quellcode-Audit** · Engine main b1d6397, Nemisis main 2abcee7
- **Befund** · Blockierende Mesh-/Texture-Transfers, Request-Budget statt Byte/Zeit, CPU Draws
- **Plan** · RND-00–08 mit Foundation vor Streaming, GPU Scene und Grafikfeatures
- **Nächster Schritt** · Vorhandene Nysa-Baseline und B3/B4/B5/B6-Messaufgaben; danach kleinste Slices

**Revisionen:** Engine `b1d639714f68d0d472e1cf8e9c56786522a390ef`, Game `2abcee7e51987c221c7bb60c9b6f2874d54ce116`. Beide Produktionspins laut vorhandenem Revisionsregister `4957f2de14a10a8a49c74bc18d77e3904e5375bf`; vor Ausführung erneut prüfen. Kein neuer Build, keine lokale Hardwaremessung, keine Änderung an Repositories. Einige verlinkte historische Game-Reports waren im aktuellen Game-main nicht abrufbar; die 59,86 MiB sind nur die dokumentierte historische Beobachtung aus Engine-PROGRESS.

**Entscheidungsvorschläge:** Clustered Forward+, schrittweise modularisieren, stabile öffentliche API; asynchrone Uploads + Residency zuerst, RT/Meshlets als optionale Piloten. Zielbudget und Hardwareklassen sind Annahmen, nicht Ergebnis. Native Tasks stehen in der bestehenden Roadmap; bisherige historische Merge-Tasks bleiben unverändert.

---

<a name="kapitel-6"></a>

## 📅 05.12.2026 · Asset & Content Pipeline Deep Dive (Planung, keine Implementierung)

- **Quellcode-Audit** · Main Engine b1d6397 und Nemisis 2abcee7 erneut abgefragt; bestehende Renderer-Planung erhalten.
- **Importer-Befund** · Node-Normalen, checked ranges, Root-URI, Instancing und CubicSpline-Approximation identifiziert.
- **Cook-/Runtime-Befund** · Offline meshoptimizer/KTX/FBX/MaterialX und Ozz vorhanden; vollständiger KTX2-Load/DDC/VFS/Packages nicht nachgewiesen.
- **Consumer-Befund** · Game jthread/StopToken beim Loading vorhanden; Editor Browser/Preview und Variant-Kopien untersucht.
- **Planung** · AST-00–10 und sechs erste AST-P-Slices dokumentiert; gemeinsame RND-02/03/04-Tasks wiederverwendet.

**Ergebnis:** 27 zusätzliche offene AST-Arbeitspakete; vorhandene Status, RND-Aufgaben und Revisionsregister unverändert im Sinn des belegten Status. Neuer Task-Scope ergänzt relevante gemeinsame RND-Tasks, keine doppelte Streaming-Implementierung. Keine neuen Commits, Merge-Claims, Builds, Fuzz-/GPU-/Import-Benchmarks oder Produktionspin-Änderungen. Lokale Agent-Arbeit nicht sichtbar. Nächster Schritt: AST-00 Baseline, AST-P01 Normals und AST-P02 bounded import in kleinen isolierten Slices.

↳ [ENG · P0 · AST-01 · AST-P01 · Node-Normalen und Transformketten korrigieren](../tasks/AST.md#eng-b5676c68)
Nächster konkreter Correctness-Slice nach bestehendem Scene-Node-Vertrag.

↳ [ENG · P0 · AST-00 · CPU-Import-, Cooker- und Asset-Baseline erfassen](../tasks/AST.md#eng-a0cc50c6)
Reproduzierbare CPU-/Cook-/Asset-Messungen, verknüpft mit Nysa/RND-00.

---

<a name="kapitel-7"></a>

## ✍️ Neuen Devlog-Eintrag erfassen

**Datum / Paket:** …

**Vorher → Nachher:** …

**PR / Branch / SHA und Consumer-Pin:** …

**Test / Preset / Gerät / Ergebnis:** …

**Offene Abnahme / nächste Aktion:** …

> **📋 Felder für einen vollständigen Eintrag**
>
> Datum · Modul · Contract · PR/SHA · Testpreset/Logs · Consumer/Pins · offene Lifetime-/GPU-/Review-Gates · nächste Aktion.

- **Aktiver Scope** · Issue #6
- **Nächste Importgrenze** · Scene Nodes / Matrix
- **Separate Studio-Historie** · #108, #117, #125–128

### ✅ Eintrag abschließen

- [ ] PR und exakte Revision verlinkt
- [ ] Vorher/Nachher mit echten Belegen dokumentiert
- [ ] Offene Tests und Abhängigkeiten benannt
- [ ] Nächsten konkreten Schritt festgelegt

---

<a name="kapitel-8"></a>

## 📅 05.12.2026 · Fachanalyse 03 – Physics & Collision

**Quellcode-Audit** **Keine Codeänderung**

- **Bestand** · Engine b1d6397, Game 2abcee7 erneut abgefragt; KCC, Jolt adapter, game paths, existing tests
- **Befunde** · PHY-F01–F09 + F10–F18 zusätzliche Prüfpunkte; Codebeobachtung ≠ reproduzierter Fehler
- **Entwurf** · PHY-00–11, A/B/C backend comparison, shared queries, collision assets, jobs, acceptance
- **Nächste Umsetzung** · Baseline / Correctness und bestehende Replays; danach staged adoption, noch offen

Historische `PHYSICS_ADOPTION.md`-Nachweise und bestehende Tests erhalten; keine aktuelle CI-Ausführung, keine neuen Benchmarks oder neuen PRs. Testcode dokumentiert Curb-Referenz 4,000 vs 3,865 m, nicht neu gemessen. Keine Änderung der Produktionspins. Quellcode-Fakten und Planungsziele stehen in Development, Roadmap, Bugregister und QA.

↳ [ENG · P0 · PHY-00 · Query- und Tick-Kosten im echten KCC/6v6 messen](../tasks/PHY.md#eng-16e1c113)
Neue Baseline, nicht bereits ausgeführt.

↳ [ENG · P1 · KCC/Jolt/Sandbox-Regression prüfen](../tasks/BASE.md#eng-bfb8e6c0)
Vorhandenes KCC/Jolt/Sandbox-Regression-Gate weiterführen.

---

<a name="kapitel-9"></a>

## 📅 05.12.2026 · Fachanalyse 04 / MOV Planning

**Analyse dokumentiert**  **Implementierung und Abnahme offen**

**Quelle:** Quellcode-Audit an [Engine main b1d6397](https://github.com/YoungJibbit95/Novacore-Engine/commit/b1d639714f68d0d472e1cf8e9c56786522a390ef) und [Nemisis main 2abcee7](https://github.com/YoungJibbit95/Nemisis/commit/2abcee7e51987c221c7bb60c9b6f2874d54ce116) in vorangegangener Bereich-04-Analyse; SDL3 offizielle API-Referenzen. Hier dokumentiert: Engine-Motor-Verträge, Input Snapshot/Event Queue, SDL lifecycle, Fixed-Step-Loop, generische Profile/Events, RND/AST/PHY-Grenzen. Keine neuen Builds/Benchmarks/Controller-Tests, keine GitHub-Änderungen oder Status-/Pin-Migration. Historische Devlogs bleiben unverändert.

- **05.12.2026** · veröffentlichte Revisionen und tatsächliche MOV-/Input-/Camera-/Match-Implementierungen analysiert
- **05.12.2026** · neue MOV-Roadmap, native Tasks, Befunde, QA-Gates und Integrationsverträge dokumentiert
- **Nächster Gate** · Baseline und Repro-Traces auf exakt kompatibler Engine/Game-Version; keine Produktionsabnahme bisher

**Native Arbeitspakete dieses Projektbereichs:** 12 neu (alle offen). Gemeinsame Tasks verknüpft statt dupliziert. Vorhandene RND-/AST-/PHY-Planungen und historische Merge-Belege erhalten.

↳ [NEM · P0 · MOV-00 · MOV-P01 · Movement-/Input-/Camera-Baseline mit echten Tick-Traces erfassen](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/MOV.md#nem-82340e6a)
Auf unverändertem Build die vorhandenen Replays und Dev-Range-Routen erfassen. Tickweise Input-ID/Alter, gewünschte/Pre-Collision/Confirmed Velocity, Mode/Support, Ability-Timer, Collision-Korrektur, Kamera-Pose und Profile-Hash aufzeichnen. Separat Legacy Floor, authored und Match vergleichen. Baseline ohne Tuningänderung.

↳ [ENG · P0 · MOV-08 · MOV-P02c · Pre-Simulation-Input-Phase und Catch-up-Timing-Vertrag integrieren](../tasks/MOV.md#eng-eef2b91b)
Kompatiblen onPollInput / PreSimulation-Callback hinzufügen, Input Pump vor anstehenden Ticks; Events anhand Zeitstempel den richtigen Tick-Intervallen zuordnen. Optionaler later pump für Presentation. Client Catch-up/Recovery von autoritativem Server-Tick trennen; PHY-08 besitzt Substep-Policy, Core später gemeinsame Scheduler. Keine heimlichen Server tick skips.

↳ [ENG · P0 · MOV-02 · Generisches Movement Framework auf PHY Desired Motion / Resolved Collision aufbauen](../tasks/MOV.md#eng-d1d900a6)
Kompatible Engine-API für MovementIntent, MovementProfile, MotorState, desired motion und bestätigte Bewegung. Reusable operation math und Extension Points für Spiel-Policy; Physics bleibt Geometrie/Support/clearance. Kein zweiter KCC. Bestehende Engine Sandbox- und Installed-SDK-Consumer als Adapter erhalten.

↳ [ENG · P0 · MOV-09 · MOV-P07a · Versioniertes, validiertes Movement Profile Asset definieren](../tasks/MOV.md#eng-baf0d5d9)
Canonical profile schema mit eindeutigen SI-Einheiten, schema/revision/hash, bounds/finite/cross-field checks, ability refs und tickrate. Seconds in Authoring, kanonische Tick deadlines mit dokumentierter rounding policy. AST Registry/Hot Reload nutzen; last-known-good bei Fehler. Keine neuen Defaults ohne Freigabe.

---

<a name="kapitel-10"></a>

## 📚 Quellen & Belege

- [docs/recovery/PROGRESS.md](https://github.com/YoungJibbit95/Novacore-Engine/blob/main/docs/recovery/PROGRESS.md)
- [docs/recovery/ROADMAP.md](https://github.com/YoungJibbit95/Novacore-Engine/blob/main/docs/recovery/ROADMAP.md)
- [docs/architecture/MODULAR_ARCHITECTURE.md](https://github.com/YoungJibbit95/Novacore-Engine/blob/main/docs/architecture/MODULAR_ARCHITECTURE.md)
- [docs/01_ENGINE_ARCHITECTURE.md](https://github.com/YoungJibbit95/Novacore-Engine/blob/main/docs/01_ENGINE_ARCHITECTURE.md)
- [docs/02_RENDERER_VULKAN.md](https://github.com/YoungJibbit95/Novacore-Engine/blob/main/docs/02_RENDERER_VULKAN.md)
- [docs/03_ECS_ENTITIES.md](https://github.com/YoungJibbit95/Novacore-Engine/blob/main/docs/03_ECS_ENTITIES.md)
- [docs/08_NETCODE.md](https://github.com/YoungJibbit95/Novacore-Engine/blob/main/docs/08_NETCODE.md)
- [docs/09_SERVER_ARCHITECTURE.md](https://github.com/YoungJibbit95/Novacore-Engine/blob/main/docs/09_SERVER_ARCHITECTURE.md)
- [docs/12_ASSET_PIPELINE_STREAMING.md](https://github.com/YoungJibbit95/Novacore-Engine/blob/main/docs/12_ASSET_PIPELINE_STREAMING.md)
- [docs/13_TESTING_ACCEPTANCE.md](https://github.com/YoungJibbit95/Novacore-Engine/blob/main/docs/13_TESTING_ACCEPTANCE.md)
- [docs/wiki/Home.md](https://github.com/YoungJibbit95/Novacore-Engine/blob/main/docs/wiki/Home.md)
- [#99](https://github.com/YoungJibbit95/Novacore-Engine/pull/99)
- [#104](https://github.com/YoungJibbit95/Novacore-Engine/pull/104)
- [#105](https://github.com/YoungJibbit95/Novacore-Engine/pull/105)
- [#107](https://github.com/YoungJibbit95/Novacore-Engine/pull/107)
- [#118](https://github.com/YoungJibbit95/Novacore-Engine/pull/118)
- [#123](https://github.com/YoungJibbit95/Novacore-Engine/pull/123)
- [#121](https://github.com/YoungJibbit95/Novacore-Engine/pull/121)
- [#124](https://github.com/YoungJibbit95/Novacore-Engine/pull/124)

- [Engine Audit-Revision](https://github.com/YoungJibbit95/Novacore-Engine/commit/b1d639714f68d0d472e1cf8e9c56786522a390ef)
- [Game Audit-Revision](https://github.com/YoungJibbit95/Nemisis/commit/2abcee7e51987c221c7bb60c9b6f2874d54ce116)

- [Engine Audit](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/assets/GltfDocument.cpp)
- [Offline Asset Technology](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/cmake/AssetTechnology.cmake)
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

---

<a name="kapitel-11"></a>

## 📅 NET · Analyse- und Planungscheckpoint

**06.12.2026 · Bereich 05 dokumentiert (read-only Audit).** Engine main `b1d639714f68d0d472e1cf8e9c56786522a390ef`; Nemisis main `2abcee7e51987c221c7bb60c9b6f2874d54ce116`; Nemisis Engine-/UI-Pins separat gelesen: beide `4957f2de14a10a8a49c74bc18d77e3904e5375bf`. Keine Repins, keine Commits, keine neuen Builds/WAN-/Security-/Owner-Tests.

- **22.11.2026** · Historischer dokumentierter 12-Client lokaler Benchmark (nicht neu ausgeführt)
- **02.12.2026** · Recovery dokumentiert frühere 46 non-GPU Consumer Tests, nicht heutige Revision
- **05./06.12.2026** · veröffentlichte Codebasis gelesen; NET-F01–18, NET-00–12 und NET-T01–24 geplant
- **06.12.2026** · native Workspace-Dokumentation · 20 neue lokale NET-Tasks

> **🔍 Evidenz getrennt halten**
>
> Historischer Benchmark, tatsächlicher Quellcode und neue Engineering-Ziele sind drei verschiedene Ebenen. Alle neuen Tasks todo, keine neuen Termine/Statusfreigaben.

**Nächster Fokus:** Trace, Transport-/Command-Vertrag und gemeinsame PHY/MOV-Schnittstellen.

↳ [ENG · P0 · NET-00 · NET-P01 · Packet-/Command-/Snapshot-Trace und Network-Metriken etablieren](../tasks/NET.md#eng-74e479b8)
NET-P01 · Packet-/Command-/Snapshot-Trace und Network-Metriken etablieren

↳ [ENG · P0 · NET-01 · NET-P02a · Command Sequence, Target Tick und Deadline-Vertrag](../tasks/NET.md#eng-412261b0)
NET-P02a · Command Sequence, Target Tick und Deadline-Vertrag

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

---

<a name="kapitel-12"></a>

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

- **Neue native Tasks Novacore** · 18
- **SRV-Phasen gesamt** · 13
- **Aktuelle Abnahmen** · offen
- **Nächster Fokus** · Baseline, Scheduler, Headless Runtime und Match-Lifecycle

↳ [ENG · P0 · SRV-00 · SRV-P01a · Deadline-, Tick- und Clock-Telemetrie definieren](../tasks/SRV.md#eng-5bb76e9b)
Gemeinsame kanonische Aufgabe; SRV ergänzt den Server-Consumer und dessen Abnahme, kein neues Konkurrenzsystem.

↳ [NEM · P0 · SRV-00 · SRV-P01b · Server-Ressourcenbaseline und System-Slices erfassen](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/SRV.md#nem-9b86fe40)
Gemeinsame kanonische Aufgabe; SRV ergänzt den Server-Consumer und dessen Abnahme, kein neues Konkurrenzsystem.

↳ [ENG · P0 · SRV-01 · SRV-P02a · Novacore Server-Scaffold als tickbasierten Headless Smoke korrigieren](../tasks/SRV.md#eng-a91d1c42)
Gemeinsame kanonische Aufgabe; SRV ergänzt den Server-Consumer und dessen Abnahme, kein neues Konkurrenzsystem.

↳ [ENG · P0 · SRV-01 · SRV-P02b · Generische Dedicated Runtime mit Simulation Delegate entwickeln](../tasks/SRV.md#eng-ecf5761f)
Gemeinsame kanonische Aufgabe; SRV ergänzt den Server-Consumer und dessen Abnahme, kein neues Konkurrenzsystem.

↳ [NEM · P0 · SRV-01 · SRV-P03a · HostedRound mechanisch in Runtime-, Match- und Transport-Verantwortungen schneiden](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/SRV.md#nem-d028d569)
Gemeinsame kanonische Aufgabe; SRV ergänzt den Server-Consumer und dessen Abnahme, kein neues Konkurrenzsystem.

↳ [ENG · P0 · SRV-02 · SRV-P02c · Absoluten Fixed-Tick Scheduler mit bounded Catch-up entwickeln](../tasks/SRV.md#eng-8755321e)
Gemeinsame kanonische Aufgabe; SRV ergänzt den Server-Consumer und dessen Abnahme, kein neues Konkurrenzsystem.

↳ [ENG · P0 · SRV-04 · SRV-P03b · Process-, Match- und Session-Lifecycle mit validierten Transitionen trennen](../tasks/SRV.md#eng-446cbe16)
Gemeinsame kanonische Aufgabe; SRV ergänzt den Server-Consumer und dessen Abnahme, kein neues Konkurrenzsystem.

↳ [NEM · P0 · SRV-12 · SRV-P01c · Server Production Readiness, Capacity/Soak/Recovery und Owner-Gates abnehmen](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/SRV.md#nem-c9fdbf0f)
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

<a name="kapitel-13"></a>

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

### 📈 Historische Messungen · nicht aktueller Release-Benchmark

**18.10.2026 — Project FPS Candidate**, Ryzen 5 5500 GCC13.2/Ninja Release, Engine `a687c8816fbcc8a7f4d313cf092c6dc17a59f8f7`, Walk(1_24), 20 warmup + 120 samples, ohne laufendes Game. CPU sampling/global/skin inklusive allocations/validation, ohne import/IO/GPU. Pinned alter Vulkan payload 8 floats pro vertex, heute 10 floats; nicht vermischen.

| Asset | Vertices | Triangles | Prims | Skin slots / pose nodes | CPU Median / P95 ms | historische pos+normal / GPU payload B |
| --- | ---: | ---: | ---: | ---: | ---: | ---: |
| Original | 78.456 | 108.582 | 7 | 706 / 709 | 9,428 / 11,919 | 1.882.944 / 2.510.592 |
| Arms | 9.536 | 15.942 | 2 | 81 / 84 | 0,968 / 1,563 | 228.864 / 305.152 |
| Body | 40.532 | 53.682 | 5 | 57 / 60 | 2,289 / 3,350 | 972.768 / 1.297.024 |

Arms+Body 50.068 vertices, ca. 36,2% weniger als Original. Berichteter 0-m-Subset-Drift gilt nur geprüften Samples (bind, clip 0/37/83%). Keine allgemeine Qualitäts-/Hardware-Garantie. Quelle: [First Person Recovery L149–194](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/docs/recovery/FIRST_PERSON_RECOVERY.md#L149-L194).

**20.11.2026 — Fixed-step catch-up Debug** auf Ryzen 5 5500 + RTX 3070 Ti, 1280×720, Engine `50eb844`, Project rifle/materials/Jolt props, andere Builds gleichzeitig aktiv, 12 warmup + 60 samples.

| Debug workload | FPS Mean | Median Frame | P95 Frame |
| --- | ---: | ---: | ---: |
| vorher, mehrfach je catch-up | 1,65 | 596,86 ms | 630,96 ms |
| sichtbare Pose einmal je Bedarf | 13,34 | 63,41 ms | 82,17 ms |

Bericht: 315 physics ticks, 71 poses in 72 frames, beide meshes 71 updates, 71 hand solves erreichbar. Keine isolierte Runtime-Zeit und kein heutiger Release-FPS-Nachweis. Current pendingAnimationSeconds/coalescing erhalten. Quelle: [Progress L191–208](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/docs/recovery/PROGRESS.md#L191-L208).

**18.10.2026 — Project affine hand adapter** (Review base `78bf2b7`, Engine `a687c8816fbcc8a7f4d313cf092c6dc17a59f8f7`): historisch 42/42 CPU CTests, 24 real bind/clip-phase/world-transform cases. 1-mm/0,5° target tolerances, vier Pässe im heutigen Code, invalid rollback und bounded unreachable. Historischer Review-Stand, keine neue visuelle Abnahme. [Progress L1260–1285](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/docs/recovery/PROGRESS.md#L1260-L1285).

- **Neue native Tasks Novacore** · 24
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

<a name="kapitel-14"></a>

## 🎮 Bereich 08 · Advanced Gameplay Framework

**Stand: Analyse 06.12.2026, Planung offen.** Audit 06.12.2026 · Novacore `b1d639714f68d0d472e1cf8e9c56786522a390ef` · Nemisis `2abcee7e51987c221c7bb60c9b6f2874d54ce116` · Game-Consumer-Pin `4957f2de14a10a8a49c74bc18d77e3904e5375bf` (aus bisherigen Pin-Prüfungen; Engine main ≠ Consumer).

- **Neue Tasks in Novacore** · 20
- **GPL gesamt** · 47 Tasks · 20 Befunde · 30 Regressionen
- **Neue GPL-Tasks erledigt** · 0/47 · Status-Momentaufnahme

- **GPL · neue Tasks Novacore (0/20)** · 0 %

**Keine neuen Builds, Gameplay-Replays, Performance-/WAN-/Owner-Abnahmen.** Bestehende Nachweise und Status bleiben erhalten.

<a name="kapitel-15"></a>

## 📅 06.12.2026 · GPL-Audit und Planungsübergabe

- **Analyse** · Tatsächliche Engine-/Game-Quellen, Configs, Gameplay Consumer und Tests untersucht
- **Dokumentation** · Native GPL-Tasks, Risk Register, Testmatrix und Canvas-Verknüpfungen ergänzt
- **Offen** · Implementierung, neue Builds/Replays, Performance/Owner- und Studio-Abnahme

**Nachweis:** Audit 06.12.2026 · Novacore `b1d639714f68d0d472e1cf8e9c56786522a390ef` · Nemisis `2abcee7e51987c221c7bb60c9b6f2874d54ce116` · Game-Consumer-Pin `4957f2de14a10a8a49c74bc18d77e3904e5375bf` (aus bisherigen Pin-Prüfungen; Engine main ≠ Consumer).

Engine: generisches Gameplay-Subsystem nicht nachgewiesen; ECS, ConfigRegistry, World/Asset-Verträge vorhanden. Definition/Instance/System und GPL API als Vorschlag.

**Keine Repository-Änderung, kein Merge, kein neuer Test, kein neuer Live-Status.**

↳ [ENG · P0 · GPL-12 · GPL-P01d · Gameplay Framework Contract und Headless SDK Acceptance abnehmen](../tasks/GPL.md#eng-16ac0c02)
GPL-T01–30 relevante Engine-Contracts; keine Hardware-/Owner-Abnahme erfinden.

**Quellen (gepinnt):**
- [engine/src/core/ConfigRegistry.cpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/core/ConfigRegistry.cpp)
- [engine/include/novacore/core/ConfigRegistry.hpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/include/novacore/core/ConfigRegistry.hpp)
- [game/src/weapons/WeaponSystem.cpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/weapons/WeaponSystem.cpp)
- [CMakeLists.txt](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/CMakeLists.txt)
- [game/include/nemisis/weapons/WeaponTypes.hpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/include/nemisis/weapons/WeaponTypes.hpp)
- [game/include/nemisis/player/PlayerComponents.hpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/include/nemisis/player/PlayerComponents.hpp)
- [game/include/nemisis/movement/MovementTech.hpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/include/nemisis/movement/MovementTech.hpp)
- [game/include/nemisis/movement/MovementSystem.hpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/include/nemisis/movement/MovementSystem.hpp)
- [engine/include/novacore/ecs/World.hpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/include/novacore/ecs/World.hpp)
- [game/src/net/MatchSimulation.cpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/net/MatchSimulation.cpp)
- [game/include/nemisis/net/FacilityMatch.hpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/include/nemisis/net/FacilityMatch.hpp)
- [engine/src/ecs/World.cpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/ecs/World.cpp)
- [game/include/nemisis/weapons/WeaponAttachments.hpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/include/nemisis/weapons/WeaponAttachments.hpp)
- [game/src/dev/DevRangeSession.cpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/dev/DevRangeSession.cpp)
- [game/src/player/PlayerHealth.cpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/player/PlayerHealth.cpp)
- [game/src/net/MatchRules.cpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/net/MatchRules.cpp)
- [game/src/weapons/WeaponSimulation.cpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/weapons/WeaponSimulation.cpp)
- [game/include/nemisis/player/PlayerInputCommand.hpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/include/nemisis/player/PlayerInputCommand.hpp)
- [game/src/weapons/WeaponAttachments.cpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/weapons/WeaponAttachments.cpp)
- [game/src/GameApp.cpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/GameApp.cpp)
- [engine/include/novacore/world/WorldDocument.hpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/include/novacore/world/WorldDocument.hpp)
- [game/src/world/AuthoredWorld.cpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/world/AuthoredWorld.cpp)
- [game/include/nemisis/player/PlayerHealth.hpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/include/nemisis/player/PlayerHealth.hpp)
- [game/include/nemisis/net/MatchRules.hpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/include/nemisis/net/MatchRules.hpp)
- [game/src/net/SnapshotMessages.cpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/net/SnapshotMessages.cpp)
- [game/src/net/FacilityMatchCodec.cpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/net/FacilityMatchCodec.cpp)
- [tools/world_editor/CMakeLists.txt](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/CMakeLists.txt)
- [docs/recovery/ROADMAP.md](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/docs/recovery/ROADMAP.md)
- [cmake/FacilityMatch.cmake](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/cmake/FacilityMatch.cmake)

**GPL Keywords:** `gameplay` · `GPL` · `character` · `abilities` · `attributes` · `effects` · `inventory` · `interaction` · `authority` · `studio` · `QA`

---

<a name="kapitel-16"></a>

## 📅 06.12.2026 · CORE-Audit und Planungsstand (Novacore)

Audit 06.12.2026 · Engine Main `b1d639714f68d0d472e1cf8e9c56786522a390ef` · Game Main `2abcee7e51987c221c7bb60c9b6f2874d54ce116` · beide Nemisis-Pins `4957f2de14a10a8a49c74bc18d77e3904e5375bf`. Codebasis der unmittelbar vorausgegangenen Fachanalyse; keine neue Implementierung oder Testausführung. Vor Arbeit erneut Revisionen/Consumer prüfen.

- **Analyse** · Tatsächliche Core/ECS/IO/Config/Threading- und Consumer-Implementierungen gelesen
- **Plan** · CORE-F01–24, CORE-00–12, CORE-P01–10, CORE-T01–34 dokumentiert
- **Umsetzung** · Alle neuen Aufgaben offen, bestehende Status unverändert
- **Abnahme** · Neue Benchmarks, Sanitizer, Worker-/SDK-/Game-/Studio-Gates noch offen

**Nachweis:** Core/ECS bestehen aus den beschriebenen kleinen CMake-registrierten Modulen; tatsächlicher Code belegt World Identity, lazy Store creation, fixed dt, parser und IO-Risiken. Vorhandene Engine Ubuntu Headless 22/22 + installed SDK 1/1 bleiben frühere CI-Nachweise, keine aktuelle neue CORE-Abnahme.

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

**Vorhandene CI-Links:** [Engine Headless](https://github.com/YoungJibbit95/Novacore-Engine/actions/runs/47498348281) · [Game Headless](https://github.com/YoungJibbit95/Nemisis/actions/runs/47352905805) · [Studio Roundtrip](https://github.com/YoungJibbit95/Nemisis/actions/runs/47352905858).

↳ [ENG · P0 · CORE-12 · CORE-P01c · Core-/ECS-Contract, Benchmark, Sanitizer und SDK-Acceptance durchführen](../tasks/CORE.md#eng-ca416fc3)
CORE-T01–34; reproduzierbare Core-Evidenz, gemessene Kapazitäts-/Memory-/Performancegrenzen, keine fiktiven Ergebnisse.

**Nächster Review:** exakte Revisionen, Status und konkrete neue Test-/Messdateien ergänzen; keine GitHub- oder Pin-Schreibaktion ohne Freigabe.

**CORE Keywords:** `CORE` · `devlog` · `source audit` · `revision` · `open gates`

---

**🏷️ Keywords:** `Novacore` · `engine` · `devlog` · `docs`

---

<a name="kapitel-17"></a>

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

**Neu dokumentiert:** 24 WLD-Befunde (einschließlich F23 Source Protection und F24 bewusst approximierte Terrain-Collision), 13 Phasen, 10 Agent-Packages, 36 geplante Regressionstests. 27 neue native Tasks in Novacore; alle offen. Keine neuen Repo-Änderungen, Builds, Cooks, Benchmarks oder Editor-Starts.

- **Analyse** · Tatsächliche Source/Map/Metadata/CI-Logs ausgewertet
- **Planung** · WLD-Integration und native Abhängigkeiten dokumentiert
- **Nächster Schritt** · Baseline / Correctness und bestehende CI-Blocker reproduzieren

### Quellen
[`engine/include/novacore/world/WorldDocument.hpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/include/novacore/world/WorldDocument.hpp) · [`game/include/nemisis/dev/GreyboxWorld.hpp`](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/include/nemisis/dev/GreyboxWorld.hpp) · [`configs/maps/frontier-yard.world.json`](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/configs/maps/frontier-yard.world.json) · [`assets/generated/lore_maps/map_nysa_core.metadata.json`](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/assets/generated/lore_maps/map_nysa_core.metadata.json) · [`engine/src/world/WorldDocument.cpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/world/WorldDocument.cpp) · [`engine/src/world/WorldJson.cpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/world/WorldJson.cpp) · [`cmake/novacore-revision.txt`](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/cmake/novacore-revision.txt) · [`game/src/world/AuthoredWorld.cpp`](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/world/AuthoredWorld.cpp) · [`engine/src/render/CameraCulling.hpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/render/CameraCulling.hpp) · [`engine/src/assets/StaticWorldMesh.cpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/assets/StaticWorldMesh.cpp) · [`engine/src/render/vulkan/passes/mesh/MeshDrawMath.hpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/render/vulkan/passes/mesh/MeshDrawMath.hpp) · [`tools/world_editor/viewport/MeshPicking.cpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/viewport/MeshPicking.cpp) · [`tools/world_editor/construction/RoomTool.cpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/construction/RoomTool.cpp) · [`tools/world_editor/construction/WallTool.cpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/construction/WallTool.cpp) · [`tools/world_editor/tests/EditorContracts.cpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/tests/EditorContracts.cpp) · [`tests/world/authored_world_tests.cpp`](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/tests/world/authored_world_tests.cpp) · [`tools/assets/cook_lore_maps.py`](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/tools/assets/cook_lore_maps.py) · [`game/src/net/MatchRules.cpp`](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/net/MatchRules.cpp) · [`game/src/net/LoreMatchLayout.cpp`](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/net/LoreMatchLayout.cpp) · [`engine/src/render/vulkan/passes/mesh/MeshPass.cpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/render/vulkan/passes/mesh/MeshPass.cpp) · [`tools/world_editor/assets/WorldMeshResources.cpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/assets/WorldMeshResources.cpp) · [`engine/src/render/SpatialIndexRanges.hpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/render/SpatialIndexRanges.hpp) · [`engine/src/render/vulkan/resources/mesh/GpuMeshUpload.cpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/render/vulkan/resources/mesh/GpuMeshUpload.cpp) · [`tools/assets/lore_maps/geometry.py`](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/tools/assets/lore_maps/geometry.py) · [`engine/src/assets/AssetStreamer.cpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/assets/AssetStreamer.cpp) · [`game/src/GameApp.cpp`](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/GameApp.cpp) · [`engine/include/novacore/assets/AssetStreamer.hpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/include/novacore/assets/AssetStreamer.hpp) · [`engine/include/novacore/render/Renderer.hpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/include/novacore/render/Renderer.hpp) · [`engine/include/novacore/render/WorldMeshDraw.hpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/include/novacore/render/WorldMeshDraw.hpp) · [`game/src/dev/DevRangeRenderScene.cpp`](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/dev/DevRangeRenderScene.cpp) · [`engine/src/render/vulkan/passes/world/WorldBoxPass.cpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/render/vulkan/passes/world/WorldBoxPass.cpp) · [`engine/src/render/visibility/GeometryLod.hpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/render/visibility/GeometryLod.hpp) · [`tools/assets/lore_maps/nysa_terrain.py`](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/tools/assets/lore_maps/nysa_terrain.py) · [`tools/assets/lore_maps/nysa_biome.py`](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/tools/assets/lore_maps/nysa_biome.py) · [`tools/assets/lore_maps/field_kit.py`](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/tools/assets/lore_maps/field_kit.py) · [`cmake/Tests.cmake`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/cmake/Tests.cmake)

Historische Logs unverändert. Nächste Fachanalyse: 11 – Advanced Audio Engine.

---

<a name="kapitel-18"></a>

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

29 neue native Novacore-Tasks, jeweils fünf konkrete Subtasks. Die neue Planung enthält 24 AUD-Befunde, 36 geplante Regressionen und 13 Phasen. Kanonische fachübergreifende Aufgaben weiterverwendet. Kein Engine-Code, Repo, Nutzerkalender oder vorhandener Status verändert. Keine neue Build-/Device-/Hörmessung; alle neuen Gate-Tasks offen.

↳ [ENG · P0 · AUD-00 · AUD-P01a · AudioOutput-Baseline und Offline-/Device-Diagnostik erfassen](../tasks/AUD.md#eng-45c1446c)
AUD-T01–05, T06–08: Baseline reproduzierbar, keine behauptete Hardwareabnahme aus Headless-CI.

↳ [ENG · P0 · AUD-12 · AUD-P01d · Audio Engine Contract-, Device- und Real-time-Soak-Gates abnehmen](../tasks/AUD.md#eng-0ddfb433)
Production Gate: Offline Contracts, Device Functionality und Performance einzeln belegt; optionale HRTF nur bei tatsächlicher Abnahme.

### Quellen & Keywords (AUD)

[`engine/src/platform/AudioOutput.cpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/platform/AudioOutput.cpp) · [`engine/include/novacore/platform/AudioOutput.hpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/include/novacore/platform/AudioOutput.hpp) · [`game/src/audio/GameAudio.cpp`](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/audio/GameAudio.cpp) · [`game/include/nemisis/audio/GameAudio.hpp`](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/include/nemisis/audio/GameAudio.hpp) · [`tests/game_audio_tests.cpp`](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/tests/game_audio_tests.cpp) · [`CMakeLists.txt`](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/CMakeLists.txt) · [CI Ubuntu Job 145109750763](https://github.com/YoungJibbit95/Nemisis/actions/runs/47352905805/job/145109750763) · [CI Windows Job 145109750548](https://github.com/YoungJibbit95/Nemisis/actions/runs/47352905805/job/145109750548) · [miniaudio Manual](https://miniaud.io/docs/manual/) · [Steam Audio C API](https://valvesoftware.github.io/steam-audio/doc/capi/)

Keywords: AUD, Audio Engine, Events, Sample Clock, Voice Lifetime, Surface Audio, Spatialization, HRTF, Acoustics, Mixer, Studio.

---

<a name="kapitel-19"></a>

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

↳ [STU · P0 · STU-00 · STU-P01b · SDL-/X11-Startup-Abbruch des nativen Construction-Gates diagnostizieren](../../studio/tasks/STU.md#stu-a1b082a7)
STU-T01–03: reproduzierbarer grüner vollständiger Native-Lauf; kein Beweis eines Wall-/Room-Algorithmusfehlers aus dem bisherigen Abbruch.

↳ [STU · P0 · STU-00 · STU-P01c · Studio Capability- und Revisions-Preflight vor Authoring ergänzen](../../studio/tasks/STU.md#stu-1d0b022a)
STU-T04–05: inkompatibler Consumer sichtbar abgelehnt; kein automatischer Repin.

### 🔗 Quellen und Keywords · STU

Fachanalyse 06.12.2026 · Engine `b1d639714f68d0d472e1cf8e9c56786522a390ef` · Game `2abcee7e51987c221c7bb60c9b6f2874d54ce116` · beide Game/UI-Pins `4957f2de14a10a8a49c74bc18d77e3904e5375bf`. Dokumentation 07.12.2026.

[`tools/world_editor/CMakeLists.txt`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/CMakeLists.txt) · [`tools/world_editor/app/EditorApplication.cpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/app/EditorApplication.cpp) · [`tools/world_editor/document/EditorSession.hpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/document/EditorSession.hpp) · [`tools/world_editor/document/WorldFile.cpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/document/WorldFile.cpp) · [`tools/world_editor/ui/studio/StudioUi.cpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/ui/studio/StudioUi.cpp) · [`tools/world_editor/ui/studio/StudioDrawData.cpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/ui/studio/StudioDrawData.cpp) · [`tools/world_editor/ui/studio/ImGui.cmake`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/ui/studio/ImGui.cmake) · [`tools/world_editor/workspaces/StudioWorkspace.hpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/workspaces/StudioWorkspace.hpp) · [`tools/studio/Run-StudioValidation.py`](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/tools/studio/Run-StudioValidation.py) · [`docs/NOVACORE_STUDIO_LAUNCHER.md`](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/docs/NOVACORE_STUDIO_LAUNCHER.md) · [`docs/ui/UI_ROADMAP.md`](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/docs/ui/UI_ROADMAP.md) · [Native CI](https://github.com/YoungJibbit95/Nemisis/actions/runs/47352905858/job/145109749214)

Keywords: STU, Studio, Editor, Document, Transactions, ImGui, Preview, RmlUi, Runtime Roundtrip, Native QA.
