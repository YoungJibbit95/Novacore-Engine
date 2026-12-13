# NovaCore Studio · Core und ECS

[Gemeinsame Integration](../../README.md) · [NovaCore Engine](../../engine/README.md) · [Nemisis](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/README.md) · [NovaCore Studio](../README.md)

4 Aufgaben · [Reihenfolge](../../ORDER.md) · [NovaCore Engine](../../engine/tasks/CORE.md) · [Nemisis](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/CORE.md)

| Aufgabe | Nexus | Stufe | Direkte Voraussetzungen |
| --- | --- | ---: | ---: |
| [CORE-10 · CORE-P10d · Entity Browser, Query Builder und Component Inspector in Studio integrieren](#stu-ae3351ba) | P1 · Offen | 15 | 5 |
| [CORE-10 · CORE-P10e · Memory Inspector, Job Timeline und System Graph in Diagnostics integrieren](#stu-5efcc7e3) | P1 · Offen | 12 | 4 |
| [CORE-10 · CORE-P10f · Config Candidate, Schema Errors und sichere Revisionsvorschau im Studio zeigen](#stu-4ab9caa9) | P1 · Offen | 16 | 4 |
| [CORE-12 · CORE-P10h · Core-/ECS-Inspector und Studio-to-Game-to-Headless-Roundtrip abnehmen](#stu-e6c1caa3) | P1 · Offen | 17 | 5 |

<a name="stu-ae3351ba"></a>

## STU · P1 | CORE-10 · CORE-P10d · Entity Browser, Query Builder und Component Inspector in Studio integrieren

**Offen** · Priorität `mid` · Stufe 15 · [03 · NovaCore Studio · Roadmap & 10 Workspaces](../reference/Roadmap.md)

**Voraussetzungen**  [ENG · CORE-P05c · Typisierte ECS Queries, Read-/Write-Views und Filter implementieren](../../engine/tasks/CORE.md#eng-c5d59d76) · [ENG · CORE-P09a · Stabile Component Schema IDs und Property Reflection Registry entwickeln](../../engine/tasks/CORE.md#eng-52df5ff5) · [ENG · CORE-P09b · Versionierte Component Serialization und Schema Migration bereitstellen](../../engine/tasks/CORE.md#eng-e473ac1b) · [ENG · CORE-P06c · World-lokale Entity-Hierarchie und Dirty Transform Evaluation schneiden](../../engine/tasks/CORE.md#eng-33dd1ef3) · [STU · STU-P03d · Typisierten Property Editor an CORE Reflection und Document Commands anbinden](STU.md#stu-4445964b)

**Direkte Folgeaufgaben**  [STU · CORE-P10f · Config Candidate, Schema Errors und sichere Revisionsvorschau im Studio zeigen](#stu-4ab9caa9) · [STU · CORE-P10h · Core-/ECS-Inspector und Studio-to-Game-to-Headless-Roundtrip abnehmen](#stu-e6c1caa3) · [STU · WLD-P04h · World Outliner, Layers und Prefab-Overrides im bestehenden World Workspace integrieren](WLD.md#stu-b48bda7c)

**Bestand / Quellcode:** Vorhandener Diagnostics-/World-/Character-Bereich; kein allgemeiner ECS Query Inspector nachgewiesen. Keine neue Top-Level-View ohne Entscheidung.

**Technische Umsetzung:**

- [ ] World Selector für Game/Preview/Test mit WorldId/Epoch, Entity Generation und stale/retired Status anzeigen. <!-- a88ff211-fc6b-5c8e-a980-0b721a870db8 -->
- [ ] Read-only Entity Browser, Component Counts, Include/Exclude Query Builder und backend-neutrale Pool/Table-Metriken. <!-- 3adafff8-0a00-52b1-9774-c46b9ad8ec18 -->
- [ ] Property Inspector aus Reflection mit Einheiten, validierten edit permissions und Candidate Errors; runtime authority nicht frei editieren. <!-- 77340c52-43f2-538e-9104-5e223c3cf3e1 -->
- [ ] Structural Command History und Preview/Edit Undo/Redo über vorhandene Studio-Workflow-Verträge anbinden. <!-- c9df5298-ba76-56c9-9796-f5750c5ce97e -->
- [ ] Zwei Preview Worlds, stale entity, invalid value, save/reopen und headless schema roundtrip testen; echte Daten, keine Mock-Metrik. <!-- ed796ecb-9096-5e9d-b5a2-33ff98f2db6d -->

**Abnahme:** CORE-T02/T09/T12/T31/T32/T33; native Studio-/Owner-Abnahme separat.

**Abhängigkeiten:** ENG · P1 | CORE-03 · CORE-P05c · Typisierte ECS Queries, Read-/Write-Views und Filter implementieren; ENG · P1 | CORE-08 · CORE-P09a · Stabile Component Schema IDs und Property Reflection Registry entwickeln; ENG · P1 | CORE-08 · CORE-P09b · Versionierte Component Serialization und Schema Migration bereitstellen; ENG · P1 | CORE-03 · CORE-P06c · World-lokale Entity-Hierarchie und Dirty Transform Evaluation schneiden

**Quellen (gepinnt; externe Kandidaten separat):**
- [`tools/world_editor/CMakeLists.txt`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/CMakeLists.txt)
- [`engine/include/novacore/ecs/World.hpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/include/novacore/ecs/World.hpp)
- [`engine/include/novacore/world/WorldDocument.hpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/include/novacore/world/WorldDocument.hpp)

**Status:** geplant; keine Implementierung, neuer Test oder Hardware-/Owner-Abnahme. Audit 06.12.2026 · Engine `b1d639714f68d0d472e1cf8e9c56786522a390ef` · Game `2abcee7e51987c221c7bb60c9b6f2874d54ce116` · Game- und UI-Consumer-Pin `4957f2de14a10a8a49c74bc18d77e3904e5375bf`. Vor Umsetzung erneut abgleichen.

World Deep Dive 06.12.2026 · Ergänzung (WLD, offen):
World Outliner/Prefab Inspector uses public reflection/query, not backend-private ECS stores.

**STU-Integration · 07.12.2026:** Entity Browser/Component Inspector konsumiert shared Studio Property/Document Commands und CORE Reflection, kein Zugriff auf private Storage Pools.
Gemeinsame STU-Aufgabe: STU · P1 · STU-03 · STU-P03d · Typisierten Property Editor an CORE Reflection und Document Commands anbinden (native ID `4445964b-e70a-535d-9736-9ff112d23610`). Bestehender Fach-Scope und Status bleiben erhalten.
Zusätzliche gemeinsame native Voraussetzung(en): STU · P1 · STU-03 · STU-P03d · Typisierten Property Editor an CORE Reflection und Document Commands anbinden.

**Weitere Teilschritte**

- [ ] World Outliner/Prefab Inspector uses public reflection/query, not backend-private ECS stores. <!-- 726d69b7-7f99-58f9-85e2-575af838636b -->
- [ ] Entity Browser/Component Inspector konsumiert shared Studio Property/Document Commands und CORE Reflection, kein Zugriff auf private Storage Pools. <!-- 43ec5aed-1386-507c-bc67-fdd670e2c3d2 -->

`ae3351ba-af84-5c87-a19c-6917d366f3a8` · `Novacore Studio` · `core-ecs` · `CORE-10` · `aaa-plan`
<!-- Nexus 4c72dd7a-132c-57ee-bedb-c3ce046d11d8 | 2026-12-06T11:26:50.395Z | 2026-12-07T09:36:04.950Z -->

<a name="stu-5efcc7e3"></a>

## STU · P1 | CORE-10 · CORE-P10e · Memory Inspector, Job Timeline und System Graph in Diagnostics integrieren

**Offen** · Priorität `mid` · Stufe 12 · [03 · NovaCore Studio · Roadmap & 10 Workspaces](../reference/Roadmap.md)

**Voraussetzungen**  [ENG · CORE-P10b · Gemeinsame Trace-/Metrics-API und CPU Critical Path messen](../../engine/tasks/CORE.md#eng-1fb8628e) · [ENG · CORE-P06d · System Registry und typisierte Component-/Resource-Access-Descriptors entwickeln](../../engine/tasks/CORE.md#eng-fe0f3a8f) · [ENG · CORE-P10c · Strukturierte Logs, Error-Kategorien und bounded Sinks entwickeln](../../engine/tasks/CORE.md#eng-40169011) · [ENG · CORE-P07b · CPU Memory Domains und Tracking Resource als gemeinsame Basis etablieren](../../engine/tasks/CORE.md#eng-68e98823)

**Direkte Folgeaufgaben**  [STU · CORE-P10h · Core-/ECS-Inspector und Studio-to-Game-to-Headless-Roundtrip abnehmen](#stu-e6c1caa3) · [STU · WLD-P06g · World Cell-, Cook- und Residency-Inspector in Diagnostics integrieren](WLD.md#stu-2e7c0d73) · [STU · AUD-P10c · Mixer-, Attenuation- und Voice-Inspector in Studio integrieren](AUD.md#stu-9861331c) · [STU · AUD-P10e · Audio Diagnostics in bestehende Trace-/Memory-Ansichten einbinden](AUD.md#stu-cabfb3db) · [STU · STU-P09a · Workspace-unabhängigen Diagnostics Capture und Source-Identität integrieren](STU.md#stu-fc29c453) · [STU · STU-P09b · Gemeinsamen Laboratory Fixture Runner und Trace-Navigation integrieren](STU.md#stu-a2d46810)

**Bestand / Quellcode:** Bestehende RND/PHY/MOV/NET/SRV/ANM/GPL Diagnostics-Aufgaben bleiben kanonisch; Core zeigt generische Infrastruktur in derselben View.

**Technische Umsetzung:**

- [ ] Memory-Domains, current/peak bytes, allocation count, scratch high-water, retired resources und budget rejections anzeigen. <!-- db213be9-b046-52a8-ab38-c9e9b5b733f8 -->
- [ ] Job timeline mit queue wait/execution/dependency/fence, Scope/Cancel/Failure und Main/Worker/IO-Lanes. <!-- b25d94ca-4dc5-5ef0-bae6-11cbec558b4c -->
- [ ] System Graph mit tatsächlichen reads/writes, phase, barrier und konfliktbegründung visualisieren; Critical Path nicht summierte Parallelzeiten. <!-- b55c8f9c-e734-5530-a9e3-05f778b31a41 -->
- [ ] Vorhandene RND GPU timings, NET command trace, SRV tick/health und ANM pose traces über gemeinsame IDs korrelieren. <!-- a71cc91a-c964-5599-8a41-2df7077a981c -->
- [ ] Recorded/Live-Daten klar kennzeichnen, CSV/JSON Export und pressure/failure fixture prüfen; kein fictitious live dashboard. <!-- 403988e4-e028-5322-aa4d-41ca702ff509 -->

**Abnahme:** CORE-T18/T20/T21/T22/T34; native Layout/HiDPI und Telemetry-Overhead separat abnehmen.

**Abhängigkeiten:** ENG · P1 | CORE-10 · CORE-P10b · Gemeinsame Trace-/Metrics-API und CPU Critical Path messen; ENG · P1 | CORE-06 · CORE-P06d · System Registry und typisierte Component-/Resource-Access-Descriptors entwickeln; ENG · P1 | CORE-10 · CORE-P10c · Strukturierte Logs, Error-Kategorien und bounded Sinks entwickeln; ENG · P1 | CORE-04 · CORE-P07b · CPU Memory Domains und Tracking Resource als gemeinsame Basis etablieren

**Quellen (gepinnt; externe Kandidaten separat):**
- [`tools/world_editor/CMakeLists.txt`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/CMakeLists.txt)
- [`engine/include/novacore/render/Renderer.hpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/include/novacore/render/Renderer.hpp)
- [`game/include/nemisis/GameApp.hpp`](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/include/nemisis/GameApp.hpp)

**Status:** geplant; keine Implementierung, neuer Test oder Hardware-/Owner-Abnahme. Audit 06.12.2026 · Engine `b1d639714f68d0d472e1cf8e9c56786522a390ef` · Game `2abcee7e51987c221c7bb60c9b6f2874d54ce116` · Game- und UI-Consumer-Pin `4957f2de14a10a8a49c74bc18d77e3904e5375bf`. Vor Umsetzung erneut abgleichen.

**AUD-Integration (06.12.2026; offen):** Audio Voice/Bus/Device/Queue Trace in bestehende Diagnostics integrieren, keine fiktiven Live-Werte.
Kanonische Audio-Consumer: STU · P1 | AUD-11 · AUD-P10c · Mixer-, Attenuation- und Voice-Inspector in Studio integrieren (Task 9861331c-a756-5725-bc02-0329f84694cd), STU · P1 | AUD-11 · AUD-P10e · Audio Diagnostics in bestehende Trace-/Memory-Ansichten einbinden (Task cabfb3db-a793-506f-959b-a302d56d9393). Bestehende fachliche Ownership und Status unverändert; dies ist keine zusätzliche harte Voraussetzung für frühere Teilabnahmen.

**STU-Integration · 07.12.2026:** Memory/Job/System Graph Diagnostics beobachtet auch inaktive Workspaces, tatsächliche source/time validity erhalten.
Gemeinsame STU-Aufgabe: STU · P1 · STU-10 · STU-P09a · Workspace-unabhängigen Diagnostics Capture und Source-Identität integrieren (native ID `fc29c453-9325-56dc-9186-fb07b9619899`). Bestehender Fach-Scope und Status bleiben erhalten.

**Weitere Teilschritte**

- [ ] AUD-Integration: Audio Voice/Bus/Device/Queue Trace in bestehende Diagnostics integrieren, keine fiktiven Live-Werte. <!-- 29530b77-6f4d-50eb-b901-59a0d812aa9e -->
- [ ] Memory/Job/System Graph Diagnostics beobachtet auch inaktive Workspaces, tatsächliche source/time validity erhalten. <!-- 23bf1417-6651-52c6-9623-d31467fac781 -->

`5efcc7e3-6965-55d7-bde7-6900fefb7fad` · `Novacore Studio` · `core-ecs` · `CORE-10` · `aaa-plan`
<!-- Nexus 04a7483e-0be0-54c4-aeb0-928c37b5f414 | 2026-12-06T11:26:50.395Z | 2026-12-07T09:36:04.950Z -->

<a name="stu-4ab9caa9"></a>

## STU · P1 | CORE-10 · CORE-P10f · Config Candidate, Schema Errors und sichere Revisionsvorschau im Studio zeigen

**Offen** · Priorität `mid` · Stufe 16 · [03 · NovaCore Studio · Roadmap & 10 Workspaces](../reference/Roadmap.md)

**Voraussetzungen**  [ENG · CORE-P03e · ConfigRegistry Last Known Good und transaktionale Publication einführen](../../engine/tasks/CORE.md#eng-98b3b884) · [ENG · CORE-P09a · Stabile Component Schema IDs und Property Reflection Registry entwickeln](../../engine/tasks/CORE.md#eng-52df5ff5) · [ENG · CORE-P09b · Versionierte Component Serialization und Schema Migration bereitstellen](../../engine/tasks/CORE.md#eng-e473ac1b) · [STU · CORE-P10d · Entity Browser, Query Builder und Component Inspector in Studio integrieren](#stu-ae3351ba)

**Direkte Folgeaufgaben**  [STU · CORE-P10h · Core-/ECS-Inspector und Studio-to-Game-to-Headless-Roundtrip abnehmen](#stu-e6c1caa3)

**Bestand / Quellcode:** Bestehende Character-/Content-/World-Inspector und Config Hot Reload; CORE-08 hält gültige aktive Daten bei invalid candidate. Kein neuer AST-Reimport-Wizard.

**Technische Umsetzung:**

- [ ] Active vs Candidate Revision mit typed field path/error/offset, schema version und validation reason anzeigen. <!-- f6fd3562-a7e9-594e-a408-4fb7f69bf652 -->
- [ ] Preview/Edit erlaubt nur registrierte Property Permissions; nicht validierte Daten nicht in Game Runtime committen. <!-- d4e8fd43-b089-5f9c-af1d-0f2d57726972 -->
- [ ] Save/Reopen, Undo/Redo, invalid document, rewatch, missing file und Recovery gegen Last Known Good prüfen. <!-- ef42888d-8108-54dc-a955-40c5972f9ca3 -->
- [ ] AST Content Import Wizard und GPL/ANM/MOV-Inspector nutzen dieselbe Config/Schema-Fassade; keine konkurrierende Datenbank. <!-- e71ad8f8-4f09-5d20-8e5a-847a7a7070ff -->
- [ ] Headless schema migration/roundtrip und native Studio/UI-Owner-Gate mit exaktem Consumer-Pin trennen. <!-- ad377b0c-5546-5be7-9d75-c44db48b46ce -->

**Abnahme:** CORE-T24/T25/T29/T30/T31/T32; aktiver gültiger Stand bleibt sichtbar, Fehler nachvollziehbar.

**Abhängigkeiten:** ENG · P0 | CORE-08 · CORE-P03e · ConfigRegistry Last Known Good und transaktionale Publication einführen; ENG · P1 | CORE-08 · CORE-P09a · Stabile Component Schema IDs und Property Reflection Registry entwickeln; ENG · P1 | CORE-08 · CORE-P09b · Versionierte Component Serialization und Schema Migration bereitstellen; STU · P1 | CORE-10 · CORE-P10d · Entity Browser, Query Builder und Component Inspector in Studio integrieren

**Quellen (gepinnt; externe Kandidaten separat):**
- [`tools/world_editor/CMakeLists.txt`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/CMakeLists.txt)
- [`engine/src/core/ConfigRegistry.cpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/core/ConfigRegistry.cpp)
- [`engine/src/world/WorldJson.cpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/world/WorldJson.cpp)

**Status:** geplant; keine Implementierung, neuer Test oder Hardware-/Owner-Abnahme. Audit 06.12.2026 · Engine `b1d639714f68d0d472e1cf8e9c56786522a390ef` · Game `2abcee7e51987c221c7bb60c9b6f2874d54ce116` · Game- und UI-Consumer-Pin `4957f2de14a10a8a49c74bc18d77e3904e5375bf`. Vor Umsetzung erneut abgleichen.

**STU-Integration · 07.12.2026:** Config Candidate als registrierter Document-Type; Last Known Good und typed schema errors, dirty/source conflict sichtbar.
Gemeinsame STU-Aufgabe: STU · P1 · STU-02 · STU-P02e · Gemeinsamen EditorDocumentManager und stabile Document-Identitäten bereitstellen (native ID `dc5f94ce-e16f-5b2e-8d07-d2e75119d58c`). Bestehender Fach-Scope und Status bleiben erhalten.

**Weitere Teilschritte**

- [ ] Config Candidate als registrierter Document-Type; Last Known Good und typed schema errors, dirty/source conflict sichtbar. <!-- a30ec334-a83a-5e44-94ff-99bc768bf5db -->

`4ab9caa9-5480-5d90-bc4a-b5df88a52170` · `Novacore Studio` · `core-ecs` · `CORE-10` · `aaa-plan`
<!-- Nexus cd4c7c05-bb96-549d-a424-b61fd8c90e64 | 2026-12-06T11:26:50.395Z | 2026-12-07T09:36:04.950Z -->

<a name="stu-e6c1caa3"></a>

## STU · P1 | CORE-12 · CORE-P10h · Core-/ECS-Inspector und Studio-to-Game-to-Headless-Roundtrip abnehmen

**Offen** · Priorität `mid` · Stufe 17 · [03 · NovaCore Studio · Roadmap & 10 Workspaces](../reference/Roadmap.md)

**Voraussetzungen**  [STU · CORE-P10d · Entity Browser, Query Builder und Component Inspector in Studio integrieren](#stu-ae3351ba) · [STU · CORE-P10e · Memory Inspector, Job Timeline und System Graph in Diagnostics integrieren](#stu-5efcc7e3) · [STU · CORE-P10f · Config Candidate, Schema Errors und sichere Revisionsvorschau im Studio zeigen](#stu-4ab9caa9) · [ENG · CORE-P01c · Core-/ECS-Contract, Benchmark, Sanitizer und SDK-Acceptance durchführen](../../engine/tasks/CORE.md#eng-ca416fc3) · [STU · Native Owner-/HiDPI-Abnahme durchführen](BASE.md#stu-01348655)

**Direkte Folgeaufgaben**  [STU · WLD-P10c · World Studio-to-Game-to-Server Roundtrip und Owner-Abnahme durchführen](WLD.md#stu-f389b34c) · [STU · STU-P10e · Gemeinsame Studio Production Acceptance über tatsächliche Workflows durchführen](STU.md#stu-6b57d20b)

**Bestand / Quellcode:** Vorhandene native Studio-Roundtrip-Prüfung fehlgeschlagen (separater Workflow in SRV); bisherige Owner-/HiDPI-Gates bleiben offen. Core-Tools müssen echte Daten konsumieren.

**Technische Umsetzung:**

- [ ] Zwei Preview Worlds und runtime references, entity builder, query, hierarchy und command history prüfen. <!-- f9dc352c-7d6d-5f44-a6b9-7f47881c796c -->
- [ ] Component Reflection edit/undo/redo, save/reopen, schema migration und failed candidate gegen shared runtime validieren. <!-- b682da4f-a97c-5ea7-982a-4304213a7e55 -->
- [ ] Job/system graph und memory trace mit echten recorded/live Daten, keine fiktiven Werte; pressure/slow IO und stale job sichtbar. <!-- 1f30629f-7d08-5607-ac1c-e24571831e42 -->
- [ ] Dasselbe gültige authored Asset über bestehenden AST/GPL/World-Adapter im Spiel und Headless Consumer nutzen. <!-- fee6deb4-5e76-58ea-99e3-12462d9e04c3 -->
- [ ] Native HiDPI, focus, layout, owner review und exact SDK/Consumer pin getrennt von JSON-/headless Tests abnehmen. <!-- c230498d-d92c-58db-a5ab-ecdacf7d52e8 -->

**Abnahme:** CORE-T02/T09/T12/T13/T19/T21/T30–T33; G7/G8; kein behaupteter Desktop-Test ohne Ausführung.

**Abhängigkeiten:** STU · P1 | CORE-10 · CORE-P10d · Entity Browser, Query Builder und Component Inspector in Studio integrieren; STU · P1 | CORE-10 · CORE-P10e · Memory Inspector, Job Timeline und System Graph in Diagnostics integrieren; STU · P1 | CORE-10 · CORE-P10f · Config Candidate, Schema Errors und sichere Revisionsvorschau im Studio zeigen; ENG · P0 | CORE-12 · CORE-P01c · Core-/ECS-Contract, Benchmark, Sanitizer und SDK-Acceptance durchführen; STU · P0 | Native Owner-/HiDPI-Abnahme durchführen

**Quellen (gepinnt; externe Kandidaten separat):**
- [`tools/world_editor/CMakeLists.txt`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/CMakeLists.txt)
- [`game/src/world/AuthoredWorld.cpp`](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/world/AuthoredWorld.cpp)
- [`engine/src/world/WorldJson.cpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/world/WorldJson.cpp)
- [Referenz](https://github.com/YoungJibbit95/Nemisis/actions/runs/47352905858)

**Status:** geplant; keine Implementierung, neuer Test oder Hardware-/Owner-Abnahme. Audit 06.12.2026 · Engine `b1d639714f68d0d472e1cf8e9c56786522a390ef` · Game `2abcee7e51987c221c7bb60c9b6f2874d54ce116` · Game- und UI-Consumer-Pin `4957f2de14a10a8a49c74bc18d77e3904e5375bf`. Vor Umsetzung erneut abgleichen.

**STU-Integration · 07.12.2026:** CORE Roundtrip als eigener Gate im Studio Acceptance; tatsächliche Runtime-Publikation, kein statischer UI/Formatnachweis als Consumer-Erfolg.
Gemeinsame STU-Aufgabe: STU · P0 · STU-12 · STU-P10e · Gemeinsame Studio Production Acceptance über tatsächliche Workflows durchführen (native ID `6b57d20b-0df5-52d0-b37f-bd20da56d5a3`). Bestehender Fach-Scope und Status bleiben erhalten.

**Weitere Teilschritte**

- [ ] CORE Roundtrip als eigener Gate im Studio Acceptance; tatsächliche Runtime-Publikation, kein statischer UI/Formatnachweis als Consumer-Erfolg. <!-- 9d799a25-7a99-57f1-944a-df77f55efb0d -->

`e6c1caa3-4020-5acf-a206-9333ca92a989` · `Novacore Studio` · `core-ecs` · `CORE-12` · `aaa-plan`
<!-- Nexus 0fcc15a9-ea44-5b54-bc14-9d9ff899617a | 2026-12-06T11:26:50.395Z | 2026-12-07T09:36:04.950Z -->
