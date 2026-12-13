# NovaCore Studio · Gameplay-Framework

[Gemeinsame Integration](../../README.md) · [NovaCore Engine](../../engine/README.md) · [Nemisis](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/README.md) · [NovaCore Studio](../README.md)

5 Aufgaben · [Reihenfolge](../../ORDER.md) · [NovaCore Engine](../../engine/tasks/GPL.md) · [Nemisis](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/GPL.md)

| Aufgabe | Nexus | Stufe | Direkte Voraussetzungen |
| --- | --- | ---: | ---: |
| [GPL-10 · GPL-P10a · Character Archetype und Attribute/Effect Inspector integrieren](#stu-a0a94a52) | P1 · Offen | 24 | 7 |
| [GPL-10 · GPL-P10b · Ability Designer mit Conditions, Timing und Action Diagnostics integrieren](#stu-ca8f764d) | P1 · Offen | 25 | 6 |
| [GPL-10 · GPL-P10c · Inventory- und Equipment-Kompatibilitäts-Inspector entwickeln](#stu-470800c5) | P1 · Offen | 28 | 5 |
| [GPL-10 · GPL-P10d · Interaction- und Scenario-Authoring in World/Diagnostics integrieren](#stu-63211079) | P1 · Offen | 28 | 6 |
| [GPL-12 · GPL-P10f · Studio-to-Game-to-Server Gameplay Roundtrip abnehmen](#stu-500f11ea) | P1 · Offen | 29 | 7 |

<a name="stu-a0a94a52"></a>

## STU · P1 | GPL-10 · GPL-P10a · Character Archetype und Attribute/Effect Inspector integrieren

**Offen** · Priorität `mid` · Stufe 24 · [03 · NovaCore Studio · Roadmap & 10 Workspaces](../reference/Roadmap.md)

**Voraussetzungen**  [ENG · GPL-P02d · Typisierte Gameplay Definition Schemas und AST-Handles definieren](../../engine/tasks/GPL.md#eng-edcdf338) · [ENG · GPL-P03c · Character-Archetype, Possession und Life-Generation-Vertrag schneiden](../../engine/tasks/GPL.md#eng-8652600d) · [ENG · GPL-P05b · Attribute Set und deterministische Modifier-Aggregation entwickeln](../../engine/tasks/GPL.md#eng-03908cbf) · [ENG · GPL-P05c · Bounded Gameplay Effects, Lifetime und Stacking implementieren](../../engine/tasks/GPL.md#eng-b4d49799) · [STU · Asset Inspector, Dependency Viewer und Thumbnail-Cache ausbauen](AST.md#stu-7e7de28b) · [STU · MOV-P10a · Movement Inspector und Character Controller Profile Designer integrieren](MOV.md#stu-8dd68d5a) · [STU · ANM-P10a · Character Rig Designer mit semantischen Joints und Constraints erweitern](ANM.md#stu-b0b70845)

**Direkte Folgeaufgaben**  [STU · GPL-P10f · Studio-to-Game-to-Server Gameplay Roundtrip abnehmen](#stu-500f11ea) · [STU · STU-P06a · Character-Archetype-Assembly als gemeinsames Document und Editor Workflow integrieren](STU.md#stu-4395fa67)

**Bestand / Quellcode:** Vorhandene World/Character/Content/Diagnostics Workspaces und Rig Designer sind Basis; kein GPL-Editor nachgewiesen.

**Technische Umsetzung:**

- [ ] Character Archetype mit vorhandenen Profile-/Asset-Referenzen editierbar machen. <!-- 281e9235-b67e-52da-93e7-207d4b32436a -->
- [ ] Attribute Base/Current/Effective und Modifier Source/Stack/Expiry anzeigen. <!-- 00d3293f-fb2e-54da-b829-b7fadb76cf01 -->
- [ ] Schema Validation, Fehlerpfad, Candidate Preview und Revision-Swap anbieten. <!-- ae6f6513-f648-54b9-8536-269290d7e50b -->
- [ ] Undo/Redo, Save/Reopen und failed validation testen. <!-- 106f4ced-a43d-599f-853d-76abb04bef4a -->
- [ ] Dieselbe rendererfreie Runtime im Preview und Game verwenden. <!-- f9df4a32-649e-59a5-88e0-e341ec545450 -->

**Abnahme:** GPL-T16/T17/T28; keine zweite Preview-Simulation.

**Abhängigkeiten:** ENG · P0 | GPL-02 · GPL-P02d · Typisierte Gameplay Definition Schemas und AST-Handles definieren; ENG · P0 | GPL-03 · GPL-P03c · Character-Archetype, Possession und Life-Generation-Vertrag schneiden; ENG · P1 | GPL-04 · GPL-P05b · Attribute Set und deterministische Modifier-Aggregation entwickeln; ENG · P1 | GPL-04 · GPL-P05c · Bounded Gameplay Effects, Lifetime und Stacking implementieren; STU · P1 | AST-09 · Asset Inspector, Dependency Viewer und Thumbnail-Cache ausbauen; STU · P1 | MOV-10 · MOV-P10a · Movement Inspector und Character Controller Profile Designer integrieren; STU · P1 | ANM-10 · ANM-P10a · Character Rig Designer mit semantischen Joints und Constraints erweitern

**Quellen (gepinnt):**
- [tools/world_editor/CMakeLists.txt](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/CMakeLists.txt)
- [game/include/nemisis/player/PlayerComponents.hpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/include/nemisis/player/PlayerComponents.hpp)

**Status:** geplant; keine Implementierung, neuer Test oder Hardware-/Owner-Abnahme. Audit 06.12.2026 · Novacore `b1d639714f68d0d472e1cf8e9c56786522a390ef` · Nemisis `2abcee7e51987c221c7bb60c9b6f2874d54ce116` · Game-Consumer-Pin `4957f2de14a10a8a49c74bc18d77e3904e5375bf` (aus bisherigen Pin-Prüfungen; Engine main ≠ Consumer).

**CORE Consumer-Ergänzung · 06.12.2026:** Character Archetype/Attributes/Effects verwenden Core Reflection Metadata, typed validation und zulässige authoring/preview commands; keine direkten Authority Writes.

**STU-Integration · 07.12.2026:** Archetype/Attributes/Effects über shared Character Document und CORE PropertySchema; Required/Exclusive Dependencies validieren.
Gemeinsame STU-Aufgabe: STU · P1 · STU-07 · STU-P06a · Character-Archetype-Assembly als gemeinsames Document und Editor Workflow integrieren (native ID `4395fa67-c77a-5881-bc93-edda9459e7d4`). Bestehender Fach-Scope und Status bleiben erhalten.

**Weitere Teilschritte**

- [ ] Character Archetype/Attributes/Effects verwenden Core Reflection Metadata, typed validation und zulässige authoring/preview commands; keine direkten Authority Writes. <!-- cfebab5d-1776-5a97-827c-e40949a4ead3 -->
- [ ] Archetype/Attributes/Effects über shared Character Document und CORE PropertySchema; Required/Exclusive Dependencies validieren. <!-- f74d9feb-ecf4-5c07-abb7-8d2f2d38721d -->

`a0a94a52-83fb-52cb-a5ca-a1106b73059b` · `Novacore Studio` · `gameplay-framework` · `GPL-10` · `aaa-plan`
<!-- Nexus 8723e9e0-e379-5ccd-8205-800b3475945f | 2026-12-06T10:18:02.646Z | 2026-12-07T09:36:04.950Z -->

<a name="stu-ca8f764d"></a>

## STU · P1 | GPL-10 · GPL-P10b · Ability Designer mit Conditions, Timing und Action Diagnostics integrieren

**Offen** · Priorität `mid` · Stufe 25 · [03 · NovaCore Studio · Roadmap & 10 Workspaces](../reference/Roadmap.md)

**Voraussetzungen**  [ENG · GPL-P06a · Allgemeinen Ability Lifecycle mit validierten Activation Results entwickeln](../../engine/tasks/GPL.md#eng-d645a23c) · [ENG · GPL-P06b · Deterministische Action Arbitration und Channel-Policies definieren](../../engine/tasks/GPL.md#eng-0f15489b) · [NEM · GPL-P06c · Bestehende Movement-Abilities schrittweise an gemeinsamen GPL-Lifecycle anbinden](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/GPL.md#nem-87322bb4) · [STU · MOV-P10a · Movement Inspector und Character Controller Profile Designer integrieren](MOV.md#stu-8dd68d5a) · [STU · MOV-P10b · Movement Laboratory, Replay Timeline und Profile A/B in Diagnostics](MOV.md#stu-cbbad4f3) · [STU · ANM-P10b · Persistente Pose Library, Clip Timeline und Sync-/Event-Marker authoren](ANM.md#stu-068e3554)

**Direkte Folgeaufgaben**  [ENG · GPL-P10e · Begrenzten typisierten Gameplay Graph Compiler als Pilot evaluieren](../../engine/tasks/GPL.md#eng-1350beb2) · [STU · GPL-P10f · Studio-to-Game-to-Server Gameplay Roundtrip abnehmen](#stu-500f11ea)

**Bestand / Quellcode:** MOV Controller Designer und ANM Timeline geplant; GPL Ability/Action-Verträge ergänzen sie.

**Technische Umsetzung:**

- [ ] Bestehende Character-/Diagnostics Views um Ability-Definition und Tags ergänzen. <!-- 13615312-a328-5f61-8b3a-a42aa882c750 -->
- [ ] Activation, Reject Reason, Cooldown, Charges und Cancellation anzeigen. <!-- 17ae29b6-7ccb-5f9f-a474-1f48bf757b23 -->
- [ ] MOV Operation referenzieren, nicht Motor neu implementieren. <!-- 778b5e39-c80c-5a7c-8059-bbb4cf59deb0 -->
- [ ] Action-/Event-Timeline mit ANM und NET verbinden; Preview mit deterministischem Tick. <!-- f473935e-7ae3-5035-aa72-ce637266eed6 -->
- [ ] Profile Save/Reload, invalid conditions und Replays prüfen. <!-- efc155df-77d7-54c8-b00e-ca2fe77e736c -->

**Abnahme:** GPL-T18/T19/T20/T28; tatsächlicher Consumer-Roundtrip.

**Abhängigkeiten:** ENG · P1 | GPL-05 · GPL-P06a · Allgemeinen Ability Lifecycle mit validierten Activation Results entwickeln; ENG · P1 | GPL-05 · GPL-P06b · Deterministische Action Arbitration und Channel-Policies definieren; NEM · P1 | GPL-05 · GPL-P06c · Bestehende Movement-Abilities schrittweise an gemeinsamen GPL-Lifecycle anbinden; STU · P1 | MOV-10 · MOV-P10a · Movement Inspector und Character Controller Profile Designer integrieren; STU · P1 | MOV-10 · MOV-P10b · Movement Laboratory, Replay Timeline und Profile A/B in Diagnostics; STU · P1 | ANM-10 · ANM-P10b · Persistente Pose Library, Clip Timeline und Sync-/Event-Marker authoren

**Quellen (gepinnt):**
- [tools/world_editor/CMakeLists.txt](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/CMakeLists.txt)
- [game/include/nemisis/movement/MovementTech.hpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/include/nemisis/movement/MovementTech.hpp)

**Status:** geplant; keine Implementierung, neuer Test oder Hardware-/Owner-Abnahme. Audit 06.12.2026 · Novacore `b1d639714f68d0d472e1cf8e9c56786522a390ef` · Nemisis `2abcee7e51987c221c7bb60c9b6f2874d54ce116` · Game-Consumer-Pin `4957f2de14a10a8a49c74bc18d77e3904e5375bf` (aus bisherigen Pin-Prüfungen; Engine main ≠ Consumer).

**STU-Integration · 07.12.2026:** Ability Designer nutzt gemeinsame GraphCanvas UI nur für freigegebene GPL Operations; actual request/condition/commit/reject Event-Trace.
Gemeinsame STU-Aufgabe: STU · P1 · STU-08 · STU-P07a · Wiederverwendbaren typisierten Studio Graph Canvas entwickeln (native ID `c3d984be-f205-55da-bf45-ec1678ee6665`). Bestehender Fach-Scope und Status bleiben erhalten.

**Weitere Teilschritte**

- [ ] Ability Designer nutzt gemeinsame GraphCanvas UI nur für freigegebene GPL Operations; actual request/condition/commit/reject Event-Trace. <!-- 8ad1d19e-7723-541f-b260-2b40b20534f6 -->

`ca8f764d-dd53-5cec-b213-69166de1ea30` · `Novacore Studio` · `gameplay-framework` · `GPL-10` · `aaa-plan`
<!-- Nexus d75db387-2943-51f8-a38d-1fe5d81de8b8 | 2026-12-06T10:18:02.646Z | 2026-12-07T09:36:04.950Z -->

<a name="stu-470800c5"></a>

## STU · P1 | GPL-10 · GPL-P10c · Inventory- und Equipment-Kompatibilitäts-Inspector entwickeln

**Offen** · Priorität `mid` · Stufe 28 · [03 · NovaCore Studio · Roadmap & 10 Workspaces](../reference/Roadmap.md)

**Voraussetzungen**  [ENG · GPL-P07a · Slot-basiertes Inventory und atomare Transfers entwickeln](../../engine/tasks/GPL.md#eng-742dcdfb) · [ENG · GPL-P07b · Attachment Compatibility und revisionsbasierte Effective Definition kompilieren](../../engine/tasks/GPL.md#eng-194c07da) · [NEM · GPL-P07d · Gemeinsame Equipment View Models für Menü, HUD und Presentation bereitstellen](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/GPL.md#nem-a793ab41) · [ENG · ANM-P07a · GripProfile zu versioniertem Attachment-/Constraint-Asset erweitern](../../engine/tasks/ANM.md#eng-7f64a097) · [STU · ANM-P10a · Character Rig Designer mit semantischen Joints und Constraints erweitern](ANM.md#stu-b0b70845)

**Direkte Folgeaufgaben**  [STU · GPL-P10f · Studio-to-Game-to-Server Gameplay Roundtrip abnehmen](#stu-500f11ea) · [STU · STU-P06a · Character-Archetype-Assembly als gemeinsames Document und Editor Workflow integrieren](STU.md#stu-4395fa67)

**Bestand / Quellcode:** Vorhandene Grip-/Rig-Authoring-Planung; Gameplay Attachment-Validation und Effective Definitions fehlen als Studio-Consumer.

**Technische Umsetzung:**

- [ ] Slot-/Instance-/Owner-Ansicht und erlaubte Definitionen darstellen. <!-- 1ce081ef-0501-5dee-a112-b57174019770 -->
- [ ] Compatibility Reasons und Effective Definition Revision aus Runtime zeigen. <!-- 722ce875-3ce1-5168-9507-784185c321ba -->
- [ ] Configured/Effective/Simulated-Metriken unterscheiden; keine unvalidierten Werte committen. <!-- bc52d617-61f8-5210-9091-dc6cf6dc6b48 -->
- [ ] ANM Grip-/Socket-Profile referenzieren, keine zweite Pose-Authoring-Pipeline. <!-- bdd13747-6507-591e-b573-8608acbea9d8 -->
- [ ] Save/Undo, invalid attachment, Item transfer und Game Consumer prüfen. <!-- 7dc7c270-75d0-5734-b4ed-c8f3567f6435 -->

**Abnahme:** GPL-T06/T07/T08/T09/T28; kompatible Daten werden real konsumiert.

**Abhängigkeiten:** ENG · P1 | GPL-06 · GPL-P07a · Slot-basiertes Inventory und atomare Transfers entwickeln; ENG · P1 | GPL-06 · GPL-P07b · Attachment Compatibility und revisionsbasierte Effective Definition kompilieren; NEM · P1 | GPL-06 · GPL-P07d · Gemeinsame Equipment View Models für Menü, HUD und Presentation bereitstellen; ENG · P1 | ANM-07 · ANM-P07a · GripProfile zu versioniertem Attachment-/Constraint-Asset erweitern; STU · P1 | ANM-10 · ANM-P10a · Character Rig Designer mit semantischen Joints und Constraints erweitern

**Quellen (gepinnt):**
- [tools/world_editor/CMakeLists.txt](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/CMakeLists.txt)
- [game/include/nemisis/weapons/WeaponAttachments.hpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/include/nemisis/weapons/WeaponAttachments.hpp)

**Status:** geplant; keine Implementierung, neuer Test oder Hardware-/Owner-Abnahme. Audit 06.12.2026 · Novacore `b1d639714f68d0d472e1cf8e9c56786522a390ef` · Nemisis `2abcee7e51987c221c7bb60c9b6f2874d54ce116` · Game-Consumer-Pin `4957f2de14a10a8a49c74bc18d77e3904e5375bf` (aus bisherigen Pin-Prüfungen; Engine main ≠ Consumer).

**STU-Integration · 07.12.2026:** Equipment/Inventory-Inspector verwendet typisierte shared property/asset picker und validation; keine freie Runtime Ownership-Mutation.
Gemeinsame STU-Aufgabe: STU · P1 · STU-03 · STU-P03d · Typisierten Property Editor an CORE Reflection und Document Commands anbinden (native ID `4445964b-e70a-535d-9736-9ff112d23610`). Bestehender Fach-Scope und Status bleiben erhalten.

**Weitere Teilschritte**

- [ ] Equipment/Inventory-Inspector verwendet typisierte shared property/asset picker und validation; keine freie Runtime Ownership-Mutation. <!-- 9188ed66-5fdc-5815-99c6-01f84684fa79 -->

`470800c5-b57b-5680-a06d-6caff72ce6c4` · `Novacore Studio` · `gameplay-framework` · `GPL-10` · `aaa-plan`
<!-- Nexus 2436c440-d78a-5454-9abd-4706a4c6446d | 2026-12-06T10:18:02.646Z | 2026-12-07T09:36:04.950Z -->

<a name="stu-63211079"></a>

## STU · P1 | GPL-10 · GPL-P10d · Interaction- und Scenario-Authoring in World/Diagnostics integrieren

**Offen** · Priorität `mid` · Stufe 28 · [03 · NovaCore Studio · Roadmap & 10 Workspaces](../reference/Roadmap.md)

**Voraussetzungen**  [ENG · GPL-P07g · Gameplay Entity Factory und Prefab-Component-Vertrag vorbereiten](../../engine/tasks/GPL.md#eng-942bb6b5) · [NEM · GPL-P07f · Training Station und konsumierbare Item-Pickup als gemeinsame Consumer pilotieren](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/GPL.md#nem-67068320) · [NEM · GPL-P08e · Dev Range Session als eigenständigen Gameplay Scenario Consumer organisieren](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/GPL.md#nem-04cbacf6) · [STU · PHY-P10b · Physics Inspector, Collision Authoring und Debug Draw in vorhandene Views integrieren](PHY.md#stu-f1c84b48) · [STU · MOV-P10b · Movement Laboratory, Replay Timeline und Profile A/B in Diagnostics](MOV.md#stu-cbbad4f3) · [STU · NET-P10b · Network Diagnostics und Command-/Baseline-Timeline in Studio](NET.md#stu-7a762ebb)

**Direkte Folgeaufgaben**  [STU · GPL-P10f · Studio-to-Game-to-Server Gameplay Roundtrip abnehmen](#stu-500f11ea)

**Bestand / Quellcode:** Authored World akzeptiert aktuell nur spawn marker; vorhandenes Movement Lab und NET Diagnostics bleiben Basis.

**Technische Umsetzung:**

- [ ] Archetype/Interaction Reference im World Inspector editieren. <!-- 53809363-333a-56fa-9d8c-396da10c1f44 -->
- [ ] Query-/Trigger Preview aus vorhandener PHY Diagnostics zeigen. <!-- 89d84a49-4e34-5958-9221-b012c8837108 -->
- [ ] Training Scenario mit initial state, rules und reset konfigurieren. <!-- ba178bc0-631d-582d-9a57-e318f951c880 -->
- [ ] Event Timeline, deterministic replay und rejected transaction anzeigen. <!-- c9f30813-19a6-5aab-9854-9f9685f5ab20 -->
- [ ] World Save/Reopen, Cook und Game/Server Roundtrip durchführen. <!-- 03155c42-017e-5e9a-9b0e-6aca1b4a16e5 -->

**Abnahme:** GPL-T21/T22/T23/T28; keine ungestützten Marker als spielbar ausgeben.

**Abhängigkeiten:** ENG · P1 | GPL-07 · GPL-P07g · Gameplay Entity Factory und Prefab-Component-Vertrag vorbereiten; NEM · P1 | GPL-07 · GPL-P07f · Training Station und konsumierbare Item-Pickup als gemeinsame Consumer pilotieren; NEM · P1 | GPL-08 · GPL-P08e · Dev Range Session als eigenständigen Gameplay Scenario Consumer organisieren; STU · P1 | PHY-10 · PHY-P10b · Physics Inspector, Collision Authoring und Debug Draw in vorhandene Views integrieren; STU · P1 | MOV-10 · MOV-P10b · Movement Laboratory, Replay Timeline und Profile A/B in Diagnostics; STU · P1 | NET-11 · NET-P10b · Network Diagnostics und Command-/Baseline-Timeline in Studio

**Quellen (gepinnt):**
- [tools/world_editor/CMakeLists.txt](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/CMakeLists.txt)
- [game/src/world/AuthoredWorld.cpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/world/AuthoredWorld.cpp)
- [game/src/dev/DevRangeSession.cpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/dev/DevRangeSession.cpp)

**Status:** geplant; keine Implementierung, neuer Test oder Hardware-/Owner-Abnahme. Audit 06.12.2026 · Novacore `b1d639714f68d0d472e1cf8e9c56786522a390ef` · Nemisis `2abcee7e51987c221c7bb60c9b6f2874d54ce116` · Game-Consumer-Pin `4957f2de14a10a8a49c74bc18d77e3904e5375bf` (aus bisherigen Pin-Prüfungen; Engine main ≠ Consumer).

World Deep Dive 06.12.2026 · Ergänzung (WLD, offen):
World marker/interaction/scenario authoring an shared prefab and actual gameplay consumer, not editor-only state.

**STU-Integration · 07.12.2026:** Interaction/Scenario Authoring als WLD typed markers + GPL Definitions; gemeinsame World Document Commands, actual playtest admission.
Gemeinsame STU-Aufgabe: STU · P1 · STU-06 · STU-P05a · Gemeinsamen World-/Content-Authoring-Workflow als integrierten Slice abnehmen (native ID `927c54c5-1aa8-52dc-a8d8-b4da116d419f`). Bestehender Fach-Scope und Status bleiben erhalten.

**Weitere Teilschritte**

- [ ] World marker/interaction/scenario authoring an shared prefab and actual gameplay consumer, not editor-only state. <!-- 944ef1cc-dc7c-531e-b190-11410968cfd6 -->
- [ ] Interaction/Scenario Authoring als WLD typed markers + GPL Definitions; gemeinsame World Document Commands, actual playtest admission. <!-- 4adbd76d-2148-55e8-873f-c02a90211824 -->

`63211079-8ccf-5e82-85d2-1c86653da0f3` · `Novacore Studio` · `gameplay-framework` · `GPL-10` · `aaa-plan`
<!-- Nexus 707b435a-1df9-5dca-8b62-656af0d09a31 | 2026-12-06T10:18:02.646Z | 2026-12-07T09:36:04.950Z -->

<a name="stu-500f11ea"></a>

## STU · P1 | GPL-12 · GPL-P10f · Studio-to-Game-to-Server Gameplay Roundtrip abnehmen

**Offen** · Priorität `mid` · Stufe 29 · [03 · NovaCore Studio · Roadmap & 10 Workspaces](../reference/Roadmap.md)

**Voraussetzungen**  [STU · GPL-P10a · Character Archetype und Attribute/Effect Inspector integrieren](#stu-a0a94a52) · [STU · GPL-P10b · Ability Designer mit Conditions, Timing und Action Diagnostics integrieren](#stu-ca8f764d) · [STU · GPL-P10c · Inventory- und Equipment-Kompatibilitäts-Inspector entwickeln](#stu-470800c5) · [STU · GPL-P10d · Interaction- und Scenario-Authoring in World/Diagnostics integrieren](#stu-63211079) · [ENG · GPL-P01d · Gameplay Framework Contract und Headless SDK Acceptance abnehmen](../../engine/tasks/GPL.md#eng-16ac0c02) · [STU · Native Owner-/HiDPI-Abnahme durchführen](BASE.md#stu-01348655) · [STU · ANM-P10h · Studio-to-Game Rig-/Animation-Authoring-Acceptance durchführen](ANM.md#stu-e47c85dd)

**Direkte Folgeaufgaben**  [STU · STU-P10e · Gemeinsame Studio Production Acceptance über tatsächliche Workflows durchführen](STU.md#stu-6b57d20b)

**Bestand / Quellcode:** Native Studio Roundtrip war separat fehlgeschlagen; vorhandene Character-/World-/Grip-Authoring- und Owner-Gates bleiben offen.

**Technische Umsetzung:**

- [ ] Archetype, bestehende Ability, Item und Interaction konfigurieren und Preview testen. <!-- b2b999f1-e3f7-521f-866f-88cb9d08043b -->
- [ ] Save/Reopen, Undo/Redo, invalid candidate, cook und Revision-Mismatch prüfen. <!-- 47c68eaa-a660-5a5e-9363-1a53fcdcea49 -->
- [ ] Dieselben validierten Definitionen in Nemisis und Dedicated Host konsumieren. <!-- 3f2f4402-d986-5937-b0f6-27ef890766bc -->
- [ ] Native HiDPI/Focus/Viewport/Inspector und Consumer-Pin separat abnehmen. <!-- 060524a3-457f-5b6d-9d63-e7c7df45f735 -->
- [ ] Vollständigen Authoring-Trace und Owner-Nachweis dokumentieren. <!-- a892dfa5-8260-546e-bcb1-b1e091cf7879 -->

**Abnahme:** GPL-T28; keine Behauptung eines bestandenen nativen Tests ohne Ausführung.

**Abhängigkeiten:** STU · P1 | GPL-10 · GPL-P10a · Character Archetype und Attribute/Effect Inspector integrieren; STU · P1 | GPL-10 · GPL-P10b · Ability Designer mit Conditions, Timing und Action Diagnostics integrieren; STU · P1 | GPL-10 · GPL-P10c · Inventory- und Equipment-Kompatibilitäts-Inspector entwickeln; STU · P1 | GPL-10 · GPL-P10d · Interaction- und Scenario-Authoring in World/Diagnostics integrieren; ENG · P0 | GPL-12 · GPL-P01d · Gameplay Framework Contract und Headless SDK Acceptance abnehmen; STU · P0 | Native Owner-/HiDPI-Abnahme durchführen; STU · P1 | ANM-12 · ANM-P10h · Studio-to-Game Rig-/Animation-Authoring-Acceptance durchführen

**Quellen (gepinnt):**
- [tools/world_editor/CMakeLists.txt](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/CMakeLists.txt)
- [game/src/world/AuthoredWorld.cpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/world/AuthoredWorld.cpp)
- [docs/recovery/ROADMAP.md](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/docs/recovery/ROADMAP.md)

**Status:** geplant; keine Implementierung, neuer Test oder Hardware-/Owner-Abnahme. Audit 06.12.2026 · Novacore `b1d639714f68d0d472e1cf8e9c56786522a390ef` · Nemisis `2abcee7e51987c221c7bb60c9b6f2874d54ce116` · Game-Consumer-Pin `4957f2de14a10a8a49c74bc18d77e3904e5375bf` (aus bisherigen Pin-Prüfungen; Engine main ≠ Consumer).

**CORE Consumer-Ergänzung · 06.12.2026:** Core schema/EntityBuilder/preview isolation im Studio-to-Game-to-Server Roundtrip nachweisen; separate native Owner-Abnahme bleibt erforderlich.

**STU-Integration · 07.12.2026:** GPL Studio-to-Game-to-Server Gate bleibt kanonisch; gemeinsamer Document/Playtest/Manifest-Vertrag und tatsächliche Consumer-Evidenz in STU-G05/06.
Gemeinsame STU-Aufgabe: STU · P0 · STU-12 · STU-P10e · Gemeinsame Studio Production Acceptance über tatsächliche Workflows durchführen (native ID `6b57d20b-0df5-52d0-b37f-bd20da56d5a3`). Bestehender Fach-Scope und Status bleiben erhalten.

**Weitere Teilschritte**

- [ ] Core schema/EntityBuilder/preview isolation im Studio-to-Game-to-Server Roundtrip nachweisen; separate native Owner-Abnahme bleibt erforderlich. <!-- f68a8b50-80f6-5cfd-b1eb-8c9f503ca56b -->
- [ ] GPL Studio-to-Game-to-Server Gate bleibt kanonisch; gemeinsamer Document/Playtest/Manifest-Vertrag und tatsächliche Consumer-Evidenz in STU-G05/06. <!-- 702fc427-6e9a-5e43-bc61-cc0c78f8d1bd -->

`500f11ea-6aaf-5be8-8f93-f168f0d9ef58` · `Novacore Studio` · `gameplay-framework` · `GPL-12` · `aaa-plan`
<!-- Nexus 08681e82-3ec4-5410-aff8-2d0a8400dd44 | 2026-12-06T10:18:02.646Z | 2026-12-07T09:36:04.950Z -->
