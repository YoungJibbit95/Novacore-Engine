# NovaCore Engine · Physik und Kollision

[Gemeinsame Integration](../../README.md) · [NovaCore Engine](../README.md) · [Nemisis](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/README.md) · [NovaCore Studio](../../studio/README.md)

32 Aufgaben · [Reihenfolge](../../ORDER.md) · [Nemisis](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/PHY.md) · [NovaCore Studio](../../studio/tasks/PHY.md)

| Aufgabe | Nexus | Stufe | Direkte Voraussetzungen |
| --- | --- | ---: | ---: |
| [PHY-00 · Query- und Tick-Kosten im echten KCC/6v6 messen](#eng-16e1c113) | P0 · Offen | 3 | 3 |
| [PHY-01 · PHY-P01a · Contact Keys, Manifold-Dedup und Sortierung härten](#eng-830fc422) | P0 · Offen | 3 | 1 |
| [PHY-01 · PHY-P01b · Collision-Toleranzen, TOI und begrenzte Recovery validieren](#eng-fac0bbd3) | P0 · Offen | 3 | 1 |
| [PHY-01 · PHY-P02b · Gemeinsame Stance- und Stand-up-Clearance implementieren](#eng-75b2a527) | P0 · Offen | 4 | 1 |
| [PHY-01 · Relative Sweeps auch bei stationären Charakteren absichern](#eng-406004c8) | P0 · Offen | 5 | 2 |
| [PHY-02 · Collider Store, generative Handles und World-Revisionsverträge entwickeln](#eng-7e494cde) | P0 · Offen | 9 | 3 |
| [PHY-03 · Gemeinsame Ray-/Shape-/Overlap-Query-API mit Filter und Fehlerstatus schneiden](#eng-d7a18692) | P0 · Offen | 10 | 2 |
| [PHY-03 · PHY-P04 · Static BVH vs. Jolt Broadphase an Legacy-KCC benchmarken](#eng-4b08e4b2) | P0 · Offen | 11 | 3 |
| [PHY-03 · PHY-P03 · Kanonische statische Query-Geometrie für Movement und virtuelle Trefferprüfungen](#eng-52135e30) | P0 · Offen | 11 | 3 |
| [PHY-04 · PHY-P05 · Legacy vs. Hybrid vs. CharacterVirtual per Replay vergleichen](#eng-d74e4a04) | P0 · Offen | 12 | 4 |
| [PHY-04 · Desired Motion / Resolved Collision als generischen Character-Vertrag schneiden](#eng-e8930e09) | P0 · Offen | 13 | 3 |
| [PHY-04 · Vollständige Capsule/Convex 3D Narrowphase und CCD integrieren](#eng-b35a6965) | P0 · Offen | 13 | 4 |
| [PHY-04 · Multi-Plane Sweep-and-Slide und bounded Contact Recovery stabilisieren](#eng-6e50306f) | P0 · Offen | 14 | 3 |
| [PHY-05 · Ground State, Slope-Transitions und Shape-Cast Ground Snap vereinheitlichen](#eng-ec1ebfae) | P0 · Offen | 15 | 2 |
| [PHY-05 · Up/Forward/Down-Step-Solver und Mesh-Internal-Edges prüfen](#eng-f096be1b) | P0 · Offen | 16 | 3 |
| [PHY-05 · Moving-/Rotating-Support mit Start-/Target-Pose und lokalen Anchors](#eng-e4f9a8ba) | P0 · Offen | 16 | 4 |
| [PHY-06 · PHY-P06 · RigidBodyWorld in private Jolt-Module aufteilen](#eng-55df9e9e) | P1 · Offen | 10 | 2 |
| [PHY-06 · PHY-P07 · Dirty Static Sync, Native Shape Sharing und Batch Insert](#eng-8c05be0c) | P0 · Offen | 11 | 3 |
| [PHY-06 · Convex-, Compound-, Static-Mesh- und Heightfield-Shapes über Jolt anbinden](#eng-a57e9fcc) | P1 · Offen | 11 | 4 |
| [PHY-06 · Solver Profiles, Sleeping, CCD-Kosten und Body-Budgets festlegen](#eng-2d281f79) | P1 · Offen | 12 | 3 |
| [PHY-06 · Constraint Registry, Fixed/Hinge/Slider und Joint-Lifecycle pilotieren](#eng-8f09cbc1) | P1 · Offen | 13 | 2 |
| [PHY-06 · Character-/Dynamic-Body- und Character-Pair-Policies definieren](#eng-d91b1305) | P1 · Offen | 17 | 3 |
| [PHY-07 · Collision Channels und symmetrische Pair-/Query-Filter vereinheitlichen](#eng-60dca437) | P0 · Offen | 11 | 2 |
| [PHY-07 · Physics Material Registry und Surface Response aus AST anbinden](#eng-df81c9b9) | P1 · Offen | 12 | 3 |
| [PHY-07 · PHY-P08 · Swept Trigger, Occupancy und kritische Event-Pfade entwickeln](#eng-efb07906) | P0 · Offen | 12 | 3 |
| [PHY-08 · Physics Hot Data, Query Scratch und Batch-Queries benchmarken](#eng-5fbcd0c4) | P1 · Offen | 15 | 5 |
| [PHY-08 · PHY-P09 · Thread-sichere Jolt Contact Capture und Job-System-Integration](#eng-ad0bb793) | P1 · Offen | 16 | 6 |
| [PHY-08 · Fixed-Tick-, Substep- und Physics-Snapshot-Scheduler evaluieren](#eng-1986e358) | P1 · Offen | 17 | 4 |
| [PHY-09 · Canonical Physics State, deterministische Hashes und historische Query-Snapshots](#eng-146543f4) | P0 · Offen | 18 | 5 |
| [PHY-09 · Historischen Hitbox-Asset-/Physics-Pose-Vertrag vorbereiten](#eng-87e1a6ed) | P1 · Offen | 19 | 4 |
| [PHY-10 · PHY-P10a · Cooked Collision Shapes laden und World/Server anbinden](#eng-f1fec137) | P1 · Offen | 12 | 5 |
| [PHY-11 · Physics Production Acceptance und Server-/Movement-/SDK-Gates abnehmen](#eng-4082939a) | P0 · Offen | 20 | 15 |

<a name="eng-16e1c113"></a>

## ENG · P0 | PHY-00 · Query- und Tick-Kosten im echten KCC/6v6 messen

**Offen** · Priorität `high` · Stufe 3 · [02 · NovaCore Engine · Roadmap & Architecture](../reference/Roadmap.md)

**Voraussetzungen**  [ENG · KCC/Jolt/Sandbox-Regression prüfen](BASE.md#eng-bfb8e6c0) · [HQ · Revisionsregister vor Consumer-Test aktualisieren](../../INTEGRATION.md#hq-3d61414d) · [ENG · Nysa Benchmark-Baseline erfassen](BASE.md#eng-e0ef80a2)

**Direkte Folgeaufgaben**  [ENG · PHY-P04 · Static BVH vs. Jolt Broadphase an Legacy-KCC benchmarken](#eng-4b08e4b2) · [ENG · PHY-P05 · Legacy vs. Hybrid vs. CharacterVirtual per Replay vergleichen](#eng-d74e4a04) · [ENG · PHY-P07 · Dirty Static Sync, Native Shape Sharing und Batch Insert](#eng-8c05be0c) · [ENG · Physics Hot Data, Query Scratch und Batch-Queries benchmarken](#eng-5fbcd0c4) · [ENG · Fixed-Tick-, Substep- und Physics-Snapshot-Scheduler evaluieren](#eng-1986e358) · [ENG · Physics Production Acceptance und Server-/Movement-/SDK-Gates abnehmen](#eng-4082939a) · [NEM · SRV-P01b · Server-Ressourcenbaseline und System-Slices erfassen](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/SRV.md#nem-9b86fe40)

Bestand / Quellcode: PhysicsSystem.cpp::stepCharacterMotor, CharacterController.cpp::resolveCharacter, CharacterSweeps.cpp, Nemisis FacilityMotor/GreyboxCollision und MatchRules. Bestehender KCC/Jolt/Sandbox-Gate bleibt Regressions-Nachweis; hier neue instrumentierte Lastskalierung.

Technische Umsetzung: Counter für Full Scans, Broadphase Candidates, Narrowphase Tests, Resolve-/Sweep-/Probe-Aufrufe, Iterationen, Contact-/Scratch-Allokationen und Tick-Phasen hinzufügen. Gleiche feste Routen mit 1/12/32 Charakteren und 512/4096/16384 synthetischen Shapes vergleichen; zunächst nur Kapazitäten testen, die der aktuelle Adapter zulässt. CPU/Compiler, Build, Pin, Collision-Hash, Warmup und Verteilung protokollieren.

Abnahme:

- [ ] Vorhandene Replay-/Contract-Suite am exakten Pin ausführen und Ergebnisse referenzieren <!-- 45948a3a-13b6-5833-b4a5-597c41cc68fc -->
- [ ] P50/P95/P99 und Peak Query-/Tick-Zeiten einschließlich Allokationen messen <!-- 6a065868-0f6e-5739-aa16-bcb1b806f074 -->
- [ ] Lineare Scan-Baseline für statische Szenen und reale Helion/Nysa-Route sichern <!-- 64420f0a-d102-5f75-ad74-772026d7389e -->
- [ ] 60 Hz Baseline, 120/128 Hz nur Benchmark-Kandidaten; Kosten pro Tick und Sekunde ausweisen <!-- 62173510-7883-5d3e-a9f8-d52fd12de891 -->
- [ ] Gemeinsame RND-/AST-Benchmark-Szenen verlinken; keine neue Hardware-Freigabe behaupten <!-- 62c04335-2c9f-50b9-9940-ca7a92de67ee -->

Abhängigkeiten: ENG · P1 | KCC/Jolt/Sandbox-Regression prüfen; HQ · P0 | Revisionsregister vor Consumer-Test aktualisieren; ENG · P0 | Nysa Benchmark-Baseline erfassen

Planung 05.12.2026 · Quellcode-Audit, keine neue Implementierung oder Abnahme. Engine/Game-Pin und Scope vor Umsetzung prüfen; keine Änderung von autoritativen Spielregeln ohne Consumer-/Owner-Gate.

**SRV Consumer-Ergänzung · 06.12.2026:** SRV · Gemeinsame 6v6-Baseline mit separaten Physics Query-, Work-/Deadline- und CPU-Timings korrelieren.

**Weitere Teilschritte**

- [ ] SRV · Gemeinsame 6v6-Baseline mit separaten Physics Query-, Work-/Deadline- und CPU-Timings korrelieren. <!-- b56ffc49-5d0a-5023-b263-3305107b30f5 -->

`16e1c113-10c3-59d7-a40b-f27ac6ff0507` · `Novacore` · `physics` · `PHY-00` · `aaa-plan`
<!-- Nexus 810d2bdd-9a76-594c-b497-063e9741d69c | 2026-12-05T17:35:04.126Z | 2026-12-06T06:48:59.410Z -->

<a name="eng-830fc422"></a>

## ENG · P0 | PHY-01 · PHY-P01a · Contact Keys, Manifold-Dedup und Sortierung härten

**Offen** · Priorität `high` · Stufe 3 · [02 · NovaCore Engine · Roadmap & Architecture](../reference/Roadmap.md)

**Voraussetzungen**  [ENG · KCC/Jolt/Sandbox-Regression prüfen](BASE.md#eng-bfb8e6c0)

**Direkte Folgeaufgaben**  [ENG · Multi-Plane Sweep-and-Slide und bounded Contact Recovery stabilisieren](#eng-6e50306f) · [ENG · Canonical Physics State, deterministische Hashes und historische Query-Snapshots](#eng-146543f4)

Bestand / Quellcode: CharacterContacts.cpp::appendContact/finalizeContacts; CharacterSweeps.cpp::findEarliestSweepHits. Epsilon-Vergleiche im Sortierprädikat können die strikte schwache Ordnung verletzen; Dedup heute nach Collider-ID/Rolle.

Technische Umsetzung: Endliche Eingaben prüfen, feste lexikografische Keys aus stabiler ID, SubShape, Role, quantisierter TOI/Normalenrichtung verwenden. Geometrisches Near-Merge separat nach Sortierung. Bestehende Multi-Plane-Ecken als Contract erhalten, zusätzliche Feature-ID für Mesh-Kontakte vorbereiten; alte Hash-Serialisierung nur bewusst versionieren.

Abnahme:

- [ ] Fast gleiche TOIs und Normalen mit Permutationen prüfen <!-- 76bead8b-0baa-5eae-8ac6-0ec1e8ea943a -->
- [ ] Strict weak ordering und deterministische Contact Keys per Property-Test belegen <!-- 71f78593-7339-5d17-b039-215b657cfcb4 -->
- [ ] Mehrere geometrisch verschiedene Kontakte desselben Colliders erhalten <!-- 5661e3a9-a3f4-5b37-ad88-1960c837d5c3 -->
- [ ] Corner-/Support-/720-Tick-Replays alt/neu diffen; beabsichtigte Änderungen erklären <!-- 2ee2c544-cc39-513e-8b5e-76f963664dc0 -->
- [ ] Keine Sortierabhängigkeit von Pointer oder ungeordneten Container-Iterationen <!-- 6bdf2834-6b1c-52ae-92c6-0009c39de875 -->

Abhängigkeiten: ENG · P1 | KCC/Jolt/Sandbox-Regression prüfen

Planung 05.12.2026 · Quellcode-Audit, keine neue Implementierung oder Abnahme. Engine/Game-Pin und Scope vor Umsetzung prüfen; keine Änderung von autoritativen Spielregeln ohne Consumer-/Owner-Gate.

`830fc422-80d7-5d7c-94c7-a9413855a370` · `Novacore` · `physics` · `PHY-01` · `aaa-plan`
<!-- Nexus 92a373e1-237c-5590-8fab-f36cd2392a46 | 2026-12-05T17:35:04.126Z | 2026-12-05T17:35:04.126Z -->

<a name="eng-fac0bbd3"></a>

## ENG · P0 | PHY-01 · PHY-P01b · Collision-Toleranzen, TOI und begrenzte Recovery validieren

**Offen** · Priorität `high` · Stufe 3 · [02 · NovaCore Engine · Roadmap & Architecture](../reference/Roadmap.md)

**Voraussetzungen**  [ENG · KCC/Jolt/Sandbox-Regression prüfen](BASE.md#eng-bfb8e6c0)

**Direkte Folgeaufgaben**  [NEM · PHY-P02a · dt und Support-Informationen durch Facility/Greybox reichen](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/PHY.md#nem-5cb2cd1d) · [ENG · PHY-P02b · Gemeinsame Stance- und Stand-up-Clearance implementieren](#eng-75b2a527) · [ENG · Relative Sweeps auch bei stationären Charakteren absichern](#eng-406004c8) · [ENG · Collider Store, generative Handles und World-Revisionsverträge entwickeln](#eng-7e494cde) · [ENG · Gemeinsame Ray-/Shape-/Overlap-Query-API mit Filter und Fehlerstatus schneiden](#eng-d7a18692) · [ENG · PHY-P03 · Kanonische statische Query-Geometrie für Movement und virtuelle Trefferprüfungen](#eng-52135e30) · [ENG · Vollständige Capsule/Convex 3D Narrowphase und CCD integrieren](#eng-b35a6965)

Bestand / Quellcode: CharacterSweeps.cpp (0,003F/travelLength; Endbereich ≥0,9999), CharacterController.cpp::canSnapToSurface/resolveSidePenetrations, PhysicsWorld::addStaticCollider/setColliderKinematics, PhysicsSystem.cpp.

Technische Umsetzung: Meter-, Winkel- und dimensionslose TOI-Toleranzen getrennt definieren. Hart kodierte zusätzliche Sweep-Distanz bewusst von skinWidth trennen oder über gemeinsames Profil führen. Vollständige finite/range/positive-dimension/ID-Validierung auch für yaw=0; doppelte IDs ablehnen. Ground-Snap über Ramp-Rise, Iterationsende und Restpenetration als Prüfstellen. Kein willkürlicher Positions-Teleport.

Abnahme:

- [ ] Skin 1/3/8 mm und sehr kleine/große Bewegungen testen <!-- 62feb754-c841-5616-b488-9ae5bdf42e96 -->
- [ ] NaN/Inf, ungültige Ausdehnungen, doppelte IDs und invalides dt ablehnen <!-- 2a204171-71f6-5ff3-9099-9ad8e9d853d5 -->
- [ ] Rampen mit hoher Rise, Zwischenboden, Decken und Spawn-Overlap prüfen <!-- fb1f3122-d4c6-5aea-8662-40c3286b6cd9 -->
- [ ] Iteration exhaustion / correction / remaining penetration explizit melden <!-- 5c66c7b9-6cbc-51e0-a960-93e7144e7716 -->
- [ ] Fuzzing/Sanitizer und Legacy-Replays mit versionierten Toleranzen <!-- 8c30ece2-2425-5cfc-b613-8dcc5e37316a -->

Abhängigkeiten: ENG · P1 | KCC/Jolt/Sandbox-Regression prüfen

Planung 05.12.2026 · Quellcode-Audit, keine neue Implementierung oder Abnahme. Engine/Game-Pin und Scope vor Umsetzung prüfen; keine Änderung von autoritativen Spielregeln ohne Consumer-/Owner-Gate.

`fac0bbd3-aca4-55e7-821e-0d27f42a14cf` · `Novacore` · `physics` · `PHY-01` · `aaa-plan`
<!-- Nexus ecc79a0a-659e-57e1-b17d-35b63e9ad5ac | 2026-12-05T17:35:04.126Z | 2026-12-05T17:35:04.126Z -->

<a name="eng-75b2a527"></a>

## ENG · P0 | PHY-01 · PHY-P02b · Gemeinsame Stance- und Stand-up-Clearance implementieren

**Offen** · Priorität `high` · Stufe 4 · [02 · NovaCore Engine · Roadmap & Architecture](../reference/Roadmap.md)

**Voraussetzungen**  [ENG · PHY-P01b · Collision-Toleranzen, TOI und begrenzte Recovery validieren](#eng-fac0bbd3)

**Direkte Folgeaufgaben**  [ENG · PHY-P05 · Legacy vs. Hybrid vs. CharacterVirtual per Replay vergleichen](#eng-d74e4a04) · [ENG · Desired Motion / Resolved Collision als generischen Character-Vertrag schneiden](#eng-e8930e09) · [ENG · Up/Forward/Down-Step-Solver und Mesh-Internal-Edges prüfen](#eng-f096be1b) · [NEM · Authored Collision Proxy Roundtrip und gemeinsamen Facility-Motor integrieren](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/PHY.md#nem-2383a676) · [STU · PHY-P10b · Physics Inspector, Collision Authoring und Debug Draw in vorhandene Views integrieren](../../studio/tasks/PHY.md#stu-f1c84b48) · [NEM · Bestätigte Stance Height und Landing Events in Nemisis übernehmen](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/MOV.md#nem-9a71f2a1)

Bestand / Quellcode: PhysicsSystem.cpp::stepCharacterMotor setzt capsuleHeight bereits vor Resolve; crouchBlocked wird im untersuchten Körper nicht gesetzt. Nemisis canStandFromCrouch und FacilityMotor besitzen separaten Test, Sliding-Ausnahme prüfen.

Technische Umsetzung: Generische TryResizeCapsule API mit Fußanker, Shape-Overlap/zusätzlichem Raum, maximal zulässiger Höhe und Blockierungsgrund. Standing/Crouch-Werte als Profile erhalten (Engine 1,20 m; Game 1,33 m crouched). Game-Adapter zunächst kompatibel; spätere Narrowphase verwendet echte Capsule.

Abnahme:

- [ ] Engine und Game: Stehen unter niedriger Decke ablehnen <!-- fecfb6e5-34c4-535a-b006-a37018e8e82b -->
- [ ] Slide-Ende, Jump/Landing, schräge Decke und seitliche Kante testen <!-- f9066e07-2548-5cdf-8d49-b0a672820388 -->
- [ ] Füße bei normalem Resize unverändert; Camera nur bestätigte Höhe <!-- e9e72d49-c375-55ae-beba-e91663f0e73a -->
- [ ] crouchBlocked/Event und Replay State werden tatsächlich gesetzt <!-- 93916f1a-1f55-515a-845b-ddfce159fbe3 -->
- [ ] 0,42 m Radius/1,80 m Standing und getrennte Crouch-Profile beibehalten <!-- f7f59766-dbe8-5051-a596-10e47bf507bf -->

Abhängigkeiten: PHY-01 / PHY-P01b · Collision-Toleranzen, TOI und begrenzte Recovery validieren

Planung 05.12.2026 · Quellcode-Audit, keine neue Implementierung oder Abnahme. Engine/Game-Pin und Scope vor Umsetzung prüfen; keine Änderung von autoritativen Spielregeln ohne Consumer-/Owner-Gate.

MOV-Integration (05.12.2026): MOV-04: gemeinsame PHY Clearance für alle Stance-Transitions, einschließlich Slide Exit; bestätigte Capsule Height/Fraction an Kamera/Animation und Gameplay liefern.

**Weitere Teilschritte**

- [ ] Slide-Ende unter niedrigem Dach und Standing-/Crouch-Eye-Parität prüfen <!-- deba1c2b-8cc9-5da0-a063-3341dfd95ed4 -->

`75b2a527-a2cb-514c-95e6-b40f4ade6814` · `Novacore` · `physics` · `PHY-01` · `aaa-plan`
<!-- Nexus de68373a-58d6-51ec-abee-21dc4a4917a6 | 2026-12-05T17:35:04.126Z | 2026-12-05T18:16:44.732Z -->

<a name="eng-406004c8"></a>

## ENG · P0 | PHY-01 · Relative Sweeps auch bei stationären Charakteren absichern

**Offen** · Priorität `high` · Stufe 5 · [02 · NovaCore Engine · Roadmap & Architecture](../reference/Roadmap.md)

**Voraussetzungen**  [ENG · PHY-P01b · Collision-Toleranzen, TOI und begrenzte Recovery validieren](#eng-fac0bbd3) · [NEM · PHY-P02a · dt und Support-Informationen durch Facility/Greybox reichen](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/PHY.md#nem-5cb2cd1d)

**Direkte Folgeaufgaben**  [ENG · PHY-P05 · Legacy vs. Hybrid vs. CharacterVirtual per Replay vergleichen](#eng-d74e4a04) · [ENG · Vollständige Capsule/Convex 3D Narrowphase und CCD integrieren](#eng-b35a6965) · [ENG · Moving-/Rotating-Support mit Start-/Target-Pose und lokalen Anchors](#eng-e4f9a8ba) · [ENG · PHY-P08 · Swept Trigger, Occupancy und kritische Event-Pfade entwickeln](#eng-efb07906)

Bestand / Quellcode: CharacterSweeps.cpp::sweepCharacter: nahezu null remaining beendet Iteration; relative Bewegung wird erst in findEarliestSweepHits ausgewertet.

Technische Umsetzung: Movement der Collider auch bei null gewünschter Eigenbewegung berücksichtigen; konservative Swept Bounds für beide Pfade. Definition von TOI und Kontakt bei bewegtem Collider, kontrollierte Push-/Crush-/Recovery-Policy. Endliche Iterationen und klare Fehlerdiagnose.

Abnahme:

- [ ] Stillstehender Character gegen herannahende Wand <!-- 3f548906-3e88-5d18-9da4-d66a6cdd4f4b -->
- [ ] Vertikale und horizontale Plattform, dünne bewegte Tür und gegenläufige Bewegung <!-- 5f687198-6a1a-509d-854f-c166aca8f3e8 -->
- [ ] Start-overlap, Zero-motion, End-of-tick-Touch und Restpenetration <!-- f10aa8ab-0d20-50c6-b1e9-a8a640c2abcc -->
- [ ] Kinematik genau einmal fortschreiben; Legacy-Regression <!-- 0f0cfb1c-7537-5940-8aa9-2e72d18f56bf -->
- [ ] Repro mit dokumentiertem start/target pose, dt und erwartetem Ergebnis <!-- 98419bc3-c1b0-5072-a9df-0dce7eb15e3a -->

Abhängigkeiten: PHY-01 / PHY-P01b · Collision-Toleranzen, TOI und begrenzte Recovery validieren; PHY-01 / PHY-P02a · dt und Support-Informationen durch Facility/Greybox reichen

Planung 05.12.2026 · Quellcode-Audit, keine neue Implementierung oder Abnahme. Engine/Game-Pin und Scope vor Umsetzung prüfen; keine Änderung von autoritativen Spielregeln ohne Consumer-/Owner-Gate.

`406004c8-b3b2-54ac-ac0a-b72e5d9a4a86` · `Novacore` · `physics` · `PHY-01` · `aaa-plan`
<!-- Nexus e7b4c6aa-fa68-512a-9ba3-ca33ca69a204 | 2026-12-05T17:35:04.126Z | 2026-12-05T17:35:04.126Z -->

<a name="eng-7e494cde"></a>

## ENG · P0 | PHY-02 · Collider Store, generative Handles und World-Revisionsverträge entwickeln

**Offen** · Priorität `high` · Stufe 9 · [02 · NovaCore Engine · Roadmap & Architecture](../reference/Roadmap.md)

**Voraussetzungen**  [ENG · PHY-P01b · Collision-Toleranzen, TOI und begrenzte Recovery validieren](#eng-fac0bbd3) · [ENG · GUID, Revision und atomare Registry-Mounts einführen](AST.md#eng-73a3d481) · [ENG · Collision-/Surface-Cook-Vertrag für Render, Physics und Server](AST.md#eng-24e48618)

**Direkte Folgeaufgaben**  [ENG · Gemeinsame Ray-/Shape-/Overlap-Query-API mit Filter und Fehlerstatus schneiden](#eng-d7a18692) · [ENG · PHY-P04 · Static BVH vs. Jolt Broadphase an Legacy-KCC benchmarken](#eng-4b08e4b2) · [ENG · Moving-/Rotating-Support mit Start-/Target-Pose und lokalen Anchors](#eng-e4f9a8ba) · [ENG · PHY-P06 · RigidBodyWorld in private Jolt-Module aufteilen](#eng-55df9e9e) · [ENG · PHY-P07 · Dirty Static Sync, Native Shape Sharing und Batch Insert](#eng-8c05be0c) · [ENG · Convex-, Compound-, Static-Mesh- und Heightfield-Shapes über Jolt anbinden](#eng-a57e9fcc) · [ENG · Constraint Registry, Fixed/Hinge/Slider und Joint-Lifecycle pilotieren](#eng-8f09cbc1) · [ENG · Collision Channels und symmetrische Pair-/Query-Filter vereinheitlichen](#eng-60dca437) · [ENG · SRV-P06a · Isolierte MatchInstance und immutable Simulation Snapshots definieren](SRV.md#eng-eaff4db6)

Bestand / Quellcode: CharacterController.hpp PhysicsWorld besitzt vector<StaticCollider>, String-ID und lineare Suche; RigidBodyWorld besitzt bereits world/index/generation.

Technische Umsetzung: Gemeinsamen ColliderHandle/ShapeHandle/BodyHandle mit World Ownership und Generation, stable application IDs getrennt von Laufzeit-IDs, immutable Shape Registry, Collider Instances mit lokalen Transform-/Filter-/Material-Refs. Topology, static geometry, dynamic transform, material revision getrennt; transaktionale Command Buffer und Snapshots. Legacy API kompatibel halten.

Abnahme:

- [ ] Stale/foreign Handle, Slot Reuse, Reset, doppelte IDs testen <!-- df7e8171-3b57-54b3-a465-4011f35b8559 -->
- [ ] Shared immutable Shape für mehrere Instanzen nachweisen <!-- 23a89e23-17ab-56e9-9795-fd32b7c36e00 -->
- [ ] Unveränderte World erzeugt keine neue Topology Revision <!-- 287e88b0-f336-52d2-8f24-f673edb4e6a2 -->
- [ ] Dirty Änderungen und Commands atomar oder eindeutig invalidiert <!-- e75f7895-6f1f-52c7-8d4f-92e6d1a2835d -->
- [ ] Keine native Jolt-ID oder Renderer-Pointer in öffentlicher API/Netzwerkdaten <!-- 2b921eda-4a8d-5d62-a641-e797a7989119 -->

Abhängigkeiten: PHY-01 / PHY-P01b · Collision-Toleranzen, TOI und begrenzte Recovery validieren; ENG · P0 | AST-03 · GUID, Revision und atomare Registry-Mounts einführen; ENG · P1 | AST-05 · Collision-/Surface-Cook-Vertrag für Render, Physics und Server

Planung 05.12.2026 · Quellcode-Audit, keine neue Implementierung oder Abnahme. Engine/Game-Pin und Scope vor Umsetzung prüfen; keine Änderung von autoritativen Spielregeln ohne Consumer-/Owner-Gate.

**CORE Consumer-Ergänzung · 06.12.2026:** World identity/generation/epoch-Konvention aus CORE-01 verwenden, konkrete Collider Handle/WorldRevision bleiben PHY; EntityRef nicht mit Native Jolt ID vermischen.

**Weitere Teilschritte**

- [ ] World identity/generation/epoch-Konvention aus CORE-01 verwenden, konkrete Collider Handle/WorldRevision bleiben PHY; EntityRef nicht mit Native Jolt ID vermischen. <!-- c83fc82c-9270-53b5-984f-74025ea6bd21 -->

`7e494cde-b3dd-5d71-a760-b0eae85aa742` · `Novacore` · `physics` · `PHY-02` · `aaa-plan`
<!-- Nexus 66783f57-4baf-5ba8-99ff-28576bd679df | 2026-12-05T17:35:04.126Z | 2026-12-06T11:26:50.395Z -->

<a name="eng-d7a18692"></a>

## ENG · P0 | PHY-03 · Gemeinsame Ray-/Shape-/Overlap-Query-API mit Filter und Fehlerstatus schneiden

**Offen** · Priorität `high` · Stufe 10 · [02 · NovaCore Engine · Roadmap & Architecture](../reference/Roadmap.md)

**Voraussetzungen**  [ENG · Collider Store, generative Handles und World-Revisionsverträge entwickeln](#eng-7e494cde) · [ENG · PHY-P01b · Collision-Toleranzen, TOI und begrenzte Recovery validieren](#eng-fac0bbd3)

<details><summary>13 direkte Folgeaufgaben</summary>

[ENG · PHY-P04 · Static BVH vs. Jolt Broadphase an Legacy-KCC benchmarken](#eng-4b08e4b2) · [ENG · PHY-P03 · Kanonische statische Query-Geometrie für Movement und virtuelle Trefferprüfungen](#eng-52135e30) · [ENG · Desired Motion / Resolved Collision als generischen Character-Vertrag schneiden](#eng-e8930e09) · [ENG · Vollständige Capsule/Convex 3D Narrowphase und CCD integrieren](#eng-b35a6965) · [ENG · Convex-, Compound-, Static-Mesh- und Heightfield-Shapes über Jolt anbinden](#eng-a57e9fcc) · [ENG · Collision Channels und symmetrische Pair-/Query-Filter vereinheitlichen](#eng-60dca437) · [ENG · PHY-P08 · Swept Trigger, Occupancy und kritische Event-Pfade entwickeln](#eng-efb07906) · [ENG · Typisierte Traversal Candidates, Motion Curves und sichere Entry/Exit Contracts entwickeln](MOV.md#eng-4df24cd6) · [NEM · SRV-P06c · Autoritative Spawn- und Respawn-Validierung erweitern](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/SRV.md#nem-b346d109) · [ENG · ANM-P06d · Foot Contact, Pelvis Compensation und Support-relative IK entwickeln](ANM.md#eng-a76ecc1a) · [ENG · GPL-P07e · Generische Interaction Definitions, Candidate- und Commit-Vertrag entwickeln](GPL.md#eng-5f36529c) · [NEM · WLD-P02d · Lokalen Playtest als abgestufte World-Validation organisieren](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/WLD.md#nem-5194d91a) · [ENG · WLD-P09c · Authored Spawn-/Traversal-Profile und Clearance-Reports bereitstellen](WLD.md#eng-a094bcf2)

</details>

Bestand / Quellcode: PhysicsWorld nur spezialisierte Character Queries; RigidBodyWorld raycast optional kann Miss/Fehler nicht trennen, castShape/overlapShape haben queried/error/tick; neue Shapes aktuell pro Query.

Technische Umsetzung: Backend-neutrale finite ray/displacement, Shape Cast (Sphere/Capsule/Box/Convex), Overlap, Any/Closest/All/Manifold-Collector; WorldRevision/Tick, SubShape IDs, true contact points, normal, fraction/penetration, Surface/Material IDs. QueryFilter und CapacityOverflow klar von Miss trennen. Legacy/Jolt-Adapter, reusable prepared shapes/scratch; sortierte Ergebnisse.

Abnahme:

- [ ] Analytische Primitive-Fixtures, finite rays und Null-/invalid input prüfen <!-- 7024f900-e7a8-593b-884a-b88dc80045f8 -->
- [ ] Gültiger Miss, invalid, unavailable, overflow und revision mismatch getrennt <!-- 515133af-7f43-578e-b6f3-bc18eedf9e8d -->
- [ ] Closest/Any/All und Filter/Sensor/Self-exclusion verifizieren <!-- 79225696-f162-53d5-b80a-65cfb852dfd3 -->
- [ ] Shape reuse ohne Allocations in häufigen Queries messen <!-- 7fa1365f-d47a-5cd1-804b-45086d83deff -->
- [ ] Headless Build mit und ohne Jolt; öffentliche API ohne JPH-Typen <!-- 0b41ffe2-45b0-5e84-a3ea-59ae09fe966b -->

Abhängigkeiten: PHY-02 / Collider Store, generative Handles und World-Revisionsverträge entwickeln; PHY-01 / PHY-P01b · Collision-Toleranzen, TOI und begrenzte Recovery validieren

Planung 05.12.2026 · Quellcode-Audit, keine neue Implementierung oder Abnahme. Engine/Game-Pin und Scope vor Umsetzung prüfen; keine Änderung von autoritativen Spielregeln ohne Consumer-/Owner-Gate.

**ANM Consumer-Ergänzung · 06.12.2026:** ANM: Foot Placement und Presentation Clearance konsumieren gemeinsame PHY ray/shape queries mit support anchor/revision und status; keine zweite Query-Technologie.

**GPL-Consumer-Vertrag (06.12.2026, geplant):** GPL Interaction Candidates konsumieren gemeinsames Query API inklusive Fehlerstatus, Filter und stabile Collider-IDs.

World Deep Dive 06.12.2026 · Ergänzung (WLD, offen):
World spawn seam/support, editor validation and typed interaction/traversal query nutzen common PHY query/error contract.

**Weitere Teilschritte**

- [ ] ANM: Foot Placement und Presentation Clearance konsumieren gemeinsame PHY ray/shape queries mit support anchor/revision und status; keine zweite Query-Technologie. <!-- 34592c58-8f94-5bdc-a8b5-5e4f32289a8a -->
- [ ] GPL Interaction Candidates konsumieren gemeinsames Query API inklusive Fehlerstatus, Filter und stabile Collider-IDs. <!-- 3c81b5fb-92bd-5572-b57d-3f51897316be -->
- [ ] World spawn seam/support, editor validation and typed interaction/traversal query nutzen common PHY query/error contract. <!-- 71870dac-1d43-5aee-b11b-04ed1e3382f4 -->

`d7a18692-6a53-56ac-995e-70dc12562763` · `Novacore` · `physics` · `PHY-03` · `aaa-plan`
<!-- Nexus 9a79854a-3834-5b14-a130-dc95232517b9 | 2026-12-05T17:35:04.126Z | 2026-12-06T13:18:24.828Z -->

<a name="eng-4b08e4b2"></a>

## ENG · P0 | PHY-03 · PHY-P04 · Static BVH vs. Jolt Broadphase an Legacy-KCC benchmarken

**Offen** · Priorität `high` · Stufe 11 · [02 · NovaCore Engine · Roadmap & Architecture](../reference/Roadmap.md)

**Voraussetzungen**  [ENG · Query- und Tick-Kosten im echten KCC/6v6 messen](#eng-16e1c113) · [ENG · Collider Store, generative Handles und World-Revisionsverträge entwickeln](#eng-7e494cde) · [ENG · Gemeinsame Ray-/Shape-/Overlap-Query-API mit Filter und Fehlerstatus schneiden](#eng-d7a18692)

**Direkte Folgeaufgaben**  [ENG · PHY-P05 · Legacy vs. Hybrid vs. CharacterVirtual per Replay vergleichen](#eng-d74e4a04) · [ENG · Physics Hot Data, Query Scratch und Batch-Queries benchmarken](#eng-5fbcd0c4) · [ENG · WLD-P05a · World-Bounds-Index und statische/räumliche Membership-Verträge definieren](WLD.md#eng-96b21e4d)

Bestand / Quellcode: CharacterController.cpp, CharacterSweeps.cpp, CharacterProbes.cpp scannen Collider; BoxYawFrame/Circle-AABB lokal günstig, kein übergeordneter World-Index.

Technische Umsetzung: Konservativen CandidateProvider für swept capsule AABB inklusive skin, snap, step, relative Collider Motion entwickeln. Legacy linear als Referenz, statischen BVH oder Jolt broad/narrow query path pilotieren. Bei BVH kompakte Nodes, Leaf/Split/SAH-Varianten und iterative Traversierung mit Scratch; dirty proxies statt rebuild. Stable candidate IDs; keinen permanenten Doppelindex ohne Messnutzen.

Abnahme:

- [ ] Random AABBs/Sweeps gegen vollständigen Scan vergleichen: keine false negatives <!-- affec54d-64f4-5421-814c-7d265c1f20ab -->
- [ ] 512/4096/16384 Collider, 1/12/32 Characters und mehrere Maps messen <!-- df312842-13a0-5cae-85a1-24a4c551fc46 -->
- [ ] P95/P99 Candidates, Narrowphase, Memory und Rebuild/Refit erfassen <!-- 907e2567-219d-54d2-aefc-c635b9972f0d -->
- [ ] Deterministische Kandidatenordnung und vollständige KCC-Replay-Parität <!-- 216c4f80-af22-581e-9c32-ab77a338469a -->
- [ ] ADR für gewählten Backend-Pfad und Fallback; kein voreiliger Rewrite <!-- 250383a9-92a3-57ad-a201-d0f33be32c9a -->

Abhängigkeiten: PHY-00 / Query- und Tick-Kosten im echten KCC/6v6 messen; PHY-02 / Collider Store, generative Handles und World-Revisionsverträge entwickeln; PHY-03 / Gemeinsame Ray-/Shape-/Overlap-Query-API mit Filter und Fehlerstatus schneiden

Planung 05.12.2026 · Quellcode-Audit, keine neue Implementierung oder Abnahme. Engine/Game-Pin und Scope vor Umsetzung prüfen; keine Änderung von autoritativen Spielregeln ohne Consumer-/Owner-Gate.

World Deep Dive 06.12.2026 · Ergänzung (WLD, offen):
World static spatial index and PHY broadphase getrennte consumers derselben canonical source; BVH oracle und 512/4096/16384 collider tests gemeinsam.

**Weitere Teilschritte**

- [ ] World static spatial index and PHY broadphase getrennte consumers derselben canonical source; BVH oracle und 512/4096/16384 collider tests gemeinsam. <!-- c33227b7-945f-560d-bbc5-8f877cb04759 -->

`4b08e4b2-e032-5e21-ac8e-eb25d2af9e05` · `Novacore` · `physics` · `PHY-03` · `aaa-plan`
<!-- Nexus 42f550d0-199b-5bc9-90cd-289776f967a8 | 2026-12-05T17:35:04.126Z | 2026-12-06T13:18:24.828Z -->

<a name="eng-52135e30"></a>

## ENG · P0 | PHY-03 · PHY-P03 · Kanonische statische Query-Geometrie für Movement und virtuelle Trefferprüfungen

**Offen** · Priorität `high` · Stufe 11 · [02 · NovaCore Engine · Roadmap & Architecture](../reference/Roadmap.md)

**Voraussetzungen**  [ENG · Gemeinsame Ray-/Shape-/Overlap-Query-API mit Filter und Fehlerstatus schneiden](#eng-d7a18692) · [ENG · Collision-/Surface-Cook-Vertrag für Render, Physics und Server](AST.md#eng-24e48618) · [ENG · PHY-P01b · Collision-Toleranzen, TOI und begrenzte Recovery validieren](#eng-fac0bbd3)

**Direkte Folgeaufgaben**  [ENG · Canonical Physics State, deterministische Hashes und historische Query-Snapshots](#eng-146543f4) · [NEM · PHY-P03 Consumer · Range/Match auf gemeinsame World Queries migrieren](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/PHY.md#nem-f82fb27b) · [ENG · Replication Relevance, Priority Aging und Interest Management pilotieren](NET.md#eng-7fb921dd)

Bestand / Quellcode: Nemisis DevTargetRange.cpp::hitBoxDistance/traceDevRangeShot verwendet AABBs; MatchRules.cpp::resolveShot übernimmt statische Box-Prüfung; KCC benutzt Ramp-Höhenfelder und yaw-Boxen.

Technische Umsetzung: Kanonische Collision-Shape-Quelle mit expliziten Query-Klassen. Geometrische Parität für gleiche Klassen nachweisen, geneigte Rampen/Wedges und orientierte Collider korrekt repräsentieren. Nur absichtlich autorisierte Movement-Proxy-Abweichungen in Map-Metadata erlauben. Erst Vergleichsmodus, dann Consumer-Wechsel; virtuelle Treffer-/Spielregeln im Game.

Abnahme:

- [ ] Rampen: Treffer-/Miss-Referenz gegen tatsächliche geneigte Form <!-- 2067470b-8779-588b-9d21-56fec8b61b65 -->
- [ ] Yaw-/orthogonale/komplexe Collider und sichtbare Öffnungen prüfen <!-- d3e9fb81-0a34-5e27-af38-9f08c4f8fdb0 -->
- [ ] Gleiche WorldRevision für Gameplay und Movement Queries <!-- 0e3c4aea-b764-5518-94a9-fb1e652efa69 -->
- [ ] Keine stillen Fehlermiss- oder Proxy-Abweichungen; dokumentierter Vergleich <!-- 0a741ce5-b85d-5722-a1dd-8c61a8d5a750 -->
- [ ] Alte statische Match-/Range-Contract-Tests und neue analytische Fixtures <!-- c047a038-a776-5750-86b4-d614fdedda39 -->

Abhängigkeiten: PHY-03 / Gemeinsame Ray-/Shape-/Overlap-Query-API mit Filter und Fehlerstatus schneiden; ENG · P1 | AST-05 · Collision-/Surface-Cook-Vertrag für Render, Physics und Server; PHY-01 / PHY-P01b · Collision-Toleranzen, TOI und begrenzte Recovery validieren

Planung 05.12.2026 · Quellcode-Audit, keine neue Implementierung oder Abnahme. Engine/Game-Pin und Scope vor Umsetzung prüfen; keine Änderung von autoritativen Spielregeln ohne Consumer-/Owner-Gate.

NET-Integration (06.12.2026): NET-P03/NET-F07: Dieselbe PHY-P03-Aufgabe bleibt kanonisch. Historische Query-Klasse muss dieselbe World Revision nutzen.

World Deep Dive 06.12.2026 · Ergänzung (WLD, offen):
WLD canonical collider/query geometry für alle map adapters und terrain; render cells/LOD beeinflussen Gameplay-Queries nicht.

**Weitere Teilschritte**

- [ ] NET-T14: Static Query Parity für Ramp/OBB und Fehlerstatus/Miss belegen <!-- 58ab202f-1054-5eac-9429-81aa770bdb7a -->
- [ ] WLD canonical collider/query geometry für alle map adapters und terrain; render cells/LOD beeinflussen Gameplay-Queries nicht. <!-- 560e850e-f864-513a-a31f-d7dcea0532c5 -->

`52135e30-405b-566d-9d0a-15fb9169746c` · `Novacore` · `physics` · `PHY-03` · `aaa-plan`
<!-- Nexus 2e914bd9-73bc-5b1d-ad08-1897547d141e | 2026-12-05T17:35:04.126Z | 2026-12-06T13:18:24.828Z -->

<a name="eng-d74e4a04"></a>

## ENG · P0 | PHY-04 · PHY-P05 · Legacy vs. Hybrid vs. CharacterVirtual per Replay vergleichen

**Offen** · Priorität `high` · Stufe 12 · [02 · NovaCore Engine · Roadmap & Architecture](../reference/Roadmap.md)

**Voraussetzungen**  [ENG · Query- und Tick-Kosten im echten KCC/6v6 messen](#eng-16e1c113) · [ENG · PHY-P04 · Static BVH vs. Jolt Broadphase an Legacy-KCC benchmarken](#eng-4b08e4b2) · [ENG · PHY-P02b · Gemeinsame Stance- und Stand-up-Clearance implementieren](#eng-75b2a527) · [ENG · Relative Sweeps auch bei stationären Charakteren absichern](#eng-406004c8)

**Direkte Folgeaufgaben**  [ENG · Desired Motion / Resolved Collision als generischen Character-Vertrag schneiden](#eng-e8930e09) · [ENG · Vollständige Capsule/Convex 3D Narrowphase und CCD integrieren](#eng-b35a6965)

Bestand / Quellcode: tests/character_virtual_comparison.cpp: Referenz 32-cm-Stufe Legacy z=4,000 m, Jolt z=3,865 m; Differenz 13,5 cm erwartet/als Gate dokumentiert, nicht neu gemessen.

Technische Umsetzung: Bestehende Suite erweitern: A Legacy mit Index, B eigener Motor/Response mit Jolt Shape Queries, C CharacterVirtual Adapter. Identische Eingaben, Shapes, dt, tolerances und Support States. Auf Stufen, glancing contacts, corners, steep slopes, mesh seams, crouch, fast moves, platforms und Traversal-Replay vergleichen. Entscheidung nach Korrektheit/Movement/Performance; kein ungeprüfter Wechsel.

Abnahme:

- [ ] Historischen 35-mm-Vergleich und 32-cm-Curb-Mismatch erneut charakterisieren <!-- b1b41afa-caa4-5c48-8311-ab0d9e3b5062 -->
- [ ] Routen mit Nemisis echten Movement-Replays und Kontakt-/State-Hashes <!-- 8ce3b875-7ba1-58da-b75e-302f0342dc78 -->
- [ ] Max/p95 Positions-, Velocity-, Ground-/Event-Differenzen dokumentieren <!-- 93510dc8-4781-5912-81b8-23030fadf6fa -->
- [ ] CPU Query/Tick-Zeit, Memory und deterministische Wiederholbarkeit vergleichen <!-- 38b0bad3-c479-53ba-a3bd-43bb14fceaf7 -->
- [ ] ADR + Owner-Movement-Akzeptanz vor Backend-Aktivierung; ohne Jolt weiter buildbar <!-- 0b97bbd1-33fb-51f9-bd8f-b06ea631024d -->

Abhängigkeiten: PHY-00 / Query- und Tick-Kosten im echten KCC/6v6 messen; PHY-03 / PHY-P04 · Static BVH vs. Jolt Broadphase an Legacy-KCC benchmarken; PHY-01 / PHY-P02b · Gemeinsame Stance- und Stand-up-Clearance implementieren; PHY-01 / Relative Sweeps auch bei stationären Charakteren absichern

Planung 05.12.2026 · Quellcode-Audit, keine neue Implementierung oder Abnahme. Engine/Game-Pin und Scope vor Umsetzung prüfen; keine Änderung von autoritativen Spielregeln ohne Consumer-/Owner-Gate.

`d74e4a04-f66c-51a6-ae8f-5bbea813a7fc` · `Novacore` · `physics` · `PHY-04` · `aaa-plan`
<!-- Nexus 76bec508-eca4-5f1e-9164-cb779e252f40 | 2026-12-05T17:35:04.126Z | 2026-12-05T17:35:04.126Z -->

<a name="eng-e8930e09"></a>

## ENG · P0 | PHY-04 · Desired Motion / Resolved Collision als generischen Character-Vertrag schneiden

**Offen** · Priorität `high` · Stufe 13 · [02 · NovaCore Engine · Roadmap & Architecture](../reference/Roadmap.md)

**Voraussetzungen**  [ENG · Gemeinsame Ray-/Shape-/Overlap-Query-API mit Filter und Fehlerstatus schneiden](#eng-d7a18692) · [ENG · PHY-P02b · Gemeinsame Stance- und Stand-up-Clearance implementieren](#eng-75b2a527) · [ENG · PHY-P05 · Legacy vs. Hybrid vs. CharacterVirtual per Replay vergleichen](#eng-d74e4a04)

**Direkte Folgeaufgaben**  [ENG · Multi-Plane Sweep-and-Slide und bounded Contact Recovery stabilisieren](#eng-6e50306f) · [ENG · Character-/Dynamic-Body- und Character-Pair-Policies definieren](#eng-d91b1305) · [ENG · Canonical Physics State, deterministische Hashes und historische Query-Snapshots](#eng-146543f4) · [NEM · Authored Collision Proxy Roundtrip und gemeinsamen Facility-Motor integrieren](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/PHY.md#nem-2383a676) · [NEM · MOV-P03c · Gemeinsame PHY Contact Response im Game konsumieren](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/MOV.md#nem-dbaaf5be) · [ENG · Generisches Movement Framework auf PHY Desired Motion / Resolved Collision aufbauen](MOV.md#eng-d1d900a6) · [NEM · MOV-P08b · HoloStep als eigene bestätigte Movement Ability extrahieren](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/MOV.md#nem-e3422e53) · [NEM · MOV-P09b · Collision-aware Camera Travel und visuelle Reconciliation verbessern](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/MOV.md#nem-6c46614c) · [NEM · SRV-P06b · Nemisis advanceMatch an einen deterministischen Tick-Systemgraph anbinden](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/SRV.md#nem-b86f2ba5)

Bestand / Quellcode: PhysicsSystem.cpp::stepCharacterMotor vs. Nemisis MovementSystem + stepFacilityMotor: zwei Motoren, unterschiedliche Tuning-/Stance-Verträge.

Technische Umsetzung: Engine besitzt Kinematik, Geometry, Sweep, Ground/Support, Stance, Recovery und allgemeine Motor-Bausteine. Game besitzt Sprint/Slide/Dash/Wallrun/Jump/Ability-Policy. DesiredCharacterMotion → ResolvedMotion mit feet origin, velocity/displacement, tick, stance, support, event flags; alte API über Adapter weiterführen. Engine nicht von Nemisis abhängig machen.

Abnahme:

- [ ] Gemeinsamen minimalen öffentlichen Datenvertrag und Ownership dokumentieren <!-- 89891a96-85a0-55e6-b340-ec0c6f50e18c -->
- [ ] Legacy Engine Motor und Nemisis-Consumer über Adapter charakterisieren <!-- d31716aa-305c-5a56-9cbe-54ec86ad2b4e -->
- [ ] Input-Replay liefert bestätigte Position und Kontaktstatus unabhängig vom Rendering <!-- d4878768-e111-51d6-a484-edf6b489b456 -->
- [ ] Kamera, Root/Bone und Jolt-Center aus bestätigtem Feet-Origin ableiten <!-- a1e2125e-0548-5b9b-bf33-a214c184ff2a -->
- [ ] Keine Änderung von Movement-Tuning ohne separates MOV-Review <!-- d5d4003e-24fb-5fee-977a-7c1d62676a2e -->

Abhängigkeiten: PHY-03 / Gemeinsame Ray-/Shape-/Overlap-Query-API mit Filter und Fehlerstatus schneiden; PHY-01 / PHY-P02b · Gemeinsame Stance- und Stand-up-Clearance implementieren; PHY-04 / PHY-P05 · Legacy vs. Hybrid vs. CharacterVirtual per Replay vergleichen

Planung 05.12.2026 · Quellcode-Audit, keine neue Implementierung oder Abnahme. Engine/Game-Pin und Scope vor Umsetzung prüfen; keine Änderung von autoritativen Spielregeln ohne Consumer-/Owner-Gate.

MOV-Integration (05.12.2026): MOV-02/06: bestehender Desired Motion / Resolved Collision Vertrag ist kanonisch. MOV Motor liefert Intents, Physics bestätigt Bewegung, Kontakte und Support; keine zweite KCC-Schnittstelle.

**Weitere Teilschritte**

- [ ] Support-, Stance-, Candidate-/TOI- und resolved velocity Daten an MOV liefern; bestehende Consumer erhalten <!-- 710da592-4e60-5d69-a260-750bde041c32 -->

`e8930e09-fd0a-5156-9a24-ba52535e50b9` · `Novacore` · `physics` · `PHY-04` · `aaa-plan`
<!-- Nexus b7cedd4c-3ace-531e-be24-613bb4d91fe5 | 2026-12-05T17:35:04.126Z | 2026-12-05T18:16:44.732Z -->

<a name="eng-b35a6965"></a>

## ENG · P0 | PHY-04 · Vollständige Capsule/Convex 3D Narrowphase und CCD integrieren

**Offen** · Priorität `high` · Stufe 13 · [02 · NovaCore Engine · Roadmap & Architecture](../reference/Roadmap.md)

**Voraussetzungen**  [ENG · PHY-P05 · Legacy vs. Hybrid vs. CharacterVirtual per Replay vergleichen](#eng-d74e4a04) · [ENG · Gemeinsame Ray-/Shape-/Overlap-Query-API mit Filter und Fehlerstatus schneiden](#eng-d7a18692) · [ENG · Relative Sweeps auch bei stationären Charakteren absichern](#eng-406004c8) · [ENG · PHY-P01b · Collision-Toleranzen, TOI und begrenzte Recovery validieren](#eng-fac0bbd3)

**Direkte Folgeaufgaben**  [ENG · Multi-Plane Sweep-and-Slide und bounded Contact Recovery stabilisieren](#eng-6e50306f) · [ENG · Ground State, Slope-Transitions und Shape-Cast Ground Snap vereinheitlichen](#eng-ec1ebfae)

Bestand / Quellcode: CharacterSweepFootprint.cpp + CharacterSweeps.cpp: horizontaler Kreis vs. Box plus separate Höhe/Boden/Decke; RigidBodyWorld nutzt optional Jolt Shape Casts.

Technische Umsetzung: Gewählten Hybrid/CharacterVirtual-Backend-Pfad mit korrektem 3D-Capsule-Shape, echten Geometrie-Normalen und TOI ausbauen. Kein neuer allgemeiner GJK/EPA-Solver. Translation, initial-overlap, slope/backface/internal edge und Rotation über bewusst begrenzte Substeps; Fallback für Legacy ohne Jolt. Teilbewegungen begrenzen; TOI- und Displacement-Fehler messen.

Abnahme:

- [ ] Analytische Capsule-vs-Box/OBB/convex/sphere/triangle Fixtures <!-- d553d598-a63e-5c76-b241-a68f18f5e561 -->
- [ ] Schräge Decke, abgerundete Kante, dünne Geometrie, High-Speed und Moving Shape <!-- 46834e29-ac3f-5818-a964-0242e62aad4b -->
- [ ] Initial-overlap und move-out eindeutig behandeln <!-- 201fcd92-a3c3-5466-ac97-01e6cc945217 -->
- [ ] TOI finite/0..1, keine unzulässige Durchdringung, dokumentiertes Iterationsende <!-- 64fcae1d-5688-5c18-99b7-fbb7c7079357 -->
- [ ] Replay- und Backend-Parität auf Zielmaps; keine unvalidierte Default-Aktivierung <!-- e3538225-4f5d-569d-8bb1-91e85ddb11ab -->

Abhängigkeiten: PHY-04 / PHY-P05 · Legacy vs. Hybrid vs. CharacterVirtual per Replay vergleichen; PHY-03 / Gemeinsame Ray-/Shape-/Overlap-Query-API mit Filter und Fehlerstatus schneiden; PHY-01 / Relative Sweeps auch bei stationären Charakteren absichern; PHY-01 / PHY-P01b · Collision-Toleranzen, TOI und begrenzte Recovery validieren

Planung 05.12.2026 · Quellcode-Audit, keine neue Implementierung oder Abnahme. Engine/Game-Pin und Scope vor Umsetzung prüfen; keine Änderung von autoritativen Spielregeln ohne Consumer-/Owner-Gate.

`b35a6965-bd16-58ce-83b4-0214051064f2` · `Novacore` · `physics` · `PHY-04` · `aaa-plan`
<!-- Nexus 6a92acee-ae2e-5c29-8c07-ac484bd4d78d | 2026-12-05T17:35:04.126Z | 2026-12-05T17:35:04.126Z -->

<a name="eng-6e50306f"></a>

## ENG · P0 | PHY-04 · Multi-Plane Sweep-and-Slide und bounded Contact Recovery stabilisieren

**Offen** · Priorität `high` · Stufe 14 · [02 · NovaCore Engine · Roadmap & Architecture](../reference/Roadmap.md)

**Voraussetzungen**  [ENG · PHY-P01a · Contact Keys, Manifold-Dedup und Sortierung härten](#eng-830fc422) · [ENG · Vollständige Capsule/Convex 3D Narrowphase und CCD integrieren](#eng-b35a6965) · [ENG · Desired Motion / Resolved Collision als generischen Character-Vertrag schneiden](#eng-e8930e09)

**Direkte Folgeaufgaben**  [ENG · Ground State, Slope-Transitions und Shape-Cast Ground Snap vereinheitlichen](#eng-ec1ebfae) · [ENG · Physics Hot Data, Query Scratch und Batch-Queries benchmarken](#eng-5fbcd0c4) · [ENG · Physics Production Acceptance und Server-/Movement-/SDK-Gates abnehmen](#eng-4082939a) · [NEM · MOV-P03c · Gemeinsame PHY Contact Response im Game konsumieren](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/MOV.md#nem-dbaaf5be) · [NEM · MOV-P09b · Collision-aware Camera Travel und visuelle Reconciliation verbessern](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/MOV.md#nem-6c46614c)

Bestand / Quellcode: CharacterSweeps.cpp: clipPlanes, erste zwei Ebenen als Crease, ≥3 Ebenen stop; CharacterController.cpp tiefster Depenetration-Kandidat je Iteration.

Technische Umsetzung: Kleinen kinematischen Kontakt-Constraint-Solver evaluieren: zulässige Restbewegung gegen alle relevanten Normalen und jeweilige Oberflächengeschwindigkeit, keine künstliche Energie, definierte unlösbare Fälle. Geometrie-Padding und zeitliches TOI getrennt; Restpenetration, rejected displacement und recovery reason melden.

Abnahme:

- [ ] Einzelplane, zwei/mehrere unabhängige und fast parallele Ebenen <!-- e9134ab8-d43a-5c56-ae6b-37e1c648bc43 -->
- [ ] Winkel-/Crease- und Corner-Fixtures mit variierter Insertion Order <!-- 87932422-48e5-5542-b9a1-1f285cb6e1e5 -->
- [ ] Keine künstliche Energie bei statischen Flächen; bewegte Flächen separat <!-- 6a4031b5-15d2-5e35-abe0-15c77d08fdff -->
- [ ] Recovery-Budget, blockierte Situation und max iterations explizit melden <!-- db3e2869-8a74-5f6b-93a6-f2c2af7f12a9 -->
- [ ] Game Velocity Clipping und KCC-Output nicht doppelt anwenden <!-- 35d6876e-95c5-59dc-ad88-fdf68735eb47 -->

Abhängigkeiten: PHY-01 / PHY-P01a · Contact Keys, Manifold-Dedup und Sortierung härten; PHY-04 / Vollständige Capsule/Convex 3D Narrowphase und CCD integrieren; PHY-04 / Desired Motion / Resolved Collision als generischen Character-Vertrag schneiden

Planung 05.12.2026 · Quellcode-Audit, keine neue Implementierung oder Abnahme. Engine/Game-Pin und Scope vor Umsetzung prüfen; keine Änderung von autoritativen Spielregeln ohne Consumer-/Owner-Gate.

MOV-Integration (05.12.2026): MOV-P03c/MOV-F11: PHY besitzt normalbasierte Multi-Plane Response; Game-Clip-Axis-Zeroing wird nur über den gemeinsamen Consumer migriert.

**Weitere Teilschritte**

- [ ] Glancing oblique walls und RampWall+zweite Wand testen; zulässiges Momentum erhalten <!-- 042c0a3b-66a3-5928-8e29-e0c12e3adcb4 -->

`6e50306f-47da-5870-8ff6-343c86efbb12` · `Novacore` · `physics` · `PHY-04` · `aaa-plan`
<!-- Nexus c5b6b0fc-b082-5fe1-900b-f7e01b7dbf42 | 2026-12-05T17:35:04.126Z | 2026-12-05T18:16:44.732Z -->

<a name="eng-ec1ebfae"></a>

## ENG · P0 | PHY-05 · Ground State, Slope-Transitions und Shape-Cast Ground Snap vereinheitlichen

**Offen** · Priorität `high` · Stufe 15 · [02 · NovaCore Engine · Roadmap & Architecture](../reference/Roadmap.md)

**Voraussetzungen**  [ENG · Vollständige Capsule/Convex 3D Narrowphase und CCD integrieren](#eng-b35a6965) · [ENG · Multi-Plane Sweep-and-Slide und bounded Contact Recovery stabilisieren](#eng-6e50306f)

**Direkte Folgeaufgaben**  [ENG · Up/Forward/Down-Step-Solver und Mesh-Internal-Edges prüfen](#eng-f096be1b) · [ENG · Moving-/Rotating-Support mit Start-/Target-Pose und lokalen Anchors](#eng-e4f9a8ba) · [NEM · Ground-/Air-Timer und Landing-Buffer aus bestätigtem Support ableiten](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/MOV.md#nem-33838504) · [NEM · MOV-P08d · Wallrun Contact Frame, Continuity und Wall Jump Policy](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/MOV.md#nem-d06cc21a) · [ENG · ANM-P06d · Foot Contact, Pelvis Compensation und Support-relative IK entwickeln](ANM.md#eng-a76ecc1a) · [NEM · WLD-P08d · Nysa-Terrain-Shelf gegen gemeinsamen Terrain-/Collision-Vertrag evaluieren](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/WLD.md#nem-c69ebf52)

Bestand / Quellcode: CharacterController.cpp::resolveGroundSurfaces/canSnapToSurface; PhysicsSystem Grounding. Aktuell bool, SurfaceKind-Rollen und Ramp-Rise-abhängige Snap/Step-Erweiterung.

Technische Umsetzung: Supported/Near/Steep/Edge/Airborne/Moving/Dynamic als klare Ground-Klassifikation; Up-Dot-Normal, zusätzliche Gameplay-Traversal-Flags. Downward Shape Cast im definierten Snap-Budget; Ground-Hysteresis, support feature, springende/absteigende Bewegung unterscheiden. Ramp-Momentum bleibt Movement-Policy.

Abnahme:

- [ ] Flat↔Uphill↔Downhill, Ramp↔Ramp/Stair, Steep und Edge <!-- 5ee98c35-7f61-5ca4-9b77-c8888697aa69 -->
- [ ] 47,2° Standardgrenze (cos 0,68) und alternative Profile prüfen <!-- 383a08de-e100-5a06-89cc-3279153ff0fe -->
- [ ] Ground snap beendet keinen beabsichtigten Jump, kein Durchdringen eines Zwischenbodens <!-- eff55c88-0efd-5926-a31f-47b36b89be6b -->
- [ ] Große Rampen mit vorhandener Rise-Regel gegen echte Shape Queries vergleichen <!-- 6a49a492-38a4-522d-b9b4-45e66d5f45bb -->
- [ ] Stable ground events, normals, snap distance und landing samples protokollieren <!-- abbbefa7-1a9a-5795-b66c-22ce98cf6111 -->

Abhängigkeiten: PHY-04 / Vollständige Capsule/Convex 3D Narrowphase und CCD integrieren; PHY-04 / Multi-Plane Sweep-and-Slide und bounded Contact Recovery stabilisieren

Planung 05.12.2026 · Quellcode-Audit, keine neue Implementierung oder Abnahme. Engine/Game-Pin und Scope vor Umsetzung prüfen; keine Änderung von autoritativen Spielregeln ohne Consumer-/Owner-Gate.

MOV-Integration (05.12.2026): MOV-04/05: bestätigt ground state, slope und support-relative clearance. Wallrun min height nicht aus absolutem Welt-Y ableiten.

**Weitere Teilschritte**

- [ ] Support-/Ground-Snap-/Slope-Fixtures mit Grounded/Airborne-Timer und Wallrun Clearance verbinden <!-- d154da5a-28e6-5ae5-87e0-19367ff948c4 -->

`ec1ebfae-910f-572b-b4d6-9956499053f5` · `Novacore` · `physics` · `PHY-05` · `aaa-plan`
<!-- Nexus 10ad81c0-c32e-5e2e-8597-f2f4a061e0b4 | 2026-12-05T17:35:04.126Z | 2026-12-05T18:16:44.732Z -->

<a name="eng-f096be1b"></a>

## ENG · P0 | PHY-05 · Up/Forward/Down-Step-Solver und Mesh-Internal-Edges prüfen

**Offen** · Priorität `high` · Stufe 16 · [02 · NovaCore Engine · Roadmap & Architecture](../reference/Roadmap.md)

**Voraussetzungen**  [ENG · Ground State, Slope-Transitions und Shape-Cast Ground Snap vereinheitlichen](#eng-ec1ebfae) · [ENG · PHY-P02b · Gemeinsame Stance- und Stand-up-Clearance implementieren](#eng-75b2a527) · [ENG · Collision-/Surface-Cook-Vertrag für Render, Physics und Server](AST.md#eng-24e48618)

**Direkte Folgeaufgaben**  [ENG · Physics Production Acceptance und Server-/Movement-/SDK-Gates abnehmen](#eng-4082939a) · [ENG · Typisierte Traversal Candidates, Motion Curves und sichere Entry/Exit Contracts entwickeln](MOV.md#eng-4df24cd6) · [NEM · WLD-P08d · Nysa-Terrain-Shelf gegen gemeinsamen Terrain-/Collision-Vertrag evaluieren](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/WLD.md#nem-c69ebf52)

Bestand / Quellcode: CharacterSweeps.cpp::capsuleHasStepClearance/step branch; CharacterProbes.cpp; AST-05 Collision Cooker.

Technische Umsetzung: Step als drei geprüfte Shape-Bewegungen (up, forward, down), nur mit ausreichender Clearance, Fortschritt und tragendem Boden; konkurrierenden Slide-Kandidaten vergleichen. Mesh seams/active edge, adjacency, welding/degenerate policy gemeinsam mit AST. Mantle/Vault Pfade aus generischen Probes bestätigen, Timing bleibt im Game.

Abnahme:

- [ ] 32-cm-Curb, 42-cm-Step-Grenze, 1-m-Barrier und niedrige Decke <!-- 3dd39d5b-806c-5c64-83d3-ef212c64865b -->
- [ ] Staircase vs. Ramp Proxy; visuelle/queryseitige Differenzen dokumentieren <!-- eed548d1-e76c-5651-9885-37bc615a0b75 -->
- [ ] Triangle seams, T-junctions und scharfe Kanten testen <!-- 4e1fe665-715c-5ec4-85ab-55186ddfb13b -->
- [ ] Kein unerwünschtes Anheben in freiem Fall oder durch Decke <!-- d53bf9d1-cd48-5554-a160-e6e80744f753 -->
- [ ] Bestehende Mantle-Replays und Traversal-Lift/Forward-Verträge erhalten <!-- 6d31fe37-3bf2-5381-852b-603759f05f22 -->

Abhängigkeiten: PHY-05 / Ground State, Slope-Transitions und Shape-Cast Ground Snap vereinheitlichen; PHY-01 / PHY-P02b · Gemeinsame Stance- und Stand-up-Clearance implementieren; ENG · P1 | AST-05 · Collision-/Surface-Cook-Vertrag für Render, Physics und Server

Planung 05.12.2026 · Quellcode-Audit, keine neue Implementierung oder Abnahme. Engine/Game-Pin und Scope vor Umsetzung prüfen; keine Änderung von autoritativen Spielregeln ohne Consumer-/Owner-Gate.

`f096be1b-38ad-5a28-be0b-e45ea3faed77` · `Novacore` · `physics` · `PHY-05` · `aaa-plan`
<!-- Nexus 50900849-e6e8-53b3-83f2-304f2ef86ac0 | 2026-12-05T17:35:04.126Z | 2026-12-05T17:35:04.126Z -->

<a name="eng-e4f9a8ba"></a>

## ENG · P0 | PHY-05 · Moving-/Rotating-Support mit Start-/Target-Pose und lokalen Anchors

**Offen** · Priorität `high` · Stufe 16 · [02 · NovaCore Engine · Roadmap & Architecture](../reference/Roadmap.md)

**Voraussetzungen**  [ENG · Collider Store, generative Handles und World-Revisionsverträge entwickeln](#eng-7e494cde) · [ENG · Relative Sweeps auch bei stationären Charakteren absichern](#eng-406004c8) · [ENG · Ground State, Slope-Transitions und Shape-Cast Ground Snap vereinheitlichen](#eng-ec1ebfae) · [NEM · PHY-P02a · dt und Support-Informationen durch Facility/Greybox reichen](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/PHY.md#nem-5cb2cd1d)

**Direkte Folgeaufgaben**  [ENG · Character-/Dynamic-Body- und Character-Pair-Policies definieren](#eng-d91b1305) · [ENG · Fixed-Tick-, Substep- und Physics-Snapshot-Scheduler evaluieren](#eng-1986e358) · [ENG · Canonical Physics State, deterministische Hashes und historische Query-Snapshots](#eng-146543f4) · [NEM · Authored Collision Proxy Roundtrip und gemeinsamen Facility-Motor integrieren](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/PHY.md#nem-2383a676) · [ENG · Physics Production Acceptance und Server-/Movement-/SDK-Gates abnehmen](#eng-4082939a) · [NEM · Jump Intent, Coyote, Landing Jump und Vertical Profile vereinheitlichen](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/MOV.md#nem-88ef53ca) · [NEM · MOV-P08d · Wallrun Contact Frame, Continuity und Wall Jump Policy](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/MOV.md#nem-d06cc21a) · [NEM · Historische kinematische und kritische World-Collider im Match nutzen](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/NET.md#nem-cfe5a12a) · [ENG · ANM-P06d · Foot Contact, Pelvis Compensation und Support-relative IK entwickeln](ANM.md#eng-a76ecc1a)

Bestand / Quellcode: StaticCollider center/velocity und advanceKinematicColliders; PhysicsSystem supportDisplacement/jump inheritance. PHYSICS_ADOPTION.md fordert End-of-Tick-Pose für Jolt Sync.

Technische Umsetzung: Kinematic Motion Sample(start,target,linear,angular,dt) für einheitliche Tick-Ownership; Anchor in local support frame, Transformdelta und pointVelocity=v+ω×r. Carry, Support Lost, Jump Inheritance und blocked carry getrennt. KCC/solver/query snapshots zeitlich konsistent; Teleport und Crush definieren.

Abnahme:

- [ ] Lineare Plattform längere Zeit ohne Drift, vertikaler Aufzug <!-- 82ece362-0833-5074-a60a-02f4c8f3a26a -->
- [ ] Rotierende Plattform mit verschiedenen lokalen Anchors <!-- fe11e43f-39b4-5313-999c-efbe3ad912df -->
- [ ] Relative movement und Jump Inheritance bei Support-Wechsel <!-- db75217e-b89d-5074-8091-02dcc440d75d -->
- [ ] Start/End-Tick-Parität in KCC und Jolt; genau ein Advance <!-- 67e14df9-080b-5e61-8f8a-c545e55b9577 -->
- [ ] Prediction-taugliche Support-ID/Anchor/Velocity/Revision bereitstellen <!-- 8545892b-2197-57a1-b687-9bbd9dd8118b -->

Abhängigkeiten: PHY-02 / Collider Store, generative Handles und World-Revisionsverträge entwickeln; PHY-01 / Relative Sweeps auch bei stationären Charakteren absichern; PHY-05 / Ground State, Slope-Transitions und Shape-Cast Ground Snap vereinheitlichen; PHY-01 / PHY-P02a · dt und Support-Informationen durch Facility/Greybox reichen

Planung 05.12.2026 · Quellcode-Audit, keine neue Implementierung oder Abnahme. Engine/Game-Pin und Scope vor Umsetzung prüfen; keine Änderung von autoritativen Spielregeln ohne Consumer-/Owner-Gate.

MOV-Integration (05.12.2026): MOV-04/05: Support Point Velocity und lokale Anchors für Jump Inheritance, Wallrun und moving-platform mantle bereitstellen.

NET-Integration (06.12.2026): NET-10: Kinematic support start/target transforms müssen zeitlich reproduzierbar und als historische Query-Samples verfügbar sein.

**ANM Consumer-Ergänzung · 06.12.2026:** ANM: foot lock anchor relativ zu beweglichem/rotierendem Support; kosmetische pelvis/foot IK ändert bestätigten Character State nicht.

**Weitere Teilschritte**

- [ ] Ground-/Air-Jump und Traversal Exit auf beweglichem/rotierendem Support im Replay abgleichen <!-- 09b1c27d-7258-5d06-b435-629ae93f0ab0 -->
- [ ] NET-T15: Relevante Moving Support History mit Revision und stabilem Handle liefern <!-- 0608affa-0c06-5d62-a9fe-0d7ffda85d98 -->
- [ ] ANM: foot lock anchor relativ zu beweglichem/rotierendem Support; kosmetische pelvis/foot IK ändert bestätigten Character State nicht. <!-- a67bf54b-6441-5dff-91d0-26a32d62b51f -->

`e4f9a8ba-9e25-5030-b215-6da809648eb1` · `Novacore` · `physics` · `PHY-05` · `aaa-plan`
<!-- Nexus 2ede1bc9-b34a-5651-a5a9-c1bd73957df8 | 2026-12-05T17:35:04.126Z | 2026-12-06T07:47:03.744Z -->

<a name="eng-55df9e9e"></a>

## ENG · P1 | PHY-06 · PHY-P06 · RigidBodyWorld in private Jolt-Module aufteilen

**Offen** · Priorität `mid` · Stufe 10 · [02 · NovaCore Engine · Roadmap & Architecture](../reference/Roadmap.md)

**Voraussetzungen**  [ENG · KCC/Jolt/Sandbox-Regression prüfen](BASE.md#eng-bfb8e6c0) · [ENG · Collider Store, generative Handles und World-Revisionsverträge entwickeln](#eng-7e494cde)

**Direkte Folgeaufgaben**  [ENG · PHY-P07 · Dirty Static Sync, Native Shape Sharing und Batch Insert](#eng-8c05be0c) · [ENG · Convex-, Compound-, Static-Mesh- und Heightfield-Shapes über Jolt anbinden](#eng-a57e9fcc) · [ENG · Solver Profiles, Sleeping, CCD-Kosten und Body-Budgets festlegen](#eng-2d281f79) · [ENG · PHY-P09 · Thread-sichere Jolt Contact Capture und Job-System-Integration](#eng-ad0bb793)

Bestand / Quellcode: RigidBodyWorld.cpp ~839 Zeilen: RuntimeLease, Shape creation, BroadLayers/PairFilter, Slot table, callbacks, synchronization, queries. cmake/Physics.cmake: gepinnter Jolt 5.6.0 default-off.

Technische Umsetzung: Private Backend-Fassade mit JoltRuntime, JoltWorld, JoltShapes, JoltFilters, JoltQueries, JoltContactListener und klarer Ownership. Zuerst mechanischer Schnitt, dann Featurearbeit. Bestehende Public API, install targets, Version/ABI-Checks und ohne Jolt Build erhalten.

Abnahme:

- [ ] Vorher/Nachher gleiche fixed-tick Fixtures, Handle Lifetime und Event-Ausgabe <!-- b4421684-6030-5636-93c1-5a548a6b1927 -->
- [ ] Installed SDK und Headless MSVC/Clang, optional Jolt an/aus <!-- 12340d84-d001-55d4-a3b9-ebde287765e7 -->
- [ ] Runtime lease und Destroy-Reihenfolge unverändert korrekt <!-- 6f07161f-00ed-5a94-801b-b6c9752c4349 -->
- [ ] Keine öffentlichen JPH-Typen/Headers <!-- e44d8871-6bce-50c0-b126-4a249ecaa65b -->
- [ ] Kein semantischer Rewrite im modularen Refactor <!-- 0c10589c-6cbd-58a1-9113-35a6401c04f8 -->

Abhängigkeiten: ENG · P1 | KCC/Jolt/Sandbox-Regression prüfen; PHY-02 / Collider Store, generative Handles und World-Revisionsverträge entwickeln

Planung 05.12.2026 · Quellcode-Audit, keine neue Implementierung oder Abnahme. Engine/Game-Pin und Scope vor Umsetzung prüfen; keine Änderung von autoritativen Spielregeln ohne Consumer-/Owner-Gate.

`55df9e9e-ad2e-5866-a37a-de0408a8f25a` · `Novacore` · `physics` · `PHY-06` · `aaa-plan`
<!-- Nexus 80d5a679-c7e9-5753-ad90-303ff302b368 | 2026-12-05T17:35:04.126Z | 2026-12-05T17:35:04.126Z -->

<a name="eng-8c05be0c"></a>

## ENG · P0 | PHY-06 · PHY-P07 · Dirty Static Sync, Native Shape Sharing und Batch Insert

**Offen** · Priorität `high` · Stufe 11 · [02 · NovaCore Engine · Roadmap & Architecture](../reference/Roadmap.md)

**Voraussetzungen**  [ENG · PHY-P06 · RigidBodyWorld in private Jolt-Module aufteilen](#eng-55df9e9e) · [ENG · Collider Store, generative Handles und World-Revisionsverträge entwickeln](#eng-7e494cde) · [ENG · Query- und Tick-Kosten im echten KCC/6v6 messen](#eng-16e1c113)

**Direkte Folgeaufgaben**  [ENG · Solver Profiles, Sleeping, CCD-Kosten und Body-Budgets festlegen](#eng-2d281f79) · [ENG · Physics Hot Data, Query Scratch und Batch-Queries benchmarken](#eng-5fbcd0c4) · [ENG · PHY-P10a · Cooked Collision Shapes laden und World/Server anbinden](#eng-f1fec137) · [ENG · SRV-P06d · Immutable Map Resource Cache und Warm-Load-Lifetime integrieren](SRV.md#eng-1a12182e)

Bestand / Quellcode: RigidBodyWorld::Impl::synchronize baut je Tick std::map aller kanonischen Quellen und prüft Änderungen. Keine unveränderten Recreates, aber O(N)-Verwaltung; create/remove bei Teilfehlern prüfen.

Technische Umsetzung: Topology-/transform revision und explicit changes aus ColliderStore konsumieren; Shared Native Shapes, separate static/kinematic lifecycle (nicht bei Stillstand ständig motion type wechseln), Batch Body Insertion und konservative Wake Bounds. Staged preflight und fail-closed invalidation falls Native Update partiell fehlschlägt. Keine erneute Simulation bereits teilweise ausgeführter Ticks.

Abnahme:

- [ ] Unveränderte Welt: 0 neue Shapes, 0 Full Static Sync im Hot Path <!-- 9d05143d-e334-5312-a5f5-e722192487cd -->
- [ ] Nur dirty Body aktualisieren; kinematische Pause erhält stabile Identität <!-- 7b0049c0-ba2e-5374-b153-580b14b4b2eb -->
- [ ] Batch Load mit duplicate IDs, capacities und Teilfehlern <!-- 09939402-b906-5fcf-9644-586c0cb0e66e -->
- [ ] Native Handles bei Shape change/remove korrekt invalidieren <!-- 51ccdaaf-dfcd-5c3b-a7e6-124c534e2d3b -->
- [ ] P95/P99 Sync-/Load-Kosten, Memory und aktive Bodies vor/nach messen <!-- b21ecbf8-d97d-57eb-a07d-c3151fe35305 -->

Abhängigkeiten: PHY-06 / PHY-P06 · RigidBodyWorld in private Jolt-Module aufteilen; PHY-02 / Collider Store, generative Handles und World-Revisionsverträge entwickeln; PHY-00 / Query- und Tick-Kosten im echten KCC/6v6 messen

Planung 05.12.2026 · Quellcode-Audit, keine neue Implementierung oder Abnahme. Engine/Game-Pin und Scope vor Umsetzung prüfen; keine Änderung von autoritativen Spielregeln ohne Consumer-/Owner-Gate.

`8c05be0c-3045-5fba-9e3f-4393b930d471` · `Novacore` · `physics` · `PHY-06` · `aaa-plan`
<!-- Nexus 6f8d5667-b777-50a8-9dfe-3097db240cd0 | 2026-12-05T17:35:04.126Z | 2026-12-05T17:35:04.126Z -->

<a name="eng-a57e9fcc"></a>

## ENG · P1 | PHY-06 · Convex-, Compound-, Static-Mesh- und Heightfield-Shapes über Jolt anbinden

**Offen** · Priorität `mid` · Stufe 11 · [02 · NovaCore Engine · Roadmap & Architecture](../reference/Roadmap.md)

**Voraussetzungen**  [ENG · PHY-P06 · RigidBodyWorld in private Jolt-Module aufteilen](#eng-55df9e9e) · [ENG · Collider Store, generative Handles und World-Revisionsverträge entwickeln](#eng-7e494cde) · [ENG · Collision-/Surface-Cook-Vertrag für Render, Physics und Server](AST.md#eng-24e48618) · [ENG · Gemeinsame Ray-/Shape-/Overlap-Query-API mit Filter und Fehlerstatus schneiden](#eng-d7a18692)

**Direkte Folgeaufgaben**  [ENG · Solver Profiles, Sleeping, CCD-Kosten und Body-Budgets festlegen](#eng-2d281f79) · [ENG · PHY-P10a · Cooked Collision Shapes laden und World/Server anbinden](#eng-f1fec137) · [ENG · WLD-P08a · Terrain Tile Source, Material Layers und Seam-Verträge definieren](WLD.md#eng-0794215b) · [NEM · WLD-P08d · Nysa-Terrain-Shelf gegen gemeinsamen Terrain-/Collision-Vertrag evaluieren](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/WLD.md#nem-c69ebf52)

Bestand / Quellcode: RigidBodyShape öffentlich Box/Sphere/Capsule; Ramp-Wedges intern. AST-05 besitzt generischen Cook-Vertrag; PHY implementiert Physics-Backend-Shape-Erstellung und Runtime.

Technische Umsetzung: Immutable Shape Registry, local transforms/shape offsets, COM, valid positive scale, mass/inertia, triangle material/feature IDs und backend-compatible cooked payload. Dynamische Körper nur geeignete convex/compound Shapes; static triangles/heightfields für World. Native active-edge/mesh settings evaluieren; separate geometry/render data.

Abnahme:

- [ ] Convex/compound Shapes in KCC/queries/RigidBody-World prüfen <!-- 678f0f96-c132-5fc0-a9fb-dacaef395d6b -->
- [ ] Arbitrary orientation und transform roundtrip; COM-Koordinaten <!-- ed16fb06-0d85-5015-b0b3-2128d82fc592 -->
- [ ] Static triangles/heightfield: backfaces, seams, surface IDs <!-- 68119405-28ce-5267-a180-379acdbcc773 -->
- [ ] Shared Shapes und Memory/Dedup nachweisen <!-- 9eb7c759-0489-5485-9a12-c8ee39814d9c -->
- [ ] Nicht unterstützte Shapes/Motion-Kombinationen vor World-Mutation ablehnen <!-- e333ab0b-eb31-559e-94d3-f7f3d02ea23b -->

Abhängigkeiten: PHY-06 / PHY-P06 · RigidBodyWorld in private Jolt-Module aufteilen; PHY-02 / Collider Store, generative Handles und World-Revisionsverträge entwickeln; ENG · P1 | AST-05 · Collision-/Surface-Cook-Vertrag für Render, Physics und Server; PHY-03 / Gemeinsame Ray-/Shape-/Overlap-Query-API mit Filter und Fehlerstatus schneiden

Planung 05.12.2026 · Quellcode-Audit, keine neue Implementierung oder Abnahme. Engine/Game-Pin und Scope vor Umsetzung prüfen; keine Änderung von autoritativen Spielregeln ohne Consumer-/Owner-Gate.

World Deep Dive 06.12.2026 · Ergänzung (WLD, offen):
TerrainTile heightfield/static mesh source und explicit compound modules, seam/rotation/scale contracts mit WLD; no duplicate solver.

**Weitere Teilschritte**

- [ ] TerrainTile heightfield/static mesh source und explicit compound modules, seam/rotation/scale contracts mit WLD; no duplicate solver. <!-- e8d1ac70-71ed-5c8b-b90a-3b09c905de86 -->

`a57e9fcc-0636-5be5-9934-630447d57794` · `Novacore` · `physics` · `PHY-06` · `aaa-plan`
<!-- Nexus c29ffe41-b3da-5845-a545-f03403a5b0e4 | 2026-12-05T17:35:04.126Z | 2026-12-06T13:18:24.828Z -->

<a name="eng-2d281f79"></a>

## ENG · P1 | PHY-06 · Solver Profiles, Sleeping, CCD-Kosten und Body-Budgets festlegen

**Offen** · Priorität `mid` · Stufe 12 · [02 · NovaCore Engine · Roadmap & Architecture](../reference/Roadmap.md)

**Voraussetzungen**  [ENG · PHY-P06 · RigidBodyWorld in private Jolt-Module aufteilen](#eng-55df9e9e) · [ENG · PHY-P07 · Dirty Static Sync, Native Shape Sharing und Batch Insert](#eng-8c05be0c) · [ENG · Convex-, Compound-, Static-Mesh- und Heightfield-Shapes über Jolt anbinden](#eng-a57e9fcc)

**Direkte Folgeaufgaben**  [ENG · Constraint Registry, Fixed/Hinge/Slider und Joint-Lifecycle pilotieren](#eng-8f09cbc1) · [ENG · Character-/Dynamic-Body- und Character-Pair-Policies definieren](#eng-d91b1305) · [ENG · PHY-P09 · Thread-sichere Jolt Contact Capture und Job-System-Integration](#eng-ad0bb793) · [ENG · Fixed-Tick-, Substep- und Physics-Snapshot-Scheduler evaluieren](#eng-1986e358) · [ENG · Physics Production Acceptance und Server-/Movement-/SDK-Gates abnehmen](#eng-4082939a)

Bestand / Quellcode: RigidBodyWorldConfig: 60 Hz, default 512/max 8192 Bodies, contactSlop 5 mm, 8 MiB TempAllocator mit Malloc-Fallback; Update(dt,1,...).

Technische Umsetzung: Versionierte Profile Competitive/General/Cosmetic/Preview für collision steps, velocity-/position solver iterations, slop, CCD, damping/sleep, contact capacities und temp memory, nur soweit Jolt-Version unterstützt. Stacking, warmstart, islands und rotation-induced collision benchmarken. Kein eigener Rigid Solver. Kritische vs kosmetische Body caps.

Abnahme:

- [ ] Stacks und ruhende Kontaktstabilität mit vorhandenen 2,5-cm Assertions <!-- d4f81352-e2c5-5d85-b45b-7fdc2eeac371 -->
- [ ] CCD vorhandener 500-m/s-Sphere-Test + dünne/rotierende Formen <!-- e7a49322-dce4-5596-bc24-bcc15daeef6d -->
- [ ] Island size, active/sleeping, body-pairs, solver/collision steps und Temp Allocator Fallback messen <!-- 2095bf30-26fe-57cd-8e8d-d4f7937f3fa2 -->
- [ ] Invalid/overflow → eindeutiger failure state, kein Retry eines teilweise avancierten Ticks <!-- da6a81a5-c20d-55bb-84fc-7277f6be547f -->
- [ ] Profile/FP-Settings exakt versionieren und Headless/Installed SDK validieren <!-- 7c8b8fea-afa6-5748-b7b3-f72e0a0adff8 -->

Abhängigkeiten: PHY-06 / PHY-P06 · RigidBodyWorld in private Jolt-Module aufteilen; PHY-06 / PHY-P07 · Dirty Static Sync, Native Shape Sharing und Batch Insert; PHY-06 / Convex-, Compound-, Static-Mesh- und Heightfield-Shapes über Jolt anbinden

Planung 05.12.2026 · Quellcode-Audit, keine neue Implementierung oder Abnahme. Engine/Game-Pin und Scope vor Umsetzung prüfen; keine Änderung von autoritativen Spielregeln ohne Consumer-/Owner-Gate.

`2d281f79-fd72-56f6-afde-05073c54407a` · `Novacore` · `physics` · `PHY-06` · `aaa-plan`
<!-- Nexus 3fb20918-510d-5e9f-af56-d4cee916f1e5 | 2026-12-05T17:35:04.126Z | 2026-12-05T17:35:04.126Z -->

<a name="eng-8f09cbc1"></a>

## ENG · P1 | PHY-06 · Constraint Registry, Fixed/Hinge/Slider und Joint-Lifecycle pilotieren

**Offen** · Priorität `mid` · Stufe 13 · [02 · NovaCore Engine · Roadmap & Architecture](../reference/Roadmap.md)

**Voraussetzungen**  [ENG · Solver Profiles, Sleeping, CCD-Kosten und Body-Budgets festlegen](#eng-2d281f79) · [ENG · Collider Store, generative Handles und World-Revisionsverträge entwickeln](#eng-7e494cde)

**Direkte Folgeaufgaben**  [STU · PHY-P10b · Physics Inspector, Collision Authoring und Debug Draw in vorhandene Views integrieren](../../studio/tasks/PHY.md#stu-f1c84b48)

Bestand / Quellcode: RigidBodyWorld API bietet bislang keine allgemeinen Constraint-Handles. Spätere Türen/Plattformen brauchen einfache Mechanismen.

Technische Umsetzung: Backend-neutrale joint definitions mit owner/body handles, local anchors/axes, limits, motors, force caps, damping und generation; Fixed/Hinge/Slider zuerst. Ball/socket, spring/6DOF, break events später bedarfsabhängig. Jolt-Adapter nutzt vorhandene Solver-Technik. Entfernte Body-/Constraint-Abhängigkeiten transaktional pflegen.

Abnahme:

- [ ] Fixed/Hinge/Slider-Fixtures mit Grenzwerten, Motors und body removal <!-- 4b713344-3422-50b9-badf-b4239153acf5 -->
- [ ] Stale/foreign handles und invalid anchors/limits abweisen <!-- ea9ed989-41d2-59dc-92c6-034b8fb1f9dd -->
- [ ] Stable tick events und snapshot-relevante state versionieren <!-- b60acb05-4e05-50f4-aaaa-668485ba5cb1 -->
- [ ] Solver costs und constraints count erfassen <!-- 19555b6c-2283-5d42-b5ac-6da26b26ac14 -->
- [ ] Studio-Authoring nur nach öffentlichem API-Vertrag; kein Fahrzeug-/Ragdoll-Rewrite <!-- d3d10a59-1777-5f72-b660-43534ecc5892 -->

Abhängigkeiten: PHY-06 / Solver Profiles, Sleeping, CCD-Kosten und Body-Budgets festlegen; PHY-02 / Collider Store, generative Handles und World-Revisionsverträge entwickeln

Planung 05.12.2026 · Quellcode-Audit, keine neue Implementierung oder Abnahme. Engine/Game-Pin und Scope vor Umsetzung prüfen; keine Änderung von autoritativen Spielregeln ohne Consumer-/Owner-Gate.

`8f09cbc1-d817-5809-abd5-1abd9fcbbb4d` · `Novacore` · `physics` · `PHY-06` · `aaa-plan`
<!-- Nexus bf597cce-8cbc-5ca8-a0a2-a6a326cee522 | 2026-12-05T17:35:04.126Z | 2026-12-05T17:35:04.126Z -->

<a name="eng-d91b1305"></a>

## ENG · P1 | PHY-06 · Character-/Dynamic-Body- und Character-Pair-Policies definieren

**Offen** · Priorität `mid` · Stufe 17 · [02 · NovaCore Engine · Roadmap & Architecture](../reference/Roadmap.md)

**Voraussetzungen**  [ENG · Desired Motion / Resolved Collision als generischen Character-Vertrag schneiden](#eng-e8930e09) · [ENG · Moving-/Rotating-Support mit Start-/Target-Pose und lokalen Anchors](#eng-e4f9a8ba) · [ENG · Solver Profiles, Sleeping, CCD-Kosten und Body-Budgets festlegen](#eng-2d281f79)

**Direkte Folgeaufgaben**  [ENG · Physics Production Acceptance und Server-/Movement-/SDK-Gates abnehmen](#eng-4082939a) · [NEM · SRV-P06c · Autoritative Spawn- und Respawn-Validierung erweitern](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/SRV.md#nem-b346d109)

Bestand / Quellcode: DevRangeRigidBodies.cpp: kinematische Player-Proxy schiebt Props einseitig; MatchArena simuliert Characters gegen statische World; gegenseitige Blockierung nicht nachgewiesen.

Technische Umsetzung: Konfigurierbare Policy Disabled/Soft/Team/Hard für Character-Pairs; Kinematic Support, critical props und decorative props trennen. Start-of-tick shared snapshot für gleichzeitige gewünschte Bewegungen; deterministische paarweise Auflösung nur wenn Gameplay diese aktiviert. One-way-Proxy als sichere Baseline; keine unkontrollierten Solver-Impulse in Motor.

Abnahme:

- [ ] One-way-Proxy-Replays bleiben unverändert <!-- 498642b3-fd46-58f5-8f55-05ccae61fcce -->
- [ ] Kritische/visuelle Props getrennt; server-only Authority <!-- a8992db2-3b0c-57d2-afcc-2e00d3382e46 -->
- [ ] Gleichzeitige Character-Pair-Fixture bei umgekehrter Update-Reihenfolge <!-- 761b0537-7c9c-5884-b88f-c99c58bc0911 -->
- [ ] Support durch Dynamic Bodies nur nach expliziter Policy <!-- caf331d6-fe2f-5593-980d-8b99ba156f81 -->
- [ ] Owner-Entscheidung zu Player Collision im MOV/Gameplay-Audit dokumentieren <!-- 23bc1ed4-e639-5246-a012-9ef77536e1ef -->

Abhängigkeiten: PHY-04 / Desired Motion / Resolved Collision als generischen Character-Vertrag schneiden; PHY-05 / Moving-/Rotating-Support mit Start-/Target-Pose und lokalen Anchors; PHY-06 / Solver Profiles, Sleeping, CCD-Kosten und Body-Budgets festlegen

Planung 05.12.2026 · Quellcode-Audit, keine neue Implementierung oder Abnahme. Engine/Game-Pin und Scope vor Umsetzung prüfen; keine Änderung von autoritativen Spielregeln ohne Consumer-/Owner-Gate.

`d91b1305-156c-54b9-acef-53569ee3ef7b` · `Novacore` · `physics` · `PHY-06` · `aaa-plan`
<!-- Nexus e397ddbd-51e3-5fd7-a2b7-687c2c091337 | 2026-12-05T17:35:04.126Z | 2026-12-05T17:35:04.126Z -->

<a name="eng-60dca437"></a>

## ENG · P0 | PHY-07 · Collision Channels und symmetrische Pair-/Query-Filter vereinheitlichen

**Offen** · Priorität `high` · Stufe 11 · [02 · NovaCore Engine · Roadmap & Architecture](../reference/Roadmap.md)

**Voraussetzungen**  [ENG · Gemeinsame Ray-/Shape-/Overlap-Query-API mit Filter und Fehlerstatus schneiden](#eng-d7a18692) · [ENG · Collider Store, generative Handles und World-Revisionsverträge entwickeln](#eng-7e494cde)

**Direkte Folgeaufgaben**  [ENG · Physics Material Registry und Surface Response aus AST anbinden](#eng-df81c9b9) · [ENG · PHY-P08 · Swept Trigger, Occupancy und kritische Event-Pfade entwickeln](#eng-efb07906) · [ENG · Historischen Hitbox-Asset-/Physics-Pose-Vertrag vorbereiten](#eng-87e1a6ed) · [NEM · PHY-P03 Consumer · Range/Match auf gemeinsame World Queries migrieren](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/PHY.md#nem-f82fb27b) · [ENG · PHY-P10a · Cooked Collision Shapes laden und World/Server anbinden](#eng-f1fec137)

Bestand / Quellcode: RigidBodyFilter: 8 categories / 8-bit mask, PairFilter beidseitig; KCC nutzt blocksMovement/SurfaceKind; Greybox überspringt nonblocking primitives.

Technische Umsetzung: Logische Channel/Response-Policy (WorldStatic/Dynamic, Character, Hitbox, Support, Trigger, Camera, Visibility, Traversal, etc.) unabhängig vom nativen Jolt Layer Layout. Simulationspaare symmetrisch, Query-Masks separat, entity/subshape/ignored owner Filter vor Narrowphase. Block/Overlap/Ignore und Sensor-Semantik klar; keine implizite Erweiterung von Gameplay-Regeln.

Abnahme:

- [ ] Matrix-Paarprüfungen, symmetrische masks, self-filter, sensor inclusion <!-- c8854b8c-0c97-543f-9b25-5561cd662898 -->
- [ ] Query-only shapes nicht als physical blockers nutzen <!-- fa86d40a-cbd7-593e-af6d-495d17596b68 -->
- [ ] Nicht blockierende Zonen im World Loader bewusst erhalten <!-- 639931db-01ad-5e58-b4e5-810cf47b8cb9 -->
- [ ] Backend mapping und Layer capacity validieren <!-- 9a710d37-e67c-598a-b017-a4d82f39a279 -->
- [ ] Legacy no-Jolt Filterparität und Studio-Matrix roundtrip <!-- c8b404dc-aed9-51c1-8f04-337f333c153b -->

Abhängigkeiten: PHY-03 / Gemeinsame Ray-/Shape-/Overlap-Query-API mit Filter und Fehlerstatus schneiden; PHY-02 / Collider Store, generative Handles und World-Revisionsverträge entwickeln

Planung 05.12.2026 · Quellcode-Audit, keine neue Implementierung oder Abnahme. Engine/Game-Pin und Scope vor Umsetzung prüfen; keine Änderung von autoritativen Spielregeln ohne Consumer-/Owner-Gate.

`60dca437-ca66-52c5-a696-ee8ba875d349` · `Novacore` · `physics` · `PHY-07` · `aaa-plan`
<!-- Nexus b74ac061-9918-5cf9-babb-b6e9bf8cab32 | 2026-12-05T17:35:04.126Z | 2026-12-05T17:35:04.126Z -->

<a name="eng-df81c9b9"></a>

## ENG · P1 | PHY-07 · Physics Material Registry und Surface Response aus AST anbinden

**Offen** · Priorität `mid` · Stufe 12 · [02 · NovaCore Engine · Roadmap & Architecture](../reference/Roadmap.md)

**Voraussetzungen**  [ENG · Collision Channels und symmetrische Pair-/Query-Filter vereinheitlichen](#eng-60dca437) · [ENG · Material-/Shader-Asset-Cook und Surface-Type-Referenzen definieren](AST.md#eng-89dd22b8) · [ENG · Collision-/Surface-Cook-Vertrag für Render, Physics und Server](AST.md#eng-24e48618)

**Direkte Folgeaufgaben**  [STU · PHY-P10b · Physics Inspector, Collision Authoring und Debug Draw in vorhandene Views integrieren](../../studio/tasks/PHY.md#stu-f1c84b48) · [ENG · Physics Production Acceptance und Server-/Movement-/SDK-Gates abnehmen](#eng-4082939a) · [ENG · Ground Acceleration, Braking, Turning und Friction als gemeinsame Profile entwickeln](MOV.md#eng-337a53f9) · [NEM · MOV-P08c · Slide, Rampen-Gravity, Carving und Exit Policies modularisieren](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/MOV.md#nem-a85f25a0) · [ENG · WLD-P08c · Typed Environment-, Light- und Surface-Regionen als World-Verträge entwickeln](WLD.md#eng-f81f8311) · [ENG · AUD-P07a · Gemeinsamen Surface-Audio-Contact-Vertrag definieren](AUD.md#eng-28b309d9) · [ENG · AUD-P08a · Akustische Material- und Geometry-Policies im World Contract ergänzen](AUD.md#eng-0f13a5fb)

Bestand / Quellcode: PhysicsSystem.cpp::surfaceResponseFor(SurfaceKind); RigidBodyDesc friction/restitution + materialId/surfaceId ohne automatische Tag→Coefficient-Policy; AST-05 Surface-Type- und Materialvertrag vorhanden.

Technische Umsetzung: Generische PhysicsMaterial (friction/restitution/damping/combine) getrennt von CharacterSurfaceResponse (speed/acceleration/traction/friction) und Traversal Flags. SurfaceType referenziert RND Material, Physics, Footstep/Impact/Decal/FX. Geometrischer Shape und Walkable-Normalen unabhängig von Tags. Jolt combine functions kontrolliert abbilden; keine realweltlichen Koeffizienten pauschal behaupten.

Abnahme:

- [ ] Beton/Eis/Schnee/Metall/Schlamm als abstimmbare Presets <!-- 5fef88c6-fee0-5294-9603-5ff74ad4f562 -->
- [ ] Surface change liefert IDs und bestätigte Contact Data an Audio/FX <!-- 6aa4798e-8986-5f63-9214-0d18084d5083 -->
- [ ] Unveränderte Render-Materialänderung ändert Physics nicht implizit <!-- fedfd15c-8524-593c-a856-5412fd169efa -->
- [ ] Pair-combine und Movement Response getrennt testen <!-- 62a23e39-ca5f-54dc-b40e-5dba563d4331 -->
- [ ] RND/AST gemeinsam genutzte Surface-IDs, serialisierte Physics Revision <!-- 2f7d9ab5-2a4e-5f5c-959f-866c68d87431 -->

Abhängigkeiten: PHY-07 / Collision Channels und symmetrische Pair-/Query-Filter vereinheitlichen; ENG · P1 | AST-05 · Material-/Shader-Asset-Cook und Surface-Type-Referenzen definieren; ENG · P1 | AST-05 · Collision-/Surface-Cook-Vertrag für Render, Physics und Server

Planung 05.12.2026 · Quellcode-Audit, keine neue Implementierung oder Abnahme. Engine/Game-Pin und Scope vor Umsetzung prüfen; keine Änderung von autoritativen Spielregeln ohne Consumer-/Owner-Gate.

MOV-Integration (05.12.2026): MOV-03/05: Surface response liefert character traction, accel/friction/slide assist separat vom rigid-body material. Game bleibt Eigentümer der Balance.

World Deep Dive 06.12.2026 · Ergänzung (WLD, offen):
WLD SurfaceType regions mit physics/movement/audio/FX references; visual textures nicht direkt als friction interpretieren.

**AUD-Integration (06.12.2026; offen):** SurfaceKind von SurfaceType/Acoustic Material trennen; Audio erhält bestätigte Contact Identity.
Kanonische Audio-Consumer: ENG · P1 | AUD-07 · AUD-P07a · Gemeinsamen Surface-Audio-Contact-Vertrag definieren (Task 28b309d9-ad80-5056-a5d8-3542293fdbc3), ENG · P1 | AUD-08 · AUD-P08a · Akustische Material- und Geometry-Policies im World Contract ergänzen (Task 0f13a5fb-d4ae-55cb-aba0-88de0f3634ba). Bestehende fachliche Ownership und Status unverändert; dies ist keine zusätzliche harte Voraussetzung für frühere Teilabnahmen.

**Weitere Teilschritte**

- [ ] Low-traction und slope-aware slide mit identischem Surface-Type-Asset testen <!-- 0b53c412-55f3-5a72-8830-5a615a814923 -->
- [ ] WLD SurfaceType regions mit physics/movement/audio/FX references; visual textures nicht direkt als friction interpretieren. <!-- 82728f7b-5293-5587-897e-1b591920c2b5 -->
- [ ] AUD-Integration: SurfaceKind von SurfaceType/Acoustic Material trennen; Audio erhält bestätigte Contact Identity. <!-- d445ddad-9e2a-5758-9d40-484a1170078e -->

`df81c9b9-fb8a-5cb8-9b5d-d05b3fa190a5` · `Novacore` · `physics` · `PHY-07` · `aaa-plan`
<!-- Nexus 501f886f-d4b3-5e8f-a3ec-d69dade5c276 | 2026-12-05T17:35:04.126Z | 2026-12-06T16:09:41.713Z -->

<a name="eng-efb07906"></a>

## ENG · P0 | PHY-07 · PHY-P08 · Swept Trigger, Occupancy und kritische Event-Pfade entwickeln

**Offen** · Priorität `high` · Stufe 12 · [02 · NovaCore Engine · Roadmap & Architecture](../reference/Roadmap.md)

**Voraussetzungen**  [ENG · Collision Channels und symmetrische Pair-/Query-Filter vereinheitlichen](#eng-60dca437) · [ENG · Relative Sweeps auch bei stationären Charakteren absichern](#eng-406004c8) · [ENG · Gemeinsame Ray-/Shape-/Overlap-Query-API mit Filter und Fehlerstatus schneiden](#eng-d7a18692)

**Direkte Folgeaufgaben**  [ENG · PHY-P09 · Thread-sichere Jolt Contact Capture und Job-System-Integration](#eng-ad0bb793) · [STU · PHY-P10b · Physics Inspector, Collision Authoring und Debug Draw in vorhandene Views integrieren](../../studio/tasks/PHY.md#stu-f1c84b48) · [ENG · Physics Production Acceptance und Server-/Movement-/SDK-Gates abnehmen](#eng-4082939a) · [ENG · GPL-P07e · Generische Interaction Definitions, Candidate- und Commit-Vertrag entwickeln](GPL.md#eng-5f36529c) · [ENG · WLD-P09b · Typed World Gameplay Markers und Archetype Mapping an GPL anbinden](WLD.md#eng-f5a8d968)

Bestand / Quellcode: RigidBodyWorld::capture/extract pre-solve, active kinematic sensors only, diskrete sampled occupancy; vollständige Durchquerung kann fehlen. Greybox nonblocking Shapes bisher übersprungen.

Technische Umsetzung: Separaten swept trigger path für relevante Motion mit Enter/Stay/Exit/PassThrough, stabiler pair/subshape identity, Tick/TOI. Unterschied zwischen pre-solve geometrischem Kontakt und bestätigtem Event klar. Bounded Gameplay/Cosmetic Queues, explicit overflow, stale exit IDs und removal/reset sauber. Keine Gameplay-Schlüsse aus nicht vorhandenem solved impulse.

Abnahme:

- [ ] Thin trigger vollständige Durchquerung in einem Tick, auch stationärer Actor/moving volume <!-- b3743c3d-7626-5ec2-8787-796904e02c9c -->
- [ ] Sleeping overlap, enter/stay/exit, remove/recreate, reset, filters <!-- 6755f5e8-524f-5e7f-becd-a23adc5b0841 -->
- [ ] Event coalescing und canonical order; keine doppelte Enter/Exit <!-- 85ac285d-3a2d-505c-8d9e-13aaca740145 -->
- [ ] Capacity overflow explizit, kein unvollständiges kritisches Event-Paket als Erfolg <!-- b9a60842-5eed-51b3-9e03-d55fc67c369c -->
- [ ] Native diskrete Sensors bleiben kompatibel; Shot/Gameplay-Policy im Consumer <!-- 78a01ff9-d0be-5746-ae11-b8d5e415f0e4 -->

Abhängigkeiten: PHY-07 / Collision Channels und symmetrische Pair-/Query-Filter vereinheitlichen; PHY-01 / Relative Sweeps auch bei stationären Charakteren absichern; PHY-03 / Gemeinsame Ray-/Shape-/Overlap-Query-API mit Filter und Fehlerstatus schneiden

Planung 05.12.2026 · Quellcode-Audit, keine neue Implementierung oder Abnahme. Engine/Game-Pin und Scope vor Umsetzung prüfen; keine Änderung von autoritativen Spielregeln ohne Consumer-/Owner-Gate.

**GPL-Consumer-Vertrag (06.12.2026, geplant):** Trigger/Occupancy für Interactable/Objective als bestätigte Events aus PHY liefern; GPL bewertet Gameplay Policy.

**Weitere Teilschritte**

- [ ] Trigger/Occupancy für Interactable/Objective als bestätigte Events aus PHY liefern; GPL bewertet Gameplay Policy. <!-- 5032b1c6-61a6-5fc3-87cd-89d423875f9e -->

`efb07906-87df-531b-a5a6-4b7b6330bc9c` · `Novacore` · `physics` · `PHY-07` · `aaa-plan`
<!-- Nexus 85a9fec7-7c12-5394-b564-c3656f596609 | 2026-12-05T17:35:04.126Z | 2026-12-06T10:18:02.646Z -->

<a name="eng-5fbcd0c4"></a>

## ENG · P1 | PHY-08 · Physics Hot Data, Query Scratch und Batch-Queries benchmarken

**Offen** · Priorität `mid` · Stufe 15 · [02 · NovaCore Engine · Roadmap & Architecture](../reference/Roadmap.md)

**Voraussetzungen**  [ENG · Query- und Tick-Kosten im echten KCC/6v6 messen](#eng-16e1c113) · [ENG · PHY-P04 · Static BVH vs. Jolt Broadphase an Legacy-KCC benchmarken](#eng-4b08e4b2) · [ENG · Multi-Plane Sweep-and-Slide und bounded Contact Recovery stabilisieren](#eng-6e50306f) · [ENG · PHY-P07 · Dirty Static Sync, Native Shape Sharing und Batch Insert](#eng-8c05be0c) · [ENG · CORE-P07c · Bounded Tick-/Frame-/Worker Scratch und Pool-/Page-Verträge implementieren](CORE.md#eng-d4d6f9a2)

**Direkte Folgeaufgaben**  [ENG · PHY-P09 · Thread-sichere Jolt Contact Capture und Job-System-Integration](#eng-ad0bb793) · [ENG · SRV-P08a · Server Memory Scope, Allocator-Budgets und High-Water Telemetrie definieren](SRV.md#eng-612691ea) · [ENG · AUD-P08b · Budgetierte Direct Sound-/Occlusion-Queries außerhalb des Audio-Pfads entwickeln](AUD.md#eng-de2be121)

Bestand / Quellcode: CharacterContact Strings/Vectors, linear findPrimitive/Collider-ID-Lookup und mehrfacher Resolve/Probe. RigidBody Queries erzeugen Shapes und temporäre Collectors.

Technische Umsetzung: Stable numeric IDs/handles und cold debug labels trennen, hot bounds/transform/flags Layout evaluieren (AoS/SoA, SIMD nur messen). Wiederverwendbare per-worker scratch, small manifolds, prepared shape handles und batch query API. Wiederholte Resolves/Probes nur bei nachweisbar identischen Semantiken zusammenfassen.

Abnahme:

- [ ] Allocations pro query/tick messen und Hot-Path-Ziel definieren <!-- db6d7d9e-895a-5236-9fe9-d61f2b15c7e1 -->
- [ ] Batch vs Einzelqueries gleicher Tick/Revision und gleiche Ergebnisse <!-- 2866c53d-3457-54c1-bc3c-d4df537edd0f -->
- [ ] Candidate/Contact Buffers unter Overflow und Memory Pressure prüfen <!-- 8635a2f9-ce92-5d38-bc89-188e92a25c40 -->
- [ ] AoS/SoA/SIMD Baseline vergleichen, keine Plattformparität verlieren <!-- f4fd8b25-6fa4-5cc8-805e-c9d4469bdecf -->
- [ ] P95/P99 Query und 6v6 CPU-Zeit messen <!-- e5039eda-e154-5700-a2ce-b26a8ea0592b -->

Abhängigkeiten: PHY-00 / Query- und Tick-Kosten im echten KCC/6v6 messen; PHY-03 / PHY-P04 · Static BVH vs. Jolt Broadphase an Legacy-KCC benchmarken; PHY-04 / Multi-Plane Sweep-and-Slide und bounded Contact Recovery stabilisieren; PHY-06 / PHY-P07 · Dirty Static Sync, Native Shape Sharing und Batch Insert

Planung 05.12.2026 · Quellcode-Audit, keine neue Implementierung oder Abnahme. Engine/Game-Pin und Scope vor Umsetzung prüfen; keine Änderung von autoritativen Spielregeln ohne Consumer-/Owner-Gate.

**CORE Consumer-Ergänzung · 06.12.2026:** Core PMR Tracking und bounded Tick-/Worker Scratch konsumieren; PHY query hot data und konkrete Batch-Query-Metriken bleiben hier.

**AUD-Integration (06.12.2026; offen):** Akustische Query-Arbeit außerhalb Callback budgetieren; gemeinsame read-only Spatial-/Collision-Verträge prüfen.
Kanonische Audio-Consumer: ENG · P1 | AUD-08 · AUD-P08b · Budgetierte Direct Sound-/Occlusion-Queries außerhalb des Audio-Pfads entwickeln (Task de2be121-a20a-5f83-93e2-2808f0f69af5). Bestehende fachliche Ownership und Status unverändert; dies ist keine zusätzliche harte Voraussetzung für frühere Teilabnahmen.

**Weitere Teilschritte**

- [ ] Core PMR Tracking und bounded Tick-/Worker Scratch konsumieren; PHY query hot data und konkrete Batch-Query-Metriken bleiben hier. <!-- 294ab703-b37f-5b22-983b-3f8d2357c2c0 -->
- [ ] AUD-Integration: Akustische Query-Arbeit außerhalb Callback budgetieren; gemeinsame read-only Spatial-/Collision-Verträge prüfen. <!-- 22ae2b57-4e39-58dc-a812-305f98ab072f -->

`5fbcd0c4-f91d-5583-8435-bc4a90ae3a33` · `Novacore` · `physics` · `PHY-08` · `aaa-plan`
<!-- Nexus a1b437ad-0c74-5abe-bee1-0338b75f0986 | 2026-12-05T17:35:04.126Z | 2026-12-06T16:09:41.713Z -->

<a name="eng-ad0bb793"></a>

## ENG · P1 | PHY-08 · PHY-P09 · Thread-sichere Jolt Contact Capture und Job-System-Integration

**Offen** · Priorität `mid` · Stufe 16 · [02 · NovaCore Engine · Roadmap & Architecture](../reference/Roadmap.md)

**Voraussetzungen**  [ENG · PHY-P06 · RigidBodyWorld in private Jolt-Module aufteilen](#eng-55df9e9e) · [ENG · PHY-P08 · Swept Trigger, Occupancy und kritische Event-Pfade entwickeln](#eng-efb07906) · [ENG · Physics Hot Data, Query Scratch und Batch-Queries benchmarken](#eng-5fbcd0c4) · [ENG · Solver Profiles, Sleeping, CCD-Kosten und Body-Budgets festlegen](#eng-2d281f79) · [ENG · CORE-P08b · Job Dependencies, Scope, Cancellation und Completion sicher ausführen](CORE.md#eng-a02c2206) · [ENG · CORE-P08c · Critical/Background/IO-Lanes und Thread-Affinity trennen](CORE.md#eng-b9b59ae3)

**Direkte Folgeaufgaben**  [ENG · Fixed-Tick-, Substep- und Physics-Snapshot-Scheduler evaluieren](#eng-1986e358) · [ENG · SRV-P08b · Single-writer Server Job- und Snapshot-Publish-Vertrag evaluieren](SRV.md#eng-fede2200) · [ENG · ANM-P08d · Actor-basierte Animation Jobs an gemeinsamen Core-Scheduler anbinden](ANM.md#eng-57ac8d86)

Bestand / Quellcode: RigidBodyWorld.cpp:316–390 rawCount/rawContacts/captureOverflow ausdrücklich SingleThreaded; jobs=JobSystemSingleThreaded. Temp allocator 8 MiB + fallback.

Technische Umsetzung: Vor Threadpool-Wechsel bounded thread-local oder atomisch reservierte Contact Collector Slots, keine Locks/Allocation/Game callbacks in native callbacks. Canonical merge nach Update. Jolt Worker an zukünftiges gemeinsames Engine Job System anbinden; bis dahin begrenzte Test-Worker und Single-Thread-Fallback. World mutation nur am Tick barrier.

Abnahme:

- [ ] TSan/Race-Tests wo verfügbar, parallele Callback-Bursts und Overflow <!-- e8340ae8-3f76-53b2-b951-4bfe8ad2cedf -->
- [ ] Canonical event sequence und same-build repeats bei 1/2/4 Workers <!-- 9f9cf24d-aab8-5d26-8724-6b1d3a857bb3 -->
- [ ] Job-Lifetime, Shutdown und World Reset mit laufenden Jobs <!-- dbf4f48b-8694-5da6-8d92-22ee9fec262f -->
- [ ] Physic/Render/Asset CPU-Core-Oversubscription messen <!-- 127d5d07-80d1-5404-8ea9-726752f6bcbd -->
- [ ] Entscheidung über Jobzahl anhand P99 Tick und realem CPU-Budget <!-- a8a38d82-09dd-5b92-ad1c-03f139400393 -->

Abhängigkeiten: PHY-06 / PHY-P06 · RigidBodyWorld in private Jolt-Module aufteilen; PHY-07 / PHY-P08 · Swept Trigger, Occupancy und kritische Event-Pfade entwickeln; PHY-08 / Physics Hot Data, Query Scratch und Batch-Queries benchmarken; PHY-06 / Solver Profiles, Sleeping, CCD-Kosten und Body-Budgets festlegen

Planung 05.12.2026 · Quellcode-Audit, keine neue Implementierung oder Abnahme. Engine/Game-Pin und Scope vor Umsetzung prüfen; keine Änderung von autoritativen Spielregeln ohne Consumer-/Owner-Gate.

**SRV Consumer-Ergänzung · 06.12.2026:** SRV · Jolt- und Core-Job Integration mit eindeutiger World Mutation, Worker-Scratch, Threadbudget und Multi-Process-Stress prüfen.

**CORE Consumer-Ergänzung · 06.12.2026:** Core Scheduler/Job Scope erst nach thread-safe raw contact capture und stabiler Merge-/Overflow-Policy anbinden. JobSystemSingleThreaded bis Abnahme beibehalten; kein direkter Switch.

**Weitere Teilschritte**

- [ ] SRV · Jolt- und Core-Job Integration mit eindeutiger World Mutation, Worker-Scratch, Threadbudget und Multi-Process-Stress prüfen. <!-- f86cab13-c26b-5c56-ae9d-021c9bd7ffa7 -->
- [ ] Core Scheduler/Job Scope erst nach thread-safe raw contact capture und stabiler Merge-/Overflow-Policy anbinden. JobSystemSingleThreaded bis Abnahme beibehalten; kein direkter Switch. <!-- 7d084c15-b50a-5c92-9dd5-345bf7bbb40e -->

`ad0bb793-1c7a-58b7-a43f-f61e3ef44bae` · `Novacore` · `physics` · `PHY-08` · `aaa-plan`
<!-- Nexus f6efae25-a520-5848-82af-5677e6811ffa | 2026-12-05T17:35:04.126Z | 2026-12-06T11:26:50.395Z -->

<a name="eng-1986e358"></a>

## ENG · P1 | PHY-08 · Fixed-Tick-, Substep- und Physics-Snapshot-Scheduler evaluieren

**Offen** · Priorität `mid` · Stufe 17 · [02 · NovaCore Engine · Roadmap & Architecture](../reference/Roadmap.md)

**Voraussetzungen**  [ENG · Query- und Tick-Kosten im echten KCC/6v6 messen](#eng-16e1c113) · [ENG · Moving-/Rotating-Support mit Start-/Target-Pose und lokalen Anchors](#eng-e4f9a8ba) · [ENG · Solver Profiles, Sleeping, CCD-Kosten und Body-Budgets festlegen](#eng-2d281f79) · [ENG · PHY-P09 · Thread-sichere Jolt Contact Capture und Job-System-Integration](#eng-ad0bb793)

**Direkte Folgeaufgaben**  [ENG · Canonical Physics State, deterministische Hashes und historische Query-Snapshots](#eng-146543f4) · [ENG · Physics Production Acceptance und Server-/Movement-/SDK-Gates abnehmen](#eng-4082939a) · [ENG · SRV-P07a · Gemeinsames Simulation Timing Profile mit Sekunden-zu-Ticks-Vertrag](SRV.md#eng-6579f5ae)

Bestand / Quellcode: PhysicsStepConfig default 1/60s maxSubsteps 4; RigidBodyWorld rejects skipped/duplicate ticks; Nemisis FacilityMatch.cpp 60 Hz. 165 Render-FPS getrennt.

Technische Umsetzung: Phasen für validated commands, start pose, kinematic targets, Character Query, Rigid Solver, confirmed events und published state. 60 Hz Baseline erhalten, 120/128 Hz bench; substep policy deterministisch und nicht von Renderzeit abhängig. Begrenztes catch-up, fail-state statt double step, Server/Client CPU-Headroom.

Abnahme:

- [ ] 60/120/128-Hz workload, P95/P99 tick costs und backlog erfassen <!-- 0e5c3455-5b50-5740-88be-4459152fae9f -->
- [ ] Duplicate/skipped tick und overload/catchup policy testen <!-- e4aafa1a-cb64-5b36-bdd3-9e928d883f2d -->
- [ ] Gleiche Inputs bei unterschiedlichen Render-Hz; keine Framerate-abhängigen Physics-Regeln <!-- 22393d11-c46d-5e11-b1c7-556770822562 -->
- [ ] Rigid substeps und Netzwerk-/Render-Snapshot Rate getrennt <!-- 39d86f92-074b-5977-8e3b-6bed62868f5d -->
- [ ] Vor Tickrate-Wechsel komplettes Match-/Network-Budget und Owner-Gate <!-- f27b114f-ae13-50a5-a0e7-48905ec1eaba -->

Abhängigkeiten: PHY-00 / Query- und Tick-Kosten im echten KCC/6v6 messen; PHY-05 / Moving-/Rotating-Support mit Start-/Target-Pose und lokalen Anchors; PHY-06 / Solver Profiles, Sleeping, CCD-Kosten und Body-Budgets festlegen; PHY-08 / PHY-P09 · Thread-sichere Jolt Contact Capture und Job-System-Integration

Planung 05.12.2026 · Quellcode-Audit, keine neue Implementierung oder Abnahme. Engine/Game-Pin und Scope vor Umsetzung prüfen; keine Änderung von autoritativen Spielregeln ohne Consumer-/Owner-Gate.

MOV-Integration (05.12.2026): MOV-08: Input-Pump und Event-Zeitfenster durch MOV, Physics Substeps/Tick-Budgets hier; später Core Scheduler koordinieren, keine konkurrierende Tick-Schleife.

**SRV Consumer-Ergänzung · 06.12.2026:** SRV · SimulationProfile, Fixed Tick/Substeps und Scheduler-Clock gemeinsam validieren; keine heimliche dt-/Rate-Änderung.

**CORE Consumer-Ergänzung · 06.12.2026:** Finite Tick-/Clock-Konvention aus CORE nutzen; PHY Substeps und PhysicsSnapshot, SRV deadlines und MOV Client-Recovery bleiben getrennte Policies.

**Weitere Teilschritte**

- [ ] 60 baseline und 120/128 candidate mitsamt Gamepad angular-rate / timer rounding messen <!-- 5bb94b0e-28a8-5fbf-9137-6e313f389f5c -->
- [ ] SRV · SimulationProfile, Fixed Tick/Substeps und Scheduler-Clock gemeinsam validieren; keine heimliche dt-/Rate-Änderung. <!-- aa937361-76c0-5d40-9f5e-42af357c6916 -->
- [ ] Finite Tick-/Clock-Konvention aus CORE nutzen; PHY Substeps und PhysicsSnapshot, SRV deadlines und MOV Client-Recovery bleiben getrennte Policies. <!-- de04a62d-3e87-510a-a0bc-502bb56f984d -->

`1986e358-da9b-5711-ab3c-7fe3b8dc0cb2` · `Novacore` · `physics` · `PHY-08` · `aaa-plan`
<!-- Nexus 6f1b26d9-8cc2-5d5f-8880-144226f64de1 | 2026-12-05T17:35:04.126Z | 2026-12-06T11:26:50.395Z -->

<a name="eng-146543f4"></a>

## ENG · P0 | PHY-09 · Canonical Physics State, deterministische Hashes und historische Query-Snapshots

**Offen** · Priorität `high` · Stufe 18 · [02 · NovaCore Engine · Roadmap & Architecture](../reference/Roadmap.md)

**Voraussetzungen**  [ENG · PHY-P01a · Contact Keys, Manifold-Dedup und Sortierung härten](#eng-830fc422) · [ENG · Desired Motion / Resolved Collision als generischen Character-Vertrag schneiden](#eng-e8930e09) · [ENG · Moving-/Rotating-Support mit Start-/Target-Pose und lokalen Anchors](#eng-e4f9a8ba) · [ENG · PHY-P03 · Kanonische statische Query-Geometrie für Movement und virtuelle Trefferprüfungen](#eng-52135e30) · [ENG · Fixed-Tick-, Substep- und Physics-Snapshot-Scheduler evaluieren](#eng-1986e358)

**Direkte Folgeaufgaben**  [ENG · Historischen Hitbox-Asset-/Physics-Pose-Vertrag vorbereiten](#eng-87e1a6ed) · [ENG · Physics Production Acceptance und Server-/Movement-/SDK-Gates abnehmen](#eng-4082939a) · [NEM · Kanonischen Movement State und vollständige Prediction Serialization migrieren](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/MOV.md#nem-9b0d04d7) · [ENG · NET-P07a · Generisches Reconciliation-/Replay-Framework begrenzen](NET.md#eng-259fd190) · [NEM · NET-P04b · Serverseitig validierte Rewind-Time- und Fairness-Policy](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/NET.md#nem-240b4e32) · [ENG · Fractional History Sampling und read-only Query Context integrieren](NET.md#eng-da76090b) · [ENG · SRV-P06a · Isolierte MatchInstance und immutable Simulation Snapshots definieren](SRV.md#eng-eaff4db6) · [NEM · SRV-P06b · Nemisis advanceMatch an einen deterministischen Tick-Systemgraph anbinden](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/SRV.md#nem-b86f2ba5) · [ENG · SRV-P09b · Autoritativen Headless Replay Runner und Checkpoint-Contract entwickeln](SRV.md#eng-4d679af2)

Bestand / Quellcode: PhysicsSystem hashCharacterMotorState und CharacterContacts quantisieren ×10000; MatchArena history speichert feet/yaw/heightScale/spawn/alive, statische World; keine vollständige dynamische History.

Technische Umsetzung: State schema: feet/velocity/stance/shape, Ground/Support ID/anchor/pointVelocity, world/collision revision, tick, Motor-Timer-Vertrag. Stable canonical serialize und quantized hash als Diagnose (nicht bitgenauer Beweis). Read-only historische dynamische Collider Snapshot-API, keine Mutation der laufenden World. Same-build und cross-platform FP profile; nur kritische state prediction.

Abnahme:

- [ ] Replay mit vertauschter insertion order, Windows/Linux MSVC/Clang, FP settings <!-- bf0c5f2d-595a-53f4-b696-26e656572a81 -->
- [ ] State Hash plus numerische Delta-/Kontakt-/Event-Protokolle <!-- 5098cdf4-b683-57a3-9831-7ee8bb3d579d -->
- [ ] History invalidation bei world revision/respawn/teleport, tick mismatch als Fehler <!-- 2a7ce577-c10a-5bee-b288-0b44d1f9893d -->
- [ ] Kritische dynamische Objekte getrennt von kosmetischen Props; read-only history <!-- 9a19f331-fc15-53e1-a8ee-514ad8d69df6 -->
- [ ] Keine Solver-ID oder raw pointer serialisieren; Netcode regelt Rewind-/Authority-Policy <!-- 0106f648-2777-5fe5-8f0d-c3be150030d4 -->

Abhängigkeiten: PHY-01 / PHY-P01a · Contact Keys, Manifold-Dedup und Sortierung härten; PHY-04 / Desired Motion / Resolved Collision als generischen Character-Vertrag schneiden; PHY-05 / Moving-/Rotating-Support mit Start-/Target-Pose und lokalen Anchors; PHY-03 / PHY-P03 · Kanonische statische Query-Geometrie für Movement und virtuelle Trefferprüfungen; PHY-08 / Fixed-Tick-, Substep- und Physics-Snapshot-Scheduler evaluieren

Planung 05.12.2026 · Quellcode-Audit, keine neue Implementierung oder Abnahme. Engine/Game-Pin und Scope vor Umsetzung prüfen; keine Änderung von autoritativen Spielregeln ohne Consumer-/Owner-Gate.

MOV-Integration (05.12.2026): MOV-09: kanonischer Physics-State/Collision Revision/Support-History wird im Movement State Schema referenziert; NET übernimmt transport/rewind.

NET-Integration (06.12.2026): NET-09/10 konsumiert bestehende PHY-History; Fractional sample time, Match Epoch und unavailable status in Schnittstelle abstimmen.

**SRV Consumer-Ergänzung · 06.12.2026:** SRV · Per-Match Historical Snapshot, stabile Epoch/World Revision und read-only Publish; Replay des autoritativen Zustands.

**CORE Consumer-Ergänzung · 06.12.2026:** CORE World/Epoch/immutable snapshot und deterministic commit contracts nutzen; Same-build hash nicht mit cross-platform bitwise determinism gleichsetzen.

**Weitere Teilschritte**

- [ ] Support anchor, revision und Snapshot-Parität im Movement Restore/Replay sicherstellen <!-- 47c3b877-ff49-5a20-99b3-64f1ab597156 -->
- [ ] NET: History Shape-Lebensdauer, Revision und read-only Query-Vertrag prüfen <!-- 09ed22ba-ef94-538b-9ac2-cbc9cbd19749 -->
- [ ] SRV · Per-Match Historical Snapshot, stabile Epoch/World Revision und read-only Publish; Replay des autoritativen Zustands. <!-- 61334948-3d1a-53cb-8603-a822b4fa391f -->
- [ ] CORE World/Epoch/immutable snapshot und deterministic commit contracts nutzen; Same-build hash nicht mit cross-platform bitwise determinism gleichsetzen. <!-- 400e58bd-54d8-5d1d-80e7-ef09e18b826c -->

`146543f4-8b67-5fbf-a9bf-ff7c73bb1a45` · `Novacore` · `physics` · `PHY-09` · `aaa-plan`
<!-- Nexus 31e393c9-6391-5b38-b7bd-76239334d046 | 2026-12-05T17:35:04.126Z | 2026-12-06T11:26:50.395Z -->

<a name="eng-87e1a6ed"></a>

## ENG · P1 | PHY-09 · Historischen Hitbox-Asset-/Physics-Pose-Vertrag vorbereiten

**Offen** · Priorität `mid` · Stufe 19 · [02 · NovaCore Engine · Roadmap & Architecture](../reference/Roadmap.md)

**Voraussetzungen**  [ENG · Canonical Physics State, deterministische Hashes und historische Query-Snapshots](#eng-146543f4) · [ENG · Skeleton-/Animation-Assets separat cooken und Kompression prüfen](AST.md#eng-5060b20d) · [ENG · Collision-/Surface-Cook-Vertrag für Render, Physics und Server](AST.md#eng-24e48618) · [ENG · Collision Channels und symmetrische Pair-/Query-Filter vereinheitlichen](#eng-60dca437)

**Direkte Folgeaufgaben**  [ENG · Physics Production Acceptance und Server-/Movement-/SDK-Gates abnehmen](#eng-4082939a) · [NEM · Match Compatibility Manifest und Ready-/Lifecycle-Integration](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/NET.md#nem-5f802b07) · [NEM · NET-P09 · Gameplay-Hitbox-Rig/Gameplay-Pose als Match-Consumer integrieren](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/NET.md#nem-62c563a0) · [ENG · ANM-P09a · Reduzierten Headless Gameplay-Pose-Compiler und Sampler bereitstellen](ANM.md#eng-082833bf)

Bestand / Quellcode: MatchRules.hpp HitPose speichert feet/yaw/heightScale/spawn/alive; AST-05 Skeleton/Animation und Collision-IDs vorhanden. Visuelle Pose nicht vollständig historisiert.

Technische Umsetzung: Typisierte virtuelle Hitbox-Ressource mit stabilen Skeleton-/Bone-/Subshape-IDs, revisionsgebundene autoritative Pose und Query-Layer getrennt von Movement Capsule sowie Render LOD. API liefert reine geometrische Hit-/Miss-Resultate und historische Snapshot-ID. Game besitzt Schadens-/Match- und Lag-Compensation-Regeln; keine unkontrollierte Cosmetic-Pose-Wirkung.

Abnahme:

- [ ] Skeleton-/Hitbox-Revision kompatibel prüfen, missing bone Fehler <!-- 5b27c372-3225-5190-9a88-22a2521ff9bb -->
- [ ] Pose/stance und Render-LOD-Wechsel mit statischen Test-Fixtures <!-- dee2348b-88ac-5742-9772-c08a054af148 -->
- [ ] Historische Query ohne Live-World-Mutation; getrennte Character Capsule <!-- 74fd271a-db40-5aa2-97e0-cee3354965c3 -->
- [ ] Debug overlay für bestätigte Physics-Pose, keine erfundenen Accuracy-Werte <!-- c159adfa-754e-5440-a9a0-8c3b91be6c72 -->
- [ ] Schnittstellen-Gate zu Animation und NET-Analyse, kein neuer Netcode-Scope <!-- 026b4bdd-1c87-5a42-b589-dd4b6e8a451e -->

Abhängigkeiten: PHY-09 / Canonical Physics State, deterministische Hashes und historische Query-Snapshots; ENG · P1 | AST-05 · Skeleton-/Animation-Assets separat cooken und Kompression prüfen; ENG · P1 | AST-05 · Collision-/Surface-Cook-Vertrag für Render, Physics und Server; PHY-07 / Collision Channels und symmetrische Pair-/Query-Filter vereinheitlichen

Planung 05.12.2026 · Quellcode-Audit, keine neue Implementierung oder Abnahme. Engine/Game-Pin und Scope vor Umsetzung prüfen; keine Änderung von autoritativen Spielregeln ohne Consumer-/Owner-Gate.

NET-Integration (06.12.2026): NET-P09: PHY besitzt generischen Hitbox-/Gameplay-Pose-Vertrag; NET/Nemisis nur Consumer und Timing.

**ANM Consumer-Ergänzung · 06.12.2026:** ANM: reduzierter Gameplay Joint Mapping/Sampler liefert canonical pose; PHY behält Shape/Query Vertrag und NET History; Render-LOD oder IK darf Authority nicht verändern.

**Weitere Teilschritte**

- [ ] NET: Reduzierte Gameplay Pose unabhängig von visueller LOD/IK und Historien-Gültigkeit testen <!-- da73ce51-e78d-57f8-81ad-e309cdecdca1 -->
- [ ] ANM: reduzierter Gameplay Joint Mapping/Sampler liefert canonical pose; PHY behält Shape/Query Vertrag und NET History; Render-LOD oder IK darf Authority nicht verändern. <!-- 7ad10a9e-4920-5982-918e-9104cd51d714 -->

`87e1a6ed-971b-5467-8f05-6d97765f085a` · `Novacore` · `physics` · `PHY-09` · `aaa-plan`
<!-- Nexus d324e95d-bce4-5c3b-b9ca-41fb00e7f247 | 2026-12-05T17:35:04.126Z | 2026-12-06T07:47:03.744Z -->

<a name="eng-f1fec137"></a>

## ENG · P1 | PHY-10 · PHY-P10a · Cooked Collision Shapes laden und World/Server anbinden

**Offen** · Priorität `mid` · Stufe 12 · [02 · NovaCore Engine · Roadmap & Architecture](../reference/Roadmap.md)

**Voraussetzungen**  [ENG · Collision-/Surface-Cook-Vertrag für Render, Physics und Server](AST.md#eng-24e48618) · [ENG · Versionierte Asset-Packages und Client-/Server-Closure pilotieren](AST.md#eng-adb82a30) · [ENG · Convex-, Compound-, Static-Mesh- und Heightfield-Shapes über Jolt anbinden](#eng-a57e9fcc) · [ENG · Collision Channels und symmetrische Pair-/Query-Filter vereinheitlichen](#eng-60dca437) · [ENG · PHY-P07 · Dirty Static Sync, Native Shape Sharing und Batch Insert](#eng-8c05be0c)

**Direkte Folgeaufgaben**  [NEM · Authored Collision Proxy Roundtrip und gemeinsamen Facility-Motor integrieren](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/PHY.md#nem-2383a676) · [STU · PHY-P10b · Physics Inspector, Collision Authoring und Debug Draw in vorhandene Views integrieren](../../studio/tasks/PHY.md#stu-f1c84b48) · [NEM · SRV-P06c · Autoritative Spawn- und Respawn-Validierung erweitern](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/SRV.md#nem-b346d109) · [NEM · SRV-P05c · Expliziten Server Package Root und Gameplay-Manifest-Consumer anbinden](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/SRV.md#nem-1efc27fe) · [ENG · SRV-P06d · Immutable Map Resource Cache und Warm-Load-Lifetime integrieren](SRV.md#eng-1a12182e) · [NEM · SRV-P09a · Bestehende Headless Probes zu Server Load Harness erweitern](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/SRV.md#nem-8627b62d) · [ENG · GPL-P07g · Gameplay Entity Factory und Prefab-Component-Vertrag vorbereiten](GPL.md#eng-942bb6b5)

Bestand / Quellcode: AST-05 Collision-/Surface-Cook-Vertrag und AST-06 Client/Server Closure vorhanden. AuthoredCollision.cpp erlaubt explizite Box-Proxies, orthogonal/yaw, 1..256 proxies; aktueller Game authored mesh path dekorativ.

Technische Umsetzung: Bestehenden AST-Cooker als Producer nutzen (kein zweiter Cooker). Backend-spezifische Shape/BVH-/Mass/Inertia-Preparation im Physics Adapter, versionierter Collider/shape/subshape/surface contract, bounds, positive scale, canonical transforms. Server-only collision package vollständig vor Match, revision/hash unabhängig vom Render Streaming.

Abnahme:

- [ ] Box/compound/convex/static mesh/heightfield je unterstütztem Profil <!-- ac773bc4-1285-570c-a2b7-a66799eb24e6 -->
- [ ] Editor-Cook → Engine Load → kanonische Collider-IDs/Transforms/Query Geometry <!-- a8889e97-5ec6-5ad6-a24e-00c78b2c178c -->
- [ ] Client/Server collision hash kompatibel, fehlende kritische Daten blockieren Match <!-- 3f4ad93a-5c86-5d3e-865e-81265f04cfb6 -->
- [ ] Render LOD/Texture eviction ändert keine autoritative Collision <!-- ad3eaad7-f7a6-5327-b370-db5afa8f1eac -->
- [ ] Explizite Proxies, no-collision Deko und invalid/pitch-roll Fälle sauber melden <!-- 31fd0b0a-92d8-589f-b203-17e3da3b67e4 -->

Abhängigkeiten: ENG · P1 | AST-05 · Collision-/Surface-Cook-Vertrag für Render, Physics und Server; ENG · P0 | AST-06 · Versionierte Asset-Packages und Client-/Server-Closure pilotieren; PHY-06 / Convex-, Compound-, Static-Mesh- und Heightfield-Shapes über Jolt anbinden; PHY-07 / Collision Channels und symmetrische Pair-/Query-Filter vereinheitlichen; PHY-06 / PHY-P07 · Dirty Static Sync, Native Shape Sharing und Batch Insert

Planung 05.12.2026 · Quellcode-Audit, keine neue Implementierung oder Abnahme. Engine/Game-Pin und Scope vor Umsetzung prüfen; keine Änderung von autoritativen Spielregeln ohne Consumer-/Owner-Gate.

**SRV Consumer-Ergänzung · 06.12.2026:** SRV · Cooked Physics Shapes und World/Server-Load über gemeinsame AST Closure und bounded Lifetime; alle kritischen Daten vor Ready pinnen.

World Deep Dive 06.12.2026 · Ergänzung (WLD, offen):
WLD gameplay package canonical shapes/surface/spawn closure laden und im Game/Server vollständig vor Match pinnen.

**Weitere Teilschritte**

- [ ] SRV · Cooked Physics Shapes und World/Server-Load über gemeinsame AST Closure und bounded Lifetime; alle kritischen Daten vor Ready pinnen. <!-- 5b1d4c96-8194-55c7-b8d6-e697cc9f46d4 -->
- [ ] WLD gameplay package canonical shapes/surface/spawn closure laden und im Game/Server vollständig vor Match pinnen. <!-- 4fd84b6b-d0bc-5a6f-8cc7-933a2caa253e -->

`f1fec137-824c-55a8-9679-6793393e4e31` · `Novacore` · `physics` · `PHY-10` · `aaa-plan`
<!-- Nexus 8f995b6f-4ff7-5571-9eff-271ddb334653 | 2026-12-05T17:35:04.126Z | 2026-12-06T13:18:24.828Z -->

<a name="eng-4082939a"></a>

## ENG · P0 | PHY-11 · Physics Production Acceptance und Server-/Movement-/SDK-Gates abnehmen

**Offen** · Priorität `high` · Stufe 20 · [02 · NovaCore Engine · Roadmap & Architecture](../reference/Roadmap.md)

**Voraussetzungen**  [ENG · Query- und Tick-Kosten im echten KCC/6v6 messen](#eng-16e1c113) · [ENG · Multi-Plane Sweep-and-Slide und bounded Contact Recovery stabilisieren](#eng-6e50306f) · [ENG · Up/Forward/Down-Step-Solver und Mesh-Internal-Edges prüfen](#eng-f096be1b) · [ENG · Moving-/Rotating-Support mit Start-/Target-Pose und lokalen Anchors](#eng-e4f9a8ba) · [ENG · Solver Profiles, Sleeping, CCD-Kosten und Body-Budgets festlegen](#eng-2d281f79) · [ENG · Character-/Dynamic-Body- und Character-Pair-Policies definieren](#eng-d91b1305) · [ENG · Physics Material Registry und Surface Response aus AST anbinden](#eng-df81c9b9) · [ENG · PHY-P08 · Swept Trigger, Occupancy und kritische Event-Pfade entwickeln](#eng-efb07906) · [ENG · Fixed-Tick-, Substep- und Physics-Snapshot-Scheduler evaluieren](#eng-1986e358) · [ENG · Canonical Physics State, deterministische Hashes und historische Query-Snapshots](#eng-146543f4) · [ENG · Historischen Hitbox-Asset-/Physics-Pose-Vertrag vorbereiten](#eng-87e1a6ed) · [NEM · Authored Collision Proxy Roundtrip und gemeinsamen Facility-Motor integrieren](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/PHY.md#nem-2383a676) · [STU · PHY-P10b · Physics Inspector, Collision Authoring und Debug Draw in vorhandene Views integrieren](../../studio/tasks/PHY.md#stu-f1c84b48) · [ENG · Renderer-Produktionsgates und Hardware-Matrix abnehmen](RND.md#eng-a0b24358) · [ENG · Content-Produktionsgates, Clean Checkout und Stress-Matrix abnehmen](AST.md#eng-6fbcbb19)

**Direkte Folgeaufgaben**  [NEM · Movement Production Acceptance mit Input-, Camera-, Match- und Owner-Gates abnehmen](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/MOV.md#nem-9c8f3d71) · [ENG · SRV-P05g · Server Runtime-, Scheduler- und unabhängige SDK-/Package-Gates abnehmen](SRV.md#eng-e6e28aaf) · [ENG · WLD-P01b · World-Contract-, Cook-, Spatial- und Resource-Acceptance durchführen](WLD.md#eng-af3ecbf5)

Bestand / Quellcode: Bestehende tests/physics_kcc_tests.cpp, rigid_body_tests.cpp, authored_collision_tests.cpp, character_virtual_comparison.cpp und Nemisis greybox_collision/movement_replay/physics props smoke. Historische Merge/CI-Berichte sind kein neuer Nachweis.

Technische Umsetzung: Vollständige versionierte Matrix: Geometry/Movement Course, Kinematic Lab, RigidBody Arena, Dense Facility, 12-player Match. Client P99 local char ≤0,20 ms; Server zwölf Characters ≤1,50 ms; extra queries ≤0,50 ms; bounded RigidBody ≤1,00 ms als vorgeschlagene, noch zu kalibrierende Budgets. 60/120/128 Hz, overload, capacities, memory, race, repeatability, visual/Owner und consumer pins separat. Kein Freigabeautomatismus.

Abnahme:

- [ ] Exakte Engine/Game/SDK/Collision Revision, Hardware/Compiler, Workload und Profiler erfassen <!-- e43cc822-4b40-5993-a6ac-39c5bbe1d9e5 -->
- [ ] Unit/Property/Fuzz/Sanitizer, optional Jolt an/aus, Cross-platform replay und CCD <!-- 795a31be-98f3-5e8f-ac2d-d59582269feb -->
- [ ] Long-running 6v6 und realer Client/Server; P50/P95/P99, candidates, contacts, allocations und drift <!-- 81fa19ba-5151-5f2a-89c2-15015589527c -->
- [ ] Kapazität/overflow/rollback/recovery, alle kritischen collision assets vorhanden <!-- 6e7b4451-522e-5dfa-afd8-2a63c052490e -->
- [ ] Studio/Nemisis visual/Owner Acceptance und RND/AST-Integrationsgate referenzieren <!-- 1af25b63-18c2-5f1e-87b9-935f01c76149 -->

Abhängigkeiten: PHY-00 / Query- und Tick-Kosten im echten KCC/6v6 messen; PHY-04 / Multi-Plane Sweep-and-Slide und bounded Contact Recovery stabilisieren; PHY-05 / Up/Forward/Down-Step-Solver und Mesh-Internal-Edges prüfen; PHY-05 / Moving-/Rotating-Support mit Start-/Target-Pose und lokalen Anchors; PHY-06 / Solver Profiles, Sleeping, CCD-Kosten und Body-Budgets festlegen; PHY-06 / Character-/Dynamic-Body- und Character-Pair-Policies definieren; PHY-07 / Physics Material Registry und Surface Response aus AST anbinden; PHY-07 / PHY-P08 · Swept Trigger, Occupancy und kritische Event-Pfade entwickeln; PHY-08 / Fixed-Tick-, Substep- und Physics-Snapshot-Scheduler evaluieren; PHY-09 / Canonical Physics State, deterministische Hashes und historische Query-Snapshots; PHY-09 / Historischen Hitbox-Asset-/Physics-Pose-Vertrag vorbereiten; PHY-10 / Authored Collision Proxy Roundtrip und gemeinsamen Facility-Motor integrieren; PHY-10 / PHY-P10b · Physics Inspector, Collision Authoring und Debug Draw in vorhandene Views integrieren; ENG · P1 | RND-08 · Renderer-Produktionsgates und Hardware-Matrix abnehmen; ENG · P0 | AST-10 · Content-Produktionsgates, Clean Checkout und Stress-Matrix abnehmen

Planung 05.12.2026 · Quellcode-Audit, keine neue Implementierung oder Abnahme. Engine/Game-Pin und Scope vor Umsetzung prüfen; keine Änderung von autoritativen Spielregeln ohne Consumer-/Owner-Gate.

MOV-Integration (05.12.2026): MOV-11: Physics QA bleibt eigenständig; Movement Production Acceptance nutzt diese Gates und bestehende KCC/SDK-/Hardware-Evidenz.

**SRV Consumer-Ergänzung · 06.12.2026:** SRV · Headless Physics Release, Multi-Match-Isolation und Production-Scheduler-Verträge als Consumer-Gates prüfen.

**Weitere Teilschritte**

- [ ] MOV-T07/T08/T09/T20 an Shared Physics Fixtures prüfen; Ergebnis an MOV QA referenzieren <!-- 07e96897-291d-5021-bac8-af323104adf8 -->
- [ ] SRV · Headless Physics Release, Multi-Match-Isolation und Production-Scheduler-Verträge als Consumer-Gates prüfen. <!-- d885a328-b873-5683-b260-d0db0a8f618e -->

`4082939a-31b6-5597-aab0-61c56e7582ff` · `Novacore` · `physics` · `PHY-11` · `aaa-plan`
<!-- Nexus 2ef38ad8-e691-5c17-b818-be1134bf4b27 | 2026-12-05T17:35:04.126Z | 2026-12-06T06:48:59.410Z -->
