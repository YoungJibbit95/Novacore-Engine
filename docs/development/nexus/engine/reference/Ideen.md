# ⚙️ Owner-Ideen · unveränderte Originalformulierungen

[Gemeinsame Integration](../../README.md) · [NovaCore Engine](../README.md) · [Nemisis](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/README.md) · [NovaCore Studio](../../studio/README.md)

Nexus-Export vom 12. Dezember 2026 · [Aktueller Abgleich](../../README.md)

Datierte Messwerte und Fortschrittsanzeigen gelten für den jeweiligen Quellstand. Die verlinkten Aufgaben enthalten die Voraussetzungen und Abnahmekriterien.

<!-- Nexus note 5f7465d3-2318-5956-9494-dda7c86976e9 · 2026-12-07T09:36:04.950Z -->

- [📐 LOD & Culling](#kapitel-1)
- [🎨 Render Pipeline](#kapitel-2)
- [🔬 Research & Priorisierung](#kapitel-3)
- [🧭 Erweiterung der beiden Owner-Ideen · Renderer-Fachplan](#kapitel-4)
- [🔬 Asset Technology · Research und Entscheidungspunkte](#kapitel-5)
- [✍️ Neue Idee erfassen](#kapitel-6)
- [💡 PHY · Research, Architekturentscheidungen und späterer Bedarf](#kapitel-7)
- [💡 MOV · Architektur- und Research-Entscheidungen](#kapitel-8)
- [📚 Quellen & Belege](#kapitel-9)
- [💡 NET · Architekturentscheidungen und Research](#kapitel-10)
- [💡 SRV · Ideen & noch offene Entscheidungen · 06.12.2026](#kapitel-11)
- [💡 ANM · Ideen & offene Entscheidungen · 06.12.2026](#kapitel-12)
- [🎮 Bereich 08 · Advanced Gameplay Framework](#kapitel-13)
- [💡 GPL · Forschungs- und Designentscheidungen](#kapitel-14)
- [💡 CORE Research · offene Technologieentscheidungen](#kapitel-15)
- [💡 WLD · Ideen & Evaluation](#kapitel-16)
- [🎧 AUD · Ideenparkplatz & Technologie-Evaluation](#kapitel-17)
- [💡 STU · Evaluationskandidaten und Owner-Entscheidungen · Novacore](#kapitel-18)

> **🛠️ Fachanalyse 12 · STU ergänzt**
>
> 12/14 Fachbereiche analysiert und dokumentiert; kein Engine-Fertigstellungsgrad. Neuer STU-Abschnitt weiter unten. 45 neue native Tasks offen. Frühere Fachwidgets bleiben historische Momentaufnahmen.

> **🎧 Fachanalyse 11 · AUD ergänzt**
>
> 11/14 Fachbereiche analysiert und dokumentiert; kein Engine-Fertigstellungsgrad. Neuer AUD-Abschnitt weiter unten. 52 neue native Tasks offen; frühere Fachwidgets bleiben historische Momentaufnahmen.

> **🗺️ Fachanalyse 10 · WLD ergänzt**
>
> 10/14 Fachbereiche analysiert und dokumentiert; kein Engine-Fertigstellungsgrad. WLD-Abschnitt in dieser Note weiter unten. Alle neuen Tasks offen; frühere Fachwidgets bleiben historische Momentaufnahmen.

**Renderqualität, Performance und nachvollziehbare Owner-Entscheidungen** · Stand **5. Dezember 2026**

- **Originale Owner-Ideen** · 2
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

## 📐 LOD & Culling

`IDEA-0EB1DFF3F650` · **Wartet auf Freigabe**

> Intelligentes und schnelleres performance und Look optimiertes LOD und Culling System einbauen

**Owner-Status:** wartet auf Freigabe des weiteren Plans.

**Teilumsetzung:** #104 LOD aus transformierten Bounds, #107 Weltbox-Culling gemergt.

**Nächster Vorschlag:** identische Nysa-Kamerafahrt (Tag/Nacht), Draws, Indizes/Dreiecke, CPU-/GPU-Zeit; skalierte Instanzen, Nah/Fern-Übergänge, Sichtgrenzen und Schattenwerfer vergleichen. Erst danach weitere Optimierung priorisieren.

### ✅ Vorgeschlagene Abnahme

- [ ] Identische Nysa-Kamerafahrt Tag/Nacht dokumentieren
- [ ] Draws, Indizes/Dreiecke und CPU-/GPU-Zeit vergleichen
- [ ] Skalierte Instanzen, Übergänge, Sichtgrenzen und Schattenwerfer prüfen

### 🧭 Entscheidung

↳ [ENG · Entscheidung · Owner-Idee LOD/Culling weiter schneiden](../tasks/BASE.md#eng-5dbac5ee)
IDEA-0EB1DFF3F650: vorhandene #104/#107 und Vergleichsbelege auswerten. Nur verbleibende belegte Lücke zur Freigabe vorschlagen, keine erneute Umsetzung bereits gemergter Features.

---

<a name="kapitel-2"></a>

## 🎨 Render Pipeline

`IDEA-57869FC6F967` · **Wartet auf Freigabe**

> Render Pipeline optimieren und viel bessere und hochwertigere vielfältige Spiele und Grafik ermöglichen bei extrem guter Performance

**Owner-Status:** wartet auf Freigabe des weiteren Plans.

**Teilumsetzung:** #105 PBR-Basisfarbe, #113 optionaler VMA-Upload-Cache, #127 Highlight/Skybox.

**Nächster Vorschlag:** Nysa-Portal und Analyse-Station messen, dann einen konkreten Licht-, Material- oder Schattenmangel isolieren und Vorher/Nachher vergleichen. Ziel Helion 165 FPS/1080p (~6,06 ms) ist ein Ziel, kein aktueller Messwert.

### ✅ Vorgeschlagene Abnahme

- [ ] Nysa-Portal und Analyse-Station messen
- [ ] Einen Licht-, Material- oder Schattenmangel isoliert beheben
- [ ] Vorher/Nachher vergleichen; Median und P95 festhalten

### 🧭 Entscheidung

↳ [ENG · Entscheidung · Owner-Idee Render Pipeline weiter schneiden](../tasks/BASE.md#eng-783b4fca)
IDEA-57869FC6F967: Messungen und sichtbare Mängel auswerten; kleinstes Renderpaket zur Owner-Freigabe. Helion-Ziel 165 FPS/1080p nicht als garantiert darstellen.

---

<a name="kapitel-3"></a>

## 🔬 Research & Priorisierung

**Neue Vorschläge · nicht freigegeben**

- Messbarer GPU-Residency- und Resize-Stress-Benchmark.
- Stabile visuelle Referenzaufnahmen für LOD/Shadow/Material.
- glTF Scene-Node-Paritätsfixture vor weiterer Modularisierung.

- **Quick Wins** · Vorhandene LOD- und Materialbelege aktualisieren
- **Big Bets** · Renderer-Ressourcen und Passgrenzen schrittweise
- **Fill-ins** · Ideen/Benchmarks dokumentieren
- **Avoid** · Große Pipeline-Neuschreibung ohne Consumer-Nachweis

- **Nach Baseline** · Messdaten als Entscheidungsgrundlage

---

<a name="kapitel-4"></a>

## 🧭 Erweiterung der beiden Owner-Ideen · Renderer-Fachplan

**Bezug:** `IDEA-0EB1DFF3F650` (LOD/Culling) und `IDEA-57869FC6F967` (Render Pipeline). Originalformulierungen und Freigabestatus oben bleiben erhalten. Die Chat-Planung wurde zur Dokumentation beauftragt, nicht zur pauschalen Feature-/Merge-Freigabe.

- **Quick Wins** · Bestehende Nysa-Baseline, VMA-/Wait-Telemetrie, LOD-/Material-Parität
- **Big Bets** · Async Streaming, persistent GPU Scene, Clustered Forward+ und HDR
- **Fill-ins** · Shader-Varianten zählen, Material Lab, einfache Probes und SMAA
- **Avoid** · Wholesale Rewrite, RT/Virtual Geometry vor Memory-/Streaming-Gates, Frame Generation als 165-FPS-Beleg

- **🎯 Entscheidung A** · Forward+ statt sofort Deferred/Visibility Buffer; Benchmark vor endgültiger Festlegung
- **💾 Entscheidung B** · Cooked Chunks/KTX2 nur mit messbarem I/O- und VRAM-Vorteil
- **🌍 Entscheidung C** · Baked GI + Probes zuerst; DDGI/RT GI als optionales Research
- **💎 Entscheidung D** · Ray Query/BLAS/TLAS und Meshlets als getrennte Piloten; kein Nanite-Klon als Pflicht
- **⚖️ Entscheidung E** · Quality Tiers dürfen Gegner, Rauch und Vegetation nicht unfair verändern

- [ ] Vorhandene Umsetzung und technische Risiken am aktuellen Pin erneut abgleichen
- [ ] Repräsentatives Nysa-/Helion-Benchmark- und Material-Lab-Ergebnis vorlegen
- [ ] Pro Research-Slice Kosten, Fallback, Nutzen und Abbruchkriterium festlegen
- [ ] Owner-Entscheidung für größeren Architektur-/Feature-Ausbau dokumentieren

---

<a name="kapitel-5"></a>

## 🔬 Asset Technology · Research und Entscheidungspunkte

**Vorschlag** **Owner-Freigabe offen** · Keine neuen Owner-Zitate oder erfundenen Beschlüsse. Vorhandene IDEA-IDs bleiben unverändert.

- **Quick Wins** · Normalen, Checked Accessors, URI-Policy, Shared Geometry, vorhandene Cooks integrieren.
- **Big Bets** · DDC/Build Graph, unabhängige LOD/Mip-Chunks, Runtime Manager, Package/World Cells.
- **Fill-ins** · Naming-Profil, Asset-Density/Preview-Metriken, Source-Provenance.
- **Avoid** · Zweiter AssetStreamer, proprietärer Container ohne I/O-Nachweis, globales Entfernen von Limits, blind alle Formate shippen.

### 🧪 Abgegrenzte Technologie-Piloten

- **meshoptimizer** · Vorhandene Offline-Rezepte ausbauen; simplification/packing/meshlets mit Fehlerbudget, nicht zweiter RND-07-Pilot.
- **KTX Software / Basis Universal** · Vorhandenen Cook mit BC-ready und portablem Profil testen; kein GPU-ready-Claim ohne Runtime-Test.
- **ufbx + Blender** · Bestehende Offline-Pipeline und Profile, mehr Source Features nur mit Fixtures.
- **MaterialX** · Bestehenden GLSL/SPIR-V-Pilot mit RND-04 Layouts; Graph/Baking ohne parallele Material-Pipeline.
- **Ozz / MikkTSpace** · Vorhandenen Ozz-Adapter gegen native Posen vergleichen; gemeinsamen Tangent-Space-Vertrag evaluieren.
- **Zstd / LZ4** · Codec-/Chunkgrößenvergleich, nicht alle Texturen erneut komprimieren.
- **VFS / DirectStorage / io_uring** · Portable bounded Worker zuerst, Plattform-APIs nur nach I/O-Bottleneck.
- **USD, Draco, Recast/Detour** · Spätere Consumer-bezogene Piloten; kein unkontrollierter Dependency-Ausbau.

### 📚 Content-Library und Provenance

Die Owner-Idee zur Starter Library im Studio bleibt kanonisch. Externe/AI-generierte Assets werden zuerst auf Rechte, Source-Hash, Qualität, Topologie, Scale, Materials und Cooking geprüft. Erlaubte Lizenztypen sind eine offene Owner-Policy; `original_project_asset` ist derzeit der belegte Engine-Standard. Naming-Konvention als Vorschlag, bestehende IDs bleiben.

↳ [ENG · P1 · AST-03 · Provenance-/Lizenz-Policy und Asset-Review-Vertrag entwerfen](../tasks/AST.md#eng-a2aaf172)
Provenance-/Lizenz-Policy als Vorschlag und Rechte-Inventar; keine Freigabe erfinden.

↳ [ENG · P0 · AST-06 · Versionierte Asset-Packages und Client-/Server-Closure pilotieren](../tasks/AST.md#eng-adb82a30)
Native Container erst anhand selektiver Chunk Reads und realer I/O-/RAM-Vergleiche entscheiden.

↳ [ENG · P2 · RND-07 · Meshlets und Virtual Geometry als Research-Pilot evaluieren](../tasks/RND.md#eng-c0ff4c07)
RND-07 bleibt gemeinsame Research-Task für Meshlets/Virtual Geometry; AST liefert Cook- und Page-Daten.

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

## 💡 PHY · Research, Architekturentscheidungen und späterer Bedarf

**Abgeleitete Vorschläge aus dem Deep Dive, keine neuen Owner-Originalzitate.** **Entscheidung offen**

- **PHY-ADR-01 · Backend** · Legacy + Spatial Index vs Hybrid Jolt Queries vs CharacterVirtual; bestehende 13,5-cm-Curb-Abweichung ist Gate
- **PHY-ADR-02 · Tickrate** · 60 Hz Baseline; 120/128 Hz erst nach Gesamtbudget/Network/Movement-Benchmark
- **PHY-ADR-03 · Player Collision** · Disabled / Soft / Team-specific / Hard; im Gameplay entscheiden
- **PHY-ADR-04 · Dynamic Authority** · One-way decorative proxies erhalten; kritische Bodies serverautoritative policy
- **PHY-ADR-05 · Shared Spatial Index** · Jolt Query Backend bevorzugt wenn geeignet; eigener BVH nur mit messbarem Mehrwert
- **PHY-ADR-06 · Constraints & Destruction** · Fixed/Hinge/Slider und vorgefertigte Fracture Assets zuerst, nicht allgemeine Fluid/Vehicle-Simulation

Vorgefertigte Destruction Pieces mit separaten Collision Shapes, serverkontrollierte kritische Zustände und rein visuelle Trümmer. Ragdolls später aus Skeleton-to-Body Mapping, Constraint Limits, Mass Distribution und Animation Handover; standardmäßig nicht kompetitiv störend. Cloth/Soft Bodies/Fluids/Rope/Buoyancy/Vehicle nur bei konkretem Spielbedarf; Animation Secondary Motion und RND-Approximation zuerst. Recast/Detour bleibt World/AI-Research. Keine künstlichen Implementierungsfristen.

- **Quick Wins** · Numerics, dt, Resize-Clearance, unified query status
- **Big Bets** · Hybrid KCC, world index, generalized collision, snapshot history
- **Fill-ins** · Diagnostics/physics inspector, joint presets nach Bedarf
- **Avoid** · Zweiter Solver, doppelte Cooker/Indexe, ungeprüfter Motor-/Tickrate-Wechsel

↳ [ENG · P0 · PHY-04 · PHY-P05 · Legacy vs. Hybrid vs. CharacterVirtual per Replay vergleichen](../tasks/PHY.md#eng-d74e4a04)
Bestehende Suite erweitern: A Legacy mit Index, B eigener Motor/Response mit Jolt Shape Queries, C CharacterVirtual Adapter. Identische Eingaben, Shapes, dt, tolerances und Support States. Auf Stufen, glancing contacts, corners, steep slopes, mesh seams, crouch, fast moves, platforms und Traversal-Replay vergleichen. Entscheidung nach Korrektheit/Movement/Performance; kein ungeprüfter Wechsel.
Abnahme: Historischen 35-mm-Vergleich und 32-cm-Curb-Mismatch erneut charakterisieren; ADR + Owner-Movement-Akzeptanz vor Backend-Aktivierung; ohne Jolt weiter buildbar.

↳ [ENG · P1 · PHY-06 · Character-/Dynamic-Body- und Character-Pair-Policies definieren](../tasks/PHY.md#eng-d91b1305)
Konfigurierbare Policy Disabled/Soft/Team/Hard für Character-Pairs; Kinematic Support, critical props und decorative props trennen. Start-of-tick shared snapshot für gleichzeitige gewünschte Bewegungen; deterministische paarweise Auflösung nur wenn Gameplay diese aktiviert. One-way-Proxy als sichere Baseline; keine unkontrollierten Solver-Impulse in Motor.
Abnahme: One-way-Proxy-Replays bleiben unverändert; Owner-Entscheidung zu Player Collision im MOV/Gameplay-Audit dokumentieren.

↳ [ENG · P1 · PHY-08 · Fixed-Tick-, Substep- und Physics-Snapshot-Scheduler evaluieren](../tasks/PHY.md#eng-1986e358)
Phasen für validated commands, start pose, kinematic targets, Character Query, Rigid Solver, confirmed events und published state. 60 Hz Baseline erhalten, 120/128 Hz bench; substep policy deterministisch und nicht von Renderzeit abhängig. Begrenztes catch-up, fail-state statt double step, Server/Client CPU-Headroom.
Abnahme: 60/120/128-Hz workload, P95/P99 tick costs und backlog erfassen; Vor Tickrate-Wechsel komplettes Match-/Network-Budget und Owner-Gate.

↳ [ENG · P1 · PHY-06 · Constraint Registry, Fixed/Hinge/Slider und Joint-Lifecycle pilotieren](../tasks/PHY.md#eng-8f09cbc1)
Backend-neutrale joint definitions mit owner/body handles, local anchors/axes, limits, motors, force caps, damping und generation; Fixed/Hinge/Slider zuerst. Ball/socket, spring/6DOF, break events später bedarfsabhängig. Jolt-Adapter nutzt vorhandene Solver-Technik. Entfernte Body-/Constraint-Abhängigkeiten transaktional pflegen.
Abnahme: Fixed/Hinge/Slider-Fixtures mit Grenzwerten, Motors und body removal; Studio-Authoring nur nach öffentlichem API-Vertrag; kein Fahrzeug-/Ragdoll-Rewrite.

---

<a name="kapitel-8"></a>

## 💡 MOV · Architektur- und Research-Entscheidungen

**Vorschläge · Freigabe offen** · Keine neuen Owner-Zitate, keine automatisch akzeptierten Features. Bestehende Ideen bleiben erhalten.

- **Quick Wins** · Input timing, Speed Cap, SDL mapping, Profilvalidierung
- **Big Bets** · Orthogonaler Motor, Event Timeline, generischer Traversal-Vertrag
- **Fill-ins** · Diagnostics/Curve Preview und bestehende Fixture-Auswertung
- **Avoid** · Zweiter KCC/Solver, sofort universeller Movement Graph, ungemessene Tickrate-Erhöhung

### 🧪 Evaluationskandidaten

- Ground/Air-Profile Controlled/Arena/Momentum anhand identischer Replays; extra Ground Deceleration separat wirksam machen, nicht ungeprüft Geschwindigkeit erhöhen.
- 60 Hz beibehalten, 120/128 Hz erst mit PHY-/NET-/Input-/Render-Performance-Gates vergleichen; Tickrate ist keine Renderframerate.
- Typisierte Ability- und Traversal-Operationen vor generischem visuellen Graph-Compiler; bestehende public API und Engine-Sandbox erhalten.
- Timer Seconds in Authoring, kanonische Tick Deadlines nur bei dokumentierter Rounding-Policy. Subtick-Restintegration für HoloStep/Landing Jump als semantischer Kandidat, nicht Refactor.
- Separate FOV/Motion-Profile und sichere high-frequency Präsentation ohne künstliches Aim Smoothing. Keine kosmetische Simulation als autoritative Quelle.

↳ [ENG · P1 · MOV-03 · Ground Acceleration, Braking, Turning und Friction als gemeinsame Profile entwickeln](../tasks/MOV.md#eng-337a53f9)
Longitudinale Beschleunigung, Bremsung, laterale Kontrolle und passive Reibung getrennt parametrisieren. Den bestehenden Ansatz als Legacy Profile behalten. Angle alignment 0,35 (~69,5°) charakterisieren, kontinuierliche Kurve nur nach A/B-Test. Surface traction aus PHY statt eigener Materialregeln.

↳ [ENG · P1 · MOV-03 · Air Acceleration, Counter Control und Momentum-Retention-Profile evaluieren](../tasks/MOV.md#eng-042e8d11)
Wish projection getrennt von Soft/Momentum/Ability/Hard Caps. Richtungsbasierte Acceleration und Steering mit expliziter Reihenfolge, kontrollierter Impuls-Inheritance. Controlled/Arena/Momentum als Evaluationsprofile, keine automatische Übernahme neuer Balance. Kompatible velocity diagnostics.

↳ [ENG · P0 · MOV-02 · Generisches Movement Framework auf PHY Desired Motion / Resolved Collision aufbauen](../tasks/MOV.md#eng-d1d900a6)
Kompatible Engine-API für MovementIntent, MovementProfile, MotorState, desired motion und bestätigte Bewegung. Reusable operation math und Extension Points für Spiel-Policy; Physics bleibt Geometrie/Support/clearance. Kein zweiter KCC. Bestehende Engine Sandbox- und Installed-SDK-Consumer als Adapter erhalten.

↳ [ENG · P0 · MOV-09 · MOV-P07a · Versioniertes, validiertes Movement Profile Asset definieren](../tasks/MOV.md#eng-baf0d5d9)
Canonical profile schema mit eindeutigen SI-Einheiten, schema/revision/hash, bounds/finite/cross-field checks, ability refs und tickrate. Seconds in Authoring, kanonische Tick deadlines mit dokumentierter rounding policy. AST Registry/Hot Reload nutzen; last-known-good bei Fehler. Keine neuen Defaults ohne Freigabe.

↳ [ENG · P1 · PHY-08 · Fixed-Tick-, Substep- und Physics-Snapshot-Scheduler evaluieren](../tasks/PHY.md#eng-1986e358)
Bestehende native Aufgabe bleibt kanonisch; siehe ergänzten MOV-Integrationsvertrag im Task.

↳ [ENG · P1 · MOV-06 · Typisierte Traversal Candidates, Motion Curves und sichere Entry/Exit Contracts entwickeln](../tasks/MOV.md#eng-4df24cd6)
Candidate mit Collider-ID, obstacle/ledge point, normal, landing position, height/depth, approach angle, type, collision revision. Path per PHY Sweeps validieren (Lift/Transfer), bei neuem Hindernis abbrechen. Typisierte Step/Vault/Mantle/Ledge Traverse Profiles; Animation/IK nur Darstellung bestätigter Motion.

↳ [NEM · P0 · MOV-08 · MOV-P09a · Predicted Aim und High-frequency Presentation Look trennen](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/MOV.md#nem-62b6d493)
Authoritative/predicted AimView, pending unconsumed local Look, cosmetic layer mit sequence cursors. Präsentation aus aktueller predicted view + tatsächlich noch nicht konsumierten Look-Deltas bilden (Pitch Clamp mit ordered events, kein doppeltes Addieren). Late update vor Render Extraction; Gameplay aim und Reticle/optische Kohärenz prüfen.

---

<a name="kapitel-9"></a>

## 📚 Quellen & Belege

- [#104](https://github.com/YoungJibbit95/Novacore-Engine/pull/104)
- [#105](https://github.com/YoungJibbit95/Novacore-Engine/pull/105)
- [#107](https://github.com/YoungJibbit95/Novacore-Engine/pull/107)
- [#113](https://github.com/YoungJibbit95/Novacore-Engine/pull/113)
- [docs/recovery/ROADMAP.md](https://github.com/YoungJibbit95/Novacore-Engine/blob/main/docs/recovery/ROADMAP.md)

- [Offline Asset Technology](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/cmake/AssetTechnology.cmake)
- [FBX Inspector](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/asset_cook/fbx_inspect.cpp)
- [Mesh Cooker](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/asset_cook/cook_mesh.py)
- [Texture Cooker](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/asset_cook/cook_texture.py)
- [Material Cooker](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/asset_cook/cook_material.py)
- [Ozz adapter CMake](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/cmake/OzzAnimation.cmake)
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

---

<a name="kapitel-10"></a>

## 💡 NET · Architekturentscheidungen und Research

**Entscheidungsvorschläge aus Bereich 05.** Noch keine Owner-Freigabe oder Implementierung.

### 💡 Production Transport

**Entscheidung offen**

GNS zuerst; Legacy UDP als Test, QUIC/Datagram nur Alternative. Library-Pin, Lizenz, Authentifizierung, Latenz, Bandbreite, SDK/Consumer und Security Review.

↳ [ENG · P1 · NET-02 · NET-P05 · GameNetworkingSockets optional als Production-Kandidat evaluieren](../tasks/NET.md#eng-26b6f83e)
NET-P05 · GameNetworkingSockets optional als Production-Kandidat evaluieren · Pin/License/Build und Schutz-/Identity-Vertrag prüfen, optionalen privaten Adapter mit vorhandenen Match Consumer-Tests pilotieren; native Reliability, Lane/Pacing und Stats verwenden, Steam-Relay/Account nicht voraussetzen.

- [ ] Vergleichskandidat und bestehende Technik erfasst
- [ ] Technische und Consumer-Abnahme dokumentiert
- [ ] Owner-Entscheidung, falls Gameplay/UX betroffen

### 💡 Snapshot compression

**Entscheidung offen**

Component deltas schon vorhanden; field masks, bit packing und cell-relative Positionen testen. Keine feste Ersparnis versprechen.

↳ [ENG · P1 · NET-07 · NET-P08b · Field-level Deltas, Packetization und bounded Snapshot Buffers](../tasks/NET.md#eng-1060967d)
NET-P08b · Field-level Deltas, Packetization und bounded Snapshot Buffers · Vorhandene Component Deltas behalten, field masks und preflight total bytes; weniger Kopien/Allokationen, nur zulässige Nachrichtengrößen; fragment/reassembly nur über ausgewähltes Backend oder begrenzten Vertrag.

- [ ] Vergleichskandidat und bestehende Technik erfasst
- [ ] Technische und Consumer-Abnahme dokumentiert
- [ ] Owner-Entscheidung, falls Gameplay/UX betroffen

### 💡 Interest Management

**Entscheidung offen**

Zuerst zusätzliche World Entities, keine aggressive Spielerfilterung ohne Fairness-/Visibility-Gate.

↳ [ENG · P2 · NET-08 · Replication Relevance, Priority Aging und Interest Management pilotieren](../tasks/NET.md#eng-7fb921dd)
Replication Relevance, Priority Aging und Interest Management pilotieren · Zunächst zusätzliche World Entities priorisieren, owner/high relevance/lifecycle/global Daten schützen; age starvation guard. Kein aktuelles Kamera-Frustum als alleinige Gameplay-Visibility.

- [ ] Vergleichskandidat und bestehende Technik erfasst
- [ ] Technische und Consumer-Abnahme dokumentiert
- [ ] Owner-Entscheidung, falls Gameplay/UX betroffen

### 💡 Tickrate und Pacing

**Entscheidung offen**

60 Hz Baseline, 120/128 Hz nur mit CPU-/WAN-Budgets und getrennten Messungen.

↳ [ENG · P0 · NET-12 · NET-P10c · Transport-/Replication-/History-Contract Acceptance](../tasks/NET.md#eng-4214c5aa)
NET-P10c · Transport-/Replication-/History-Contract Acceptance · Pinned builds und installed SDK, Win/Linux, fuzz/sanitizer, bounded memory, protected transport review, clock/ACK/delta/queue tests. 60 baseline; 120/128 erst nach Tick-/Serverbudget.

- [ ] Vergleichskandidat und bestehende Technik erfasst
- [ ] Technische und Consumer-Abnahme dokumentiert
- [ ] Owner-Entscheidung, falls Gameplay/UX betroffen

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

<a name="kapitel-11"></a>

## 💡 SRV · Ideen & noch offene Entscheidungen · 06.12.2026

**Research** **Owner-Freigabe offen**

Die Vorschläge sind keine neuen Owner-Zitate, keine Feature-Zusagen und keine erfundenen Termine. Bestehende Recovery Roadmap gilt: vollständiger Zwei-Client-Match zuerst.

---

### SRV-I01 · 60/90/120/128 Hz

60 Hz bleibt funktionierende Baseline. Scheduler-Lateness und CPU-/Work-Zeit getrennt; Raten erst nach PHY/MOV/NET Timing Parity und 6v6-Budget entscheiden.

- [ ] Kandidaten und messbare Kriterien festlegen
- [ ] Relevante Abhängigkeiten und Referenztests prüfen
- [ ] Entscheidung und Owner-Gate dokumentieren

↳ [ENG · P0 · SRV-02 · SRV-P07a · Gemeinsames Simulation Timing Profile mit Sekunden-zu-Ticks-Vertrag](../tasks/SRV.md#eng-6579f5ae)
Research/Pilot, keine freigegebene Production-Implementierung.

↳ [NEM · P1 · SRV-07 · SRV-P08c · CPU Scheduling und Multi-Process Capacity Benchmark durchführen](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/SRV.md#nem-923f7317)
Research/Pilot, keine freigegebene Production-Implementierung.

---

### SRV-I02 · Ein Match pro Prozess vs. Multi-Match

Isolation zuerst. Immutable Map Resources und getrennte Match History eröffnen später gemeinsamen Prozess; Blast Radius, Cache und RSS/PSS A/B vergleichen.

- [ ] Kandidaten und messbare Kriterien festlegen
- [ ] Relevante Abhängigkeiten und Referenztests prüfen
- [ ] Entscheidung und Owner-Gate dokumentieren

↳ [ENG · P0 · SRV-03 · SRV-P06a · Isolierte MatchInstance und immutable Simulation Snapshots definieren](../tasks/SRV.md#eng-eaff4db6)
Research/Pilot, keine freigegebene Production-Implementierung.

↳ [ENG · P1 · SRV-06 · SRV-P06d · Immutable Map Resource Cache und Warm-Load-Lifetime integrieren](../tasks/SRV.md#eng-1a12182e)
Research/Pilot, keine freigegebene Production-Implementierung.

↳ [NEM · P1 · SRV-07 · SRV-P08c · CPU Scheduling und Multi-Process Capacity Benchmark durchführen](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/SRV.md#nem-923f7317)
Research/Pilot, keine freigegebene Production-Implementierung.

---

### SRV-I03 · Single Writer / Parallel Reader

Seriellen Host erhalten; Encoding/Gameplay Pose/Read-only Queries nur bei gemessenem Nutzen. ECS mutabler getComponent ist kein threadsicherer Read.

- [ ] Kandidaten und messbare Kriterien festlegen
- [ ] Relevante Abhängigkeiten und Referenztests prüfen
- [ ] Entscheidung und Owner-Gate dokumentieren

↳ [ENG · P1 · SRV-07 · SRV-P08b · Single-writer Server Job- und Snapshot-Publish-Vertrag evaluieren](../tasks/SRV.md#eng-fede2200)
Research/Pilot, keine freigegebene Production-Implementierung.

---

### SRV-I04 · Metrics Exporter und Replay

Aggregierbare Histogramme; Prometheus nur Consumer-Kandidat, keine feste Engine-Abhängigkeit. Vollständiges Live-Match-Failover zunächst Research.

- [ ] Kandidaten und messbare Kriterien festlegen
- [ ] Relevante Abhängigkeiten und Referenztests prüfen
- [ ] Entscheidung und Owner-Gate dokumentieren

↳ [ENG · P1 · SRV-08 · SRV-P08d · Structured Server Logs, bounded Exporter und aggregierbare Metriken anbinden](../tasks/SRV.md#eng-41304189)
Research/Pilot, keine freigegebene Production-Implementierung.

↳ [ENG · P1 · SRV-11 · SRV-P09b · Autoritativen Headless Replay Runner und Checkpoint-Contract entwickeln](../tasks/SRV.md#eng-4d679af2)
Research/Pilot, keine freigegebene Production-Implementierung.

---

### SRV-I05 · Linux x86-64 und ARM64

Erst x86-64 Release, ABI/FP/Dependencies prüfen; ARM64 erst nach Cross-Architecture Parity und Profiling.

- [ ] Kandidaten und messbare Kriterien festlegen
- [ ] Relevante Abhängigkeiten und Referenztests prüfen
- [ ] Entscheidung und Owner-Gate dokumentieren

↳ [ENG · P1 · SRV-05 · SRV-P05a · Engine Target-Abhängigkeiten und Server-only Build-Grenzen schneiden](../tasks/SRV.md#eng-3e317ec3)
Research/Pilot, keine freigegebene Production-Implementierung.

↳ [NEM · P1 · SRV-09 · SRV-P05d · Eigenständiges Linux-x86-64 Release Package und Clean-Install-Test herstellen](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/SRV.md#nem-5668f6c4)
Research/Pilot, keine freigegebene Production-Implementierung.

**SRV Keywords:** `dedicated-server` · `SRV` · `fixed-tick` · `headless` · `match-lifecycle` · `deployment` · `QA`

---

<a name="kapitel-12"></a>

## 💡 ANM · Ideen & offene Entscheidungen · 06.12.2026

**Research** **Owner-Freigabe offen**

Vorschläge aus Audit, keine neuen Owner-Zitate, Feature-Zusagen oder Termine.

---

### ANM-I01 · Native vs Hybrid vs Ozz

Kein vollständiger Rewrite. Shared cooked tracks und prepared hierarchy, quality/CPU/RAM A/B mit real assets; Adoption nach Consumer Gate.

- [ ] Kandidaten und messbare Kriterien festlegen
- [ ] Asset-/Consumer-Abhängigkeiten prüfen
- [ ] Entscheidung und visuelle/technische Abnahme dokumentieren

↳ [ENG · P1 · ANM-03 · ANM-P04c · Native/Ozz-Sampling-Fassade und Qualitätsbenchmark integrieren](../tasks/ANM.md#eng-339c1330)
Research/Pilot oder noch nicht abgenommene Implementierung.

↳ [ENG · P1 · ANM-03 · ANM-P04b · Immutable AnimationAsset und per-Actor Sampling/Pose State implementieren](../tasks/ANM.md#eng-298a29e9)
Research/Pilot oder noch nicht abgenommene Implementierung.

---

### ANM-I02 · Rigify und Runtime Rig

Control rig bleibt offline; weighted helper nicht löschen; compact hierarchy/palette/gameplay mapping.

- [ ] Kandidaten und messbare Kriterien festlegen
- [ ] Asset-/Consumer-Abhängigkeiten prüfen
- [ ] Entscheidung und visuelle/technische Abnahme dokumentieren

↳ [ENG · P0 · ANM-02 · ANM-P03a · Versioniertes Skeleton-/RigDefinition-Schema und semantische IDs definieren](../tasks/ANM.md#eng-baeefb6c)
Research/Pilot oder noch nicht abgenommene Implementierung.

↳ [ENG · P1 · ANM-02 · ANM-P03b · Pose Hierarchy von Deformation Palette und Skin Mapping trennen](../tasks/ANM.md#eng-80253252)
Research/Pilot oder noch nicht abgenommene Implementierung.

---

### ANM-I03 · Inertialization und Warping

Erst kontinuierliche interruptible Fades; bounded stride/orientation/distance/motion warp mit confirmed anchor; owner review.

- [ ] Kandidaten und messbare Kriterien festlegen
- [ ] Asset-/Consumer-Abhängigkeiten prüfen
- [ ] Entscheidung und visuelle/technische Abnahme dokumentieren

↳ [ENG · P0 · ANM-04 · ANM-P02a · Interruptible Crossfade vom aktuellen Pose-Zustand entwickeln](../tasks/ANM.md#eng-23d9f9cf)
Research/Pilot oder noch nicht abgenommene Implementierung.

↳ [ENG · P2 · ANM-11 · ANM-P10f · Stride-/Orientation-/Motion-Warping und Inertialization als bounded Pilot prüfen](../tasks/ANM.md#eng-22362125)
Research/Pilot oder noch nicht abgenommene Implementierung.

---

### ANM-I04 · Motion Matching

Optional nach stabiler Graph-/Asset-Basis; feature database + continuity cost, kein Authority-Ersatz.

- [ ] Kandidaten und messbare Kriterien festlegen
- [ ] Asset-/Consumer-Abhängigkeiten prüfen
- [ ] Entscheidung und visuelle/technische Abnahme dokumentieren

↳ [ENG · P2 · ANM-11 · ANM-P10g · Motion Matching und weitere Rig-Technologien als getrennte Research-Kandidaten evaluieren](../tasks/ANM.md#eng-18b81164)
Research/Pilot oder noch nicht abgenommene Implementierung.

---

### ANM-I05 · Weitere Rig-/Skinning-Technologien

Full-body IK, DQ nur für kompatible Scale, Morph/Facial/Cloth/Ragdoll separate R&D; keine zugesagte Freigabe.

- [ ] Kandidaten und messbare Kriterien festlegen
- [ ] Asset-/Consumer-Abhängigkeiten prüfen
- [ ] Entscheidung und visuelle/technische Abnahme dokumentieren

↳ [ENG · P2 · ANM-11 · ANM-P10g · Motion Matching und weitere Rig-Technologien als getrennte Research-Kandidaten evaluieren](../tasks/ANM.md#eng-18b81164)
Research/Pilot oder noch nicht abgenommene Implementierung.

↳ [ENG · P0 · ANM-06 · ANM-P06a · Generischen Limb-/Aim-Constraint-Vertrag auf bestehender IK aufbauen](../tasks/ANM.md#eng-78637942)
Research/Pilot oder noch nicht abgenommene Implementierung.

**ANM Keywords:** `animation` · `rigging` · `ANM` · `ozz` · `skinning` · `pose` · `constraints` · `studio` · `QA`

---

---

<a name="kapitel-13"></a>

## 🎮 Bereich 08 · Advanced Gameplay Framework

**Stand: Analyse 06.12.2026, Planung offen.** Audit 06.12.2026 · Novacore `b1d639714f68d0d472e1cf8e9c56786522a390ef` · Nemisis `2abcee7e51987c221c7bb60c9b6f2874d54ce116` · Game-Consumer-Pin `4957f2de14a10a8a49c74bc18d77e3904e5375bf` (aus bisherigen Pin-Prüfungen; Engine main ≠ Consumer).

- **Neue Tasks in Novacore** · 20
- **GPL gesamt** · 47 Tasks · 20 Befunde · 30 Regressionen
- **Neue GPL-Tasks erledigt** · 0/47 · Status-Momentaufnahme

- **GPL · neue Tasks Novacore (0/20)** · 0 %

**Keine neuen Builds, Gameplay-Replays, Performance-/WAN-/Owner-Abnahmen.** Bestehende Nachweise und Status bleiben erhalten.

<a name="kapitel-14"></a>

## 💡 GPL · Forschungs- und Designentscheidungen

Alle Punkte sind Vorschläge, keine Owner-Freigabe. Keine Änderung der bestehenden Spielbalance ohne ausdrückliche Entscheidung.

### 💡 GPL-I-ENG-01 · Kleine GAS-artige Runtime

**Idee · ungeprüft**

Erst typed Conditions, Ability Lifecycle und Effects aus realem Consumer ableiten; kein riesiger allgemeiner Blueprint-Ersatz.

- [ ] Konkretes Ziel und Scope mit Owner bestätigen
- [ ] Baseline und vorhandene Verträge prüfen
- [ ] Erst nach Entscheidung und bestandenen Gates implementieren

↳ [ENG · P1 · GPL-05 · GPL-P06a · Allgemeinen Ability Lifecycle mit validierten Activation Results entwickeln](../tasks/GPL.md#eng-d645a23c)
GPL-T18/T19; Aktivierung genau einmal, keine unzulässigen Ressourcenänderungen.

↳ [ENG · P1 · GPL-04 · GPL-P05c · Bounded Gameplay Effects, Lifetime und Stacking implementieren](../tasks/GPL.md#eng-b4d49799)
GPL-T17/T29; keine unbegrenzten Effect-/Timer-Listen.

↳ [ENG · P2 · GPL-11 · GPL-P10e · Begrenzten typisierten Gameplay Graph Compiler als Pilot evaluieren](../tasks/GPL.md#eng-1350beb2)
GPL-T18/T20/T28/T29; erst nach stabilen Runtime-Verträgen; kein universelles Scripting auf Vorrat.

### 💡 GPL-I-ENG-02 · Optionale Attribute/Stacking

**Idee · ungeprüft**

Shield/Energy, Charges, Status Effects und verschiedene Stack Policies sind Kandidaten, keine bestätigten Spielregeln.

- [ ] Konkretes Ziel und Scope mit Owner bestätigen
- [ ] Baseline und vorhandene Verträge prüfen
- [ ] Erst nach Entscheidung und bestandenen Gates implementieren

↳ [ENG · P1 · GPL-04 · GPL-P05b · Attribute Set und deterministische Modifier-Aggregation entwickeln](../tasks/GPL.md#eng-03908cbf)
GPL-T16/T17; deterministische, nachvollziehbare Attributwerte.

↳ [ENG · P1 · GPL-04 · GPL-P05c · Bounded Gameplay Effects, Lifetime und Stacking implementieren](../tasks/GPL.md#eng-b4d49799)
GPL-T17/T29; keine unbegrenzten Effect-/Timer-Listen.

### 💡 GPL-I-ENG-03 · Data-oriented Hot Paths

**Idee · ungeprüft**

Indizes/Leases/Revision Cache und begrenzte NextTick Queues erst messen; gemeinsames Core Scheduling.

- [ ] Konkretes Ziel und Scope mit Owner bestätigen
- [ ] Baseline und vorhandene Verträge prüfen
- [ ] Erst nach Entscheidung und bestandenen Gates implementieren

↳ [ENG · P1 · GPL-09 · GPL-P09d · Gameplay Runtime Hot Paths und bounded Ressourcenbudgets messen](../tasks/GPL.md#eng-5b452559)
GPL-T08/T29; belegte Ressourcenlimits und keine unnötigen Rebuilds.

↳ [ENG · P1 · GPL-06 · GPL-P07b · Attachment Compatibility und revisionsbasierte Effective Definition kompilieren](../tasks/GPL.md#eng-194c07da)
GPL-T06/T07/T08; unveränderte Definition wird nicht erneut kompiliert.

### 💡 GPL-I-ENG-04 · Generischer Graph Compiler

**Idee · ungeprüft**

Kleine validierte Operationen, bounded steps, keine ungeprüfte Script-Ausführung; nur nach stabiler Runtime.

- [ ] Konkretes Ziel und Scope mit Owner bestätigen
- [ ] Baseline und vorhandene Verträge prüfen
- [ ] Erst nach Entscheidung und bestandenen Gates implementieren

↳ [ENG · P2 · GPL-11 · GPL-P10e · Begrenzten typisierten Gameplay Graph Compiler als Pilot evaluieren](../tasks/GPL.md#eng-1350beb2)
GPL-T18/T20/T28/T29; erst nach stabilen Runtime-Verträgen; kein universelles Scripting auf Vorrat.

**GPL Keywords:** `gameplay` · `GPL` · `character` · `abilities` · `attributes` · `effects` · `inventory` · `interaction` · `authority` · `studio` · `QA`

---

<a name="kapitel-15"></a>

## 💡 CORE Research · offene Technologieentscheidungen

**Evaluation** · **Keine Backend-Freigabe**

**ECS:** EnTT erster Pilot hinter World-Fassade, Flecs repräsentativer Archetype-Vergleich, Hash Map als Baseline. Eigene Sparse Sets nur bei belegtem Nutzen. Keine gleichzeitige dauerhafte Integration zweier Backends.

↳ [ENG · P1 · CORE-02 · CORE-P05a · Hash Map, EnTT und Flecs unter identischem ECS-Workload vergleichen](../tasks/CORE.md#eng-9528e75b)
CORE-T07/T08/T09; begründeter Decision Record mit Referenzdaten, kein erfundener Speedup. EnTT nur Präferenz.

**Jobs:** enkiTS erster Pilot; Taskflow Vergleich. Serial reference executor, dependency/lane/scope contracts, real consumer und bounded queue. Kein ungemessener Work-Stealing-Speedup.

↳ [ENG · P1 · CORE-05 · CORE-P08a · Gemeinsame Job-Fassade und enkiTS-/Taskflow-Pilot benchmarken](../tasks/CORE.md#eng-1832aa39)
CORE-T18/T19/T20/T34; reproduzierbarer Vergleich und Decision Record; Bibliothek noch nicht gewählt.

**Memory:** std::pmr TrackingResource, bounded arenas/pools als erste Wahl. mimalloc optional nach gemessener Heap-Konkurrenz; kein pauschaler globaler Heap-Swap.

↳ [ENG · P1 · CORE-04 · CORE-P07c · Bounded Tick-/Frame-/Worker Scratch und Pool-/Page-Verträge implementieren](../tasks/CORE.md#eng-d4d6f9a2)
CORE-T07/T21/T22; keine ungeplanten Heap-Fallbacks im vereinbarten Normalprofil. Memory Peaks gemessen, nicht angenommen.

**JSON:** RapidJSON oder geeigneter etablierter Parser nur Pilot mit typed document, limits und Legacy Adapter; WorldJson nicht schwächen.

↳ [ENG · P0 · CORE-01 · CORE-P03b · JSON-Grammatik, Unicode, Limits und numerische Konvertierung absichern](../tasks/CORE.md#eng-5335fc4a)
CORE-T23/T24/T26/T27; syntaktisch ungültige Daten ablehnen, gültige Unicode-JSON erhalten, keine Teilpublikation.

**Profiling:** optional Tracy als Trace-Consumer; tatsächliche Metrics bleiben Novacore.

↳ [ENG · P1 · CORE-10 · CORE-P10b · Gemeinsame Trace-/Metrics-API und CPU Critical Path messen](../tasks/CORE.md#eng-1fb8628e)
CORE-T21/T34; reale Messwerte, P99 Framework Overhead Kandidat ≤0,15 ms im definierten Client-Workload, nicht gemessen.

- **Quick Wins** · Entity/Read/finite dt und bounded IO/JSON Correctness
- **Big Bets** · ECS Backend, Job/System Graph und Reflection
- **Fill-ins** · Gemeinsame Trace-/Memory-Inspector Erweiterungen
- **Avoid** · Big Bang, zweite Pools, ungemessene FPS-Zusagen

**Externe Architektur-Referenzen (Kandidaten, keine Freigabe):**
- [EnTT](https://github.com/skypjack/entt)
- [Flecs](https://www.flecs.dev/flecs/)
- [enkiTS](https://github.com/dougbinks/enkiTS)
- [Taskflow](https://github.com/taskflow/taskflow)
- [RapidJSON](https://github.com/Tencent/rapidjson)
- [RFC 8259 JSON](https://www.rfc-editor.org/rfc/rfc8259)
- [mimalloc](https://github.com/microsoft/mimalloc)
- [Tracy](https://github.com/wolfpld/tracy)

**CORE Keywords:** `CORE` · `research` · `EnTT` · `Flecs` · `enkiTS` · `Taskflow` · `PMR` · `typed JSON`

---

**🏷️ Keywords:** `Novacore` · `engine` · `ideas` · `owner` · `research`

---

<a name="kapitel-16"></a>

## 💡 WLD · Ideen & Evaluation

**Evaluation · keine Produktfreigabe**

Vorhandene Owner-Ideen und ihr Originalwortlaut bleiben unverändert. Neue Vorschläge sind keine bereits beschlossenen Features.

- **World Cell-Größe** · 16/32/64m; measured candidate counts, memory, draw overhead and seam, no arbitrary fixed grid.
- **Portal/PVS** · Room/portal metadata only if indoor benchmark beats static BVH + RND Hi-Z; conservative dynamic doors.
- **HLOD / meshlets** · Spatially coherent cluster cook and optional cell HLOD vs original range; AST/RND existing R&D.
- **Terrain collision** · Heightfield vs mesh hybrid after small fixture and actual KCC/ANM support parity.
- **Foliage / environment** · Deterministic seed and compact instances; optional impostors and wind via RND.
- **Authority streaming** · Erst spätere größere Worlds nach complete preload baseline und NET/PHY/SRV history contracts.

- [ ] Repräsentatives Fixture und Referenzstand festlegen
- [ ] Messdaten und Qualitätsvergleich erfassen
- [ ] Owner-/Architekturentscheidung dokumentieren

↳ [ENG · P1 · WLD-07 · WLD-P07a · World-Instance-Extraction an persistente RND Scene anbinden](../tasks/WLD.md#eng-32dc42eb)
WLD-T22/T25/T27/T35; RND Scene ist kanonischer Render-Owner.

↳ [ENG · P1 · WLD-07 · WLD-P07b · World Instance Batch Compatibility und RND-Consumer-Gates definieren](../tasks/WLD.md#eng-99116f30)
WLD-T25/T27/T35; keine ausgelassenen Draws, kein behaupteter FPS-Gewinn vor Messung.

↳ [ENG · P1 · WLD-07 · WLD-P07c · World Geometry Variant Profile und LOD-/HLOD-Übergangsverträge liefern](../tasks/WLD.md#eng-65f06e3e)
WLD-T28/T24/T35; keine LOD-Popping-/Visibility-Regression im definierten Profil.

↳ [ENG · P2 · WLD-07 · WLD-P07d · Room-/Portal- und konservative Visibility-Metadaten als Kandidat prüfen](../tasks/WLD.md#eng-ef326fb2)
WLD-T20/T27/T35; Entscheidung erst nach measured benefit, kein verpflichtender PVS-Rollout.

↳ [ENG · P1 · WLD-08 · WLD-P08a · Terrain Tile Source, Material Layers und Seam-Verträge definieren](../tasks/WLD.md#eng-0794215b)
WLD-T29; keine neue RND heightfield shader oder PHY solver Implementierung.

↳ [ENG · P1 · WLD-08 · WLD-P08b · Deterministische Foliage Species, Placement Masks und Cell Records definieren](../tasks/WLD.md#eng-aa55528e)
WLD-T30/T24/T35; deterministische placement und collision independence.

↳ [ENG · P1 · WLD-08 · WLD-P08c · Typed Environment-, Light- und Surface-Regionen als World-Verträge entwickeln](../tasks/WLD.md#eng-f81f8311)
WLD-T19/T32/T33/T35; keine zweite Atmosphere-/Material-Runtime.

---

<a name="kapitel-17"></a>

## 🎧 AUD · Ideenparkplatz & Technologie-Evaluation

**Geplant** **Audit 06.12.2026**

> **💡 Evaluation statt Feature-Zusage**
>
> Diese Ideen stammen aus der Fachanalyse und sind keine neuen Owner-Freigaben. Bevorzugte Kandidaten: miniaudio, optional Steam Audio; OpenAL Soft/Opus je nach Scope. Lizenznachweise prüfen: miniaudio Public Domain/MIT-0-Option, Steam Audio Apache 2.0, OpenAL Soft LGPL 2 oder später; exakte gepinnte Lizenz und Datenrechte sind offen.

---

### AUD-I01 · miniaudio als bevorzugter Runtime-/Decoder-Pilot

**Evaluation offen**

A SDL+eigener Mixer, B SDL+miniaudio Bausteine, C miniaudio Device/Mix. OpenAL Soft als begrenzter Vergleich, kein paralleler produktiver Backend-Zoo. miniaudio Package im Manifest ist kein Consumer-Nachweis.

- [ ] Scope und konkrete Referenz definieren
- [ ] Vergleich, Kosten und Rechte prüfen
- [ ] Entscheidung und Abnahme belegen

↳ [ENG · P0 · AUD-02 · AUD-P03b · SDL-Referenz und miniaudio-Backend-Piloten vergleichen](../tasks/AUD.md#eng-db361d92)
Backend-Entscheidung mit AUD-T01–05, T32, T34 und nachvollziehbaren Messwerten, nicht Paketpräsenz.

---

### AUD-I02 · Optional HRTF/Acoustics

**Evaluation offen**

Steam Audio HRTF, SOFA/IR-Daten, Baked Probes, Pathing, Reflections. Einfaches Stereo/Room Pilot zuerst; tatsächliche Hörtests und Rechte.

- [ ] Scope und konkrete Referenz definieren
- [ ] Vergleich, Kosten und Rechte prüfen
- [ ] Entscheidung und Abnahme belegen

↳ [ENG · P1 · AUD-06 · AUD-P06c · Optionalen HRTF-Spatializer mit Steam Audio evaluieren](../tasks/AUD.md#eng-c84a83fb)
AUD-T20, T34, T36: numerische und getrennte tatsächliche Hörabnahme, keine garantierte Verbesserung für jedes Gehör.

↳ [ENG · P2 · AUD-08 · AUD-P08d · Steam Audio Acoustic Bake und versionierte Probe Cells evaluieren](../tasks/AUD.md#eng-67984852)
AUD-T28, T34: optionale Adoption erst nach Bake-/Runtime-/Licensing-Gate.

---

### AUD-I03 · Voice Budget und DSP Qualität

**Evaluation offen**

32/64/128 physische Voices, 64/256/1024 logisch, 128/256/512 Blocks. Fade 5–10 ms und Dynamikprofile evaluieren; keine bereits bestätigte Kapazität.

- [ ] Scope und konkrete Referenz definieren
- [ ] Vergleich, Kosten und Rechte prüfen
- [ ] Entscheidung und Abnahme belegen

↳ [ENG · P1 · AUD-05 · AUD-P05f · Voice Admission, Concurrency Groups und kontrolliertes Stealing entwickeln](../tasks/AUD.md#eng-5fc1c954)
AUD-T06–10, T34: nachvollziehbare bounded Voice Selection, keine Fairnessänderung durch bloße Quality-Stufe.

↳ [ENG · P1 · AUD-05 · AUD-P05i · Master Processing, Metering und Dynamic-Range-Profile evaluieren](../tasks/AUD.md#eng-116a04d5)
AUD-T32, T34: numerisch gültiger Output und dokumentierte Latenz, keine Hörabnahme ohne Hardware.

---

### AUD-I04 · Spatial World und Streaming

**Evaluation offen**

Area Emitters, Room/Portal, Reverb Sends, optional Convolution und Baked Probe Cells. AST/WLD/CORE wiederverwenden.

- [ ] Scope und konkrete Referenz definieren
- [ ] Vergleich, Kosten und Rechte prüfen
- [ ] Entscheidung und Abnahme belegen

↳ [ENG · P1 · AUD-08 · AUD-P08c · Acoustic Rooms, Portals und Reverb Sends integrieren](../tasks/AUD.md#eng-a38439a8)
AUD-T27, T34: kontrollierte Raumübergänge und bounded DSP-Tails.

↳ [ENG · P1 · AUD-09 · AUD-P09a · Bounded Audio Streaming und Decoder Ring Buffers integrieren](../tasks/AUD.md#eng-d7425744)
AUD-T31, T34: bounded IO und kontrollierter Underrun mit Telemetry.

↳ [ENG · P1 · AUD-09 · AUD-P09b · Audio Environment Regions und World Cell Residency anbinden](../tasks/AUD.md#eng-b1f52599)
AUD-T15, T27–31: keine zweite World Clock oder Asset-Residency.

### Quellen & Keywords (AUD)

[`vcpkg.json`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/vcpkg.json) · [`docs/integrations/README.md`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/docs/integrations/README.md) · [miniaudio Manual](https://miniaud.io/docs/manual/) · [Steam Audio C API](https://valvesoftware.github.io/steam-audio/doc/capi/) · [OpenAL Soft](https://github.com/kcat/openal-soft) · [Opus](https://opus-codec.org/)

Keywords: AUD, Audio Engine, Events, Sample Clock, Voice Lifetime, Surface Audio, Spatialization, HRTF, Acoustics, Mixer, Studio.

---

<a name="kapitel-18"></a>

## 💡 STU · Evaluationskandidaten und Owner-Entscheidungen · Novacore

Keine neuen Features ohne fachliche Freigabe als beschlossen ausgeben. Vorhandene Owner-Ideen und Referenz-Views bleiben unverändert.

---

### Mehrere unabhängige Viewports

**Evaluation offen**

Ein Offscreen Target zuerst. 2/4 views, dirty rendering und memory budgets messen; keine Vollauflösungs-Mehrfachviews ohne Bedarf.

↳ [STU · P2 · STU-04 · STU-P04g · Mehrere Viewports und Dirty Rendering als begrenzten Pilot evaluieren](../../studio/tasks/STU.md#stu-93f3fe4f)
STU-T24, T36: messbarer Nutzen und budgetierte Viewports; keine Produktivzusage vor Benchmark.

- [ ] Fachliche Abhängigkeiten und begrenzten Slice festlegen
- [ ] Tatsächlichen Consumer / Benchmark / Fehlerszenarien prüfen
- [ ] Owner-Entscheidung und nachgewiesenen Umfang dokumentieren

---

### Parametric Material vor Shader Graph

**Evaluation offen**

Gültige PBR Parameter und actual shader consumer zuerst. Begrenzter typisierter Shader-Graph erst nach compile/reflection/variant/last-known-good gate.

↳ [STU · P2 · STU-09 · STU-P08c · Begrenzten Material-/Shader-Graph als Research-Consumer authoren](../../studio/tasks/STU.md#stu-965926c3)
STU-T29–30: evaluierter Slice ohne produktive Zusage eines universellen Graphs.

- [ ] Fachliche Abhängigkeiten und begrenzten Slice festlegen
- [ ] Tatsächlichen Consumer / Benchmark / Fehlerszenarien prüfen
- [ ] Owner-Entscheidung und nachgewiesenen Umfang dokumentieren

---

### Embedded Play-In-Editor

**Evaluation offen**

Externer reproduzierbarer Playtest zuerst, dann isolierte Preview Worlds. Kein voll eingebetteter autoritativer Match vor Lifecycle/World-Isolation.

↳ [STU · P1 · STU-04 · STU-P04f · Isolierte Preview Worlds und gemeinsame Simulation-Lifecycle etablieren](../../studio/tasks/STU.md#stu-95292489)
STU-T14, T24, T27, T31, T36: echte gemeinsame Runtime in isolierter Preview, kein voll eingebetteter Match vor Freigabe.

- [ ] Fachliche Abhängigkeiten und begrenzten Slice festlegen
- [ ] Tatsächlichen Consumer / Benchmark / Fehlerszenarien prüfen
- [ ] Owner-Entscheidung und nachgewiesenen Umfang dokumentieren

---

### Dynamische Editor Plugins

**Evaluation offen**

Statische Extension Registry zuerst; ABI, trust, versioning und lifetime als spätere Entscheidung. Kein Marketplace beschlossen.

↳ [STU · P1 · STU-11 · STU-P10c · Statisch registrierte Editor Extensions für Projekt- und Fachadapter entwickeln](../../studio/tasks/STU.md#stu-38610f2a)
STU-T04–05, T14, T36: Projektadapter modular, bestehende Source- und Consumer-Semantik erhalten.

- [ ] Fachliche Abhängigkeiten und begrenzten Slice festlegen
- [ ] Tatsächlichen Consumer / Benchmark / Fehlerszenarien prüfen
- [ ] Owner-Entscheidung und nachgewiesenen Umfang dokumentieren

### 🔗 Quellen und Keywords · STU

Fachanalyse 06.12.2026 · Engine `b1d639714f68d0d472e1cf8e9c56786522a390ef` · Game `2abcee7e51987c221c7bb60c9b6f2874d54ce116` · beide Game/UI-Pins `4957f2de14a10a8a49c74bc18d77e3904e5375bf`. Dokumentation 07.12.2026.

[`tools/world_editor/CMakeLists.txt`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/CMakeLists.txt) · [`tools/world_editor/app/EditorApplication.cpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/app/EditorApplication.cpp) · [`tools/world_editor/document/EditorSession.hpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/document/EditorSession.hpp) · [`tools/world_editor/document/WorldFile.cpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/document/WorldFile.cpp) · [`tools/world_editor/ui/studio/StudioUi.cpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/ui/studio/StudioUi.cpp) · [`tools/world_editor/ui/studio/StudioDrawData.cpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/ui/studio/StudioDrawData.cpp) · [`tools/world_editor/ui/studio/ImGui.cmake`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/ui/studio/ImGui.cmake) · [`tools/world_editor/workspaces/StudioWorkspace.hpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/workspaces/StudioWorkspace.hpp) · [`tools/studio/Run-StudioValidation.py`](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/tools/studio/Run-StudioValidation.py) · [`docs/NOVACORE_STUDIO_LAUNCHER.md`](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/docs/NOVACORE_STUDIO_LAUNCHER.md) · [`docs/ui/UI_ROADMAP.md`](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/docs/ui/UI_ROADMAP.md) · [Native CI](https://github.com/YoungJibbit95/Nemisis/actions/runs/47352905858/job/145109749214)

Keywords: STU, Studio, Editor, Document, Transactions, ImGui, Preview, RmlUi, Runtime Roundtrip, Native QA.
