# 🚀 Gemeinsames Revisionsregister · Teil 2

[Gemeinsame Integration](../README.md) · [NovaCore Engine](../engine/README.md) · [Nemisis](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/README.md) · [NovaCore Studio](../studio/README.md)

Nexus-Export vom 12. Dezember 2026 · [Aktueller Abgleich](../README.md)

Datierte Messwerte und Fortschrittsanzeigen gelten für den jeweiligen Quellstand. Die verlinkten Aufgaben enthalten die Voraussetzungen und Abnahmekriterien.

<!-- Nexus note 4006d0a8-cead-5221-bfb6-2aa96100f4c6 · 2026-12-07T09:36:04.950Z -->

[Teil 1](Revisionsregister.md) · **Teil 2**

- [🔗 STU · Gemeinsame Revisions-, Ownership- und Consumer-Verträge](#kapitel-17)

<a name="kapitel-17"></a>

## 🔗 STU · Gemeinsame Revisions-, Ownership- und Consumer-Verträge

Fachanalyse 06.12.2026 · Engine `b1d639714f68d0d472e1cf8e9c56786522a390ef` · Game `2abcee7e51987c221c7bb60c9b6f2874d54ce116` · beide Game/UI-Pins `4957f2de14a10a8a49c74bc18d77e3904e5375bf`. Dokumentation 07.12.2026.

**STU besitzt Editor UI, Documents, Authoring Commands, Preview Requests und Playtest Sessions.** Fachsysteme behalten ihre Runtime. Exakte Pin-Kompatibilität vor Editor-/World-/Rig-Freigabe. Aktuelle Main/Pin-Diffs: StudioDrawData bytegleich, EditorSession und StudioPanels Schema-4 Mesh Collision auf Main, EditorApplication Character probe indexedDraws>0. Game Pin unterstützt noch Schema 3. Native Job [145109749214](https://github.com/YoungJibbit95/Nemisis/actions/runs/47352905858/job/145109749214) endet beim SDL-/X11-Startup, nicht während Construction. Sechs Schritte erfolgreich, Workspace-Suite nicht erreicht. Keine neue Ausführung.

| Bereich | Kanonischer gemeinsamer Vertrag | STU-Anbindung |
| --- | --- | --- |
| RND | GPU resources, upload, PBR, frame/target lifetime, UI packet | UI texture handles und async upload; offscreen target; shader candidate; native consumer |
| AST | GUID/revision, cooking, DDC, shared assets, dependencies, leases | Cancellable Preview/Content Actions, actual job/asset status |
| PHY | Shapes, contacts, queries, constraints | Collider inspector, echte preview/query fixture |
| MOV | Input, movement profile, motor und replays | Character Designer und Movement Laboratory |
| NET | Event/replication identity, prediction, diagnostics | Trace namespace, local multi-client test |
| SRV | Headless packages, authority, process/health | Host launcher, manifest handshake, session-scoped logs |
| ANM | Skeleton/Rig/Clip, GPU palette, IK, action timeline | Rig/First Person, persistent timeline, graph UI, actual preview |
| GPL | Archetypes, abilities, effects, item/interaction definitions | Typed Property/Graph Authoring, keine UI-only authority |
| CORE | Services, jobs, memory, reflection, ECS, transform, source revisions | Editor lifecycle, documents, transactions, isolated preview worlds |
| WLD | World Source, Prefab/Hierarchy, Cook, Cells, collision, working copies | World authoring und safe save, versioned playtest snapshot |
| AUD | Sound event/assets, voice/mixer/acoustics | Audio inspector und actual AUD preview, shared document/graph |
| Nemisis UI | GameMenu/GameApp/UiCanvas, optional RmlUi + FreeType | Echter RmlUi Screen und UI Document preview; Studio bleibt ImGui |

### Native Aufgabenbeziehungen

Keine Fachaufgaben duplizieren. Alle alten Abhängigkeiten bleiben; acht bestehende Aufgaben erhalten eine zusätzliche gemeinsame STU-Voraussetzung (Native CI, Preview, Property, Timeline oder Graph). Bestehende Fach-Scope bleibt maßgeblich. Alle neuen Tasks sind todo, keine neuen Deadlines.

↳ [STU · P0 · STU-00 · STU-P01a · Studio Baseline und echte Editor-Workloads erfassen](../studio/tasks/STU.md#stu-0e6eb00f)
STU-T01–05, T25, T36: belegte Baseline inklusive fehlender Messungen; keine Gallery-Zahlen als Studio-Benchmark.

↳ [STU · P0 · STU-00 · STU-P01b · SDL-/X11-Startup-Abbruch des nativen Construction-Gates diagnostizieren](../studio/tasks/STU.md#stu-a1b082a7)
STU-T01–03: reproduzierbarer grüner vollständiger Native-Lauf; kein Beweis eines Wall-/Room-Algorithmusfehlers aus dem bisherigen Abbruch.

↳ [STU · P0 · STU-00 · STU-P01c · Studio Capability- und Revisions-Preflight vor Authoring ergänzen](../studio/tasks/STU.md#stu-1d0b022a)
STU-T04–05: inkompatibler Consumer sichtbar abgelehnt; kein automatischer Repin.

↳ [STU · P0 · STU-01 · STU-P02a · Projektweiten Dirty State für Map, Grip und weitere Dokumente absichern](../studio/tasks/STU.md#stu-5174cdbe)
STU-T06, T08–09, T26–27: Dirty Grip bleibt erhalten bis bestätigtem Save/Discard; Source-Konflikt über WLD-10.

↳ [STU · P0 · STU-01 · STU-P02b · Native Dialog Requests und Cancellation an Document-Lifetime binden](../studio/tasks/STU.md#stu-14473a58)
STU-T06–09, T15: nur aktuelle autorisierte Dialogantwort ändert Dokument oder Zielpfad.

↳ [STU · P0 · STU-01 · STU-P02c · Expliziten Stop-/Detach- und Exit-Vertrag für externe Playtests entwickeln](../studio/tasks/STU.md#stu-805d50cc)
STU-T34: nachvollziehbarer Prozesszustand, kein unbeabsichtigter orphaned Prozess; bewusstes Detach bleibt erlaubt.

↳ [STU · P0 · STU-01 · STU-P03a · Input Queue Overflow und Gesture Recovery sicher behandeln](../studio/tasks/STU.md#stu-7ed621df)
STU-T14–16: keine ungewollte Mutation, kein stuck capture, geeigneter Recovery statt Session-Abbruch.

↳ [STU · P1 · STU-02 · STU-P02d · EditorApplication in Lifecycle und spezialisierte Services extrahieren](../studio/tasks/STU.md#stu-eacf4150)
STU-T14, T24, T34, T36: kleiner koordinierender Loop ohne konkurrierenden Engine Core.

↳ [STU · P1 · STU-02 · STU-P02e · Gemeinsamen EditorDocumentManager und stabile Document-Identitäten bereitstellen](../studio/tasks/STU.md#stu-dc5f94ce)
STU-T06, T10, T14, T26–27: gemeinsames Dokument, mehrere Views, keine unabhängigen widersprüchlichen Kopien.

↳ [STU · P1 · STU-02 · STU-P02f · Typisierte Editor Commands und generische Transaktionen entwickeln](../studio/tasks/STU.md#stu-cbb189ab)
STU-T07–13, T27–31: transaktionale Änderungen, vollständiges Rollback; bestehende World History bleibt kompatibel.

↳ [STU · P1 · STU-03 · STU-P03b · Workspace Registry und gemeinsames Command Routing einführen](../studio/tasks/STU.md#stu-8793b3d9)
STU-T14–15, T19: Workspace-Wechsel ändert keine unbeteiligten Dokumente und erhält Layouts.

↳ [STU · P1 · STU-03 · STU-P03c · Studio Component Library und konsistente Design Tokens auf ImGui aufbauen](../studio/tasks/STU.md#stu-3e298029)
STU-T13–19, T25: konsistente bedienbare Komponenten, keine Mock Controls als Runtime Feature.

↳ [STU · P1 · STU-03 · STU-P03d · Typisierten Property Editor an CORE Reflection und Document Commands anbinden](../studio/tasks/STU.md#stu-4445964b)
STU-T12–13, T29–31: validierte Property erreicht tatsächliches Document/Runtime-Schema, keine freie Autoritätsmutation.

↳ [STU · P1 · STU-03 · STU-P03e · Versionierte persönliche Docking- und Layout-Profile entwickeln](../studio/tasks/STU.md#stu-71acc880)
STU-T17–19: persönliche Layouts bleiben nutzbar und ändern keinen Gameplay-Fingerprint.

↳ [STU · P1 · STU-03 · STU-P03f · DPI-, Font- und Coordinate-Contracts für Studio absichern](../studio/tasks/STU.md#stu-826499dc)
STU-T17–19: lesbarer, korrekt bedienbarer Editor; numerische Scissor-Tests ersetzen kein HiDPI-Hardware-Gate.

↳ [ENG · P1 · STU-03 · STU-P03g · UI Texture Handles und Draw-Packet-Budgets für echte Preview-Ressourcen erweitern](../engine/tasks/STU.md#eng-ed2e9def)
STU-T20–21, T24, T32: gemeinsame UI API ohne Vulkan-Typen in Studio/Game.

↳ [ENG · P1 · STU-03 · STU-P04a · Vulkan UI-Texturen an gemeinsamen RND Upload Scheduler anbinden](../engine/tasks/STU.md#eng-aab411d4)
STU-T21, T24: kein ungeplanter QueueWaitIdle im vereinbarten Warm Path; RND bleibt GPU-Owner.

↳ [ENG · P1 · STU-04 · STU-P04b · Backendneutrale Offscreen Preview Render Targets als RND-Consumer bereitstellen](../engine/tasks/STU.md#eng-04ea9a16)
STU-T20–24, T32: ein echter unabhängiger Preview Target ohne eigenen Vulkan-Renderer.

↳ [STU · P1 · STU-04 · STU-P04c · Cancellable Preview Request Service über AST und CORE aufbauen](../studio/tasks/STU.md#stu-30e0c0f1)
STU-T22–24: UI bleibt bedienbar, stale Results ersetzen nie die gültige Preview.

↳ [STU · P1 · STU-04 · STU-P04d · Preview-Session- und Asset-Revision-Lifetime vereinheitlichen](../studio/tasks/STU.md#stu-1732e40b)
STU-T22–24, T27: richtige Revision, keine verwaisten Handles oder unerwarteten Working-State-Verluste.

↳ [STU · P1 · STU-04 · STU-P04e · Viewport Service mit unabhängiger Camera und gültiger Input-Revision integrieren](../studio/tasks/STU.md#stu-c35f0efd)
STU-T17–18, T22–24: unabhängige Preview mit exakter Input-Zuordnung.

↳ [STU · P1 · STU-04 · STU-P04f · Isolierte Preview Worlds und gemeinsame Simulation-Lifecycle etablieren](../studio/tasks/STU.md#stu-95292489)
STU-T14, T24, T27, T31, T36: echte gemeinsame Runtime in isolierter Preview, kein voll eingebetteter Match vor Freigabe.

↳ [STU · P2 · STU-04 · STU-P04g · Mehrere Viewports und Dirty Rendering als begrenzten Pilot evaluieren](../studio/tasks/STU.md#stu-93f3fe4f)
STU-T24, T36: messbarer Nutzen und budgetierte Viewports; keine Produktivzusage vor Benchmark.

↳ [STU · P1 · STU-05 · STU-P04h · WorldMeshResources auf revisionsbasierte Dirty- und Dependency-Deltas umstellen](../studio/tasks/STU.md#stu-bb7db904)
STU-T22–25: gültige Resource Counts und messbarer Warm-Path ohne redundanten Import.

↳ [STU · P1 · STU-05 · STU-P04i · Content Manager Actions und Asset-Status an AST-Workflow anbinden](../studio/tasks/STU.md#stu-a7ac7e28)
STU-T22–25, T36: Status ist echte Asset-Revision und tatsächliches Job-Ergebnis.

↳ [STU · P1 · STU-06 · STU-P05a · Gemeinsamen World-/Content-Authoring-Workflow als integrierten Slice abnehmen](../studio/tasks/STU.md#stu-927c54c5)
STU-T05, T10–13, T24, T36 und WLD-Gates: ein durchgängiger Workflow; eigentliche WLD-Funktion bleibt im Fachteam.

↳ [STU · P1 · STU-07 · STU-P06a · Character-Archetype-Assembly als gemeinsames Document und Editor Workflow integrieren](../studio/tasks/STU.md#stu-4395fa67)
STU-T26, T31, T36: echtes zusammengesetztes Character-Archetype-Asset; kein zweiter Character Motor.

↳ [STU · P1 · STU-07 · STU-P06b · First-/Third-Person Preview-Perspektiven auf gemeinsamen Rig- und Camera-Vertrag anbinden](../studio/tasks/STU.md#stu-46c2d39c)
STU-T26–27, T36: tatsächlicher Studio-to-Nemisis-Rig-Roundtrip, keine Mock-Pose.

↳ [STU · P1 · STU-07 · STU-P06c · Character Preview auf gemeinsame GPU-Palette und CPU-Referenz integrieren](../studio/tasks/STU.md#stu-3b66a4d5)
STU-T24, T27–28, T36: echter gemeinsamer Skinning Consumer, CPU-Referenz bleibt erhalten.

↳ [STU · P1 · STU-08 · STU-P07a · Wiederverwendbaren typisierten Studio Graph Canvas entwickeln](../studio/tasks/STU.md#stu-c3d984be)
STU-T28–31, T36: UI ist Authoring und Debugging, keine zweite Graph Runtime.

↳ [STU · P1 · STU-08 · STU-P07b · Gemeinsame Timeline- und Track-Editor-Komponenten entwickeln](../studio/tasks/STU.md#stu-890f43f9)
STU-T10, T27–28: echte persistente Timeline über ANM-Schema; kein direkter Source-Clip-Overwrite.

↳ [STU · P1 · STU-09 · STU-P08a · Persistenten parameterbasierten Material-Instance-Editor integrieren](../studio/tasks/STU.md#stu-ecd7e21b)
STU-T29, T36: gültiger persistenter Parameter erreicht tatsächlichen Shader; RND/AST besitzen Fachsystem.

↳ [ENG · P2 · STU-09 · STU-P08b · Shader Authoring Compile-/Reflection-/Last-Known-Good-Vertrag pilotieren](../engine/tasks/STU.md#eng-112c2eae)
STU-T29–30: begrenzter fachlicher Shader-Pilot; universeller Shader Graph erst nach Freigabe.

↳ [STU · P2 · STU-09 · STU-P08c · Begrenzten Material-/Shader-Graph als Research-Consumer authoren](../studio/tasks/STU.md#stu-965926c3)
STU-T29–30: evaluierter Slice ohne produktive Zusage eines universellen Graphs.

↳ [NEM · P1 · STU-09 · STU-P08d · Einen realen Nemisis-Screen über vorhandenen RmlUi-Consumer migrieren](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/STU.md#nem-e9266f5d)
STU-T32: tatsächlicher Game-Screen konsumiert gültige UI-Daten; historische Gallery-Werte kein Produktionsnachweis.

↳ [STU · P2 · STU-09 · STU-P08e · UI Document Preview und typed RML/RCSS Authoring als Game-Consumer entwickeln](../studio/tasks/STU.md#stu-706e3e52)
STU-T32, T36: ein reales UI-Dokument in Studio und Game, getrennte UI Frameworks.

↳ [STU · P1 · STU-10 · STU-P09a · Workspace-unabhängigen Diagnostics Capture und Source-Identität integrieren](../studio/tasks/STU.md#stu-fc29c453)
STU-T25, T36: echte vergleichbare traces mit Source Identity, keine Mock-Metriken.

↳ [STU · P1 · STU-10 · STU-P09b · Gemeinsamen Laboratory Fixture Runner und Trace-Navigation integrieren](../studio/tasks/STU.md#stu-a2d46810)
STU-T31, T35–36: gemeinsame Laboratory Infrastruktur, Fachsimulationen bleiben kanonisch.

↳ [NEM · P0 · STU-11 · STU-P02g · Game Playtest Admission mit Build-/World-/Manifest-Handshake absichern](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/STU.md#nem-9704e6a4)
STU-T04–05, T34–35: Start einer gültigen Datei allein reicht nicht; echte geladene Revision wird belegt.

↳ [STU · P1 · STU-11 · STU-P10a · Versionierte Playtest Sessions und Preview-Snapshot Consumer organisieren](../studio/tasks/STU.md#stu-aea6faca)
STU-T05, T34–36: externer stabiler Playtest vor allgemeinem Embedded PIE.

↳ [NEM · P1 · STU-11 · STU-P09c · Mehrprozess-Playtest mit isolierten Profiles und echten Match-Identitäten bereitstellen](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/STU.md#nem-9e4fa61b)
STU-T34–35: echte Prozessgruppen und gemeinsame Manifest-Identitäten, keine zweite Netzwerkruntime.

↳ [STU · P1 · STU-11 · STU-P10b · Versionierten Project Service und explizite Pfad-/Build-Kontexte entwickeln](../studio/tasks/STU.md#stu-c55645ae)
STU-T04–09, T14, T36: reproduzierbarer isolierter Projektkontext ohne automatische Pin- oder Source-Änderung.

↳ [STU · P1 · STU-11 · STU-P10c · Statisch registrierte Editor Extensions für Projekt- und Fachadapter entwickeln](../studio/tasks/STU.md#stu-38610f2a)
STU-T04–05, T14, T36: Projektadapter modular, bestehende Source- und Consumer-Semantik erhalten.

↳ [STU · P1 · STU-11 · STU-P10d · Agent-freundliche CLI- und Validation-Schnittstellen aus gemeinsamen Services bereitstellen](../studio/tasks/STU.md#stu-7f6e914f)
STU-T04, T07–08, T28–35: identische Validierung in CLI/UI, keine automatische Nexus- oder Git-Schreibaktion.

↳ [STU · P0 · STU-12 · STU-P10e · Gemeinsame Studio Production Acceptance über tatsächliche Workflows durchführen](../studio/tasks/STU.md#stu-6b57d20b)
STU-T01–36: Nachweise für tatsächlich freigegebenen Umfang; optionale Shader Graph/Multi-Viewport/Embedded PIE nicht automatisch Release-Pflicht.

### Kanonische bestehende Aufgaben mit STU-Ergänzungen

↳ [HQ · P0 · Revisionsregister vor Consumer-Test aktualisieren](../INTEGRATION.md#hq-3d61414d)
Studio Main vs. tatsächliche Game/UI-Pins, Schema 4 / 3, ImGui-Pin und sechs erfolgreiche native Schritte plus X11-Abbruch und nicht erreichten Workspace-Test getrennt dokumentieren.

↳ [HQ · P0 · #128-Kandidat gegen Game und Studio validieren](../INTEGRATION.md#hq-d697e9b8)
#128-Kandidat auf exakt gepinntem Game/Editor prüfen; Save Grip und Mesh-Collision-Inspector sind kein tatsächlicher Runtime-Nachweis.

↳ [HQ · P0 · Produktionspin nach Freigabe migrieren](../INTEGRATION.md#hq-b7530974)
Vor Repin STU-T04–05, WLD Schema-4 und vollständige native Consumer-Gates belegen; kein automatischer Pinwechsel.

↳ [NEM · P0 · Reproduzierbaren vollständigen Match-Test erstellen/prüfen](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/BASE.md#nem-7893fa02)
Bestehenden Match-Test als gemeinsamen Studio PlaytestSession-Consumer nutzen: Build-/World-/Manifest-Handshake und isolierte Prozesse/Profiles.

↳ [NEM · P0 · Facility mit zwei echten Clients manuell abnehmen](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/BASE.md#nem-e09692a3)
Zwei echte Clients mit Studio Session-ID, getrennten Logs, tatsächlicher Server Readiness und kontrolliertem Exit/Detach belegen.

↳ [NEM · P1 · Movement-Lab: Mantle, Slide, Rampen und Kamera](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/BASE.md#nem-f70610b7)
Reproduzierbare Input/World/Profile-Fixtures über gemeinsamen Laboratory Runner statt Editor-spezifischem Motor verwenden.

↳ [NEM · P1 · FP26 und Weapon-Sockets im Spiel reviewen](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/BASE.md#nem-c9666f3f)
FP/Rig- und Grip-Profile mit tatsächlicher Studio Preview PoseRevision, Camera/Eye Frame und Nemisis Consumer vergleichen.

↳ [NEM · P1 · HUD & Match-Replikation vergleichen](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/BASE.md#nem-bf5967c0)
RmlUi Gallery ist nicht reguläres HUD; eine reale UI-Action/Settings- und Match-Binding-Regression mit gemeinsamer UI Geometry API belegen.

↳ [NEM · P1 · Nysa-3 Authoring-Roundtrip am Consumer prüfen](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/BASE.md#nem-49af50ae)
Nysa Working Copy über gemeinsame Document Transaction und versionierten Playtest öffnen; kanonische .map und Cook Sources erhalten.

↳ [ENG · P1 · B3 Presentation / Targets: Resize-Lifetime-Gate](../engine/tasks/BASE.md#eng-b7f1b167)
Offscreen Preview Target als RND-Consumer mit Color/Depth/Resize/Frame-slot-Leases und UI Sampling prüfen; keine separaten Vulkan Devices.

↳ [STU · P0 · Native Owner-/HiDPI-Abnahme durchführen](../studio/tasks/BASE.md#stu-01348655)
Physisches Owner-/HiDPI-Gate 960×540 bis 4K, 100/125/150/200%, Fokus, Drag, Dock, Font und tatsächliches Picking; historische native Software-Vulkan-Evidenz getrennt.

↳ [STU · P1 · World: geordnete Multi-Selection mit Gruppen-Undo](../studio/tasks/BASE.md#stu-abaf3bf8)
Geordnete Multi-Selection über gemeinsame EditorTransaction; Mixed Values und compatible property schema, atomarer Undo/Cancel bei ungültiger Teiloperation.

↳ [STU · P1 · Content Browser: Portal Drag/Cancel/Undo abnehmen](../studio/tasks/BASE.md#stu-61ae9cc1)
Portal Drag mit delayed Asset Result, A→B→A, Cancel/Undo und gültiger AssetRevision prüfen; keine veraltete Preview Publication.

↳ [STU · P0 · #128 Grip-Offsets am Kandidaten prüfen](../studio/tasks/BASE.md#stu-d356f998)
Grip Dirty State bei sauberer Map, Close/Open, Catalog Revision und Save Failure prüfen; keine unbemerkte Verwerfung. Tatsächlicher ANM Game-Consumer separat.

↳ [STU · P0 · #128 Mesh-Box-Kollision am Kandidaten prüfen](../studio/tasks/BASE.md#stu-a7d8fd76)
Engine Main Schema 4 vs. gepinnter Game Schema 3 sichtbar prüfen; Preview Inspector allein gilt nicht als KCC-Nachweis.

↳ [STU · P1 · PNG/JPEG, Tiling, Shading und Skybox regressionsprüfen](../studio/tasks/BASE.md#stu-689f6bb0)
Preview-only Shading von persistenter Material Instance trennen; Tiling/Texture/actual shader/Save-Reopen-Consumer prüfen.

↳ [STU · P1 · Launcher, Focus und Workspace-Wechsel regressionsprüfen](../studio/tasks/BASE.md#stu-fbce8b99)
Native CI 04.12.: sechs vorherige Schritte bestanden, Construction x11 not available vor Readiness, Workspace nicht erreicht. Fehler isolieren und alle acht Suites ohne Null-Fallback ausführen.

↳ [ENG · P0 · RND-01 · GPU-Allokation, Speicherbudget und Retirement vereinheitlichen](../engine/tasks/RND.md#eng-7a184f4b)
UI Texture und Offscreen RenderTarget Leases bis tatsächlicher Slot-Fence; Descriptor-/Texture-/VRAM-Budget getrennt erfassen.

↳ [ENG · P0 · RND-02 · Mesh- und Textur-Uploads asynchron batchen](../engine/tasks/RND.md#eng-484037e2)
VulkanUiRenderer::upload als spezifischen UI-Consumer des gemeinsamen Schedulers migrieren: vkQueueWaitIdle im vereinbarten Warm Path eliminieren, cold/warm separat messen.

↳ [ENG · P1 · RND-03 · Persistente Render Scene und GPU Instance Storage einführen](../engine/tasks/RND.md#eng-c4827120)
WorldMeshResources Dirty Delta und Studio extraction auf gemeinsame persistente Render Scene anbinden; vollständigen Refresh als Referenz.

↳ [ENG · P1 · RND-04 · Lineares HDR und gemeinsame PBR-Materialverträge schaffen](../engine/tasks/RND.md#eng-751ff853)
Studio Material Instance nutzt tatsächliche PBR Parameter und Shader Schema, keine unabhängigen Preview-only persistierten Werte.

↳ [ENG · P1 · RND-06 · First-/Third-Person Rendering und Skinning-Presentation optimieren](../engine/tasks/RND.md#eng-f7ba1998)
Studio Character Preview an gemeinsamen GPU Palette/PoseRevision-Consumer anbinden, CPU-Referenz und Capability-Fallback erhalten.

↳ [ENG · P1 · RND-08 · Renderer-Produktionsgates und Hardware-Matrix abnehmen](../engine/tasks/RND.md#eng-a0b24358)
Echte Studio Offscreen Preview/Resize/Descriptor-Lifetime und getrennte CPU-/GPU-Trace als Consumer-Abnahme prüfen.

↳ [STU · P2 · RND-08 · Renderer-Diagnostik und Authoring in bestehende Studio-Views integrieren](../studio/tasks/RND.md#stu-e064ae8e)
Vorhandene RND Authoring-Task nutzt STU Property/Document/Viewport/Diagnostics; tatsächlicher Material-/Lighting-Consumer, keine separate Renderer-UI-Runtime.

↳ [ENG · P0 · AST-02 · AST-P03 · Shared Geometry ohne Material-/Tiling-Kopien](../engine/tasks/AST.md#eng-aff4cbc1)
Studio Surface/Tiling-Varianten und Mesh Resource Keys auf shared geometry/material handles migrieren; tatsächliche Geometry copies messen.

↳ [ENG · P0 · AST-03 · GUID, Revision und atomare Registry-Mounts einführen](../engine/tasks/AST.md#eng-73a3d481)
Asset GUID/ContentRevision plus PreviewSession/RequestId; gleicher Name/ID nach Reimport darf keine alte Preview behalten.

↳ [ENG · P0 · AST-03 · AST-P04 · Typisierten Dependency Resolver und Load Plans entwickeln](../engine/tasks/AST.md#eng-269226ed)
Dependency Inspector zeigt echte Load/Cook Closure und Reverse Dependencies; Rename/Move über AST GUID/Redirector-Vertrag, keine Zweitregistry.

↳ [ENG · P0 · AST-04 · Bestehende Cooker in versionierte Rezepte und Build Graph integrieren](../engine/tasks/AST.md#eng-d5bcdb3e)
Studio/Agent Cook Actions rufen dieselben versionierten Rezepte auf; Source und Generated Outputs separat, keine versteckten Source Writes.

↳ [ENG · P0 · AST-04 · Lokalen Derived Data Cache mit inkrementeller Invalidierung entwickeln](../engine/tasks/AST.md#eng-f0e79a9a)
Thumbnail-/Preview-/Cook-Derived Data nach Asset/Cooker-Revision invalidieren; Job status und actual cache hit/miss anzeigen.

↳ [ENG · P1 · AST-05 · Material-/Shader-Asset-Cook und Surface-Type-Referenzen definieren](../engine/tasks/AST.md#eng-89dd22b8)
Material-/Shader-Cook als gemeinsame Compile-/Reflection- und Last-Known-Good Pipeline; STU zeigt nur fachlich gültige Parameter/Errors.

↳ [ENG · P0 · AST-07 · Typisierte Asset Handles, Revisionen und CPU-Leases entwickeln](../engine/tasks/AST.md#eng-dd651d0b)
Preview- und Document-Leases schützen alte AssetRevision bis Background Job und tatsächliche GPU Completion beendet sind.

↳ [ENG · P1 · AST-07 · Transaktionalen Reimport und Hot Reload mit Revision Swap entwickeln](../engine/tasks/AST.md#eng-b3510e93)
Cancellable Reimport/Preview A→B→A und same GUID/new revision; Kandidat erst nach CPU/GPU-Validation publizieren.

↳ [STU · P1 · AST-09 · Content Import Wizard und transaktionalen Reimport integrieren](../studio/tasks/AST.md#stu-c12af618)
Import Wizard nutzt gemeinsamen Preview Request/CORE Job Scope und typed Document Commit; stale/cancel result nicht veröffentlichen.

↳ [STU · P1 · AST-09 · Asset Inspector, Dependency Viewer und Thumbnail-Cache ausbauen](../studio/tasks/AST.md#stu-7e7de28b)
Vorhandener Asset Inspector/Thumbnail Cache verwendet STU Component Library, echte Job-/Revision-/Dependency-Status und bounded cache; filter/clipper erhalten.

↳ [STU · P1 · PHY-10 · PHY-P10b · Physics Inspector, Collision Authoring und Debug Draw in vorhandene Views integrieren](../studio/tasks/PHY.md#stu-f1c84b48)
Collider-/Constraint-/Query Inspector nutzt gemeinsame Document/Property Commands und tatsächliche PHY Fixture Runner; sichtbare erzeugte Shape statt nur Wunschparameter.

↳ [STU · P1 · MOV-10 · MOV-P10a · Movement Inspector und Character Controller Profile Designer integrieren](../studio/tasks/MOV.md#stu-8dd68d5a)
Character Controller Profile Designer nutzt gemeinsames Character Document und required/exclusive component constraints; echte MOV Motor-/Replay-Parität.

↳ [STU · P1 · MOV-10 · Input Mapping Editor, Deadzone-/Sensitivity-Preview und Context Diagnostics ergänzen](../studio/tasks/MOV.md#stu-9d15007f)
Input Binding Editor nutzt gemeinsame validierte Property Controls und Context/Gesture Ownership; keine parallele Binding-Registry.

↳ [STU · P1 · MOV-10 · MOV-P10b · Movement Laboratory, Replay Timeline und Profile A/B in Diagnostics](../studio/tasks/MOV.md#stu-cbbad4f3)
Movement Laboratory an gemeinsamen Fixture/Trace Runner, actual motor/profile revisions und first divergence; nicht eigene Preview-Simulation.

↳ [STU · P1 · NET-11 · NET-P10b · Network Diagnostics und Command-/Baseline-Timeline in Studio](../studio/tasks/NET.md#stu-7a762ebb)
Network Timeline nutzt Process/World/Match/Frame/Tick/Revision namespaces und kontinuierliche CORE Metrics; keine gemischten Editor/Game-Werte.

↳ [STU · P1 · NET-11 · Historical Gameplay-Pose-/Collision-Overlay im Character/Diagnostics Workspace](../studio/tasks/NET.md#stu-ffeb98e5)
Historical pose/physics inspection über read-only shared trace/timeline; keine autoritativen State-Edits.

↳ [STU · P1 · SRV-11 · SRV-P09c · Server Inspector und Local Host Launcher in Diagnostics integrieren](../studio/tasks/SRV.md#stu-56530bf8)
Local Host Launcher als Studio PlaytestSession mit kontrollierter ProcessGroup, Build/World/Manifest, isolate user profiles/ports und Exit Reason.

↳ [ENG · P1 · ANM-07 · ANM-P07a · GripProfile zu versioniertem Attachment-/Constraint-Asset erweitern](../engine/tasks/ANM.md#eng-7f64a097)
Grip/Attachment Schema über registrierten persistenten Document-Type mit shared Dirty/Save/Undo und source revision authoren.

↳ [NEM · P1 · ANM-07 · ANM-P07b · Nemisis Equipment-Presentation auf gemeinsame Grip-/Socket-Verträge umstellen](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/ANM.md#nem-001124b9)
Echte Nemisis Equipment-Presentation mit gespeichertem Studio-Grip/Rig und shared pose/camera/clip identity abgleichen.

↳ [ENG · P1 · ANM-08 · ANM-P08a · Skinned PoseRevision, Palette Mapping und GPU-Fallback-Consumer härten](../engine/tasks/ANM.md#eng-40870f5e)
Studio Character Preview nutzt gleiche Palette Mapping/PoseRevision, CPU skinGltfMesh als numerische Referenz; verify suspend/resume and vertex update.

↳ [STU · P1 · ANM-10 · ANM-P10a · Character Rig Designer mit semantischen Joints und Constraints erweitern](../studio/tasks/ANM.md#stu-b0b70845)
Rig Designer verwendet gemeinsames Character/Rig Document, typisierte Constraint-Properties und Runtime Preview; keine zweite IK-Lösung.

↳ [STU · P1 · ANM-10 · ANM-P10b · Persistente Pose Library, Clip Timeline und Sync-/Event-Marker authoren](../studio/tasks/ANM.md#stu-068e3554)
Persistente ANM Pose/Clip/Sync-Marker über gemeinsame TimelineCanvas und DocumentTransactions; imported data immutable, working pose transient.

↳ [STU · P1 · ANM-10 · ANM-P10d · Animation Graph, Blend Space und Retarget Preview in bestehenden Views integrieren](../studio/tasks/ANM.md#stu-2dd18a4b)
ANM Graph/Blend Space benutzt gemeinsamen typisierten GraphCanvas; fachliche Compilation/Evaluation bleibt ANM, actual node diagnostics.

↳ [STU · P1 · ANM-10 · ANM-P10e · Gemeinsame Pose-, Skinning- und IK-Diagnostics im Character Workspace](../studio/tasks/ANM.md#stu-8a2346e1)
Pose-/IK-/Skinning-Metriken aus tatsächlicher Preview- und Game-Revision; CPU/GPU-Fallback getrennt messen.

↳ [STU · P1 · ANM-12 · ANM-P10h · Studio-to-Game Rig-/Animation-Authoring-Acceptance durchführen](../studio/tasks/ANM.md#stu-e47c85dd)
Studio-to-Game Rig-/Animation-Owner-Gate mit First-/Third-Person Perspektive, Grip Save/Reopen und actual consumer pose; native CI Startup separat.

↳ [STU · P1 · GPL-10 · GPL-P10a · Character Archetype und Attribute/Effect Inspector integrieren](../studio/tasks/GPL.md#stu-a0a94a52)
Archetype/Attributes/Effects über shared Character Document und CORE PropertySchema; Required/Exclusive Dependencies validieren.

↳ [STU · P1 · GPL-10 · GPL-P10b · Ability Designer mit Conditions, Timing und Action Diagnostics integrieren](../studio/tasks/GPL.md#stu-ca8f764d)
Ability Designer nutzt gemeinsame GraphCanvas UI nur für freigegebene GPL Operations; actual request/condition/commit/reject Event-Trace.

↳ [STU · P1 · GPL-10 · GPL-P10c · Inventory- und Equipment-Kompatibilitäts-Inspector entwickeln](../studio/tasks/GPL.md#stu-470800c5)
Equipment/Inventory-Inspector verwendet typisierte shared property/asset picker und validation; keine freie Runtime Ownership-Mutation.

↳ [STU · P1 · GPL-10 · GPL-P10d · Interaction- und Scenario-Authoring in World/Diagnostics integrieren](../studio/tasks/GPL.md#stu-63211079)
Interaction/Scenario Authoring als WLD typed markers + GPL Definitions; gemeinsame World Document Commands, actual playtest admission.

↳ [STU · P1 · GPL-12 · GPL-P10f · Studio-to-Game-to-Server Gameplay Roundtrip abnehmen](../studio/tasks/GPL.md#stu-500f11ea)
GPL Studio-to-Game-to-Server Gate bleibt kanonisch; gemeinsamer Document/Playtest/Manifest-Vertrag und tatsächliche Consumer-Evidenz in STU-G05/06.

↳ [ENG · P1 · CORE-04 · CORE-P07a · Gemeinsame Handle-, Borrow-, Lease- und Retirement-Konventionen definieren](../engine/tasks/CORE.md#eng-18ba151c)
Generational Preview/Viewport/Texture Handles, leases und retirement mit tatsächlicher CPU/GPU completion; keine Freigabe über Framecounter-Vermutung.

↳ [ENG · P1 · CORE-05 · CORE-P08b · Job Dependencies, Scope, Cancellation und Completion sicher ausführen](../engine/tasks/CORE.md#eng-a02c2206)
Editor Preview/Import/Thumbnail Jobs mit request generation, scope, cancellation und thread-affine GPU publication.

↳ [ENG · P1 · CORE-05 · CORE-P08c · Critical/Background/IO-Lanes und Thread-Affinity trennen](../engine/tasks/CORE.md#eng-b9b59ae3)
Editor IO/import/decode in Background-/IO-Lanes, GPU-affine registration und UI responsive; keine blocking import im Widget.

↳ [ENG · P1 · CORE-07 · CORE-P04d · Runtime Service Registry und Startup-/Shutdown-Dependencies organisieren](../engine/tasks/CORE.md#eng-c076a1cd)
Studio RuntimeService startup/shutdown dependencies nutzen; renderer-affine release, dialog mailbox und running preview jobs kontrolliert beenden.

↳ [ENG · P1 · CORE-08 · CORE-P09a · Stabile Component Schema IDs und Property Reflection Registry entwickeln](../engine/tasks/CORE.md#eng-52df5ff5)
PropertySchema mit field ID, units, range, defaults, read-only, asset kind und validation; Inspect/Author/PreviewEdit/RuntimeCommand unterscheiden.

↳ [ENG · P1 · CORE-08 · CORE-P09b · Versionierte Component Serialization und Schema Migration bereitstellen](../engine/tasks/CORE.md#eng-e473ac1b)
Stabile Component Schema IDs und Migrationsfehler in Editor Document Manager anzeigen; save only valid candidate.

↳ [ENG · P1 · CORE-10 · CORE-P10b · Gemeinsame Trace-/Metrics-API und CPU Critical Path messen](../engine/tasks/CORE.md#eng-1fb8628e)
Workspace-unabhängige bounded Metrics und traces mit Prozess/World/Frame/Tick/Revision/Device, unavailable statt erfundenem 0.

↳ [ENG · P1 · CORE-10 · CORE-P10c · Strukturierte Logs, Error-Kategorien und bounded Sinks entwickeln](../engine/tasks/CORE.md#eng-40169011)
Editor/Playtest Logs nach Session und Fehlerkategorie mit bounded tails/export; keine live log flood in UI.

↳ [STU · P1 · CORE-10 · CORE-P10d · Entity Browser, Query Builder und Component Inspector in Studio integrieren](../studio/tasks/CORE.md#stu-ae3351ba)
Entity Browser/Component Inspector konsumiert shared Studio Property/Document Commands und CORE Reflection, kein Zugriff auf private Storage Pools.

↳ [STU · P1 · CORE-10 · CORE-P10e · Memory Inspector, Job Timeline und System Graph in Diagnostics integrieren](../studio/tasks/CORE.md#stu-5efcc7e3)
Memory/Job/System Graph Diagnostics beobachtet auch inaktive Workspaces, tatsächliche source/time validity erhalten.

↳ [STU · P1 · CORE-10 · CORE-P10f · Config Candidate, Schema Errors und sichere Revisionsvorschau im Studio zeigen](../studio/tasks/CORE.md#stu-4ab9caa9)
Config Candidate als registrierter Document-Type; Last Known Good und typed schema errors, dirty/source conflict sichtbar.

↳ [STU · P1 · CORE-12 · CORE-P10h · Core-/ECS-Inspector und Studio-to-Game-to-Headless-Roundtrip abnehmen](../studio/tasks/CORE.md#stu-e6c1caa3)
CORE Roundtrip als eigener Gate im Studio Acceptance; tatsächliche Runtime-Publikation, kein statischer UI/Formatnachweis als Consumer-Erfolg.

↳ [ENG · P0 · WLD-01 · WLD-P02a · World-Schema- und Consumer-Capabilities explizit verhandeln](../engine/tasks/WLD.md#eng-8a00365f)
World schema capability in Studio Preflight für Main/Pinned Game/Editor explizit anzeigen, unsupported edit blockieren.

↳ [NEM · P0 · WLD-01 · WLD-P02c · World-Schema-4-Consumer-Gate am tatsächlichen Game-/Studio-Pin durchführen](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/WLD.md#nem-743e66c1)
Schema-4 Gate auch als geladene World/GameplayManifest Identity im tatsächlichen Playtest melden, kein stiller Pinwechsel.

↳ [NEM · P0 · WLD-01 · WLD-P02d · Lokalen Playtest als abgestufte World-Validation organisieren](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/WLD.md#nem-5194d91a)
Abgestufte World Validation mit actual Game readiness/loaded revision verbinden; save/existence nicht allein playable.

↳ [NEM · P0 · WLD-02 · WLD-P03c · Persistente Nysa-Record-IDs und Promotion-Referenzen absichern](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/WLD.md#nem-d2ab168c)
Nysa Record identity und byte-preserving no-edit roundtrip beim statischen ProjectMapFormat-Adapter erhalten.

↳ [ENG · P1 · WLD-04 · WLD-P04f · Immutable WorldResource und transaktionale WorldInstance-Instanziierung schneiden](../engine/tasks/WLD.md#eng-c345af49)
Preview World instanziiert immutable WorldResource mit separatem WorldId/Runtime State; stop discards transient edits, no match authority.

↳ [ENG · P1 · WLD-07 · WLD-P07a · World-Instance-Extraction an persistente RND Scene anbinden](../engine/tasks/WLD.md#eng-32dc42eb)
Editor Dirty Object/Dependency Delta an WLD Render Extraction anbinden; keine full scene rebuild bei unveränderter World.

↳ [NEM · P1 · WLD-11 · WLD-P04g · Frontier Yard als modularen Prefab-/Material-Consumer pilotieren](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/WLD.md#nem-5d5a8248)
Frontier Yard als echter Studio World/Content/Prefab/Material Vertical Slice mit gemeinsamen Documents und playtest identity.

↳ [NEM · P1 · WLD-11 · WLD-P06f · Nysa als komplexen World-Cell-/Terrain-/Render-Pilot migrieren](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/WLD.md#nem-10b73d3e)
Nysa als komplexer Working-Copy-Pilot, source protection, actual collision/terrain/cells; tatsächlicher Game-Consumer statt nur UI.

↳ [STU · P1 · WLD-10 · WLD-P04h · World Outliner, Layers und Prefab-Overrides im bestehenden World Workspace integrieren](../studio/tasks/WLD.md#stu-b48bda7c)
World Outliner/Hierarchy/Layers/Prefab Overrides nutzen gemeinsame Document Commands, stable Object IDs und selection.

↳ [STU · P1 · WLD-10 · WLD-P05d · Beschleunigtes World Picking und Surface Placement integrieren](../studio/tasks/WLD.md#stu-f1692402)
Beschleunigtes Picking muss dieselbe tatsächlich gezeigte Camera/ViewportRevision und exakten Referenzhit verwenden, DPI/resize testen.

↳ [STU · P0 · WLD-10 · WLD-P03d · Byte-bounded Editor History, sichere Source Revision und Recovery ergänzen](../studio/tasks/WLD.md#stu-1b36d65b)
Kanonischer Save-/History-/Recovery-Owner; byte budget, external SourceRevision und SaveConflict auch für Grip/weitere Document Types als gemeinsamer Service.

↳ [STU · P1 · WLD-10 · WLD-P04i · Construction-, Workplane- und Prefab-Tools in World Studio erweitern](../studio/tasks/WLD.md#stu-1489773a)
Room/Wall/Workplane-Tools in gemeinsame Gesture/Transaction UI einbinden; Preview ohne Source Mutation, atomic grouped undo und real collider roundtrip.

↳ [STU · P1 · WLD-10 · WLD-P06g · World Cell-, Cook- und Residency-Inspector in Diagnostics integrieren](../studio/tasks/WLD.md#stu-2e7c0d73)
Cell/Cook/Residency Status in gemeinsamer Diagnostics Capture mit WorldRevision/actual result; kein Mock Fortschritt.

↳ [STU · P1 · WLD-10 · WLD-P08f · Terrain- und Foliage-Authoring als kleine validierte Slices integrieren](../studio/tasks/WLD.md#stu-7146148c)
Terrain/Foliage Editing über gemeinsame DocumentTransactions und echte WLD/PHY/RND validation; große History payload budgetieren.

↳ [STU · P1 · WLD-10 · WLD-P08g · Environment-, Light- und Surface-Regions in bestehende World-Inspector-Panels integrieren](../studio/tasks/WLD.md#stu-72c532ca)
Environment/Light/Surface authoring nutzt gemeinsame Property schema und persistente Profile, getrennt von Preview-only Shading.

↳ [STU · P0 · WLD-10 · WLD-P10a · Abgestufte World Validation und Preview Snapshot Playtest bereitstellen](../studio/tasks/WLD.md#stu-1bc03887)
Preview Snapshot als validierte immutable Playtest Revision mit Build/Manifest handshake, kein normales Source Save nötig und kein versteckter overwrite.

↳ [STU · P0 · WLD-12 · WLD-P10c · World Studio-to-Game-to-Server Roundtrip und Owner-Abnahme durchführen](../studio/tasks/WLD.md#stu-f389b34c)
WLD World Roundtrip: Native Construction aktuell Startup x11 not available; sechs vorherige Schritte bestanden, Workspace nicht erreicht. Kein Construction-Algorithmusfehler belegt.

↳ [STU · P1 · AUD-11 · AUD-P10a · Sound Browser und Waveform Preview in bestehenden Content-Bereich integrieren](../studio/tasks/AUD.md#stu-402cb1ef)
Sound Browser/Waveform Preview verwendet cancellable revision-aware Preview Service und tatsächliche AUD/AST assets, keine zweite Audio Runtime.

↳ [STU · P1 · AUD-11 · AUD-P10b · Sound Event Designer und Surface-/Action-Mapping authoren](../studio/tasks/AUD.md#stu-0c25fcd6)
Sound Event/Surface/Action Authoring über gemeinsamen Document/Property/Graph UI-Vertrag und tatsächliche AUD evaluation; imported samples immutable.

↳ [STU · P1 · AUD-11 · AUD-P10c · Mixer-, Attenuation- und Voice-Inspector in Studio integrieren](../studio/tasks/AUD.md#stu-9861331c)
Mixer Inspector verwendet shared typed property controls, actual bus gain/meter/voice diagnostics und AUD block publication.

↳ [STU · P1 · AUD-11 · AUD-P10d · Acoustic Region-, Emitter- und Room-Authoring in World Workspace integrieren](../studio/tasks/AUD.md#stu-b3a7c3d8)
Acoustic Regions/Emitters/Rooms über gemeinsame World Documents, Preview World und echte AUD/PHY/WLD contracts authoren.

↳ [STU · P1 · AUD-11 · AUD-P10e · Audio Diagnostics in bestehende Trace-/Memory-Ansichten einbinden](../studio/tasks/AUD.md#stu-cabfb3db)
Audio metrics (device/voice/queue/DSP/underrun) an kontinuierliche source-namespaced Trace/Diagnostics UI; queue accepted ≠ hörbar.

↳ [STU · P0 · AUD-12 · AUD-P10g · Audio Studio-to-Game-Roundtrip und native Owner-Abnahme durchführen](../studio/tasks/AUD.md#stu-9c036666)
AUD Studio-to-Game Roundtrip als kanonisches Domain-Gate; shared Documents/Playtest und separate physische Hör-/Owner-Evidenz im STU-G06/G08.

### 🔗 Quellen und Keywords · STU

Fachanalyse 06.12.2026 · Engine `b1d639714f68d0d472e1cf8e9c56786522a390ef` · Game `2abcee7e51987c221c7bb60c9b6f2874d54ce116` · beide Game/UI-Pins `4957f2de14a10a8a49c74bc18d77e3904e5375bf`. Dokumentation 07.12.2026.

[`tools/world_editor/CMakeLists.txt`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/CMakeLists.txt) · [`tools/world_editor/app/EditorApplication.cpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/app/EditorApplication.cpp) · [`tools/world_editor/document/EditorSession.hpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/document/EditorSession.hpp) · [`tools/world_editor/document/WorldFile.cpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/document/WorldFile.cpp) · [`tools/world_editor/ui/studio/StudioUi.cpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/ui/studio/StudioUi.cpp) · [`tools/world_editor/ui/studio/StudioDrawData.cpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/ui/studio/StudioDrawData.cpp) · [`tools/world_editor/ui/studio/ImGui.cmake`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/ui/studio/ImGui.cmake) · [`tools/world_editor/workspaces/StudioWorkspace.hpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/workspaces/StudioWorkspace.hpp) · [`tools/studio/Run-StudioValidation.py`](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/tools/studio/Run-StudioValidation.py) · [`docs/NOVACORE_STUDIO_LAUNCHER.md`](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/docs/NOVACORE_STUDIO_LAUNCHER.md) · [`docs/ui/UI_ROADMAP.md`](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/docs/ui/UI_ROADMAP.md) · [Native CI](https://github.com/YoungJibbit95/Nemisis/actions/runs/47352905858/job/145109749214)

Keywords: STU, Studio, Editor, Document, Transactions, ImGui, Preview, RmlUi, Runtime Roundtrip, Native QA.
