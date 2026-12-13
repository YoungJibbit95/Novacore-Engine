# ⚙️ Engineering-Roadmap · Teil 2

[Gemeinsame Integration](../../README.md) · [NovaCore Engine](../README.md) · [Nemisis](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/README.md) · [NovaCore Studio](../../studio/README.md)

Nexus-Export vom 12. Dezember 2026 · [Aktueller Abgleich](../../README.md)

Datierte Messwerte und Fortschrittsanzeigen gelten für den jeweiligen Quellstand. Die verlinkten Aufgaben enthalten die Voraussetzungen und Abnahmekriterien.

<!-- Nexus note 2254893e-bd2f-5050-aa83-488f09b97ad1 · 2026-12-07T09:36:04.950Z -->

[Teil 1](Roadmap.md) · **Teil 2** · [Teil 3](Roadmap-3.md)

- [🧭 SRV · Roadmap / Development Packages (06.12.2026)](#kapitel-15)
- [🧭 ANM · Advanced Animation & Rigging Roadmap · 06.12.2026](#kapitel-16)
- [🎮 Bereich 08 · Advanced Gameplay Framework](#kapitel-17)
- [🧭 GPL-00–12 · Entwicklungsreihenfolge](#kapitel-18)
- [🔗 Bereits vorhandene Aufgaben (erweitert, nicht ersetzt)](#kapitel-19)

<a name="kapitel-15"></a>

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
- **Neue Tasks Novacore** · 18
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

- **SRV-00 · neue Aufgaben im angezeigten Scope (0/2, Momentaufnahme)** · 0 %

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

↳ [ENG · P0 · SRV-00 · SRV-P01a · Deadline-, Tick- und Clock-Telemetrie definieren](../tasks/SRV.md#eng-5bb76e9b)
SRV-T03/T04/T05: Clock-Trace erklärt verspäteten Start auch bei kurzer Work Time; historische und neue Messwerte bleiben getrennt.

**NEM · P0 · SRV-00 · SRV-P01b · Server-Ressourcenbaseline und System-Slices erfassen** · **Offen**

Der kanonische 6v6-Replay/Benchmark ist NET-P01 (bereits vorhanden). SRV ergänzt Prozess-CPU, RSS/PSS soweit verfügbar, Map Load Peaks, Tick-Phasen und Scheduler-Kosten auf exakt gepinntem Consumer. Keine neue behauptete Messung.

- **1** · Historischen Dev-Range-Workload in NET-P01 wiederverwenden, Builds/CPU/OS/Pins/Map/Seed erfassen.
- **2** · Receive, command selection, Movement/Physics, Gameplay, History, Encode und Send separat instrumentieren.
- **3** · Prozess-CPU-Sekunden, RSS/Peak, Workerzahl, Allocation/Queue High-Water und Startup Time erfassen.
- **4** · Messung auf isolierter Release-Referenz und getrennten Clients mit dokumentierter Fremdlast wiederholen.
- **5** · Raw Trace und MATCH_STATS samt tatsächlicher Deadline-Miss-Rate exportieren; keine P99-Addition.

**Abnahme:** SRV-T21/T23: nachvollziehbarer Vergleich zum 22.11.2026-Beleg; gemeinsame Messbasis mit NET/PHY ohne doppelte Benchmark-Infrastruktur.

**Abhängigkeiten:** NEM · P0 · NET-00 · NET-P01 · Historische 6v6-Baseline mit heutiger Revision wiederholen; ENG · P0 · SRV-00 · Deadline-, Tick- und Clock-Telemetrie definieren; ENG · P0 · PHY-00 · Query- und Tick-Kosten im echten KCC/6v6 messen

**Quelle:** [game/src/net/FacilityMatch.cpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/net/FacilityMatch.cpp) · [game/src/net/MatchSimulation.cpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/net/MatchSimulation.cpp) · [tests/hosted_match.py](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/tests/hosted_match.py) · [docs/recovery/PROGRESS.md#L1447-L1472](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/docs/recovery/PROGRESS.md#L1447-L1472) · [.github/workflows/ci.yml](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/.github/workflows/ci.yml)

↳ [NEM · P0 · SRV-00 · SRV-P01b · Server-Ressourcenbaseline und System-Slices erfassen](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/SRV.md#nem-9b86fe40)
SRV-T21/T23: nachvollziehbarer Vergleich zum 22.11.2026-Beleg; gemeinsame Messbasis mit NET/PHY ohne doppelte Benchmark-Infrastruktur.

---

### SRV-01 · Dedicated Runtime Foundation

**Ziel:** Funktionsfähigen Nemisis-Host als Consumer erhalten; generisches Engine-Scaffold ausbauen.

**Gate:** Kompatible Headless Runtime, echte Tick-Smokes und unveränderte Legacy-Integration.

- **SRV-01 · neue Aufgaben im angezeigten Scope (0/3, Momentaufnahme)** · 0 %

**ENG · P0 · SRV-01 · SRV-P02a · Novacore Server-Scaffold als tickbasierten Headless Smoke korrigieren** · **Offen**

DedicatedServerApp überschreibt isHeadless nicht; Application yieldet standardmäßig. maxFrames=120 begrenzt Render-/Loop-Frames statt Simulationsticks. ServerWorld::tick zählt nur Ticks. Nicht mit dem funktionierenden Nemisis-Host verwechseln.

- **1** · Headless-Vertrag explizit machen und CPU-Busy-Loop vermeiden.
- **2** · Smoke auf exakt N bestätigte Ticks statt Frame Count ausrichten; Forever-Pfad separat prüfen.
- **3** · Startup/Shutdown und Fehlercodes prüfen; keine Socket-/Match-Funktion als bereits vorhanden ausgeben.
- **4** · FixedStep-Contract und injizierbare Clock für schnelle Unit Tests nutzen.
- **5** · Bestehende Application-Consumer inklusive MOV Pre-Simulation-Input nicht regressieren.

**Abnahme:** SRV-T01/T02: nachweislich genau definierte Ticks, kein Renderer erforderlich, sauberer Exit; Scaffold bleibt Sample, bis echte Runtime angebunden ist.

**Abhängigkeiten:** Bestehende Contract-Tests

**Quelle:** [server/src/main.cpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/server/src/main.cpp) · [engine/src/net/Server.cpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/net/Server.cpp) · [engine/include/novacore/net/Server.hpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/include/novacore/net/Server.hpp) · [engine/src/core/Application.cpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/core/Application.cpp) · [engine/include/novacore/core/Application.hpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/include/novacore/core/Application.hpp)

↳ [ENG · P0 · SRV-01 · SRV-P02a · Novacore Server-Scaffold als tickbasierten Headless Smoke korrigieren](../tasks/SRV.md#eng-a91d1c42)
SRV-T01/T02: nachweislich genau definierte Ticks, kein Renderer erforderlich, sauberer Exit; Scaffold bleibt Sample, bis echte Runtime angebunden ist.

**ENG · P0 · SRV-01 · SRV-P02b · Generische Dedicated Runtime mit Simulation Delegate entwickeln** · **Offen**

Extrahiere schmale wiederverwendbare Runtime aus dem realen HostedRound. Kein Big-Bang-Rewrite und keine zweite NET-Transportarchitektur. Der Engine-Sample-Server und Nemisis sollen dieselben Runtime-Verträge nutzen.

- **1** · DedicatedRuntime und IServerSimulation mit initialize, simulate, health, shutdown als versionierten Vertrag definieren.
- **2** · ServerTickContext mit Match ID, Revision, Tick, dt und monotone Scheduled/Actual Start definieren.
- **3** · IO-/Command-Input über NET Interface, Result-/Diagnostics-Ausgänge über begrenzte Queues anbinden.
- **4** · Fehler bei Startup, Running und Shutdown typisieren; RAII-Lifetime explizit definieren.
- **5** · Engine Sample und InMemory Fake Simulation über denselben Loop testen.

**Abnahme:** SRV-T01/T02/T06: Sample und echter Consumer ohne Renderframe-Abhängigkeit, reproduzierbarer Runtime-Lifecycle.

**Abhängigkeiten:** ENG · P0 · SRV-01 · Novacore Server-Scaffold als tickbasierten Headless Smoke korrigieren; ENG · P0 · SRV-00 · Deadline-, Tick- und Clock-Telemetrie definieren; ENG · P0 · NET-02 · Schmales Transport Interface mit Local/InMemory/Test Backends

**Quelle:** [server/src/main.cpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/server/src/main.cpp) · [engine/include/novacore/net/Server.hpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/include/novacore/net/Server.hpp) · [engine/src/core/Application.cpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/core/Application.cpp) · [engine/src/core/FixedStep.cpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/core/FixedStep.cpp) · [game/src/net/FacilityMatch.cpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/net/FacilityMatch.cpp)

↳ [ENG · P0 · SRV-01 · SRV-P02b · Generische Dedicated Runtime mit Simulation Delegate entwickeln](../tasks/SRV.md#eng-ecf5761f)
SRV-T01/T02/T06: Sample und echter Consumer ohne Renderframe-Abhängigkeit, reproduzierbarer Runtime-Lifecycle.

**NEM · P0 · SRV-01 · SRV-P03a · HostedRound mechanisch in Runtime-, Match- und Transport-Verantwortungen schneiden** · **Offen**

HostedRound enthält Peer-/Challenge-Verwaltung, Simulation, Rotation, Snapshots, Timing und Statistiken in einer privaten Klasse. Erst mechanisch extrahieren, ohne die akzeptierte 60-Hz-Semantik oder Match-Policy gleichzeitig zu ändern.

- **1** · Bestehende HostedRound-Input-/Ready-/Playing-/Finished-Verträge durch Replays charakterisieren.
- **2** · Host Adapter, Match Controller und Diagnostics-Sinks schrittweise aus FacilityMatch.cpp lösen.
- **3** · advanceMatch und gemeinsame nemisis_match Library weiterhin für Host/Private/Prediction verwenden.
- **4** · CLI-Rollen, Port 0, Map Rotation und vorhandene MATCH_* Ausgaben kompatibel erhalten.
- **5** · local_facility_duel und hosted_match auf altem und neuem Pfad mit gleichem Fixture vergleichen.

**Abnahme:** SRV-T01/T17/T21: gleiche akzeptierte Match-Ergebnisse und Tests; keine zweite Simulationsimplementierung.

**Abhängigkeiten:** ENG · P0 · SRV-01 · Generische Dedicated Runtime mit Simulation Delegate entwickeln; NEM · P0 · Reproduzierbaren vollständigen Match-Test erstellen/prüfen

**Quelle:** [game/src/net/FacilityMatch.cpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/net/FacilityMatch.cpp) · [game/src/net/MatchSimulation.cpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/net/MatchSimulation.cpp) · [game/src/net/MatchServerMain.cpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/net/MatchServerMain.cpp) · [game/src/net/MatchCommandLine.cpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/net/MatchCommandLine.cpp) · [cmake/FacilityMatch.cmake](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/cmake/FacilityMatch.cmake)

↳ [NEM · P0 · SRV-01 · SRV-P03a · HostedRound mechanisch in Runtime-, Match- und Transport-Verantwortungen schneiden](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/SRV.md#nem-d028d569)
SRV-T01/T17/T21: gleiche akzeptierte Match-Ergebnisse und Tests; keine zweite Simulationsimplementierung.

---

### SRV-02 · Fixed-Tick Scheduling

**Ziel:** Deadline, Wake-up, Catch-up und Timing Profile getrennt vom Netzwerktakt definieren.

**Gate:** Injizierbare Clock, bounded Catch-up, keine heimlich veränderte Gameplay-Zeit.

- **SRV-02 · neue Aufgaben im angezeigten Scope (0/3, Momentaufnahme)** · 0 %

**ENG · P0 · SRV-02 · SRV-P02c · Absoluten Fixed-Tick Scheduler mit bounded Catch-up entwickeln** · **Offen**

Heute stepTime = ns(1e9/60), sleep_until(next); next wird bei Rückstand größer vier Intervalle relativ zu start neu gesetzt. Die verlorene Wall-Clock-Zeit wird nicht eigens protokolliert. Match Timer zählt tatsächlich ausgeführte Ticks.

- **1** · Absolute monotone Deadlines und rationale Tickperioden mit begrenztem Rundungsfehler definieren.
- **2** · Fake-Clock Tests für normal, spät, Mehrfachstall, Sleep-Overshoot und Deadline-Rebase schreiben.
- **3** · Catch-up pro Zeitfenster begrenzen; niemals dt vergrößern oder gameplay-kritische Ticks still überspringen.
- **4** · Rebase-Grund, verlorene Zeit, tatsächliche Ticks und Wall-Clock-Matchdauer protokollieren.
- **5** · Explizite Policy für Server Shutdown und neue Round Epoch mit Clock-Reset testen.

**Abnahme:** SRV-T02–05: gleiche Fixed-Tick-Simulation bei injiziertem Jitter; begrenzter Catch-up und jede Zeitabweichung sichtbar.

**Abhängigkeiten:** ENG · P0 · SRV-00 · Deadline-, Tick- und Clock-Telemetrie definieren; ENG · P0 · SRV-01 · Novacore Server-Scaffold als tickbasierten Headless Smoke korrigieren

**Quelle:** [game/src/net/FacilityMatch.cpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/net/FacilityMatch.cpp) · [engine/src/core/FixedStep.cpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/core/FixedStep.cpp) · [engine/src/core/Application.cpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/core/Application.cpp) · [engine/include/novacore/core/Application.hpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/include/novacore/core/Application.hpp)

↳ [ENG · P0 · SRV-02 · SRV-P02c · Absoluten Fixed-Tick Scheduler mit bounded Catch-up entwickeln](../tasks/SRV.md#eng-8755321e)
SRV-T02–05: gleiche Fixed-Tick-Simulation bei injiziertem Jitter; begrenzter Catch-up und jede Zeitabweichung sichtbar.

**ENG · P0 · SRV-02 · SRV-P07a · Gemeinsames Simulation Timing Profile mit Sekunden-zu-Ticks-Vertrag** · **Offen**

60 Hz ist in Host, CLI-Duration, Movement dt, Rewind, Respawn, Codec und Presentation verteilt. 90 Respawn-Ticks entsprechen aktuell 1,5 s; 12 Rewind-Ticks 200 ms. Tickrate-Wechsel darf die Gameplay-Dauer nicht unbemerkt ändern.

- **1** · Alle festen 60-/1/60-Werte sowie durationTicks, Rewind, Respawn und Snapshot-Takte inventarisieren.
- **2** · SimulationProfile mit Tickrate, Snapshot Rate, Duration-Konvertierung und Rundungsregeln definieren.
- **3** · PHY-Substeps, MOV-Cooldowns und NET-Fractional Time auf denselben Zeitvertrag referenzieren.
- **4** · 60-Hz-Verhalten zunächst erhalten; 90/120/128 nur getrennte benchmarkbare Profile, keine Live-Rate-Änderung.
- **5** · Codec/Presentation/Timer-Negativtests für inkompatible Rate und Duration-Rundung ergänzen.

**Abnahme:** SRV-T02/T06/T20: gleiche beabsichtigte Zeitdauern je Profil; Rate und Revisionsfingerprint geprüft.

**Abhängigkeiten:** ENG · P0 · SRV-02 · Absoluten Fixed-Tick Scheduler mit bounded Catch-up entwickeln; ENG · P1 · PHY-08 · Fixed-Tick-, Substep- und Physics-Snapshot-Scheduler evaluieren; ENG · P0 · MOV-09 · MOV-P07a · Versioniertes, validiertes Movement Profile Asset definieren; ENG · P0 · NET-04 · Fractional Simulation Time und gemeinsame Presentation-/Command-Zeitreferenzen

**Quelle:** [game/src/net/FacilityMatch.cpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/net/FacilityMatch.cpp) · [game/src/net/MatchCommandLine.cpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/net/MatchCommandLine.cpp) · [game/src/net/MatchRules.cpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/net/MatchRules.cpp) · [game/include/nemisis/net/MatchRules.hpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/include/nemisis/net/MatchRules.hpp) · [game/include/nemisis/net/RemoteMatchPlayback.hpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/include/nemisis/net/RemoteMatchPlayback.hpp) · [game/src/net/FacilityMatchCodec.cpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/net/FacilityMatchCodec.cpp) · [game/src/net/GameAppMatch.cpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/net/GameAppMatch.cpp)

↳ [ENG · P0 · SRV-02 · SRV-P07a · Gemeinsames Simulation Timing Profile mit Sekunden-zu-Ticks-Vertrag](../tasks/SRV.md#eng-6579f5ae)
SRV-T02/T06/T20: gleiche beabsichtigte Zeitdauern je Profil; Rate und Revisionsfingerprint geprüft.

**NEM · P0 · SRV-02 · SRV-P02d · Host-Überlastungs- und Deadline-Recovery-Policy anbinden** · **Offen**

Der vorhandene Rebase schützt vor unbegrenztem Rückstand, aber keine ausdrückliche Betriebs-Health-Reaktion. NET besitzt Command Recovery/Pacing; SRV bestimmt den Runtime-Zustand und welche nichtkritische Arbeit ausgesetzt werden darf.

- **1** · On Schedule, Slightly Late, Transient Overload, Persistent Overload und Severe Stall definieren.
- **2** · Nichtkritische Diagnostics/Replication-Qualität begrenzen, erforderliche autoritative Queries erhalten.
- **3** · Keine zusätzliche Gameplay-Zeit oder mehrere alte Commands als zusätzliche Ticks einschieben.
- **4** · Degraded/Drain und kontrollierten Abbruch bei persistenter Budgetverletzung an Health koppeln.
- **5** · CPU-Stalls injizieren und Simulation Clock, Match Clock, Command-Age sowie Recovery protokollieren.

**Abnahme:** SRV-T04/T05/T23: reproduzierbare Recovery ohne unzulässigen Zeitsprung; Schwellwerte aus Benchmark ableiten.

**Abhängigkeiten:** ENG · P0 · SRV-02 · Absoluten Fixed-Tick Scheduler mit bounded Catch-up entwickeln; NEM · P0 · SRV-01 · HostedRound mechanisch in Runtime-, Match- und Transport-Verantwortungen schneiden; NEM · P0 · NET-01 · NET-P02b · Match Command Gaps und Pending-Queue-Recovery korrigieren; ENG · P1 · NET-08 · Connection Quality, Send Pacing und adaptive Snapshot Budgets

**Quelle:** [game/src/net/FacilityMatch.cpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/net/FacilityMatch.cpp) · [game/src/net/MatchSimulation.cpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/net/MatchSimulation.cpp) · [game/src/net/GameAppMatch.cpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/net/GameAppMatch.cpp)

↳ [NEM · P0 · SRV-02 · SRV-P02d · Host-Überlastungs- und Deadline-Recovery-Policy anbinden](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/SRV.md#nem-7ac8578b)
SRV-T04/T05/T23: reproduzierbare Recovery ohne unzulässigen Zeitsprung; Schwellwerte aus Benchmark ableiten.

---

### SRV-03 · Authoritative Simulation

**Ziel:** World Ownership und Tick-Phasen aus bestehenden Physics/MOV/NET-Verträgen aufbauen.

**Gate:** Ein eindeutiger Mutation Owner; immutable veröffentlichter State; kein zweiter Motor.

- **SRV-03 · neue Aufgaben im angezeigten Scope (0/2, Momentaufnahme)** · 0 %

**ENG · P0 · SRV-03 · SRV-P06a · Isolierte MatchInstance und immutable Simulation Snapshots definieren** · **Offen**

MatchArena bündelt Map, Collision, Motor, Gameplay-Definitionen und mutable Rewind History. Seriell wird History vor jeder Runde geleert. Parallele Instanzen dürfen keine mutable History oder Player States teilen.

- **1** · MatchInstanceId/Epoch und eigenen mutable Scope für Player, Bodies, Commands, History und Events definieren.
- **2** · Map Asset Lease von veränderlicher Simulation World und Lobby-/Peer-State trennen.
- **3** · Expliziten World Mutation Owner und read-only Snapshot Publish/Retention-Vertrag implementieren.
- **4** · Generational Handles und World Revision aus PHY/NET übernehmen; keine zweite ECS entwickeln.
- **5** · Zwei Instanzen derselben Map auf getrennte Scores, Life IDs, History und Ressourcen testen.

**Abnahme:** SRV-T12/T17/T22: keine Cross-Match-Mutation, alte History kann neue Instanz nicht beeinflussen.

**Abhängigkeiten:** ENG · P0 · PHY-02 · Collider Store, generative Handles und World-Revisionsverträge entwickeln; ENG · P0 · PHY-09 · Canonical Physics State, deterministische Hashes und historische Query-Snapshots; ENG · P0 · AST-07 · Typisierte Asset Handles, Revisionen und CPU-Leases entwickeln; ENG · P0 · SRV-01 · Generische Dedicated Runtime mit Simulation Delegate entwickeln

**Quelle:** [game/include/nemisis/net/MatchRules.hpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/include/nemisis/net/MatchRules.hpp) · [game/src/net/FacilityMatch.cpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/net/FacilityMatch.cpp) · [game/include/nemisis/net/FacilityMatch.hpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/include/nemisis/net/FacilityMatch.hpp) · [engine/include/novacore/ecs/World.hpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/include/novacore/ecs/World.hpp)

↳ [ENG · P0 · SRV-03 · SRV-P06a · Isolierte MatchInstance und immutable Simulation Snapshots definieren](../tasks/SRV.md#eng-eaff4db6)
SRV-T12/T17/T22: keine Cross-Match-Mutation, alte History kann neue Instanz nicht beeinflussen.

**NEM · P0 · SRV-03 · SRV-P06b · Nemisis advanceMatch an einen deterministischen Tick-Systemgraph anbinden** · **Offen**

advanceMatch simuliert alle Spieler, erfasst History und wendet anschließend Gameplay-Ergebnisse in Slot-Reihenfolge an. NET-10 entscheidet Gleichzeitigkeit; PHY/MOV liefern bestätigte Motion. SRV integriert die Systemphasen, nicht erneut deren Policies.

- **1** · Begin/Commands, Kinematic Preparation, Desired Motion, Collision, Gameplay, Pose/History und Publish als Phasen dokumentieren.
- **2** · Bestehende Bewegung und Matchregeln zuerst mechanisch in den Phasen erhalten.
- **3** · NET-10 Event-Konfliktentscheidung über eindeutige Commit-Phase konsumieren.
- **4** · Read-only Replication Snapshot nach bestätigtem Tick veröffentlichen; keine IO/DB in der Simulation.
- **5** · Private Host und Dedicated Host per identischem Command Replay auf gleiche State-Hashes prüfen.

**Abnahme:** SRV-T02/T17/T20/T22: deterministische Phasen und gemeinsame Simulation; Gameplay-Änderungen separat abnehmen.

**Abhängigkeiten:** ENG · P0 · SRV-03 · Isolierte MatchInstance und immutable Simulation Snapshots definieren; ENG · P0 · SRV-02 · Gemeinsames Simulation Timing Profile mit Sekunden-zu-Ticks-Vertrag; ENG · P0 · PHY-04 · Desired Motion / Resolved Collision als generischen Character-Vertrag schneiden; ENG · P0 · PHY-09 · Canonical Physics State, deterministische Hashes und historische Query-Snapshots; NEM · P0 · MOV-09 · Kanonischen Movement State und vollständige Prediction Serialization migrieren; NEM · P0 · NET-10 · Simultaneous Gameplay Resolution als explizite Match-Regel definieren

**Quelle:** [game/src/net/MatchSimulation.cpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/net/MatchSimulation.cpp) · [game/src/net/MatchRules.cpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/net/MatchRules.cpp) · [game/src/net/FacilityMatch.cpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/net/FacilityMatch.cpp) · [game/src/net/PrivateMatch.cpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/net/PrivateMatch.cpp) · [engine/include/novacore/ecs/World.hpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/include/novacore/ecs/World.hpp)

↳ [NEM · P0 · SRV-03 · SRV-P06b · Nemisis advanceMatch an einen deterministischen Tick-Systemgraph anbinden](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/SRV.md#nem-b86f2ba5)
SRV-T02/T17/T20/T22: deterministische Phasen und gemeinsame Simulation; Gameplay-Änderungen separat abnehmen.

---

### SRV-04 · Match Lifecycle & Sessions

**Ziel:** Prozess, Allocation, Roster, Spieler-Session, Match und Result trennen.

**Gate:** Ready Gate bleibt erhalten; Wiederverbindung, eindeutige Result Identity und definierte Abbruchgründe.

- **SRV-04 · neue Aufgaben im angezeigten Scope (0/7, Momentaufnahme)** · 0 %

**ENG · P0 · SRV-04 · SRV-P03b · Process-, Match- und Session-Lifecycle mit validierten Transitionen trennen** · **Offen**

MatchPhase besitzt Waiting, Playing, Finished. Prozesszustand, Allocation, Drain und Health sind keine getrennten Zustandsdimensionen. Aktuelle Rotation erstellt neue HostedRound auf demselben Socket.

- **1** · Process State Booting/Loading/Ready/Allocated/Draining/Stopped und Match-State separat definieren.
- **2** · Transitionen mit Epoch, Reason, Tick und monotone Time veröffentlichen.
- **3** · Waiting stoppt Match Clock; Playing friert Manifest; Finished wird immutable.
- **4** · Warmup/Countdown/Overtime nur als konfigurierbare spätere Policies, keine ungefragte Gameplay-Änderung.
- **5** · Lifecycle-Invarianten und verbotene Übergänge per State-Machine-Tests prüfen.

**Abnahme:** SRV-T08/T09/T12/T17: jeder Zustandswechsel nachvollziehbar; kein alter Round-State oder doppelter Start.

**Abhängigkeiten:** ENG · P0 · SRV-01 · Generische Dedicated Runtime mit Simulation Delegate entwickeln; ENG · P0 · SRV-03 · Isolierte MatchInstance und immutable Simulation Snapshots definieren

**Quelle:** [game/src/net/FacilityMatch.cpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/net/FacilityMatch.cpp) · [game/include/nemisis/net/FacilityMatch.hpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/include/nemisis/net/FacilityMatch.hpp) · [engine/include/novacore/net/Server.hpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/include/novacore/net/Server.hpp) · [game/src/net/MatchCommandLine.cpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/net/MatchCommandLine.cpp)

↳ [ENG · P0 · SRV-04 · SRV-P03b · Process-, Match- und Session-Lifecycle mit validierten Transitionen trennen](../tasks/SRV.md#eng-446cbe16)
SRV-T08/T09/T12/T17: jeder Zustandswechsel nachvollziehbar; kein alter Round-State oder doppelter Start.

**NEM · P0 · SRV-04 · SRV-P04a · Allocation-, Lobby- und Ready-Deadlines ergänzen** · **Offen**

Alle Slots müssen Token und Ready besitzen, bevor der Timer läuft; grafischer Client wartet auf eingereichten Map-Frame und gestaffelte Remote-Ressourcen. Peer Timeout 8 s, aber keine gesamte Lobby Deadline. NET-03 bleibt Owner des Compatibility/Ready-Wire-Vertrags.

- **1** · Bestehende Ready Barrier und Lobby-Heartbeat-Regressions erhalten.
- **2** · Explizite Allocation/Connect/Content Ready/Start Deadlines als validiertes Server Profile definieren.
- **3** · Privaten Community-Waiting-Modus von reserviertem Competitive Match unterscheiden.
- **4** · Roster unvollständig, Ready spät, Peer ersetzt, Map-Mismatch und Timeout eindeutig behandeln.
- **5** · Ready-State und Grund an Client/Monitoring veröffentlichen, keine Render-Bereitschaft serverseitig vortäuschen.

**Abnahme:** SRV-T08/T09: Timer bleibt bis bestätigtem Start stehen; unvollständige reservierte Lobby endet definiert; keine erfundenen Standardfristen.

**Abhängigkeiten:** ENG · P0 · SRV-04 · Process-, Match- und Session-Lifecycle mit validierten Transitionen trennen; NEM · P0 · SRV-01 · HostedRound mechanisch in Runtime-, Match- und Transport-Verantwortungen schneiden; NEM · P0 · NET-03 · Match Compatibility Manifest und Ready-/Lifecycle-Integration

**Quelle:** [game/src/net/FacilityMatch.cpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/net/FacilityMatch.cpp) · [game/src/net/FacilityMatchClient.cpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/net/FacilityMatchClient.cpp) · [game/src/GameApp.cpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/GameApp.cpp) · [game/src/net/GameAppMatch.cpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/net/GameAppMatch.cpp) · [tests/hosted_match.py](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/tests/hosted_match.py) · [tests/match_lobby_timeout_tests.cpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/tests/match_lobby_timeout_tests.cpp)

↳ [NEM · P0 · SRV-04 · SRV-P04a · Allocation-, Lobby- und Ready-Deadlines ergänzen](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/SRV.md#nem-a6cd608d)
SRV-T08/T09: Timer bleibt bis bestätigtem Start stehen; unvollständige reservierte Lobby endet definiert; keine erfundenen Standardfristen.

**NEM · P1 · SRV-04 · SRV-P04b · Match Roster, Slot Reservation und Team-Zuordnung validieren** · **Offen**

Join-Reihenfolge vergibt Slots und Teams alternieren per slot % 2. Langfristig braucht ein zugeteilter Match stabile Reservation, Identität, Team und Slot unabhängig vom Endpoint. Kein eigenständiger Account-Service in diesem Slice.

- **1** · Roster-Datenvertrag mit MatchInstanceId, Player Identity, Team, Slot und Reservation definieren.
- **2** · Map-Kapazität und eindeutige Slots vor Admission validieren; Direct-Connect-Fallback erhalten.
- **3** · Session Tickets über NET-Vertrag konsumieren, keine IP-Adresse als Identität.
- **4** · Doppelte Reservation, falsche Epoch, Teamwechsel und konkurrierende Admission ablehnen.
- **5** · Party-/Team-Balance als spätere Game-/Backend-Policy dokumentieren.

**Abnahme:** SRV-T08/T11/T12/T26: keine doppelt belegten Slots, konsistente reservierte Teams und gültige Direct-Connect-Legacy-Pfade.

**Abhängigkeiten:** ENG · P0 · SRV-04 · Process-, Match- und Session-Lifecycle mit validierten Transitionen trennen; NEM · P0 · SRV-04 · Allocation-, Lobby- und Ready-Deadlines ergänzen; ENG · P1 · NET-03 · Geschützte Session-, Connection- und Epoch-Verträge integrieren

**Quelle:** [game/src/net/FacilityMatch.cpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/net/FacilityMatch.cpp) · [game/src/net/MatchRules.cpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/net/MatchRules.cpp) · [game/src/net/LoreMatchLayout.cpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/net/LoreMatchLayout.cpp) · [assets/maps/multiplayer/helion.match](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/assets/maps/multiplayer/helion.match) · [assets/maps/multiplayer/nysa.match](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/assets/maps/multiplayer/nysa.match)

↳ [NEM · P1 · SRV-04 · SRV-P04b · Match Roster, Slot Reservation und Team-Zuordnung validieren](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/SRV.md#nem-7fc66a8b)
SRV-T08/T11/T12/T26: keine doppelt belegten Slots, konsistente reservierte Teams und gültige Direct-Connect-Legacy-Pfade.

**NEM · P0 · SRV-04 · SRV-P04c · Playing Disconnect und Reconnect als Match-Policy integrieren** · **Offen**

Waiting Peer nach 8 s freigeben, Playing Peer unterbricht heute die gesamte Runde. Playing lastSeen folgt akzeptierten Commands; ohne neue/pending Commands fehlt separater Heartbeat in diesem Pfad. NET liefert geschützte Session/Transport und Command Recovery.

- **1** · Transport, Player Session und Match Policy trennen; Connection Heartbeat unabhängig von Gameplay Input konsumieren.
- **2** · Slot während definierter Reconnect-Frist reservieren, fehlende Eingaben über NET-Policy neutralisieren.
- **3** · Reconnect über gültige Identität/Epoch/Life prüfen und aktuellen Full State samt neuem Prediction Window liefern.
- **4** · Timeout-, Abandon- und Infrastrukturabbruch-Policy mit Owner abstimmen; keine Balance-Änderung ohne Gate.
- **5** · Unterbrechung, Reconnect nach Lebenswechsel, alte Nachrichten und Timeout in 1v1/6v6 testen.

**Abnahme:** SRV-T10–12: kein versehentlicher Match-Abbruch bei erlaubter Recovery; keine Übernahme alten Clientzustands.

**Abhängigkeiten:** ENG · P0 · SRV-04 · Process-, Match- und Session-Lifecycle mit validierten Transitionen trennen; NEM · P1 · SRV-04 · Match Roster, Slot Reservation und Team-Zuordnung validieren; ENG · P1 · NET-03 · Geschützte Session-, Connection- und Epoch-Verträge integrieren; NEM · P0 · NET-01 · NET-P02b · Match Command Gaps und Pending-Queue-Recovery korrigieren; ENG · P0 · NET-03 · Message Delivery Classes und getrennte ACK-Ebenen schneiden

**Quelle:** [game/src/net/FacilityMatch.cpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/net/FacilityMatch.cpp) · [game/src/net/FacilityMatchClient.cpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/net/FacilityMatchClient.cpp) · [game/src/net/MatchSimulation.cpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/net/MatchSimulation.cpp) · [game/include/nemisis/net/FacilityMatch.hpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/include/nemisis/net/FacilityMatch.hpp) · [tests/match_lobby_timeout_tests.cpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/tests/match_lobby_timeout_tests.cpp)

↳ [NEM · P0 · SRV-04 · SRV-P04c · Playing Disconnect und Reconnect als Match-Policy integrieren](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/SRV.md#nem-8c137f18)
SRV-T10–12: kein versehentlicher Match-Abbruch bei erlaubter Recovery; keine Übernahme alten Clientzustands.

**NEM · P1 · SRV-04 · SRV-P06c · Autoritative Spawn- und Respawn-Validierung erweitern** · **Offen**

Lore-Layouts validieren Slots, endliche Position/Yaw, Capsule-Overlap und beim Arena-Bau Boden/Collision. spawn() weist feste Positionen zu; aktuelle Dynamic Occupancy wird dort nicht allgemein neu bewertet. Gameplay-Balance bleibt Game-Policy.

- **1** · Spawn Candidates über gekochte Map-/Layout-Revision und stabile IDs laden.
- **2** · Clearance, Support, Bounds und relevante dynamische Bodies zum bestätigten Tick prüfen.
- **3** · Occupancy/Player Interaction aus PHY-Policy und Spawn-Schutz aus Gameplay übernehmen.
- **4** · Deterministisch alternative gültige Candidates beziehungsweise kontrollierten Fail-State auswählen.
- **5** · Helion/Nysa-Roster, belegte/ungültige Spawns, Rotation und Lebensgeneration testen.

**Abnahme:** SRV-T18: kein ungültiger Spawn im definierten aktuellen World State; bestehende Spawn- und Movement-Tests erhalten.

**Abhängigkeiten:** ENG · P0 · SRV-03 · Isolierte MatchInstance und immutable Simulation Snapshots definieren; ENG · P0 · PHY-03 · Gemeinsame Ray-/Shape-/Overlap-Query-API mit Filter und Fehlerstatus schneiden; ENG · P1 · PHY-06 · Character-/Dynamic-Body- und Character-Pair-Policies definieren; ENG · P1 · PHY-10 · PHY-P10a · Cooked Collision Shapes laden und World/Server anbinden

**Quelle:** [game/src/net/MatchRules.cpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/net/MatchRules.cpp) · [game/src/net/LoreMatchLayout.cpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/net/LoreMatchLayout.cpp) · [game/src/net/MatchSimulation.cpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/net/MatchSimulation.cpp) · [assets/maps/multiplayer/helion.match](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/assets/maps/multiplayer/helion.match) · [assets/maps/multiplayer/nysa.match](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/assets/maps/multiplayer/nysa.match)

↳ [NEM · P1 · SRV-04 · SRV-P06c · Autoritative Spawn- und Respawn-Validierung erweitern](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/SRV.md#nem-b346d109)
SRV-T18: kein ungültiger Spawn im definierten aktuellen World State; bestehende Spawn- und Movement-Tests erhalten.

**NEM · P0 · SRV-04 · SRV-P03c · Immutable Match Result und terminale Zustandszustellung definieren** · **Offen**

Finished sendet ungefähr alle vier Pulses, endet nach 40 terminalen Pulses (~0,667 s bei 60 Hz), ohne explizite Result-Bestätigung oder Persistenz. Match End bei Timer oder Score. Result-Gründe und Fairness-Regeln gemeinsam mit Game und NET festlegen.

- **1** · MatchResult mit MatchInstanceId, Epoch, Build/Manifest, End Tick, Result Reason und bestätigtem Team-/Player-State definieren.
- **2** · Score/Timer/Tie/Interrupt/Infrastructure Failure als eindeutige Endgründe modellieren.
- **3** · Logisch genau einmal finalisieren, danach keine Gameplay-Mutation erlauben.
- **4** · Zuverlässigen Delivery-/Receipt-Vertrag aus NET verwenden; bei Verlust Ergebnis abrufbar halten.
- **5** · Terminal Packet Loss, erneute Abfrage, Round Rotation und doppelte Events prüfen.

**Abnahme:** SRV-T13/T14/T17: finaler State bleibt unveränderlich und nachvollziehbar auch nach verlorenem Endpaket.

**Abhängigkeiten:** ENG · P0 · SRV-04 · Process-, Match- und Session-Lifecycle mit validierten Transitionen trennen; ENG · P0 · NET-03 · Message Delivery Classes und getrennte ACK-Ebenen schneiden; NEM · P1 · NET-05 · Autoritative Gameplay Event IDs und Prediction-/Feedback-Dedup integrieren; NEM · P0 · NET-10 · Simultaneous Gameplay Resolution als explizite Match-Regel definieren

**Quelle:** [game/src/net/FacilityMatch.cpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/net/FacilityMatch.cpp) · [game/src/net/FacilityMatchClient.cpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/net/FacilityMatchClient.cpp) · [game/src/net/MatchSimulation.cpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/net/MatchSimulation.cpp) · [game/include/nemisis/net/FacilityMatch.hpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/include/nemisis/net/FacilityMatch.hpp) · [game/src/net/FacilityMatchCodec.cpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/net/FacilityMatchCodec.cpp)

↳ [NEM · P0 · SRV-04 · SRV-P03c · Immutable Match Result und terminale Zustandszustellung definieren](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/SRV.md#nem-fc773f4e)
SRV-T13/T14/T17: finaler State bleibt unveränderlich und nachvollziehbar auch nach verlorenem Endpaket.

**ENG · P1 · SRV-04 · SRV-P04d · Bounded Result Outbox und idempotente Übergabe vorbereiten** · **Offen**

Der vorhandene Host gibt MATCH_RESULT aus und verwirft danach die Runde. Die künftige persistente Result-Infrastruktur gehört außerhalb des Simulationsthreads; noch kein Account/Ranked-Backend voraussetzen.

- **1** · Finalisierte Result Records transaktional an begrenzte persistente lokale Outbox übergeben.
- **2** · Idempotency Key aus Match Identity und Version; duplicate Submit liefert dasselbe logische Ergebnis.
- **3** · Retry mit begrenztem Backoff und eindeutiger Ack/Commit-Semantik; externe IO niemals im Tick.
- **4** · Byte-/Age-Budget, Disk-Failure, Restart Recovery und Allocation-Stopp bei voller Outbox definieren.
- **5** · Fake Result Service mit Offline-, duplicate- und crash-between-persist/ack-Szenarien prüfen.

**Abnahme:** SRV-T13/T14/T28: finalisierte Result Records nicht verloren oder doppelt logisch angewandt; konkrete Speichergrenzen dokumentieren.

**Abhängigkeiten:** NEM · P0 · SRV-04 · Immutable Match Result und terminale Zustandszustellung definieren

**Quelle:** [game/src/net/FacilityMatch.cpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/net/FacilityMatch.cpp) · [engine/src/core/Log.cpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/core/Log.cpp) · [game/include/nemisis/net/FacilityMatch.hpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/include/nemisis/net/FacilityMatch.hpp)

↳ [ENG · P1 · SRV-04 · SRV-P04d · Bounded Result Outbox und idempotente Übergabe vorbereiten](../tasks/SRV.md#eng-2ccbe5de)
SRV-T13/T14/T28: finalisierte Result Records nicht verloren oder doppelt logisch angewandt; konkrete Speichergrenzen dokumentieren.

---

### SRV-05 · Headless Build Architecture

**Ziel:** Server-only Target-Grenzen schaffen, gemeinsame Simulationsbibliothek erhalten.

**Gate:** Release-Consumer ohne unnötige Vulkan-, Window-, Audio- und UI-Abhängigkeiten.

- **SRV-05 · neue Aufgaben im angezeigten Scope (0/2, Momentaufnahme)** · 0 %

**ENG · P1 · SRV-05 · SRV-P05a · Engine Target-Abhängigkeiten und Server-only Build-Grenzen schneiden** · **Offen**

Novacore::Engine ist ein statisches Sammel-Target mit Core/ECS/Assets/World/Animation/Render/Physics/Net. SDL/Vulkan lassen sich deaktivieren. Daraus allein folgt nicht, welche Objektdateien im finalen Binary landen. Jolt optional OFF; Adapter muss CPU-only bleiben.

- **1** · CMake Target-Graph, Link Map und tatsächliche Laufzeitabhängigkeiten im Headless und Graphical Build vergleichen.
- **2** · Kleine Core/Net/Physics/Simulation/Server-Grenzen zunächst intern oder Object Libraries; Novacore::Engine kompatibel halten.
- **3** · Server-only Release ohne SDL/Vulkan/Window/UI/Audio/GPU-Initialisierung nachweisen, CPU Gameplay-Pose erhalten.
- **4** · Optionales Jolt-Profil und Dependency-Versionen/FP-Vertrag mit PHY validieren.
- **5** · Installed SDK Consumer, bestehende Sandbox/Studio/Game Targets und Cross-Platform Build-Gates regressieren.

**Abnahme:** SRV-T19/T20: nachweisbare Link-/Runtime-Isolation, keine API- oder Consumer-Regressions.

**Abhängigkeiten:** ENG · P0 · SRV-01 · Novacore Server-Scaffold als tickbasierten Headless Smoke korrigieren; HQ · P0 · Revisionsregister vor Consumer-Test aktualisieren

**Quelle:** [CMakeLists.txt](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/CMakeLists.txt) · [CMakePresets.json](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/CMakePresets.json) · [cmake/NovacoreConfig.cmake.in](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/cmake/NovacoreConfig.cmake.in) · [cmake/FacilityMatch.cmake](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/cmake/FacilityMatch.cmake) · [cmake/Physics.cmake](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/cmake/Physics.cmake)

↳ [ENG · P1 · SRV-05 · SRV-P05a · Engine Target-Abhängigkeiten und Server-only Build-Grenzen schneiden](../tasks/SRV.md#eng-3e317ec3)
SRV-T19/T20: nachweisbare Link-/Runtime-Isolation, keine API- oder Consumer-Regressions.

**NEM · P1 · SRV-05 · SRV-P05b · Gameplay Eye Geometry von Camera Presentation isolieren** · **Offen**

nemisis_match kompiliert PlayerCameraRig.cpp; der Host braucht gameplayEyePosition, nicht Head Bob/FOV/Roll/visuelle Reconciliation. MOV besitzt Camera-/Stance-Verträge, NET besitzt Gameplay-Pose.

- **1** · Gameplay Eye Position und autoritative View Basis als presentation-unabhängige API extrahieren.
- **2** · Aufrufer MatchRules, PrivateMatch und lokale Presentation kompatibel migrieren.
- **3** · Bestätigte Capsule Height/Stance aus PHY/MOV verwenden, keine Render-/IK-Pose als Autorität.
- **4** · Reduzierte CPU Gameplay-Pose über NET-/Animation-Vertrag einbinden; kein GPU Skinning im Host.
- **5** · Identische Eye-/View- und Gameplay-Query-Fixtures in Headless und Client prüfen.

**Abnahme:** SRV-T19/T20: keine unbeabsichtigte Änderung an Eye Geometry und Prediction; keine Render-Abhängigkeit im Gameplay-Vertrag.

**Abhängigkeiten:** ENG · P1 · SRV-05 · Engine Target-Abhängigkeiten und Server-only Build-Grenzen schneiden; NEM · P0 · MOV-04 · Bestätigte Stance Height und Landing Events in Nemisis übernehmen; NEM · P1 · MOV-08 · MOV-P09b · Collision-aware Camera Travel und visuelle Reconciliation verbessern; NEM · P1 · NET-10 · NET-P09 · Gameplay-Hitbox-Rig/Gameplay-Pose als Match-Consumer integrieren

**Quelle:** [cmake/FacilityMatch.cmake](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/cmake/FacilityMatch.cmake) · [game/src/net/MatchRules.cpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/net/MatchRules.cpp) · [game/src/net/PrivateMatch.cpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/net/PrivateMatch.cpp) · [game/src/net/GameAppMatch.cpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/net/GameAppMatch.cpp)

↳ [NEM · P1 · SRV-05 · SRV-P05b · Gameplay Eye Geometry von Camera Presentation isolieren](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/SRV.md#nem-666daea3)
SRV-T19/T20: keine unbeabsichtigte Änderung an Eye Geometry und Prediction; keine Render-Abhängigkeit im Gameplay-Vertrag.

---

### SRV-06 · Gameplay Packages & Resources

**Ziel:** AST/PHY Server Closure tatsächlich im Host verwenden.

**Gate:** Expliziter Package Root, validierte Gameplay-Daten, getrennte immutable und mutable Lebensdauer.

- **SRV-06 · neue Aufgaben im angezeigten Scope (0/3, Momentaufnahme)** · 0 %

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

**ENG · P1 · SRV-06 · SRV-P06d · Immutable Map Resource Cache und Warm-Load-Lifetime integrieren** · **Offen**

runFacilityMatchServer hält pro Rotation-Map ein MatchArena-Objekt und preloads alle Maps. Bei großen gekochten Maps kann das teuer werden; mutable Rewind History darf nicht geteilt werden. AST Handles/Leases und PHY Shape Registry bleiben kanonisch.

- **1** · MapSimulationAsset als immutable Shape-/BVH-/Spawn-/Surface-/Gameplay-Referenz definieren.
- **2** · Aktuelles Match vollständig pinnen, optionale nächste Map warm laden; weitere Metadata vorab validieren.
- **3** · Cold/Warm Load, Bytes, high-water und Cache Budget messen; kein Evict aktiver autoritativer Daten.
- **4** · Generational Asset Lease für History und dynamische Instanzen bis zu letzter Nutzung halten.
- **5** · Rotation, zwei Instanzen einer Map, fehlende Daten, Cancel und Memory Pressure prüfen.

**Abnahme:** SRV-T07/T17/T22/T24: keine veralteten Shape Handles, keine Cross-Match-History, begrenzte Cache Residency.

**Abhängigkeiten:** ENG · P0 · SRV-03 · Isolierte MatchInstance und immutable Simulation Snapshots definieren; ENG · P0 · AST-07 · Typisierte Asset Handles, Revisionen und CPU-Leases entwickeln; ENG · P0 · PHY-06 · PHY-P07 · Dirty Static Sync, Native Shape Sharing und Batch Insert; ENG · P1 · PHY-10 · PHY-P10a · Cooked Collision Shapes laden und World/Server anbinden; ENG · P0 · AST-06 · Versionierte Asset-Packages und Client-/Server-Closure pilotieren

**Quelle:** [game/src/net/FacilityMatch.cpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/net/FacilityMatch.cpp) · [game/include/nemisis/net/MatchRules.hpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/include/nemisis/net/MatchRules.hpp) · [game/src/dev/GreyboxWorld.cpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/dev/GreyboxWorld.cpp) · [game/src/net/LoreMatchLayout.cpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/net/LoreMatchLayout.cpp)

↳ [ENG · P1 · SRV-06 · SRV-P06d · Immutable Map Resource Cache und Warm-Load-Lifetime integrieren](../tasks/SRV.md#eng-1a12182e)
SRV-T07/T17/T22/T24: keine veralteten Shape Handles, keine Cross-Match-History, begrenzte Cache Residency.

**ENG · P1 · SRV-06 · SRV-P08a · Server Memory Scope, Allocator-Budgets und High-Water Telemetrie definieren** · **Offen**

Heute 12 Spieler, 64 Challenges, 13 History Slots, 120 Inputs/Peer, 1000 Histogram-Buckets. std::map pro Peer erzeugt Nodes; NET owns Command Buffer. Neue Worlds/History/Replication brauchen getrennte Byte- und Lifetime-Grenzen.

- **1** · Persistent/Match/Tick/Worker/Packet/Immutable Asset Lifetime getrennt inventarisieren.
- **2** · NET Receive Window und Snapshot Pools sowie PHY Scratch nutzen, keine parallelen Allocator-Systeme bauen.
- **3** · Ressourcen- und Allokations-Counter, RSS/PSS, Peak, Scratch-High-Water und History Bytes erfassen.
- **4** · Per-match Cleanup nach Rotation, Stop und Failure nachweisen; Caches separat als begrenzt dokumentieren.
- **5** · Memory Pressure und Full Queue kontrolliert behandeln; keine Spielregeln im Failure-Pfad verändern.

**Abnahme:** SRV-T17/T23/T24: kein unerklärtes wachsendes Memory/Handle/Thread-Budget über wiederholte Matches.

**Abhängigkeiten:** ENG · P0 · SRV-03 · Isolierte MatchInstance und immutable Simulation Snapshots definieren; NEM · P0 · SRV-00 · Server-Ressourcenbaseline und System-Slices erfassen; ENG · P1 · PHY-08 · Physics Hot Data, Query Scratch und Batch-Queries benchmarken; ENG · P1 · NET-07 · NET-P08b · Field-level Deltas, Packetization und bounded Snapshot Buffers

**Quelle:** [game/src/net/FacilityMatch.cpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/net/FacilityMatch.cpp) · [game/include/nemisis/net/MatchRules.hpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/include/nemisis/net/MatchRules.hpp) · [engine/include/novacore/ecs/World.hpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/include/novacore/ecs/World.hpp) · [engine/src/core/Log.cpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/core/Log.cpp)

↳ [ENG · P1 · SRV-06 · SRV-P08a · Server Memory Scope, Allocator-Budgets und High-Water Telemetrie definieren](../tasks/SRV.md#eng-612691ea)
SRV-T17/T23/T24: kein unerklärtes wachsendes Memory/Handle/Thread-Budget über wiederholte Matches.

---

### SRV-07 · Server Performance & Scaling

**Ziel:** Single-Match-Kosten messen, erst danach Worker und Multi-Process-Last erhöhen.

**Gate:** Nachgewiesene P99/Deadline- und Ressourcenbudgets auf Referenzhardware.

- **SRV-07 · neue Aufgaben im angezeigten Scope (0/2, Momentaufnahme)** · 0 %

**ENG · P1 · SRV-07 · SRV-P08b · Single-writer Server Job- und Snapshot-Publish-Vertrag evaluieren** · **Offen**

Host serialisiert Receive, Simulation, Encoding und Send. ECS non-const getComponent kann über store<T>() neue Stores anlegen. Unkoordinierte parallele Lesezugriffe sind nicht automatisch sicher. PHY-Jolt-Jobs und NET Snapshot Contracts bleiben gemeinsame Basis.

- **1** · Serial Baseline profilieren und nur belegte Engpässe parallelisieren.
- **2** · Immutable Replication Snapshot für Encoding Jobs; World Mutation bleibt eindeutig seriell.
- **3** · Read-only historical queries und CPU Gameplay Pose mit expliziten Daten-/Scratch-Scopes ausführen.
- **4** · Gemeinsamen Core Scheduler nutzen, keine konkurrierenden Pool-Größen oder unkontrollierte Worker erzeugen.
- **5** · Thread-Sanitizer soweit verfügbar, Replay Parity, Job Wait/CPU/Deadline und Worst-case Benchmarks ausführen.

**Abnahme:** SRV-T20/T22/T23: messbarer Nutzen ohne Data Races, World-Mutation oder unkontrolliertes Scheduling; optionaler Fallback seriell.

**Abhängigkeiten:** NEM · P0 · SRV-03 · Nemisis advanceMatch an einen deterministischen Tick-Systemgraph anbinden; ENG · P1 · SRV-06 · Server Memory Scope, Allocator-Budgets und High-Water Telemetrie definieren; ENG · P1 · PHY-08 · PHY-P09 · Thread-sichere Jolt Contact Capture und Job-System-Integration; ENG · P1 · NET-07 · Network Entity-/Component-Registry und versionierte Owner-/Remote-Schemas; ENG · P1 · NET-07 · NET-P08b · Field-level Deltas, Packetization und bounded Snapshot Buffers; ENG · P1 · NET-09 · Fractional History Sampling und read-only Query Context integrieren; NEM · P1 · NET-10 · NET-P09 · Gameplay-Hitbox-Rig/Gameplay-Pose als Match-Consumer integrieren

**Quelle:** [game/src/net/FacilityMatch.cpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/net/FacilityMatch.cpp) · [engine/include/novacore/ecs/World.hpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/include/novacore/ecs/World.hpp) · [game/include/nemisis/net/MatchRules.hpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/include/nemisis/net/MatchRules.hpp) · [game/src/net/MatchSimulation.cpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/net/MatchSimulation.cpp)

↳ [ENG · P1 · SRV-07 · SRV-P08b · Single-writer Server Job- und Snapshot-Publish-Vertrag evaluieren](../tasks/SRV.md#eng-fede2200)
SRV-T20/T22/T23: messbarer Nutzen ohne Data Races, World-Mutation oder unkontrolliertes Scheduling; optionaler Fallback seriell.

**NEM · P1 · SRV-07 · SRV-P08c · CPU Scheduling und Multi-Process Capacity Benchmark durchführen** · **Offen**

Ein Match pro Prozess/Port ist aktueller Host-Vertrag und erste Production-Empfehlung. Historischer P99 7,4 ms ist keine mittlere CPU-Zeit und keine belastbare Dichte-Angabe. Kapazität aus tatsächlich bestandenen Laststufen ableiten.

- **1** · 1/2/4/8 parallele Server-Prozesse auf dokumentierter Hardware mit getrennten Clients messen.
- **2** · CPU-Zeit, Start Lateness, Deadline Miss, RSS/PSS, Netzwerk und Ressourcenreserve erfassen.
- **3** · OS Default versus Affinity, SMT, Worker Placement und cgroup CPU Quotas A/B vergleichen.
- **4** · 60 Hz zunächst, 90/120/128 nur mit gleichen Profiles und erneuter Parität; Deadline- und CPU-Telemetrie getrennt.
- **5** · Sichere Laststufe aus wiederholt bestandenen Gates minus dokumentierter Reserve bestimmen, keine erfundenen Hostzahlen.

**Abnahme:** SRV-T21/T22/T23/T24: Referenzkapazität samt Hardware/Map/Rate/Net/Seed/Reserve; keine Zahl aus P99 allein.

**Abhängigkeiten:** NEM · P0 · SRV-00 · Server-Ressourcenbaseline und System-Slices erfassen; ENG · P1 · SRV-06 · Server Memory Scope, Allocator-Budgets und High-Water Telemetrie definieren; ENG · P0 · SRV-02 · Gemeinsames Simulation Timing Profile mit Sekunden-zu-Ticks-Vertrag; NEM · P0 · NET-11 · NET-P10a · Bestehenden UDP-Impairment-Relay für reproduzierbare Profile ausbauen

**Quelle:** [game/src/net/FacilityMatch.cpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/net/FacilityMatch.cpp) · [tests/hosted_match.py](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/tests/hosted_match.py) · [game/src/net/LoreProfile.cpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/net/LoreProfile.cpp) · [docs/recovery/PROGRESS.md#L1447-L1472](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/docs/recovery/PROGRESS.md#L1447-L1472)

↳ [NEM · P1 · SRV-07 · SRV-P08c · CPU Scheduling und Multi-Process Capacity Benchmark durchführen](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/SRV.md#nem-923f7317)
SRV-T21/T22/T23/T24: Referenzkapazität samt Hardware/Map/Rate/Net/Seed/Reserve; keine Zahl aus P99 allein.

---

### SRV-08 · Operational Reliability

**Ziel:** Health, Stop/Drain, Logging und Failure Recovery kontrolliert ausführen.

**Gate:** Fehler sichtbar, keine neue Allocation bei Degraded/Draining, keine blockierende externe I/O im Tick.

- **SRV-08 · neue Aufgaben im angezeigten Scope (0/4, Momentaufnahme)** · 0 %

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

↳ [ENG · P0 · SRV-08 · SRV-P03d · Server Health, Readiness und Simulation Liveness definieren](../tasks/SRV.md#eng-a324c1a7)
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

↳ [ENG · P1 · SRV-08 · SRV-P08d · Structured Server Logs, bounded Exporter und aggregierbare Metriken anbinden](../tasks/SRV.md#eng-41304189)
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

↳ [ENG · P0 · SRV-08 · SRV-P03e · Stop-Token, Drain und RAII-Shutdown-Vertrag implementieren](../tasks/SRV.md#eng-cbdaae7b)
SRV-T15/T16/T17: vorhersehbare Exit-Gründe, keine referenzierten Ressourcen nach Freigabe und kein verlorener finalisierter Zustand im definierten Graceful-Pfad.

**NEM · P1 · SRV-08 · SRV-P04e · Runtime-Failure-Klassifikation und begrenzte Management-Hooks integrieren** · **Offen**

Startup-Exceptions werden in CLI klassifiziert; aktiver Match-Fehler, Supervisor Replacement und administrative Drain-Regeln sind noch keine vollständige Production Policy. Kein ungeschütztes öffentliches RCON.

- **1** · Asset/Bind/Config/Simulation/Service/Process Failure als unterschiedliche Gründe behandeln.
- **2** · Management read-only Status und authentifizierte Drain/Stop/Profile-next-match Hooks über getrennten Kanal.
- **3** · Development/QA/Community/Competitive Profiles und erlaubte Debug-Funktionen einschränken.
- **4** · Crash Artifacts und Match Infrastructure Abort mit Result Identity speichern; kein sofortiger nahtloser Live-Failover versprechen.
- **5** · Fault Injection für Hang, Dienstfehler, invalid state und unerwarteten Exit mit Supervisor-Integration prüfen.

**Abnahme:** SRV-T16/T25/T27/T28: Fehlerklassifikation, kontrollierte Recovery und keine unautorisierten Zustandsänderungen.

**Abhängigkeiten:** ENG · P0 · SRV-08 · Server Health, Readiness und Simulation Liveness definieren; ENG · P0 · SRV-08 · Stop-Token, Drain und RAII-Shutdown-Vertrag implementieren; ENG · P1 · SRV-04 · Bounded Result Outbox und idempotente Übergabe vorbereiten; NEM · P0 · SRV-02 · Host-Überlastungs- und Deadline-Recovery-Policy anbinden; ENG · P1 · NET-03 · Geschützte Session-, Connection- und Epoch-Verträge integrieren

**Quelle:** [game/src/net/FacilityMatch.cpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/net/FacilityMatch.cpp) · [game/src/net/MatchCommandLine.cpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/net/MatchCommandLine.cpp) · [game/src/net/MatchSimulation.cpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/net/MatchSimulation.cpp) · [docs/HOSTING.md](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/docs/HOSTING.md)

↳ [NEM · P1 · SRV-08 · SRV-P04e · Runtime-Failure-Klassifikation und begrenzte Management-Hooks integrieren](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/SRV.md#nem-9edfc2fb)
SRV-T16/T25/T27/T28: Fehlerklassifikation, kontrollierte Recovery und keine unautorisierten Zustandsänderungen.

---

### SRV-09 · Linux Deployment

**Ziel:** Eigenständiges versioniertes Server Release ohne IDE/Checkout.

**Gate:** Clean-install Test, Supervisor, Ressourcen- und Berechtigungsprofil sowie Rollback.

- **SRV-09 · neue Aufgaben im angezeigten Scope (0/3, Momentaufnahme)** · 0 %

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

**NEM · P1 · SRV-09 · SRV-P05e · systemd Host Supervisor, Berechtigungs- und Shutdown-Profil pilotieren** · **Offen**

Heute manuelle Prozesse pro Port; kein nachgewiesener Supervisor. Erst lokalen/privaten Linux-Testdienst betreiben, keine öffentliche Freigabe ohne geschützten NET-Transport und Management-Vertrag.

- **1** · Nicht privilegierten Service User und expliziten Package Root/WorkingDirectory konfigurieren.
- **2** · Readiness und Simulation Watchdog an tatsächlichen Runtime Progress koppeln, Restart-Policy und Stop Deadline definieren.
- **3** · CPU/Memory/IO-Ressourcenprofil, getrennte Logs und persistente Result Outbox berücksichtigen.
- **4** · Start, Bind Failure, Drain, SIGTERM, unerwarteten Exit und kontrollierten Ersatz testen.
- **5** · Runbook mit Installation/Status/Stop/Rollback, keine Secrets in Repository oder Logs.

**Abnahme:** SRV-T15/T16/T19/T25: wiederholbares privates Testdeployment mit kontrolliertem Exit; kein öffentlicher Host ohne zusätzliche Gates.

**Abhängigkeiten:** NEM · P1 · SRV-09 · Eigenständiges Linux-x86-64 Release Package und Clean-Install-Test herstellen; ENG · P0 · SRV-08 · Server Health, Readiness und Simulation Liveness definieren; ENG · P0 · SRV-08 · Stop-Token, Drain und RAII-Shutdown-Vertrag implementieren; NEM · P1 · SRV-08 · Runtime-Failure-Klassifikation und begrenzte Management-Hooks integrieren

**Quelle:** [docs/HOSTING.md](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/docs/HOSTING.md) · [game/src/net/FacilityMatch.cpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/net/FacilityMatch.cpp) · [game/src/net/MatchCommandLine.cpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/net/MatchCommandLine.cpp)

↳ [NEM · P1 · SRV-09 · SRV-P05e · systemd Host Supervisor, Berechtigungs- und Shutdown-Profil pilotieren](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/SRV.md#nem-1ee53831)
SRV-T15/T16/T19/T25: wiederholbares privates Testdeployment mit kontrolliertem Exit; kein öffentlicher Host ohne zusätzliche Gates.

**NEM · P2 · SRV-09 · SRV-P05f · OCI Container und versionierte Release-/Rollback-Runbooks evaluieren** · **Offen**

Container ist eine Deployment-Option nach funktionierendem eigenständigem Release, kein Ersatz für Headless-/Simulation-Gates. Keine vorhandene Container-Installation behaupten.

- **1** · Immutable minimal runtime image aus validiertem Server Package erstellen; Build Tools/Authoring Assets ausschließen.
- **2** · Non-root, externe Config, Ressourcenlimits und persistente Result Outbox definieren.
- **3** · Readiness, Health, Stop/Drain und graceful termination mit realem Host testen.
- **4** · Canary und Rollback auf vorher validierten Build/Manifest durchführen; aktive Matches nicht live austauschen.
- **5** · Image digest, Dependencies, Lizenz-/SBOM-Inventar, Startzeit und Ressourcenvergleich dokumentieren.

**Abnahme:** SRV-T19/T25/T28: reproduzierbarer Container-Kandidat und unabhängiger Paketpfad; nur nach gemessenem Nutzen freigeben.

**Abhängigkeiten:** NEM · P1 · SRV-09 · Eigenständiges Linux-x86-64 Release Package und Clean-Install-Test herstellen; NEM · P1 · SRV-09 · systemd Host Supervisor, Berechtigungs- und Shutdown-Profil pilotieren; NEM · P1 · SRV-07 · CPU Scheduling und Multi-Process Capacity Benchmark durchführen

**Quelle:** [CMakePresets.json](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/CMakePresets.json) · [cmake/FacilityMatch.cmake](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/cmake/FacilityMatch.cmake) · [docs/HOSTING.md](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/docs/HOSTING.md)

↳ [NEM · P2 · SRV-09 · SRV-P05f · OCI Container und versionierte Release-/Rollback-Runbooks evaluieren](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/SRV.md#nem-ded0b173)
SRV-T19/T25/T28: reproduzierbarer Container-Kandidat und unabhängiger Paketpfad; nur nach gemessenem Nutzen freigeben.

---

### SRV-10 · Fleet & Online Infrastructure

**Ziel:** Spätere Allocation und Regionen als getrennte Control Plane evaluieren.

**Gate:** Einzelhost- und 1v1/6v6-Gates zuerst; keine vorzeitigen Online-Service-Zusagen.

- **SRV-10 · neue Aufgaben im angezeigten Scope (0/3, Momentaufnahme)** · 0 %

**ENG · P2 · SRV-10 · SRV-P10a · Server Instance Inventory und Allocation Lifecycle entwerfen** · **Offen**

Langfristige Control Plane, erst nach 1v1/6v6-/Release-Gates. Serverinstance, Region, Build/Manifest, Endpoint, Health, Capacity und Allocation State müssen eindeutig sein. Ein Match pro Prozess bleibt Baseline.

- **1** · Inventory Descriptor und Lifecycle Ready/Reserved/Allocated/Draining mit Lease/Timeout definieren.
- **2** · Atomare Reservierung und Revalidation bei veraltetem Inventory; keine doppelte Serverzuordnung.
- **3** · Server Health und Simulation Progress als Allocation-Prädikat, nicht bloß Prozess-Liveness.
- **4** · Session Tickets über NET/Auth-Vertrag, Roster/Match Profile über Game-Policy zuordnen.
- **5** · Lokalen Fake Allocator mit parallelen Requests, Timeout, Host Crash und Lease-Recovery prüfen.

**Abnahme:** SRV-T26: keine doppelte Zuteilung; Build/Region/Manifest/Capacity kompatibel; noch kein produktiver Fleet-Betrieb.

**Abhängigkeiten:** ENG · P0 · SRV-08 · Server Health, Readiness und Simulation Liveness definieren; NEM · P1 · SRV-04 · Match Roster, Slot Reservation und Team-Zuordnung validieren; NEM · P1 · SRV-09 · Eigenständiges Linux-x86-64 Release Package und Clean-Install-Test herstellen; NEM · P1 · SRV-07 · CPU Scheduling und Multi-Process Capacity Benchmark durchführen; NEM · P0 · Facility mit zwei echten Clients manuell abnehmen; NEM · P2 · 6v6 und weitere Modi entscheiden; NEM · P0 · SRV-12 · Server Production Readiness, Capacity/Soak/Recovery und Owner-Gates abnehmen

**Quelle:** [docs/HOSTING.md](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/docs/HOSTING.md) · [game/src/net/FacilityMatch.cpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/net/FacilityMatch.cpp) · [engine/include/novacore/net/Server.hpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/include/novacore/net/Server.hpp)

↳ [ENG · P2 · SRV-10 · SRV-P10a · Server Instance Inventory und Allocation Lifecycle entwerfen](../tasks/SRV.md#eng-ac601b83)
SRV-T26: keine doppelte Zuteilung; Build/Region/Manifest/Capacity kompatibel; noch kein produktiver Fleet-Betrieb.

**NEM · P2 · SRV-10 · SRV-P10b · Fleet Controller, Ready Reserve und Rolling Update als Pilot evaluieren** · **Offen**

Manuelle Prozesse/systemd zuerst. Agones/Kubernetes als späterer Kandidat, erst nach gemessener Lastgrenze und verifiziertem Lifecycle; keine Clusterinstallation im Audit.

- **1** · Host Controller über vorhandene Health/Drain/Allocation-Schnittstellen anbinden.
- **2** · Cold Start und Ready Reserve aus realen Allocation-/Startup-Zeiten ableiten.
- **3** · Neue Version auf Canary, neue Allocations umleiten, alte aktive Matches drainen.
- **4** · Agones Fleet/Allocation/Autoscaling als Research vergleichen; keine eigenen konkurrierenden Orchestratoren entwickeln.
- **5** · Versioned Rollout, Rollback, Node-/Process-Failure und fehlende Kapazität im Testpool prüfen.

**Abnahme:** SRV-T25/T26: Pilot erhält laufende Matches bei normalen Updates und vermeidet Überbuchung; Entscheidung über größere Fleet offen.

**Abhängigkeiten:** ENG · P2 · SRV-10 · Server Instance Inventory und Allocation Lifecycle entwerfen; NEM · P1 · SRV-09 · systemd Host Supervisor, Berechtigungs- und Shutdown-Profil pilotieren; NEM · P2 · SRV-09 · OCI Container und versionierte Release-/Rollback-Runbooks evaluieren; NEM · P1 · SRV-08 · Runtime-Failure-Klassifikation und begrenzte Management-Hooks integrieren

**Quelle:** [docs/HOSTING.md](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/docs/HOSTING.md) · [docs/recovery/ROADMAP.md](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/docs/recovery/ROADMAP.md) · [game/src/net/FacilityMatch.cpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/net/FacilityMatch.cpp)

↳ [NEM · P2 · SRV-10 · SRV-P10b · Fleet Controller, Ready Reserve und Rolling Update als Pilot evaluieren](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/SRV.md#nem-adf68b53)
SRV-T25/T26: Pilot erhält laufende Matches bei normalen Updates und vermeidet Überbuchung; Entscheidung über größere Fleet offen.

**NEM · P2 · SRV-10 · SRV-P10c · Regionale QoS- und Matchmaking-/Online-Service-Verträge spezifizieren** · **Offen**

Recovery Roadmap verschiebt Matchmaking, Accounts und Progression ausdrücklich hinter verifizierten Zweispieler-Match. Daher Research/Entscheidung, keine Feature-Zusage. Single-region Playtest vor mehreren Regionen.

- **1** · Identity/Party/Queue/Allocation/Session Ticket/Result Service als getrennte spätere Control-Plane-Verträge dokumentieren.
- **2** · QoS Messplan mit RTT, Jitter, Loss, Gruppenausreißern und verfügbarer Region-Kapazität erstellen.
- **3** · Skill/Party/Queue Age/Mode/Build Kriterien als Owner-Entscheidungen, keine Ranked-Policy erfinden.
- **4** · Messbare Cold Start-, Ready Reserve- und Betriebs-/Kostenparameter aus Capacity Tests verwenden.
- **5** · Minimalen Single-region Allocation Pilot gegen Multi-region-Kandidaten vergleichen und Freigabe dokumentieren.

**Abnahme:** Entscheidungsnachweis nach SRV-12/NET-Gates; kein vorgezogener Account-/Progression-/Matchmaking-Build.

**Abhängigkeiten:** ENG · P2 · SRV-10 · Server Instance Inventory und Allocation Lifecycle entwerfen; NEM · P0 · Facility mit zwei echten Clients manuell abnehmen; NEM · P2 · 6v6 und weitere Modi entscheiden; NEM · P0 · SRV-12 · Server Production Readiness, Capacity/Soak/Recovery und Owner-Gates abnehmen

**Quelle:** [docs/recovery/ROADMAP.md](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/docs/recovery/ROADMAP.md) · [docs/HOSTING.md](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/docs/HOSTING.md) · [game/include/nemisis/net/MatchRules.hpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/include/nemisis/net/MatchRules.hpp)

↳ [NEM · P2 · SRV-10 · SRV-P10c · Regionale QoS- und Matchmaking-/Online-Service-Verträge spezifizieren](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/SRV.md#nem-740361ba)
Entscheidungsnachweis nach SRV-12/NET-Gates; kein vorgezogener Account-/Progression-/Matchmaking-Build.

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

↳ [ENG · P1 · SRV-11 · SRV-P09b · Autoritativen Headless Replay Runner und Checkpoint-Contract entwickeln](../tasks/SRV.md#eng-4d679af2)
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

↳ [STU · P1 · SRV-11 · SRV-P09c · Server Inspector und Local Host Launcher in Diagnostics integrieren](../../studio/tasks/SRV.md#stu-56530bf8)
SRV-T06/T15/T19/T27: echte Hostdaten und Fehlerzustände, kein vorgetäuschter Status oder ungeschützte Runtime-Mutation.

---

### SRV-12 · Production Acceptance

**Ziel:** Echte Release-, WAN-, Capacity-, Recovery- und Soak-Nachweise zusammenführen.

**Gate:** Gates mit exakten Revisionen, Lastprofilen, gemessenen Grenzen und Owner-Abnahme.

- **SRV-12 · neue Aufgaben im angezeigten Scope (0/2, Momentaufnahme)** · 0 %

**ENG · P0 · SRV-12 · SRV-P05g · Server Runtime-, Scheduler- und unabhängige SDK-/Package-Gates abnehmen** · **Offen**

Bestehende grüne CI ist Debug/Headless-Evidenz am jeweiligen SHA; Game pin != Engine main. Dieses Gate bündelt ausschließlich SRV Runtime/Package-Akzeptanz. PHY/NET/AST/MOV behalten ihre kanonischen Contract Gates.

- **1** · G1/G2 exact revisions, Profile/World/Physics/Movement/Transport Contracts mit vorhandenen Tests prüfen.
- **2** · G3/G4 echte Host-/Clientprozesse, clean install und Link-/Runtime-Dependency Evidence erfassen.
- **3** · SRV-T01–20 relevante Runtime-/Package-/Lifecycle-Regressions auf Linux und Windows ausführen.
- **4** · Keine grünen Marks für Hardware, WAN, Security oder grafische Abnahme allein aus CI ableiten.
- **5** · Build-/Package-Hash, Logs, negative Kontrollen, Testreport und verbliebene Blocker dokumentieren.

**Abnahme:** G1–G5 erfüllt im vereinbarten Scope; kein automatischer Repin, Merge oder Production-Status.

**Abhängigkeiten:** NEM · P0 · SRV-01 · HostedRound mechanisch in Runtime-, Match- und Transport-Verantwortungen schneiden; ENG · P0 · SRV-02 · Absoluten Fixed-Tick Scheduler mit bounded Catch-up entwickeln; ENG · P1 · SRV-05 · Engine Target-Abhängigkeiten und Server-only Build-Grenzen schneiden; NEM · P0 · SRV-06 · Expliziten Server Package Root und Gameplay-Manifest-Consumer anbinden; NEM · P1 · SRV-09 · Eigenständiges Linux-x86-64 Release Package und Clean-Install-Test herstellen; ENG · P0 · SRV-08 · Stop-Token, Drain und RAII-Shutdown-Vertrag implementieren; ENG · P0 · SRV-08 · Server Health, Readiness und Simulation Liveness definieren; ENG · P1 · SRV-11 · Autoritativen Headless Replay Runner und Checkpoint-Contract entwickeln; ENG · P0 · PHY-11 · Physics Production Acceptance und Server-/Movement-/SDK-Gates abnehmen; ENG · P0 · NET-12 · NET-P10c · Transport-/Replication-/History-Contract Acceptance; ENG · P0 · AST-10 · Content-Produktionsgates, Clean Checkout und Stress-Matrix abnehmen

**Quelle:** [server/src/main.cpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/server/src/main.cpp) · [CMakeLists.txt](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/CMakeLists.txt) · [game/src/net/FacilityMatch.cpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/net/FacilityMatch.cpp) · [.github/workflows/ci.yml](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/.github/workflows/ci.yml) · [.github/workflows/ci.yml](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/.github/workflows/ci.yml) · [tests/hosted_match.py](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/tests/hosted_match.py)

↳ [ENG · P0 · SRV-12 · SRV-P05g · Server Runtime-, Scheduler- und unabhängige SDK-/Package-Gates abnehmen](../tasks/SRV.md#eng-e6e28aaf)
G1–G5 erfüllt im vereinbarten Scope; kein automatischer Repin, Merge oder Production-Status.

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

↳ [HQ · P0 · Revisionsregister vor Consumer-Test aktualisieren](../../INTEGRATION.md#hq-3d61414d)
Gemeinsame kanonische Aufgabe; SRV ergänzt den Server-Consumer und dessen Abnahme, kein neues Konkurrenzsystem.

↳ [NEM · P0 · Reproduzierbaren vollständigen Match-Test erstellen/prüfen](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/BASE.md#nem-7893fa02)
Gemeinsame kanonische Aufgabe; SRV ergänzt den Server-Consumer und dessen Abnahme, kein neues Konkurrenzsystem.

↳ [ENG · P1 · AST-05 · Collision-/Surface-Cook-Vertrag für Render, Physics und Server](../tasks/AST.md#eng-24e48618)
Gemeinsame kanonische Aufgabe; SRV ergänzt den Server-Consumer und dessen Abnahme, kein neues Konkurrenzsystem.

↳ [ENG · P0 · AST-06 · Versionierte Asset-Packages und Client-/Server-Closure pilotieren](../tasks/AST.md#eng-adb82a30)
Gemeinsame kanonische Aufgabe; SRV ergänzt den Server-Consumer und dessen Abnahme, kein neues Konkurrenzsystem.

↳ [ENG · P0 · AST-07 · Typisierte Asset Handles, Revisionen und CPU-Leases entwickeln](../tasks/AST.md#eng-dd651d0b)
Gemeinsame kanonische Aufgabe; SRV ergänzt den Server-Consumer und dessen Abnahme, kein neues Konkurrenzsystem.

↳ [ENG · P0 · AST-10 · Content-Produktionsgates, Clean Checkout und Stress-Matrix abnehmen](../tasks/AST.md#eng-6fbcbb19)
Gemeinsame kanonische Aufgabe; SRV ergänzt den Server-Consumer und dessen Abnahme, kein neues Konkurrenzsystem.

↳ [ENG · P0 · PHY-00 · Query- und Tick-Kosten im echten KCC/6v6 messen](../tasks/PHY.md#eng-16e1c113)
Gemeinsame kanonische Aufgabe; SRV ergänzt den Server-Consumer und dessen Abnahme, kein neues Konkurrenzsystem.

↳ [ENG · P1 · PHY-08 · PHY-P09 · Thread-sichere Jolt Contact Capture und Job-System-Integration](../tasks/PHY.md#eng-ad0bb793)
Gemeinsame kanonische Aufgabe; SRV ergänzt den Server-Consumer und dessen Abnahme, kein neues Konkurrenzsystem.

↳ [ENG · P1 · PHY-08 · Fixed-Tick-, Substep- und Physics-Snapshot-Scheduler evaluieren](../tasks/PHY.md#eng-1986e358)
Gemeinsame kanonische Aufgabe; SRV ergänzt den Server-Consumer und dessen Abnahme, kein neues Konkurrenzsystem.

↳ [ENG · P0 · PHY-09 · Canonical Physics State, deterministische Hashes und historische Query-Snapshots](../tasks/PHY.md#eng-146543f4)
Gemeinsame kanonische Aufgabe; SRV ergänzt den Server-Consumer und dessen Abnahme, kein neues Konkurrenzsystem.

↳ [ENG · P1 · PHY-10 · PHY-P10a · Cooked Collision Shapes laden und World/Server anbinden](../tasks/PHY.md#eng-f1fec137)
Gemeinsame kanonische Aufgabe; SRV ergänzt den Server-Consumer und dessen Abnahme, kein neues Konkurrenzsystem.

↳ [ENG · P0 · PHY-11 · Physics Production Acceptance und Server-/Movement-/SDK-Gates abnehmen](../tasks/PHY.md#eng-4082939a)
Gemeinsame kanonische Aufgabe; SRV ergänzt den Server-Consumer und dessen Abnahme, kein neues Konkurrenzsystem.

↳ [ENG · P0 · MOV-09 · MOV-P07a · Versioniertes, validiertes Movement Profile Asset definieren](../tasks/MOV.md#eng-baf0d5d9)
Gemeinsame kanonische Aufgabe; SRV ergänzt den Server-Consumer und dessen Abnahme, kein neues Konkurrenzsystem.

↳ [NEM · P0 · MOV-09 · MOV-P07b · Gemeinsame Training-/Match-Profile und Compatibility Gate anbinden](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/MOV.md#nem-7f40aa9a)
Gemeinsame kanonische Aufgabe; SRV ergänzt den Server-Consumer und dessen Abnahme, kein neues Konkurrenzsystem.

↳ [ENG · P0 · NET-00 · NET-P01 · Packet-/Command-/Snapshot-Trace und Network-Metriken etablieren](../tasks/NET.md#eng-74e479b8)
Gemeinsame kanonische Aufgabe; SRV ergänzt den Server-Consumer und dessen Abnahme, kein neues Konkurrenzsystem.

↳ [NEM · P0 · NET-00 · NET-P01 · Historische 6v6-Baseline mit heutiger Revision wiederholen](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/NET.md#nem-801e51af)
Gemeinsame kanonische Aufgabe; SRV ergänzt den Server-Consumer und dessen Abnahme, kein neues Konkurrenzsystem.

↳ [ENG · P0 · NET-01 · NET-P02a · Command Sequence, Target Tick und Deadline-Vertrag](../tasks/NET.md#eng-412261b0)
Gemeinsame kanonische Aufgabe; SRV ergänzt den Server-Consumer und dessen Abnahme, kein neues Konkurrenzsystem.

↳ [ENG · P0 · NET-02 · Datagram-Socket Status, Payload Budget und begrenzte Receive-Batches härten](../tasks/NET.md#eng-6ee955f2)
Gemeinsame kanonische Aufgabe; SRV ergänzt den Server-Consumer und dessen Abnahme, kein neues Konkurrenzsystem.

↳ [ENG · P1 · NET-03 · Geschützte Session-, Connection- und Epoch-Verträge integrieren](../tasks/NET.md#eng-19ca9db9)
Gemeinsame kanonische Aufgabe; SRV ergänzt den Server-Consumer und dessen Abnahme, kein neues Konkurrenzsystem.

↳ [NEM · P0 · NET-03 · Match Compatibility Manifest und Ready-/Lifecycle-Integration](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/NET.md#nem-5f802b07)
Gemeinsame kanonische Aufgabe; SRV ergänzt den Server-Consumer und dessen Abnahme, kein neues Konkurrenzsystem.

↳ [NEM · P1 · NET-05 · Autoritative Gameplay Event IDs und Prediction-/Feedback-Dedup integrieren](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/NET.md#nem-281b54ec)
Gemeinsame kanonische Aufgabe; SRV ergänzt den Server-Consumer und dessen Abnahme, kein neues Konkurrenzsystem.

↳ [NEM · P1 · NET-10 · NET-P09 · Gameplay-Hitbox-Rig/Gameplay-Pose als Match-Consumer integrieren](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/NET.md#nem-62c563a0)
Gemeinsame kanonische Aufgabe; SRV ergänzt den Server-Consumer und dessen Abnahme, kein neues Konkurrenzsystem.

↳ [NEM · P0 · NET-10 · Simultaneous Gameplay Resolution als explizite Match-Regel definieren](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/NET.md#nem-3202f4a6)
Gemeinsame kanonische Aufgabe; SRV ergänzt den Server-Consumer und dessen Abnahme, kein neues Konkurrenzsystem.

↳ [ENG · P0 · NET-12 · NET-P10c · Transport-/Replication-/History-Contract Acceptance](../tasks/NET.md#eng-4214c5aa)
Gemeinsame kanonische Aufgabe; SRV ergänzt den Server-Consumer und dessen Abnahme, kein neues Konkurrenzsystem.

↳ [NEM · P0 · NET-12 · NET-P10d · Match/WAN/Fairness- und Langzeit-Abnahme durchführen](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/NET.md#nem-ab36ad4a)
Gemeinsame kanonische Aufgabe; SRV ergänzt den Server-Consumer und dessen Abnahme, kein neues Konkurrenzsystem.

**SRV Keywords:** `dedicated-server` · `SRV` · `fixed-tick` · `headless` · `match-lifecycle` · `deployment` · `QA`

---

<a name="kapitel-16"></a>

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

- **ANM neue eigene Tasks (0/24, Status-Momentaufnahme)** · 0 %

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

### ANM-00 · Baseline & Diagnostics

**Ziel:** Aktuelle Pose-, Asset- und Performance-Nachweise.

**Gate:** Exakte Pins, reale Rigs, reproduzierbare Native/Ozz/GPU-Traces.

- **Neue eigene ANM-00 Tasks (0/1, Momentaufnahme)** · 0 %

**ENG · P0 · ANM-00 · ANM-P04a · Animation Asset-, Pose- und Backend-Baseline erfassen** · **Offen**

Engine besitzt native Sampler, Prepared Hierarchy und optionalen Ozz-Adapter. CI bestätigt isolierte Contracts, nicht Game-Qualität. AST/RND-Baselines bestehen bereits.

- **1** · Skeleton-/Clip-/Palette-Zahl und tatsächliche Bytes inklusive Helper, Inverse Binds, Context und Scratch erfassen.
- **2** · Native setImmutableSkeleton als faire Referenz neben bisherigem Ozz-Test messen; identische Clip-Zeiten, Rigs und Wrap-Modi.
- **3** · Sampling, Blend, Global Pose, IK, Palette, CPU Skin und GPU Submission getrennt instrumentieren.
- **4** · Wiederholte Builds mit Release, exakten Pins, Hardware, Warm-up und P50/P95/P99 dokumentieren.
- **5** · Globale Joint-/Socket-/Vertex-Fehler, allocation count und Clip Coverage in Trace exportieren.

**Abnahme:** ANM-T06/T21/T22; tatsächliche A/B-Messung, kein historischer Wert als neuer Benchmark.

**Abhängigkeiten:** ENG · P0 · AST-00 · CPU-Import-, Cooker- und Asset-Baseline erfassen; ENG · P1 · AST-05 · Skeleton-/Animation-Assets separat cooken und Kompression prüfen

**Quellen:** [engine/src/animation/AnimationRuntime.cpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/animation/AnimationRuntime.cpp) · [engine/src/animation/AnimationClip.cpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/animation/AnimationClip.cpp) · [engine/src/animation/Skeleton.cpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/animation/Skeleton.cpp) · [tests/ozz_animation_tests.cpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tests/ozz_animation_tests.cpp) · [engine/src/assets/GltfAnimationBridge.cpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/assets/GltfAnimationBridge.cpp) · [shaders/vulkan/skin_mesh.comp](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/shaders/vulkan/skin_mesh.comp)

↳ [ENG · P0 · ANM-00 · ANM-P04a · Animation Asset-, Pose- und Backend-Baseline erfassen](../tasks/ANM.md#eng-7bd2cb4b)
ANM-T06/T21/T22; tatsächliche A/B-Messung, kein historischer Wert als neuer Benchmark.

**Projektübergreifende Consumer / Foundation:**

↳ [NEM · P0 · ANM-00 · ANM-P01a · First-/Third-Person Asset- und Contact-Baseline sichern](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/ANM.md#nem-3facc224)
Gemeinsamer nativer ANM Task; Umsetzung beim ausgewiesenen Owner.

---

### ANM-01 · Correctness Foundation

**Ziel:** Transformräume, Curves und transaktionale Pose-Auswertung.

**Gate:** Analytische Fixtures und kontrollierte Recovery.

- **Neue eigene ANM-01 Tasks (0/3, Momentaufnahme)** · 0 %

**ENG · P0 · ANM-01 · ANM-P01b · Skinning Transformräume und Normal-/Tangent-Vertrag absichern** · **Offen**

CPU und Compute Shader verwenden lineare Matrixanteile für Normalen; nichtuniforme Scale kann falsche Oberflächenausrichtung erzeugen. AST-01 besitzt statische Node-Normalen; hier nur animierte Deformation.

- **1** · Mesh-local, model, world, camera, row/column layout, IBM und Entity Transform explizit definieren.
- **2** · Analytische Fixtures für Mesh Node Transform, mehrere Skins, Mirror, nichtuniforme Scale und gewichtete Joint-Mischung erstellen.
- **3** · Unterstützte Scale-/Shear-Policy festlegen; mathematisch passende Normal-/Tangent-Transformation für CPU/GPU prüfen.
- **4** · Singuläre Deformation, ungültige Gewichte, zero-weight und Fallback als klare Fehlerverträge behandeln.
- **5** · CPU/GPU-Parität zusätzlich gegen unabhängigen geometrischen Oracle prüfen; RND-Tangent-ABI koordinieren.

**Abnahme:** ANM-T01–04/T22; kein gleichartiger mathematischer Fehler als Paritätserfolg.

**Abhängigkeiten:** ENG · P0 · AST-01 · AST-P01 · Node-Normalen und Transformketten korrigieren; ENG · P0 · AST-02 · Formatneutrale Mesh-, Scene- und Resource-Verträge schneiden

**Quellen:** [engine/src/assets/GltfAnimationBridge.cpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/assets/GltfAnimationBridge.cpp) · [shaders/vulkan/skin_mesh.comp](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/shaders/vulkan/skin_mesh.comp) · [engine/src/animation/AnimationTypes.cpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/animation/AnimationTypes.cpp) · [engine/src/render/GpuSkinningData.hpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/render/GpuSkinningData.hpp) · [engine/include/novacore/assets/GltfDocument.hpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/include/novacore/assets/GltfDocument.hpp)

↳ [ENG · P0 · ANM-01 · ANM-P01b · Skinning Transformräume und Normal-/Tangent-Vertrag absichern](../tasks/ANM.md#eng-6e9c8ae3)
ANM-T01–04/T22; kein gleichartiger mathematischer Fehler als Paritätserfolg.

**ENG · P0 · ANM-01 · ANM-P01c · Cubic-Spline-Treue und segmentbezogene Clip Validation herstellen** · **Offen**

glTF speichert Cubic-Spline-Tangenten; Bridge approximiert linear mit Warnung. Keys können gültig sein, obwohl Scale zwischen Vorzeichenwechseln singulär wird.

- **1** · Hermite-Referenz für Translation/Scale und normalisierte Quaternion-Cubic mit korrekter Zeitspanne implementieren.
- **2** · Adaptive Offline-Resampling-Toleranzen anhand globaler Joints, Sockets und Vertices definieren.
- **3** · Step-Semantik und Quaternion-Rotation erhalten; segmentbezogene Scale-Singularität validieren.
- **4** · Kumulierte Key-/Track-/Asset-Bytes vor großen Allokationen begrenzen; invalid clip transaktional ablehnen.
- **5** · Analytische Curves und reale glTF-Clips gegen Referenz, native und Ozz-Cook vergleichen.

**Abnahme:** ANM-T04/T05/T21; dokumentierte Fehlergrenzen, keine stillen Cubic→Linear-Verluste.

**Abhängigkeiten:** ENG · P0 · AST-01 · AST-P02a · Checked Accessors und bounded File Reads; ENG · P0 · AST-01 · glTF Capability-Matrix und unterstützte Datenpfade definieren; ENG · P1 · AST-05 · Skeleton-/Animation-Assets separat cooken und Kompression prüfen

**Quellen:** [engine/src/animation/AnimationClip.cpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/animation/AnimationClip.cpp) · [engine/src/assets/GltfAnimationBridge.cpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/assets/GltfAnimationBridge.cpp) · [engine/include/novacore/assets/GltfDocument.hpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/include/novacore/assets/GltfDocument.hpp) · [engine/src/animation/ozz/CompressedAnimation.cpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/animation/ozz/CompressedAnimation.cpp)

↳ [ENG · P0 · ANM-01 · ANM-P01c · Cubic-Spline-Treue und segmentbezogene Clip Validation herstellen](../tasks/ANM.md#eng-34915099)
ANM-T04/T05/T21; dokumentierte Fehlergrenzen, keine stillen Cubic→Linear-Verluste.

**ENG · P0 · ANM-01 · ANM-P01d · Native Pose-Auswertung transaktional und revisionssicher machen** · **Offen**

setLayer ändert State vor rebuildPose, clearLayer ignoriert rebuild-Fehler, update mutiert Zeiten vor rebuild. Native API braucht einen klaren Commit-/Abort-Vertrag; keine pauschale Behauptung eines bereits reproduzierten Bugs.

- **1** · Prepare/Validate/Evaluate/Commit mit Candidate State und getrennten Output Buffers definieren.
- **2** · Bei ungültigem Clip, Pose, Layer oder numerischer Matrix keine teilweise neue Publication ausgeben.
- **3** · Einheitliche Result/Failure-Status und Revisionsidentität für Local/Global/Pose Palette definieren.
- **4** · Finite-/Overflow-Tests und Failure Injection für wiederholte Auswertung und Layer-Wechsel ergänzen.
- **5** · Kompatible play/update/crossFade-Fassade und alten validen Output bei Fehlern erhalten.

**Abnahme:** ANM-T20; nach einem Fehler kann eine gültige folgende Auswertung erfolgreich committen.

**Abhängigkeiten:** Bestehende Contract-Tests

**Quellen:** [engine/src/animation/AnimationRuntime.cpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/animation/AnimationRuntime.cpp) · [engine/src/animation/Skeleton.cpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/animation/Skeleton.cpp) · [engine/src/animation/AnimationClip.cpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/animation/AnimationClip.cpp) · [engine/src/animation/AnimationTypes.cpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/animation/AnimationTypes.cpp) · [engine/src/assets/GltfAnimationBridge.cpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/assets/GltfAnimationBridge.cpp)

↳ [ENG · P0 · ANM-01 · ANM-P01d · Native Pose-Auswertung transaktional und revisionssicher machen](../tasks/ANM.md#eng-dcb03efd)
ANM-T20; nach einem Fehler kann eine gültige folgende Auswertung erfolgreich committen.

**Projektübergreifende Consumer / Foundation:**

↳ [NEM · P0 · ANM-01 · ANM-P01e · SamplePending-Lifecycle und Remote Failure Recovery korrigieren](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/ANM.md#nem-6711b053)
Gemeinsamer nativer ANM Task; Umsetzung beim ausgewiesenen Owner.

---

### ANM-02 · Skeleton & Rig Assets

**Ziel:** Stable IDs, Mapping, Joint Roles und Constraint-Profile.

**Gate:** Zwei reale Rig-Varianten ohne neue Solver-Sondernamen.

- **Neue eigene ANM-02 Tasks (0/2, Momentaufnahme)** · 0 %

**ENG · P0 · ANM-02 · ANM-P03a · Versioniertes Skeleton-/RigDefinition-Schema und semantische IDs definieren** · **Offen**

glTF erhält Skin Slots und nötige Ancestors; Game bindet konkrete Namen und Source Node Indizes. AST GUIDs und Handles bleiben kanonisch.

- **1** · Stable Joint/Socket IDs, Parent, Semantic, Role, Rest Transform und Limits definieren.
- **2** · Authoring Controls, deformierende Joints, socket-only/helper Nodes und Gameplay Mapping getrennt klassifizieren.
- **3** · Source Node IDs/Palette-Remap und Skeleton-Fingerprint beim Cook stabilisieren; Reimport-Kompatibilität prüfen.
- **4** · Explizite Limb Chain, Palm Frame, Bend Axis, Twist Profile und optionale Helper deklarieren.
- **5** · A1 und Project als echte Fixtures ohne Name-only-Fallback validieren; bisherige gewichtete .001-Nodes erhalten.

**Abnahme:** ANM-T01/T07/T15; zwei Rigs über dasselbe Schema ohne Verlust der Hierarchie.

**Abhängigkeiten:** ENG · P0 · AST-03 · GUID, Revision und atomare Registry-Mounts einführen; ENG · P1 · AST-05 · Skeleton-/Animation-Assets separat cooken und Kompression prüfen; ENG · P0 · AST-07 · Typisierte Asset Handles, Revisionen und CPU-Leases entwickeln

**Quellen:** [engine/include/novacore/animation/Skeleton.hpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/include/novacore/animation/Skeleton.hpp) · [engine/src/assets/GltfAnimationBridge.cpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/assets/GltfAnimationBridge.cpp) · [game/src/player/PlayerSkeletalAnimator.cpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/player/PlayerSkeletalAnimator.cpp) · [game/src/player/PlayerHandConstraints.cpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/player/PlayerHandConstraints.cpp) · [game/src/player/ProjectHandConstraints.cpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/player/ProjectHandConstraints.cpp)

↳ [ENG · P0 · ANM-02 · ANM-P03a · Versioniertes Skeleton-/RigDefinition-Schema und semantische IDs definieren](../tasks/ANM.md#eng-baeefb6c)
ANM-T01/T07/T15; zwei Rigs über dasselbe Schema ohne Verlust der Hierarchie.

**ENG · P1 · ANM-02 · ANM-P03b · Pose Hierarchy von Deformation Palette und Skin Mapping trennen** · **Offen**

Bridge hängt nichtdeformierende Pose Nodes hinter Skin Slots an und baut Palette für alle. Companion Merge bewahrt Source-Identität.

- **1** · Original JOINTS_0 und IBM-Zuordnung für Bestandsassets erhalten.
- **2** · Kompiliertes pose→skin slot mapping und required joint closure für jedes Mesh/LOD definieren.
- **3** · Socket-/Constraint-Ancestors auch ohne Vertex Weight erhalten; keine generelle .001-Entfernung.
- **4** · Companion Mapping anhand stabiler Source IDs und gleicher Revision vorbereiten statt lineare Suche pro Instanz.
- **5** · Bind/Clip/Socket-/Vertex-Oracles für FPS Subsets, Observer und mehrere Skins ausführen.

**Abnahme:** ANM-T01/T02/T15/T22; GPU überträgt nur gültige erforderliche Skin Matrices.

**Abhängigkeiten:** ENG · P0 · ANM-02 · Versioniertes Skeleton-/RigDefinition-Schema und semantische IDs definieren; ENG · P0 · ANM-01 · Skinning Transformräume und Normal-/Tangent-Vertrag absichern; ENG · P0 · AST-05 · Geometry Cooker: LOD, Vertex Packing und Baking-Verträge ausbauen

**Quellen:** [engine/src/assets/GltfAnimationBridge.cpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/assets/GltfAnimationBridge.cpp) · [engine/include/novacore/animation/Skeleton.hpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/include/novacore/animation/Skeleton.hpp) · [game/src/player/PlayerSkeletalAnimator.cpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/player/PlayerSkeletalAnimator.cpp) · [engine/src/render/GpuSkinningData.hpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/render/GpuSkinningData.hpp)

↳ [ENG · P1 · ANM-02 · ANM-P03b · Pose Hierarchy von Deformation Palette und Skin Mapping trennen](../tasks/ANM.md#eng-80253252)
ANM-T01/T02/T15/T22; GPU überträgt nur gültige erforderliche Skin Matrices.

**Projektübergreifende Consumer / Foundation:**

↳ [NEM · P0 · ANM-02 · ANM-P03c · A1- und Project-Rig-spezifische Daten in Rig Profiles migrieren](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/ANM.md#nem-d7abcfcd)
Gemeinsamer nativer ANM Task; Umsetzung beim ausgewiesenen Owner.

---

### ANM-03 · Sampling & Shared Resources

**Ziel:** Shared immutable Assets und Native/Ozz-Adoption.

**Gate:** Gleiche Semantik, messbare Kosten und sichere Revisionen.

- **Neue eigene ANM-03 Tasks (0/2, Momentaufnahme)** · 0 %

**ENG · P1 · ANM-03 · ANM-P04b · Immutable AnimationAsset und per-Actor Sampling/Pose State implementieren** · **Offen**

initializeShared teilt Mesh, kopiert jedoch glTF Animation Data und baut eigenes Skeleton/Clips. Raw Pointer Runtime setzt stabile Lifetime voraus.

- **1** · Skeleton, vorbereitete Hierarchie, Clip Library, inverse binds und RigDefinition als immutable revisioned Asset teilen.
- **2** · Per Actor nur Playback/Graph State, Sampling Context, Pose/Scratch und Constraint State halten.
- **3** · Prepared hierarchy und clip lookup einmal pro Revision erstellen, nicht per Actor recooken.
- **4** · Atomic Reimport mit alter Lease, kompatibler Migration und invalidation der vorbereiteten Mappings testen.
- **5** · 12-Actor Memory-/Startup-A/B und Hot Reload während Playback mit Lifetime-Sanitizer durchführen.

**Abnahme:** ANM-T06/T07; keine unnötigen Clipkopien, kein stale pointer, keine erdachten Memory-Gewinne.

**Abhängigkeiten:** ENG · P0 · ANM-02 · Versioniertes Skeleton-/RigDefinition-Schema und semantische IDs definieren; ENG · P0 · AST-07 · Typisierte Asset Handles, Revisionen und CPU-Leases entwickeln; ENG · P1 · AST-07 · Transaktionalen Reimport und Hot Reload mit Revision Swap entwickeln

**Quellen:** [game/src/player/PlayerSkeletalAnimator.cpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/player/PlayerSkeletalAnimator.cpp) · [game/include/nemisis/player/PlayerSkeletalAnimator.hpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/include/nemisis/player/PlayerSkeletalAnimator.hpp) · [engine/src/animation/AnimationRuntime.cpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/animation/AnimationRuntime.cpp) · [engine/src/animation/Skeleton.cpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/animation/Skeleton.cpp) · [engine/include/novacore/animation/CompressedAnimation.hpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/include/novacore/animation/CompressedAnimation.hpp)

↳ [ENG · P1 · ANM-03 · ANM-P04b · Immutable AnimationAsset und per-Actor Sampling/Pose State implementieren](../tasks/ANM.md#eng-298a29e9)
ANM-T06/T07; keine unnötigen Clipkopien, kein stale pointer, keine erdachten Memory-Gewinne.

**ENG · P1 · ANM-03 · ANM-P04c · Native/Ozz-Sampling-Fassade und Qualitätsbenchmark integrieren** · **Offen**

Optionaler Ozz Adapter mit Step-Retention, ≤30° Rotation-Arc-Splitting und 0,001 Key-Error-Retention. Regulärer Game-Sampler bleibt native.

- **1** · Native Reference, Hybrid Ozz Sampler und Ozz Local-to-Model/Blend als optionale Backends vergleichen.
- **2** · Ein Dependency-Pin und API; keine zweite konkurrierende Ozz-Kopie im Game/SDK.
- **3** · Absolute Clip Time, reverse/loop/clamp/seek, Step, helper scale und Additive-Semantik testen.
- **4** · Socket-/Vertex-/Kontaktfehler zusätzlich zu Matrix-Komponenten und runtimeBytes messen.
- **5** · Feature flag und klaren Fallback erhalten; Backend-Adoption erst nach Consumer- und visueller Abnahme.

**Abnahme:** ANM-T21; reale Rigs, identische Zeitpunkte, Memory/CPU/Qualität dokumentiert.

**Abhängigkeiten:** ENG · P1 · ANM-03 · Immutable AnimationAsset und per-Actor Sampling/Pose State implementieren; ENG · P0 · ANM-01 · Cubic-Spline-Treue und segmentbezogene Clip Validation herstellen; ENG · P0 · ANM-00 · Animation Asset-, Pose- und Backend-Baseline erfassen

**Quellen:** [engine/src/animation/ozz/CompressedAnimation.cpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/animation/ozz/CompressedAnimation.cpp) · [engine/src/animation/ozz/OzzPoseEvaluator.cpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/animation/ozz/OzzPoseEvaluator.cpp) · [engine/src/animation/ozz/InverseKinematics.cpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/animation/ozz/InverseKinematics.cpp) · [engine/include/novacore/animation/CompressedAnimation.hpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/include/novacore/animation/CompressedAnimation.hpp) · [tests/ozz_animation_tests.cpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tests/ozz_animation_tests.cpp) · [cmake/OzzAnimation.cmake](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/cmake/OzzAnimation.cmake)

↳ [ENG · P1 · ANM-03 · ANM-P04c · Native/Ozz-Sampling-Fassade und Qualitätsbenchmark integrieren](../tasks/ANM.md#eng-339c1330)
ANM-T21; reale Rigs, identische Zeitpunkte, Memory/CPU/Qualität dokumentiert.

---

### ANM-04 · Animation Graph

**Ziel:** States, Layers, Interruptions, Sync Groups und Events.

**Gate:** Responsive, kontinuierliche Übergänge und gemeinsame Zeitbasis.

- **Neue eigene ANM-04 Tasks (0/3, Momentaufnahme)** · 0 %

**ENG · P0 · ANM-04 · ANM-P02a · Interruptible Crossfade vom aktuellen Pose-Zustand entwickeln** · **Offen**

crossFade lehnt Überlappungen ab; Game wartet bis laufender Fade endet. Historischer Ready/Run Mask-Seam wurde durch komponierte Endpunkte adressiert.

- **1** · Bestehende Complete-Policy erhalten und Interrupt-from-current-pose explizit ergänzen.
- **2** · Aktuell ausgewertete Base-/Layer-Pose als definierten Übergangsstart erfassen; keine ungewollte doppelte Post-Override.
- **3** · Transition-Priorität, Action-Awareness und Immediate Reset bei Respawn/Teleport definieren.
- **4** · Root Motion und Loop-Phase über Interrupts korrekt behandeln; bounded transition storage.
- **5** · Analytische A→B→C, schneller Richtungswechsel, Slide/Jump/Mantle-Abbruch und historische Fade-Regression testen.

**Abnahme:** ANM-T08/T12/T19; keine Pose-Sprünge oder veralteten Requests in definierten Replays.

**Abhängigkeiten:** ENG · P0 · ANM-01 · Native Pose-Auswertung transaktional und revisionssicher machen

**Quellen:** [engine/src/animation/AnimationRuntime.cpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/animation/AnimationRuntime.cpp) · [game/src/player/PlayerSkeletalAnimator.cpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/player/PlayerSkeletalAnimator.cpp) · [game/src/player/PlayerAnimation.cpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/player/PlayerAnimation.cpp) · [docs/recovery/PHASE5_M4_ARMED_IDLE.md](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/docs/recovery/PHASE5_M4_ARMED_IDLE.md)

↳ [ENG · P0 · ANM-04 · ANM-P02a · Interruptible Crossfade vom aktuellen Pose-Zustand entwickeln](../tasks/ANM.md#eng-23d9f9cf)
ANM-T08/T12/T19; keine Pose-Sprünge oder veralteten Requests in definierten Replays.

**ENG · P1 · ANM-04 · ANM-P05a · Typisierten Animation Graph mit State Machine und Pose Cache entwickeln** · **Offen**

Native Runtime hat Base Playback, Crossfade und sequenzielle Masked Layers, aber keinen allgemeinen kompilierten Graph.

- **1** · Versionierte Nodes ClipPlayer, Blend, StateMachine, Layer, PoseCache, Output mit typed parameters definieren.
- **2** · Graph validieren: DAG für Evaluation, explizite State-Transition-Loops, bounded nodes/recursion/slots.
- **3** · Immutable Graph Definition und mutable GraphInstance unterscheiden; stable node IDs und debug reason.
- **4** · Alle Parameter/Layer-Änderungen sammeln, dann eine gemeinsame Auswertung committen.
- **5** · Alte Runtime als kompatiblen Adapter nutzen; deterministische Graph- und Invalid-Graph-Tests ergänzen.

**Abnahme:** ANM-T08/T09/T27; kein unkontrollierter Graph-Zyklus oder wiederholter Evaluate-Aufruf.

**Abhängigkeiten:** ENG · P0 · ANM-04 · Interruptible Crossfade vom aktuellen Pose-Zustand entwickeln; ENG · P0 · ANM-02 · Versioniertes Skeleton-/RigDefinition-Schema und semantische IDs definieren; ENG · P1 · ANM-03 · Immutable AnimationAsset und per-Actor Sampling/Pose State implementieren

**Quellen:** [engine/src/animation/AnimationRuntime.cpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/animation/AnimationRuntime.cpp) · [engine/src/animation/AnimationClip.cpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/animation/AnimationClip.cpp) · [engine/src/animation/ozz/OzzPoseEvaluator.cpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/animation/ozz/OzzPoseEvaluator.cpp) · [game/src/player/PlayerAnimation.cpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/player/PlayerAnimation.cpp)

↳ [ENG · P1 · ANM-04 · ANM-P05a · Typisierten Animation Graph mit State Machine und Pose Cache entwickeln](../tasks/ANM.md#eng-7a8e7934)
ANM-T08/T09/T27; kein unkontrollierter Graph-Zyklus oder wiederholter Evaluate-Aufruf.

**ENG · P1 · ANM-04 · ANM-P05b · Override/Additive Layers, Sync Groups und Joint Masks kompilieren** · **Offen**

setLayer validiert Clip/Mask und rebuildPose; clearLayer rebuildet erneut, update nochmals. Prozedurale Additive-Metadaten sind nicht automatisch auf importierte Rigs gemappt.

- **1** · Override und relative Additive TRS mit expliziter Referenzpose und Reihenfolge definieren.
- **2** · Joint Role-/ID-Masks in Gewichte kompilieren; Rigify control/deform branches korrekt abdecken.
- **3** · Nur geänderte Layer-Bindings neu validieren; Weight/Time-Parameter als günstigen Hot Path.
- **4** · Sync Group mit Contact Markers, normalized phase und Loop/Seek-Policy definieren.
- **5** · Per-actor reusable Pose Buffers und analytische Quaternion-/Mask-/Layer-Tests integrieren.

**Abnahme:** ANM-T09/T11/T21; ein kontrollierter Pose-Evaluate, korrekte additive Semantik und Sync.

**Abhängigkeiten:** ENG · P1 · ANM-04 · Typisierten Animation Graph mit State Machine und Pose Cache entwickeln; ENG · P0 · ANM-02 · Versioniertes Skeleton-/RigDefinition-Schema und semantische IDs definieren

**Quellen:** [engine/src/animation/AnimationRuntime.cpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/animation/AnimationRuntime.cpp) · [engine/src/animation/ozz/OzzPoseEvaluator.cpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/animation/ozz/OzzPoseEvaluator.cpp) · [game/src/player/PlayerAnimation.cpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/player/PlayerAnimation.cpp) · [game/src/player/PlayerSkeletalAnimator.cpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/player/PlayerSkeletalAnimator.cpp)

↳ [ENG · P1 · ANM-04 · ANM-P05b · Override/Additive Layers, Sync Groups und Joint Masks kompilieren](../tasks/ANM.md#eng-432dd483)
ANM-T09/T11/T21; ein kontrollierter Pose-Evaluate, korrekte additive Semantik und Sync.

**Projektübergreifende Consumer / Foundation:**

↳ [NEM · P0 · ANM-04 · ANM-P02b · Logische Character Animation und tatsächliche Clip-Zeit zusammenführen](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/ANM.md#nem-df47d112)
Gemeinsamer nativer ANM Task; Umsetzung beim ausgewiesenen Owner.

---

### ANM-05 · Advanced Locomotion

**Ziel:** Directional Blend Spaces und vollständige Traversal-Coverage.

**Gate:** Authoring-Nachweise, Foot Contacts und Movement-Parität.

- **Neue eigene ANM-05 Tasks (0/1, Momentaufnahme)** · 0 %

**ENG · P1 · ANM-05 · ANM-P05d · 1D/2D Locomotion Blend Spaces und Phase-Sync entwickeln** · **Offen**

CharacterAnimationFrame berechnet Bewegung relativ zu Facing und gaitPhase; Selector nutzt diese noch nicht allgemein für gerichtete Skeletal Clips.

- **1** · Normalized local forward/strafe velocity und speed als Graph Parameter definieren.
- **2** · Validierte 1D-/2D-Sample-Topologie, Interpolation, Clamp und degenerate point cases implementieren.
- **3** · Sync Groups für FootDown/Up, cycle mapping und loop seam nutzen.
- **4** · Pose Weights, Root/Stride-Metadaten und Clip Coverage im Debug Trace sichtbar machen.
- **5** · Synthetische directional fixtures und reale authored Walk/Run/Crouch Clips mit Start/Stop testen.

**Abnahme:** ANM-T10/T11; kontinuierliche gerichtete Pose und Kontaktphase ohne falsche Fallbacks.

**Abhängigkeiten:** ENG · P1 · ANM-04 · Override/Additive Layers, Sync Groups und Joint Masks kompilieren

**Quellen:** [game/src/player/PlayerAnimation.cpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/player/PlayerAnimation.cpp) · [engine/src/animation/AnimationRuntime.cpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/animation/AnimationRuntime.cpp) · [engine/src/animation/AnimationClip.cpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/animation/AnimationClip.cpp)

↳ [ENG · P1 · ANM-05 · ANM-P05d · 1D/2D Locomotion Blend Spaces und Phase-Sync entwickeln](../tasks/ANM.md#eng-fc48d878)
ANM-T10/T11; kontinuierliche gerichtete Pose und Kontaktphase ohne falsche Fallbacks.

**Projektübergreifende Consumer / Foundation:**

↳ [NEM · P1 · ANM-05 · ANM-P05c · Explizite Animation Clip Semantics und fehlende Traversal Assets inventarisieren](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/ANM.md#nem-06fb8072)
Gemeinsamer nativer ANM Task; Umsetzung beim ausgewiesenen Owner.

---

### ANM-06 · First-Person Rigging

**Ziel:** Gemeinsame Body-/Arms-Pose, Camera, Hand-IK.

**Gate:** Gültige Kontakte und visuell abgenommene schnelle Zustandswechsel.

- **Neue eigene ANM-06 Tasks (0/2, Momentaufnahme)** · 0 %

**ENG · P0 · ANM-06 · ANM-P06a · Generischen Limb-/Aim-Constraint-Vertrag auf bestehender IK aufbauen** · **Offen**

A1 direkte uniform-positive Kette, Project fünf gewichtete Segmente und nichtuniforme affine Korrekturen. Ozz liefert TwoBone/Aim-Korrekturen, keine vollständige Rig Runtime.

- **1** · Validated LimbDefinition mit root/mid/end, Helper Chain, Pole, Target Space und joint limits definieren.
- **2** · Generische affine Inversen, orientation extraction und finite/invertible Checks zentralisieren.
- **3** · Vorhandenen Ozz Solver über Engine API verwenden; keine neue unabhängige IK-Mathematik auf Vorrat.
- **4** · Reachability, soft limits, twist distribution, invalid/unreachable/best finite status und rollback unterscheiden.
- **5** · Analytische direkte, multi-segment-, singular/pole- und nichtuniform-scale Fixtures prüfen.

**Abnahme:** ANM-T14/T15/T16; bestehende 1-mm/0,5°-Project-Toleranzen als aktuelles Profil, keine universelle Garantie.

**Abhängigkeiten:** ENG · P0 · ANM-02 · Versioniertes Skeleton-/RigDefinition-Schema und semantische IDs definieren; ENG · P0 · ANM-01 · Native Pose-Auswertung transaktional und revisionssicher machen

**Quellen:** [engine/src/animation/ozz/InverseKinematics.cpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/animation/ozz/InverseKinematics.cpp) · [game/src/player/PlayerHandConstraints.cpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/player/PlayerHandConstraints.cpp) · [game/src/player/ProjectHandConstraints.cpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/player/ProjectHandConstraints.cpp) · [engine/src/animation/Skeleton.cpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/animation/Skeleton.cpp) · [engine/src/animation/AnimationTypes.cpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/animation/AnimationTypes.cpp)

↳ [ENG · P0 · ANM-06 · ANM-P06a · Generischen Limb-/Aim-Constraint-Vertrag auf bestehender IK aufbauen](../tasks/ANM.md#eng-78637942)
ANM-T14/T15/T16; bestehende 1-mm/0,5°-Project-Toleranzen als aktuelles Profil, keine universelle Garantie.

**ENG · P1 · ANM-06 · ANM-P06d · Foot Contact, Pelvis Compensation und Support-relative IK entwickeln** · **Offen**

Noch kein allgemeiner Foot-IK-Vertrag nachgewiesen. PHY besitzt gemeinsame Queries, moving support und bestätigtes Grounding.

- **1** · FootDown/Up Marker und Support Anchor mit stabiler Body-/World-Revision definieren.
- **2** · Ray-/Shape-Query aus PHY zur begrenzten visuellen Fußposition und Floor Normal nutzen.
- **3** · Pelvis Compensation, Knie-Pole und Joint Limits ohne Änderung der autoritativen Capsule anwenden.
- **4** · Contact locking/release und Platform-relative anchors bei Bewegung, Airborne und teleport validieren.
- **5** · Flat/ramp/stairs/moving-platform fixtures mit drift/penetration und query count messen.

**Abnahme:** ANM-T11/T14; gültige lokale Foot Contacts ohne Änderung der Gameplay Authority.

**Abhängigkeiten:** ENG · P0 · ANM-06 · Generischen Limb-/Aim-Constraint-Vertrag auf bestehender IK aufbauen; ENG · P1 · ANM-04 · Override/Additive Layers, Sync Groups und Joint Masks kompilieren; ENG · P0 · PHY-03 · Gemeinsame Ray-/Shape-/Overlap-Query-API mit Filter und Fehlerstatus schneiden; ENG · P0 · PHY-05 · Ground State, Slope-Transitions und Shape-Cast Ground Snap vereinheitlichen; ENG · P0 · PHY-05 · Moving-/Rotating-Support mit Start-/Target-Pose und lokalen Anchors

**Quellen:** [engine/src/animation/Skeleton.cpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/animation/Skeleton.cpp) · [engine/src/animation/ozz/InverseKinematics.cpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/animation/ozz/InverseKinematics.cpp) · [game/src/player/PlayerAnimation.cpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/player/PlayerAnimation.cpp)

↳ [ENG · P1 · ANM-06 · ANM-P06d · Foot Contact, Pelvis Compensation und Support-relative IK entwickeln](../tasks/ANM.md#eng-a76ecc1a)
ANM-T11/T14; gültige lokale Foot Contacts ohne Änderung der Gameplay Authority.

**Projektübergreifende Consumer / Foundation:**

↳ [NEM · P0 · ANM-06 · ANM-P06b · Project-/A1-Hand-Constraints auf gemeinsamen Rig-Vertrag migrieren](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/ANM.md#nem-749096b0)
Gemeinsamer nativer ANM Task; Umsetzung beim ausgewiesenen Owner.

↳ [NEM · P0 · ANM-06 · ANM-P06c · Gemeinsame Body-/Arms-/Eye-/Equipment Pose Publication konsolidieren](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/ANM.md#nem-99a2caad)
Gemeinsamer nativer ANM Task; Umsetzung beim ausgewiesenen Owner.

---

### ANM-07 · Equipment Animation

**Ziel:** Attachments, Grip Profiles, Finger und Action Timeline.

**Gate:** Wiederverwendbare Datenverträge und keine unabhängigen Action Clocks.

- **Neue eigene ANM-07 Tasks (0/1, Momentaufnahme)** · 0 %

**ENG · P1 · ANM-07 · ANM-P07a · GripProfile zu versioniertem Attachment-/Constraint-Asset erweitern** · **Offen**

Engine GripProfile v1 speichert character, weapon, hand joint, socket, clip, offset und rotation. Studio nutzt es; im Game kein gemeinsamer loadGripProfile-Consumer nachgewiesen.

- **1** · v1 kompatibel lesen und neues Schema mit stable IDs, Primary Mount, Contact Roles und Action Profiles definieren.
- **2** · Acyclic ownership graph: primary mount → item pose → target sockets → limbs → final publication.
- **3** · Rigid frame extraction, quaternion-slerp/translation blend und singular/mirror/large-rotation cases definieren.
- **4** · Optional/required sockets, fallback und profile/rig/asset revisions vor Runtime Bind validieren.
- **5** · Atomic save/reopen, old schema migration, missing target und incompatible rig in Studio/Game Fixtures testen.

**Abnahme:** ANM-T17/T18/T19; gemeinsamer Attachment-Vertrag, keine zirkuläre Mount/Hand-Abhängigkeit.

**Abhängigkeiten:** ENG · P0 · ANM-02 · Versioniertes Skeleton-/RigDefinition-Schema und semantische IDs definieren; ENG · P0 · ANM-06 · Generischen Limb-/Aim-Constraint-Vertrag auf bestehender IK aufbauen; ENG · P0 · AST-07 · Typisierte Asset Handles, Revisionen und CPU-Leases entwickeln

**Quellen:** [engine/src/animation/GripProfile.cpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/animation/GripProfile.cpp) · [engine/include/novacore/animation/GripProfile.hpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/include/novacore/animation/GripProfile.hpp) · [tools/world_editor/workspaces/character/CharacterGrip.cpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/workspaces/character/CharacterGrip.cpp) · [game/src/dev/DevRangeRenderScene.cpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/dev/DevRangeRenderScene.cpp) · [engine/include/novacore/animation/Skeleton.hpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/include/novacore/animation/Skeleton.hpp)

↳ [ENG · P1 · ANM-07 · ANM-P07a · GripProfile zu versioniertem Attachment-/Constraint-Asset erweitern](../tasks/ANM.md#eng-7f64a097)
ANM-T17/T18/T19; gemeinsamer Attachment-Vertrag, keine zirkuläre Mount/Hand-Abhängigkeit.

**Projektübergreifende Consumer / Foundation:**

↳ [NEM · P1 · ANM-07 · ANM-P07b · Nemisis Equipment-Presentation auf gemeinsame Grip-/Socket-Verträge umstellen](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/ANM.md#nem-001124b9)
Gemeinsamer nativer ANM Task; Umsetzung beim ausgewiesenen Owner.

---

### ANM-08 · Skinning & Performance

**Ziel:** LOD, Pose Scheduling, GPU-Consumer und Scratch.

**Gate:** 6v6-Budget, korrekte GPU-/CPU-Fallbacks.

- **Neue eigene ANM-08 Tasks (0/4, Momentaufnahme)** · 0 %

**ENG · P1 · ANM-08 · ANM-P08a · Skinned PoseRevision, Palette Mapping und GPU-Fallback-Consumer härten** · **Offen**

Compute Skinning vorhanden, 80-B bind vertex / 40-B output / 64-B matrix; budget min(192MiB, largest device-local heap/32). RND-74/55/56/67 bleiben Owner für Renderer-Ausführung.

- **1** · PoseRevision und current/previous palette contract an vorhandene RND-Palette-/Motion-Vector-Aufgaben übergeben.
- **2** · Nur deformierende Palette mit validem mapping submitten; alle Passes dieselbe Revision konsumieren.
- **3** · Permanent unsupported/invalid von temporary budget/retry unterscheiden; CPU fallback aus bereits gelöster Pose.
- **4** · Dirty uploads, preallocation und fallback reason/peak costs in realem 6v6-Profil messen.
- **5** · GPU memory pressure, rejected palette, frames-in-flight und CPU/GPU recovery ohne stale geometry testen.

**Abnahme:** ANM-T22/T23; gemeinsame RND-Budgets, keine zweite GPU-Resource-Pipeline.

**Abhängigkeiten:** ENG · P1 · ANM-02 · Pose Hierarchy von Deformation Palette und Skin Mapping trennen; ENG · P0 · ANM-01 · Native Pose-Auswertung transaktional und revisionssicher machen; ENG · P1 · RND-06 · First-/Third-Person Rendering und Skinning-Presentation optimieren; ENG · P0 · RND-01 · GPU-Allokation, Speicherbudget und Retirement vereinheitlichen; ENG · P0 · RND-02 · Mesh- und Textur-Uploads asynchron batchen; ENG · P1 · RND-05 · Motion Vectors, AA und Upscaling-Vertrag implementieren

**Quellen:** [engine/src/render/GpuSkinningData.hpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/render/GpuSkinningData.hpp) · [engine/src/render/vulkan/resources/mesh/GpuMeshSkinningResources.cpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/render/vulkan/resources/mesh/GpuMeshSkinningResources.cpp) · [engine/src/render/vulkan/passes/compute/SkinningPass.cpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/render/vulkan/passes/compute/SkinningPass.cpp) · [engine/src/render/vulkan/pipelines/SkinningPipeline.cpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/render/vulkan/pipelines/SkinningPipeline.cpp) · [shaders/vulkan/skin_mesh.comp](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/shaders/vulkan/skin_mesh.comp) · [engine/include/novacore/render/Renderer.hpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/include/novacore/render/Renderer.hpp) · [game/src/GameApp.cpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/GameApp.cpp)

↳ [ENG · P1 · ANM-08 · ANM-P08a · Skinned PoseRevision, Palette Mapping und GPU-Fallback-Consumer härten](../tasks/ANM.md#eng-40870f5e)
ANM-T22/T23; gemeinsame RND-Budgets, keine zweite GPU-Resource-Pipeline.

**ENG · P1 · ANM-08 · ANM-P08b · Pose Scratch, vorbereitete Indices und Dirty Subtree Evaluation benchmarken** · **Offen**

Native rebuildPose erzeugt temporäre LocalPose-Vektoren; Project-IK kopiert lokale/globale Pose und evaluiert mehrfach. Erst Messung, dann gezielte Optimierung.

- **1** · Allocation counts und tatsächliche Layer-/IK/global evaluation calls pro Actor erfassen.
- **2** · Reusable Pose Scratch pro Actor/Worker und cold metadata vom hot TRS trennen.
- **3** · Prepared joint/socket lookups, topological closure und dirty subtree update implementieren.
- **4** · Aliasing, overlapping constraint chains und transactional rollback mit Referenzpfad testen.
- **5** · Native/Ozz plus multi-pass IK in 1/2/12-Actor-Benchmark vergleichen; keine pauschale Speedup-Zusage.

**Abnahme:** ANM-T06/T21/T27; weniger Arbeit bei gleicher validierter Pose und sicheren Lifetimes.

**Abhängigkeiten:** ENG · P0 · ANM-00 · Animation Asset-, Pose- und Backend-Baseline erfassen; ENG · P1 · ANM-03 · Immutable AnimationAsset und per-Actor Sampling/Pose State implementieren; ENG · P1 · ANM-04 · Override/Additive Layers, Sync Groups und Joint Masks kompilieren; ENG · P0 · ANM-06 · Generischen Limb-/Aim-Constraint-Vertrag auf bestehender IK aufbauen

**Quellen:** [engine/src/animation/AnimationRuntime.cpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/animation/AnimationRuntime.cpp) · [engine/src/animation/Skeleton.cpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/animation/Skeleton.cpp) · [engine/src/animation/ozz/OzzPoseEvaluator.cpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/animation/ozz/OzzPoseEvaluator.cpp) · [game/src/player/ProjectHandConstraints.cpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/player/ProjectHandConstraints.cpp) · [game/src/player/PlayerSkeletalAnimator.cpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/player/PlayerSkeletalAnimator.cpp)

↳ [ENG · P1 · ANM-08 · ANM-P08b · Pose Scratch, vorbereitete Indices und Dirty Subtree Evaluation benchmarken](../tasks/ANM.md#eng-2dd29127)
ANM-T06/T21/T27; weniger Arbeit bei gleicher validierter Pose und sicheren Lifetimes.

**ENG · P1 · ANM-08 · ANM-P08c · Animation LOD und budgetierten Actor-Scheduler definieren** · **Offen**

Nemisis remote cadence 30/15 Hz, staggered slots und camera cone. Mesh LOD ist schon AST/RND; ANM besitzt Pose/IK/Clip/Update-Budget.

- **1** · Mesh/Skeleton/Palette/Clip/IK/Update/Event LOD als getrennte Policies modellieren.
- **2** · Required closure für Sockets/Constraints und Gameplay-independent Pose festlegen.
- **3** · Importance, coverage, age, transition, measured cost, hysteresis und starvation prevention definieren.
- **4** · Absolute sample time für Resume; Offscreen- und frame-hitch-Events nicht unkontrolliert verlieren.
- **5** · 12-Actor LOD-Wechsel, reappear, visible near/far und fallback pressure messen.

**Abnahme:** ANM-T23/T24/T27; stabile Präsentation und budgetierte Pose-Arbeit ohne Authority-Änderung.

**Abhängigkeiten:** ENG · P1 · ANM-02 · Pose Hierarchy von Deformation Palette und Skin Mapping trennen; ENG · P1 · ANM-03 · Immutable AnimationAsset und per-Actor Sampling/Pose State implementieren; ENG · P1 · RND-03 · Hi-Z Occlusion und fehlerbasierte LODs erweitern; ENG · P0 · AST-05 · Geometry Cooker: LOD, Vertex Packing und Baking-Verträge ausbauen; ENG · P1 · NET-06 · NET-P06a · Mehrsample-Playback, Jitter Buffer und bounded Extrapolation

**Quellen:** [game/include/nemisis/net/RemotePoseCadence.hpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/include/nemisis/net/RemotePoseCadence.hpp) · [game/src/net/GameAppMatch.cpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/net/GameAppMatch.cpp) · [engine/src/render/vulkan/resources/mesh/GpuMeshSkinningResources.cpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/render/vulkan/resources/mesh/GpuMeshSkinningResources.cpp) · [engine/include/novacore/render/Renderer.hpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/include/novacore/render/Renderer.hpp)

↳ [ENG · P1 · ANM-08 · ANM-P08c · Animation LOD und budgetierten Actor-Scheduler definieren](../tasks/ANM.md#eng-7a32ba31)
ANM-T23/T24/T27; stabile Präsentation und budgetierte Pose-Arbeit ohne Authority-Änderung.

**ENG · P1 · ANM-08 · ANM-P08d · Actor-basierte Animation Jobs an gemeinsamen Core-Scheduler anbinden** · **Offen**

Unabhängige Actor-Pose-Jobs sind parallelisierbar, mutable Context und Scratch nicht teilen. SRV/PHY besitzen gemeinsame Job-/Single-writer-Verträge.

- **1** · Immutable input snapshots und Asset Leases pro Job erfassen.
- **2** · Per-actor mutable sampling/constraint state und per-worker Scratch isolieren; kein globaler Workerpools-Duplikat.
- **3** · Dependency fences für local pose, constraints, palette und publish definieren; GPU-Submit beim zuständigen Owner.
- **4** · Cancellation/asset reload/life change und Job failure dürfen alte Revisionen nicht überschreiben.
- **5** · Serial vs parallel replay, sanitizer, work-stealing/queue cost und P99 critical path vergleichen.

**Abnahme:** ANM-T27; keine Race-/stale-publication-Fehler und gemessene Verbesserung vor Adoption.

**Abhängigkeiten:** ENG · P1 · ANM-08 · Pose Scratch, vorbereitete Indices und Dirty Subtree Evaluation benchmarken; ENG · P1 · ANM-08 · Animation LOD und budgetierten Actor-Scheduler definieren; ENG · P1 · PHY-08 · PHY-P09 · Thread-sichere Jolt Contact Capture und Job-System-Integration; ENG · P1 · SRV-07 · SRV-P08b · Single-writer Server Job- und Snapshot-Publish-Vertrag evaluieren

**Quellen:** [engine/src/animation/AnimationRuntime.cpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/animation/AnimationRuntime.cpp) · [engine/src/animation/Skeleton.cpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/animation/Skeleton.cpp) · [engine/src/animation/ozz/OzzPoseEvaluator.cpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/animation/ozz/OzzPoseEvaluator.cpp) · [game/src/player/PlayerSkeletalAnimator.cpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/player/PlayerSkeletalAnimator.cpp) · [game/src/net/GameAppMatch.cpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/net/GameAppMatch.cpp)

↳ [ENG · P1 · ANM-08 · ANM-P08d · Actor-basierte Animation Jobs an gemeinsamen Core-Scheduler anbinden](../tasks/ANM.md#eng-57ac8d86)
ANM-T27; keine Race-/stale-publication-Fehler und gemessene Verbesserung vor Adoption.

---

### ANM-09 · Gameplay & Network Pose

**Ziel:** Headless Pose und gemeinsame NET-Zeitbasis.

**Gate:** Gameplay unabhängig von Render-LOD, Framerate und kosmetischen Layers.

- **Neue eigene ANM-09 Tasks (0/1, Momentaufnahme)** · 0 %

**ENG · P1 · ANM-09 · ANM-P09a · Reduzierten Headless Gameplay-Pose-Compiler und Sampler bereitstellen** · **Offen**

NET-208/PHY-137 besitzen Gameplay-Hitbox-Rig/Query Consumer. ANM liefert nur kanonische Pose-Auswertung und Joint Mapping ohne Renderer.

- **1** · Gameplay Joint Set und benötigte Ancestor-/Action-Mappings als AST-cooked profile definieren.
- **2** · Fixed-tick absolute sampling, deterministic state inputs, life/revision und supported interpolation festlegen.
- **3** · Render-only IK, Finger, cloth, LOD und GPU vollständig aus Authority-Pfad ausschließen.
- **4** · Headless CPU sample/export für NET Historical Shape Transforms bereitstellen; Shape Registry/queries bleiben PHY/NET.
- **5** · Identische Zeit/Revision auf Client/Server mit tolerance-oracle, cross-platform und collision-aware fixtures vergleichen.

**Abnahme:** ANM-T26; kanonische CPU Gameplay Pose unabhängig von Renderframerate und visuellen LODs.

**Abhängigkeiten:** ENG · P0 · ANM-02 · Versioniertes Skeleton-/RigDefinition-Schema und semantische IDs definieren; ENG · P1 · ANM-03 · Immutable AnimationAsset und per-Actor Sampling/Pose State implementieren; ENG · P1 · PHY-09 · Historischen Hitbox-Asset-/Physics-Pose-Vertrag vorbereiten; ENG · P0 · SRV-02 · SRV-P07a · Gemeinsames Simulation Timing Profile mit Sekunden-zu-Ticks-Vertrag; ENG · P1 · SRV-05 · SRV-P05a · Engine Target-Abhängigkeiten und Server-only Build-Grenzen schneiden

**Quellen:** [engine/include/novacore/animation/Skeleton.hpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/include/novacore/animation/Skeleton.hpp) · [engine/src/animation/AnimationRuntime.cpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/animation/AnimationRuntime.cpp) · [engine/src/assets/GltfAnimationBridge.cpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/assets/GltfAnimationBridge.cpp) · [engine/include/novacore/animation/CompressedAnimation.hpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/include/novacore/animation/CompressedAnimation.hpp)

↳ [ENG · P1 · ANM-09 · ANM-P09a · Reduzierten Headless Gameplay-Pose-Compiler und Sampler bereitstellen](../tasks/ANM.md#eng-082833bf)
ANM-T26; kanonische CPU Gameplay Pose unabhängig von Renderframerate und visuellen LODs.

**Projektübergreifende Consumer / Foundation:**

↳ [NEM · P1 · ANM-09 · ANM-P09b · ANM Consumer der gemeinsamen NET Presentation Timeline implementieren](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/ANM.md#nem-64f89cf9)
Gemeinsamer nativer ANM Task; Umsetzung beim ausgewiesenen Owner.

↳ [NEM · P1 · ANM-09 · ANM-P09c · Gameplay Pose in NET Hitbox-/SRV-Consumer anbinden](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/ANM.md#nem-807e4596)
Gemeinsamer nativer ANM Task; Umsetzung beim ausgewiesenen Owner.

---

### ANM-10 · Studio Animation Tools

**Ziel:** Rig Designer, Timeline, Retargeting, Graph.

**Gate:** Validierter nondestruktiver Studio-to-Game-Roundtrip.

- **Neue eigene ANM-10 Tasks (0/1, Momentaufnahme)** · 0 %

**ENG · P1 · ANM-10 · ANM-P10c · Offline Retargeting Map und Reference-Pose-Transfer entwickeln** · **Offen**

Rigify Authoring enthält spezielle chest/axis transfer; allgemeines Retargeting nicht nachgewiesen. AST bleibt Cooker-Owner.

- **1** · Source/target semantic mapping mit rest orientation, axes, proportions und helper chain definieren.
- **2** · Relative rest-pose motion in target frame transformieren; nicht nur gleiche Namen/Quaternionwerte kopieren.
- **3** · Translation/root scaling, twist chains, foot/hand contact constraints und invalid mapping policy definieren.
- **4** · Offline cook mit deterministic recipe/hash und error report für contacts, joint ranges, root motion.
- **5** · Zwei unterschiedliche humanoide Rigs und fehlende/inkompatible mappings validieren.

**Abnahme:** ANM-T13; Target Pose/Contact-Fehler im definierten Profil, kein blindes Bone-name matching.

**Abhängigkeiten:** ENG · P0 · ANM-02 · Versioniertes Skeleton-/RigDefinition-Schema und semantische IDs definieren; ENG · P0 · ANM-01 · Cubic-Spline-Treue und segmentbezogene Clip Validation herstellen; ENG · P1 · AST-05 · Skeleton-/Animation-Assets separat cooken und Kompression prüfen

**Quellen:** [engine/include/novacore/animation/Skeleton.hpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/include/novacore/animation/Skeleton.hpp) · [engine/src/assets/GltfAnimationBridge.cpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/assets/GltfAnimationBridge.cpp) · [tools/assets/author_project_rifle_ready.py](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/tools/assets/author_project_rifle_ready.py) · [tools/assets/cook_project_fps_candidate.py](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/tools/assets/cook_project_fps_candidate.py)

↳ [ENG · P1 · ANM-10 · ANM-P10c · Offline Retargeting Map und Reference-Pose-Transfer entwickeln](../tasks/ANM.md#eng-b52d4ecf)
ANM-T13; Target Pose/Contact-Fehler im definierten Profil, kein blindes Bone-name matching.

**Projektübergreifende Consumer / Foundation:**

↳ [STU · P1 · ANM-10 · ANM-P10a · Character Rig Designer mit semantischen Joints und Constraints erweitern](../../studio/tasks/ANM.md#stu-b0b70845)
Gemeinsamer nativer ANM Task; Umsetzung beim ausgewiesenen Owner.

---

### ANM-11 · Advanced Technology R&D

**Ziel:** Warping, Inertialization, Motion Matching.

**Gate:** Nur nach Baseline mit nachgewiesenem Nutzen und Owner-Review.

- **Neue eigene ANM-11 Tasks (0/2, Momentaufnahme)** · 0 %

**ENG · P2 · ANM-11 · ANM-P10f · Stride-/Orientation-/Motion-Warping und Inertialization als bounded Pilot prüfen** · **Offen**

Motor-driven Movement bleibt Authority. Root Motion extraction existiert; warping/inertialization sind vorgeschlagene R&D, nicht Pflicht vor Baseline.

- **1** · Baseline uninterrupted/interruptible fade und authored contact quality erfassen.
- **2** · Stride-/Orientation-Warping an bestätigter Velocity und gait phase mit joint/anchor limits vergleichen.
- **3** · Traversal Motion Curve nur als desired motion an MOV/PHY, bounded warp zu bestätigten Anchors.
- **4** · Inertialization mit pose offsets/derivatives und discontinuity reset evaluieren.
- **5** · A/B contact drift, transition continuity, CPU cost und Owner-Visual Review; bei fehlendem Nutzen verwerfen.

**Abnahme:** ANM-T08/T11/T12/T14; Research nur nach validierter Baseline, keine Gameplay-Änderung durch Animation.

**Abhängigkeiten:** NEM · P1 · ANM-05 · Nemisis Locomotion-/Traversal-Pose-Policy an Movement States anbinden; ENG · P1 · ANM-06 · Foot Contact, Pelvis Compensation und Support-relative IK entwickeln; ENG · P0 · ANM-04 · Interruptible Crossfade vom aktuellen Pose-Zustand entwickeln; ENG · P1 · MOV-06 · Typisierte Traversal Candidates, Motion Curves und sichere Entry/Exit Contracts entwickeln

**Quellen:** [engine/src/animation/AnimationRuntime.cpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/animation/AnimationRuntime.cpp) · [game/src/player/PlayerAnimation.cpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/player/PlayerAnimation.cpp) · [game/src/player/PlayerSkeletalAnimator.cpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/player/PlayerSkeletalAnimator.cpp)

↳ [ENG · P2 · ANM-11 · ANM-P10f · Stride-/Orientation-/Motion-Warping und Inertialization als bounded Pilot prüfen](../tasks/ANM.md#eng-22362125)
ANM-T08/T11/T12/T14; Research nur nach validierter Baseline, keine Gameplay-Änderung durch Animation.

**ENG · P2 · ANM-11 · ANM-P10g · Motion Matching und weitere Rig-Technologien als getrennte Research-Kandidaten evaluieren** · **Offen**

Motion Matching nicht nachgewiesen. Benötigt hochwertige Motion Library und stabile klassische Graphs. Kein automatischer Production-Umbau.

- **1** · Motion Database mit pose/trajectory/contact features, normalisierten Gewichten und continuity cost definieren.
- **2** · Nur Presentation Locomotion, dedizierte Ability Graphs erhalten; keine eigene Movement Authority.
- **3** · Search Quality, CPU/memory, transitions und clip coverage gegen klassische Blend Spaces vergleichen.
- **4** · Full-body IK, DQ skinning für kompatible Scale, morph/facial/secondary motion als getrennte optional research decisions dokumentieren.
- **5** · Kein Feature ohne konkrete Assets, Messvorteil und Owner-Gate zur Production erklären.

**Abnahme:** Research-Entscheidung mit dokumentiertem Nutzen/Kosten, keine Pflichtabhängigkeit für Production.

**Abhängigkeiten:** NEM · P1 · ANM-05 · Nemisis Locomotion-/Traversal-Pose-Policy an Movement States anbinden; ENG · P1 · ANM-10 · Offline Retargeting Map und Reference-Pose-Transfer entwickeln; ENG · P2 · ANM-11 · Stride-/Orientation-/Motion-Warping und Inertialization als bounded Pilot prüfen

**Quellen:** [game/src/player/PlayerAnimation.cpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/player/PlayerAnimation.cpp) · [engine/src/animation/AnimationRuntime.cpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/animation/AnimationRuntime.cpp) · [engine/src/animation/ozz/OzzPoseEvaluator.cpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/animation/ozz/OzzPoseEvaluator.cpp)

↳ [ENG · P2 · ANM-11 · ANM-P10g · Motion Matching und weitere Rig-Technologien als getrennte Research-Kandidaten evaluieren](../tasks/ANM.md#eng-18b81164)
Research-Entscheidung mit dokumentiertem Nutzen/Kosten, keine Pflichtabhängigkeit für Production.

---

### ANM-12 · Production Acceptance

**Ziel:** Technische, visuelle, Hardware- und Consumer-Gates.

**Gate:** Keine behauptete AAA-Freigabe ohne alle erforderlichen Nachweise.

- **Neue eigene ANM-12 Tasks (0/1, Momentaufnahme)** · 0 %

**ENG · P0 · ANM-12 · ANM-P01f · Animation-/Rigging-Contract und SDK-/GPU-Acceptance abnehmen** · **Offen**

Headless und optionale Ozz-CI erfolgreich, tatsächlicher Game-Pin separat. Nicht alle visuellen/GPU-Gates ausgeführt.

- **1** · ANM-T01–28 nach Ownership mit exact SHA, fixture/hash, build und seed ausführen.
- **2** · Native/Ozz und CPU/GPU analytische Parity sowie invalid/pressure/reimport/failure fixtures erfassen.
- **3** · Installed SDK Consumer, optional OFF/ON Ozz und Windows/Linux Headless testen.
- **4** · RND physical GPU matrix mit shared palette/previous pose/fallback budgets vergleichen.
- **5** · Release-/quality gate nur bei nachgewiesenen Contracts und kompatiblen Game/Studio-Consumer markieren.

**Abnahme:** ANM technical gate; keine ungetestete Hardware-/Owner-Abnahme als bestanden.

**Abhängigkeiten:** ENG · P0 · ANM-01 · Skinning Transformräume und Normal-/Tangent-Vertrag absichern; ENG · P0 · ANM-01 · Cubic-Spline-Treue und segmentbezogene Clip Validation herstellen; ENG · P0 · ANM-01 · Native Pose-Auswertung transaktional und revisionssicher machen; ENG · P0 · ANM-04 · Interruptible Crossfade vom aktuellen Pose-Zustand entwickeln; ENG · P1 · ANM-03 · Native/Ozz-Sampling-Fassade und Qualitätsbenchmark integrieren; ENG · P1 · ANM-02 · Pose Hierarchy von Deformation Palette und Skin Mapping trennen; ENG · P1 · ANM-08 · Skinned PoseRevision, Palette Mapping und GPU-Fallback-Consumer härten; ENG · P1 · ANM-08 · Actor-basierte Animation Jobs an gemeinsamen Core-Scheduler anbinden; ENG · P1 · ANM-09 · Reduzierten Headless Gameplay-Pose-Compiler und Sampler bereitstellen; ENG · P0 · AST-10 · Content-Produktionsgates, Clean Checkout und Stress-Matrix abnehmen; ENG · P1 · RND-08 · Renderer-Produktionsgates und Hardware-Matrix abnehmen

**Quellen:** [engine/src/animation/AnimationRuntime.cpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/animation/AnimationRuntime.cpp) · [engine/src/animation/AnimationClip.cpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/animation/AnimationClip.cpp) · [engine/src/assets/GltfAnimationBridge.cpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/assets/GltfAnimationBridge.cpp) · [tests/ozz_animation_tests.cpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tests/ozz_animation_tests.cpp) · [tests/vulkan_skinning_parity_tests.cpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tests/vulkan_skinning_parity_tests.cpp) · [tools/world_editor/CMakeLists.txt](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/CMakeLists.txt)

↳ [ENG · P0 · ANM-12 · ANM-P01f · Animation-/Rigging-Contract und SDK-/GPU-Acceptance abnehmen](../tasks/ANM.md#eng-d251e29a)
ANM technical gate; keine ungetestete Hardware-/Owner-Abnahme als bestanden.

**Projektübergreifende Consumer / Foundation:**

↳ [NEM · P0 · ANM-12 · ANM-P06e · Nemisis First-/Third-Person und 6v6 Animation Production Acceptance](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/ANM.md#nem-a0e561eb)
Gemeinsamer nativer ANM Task; Umsetzung beim ausgewiesenen Owner.

↳ [STU · P1 · ANM-12 · ANM-P10h · Studio-to-Game Rig-/Animation-Authoring-Acceptance durchführen](../../studio/tasks/ANM.md#stu-e47c85dd)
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

↳ [ENG · P0 · RND-01 · GPU-Allokation, Speicherbudget und Retirement vereinheitlichen](../tasks/RND.md#eng-7a184f4b)
Gemeinsame kanonische Aufgabe; ANM ergänzt ausschließlich seinen Consumer-Vertrag.

↳ [ENG · P0 · RND-02 · Mesh- und Textur-Uploads asynchron batchen](../tasks/RND.md#eng-484037e2)
Gemeinsame kanonische Aufgabe; ANM ergänzt ausschließlich seinen Consumer-Vertrag.

↳ [ENG · P1 · RND-03 · Hi-Z Occlusion und fehlerbasierte LODs erweitern](../tasks/RND.md#eng-60779bce)
Gemeinsame kanonische Aufgabe; ANM ergänzt ausschließlich seinen Consumer-Vertrag.

↳ [ENG · P1 · RND-05 · Motion Vectors, AA und Upscaling-Vertrag implementieren](../tasks/RND.md#eng-93094eac)
Gemeinsame kanonische Aufgabe; ANM ergänzt ausschließlich seinen Consumer-Vertrag.

↳ [ENG · P1 · RND-06 · First-/Third-Person Rendering und Skinning-Presentation optimieren](../tasks/RND.md#eng-f7ba1998)
Gemeinsame kanonische Aufgabe; ANM ergänzt ausschließlich seinen Consumer-Vertrag.

↳ [ENG · P0 · AST-01 · AST-P01 · Node-Normalen und Transformketten korrigieren](../tasks/AST.md#eng-b5676c68)
Gemeinsame kanonische Aufgabe; ANM ergänzt ausschließlich seinen Consumer-Vertrag.

↳ [ENG · P0 · AST-01 · glTF Capability-Matrix und unterstützte Datenpfade definieren](../tasks/AST.md#eng-3d81b39d)
Gemeinsame kanonische Aufgabe; ANM ergänzt ausschließlich seinen Consumer-Vertrag.

↳ [ENG · P0 · AST-03 · GUID, Revision und atomare Registry-Mounts einführen](../tasks/AST.md#eng-73a3d481)
Gemeinsame kanonische Aufgabe; ANM ergänzt ausschließlich seinen Consumer-Vertrag.

↳ [ENG · P0 · AST-04 · Bestehende Cooker in versionierte Rezepte und Build Graph integrieren](../tasks/AST.md#eng-d5bcdb3e)
Gemeinsame kanonische Aufgabe; ANM ergänzt ausschließlich seinen Consumer-Vertrag.

↳ [ENG · P0 · AST-05 · Geometry Cooker: LOD, Vertex Packing und Baking-Verträge ausbauen](../tasks/AST.md#eng-06a81c27)
Gemeinsame kanonische Aufgabe; ANM ergänzt ausschließlich seinen Consumer-Vertrag.

↳ [ENG · P1 · AST-05 · Skeleton-/Animation-Assets separat cooken und Kompression prüfen](../tasks/AST.md#eng-5060b20d)
Gemeinsame kanonische Aufgabe; ANM ergänzt ausschließlich seinen Consumer-Vertrag.

↳ [ENG · P0 · AST-06 · Versionierte Asset-Packages und Client-/Server-Closure pilotieren](../tasks/AST.md#eng-adb82a30)
Gemeinsame kanonische Aufgabe; ANM ergänzt ausschließlich seinen Consumer-Vertrag.

↳ [ENG · P0 · AST-07 · Typisierte Asset Handles, Revisionen und CPU-Leases entwickeln](../tasks/AST.md#eng-dd651d0b)
Gemeinsame kanonische Aufgabe; ANM ergänzt ausschließlich seinen Consumer-Vertrag.

↳ [ENG · P1 · AST-07 · Transaktionalen Reimport und Hot Reload mit Revision Swap entwickeln](../tasks/AST.md#eng-b3510e93)
Gemeinsame kanonische Aufgabe; ANM ergänzt ausschließlich seinen Consumer-Vertrag.

↳ [ENG · P0 · PHY-03 · Gemeinsame Ray-/Shape-/Overlap-Query-API mit Filter und Fehlerstatus schneiden](../tasks/PHY.md#eng-d7a18692)
Gemeinsame kanonische Aufgabe; ANM ergänzt ausschließlich seinen Consumer-Vertrag.

↳ [ENG · P0 · PHY-05 · Moving-/Rotating-Support mit Start-/Target-Pose und lokalen Anchors](../tasks/PHY.md#eng-e4f9a8ba)
Gemeinsame kanonische Aufgabe; ANM ergänzt ausschließlich seinen Consumer-Vertrag.

↳ [ENG · P1 · PHY-09 · Historischen Hitbox-Asset-/Physics-Pose-Vertrag vorbereiten](../tasks/PHY.md#eng-87e1a6ed)
Gemeinsame kanonische Aufgabe; ANM ergänzt ausschließlich seinen Consumer-Vertrag.

↳ [ENG · P1 · MOV-06 · Typisierte Traversal Candidates, Motion Curves und sichere Entry/Exit Contracts entwickeln](../tasks/MOV.md#eng-4df24cd6)
Gemeinsame kanonische Aufgabe; ANM ergänzt ausschließlich seinen Consumer-Vertrag.

↳ [NEM · P0 · MOV-08 · MOV-P09a · Predicted Aim und High-frequency Presentation Look trennen](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/MOV.md#nem-62b6d493)
Gemeinsame kanonische Aufgabe; ANM ergänzt ausschließlich seinen Consumer-Vertrag.

↳ [ENG · P1 · MOV-09 · Movement Events, Presentation Dedup und Animation-/Audio-Vertrag definieren](../tasks/MOV.md#eng-fc60e4e4)
Gemeinsame kanonische Aufgabe; ANM ergänzt ausschließlich seinen Consumer-Vertrag.

↳ [NEM · P1 · NET-06 · NET-P06b · Remote Root, Animation und Equipment auf eine Timeline bringen](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/NET.md#nem-1a21371b)
Gemeinsame kanonische Aufgabe; ANM ergänzt ausschließlich seinen Consumer-Vertrag.

↳ [NEM · P1 · NET-10 · NET-P09 · Gameplay-Hitbox-Rig/Gameplay-Pose als Match-Consumer integrieren](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/NET.md#nem-62c563a0)
Gemeinsame kanonische Aufgabe; ANM ergänzt ausschließlich seinen Consumer-Vertrag.

↳ [ENG · P1 · SRV-05 · SRV-P05a · Engine Target-Abhängigkeiten und Server-only Build-Grenzen schneiden](../tasks/SRV.md#eng-3e317ec3)
Gemeinsame kanonische Aufgabe; ANM ergänzt ausschließlich seinen Consumer-Vertrag.

↳ [ENG · P1 · SRV-07 · SRV-P08b · Single-writer Server Job- und Snapshot-Publish-Vertrag evaluieren](../tasks/SRV.md#eng-fede2200)
Gemeinsame kanonische Aufgabe; ANM ergänzt ausschließlich seinen Consumer-Vertrag.

**ANM Keywords:** `animation` · `rigging` · `ANM` · `ozz` · `skinning` · `pose` · `constraints` · `studio` · `QA`

---

---

<a name="kapitel-17"></a>

## 🎮 Bereich 08 · Advanced Gameplay Framework

**Stand: Analyse 06.12.2026, Planung offen.** Audit 06.12.2026 · Novacore `b1d639714f68d0d472e1cf8e9c56786522a390ef` · Nemisis `2abcee7e51987c221c7bb60c9b6f2874d54ce116` · Game-Consumer-Pin `4957f2de14a10a8a49c74bc18d77e3904e5375bf` (aus bisherigen Pin-Prüfungen; Engine main ≠ Consumer).

- **Neue Tasks in Novacore** · 20
- **GPL gesamt** · 47 Tasks · 20 Befunde · 30 Regressionen
- **Neue GPL-Tasks erledigt** · 0/47 · Status-Momentaufnahme

- **GPL · neue Tasks Novacore (0/20)** · 0 %

**Keine neuen Builds, Gameplay-Replays, Performance-/WAN-/Owner-Abnahmen.** Bestehende Nachweise und Status bleiben erhalten.

<a name="kapitel-18"></a>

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

**Eigene Slices:**

↳ [ENG · P0 · GPL-01 · GPL-P02b · Semantisch transaktionalen Gameplay-Reload an AST/Core anbinden](../tasks/GPL.md#eng-916b29a5)
GPL-T03/T26: letzte gültige Revision bleibt verfügbar; keine Teilpublikation.

**Gemeinsame Consumer / Abhängigkeiten:** NEM GPL-P02a Gameplay-Definitionen vor Registry-Mutation vollständig validieren, NEM GPL-P02c Attachment-Slots und Host-Kompatibilität lückenlos prüfen, NEM GPL-P04a Gültige Nullwerte im virtuellen Action-State ausdrücklich repräsentieren, NEM GPL-P03a Health-/Damage-Domäne und gültige Life-State-Übergänge absichern, NEM GPL-P03b Explizite Life-State-Action-Permissions im lokalen und Match-Pfad prüfen, NEM GPL-P04b Zeitabhängige virtuelle Equipment-Aktionen an gemeinsamen Tick-Vertrag anbinden

↳ [NEM · P0 · GPL-01 · GPL-P02a · Gameplay-Definitionen vor Registry-Mutation vollständig validieren](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/GPL.md#nem-b942ecc2)
Kanonische Cross-Project-Aufgabe; keine Duplikatanlage.

- [ ] Vorbedingungen und Revision prüfen
- [ ] Vertrag implementieren und Regression ausführen
- [ ] Consumer-Gate und offene Owner-Fragen dokumentieren

---

### GPL-02 · Gameplay Definitions

**Gate:** Versionierte Schemas, kompakte IDs, Tags und AST-Revisionen.

**Eigene Slices:**

↳ [ENG · P0 · GPL-02 · GPL-P02d · Typisierte Gameplay Definition Schemas und AST-Handles definieren](../tasks/GPL.md#eng-edcdf338)
GPL-T02/T03/T04/T26; immutable, rendererfreie Gameplay Definition Sets.

↳ [ENG · P1 · GPL-02 · GPL-P05a · Gameplay Tags und Conditions mit eindeutiger Source-Ownership entwickeln](../tasks/GPL.md#eng-19c1e39a)
GPL-T18/T20; Conditions reproduzierbar, Tags widersprechen bestätigtem State nicht.

- [ ] Vorbedingungen und Revision prüfen
- [ ] Vertrag implementieren und Regression ausführen
- [ ] Consumer-Gate und offene Owner-Fragen dokumentieren

---

### GPL-03 · Character Framework

**Gate:** Session/Controller/Life trennen; gemeinsame Gameplay-Systeme in ECS und Match.

**Eigene Slices:**

↳ [ENG · P0 · GPL-03 · GPL-P01b · Schmalen GameplayTickContext und gemeinsame System-Ports definieren](../tasks/GPL.md#eng-fa7adce2)
GPL-T01/T30; gemeinsame Simulationsfunktionen, keine zweite World/Clock.

↳ [ENG · P0 · GPL-03 · GPL-P03c · Character-Archetype, Possession und Life-Generation-Vertrag schneiden](../tasks/GPL.md#eng-8652600d)
GPL-T15; keine Mutation alter Life, kein eigener Spawn-Geometrie-Solver.

**Gemeinsame Consumer / Abhängigkeiten:** NEM GPL-P03d Lokale Reset- und Match-Respawn-Operationen zusammenführen, NEM GPL-P01c Gemeinsame Gameplay-Systeme aus GameApp und MatchArena extrahieren

↳ [NEM · P0 · GPL-03 · GPL-P03d · Lokale Reset- und Match-Respawn-Operationen zusammenführen](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/GPL.md#nem-f18c2241)
Kanonische Cross-Project-Aufgabe; keine Duplikatanlage.

- [ ] Vorbedingungen und Revision prüfen
- [ ] Vertrag implementieren und Regression ausführen
- [ ] Consumer-Gate und offene Owner-Fragen dokumentieren

---

### GPL-04 · Attributes & Effects

**Gate:** Base/Current/Effective, Modifier, Lifetime und Stacking.

**Eigene Slices:**

↳ [ENG · P1 · GPL-04 · GPL-P05b · Attribute Set und deterministische Modifier-Aggregation entwickeln](../tasks/GPL.md#eng-03908cbf)
GPL-T16/T17; deterministische, nachvollziehbare Attributwerte.

↳ [ENG · P1 · GPL-04 · GPL-P05c · Bounded Gameplay Effects, Lifetime und Stacking implementieren](../tasks/GPL.md#eng-b4d49799)
GPL-T17/T29; keine unbegrenzten Effect-/Timer-Listen.

**Gemeinsame Consumer / Abhängigkeiten:** NEM GPL-P05d Training- und Match-Health über gemeinsame Effect-Commit-Verträge führen

↳ [NEM · P1 · GPL-04 · GPL-P05d · Training- und Match-Health über gemeinsame Effect-Commit-Verträge führen](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/GPL.md#nem-b0c0c598)
Kanonische Cross-Project-Aufgabe; keine Duplikatanlage.

- [ ] Vorbedingungen und Revision prüfen
- [ ] Vertrag implementieren und Regression ausführen
- [ ] Consumer-Gate und offene Owner-Fragen dokumentieren

---

### GPL-05 · Ability Framework

**Gate:** Activation, Cancellation, Cooldowns und Action Arbitration über MOV.

**Eigene Slices:**

↳ [ENG · P1 · GPL-05 · GPL-P06a · Allgemeinen Ability Lifecycle mit validierten Activation Results entwickeln](../tasks/GPL.md#eng-d645a23c)
GPL-T18/T19; Aktivierung genau einmal, keine unzulässigen Ressourcenänderungen.

↳ [ENG · P1 · GPL-05 · GPL-P06b · Deterministische Action Arbitration und Channel-Policies definieren](../tasks/GPL.md#eng-0f15489b)
GPL-T20; Owner-Policy für erlaubte Kombinationen dokumentiert.

**Gemeinsame Consumer / Abhängigkeiten:** NEM GPL-P06c Bestehende Movement-Abilities schrittweise an gemeinsamen GPL-Lifecycle anbinden

↳ [NEM · P1 · GPL-05 · GPL-P06c · Bestehende Movement-Abilities schrittweise an gemeinsamen GPL-Lifecycle anbinden](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/GPL.md#nem-87322bb4)
Kanonische Cross-Project-Aufgabe; keine Duplikatanlage.

- [ ] Vorbedingungen und Revision prüfen
- [ ] Vertrag implementieren und Regression ausführen
- [ ] Consumer-Gate und offene Owner-Fragen dokumentieren

---

### GPL-06 · Inventory & Equipment

**Gate:** Instance IDs, Ownership, Slots, Effective Definition und UI-Vertrag.

**Eigene Slices:**

↳ [ENG · P0 · GPL-06 · GPL-P04c · Individuelle Item Instance IDs und Ownership-State definieren](../tasks/GPL.md#eng-e84dfc0f)
GPL-T09/T10; eindeutige Item-Identität und Lifetime.

↳ [ENG · P1 · GPL-06 · GPL-P07a · Slot-basiertes Inventory und atomare Transfers entwickeln](../tasks/GPL.md#eng-742dcdfb)
GPL-T10/T22/T29; genau ein Owner, keine unzulässigen Kopien.

↳ [ENG · P1 · GPL-06 · GPL-P07b · Attachment Compatibility und revisionsbasierte Effective Definition kompilieren](../tasks/GPL.md#eng-194c07da)
GPL-T06/T07/T08; unveränderte Definition wird nicht erneut kompiliert.

**Gemeinsame Consumer / Abhängigkeiten:** NEM GPL-P04d Bestehende Equipment States auf Item Instances migrieren, NEM GPL-P07c Mobility Modifier über vereinbarten MOV-Attributvertrag entscheiden, NEM GPL-P07d Gemeinsame Equipment View Models für Menü, HUD und Presentation bereitstellen

↳ [NEM · P0 · GPL-06 · GPL-P04d · Bestehende Equipment States auf Item Instances migrieren](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/GPL.md#nem-142b7552)
Kanonische Cross-Project-Aufgabe; keine Duplikatanlage.

- [ ] Vorbedingungen und Revision prüfen
- [ ] Vertrag implementieren und Regression ausführen
- [ ] Consumer-Gate und offene Owner-Fragen dokumentieren

---

### GPL-07 · World Interaction

**Gate:** Query, Prompt, validierter Transfer und Gameplay Entity Factory.

**Eigene Slices:**

↳ [ENG · P1 · GPL-07 · GPL-P07e · Generische Interaction Definitions, Candidate- und Commit-Vertrag entwickeln](../tasks/GPL.md#eng-5f36529c)
GPL-T21/T22; kein eigener Collision Layer, keine Teilmutation.

↳ [ENG · P1 · GPL-07 · GPL-P07g · Gameplay Entity Factory und Prefab-Component-Vertrag vorbereiten](../tasks/GPL.md#eng-942bb6b5)
GPL-T15/T21/T28; WORLD besitzt Serialisierung, GPL nur Gameplay-Semantik.

**Gemeinsame Consumer / Abhängigkeiten:** NEM GPL-P07f Training Station und konsumierbare Item-Pickup als gemeinsame Consumer pilotieren

↳ [NEM · P1 · GPL-07 · GPL-P07f · Training Station und konsumierbare Item-Pickup als gemeinsame Consumer pilotieren](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/GPL.md#nem-67068320)
Kanonische Cross-Project-Aufgabe; keine Duplikatanlage.

- [ ] Vorbedingungen und Revision prüfen
- [ ] Vertrag implementieren und Regression ausführen
- [ ] Consumer-Gate und offene Owner-Fragen dokumentieren

---

### GPL-08 · Gameplay Rules & Events

**Gate:** Event Batches, deterministische Commits, Teams, Modes und Training Scenarios.

**Eigene Slices:**

↳ [ENG · P1 · GPL-08 · GPL-P08a · Typisierte Gameplay Result Events und immutable Commit Batches definieren](../tasks/GPL.md#eng-d1c73144)
GPL-T24/T25/T29; ein autoritativer Commit, mehrere read-only Consumer.

↳ [ENG · P1 · GPL-08 · GPL-P08c · Game Mode Interface und explizite Team Identity schneiden](../tasks/GPL.md#eng-3b417de8)
GPL-T23/T24/T30; kein zweiter Match Host oder Lifecycle.

**Gemeinsame Consumer / Abhängigkeiten:** NEM GPL-P08b Gemeinsame GPL-Commit-Phasen in Nemisis Match/Training integrieren, NEM GPL-P08d Tatsächliche Match-Mode-Config und unterstützte Regeln vereinheitlichen, NEM GPL-P08e Dev Range Session als eigenständigen Gameplay Scenario Consumer organisieren

↳ [NEM · P1 · GPL-08 · GPL-P08b · Gemeinsame GPL-Commit-Phasen in Nemisis Match/Training integrieren](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/GPL.md#nem-0cdadc6a)
Kanonische Cross-Project-Aufgabe; keine Duplikatanlage.

- [ ] Vorbedingungen und Revision prüfen
- [ ] Vertrag implementieren und Regression ausführen
- [ ] Consumer-Gate und offene Owner-Fragen dokumentieren

---

### GPL-09 · Prediction & Replication

**Gate:** GPL-State-Schema, gemeinsames Manifest, NET Replay und Ressourcenbudgets.

**Eigene Slices:**

↳ [ENG · P1 · GPL-09 · GPL-P09b · Gameplay Component Schemas auf gemeinsamer NET Registry definieren](../tasks/GPL.md#eng-af20ce34)
GPL-T27; keine separate GPL Replication Runtime.

↳ [ENG · P1 · GPL-09 · GPL-P09d · Gameplay Runtime Hot Paths und bounded Ressourcenbudgets messen](../tasks/GPL.md#eng-5b452559)
GPL-T08/T29; belegte Ressourcenlimits und keine unnötigen Rebuilds.

**Gemeinsame Consumer / Abhängigkeiten:** NEM GPL-P09a GPL Definition Closure in vorhandenes Match Compatibility Manifest integrieren, NEM GPL-P09c GPL-States und Events in vorhandene Prediction/Reconciliation integrieren

↳ [NEM · P0 · GPL-09 · GPL-P09a · GPL Definition Closure in vorhandenes Match Compatibility Manifest integrieren](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/GPL.md#nem-ae86e681)
Kanonische Cross-Project-Aufgabe; keine Duplikatanlage.

- [ ] Vorbedingungen und Revision prüfen
- [ ] Vertrag implementieren und Regression ausführen
- [ ] Consumer-Gate und offene Owner-Fragen dokumentieren

---

### GPL-10 · Studio Gameplay Tools

**Gate:** Character/Content/World/Diagnostics: validierte Assets und echte Runtime Preview.

**Gemeinsame Consumer / Abhängigkeiten:** STU GPL-P10a Character Archetype und Attribute/Effect Inspector integrieren, STU GPL-P10b Ability Designer mit Conditions, Timing und Action Diagnostics integrieren, STU GPL-P10c Inventory- und Equipment-Kompatibilitäts-Inspector entwickeln, STU GPL-P10d Interaction- und Scenario-Authoring in World/Diagnostics integrieren

↳ [STU · P1 · GPL-10 · GPL-P10a · Character Archetype und Attribute/Effect Inspector integrieren](../../studio/tasks/GPL.md#stu-a0a94a52)
Kanonische Cross-Project-Aufgabe; keine Duplikatanlage.

- [ ] Vorbedingungen und Revision prüfen
- [ ] Vertrag implementieren und Regression ausführen
- [ ] Consumer-Gate und offene Owner-Fragen dokumentieren

---

### GPL-11 · Advanced Gameplay R&D

**Gate:** Objective-/Graph-Pilot erst hinter vorhandenen Match- und Owner-Gates.

**Eigene Slices:**

↳ [ENG · P2 · GPL-11 · GPL-P10e · Begrenzten typisierten Gameplay Graph Compiler als Pilot evaluieren](../tasks/GPL.md#eng-1350beb2)
GPL-T18/T20/T28/T29; erst nach stabilen Runtime-Verträgen; kein universelles Scripting auf Vorrat.

**Gemeinsame Consumer / Abhängigkeiten:** NEM GPL-P08f Objective- und Control-Verträge als späteren Research-Pilot evaluieren

↳ [NEM · P2 · GPL-11 · GPL-P08f · Objective- und Control-Verträge als späteren Research-Pilot evaluieren](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/GPL.md#nem-e0abd7ad)
Kanonische Cross-Project-Aufgabe; keine Duplikatanlage.

- [ ] Vorbedingungen und Revision prüfen
- [ ] Vertrag implementieren und Regression ausführen
- [ ] Consumer-Gate und offene Owner-Fragen dokumentieren

---

### GPL-12 · Production Acceptance

**Gate:** Contract, 1v1 vor 6v6, WAN/Soak, Headless und Studio-to-Game-to-Server.

**Eigene Slices:**

↳ [ENG · P0 · GPL-12 · GPL-P01d · Gameplay Framework Contract und Headless SDK Acceptance abnehmen](../tasks/GPL.md#eng-16ac0c02)
GPL-T01–30 relevante Engine-Contracts; keine Hardware-/Owner-Abnahme erfinden.

**Gemeinsame Consumer / Abhängigkeiten:** NEM GPL-P01e Nemisis Gameplay Production Acceptance mit 1v1 und 6v6 abnehmen, STU GPL-P10f Studio-to-Game-to-Server Gameplay Roundtrip abnehmen

↳ [NEM · P0 · GPL-12 · GPL-P01e · Nemisis Gameplay Production Acceptance mit 1v1 und 6v6 abnehmen](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/GPL.md#nem-a0306746)
Kanonische Cross-Project-Aufgabe; keine Duplikatanlage.

- [ ] Vorbedingungen und Revision prüfen
- [ ] Vertrag implementieren und Regression ausführen
- [ ] Consumer-Gate und offene Owner-Fragen dokumentieren

<a name="kapitel-19"></a>

## 🔗 Bereits vorhandene Aufgaben (erweitert, nicht ersetzt)

↳ [ENG · P0 · AST-03 · GUID, Revision und atomare Registry-Mounts einführen](../tasks/AST.md#eng-73a3d481)
GPL Definition IDs und immutable Revisionen als AST-Consumer aufnehmen; keine parallele allgemeine Asset Registry.

↳ [ENG · P0 · AST-03 · AST-P04 · Typisierten Dependency Resolver und Load Plans entwickeln](../tasks/AST.md#eng-269226ed)
Character/Ability/Item/Effect/Mode-Referenzen in typisierte Gameplay Closure aufnehmen und invalid dependencies prüfen.

↳ [ENG · P0 · AST-06 · Versionierte Asset-Packages und Client-/Server-Closure pilotieren](../tasks/AST.md#eng-adb82a30)
Gameplay-only Server Package enthält alle gültigen Definition Revisions, ohne kosmetische Runtime-Abhängigkeit.

↳ [ENG · P0 · AST-07 · Typisierte Asset Handles, Revisionen und CPU-Leases entwickeln](../tasks/AST.md#eng-dd651d0b)
GPL Definition-/Item-Handles nutzen AST-Leases und Generationen; Lifetime über Match und Reimport prüfen.

↳ [ENG · P1 · AST-07 · Transaktionalen Reimport und Hot Reload mit Revision Swap entwickeln](../tasks/AST.md#eng-b3510e93)
Semantischen Gameplay Candidate vollständig validieren und an Tick Boundary veröffentlichen; letzter gültiger Stand und Match-Pin bleiben.

↳ [ENG · P1 · AST-09 · Prefab-, World-Cell- und HLOD-Cook-Pilot vorbereiten](../tasks/AST.md#eng-ff12cd85)
Gameplay-Archetype/Interaction-Referenzen im bestehenden Prefab-Cook-Vertrag zulassen; World/AST bleibt Owner.

↳ [ENG · P0 · PHY-03 · Gemeinsame Ray-/Shape-/Overlap-Query-API mit Filter und Fehlerstatus schneiden](../tasks/PHY.md#eng-d7a18692)
GPL Interaction Candidates konsumieren gemeinsames Query API inklusive Fehlerstatus, Filter und stabile Collider-IDs.

↳ [ENG · P0 · PHY-07 · PHY-P08 · Swept Trigger, Occupancy und kritische Event-Pfade entwickeln](../tasks/PHY.md#eng-efb07906)
Trigger/Occupancy für Interactable/Objective als bestätigte Events aus PHY liefern; GPL bewertet Gameplay Policy.

↳ [ENG · P0 · MOV-02 · Deterministischen Movement Intent-/Transition-Resolver entwickeln](../tasks/MOV.md#eng-3abe4eb1)
GPL allgemeine Action Arbitration ruft den MOV Transition Resolver auf, ohne Bewegungsoperationen zu duplizieren.

↳ [ENG · P0 · MOV-09 · MOV-P07a · Versioniertes, validiertes Movement Profile Asset definieren](../tasks/MOV.md#eng-baf0d5d9)
Gameplay Modifier nur über validierten Movement Profile-Vertrag; Mobility-Policy erst nach Owner-Freigabe.

↳ [ENG · P1 · MOV-09 · Movement Events, Presentation Dedup und Animation-/Audio-Vertrag definieren](../tasks/MOV.md#eng-fc60e4e4)
Gameplay Action-/Effect-Result an vorhandene MOV/NET Event Identity und Dedup anbinden.

↳ [ENG · P1 · NET-07 · Network Entity-/Component-Registry und versionierte Owner-/Remote-Schemas](../tasks/NET.md#eng-eeca9008)
GPL Component Schemas klassifizieren Authority, Owner/Remote, Prediction/History und bounded counts.

↳ [ENG · P0 · SRV-02 · SRV-P07a · Gemeinsames Simulation Timing Profile mit Sekunden-zu-Ticks-Vertrag](../tasks/SRV.md#eng-6579f5ae)
GPL Action-/Ability-/Effect-Zeitwerte aus gemeinsamem Timing Profile; Rundung und Lifetime-Policy explizit.

↳ [ENG · P1 · SRV-11 · SRV-P09b · Autoritativen Headless Replay Runner und Checkpoint-Contract entwickeln](../tasks/SRV.md#eng-4d679af2)
Replay Package um accepted action decisions, Item-/Life-IDs, Effect Results und GPL State Hash erweitern.

↳ [ENG · P1 · ANM-07 · ANM-P07a · GripProfile zu versioniertem Attachment-/Constraint-Asset erweitern](../tasks/ANM.md#eng-7f64a097)
Gameplay AttachmentCompatibility referenziert RigSocket-/Grip-Definition; ANM bleibt Pose-/Attachment-Owner.

**GPL Keywords:** `gameplay` · `GPL` · `character` · `abilities` · `attributes` · `effects` · `inventory` · `interaction` · `authority` · `studio` · `QA`

---

[Weiter zu Teil 3](Roadmap-3.md)
