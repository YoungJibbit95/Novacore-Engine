# NovaCore Engine · Movement und Eingabe

[Gemeinsame Integration](../../README.md) · [NovaCore Engine](../README.md) · [Nemisis](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/README.md) · [NovaCore Studio](../../studio/README.md)

12 Aufgaben · [Reihenfolge](../../ORDER.md) · [Nemisis](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/MOV.md) · [NovaCore Studio](../../studio/tasks/MOV.md)

| Aufgabe | Nexus | Stufe | Direkte Voraussetzungen |
| --- | --- | ---: | ---: |
| [MOV-02 · Generisches Movement Framework auf PHY Desired Motion / Resolved Collision aufbauen](#eng-d1d900a6) | P0 · Offen | 14 | 2 |
| [MOV-02 · Deterministischen Movement Intent-/Transition-Resolver entwickeln](#eng-3abe4eb1) | P0 · Offen | 15 | 2 |
| [MOV-03 · Ground Acceleration, Braking, Turning und Friction als gemeinsame Profile entwickeln](#eng-337a53f9) | P1 · Offen | 15 | 2 |
| [MOV-03 · Air Acceleration, Counter Control und Momentum-Retention-Profile evaluieren](#eng-042e8d11) | P1 · Offen | 16 | 3 |
| [MOV-06 · Typisierte Traversal Candidates, Motion Curves und sichere Entry/Exit Contracts entwickeln](#eng-4df24cd6) | P1 · Offen | 17 | 3 |
| [MOV-07 · MOV-P02a · Timestamped Input Event Queue, Device IDs und Clock Mapping entwickeln](#eng-068eeb14) | P0 · Offen | 1 | 0 |
| [MOV-07 · MOV-P06 · SDL Gamepad Lifecycle, Mapping und Focus-Recovery härten](#eng-ca282dd4) | P0 · Offen | 2 | 1 |
| [MOV-07 · Versionierte Input Action Assets, Modifier, Trigger und Context Stack entwickeln](#eng-24f98d81) | P0 · Offen | 3 | 2 |
| [MOV-07 · Radiale Deadzones, Response Curves und tickrate-unabhängigen Stick Look einführen](#eng-b6ebd5dd) | P1 · Offen | 4 | 2 |
| [MOV-08 · MOV-P02c · Pre-Simulation-Input-Phase und Catch-up-Timing-Vertrag integrieren](#eng-eef2b91b) | P0 · Offen | 4 | 2 |
| [MOV-09 · MOV-P07a · Versioniertes, validiertes Movement Profile Asset definieren](#eng-baf0d5d9) | P0 · Offen | 15 | 3 |
| [MOV-09 · Movement Events, Presentation Dedup und Animation-/Audio-Vertrag definieren](#eng-fc60e4e4) | P1 · Offen | 20 | 3 |

<a name="eng-d1d900a6"></a>

## ENG · P0 | MOV-02 · Generisches Movement Framework auf PHY Desired Motion / Resolved Collision aufbauen

**Offen** · Priorität `high` · Stufe 14 · [02 · NovaCore Engine · Roadmap & Architecture](../reference/Roadmap.md)

**Voraussetzungen**  [NEM · MOV-P08a · MovementSystem mechanisch in Locomotion-/Ability-Module teilen](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/MOV.md#nem-16558050) · [ENG · Desired Motion / Resolved Collision als generischen Character-Vertrag schneiden](PHY.md#eng-e8930e09)

**Direkte Folgeaufgaben**  [ENG · Deterministischen Movement Intent-/Transition-Resolver entwickeln](#eng-3abe4eb1) · [ENG · Ground Acceleration, Braking, Turning und Friction als gemeinsame Profile entwickeln](#eng-337a53f9) · [ENG · Air Acceleration, Counter Control und Momentum-Retention-Profile evaluieren](#eng-042e8d11) · [ENG · Typisierte Traversal Candidates, Motion Curves und sichere Entry/Exit Contracts entwickeln](#eng-4df24cd6) · [ENG · MOV-P07a · Versioniertes, validiertes Movement Profile Asset definieren](#eng-baf0d5d9) · [ENG · Movement Events, Presentation Dedup und Animation-/Audio-Vertrag definieren](#eng-fc60e4e4) · [STU · MOV-P10a · Movement Inspector und Character Controller Profile Designer integrieren](../../studio/tasks/MOV.md#stu-8dd68d5a) · [NEM · GPL-P07c · Mobility Modifier über vereinbarten MOV-Attributvertrag entscheiden](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/GPL.md#nem-eef8667a)

Bestand / Quellcode: PhysicsSystem.hpp::CharacterMotorConfig/State/Input und PhysicsSystem.cpp::stepCharacterMotor sind generisch, aber nicht der vollständige Nemisis-Motor. PHY-04 definiert die gemeinsame Collision-Grenze.

Technische Umsetzung: Kompatible Engine-API für MovementIntent, MovementProfile, MotorState, desired motion und bestätigte Bewegung. Reusable operation math und Extension Points für Spiel-Policy; Physics bleibt Geometrie/Support/clearance. Kein zweiter KCC. Bestehende Engine Sandbox- und Installed-SDK-Consumer als Adapter erhalten.

Abnahme:

- [ ] Public API ohne Game-Abhängigkeit, Jolt-Details oder Renderer-Typen <!-- 2eb1860b-cf37-5a8e-81cd-63ec27117df5 -->
- [ ] Legacy CharacterMotor und Nemisis Consumer in kleinen Adaptern migrieren <!-- aad84112-e2b7-5780-9b16-75466485253e -->
- [ ] Explizite Tick-Phasen: input, support, intent, stance, desired motion, limits, collision, finalize, events <!-- ed3f2b8a-35f1-555e-bcbc-68209d358266 -->
- [ ] 60-Hz-Replay- und Installed-SDK-Parität <!-- 0d2d52b5-56e7-58b9-894c-99340aa6d4c0 -->
- [ ] Game-spezifische HoloStep/Gravity Boots bleiben externe Ability-Policy <!-- 91731691-b52b-5135-89af-3b9532d5118d -->

Abhängigkeiten: MOV-02 · MOV-P08a · MovementSystem mechanisch in Locomotion-/Ability-Module teilen; PHY-04 · Desired Motion / Resolved Collision als generischen Character-Vertrag schneiden

Status: geplant; kein neuer Implementierungs-/Build-/Hardware-Nachweis. Audit-Basis Engine b1d639714f68d0d472e1cf8e9c56786522a390ef / Nemisis 2abcee7e51987c221c7bb60c9b6f2874d54ce116 (05.12.2026).

`d1d900a6-8db6-5c2e-86ab-88382d085513` · `Novacore` · `movement` · `motor` · `MOV-02` · `aaa-plan`
<!-- Nexus 786fd8f2-a40c-597e-837c-7cab8b7a0233 | 2026-12-05T18:16:44.732Z | 2026-12-05T18:16:44.732Z -->

<a name="eng-3abe4eb1"></a>

## ENG · P0 | MOV-02 · Deterministischen Movement Intent-/Transition-Resolver entwickeln

**Offen** · Priorität `high` · Stufe 15 · [02 · NovaCore Engine · Roadmap & Architecture](../reference/Roadmap.md)

**Voraussetzungen**  [ENG · Generisches Movement Framework auf PHY Desired Motion / Resolved Collision aufbauen](#eng-d1d900a6) · [ENG · MOV-P02a · Timestamped Input Event Queue, Device IDs und Clock Mapping entwickeln](#eng-068eeb14)

<details><summary>11 direkte Folgeaufgaben</summary>

[NEM · Jump Intent, Coyote, Landing Jump und Vertical Profile vereinheitlichen](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/MOV.md#nem-88ef53ca) · [NEM · MOV-P08b · HoloStep als eigene bestätigte Movement Ability extrahieren](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/MOV.md#nem-e3422e53) · [NEM · Dash Ability Duration, Richtung, Impuls und Ground/Air-Policy finalisieren](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/MOV.md#nem-815664c6) · [NEM · MOV-P08d · Wallrun Contact Frame, Continuity und Wall Jump Policy](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/MOV.md#nem-d06cc21a) · [NEM · Mantle- und Vault-Profile mit Momentum-preserving Exit evaluieren](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/MOV.md#nem-7e765a3f) · [NEM · MOV-P05 · Nemisis Sprint/Tactical Sprint, Slide/Dash und Settings wirksam anbinden](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/MOV.md#nem-03135b37) · [NEM · Kanonischen Movement State und vollständige Prediction Serialization migrieren](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/MOV.md#nem-9b0d04d7) · [ENG · Movement Events, Presentation Dedup und Animation-/Audio-Vertrag definieren](#eng-fc60e4e4) · [ENG · GPL-P05a · Gameplay Tags und Conditions mit eindeutiger Source-Ownership entwickeln](GPL.md#eng-19c1e39a) · [ENG · GPL-P06a · Allgemeinen Ability Lifecycle mit validierten Activation Results entwickeln](GPL.md#eng-d645a23c) · [ENG · GPL-P06b · Deterministische Action Arbitration und Channel-Policies definieren](GPL.md#eng-0f15489b)

</details>

Bestand / Quellcode: Space erzeugt Jump/DoubleJump/Mantle-Flags, FacilityMotor evaluiert Mantle nach Motor. Bool-Edges ohne eindeutiges Ereignis. MOV-F06/F08/F23.

Technische Umsetzung: Eindeutige Intent Tickets mit sequence, createdTick, expiresTick, consumed; priorisierte Transition Requests mit reason/priority/charge semantics. Engine kennt generische Operationen; Game legt exklusive oder ausdrücklich kombinierbare Aktionen fest. Snapshot und Replays speichern konsumierte IDs. Input-Epoch berücksichtigt Reset.

Abnahme:

- [ ] Ein physischer Press löst maximal eine exklusive Aktion aus <!-- d800ff94-5298-5cf1-ac10-51ff8cdb6755 -->
- [ ] Gleichzeitige Aktionen deterministisch anhand expliziter Policy auflösen <!-- 52b0618d-9c2d-509d-b0de-58d4d0dd2d13 -->
- [ ] Buffer-Expiry und Consume an Grenzen testen <!-- 652ef0aa-59b8-5281-8fa5-80daa5c01958 -->
- [ ] Abgelehnte Abilities mit Grund und unverändertem Charge <!-- 830e32d4-6106-52fa-a0aa-f9ce298bf63f -->
- [ ] Reconciliation wiederholt Simulation, aber nicht externe Präsentationsereignisse <!-- 1099ce17-10f7-53fd-a747-7605259e4b31 -->

Abhängigkeiten: MOV-02 · Generisches Movement Framework auf PHY Desired Motion / Resolved Collision aufbauen; MOV-07 · MOV-P02a · Timestamped Input Event Queue, Device IDs und Clock Mapping entwickeln

Status: geplant; kein neuer Implementierungs-/Build-/Hardware-Nachweis. Audit-Basis Engine b1d639714f68d0d472e1cf8e9c56786522a390ef / Nemisis 2abcee7e51987c221c7bb60c9b6f2874d54ce116 (05.12.2026).

**GPL-Consumer-Vertrag (06.12.2026, geplant):** GPL allgemeine Action Arbitration ruft den MOV Transition Resolver auf, ohne Bewegungsoperationen zu duplizieren.

**Weitere Teilschritte**

- [ ] GPL allgemeine Action Arbitration ruft den MOV Transition Resolver auf, ohne Bewegungsoperationen zu duplizieren. <!-- ccba7b67-5510-5afa-9fa3-e432782daad6 -->

`3abe4eb1-6d15-508f-82ff-fac2f5085a92` · `Novacore` · `movement` · `motor` · `MOV-02` · `aaa-plan`
<!-- Nexus f2000c71-9b13-545f-8304-adb03b186ae0 | 2026-12-05T18:16:44.732Z | 2026-12-06T10:18:02.646Z -->

<a name="eng-337a53f9"></a>

## ENG · P1 | MOV-03 · Ground Acceleration, Braking, Turning und Friction als gemeinsame Profile entwickeln

**Offen** · Priorität `mid` · Stufe 15 · [02 · NovaCore Engine · Roadmap & Architecture](../reference/Roadmap.md)

**Voraussetzungen**  [ENG · Generisches Movement Framework auf PHY Desired Motion / Resolved Collision aufbauen](#eng-d1d900a6) · [ENG · Physics Material Registry und Surface Response aus AST anbinden](PHY.md#eng-df81c9b9)

**Direkte Folgeaufgaben**  [ENG · Air Acceleration, Counter Control und Momentum-Retention-Profile evaluieren](#eng-042e8d11)

Bestand / Quellcode: MovementSystem.cpp::approachHorizontalVelocity/applyGroundFriction L76–111; groundAcceleration=46, turn=68, deceleration=38; max(accel,decel) macht Standard-Deceleration wirkungslos. MOV-F17.

Technische Umsetzung: Longitudinale Beschleunigung, Bremsung, laterale Kontrolle und passive Reibung getrennt parametrisieren. Den bestehenden Ansatz als Legacy Profile behalten. Angle alignment 0,35 (~69,5°) charakterisieren, kontinuierliche Kurve nur nach A/B-Test. Surface traction aus PHY statt eigener Materialregeln.

Abnahme:

- [ ] 46 m/s² -> theoretisch 7,4/46≈161 ms aus Stillstand; diskret messen <!-- c113d476-c885-5e19-8135-be5bf2b6017a -->
- [ ] Deceleration-Slider hat nachweisbare eigenständige Wirkung <!-- 09222de0-0fc4-51b7-bcb3-84daa3c2fcb3 -->
- [ ] 45/90/180° Richtungswechsel, Bremsweg, input release und niedrige Geschwindigkeit <!-- 0b8220ce-3f0a-569c-89de-be720d0ffbe5 -->
- [ ] Slope/Traction und Support-Relativbewegung mit PHY-07 <!-- 1f12ac6e-d368-5b7f-94e7-92310c79ccaf -->
- [ ] Profile vergleichen, gewünschte Spielbalance erst nach Owner-Gate wählen <!-- 0f25c641-6f7b-5eab-8366-3d32d5bcafc5 -->

Abhängigkeiten: MOV-02 · Generisches Movement Framework auf PHY Desired Motion / Resolved Collision aufbauen; PHY-07 · Physics Material Registry und Surface Response aus AST anbinden

Status: geplant; kein neuer Implementierungs-/Build-/Hardware-Nachweis. Audit-Basis Engine b1d639714f68d0d472e1cf8e9c56786522a390ef / Nemisis 2abcee7e51987c221c7bb60c9b6f2874d54ce116 (05.12.2026).

`337a53f9-5a22-594c-aac4-58d94252d4a1` · `Novacore` · `movement` · `motor` · `MOV-03` · `aaa-plan`
<!-- Nexus a88b584c-5ef4-5e27-b5f0-4d618785a998 | 2026-12-05T18:16:44.732Z | 2026-12-05T18:16:44.732Z -->

<a name="eng-042e8d11"></a>

## ENG · P1 | MOV-03 · Air Acceleration, Counter Control und Momentum-Retention-Profile evaluieren

**Offen** · Priorität `mid` · Stufe 16 · [02 · NovaCore Engine · Roadmap & Architecture](../reference/Roadmap.md)

**Voraussetzungen**  [ENG · Generisches Movement Framework auf PHY Desired Motion / Resolved Collision aufbauen](#eng-d1d900a6) · [NEM · MOV-P03a · Speed Cap vor Displacement und Dash-Facing absichern](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/MOV.md#nem-9036edb2) · [ENG · Ground Acceleration, Braking, Turning und Friction als gemeinsame Profile entwickeln](#eng-337a53f9)

**Direkte Folgeaufgaben**  [NEM · MOV-P08c · Slide, Rampen-Gravity, Carving und Exit Policies modularisieren](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/MOV.md#nem-a85f25a0)

Bestand / Quellcode: MovementSystem.cpp::accelerateAlongDirection/applyAirControl; Air wish speed 8,2, air accel 17, counter accel 26 C++/25 JSON, control 0,42, drag 0,08. Normale Beschleunigung und Counter können im selben Tick zusammenwirken.

Technische Umsetzung: Wish projection getrennt von Soft/Momentum/Ability/Hard Caps. Richtungsbasierte Acceleration und Steering mit expliziter Reihenfolge, kontrollierter Impuls-Inheritance. Controlled/Arena/Momentum als Evaluationsprofile, keine automatische Übernahme neuer Balance. Kompatible velocity diagnostics.

Abnahme:

- [ ] Air Control bei 0/45/90/135/180° und analoger Inputstärke vergleichen <!-- d7dcdbe2-aad5-53ce-b873-4768f5e376bd -->
- [ ] Kombinierte normal/counter acceleration messen und dokumentieren <!-- e405978d-c3ec-5caf-b497-98db7e518824 -->
- [ ] Air Wish Speed begrenzt Projektion, nicht automatisch Gesamtgeschwindigkeit <!-- 2680e2e2-d7ba-5cea-b5b5-01f3d89f38ef -->
- [ ] Momentum nach Slide/Dash/Wallrun bei Landung nachvollziehbar abbauen <!-- c41cd327-dd6e-5485-932a-f73b8beb4e1b -->
- [ ] Render-FPS unabhängig; Tickrate-Änderung erfordert diskrete Paritätsprüfung <!-- 6d7ae53d-6e47-527d-bf2f-759ed5454b64 -->

Abhängigkeiten: MOV-02 · Generisches Movement Framework auf PHY Desired Motion / Resolved Collision aufbauen; MOV-01 · MOV-P03a · Speed Cap vor Displacement und Dash-Facing absichern; MOV-03 · Ground Acceleration, Braking, Turning und Friction als gemeinsame Profile entwickeln

Status: geplant; kein neuer Implementierungs-/Build-/Hardware-Nachweis. Audit-Basis Engine b1d639714f68d0d472e1cf8e9c56786522a390ef / Nemisis 2abcee7e51987c221c7bb60c9b6f2874d54ce116 (05.12.2026).

`042e8d11-fee8-5562-8b2f-db90de97809a` · `Novacore` · `movement` · `motor` · `MOV-03` · `aaa-plan`
<!-- Nexus 566c0a62-33e8-5516-a21d-aac352c921ce | 2026-12-05T18:16:44.732Z | 2026-12-05T18:16:44.732Z -->

<a name="eng-4df24cd6"></a>

## ENG · P1 | MOV-06 · Typisierte Traversal Candidates, Motion Curves und sichere Entry/Exit Contracts entwickeln

**Offen** · Priorität `mid` · Stufe 17 · [02 · NovaCore Engine · Roadmap & Architecture](../reference/Roadmap.md)

**Voraussetzungen**  [ENG · Generisches Movement Framework auf PHY Desired Motion / Resolved Collision aufbauen](#eng-d1d900a6) · [ENG · Gemeinsame Ray-/Shape-/Overlap-Query-API mit Filter und Fehlerstatus schneiden](PHY.md#eng-d7a18692) · [ENG · Up/Forward/Down-Step-Solver und Mesh-Internal-Edges prüfen](PHY.md#eng-f096be1b)

**Direkte Folgeaufgaben**  [NEM · Mantle- und Vault-Profile mit Momentum-preserving Exit evaluieren](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/MOV.md#nem-7e765a3f) · [NEM · ANM-P05e · Nemisis Locomotion-/Traversal-Pose-Policy an Movement States anbinden](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/ANM.md#nem-94bc8fab) · [ENG · ANM-P10f · Stride-/Orientation-/Motion-Warping und Inertialization als bounded Pilot prüfen](ANM.md#eng-22362125) · [NEM · GPL-P06c · Bestehende Movement-Abilities schrittweise an gemeinsamen GPL-Lifecycle anbinden](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/GPL.md#nem-87322bb4) · [ENG · WLD-P09c · Authored Spawn-/Traversal-Profile und Clearance-Reports bereitstellen](WLD.md#eng-a094bcf2)

Bestand / Quellcode: FacilityMotor.cpp::mantlePathClear/sweepMantleTick + MovementSystem.cpp Mantle. Heute Probe-Metadaten und 2-Phasen-Interpolation, keine universelle Traversal-API.

Technische Umsetzung: Candidate mit Collider-ID, obstacle/ledge point, normal, landing position, height/depth, approach angle, type, collision revision. Path per PHY Sweeps validieren (Lift/Transfer), bei neuem Hindernis abbrechen. Typisierte Step/Vault/Mantle/Ledge Traverse Profiles; Animation/IK nur Darstellung bestätigter Motion.

Abnahme:

- [ ] PHY Query API und Clearance konsumieren; keine zweite Narrowphase <!-- a999dfd2-9185-5493-8af8-01e6ecf72492 -->
- [ ] Stabile Candidate IDs, versionierte Map-Revision und Support-relative Zielpose <!-- 6c099b53-e181-50c6-ab08-a6792554dede -->
- [ ] Path-Vorschau und tatsächlicher Tick-Sweep müssen übereinstimmen <!-- 57f0a743-a7b6-5461-95f2-60d256545c85 -->
- [ ] Blockierter Exit, bewegte Geometrie, niedrige Decke und Cancellation <!-- 6f5162e3-072d-523b-afa8-74029c40a608 -->
- [ ] Public SDK / Studio / Game verwenden gleiche Candidate- und Motion-Daten <!-- 0f1cbd57-77a6-54a8-af6f-4e3f84f8fea7 -->

Abhängigkeiten: MOV-02 · Generisches Movement Framework auf PHY Desired Motion / Resolved Collision aufbauen; PHY-03 · Gemeinsame Ray-/Shape-/Overlap-Query-API mit Filter und Fehlerstatus schneiden; PHY-05 · Up/Forward/Down-Step-Solver und Mesh-Internal-Edges prüfen

Status: geplant; kein neuer Implementierungs-/Build-/Hardware-Nachweis. Audit-Basis Engine b1d639714f68d0d472e1cf8e9c56786522a390ef / Nemisis 2abcee7e51987c221c7bb60c9b6f2874d54ce116 (05.12.2026).

**ANM Consumer-Ergänzung · 06.12.2026:** ANM: Motion Warping/Root Motion liefert nur bounded desired motion an bestätigte Traversal Candidates, Entry/Exit/Cancel und anchor revisions; Physics entscheidet tatsächliche Bewegung.

World Deep Dive 06.12.2026 · Ergänzung (WLD, offen):
Typed WLD traversal anchors aus actual geometry/support/Surface refs, same MOV candidates und blocked exit check in Studio/Movement Lab.

**Weitere Teilschritte**

- [ ] ANM: Motion Warping/Root Motion liefert nur bounded desired motion an bestätigte Traversal Candidates, Entry/Exit/Cancel und anchor revisions; Physics entscheidet tatsächliche Bewegung. <!-- 4efb856a-5ce4-59fa-9fe9-49778c5bb755 -->
- [ ] Typed WLD traversal anchors aus actual geometry/support/Surface refs, same MOV candidates und blocked exit check in Studio/Movement Lab. <!-- d111b34e-62ad-56ae-9c47-a9ab5d061c67 -->

`4df24cd6-30b7-5ed5-a48a-b5516216f639` · `Novacore` · `movement` · `motor` · `MOV-06` · `aaa-plan`
<!-- Nexus 6136047a-27e7-54e3-b3b2-c2e14de22f25 | 2026-12-05T18:16:44.732Z | 2026-12-06T13:18:24.828Z -->

<a name="eng-068eeb14"></a>

## ENG · P0 | MOV-07 · MOV-P02a · Timestamped Input Event Queue, Device IDs und Clock Mapping entwickeln

**Offen** · Priorität `high` · Stufe 1 · [02 · NovaCore Engine · Roadmap & Architecture](../reference/Roadmap.md)

**Voraussetzungen**  Keine eingetragen

**Direkte Folgeaufgaben**  [ENG · Deterministischen Movement Intent-/Transition-Resolver entwickeln](#eng-3abe4eb1) · [ENG · MOV-P06 · SDL Gamepad Lifecycle, Mapping und Focus-Recovery härten](#eng-ca282dd4) · [ENG · Versionierte Input Action Assets, Modifier, Trigger und Context Stack entwickeln](#eng-24f98d81) · [NEM · MOV-P02b · Game Command Timeline auf Event-Sequenzen migrieren](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/MOV.md#nem-649efa77) · [ENG · MOV-P02c · Pre-Simulation-Input-Phase und Catch-up-Timing-Vertrag integrieren](#eng-eef2b91b) · [ENG · Fractional Simulation Time und gemeinsame Presentation-/Command-Zeitreferenzen](NET.md#eng-f8cab6ad)

Bestand / Quellcode: Window.cpp pollt SDL Events; InputAction.hpp::InputSnapshot speichert Sets/Maps ohne Timestamp oder Device Instance. GameplayInputBuffer ORt Pressed Flags. MOV-F06.

Technische Umsetzung: Bounded monotonic InputEvent {sequence,timestampNs,device,control,kind,value}; SDL event timestamp zur Engine clock mappen, eindeutige Device Instance, Epoch/overflow policy. Snapshot-API als kompatible abgeleitete Sicht. Press/Release-Paare und Mouse displacement in Reihenfolge erhalten; getrennte Simulation/Presentation-Cursors.

Abnahme:

- [ ] MOV-T11: zwei Press/Release-Paare, Reihenfolge und gleichzeitige Look Events erhalten <!-- 6a2a219d-7fc1-557c-985d-df09c8c6198d -->
- [ ] Input trace serialize/replay, monotone sequence und Zeitbasis testen <!-- d1572017-9f93-558e-a2a9-6fa2ef48a48f -->
- [ ] 30/60/144/165/240 FPS, 100/250-ms Hitch, null/mehrere ticks <!-- c1709434-c427-5434-b775-5c418db99be7 -->
- [ ] Keine doppelten Mouse Counts, definierter Overflow und Backpressure <!-- 45234de7-442a-5c45-818c-008c0231309d -->
- [ ] Legacy Snapshot/ActionMap consumer tests unverändert bestehen <!-- b18b2298-11ad-5525-9b9a-05632537e3b2 -->

Abhängigkeiten: Keine neue native Vorbedingung; die fachliche Baseline und bestehende API-Verträge vor Implementierung prüfen.

Status: geplant; kein neuer Implementierungs-/Build-/Hardware-Nachweis. Audit-Basis Engine b1d639714f68d0d472e1cf8e9c56786522a390ef / Nemisis 2abcee7e51987c221c7bb60c9b6f2874d54ce116 (05.12.2026).

`068eeb14-8549-5d92-8067-68862ce3fc8c` · `Novacore` · `movement` · `input` · `MOV-07` · `aaa-plan`
<!-- Nexus cc1fc123-9621-5c0d-8438-a7ccf772d128 | 2026-12-05T18:16:44.732Z | 2026-12-05T18:16:44.732Z -->

<a name="eng-ca282dd4"></a>

## ENG · P0 | MOV-07 · MOV-P06 · SDL Gamepad Lifecycle, Mapping und Focus-Recovery härten

**Offen** · Priorität `high` · Stufe 2 · [02 · NovaCore Engine · Roadmap & Architecture](../reference/Roadmap.md)

**Voraussetzungen**  [ENG · MOV-P02a · Timestamped Input Event Queue, Device IDs und Clock Mapping entwickeln](#eng-068eeb14)

**Direkte Folgeaufgaben**  [ENG · Versionierte Input Action Assets, Modifier, Trigger und Context Stack entwickeln](#eng-24f98d81) · [ENG · Radiale Deadzones, Response Curves und tickrate-unabhängigen Stick Look einführen](#eng-b6ebd5dd)

Bestand / Quellcode: Window.cpp reicht native Button IDs durch; Game verwendet LeftStick=8 und shoulders=4/5, SDL3 LeftStick=7, right=8, shoulders=9/10. Kein explizites Open/Close und per-device Snapshot im untersuchten Window-Pfad. MOV-F14/F15/F19/F20.

Technische Umsetzung: Symbolischer SDL-to-Engine-Control-Adapter, Physical/Logical-Keycode-Konvention, RAII Device Registry (open/close, hotplug, instance ownership); Focus Loss / disconnect neutral state und epoch, desired vs actual relative mouse state mit kontrolliertem retry. Prüfen, ob weitere SDL-Lifecycle-Pfade existieren. Nicht ungeprüft globale SDL Ownership ändern.

Abnahme:

- [ ] MOV-T12: symbolische Gamepad Button-Mappings gegen gepinnte SDL-Version <!-- 876b4543-0b0e-5e50-8d40-b1e82fb537b8 -->
- [ ] MOV-T14: Connect/Disconnect mit gehaltenem Stick/Button, mehrere Geräte <!-- fea26e42-26ec-5400-8772-7cdd21c28a7f -->
- [ ] MOV-T15: Alt-Tab und focus regain ohne stuck input/spurious press <!-- d6108d59-8b2c-5730-b7f0-d07a825af091 -->
- [ ] Relative mouse mode failed/actual/retry und flush behavior prüfen <!-- c8d35f0e-2373-58ca-adcd-4a7d69e38eaa -->
- [ ] Physische Controller-/OS-Tests Windows/Linux; nicht nur synthetische IDs <!-- f4e0f369-496a-5210-8c05-55b883873a77 -->

Abhängigkeiten: MOV-07 · MOV-P02a · Timestamped Input Event Queue, Device IDs und Clock Mapping entwickeln

Status: geplant; kein neuer Implementierungs-/Build-/Hardware-Nachweis. Audit-Basis Engine b1d639714f68d0d472e1cf8e9c56786522a390ef / Nemisis 2abcee7e51987c221c7bb60c9b6f2874d54ce116 (05.12.2026).

`ca282dd4-9caf-5c4a-af57-2099d36a662b` · `Novacore` · `movement` · `input` · `MOV-07` · `aaa-plan`
<!-- Nexus 34abe179-670f-5c1a-9430-7ca8e81606c0 | 2026-12-05T18:16:44.732Z | 2026-12-05T18:16:44.732Z -->

<a name="eng-24f98d81"></a>

## ENG · P0 | MOV-07 · Versionierte Input Action Assets, Modifier, Trigger und Context Stack entwickeln

**Offen** · Priorität `high` · Stufe 3 · [02 · NovaCore Engine · Roadmap & Architecture](../reference/Roadmap.md)

**Voraussetzungen**  [ENG · MOV-P02a · Timestamped Input Event Queue, Device IDs und Clock Mapping entwickeln](#eng-068eeb14) · [ENG · MOV-P06 · SDL Gamepad Lifecycle, Mapping und Focus-Recovery härten](#eng-ca282dd4)

**Direkte Folgeaufgaben**  [NEM · MOV-P05 · Nemisis Sprint/Tactical Sprint, Slide/Dash und Settings wirksam anbinden](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/MOV.md#nem-03135b37) · [ENG · Radiale Deadzones, Response Curves und tickrate-unabhängigen Stick Look einführen](#eng-b6ebd5dd) · [NEM · MOV-P02b · Game Command Timeline auf Event-Sequenzen migrieren](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/MOV.md#nem-649efa77) · [STU · Input Mapping Editor, Deadzone-/Sensitivity-Preview und Context Diagnostics ergänzen](../../studio/tasks/MOV.md#stu-9d15007f)

Bestand / Quellcode: InputAction.cpp aggregiert größte absolute scaled value und bool pressed/released; Threshold nach scale; InputBindings.cpp hartkodierte Belegungen, JSON nur Settings konsumiert.

Technische Umsetzung: Action mapping aus Asset mit stable action/control ID, physical/logical keys, context priority/consume/pass, per-binding modifier und eindeutigem threshold vor scaling. Tap/DoubleTap/Hold/Toggle/Chord/Axis-Hysteresis, mehrere Quellen und releases korrekt auflösen. UI-/Console-Context darf keine Gameplay-Aktion leaken.

Abnahme:

- [ ] Legacy Default-Bindings als Migration; Konflikt/Unbound-Diagnostics <!-- 2aacbcf9-8813-5c5d-a7a3-fbe55aefa6b2 -->
- [ ] Press/Release/held bei mehreren Bindings und Gerätewechsel <!-- 2f155830-6eab-5095-a296-08b541bac79f -->
- [ ] Double tap timing, hold/toggle, chords und UI modal priority <!-- a9f42361-da6a-5f15-a2eb-0f4809cd22c7 -->
- [ ] Versionierte Action Asset validation und atomarer reload <!-- 71d0deb6-b0ff-5567-8b47-bb817719a5e6 -->
- [ ] Neue UI/console/map epoch verwirft alte intents ohne doppelte edges <!-- cb73a083-9132-5dd3-9640-185ec11af220 -->

Abhängigkeiten: MOV-07 · MOV-P02a · Timestamped Input Event Queue, Device IDs und Clock Mapping entwickeln; MOV-07 · MOV-P06 · SDL Gamepad Lifecycle, Mapping und Focus-Recovery härten

Status: geplant; kein neuer Implementierungs-/Build-/Hardware-Nachweis. Audit-Basis Engine b1d639714f68d0d472e1cf8e9c56786522a390ef / Nemisis 2abcee7e51987c221c7bb60c9b6f2874d54ce116 (05.12.2026).

`24f98d81-1fd2-5c4f-bd60-081673463093` · `Novacore` · `movement` · `input` · `MOV-07` · `aaa-plan`
<!-- Nexus 7efe8205-7174-5855-9bb9-f122a6502cae | 2026-12-05T18:16:44.732Z | 2026-12-05T18:16:44.732Z -->

<a name="eng-b6ebd5dd"></a>

## ENG · P1 | MOV-07 · Radiale Deadzones, Response Curves und tickrate-unabhängigen Stick Look einführen

**Offen** · Priorität `mid` · Stufe 4 · [02 · NovaCore Engine · Roadmap & Architecture](../reference/Roadmap.md)

**Voraussetzungen**  [ENG · Versionierte Input Action Assets, Modifier, Trigger und Context Stack entwickeln](#eng-24f98d81) · [ENG · MOV-P06 · SDL Gamepad Lifecycle, Mapping und Focus-Recovery härten](#eng-ca282dd4)

**Direkte Folgeaufgaben**  [NEM · MOV-P02b · Game Command Timeline auf Event-Sequenzen migrieren](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/MOV.md#nem-649efa77) · [STU · Input Mapping Editor, Deadzone-/Sensitivity-Preview und Context Diagnostics ergänzen](../../studio/tasks/MOV.md#stu-9d15007f)

Bestand / Quellcode: InputCommandBuilder.cpp::readPlayerLookInput + InputBindings.cpp: look scale X 2,4, Y −2,0 Grad/Tick; threshold 0,06 nach scale; GameSettings speichert Deadzones/response curve, im untersuchten Builder nicht direkt verwendet. MOV-F07/F18/F21.

Technische Umsetzung: Raw radial deadzone vor sensitivity, remap (r−d)/(1−d), curve exponent/profile, outer deadzone und hysteresis. Look als degrees/sec * fixed dt, Mouse displacement ohne dt. Last meaningful activity pro Device statt first active action; Drift darf UI nicht umschalten.

Abnahme:

- [ ] MOV-T13: 144°/s X und 120°/s Y aus Legacy 60 Hz kalibrieren; gleiche 1s Rotation bei 60/120/128 Hz <!-- dcd0464f-e3dd-5ca2-a427-30643e2f4dc5 -->
- [ ] Stick center/drift, deadzone edge, diagonale magnitude, full deflection <!-- f9e67427-68f3-5e6f-973c-6b7426d487a9 -->
- [ ] Settings deadzones/response curve/ADS sensitivity wirken tatsächlich <!-- 1ec1e54a-a04d-5c68-8bc1-ed2bba732f04 -->
- [ ] Mixed mouse/stick conservation und device switching hysteresis <!-- a0b3feae-03f9-5c4b-a9ab-5db3211889eb -->
- [ ] Physische Gamepad-Tests, keine fiktiven Hardware-Ergebnisse <!-- f12ecf8a-f75f-5ef6-b47c-5742a8c48279 -->

Abhängigkeiten: MOV-07 · Versionierte Input Action Assets, Modifier, Trigger und Context Stack entwickeln; MOV-07 · MOV-P06 · SDL Gamepad Lifecycle, Mapping und Focus-Recovery härten

Status: geplant; kein neuer Implementierungs-/Build-/Hardware-Nachweis. Audit-Basis Engine b1d639714f68d0d472e1cf8e9c56786522a390ef / Nemisis 2abcee7e51987c221c7bb60c9b6f2874d54ce116 (05.12.2026).

`b6ebd5dd-8a7d-5960-8204-c5c98a7203a3` · `Novacore` · `movement` · `input` · `MOV-07` · `aaa-plan`
<!-- Nexus 230891a8-b014-5234-9b18-44ad1705945b | 2026-12-05T18:16:44.732Z | 2026-12-05T18:16:44.732Z -->

<a name="eng-eef2b91b"></a>

## ENG · P0 | MOV-08 · MOV-P02c · Pre-Simulation-Input-Phase und Catch-up-Timing-Vertrag integrieren

**Offen** · Priorität `high` · Stufe 4 · [02 · NovaCore Engine · Roadmap & Architecture](../reference/Roadmap.md)

**Voraussetzungen**  [ENG · MOV-P02a · Timestamped Input Event Queue, Device IDs und Clock Mapping entwickeln](#eng-068eeb14) · [ENG · CORE-P04b · Tick-/Presentation-Kontexte und Client-Phasen kompatibel trennen](CORE.md#eng-9a59dc87)

**Direkte Folgeaufgaben**  [NEM · MOV-P09a · Predicted Aim und High-frequency Presentation Look trennen](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/MOV.md#nem-62b6d493) · [NEM · CORE-P04e · Nemisis Application-Consumer auf gemeinsame Phasen und sichere Stop-Verträge migrieren](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/CORE.md#nem-a854eb3a)

Bestand / Quellcode: Application.cpp L33–49 fixed steps vor onFrame; GameApp::onFrame L1157 pollEvents, L1216 captureFrame; FixedStep maxFrameSeconds 0,25, bei 60 Hz bis ~15 Steps. MOV-F01.

Technische Umsetzung: Kompatiblen onPollInput / PreSimulation-Callback hinzufügen, Input Pump vor anstehenden Ticks; Events anhand Zeitstempel den richtigen Tick-Intervallen zuordnen. Optionaler later pump für Presentation. Client Catch-up/Recovery von autoritativem Server-Tick trennen; PHY-08 besitzt Substep-Policy, Core später gemeinsame Scheduler. Keine heimlichen Server tick skips.

Abnahme:

- [ ] Input-Poll vor Simulation in realer Application-Loop nachweisen <!-- 0bcb1e31-d81f-5ec9-96f5-731e05b16b37 -->
- [ ] Null-Tick und Multi-Tick Frames, 100/250-ms Hitch, Fokuswechsel <!-- 4f5ccb67-d82e-57f8-a45c-fe16ca02e78a -->
- [ ] Input-Event-Age bis consume messen, gleiche Counts und edge ownership <!-- 2b98e6f9-a8ca-5318-9c67-4bfde59296dc -->
- [ ] Headless/Sandbox/Studio Delegates kompatibel; keine doppelten Event pumps <!-- d104420d-3e74-5c8d-9d4e-5a503e5c8b47 -->
- [ ] Client Recovery vs Server authority dokumentieren und mit PHY-08 abstimmen <!-- 3ac983aa-794d-5b52-9f08-a5086a6595ac -->

Abhängigkeiten: MOV-07 · MOV-P02a · Timestamped Input Event Queue, Device IDs und Clock Mapping entwickeln

Status: geplant; kein neuer Implementierungs-/Build-/Hardware-Nachweis. Audit-Basis Engine b1d639714f68d0d472e1cf8e9c56786522a390ef / Nemisis 2abcee7e51987c221c7bb60c9b6f2874d54ce116 (05.12.2026).

**CORE Consumer-Ergänzung · 06.12.2026:** CORE-07 Tick/PresentationContext und finite validation verwenden; MOV behält kanonischen Pre-Simulation-Input-Poll, event mapping und Client Catch-up. Kein zweiter PrePoll-/Scheduler-Task.

**Weitere Teilschritte**

- [ ] CORE-07 Tick/PresentationContext und finite validation verwenden; MOV behält kanonischen Pre-Simulation-Input-Poll, event mapping und Client Catch-up. Kein zweiter PrePoll-/Scheduler-Task. <!-- c08ffbda-073b-56ca-b773-614cf06a14aa -->

`eef2b91b-401c-56a5-943c-21a7b8951881` · `Novacore` · `movement` · `input` · `MOV-08` · `aaa-plan`
<!-- Nexus d118e2f2-e144-542b-8ce0-c3478e9407b1 | 2026-12-05T18:16:44.732Z | 2026-12-06T11:26:50.395Z -->

<a name="eng-baf0d5d9"></a>

## ENG · P0 | MOV-09 · MOV-P07a · Versioniertes, validiertes Movement Profile Asset definieren

**Offen** · Priorität `high` · Stufe 15 · [02 · NovaCore Engine · Roadmap & Architecture](../reference/Roadmap.md)

**Voraussetzungen**  [ENG · Generisches Movement Framework auf PHY Desired Motion / Resolved Collision aufbauen](#eng-d1d900a6) · [ENG · GUID, Revision und atomare Registry-Mounts einführen](AST.md#eng-73a3d481) · [ENG · Transaktionalen Reimport und Hot Reload mit Revision Swap entwickeln](AST.md#eng-b3510e93)

**Direkte Folgeaufgaben**  [NEM · MOV-P07b · Gemeinsame Training-/Match-Profile und Compatibility Gate anbinden](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/MOV.md#nem-7f40aa9a) · [STU · MOV-P10a · Movement Inspector und Character Controller Profile Designer integrieren](../../studio/tasks/MOV.md#stu-8dd68d5a) · [ENG · SRV-P07a · Gemeinsames Simulation Timing Profile mit Sekunden-zu-Ticks-Vertrag](SRV.md#eng-6579f5ae) · [NEM · GPL-P07c · Mobility Modifier über vereinbarten MOV-Attributvertrag entscheiden](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/GPL.md#nem-eef8667a)

Bestand / Quellcode: MovementTuning.hpp, MovementConfig.cpp numberOr, setTuning übernimmt direkt. JSON vs C++ air counter 25/26. PHY config enthält andere crouch heights/Gravity. MOV-F16/F22.

Technische Umsetzung: Canonical profile schema mit eindeutigen SI-Einheiten, schema/revision/hash, bounds/finite/cross-field checks, ability refs und tickrate. Seconds in Authoring, kanonische Tick deadlines mit dokumentierter rounding policy. AST Registry/Hot Reload nutzen; last-known-good bei Fehler. Keine neuen Defaults ohne Freigabe.

Abnahme:

- [ ] NaN/Inf, negative Werte, min>max, Caps, radius/height und timer bounds ablehnen <!-- 1031c3e2-1d4c-5391-94cc-85801c94a5cd -->
- [ ] Default JSON/C++ exakt reproduzieren, Abweichungen bewusst migrieren <!-- 2c22a46c-e694-55b0-872b-5effd5ca292d -->
- [ ] Cook key / profile fingerprint versionieren, lokale Sensitivity nicht einschließen <!-- ce51950a-1ecc-5fd3-8517-1f2a8a968790 -->
- [ ] Transactional reload nur im Development; eingefrorener Match profile <!-- 839136f1-1da2-5109-a72f-6f4ecb615dde -->
- [ ] Studio/Game/SDK roundtrip mit verständlichem Fehlerbericht <!-- 65a9faf5-500c-5a94-9582-9f8f58a34848 -->

Abhängigkeiten: MOV-02 · Generisches Movement Framework auf PHY Desired Motion / Resolved Collision aufbauen; AST-03 · GUID, Revision und atomare Registry-Mounts einführen; AST-07 · Transaktionalen Reimport und Hot Reload mit Revision Swap entwickeln

Status: geplant; kein neuer Implementierungs-/Build-/Hardware-Nachweis. Audit-Basis Engine b1d639714f68d0d472e1cf8e9c56786522a390ef / Nemisis 2abcee7e51987c221c7bb60c9b6f2874d54ce116 (05.12.2026).

**SRV Consumer-Ergänzung · 06.12.2026:** SRV · Movement Profile ist Teil des eingefrorenen Simulation Manifest; Zeiten in Sekunden authoren und kontrolliert in Ticks kompilieren.

**GPL-Consumer-Vertrag (06.12.2026, geplant):** Gameplay Modifier nur über validierten Movement Profile-Vertrag; Mobility-Policy erst nach Owner-Freigabe.

**CORE Consumer-Ergänzung · 06.12.2026:** Movement Profile über typisierte Config/Schema Candidate-Validierung und safe publication anbinden, fachliche Movement-Werte und Match Compatibility bleiben MOV.

**Weitere Teilschritte**

- [ ] SRV · Movement Profile ist Teil des eingefrorenen Simulation Manifest; Zeiten in Sekunden authoren und kontrolliert in Ticks kompilieren. <!-- cbb421ff-c242-5404-8ae2-3b128ff86368 -->
- [ ] Gameplay Modifier nur über validierten Movement Profile-Vertrag; Mobility-Policy erst nach Owner-Freigabe. <!-- 337c69c8-b48d-5ba7-ba49-4e24f5a5683a -->
- [ ] Movement Profile über typisierte Config/Schema Candidate-Validierung und safe publication anbinden, fachliche Movement-Werte und Match Compatibility bleiben MOV. <!-- 752fae26-e0b7-573d-83d8-34ec568d061e -->

`baf0d5d9-a3b6-5feb-9a8c-1563647f905c` · `Novacore` · `movement` · `motor` · `MOV-09` · `aaa-plan`
<!-- Nexus bc1141a0-8fe9-5bc5-9db7-e0a71504fea4 | 2026-12-05T18:16:44.732Z | 2026-12-06T11:26:50.395Z -->

<a name="eng-fc60e4e4"></a>

## ENG · P1 | MOV-09 · Movement Events, Presentation Dedup und Animation-/Audio-Vertrag definieren

**Offen** · Priorität `mid` · Stufe 20 · [02 · NovaCore Engine · Roadmap & Architecture](../reference/Roadmap.md)

**Voraussetzungen**  [ENG · Generisches Movement Framework auf PHY Desired Motion / Resolved Collision aufbauen](#eng-d1d900a6) · [ENG · Deterministischen Movement Intent-/Transition-Resolver entwickeln](#eng-3abe4eb1) · [NEM · Kanonischen Movement State und vollständige Prediction Serialization migrieren](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/MOV.md#nem-9b0d04d7)

**Direkte Folgeaufgaben**  [STU · MOV-P10b · Movement Laboratory, Replay Timeline und Profile A/B in Diagnostics](../../studio/tasks/MOV.md#stu-cbbad4f3) · [NEM · Movement Production Acceptance mit Input-, Camera-, Match- und Owner-Gates abnehmen](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/MOV.md#nem-9c8f3d71) · [NEM · Autoritative Gameplay Event IDs und Prediction-/Feedback-Dedup integrieren](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/NET.md#nem-281b54ec) · [NEM · ANM-P02b · Logische Character Animation und tatsächliche Clip-Zeit zusammenführen](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/ANM.md#nem-df47d112) · [ENG · GPL-P08a · Typisierte Gameplay Result Events und immutable Commit Batches definieren](GPL.md#eng-d1c73144) · [ENG · AUD-P02a · Audio Event Request als typisierten Consumer gemeinsamer Gameplay-Events definieren](AUD.md#eng-edc58c6e) · [NEM · AUD-P02b · Lokalen Cue Mapper auf echte Event-Identitäten migrieren](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/AUD.md#nem-f58ae0fd) · [ENG · AUD-P07a · Gemeinsamen Surface-Audio-Contact-Vertrag definieren](AUD.md#eng-28b309d9) · [NEM · AUD-P07c · Movement-Abilities und kontinuierliche Surface Loops konsumieren](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/AUD.md#nem-39d645e1)

Bestand / Quellcode: MovementTech.hpp timer/flags, GameApp updateCharacterAnimation und audio onTick; Kamera berechnet eigene Landung. Replay kann dieselben Schritte neu ausführen.

Technische Umsetzung: Immutable MovementEvent(character,tick,seq,type,magnitude,surface,position), stable predicted/confirmed/corrected/cancelled IDs. Präsentation konsumiert getrennte History; Simulation ohne Assets. Game liefert HoloStep/Gravity Boots cues. Kein VFX/Audio aus Replay doppelt, keine Animation blockiert autoritative Steuerung.

Abnahme:

- [ ] MOV-T17: ack/replay derselben Jump/Slide/Wallrun events ohne Double-Trigger <!-- 5dbc6890-5bc3-50fa-91d0-ede4e1037bbc -->
- [ ] Confirmed Landing Event mit impact/surface, camera/audio/animation consumer <!-- a957ad8e-1417-5d3f-abc5-873a355cdd73 -->
- [ ] Cancellation/rollback und respawn epoch idempotent <!-- b8f1efe7-fd42-54df-b979-1dee631a1b8b -->
- [ ] Headless ohne Render/Audio gleiche Simulation <!-- 2d834681-488c-528e-b70d-3fb5f6c4dcd8 -->
- [ ] RND/Animation/Audio-Vertrag dokumentieren, keine parallele Effect-Registry <!-- f0cdca74-3f0b-58cf-9103-fdc39bc63469 -->

Abhängigkeiten: MOV-02 · Generisches Movement Framework auf PHY Desired Motion / Resolved Collision aufbauen; MOV-02 · Deterministischen Movement Intent-/Transition-Resolver entwickeln; MOV-09 · Kanonischen Movement State und vollständige Prediction Serialization migrieren

Status: geplant; kein neuer Implementierungs-/Build-/Hardware-Nachweis. Audit-Basis Engine b1d639714f68d0d472e1cf8e9c56786522a390ef / Nemisis 2abcee7e51987c221c7bb60c9b6f2874d54ce116 (05.12.2026).

NET-Integration (06.12.2026): NET-05/06: Gemeinsame MOV Event Identity als Grundlage für predicted/confirmed/corrected/cancelled Feedback und Remote Timeline.

**ANM Consumer-Ergänzung · 06.12.2026:** ANM: authored Sync Markers und notify ranges mit bestehenden Movement Event IDs und Prediction Dedup verbinden; Mantle cancellation≠complete; keine doppelte Audio-/FX-Event-History.

**GPL-Consumer-Vertrag (06.12.2026, geplant):** Gameplay Action-/Effect-Result an vorhandene MOV/NET Event Identity und Dedup anbinden.

**CORE Consumer-Ergänzung · 06.12.2026:** CORE bounded Event-/Snapshot-Queues nutzen; MOV/NET Gameplay-/Presentation Event Identity und Dedup bleiben kanonisch.

**AUD-Integration (06.12.2026; offen):** Footstep/Land/Ability Event ID, Side, Contact Surface, Intensity und Lifecycle an AUD übergeben; keine Cue-Dopplung.
Kanonische Audio-Consumer: ENG · P0 | AUD-01 · AUD-P02a · Audio Event Request als typisierten Consumer gemeinsamer Gameplay-Events definieren (Task edc58c6e-8f4d-5df5-b3c3-974364d7b6ab), NEM · P0 | AUD-01 · AUD-P02b · Lokalen Cue Mapper auf echte Event-Identitäten migrieren (Task f58ae0fd-56c6-598f-9c92-b6cbd96d6ea5), ENG · P1 | AUD-07 · AUD-P07a · Gemeinsamen Surface-Audio-Contact-Vertrag definieren (Task 28b309d9-ad80-5056-a5d8-3542293fdbc3), NEM · P1 | AUD-07 · AUD-P07c · Movement-Abilities und kontinuierliche Surface Loops konsumieren (Task 39d645e1-f83b-5a1d-976b-17917267b75b). Bestehende fachliche Ownership und Status unverändert; dies ist keine zusätzliche harte Voraussetzung für frühere Teilabnahmen.

**Weitere Teilschritte**

- [ ] NET-T17: Deduplizierung bei Reconciliation und mehreren Events zwischen Snapshots prüfen <!-- 3c8ff555-80a4-5532-b902-6cd4ed92a8cc -->
- [ ] ANM: authored Sync Markers und notify ranges mit bestehenden Movement Event IDs und Prediction Dedup verbinden; Mantle cancellation≠complete; keine doppelte Audio-/FX-Event-History. <!-- d68567a8-2ca9-5164-b19b-17f36f9f920f -->
- [ ] Gameplay Action-/Effect-Result an vorhandene MOV/NET Event Identity und Dedup anbinden. <!-- 7021d965-586c-5c36-92af-219a133da9ab -->
- [ ] CORE bounded Event-/Snapshot-Queues nutzen; MOV/NET Gameplay-/Presentation Event Identity und Dedup bleiben kanonisch. <!-- b1d72bf8-f8b6-596e-b24e-65e1016cd025 -->
- [ ] AUD-Integration: Footstep/Land/Ability Event ID, Side, Contact Surface, Intensity und Lifecycle an AUD übergeben; keine Cue-Dopplung. <!-- 8a05d463-3acf-59c9-821c-bae9a22332ce -->

`fc60e4e4-8fd1-5c84-b111-29e478620c5b` · `Novacore` · `movement` · `motor` · `MOV-09` · `aaa-plan`
<!-- Nexus 5f0de257-0891-5a65-9d6a-193e93d79819 | 2026-12-05T18:16:44.732Z | 2026-12-06T16:09:41.713Z -->
