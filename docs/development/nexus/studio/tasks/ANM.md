# NovaCore Studio · Animation und Rigging

[Gemeinsame Integration](../../README.md) · [NovaCore Engine](../../engine/README.md) · [Nemisis](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/README.md) · [NovaCore Studio](../README.md)

5 Aufgaben · [Reihenfolge](../../ORDER.md) · [NovaCore Engine](../../engine/tasks/ANM.md) · [Nemisis](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/ANM.md)

| Aufgabe | Nexus | Stufe | Direkte Voraussetzungen |
| --- | --- | ---: | ---: |
| [ANM-10 · ANM-P10a · Character Rig Designer mit semantischen Joints und Constraints erweitern](#stu-b0b70845) | P1 · Offen | 15 | 5 |
| [ANM-10 · ANM-P10b · Persistente Pose Library, Clip Timeline und Sync-/Event-Marker authoren](#stu-068e3554) | P1 · Offen | 24 | 4 |
| [ANM-10 · ANM-P10d · Animation Graph, Blend Space und Retarget Preview in bestehenden Views integrieren](#stu-2dd18a4b) | P1 · Offen | 25 | 6 |
| [ANM-10 · ANM-P10e · Gemeinsame Pose-, Skinning- und IK-Diagnostics im Character Workspace](#stu-8a2346e1) | P1 · Offen | 24 | 5 |
| [ANM-12 · ANM-P10h · Studio-to-Game Rig-/Animation-Authoring-Acceptance durchführen](#stu-e47c85dd) | P1 · Offen | 26 | 5 |

<a name="stu-b0b70845"></a>

## STU · P1 | ANM-10 · ANM-P10a · Character Rig Designer mit semantischen Joints und Constraints erweitern

**Offen** · Priorität `mid` · Stufe 15 · [03 · NovaCore Studio · Roadmap & 10 Workspaces](../reference/Roadmap.md)

**Voraussetzungen**  [ENG · ANM-P03a · Versioniertes Skeleton-/RigDefinition-Schema und semantische IDs definieren](../../engine/tasks/ANM.md#eng-baeefb6c) · [ENG · ANM-P06a · Generischen Limb-/Aim-Constraint-Vertrag auf bestehender IK aufbauen](../../engine/tasks/ANM.md#eng-78637942) · [ENG · ANM-P07a · GripProfile zu versioniertem Attachment-/Constraint-Asset erweitern](../../engine/tasks/ANM.md#eng-7f64a097) · [STU · #128 Grip-Offsets am Kandidaten prüfen](BASE.md#stu-d356f998) · [STU · Content Import Wizard und transaktionalen Reimport integrieren](AST.md#stu-c12af618)

**Direkte Folgeaufgaben**  [STU · ANM-P10b · Persistente Pose Library, Clip Timeline und Sync-/Event-Marker authoren](#stu-068e3554) · [STU · ANM-P10d · Animation Graph, Blend Space und Retarget Preview in bestehenden Views integrieren](#stu-2dd18a4b) · [STU · ANM-P10e · Gemeinsame Pose-, Skinning- und IK-Diagnostics im Character Workspace](#stu-8a2346e1) · [STU · GPL-P10a · Character Archetype und Attribute/Effect Inspector integrieren](GPL.md#stu-a0a94a52) · [STU · GPL-P10c · Inventory- und Equipment-Kompatibilitäts-Inspector entwickeln](GPL.md#stu-470800c5) · [STU · STU-P06a · Character-Archetype-Assembly als gemeinsames Document und Editor Workflow integrieren](STU.md#stu-4395fa67) · [STU · STU-P06b · First-/Third-Person Preview-Perspektiven auf gemeinsamen Rig- und Camera-Vertrag anbinden](STU.md#stu-46c2d39c)

**Bestand / Quellcode:** Studio besitzt Character Preview, Hierarchy/Joint Search, temporäre Translation, sockets und grip editor; keine vollständige persistente Control Rig Runtime.

**Technische Umsetzung:**

- [ ] Vorhandene Character-/Animation-Tabs nutzen, keine neue Top-Level-Workspace-Shell. <!-- eac5e683-beb2-57c2-a370-cb7f8f6d9c9e -->
- [ ] Semantic Joint/Role, Limb Chain, Pole/Joint Limits, Palm-/Socket-Frames und residual overlay bearbeiten. <!-- 9d8feca5-e35c-5cc5-ba26-debc983bdc91 -->
- [ ] Rig validation und reference pose/skin weights anzeigen; keine zerstörerische Mutation des Source GLB. <!-- 4263c1b8-69e2-51f7-b6dc-ff0207c5adca -->
- [ ] Undo/Redo, revisioned save/revert, dirty-state Schutz und invalid/missing constraint diagnostics ergänzen. <!-- f070e1a3-2841-5127-8b05-2c44d2d15cdc -->
- [ ] Zwei reale Rig Profiles in Studio authoren und mit Game Runtime Roundtrip validieren. <!-- e802b5bc-eb54-5add-8a5e-8df5e97128b5 -->

**Abnahme:** ANM-T15/T17/T28; editierbare persistente RigDefinition mit gemeinsamem Consumer.

**Abhängigkeiten:** ENG · P0 · ANM-02 · Versioniertes Skeleton-/RigDefinition-Schema und semantische IDs definieren; ENG · P0 · ANM-06 · Generischen Limb-/Aim-Constraint-Vertrag auf bestehender IK aufbauen; ENG · P1 · ANM-07 · GripProfile zu versioniertem Attachment-/Constraint-Asset erweitern; STU · P0 | #128 Grip-Offsets am Kandidaten prüfen; STU · P1 | AST-09 · Content Import Wizard und transaktionalen Reimport integrieren

**Quellen (gepinnt):**
- [tools/world_editor/workspaces/character/CharacterPreview.cpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/workspaces/character/CharacterPreview.cpp)
- [tools/world_editor/workspaces/character/CharacterWorkspace.cpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/workspaces/character/CharacterWorkspace.cpp)
- [tools/world_editor/workspaces/character/CharacterGrip.cpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/workspaces/character/CharacterGrip.cpp)
- [tools/world_editor/workspaces/character/CharacterGripInspector.cpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/workspaces/character/CharacterGripInspector.cpp)
- [tools/world_editor/CMakeLists.txt](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/CMakeLists.txt)

**Status:** geplant; keine Implementierung, neuer Test oder Hardware-/Owner-Abnahme. Audit 06.12.2026; Engine b1d639714f68d0d472e1cf8e9c56786522a390ef / Game 2abcee7e51987c221c7bb60c9b6f2874d54ce116; Consumer-Pin 4957f2de14a10a8a49c74bc18d77e3904e5375bf separat prüfen.

**GPL-Consumer-Vertrag (06.12.2026, geplant):** Character Rig Designer referenziert GPL Character Archetype statt zweiter Character-Definition.

**STU-Integration · 07.12.2026:** Rig Designer verwendet gemeinsames Character/Rig Document, typisierte Constraint-Properties und Runtime Preview; keine zweite IK-Lösung.
Gemeinsame STU-Aufgabe: STU · P1 · STU-07 · STU-P06a · Character-Archetype-Assembly als gemeinsames Document und Editor Workflow integrieren (native ID `4395fa67-c77a-5881-bc93-edda9459e7d4`). Bestehender Fach-Scope und Status bleiben erhalten.

**Weitere Teilschritte**

- [ ] Character Rig Designer referenziert GPL Character Archetype statt zweiter Character-Definition. <!-- b51f2729-d209-50ec-ab09-c46157471a17 -->
- [ ] Rig Designer verwendet gemeinsames Character/Rig Document, typisierte Constraint-Properties und Runtime Preview; keine zweite IK-Lösung. <!-- f648d0fd-a4ed-51c0-b698-fc8e2da7b900 -->

`b0b70845-9301-5984-b050-925a923b8445` · `Novacore Studio` · `animation-rigging` · `ANM-10` · `aaa-plan`
<!-- Nexus 146a3c28-5d1b-5cf7-ac97-f915b9eb432a | 2026-12-06T07:47:03.744Z | 2026-12-07T09:36:04.950Z -->

<a name="stu-068e3554"></a>

## STU · P1 | ANM-10 · ANM-P10b · Persistente Pose Library, Clip Timeline und Sync-/Event-Marker authoren

**Offen** · Priorität `mid` · Stufe 24 · [03 · NovaCore Studio · Roadmap & 10 Workspaces](../reference/Roadmap.md)

**Voraussetzungen**  [ENG · ANM-P05b · Override/Additive Layers, Sync Groups und Joint Masks kompilieren](../../engine/tasks/ANM.md#eng-432dd483) · [NEM · ANM-P02b · Logische Character Animation und tatsächliche Clip-Zeit zusammenführen](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/ANM.md#nem-df47d112) · [STU · ANM-P10a · Character Rig Designer mit semantischen Joints und Constraints erweitern](#stu-b0b70845) · [STU · STU-P07b · Gemeinsame Timeline- und Track-Editor-Komponenten entwickeln](STU.md#stu-890f43f9)

**Direkte Folgeaufgaben**  [STU · ANM-P10d · Animation Graph, Blend Space und Retarget Preview in bestehenden Views integrieren](#stu-2dd18a4b) · [STU · GPL-P10b · Ability Designer mit Conditions, Timing und Action Diagnostics integrieren](GPL.md#stu-ca8f764d) · [STU · AUD-P10b · Sound Event Designer und Surface-/Action-Mapping authoren](AUD.md#stu-0c25fcd6)

**Bestand / Quellcode:** Timeline zeigt imported Tracks und scrubbt; WorkingPose temporär. Keyframe-/Marker-Authoring ist Ziel, kein vorhandenes vollständiges Feature.

**Technische Umsetzung:**

- [ ] Pose Edits nondestruktiv als versionierte Pose Library speichern, Local/Global spaces explizit wählen. <!-- 85e8708e-950a-5718-a912-487ba3dfa3b9 -->
- [ ] Timeline track editing, normalized marker/notify, interpolation preview und undo/redo hinzufügen. <!-- 24513f8e-c4d1-5746-b678-df281dde633f -->
- [ ] Authored und Gameplay-Events unterscheiden; event identity und invalid range sichtbar machen. <!-- 0f3206b4-bbd9-5d5a-b38a-e20ff09fedfb -->
- [ ] Clip/Mask/Action Profile export mit AST-Cook-Rezept und stable Joint IDs verbinden. <!-- 6a4926cc-d860-5e46-856c-c3d399550c23 -->
- [ ] Save/reopen/reimport, Cancel, invalid curves und Game playback gegen dieselbe Revision testen. <!-- c1836558-c19e-594f-9e75-49239ff7d79b -->

**Abnahme:** ANM-T05/T09/T11/T25/T28; persistenter Authoring-Roundtrip statt nur Preview-Edit.

**Abhängigkeiten:** ENG · P1 · ANM-04 · Override/Additive Layers, Sync Groups und Joint Masks kompilieren; NEM · P0 · ANM-04 · Logische Character Animation und tatsächliche Clip-Zeit zusammenführen; STU · P1 · ANM-10 · Character Rig Designer mit semantischen Joints und Constraints erweitern

**Quellen (gepinnt):**
- [tools/world_editor/workspaces/character/CharacterTimeline.cpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/workspaces/character/CharacterTimeline.cpp)
- [tools/world_editor/workspaces/character/CharacterPreview.cpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/workspaces/character/CharacterPreview.cpp)
- [engine/src/animation/AnimationClip.cpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/animation/AnimationClip.cpp)
- [game/src/player/PlayerAnimation.cpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/player/PlayerAnimation.cpp)

**Status:** geplant; keine Implementierung, neuer Test oder Hardware-/Owner-Abnahme. Audit 06.12.2026; Engine b1d639714f68d0d472e1cf8e9c56786522a390ef / Game 2abcee7e51987c221c7bb60c9b6f2874d54ce116; Consumer-Pin 4957f2de14a10a8a49c74bc18d77e3904e5375bf separat prüfen.

**AUD-Integration (06.12.2026; offen):** Audio Event Marker mit stabiler ID und Runtime-Consumer statt isoliertem Studio Playback authoren.
Kanonische Audio-Consumer: STU · P1 | AUD-11 · AUD-P10b · Sound Event Designer und Surface-/Action-Mapping authoren (Task 0c25fcd6-9c11-5230-845b-67a508e40ea8). Bestehende fachliche Ownership und Status unverändert; dies ist keine zusätzliche harte Voraussetzung für frühere Teilabnahmen.

**STU-Integration · 07.12.2026:** Persistente ANM Pose/Clip/Sync-Marker über gemeinsame TimelineCanvas und DocumentTransactions; imported data immutable, working pose transient.
Gemeinsame STU-Aufgabe: STU · P1 · STU-08 · STU-P07b · Gemeinsame Timeline- und Track-Editor-Komponenten entwickeln (native ID `890f43f9-dda4-59d8-9a33-b931aa885c93`). Bestehender Fach-Scope und Status bleiben erhalten.
Zusätzliche gemeinsame native Voraussetzung(en): STU · P1 · STU-08 · STU-P07b · Gemeinsame Timeline- und Track-Editor-Komponenten entwickeln.

**Weitere Teilschritte**

- [ ] AUD-Integration: Audio Event Marker mit stabiler ID und Runtime-Consumer statt isoliertem Studio Playback authoren. <!-- 54395210-a9d6-5f8c-b574-c1a21267a283 -->
- [ ] Persistente ANM Pose/Clip/Sync-Marker über gemeinsame TimelineCanvas und DocumentTransactions; imported data immutable, working pose transient. <!-- f205522f-50e5-5921-a9cd-8fd8beaf6bea -->

`068e3554-5690-5fe5-b823-23a66b103843` · `Novacore Studio` · `animation-rigging` · `ANM-10` · `aaa-plan`
<!-- Nexus 3d26ce83-af6d-59c0-80ef-6b1d75a1922d | 2026-12-06T07:47:03.744Z | 2026-12-07T09:36:04.950Z -->

<a name="stu-2dd18a4b"></a>

## STU · P1 | ANM-10 · ANM-P10d · Animation Graph, Blend Space und Retarget Preview in bestehenden Views integrieren

**Offen** · Priorität `mid` · Stufe 25 · [03 · NovaCore Studio · Roadmap & 10 Workspaces](../reference/Roadmap.md)

**Voraussetzungen**  [STU · ANM-P10a · Character Rig Designer mit semantischen Joints und Constraints erweitern](#stu-b0b70845) · [STU · ANM-P10b · Persistente Pose Library, Clip Timeline und Sync-/Event-Marker authoren](#stu-068e3554) · [ENG · ANM-P05a · Typisierten Animation Graph mit State Machine und Pose Cache entwickeln](../../engine/tasks/ANM.md#eng-7a8e7934) · [ENG · ANM-P05d · 1D/2D Locomotion Blend Spaces und Phase-Sync entwickeln](../../engine/tasks/ANM.md#eng-fc48d878) · [ENG · ANM-P10c · Offline Retargeting Map und Reference-Pose-Transfer entwickeln](../../engine/tasks/ANM.md#eng-b52d4ecf) · [STU · STU-P07a · Wiederverwendbaren typisierten Studio Graph Canvas entwickeln](STU.md#stu-c3d984be)

**Direkte Folgeaufgaben**  [STU · ANM-P10h · Studio-to-Game Rig-/Animation-Authoring-Acceptance durchführen](#stu-e47c85dd)

**Bestand / Quellcode:** Graph Editor, Blend Space und Retargeting sind Zieltechnologie. Bestehende Character-/Animation-Workspaces und Content Browser bleiben.

**Technische Umsetzung:**

- [ ] Typed node palette, connection validation, graph compiler diagnostics und graph parameters im Inspector. <!-- 7200bf5e-d775-557c-8542-a98609a24854 -->
- [ ] 1D/2D Blend Space mit sample points, weights, synced phase und live locomotion preview. <!-- c4f9ee54-4a96-52e3-bd50-f1c1ae8129d3 -->
- [ ] Source/target side-by-side, semantic mapping, rest pose alignment und contact error overlay. <!-- 22d35203-d806-5b59-9247-190916c3801a -->
- [ ] Graph/Retarget profile save/reopen/undo mit AST cooking und tatsächlichem runtime backend. <!-- f84497a1-d27a-5bdd-9d65-8fdf63c7c8ad -->
- [ ] Invalid cycles, missing assets, stale revisions und UI/Native-Roundtrip-Gates testen. <!-- 0b7e64be-4d6e-5774-ae18-dffb44331c2c -->

**Abnahme:** ANM-T10/T13/T28; keine editor-only graph/sampler-Implementierung neben der Runtime.

**Abhängigkeiten:** STU · P1 · ANM-10 · Character Rig Designer mit semantischen Joints und Constraints erweitern; STU · P1 · ANM-10 · Persistente Pose Library, Clip Timeline und Sync-/Event-Marker authoren; ENG · P1 · ANM-04 · Typisierten Animation Graph mit State Machine und Pose Cache entwickeln; ENG · P1 · ANM-05 · 1D/2D Locomotion Blend Spaces und Phase-Sync entwickeln; ENG · P1 · ANM-10 · Offline Retargeting Map und Reference-Pose-Transfer entwickeln

**Quellen (gepinnt):**
- [tools/world_editor/workspaces/character/CharacterWorkspace.cpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/workspaces/character/CharacterWorkspace.cpp)
- [tools/world_editor/workspaces/character/CharacterTimeline.cpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/workspaces/character/CharacterTimeline.cpp)
- [tools/world_editor/workspaces/character/CharacterPreview.cpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/workspaces/character/CharacterPreview.cpp)
- [tools/world_editor/CMakeLists.txt](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/CMakeLists.txt)

**Status:** geplant; keine Implementierung, neuer Test oder Hardware-/Owner-Abnahme. Audit 06.12.2026; Engine b1d639714f68d0d472e1cf8e9c56786522a390ef / Game 2abcee7e51987c221c7bb60c9b6f2874d54ce116; Consumer-Pin 4957f2de14a10a8a49c74bc18d77e3904e5375bf separat prüfen.

**STU-Integration · 07.12.2026:** ANM Graph/Blend Space benutzt gemeinsamen typisierten GraphCanvas; fachliche Compilation/Evaluation bleibt ANM, actual node diagnostics.
Gemeinsame STU-Aufgabe: STU · P1 · STU-08 · STU-P07a · Wiederverwendbaren typisierten Studio Graph Canvas entwickeln (native ID `c3d984be-f205-55da-bf45-ec1678ee6665`). Bestehender Fach-Scope und Status bleiben erhalten.
Zusätzliche gemeinsame native Voraussetzung(en): STU · P1 · STU-08 · STU-P07a · Wiederverwendbaren typisierten Studio Graph Canvas entwickeln.

**Weitere Teilschritte**

- [ ] ANM Graph/Blend Space benutzt gemeinsamen typisierten GraphCanvas; fachliche Compilation/Evaluation bleibt ANM, actual node diagnostics. <!-- bda10aa6-bb10-5d98-ba0e-e6bc23008b7e -->

`2dd18a4b-df65-5553-83f5-ec6e53cb46cf` · `Novacore Studio` · `animation-rigging` · `ANM-10` · `aaa-plan`
<!-- Nexus 30cb85d7-0937-578d-9667-c51415f1efc4 | 2026-12-06T07:47:03.744Z | 2026-12-07T09:36:04.950Z -->

<a name="stu-8a2346e1"></a>

## STU · P1 | ANM-10 · ANM-P10e · Gemeinsame Pose-, Skinning- und IK-Diagnostics im Character Workspace

**Offen** · Priorität `mid` · Stufe 24 · [03 · NovaCore Studio · Roadmap & 10 Workspaces](../reference/Roadmap.md)

**Voraussetzungen**  [STU · ANM-P10a · Character Rig Designer mit semantischen Joints und Constraints erweitern](#stu-b0b70845) · [ENG · ANM-P08a · Skinned PoseRevision, Palette Mapping und GPU-Fallback-Consumer härten](../../engine/tasks/ANM.md#eng-40870f5e) · [ENG · ANM-P08c · Animation LOD und budgetierten Actor-Scheduler definieren](../../engine/tasks/ANM.md#eng-7a32ba31) · [STU · Historical Gameplay-Pose-/Collision-Overlay im Character/Diagnostics Workspace](NET.md#stu-ffeb98e5) · [STU · MOV-P10b · Movement Laboratory, Replay Timeline und Profile A/B in Diagnostics](MOV.md#stu-cbbad4f3)

**Direkte Folgeaufgaben**  [STU · ANM-P10h · Studio-to-Game Rig-/Animation-Authoring-Acceptance durchführen](#stu-e47c85dd) · [STU · STU-P06b · First-/Third-Person Preview-Perspektiven auf gemeinsamen Rig- und Camera-Vertrag anbinden](STU.md#stu-46c2d39c) · [STU · STU-P06c · Character Preview auf gemeinsame GPU-Palette und CPU-Referenz integrieren](STU.md#stu-3b66a4d5)

**Bestand / Quellcode:** Studio skinnt CPU-Preview; soll gemeinsame Runtime und RND-Consumer nutzen. NET-213 besitzt historische Gameplay Pose Overlay, MOV-178 Replay Lab.

**Technische Umsetzung:**

- [ ] Preview-CPU-Pfad als Referenz erhalten und optional gemeinsamen GPU-Palette-Consumer nutzen. <!-- db24c98a-65ca-5ae6-87e5-fd1394581335 -->
- [ ] Joint/palette/pose revision, clip phase, IK residual/iterations, fallback/LOD und per-system timings anzeigen. <!-- c8ee8779-cfae-510c-989a-41546d09e403 -->
- [ ] Normal/tangent, weights, invalid socket/scale und temporal pose preview overlays integrieren. <!-- 93505e6f-8b42-5c9a-80ea-0d264bb9f3fb -->
- [ ] Gemeinsame NET/MOV Replay/History-Inspectors referenzieren statt doppelte Tools. <!-- f7632be1-ff98-5f3e-8841-88de74bff772 -->
- [ ] Native viewport/HiDPI/focus/save-roundtrip und matching Game capture auf tatsächlichem Kandidat prüfen. <!-- ad279db9-c099-5b66-af38-3f6de37329a5 -->

**Abnahme:** ANM-T22/T23/T28; gemeinsame Engine-Consumer und getrennte visuelle Studio-Abnahme.

**Abhängigkeiten:** STU · P1 · ANM-10 · Character Rig Designer mit semantischen Joints und Constraints erweitern; ENG · P1 · ANM-08 · Skinned PoseRevision, Palette Mapping und GPU-Fallback-Consumer härten; ENG · P1 · ANM-08 · Animation LOD und budgetierten Actor-Scheduler definieren; STU · P1 | NET-11 · Historical Gameplay-Pose-/Collision-Overlay im Character/Diagnostics Workspace; STU · P1 | MOV-10 · MOV-P10b · Movement Laboratory, Replay Timeline und Profile A/B in Diagnostics

**Quellen (gepinnt):**
- [tools/world_editor/workspaces/character/CharacterPreview.cpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/workspaces/character/CharacterPreview.cpp)
- [tools/world_editor/workspaces/character/CharacterWorkspace.cpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/workspaces/character/CharacterWorkspace.cpp)
- [tools/world_editor/workspaces/character/CharacterGrip.cpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/workspaces/character/CharacterGrip.cpp)
- [engine/src/render/vulkan/resources/mesh/GpuMeshSkinningResources.cpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/render/vulkan/resources/mesh/GpuMeshSkinningResources.cpp)

**Status:** geplant; keine Implementierung, neuer Test oder Hardware-/Owner-Abnahme. Audit 06.12.2026; Engine b1d639714f68d0d472e1cf8e9c56786522a390ef / Game 2abcee7e51987c221c7bb60c9b6f2874d54ce116; Consumer-Pin 4957f2de14a10a8a49c74bc18d77e3904e5375bf separat prüfen.

**STU-Integration · 07.12.2026:** Pose-/IK-/Skinning-Metriken aus tatsächlicher Preview- und Game-Revision; CPU/GPU-Fallback getrennt messen.
Gemeinsame STU-Aufgabe: STU · P1 · STU-07 · STU-P06c · Character Preview auf gemeinsame GPU-Palette und CPU-Referenz integrieren (native ID `3b66a4d5-4043-5ebb-bc8d-6e7405371044`). Bestehender Fach-Scope und Status bleiben erhalten.

**Weitere Teilschritte**

- [ ] Pose-/IK-/Skinning-Metriken aus tatsächlicher Preview- und Game-Revision; CPU/GPU-Fallback getrennt messen. <!-- ca54f730-8b04-5b39-affc-c9c99d77d5b7 -->

`8a2346e1-0865-53f9-be41-3a48ea11ec62` · `Novacore Studio` · `animation-rigging` · `ANM-10` · `aaa-plan`
<!-- Nexus 86548eb2-be90-5dd2-81f7-23247c3a552f | 2026-12-06T07:47:03.744Z | 2026-12-07T09:36:04.950Z -->

<a name="stu-e47c85dd"></a>

## STU · P1 | ANM-12 · ANM-P10h · Studio-to-Game Rig-/Animation-Authoring-Acceptance durchführen

**Offen** · Priorität `mid` · Stufe 26 · [03 · NovaCore Studio · Roadmap & 10 Workspaces](../reference/Roadmap.md)

**Voraussetzungen**  [STU · ANM-P10d · Animation Graph, Blend Space und Retarget Preview in bestehenden Views integrieren](#stu-2dd18a4b) · [STU · ANM-P10e · Gemeinsame Pose-, Skinning- und IK-Diagnostics im Character Workspace](#stu-8a2346e1) · [ENG · ANM-P01f · Animation-/Rigging-Contract und SDK-/GPU-Acceptance abnehmen](../../engine/tasks/ANM.md#eng-d251e29a) · [STU · Native Owner-/HiDPI-Abnahme durchführen](BASE.md#stu-01348655) · [STU · #128 Grip-Offsets am Kandidaten prüfen](BASE.md#stu-d356f998)

**Direkte Folgeaufgaben**  [STU · GPL-P10f · Studio-to-Game-to-Server Gameplay Roundtrip abnehmen](GPL.md#stu-500f11ea) · [STU · STU-P06b · First-/Third-Person Preview-Perspektiven auf gemeinsamen Rig- und Camera-Vertrag anbinden](STU.md#stu-46c2d39c) · [STU · STU-P10e · Gemeinsame Studio Production Acceptance über tatsächliche Workflows durchführen](STU.md#stu-6b57d20b)

**Bestand / Quellcode:** Bestehendes #128 Grip-Editing gemergt, Consumer-/Native-Gates getrennt. Separater Software-Vulkan-Roundtrip fehlgeschlagen; nicht automatisch ANM-Regression.

**Technische Umsetzung:**

- [ ] Import→Rig Mapping→Constraint→Pose/Clip→Graph→Cook→Game Preview vollständigen Roundtrip testen. <!-- 67253842-90ac-5f29-b075-7186083f055b -->
- [ ] Save/reopen/reimport, dirty/undo/cancel, incompatible revision und invalid mapping negativ prüfen. <!-- 3e4418f5-24e7-5861-90ba-5b05f6a2d342 -->
- [ ] Native UI, viewport/HiDPI, focus, timeline und grip inspector auf tatsächlicher Hardware prüfen. <!-- 4dbdf795-93b1-580b-880c-0d5a33f9c49a -->
- [ ] Bestehenden fehlgeschlagenen Studio-Roundtrip separat reproduzieren und Ursache nicht ohne Beleg ANM zuschreiben. <!-- 6135d605-b9fa-5eb2-9301-bcb4d8b6a733 -->
- [ ] Game/Studio gemeinsame Pose-/Socket-/Contact-Oracles und Owner-Review dokumentieren. <!-- 960aa2e0-ce5d-5ff3-9f9d-7c286c734886 -->

**Abnahme:** ANM-T17/T28; funktionaler und nativer visueller Roundtrip an exakt gepinntem Consumer.

**Abhängigkeiten:** STU · P1 · ANM-10 · Animation Graph, Blend Space und Retarget Preview in bestehenden Views integrieren; STU · P1 · ANM-10 · Gemeinsame Pose-, Skinning- und IK-Diagnostics im Character Workspace; ENG · P0 · ANM-12 · Animation-/Rigging-Contract und SDK-/GPU-Acceptance abnehmen; STU · P0 | Native Owner-/HiDPI-Abnahme durchführen; STU · P0 | #128 Grip-Offsets am Kandidaten prüfen

**Quellen (gepinnt):**
- [tools/world_editor/workspaces/character/CharacterPreview.cpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/workspaces/character/CharacterPreview.cpp)
- [tools/world_editor/workspaces/character/CharacterTimeline.cpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/workspaces/character/CharacterTimeline.cpp)
- [tools/world_editor/workspaces/character/CharacterGripInspector.cpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/workspaces/character/CharacterGripInspector.cpp)
- [tools/world_editor/CMakeLists.txt](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/CMakeLists.txt)

**Status:** geplant; keine Implementierung, neuer Test oder Hardware-/Owner-Abnahme. Audit 06.12.2026; Engine b1d639714f68d0d472e1cf8e9c56786522a390ef / Game 2abcee7e51987c221c7bb60c9b6f2874d54ce116; Consumer-Pin 4957f2de14a10a8a49c74bc18d77e3904e5375bf separat prüfen.

**GPL-Consumer-Vertrag (06.12.2026, geplant):** Rig-/Animation-Roundtrip mit GPL Character/Item/Action-Definition verknüpfen; native Owner-Abnahme getrennt.

**STU-Integration · 07.12.2026:** Studio-to-Game Rig-/Animation-Owner-Gate mit First-/Third-Person Perspektive, Grip Save/Reopen und actual consumer pose; native CI Startup separat.
Gemeinsame STU-Aufgabe: STU · P1 · STU-07 · STU-P06b · First-/Third-Person Preview-Perspektiven auf gemeinsamen Rig- und Camera-Vertrag anbinden (native ID `46c2d39c-6286-5746-af4a-8eb23f75cbc0`). Bestehender Fach-Scope und Status bleiben erhalten.

**Weitere Teilschritte**

- [ ] Rig-/Animation-Roundtrip mit GPL Character/Item/Action-Definition verknüpfen; native Owner-Abnahme getrennt. <!-- 9686ac4e-d894-5133-9a01-cb7452af3d05 -->
- [ ] Studio-to-Game Rig-/Animation-Owner-Gate mit First-/Third-Person Perspektive, Grip Save/Reopen und actual consumer pose; native CI Startup separat. <!-- 1de10fa4-5462-574d-88ef-e21a009596e3 -->

`e47c85dd-2ad5-5865-bd5f-e949750736d8` · `Novacore Studio` · `animation-rigging` · `ANM-12` · `aaa-plan`
<!-- Nexus dea02940-f3d0-50c9-846d-547c1f715530 | 2026-12-06T07:47:03.744Z | 2026-12-07T09:36:04.950Z -->
