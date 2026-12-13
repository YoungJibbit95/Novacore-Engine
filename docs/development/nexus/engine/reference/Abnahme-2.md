# ⚙️ Engine Acceptance Lab · Teil 2

[Gemeinsame Integration](../../README.md) · [NovaCore Engine](../README.md) · [Nemisis](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/README.md) · [NovaCore Studio](../../studio/README.md)

Nexus-Export vom 12. Dezember 2026 · [Aktueller Abgleich](../../README.md)

Datierte Messwerte und Fortschrittsanzeigen gelten für den jeweiligen Quellstand. Die verlinkten Aufgaben enthalten die Voraussetzungen und Abnahmekriterien.

<!-- Nexus note dd1ef1e1-1615-5d44-b6ba-dd2cb9c95de6 · 2026-12-07T09:36:04.950Z -->

[Teil 1](Abnahme.md) · **Teil 2**

- [🎧 AUD · QA, Regression & Production Gates](#kapitel-18)
- [🧪 STU · QA, Regressionen und Production Gates · Novacore](#kapitel-19)

<a name="kapitel-18"></a>

## 🎧 AUD · QA, Regression & Production Gates

**Geplant** **Audit 06.12.2026**

### 🔬 Belegte Ausgangslage und Revisionskette

Engine `b1d639714f68d0d472e1cf8e9c56786522a390ef` · Game `2abcee7e51987c221c7bb60c9b6f2874d54ce116` · Game/UI-Pin `4957f2de14a10a8a49c74bc18d77e3904e5375bf` · Audit 06.12.2026. Nur Quellcode-/vorhandene CI-Evidenz, keine neue Implementierung, Geräte- oder Hörabnahme.

- Engine-Audio-Header und CPP sind auf Main und dem Game-Pin **bytegleich**: `AudioOutput.hpp` Blob `253e504ecf81dcf761dcdb0fb8534741096e1815`, `AudioOutput.cpp` Blob `0b5865fa7849234542309f0ed90511e84930484c`. Das bestätigt nur diese Dateien, nicht identische SDL-/Build-/Hardware-Konfigurationen.
- `nemisis_game_audio_tests` bestand in den veröffentlichten Headless-Job-Logs vom **04.12.2026** unter Ubuntu Clang (0,01 s) und Windows MSVC (0,04 s); beide Suites 59/59. Laufzeit des Tests ist keine Audiolatenz. Quellen: [CI Ubuntu Job 145109750763](https://github.com/YoungJibbit95/Nemisis/actions/runs/47352905805/job/145109750763) · [CI Windows Job 145109750548](https://github.com/YoungJibbit95/Nemisis/actions/runs/47352905805/job/145109750548).
- CMake registriert `nemisis_game_audio_tests` ohne `--device`. `deviceSmoke()` ist separater Testpfad: Open, vier Silence-Voices, gleichpriorisierte Ablehnung, höhere Priority, Play/Close/Reopen. Er wurde hier nicht neu ausgeführt; auch die CI-Nachweise bestätigen ihn nicht.
- Native Studio CI bleibt gesondert offen: [Run 47352905858](https://github.com/YoungJibbit95/Nemisis/actions/runs/47352905858), „Editor exited before construction“. Keine Audio-Ursache daraus ableiten.
- `vcpkg.json` deklariert miniaudio; Integrations-README beschreibt Paketverfügbarkeit, nicht laufenden Consumer. Kein produktiver miniaudio-, HRTF-, Acoustic- oder Voice-Chat-Consumer nachgewiesen. [`vcpkg.json`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/vcpkg.json) · [`docs/integrations/README.md`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/docs/integrations/README.md).

### 🧪 Benchmarks und Production Gates (Planungsannahmen)

- 48 kHz: 128/256/512 Frames = 2,67/5,33/10,67 ms; nominell 256×2/48.000 = 10,67 ms für zwei Blöcke, **nicht** gesamte End-to-End-Latenz. 165 FPS ≈6,06 ms Renderintervall; separate Critical Paths. Audio Command Prep CPU P99 ≤0,10 ms/Frame, Listener/Emitter Update ≤0,15 ms/Frame, Acoustic Queries separates begrenztes Budget. Mixer P99 ≤25 % Blockdauer als erster Kandidat (1,33 ms bei 256/48k); max/Jitter/Deadline/Underrun zusätzlich. Keine ungeplanten Heap Allocations im vereinbarten Callback-Normalprofil, 0 Underruns im definierten Soak, keine unbeabsichtigten doppelten bestätigten Events; keine unbounded Queues. Nicht gemessen, Referenzhardware und Szenario noch festlegen; nicht einfach zu Render-FPS addieren.
- Matrix: 4/16/32/64/128 physical voices, 64/256/1024 logical, 1/2/12 Spieler, Stereo/HRTF, direct/occlusion/room/baked probes, 0/2/8/16 Streams synthetisch, 30/60/144/165/240 FPS, 60/120/128 Hz, 128/256/512 frames, kurz/1h/4h, Windows/Linux, Kabel/USB/Bluetooth. Hohe Profile sind synthetische Evaluationsworkloads, keine gemessenen Szenen.
- Trace: Event create → queue → scheduled sample → DSP/mix → device buffer → OS/driver → physical output. Separate monotonic software timing und physischer Loopback (nicht CTest-Zeit). Requested/active/virtual/preempted/rejected, Queue High Water, P50/P95/P99/max block work und jitter, underruns, device format/change, decode memory, acoustic query time, tail memory. Reproduzierbare exact revisions, build flags, sample rate, device, hardware, duration, workload, test outputs und drop reasons archivieren.

- **AUD Testfälle gesamt** · 36
- **Neue Tests ausgeführt** · 0
- **Production Gates** · 8

- **Neue AUD-Gates belegt · 0/8** · 0 %

---

### AUD-T01 · Existing synthesized clips

**Fixture / Ausführung:** Alle zwölf Cues 2× synthesize; Dauer, Endpunkte, Signal, distinct clips, Same-Build sample equality.

**Abnahme:** Vorhandenes testClips bleibt grün. Keine Cross-libm Bitidentität behaupten.

- [ ] Fixture implementiert und Revision dokumentiert
- [ ] Test tatsächlich ausgeführt
- [ ] Trace/Log und Abnahme archiviert

↳ [ENG · P0 · AUD-00 · AUD-P01a · AudioOutput-Baseline und Offline-/Device-Diagnostik erfassen](../tasks/AUD.md#eng-45c1446c)
AUD-T01–05, T06–08: Baseline reproduzierbar, keine behauptete Hardwareabnahme aus Headless-CI.

---

### AUD-T02 · Silent backend

**Fixture / Ausführung:** SDL-off/Null-Ausgabe, ungeöffnetes Device, headless Match und Offline Event Trace.

**Abnahme:** Spiel/Server ohne Device; keine unerwartete Capture-/Device-Initialisierung.

- [ ] Fixture implementiert und Revision dokumentiert
- [ ] Test tatsächlich ausgeführt
- [ ] Trace/Log und Abnahme archiviert

↳ [ENG · P0 · AUD-00 · AUD-P01a · AudioOutput-Baseline und Offline-/Device-Diagnostik erfassen](../tasks/AUD.md#eng-45c1446c)
AUD-T01–05, T06–08: Baseline reproduzierbar, keine behauptete Hardwareabnahme aus Headless-CI.

---

### AUD-T03 · Device initialization failure

**Fixture / Ausführung:** Fehler an SDL Init, Open, Stream Create, Bind, Gain und Resume injizieren.

**Abnahme:** RAII und Subsystem-Lease korrekt; definierter Status, keine halbfertige Publication.

- [ ] Fixture implementiert und Revision dokumentiert
- [ ] Test tatsächlich ausgeführt
- [ ] Trace/Log und Abnahme archiviert

↳ [ENG · P0 · AUD-01 · AUD-P04a · Device Failure und sicheren SDL-Startup-/Shutdown-Vertrag härten](../tasks/AUD.md#eng-6fe64d77)
AUD-T02–05: kontrollierter Ausfall und Recovery; kein blockierender Retry im Tick.

---

### AUD-T04 · Device removal / recovery

**Fixture / Ausführung:** Testbackend und physische Gerätewechsel/Suspend; Reopen bei laufendem Loop.

**Abnahme:** Kontrollierter Retry, kein Hänger, alte One-shots nicht wiederholen.

- [ ] Fixture implementiert und Revision dokumentiert
- [ ] Test tatsächlich ausgeführt
- [ ] Trace/Log und Abnahme archiviert

↳ [ENG · P0 · AUD-03 · AUD-P04d · Audio Device State Machine und Formatwechsel im neuen Backend integrieren](../tasks/AUD.md#eng-96bee80a)
AUD-T03–05, T15: reproduzierbare Recovery ohne Hänger oder Replay alter One-shots.

---

### AUD-T05 · Output format change

**Fixture / Ausführung:** 44,1/48/96 kHz, Mono/Stereo, variable Callbackgröße und Resampling.

**Abnahme:** Korrekte Frames/Channels, endliche Samples, explizite Clock-Discontinuity.

- [ ] Fixture implementiert und Revision dokumentiert
- [ ] Test tatsächlich ausgeführt
- [ ] Trace/Log und Abnahme archiviert

↳ [ENG · P0 · AUD-03 · AUD-P04b · Sample Clock und blockgenaues Audio Scheduling entwickeln](../tasks/AUD.md#eng-6f69b357)
AUD-T05, T16, T34: kein Gameplay-Zeitdrift, reproduzierbare Sample Scheduling Resultate.

---

### AUD-T06 · Voice pool saturation

**Fixture / Ausführung:** Vier Referenzvoices füllen; neue gleiche Priorität; neue 32/64/128 Profile und Reservations.

**Abnahme:** Admission/Reject erwartungsgemäß; bounded pool und Queue.

- [ ] Fixture implementiert und Revision dokumentiert
- [ ] Test tatsächlich ausgeführt
- [ ] Trace/Log und Abnahme archiviert

↳ [ENG · P0 · AUD-01 · AUD-P03a · Bestehenden SDL-Voice-Pfad gegen falsche Idle-Erkennung und harte Preemption absichern](../tasks/AUD.md#eng-e14bd59e)
AUD-T06–09: klare Admission-Resultate, keine falsche Behauptung über hörbares Ende.

---

### AUD-T07 · Voice priority

**Fixture / Ausführung:** Niedrige, gleiche, höhere Priorität und definierte Tie-break-Fälle im gleichen Block.

**Abnahme:** Reproduzierbare Auswahl; keine unbeabsichtigte Änderung vorhandener Cues.

- [ ] Fixture implementiert und Revision dokumentiert
- [ ] Test tatsächlich ausgeführt
- [ ] Trace/Log und Abnahme archiviert

↳ [ENG · P0 · AUD-01 · AUD-P03a · Bestehenden SDL-Voice-Pfad gegen falsche Idle-Erkennung und harte Preemption absichern](../tasks/AUD.md#eng-e14bd59e)
AUD-T06–09: klare Admission-Resultate, keine falsche Behauptung über hörbares Ende.

---

### AUD-T08 · Voice stealing

**Fixture / Ausführung:** Nichtnull Testsignal verdrängen; Offline-Diskontinuität und hörbare Transition getrennt bewerten.

**Abnahme:** Fade/Tail-Reserve eingehalten; kein unkontrolliertes Clear/Click.

- [ ] Fixture implementiert und Revision dokumentiert
- [ ] Test tatsächlich ausgeführt
- [ ] Trace/Log und Abnahme archiviert

↳ [ENG · P1 · AUD-05 · AUD-P05f · Voice Admission, Concurrency Groups und kontrolliertes Stealing entwickeln](../tasks/AUD.md#eng-5fc1c954)
AUD-T06–10, T34: nachvollziehbare bounded Voice Selection, keine Fairnessänderung durch bloße Quality-Stufe.

---

### AUD-T09 · Voice handle reuse

**Fixture / Ausführung:** Stop/Update nach Retire, Slot-Reuse und World Reset.

**Abnahme:** Stale Handle ändert keine neue Voice; Leases bis DSP-Tail-Ende gültig.

- [ ] Fixture implementiert und Revision dokumentiert
- [ ] Test tatsächlich ausgeführt
- [ ] Trace/Log und Abnahme archiviert

↳ [ENG · P1 · AUD-05 · AUD-P05e · Generational Voice Handles und vollständigen Playback-Lifecycle implementieren](../tasks/AUD.md#eng-ce4abf24)
AUD-T08–10, T15: kontrolliertes individuelles Playback ohne stale handles.

---

### AUD-T10 · Virtualized loop

**Fixture / Ausführung:** Loop mehrfach virtualisieren/reactivieren und Sample Cursor mit Referenz vergleichen.

**Abnahme:** Passende Loop-Phase, keine doppelte Instance, abgelaufener One-shot wird nicht nachgeholt.

- [ ] Fixture implementiert und Revision dokumentiert
- [ ] Test tatsächlich ausgeführt
- [ ] Trace/Log und Abnahme archiviert

↳ [ENG · P1 · AUD-05 · AUD-P05g · Logische Sound Instances und Virtualized Loop Playback entwickeln](../tasks/AUD.md#eng-5cb17e29)
AUD-T10, T15, T34: Loop-Kontinuität und bounded Lifetime.

---

### AUD-T11 · Multiple equal events

**Fixture / Ausführung:** Zwei verschiedene Events gleicher Cue-Klasse im Tick und doppelter Landing-Kontakt.

**Abnahme:** Zwei echte Events bleiben getrennt; identisches Contact Event einmal.

- [ ] Fixture implementiert und Revision dokumentiert
- [ ] Test tatsächlich ausgeführt
- [ ] Trace/Log und Abnahme archiviert

↳ [ENG · P0 · AUD-01 · AUD-P02a · Audio Event Request als typisierten Consumer gemeinsamer Gameplay-Events definieren](../tasks/AUD.md#eng-edc58c6e)
AUD-T11–16: eindeutige Event-Identität, kein zweiter Gameplay-Event-Bus.

---

### AUD-T12 · Event deduplication

**Fixture / Ausführung:** Gleiche ID aus Prediction, Bestätigung und Replay; verschiedene Life/Source IDs.

**Abnahme:** Genau einmal logische Präsentation je bestätigter ID, bounded History.

- [ ] Fixture implementiert und Revision dokumentiert
- [ ] Test tatsächlich ausgeführt
- [ ] Trace/Log und Abnahme archiviert

↳ [ENG · P0 · AUD-01 · AUD-P02a · Audio Event Request als typisierten Consumer gemeinsamer Gameplay-Events definieren](../tasks/AUD.md#eng-edc58c6e)
AUD-T11–16: eindeutige Event-Identität, kein zweiter Gameplay-Event-Bus.

---

### AUD-T13 · Prediction replay

**Fixture / Ausführung:** Pending Commands bei Snapshot-Reconciliation neu simulieren, neu akzeptierte Inputs separat trace.

**Abnahme:** Kein erneutes Audio aus reinem Replay; lokale Vorhersage nachvollziehbar.

- [ ] Fixture implementiert und Revision dokumentiert
- [ ] Test tatsächlich ausgeführt
- [ ] Trace/Log und Abnahme archiviert

↳ [NEM · P0 · AUD-01 · AUD-P02c · Match-Audio von Counter-Differenzen auf tatsächliche neue Presentation-Events umstellen](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/AUD.md#nem-3c13ef57)
AUD-T12–15: keine doppelten oder aus Reconciliation erfundenen Cues.

---

### AUD-T14 · Snapshot counter correction

**Fixture / Ausführung:** Counter rückwärts/vorwärts korrigieren, Equipment Switch, mehrere Results im Snapshot.

**Abnahme:** Kein aus bloßer Counter-Korrektur erfundenes Event; echte neue Results erhalten.

- [ ] Fixture implementiert und Revision dokumentiert
- [ ] Test tatsächlich ausgeführt
- [ ] Trace/Log und Abnahme archiviert

↳ [NEM · P0 · AUD-01 · AUD-P02c · Match-Audio von Counter-Differenzen auf tatsächliche neue Presentation-Events umstellen](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/AUD.md#nem-3c13ef57)
AUD-T12–15: keine doppelten oder aus Reconciliation erfundenen Cues.

---

### AUD-T15 · Life / World change

**Fixture / Ausführung:** Respawn, Round Start, Map Change mit laufenden World Voices und alten Commands.

**Abnahme:** Alte World/Life nicht aktiv; UI/Music nur nach expliziter Policy erhalten.

- [ ] Fixture implementiert und Revision dokumentiert
- [ ] Test tatsächlich ausgeführt
- [ ] Trace/Log und Abnahme archiviert

↳ [NEM · P0 · AUD-01 · AUD-P02d · Audio-World-/Life-Reset und alte Voice-Lifetimes kontrollieren](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/AUD.md#nem-7ed6d641)
AUD-T15: kein unbeabsichtigter alter World-/Life-Sound nach Wechsel.

---

### AUD-T16 · Fixed-tick catch-up

**Fixture / Ausführung:** 60/120/128 Hz, 30–240 FPS und 100/250-ms Hitches als Testprofile; Offline Sample Starts prüfen.

**Abnahme:** Bounded Late-/Catch-up-Policy; kein Burst veralteter Cues, kein Tick-Block.

- [ ] Fixture implementiert und Revision dokumentiert
- [ ] Test tatsächlich ausgeführt
- [ ] Trace/Log und Abnahme archiviert

↳ [ENG · P0 · AUD-03 · AUD-P04b · Sample Clock und blockgenaues Audio Scheduling entwickeln](../tasks/AUD.md#eng-6f69b357)
AUD-T05, T16, T34: kein Gameplay-Zeitdrift, reproduzierbare Sample Scheduling Resultate.

---

### AUD-T17 · Listener orientation

**Fixture / Ausführung:** Achsenfixture links/rechts/vorne/hinten/oben, Rotation, degenerate Up/Forward, Teleport.

**Abnahme:** Korrekte Adapter-Konvention und gültiger Listener Snapshot; Discontinuity kontrolliert.

- [ ] Fixture implementiert und Revision dokumentiert
- [ ] Test tatsächlich ausgeführt
- [ ] Trace/Log und Abnahme archiviert

↳ [ENG · P1 · AUD-06 · AUD-P06a · Listener-/Emitter-Handles und Coordinate Adapter definieren](../tasks/AUD.md#eng-6347fb28)
AUD-T17, T21: Links/Rechts/Oben/Hinten korrekt, keine Cross-World-Emitter.

---

### AUD-T18 · Distance attenuation

**Fixture / Ausführung:** Referenzkurve, Randpunkte, ungültige Distanzen/Parameter und Directivity.

**Abnahme:** Endliche begrenzte Gains und definierte Kurve; keine zufällige Backend-Policy.

- [ ] Fixture implementiert und Revision dokumentiert
- [ ] Test tatsächlich ausgeführt
- [ ] Trace/Log und Abnahme archiviert

↳ [ENG · P1 · AUD-06 · AUD-P06b · Stereo Spatializer und validierte räumliche Sound Profiles entwickeln](../tasks/AUD.md#eng-4f4921e3)
AUD-T17–19: korrekte Kanäle, endliche Gains, klarer Stereo-Fallback.

---

### AUD-T19 · Stereo spatialization

**Fixture / Ausführung:** Equal-power Pan an -1, 0, +1 und Zwischenwerten; analytische Kanalenergie.

**Abnahme:** gL²+gR²≈1 im Referenzpfad; Kanalzuordnung korrekt.

- [ ] Fixture implementiert und Revision dokumentiert
- [ ] Test tatsächlich ausgeführt
- [ ] Trace/Log und Abnahme archiviert

↳ [ENG · P1 · AUD-06 · AUD-P06b · Stereo Spatializer und validierte räumliche Sound Profiles entwickeln](../tasks/AUD.md#eng-4f4921e3)
AUD-T17–19: korrekte Kanäle, endliche Gains, klarer Stereo-Fallback.

---

### AUD-T20 · HRTF directional test

**Fixture / Ausführung:** Numerische impulse response und reale Kopfhörertests mit mehreren Richtungen/Listener Rotation.

**Abnahme:** Keine doppelte Spatialization; dokumentierte SDK-/Hörtest-Ergebnisse, Stereo-Fallback verfügbar.

- [ ] Fixture implementiert und Revision dokumentiert
- [ ] Test tatsächlich ausgeführt
- [ ] Trace/Log und Abnahme archiviert

↳ [ENG · P1 · AUD-06 · AUD-P06c · Optionalen HRTF-Spatializer mit Steam Audio evaluieren](../tasks/AUD.md#eng-c84a83fb)
AUD-T20, T34, T36: numerische und getrennte tatsächliche Hörabnahme, keine garantierte Verbesserung für jedes Gehör.

---

### AUD-T21 · Hidden remote emitter

**Fixture / Ausführung:** Gleiche Remote Event-History bei sichtbarem/unsichtbarem Actor, 15/30-Hz Pose Cadence.

**Abnahme:** Audio-Relevanz nicht Render Cone oder Skinning abhängig; NET-Relevanzvertrag eingehalten.

- [ ] Fixture implementiert und Revision dokumentiert
- [ ] Test tatsächlich ausgeführt
- [ ] Trace/Log und Abnahme archiviert

↳ [NEM · P1 · AUD-10 · AUD-P09f · Entfernte Character Emitter unabhängig von Render Visibility betreiben](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/AUD.md#nem-bb737a4c)
AUD-T21–25, T36: Audio unabhängig von Render LOD, kein unzulässiger Informationsgewinn gegenüber vereinbarter Spielregel.

---

### AUD-T22 · Footstep marker

**Fixture / Ausführung:** Gait-/Clip-Sync, links/rechts, Crouch, Crossfade und Hitches; Animation und bestätigte Kontakte trace.

**Abnahme:** Kein doppelter/fehlender Kontakt im vereinbarten Profil, zeitliche Toleranz dokumentiert.

- [ ] Fixture implementiert und Revision dokumentiert
- [ ] Test tatsächlich ausgeführt
- [ ] Trace/Log und Abnahme archiviert

↳ [NEM · P1 · AUD-07 · AUD-P07b · Footstep- und Landing-Cues mit Surface und bestätigter Intensität verbinden](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/AUD.md#nem-cff70c1c)
AUD-T22–24: bestätigte Kontakte stimmen mit Audio-Event und Surface überein.

---

### AUD-T23 · Surface audio

**Fixture / Ausführung:** Metall/Beton und unbekannte Surface-ID, dekoratives Material vs. PHY Contact.

**Abnahme:** Gemeinsame SurfaceType-Referenz und ausdrücklicher Fallback; keine Audio-eigene Kollisionsentscheidung.

- [ ] Fixture implementiert und Revision dokumentiert
- [ ] Test tatsächlich ausgeführt
- [ ] Trace/Log und Abnahme archiviert

↳ [ENG · P1 · AUD-07 · AUD-P07a · Gemeinsamen Surface-Audio-Contact-Vertrag definieren](../tasks/AUD.md#eng-28b309d9)
AUD-T22–24: korrekte gemeinsame Surface Identity, kein Audio-eigener Physics State.

---

### AUD-T24 · Landing intensity

**Fixture / Ausführung:** Mehrere bestätigte Landing Impacts und Gewichte; gleiche Kontakt-ID aus zwei Quellen.

**Abnahme:** Validierter Parameter konsumiert, Landing nur einmal.

- [ ] Fixture implementiert und Revision dokumentiert
- [ ] Test tatsächlich ausgeführt
- [ ] Trace/Log und Abnahme archiviert

↳ [NEM · P1 · AUD-07 · AUD-P07b · Footstep- und Landing-Cues mit Surface und bestätigter Intensität verbinden](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/AUD.md#nem-cff70c1c)
AUD-T22–24: bestätigte Kontakte stimmen mit Audio-Event und Surface überein.

---

### AUD-T25 · Movement loop lifecycle

**Fixture / Ausführung:** Slide/Wallrun/Ability Start, Update, Cancel, Respawn und Prediction Correction.

**Abnahme:** Genau eine passende Loop-Instance, kontrolliertes Ende und keine Leaks.

- [ ] Fixture implementiert und Revision dokumentiert
- [ ] Test tatsächlich ausgeführt
- [ ] Trace/Log und Abnahme archiviert

↳ [NEM · P1 · AUD-07 · AUD-P07c · Movement-Abilities und kontinuierliche Surface Loops konsumieren](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/AUD.md#nem-39d645e1)
AUD-T25, T12–16: genau eine gültige Loop-Instance je Scope, keine Änderung von Movement-Regeln.

---

### AUD-T26 · Dynamic occlusion

**Fixture / Ausführung:** Offen/geschlossen, dynamische Tür, invalidierte World Revision und Audio-only Geometry.

**Abnahme:** Gültige aktualisierte Direct-/Filterdaten, kein Callback-World-Lock, geglättete Transition.

- [ ] Fixture implementiert und Revision dokumentiert
- [ ] Test tatsächlich ausgeführt
- [ ] Trace/Log und Abnahme archiviert

↳ [ENG · P1 · AUD-08 · AUD-P08b · Budgetierte Direct Sound-/Occlusion-Queries außerhalb des Audio-Pfads entwickeln](../tasks/AUD.md#eng-de2be121)
AUD-T26, T34: gültige akustische Updates ohne blockierende Mixer-Arbeit.

---

### AUD-T27 · Room transition

**Fixture / Ausführung:** Outdoor/Indoor/Connected Rooms, dynamische Region-Änderung und schnelle Übergänge.

**Abnahme:** Kontrollierte Reverb-/Send-Überblendung und begrenzte Tails.

- [ ] Fixture implementiert und Revision dokumentiert
- [ ] Test tatsächlich ausgeführt
- [ ] Trace/Log und Abnahme archiviert

↳ [ENG · P1 · AUD-08 · AUD-P08c · Acoustic Rooms, Portals und Reverb Sends integrieren](../tasks/AUD.md#eng-a38439a8)
AUD-T27, T34: kontrollierte Raumübergänge und bounded DSP-Tails.

---

### AUD-T28 · Acoustic bake revision

**Fixture / Ausführung:** Probe mit falschem Geometry/Material/SDK Hash, Cell Eviction und fehlende Bake-Daten.

**Abnahme:** Revision abgelehnt bzw. definierter Fallback; Bake-/Runtime-Leases konsistent.

- [ ] Fixture implementiert und Revision dokumentiert
- [ ] Test tatsächlich ausgeführt
- [ ] Trace/Log und Abnahme archiviert

↳ [ENG · P2 · AUD-08 · AUD-P08d · Steam Audio Acoustic Bake und versionierte Probe Cells evaluieren](../tasks/AUD.md#eng-67984852)
AUD-T28, T34: optionale Adoption erst nach Bake-/Runtime-/Licensing-Gate.

---

### AUD-T29 · Invalid audio asset

**Fixture / Ausführung:** Leere/truncated WAV/FLAC, große Dauer/Channels, invalid loop, über Budget, fehlende Referenzen.

**Abnahme:** Keine Partial Publish oder unkontrollierte Decoder Allocation; verständlicher Error.

- [ ] Fixture implementiert und Revision dokumentiert
- [ ] Test tatsächlich ausgeführt
- [ ] Trace/Log und Abnahme archiviert

↳ [ENG · P1 · AUD-04 · AUD-P05b · Bounded Audio Decoder und Offline-Cook-Rezepte entwickeln](../tasks/AUD.md#eng-b16f5a2b)
AUD-T29–30: kein Partial Publish, unterstützte Formate und Limits dokumentiert.

---

### AUD-T30 · Shared sound assets

**Fixture / Ausführung:** Mehrere Voices/Worlds mit gleicher Clip Revision, Reimport und Device Reopen.

**Abnahme:** Eine gemeinsame immutable Revision, alte Lease gültig bis Retire.

- [ ] Fixture implementiert und Revision dokumentiert
- [ ] Test tatsächlich ausgeführt
- [ ] Trace/Log und Abnahme archiviert

↳ [ENG · P1 · AUD-04 · AUD-P05c · Shared Audio-Clip-Cache und revisionssichere Leases anbinden](../tasks/AUD.md#eng-e78a0f0c)
AUD-T09, T15, T30, T31: keine veralteten Pointer, keine unnötigen Clipkopien.

---

### AUD-T31 · Streaming underrun

**Fixture / Ausführung:** Künstlich langsamer IO/Decode, Ring Buffer leer, EOF/Seek/Loop/Cancel.

**Abnahme:** Explizite Silence/Recovery und Counter, kein synchroner Read im Callback.

- [ ] Fixture implementiert und Revision dokumentiert
- [ ] Test tatsächlich ausgeführt
- [ ] Trace/Log und Abnahme archiviert

↳ [ENG · P1 · AUD-09 · AUD-P09a · Bounded Audio Streaming und Decoder Ring Buffers integrieren](../tasks/AUD.md#eng-d7425744)
AUD-T31, T34: bounded IO und kontrollierter Underrun mit Telemetry.

---

### AUD-T32 · Mixer gain / clipping

**Fixture / Ausführung:** Analytische Summe, Bus Gain/Mute/Send, ungültige Graph-Zyklen, Peak/NaN und Limiter.

**Abnahme:** Gültiger endlicher Output, richtige Routing-/Gain-Policy, dokumentierter Limiter Delay.

- [ ] Fixture implementiert und Revision dokumentiert
- [ ] Test tatsächlich ausgeführt
- [ ] Trace/Log und Abnahme archiviert

↳ [ENG · P1 · AUD-05 · AUD-P05h · Hierarchische Audio Busse und typisierten DSP Graph entwickeln](../tasks/AUD.md#eng-71b80897)
AUD-T32, T34: korrekter Mix, bounded Graph und keine unerlaubten Callback-Allokationen.

---

### AUD-T33 · Audio settings roundtrip

**Fixture / Ausführung:** Alte Config laden, Master/Bus/Output/Mono/Device ändern, Save/Reopen und malformed reload.

**Abnahme:** Gültige persistierte Einstellungen tatsächlich konsumiert, Last Known Good erhalten.

- [ ] Fixture implementiert und Revision dokumentiert
- [ ] Test tatsächlich ausgeführt
- [ ] Trace/Log und Abnahme archiviert

↳ [NEM · P1 · AUD-05 · AUD-P05j · Audio Settings in GameSettings und bestehende Persistenz integrieren](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/AUD.md#nem-2632c508)
AUD-T33: gespeicherte Einstellungen wirken tatsächlich im Mixer; keine Audio-Settings im autoritativen Gameplay-Manifest.

---

### AUD-T34 · Real-time stress

**Fixture / Ausführung:** 4–128 physische Voices, bis 1024 logische, 0–16 Streams, 128/256/512 Blocks, Fault Injection und 1h/4h Soak.

**Abnahme:** P99/max/Jitter und Underruns protokolliert, bounded Arbeit und keine ungeplanten Callback Allocations im vereinbarten Profil.

- [ ] Fixture implementiert und Revision dokumentiert
- [ ] Test tatsächlich ausgeführt
- [ ] Trace/Log und Abnahme archiviert

↳ [ENG · P1 · AUD-11 · AUD-P01c · Audio Trace, Mixer-Metriken und blockbasierte Echtzeit-Diagnostics bereitstellen](../tasks/AUD.md#eng-d23fe0df)
AUD-T34, T36: keine Audio-Performance-Behauptung nur aus CTest-Zeit oder Queue Acceptance.

---

### AUD-T35 · Studio-to-Game roundtrip

**Fixture / Ausführung:** Import, Preview, Event/Surface/Bus/Emitter Edit, Undo, Save/Reopen, Cook und actual Game Consumer.

**Abnahme:** Identische Asset-/Event-Revision und tatsächliches Audio; native UI/Owner-Abnahme getrennt.

- [ ] Fixture implementiert und Revision dokumentiert
- [ ] Test tatsächlich ausgeführt
- [ ] Trace/Log und Abnahme archiviert

↳ [STU · P0 · AUD-12 · AUD-P10g · Audio Studio-to-Game-Roundtrip und native Owner-Abnahme durchführen](../../studio/tasks/AUD.md#stu-9c036666)
AUD-T35–36: kein grünes UI-/Hardware-Gate allein durch statische Workspace-Validierung.

---

### AUD-T36 · Full 6v6 audio acceptance

**Fixture / Ausführung:** 1/2/12 Spieler, reale Map-Piloten, Stereo/HRTF, Netzimpairment, schnelle States, Device-Matrix und Hörtests.

**Abnahme:** Vereinbarte Budgets, Event-/Surface-/Timeline-/Accessibility-/Fairness-Abnahme; kein automatisch freigegebener Voice Chat.

- [ ] Fixture implementiert und Revision dokumentiert
- [ ] Test tatsächlich ausgeführt
- [ ] Trace/Log und Abnahme archiviert

↳ [NEM · P0 · AUD-12 · AUD-P10f · Nemisis 6v6 Spatial-/Movement-Audio und Consumer-Abnahme durchführen](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/AUD.md#nem-253bc594)
AUD-T21–28, T33–36: tatsächliche Spielabnahme; 165 FPS nicht aus Audiobudget ableiten.

---

### 🏁 Acht Production Gates

**AUD-G01 · Offline / compatibility**

Vorhandene Synthese-/Cue-Tests, Null/Offline, Headless/SDK; exakte Pins und Backend-Flags.

- [ ] Nachweis vorhanden
- [ ] Abnahme dokumentiert

↳ [ENG · P0 · AUD-12 · AUD-P01d · Audio Engine Contract-, Device- und Real-time-Soak-Gates abnehmen](../tasks/AUD.md#eng-0ddfb433)
Production Gate: Offline Contracts, Device Functionality und Performance einzeln belegt; optionale HRTF nur bei tatsächlicher Abnahme.

**AUD-G02 · Device & lifecycle**

Separate --device Lane, physische Geräte/Formatwechsel, Fault Injection, Reopen/Shutdown.

- [ ] Nachweis vorhanden
- [ ] Abnahme dokumentiert

↳ [ENG · P0 · AUD-12 · AUD-P01d · Audio Engine Contract-, Device- und Real-time-Soak-Gates abnehmen](../tasks/AUD.md#eng-0ddfb433)
Production Gate: Offline Contracts, Device Functionality und Performance einzeln belegt; optionale HRTF nur bei tatsächlicher Abnahme.

**AUD-G03 · Event / timeline**

Local/Match parity, Replay, Counter corrections, Life/World/late events und sample scheduling.

- [ ] Nachweis vorhanden
- [ ] Abnahme dokumentiert

↳ [NEM · P1 · AUD-10 · AUD-P09e · Remote Audio Events in vorhandene NET-/GPL-Presentation-Verträge integrieren](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/AUD.md#nem-435c104c)
AUD-T12–16, T21: gemeinsame Timeline und keine doppelte Replication.

**AUD-G04 · Assets / mixer / real-time**

Decode, Cook, Cache, Voice budget, DSP, Queue, Streaming, 1h/4h Soak und Loopback.

- [ ] Nachweis vorhanden
- [ ] Abnahme dokumentiert

↳ [ENG · P0 · AUD-12 · AUD-P01d · Audio Engine Contract-, Device- und Real-time-Soak-Gates abnehmen](../tasks/AUD.md#eng-0ddfb433)
Production Gate: Offline Contracts, Device Functionality und Performance einzeln belegt; optionale HRTF nur bei tatsächlicher Abnahme.

**AUD-G05 · Spatial / acoustic**

Stereo math, Coordinate adapter, Hörtests, optionaler HRTF, Outdoor/Indoor/Connected Rooms, Nysa/Helion.

- [ ] Nachweis vorhanden
- [ ] Abnahme dokumentiert

↳ [NEM · P1 · AUD-08 · AUD-P08e · Nysa-/Helion-Raumabschnitt als Acoustic Consumer pilotieren](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/AUD.md#nem-8bade2f5)
AUD-T26–28, T36: tatsächlicher Map-Consumer; keine vollständige Map-Hörabnahme aus Fixture ableiten.

**AUD-G06 · Gameplay / network**

Surface/Footsteps, Movement/Action Loops, Remote-Relevance und NET impairment.

- [ ] Nachweis vorhanden
- [ ] Abnahme dokumentiert

↳ [NEM · P0 · AUD-12 · AUD-P10f · Nemisis 6v6 Spatial-/Movement-Audio und Consumer-Abnahme durchführen](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/AUD.md#nem-253bc594)
AUD-T21–28, T33–36: tatsächliche Spielabnahme; 165 FPS nicht aus Audiobudget ableiten.

**AUD-G07 · Studio-to-game**

Import/Event/Surface/World/Mixer Preview, Save/Reopen/Cook, tatsächlicher Runtime-Consumer; nativer Blocker separat.

- [ ] Nachweis vorhanden
- [ ] Abnahme dokumentiert

↳ [STU · P0 · AUD-12 · AUD-P10g · Audio Studio-to-Game-Roundtrip und native Owner-Abnahme durchführen](../../studio/tasks/AUD.md#stu-9c036666)
AUD-T35–36: kein grünes UI-/Hardware-Gate allein durch statische Workspace-Validierung.

**AUD-G08 · Production & owner**

6v6, Hardware, Accessibility/Fairness, echte Hör- und Owner-Abnahme, dokumentierte Budgets; Voice Chat optional.

- [ ] Nachweis vorhanden
- [ ] Abnahme dokumentiert

↳ [STU · P0 · AUD-12 · AUD-P10g · Audio Studio-to-Game-Roundtrip und native Owner-Abnahme durchführen](../../studio/tasks/AUD.md#stu-9c036666)
AUD-T35–36: kein grünes UI-/Hardware-Gate allein durch statische Workspace-Validierung.

### Quellen & Keywords (AUD)

[`engine/src/platform/AudioOutput.cpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/platform/AudioOutput.cpp) · [`engine/include/novacore/platform/AudioOutput.hpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/include/novacore/platform/AudioOutput.hpp) · [`game/src/audio/GameAudio.cpp`](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/audio/GameAudio.cpp) · [`game/include/nemisis/audio/GameAudio.hpp`](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/include/nemisis/audio/GameAudio.hpp) · [`tests/game_audio_tests.cpp`](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/tests/game_audio_tests.cpp) · [`CMakeLists.txt`](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/CMakeLists.txt) · [CI Ubuntu Job 145109750763](https://github.com/YoungJibbit95/Nemisis/actions/runs/47352905805/job/145109750763) · [CI Windows Job 145109750548](https://github.com/YoungJibbit95/Nemisis/actions/runs/47352905805/job/145109750548) · [miniaudio Manual](https://miniaud.io/docs/manual/) · [Steam Audio C API](https://valvesoftware.github.io/steam-audio/doc/capi/)

Keywords: AUD, Audio Engine, Events, Sample Clock, Voice Lifetime, Surface Audio, Spatialization, HRTF, Acoustics, Mixer, Studio.

---

<a name="kapitel-19"></a>

## 🧪 STU · QA, Regressionen und Production Gates · Novacore

**36 neue geplante Tests, nicht ausgeführt.** STU-T01–36 sind Planungs-IDs. Native CI, Headless, Software-Vulkan, physische GPU und Owner-Abnahme bleiben getrennt.

- **Neue Regressionstests** · 36
- **Neue Production Gates** · 8
- **Neu ausgeführte Studio-/Hardware-Tests** · 0

### 📌 Vorhandene Evidenz

[Native CI 04.12.2026](https://github.com/YoungJibbit95/Nemisis/actions/runs/47352905858/job/145109749214): sechs vorherige Schritte erfolgreich, Construction **x11 not available** vor Readiness, Workspace nicht erreicht. [Headless Engine 22/22](https://github.com/YoungJibbit95/Novacore-Engine/actions/runs/47498348281) und [Game 59/59 Ubuntu/Windows](https://github.com/YoungJibbit95/Nemisis/actions/runs/47352905805) sind historische Nachweise, nicht neu ausgeführt. Optionale ImGui UI-/pose-tests nur bei entsprechendem Build; keine Behauptung, diese seien in Headless-Läufen enthalten.

- **CPU contracts** · novacore_world_editor_cpu/help/input/assets; optional studio_ui, --pose-test
- **Smoke** · --studio-smoke / --vulkan-smoke, real backend und matching submitted extent
- **Full** · CPU + AuthoredWorld KCC + Game Vulkan
- **Native** · Linux X11/Xvfb + lavapipe: automatisierte Interaction Suites
- **Physical / Owner** · Windows/Linux, echte GPU/Device/HiDPI und Designer-/Walking-Abnahme offen

### Regressionstest-Matrix

| Test-ID | Szenario | Abnahmekriterium |
| --- | --- | --- |
| STU-T01 | Native SDL Startup | Original CI-Umgebung und lokales natives Fenster mit dokumentiertem Driver; verfügbare Window und Backend nachweisen. |
| STU-T02 | Native Vulkan Startup | Echter vulkan-world Backend, swapchain, extent, mindestens 3 submissions, actual UI/scene draws, keine pipeline failures. |
| STU-T03 | Xvfb Lifecycle | Alle acht Native Suites isoliert starten; DISPLAY/Xauthority/SDL driver/ICD, Exit/Timeout und report.json vollständig. |
| STU-T04 | Engine-/Game-Pin-Mismatch | Main und exakten Game/UI-Pin vergleichen; schema-/build mismatch sichtbar, keine stille Substitution. |
| STU-T05 | World Schema Compatibility | Schema 1–3 und Main Schema 4 in unterstütztem Consumer, save/reopen/check-map/Collision; unsupported ablehnen. |
| STU-T06 | Multi-Document Dirty State | Map clean/Grip dirty, mehrere dirty Docs, Close/Open/Projectwechsel und catalog reload; Save/Discard/Cancel explizit. |
| STU-T07 | External Source Change | Nach Laden Source extern ändern, Save verweigert ohne explizite Konfliktauflösung; Save Copy erhält beide Revisionen. |
| STU-T08 | Safe Save Failure | Read-only, write/rename fault, unerreichbarer Pfad; alte gültige Datei und Working Revision bleiben erhalten. |
| STU-T09 | Document Recovery | Separaten Autosave-Kandidaten nach unterbrochenem Prozess identifizieren, validieren und ausdrücklich wiederherstellen. |
| STU-T10 | Transaction Undo/Redo | Room batch, multi-property, slider/gizmo/graph; exakt ein Edit und korrektes rollback/redo samt IDs und schema. |
| STU-T11 | History Memory Budget | Große Payloads und 128 kleine Edits, Budgetgrenze und redo branch; kein stiller Teilcommit. |
| STU-T12 | Multi-Object Editing | Kompatible gemeinsame Felder, Mixed Value und stable ordered selection; invalide Kombination atomar abweisen. |
| STU-T13 | Invalid Property Value | NaN/Inf, trailing chars, out of range, stale field/asset/schema; Draft erhalten, kein invalid commit. |
| STU-T14 | Workspace Isolation | World Save in Content/Diagnostics blockieren, dirty state erhalten, gesture und preview jobs bei Switch absichern. |
| STU-T15 | Input Focus Loss | Focus/Alt-Tab, Popup, Escape, held mouse/keys, relative capture; Gesture kontrolliert beenden. |
| STU-T16 | Input Queue Overflow | 2048er Overflow mit motion/text/release, no mutation, input resync und fresh gesture; keine unkontrollierte Session-Aufgabe. |
| STU-T17 | Dock Resize | Umzug/Resize zwischen Frames; Picking nur gegen tatsächlich gezeigte Region/Camera revision, kein stale hit. |
| STU-T18 | HiDPI / Monitor Change | 100/125/150/200% DPI, 960×540 bis 4K/ultrawide, echte Auswahl, Font, clipping und physische Monitorwechsel. |
| STU-T19 | Layout Migration | Persönliche .ini laden, fehlende Panels und schema migration/reset; Document bytes unverändert. |
| STU-T20 | UI Geometry Limits | 1 Mio/3 Mio/10k Grenzen, invalid index, NaN, callback, unknown texture und fractional scissor; sichere Ablehnung. |
| STU-T21 | UI Texture Upload | Cold vs. warm texture upload, actual queue wait und descriptor budget; warm editing ohne ungeplanten globalen wait. |
| STU-T22 | Preview Cancellation | A→B→A, cancel, close und project change; altes Job Result wird nicht veröffentlicht. |
| STU-T23 | Preview Reimport | Gleiche Asset ID mit neuer ContentRevision; neue Preview, gültiger last-known-good state bei Fehler. |
| STU-T24 | Preview Resource Lifetime | Repeated open/suspend/resume/close, resize, offscreen and GPU fence completion; keine premature frees. |
| STU-T25 | Asset Browser Scaling | 171/1k/10k/20k Records, filter/cache/clipper, thumbnail budgets, dependency view und warm resource update messen. |
| STU-T26 | Rig Profile Roundtrip | Grip/Socket/clip/offset ändern, save/reopen, tatsächliches Nemisis Item/Rig auf identischer revision vergleichen. |
| STU-T27 | Pose Editing | Working pose vs. persistent asset unterscheiden; cancel/bind reset/imported bytes erhalten; CPU/GPU pose parity. |
| STU-T28 | Animation Graph | Typed graph, invalid edge/cycle nach fachlichem Vertrag, compile, save/reopen und ANM runtime actual output. |
| STU-T29 | Material Instance | Persistente PBR-Parameter und Asset References im echten Shader und Nemisis Consumer; kein preview-only Wert als gespeichert. |
| STU-T30 | Shader Compile Failure | Invalid source/ports/bindings/variant pressure; keine ungültige Pipeline publizieren, letzte gültige weiterhin rendern. |
| STU-T31 | Gameplay Authoring | Character/Ability Component dependencies prüfen, gemeinsamer Motor/GPL simulation, Save/Reopen und Server-Manifest. |
| STU-T32 | UI Document Preview | RML/RCSS und tatsächliche Action/Settings-Bindings mit RmlUi, focus/input/resolution/reduced-motion; game roundtrip. |
| STU-T33 | Audio Event Authoring | Sound/Surface/Bus/Spatial Profile in gemeinsamer AUD Runtime, actual event und device/preview roundtrip. |
| STU-T34 | Playtest Process Lifecycle | Saved/preview snapshot, invalid manifest, stop/exit/detach, failure/timeout und ownership/cleanup prüfen. |
| STU-T35 | Multiplayer Playtest | Lokale Host + zwei Clients, isolierte paths/ports, manifest identity, join/cancel/reconnect und teardown mit NET/SRV. |
| STU-T36 | Studio Production Soak | Wiederholte Projekt/Workspace/Previewwechsel, native UI/Hardware/Owner, memory/resource/process stability und source hashes. |

---

### STU-G01 · Native Startup & Compatibility

**Tests:** STU-T01–05. Exakte Pins, 8/8 native Schritte, real SDL/Vulkan; physische Gates separat.

- [ ] Exakte Revision, Fixture und Testumgebung festgehalten
- [ ] Vorgesehene Prüfungen tatsächlich ausgeführt und Resultate archiviert
- [ ] Fehler-/Skip-/Capability-Grenzen separat dokumentiert
- [ ] Consumer- beziehungsweise Owner-Abnahme nachgewiesen

---

### STU-G02 · Document Reliability

**Tests:** STU-T06–13. Map/Grip Dirty, source conflict, recovery, bounded history, transactions ohne Teilcommit.

- [ ] Exakte Revision, Fixture und Testumgebung festgehalten
- [ ] Vorgesehene Prüfungen tatsächlich ausgeführt und Resultate archiviert
- [ ] Fehler-/Skip-/Capability-Grenzen separat dokumentiert
- [ ] Consumer- beziehungsweise Owner-Abnahme nachgewiesen

---

### STU-G03 · Native UI & Input

**Tests:** STU-T14–19. Fokus, Overflow, Docking, DPI, layout, echte Pointer/Keyboard/Gesture-Interaktion.

- [ ] Exakte Revision, Fixture und Testumgebung festgehalten
- [ ] Vorgesehene Prüfungen tatsächlich ausgeführt und Resultate archiviert
- [ ] Fehler-/Skip-/Capability-Grenzen separat dokumentiert
- [ ] Consumer- beziehungsweise Owner-Abnahme nachgewiesen

---

### STU-G04 · Renderer, Preview & Content

**Tests:** STU-T20–25. Geometry/texture validation, async upload, cancellation, correct revisions und memory/fence lifecycle.

- [ ] Exakte Revision, Fixture und Testumgebung festgehalten
- [ ] Vorgesehene Prüfungen tatsächlich ausgeführt und Resultate archiviert
- [ ] Fehler-/Skip-/Capability-Grenzen separat dokumentiert
- [ ] Consumer- beziehungsweise Owner-Abnahme nachgewiesen

↳ [ENG · P1 · STU-03 · STU-P03g · UI Texture Handles und Draw-Packet-Budgets für echte Preview-Ressourcen erweitern](../tasks/STU.md#eng-ed2e9def)
STU-T20–21, T24, T32: gemeinsame UI API ohne Vulkan-Typen in Studio/Game.

↳ [ENG · P1 · STU-03 · STU-P04a · Vulkan UI-Texturen an gemeinsamen RND Upload Scheduler anbinden](../tasks/STU.md#eng-aab411d4)
STU-T21, T24: kein ungeplanter QueueWaitIdle im vereinbarten Warm Path; RND bleibt GPU-Owner.

↳ [ENG · P1 · STU-04 · STU-P04b · Backendneutrale Offscreen Preview Render Targets als RND-Consumer bereitstellen](../tasks/STU.md#eng-04ea9a16)
STU-T20–24, T32: ein echter unabhängiger Preview Target ohne eigenen Vulkan-Renderer.

---

### STU-G05 · World & Character

**Tests:** STU-T05,10–13,26–27,31. Frontier/Nysa working copies und Character/First Person gegen tatsächliche Runtime; vorhandene WLD/ANM/MOV/GPL-Gates.

- [ ] Exakte Revision, Fixture und Testumgebung festgehalten
- [ ] Vorgesehene Prüfungen tatsächlich ausgeführt und Resultate archiviert
- [ ] Fehler-/Skip-/Capability-Grenzen separat dokumentiert
- [ ] Consumer- beziehungsweise Owner-Abnahme nachgewiesen

---

### STU-G06 · Graph / Material / UI / Audio

**Tests:** STU-T28–33. Je freigegebenem Typ Save/Reopen/Cook/Actual Consumer; optionale Research-Kandidaten nicht als fertig behandeln.

- [ ] Exakte Revision, Fixture und Testumgebung festgehalten
- [ ] Vorgesehene Prüfungen tatsächlich ausgeführt und Resultate archiviert
- [ ] Fehler-/Skip-/Capability-Grenzen separat dokumentiert
- [ ] Consumer- beziehungsweise Owner-Abnahme nachgewiesen

---

### STU-G07 · Project, Laboratories & Playtests

**Tests:** STU-T34–35. Exakte Sessions, safe preview snapshot, source protection, local host/2 clients, trace namespaces.

- [ ] Exakte Revision, Fixture und Testumgebung festgehalten
- [ ] Vorgesehene Prüfungen tatsächlich ausgeführt und Resultate archiviert
- [ ] Fehler-/Skip-/Capability-Grenzen separat dokumentiert
- [ ] Consumer- beziehungsweise Owner-Abnahme nachgewiesen

---

### STU-G08 · Production & Owner

**Tests:** STU-T36. Physical Windows/Linux, DPI/interaction, profile/memory/soak, manuelle Designer-Workflows und freigegebener Umfang.

- [ ] Exakte Revision, Fixture und Testumgebung festgehalten
- [ ] Vorgesehene Prüfungen tatsächlich ausgeführt und Resultate archiviert
- [ ] Fehler-/Skip-/Capability-Grenzen separat dokumentiert
- [ ] Consumer- beziehungsweise Owner-Abnahme nachgewiesen

### ⚡ Benchmark- und Soak-Matrix

- **World Objects** · 17, 100, 1.000, 10.000, 50.000 synthetisch
- **Asset Catalog** · 171, 1.000, 10.000, 20.000
- **Graph nodes** · 50, 250, 1.000, 5.000 synthetisch
- **Views** · 1, 2, 4 (spätere Evaluation)
- **Resolution / DPI** · 960×540 bis 4K und Ultrawide, 100/125/150/200 Prozent
- **Lifecycle** · Cold/warm, cancel/reimport, resize/minimize, workspace/project switch, close/stop/detach
- **Hardware** · Windows/Linux, definierte CPU/GPU/Driver/Display; physische Owner-Abnahme getrennt

Vorgeschlagene Zielbudgets: interaktives Studio zunächst 60 FPS; UI Build + Conversion CPU P99 ≤1,0 ms; unveränderte World Resource Update P99 ≤0,25 ms; Import außerhalb UI Hot Path; kein ungeplanter blocking GPU upload im vereinbarten Warm Path; null ungültige publizierte Document Revisionen; begrenzte History/Preview memory. Noch keine Messung. 165 FPS Game = 6,06 ms; keine Übertragung historischer Gallery-Werte auf Studio/Spiel. Capture CPU/GPU/critical path, startup/cold/warm, input latency, resource memory, queue waits, source hashes und soak.

### 🔗 Quellen und Keywords · STU

Fachanalyse 06.12.2026 · Engine `b1d639714f68d0d472e1cf8e9c56786522a390ef` · Game `2abcee7e51987c221c7bb60c9b6f2874d54ce116` · beide Game/UI-Pins `4957f2de14a10a8a49c74bc18d77e3904e5375bf`. Dokumentation 07.12.2026.

[`tools/world_editor/CMakeLists.txt`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/CMakeLists.txt) · [`tools/world_editor/app/EditorApplication.cpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/app/EditorApplication.cpp) · [`tools/world_editor/document/EditorSession.hpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/document/EditorSession.hpp) · [`tools/world_editor/document/WorldFile.cpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/document/WorldFile.cpp) · [`tools/world_editor/ui/studio/StudioUi.cpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/ui/studio/StudioUi.cpp) · [`tools/world_editor/ui/studio/StudioDrawData.cpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/ui/studio/StudioDrawData.cpp) · [`tools/world_editor/ui/studio/ImGui.cmake`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/ui/studio/ImGui.cmake) · [`tools/world_editor/workspaces/StudioWorkspace.hpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/workspaces/StudioWorkspace.hpp) · [`tools/studio/Run-StudioValidation.py`](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/tools/studio/Run-StudioValidation.py) · [`docs/NOVACORE_STUDIO_LAUNCHER.md`](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/docs/NOVACORE_STUDIO_LAUNCHER.md) · [`docs/ui/UI_ROADMAP.md`](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/docs/ui/UI_ROADMAP.md) · [Native CI](https://github.com/YoungJibbit95/Nemisis/actions/runs/47352905858/job/145109749214)

Keywords: STU, Studio, Editor, Document, Transactions, ImGui, Preview, RmlUi, Runtime Roundtrip, Native QA.
