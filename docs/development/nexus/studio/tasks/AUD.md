# NovaCore Studio · Audio

[Gemeinsame Integration](../../README.md) · [NovaCore Engine](../../engine/README.md) · [Nemisis](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/README.md) · [NovaCore Studio](../README.md)

6 Aufgaben · [Reihenfolge](../../ORDER.md) · [NovaCore Engine](../../engine/tasks/AUD.md) · [Nemisis](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/AUD.md)

| Aufgabe | Nexus | Stufe | Direkte Voraussetzungen |
| --- | --- | ---: | ---: |
| [AUD-11 · AUD-P10a · Sound Browser und Waveform Preview in bestehenden Content-Bereich integrieren](#stu-402cb1ef) | P1 · Offen | 32 | 6 |
| [AUD-11 · AUD-P10b · Sound Event Designer und Surface-/Action-Mapping authoren](#stu-0c25fcd6) | P1 · Offen | 33 | 6 |
| [AUD-11 · AUD-P10c · Mixer-, Attenuation- und Voice-Inspector in Studio integrieren](#stu-9861331c) | P1 · Offen | 33 | 4 |
| [AUD-11 · AUD-P10d · Acoustic Region-, Emitter- und Room-Authoring in World Workspace integrieren](#stu-b3a7c3d8) | P1 · Offen | 38 | 7 |
| [AUD-11 · AUD-P10e · Audio Diagnostics in bestehende Trace-/Memory-Ansichten einbinden](#stu-cabfb3db) | P1 · Offen | 34 | 4 |
| [AUD-12 · AUD-P10g · Audio Studio-to-Game-Roundtrip und native Owner-Abnahme durchführen](#stu-9c036666) | P0 · Offen | 42 | 7 |

<a name="stu-402cb1ef"></a>

## STU · P1 | AUD-11 · AUD-P10a · Sound Browser und Waveform Preview in bestehenden Content-Bereich integrieren

**Offen** · Priorität `mid` · Stufe 32 · [03 · NovaCore Studio · Development-Liste](../reference/Entwicklung.md)

**Voraussetzungen**  [STU · Content Import Wizard und transaktionalen Reimport integrieren](AST.md#stu-c12af618) · [STU · Asset Inspector, Dependency Viewer und Thumbnail-Cache ausbauen](AST.md#stu-7e7de28b) · [ENG · CORE-P09a · Stabile Component Schema IDs und Property Reflection Registry entwickeln](../../engine/tasks/CORE.md#eng-52df5ff5) · [ENG · AUD-P05c · Shared Audio-Clip-Cache und revisionssichere Leases anbinden](../../engine/tasks/AUD.md#eng-e78a0f0c) · [ENG · AUD-P05b · Bounded Audio Decoder und Offline-Cook-Rezepte entwickeln](../../engine/tasks/AUD.md#eng-b16f5a2b) · [ENG · AUD-P05h · Hierarchische Audio Busse und typisierten DSP Graph entwickeln](../../engine/tasks/AUD.md#eng-71b80897)

**Direkte Folgeaufgaben**  [STU · AUD-P10b · Sound Event Designer und Surface-/Action-Mapping authoren](#stu-0c25fcd6) · [STU · AUD-P10g · Audio Studio-to-Game-Roundtrip und native Owner-Abnahme durchführen](#stu-9c036666)

**Bestand / Quellcode:** Kein Audio Workspace in Editor-CMake nachgewiesen. Bestehende Content-/Diagnostics-Views erweitern.

**Technische Umsetzung:**

- AST SoundAsset Types und Provenance/Format/Memory/Revision im vorhandenen Browser anzeigen.
- Preview über dieselbe AudioEngine und eigene Preview Scope/Bus steuern.
- Waveform, Clipdauer, Loop Points und Peak aus tatsächlichen Assetdaten ableiten.
- Stop/Cancel bei Auswahlwechsel und Editor Shutdown testen.
- Invalid Import/Reimport und Save/Reopen mit tatsächlicher Audio Revision prüfen.

**Abnahme:** AUD-T29–30, T35: kein unabhängiger Studio-only Decoder oder Mixer.

**Abhängigkeiten:** STU · P1 | AST-09 · Content Import Wizard und transaktionalen Reimport integrieren · STU · P1 | AST-09 · Asset Inspector, Dependency Viewer und Thumbnail-Cache ausbauen · ENG · P1 | CORE-08 · CORE-P09a · Stabile Component Schema IDs und Property Reflection Registry entwickeln · ENG · P1 | AUD-04 · AUD-P05c · Shared Audio-Clip-Cache und revisionssichere Leases anbinden · ENG · P1 | AUD-04 · AUD-P05b · Bounded Audio Decoder und Offline-Cook-Rezepte entwickeln · ENG · P1 | AUD-05 · AUD-P05h · Hierarchische Audio Busse und typisierten DSP Graph entwickeln

**Quellen (Audit-Stand):** [`tools/world_editor/CMakeLists.txt`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/CMakeLists.txt) · [miniaudio Manual](https://miniaud.io/docs/manual/)

**Status:** geplant, keine neue Implementierung oder Abnahme. Audit 06.12.2026 · Engine `b1d639714f68d0d472e1cf8e9c56786522a390ef` · Game `2abcee7e51987c221c7bb60c9b6f2874d54ce116` · Game/UI-Pin `4957f2de14a10a8a49c74bc18d77e3904e5375bf`. Vor Umsetzung erneut abgleichen.

**STU-Integration · 07.12.2026:** Sound Browser/Waveform Preview verwendet cancellable revision-aware Preview Service und tatsächliche AUD/AST assets, keine zweite Audio Runtime.
Gemeinsame STU-Aufgabe: STU · P1 · STU-04 · STU-P04c · Cancellable Preview Request Service über AST und CORE aufbauen (native ID `30e0c0f1-0381-50f6-bfef-92f52a981f71`). Bestehender Fach-Scope und Status bleiben erhalten.

**Weitere Teilschritte**

- [ ] AST SoundAsset Types und Provenance/Format/Memory/Revision im vorhandenen Browser anzeigen <!-- 29ef20e6-123c-5aa6-8d9b-4c7bf0816f95 -->
- [ ] Preview über dieselbe AudioEngine und eigene Preview Scope/Bus steuern <!-- de497db4-1c58-5c0b-bd9f-750c5203f105 -->
- [ ] Waveform, Clipdauer, Loop Points und Peak aus tatsächlichen Assetdaten ableiten <!-- 252f9a26-f39d-5132-b50b-7afc111d08ef -->
- [ ] Stop/Cancel bei Auswahlwechsel und Editor Shutdown testen <!-- 20dd51dd-7cb8-593a-b184-c8e7e7afa340 -->
- [ ] Invalid Import/Reimport und Save/Reopen mit tatsächlicher Audio Revision prüfen <!-- aac25bd0-b9dd-5591-ac39-d603396f621b -->
- [ ] Sound Browser/Waveform Preview verwendet cancellable revision-aware Preview Service und tatsächliche AUD/AST assets, keine zweite Audio Runtime. <!-- f90d0349-0146-538d-ba35-bfadc1e691b7 -->

`402cb1ef-e134-5714-8a3d-73087c9ac61a` · `Novacore Studio` · `audio` · `AUD-11` · `aaa-plan`
<!-- Nexus 0ca6ffee-3a5d-57d0-a409-cda2861dd0fe | 2026-12-06T16:09:41.713Z | 2026-12-07T09:36:04.950Z -->

<a name="stu-0c25fcd6"></a>

## STU · P1 | AUD-11 · AUD-P10b · Sound Event Designer und Surface-/Action-Mapping authoren

**Offen** · Priorität `mid` · Stufe 33 · [03 · NovaCore Studio · Development-Liste](../reference/Entwicklung.md)

**Voraussetzungen**  [STU · ANM-P10b · Persistente Pose Library, Clip Timeline und Sync-/Event-Marker authoren](ANM.md#stu-068e3554) · [ENG · CORE-P09a · Stabile Component Schema IDs und Property Reflection Registry entwickeln](../../engine/tasks/CORE.md#eng-52df5ff5) · [ENG · AUD-P05a · SoundAsset- und SoundEvent-Schemas in AST integrieren](../../engine/tasks/AUD.md#eng-8f890544) · [ENG · AUD-P07a · Gemeinsamen Surface-Audio-Contact-Vertrag definieren](../../engine/tasks/AUD.md#eng-28b309d9) · [NEM · AUD-P07d · Equipment- und Action-Audio an gemeinsame ANM-/GPL-Timeline anbinden](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/AUD.md#nem-a1fe0df9) · [STU · AUD-P10a · Sound Browser und Waveform Preview in bestehenden Content-Bereich integrieren](#stu-402cb1ef)

**Direkte Folgeaufgaben**  [STU · AUD-P10d · Acoustic Region-, Emitter- und Room-Authoring in World Workspace integrieren](#stu-b3a7c3d8) · [STU · AUD-P10g · Audio Studio-to-Game-Roundtrip und native Owner-Abnahme durchführen](#stu-9c036666)

**Bestand / Quellcode:** SoundEvent Asset ist Zielvertrag; vorhandene Animation Timeline/Inspector erweitern.

**Technische Umsetzung:**

- Typisierte SoundEvent Definition mit Bus/Variants/Spatial/Profile/Parameters über CORE Schema bearbeiten.
- Surface- und Action-Marker-Referenzen zu ANM/GPL/PHY sichtbar machen.
- Unbekannte IDs, ungültige Graph-Zyklen und Parameter ablehnen.
- Undo/Redo und Save/Reopen mit AST Candidate Revision organisieren.
- Echtes Preview-/Game-Event mit derselben Definition und ID abspielen.

**Abnahme:** AUD-T23, T25, T35: authoring-to-runtime Parität.

**Abhängigkeiten:** STU · P1 | ANM-10 · ANM-P10b · Persistente Pose Library, Clip Timeline und Sync-/Event-Marker authoren · ENG · P1 | CORE-08 · CORE-P09a · Stabile Component Schema IDs und Property Reflection Registry entwickeln · ENG · P1 | AUD-04 · AUD-P05a · SoundAsset- und SoundEvent-Schemas in AST integrieren · ENG · P1 | AUD-07 · AUD-P07a · Gemeinsamen Surface-Audio-Contact-Vertrag definieren · NEM · P1 | AUD-07 · AUD-P07d · Equipment- und Action-Audio an gemeinsame ANM-/GPL-Timeline anbinden · STU · P1 | AUD-11 · AUD-P10a · Sound Browser und Waveform Preview in bestehenden Content-Bereich integrieren

**Quellen (Audit-Stand):** [`tools/world_editor/CMakeLists.txt`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/CMakeLists.txt) · [`game/include/nemisis/audio/GameAudio.hpp`](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/include/nemisis/audio/GameAudio.hpp)

**Status:** geplant, keine neue Implementierung oder Abnahme. Audit 06.12.2026 · Engine `b1d639714f68d0d472e1cf8e9c56786522a390ef` · Game `2abcee7e51987c221c7bb60c9b6f2874d54ce116` · Game/UI-Pin `4957f2de14a10a8a49c74bc18d77e3904e5375bf`. Vor Umsetzung erneut abgleichen.

**STU-Integration · 07.12.2026:** Sound Event/Surface/Action Authoring über gemeinsamen Document/Property/Graph UI-Vertrag und tatsächliche AUD evaluation; imported samples immutable.
Gemeinsame STU-Aufgabe: STU · P1 · STU-08 · STU-P07a · Wiederverwendbaren typisierten Studio Graph Canvas entwickeln (native ID `c3d984be-f205-55da-bf45-ec1678ee6665`). Bestehender Fach-Scope und Status bleiben erhalten.

**Weitere Teilschritte**

- [ ] Typisierte SoundEvent Definition mit Bus/Variants/Spatial/Profile/Parameters über CORE Schema bearbeiten <!-- 75aea6cc-7f5e-50b6-98a5-e3bb8462c8ef -->
- [ ] Surface- und Action-Marker-Referenzen zu ANM/GPL/PHY sichtbar machen <!-- 0b687862-a5b5-5d35-a12a-2b8eeef6a908 -->
- [ ] Unbekannte IDs, ungültige Graph-Zyklen und Parameter ablehnen <!-- ad17913f-d78d-584a-990a-cadda420ed4e -->
- [ ] Undo/Redo und Save/Reopen mit AST Candidate Revision organisieren <!-- 4b49d42e-10c6-5b46-9d6b-b0978d3303c8 -->
- [ ] Echtes Preview-/Game-Event mit derselben Definition und ID abspielen <!-- 9c2ae819-19de-5ef1-bdb9-8054283ce68d -->
- [ ] Sound Event/Surface/Action Authoring über gemeinsamen Document/Property/Graph UI-Vertrag und tatsächliche AUD evaluation; imported samples immutable. <!-- 6c87c67f-de00-5437-bef8-7b6cc3743637 -->

`0c25fcd6-9c11-5230-845b-67a508e40ea8` · `Novacore Studio` · `audio` · `AUD-11` · `aaa-plan`
<!-- Nexus 35923e0e-aad0-5796-9418-3127a06a59a0 | 2026-12-06T16:09:41.713Z | 2026-12-07T09:36:04.950Z -->

<a name="stu-9861331c"></a>

## STU · P1 | AUD-11 · AUD-P10c · Mixer-, Attenuation- und Voice-Inspector in Studio integrieren

**Offen** · Priorität `mid` · Stufe 33 · [03 · NovaCore Studio · Development-Liste](../reference/Entwicklung.md)

**Voraussetzungen**  [STU · CORE-P10e · Memory Inspector, Job Timeline und System Graph in Diagnostics integrieren](CORE.md#stu-5efcc7e3) · [ENG · AUD-P01c · Audio Trace, Mixer-Metriken und blockbasierte Echtzeit-Diagnostics bereitstellen](../../engine/tasks/AUD.md#eng-d23fe0df) · [ENG · AUD-P06b · Stereo Spatializer und validierte räumliche Sound Profiles entwickeln](../../engine/tasks/AUD.md#eng-4f4921e3) · [ENG · AUD-P05i · Master Processing, Metering und Dynamic-Range-Profile evaluieren](../../engine/tasks/AUD.md#eng-116a04d5)

**Direkte Folgeaufgaben**  [STU · AUD-P10e · Audio Diagnostics in bestehende Trace-/Memory-Ansichten einbinden](#stu-cabfb3db)

**Bestand / Quellcode:** Keine Audio-spezifischen Mixer Tools im untersuchten Editor-CMake.

**Technische Umsetzung:**

- Bus Tree, Gain/Mute/Send und DSP-Profile mit Schema-Validation anzeigen.
- Distance Curve und Stereo/HRTF Preview im sicheren eigenen Scope konfigurieren.
- Tatsächliche Physical/Virtual Voice Counts, Drop-Gründe und Metering anzeigen.
- Preview-Gain-Ramps und Graph-Publication an Blockgrenzen prüfen.
- Persistenz, Undo und Game-Consumer der Mixer-Definition testen.

**Abnahme:** AUD-T18–20, T32–35: tatsächliche Daten, keine dekorativen fiktiven Live-Werte.

**Abhängigkeiten:** STU · P1 | CORE-10 · CORE-P10e · Memory Inspector, Job Timeline und System Graph in Diagnostics integrieren · ENG · P1 | AUD-11 · AUD-P01c · Audio Trace, Mixer-Metriken und blockbasierte Echtzeit-Diagnostics bereitstellen · ENG · P1 | AUD-06 · AUD-P06b · Stereo Spatializer und validierte räumliche Sound Profiles entwickeln · ENG · P1 | AUD-05 · AUD-P05i · Master Processing, Metering und Dynamic-Range-Profile evaluieren

**Quellen (Audit-Stand):** [`tools/world_editor/CMakeLists.txt`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/CMakeLists.txt) · [miniaudio Manual](https://miniaud.io/docs/manual/)

**Status:** geplant, keine neue Implementierung oder Abnahme. Audit 06.12.2026 · Engine `b1d639714f68d0d472e1cf8e9c56786522a390ef` · Game `2abcee7e51987c221c7bb60c9b6f2874d54ce116` · Game/UI-Pin `4957f2de14a10a8a49c74bc18d77e3904e5375bf`. Vor Umsetzung erneut abgleichen.

**STU-Integration · 07.12.2026:** Mixer Inspector verwendet shared typed property controls, actual bus gain/meter/voice diagnostics und AUD block publication.
Gemeinsame STU-Aufgabe: STU · P1 · STU-03 · STU-P03d · Typisierten Property Editor an CORE Reflection und Document Commands anbinden (native ID `4445964b-e70a-535d-9736-9ff112d23610`). Bestehender Fach-Scope und Status bleiben erhalten.

**Weitere Teilschritte**

- [ ] Bus Tree, Gain/Mute/Send und DSP-Profile mit Schema-Validation anzeigen <!-- f94d6f0b-136c-5237-9586-5d505a5edc6a -->
- [ ] Distance Curve und Stereo/HRTF Preview im sicheren eigenen Scope konfigurieren <!-- 8b0ca47e-4656-5463-967a-63412d4f5617 -->
- [ ] Tatsächliche Physical/Virtual Voice Counts, Drop-Gründe und Metering anzeigen <!-- 060144c3-3d64-59ea-bad0-369cb39449c2 -->
- [ ] Preview-Gain-Ramps und Graph-Publication an Blockgrenzen prüfen <!-- 27ce5c42-d9da-51a1-a01b-3a813fa9b4a6 -->
- [ ] Persistenz, Undo und Game-Consumer der Mixer-Definition testen <!-- 71b91b4b-bcbf-5103-8621-edfa0d1a736b -->
- [ ] Mixer Inspector verwendet shared typed property controls, actual bus gain/meter/voice diagnostics und AUD block publication. <!-- b37926b2-ea91-5cb3-8461-d97d86800bff -->

`9861331c-a756-5725-bc02-0329f84694cd` · `Novacore Studio` · `audio` · `AUD-11` · `aaa-plan`
<!-- Nexus 8990d3fd-6c6a-5730-a74c-e2f2d0b3040a | 2026-12-06T16:09:41.713Z | 2026-12-07T09:36:04.950Z -->

<a name="stu-b3a7c3d8"></a>

## STU · P1 | AUD-11 · AUD-P10d · Acoustic Region-, Emitter- und Room-Authoring in World Workspace integrieren

**Offen** · Priorität `mid` · Stufe 38 · [03 · NovaCore Studio · Development-Liste](../reference/Entwicklung.md)

**Voraussetzungen**  [STU · WLD-P06g · World Cell-, Cook- und Residency-Inspector in Diagnostics integrieren](WLD.md#stu-2e7c0d73) · [STU · WLD-P08g · Environment-, Light- und Surface-Regions in bestehende World-Inspector-Panels integrieren](WLD.md#stu-72c532ca) · [STU · WLD-P10a · Abgestufte World Validation und Preview Snapshot Playtest bereitstellen](WLD.md#stu-1bc03887) · [ENG · AUD-P08c · Acoustic Rooms, Portals und Reverb Sends integrieren](../../engine/tasks/AUD.md#eng-a38439a8) · [ENG · AUD-P09b · Audio Environment Regions und World Cell Residency anbinden](../../engine/tasks/AUD.md#eng-b1f52599) · [ENG · AUD-P08b · Budgetierte Direct Sound-/Occlusion-Queries außerhalb des Audio-Pfads entwickeln](../../engine/tasks/AUD.md#eng-de2be121) · [STU · AUD-P10b · Sound Event Designer und Surface-/Action-Mapping authoren](#stu-0c25fcd6)

**Direkte Folgeaufgaben**  [STU · AUD-P10g · Audio Studio-to-Game-Roundtrip und native Owner-Abnahme durchführen](#stu-9c036666)

**Bestand / Quellcode:** Bestehender World Workspace und geplante WLD Region-/Room-Verträge bleiben kanonisch.

**Technische Umsetzung:**

- Emitter, AcousticMaterial, Room, Portal und Ambience Region über World Inspector konfigurieren.
- Akustische Geometry separat von Physics Collision visualisieren.
- Listener Preview, Türzustand und tatsächliche Reverb/Direct Results anzeigen.
- Bake/Probe-Revision und Residency-Diagnostics bei optionalem SDK-Pilot anbinden.
- World Save/Reopen und tatsächlichen Playtest mit validierten Audio Definitions prüfen.

**Abnahme:** AUD-T26–28, T35: World-/Audio-Revisionen konsistent, kein eigener Studio-Acoustic-Solver.

**Abhängigkeiten:** STU · P1 | WLD-10 · WLD-P06g · World Cell-, Cook- und Residency-Inspector in Diagnostics integrieren · STU · P1 | WLD-10 · WLD-P08g · Environment-, Light- und Surface-Regions in bestehende World-Inspector-Panels integrieren · STU · P0 | WLD-10 · WLD-P10a · Abgestufte World Validation und Preview Snapshot Playtest bereitstellen · ENG · P1 | AUD-08 · AUD-P08c · Acoustic Rooms, Portals und Reverb Sends integrieren · ENG · P1 | AUD-09 · AUD-P09b · Audio Environment Regions und World Cell Residency anbinden · ENG · P1 | AUD-08 · AUD-P08b · Budgetierte Direct Sound-/Occlusion-Queries außerhalb des Audio-Pfads entwickeln · STU · P1 | AUD-11 · AUD-P10b · Sound Event Designer und Surface-/Action-Mapping authoren

**Quellen (Audit-Stand):** [`tools/world_editor/CMakeLists.txt`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/CMakeLists.txt) · [Steam Audio C API](https://valvesoftware.github.io/steam-audio/doc/capi/)

**Status:** geplant, keine neue Implementierung oder Abnahme. Audit 06.12.2026 · Engine `b1d639714f68d0d472e1cf8e9c56786522a390ef` · Game `2abcee7e51987c221c7bb60c9b6f2874d54ce116` · Game/UI-Pin `4957f2de14a10a8a49c74bc18d77e3904e5375bf`. Vor Umsetzung erneut abgleichen.

**STU-Integration · 07.12.2026:** Acoustic Regions/Emitters/Rooms über gemeinsame World Documents, Preview World und echte AUD/PHY/WLD contracts authoren.
Gemeinsame STU-Aufgabe: STU · P1 · STU-06 · STU-P05a · Gemeinsamen World-/Content-Authoring-Workflow als integrierten Slice abnehmen (native ID `927c54c5-1aa8-52dc-a8d8-b4da116d419f`). Bestehender Fach-Scope und Status bleiben erhalten.

**Weitere Teilschritte**

- [ ] Emitter, AcousticMaterial, Room, Portal und Ambience Region über World Inspector konfigurieren <!-- 20c614ac-0412-5bb9-b904-d736a4044c7a -->
- [ ] Akustische Geometry separat von Physics Collision visualisieren <!-- 244c21a5-5984-503d-b78a-30b7a0b2480a -->
- [ ] Listener Preview, Türzustand und tatsächliche Reverb/Direct Results anzeigen <!-- 9266c7dc-d846-56ba-951f-0da0b107b3f3 -->
- [ ] Bake/Probe-Revision und Residency-Diagnostics bei optionalem SDK-Pilot anbinden <!-- 54d02b96-1d3b-5851-982f-4aa8def66885 -->
- [ ] World Save/Reopen und tatsächlichen Playtest mit validierten Audio Definitions prüfen <!-- 05b8dade-6349-5140-aee4-9163b7db6abb -->
- [ ] Acoustic Regions/Emitters/Rooms über gemeinsame World Documents, Preview World und echte AUD/PHY/WLD contracts authoren. <!-- 84027c99-d3ec-51ff-bfd4-c4d87acaf034 -->

`b3a7c3d8-5279-524a-899b-55f806e5ddf2` · `Novacore Studio` · `audio` · `AUD-11` · `aaa-plan`
<!-- Nexus d0bc569e-20bd-5867-b9f6-f7c6897b81b6 | 2026-12-06T16:09:41.713Z | 2026-12-07T09:36:04.950Z -->

<a name="stu-cabfb3db"></a>

## STU · P1 | AUD-11 · AUD-P10e · Audio Diagnostics in bestehende Trace-/Memory-Ansichten einbinden

**Offen** · Priorität `mid` · Stufe 34 · [03 · NovaCore Studio · Development-Liste](../reference/Entwicklung.md)

**Voraussetzungen**  [STU · CORE-P10e · Memory Inspector, Job Timeline und System Graph in Diagnostics integrieren](CORE.md#stu-5efcc7e3) · [ENG · CORE-P10b · Gemeinsame Trace-/Metrics-API und CPU Critical Path messen](../../engine/tasks/CORE.md#eng-1fb8628e) · [ENG · AUD-P01c · Audio Trace, Mixer-Metriken und blockbasierte Echtzeit-Diagnostics bereitstellen](../../engine/tasks/AUD.md#eng-d23fe0df) · [STU · AUD-P10c · Mixer-, Attenuation- und Voice-Inspector in Studio integrieren](#stu-9861331c)

**Direkte Folgeaufgaben**  [STU · AUD-P10g · Audio Studio-to-Game-Roundtrip und native Owner-Abnahme durchführen](#stu-9c036666)

**Bestand / Quellcode:** Audio_queued ist nur Queue Acceptance; Editor besitzt bereits Diagnostics Workspace.

**Technische Umsetzung:**

- Event Timeline mit Source/Life und scheduled sample time anzeigen.
- Device State/Block Size, Voice Pools, Queue High-Water und Underruns darstellen.
- CPU/DSP/Acoustic/Decode und Memory getrennt anzeigen.
- Trace Export mit exakten Revisions- und Hardwaredaten integrieren.
- Unverfügbare Messdaten ausdrücklich als nicht gemessen markieren.

**Abnahme:** AUD-T34–35: Diagnostics bis zur zuständigen Runtime-Phase nachvollziehbar.

**Abhängigkeiten:** STU · P1 | CORE-10 · CORE-P10e · Memory Inspector, Job Timeline und System Graph in Diagnostics integrieren · ENG · P1 | CORE-10 · CORE-P10b · Gemeinsame Trace-/Metrics-API und CPU Critical Path messen · ENG · P1 | AUD-11 · AUD-P01c · Audio Trace, Mixer-Metriken und blockbasierte Echtzeit-Diagnostics bereitstellen · STU · P1 | AUD-11 · AUD-P10c · Mixer-, Attenuation- und Voice-Inspector in Studio integrieren

**Quellen (Audit-Stand):** [`tools/world_editor/CMakeLists.txt`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/CMakeLists.txt) · [`game/src/net/GameAppMatch.cpp`](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/net/GameAppMatch.cpp)

**Status:** geplant, keine neue Implementierung oder Abnahme. Audit 06.12.2026 · Engine `b1d639714f68d0d472e1cf8e9c56786522a390ef` · Game `2abcee7e51987c221c7bb60c9b6f2874d54ce116` · Game/UI-Pin `4957f2de14a10a8a49c74bc18d77e3904e5375bf`. Vor Umsetzung erneut abgleichen.

**STU-Integration · 07.12.2026:** Audio metrics (device/voice/queue/DSP/underrun) an kontinuierliche source-namespaced Trace/Diagnostics UI; queue accepted ≠ hörbar.
Gemeinsame STU-Aufgabe: STU · P1 · STU-10 · STU-P09a · Workspace-unabhängigen Diagnostics Capture und Source-Identität integrieren (native ID `fc29c453-9325-56dc-9186-fb07b9619899`). Bestehender Fach-Scope und Status bleiben erhalten.

**Weitere Teilschritte**

- [ ] Event Timeline mit Source/Life und scheduled sample time anzeigen <!-- dadb5070-b57d-5168-a3df-1196e0ef734f -->
- [ ] Device State/Block Size, Voice Pools, Queue High-Water und Underruns darstellen <!-- 3e0307c2-eb3e-5f2f-8a04-62374cf6da94 -->
- [ ] CPU/DSP/Acoustic/Decode und Memory getrennt anzeigen <!-- 43375aeb-c547-5b26-916d-e8914797370e -->
- [ ] Trace Export mit exakten Revisions- und Hardwaredaten integrieren <!-- ccf1a200-ef83-5995-8b42-f44b6c37a4ab -->
- [ ] Unverfügbare Messdaten ausdrücklich als nicht gemessen markieren <!-- 5d64274e-5ca3-5881-9458-77a208045d86 -->
- [ ] Audio metrics (device/voice/queue/DSP/underrun) an kontinuierliche source-namespaced Trace/Diagnostics UI; queue accepted ≠ hörbar. <!-- 0fabf69f-8da9-5ddf-bf4d-1a64efa8eb2b -->

`cabfb3db-a793-506f-959b-a302d56d9393` · `Novacore Studio` · `audio` · `AUD-11` · `aaa-plan`
<!-- Nexus e2d99e85-4322-5553-82cb-9c6aa956416b | 2026-12-06T16:09:41.713Z | 2026-12-07T09:36:04.950Z -->

<a name="stu-9c036666"></a>

## STU · P0 | AUD-12 · AUD-P10g · Audio Studio-to-Game-Roundtrip und native Owner-Abnahme durchführen

**Offen** · Priorität `high` · Stufe 42 · [03 · NovaCore Studio · Development-Liste](../reference/Entwicklung.md)

**Voraussetzungen**  [STU · Native Owner-/HiDPI-Abnahme durchführen](BASE.md#stu-01348655) · [STU · WLD-P10c · World Studio-to-Game-to-Server Roundtrip und Owner-Abnahme durchführen](WLD.md#stu-f389b34c) · [STU · AUD-P10a · Sound Browser und Waveform Preview in bestehenden Content-Bereich integrieren](#stu-402cb1ef) · [STU · AUD-P10b · Sound Event Designer und Surface-/Action-Mapping authoren](#stu-0c25fcd6) · [STU · AUD-P10d · Acoustic Region-, Emitter- und Room-Authoring in World Workspace integrieren](#stu-b3a7c3d8) · [STU · AUD-P10e · Audio Diagnostics in bestehende Trace-/Memory-Ansichten einbinden](#stu-cabfb3db) · [NEM · AUD-P10f · Nemisis 6v6 Spatial-/Movement-Audio und Consumer-Abnahme durchführen](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/AUD.md#nem-253bc594)

**Direkte Folgeaufgaben**  [STU · STU-P10e · Gemeinsame Studio Production Acceptance über tatsächliche Workflows durchführen](STU.md#stu-6b57d20b)

**Bestand / Quellcode:** Native Studio Roundtrip war separat fehlgeschlagen (Editor exited before construction); kein nachgewiesener Audio-Roundtrip.

**Technische Umsetzung:**

- Bestehenden nativen Roundtrip-Blocker mit kanonischen Studio-Tasks klären.
- Sound importieren, Event/Surface/Bus/Spatial Profile und World Emitter authoren.
- Save/Reopen, Cook und tatsächlichen Playtest über identische Runtime durchführen.
- Preview und Spiel per Event-Trace, Asset Revision und physischer Wiedergabe vergleichen.
- Native Windows/Linux, HiDPI, Device-Lifetime, Undo und Owner-Gate dokumentieren.

**Abnahme:** AUD-T35–36: kein grünes UI-/Hardware-Gate allein durch statische Workspace-Validierung.

**Abhängigkeiten:** STU · P0 | Native Owner-/HiDPI-Abnahme durchführen · STU · P0 | WLD-12 · WLD-P10c · World Studio-to-Game-to-Server Roundtrip und Owner-Abnahme durchführen · STU · P1 | AUD-11 · AUD-P10a · Sound Browser und Waveform Preview in bestehenden Content-Bereich integrieren · STU · P1 | AUD-11 · AUD-P10b · Sound Event Designer und Surface-/Action-Mapping authoren · STU · P1 | AUD-11 · AUD-P10d · Acoustic Region-, Emitter- und Room-Authoring in World Workspace integrieren · STU · P1 | AUD-11 · AUD-P10e · Audio Diagnostics in bestehende Trace-/Memory-Ansichten einbinden · NEM · P0 | AUD-12 · AUD-P10f · Nemisis 6v6 Spatial-/Movement-Audio und Consumer-Abnahme durchführen

**Quellen (Audit-Stand):** [`tools/world_editor/CMakeLists.txt`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/CMakeLists.txt) · [`CMakeLists.txt`](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/CMakeLists.txt) · [CI Ubuntu Job 145109750763](https://github.com/YoungJibbit95/Nemisis/actions/runs/47352905805/job/145109750763) · [CI Windows Job 145109750548](https://github.com/YoungJibbit95/Nemisis/actions/runs/47352905805/job/145109750548)

**Status:** geplant, keine neue Implementierung oder Abnahme. Audit 06.12.2026 · Engine `b1d639714f68d0d472e1cf8e9c56786522a390ef` · Game `2abcee7e51987c221c7bb60c9b6f2874d54ce116` · Game/UI-Pin `4957f2de14a10a8a49c74bc18d77e3904e5375bf`. Vor Umsetzung erneut abgleichen.

**STU-Integration · 07.12.2026:** AUD Studio-to-Game Roundtrip als kanonisches Domain-Gate; shared Documents/Playtest und separate physische Hör-/Owner-Evidenz im STU-G06/G08.
Gemeinsame STU-Aufgabe: STU · P0 · STU-12 · STU-P10e · Gemeinsame Studio Production Acceptance über tatsächliche Workflows durchführen (native ID `6b57d20b-0df5-52d0-b37f-bd20da56d5a3`). Bestehender Fach-Scope und Status bleiben erhalten.

**Weitere Teilschritte**

- [ ] Bestehenden nativen Roundtrip-Blocker mit kanonischen Studio-Tasks klären <!-- 1ce18c01-c698-562d-9faf-ad6b70ea35ca -->
- [ ] Sound importieren, Event/Surface/Bus/Spatial Profile und World Emitter authoren <!-- 90d3add3-dfc8-5208-9ada-92fe5b71a110 -->
- [ ] Save/Reopen, Cook und tatsächlichen Playtest über identische Runtime durchführen <!-- 808ab3fb-e992-59d2-9f65-b2f8a450cf68 -->
- [ ] Preview und Spiel per Event-Trace, Asset Revision und physischer Wiedergabe vergleichen <!-- b8ebeff9-d1b8-5e52-a2d7-2830aa425afe -->
- [ ] Native Windows/Linux, HiDPI, Device-Lifetime, Undo und Owner-Gate dokumentieren <!-- 26ef41d5-cbaf-5a08-a8b7-973c60179fdd -->
- [ ] AUD Studio-to-Game Roundtrip als kanonisches Domain-Gate; shared Documents/Playtest und separate physische Hör-/Owner-Evidenz im STU-G06/G08. <!-- 02ca7adb-63b2-5808-acb6-cea76730b0ee -->

`9c036666-faaa-5f28-a306-4bba3883f090` · `Novacore Studio` · `audio` · `AUD-12` · `aaa-plan`
<!-- Nexus 4aa5e047-1dd3-573d-ba2d-6f4b4d27777d | 2026-12-06T16:09:41.713Z | 2026-12-07T09:36:04.950Z -->
