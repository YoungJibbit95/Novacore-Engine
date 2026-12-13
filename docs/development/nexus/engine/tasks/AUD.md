# NovaCore Engine · Audio

[Gemeinsame Integration](../../README.md) · [NovaCore Engine](../README.md) · [Nemisis](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/README.md) · [NovaCore Studio](../../studio/README.md)

29 Aufgaben · [Reihenfolge](../../ORDER.md) · [Nemisis](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/AUD.md) · [NovaCore Studio](../../studio/tasks/AUD.md)

| Aufgabe | Nexus | Stufe | Direkte Voraussetzungen |
| --- | --- | ---: | ---: |
| [AUD-00 · AUD-P01a · AudioOutput-Baseline und Offline-/Device-Diagnostik erfassen](#eng-45c1446c) | P0 · Offen | 1 | 0 |
| [AUD-01 · AUD-P03a · Bestehenden SDL-Voice-Pfad gegen falsche Idle-Erkennung und harte Preemption absichern](#eng-e14bd59e) | P0 · Offen | 2 | 1 |
| [AUD-01 · AUD-P02a · Audio Event Request als typisierten Consumer gemeinsamer Gameplay-Events definieren](#eng-edc58c6e) | P0 · Offen | 25 | 5 |
| [AUD-01 · AUD-P04a · Device Failure und sicheren SDL-Startup-/Shutdown-Vertrag härten](#eng-6fe64d77) | P0 · Offen | 2 | 1 |
| [AUD-02 · AUD-P03b · SDL-Referenz und miniaudio-Backend-Piloten vergleichen](#eng-db361d92) | P0 · Offen | 8 | 3 |
| [AUD-02 · AUD-P03c · Allgemeine AudioEngine-Fassade und Null-/Offline-Backend bereitstellen](#eng-9ef30fbf) | P0 · Offen | 26 | 5 |
| [AUD-03 · AUD-P04b · Sample Clock und blockgenaues Audio Scheduling entwickeln](#eng-6f69b357) | P0 · Offen | 27 | 4 |
| [AUD-03 · AUD-P04c · Bounded Audio Command Queue und Echtzeit-Ownership umsetzen](#eng-0e6f016a) | P0 · Offen | 28 | 5 |
| [AUD-03 · AUD-P04d · Audio Device State Machine und Formatwechsel im neuen Backend integrieren](#eng-96bee80a) | P0 · Offen | 29 | 4 |
| [AUD-04 · AUD-P05a · SoundAsset- und SoundEvent-Schemas in AST integrieren](#eng-8f890544) | P1 · Offen | 27 | 8 |
| [AUD-04 · AUD-P05b · Bounded Audio Decoder und Offline-Cook-Rezepte entwickeln](#eng-b16f5a2b) | P1 · Offen | 28 | 6 |
| [AUD-04 · AUD-P05c · Shared Audio-Clip-Cache und revisionssichere Leases anbinden](#eng-e78a0f0c) | P1 · Offen | 29 | 7 |
| [AUD-05 · AUD-P05e · Generational Voice Handles und vollständigen Playback-Lifecycle implementieren](#eng-ce4abf24) | P1 · Offen | 30 | 4 |
| [AUD-05 · AUD-P05f · Voice Admission, Concurrency Groups und kontrolliertes Stealing entwickeln](#eng-5fc1c954) | P1 · Offen | 31 | 2 |
| [AUD-05 · AUD-P05g · Logische Sound Instances und Virtualized Loop Playback entwickeln](#eng-5cb17e29) | P1 · Offen | 32 | 1 |
| [AUD-05 · AUD-P05h · Hierarchische Audio Busse und typisierten DSP Graph entwickeln](#eng-71b80897) | P1 · Offen | 31 | 3 |
| [AUD-05 · AUD-P05i · Master Processing, Metering und Dynamic-Range-Profile evaluieren](#eng-116a04d5) | P1 · Offen | 32 | 2 |
| [AUD-06 · AUD-P06a · Listener-/Emitter-Handles und Coordinate Adapter definieren](#eng-6347fb28) | P1 · Offen | 29 | 4 |
| [AUD-06 · AUD-P06b · Stereo Spatializer und validierte räumliche Sound Profiles entwickeln](#eng-4f4921e3) | P1 · Offen | 32 | 3 |
| [AUD-06 · AUD-P06c · Optionalen HRTF-Spatializer mit Steam Audio evaluieren](#eng-c84a83fb) | P1 · Offen | 33 | 5 |
| [AUD-07 · AUD-P07a · Gemeinsamen Surface-Audio-Contact-Vertrag definieren](#eng-28b309d9) | P1 · Offen | 30 | 7 |
| [AUD-08 · AUD-P08a · Akustische Material- und Geometry-Policies im World Contract ergänzen](#eng-0f13a5fb) | P1 · Offen | 31 | 6 |
| [AUD-08 · AUD-P08b · Budgetierte Direct Sound-/Occlusion-Queries außerhalb des Audio-Pfads entwickeln](#eng-de2be121) | P1 · Offen | 33 | 7 |
| [AUD-08 · AUD-P08c · Acoustic Rooms, Portals und Reverb Sends integrieren](#eng-a38439a8) | P1 · Offen | 35 | 5 |
| [AUD-08 · AUD-P08d · Steam Audio Acoustic Bake und versionierte Probe Cells evaluieren](#eng-67984852) | P2 · Offen | 36 | 6 |
| [AUD-09 · AUD-P09a · Bounded Audio Streaming und Decoder Ring Buffers integrieren](#eng-d7425744) | P1 · Offen | 36 | 8 |
| [AUD-09 · AUD-P09b · Audio Environment Regions und World Cell Residency anbinden](#eng-b1f52599) | P1 · Offen | 37 | 6 |
| [AUD-11 · AUD-P01c · Audio Trace, Mixer-Metriken und blockbasierte Echtzeit-Diagnostics bereitstellen](#eng-d23fe0df) | P1 · Offen | 32 | 5 |
| [AUD-12 · AUD-P01d · Audio Engine Contract-, Device- und Real-time-Soak-Gates abnehmen](#eng-0ddfb433) | P0 · Offen | 37 | 10 |

<a name="eng-45c1446c"></a>

## ENG · P0 | AUD-00 · AUD-P01a · AudioOutput-Baseline und Offline-/Device-Diagnostik erfassen

**Offen** · Priorität `high` · Stufe 1 · [02 · NovaCore Engine · Development-Liste](../reference/Entwicklung.md)

**Voraussetzungen**  Keine eingetragen

**Direkte Folgeaufgaben**  [NEM · AUD-P01b · Lokale und Match-Audio-Cues und Replay-Differenzen inventarisieren](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/AUD.md#nem-d40a32e9) · [ENG · AUD-P03a · Bestehenden SDL-Voice-Pfad gegen falsche Idle-Erkennung und harte Preemption absichern](#eng-e14bd59e) · [ENG · AUD-P04a · Device Failure und sicheren SDL-Startup-/Shutdown-Vertrag härten](#eng-6fe64d77) · [ENG · AUD-P03b · SDL-Referenz und miniaudio-Backend-Piloten vergleichen](#eng-db361d92) · [ENG · AUD-P01d · Audio Engine Contract-, Device- und Real-time-Soak-Gates abnehmen](#eng-0ddfb433)

**Bestand / Quellcode:** AudioOutput: 24 kHz S16 Mono, vier SDL-Streams, 1 s Limit, Gain 0,2375. CTest ruft --device nicht auf.

**Technische Umsetzung:**

- Audio-ABI, SDL-Buildoptionen, tatsächliches Deviceformat und Headless-Pfad erfassen.
- 12 Referenzclips mit Samplezahl, Peak, Hash und Fade-Grenzen als Same-Build-Fixtures sichern.
- CTest-Contract und separaten --device-Smoke als getrennte Lanes ausweisen.
- Queue Acceptance, Input/Output-Buffer und physische Loopback-Latenz getrennt messen.
- Trace mit Engine-, Game-, Consumer-Pin und Hardwareprofil archivieren.

**Abnahme:** AUD-T01–05, T06–08: Baseline reproduzierbar, keine behauptete Hardwareabnahme aus Headless-CI.

**Abhängigkeiten:** Keine neue technische Voraussetzung; zuerst Baseline erfassen.

**Quellen (Audit-Stand):** [`engine/src/platform/AudioOutput.cpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/platform/AudioOutput.cpp) · [`engine/include/novacore/platform/AudioOutput.hpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/include/novacore/platform/AudioOutput.hpp) · [`tests/game_audio_tests.cpp`](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/tests/game_audio_tests.cpp) · [`CMakeLists.txt`](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/CMakeLists.txt) · [CI Ubuntu Job 145109750763](https://github.com/YoungJibbit95/Nemisis/actions/runs/47352905805/job/145109750763) · [CI Windows Job 145109750548](https://github.com/YoungJibbit95/Nemisis/actions/runs/47352905805/job/145109750548)

**Status:** geplant, keine neue Implementierung oder Abnahme. Audit 06.12.2026 · Engine `b1d639714f68d0d472e1cf8e9c56786522a390ef` · Game `2abcee7e51987c221c7bb60c9b6f2874d54ce116` · Game/UI-Pin `4957f2de14a10a8a49c74bc18d77e3904e5375bf`. Vor Umsetzung erneut abgleichen.

**Weitere Teilschritte**

- [ ] Audio-ABI, SDL-Buildoptionen, tatsächliches Deviceformat und Headless-Pfad erfassen <!-- 2ea8ed18-38de-5689-aef8-e7734de6153d -->
- [ ] 12 Referenzclips mit Samplezahl, Peak, Hash und Fade-Grenzen als Same-Build-Fixtures sichern <!-- 5a65030c-2a35-599b-bdd0-b4ae9de3fccf -->
- [ ] CTest-Contract und separaten --device-Smoke als getrennte Lanes ausweisen <!-- 83e2f635-ed2f-5919-bafc-a4246f1ac327 -->
- [ ] Queue Acceptance, Input/Output-Buffer und physische Loopback-Latenz getrennt messen <!-- c588de33-1ec1-5fe6-8c96-e09f401b86ae -->
- [ ] Trace mit Engine-, Game-, Consumer-Pin und Hardwareprofil archivieren <!-- f7f0cfe4-1c5e-5b9b-b353-a74799b7c92b -->

`45c1446c-347a-539f-93e2-dab8d0f02959` · `Novacore` · `audio` · `AUD-00` · `aaa-plan`
<!-- Nexus 8df32e5b-f0c7-5f88-9780-931f664b05bd | 2026-12-06T16:09:41.713Z | 2026-12-06T16:09:41.713Z -->

<a name="eng-e14bd59e"></a>

## ENG · P0 | AUD-01 · AUD-P03a · Bestehenden SDL-Voice-Pfad gegen falsche Idle-Erkennung und harte Preemption absichern

**Offen** · Priorität `high` · Stufe 2 · [02 · NovaCore Engine · Development-Liste](../reference/Entwicklung.md)

**Voraussetzungen**  [ENG · AUD-P01a · AudioOutput-Baseline und Offline-/Device-Diagnostik erfassen](#eng-45c1446c)

**Direkte Folgeaufgaben**  [ENG · AUD-P03b · SDL-Referenz und miniaudio-Backend-Piloten vergleichen](#eng-db361d92) · [ENG · AUD-P05f · Voice Admission, Concurrency Groups und kontrolliertes Stealing entwickeln](#eng-5fc1c954)

**Bestand / Quellcode:** SDL_GetAudioStreamQueued zählt Input Bytes, nicht physische Completion; gleiche Priorität wird bei voller Queue abgelehnt.

**Technische Umsetzung:**

- Input-/Output-Queue-Semantik und physische Completion getrennt dokumentieren.
- Reproduzierbaren Saturation-/Equal-Priority-Test mit kontrolliertem Backend erstellen.
- Legacy Selection deterministisch machen und kontrollierte Übergangspolitik spezifizieren.
- Drop/Preempt/DeviceFailure getrennt ausgeben und abruptes Clear in Referenztests sichtbar machen.
- Bestehenden AudioOutput-Vertrag als Fallback erhalten bis neuer Mixer abgenommen ist.

**Abnahme:** AUD-T06–09: klare Admission-Resultate, keine falsche Behauptung über hörbares Ende.

**Abhängigkeiten:** ENG · P0 | AUD-00 · AUD-P01a · AudioOutput-Baseline und Offline-/Device-Diagnostik erfassen

**Quellen (Audit-Stand):** [`engine/src/platform/AudioOutput.cpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/platform/AudioOutput.cpp) · [`engine/include/novacore/platform/AudioOutput.hpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/include/novacore/platform/AudioOutput.hpp) · [SDL_GetAudioStreamQueued](https://wiki.libsdl.org/SDL3/SDL_GetAudioStreamQueued) · [SDL_ClearAudioStream](https://wiki.libsdl.org/SDL3/SDL_ClearAudioStream) · [`tests/game_audio_tests.cpp`](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/tests/game_audio_tests.cpp)

**Status:** geplant, keine neue Implementierung oder Abnahme. Audit 06.12.2026 · Engine `b1d639714f68d0d472e1cf8e9c56786522a390ef` · Game `2abcee7e51987c221c7bb60c9b6f2874d54ce116` · Game/UI-Pin `4957f2de14a10a8a49c74bc18d77e3904e5375bf`. Vor Umsetzung erneut abgleichen.

**Weitere Teilschritte**

- [ ] Input-/Output-Queue-Semantik und physische Completion getrennt dokumentieren <!-- 1e84712e-7c81-5503-a550-bdb7b83c70a9 -->
- [ ] Reproduzierbaren Saturation-/Equal-Priority-Test mit kontrolliertem Backend erstellen <!-- a4ec41f9-4686-5f62-8017-80b6924af86d -->
- [ ] Legacy Selection deterministisch machen und kontrollierte Übergangspolitik spezifizieren <!-- 597a496e-fdc3-5156-bafe-68ec08751c81 -->
- [ ] Drop/Preempt/DeviceFailure getrennt ausgeben und abruptes Clear in Referenztests sichtbar machen <!-- 6d6948f9-c5f7-5ffd-86d1-af34659b505b -->
- [ ] Bestehenden AudioOutput-Vertrag als Fallback erhalten bis neuer Mixer abgenommen ist <!-- b1d791a7-7a0e-5d1e-84a2-0265a0374562 -->

`e14bd59e-8b5d-5468-aa1d-82baf5bfebb5` · `Novacore` · `audio` · `AUD-01` · `aaa-plan`
<!-- Nexus 3d2e091f-f4b6-5a61-a945-f848773ac672 | 2026-12-06T16:09:41.713Z | 2026-12-06T16:09:41.713Z -->

<a name="eng-edc58c6e"></a>

## ENG · P0 | AUD-01 · AUD-P02a · Audio Event Request als typisierten Consumer gemeinsamer Gameplay-Events definieren

**Offen** · Priorität `high` · Stufe 25 · [02 · NovaCore Engine · Development-Liste](../reference/Entwicklung.md)

**Voraussetzungen**  [ENG · Movement Events, Presentation Dedup und Animation-/Audio-Vertrag definieren](MOV.md#eng-fc60e4e4) · [NEM · Autoritative Gameplay Event IDs und Prediction-/Feedback-Dedup integrieren](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/NET.md#nem-281b54ec) · [ENG · GPL-P08a · Typisierte Gameplay Result Events und immutable Commit Batches definieren](GPL.md#eng-d1c73144) · [ENG · GPL-P03c · Character-Archetype, Possession und Life-Generation-Vertrag schneiden](GPL.md#eng-8652600d) · [NEM · AUD-P01b · Lokale und Match-Audio-Cues und Replay-Differenzen inventarisieren](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/AUD.md#nem-d40a32e9)

**Direkte Folgeaufgaben**  [NEM · AUD-P02b · Lokalen Cue Mapper auf echte Event-Identitäten migrieren](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/AUD.md#nem-f58ae0fd) · [NEM · AUD-P02c · Match-Audio von Counter-Differenzen auf tatsächliche neue Presentation-Events umstellen](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/AUD.md#nem-3c13ef57) · [NEM · AUD-P02d · Audio-World-/Life-Reset und alte Voice-Lifetimes kontrollieren](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/AUD.md#nem-7ed6d641) · [ENG · AUD-P03c · Allgemeine AudioEngine-Fassade und Null-/Offline-Backend bereitstellen](#eng-9ef30fbf) · [ENG · AUD-P07a · Gemeinsamen Surface-Audio-Contact-Vertrag definieren](#eng-28b309d9) · [NEM · AUD-P09e · Remote Audio Events in vorhandene NET-/GPL-Presentation-Verträge integrieren](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/AUD.md#nem-435c104c)

**Bestand / Quellcode:** Bitset<cueCount> verliert Anzahl, Emitter, Position, Seite und Zeit; lastTick ist keine Event-ID.

**Technische Umsetzung:**

- Bestehende GPL/NET Event Identity und World-/Life-Generation übernehmen.
- SoundEventId, EmitterRef, SimulationTime, Authority und Parameter als typisierte Projektion definieren.
- Admission-, Dedupe-, Drop- und Late-Policy mit begrenzter History spezifizieren.
- Mehrere gleichartige Events pro Tick und absichtliche Land-Marker-Dedupe auseinanderhalten.
- Offline Event Sink und Fixtures mit Replay und Lifecycle-Wechsel definieren.

**Abnahme:** AUD-T11–16: eindeutige Event-Identität, kein zweiter Gameplay-Event-Bus.

**Abhängigkeiten:** ENG · P1 | MOV-09 · Movement Events, Presentation Dedup und Animation-/Audio-Vertrag definieren · NEM · P1 | NET-05 · Autoritative Gameplay Event IDs und Prediction-/Feedback-Dedup integrieren · ENG · P1 | GPL-08 · GPL-P08a · Typisierte Gameplay Result Events und immutable Commit Batches definieren · ENG · P0 | GPL-03 · GPL-P03c · Character-Archetype, Possession und Life-Generation-Vertrag schneiden · NEM · P0 | AUD-00 · AUD-P01b · Lokale und Match-Audio-Cues und Replay-Differenzen inventarisieren

**Quellen (Audit-Stand):** [`game/include/nemisis/audio/GameAudio.hpp`](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/include/nemisis/audio/GameAudio.hpp) · [`game/src/audio/GameAudio.cpp`](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/audio/GameAudio.cpp) · [`game/src/player/PlayerAnimation.cpp`](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/player/PlayerAnimation.cpp)

**Status:** geplant, keine neue Implementierung oder Abnahme. Audit 06.12.2026 · Engine `b1d639714f68d0d472e1cf8e9c56786522a390ef` · Game `2abcee7e51987c221c7bb60c9b6f2874d54ce116` · Game/UI-Pin `4957f2de14a10a8a49c74bc18d77e3904e5375bf`. Vor Umsetzung erneut abgleichen.

**Weitere Teilschritte**

- [ ] Bestehende GPL/NET Event Identity und World-/Life-Generation übernehmen <!-- 033ca748-6be3-587f-b92a-38617d1648dd -->
- [ ] SoundEventId, EmitterRef, SimulationTime, Authority und Parameter als typisierte Projektion definieren <!-- d823d117-d4dc-58d6-a82a-a9f45dd02bef -->
- [ ] Admission-, Dedupe-, Drop- und Late-Policy mit begrenzter History spezifizieren <!-- 51671e26-0057-5966-b92b-cf95773a1d85 -->
- [ ] Mehrere gleichartige Events pro Tick und absichtliche Land-Marker-Dedupe auseinanderhalten <!-- 45986eac-7e1c-5fba-aa82-5e0ab88476bb -->
- [ ] Offline Event Sink und Fixtures mit Replay und Lifecycle-Wechsel definieren <!-- 0ce0f0b0-df93-5109-acea-900932876526 -->

`edc58c6e-8f4d-5df5-b3c3-974364d7b6ab` · `Novacore` · `audio` · `AUD-01` · `aaa-plan`
<!-- Nexus 61af83f5-d4a1-57c4-bf71-f259a8f38144 | 2026-12-06T16:09:41.713Z | 2026-12-06T16:09:41.713Z -->

<a name="eng-6fe64d77"></a>

## ENG · P0 | AUD-01 · AUD-P04a · Device Failure und sicheren SDL-Startup-/Shutdown-Vertrag härten

**Offen** · Priorität `high` · Stufe 2 · [02 · NovaCore Engine · Development-Liste](../reference/Entwicklung.md)

**Voraussetzungen**  [ENG · AUD-P01a · AudioOutput-Baseline und Offline-/Device-Diagnostik erfassen](#eng-45c1446c)

**Direkte Folgeaufgaben**  [ENG · AUD-P04d · Audio Device State Machine und Formatwechsel im neuen Backend integrieren](#eng-96bee80a)

**Bestand / Quellcode:** Bei Streamfehler close(); GameApp öffnet nur beim Startup. RAII und Silent-Fallback erhalten.

**Technische Umsetzung:**

- Initialisierung jeder Stream-/Bind-/Resume-Stufe mit Fault Injection prüfen.
- SDL Subsystem Ownership bei mehreren Consumern und Teilinitialisierung kontrollieren.
- Fehlerzustand und Device-ready getrennt vom allgemeinen Audio-Service behandeln.
- Reopen/Retry außerhalb Gameplay und Callback planen, ausstehende One-shots nicht nachspielen.
- Close, wiederholtes Open, Shutdown und fehlendes Device testen.

**Abnahme:** AUD-T02–05: kontrollierter Ausfall und Recovery; kein blockierender Retry im Tick.

**Abhängigkeiten:** ENG · P0 | AUD-00 · AUD-P01a · AudioOutput-Baseline und Offline-/Device-Diagnostik erfassen

**Quellen (Audit-Stand):** [`engine/src/platform/AudioOutput.cpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/platform/AudioOutput.cpp) · [`engine/include/novacore/platform/AudioOutput.hpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/include/novacore/platform/AudioOutput.hpp) · [`game/src/GameApp.cpp`](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/GameApp.cpp) · [SDL_GetAudioDeviceFormat](https://wiki.libsdl.org/SDL3/SDL_GetAudioDeviceFormat) · [SDL_OpenAudioDevice](https://wiki.libsdl.org/SDL3/SDL_OpenAudioDevice)

**Status:** geplant, keine neue Implementierung oder Abnahme. Audit 06.12.2026 · Engine `b1d639714f68d0d472e1cf8e9c56786522a390ef` · Game `2abcee7e51987c221c7bb60c9b6f2874d54ce116` · Game/UI-Pin `4957f2de14a10a8a49c74bc18d77e3904e5375bf`. Vor Umsetzung erneut abgleichen.

**Weitere Teilschritte**

- [ ] Initialisierung jeder Stream-/Bind-/Resume-Stufe mit Fault Injection prüfen <!-- 7b6e137b-4980-55c6-8c5b-b85af0cc1a0c -->
- [ ] SDL Subsystem Ownership bei mehreren Consumern und Teilinitialisierung kontrollieren <!-- 933170f1-7a63-5425-a6f1-c7374782d40c -->
- [ ] Fehlerzustand und Device-ready getrennt vom allgemeinen Audio-Service behandeln <!-- 7c8196c7-d9a1-5ed9-8667-7cc6aafb027f -->
- [ ] Reopen/Retry außerhalb Gameplay und Callback planen, ausstehende One-shots nicht nachspielen <!-- 641ae589-0567-5b61-a5a3-70f345fe728a -->
- [ ] Close, wiederholtes Open, Shutdown und fehlendes Device testen <!-- 4c84f36d-e1ea-5bee-bb9b-0fba6b801f28 -->

`6fe64d77-496f-5c58-9205-e69e1ad868fa` · `Novacore` · `audio` · `AUD-01` · `aaa-plan`
<!-- Nexus 71323f69-8988-5dbe-862c-dfc3b4370f65 | 2026-12-06T16:09:41.713Z | 2026-12-06T16:09:41.713Z -->

<a name="eng-db361d92"></a>

## ENG · P0 | AUD-02 · AUD-P03b · SDL-Referenz und miniaudio-Backend-Piloten vergleichen

**Offen** · Priorität `high` · Stufe 8 · [02 · NovaCore Engine · Development-Liste](../reference/Entwicklung.md)

**Voraussetzungen**  [ENG · CORE-P10a · Core-/ECS-Buildgrenzen und öffentliche Backend-Fassade vorbereiten](CORE.md#eng-6a0def20) · [ENG · AUD-P01a · AudioOutput-Baseline und Offline-/Device-Diagnostik erfassen](#eng-45c1446c) · [ENG · AUD-P03a · Bestehenden SDL-Voice-Pfad gegen falsche Idle-Erkennung und harte Preemption absichern](#eng-e14bd59e)

**Direkte Folgeaufgaben**  [ENG · AUD-P03c · Allgemeine AudioEngine-Fassade und Null-/Offline-Backend bereitstellen](#eng-9ef30fbf) · [ENG · AUD-P05b · Bounded Audio Decoder und Offline-Cook-Rezepte entwickeln](#eng-b16f5a2b) · [ENG · AUD-P06c · Optionalen HRTF-Spatializer mit Steam Audio evaluieren](#eng-c84a83fb)

**Bestand / Quellcode:** miniaudio ist in vcpkg deklariert, aber kein produktiver Consumer nachgewiesen. SDL bleibt Referenz.

**Technische Umsetzung:**

- A SDL+eigener Mixer, B SDL+miniaudio-Bausteine, C miniaudio Runtime/Device mit identischen Offline-Fixtures vergleichen.
- Source Pin, ABI, Lizenzen und transitive Buildabhängigkeiten erfassen.
- Device Format/Latency, CPU Allocation, Decode und tatsächlichen Consumer messen.
- OpenAL Soft nur als begrenzten Vergleich bei Bedarf evaluieren.
- Eine produktive Device-Owner-Architektur wählen und überzähligen Pilot entfernen.

**Abnahme:** Backend-Entscheidung mit AUD-T01–05, T32, T34 und nachvollziehbaren Messwerten, nicht Paketpräsenz.

**Abhängigkeiten:** ENG · P1 | CORE-09 · CORE-P10a · Core-/ECS-Buildgrenzen und öffentliche Backend-Fassade vorbereiten · ENG · P0 | AUD-00 · AUD-P01a · AudioOutput-Baseline und Offline-/Device-Diagnostik erfassen · ENG · P0 | AUD-01 · AUD-P03a · Bestehenden SDL-Voice-Pfad gegen falsche Idle-Erkennung und harte Preemption absichern

**Quellen (Audit-Stand):** [`engine/src/platform/AudioOutput.cpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/platform/AudioOutput.cpp) · [`engine/include/novacore/platform/AudioOutput.hpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/include/novacore/platform/AudioOutput.hpp) · [`vcpkg.json`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/vcpkg.json) · [`docs/integrations/README.md`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/docs/integrations/README.md) · [miniaudio Manual](https://miniaud.io/docs/manual/) · [OpenAL Soft](https://github.com/kcat/openal-soft)

**Status:** geplant, keine neue Implementierung oder Abnahme. Audit 06.12.2026 · Engine `b1d639714f68d0d472e1cf8e9c56786522a390ef` · Game `2abcee7e51987c221c7bb60c9b6f2874d54ce116` · Game/UI-Pin `4957f2de14a10a8a49c74bc18d77e3904e5375bf`. Vor Umsetzung erneut abgleichen.

**Weitere Teilschritte**

- [ ] A SDL+eigener Mixer, B SDL+miniaudio-Bausteine, C miniaudio Runtime/Device mit identischen Offline-Fixtures vergleichen <!-- f8ba354b-8eff-5a3c-9e0a-4f4ad8066d0a -->
- [ ] Source Pin, ABI, Lizenzen und transitive Buildabhängigkeiten erfassen <!-- abe79263-9e76-50e3-b6ba-111d3dd33d5f -->
- [ ] Device Format/Latency, CPU Allocation, Decode und tatsächlichen Consumer messen <!-- a5418cc8-d45d-5cb6-9657-4e2514d787e8 -->
- [ ] OpenAL Soft nur als begrenzten Vergleich bei Bedarf evaluieren <!-- dcac80b6-8ec1-536a-8125-f883012979c3 -->
- [ ] Eine produktive Device-Owner-Architektur wählen und überzähligen Pilot entfernen <!-- 3a42c77b-6dd0-5df0-b685-b13731295b4a -->

`db361d92-7184-5951-81b9-9f3069e6ae85` · `Novacore` · `audio` · `AUD-02` · `aaa-plan`
<!-- Nexus 23ba6966-8e34-597b-ae95-4c2b1844d5b6 | 2026-12-06T16:09:41.713Z | 2026-12-06T16:09:41.713Z -->

<a name="eng-9ef30fbf"></a>

## ENG · P0 | AUD-02 · AUD-P03c · Allgemeine AudioEngine-Fassade und Null-/Offline-Backend bereitstellen

**Offen** · Priorität `high` · Stufe 26 · [02 · NovaCore Engine · Development-Liste](../reference/Entwicklung.md)

**Voraussetzungen**  [ENG · CORE-P07a · Gemeinsame Handle-, Borrow-, Lease- und Retirement-Konventionen definieren](CORE.md#eng-18ba151c) · [ENG · CORE-P10a · Core-/ECS-Buildgrenzen und öffentliche Backend-Fassade vorbereiten](CORE.md#eng-6a0def20) · [ENG · SRV-P05a · Engine Target-Abhängigkeiten und Server-only Build-Grenzen schneiden](SRV.md#eng-3e317ec3) · [ENG · AUD-P03b · SDL-Referenz und miniaudio-Backend-Piloten vergleichen](#eng-db361d92) · [ENG · AUD-P02a · Audio Event Request als typisierten Consumer gemeinsamer Gameplay-Events definieren](#eng-edc58c6e)

**Direkte Folgeaufgaben**  [ENG · AUD-P04b · Sample Clock und blockgenaues Audio Scheduling entwickeln](#eng-6f69b357) · [ENG · AUD-P04c · Bounded Audio Command Queue und Echtzeit-Ownership umsetzen](#eng-0e6f016a) · [ENG · AUD-P05a · SoundAsset- und SoundEvent-Schemas in AST integrieren](#eng-8f890544) · [ENG · AUD-P05e · Generational Voice Handles und vollständigen Playback-Lifecycle implementieren](#eng-ce4abf24) · [ENG · AUD-P06a · Listener-/Emitter-Handles und Coordinate Adapter definieren](#eng-6347fb28) · [ENG · AUD-P01d · Audio Engine Contract-, Device- und Real-time-Soak-Gates abnehmen](#eng-0ddfb433)

**Bestand / Quellcode:** Platform AudioOutput kennt nur open/close/play/ready und rohe PCM-Spans.

**Technische Umsetzung:**

- Öffentliche AudioConfig, SubmitResult, Device Status, Voice/Emitter/Bus API ohne Backend-Typen definieren.
- Null Consumer für headless Event-Traces und Offline-Mixer für numerische Tests entwickeln.
- Bestehende AudioOutput-Aufrufe über Kompatibilitätsadapter erhalten.
- Initialisierung und Teardown an CORE Runtime Service Lifecycle anbinden.
- Client und Studio über dieselbe öffentliche Fassade bauen.

**Abnahme:** AUD-T01–05, T09: optionale Audio-Hardware, stabile Fassade, kein SDL-/SDK-Typ im Gameplay.

**Abhängigkeiten:** ENG · P1 | CORE-04 · CORE-P07a · Gemeinsame Handle-, Borrow-, Lease- und Retirement-Konventionen definieren · ENG · P1 | CORE-09 · CORE-P10a · Core-/ECS-Buildgrenzen und öffentliche Backend-Fassade vorbereiten · ENG · P1 | SRV-05 · SRV-P05a · Engine Target-Abhängigkeiten und Server-only Build-Grenzen schneiden · ENG · P0 | AUD-02 · AUD-P03b · SDL-Referenz und miniaudio-Backend-Piloten vergleichen · ENG · P0 | AUD-01 · AUD-P02a · Audio Event Request als typisierten Consumer gemeinsamer Gameplay-Events definieren

**Quellen (Audit-Stand):** [`engine/include/novacore/platform/AudioOutput.hpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/include/novacore/platform/AudioOutput.hpp) · [`engine/src/platform/AudioOutput.cpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/platform/AudioOutput.cpp) · [`game/include/nemisis/audio/GameAudio.hpp`](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/include/nemisis/audio/GameAudio.hpp) · [`CMakeLists.txt`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/CMakeLists.txt)

**Status:** geplant, keine neue Implementierung oder Abnahme. Audit 06.12.2026 · Engine `b1d639714f68d0d472e1cf8e9c56786522a390ef` · Game `2abcee7e51987c221c7bb60c9b6f2874d54ce116` · Game/UI-Pin `4957f2de14a10a8a49c74bc18d77e3904e5375bf`. Vor Umsetzung erneut abgleichen.

**Weitere Teilschritte**

- [ ] Öffentliche AudioConfig, SubmitResult, Device Status, Voice/Emitter/Bus API ohne Backend-Typen definieren <!-- 24e17cbc-41b5-5a00-91a7-3d79d275802f -->
- [ ] Null Consumer für headless Event-Traces und Offline-Mixer für numerische Tests entwickeln <!-- 38077ddd-0a63-5a0c-a0bd-1c93225db2e1 -->
- [ ] Bestehende AudioOutput-Aufrufe über Kompatibilitätsadapter erhalten <!-- bea7b235-fbfd-5d25-9bde-9ec1fa9c7b25 -->
- [ ] Initialisierung und Teardown an CORE Runtime Service Lifecycle anbinden <!-- 7062ac39-06e3-57a8-8193-dc296a5b7789 -->
- [ ] Client und Studio über dieselbe öffentliche Fassade bauen <!-- 1382db9d-6af6-54e2-ab05-155089390f35 -->

`9ef30fbf-447b-532b-94b1-aa47eaed69c6` · `Novacore` · `audio` · `AUD-02` · `aaa-plan`
<!-- Nexus 8d18465d-5603-5234-905e-e1d19624d8c3 | 2026-12-06T16:09:41.713Z | 2026-12-06T16:09:41.713Z -->

<a name="eng-6f69b357"></a>

## ENG · P0 | AUD-03 · AUD-P04b · Sample Clock und blockgenaues Audio Scheduling entwickeln

**Offen** · Priorität `high` · Stufe 27 · [02 · NovaCore Engine · Development-Liste](../reference/Entwicklung.md)

**Voraussetzungen**  [ENG · Fractional Simulation Time und gemeinsame Presentation-/Command-Zeitreferenzen](NET.md#eng-f8cab6ad) · [ENG · SRV-P07a · Gemeinsames Simulation Timing Profile mit Sekunden-zu-Ticks-Vertrag](SRV.md#eng-6579f5ae) · [ENG · CORE-P04b · Tick-/Presentation-Kontexte und Client-Phasen kompatibel trennen](CORE.md#eng-9a59dc87) · [ENG · AUD-P03c · Allgemeine AudioEngine-Fassade und Null-/Offline-Backend bereitstellen](#eng-9ef30fbf)

**Direkte Folgeaufgaben**  [ENG · AUD-P04c · Bounded Audio Command Queue und Echtzeit-Ownership umsetzen](#eng-0e6f016a) · [ENG · AUD-P06c · Optionalen HRTF-Spatializer mit Steam Audio evaluieren](#eng-c84a83fb) · [ENG · AUD-P09a · Bounded Audio Streaming und Decoder Ring Buffers integrieren](#eng-d7425744)

**Bestand / Quellcode:** Fixed tick und SDL-Queue-Zeit sind heute direkt gekoppelt. Sample clock fehlt.

**Technische Umsetzung:**

- 48 kHz Float32 Stereo als Pilotformat wählen, 44,1/96 kHz Device-Konversion absichern.
- 128/256/512 Frames mit variablen Callbackgrößen und Block Adapter evaluieren.
- Monotone Mixer Sample Clock mit Simulation-/Presentation-Time-Mapping definieren.
- Innerhalb eines Blocks Startoffset sowie bounded Late-/Catch-up-Policy definieren.
- Frame Hitches, Pause/Resume, Rate Change und Drift mit Offline-Referenz prüfen.

**Abnahme:** AUD-T05, T16, T34: kein Gameplay-Zeitdrift, reproduzierbare Sample Scheduling Resultate.

**Abhängigkeiten:** ENG · P0 | NET-04 · Fractional Simulation Time und gemeinsame Presentation-/Command-Zeitreferenzen · ENG · P0 | SRV-02 · SRV-P07a · Gemeinsames Simulation Timing Profile mit Sekunden-zu-Ticks-Vertrag · ENG · P0 | CORE-07 · CORE-P04b · Tick-/Presentation-Kontexte und Client-Phasen kompatibel trennen · ENG · P0 | AUD-02 · AUD-P03c · Allgemeine AudioEngine-Fassade und Null-/Offline-Backend bereitstellen

**Quellen (Audit-Stand):** [`engine/src/platform/AudioOutput.cpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/platform/AudioOutput.cpp) · [`game/src/GameApp.cpp`](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/GameApp.cpp) · [`game/src/net/FacilityMatchClient.cpp`](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/net/FacilityMatchClient.cpp) · [SDL_GetAudioDeviceFormat](https://wiki.libsdl.org/SDL3/SDL_GetAudioDeviceFormat)

**Status:** geplant, keine neue Implementierung oder Abnahme. Audit 06.12.2026 · Engine `b1d639714f68d0d472e1cf8e9c56786522a390ef` · Game `2abcee7e51987c221c7bb60c9b6f2874d54ce116` · Game/UI-Pin `4957f2de14a10a8a49c74bc18d77e3904e5375bf`. Vor Umsetzung erneut abgleichen.

**Weitere Teilschritte**

- [ ] 48 kHz Float32 Stereo als Pilotformat wählen, 44,1/96 kHz Device-Konversion absichern <!-- e6cbedb6-d7f6-5f13-bd93-700c1eec9af5 -->
- [ ] 128/256/512 Frames mit variablen Callbackgrößen und Block Adapter evaluieren <!-- d810715e-559c-548f-88b0-78ae179dd4ec -->
- [ ] Monotone Mixer Sample Clock mit Simulation-/Presentation-Time-Mapping definieren <!-- bc46abba-3b50-5df7-b666-273131cd6085 -->
- [ ] Innerhalb eines Blocks Startoffset sowie bounded Late-/Catch-up-Policy definieren <!-- 5ed5cb69-87d1-527a-b1ca-674e1a819a0a -->
- [ ] Frame Hitches, Pause/Resume, Rate Change und Drift mit Offline-Referenz prüfen <!-- d78d1eab-4b8b-5ade-9ada-77e1ec3b59c1 -->

`6f69b357-a3a5-5871-8781-32c17a8dcdd6` · `Novacore` · `audio` · `AUD-03` · `aaa-plan`
<!-- Nexus fbd8c9bb-45fe-5966-a8cb-767424fdd671 | 2026-12-06T16:09:41.713Z | 2026-12-06T16:09:41.713Z -->

<a name="eng-0e6f016a"></a>

## ENG · P0 | AUD-03 · AUD-P04c · Bounded Audio Command Queue und Echtzeit-Ownership umsetzen

**Offen** · Priorität `high` · Stufe 28 · [02 · NovaCore Engine · Development-Liste](../reference/Entwicklung.md)

**Voraussetzungen**  [ENG · CORE-P06f · Generische bounded Command-/Event-/Snapshot-Übergabe definieren](CORE.md#eng-b695ac21) · [ENG · CORE-P07c · Bounded Tick-/Frame-/Worker Scratch und Pool-/Page-Verträge implementieren](CORE.md#eng-d4d6f9a2) · [ENG · CORE-P08c · Critical/Background/IO-Lanes und Thread-Affinity trennen](CORE.md#eng-b9b59ae3) · [ENG · AUD-P03c · Allgemeine AudioEngine-Fassade und Null-/Offline-Backend bereitstellen](#eng-9ef30fbf) · [ENG · AUD-P04b · Sample Clock und blockgenaues Audio Scheduling entwickeln](#eng-6f69b357)

**Direkte Folgeaufgaben**  [ENG · AUD-P04d · Audio Device State Machine und Formatwechsel im neuen Backend integrieren](#eng-96bee80a) · [ENG · AUD-P05c · Shared Audio-Clip-Cache und revisionssichere Leases anbinden](#eng-e78a0f0c) · [ENG · AUD-P05e · Generational Voice Handles und vollständigen Playback-Lifecycle implementieren](#eng-ce4abf24) · [ENG · AUD-P05h · Hierarchische Audio Busse und typisierten DSP Graph entwickeln](#eng-71b80897) · [ENG · AUD-P06a · Listener-/Emitter-Handles und Coordinate Adapter definieren](#eng-6347fb28) · [ENG · AUD-P08b · Budgetierte Direct Sound-/Occlusion-Queries außerhalb des Audio-Pfads entwickeln](#eng-de2be121) · [ENG · AUD-P09a · Bounded Audio Streaming und Decoder Ring Buffers integrieren](#eng-d7425744) · [ENG · AUD-P01c · Audio Trace, Mixer-Metriken und blockbasierte Echtzeit-Diagnostics bereitstellen](#eng-d23fe0df)

**Bestand / Quellcode:** GameAudio::onTick ruft SDL Queue/Clear/Put/Flush direkt auf dem Application Thread auf.

**Technische Umsetzung:**

- SPSC oder explizit kontrollierte Producer-Aggregation aus CORE Queue-Vertrag wählen.
- Feste Kapazitäten in Commands/Bytes und priorisierte Overflow-/Coalescing-Policy definieren.
- Preallocated Voice/DSP/Mix Scratch und sichere Snapshot-Publication etablieren.
- Im zeitkritischen Pfad keine IO, Logger, World Locks, Backend-Reopen oder beliebige Heap Allocation zulassen.
- Queue Pressure, ThreadSanitizer geeigneter CPU-Pfade und Shutdown-Races testen.

**Abnahme:** AUD-T16, T34: bounded Workload, keine Blockierung der autoritativen Simulation durch Mixer.

**Abhängigkeiten:** ENG · P1 | CORE-06 · CORE-P06f · Generische bounded Command-/Event-/Snapshot-Übergabe definieren · ENG · P1 | CORE-04 · CORE-P07c · Bounded Tick-/Frame-/Worker Scratch und Pool-/Page-Verträge implementieren · ENG · P1 | CORE-05 · CORE-P08c · Critical/Background/IO-Lanes und Thread-Affinity trennen · ENG · P0 | AUD-02 · AUD-P03c · Allgemeine AudioEngine-Fassade und Null-/Offline-Backend bereitstellen · ENG · P0 | AUD-03 · AUD-P04b · Sample Clock und blockgenaues Audio Scheduling entwickeln

**Quellen (Audit-Stand):** [`engine/src/platform/AudioOutput.cpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/platform/AudioOutput.cpp) · [`game/src/audio/GameAudio.cpp`](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/audio/GameAudio.cpp)

**Status:** geplant, keine neue Implementierung oder Abnahme. Audit 06.12.2026 · Engine `b1d639714f68d0d472e1cf8e9c56786522a390ef` · Game `2abcee7e51987c221c7bb60c9b6f2874d54ce116` · Game/UI-Pin `4957f2de14a10a8a49c74bc18d77e3904e5375bf`. Vor Umsetzung erneut abgleichen.

**Weitere Teilschritte**

- [ ] SPSC oder explizit kontrollierte Producer-Aggregation aus CORE Queue-Vertrag wählen <!-- 2bc26fc9-de0c-5ec5-a12f-f28ffb354bc1 -->
- [ ] Feste Kapazitäten in Commands/Bytes und priorisierte Overflow-/Coalescing-Policy definieren <!-- fe83bca9-6644-545e-b2aa-ea222ab4fab0 -->
- [ ] Preallocated Voice/DSP/Mix Scratch und sichere Snapshot-Publication etablieren <!-- 2d8615b1-7e7c-5914-83ee-33eeeb448db4 -->
- [ ] Im zeitkritischen Pfad keine IO, Logger, World Locks, Backend-Reopen oder beliebige Heap Allocation zulassen <!-- 342e88f5-692d-5375-8138-2423bf8dce9b -->
- [ ] Queue Pressure, ThreadSanitizer geeigneter CPU-Pfade und Shutdown-Races testen <!-- 2bfc0e4d-593c-5a89-aa48-097d8b1c63e9 -->

`0e6f016a-fc0f-521a-95a7-eb4eb77ef44e` · `Novacore` · `audio` · `AUD-03` · `aaa-plan`
<!-- Nexus 74f2e0e1-7de9-5bb2-a6b7-ca5492ad997b | 2026-12-06T16:09:41.713Z | 2026-12-06T16:09:41.713Z -->

<a name="eng-96bee80a"></a>

## ENG · P0 | AUD-03 · AUD-P04d · Audio Device State Machine und Formatwechsel im neuen Backend integrieren

**Offen** · Priorität `high` · Stufe 29 · [02 · NovaCore Engine · Development-Liste](../reference/Entwicklung.md)

**Voraussetzungen**  [ENG · CORE-P04c · Threadsicheren Application Stop und exception-safe Lifecycle sicherstellen](CORE.md#eng-0f5666b1) · [ENG · CORE-P04d · Runtime Service Registry und Startup-/Shutdown-Dependencies organisieren](CORE.md#eng-c076a1cd) · [ENG · AUD-P04c · Bounded Audio Command Queue und Echtzeit-Ownership umsetzen](#eng-0e6f016a) · [ENG · AUD-P04a · Device Failure und sicheren SDL-Startup-/Shutdown-Vertrag härten](#eng-6fe64d77)

**Direkte Folgeaufgaben**  [NEM · AUD-P05j · Audio Settings in GameSettings und bestehende Persistenz integrieren](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/AUD.md#nem-2632c508) · [NEM · AUD-P09g · Separaten optionalen Voice-Chat-Medienpfad evaluieren](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/AUD.md#nem-0a70d43d) · [ENG · AUD-P01d · Audio Engine Contract-, Device- und Real-time-Soak-Gates abnehmen](#eng-0ddfb433)

**Bestand / Quellcode:** Device Output bleibt eigener zeitkritischer Backend-Thread, Recovery außerhalb Callback.

**Technische Umsetzung:**

- Unavailable/Opening/Running/Reconfiguring/Recovering/Stopping als explizite Zustände definieren.
- Device Added/Removed/Format Changed und Suspend/Resume als Service Events konsumieren.
- Callback beenden/joinen vor Freigabe von Assets oder DSP State.
- Gültige Resident Assets behalten, aktuelle Loops nach Scope neu binden und alte One-shots verwerfen.
- Windows/Linux sowie kabelgebundene, USB und Bluetooth-Profile getrennt abnehmen.

**Abnahme:** AUD-T03–05, T15: reproduzierbare Recovery ohne Hänger oder Replay alter One-shots.

**Abhängigkeiten:** ENG · P0 | CORE-07 · CORE-P04c · Threadsicheren Application Stop und exception-safe Lifecycle sicherstellen · ENG · P1 | CORE-07 · CORE-P04d · Runtime Service Registry und Startup-/Shutdown-Dependencies organisieren · ENG · P0 | AUD-03 · AUD-P04c · Bounded Audio Command Queue und Echtzeit-Ownership umsetzen · ENG · P0 | AUD-01 · AUD-P04a · Device Failure und sicheren SDL-Startup-/Shutdown-Vertrag härten

**Quellen (Audit-Stand):** [`engine/src/platform/AudioOutput.cpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/platform/AudioOutput.cpp) · [`engine/include/novacore/platform/AudioOutput.hpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/include/novacore/platform/AudioOutput.hpp) · [SDL_GetAudioDeviceFormat](https://wiki.libsdl.org/SDL3/SDL_GetAudioDeviceFormat) · [SDL_OpenAudioDevice](https://wiki.libsdl.org/SDL3/SDL_OpenAudioDevice)

**Status:** geplant, keine neue Implementierung oder Abnahme. Audit 06.12.2026 · Engine `b1d639714f68d0d472e1cf8e9c56786522a390ef` · Game `2abcee7e51987c221c7bb60c9b6f2874d54ce116` · Game/UI-Pin `4957f2de14a10a8a49c74bc18d77e3904e5375bf`. Vor Umsetzung erneut abgleichen.

**Weitere Teilschritte**

- [ ] Unavailable/Opening/Running/Reconfiguring/Recovering/Stopping als explizite Zustände definieren <!-- ce088d06-6f50-598b-a7a7-c544c2fae71e -->
- [ ] Device Added/Removed/Format Changed und Suspend/Resume als Service Events konsumieren <!-- 33b5f775-b447-595b-b7d6-7d08cb5e06ff -->
- [ ] Callback beenden/joinen vor Freigabe von Assets oder DSP State <!-- 045ea455-0fdc-584e-922c-019442e5c16d -->
- [ ] Gültige Resident Assets behalten, aktuelle Loops nach Scope neu binden und alte One-shots verwerfen <!-- dd8ce4ce-0a9c-57c2-8cf0-29bed8ca339b -->
- [ ] Windows/Linux sowie kabelgebundene, USB und Bluetooth-Profile getrennt abnehmen <!-- 7882239b-fae4-5612-b2b2-ecda7d385ad7 -->

`96bee80a-8382-5383-9faa-a054c1dd32f6` · `Novacore` · `audio` · `AUD-03` · `aaa-plan`
<!-- Nexus 398488fd-bc63-5a23-8c56-a725be56d519 | 2026-12-06T16:09:41.713Z | 2026-12-06T16:09:41.713Z -->

<a name="eng-8f890544"></a>

## ENG · P1 | AUD-04 · AUD-P05a · SoundAsset- und SoundEvent-Schemas in AST integrieren

**Offen** · Priorität `mid` · Stufe 27 · [02 · NovaCore Engine · Development-Liste](../reference/Entwicklung.md)

**Voraussetzungen**  [ENG · GUID, Revision und atomare Registry-Mounts einführen](AST.md#eng-73a3d481) · [ENG · AST-P04 · Typisierten Dependency Resolver und Load Plans entwickeln](AST.md#eng-269226ed) · [ENG · Provenance-/Lizenz-Policy und Asset-Review-Vertrag entwerfen](AST.md#eng-a2aaf172) · [ENG · Bestehende Cooker in versionierte Rezepte und Build Graph integrieren](AST.md#eng-d5bcdb3e) · [ENG · Typisierte Asset Handles, Revisionen und CPU-Leases entwickeln](AST.md#eng-dd651d0b) · [ENG · CORE-P09a · Stabile Component Schema IDs und Property Reflection Registry entwickeln](CORE.md#eng-52df5ff5) · [ENG · Versionierte Asset-Packages und Client-/Server-Closure pilotieren](AST.md#eng-adb82a30) · [ENG · AUD-P03c · Allgemeine AudioEngine-Fassade und Null-/Offline-Backend bereitstellen](#eng-9ef30fbf)

**Direkte Folgeaufgaben**  [ENG · AUD-P05b · Bounded Audio Decoder und Offline-Cook-Rezepte entwickeln](#eng-b16f5a2b) · [STU · AUD-P10b · Sound Event Designer und Surface-/Action-Mapping authoren](../../studio/tasks/AUD.md#stu-0c25fcd6)

**Bestand / Quellcode:** Heute werden 12 PCM-Clips pro GameAudio::open synthetisiert, keine allgemeine Asset Definition.

**Technische Umsetzung:**

- Sample Rate, Channels, Frame Count, Encoding, Loop Range, Revision und Load Policy typisieren.
- SoundEventId, Bus, Spatial Profile, Variants und Parameter als validierte Definitionen modellieren.
- AST GUID, Source Hash, Recipe, Rechte und Dependency Closure weiterverwenden.
- Unbekannte Referenzen und nicht endliche/ungültige Werte vor Veröffentlichung ablehnen.
- Prozedurale Referenzclips als eigenes reproduzierbares Asset-Profil registrieren.

**Abnahme:** AUD-T29–30, T35: keine parallele Registry, versionierte validierte Audio Assets.

**Abhängigkeiten:** ENG · P0 | AST-03 · GUID, Revision und atomare Registry-Mounts einführen · ENG · P0 | AST-03 · AST-P04 · Typisierten Dependency Resolver und Load Plans entwickeln · ENG · P1 | AST-03 · Provenance-/Lizenz-Policy und Asset-Review-Vertrag entwerfen · ENG · P0 | AST-04 · Bestehende Cooker in versionierte Rezepte und Build Graph integrieren · ENG · P0 | AST-07 · Typisierte Asset Handles, Revisionen und CPU-Leases entwickeln · ENG · P1 | CORE-08 · CORE-P09a · Stabile Component Schema IDs und Property Reflection Registry entwickeln · ENG · P0 | AST-06 · Versionierte Asset-Packages und Client-/Server-Closure pilotieren · ENG · P0 | AUD-02 · AUD-P03c · Allgemeine AudioEngine-Fassade und Null-/Offline-Backend bereitstellen

**Quellen (Audit-Stand):** [`game/src/audio/GameAudio.cpp`](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/audio/GameAudio.cpp) · [`game/include/nemisis/audio/GameAudio.hpp`](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/include/nemisis/audio/GameAudio.hpp) · [`vcpkg.json`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/vcpkg.json) · [miniaudio Manual](https://miniaud.io/docs/manual/)

**Status:** geplant, keine neue Implementierung oder Abnahme. Audit 06.12.2026 · Engine `b1d639714f68d0d472e1cf8e9c56786522a390ef` · Game `2abcee7e51987c221c7bb60c9b6f2874d54ce116` · Game/UI-Pin `4957f2de14a10a8a49c74bc18d77e3904e5375bf`. Vor Umsetzung erneut abgleichen.

**Weitere Teilschritte**

- [ ] Sample Rate, Channels, Frame Count, Encoding, Loop Range, Revision und Load Policy typisieren <!-- 4eeabfc0-a0f3-58e3-b633-4e24574f4d7d -->
- [ ] SoundEventId, Bus, Spatial Profile, Variants und Parameter als validierte Definitionen modellieren <!-- 1d05b259-f6c3-56a9-85ba-4eecd6673736 -->
- [ ] AST GUID, Source Hash, Recipe, Rechte und Dependency Closure weiterverwenden <!-- 09031702-68ca-53a5-95bd-840421818fb3 -->
- [ ] Unbekannte Referenzen und nicht endliche/ungültige Werte vor Veröffentlichung ablehnen <!-- 093dfd5f-d638-5e7e-91a9-bf46a52f1885 -->
- [ ] Prozedurale Referenzclips als eigenes reproduzierbares Asset-Profil registrieren <!-- 4cc0bff6-3578-5821-b4d3-02b1da7cb02b -->

`8f890544-191a-5336-8a83-6c7bac548628` · `Novacore` · `audio` · `AUD-04` · `aaa-plan`
<!-- Nexus a6bdafda-c3e9-5a42-9316-b5320352bac6 | 2026-12-06T16:09:41.713Z | 2026-12-06T16:09:41.713Z -->

<a name="eng-b16f5a2b"></a>

## ENG · P1 | AUD-04 · AUD-P05b · Bounded Audio Decoder und Offline-Cook-Rezepte entwickeln

**Offen** · Priorität `mid` · Stufe 28 · [02 · NovaCore Engine · Development-Liste](../reference/Entwicklung.md)

**Voraussetzungen**  [ENG · AST-P02a · Checked Accessors und bounded File Reads](AST.md#eng-e7594006) · [ENG · Bestehende Cooker in versionierte Rezepte und Build Graph integrieren](AST.md#eng-d5bcdb3e) · [ENG · Lokalen Derived Data Cache mit inkrementeller Invalidierung entwickeln](AST.md#eng-f0e79a9a) · [ENG · Bounded VFS und asynchrones Range-Read-Interface entwickeln](AST.md#eng-6abdf634) · [ENG · AUD-P05a · SoundAsset- und SoundEvent-Schemas in AST integrieren](#eng-8f890544) · [ENG · AUD-P03b · SDL-Referenz und miniaudio-Backend-Piloten vergleichen](#eng-db361d92)

**Direkte Folgeaufgaben**  [ENG · AUD-P05c · Shared Audio-Clip-Cache und revisionssichere Leases anbinden](#eng-e78a0f0c) · [STU · AUD-P10a · Sound Browser und Waveform Preview in bestehenden Content-Bereich integrieren](../../studio/tasks/AUD.md#stu-402cb1ef)

**Bestand / Quellcode:** WAV/FLAC/MP3 Decoder Kandidat miniaudio; Vorbis gegebenenfalls separater Adapter. Kein aktueller Sound-Dateiloader.

**Technische Umsetzung:**

- WAV PCM und FLAC als erste Fixture-Formate prüfen, weitere Codecs ausdrücklich evaluieren.
- Header, Sampleformat, Channel Count, Dauer, Loop Points und kumuliertes Bytebudget validieren.
- Malformed/Truncated Assets und Decoderfehler kontrolliert zurückweisen.
- Resampling/Normalisierung und optionalen Codec mit versioniertem AST Recipe und DDC betreiben.
- Deterministische Offline-Referenz und Decoder-CPU-/Memory-Metriken erfassen.

**Abnahme:** AUD-T29–30: kein Partial Publish, unterstützte Formate und Limits dokumentiert.

**Abhängigkeiten:** ENG · P0 | AST-01 · AST-P02a · Checked Accessors und bounded File Reads · ENG · P0 | AST-04 · Bestehende Cooker in versionierte Rezepte und Build Graph integrieren · ENG · P0 | AST-04 · Lokalen Derived Data Cache mit inkrementeller Invalidierung entwickeln · ENG · P0 | AST-06 · Bounded VFS und asynchrones Range-Read-Interface entwickeln · ENG · P1 | AUD-04 · AUD-P05a · SoundAsset- und SoundEvent-Schemas in AST integrieren · ENG · P0 | AUD-02 · AUD-P03b · SDL-Referenz und miniaudio-Backend-Piloten vergleichen

**Quellen (Audit-Stand):** [miniaudio Manual](https://miniaud.io/docs/manual/) · [`vcpkg.json`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/vcpkg.json) · [`game/src/audio/GameAudio.cpp`](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/audio/GameAudio.cpp)

**Status:** geplant, keine neue Implementierung oder Abnahme. Audit 06.12.2026 · Engine `b1d639714f68d0d472e1cf8e9c56786522a390ef` · Game `2abcee7e51987c221c7bb60c9b6f2874d54ce116` · Game/UI-Pin `4957f2de14a10a8a49c74bc18d77e3904e5375bf`. Vor Umsetzung erneut abgleichen.

**Weitere Teilschritte**

- [ ] WAV PCM und FLAC als erste Fixture-Formate prüfen, weitere Codecs ausdrücklich evaluieren <!-- 640c02f4-91ab-5a16-bea9-cf11d64b3f8e -->
- [ ] Header, Sampleformat, Channel Count, Dauer, Loop Points und kumuliertes Bytebudget validieren <!-- 7d556a87-965c-5d5a-9e7c-ca1416efa0c8 -->
- [ ] Malformed/Truncated Assets und Decoderfehler kontrolliert zurückweisen <!-- 500c0333-2b67-51c2-9701-1ea7653aa1a6 -->
- [ ] Resampling/Normalisierung und optionalen Codec mit versioniertem AST Recipe und DDC betreiben <!-- ab6ed450-0c5a-5a77-9e76-5b86b27bf37c -->
- [ ] Deterministische Offline-Referenz und Decoder-CPU-/Memory-Metriken erfassen <!-- 020ca999-f0ec-5bc1-b345-4a5c11c5467a -->

`b16f5a2b-f1df-5ded-899d-c0d0e7f4aa69` · `Novacore` · `audio` · `AUD-04` · `aaa-plan`
<!-- Nexus f5f34a7e-ca7f-51ee-a858-1de14f6d2a7e | 2026-12-06T16:09:41.713Z | 2026-12-06T16:09:41.713Z -->

<a name="eng-e78a0f0c"></a>

## ENG · P1 | AUD-04 · AUD-P05c · Shared Audio-Clip-Cache und revisionssichere Leases anbinden

**Offen** · Priorität `mid` · Stufe 29 · [02 · NovaCore Engine · Development-Liste](../reference/Entwicklung.md)

**Voraussetzungen**  [ENG · AST-P04 · Typisierten Dependency Resolver und Load Plans entwickeln](AST.md#eng-269226ed) · [ENG · Typisierte Asset Handles, Revisionen und CPU-Leases entwickeln](AST.md#eng-dd651d0b) · [ENG · Transaktionalen Reimport und Hot Reload mit Revision Swap entwickeln](AST.md#eng-b3510e93) · [ENG · CORE-P07a · Gemeinsame Handle-, Borrow-, Lease- und Retirement-Konventionen definieren](CORE.md#eng-18ba151c) · [ENG · CORE-P07b · CPU Memory Domains und Tracking Resource als gemeinsame Basis etablieren](CORE.md#eng-68e98823) · [ENG · AUD-P05b · Bounded Audio Decoder und Offline-Cook-Rezepte entwickeln](#eng-b16f5a2b) · [ENG · AUD-P04c · Bounded Audio Command Queue und Echtzeit-Ownership umsetzen](#eng-0e6f016a)

**Direkte Folgeaufgaben**  [NEM · AUD-P05d · Synthetische Referenz-Cues und authored Sound Library über AST konsumieren](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/AUD.md#nem-665d458e) · [ENG · AUD-P05e · Generational Voice Handles und vollständigen Playback-Lifecycle implementieren](#eng-ce4abf24) · [ENG · AUD-P09a · Bounded Audio Streaming und Decoder Ring Buffers integrieren](#eng-d7425744) · [STU · AUD-P10a · Sound Browser und Waveform Preview in bestehenden Content-Bereich integrieren](../../studio/tasks/AUD.md#stu-402cb1ef)

**Bestand / Quellcode:** GameAudio clips_ ist per Instanz; Reopen synthetisiert erneut, Asset Lifetime nicht vom Device getrennt.

**Technische Umsetzung:**

- Immutable cooked PCM/Compressed Records einmal je Asset Revision resident halten.
- Voice- und DSP-Tail-Leases auf AST/CORE Lifetime aufbauen.
- Hot Reload neue Revision publizieren, laufende alte Voices kontrolliert auslaufen lassen.
- CPU-Memory-Domains für Resident Clips, Decoder und DSP Scratch getrennt messen.
- Budget- und Release-Tests mit Mehrfachinstanzen und Device Reopen durchführen.

**Abnahme:** AUD-T09, T15, T30, T31: keine veralteten Pointer, keine unnötigen Clipkopien.

**Abhängigkeiten:** ENG · P0 | AST-03 · AST-P04 · Typisierten Dependency Resolver und Load Plans entwickeln · ENG · P0 | AST-07 · Typisierte Asset Handles, Revisionen und CPU-Leases entwickeln · ENG · P1 | AST-07 · Transaktionalen Reimport und Hot Reload mit Revision Swap entwickeln · ENG · P1 | CORE-04 · CORE-P07a · Gemeinsame Handle-, Borrow-, Lease- und Retirement-Konventionen definieren · ENG · P1 | CORE-04 · CORE-P07b · CPU Memory Domains und Tracking Resource als gemeinsame Basis etablieren · ENG · P1 | AUD-04 · AUD-P05b · Bounded Audio Decoder und Offline-Cook-Rezepte entwickeln · ENG · P0 | AUD-03 · AUD-P04c · Bounded Audio Command Queue und Echtzeit-Ownership umsetzen

**Quellen (Audit-Stand):** [`game/src/audio/GameAudio.cpp`](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/audio/GameAudio.cpp) · [`engine/include/novacore/platform/AudioOutput.hpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/include/novacore/platform/AudioOutput.hpp)

**Status:** geplant, keine neue Implementierung oder Abnahme. Audit 06.12.2026 · Engine `b1d639714f68d0d472e1cf8e9c56786522a390ef` · Game `2abcee7e51987c221c7bb60c9b6f2874d54ce116` · Game/UI-Pin `4957f2de14a10a8a49c74bc18d77e3904e5375bf`. Vor Umsetzung erneut abgleichen.

**Weitere Teilschritte**

- [ ] Immutable cooked PCM/Compressed Records einmal je Asset Revision resident halten <!-- d7560c3a-42a4-548e-8a18-8ee06a5ac567 -->
- [ ] Voice- und DSP-Tail-Leases auf AST/CORE Lifetime aufbauen <!-- f13ab51c-7d67-5a7e-a70d-415b306fcd78 -->
- [ ] Hot Reload neue Revision publizieren, laufende alte Voices kontrolliert auslaufen lassen <!-- e4fc1fcc-d47d-510d-9b61-afa3d0bc80f3 -->
- [ ] CPU-Memory-Domains für Resident Clips, Decoder und DSP Scratch getrennt messen <!-- b09825f4-28b3-5516-b43c-968949879226 -->
- [ ] Budget- und Release-Tests mit Mehrfachinstanzen und Device Reopen durchführen <!-- 9fec1abc-7866-5d09-a0b0-dfc6ae3da2cc -->

`e78a0f0c-6ffa-5d06-a954-9a939c92ab09` · `Novacore` · `audio` · `AUD-04` · `aaa-plan`
<!-- Nexus bcecb1cf-a143-52be-8ef5-968a7bd95ce0 | 2026-12-06T16:09:41.713Z | 2026-12-06T16:09:41.713Z -->

<a name="eng-ce4abf24"></a>

## ENG · P1 | AUD-05 · AUD-P05e · Generational Voice Handles und vollständigen Playback-Lifecycle implementieren

**Offen** · Priorität `mid` · Stufe 30 · [02 · NovaCore Engine · Development-Liste](../reference/Entwicklung.md)

**Voraussetzungen**  [ENG · CORE-P07a · Gemeinsame Handle-, Borrow-, Lease- und Retirement-Konventionen definieren](CORE.md#eng-18ba151c) · [ENG · AUD-P03c · Allgemeine AudioEngine-Fassade und Null-/Offline-Backend bereitstellen](#eng-9ef30fbf) · [ENG · AUD-P04c · Bounded Audio Command Queue und Echtzeit-Ownership umsetzen](#eng-0e6f016a) · [ENG · AUD-P05c · Shared Audio-Clip-Cache und revisionssichere Leases anbinden](#eng-e78a0f0c)

**Direkte Folgeaufgaben**  [ENG · AUD-P05f · Voice Admission, Concurrency Groups und kontrolliertes Stealing entwickeln](#eng-5fc1c954) · [ENG · AUD-P05h · Hierarchische Audio Busse und typisierten DSP Graph entwickeln](#eng-71b80897) · [NEM · AUD-P07c · Movement-Abilities und kontinuierliche Surface Loops konsumieren](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/AUD.md#nem-39d645e1) · [NEM · AUD-P07d · Equipment- und Action-Audio an gemeinsame ANM-/GPL-Timeline anbinden](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/AUD.md#nem-a1fe0df9) · [ENG · AUD-P01c · Audio Trace, Mixer-Metriken und blockbasierte Echtzeit-Diagnostics bereitstellen](#eng-d23fe0df)

**Bestand / Quellcode:** play() gibt nur bool zurück; kein individueller Voice State oder Stop/Loop.

**Technische Umsetzung:**

- AudioVoiceHandle mit Engine-/Device-Scope und Generation definieren.
- Scheduled/Playing/Tail/Fading/Finished Zustände und exakte Sampleposition abbilden.
- Stop/Fade/Parameter Commands und Idempotenz implementieren.
- Asset Lease bis zum Ende von Playback und DSP Tail erhalten.
- Handle Reuse, stale commands, Scope Reset und Release prüfen.

**Abnahme:** AUD-T08–10, T15: kontrolliertes individuelles Playback ohne stale handles.

**Abhängigkeiten:** ENG · P1 | CORE-04 · CORE-P07a · Gemeinsame Handle-, Borrow-, Lease- und Retirement-Konventionen definieren · ENG · P0 | AUD-02 · AUD-P03c · Allgemeine AudioEngine-Fassade und Null-/Offline-Backend bereitstellen · ENG · P0 | AUD-03 · AUD-P04c · Bounded Audio Command Queue und Echtzeit-Ownership umsetzen · ENG · P1 | AUD-04 · AUD-P05c · Shared Audio-Clip-Cache und revisionssichere Leases anbinden

**Quellen (Audit-Stand):** [`engine/include/novacore/platform/AudioOutput.hpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/include/novacore/platform/AudioOutput.hpp) · [`engine/src/platform/AudioOutput.cpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/platform/AudioOutput.cpp)

**Status:** geplant, keine neue Implementierung oder Abnahme. Audit 06.12.2026 · Engine `b1d639714f68d0d472e1cf8e9c56786522a390ef` · Game `2abcee7e51987c221c7bb60c9b6f2874d54ce116` · Game/UI-Pin `4957f2de14a10a8a49c74bc18d77e3904e5375bf`. Vor Umsetzung erneut abgleichen.

**Weitere Teilschritte**

- [ ] AudioVoiceHandle mit Engine-/Device-Scope und Generation definieren <!-- 3e427cff-2b0b-58ac-a4a5-d8a6a8628a94 -->
- [ ] Scheduled/Playing/Tail/Fading/Finished Zustände und exakte Sampleposition abbilden <!-- ba685223-60a7-5ecd-95a1-646c7185d69c -->
- [ ] Stop/Fade/Parameter Commands und Idempotenz implementieren <!-- cc0e14cd-0788-56f7-b193-b765e4e0637f -->
- [ ] Asset Lease bis zum Ende von Playback und DSP Tail erhalten <!-- eecf4b35-1247-5315-b154-5c0a40f7a7a0 -->
- [ ] Handle Reuse, stale commands, Scope Reset und Release prüfen <!-- 869628f6-d637-5217-9750-92c61f4abf92 -->

`ce4abf24-7c72-5232-94a9-4e1ee20920a0` · `Novacore` · `audio` · `AUD-05` · `aaa-plan`
<!-- Nexus 4498c37e-ad9d-514b-988b-276fb7cc5661 | 2026-12-06T16:09:41.713Z | 2026-12-06T16:09:41.713Z -->

<a name="eng-5fc1c954"></a>

## ENG · P1 | AUD-05 · AUD-P05f · Voice Admission, Concurrency Groups und kontrolliertes Stealing entwickeln

**Offen** · Priorität `mid` · Stufe 31 · [02 · NovaCore Engine · Development-Liste](../reference/Entwicklung.md)

**Voraussetzungen**  [ENG · AUD-P05e · Generational Voice Handles und vollständigen Playback-Lifecycle implementieren](#eng-ce4abf24) · [ENG · AUD-P03a · Bestehenden SDL-Voice-Pfad gegen falsche Idle-Erkennung und harte Preemption absichern](#eng-e14bd59e)

**Direkte Folgeaufgaben**  [ENG · AUD-P05g · Logische Sound Instances und Virtualized Loop Playback entwickeln](#eng-5cb17e29)

**Bestand / Quellcode:** Vier SDL Voices mit Prioritäten 0–3; bei gleicher Priorität im vollen Pool Ablehnung.

**Technische Umsetzung:**

- Legacy Prioritäten als Baseline dokumentieren und semantische Kategorien einführen.
- Physical/Logical Voice Caps, Gruppenlimits und wichtige Feedback-Reservation definieren.
- Gleiche Priorität, Age, Audibility und stabile Tie-break Policy testen.
- Stealing mit begrenztem Fade/Tail-Reserve statt hartem Cut evaluieren.
- Admission/Drop/Preempt pro Event protokollieren und 32/64/128 Profile benchmarken.

**Abnahme:** AUD-T06–10, T34: nachvollziehbare bounded Voice Selection, keine Fairnessänderung durch bloße Quality-Stufe.

**Abhängigkeiten:** ENG · P1 | AUD-05 · AUD-P05e · Generational Voice Handles und vollständigen Playback-Lifecycle implementieren · ENG · P0 | AUD-01 · AUD-P03a · Bestehenden SDL-Voice-Pfad gegen falsche Idle-Erkennung und harte Preemption absichern

**Quellen (Audit-Stand):** [`engine/src/platform/AudioOutput.cpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/platform/AudioOutput.cpp) · [`game/src/audio/GameAudio.cpp`](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/audio/GameAudio.cpp) · [`tests/game_audio_tests.cpp`](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/tests/game_audio_tests.cpp)

**Status:** geplant, keine neue Implementierung oder Abnahme. Audit 06.12.2026 · Engine `b1d639714f68d0d472e1cf8e9c56786522a390ef` · Game `2abcee7e51987c221c7bb60c9b6f2874d54ce116` · Game/UI-Pin `4957f2de14a10a8a49c74bc18d77e3904e5375bf`. Vor Umsetzung erneut abgleichen.

**Weitere Teilschritte**

- [ ] Legacy Prioritäten als Baseline dokumentieren und semantische Kategorien einführen <!-- 910fb861-143c-502f-bad2-3ecc70be269f -->
- [ ] Physical/Logical Voice Caps, Gruppenlimits und wichtige Feedback-Reservation definieren <!-- ef796ce1-d0d8-5cb5-a5c2-d8ed37d68402 -->
- [ ] Gleiche Priorität, Age, Audibility und stabile Tie-break Policy testen <!-- ab7573ee-15ac-59d1-87bc-ee707c475ef8 -->
- [ ] Stealing mit begrenztem Fade/Tail-Reserve statt hartem Cut evaluieren <!-- db0684e6-9d48-5eb9-bb04-4075822d86c2 -->
- [ ] Admission/Drop/Preempt pro Event protokollieren und 32/64/128 Profile benchmarken <!-- 9e49e9d7-ccdb-5a51-bebb-bcf8c664efb3 -->

`5fc1c954-c8db-5bf4-ad77-eb7ddbc5be02` · `Novacore` · `audio` · `AUD-05` · `aaa-plan`
<!-- Nexus 814d8400-64e7-597f-9dcc-526f581cd2d0 | 2026-12-06T16:09:41.713Z | 2026-12-06T16:09:41.713Z -->

<a name="eng-5cb17e29"></a>

## ENG · P1 | AUD-05 · AUD-P05g · Logische Sound Instances und Virtualized Loop Playback entwickeln

**Offen** · Priorität `mid` · Stufe 32 · [02 · NovaCore Engine · Development-Liste](../reference/Entwicklung.md)

**Voraussetzungen**  [ENG · AUD-P05f · Voice Admission, Concurrency Groups und kontrolliertes Stealing entwickeln](#eng-5fc1c954)

**Direkte Folgeaufgaben**  [NEM · AUD-P07c · Movement-Abilities und kontinuierliche Surface Loops konsumieren](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/AUD.md#nem-39d645e1) · [ENG · AUD-P09b · Audio Environment Regions und World Cell Residency anbinden](#eng-b1f52599)

**Bestand / Quellcode:** Kontinuierliche Voices und Virtualisierung fehlen.

**Technische Umsetzung:**

- Logical- und Physical-Voice-Speicher getrennt budgetieren.
- Virtualized Loop Sampleposition und gültige Loop Region fortführen.
- Ausgelaufene One-shots nicht verspätet neu starten.
- Reactivation mit kontrolliertem Gain-/DSP-State und ohne doppelte Voice organisieren.
- Stress mit 64/256/1024 logischen Instanzen und Scope-Wechsel durchführen.

**Abnahme:** AUD-T10, T15, T34: Loop-Kontinuität und bounded Lifetime.

**Abhängigkeiten:** ENG · P1 | AUD-05 · AUD-P05f · Voice Admission, Concurrency Groups und kontrolliertes Stealing entwickeln

**Quellen (Audit-Stand):** [`engine/include/novacore/platform/AudioOutput.hpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/include/novacore/platform/AudioOutput.hpp) · [`game/src/audio/GameAudio.cpp`](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/audio/GameAudio.cpp)

**Status:** geplant, keine neue Implementierung oder Abnahme. Audit 06.12.2026 · Engine `b1d639714f68d0d472e1cf8e9c56786522a390ef` · Game `2abcee7e51987c221c7bb60c9b6f2874d54ce116` · Game/UI-Pin `4957f2de14a10a8a49c74bc18d77e3904e5375bf`. Vor Umsetzung erneut abgleichen.

**Weitere Teilschritte**

- [ ] Logical- und Physical-Voice-Speicher getrennt budgetieren <!-- 8463d35a-0c86-5eba-a615-1b79b55f8ea2 -->
- [ ] Virtualized Loop Sampleposition und gültige Loop Region fortführen <!-- 3824cdd6-cbf2-508a-9d2a-9aa60156f322 -->
- [ ] Ausgelaufene One-shots nicht verspätet neu starten <!-- 59cc7a42-95f4-5ef4-8a46-60ed903c60c9 -->
- [ ] Reactivation mit kontrolliertem Gain-/DSP-State und ohne doppelte Voice organisieren <!-- bdf75837-09c1-5223-82d4-f674d38ee9ad -->
- [ ] Stress mit 64/256/1024 logischen Instanzen und Scope-Wechsel durchführen <!-- 52ed10c7-6c0f-59b1-ad3f-2e98809ebc7b -->

`5cb17e29-75da-518a-ba62-47cdfa8fe322` · `Novacore` · `audio` · `AUD-05` · `aaa-plan`
<!-- Nexus a172f1bc-7bc3-56a7-91c1-c99979224e47 | 2026-12-06T16:09:41.713Z | 2026-12-06T16:09:41.713Z -->

<a name="eng-71b80897"></a>

## ENG · P1 | AUD-05 · AUD-P05h · Hierarchische Audio Busse und typisierten DSP Graph entwickeln

**Offen** · Priorität `mid` · Stufe 31 · [02 · NovaCore Engine · Development-Liste](../reference/Entwicklung.md)

**Voraussetzungen**  [ENG · CORE-P09a · Stabile Component Schema IDs und Property Reflection Registry entwickeln](CORE.md#eng-52df5ff5) · [ENG · AUD-P04c · Bounded Audio Command Queue und Echtzeit-Ownership umsetzen](#eng-0e6f016a) · [ENG · AUD-P05e · Generational Voice Handles und vollständigen Playback-Lifecycle implementieren](#eng-ce4abf24)

**Direkte Folgeaufgaben**  [ENG · AUD-P05i · Master Processing, Metering und Dynamic-Range-Profile evaluieren](#eng-116a04d5) · [NEM · AUD-P05j · Audio Settings in GameSettings und bestehende Persistenz integrieren](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/AUD.md#nem-2632c508) · [ENG · AUD-P06b · Stereo Spatializer und validierte räumliche Sound Profiles entwickeln](#eng-4f4921e3) · [ENG · AUD-P08c · Acoustic Rooms, Portals und Reverb Sends integrieren](#eng-a38439a8) · [NEM · AUD-P09d · Optionalen Music-/Menu-Audio-Consumer entwickeln und validieren](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/AUD.md#nem-f3e8315b) · [NEM · AUD-P09g · Separaten optionalen Voice-Chat-Medienpfad evaluieren](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/AUD.md#nem-0a70d43d) · [ENG · AUD-P01c · Audio Trace, Mixer-Metriken und blockbasierte Echtzeit-Diagnostics bereitstellen](#eng-d23fe0df) · [STU · AUD-P10a · Sound Browser und Waveform Preview in bestehenden Content-Bereich integrieren](../../studio/tasks/AUD.md#stu-402cb1ef)

**Bestand / Quellcode:** Aktuell 0,95/4 fester Stream Gain; kein Bus-Graph oder individueller Gain.

**Technische Umsetzung:**

- Master, Character, World, Environment, UI, Music und Voice-Busse mit stabilen IDs definieren.
- Gain/Mute, Parent, Send, Effect Chain und Budget validieren.
- Graph-Zyklen ablehnen, vorbereiteten Graph an Blockgrenze publizieren.
- Gemeinsame Reverb Sends statt unnötiger per-source Vollinstanzen ermöglichen.
- Offline Summe, Gain, Routing und Graph Reload als analytische Fixtures prüfen.

**Abnahme:** AUD-T32, T34: korrekter Mix, bounded Graph und keine unerlaubten Callback-Allokationen.

**Abhängigkeiten:** ENG · P1 | CORE-08 · CORE-P09a · Stabile Component Schema IDs und Property Reflection Registry entwickeln · ENG · P0 | AUD-03 · AUD-P04c · Bounded Audio Command Queue und Echtzeit-Ownership umsetzen · ENG · P1 | AUD-05 · AUD-P05e · Generational Voice Handles und vollständigen Playback-Lifecycle implementieren

**Quellen (Audit-Stand):** [`engine/src/platform/AudioOutput.cpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/platform/AudioOutput.cpp) · [miniaudio Manual](https://miniaud.io/docs/manual/)

**Status:** geplant, keine neue Implementierung oder Abnahme. Audit 06.12.2026 · Engine `b1d639714f68d0d472e1cf8e9c56786522a390ef` · Game `2abcee7e51987c221c7bb60c9b6f2874d54ce116` · Game/UI-Pin `4957f2de14a10a8a49c74bc18d77e3904e5375bf`. Vor Umsetzung erneut abgleichen.

**Weitere Teilschritte**

- [ ] Master, Character, World, Environment, UI, Music und Voice-Busse mit stabilen IDs definieren <!-- b8c7af40-01b7-5a0c-8bcf-300a1bef95e3 -->
- [ ] Gain/Mute, Parent, Send, Effect Chain und Budget validieren <!-- d7eb4bfa-587e-5e6d-95d3-83b97b7561cb -->
- [ ] Graph-Zyklen ablehnen, vorbereiteten Graph an Blockgrenze publizieren <!-- f14d515e-f461-55c9-b6d6-ef99d5147286 -->
- [ ] Gemeinsame Reverb Sends statt unnötiger per-source Vollinstanzen ermöglichen <!-- ed5cec9a-8ea2-5a25-84e8-eb9ee8d93876 -->
- [ ] Offline Summe, Gain, Routing und Graph Reload als analytische Fixtures prüfen <!-- e18f3e71-140a-5d47-9429-c5ef7389da23 -->

`71b80897-4c27-5e63-83d2-01e818673299` · `Novacore` · `audio` · `AUD-05` · `aaa-plan`
<!-- Nexus 9c687df2-94af-5aad-bb1d-c6c8e32f2a13 | 2026-12-06T16:09:41.713Z | 2026-12-06T16:09:41.713Z -->

<a name="eng-116a04d5"></a>

## ENG · P1 | AUD-05 · AUD-P05i · Master Processing, Metering und Dynamic-Range-Profile evaluieren

**Offen** · Priorität `mid` · Stufe 32 · [02 · NovaCore Engine · Development-Liste](../reference/Entwicklung.md)

**Voraussetzungen**  [ENG · CORE-P10b · Gemeinsame Trace-/Metrics-API und CPU Critical Path messen](CORE.md#eng-1fb8628e) · [ENG · AUD-P05h · Hierarchische Audio Busse und typisierten DSP Graph entwickeln](#eng-71b80897)

**Direkte Folgeaufgaben**  [NEM · AUD-P05j · Audio Settings in GameSettings und bestehende Persistenz integrieren](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/AUD.md#nem-2632c508) · [STU · AUD-P10c · Mixer-, Attenuation- und Voice-Inspector in Studio integrieren](../../studio/tasks/AUD.md#stu-9861331c) · [ENG · AUD-P01d · Audio Engine Contract-, Device- und Real-time-Soak-Gates abnehmen](#eng-0ddfb433)

**Bestand / Quellcode:** Synthetische Samples sind tanh-begrenzt, kein dynamischer Master Limiter im alten Pfad.

**Technische Umsetzung:**

- Float32 Mixing, Finite-Checks und definierte Ausgabegrenzen prüfen.
- Gain-Ramps, RMS/Peak-Metering und geeigneten Output Limiter evaluieren.
- Lookahead/Latenz des Limiters ausdrücklich messen.
- Standard und reduzierte Dynamikprofile mit identischen Testsignalen vergleichen.
- Clipping, Summation, Silence und Audio Callback Deadline prüfen.

**Abnahme:** AUD-T32, T34: numerisch gültiger Output und dokumentierte Latenz, keine Hörabnahme ohne Hardware.

**Abhängigkeiten:** ENG · P1 | CORE-10 · CORE-P10b · Gemeinsame Trace-/Metrics-API und CPU Critical Path messen · ENG · P1 | AUD-05 · AUD-P05h · Hierarchische Audio Busse und typisierten DSP Graph entwickeln

**Quellen (Audit-Stand):** [`engine/src/platform/AudioOutput.cpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/platform/AudioOutput.cpp) · [miniaudio Manual](https://miniaud.io/docs/manual/)

**Status:** geplant, keine neue Implementierung oder Abnahme. Audit 06.12.2026 · Engine `b1d639714f68d0d472e1cf8e9c56786522a390ef` · Game `2abcee7e51987c221c7bb60c9b6f2874d54ce116` · Game/UI-Pin `4957f2de14a10a8a49c74bc18d77e3904e5375bf`. Vor Umsetzung erneut abgleichen.

**Weitere Teilschritte**

- [ ] Float32 Mixing, Finite-Checks und definierte Ausgabegrenzen prüfen <!-- 1388fdc3-6317-55ae-b87e-2da746320008 -->
- [ ] Gain-Ramps, RMS/Peak-Metering und geeigneten Output Limiter evaluieren <!-- e5101c60-80c3-5ae2-ab43-689f7df1da37 -->
- [ ] Lookahead/Latenz des Limiters ausdrücklich messen <!-- 50109dff-bf69-5561-81eb-80542d790ed8 -->
- [ ] Standard und reduzierte Dynamikprofile mit identischen Testsignalen vergleichen <!-- bd23ba96-c530-5e57-b649-76925c7a2aaa -->
- [ ] Clipping, Summation, Silence und Audio Callback Deadline prüfen <!-- 11965c3a-40ff-5177-b5ac-cf03494e314d -->

`116a04d5-5c10-5fd5-ba15-14cd056fab24` · `Novacore` · `audio` · `AUD-05` · `aaa-plan`
<!-- Nexus 6156b8b5-7e91-5c11-a04b-e8f1e3baa32e | 2026-12-06T16:09:41.713Z | 2026-12-06T16:09:41.713Z -->

<a name="eng-6347fb28"></a>

## ENG · P1 | AUD-06 · AUD-P06a · Listener-/Emitter-Handles und Coordinate Adapter definieren

**Offen** · Priorität `mid` · Stufe 29 · [02 · NovaCore Engine · Development-Liste](../reference/Entwicklung.md)

**Voraussetzungen**  [ENG · CORE-P07a · Gemeinsame Handle-, Borrow-, Lease- und Retirement-Konventionen definieren](CORE.md#eng-18ba151c) · [ENG · CORE-P06c · World-lokale Entity-Hierarchie und Dirty Transform Evaluation schneiden](CORE.md#eng-33dd1ef3) · [ENG · AUD-P03c · Allgemeine AudioEngine-Fassade und Null-/Offline-Backend bereitstellen](#eng-9ef30fbf) · [ENG · AUD-P04c · Bounded Audio Command Queue und Echtzeit-Ownership umsetzen](#eng-0e6f016a)

**Direkte Folgeaufgaben**  [ENG · AUD-P06b · Stereo Spatializer und validierte räumliche Sound Profiles entwickeln](#eng-4f4921e3) · [NEM · AUD-P06d · Lokale Audio-Perspektive aus Camera-/Character-Vertrag publizieren](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/AUD.md#nem-58442889) · [ENG · AUD-P07a · Gemeinsamen Surface-Audio-Contact-Vertrag definieren](#eng-28b309d9) · [ENG · AUD-P08a · Akustische Material- und Geometry-Policies im World Contract ergänzen](#eng-0f13a5fb) · [ENG · AUD-P09b · Audio Environment Regions und World Cell Residency anbinden](#eng-b1f52599) · [NEM · AUD-P09e · Remote Audio Events in vorhandene NET-/GPL-Presentation-Verträge integrieren](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/AUD.md#nem-435c104c)

**Bestand / Quellcode:** AudioOutput besitzt keine Position, Orientierung, Geschwindigkeit oder Emitter Identity.

**Technische Umsetzung:**

- World-space Position, Forward/Up, Velocity, World Revision und Presentation Time typisieren.
- RH/Y-up/+Z Gameplay Forward und Backend-Achsen explizit abbilden.
- Emitter Scope und Stable Handle an CORE/World Lifetime binden.
- Invalid/degenerate Orientation, Teleport und Reset als Fixture definieren.
- Listener-/Emitter-Publication als immutable Snapshot an Audio übergeben.

**Abnahme:** AUD-T17, T21: Links/Rechts/Oben/Hinten korrekt, keine Cross-World-Emitter.

**Abhängigkeiten:** ENG · P1 | CORE-04 · CORE-P07a · Gemeinsame Handle-, Borrow-, Lease- und Retirement-Konventionen definieren · ENG · P1 | CORE-03 · CORE-P06c · World-lokale Entity-Hierarchie und Dirty Transform Evaluation schneiden · ENG · P0 | AUD-02 · AUD-P03c · Allgemeine AudioEngine-Fassade und Null-/Offline-Backend bereitstellen · ENG · P0 | AUD-03 · AUD-P04c · Bounded Audio Command Queue und Echtzeit-Ownership umsetzen

**Quellen (Audit-Stand):** [`engine/include/novacore/platform/AudioOutput.hpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/include/novacore/platform/AudioOutput.hpp) · [`game/src/player/PlayerCameraRig.cpp`](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/player/PlayerCameraRig.cpp) · [`engine/include/novacore/physics/CharacterController.hpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/include/novacore/physics/CharacterController.hpp)

**Status:** geplant, keine neue Implementierung oder Abnahme. Audit 06.12.2026 · Engine `b1d639714f68d0d472e1cf8e9c56786522a390ef` · Game `2abcee7e51987c221c7bb60c9b6f2874d54ce116` · Game/UI-Pin `4957f2de14a10a8a49c74bc18d77e3904e5375bf`. Vor Umsetzung erneut abgleichen.

**Weitere Teilschritte**

- [ ] World-space Position, Forward/Up, Velocity, World Revision und Presentation Time typisieren <!-- 38b8894e-a2b7-561f-a52f-9cc39951f79b -->
- [ ] RH/Y-up/+Z Gameplay Forward und Backend-Achsen explizit abbilden <!-- 8915dd20-cf5b-54df-ba84-9b5c8381cb7d -->
- [ ] Emitter Scope und Stable Handle an CORE/World Lifetime binden <!-- 52b9f6ac-b632-5011-bedb-58ffbcd549b5 -->
- [ ] Invalid/degenerate Orientation, Teleport und Reset als Fixture definieren <!-- f1eff76b-40db-557f-b8de-23c88aa8f6a6 -->
- [ ] Listener-/Emitter-Publication als immutable Snapshot an Audio übergeben <!-- e9561263-7ec9-51c2-a71c-2837375077e5 -->

`6347fb28-e38f-5bcf-903e-d337fb2d2abe` · `Novacore` · `audio` · `AUD-06` · `aaa-plan`
<!-- Nexus 0960d2fb-cdab-5ccf-acd7-c36950e3cbd1 | 2026-12-06T16:09:41.713Z | 2026-12-06T16:09:41.713Z -->

<a name="eng-4f4921e3"></a>

## ENG · P1 | AUD-06 · AUD-P06b · Stereo Spatializer und validierte räumliche Sound Profiles entwickeln

**Offen** · Priorität `mid` · Stufe 32 · [02 · NovaCore Engine · Development-Liste](../reference/Entwicklung.md)

**Voraussetzungen**  [ENG · CORE-P09a · Stabile Component Schema IDs und Property Reflection Registry entwickeln](CORE.md#eng-52df5ff5) · [ENG · AUD-P06a · Listener-/Emitter-Handles und Coordinate Adapter definieren](#eng-6347fb28) · [ENG · AUD-P05h · Hierarchische Audio Busse und typisierten DSP Graph entwickeln](#eng-71b80897)

**Direkte Folgeaufgaben**  [ENG · AUD-P06c · Optionalen HRTF-Spatializer mit Steam Audio evaluieren](#eng-c84a83fb) · [ENG · AUD-P08b · Budgetierte Direct Sound-/Occlusion-Queries außerhalb des Audio-Pfads entwickeln](#eng-de2be121) · [NEM · AUD-P09f · Entfernte Character Emitter unabhängig von Render Visibility betreiben](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/AUD.md#nem-bb737a4c) · [STU · AUD-P10c · Mixer-, Attenuation- und Voice-Inspector in Studio integrieren](../../studio/tasks/AUD.md#stu-9861331c)

**Bestand / Quellcode:** Mono Queue hat keine Distance Attenuation oder Directivity.

**Technische Umsetzung:**

- Equal-power Panning als analytische Referenz implementieren.
- Distance Curve, Reference/Max Distance, Spatial Blend und optionale Directivity definieren.
- 2D UI/Music, listener-relative, World Point und Area/Region unterscheiden.
- Parameter-Ramps und optionalen Doppler mit Teleport-Reset evaluieren.
- Stereo-Signalparität und ungültige Parameter testen.

**Abnahme:** AUD-T17–19: korrekte Kanäle, endliche Gains, klarer Stereo-Fallback.

**Abhängigkeiten:** ENG · P1 | CORE-08 · CORE-P09a · Stabile Component Schema IDs und Property Reflection Registry entwickeln · ENG · P1 | AUD-06 · AUD-P06a · Listener-/Emitter-Handles und Coordinate Adapter definieren · ENG · P1 | AUD-05 · AUD-P05h · Hierarchische Audio Busse und typisierten DSP Graph entwickeln

**Quellen (Audit-Stand):** [`engine/include/novacore/platform/AudioOutput.hpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/include/novacore/platform/AudioOutput.hpp) · [miniaudio Manual](https://miniaud.io/docs/manual/)

**Status:** geplant, keine neue Implementierung oder Abnahme. Audit 06.12.2026 · Engine `b1d639714f68d0d472e1cf8e9c56786522a390ef` · Game `2abcee7e51987c221c7bb60c9b6f2874d54ce116` · Game/UI-Pin `4957f2de14a10a8a49c74bc18d77e3904e5375bf`. Vor Umsetzung erneut abgleichen.

**Weitere Teilschritte**

- [ ] Equal-power Panning als analytische Referenz implementieren <!-- 296a11ae-e6ac-5db6-a490-53cd56f4de1a -->
- [ ] Distance Curve, Reference/Max Distance, Spatial Blend und optionale Directivity definieren <!-- 73ff258d-3559-520a-bd76-94598f09dc5c -->
- [ ] 2D UI/Music, listener-relative, World Point und Area/Region unterscheiden <!-- 65a29c24-d6f6-5e58-ba20-94e2000d37f9 -->
- [ ] Parameter-Ramps und optionalen Doppler mit Teleport-Reset evaluieren <!-- c9455a60-f344-5bd3-a873-d940761ed1fa -->
- [ ] Stereo-Signalparität und ungültige Parameter testen <!-- f055d304-f8a2-5f75-bf11-b21d9c7e379d -->

`4f4921e3-e4c6-545f-99a0-fe6643263091` · `Novacore` · `audio` · `AUD-06` · `aaa-plan`
<!-- Nexus 2a9975f7-442a-58eb-9512-0a2bf17e0efc | 2026-12-06T16:09:41.713Z | 2026-12-06T16:09:41.713Z -->

<a name="eng-c84a83fb"></a>

## ENG · P1 | AUD-06 · AUD-P06c · Optionalen HRTF-Spatializer mit Steam Audio evaluieren

**Offen** · Priorität `mid` · Stufe 33 · [02 · NovaCore Engine · Development-Liste](../reference/Entwicklung.md)

**Voraussetzungen**  [ENG · Provenance-/Lizenz-Policy und Asset-Review-Vertrag entwerfen](AST.md#eng-a2aaf172) · [ENG · CORE-P10a · Core-/ECS-Buildgrenzen und öffentliche Backend-Fassade vorbereiten](CORE.md#eng-6a0def20) · [ENG · AUD-P06b · Stereo Spatializer und validierte räumliche Sound Profiles entwickeln](#eng-4f4921e3) · [ENG · AUD-P03b · SDL-Referenz und miniaudio-Backend-Piloten vergleichen](#eng-db361d92) · [ENG · AUD-P04b · Sample Clock und blockgenaues Audio Scheduling entwickeln](#eng-6f69b357)

**Direkte Folgeaufgaben**  [ENG · AUD-P08d · Steam Audio Acoustic Bake und versionierte Probe Cells evaluieren](#eng-67984852) · [ENG · AUD-P01d · Audio Engine Contract-, Device- und Real-time-Soak-Gates abnehmen](#eng-0ddfb433)

**Bestand / Quellcode:** Keine HRTF im aktuellen Runtime-Code. Steam Audio als optionaler DSP-/Acoustic-Kandidat.

**Technische Umsetzung:**

- Exakten SDK-Pin, Apache-2.0- und HRTF/SOFA-Dataset-Rechte prüfen.
- DSP Frame Size und Sample Rate an Block Adapter anbinden.
- Richtungsinterpolation, HRTF Filter/Tails und Budget pro Voice messen.
- Stereo-Fallback bei fehlender Unterstützung ohne doppelte Spatialization sicherstellen.
- Kopfhörer-Hörtest links/rechts, vorne/hinten, Höhe und Rotation mit mehreren Quellen durchführen.

**Abnahme:** AUD-T20, T34, T36: numerische und getrennte tatsächliche Hörabnahme, keine garantierte Verbesserung für jedes Gehör.

**Abhängigkeiten:** ENG · P1 | AST-03 · Provenance-/Lizenz-Policy und Asset-Review-Vertrag entwerfen · ENG · P1 | CORE-09 · CORE-P10a · Core-/ECS-Buildgrenzen und öffentliche Backend-Fassade vorbereiten · ENG · P1 | AUD-06 · AUD-P06b · Stereo Spatializer und validierte räumliche Sound Profiles entwickeln · ENG · P0 | AUD-02 · AUD-P03b · SDL-Referenz und miniaudio-Backend-Piloten vergleichen · ENG · P0 | AUD-03 · AUD-P04b · Sample Clock und blockgenaues Audio Scheduling entwickeln

**Quellen (Audit-Stand):** [Steam Audio C API](https://valvesoftware.github.io/steam-audio/doc/capi/) · [miniaudio Manual](https://miniaud.io/docs/manual/) · [OpenAL Soft](https://github.com/kcat/openal-soft)

**Status:** geplant, keine neue Implementierung oder Abnahme. Audit 06.12.2026 · Engine `b1d639714f68d0d472e1cf8e9c56786522a390ef` · Game `2abcee7e51987c221c7bb60c9b6f2874d54ce116` · Game/UI-Pin `4957f2de14a10a8a49c74bc18d77e3904e5375bf`. Vor Umsetzung erneut abgleichen.

**Weitere Teilschritte**

- [ ] Exakten SDK-Pin, Apache-2.0- und HRTF/SOFA-Dataset-Rechte prüfen <!-- c1a8aa13-45a0-5d21-966f-dae2bf1b8b89 -->
- [ ] DSP Frame Size und Sample Rate an Block Adapter anbinden <!-- d2a20838-1f3e-5e87-87d4-6154cbd112ef -->
- [ ] Richtungsinterpolation, HRTF Filter/Tails und Budget pro Voice messen <!-- 1c1a6882-8f66-5919-8600-429ea6689f8d -->
- [ ] Stereo-Fallback bei fehlender Unterstützung ohne doppelte Spatialization sicherstellen <!-- eb39ea78-4263-5114-96e9-b7fbfffcc567 -->
- [ ] Kopfhörer-Hörtest links/rechts, vorne/hinten, Höhe und Rotation mit mehreren Quellen durchführen <!-- b7b66545-28b3-5ece-8a0a-38f748692681 -->

`c84a83fb-d716-550d-8c34-eb549f750926` · `Novacore` · `audio` · `AUD-06` · `aaa-plan`
<!-- Nexus b357f7ea-7ad4-54ca-b713-18a7f0f06d23 | 2026-12-06T16:09:41.713Z | 2026-12-06T16:09:41.713Z -->

<a name="eng-28b309d9"></a>

## ENG · P1 | AUD-07 · AUD-P07a · Gemeinsamen Surface-Audio-Contact-Vertrag definieren

**Offen** · Priorität `mid` · Stufe 30 · [02 · NovaCore Engine · Development-Liste](../reference/Entwicklung.md)

**Voraussetzungen**  [ENG · Material-/Shader-Asset-Cook und Surface-Type-Referenzen definieren](AST.md#eng-89dd22b8) · [ENG · Collision-/Surface-Cook-Vertrag für Render, Physics und Server](AST.md#eng-24e48618) · [ENG · Physics Material Registry und Surface Response aus AST anbinden](PHY.md#eng-df81c9b9) · [ENG · Movement Events, Presentation Dedup und Animation-/Audio-Vertrag definieren](MOV.md#eng-fc60e4e4) · [ENG · WLD-P08c · Typed Environment-, Light- und Surface-Regionen als World-Verträge entwickeln](WLD.md#eng-f81f8311) · [ENG · AUD-P02a · Audio Event Request als typisierten Consumer gemeinsamer Gameplay-Events definieren](#eng-edc58c6e) · [ENG · AUD-P06a · Listener-/Emitter-Handles und Coordinate Adapter definieren](#eng-6347fb28)

**Direkte Folgeaufgaben**  [NEM · AUD-P07b · Footstep- und Landing-Cues mit Surface und bestätigter Intensität verbinden](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/AUD.md#nem-cff70c1c) · [ENG · AUD-P08a · Akustische Material- und Geometry-Policies im World Contract ergänzen](#eng-0f13a5fb) · [STU · AUD-P10b · Sound Event Designer und Surface-/Action-Mapping authoren](../../studio/tasks/AUD.md#stu-0c25fcd6)

**Bestand / Quellcode:** Physics SurfaceKind ist Floor/Wall/Ramp usw., nicht akustisches Material; Ground-ID und Kontaktinformationen vorhanden.

**Technische Umsetzung:**

- AST/WLD SurfaceTypeId und PHY Contact Result referenzieren statt neue Material Registry.
- Kontaktart, Position, Normal, Seite, Intensität und Zeit typisieren.
- Fallback für unbekannte Oberfläche sowie Support-relative Kontaktposition definieren.
- ANM Foot Marker nur als Timing/Presentation nutzen, PHY bestätigt die Oberfläche.
- Surface Mapping für Metall, Beton, Stein, Kies, Erde, Gras, Holz, Wasser, Schnee, Eis als geplante Library dokumentieren.

**Abnahme:** AUD-T22–24: korrekte gemeinsame Surface Identity, kein Audio-eigener Physics State.

**Abhängigkeiten:** ENG · P1 | AST-05 · Material-/Shader-Asset-Cook und Surface-Type-Referenzen definieren · ENG · P1 | AST-05 · Collision-/Surface-Cook-Vertrag für Render, Physics und Server · ENG · P1 | PHY-07 · Physics Material Registry und Surface Response aus AST anbinden · ENG · P1 | MOV-09 · Movement Events, Presentation Dedup und Animation-/Audio-Vertrag definieren · ENG · P1 | WLD-08 · WLD-P08c · Typed Environment-, Light- und Surface-Regionen als World-Verträge entwickeln · ENG · P0 | AUD-01 · AUD-P02a · Audio Event Request als typisierten Consumer gemeinsamer Gameplay-Events definieren · ENG · P1 | AUD-06 · AUD-P06a · Listener-/Emitter-Handles und Coordinate Adapter definieren

**Quellen (Audit-Stand):** [`engine/include/novacore/physics/CharacterController.hpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/include/novacore/physics/CharacterController.hpp) · [`game/include/nemisis/dev/GreyboxCollision.hpp`](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/include/nemisis/dev/GreyboxCollision.hpp) · [`game/src/movement/FacilityMotor.cpp`](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/movement/FacilityMotor.cpp) · [`game/src/player/PlayerAnimation.cpp`](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/player/PlayerAnimation.cpp)

**Status:** geplant, keine neue Implementierung oder Abnahme. Audit 06.12.2026 · Engine `b1d639714f68d0d472e1cf8e9c56786522a390ef` · Game `2abcee7e51987c221c7bb60c9b6f2874d54ce116` · Game/UI-Pin `4957f2de14a10a8a49c74bc18d77e3904e5375bf`. Vor Umsetzung erneut abgleichen.

**Weitere Teilschritte**

- [ ] AST/WLD SurfaceTypeId und PHY Contact Result referenzieren statt neue Material Registry <!-- 3811178d-2e75-5f78-b54e-9dfe907ad77e -->
- [ ] Kontaktart, Position, Normal, Seite, Intensität und Zeit typisieren <!-- c568191d-0567-5c52-81ab-f01f143b5470 -->
- [ ] Fallback für unbekannte Oberfläche sowie Support-relative Kontaktposition definieren <!-- bb9eb2c6-b915-5e81-a7b6-ddf76494ae82 -->
- [ ] ANM Foot Marker nur als Timing/Presentation nutzen, PHY bestätigt die Oberfläche <!-- ef7effad-302f-5383-8652-3ab8fb416aa1 -->
- [ ] Surface Mapping für Metall, Beton, Stein, Kies, Erde, Gras, Holz, Wasser, Schnee, Eis als geplante Library dokumentieren <!-- 638dd11c-b680-5579-98c9-4b905561f191 -->

`28b309d9-ad80-5056-a5d8-3542293fdbc3` · `Novacore` · `audio` · `AUD-07` · `aaa-plan`
<!-- Nexus caeeacbf-f35c-5c13-a069-58439fa3a47d | 2026-12-06T16:09:41.713Z | 2026-12-06T16:09:41.713Z -->

<a name="eng-0f13a5fb"></a>

## ENG · P1 | AUD-08 · AUD-P08a · Akustische Material- und Geometry-Policies im World Contract ergänzen

**Offen** · Priorität `mid` · Stufe 31 · [02 · NovaCore Engine · Development-Liste](../reference/Entwicklung.md)

**Voraussetzungen**  [ENG · Collision-/Surface-Cook-Vertrag für Render, Physics und Server](AST.md#eng-24e48618) · [ENG · Physics Material Registry und Surface Response aus AST anbinden](PHY.md#eng-df81c9b9) · [ENG · WLD-P09a · Gameplay-/Visual-World-Package und getrennte Revisionsverträge spezifizieren](WLD.md#eng-776a2f5e) · [ENG · WLD-P08c · Typed Environment-, Light- und Surface-Regionen als World-Verträge entwickeln](WLD.md#eng-f81f8311) · [ENG · AUD-P07a · Gemeinsamen Surface-Audio-Contact-Vertrag definieren](#eng-28b309d9) · [ENG · AUD-P06a · Listener-/Emitter-Handles und Coordinate Adapter definieren](#eng-6347fb28)

**Direkte Folgeaufgaben**  [ENG · AUD-P08b · Budgetierte Direct Sound-/Occlusion-Queries außerhalb des Audio-Pfads entwickeln](#eng-de2be121) · [ENG · AUD-P08c · Acoustic Rooms, Portals und Reverb Sends integrieren](#eng-a38439a8)

**Bestand / Quellcode:** Keine Acoustic Materials oder Occlusion. Gameplay Collision ist nicht identisch mit akustischer Geometrie.

**Technische Umsetzung:**

- AcousticMaterialId mit frequenzbandbezogener Absorption/Transmission und Scattering validieren.
- Massive Wände, Öffnungen, Türen, dekorative Meshes und unsichtbare Gameplay-Grenzen explizit klassifizieren.
- World Object/Material-Revisions und akustische Geometry-Cook-Inputs aus WLD beziehen.
- Quellen, zulässige Parameter und Consumer-Kompatibilität dokumentieren.
- Analytische Outdoor/Indoor/Connected-Room Fixtures erstellen.

**Abnahme:** AUD-T26–28: keine implizite akustische Wand aus reinem Gameplay Collider.

**Abhängigkeiten:** ENG · P1 | AST-05 · Collision-/Surface-Cook-Vertrag für Render, Physics und Server · ENG · P1 | PHY-07 · Physics Material Registry und Surface Response aus AST anbinden · ENG · P1 | WLD-04 · WLD-P09a · Gameplay-/Visual-World-Package und getrennte Revisionsverträge spezifizieren · ENG · P1 | WLD-08 · WLD-P08c · Typed Environment-, Light- und Surface-Regionen als World-Verträge entwickeln · ENG · P1 | AUD-07 · AUD-P07a · Gemeinsamen Surface-Audio-Contact-Vertrag definieren · ENG · P1 | AUD-06 · AUD-P06a · Listener-/Emitter-Handles und Coordinate Adapter definieren

**Quellen (Audit-Stand):** [`engine/include/novacore/physics/CharacterController.hpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/include/novacore/physics/CharacterController.hpp) · [Steam Audio C API](https://valvesoftware.github.io/steam-audio/doc/capi/)

**Status:** geplant, keine neue Implementierung oder Abnahme. Audit 06.12.2026 · Engine `b1d639714f68d0d472e1cf8e9c56786522a390ef` · Game `2abcee7e51987c221c7bb60c9b6f2874d54ce116` · Game/UI-Pin `4957f2de14a10a8a49c74bc18d77e3904e5375bf`. Vor Umsetzung erneut abgleichen.

**Weitere Teilschritte**

- [ ] AcousticMaterialId mit frequenzbandbezogener Absorption/Transmission und Scattering validieren <!-- 4b2c89e8-1c00-5d7a-a138-38a38e292bdd -->
- [ ] Massive Wände, Öffnungen, Türen, dekorative Meshes und unsichtbare Gameplay-Grenzen explizit klassifizieren <!-- 6addc046-efac-5e53-ba99-6055d023726d -->
- [ ] World Object/Material-Revisions und akustische Geometry-Cook-Inputs aus WLD beziehen <!-- 9e01daec-9b85-5317-8362-138190f0a134 -->
- [ ] Quellen, zulässige Parameter und Consumer-Kompatibilität dokumentieren <!-- 10d796df-ff17-5047-9b0c-703f9630506b -->
- [ ] Analytische Outdoor/Indoor/Connected-Room Fixtures erstellen <!-- e7ca9f97-9f05-5317-b8b9-c6c75b8cae35 -->

`0f13a5fb-d4ae-55cb-aba0-88de0f3634ba` · `Novacore` · `audio` · `AUD-08` · `aaa-plan`
<!-- Nexus 6cd5e9e9-1658-51f5-8ccf-dd6dccdac033 | 2026-12-06T16:09:41.713Z | 2026-12-06T16:09:41.713Z -->

<a name="eng-de2be121"></a>

## ENG · P1 | AUD-08 · AUD-P08b · Budgetierte Direct Sound-/Occlusion-Queries außerhalb des Audio-Pfads entwickeln

**Offen** · Priorität `mid` · Stufe 33 · [02 · NovaCore Engine · Development-Liste](../reference/Entwicklung.md)

**Voraussetzungen**  [ENG · Physics Hot Data, Query Scratch und Batch-Queries benchmarken](PHY.md#eng-5fbcd0c4) · [ENG · CORE-P08a · Gemeinsame Job-Fassade und enkiTS-/Taskflow-Pilot benchmarken](CORE.md#eng-1832aa39) · [ENG · CORE-P08c · Critical/Background/IO-Lanes und Thread-Affinity trennen](CORE.md#eng-b9b59ae3) · [ENG · WLD-P05a · World-Bounds-Index und statische/räumliche Membership-Verträge definieren](WLD.md#eng-96b21e4d) · [ENG · AUD-P08a · Akustische Material- und Geometry-Policies im World Contract ergänzen](#eng-0f13a5fb) · [ENG · AUD-P06b · Stereo Spatializer und validierte räumliche Sound Profiles entwickeln](#eng-4f4921e3) · [ENG · AUD-P04c · Bounded Audio Command Queue und Echtzeit-Ownership umsetzen](#eng-0e6f016a)

**Direkte Folgeaufgaben**  [ENG · AUD-P08c · Acoustic Rooms, Portals und Reverb Sends integrieren](#eng-a38439a8) · [NEM · AUD-P08e · Nysa-/Helion-Raumabschnitt als Acoustic Consumer pilotieren](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/AUD.md#nem-8bade2f5) · [STU · AUD-P10d · Acoustic Region-, Emitter- und Room-Authoring in World Workspace integrieren](../../studio/tasks/AUD.md#stu-b3a7c3d8)

**Bestand / Quellcode:** Keine räumlichen Audio Queries. WLD/PHY planen gemeinsame Spatial Structures.

**Technische Umsetzung:**

- Nur akustisch relevante Geometrie in geeignete Query-Filter aufnehmen.
- Direct/Transmission/Occlusion Ergebnisse als versionierten immutable Snapshot erzeugen.
- Query Budget, Update Cadence und Ergebnisalter unabhängig vom Render Cone definieren.
- Filter-/Gain-Wechsel geglättet übernehmen, keine World Query im Callback.
- Türwechsel, veraltete World Revision und fehlende Daten gegen konservativen Fallback testen.

**Abnahme:** AUD-T26, T34: gültige akustische Updates ohne blockierende Mixer-Arbeit.

**Abhängigkeiten:** ENG · P1 | PHY-08 · Physics Hot Data, Query Scratch und Batch-Queries benchmarken · ENG · P1 | CORE-05 · CORE-P08a · Gemeinsame Job-Fassade und enkiTS-/Taskflow-Pilot benchmarken · ENG · P1 | CORE-05 · CORE-P08c · Critical/Background/IO-Lanes und Thread-Affinity trennen · ENG · P1 | WLD-05 · WLD-P05a · World-Bounds-Index und statische/räumliche Membership-Verträge definieren · ENG · P1 | AUD-08 · AUD-P08a · Akustische Material- und Geometry-Policies im World Contract ergänzen · ENG · P1 | AUD-06 · AUD-P06b · Stereo Spatializer und validierte räumliche Sound Profiles entwickeln · ENG · P0 | AUD-03 · AUD-P04c · Bounded Audio Command Queue und Echtzeit-Ownership umsetzen

**Quellen (Audit-Stand):** [`engine/include/novacore/physics/CharacterController.hpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/include/novacore/physics/CharacterController.hpp) · [Steam Audio C API](https://valvesoftware.github.io/steam-audio/doc/capi/)

**Status:** geplant, keine neue Implementierung oder Abnahme. Audit 06.12.2026 · Engine `b1d639714f68d0d472e1cf8e9c56786522a390ef` · Game `2abcee7e51987c221c7bb60c9b6f2874d54ce116` · Game/UI-Pin `4957f2de14a10a8a49c74bc18d77e3904e5375bf`. Vor Umsetzung erneut abgleichen.

**Weitere Teilschritte**

- [ ] Nur akustisch relevante Geometrie in geeignete Query-Filter aufnehmen <!-- ddbe3df8-f092-54c1-9fcd-85cafe400f1e -->
- [ ] Direct/Transmission/Occlusion Ergebnisse als versionierten immutable Snapshot erzeugen <!-- 382b8085-7790-5785-a97c-82d35cfa2050 -->
- [ ] Query Budget, Update Cadence und Ergebnisalter unabhängig vom Render Cone definieren <!-- 987de60a-20ac-58a6-ab2b-c8c520de7001 -->
- [ ] Filter-/Gain-Wechsel geglättet übernehmen, keine World Query im Callback <!-- 330d3107-4be6-5f26-85fa-49a7ae957b17 -->
- [ ] Türwechsel, veraltete World Revision und fehlende Daten gegen konservativen Fallback testen <!-- baaff5be-e114-5250-ae6e-01e180f8514d -->

`de2be121-a20a-5f83-93e2-2808f0f69af5` · `Novacore` · `audio` · `AUD-08` · `aaa-plan`
<!-- Nexus 7dcff584-2441-5212-b934-1b41fe15841e | 2026-12-06T16:09:41.713Z | 2026-12-06T16:09:41.713Z -->

<a name="eng-a38439a8"></a>

## ENG · P1 | AUD-08 · AUD-P08c · Acoustic Rooms, Portals und Reverb Sends integrieren

**Offen** · Priorität `mid` · Stufe 35 · [02 · NovaCore Engine · Development-Liste](../reference/Entwicklung.md)

**Voraussetzungen**  [ENG · WLD-P07d · Room-/Portal- und konservative Visibility-Metadaten als Kandidat prüfen](WLD.md#eng-ef326fb2) · [ENG · WLD-P08c · Typed Environment-, Light- und Surface-Regionen als World-Verträge entwickeln](WLD.md#eng-f81f8311) · [ENG · AUD-P08a · Akustische Material- und Geometry-Policies im World Contract ergänzen](#eng-0f13a5fb) · [ENG · AUD-P08b · Budgetierte Direct Sound-/Occlusion-Queries außerhalb des Audio-Pfads entwickeln](#eng-de2be121) · [ENG · AUD-P05h · Hierarchische Audio Busse und typisierten DSP Graph entwickeln](#eng-71b80897)

**Direkte Folgeaufgaben**  [ENG · AUD-P08d · Steam Audio Acoustic Bake und versionierte Probe Cells evaluieren](#eng-67984852) · [NEM · AUD-P08e · Nysa-/Helion-Raumabschnitt als Acoustic Consumer pilotieren](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/AUD.md#nem-8bade2f5) · [STU · AUD-P10d · Acoustic Region-, Emitter- und Room-Authoring in World Workspace integrieren](../../studio/tasks/AUD.md#stu-b3a7c3d8)

**Bestand / Quellcode:** WLD Room/Portal ist geplanter gemeinsamer Vertrag; keine Audio Rooms im Ist-Pfad.

**Technische Umsetzung:**

- World Room/Portal IDs und dynamische Door State Referenz übernehmen.
- Parametric Reverb als einfacher Pilot mit begrenzten Sends/Tails entwickeln.
- Room Transition und Listener/Emitter Membership validieren.
- Convolution Reverb als optionalen Qualitätsvergleich mit IR-Provenance messen.
- Offene/geschlossene/verbundene Raum-Fixtures und Crossfade prüfen.

**Abnahme:** AUD-T27, T34: kontrollierte Raumübergänge und bounded DSP-Tails.

**Abhängigkeiten:** ENG · P2 | WLD-07 · WLD-P07d · Room-/Portal- und konservative Visibility-Metadaten als Kandidat prüfen · ENG · P1 | WLD-08 · WLD-P08c · Typed Environment-, Light- und Surface-Regionen als World-Verträge entwickeln · ENG · P1 | AUD-08 · AUD-P08a · Akustische Material- und Geometry-Policies im World Contract ergänzen · ENG · P1 | AUD-08 · AUD-P08b · Budgetierte Direct Sound-/Occlusion-Queries außerhalb des Audio-Pfads entwickeln · ENG · P1 | AUD-05 · AUD-P05h · Hierarchische Audio Busse und typisierten DSP Graph entwickeln

**Quellen (Audit-Stand):** [Steam Audio C API](https://valvesoftware.github.io/steam-audio/doc/capi/)

**Status:** geplant, keine neue Implementierung oder Abnahme. Audit 06.12.2026 · Engine `b1d639714f68d0d472e1cf8e9c56786522a390ef` · Game `2abcee7e51987c221c7bb60c9b6f2874d54ce116` · Game/UI-Pin `4957f2de14a10a8a49c74bc18d77e3904e5375bf`. Vor Umsetzung erneut abgleichen.

**Weitere Teilschritte**

- [ ] World Room/Portal IDs und dynamische Door State Referenz übernehmen <!-- 61b0fd2e-1c21-5f9d-9153-0822f71ad85e -->
- [ ] Parametric Reverb als einfacher Pilot mit begrenzten Sends/Tails entwickeln <!-- c5dc5133-ed19-5e96-8f7c-0b0a981f43ee -->
- [ ] Room Transition und Listener/Emitter Membership validieren <!-- d55ef3ea-52d2-544f-8074-26f56705ff5b -->
- [ ] Convolution Reverb als optionalen Qualitätsvergleich mit IR-Provenance messen <!-- 9e96b84b-d436-535a-8feb-946029884257 -->
- [ ] Offene/geschlossene/verbundene Raum-Fixtures und Crossfade prüfen <!-- 4f9b5f68-51dd-5717-931c-5c4b0cfc8bc6 -->

`a38439a8-dc56-5559-909b-389a5ed71a6c` · `Novacore` · `audio` · `AUD-08` · `aaa-plan`
<!-- Nexus 73dfeeae-674a-5f88-9bf2-e8cf6c6f748c | 2026-12-06T16:09:41.713Z | 2026-12-06T16:09:41.713Z -->

<a name="eng-67984852"></a>

## ENG · P2 | AUD-08 · AUD-P08d · Steam Audio Acoustic Bake und versionierte Probe Cells evaluieren

**Offen** · Priorität `low` · Stufe 36 · [02 · NovaCore Engine · Development-Liste](../reference/Entwicklung.md)

**Voraussetzungen**  [ENG · WLD-P06a · World-Cook-Rezepte und fachliche Dependency-/Invalidierungsregeln festlegen](WLD.md#eng-e7e7445a) · [ENG · WLD-P09a · Gameplay-/Visual-World-Package und getrennte Revisionsverträge spezifizieren](WLD.md#eng-776a2f5e) · [ENG · WLD-P06b · World-Cell-Schema, eindeutige Owner- und Overlap-Referenzen entwickeln](WLD.md#eng-5a77b6a5) · [ENG · WLD-P06d · Cell Residency und gemeinsame Asset-Leases über World-Lifecycle organisieren](WLD.md#eng-05094b47) · [ENG · AUD-P06c · Optionalen HRTF-Spatializer mit Steam Audio evaluieren](#eng-c84a83fb) · [ENG · AUD-P08c · Acoustic Rooms, Portals und Reverb Sends integrieren](#eng-a38439a8)

**Bestand / Quellcode:** Baked reflection/pathing und Probes sind SDK-Kandidaten, keine vorhandenen Novacore-Features.

**Technische Umsetzung:**

- Acoustic Bake Inputs und Source/Geometry/Material/SDK-Revisionen in AST Recipe definieren.
- Probe Batches und Cell Dependencies aus WLD ableiten.
- Baked vs. real-time reflections/pathing anhand kleiner Fixtures vergleichen.
- Acoustic Residency/eviction und stale probe fallback kontrollieren.
- CPU-/Memory-/Bake-Kosten und tatsächliche Hörqualität separat dokumentieren.

**Abnahme:** AUD-T28, T34: optionale Adoption erst nach Bake-/Runtime-/Licensing-Gate.

**Abhängigkeiten:** ENG · P1 | WLD-04 · WLD-P06a · World-Cook-Rezepte und fachliche Dependency-/Invalidierungsregeln festlegen · ENG · P1 | WLD-04 · WLD-P09a · Gameplay-/Visual-World-Package und getrennte Revisionsverträge spezifizieren · ENG · P1 | WLD-06 · WLD-P06b · World-Cell-Schema, eindeutige Owner- und Overlap-Referenzen entwickeln · ENG · P1 | WLD-06 · WLD-P06d · Cell Residency und gemeinsame Asset-Leases über World-Lifecycle organisieren · ENG · P1 | AUD-06 · AUD-P06c · Optionalen HRTF-Spatializer mit Steam Audio evaluieren · ENG · P1 | AUD-08 · AUD-P08c · Acoustic Rooms, Portals und Reverb Sends integrieren

**Quellen (Audit-Stand):** [Steam Audio C API](https://valvesoftware.github.io/steam-audio/doc/capi/)

**Status:** geplant, keine neue Implementierung oder Abnahme. Audit 06.12.2026 · Engine `b1d639714f68d0d472e1cf8e9c56786522a390ef` · Game `2abcee7e51987c221c7bb60c9b6f2874d54ce116` · Game/UI-Pin `4957f2de14a10a8a49c74bc18d77e3904e5375bf`. Vor Umsetzung erneut abgleichen.

**Weitere Teilschritte**

- [ ] Acoustic Bake Inputs und Source/Geometry/Material/SDK-Revisionen in AST Recipe definieren <!-- 951ae022-2257-5e58-85be-323fc72a846a -->
- [ ] Probe Batches und Cell Dependencies aus WLD ableiten <!-- 9cfde366-406d-549b-8a70-d66aea641a40 -->
- [ ] Baked vs. real-time reflections/pathing anhand kleiner Fixtures vergleichen <!-- 5b0ee707-7a6c-5481-902f-14a05f2264e1 -->
- [ ] Acoustic Residency/eviction und stale probe fallback kontrollieren <!-- 8a0f5f56-6a5f-58d4-9268-b49ccf3d66b8 -->
- [ ] CPU-/Memory-/Bake-Kosten und tatsächliche Hörqualität separat dokumentieren <!-- a92402a3-14d6-5183-b516-cd800980e32b -->

`67984852-e78a-571c-9fa1-2dc278099503` · `Novacore` · `audio` · `AUD-08` · `aaa-plan`
<!-- Nexus 5fb61ce1-35f1-5021-86fb-8d708f0b298d | 2026-12-06T16:09:41.713Z | 2026-12-06T16:09:41.713Z -->

<a name="eng-d7425744"></a>

## ENG · P1 | AUD-09 · AUD-P09a · Bounded Audio Streaming und Decoder Ring Buffers integrieren

**Offen** · Priorität `mid` · Stufe 36 · [02 · NovaCore Engine · Development-Liste](../reference/Entwicklung.md)

**Voraussetzungen**  [ENG · Bounded VFS und asynchrones Range-Read-Interface entwickeln](AST.md#eng-6abdf634) · [ENG · Typisierte Asset Handles, Revisionen und CPU-Leases entwickeln](AST.md#eng-dd651d0b) · [ENG · CORE-P08c · Critical/Background/IO-Lanes und Thread-Affinity trennen](CORE.md#eng-b9b59ae3) · [ENG · WLD-P06d · Cell Residency und gemeinsame Asset-Leases über World-Lifecycle organisieren](WLD.md#eng-05094b47) · [ENG · Asset-Streamer mit I/O, Decode und Residency verbinden](RND.md#eng-94def849) · [ENG · AUD-P05c · Shared Audio-Clip-Cache und revisionssichere Leases anbinden](#eng-e78a0f0c) · [ENG · AUD-P04c · Bounded Audio Command Queue und Echtzeit-Ownership umsetzen](#eng-0e6f016a) · [ENG · AUD-P04b · Sample Clock und blockgenaues Audio Scheduling entwickeln](#eng-6f69b357)

**Direkte Folgeaufgaben**  [ENG · AUD-P09b · Audio Environment Regions und World Cell Residency anbinden](#eng-b1f52599) · [NEM · AUD-P09d · Optionalen Music-/Menu-Audio-Consumer entwickeln und validieren](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/AUD.md#nem-f3e8315b) · [ENG · AUD-P01d · Audio Engine Contract-, Device- und Real-time-Soak-Gates abnehmen](#eng-0ddfb433)

**Bestand / Quellcode:** Aktuell maximal 1 s PCM, kein Streaming. Längere Assets benötigen IO außerhalb Callback.

**Technische Umsetzung:**

- Resident/Stream/Hybrid Load Policies und Read-/Decode-Budgets festlegen.
- VFS Range Reads, Decoder Jobs und preallocated Ring Buffers anbinden.
- Low/High Watermarks, EOF, Loop/Seek und Cancellation definieren.
- Underrun mit definierter Silence-/Recovery-Policy statt synchronem Read behandeln.
- 0/2/8/16 Streams und Storage-Hitch/Device-Reopen stressen.

**Abnahme:** AUD-T31, T34: bounded IO und kontrollierter Underrun mit Telemetry.

**Abhängigkeiten:** ENG · P0 | AST-06 · Bounded VFS und asynchrones Range-Read-Interface entwickeln · ENG · P0 | AST-07 · Typisierte Asset Handles, Revisionen und CPU-Leases entwickeln · ENG · P1 | CORE-05 · CORE-P08c · Critical/Background/IO-Lanes und Thread-Affinity trennen · ENG · P1 | WLD-06 · WLD-P06d · Cell Residency und gemeinsame Asset-Leases über World-Lifecycle organisieren · ENG · P0 | RND-02 · Asset-Streamer mit I/O, Decode und Residency verbinden · ENG · P1 | AUD-04 · AUD-P05c · Shared Audio-Clip-Cache und revisionssichere Leases anbinden · ENG · P0 | AUD-03 · AUD-P04c · Bounded Audio Command Queue und Echtzeit-Ownership umsetzen · ENG · P0 | AUD-03 · AUD-P04b · Sample Clock und blockgenaues Audio Scheduling entwickeln

**Quellen (Audit-Stand):** [miniaudio Manual](https://miniaud.io/docs/manual/)

**Status:** geplant, keine neue Implementierung oder Abnahme. Audit 06.12.2026 · Engine `b1d639714f68d0d472e1cf8e9c56786522a390ef` · Game `2abcee7e51987c221c7bb60c9b6f2874d54ce116` · Game/UI-Pin `4957f2de14a10a8a49c74bc18d77e3904e5375bf`. Vor Umsetzung erneut abgleichen.

**Weitere Teilschritte**

- [ ] Resident/Stream/Hybrid Load Policies und Read-/Decode-Budgets festlegen <!-- 364a9dcf-94fb-5b49-97f2-35f943794e8e -->
- [ ] VFS Range Reads, Decoder Jobs und preallocated Ring Buffers anbinden <!-- f02c85cf-9f9f-5752-9444-08f0ac694e7d -->
- [ ] Low/High Watermarks, EOF, Loop/Seek und Cancellation definieren <!-- 33fd26de-97c3-5665-a990-49c7691b4e9a -->
- [ ] Underrun mit definierter Silence-/Recovery-Policy statt synchronem Read behandeln <!-- 9ccb5bbe-b39e-59d5-a0b4-2dcfcf91b667 -->
- [ ] 0/2/8/16 Streams und Storage-Hitch/Device-Reopen stressen <!-- 3f8c487a-5f34-595e-9841-73c6397b4324 -->

`d7425744-92b5-53c3-b400-c8f8e9827d04` · `Novacore` · `audio` · `AUD-09` · `aaa-plan`
<!-- Nexus 65f68c68-7792-5691-a96f-f62940d91a95 | 2026-12-06T16:09:41.713Z | 2026-12-06T16:09:41.713Z -->

<a name="eng-b1f52599"></a>

## ENG · P1 | AUD-09 · AUD-P09b · Audio Environment Regions und World Cell Residency anbinden

**Offen** · Priorität `mid` · Stufe 37 · [02 · NovaCore Engine · Development-Liste](../reference/Entwicklung.md)

**Voraussetzungen**  [ENG · WLD-P06c · World Cell Relevance und Prefetch als AST-Streaming-Consumer entwickeln](WLD.md#eng-cf7064da) · [ENG · WLD-P06d · Cell Residency und gemeinsame Asset-Leases über World-Lifecycle organisieren](WLD.md#eng-05094b47) · [ENG · WLD-P08c · Typed Environment-, Light- und Surface-Regionen als World-Verträge entwickeln](WLD.md#eng-f81f8311) · [ENG · AUD-P06a · Listener-/Emitter-Handles und Coordinate Adapter definieren](#eng-6347fb28) · [ENG · AUD-P05g · Logische Sound Instances und Virtualized Loop Playback entwickeln](#eng-5cb17e29) · [ENG · AUD-P09a · Bounded Audio Streaming und Decoder Ring Buffers integrieren](#eng-d7425744)

**Direkte Folgeaufgaben**  [NEM · AUD-P09c · Datengetriebene Nemisis Map-Ambience-Profile pilotieren](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/AUD.md#nem-c7563f02) · [STU · AUD-P10d · Acoustic Region-, Emitter- und Room-Authoring in World Workspace integrieren](../../studio/tasks/AUD.md#stu-b3a7c3d8)

**Bestand / Quellcode:** Keine Ambient Region/Loop API im Audio-System. WLD Environment Profiles sind gemeinsame Quelle.

**Technische Umsetzung:**

- Global/Local/Ambient/Area/Point/Weather/Reverb-Regionen typisieren.
- Region Blend, Emitter Membership und gültige World Time übernehmen.
- Cell Requests und gemeinsame Audio Asset Leases über AST/WLD koordinieren.
- Audio-Relevance von GPU-Visibility trennen, World Reset kontrolliert ausblenden.
- Map-Wechsel, Regiongrenze und Residency Pressure testen.

**Abnahme:** AUD-T15, T27–31: keine zweite World Clock oder Asset-Residency.

**Abhängigkeiten:** ENG · P1 | WLD-06 · WLD-P06c · World Cell Relevance und Prefetch als AST-Streaming-Consumer entwickeln · ENG · P1 | WLD-06 · WLD-P06d · Cell Residency und gemeinsame Asset-Leases über World-Lifecycle organisieren · ENG · P1 | WLD-08 · WLD-P08c · Typed Environment-, Light- und Surface-Regionen als World-Verträge entwickeln · ENG · P1 | AUD-06 · AUD-P06a · Listener-/Emitter-Handles und Coordinate Adapter definieren · ENG · P1 | AUD-05 · AUD-P05g · Logische Sound Instances und Virtualized Loop Playback entwickeln · ENG · P1 | AUD-09 · AUD-P09a · Bounded Audio Streaming und Decoder Ring Buffers integrieren

**Quellen (Audit-Stand):** [`engine/include/novacore/platform/AudioOutput.hpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/include/novacore/platform/AudioOutput.hpp)

**Status:** geplant, keine neue Implementierung oder Abnahme. Audit 06.12.2026 · Engine `b1d639714f68d0d472e1cf8e9c56786522a390ef` · Game `2abcee7e51987c221c7bb60c9b6f2874d54ce116` · Game/UI-Pin `4957f2de14a10a8a49c74bc18d77e3904e5375bf`. Vor Umsetzung erneut abgleichen.

**Weitere Teilschritte**

- [ ] Global/Local/Ambient/Area/Point/Weather/Reverb-Regionen typisieren <!-- 5d123ce2-e2ee-5f79-9bc3-4deb53817273 -->
- [ ] Region Blend, Emitter Membership und gültige World Time übernehmen <!-- 1caeefd4-6678-5fa3-bbfa-f8f6a73916d2 -->
- [ ] Cell Requests und gemeinsame Audio Asset Leases über AST/WLD koordinieren <!-- 663416f9-12af-52e0-97f5-1cc437466eda -->
- [ ] Audio-Relevance von GPU-Visibility trennen, World Reset kontrolliert ausblenden <!-- fbea7096-e6c4-58b4-9f37-68df6d0aec54 -->
- [ ] Map-Wechsel, Regiongrenze und Residency Pressure testen <!-- a09699af-0c8d-5c5a-b569-eaa47e484f92 -->

`b1f52599-ec26-59e3-8f8b-8223bab99eae` · `Novacore` · `audio` · `AUD-09` · `aaa-plan`
<!-- Nexus f0f4920d-eba0-5060-985b-b43989144cce | 2026-12-06T16:09:41.713Z | 2026-12-06T16:09:41.713Z -->

<a name="eng-d23fe0df"></a>

## ENG · P1 | AUD-11 · AUD-P01c · Audio Trace, Mixer-Metriken und blockbasierte Echtzeit-Diagnostics bereitstellen

**Offen** · Priorität `mid` · Stufe 32 · [02 · NovaCore Engine · Development-Liste](../reference/Entwicklung.md)

**Voraussetzungen**  [ENG · CORE-P10b · Gemeinsame Trace-/Metrics-API und CPU Critical Path messen](CORE.md#eng-1fb8628e) · [ENG · CORE-P10c · Strukturierte Logs, Error-Kategorien und bounded Sinks entwickeln](CORE.md#eng-40169011) · [ENG · AUD-P04c · Bounded Audio Command Queue und Echtzeit-Ownership umsetzen](#eng-0e6f016a) · [ENG · AUD-P05e · Generational Voice Handles und vollständigen Playback-Lifecycle implementieren](#eng-ce4abf24) · [ENG · AUD-P05h · Hierarchische Audio Busse und typisierten DSP Graph entwickeln](#eng-71b80897)

**Direkte Folgeaufgaben**  [STU · AUD-P10c · Mixer-, Attenuation- und Voice-Inspector in Studio integrieren](../../studio/tasks/AUD.md#stu-9861331c) · [STU · AUD-P10e · Audio Diagnostics in bestehende Trace-/Memory-Ansichten einbinden](../../studio/tasks/AUD.md#stu-cabfb3db) · [ENG · AUD-P01d · Audio Engine Contract-, Device- und Real-time-Soak-Gates abnehmen](#eng-0ddfb433)

**Bestand / Quellcode:** audio_queued protokolliert Queue Acceptance, keine tatsächliche hörbare Wiedergabe.

**Technische Umsetzung:**

- Event admitted/scheduled/mixed/finished/dropped getrennt mit IDs protokollieren.
- Queue High-Water, Physical/Virtual/Preempted Voices, DSP-Tails und Underruns messen.
- Device Format/Block Size, Callback P50/P95/P99/max und Jitter erfassen.
- Callback-Telemetry über begrenzte lockfreie/RT-geeignete Übergabe exportieren.
- Software-Latenz und physische Loopback-Messung getrennt im Report darstellen.

**Abnahme:** AUD-T34, T36: keine Audio-Performance-Behauptung nur aus CTest-Zeit oder Queue Acceptance.

**Abhängigkeiten:** ENG · P1 | CORE-10 · CORE-P10b · Gemeinsame Trace-/Metrics-API und CPU Critical Path messen · ENG · P1 | CORE-10 · CORE-P10c · Strukturierte Logs, Error-Kategorien und bounded Sinks entwickeln · ENG · P0 | AUD-03 · AUD-P04c · Bounded Audio Command Queue und Echtzeit-Ownership umsetzen · ENG · P1 | AUD-05 · AUD-P05e · Generational Voice Handles und vollständigen Playback-Lifecycle implementieren · ENG · P1 | AUD-05 · AUD-P05h · Hierarchische Audio Busse und typisierten DSP Graph entwickeln

**Quellen (Audit-Stand):** [`engine/src/platform/AudioOutput.cpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/platform/AudioOutput.cpp) · [`game/src/audio/GameAudio.cpp`](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/audio/GameAudio.cpp) · [`game/src/net/GameAppMatch.cpp`](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/net/GameAppMatch.cpp)

**Status:** geplant, keine neue Implementierung oder Abnahme. Audit 06.12.2026 · Engine `b1d639714f68d0d472e1cf8e9c56786522a390ef` · Game `2abcee7e51987c221c7bb60c9b6f2874d54ce116` · Game/UI-Pin `4957f2de14a10a8a49c74bc18d77e3904e5375bf`. Vor Umsetzung erneut abgleichen.

**Weitere Teilschritte**

- [ ] Event admitted/scheduled/mixed/finished/dropped getrennt mit IDs protokollieren <!-- 6dc04c94-3095-5da6-bb87-f10091c1e637 -->
- [ ] Queue High-Water, Physical/Virtual/Preempted Voices, DSP-Tails und Underruns messen <!-- 45e14e5c-b2af-5f75-92ed-1c7998e4d5ce -->
- [ ] Device Format/Block Size, Callback P50/P95/P99/max und Jitter erfassen <!-- 21224183-dd94-559b-8957-9522d9dd0d65 -->
- [ ] Callback-Telemetry über begrenzte lockfreie/RT-geeignete Übergabe exportieren <!-- 531e6bba-f71d-5401-9b23-154f63ac3a28 -->
- [ ] Software-Latenz und physische Loopback-Messung getrennt im Report darstellen <!-- 02f55ba4-65e1-5fd0-98c9-da19b7c75f50 -->

`d23fe0df-6100-530b-9b4a-88ebca6894b2` · `Novacore` · `audio` · `AUD-11` · `aaa-plan`
<!-- Nexus a50edb3e-3a4f-5a19-a23e-462cac5ce212 | 2026-12-06T16:09:41.713Z | 2026-12-06T16:09:41.713Z -->

<a name="eng-0ddfb433"></a>

## ENG · P0 | AUD-12 · AUD-P01d · Audio Engine Contract-, Device- und Real-time-Soak-Gates abnehmen

**Offen** · Priorität `high` · Stufe 37 · [02 · NovaCore Engine · Development-Liste](../reference/Entwicklung.md)

**Voraussetzungen**  [ENG · CORE-P01c · Core-/ECS-Contract, Benchmark, Sanitizer und SDK-Acceptance durchführen](CORE.md#eng-ca416fc3) · [ENG · SRV-P05g · Server Runtime-, Scheduler- und unabhängige SDK-/Package-Gates abnehmen](SRV.md#eng-e6e28aaf) · [ENG · SRV-P05a · Engine Target-Abhängigkeiten und Server-only Build-Grenzen schneiden](SRV.md#eng-3e317ec3) · [ENG · AUD-P01a · AudioOutput-Baseline und Offline-/Device-Diagnostik erfassen](#eng-45c1446c) · [ENG · AUD-P03c · Allgemeine AudioEngine-Fassade und Null-/Offline-Backend bereitstellen](#eng-9ef30fbf) · [ENG · AUD-P04d · Audio Device State Machine und Formatwechsel im neuen Backend integrieren](#eng-96bee80a) · [ENG · AUD-P05i · Master Processing, Metering und Dynamic-Range-Profile evaluieren](#eng-116a04d5) · [ENG · AUD-P06c · Optionalen HRTF-Spatializer mit Steam Audio evaluieren](#eng-c84a83fb) · [ENG · AUD-P09a · Bounded Audio Streaming und Decoder Ring Buffers integrieren](#eng-d7425744) · [ENG · AUD-P01c · Audio Trace, Mixer-Metriken und blockbasierte Echtzeit-Diagnostics bereitstellen](#eng-d23fe0df)

**Direkte Folgeaufgaben**  [NEM · AUD-P10f · Nemisis 6v6 Spatial-/Movement-Audio und Consumer-Abnahme durchführen](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/AUD.md#nem-253bc594)

**Bestand / Quellcode:** Bestehende CI: Audio Contract bestanden, --device nicht registriert. Keine neuen Messwerte.

**Technische Umsetzung:**

- AUD-T01–20 und T29–34 als isolierte Offline-, Device- und Stress-Lanes ausführen.
- Windows/Linux Headless und SDK Consumer mit optionalen Audio-Dependencies prüfen.
- 48-kHz/128–512-Frame und 4–128-Voice Matrix mit CPU/Memory/Underrun/Max-Block-Zeit messen.
- Fault Injection, ASan/UBSan und geeignete TSan-Lanes sowie 1h/4h Soak prüfen.
- Loopback, Devicewechsel und reproduzierbare Ergebnis-/Revisionsberichte getrennt archivieren.

**Abnahme:** Production Gate: Offline Contracts, Device Functionality und Performance einzeln belegt; optionale HRTF nur bei tatsächlicher Abnahme.

**Abhängigkeiten:** ENG · P0 | CORE-12 · CORE-P01c · Core-/ECS-Contract, Benchmark, Sanitizer und SDK-Acceptance durchführen · ENG · P0 | SRV-12 · SRV-P05g · Server Runtime-, Scheduler- und unabhängige SDK-/Package-Gates abnehmen · ENG · P1 | SRV-05 · SRV-P05a · Engine Target-Abhängigkeiten und Server-only Build-Grenzen schneiden · ENG · P0 | AUD-00 · AUD-P01a · AudioOutput-Baseline und Offline-/Device-Diagnostik erfassen · ENG · P0 | AUD-02 · AUD-P03c · Allgemeine AudioEngine-Fassade und Null-/Offline-Backend bereitstellen · ENG · P0 | AUD-03 · AUD-P04d · Audio Device State Machine und Formatwechsel im neuen Backend integrieren · ENG · P1 | AUD-05 · AUD-P05i · Master Processing, Metering und Dynamic-Range-Profile evaluieren · ENG · P1 | AUD-06 · AUD-P06c · Optionalen HRTF-Spatializer mit Steam Audio evaluieren · ENG · P1 | AUD-09 · AUD-P09a · Bounded Audio Streaming und Decoder Ring Buffers integrieren · ENG · P1 | AUD-11 · AUD-P01c · Audio Trace, Mixer-Metriken und blockbasierte Echtzeit-Diagnostics bereitstellen

**Quellen (Audit-Stand):** [`tests/game_audio_tests.cpp`](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/tests/game_audio_tests.cpp) · [`CMakeLists.txt`](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/CMakeLists.txt) · [CI Ubuntu Job 145109750763](https://github.com/YoungJibbit95/Nemisis/actions/runs/47352905805/job/145109750763) · [CI Windows Job 145109750548](https://github.com/YoungJibbit95/Nemisis/actions/runs/47352905805/job/145109750548)

**Status:** geplant, keine neue Implementierung oder Abnahme. Audit 06.12.2026 · Engine `b1d639714f68d0d472e1cf8e9c56786522a390ef` · Game `2abcee7e51987c221c7bb60c9b6f2874d54ce116` · Game/UI-Pin `4957f2de14a10a8a49c74bc18d77e3904e5375bf`. Vor Umsetzung erneut abgleichen.

**Weitere Teilschritte**

- [ ] AUD-T01–20 und T29–34 als isolierte Offline-, Device- und Stress-Lanes ausführen <!-- 38134ef4-27c7-59bc-93d6-0fe44e927338 -->
- [ ] Windows/Linux Headless und SDK Consumer mit optionalen Audio-Dependencies prüfen <!-- 9248673c-7f8e-5be5-ba8e-a38aeb09bbd7 -->
- [ ] 48-kHz/128–512-Frame und 4–128-Voice Matrix mit CPU/Memory/Underrun/Max-Block-Zeit messen <!-- ebe24e55-7cc5-5aae-bed9-141efa4369a8 -->
- [ ] Fault Injection, ASan/UBSan und geeignete TSan-Lanes sowie 1h/4h Soak prüfen <!-- ec64de74-a058-5503-b731-1498409da2b9 -->
- [ ] Loopback, Devicewechsel und reproduzierbare Ergebnis-/Revisionsberichte getrennt archivieren <!-- 3d84d88f-e3a4-54e1-a84c-4533d75c3364 -->

`0ddfb433-fce7-5e75-868b-8f5a601a5fcb` · `Novacore` · `audio` · `AUD-12` · `aaa-plan`
<!-- Nexus 1e965034-49e2-5008-8510-a9274cb2369b | 2026-12-06T16:09:41.713Z | 2026-12-06T16:09:41.713Z -->
