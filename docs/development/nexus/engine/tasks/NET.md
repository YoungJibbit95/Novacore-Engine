# NovaCore Engine · Netzwerk und Replikation

[Gemeinsame Integration](../../README.md) · [NovaCore Engine](../README.md) · [Nemisis](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/README.md) · [NovaCore Studio](../../studio/README.md)

20 Aufgaben · [Reihenfolge](../../ORDER.md) · [Nemisis](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/NET.md) · [NovaCore Studio](../../studio/tasks/NET.md)

| Aufgabe | Nexus | Stufe | Direkte Voraussetzungen |
| --- | --- | ---: | ---: |
| [NET-00 · NET-P01 · Packet-/Command-/Snapshot-Trace und Network-Metriken etablieren](#eng-74e479b8) | P0 · Offen | 1 | 0 |
| [NET-01 · NET-P02a · Command Sequence, Target Tick und Deadline-Vertrag](#eng-412261b0) | P0 · Offen | 2 | 1 |
| [NET-02 · Datagram-Socket Status, Payload Budget und begrenzte Receive-Batches härten](#eng-6ee955f2) | P0 · Offen | 2 | 1 |
| [NET-02 · Schmales Transport Interface mit Local/InMemory/Test Backends](#eng-168fbc87) | P0 · Offen | 3 | 1 |
| [NET-02 · NET-P05 · GameNetworkingSockets optional als Production-Kandidat evaluieren](#eng-26b6f83e) | P1 · Offen | 4 | 2 |
| [NET-03 · Message Delivery Classes und getrennte ACK-Ebenen schneiden](#eng-6dc80feb) | P0 · Offen | 4 | 2 |
| [NET-03 · Geschützte Session-, Connection- und Epoch-Verträge integrieren](#eng-19ca9db9) | P1 · Offen | 5 | 2 |
| [NET-03 · Versionierte Codec-/Parser-Validierung und Paketgrenzen vereinheitlichen](#eng-02b6bcb8) | P0 · Offen | 3 | 2 |
| [NET-04 · NET-P04a · Monotone Network Clock und RTT/Jitter-Schätzung entwickeln](#eng-1b3ccc99) | P0 · Offen | 4 | 2 |
| [NET-04 · Fractional Simulation Time und gemeinsame Presentation-/Command-Zeitreferenzen](#eng-f8cab6ad) | P0 · Offen | 5 | 3 |
| [NET-05 · NET-P07a · Generisches Reconciliation-/Replay-Framework begrenzen](#eng-259fd190) | P0 · Offen | 20 | 4 |
| [NET-06 · NET-P06a · Mehrsample-Playback, Jitter Buffer und bounded Extrapolation](#eng-016527ce) | P1 · Offen | 6 | 2 |
| [NET-07 · Network Entity-/Component-Registry und versionierte Owner-/Remote-Schemas](#eng-eeca9008) | P1 · Offen | 7 | 3 |
| [NET-07 · NET-P08a · Acknowledged Baseline Lifecycle und Keyframe Recovery](#eng-bbc1c849) | P1 · Offen | 8 | 2 |
| [NET-07 · NET-P08b · Field-level Deltas, Packetization und bounded Snapshot Buffers](#eng-1060967d) | P1 · Offen | 9 | 2 |
| [NET-08 · Bit Reader/Writer, Varints und kanonische Quantisierungs-API](#eng-1a70a73e) | P1 · Offen | 4 | 1 |
| [NET-08 · Replication Relevance, Priority Aging und Interest Management pilotieren](#eng-7fb921dd) | P2 · Offen | 12 | 3 |
| [NET-08 · Connection Quality, Send Pacing und adaptive Snapshot Budgets](#eng-c46aafb8) | P1 · Offen | 5 | 4 |
| [NET-09 · Fractional History Sampling und read-only Query Context integrieren](#eng-da76090b) | P1 · Offen | 19 | 3 |
| [NET-12 · NET-P10c · Transport-/Replication-/History-Contract Acceptance](#eng-4214c5aa) | P0 · Offen | 21 | 7 |

<a name="eng-74e479b8"></a>

## ENG · P0 | NET-00 · NET-P01 · Packet-/Command-/Snapshot-Trace und Network-Metriken etablieren

**Offen** · Priorität `high` · Stufe 1 · [02 · NovaCore Engine · Roadmap & Architecture](../reference/Roadmap.md)

**Voraussetzungen**  Keine eingetragen

<details><summary>12 direkte Folgeaufgaben</summary>

[NEM · NET-P01 · Historische 6v6-Baseline mit heutiger Revision wiederholen](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/NET.md#nem-801e51af) · [ENG · NET-P02a · Command Sequence, Target Tick und Deadline-Vertrag](#eng-412261b0) · [ENG · Datagram-Socket Status, Payload Budget und begrenzte Receive-Batches härten](#eng-6ee955f2) · [ENG · Versionierte Codec-/Parser-Validierung und Paketgrenzen vereinheitlichen](#eng-02b6bcb8) · [ENG · NET-P04a · Monotone Network Clock und RTT/Jitter-Schätzung entwickeln](#eng-1b3ccc99) · [ENG · NET-P06a · Mehrsample-Playback, Jitter Buffer und bounded Extrapolation](#eng-016527ce) · [ENG · Connection Quality, Send Pacing und adaptive Snapshot Budgets](#eng-c46aafb8) · [NEM · Simultaneous Gameplay Resolution als explizite Match-Regel definieren](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/NET.md#nem-3202f4a6) · [NEM · NET-P10a · Bestehenden UDP-Impairment-Relay für reproduzierbare Profile ausbauen](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/NET.md#nem-ef396702) · [STU · NET-P10b · Network Diagnostics und Command-/Baseline-Timeline in Studio](../../studio/tasks/NET.md#stu-7a762ebb) · [ENG · SRV-P01a · Deadline-, Tick- und Clock-Telemetrie definieren](SRV.md#eng-5bb76e9b) · [ENG · SRV-P08d · Structured Server Logs, bounded Exporter und aggregierbare Metriken anbinden](SRV.md#eng-41304189)

</details>

**Bestand / Quellcode:** Protocol.cpp, LocalDatagram.cpp, FacilityMatch.cpp::RoundStats; die vorhandenen Stats messen Tickzeit und versuchte Snapshot-Sends, nicht die tatsächliche Delivery.

**Technische Umsetzung:** Gemeinsames Trace-Schema mit Connection/Match-Epoch, Paketfolge, Commandfolge, Receive/Execute-Zeit, Snapshot-/Baseline-ID und Fehlergrund. Begrenzte Ringbuffers; monotone Zeiten, Export ohne Session-Geheimnisse.

**Abnahme:**

- [ ] P50/P95/P99 und Peak je Decode/Dispatch/Encode/Query/Replay getrennt <!-- 3825c286-5fdc-51cb-96de-64e1eeead824 -->
- [ ] Sent/received/dropped/rejected, Queue Age und Reordering zählen <!-- 328bb2fd-c408-57c2-963d-39667b85867b -->
- [ ] Trace-Korrelation bis zur Presentation <!-- fec45f74-a06a-5c3c-a3d5-9286af857f93 -->
- [ ] Headless-Export und deterministische Fixtures <!-- 823552c5-0384-5cb2-9792-80f131f1bb44 -->
- [ ] Overhead und Speicher messen <!-- 22bdad2e-cad5-5885-8401-4c744c989fa1 -->

**Abhängigkeiten:** Keine neue native Vorgänger-Task; exakten Build-/Revisionsstand vor Umsetzung prüfen.

Status: geplant; kein neuer Implementierungs-/Build-/Hardware-Nachweis. Quellcode-Audit 05./06.12.2026; Engine b1d639714f68d0d472e1cf8e9c56786522a390ef / Game 2abcee7e51987c221c7bb60c9b6f2874d54ce116. Consumer-Pin und Scope vor Umsetzung prüfen.

**SRV Consumer-Ergänzung · 06.12.2026:** SRV · Packet/Command/Snapshot Trace mit Schedule-/Actual Start/Finish, Match ID, CPU/RSS und Result Events korrelieren; Send-Versuch nicht als Delivery zählen.

**CORE Consumer-Ergänzung · 06.12.2026:** Gemeinsame Core Trace Correlation und bounded Export nutzen; NET packet/command/snapshot metrics nicht mit Core Job-Zeiten verwechseln.

**Weitere Teilschritte**

- [ ] SRV · Packet/Command/Snapshot Trace mit Schedule-/Actual Start/Finish, Match ID, CPU/RSS und Result Events korrelieren; Send-Versuch nicht als Delivery zählen. <!-- dd1d1b5c-f9ab-5fe5-bf90-a92f369c0b7b -->
- [ ] Gemeinsame Core Trace Correlation und bounded Export nutzen; NET packet/command/snapshot metrics nicht mit Core Job-Zeiten verwechseln. <!-- dd0b4b48-58e0-582a-9439-d1b3d281f9fb -->

`74e479b8-808c-5e69-8a06-564a1dc8e784` · `Novacore` · `networking` · `NET-00` · `aaa-plan`
<!-- Nexus 0680c900-71fe-5e98-b8b3-62b82a727e83 | 2026-12-05T23:25:06.380Z | 2026-12-06T11:26:50.395Z -->

<a name="eng-412261b0"></a>

## ENG · P0 | NET-01 · NET-P02a · Command Sequence, Target Tick und Deadline-Vertrag

**Offen** · Priorität `high` · Stufe 2 · [02 · NovaCore Engine · Roadmap & Architecture](../reference/Roadmap.md)

**Voraussetzungen**  [ENG · NET-P01 · Packet-/Command-/Snapshot-Trace und Network-Metriken etablieren](#eng-74e479b8)

**Direkte Folgeaufgaben**  [NEM · NET-P02b · Match Command Gaps und Pending-Queue-Recovery korrigieren](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/NET.md#nem-dbe38394) · [ENG · Message Delivery Classes und getrennte ACK-Ebenen schneiden](#eng-6dc80feb) · [ENG · Fractional Simulation Time und gemeinsame Presentation-/Command-Zeitreferenzen](#eng-f8cab6ad) · [ENG · NET-P07a · Generisches Reconciliation-/Replay-Framework begrenzen](#eng-259fd190)

**Bestand / Quellcode:** Protocol.hpp / SequenceBuffer.hpp; FacilityMatch.cpp: ack+1; MatchSimulation.cpp: leere Eingabe bei Lücke.

**Technische Umsetzung:** Generischen bounded Command Receive/Execution Buffer definieren. Packet receipt getrennt von Apply/Skip ACK, stable event sequence aus MOV. Eine autoritative Zeitschritt-Ausführung pro Tick; keine zusätzliche alte Simulation.

**Abnahme:**

- [ ] Sequenz und Serverzeit separat <!-- 586e1ad1-47c9-5340-be3d-45dbc0bf3f8d -->
- [ ] Duplikate und Reordering deterministisch <!-- dd82b040-5c00-538b-9b30-c9c4762e8bfa -->
- [ ] Deadline und Window prüfen <!-- 41f9c925-e2df-59b2-bda1-90b02b7cf3cd -->
- [ ] Apply/Skip-ACK und Recovery reason <!-- 9417b69a-2fa0-57ca-af79-f3582e1c2ed6 -->
- [ ] NET-T01–04 und Sequence-Grenzen <!-- 4972661f-0659-550a-aba8-7639a3d5038d -->

**Abhängigkeiten:** ENG · P0 | NET-00 · NET-P01 · Packet-/Command-/Snapshot-Trace und Network-Metriken etablieren

Status: geplant; kein neuer Implementierungs-/Build-/Hardware-Nachweis. Quellcode-Audit 05./06.12.2026; Engine b1d639714f68d0d472e1cf8e9c56786522a390ef / Game 2abcee7e51987c221c7bb60c9b6f2874d54ce116. Consumer-Pin und Scope vor Umsetzung prüfen.

**SRV Consumer-Ergänzung · 06.12.2026:** SRV · Command Target Tick und Deadline-Vertrag an gemeinsame Server Clock/Overload Policy anschließen; keine extra Gameplay-Ticks bei Backlog.

**Weitere Teilschritte**

- [ ] SRV · Command Target Tick und Deadline-Vertrag an gemeinsame Server Clock/Overload Policy anschließen; keine extra Gameplay-Ticks bei Backlog. <!-- 8aaf5df9-ea36-5f26-847c-065f93cb813a -->

`412261b0-c395-5b54-9191-96a7f103fe7f` · `Novacore` · `networking` · `NET-01` · `aaa-plan`
<!-- Nexus 97f5be40-05c7-58de-97a6-f32aee445861 | 2026-12-05T23:25:06.380Z | 2026-12-06T06:48:59.410Z -->

<a name="eng-6ee955f2"></a>

## ENG · P0 | NET-02 · Datagram-Socket Status, Payload Budget und begrenzte Receive-Batches härten

**Offen** · Priorität `high` · Stufe 2 · [02 · NovaCore Engine · Roadmap & Architecture](../reference/Roadmap.md)

**Voraussetzungen**  [ENG · NET-P01 · Packet-/Command-/Snapshot-Trace und Network-Metriken etablieren](#eng-74e479b8)

**Direkte Folgeaufgaben**  [ENG · Schmales Transport Interface mit Local/InMemory/Test Backends](#eng-168fbc87) · [ENG · Versionierte Codec-/Parser-Validierung und Paketgrenzen vereinheitlichen](#eng-02b6bcb8) · [ENG · SRV-P08d · Structured Server Logs, bounded Exporter und aggregierbare Metriken anbinden](SRV.md#eng-41304189)

**Bestand / Quellcode:** LocalDatagram.cpp: optional receive verschmilzt WouldBlock, temporären Fehler und Reject; send void, max 4096 B; Protocol 64 KiB und Match 1200 B.

**Technische Umsetzung:** Kompatiblen Result-Vertrag (Received/WouldBlock/Rejected/Transient/Fatal) und Send-Outcome definieren, bounded drain, Budget-Abgleich vor Ausgabe. Unveränderten IPv4-/Loopback-Pfad behalten.

**Abnahme:**

- [ ] Rejected stoppt nicht gesamte Poll-Phase <!-- 4d0ab116-875b-5887-8518-0f0a2960aaf4 -->
- [ ] WouldBlock beendet Poll <!-- e79a2c45-b219-5983-8b1e-8fd86571ca04 -->
- [ ] Sendeerfolg vs. Drop messbar <!-- ddad56c3-b5c6-5dba-ae96-254508ab21ff -->
- [ ] Boundary/oversize/temporäre Fehler Fixtures <!-- 4098f3d8-27cc-5176-bae5-35a5fa0e0d16 -->
- [ ] Kein unnötiger Heap im heißen Pfad ohne Messung <!-- 5bd781b9-5d94-5c0e-831a-c34f2ceb6b7e -->

**Abhängigkeiten:** ENG · P0 | NET-00 · NET-P01 · Packet-/Command-/Snapshot-Trace und Network-Metriken etablieren

Status: geplant; kein neuer Implementierungs-/Build-/Hardware-Nachweis. Quellcode-Audit 05./06.12.2026; Engine b1d639714f68d0d472e1cf8e9c56786522a390ef / Game 2abcee7e51987c221c7bb60c9b6f2874d54ce116. Consumer-Pin und Scope vor Umsetzung prüfen.

**SRV Consumer-Ergänzung · 06.12.2026:** SRV · Globales 128-Datagramm-Pulse-Budget um messbares per-Peer/Fairness- und Work-Budget ergänzen; Fehler-/Send-Status in Runtime Metrics.

**Weitere Teilschritte**

- [ ] SRV · Globales 128-Datagramm-Pulse-Budget um messbares per-Peer/Fairness- und Work-Budget ergänzen; Fehler-/Send-Status in Runtime Metrics. <!-- 701e973a-b459-5981-8ac8-25e384ca6c1b -->

`6ee955f2-3dae-5c76-8cfc-8486ccee2084` · `Novacore` · `networking` · `NET-02` · `aaa-plan`
<!-- Nexus 98d1df55-c6b6-5d66-9b0e-226cdfa83b76 | 2026-12-05T23:25:06.380Z | 2026-12-06T06:48:59.410Z -->

<a name="eng-168fbc87"></a>

## ENG · P0 | NET-02 · Schmales Transport Interface mit Local/InMemory/Test Backends

**Offen** · Priorität `high` · Stufe 3 · [02 · NovaCore Engine · Roadmap & Architecture](../reference/Roadmap.md)

**Voraussetzungen**  [ENG · Datagram-Socket Status, Payload Budget und begrenzte Receive-Batches härten](#eng-6ee955f2)

**Direkte Folgeaufgaben**  [ENG · NET-P05 · GameNetworkingSockets optional als Production-Kandidat evaluieren](#eng-26b6f83e) · [ENG · Message Delivery Classes und getrennte ACK-Ebenen schneiden](#eng-6dc80feb) · [ENG · NET-P04a · Monotone Network Clock und RTT/Jitter-Schätzung entwickeln](#eng-1b3ccc99) · [ENG · SRV-P02b · Generische Dedicated Runtime mit Simulation Delegate entwickeln](SRV.md#eng-ecf5761f)

**Bestand / Quellcode:** Client.cpp und Server.cpp sind Grundgerüste; tatsächliche Session in Nemisis FacilityMatch.

**Technische Umsetzung:** INetworkTransport über Open/Connect/Accept/Poll/Send/Stats/PayloadBudget; Transport kapselt Native IDs und Besitz. Legacy UDP plus InMemory und deterministischer Impairment Adapter. Kein doppeltes Reliability-System.

**Abnahme:**

- [ ] Bestehende Public APIs kompatibel <!-- 4c4a4067-c520-54fa-8db3-26cb2dd7cdf4 -->
- [ ] Headless und Windows/Linux-Testpfade <!-- c11b95fb-37d4-58a7-9dca-6d4513b24d02 -->
- [ ] Lifecycle/Send/Receive Contract Tests <!-- 0e585a92-d99d-5447-b813-eee165ecd82a -->
- [ ] bounded queues und klare Ownership <!-- 23610b61-e7ad-5591-bde3-9ffa66905ead -->
- [ ] Identische Testnachrichten je Backend <!-- 1f4b5859-f6b1-51f6-8b91-f1544682fb0b -->

**Abhängigkeiten:** ENG · P0 | NET-02 · Datagram-Socket Status, Payload Budget und begrenzte Receive-Batches härten

Status: geplant; kein neuer Implementierungs-/Build-/Hardware-Nachweis. Quellcode-Audit 05./06.12.2026; Engine b1d639714f68d0d472e1cf8e9c56786522a390ef / Game 2abcee7e51987c221c7bb60c9b6f2874d54ce116. Consumer-Pin und Scope vor Umsetzung prüfen.

`168fbc87-a396-569a-b78a-69f6c432460f` · `Novacore` · `networking` · `NET-02` · `aaa-plan`
<!-- Nexus 0607823d-81e0-5f7a-8f08-cfab84d2ecf1 | 2026-12-05T23:25:06.380Z | 2026-12-05T23:25:06.380Z -->

<a name="eng-26b6f83e"></a>

## ENG · P1 | NET-02 · NET-P05 · GameNetworkingSockets optional als Production-Kandidat evaluieren

**Offen** · Priorität `mid` · Stufe 4 · [02 · NovaCore Engine · Roadmap & Architecture](../reference/Roadmap.md)

**Voraussetzungen**  [ENG · Schmales Transport Interface mit Local/InMemory/Test Backends](#eng-168fbc87) · [NEM · NET-P01 · Historische 6v6-Baseline mit heutiger Revision wiederholen](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/NET.md#nem-801e51af)

**Direkte Folgeaufgaben**  [ENG · Geschützte Session-, Connection- und Epoch-Verträge integrieren](#eng-19ca9db9) · [ENG · Connection Quality, Send Pacing und adaptive Snapshot Budgets](#eng-c46aafb8) · [ENG · NET-P10c · Transport-/Replication-/History-Contract Acceptance](#eng-4214c5aa)

**Bestand / Quellcode:** Vorgeschlagene Library: ValveSoftware/GameNetworkingSockets; bestehender UDP bleibt Vergleich. QUIC nur Alternative, keine parallel implementierte Production-Library.

**Technische Umsetzung:** Pin/License/Build und Schutz-/Identity-Vertrag prüfen, optionalen privaten Adapter mit vorhandenen Match Consumer-Tests pilotieren; native Reliability, Lane/Pacing und Stats verwenden, Steam-Relay/Account nicht voraussetzen.

**Abnahme:**

- [ ] 1v1 und 6v6 identische Regeln <!-- fca45985-4881-5809-9197-eafbdb0ce4cd -->
- [ ] Transport-Latenz/Loss/CPU/Bytes und Build-Größe messen <!-- 2de07cce-7823-585f-8715-ae166fce6a82 -->
- [ ] Security-/Identity-Review <!-- 97d231e8-a486-5b36-b9d7-c5aaa571cd33 -->
- [ ] IPv6/DNS/Endpoint Lifecycle evaluieren <!-- ddbdc12d-b2af-5a15-b2b3-2a13c844509c -->
- [ ] Entscheidung mit Evidenz statt automatischer Adoption <!-- 2b9298af-3b51-5b5d-934e-5af9a91f2fc2 -->

**Abhängigkeiten:** ENG · P0 | NET-02 · Schmales Transport Interface mit Local/InMemory/Test Backends; NEM · P0 | NET-00 · NET-P01 · Historische 6v6-Baseline mit heutiger Revision wiederholen

Status: geplant; kein neuer Implementierungs-/Build-/Hardware-Nachweis. Quellcode-Audit 05./06.12.2026; Engine b1d639714f68d0d472e1cf8e9c56786522a390ef / Game 2abcee7e51987c221c7bb60c9b6f2874d54ce116. Consumer-Pin und Scope vor Umsetzung prüfen.

`26b6f83e-0a33-5ef9-9f7a-c6b869e7ed4e` · `Novacore` · `networking` · `NET-02` · `aaa-plan`
<!-- Nexus 0f3fb0e4-8599-50bf-ace5-e002cb901069 | 2026-12-05T23:25:06.380Z | 2026-12-05T23:25:06.380Z -->

<a name="eng-6dc80feb"></a>

## ENG · P0 | NET-03 · Message Delivery Classes und getrennte ACK-Ebenen schneiden

**Offen** · Priorität `high` · Stufe 4 · [02 · NovaCore Engine · Roadmap & Architecture](../reference/Roadmap.md)

**Voraussetzungen**  [ENG · Schmales Transport Interface mit Local/InMemory/Test Backends](#eng-168fbc87) · [ENG · NET-P02a · Command Sequence, Target Tick und Deadline-Vertrag](#eng-412261b0)

**Direkte Folgeaufgaben**  [ENG · Geschützte Session-, Connection- und Epoch-Verträge integrieren](#eng-19ca9db9) · [NEM · Autoritative Gameplay Event IDs und Prediction-/Feedback-Dedup integrieren](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/NET.md#nem-281b54ec) · [ENG · Network Entity-/Component-Registry und versionierte Owner-/Remote-Schemas](#eng-eeca9008) · [ENG · Connection Quality, Send Pacing und adaptive Snapshot Budgets](#eng-c46aafb8) · [NEM · SRV-P04c · Playing Disconnect und Reconnect als Match-Policy integrieren](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/SRV.md#nem-8c137f18) · [NEM · SRV-P03c · Immutable Match Result und terminale Zustandszustellung definieren](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/SRV.md#nem-fc773f4e) · [NEM · AUD-P09e · Remote Audio Events in vorhandene NET-/GPL-Presentation-Verträge integrieren](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/AUD.md#nem-435c104c) · [NEM · AUD-P09g · Separaten optionalen Voice-Chat-Medienpfad evaluieren](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/AUD.md#nem-0a70d43d)

**Bestand / Quellcode:** Protocol.cpp hat 32-bit ACK-Maske, 1024 Sent Slots und Reliable-Flag, aber keinen vollständigen Retry-/Payload-Scheduler.

**Technische Umsetzung:** Transport ACK, message application, command apply/skip und reconstructed baseline separat. Sequenced Input, latest-useful Snapshot, zuverlässiger Lifecycle und Gameplay Events; native Backend-Reliability statt doppelter Retry-Queue.

**Abnahme:**

- [ ] Wrap und Session Window <!-- 6dfe22d6-d55d-5214-9d52-eea8f111076f -->
- [ ] Loss/Reorder/Dup pro Channel <!-- d3a98325-6cdb-57b3-9df5-862d65b80f33 -->
- [ ] Kein HOL durch veraltete Snapshot-Nachricht <!-- f5837a01-84a4-5901-8495-d471a31834d7 -->
- [ ] Delivery Errors sichtbar <!-- 76c6dd0e-f40a-597f-af04-5fd28775fd53 -->
- [ ] Backend/legacy Verträge dokumentieren <!-- f08a710f-a195-5711-9655-28d81ec5b437 -->

**Abhängigkeiten:** ENG · P0 | NET-02 · Schmales Transport Interface mit Local/InMemory/Test Backends; ENG · P0 | NET-01 · NET-P02a · Command Sequence, Target Tick und Deadline-Vertrag

Status: geplant; kein neuer Implementierungs-/Build-/Hardware-Nachweis. Quellcode-Audit 05./06.12.2026; Engine b1d639714f68d0d472e1cf8e9c56786522a390ef / Game 2abcee7e51987c221c7bb60c9b6f2874d54ce116. Consumer-Pin und Scope vor Umsetzung prüfen.

**AUD-Integration (06.12.2026; offen):** Semantische Audio Events und optionale Voice Media Delivery getrennt budgetieren; keine PCM-Replication für normale Cues.
Kanonische Audio-Consumer: NEM · P1 | AUD-10 · AUD-P09e · Remote Audio Events in vorhandene NET-/GPL-Presentation-Verträge integrieren (Task 435c104c-b94a-5bf0-ad63-a0953f1af46d), NEM · P2 | AUD-10 · AUD-P09g · Separaten optionalen Voice-Chat-Medienpfad evaluieren (Task 0a70d43d-b05a-558f-b3a1-c810b9ff9755). Bestehende fachliche Ownership und Status unverändert; dies ist keine zusätzliche harte Voraussetzung für frühere Teilabnahmen.

**Weitere Teilschritte**

- [ ] AUD-Integration: Semantische Audio Events und optionale Voice Media Delivery getrennt budgetieren; keine PCM-Replication für normale Cues. <!-- 52d194fe-028a-5ae6-a67f-4605e3c4ef8d -->

`6dc80feb-5cad-5a7a-a44d-890a7939ef30` · `Novacore` · `networking` · `NET-03` · `aaa-plan`
<!-- Nexus 7776386c-5d0d-5223-a171-ea6f0448affe | 2026-12-05T23:25:06.380Z | 2026-12-06T16:09:41.713Z -->

<a name="eng-19ca9db9"></a>

## ENG · P1 | NET-03 · Geschützte Session-, Connection- und Epoch-Verträge integrieren

**Offen** · Priorität `mid` · Stufe 5 · [02 · NovaCore Engine · Roadmap & Architecture](../reference/Roadmap.md)

**Voraussetzungen**  [ENG · NET-P05 · GameNetworkingSockets optional als Production-Kandidat evaluieren](#eng-26b6f83e) · [ENG · Message Delivery Classes und getrennte ACK-Ebenen schneiden](#eng-6dc80feb)

**Direkte Folgeaufgaben**  [ENG · NET-P10c · Transport-/Replication-/History-Contract Acceptance](#eng-4214c5aa) · [NEM · SRV-P04b · Match Roster, Slot Reservation und Team-Zuordnung validieren](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/SRV.md#nem-7fc66a8b) · [NEM · SRV-P04c · Playing Disconnect und Reconnect als Match-Policy integrieren](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/SRV.md#nem-8c137f18) · [NEM · SRV-P04e · Runtime-Failure-Klassifikation und begrenzte Management-Hooks integrieren](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/SRV.md#nem-9edfc2fb) · [NEM · AUD-P09g · Separaten optionalen Voice-Chat-Medienpfad evaluieren](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/AUD.md#nem-0a70d43d)

**Bestand / Quellcode:** FacilityMatch Challenge/Token ist Endpoint-gebunden, FNV Checksum nicht kryptografisch; kein nachgewiesener geschützter Transport.

**Technische Umsetzung:** Etablierte Security/Transport Library für Authentizität und Integrität, geprüfte Peer Identity. Connection State Machine getrennt von Match Rules. Bounded Admission und Ressourcen, Session-/Round-Epoch, Replay-Protection, kontrollierte Fehler. Keine eigene Kryptografie.

**Abnahme:**

- [ ] Security Review und Tests vor Internet-Freigabe <!-- 8b3323f2-87a9-533d-abc5-8fefe4926c1d -->
- [ ] alte Epoch-Nachrichten abweisen <!-- 823d1cd3-9980-57c2-afa5-2f37eba9f358 -->
- [ ] Timeout/Close und Recovering unterscheidbar <!-- 714334f0-5e7d-5853-90c5-22ae6f022627 -->
- [ ] begrenzte Nachrichten-/Verbindungsbudgets <!-- 140dc201-5be7-5f5c-9c6c-0ddbbec83e15 -->
- [ ] Reconnect-Schnittstelle für Bereich 06, keine Account-/Matchmaking-Zusage <!-- 661490d0-a963-520b-9c80-101e5439e6c3 -->

**Abhängigkeiten:** ENG · P1 | NET-02 · NET-P05 · GameNetworkingSockets optional als Production-Kandidat evaluieren; ENG · P0 | NET-03 · Message Delivery Classes und getrennte ACK-Ebenen schneiden

Status: geplant; kein neuer Implementierungs-/Build-/Hardware-Nachweis. Quellcode-Audit 05./06.12.2026; Engine b1d639714f68d0d472e1cf8e9c56786522a390ef / Game 2abcee7e51987c221c7bb60c9b6f2874d54ce116. Consumer-Pin und Scope vor Umsetzung prüfen.

**SRV Consumer-Ergänzung · 06.12.2026:** SRV · Geschützte Session/Epoch/Heartbeat/Reservation als Basis für Match-Roster und Reconnect; keine Account-/Fleet-Implementierung im Transport.

**AUD-Integration (06.12.2026; offen):** Voice Chat nur nach separater Privacy-/Team-/Capture-Freigabe in geschützte Session-Verträge integrieren.
Kanonische Audio-Consumer: NEM · P2 | AUD-10 · AUD-P09g · Separaten optionalen Voice-Chat-Medienpfad evaluieren (Task 0a70d43d-b05a-558f-b3a1-c810b9ff9755). Bestehende fachliche Ownership und Status unverändert; dies ist keine zusätzliche harte Voraussetzung für frühere Teilabnahmen.

**Weitere Teilschritte**

- [ ] SRV · Geschützte Session/Epoch/Heartbeat/Reservation als Basis für Match-Roster und Reconnect; keine Account-/Fleet-Implementierung im Transport. <!-- 9caa4166-631a-5d6f-8bf4-4e00c7860707 -->
- [ ] AUD-Integration: Voice Chat nur nach separater Privacy-/Team-/Capture-Freigabe in geschützte Session-Verträge integrieren. <!-- bc8d27ab-9e42-5913-9e7b-ac0ecd6da3c5 -->

`19ca9db9-d409-5fad-bf86-108489893ece` · `Novacore` · `networking` · `NET-03` · `aaa-plan`
<!-- Nexus 082d42b1-8144-57ce-8c54-e16e0e1436db | 2026-12-05T23:25:06.380Z | 2026-12-06T16:09:41.713Z -->

<a name="eng-02b6bcb8"></a>

## ENG · P0 | NET-03 · Versionierte Codec-/Parser-Validierung und Paketgrenzen vereinheitlichen

**Offen** · Priorität `high` · Stufe 3 · [02 · NovaCore Engine · Roadmap & Architecture](../reference/Roadmap.md)

**Voraussetzungen**  [ENG · Datagram-Socket Status, Payload Budget und begrenzte Receive-Batches härten](#eng-6ee955f2) · [ENG · NET-P01 · Packet-/Command-/Snapshot-Trace und Network-Metriken etablieren](#eng-74e479b8)

**Direkte Folgeaufgaben**  [NEM · Match Compatibility Manifest und Ready-/Lifecycle-Integration](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/NET.md#nem-5f802b07) · [ENG · Network Entity-/Component-Registry und versionierte Owner-/Remote-Schemas](#eng-eeca9008) · [ENG · NET-P08a · Acknowledged Baseline Lifecycle und Keyframe Recovery](#eng-bbc1c849) · [ENG · NET-P08b · Field-level Deltas, Packetization und bounded Snapshot Buffers](#eng-1060967d) · [ENG · Bit Reader/Writer, Varints und kanonische Quantisierungs-API](#eng-1a70a73e)

**Bestand / Quellcode:** BitStream.cpp: byteorientiert, finish() kopiert; Protocol.cpp und SnapshotReplication.cpp; MatchCodec trennt eigene Versionen.

**Technische Umsetzung:** Explizite Schemaversionen, bounded Writer/Reader, Span-basierte Reads, kumulierte Bytebudgets vor Allokationen und Veröffentlichung, Fehlerklassen. Vorhandene Little-Endian- und Checksum-Fixtures erhalten.

**Abnahme:**

- [ ] Malformed/truncated/trailing/unknown versions <!-- cb8415de-4cf0-5dc3-9d17-41e0fbbf8c82 -->
- [ ] Counts/Ranges/Finiteness und Gesamtbytes prüfen <!-- b03cb993-fa9f-5bf4-8226-a7551aa92897 -->
- [ ] Version-/Generation-/Epoch-Parität <!-- 1aee7670-5847-5447-8d17-affbd266163e -->
- [ ] Encode- und Decode-Limits gleich <!-- fe24633a-0688-59fb-bcda-4be116539b3e -->
- [ ] Fuzz/Sanitizer und Worst-Case MTU <!-- 18a8b10e-a4f5-5a04-b986-8e9a2846b0d8 -->

**Abhängigkeiten:** ENG · P0 | NET-02 · Datagram-Socket Status, Payload Budget und begrenzte Receive-Batches härten; ENG · P0 | NET-00 · NET-P01 · Packet-/Command-/Snapshot-Trace und Network-Metriken etablieren

Status: geplant; kein neuer Implementierungs-/Build-/Hardware-Nachweis. Quellcode-Audit 05./06.12.2026; Engine b1d639714f68d0d472e1cf8e9c56786522a390ef / Game 2abcee7e51987c221c7bb60c9b6f2874d54ce116. Consumer-Pin und Scope vor Umsetzung prüfen.

`02b6bcb8-e2ea-5030-b354-8cb9f9f9fbda` · `Novacore` · `networking` · `NET-03` · `aaa-plan`
<!-- Nexus b29b2ab8-495f-51a5-b111-e16d5f42e2e3 | 2026-12-05T23:25:06.380Z | 2026-12-05T23:25:06.380Z -->

<a name="eng-1b3ccc99"></a>

## ENG · P0 | NET-04 · NET-P04a · Monotone Network Clock und RTT/Jitter-Schätzung entwickeln

**Offen** · Priorität `high` · Stufe 4 · [02 · NovaCore Engine · Roadmap & Architecture](../reference/Roadmap.md)

**Voraussetzungen**  [ENG · NET-P01 · Packet-/Command-/Snapshot-Trace und Network-Metriken etablieren](#eng-74e479b8) · [ENG · Schmales Transport Interface mit Local/InMemory/Test Backends](#eng-168fbc87)

**Direkte Folgeaufgaben**  [ENG · Fractional Simulation Time und gemeinsame Presentation-/Command-Zeitreferenzen](#eng-f8cab6ad) · [ENG · Connection Quality, Send Pacing und adaptive Snapshot Budgets](#eng-c46aafb8)

**Bestand / Quellcode:** FacilityMatchClient.cpp: observedTick aus Playback, frame.tick; keine gemeinsame Clock-Domain-Schätzung.

**Technische Umsetzung:** Clock estimator mit Server-Tick, Send/Receive-Timestamps, RTT-Variation, Drift und Unsicherheit. RTT/2 nur symmetrische Näherung. Keine Client-Wallclock als Authority.

**Abnahme:**

- [ ] Seeded Clock/Drift Fixtures <!-- d04a9467-746d-540e-9930-96ad8b8d9805 -->
- [ ] asymmetrische Verzögerung <!-- 4cefa995-78f7-539b-9e8d-732aa9c69c49 -->
- [ ] RTT/Jitter getrennt von Relay-Hold <!-- f10d6c28-8074-57e7-9da8-60d7550b65db -->
- [ ] monotone Timeline mit Epoch-Reset <!-- a076b0ce-0e8e-5eb4-9d9f-300cb337d900 -->
- [ ] Confidence und invalid samples protokollieren <!-- d6f66cf4-5fdb-5e13-86ef-fa108005b169 -->

**Abhängigkeiten:** ENG · P0 | NET-00 · NET-P01 · Packet-/Command-/Snapshot-Trace und Network-Metriken etablieren; ENG · P0 | NET-02 · Schmales Transport Interface mit Local/InMemory/Test Backends

Status: geplant; kein neuer Implementierungs-/Build-/Hardware-Nachweis. Quellcode-Audit 05./06.12.2026; Engine b1d639714f68d0d472e1cf8e9c56786522a390ef / Game 2abcee7e51987c221c7bb60c9b6f2874d54ce116. Consumer-Pin und Scope vor Umsetzung prüfen.

`1b3ccc99-372b-5776-89ec-6f5e4cbf9dc5` · `Novacore` · `networking` · `NET-04` · `aaa-plan`
<!-- Nexus 60204bcd-b067-5314-8032-0c9c53674868 | 2026-12-05T23:25:06.380Z | 2026-12-05T23:25:06.380Z -->

<a name="eng-f8cab6ad"></a>

## ENG · P0 | NET-04 · Fractional Simulation Time und gemeinsame Presentation-/Command-Zeitreferenzen

**Offen** · Priorität `high` · Stufe 5 · [02 · NovaCore Engine · Roadmap & Architecture](../reference/Roadmap.md)

**Voraussetzungen**  [ENG · NET-P04a · Monotone Network Clock und RTT/Jitter-Schätzung entwickeln](#eng-1b3ccc99) · [ENG · NET-P02a · Command Sequence, Target Tick und Deadline-Vertrag](#eng-412261b0) · [ENG · MOV-P02a · Timestamped Input Event Queue, Device IDs und Clock Mapping entwickeln](MOV.md#eng-068eeb14)

**Direkte Folgeaufgaben**  [ENG · NET-P07a · Generisches Reconciliation-/Replay-Framework begrenzen](#eng-259fd190) · [ENG · NET-P06a · Mehrsample-Playback, Jitter Buffer und bounded Extrapolation](#eng-016527ce) · [NEM · NET-P04b · Serverseitig validierte Rewind-Time- und Fairness-Policy](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/NET.md#nem-240b4e32) · [ENG · Fractional History Sampling und read-only Query Context integrieren](#eng-da76090b) · [ENG · SRV-P07a · Gemeinsames Simulation Timing Profile mit Sekunden-zu-Ticks-Vertrag](SRV.md#eng-6579f5ae) · [NEM · ANM-P09b · ANM Consumer der gemeinsamen NET Presentation Timeline implementieren](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/ANM.md#nem-64f89cf9) · [ENG · AUD-P04b · Sample Clock und blockgenaues Audio Scheduling entwickeln](AUD.md#eng-6f69b357) · [NEM · AUD-P09e · Remote Audio Events in vorhandene NET-/GPL-Presentation-Verträge integrieren](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/AUD.md#nem-435c104c)

**Bestand / Quellcode:** Engine InterpolationBuffer::sampleFractional vorhanden, RemoteMatchPlayback::observedTick rundet cursor.

**Technische Umsetzung:** SimulationTime tick + fraction, eindeutig getrennte Input-, Target-, Execution-, Snapshot-, Presentation- und Query-Zeitdomänen. Validierte Abbildung und gemeinsame Sampling-Metadaten.

**Abnahme:**

- [ ] Fractional Samples und Diskontinuitäten <!-- 83a6d8e7-a20c-5bbc-b33d-6a72c5f14656 -->
- [ ] Clock Mapping Grenzen und Reset <!-- 616c26ca-8937-5c38-9508-3527ff004395 -->
- [ ] Keine Vermischung von packet/command/serverTick <!-- 8dd93ef7-6af3-52be-a957-6ab714e25127 -->
- [ ] sample time und age tracebar <!-- 582e1a95-6e46-5ac4-b533-1cdd696546c6 -->
- [ ] NET-T10/T12 <!-- c2ec3c00-88ab-5f77-8995-042ec66bc940 -->

**Abhängigkeiten:** ENG · P0 | NET-04 · NET-P04a · Monotone Network Clock und RTT/Jitter-Schätzung entwickeln; ENG · P0 | NET-01 · NET-P02a · Command Sequence, Target Tick und Deadline-Vertrag; ENG · P0 | MOV-07 · MOV-P02a · Timestamped Input Event Queue, Device IDs und Clock Mapping entwickeln

Status: geplant; kein neuer Implementierungs-/Build-/Hardware-Nachweis. Quellcode-Audit 05./06.12.2026; Engine b1d639714f68d0d472e1cf8e9c56786522a390ef / Game 2abcee7e51987c221c7bb60c9b6f2874d54ce116. Consumer-Pin und Scope vor Umsetzung prüfen.

**AUD-Integration (06.12.2026; offen):** Remote Presentation Time an Audio Sample Clock abbilden; keine zweite autoritative Clock.
Kanonische Audio-Consumer: ENG · P0 | AUD-03 · AUD-P04b · Sample Clock und blockgenaues Audio Scheduling entwickeln (Task 6f69b357-a3a5-5871-8781-32c17a8dcdd6), NEM · P1 | AUD-10 · AUD-P09e · Remote Audio Events in vorhandene NET-/GPL-Presentation-Verträge integrieren (Task 435c104c-b94a-5bf0-ad63-a0953f1af46d). Bestehende fachliche Ownership und Status unverändert; dies ist keine zusätzliche harte Voraussetzung für frühere Teilabnahmen.

**Weitere Teilschritte**

- [ ] AUD-Integration: Remote Presentation Time an Audio Sample Clock abbilden; keine zweite autoritative Clock. <!-- af477bba-ef8e-5f51-9812-551da4ecde0a -->

`f8cab6ad-7fda-56a7-aa9f-743c220cefba` · `Novacore` · `networking` · `NET-04` · `aaa-plan`
<!-- Nexus 99da31fa-bc6b-5673-bc0c-289ba6c3eca3 | 2026-12-05T23:25:06.380Z | 2026-12-06T16:09:41.713Z -->

<a name="eng-259fd190"></a>

## ENG · P0 | NET-05 · NET-P07a · Generisches Reconciliation-/Replay-Framework begrenzen

**Offen** · Priorität `high` · Stufe 20 · [02 · NovaCore Engine · Roadmap & Architecture](../reference/Roadmap.md)

**Voraussetzungen**  [ENG · NET-P02a · Command Sequence, Target Tick und Deadline-Vertrag](#eng-412261b0) · [ENG · Fractional Simulation Time und gemeinsame Presentation-/Command-Zeitreferenzen](#eng-f8cab6ad) · [NEM · Kanonischen Movement State und vollständige Prediction Serialization migrieren](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/MOV.md#nem-9b0d04d7) · [ENG · Canonical Physics State, deterministische Hashes und historische Query-Snapshots](PHY.md#eng-146543f4)

**Direkte Folgeaufgaben**  [NEM · NET-P07b · Match Prediction auf gemeinsame Replay-/ACK-Verträge migrieren](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/NET.md#nem-5043cff8) · [ENG · NET-P10c · Transport-/Replication-/History-Contract Acceptance](#eng-4214c5aa) · [ENG · SRV-P09b · Autoritativen Headless Replay Runner und Checkpoint-Contract entwickeln](SRV.md#eng-4d679af2)

**Bestand / Quellcode:** PredictionHistory.hpp: 256 Samples; FacilityMatchClient übernimmt newest authority und replayt pending, zwei getrennte Pfade.

**Technische Umsetzung:** Generisches Framework auf MOV canonical state und PHY immutable state aufbauen. Replay Work Budget, Hard Resync und Fehlerklassen; Prediction muss keine allgemeine Rigid-Body-Welt zurückspulen.

**Abnahme:**

- [ ] Position/Velocity/Support/Stance/Ability/View/Life getrennt vergleichen <!-- 087b8aeb-78e4-5a29-a3d8-8c7315fe5374 -->
- [ ] Replay count und Zeit messen <!-- d396d884-f994-5515-914a-94cef819bb5d -->
- [ ] History fehlt → kontrollierter Resync <!-- 639fd86a-fdf5-5a6d-8524-e531776e4798 -->
- [ ] Cross-platform und same-build parity <!-- 9fc9b311-0cf3-53a7-97fe-224a4f49a43f -->
- [ ] Keine doppelten State-Mutationen <!-- f3977f9f-ee8f-5bc3-bbfe-ee5dcd8668cc -->

**Abhängigkeiten:** ENG · P0 | NET-01 · NET-P02a · Command Sequence, Target Tick und Deadline-Vertrag; ENG · P0 | NET-04 · Fractional Simulation Time und gemeinsame Presentation-/Command-Zeitreferenzen; NEM · P0 | MOV-09 · Kanonischen Movement State und vollständige Prediction Serialization migrieren; ENG · P0 | PHY-09 · Canonical Physics State, deterministische Hashes und historische Query-Snapshots

Status: geplant; kein neuer Implementierungs-/Build-/Hardware-Nachweis. Quellcode-Audit 05./06.12.2026; Engine b1d639714f68d0d472e1cf8e9c56786522a390ef / Game 2abcee7e51987c221c7bb60c9b6f2874d54ce116. Consumer-Pin und Scope vor Umsetzung prüfen.

`259fd190-88ff-5545-9312-57dfb9e1443f` · `Novacore` · `networking` · `NET-05` · `aaa-plan`
<!-- Nexus dae2f907-5085-5f05-8177-52452a6e0932 | 2026-12-05T23:25:06.380Z | 2026-12-05T23:25:06.380Z -->

<a name="eng-016527ce"></a>

## ENG · P1 | NET-06 · NET-P06a · Mehrsample-Playback, Jitter Buffer und bounded Extrapolation

**Offen** · Priorität `mid` · Stufe 6 · [02 · NovaCore Engine · Roadmap & Architecture](../reference/Roadmap.md)

**Voraussetzungen**  [ENG · Fractional Simulation Time und gemeinsame Presentation-/Command-Zeitreferenzen](#eng-f8cab6ad) · [ENG · NET-P01 · Packet-/Command-/Snapshot-Trace und Network-Metriken etablieren](#eng-74e479b8)

**Direkte Folgeaufgaben**  [NEM · NET-P06b · Remote Root, Animation und Equipment auf eine Timeline bringen](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/NET.md#nem-1a21371b) · [ENG · ANM-P08c · Animation LOD und budgetierten Actor-Scheduler definieren](ANM.md#eng-7a32ba31) · [NEM · ANM-P09b · ANM Consumer der gemeinsamen NET Presentation Timeline implementieren](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/ANM.md#nem-64f89cf9)

**Bestand / Quellcode:** InterpolationBuffer.hpp bietet fractional sample; SnapshotInterpolation.cpp und RemoteMatchPlayback halten unterschiedliche Pfade.

**Technische Umsetzung:** Vorhandenen Engine Buffer verwenden, begrenzte ältere gültige Samples, Adaptive Delay nach arrival/underrun, Staleness-/Extrapolation-Regeln und diskontinuierliche Lifecycle-Ereignisse.

**Abnahme:**

- [ ] Keine Interpolation über Life/Teleport/Epoch <!-- ee7b08e9-49ea-56e6-a275-0e1355c7589e -->
- [ ] variable arrival und missing snapshots <!-- f29b17e7-57c2-510f-aed1-b509800ff754 -->
- [ ] Underrun/age metrics <!-- 8c880ca4-5e30-566a-a075-9c08e31af57d -->
- [ ] Clock-basierter Cursor <!-- 1c7ea7ed-df52-5e5b-ade1-42834059f161 -->
- [ ] 30–240 FPS und Jitter-Tests <!-- 67f9a1c5-0233-5403-b19b-7d28b3463e5c -->

**Abhängigkeiten:** ENG · P0 | NET-04 · Fractional Simulation Time und gemeinsame Presentation-/Command-Zeitreferenzen; ENG · P0 | NET-00 · NET-P01 · Packet-/Command-/Snapshot-Trace und Network-Metriken etablieren

Status: geplant; kein neuer Implementierungs-/Build-/Hardware-Nachweis. Quellcode-Audit 05./06.12.2026; Engine b1d639714f68d0d472e1cf8e9c56786522a390ef / Game 2abcee7e51987c221c7bb60c9b6f2874d54ce116. Consumer-Pin und Scope vor Umsetzung prüfen.

`016527ce-b514-5667-b195-b1c072b4531e` · `Novacore` · `networking` · `NET-06` · `aaa-plan`
<!-- Nexus 6831b710-e67b-5700-a7f6-d01e994745ff | 2026-12-05T23:25:06.380Z | 2026-12-05T23:25:06.380Z -->

<a name="eng-eeca9008"></a>

## ENG · P1 | NET-07 · Network Entity-/Component-Registry und versionierte Owner-/Remote-Schemas

**Offen** · Priorität `mid` · Stufe 7 · [02 · NovaCore Engine · Roadmap & Architecture](../reference/Roadmap.md)

**Voraussetzungen**  [ENG · Versionierte Codec-/Parser-Validierung und Paketgrenzen vereinheitlichen](#eng-02b6bcb8) · [ENG · Message Delivery Classes und getrennte ACK-Ebenen schneiden](#eng-6dc80feb) · [ENG · CORE-P09a · Stabile Component Schema IDs und Property Reflection Registry entwickeln](CORE.md#eng-52df5ff5)

**Direkte Folgeaufgaben**  [ENG · NET-P08a · Acknowledged Baseline Lifecycle und Keyframe Recovery](#eng-bbc1c849) · [ENG · Replication Relevance, Priority Aging und Interest Management pilotieren](#eng-7fb921dd) · [ENG · SRV-P08b · Single-writer Server Job- und Snapshot-Publish-Vertrag evaluieren](SRV.md#eng-fede2200) · [ENG · GPL-P09b · Gameplay Component Schemas auf gemeinsamer NET Registry definieren](GPL.md#eng-af20ce34) · [NEM · AUD-P09e · Remote Audio Events in vorhandene NET-/GPL-Presentation-Verträge integrieren](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/AUD.md#nem-435c104c)

**Bestand / Quellcode:** SnapshotReplication.hpp: NetworkEntityId, generation, components, revision. Keine allgemeine automatische ECS-Replikation vorgesehen.

**Technische Umsetzung:** Explizite Allowlist replizierter Komponenten, generation-aware Spawn/Despawn, Owner Prediction vs. Remote Presentation vs. Global/Lifecycle. Stabile numerische IDs und Schema-Versionen.

**Abnahme:**

- [ ] Entity-ID reuse ohne alte Generation <!-- 67ec6fe8-8f1d-5ca6-9e15-a373f3c620a8 -->
- [ ] Schema Validation <!-- ee92cbf5-c72f-5bc8-b5f9-4d9e628fe331 -->
- [ ] Component removal/recreation <!-- de2dd500-7d9c-50e8-940c-0423f3e429b4 -->
- [ ] ECS-/Gameplay-Ownership <!-- e0aacb65-d98f-52e6-ad1d-e8429c14769e -->
- [ ] Consumer mit bestehenden Match-States <!-- b23208ba-7f53-545f-972f-28654f73e8a1 -->

**Abhängigkeiten:** ENG · P0 | NET-03 · Versionierte Codec-/Parser-Validierung und Paketgrenzen vereinheitlichen; ENG · P0 | NET-03 · Message Delivery Classes und getrennte ACK-Ebenen schneiden

Status: geplant; kein neuer Implementierungs-/Build-/Hardware-Nachweis. Quellcode-Audit 05./06.12.2026; Engine b1d639714f68d0d472e1cf8e9c56786522a390ef / Game 2abcee7e51987c221c7bb60c9b6f2874d54ce116. Consumer-Pin und Scope vor Umsetzung prüfen.

**GPL-Consumer-Vertrag (06.12.2026, geplant):** GPL Component Schemas klassifizieren Authority, Owner/Remote, Prediction/History und bounded counts.

**CORE Consumer-Ergänzung · 06.12.2026:** Stabile CORE ComponentTypeId/FieldId und versionierte Schema Registry referenzieren; Network ID und explizite owner/remote Wire Schemas bleiben NET. Keine automatische Reflection-Replication.

**AUD-Integration (06.12.2026; offen):** Semantische Remote Audio Schema-Felder mit Source/Life und Event-Time typisieren; unnötige Positionsdaten vermeiden.
Kanonische Audio-Consumer: NEM · P1 | AUD-10 · AUD-P09e · Remote Audio Events in vorhandene NET-/GPL-Presentation-Verträge integrieren (Task 435c104c-b94a-5bf0-ad63-a0953f1af46d). Bestehende fachliche Ownership und Status unverändert; dies ist keine zusätzliche harte Voraussetzung für frühere Teilabnahmen.

**Weitere Teilschritte**

- [ ] GPL Component Schemas klassifizieren Authority, Owner/Remote, Prediction/History und bounded counts. <!-- 9bcfee98-8193-5b35-afc9-98ce6caebe0e -->
- [ ] Stabile CORE ComponentTypeId/FieldId und versionierte Schema Registry referenzieren; Network ID und explizite owner/remote Wire Schemas bleiben NET. Keine automatische Reflection-Replication. <!-- f06e1eb1-3d78-5bd1-abb1-b6cc8a728fa2 -->
- [ ] AUD-Integration: Semantische Remote Audio Schema-Felder mit Source/Life und Event-Time typisieren; unnötige Positionsdaten vermeiden. <!-- 90611bb8-0d23-5786-b06e-b1c27076438a -->

`eeca9008-80f4-57ed-9d87-a66162a1fb2f` · `Novacore` · `networking` · `NET-07` · `aaa-plan`
<!-- Nexus e6f70ed4-33e5-5cb0-b2d1-66e789c0e8a9 | 2026-12-05T23:25:06.380Z | 2026-12-06T16:09:41.713Z -->

<a name="eng-bbc1c849"></a>

## ENG · P1 | NET-07 · NET-P08a · Acknowledged Baseline Lifecycle und Keyframe Recovery

**Offen** · Priorität `mid` · Stufe 8 · [02 · NovaCore Engine · Roadmap & Architecture](../reference/Roadmap.md)

**Voraussetzungen**  [ENG · Network Entity-/Component-Registry und versionierte Owner-/Remote-Schemas](#eng-eeca9008) · [ENG · Versionierte Codec-/Parser-Validierung und Paketgrenzen vereinheitlichen](#eng-02b6bcb8)

**Direkte Folgeaufgaben**  [ENG · NET-P08b · Field-level Deltas, Packetization und bounded Snapshot Buffers](#eng-1060967d)

**Bestand / Quellcode:** SnapshotBaselineStore standard 32 vollständige Snapshots; build/applySnapshotDelta vorhandene primitive; Match sendet vollständige Zustände.

**Technische Umsetzung:** Baseline ACK erst nach vollständiger Rekonstruktion; per-client metadata; keyframe recovery, bounded byte budgets, immutable shared states; Wrap innerhalb gültiger Session.

**Abnahme:**

- [ ] Loss einer Baseline führt nicht zu dauerhafter Divergenz <!-- ec3ae69c-92d7-586a-9812-1e81c0fb76ac -->
- [ ] falsche Baseline abweisen <!-- 9ce5838c-1d35-5508-ba95-6315500a0bfc -->
- [ ] Bounded memory/age/capacity <!-- 7f1c866d-7fd4-597e-beaf-7f8f3db0cc79 -->
- [ ] reliable lifecycle getrennt <!-- 88115bae-0fea-5a9c-a192-348c92b1652c -->
- [ ] NET-T06–08 <!-- 1e5c7965-3e7c-51da-a52c-0c2e566bec4b -->

**Abhängigkeiten:** ENG · P1 | NET-07 · Network Entity-/Component-Registry und versionierte Owner-/Remote-Schemas; ENG · P0 | NET-03 · Versionierte Codec-/Parser-Validierung und Paketgrenzen vereinheitlichen

Status: geplant; kein neuer Implementierungs-/Build-/Hardware-Nachweis. Quellcode-Audit 05./06.12.2026; Engine b1d639714f68d0d472e1cf8e9c56786522a390ef / Game 2abcee7e51987c221c7bb60c9b6f2874d54ce116. Consumer-Pin und Scope vor Umsetzung prüfen.

`bbc1c849-1a15-5e25-a85c-bd2caa635369` · `Novacore` · `networking` · `NET-07` · `aaa-plan`
<!-- Nexus 3bc22252-7332-5a8c-85a9-8f707f7af3d4 | 2026-12-05T23:25:06.380Z | 2026-12-05T23:25:06.380Z -->

<a name="eng-1060967d"></a>

## ENG · P1 | NET-07 · NET-P08b · Field-level Deltas, Packetization und bounded Snapshot Buffers

**Offen** · Priorität `mid` · Stufe 9 · [02 · NovaCore Engine · Roadmap & Architecture](../reference/Roadmap.md)

**Voraussetzungen**  [ENG · NET-P08a · Acknowledged Baseline Lifecycle und Keyframe Recovery](#eng-bbc1c849) · [ENG · Versionierte Codec-/Parser-Validierung und Paketgrenzen vereinheitlichen](#eng-02b6bcb8)

**Direkte Folgeaufgaben**  [NEM · NET-P08c · Nemisis Match-Snapshots auf generische Replication migrieren](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/NET.md#nem-8c24caf5) · [ENG · Replication Relevance, Priority Aging und Interest Management pilotieren](#eng-7fb921dd) · [ENG · NET-P10c · Transport-/Replication-/History-Contract Acceptance](#eng-4214c5aa) · [ENG · SRV-P08a · Server Memory Scope, Allocator-Budgets und High-Water Telemetrie definieren](SRV.md#eng-612691ea) · [ENG · SRV-P08b · Single-writer Server Job- und Snapshot-Publish-Vertrag evaluieren](SRV.md#eng-fede2200)

**Bestand / Quellcode:** SnapshotReplication.cpp: full component payload, canonical copies; Gesamtgröße nach Encode; 4 MiB Codec vs 64 KiB Packet vs Datagrammgrenzen.

**Technische Umsetzung:** Vorhandene Component Deltas behalten, field masks und preflight total bytes; weniger Kopien/Allokationen, nur zulässige Nachrichtengrößen; fragment/reassembly nur über ausgewähltes Backend oder begrenzten Vertrag.

**Abnahme:**

- [ ] No oversized application send <!-- 6f3816e8-9436-5483-bd5e-3d92421bf16f -->
- [ ] missing fragment/timeout bounded <!-- 8a3f28ca-18a8-5418-857c-75c96c3e5a79 -->
- [ ] encode/decode parity <!-- 3b64f49f-d705-5820-a850-58b9d393ed96 -->
- [ ] field-level bytes und CPU messen <!-- bdb7f4ee-d09d-5fd4-b941-147abaa6c51f -->
- [ ] stress 4096 entities/64 components nur definierte Limits <!-- d43ede70-522a-59c1-9ed8-c9021cb228a6 -->

**Abhängigkeiten:** ENG · P1 | NET-07 · NET-P08a · Acknowledged Baseline Lifecycle und Keyframe Recovery; ENG · P0 | NET-03 · Versionierte Codec-/Parser-Validierung und Paketgrenzen vereinheitlichen

Status: geplant; kein neuer Implementierungs-/Build-/Hardware-Nachweis. Quellcode-Audit 05./06.12.2026; Engine b1d639714f68d0d472e1cf8e9c56786522a390ef / Game 2abcee7e51987c221c7bb60c9b6f2874d54ce116. Consumer-Pin und Scope vor Umsetzung prüfen.

**CORE Consumer-Ergänzung · 06.12.2026:** Snapshot payloads/encode jobs verwenden Core bounded CPU memory und immutable publication; NET baseline/delta/packetization bleibt Owner.

**Weitere Teilschritte**

- [ ] Snapshot payloads/encode jobs verwenden Core bounded CPU memory und immutable publication; NET baseline/delta/packetization bleibt Owner. <!-- 10295d94-facf-519d-8fdd-ae9d881dc833 -->

`1060967d-774e-5e70-998d-074ea547219a` · `Novacore` · `networking` · `NET-07` · `aaa-plan`
<!-- Nexus f94bfff8-fb93-578d-92e7-a31660e9d4a2 | 2026-12-05T23:25:06.380Z | 2026-12-06T11:26:50.395Z -->

<a name="eng-1a70a73e"></a>

## ENG · P1 | NET-08 · Bit Reader/Writer, Varints und kanonische Quantisierungs-API

**Offen** · Priorität `mid` · Stufe 4 · [02 · NovaCore Engine · Roadmap & Architecture](../reference/Roadmap.md)

**Voraussetzungen**  [ENG · Versionierte Codec-/Parser-Validierung und Paketgrenzen vereinheitlichen](#eng-02b6bcb8)

**Direkte Folgeaufgaben**  [NEM · Remote Position/Velocity/Rotation und Input Encoding evaluieren](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/NET.md#nem-4bfc8142)

**Bestand / Quellcode:** BitStream.cpp nur U8/16/32/64/Float/Bytes; vorhandene Match Varints separat.

**Technische Umsetzung:** Bounded bit packing mit explicit ranges, rounding/overflow policies und getesteten Varints. Keine Float-Rundungsfehler akkumulieren; Owner prediction ggf. verlustarm.

**Abnahme:**

- [ ] Bitgrenzen und byte alignment <!-- b2683f60-f090-5a73-885e-011527457ea7 -->
- [ ] Malformed/overflow/ranges <!-- 13c46bfd-1a9d-52af-8d78-012a952d626a -->
- [ ] Golden wire fixtures <!-- c0b603a9-9e2b-5890-a53f-4dc53dace6ed -->
- [ ] Quantisierungsfehler mathematisch und empirisch <!-- d90265a4-efa9-5ce7-acde-50965b5cec65 -->
- [ ] CPU/Bytes gegenüber byte codec <!-- 3199bd79-9407-5df6-8fcc-f831feda251d -->

**Abhängigkeiten:** ENG · P0 | NET-03 · Versionierte Codec-/Parser-Validierung und Paketgrenzen vereinheitlichen

Status: geplant; kein neuer Implementierungs-/Build-/Hardware-Nachweis. Quellcode-Audit 05./06.12.2026; Engine b1d639714f68d0d472e1cf8e9c56786522a390ef / Game 2abcee7e51987c221c7bb60c9b6f2874d54ce116. Consumer-Pin und Scope vor Umsetzung prüfen.

`1a70a73e-6b6f-5248-9e7c-009dd718c28e` · `Novacore` · `networking` · `NET-08` · `aaa-plan`
<!-- Nexus 697e78bd-5b62-50c6-9274-97d19f9c9bac | 2026-12-05T23:25:06.380Z | 2026-12-05T23:25:06.380Z -->

<a name="eng-7fb921dd"></a>

## ENG · P2 | NET-08 · Replication Relevance, Priority Aging und Interest Management pilotieren

**Offen** · Priorität `low` · Stufe 12 · [02 · NovaCore Engine · Roadmap & Architecture](../reference/Roadmap.md)

**Voraussetzungen**  [ENG · Network Entity-/Component-Registry und versionierte Owner-/Remote-Schemas](#eng-eeca9008) · [ENG · NET-P08b · Field-level Deltas, Packetization und bounded Snapshot Buffers](#eng-1060967d) · [ENG · PHY-P03 · Kanonische statische Query-Geometrie für Movement und virtuelle Trefferprüfungen](PHY.md#eng-52135e30)

**Direkte Folgeaufgaben**  [ENG · NET-P10c · Transport-/Replication-/History-Contract Acceptance](#eng-4214c5aa)

**Bestand / Quellcode:** Heute alle Roster-Spieler pro Peer, kein allgemeiner Replication Graph.

**Technische Umsetzung:** Zunächst zusätzliche World Entities priorisieren, owner/high relevance/lifecycle/global Daten schützen; age starvation guard. Kein aktuelles Kamera-Frustum als alleinige Gameplay-Visibility.

**Abnahme:**

- [ ] Berechtigte Daten rechtzeitig <!-- 391d5c4f-6fb6-5d11-b792-6d6376376911 -->
- [ ] Spawn/Despawn reliable <!-- ae426c4c-8e87-5ecf-a404-54e65852d002 -->
- [ ] keine starvation <!-- 479afd3a-0369-51c0-81b0-f60669150339 -->
- [ ] High-speed rotation/traversal fixtures <!-- f7bf59f8-8b02-52d5-83c5-276d4aa80937 -->
- [ ] Bytes und CPU nach workload <!-- 0b3fab78-581e-5c5b-adcc-c6d28a8d42ce -->

**Abhängigkeiten:** ENG · P1 | NET-07 · Network Entity-/Component-Registry und versionierte Owner-/Remote-Schemas; ENG · P1 | NET-07 · NET-P08b · Field-level Deltas, Packetization und bounded Snapshot Buffers; ENG · P0 | PHY-03 · PHY-P03 · Kanonische statische Query-Geometrie für Movement und virtuelle Trefferprüfungen

Status: geplant; kein neuer Implementierungs-/Build-/Hardware-Nachweis. Quellcode-Audit 05./06.12.2026; Engine b1d639714f68d0d472e1cf8e9c56786522a390ef / Game 2abcee7e51987c221c7bb60c9b6f2874d54ce116. Consumer-Pin und Scope vor Umsetzung prüfen.

`7fb921dd-caaa-5d78-9991-a70ed78d17ad` · `Novacore` · `networking` · `NET-08` · `aaa-plan`
<!-- Nexus 20925e68-ce01-5b5f-923c-10a548c09d1c | 2026-12-05T23:25:06.380Z | 2026-12-05T23:25:06.380Z -->

<a name="eng-c46aafb8"></a>

## ENG · P1 | NET-08 · Connection Quality, Send Pacing und adaptive Snapshot Budgets

**Offen** · Priorität `mid` · Stufe 5 · [02 · NovaCore Engine · Roadmap & Architecture](../reference/Roadmap.md)

**Voraussetzungen**  [ENG · Message Delivery Classes und getrennte ACK-Ebenen schneiden](#eng-6dc80feb) · [ENG · NET-P04a · Monotone Network Clock und RTT/Jitter-Schätzung entwickeln](#eng-1b3ccc99) · [ENG · NET-P01 · Packet-/Command-/Snapshot-Trace und Network-Metriken etablieren](#eng-74e479b8) · [ENG · NET-P05 · GameNetworkingSockets optional als Production-Kandidat evaluieren](#eng-26b6f83e)

**Direkte Folgeaufgaben**  [ENG · NET-P10c · Transport-/Replication-/History-Contract Acceptance](#eng-4214c5aa) · [NEM · SRV-P02d · Host-Überlastungs- und Deadline-Recovery-Policy anbinden](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/SRV.md#nem-7ac8578b) · [NEM · AUD-P09g · Separaten optionalen Voice-Chat-Medienpfad evaluieren](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/AUD.md#nem-0a70d43d)

**Bestand / Quellcode:** FacilityMatch feste Rate, RoundStats zählen Bytes; keine umfassende queue age/available send budget architecture.

**Technische Umsetzung:** Backend-Stats und Lane/Pacing nutzen, App-State-Prioritäten und stale snapshot replacement; Queue Byte/age limits und Recovery. Unreliable nicht aufstauen; Reliable lifecycle begrenzen.

**Abnahme:**

- [ ] Loss/reorder/jitter/RTT/send queue metrics <!-- 9dbb7ba1-fe40-560c-ba70-9346e5ce146e -->
- [ ] congestion simulation und bounded memory <!-- 014ff28a-a3ff-5993-b20f-f110593ae23a -->
- [ ] essentielle Updates priorisiert <!-- 6374b786-0a0e-58e6-845a-026749610f01 -->
- [ ] keine automatische Tickrateänderung <!-- 96d52048-286c-5af2-b186-98d268652f37 -->
- [ ] NET-T20/T21 <!-- 7357f06b-7f01-54cd-b7a2-3fc8e9f57d7d -->

**Abhängigkeiten:** ENG · P0 | NET-03 · Message Delivery Classes und getrennte ACK-Ebenen schneiden; ENG · P0 | NET-04 · NET-P04a · Monotone Network Clock und RTT/Jitter-Schätzung entwickeln; ENG · P0 | NET-00 · NET-P01 · Packet-/Command-/Snapshot-Trace und Network-Metriken etablieren; ENG · P1 | NET-02 · NET-P05 · GameNetworkingSockets optional als Production-Kandidat evaluieren

Status: geplant; kein neuer Implementierungs-/Build-/Hardware-Nachweis. Quellcode-Audit 05./06.12.2026; Engine b1d639714f68d0d472e1cf8e9c56786522a390ef / Game 2abcee7e51987c221c7bb60c9b6f2874d54ce116. Consumer-Pin und Scope vor Umsetzung prüfen.

**AUD-Integration (06.12.2026; offen):** Optionalen Media Stream getrennt von kritischer Gameplay Delivery budgetieren.
Kanonische Audio-Consumer: NEM · P2 | AUD-10 · AUD-P09g · Separaten optionalen Voice-Chat-Medienpfad evaluieren (Task 0a70d43d-b05a-558f-b3a1-c810b9ff9755). Bestehende fachliche Ownership und Status unverändert; dies ist keine zusätzliche harte Voraussetzung für frühere Teilabnahmen.

**Weitere Teilschritte**

- [ ] AUD-Integration: Optionalen Media Stream getrennt von kritischer Gameplay Delivery budgetieren. <!-- 5614f136-c26e-5fee-ac02-2b8cbc5f0b32 -->

`c46aafb8-58d1-52af-b5da-7ceb73c60fbd` · `Novacore` · `networking` · `NET-08` · `aaa-plan`
<!-- Nexus 67d47843-b1ac-5093-9c96-e1135d558c37 | 2026-12-05T23:25:06.380Z | 2026-12-06T16:09:41.713Z -->

<a name="eng-da76090b"></a>

## ENG · P1 | NET-09 · Fractional History Sampling und read-only Query Context integrieren

**Offen** · Priorität `mid` · Stufe 19 · [02 · NovaCore Engine · Roadmap & Architecture](../reference/Roadmap.md)

**Voraussetzungen**  [ENG · Fractional Simulation Time und gemeinsame Presentation-/Command-Zeitreferenzen](#eng-f8cab6ad) · [ENG · Canonical Physics State, deterministische Hashes und historische Query-Snapshots](PHY.md#eng-146543f4) · [ENG · Typisierte Asset Handles, Revisionen und CPU-Leases entwickeln](AST.md#eng-dd651d0b)

**Direkte Folgeaufgaben**  [NEM · NET-P09 · Gameplay-Hitbox-Rig/Gameplay-Pose als Match-Consumer integrieren](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/NET.md#nem-62c563a0) · [NEM · Historische kinematische und kritische World-Collider im Match nutzen](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/NET.md#nem-cfe5a12a) · [ENG · NET-P10c · Transport-/Replication-/History-Contract Acceptance](#eng-4214c5aa) · [ENG · SRV-P08b · Single-writer Server Job- und Snapshot-Publish-Vertrag evaluieren](SRV.md#eng-fede2200) · [NEM · ANM-P09c · Gameplay Pose in NET Hitbox-/SRV-Consumer anbinden](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/ANM.md#nem-807e4596)

**Bestand / Quellcode:** MatchRules.hpp Ring 13 frames; History bisher feet/yaw/heightScale/spawn/alive. PHY besitzt geplante historische Query-Snapshots.

**Technische Umsetzung:** Auf PHY-09 aufsetzen; fractional sample und availability status, immutable view mit Match Epoch/Physics revision; historisch gültige Shape-Leases aus AST. Keine Mutation der laufenden Jolt-Welt.

**Abnahme:**

- [ ] Keine Interpolation über discontinuity <!-- 553be3e9-1f09-5427-aee5-de8cc9bad025 -->
- [ ] generation/revision validated <!-- 6446d013-f8d1-5b5d-b3a1-782732f9fd82 -->
- [ ] fehlende history ≠ miss <!-- e557ea09-32e8-560b-acf2-2afba68f542c -->
- [ ] bounded bytes und lifetime <!-- d17f7d06-67c6-597e-aec1-5a0472196c4d -->
- [ ] NET-T10/T11/T15 <!-- c9c85345-b8e9-5f85-8dcb-d1d7f8d8f0c2 -->

**Abhängigkeiten:** ENG · P0 | NET-04 · Fractional Simulation Time und gemeinsame Presentation-/Command-Zeitreferenzen; ENG · P0 | PHY-09 · Canonical Physics State, deterministische Hashes und historische Query-Snapshots; ENG · P0 | AST-07 · Typisierte Asset Handles, Revisionen und CPU-Leases entwickeln

Status: geplant; kein neuer Implementierungs-/Build-/Hardware-Nachweis. Quellcode-Audit 05./06.12.2026; Engine b1d639714f68d0d472e1cf8e9c56786522a390ef / Game 2abcee7e51987c221c7bb60c9b6f2874d54ce116. Consumer-Pin und Scope vor Umsetzung prüfen.

`da76090b-573f-503e-a514-70071c8c95d9` · `Novacore` · `networking` · `NET-09` · `aaa-plan`
<!-- Nexus e8c07d42-eb41-5174-b40e-416d0f16127a | 2026-12-05T23:25:06.380Z | 2026-12-05T23:25:06.380Z -->

<a name="eng-4214c5aa"></a>

## ENG · P0 | NET-12 · NET-P10c · Transport-/Replication-/History-Contract Acceptance

**Offen** · Priorität `high` · Stufe 21 · [02 · NovaCore Engine · Roadmap & Architecture](../reference/Roadmap.md)

**Voraussetzungen**  [ENG · NET-P05 · GameNetworkingSockets optional als Production-Kandidat evaluieren](#eng-26b6f83e) · [ENG · Geschützte Session-, Connection- und Epoch-Verträge integrieren](#eng-19ca9db9) · [ENG · Connection Quality, Send Pacing und adaptive Snapshot Budgets](#eng-c46aafb8) · [ENG · Replication Relevance, Priority Aging und Interest Management pilotieren](#eng-7fb921dd) · [ENG · NET-P08b · Field-level Deltas, Packetization und bounded Snapshot Buffers](#eng-1060967d) · [ENG · Fractional History Sampling und read-only Query Context integrieren](#eng-da76090b) · [ENG · NET-P07a · Generisches Reconciliation-/Replay-Framework begrenzen](#eng-259fd190)

**Direkte Folgeaufgaben**  [NEM · NET-P10d · Match/WAN/Fairness- und Langzeit-Abnahme durchführen](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/NET.md#nem-ab36ad4a) · [ENG · SRV-P05g · Server Runtime-, Scheduler- und unabhängige SDK-/Package-Gates abnehmen](SRV.md#eng-e6e28aaf)

**Bestand / Quellcode:** Engine netcode_tests.cpp und vorhandene Contract tests; kein neuer Run.

**Technische Umsetzung:** Pinned builds und installed SDK, Win/Linux, fuzz/sanitizer, bounded memory, protected transport review, clock/ACK/delta/queue tests. 60 baseline; 120/128 erst nach Tick-/Serverbudget.

**Abnahme:**

- [ ] NET-T01–24 relevante Engine-Gates <!-- c14f01a3-bad8-5572-a323-daff3862bdc1 -->
- [ ] P99 decode 0,5 ms / encode 1 ms / query 0,5 ms vorgeschlagen <!-- 5d05d5ff-4550-5f7c-ae7d-3f70cd855dbf -->
- [ ] No invalid state publication <!-- e9da6c85-87a1-5782-9fe1-ec0e2b6ec122 -->
- [ ] Security review <!-- eea5572b-8e77-556d-aa2c-4c9c589f686c -->
- [ ] Consumer/Headless evidence getrennt <!-- 5c5c13d9-0aad-5181-84c2-665834858495 -->

**Abhängigkeiten:** ENG · P1 | NET-02 · NET-P05 · GameNetworkingSockets optional als Production-Kandidat evaluieren; ENG · P1 | NET-03 · Geschützte Session-, Connection- und Epoch-Verträge integrieren; ENG · P1 | NET-08 · Connection Quality, Send Pacing und adaptive Snapshot Budgets; ENG · P2 | NET-08 · Replication Relevance, Priority Aging und Interest Management pilotieren; ENG · P1 | NET-07 · NET-P08b · Field-level Deltas, Packetization und bounded Snapshot Buffers; ENG · P1 | NET-09 · Fractional History Sampling und read-only Query Context integrieren; ENG · P0 | NET-05 · NET-P07a · Generisches Reconciliation-/Replay-Framework begrenzen

Status: geplant; kein neuer Implementierungs-/Build-/Hardware-Nachweis. Quellcode-Audit 05./06.12.2026; Engine b1d639714f68d0d472e1cf8e9c56786522a390ef / Game 2abcee7e51987c221c7bb60c9b6f2874d54ce116. Consumer-Pin und Scope vor Umsetzung prüfen.

`4214c5aa-39eb-5cb3-8c41-e0ca4dc6b769` · `Novacore` · `networking` · `NET-12` · `aaa-plan`
<!-- Nexus 0665bff0-19d2-58b5-a3c0-b0268fb32363 | 2026-12-05T23:25:06.380Z | 2026-12-05T23:25:06.380Z -->
