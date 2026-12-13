# NovaCore Engine · Dedicated Server

[Gemeinsame Integration](../../README.md) · [NovaCore Engine](../README.md) · [Nemisis](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/README.md) · [NovaCore Studio](../../studio/README.md)

18 Aufgaben · [Reihenfolge](../../ORDER.md) · [Nemisis](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/SRV.md) · [NovaCore Studio](../../studio/tasks/SRV.md)

| Aufgabe | Nexus | Stufe | Direkte Voraussetzungen |
| --- | --- | ---: | ---: |
| [SRV-00 · SRV-P01a · Deadline-, Tick- und Clock-Telemetrie definieren](#eng-5bb76e9b) | P0 · Offen | 2 | 1 |
| [SRV-01 · SRV-P02a · Novacore Server-Scaffold als tickbasierten Headless Smoke korrigieren](#eng-a91d1c42) | P0 · Offen | 1 | 0 |
| [SRV-01 · SRV-P02b · Generische Dedicated Runtime mit Simulation Delegate entwickeln](#eng-ecf5761f) | P0 · Offen | 4 | 3 |
| [SRV-02 · SRV-P02c · Absoluten Fixed-Tick Scheduler mit bounded Catch-up entwickeln](#eng-8755321e) | P0 · Offen | 3 | 3 |
| [SRV-02 · SRV-P07a · Gemeinsames Simulation Timing Profile mit Sekunden-zu-Ticks-Vertrag](#eng-6579f5ae) | P0 · Offen | 18 | 4 |
| [SRV-03 · SRV-P06a · Isolierte MatchInstance und immutable Simulation Snapshots definieren](#eng-eaff4db6) | P0 · Offen | 19 | 5 |
| [SRV-04 · SRV-P03b · Process-, Match- und Session-Lifecycle mit validierten Transitionen trennen](#eng-446cbe16) | P0 · Offen | 20 | 2 |
| [SRV-04 · SRV-P04d · Bounded Result Outbox und idempotente Übergabe vorbereiten](#eng-2ccbe5de) | P1 · Offen | 24 | 1 |
| [SRV-05 · SRV-P05a · Engine Target-Abhängigkeiten und Server-only Build-Grenzen schneiden](#eng-3e317ec3) | P1 · Offen | 2 | 2 |
| [SRV-06 · SRV-P06d · Immutable Map Resource Cache und Warm-Load-Lifetime integrieren](#eng-1a12182e) | P1 · Offen | 20 | 5 |
| [SRV-06 · SRV-P08a · Server Memory Scope, Allocator-Budgets und High-Water Telemetrie definieren](#eng-612691ea) | P1 · Offen | 20 | 6 |
| [SRV-07 · SRV-P08b · Single-writer Server Job- und Snapshot-Publish-Vertrag evaluieren](#eng-fede2200) | P1 · Offen | 21 | 9 |
| [SRV-08 · SRV-P03d · Server Health, Readiness und Simulation Liveness definieren](#eng-a324c1a7) | P0 · Offen | 21 | 2 |
| [SRV-08 · SRV-P08d · Structured Server Logs, bounded Exporter und aggregierbare Metriken anbinden](#eng-41304189) | P1 · Offen | 22 | 5 |
| [SRV-08 · SRV-P03e · Stop-Token, Drain und RAII-Shutdown-Vertrag implementieren](#eng-cbdaae7b) | P0 · Offen | 24 | 4 |
| [SRV-10 · SRV-P10a · Server Instance Inventory und Allocation Lifecycle entwerfen](#eng-ac601b83) | P2 · Offen | 28 | 7 |
| [SRV-11 · SRV-P09b · Autoritativen Headless Replay Runner und Checkpoint-Contract entwickeln](#eng-4d679af2) | P1 · Offen | 23 | 6 |
| [SRV-12 · SRV-P05g · Server Runtime-, Scheduler- und unabhängige SDK-/Package-Gates abnehmen](#eng-e6e28aaf) | P0 · Offen | 25 | 11 |

<a name="eng-5bb76e9b"></a>

## ENG · P0 | SRV-00 · SRV-P01a · Deadline-, Tick- und Clock-Telemetrie definieren

**Offen** · Priorität `high` · Stufe 2 · [02 · NovaCore Engine · Roadmap & Architecture](../reference/Roadmap.md)

**Voraussetzungen**  [ENG · NET-P01 · Packet-/Command-/Snapshot-Trace und Network-Metriken etablieren](NET.md#eng-74e479b8)

**Direkte Folgeaufgaben**  [NEM · SRV-P01b · Server-Ressourcenbaseline und System-Slices erfassen](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/SRV.md#nem-9b86fe40) · [ENG · SRV-P02b · Generische Dedicated Runtime mit Simulation Delegate entwickeln](#eng-ecf5761f) · [ENG · SRV-P02c · Absoluten Fixed-Tick Scheduler mit bounded Catch-up entwickeln](#eng-8755321e) · [ENG · SRV-P03d · Server Health, Readiness und Simulation Liveness definieren](#eng-a324c1a7) · [ENG · SRV-P08d · Structured Server Logs, bounded Exporter und aggregierbare Metriken anbinden](#eng-41304189) · [ENG · SRV-P09b · Autoritativen Headless Replay Runner und Checkpoint-Contract entwickeln](#eng-4d679af2)

**Bestand / Quellcode:** RoundStats misst Playing-Work inklusive Receive/Simulation/Encoding/Send, aber nicht separat Wake-up-Lateness, Finish-Deadline und Rebase. NET-00 besitzt bereits Packet/Command/Snapshot Trace; hier wird ausschließlich die Server-Runtime-Zeitdomäne ergänzt.

**Technische Umsetzung:**

- [ ] Monotone scheduledStart, actualStart und completion pro Pulse mit Tick/Epoch erfassen. <!-- c2c81562-68a1-5b4d-8680-206bf10a9add -->
- [ ] Work Time, Start Lateness, Deadline Miss und Rebase Count/Duration getrennt berechnen; CPU-Zeit separat. <!-- 9a3e0f9c-a908-554b-ba9a-934f55706416 -->
- [ ] Histograms mit festen Einheiten, Overflow-Bucket und 64-bit Zählern; Perzentile nicht mitteln. <!-- 8c85001b-d08b-5b08-af02-5ff86df6c180 -->
- [ ] Bestehendes MATCH_STATS-Format als kompatible Zusammenfassung erhalten und strukturierten Export hinzufügen. <!-- 3fe7642e-650b-5796-a0cd-dd9d8c28e843 -->
- [ ] Injizierte Clock mit künstlichem Wake-up-Jitter und Work Overrun testen. <!-- a8f0bfc4-2432-5d2b-a0e4-3cf8d2cf7bd1 -->

**Abnahme:** SRV-T03/T04/T05: Clock-Trace erklärt verspäteten Start auch bei kurzer Work Time; historische und neue Messwerte bleiben getrennt.

**Abhängigkeiten:** ENG · P0 | NET-00 · NET-P01 · Packet-/Command-/Snapshot-Trace und Network-Metriken etablieren

**Quellen (gepinnt):**
- [game/src/net/FacilityMatch.cpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/net/FacilityMatch.cpp)
- [engine/src/core/Application.cpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/core/Application.cpp)
- [engine/src/core/FixedStep.cpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/core/FixedStep.cpp)
- [engine/src/core/Log.cpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/core/Log.cpp)

**Status:** geplant; keine Implementierung, neuer Test oder Hardware-Nachweis. Audit 06.12.2026; Engine b1d639714f68d0d472e1cf8e9c56786522a390ef / Game 2abcee7e51987c221c7bb60c9b6f2874d54ce116; Consumer-Pin 4957f2de14a10a8a49c74bc18d77e3904e5375bf vor Integration prüfen.

`5bb76e9b-8568-52e9-8fd7-4b501b543110` · `Novacore` · `dedicated-server` · `SRV-00` · `aaa-plan`
<!-- Nexus ef04bd7c-c4a1-533b-b043-cf029ed5ca1b | 2026-12-06T06:48:59.410Z | 2026-12-06T06:48:59.410Z -->

<a name="eng-a91d1c42"></a>

## ENG · P0 | SRV-01 · SRV-P02a · Novacore Server-Scaffold als tickbasierten Headless Smoke korrigieren

**Offen** · Priorität `high` · Stufe 1 · [02 · NovaCore Engine · Roadmap & Architecture](../reference/Roadmap.md)

**Voraussetzungen**  Keine eingetragen

**Direkte Folgeaufgaben**  [ENG · SRV-P02b · Generische Dedicated Runtime mit Simulation Delegate entwickeln](#eng-ecf5761f) · [ENG · SRV-P02c · Absoluten Fixed-Tick Scheduler mit bounded Catch-up entwickeln](#eng-8755321e) · [ENG · SRV-P05a · Engine Target-Abhängigkeiten und Server-only Build-Grenzen schneiden](#eng-3e317ec3)

**Bestand / Quellcode:** DedicatedServerApp überschreibt isHeadless nicht; Application yieldet standardmäßig. maxFrames=120 begrenzt Render-/Loop-Frames statt Simulationsticks. ServerWorld::tick zählt nur Ticks. Nicht mit dem funktionierenden Nemisis-Host verwechseln.

**Technische Umsetzung:**

- [ ] Headless-Vertrag explizit machen und CPU-Busy-Loop vermeiden. <!-- 6e6e1571-d7ac-591b-bf9c-bc56ac0bcaac -->
- [ ] Smoke auf exakt N bestätigte Ticks statt Frame Count ausrichten; Forever-Pfad separat prüfen. <!-- cd8e6eb3-a7ab-5db5-be96-550391f028f0 -->
- [ ] Startup/Shutdown und Fehlercodes prüfen; keine Socket-/Match-Funktion als bereits vorhanden ausgeben. <!-- 931ae348-17df-57a2-acfd-df3f615f84d0 -->
- [ ] FixedStep-Contract und injizierbare Clock für schnelle Unit Tests nutzen. <!-- c1d4392e-1fe0-582c-9d1a-ad0645dd28dc -->
- [ ] Bestehende Application-Consumer inklusive MOV Pre-Simulation-Input nicht regressieren. <!-- da950143-2111-598a-a5b7-617807d529cb -->

**Abnahme:** SRV-T01/T02: nachweislich genau definierte Ticks, kein Renderer erforderlich, sauberer Exit; Scaffold bleibt Sample, bis echte Runtime angebunden ist.

**Abhängigkeiten:** Keine zusätzliche Task-Abhängigkeit; bestehende Replays und Contracts erhalten.

**Quellen (gepinnt):**
- [server/src/main.cpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/server/src/main.cpp)
- [engine/src/net/Server.cpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/net/Server.cpp)
- [engine/include/novacore/net/Server.hpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/include/novacore/net/Server.hpp)
- [engine/src/core/Application.cpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/core/Application.cpp)
- [engine/include/novacore/core/Application.hpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/include/novacore/core/Application.hpp)

**Status:** geplant; keine Implementierung, neuer Test oder Hardware-Nachweis. Audit 06.12.2026; Engine b1d639714f68d0d472e1cf8e9c56786522a390ef / Game 2abcee7e51987c221c7bb60c9b6f2874d54ce116; Consumer-Pin 4957f2de14a10a8a49c74bc18d77e3904e5375bf vor Integration prüfen.

`a91d1c42-93f8-5b1e-babf-34e97437d25a` · `Novacore` · `dedicated-server` · `SRV-01` · `aaa-plan`
<!-- Nexus 0b58185e-b7e8-57dc-bc8f-738446fe34ba | 2026-12-06T06:48:59.410Z | 2026-12-06T06:48:59.410Z -->

<a name="eng-ecf5761f"></a>

## ENG · P0 | SRV-01 · SRV-P02b · Generische Dedicated Runtime mit Simulation Delegate entwickeln

**Offen** · Priorität `high` · Stufe 4 · [02 · NovaCore Engine · Roadmap & Architecture](../reference/Roadmap.md)

**Voraussetzungen**  [ENG · SRV-P02a · Novacore Server-Scaffold als tickbasierten Headless Smoke korrigieren](#eng-a91d1c42) · [ENG · SRV-P01a · Deadline-, Tick- und Clock-Telemetrie definieren](#eng-5bb76e9b) · [ENG · Schmales Transport Interface mit Local/InMemory/Test Backends](NET.md#eng-168fbc87)

**Direkte Folgeaufgaben**  [NEM · SRV-P03a · HostedRound mechanisch in Runtime-, Match- und Transport-Verantwortungen schneiden](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/SRV.md#nem-d028d569) · [ENG · SRV-P06a · Isolierte MatchInstance und immutable Simulation Snapshots definieren](#eng-eaff4db6) · [ENG · SRV-P03b · Process-, Match- und Session-Lifecycle mit validierten Transitionen trennen](#eng-446cbe16) · [ENG · SRV-P03e · Stop-Token, Drain und RAII-Shutdown-Vertrag implementieren](#eng-cbdaae7b)

**Bestand / Quellcode:** Extrahiere schmale wiederverwendbare Runtime aus dem realen HostedRound. Kein Big-Bang-Rewrite und keine zweite NET-Transportarchitektur. Der Engine-Sample-Server und Nemisis sollen dieselben Runtime-Verträge nutzen.

**Technische Umsetzung:**

- [ ] DedicatedRuntime und IServerSimulation mit initialize, simulate, health, shutdown als versionierten Vertrag definieren. <!-- a509bc02-e099-5921-a124-af9a1df9fc70 -->
- [ ] ServerTickContext mit Match ID, Revision, Tick, dt und monotone Scheduled/Actual Start definieren. <!-- b32ad3a7-34ab-5661-b067-9887897e258c -->
- [ ] IO-/Command-Input über NET Interface, Result-/Diagnostics-Ausgänge über begrenzte Queues anbinden. <!-- 636f4c20-0043-5348-9184-53d778d2c941 -->
- [ ] Fehler bei Startup, Running und Shutdown typisieren; RAII-Lifetime explizit definieren. <!-- bcb3bd4d-3304-51e4-8637-dbe6e688305b -->
- [ ] Engine Sample und InMemory Fake Simulation über denselben Loop testen. <!-- 2dc76111-b77e-50a5-8028-2c149ac8c8d5 -->

**Abnahme:** SRV-T01/T02/T06: Sample und echter Consumer ohne Renderframe-Abhängigkeit, reproduzierbarer Runtime-Lifecycle.

**Abhängigkeiten:** ENG · P0 · SRV-01 · Novacore Server-Scaffold als tickbasierten Headless Smoke korrigieren; ENG · P0 · SRV-00 · Deadline-, Tick- und Clock-Telemetrie definieren; ENG · P0 | NET-02 · Schmales Transport Interface mit Local/InMemory/Test Backends

**Quellen (gepinnt):**
- [server/src/main.cpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/server/src/main.cpp)
- [engine/include/novacore/net/Server.hpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/include/novacore/net/Server.hpp)
- [engine/src/core/Application.cpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/core/Application.cpp)
- [engine/src/core/FixedStep.cpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/core/FixedStep.cpp)
- [game/src/net/FacilityMatch.cpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/net/FacilityMatch.cpp)

**Status:** geplant; keine Implementierung, neuer Test oder Hardware-Nachweis. Audit 06.12.2026; Engine b1d639714f68d0d472e1cf8e9c56786522a390ef / Game 2abcee7e51987c221c7bb60c9b6f2874d54ce116; Consumer-Pin 4957f2de14a10a8a49c74bc18d77e3904e5375bf vor Integration prüfen.

**CORE Consumer-Ergänzung · 06.12.2026:** Core sichere Service-/Stop-Lifetime und generische Systemphasen verwenden; Dedicated Simulation Delegate bleibt SRV, kein Renderloop.

**Weitere Teilschritte**

- [ ] Core sichere Service-/Stop-Lifetime und generische Systemphasen verwenden; Dedicated Simulation Delegate bleibt SRV, kein Renderloop. <!-- 87e876df-8759-52e6-976c-5957801c5f5d -->

`ecf5761f-451a-58a4-b732-7599166b1a65` · `Novacore` · `dedicated-server` · `SRV-01` · `aaa-plan`
<!-- Nexus 35bb4ce3-7652-5636-9900-69689b3db560 | 2026-12-06T06:48:59.410Z | 2026-12-06T11:26:50.395Z -->

<a name="eng-8755321e"></a>

## ENG · P0 | SRV-02 · SRV-P02c · Absoluten Fixed-Tick Scheduler mit bounded Catch-up entwickeln

**Offen** · Priorität `high` · Stufe 3 · [02 · NovaCore Engine · Roadmap & Architecture](../reference/Roadmap.md)

**Voraussetzungen**  [ENG · SRV-P01a · Deadline-, Tick- und Clock-Telemetrie definieren](#eng-5bb76e9b) · [ENG · SRV-P02a · Novacore Server-Scaffold als tickbasierten Headless Smoke korrigieren](#eng-a91d1c42) · [ENG · CORE-P04a · Fixed-Step-Konfiguration und Clock-Eingaben endlich und begrenzt validieren](CORE.md#eng-a4d78ba3)

**Direkte Folgeaufgaben**  [ENG · SRV-P07a · Gemeinsames Simulation Timing Profile mit Sekunden-zu-Ticks-Vertrag](#eng-6579f5ae) · [NEM · SRV-P02d · Host-Überlastungs- und Deadline-Recovery-Policy anbinden](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/SRV.md#nem-7ac8578b) · [ENG · SRV-P05g · Server Runtime-, Scheduler- und unabhängige SDK-/Package-Gates abnehmen](#eng-e6e28aaf)

**Bestand / Quellcode:** Heute stepTime = ns(1e9/60), sleep_until(next); next wird bei Rückstand größer vier Intervalle relativ zu start neu gesetzt. Die verlorene Wall-Clock-Zeit wird nicht eigens protokolliert. Match Timer zählt tatsächlich ausgeführte Ticks.

**Technische Umsetzung:**

- [ ] Absolute monotone Deadlines und rationale Tickperioden mit begrenztem Rundungsfehler definieren. <!-- c2f40ce3-8ae7-5aa2-9b2c-bf451c1d12e2 -->
- [ ] Fake-Clock Tests für normal, spät, Mehrfachstall, Sleep-Overshoot und Deadline-Rebase schreiben. <!-- 2725e5b0-3303-58d9-8a58-97c67d27e5d9 -->
- [ ] Catch-up pro Zeitfenster begrenzen; niemals dt vergrößern oder gameplay-kritische Ticks still überspringen. <!-- 23877754-292a-5ec4-8c5d-1fe8a7ded8b8 -->
- [ ] Rebase-Grund, verlorene Zeit, tatsächliche Ticks und Wall-Clock-Matchdauer protokollieren. <!-- 1903ad26-c669-55ec-a874-b4b041d2e9ee -->
- [ ] Explizite Policy für Server Shutdown und neue Round Epoch mit Clock-Reset testen. <!-- f8982b7f-c012-5228-9f11-a281ca4c8b24 -->

**Abnahme:** SRV-T02–05: gleiche Fixed-Tick-Simulation bei injiziertem Jitter; begrenzter Catch-up und jede Zeitabweichung sichtbar.

**Abhängigkeiten:** ENG · P0 · SRV-00 · Deadline-, Tick- und Clock-Telemetrie definieren; ENG · P0 · SRV-01 · Novacore Server-Scaffold als tickbasierten Headless Smoke korrigieren

**Quellen (gepinnt):**
- [game/src/net/FacilityMatch.cpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/net/FacilityMatch.cpp)
- [engine/src/core/FixedStep.cpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/core/FixedStep.cpp)
- [engine/src/core/Application.cpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/core/Application.cpp)
- [engine/include/novacore/core/Application.hpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/include/novacore/core/Application.hpp)

**Status:** geplant; keine Implementierung, neuer Test oder Hardware-Nachweis. Audit 06.12.2026; Engine b1d639714f68d0d472e1cf8e9c56786522a390ef / Game 2abcee7e51987c221c7bb60c9b6f2874d54ce116; Consumer-Pin 4957f2de14a10a8a49c74bc18d77e3904e5375bf vor Integration prüfen.

**CORE Consumer-Ergänzung · 06.12.2026:** CORE-01 finite dt und fake clock validation nutzen; SRV bleibt Owner für absolute deadlines, bounded catch-up und overload policy; keine zweite Server Clock.

**Weitere Teilschritte**

- [ ] CORE-01 finite dt und fake clock validation nutzen; SRV bleibt Owner für absolute deadlines, bounded catch-up und overload policy; keine zweite Server Clock. <!-- 418fd224-d597-5fce-87be-328ffaf484ca -->

`8755321e-6434-56e8-82ad-76dd8bbfb8d1` · `Novacore` · `dedicated-server` · `SRV-02` · `aaa-plan`
<!-- Nexus 42ecbc18-0315-5e09-9299-8ab5cebf4eab | 2026-12-06T06:48:59.410Z | 2026-12-06T11:26:50.395Z -->

<a name="eng-6579f5ae"></a>

## ENG · P0 | SRV-02 · SRV-P07a · Gemeinsames Simulation Timing Profile mit Sekunden-zu-Ticks-Vertrag

**Offen** · Priorität `high` · Stufe 18 · [02 · NovaCore Engine · Roadmap & Architecture](../reference/Roadmap.md)

**Voraussetzungen**  [ENG · SRV-P02c · Absoluten Fixed-Tick Scheduler mit bounded Catch-up entwickeln](#eng-8755321e) · [ENG · Fixed-Tick-, Substep- und Physics-Snapshot-Scheduler evaluieren](PHY.md#eng-1986e358) · [ENG · MOV-P07a · Versioniertes, validiertes Movement Profile Asset definieren](MOV.md#eng-baf0d5d9) · [ENG · Fractional Simulation Time und gemeinsame Presentation-/Command-Zeitreferenzen](NET.md#eng-f8cab6ad)

**Direkte Folgeaufgaben**  [NEM · SRV-P06b · Nemisis advanceMatch an einen deterministischen Tick-Systemgraph anbinden](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/SRV.md#nem-b86f2ba5) · [NEM · SRV-P08c · CPU Scheduling und Multi-Process Capacity Benchmark durchführen](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/SRV.md#nem-923f7317) · [ENG · ANM-P09a · Reduzierten Headless Gameplay-Pose-Compiler und Sampler bereitstellen](ANM.md#eng-082833bf) · [NEM · GPL-P04b · Zeitabhängige virtuelle Equipment-Aktionen an gemeinsamen Tick-Vertrag anbinden](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/GPL.md#nem-9f077ee5) · [ENG · GPL-P05c · Bounded Gameplay Effects, Lifetime und Stacking implementieren](GPL.md#eng-b4d49799) · [ENG · GPL-P06a · Allgemeinen Ability Lifecycle mit validierten Activation Results entwickeln](GPL.md#eng-d645a23c) · [ENG · AUD-P04b · Sample Clock und blockgenaues Audio Scheduling entwickeln](AUD.md#eng-6f69b357)

**Bestand / Quellcode:** 60 Hz ist in Host, CLI-Duration, Movement dt, Rewind, Respawn, Codec und Presentation verteilt. 90 Respawn-Ticks entsprechen aktuell 1,5 s; 12 Rewind-Ticks 200 ms. Tickrate-Wechsel darf die Gameplay-Dauer nicht unbemerkt ändern.

**Technische Umsetzung:**

- [ ] Alle festen 60-/1/60-Werte sowie durationTicks, Rewind, Respawn und Snapshot-Takte inventarisieren. <!-- 772d62f8-b0da-5ec6-9a63-f303b4b6f76e -->
- [ ] SimulationProfile mit Tickrate, Snapshot Rate, Duration-Konvertierung und Rundungsregeln definieren. <!-- 4a335f92-20d6-52a9-b9d6-4fc87fdae921 -->
- [ ] PHY-Substeps, MOV-Cooldowns und NET-Fractional Time auf denselben Zeitvertrag referenzieren. <!-- 08dd560a-1ae7-5740-92df-992618bfa283 -->
- [ ] 60-Hz-Verhalten zunächst erhalten; 90/120/128 nur getrennte benchmarkbare Profile, keine Live-Rate-Änderung. <!-- 296f6eaa-dee5-5e50-bcba-14db5e6bd115 -->
- [ ] Codec/Presentation/Timer-Negativtests für inkompatible Rate und Duration-Rundung ergänzen. <!-- f491db9b-7845-5498-bc18-ece2c6949b46 -->

**Abnahme:** SRV-T02/T06/T20: gleiche beabsichtigte Zeitdauern je Profil; Rate und Revisionsfingerprint geprüft.

**Abhängigkeiten:** ENG · P0 · SRV-02 · Absoluten Fixed-Tick Scheduler mit bounded Catch-up entwickeln; ENG · P1 | PHY-08 · Fixed-Tick-, Substep- und Physics-Snapshot-Scheduler evaluieren; ENG · P0 | MOV-09 · MOV-P07a · Versioniertes, validiertes Movement Profile Asset definieren; ENG · P0 | NET-04 · Fractional Simulation Time und gemeinsame Presentation-/Command-Zeitreferenzen

**Quellen (gepinnt):**
- [game/src/net/FacilityMatch.cpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/net/FacilityMatch.cpp)
- [game/src/net/MatchCommandLine.cpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/net/MatchCommandLine.cpp)
- [game/src/net/MatchRules.cpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/net/MatchRules.cpp)
- [game/include/nemisis/net/MatchRules.hpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/include/nemisis/net/MatchRules.hpp)
- [game/include/nemisis/net/RemoteMatchPlayback.hpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/include/nemisis/net/RemoteMatchPlayback.hpp)
- [game/src/net/FacilityMatchCodec.cpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/net/FacilityMatchCodec.cpp)
- [game/src/net/GameAppMatch.cpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/net/GameAppMatch.cpp)

**Status:** geplant; keine Implementierung, neuer Test oder Hardware-Nachweis. Audit 06.12.2026; Engine b1d639714f68d0d472e1cf8e9c56786522a390ef / Game 2abcee7e51987c221c7bb60c9b6f2874d54ce116; Consumer-Pin 4957f2de14a10a8a49c74bc18d77e3904e5375bf vor Integration prüfen.

**GPL-Consumer-Vertrag (06.12.2026, geplant):** GPL Action-/Ability-/Effect-Zeitwerte aus gemeinsamem Timing Profile; Rundung und Lifetime-Policy explizit.

**CORE Consumer-Ergänzung · 06.12.2026:** Core TickContext und time domain Verträge mit diesem kanonischen Timing Profile koppeln; Sekunden-zu-Ticks und SRV/NET/MOV-Semantik nicht duplizieren.

**AUD-Integration (06.12.2026; offen):** Simulation Tick Time, Presentation Time und Audio Sample Clock als verschiedene Zeitdomänen führen.
Kanonische Audio-Consumer: ENG · P0 | AUD-03 · AUD-P04b · Sample Clock und blockgenaues Audio Scheduling entwickeln (Task 6f69b357-a3a5-5871-8781-32c17a8dcdd6). Bestehende fachliche Ownership und Status unverändert; dies ist keine zusätzliche harte Voraussetzung für frühere Teilabnahmen.

**Weitere Teilschritte**

- [ ] GPL Action-/Ability-/Effect-Zeitwerte aus gemeinsamem Timing Profile; Rundung und Lifetime-Policy explizit. <!-- 42af3b69-c2c4-5a74-99d0-56f491f231c2 -->
- [ ] Core TickContext und time domain Verträge mit diesem kanonischen Timing Profile koppeln; Sekunden-zu-Ticks und SRV/NET/MOV-Semantik nicht duplizieren. <!-- 751c90f7-7016-555f-b984-fabc9b7fe12e -->
- [ ] AUD-Integration: Simulation Tick Time, Presentation Time und Audio Sample Clock als verschiedene Zeitdomänen führen. <!-- d6f1bab1-542c-5642-bb50-ab5ccee3c912 -->

`6579f5ae-d231-5984-a90f-af455fa77e7f` · `Novacore` · `dedicated-server` · `SRV-02` · `aaa-plan`
<!-- Nexus 3f7f8101-1687-5df2-b370-ecde58c092ba | 2026-12-06T06:48:59.410Z | 2026-12-06T16:09:41.713Z -->

<a name="eng-eaff4db6"></a>

## ENG · P0 | SRV-03 · SRV-P06a · Isolierte MatchInstance und immutable Simulation Snapshots definieren

**Offen** · Priorität `high` · Stufe 19 · [02 · NovaCore Engine · Roadmap & Architecture](../reference/Roadmap.md)

**Voraussetzungen**  [ENG · Collider Store, generative Handles und World-Revisionsverträge entwickeln](PHY.md#eng-7e494cde) · [ENG · Canonical Physics State, deterministische Hashes und historische Query-Snapshots](PHY.md#eng-146543f4) · [ENG · Typisierte Asset Handles, Revisionen und CPU-Leases entwickeln](AST.md#eng-dd651d0b) · [ENG · SRV-P02b · Generische Dedicated Runtime mit Simulation Delegate entwickeln](#eng-ecf5761f) · [ENG · CORE-P02a · World-übergreifende Entity-Referenzen und World Epoch absichern](CORE.md#eng-a709d97f)

**Direkte Folgeaufgaben**  [NEM · SRV-P06b · Nemisis advanceMatch an einen deterministischen Tick-Systemgraph anbinden](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/SRV.md#nem-b86f2ba5) · [ENG · SRV-P03b · Process-, Match- und Session-Lifecycle mit validierten Transitionen trennen](#eng-446cbe16) · [NEM · SRV-P06c · Autoritative Spawn- und Respawn-Validierung erweitern](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/SRV.md#nem-b346d109) · [ENG · SRV-P06d · Immutable Map Resource Cache und Warm-Load-Lifetime integrieren](#eng-1a12182e) · [ENG · SRV-P08a · Server Memory Scope, Allocator-Budgets und High-Water Telemetrie definieren](#eng-612691ea) · [ENG · GPL-P01b · Schmalen GameplayTickContext und gemeinsame System-Ports definieren](GPL.md#eng-fa7adce2)

**Bestand / Quellcode:** MatchArena bündelt Map, Collision, Motor, Gameplay-Definitionen und mutable Rewind History. Seriell wird History vor jeder Runde geleert. Parallele Instanzen dürfen keine mutable History oder Player States teilen.

**Technische Umsetzung:**

- [ ] MatchInstanceId/Epoch und eigenen mutable Scope für Player, Bodies, Commands, History und Events definieren. <!-- 9faea6d2-236e-51df-b652-6018ade6230f -->
- [ ] Map Asset Lease von veränderlicher Simulation World und Lobby-/Peer-State trennen. <!-- 1c4e8950-4be3-58d5-84d2-3e797ffee16c -->
- [ ] Expliziten World Mutation Owner und read-only Snapshot Publish/Retention-Vertrag implementieren. <!-- b8dabc31-33b3-5c22-89d8-cf5938112a1f -->
- [ ] Generational Handles und World Revision aus PHY/NET übernehmen; keine zweite ECS entwickeln. <!-- 9cfad324-8cd6-5509-9a4f-97efb2bd30ec -->
- [ ] Zwei Instanzen derselben Map auf getrennte Scores, Life IDs, History und Ressourcen testen. <!-- ea672b1c-35d6-5c70-9288-e05b149b7cbd -->

**Abnahme:** SRV-T12/T17/T22: keine Cross-Match-Mutation, alte History kann neue Instanz nicht beeinflussen.

**Abhängigkeiten:** ENG · P0 | PHY-02 · Collider Store, generative Handles und World-Revisionsverträge entwickeln; ENG · P0 | PHY-09 · Canonical Physics State, deterministische Hashes und historische Query-Snapshots; ENG · P0 | AST-07 · Typisierte Asset Handles, Revisionen und CPU-Leases entwickeln; ENG · P0 · SRV-01 · Generische Dedicated Runtime mit Simulation Delegate entwickeln

**Quellen (gepinnt):**
- [game/include/nemisis/net/MatchRules.hpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/include/nemisis/net/MatchRules.hpp)
- [game/src/net/FacilityMatch.cpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/net/FacilityMatch.cpp)
- [game/include/nemisis/net/FacilityMatch.hpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/include/nemisis/net/FacilityMatch.hpp)
- [engine/include/novacore/ecs/World.hpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/include/novacore/ecs/World.hpp)

**Status:** geplant; keine Implementierung, neuer Test oder Hardware-Nachweis. Audit 06.12.2026; Engine b1d639714f68d0d472e1cf8e9c56786522a390ef / Game 2abcee7e51987c221c7bb60c9b6f2874d54ce116; Consumer-Pin 4957f2de14a10a8a49c74bc18d77e3904e5375bf vor Integration prüfen.

**CORE Consumer-Ergänzung · 06.12.2026:** WorldId/Epoch und Core immutable state/lease conventions für MatchInstance verwenden; Map Cache/Match ownership bleibt SRV.

**Weitere Teilschritte**

- [ ] WorldId/Epoch und Core immutable state/lease conventions für MatchInstance verwenden; Map Cache/Match ownership bleibt SRV. <!-- 62d6c248-b106-5c45-8f47-655cf6862b01 -->

`eaff4db6-77fb-51f0-b662-9ae71a033ac2` · `Novacore` · `dedicated-server` · `SRV-03` · `aaa-plan`
<!-- Nexus a29763cc-22da-5a10-9dec-39d5743db2e1 | 2026-12-06T06:48:59.410Z | 2026-12-06T11:26:50.395Z -->

<a name="eng-446cbe16"></a>

## ENG · P0 | SRV-04 · SRV-P03b · Process-, Match- und Session-Lifecycle mit validierten Transitionen trennen

**Offen** · Priorität `high` · Stufe 20 · [02 · NovaCore Engine · Roadmap & Architecture](../reference/Roadmap.md)

**Voraussetzungen**  [ENG · SRV-P02b · Generische Dedicated Runtime mit Simulation Delegate entwickeln](#eng-ecf5761f) · [ENG · SRV-P06a · Isolierte MatchInstance und immutable Simulation Snapshots definieren](#eng-eaff4db6)

**Direkte Folgeaufgaben**  [NEM · SRV-P04a · Allocation-, Lobby- und Ready-Deadlines ergänzen](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/SRV.md#nem-a6cd608d) · [NEM · SRV-P04b · Match Roster, Slot Reservation und Team-Zuordnung validieren](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/SRV.md#nem-7fc66a8b) · [NEM · SRV-P04c · Playing Disconnect und Reconnect als Match-Policy integrieren](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/SRV.md#nem-8c137f18) · [NEM · SRV-P03c · Immutable Match Result und terminale Zustandszustellung definieren](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/SRV.md#nem-fc773f4e) · [ENG · SRV-P03d · Server Health, Readiness und Simulation Liveness definieren](#eng-a324c1a7) · [ENG · SRV-P03e · Stop-Token, Drain und RAII-Shutdown-Vertrag implementieren](#eng-cbdaae7b) · [NEM · AUD-P02d · Audio-World-/Life-Reset und alte Voice-Lifetimes kontrollieren](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/AUD.md#nem-7ed6d641)

**Bestand / Quellcode:** MatchPhase besitzt Waiting, Playing, Finished. Prozesszustand, Allocation, Drain und Health sind keine getrennten Zustandsdimensionen. Aktuelle Rotation erstellt neue HostedRound auf demselben Socket.

**Technische Umsetzung:**

- [ ] Process State Booting/Loading/Ready/Allocated/Draining/Stopped und Match-State separat definieren. <!-- ed4e7288-e56f-5107-a4a7-520279d8731a -->
- [ ] Transitionen mit Epoch, Reason, Tick und monotone Time veröffentlichen. <!-- f3863a56-1714-5a3b-8e71-233f6ae1c50e -->
- [ ] Waiting stoppt Match Clock; Playing friert Manifest; Finished wird immutable. <!-- 70340b95-abea-5b15-a39a-90539459df2e -->
- [ ] Warmup/Countdown/Overtime nur als konfigurierbare spätere Policies, keine ungefragte Gameplay-Änderung. <!-- 6a2f4458-ee5e-5e74-83ba-0bb6fdc9c3f4 -->
- [ ] Lifecycle-Invarianten und verbotene Übergänge per State-Machine-Tests prüfen. <!-- d69ffedd-aaf2-5da6-b5b7-dd77d0b85981 -->

**Abnahme:** SRV-T08/T09/T12/T17: jeder Zustandswechsel nachvollziehbar; kein alter Round-State oder doppelter Start.

**Abhängigkeiten:** ENG · P0 · SRV-01 · Generische Dedicated Runtime mit Simulation Delegate entwickeln; ENG · P0 · SRV-03 · Isolierte MatchInstance und immutable Simulation Snapshots definieren

**Quellen (gepinnt):**
- [game/src/net/FacilityMatch.cpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/net/FacilityMatch.cpp)
- [game/include/nemisis/net/FacilityMatch.hpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/include/nemisis/net/FacilityMatch.hpp)
- [engine/include/novacore/net/Server.hpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/include/novacore/net/Server.hpp)
- [game/src/net/MatchCommandLine.cpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/net/MatchCommandLine.cpp)

**Status:** geplant; keine Implementierung, neuer Test oder Hardware-Nachweis. Audit 06.12.2026; Engine b1d639714f68d0d472e1cf8e9c56786522a390ef / Game 2abcee7e51987c221c7bb60c9b6f2874d54ce116; Consumer-Pin 4957f2de14a10a8a49c74bc18d77e3904e5375bf vor Integration prüfen.

**AUD-Integration (06.12.2026; offen):** World-/Match-Scope-Ende erzeugt Audio Cancellation/Retire, keine Device-Arbeit auf dem Server.
Kanonische Audio-Consumer: NEM · P0 | AUD-01 · AUD-P02d · Audio-World-/Life-Reset und alte Voice-Lifetimes kontrollieren (Task 7ed6d641-5b82-550e-86a3-3dbaa6d6e257). Bestehende fachliche Ownership und Status unverändert; dies ist keine zusätzliche harte Voraussetzung für frühere Teilabnahmen.

**Weitere Teilschritte**

- [ ] AUD-Integration: World-/Match-Scope-Ende erzeugt Audio Cancellation/Retire, keine Device-Arbeit auf dem Server. <!-- 25b4d3d2-12aa-5a2e-95de-f3a774f3ff17 -->

`446cbe16-3e2b-571c-87e9-4d60c2c1c71c` · `Novacore` · `dedicated-server` · `SRV-04` · `aaa-plan`
<!-- Nexus 197e9521-21fb-5b3e-af3a-9e16d172ec79 | 2026-12-06T06:48:59.410Z | 2026-12-06T16:09:41.713Z -->

<a name="eng-2ccbe5de"></a>

## ENG · P1 | SRV-04 · SRV-P04d · Bounded Result Outbox und idempotente Übergabe vorbereiten

**Offen** · Priorität `mid` · Stufe 24 · [02 · NovaCore Engine · Roadmap & Architecture](../reference/Roadmap.md)

**Voraussetzungen**  [NEM · SRV-P03c · Immutable Match Result und terminale Zustandszustellung definieren](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/SRV.md#nem-fc773f4e)

**Direkte Folgeaufgaben**  [NEM · SRV-P04e · Runtime-Failure-Klassifikation und begrenzte Management-Hooks integrieren](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/SRV.md#nem-9edfc2fb) · [NEM · SRV-P01c · Server Production Readiness, Capacity/Soak/Recovery und Owner-Gates abnehmen](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/SRV.md#nem-c9fdbf0f)

**Bestand / Quellcode:** Der vorhandene Host gibt MATCH_RESULT aus und verwirft danach die Runde. Die künftige persistente Result-Infrastruktur gehört außerhalb des Simulationsthreads; noch kein Account/Ranked-Backend voraussetzen.

**Technische Umsetzung:**

- [ ] Finalisierte Result Records transaktional an begrenzte persistente lokale Outbox übergeben. <!-- 9563a283-ef53-58d9-b109-302f9dfeb034 -->
- [ ] Idempotency Key aus Match Identity und Version; duplicate Submit liefert dasselbe logische Ergebnis. <!-- 148307e9-fafa-500c-afea-b0014b798de0 -->
- [ ] Retry mit begrenztem Backoff und eindeutiger Ack/Commit-Semantik; externe IO niemals im Tick. <!-- c7aa0755-65d5-53e8-8917-8b5711f28e84 -->
- [ ] Byte-/Age-Budget, Disk-Failure, Restart Recovery und Allocation-Stopp bei voller Outbox definieren. <!-- 67264ca6-328d-5afe-a21e-24fa6c1add35 -->
- [ ] Fake Result Service mit Offline-, duplicate- und crash-between-persist/ack-Szenarien prüfen. <!-- f1c0ad94-05f3-5986-a7ff-9e77e7d531e8 -->

**Abnahme:** SRV-T13/T14/T28: finalisierte Result Records nicht verloren oder doppelt logisch angewandt; konkrete Speichergrenzen dokumentieren.

**Abhängigkeiten:** NEM · P0 · SRV-04 · Immutable Match Result und terminale Zustandszustellung definieren

**Quellen (gepinnt):**
- [game/src/net/FacilityMatch.cpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/net/FacilityMatch.cpp)
- [engine/src/core/Log.cpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/core/Log.cpp)
- [game/include/nemisis/net/FacilityMatch.hpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/include/nemisis/net/FacilityMatch.hpp)

**Status:** geplant; keine Implementierung, neuer Test oder Hardware-Nachweis. Audit 06.12.2026; Engine b1d639714f68d0d472e1cf8e9c56786522a390ef / Game 2abcee7e51987c221c7bb60c9b6f2874d54ce116; Consumer-Pin 4957f2de14a10a8a49c74bc18d77e3904e5375bf vor Integration prüfen.

`2ccbe5de-f5c1-52b3-8232-db7251f65199` · `Novacore` · `dedicated-server` · `SRV-04` · `aaa-plan`
<!-- Nexus da3e6e88-4185-5de4-bb5d-6cb0379f82b4 | 2026-12-06T06:48:59.410Z | 2026-12-06T06:48:59.410Z -->

<a name="eng-3e317ec3"></a>

## ENG · P1 | SRV-05 · SRV-P05a · Engine Target-Abhängigkeiten und Server-only Build-Grenzen schneiden

**Offen** · Priorität `mid` · Stufe 2 · [02 · NovaCore Engine · Roadmap & Architecture](../reference/Roadmap.md)

**Voraussetzungen**  [ENG · SRV-P02a · Novacore Server-Scaffold als tickbasierten Headless Smoke korrigieren](#eng-a91d1c42) · [HQ · Revisionsregister vor Consumer-Test aktualisieren](../../INTEGRATION.md#hq-3d61414d)

**Direkte Folgeaufgaben**  [NEM · SRV-P05b · Gameplay Eye Geometry von Camera Presentation isolieren](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/SRV.md#nem-666daea3) · [NEM · SRV-P05d · Eigenständiges Linux-x86-64 Release Package und Clean-Install-Test herstellen](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/SRV.md#nem-5668f6c4) · [ENG · SRV-P05g · Server Runtime-, Scheduler- und unabhängige SDK-/Package-Gates abnehmen](#eng-e6e28aaf) · [ENG · ANM-P09a · Reduzierten Headless Gameplay-Pose-Compiler und Sampler bereitstellen](ANM.md#eng-082833bf) · [ENG · CORE-P10a · Core-/ECS-Buildgrenzen und öffentliche Backend-Fassade vorbereiten](CORE.md#eng-6a0def20) · [ENG · AUD-P03c · Allgemeine AudioEngine-Fassade und Null-/Offline-Backend bereitstellen](AUD.md#eng-9ef30fbf) · [ENG · AUD-P01d · Audio Engine Contract-, Device- und Real-time-Soak-Gates abnehmen](AUD.md#eng-0ddfb433)

**Bestand / Quellcode:** Novacore::Engine ist ein statisches Sammel-Target mit Core/ECS/Assets/World/Animation/Render/Physics/Net. SDL/Vulkan lassen sich deaktivieren. Daraus allein folgt nicht, welche Objektdateien im finalen Binary landen. Jolt optional OFF; Adapter muss CPU-only bleiben.

**Technische Umsetzung:**

- [ ] CMake Target-Graph, Link Map und tatsächliche Laufzeitabhängigkeiten im Headless und Graphical Build vergleichen. <!-- 5a463c6e-121d-59a4-99c6-7dfca7e5227b -->
- [ ] Kleine Core/Net/Physics/Simulation/Server-Grenzen zunächst intern oder Object Libraries; Novacore::Engine kompatibel halten. <!-- 91e7bda0-3e6d-5ddb-b674-31b6d1bb3941 -->
- [ ] Server-only Release ohne SDL/Vulkan/Window/UI/Audio/GPU-Initialisierung nachweisen, CPU Gameplay-Pose erhalten. <!-- e3b33cb4-afa0-5e2d-b399-f42f40d45717 -->
- [ ] Optionales Jolt-Profil und Dependency-Versionen/FP-Vertrag mit PHY validieren. <!-- d6ed8e8d-ae74-54cd-9b80-bdf47878b143 -->
- [ ] Installed SDK Consumer, bestehende Sandbox/Studio/Game Targets und Cross-Platform Build-Gates regressieren. <!-- 71010290-a831-5ae8-b082-b7f091ccdb8d -->

**Abnahme:** SRV-T19/T20: nachweisbare Link-/Runtime-Isolation, keine API- oder Consumer-Regressions.

**Abhängigkeiten:** ENG · P0 · SRV-01 · Novacore Server-Scaffold als tickbasierten Headless Smoke korrigieren; HQ · P0 | Revisionsregister vor Consumer-Test aktualisieren

**Quellen (gepinnt):**
- [CMakeLists.txt](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/CMakeLists.txt)
- [CMakePresets.json](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/CMakePresets.json)
- [cmake/NovacoreConfig.cmake.in](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/cmake/NovacoreConfig.cmake.in)
- [cmake/FacilityMatch.cmake](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/cmake/FacilityMatch.cmake)
- [cmake/Physics.cmake](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/cmake/Physics.cmake)

**Status:** geplant; keine Implementierung, neuer Test oder Hardware-Nachweis. Audit 06.12.2026; Engine b1d639714f68d0d472e1cf8e9c56786522a390ef / Game 2abcee7e51987c221c7bb60c9b6f2874d54ce116; Consumer-Pin 4957f2de14a10a8a49c74bc18d77e3904e5375bf vor Integration prüfen.

**ANM Consumer-Ergänzung · 06.12.2026:** ANM: CPU Gameplay Pose/asset sampling bleibt headless verfügbar; Renderer/SDL/UI/GPU skinning und offline cooker aus Runtime dependency closure trennen.

**CORE Consumer-Ergänzung · 06.12.2026:** Core/ECS/IO Target-Slices und private Backend-Adapter mit bestehender SRV Headless-Build-Grenze abstimmen; Novacore::Engine und installed SDK erhalten. Kein paralleler Headless-Target-Rewrite.

**AUD-Integration (06.12.2026; offen):** Server-only Targets ohne Audio Device/SDK- oder PCM-Pflicht; semantische Event-Publication bleibt verfügbar.
Kanonische Audio-Consumer: ENG · P0 | AUD-02 · AUD-P03c · Allgemeine AudioEngine-Fassade und Null-/Offline-Backend bereitstellen (Task 9ef30fbf-447b-532b-94b1-aa47eaed69c6), ENG · P0 | AUD-12 · AUD-P01d · Audio Engine Contract-, Device- und Real-time-Soak-Gates abnehmen (Task 0ddfb433-fce7-5e75-868b-8f5a601a5fcb). Bestehende fachliche Ownership und Status unverändert; dies ist keine zusätzliche harte Voraussetzung für frühere Teilabnahmen.

**Weitere Teilschritte**

- [ ] ANM: CPU Gameplay Pose/asset sampling bleibt headless verfügbar; Renderer/SDL/UI/GPU skinning und offline cooker aus Runtime dependency closure trennen. <!-- 477c3ecf-867d-5b0f-950d-df0cd41ab444 -->
- [ ] Core/ECS/IO Target-Slices und private Backend-Adapter mit bestehender SRV Headless-Build-Grenze abstimmen; Novacore::Engine und installed SDK erhalten. Kein paralleler Headless-Target-Rewrite. <!-- e1256e52-8975-525c-aff5-6e870ec63008 -->
- [ ] AUD-Integration: Server-only Targets ohne Audio Device/SDK- oder PCM-Pflicht; semantische Event-Publication bleibt verfügbar. <!-- 4522e7ee-5378-5b4a-90e4-b5bd689193c1 -->

`3e317ec3-5ac9-51d7-b598-1eb206c7e811` · `Novacore` · `dedicated-server` · `SRV-05` · `aaa-plan`
<!-- Nexus 17d28122-0581-591c-860e-f9e30f525d2e | 2026-12-06T06:48:59.410Z | 2026-12-06T16:09:41.713Z -->

<a name="eng-1a12182e"></a>

## ENG · P1 | SRV-06 · SRV-P06d · Immutable Map Resource Cache und Warm-Load-Lifetime integrieren

**Offen** · Priorität `mid` · Stufe 20 · [02 · NovaCore Engine · Roadmap & Architecture](../reference/Roadmap.md)

**Voraussetzungen**  [ENG · SRV-P06a · Isolierte MatchInstance und immutable Simulation Snapshots definieren](#eng-eaff4db6) · [ENG · Typisierte Asset Handles, Revisionen und CPU-Leases entwickeln](AST.md#eng-dd651d0b) · [ENG · PHY-P07 · Dirty Static Sync, Native Shape Sharing und Batch Insert](PHY.md#eng-8c05be0c) · [ENG · PHY-P10a · Cooked Collision Shapes laden und World/Server anbinden](PHY.md#eng-f1fec137) · [ENG · Versionierte Asset-Packages und Client-/Server-Closure pilotieren](AST.md#eng-adb82a30)

**Direkte Folgeaufgaben**  [ENG · WLD-P04f · Immutable WorldResource und transaktionale WorldInstance-Instanziierung schneiden](WLD.md#eng-c345af49)

**Bestand / Quellcode:** runFacilityMatchServer hält pro Rotation-Map ein MatchArena-Objekt und preloads alle Maps. Bei großen gekochten Maps kann das teuer werden; mutable Rewind History darf nicht geteilt werden. AST Handles/Leases und PHY Shape Registry bleiben kanonisch.

**Technische Umsetzung:**

- [ ] MapSimulationAsset als immutable Shape-/BVH-/Spawn-/Surface-/Gameplay-Referenz definieren. <!-- 8bdea2fa-3303-599c-be52-742e10652f1b -->
- [ ] Aktuelles Match vollständig pinnen, optionale nächste Map warm laden; weitere Metadata vorab validieren. <!-- c42da413-9c96-57b2-967a-c6fb5e26743a -->
- [ ] Cold/Warm Load, Bytes, high-water und Cache Budget messen; kein Evict aktiver autoritativer Daten. <!-- c0322318-1b2d-56e2-b4c9-c11a868f8d9a -->
- [ ] Generational Asset Lease für History und dynamische Instanzen bis zu letzter Nutzung halten. <!-- 4cab1f70-7568-5451-b85a-4b0498cf2041 -->
- [ ] Rotation, zwei Instanzen einer Map, fehlende Daten, Cancel und Memory Pressure prüfen. <!-- b0d52d36-9624-51b2-8f54-ef557ef2f044 -->

**Abnahme:** SRV-T07/T17/T22/T24: keine veralteten Shape Handles, keine Cross-Match-History, begrenzte Cache Residency.

**Abhängigkeiten:** ENG · P0 · SRV-03 · Isolierte MatchInstance und immutable Simulation Snapshots definieren; ENG · P0 | AST-07 · Typisierte Asset Handles, Revisionen und CPU-Leases entwickeln; ENG · P0 | PHY-06 · PHY-P07 · Dirty Static Sync, Native Shape Sharing und Batch Insert; ENG · P1 | PHY-10 · PHY-P10a · Cooked Collision Shapes laden und World/Server anbinden; ENG · P0 | AST-06 · Versionierte Asset-Packages und Client-/Server-Closure pilotieren

**Quellen (gepinnt):**
- [game/src/net/FacilityMatch.cpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/net/FacilityMatch.cpp)
- [game/include/nemisis/net/MatchRules.hpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/include/nemisis/net/MatchRules.hpp)
- [game/src/dev/GreyboxWorld.cpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/dev/GreyboxWorld.cpp)
- [game/src/net/LoreMatchLayout.cpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/net/LoreMatchLayout.cpp)

**Status:** geplant; keine Implementierung, neuer Test oder Hardware-Nachweis. Audit 06.12.2026; Engine b1d639714f68d0d472e1cf8e9c56786522a390ef / Game 2abcee7e51987c221c7bb60c9b6f2874d54ce116; Consumer-Pin 4957f2de14a10a8a49c74bc18d77e3904e5375bf vor Integration prüfen.

World Deep Dive 06.12.2026 · Ergänzung (WLD, offen):
Immutable WorldResource/MapSimulationAsset plus separate WorldInstance, complete active gameplay pinned; visual residency independent.

**Weitere Teilschritte**

- [ ] Immutable WorldResource/MapSimulationAsset plus separate WorldInstance, complete active gameplay pinned; visual residency independent. <!-- 5af08740-8c23-58e6-a2f0-7a06683ab79a -->

`1a12182e-1fa2-5d60-800d-27f068d46be8` · `Novacore` · `dedicated-server` · `SRV-06` · `aaa-plan`
<!-- Nexus 5d2e9561-c22e-57ff-a94f-1d2aaf4c10ab | 2026-12-06T06:48:59.410Z | 2026-12-06T13:18:24.828Z -->

<a name="eng-612691ea"></a>

## ENG · P1 | SRV-06 · SRV-P08a · Server Memory Scope, Allocator-Budgets und High-Water Telemetrie definieren

**Offen** · Priorität `mid` · Stufe 20 · [02 · NovaCore Engine · Roadmap & Architecture](../reference/Roadmap.md)

**Voraussetzungen**  [ENG · SRV-P06a · Isolierte MatchInstance und immutable Simulation Snapshots definieren](#eng-eaff4db6) · [NEM · SRV-P01b · Server-Ressourcenbaseline und System-Slices erfassen](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/SRV.md#nem-9b86fe40) · [ENG · Physics Hot Data, Query Scratch und Batch-Queries benchmarken](PHY.md#eng-5fbcd0c4) · [ENG · NET-P08b · Field-level Deltas, Packetization und bounded Snapshot Buffers](NET.md#eng-1060967d) · [ENG · CORE-P07b · CPU Memory Domains und Tracking Resource als gemeinsame Basis etablieren](CORE.md#eng-68e98823) · [ENG · CORE-P07c · Bounded Tick-/Frame-/Worker Scratch und Pool-/Page-Verträge implementieren](CORE.md#eng-d4d6f9a2)

**Direkte Folgeaufgaben**  [ENG · SRV-P08b · Single-writer Server Job- und Snapshot-Publish-Vertrag evaluieren](#eng-fede2200) · [NEM · SRV-P08c · CPU Scheduling und Multi-Process Capacity Benchmark durchführen](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/SRV.md#nem-923f7317) · [ENG · GPL-P09d · Gameplay Runtime Hot Paths und bounded Ressourcenbudgets messen](GPL.md#eng-5b452559)

**Bestand / Quellcode:** Heute 12 Spieler, 64 Challenges, 13 History Slots, 120 Inputs/Peer, 1000 Histogram-Buckets. std::map pro Peer erzeugt Nodes; NET owns Command Buffer. Neue Worlds/History/Replication brauchen getrennte Byte- und Lifetime-Grenzen.

**Technische Umsetzung:**

- [ ] Persistent/Match/Tick/Worker/Packet/Immutable Asset Lifetime getrennt inventarisieren. <!-- 821a6aff-5cfd-5109-b9f0-7471daa8501b -->
- [ ] NET Receive Window und Snapshot Pools sowie PHY Scratch nutzen, keine parallelen Allocator-Systeme bauen. <!-- 05f50137-f586-53ec-9989-e5c5d16389c0 -->
- [ ] Ressourcen- und Allokations-Counter, RSS/PSS, Peak, Scratch-High-Water und History Bytes erfassen. <!-- ba8d509a-b9ef-517f-a652-851fbca50954 -->
- [ ] Per-match Cleanup nach Rotation, Stop und Failure nachweisen; Caches separat als begrenzt dokumentieren. <!-- 52bbbd01-fd81-5b04-87c1-50da8e1c1d2d -->
- [ ] Memory Pressure und Full Queue kontrolliert behandeln; keine Spielregeln im Failure-Pfad verändern. <!-- 2d319620-45f9-5096-8571-ae763a3e955a -->

**Abnahme:** SRV-T17/T23/T24: kein unerklärtes wachsendes Memory/Handle/Thread-Budget über wiederholte Matches.

**Abhängigkeiten:** ENG · P0 · SRV-03 · Isolierte MatchInstance und immutable Simulation Snapshots definieren; NEM · P0 · SRV-00 · Server-Ressourcenbaseline und System-Slices erfassen; ENG · P1 | PHY-08 · Physics Hot Data, Query Scratch und Batch-Queries benchmarken; ENG · P1 | NET-07 · NET-P08b · Field-level Deltas, Packetization und bounded Snapshot Buffers

**Quellen (gepinnt):**
- [game/src/net/FacilityMatch.cpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/net/FacilityMatch.cpp)
- [game/include/nemisis/net/MatchRules.hpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/include/nemisis/net/MatchRules.hpp)
- [engine/include/novacore/ecs/World.hpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/include/novacore/ecs/World.hpp)
- [engine/src/core/Log.cpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/core/Log.cpp)

**Status:** geplant; keine Implementierung, neuer Test oder Hardware-Nachweis. Audit 06.12.2026; Engine b1d639714f68d0d472e1cf8e9c56786522a390ef / Game 2abcee7e51987c221c7bb60c9b6f2874d54ce116; Consumer-Pin 4957f2de14a10a8a49c74bc18d77e3904e5375bf vor Integration prüfen.

**CORE Consumer-Ergänzung · 06.12.2026:** Server/Match Memory Domain konsumiert Core TrackingResource, Arena/worker scratch und bounded upstream; SRV definiert konkrete budgets/RSS/soak.

**Weitere Teilschritte**

- [ ] Server/Match Memory Domain konsumiert Core TrackingResource, Arena/worker scratch und bounded upstream; SRV definiert konkrete budgets/RSS/soak. <!-- 379e88af-0354-5515-a189-733a5955e75a -->

`612691ea-0183-5a3f-ba00-028a7c9f3d84` · `Novacore` · `dedicated-server` · `SRV-06` · `aaa-plan`
<!-- Nexus 334f7428-fcbe-5095-a869-1a332528a021 | 2026-12-06T06:48:59.410Z | 2026-12-06T11:26:50.395Z -->

<a name="eng-fede2200"></a>

## ENG · P1 | SRV-07 · SRV-P08b · Single-writer Server Job- und Snapshot-Publish-Vertrag evaluieren

**Offen** · Priorität `mid` · Stufe 21 · [02 · NovaCore Engine · Roadmap & Architecture](../reference/Roadmap.md)

**Voraussetzungen**  [NEM · SRV-P06b · Nemisis advanceMatch an einen deterministischen Tick-Systemgraph anbinden](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/SRV.md#nem-b86f2ba5) · [ENG · SRV-P08a · Server Memory Scope, Allocator-Budgets und High-Water Telemetrie definieren](#eng-612691ea) · [ENG · PHY-P09 · Thread-sichere Jolt Contact Capture und Job-System-Integration](PHY.md#eng-ad0bb793) · [ENG · Network Entity-/Component-Registry und versionierte Owner-/Remote-Schemas](NET.md#eng-eeca9008) · [ENG · NET-P08b · Field-level Deltas, Packetization und bounded Snapshot Buffers](NET.md#eng-1060967d) · [ENG · Fractional History Sampling und read-only Query Context integrieren](NET.md#eng-da76090b) · [NEM · NET-P09 · Gameplay-Hitbox-Rig/Gameplay-Pose als Match-Consumer integrieren](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/NET.md#nem-62c563a0) · [ENG · CORE-P08b · Job Dependencies, Scope, Cancellation und Completion sicher ausführen](CORE.md#eng-a02c2206) · [ENG · CORE-P06e · System Graph Execution, Parallel Batches und deterministischen Publish-Vertrag implementieren](CORE.md#eng-9f23abff)

**Direkte Folgeaufgaben**  [ENG · ANM-P08d · Actor-basierte Animation Jobs an gemeinsamen Core-Scheduler anbinden](ANM.md#eng-57ac8d86) · [ENG · GPL-P09d · Gameplay Runtime Hot Paths und bounded Ressourcenbudgets messen](GPL.md#eng-5b452559)

**Bestand / Quellcode:** Host serialisiert Receive, Simulation, Encoding und Send. ECS non-const getComponent kann über store<T>() neue Stores anlegen. Unkoordinierte parallele Lesezugriffe sind nicht automatisch sicher. PHY-Jolt-Jobs und NET Snapshot Contracts bleiben gemeinsame Basis.

**Technische Umsetzung:**

- [ ] Serial Baseline profilieren und nur belegte Engpässe parallelisieren. <!-- 76efb8f2-13b8-55db-b13c-ef7d3724cb0c -->
- [ ] Immutable Replication Snapshot für Encoding Jobs; World Mutation bleibt eindeutig seriell. <!-- 7bf73583-3569-55ca-a025-f29204c00689 -->
- [ ] Read-only historical queries und CPU Gameplay Pose mit expliziten Daten-/Scratch-Scopes ausführen. <!-- 72b067e9-8ece-58b2-a091-c4a0aa062c23 -->
- [ ] Gemeinsamen Core Scheduler nutzen, keine konkurrierenden Pool-Größen oder unkontrollierte Worker erzeugen. <!-- de040aa1-f46a-5632-92cc-2e8395a7279e -->
- [ ] Thread-Sanitizer soweit verfügbar, Replay Parity, Job Wait/CPU/Deadline und Worst-case Benchmarks ausführen. <!-- f8c1ef6e-58a4-5508-8357-e96c5bbbd257 -->

**Abnahme:** SRV-T20/T22/T23: messbarer Nutzen ohne Data Races, World-Mutation oder unkontrolliertes Scheduling; optionaler Fallback seriell.

**Abhängigkeiten:** NEM · P0 · SRV-03 · Nemisis advanceMatch an einen deterministischen Tick-Systemgraph anbinden; ENG · P1 · SRV-06 · Server Memory Scope, Allocator-Budgets und High-Water Telemetrie definieren; ENG · P1 | PHY-08 · PHY-P09 · Thread-sichere Jolt Contact Capture und Job-System-Integration; ENG · P1 | NET-07 · Network Entity-/Component-Registry und versionierte Owner-/Remote-Schemas; ENG · P1 | NET-07 · NET-P08b · Field-level Deltas, Packetization und bounded Snapshot Buffers; ENG · P1 | NET-09 · Fractional History Sampling und read-only Query Context integrieren; NEM · P1 | NET-10 · NET-P09 · Gameplay-Hitbox-Rig/Gameplay-Pose als Match-Consumer integrieren

**Quellen (gepinnt):**
- [game/src/net/FacilityMatch.cpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/net/FacilityMatch.cpp)
- [engine/include/novacore/ecs/World.hpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/include/novacore/ecs/World.hpp)
- [game/include/nemisis/net/MatchRules.hpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/include/nemisis/net/MatchRules.hpp)
- [game/src/net/MatchSimulation.cpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/net/MatchSimulation.cpp)

**Status:** geplant; keine Implementierung, neuer Test oder Hardware-Nachweis. Audit 06.12.2026; Engine b1d639714f68d0d472e1cf8e9c56786522a390ef / Game 2abcee7e51987c221c7bb60c9b6f2874d54ce116; Consumer-Pin 4957f2de14a10a8a49c74bc18d77e3904e5375bf vor Integration prüfen.

**ANM Consumer-Ergänzung · 06.12.2026:** ANM: Actor Jobs nur mit immutable input snapshots, per-actor sampling/constraint state und per-worker scratch, gemeinsame Core/PHY/SRV Job-Verträge statt eigener Workerpool.

**CORE Consumer-Ergänzung · 06.12.2026:** Gemeinsame Core Job-Fassade, single-writer system graph und immutable snapshot publication verwenden; SRV koordiniert Host-Scheduling, PHY-P09 bleibt Pflicht vor Jolt parallel.

**Weitere Teilschritte**

- [ ] ANM: Actor Jobs nur mit immutable input snapshots, per-actor sampling/constraint state und per-worker scratch, gemeinsame Core/PHY/SRV Job-Verträge statt eigener Workerpool. <!-- 0075b3db-f5cf-5eb8-9c05-4bf6f5ee9624 -->
- [ ] Gemeinsame Core Job-Fassade, single-writer system graph und immutable snapshot publication verwenden; SRV koordiniert Host-Scheduling, PHY-P09 bleibt Pflicht vor Jolt parallel. <!-- 94418217-d0cf-5621-8052-be152f838233 -->

`fede2200-47fb-5a30-aa4c-a54f24afa9fe` · `Novacore` · `dedicated-server` · `SRV-07` · `aaa-plan`
<!-- Nexus a1dea198-93be-5039-9521-853690c12575 | 2026-12-06T06:48:59.410Z | 2026-12-06T11:26:50.395Z -->

<a name="eng-a324c1a7"></a>

## ENG · P0 | SRV-08 · SRV-P03d · Server Health, Readiness und Simulation Liveness definieren

**Offen** · Priorität `high` · Stufe 21 · [02 · NovaCore Engine · Roadmap & Architecture](../reference/Roadmap.md)

**Voraussetzungen**  [ENG · SRV-P03b · Process-, Match- und Session-Lifecycle mit validierten Transitionen trennen](#eng-446cbe16) · [ENG · SRV-P01a · Deadline-, Tick- und Clock-Telemetrie definieren](#eng-5bb76e9b)

**Direkte Folgeaufgaben**  [ENG · SRV-P08d · Structured Server Logs, bounded Exporter und aggregierbare Metriken anbinden](#eng-41304189) · [NEM · SRV-P04e · Runtime-Failure-Klassifikation und begrenzte Management-Hooks integrieren](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/SRV.md#nem-9edfc2fb) · [NEM · SRV-P05e · systemd Host Supervisor, Berechtigungs- und Shutdown-Profil pilotieren](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/SRV.md#nem-1ee53831) · [ENG · SRV-P10a · Server Instance Inventory und Allocation Lifecycle entwerfen](#eng-ac601b83) · [STU · SRV-P09c · Server Inspector und Local Host Launcher in Diagnostics integrieren](../../studio/tasks/SRV.md#stu-56530bf8) · [ENG · SRV-P05g · Server Runtime-, Scheduler- und unabhängige SDK-/Package-Gates abnehmen](#eng-e6e28aaf)

**Bestand / Quellcode:** MATCH_LISTEN folgt derzeit Map-Validierung und Bind; keine allgemeine Health API. Prozess lebendig bedeutet nicht simulierend; Ready des Servers ist nicht Ready der Spieler.

**Technische Umsetzung:**

- [ ] Startup, Process Liveness, Simulation Progress, Match Health, Readiness und Drain separat definieren. <!-- 45188a17-5b46-5ae3-b384-91b2642bd9f7 -->
- [ ] Health anhand last progress, Deadline Misses, Ressourcen und expliziter Lifecycle-Reasons ableiten. <!-- 3579467b-ae17-5509-94cf-9593a4538cd9 -->
- [ ] Supervisor Readiness nur nach validiertem Package/Bind; keine neue Allocation in Degraded/Draining. <!-- 5d3a5235-2a2c-5bb8-ba21-d03fb358f440 -->
- [ ] Watchdog darf nicht nur unabhängigen Monitoring-Thread als Healthy melden. <!-- 7e0dec04-0d12-5637-8cec-94bd890ad7b5 -->
- [ ] Read-only Management Snapshot mit Fake-Clock Hangs, Load Fail und Degraded Recovery testen. <!-- b985475e-fe91-5976-b8dc-340281257c07 -->

**Abnahme:** SRV-T05/T07/T16/T27: kein falsch gesunder Host bei blockierter Simulation; Readiness und Spieler-Ready getrennt.

**Abhängigkeiten:** ENG · P0 · SRV-04 · Process-, Match- und Session-Lifecycle mit validierten Transitionen trennen; ENG · P0 · SRV-00 · Deadline-, Tick- und Clock-Telemetrie definieren

**Quellen (gepinnt):**
- [game/src/net/FacilityMatch.cpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/net/FacilityMatch.cpp)
- [engine/include/novacore/net/Server.hpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/include/novacore/net/Server.hpp)
- [engine/src/core/Application.cpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/core/Application.cpp)
- [engine/src/core/Log.cpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/core/Log.cpp)

**Status:** geplant; keine Implementierung, neuer Test oder Hardware-Nachweis. Audit 06.12.2026; Engine b1d639714f68d0d472e1cf8e9c56786522a390ef / Game 2abcee7e51987c221c7bb60c9b6f2874d54ce116; Consumer-Pin 4957f2de14a10a8a49c74bc18d77e3904e5375bf vor Integration prüfen.

`a324c1a7-ef12-5cda-a704-a74131224721` · `Novacore` · `dedicated-server` · `SRV-08` · `aaa-plan`
<!-- Nexus 5c0fc1db-6ad6-56a9-84e0-ef0cc16a3e63 | 2026-12-06T06:48:59.410Z | 2026-12-06T06:48:59.410Z -->

<a name="eng-41304189"></a>

## ENG · P1 | SRV-08 · SRV-P08d · Structured Server Logs, bounded Exporter und aggregierbare Metriken anbinden

**Offen** · Priorität `mid` · Stufe 22 · [02 · NovaCore Engine · Roadmap & Architecture](../reference/Roadmap.md)

**Voraussetzungen**  [ENG · SRV-P01a · Deadline-, Tick- und Clock-Telemetrie definieren](#eng-5bb76e9b) · [ENG · NET-P01 · Packet-/Command-/Snapshot-Trace und Network-Metriken etablieren](NET.md#eng-74e479b8) · [ENG · Datagram-Socket Status, Payload Budget und begrenzte Receive-Batches härten](NET.md#eng-6ee955f2) · [ENG · SRV-P03d · Server Health, Readiness und Simulation Liveness definieren](#eng-a324c1a7) · [ENG · CORE-P10c · Strukturierte Logs, Error-Kategorien und bounded Sinks entwickeln](CORE.md#eng-40169011)

**Direkte Folgeaufgaben**  [STU · SRV-P09c · Server Inspector und Local Host Launcher in Diagnostics integrieren](../../studio/tasks/SRV.md#stu-56530bf8)

**Bestand / Quellcode:** Logger::write hält Mutex und schreibt synchron auf std::cout; Host verwendet teilweise std::endl. RoundStats erst am Matchende. Datagramm-Zähler zählen Versuche, nicht bestätigte Zustellung. NET definiert Send Status; SRV ergänzt Betriebsdaten.

**Technische Umsetzung:**

- [ ] Strukturierte Records mit Build/Match/Epoch/Tick/Event/Reason/Correlation ID und Redaction definieren. <!-- 9e3bca25-a947-5a5d-8d8b-14d94756944f -->
- [ ] Tick Work/Start Lateness/Finish Miss, Memory, Health und Lifecycle als aggregierbare Histogramme/Counter exportieren. <!-- da8fed91-f97d-5aff-83c9-c1a1504d50b9 -->
- [ ] Send Attempt, Socket Accepted, Transport Delivered und Application Applied getrennt protokollieren. <!-- bd98d2e0-9504-5a3f-8205-74b97ba99acb -->
- [ ] Bounded Log Queue mit Sampling/Drop Counters; Result Records nicht als gewöhnlichen Debug Log behandeln. <!-- 59884c00-cbf4-5b3e-b1ff-e4fb9b9a2847 -->
- [ ] Langsamen/fehlgeschlagenen Log Sink, Counter Wrap, Output Pressure und exporter-ausfall testen. <!-- 383f9dbd-99df-54a1-947c-72a9a414e122 -->

**Abnahme:** SRV-T23/T27: Telemetry-Fehler blockieren nicht unkontrolliert den Tick; bestehende MATCH_STATS weiterhin lesbar.

**Abhängigkeiten:** ENG · P0 · SRV-00 · Deadline-, Tick- und Clock-Telemetrie definieren; ENG · P0 | NET-00 · NET-P01 · Packet-/Command-/Snapshot-Trace und Network-Metriken etablieren; ENG · P0 | NET-02 · Datagram-Socket Status, Payload Budget und begrenzte Receive-Batches härten; ENG · P0 · SRV-08 · Server Health, Readiness und Simulation Liveness definieren

**Quellen (gepinnt):**
- [engine/src/core/Log.cpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/core/Log.cpp)
- [game/src/net/FacilityMatch.cpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/net/FacilityMatch.cpp)
- [docs/recovery/PROGRESS.md#L1447-L1472](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/docs/recovery/PROGRESS.md#L1447-L1472)

**Status:** geplant; keine Implementierung, neuer Test oder Hardware-Nachweis. Audit 06.12.2026; Engine b1d639714f68d0d472e1cf8e9c56786522a390ef / Game 2abcee7e51987c221c7bb60c9b6f2874d54ce116; Consumer-Pin 4957f2de14a10a8a49c74bc18d77e3904e5375bf vor Integration prüfen.

**CORE Consumer-Ergänzung · 06.12.2026:** Core structured log/trace und bounded sinks nutzen; SRV Exporter/health/SLO/aggregierbare Histogramme und Match Result Persistenz bleiben SRV.

**Weitere Teilschritte**

- [ ] Core structured log/trace und bounded sinks nutzen; SRV Exporter/health/SLO/aggregierbare Histogramme und Match Result Persistenz bleiben SRV. <!-- 39a67306-d381-5bee-84bf-71c96d94940a -->

`41304189-c4e8-5dae-8d2b-adcb5e1b7f17` · `Novacore` · `dedicated-server` · `SRV-08` · `aaa-plan`
<!-- Nexus eb3a637d-6d8f-56f0-a9aa-677005fa0ef0 | 2026-12-06T06:48:59.410Z | 2026-12-06T11:26:50.395Z -->

<a name="eng-cbdaae7b"></a>

## ENG · P0 | SRV-08 · SRV-P03e · Stop-Token, Drain und RAII-Shutdown-Vertrag implementieren

**Offen** · Priorität `high` · Stufe 24 · [02 · NovaCore Engine · Roadmap & Architecture](../reference/Roadmap.md)

**Voraussetzungen**  [ENG · SRV-P02b · Generische Dedicated Runtime mit Simulation Delegate entwickeln](#eng-ecf5761f) · [ENG · SRV-P03b · Process-, Match- und Session-Lifecycle mit validierten Transitionen trennen](#eng-446cbe16) · [NEM · SRV-P03c · Immutable Match Result und terminale Zustandszustellung definieren](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/SRV.md#nem-fc773f4e) · [ENG · CORE-P04c · Threadsicheren Application Stop und exception-safe Lifecycle sicherstellen](CORE.md#eng-0f5666b1)

**Direkte Folgeaufgaben**  [NEM · SRV-P04e · Runtime-Failure-Klassifikation und begrenzte Management-Hooks integrieren](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/SRV.md#nem-9edfc2fb) · [NEM · SRV-P05e · systemd Host Supervisor, Berechtigungs- und Shutdown-Profil pilotieren](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/SRV.md#nem-1ee53831) · [ENG · SRV-P05g · Server Runtime-, Scheduler- und unabhängige SDK-/Package-Gates abnehmen](#eng-e6e28aaf)

**Bestand / Quellcode:** Unbegrenzte Host Rotation, Ctrl+C laut Hosting Guide; kein vollständiger Stop-/Drain-Vertrag. Application::requestStop schreibt bool; bei cross-thread Nutzung muss Synchronisation definiert werden. Kein Signal Handler mit komplexer Bereinigung.

**Technische Umsetzung:**

- [ ] Threadsichere Stop-Anforderung und Signal-to-runtime Übergabe definieren (Windows/Linux separat). <!-- d0c694f9-2889-5f26-86f4-5608f5cddfb8 -->
- [ ] Neue Allocations ablehnen, laufende Matches nach Betriebspolicy drainen oder explizit abbrechen. <!-- ab67e7a3-c34e-5d33-bb60-999ba359d4ab -->
- [ ] Immutable Result sichern; begrenzte Flush/Shutdown Deadline ohne unendliches Warten. <!-- 7b8749d4-b41c-5795-8fde-479ba0682e5a -->
- [ ] Worker stoppen und joinen, dann World/History/Asset Leases, Socket und Logs freigeben. <!-- 71bd9fe3-28d9-5826-8541-554da336e84b -->
- [ ] Stop in Startup/Waiting/Playing/Finished, wiederholte Stop-Anforderung und erzwungenes Ende testen. <!-- a586279a-83be-5ddc-9404-a2b7d6bbe9f1 -->

**Abnahme:** SRV-T15/T16/T17: vorhersehbare Exit-Gründe, keine referenzierten Ressourcen nach Freigabe und kein verlorener finalisierter Zustand im definierten Graceful-Pfad.

**Abhängigkeiten:** ENG · P0 · SRV-01 · Generische Dedicated Runtime mit Simulation Delegate entwickeln; ENG · P0 · SRV-04 · Process-, Match- und Session-Lifecycle mit validierten Transitionen trennen; NEM · P0 · SRV-04 · Immutable Match Result und terminale Zustandszustellung definieren

**Quellen (gepinnt):**
- [game/src/net/FacilityMatch.cpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/net/FacilityMatch.cpp)
- [server/src/main.cpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/server/src/main.cpp)
- [engine/include/novacore/core/Application.hpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/include/novacore/core/Application.hpp)
- [engine/src/core/Application.cpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/core/Application.cpp)
- [engine/src/core/Log.cpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/core/Log.cpp)

**Status:** geplant; keine Implementierung, neuer Test oder Hardware-Nachweis. Audit 06.12.2026; Engine b1d639714f68d0d472e1cf8e9c56786522a390ef / Game 2abcee7e51987c221c7bb60c9b6f2874d54ce116; Consumer-Pin 4957f2de14a10a8a49c74bc18d77e3904e5375bf vor Integration prüfen.

**CORE Consumer-Ergänzung · 06.12.2026:** Core threadsafe Application Stop und exception-safe service lifetime nutzen; SRV besitzt Signal-/Drain-/Match Result-Policy, worker drain vor resource release.

**Weitere Teilschritte**

- [ ] Core threadsafe Application Stop und exception-safe service lifetime nutzen; SRV besitzt Signal-/Drain-/Match Result-Policy, worker drain vor resource release. <!-- 405230eb-8d28-51da-8803-cac5b65720be -->

`cbdaae7b-63e0-5741-89e8-fd3cec8e691a` · `Novacore` · `dedicated-server` · `SRV-08` · `aaa-plan`
<!-- Nexus 93953b7c-7b6c-5948-9d2c-15dfd9c57b53 | 2026-12-06T06:48:59.410Z | 2026-12-06T11:26:50.395Z -->

<a name="eng-ac601b83"></a>

## ENG · P2 | SRV-10 · SRV-P10a · Server Instance Inventory und Allocation Lifecycle entwerfen

**Offen** · Priorität `low` · Stufe 28 · [02 · NovaCore Engine · Roadmap & Architecture](../reference/Roadmap.md)

**Voraussetzungen**  [ENG · SRV-P03d · Server Health, Readiness und Simulation Liveness definieren](#eng-a324c1a7) · [NEM · SRV-P04b · Match Roster, Slot Reservation und Team-Zuordnung validieren](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/SRV.md#nem-7fc66a8b) · [NEM · SRV-P05d · Eigenständiges Linux-x86-64 Release Package und Clean-Install-Test herstellen](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/SRV.md#nem-5668f6c4) · [NEM · SRV-P08c · CPU Scheduling und Multi-Process Capacity Benchmark durchführen](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/SRV.md#nem-923f7317) · [NEM · Facility mit zwei echten Clients manuell abnehmen](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/BASE.md#nem-e09692a3) · [NEM · 6v6 und weitere Modi entscheiden](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/BASE.md#nem-41c6f3f3) · [NEM · SRV-P01c · Server Production Readiness, Capacity/Soak/Recovery und Owner-Gates abnehmen](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/SRV.md#nem-c9fdbf0f)

**Direkte Folgeaufgaben**  [NEM · SRV-P10b · Fleet Controller, Ready Reserve und Rolling Update als Pilot evaluieren](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/SRV.md#nem-adf68b53) · [NEM · SRV-P10c · Regionale QoS- und Matchmaking-/Online-Service-Verträge spezifizieren](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/SRV.md#nem-740361ba)

**Bestand / Quellcode:** Langfristige Control Plane, erst nach 1v1/6v6-/Release-Gates. Serverinstance, Region, Build/Manifest, Endpoint, Health, Capacity und Allocation State müssen eindeutig sein. Ein Match pro Prozess bleibt Baseline.

**Technische Umsetzung:**

- [ ] Inventory Descriptor und Lifecycle Ready/Reserved/Allocated/Draining mit Lease/Timeout definieren. <!-- 0e1d99fb-4fb8-5e26-a6f2-714e907a42b8 -->
- [ ] Atomare Reservierung und Revalidation bei veraltetem Inventory; keine doppelte Serverzuordnung. <!-- 2e039c67-34d6-59d7-870c-4dd772cf5603 -->
- [ ] Server Health und Simulation Progress als Allocation-Prädikat, nicht bloß Prozess-Liveness. <!-- 5561acc7-07c2-5954-97d2-81b3ef783dfe -->
- [ ] Session Tickets über NET/Auth-Vertrag, Roster/Match Profile über Game-Policy zuordnen. <!-- 0ca194f1-eae4-5a6e-bf7b-795495e392f6 -->
- [ ] Lokalen Fake Allocator mit parallelen Requests, Timeout, Host Crash und Lease-Recovery prüfen. <!-- 75aa509f-6482-5527-a061-2a3249f4e948 -->

**Abnahme:** SRV-T26: keine doppelte Zuteilung; Build/Region/Manifest/Capacity kompatibel; noch kein produktiver Fleet-Betrieb.

**Abhängigkeiten:** ENG · P0 · SRV-08 · Server Health, Readiness und Simulation Liveness definieren; NEM · P1 · SRV-04 · Match Roster, Slot Reservation und Team-Zuordnung validieren; NEM · P1 · SRV-09 · Eigenständiges Linux-x86-64 Release Package und Clean-Install-Test herstellen; NEM · P1 · SRV-07 · CPU Scheduling und Multi-Process Capacity Benchmark durchführen; NEM · P0 | Facility mit zwei echten Clients manuell abnehmen; NEM · P2 | 6v6 und weitere Modi entscheiden; NEM · P0 · SRV-12 · Server Production Readiness, Capacity/Soak/Recovery und Owner-Gates abnehmen

**Quellen (gepinnt):**
- [docs/HOSTING.md](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/docs/HOSTING.md)
- [game/src/net/FacilityMatch.cpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/net/FacilityMatch.cpp)
- [engine/include/novacore/net/Server.hpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/include/novacore/net/Server.hpp)

**Status:** geplant; keine Implementierung, neuer Test oder Hardware-Nachweis. Audit 06.12.2026; Engine b1d639714f68d0d472e1cf8e9c56786522a390ef / Game 2abcee7e51987c221c7bb60c9b6f2874d54ce116; Consumer-Pin 4957f2de14a10a8a49c74bc18d77e3904e5375bf vor Integration prüfen.

`ac601b83-4cd3-590b-913b-7358c80db6f8` · `Novacore` · `dedicated-server` · `SRV-10` · `aaa-plan`
<!-- Nexus 06b17334-4479-50dd-b630-aa508256e9ea | 2026-12-06T06:48:59.410Z | 2026-12-06T06:48:59.410Z -->

<a name="eng-4d679af2"></a>

## ENG · P1 | SRV-11 · SRV-P09b · Autoritativen Headless Replay Runner und Checkpoint-Contract entwickeln

**Offen** · Priorität `mid` · Stufe 23 · [02 · NovaCore Engine · Roadmap & Architecture](../reference/Roadmap.md)

**Voraussetzungen**  [NEM · SRV-P06b · Nemisis advanceMatch an einen deterministischen Tick-Systemgraph anbinden](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/SRV.md#nem-b86f2ba5) · [ENG · Canonical Physics State, deterministische Hashes und historische Query-Snapshots](PHY.md#eng-146543f4) · [NEM · Kanonischen Movement State und vollständige Prediction Serialization migrieren](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/MOV.md#nem-9b0d04d7) · [ENG · NET-P07a · Generisches Reconciliation-/Replay-Framework begrenzen](NET.md#eng-259fd190) · [NEM · Autoritative Gameplay Event IDs und Prediction-/Feedback-Dedup integrieren](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/NET.md#nem-281b54ec) · [ENG · SRV-P01a · Deadline-, Tick- und Clock-Telemetrie definieren](#eng-5bb76e9b)

**Direkte Folgeaufgaben**  [STU · SRV-P09c · Server Inspector und Local Host Launcher in Diagnostics integrieren](../../studio/tasks/SRV.md#stu-56530bf8) · [ENG · SRV-P05g · Server Runtime-, Scheduler- und unabhängige SDK-/Package-Gates abnehmen](#eng-e6e28aaf)

**Bestand / Quellcode:** Vorhandene MOV-/PHY-/NET-Replays sind Grundlage. SRV speichert tatsächlich akzeptierte Commands und Zeitentscheidungen samt initialem Manifest/State, nicht noch eine unabhängige Prediction-Simulation.

**Technische Umsetzung:**

- [ ] Replay Header mit exakten Revisionen, Match Profile, Initial State und deterministischem Random State definieren. <!-- 55b69d17-d60b-59d3-bc4f-10cb7a82faa1 -->
- [ ] Applied/Skipped Commands, Tick-/Rebase-Entscheidungen, World Revision und bestätigte Events korrelieren. <!-- 42425349-f47e-5568-9105-a85f60377fe2 -->
- [ ] Periodische State Hashes/Checkpoints und Endresult speichern; Größe, Retention und sensitive Daten begrenzen. <!-- 33868312-ab15-5edc-bf24-5d6c45a7724e -->
- [ ] Headless Runner nutzt dieselbe Simulation, meldet ersten abweichenden Tick und Phase. <!-- 140b1cad-1c59-5e04-9a6a-39c114a3f18a -->
- [ ] Windows/Linux Replay, Round Reset, Reconnect und Fault Trace nachspielen; Checkpoint Recovery zunächst Research. <!-- f16cf2cb-5cca-5862-8fe6-262190d71d71 -->

**Abnahme:** SRV-T12/T17/T20/T24: nachvollziehbarer autoritativer Replay mit identischem Ergebnis innerhalb definierter Parity-Grenzen.

**Abhängigkeiten:** NEM · P0 · SRV-03 · Nemisis advanceMatch an einen deterministischen Tick-Systemgraph anbinden; ENG · P0 | PHY-09 · Canonical Physics State, deterministische Hashes und historische Query-Snapshots; NEM · P0 | MOV-09 · Kanonischen Movement State und vollständige Prediction Serialization migrieren; ENG · P0 | NET-05 · NET-P07a · Generisches Reconciliation-/Replay-Framework begrenzen; NEM · P1 | NET-05 · Autoritative Gameplay Event IDs und Prediction-/Feedback-Dedup integrieren; ENG · P0 · SRV-00 · Deadline-, Tick- und Clock-Telemetrie definieren

**Quellen (gepinnt):**
- [game/src/net/MatchSimulation.cpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/net/MatchSimulation.cpp)
- [game/include/nemisis/net/MatchRules.hpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/include/nemisis/net/MatchRules.hpp)
- [game/include/nemisis/net/FacilityMatch.hpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/include/nemisis/net/FacilityMatch.hpp)
- [game/src/net/FacilityMatch.cpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/net/FacilityMatch.cpp)

**Status:** geplant; keine Implementierung, neuer Test oder Hardware-Nachweis. Audit 06.12.2026; Engine b1d639714f68d0d472e1cf8e9c56786522a390ef / Game 2abcee7e51987c221c7bb60c9b6f2874d54ce116; Consumer-Pin 4957f2de14a10a8a49c74bc18d77e3904e5375bf vor Integration prüfen.

**GPL-Consumer-Vertrag (06.12.2026, geplant):** Replay Package um accepted action decisions, Item-/Life-IDs, Effect Results und GPL State Hash erweitern.

**CORE Consumer-Ergänzung · 06.12.2026:** Replay verwendet stable schema/World/Life IDs und Core deterministic system commit traces; SRV besitzt checkpoint/result und fachliche accepted commands.

**Weitere Teilschritte**

- [ ] Replay Package um accepted action decisions, Item-/Life-IDs, Effect Results und GPL State Hash erweitern. <!-- d0d35034-37b8-5054-a719-eb27d5de4ac4 -->
- [ ] Replay verwendet stable schema/World/Life IDs und Core deterministic system commit traces; SRV besitzt checkpoint/result und fachliche accepted commands. <!-- 2669f9b8-8bc0-561e-a263-f5501776030e -->

`4d679af2-0db4-5e80-a9d5-82684619c978` · `Novacore` · `dedicated-server` · `SRV-11` · `aaa-plan`
<!-- Nexus 9440c11a-e234-5a81-adcd-de6458bec5bc | 2026-12-06T06:48:59.410Z | 2026-12-06T11:26:50.395Z -->

<a name="eng-e6e28aaf"></a>

## ENG · P0 | SRV-12 · SRV-P05g · Server Runtime-, Scheduler- und unabhängige SDK-/Package-Gates abnehmen

**Offen** · Priorität `high` · Stufe 25 · [02 · NovaCore Engine · Roadmap & Architecture](../reference/Roadmap.md)

**Voraussetzungen**  [NEM · SRV-P03a · HostedRound mechanisch in Runtime-, Match- und Transport-Verantwortungen schneiden](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/SRV.md#nem-d028d569) · [ENG · SRV-P02c · Absoluten Fixed-Tick Scheduler mit bounded Catch-up entwickeln](#eng-8755321e) · [ENG · SRV-P05a · Engine Target-Abhängigkeiten und Server-only Build-Grenzen schneiden](#eng-3e317ec3) · [NEM · SRV-P05c · Expliziten Server Package Root und Gameplay-Manifest-Consumer anbinden](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/SRV.md#nem-1efc27fe) · [NEM · SRV-P05d · Eigenständiges Linux-x86-64 Release Package und Clean-Install-Test herstellen](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/SRV.md#nem-5668f6c4) · [ENG · SRV-P03e · Stop-Token, Drain und RAII-Shutdown-Vertrag implementieren](#eng-cbdaae7b) · [ENG · SRV-P03d · Server Health, Readiness und Simulation Liveness definieren](#eng-a324c1a7) · [ENG · SRV-P09b · Autoritativen Headless Replay Runner und Checkpoint-Contract entwickeln](#eng-4d679af2) · [ENG · Physics Production Acceptance und Server-/Movement-/SDK-Gates abnehmen](PHY.md#eng-4082939a) · [ENG · NET-P10c · Transport-/Replication-/History-Contract Acceptance](NET.md#eng-4214c5aa) · [ENG · Content-Produktionsgates, Clean Checkout und Stress-Matrix abnehmen](AST.md#eng-6fbcbb19)

**Direkte Folgeaufgaben**  [NEM · SRV-P01c · Server Production Readiness, Capacity/Soak/Recovery und Owner-Gates abnehmen](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/SRV.md#nem-c9fdbf0f) · [ENG · GPL-P01d · Gameplay Framework Contract und Headless SDK Acceptance abnehmen](GPL.md#eng-16ac0c02) · [ENG · AUD-P01d · Audio Engine Contract-, Device- und Real-time-Soak-Gates abnehmen](AUD.md#eng-0ddfb433)

**Bestand / Quellcode:** Bestehende grüne CI ist Debug/Headless-Evidenz am jeweiligen SHA; Game pin != Engine main. Dieses Gate bündelt ausschließlich SRV Runtime/Package-Akzeptanz. PHY/NET/AST/MOV behalten ihre kanonischen Contract Gates.

**Technische Umsetzung:**

- [ ] G1/G2 exact revisions, Profile/World/Physics/Movement/Transport Contracts mit vorhandenen Tests prüfen. <!-- 0403d44a-bea9-5883-9436-12e92262a1e5 -->
- [ ] G3/G4 echte Host-/Clientprozesse, clean install und Link-/Runtime-Dependency Evidence erfassen. <!-- 66b1f2ab-fdcb-5b88-b38a-28fa82ed253e -->
- [ ] SRV-T01–20 relevante Runtime-/Package-/Lifecycle-Regressions auf Linux und Windows ausführen. <!-- d451eca2-db84-5432-949d-2fc0b7bf635e -->
- [ ] Keine grünen Marks für Hardware, WAN, Security oder grafische Abnahme allein aus CI ableiten. <!-- ffd22625-4fb9-5928-b246-22f934b72060 -->
- [ ] Build-/Package-Hash, Logs, negative Kontrollen, Testreport und verbliebene Blocker dokumentieren. <!-- 0a3c5ee2-338a-5b60-ba89-4e99f1a28cb1 -->

**Abnahme:** G1–G5 erfüllt im vereinbarten Scope; kein automatischer Repin, Merge oder Production-Status.

**Abhängigkeiten:** NEM · P0 · SRV-01 · HostedRound mechanisch in Runtime-, Match- und Transport-Verantwortungen schneiden; ENG · P0 · SRV-02 · Absoluten Fixed-Tick Scheduler mit bounded Catch-up entwickeln; ENG · P1 · SRV-05 · Engine Target-Abhängigkeiten und Server-only Build-Grenzen schneiden; NEM · P0 · SRV-06 · Expliziten Server Package Root und Gameplay-Manifest-Consumer anbinden; NEM · P1 · SRV-09 · Eigenständiges Linux-x86-64 Release Package und Clean-Install-Test herstellen; ENG · P0 · SRV-08 · Stop-Token, Drain und RAII-Shutdown-Vertrag implementieren; ENG · P0 · SRV-08 · Server Health, Readiness und Simulation Liveness definieren; ENG · P1 · SRV-11 · Autoritativen Headless Replay Runner und Checkpoint-Contract entwickeln; ENG · P0 | PHY-11 · Physics Production Acceptance und Server-/Movement-/SDK-Gates abnehmen; ENG · P0 | NET-12 · NET-P10c · Transport-/Replication-/History-Contract Acceptance; ENG · P0 | AST-10 · Content-Produktionsgates, Clean Checkout und Stress-Matrix abnehmen

**Quellen (gepinnt):**
- [server/src/main.cpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/server/src/main.cpp)
- [CMakeLists.txt](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/CMakeLists.txt)
- [game/src/net/FacilityMatch.cpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/net/FacilityMatch.cpp)
- [.github/workflows/ci.yml](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/.github/workflows/ci.yml)
- [.github/workflows/ci.yml](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/.github/workflows/ci.yml)
- [tests/hosted_match.py](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/tests/hosted_match.py)

**Status:** geplant; keine Implementierung, neuer Test oder Hardware-Nachweis. Audit 06.12.2026; Engine b1d639714f68d0d472e1cf8e9c56786522a390ef / Game 2abcee7e51987c221c7bb60c9b6f2874d54ce116; Consumer-Pin 4957f2de14a10a8a49c74bc18d77e3904e5375bf vor Integration prüfen.

**AUD-Integration (06.12.2026; offen):** Headless SDK Consumer mit optionalen Audio Dependencies und Null Sink prüfen.
Kanonische Audio-Consumer: ENG · P0 | AUD-12 · AUD-P01d · Audio Engine Contract-, Device- und Real-time-Soak-Gates abnehmen (Task 0ddfb433-fce7-5e75-868b-8f5a601a5fcb). Bestehende fachliche Ownership und Status unverändert; dies ist keine zusätzliche harte Voraussetzung für frühere Teilabnahmen.

**Weitere Teilschritte**

- [ ] AUD-Integration: Headless SDK Consumer mit optionalen Audio Dependencies und Null Sink prüfen. <!-- 747e6971-46d5-565c-940d-9b2556cc6a8e -->

`e6e28aaf-9671-5dd1-b040-933e6715fac6` · `Novacore` · `dedicated-server` · `SRV-12` · `aaa-plan`
<!-- Nexus 4c9aaf9d-e7c8-5543-a321-a4c7f98fbfe5 | 2026-12-06T06:48:59.410Z | 2026-12-06T16:09:41.713Z -->
