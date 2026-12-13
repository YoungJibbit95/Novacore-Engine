# NovaCore Engine · Core und ECS

[Gemeinsame Integration](../../README.md) · [NovaCore Engine](../README.md) · [Nemisis](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/README.md) · [NovaCore Studio](../../studio/README.md)

37 Aufgaben · [Reihenfolge](../../ORDER.md) · [Nemisis](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/CORE.md) · [NovaCore Studio](../../studio/tasks/CORE.md)

| Aufgabe | Nexus | Stufe | Direkte Voraussetzungen |
| --- | --- | ---: | ---: |
| [CORE-00 · CORE-P01a · Core-/ECS-Baseline und Contract-Fixtures erfassen](#eng-7a8bd1fd) | P0 · Offen | 1 | 0 |
| [CORE-01 · CORE-P02a · World-übergreifende Entity-Referenzen und World Epoch absichern](#eng-a709d97f) | P0 · Offen | 2 | 1 |
| [CORE-01 · CORE-P02b · Entity Generation Wrap, Slot-Kapazität und Retirement definieren](#eng-acc3677a) | P0 · Offen | 3 | 1 |
| [CORE-01 · CORE-P02c · Nicht mutierende Component Reads und Store-Registrierung trennen](#eng-9b6966c2) | P0 · Offen | 4 | 2 |
| [CORE-01 · CORE-P02d · Transaktionalen Entity Builder und Component-Lifetime-Contract entwickeln](#eng-d22f47f0) | P0 · Offen | 5 | 2 |
| [CORE-01 · CORE-P04a · Fixed-Step-Konfiguration und Clock-Eingaben endlich und begrenzt validieren](#eng-a4d78ba3) | P0 · Offen | 2 | 1 |
| [CORE-01 · CORE-P03a · Allgemeines readTextFile gegen Seek-/Größen-/Short-Read-Fehler härten](#eng-984fca49) | P0 · Offen | 2 | 1 |
| [CORE-01 · CORE-P03b · JSON-Grammatik, Unicode, Limits und numerische Konvertierung absichern](#eng-5335fc4a) | P0 · Offen | 3 | 2 |
| [CORE-02 · CORE-P05a · Hash Map, EnTT und Flecs unter identischem ECS-Workload vergleichen](#eng-9528e75b) | P1 · Offen | 5 | 3 |
| [CORE-02 · CORE-P05b · Gewähltes ECS-Backend über stabile World-Fassade und Storage Policies anbinden](#eng-634562d8) | P1 · Offen | 6 | 2 |
| [CORE-03 · CORE-P05c · Typisierte ECS Queries, Read-/Write-Views und Filter implementieren](#eng-c5d59d76) | P1 · Offen | 7 | 1 |
| [CORE-03 · CORE-P06a · Component Change Tracking und Mutation Epoch einführen](#eng-c5e6f6d6) | P1 · Offen | 8 | 1 |
| [CORE-03 · CORE-P06b · Bounded Entity Command Buffers und deterministischen Structural Commit entwickeln](#eng-c6e89418) | P1 · Offen | 9 | 3 |
| [CORE-03 · CORE-P06c · World-lokale Entity-Hierarchie und Dirty Transform Evaluation schneiden](#eng-33dd1ef3) | P1 · Offen | 10 | 2 |
| [CORE-04 · CORE-P07a · Gemeinsame Handle-, Borrow-, Lease- und Retirement-Konventionen definieren](#eng-18ba151c) | P1 · Offen | 4 | 2 |
| [CORE-04 · CORE-P07b · CPU Memory Domains und Tracking Resource als gemeinsame Basis etablieren](#eng-68e98823) | P1 · Offen | 2 | 1 |
| [CORE-04 · CORE-P07c · Bounded Tick-/Frame-/Worker Scratch und Pool-/Page-Verträge implementieren](#eng-d4d6f9a2) | P1 · Offen | 5 | 2 |
| [CORE-05 · CORE-P08a · Gemeinsame Job-Fassade und enkiTS-/Taskflow-Pilot benchmarken](#eng-1832aa39) | P1 · Offen | 5 | 3 |
| [CORE-05 · CORE-P08b · Job Dependencies, Scope, Cancellation und Completion sicher ausführen](#eng-a02c2206) | P1 · Offen | 6 | 3 |
| [CORE-05 · CORE-P08c · Critical/Background/IO-Lanes und Thread-Affinity trennen](#eng-b9b59ae3) | P1 · Offen | 7 | 1 |
| [CORE-05 · CORE-P08e · Sky- und Capture-Worker an Core-Lifetime und Lane-Verträge anbinden](#eng-447ceef4) | P1 · Offen | 8 | 2 |
| [CORE-06 · CORE-P06d · System Registry und typisierte Component-/Resource-Access-Descriptors entwickeln](#eng-fe0f3a8f) | P1 · Offen | 10 | 3 |
| [CORE-06 · CORE-P06e · System Graph Execution, Parallel Batches und deterministischen Publish-Vertrag implementieren](#eng-9f23abff) | P1 · Offen | 11 | 3 |
| [CORE-06 · CORE-P06f · Generische bounded Command-/Event-/Snapshot-Übergabe definieren](#eng-b695ac21) | P1 · Offen | 10 | 3 |
| [CORE-07 · CORE-P04b · Tick-/Presentation-Kontexte und Client-Phasen kompatibel trennen](#eng-9a59dc87) | P0 · Offen | 3 | 1 |
| [CORE-07 · CORE-P04c · Threadsicheren Application Stop und exception-safe Lifecycle sicherstellen](#eng-0f5666b1) | P0 · Offen | 3 | 1 |
| [CORE-07 · CORE-P04d · Runtime Service Registry und Startup-/Shutdown-Dependencies organisieren](#eng-c076a1cd) | P1 · Offen | 7 | 2 |
| [CORE-08 · CORE-P03c · Typisierte Config Documents mit kollisionsfreier Legacy-Path-Fassade entwickeln](#eng-f11a56a6) | P0 · Offen | 4 | 1 |
| [CORE-08 · CORE-P03d · File Change Tracker mit Subscription Ownership und bounded Polling härten](#eng-26824f5a) | P1 · Offen | 3 | 1 |
| [CORE-08 · CORE-P03e · ConfigRegistry Last Known Good und transaktionale Publication einführen](#eng-98b3b884) | P0 · Offen | 5 | 3 |
| [CORE-08 · CORE-P09a · Stabile Component Schema IDs und Property Reflection Registry entwickeln](#eng-52df5ff5) | P1 · Offen | 6 | 2 |
| [CORE-08 · CORE-P09b · Versionierte Component Serialization und Schema Migration bereitstellen](#eng-e473ac1b) | P1 · Offen | 10 | 3 |
| [CORE-09 · CORE-P10a · Core-/ECS-Buildgrenzen und öffentliche Backend-Fassade vorbereiten](#eng-6a0def20) | P1 · Offen | 7 | 4 |
| [CORE-10 · CORE-P10b · Gemeinsame Trace-/Metrics-API und CPU Critical Path messen](#eng-1fb8628e) | P1 · Offen | 7 | 2 |
| [CORE-10 · CORE-P10c · Strukturierte Logs, Error-Kategorien und bounded Sinks entwickeln](#eng-40169011) | P1 · Offen | 11 | 3 |
| [CORE-11 · CORE-P06g · Gemeinsame System Graph-/Snapshot-Verträge an Fachsystem-Ports pilotieren](#eng-5f640952) | P1 · Offen | 12 | 4 |
| [CORE-12 · CORE-P01c · Core-/ECS-Contract, Benchmark, Sanitizer und SDK-Acceptance durchführen](#eng-ca416fc3) | P0 · Offen | 13 | 9 |

<a name="eng-7a8bd1fd"></a>

## ENG · P0 | CORE-00 · CORE-P01a · Core-/ECS-Baseline und Contract-Fixtures erfassen

**Offen** · Priorität `high` · Stufe 1 · [02 · NovaCore Engine · Roadmap & Architecture](../reference/Roadmap.md)

**Voraussetzungen**  Keine eingetragen

**Direkte Folgeaufgaben**  [NEM · CORE-P01b · Tatsächliche ECS-/Application-Consumer und Pointer-Lifetimes inventarisieren](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/CORE.md#nem-b4288c36) · [ENG · CORE-P02a · World-übergreifende Entity-Referenzen und World Epoch absichern](#eng-a709d97f) · [ENG · CORE-P04a · Fixed-Step-Konfiguration und Clock-Eingaben endlich und begrenzt validieren](#eng-a4d78ba3) · [ENG · CORE-P03a · Allgemeines readTextFile gegen Seek-/Größen-/Short-Read-Fehler härten](#eng-984fca49) · [ENG · CORE-P03b · JSON-Grammatik, Unicode, Limits und numerische Konvertierung absichern](#eng-5335fc4a) · [ENG · CORE-P05a · Hash Map, EnTT und Flecs unter identischem ECS-Workload vergleichen](#eng-9528e75b) · [ENG · CORE-P07b · CPU Memory Domains und Tracking Resource als gemeinsame Basis etablieren](#eng-68e98823) · [ENG · CORE-P08a · Gemeinsame Job-Fassade und enkiTS-/Taskflow-Pilot benchmarken](#eng-1832aa39)

**Bestand / Quellcode:** Core CMake registriert Application, Config, ConfigDocument, ConfigRegistry, FixedStep und Log; ECS nur World.cpp. Vorhandene Smoke-Tests sind funktional, keine ECS-/Job-Benchmarks. Engine Main und tatsächlicher Game-Pin unterscheiden sich.

**Technische Umsetzung:**

- [ ] Exakte Revisionen, Compiler, CPU, Flags, Build/Preset und Testausgabe erfassen; bestehende Smoke-/WorldJson-/Consumer-Tests unverändert wiederholen. <!-- 284460f4-c83e-53fc-a92e-291558ec9b05 -->
- [ ] Entity Create/Destroy, Store Lookup, Component-Zahl, Allocations, Fixed-Tick- und Config-/IO-Kosten messen; keine Modellwerte als Messung ausgeben. <!-- f0f4fad1-b7da-5f26-9282-9c86f7d61b76 -->
- [ ] Kleine isolierte Testtargets für ECS, Core Timing, Config/IO und später Jobs vorbereiten; alte Smoke-Abdeckung erhalten. <!-- 08523ebc-3c3f-51ca-b405-7e0b866d1c6a -->
- [ ] Hash-Map-Referenz und deterministische Fixtures für 12/256/1024/10000/50000/100000 Entities vorbereiten; Churn und Query-Coverage dokumentieren. <!-- 98ac5831-b122-58e4-8d38-d0fe38768cc2 -->
- [ ] Raw Trace, Seeds, P50/P95/P99, Peak Bytes, Teststatus und bekannte Limitierungen archivieren. <!-- d0828bc4-4f12-5ed0-ab54-72371c14892a -->

**Abnahme:** CORE-T01/T04/T14/T23/T28 als Ausgangs-Contract; G1/G2. Keine Statusänderung ohne neue Evidenz.

**Abhängigkeiten:** Ausgangsprüfung; keine neuen Voraussetzungen.

**Quellen (gepinnt; externe Kandidaten separat):**
- [`engine/src/core/CMakeLists.txt`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/core/CMakeLists.txt)
- [`engine/src/ecs/CMakeLists.txt`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/ecs/CMakeLists.txt)
- [`tests/novacore_smoke_tests.cpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tests/novacore_smoke_tests.cpp)
- [`cmake/novacore-revision.txt`](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/cmake/novacore-revision.txt)
- [`cmake/novacore-ui-revision.txt`](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/cmake/novacore-ui-revision.txt)

**Status:** geplant; keine Implementierung, neuer Test oder Hardware-/Owner-Abnahme. Audit 06.12.2026 · Engine `b1d639714f68d0d472e1cf8e9c56786522a390ef` · Game `2abcee7e51987c221c7bb60c9b6f2874d54ce116` · Game- und UI-Consumer-Pin `4957f2de14a10a8a49c74bc18d77e3904e5375bf`. Vor Umsetzung erneut abgleichen.

`7a8bd1fd-85d6-5fc3-8cf1-e77aaf017e4b` · `Novacore` · `core-ecs` · `CORE-00` · `aaa-plan`
<!-- Nexus 14491406-f642-5538-af66-c861e7c93c2e | 2026-12-06T11:26:50.395Z | 2026-12-06T11:26:50.395Z -->

<a name="eng-a709d97f"></a>

## ENG · P0 | CORE-01 · CORE-P02a · World-übergreifende Entity-Referenzen und World Epoch absichern

**Offen** · Priorität `high` · Stufe 2 · [02 · NovaCore Engine · Roadmap & Architecture](../reference/Roadmap.md)

**Voraussetzungen**  [ENG · CORE-P01a · Core-/ECS-Baseline und Contract-Fixtures erfassen](#eng-7a8bd1fd)

**Direkte Folgeaufgaben**  [ENG · SRV-P06a · Isolierte MatchInstance und immutable Simulation Snapshots definieren](SRV.md#eng-eaff4db6) · [ENG · CORE-P02b · Entity Generation Wrap, Slot-Kapazität und Retirement definieren](#eng-acc3677a) · [ENG · CORE-P02c · Nicht mutierende Component Reads und Store-Registrierung trennen](#eng-9b6966c2) · [ENG · CORE-P07a · Gemeinsame Handle-, Borrow-, Lease- und Retirement-Konventionen definieren](#eng-18ba151c) · [STU · STU-P04f · Isolierte Preview Worlds und gemeinsame Simulation-Lifecycle etablieren](../../studio/tasks/STU.md#stu-95292489)

**Bestand / Quellcode:** EntityId besteht nur aus 32-Bit index+generation; World::isAlive prüft keine World Identity. Zwei erste Entities verschiedener Worlds besitzen denselben lokalen Handle. RigidBodyHandle enthält bereits World-ID.

**Technische Umsetzung:**

- [ ] Local EntityId für Hot Paths behalten; externen EntityRef mit WorldId/Epoch und klaren Nullwerten definieren. <!-- 2790c26d-99b4-5b93-a959-373046e36207 -->
- [ ] World Identity bei Erstellung/Reset/Move/Lifetime definieren; Cross-World-Operationen vor jeder Mutation ablehnen. <!-- ad5885c6-6020-5930-b6a3-4120e08a32fd -->
- [ ] Alle öffentlichen Cross-World-/Job-/Studio-Grenzen auf validierte EntityRefs prüfen; keine native Physics-/GPU-ID serialisieren. <!-- 82cddc34-50e4-5db1-95c2-cd63139be778 -->
- [ ] PersistentEntityId, NetworkEntityId und LifeGeneration getrennt halten; eindeutige Mapping-Verträge mit AST/NET/SRV abstimmen. <!-- f29ab0af-1ece-514b-b4a4-1d2cf4ad2c08 -->
- [ ] Zwei Worlds mit gleichem Slot/Generation, reset/move/destroy und stale Referenz testen. <!-- 04d148bf-efd1-5789-ab2b-e062ecabc1b2 -->

**Abnahme:** CORE-T02/T33: falsche World darf weder gelesen noch verändert werden; kompakter lokaler Handle und alte Consumer-API bleiben bewusst begrenzt.

**Abhängigkeiten:** ENG · P0 | CORE-00 · CORE-P01a · Core-/ECS-Baseline und Contract-Fixtures erfassen

**Quellen (gepinnt; externe Kandidaten separat):**
- [`engine/include/novacore/ecs/Entity.hpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/include/novacore/ecs/Entity.hpp)
- [`engine/src/ecs/World.cpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/ecs/World.cpp)
- [`engine/include/novacore/ecs/World.hpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/include/novacore/ecs/World.hpp)
- [`engine/include/novacore/physics/RigidBodyWorld.hpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/include/novacore/physics/RigidBodyWorld.hpp)

**Status:** geplant; keine Implementierung, neuer Test oder Hardware-/Owner-Abnahme. Audit 06.12.2026 · Engine `b1d639714f68d0d472e1cf8e9c56786522a390ef` · Game `2abcee7e51987c221c7bb60c9b6f2874d54ce116` · Game- und UI-Consumer-Pin `4957f2de14a10a8a49c74bc18d77e3904e5375bf`. Vor Umsetzung erneut abgleichen.

`a709d97f-b99e-5f3f-bb81-99c2ef5a26e4` · `Novacore` · `core-ecs` · `CORE-01` · `aaa-plan`
<!-- Nexus 3a3ea7b3-7707-5f4e-8001-db0aad4289cd | 2026-12-06T11:26:50.395Z | 2026-12-06T11:26:50.395Z -->

<a name="eng-acc3677a"></a>

## ENG · P0 | CORE-01 · CORE-P02b · Entity Generation Wrap, Slot-Kapazität und Retirement definieren

**Offen** · Priorität `high` · Stufe 3 · [02 · NovaCore Engine · Roadmap & Architecture](../reference/Roadmap.md)

**Voraussetzungen**  [ENG · CORE-P02a · World-übergreifende Entity-Referenzen und World Epoch absichern](#eng-a709d97f)

**Direkte Folgeaufgaben**  [ENG · CORE-P02c · Nicht mutierende Component Reads und Store-Registrierung trennen](#eng-9b6966c2) · [ENG · CORE-P02d · Transaktionalen Entity Builder und Component-Lifetime-Contract entwickeln](#eng-d22f47f0) · [ENG · CORE-P07a · Gemeinsame Handle-, Borrow-, Lease- und Retirement-Konventionen definieren](#eng-18ba151c)

**Bestand / Quellcode:** World::destroyEntity erhöht uint32_t generation ohne Wrap-Vertrag; createEntity castet slots_.size() zu uint32_t; InvalidIndex ist reserviert. Kein aktuell reproduzierter Normalbetriebsausfall.

**Technische Umsetzung:**

- [ ] Nullgeneration und InvalidIndex als ungültig definieren; Capacity vor dem Index-Cast prüfen. <!-- ab10b751-7b0d-5165-abbc-b94979fc475e -->
- [ ] Slot-Retirement bei Generation Wrap vorsehen; keine Wiederbelebung eines alten Handles erlauben. <!-- d9310f48-8970-5192-b416-816d01211f1e -->
- [ ] Free-list-, aliveCount- und Membership-Invariants für create/destroy/duplicate destroy festlegen. <!-- 529fea39-c5e0-5c98-ad4d-208ea9a7677e -->
- [ ] Destroy-Fehlerpfade inklusive möglicher Free-list-Allokation und Component-Destruktoren untersuchen; keine halb zerstörte Entity veröffentlichen. <!-- 7d5c670e-3aaf-5cbb-96db-d94dcd30bd86 -->
- [ ] Wrap mit injizierbarer kleiner Generation, Kapazitätsgrenze und vielen Reuses reproduzieren. <!-- 2a98dedc-f29d-50ea-8ae6-57b7c83714bd -->

**Abnahme:** CORE-T01/T03/T07: keine falschen lebendigen Handles, korrekter aliveCount und vollständiger Cleanup.

**Abhängigkeiten:** ENG · P0 | CORE-01 · CORE-P02a · World-übergreifende Entity-Referenzen und World Epoch absichern

**Quellen (gepinnt; externe Kandidaten separat):**
- [`engine/include/novacore/ecs/Entity.hpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/include/novacore/ecs/Entity.hpp)
- [`engine/src/ecs/World.cpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/ecs/World.cpp)
- [`engine/include/novacore/ecs/World.hpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/include/novacore/ecs/World.hpp)

**Status:** geplant; keine Implementierung, neuer Test oder Hardware-/Owner-Abnahme. Audit 06.12.2026 · Engine `b1d639714f68d0d472e1cf8e9c56786522a390ef` · Game `2abcee7e51987c221c7bb60c9b6f2874d54ce116` · Game- und UI-Consumer-Pin `4957f2de14a10a8a49c74bc18d77e3904e5375bf`. Vor Umsetzung erneut abgleichen.

`acc3677a-7594-5237-a604-eed3e14a40c9` · `Novacore` · `core-ecs` · `CORE-01` · `aaa-plan`
<!-- Nexus 3254dcb9-8fab-57a2-b286-3d9abfc614d4 | 2026-12-06T11:26:50.395Z | 2026-12-06T11:26:50.395Z -->

<a name="eng-9b6966c2"></a>

## ENG · P0 | CORE-01 · CORE-P02c · Nicht mutierende Component Reads und Store-Registrierung trennen

**Offen** · Priorität `high` · Stufe 4 · [02 · NovaCore Engine · Roadmap & Architecture](../reference/Roadmap.md)

**Voraussetzungen**  [ENG · CORE-P02a · World-übergreifende Entity-Referenzen und World Epoch absichern](#eng-a709d97f) · [ENG · CORE-P02b · Entity Generation Wrap, Slot-Kapazität und Retirement definieren](#eng-acc3677a)

**Direkte Folgeaufgaben**  [ENG · CORE-P02d · Transaktionalen Entity Builder und Component-Lifetime-Contract entwickeln](#eng-d22f47f0) · [ENG · CORE-P05a · Hash Map, EnTT und Flecs unter identischem ECS-Workload vergleichen](#eng-9528e75b)

**Bestand / Quellcode:** Nicht-const getComponent und removeComponent nutzen store<T>(), das fehlende Stores via make_unique/emplace anlegt; const getComponent nutzt storeIfExists. get/remove prüfen keine Alive-Generation separat.

**Technische Umsetzung:**

- [ ] findStore/ensureStore trennen; Read und Remove eines fehlenden Typs dürfen nichts anlegen. <!-- eb3c0eb3-cca2-5aeb-af15-e96a6f9ecc6c -->
- [ ] Get/Remove mit null, stale, dead und Cross-World-Handle prüfen; gültige lokale API-Kompatibilität bewahren. <!-- 25837ecc-630d-57f0-8b39-44847e9ed0d9 -->
- [ ] Component Type Registrierung vor parallelen Phasen erlauben; Read-only Phase darf Registry nicht verändern. <!-- cbecd39c-76c7-592d-8444-0c8715a79cb3 -->
- [ ] Erwartete Replace/Insert-Semantik von addComponent dokumentieren; Fehler bei dead Entity eindeutig melden. <!-- 09e32187-c9df-5c71-bdd9-5adc94e5c8f7 -->
- [ ] Store Count/Allocation Count und const/nonconst Lookup-Parität mit isolierten Tests nachweisen. <!-- 73a9af2f-45c1-5f64-979f-18278eea334d -->

**Abnahme:** CORE-T04/T05/T01; fehlender Read erzeugt weder Store noch Entity noch MutationEpoch.

**Abhängigkeiten:** ENG · P0 | CORE-01 · CORE-P02a · World-übergreifende Entity-Referenzen und World Epoch absichern; ENG · P0 | CORE-01 · CORE-P02b · Entity Generation Wrap, Slot-Kapazität und Retirement definieren

**Quellen (gepinnt; externe Kandidaten separat):**
- [`engine/include/novacore/ecs/World.hpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/include/novacore/ecs/World.hpp)
- [`engine/src/ecs/World.cpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/ecs/World.cpp)
- [`tests/novacore_smoke_tests.cpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tests/novacore_smoke_tests.cpp)

**Status:** geplant; keine Implementierung, neuer Test oder Hardware-/Owner-Abnahme. Audit 06.12.2026 · Engine `b1d639714f68d0d472e1cf8e9c56786522a390ef` · Game `2abcee7e51987c221c7bb60c9b6f2874d54ce116` · Game- und UI-Consumer-Pin `4957f2de14a10a8a49c74bc18d77e3904e5375bf`. Vor Umsetzung erneut abgleichen.

`9b6966c2-1690-540e-880a-5fd22402afe3` · `Novacore` · `core-ecs` · `CORE-01` · `aaa-plan`
<!-- Nexus 2f33bc8b-56f6-5846-8ea9-fb187d3d397e | 2026-12-06T11:26:50.395Z | 2026-12-06T11:26:50.395Z -->

<a name="eng-d22f47f0"></a>

## ENG · P0 | CORE-01 · CORE-P02d · Transaktionalen Entity Builder und Component-Lifetime-Contract entwickeln

**Offen** · Priorität `high` · Stufe 5 · [02 · NovaCore Engine · Roadmap & Architecture](../reference/Roadmap.md)

**Voraussetzungen**  [ENG · CORE-P02c · Nicht mutierende Component Reads und Store-Registrierung trennen](#eng-9b6966c2) · [ENG · CORE-P02b · Entity Generation Wrap, Slot-Kapazität und Retirement definieren](#eng-acc3677a)

**Direkte Folgeaufgaben**  [ENG · GPL-P03c · Character-Archetype, Possession und Life-Generation-Vertrag schneiden](GPL.md#eng-8652600d) · [ENG · GPL-P07g · Gameplay Entity Factory und Prefab-Component-Vertrag vorbereiten](GPL.md#eng-942bb6b5) · [ENG · CORE-P05b · Gewähltes ECS-Backend über stabile World-Fassade und Storage Policies anbinden](#eng-634562d8) · [ENG · CORE-P06b · Bounded Entity Command Buffers und deterministischen Structural Commit entwickeln](#eng-c6e89418) · [ENG · CORE-P09a · Stabile Component Schema IDs und Property Reflection Registry entwickeln](#eng-52df5ff5) · [NEM · CORE-P02e · Lokalen Player-/Camera-ECS-Consumer und Match-Spiegel auf sichere Core-Verträge migrieren](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/CORE.md#nem-d25ee22c) · [ENG · WLD-P04f · Immutable WorldResource und transaktionale WorldInstance-Instanziierung schneiden](WLD.md#eng-c345af49)

**Bestand / Quellcode:** PlayerSpawn erzeugt zuerst Entity, danach zehn Components. Kein eigener Rollback für später scheiternde Inserts. World::addComponent verwendet insert_or_assign; neue Stores und Konstruktionen können fehlschlagen.

**Technische Umsetzung:**

- [ ] Entity Creation als unveröffentlichte Candidate-Operation bis Commit organisieren; required Components validieren. <!-- b10c5e09-0e27-56a8-abd7-4e9175fae9da -->
- [ ] Payload Ownership, Construction/Move/Destroy und nicht trivial verschiebbare Typen dokumentieren. <!-- bd967c35-6d33-5563-8d1d-9cd898d0ad94 -->
- [ ] Bei Allocate-/Constructor-/Validation-Failure Teil-Components vollständig freigeben; alte gültige Entity nicht beschädigen. <!-- 2021ca88-d40e-51e0-8cae-9221faafd979 -->
- [ ] Create/Add/Replace/Remove/Destroy und Observer Events an Commit-Grenze definieren; keine reentranten Mutationen. <!-- 7deca60d-f30b-571e-9875-8b1095b60c52 -->
- [ ] Fault Injection an jedem Spawn-Schritt mit RAII-Zählern, stale Handle, duplicate destroy und aliveCount prüfen. <!-- 402a9ab6-4946-5bc4-afb8-b1cb86854b14 -->

**Abnahme:** CORE-T06/T07/T10; GPL Character-Factory konsumiert Builder, PHY-Registration erfolgt koordiniert, keine Teil-Entity.

**Abhängigkeiten:** ENG · P0 | CORE-01 · CORE-P02c · Nicht mutierende Component Reads und Store-Registrierung trennen; ENG · P0 | CORE-01 · CORE-P02b · Entity Generation Wrap, Slot-Kapazität und Retirement definieren

**Quellen (gepinnt; externe Kandidaten separat):**
- [`engine/include/novacore/ecs/World.hpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/include/novacore/ecs/World.hpp)
- [`engine/src/ecs/World.cpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/ecs/World.cpp)
- [`game/src/player/PlayerSpawn.cpp`](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/player/PlayerSpawn.cpp)

**Status:** geplant; keine Implementierung, neuer Test oder Hardware-/Owner-Abnahme. Audit 06.12.2026 · Engine `b1d639714f68d0d472e1cf8e9c56786522a390ef` · Game `2abcee7e51987c221c7bb60c9b6f2874d54ce116` · Game- und UI-Consumer-Pin `4957f2de14a10a8a49c74bc18d77e3904e5375bf`. Vor Umsetzung erneut abgleichen.

`d22f47f0-9453-5e7e-8f82-5491e4592127` · `Novacore` · `core-ecs` · `CORE-01` · `aaa-plan`
<!-- Nexus f72a8a62-f21b-5de8-b537-eeb5cc66c965 | 2026-12-06T11:26:50.395Z | 2026-12-06T11:26:50.395Z -->

<a name="eng-a4d78ba3"></a>

## ENG · P0 | CORE-01 · CORE-P04a · Fixed-Step-Konfiguration und Clock-Eingaben endlich und begrenzt validieren

**Offen** · Priorität `high` · Stufe 2 · [02 · NovaCore Engine · Roadmap & Architecture](../reference/Roadmap.md)

**Voraussetzungen**  [ENG · CORE-P01a · Core-/ECS-Baseline und Contract-Fixtures erfassen](#eng-7a8bd1fd)

**Direkte Folgeaufgaben**  [ENG · SRV-P02c · Absoluten Fixed-Tick Scheduler mit bounded Catch-up entwickeln](SRV.md#eng-8755321e) · [ENG · CORE-P04b · Tick-/Presentation-Kontexte und Client-Phasen kompatibel trennen](#eng-9a59dc87) · [ENG · CORE-P04c · Threadsicheren Application Stop und exception-safe Lifecycle sicherstellen](#eng-0f5666b1)

**Bestand / Quellcode:** FixedStep.cpp und Application.cpp prüfen nur <=0. NaN passiert den Vergleich; positive Infinity erzeugt fixedDelta=0, shouldStep/consumeStep können ohne Fortschritt laufen. Frame-Time-Clamp ist 0,25 s.

**Technische Umsetzung:**

- [ ] TickHz, maxFrameSeconds, deltaSeconds und berechnetes fixedDelta auf finite Werte und positive profilierte Grenzen prüfen. <!-- 3a598f89-6773-5ce9-853d-f297baa415ac -->
- [ ] Ungültige Parameter mit typisiertem Fehler/ausdrücklichem Default behandeln; keinen Endlos-Loop durch dt=0 zulassen. <!-- 09a21ecd-5b1d-51ed-8e25-e93d57d41fc8 -->
- [ ] Clock-Injection und numerische Grenztests für NaN, Inf, zero, extreme Raten und Restzeit ergänzen. <!-- 1874abbc-860e-5465-80ce-65c4a4902497 -->
- [ ] ConsumedSteps, alpha und Accumulator-Invariants definieren; alpha nur im Presentation-Kontext aktuell. <!-- f74fb08d-2988-5fa3-b86a-cd0900ea2f4e -->
- [ ] Gemeinsames SRV/MOV/NET Timing Profile als späteren Consumer berücksichtigen; 60-Hz-Baseline nicht ändern. <!-- 7ccab40b-0459-5240-a206-94a740643f12 -->

**Abnahme:** CORE-T14/T15; endliche positive Schrittweite und begrenzte Iterationen auch bei ungültigen Werten.

**Abhängigkeiten:** ENG · P0 | CORE-00 · CORE-P01a · Core-/ECS-Baseline und Contract-Fixtures erfassen

**Quellen (gepinnt; externe Kandidaten separat):**
- [`engine/src/core/FixedStep.cpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/core/FixedStep.cpp)
- [`engine/include/novacore/core/FixedStep.hpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/include/novacore/core/FixedStep.hpp)
- [`engine/src/core/Application.cpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/core/Application.cpp)
- [`engine/include/novacore/core/Time.hpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/include/novacore/core/Time.hpp)

**Status:** geplant; keine Implementierung, neuer Test oder Hardware-/Owner-Abnahme. Audit 06.12.2026 · Engine `b1d639714f68d0d472e1cf8e9c56786522a390ef` · Game `2abcee7e51987c221c7bb60c9b6f2874d54ce116` · Game- und UI-Consumer-Pin `4957f2de14a10a8a49c74bc18d77e3904e5375bf`. Vor Umsetzung erneut abgleichen.

`a4d78ba3-993f-5426-871a-1c7f4fc910bc` · `Novacore` · `core-ecs` · `CORE-01` · `aaa-plan`
<!-- Nexus 76221d43-357d-598a-8545-3bb3eb724edb | 2026-12-06T11:26:50.395Z | 2026-12-06T11:26:50.395Z -->

<a name="eng-984fca49"></a>

## ENG · P0 | CORE-01 · CORE-P03a · Allgemeines readTextFile gegen Seek-/Größen-/Short-Read-Fehler härten

**Offen** · Priorität `high` · Stufe 2 · [02 · NovaCore Engine · Roadmap & Architecture](../reference/Roadmap.md)

**Voraussetzungen**  [ENG · CORE-P01a · Core-/ECS-Baseline und Contract-Fixtures erfassen](#eng-7a8bd1fd)

**Direkte Folgeaufgaben**  [ENG · AST-P02a · Checked Accessors und bounded File Reads](AST.md#eng-e7594006) · [ENG · Bounded VFS und asynchrones Range-Read-Interface entwickeln](AST.md#eng-6abdf634) · [ENG · CORE-P03b · JSON-Grammatik, Unicode, Limits und numerische Konvertierung absichern](#eng-5335fc4a) · [NEM · CORE-P08d · Bestehenden Asset-jthread als gemeinsamen Job-/IO-Consumer pilotieren](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/CORE.md#nem-494bd76f) · [ENG · CORE-P03d · File Change Tracker mit Subscription Ownership und bounded Polling härten](#eng-26824f5a) · [NEM · WLD-P03a · Prototype- und Match-Textreader mit kumulierten Budgets härten](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/WLD.md#nem-52a093a3) · [STU · WLD-P03d · Byte-bounded Editor History, sichere Source Revision und Recovery ergänzen](../../studio/tasks/WLD.md#stu-1b36d65b)

**Bestand / Quellcode:** FileSystem.cpp seekg/tellg/resize/read ohne vollständige Statusprüfung oder maximale Dateigröße. AST-P02a bleibt Owner für glTF Accessors und Import-Consumer; CORE liefert den allgemeinen Reader.

**Technische Umsetzung:**

- [ ] Explizite Byte-Limits je Datentyp, checked Größen-/streamsize-Konvertierung und Regular-File-Policy definieren. <!-- 60991d75-634f-5cec-8593-5a535be79d42 -->
- [ ] Seek/tellg/read/gcount/Stream-Status vollständig prüfen; fehlgeschlagene oder unvollständige Reads nicht veröffentlichen. <!-- 92783876-5218-533f-94dd-1f8cd4a7d320 -->
- [ ] Typisierten Error für NotFound/Permission/Size/Read/Cancelled anbieten; bisherigen optional-Adapter kompatibel halten. <!-- 24726ede-d6f9-50bd-9fe3-fb097be8bdba -->
- [ ] Fehler-Injection für negative tellg, Dateiänderung während Read, leere Datei, Short Read und oversized input. <!-- de8a0962-cc9a-5bdf-a112-cf72d1aedea9 -->
- [ ] AST bounded VFS/Range-Read-Vertrag konsumiert Basis-Reader; keine zweite VFS oder Importer-URI-Auflösung. <!-- b55bbd9a-0bb3-5140-b7cd-8fdb4fd24f33 -->

**Abnahme:** CORE-T28/T21; nur vollständige gültige Daten, definierter Speichergrenzwert; AST-F01–Risiken separat unter AST testen.

**Abhängigkeiten:** ENG · P0 | CORE-00 · CORE-P01a · Core-/ECS-Baseline und Contract-Fixtures erfassen

**Quellen (gepinnt; externe Kandidaten separat):**
- [`engine/src/io/FileSystem.cpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/io/FileSystem.cpp)
- [`engine/include/novacore/io/FileSystem.hpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/include/novacore/io/FileSystem.hpp)
- [`engine/src/assets/import/gltf/GltfAccessors.cpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/assets/import/gltf/GltfAccessors.cpp)

**Status:** geplant; keine Implementierung, neuer Test oder Hardware-/Owner-Abnahme. Audit 06.12.2026 · Engine `b1d639714f68d0d472e1cf8e9c56786522a390ef` · Game `2abcee7e51987c221c7bb60c9b6f2874d54ce116` · Game- und UI-Consumer-Pin `4957f2de14a10a8a49c74bc18d77e3904e5375bf`. Vor Umsetzung erneut abgleichen.

World Deep Dive 06.12.2026 · Ergänzung (WLD, offen):
Bounded Prototype/.match reader mit maximalen line/record/byte budgets und checked reads unterstützen; WLD-F16.

**Weitere Teilschritte**

- [ ] Bounded Prototype/.match reader mit maximalen line/record/byte budgets und checked reads unterstützen; WLD-F16. <!-- e3d1a45d-ebe6-59bb-b4c4-df45eae180d9 -->

`984fca49-a3e4-5cf4-bf36-4e69bcbe71b0` · `Novacore` · `core-ecs` · `CORE-01` · `aaa-plan`
<!-- Nexus 9a23fb2d-1cb8-512f-bb51-f995dfffe169 | 2026-12-06T11:26:50.395Z | 2026-12-06T13:18:24.828Z -->

<a name="eng-5335fc4a"></a>

## ENG · P0 | CORE-01 · CORE-P03b · JSON-Grammatik, Unicode, Limits und numerische Konvertierung absichern

**Offen** · Priorität `high` · Stufe 3 · [02 · NovaCore Engine · Roadmap & Architecture](../reference/Roadmap.md)

**Voraussetzungen**  [ENG · CORE-P01a · Core-/ECS-Baseline und Contract-Fixtures erfassen](#eng-7a8bd1fd) · [ENG · CORE-P03a · Allgemeines readTextFile gegen Seek-/Größen-/Short-Read-Fehler härten](#eng-984fca49)

**Direkte Folgeaufgaben**  [ENG · CORE-P03c · Typisierte Config Documents mit kollisionsfreier Legacy-Path-Fassade entwickeln](#eng-f11a56a6) · [NEM · WLD-P03a · Prototype- und Match-Textreader mit kumulierten Budgets härten](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/WLD.md#nem-52a093a3)

**Bestand / Quellcode:** ConfigDocument.cpp: parseNumber erzwingt nicht alle Ziffernregeln, parseString unterstützt kein \u und akzeptiert rohe Zeichen; rekursive Verschachtelung ohne Limit; numberValue nutzt strtod mit Teilverbrauch. WorldJson ist striktere interne Referenz.

**Technische Umsetzung:**

- [ ] Syntax- und Typ-Referenzfixtures für 01, 1., 1e, -, Control Characters, Unicode/Surrogate Pairs, UTF-8 und exakte JSON-Whitespace schreiben. <!-- 534d1724-beee-5d63-975f-068ac76c3a46 -->
- [ ] Maximale Bytes, Nesting Depth, Token-/Array-/String- und kumuliertes Speicherbudget vor Allokation prüfen. <!-- 458e430a-7d16-57dc-b66e-365603a6c857 -->
- [ ] Zahlenkonvertierung vollständig, locale-unabhängig, range-/finite-geprüft ausführen; intValue-from_chars-Vertrag erhalten. <!-- 6c1cff94-bf4c-5580-b601-ce77d057dcf4 -->
- [ ] RapidJSON oder geeigneten etablierten Parser gegen native Referenz, Lizenz/SDK und Limits evaluieren; WorldJson nicht durch schwächeren Reader ersetzen. <!-- 7a25a371-3132-5a6b-9e65-728f6e9e3a8f -->
- [ ] Fuzzing und Negative Fixtures einschließlich absichtlich tiefer oder beschädigter Dokumente; bestehende Config-/World-/glTF-Parität prüfen. <!-- cd50438b-89d3-5337-91d7-b4f89bdf23c1 -->

**Abnahme:** CORE-T23/T24/T26/T27; syntaktisch ungültige Daten ablehnen, gültige Unicode-JSON erhalten, keine Teilpublikation.

**Abhängigkeiten:** ENG · P0 | CORE-00 · CORE-P01a · Core-/ECS-Baseline und Contract-Fixtures erfassen; ENG · P0 | CORE-01 · CORE-P03a · Allgemeines readTextFile gegen Seek-/Größen-/Short-Read-Fehler härten

**Quellen (gepinnt; externe Kandidaten separat):**
- [`engine/src/core/ConfigDocument.cpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/core/ConfigDocument.cpp)
- [`engine/include/novacore/core/ConfigDocument.hpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/include/novacore/core/ConfigDocument.hpp)
- [`engine/src/world/WorldJson.cpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/world/WorldJson.cpp)
- [`engine/include/novacore/world/WorldJson.hpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/include/novacore/world/WorldJson.hpp)
- [`engine/src/assets/import/gltf/GltfReadUtils.hpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/assets/import/gltf/GltfReadUtils.hpp)

**Status:** geplant; keine Implementierung, neuer Test oder Hardware-/Owner-Abnahme. Audit 06.12.2026 · Engine `b1d639714f68d0d472e1cf8e9c56786522a390ef` · Game `2abcee7e51987c221c7bb60c9b6f2874d54ce116` · Game- und UI-Consumer-Pin `4957f2de14a10a8a49c74bc18d77e3904e5375bf`. Vor Umsetzung erneut abgleichen.

`5335fc4a-82b0-57a6-a5e8-3db833dfba0e` · `Novacore` · `core-ecs` · `CORE-01` · `aaa-plan`
<!-- Nexus 13c54fa9-e031-5d80-9267-4e5195200b45 | 2026-12-06T11:26:50.395Z | 2026-12-06T11:26:50.395Z -->

<a name="eng-9528e75b"></a>

## ENG · P1 | CORE-02 · CORE-P05a · Hash Map, EnTT und Flecs unter identischem ECS-Workload vergleichen

**Offen** · Priorität `mid` · Stufe 5 · [02 · NovaCore Engine · Roadmap & Architecture](../reference/Roadmap.md)

**Voraussetzungen**  [ENG · CORE-P01a · Core-/ECS-Baseline und Contract-Fixtures erfassen](#eng-7a8bd1fd) · [ENG · CORE-P02c · Nicht mutierende Component Reads und Store-Registrierung trennen](#eng-9b6966c2) · [NEM · CORE-P01b · Tatsächliche ECS-/Application-Consumer und Pointer-Lifetimes inventarisieren](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/CORE.md#nem-b4288c36)

**Direkte Folgeaufgaben**  [ENG · CORE-P05b · Gewähltes ECS-Backend über stabile World-Fassade und Storage Policies anbinden](#eng-634562d8)

**Bestand / Quellcode:** World nutzt unordered_map<type_index,store> und unordered_map<packedId,T>. Keine allgemeine Iteration. EnTT Sparse Set ist erster Pilot, Flecs Archetype-Vergleich; keine Backend-Freigabe.

**Technische Umsetzung:**

- [ ] Reproduzierbare Release-Benchmark-Runner für Create/Destroy, Random Lookup, Dense/Multi-Query, Churn, sparse Components und Memory erstellen. <!-- 96c5d275-60c5-553e-9923-d039424e8be6 -->
- [ ] Minimalen nativen Sparse-Set-/EnTT-Pilot hinter Novacore-Fassade und repräsentativen Flecs-Vergleich aufbauen; Library-Typen nicht in Game API leaken. <!-- 08272ac8-2da7-55c2-9034-0b374575567f -->
- [ ] Component-Lifetime, Alignment, nicht verschiebbare Typen, Pointer Stability und Iteration/Swap-and-Pop testen. <!-- 31bda1d9-53e6-593a-991b-9ed0ca098ab3 -->
- [ ] 12 bis 100000 Entities, 4/16/64/128 Typen, verschiedene Coverage und 1/2/4/8 Worker messen; reale kleine Nemisis-World separat. <!-- 462bf57d-12f9-582e-994e-201ee3457cbd -->
- [ ] Backend anhand gemessener P50/P95/P99, Allokationen, Bytes, API/Lizenz/Portabilität und Game/Studio-Kompatibilität auswählen; übrige Piloten nicht dauerhaft integrieren. <!-- 9472f76b-4894-516b-ab17-4d3b1e2b13bd -->

**Abnahme:** CORE-T07/T08/T09; begründeter Decision Record mit Referenzdaten, kein erfundener Speedup. EnTT nur Präferenz.

**Abhängigkeiten:** ENG · P0 | CORE-00 · CORE-P01a · Core-/ECS-Baseline und Contract-Fixtures erfassen; ENG · P0 | CORE-01 · CORE-P02c · Nicht mutierende Component Reads und Store-Registrierung trennen; NEM · P0 | CORE-00 · CORE-P01b · Tatsächliche ECS-/Application-Consumer und Pointer-Lifetimes inventarisieren

**Quellen (gepinnt; externe Kandidaten separat):**
- [`engine/include/novacore/ecs/World.hpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/include/novacore/ecs/World.hpp)
- [`engine/src/ecs/World.cpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/ecs/World.cpp)
- [Referenz](https://github.com/skypjack/entt)
- [Referenz](https://www.flecs.dev/flecs/)

**Status:** geplant; keine Implementierung, neuer Test oder Hardware-/Owner-Abnahme. Audit 06.12.2026 · Engine `b1d639714f68d0d472e1cf8e9c56786522a390ef` · Game `2abcee7e51987c221c7bb60c9b6f2874d54ce116` · Game- und UI-Consumer-Pin `4957f2de14a10a8a49c74bc18d77e3904e5375bf`. Vor Umsetzung erneut abgleichen.

`9528e75b-2e66-5262-b2e3-7120940d161f` · `Novacore` · `core-ecs` · `CORE-02` · `aaa-plan`
<!-- Nexus aee9aebf-abd2-5089-85f5-ec6f91d260e5 | 2026-12-06T11:26:50.395Z | 2026-12-06T11:26:50.395Z -->

<a name="eng-634562d8"></a>

## ENG · P1 | CORE-02 · CORE-P05b · Gewähltes ECS-Backend über stabile World-Fassade und Storage Policies anbinden

**Offen** · Priorität `mid` · Stufe 6 · [02 · NovaCore Engine · Roadmap & Architecture](../reference/Roadmap.md)

**Voraussetzungen**  [ENG · CORE-P05a · Hash Map, EnTT und Flecs unter identischem ECS-Workload vergleichen](#eng-9528e75b) · [ENG · CORE-P02d · Transaktionalen Entity Builder und Component-Lifetime-Contract entwickeln](#eng-d22f47f0)

**Direkte Folgeaufgaben**  [ENG · CORE-P05c · Typisierte ECS Queries, Read-/Write-Views und Filter implementieren](#eng-c5d59d76) · [ENG · CORE-P10a · Core-/ECS-Buildgrenzen und öffentliche Backend-Fassade vorbereiten](#eng-6a0def20) · [NEM · CORE-P02e · Lokalen Player-/Camera-ECS-Consumer und Match-Spiegel auf sichere Core-Verträge migrieren](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/CORE.md#nem-d25ee22c)

**Bestand / Quellcode:** Hash-Map-Pointer bleiben bei Rehash anders stabil als dichtes Storage; zerstörte Entity scannt alle Stores. Backend-Migration darf gültige Lifecycle-Eigenschaften nicht still ändern.

**Technische Umsetzung:**

- [ ] Backend-Adapter und stable local Entity ID/Mapping hinter bestehender World API implementieren; keine direkte Abhängigkeit von EnTT/Flecs im Spiel. <!-- 49e64ede-7d38-534a-9cdf-ca026ca6f401 -->
- [ ] Dichte hot Component-Pools, Membership/Signaturen und gezielten Destroy der tatsächlich vorhandenen Typen evaluieren. <!-- 634989d4-dcfa-5487-821c-135eed4d80d3 -->
- [ ] Stable/Pinned vs packed Storage Policy pro Typ dokumentieren; Move-/Destroy-/Exception-Verträge testen. <!-- 7f6c2922-0181-57f8-a769-63ffa4581416 -->
- [ ] Compatibility API und Debug Invalidation Epoch ergänzen; gespeicherte Pointer nur für dokumentierte Lifetime zulassen. <!-- 01322205-4b0e-594e-8e22-f50c57873edc -->
- [ ] Referenz-Backend-Contract-Suite und Consumer-Slice mit gleichem State/Events durchführen, ausgewähltes Backend pinnen und überzähligen Pilot entfernen. <!-- f347fe18-d19d-5b5c-a92d-ad930cfd364b -->

**Abnahme:** CORE-T01–T09; nur ausgewähltes Backend produktiv, kein ungemessener Rewrite.

**Abhängigkeiten:** ENG · P1 | CORE-02 · CORE-P05a · Hash Map, EnTT und Flecs unter identischem ECS-Workload vergleichen; ENG · P0 | CORE-01 · CORE-P02d · Transaktionalen Entity Builder und Component-Lifetime-Contract entwickeln

**Quellen (gepinnt; externe Kandidaten separat):**
- [`engine/include/novacore/ecs/World.hpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/include/novacore/ecs/World.hpp)
- [`engine/src/ecs/World.cpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/ecs/World.cpp)
- [`game/src/player/PlayerSpawn.cpp`](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/player/PlayerSpawn.cpp)

**Status:** geplant; keine Implementierung, neuer Test oder Hardware-/Owner-Abnahme. Audit 06.12.2026 · Engine `b1d639714f68d0d472e1cf8e9c56786522a390ef` · Game `2abcee7e51987c221c7bb60c9b6f2874d54ce116` · Game- und UI-Consumer-Pin `4957f2de14a10a8a49c74bc18d77e3904e5375bf`. Vor Umsetzung erneut abgleichen.

`634562d8-2be8-55fb-a5a0-543bf580cdee` · `Novacore` · `core-ecs` · `CORE-02` · `aaa-plan`
<!-- Nexus 5247ff37-351e-5a64-94b5-f9d5f7afba8a | 2026-12-06T11:26:50.395Z | 2026-12-06T11:26:50.395Z -->

<a name="eng-c5d59d76"></a>

## ENG · P1 | CORE-03 · CORE-P05c · Typisierte ECS Queries, Read-/Write-Views und Filter implementieren

**Offen** · Priorität `mid` · Stufe 7 · [02 · NovaCore Engine · Roadmap & Architecture](../reference/Roadmap.md)

**Voraussetzungen**  [ENG · CORE-P05b · Gewähltes ECS-Backend über stabile World-Fassade und Storage Policies anbinden](#eng-634562d8)

**Direkte Folgeaufgaben**  [ENG · CORE-P06a · Component Change Tracking und Mutation Epoch einführen](#eng-c5e6f6d6) · [ENG · CORE-P06b · Bounded Entity Command Buffers und deterministischen Structural Commit entwickeln](#eng-c6e89418) · [ENG · CORE-P06d · System Registry und typisierte Component-/Resource-Access-Descriptors entwickeln](#eng-fe0f3a8f) · [STU · CORE-P10d · Entity Browser, Query Builder und Component Inspector in Studio integrieren](../../studio/tasks/CORE.md#stu-ae3351ba) · [NEM · CORE-P02e · Lokalen Player-/Camera-ECS-Consumer und Match-Spiegel auf sichere Core-Verträge migrieren](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/CORE.md#nem-d25ee22c)

**Bestand / Quellcode:** World API besitzt nur Create/Destroy/Alive und Einzelkomponentenzugriffe, keine allgemeine View. Get liefert raw pointer; parallele Iteration noch nicht sicher.

**Technische Umsetzung:**

- [ ] Single-/Multi-Component-Views mit Required/Exclude-Filtern und stabiler World Ownership definieren. <!-- 9cb80081-96e1-57a4-ab46-d770e45f18c2 -->
- [ ] Read/Write Access-Deskriptoren und BorrowedView-Lifetime während einer Iterationsphase festlegen. <!-- 21bdd0c2-b52e-585f-b195-b6847ad7646f -->
- [ ] Query Cache/Chunk/Paged Iteration nur entsprechend gewähltem Storage-Backend implementieren. <!-- 46387821-3758-5d50-ae71-859dea8b0ce6 -->
- [ ] Invalidation bei Structural Commit sowie Runtime Query für Inspector kontrollieren; keine parallele Store-Erstellung. <!-- b1fc18d7-f2ed-549d-9067-6efc86072f79 -->
- [ ] Query Coverage, leere/fehlende Pools, sparse Typen, include/exclude und Iterator-Invariants gegen Referenz prüfen. <!-- c4321747-edd5-5c06-9a73-a4b0042d117f -->

**Abnahme:** CORE-T08/T09/T11; korrekte Ergebnismengen, definierte Referenzgültigkeit, gemessener Query-Dispatch.

**Abhängigkeiten:** ENG · P1 | CORE-02 · CORE-P05b · Gewähltes ECS-Backend über stabile World-Fassade und Storage Policies anbinden

**Quellen (gepinnt; externe Kandidaten separat):**
- [`engine/include/novacore/ecs/World.hpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/include/novacore/ecs/World.hpp)
- [`engine/src/ecs/World.cpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/ecs/World.cpp)

**Status:** geplant; keine Implementierung, neuer Test oder Hardware-/Owner-Abnahme. Audit 06.12.2026 · Engine `b1d639714f68d0d472e1cf8e9c56786522a390ef` · Game `2abcee7e51987c221c7bb60c9b6f2874d54ce116` · Game- und UI-Consumer-Pin `4957f2de14a10a8a49c74bc18d77e3904e5375bf`. Vor Umsetzung erneut abgleichen.

`c5d59d76-ce13-57a9-974a-83fb1522375a` · `Novacore` · `core-ecs` · `CORE-03` · `aaa-plan`
<!-- Nexus 1da636da-893c-5b62-8e15-a32311deef0e | 2026-12-06T11:26:50.395Z | 2026-12-06T11:26:50.395Z -->

<a name="eng-c5e6f6d6"></a>

## ENG · P1 | CORE-03 · CORE-P06a · Component Change Tracking und Mutation Epoch einführen

**Offen** · Priorität `mid` · Stufe 8 · [02 · NovaCore Engine · Roadmap & Architecture](../reference/Roadmap.md)

**Voraussetzungen**  [ENG · CORE-P05c · Typisierte ECS Queries, Read-/Write-Views und Filter implementieren](#eng-c5d59d76)

**Direkte Folgeaufgaben**  [ENG · CORE-P06b · Bounded Entity Command Buffers und deterministischen Structural Commit entwickeln](#eng-c6e89418) · [ENG · CORE-P06c · World-lokale Entity-Hierarchie und Dirty Transform Evaluation schneiden](#eng-33dd1ef3) · [ENG · WLD-P05a · World-Bounds-Index und statische/räumliche Membership-Verträge definieren](WLD.md#eng-96b21e4d) · [ENG · WLD-P07a · World-Instance-Extraction an persistente RND Scene anbinden](WLD.md#eng-32dc42eb)

**Bestand / Quellcode:** Raw mutable getComponent-Pointer können nicht automatisch Dirty State melden; Renderer-/Physics-Consumers sollen nur bestätigte geänderte Daten extrahieren.

**Technische Umsetzung:**

- [ ] ComponentVersion mit Tick/Revision und klarer Change Semantik definieren, StructuralEpoch getrennt führen. <!-- e7ea3e01-1d61-591c-b7e3-b558a70c7d0e -->
- [ ] Write Views bzw. explizites MarkChanged verwenden; unverfolgte Alt-API-Writes als konservativen Dirty-/Debug-Pfad behandeln. <!-- 7b50705b-4264-5938-9e70-98e4216c1432 -->
- [ ] Changed Query, initial publication und Entfernen von Components berücksichtigen. <!-- 13a0522f-4fec-5f31-a2a3-165c758a9d4b -->
- [ ] Version-aware Render Extraction und Physics Sync als Consumer-Vertrag definieren; kein Core-GPU-/Solver-Code. <!-- 5a7c3d53-2895-58a8-bcf3-aa3658add888 -->
- [ ] Mehrfache Writes, no-op Writes, Reuse, rollback, removed Component und parallel disjunkte Writes testen. <!-- 2a596e3f-7c81-5bb4-9483-1f75ed1c6748 -->

**Abnahme:** CORE-T08/T09/T10/T34; keine verlorenen Änderungen, kein falscher sauberer Status bei raw Writes.

**Abhängigkeiten:** ENG · P1 | CORE-03 · CORE-P05c · Typisierte ECS Queries, Read-/Write-Views und Filter implementieren

**Quellen (gepinnt; externe Kandidaten separat):**
- [`engine/include/novacore/ecs/World.hpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/include/novacore/ecs/World.hpp)
- [`engine/include/novacore/render/Renderer.hpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/include/novacore/render/Renderer.hpp)
- [`game/src/net/GameAppMatch.cpp`](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/net/GameAppMatch.cpp)

**Status:** geplant; keine Implementierung, neuer Test oder Hardware-/Owner-Abnahme. Audit 06.12.2026 · Engine `b1d639714f68d0d472e1cf8e9c56786522a390ef` · Game `2abcee7e51987c221c7bb60c9b6f2874d54ce116` · Game- und UI-Consumer-Pin `4957f2de14a10a8a49c74bc18d77e3904e5375bf`. Vor Umsetzung erneut abgleichen.

World Deep Dive 06.12.2026 · Ergänzung (WLD, offen):
World dirty hierarchy/object index/render extraction revision tracking; no unmarked mutable pointer change.

**Weitere Teilschritte**

- [ ] World dirty hierarchy/object index/render extraction revision tracking; no unmarked mutable pointer change. <!-- c7dca1fd-b46b-5c20-8908-59ca4b89c131 -->

`c5e6f6d6-c291-57ab-ae35-7f8efc359d6b` · `Novacore` · `core-ecs` · `CORE-03` · `aaa-plan`
<!-- Nexus 3419e6bb-b8d2-54ed-a806-181db243de25 | 2026-12-06T11:26:50.395Z | 2026-12-06T13:18:24.828Z -->

<a name="eng-c6e89418"></a>

## ENG · P1 | CORE-03 · CORE-P06b · Bounded Entity Command Buffers und deterministischen Structural Commit entwickeln

**Offen** · Priorität `mid` · Stufe 9 · [02 · NovaCore Engine · Roadmap & Architecture](../reference/Roadmap.md)

**Voraussetzungen**  [ENG · CORE-P02d · Transaktionalen Entity Builder und Component-Lifetime-Contract entwickeln](#eng-d22f47f0) · [ENG · CORE-P05c · Typisierte ECS Queries, Read-/Write-Views und Filter implementieren](#eng-c5d59d76) · [ENG · CORE-P06a · Component Change Tracking und Mutation Epoch einführen](#eng-c5e6f6d6)

**Direkte Folgeaufgaben**  [ENG · CORE-P06c · World-lokale Entity-Hierarchie und Dirty Transform Evaluation schneiden](#eng-33dd1ef3) · [ENG · CORE-P06d · System Registry und typisierte Component-/Resource-Access-Descriptors entwickeln](#eng-fe0f3a8f) · [ENG · CORE-P06f · Generische bounded Command-/Event-/Snapshot-Übergabe definieren](#eng-b695ac21) · [ENG · CORE-P09b · Versionierte Component Serialization und Schema Migration bereitstellen](#eng-e473ac1b) · [ENG · WLD-P04b · Authored Hierarchies und Layer an CORE-Transformgraph anbinden](WLD.md#eng-b38b9832) · [ENG · WLD-P04f · Immutable WorldResource und transaktionale WorldInstance-Instanziierung schneiden](WLD.md#eng-c345af49)

**Bestand / Quellcode:** Direkte create/add/remove/destroy API ohne Deferred Mutation. Parallel iteration und Strukturänderung können Storage und Pointer invalidieren.

**Technische Umsetzung:**

- [ ] Commands mit Ziel-World/Epoch, gültiger EntityRef oder DeferredEntityToken, typisiertem Payload und OrderKey definieren. <!-- c363a3e7-f8ae-551c-be8c-906a3578b887 -->
- [ ] Pro Worker/System begrenzte Command Buffers mit eindeutiger Scope- und Payload-Ownership bereitstellen. <!-- 95722f5a-7471-5ce0-8562-6f38b10610b5 -->
- [ ] Commit-Reihenfolge, duplicate add, add/remove, modify-after-destroy, duplicate destroy und stale generation festlegen. <!-- e0d64229-7e6e-50a9-a888-c83e7e3251c4 -->
- [ ] Transaktionsgruppen mit EntityBuilder validieren und bei Fehlern vollständig verwerfen; Events erst nach Commit veröffentlichen. <!-- ef2ffe5e-856b-5395-a55c-2e383c932f6d -->
- [ ] Serial vs multi-worker Replays, Buffer Overflow, invalid token und Mutation während View iterieren als Negativtests. <!-- a303a7e3-58e7-5bf9-92e9-9889850d93e5 -->

**Abnahme:** CORE-T06/T10/T11/T21/T34; deterministische strukturelle Ergebnisse, kein Teil-Commit.

**Abhängigkeiten:** ENG · P0 | CORE-01 · CORE-P02d · Transaktionalen Entity Builder und Component-Lifetime-Contract entwickeln; ENG · P1 | CORE-03 · CORE-P05c · Typisierte ECS Queries, Read-/Write-Views und Filter implementieren; ENG · P1 | CORE-03 · CORE-P06a · Component Change Tracking und Mutation Epoch einführen

**Quellen (gepinnt; externe Kandidaten separat):**
- [`engine/include/novacore/ecs/World.hpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/include/novacore/ecs/World.hpp)
- [`engine/src/ecs/World.cpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/ecs/World.cpp)
- [`game/src/player/PlayerSpawn.cpp`](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/player/PlayerSpawn.cpp)

**Status:** geplant; keine Implementierung, neuer Test oder Hardware-/Owner-Abnahme. Audit 06.12.2026 · Engine `b1d639714f68d0d472e1cf8e9c56786522a390ef` · Game `2abcee7e51987c221c7bb60c9b6f2874d54ce116` · Game- und UI-Consumer-Pin `4957f2de14a10a8a49c74bc18d77e3904e5375bf`. Vor Umsetzung erneut abgleichen.

World Deep Dive 06.12.2026 · Ergänzung (WLD, offen):
WorldInstance candidate spawn/instantiate and unload commits, stable persistent→runtime mapping, no partial entity/shape.

**Weitere Teilschritte**

- [ ] WorldInstance candidate spawn/instantiate and unload commits, stable persistent→runtime mapping, no partial entity/shape. <!-- 4cece0ce-f22a-5993-8150-5ee76940e31e -->

`c6e89418-6e15-5369-ac66-caa2ba095334` · `Novacore` · `core-ecs` · `CORE-03` · `aaa-plan`
<!-- Nexus 7d202a10-c713-539e-bfe8-2172c06e0a8f | 2026-12-06T11:26:50.395Z | 2026-12-06T13:18:24.828Z -->

<a name="eng-33dd1ef3"></a>

## ENG · P1 | CORE-03 · CORE-P06c · World-lokale Entity-Hierarchie und Dirty Transform Evaluation schneiden

**Offen** · Priorität `mid` · Stufe 10 · [02 · NovaCore Engine · Roadmap & Architecture](../reference/Roadmap.md)

**Voraussetzungen**  [ENG · CORE-P06b · Bounded Entity Command Buffers und deterministischen Structural Commit entwickeln](#eng-c6e89418) · [ENG · CORE-P06a · Component Change Tracking und Mutation Epoch einführen](#eng-c5e6f6d6)

**Direkte Folgeaufgaben**  [STU · CORE-P10d · Entity Browser, Query Builder und Component Inspector in Studio integrieren](../../studio/tasks/CORE.md#stu-ae3351ba) · [NEM · CORE-P02e · Lokalen Player-/Camera-ECS-Consumer und Match-Spiegel auf sichere Core-Verträge migrieren](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/CORE.md#nem-d25ee22c) · [ENG · WLD-P04b · Authored Hierarchies und Layer an CORE-Transformgraph anbinden](WLD.md#eng-b38b9832) · [ENG · AUD-P06a · Listener-/Emitter-Handles und Coordinate Adapter definieren](AUD.md#eng-6347fb28)

**Bestand / Quellcode:** Kompakte TransformComponent ohne allgemeinen Parent/Child-Vertrag. Animation besitzt vorbereitete Skeleton-Hierarchie; WorldDocument besitzt authored Transform-Daten. Keine zweite Skeleton-/World-Serialisierung.

**Technische Umsetzung:**

- [ ] Local/WorldTransform, ParentReference und Revision definieren; stabile World-lokale Referenz und validierte Hierarchie. <!-- 8bb5c06d-234e-56d8-8191-7b4fdf3739b9 -->
- [ ] Cycle-/self-/cross-world-/missing-parent- und Depth-Prüfung vor Commit; klare reparent keep-local/keep-world und Destroy Policy. <!-- 0e514b33-3389-5ca1-9716-47d17d136d0d -->
- [ ] Parent-before-child Reihenfolge, Dirty Subtree und zusammengehörige Transform Publication entwickeln. <!-- 37f2cdef-f402-552e-9cdb-041aa3fefefc -->
- [ ] TRS/Affine-Vertrag einschließlich nonuniform scale und singular transform mit AST/ANM abgleichen; keine stille verlustreiche Zerlegung. <!-- a1290b61-cfb8-5e6f-bc0d-cb8307202556 -->
- [ ] MOV/PHY Character/Dynamic Authority, static authored, kinematic, camera und ANM attachment owner testen. <!-- bf92f20f-e22f-5f84-bb22-069be26c2873 -->

**Abnahme:** CORE-T12/T13/T33; Reparent/Destroy/Dirty-Propagation reproduzierbar. WORLD-Authoring folgt später.

**Abhängigkeiten:** ENG · P1 | CORE-03 · CORE-P06b · Bounded Entity Command Buffers und deterministischen Structural Commit entwickeln; ENG · P1 | CORE-03 · CORE-P06a · Component Change Tracking und Mutation Epoch einführen

**Quellen (gepinnt; externe Kandidaten separat):**
- [`engine/include/novacore/ecs/Components.hpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/include/novacore/ecs/Components.hpp)
- [`engine/include/novacore/ecs/World.hpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/include/novacore/ecs/World.hpp)
- [`engine/src/animation/Skeleton.cpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/animation/Skeleton.cpp)
- [`engine/include/novacore/world/WorldDocument.hpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/include/novacore/world/WorldDocument.hpp)

**Status:** geplant; keine Implementierung, neuer Test oder Hardware-/Owner-Abnahme. Audit 06.12.2026 · Engine `b1d639714f68d0d472e1cf8e9c56786522a390ef` · Game `2abcee7e51987c221c7bb60c9b6f2874d54ce116` · Game- und UI-Consumer-Pin `4957f2de14a10a8a49c74bc18d77e3904e5375bf`. Vor Umsetzung erneut abgleichen.

World Deep Dive 06.12.2026 · Ergänzung (WLD, offen):
WLD authored parent IDs, keep-local/world and affine/shear contracts; CORE owns evaluation and world-local identity.

**AUD-Integration (06.12.2026; offen):** Listener-/Emitter-Transform aus gültiger gemeinsamer World-/Entity-Hierarchie bereitstellen.
Kanonische Audio-Consumer: ENG · P1 | AUD-06 · AUD-P06a · Listener-/Emitter-Handles und Coordinate Adapter definieren (Task 6347fb28-e38f-5bcf-903e-d337fb2d2abe). Bestehende fachliche Ownership und Status unverändert; dies ist keine zusätzliche harte Voraussetzung für frühere Teilabnahmen.

**Weitere Teilschritte**

- [ ] WLD authored parent IDs, keep-local/world and affine/shear contracts; CORE owns evaluation and world-local identity. <!-- 2be51145-5c36-5f64-9698-646c8ae41c6a -->
- [ ] AUD-Integration: Listener-/Emitter-Transform aus gültiger gemeinsamer World-/Entity-Hierarchie bereitstellen. <!-- 41ad900e-6fc5-50eb-94fe-d42f79614416 -->

`33dd1ef3-8ea4-5e3d-b11f-757ac020c55a` · `Novacore` · `core-ecs` · `CORE-03` · `aaa-plan`
<!-- Nexus 7ee8bc78-1a26-5ee9-84b0-32d27f76b840 | 2026-12-06T11:26:50.395Z | 2026-12-06T16:09:41.713Z -->

<a name="eng-18ba151c"></a>

## ENG · P1 | CORE-04 · CORE-P07a · Gemeinsame Handle-, Borrow-, Lease- und Retirement-Konventionen definieren

**Offen** · Priorität `mid` · Stufe 4 · [02 · NovaCore Engine · Roadmap & Architecture](../reference/Roadmap.md)

**Voraussetzungen**  [ENG · CORE-P02b · Entity Generation Wrap, Slot-Kapazität und Retirement definieren](#eng-acc3677a) · [ENG · CORE-P02a · World-übergreifende Entity-Referenzen und World Epoch absichern](#eng-a709d97f)

<details><summary>17 direkte Folgeaufgaben</summary>

[ENG · GPU-Allokation, Speicherbudget und Retirement vereinheitlichen](RND.md#eng-7a184f4b) · [ENG · Typisierte Asset Handles, Revisionen und CPU-Leases entwickeln](AST.md#eng-dd651d0b) · [ENG · CORE-P07c · Bounded Tick-/Frame-/Worker Scratch und Pool-/Page-Verträge implementieren](#eng-d4d6f9a2) · [ENG · CORE-P08a · Gemeinsame Job-Fassade und enkiTS-/Taskflow-Pilot benchmarken](#eng-1832aa39) · [ENG · CORE-P08b · Job Dependencies, Scope, Cancellation und Completion sicher ausführen](#eng-a02c2206) · [ENG · CORE-P08e · Sky- und Capture-Worker an Core-Lifetime und Lane-Verträge anbinden](#eng-447ceef4) · [ENG · CORE-P06f · Generische bounded Command-/Event-/Snapshot-Übergabe definieren](#eng-b695ac21) · [ENG · CORE-P03e · ConfigRegistry Last Known Good und transaktionale Publication einführen](#eng-98b3b884) · [ENG · CORE-P06g · Gemeinsame System Graph-/Snapshot-Verträge an Fachsystem-Ports pilotieren](#eng-5f640952) · [ENG · WLD-P06d · Cell Residency und gemeinsame Asset-Leases über World-Lifecycle organisieren](WLD.md#eng-05094b47) · [NEM · AUD-P02d · Audio-World-/Life-Reset und alte Voice-Lifetimes kontrollieren](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/AUD.md#nem-7ed6d641) · [ENG · AUD-P03c · Allgemeine AudioEngine-Fassade und Null-/Offline-Backend bereitstellen](AUD.md#eng-9ef30fbf) · [ENG · AUD-P05c · Shared Audio-Clip-Cache und revisionssichere Leases anbinden](AUD.md#eng-e78a0f0c) · [ENG · AUD-P05e · Generational Voice Handles und vollständigen Playback-Lifecycle implementieren](AUD.md#eng-ce4abf24) · [ENG · AUD-P06a · Listener-/Emitter-Handles und Coordinate Adapter definieren](AUD.md#eng-6347fb28) · [ENG · STU-P03g · UI Texture Handles und Draw-Packet-Budgets für echte Preview-Ressourcen erweitern](STU.md#eng-ed2e9def) · [STU · STU-P04d · Preview-Session- und Asset-Revision-Lifetime vereinheitlichen](../../studio/tasks/STU.md#stu-1732e40b)

</details>

**Bestand / Quellcode:** ECS local index/gen, Physics world/index/gen, Renderer MeshResourceHandle, AST String IDs und ANM raw refs sind verschiedene Verträge. AST/RND behalten konkrete Resource-Ownership.

**Technische Umsetzung:**

- [ ] Handle vs StrongLease, WeakRef, BorrowedView, PersistentID und NativeHandle als typisierte Konventionen dokumentieren. <!-- f6683966-0c28-54f0-bfc4-a649019e6427 -->
- [ ] World/Resource Scope, generation/epoch, logical retirement, no new leases und tatsächliche Completion-Grenze definieren. <!-- f67d17bd-804e-502c-9a2a-f2e045a5873b -->
- [ ] CPU Job-/Snapshot-Referenzen und Revision-Swaps absichern; GPU-Fences/Timeline und Destruction bleiben RND-Owner. <!-- 9ae8e7b3-33a0-5f2a-adbc-307b2eaecc63 -->
- [ ] Bestehende AST-Leases, PHY-Handles und Render-Fence-Verträge referenzieren statt neue parallele Resource Registry zu bauen. <!-- 36924b89-08f1-501d-bdd5-fd2205368f00 -->
- [ ] Stale lease, late job, world reset, revision reload und deferred release mit Fault Injection prüfen. <!-- b6e3850f-f5f6-506f-aab4-93745b235184 -->

**Abnahme:** CORE-T01/T03/T08/T19/T20/T33; keine use-after-free oder falsche Cross-World-Zugriffe im Testprofil.

**Abhängigkeiten:** ENG · P0 | CORE-01 · CORE-P02b · Entity Generation Wrap, Slot-Kapazität und Retirement definieren; ENG · P0 | CORE-01 · CORE-P02a · World-übergreifende Entity-Referenzen und World Epoch absichern

**Quellen (gepinnt; externe Kandidaten separat):**
- [`engine/include/novacore/ecs/Entity.hpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/include/novacore/ecs/Entity.hpp)
- [`engine/include/novacore/physics/RigidBodyWorld.hpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/include/novacore/physics/RigidBodyWorld.hpp)
- [`engine/include/novacore/render/Renderer.hpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/include/novacore/render/Renderer.hpp)
- [`engine/include/novacore/assets/AssetRegistry.hpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/include/novacore/assets/AssetRegistry.hpp)

**Status:** geplant; keine Implementierung, neuer Test oder Hardware-/Owner-Abnahme. Audit 06.12.2026 · Engine `b1d639714f68d0d472e1cf8e9c56786522a390ef` · Game `2abcee7e51987c221c7bb60c9b6f2874d54ce116` · Game- und UI-Consumer-Pin `4957f2de14a10a8a49c74bc18d77e3904e5375bf`. Vor Umsetzung erneut abgleichen.

World Deep Dive 06.12.2026 · Ergänzung (WLD, offen):
World/cell/mesh BVH leases and epoch/revision-safe retirement; GPU completion remains RND.

**AUD-Integration (06.12.2026; offen):** Audio Voice/Emitter/Asset-/DSP-Tail-Handles und Retirement-Scopes in gemeinsamen Lifetime-Vertrag aufnehmen.
Kanonische Audio-Consumer: NEM · P0 | AUD-01 · AUD-P02d · Audio-World-/Life-Reset und alte Voice-Lifetimes kontrollieren (Task 7ed6d641-5b82-550e-86a3-3dbaa6d6e257), ENG · P0 | AUD-02 · AUD-P03c · Allgemeine AudioEngine-Fassade und Null-/Offline-Backend bereitstellen (Task 9ef30fbf-447b-532b-94b1-aa47eaed69c6), ENG · P1 | AUD-04 · AUD-P05c · Shared Audio-Clip-Cache und revisionssichere Leases anbinden (Task e78a0f0c-6ffa-5d06-a954-9a939c92ab09), ENG · P1 | AUD-05 · AUD-P05e · Generational Voice Handles und vollständigen Playback-Lifecycle implementieren (Task ce4abf24-7c72-5232-94a9-4e1ee20920a0), ENG · P1 | AUD-06 · AUD-P06a · Listener-/Emitter-Handles und Coordinate Adapter definieren (Task 6347fb28-e38f-5bcf-903e-d337fb2d2abe). Bestehende fachliche Ownership und Status unverändert; dies ist keine zusätzliche harte Voraussetzung für frühere Teilabnahmen.

**STU-Integration · 07.12.2026:** Generational Preview/Viewport/Texture Handles, leases und retirement mit tatsächlicher CPU/GPU completion; keine Freigabe über Framecounter-Vermutung.
Gemeinsame STU-Aufgabe: STU · P1 · STU-04 · STU-P04d · Preview-Session- und Asset-Revision-Lifetime vereinheitlichen (native ID `1732e40b-ec8a-5d7d-8dbf-76ab85e59713`). Bestehender Fach-Scope und Status bleiben erhalten.

**Weitere Teilschritte**

- [ ] World/cell/mesh BVH leases and epoch/revision-safe retirement; GPU completion remains RND. <!-- 5d324c4f-9761-59f9-b29b-3c7f867a736b -->
- [ ] AUD-Integration: Audio Voice/Emitter/Asset-/DSP-Tail-Handles und Retirement-Scopes in gemeinsamen Lifetime-Vertrag aufnehmen. <!-- c2b07cd3-24e2-537f-a712-7b86513ca238 -->
- [ ] Generational Preview/Viewport/Texture Handles, leases und retirement mit tatsächlicher CPU/GPU completion; keine Freigabe über Framecounter-Vermutung. <!-- c7eeffcb-8d8b-5b12-b695-f6212f3b5a21 -->

`18ba151c-d1b9-5919-8cbb-3105fe1e53f5` · `Novacore` · `core-ecs` · `CORE-04` · `aaa-plan`
<!-- Nexus e23d78d6-d1ff-5593-b773-467514e5e376 | 2026-12-06T11:26:50.395Z | 2026-12-07T09:36:04.950Z -->

<a name="eng-68e98823"></a>

## ENG · P1 | CORE-04 · CORE-P07b · CPU Memory Domains und Tracking Resource als gemeinsame Basis etablieren

**Offen** · Priorität `mid` · Stufe 2 · [02 · NovaCore Engine · Roadmap & Architecture](../reference/Roadmap.md)

**Voraussetzungen**  [ENG · CORE-P01a · Core-/ECS-Baseline und Contract-Fixtures erfassen](#eng-7a8bd1fd)

**Direkte Folgeaufgaben**  [ENG · SRV-P08a · Server Memory Scope, Allocator-Budgets und High-Water Telemetrie definieren](SRV.md#eng-612691ea) · [ENG · CORE-P07c · Bounded Tick-/Frame-/Worker Scratch und Pool-/Page-Verträge implementieren](#eng-d4d6f9a2) · [ENG · CORE-P08a · Gemeinsame Job-Fassade und enkiTS-/Taskflow-Pilot benchmarken](#eng-1832aa39) · [ENG · CORE-P10b · Gemeinsame Trace-/Metrics-API und CPU Critical Path messen](#eng-1fb8628e) · [STU · CORE-P10e · Memory Inspector, Job Timeline und System Graph in Diagnostics integrieren](../../studio/tasks/CORE.md#stu-5efcc7e3) · [ENG · AUD-P05c · Shared Audio-Clip-Cache und revisionssichere Leases anbinden](AUD.md#eng-e78a0f0c)

**Bestand / Quellcode:** Keine allgemeine CPU Memory Resource im untersuchten Core; Jolt verwendet 8 MiB TempAllocator mit Malloc-Fallback; RND VMA optional nur Staging. Bestehende Subsystembudgets bleiben fachlich getrennt.

**Technische Umsetzung:**

- [ ] Persistent/Asset/World/Match/Frame/Tick/Worker-Domains und Ownership festlegen; CPU/VRAM separat messen. <!-- 7942c247-fac3-5524-a1d6-26e8f0553669 -->
- [ ] std::pmr::memory_resource-basierte Tracking Resource mit alignment, current/peak bytes, allocations und domain tags evaluieren. <!-- 8cf08304-8275-5e70-b9bb-27b9fa16d356 -->
- [ ] Bounded upstream und explizite Capacity/OOM/Fallback-Policy; keine versteckte unbegrenzte Allocation. <!-- 760ac5a7-5d18-5d27-9350-795a9bc82f9f -->
- [ ] Per-worker counters und Aggregation ohne Hot-Path-Logger; RSS/PSS und Allocator-Metriken nicht gleichsetzen. <!-- 38c9d319-8ec8-580c-8eb2-447bc758e1b3 -->
- [ ] Baseline an ECS, Query Scratch und Actor Pose sowie Server Memory Scope anbinden, Abweichungen dokumentieren. <!-- 8638aaaa-9383-5911-8add-8401876c64bb -->

**Abnahme:** CORE-T21/T22; Memory-Domain-Counters nachvollziehbar und Kapazitätsfehler testbar.

**Abhängigkeiten:** ENG · P0 | CORE-00 · CORE-P01a · Core-/ECS-Baseline und Contract-Fixtures erfassen

**Quellen (gepinnt; externe Kandidaten separat):**
- [`engine/src/physics/RigidBodyWorld.cpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/physics/RigidBodyWorld.cpp)
- [`cmake/VmaStaging.cmake`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/cmake/VmaStaging.cmake)
- [`engine/include/novacore/render/Renderer.hpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/include/novacore/render/Renderer.hpp)
- [`game/include/nemisis/GameApp.hpp`](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/include/nemisis/GameApp.hpp)

**Status:** geplant; keine Implementierung, neuer Test oder Hardware-/Owner-Abnahme. Audit 06.12.2026 · Engine `b1d639714f68d0d472e1cf8e9c56786522a390ef` · Game `2abcee7e51987c221c7bb60c9b6f2874d54ce116` · Game- und UI-Consumer-Pin `4957f2de14a10a8a49c74bc18d77e3904e5375bf`. Vor Umsetzung erneut abgleichen.

**AUD-Integration (06.12.2026; offen):** Resident Clips, Decoder, Mix Scratch und DSP Tail Memory als getrennte CPU-Domänen messen.
Kanonische Audio-Consumer: ENG · P1 | AUD-04 · AUD-P05c · Shared Audio-Clip-Cache und revisionssichere Leases anbinden (Task e78a0f0c-6ffa-5d06-a954-9a939c92ab09). Bestehende fachliche Ownership und Status unverändert; dies ist keine zusätzliche harte Voraussetzung für frühere Teilabnahmen.

**Weitere Teilschritte**

- [ ] AUD-Integration: Resident Clips, Decoder, Mix Scratch und DSP Tail Memory als getrennte CPU-Domänen messen. <!-- 736eecd3-0565-512d-811a-9776b60bf26e -->

`68e98823-cbec-52ac-aebb-7273f43cb82c` · `Novacore` · `core-ecs` · `CORE-04` · `aaa-plan`
<!-- Nexus 21c1b8c6-7c6e-5729-ad26-e41994f5a6da | 2026-12-06T11:26:50.395Z | 2026-12-06T16:09:41.713Z -->

<a name="eng-d4d6f9a2"></a>

## ENG · P1 | CORE-04 · CORE-P07c · Bounded Tick-/Frame-/Worker Scratch und Pool-/Page-Verträge implementieren

**Offen** · Priorität `mid` · Stufe 5 · [02 · NovaCore Engine · Roadmap & Architecture](../reference/Roadmap.md)

**Voraussetzungen**  [ENG · CORE-P07b · CPU Memory Domains und Tracking Resource als gemeinsame Basis etablieren](#eng-68e98823) · [ENG · CORE-P07a · Gemeinsame Handle-, Borrow-, Lease- und Retirement-Konventionen definieren](#eng-18ba151c)

**Direkte Folgeaufgaben**  [ENG · Physics Hot Data, Query Scratch und Batch-Queries benchmarken](PHY.md#eng-5fbcd0c4) · [ENG · SRV-P08a · Server Memory Scope, Allocator-Budgets und High-Water Telemetrie definieren](SRV.md#eng-612691ea) · [ENG · ANM-P08b · Pose Scratch, vorbereitete Indices und Dirty Subtree Evaluation benchmarken](ANM.md#eng-2dd29127) · [ENG · CORE-P08b · Job Dependencies, Scope, Cancellation und Completion sicher ausführen](#eng-a02c2206) · [ENG · CORE-P06e · System Graph Execution, Parallel Batches und deterministischen Publish-Vertrag implementieren](#eng-9f23abff) · [ENG · AUD-P04c · Bounded Audio Command Queue und Echtzeit-Ownership umsetzen](AUD.md#eng-0e6f016a)

**Bestand / Quellcode:** Pose, Physics und Net nutzen spezialisierte Vectors und Scratch. Core soll gemeinsame CPU-Lifetimes bereitstellen; konkrete Payloads bleiben bei Fachsystemen.

**Technische Umsetzung:**

- [ ] Monotonic/Bump Arena, Pool Resource und alignment/overflow-checked Allocation für konkrete kurzlebige Workloads testen. <!-- eeb70532-30d5-57c5-98f8-8ae517f10054 -->
- [ ] Destruktoren nicht trivialer Objekte vor Reset aufrufen oder trivial-only Arena explizit erzwingen. <!-- a6b3f087-ea7f-56cf-b984-8bc1006446be -->
- [ ] Per-worker unsynchronized resources nur unter exklusiver Ownership; Scope Reset erst nach Job Completion. <!-- f7bb2bfd-d5ac-5aeb-b037-8d80e3a37e20 -->
- [ ] Tick/Frame/World Lifetime, ring reuse und High-Water budget dokumentieren; keine pauschale Heap-Ersetzung. <!-- 7fca2c61-e7d6-5e75-936c-eb5fb8915721 -->
- [ ] ASan/UBSan, Fault Injection, alignment, zero/oversize, OOM, fallback und Reset-Leak testen; mimalloc optional nach gemessener Heap-Konkurrenz vergleichen. <!-- a45daff8-8749-50ee-aa12-0fef00f77229 -->

**Abnahme:** CORE-T07/T21/T22; keine ungeplanten Heap-Fallbacks im vereinbarten Normalprofil. Memory Peaks gemessen, nicht angenommen.

**Abhängigkeiten:** ENG · P1 | CORE-04 · CORE-P07b · CPU Memory Domains und Tracking Resource als gemeinsame Basis etablieren; ENG · P1 | CORE-04 · CORE-P07a · Gemeinsame Handle-, Borrow-, Lease- und Retirement-Konventionen definieren

**Quellen (gepinnt; externe Kandidaten separat):**
- [`engine/src/physics/RigidBodyWorld.cpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/physics/RigidBodyWorld.cpp)
- [`engine/src/animation/AnimationRuntime.cpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/animation/AnimationRuntime.cpp)
- [Referenz](https://github.com/microsoft/mimalloc)

**Status:** geplant; keine Implementierung, neuer Test oder Hardware-/Owner-Abnahme. Audit 06.12.2026 · Engine `b1d639714f68d0d472e1cf8e9c56786522a390ef` · Game `2abcee7e51987c221c7bb60c9b6f2874d54ce116` · Game- und UI-Consumer-Pin `4957f2de14a10a8a49c74bc18d77e3904e5375bf`. Vor Umsetzung erneut abgleichen.

**AUD-Integration (06.12.2026; offen):** Vorallokierte Audio Scratch-/Command-Budgets als eigenen zeitkritischen Scope vorsehen.
Kanonische Audio-Consumer: ENG · P0 | AUD-03 · AUD-P04c · Bounded Audio Command Queue und Echtzeit-Ownership umsetzen (Task 0e6f016a-fc0f-521a-95a7-eb4eb77ef44e). Bestehende fachliche Ownership und Status unverändert; dies ist keine zusätzliche harte Voraussetzung für frühere Teilabnahmen.

**Weitere Teilschritte**

- [ ] AUD-Integration: Vorallokierte Audio Scratch-/Command-Budgets als eigenen zeitkritischen Scope vorsehen. <!-- 11b6e704-d271-5e40-8494-e66d7a6d875b -->

`d4d6f9a2-bfcb-5315-9a06-cead96a07d37` · `Novacore` · `core-ecs` · `CORE-04` · `aaa-plan`
<!-- Nexus 210728bd-0591-56e7-96b5-dfdda61c6bcb | 2026-12-06T11:26:50.395Z | 2026-12-06T16:09:41.713Z -->

<a name="eng-1832aa39"></a>

## ENG · P1 | CORE-05 · CORE-P08a · Gemeinsame Job-Fassade und enkiTS-/Taskflow-Pilot benchmarken

**Offen** · Priorität `mid` · Stufe 5 · [02 · NovaCore Engine · Roadmap & Architecture](../reference/Roadmap.md)

**Voraussetzungen**  [ENG · CORE-P01a · Core-/ECS-Baseline und Contract-Fixtures erfassen](#eng-7a8bd1fd) · [ENG · CORE-P07a · Gemeinsame Handle-, Borrow-, Lease- und Retirement-Konventionen definieren](#eng-18ba151c) · [ENG · CORE-P07b · CPU Memory Domains und Tracking Resource als gemeinsame Basis etablieren](#eng-68e98823)

**Direkte Folgeaufgaben**  [ENG · CORE-P08b · Job Dependencies, Scope, Cancellation und Completion sicher ausführen](#eng-a02c2206) · [ENG · CORE-P10a · Core-/ECS-Buildgrenzen und öffentliche Backend-Fassade vorbereiten](#eng-6a0def20) · [ENG · AUD-P08b · Budgetierte Direct Sound-/Occlusion-Queries außerhalb des Audio-Pfads entwickeln](AUD.md#eng-de2be121)

**Bestand / Quellcode:** Spezialisierte std::jthread, std::async, Capture-Thread und SingleThreaded Jolt vorhanden; kein allgemeiner Scheduler nachgewiesen. enkiTS erster Kandidat, Taskflow Vergleich.

**Technische Umsetzung:**

- [ ] Kleine JobScheduler API mit generational JobHandle, JobDesc/priority/lane/scope und serial deterministic reference definieren. <!-- 3e428745-6025-56a4-b2e0-5f819dae8339 -->
- [ ] Pinbare enkiTS-/Taskflow-Kandidaten nach Lizenz, Plattform/SDK, Dependency/Thread-Affinity, Shutdown und Memory prüfen. <!-- d059378d-bb75-51e8-a8d8-269bfb1ed7c3 -->
- [ ] ParallelFor mit grain size, WorkerContext, disjunkten Batch Outputs und Work-Stealing evaluieren. <!-- e26112a9-b0b6-53f9-a75a-d2db0e97b5c1 -->
- [ ] Scheduling Overhead, queue wait, critical path, worker utilization, oversubscription und false sharing benchmarken. <!-- 63222e50-38c7-5587-8354-5e4aa590b9e8 -->
- [ ] Ein Backend auswählen, private Adaptergrenze behalten; keine zwei dauerhaft aktiven allgemeinen Worker Pools und kein Jolt-Umschalten. <!-- c71511b0-e02d-5bb0-a036-aa4beeeb118c -->

**Abnahme:** CORE-T18/T19/T20/T34; reproduzierbarer Vergleich und Decision Record; Bibliothek noch nicht gewählt.

**Abhängigkeiten:** ENG · P0 | CORE-00 · CORE-P01a · Core-/ECS-Baseline und Contract-Fixtures erfassen; ENG · P1 | CORE-04 · CORE-P07a · Gemeinsame Handle-, Borrow-, Lease- und Retirement-Konventionen definieren; ENG · P1 | CORE-04 · CORE-P07b · CPU Memory Domains und Tracking Resource als gemeinsame Basis etablieren

**Quellen (gepinnt; externe Kandidaten separat):**
- [`game/src/GameApp.cpp`](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/GameApp.cpp)
- [`engine/src/render/VulkanMaterialTextures.cpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/render/VulkanMaterialTextures.cpp)
- [`engine/src/render/VulkanFrameCapture.hpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/render/VulkanFrameCapture.hpp)
- [`engine/src/physics/RigidBodyWorld.cpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/physics/RigidBodyWorld.cpp)
- [Referenz](https://github.com/dougbinks/enkiTS)
- [Referenz](https://github.com/taskflow/taskflow)

**Status:** geplant; keine Implementierung, neuer Test oder Hardware-/Owner-Abnahme. Audit 06.12.2026 · Engine `b1d639714f68d0d472e1cf8e9c56786522a390ef` · Game `2abcee7e51987c221c7bb60c9b6f2874d54ce116` · Game- und UI-Consumer-Pin `4957f2de14a10a8a49c74bc18d77e3904e5375bf`. Vor Umsetzung erneut abgleichen.

**AUD-Integration (06.12.2026; offen):** Background Decode und Acoustic Jobs über gemeinsamen Scheduler; Device Callback bleibt backendgebunden.
Kanonische Audio-Consumer: ENG · P1 | AUD-08 · AUD-P08b · Budgetierte Direct Sound-/Occlusion-Queries außerhalb des Audio-Pfads entwickeln (Task de2be121-a20a-5f83-93e2-2808f0f69af5). Bestehende fachliche Ownership und Status unverändert; dies ist keine zusätzliche harte Voraussetzung für frühere Teilabnahmen.

**Weitere Teilschritte**

- [ ] AUD-Integration: Background Decode und Acoustic Jobs über gemeinsamen Scheduler; Device Callback bleibt backendgebunden. <!-- 9637b3bd-69da-52b5-a82a-be197bc2fd1a -->

`1832aa39-5b93-5fd0-83bb-9dd69227d8d9` · `Novacore` · `core-ecs` · `CORE-05` · `aaa-plan`
<!-- Nexus 103f0b24-6cca-5456-84b3-b6d5b8845504 | 2026-12-06T11:26:50.395Z | 2026-12-06T16:09:41.713Z -->

<a name="eng-a02c2206"></a>

## ENG · P1 | CORE-05 · CORE-P08b · Job Dependencies, Scope, Cancellation und Completion sicher ausführen

**Offen** · Priorität `mid` · Stufe 6 · [02 · NovaCore Engine · Roadmap & Architecture](../reference/Roadmap.md)

**Voraussetzungen**  [ENG · CORE-P08a · Gemeinsame Job-Fassade und enkiTS-/Taskflow-Pilot benchmarken](#eng-1832aa39) · [ENG · CORE-P07c · Bounded Tick-/Frame-/Worker Scratch und Pool-/Page-Verträge implementieren](#eng-d4d6f9a2) · [ENG · CORE-P07a · Gemeinsame Handle-, Borrow-, Lease- und Retirement-Konventionen definieren](#eng-18ba151c)

**Direkte Folgeaufgaben**  [ENG · PHY-P09 · Thread-sichere Jolt Contact Capture und Job-System-Integration](PHY.md#eng-ad0bb793) · [ENG · SRV-P08b · Single-writer Server Job- und Snapshot-Publish-Vertrag evaluieren](SRV.md#eng-fede2200) · [ENG · ANM-P08d · Actor-basierte Animation Jobs an gemeinsamen Core-Scheduler anbinden](ANM.md#eng-57ac8d86) · [ENG · CORE-P08c · Critical/Background/IO-Lanes und Thread-Affinity trennen](#eng-b9b59ae3) · [ENG · CORE-P06d · System Registry und typisierte Component-/Resource-Access-Descriptors entwickeln](#eng-fe0f3a8f) · [ENG · CORE-P06f · Generische bounded Command-/Event-/Snapshot-Übergabe definieren](#eng-b695ac21) · [ENG · CORE-P04d · Runtime Service Registry und Startup-/Shutdown-Dependencies organisieren](#eng-c076a1cd) · [ENG · CORE-P10b · Gemeinsame Trace-/Metrics-API und CPU Critical Path messen](#eng-1fb8628e) · [STU · STU-P04c · Cancellable Preview Request Service über AST und CORE aufbauen](../../studio/tasks/STU.md#stu-30e0c0f1)

**Bestand / Quellcode:** Worker-Lifetimes sind bisher individuell; Capture backpressure, asset release/acquire+join und sky future warten. Allgemeine Abhängigkeiten, stale publication und failure paths fehlen.

**Technische Umsetzung:**

- [ ] Dependency DAG, cycle/missing-predecessor detection, Fence/Completion und Ready Queue definieren; keine blockierenden nested waits im gesättigten Pool. <!-- 992421eb-bff2-5fcd-9dc8-5a362682734a -->
- [ ] Frame/Tick/World/Match/Asset/Application Scope samt Stop-/Drain-Regel und cooperative cancellation einführen. <!-- bbbc677b-d9f9-50fc-84f2-9b1d3c215143 -->
- [ ] Immutable Input-Leases und getrennte Result-Payloads verwenden; stale revision/generation bei Publication ablehnen. <!-- aec34645-4e9f-5297-b08a-e89b6e55c1ae -->
- [ ] Job Error/exception/timeout differenzieren; bounded queue/bytebudget, priority/fairness und failure propagation festlegen. <!-- 3d341589-97b8-5774-b6ee-53c1e39c5c17 -->
- [ ] Cancel-before-start, during work, failure chain, scope destruction, stop race, queue saturation und deadlock-Fixtures unter TSan prüfen. <!-- c5985dce-625e-5e9c-9e40-0ada08a35386 -->

**Abnahme:** CORE-T18/T19/T20/T21/T34; keine unkontrollierten Wait-Zyklen oder Zugriffe nach Freigabe.

**Abhängigkeiten:** ENG · P1 | CORE-05 · CORE-P08a · Gemeinsame Job-Fassade und enkiTS-/Taskflow-Pilot benchmarken; ENG · P1 | CORE-04 · CORE-P07c · Bounded Tick-/Frame-/Worker Scratch und Pool-/Page-Verträge implementieren; ENG · P1 | CORE-04 · CORE-P07a · Gemeinsame Handle-, Borrow-, Lease- und Retirement-Konventionen definieren

**Quellen (gepinnt; externe Kandidaten separat):**
- [`game/include/nemisis/GameApp.hpp`](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/include/nemisis/GameApp.hpp)
- [`game/src/GameApp.cpp`](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/GameApp.cpp)
- [`engine/src/render/VulkanMaterialTextures.cpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/render/VulkanMaterialTextures.cpp)
- [`engine/src/render/VulkanFrameCapture.hpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/render/VulkanFrameCapture.hpp)

**Status:** geplant; keine Implementierung, neuer Test oder Hardware-/Owner-Abnahme. Audit 06.12.2026 · Engine `b1d639714f68d0d472e1cf8e9c56786522a390ef` · Game `2abcee7e51987c221c7bb60c9b6f2874d54ce116` · Game- und UI-Consumer-Pin `4957f2de14a10a8a49c74bc18d77e3904e5375bf`. Vor Umsetzung erneut abgleichen.

**STU-Integration · 07.12.2026:** Editor Preview/Import/Thumbnail Jobs mit request generation, scope, cancellation und thread-affine GPU publication.
Gemeinsame STU-Aufgabe: STU · P1 · STU-04 · STU-P04c · Cancellable Preview Request Service über AST und CORE aufbauen (native ID `30e0c0f1-0381-50f6-bfef-92f52a981f71`). Bestehender Fach-Scope und Status bleiben erhalten.

**Weitere Teilschritte**

- [ ] Editor Preview/Import/Thumbnail Jobs mit request generation, scope, cancellation und thread-affine GPU publication. <!-- f41ef973-e84a-5c0d-9ad4-09e042068ce8 -->

`a02c2206-15cd-5339-8688-10fd26baed92` · `Novacore` · `core-ecs` · `CORE-05` · `aaa-plan`
<!-- Nexus d1453983-9464-5d69-800b-d29d4a812230 | 2026-12-06T11:26:50.395Z | 2026-12-07T09:36:04.950Z -->

<a name="eng-b9b59ae3"></a>

## ENG · P1 | CORE-05 · CORE-P08c · Critical/Background/IO-Lanes und Thread-Affinity trennen

**Offen** · Priorität `mid` · Stufe 7 · [02 · NovaCore Engine · Roadmap & Architecture](../reference/Roadmap.md)

**Voraussetzungen**  [ENG · CORE-P08b · Job Dependencies, Scope, Cancellation und Completion sicher ausführen](#eng-a02c2206)

<details><summary>12 direkte Folgeaufgaben</summary>

[ENG · Asset-Streamer mit I/O, Decode und Residency verbinden](RND.md#eng-94def849) · [ENG · Bounded VFS und asynchrones Range-Read-Interface entwickeln](AST.md#eng-6abdf634) · [ENG · PHY-P09 · Thread-sichere Jolt Contact Capture und Job-System-Integration](PHY.md#eng-ad0bb793) · [ENG · ANM-P08d · Actor-basierte Animation Jobs an gemeinsamen Core-Scheduler anbinden](ANM.md#eng-57ac8d86) · [NEM · CORE-P08d · Bestehenden Asset-jthread als gemeinsamen Job-/IO-Consumer pilotieren](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/CORE.md#nem-494bd76f) · [ENG · CORE-P08e · Sky- und Capture-Worker an Core-Lifetime und Lane-Verträge anbinden](#eng-447ceef4) · [ENG · CORE-P06e · System Graph Execution, Parallel Batches und deterministischen Publish-Vertrag implementieren](#eng-9f23abff) · [ENG · WLD-P06c · World Cell Relevance und Prefetch als AST-Streaming-Consumer entwickeln](WLD.md#eng-cf7064da) · [ENG · AUD-P04c · Bounded Audio Command Queue und Echtzeit-Ownership umsetzen](AUD.md#eng-0e6f016a) · [ENG · AUD-P08b · Budgetierte Direct Sound-/Occlusion-Queries außerhalb des Audio-Pfads entwickeln](AUD.md#eng-de2be121) · [ENG · AUD-P09a · Bounded Audio Streaming und Decoder Ring Buffers integrieren](AUD.md#eng-d7425744) · [STU · STU-P04c · Cancellable Preview Request Service über AST und CORE aufbauen](../../studio/tasks/STU.md#stu-30e0c0f1)

</details>

**Bestand / Quellcode:** Blocking IO kann kritische Worker belegen. FrameCapture wartet absichtlich auf freien Buffer; keine Verlustfreiheit für normalen Gameplay-Frame versprechen. Platform/Renderer besitzen eigene Thread-Affinity.

**Technische Umsetzung:**

- [ ] Simulation Critical, Presentation Critical, Background CPU, Blocking IO und Thread-affine Lanes mit Budgets festlegen. <!-- 29b17aa3-b4e0-55f6-ae37-b71870e3c98c -->
- [ ] Hardware-/Worker-Zahl und nested external pools begrenzen; Queue Age und Deadline messen. <!-- 0ac04d7b-51fe-58b2-9251-8eaac980c472 -->
- [ ] Blocking IO mit separater begrenzter Ausführung und Backpressure; Shutdown-Waits und sichere IO-Cancellation definieren. <!-- b960666d-e65a-547f-ac53-6082e9bc45eb -->
- [ ] Main/Render-thread pinned work und Publication Queue, kein Vulkan-/Window-Call aus beliebigem Worker. <!-- 60bf4bee-6fc8-5c1c-9179-4b5a947cc807 -->
- [ ] Capture/Slow Disk, große CPU-Imports und critical jobs gleichzeitig testen; Priority Inversion und starvation kontrollieren. <!-- 050f98f2-0f37-50cb-ab4d-a8d57d6263a5 -->

**Abnahme:** CORE-T19/T20/T21/T34; kritische Jobs bleiben innerhalb nachgewiesener Budgetgrenzen, Capture-Policy unverändert.

**Abhängigkeiten:** ENG · P1 | CORE-05 · CORE-P08b · Job Dependencies, Scope, Cancellation und Completion sicher ausführen

**Quellen (gepinnt; externe Kandidaten separat):**
- [`engine/src/render/VulkanFrameCapture.hpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/render/VulkanFrameCapture.hpp)
- [`engine/src/render/VulkanMaterialTextures.cpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/render/VulkanMaterialTextures.cpp)
- [`game/src/GameApp.cpp`](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/GameApp.cpp)

**Status:** geplant; keine Implementierung, neuer Test oder Hardware-/Owner-Abnahme. Audit 06.12.2026 · Engine `b1d639714f68d0d472e1cf8e9c56786522a390ef` · Game `2abcee7e51987c221c7bb60c9b6f2874d54ce116` · Game- und UI-Consumer-Pin `4957f2de14a10a8a49c74bc18d77e3904e5375bf`. Vor Umsetzung erneut abgleichen.

**AUD-Integration (06.12.2026; offen):** Blocking Audio IO/Decode und Acoustic Worker außerhalb kritischer Simulation und Audio Callback planen.
Kanonische Audio-Consumer: ENG · P0 | AUD-03 · AUD-P04c · Bounded Audio Command Queue und Echtzeit-Ownership umsetzen (Task 0e6f016a-fc0f-521a-95a7-eb4eb77ef44e), ENG · P1 | AUD-08 · AUD-P08b · Budgetierte Direct Sound-/Occlusion-Queries außerhalb des Audio-Pfads entwickeln (Task de2be121-a20a-5f83-93e2-2808f0f69af5), ENG · P1 | AUD-09 · AUD-P09a · Bounded Audio Streaming und Decoder Ring Buffers integrieren (Task d7425744-92b5-53c3-b400-c8f8e9827d04). Bestehende fachliche Ownership und Status unverändert; dies ist keine zusätzliche harte Voraussetzung für frühere Teilabnahmen.

**STU-Integration · 07.12.2026:** Editor IO/import/decode in Background-/IO-Lanes, GPU-affine registration und UI responsive; keine blocking import im Widget.
Gemeinsame STU-Aufgabe: STU · P1 · STU-04 · STU-P04c · Cancellable Preview Request Service über AST und CORE aufbauen (native ID `30e0c0f1-0381-50f6-bfef-92f52a981f71`). Bestehender Fach-Scope und Status bleiben erhalten.

**Weitere Teilschritte**

- [ ] AUD-Integration: Blocking Audio IO/Decode und Acoustic Worker außerhalb kritischer Simulation und Audio Callback planen. <!-- 1d1e6358-8bd7-5ba6-9fd6-85d690795632 -->
- [ ] Editor IO/import/decode in Background-/IO-Lanes, GPU-affine registration und UI responsive; keine blocking import im Widget. <!-- ba62faf2-b3a0-55f5-8005-f59ffa314a17 -->

`b9b59ae3-c0d1-50b4-98cb-1dc51a72426f` · `Novacore` · `core-ecs` · `CORE-05` · `aaa-plan`
<!-- Nexus 97f0e37d-aae6-5124-9392-3951fedb6f23 | 2026-12-06T11:26:50.395Z | 2026-12-07T09:36:04.950Z -->

<a name="eng-447ceef4"></a>

## ENG · P1 | CORE-05 · CORE-P08e · Sky- und Capture-Worker an Core-Lifetime und Lane-Verträge anbinden

**Offen** · Priorität `mid` · Stufe 8 · [02 · NovaCore Engine · Roadmap & Architecture](../reference/Roadmap.md)

**Voraussetzungen**  [ENG · CORE-P08c · Critical/Background/IO-Lanes und Thread-Affinity trennen](#eng-b9b59ae3) · [ENG · CORE-P07a · Gemeinsame Handle-, Borrow-, Lease- und Retirement-Konventionen definieren](#eng-18ba151c)

**Direkte Folgeaufgaben**  [ENG · CORE-P01c · Core-/ECS-Contract, Benchmark, Sanitizer und SDK-Acceptance durchführen](#eng-ca416fc3)

**Bestand / Quellcode:** VulkanMaterialTextures::skyJob nutzt std::async mit immutable Source, stale Future discard und wait beim Cleanup. VulkanFrameCapture hat bounded Staging Buffer, Writer und verlustfreie Backpressure.

**Technische Umsetzung:**

- [ ] Vorhandene Sky-Job- und Capture-Buffer-Ownership mit RND dokumentieren; GPU-Completion bleibt beim Renderer. <!-- ce080bb1-fad7-5fb6-95d3-5481c9ad9371 -->
- [ ] Sky-CPU-Generierung als Background Job pilotieren, stale source/revision, Cancellation und Result Commit testen. <!-- 7bf08526-96d9-5712-9c9b-136bfa7f7717 -->
- [ ] Capture Writer als bounded Blocking IO behandeln; nicht blind in Critical Pool verschieben; ordinale/Verlustfrei-Policy erhalten. <!-- 036cb1e8-d94c-5a08-a30e-8dd5b35e2a7e -->
- [ ] Worker Shutdown vor Freigabe der Buffer/Device-Ressourcen sicherstellen, Device-Loss/slow disk/failed write testen. <!-- 03d7e09d-9dc0-5c17-a02e-31ac270850a5 -->
- [ ] Critical Path, GPU/CPU-Zeiten, queue pressure und bestehende Capture-Verträge vergleichen; bei fehlendem Nutzen spezialisierte Implementierung behalten. <!-- cf498cd4-2c4d-5cd2-b9c0-787104161990 -->

**Abnahme:** CORE-T19/T20/T21; keine stale resource publication, keine Änderung des Capture-Ergebnisvertrags.

**Abhängigkeiten:** ENG · P1 | CORE-05 · CORE-P08c · Critical/Background/IO-Lanes und Thread-Affinity trennen; ENG · P1 | CORE-04 · CORE-P07a · Gemeinsame Handle-, Borrow-, Lease- und Retirement-Konventionen definieren

**Quellen (gepinnt; externe Kandidaten separat):**
- [`engine/src/render/VulkanMaterialTextures.cpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/render/VulkanMaterialTextures.cpp)
- [`engine/src/render/VulkanFrameCapture.hpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/render/VulkanFrameCapture.hpp)
- [`engine/include/novacore/render/Renderer.hpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/include/novacore/render/Renderer.hpp)

**Status:** geplant; keine Implementierung, neuer Test oder Hardware-/Owner-Abnahme. Audit 06.12.2026 · Engine `b1d639714f68d0d472e1cf8e9c56786522a390ef` · Game `2abcee7e51987c221c7bb60c9b6f2874d54ce116` · Game- und UI-Consumer-Pin `4957f2de14a10a8a49c74bc18d77e3904e5375bf`. Vor Umsetzung erneut abgleichen.

`447ceef4-27d4-5d3f-ae8a-44837e457ef2` · `Novacore` · `core-ecs` · `CORE-05` · `aaa-plan`
<!-- Nexus b04788d9-f2fe-5e1a-9981-d1d066f2acdc | 2026-12-06T11:26:50.395Z | 2026-12-06T11:26:50.395Z -->

<a name="eng-fe0f3a8f"></a>

## ENG · P1 | CORE-06 · CORE-P06d · System Registry und typisierte Component-/Resource-Access-Descriptors entwickeln

**Offen** · Priorität `mid` · Stufe 10 · [02 · NovaCore Engine · Roadmap & Architecture](../reference/Roadmap.md)

**Voraussetzungen**  [ENG · CORE-P05c · Typisierte ECS Queries, Read-/Write-Views und Filter implementieren](#eng-c5d59d76) · [ENG · CORE-P06b · Bounded Entity Command Buffers und deterministischen Structural Commit entwickeln](#eng-c6e89418) · [ENG · CORE-P08b · Job Dependencies, Scope, Cancellation und Completion sicher ausführen](#eng-a02c2206)

**Direkte Folgeaufgaben**  [ENG · CORE-P06e · System Graph Execution, Parallel Batches und deterministischen Publish-Vertrag implementieren](#eng-9f23abff) · [STU · CORE-P10e · Memory Inspector, Job Timeline und System Graph in Diagnostics integrieren](../../studio/tasks/CORE.md#stu-5efcc7e3)

**Bestand / Quellcode:** ECS kennt keine Systems; GameApp/MatchArena rufen konkrete Systeme direkt auf. SRV besitzt autoritative Tick-Phasen, GPL Semantik; CORE definiert allgemeine Infrastruktur.

**Technische Umsetzung:**

- [ ] SystemDescriptor mit SystemId, Phase, read/write Components, ResourceAccess, Dependencies, ThreadAffinity und ExecutionPolicy definieren. <!-- 438934dd-5405-57c8-a9cc-9560dfa4b708 -->
- [ ] Registry/Graph-Compilation mit Cycle-, missing-system/type- und phase validation, kein Runtime-String-Parsing je Tick. <!-- 670117e5-1845-5923-b2ce-4e9bf91fc61e -->
- [ ] Read/read erlauben; read/write und write/write nur bei definierter Synchronisierung oder disjunktem Zugriff; structural mutation deferred. <!-- 41d3353c-8fa7-5dd4-bafc-9953b76d0a9d -->
- [ ] Debug Access Checks und read-only Snapshot Views einführen; mutable Registry im Parallelabschnitt verbieten. <!-- ff6c71c4-65c8-57a3-b8e2-09881e2a7649 -->
- [ ] Graph Fixtures für Konflikte, unbekannte Types, fehlende Commit-Barrieren und Thread-affinity erstellen. <!-- 092fac9e-3012-5d67-9dce-fc80ac569f6b -->

**Abnahme:** CORE-T09/T11/T18/T34; gültiger Graph ohne Konflikte, keine zweite Gameplay-Phase oder Server-Clock.

**Abhängigkeiten:** ENG · P1 | CORE-03 · CORE-P05c · Typisierte ECS Queries, Read-/Write-Views und Filter implementieren; ENG · P1 | CORE-03 · CORE-P06b · Bounded Entity Command Buffers und deterministischen Structural Commit entwickeln; ENG · P1 | CORE-05 · CORE-P08b · Job Dependencies, Scope, Cancellation und Completion sicher ausführen

**Quellen (gepinnt; externe Kandidaten separat):**
- [`engine/include/novacore/ecs/World.hpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/include/novacore/ecs/World.hpp)
- [`engine/src/core/Application.cpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/core/Application.cpp)
- [`game/src/net/MatchSimulation.cpp`](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/net/MatchSimulation.cpp)

**Status:** geplant; keine Implementierung, neuer Test oder Hardware-/Owner-Abnahme. Audit 06.12.2026 · Engine `b1d639714f68d0d472e1cf8e9c56786522a390ef` · Game `2abcee7e51987c221c7bb60c9b6f2874d54ce116` · Game- und UI-Consumer-Pin `4957f2de14a10a8a49c74bc18d77e3904e5375bf`. Vor Umsetzung erneut abgleichen.

`fe0f3a8f-d756-5275-bd97-54d1967d1817` · `Novacore` · `core-ecs` · `CORE-06` · `aaa-plan`
<!-- Nexus 606243f5-03ab-56cb-8778-679ae97c3963 | 2026-12-06T11:26:50.395Z | 2026-12-06T11:26:50.395Z -->

<a name="eng-9f23abff"></a>

## ENG · P1 | CORE-06 · CORE-P06e · System Graph Execution, Parallel Batches und deterministischen Publish-Vertrag implementieren

**Offen** · Priorität `mid` · Stufe 11 · [02 · NovaCore Engine · Roadmap & Architecture](../reference/Roadmap.md)

**Voraussetzungen**  [ENG · CORE-P06d · System Registry und typisierte Component-/Resource-Access-Descriptors entwickeln](#eng-fe0f3a8f) · [ENG · CORE-P08c · Critical/Background/IO-Lanes und Thread-Affinity trennen](#eng-b9b59ae3) · [ENG · CORE-P07c · Bounded Tick-/Frame-/Worker Scratch und Pool-/Page-Verträge implementieren](#eng-d4d6f9a2)

**Direkte Folgeaufgaben**  [NEM · SRV-P06b · Nemisis advanceMatch an einen deterministischen Tick-Systemgraph anbinden](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/SRV.md#nem-b86f2ba5) · [ENG · SRV-P08b · Single-writer Server Job- und Snapshot-Publish-Vertrag evaluieren](SRV.md#eng-fede2200) · [ENG · CORE-P06g · Gemeinsame System Graph-/Snapshot-Verträge an Fachsystem-Ports pilotieren](#eng-5f640952) · [ENG · CORE-P01c · Core-/ECS-Contract, Benchmark, Sanitizer und SDK-Acceptance durchführen](#eng-ca416fc3)

**Bestand / Quellcode:** Job Scheduler allein kennt keine ECS Read/Write-Konflikte. Gameplay-Konflikte bleiben GPL/NET, Core koordiniert strukturelle Reihenfolge.

**Technische Umsetzung:**

- [ ] Topologische Ausführung, explizite barriers und serial reference executor mit injizierbarer Clock bereitstellen. <!-- 1a4e39b5-8e8e-5de9-bda3-de7b7a878053 -->
- [ ] Unabhängige System Batches an Scheduler binden; immutable input/output und per-worker Scratch isolieren. <!-- dbb7937f-b693-5306-bcb8-1546319ed6bd -->
- [ ] Structural Commands pro Phase mit stabilen System-/Entity-/Sequence-Keys zusammenführen, nicht Completion Order verwenden. <!-- 93cbadc9-0280-5543-8565-23b5699588a9 -->
- [ ] Event Batch und Snapshot nach erfolgreichem Commit veröffentlichen; Fehler/Cancellation dürfen keine veralteten Ergebnisse committen. <!-- e4f20519-bbd2-52a2-acf5-1260030e540c -->
- [ ] Worker Count 1/2/4/8, reordered completion, same-build replay, race tests und critical-path measurement. <!-- 99723dc6-2412-5acb-97ab-a2bfeb9da00a -->

**Abnahme:** CORE-T10/T11/T18/T34; deterministischer State im definierten Profil, kein Cross-Platform-Bitwise-Versprechen.

**Abhängigkeiten:** ENG · P1 | CORE-06 · CORE-P06d · System Registry und typisierte Component-/Resource-Access-Descriptors entwickeln; ENG · P1 | CORE-05 · CORE-P08c · Critical/Background/IO-Lanes und Thread-Affinity trennen; ENG · P1 | CORE-04 · CORE-P07c · Bounded Tick-/Frame-/Worker Scratch und Pool-/Page-Verträge implementieren

**Quellen (gepinnt; externe Kandidaten separat):**
- [`engine/include/novacore/ecs/World.hpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/include/novacore/ecs/World.hpp)
- [`game/src/net/MatchSimulation.cpp`](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/net/MatchSimulation.cpp)
- [`game/src/net/GameAppMatch.cpp`](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/net/GameAppMatch.cpp)

**Status:** geplant; keine Implementierung, neuer Test oder Hardware-/Owner-Abnahme. Audit 06.12.2026 · Engine `b1d639714f68d0d472e1cf8e9c56786522a390ef` · Game `2abcee7e51987c221c7bb60c9b6f2874d54ce116` · Game- und UI-Consumer-Pin `4957f2de14a10a8a49c74bc18d77e3904e5375bf`. Vor Umsetzung erneut abgleichen.

`9f23abff-216a-5e93-8cc3-72df483d1395` · `Novacore` · `core-ecs` · `CORE-06` · `aaa-plan`
<!-- Nexus 04f24b03-5265-50a4-87e6-0dac831de130 | 2026-12-06T11:26:50.395Z | 2026-12-06T11:26:50.395Z -->

<a name="eng-b695ac21"></a>

## ENG · P1 | CORE-06 · CORE-P06f · Generische bounded Command-/Event-/Snapshot-Übergabe definieren

**Offen** · Priorität `mid` · Stufe 10 · [02 · NovaCore Engine · Roadmap & Architecture](../reference/Roadmap.md)

**Voraussetzungen**  [ENG · CORE-P06b · Bounded Entity Command Buffers und deterministischen Structural Commit entwickeln](#eng-c6e89418) · [ENG · CORE-P08b · Job Dependencies, Scope, Cancellation und Completion sicher ausführen](#eng-a02c2206) · [ENG · CORE-P07a · Gemeinsame Handle-, Borrow-, Lease- und Retirement-Konventionen definieren](#eng-18ba151c)

**Direkte Folgeaufgaben**  [ENG · GPL-P08a · Typisierte Gameplay Result Events und immutable Commit Batches definieren](GPL.md#eng-d1c73144) · [ENG · CORE-P10c · Strukturierte Logs, Error-Kategorien und bounded Sinks entwickeln](#eng-40169011) · [ENG · CORE-P06g · Gemeinsame System Graph-/Snapshot-Verträge an Fachsystem-Ports pilotieren](#eng-5f640952) · [ENG · AUD-P04c · Bounded Audio Command Queue und Echtzeit-Ownership umsetzen](AUD.md#eng-0e6f016a)

**Bestand / Quellcode:** ConfigReloadEvent, Physics Contacts, Movement, ANM, NET und GPL besitzen eigene Result Types. CORE liefert nur Queue/Lifetime und Veröffentlichung, keine neue Gameplay Event Identity.

**Technische Umsetzung:**

- [ ] Command als Request, Event nach Commit und Snapshot als veröffentlichte Revision unterscheiden. <!-- 97e7aa92-bf3d-532d-87f8-d1f2d1275d9c -->
- [ ] Lifecycle/Structural/Resource/Platform/Diagnostic/Event payloads typisiert und mit Scope/Revision versehen. <!-- df55e24d-22c3-579f-9283-f27f44744342 -->
- [ ] Bounded Queue/Bytes, Overflow Policy und critical/cosmetic Trennung; kein unbegrenztes Telemetry-Wachstum. <!-- 300708fd-f40d-5e46-9e6a-1d6f2bc939dc -->
- [ ] Reentrante Mutationen über synchrones Event Dispatch verhindern; Consumer read-only und Folgeoperationen als Commands. <!-- 8560156c-a3a1-5548-bf83-5351f45f433c -->
- [ ] Event-Reihenfolge, Queue Pressure, stale epoch, shutdown und kritische Zustellung anhand deterministischer Fixtures testen. <!-- 997c5fb3-b512-5d84-8b5b-0510f79583f3 -->

**Abnahme:** CORE-T10/T11/T19/T21/T34; GPL/NET/MOV Event-ID-Verträge bleiben kanonisch.

**Abhängigkeiten:** ENG · P1 | CORE-03 · CORE-P06b · Bounded Entity Command Buffers und deterministischen Structural Commit entwickeln; ENG · P1 | CORE-05 · CORE-P08b · Job Dependencies, Scope, Cancellation und Completion sicher ausführen; ENG · P1 | CORE-04 · CORE-P07a · Gemeinsame Handle-, Borrow-, Lease- und Retirement-Konventionen definieren

**Quellen (gepinnt; externe Kandidaten separat):**
- [`engine/src/core/ConfigRegistry.cpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/core/ConfigRegistry.cpp)
- [`engine/src/physics/RigidBodyWorld.cpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/physics/RigidBodyWorld.cpp)
- [`game/src/net/MatchSimulation.cpp`](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/net/MatchSimulation.cpp)

**Status:** geplant; keine Implementierung, neuer Test oder Hardware-/Owner-Abnahme. Audit 06.12.2026 · Engine `b1d639714f68d0d472e1cf8e9c56786522a390ef` · Game `2abcee7e51987c221c7bb60c9b6f2874d54ce116` · Game- und UI-Consumer-Pin `4957f2de14a10a8a49c74bc18d77e3904e5375bf`. Vor Umsetzung erneut abgleichen.

**AUD-Integration (06.12.2026; offen):** Bounded Audio Command-/Snapshot-/Metrics-Übergabe, Producer-Ownership und Overflow Policy abdecken.
Kanonische Audio-Consumer: ENG · P0 | AUD-03 · AUD-P04c · Bounded Audio Command Queue und Echtzeit-Ownership umsetzen (Task 0e6f016a-fc0f-521a-95a7-eb4eb77ef44e). Bestehende fachliche Ownership und Status unverändert; dies ist keine zusätzliche harte Voraussetzung für frühere Teilabnahmen.

**Weitere Teilschritte**

- [ ] AUD-Integration: Bounded Audio Command-/Snapshot-/Metrics-Übergabe, Producer-Ownership und Overflow Policy abdecken. <!-- b8292b99-e4be-5251-9a39-76053b4890dd -->

`b695ac21-9055-583f-9756-07c08217f3ac` · `Novacore` · `core-ecs` · `CORE-06` · `aaa-plan`
<!-- Nexus 8685bf5f-12ee-5629-acb4-9b4edc0e8eaa | 2026-12-06T11:26:50.395Z | 2026-12-06T16:09:41.713Z -->

<a name="eng-9a59dc87"></a>

## ENG · P0 | CORE-07 · CORE-P04b · Tick-/Presentation-Kontexte und Client-Phasen kompatibel trennen

**Offen** · Priorität `high` · Stufe 3 · [02 · NovaCore Engine · Roadmap & Architecture](../reference/Roadmap.md)

**Voraussetzungen**  [ENG · CORE-P04a · Fixed-Step-Konfiguration und Clock-Eingaben endlich und begrenzt validieren](#eng-a4d78ba3)

**Direkte Folgeaufgaben**  [ENG · MOV-P02c · Pre-Simulation-Input-Phase und Catch-up-Timing-Vertrag integrieren](MOV.md#eng-eef2b91b) · [NEM · CORE-P04e · Nemisis Application-Consumer auf gemeinsame Phasen und sichere Stop-Verträge migrieren](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/CORE.md#nem-a854eb3a) · [ENG · AUD-P04b · Sample Clock und blockgenaues Audio Scheduling entwickeln](AUD.md#eng-6f69b357)

**Bestand / Quellcode:** Application FrameContext enthält variable delta, fixedDelta, alpha; alpha wird erst nach Tick-Schleife aktualisiert. MOV-08 besitzt Pre-Simulation-Input-Phase, SRV-02 besitzt absolute Deadline/Catch-up und gemeinsames Timing Profile.

**Technische Umsetzung:**

- [ ] TickContext nur für feste Simulationszeit, tick und input revision; PresentationContext für frame delta, interpolation alpha und presentation time definieren. <!-- d4af6d97-803a-5a9d-bdf4-82565a4fdcea -->
- [ ] Kompatible IApplicationDelegate-Erweiterung mit Platform Poll, Maintenance, Fixed Tick, Commit, Presentation, Extract, Submit, Completion. <!-- d933fd9d-e399-5695-8501-c818cee8ab51 -->
- [ ] MOV-08 kanonischen Pre-Input-Poll integrieren; keine doppelte Input Queue oder neuer Game-Scheduler. <!-- 27434bea-3e1c-57fa-896f-49390d853b65 -->
- [ ] SRV Timing Profile/Deadline-Verträge und clientbezogene dropped-time/catch-up Telemetry konsistent verwenden; kein dt-Sprung. <!-- 2536a8bd-365d-5f79-883f-8b94ffda635c -->
- [ ] Fake Clock, zero/multiple tick, 100/250/400-ms hitch, stop-between-ticks und alpha-Grenzen als Regression. <!-- 73a63e66-9de7-5e4d-ac14-465e732dff80 -->

**Abnahme:** CORE-T14/T15/T16 und MOV/SRV-Tests; gleiche 60-Hz-Baseline, keine Renderarbeit im Headless Scheduler.

**Abhängigkeiten:** ENG · P0 | CORE-01 · CORE-P04a · Fixed-Step-Konfiguration und Clock-Eingaben endlich und begrenzt validieren

**Quellen (gepinnt; externe Kandidaten separat):**
- [`engine/include/novacore/core/Application.hpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/include/novacore/core/Application.hpp)
- [`engine/src/core/Application.cpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/core/Application.cpp)
- [`engine/src/core/FixedStep.cpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/core/FixedStep.cpp)
- [`game/src/GameApp.cpp`](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/GameApp.cpp)

**Status:** geplant; keine Implementierung, neuer Test oder Hardware-/Owner-Abnahme. Audit 06.12.2026 · Engine `b1d639714f68d0d472e1cf8e9c56786522a390ef` · Game `2abcee7e51987c221c7bb60c9b6f2874d54ce116` · Game- und UI-Consumer-Pin `4957f2de14a10a8a49c74bc18d77e3904e5375bf`. Vor Umsetzung erneut abgleichen.

**AUD-Integration (06.12.2026; offen):** Audio Sample Clock Mapping und Listener/Emitter Publication als Client Presentation Phase einplanen.
Kanonische Audio-Consumer: ENG · P0 | AUD-03 · AUD-P04b · Sample Clock und blockgenaues Audio Scheduling entwickeln (Task 6f69b357-a3a5-5871-8781-32c17a8dcdd6). Bestehende fachliche Ownership und Status unverändert; dies ist keine zusätzliche harte Voraussetzung für frühere Teilabnahmen.

**Weitere Teilschritte**

- [ ] AUD-Integration: Audio Sample Clock Mapping und Listener/Emitter Publication als Client Presentation Phase einplanen. <!-- 4ba434dd-16b1-5525-b94e-582a47ffc65c -->

`9a59dc87-afbe-55a4-8806-d91a6080e20a` · `Novacore` · `core-ecs` · `CORE-07` · `aaa-plan`
<!-- Nexus 8b395720-c748-50bd-af63-feec5f37eaf8 | 2026-12-06T11:26:50.395Z | 2026-12-06T16:09:41.713Z -->

<a name="eng-0f5666b1"></a>

## ENG · P0 | CORE-07 · CORE-P04c · Threadsicheren Application Stop und exception-safe Lifecycle sicherstellen

**Offen** · Priorität `high` · Stufe 3 · [02 · NovaCore Engine · Roadmap & Architecture](../reference/Roadmap.md)

**Voraussetzungen**  [ENG · CORE-P04a · Fixed-Step-Konfiguration und Clock-Eingaben endlich und begrenzt validieren](#eng-a4d78ba3)

**Direkte Folgeaufgaben**  [ENG · SRV-P03e · Stop-Token, Drain und RAII-Shutdown-Vertrag implementieren](SRV.md#eng-cbdaae7b) · [ENG · CORE-P04d · Runtime Service Registry und Startup-/Shutdown-Dependencies organisieren](#eng-c076a1cd) · [NEM · CORE-P04e · Nemisis Application-Consumer auf gemeinsame Phasen und sichere Stop-Verträge migrieren](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/CORE.md#nem-a854eb3a) · [ENG · CORE-P10c · Strukturierte Logs, Error-Kategorien und bounded Sinks entwickeln](#eng-40169011) · [ENG · AUD-P04d · Audio Device State Machine und Formatwechsel im neuen Backend integrieren](AUD.md#eng-96bee80a) · [STU · STU-P02c · Expliziten Stop-/Detach- und Exit-Vertrag für externe Playtests entwickeln](../../studio/tasks/STU.md#stu-805d50cc)

**Bestand / Quellcode:** Application stopRequested_ ist bool, Prüfung nur äußerer Loop. onShutdown wird bei Callback Exception übersprungen; GameApp destructor stop/join und jthread-last schützen lokal.

**Technische Umsetzung:**

- [ ] StopState/stop_token mit klarer threadübergreifender Ownership und Run-once/Restart-Semantik definieren. <!-- 8f1b42b4-08ac-53b1-9cce-92f0834b4ebc -->
- [ ] Stop-Grenzen zwischen Fixed Ticks und Phasen prüfen; keine willkürliche Unterbrechung einer laufenden Commit-Operation. <!-- f9ccf9e1-dfd9-5e99-8089-16b6050c0a5a -->
- [ ] Startup Teilerfolg, onFixedTick/onFrame exception, Shutdown exception und RAII Cleanup explizit behandeln; ursprünglichen Fehler erhalten. <!-- e6ac7005-56a5-5e7b-bb99-ca76444278a0 -->
- [ ] Worker-/Service-Stop vor Resource Release, SRV Drain und Signal-Anforderung bleiben separate Consumer-Policies. <!-- 74cff0b8-1d68-56bc-8f7f-63318f4b4e2c -->
- [ ] Fault Injection je Callback und Stop Race unter Sanitizern testen; normaler onShutdown genau einmal für erfolgreiche Startup-Phasen. <!-- 50940164-deb5-583e-9313-7f07b051dee3 -->

**Abnahme:** CORE-T16/T17/T19/T20; kein dangling worker, expliziter Cleanup-Status. Kein Claim bereits behobener Engine-Fehler.

**Abhängigkeiten:** ENG · P0 | CORE-01 · CORE-P04a · Fixed-Step-Konfiguration und Clock-Eingaben endlich und begrenzt validieren

**Quellen (gepinnt; externe Kandidaten separat):**
- [`engine/include/novacore/core/Application.hpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/include/novacore/core/Application.hpp)
- [`engine/src/core/Application.cpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/core/Application.cpp)
- [`game/src/GameApp.cpp`](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/GameApp.cpp)
- [`game/include/nemisis/GameApp.hpp`](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/include/nemisis/GameApp.hpp)

**Status:** geplant; keine Implementierung, neuer Test oder Hardware-/Owner-Abnahme. Audit 06.12.2026 · Engine `b1d639714f68d0d472e1cf8e9c56786522a390ef` · Game `2abcee7e51987c221c7bb60c9b6f2874d54ce116` · Game- und UI-Consumer-Pin `4957f2de14a10a8a49c74bc18d77e3904e5375bf`. Vor Umsetzung erneut abgleichen.

**AUD-Integration (06.12.2026; offen):** Audio Callback/Worker sicher beenden, bevor DSP/Assets zerstört werden; Reopen außerhalb Callback.
Kanonische Audio-Consumer: ENG · P0 | AUD-03 · AUD-P04d · Audio Device State Machine und Formatwechsel im neuen Backend integrieren (Task 96bee80a-8382-5383-9faa-a054c1dd32f6). Bestehende fachliche Ownership und Status unverändert; dies ist keine zusätzliche harte Voraussetzung für frühere Teilabnahmen.

**Weitere Teilschritte**

- [ ] AUD-Integration: Audio Callback/Worker sicher beenden, bevor DSP/Assets zerstört werden; Reopen außerhalb Callback. <!-- f27cc3c2-afaa-50e8-81f7-1bd8813e3ac8 -->

`0f5666b1-2caf-5539-abe5-a6d8947e410b` · `Novacore` · `core-ecs` · `CORE-07` · `aaa-plan`
<!-- Nexus ad9a53f9-7065-5a65-80b7-390b3a4851c8 | 2026-12-06T11:26:50.395Z | 2026-12-06T16:09:41.713Z -->

<a name="eng-c076a1cd"></a>

## ENG · P1 | CORE-07 · CORE-P04d · Runtime Service Registry und Startup-/Shutdown-Dependencies organisieren

**Offen** · Priorität `mid` · Stufe 7 · [02 · NovaCore Engine · Roadmap & Architecture](../reference/Roadmap.md)

**Voraussetzungen**  [ENG · CORE-P04c · Threadsicheren Application Stop und exception-safe Lifecycle sicherstellen](#eng-0f5666b1) · [ENG · CORE-P08b · Job Dependencies, Scope, Cancellation und Completion sicher ausführen](#eng-a02c2206)

**Direkte Folgeaufgaben**  [ENG · CORE-P01c · Core-/ECS-Contract, Benchmark, Sanitizer und SDK-Acceptance durchführen](#eng-ca416fc3) · [ENG · AUD-P04d · Audio Device State Machine und Formatwechsel im neuen Backend integrieren](AUD.md#eng-96bee80a) · [STU · STU-P02d · EditorApplication in Lifecycle und spezialisierte Services extrahieren](../../studio/tasks/STU.md#stu-eacf4150)

**Bestand / Quellcode:** Application Delegate und GameApp besitzen viele Services als Members. Core besitzt keine allgemeine Service-Dependency-Graph-Initialisierung. Vorhandene RAII-Lifetimes bleiben gültig.

**Technische Umsetzung:**

- [ ] Core/Memory/Jobs, Platform, Asset, World, Simulation, optionale Presentation und Game Services samt Abhängigkeiten inventarisieren. <!-- f5ec2f0f-7c7e-5a95-846f-dc34fb769deb -->
- [ ] Explizite Service-Registration und topologischen Startup entwickeln; keine globalen beliebigen ServiceLocator-Mutationen. <!-- 81edd89b-9042-5062-a0c8-b17b88d10976 -->
- [ ] Teilerfolg tracken und inverse Dependency-Reihenfolge bei Stop/Failure verwenden, Worker zuerst drainen. <!-- 4e74a4a1-5d46-5845-a309-c7e53c51ad65 -->
- [ ] Client/Studio/Headless Profiles getrennt und minimale headless service graph fixture ausführen. <!-- 619712df-068e-5fbb-99ee-880093163cbe -->
- [ ] Zyklus, fehlender Service, failed startup, mehrfacher Stop und Resource-Lease-Release testen. <!-- dbe34d6e-2966-5ae1-9c25-3d5e267f96a5 -->

**Abnahme:** CORE-T17/T18/T20; nachvollziehbarer Lifecycle ohne implizite Renderabhängigkeit.

**Abhängigkeiten:** ENG · P0 | CORE-07 · CORE-P04c · Threadsicheren Application Stop und exception-safe Lifecycle sicherstellen; ENG · P1 | CORE-05 · CORE-P08b · Job Dependencies, Scope, Cancellation und Completion sicher ausführen

**Quellen (gepinnt; externe Kandidaten separat):**
- [`engine/include/novacore/core/Application.hpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/include/novacore/core/Application.hpp)
- [`engine/src/core/Application.cpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/core/Application.cpp)
- [`game/include/nemisis/GameApp.hpp`](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/include/nemisis/GameApp.hpp)

**Status:** geplant; keine Implementierung, neuer Test oder Hardware-/Owner-Abnahme. Audit 06.12.2026 · Engine `b1d639714f68d0d472e1cf8e9c56786522a390ef` · Game `2abcee7e51987c221c7bb60c9b6f2874d54ce116` · Game- und UI-Consumer-Pin `4957f2de14a10a8a49c74bc18d77e3904e5375bf`. Vor Umsetzung erneut abgleichen.

**AUD-Integration (06.12.2026; offen):** Audio Service optional initialisieren und in Dependency-/Shutdown-Reihenfolge integrieren.
Kanonische Audio-Consumer: ENG · P0 | AUD-03 · AUD-P04d · Audio Device State Machine und Formatwechsel im neuen Backend integrieren (Task 96bee80a-8382-5383-9faa-a054c1dd32f6). Bestehende fachliche Ownership und Status unverändert; dies ist keine zusätzliche harte Voraussetzung für frühere Teilabnahmen.

**STU-Integration · 07.12.2026:** Studio RuntimeService startup/shutdown dependencies nutzen; renderer-affine release, dialog mailbox und running preview jobs kontrolliert beenden.
Gemeinsame STU-Aufgabe: STU · P1 · STU-02 · STU-P02d · EditorApplication in Lifecycle und spezialisierte Services extrahieren (native ID `eacf4150-d2a7-5e23-9d33-b9e81f698d64`). Bestehender Fach-Scope und Status bleiben erhalten.

**Weitere Teilschritte**

- [ ] AUD-Integration: Audio Service optional initialisieren und in Dependency-/Shutdown-Reihenfolge integrieren. <!-- 9e3666d8-d65c-5064-82ce-46080ed49c94 -->
- [ ] Studio RuntimeService startup/shutdown dependencies nutzen; renderer-affine release, dialog mailbox und running preview jobs kontrolliert beenden. <!-- bcab918a-a644-57e1-a9f9-d161d422ca1b -->

`c076a1cd-0570-522b-9846-806b16e0ced7` · `Novacore` · `core-ecs` · `CORE-07` · `aaa-plan`
<!-- Nexus 4d87493c-74df-5642-a635-2d96545f1abf | 2026-12-06T11:26:50.395Z | 2026-12-07T09:36:04.950Z -->

<a name="eng-f11a56a6"></a>

## ENG · P0 | CORE-08 · CORE-P03c · Typisierte Config Documents mit kollisionsfreier Legacy-Path-Fassade entwickeln

**Offen** · Priorität `high` · Stufe 4 · [02 · NovaCore Engine · Roadmap & Architecture](../reference/Roadmap.md)

**Voraussetzungen**  [ENG · CORE-P03b · JSON-Grammatik, Unicode, Limits und numerische Konvertierung absichern](#eng-5335fc4a)

**Direkte Folgeaufgaben**  [ENG · AST-P02a · Checked Accessors und bounded File Reads](AST.md#eng-e7594006) · [ENG · CORE-P03e · ConfigRegistry Last Known Good und transaktionale Publication einführen](#eng-98b3b884) · [ENG · CORE-P09a · Stabile Component Schema IDs und Property Reflection Registry entwickeln](#eng-52df5ff5) · [ENG · CORE-P09b · Versionierte Component Serialization und Schema Migration bereitstellen](#eng-e473ac1b) · [NEM · CORE-P03f · Nemisis Config-/glTF-Consumer-Parität und Fehler-Recovery abnehmen](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/CORE.md#nem-bbf1b9c3)

**Bestand / Quellcode:** ConfigDocument flattening verliert string/number/bool/null und leere arrays/objects; dotted keys und nested keys können kollidieren, duplicate insert_or_assign überschreibt. glTF nutzt values()/arrayIndicesFromKeys.

**Technische Umsetzung:**

- [ ] Typed DOM/structured path mit Object/Array/String/Number/Bool/Null und expliziter Duplicate-/Unknown-key Policy entwickeln. <!-- ad229099-9b63-5f8d-96f5-a6515e9a435e -->
- [ ] Legacy Punktpfade nur als geprüften Adapter für vorhandene Consumer; key escaping/ambiguous path und array indices strikt behandeln. <!-- 2d0b0392-db42-5bee-9a2a-ea7787ce0965 -->
- [ ] Vollständigen Candidate parsen/validieren vor Austausch, keine in-place clear/partial output publication. <!-- 68b2ded5-4821-5dc7-a3c9-39e0078890c1 -->
- [ ] GltfReadUtils arrayIndices, Accessors, AssetManifest, Gameplay-/Movement-Config und WorldJson-Contracts gegen Referenz testen. <!-- 0eb9134a-5d03-517c-b0a7-3fab1ea0cea5 -->
- [ ] Versionierte schema validation und typed Error Paths; unbekannte/nicht endliche/fehlende Werte von gültigen Defaults unterscheiden. <!-- 89790553-3f28-512f-a55c-59597f555872 -->

**Abnahme:** CORE-T23–T27/T30; JSON Typen und leere Container bleiben erhalten, keine Regression bestehender glTF/Config-Consumer.

**Abhängigkeiten:** ENG · P0 | CORE-01 · CORE-P03b · JSON-Grammatik, Unicode, Limits und numerische Konvertierung absichern

**Quellen (gepinnt; externe Kandidaten separat):**
- [`engine/src/core/ConfigDocument.cpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/core/ConfigDocument.cpp)
- [`engine/include/novacore/core/ConfigDocument.hpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/include/novacore/core/ConfigDocument.hpp)
- [`engine/src/assets/import/gltf/GltfReadUtils.hpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/assets/import/gltf/GltfReadUtils.hpp)
- [`engine/src/world/WorldJson.cpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/world/WorldJson.cpp)

**Status:** geplant; keine Implementierung, neuer Test oder Hardware-/Owner-Abnahme. Audit 06.12.2026 · Engine `b1d639714f68d0d472e1cf8e9c56786522a390ef` · Game `2abcee7e51987c221c7bb60c9b6f2874d54ce116` · Game- und UI-Consumer-Pin `4957f2de14a10a8a49c74bc18d77e3904e5375bf`. Vor Umsetzung erneut abgleichen.

`f11a56a6-654d-53ce-a89d-3f19c4d8f623` · `Novacore` · `core-ecs` · `CORE-08` · `aaa-plan`
<!-- Nexus 1255fd32-5f54-5307-aaea-d73b3b451a30 | 2026-12-06T11:26:50.395Z | 2026-12-06T11:26:50.395Z -->

<a name="eng-26824f5a"></a>

## ENG · P1 | CORE-08 · CORE-P03d · File Change Tracker mit Subscription Ownership und bounded Polling härten

**Offen** · Priorität `mid` · Stufe 3 · [02 · NovaCore Engine · Roadmap & Architecture](../reference/Roadmap.md)

**Voraussetzungen**  [ENG · CORE-P03a · Allgemeines readTextFile gegen Seek-/Größen-/Short-Read-Fehler härten](#eng-984fca49)

**Direkte Folgeaufgaben**  [ENG · CORE-P03e · ConfigRegistry Last Known Good und transaktionale Publication einführen](#eng-98b3b884)

**Bestand / Quellcode:** FileSystem lexically_normal().generic_string, exists/size/mtime. ConfigRegistry unwatch entfernt Pfad auch bei mehreren Namen, rewatch kann alten Pfad weiter verfolgen. Poll 250 ms, keine eindeutige Fehler-/Contentrevision.

**Technische Umsetzung:**

- [ ] Path Identity mit AST VFS abstimmen; lexical normalization nicht als Security- oder canonical-file-Garantie behandeln. <!-- 09b00981-4c93-557a-8e7d-7439e83cca8b -->
- [ ] FileSubscription tokens/refcounts für mehrere Nutzer und rewatch/unwatch sauber verwalten. <!-- 7d921901-9101-5bd0-b122-781980785e0c -->
- [ ] Read/metadata error vs missing und changed content differenzieren; optional gezielte Hash-Prüfung bei gleichem size/mtime. <!-- 02ed38f7-243d-563e-a2cf-4a7d06e6b077 -->
- [ ] Budgetiertes Polling, debounce partial-write/atomic rename und deterministische Event-Reihenfolge entwickeln; OS watcher optional. <!-- ffb0f030-a3ab-529b-baa2-084cf5e825ff -->
- [ ] Shared path, alias, rewatch to new path, delete/recreate, permission error und same-size/mtime fixture prüfen. <!-- e0bd39c9-02da-558b-ad8f-c2f2bd6a6256 -->

**Abnahme:** CORE-T29/T28/T30; unwatch eines Consumers entfernt keine gültige andere Subscription.

**Abhängigkeiten:** ENG · P0 | CORE-01 · CORE-P03a · Allgemeines readTextFile gegen Seek-/Größen-/Short-Read-Fehler härten

**Quellen (gepinnt; externe Kandidaten separat):**
- [`engine/src/io/FileSystem.cpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/io/FileSystem.cpp)
- [`engine/include/novacore/io/FileSystem.hpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/include/novacore/io/FileSystem.hpp)
- [`engine/src/core/ConfigRegistry.cpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/core/ConfigRegistry.cpp)

**Status:** geplant; keine Implementierung, neuer Test oder Hardware-/Owner-Abnahme. Audit 06.12.2026 · Engine `b1d639714f68d0d472e1cf8e9c56786522a390ef` · Game `2abcee7e51987c221c7bb60c9b6f2874d54ce116` · Game- und UI-Consumer-Pin `4957f2de14a10a8a49c74bc18d77e3904e5375bf`. Vor Umsetzung erneut abgleichen.

`26824f5a-c9cc-5574-80b4-2a919d4a4a16` · `Novacore` · `core-ecs` · `CORE-08` · `aaa-plan`
<!-- Nexus b04719e4-a50c-50a9-8b60-b7c1395a5b31 | 2026-12-06T11:26:50.395Z | 2026-12-06T11:26:50.395Z -->

<a name="eng-98b3b884"></a>

## ENG · P0 | CORE-08 · CORE-P03e · ConfigRegistry Last Known Good und transaktionale Publication einführen

**Offen** · Priorität `high` · Stufe 5 · [02 · NovaCore Engine · Roadmap & Architecture](../reference/Roadmap.md)

**Voraussetzungen**  [ENG · CORE-P03c · Typisierte Config Documents mit kollisionsfreier Legacy-Path-Fassade entwickeln](#eng-f11a56a6) · [ENG · CORE-P03d · File Change Tracker mit Subscription Ownership und bounded Polling härten](#eng-26824f5a) · [ENG · CORE-P07a · Gemeinsame Handle-, Borrow-, Lease- und Retirement-Konventionen definieren](#eng-18ba151c)

**Direkte Folgeaufgaben**  [ENG · GPL-P02b · Semantisch transaktionalen Gameplay-Reload an AST/Core anbinden](GPL.md#eng-916b29a5) · [STU · CORE-P10f · Config Candidate, Schema Errors und sichere Revisionsvorschau im Studio zeigen](../../studio/tasks/CORE.md#stu-4ab9caa9) · [NEM · CORE-P03f · Nemisis Config-/glTF-Consumer-Parität und Fehler-Recovery abnehmen](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/CORE.md#nem-bbf1b9c3) · [ENG · CORE-P01c · Core-/ECS-Contract, Benchmark, Sanitizer und SDK-Acceptance durchführen](#eng-ca416fc3) · [STU · WLD-P03d · Byte-bounded Editor History, sichere Source Revision und Recovery ergänzen](../../studio/tasks/WLD.md#stu-1b36d65b) · [NEM · AUD-P05j · Audio Settings in GameSettings und bestehende Persistenz integrieren](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/AUD.md#nem-2632c508)

**Bestand / Quellcode:** ConfigRegistry::reload setzt entry.loaded=false bei Read/Parse-Fehler, find liefert dann nullptr; bisheriges Document ist zwar eventuell erhalten, nicht mehr abrufbar. 250-ms-Polling und synchrones parse auf Framepfad.

**Technische Umsetzung:**

- [ ] ActiveRevision von CandidateRevision und ErrorStatus trennen; failed parse/read/schema darf aktive gültige Konfiguration nicht verbergen. <!-- 4e1e8b69-6ab4-5874-8c7f-53595d550efc -->
- [ ] Immutable document leases, explicit read-only find und revision-aware publication API; mutable find-Kompatibilität kontrollieren. <!-- 70bc0f6f-75a6-54da-9831-144d349107dd -->
- [ ] Async Candidate Parse nur mit bounded IO/Jobs; Consumer-Schema validieren, Commit an sichere Tick/Frame/Asset/World-Grenze. <!-- 8678b975-f6af-5fa6-912e-5385fa22e2ca -->
- [ ] Competitive Manifest/Profiles im Match eingefroren halten; AST Reimport/GPL Semantik/MOV Profile besitzen fachliche Freigabe. <!-- 80cdedb5-82cb-5905-989d-d01b12a26d00 -->
- [ ] Invalid edit, missing file, partial write, concurrent reload, stale candidate, failed semantic validation und recovery testen. <!-- ccd73edb-42e5-564c-b146-10e9e9627c7e -->

**Abnahme:** CORE-T30/T29/T19; letzter gültiger Stand verfügbar, Fehler separat sichtbar; keine automatische Match-Pin-Mutation.

**Abhängigkeiten:** ENG · P0 | CORE-08 · CORE-P03c · Typisierte Config Documents mit kollisionsfreier Legacy-Path-Fassade entwickeln; ENG · P1 | CORE-08 · CORE-P03d · File Change Tracker mit Subscription Ownership und bounded Polling härten; ENG · P1 | CORE-04 · CORE-P07a · Gemeinsame Handle-, Borrow-, Lease- und Retirement-Konventionen definieren

**Quellen (gepinnt; externe Kandidaten separat):**
- [`engine/src/core/ConfigRegistry.cpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/core/ConfigRegistry.cpp)
- [`engine/include/novacore/core/ConfigRegistry.hpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/include/novacore/core/ConfigRegistry.hpp)
- [`engine/src/core/ConfigDocument.cpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/core/ConfigDocument.cpp)
- [`game/src/GameApp.cpp`](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/GameApp.cpp)

**Status:** geplant; keine Implementierung, neuer Test oder Hardware-/Owner-Abnahme. Audit 06.12.2026 · Engine `b1d639714f68d0d472e1cf8e9c56786522a390ef` · Game `2abcee7e51987c221c7bb60c9b6f2874d54ce116` · Game- und UI-Consumer-Pin `4957f2de14a10a8a49c74bc18d77e3904e5375bf`. Vor Umsetzung erneut abgleichen.

**AUD-Integration (06.12.2026; offen):** AudioSettings und Mixer Candidate Revisions transaktional validieren und Last Known Good behalten.
Kanonische Audio-Consumer: NEM · P1 | AUD-05 · AUD-P05j · Audio Settings in GameSettings und bestehende Persistenz integrieren (Task 2632c508-663f-5865-8f2b-05a304addbfc). Bestehende fachliche Ownership und Status unverändert; dies ist keine zusätzliche harte Voraussetzung für frühere Teilabnahmen.

**Weitere Teilschritte**

- [ ] AUD-Integration: AudioSettings und Mixer Candidate Revisions transaktional validieren und Last Known Good behalten. <!-- 31871a12-8825-5441-b5f3-cf520dcefb59 -->

`98b3b884-f8be-5a5e-a8dd-74a4f087d181` · `Novacore` · `core-ecs` · `CORE-08` · `aaa-plan`
<!-- Nexus 77e240e7-4821-5587-99cd-886270712564 | 2026-12-06T11:26:50.395Z | 2026-12-06T16:09:41.713Z -->

<a name="eng-52df5ff5"></a>

## ENG · P1 | CORE-08 · CORE-P09a · Stabile Component Schema IDs und Property Reflection Registry entwickeln

**Offen** · Priorität `mid` · Stufe 6 · [02 · NovaCore Engine · Roadmap & Architecture](../reference/Roadmap.md)

**Voraussetzungen**  [ENG · CORE-P03c · Typisierte Config Documents mit kollisionsfreier Legacy-Path-Fassade entwickeln](#eng-f11a56a6) · [ENG · CORE-P02d · Transaktionalen Entity Builder und Component-Lifetime-Contract entwickeln](#eng-d22f47f0)

<details><summary>16 direkte Folgeaufgaben</summary>

[ENG · Network Entity-/Component-Registry und versionierte Owner-/Remote-Schemas](NET.md#eng-eeca9008) · [ENG · CORE-P09b · Versionierte Component Serialization und Schema Migration bereitstellen](#eng-e473ac1b) · [ENG · CORE-P10a · Core-/ECS-Buildgrenzen und öffentliche Backend-Fassade vorbereiten](#eng-6a0def20) · [STU · CORE-P10d · Entity Browser, Query Builder und Component Inspector in Studio integrieren](../../studio/tasks/CORE.md#stu-ae3351ba) · [STU · CORE-P10f · Config Candidate, Schema Errors und sichere Revisionsvorschau im Studio zeigen](../../studio/tasks/CORE.md#stu-4ab9caa9) · [ENG · CORE-P06g · Gemeinsame System Graph-/Snapshot-Verträge an Fachsystem-Ports pilotieren](#eng-5f640952) · [ENG · WLD-P04a · Versioniertes World Source Model und stabile Object-Indizes definieren](WLD.md#eng-8a659687) · [ENG · WLD-P04c · World-Settings und per-Consumer Validation Profiles kompilieren](WLD.md#eng-8aec5e1e) · [ENG · AUD-P05a · SoundAsset- und SoundEvent-Schemas in AST integrieren](AUD.md#eng-8f890544) · [ENG · AUD-P05h · Hierarchische Audio Busse und typisierten DSP Graph entwickeln](AUD.md#eng-71b80897) · [ENG · AUD-P06b · Stereo Spatializer und validierte räumliche Sound Profiles entwickeln](AUD.md#eng-4f4921e3) · [STU · AUD-P10a · Sound Browser und Waveform Preview in bestehenden Content-Bereich integrieren](../../studio/tasks/AUD.md#stu-402cb1ef) · [STU · AUD-P10b · Sound Event Designer und Surface-/Action-Mapping authoren](../../studio/tasks/AUD.md#stu-0c25fcd6) · [STU · STU-P02e · Gemeinsamen EditorDocumentManager und stabile Document-Identitäten bereitstellen](../../studio/tasks/STU.md#stu-dc5f94ce) · [STU · STU-P03d · Typisierten Property Editor an CORE Reflection und Document Commands anbinden](../../studio/tasks/STU.md#stu-4445964b) · [STU · STU-P07a · Wiederverwendbaren typisierten Studio Graph Canvas entwickeln](../../studio/tasks/STU.md#stu-c3d984be)

</details>

**Bestand / Quellcode:** World stores keyed by type_index(typeid(T)); local runtime identity ist kein dauerhafter Schema-/Wire-Key. Studio braucht gemeinsame Daten- und Edit-Contracts.

**Technische Umsetzung:**

- [ ] ComponentTypeId/FieldId und versionierte Schema Registry mit collision checks und kompaktem Runtime Index definieren. <!-- 0eb66e4e-7b7e-5225-a2f3-b0a085af85a5 -->
- [ ] ComponentDescriptor mit LifetimeOps, Validate/Serialize Ops und Property metadata für Typ/Unit/Range/Default/AssetType/readonly. <!-- 1a86540b-2e14-5ba1-9e10-49899132e2f2 -->
- [ ] Inspect/Author/PreviewEdit/RuntimeCommand/InternalState Permissions differenzieren; Reflection erlaubt nicht beliebige authority writes. <!-- 179c3ca5-0f30-5d0c-884e-b1600b8b955d -->
- [ ] Registrierte Typen deterministisch erfassen und Backend-private IDs nicht serialisieren; Plugin-/SDK-Compatibility prüfen. <!-- 24443b7b-72e4-537a-a0d5-1b6ce9a1194f -->
- [ ] Studio und GPL-Archetypes an zwei repräsentativen Components testen; schema collision, unsupported property und forbidden mutation als Negativtest. <!-- ad075786-fd5a-57cf-8537-190c2b34df94 -->

**Abnahme:** CORE-T31/T32; stabile schema/field IDs unabhängig vom typeid hash und C++ Layout; NET Wire-Schemas bleiben getrennt.

**Abhängigkeiten:** ENG · P0 | CORE-08 · CORE-P03c · Typisierte Config Documents mit kollisionsfreier Legacy-Path-Fassade entwickeln; ENG · P0 | CORE-01 · CORE-P02d · Transaktionalen Entity Builder und Component-Lifetime-Contract entwickeln

**Quellen (gepinnt; externe Kandidaten separat):**
- [`engine/include/novacore/ecs/World.hpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/include/novacore/ecs/World.hpp)
- [`engine/include/novacore/ecs/Components.hpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/include/novacore/ecs/Components.hpp)
- [`game/include/nemisis/player/PlayerComponents.hpp`](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/include/nemisis/player/PlayerComponents.hpp)
- [`engine/include/novacore/world/WorldDocument.hpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/include/novacore/world/WorldDocument.hpp)

**Status:** geplant; keine Implementierung, neuer Test oder Hardware-/Owner-Abnahme. Audit 06.12.2026 · Engine `b1d639714f68d0d472e1cf8e9c56786522a390ef` · Game `2abcee7e51987c221c7bb60c9b6f2874d54ce116` · Game- und UI-Consumer-Pin `4957f2de14a10a8a49c74bc18d77e3904e5375bf`. Vor Umsetzung erneut abgleichen.

World Deep Dive 06.12.2026 · Ergänzung (WLD, offen):
WLD typed authored components and prefab exposed properties, units/limits/read-only and validation; no automatic runtime handle serialization.

**AUD-Integration (06.12.2026; offen):** SoundEvent, Bus, Spatial, Acoustic Material und Region Schemas mit editierbaren Properties typisieren.
Kanonische Audio-Consumer: ENG · P1 | AUD-04 · AUD-P05a · SoundAsset- und SoundEvent-Schemas in AST integrieren (Task 8f890544-191a-5336-8a83-6c7bac548628), ENG · P1 | AUD-05 · AUD-P05h · Hierarchische Audio Busse und typisierten DSP Graph entwickeln (Task 71b80897-4c27-5e63-83d2-01e818673299), ENG · P1 | AUD-06 · AUD-P06b · Stereo Spatializer und validierte räumliche Sound Profiles entwickeln (Task 4f4921e3-e4c6-545f-99a0-fe6643263091), STU · P1 | AUD-11 · AUD-P10a · Sound Browser und Waveform Preview in bestehenden Content-Bereich integrieren (Task 402cb1ef-e134-5714-8a3d-73087c9ac61a), STU · P1 | AUD-11 · AUD-P10b · Sound Event Designer und Surface-/Action-Mapping authoren (Task 0c25fcd6-9c11-5230-845b-67a508e40ea8). Bestehende fachliche Ownership und Status unverändert; dies ist keine zusätzliche harte Voraussetzung für frühere Teilabnahmen.

**STU-Integration · 07.12.2026:** PropertySchema mit field ID, units, range, defaults, read-only, asset kind und validation; Inspect/Author/PreviewEdit/RuntimeCommand unterscheiden.
Gemeinsame STU-Aufgabe: STU · P1 · STU-03 · STU-P03d · Typisierten Property Editor an CORE Reflection und Document Commands anbinden (native ID `4445964b-e70a-535d-9736-9ff112d23610`). Bestehender Fach-Scope und Status bleiben erhalten.

**Weitere Teilschritte**

- [ ] WLD typed authored components and prefab exposed properties, units/limits/read-only and validation; no automatic runtime handle serialization. <!-- 991212a5-a2e6-5d16-b011-f9a8971334bb -->
- [ ] AUD-Integration: SoundEvent, Bus, Spatial, Acoustic Material und Region Schemas mit editierbaren Properties typisieren. <!-- df8e9a69-d877-5607-88ec-2f0fec4ab469 -->
- [ ] PropertySchema mit field ID, units, range, defaults, read-only, asset kind und validation; Inspect/Author/PreviewEdit/RuntimeCommand unterscheiden. <!-- 0e7969f0-c549-5d1a-a879-f2d12f20a6f3 -->

`52df5ff5-0692-54fd-b432-c1cc978e5ac2` · `Novacore` · `core-ecs` · `CORE-08` · `aaa-plan`
<!-- Nexus be756371-9350-530a-8821-907b3eb10d22 | 2026-12-06T11:26:50.395Z | 2026-12-07T09:36:04.950Z -->

<a name="eng-e473ac1b"></a>

## ENG · P1 | CORE-08 · CORE-P09b · Versionierte Component Serialization und Schema Migration bereitstellen

**Offen** · Priorität `mid` · Stufe 10 · [02 · NovaCore Engine · Roadmap & Architecture](../reference/Roadmap.md)

**Voraussetzungen**  [ENG · CORE-P09a · Stabile Component Schema IDs und Property Reflection Registry entwickeln](#eng-52df5ff5) · [ENG · CORE-P03c · Typisierte Config Documents mit kollisionsfreier Legacy-Path-Fassade entwickeln](#eng-f11a56a6) · [ENG · CORE-P06b · Bounded Entity Command Buffers und deterministischen Structural Commit entwickeln](#eng-c6e89418)

**Direkte Folgeaufgaben**  [STU · CORE-P10d · Entity Browser, Query Builder und Component Inspector in Studio integrieren](../../studio/tasks/CORE.md#stu-ae3351ba) · [STU · CORE-P10f · Config Candidate, Schema Errors und sichere Revisionsvorschau im Studio zeigen](../../studio/tasks/CORE.md#stu-4ab9caa9) · [ENG · CORE-P01c · Core-/ECS-Contract, Benchmark, Sanitizer und SDK-Acceptance durchführen](#eng-ca416fc3) · [ENG · WLD-P04a · Versioniertes World Source Model und stabile Object-Indizes definieren](WLD.md#eng-8a659687) · [STU · STU-P02e · Gemeinsamen EditorDocumentManager und stabile Document-Identitäten bereitstellen](../../studio/tasks/STU.md#stu-dc5f94ce) · [STU · STU-P03d · Typisierten Property Editor an CORE Reflection und Document Commands anbinden](../../studio/tasks/STU.md#stu-4445964b)

**Bestand / Quellcode:** WorldJson besitzt strikt versionierte authored World-Schemas; NET besitzt separate Snapshot-Deltas. Allgemeines Component Schema fehlt. Keine Struct-Memory-Dumps oder automatische Replikation.

**Technische Umsetzung:**

- [ ] Serialization Profiles für Scene/Prefab/Runtime Save/Replay/Diagnostics und explicit NET field mappings unterscheiden. <!-- 495813d4-17b6-59c8-9441-c32a69e988de -->
- [ ] Stable authored IDs, typed references und schema versions statt runtime index/generation oder typeid hash serialisieren. <!-- 1f151000-ee9f-55eb-95f1-2d9648876ddb -->
- [ ] Deterministische canonical field order, explicit numeric/endianness semantics und bounded parse/validation definieren. <!-- 7c2ee142-7d1e-5494-9638-e37b9e80854c -->
- [ ] Versionierte Migration vN→vN+1 mit Candidate/Validate/Commit und unverändertem Output bei Failure; unbekannte/optionale Felder bewusst behandeln. <!-- ccd7c14b-1770-5f1f-b4c8-849eb05100e4 -->
- [ ] Golden fixtures, roundtrip, migration, invalid refs, truncation und cross-platform schema compatibility testen; WorldJson-Vertrag nicht schwächen. <!-- 07d3fd5d-ace8-5504-ae17-c84d48d56a0c -->

**Abnahme:** CORE-T31/T32/T33/T34; NET Codec bleibt Owner seines Wire-Formats; WORLD besitzt spätere Prefab-/Map-Serialisierung.

**Abhängigkeiten:** ENG · P1 | CORE-08 · CORE-P09a · Stabile Component Schema IDs und Property Reflection Registry entwickeln; ENG · P0 | CORE-08 · CORE-P03c · Typisierte Config Documents mit kollisionsfreier Legacy-Path-Fassade entwickeln; ENG · P1 | CORE-03 · CORE-P06b · Bounded Entity Command Buffers und deterministischen Structural Commit entwickeln

**Quellen (gepinnt; externe Kandidaten separat):**
- [`engine/src/world/WorldJson.cpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/world/WorldJson.cpp)
- [`engine/include/novacore/world/WorldJson.hpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/include/novacore/world/WorldJson.hpp)
- [`engine/include/novacore/ecs/World.hpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/include/novacore/ecs/World.hpp)
- [`engine/src/net/SnapshotReplication.cpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/net/SnapshotReplication.cpp)

**Status:** geplant; keine Implementierung, neuer Test oder Hardware-/Owner-Abnahme. Audit 06.12.2026 · Engine `b1d639714f68d0d472e1cf8e9c56786522a390ef` · Game `2abcee7e51987c221c7bb60c9b6f2874d54ce116` · Game- und UI-Consumer-Pin `4957f2de14a10a8a49c74bc18d77e3904e5375bf`. Vor Umsetzung erneut abgleichen.

World Deep Dive 06.12.2026 · Ergänzung (WLD, offen):
WorldSchema v1–4 migration, stable authored IDs and source/gameplay/visual serialization profiles; preserve old schemas.

**STU-Integration · 07.12.2026:** Stabile Component Schema IDs und Migrationsfehler in Editor Document Manager anzeigen; save only valid candidate.
Gemeinsame STU-Aufgabe: STU · P1 · STU-02 · STU-P02e · Gemeinsamen EditorDocumentManager und stabile Document-Identitäten bereitstellen (native ID `dc5f94ce-e16f-5b2e-8d07-d2e75119d58c`). Bestehender Fach-Scope und Status bleiben erhalten.

**Weitere Teilschritte**

- [ ] WorldSchema v1–4 migration, stable authored IDs and source/gameplay/visual serialization profiles; preserve old schemas. <!-- 67b33085-ae08-5cbe-bb9f-f804658ba8f9 -->
- [ ] Stabile Component Schema IDs und Migrationsfehler in Editor Document Manager anzeigen; save only valid candidate. <!-- 29d17e49-23c7-59bb-8cc8-c97e4de1e6d3 -->

`e473ac1b-18c9-5a59-b4e5-ac2b19b97a97` · `Novacore` · `core-ecs` · `CORE-08` · `aaa-plan`
<!-- Nexus 336eea34-ee87-53c8-8737-fc746cb4a1c1 | 2026-12-06T11:26:50.395Z | 2026-12-07T09:36:04.950Z -->

<a name="eng-6a0def20"></a>

## ENG · P1 | CORE-09 · CORE-P10a · Core-/ECS-Buildgrenzen und öffentliche Backend-Fassade vorbereiten

**Offen** · Priorität `mid` · Stufe 7 · [02 · NovaCore Engine · Roadmap & Architecture](../reference/Roadmap.md)

**Voraussetzungen**  [ENG · CORE-P05b · Gewähltes ECS-Backend über stabile World-Fassade und Storage Policies anbinden](#eng-634562d8) · [ENG · CORE-P08a · Gemeinsame Job-Fassade und enkiTS-/Taskflow-Pilot benchmarken](#eng-1832aa39) · [ENG · CORE-P09a · Stabile Component Schema IDs und Property Reflection Registry entwickeln](#eng-52df5ff5) · [ENG · SRV-P05a · Engine Target-Abhängigkeiten und Server-only Build-Grenzen schneiden](SRV.md#eng-3e317ec3)

**Direkte Folgeaufgaben**  [ENG · CORE-P01c · Core-/ECS-Contract, Benchmark, Sanitizer und SDK-Acceptance durchführen](#eng-ca416fc3) · [ENG · AUD-P03b · SDL-Referenz und miniaudio-Backend-Piloten vergleichen](AUD.md#eng-db361d92) · [ENG · AUD-P03c · Allgemeine AudioEngine-Fassade und Null-/Offline-Backend bereitstellen](AUD.md#eng-9ef30fbf) · [ENG · AUD-P06c · Optionalen HRTF-Spatializer mit Steam Audio evaluieren](AUD.md#eng-c84a83fb) · [STU · STU-P10c · Statisch registrierte Editor Extensions für Projekt- und Fachadapter entwickeln](../../studio/tasks/STU.md#stu-38610f2a)

**Bestand / Quellcode:** CMakeLists enthält Subsystem-Sources in novacore_engine STATIC, Novacore::Engine Alias; SRV-05 besitzt Server-only Target-Abhängigkeiten. Nicht automatisch alle Render-Objekte im Binary.

**Technische Umsetzung:**

- [ ] Public include/dependency graph von Core, IO, ECS und optionalen Backends inventarisieren; Core ohne Renderer-/Vulkan-/SDL-Header. <!-- f427c132-2df9-540b-88a6-431f25ad7e94 -->
- [ ] Kleine Core/ECS Target-Slices bzw. interne Object-Libraries vorbereiten, Novacore::Engine kompatibel halten. <!-- 480588f8-9274-5ecb-964b-67982b89af99 -->
- [ ] Gewählte ECS-/Job-/JSON-Abhängigkeiten privat kapseln, gepinnte Version/Lizenz und installierten SDK-Export prüfen. <!-- 89b6c1bd-7940-5bdf-a126-8a93c2aca4f7 -->
- [ ] SRV-05 Server-only Target-Gate und spätere Build/Platform-Planung referenzieren; keine doppelte Paketmigration. <!-- e9e06c33-3a88-55ef-954f-3ce81694b7fd -->
- [ ] Clean headless build, minimal Core/ECS consumer, installiertes SDK, Nemisis/Studio compile+link und dependency inspection durchführen. <!-- aaf93340-8e42-55d6-91d1-36d43b37d890 -->

**Abnahme:** CORE-T07/T09/T31; G6 SDK Consumer, tatsächliche Binary-Abhängigkeiten gemessen; kein Pin-Update ohne Freigabe.

**Abhängigkeiten:** ENG · P1 | CORE-02 · CORE-P05b · Gewähltes ECS-Backend über stabile World-Fassade und Storage Policies anbinden; ENG · P1 | CORE-05 · CORE-P08a · Gemeinsame Job-Fassade und enkiTS-/Taskflow-Pilot benchmarken; ENG · P1 | CORE-08 · CORE-P09a · Stabile Component Schema IDs und Property Reflection Registry entwickeln; ENG · P1 | SRV-05 · SRV-P05a · Engine Target-Abhängigkeiten und Server-only Build-Grenzen schneiden

**Quellen (gepinnt; externe Kandidaten separat):**
- [`CMakeLists.txt`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/CMakeLists.txt)
- [`engine/src/core/CMakeLists.txt`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/core/CMakeLists.txt)
- [`engine/src/ecs/CMakeLists.txt`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/ecs/CMakeLists.txt)
- [`cmake/Tests.cmake`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/cmake/Tests.cmake)
- [`cmake/novacore-revision.txt`](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/cmake/novacore-revision.txt)

**Status:** geplant; keine Implementierung, neuer Test oder Hardware-/Owner-Abnahme. Audit 06.12.2026 · Engine `b1d639714f68d0d472e1cf8e9c56786522a390ef` · Game `2abcee7e51987c221c7bb60c9b6f2874d54ce116` · Game- und UI-Consumer-Pin `4957f2de14a10a8a49c74bc18d77e3904e5375bf`. Vor Umsetzung erneut abgleichen.

**AUD-Integration (06.12.2026; offen):** AudioEngine-Fassade mit privaten Backend-Abhängigkeiten; Null/Offline ohne Device prüfen.
Kanonische Audio-Consumer: ENG · P0 | AUD-02 · AUD-P03b · SDL-Referenz und miniaudio-Backend-Piloten vergleichen (Task db361d92-7184-5951-81b9-9f3069e6ae85), ENG · P0 | AUD-02 · AUD-P03c · Allgemeine AudioEngine-Fassade und Null-/Offline-Backend bereitstellen (Task 9ef30fbf-447b-532b-94b1-aa47eaed69c6), ENG · P1 | AUD-06 · AUD-P06c · Optionalen HRTF-Spatializer mit Steam Audio evaluieren (Task c84a83fb-d716-550d-8c34-eb549f750926). Bestehende fachliche Ownership und Status unverändert; dies ist keine zusätzliche harte Voraussetzung für frühere Teilabnahmen.

**Weitere Teilschritte**

- [ ] AUD-Integration: AudioEngine-Fassade mit privaten Backend-Abhängigkeiten; Null/Offline ohne Device prüfen. <!-- 28f82d6a-4c3d-5e64-86d0-4d8aaf8d05a1 -->

`6a0def20-de17-58a6-b478-6299ec592d2d` · `Novacore` · `core-ecs` · `CORE-09` · `aaa-plan`
<!-- Nexus c6b8641a-34bf-5497-b57b-30a0f0d2c9ae | 2026-12-06T11:26:50.395Z | 2026-12-06T16:09:41.713Z -->

<a name="eng-1fb8628e"></a>

## ENG · P1 | CORE-10 · CORE-P10b · Gemeinsame Trace-/Metrics-API und CPU Critical Path messen

**Offen** · Priorität `mid` · Stufe 7 · [02 · NovaCore Engine · Roadmap & Architecture](../reference/Roadmap.md)

**Voraussetzungen**  [ENG · CORE-P07b · CPU Memory Domains und Tracking Resource als gemeinsame Basis etablieren](#eng-68e98823) · [ENG · CORE-P08b · Job Dependencies, Scope, Cancellation und Completion sicher ausführen](#eng-a02c2206)

**Direkte Folgeaufgaben**  [ENG · CORE-P10c · Strukturierte Logs, Error-Kategorien und bounded Sinks entwickeln](#eng-40169011) · [STU · CORE-P10e · Memory Inspector, Job Timeline und System Graph in Diagnostics integrieren](../../studio/tasks/CORE.md#stu-5efcc7e3) · [ENG · CORE-P01c · Core-/ECS-Contract, Benchmark, Sanitizer und SDK-Acceptance durchführen](#eng-ca416fc3) · [ENG · AUD-P05i · Master Processing, Metering und Dynamic-Range-Profile evaluieren](AUD.md#eng-116a04d5) · [ENG · AUD-P01c · Audio Trace, Mixer-Metriken und blockbasierte Echtzeit-Diagnostics bereitstellen](AUD.md#eng-d23fe0df) · [STU · AUD-P10e · Audio Diagnostics in bestehende Trace-/Memory-Ansichten einbinden](../../studio/tasks/AUD.md#stu-cabfb3db) · [STU · STU-P09a · Workspace-unabhängigen Diagnostics Capture und Source-Identität integrieren](../../studio/tasks/STU.md#stu-fc29c453)

**Bestand / Quellcode:** GameApp::MatchPhaseTimer ist RAII-Timer; RenderCpuTimings/RenderGpuTimings unterscheiden attempted/submitted/completed. Vorhandene NET/SRV/ANM/RND Telemetry weiterverwenden.

**Technische Umsetzung:**

- [ ] Trace ID mit frame/tick/world/match/job/resource revision und monotonic timestamp; CPU/GPU clocks nicht ungeprüft gleichsetzen. <!-- e1f78419-84eb-530c-96a8-e9a705435d5d -->
- [ ] RAII scope timers, per-worker events, queue latency/wait/critical path und Memory-Domain-Counters bereitstellen. <!-- 07d30390-b08d-5a1d-b8ad-982b9f8abe8e -->
- [ ] Bounded ring/export, sampling und disabled-build overhead; keine Heap-/Log-Flut je Tick. <!-- d141b334-5943-5f71-9c31-1d123c9dac9a -->
- [ ] Vorhandene MatchPhaseTimer und Renderer Timings anbinden, GPU completion nur durch RND; Tracy als optionalen Trace-Consumer evaluieren. <!-- 5cbb22d6-925a-54e1-b0d9-95064939ef40 -->
- [ ] Trace mit 1/2/12 actors und Worker A/B, skipped/failed samples, clock correlation und export budget prüfen. <!-- af77a05f-d85c-52c3-b5c8-ff6266a85c96 -->

**Abnahme:** CORE-T21/T34; reale Messwerte, P99 Framework Overhead Kandidat ≤0,15 ms im definierten Client-Workload, nicht gemessen.

**Abhängigkeiten:** ENG · P1 | CORE-04 · CORE-P07b · CPU Memory Domains und Tracking Resource als gemeinsame Basis etablieren; ENG · P1 | CORE-05 · CORE-P08b · Job Dependencies, Scope, Cancellation und Completion sicher ausführen

**Quellen (gepinnt; externe Kandidaten separat):**
- [`game/include/nemisis/GameApp.hpp`](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/include/nemisis/GameApp.hpp)
- [`engine/include/novacore/render/Renderer.hpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/include/novacore/render/Renderer.hpp)
- [`engine/src/core/Log.cpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/core/Log.cpp)
- [Referenz](https://github.com/wolfpld/tracy)

**Status:** geplant; keine Implementierung, neuer Test oder Hardware-/Owner-Abnahme. Audit 06.12.2026 · Engine `b1d639714f68d0d472e1cf8e9c56786522a390ef` · Game `2abcee7e51987c221c7bb60c9b6f2874d54ce116` · Game- und UI-Consumer-Pin `4957f2de14a10a8a49c74bc18d77e3904e5375bf`. Vor Umsetzung erneut abgleichen.

**AUD-Integration (06.12.2026; offen):** Audio Block P50/P95/P99/max, Queue, DSP, Underrun und physische Loopback-Latenz separat erfassen.
Kanonische Audio-Consumer: ENG · P1 | AUD-05 · AUD-P05i · Master Processing, Metering und Dynamic-Range-Profile evaluieren (Task 116a04d5-5c10-5fd5-ba15-14cd056fab24), ENG · P1 | AUD-11 · AUD-P01c · Audio Trace, Mixer-Metriken und blockbasierte Echtzeit-Diagnostics bereitstellen (Task d23fe0df-6100-530b-9b4a-88ebca6894b2), STU · P1 | AUD-11 · AUD-P10e · Audio Diagnostics in bestehende Trace-/Memory-Ansichten einbinden (Task cabfb3db-a793-506f-959b-a302d56d9393). Bestehende fachliche Ownership und Status unverändert; dies ist keine zusätzliche harte Voraussetzung für frühere Teilabnahmen.

**STU-Integration · 07.12.2026:** Workspace-unabhängige bounded Metrics und traces mit Prozess/World/Frame/Tick/Revision/Device, unavailable statt erfundenem 0.
Gemeinsame STU-Aufgabe: STU · P1 · STU-10 · STU-P09a · Workspace-unabhängigen Diagnostics Capture und Source-Identität integrieren (native ID `fc29c453-9325-56dc-9186-fb07b9619899`). Bestehender Fach-Scope und Status bleiben erhalten.

**Weitere Teilschritte**

- [ ] AUD-Integration: Audio Block P50/P95/P99/max, Queue, DSP, Underrun und physische Loopback-Latenz separat erfassen. <!-- d65c6161-ffe8-5350-88ee-a199d9ec6ff9 -->
- [ ] Workspace-unabhängige bounded Metrics und traces mit Prozess/World/Frame/Tick/Revision/Device, unavailable statt erfundenem 0. <!-- a99e4a3c-8315-52f6-a6aa-7325e5d958c4 -->

`1fb8628e-6db6-527b-b1c2-8ebeafcf161a` · `Novacore` · `core-ecs` · `CORE-10` · `aaa-plan`
<!-- Nexus 34045f4e-a3eb-5ef9-92b2-8cde17fcad42 | 2026-12-06T11:26:50.395Z | 2026-12-07T09:36:04.950Z -->

<a name="eng-40169011"></a>

## ENG · P1 | CORE-10 · CORE-P10c · Strukturierte Logs, Error-Kategorien und bounded Sinks entwickeln

**Offen** · Priorität `mid` · Stufe 11 · [02 · NovaCore Engine · Roadmap & Architecture](../reference/Roadmap.md)

**Voraussetzungen**  [ENG · CORE-P10b · Gemeinsame Trace-/Metrics-API und CPU Critical Path messen](#eng-1fb8628e) · [ENG · CORE-P04c · Threadsicheren Application Stop und exception-safe Lifecycle sicherstellen](#eng-0f5666b1) · [ENG · CORE-P06f · Generische bounded Command-/Event-/Snapshot-Übergabe definieren](#eng-b695ac21)

**Direkte Folgeaufgaben**  [ENG · SRV-P08d · Structured Server Logs, bounded Exporter und aggregierbare Metriken anbinden](SRV.md#eng-41304189) · [STU · CORE-P10e · Memory Inspector, Job Timeline und System Graph in Diagnostics integrieren](../../studio/tasks/CORE.md#stu-5efcc7e3) · [ENG · CORE-P01c · Core-/ECS-Contract, Benchmark, Sanitizer und SDK-Acceptance durchführen](#eng-ca416fc3) · [ENG · AUD-P01c · Audio Trace, Mixer-Metriken und blockbasierte Echtzeit-Diagnostics bereitstellen](AUD.md#eng-d23fe0df) · [STU · STU-P09a · Workspace-unabhängigen Diagnostics Capture und Source-Identität integrieren](../../studio/tasks/STU.md#stu-fc29c453)

**Bestand / Quellcode:** Logger Singleton synchron unter Mutex nach std::cout. ECS Exceptions, IO optional, Config error offsets, World optional string, Asset exception_ptr. SRV-08 besitzt Server-spezifischen Exporter.

**Technische Umsetzung:**

- [ ] LogRecord mit severity/category/time/thread/correlation und optionalen typed fields definieren; sensible Daten minimieren. <!-- 16eb2030-ff09-5371-8064-16b6b401e89f -->
- [ ] Console/rotating-file/Studio/Trace sinks mit bounded queue, sampling und critical failure path trennen. <!-- 60ad569a-a26f-5a97-9332-23365a8e37eb -->
- [ ] Typed expected errors für erwartete runtime failures/validation/capacity, Assertions für programmer invariants, fatal cleanup definieren. <!-- d61cef4b-3c86-558f-b7e1-0460f02d35b0 -->
- [ ] Backpressure/slow sink und Shutdown/flush ohne Deadlock testen; keine autoritativen Results nur als Log speichern. <!-- afff60e6-f6b9-5ec4-a28f-2c30e4d8cd3e -->
- [ ] SRV structured server log/metrics und NET trace an gemeinsame API anbinden, bestehende Log-Aufrufe kompatibel halten. <!-- 8b8f5bab-6575-5915-8b36-9bcc3f5f0a4c -->

**Abnahme:** CORE-T17/T20/T21; kein unkontrolliertes Log-Wachstum, Fehler von normalen misses unterscheiden.

**Abhängigkeiten:** ENG · P1 | CORE-10 · CORE-P10b · Gemeinsame Trace-/Metrics-API und CPU Critical Path messen; ENG · P0 | CORE-07 · CORE-P04c · Threadsicheren Application Stop und exception-safe Lifecycle sicherstellen; ENG · P1 | CORE-06 · CORE-P06f · Generische bounded Command-/Event-/Snapshot-Übergabe definieren

**Quellen (gepinnt; externe Kandidaten separat):**
- [`engine/src/core/Log.cpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/core/Log.cpp)
- [`engine/src/core/ConfigRegistry.cpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/core/ConfigRegistry.cpp)
- [`engine/src/io/FileSystem.cpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/io/FileSystem.cpp)
- [`game/include/nemisis/GameApp.hpp`](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/include/nemisis/GameApp.hpp)

**Status:** geplant; keine Implementierung, neuer Test oder Hardware-/Owner-Abnahme. Audit 06.12.2026 · Engine `b1d639714f68d0d472e1cf8e9c56786522a390ef` · Game `2abcee7e51987c221c7bb60c9b6f2874d54ce116` · Game- und UI-Consumer-Pin `4957f2de14a10a8a49c74bc18d77e3904e5375bf`. Vor Umsetzung erneut abgleichen.

**AUD-Integration (06.12.2026; offen):** Audio Callback schreibt keine synchronen Logs; bounded Metrics/Diagnostics an Service übergeben.
Kanonische Audio-Consumer: ENG · P1 | AUD-11 · AUD-P01c · Audio Trace, Mixer-Metriken und blockbasierte Echtzeit-Diagnostics bereitstellen (Task d23fe0df-6100-530b-9b4a-88ebca6894b2). Bestehende fachliche Ownership und Status unverändert; dies ist keine zusätzliche harte Voraussetzung für frühere Teilabnahmen.

**STU-Integration · 07.12.2026:** Editor/Playtest Logs nach Session und Fehlerkategorie mit bounded tails/export; keine live log flood in UI.
Gemeinsame STU-Aufgabe: STU · P1 · STU-10 · STU-P09a · Workspace-unabhängigen Diagnostics Capture und Source-Identität integrieren (native ID `fc29c453-9325-56dc-9186-fb07b9619899`). Bestehender Fach-Scope und Status bleiben erhalten.

**Weitere Teilschritte**

- [ ] AUD-Integration: Audio Callback schreibt keine synchronen Logs; bounded Metrics/Diagnostics an Service übergeben. <!-- 9882e43f-a36f-5663-a1c6-e5406e65c947 -->
- [ ] Editor/Playtest Logs nach Session und Fehlerkategorie mit bounded tails/export; keine live log flood in UI. <!-- 03df4770-bf9f-562d-9216-b781740cb0af -->

`40169011-fbf7-54be-a902-972b378281ea` · `Novacore` · `core-ecs` · `CORE-10` · `aaa-plan`
<!-- Nexus 9c1c278e-d087-52ad-934c-c3496f9a062a | 2026-12-06T11:26:50.395Z | 2026-12-07T09:36:04.950Z -->

<a name="eng-5f640952"></a>

## ENG · P1 | CORE-11 · CORE-P06g · Gemeinsame System Graph-/Snapshot-Verträge an Fachsystem-Ports pilotieren

**Offen** · Priorität `mid` · Stufe 12 · [02 · NovaCore Engine · Roadmap & Architecture](../reference/Roadmap.md)

**Voraussetzungen**  [ENG · CORE-P06e · System Graph Execution, Parallel Batches und deterministischen Publish-Vertrag implementieren](#eng-9f23abff) · [ENG · CORE-P06f · Generische bounded Command-/Event-/Snapshot-Übergabe definieren](#eng-b695ac21) · [ENG · CORE-P07a · Gemeinsame Handle-, Borrow-, Lease- und Retirement-Konventionen definieren](#eng-18ba151c) · [ENG · CORE-P09a · Stabile Component Schema IDs und Property Reflection Registry entwickeln](#eng-52df5ff5)

**Direkte Folgeaufgaben**  [ENG · CORE-P01c · Core-/ECS-Contract, Benchmark, Sanitizer und SDK-Acceptance durchführen](#eng-ca416fc3) · [STU · STU-P04f · Isolierte Preview Worlds und gemeinsame Simulation-Lifecycle etablieren](../../studio/tasks/STU.md#stu-95292489)

**Bestand / Quellcode:** SRV-03 besitzt deterministische advanceMatch-Phasen; GPL-03/08 eigene Gameplay Ports; ANM und PHY haben spezialisierte Jobs. CORE liefert Framework, keine zweite Simulation.

**Technische Umsetzung:**

- [ ] System Access Descriptors für einen kleinen rendererfreien Pilot mit vorhandenen MOV/PHY/GPL-Ports und immutable inputs definieren. <!-- fc7c8a08-2166-5629-8c42-61ae363d91b8 -->
- [ ] Serial reference und parallel read-only/independent batches vergleichen, structural commit über kanonischen Buffer. <!-- dcb59a08-6e72-5749-8054-55d3e75b446c -->
- [ ] Renderer Extraction und NET Snapshot auf zusammengehörige revisions binden; kein direct mutation aus Consumer. <!-- 1dec1d46-a7e3-5e32-a403-33cc23592436 -->
- [ ] Fachsystem-Gates für Jolt Contact Capture, Gameplay event conflicts, remote pose and asset lifetime als separate prerequisites dokumentieren. <!-- 64e451c1-51dd-54a0-b6ad-96b95c0e2dbe -->
- [ ] First divergence, queue/critical path, worker count, failure und repeated world reset messen; nur kompatible Slices aktivieren. <!-- c12f8dda-dca2-54e7-9033-14d28e8e21ec -->

**Abnahme:** CORE-T11/T18/T20/T33/T34; fachliche Implementierungen in vorhandenen SRV/PHY/ANM/NET-Tasks, kein Zwang zur Vollmigration.

**Abhängigkeiten:** ENG · P1 | CORE-06 · CORE-P06e · System Graph Execution, Parallel Batches und deterministischen Publish-Vertrag implementieren; ENG · P1 | CORE-06 · CORE-P06f · Generische bounded Command-/Event-/Snapshot-Übergabe definieren; ENG · P1 | CORE-04 · CORE-P07a · Gemeinsame Handle-, Borrow-, Lease- und Retirement-Konventionen definieren; ENG · P1 | CORE-08 · CORE-P09a · Stabile Component Schema IDs und Property Reflection Registry entwickeln

**Quellen (gepinnt; externe Kandidaten separat):**
- [`game/src/net/MatchSimulation.cpp`](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/net/MatchSimulation.cpp)
- [`engine/src/physics/RigidBodyWorld.cpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/physics/RigidBodyWorld.cpp)
- [`engine/include/novacore/render/Renderer.hpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/include/novacore/render/Renderer.hpp)
- [`engine/src/net/SnapshotReplication.cpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/net/SnapshotReplication.cpp)

**Status:** geplant; keine Implementierung, neuer Test oder Hardware-/Owner-Abnahme. Audit 06.12.2026 · Engine `b1d639714f68d0d472e1cf8e9c56786522a390ef` · Game `2abcee7e51987c221c7bb60c9b6f2874d54ce116` · Game- und UI-Consumer-Pin `4957f2de14a10a8a49c74bc18d77e3904e5375bf`. Vor Umsetzung erneut abgleichen.

`5f640952-b564-5e9f-97ef-27f0b53657f2` · `Novacore` · `core-ecs` · `CORE-11` · `aaa-plan`
<!-- Nexus 91f4182f-5d1f-5c75-a490-cc6944e6fc15 | 2026-12-06T11:26:50.395Z | 2026-12-06T11:26:50.395Z -->

<a name="eng-ca416fc3"></a>

## ENG · P0 | CORE-12 · CORE-P01c · Core-/ECS-Contract, Benchmark, Sanitizer und SDK-Acceptance durchführen

**Offen** · Priorität `high` · Stufe 13 · [02 · NovaCore Engine · Roadmap & Architecture](../reference/Roadmap.md)

**Voraussetzungen**  [ENG · CORE-P06e · System Graph Execution, Parallel Batches und deterministischen Publish-Vertrag implementieren](#eng-9f23abff) · [ENG · CORE-P04d · Runtime Service Registry und Startup-/Shutdown-Dependencies organisieren](#eng-c076a1cd) · [ENG · CORE-P09b · Versionierte Component Serialization und Schema Migration bereitstellen](#eng-e473ac1b) · [ENG · CORE-P03e · ConfigRegistry Last Known Good und transaktionale Publication einführen](#eng-98b3b884) · [ENG · CORE-P10a · Core-/ECS-Buildgrenzen und öffentliche Backend-Fassade vorbereiten](#eng-6a0def20) · [ENG · CORE-P10b · Gemeinsame Trace-/Metrics-API und CPU Critical Path messen](#eng-1fb8628e) · [ENG · CORE-P10c · Strukturierte Logs, Error-Kategorien und bounded Sinks entwickeln](#eng-40169011) · [ENG · CORE-P06g · Gemeinsame System Graph-/Snapshot-Verträge an Fachsystem-Ports pilotieren](#eng-5f640952) · [ENG · CORE-P08e · Sky- und Capture-Worker an Core-Lifetime und Lane-Verträge anbinden](#eng-447ceef4)

**Direkte Folgeaufgaben**  [NEM · CORE-P10g · Nemisis Core-Consumer, Replay- und 6v6-Parität abnehmen](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/CORE.md#nem-7f52d76a) · [STU · CORE-P10h · Core-/ECS-Inspector und Studio-to-Game-to-Headless-Roundtrip abnehmen](../../studio/tasks/CORE.md#stu-e6c1caa3) · [ENG · AUD-P01d · Audio Engine Contract-, Device- und Real-time-Soak-Gates abnehmen](AUD.md#eng-0ddfb433)

**Bestand / Quellcode:** Vorhandene novacore_smoke_tests testWorldLifetime, FixedStep, FileChange, Config, Registry; Ubuntu 22/22 und SDK 1/1 sind frühere CI-Nachweise, keine CORE-Neuprüfung.

**Technische Umsetzung:**

- [ ] CORE-T01–T34 als isolierte und integrierte Contracts ausführen; alte Smoke-, WorldJson-, glTF- und fachliche Regressionen erhalten. <!-- 96555be7-8167-52f8-9c56-ab241ff277b0 -->
- [ ] ASan/UBSan/TSan geeigneter CPU-Builds, Fuzzing, fault injection, allocator/cancellation/structural invariants und soak prüfen. <!-- 1380a66d-9781-50af-af28-3df10c0360a1 -->
- [ ] ECS HashMap vs ausgewähltes Backend, Jobs serial vs 1/2/4/8 worker, memory/critical path und 12–100000 synthetische entities benchmarken. <!-- 3b251dd2-184d-5abe-b76b-89d8f8677378 -->
- [ ] Headless und installed SDK mit gepinnten Dependencies, private API und Binary-Dependency-Gates; Cross-Compiler/Architecture separat. <!-- 6289fb12-ec00-5591-a7fe-f397666b0dac -->
- [ ] G1–G8 nachvollziehbar protokollieren; offene Consumer-, physische GPU- und Owner-Gates nicht als bestanden markieren. <!-- 50cf8d10-cf29-578e-9db6-9f490666b6a9 -->

**Abnahme:** CORE-T01–34; reproduzierbare Core-Evidenz, gemessene Kapazitäts-/Memory-/Performancegrenzen, keine fiktiven Ergebnisse.

**Abhängigkeiten:** ENG · P1 | CORE-06 · CORE-P06e · System Graph Execution, Parallel Batches und deterministischen Publish-Vertrag implementieren; ENG · P1 | CORE-07 · CORE-P04d · Runtime Service Registry und Startup-/Shutdown-Dependencies organisieren; ENG · P1 | CORE-08 · CORE-P09b · Versionierte Component Serialization und Schema Migration bereitstellen; ENG · P0 | CORE-08 · CORE-P03e · ConfigRegistry Last Known Good und transaktionale Publication einführen; ENG · P1 | CORE-09 · CORE-P10a · Core-/ECS-Buildgrenzen und öffentliche Backend-Fassade vorbereiten; ENG · P1 | CORE-10 · CORE-P10b · Gemeinsame Trace-/Metrics-API und CPU Critical Path messen; ENG · P1 | CORE-10 · CORE-P10c · Strukturierte Logs, Error-Kategorien und bounded Sinks entwickeln; ENG · P1 | CORE-11 · CORE-P06g · Gemeinsame System Graph-/Snapshot-Verträge an Fachsystem-Ports pilotieren; ENG · P1 | CORE-05 · CORE-P08e · Sky- und Capture-Worker an Core-Lifetime und Lane-Verträge anbinden

**Quellen (gepinnt; externe Kandidaten separat):**
- [`tests/novacore_smoke_tests.cpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tests/novacore_smoke_tests.cpp)
- [`cmake/Tests.cmake`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/cmake/Tests.cmake)
- [`CMakeLists.txt`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/CMakeLists.txt)
- [Referenz](https://github.com/YoungJibbit95/Novacore-Engine/actions/runs/47498348281)

**Status:** geplant; keine Implementierung, neuer Test oder Hardware-/Owner-Abnahme. Audit 06.12.2026 · Engine `b1d639714f68d0d472e1cf8e9c56786522a390ef` · Game `2abcee7e51987c221c7bb60c9b6f2874d54ce116` · Game- und UI-Consumer-Pin `4957f2de14a10a8a49c74bc18d77e3904e5375bf`. Vor Umsetzung erneut abgleichen.

**AUD-Integration (06.12.2026; offen):** Audio-Adapter auf Core Lifetime, Queue und Memory-Budget inklusive geeigneter Sanitizer-Tests prüfen.
Kanonische Audio-Consumer: ENG · P0 | AUD-12 · AUD-P01d · Audio Engine Contract-, Device- und Real-time-Soak-Gates abnehmen (Task 0ddfb433-fce7-5e75-868b-8f5a601a5fcb). Bestehende fachliche Ownership und Status unverändert; dies ist keine zusätzliche harte Voraussetzung für frühere Teilabnahmen.

**Weitere Teilschritte**

- [ ] AUD-Integration: Audio-Adapter auf Core Lifetime, Queue und Memory-Budget inklusive geeigneter Sanitizer-Tests prüfen. <!-- 27cad4ce-a3a1-5902-989e-09abfaf6216e -->

`ca416fc3-933c-57b7-992e-693cb1ced210` · `Novacore` · `core-ecs` · `CORE-12` · `aaa-plan`
<!-- Nexus df8881b1-bf2f-59c4-9fe2-6cde74cffc74 | 2026-12-06T11:26:50.395Z | 2026-12-06T16:09:41.713Z -->
