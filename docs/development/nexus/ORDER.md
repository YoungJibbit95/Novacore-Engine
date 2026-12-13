# Reihenfolge der Arbeitspakete

[Gemeinsame Integration](README.md) · [NovaCore Engine](engine/README.md) · [Nemisis](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/README.md) · [NovaCore Studio](studio/README.md)

Jede Aufgabe steht in ihrer frühesten möglichen Stufe. Die Stufe ist eins plus die höchste Stufe ihrer direkten Voraussetzungen. Ein Team kann weiterarbeiten, sobald seine eigenen Voraussetzungen erfüllt sind. Für voneinander unabhängige Arbeiten gibt es keine gemeinsame Wartefrist.

Der Stand stammt vom 12. Dezember 2026. **Offen**, **In Arbeit** und **Erledigt** geben den Status in Nexus wieder. Die 17 bereits erledigten Aufgaben stehen in der ersten Stufe. Für den Einstieg gibt es eine [Liste der elf offenen Aufgaben ohne ausstehende Voraussetzungen](README.md#einstieg).

[1](#stufe-1) · [2](#stufe-2) · [3](#stufe-3) · [4](#stufe-4) · [5](#stufe-5) · [6](#stufe-6) · [7](#stufe-7) · [8](#stufe-8) · [9](#stufe-9) · [10](#stufe-10) · [11](#stufe-11) · [12](#stufe-12) · [13](#stufe-13) · [14](#stufe-14) · [15](#stufe-15) · [16](#stufe-16) · [17](#stufe-17) · [18](#stufe-18) · [19](#stufe-19) · [20](#stufe-20) · [21](#stufe-21) · [22](#stufe-22) · [23](#stufe-23) · [24](#stufe-24) · [25](#stufe-25) · [26](#stufe-26) · [27](#stufe-27) · [28](#stufe-28) · [29](#stufe-29) · [30](#stufe-30) · [31](#stufe-31) · [32](#stufe-32) · [33](#stufe-33) · [34](#stufe-34) · [35](#stufe-35) · [36](#stufe-36) · [37](#stufe-37) · [38](#stufe-38) · [39](#stufe-39) · [40](#stufe-40) · [41](#stufe-41) · [42](#stufe-42) · [43](#stufe-43)

## Stufe 1

| Bereich | Paket | Einordnung | Status |
| --- | --- | --- | --- |
| ENG | [ANM-01 · ANM-P01d · Native Pose-Auswertung transaktional und revisionssicher machen](engine/tasks/ANM.md#eng-dcb03efd) | P0 | Offen |
| ENG | [AUD-00 · AUD-P01a · AudioOutput-Baseline und Offline-/Device-Diagnostik erfassen](engine/tasks/AUD.md#eng-45c1446c) | P0 | Offen |
| ENG | [CORE-00 · CORE-P01a · Core-/ECS-Baseline und Contract-Fixtures erfassen](engine/tasks/CORE.md#eng-7a8bd1fd) | P0 | Offen |
| ENG | [Engine Issue #6 in Contracts schneiden](engine/tasks/BASE.md#eng-02760448) | P0 | Offen |
| ENG | [MOV-07 · MOV-P02a · Timestamped Input Event Queue, Device IDs und Clock Mapping entwickeln](engine/tasks/MOV.md#eng-068eeb14) | P0 | Offen |
| ENG | [NET-00 · NET-P01 · Packet-/Command-/Snapshot-Trace und Network-Metriken etablieren](engine/tasks/NET.md#eng-74e479b8) | P0 | Offen |
| ENG | [SRV-01 · SRV-P02a · Novacore Server-Scaffold als tickbasierten Headless Smoke korrigieren](engine/tasks/SRV.md#eng-a91d1c42) | P0 | Offen |
| HQ | [Revisionsregister vor Consumer-Test aktualisieren](INTEGRATION.md#hq-3d61414d) | P0 | Offen |
| HQ | [Projektstatus und Devlogs abgleichen](INTEGRATION.md#hq-bd45ffe7) | Review | Offen |
| NEM | [Issue #6 auf verbleibende FP-Anforderungen triagieren](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/BASE.md#nem-d4a591ad) | P1 | Offen |
| STU | [World: geordnete Multi-Selection mit Gruppen-Undo](studio/tasks/BASE.md#stu-abaf3bf8) | P1 | Offen |
| ENG | [KCC unter Plattform und Rampen](engine/tasks/BASE.md#eng-a3150862) | Done | Erledigt |
| ENG | [LOD aus transformierten Bounds](engine/tasks/BASE.md#eng-c0557c3d) | Done | Erledigt |
| ENG | [Motor-Tickbudget & Replay-Module](engine/tasks/BASE.md#eng-2b826b1c) | Done | Erledigt |
| ENG | [PBR authored Basisfarbe](engine/tasks/BASE.md#eng-5c084fb9) | Done | Erledigt |
| ENG | [Weltbox-Culling](engine/tasks/BASE.md#eng-691c83fd) | Done | Erledigt |
| ENG | [glTF Accessors & Material-Transform-Index](engine/tasks/BASE.md#eng-7fa48a5c) | Done | Erledigt |
| NEM | [Landebuffer, Kamera, Replays & Ledge-Kurs](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/BASE.md#nem-faece435) | Done | Erledigt |
| NEM | [Mantle-Sweep & Slide→Sprint](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/BASE.md#nem-fe2258f6) | Done | Erledigt |
| NEM | [Nysa Studio-Referenz integrieren](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/BASE.md#nem-5d7a98f3) | Done | Erledigt |
| NEM | [Nysa-3, Surface-Playtest & Skybox-Pin](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/BASE.md#nem-aecc3b1c) | Done | Erledigt |
| NEM | [Slide-Momentum an Rampen](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/BASE.md#nem-cfe5fff5) | Done | Erledigt |
| STU | [A1 Helper-Visibility & Joint-Pose](studio/tasks/BASE.md#stu-4fc0faa0) | Done | Erledigt |
| STU | [Folder/Thumbnails & Nysa-3](studio/tasks/BASE.md#stu-532248e4) | Done | Erledigt |
| STU | [Grip-Editing & Mesh-Kollision im Engine-main](studio/tasks/BASE.md#stu-48e39820) | Done | Erledigt |
| STU | [Große Skybox & Highlight-Regler](studio/tasks/BASE.md#stu-dd3ad1ae) | Done | Erledigt |
| STU | [Native fünf-Workspace-Shell](studio/tasks/BASE.md#stu-c6f9a20e) | Done | Erledigt |
| STU | [Surface-Texturen und Preview-Shading](studio/tasks/BASE.md#stu-b5a7e6cd) | Done | Erledigt |

## Stufe 2

| Bereich | Paket | Einordnung | Status |
| --- | --- | --- | --- |
| ENG | [ANM-04 · ANM-P02a · Interruptible Crossfade vom aktuellen Pose-Zustand entwickeln](engine/tasks/ANM.md#eng-23d9f9cf) | P0 | Offen |
| ENG | [AST-00 · CPU-Import-, Cooker- und Asset-Baseline erfassen](engine/tasks/AST.md#eng-a0cc50c6) | P0 | Offen |
| ENG | [AUD-01 · AUD-P03a · Bestehenden SDL-Voice-Pfad gegen falsche Idle-Erkennung und harte Preemption absichern](engine/tasks/AUD.md#eng-e14bd59e) | P0 | Offen |
| ENG | [AUD-01 · AUD-P04a · Device Failure und sicheren SDL-Startup-/Shutdown-Vertrag härten](engine/tasks/AUD.md#eng-6fe64d77) | P0 | Offen |
| ENG | [CORE-01 · CORE-P02a · World-übergreifende Entity-Referenzen und World Epoch absichern](engine/tasks/CORE.md#eng-a709d97f) | P0 | Offen |
| ENG | [CORE-01 · CORE-P03a · Allgemeines readTextFile gegen Seek-/Größen-/Short-Read-Fehler härten](engine/tasks/CORE.md#eng-984fca49) | P0 | Offen |
| ENG | [CORE-01 · CORE-P04a · Fixed-Step-Konfiguration und Clock-Eingaben endlich und begrenzt validieren](engine/tasks/CORE.md#eng-a4d78ba3) | P0 | Offen |
| ENG | [MOV-07 · MOV-P06 · SDL Gamepad Lifecycle, Mapping und Focus-Recovery härten](engine/tasks/MOV.md#eng-ca282dd4) | P0 | Offen |
| ENG | [NET-01 · NET-P02a · Command Sequence, Target Tick und Deadline-Vertrag](engine/tasks/NET.md#eng-412261b0) | P0 | Offen |
| ENG | [NET-02 · Datagram-Socket Status, Payload Budget und begrenzte Receive-Batches härten](engine/tasks/NET.md#eng-6ee955f2) | P0 | Offen |
| ENG | [Nysa Benchmark-Baseline erfassen](engine/tasks/BASE.md#eng-e0ef80a2) | P0 | Offen |
| ENG | [SRV-00 · SRV-P01a · Deadline-, Tick- und Clock-Telemetrie definieren](engine/tasks/SRV.md#eng-5bb76e9b) | P0 | Offen |
| ENG | [B3 Presentation / Targets: Resize-Lifetime-Gate](engine/tasks/BASE.md#eng-b7f1b167) | P1 | Offen |
| ENG | [CORE-04 · CORE-P07b · CPU Memory Domains und Tracking Resource als gemeinsame Basis etablieren](engine/tasks/CORE.md#eng-68e98823) | P1 | Offen |
| ENG | [KCC/Jolt/Sandbox-Regression prüfen](engine/tasks/BASE.md#eng-bfb8e6c0) | P1 | Offen |
| ENG | [SRV-05 · SRV-P05a · Engine Target-Abhängigkeiten und Server-only Build-Grenzen schneiden](engine/tasks/SRV.md#eng-3e317ec3) | P1 | Offen |
| ENG | [Scene-Node-/Matrix-Extraktion planen und testen](engine/tasks/BASE.md#eng-4947baab) | P1 | Offen |
| NEM | [Native Observer-Landung belegen](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/BASE.md#nem-0e21a7a3) | Draft #129 | In Arbeit |
| NEM | [First-Person Wallrun-Kontakt prüfen](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/BASE.md#nem-d018da23) | Draft #130 | In Arbeit |
| NEM | [ANM-01 · ANM-P01e · SamplePending-Lifecycle und Remote Failure Recovery korrigieren](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/ANM.md#nem-6711b053) | P0 | Offen |
| NEM | [CORE-00 · CORE-P01b · Tatsächliche ECS-/Application-Consumer und Pointer-Lifetimes inventarisieren](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/CORE.md#nem-b4288c36) | P0 | Offen |
| NEM | [Reproduzierbaren vollständigen Match-Test erstellen/prüfen](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/BASE.md#nem-7893fa02) | P0 | Offen |
| NEM | [FP26 und Weapon-Sockets im Spiel reviewen](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/BASE.md#nem-c9666f3f) | P1 | Offen |
| NEM | [Movement-Lab: Mantle, Slide, Rampen und Kamera](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/BASE.md#nem-f70610b7) | P1 | Offen |
| NEM | [Nysa-3 Authoring-Roundtrip am Consumer prüfen](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/BASE.md#nem-49af50ae) | P1 | Offen |
| STU | [Trennwand-Modellierung als Slice](studio/tasks/BASE.md#stu-a8d765bf) | Entscheidung | Offen |
| STU | [#128 Grip-Offsets am Kandidaten prüfen](studio/tasks/BASE.md#stu-d356f998) | P0 | Offen |
| STU | [#128 Mesh-Box-Kollision am Kandidaten prüfen](studio/tasks/BASE.md#stu-a7d8fd76) | P0 | Offen |
| STU | [Native Owner-/HiDPI-Abnahme durchführen](studio/tasks/BASE.md#stu-01348655) | P0 | Offen |
| STU | [STU-01 · STU-P02a · Projektweiten Dirty State für Map, Grip und weitere Dokumente absichern](studio/tasks/STU.md#stu-5174cdbe) | P0 | Offen |
| STU | [STU-01 · STU-P03a · Input Queue Overflow und Gesture Recovery sicher behandeln](studio/tasks/STU.md#stu-7ed621df) | P0 | Offen |
| STU | [Content Browser: Portal Drag/Cancel/Undo abnehmen](studio/tasks/BASE.md#stu-61ae9cc1) | P1 | Offen |
| STU | [PNG/JPEG, Tiling, Shading und Skybox regressionsprüfen](studio/tasks/BASE.md#stu-689f6bb0) | P1 | Offen |

## Stufe 3

| Bereich | Paket | Einordnung | Status |
| --- | --- | --- | --- |
| ENG | [AST-01 · AST-P01 · Node-Normalen und Transformketten korrigieren](engine/tasks/AST.md#eng-b5676c68) | P0 | Offen |
| ENG | [AST-03 · GUID, Revision und atomare Registry-Mounts einführen](engine/tasks/AST.md#eng-73a3d481) | P0 | Offen |
| ENG | [CORE-01 · CORE-P02b · Entity Generation Wrap, Slot-Kapazität und Retirement definieren](engine/tasks/CORE.md#eng-acc3677a) | P0 | Offen |
| ENG | [CORE-01 · CORE-P03b · JSON-Grammatik, Unicode, Limits und numerische Konvertierung absichern](engine/tasks/CORE.md#eng-5335fc4a) | P0 | Offen |
| ENG | [CORE-07 · CORE-P04b · Tick-/Presentation-Kontexte und Client-Phasen kompatibel trennen](engine/tasks/CORE.md#eng-9a59dc87) | P0 | Offen |
| ENG | [CORE-07 · CORE-P04c · Threadsicheren Application Stop und exception-safe Lifecycle sicherstellen](engine/tasks/CORE.md#eng-0f5666b1) | P0 | Offen |
| ENG | [MOV-07 · Versionierte Input Action Assets, Modifier, Trigger und Context Stack entwickeln](engine/tasks/MOV.md#eng-24f98d81) | P0 | Offen |
| ENG | [NET-02 · Schmales Transport Interface mit Local/InMemory/Test Backends](engine/tasks/NET.md#eng-168fbc87) | P0 | Offen |
| ENG | [NET-03 · Versionierte Codec-/Parser-Validierung und Paketgrenzen vereinheitlichen](engine/tasks/NET.md#eng-02b6bcb8) | P0 | Offen |
| ENG | [PHY-00 · Query- und Tick-Kosten im echten KCC/6v6 messen](engine/tasks/PHY.md#eng-16e1c113) | P0 | Offen |
| ENG | [PHY-01 · PHY-P01a · Contact Keys, Manifold-Dedup und Sortierung härten](engine/tasks/PHY.md#eng-830fc422) | P0 | Offen |
| ENG | [PHY-01 · PHY-P01b · Collision-Toleranzen, TOI und begrenzte Recovery validieren](engine/tasks/PHY.md#eng-fac0bbd3) | P0 | Offen |
| ENG | [RND-01 · Device-Feature- und Queue-Negotiation modernisieren](engine/tasks/RND.md#eng-cdd8133d) | P0 | Offen |
| ENG | [SRV-02 · SRV-P02c · Absoluten Fixed-Tick Scheduler mit bounded Catch-up entwickeln](engine/tasks/SRV.md#eng-8755321e) | P0 | Offen |
| ENG | [WLD-00 · WLD-P01a · World-Verträge und Map-Inventar als reproduzierbare Baseline erfassen](engine/tasks/WLD.md#eng-5f82c907) | P0 | Offen |
| ENG | [B4 GPU-Ressourcen & Residency messen](engine/tasks/BASE.md#eng-3b345e40) | P1 | Offen |
| ENG | [CORE-08 · CORE-P03d · File Change Tracker mit Subscription Ownership und bounded Polling härten](engine/tasks/CORE.md#eng-26824f5a) | P1 | Offen |
| ENG | [LOD und Culling visuell/performancebezogen abnehmen](engine/tasks/BASE.md#eng-be0c88b2) | P1 | Offen |
| ENG | [PBR-/Licht-/Schatten-Vergleich erstellen](engine/tasks/BASE.md#eng-b8045f6e) | P1 | Offen |
| HQ | [#128-Kandidat gegen Game und Studio validieren](INTEGRATION.md#hq-d697e9b8) | P0 | Offen |
| NEM | [Facility mit zwei echten Clients manuell abnehmen](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/BASE.md#nem-e09692a3) | P0 | Offen |
| NEM | [MOV-00 · MOV-P01 · Movement-/Input-/Camera-Baseline mit echten Tick-Traces erfassen](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/MOV.md#nem-82340e6a) | P0 | Offen |
| NEM | [NET-00 · NET-P01 · Historische 6v6-Baseline mit heutiger Revision wiederholen](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/NET.md#nem-801e51af) | P0 | Offen |
| NEM | [HUD & Match-Replikation vergleichen](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/BASE.md#nem-bf5967c0) | P1 | Offen |
| STU | [Owner-Asset-Browser-Lücken priorisieren](studio/tasks/BASE.md#stu-a5299a80) | Entscheidung | Offen |
| STU | [Starter-Katalog & Rechte-Inventar](studio/tasks/BASE.md#stu-93cf8dda) | Entscheidung | Offen |
| STU | [STU-01 · STU-P02b · Native Dialog Requests und Cancellation an Document-Lifetime binden](studio/tasks/STU.md#stu-14473a58) | P0 | Offen |
| STU | [Fünf weitere Referenz-Views spezifizieren](studio/tasks/BASE.md#stu-98b9333c) | P2 | Offen |

## Stufe 4

| Bereich | Paket | Einordnung | Status |
| --- | --- | --- | --- |
| ENG | [Owner-Idee LOD/Culling weiter schneiden](engine/tasks/BASE.md#eng-5dbac5ee) | Entscheidung | Offen |
| ENG | [Owner-Idee Render Pipeline weiter schneiden](engine/tasks/BASE.md#eng-783b4fca) | Entscheidung | Offen |
| ENG | [AST-03 · AST-P04 · Typisierten Dependency Resolver und Load Plans entwickeln](engine/tasks/AST.md#eng-269226ed) | P0 | Offen |
| ENG | [CORE-01 · CORE-P02c · Nicht mutierende Component Reads und Store-Registrierung trennen](engine/tasks/CORE.md#eng-9b6966c2) | P0 | Offen |
| ENG | [CORE-08 · CORE-P03c · Typisierte Config Documents mit kollisionsfreier Legacy-Path-Fassade entwickeln](engine/tasks/CORE.md#eng-f11a56a6) | P0 | Offen |
| ENG | [MOV-08 · MOV-P02c · Pre-Simulation-Input-Phase und Catch-up-Timing-Vertrag integrieren](engine/tasks/MOV.md#eng-eef2b91b) | P0 | Offen |
| ENG | [NET-03 · Message Delivery Classes und getrennte ACK-Ebenen schneiden](engine/tasks/NET.md#eng-6dc80feb) | P0 | Offen |
| ENG | [NET-04 · NET-P04a · Monotone Network Clock und RTT/Jitter-Schätzung entwickeln](engine/tasks/NET.md#eng-1b3ccc99) | P0 | Offen |
| ENG | [PHY-01 · PHY-P02b · Gemeinsame Stance- und Stand-up-Clearance implementieren](engine/tasks/PHY.md#eng-75b2a527) | P0 | Offen |
| ENG | [SRV-01 · SRV-P02b · Generische Dedicated Runtime mit Simulation Delegate entwickeln](engine/tasks/SRV.md#eng-ecf5761f) | P0 | Offen |
| ENG | [WLD-01 · WLD-P02a · World-Schema- und Consumer-Capabilities explizit verhandeln](engine/tasks/WLD.md#eng-8a00365f) | P0 | Offen |
| ENG | [AST-03 · Provenance-/Lizenz-Policy und Asset-Review-Vertrag entwerfen](engine/tasks/AST.md#eng-a2aaf172) | P1 | Offen |
| ENG | [CORE-04 · CORE-P07a · Gemeinsame Handle-, Borrow-, Lease- und Retirement-Konventionen definieren](engine/tasks/CORE.md#eng-18ba151c) | P1 | Offen |
| ENG | [MOV-07 · Radiale Deadzones, Response Curves und tickrate-unabhängigen Stick Look einführen](engine/tasks/MOV.md#eng-b6ebd5dd) | P1 | Offen |
| ENG | [NET-02 · NET-P05 · GameNetworkingSockets optional als Production-Kandidat evaluieren](engine/tasks/NET.md#eng-26b6f83e) | P1 | Offen |
| ENG | [NET-08 · Bit Reader/Writer, Varints und kanonische Quantisierungs-API](engine/tasks/NET.md#eng-1a70a73e) | P1 | Offen |
| ENG | [B5/B6 Pass- und Frame-Orchestrierung schneiden](engine/tasks/BASE.md#eng-0b67fe15) | P2 | Offen |
| HQ | [Produktionspin nach Freigabe migrieren](INTEGRATION.md#hq-b7530974) | P0 | Offen |
| NEM | [GPL-00 · GPL-P01a · Gemeinsame Gameplay-Baseline für Training, Private Match und Host erfassen](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/GPL.md#nem-50be4ffe) | P0 | Offen |
| NEM | [MOV-01 · MOV-P03a · Speed Cap vor Displacement und Dash-Facing absichern](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/MOV.md#nem-9036edb2) | P0 | Offen |
| NEM | [MOV-01 · MOV-P03b · Lokale Eingaben vor World-Rotation normalisieren](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/MOV.md#nem-eecea75a) | P0 | Offen |
| NEM | [MOV-02 · MOV-P08a · MovementSystem mechanisch in Locomotion-/Ability-Module teilen](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/MOV.md#nem-16558050) | P0 | Offen |
| NEM | [NET-11 · NET-P10a · Bestehenden UDP-Impairment-Relay für reproduzierbare Profile ausbauen](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/NET.md#nem-ef396702) | P0 | Offen |
| NEM | [PHY-01 · PHY-P02a · dt und Support-Informationen durch Facility/Greybox reichen](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/PHY.md#nem-5cb2cd1d) | P0 | Offen |
| NEM | [SRV-00 · SRV-P01b · Server-Ressourcenbaseline und System-Slices erfassen](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/SRV.md#nem-9b86fe40) | P0 | Offen |
| NEM | [WLD-01 · WLD-P03a · Prototype- und Match-Textreader mit kumulierten Budgets härten](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/WLD.md#nem-52a093a3) | P0 | Offen |
| NEM | [6v6 und weitere Modi entscheiden](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/BASE.md#nem-41c6f3f3) | P2 | Offen |
| NEM | [Match-Gate auf Nysa / Helion übertragen](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/BASE.md#nem-78b178e8) | P2 | Offen |
| STU | [STU-00 · STU-P01a · Studio Baseline und echte Editor-Workloads erfassen](studio/tasks/STU.md#stu-0e6eb00f) | P0 | Offen |
| STU | [STU-01 · STU-P02c · Expliziten Stop-/Detach- und Exit-Vertrag für externe Playtests entwickeln](studio/tasks/STU.md#stu-805d50cc) | P0 | Offen |

## Stufe 5

| Bereich | Paket | Einordnung | Status |
| --- | --- | --- | --- |
| ENG | [AST-01 · AST-P02a · Checked Accessors und bounded File Reads](engine/tasks/AST.md#eng-e7594006) | P0 | Offen |
| ENG | [CORE-01 · CORE-P02d · Transaktionalen Entity Builder und Component-Lifetime-Contract entwickeln](engine/tasks/CORE.md#eng-d22f47f0) | P0 | Offen |
| ENG | [CORE-08 · CORE-P03e · ConfigRegistry Last Known Good und transaktionale Publication einführen](engine/tasks/CORE.md#eng-98b3b884) | P0 | Offen |
| ENG | [NET-04 · Fractional Simulation Time und gemeinsame Presentation-/Command-Zeitreferenzen](engine/tasks/NET.md#eng-f8cab6ad) | P0 | Offen |
| ENG | [PHY-01 · Relative Sweeps auch bei stationären Charakteren absichern](engine/tasks/PHY.md#eng-406004c8) | P0 | Offen |
| ENG | [RND-01 · GPU-Allokation, Speicherbudget und Retirement vereinheitlichen](engine/tasks/RND.md#eng-7a184f4b) | P0 | Offen |
| ENG | [CORE-02 · CORE-P05a · Hash Map, EnTT und Flecs unter identischem ECS-Workload vergleichen](engine/tasks/CORE.md#eng-9528e75b) | P1 | Offen |
| ENG | [CORE-04 · CORE-P07c · Bounded Tick-/Frame-/Worker Scratch und Pool-/Page-Verträge implementieren](engine/tasks/CORE.md#eng-d4d6f9a2) | P1 | Offen |
| ENG | [CORE-05 · CORE-P08a · Gemeinsame Job-Fassade und enkiTS-/Taskflow-Pilot benchmarken](engine/tasks/CORE.md#eng-1832aa39) | P1 | Offen |
| ENG | [NET-03 · Geschützte Session-, Connection- und Epoch-Verträge integrieren](engine/tasks/NET.md#eng-19ca9db9) | P1 | Offen |
| ENG | [NET-08 · Connection Quality, Send Pacing und adaptive Snapshot Budgets](engine/tasks/NET.md#eng-c46aafb8) | P1 | Offen |
| NEM | [AUD-00 · AUD-P01b · Lokale und Match-Audio-Cues und Replay-Differenzen inventarisieren](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/AUD.md#nem-d40a32e9) | P0 | Offen |
| NEM | [CORE-07 · CORE-P04e · Nemisis Application-Consumer auf gemeinsame Phasen und sichere Stop-Verträge migrieren](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/CORE.md#nem-a854eb3a) | P0 | Offen |
| NEM | [GPL-01 · GPL-P02a · Gameplay-Definitionen vor Registry-Mutation vollständig validieren](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/GPL.md#nem-b942ecc2) | P0 | Offen |
| NEM | [GPL-01 · GPL-P03a · Health-/Damage-Domäne und gültige Life-State-Übergänge absichern](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/GPL.md#nem-2b805997) | P0 | Offen |
| NEM | [GPL-01 · GPL-P04a · Gültige Nullwerte im virtuellen Action-State ausdrücklich repräsentieren](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/GPL.md#nem-8b6b3ff9) | P0 | Offen |
| NEM | [SRV-01 · SRV-P03a · HostedRound mechanisch in Runtime-, Match- und Transport-Verantwortungen schneiden](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/SRV.md#nem-d028d569) | P0 | Offen |
| STU | [STU-00 · STU-P01b · SDL-/X11-Startup-Abbruch des nativen Construction-Gates diagnostizieren](studio/tasks/STU.md#stu-a1b082a7) | P0 | Offen |
| STU | [STU-00 · STU-P01c · Studio Capability- und Revisions-Preflight vor Authoring ergänzen](studio/tasks/STU.md#stu-1d0b022a) | P0 | Offen |

## Stufe 6

| Bereich | Paket | Einordnung | Status |
| --- | --- | --- | --- |
| ENG | [AST-01 · AST-P02b · Gemeinsame sichere Source- und URI-Auflösung](engine/tasks/AST.md#eng-8a0b275c) | P0 | Offen |
| ENG | [AST-01 · glTF Capability-Matrix und unterstützte Datenpfade definieren](engine/tasks/AST.md#eng-3d81b39d) | P0 | Offen |
| ENG | [RND-02 · Mesh- und Textur-Uploads asynchron batchen](engine/tasks/RND.md#eng-484037e2) | P0 | Offen |
| ENG | [CORE-02 · CORE-P05b · Gewähltes ECS-Backend über stabile World-Fassade und Storage Policies anbinden](engine/tasks/CORE.md#eng-634562d8) | P1 | Offen |
| ENG | [CORE-05 · CORE-P08b · Job Dependencies, Scope, Cancellation und Completion sicher ausführen](engine/tasks/CORE.md#eng-a02c2206) | P1 | Offen |
| ENG | [CORE-08 · CORE-P09a · Stabile Component Schema IDs und Property Reflection Registry entwickeln](engine/tasks/CORE.md#eng-52df5ff5) | P1 | Offen |
| ENG | [NET-06 · NET-P06a · Mehrsample-Playback, Jitter Buffer und bounded Extrapolation](engine/tasks/NET.md#eng-016527ce) | P1 | Offen |
| ENG | [RND-03 · Persistente Render Scene und GPU Instance Storage einführen](engine/tasks/RND.md#eng-c4827120) | P1 | Offen |
| ENG | [RND-04 · Lineares HDR und gemeinsame PBR-Materialverträge schaffen](engine/tasks/RND.md#eng-751ff853) | P1 | Offen |
| ENG | [STU-03 · STU-P03g · UI Texture Handles und Draw-Packet-Budgets für echte Preview-Ressourcen erweitern](engine/tasks/STU.md#eng-ed2e9def) | P1 | Offen |
| NEM | [CORE-11 · CORE-P03f · Nemisis Config-/glTF-Consumer-Parität und Fehler-Recovery abnehmen](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/CORE.md#nem-bbf1b9c3) | P0 | Offen |
| NEM | [GPL-01 · GPL-P02c · Attachment-Slots und Host-Kompatibilität lückenlos prüfen](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/GPL.md#nem-c4cc6e7c) | P0 | Offen |
| NEM | [GPL-01 · GPL-P03b · Explizite Life-State-Action-Permissions im lokalen und Match-Pfad prüfen](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/GPL.md#nem-89f38850) | P0 | Offen |
| STU | [Launcher, Focus und Workspace-Wechsel regressionsprüfen](studio/tasks/BASE.md#stu-fbce8b99) | P1 | Offen |

## Stufe 7

| Bereich | Paket | Einordnung | Status |
| --- | --- | --- | --- |
| ENG | [AST-02 · Formatneutrale Mesh-, Scene- und Resource-Verträge schneiden](engine/tasks/AST.md#eng-c4143a49) | P0 | Offen |
| ENG | [AST-01 · FBX-/Blender-Cooking-Profile schrittweise erweitern](engine/tasks/AST.md#eng-e00bd578) | P1 | Offen |
| ENG | [CORE-03 · CORE-P05c · Typisierte ECS Queries, Read-/Write-Views und Filter implementieren](engine/tasks/CORE.md#eng-c5d59d76) | P1 | Offen |
| ENG | [CORE-05 · CORE-P08c · Critical/Background/IO-Lanes und Thread-Affinity trennen](engine/tasks/CORE.md#eng-b9b59ae3) | P1 | Offen |
| ENG | [CORE-07 · CORE-P04d · Runtime Service Registry und Startup-/Shutdown-Dependencies organisieren](engine/tasks/CORE.md#eng-c076a1cd) | P1 | Offen |
| ENG | [CORE-09 · CORE-P10a · Core-/ECS-Buildgrenzen und öffentliche Backend-Fassade vorbereiten](engine/tasks/CORE.md#eng-6a0def20) | P1 | Offen |
| ENG | [CORE-10 · CORE-P10b · Gemeinsame Trace-/Metrics-API und CPU Critical Path messen](engine/tasks/CORE.md#eng-1fb8628e) | P1 | Offen |
| ENG | [NET-07 · Network Entity-/Component-Registry und versionierte Owner-/Remote-Schemas](engine/tasks/NET.md#eng-eeca9008) | P1 | Offen |
| ENG | [RND-03 · GPU Frustum Culling und Multi-Draw Indirect umsetzen](engine/tasks/RND.md#eng-68c327bc) | P1 | Offen |
| ENG | [RND-04 · Clustered Forward+ und lokale Lichtquellen entwickeln](engine/tasks/RND.md#eng-6e6d0d64) | P1 | Offen |
| ENG | [RND-05 · Motion Vectors, AA und Upscaling-Vertrag implementieren](engine/tasks/RND.md#eng-93094eac) | P1 | Offen |
| ENG | [STU-03 · STU-P04a · Vulkan UI-Texturen an gemeinsamen RND Upload Scheduler anbinden](engine/tasks/STU.md#eng-aab411d4) | P1 | Offen |
| NEM | [RND-08 · Nemisis-Render-Consumer schrittweise auf Engine-Verträge umstellen](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/RND.md#nem-c7c82d17) | P1 | Offen |

## Stufe 8

| Bereich | Paket | Einordnung | Status |
| --- | --- | --- | --- |
| ENG | [ANM-01 · ANM-P01b · Skinning Transformräume und Normal-/Tangent-Vertrag absichern](engine/tasks/ANM.md#eng-6e9c8ae3) | P0 | Offen |
| ENG | [AST-02 · AST-P03 · Shared Geometry ohne Material-/Tiling-Kopien](engine/tasks/AST.md#eng-aff4cbc1) | P0 | Offen |
| ENG | [AST-04 · Bestehende Cooker in versionierte Rezepte und Build Graph integrieren](engine/tasks/AST.md#eng-d5bcdb3e) | P0 | Offen |
| ENG | [AST-06 · Bounded VFS und asynchrones Range-Read-Interface entwickeln](engine/tasks/AST.md#eng-6abdf634) | P0 | Offen |
| ENG | [AST-07 · Typisierte Asset Handles, Revisionen und CPU-Leases entwickeln](engine/tasks/AST.md#eng-dd651d0b) | P0 | Offen |
| ENG | [AUD-02 · AUD-P03b · SDL-Referenz und miniaudio-Backend-Piloten vergleichen](engine/tasks/AUD.md#eng-db361d92) | P0 | Offen |
| ENG | [WLD-01 · WLD-P02b · Playable-, Collision-, Render- und Recovery-Bounds trennen](engine/tasks/WLD.md#eng-835a8343) | P0 | Offen |
| ENG | [AST-05 · Collision-/Surface-Cook-Vertrag für Render, Physics und Server](engine/tasks/AST.md#eng-24e48618) | P1 | Offen |
| ENG | [CORE-03 · CORE-P06a · Component Change Tracking und Mutation Epoch einführen](engine/tasks/CORE.md#eng-c5e6f6d6) | P1 | Offen |
| ENG | [CORE-05 · CORE-P08e · Sky- und Capture-Worker an Core-Lifetime und Lane-Verträge anbinden](engine/tasks/CORE.md#eng-447ceef4) | P1 | Offen |
| ENG | [NET-07 · NET-P08a · Acknowledged Baseline Lifecycle und Keyframe Recovery](engine/tasks/NET.md#eng-bbc1c849) | P1 | Offen |
| ENG | [RND-05 · Frame Pacing, Dynamic Resolution und Postprocessing härten](engine/tasks/RND.md#eng-055604f3) | P1 | Offen |
| ENG | [RND-06 · GPU Particles, Decals und Transparenzpfade entwickeln](engine/tasks/RND.md#eng-3397328e) | P1 | Offen |
| ENG | [STU-04 · STU-P04b · Backendneutrale Offscreen Preview Render Targets als RND-Consumer bereitstellen](engine/tasks/STU.md#eng-04ea9a16) | P1 | Offen |
| NEM | [CORE-05 · CORE-P08d · Bestehenden Asset-jthread als gemeinsamen Job-/IO-Consumer pilotieren](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/CORE.md#nem-494bd76f) | P1 | Offen |
| NEM | [STU-09 · STU-P08d · Einen realen Nemisis-Screen über vorhandenen RmlUi-Consumer migrieren](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/STU.md#nem-e9266f5d) | P1 | Offen |
| STU | [STU-02 · STU-P02d · EditorApplication in Lifecycle und spezialisierte Services extrahieren](studio/tasks/STU.md#stu-eacf4150) | P1 | Offen |

## Stufe 9

| Bereich | Paket | Einordnung | Status |
| --- | --- | --- | --- |
| ENG | [AST-04 · Lokalen Derived Data Cache mit inkrementeller Invalidierung entwickeln](engine/tasks/AST.md#eng-f0e79a9a) | P0 | Offen |
| ENG | [AST-05 · Geometry Cooker: LOD, Vertex Packing und Baking-Verträge ausbauen](engine/tasks/AST.md#eng-06a81c27) | P0 | Offen |
| ENG | [AST-05 · Semantische Texture-Cook-Profile und Mips vorbereiten](engine/tasks/AST.md#eng-3e6b0872) | P0 | Offen |
| ENG | [PHY-02 · Collider Store, generative Handles und World-Revisionsverträge entwickeln](engine/tasks/PHY.md#eng-7e494cde) | P0 | Offen |
| ENG | [AST-05 · Skeleton-/Animation-Assets separat cooken und Kompression prüfen](engine/tasks/AST.md#eng-5060b20d) | P1 | Offen |
| ENG | [CORE-03 · CORE-P06b · Bounded Entity Command Buffers und deterministischen Structural Commit entwickeln](engine/tasks/CORE.md#eng-c6e89418) | P1 | Offen |
| ENG | [NET-07 · NET-P08b · Field-level Deltas, Packetization und bounded Snapshot Buffers](engine/tasks/NET.md#eng-1060967d) | P1 | Offen |
| NEM | [WLD-01 · WLD-P03b · Lore-Cooker von authored Working Copies und Publish-Pfaden entkoppeln](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/WLD.md#nem-51d9a9a3) | P0 | Offen |

## Stufe 10

| Bereich | Paket | Einordnung | Status |
| --- | --- | --- | --- |
| ENG | [ANM-00 · ANM-P04a · Animation Asset-, Pose- und Backend-Baseline erfassen](engine/tasks/ANM.md#eng-7bd2cb4b) | P0 | Offen |
| ENG | [ANM-01 · ANM-P01c · Cubic-Spline-Treue und segmentbezogene Clip Validation herstellen](engine/tasks/ANM.md#eng-34915099) | P0 | Offen |
| ENG | [ANM-02 · ANM-P03a · Versioniertes Skeleton-/RigDefinition-Schema und semantische IDs definieren](engine/tasks/ANM.md#eng-baeefb6c) | P0 | Offen |
| ENG | [PHY-03 · Gemeinsame Ray-/Shape-/Overlap-Query-API mit Filter und Fehlerstatus schneiden](engine/tasks/PHY.md#eng-d7a18692) | P0 | Offen |
| ENG | [RND-02 · Runtime-Chunks und komprimierte Texturen pilotieren](engine/tasks/RND.md#eng-9c01f91b) | P0 | Offen |
| ENG | [AST-05 · Material-/Shader-Asset-Cook und Surface-Type-Referenzen definieren](engine/tasks/AST.md#eng-89dd22b8) | P1 | Offen |
| ENG | [CORE-03 · CORE-P06c · World-lokale Entity-Hierarchie und Dirty Transform Evaluation schneiden](engine/tasks/CORE.md#eng-33dd1ef3) | P1 | Offen |
| ENG | [CORE-06 · CORE-P06d · System Registry und typisierte Component-/Resource-Access-Descriptors entwickeln](engine/tasks/CORE.md#eng-fe0f3a8f) | P1 | Offen |
| ENG | [CORE-06 · CORE-P06f · Generische bounded Command-/Event-/Snapshot-Übergabe definieren](engine/tasks/CORE.md#eng-b695ac21) | P1 | Offen |
| ENG | [CORE-08 · CORE-P09b · Versionierte Component Serialization und Schema Migration bereitstellen](engine/tasks/CORE.md#eng-e473ac1b) | P1 | Offen |
| ENG | [PHY-06 · PHY-P06 · RigidBodyWorld in private Jolt-Module aufteilen](engine/tasks/PHY.md#eng-55df9e9e) | P1 | Offen |
| NEM | [WLD-02 · WLD-P03c · Persistente Nysa-Record-IDs und Promotion-Referenzen absichern](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/WLD.md#nem-d2ab168c) | P0 | Offen |

## Stufe 11

| Bereich | Paket | Einordnung | Status |
| --- | --- | --- | --- |
| ENG | [ANM-06 · ANM-P06a · Generischen Limb-/Aim-Constraint-Vertrag auf bestehender IK aufbauen](engine/tasks/ANM.md#eng-78637942) | P0 | Offen |
| ENG | [AST-06 · Versionierte Asset-Packages und Client-/Server-Closure pilotieren](engine/tasks/AST.md#eng-adb82a30) | P0 | Offen |
| ENG | [PHY-03 · PHY-P03 · Kanonische statische Query-Geometrie für Movement und virtuelle Trefferprüfungen](engine/tasks/PHY.md#eng-52135e30) | P0 | Offen |
| ENG | [PHY-03 · PHY-P04 · Static BVH vs. Jolt Broadphase an Legacy-KCC benchmarken](engine/tasks/PHY.md#eng-4b08e4b2) | P0 | Offen |
| ENG | [PHY-06 · PHY-P07 · Dirty Static Sync, Native Shape Sharing und Batch Insert](engine/tasks/PHY.md#eng-8c05be0c) | P0 | Offen |
| ENG | [PHY-07 · Collision Channels und symmetrische Pair-/Query-Filter vereinheitlichen](engine/tasks/PHY.md#eng-60dca437) | P0 | Offen |
| ENG | [RND-02 · Asset-Streamer mit I/O, Decode und Residency verbinden](engine/tasks/RND.md#eng-94def849) | P0 | Offen |
| ENG | [ANM-02 · ANM-P03b · Pose Hierarchy von Deformation Palette und Skin Mapping trennen](engine/tasks/ANM.md#eng-80253252) | P1 | Offen |
| ENG | [ANM-10 · ANM-P10c · Offline Retargeting Map und Reference-Pose-Transfer entwickeln](engine/tasks/ANM.md#eng-b52d4ecf) | P1 | Offen |
| ENG | [CORE-06 · CORE-P06e · System Graph Execution, Parallel Batches und deterministischen Publish-Vertrag implementieren](engine/tasks/CORE.md#eng-9f23abff) | P1 | Offen |
| ENG | [CORE-10 · CORE-P10c · Strukturierte Logs, Error-Kategorien und bounded Sinks entwickeln](engine/tasks/CORE.md#eng-40169011) | P1 | Offen |
| ENG | [PHY-06 · Convex-, Compound-, Static-Mesh- und Heightfield-Shapes über Jolt anbinden](engine/tasks/PHY.md#eng-a57e9fcc) | P1 | Offen |
| ENG | [RND-03 · Hi-Z Occlusion und fehlerbasierte LODs erweitern](engine/tasks/RND.md#eng-60779bce) | P1 | Offen |
| ENG | [RND-04 · Baked GI, diffuse Probes und lokale Reflections integrieren](engine/tasks/RND.md#eng-b302726c) | P1 | Offen |
| ENG | [WLD-02 · WLD-P04a · Versioniertes World Source Model und stabile Object-Indizes definieren](engine/tasks/WLD.md#eng-8a659687) | P1 | Offen |
| NEM | [ANM-00 · ANM-P01a · First-/Third-Person Asset- und Contact-Baseline sichern](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/ANM.md#nem-3facc224) | P0 | Offen |
| NEM | [ANM-02 · ANM-P03c · A1- und Project-Rig-spezifische Daten in Rig Profiles migrieren](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/ANM.md#nem-d7abcfcd) | P0 | Offen |
| NEM | [CORE-11 · CORE-P02e · Lokalen Player-/Camera-ECS-Consumer und Match-Spiegel auf sichere Core-Verträge migrieren](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/CORE.md#nem-d25ee22c) | P0 | Offen |
| NEM | [WLD-01 · WLD-P02d · Lokalen Playtest als abgestufte World-Validation organisieren](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/WLD.md#nem-5194d91a) | P0 | Offen |
| STU | [WLD-10 · WLD-P03d · Byte-bounded Editor History, sichere Source Revision und Recovery ergänzen](studio/tasks/WLD.md#stu-1b36d65b) | P0 | Offen |
| STU | [STU-02 · STU-P02e · Gemeinsamen EditorDocumentManager und stabile Document-Identitäten bereitstellen](studio/tasks/STU.md#stu-dc5f94ce) | P1 | Offen |

## Stufe 12

| Bereich | Paket | Einordnung | Status |
| --- | --- | --- | --- |
| ENG | [PHY-04 · PHY-P05 · Legacy vs. Hybrid vs. CharacterVirtual per Replay vergleichen](engine/tasks/PHY.md#eng-d74e4a04) | P0 | Offen |
| ENG | [PHY-07 · PHY-P08 · Swept Trigger, Occupancy und kritische Event-Pfade entwickeln](engine/tasks/PHY.md#eng-efb07906) | P0 | Offen |
| ENG | [RND-02 · Mip- und Geometry-Residency unter VRAM-Druck steuern](engine/tasks/RND.md#eng-c963a833) | P0 | Offen |
| ENG | [ANM-07 · ANM-P07a · GripProfile zu versioniertem Attachment-/Constraint-Asset erweitern](engine/tasks/ANM.md#eng-7f64a097) | P1 | Offen |
| ENG | [AST-07 · Transaktionalen Reimport und Hot Reload mit Revision Swap entwickeln](engine/tasks/AST.md#eng-b3510e93) | P1 | Offen |
| ENG | [AST-09 · Prefab-, World-Cell- und HLOD-Cook-Pilot vorbereiten](engine/tasks/AST.md#eng-ff12cd85) | P1 | Offen |
| ENG | [CORE-11 · CORE-P06g · Gemeinsame System Graph-/Snapshot-Verträge an Fachsystem-Ports pilotieren](engine/tasks/CORE.md#eng-5f640952) | P1 | Offen |
| ENG | [PHY-06 · Solver Profiles, Sleeping, CCD-Kosten und Body-Budgets festlegen](engine/tasks/PHY.md#eng-2d281f79) | P1 | Offen |
| ENG | [PHY-07 · Physics Material Registry und Surface Response aus AST anbinden](engine/tasks/PHY.md#eng-df81c9b9) | P1 | Offen |
| ENG | [PHY-10 · PHY-P10a · Cooked Collision Shapes laden und World/Server anbinden](engine/tasks/PHY.md#eng-f1fec137) | P1 | Offen |
| ENG | [RND-04 · Cascaded und lokale Shadows mit Budget ausbauen](engine/tasks/RND.md#eng-5c01aace) | P1 | Offen |
| ENG | [RND-05 · GTAO und SSR mit stabilen Fallbacks einbauen](engine/tasks/RND.md#eng-00e5893a) | P1 | Offen |
| ENG | [WLD-02 · WLD-P04b · Authored Hierarchies und Layer an CORE-Transformgraph anbinden](engine/tasks/WLD.md#eng-b38b9832) | P1 | Offen |
| ENG | [WLD-02 · WLD-P04c · World-Settings und per-Consumer Validation Profiles kompilieren](engine/tasks/WLD.md#eng-8aec5e1e) | P1 | Offen |
| ENG | [NET-08 · Replication Relevance, Priority Aging und Interest Management pilotieren](engine/tasks/NET.md#eng-7fb921dd) | P2 | Offen |
| NEM | [ANM-06 · ANM-P06b · Project-/A1-Hand-Constraints auf gemeinsamen Rig-Vertrag migrieren](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/ANM.md#nem-749096b0) | P0 | Offen |
| NEM | [AST-09 · AST-P06 · Game-Asset-Loading an gemeinsame Engine-Verträge migrieren](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/AST.md#nem-04d2ce63) | P0 | Offen |
| NEM | [PHY-09 · PHY-P03 Consumer · Range/Match auf gemeinsame World Queries migrieren](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/PHY.md#nem-f82fb27b) | P0 | Offen |
| NEM | [ANM-03 · ANM-P04d · Bestehende Character-Cooker an AST Animation-Cook-Vertrag anbinden](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/ANM.md#nem-2a4882e0) | P1 | Offen |
| STU | [CORE-10 · CORE-P10e · Memory Inspector, Job Timeline und System Graph in Diagnostics integrieren](studio/tasks/CORE.md#stu-5efcc7e3) | P1 | Offen |
| STU | [STU-02 · STU-P02f · Typisierte Editor Commands und generische Transaktionen entwickeln](studio/tasks/STU.md#stu-cbb189ab) | P1 | Offen |
| STU | [STU-03 · STU-P03b · Workspace Registry und gemeinsames Command Routing einführen](studio/tasks/STU.md#stu-8793b3d9) | P1 | Offen |
| STU | [STU-11 · STU-P10b · Versionierten Project Service und explizite Pfad-/Build-Kontexte entwickeln](studio/tasks/STU.md#stu-c55645ae) | P1 | Offen |
| STU | [RND-08 · Renderer-Diagnostik und Authoring in bestehende Studio-Views integrieren](studio/tasks/RND.md#stu-e064ae8e) | P2 | Offen |

## Stufe 13

| Bereich | Paket | Einordnung | Status |
| --- | --- | --- | --- |
| ENG | [CORE-12 · CORE-P01c · Core-/ECS-Contract, Benchmark, Sanitizer und SDK-Acceptance durchführen](engine/tasks/CORE.md#eng-ca416fc3) | P0 | Offen |
| ENG | [GPL-01 · GPL-P02b · Semantisch transaktionalen Gameplay-Reload an AST/Core anbinden](engine/tasks/GPL.md#eng-916b29a5) | P0 | Offen |
| ENG | [PHY-04 · Desired Motion / Resolved Collision als generischen Character-Vertrag schneiden](engine/tasks/PHY.md#eng-e8930e09) | P0 | Offen |
| ENG | [PHY-04 · Vollständige Capsule/Convex 3D Narrowphase und CCD integrieren](engine/tasks/PHY.md#eng-b35a6965) | P0 | Offen |
| ENG | [ANM-03 · ANM-P04b · Immutable AnimationAsset und per-Actor Sampling/Pose State implementieren](engine/tasks/ANM.md#eng-298a29e9) | P1 | Offen |
| ENG | [PHY-06 · Constraint Registry, Fixed/Hinge/Slider und Joint-Lifecycle pilotieren](engine/tasks/PHY.md#eng-8f09cbc1) | P1 | Offen |
| ENG | [RND-06 · First-/Third-Person Rendering und Skinning-Presentation optimieren](engine/tasks/RND.md#eng-f7ba1998) | P1 | Offen |
| ENG | [RND-06 · Physikalische Atmosphäre, Sonne und Wetter-Datenmodell entwickeln](engine/tasks/RND.md#eng-c574e3a4) | P1 | Offen |
| ENG | [RND-07 · Meshlets und Virtual Geometry als Research-Pilot evaluieren](engine/tasks/RND.md#eng-c0ff4c07) | P2 | Offen |
| ENG | [RND-07 · Optionale BLAS/TLAS und Ray Query als abgegrenzten Pilot prüfen](engine/tasks/RND.md#eng-fdf5e3ac) | P2 | Offen |
| ENG | [STU-09 · STU-P08b · Shader Authoring Compile-/Reflection-/Last-Known-Good-Vertrag pilotieren](engine/tasks/STU.md#eng-112c2eae) | P2 | Offen |
| NEM | [NET-10 · Simultaneous Gameplay Resolution als explizite Match-Regel definieren](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/NET.md#nem-3202f4a6) | P0 | Offen |
| NEM | [SRV-11 · SRV-P09a · Bestehende Headless Probes zu Server Load Harness erweitern](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/SRV.md#nem-8627b62d) | P1 | Offen |
| STU | [WLD-10 · WLD-P10a · Abgestufte World Validation und Preview Snapshot Playtest bereitstellen](studio/tasks/WLD.md#stu-1bc03887) | P0 | Offen |
| STU | [STU-03 · STU-P03c · Studio Component Library und konsistente Design Tokens auf ImGui aufbauen](studio/tasks/STU.md#stu-3e298029) | P1 | Offen |
| STU | [STU-03 · STU-P03e · Versionierte persönliche Docking- und Layout-Profile entwickeln](studio/tasks/STU.md#stu-71acc880) | P1 | Offen |
| STU | [STU-04 · STU-P04c · Cancellable Preview Request Service über AST und CORE aufbauen](studio/tasks/STU.md#stu-30e0c0f1) | P1 | Offen |
| STU | [STU-10 · STU-P09a · Workspace-unabhängigen Diagnostics Capture und Source-Identität integrieren](studio/tasks/STU.md#stu-fc29c453) | P1 | Offen |
| STU | [STU-11 · STU-P10c · Statisch registrierte Editor Extensions für Projekt- und Fachadapter entwickeln](studio/tasks/STU.md#stu-38610f2a) | P1 | Offen |

## Stufe 14

| Bereich | Paket | Einordnung | Status |
| --- | --- | --- | --- |
| ENG | [GPL-02 · GPL-P02d · Typisierte Gameplay Definition Schemas und AST-Handles definieren](engine/tasks/GPL.md#eng-edcdf338) | P0 | Offen |
| ENG | [MOV-02 · Generisches Movement Framework auf PHY Desired Motion / Resolved Collision aufbauen](engine/tasks/MOV.md#eng-d1d900a6) | P0 | Offen |
| ENG | [PHY-04 · Multi-Plane Sweep-and-Slide und bounded Contact Recovery stabilisieren](engine/tasks/PHY.md#eng-6e50306f) | P0 | Offen |
| ENG | [ANM-03 · ANM-P04c · Native/Ozz-Sampling-Fassade und Qualitätsbenchmark integrieren](engine/tasks/ANM.md#eng-339c1330) | P1 | Offen |
| ENG | [ANM-04 · ANM-P05a · Typisierten Animation Graph mit State Machine und Pose Cache entwickeln](engine/tasks/ANM.md#eng-7a8e7934) | P1 | Offen |
| ENG | [ANM-08 · ANM-P08a · Skinned PoseRevision, Palette Mapping und GPU-Fallback-Consumer härten](engine/tasks/ANM.md#eng-40870f5e) | P1 | Offen |
| ENG | [ANM-08 · ANM-P08c · Animation LOD und budgetierten Actor-Scheduler definieren](engine/tasks/ANM.md#eng-7a32ba31) | P1 | Offen |
| ENG | [RND-06 · Terrain Tiles und GPU-Vegetation skalierbar integrieren](engine/tasks/RND.md#eng-3ad90626) | P1 | Offen |
| NEM | [CORE-12 · CORE-P10g · Nemisis Core-Consumer, Replay- und 6v6-Parität abnehmen](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/CORE.md#nem-7f52d76a) | P0 | Offen |
| STU | [AST-09 · Content Import Wizard und transaktionalen Reimport integrieren](studio/tasks/AST.md#stu-c12af618) | P1 | Offen |
| STU | [PHY-10 · PHY-P10b · Physics Inspector, Collision Authoring und Debug Draw in vorhandene Views integrieren](studio/tasks/PHY.md#stu-f1c84b48) | P1 | Offen |
| STU | [STU-03 · STU-P03d · Typisierten Property Editor an CORE Reflection und Document Commands anbinden](studio/tasks/STU.md#stu-4445964b) | P1 | Offen |
| STU | [STU-03 · STU-P03f · DPI-, Font- und Coordinate-Contracts für Studio absichern](studio/tasks/STU.md#stu-826499dc) | P1 | Offen |
| STU | [STU-04 · STU-P04d · Preview-Session- und Asset-Revision-Lifetime vereinheitlichen](studio/tasks/STU.md#stu-1732e40b) | P1 | Offen |
| STU | [STU-08 · STU-P07b · Gemeinsame Timeline- und Track-Editor-Komponenten entwickeln](studio/tasks/STU.md#stu-890f43f9) | P1 | Offen |

## Stufe 15

| Bereich | Paket | Einordnung | Status |
| --- | --- | --- | --- |
| ENG | [MOV-02 · Deterministischen Movement Intent-/Transition-Resolver entwickeln](engine/tasks/MOV.md#eng-3abe4eb1) | P0 | Offen |
| ENG | [MOV-09 · MOV-P07a · Versioniertes, validiertes Movement Profile Asset definieren](engine/tasks/MOV.md#eng-baf0d5d9) | P0 | Offen |
| ENG | [PHY-05 · Ground State, Slope-Transitions und Shape-Cast Ground Snap vereinheitlichen](engine/tasks/PHY.md#eng-ec1ebfae) | P0 | Offen |
| ENG | [ANM-04 · ANM-P05b · Override/Additive Layers, Sync Groups und Joint Masks kompilieren](engine/tasks/ANM.md#eng-432dd483) | P1 | Offen |
| ENG | [MOV-03 · Ground Acceleration, Braking, Turning und Friction als gemeinsame Profile entwickeln](engine/tasks/MOV.md#eng-337a53f9) | P1 | Offen |
| ENG | [PHY-08 · Physics Hot Data, Query Scratch und Batch-Queries benchmarken](engine/tasks/PHY.md#eng-5fbcd0c4) | P1 | Offen |
| ENG | [RND-06 · Wasser, nasse Oberflächen, Schnee und Eis als Materialsystem ausbauen](engine/tasks/RND.md#eng-425bb45b) | P1 | Offen |
| NEM | [MOV-01 · MOV-P03c · Gemeinsame PHY Contact Response im Game konsumieren](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/MOV.md#nem-dbaaf5be) | P0 | Offen |
| NEM | [ANM-05 · ANM-P05c · Explizite Animation Clip Semantics und fehlende Traversal Assets inventarisieren](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/ANM.md#nem-06fb8072) | P1 | Offen |
| STU | [ANM-10 · ANM-P10a · Character Rig Designer mit semantischen Joints und Constraints erweitern](studio/tasks/ANM.md#stu-b0b70845) | P1 | Offen |
| STU | [AST-09 · Asset Inspector, Dependency Viewer und Thumbnail-Cache ausbauen](studio/tasks/AST.md#stu-7e7de28b) | P1 | Offen |
| STU | [CORE-10 · CORE-P10d · Entity Browser, Query Builder und Component Inspector in Studio integrieren](studio/tasks/CORE.md#stu-ae3351ba) | P1 | Offen |
| STU | [STU-08 · STU-P07a · Wiederverwendbaren typisierten Studio Graph Canvas entwickeln](studio/tasks/STU.md#stu-c3d984be) | P1 | Offen |
| STU | [STU-09 · STU-P08a · Persistenten parameterbasierten Material-Instance-Editor integrieren](studio/tasks/STU.md#stu-ecd7e21b) | P1 | Offen |

## Stufe 16

| Bereich | Paket | Einordnung | Status |
| --- | --- | --- | --- |
| ENG | [AST-10 · Content-Produktionsgates, Clean Checkout und Stress-Matrix abnehmen](engine/tasks/AST.md#eng-6fbcbb19) | P0 | Offen |
| ENG | [PHY-05 · Moving-/Rotating-Support mit Start-/Target-Pose und lokalen Anchors](engine/tasks/PHY.md#eng-e4f9a8ba) | P0 | Offen |
| ENG | [PHY-05 · Up/Forward/Down-Step-Solver und Mesh-Internal-Edges prüfen](engine/tasks/PHY.md#eng-f096be1b) | P0 | Offen |
| ENG | [ANM-05 · ANM-P05d · 1D/2D Locomotion Blend Spaces und Phase-Sync entwickeln](engine/tasks/ANM.md#eng-fc48d878) | P1 | Offen |
| ENG | [ANM-08 · ANM-P08b · Pose Scratch, vorbereitete Indices und Dirty Subtree Evaluation benchmarken](engine/tasks/ANM.md#eng-2dd29127) | P1 | Offen |
| ENG | [MOV-03 · Air Acceleration, Counter Control und Momentum-Retention-Profile evaluieren](engine/tasks/MOV.md#eng-042e8d11) | P1 | Offen |
| ENG | [PHY-08 · PHY-P09 · Thread-sichere Jolt Contact Capture und Job-System-Integration](engine/tasks/PHY.md#eng-ad0bb793) | P1 | Offen |
| ENG | [RND-08 · Renderer-Produktionsgates und Hardware-Matrix abnehmen](engine/tasks/RND.md#eng-a0b24358) | P1 | Offen |
| ENG | [WLD-08 · WLD-P08c · Typed Environment-, Light- und Surface-Regionen als World-Verträge entwickeln](engine/tasks/WLD.md#eng-f81f8311) | P1 | Offen |
| NEM | [MOV-01 · Ground-/Air-Timer und Landing-Buffer aus bestätigtem Support ableiten](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/MOV.md#nem-33838504) | P0 | Offen |
| NEM | [MOV-07 · MOV-P05 · Nemisis Sprint/Tactical Sprint, Slide/Dash und Settings wirksam anbinden](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/MOV.md#nem-03135b37) | P0 | Offen |
| NEM | [MOV-09 · MOV-P07b · Gemeinsame Training-/Match-Profile und Compatibility Gate anbinden](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/MOV.md#nem-7f40aa9a) | P0 | Offen |
| STU | [CORE-10 · CORE-P10f · Config Candidate, Schema Errors und sichere Revisionsvorschau im Studio zeigen](studio/tasks/CORE.md#stu-4ab9caa9) | P1 | Offen |
| STU | [MOV-10 · MOV-P10a · Movement Inspector und Character Controller Profile Designer integrieren](studio/tasks/MOV.md#stu-8dd68d5a) | P1 | Offen |
| STU | [STU-05 · STU-P04i · Content Manager Actions und Asset-Status an AST-Workflow anbinden](studio/tasks/STU.md#stu-a7ac7e28) | P1 | Offen |
| STU | [STU-09 · STU-P08c · Begrenzten Material-/Shader-Graph als Research-Consumer authoren](studio/tasks/STU.md#stu-965926c3) | P2 | Offen |

## Stufe 17

| Bereich | Paket | Einordnung | Status |
| --- | --- | --- | --- |
| ENG | [ANM-06 · ANM-P06d · Foot Contact, Pelvis Compensation und Support-relative IK entwickeln](engine/tasks/ANM.md#eng-a76ecc1a) | P1 | Offen |
| ENG | [MOV-06 · Typisierte Traversal Candidates, Motion Curves und sichere Entry/Exit Contracts entwickeln](engine/tasks/MOV.md#eng-4df24cd6) | P1 | Offen |
| ENG | [PHY-06 · Character-/Dynamic-Body- und Character-Pair-Policies definieren](engine/tasks/PHY.md#eng-d91b1305) | P1 | Offen |
| ENG | [PHY-08 · Fixed-Tick-, Substep- und Physics-Snapshot-Scheduler evaluieren](engine/tasks/PHY.md#eng-1986e358) | P1 | Offen |
| NEM | [MOV-02 · MOV-P04 · Support, Locomotion, Stance, Traversal und Ability State entkoppeln](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/MOV.md#nem-386832c1) | P0 | Offen |
| NEM | [MOV-04 · Jump Intent, Coyote, Landing Jump und Vertical Profile vereinheitlichen](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/MOV.md#nem-88ef53ca) | P0 | Offen |
| NEM | [MOV-07 · MOV-P02b · Game Command Timeline auf Event-Sequenzen migrieren](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/MOV.md#nem-649efa77) | P0 | Offen |
| NEM | [PHY-10 · Authored Collision Proxy Roundtrip und gemeinsamen Facility-Motor integrieren](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/PHY.md#nem-2383a676) | P0 | Offen |
| NEM | [ANM-08 · ANM-P08e · Local/Remote Animation Budgets und GPU-/CPU-Fallbacks im Game messen](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/ANM.md#nem-5fe179fa) | P1 | Offen |
| STU | [CORE-12 · CORE-P10h · Core-/ECS-Inspector und Studio-to-Game-to-Headless-Roundtrip abnehmen](studio/tasks/CORE.md#stu-e6c1caa3) | P1 | Offen |
| STU | [MOV-10 · Input Mapping Editor, Deadzone-/Sensitivity-Preview und Context Diagnostics ergänzen](studio/tasks/MOV.md#stu-9d15007f) | P1 | Offen |

## Stufe 18

| Bereich | Paket | Einordnung | Status |
| --- | --- | --- | --- |
| ENG | [PHY-09 · Canonical Physics State, deterministische Hashes und historische Query-Snapshots](engine/tasks/PHY.md#eng-146543f4) | P0 | Offen |
| ENG | [SRV-02 · SRV-P07a · Gemeinsames Simulation Timing Profile mit Sekunden-zu-Ticks-Vertrag](engine/tasks/SRV.md#eng-6579f5ae) | P0 | Offen |
| ENG | [GPL-02 · GPL-P05a · Gameplay Tags und Conditions mit eindeutiger Source-Ownership entwickeln](engine/tasks/GPL.md#eng-19c1e39a) | P1 | Offen |
| NEM | [MOV-04 · Bestätigte Stance Height und Landing Events in Nemisis übernehmen](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/MOV.md#nem-9a71f2a1) | P0 | Offen |
| NEM | [MOV-05 · Dash Ability Duration, Richtung, Impuls und Ground/Air-Policy finalisieren](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/MOV.md#nem-815664c6) | P0 | Offen |
| NEM | [MOV-08 · MOV-P09a · Predicted Aim und High-frequency Presentation Look trennen](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/MOV.md#nem-62b6d493) | P0 | Offen |
| NEM | [NET-01 · NET-P02b · Match Command Gaps und Pending-Queue-Recovery korrigieren](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/NET.md#nem-dbe38394) | P0 | Offen |
| NEM | [WLD-01 · WLD-P02c · World-Schema-4-Consumer-Gate am tatsächlichen Game-/Studio-Pin durchführen](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/WLD.md#nem-743e66c1) | P0 | Offen |
| NEM | [MOV-04 · MOV-P08b · HoloStep als eigene bestätigte Movement Ability extrahieren](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/MOV.md#nem-e3422e53) | P1 | Offen |
| NEM | [MOV-05 · MOV-P08d · Wallrun Contact Frame, Continuity und Wall Jump Policy](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/MOV.md#nem-d06cc21a) | P1 | Offen |

## Stufe 19

| Bereich | Paket | Einordnung | Status |
| --- | --- | --- | --- |
| ENG | [SRV-03 · SRV-P06a · Isolierte MatchInstance und immutable Simulation Snapshots definieren](engine/tasks/SRV.md#eng-eaff4db6) | P0 | Offen |
| ENG | [GPL-04 · GPL-P05b · Attribute Set und deterministische Modifier-Aggregation entwickeln](engine/tasks/GPL.md#eng-03908cbf) | P1 | Offen |
| ENG | [NET-09 · Fractional History Sampling und read-only Query Context integrieren](engine/tasks/NET.md#eng-da76090b) | P1 | Offen |
| ENG | [PHY-09 · Historischen Hitbox-Asset-/Physics-Pose-Vertrag vorbereiten](engine/tasks/PHY.md#eng-87e1a6ed) | P1 | Offen |
| NEM | [GPL-01 · GPL-P04b · Zeitabhängige virtuelle Equipment-Aktionen an gemeinsamen Tick-Vertrag anbinden](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/GPL.md#nem-9f077ee5) | P0 | Offen |
| NEM | [MOV-09 · Kanonischen Movement State und vollständige Prediction Serialization migrieren](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/MOV.md#nem-9b0d04d7) | P0 | Offen |
| NEM | [NET-09 · NET-P04b · Serverseitig validierte Rewind-Time- und Fairness-Policy](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/NET.md#nem-240b4e32) | P0 | Offen |
| NEM | [SRV-02 · SRV-P02d · Host-Überlastungs- und Deadline-Recovery-Policy anbinden](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/SRV.md#nem-7ac8578b) | P0 | Offen |
| NEM | [STU-11 · STU-P02g · Game Playtest Admission mit Build-/World-/Manifest-Handshake absichern](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/STU.md#nem-9704e6a4) | P0 | Offen |
| NEM | [MOV-05 · MOV-P08c · Slide, Rampen-Gravity, Carving und Exit Policies modularisieren](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/MOV.md#nem-a85f25a0) | P1 | Offen |
| NEM | [MOV-06 · Mantle- und Vault-Profile mit Momentum-preserving Exit evaluieren](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/MOV.md#nem-7e765a3f) | P1 | Offen |
| NEM | [MOV-08 · MOV-P09b · Collision-aware Camera Travel und visuelle Reconciliation verbessern](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/MOV.md#nem-6c46614c) | P1 | Offen |

## Stufe 20

| Bereich | Paket | Einordnung | Status |
| --- | --- | --- | --- |
| ENG | [NET-05 · NET-P07a · Generisches Reconciliation-/Replay-Framework begrenzen](engine/tasks/NET.md#eng-259fd190) | P0 | Offen |
| ENG | [PHY-11 · Physics Production Acceptance und Server-/Movement-/SDK-Gates abnehmen](engine/tasks/PHY.md#eng-4082939a) | P0 | Offen |
| ENG | [SRV-04 · SRV-P03b · Process-, Match- und Session-Lifecycle mit validierten Transitionen trennen](engine/tasks/SRV.md#eng-446cbe16) | P0 | Offen |
| ENG | [ANM-09 · ANM-P09a · Reduzierten Headless Gameplay-Pose-Compiler und Sampler bereitstellen](engine/tasks/ANM.md#eng-082833bf) | P1 | Offen |
| ENG | [GPL-04 · GPL-P05c · Bounded Gameplay Effects, Lifetime und Stacking implementieren](engine/tasks/GPL.md#eng-b4d49799) | P1 | Offen |
| ENG | [GPL-06 · GPL-P07b · Attachment Compatibility und revisionsbasierte Effective Definition kompilieren](engine/tasks/GPL.md#eng-194c07da) | P1 | Offen |
| ENG | [MOV-09 · Movement Events, Presentation Dedup und Animation-/Audio-Vertrag definieren](engine/tasks/MOV.md#eng-fc60e4e4) | P1 | Offen |
| ENG | [SRV-06 · SRV-P06d · Immutable Map Resource Cache und Warm-Load-Lifetime integrieren](engine/tasks/SRV.md#eng-1a12182e) | P1 | Offen |
| ENG | [SRV-06 · SRV-P08a · Server Memory Scope, Allocator-Budgets und High-Water Telemetrie definieren](engine/tasks/SRV.md#eng-612691ea) | P1 | Offen |
| NEM | [NET-03 · Match Compatibility Manifest und Ready-/Lifecycle-Integration](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/NET.md#nem-5f802b07) | P0 | Offen |
| NEM | [SRV-03 · SRV-P06b · Nemisis advanceMatch an einen deterministischen Tick-Systemgraph anbinden](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/SRV.md#nem-b86f2ba5) | P0 | Offen |
| NEM | [MOV-08 · Camera Feel, FOV/ADS und Reduced-Motion Profile ausbauen](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/MOV.md#nem-92a725c2) | P1 | Offen |
| NEM | [NET-10 · Historische kinematische und kritische World-Collider im Match nutzen](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/NET.md#nem-cfe5a12a) | P1 | Offen |
| NEM | [NET-10 · NET-P09 · Gameplay-Hitbox-Rig/Gameplay-Pose als Match-Consumer integrieren](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/NET.md#nem-62c563a0) | P1 | Offen |
| NEM | [SRV-04 · SRV-P06c · Autoritative Spawn- und Respawn-Validierung erweitern](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/SRV.md#nem-b346d109) | P1 | Offen |
| STU | [STU-11 · STU-P10a · Versionierte Playtest Sessions und Preview-Snapshot Consumer organisieren](studio/tasks/STU.md#stu-aea6faca) | P1 | Offen |

## Stufe 21

| Bereich | Paket | Einordnung | Status |
| --- | --- | --- | --- |
| ENG | [GPL-03 · GPL-P01b · Schmalen GameplayTickContext und gemeinsame System-Ports definieren](engine/tasks/GPL.md#eng-fa7adce2) | P0 | Offen |
| ENG | [NET-12 · NET-P10c · Transport-/Replication-/History-Contract Acceptance](engine/tasks/NET.md#eng-4214c5aa) | P0 | Offen |
| ENG | [SRV-08 · SRV-P03d · Server Health, Readiness und Simulation Liveness definieren](engine/tasks/SRV.md#eng-a324c1a7) | P0 | Offen |
| ENG | [SRV-07 · SRV-P08b · Single-writer Server Job- und Snapshot-Publish-Vertrag evaluieren](engine/tasks/SRV.md#eng-fede2200) | P1 | Offen |
| NEM | [NET-05 · NET-P07b · Match Prediction auf gemeinsame Replay-/ACK-Verträge migrieren](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/NET.md#nem-5043cff8) | P0 | Offen |
| NEM | [SRV-04 · SRV-P04a · Allocation-, Lobby- und Ready-Deadlines ergänzen](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/SRV.md#nem-a6cd608d) | P0 | Offen |
| NEM | [SRV-06 · SRV-P05c · Expliziten Server Package Root und Gameplay-Manifest-Consumer anbinden](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/SRV.md#nem-1efc27fe) | P0 | Offen |
| NEM | [ANM-09 · ANM-P09c · Gameplay Pose in NET Hitbox-/SRV-Consumer anbinden](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/ANM.md#nem-807e4596) | P1 | Offen |
| NEM | [GPL-06 · GPL-P07c · Mobility Modifier über vereinbarten MOV-Attributvertrag entscheiden](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/GPL.md#nem-eef8667a) | P1 | Offen |
| NEM | [SRV-05 · SRV-P05b · Gameplay Eye Geometry von Camera Presentation isolieren](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/SRV.md#nem-666daea3) | P1 | Offen |
| NEM | [SRV-07 · SRV-P08c · CPU Scheduling und Multi-Process Capacity Benchmark durchführen](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/SRV.md#nem-923f7317) | P1 | Offen |
| STU | [MOV-10 · MOV-P10b · Movement Laboratory, Replay Timeline und Profile A/B in Diagnostics](studio/tasks/MOV.md#stu-cbbad4f3) | P1 | Offen |
| STU | [STU-11 · STU-P10d · Agent-freundliche CLI- und Validation-Schnittstellen aus gemeinsamen Services bereitstellen](studio/tasks/STU.md#stu-7f6e914f) | P1 | Offen |

## Stufe 22

| Bereich | Paket | Einordnung | Status |
| --- | --- | --- | --- |
| ENG | [ANM-08 · ANM-P08d · Actor-basierte Animation Jobs an gemeinsamen Core-Scheduler anbinden](engine/tasks/ANM.md#eng-57ac8d86) | P1 | Offen |
| ENG | [GPL-05 · GPL-P06a · Allgemeinen Ability Lifecycle mit validierten Activation Results entwickeln](engine/tasks/GPL.md#eng-d645a23c) | P1 | Offen |
| ENG | [SRV-08 · SRV-P08d · Structured Server Logs, bounded Exporter und aggregierbare Metriken anbinden](engine/tasks/SRV.md#eng-41304189) | P1 | Offen |
| NEM | [ANM-06 · ANM-P06c · Gemeinsame Body-/Arms-/Eye-/Equipment Pose Publication konsolidieren](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/ANM.md#nem-99a2caad) | P0 | Offen |
| NEM | [GPL-09 · GPL-P09a · GPL Definition Closure in vorhandenes Match Compatibility Manifest integrieren](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/GPL.md#nem-ae86e681) | P0 | Offen |
| NEM | [MOV-11 · Movement Production Acceptance mit Input-, Camera-, Match- und Owner-Gates abnehmen](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/MOV.md#nem-9c8f3d71) | P0 | Offen |
| NEM | [NET-05 · Autoritative Gameplay Event IDs und Prediction-/Feedback-Dedup integrieren](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/NET.md#nem-281b54ec) | P1 | Offen |
| NEM | [NET-07 · NET-P08c · Nemisis Match-Snapshots auf generische Replication migrieren](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/NET.md#nem-8c24caf5) | P1 | Offen |
| NEM | [SRV-04 · SRV-P04b · Match Roster, Slot Reservation und Team-Zuordnung validieren](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/SRV.md#nem-7fc66a8b) | P1 | Offen |
| NEM | [SRV-09 · SRV-P05d · Eigenständiges Linux-x86-64 Release Package und Clean-Install-Test herstellen](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/SRV.md#nem-5668f6c4) | P1 | Offen |
| STU | [NET-11 · NET-P10b · Network Diagnostics und Command-/Baseline-Timeline in Studio](studio/tasks/NET.md#stu-7a762ebb) | P1 | Offen |

## Stufe 23

| Bereich | Paket | Einordnung | Status |
| --- | --- | --- | --- |
| ENG | [ANM-12 · ANM-P01f · Animation-/Rigging-Contract und SDK-/GPU-Acceptance abnehmen](engine/tasks/ANM.md#eng-d251e29a) | P0 | Offen |
| ENG | [GPL-03 · GPL-P03c · Character-Archetype, Possession und Life-Generation-Vertrag schneiden](engine/tasks/GPL.md#eng-8652600d) | P0 | Offen |
| ENG | [GPL-05 · GPL-P06b · Deterministische Action Arbitration und Channel-Policies definieren](engine/tasks/GPL.md#eng-0f15489b) | P1 | Offen |
| ENG | [GPL-08 · GPL-P08c · Game Mode Interface und explizite Team Identity schneiden](engine/tasks/GPL.md#eng-3b417de8) | P1 | Offen |
| ENG | [SRV-11 · SRV-P09b · Autoritativen Headless Replay Runner und Checkpoint-Contract entwickeln](engine/tasks/SRV.md#eng-4d679af2) | P1 | Offen |
| NEM | [ANM-04 · ANM-P02b · Logische Character Animation und tatsächliche Clip-Zeit zusammenführen](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/ANM.md#nem-df47d112) | P0 | Offen |
| NEM | [SRV-04 · SRV-P03c · Immutable Match Result und terminale Zustandszustellung definieren](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/SRV.md#nem-fc773f4e) | P0 | Offen |
| NEM | [SRV-04 · SRV-P04c · Playing Disconnect und Reconnect als Match-Policy integrieren](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/SRV.md#nem-8c137f18) | P0 | Offen |
| NEM | [ANM-07 · ANM-P07b · Nemisis Equipment-Presentation auf gemeinsame Grip-/Socket-Verträge umstellen](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/ANM.md#nem-001124b9) | P1 | Offen |
| NEM | [NET-06 · NET-P06b · Remote Root, Animation und Equipment auf eine Timeline bringen](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/NET.md#nem-1a21371b) | P1 | Offen |
| STU | [NET-11 · Historical Gameplay-Pose-/Collision-Overlay im Character/Diagnostics Workspace](studio/tasks/NET.md#stu-ffeb98e5) | P1 | Offen |

## Stufe 24

| Bereich | Paket | Einordnung | Status |
| --- | --- | --- | --- |
| ENG | [GPL-06 · GPL-P04c · Individuelle Item Instance IDs und Ownership-State definieren](engine/tasks/GPL.md#eng-e84dfc0f) | P0 | Offen |
| ENG | [SRV-08 · SRV-P03e · Stop-Token, Drain und RAII-Shutdown-Vertrag implementieren](engine/tasks/SRV.md#eng-cbdaae7b) | P0 | Offen |
| ENG | [GPL-08 · GPL-P08a · Typisierte Gameplay Result Events und immutable Commit Batches definieren](engine/tasks/GPL.md#eng-d1c73144) | P1 | Offen |
| ENG | [SRV-04 · SRV-P04d · Bounded Result Outbox und idempotente Übergabe vorbereiten](engine/tasks/SRV.md#eng-2ccbe5de) | P1 | Offen |
| NEM | [GPL-03 · GPL-P03d · Lokale Reset- und Match-Respawn-Operationen zusammenführen](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/GPL.md#nem-f18c2241) | P0 | Offen |
| NEM | [ANM-05 · ANM-P05e · Nemisis Locomotion-/Traversal-Pose-Policy an Movement States anbinden](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/ANM.md#nem-94bc8fab) | P1 | Offen |
| NEM | [ANM-07 · ANM-P07c · Pose Library und gemeinsame Equipment Action Timeline integrieren](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/ANM.md#nem-ecea89c4) | P1 | Offen |
| NEM | [ANM-09 · ANM-P09b · ANM Consumer der gemeinsamen NET Presentation Timeline implementieren](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/ANM.md#nem-64f89cf9) | P1 | Offen |
| NEM | [GPL-05 · GPL-P06c · Bestehende Movement-Abilities schrittweise an gemeinsamen GPL-Lifecycle anbinden](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/GPL.md#nem-87322bb4) | P1 | Offen |
| NEM | [NET-08 · Remote Position/Velocity/Rotation und Input Encoding evaluieren](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/NET.md#nem-4bfc8142) | P1 | Offen |
| STU | [ANM-10 · ANM-P10b · Persistente Pose Library, Clip Timeline und Sync-/Event-Marker authoren](studio/tasks/ANM.md#stu-068e3554) | P1 | Offen |
| STU | [ANM-10 · ANM-P10e · Gemeinsame Pose-, Skinning- und IK-Diagnostics im Character Workspace](studio/tasks/ANM.md#stu-8a2346e1) | P1 | Offen |
| STU | [GPL-10 · GPL-P10a · Character Archetype und Attribute/Effect Inspector integrieren](studio/tasks/GPL.md#stu-a0a94a52) | P1 | Offen |
| STU | [SRV-11 · SRV-P09c · Server Inspector und Local Host Launcher in Diagnostics integrieren](studio/tasks/SRV.md#stu-56530bf8) | P1 | Offen |

## Stufe 25

| Bereich | Paket | Einordnung | Status |
| --- | --- | --- | --- |
| ENG | [AUD-01 · AUD-P02a · Audio Event Request als typisierten Consumer gemeinsamer Gameplay-Events definieren](engine/tasks/AUD.md#eng-edc58c6e) | P0 | Offen |
| ENG | [SRV-12 · SRV-P05g · Server Runtime-, Scheduler- und unabhängige SDK-/Package-Gates abnehmen](engine/tasks/SRV.md#eng-e6e28aaf) | P0 | Offen |
| ENG | [GPL-06 · GPL-P07a · Slot-basiertes Inventory und atomare Transfers entwickeln](engine/tasks/GPL.md#eng-742dcdfb) | P1 | Offen |
| ENG | [GPL-09 · GPL-P09b · Gameplay Component Schemas auf gemeinsamer NET Registry definieren](engine/tasks/GPL.md#eng-af20ce34) | P1 | Offen |
| ENG | [GPL-09 · GPL-P09d · Gameplay Runtime Hot Paths und bounded Ressourcenbudgets messen](engine/tasks/GPL.md#eng-5b452559) | P1 | Offen |
| ENG | [ANM-11 · ANM-P10f · Stride-/Orientation-/Motion-Warping und Inertialization als bounded Pilot prüfen](engine/tasks/ANM.md#eng-22362125) | P2 | Offen |
| NEM | [GPL-03 · GPL-P01c · Gemeinsame Gameplay-Systeme aus GameApp und MatchArena extrahieren](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/GPL.md#nem-63d5e887) | P0 | Offen |
| NEM | [NET-12 · NET-P10d · Match/WAN/Fairness- und Langzeit-Abnahme durchführen](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/NET.md#nem-ab36ad4a) | P0 | Offen |
| NEM | [SRV-08 · SRV-P04e · Runtime-Failure-Klassifikation und begrenzte Management-Hooks integrieren](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/SRV.md#nem-9edfc2fb) | P1 | Offen |
| NEM | [STU-11 · STU-P09c · Mehrprozess-Playtest mit isolierten Profiles und echten Match-Identitäten bereitstellen](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/STU.md#nem-9e4fa61b) | P1 | Offen |
| STU | [ANM-10 · ANM-P10d · Animation Graph, Blend Space und Retarget Preview in bestehenden Views integrieren](studio/tasks/ANM.md#stu-2dd18a4b) | P1 | Offen |
| STU | [GPL-10 · GPL-P10b · Ability Designer mit Conditions, Timing und Action Diagnostics integrieren](studio/tasks/GPL.md#stu-ca8f764d) | P1 | Offen |
| STU | [STU-07 · STU-P06c · Character Preview auf gemeinsame GPU-Palette und CPU-Referenz integrieren](studio/tasks/STU.md#stu-3b66a4d5) | P1 | Offen |

## Stufe 26

| Bereich | Paket | Einordnung | Status |
| --- | --- | --- | --- |
| ENG | [AUD-02 · AUD-P03c · Allgemeine AudioEngine-Fassade und Null-/Offline-Backend bereitstellen](engine/tasks/AUD.md#eng-9ef30fbf) | P0 | Offen |
| ENG | [GPL-07 · GPL-P07e · Generische Interaction Definitions, Candidate- und Commit-Vertrag entwickeln](engine/tasks/GPL.md#eng-5f36529c) | P1 | Offen |
| ENG | [ANM-11 · ANM-P10g · Motion Matching und weitere Rig-Technologien als getrennte Research-Kandidaten evaluieren](engine/tasks/ANM.md#eng-18b81164) | P2 | Offen |
| NEM | [AUD-01 · AUD-P02b · Lokalen Cue Mapper auf echte Event-Identitäten migrieren](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/AUD.md#nem-f58ae0fd) | P0 | Offen |
| NEM | [GPL-06 · GPL-P04d · Bestehende Equipment States auf Item Instances migrieren](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/GPL.md#nem-142b7552) | P0 | Offen |
| NEM | [GPL-04 · GPL-P05d · Training- und Match-Health über gemeinsame Effect-Commit-Verträge führen](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/GPL.md#nem-b0c0c598) | P1 | Offen |
| NEM | [SRV-09 · SRV-P05e · systemd Host Supervisor, Berechtigungs- und Shutdown-Profil pilotieren](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/SRV.md#nem-1ee53831) | P1 | Offen |
| STU | [ANM-12 · ANM-P10h · Studio-to-Game Rig-/Animation-Authoring-Acceptance durchführen](studio/tasks/ANM.md#stu-e47c85dd) | P1 | Offen |

## Stufe 27

| Bereich | Paket | Einordnung | Status |
| --- | --- | --- | --- |
| ENG | [AUD-03 · AUD-P04b · Sample Clock und blockgenaues Audio Scheduling entwickeln](engine/tasks/AUD.md#eng-6f69b357) | P0 | Offen |
| ENG | [AUD-04 · AUD-P05a · SoundAsset- und SoundEvent-Schemas in AST integrieren](engine/tasks/AUD.md#eng-8f890544) | P1 | Offen |
| ENG | [GPL-07 · GPL-P07g · Gameplay Entity Factory und Prefab-Component-Vertrag vorbereiten](engine/tasks/GPL.md#eng-942bb6b5) | P1 | Offen |
| ENG | [GPL-11 · GPL-P10e · Begrenzten typisierten Gameplay Graph Compiler als Pilot evaluieren](engine/tasks/GPL.md#eng-1350beb2) | P2 | Offen |
| NEM | [AUD-01 · AUD-P02d · Audio-World-/Life-Reset und alte Voice-Lifetimes kontrollieren](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/AUD.md#nem-7ed6d641) | P0 | Offen |
| NEM | [SRV-12 · SRV-P01c · Server Production Readiness, Capacity/Soak/Recovery und Owner-Gates abnehmen](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/SRV.md#nem-c9fdbf0f) | P0 | Offen |
| NEM | [GPL-06 · GPL-P07d · Gemeinsame Equipment View Models für Menü, HUD und Presentation bereitstellen](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/GPL.md#nem-a793ab41) | P1 | Offen |
| NEM | [GPL-07 · GPL-P07f · Training Station und konsumierbare Item-Pickup als gemeinsame Consumer pilotieren](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/GPL.md#nem-67068320) | P1 | Offen |
| NEM | [GPL-08 · GPL-P08e · Dev Range Session als eigenständigen Gameplay Scenario Consumer organisieren](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/GPL.md#nem-04cbacf6) | P1 | Offen |
| NEM | [SRV-09 · SRV-P05f · OCI Container und versionierte Release-/Rollback-Runbooks evaluieren](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/SRV.md#nem-ded0b173) | P2 | Offen |

## Stufe 28

| Bereich | Paket | Einordnung | Status |
| --- | --- | --- | --- |
| ENG | [AUD-03 · AUD-P04c · Bounded Audio Command Queue und Echtzeit-Ownership umsetzen](engine/tasks/AUD.md#eng-0e6f016a) | P0 | Offen |
| ENG | [GPL-12 · GPL-P01d · Gameplay Framework Contract und Headless SDK Acceptance abnehmen](engine/tasks/GPL.md#eng-16ac0c02) | P0 | Offen |
| ENG | [AUD-04 · AUD-P05b · Bounded Audio Decoder und Offline-Cook-Rezepte entwickeln](engine/tasks/AUD.md#eng-b16f5a2b) | P1 | Offen |
| ENG | [WLD-03 · WLD-P04d · Persistente Prefab-Definitionen, lokale IDs und zulässige Overrides entwickeln](engine/tasks/WLD.md#eng-447f04cf) | P1 | Offen |
| ENG | [SRV-10 · SRV-P10a · Server Instance Inventory und Allocation Lifecycle entwerfen](engine/tasks/SRV.md#eng-ac601b83) | P2 | Offen |
| NEM | [ANM-12 · ANM-P06e · Nemisis First-/Third-Person und 6v6 Animation Production Acceptance](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/ANM.md#nem-a0e561eb) | P0 | Offen |
| NEM | [GPL-08 · GPL-P08b · Gemeinsame GPL-Commit-Phasen in Nemisis Match/Training integrieren](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/GPL.md#nem-0cdadc6a) | P1 | Offen |
| STU | [GPL-10 · GPL-P10c · Inventory- und Equipment-Kompatibilitäts-Inspector entwickeln](studio/tasks/GPL.md#stu-470800c5) | P1 | Offen |
| STU | [GPL-10 · GPL-P10d · Interaction- und Scenario-Authoring in World/Diagnostics integrieren](studio/tasks/GPL.md#stu-63211079) | P1 | Offen |

## Stufe 29

| Bereich | Paket | Einordnung | Status |
| --- | --- | --- | --- |
| ENG | [AUD-03 · AUD-P04d · Audio Device State Machine und Formatwechsel im neuen Backend integrieren](engine/tasks/AUD.md#eng-96bee80a) | P0 | Offen |
| ENG | [AUD-04 · AUD-P05c · Shared Audio-Clip-Cache und revisionssichere Leases anbinden](engine/tasks/AUD.md#eng-e78a0f0c) | P1 | Offen |
| ENG | [AUD-06 · AUD-P06a · Listener-/Emitter-Handles und Coordinate Adapter definieren](engine/tasks/AUD.md#eng-6347fb28) | P1 | Offen |
| ENG | [WLD-03 · WLD-P04e · Parametrische Construction Definitions aus Room-/Wall-Tools ableiten](engine/tasks/WLD.md#eng-0442e934) | P1 | Offen |
| ENG | [WLD-04 · WLD-P06a · World-Cook-Rezepte und fachliche Dependency-/Invalidierungsregeln festlegen](engine/tasks/WLD.md#eng-e7e7445a) | P1 | Offen |
| NEM | [GPL-08 · GPL-P08d · Tatsächliche Match-Mode-Config und unterstützte Regeln vereinheitlichen](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/GPL.md#nem-cef3ed19) | P1 | Offen |
| NEM | [GPL-09 · GPL-P09c · GPL-States und Events in vorhandene Prediction/Reconciliation integrieren](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/GPL.md#nem-b1abe8d7) | P1 | Offen |
| NEM | [SRV-10 · SRV-P10b · Fleet Controller, Ready Reserve und Rolling Update als Pilot evaluieren](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/SRV.md#nem-adf68b53) | P2 | Offen |
| NEM | [SRV-10 · SRV-P10c · Regionale QoS- und Matchmaking-/Online-Service-Verträge spezifizieren](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/SRV.md#nem-740361ba) | P2 | Offen |
| STU | [GPL-12 · GPL-P10f · Studio-to-Game-to-Server Gameplay Roundtrip abnehmen](studio/tasks/GPL.md#stu-500f11ea) | P1 | Offen |
| STU | [WLD-10 · WLD-P04h · World Outliner, Layers und Prefab-Overrides im bestehenden World Workspace integrieren](studio/tasks/WLD.md#stu-b48bda7c) | P1 | Offen |

## Stufe 30

| Bereich | Paket | Einordnung | Status |
| --- | --- | --- | --- |
| ENG | [AUD-05 · AUD-P05e · Generational Voice Handles und vollständigen Playback-Lifecycle implementieren](engine/tasks/AUD.md#eng-ce4abf24) | P1 | Offen |
| ENG | [AUD-07 · AUD-P07a · Gemeinsamen Surface-Audio-Contact-Vertrag definieren](engine/tasks/AUD.md#eng-28b309d9) | P1 | Offen |
| ENG | [WLD-04 · WLD-P09a · Gameplay-/Visual-World-Package und getrennte Revisionsverträge spezifizieren](engine/tasks/WLD.md#eng-776a2f5e) | P1 | Offen |
| NEM | [AUD-01 · AUD-P02c · Match-Audio von Counter-Differenzen auf tatsächliche neue Presentation-Events umstellen](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/AUD.md#nem-3c13ef57) | P0 | Offen |
| NEM | [GPL-12 · GPL-P01e · Nemisis Gameplay Production Acceptance mit 1v1 und 6v6 abnehmen](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/GPL.md#nem-a0306746) | P0 | Offen |
| NEM | [AUD-04 · AUD-P05d · Synthetische Referenz-Cues und authored Sound Library über AST konsumieren](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/AUD.md#nem-665d458e) | P1 | Offen |
| NEM | [AUD-06 · AUD-P06d · Lokale Audio-Perspektive aus Camera-/Character-Vertrag publizieren](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/AUD.md#nem-58442889) | P1 | Offen |
| NEM | [GPL-11 · GPL-P08f · Objective- und Control-Verträge als späteren Research-Pilot evaluieren](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/GPL.md#nem-e0abd7ad) | P2 | Offen |
| STU | [WLD-10 · WLD-P04i · Construction-, Workplane- und Prefab-Tools in World Studio erweitern](studio/tasks/WLD.md#stu-1489773a) | P1 | Offen |
| STU | [WLD-10 · WLD-P08g · Environment-, Light- und Surface-Regions in bestehende World-Inspector-Panels integrieren](studio/tasks/WLD.md#stu-72c532ca) | P1 | Offen |

## Stufe 31

| Bereich | Paket | Einordnung | Status |
| --- | --- | --- | --- |
| ENG | [AUD-05 · AUD-P05f · Voice Admission, Concurrency Groups und kontrolliertes Stealing entwickeln](engine/tasks/AUD.md#eng-5fc1c954) | P1 | Offen |
| ENG | [AUD-05 · AUD-P05h · Hierarchische Audio Busse und typisierten DSP Graph entwickeln](engine/tasks/AUD.md#eng-71b80897) | P1 | Offen |
| ENG | [AUD-08 · AUD-P08a · Akustische Material- und Geometry-Policies im World Contract ergänzen](engine/tasks/AUD.md#eng-0f13a5fb) | P1 | Offen |
| ENG | [WLD-04 · WLD-P04f · Immutable WorldResource und transaktionale WorldInstance-Instanziierung schneiden](engine/tasks/WLD.md#eng-c345af49) | P1 | Offen |
| NEM | [AUD-07 · AUD-P07b · Footstep- und Landing-Cues mit Surface und bestätigter Intensität verbinden](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/AUD.md#nem-cff70c1c) | P1 | Offen |
| NEM | [AUD-07 · AUD-P07d · Equipment- und Action-Audio an gemeinsame ANM-/GPL-Timeline anbinden](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/AUD.md#nem-a1fe0df9) | P1 | Offen |
| NEM | [AUD-10 · AUD-P09e · Remote Audio Events in vorhandene NET-/GPL-Presentation-Verträge integrieren](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/AUD.md#nem-435c104c) | P1 | Offen |

## Stufe 32

| Bereich | Paket | Einordnung | Status |
| --- | --- | --- | --- |
| ENG | [AUD-05 · AUD-P05g · Logische Sound Instances und Virtualized Loop Playback entwickeln](engine/tasks/AUD.md#eng-5cb17e29) | P1 | Offen |
| ENG | [AUD-05 · AUD-P05i · Master Processing, Metering und Dynamic-Range-Profile evaluieren](engine/tasks/AUD.md#eng-116a04d5) | P1 | Offen |
| ENG | [AUD-06 · AUD-P06b · Stereo Spatializer und validierte räumliche Sound Profiles entwickeln](engine/tasks/AUD.md#eng-4f4921e3) | P1 | Offen |
| ENG | [AUD-11 · AUD-P01c · Audio Trace, Mixer-Metriken und blockbasierte Echtzeit-Diagnostics bereitstellen](engine/tasks/AUD.md#eng-d23fe0df) | P1 | Offen |
| ENG | [WLD-05 · WLD-P05a · World-Bounds-Index und statische/räumliche Membership-Verträge definieren](engine/tasks/WLD.md#eng-96b21e4d) | P1 | Offen |
| ENG | [WLD-09 · WLD-P09b · Typed World Gameplay Markers und Archetype Mapping an GPL anbinden](engine/tasks/WLD.md#eng-f5a8d968) | P1 | Offen |
| NEM | [AUD-10 · AUD-P09g · Separaten optionalen Voice-Chat-Medienpfad evaluieren](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/AUD.md#nem-0a70d43d) | P2 | Offen |
| STU | [AUD-11 · AUD-P10a · Sound Browser und Waveform Preview in bestehenden Content-Bereich integrieren](studio/tasks/AUD.md#stu-402cb1ef) | P1 | Offen |

## Stufe 33

| Bereich | Paket | Einordnung | Status |
| --- | --- | --- | --- |
| ENG | [AUD-06 · AUD-P06c · Optionalen HRTF-Spatializer mit Steam Audio evaluieren](engine/tasks/AUD.md#eng-c84a83fb) | P1 | Offen |
| ENG | [AUD-08 · AUD-P08b · Budgetierte Direct Sound-/Occlusion-Queries außerhalb des Audio-Pfads entwickeln](engine/tasks/AUD.md#eng-de2be121) | P1 | Offen |
| ENG | [WLD-05 · WLD-P05b · Shared mesh-lokale BVH für exakte Editor-Queries evaluieren](engine/tasks/WLD.md#eng-21ba53a2) | P1 | Offen |
| ENG | [WLD-05 · WLD-P05c · World-Cook-Ranges und räumlich kohärente Geometry Clusters vorbereiten](engine/tasks/WLD.md#eng-f37a5128) | P1 | Offen |
| ENG | [WLD-06 · WLD-P06b · World-Cell-Schema, eindeutige Owner- und Overlap-Referenzen entwickeln](engine/tasks/WLD.md#eng-5a77b6a5) | P1 | Offen |
| ENG | [WLD-09 · WLD-P09c · Authored Spawn-/Traversal-Profile und Clearance-Reports bereitstellen](engine/tasks/WLD.md#eng-a094bcf2) | P1 | Offen |
| NEM | [AUD-05 · AUD-P05j · Audio Settings in GameSettings und bestehende Persistenz integrieren](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/AUD.md#nem-2632c508) | P1 | Offen |
| NEM | [AUD-07 · AUD-P07c · Movement-Abilities und kontinuierliche Surface Loops konsumieren](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/AUD.md#nem-39d645e1) | P1 | Offen |
| NEM | [AUD-10 · AUD-P09f · Entfernte Character Emitter unabhängig von Render Visibility betreiben](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/AUD.md#nem-bb737a4c) | P1 | Offen |
| STU | [AUD-11 · AUD-P10b · Sound Event Designer und Surface-/Action-Mapping authoren](studio/tasks/AUD.md#stu-0c25fcd6) | P1 | Offen |
| STU | [AUD-11 · AUD-P10c · Mixer-, Attenuation- und Voice-Inspector in Studio integrieren](studio/tasks/AUD.md#stu-9861331c) | P1 | Offen |

## Stufe 34

| Bereich | Paket | Einordnung | Status |
| --- | --- | --- | --- |
| ENG | [WLD-06 · WLD-P06c · World Cell Relevance und Prefetch als AST-Streaming-Consumer entwickeln](engine/tasks/WLD.md#eng-cf7064da) | P1 | Offen |
| ENG | [WLD-07 · WLD-P07a · World-Instance-Extraction an persistente RND Scene anbinden](engine/tasks/WLD.md#eng-32dc42eb) | P1 | Offen |
| ENG | [WLD-08 · WLD-P08a · Terrain Tile Source, Material Layers und Seam-Verträge definieren](engine/tasks/WLD.md#eng-0794215b) | P1 | Offen |
| ENG | [WLD-07 · WLD-P07d · Room-/Portal- und konservative Visibility-Metadaten als Kandidat prüfen](engine/tasks/WLD.md#eng-ef326fb2) | P2 | Offen |
| NEM | [WLD-09 · WLD-P09d · Nemisis World-Package-Adapter und Gameplay-Fingerprint-Parität integrieren](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/WLD.md#nem-b645f5f8) | P0 | Offen |
| STU | [AUD-11 · AUD-P10e · Audio Diagnostics in bestehende Trace-/Memory-Ansichten einbinden](studio/tasks/AUD.md#stu-cabfb3db) | P1 | Offen |
| STU | [WLD-10 · WLD-P05d · Beschleunigtes World Picking und Surface Placement integrieren](studio/tasks/WLD.md#stu-f1692402) | P1 | Offen |

## Stufe 35

| Bereich | Paket | Einordnung | Status |
| --- | --- | --- | --- |
| ENG | [AUD-08 · AUD-P08c · Acoustic Rooms, Portals und Reverb Sends integrieren](engine/tasks/AUD.md#eng-a38439a8) | P1 | Offen |
| ENG | [WLD-06 · WLD-P06d · Cell Residency und gemeinsame Asset-Leases über World-Lifecycle organisieren](engine/tasks/WLD.md#eng-05094b47) | P1 | Offen |
| ENG | [WLD-07 · WLD-P07b · World Instance Batch Compatibility und RND-Consumer-Gates definieren](engine/tasks/WLD.md#eng-99116f30) | P1 | Offen |
| ENG | [WLD-07 · WLD-P07c · World Geometry Variant Profile und LOD-/HLOD-Übergangsverträge liefern](engine/tasks/WLD.md#eng-65f06e3e) | P1 | Offen |
| NEM | [WLD-08 · WLD-P08d · Nysa-Terrain-Shelf gegen gemeinsamen Terrain-/Collision-Vertrag evaluieren](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/WLD.md#nem-c69ebf52) | P1 | Offen |
| NEM | [WLD-09 · WLD-P09e · Authored Gameplay Entities im Training und Match tatsächlich konsumieren](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/WLD.md#nem-0304167f) | P1 | Offen |
| STU | [STU-04 · STU-P04e · Viewport Service mit unabhängiger Camera und gültiger Input-Revision integrieren](studio/tasks/STU.md#stu-c35f0efd) | P1 | Offen |
| STU | [STU-05 · STU-P04h · WorldMeshResources auf revisionsbasierte Dirty- und Dependency-Deltas umstellen](studio/tasks/STU.md#stu-bb7db904) | P1 | Offen |

## Stufe 36

| Bereich | Paket | Einordnung | Status |
| --- | --- | --- | --- |
| ENG | [AUD-09 · AUD-P09a · Bounded Audio Streaming und Decoder Ring Buffers integrieren](engine/tasks/AUD.md#eng-d7425744) | P1 | Offen |
| ENG | [WLD-08 · WLD-P08b · Deterministische Foliage Species, Placement Masks und Cell Records definieren](engine/tasks/WLD.md#eng-aa55528e) | P1 | Offen |
| ENG | [AUD-08 · AUD-P08d · Steam Audio Acoustic Bake und versionierte Probe Cells evaluieren](engine/tasks/AUD.md#eng-67984852) | P2 | Offen |
| NEM | [WLD-06 · WLD-P06e · Map Loading und Visual Cell Streaming in Nemisis pilotieren](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/WLD.md#nem-6391addc) | P1 | Offen |
| NEM | [WLD-07 · WLD-P07e · Nemisis World-Presentation auf gemeinsame Instance-/Material-/LOD-Verträge migrieren](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/WLD.md#nem-158107bc) | P1 | Offen |
| STU | [STU-04 · STU-P04f · Isolierte Preview Worlds und gemeinsame Simulation-Lifecycle etablieren](studio/tasks/STU.md#stu-95292489) | P1 | Offen |
| STU | [WLD-10 · WLD-P06g · World Cell-, Cook- und Residency-Inspector in Diagnostics integrieren](studio/tasks/WLD.md#stu-2e7c0d73) | P1 | Offen |
| STU | [STU-09 · STU-P08e · UI Document Preview und typed RML/RCSS Authoring als Game-Consumer entwickeln](studio/tasks/STU.md#stu-706e3e52) | P2 | Offen |

## Stufe 37

| Bereich | Paket | Einordnung | Status |
| --- | --- | --- | --- |
| ENG | [AUD-12 · AUD-P01d · Audio Engine Contract-, Device- und Real-time-Soak-Gates abnehmen](engine/tasks/AUD.md#eng-0ddfb433) | P0 | Offen |
| ENG | [WLD-12 · WLD-P01b · World-Contract-, Cook-, Spatial- und Resource-Acceptance durchführen](engine/tasks/WLD.md#eng-af3ecbf5) | P0 | Offen |
| ENG | [AUD-09 · AUD-P09b · Audio Environment Regions und World Cell Residency anbinden](engine/tasks/AUD.md#eng-b1f52599) | P1 | Offen |
| NEM | [WLD-08 · WLD-P08e · Nysa-Biome und Lore Environment Profiles datengetrieben migrieren](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/WLD.md#nem-bb258076) | P1 | Offen |
| NEM | [WLD-11 · WLD-P04g · Frontier Yard als modularen Prefab-/Material-Consumer pilotieren](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/WLD.md#nem-5d5a8248) | P1 | Offen |
| NEM | [AUD-09 · AUD-P09d · Optionalen Music-/Menu-Audio-Consumer entwickeln und validieren](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/AUD.md#nem-f3e8315b) | P2 | Offen |
| STU | [STU-07 · STU-P06a · Character-Archetype-Assembly als gemeinsames Document und Editor Workflow integrieren](studio/tasks/STU.md#stu-4395fa67) | P1 | Offen |
| STU | [STU-10 · STU-P09b · Gemeinsamen Laboratory Fixture Runner und Trace-Navigation integrieren](studio/tasks/STU.md#stu-a2d46810) | P1 | Offen |
| STU | [WLD-10 · WLD-P08f · Terrain- und Foliage-Authoring als kleine validierte Slices integrieren](studio/tasks/WLD.md#stu-7146148c) | P1 | Offen |
| STU | [STU-04 · STU-P04g · Mehrere Viewports und Dirty Rendering als begrenzten Pilot evaluieren](studio/tasks/STU.md#stu-93f3fe4f) | P2 | Offen |

## Stufe 38

| Bereich | Paket | Einordnung | Status |
| --- | --- | --- | --- |
| NEM | [AUD-09 · AUD-P09c · Datengetriebene Nemisis Map-Ambience-Profile pilotieren](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/AUD.md#nem-c7563f02) | P1 | Offen |
| NEM | [WLD-11 · WLD-P06f · Nysa als komplexen World-Cell-/Terrain-/Render-Pilot migrieren](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/WLD.md#nem-10b73d3e) | P1 | Offen |
| STU | [AUD-11 · AUD-P10d · Acoustic Region-, Emitter- und Room-Authoring in World Workspace integrieren](studio/tasks/AUD.md#stu-b3a7c3d8) | P1 | Offen |
| STU | [STU-07 · STU-P06b · First-/Third-Person Preview-Perspektiven auf gemeinsamen Rig- und Camera-Vertrag anbinden](studio/tasks/STU.md#stu-46c2d39c) | P1 | Offen |

## Stufe 39

| Bereich | Paket | Einordnung | Status |
| --- | --- | --- | --- |
| NEM | [WLD-11 · WLD-P09f · Helion als zweiten World-Package- und Multiplayer-Consumer prüfen](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/WLD.md#nem-d1565fe4) | P1 | Offen |

## Stufe 40

| Bereich | Paket | Einordnung | Status |
| --- | --- | --- | --- |
| NEM | [WLD-12 · WLD-P10b · Nemisis World- und 6v6-Consumer-Acceptance abnehmen](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/WLD.md#nem-8903ddff) | P0 | Offen |
| NEM | [AUD-08 · AUD-P08e · Nysa-/Helion-Raumabschnitt als Acoustic Consumer pilotieren](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/AUD.md#nem-8bade2f5) | P1 | Offen |

## Stufe 41

| Bereich | Paket | Einordnung | Status |
| --- | --- | --- | --- |
| NEM | [AUD-12 · AUD-P10f · Nemisis 6v6 Spatial-/Movement-Audio und Consumer-Abnahme durchführen](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/AUD.md#nem-253bc594) | P0 | Offen |
| STU | [WLD-12 · WLD-P10c · World Studio-to-Game-to-Server Roundtrip und Owner-Abnahme durchführen](studio/tasks/WLD.md#stu-f389b34c) | P0 | Offen |

## Stufe 42

| Bereich | Paket | Einordnung | Status |
| --- | --- | --- | --- |
| STU | [AUD-12 · AUD-P10g · Audio Studio-to-Game-Roundtrip und native Owner-Abnahme durchführen](studio/tasks/AUD.md#stu-9c036666) | P0 | Offen |
| STU | [STU-06 · STU-P05a · Gemeinsamen World-/Content-Authoring-Workflow als integrierten Slice abnehmen](studio/tasks/STU.md#stu-927c54c5) | P1 | Offen |

## Stufe 43

| Bereich | Paket | Einordnung | Status |
| --- | --- | --- | --- |
| STU | [STU-12 · STU-P10e · Gemeinsame Studio Production Acceptance über tatsächliche Workflows durchführen](studio/tasks/STU.md#stu-6b57d20b) | P0 | Offen |
