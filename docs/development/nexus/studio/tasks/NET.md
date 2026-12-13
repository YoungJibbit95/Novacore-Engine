# NovaCore Studio · Netzwerk und Replikation

[Gemeinsame Integration](../../README.md) · [NovaCore Engine](../../engine/README.md) · [Nemisis](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/README.md) · [NovaCore Studio](../README.md)

2 Aufgaben · [Reihenfolge](../../ORDER.md) · [NovaCore Engine](../../engine/tasks/NET.md) · [Nemisis](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/NET.md)

| Aufgabe | Nexus | Stufe | Direkte Voraussetzungen |
| --- | --- | ---: | ---: |
| [NET-11 · NET-P10b · Network Diagnostics und Command-/Baseline-Timeline in Studio](#stu-7a762ebb) | P1 · Offen | 22 | 3 |
| [NET-11 · Historical Gameplay-Pose-/Collision-Overlay im Character/Diagnostics Workspace](#stu-ffeb98e5) | P1 · Offen | 23 | 4 |

<a name="stu-7a762ebb"></a>

## STU · P1 | NET-11 · NET-P10b · Network Diagnostics und Command-/Baseline-Timeline in Studio

**Offen** · Priorität `mid` · Stufe 22 · [03 · NovaCore Studio · Roadmap & 10 Workspaces](../reference/Roadmap.md)

**Voraussetzungen**  [ENG · NET-P01 · Packet-/Command-/Snapshot-Trace und Network-Metriken etablieren](../../engine/tasks/NET.md#eng-74e479b8) · [NEM · NET-P10a · Bestehenden UDP-Impairment-Relay für reproduzierbare Profile ausbauen](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/NET.md#nem-ef396702) · [STU · MOV-P10b · Movement Laboratory, Replay Timeline und Profile A/B in Diagnostics](MOV.md#stu-cbbad4f3)

**Direkte Folgeaufgaben**  [STU · Historical Gameplay-Pose-/Collision-Overlay im Character/Diagnostics Workspace](#stu-ffeb98e5) · [STU · SRV-P09c · Server Inspector und Local Host Launcher in Diagnostics integrieren](SRV.md#stu-56530bf8) · [STU · GPL-P10d · Interaction- und Scenario-Authoring in World/Diagnostics integrieren](GPL.md#stu-63211079) · [STU · STU-P09b · Gemeinsamen Laboratory Fixture Runner und Trace-Navigation integrieren](STU.md#stu-a2d46810) · [NEM · STU-P09c · Mehrprozess-Playtest mit isolierten Profiles und echten Match-Identitäten bereitstellen](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/STU.md#nem-9e4fa61b)

**Bestand / Quellcode:** DiagnosticsWorkspace.cpp hat vorhandene native Diagnostics; kein nachgewiesener Network Inspector.

**Technische Umsetzung:** In bestehendem Diagnostics Workspace Connection/packet/command/snapshot/ACK/age/replay/quality inspector und CSV/JSON Trace Viewer, echte Telemetry statt Mock. Bestehendes MOV Lab und PHY Debug Draw konsumieren.

**Abnahme:**

- [ ] Echte Live-/Recorded-Daten mit session epoch <!-- 137e529c-1fd1-5c44-8818-246d2327fea3 -->
- [ ] Filter je entity/message <!-- 79daec4f-2be8-5609-beed-aa21cdcdd057 -->
- [ ] Queue/RTT/loss und correction trace <!-- ea1d8e61-f0ff-5251-84db-4a9a5346cfd3 -->
- [ ] Keine unmaskierten secrets <!-- 979a455c-a040-58be-a32b-5c906207a30e -->
- [ ] Native UI/HiDPI und Headless Export getrennt <!-- 0b3154a2-02eb-513c-9af7-d9acd2fb96b2 -->

**Abhängigkeiten:** ENG · P0 | NET-00 · NET-P01 · Packet-/Command-/Snapshot-Trace und Network-Metriken etablieren; NEM · P0 | NET-11 · NET-P10a · Bestehenden UDP-Impairment-Relay für reproduzierbare Profile ausbauen; STU · P1 | MOV-10 · MOV-P10b · Movement Laboratory, Replay Timeline und Profile A/B in Diagnostics

Status: geplant; kein neuer Implementierungs-/Build-/Hardware-Nachweis. Quellcode-Audit 05./06.12.2026; Engine b1d639714f68d0d472e1cf8e9c56786522a390ef / Game 2abcee7e51987c221c7bb60c9b6f2874d54ce116. Consumer-Pin und Scope vor Umsetzung prüfen.

**SRV Consumer-Ergänzung · 06.12.2026:** SRV · Network Diagnostics mit Server Tick-, Health-, Resource- und Lifecycle-Timeline anhand gleicher Match/Tick IDs verknüpfen.

**CORE Consumer-Ergänzung · 06.12.2026:** NET Diagnostics an Core Trace IDs und bounded recorded export anbinden; Network timing/clock/ACK Semantik bleibt NET.

**STU-Integration · 07.12.2026:** Network Timeline nutzt Process/World/Match/Frame/Tick/Revision namespaces und kontinuierliche CORE Metrics; keine gemischten Editor/Game-Werte.
Gemeinsame STU-Aufgabe: STU · P1 · STU-10 · STU-P09a · Workspace-unabhängigen Diagnostics Capture und Source-Identität integrieren (native ID `fc29c453-9325-56dc-9186-fb07b9619899`). Bestehender Fach-Scope und Status bleiben erhalten.

**Weitere Teilschritte**

- [ ] SRV · Network Diagnostics mit Server Tick-, Health-, Resource- und Lifecycle-Timeline anhand gleicher Match/Tick IDs verknüpfen. <!-- 5ba9453d-ce6b-5b39-b6f2-1b04735c9183 -->
- [ ] NET Diagnostics an Core Trace IDs und bounded recorded export anbinden; Network timing/clock/ACK Semantik bleibt NET. <!-- 3b962d36-60fd-5cc1-8b48-1f068683cf47 -->
- [ ] Network Timeline nutzt Process/World/Match/Frame/Tick/Revision namespaces und kontinuierliche CORE Metrics; keine gemischten Editor/Game-Werte. <!-- 19135cbc-ad15-502c-92cf-96f522d8be0c -->

`7a762ebb-d3d0-5826-8a83-e7daa1cb2421` · `Novacore Studio` · `networking` · `NET-11` · `aaa-plan`
<!-- Nexus 5c5c32c4-978f-594f-bbfd-13c0d37305a2 | 2026-12-05T23:25:06.380Z | 2026-12-07T09:36:04.950Z -->

<a name="stu-ffeb98e5"></a>

## STU · P1 | NET-11 · Historical Gameplay-Pose-/Collision-Overlay im Character/Diagnostics Workspace

**Offen** · Priorität `mid` · Stufe 23 · [03 · NovaCore Studio · Roadmap & 10 Workspaces](../reference/Roadmap.md)

**Voraussetzungen**  [NEM · NET-P09 · Gameplay-Hitbox-Rig/Gameplay-Pose als Match-Consumer integrieren](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/NET.md#nem-62c563a0) · [NEM · Historische kinematische und kritische World-Collider im Match nutzen](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/NET.md#nem-cfe5a12a) · [STU · NET-P10b · Network Diagnostics und Command-/Baseline-Timeline in Studio](#stu-7a762ebb) · [STU · PHY-P10b · Physics Inspector, Collision Authoring und Debug Draw in vorhandene Views integrieren](PHY.md#stu-f1c84b48)

**Direkte Folgeaufgaben**  [NEM · NET-P10d · Match/WAN/Fairness- und Langzeit-Abnahme durchführen](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/NET.md#nem-ab36ad4a) · [STU · ANM-P10e · Gemeinsame Pose-, Skinning- und IK-Diagnostics im Character Workspace](ANM.md#stu-8a2346e1) · [STU · STU-P09b · Gemeinsamen Laboratory Fixture Runner und Trace-Navigation integrieren](STU.md#stu-a2d46810)

**Bestand / Quellcode:** PHY-10 Physics Inspector und MOV-10 Replay Timeline geplant; Hitbox Rig folgt AST/PHY.

**Technische Umsetzung:** Read-only history inspection mit previous/current/queried pose, tatsächlicher sample time, life, revision, valid/missing state. Keine separate Render-Collision-Engine; gemeinsame PHY Debug API.

**Abnahme:**

- [ ] Standing/crouch/traversal Samples <!-- 2bb46535-3022-59b3-ba69-3adc5bb7f953 -->
- [ ] History epoch und unavailable anzeigen <!-- 45f1ab83-5cd1-52a5-865c-13e5309c50aa -->
- [ ] Headless-vs-visual pose parity <!-- 8d78c913-8e0d-50a6-9ee6-2675ef34eead -->
- [ ] keine kosmetische Authority <!-- 34648878-0e39-5723-abbd-4e293f78041e -->
- [ ] Native Owner-Abnahme separat <!-- 295f1f01-9b71-5b46-a6a2-d87f80b36cfb -->

**Abhängigkeiten:** NEM · P1 | NET-10 · NET-P09 · Gameplay-Hitbox-Rig/Gameplay-Pose als Match-Consumer integrieren; NEM · P1 | NET-10 · Historische kinematische und kritische World-Collider im Match nutzen; STU · P1 | NET-11 · NET-P10b · Network Diagnostics und Command-/Baseline-Timeline in Studio; STU · P1 | PHY-10 · PHY-P10b · Physics Inspector, Collision Authoring und Debug Draw in vorhandene Views integrieren

Status: geplant; kein neuer Implementierungs-/Build-/Hardware-Nachweis. Quellcode-Audit 05./06.12.2026; Engine b1d639714f68d0d472e1cf8e9c56786522a390ef / Game 2abcee7e51987c221c7bb60c9b6f2874d54ce116. Consumer-Pin und Scope vor Umsetzung prüfen.

**ANM Consumer-Ergänzung · 06.12.2026:** ANM: Gameplay-vs-Presentation-Pose und joint mapping als Layer im bestehenden History/Collision Overlay darstellen, actual query time/shape revision und invalid/missing states.

**STU-Integration · 07.12.2026:** Historical pose/physics inspection über read-only shared trace/timeline; keine autoritativen State-Edits.
Gemeinsame STU-Aufgabe: STU · P1 · STU-10 · STU-P09b · Gemeinsamen Laboratory Fixture Runner und Trace-Navigation integrieren (native ID `a2d46810-22c7-5f40-8aeb-f2b4a96dc373`). Bestehender Fach-Scope und Status bleiben erhalten.

**Weitere Teilschritte**

- [ ] ANM: Gameplay-vs-Presentation-Pose und joint mapping als Layer im bestehenden History/Collision Overlay darstellen, actual query time/shape revision und invalid/missing states. <!-- 34c9dfb9-43e4-5878-b504-3a3bd84b1845 -->
- [ ] Historical pose/physics inspection über read-only shared trace/timeline; keine autoritativen State-Edits. <!-- 7330b943-7f29-5432-af3d-737b16f4a4ac -->

`ffeb98e5-6cf7-5894-9ec4-f4d43cdeb41e` · `Novacore Studio` · `networking` · `NET-11` · `aaa-plan`
<!-- Nexus 820428e1-0bc7-5f82-845b-84b714f6825d | 2026-12-05T23:25:06.380Z | 2026-12-07T09:36:04.950Z -->
