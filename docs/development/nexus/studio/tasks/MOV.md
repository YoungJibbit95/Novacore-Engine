# NovaCore Studio · Movement und Eingabe

[Gemeinsame Integration](../../README.md) · [NovaCore Engine](../../engine/README.md) · [Nemisis](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/README.md) · [NovaCore Studio](../README.md)

3 Aufgaben · [Reihenfolge](../../ORDER.md) · [NovaCore Engine](../../engine/tasks/MOV.md) · [Nemisis](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/MOV.md)

| Aufgabe | Nexus | Stufe | Direkte Voraussetzungen |
| --- | --- | ---: | ---: |
| [MOV-10 · MOV-P10a · Movement Inspector und Character Controller Profile Designer integrieren](#stu-8dd68d5a) | P1 · Offen | 16 | 5 |
| [MOV-10 · Input Mapping Editor, Deadzone-/Sensitivity-Preview und Context Diagnostics ergänzen](#stu-9d15007f) | P1 · Offen | 17 | 3 |
| [MOV-10 · MOV-P10b · Movement Laboratory, Replay Timeline und Profile A/B in Diagnostics](#stu-cbbad4f3) | P1 · Offen | 21 | 4 |

<a name="stu-8dd68d5a"></a>

## STU · P1 | MOV-10 · MOV-P10a · Movement Inspector und Character Controller Profile Designer integrieren

**Offen** · Priorität `mid` · Stufe 16 · [03 · NovaCore Studio · Roadmap & 10 Workspaces](../reference/Roadmap.md)

**Voraussetzungen**  [ENG · MOV-P07a · Versioniertes, validiertes Movement Profile Asset definieren](../../engine/tasks/MOV.md#eng-baf0d5d9) · [ENG · Generisches Movement Framework auf PHY Desired Motion / Resolved Collision aufbauen](../../engine/tasks/MOV.md#eng-d1d900a6) · [STU · PHY-P10b · Physics Inspector, Collision Authoring und Debug Draw in vorhandene Views integrieren](PHY.md#stu-f1c84b48) · [STU · Content Import Wizard und transaktionalen Reimport integrieren](AST.md#stu-c12af618) · [STU · STU-P03d · Typisierten Property Editor an CORE Reflection und Document Commands anbinden](STU.md#stu-4445964b)

**Direkte Folgeaufgaben**  [STU · Input Mapping Editor, Deadzone-/Sensitivity-Preview und Context Diagnostics ergänzen](#stu-9d15007f) · [STU · MOV-P10b · Movement Laboratory, Replay Timeline und Profile A/B in Diagnostics](#stu-cbbad4f3) · [STU · GPL-P10a · Character Archetype und Attribute/Effect Inspector integrieren](GPL.md#stu-a0a94a52) · [STU · GPL-P10b · Ability Designer mit Conditions, Timing und Action Diagnostics integrieren](GPL.md#stu-ca8f764d) · [STU · STU-P06a · Character-Archetype-Assembly als gemeinsames Document und Editor Workflow integrieren](STU.md#stu-4395fa67)

Bestand / Quellcode: tools/world_editor/workspaces/character/CharacterWorkspace.cpp, WorkspaceTabs.cpp (World/Character/Animation/Content/Diagnostics), Character Preview/Skeleton/Grip vorhanden; Movement Designer nicht nachgewiesen.

Technische Umsetzung: In bestehendem Character Workspace Profile auswählen/editieren: Ground/Air/Jump/Stance/Slide/Dash/Wallrun/Mantle, Surface/Physics-Links; typed Komponenten statt sofort universal graph. Live validation, atomic commit/undo/reload, read-only match profiles. Capsule und preview nutzen Engine Motor; keine eigene Studio-Simulation.

Abnahme:

- [ ] Profile editor, create/edit/undo/redo/save/reopen, validation and error display <!-- 63cdfc77-79fb-5185-9ebc-cad4785d7646 -->
- [ ] Walk/Sprint/Acceleration, separate braking, jump h/apex, ability curves sichtbar <!-- aa56cb2b-b33d-588c-92f4-fcc5f0c7e425 -->
- [ ] PHY Inspector und AST Registry/Hot Reload wiederverwenden <!-- c6af19df-5d43-54fa-b361-3051dcceb467 -->
- [ ] Echte Engine-Simulation und Nemisis consumer roundtrip <!-- 6c7842c8-7ef0-5894-854a-14ec52e83c8e -->
- [ ] Native Owner/HiDPI und CPU contracts getrennt abnehmen <!-- 20d869cd-c04a-5115-b0c3-d2f43d0b7266 -->

Abhängigkeiten: MOV-09 · MOV-P07a · Versioniertes, validiertes Movement Profile Asset definieren; MOV-02 · Generisches Movement Framework auf PHY Desired Motion / Resolved Collision aufbauen; PHY-10 · PHY-P10b · Physics Inspector, Collision Authoring und Debug Draw in vorhandene Views integrieren; AST-09 · Content Import Wizard und transaktionalen Reimport integrieren

Status: geplant; kein neuer Implementierungs-/Build-/Hardware-Nachweis. Audit-Basis Engine b1d639714f68d0d472e1cf8e9c56786522a390ef / Nemisis 2abcee7e51987c221c7bb60c9b6f2874d54ce116 (05.12.2026).

**STU-Integration · 07.12.2026:** Character Controller Profile Designer nutzt gemeinsames Character Document und required/exclusive component constraints; echte MOV Motor-/Replay-Parität.
Gemeinsame STU-Aufgabe: STU · P1 · STU-07 · STU-P06a · Character-Archetype-Assembly als gemeinsames Document und Editor Workflow integrieren (native ID `4395fa67-c77a-5881-bc93-edda9459e7d4`). Bestehender Fach-Scope und Status bleiben erhalten.
Zusätzliche gemeinsame native Voraussetzung(en): STU · P1 · STU-03 · STU-P03d · Typisierten Property Editor an CORE Reflection und Document Commands anbinden.

**Weitere Teilschritte**

- [ ] Character Controller Profile Designer nutzt gemeinsames Character Document und required/exclusive component constraints; echte MOV Motor-/Replay-Parität. <!-- 5f3a2ff5-f1c2-5366-969d-1f83e9dbeb0d -->

`8dd68d5a-ca7f-5821-ad34-1fefd1432587` · `Novacore Studio` · `movement` · `motor` · `MOV-10` · `aaa-plan`
<!-- Nexus 1ffad870-a7d2-5702-ba94-dd16516db0f8 | 2026-12-05T18:16:44.732Z | 2026-12-07T09:36:04.950Z -->

<a name="stu-9d15007f"></a>

## STU · P1 | MOV-10 · Input Mapping Editor, Deadzone-/Sensitivity-Preview und Context Diagnostics ergänzen

**Offen** · Priorität `mid` · Stufe 17 · [03 · NovaCore Studio · Roadmap & 10 Workspaces](../reference/Roadmap.md)

**Voraussetzungen**  [ENG · Versionierte Input Action Assets, Modifier, Trigger und Context Stack entwickeln](../../engine/tasks/MOV.md#eng-24f98d81) · [ENG · Radiale Deadzones, Response Curves und tickrate-unabhängigen Stick Look einführen](../../engine/tasks/MOV.md#eng-b6ebd5dd) · [STU · MOV-P10a · Movement Inspector und Character Controller Profile Designer integrieren](#stu-8dd68d5a)

**Direkte Folgeaufgaben**  [NEM · Movement Production Acceptance mit Input-, Camera-, Match- und Owner-Gates abnehmen](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/MOV.md#nem-9c8f3d71) · [STU · STU-P06a · Character-Archetype-Assembly als gemeinsames Document und Editor Workflow integrieren](STU.md#stu-4395fa67)

Bestand / Quellcode: Bestehende native Character/Diagnostics/Content Views; Input Action Assets sind MOV-07-Aufgabe, kein separates Binding-Format im Editor.

Technische Umsetzung: Typisierte Action Assets bearbeiten (bindings, contexts, conflict detection, triggers, curves); live device preview und cm/360 unter definierten assumptions, raw/processed stick graph, profile validation. Bindings exportieren/importieren; keine Hardwaredaten erfinden. Preview nutzt gleiche runtime modifiers.

Abnahme:

- [ ] Keyboard layout/scancode/logical binding und conflicts sichtbar <!-- 5c837f0c-1049-5f97-8efe-73b24fc17d8d -->
- [ ] Device instance/hotplug/raw→processed axis und deadzone graph <!-- eabdda69-d672-5769-af70-acb990f17180 -->
- [ ] Double tap / hold / toggle / context preview <!-- 70b7ba8f-642a-5bda-9bf1-ac2bc7d99ee7 -->
- [ ] Save/open/rebind defaults, input epoch und undo prüfen <!-- f268b5a8-0ef8-52e8-a6f9-4f3ed5afa653 -->
- [ ] Native Controller/HiDPI/Owner-Gate mit realem Gerät <!-- 08377424-1579-5067-ba6d-7f87cdbc4396 -->

Abhängigkeiten: MOV-07 · Versionierte Input Action Assets, Modifier, Trigger und Context Stack entwickeln; MOV-07 · Radiale Deadzones, Response Curves und tickrate-unabhängigen Stick Look einführen; MOV-10 · MOV-P10a · Movement Inspector und Character Controller Profile Designer integrieren

Status: geplant; kein neuer Implementierungs-/Build-/Hardware-Nachweis. Audit-Basis Engine b1d639714f68d0d472e1cf8e9c56786522a390ef / Nemisis 2abcee7e51987c221c7bb60c9b6f2874d54ce116 (05.12.2026).

**STU-Integration · 07.12.2026:** Input Binding Editor nutzt gemeinsame validierte Property Controls und Context/Gesture Ownership; keine parallele Binding-Registry.
Gemeinsame STU-Aufgabe: STU · P1 · STU-03 · STU-P03c · Studio Component Library und konsistente Design Tokens auf ImGui aufbauen (native ID `3e298029-9c1f-55b7-98f9-b74ac28c24e6`). Bestehender Fach-Scope und Status bleiben erhalten.

**Weitere Teilschritte**

- [ ] Input Binding Editor nutzt gemeinsame validierte Property Controls und Context/Gesture Ownership; keine parallele Binding-Registry. <!-- 5f026c4e-6034-5f03-9298-ab50f5bb08ae -->

`9d15007f-e234-574c-9cb6-9e7bc88aa151` · `Novacore Studio` · `movement` · `motor` · `MOV-10` · `aaa-plan`
<!-- Nexus cc997b13-0e57-570a-bc76-52285dc5b7f3 | 2026-12-05T18:16:44.732Z | 2026-12-07T09:36:04.950Z -->

<a name="stu-cbbad4f3"></a>

## STU · P1 | MOV-10 · MOV-P10b · Movement Laboratory, Replay Timeline und Profile A/B in Diagnostics

**Offen** · Priorität `mid` · Stufe 21 · [03 · NovaCore Studio · Roadmap & 10 Workspaces](../reference/Roadmap.md)

**Voraussetzungen**  [STU · MOV-P10a · Movement Inspector und Character Controller Profile Designer integrieren](#stu-8dd68d5a) · [NEM · MOV-P01 · Movement-/Input-/Camera-Baseline mit echten Tick-Traces erfassen](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/MOV.md#nem-82340e6a) · [ENG · Movement Events, Presentation Dedup und Animation-/Audio-Vertrag definieren](../../engine/tasks/MOV.md#eng-fc60e4e4) · [STU · Renderer-Diagnostik und Authoring in bestehende Studio-Views integrieren](RND.md#stu-e064ae8e)

**Direkte Folgeaufgaben**  [NEM · Movement Production Acceptance mit Input-, Camera-, Match- und Owner-Gates abnehmen](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/MOV.md#nem-9c8f3d71) · [STU · NET-P10b · Network Diagnostics und Command-/Baseline-Timeline in Studio](NET.md#stu-7a762ebb) · [STU · SRV-P09c · Server Inspector und Local Host Launcher in Diagnostics integrieren](SRV.md#stu-56530bf8) · [STU · ANM-P10e · Gemeinsame Pose-, Skinning- und IK-Diagnostics im Character Workspace](ANM.md#stu-8a2346e1) · [NEM · GPL-P08e · Dev Range Session als eigenständigen Gameplay Scenario Consumer organisieren](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/GPL.md#nem-04cbacf6) · [STU · GPL-P10b · Ability Designer mit Conditions, Timing und Action Diagnostics integrieren](GPL.md#stu-ca8f764d) · [STU · GPL-P10d · Interaction- und Scenario-Authoring in World/Diagnostics integrieren](GPL.md#stu-63211079) · [NEM · WLD-P09e · Authored Gameplay Entities im Training und Match tatsächlich konsumieren](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/WLD.md#nem-0304167f) · [STU · STU-P09b · Gemeinsamen Laboratory Fixture Runner und Trace-Navigation integrieren](STU.md#stu-a2d46810)

Bestand / Quellcode: DiagnosticsWorkspace.cpp zeigt bisher Render-/Resources-/Project-Daten; existing Movement-Lab ist Game-Task und PHY Debug Draw vorhanden.

Technische Umsetzung: Gemeinsame headless fixtures und Dev Range routes konsumieren: trajectory/capsule/contact overlay, speed graph, input age, requested/pre/post velocity, support/ability reason, tick-step/pause/replay, profile A/B. Graph-Compiler nur Research nach typisierten Operationen. Keine Mockmetriken im Live Inspector.

Abnahme:

- [ ] Echte Movement Trace-Daten, Tick/Revision/Profile hash und first divergence sichtbar <!-- 23b83ee8-60c4-5eaf-8867-d20a72f9dce6 -->
- [ ] Acceleration, jump, slide, wallrun, traversal lab aus gemeinsamen fixtures <!-- 6608ed9d-afd9-5255-aac5-c20c0ceb3df5 -->
- [ ] Play/pause/single tick und A/B replay mit gleichen inputs <!-- 4745734b-4280-542f-8621-6c64da10a899 -->
- [ ] RND/PHY debug draw und vorhandenen Diagnostics Workspace nutzen <!-- ecda04c0-0b2e-57a8-ab74-588bd6134696 -->
- [ ] Studio→Nemisis→Server consumer trace parity + native usability review <!-- 35de1e95-9e55-544a-abcc-9b49583ad36f -->

Abhängigkeiten: MOV-10 · MOV-P10a · Movement Inspector und Character Controller Profile Designer integrieren; MOV-00 · MOV-P01 · Movement-/Input-/Camera-Baseline mit echten Tick-Traces erfassen; MOV-09 · Movement Events, Presentation Dedup und Animation-/Audio-Vertrag definieren; RND-08 · Renderer-Diagnostik und Authoring in bestehende Studio-Views integrieren

Status: geplant; kein neuer Implementierungs-/Build-/Hardware-Nachweis. Audit-Basis Engine b1d639714f68d0d472e1cf8e9c56786522a390ef / Nemisis 2abcee7e51987c221c7bb60c9b6f2874d54ce116 (05.12.2026).

NET-Integration (06.12.2026): NET-11: Bestehende Replay Timeline und Diagnostics als Consumer für Network Trace nutzen.

**CORE Consumer-Ergänzung · 06.12.2026:** Movement Lab Trace mit CORE clock/tick/world/job revision verbinden; fachliche replay/trajectory diagnostics bleiben MOV.

World Deep Dive 06.12.2026 · Ergänzung (WLD, offen):
Reproduzierbares World-Fixture + Movement Profile + initial player state + inputs + invariants im vorhandenen Movement Lab speichern und abnehmen.

**STU-Integration · 07.12.2026:** Movement Laboratory an gemeinsamen Fixture/Trace Runner, actual motor/profile revisions und first divergence; nicht eigene Preview-Simulation.
Gemeinsame STU-Aufgabe: STU · P1 · STU-10 · STU-P09b · Gemeinsamen Laboratory Fixture Runner und Trace-Navigation integrieren (native ID `a2d46810-22c7-5f40-8aeb-f2b4a96dc373`). Bestehender Fach-Scope und Status bleiben erhalten.

**Weitere Teilschritte**

- [ ] NET: Session-/Tick-/Command-/Query-Zuordnung beim Replay sichtbar machen <!-- ece7216e-4827-5d54-8d86-d6667e5bf461 -->
- [ ] Movement Lab Trace mit CORE clock/tick/world/job revision verbinden; fachliche replay/trajectory diagnostics bleiben MOV. <!-- 796b0388-a6d3-570d-8666-37d6b5880f42 -->
- [ ] Reproduzierbares World-Fixture + Movement Profile + initial player state + inputs + invariants im vorhandenen Movement Lab speichern und abnehmen. <!-- ad8c3293-b97d-58dc-b57c-bb9f43cdca09 -->
- [ ] Movement Laboratory an gemeinsamen Fixture/Trace Runner, actual motor/profile revisions und first divergence; nicht eigene Preview-Simulation. <!-- ba089622-2735-50bb-9ceb-36b5e79af81b -->

`cbbad4f3-dbfb-510e-836f-6cf487e87657` · `Novacore Studio` · `movement` · `motor` · `MOV-10` · `aaa-plan`
<!-- Nexus 55ba280e-85e4-5f40-bbb6-459bd97882fc | 2026-12-05T18:16:44.732Z | 2026-12-07T09:36:04.950Z -->
