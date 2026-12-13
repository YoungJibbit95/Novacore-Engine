# NovaCore Engine · Gameplay-Framework

[Gemeinsame Integration](../../README.md) · [NovaCore Engine](../README.md) · [Nemisis](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/README.md) · [NovaCore Studio](../../studio/README.md)

20 Aufgaben · [Reihenfolge](../../ORDER.md) · [Nemisis](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/GPL.md) · [NovaCore Studio](../../studio/tasks/GPL.md)

| Aufgabe | Nexus | Stufe | Direkte Voraussetzungen |
| --- | --- | ---: | ---: |
| [GPL-01 · GPL-P02b · Semantisch transaktionalen Gameplay-Reload an AST/Core anbinden](#eng-916b29a5) | P0 · Offen | 13 | 3 |
| [GPL-02 · GPL-P02d · Typisierte Gameplay Definition Schemas und AST-Handles definieren](#eng-edcdf338) | P0 · Offen | 14 | 5 |
| [GPL-02 · GPL-P05a · Gameplay Tags und Conditions mit eindeutiger Source-Ownership entwickeln](#eng-19c1e39a) | P1 · Offen | 18 | 3 |
| [GPL-03 · GPL-P01b · Schmalen GameplayTickContext und gemeinsame System-Ports definieren](#eng-fa7adce2) | P0 · Offen | 21 | 3 |
| [GPL-03 · GPL-P03c · Character-Archetype, Possession und Life-Generation-Vertrag schneiden](#eng-8652600d) | P0 · Offen | 23 | 5 |
| [GPL-04 · GPL-P05b · Attribute Set und deterministische Modifier-Aggregation entwickeln](#eng-03908cbf) | P1 · Offen | 19 | 3 |
| [GPL-04 · GPL-P05c · Bounded Gameplay Effects, Lifetime und Stacking implementieren](#eng-b4d49799) | P1 · Offen | 20 | 2 |
| [GPL-05 · GPL-P06a · Allgemeinen Ability Lifecycle mit validierten Activation Results entwickeln](#eng-d645a23c) | P1 · Offen | 22 | 5 |
| [GPL-05 · GPL-P06b · Deterministische Action Arbitration und Channel-Policies definieren](#eng-0f15489b) | P1 · Offen | 23 | 4 |
| [GPL-06 · GPL-P04c · Individuelle Item Instance IDs und Ownership-State definieren](#eng-e84dfc0f) | P0 · Offen | 24 | 2 |
| [GPL-06 · GPL-P07a · Slot-basiertes Inventory und atomare Transfers entwickeln](#eng-742dcdfb) | P1 · Offen | 25 | 2 |
| [GPL-06 · GPL-P07b · Attachment Compatibility und revisionsbasierte Effective Definition kompilieren](#eng-194c07da) | P1 · Offen | 20 | 4 |
| [GPL-07 · GPL-P07e · Generische Interaction Definitions, Candidate- und Commit-Vertrag entwickeln](#eng-5f36529c) | P1 · Offen | 26 | 4 |
| [GPL-07 · GPL-P07g · Gameplay Entity Factory und Prefab-Component-Vertrag vorbereiten](#eng-942bb6b5) | P1 · Offen | 27 | 5 |
| [GPL-08 · GPL-P08a · Typisierte Gameplay Result Events und immutable Commit Batches definieren](#eng-d1c73144) | P1 · Offen | 24 | 6 |
| [GPL-08 · GPL-P08c · Game Mode Interface und explizite Team Identity schneiden](#eng-3b417de8) | P1 · Offen | 23 | 3 |
| [GPL-09 · GPL-P09b · Gameplay Component Schemas auf gemeinsamer NET Registry definieren](#eng-af20ce34) | P1 · Offen | 25 | 5 |
| [GPL-09 · GPL-P09d · Gameplay Runtime Hot Paths und bounded Ressourcenbudgets messen](#eng-5b452559) | P1 · Offen | 25 | 5 |
| [GPL-11 · GPL-P10e · Begrenzten typisierten Gameplay Graph Compiler als Pilot evaluieren](#eng-1350beb2) | P2 · Offen | 27 | 5 |
| [GPL-12 · GPL-P01d · Gameplay Framework Contract und Headless SDK Acceptance abnehmen](#eng-16ac0c02) | P0 · Offen | 28 | 10 |

<a name="eng-916b29a5"></a>

## ENG · P0 | GPL-01 · GPL-P02b · Semantisch transaktionalen Gameplay-Reload an AST/Core anbinden

**Offen** · Priorität `high` · Stufe 13 · [02 · NovaCore Engine · Roadmap & Architecture](../reference/Roadmap.md)

**Voraussetzungen**  [ENG · Transaktionalen Reimport und Hot Reload mit Revision Swap entwickeln](AST.md#eng-b3510e93) · [NEM · GPL-P02a · Gameplay-Definitionen vor Registry-Mutation vollständig validieren](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/GPL.md#nem-b942ecc2) · [ENG · CORE-P03e · ConfigRegistry Last Known Good und transaktionale Publication einführen](CORE.md#eng-98b3b884)

**Direkte Folgeaufgaben**  [ENG · GPL-P02d · Typisierte Gameplay Definition Schemas und AST-Handles definieren](#eng-edcdf338) · [ENG · GPL-P01d · Gameplay Framework Contract und Headless SDK Acceptance abnehmen](#eng-16ac0c02)

**Bestand / Quellcode:** ConfigRegistry hält parse-valid Document, bei Parse-/Read-Fehler loaded=false; WeaponSystem löscht Registry vor semantischer Validierung.

**Technische Umsetzung:**

- [ ] Candidate-Parse und Domain-Validation vom aktiven Runtime Asset trennen. <!-- 734dff84-dded-5cba-a505-841f4539ec73 -->
- [ ] Gemeinsamen AST Revision-Swap/Lease-Vertrag konsumieren statt zweite Asset Registry entwickeln. <!-- 6861d261-f0aa-5890-84e0-19dcee6c9b7f -->
- [ ] Fehlgeschlagene Reads, Syntax, Referenzen und Semantik mit Diagnose behandeln; gültige Revision erhalten. <!-- 86d2f33b-0239-5d4a-9809-ec62b9230aa7 -->
- [ ] Development Reload nur an Tick Boundary committen; laufenden Match-Pin nicht verändern. <!-- 5ecb231d-2354-525e-ad29-294f9d16ed83 -->
- [ ] Reimport, Save/Reload, alte Leases und fehlgeschlagene Publication testen. <!-- 6a584b19-5c7b-5f11-8f14-e48defd4a497 -->

**Abnahme:** GPL-T03/T26: letzte gültige Revision bleibt verfügbar; keine Teilpublikation.

**Abhängigkeiten:** ENG · P1 | AST-07 · Transaktionalen Reimport und Hot Reload mit Revision Swap entwickeln; NEM · P0 | GPL-01 · GPL-P02a · Gameplay-Definitionen vor Registry-Mutation vollständig validieren

**Quellen (gepinnt):**
- [engine/src/core/ConfigRegistry.cpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/core/ConfigRegistry.cpp)
- [engine/include/novacore/core/ConfigRegistry.hpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/include/novacore/core/ConfigRegistry.hpp)
- [game/src/weapons/WeaponSystem.cpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/weapons/WeaponSystem.cpp)

**Status:** geplant; keine Implementierung, neuer Test oder Hardware-/Owner-Abnahme. Audit 06.12.2026 · Novacore `b1d639714f68d0d472e1cf8e9c56786522a390ef` · Nemisis `2abcee7e51987c221c7bb60c9b6f2874d54ce116` · Game-Consumer-Pin `4957f2de14a10a8a49c74bc18d77e3904e5375bf` (aus bisherigen Pin-Prüfungen; Engine main ≠ Consumer).

**CORE Consumer-Ergänzung · 06.12.2026:** Core typed Config/Last Known Good Publication verwenden; GPL fachliche Definition Validation und AST Revision-Swap bleiben separat.

**Weitere Teilschritte**

- [ ] Core typed Config/Last Known Good Publication verwenden; GPL fachliche Definition Validation und AST Revision-Swap bleiben separat. <!-- 1d86f38e-f0eb-5241-9a24-eeec508d20bc -->

`916b29a5-9404-5ec8-9cf1-ca174c6b265e` · `Novacore` · `gameplay-framework` · `GPL-01` · `aaa-plan`
<!-- Nexus 9a821f8d-f976-544b-b83a-687e80300603 | 2026-12-06T10:18:02.646Z | 2026-12-06T11:26:50.395Z -->

<a name="eng-edcdf338"></a>

## ENG · P0 | GPL-02 · GPL-P02d · Typisierte Gameplay Definition Schemas und AST-Handles definieren

**Offen** · Priorität `high` · Stufe 14 · [02 · NovaCore Engine · Roadmap & Architecture](../reference/Roadmap.md)

**Voraussetzungen**  [ENG · GUID, Revision und atomare Registry-Mounts einführen](AST.md#eng-73a3d481) · [ENG · AST-P04 · Typisierten Dependency Resolver und Load Plans entwickeln](AST.md#eng-269226ed) · [ENG · Bestehende Cooker in versionierte Rezepte und Build Graph integrieren](AST.md#eng-d5bcdb3e) · [ENG · Typisierte Asset Handles, Revisionen und CPU-Leases entwickeln](AST.md#eng-dd651d0b) · [ENG · GPL-P02b · Semantisch transaktionalen Gameplay-Reload an AST/Core anbinden](#eng-916b29a5)

**Direkte Folgeaufgaben**  [ENG · GPL-P05a · Gameplay Tags und Conditions mit eindeutiger Source-Ownership entwickeln](#eng-19c1e39a) · [ENG · GPL-P03c · Character-Archetype, Possession und Life-Generation-Vertrag schneiden](#eng-8652600d) · [ENG · GPL-P05b · Attribute Set und deterministische Modifier-Aggregation entwickeln](#eng-03908cbf) · [ENG · GPL-P04c · Individuelle Item Instance IDs und Ownership-State definieren](#eng-e84dfc0f) · [ENG · GPL-P07b · Attachment Compatibility und revisionsbasierte Effective Definition kompilieren](#eng-194c07da) · [ENG · GPL-P07g · Gameplay Entity Factory und Prefab-Component-Vertrag vorbereiten](#eng-942bb6b5) · [ENG · GPL-P08c · Game Mode Interface und explizite Team Identity schneiden](#eng-3b417de8) · [NEM · GPL-P09a · GPL Definition Closure in vorhandenes Match Compatibility Manifest integrieren](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/GPL.md#nem-ae86e681) · [STU · GPL-P10a · Character Archetype und Attribute/Effect Inspector integrieren](../../studio/tasks/GPL.md#stu-a0a94a52)

**Bestand / Quellcode:** Novacore CMake enthält kein separates gameplay-Subsystem; AST Registry/Leases bereits geplant. WeaponDefinition ist ein brauchbarer erster Consumer.

**Technische Umsetzung:**

- [ ] Character/Item/Ability/Effect/Mode-Schema mit Version, Stable ID, Referenzen und Domänenvertrag schneiden. <!-- 1941f529-1a86-5821-a3fa-348b8e7b4139 -->
- [ ] Authoring- und Runtime-Representation trennen; AST GUID/Revision/Lease wiederverwenden. <!-- 0845c943-653d-5b66-9dbf-5272424c2665 -->
- [ ] Compiler für kleine validierte Definition Sets und vorbereitete Indices erstellen. <!-- aa9c798c-ac53-5e14-b556-39cada3c2872 -->
- [ ] Gesamte Byte-/Count-Budgets und Fehlerpfade definieren; keine zweite Registry neben AST. <!-- 0f1c6d7f-85fb-56ae-81c0-e34d178603a1 -->
- [ ] Stabilen C++-Consumer und Schema-/Referenz-/Revisionstests bereitstellen. <!-- 58660acc-494b-591d-af8c-18505797962d -->

**Abnahme:** GPL-T02/T03/T04/T26; immutable, rendererfreie Gameplay Definition Sets.

**Abhängigkeiten:** ENG · P0 | AST-03 · GUID, Revision und atomare Registry-Mounts einführen; ENG · P0 | AST-03 · AST-P04 · Typisierten Dependency Resolver und Load Plans entwickeln; ENG · P0 | AST-04 · Bestehende Cooker in versionierte Rezepte und Build Graph integrieren; ENG · P0 | AST-07 · Typisierte Asset Handles, Revisionen und CPU-Leases entwickeln; ENG · P0 | GPL-01 · GPL-P02b · Semantisch transaktionalen Gameplay-Reload an AST/Core anbinden

**Quellen (gepinnt):**
- [CMakeLists.txt](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/CMakeLists.txt)
- [game/include/nemisis/weapons/WeaponTypes.hpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/include/nemisis/weapons/WeaponTypes.hpp)
- [game/include/nemisis/player/PlayerComponents.hpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/include/nemisis/player/PlayerComponents.hpp)

**Status:** geplant; keine Implementierung, neuer Test oder Hardware-/Owner-Abnahme. Audit 06.12.2026 · Novacore `b1d639714f68d0d472e1cf8e9c56786522a390ef` · Nemisis `2abcee7e51987c221c7bb60c9b6f2874d54ce116` · Game-Consumer-Pin `4957f2de14a10a8a49c74bc18d77e3904e5375bf` (aus bisherigen Pin-Prüfungen; Engine main ≠ Consumer).

**CORE Consumer-Ergänzung · 06.12.2026:** Gameplay Definition Schemas und archetypes referenzieren stabile Component/Field IDs und Property metadata aus Core Reflection; AST handles und GPL semantics bleiben Owner.

**Weitere Teilschritte**

- [ ] Gameplay Definition Schemas und archetypes referenzieren stabile Component/Field IDs und Property metadata aus Core Reflection; AST handles und GPL semantics bleiben Owner. <!-- 3ff01227-79f7-5a1f-aeae-86972fbec3be -->

`edcdf338-23a5-5c5b-8609-d67ec5e47cb4` · `Novacore` · `gameplay-framework` · `GPL-02` · `aaa-plan`
<!-- Nexus fa3e808c-14e5-5976-b739-8d6b0e44afa3 | 2026-12-06T10:18:02.646Z | 2026-12-06T11:26:50.395Z -->

<a name="eng-19c1e39a"></a>

## ENG · P1 | GPL-02 · GPL-P05a · Gameplay Tags und Conditions mit eindeutiger Source-Ownership entwickeln

**Offen** · Priorität `mid` · Stufe 18 · [02 · NovaCore Engine · Roadmap & Architecture](../reference/Roadmap.md)

**Voraussetzungen**  [ENG · GPL-P02d · Typisierte Gameplay Definition Schemas und AST-Handles definieren](#eng-edcdf338) · [NEM · MOV-P04 · Support, Locomotion, Stance, Traversal und Ability State entkoppeln](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/MOV.md#nem-386832c1) · [ENG · Deterministischen Movement Intent-/Transition-Resolver entwickeln](MOV.md#eng-3abe4eb1)

**Direkte Folgeaufgaben**  [ENG · GPL-P05b · Attribute Set und deterministische Modifier-Aggregation entwickeln](#eng-03908cbf) · [ENG · GPL-P06a · Allgemeinen Ability Lifecycle mit validierten Activation Results entwickeln](#eng-d645a23c) · [ENG · GPL-P07a · Slot-basiertes Inventory und atomare Transfers entwickeln](#eng-742dcdfb)

**Bestand / Quellcode:** MovementTechState und PlayerMovementState enthalten typisierte Flags; allgemeine Tags wurden nicht nachgewiesen.

**Technische Umsetzung:**

- [ ] Hierarchische Authoring-Namen in kompakte stabile Runtime-IDs kompilieren. <!-- 45e680c1-8cf5-51b6-b461-14aa5c3cdb86 -->
- [ ] Derived, Definition, Granted, Temporary und Match Tags unterscheiden. <!-- 61619397-48a3-506f-9b80-bab64bd8d435 -->
- [ ] All/Any/Forbidden-Conditions mit dokumentierter Parent-Tag-Semantik definieren. <!-- 0b927088-efb7-5011-a717-67f58393849e -->
- [ ] Source-/Lifetime-Tracking und deterministische Mehrfachvergabe/Entfernung testen. <!-- dcceeea5-2878-5946-baa9-9a9597da6962 -->
- [ ] Derived Tags ausschließlich aus kanonischem State erzeugen; keine zweite State Machine. <!-- 079c5347-c667-554e-b346-6a1067cc54d0 -->

**Abnahme:** GPL-T18/T20; Conditions reproduzierbar, Tags widersprechen bestätigtem State nicht.

**Abhängigkeiten:** ENG · P0 | GPL-02 · GPL-P02d · Typisierte Gameplay Definition Schemas und AST-Handles definieren; NEM · P0 | MOV-02 · MOV-P04 · Support, Locomotion, Stance, Traversal und Ability State entkoppeln; ENG · P0 | MOV-02 · Deterministischen Movement Intent-/Transition-Resolver entwickeln

**Quellen (gepinnt):**
- [game/include/nemisis/movement/MovementTech.hpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/include/nemisis/movement/MovementTech.hpp)
- [game/include/nemisis/movement/MovementSystem.hpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/include/nemisis/movement/MovementSystem.hpp)

**Status:** geplant; keine Implementierung, neuer Test oder Hardware-/Owner-Abnahme. Audit 06.12.2026 · Novacore `b1d639714f68d0d472e1cf8e9c56786522a390ef` · Nemisis `2abcee7e51987c221c7bb60c9b6f2874d54ce116` · Game-Consumer-Pin `4957f2de14a10a8a49c74bc18d77e3904e5375bf` (aus bisherigen Pin-Prüfungen; Engine main ≠ Consumer).

`19c1e39a-e227-5f0e-9e77-04b433f7632c` · `Novacore` · `gameplay-framework` · `GPL-02` · `aaa-plan`
<!-- Nexus 5f469d71-6fa8-557c-a0e3-8a0b6f33f6f6 | 2026-12-06T10:18:02.646Z | 2026-12-06T10:18:02.646Z -->

<a name="eng-fa7adce2"></a>

## ENG · P0 | GPL-03 · GPL-P01b · Schmalen GameplayTickContext und gemeinsame System-Ports definieren

**Offen** · Priorität `high` · Stufe 21 · [02 · NovaCore Engine · Roadmap & Architecture](../reference/Roadmap.md)

**Voraussetzungen**  [NEM · GPL-P01a · Gemeinsame Gameplay-Baseline für Training, Private Match und Host erfassen](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/GPL.md#nem-50be4ffe) · [ENG · SRV-P06a · Isolierte MatchInstance und immutable Simulation Snapshots definieren](SRV.md#eng-eaff4db6) · [NEM · SRV-P06b · Nemisis advanceMatch an einen deterministischen Tick-Systemgraph anbinden](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/SRV.md#nem-b86f2ba5)

**Direkte Folgeaufgaben**  [ENG · GPL-P03c · Character-Archetype, Possession und Life-Generation-Vertrag schneiden](#eng-8652600d) · [NEM · GPL-P01c · Gemeinsame Gameplay-Systeme aus GameApp und MatchArena extrahieren](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/GPL.md#nem-63d5e887) · [ENG · GPL-P06a · Allgemeinen Ability Lifecycle mit validierten Activation Results entwickeln](#eng-d645a23c) · [ENG · GPL-P08a · Typisierte Gameplay Result Events und immutable Commit Batches definieren](#eng-d1c73144) · [ENG · GPL-P08c · Game Mode Interface und explizite Team Identity schneiden](#eng-3b417de8)

**Bestand / Quellcode:** Lokale ECS Components und Duelist besitzen gemeinsame State-Typen, aber getrennte Integrationsphasen; SRV Single Writer ist geplant.

**Technische Umsetzung:**

- [ ] Gemeinsame System-Inputs und Outputs ohne Render-/DevRange-Abhängigkeit inventarisieren. <!-- ca881e13-b9c8-5d3e-8aff-dfc23156c167 -->
- [ ] Tick, manifest, authority, entity/life und Event-Sink explizit führen. <!-- ee7535ed-f1a2-5a9b-ae2b-11562fddbd91 -->
- [ ] ECS- und kompakte Match-State-Adapter zulassen, ohne ECS-Rewrite zu erzwingen. <!-- da79913d-e6bf-5df2-8f40-89f6c1c08700 -->
- [ ] SRV Single-Writer und feste Commit-Phasen als Voraussetzung nutzen. <!-- c61c41cb-0d74-59f6-9fe5-7ad79f0c3f19 -->
- [ ] Kleine rendererfreie Test-World mit beiden State-Adaptern betreiben. <!-- 481219b1-8a3b-5e4e-9537-273697a6429a -->

**Abnahme:** GPL-T01/T30; gemeinsame Simulationsfunktionen, keine zweite World/Clock.

**Abhängigkeiten:** NEM · P0 | GPL-00 · GPL-P01a · Gemeinsame Gameplay-Baseline für Training, Private Match und Host erfassen; ENG · P0 | SRV-03 · SRV-P06a · Isolierte MatchInstance und immutable Simulation Snapshots definieren; NEM · P0 | SRV-03 · SRV-P06b · Nemisis advanceMatch an einen deterministischen Tick-Systemgraph anbinden

**Quellen (gepinnt):**
- [engine/include/novacore/ecs/World.hpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/include/novacore/ecs/World.hpp)
- [game/src/net/MatchSimulation.cpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/net/MatchSimulation.cpp)
- [game/include/nemisis/net/FacilityMatch.hpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/include/nemisis/net/FacilityMatch.hpp)

**Status:** geplant; keine Implementierung, neuer Test oder Hardware-/Owner-Abnahme. Audit 06.12.2026 · Novacore `b1d639714f68d0d472e1cf8e9c56786522a390ef` · Nemisis `2abcee7e51987c221c7bb60c9b6f2874d54ce116` · Game-Consumer-Pin `4957f2de14a10a8a49c74bc18d77e3904e5375bf` (aus bisherigen Pin-Prüfungen; Engine main ≠ Consumer).

**CORE Consumer-Ergänzung · 06.12.2026:** GameplayTickContext mit CORE TickContext und System Access Descriptors verbinden; bestehende ECS- und kompakte Match-State-Adapter zulassen.

**Weitere Teilschritte**

- [ ] GameplayTickContext mit CORE TickContext und System Access Descriptors verbinden; bestehende ECS- und kompakte Match-State-Adapter zulassen. <!-- bbf21ccd-6e45-5fc0-8540-4575298cc43e -->

`fa7adce2-7d7c-51c7-95f8-6857e11e7362` · `Novacore` · `gameplay-framework` · `GPL-03` · `aaa-plan`
<!-- Nexus 19dcb177-5cc5-5f45-8a2f-e890f3cd0181 | 2026-12-06T10:18:02.646Z | 2026-12-06T11:26:50.395Z -->

<a name="eng-8652600d"></a>

## ENG · P0 | GPL-03 · GPL-P03c · Character-Archetype, Possession und Life-Generation-Vertrag schneiden

**Offen** · Priorität `high` · Stufe 23 · [02 · NovaCore Engine · Roadmap & Architecture](../reference/Roadmap.md)

**Voraussetzungen**  [ENG · GPL-P01b · Schmalen GameplayTickContext und gemeinsame System-Ports definieren](#eng-fa7adce2) · [ENG · GPL-P02d · Typisierte Gameplay Definition Schemas und AST-Handles definieren](#eng-edcdf338) · [NEM · SRV-P04b · Match Roster, Slot Reservation und Team-Zuordnung validieren](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/SRV.md#nem-7fc66a8b) · [NEM · SRV-P06c · Autoritative Spawn- und Respawn-Validierung erweitern](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/SRV.md#nem-b346d109) · [ENG · CORE-P02d · Transaktionalen Entity Builder und Component-Lifetime-Contract entwickeln](CORE.md#eng-d22f47f0)

**Direkte Folgeaufgaben**  [NEM · GPL-P03d · Lokale Reset- und Match-Respawn-Operationen zusammenführen](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/GPL.md#nem-f18c2241) · [ENG · GPL-P04c · Individuelle Item Instance IDs und Ownership-State definieren](#eng-e84dfc0f) · [ENG · GPL-P08a · Typisierte Gameplay Result Events und immutable Commit Batches definieren](#eng-d1c73144) · [STU · GPL-P10a · Character Archetype und Attribute/Effect Inspector integrieren](../../studio/tasks/GPL.md#stu-a0a94a52) · [ENG · GPL-P01d · Gameplay Framework Contract und Headless SDK Acceptance abnehmen](#eng-16ac0c02) · [ENG · AUD-P02a · Audio Event Request als typisierten Consumer gemeinsamer Gameplay-Events definieren](AUD.md#eng-edc58c6e) · [NEM · AUD-P02d · Audio-World-/Life-Reset und alte Voice-Lifetimes kontrollieren](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/AUD.md#nem-7ed6d641)

**Bestand / Quellcode:** PlayerIdentity, LocalPlayer, Duelist.spawnTick und Match-Roster sind getrennte vorhandene Daten. ECS EntityId ist generational.

**Technische Umsetzung:**

- [ ] Player Session, Controller Ownership, Character Life und Presentation Lifetime trennen. <!-- c43e254b-b27c-5336-896d-1d8f07786f20 -->
- [ ] Character Archetype mit AST-Referenzen und validierten Components definieren. <!-- ea9e0b64-13e1-5915-9732-3f06fc69befb -->
- [ ] Life-Transitionen und erforderliche Invalidierungen explizit machen. <!-- 27f68165-dc92-52e1-b6e0-105631ce5123 -->
- [ ] Spawn-/Respawn-Transaction an vorhandene SRV/PHY-Candidate-Validierung anbinden. <!-- 84deac48-3b6f-5e70-8587-39bc0b1f974b -->
- [ ] Owner/Controller-Wechsel, alte IDs und fehlgeschlagene Initialisierung als Invariants testen. <!-- dd96300e-6abf-58b4-8a78-37069b54fc33 -->

**Abnahme:** GPL-T15; keine Mutation alter Life, kein eigener Spawn-Geometrie-Solver.

**Abhängigkeiten:** ENG · P0 | GPL-03 · GPL-P01b · Schmalen GameplayTickContext und gemeinsame System-Ports definieren; ENG · P0 | GPL-02 · GPL-P02d · Typisierte Gameplay Definition Schemas und AST-Handles definieren; NEM · P1 | SRV-04 · SRV-P04b · Match Roster, Slot Reservation und Team-Zuordnung validieren; NEM · P1 | SRV-04 · SRV-P06c · Autoritative Spawn- und Respawn-Validierung erweitern

**Quellen (gepinnt):**
- [engine/src/ecs/World.cpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/ecs/World.cpp)
- [game/include/nemisis/player/PlayerComponents.hpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/include/nemisis/player/PlayerComponents.hpp)
- [game/include/nemisis/net/FacilityMatch.hpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/include/nemisis/net/FacilityMatch.hpp)

**Status:** geplant; keine Implementierung, neuer Test oder Hardware-/Owner-Abnahme. Audit 06.12.2026 · Novacore `b1d639714f68d0d472e1cf8e9c56786522a390ef` · Nemisis `2abcee7e51987c221c7bb60c9b6f2874d54ce116` · Game-Consumer-Pin `4957f2de14a10a8a49c74bc18d77e3904e5375bf` (aus bisherigen Pin-Prüfungen; Engine main ≠ Consumer).

**CORE Consumer-Ergänzung · 06.12.2026:** Core EntityBuilder/WorldId/Epoch und stable refs nutzen; Character LifeGeneration, Possession, Inventory-/Respawn-Regeln bleiben GPL/SRV.

**AUD-Integration (06.12.2026; offen):** Life Generation und Actor/World Identity für Audio Events und Loop Lifetime bereitstellen.
Kanonische Audio-Consumer: ENG · P0 | AUD-01 · AUD-P02a · Audio Event Request als typisierten Consumer gemeinsamer Gameplay-Events definieren (Task edc58c6e-8f4d-5df5-b3c3-974364d7b6ab), NEM · P0 | AUD-01 · AUD-P02d · Audio-World-/Life-Reset und alte Voice-Lifetimes kontrollieren (Task 7ed6d641-5b82-550e-86a3-3dbaa6d6e257). Bestehende fachliche Ownership und Status unverändert; dies ist keine zusätzliche harte Voraussetzung für frühere Teilabnahmen.

**Weitere Teilschritte**

- [ ] Core EntityBuilder/WorldId/Epoch und stable refs nutzen; Character LifeGeneration, Possession, Inventory-/Respawn-Regeln bleiben GPL/SRV. <!-- 1eedfcc6-fe97-5dca-8e41-4b313612cc9a -->
- [ ] AUD-Integration: Life Generation und Actor/World Identity für Audio Events und Loop Lifetime bereitstellen. <!-- 1817a0e7-fc88-5307-b6ca-73099572a464 -->

`8652600d-f2e7-5f66-b99d-0f0ae8f439b9` · `Novacore` · `gameplay-framework` · `GPL-03` · `aaa-plan`
<!-- Nexus 0d777640-2f15-594f-a2ad-db050e037f8e | 2026-12-06T10:18:02.646Z | 2026-12-06T16:09:41.713Z -->

<a name="eng-03908cbf"></a>

## ENG · P1 | GPL-04 · GPL-P05b · Attribute Set und deterministische Modifier-Aggregation entwickeln

**Offen** · Priorität `mid` · Stufe 19 · [02 · NovaCore Engine · Roadmap & Architecture](../reference/Roadmap.md)

**Voraussetzungen**  [ENG · GPL-P02d · Typisierte Gameplay Definition Schemas und AST-Handles definieren](#eng-edcdf338) · [ENG · GPL-P05a · Gameplay Tags und Conditions mit eindeutiger Source-Ownership entwickeln](#eng-19c1e39a) · [NEM · GPL-P03a · Health-/Damage-Domäne und gültige Life-State-Übergänge absichern](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/GPL.md#nem-2b805997)

**Direkte Folgeaufgaben**  [ENG · GPL-P05c · Bounded Gameplay Effects, Lifetime und Stacking implementieren](#eng-b4d49799) · [ENG · GPL-P06a · Allgemeinen Ability Lifecycle mit validierten Activation Results entwickeln](#eng-d645a23c) · [ENG · GPL-P07b · Attachment Compatibility und revisionsbasierte Effective Definition kompilieren](#eng-194c07da) · [STU · GPL-P10a · Character Archetype und Attribute/Effect Inspector integrieren](../../studio/tasks/GPL.md#stu-a0a94a52)

**Bestand / Quellcode:** PlayerHealthComponent hat Health, MaxHealth und eliminated; AttachmentModifier bietet additive/multiplikative Werte.

**Technische Umsetzung:**

- [ ] Typisierte Attribute Definitions mit Units, Base/Current/Effective, Domain und Limits erstellen. <!-- 4565a2b4-7805-5923-a26c-ad45ce14fe35 -->
- [ ] Add/Multiply/Override-Reihenfolge und Source-IDs explizit festlegen. <!-- 3240e78c-7a55-52f9-8fa2-b06fad9d6c37 -->
- [ ] Änderungen an Max/Current, Clamps und ungültige Werte transaktional behandeln. <!-- 3856439a-b2cd-5e85-8a23-7789efb93bfe -->
- [ ] Health als ersten Consumer migrieren; Shield/Energy bleiben optionale Kandidaten. <!-- 3fa4af49-94e8-5000-89c5-a3706b57fae4 -->
- [ ] Aggregation, Roundtrip und Revision-Invalidierung per Property Tests prüfen. <!-- 49b41094-0098-5f22-9815-a6fff64c3b22 -->

**Abnahme:** GPL-T16/T17; deterministische, nachvollziehbare Attributwerte.

**Abhängigkeiten:** ENG · P0 | GPL-02 · GPL-P02d · Typisierte Gameplay Definition Schemas und AST-Handles definieren; ENG · P1 | GPL-02 · GPL-P05a · Gameplay Tags und Conditions mit eindeutiger Source-Ownership entwickeln; NEM · P0 | GPL-01 · GPL-P03a · Health-/Damage-Domäne und gültige Life-State-Übergänge absichern

**Quellen (gepinnt):**
- [game/include/nemisis/player/PlayerComponents.hpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/include/nemisis/player/PlayerComponents.hpp)
- [game/include/nemisis/weapons/WeaponAttachments.hpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/include/nemisis/weapons/WeaponAttachments.hpp)

**Status:** geplant; keine Implementierung, neuer Test oder Hardware-/Owner-Abnahme. Audit 06.12.2026 · Novacore `b1d639714f68d0d472e1cf8e9c56786522a390ef` · Nemisis `2abcee7e51987c221c7bb60c9b6f2874d54ce116` · Game-Consumer-Pin `4957f2de14a10a8a49c74bc18d77e3904e5375bf` (aus bisherigen Pin-Prüfungen; Engine main ≠ Consumer).

`03908cbf-35c8-511e-bf32-6b27355bc46b` · `Novacore` · `gameplay-framework` · `GPL-04` · `aaa-plan`
<!-- Nexus 7d41d0d8-bcb9-55b3-9ebc-1a008f8dfe07 | 2026-12-06T10:18:02.646Z | 2026-12-06T10:18:02.646Z -->

<a name="eng-b4d49799"></a>

## ENG · P1 | GPL-04 · GPL-P05c · Bounded Gameplay Effects, Lifetime und Stacking implementieren

**Offen** · Priorität `mid` · Stufe 20 · [02 · NovaCore Engine · Roadmap & Architecture](../reference/Roadmap.md)

**Voraussetzungen**  [ENG · GPL-P05b · Attribute Set und deterministische Modifier-Aggregation entwickeln](#eng-03908cbf) · [ENG · SRV-P07a · Gemeinsames Simulation Timing Profile mit Sekunden-zu-Ticks-Vertrag](SRV.md#eng-6579f5ae)

**Direkte Folgeaufgaben**  [NEM · GPL-P05d · Training- und Match-Health über gemeinsame Effect-Commit-Verträge führen](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/GPL.md#nem-b0c0c598) · [ENG · GPL-P09b · Gameplay Component Schemas auf gemeinsamer NET Registry definieren](#eng-af20ce34) · [ENG · GPL-P09d · Gameplay Runtime Hot Paths und bounded Ressourcenbudgets messen](#eng-5b452559) · [STU · GPL-P10a · Character Archetype und Attribute/Effect Inspector integrieren](../../studio/tasks/GPL.md#stu-a0a94a52) · [ENG · GPL-P01d · Gameplay Framework Contract und Headless SDK Acceptance abnehmen](#eng-16ac0c02)

**Bestand / Quellcode:** Training-Regen und Modifier sind bereits konkrete Spezialfälle; kein allgemeiner Active Effect Store nachgewiesen.

**Technische Umsetzung:**

- [ ] Instant, Duration, Periodic, Persistent, Conditional als kleine typisierte Operationen definieren. <!-- 33aee2dd-c840-5d24-ab62-f8a7f7af94f0 -->
- [ ] Source/Owner/Life, Start/Expiry/NextTick und Stack-ID führen. <!-- 321031c1-c871-5231-b872-825f939b309c -->
- [ ] Unique, Refresh, bounded Stack, Independent, Replace, Strongest explizit evaluieren. <!-- c558b43d-eaac-54be-af19-74232883008c -->
- [ ] Attributtransaktionen und Event Result ohne reentrante Mutationen veröffentlichen. <!-- 31477a69-f0c0-5dc1-ae1c-b3be2bac5d2a -->
- [ ] Ablauf, Konflikte, Capacity, Wiederholungen und Life-Wechsel testen. <!-- 6ec376e8-a68a-55e8-850a-bbd9fb070fe4 -->

**Abnahme:** GPL-T17/T29; keine unbegrenzten Effect-/Timer-Listen.

**Abhängigkeiten:** ENG · P1 | GPL-04 · GPL-P05b · Attribute Set und deterministische Modifier-Aggregation entwickeln; ENG · P0 | SRV-02 · SRV-P07a · Gemeinsames Simulation Timing Profile mit Sekunden-zu-Ticks-Vertrag

**Quellen (gepinnt):**
- [game/src/dev/DevRangeSession.cpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/dev/DevRangeSession.cpp)
- [game/src/player/PlayerHealth.cpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/player/PlayerHealth.cpp)

**Status:** geplant; keine Implementierung, neuer Test oder Hardware-/Owner-Abnahme. Audit 06.12.2026 · Novacore `b1d639714f68d0d472e1cf8e9c56786522a390ef` · Nemisis `2abcee7e51987c221c7bb60c9b6f2874d54ce116` · Game-Consumer-Pin `4957f2de14a10a8a49c74bc18d77e3904e5375bf` (aus bisherigen Pin-Prüfungen; Engine main ≠ Consumer).

`b4d49799-ad42-547b-a793-ad62896075e3` · `Novacore` · `gameplay-framework` · `GPL-04` · `aaa-plan`
<!-- Nexus cc2c6fa7-1dd1-50fe-b19e-f6563fa2b4f9 | 2026-12-06T10:18:02.646Z | 2026-12-06T10:18:02.646Z -->

<a name="eng-d645a23c"></a>

## ENG · P1 | GPL-05 · GPL-P06a · Allgemeinen Ability Lifecycle mit validierten Activation Results entwickeln

**Offen** · Priorität `mid` · Stufe 22 · [02 · NovaCore Engine · Roadmap & Architecture](../reference/Roadmap.md)

**Voraussetzungen**  [ENG · GPL-P01b · Schmalen GameplayTickContext und gemeinsame System-Ports definieren](#eng-fa7adce2) · [ENG · GPL-P05a · Gameplay Tags und Conditions mit eindeutiger Source-Ownership entwickeln](#eng-19c1e39a) · [ENG · GPL-P05b · Attribute Set und deterministische Modifier-Aggregation entwickeln](#eng-03908cbf) · [ENG · Deterministischen Movement Intent-/Transition-Resolver entwickeln](MOV.md#eng-3abe4eb1) · [ENG · SRV-P07a · Gemeinsames Simulation Timing Profile mit Sekunden-zu-Ticks-Vertrag](SRV.md#eng-6579f5ae)

**Direkte Folgeaufgaben**  [ENG · GPL-P06b · Deterministische Action Arbitration und Channel-Policies definieren](#eng-0f15489b) · [NEM · GPL-P06c · Bestehende Movement-Abilities schrittweise an gemeinsamen GPL-Lifecycle anbinden](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/GPL.md#nem-87322bb4) · [ENG · GPL-P09b · Gameplay Component Schemas auf gemeinsamer NET Registry definieren](#eng-af20ce34) · [STU · GPL-P10b · Ability Designer mit Conditions, Timing und Action Diagnostics integrieren](../../studio/tasks/GPL.md#stu-ca8f764d) · [ENG · GPL-P10e · Begrenzten typisierten Gameplay Graph Compiler als Pilot evaluieren](#eng-1350beb2) · [ENG · GPL-P01d · Gameplay Framework Contract und Headless SDK Acceptance abnehmen](#eng-16ac0c02) · [NEM · AUD-P07c · Movement-Abilities und kontinuierliche Surface Loops konsumieren](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/AUD.md#nem-39d645e1)

**Bestand / Quellcode:** MOV besitzt bereits konkrete Dash-/HoloStep-/Wallrun-/Mantle-State und Intent Resolver. Kein allgemeiner Ability Lifecycle nachgewiesen.

**Technische Umsetzung:**

- [ ] Granted/Requested/Validating/Committed/Active/Completed/Cancelled/Cooldown eindeutig definieren. <!-- 826d600c-4d99-55d9-ae64-e191625b0f43 -->
- [ ] Ability ID, Owner Life, Activation ID, Conditions, optionale Kosten und Charges modellieren. <!-- 369e3164-de80-5fcc-acad-4526e8a7d849 -->
- [ ] Ressourcen erst nach erfolgreicher Validierung committen; Fehlergrund typisieren. <!-- f250bf8b-4452-54b5-a3f1-eab83efc1cfd -->
- [ ] Clock, Cooldown und Cancellation an MOV/SRV-Vertrag anbinden, keine zweite Motor-Zeitbasis. <!-- b6bdd8d1-a3ae-5bc3-8575-b2694b84b22d -->
- [ ] Duplicate requests, denied activation, cancel und Life-Wechsel testen. <!-- a89c07da-ac37-5831-ab3f-613519eb10ec -->

**Abnahme:** GPL-T18/T19; Aktivierung genau einmal, keine unzulässigen Ressourcenänderungen.

**Abhängigkeiten:** ENG · P0 | GPL-03 · GPL-P01b · Schmalen GameplayTickContext und gemeinsame System-Ports definieren; ENG · P1 | GPL-02 · GPL-P05a · Gameplay Tags und Conditions mit eindeutiger Source-Ownership entwickeln; ENG · P1 | GPL-04 · GPL-P05b · Attribute Set und deterministische Modifier-Aggregation entwickeln; ENG · P0 | MOV-02 · Deterministischen Movement Intent-/Transition-Resolver entwickeln; ENG · P0 | SRV-02 · SRV-P07a · Gemeinsames Simulation Timing Profile mit Sekunden-zu-Ticks-Vertrag

**Quellen (gepinnt):**
- [game/include/nemisis/movement/MovementSystem.hpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/include/nemisis/movement/MovementSystem.hpp)
- [game/include/nemisis/movement/MovementTech.hpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/include/nemisis/movement/MovementTech.hpp)

**Status:** geplant; keine Implementierung, neuer Test oder Hardware-/Owner-Abnahme. Audit 06.12.2026 · Novacore `b1d639714f68d0d472e1cf8e9c56786522a390ef` · Nemisis `2abcee7e51987c221c7bb60c9b6f2874d54ce116` · Game-Consumer-Pin `4957f2de14a10a8a49c74bc18d77e3904e5375bf` (aus bisherigen Pin-Prüfungen; Engine main ≠ Consumer).

**AUD-Integration (06.12.2026; offen):** Ability Activation/Cancel/Completion liefert Events für kontrollierte Audio-Loops.
Kanonische Audio-Consumer: NEM · P1 | AUD-07 · AUD-P07c · Movement-Abilities und kontinuierliche Surface Loops konsumieren (Task 39d645e1-f83b-5a1d-976b-17917267b75b). Bestehende fachliche Ownership und Status unverändert; dies ist keine zusätzliche harte Voraussetzung für frühere Teilabnahmen.

**Weitere Teilschritte**

- [ ] AUD-Integration: Ability Activation/Cancel/Completion liefert Events für kontrollierte Audio-Loops. <!-- 5182deb0-4d88-54cb-af04-b106709b3169 -->

`d645a23c-f539-5844-8cea-d28801e5434b` · `Novacore` · `gameplay-framework` · `GPL-05` · `aaa-plan`
<!-- Nexus 2a41a852-d322-511b-bcfb-8bf997fbcaba | 2026-12-06T10:18:02.646Z | 2026-12-06T16:09:41.713Z -->

<a name="eng-0f15489b"></a>

## ENG · P1 | GPL-05 · GPL-P06b · Deterministische Action Arbitration und Channel-Policies definieren

**Offen** · Priorität `mid` · Stufe 23 · [02 · NovaCore Engine · Roadmap & Architecture](../reference/Roadmap.md)

**Voraussetzungen**  [ENG · GPL-P06a · Allgemeinen Ability Lifecycle mit validierten Activation Results entwickeln](#eng-d645a23c) · [NEM · MOV-P04 · Support, Locomotion, Stance, Traversal und Ability State entkoppeln](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/MOV.md#nem-386832c1) · [ENG · Deterministischen Movement Intent-/Transition-Resolver entwickeln](MOV.md#eng-3abe4eb1) · [NEM · MOV-P02b · Game Command Timeline auf Event-Sequenzen migrieren](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/MOV.md#nem-649efa77)

**Direkte Folgeaufgaben**  [NEM · GPL-P06c · Bestehende Movement-Abilities schrittweise an gemeinsamen GPL-Lifecycle anbinden](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/GPL.md#nem-87322bb4) · [ENG · GPL-P07e · Generische Interaction Definitions, Candidate- und Commit-Vertrag entwickeln](#eng-5f36529c) · [STU · GPL-P10b · Ability Designer mit Conditions, Timing und Action Diagnostics integrieren](../../studio/tasks/GPL.md#stu-ca8f764d) · [ENG · GPL-P10e · Begrenzten typisierten Gameplay Graph Compiler als Pilot evaluieren](#eng-1350beb2)

**Bestand / Quellcode:** MatchArena simuliert zuerst Movement, danach Equipment; sprint aus Input, airborne aus Mode. Kein allgemeiner Konfliktresolver.

**Technische Umsetzung:**

- [ ] Intent von bestätigtem State unterscheiden; bestehende MOV Action IDs konsumieren. <!-- f39c8391-4dd9-5499-a850-3a27efe274e8 -->
- [ ] Locomotion/Traversal/Equipment/Interaction/Life Channels und Exklusivität typisieren. <!-- a315d48a-4636-55cc-8d8a-31220928b41e -->
- [ ] Priority/Cancel/Pause/Continue-Matrix als Profile Policy definieren, keine pauschalen Verbote. <!-- 4489ac04-bd58-58b2-b117-f0c4e1a33975 -->
- [ ] Akzeptierte Actions an vorhandenen Tick-Phasen committen und Reject Reasons veröffentlichen. <!-- c6a44425-f869-5b79-b983-54c5d0f7d257 -->
- [ ] Konfliktmatrix, gleichzeitige Inputs und Life-Priorität reproduzierbar testen. <!-- d1965ef3-73ce-5e46-83e8-4c00a9ccaf20 -->

**Abnahme:** GPL-T20; Owner-Policy für erlaubte Kombinationen dokumentiert.

**Abhängigkeiten:** ENG · P1 | GPL-05 · GPL-P06a · Allgemeinen Ability Lifecycle mit validierten Activation Results entwickeln; NEM · P0 | MOV-02 · MOV-P04 · Support, Locomotion, Stance, Traversal und Ability State entkoppeln; ENG · P0 | MOV-02 · Deterministischen Movement Intent-/Transition-Resolver entwickeln; NEM · P0 | MOV-07 · MOV-P02b · Game Command Timeline auf Event-Sequenzen migrieren

**Quellen (gepinnt):**
- [game/src/net/MatchRules.cpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/net/MatchRules.cpp)
- [game/src/weapons/WeaponSimulation.cpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/weapons/WeaponSimulation.cpp)
- [game/include/nemisis/player/PlayerInputCommand.hpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/include/nemisis/player/PlayerInputCommand.hpp)

**Status:** geplant; keine Implementierung, neuer Test oder Hardware-/Owner-Abnahme. Audit 06.12.2026 · Novacore `b1d639714f68d0d472e1cf8e9c56786522a390ef` · Nemisis `2abcee7e51987c221c7bb60c9b6f2874d54ce116` · Game-Consumer-Pin `4957f2de14a10a8a49c74bc18d77e3904e5375bf` (aus bisherigen Pin-Prüfungen; Engine main ≠ Consumer).

`0f15489b-326b-54f5-941f-a0c4a7ab61d6` · `Novacore` · `gameplay-framework` · `GPL-05` · `aaa-plan`
<!-- Nexus f7a0b52d-8fcd-59a9-b27d-19674b247850 | 2026-12-06T10:18:02.646Z | 2026-12-06T10:18:02.646Z -->

<a name="eng-e84dfc0f"></a>

## ENG · P0 | GPL-06 · GPL-P04c · Individuelle Item Instance IDs und Ownership-State definieren

**Offen** · Priorität `high` · Stufe 24 · [02 · NovaCore Engine · Roadmap & Architecture](../reference/Roadmap.md)

**Voraussetzungen**  [ENG · GPL-P02d · Typisierte Gameplay Definition Schemas und AST-Handles definieren](#eng-edcdf338) · [ENG · GPL-P03c · Character-Archetype, Possession und Life-Generation-Vertrag schneiden](#eng-8652600d)

**Direkte Folgeaufgaben**  [ENG · GPL-P07a · Slot-basiertes Inventory und atomare Transfers entwickeln](#eng-742dcdfb) · [NEM · GPL-P04d · Bestehende Equipment States auf Item Instances migrieren](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/GPL.md#nem-142b7552) · [ENG · GPL-P09b · Gameplay Component Schemas auf gemeinsamer NET Registry definieren](#eng-af20ce34) · [NEM · AUD-P07d · Equipment- und Action-Audio an gemeinsame ANM-/GPL-Timeline anbinden](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/AUD.md#nem-a1fe0df9)

**Bestand / Quellcode:** equipWeapon sucht holstered state anhand Definition ID; gleiche Definition kann nicht als unabhängige Instanz adressiert werden.

**Technische Umsetzung:**

- [ ] Definition Handle, ItemInstanceId, Generation, Owner und Location trennen. <!-- eedc0e84-bd70-56fd-a79d-8bac76c12c06 -->
- [ ] Ressourcen, Action State und Attachment Instance Set pro Item halten. <!-- a5a5e3fe-d960-5b13-8697-72397bdf2c3a -->
- [ ] Generation/Transfer/Despawn/Respawn-Vertrag definieren. <!-- 0ad8becd-ae05-5cd5-a8ed-1dade699c0cd -->
- [ ] Definitionen teilen; Instance State niemals zwischen unabhängigen Besitzern kopieren. <!-- 6f86372e-290a-5922-9bb4-73de74b5d988 -->
- [ ] Zwei Items derselben Definition, Ownership-Wechsel und stale IDs testen. <!-- 44ba8091-3bb7-5817-9805-d984e19b2bdd -->

**Abnahme:** GPL-T09/T10; eindeutige Item-Identität und Lifetime.

**Abhängigkeiten:** ENG · P0 | GPL-02 · GPL-P02d · Typisierte Gameplay Definition Schemas und AST-Handles definieren; ENG · P0 | GPL-03 · GPL-P03c · Character-Archetype, Possession und Life-Generation-Vertrag schneiden

**Quellen (gepinnt):**
- [game/include/nemisis/weapons/WeaponTypes.hpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/include/nemisis/weapons/WeaponTypes.hpp)
- [game/src/weapons/WeaponSimulation.cpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/weapons/WeaponSimulation.cpp)

**Status:** geplant; keine Implementierung, neuer Test oder Hardware-/Owner-Abnahme. Audit 06.12.2026 · Novacore `b1d639714f68d0d472e1cf8e9c56786522a390ef` · Nemisis `2abcee7e51987c221c7bb60c9b6f2874d54ce116` · Game-Consumer-Pin `4957f2de14a10a8a49c74bc18d77e3904e5375bf` (aus bisherigen Pin-Prüfungen; Engine main ≠ Consumer).

**AUD-Integration (06.12.2026; offen):** Item Instance Identity mit Action Audio Events verknüpfen; keine Definition ID als individuelle Event-Identity.
Kanonische Audio-Consumer: NEM · P1 | AUD-07 · AUD-P07d · Equipment- und Action-Audio an gemeinsame ANM-/GPL-Timeline anbinden (Task a1fe0df9-17f8-5bc6-9340-a1ef28034661). Bestehende fachliche Ownership und Status unverändert; dies ist keine zusätzliche harte Voraussetzung für frühere Teilabnahmen.

**Weitere Teilschritte**

- [ ] AUD-Integration: Item Instance Identity mit Action Audio Events verknüpfen; keine Definition ID als individuelle Event-Identity. <!-- 76a32d22-5e0e-58fa-a45e-10009f98717a -->

`e84dfc0f-b86a-5800-b6ff-3815a528a66c` · `Novacore` · `gameplay-framework` · `GPL-06` · `aaa-plan`
<!-- Nexus dfa1be8d-8265-5513-8dbc-e705ee4d432a | 2026-12-06T10:18:02.646Z | 2026-12-06T16:09:41.713Z -->

<a name="eng-742dcdfb"></a>

## ENG · P1 | GPL-06 · GPL-P07a · Slot-basiertes Inventory und atomare Transfers entwickeln

**Offen** · Priorität `mid` · Stufe 25 · [02 · NovaCore Engine · Roadmap & Architecture](../reference/Roadmap.md)

**Voraussetzungen**  [ENG · GPL-P04c · Individuelle Item Instance IDs und Ownership-State definieren](#eng-e84dfc0f) · [ENG · GPL-P05a · Gameplay Tags und Conditions mit eindeutiger Source-Ownership entwickeln](#eng-19c1e39a)

**Direkte Folgeaufgaben**  [NEM · GPL-P04d · Bestehende Equipment States auf Item Instances migrieren](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/GPL.md#nem-142b7552) · [ENG · GPL-P07e · Generische Interaction Definitions, Candidate- und Commit-Vertrag entwickeln](#eng-5f36529c) · [STU · GPL-P10c · Inventory- und Equipment-Kompatibilitäts-Inspector entwickeln](../../studio/tasks/GPL.md#stu-470800c5) · [ENG · GPL-P01d · Gameplay Framework Contract und Headless SDK Acceptance abnehmen](#eng-16ac0c02)

**Bestand / Quellcode:** PlayerLoadoutComponent hält Definition ID und Vector holstered states; noch keine allgemeine Ownership-Transaktion.

**Technische Umsetzung:**

- [ ] Kleine feste Slot- und Kapazitätsprofile definieren, kein großes Grid-/Economy-System. <!-- 04ae2e3a-d5ed-5d83-accb-5a6cc1c8b23b -->
- [ ] Transfer, Equip, Unequip, Grant und Remove als validierte Transactions modellieren. <!-- 25437155-8a98-59e3-9314-1e357d6c104c -->
- [ ] Source/Target Owner, Capacity, Kompatibilität und Life vor Commit prüfen. <!-- a511345a-c8bd-5b50-b2df-54778d9a07aa -->
- [ ] Gleichzeitige Transfers deterministisch behandeln; Fehler darf nichts teilweise ändern. <!-- 7a7bdd68-55a5-528c-bef5-2ac5ecbd209b -->
- [ ] Ownership Property Tests, Full Inventory, konkurrierende Requests und stale IDs ergänzen. <!-- 99851c74-a952-5355-ae22-61661efcce62 -->

**Abnahme:** GPL-T10/T22/T29; genau ein Owner, keine unzulässigen Kopien.

**Abhängigkeiten:** ENG · P0 | GPL-06 · GPL-P04c · Individuelle Item Instance IDs und Ownership-State definieren; ENG · P1 | GPL-02 · GPL-P05a · Gameplay Tags und Conditions mit eindeutiger Source-Ownership entwickeln

**Quellen (gepinnt):**
- [game/include/nemisis/player/PlayerComponents.hpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/include/nemisis/player/PlayerComponents.hpp)
- [game/include/nemisis/weapons/WeaponAttachments.hpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/include/nemisis/weapons/WeaponAttachments.hpp)

**Status:** geplant; keine Implementierung, neuer Test oder Hardware-/Owner-Abnahme. Audit 06.12.2026 · Novacore `b1d639714f68d0d472e1cf8e9c56786522a390ef` · Nemisis `2abcee7e51987c221c7bb60c9b6f2874d54ce116` · Game-Consumer-Pin `4957f2de14a10a8a49c74bc18d77e3904e5375bf` (aus bisherigen Pin-Prüfungen; Engine main ≠ Consumer).

`742dcdfb-2eb1-58f4-a31b-eaa7cbb89357` · `Novacore` · `gameplay-framework` · `GPL-06` · `aaa-plan`
<!-- Nexus 799540ca-c420-54dd-a689-52f0c6748e78 | 2026-12-06T10:18:02.646Z | 2026-12-06T10:18:02.646Z -->

<a name="eng-194c07da"></a>

## ENG · P1 | GPL-06 · GPL-P07b · Attachment Compatibility und revisionsbasierte Effective Definition kompilieren

**Offen** · Priorität `mid` · Stufe 20 · [02 · NovaCore Engine · Roadmap & Architecture](../reference/Roadmap.md)

**Voraussetzungen**  [ENG · GPL-P02d · Typisierte Gameplay Definition Schemas und AST-Handles definieren](#eng-edcdf338) · [NEM · GPL-P02c · Attachment-Slots und Host-Kompatibilität lückenlos prüfen](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/GPL.md#nem-c4cc6e7c) · [ENG · GPL-P05b · Attribute Set und deterministische Modifier-Aggregation entwickeln](#eng-03908cbf) · [ENG · ANM-P07a · GripProfile zu versioniertem Attachment-/Constraint-Asset erweitern](ANM.md#eng-7f64a097)

**Direkte Folgeaufgaben**  [NEM · GPL-P07c · Mobility Modifier über vereinbarten MOV-Attributvertrag entscheiden](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/GPL.md#nem-eef8667a) · [NEM · GPL-P07d · Gemeinsame Equipment View Models für Menü, HUD und Presentation bereitstellen](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/GPL.md#nem-a793ab41) · [NEM · GPL-P09a · GPL Definition Closure in vorhandenes Match Compatibility Manifest integrieren](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/GPL.md#nem-ae86e681) · [ENG · GPL-P09d · Gameplay Runtime Hot Paths und bounded Ressourcenbudgets messen](#eng-5b452559) · [STU · GPL-P10c · Inventory- und Equipment-Kompatibilitäts-Inspector entwickeln](../../studio/tasks/GPL.md#stu-470800c5)

**Bestand / Quellcode:** Attachment Builder kopiert Definition und kombiniert Modifier; lokale Sync baut Summary wiederholt auf.

**Technische Umsetzung:**

- [ ] Gemeinsame Slot-/Host-/Exklusivgruppen-Validation aus GPL-P02c übernehmen. <!-- 19d3420e-16c5-5d93-955a-8d3a0b34e805 -->
- [ ] ANM RigSocket-Vertrag referenzieren statt Transform-/IK-Logik duplizieren. <!-- e0bdde71-45ed-56ef-8729-dd356dd28aaa -->
- [ ] Base, Attachment und relevante Attributrevisionen als Cache Key verwenden. <!-- c1b64165-c722-5957-a324-9c88f58f588c -->
- [ ] Effective Definitions immutable publishen und bei gültigem Swap invalidieren. <!-- c485d7ea-61ff-5354-a20b-39e74c6258ed -->
- [ ] Configured/Effective/Simulated-Diagnostics und Cache-Hit/Invalidation-Tests ergänzen. <!-- 5c0fec64-0160-5d63-aced-2c0fe2a61170 -->

**Abnahme:** GPL-T06/T07/T08; unveränderte Definition wird nicht erneut kompiliert.

**Abhängigkeiten:** ENG · P0 | GPL-02 · GPL-P02d · Typisierte Gameplay Definition Schemas und AST-Handles definieren; NEM · P0 | GPL-01 · GPL-P02c · Attachment-Slots und Host-Kompatibilität lückenlos prüfen; ENG · P1 | GPL-04 · GPL-P05b · Attribute Set und deterministische Modifier-Aggregation entwickeln; ENG · P1 | ANM-07 · ANM-P07a · GripProfile zu versioniertem Attachment-/Constraint-Asset erweitern

**Quellen (gepinnt):**
- [game/src/weapons/WeaponAttachments.cpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/weapons/WeaponAttachments.cpp)
- [game/src/GameApp.cpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/GameApp.cpp)
- [game/include/nemisis/weapons/WeaponAttachments.hpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/include/nemisis/weapons/WeaponAttachments.hpp)

**Status:** geplant; keine Implementierung, neuer Test oder Hardware-/Owner-Abnahme. Audit 06.12.2026 · Novacore `b1d639714f68d0d472e1cf8e9c56786522a390ef` · Nemisis `2abcee7e51987c221c7bb60c9b6f2874d54ce116` · Game-Consumer-Pin `4957f2de14a10a8a49c74bc18d77e3904e5375bf` (aus bisherigen Pin-Prüfungen; Engine main ≠ Consumer).

`194c07da-2e67-585d-aa35-fc3ad677eb9b` · `Novacore` · `gameplay-framework` · `GPL-06` · `aaa-plan`
<!-- Nexus cde1be65-88c8-5a09-ab54-2830359277e7 | 2026-12-06T10:18:02.646Z | 2026-12-06T10:18:02.646Z -->

<a name="eng-5f36529c"></a>

## ENG · P1 | GPL-07 · GPL-P07e · Generische Interaction Definitions, Candidate- und Commit-Vertrag entwickeln

**Offen** · Priorität `mid` · Stufe 26 · [02 · NovaCore Engine · Roadmap & Architecture](../reference/Roadmap.md)

**Voraussetzungen**  [ENG · GPL-P07a · Slot-basiertes Inventory und atomare Transfers entwickeln](#eng-742dcdfb) · [ENG · GPL-P06b · Deterministische Action Arbitration und Channel-Policies definieren](#eng-0f15489b) · [ENG · Gemeinsame Ray-/Shape-/Overlap-Query-API mit Filter und Fehlerstatus schneiden](PHY.md#eng-d7a18692) · [ENG · PHY-P08 · Swept Trigger, Occupancy und kritische Event-Pfade entwickeln](PHY.md#eng-efb07906)

**Direkte Folgeaufgaben**  [NEM · GPL-P07f · Training Station und konsumierbare Item-Pickup als gemeinsame Consumer pilotieren](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/GPL.md#nem-67068320) · [ENG · GPL-P07g · Gameplay Entity Factory und Prefab-Component-Vertrag vorbereiten](#eng-942bb6b5) · [ENG · GPL-P10e · Begrenzten typisierten Gameplay Graph Compiler als Pilot evaluieren](#eng-1350beb2) · [ENG · WLD-P09b · Typed World Gameplay Markers und Archetype Mapping an GPL anbinden](WLD.md#eng-f5a8d968)

**Bestand / Quellcode:** Dev Range Pickup ist horizontale Distanzsuche und direkte Auswahl; PHY Query API und Trigger bereits geplant.

**Technische Umsetzung:**

- [ ] Interaction ID, Conditions, Range/Visibility Policy und Duration definieren. <!-- d250fb50-e2ed-539b-9745-386cca98a156 -->
- [ ] PHY räumliche Candidates und Query Status konsumieren; stabile Auswahlregel festlegen. <!-- 84a2fad7-ba5d-57f0-b341-47a55147eaf3 -->
- [ ] Read-only Prompt strikt von autoritativer Ausführung trennen. <!-- 0678c32c-723f-5091-912b-ddae6565184b -->
- [ ] Bei Commit Owner/Life/Target/Capacity und aktuellen Query Context validieren. <!-- c425ec54-f6e4-59ba-b9ce-264e8c8a868b -->
- [ ] Ungültige, verdeckte, stale und konkurrierende Interaktionen testen. <!-- 6c1d2354-04c9-5615-8ec2-f5d6b31edbc4 -->

**Abnahme:** GPL-T21/T22; kein eigener Collision Layer, keine Teilmutation.

**Abhängigkeiten:** ENG · P1 | GPL-06 · GPL-P07a · Slot-basiertes Inventory und atomare Transfers entwickeln; ENG · P1 | GPL-05 · GPL-P06b · Deterministische Action Arbitration und Channel-Policies definieren; ENG · P0 | PHY-03 · Gemeinsame Ray-/Shape-/Overlap-Query-API mit Filter und Fehlerstatus schneiden; ENG · P0 | PHY-07 · PHY-P08 · Swept Trigger, Occupancy und kritische Event-Pfade entwickeln

**Quellen (gepinnt):**
- [game/src/GameApp.cpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/GameApp.cpp)
- [engine/include/novacore/world/WorldDocument.hpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/include/novacore/world/WorldDocument.hpp)

**Status:** geplant; keine Implementierung, neuer Test oder Hardware-/Owner-Abnahme. Audit 06.12.2026 · Novacore `b1d639714f68d0d472e1cf8e9c56786522a390ef` · Nemisis `2abcee7e51987c221c7bb60c9b6f2874d54ce116` · Game-Consumer-Pin `4957f2de14a10a8a49c74bc18d77e3904e5375bf` (aus bisherigen Pin-Prüfungen; Engine main ≠ Consumer).

`5f36529c-1918-5eff-8614-f721b20be497` · `Novacore` · `gameplay-framework` · `GPL-07` · `aaa-plan`
<!-- Nexus 5dad1bfc-7571-58d2-abcf-f623d16ef672 | 2026-12-06T10:18:02.646Z | 2026-12-06T10:18:02.646Z -->

<a name="eng-942bb6b5"></a>

## ENG · P1 | GPL-07 · GPL-P07g · Gameplay Entity Factory und Prefab-Component-Vertrag vorbereiten

**Offen** · Priorität `mid` · Stufe 27 · [02 · NovaCore Engine · Roadmap & Architecture](../reference/Roadmap.md)

**Voraussetzungen**  [ENG · GPL-P02d · Typisierte Gameplay Definition Schemas und AST-Handles definieren](#eng-edcdf338) · [ENG · GPL-P07e · Generische Interaction Definitions, Candidate- und Commit-Vertrag entwickeln](#eng-5f36529c) · [ENG · Prefab-, World-Cell- und HLOD-Cook-Pilot vorbereiten](AST.md#eng-ff12cd85) · [ENG · PHY-P10a · Cooked Collision Shapes laden und World/Server anbinden](PHY.md#eng-f1fec137) · [ENG · CORE-P02d · Transaktionalen Entity Builder und Component-Lifetime-Contract entwickeln](CORE.md#eng-d22f47f0)

**Direkte Folgeaufgaben**  [STU · GPL-P10d · Interaction- und Scenario-Authoring in World/Diagnostics integrieren](../../studio/tasks/GPL.md#stu-63211079) · [NEM · GPL-P08f · Objective- und Control-Verträge als späteren Research-Pilot evaluieren](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/GPL.md#nem-e0abd7ad) · [ENG · GPL-P01d · Gameplay Framework Contract und Headless SDK Acceptance abnehmen](#eng-16ac0c02) · [ENG · WLD-P04d · Persistente Prefab-Definitionen, lokale IDs und zulässige Overrides entwickeln](WLD.md#eng-447f04cf) · [ENG · WLD-P09b · Typed World Gameplay Markers und Archetype Mapping an GPL anbinden](WLD.md#eng-f5a8d968)

**Bestand / Quellcode:** WorldDocument bietet Box, AssetReference, Marker, MeshInstance; Game-Adapter unterstützt genau einen Spawn Marker.

**Technische Umsetzung:**

- [ ] World-/AST-Archetype-Referenz und required Components festlegen. <!-- 9044508c-ce50-5681-8b0b-1137db368fcb -->
- [ ] Validierung, Asset Closure und stable authored IDs vor Instanziierung prüfen. <!-- be85e24d-39ec-5518-84d2-4c1681bcd648 -->
- [ ] Runtime Entity/Physics/Interaction-Registration transaktional koordinieren. <!-- 4407c689-cf2d-5173-bc6b-5a36d18a48a2 -->
- [ ] Fehler bei Teilinitialisierung, Despawn und Revision Swap sauber behandeln. <!-- eda6f4ba-cd03-5117-b325-a2b7dbc51a4f -->
- [ ] Ersten Spawn/Station-/Pickup-Consumer und invalid document fixtures prüfen. <!-- f4a8e44d-4eac-5fa3-933c-79584f1e7ccc -->

**Abnahme:** GPL-T15/T21/T28; WORLD besitzt Serialisierung, GPL nur Gameplay-Semantik.

**Abhängigkeiten:** ENG · P0 | GPL-02 · GPL-P02d · Typisierte Gameplay Definition Schemas und AST-Handles definieren; ENG · P1 | GPL-07 · GPL-P07e · Generische Interaction Definitions, Candidate- und Commit-Vertrag entwickeln; ENG · P1 | AST-09 · Prefab-, World-Cell- und HLOD-Cook-Pilot vorbereiten; ENG · P1 | PHY-10 · PHY-P10a · Cooked Collision Shapes laden und World/Server anbinden

**Quellen (gepinnt):**
- [engine/include/novacore/world/WorldDocument.hpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/include/novacore/world/WorldDocument.hpp)
- [game/src/world/AuthoredWorld.cpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/world/AuthoredWorld.cpp)

**Status:** geplant; keine Implementierung, neuer Test oder Hardware-/Owner-Abnahme. Audit 06.12.2026 · Novacore `b1d639714f68d0d472e1cf8e9c56786522a390ef` · Nemisis `2abcee7e51987c221c7bb60c9b6f2874d54ce116` · Game-Consumer-Pin `4957f2de14a10a8a49c74bc18d77e3904e5375bf` (aus bisherigen Pin-Prüfungen; Engine main ≠ Consumer).

**CORE Consumer-Ergänzung · 06.12.2026:** Core EntityBuilder/Structural Command und Reflection Schema für Gameplay Factory verwenden; WORLD/AST besitzen authored Prefabs, GPL Semantik.

World Deep Dive 06.12.2026 · Ergänzung (WLD, offen):
WLD typed marker/Prefab source refs und CORE schema nutzen; GPL besitzt factory semantics; unsupported modes reject.

**Weitere Teilschritte**

- [ ] Core EntityBuilder/Structural Command und Reflection Schema für Gameplay Factory verwenden; WORLD/AST besitzen authored Prefabs, GPL Semantik. <!-- db98bf6e-e32c-59d8-bcba-0c230c0b5bcf -->
- [ ] WLD typed marker/Prefab source refs und CORE schema nutzen; GPL besitzt factory semantics; unsupported modes reject. <!-- 83e6aab0-c7c8-52b4-b27d-44cedb920453 -->

`942bb6b5-1fda-553d-bc21-8b9331630e14` · `Novacore` · `gameplay-framework` · `GPL-07` · `aaa-plan`
<!-- Nexus 027209a2-b028-59e7-b154-d2c64b146965 | 2026-12-06T10:18:02.646Z | 2026-12-06T13:18:24.828Z -->

<a name="eng-d1c73144"></a>

## ENG · P1 | GPL-08 · GPL-P08a · Typisierte Gameplay Result Events und immutable Commit Batches definieren

**Offen** · Priorität `mid` · Stufe 24 · [02 · NovaCore Engine · Roadmap & Architecture](../reference/Roadmap.md)

**Voraussetzungen**  [ENG · GPL-P01b · Schmalen GameplayTickContext und gemeinsame System-Ports definieren](#eng-fa7adce2) · [ENG · GPL-P03c · Character-Archetype, Possession und Life-Generation-Vertrag schneiden](#eng-8652600d) · [ENG · Movement Events, Presentation Dedup und Animation-/Audio-Vertrag definieren](MOV.md#eng-fc60e4e4) · [NEM · Autoritative Gameplay Event IDs und Prediction-/Feedback-Dedup integrieren](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/NET.md#nem-281b54ec) · [NEM · Simultaneous Gameplay Resolution als explizite Match-Regel definieren](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/NET.md#nem-3202f4a6) · [ENG · CORE-P06f · Generische bounded Command-/Event-/Snapshot-Übergabe definieren](CORE.md#eng-b695ac21)

<details><summary>11 direkte Folgeaufgaben</summary>

[NEM · GPL-P08b · Gemeinsame GPL-Commit-Phasen in Nemisis Match/Training integrieren](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/GPL.md#nem-0cdadc6a) · [NEM · GPL-P08e · Dev Range Session als eigenständigen Gameplay Scenario Consumer organisieren](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/GPL.md#nem-04cbacf6) · [ENG · GPL-P09b · Gameplay Component Schemas auf gemeinsamer NET Registry definieren](#eng-af20ce34) · [ENG · GPL-P09d · Gameplay Runtime Hot Paths und bounded Ressourcenbudgets messen](#eng-5b452559) · [ENG · GPL-P10e · Begrenzten typisierten Gameplay Graph Compiler als Pilot evaluieren](#eng-1350beb2) · [ENG · GPL-P01d · Gameplay Framework Contract und Headless SDK Acceptance abnehmen](#eng-16ac0c02) · [ENG · AUD-P02a · Audio Event Request als typisierten Consumer gemeinsamer Gameplay-Events definieren](AUD.md#eng-edc58c6e) · [NEM · AUD-P02b · Lokalen Cue Mapper auf echte Event-Identitäten migrieren](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/AUD.md#nem-f58ae0fd) · [NEM · AUD-P07c · Movement-Abilities und kontinuierliche Surface Loops konsumieren](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/AUD.md#nem-39d645e1) · [NEM · AUD-P07d · Equipment- und Action-Audio an gemeinsame ANM-/GPL-Timeline anbinden](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/AUD.md#nem-a1fe0df9) · [NEM · AUD-P09d · Optionalen Music-/Menu-Audio-Consumer entwickeln und validieren](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/AUD.md#nem-f3e8315b)

</details>

**Bestand / Quellcode:** FireResult, DamageResult, MatchStepEvents und MovementTechCues sind spezialisierte Resultate; NET-Event-ID und MOV-Dedup bereits geplant.

**Technische Umsetzung:**

- [ ] Gemeinsame bestehende NET/MOV Event Identity um Item/Action/Effect-Kontext erweitern, keine zweite ID-Runtime. <!-- f167e433-adc1-5b2f-8adc-a3256185a2f7 -->
- [ ] Lifecycle-, Attribute-, Ability-, Item-, Interaction- und Match-Payloads typisieren. <!-- 5235d840-54a7-533f-b80c-7aca078e2e7c -->
- [ ] Evaluation und Commit von read-only Consumer Dispatch trennen. <!-- 0d988e7c-0e9d-5811-912f-8ff87fbc2d76 -->
- [ ] Bounded Event Batches und Overflow-/Failure-Vertrag mit Core/SRV definieren. <!-- 0060474b-36be-555d-9bc3-3db273bdf9c2 -->
- [ ] Duplicate Commit, reentrancy, old-life und deterministic ordering testen. <!-- 5f5c6ac3-cf65-52f5-bec7-d8d9bd539079 -->

**Abnahme:** GPL-T24/T25/T29; ein autoritativer Commit, mehrere read-only Consumer.

**Abhängigkeiten:** ENG · P0 | GPL-03 · GPL-P01b · Schmalen GameplayTickContext und gemeinsame System-Ports definieren; ENG · P0 | GPL-03 · GPL-P03c · Character-Archetype, Possession und Life-Generation-Vertrag schneiden; ENG · P1 | MOV-09 · Movement Events, Presentation Dedup und Animation-/Audio-Vertrag definieren; NEM · P1 | NET-05 · Autoritative Gameplay Event IDs und Prediction-/Feedback-Dedup integrieren; NEM · P0 | NET-10 · Simultaneous Gameplay Resolution als explizite Match-Regel definieren

**Quellen (gepinnt):**
- [game/src/net/MatchSimulation.cpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/net/MatchSimulation.cpp)
- [game/include/nemisis/player/PlayerHealth.hpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/include/nemisis/player/PlayerHealth.hpp)
- [game/include/nemisis/weapons/WeaponTypes.hpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/include/nemisis/weapons/WeaponTypes.hpp)

**Status:** geplant; keine Implementierung, neuer Test oder Hardware-/Owner-Abnahme. Audit 06.12.2026 · Novacore `b1d639714f68d0d472e1cf8e9c56786522a390ef` · Nemisis `2abcee7e51987c221c7bb60c9b6f2874d54ce116` · Game-Consumer-Pin `4957f2de14a10a8a49c74bc18d77e3904e5375bf` (aus bisherigen Pin-Prüfungen; Engine main ≠ Consumer).

**CORE Consumer-Ergänzung · 06.12.2026:** CORE generische bounded queue/commit publication nutzen; GPL und NET besitzen typisierte semantische Events und Action IDs, kein zweiter Event Identity Contract.

**AUD-Integration (06.12.2026; offen):** Audio konsumiert immutable typisierte Result Batches und erfindet keine Gameplay Outcomes.
Kanonische Audio-Consumer: ENG · P0 | AUD-01 · AUD-P02a · Audio Event Request als typisierten Consumer gemeinsamer Gameplay-Events definieren (Task edc58c6e-8f4d-5df5-b3c3-974364d7b6ab), NEM · P0 | AUD-01 · AUD-P02b · Lokalen Cue Mapper auf echte Event-Identitäten migrieren (Task f58ae0fd-56c6-598f-9c92-b6cbd96d6ea5), NEM · P1 | AUD-07 · AUD-P07c · Movement-Abilities und kontinuierliche Surface Loops konsumieren (Task 39d645e1-f83b-5a1d-976b-17917267b75b), NEM · P1 | AUD-07 · AUD-P07d · Equipment- und Action-Audio an gemeinsame ANM-/GPL-Timeline anbinden (Task a1fe0df9-17f8-5bc6-9340-a1ef28034661), NEM · P2 | AUD-09 · AUD-P09d · Optionalen Music-/Menu-Audio-Consumer entwickeln und validieren (Task f3e8315b-7810-5342-bc5a-4f9377b99489). Bestehende fachliche Ownership und Status unverändert; dies ist keine zusätzliche harte Voraussetzung für frühere Teilabnahmen.

**Weitere Teilschritte**

- [ ] CORE generische bounded queue/commit publication nutzen; GPL und NET besitzen typisierte semantische Events und Action IDs, kein zweiter Event Identity Contract. <!-- fffd3a21-93aa-5ff4-96b8-60a557543a63 -->
- [ ] AUD-Integration: Audio konsumiert immutable typisierte Result Batches und erfindet keine Gameplay Outcomes. <!-- 39c53bd7-9c1c-5806-a00f-f57a9bbe8037 -->

`d1c73144-088e-569b-bf3a-3a7618a9c8cc` · `Novacore` · `gameplay-framework` · `GPL-08` · `aaa-plan`
<!-- Nexus 69ffb029-044a-503d-854e-7acc1d381743 | 2026-12-06T10:18:02.646Z | 2026-12-06T16:09:41.713Z -->

<a name="eng-3b417de8"></a>

## ENG · P1 | GPL-08 · GPL-P08c · Game Mode Interface und explizite Team Identity schneiden

**Offen** · Priorität `mid` · Stufe 23 · [02 · NovaCore Engine · Roadmap & Architecture](../reference/Roadmap.md)

**Voraussetzungen**  [ENG · GPL-P02d · Typisierte Gameplay Definition Schemas und AST-Handles definieren](#eng-edcdf338) · [ENG · GPL-P01b · Schmalen GameplayTickContext und gemeinsame System-Ports definieren](#eng-fa7adce2) · [NEM · SRV-P04b · Match Roster, Slot Reservation und Team-Zuordnung validieren](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/SRV.md#nem-7fc66a8b)

**Direkte Folgeaufgaben**  [NEM · GPL-P08d · Tatsächliche Match-Mode-Config und unterstützte Regeln vereinheitlichen](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/GPL.md#nem-cef3ed19)

**Bestand / Quellcode:** MatchMode enthält Duel/TDM; Teamzuordnung aktuell slot%2. SRV-Roster und Lifecycle sind bereits geplant.

**Technische Umsetzung:**

- [ ] Match Definition von mutable Runtime State trennen. <!-- 99fa1427-0fc7-5146-a63a-c2538dc0ab88 -->
- [ ] Validate/Start/OnEvent/Update/EvaluateOutcome als kleine Rules-Ports definieren. <!-- 796338f1-33ca-5ff0-b540-bcedc312a540 -->
- [ ] TeamId/ParticipantRole aus SRV-Roster übernehmen, nicht implizit aus Container-Index ableiten. <!-- 1c8aaeb4-b17b-5b19-adfa-d468c192e8de -->
- [ ] Timer-/Score-/Respawn-Policy versionieren, finale Result Records von SRV konsumieren. <!-- 1391c959-0225-599b-a2bb-f580796ec215 -->
- [ ] Zunächst Duel/TDM-Parität testen, weitere Modi nur nach Gate. <!-- 30bccdc9-cbd3-50d1-bfb4-877985c8c686 -->

**Abnahme:** GPL-T23/T24/T30; kein zweiter Match Host oder Lifecycle.

**Abhängigkeiten:** ENG · P0 | GPL-02 · GPL-P02d · Typisierte Gameplay Definition Schemas und AST-Handles definieren; ENG · P0 | GPL-03 · GPL-P01b · Schmalen GameplayTickContext und gemeinsame System-Ports definieren; NEM · P1 | SRV-04 · SRV-P04b · Match Roster, Slot Reservation und Team-Zuordnung validieren

**Quellen (gepinnt):**
- [game/include/nemisis/net/MatchRules.hpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/include/nemisis/net/MatchRules.hpp)
- [game/include/nemisis/net/FacilityMatch.hpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/include/nemisis/net/FacilityMatch.hpp)
- [game/src/net/MatchSimulation.cpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/net/MatchSimulation.cpp)

**Status:** geplant; keine Implementierung, neuer Test oder Hardware-/Owner-Abnahme. Audit 06.12.2026 · Novacore `b1d639714f68d0d472e1cf8e9c56786522a390ef` · Nemisis `2abcee7e51987c221c7bb60c9b6f2874d54ce116` · Game-Consumer-Pin `4957f2de14a10a8a49c74bc18d77e3904e5375bf` (aus bisherigen Pin-Prüfungen; Engine main ≠ Consumer).

`3b417de8-5f7f-5fe2-a4cd-d8254c64f137` · `Novacore` · `gameplay-framework` · `GPL-08` · `aaa-plan`
<!-- Nexus 086d6b14-3dfd-50b2-adbc-a94b763e18fc | 2026-12-06T10:18:02.646Z | 2026-12-06T10:18:02.646Z -->

<a name="eng-af20ce34"></a>

## ENG · P1 | GPL-09 · GPL-P09b · Gameplay Component Schemas auf gemeinsamer NET Registry definieren

**Offen** · Priorität `mid` · Stufe 25 · [02 · NovaCore Engine · Roadmap & Architecture](../reference/Roadmap.md)

**Voraussetzungen**  [ENG · GPL-P04c · Individuelle Item Instance IDs und Ownership-State definieren](#eng-e84dfc0f) · [ENG · GPL-P06a · Allgemeinen Ability Lifecycle mit validierten Activation Results entwickeln](#eng-d645a23c) · [ENG · GPL-P05c · Bounded Gameplay Effects, Lifetime und Stacking implementieren](#eng-b4d49799) · [ENG · GPL-P08a · Typisierte Gameplay Result Events und immutable Commit Batches definieren](#eng-d1c73144) · [ENG · Network Entity-/Component-Registry und versionierte Owner-/Remote-Schemas](NET.md#eng-eeca9008)

**Direkte Folgeaufgaben**  [NEM · GPL-P09c · GPL-States und Events in vorhandene Prediction/Reconciliation integrieren](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/GPL.md#nem-b1abe8d7) · [ENG · GPL-P01d · Gameplay Framework Contract und Headless SDK Acceptance abnehmen](#eng-16ac0c02)

**Bestand / Quellcode:** Match Codec ist auf zwei Equipment-Definitionen und feste Health/Respawn-Felder spezialisiert; NET Owner/Remote Schema existiert als Plan.

**Technische Umsetzung:**

- [ ] Pro Feld Authority, Prediction, Replication, History und cosmetic-only klassifizieren. <!-- 6422dc0a-9695-52a1-95d5-97bfee5ccb5d -->
- [ ] Item/Life/Action/Effect-Identitäten und bounded counts in NET-Schema aufnehmen. <!-- ac2dcf84-52fc-5958-8281-fec7f83dbcf2 -->
- [ ] Owner State vollständig und Remote State nur relevant veröffentlichen. <!-- 5f7e21b1-3797-5e61-a87e-b50cba979c49 -->
- [ ] Schema Version, Invariants und Decode-/Apply-Validierung vereinbaren. <!-- 6b91af72-8688-547d-b1e3-80b0761aa7d4 -->
- [ ] Roundtrip, missing/unknown fields, capacity und alte generations prüfen. <!-- 63dbb3c8-a180-563f-a688-c51b0d99a3b9 -->

**Abnahme:** GPL-T27; keine separate GPL Replication Runtime.

**Abhängigkeiten:** ENG · P0 | GPL-06 · GPL-P04c · Individuelle Item Instance IDs und Ownership-State definieren; ENG · P1 | GPL-05 · GPL-P06a · Allgemeinen Ability Lifecycle mit validierten Activation Results entwickeln; ENG · P1 | GPL-04 · GPL-P05c · Bounded Gameplay Effects, Lifetime und Stacking implementieren; ENG · P1 | GPL-08 · GPL-P08a · Typisierte Gameplay Result Events und immutable Commit Batches definieren; ENG · P1 | NET-07 · Network Entity-/Component-Registry und versionierte Owner-/Remote-Schemas

**Quellen (gepinnt):**
- [game/src/net/SnapshotMessages.cpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/net/SnapshotMessages.cpp)
- [game/src/net/FacilityMatchCodec.cpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/net/FacilityMatchCodec.cpp)
- [game/include/nemisis/net/FacilityMatch.hpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/include/nemisis/net/FacilityMatch.hpp)

**Status:** geplant; keine Implementierung, neuer Test oder Hardware-/Owner-Abnahme. Audit 06.12.2026 · Novacore `b1d639714f68d0d472e1cf8e9c56786522a390ef` · Nemisis `2abcee7e51987c221c7bb60c9b6f2874d54ce116` · Game-Consumer-Pin `4957f2de14a10a8a49c74bc18d77e3904e5375bf` (aus bisherigen Pin-Prüfungen; Engine main ≠ Consumer).

**CORE Consumer-Ergänzung · 06.12.2026:** Gameplay Component Schemas auf Core stable Component/Field IDs und NET expliziten wire mappings aufbauen, nicht typeid/Memory layout serialisieren.

**Weitere Teilschritte**

- [ ] Gameplay Component Schemas auf Core stable Component/Field IDs und NET expliziten wire mappings aufbauen, nicht typeid/Memory layout serialisieren. <!-- 99edaf5c-9461-565d-a7b4-24ef9dd13640 -->

`af20ce34-037d-5bfd-be8f-24c0df44a528` · `Novacore` · `gameplay-framework` · `GPL-09` · `aaa-plan`
<!-- Nexus a919a8b3-73cb-5e60-b2ff-920d2ffd99c9 | 2026-12-06T10:18:02.646Z | 2026-12-06T11:26:50.395Z -->

<a name="eng-5b452559"></a>

## ENG · P1 | GPL-09 · GPL-P09d · Gameplay Runtime Hot Paths und bounded Ressourcenbudgets messen

**Offen** · Priorität `mid` · Stufe 25 · [02 · NovaCore Engine · Roadmap & Architecture](../reference/Roadmap.md)

**Voraussetzungen**  [ENG · GPL-P07b · Attachment Compatibility und revisionsbasierte Effective Definition kompilieren](#eng-194c07da) · [ENG · GPL-P05c · Bounded Gameplay Effects, Lifetime und Stacking implementieren](#eng-b4d49799) · [ENG · GPL-P08a · Typisierte Gameplay Result Events und immutable Commit Batches definieren](#eng-d1c73144) · [ENG · SRV-P08a · Server Memory Scope, Allocator-Budgets und High-Water Telemetrie definieren](SRV.md#eng-612691ea) · [ENG · SRV-P08b · Single-writer Server Job- und Snapshot-Publish-Vertrag evaluieren](SRV.md#eng-fede2200)

**Direkte Folgeaufgaben**  [ENG · GPL-P01d · Gameplay Framework Contract und Headless SDK Acceptance abnehmen](#eng-16ac0c02)

**Bestand / Quellcode:** String-/Map-Lookups und Effective Definition Rebuild; aktuelle Kosten nicht gemessen.

**Technische Umsetzung:**

- [ ] Baseline für Definition Lookup, aktive Effects, Event Batches und Inventory Transaktionen messen. <!-- f300cac9-3098-52bc-8e3f-8ace7265a433 -->
- [ ] Revision Cache, vorbereitete Indices und begrenzte NextTick/Expiry-Queues vergleichen. <!-- ab787872-6328-5f07-928c-c4d62fa9a504 -->
- [ ] Core/SRV Scratch-/Pool- und Single-Writer-Verträge nutzen. <!-- 83a8a515-57a6-5e43-84e7-3401fce78dcd -->
- [ ] CPU P99 im 6v6-Workload, Allocation Count, Queue High-Water und invalid capacity erfassen. <!-- 2350805c-329f-5339-ac8c-675673b35fd3 -->
- [ ] Planungsbudget 1,2 ms Gameplay Policy separat messen; keine Gesamt-P99 aus Teilwerten ableiten. <!-- 18a3cb9a-f79f-5e5a-a2a1-895d1c3d66db -->

**Abnahme:** GPL-T08/T29; belegte Ressourcenlimits und keine unnötigen Rebuilds.

**Abhängigkeiten:** ENG · P1 | GPL-06 · GPL-P07b · Attachment Compatibility und revisionsbasierte Effective Definition kompilieren; ENG · P1 | GPL-04 · GPL-P05c · Bounded Gameplay Effects, Lifetime und Stacking implementieren; ENG · P1 | GPL-08 · GPL-P08a · Typisierte Gameplay Result Events und immutable Commit Batches definieren; ENG · P1 | SRV-06 · SRV-P08a · Server Memory Scope, Allocator-Budgets und High-Water Telemetrie definieren; ENG · P1 | SRV-07 · SRV-P08b · Single-writer Server Job- und Snapshot-Publish-Vertrag evaluieren

**Quellen (gepinnt):**
- [game/src/GameApp.cpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/GameApp.cpp)
- [game/src/weapons/WeaponAttachments.cpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/weapons/WeaponAttachments.cpp)
- [engine/include/novacore/ecs/World.hpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/include/novacore/ecs/World.hpp)

**Status:** geplant; keine Implementierung, neuer Test oder Hardware-/Owner-Abnahme. Audit 06.12.2026 · Novacore `b1d639714f68d0d472e1cf8e9c56786522a390ef` · Nemisis `2abcee7e51987c221c7bb60c9b6f2874d54ce116` · Game-Consumer-Pin `4957f2de14a10a8a49c74bc18d77e3904e5375bf` (aus bisherigen Pin-Prüfungen; Engine main ≠ Consumer).

**CORE Consumer-Ergänzung · 06.12.2026:** Gameplay hot paths/active effects mit Core memory-domain/trace/queue metrics messen; GPL owns gameplay budgets and semantics.

**Weitere Teilschritte**

- [ ] Gameplay hot paths/active effects mit Core memory-domain/trace/queue metrics messen; GPL owns gameplay budgets and semantics. <!-- 181ed438-cfb3-595b-b4ef-649bfb6f87ce -->

`5b452559-5916-5fc8-9ab3-d6b3f4f2a1cf` · `Novacore` · `gameplay-framework` · `GPL-09` · `aaa-plan`
<!-- Nexus fcc0f5de-605e-5ed9-98ea-307bfe4e6867 | 2026-12-06T10:18:02.646Z | 2026-12-06T11:26:50.395Z -->

<a name="eng-1350beb2"></a>

## ENG · P2 | GPL-11 · GPL-P10e · Begrenzten typisierten Gameplay Graph Compiler als Pilot evaluieren

**Offen** · Priorität `low` · Stufe 27 · [02 · NovaCore Engine · Roadmap & Architecture](../reference/Roadmap.md)

**Voraussetzungen**  [ENG · GPL-P06a · Allgemeinen Ability Lifecycle mit validierten Activation Results entwickeln](#eng-d645a23c) · [ENG · GPL-P06b · Deterministische Action Arbitration und Channel-Policies definieren](#eng-0f15489b) · [ENG · GPL-P07e · Generische Interaction Definitions, Candidate- und Commit-Vertrag entwickeln](#eng-5f36529c) · [ENG · GPL-P08a · Typisierte Gameplay Result Events und immutable Commit Batches definieren](#eng-d1c73144) · [STU · GPL-P10b · Ability Designer mit Conditions, Timing und Action Diagnostics integrieren](../../studio/tasks/GPL.md#stu-ca8f764d)

**Bestand / Quellcode:** Keine allgemeine Gameplay Graph Runtime nachgewiesen; MOV und ANM planen eigene spezialisierte Graphs.

**Technische Umsetzung:**

- [ ] Erste typisierte Nodes für Intent, Condition, vorhandene Operation und Result definieren. <!-- a1d4e42e-f7bf-5c8d-93bf-2bf4fcbf2f25 -->
- [ ] Port Types, Required References, Authority und Side Effects validieren. <!-- f538e60d-ba95-5bef-8208-9005eed56baa -->
- [ ] Zyklen, Timer/Continuation und Instruction-/Event-Budget begrenzen. <!-- 29bc2ca6-3f88-5272-b68e-55227079ea7b -->
- [ ] Kompilierte Graphs ausschließlich über gemeinsame GPL/MOV/PHY-Operationen ausführen. <!-- 7bc8f007-f728-5246-b937-4492ef9bdff1 -->
- [ ] Kleinen reproduzierbaren Ability-/Interaction-Pilot gegen direkte Runtime vergleichen. <!-- 339b487b-845e-5340-bfbe-dd3cfade94f8 -->

**Abnahme:** GPL-T18/T20/T28/T29; erst nach stabilen Runtime-Verträgen; kein universelles Scripting auf Vorrat.

**Abhängigkeiten:** ENG · P1 | GPL-05 · GPL-P06a · Allgemeinen Ability Lifecycle mit validierten Activation Results entwickeln; ENG · P1 | GPL-05 · GPL-P06b · Deterministische Action Arbitration und Channel-Policies definieren; ENG · P1 | GPL-07 · GPL-P07e · Generische Interaction Definitions, Candidate- und Commit-Vertrag entwickeln; ENG · P1 | GPL-08 · GPL-P08a · Typisierte Gameplay Result Events und immutable Commit Batches definieren; STU · P1 | GPL-10 · GPL-P10b · Ability Designer mit Conditions, Timing und Action Diagnostics integrieren

**Quellen (gepinnt):**
- [CMakeLists.txt](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/CMakeLists.txt)
- [tools/world_editor/CMakeLists.txt](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/CMakeLists.txt)
- [docs/recovery/ROADMAP.md](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/docs/recovery/ROADMAP.md)

**Status:** geplant; keine Implementierung, neuer Test oder Hardware-/Owner-Abnahme. Audit 06.12.2026 · Novacore `b1d639714f68d0d472e1cf8e9c56786522a390ef` · Nemisis `2abcee7e51987c221c7bb60c9b6f2874d54ce116` · Game-Consumer-Pin `4957f2de14a10a8a49c74bc18d77e3904e5375bf` (aus bisherigen Pin-Prüfungen; Engine main ≠ Consumer).

`1350beb2-d7e5-55af-8964-b321d3f27102` · `Novacore` · `gameplay-framework` · `GPL-11` · `aaa-plan`
<!-- Nexus 65fc98c6-7021-5fcb-b297-ed8dacf6c6d4 | 2026-12-06T10:18:02.646Z | 2026-12-06T10:18:02.646Z -->

<a name="eng-16ac0c02"></a>

## ENG · P0 | GPL-12 · GPL-P01d · Gameplay Framework Contract und Headless SDK Acceptance abnehmen

**Offen** · Priorität `high` · Stufe 28 · [02 · NovaCore Engine · Roadmap & Architecture](../reference/Roadmap.md)

**Voraussetzungen**  [ENG · GPL-P02b · Semantisch transaktionalen Gameplay-Reload an AST/Core anbinden](#eng-916b29a5) · [ENG · GPL-P03c · Character-Archetype, Possession und Life-Generation-Vertrag schneiden](#eng-8652600d) · [ENG · GPL-P05c · Bounded Gameplay Effects, Lifetime und Stacking implementieren](#eng-b4d49799) · [ENG · GPL-P06a · Allgemeinen Ability Lifecycle mit validierten Activation Results entwickeln](#eng-d645a23c) · [ENG · GPL-P07a · Slot-basiertes Inventory und atomare Transfers entwickeln](#eng-742dcdfb) · [ENG · GPL-P07g · Gameplay Entity Factory und Prefab-Component-Vertrag vorbereiten](#eng-942bb6b5) · [ENG · GPL-P08a · Typisierte Gameplay Result Events und immutable Commit Batches definieren](#eng-d1c73144) · [ENG · GPL-P09b · Gameplay Component Schemas auf gemeinsamer NET Registry definieren](#eng-af20ce34) · [ENG · GPL-P09d · Gameplay Runtime Hot Paths und bounded Ressourcenbudgets messen](#eng-5b452559) · [ENG · SRV-P05g · Server Runtime-, Scheduler- und unabhängige SDK-/Package-Gates abnehmen](SRV.md#eng-e6e28aaf)

**Direkte Folgeaufgaben**  [NEM · GPL-P01e · Nemisis Gameplay Production Acceptance mit 1v1 und 6v6 abnehmen](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/GPL.md#nem-a0306746) · [STU · GPL-P10f · Studio-to-Game-to-Server Gameplay Roundtrip abnehmen](../../studio/tasks/GPL.md#stu-500f11ea)

**Bestand / Quellcode:** Vorhandene Headless CI und SDK-Tests sind historische Nachweise; kein neuer GPL-Build durchgeführt.

**Technische Umsetzung:**

- [ ] Neue GPL Contracts mit bestehenden Unit/Replay/SDK-Tests zusammenführen. <!-- ef0358e5-e487-5f8b-a7f4-7e298dd3fc3e -->
- [ ] Failure Injection, bounded counts, deterministische Commit- und Ownership-Invariants ausführen. <!-- a5e02bb2-b1a9-55ec-b672-360ea2174dbc -->
- [ ] Clean Headless Consumer ohne Render-/Studio-Abhängigkeit prüfen. <!-- a5089424-ca3f-5aaf-b672-e17aa5cd68da -->
- [ ] Exakte Engine-/Game-Pins, Config Revisions und CPU-/Memory-Budgets dokumentieren. <!-- 60371d68-0268-5fc5-aa27-90880c17ea0a -->
- [ ] Keine Freigabe ohne nachgewiesenen Consumer und vollständigen Regression Report. <!-- 625804a1-98c8-50e5-929d-bf85e17a175a -->

**Abnahme:** GPL-T01–30 relevante Engine-Contracts; keine Hardware-/Owner-Abnahme erfinden.

**Abhängigkeiten:** ENG · P0 | GPL-01 · GPL-P02b · Semantisch transaktionalen Gameplay-Reload an AST/Core anbinden; ENG · P0 | GPL-03 · GPL-P03c · Character-Archetype, Possession und Life-Generation-Vertrag schneiden; ENG · P1 | GPL-04 · GPL-P05c · Bounded Gameplay Effects, Lifetime und Stacking implementieren; ENG · P1 | GPL-05 · GPL-P06a · Allgemeinen Ability Lifecycle mit validierten Activation Results entwickeln; ENG · P1 | GPL-06 · GPL-P07a · Slot-basiertes Inventory und atomare Transfers entwickeln; ENG · P1 | GPL-07 · GPL-P07g · Gameplay Entity Factory und Prefab-Component-Vertrag vorbereiten; ENG · P1 | GPL-08 · GPL-P08a · Typisierte Gameplay Result Events und immutable Commit Batches definieren; ENG · P1 | GPL-09 · GPL-P09b · Gameplay Component Schemas auf gemeinsamer NET Registry definieren; ENG · P1 | GPL-09 · GPL-P09d · Gameplay Runtime Hot Paths und bounded Ressourcenbudgets messen; ENG · P0 | SRV-12 · SRV-P05g · Server Runtime-, Scheduler- und unabhängige SDK-/Package-Gates abnehmen

**Quellen (gepinnt):**
- [CMakeLists.txt](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/CMakeLists.txt)
- [engine/include/novacore/ecs/World.hpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/include/novacore/ecs/World.hpp)
- [cmake/FacilityMatch.cmake](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/cmake/FacilityMatch.cmake)

**Status:** geplant; keine Implementierung, neuer Test oder Hardware-/Owner-Abnahme. Audit 06.12.2026 · Novacore `b1d639714f68d0d472e1cf8e9c56786522a390ef` · Nemisis `2abcee7e51987c221c7bb60c9b6f2874d54ce116` · Game-Consumer-Pin `4957f2de14a10a8a49c74bc18d77e3904e5375bf` (aus bisherigen Pin-Prüfungen; Engine main ≠ Consumer).

`16ac0c02-f51f-5030-b875-5a29b543b77f` · `Novacore` · `gameplay-framework` · `GPL-12` · `aaa-plan`
<!-- Nexus 5b8bcf28-a8eb-524c-9007-2027022780a3 | 2026-12-06T10:18:02.646Z | 2026-12-06T10:18:02.646Z -->
