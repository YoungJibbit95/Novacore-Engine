# NovaCore Studio · Studio und Authoring

[Gemeinsame Integration](../../README.md) · [NovaCore Engine](../../engine/README.md) · [Nemisis](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/README.md) · [NovaCore Studio](../README.md)

38 Aufgaben · [Reihenfolge](../../ORDER.md) · [NovaCore Engine](../../engine/tasks/STU.md) · [Nemisis](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/STU.md)

| Aufgabe | Nexus | Stufe | Direkte Voraussetzungen |
| --- | --- | ---: | ---: |
| [STU-00 · STU-P01a · Studio Baseline und echte Editor-Workloads erfassen](#stu-0e6eb00f) | P0 · Offen | 4 | 2 |
| [STU-00 · STU-P01b · SDL-/X11-Startup-Abbruch des nativen Construction-Gates diagnostizieren](#stu-a1b082a7) | P0 · Offen | 5 | 2 |
| [STU-00 · STU-P01c · Studio Capability- und Revisions-Preflight vor Authoring ergänzen](#stu-1d0b022a) | P0 · Offen | 5 | 2 |
| [STU-01 · STU-P02a · Projektweiten Dirty State für Map, Grip und weitere Dokumente absichern](#stu-5174cdbe) | P0 · Offen | 2 | 1 |
| [STU-01 · STU-P02b · Native Dialog Requests und Cancellation an Document-Lifetime binden](#stu-14473a58) | P0 · Offen | 3 | 1 |
| [STU-01 · STU-P02c · Expliziten Stop-/Detach- und Exit-Vertrag für externe Playtests entwickeln](#stu-805d50cc) | P0 · Offen | 4 | 2 |
| [STU-01 · STU-P03a · Input Queue Overflow und Gesture Recovery sicher behandeln](#stu-7ed621df) | P0 · Offen | 2 | 1 |
| [STU-02 · STU-P02d · EditorApplication in Lifecycle und spezialisierte Services extrahieren](#stu-eacf4150) | P1 · Offen | 8 | 4 |
| [STU-02 · STU-P02e · Gemeinsamen EditorDocumentManager und stabile Document-Identitäten bereitstellen](#stu-dc5f94ce) | P1 · Offen | 11 | 4 |
| [STU-02 · STU-P02f · Typisierte Editor Commands und generische Transaktionen entwickeln](#stu-cbb189ab) | P1 · Offen | 12 | 3 |
| [STU-03 · STU-P03b · Workspace Registry und gemeinsames Command Routing einführen](#stu-8793b3d9) | P1 · Offen | 12 | 2 |
| [STU-03 · STU-P03c · Studio Component Library und konsistente Design Tokens auf ImGui aufbauen](#stu-3e298029) | P1 · Offen | 13 | 2 |
| [STU-03 · STU-P03d · Typisierten Property Editor an CORE Reflection und Document Commands anbinden](#stu-4445964b) | P1 · Offen | 14 | 3 |
| [STU-03 · STU-P03e · Versionierte persönliche Docking- und Layout-Profile entwickeln](#stu-71acc880) | P1 · Offen | 13 | 1 |
| [STU-03 · STU-P03f · DPI-, Font- und Coordinate-Contracts für Studio absichern](#stu-826499dc) | P1 · Offen | 14 | 3 |
| [STU-04 · STU-P04c · Cancellable Preview Request Service über AST und CORE aufbauen](#stu-30e0c0f1) | P1 · Offen | 13 | 7 |
| [STU-04 · STU-P04d · Preview-Session- und Asset-Revision-Lifetime vereinheitlichen](#stu-1732e40b) | P1 · Offen | 14 | 4 |
| [STU-04 · STU-P04e · Viewport Service mit unabhängiger Camera und gültiger Input-Revision integrieren](#stu-c35f0efd) | P1 · Offen | 35 | 4 |
| [STU-04 · STU-P04f · Isolierte Preview Worlds und gemeinsame Simulation-Lifecycle etablieren](#stu-95292489) | P1 · Offen | 36 | 5 |
| [STU-04 · STU-P04g · Mehrere Viewports und Dirty Rendering als begrenzten Pilot evaluieren](#stu-93f3fe4f) | P2 · Offen | 37 | 3 |
| [STU-05 · STU-P04h · WorldMeshResources auf revisionsbasierte Dirty- und Dependency-Deltas umstellen](#stu-bb7db904) | P1 · Offen | 35 | 5 |
| [STU-05 · STU-P04i · Content Manager Actions und Asset-Status an AST-Workflow anbinden](#stu-a7ac7e28) | P1 · Offen | 16 | 6 |
| [STU-06 · STU-P05a · Gemeinsamen World-/Content-Authoring-Workflow als integrierten Slice abnehmen](#stu-927c54c5) | P1 · Offen | 42 | 10 |
| [STU-07 · STU-P06a · Character-Archetype-Assembly als gemeinsames Document und Editor Workflow integrieren](#stu-4395fa67) | P1 · Offen | 37 | 7 |
| [STU-07 · STU-P06b · First-/Third-Person Preview-Perspektiven auf gemeinsamen Rig- und Camera-Vertrag anbinden](#stu-46c2d39c) | P1 · Offen | 38 | 8 |
| [STU-07 · STU-P06c · Character Preview auf gemeinsame GPU-Palette und CPU-Referenz integrieren](#stu-3b66a4d5) | P1 · Offen | 25 | 5 |
| [STU-08 · STU-P07a · Wiederverwendbaren typisierten Studio Graph Canvas entwickeln](#stu-c3d984be) | P1 · Offen | 15 | 4 |
| [STU-08 · STU-P07b · Gemeinsame Timeline- und Track-Editor-Komponenten entwickeln](#stu-890f43f9) | P1 · Offen | 14 | 2 |
| [STU-09 · STU-P08a · Persistenten parameterbasierten Material-Instance-Editor integrieren](#stu-ecd7e21b) | P1 · Offen | 15 | 6 |
| [STU-09 · STU-P08c · Begrenzten Material-/Shader-Graph als Research-Consumer authoren](#stu-965926c3) | P2 · Offen | 16 | 3 |
| [STU-09 · STU-P08e · UI Document Preview und typed RML/RCSS Authoring als Game-Consumer entwickeln](#stu-706e3e52) | P2 · Offen | 36 | 3 |
| [STU-10 · STU-P09a · Workspace-unabhängigen Diagnostics Capture und Source-Identität integrieren](#stu-fc29c453) | P1 · Offen | 13 | 5 |
| [STU-10 · STU-P09b · Gemeinsamen Laboratory Fixture Runner und Trace-Navigation integrieren](#stu-a2d46810) | P1 · Offen | 37 | 8 |
| [STU-11 · STU-P10a · Versionierte Playtest Sessions und Preview-Snapshot Consumer organisieren](#stu-aea6faca) | P1 · Offen | 20 | 4 |
| [STU-11 · STU-P10b · Versionierten Project Service und explizite Pfad-/Build-Kontexte entwickeln](#stu-c55645ae) | P1 · Offen | 12 | 4 |
| [STU-11 · STU-P10c · Statisch registrierte Editor Extensions für Projekt- und Fachadapter entwickeln](#stu-38610f2a) | P1 · Offen | 13 | 4 |
| [STU-11 · STU-P10d · Agent-freundliche CLI- und Validation-Schnittstellen aus gemeinsamen Services bereitstellen](#stu-7f6e914f) | P1 · Offen | 21 | 4 |
| [STU-12 · STU-P10e · Gemeinsame Studio Production Acceptance über tatsächliche Workflows durchführen](#stu-6b57d20b) | P0 · Offen | 43 | 17 |

<a name="stu-0e6eb00f"></a>

## STU · P0 | STU-00 · STU-P01a · Studio Baseline und echte Editor-Workloads erfassen

**Offen** · Priorität `high` · Stufe 4 · [03 · NovaCore Studio · Development-Liste](../reference/Entwicklung.md)

**Voraussetzungen**  [HQ · Revisionsregister vor Consumer-Test aktualisieren](../../INTEGRATION.md#hq-3d61414d) · [ENG · WLD-P01a · World-Verträge und Map-Inventar als reproduzierbare Baseline erfassen](../../engine/tasks/WLD.md#eng-5f82c907)

**Direkte Folgeaufgaben**  [STU · STU-P01b · SDL-/X11-Startup-Abbruch des nativen Construction-Gates diagnostizieren](#stu-a1b082a7)

**Bestand / Quellcode:** EditorApplication.cpp (379 Zeilen), fünf aktive Workspaces; Sample Bay 17 Objekte und Projektkatalog 171 Records. Keine neue Desktop- oder Hardware-Abnahme.

**Technische Umsetzung:**

- [ ] Exakte Engine-/Game-/UI-Pins, ImGui-Pin, Build, Device, Map- und Asset-Hashes erfassen <!-- 0d924225-268a-55a5-abd7-472a5133ff02 -->
- [ ] CPU UI Build/Conversion, Resource Refresh, Import, Pose/Vertex Update und GPU Pass getrennt instrumentieren <!-- 77060763-7d93-5b07-a940-f61f76712a7e -->
- [ ] Kaltstart und Warm Path in Sample Bay, Frontier Yard, Nysa und Character Preview messen <!-- 8b2aa416-f926-5180-b6c5-aacc3ba1d0b7 -->
- [ ] Native-/Headless-/Software-Vulkan-/physische Geräte-/Owner-Nachweise separat auflisten <!-- 66f3db31-7db7-5546-9382-c9768ab54861 -->
- [ ] Reproduzierbare Fixtures und maschinenlesbaren Baseline-Report archivieren <!-- 470b8b45-eaec-5e4f-9a99-3a6bb7c6b510 -->

**Abnahme:** STU-T01–05, T25, T36: belegte Baseline inklusive fehlender Messungen; keine Gallery-Zahlen als Studio-Benchmark.

**Abhängigkeiten:** HQ · P0 · Revisionsregister vor Consumer-Test aktualisieren · ENG · P0 · WLD-00 · WLD-P01a · World-Verträge und Map-Inventar als reproduzierbare Baseline erfassen

**Quellen (Audit-Stand):** [`tools/world_editor/app/EditorApplication.cpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/app/EditorApplication.cpp) · [`tools/studio/Run-StudioValidation.py`](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/tools/studio/Run-StudioValidation.py) · [`docs/ui/UI_ROADMAP.md`](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/docs/ui/UI_ROADMAP.md)

**Status:** geplant; keine neue Implementierung oder Abnahme. Fachanalyse 06.12.2026 · Engine `b1d639714f68d0d472e1cf8e9c56786522a390ef` · Game `2abcee7e51987c221c7bb60c9b6f2874d54ce116` · beide Game/UI-Pins `4957f2de14a10a8a49c74bc18d77e3904e5375bf`. Dokumentation 07.12.2026. Vor Umsetzung erneut abgleichen.

`0e6eb00f-0cb3-56dc-8aef-654396b61000` · `Novacore Studio` · `studio` · `STU-00` · `aaa-plan`
<!-- Nexus 1a83aad5-7e74-58ea-a766-295a63308c50 | 2026-12-07T09:36:04.950Z | 2026-12-07T09:36:04.950Z -->

<a name="stu-a1b082a7"></a>

## STU · P0 | STU-00 · STU-P01b · SDL-/X11-Startup-Abbruch des nativen Construction-Gates diagnostizieren

**Offen** · Priorität `high` · Stufe 5 · [03 · NovaCore Studio · Development-Liste](../reference/Entwicklung.md)

**Voraussetzungen**  [STU · STU-P01a · Studio Baseline und echte Editor-Workloads erfassen](#stu-0e6eb00f) · [HQ · Revisionsregister vor Consumer-Test aktualisieren](../../INTEGRATION.md#hq-3d61414d)

**Direkte Folgeaufgaben**  [STU · Launcher, Focus und Workspace-Wechsel regressionsprüfen](BASE.md#stu-fbce8b99) · [STU · WLD-P10c · World Studio-to-Game-to-Server Roundtrip und Owner-Abnahme durchführen](WLD.md#stu-f389b34c) · [STU · STU-P10e · Gemeinsame Studio Production Acceptance über tatsächliche Workflows durchführen](#stu-6b57d20b)

**Bestand / Quellcode:** CI 04.12.2026 Job 145109749214: sechs Schritte erfolgreich beendet, Construction meldet x11 not available vor Readiness; Workspace-Suite nicht erreicht. Ursache der X11-Nichtverfügbarkeit offen.

**Technische Umsetzung:**

- [ ] Fehler am exakten gepinnten Build mit Original-Runner, Xvfb und lavapipe reproduzieren <!-- 8c63ca20-c59a-5144-945a-a05897d55531 -->
- [ ] Pro Suite DISPLAY/Xauthority, Xvfb-PID/Exit, SDL Video Driver und Vulkan ICD/Device/Validation protokollieren <!-- e3336f52-afb1-5734-9d29-639a3b22fba0 -->
- [ ] Startup-Phasen Window, Renderer, Font, Catalog und Readiness mit separatem Timeout diagnostizieren <!-- e78217c6-e593-53ca-b735-76c818e7cdb6 -->
- [ ] Nur belegte Ursache korrigieren; kein Null-Renderer und keine abgesenkte Frame-/UI-/Geometry-Prüfung <!-- 7ab921dc-57cb-5193-bf52-943ec09df7be -->
- [ ] Alle acht nativen Schritte einschließlich Construction und Workspace ausführen, Report/Logs/Failure-Artefakt sichern <!-- 4249bdd4-3110-51f2-a5e1-13e809088857 -->

**Abnahme:** STU-T01–03: reproduzierbarer grüner vollständiger Native-Lauf; kein Beweis eines Wall-/Room-Algorithmusfehlers aus dem bisherigen Abbruch.

**Abhängigkeiten:** STU · P0 · STU-00 · STU-P01a · Studio Baseline und echte Editor-Workloads erfassen · HQ · P0 · Revisionsregister vor Consumer-Test aktualisieren

**Quellen (Audit-Stand):** [`tools/world_editor/app/EditorApplication.cpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/app/EditorApplication.cpp) · [`tools/world_editor/platform/EditorPlatform.cpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/platform/EditorPlatform.cpp) · [`tools/studio/Run-StudioValidation.py`](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/tools/studio/Run-StudioValidation.py) · [`tests/world/studio_wall_construction.py`](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/tests/world/studio_wall_construction.py) · [`tests/world/studio_workspace_roundtrip.py`](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/tests/world/studio_workspace_roundtrip.py)

**Status:** geplant; keine neue Implementierung oder Abnahme. Fachanalyse 06.12.2026 · Engine `b1d639714f68d0d472e1cf8e9c56786522a390ef` · Game `2abcee7e51987c221c7bb60c9b6f2874d54ce116` · beide Game/UI-Pins `4957f2de14a10a8a49c74bc18d77e3904e5375bf`. Dokumentation 07.12.2026. Vor Umsetzung erneut abgleichen.

[Native CI · 04.12.2026](https://github.com/YoungJibbit95/Nemisis/actions/runs/47352905858/job/145109749214) · [Diagnose-Artefakt](https://github.com/YoungJibbit95/Nemisis/actions/runs/47352905858/artifacts/15850853756) (Log geprüft, Artefaktinhalt nicht separat ausgewertet).

`a1b082a7-359d-55ee-9eb5-c01c651ca46c` · `Novacore Studio` · `studio` · `STU-00` · `aaa-plan`
<!-- Nexus 134393c5-300e-570a-afb9-aa326059538a | 2026-12-07T09:36:04.950Z | 2026-12-07T09:36:04.950Z -->

<a name="stu-1d0b022a"></a>

## STU · P0 | STU-00 · STU-P01c · Studio Capability- und Revisions-Preflight vor Authoring ergänzen

**Offen** · Priorität `high` · Stufe 5 · [03 · NovaCore Studio · Development-Liste](../reference/Entwicklung.md)

**Voraussetzungen**  [HQ · Revisionsregister vor Consumer-Test aktualisieren](../../INTEGRATION.md#hq-3d61414d) · [ENG · WLD-P02a · World-Schema- und Consumer-Capabilities explizit verhandeln](../../engine/tasks/WLD.md#eng-8a00365f)

**Direkte Folgeaufgaben**  [STU · STU-P10b · Versionierten Project Service und explizite Pfad-/Build-Kontexte entwickeln](#stu-c55645ae)

**Bestand / Quellcode:** Beide Game-Pins 4957f2d; Engine Main b1d6397. StudioPanels/EditorSession auf Main mit Schema-4 Mesh-Collision, gepinnter Consumer noch Schema 3. StudioDrawData bytegleich; Character-Probe Main prüft zusätzlich indexedDraws.

**Technische Umsetzung:**

- [ ] Bestehende Launcher-/WLD-Schema-Gates statt separatem Pin-Wechsel nutzen <!-- e6fe0d6d-57d7-567a-88fb-04ad73859a54 -->
- [ ] Editor-/Engine-/Game-/Cooker-Build Identity und unterstützte Schema-/Workspace-Features abfragen <!-- 51a63e10-e928-5b64-93e7-7075da496865 -->
- [ ] Read-only/kompatible Arbeitskopie oder explizite Migration für nicht unterstützte Feature-Kombination anbieten <!-- 8cefeee5-ee05-584a-ba8e-6cd23c2bd456 -->
- [ ] Schema-4 Save/Reopen und echte Collision im Game-Pin-Consumer mit #128-Gates verknüpfen <!-- b91bb6c2-de65-511c-8350-ae6d1984cd5f -->
- [ ] Im Studio Supported/Enabled/Validated unterscheiden, Revision und fehlenden Nachweis anzeigen <!-- 26618690-9cea-52bc-9c43-463fd1f884dd -->

**Abnahme:** STU-T04–05: inkompatibler Consumer sichtbar abgelehnt; kein automatischer Repin.

**Abhängigkeiten:** HQ · P0 · Revisionsregister vor Consumer-Test aktualisieren · ENG · P0 · WLD-01 · WLD-P02a · World-Schema- und Consumer-Capabilities explizit verhandeln

**Quellen (Audit-Stand):** [`tools/world_editor/main.cpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/main.cpp) · [`tools/world_editor/ui/studio/StudioPanels.cpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/ui/studio/StudioPanels.cpp) · [`tools/world_editor/document/EditorSession.cpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/document/EditorSession.cpp) · [`tools/Launch-WorldEditor.ps1`](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/tools/Launch-WorldEditor.ps1) · [`cmake/novacore-ui-revision.txt`](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/cmake/novacore-ui-revision.txt)

**Status:** geplant; keine neue Implementierung oder Abnahme. Fachanalyse 06.12.2026 · Engine `b1d639714f68d0d472e1cf8e9c56786522a390ef` · Game `2abcee7e51987c221c7bb60c9b6f2874d54ce116` · beide Game/UI-Pins `4957f2de14a10a8a49c74bc18d77e3904e5375bf`. Dokumentation 07.12.2026. Vor Umsetzung erneut abgleichen.

`1d0b022a-8d69-5d7c-8616-1398c11bfecd` · `Novacore Studio` · `studio` · `STU-00` · `aaa-plan`
<!-- Nexus 5fabf802-e8ea-510e-ad30-cc7b2b55f1ba | 2026-12-07T09:36:04.950Z | 2026-12-07T09:36:04.950Z -->

<a name="stu-5174cdbe"></a>

## STU · P0 | STU-01 · STU-P02a · Projektweiten Dirty State für Map, Grip und weitere Dokumente absichern

**Offen** · Priorität `high` · Stufe 2 · [03 · NovaCore Studio · Development-Liste](../reference/Entwicklung.md)

**Voraussetzungen**  [HQ · Revisionsregister vor Consumer-Test aktualisieren](../../INTEGRATION.md#hq-3d61414d)

**Direkte Folgeaufgaben**  [STU · STU-P02b · Native Dialog Requests und Cancellation an Document-Lifetime binden](#stu-14473a58) · [STU · STU-P02d · EditorApplication in Lifecycle und spezialisierte Services extrahieren](#stu-eacf4150) · [STU · STU-P02e · Gemeinsamen EditorDocumentManager und stabile Document-Identitäten bereitstellen](#stu-dc5f94ce)

**Bestand / Quellcode:** NativeServices::mayClose prüft editor.dirty; CharacterGripInspector hält eigenen dirty_ State. CharacterGrip::discover setzt bei neuer Katalogrevision dirty_ zurück. Datenverlust-Risiko, nicht interaktiv reproduziert.

**Technische Umsetzung:**

- [ ] Alle bearbeitbaren Dokumente inklusive Grip-Profile mit Save-/Discard-/Cancel-Provider registrieren <!-- d562337c-3ccb-5761-8c3e-62efb2f43f70 -->
- [ ] Close, Open, Project-/Catalog-Change und Profile-Selection gegen alle betroffenen Dirty Documents prüfen <!-- 73a05674-47da-57a0-baaa-1a3087f72082 -->
- [ ] Bei Save-Fehler oder Cancel keine Session freigeben; Working Pose bewusst als transient markieren <!-- 18aa7eaf-cc42-5e5e-b028-683659bba884 -->
- [ ] Map clean plus Grip dirty, mehrere dirty Docs und Katalogwechsel mit Fehler-Injection testen <!-- 3380397f-e5b2-58a4-9935-90253e09b636 -->
- [ ] Dialog und Status zeigen die konkret betroffene Datei; kein Auto-Overwrite oder stiller Discard <!-- 2cbb7c2b-5c5c-526d-b708-6142c765cea1 -->

**Abnahme:** STU-T06, T08–09, T26–27: Dirty Grip bleibt erhalten bis bestätigtem Save/Discard; Source-Konflikt über WLD-10.

**Abhängigkeiten:** HQ · P0 · Revisionsregister vor Consumer-Test aktualisieren

**Quellen (Audit-Stand):** [`tools/world_editor/platform/EditorPlatform.cpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/platform/EditorPlatform.cpp) · [`tools/world_editor/workspaces/character/CharacterGrip.cpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/workspaces/character/CharacterGrip.cpp) · [`tools/world_editor/workspaces/character/CharacterGripInspector.cpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/workspaces/character/CharacterGripInspector.cpp) · [`tools/world_editor/document/WorldFile.cpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/document/WorldFile.cpp)

**Status:** geplant; keine neue Implementierung oder Abnahme. Fachanalyse 06.12.2026 · Engine `b1d639714f68d0d472e1cf8e9c56786522a390ef` · Game `2abcee7e51987c221c7bb60c9b6f2874d54ce116` · beide Game/UI-Pins `4957f2de14a10a8a49c74bc18d77e3904e5375bf`. Dokumentation 07.12.2026. Vor Umsetzung erneut abgleichen.

`5174cdbe-ba7d-52b9-9b27-94f76d2b7eca` · `Novacore Studio` · `studio` · `STU-01` · `aaa-plan`
<!-- Nexus ff0f048e-fedc-56cb-b1b9-dc0dbaccc95e | 2026-12-07T09:36:04.950Z | 2026-12-07T09:36:04.950Z -->

<a name="stu-14473a58"></a>

## STU · P0 | STU-01 · STU-P02b · Native Dialog Requests und Cancellation an Document-Lifetime binden

**Offen** · Priorität `high` · Stufe 3 · [03 · NovaCore Studio · Development-Liste](../reference/Entwicklung.md)

**Voraussetzungen**  [STU · STU-P02a · Projektweiten Dirty State für Map, Grip und weitere Dokumente absichern](#stu-5174cdbe)

**Direkte Folgeaufgaben**  [STU · STU-P10b · Versionierten Project Service und explizite Pfad-/Build-Kontexte entwickeln](#stu-c55645ae)

**Bestand / Quellcode:** EditorPlatform.cpp besitzt globalen DialogMailbox mit Mutex; asynchroner SDL-Callback kann nach einer Session-Änderung zurückkehren. Derzeit ein Editor-Fenster und einzelne Dialog-Ownership.

**Technische Umsetzung:**

- [ ] Request-ID, DocumentId, expectedRevision und Window-Ownership für Open/SaveAs erfassen <!-- 8ae46202-37de-5e2c-99d9-4e660b1d329f -->
- [ ] Callback kopiert nur Result; keine unmittelbare Document-Mutation auf fremdem Thread <!-- 878f916c-ae5c-5998-86d9-c2ecd83777bd -->
- [ ] Stale Result, Cancel und verspäteten Callback nach Close/Projectwechsel sicher ablehnen <!-- 3bbe7b07-9252-5634-a025-41d1f06d7779 -->
- [ ] Dirty-Entscheidung und Source-Conflict-Check vor Commit durchführen, Pfade explizit normalisieren <!-- 29ec6a43-67f9-5dd7-9401-81d1bad841e1 -->
- [ ] Fokusrestore, mehrere Dialogversuche, leere Pfade und Shutdown mit ausstehendem Dialog testen <!-- 9767fdf0-85e1-53e2-9d8e-01b6c0fb15ab -->

**Abnahme:** STU-T06–09, T15: nur aktuelle autorisierte Dialogantwort ändert Dokument oder Zielpfad.

**Abhängigkeiten:** STU · P0 · STU-01 · STU-P02a · Projektweiten Dirty State für Map, Grip und weitere Dokumente absichern

**Quellen (Audit-Stand):** [`tools/world_editor/platform/EditorPlatform.cpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/platform/EditorPlatform.cpp) · [`tools/world_editor/document/EditorSession.hpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/document/EditorSession.hpp) · [`tools/world_editor/document/WorldFile.cpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/document/WorldFile.cpp)

**Status:** geplant; keine neue Implementierung oder Abnahme. Fachanalyse 06.12.2026 · Engine `b1d639714f68d0d472e1cf8e9c56786522a390ef` · Game `2abcee7e51987c221c7bb60c9b6f2874d54ce116` · beide Game/UI-Pins `4957f2de14a10a8a49c74bc18d77e3904e5375bf`. Dokumentation 07.12.2026. Vor Umsetzung erneut abgleichen.

`14473a58-c2d6-5fb9-8285-6813f913fd35` · `Novacore Studio` · `studio` · `STU-01` · `aaa-plan`
<!-- Nexus f736bd2b-9660-5485-a886-c28f64c721f8 | 2026-12-07T09:36:04.950Z | 2026-12-07T09:36:04.950Z -->

<a name="stu-805d50cc"></a>

## STU · P0 | STU-01 · STU-P02c · Expliziten Stop-/Detach- und Exit-Vertrag für externe Playtests entwickeln

**Offen** · Priorität `high` · Stufe 4 · [03 · NovaCore Studio · Development-Liste](../reference/Entwicklung.md)

**Voraussetzungen**  [HQ · Revisionsregister vor Consumer-Test aktualisieren](../../INTEGRATION.md#hq-3d61414d) · [ENG · CORE-P04c · Threadsicheren Application Stop und exception-safe Lifecycle sicherstellen](../../engine/tasks/CORE.md#eng-0f5666b1)

**Direkte Folgeaufgaben**  [STU · STU-P02d · EditorApplication in Lifecycle und spezialisierte Services extrahieren](#stu-eacf4150) · [STU · STU-P10a · Versionierte Playtest Sessions und Preview-Snapshot Consumer organisieren](#stu-aea6faca) · [NEM · STU-P09c · Mehrprozess-Playtest mit isolierten Profiles und echten Match-Identitäten bereitstellen](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/STU.md#nem-9e4fa61b)

**Bestand / Quellcode:** NativeServices::~NativeServices zerstört SDL_Process-Objekt; das beendet den Prozess nicht zwingend. Poll liest stderr und Exit Code; keine bestätigte Orphan-Reproduktion.

**Technische Umsetzung:**

- [ ] PlaytestSessionId und Prozessownership getrennt vom SDL-Objekt modellieren <!-- ec828959-f7d9-53f9-8463-ca64695dfac1 -->
- [ ] Close-Policy Stop/Detach/Confirm einschließlich Startfehler, Exit und laufender Prozesse definieren <!-- d0c4a984-3be7-51e1-bc99-65f303755088 -->
- [ ] Graceful Shutdown, begrenztes Warten und explizite Eskalation für eigene gestartete Prozesse implementieren <!-- 475c35fd-37ae-585e-a27e-f9f44942fa50 -->
- [ ] Bounded stdout/stderr, Exit Reason und vollständigen Session-Report erfassen <!-- a102dfb2-72cb-5342-ac1b-dad1ca1125b8 -->
- [ ] Crash, Cancel, Editor Close, Detach, doppelte Startanforderung und Aufräumen eigener Prozessgruppen testen <!-- d7ab3145-4237-5aa8-961c-eb583d7778f5 -->

**Abnahme:** STU-T34: nachvollziehbarer Prozesszustand, kein unbeabsichtigter orphaned Prozess; bewusstes Detach bleibt erlaubt.

**Abhängigkeiten:** HQ · P0 · Revisionsregister vor Consumer-Test aktualisieren · ENG · P0 · CORE-07 · CORE-P04c · Threadsicheren Application Stop und exception-safe Lifecycle sicherstellen

**Quellen (Audit-Stand):** [`tools/world_editor/platform/EditorPlatform.cpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/platform/EditorPlatform.cpp) · [`tools/world_editor/project/PlaytestLaunch.cpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/project/PlaytestLaunch.cpp)

**Status:** geplant; keine neue Implementierung oder Abnahme. Fachanalyse 06.12.2026 · Engine `b1d639714f68d0d472e1cf8e9c56786522a390ef` · Game `2abcee7e51987c221c7bb60c9b6f2874d54ce116` · beide Game/UI-Pins `4957f2de14a10a8a49c74bc18d77e3904e5375bf`. Dokumentation 07.12.2026. Vor Umsetzung erneut abgleichen.

[SDL_DestroyProcess](https://wiki.libsdl.org/SDL3/SDL_DestroyProcess): Destroy des Prozessobjekts beendet den Child nicht automatisch.

`805d50cc-52c8-5fbc-afb2-6d4b0ed02663` · `Novacore Studio` · `studio` · `STU-01` · `aaa-plan`
<!-- Nexus b5f167a3-9ca0-5e84-9a54-f91d37445560 | 2026-12-07T09:36:04.950Z | 2026-12-07T09:36:04.950Z -->

<a name="stu-7ed621df"></a>

## STU · P0 | STU-01 · STU-P03a · Input Queue Overflow und Gesture Recovery sicher behandeln

**Offen** · Priorität `high` · Stufe 2 · [03 · NovaCore Studio · Development-Liste](../reference/Entwicklung.md)

**Voraussetzungen**  [HQ · Revisionsregister vor Consumer-Test aktualisieren](../../INTEGRATION.md#hq-3d61414d)

**Direkte Folgeaufgaben**  [STU · STU-P02d · EditorApplication in Lifecycle und spezialisierte Services extrahieren](#stu-eacf4150) · [STU · STU-P03b · Workspace Registry und gemeinsames Command Routing einführen](#stu-8793b3d9)

**Bestand / Quellcode:** StudioEventQueue: 2048 Events, Motion-Coalescing, kopierter Text, drain false bei Overflow; UI-Build bricht ab. InputRouting und bestehende Focus-Schutzmechanismen bleiben Referenz.

**Technische Umsetzung:**

- [ ] Überlauf, Event-Kategorie und verlorene Eingaben als Diagnose erfassen <!-- 1c804292-9229-5435-915b-711e3345ac09 -->
- [ ] Aktive Drag-/Camera-/Text-Gesture kontrolliert abbrechen und relative Mouse Capture lösen <!-- 09c2fecd-3cd4-5636-967a-81178d409c59 -->
- [ ] Veraltete Events verwerfen, reale held keys/buttons synchronisieren, Release-/Text-Semantik absichern <!-- 603bb3eb-8198-56c9-a984-c1b4d4ecdf6a -->
- [ ] Erst nach frischem gültigem Gesture Begin wieder editieren; Engine-Queue niemals filtern <!-- 9bfa9526-060a-52a9-a486-5a61ec40134a -->
- [ ] 2048er-Grenze, Fokusverlust, Textinput, Popup, Button-Up, gehaltene Tasten und Workspace-Wechsel regressionsprüfen <!-- 56f91ded-f51e-5be2-b243-6ae3e15944d7 -->

**Abnahme:** STU-T14–16: keine ungewollte Mutation, kein stuck capture, geeigneter Recovery statt Session-Abbruch.

**Abhängigkeiten:** HQ · P0 · Revisionsregister vor Consumer-Test aktualisieren

**Quellen (Audit-Stand):** [`tools/world_editor/platform/StudioEventQueue.cpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/platform/StudioEventQueue.cpp) · [`tools/world_editor/input/InputRouting.cpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/input/InputRouting.cpp) · [`tools/world_editor/ui/studio/StudioUi.cpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/ui/studio/StudioUi.cpp) · [`tools/world_editor/app/EditorApplication.cpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/app/EditorApplication.cpp)

**Status:** geplant; keine neue Implementierung oder Abnahme. Fachanalyse 06.12.2026 · Engine `b1d639714f68d0d472e1cf8e9c56786522a390ef` · Game `2abcee7e51987c221c7bb60c9b6f2874d54ce116` · beide Game/UI-Pins `4957f2de14a10a8a49c74bc18d77e3904e5375bf`. Dokumentation 07.12.2026. Vor Umsetzung erneut abgleichen.

`7ed621df-1816-5e50-b4fc-e0c48ee0207e` · `Novacore Studio` · `studio` · `STU-01` · `aaa-plan`
<!-- Nexus c1c1b306-92a6-5d4d-8efc-495534418df6 | 2026-12-07T09:36:04.950Z | 2026-12-07T09:36:04.950Z -->

<a name="stu-eacf4150"></a>

## STU · P1 | STU-02 · STU-P02d · EditorApplication in Lifecycle und spezialisierte Services extrahieren

**Offen** · Priorität `mid` · Stufe 8 · [03 · NovaCore Studio · Development-Liste](../reference/Entwicklung.md)

**Voraussetzungen**  [STU · STU-P02a · Projektweiten Dirty State für Map, Grip und weitere Dokumente absichern](#stu-5174cdbe) · [STU · STU-P02c · Expliziten Stop-/Detach- und Exit-Vertrag für externe Playtests entwickeln](#stu-805d50cc) · [STU · STU-P03a · Input Queue Overflow und Gesture Recovery sicher behandeln](#stu-7ed621df) · [ENG · CORE-P04d · Runtime Service Registry und Startup-/Shutdown-Dependencies organisieren](../../engine/tasks/CORE.md#eng-c076a1cd)

**Direkte Folgeaufgaben**  [STU · STU-P02e · Gemeinsamen EditorDocumentManager und stabile Document-Identitäten bereitstellen](#stu-dc5f94ce) · [STU · STU-P04c · Cancellable Preview Request Service über AST und CORE aufbauen](#stu-30e0c0f1) · [STU · STU-P09a · Workspace-unabhängigen Diagnostics Capture und Source-Identität integrieren](#stu-fc29c453)

**Bestand / Quellcode:** run() orchestriert Platform Poll, File Dialogs, UI, Gestures, Resources, Preview, Rendering und Probe-Protokolle in einem Loop. EditorSession ist bereits SDL-/Renderer-unabhängig.

**Technische Umsetzung:**

- [ ] Ist-Phasen und Thread-/Lifetime-Ownership erfassen, vorhandenes Executable/CLI erhalten <!-- e8767aa9-a7c4-55d0-9a4a-bbe0db3a56a0 -->
- [ ] Document, Project, Command, Viewport, Preview, Playtest und Diagnostics Services mit kleinen Interfaces schneiden <!-- d6aeee60-bf9f-5098-bc35-5ecd2431f73d -->
- [ ] CORE Service Registry, Cancellation und Shutdown-Reihenfolge verwenden; GPU-Owner bleibt Renderer <!-- f008f21d-957c-56f0-bf88-c3d66650983e -->
- [ ] Readiness/Probe Protocol aus Hot Path isolieren und bestehende Tests unverändert weiterführen <!-- 7bb51d00-034f-571a-9b0b-ad0b48b2352e -->
- [ ] World und Character als reale Consumer schrittweise migrieren, jeden Slice separat validieren <!-- 296c7f29-2c23-5a8c-bac6-db4a330e4b98 -->

**Abnahme:** STU-T14, T24, T34, T36: kleiner koordinierender Loop ohne konkurrierenden Engine Core.

**Abhängigkeiten:** STU · P0 · STU-01 · STU-P02a · Projektweiten Dirty State für Map, Grip und weitere Dokumente absichern · STU · P0 · STU-01 · STU-P02c · Expliziten Stop-/Detach- und Exit-Vertrag für externe Playtests entwickeln · STU · P0 · STU-01 · STU-P03a · Input Queue Overflow und Gesture Recovery sicher behandeln · ENG · P1 · CORE-07 · CORE-P04d · Runtime Service Registry und Startup-/Shutdown-Dependencies organisieren

**Quellen (Audit-Stand):** [`tools/world_editor/app/EditorApplication.cpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/app/EditorApplication.cpp) · [`tools/world_editor/document/EditorSession.hpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/document/EditorSession.hpp) · [`tools/world_editor/ui/studio/StudioUi.hpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/ui/studio/StudioUi.hpp)

**Status:** geplant; keine neue Implementierung oder Abnahme. Fachanalyse 06.12.2026 · Engine `b1d639714f68d0d472e1cf8e9c56786522a390ef` · Game `2abcee7e51987c221c7bb60c9b6f2874d54ce116` · beide Game/UI-Pins `4957f2de14a10a8a49c74bc18d77e3904e5375bf`. Dokumentation 07.12.2026. Vor Umsetzung erneut abgleichen.

`eacf4150-d2a7-5e23-9d33-b9e81f698d64` · `Novacore Studio` · `studio` · `STU-02` · `aaa-plan`
<!-- Nexus f08db08e-1a43-542d-8dd9-a71d33ca8db9 | 2026-12-07T09:36:04.950Z | 2026-12-07T09:36:04.950Z -->

<a name="stu-dc5f94ce"></a>

## STU · P1 | STU-02 · STU-P02e · Gemeinsamen EditorDocumentManager und stabile Document-Identitäten bereitstellen

**Offen** · Priorität `mid` · Stufe 11 · [03 · NovaCore Studio · Development-Liste](../reference/Entwicklung.md)

**Voraussetzungen**  [STU · STU-P02d · EditorApplication in Lifecycle und spezialisierte Services extrahieren](#stu-eacf4150) · [STU · STU-P02a · Projektweiten Dirty State für Map, Grip und weitere Dokumente absichern](#stu-5174cdbe) · [ENG · CORE-P09a · Stabile Component Schema IDs und Property Reflection Registry entwickeln](../../engine/tasks/CORE.md#eng-52df5ff5) · [ENG · CORE-P09b · Versionierte Component Serialization und Schema Migration bereitstellen](../../engine/tasks/CORE.md#eng-e473ac1b)

**Direkte Folgeaufgaben**  [STU · STU-P02f · Typisierte Editor Commands und generische Transaktionen entwickeln](#stu-cbb189ab) · [STU · STU-P03b · Workspace Registry und gemeinsames Command Routing einführen](#stu-8793b3d9) · [STU · STU-P04d · Preview-Session- und Asset-Revision-Lifetime vereinheitlichen](#stu-1732e40b) · [STU · STU-P04f · Isolierte Preview Worlds und gemeinsame Simulation-Lifecycle etablieren](#stu-95292489) · [STU · STU-P10a · Versionierte Playtest Sessions und Preview-Snapshot Consumer organisieren](#stu-aea6faca) · [STU · STU-P10b · Versionierten Project Service und explizite Pfad-/Build-Kontexte entwickeln](#stu-c55645ae)

**Bestand / Quellcode:** EditorSession bündelt WorldDocument, Paths, Selection, History, Revision, Tool- und Gesture-State. Grip, Working Pose, Shading besitzen andere State-Verträge.

**Technische Umsetzung:**

- [ ] DocumentId, DocumentTypeId, AssetGuid, source/working/saved revision und Validierungsstatus definieren <!-- 39739c0b-6faf-5c7d-8b2d-29b503de5410 -->
- [ ] World als ersten Adapter registrieren; Grip/Character-Profile als zweiten persistenten Typ anbinden <!-- 63b431f8-0ebd-5051-b55c-21e4f32bcb1d -->
- [ ] Workspace View State, Document Working Data und temporäre Preview State getrennt verwalten <!-- 177f16e7-4d04-5d04-9a32-8ef07ecfd832 -->
- [ ] Gleiche DocumentId bei mehreren Views, Isolation zwischen Documents und explizite Close/Save Provider gewährleisten <!-- e5805745-2120-5d15-b7d7-b764cb8d076b -->
- [ ] Save/Open/Undo und Projektwechsel mit zwei Dokumenttypen und stabilen IDs prüfen <!-- 49d6faa6-0130-5dcc-8587-6021c109ffa4 -->

**Abnahme:** STU-T06, T10, T14, T26–27: gemeinsames Dokument, mehrere Views, keine unabhängigen widersprüchlichen Kopien.

**Abhängigkeiten:** STU · P1 · STU-02 · STU-P02d · EditorApplication in Lifecycle und spezialisierte Services extrahieren · STU · P0 · STU-01 · STU-P02a · Projektweiten Dirty State für Map, Grip und weitere Dokumente absichern · ENG · P1 · CORE-08 · CORE-P09a · Stabile Component Schema IDs und Property Reflection Registry entwickeln · ENG · P1 · CORE-08 · CORE-P09b · Versionierte Component Serialization und Schema Migration bereitstellen

**Quellen (Audit-Stand):** [`tools/world_editor/document/EditorSession.hpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/document/EditorSession.hpp) · [`tools/world_editor/document/WorldFile.cpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/document/WorldFile.cpp) · [`tools/world_editor/workspaces/character/CharacterPreview.hpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/workspaces/character/CharacterPreview.hpp) · [`tools/world_editor/workspaces/character/CharacterGrip.cpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/workspaces/character/CharacterGrip.cpp)

**Status:** geplant; keine neue Implementierung oder Abnahme. Fachanalyse 06.12.2026 · Engine `b1d639714f68d0d472e1cf8e9c56786522a390ef` · Game `2abcee7e51987c221c7bb60c9b6f2874d54ce116` · beide Game/UI-Pins `4957f2de14a10a8a49c74bc18d77e3904e5375bf`. Dokumentation 07.12.2026. Vor Umsetzung erneut abgleichen.

`dc5f94ce-e16f-5b2e-8d07-d2e75119d58c` · `Novacore Studio` · `studio` · `STU-02` · `aaa-plan`
<!-- Nexus eea871ba-9a19-5163-bbb6-af1a71f959e4 | 2026-12-07T09:36:04.950Z | 2026-12-07T09:36:04.950Z -->

<a name="stu-cbb189ab"></a>

## STU · P1 | STU-02 · STU-P02f · Typisierte Editor Commands und generische Transaktionen entwickeln

**Offen** · Priorität `mid` · Stufe 12 · [03 · NovaCore Studio · Development-Liste](../reference/Entwicklung.md)

**Voraussetzungen**  [STU · STU-P02e · Gemeinsamen EditorDocumentManager und stabile Document-Identitäten bereitstellen](#stu-dc5f94ce) · [STU · WLD-P03d · Byte-bounded Editor History, sichere Source Revision und Recovery ergänzen](WLD.md#stu-1b36d65b) · [STU · World: geordnete Multi-Selection mit Gruppen-Undo](BASE.md#stu-abaf3bf8)

**Direkte Folgeaufgaben**  [STU · STU-P03c · Studio Component Library und konsistente Design Tokens auf ImGui aufbauen](#stu-3e298029) · [STU · STU-P04h · WorldMeshResources auf revisionsbasierte Dirty- und Dependency-Deltas umstellen](#stu-bb7db904) · [STU · STU-P05a · Gemeinsamen World-/Content-Authoring-Workflow als integrierten Slice abnehmen](#stu-927c54c5) · [STU · STU-P07a · Wiederverwendbaren typisierten Studio Graph Canvas entwickeln](#stu-c3d984be) · [STU · STU-P07b · Gemeinsame Timeline- und Track-Editor-Komponenten entwickeln](#stu-890f43f9)

**Bestand / Quellcode:** World Edit enthält ObjectDelta, Selection, Schema und Revision, HistoryLimit 128. executeDocumentCommand zentralisiert einen Teil der Aktionen; andere Widgets ändern eigenen State. WLD-10 Safe Save/History bleibt kanonisch.

**Technische Umsetzung:**

- [ ] CommandId, DocumentId, expectedRevision, Payload, TransactionGroup und Fehlervertrag definieren <!-- 98a55115-e6d5-57dd-ad05-8a08e94f795f -->
- [ ] Begin/Preview/Validate/Commit/Cancel von Slider, Gizmo, Graph und Timeline auf gemeinsame API führen <!-- 8a141b1b-5516-5e5b-bd3e-6d4bdffa6f01 -->
- [ ] Bestehende World Object Deltas, IDs, Undo/Redo und Gruppen-Append als Referenzadapter erhalten <!-- 512df666-e5cf-56da-bac1-3cb4a10c5303 -->
- [ ] WLD-10 Bytebudget/Conflict/Recovery über gemeinsamen SaveCoordinator nutzen, keine zweite History-Datenbank <!-- a303503d-ee37-5d89-9008-a2398ca05183 -->
- [ ] Fehler-Injection, invalid revisions, Multi-Object Commit, Cancel und exakt ein Undo pro Gesture testen <!-- 520d4cbd-c11c-5715-a40e-bc5136e9c07c -->

**Abnahme:** STU-T07–13, T27–31: transaktionale Änderungen, vollständiges Rollback; bestehende World History bleibt kompatibel.

**Abhängigkeiten:** STU · P1 · STU-02 · STU-P02e · Gemeinsamen EditorDocumentManager und stabile Document-Identitäten bereitstellen · STU · P0 · WLD-10 · WLD-P03d · Byte-bounded Editor History, sichere Source Revision und Recovery ergänzen · STU · P1 · World: geordnete Multi-Selection mit Gruppen-Undo

**Quellen (Audit-Stand):** [`tools/world_editor/document/EditorSession.cpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/document/EditorSession.cpp) · [`tools/world_editor/input/EditorCommands.cpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/input/EditorCommands.cpp) · [`tools/world_editor/document/TransformEdit.cpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/document/TransformEdit.cpp) · [`tools/world_editor/ui/studio/StudioNumericField.cpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/ui/studio/StudioNumericField.cpp)

**Status:** geplant; keine neue Implementierung oder Abnahme. Fachanalyse 06.12.2026 · Engine `b1d639714f68d0d472e1cf8e9c56786522a390ef` · Game `2abcee7e51987c221c7bb60c9b6f2874d54ce116` · beide Game/UI-Pins `4957f2de14a10a8a49c74bc18d77e3904e5375bf`. Dokumentation 07.12.2026. Vor Umsetzung erneut abgleichen.

`cbb189ab-e6c3-5d59-ad9a-ff70fe86265d` · `Novacore Studio` · `studio` · `STU-02` · `aaa-plan`
<!-- Nexus 55c02c86-6257-5b9f-a888-e846fdca9744 | 2026-12-07T09:36:04.950Z | 2026-12-07T09:36:04.950Z -->

<a name="stu-8793b3d9"></a>

## STU · P1 | STU-03 · STU-P03b · Workspace Registry und gemeinsames Command Routing einführen

**Offen** · Priorität `mid` · Stufe 12 · [03 · NovaCore Studio · Development-Liste](../reference/Entwicklung.md)

**Voraussetzungen**  [STU · STU-P02e · Gemeinsamen EditorDocumentManager und stabile Document-Identitäten bereitstellen](#stu-dc5f94ce) · [STU · STU-P03a · Input Queue Overflow und Gesture Recovery sicher behandeln](#stu-7ed621df)

**Direkte Folgeaufgaben**  [STU · STU-P03c · Studio Component Library und konsistente Design Tokens auf ImGui aufbauen](#stu-3e298029) · [STU · STU-P03e · Versionierte persönliche Docking- und Layout-Profile entwickeln](#stu-71acc880) · [STU · STU-P10c · Statisch registrierte Editor Extensions für Projekt- und Fachadapter entwickeln](#stu-38610f2a)

**Bestand / Quellcode:** StudioWorkspace.hpp enum mit fünf unterstützten Workspaces und sechs geplanten Labels. StudioUi::build schaltet die aktiven Panels und Preview-Dienste per Branch.

**Technische Umsetzung:**

- [ ] Stable WorkspaceId, Document-Type-Kompatibilität, Panel Descriptors und Aktivierungs-/Suspend-Hooks definieren <!-- d5f95b34-81f1-5e47-8abc-e2bb0e238ccc -->
- [ ] Fünf vorhandene Views mit ihren IDs, CLI keys und Dockspaces erhalten <!-- 7a723811-9c47-5a6c-8f38-38f5eedf3a64 -->
- [ ] Command Context und Enabled-/Blocked-Reason zentral verfügbar machen; World Save nicht in fremde View leaken <!-- 9026808e-9698-5910-a373-763c416437f9 -->
- [ ] Geplante Panels als nicht verfügbar markieren, weitere Tabs nur nach Owner-/Scope-Entscheidung <!-- eea1e0c4-0a37-55ed-9c62-65b740d29df2 -->
- [ ] Wechsel mit aktiver Gesture, Dirty Doc, Preview Job und laufendem Playtest prüfen <!-- ac0d5236-a68d-58e7-aca0-ad65ee180e44 -->

**Abnahme:** STU-T14–15, T19: Workspace-Wechsel ändert keine unbeteiligten Dokumente und erhält Layouts.

**Abhängigkeiten:** STU · P1 · STU-02 · STU-P02e · Gemeinsamen EditorDocumentManager und stabile Document-Identitäten bereitstellen · STU · P0 · STU-01 · STU-P03a · Input Queue Overflow und Gesture Recovery sicher behandeln

**Quellen (Audit-Stand):** [`tools/world_editor/workspaces/StudioWorkspace.hpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/workspaces/StudioWorkspace.hpp) · [`tools/world_editor/workspaces/WorkspaceTabs.cpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/workspaces/WorkspaceTabs.cpp) · [`tools/world_editor/ui/studio/StudioUi.cpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/ui/studio/StudioUi.cpp) · [`tools/world_editor/ui/studio/StudioDockLayout.cpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/ui/studio/StudioDockLayout.cpp)

**Status:** geplant; keine neue Implementierung oder Abnahme. Fachanalyse 06.12.2026 · Engine `b1d639714f68d0d472e1cf8e9c56786522a390ef` · Game `2abcee7e51987c221c7bb60c9b6f2874d54ce116` · beide Game/UI-Pins `4957f2de14a10a8a49c74bc18d77e3904e5375bf`. Dokumentation 07.12.2026. Vor Umsetzung erneut abgleichen.

`8793b3d9-4aff-52ed-bb64-b93f8523df48` · `Novacore Studio` · `studio` · `STU-03` · `aaa-plan`
<!-- Nexus 89f46423-871b-5268-a8a2-76d5a7ae9533 | 2026-12-07T09:36:04.950Z | 2026-12-07T09:36:04.950Z -->

<a name="stu-3e298029"></a>

## STU · P1 | STU-03 · STU-P03c · Studio Component Library und konsistente Design Tokens auf ImGui aufbauen

**Offen** · Priorität `mid` · Stufe 13 · [03 · NovaCore Studio · Development-Liste](../reference/Entwicklung.md)

**Voraussetzungen**  [STU · STU-P03b · Workspace Registry und gemeinsames Command Routing einführen](#stu-8793b3d9) · [STU · STU-P02f · Typisierte Editor Commands und generische Transaktionen entwickeln](#stu-cbb189ab)

**Direkte Folgeaufgaben**  [STU · STU-P03d · Typisierten Property Editor an CORE Reflection und Document Commands anbinden](#stu-4445964b) · [STU · STU-P03f · DPI-, Font- und Coordinate-Contracts für Studio absichern](#stu-826499dc) · [STU · STU-P04i · Content Manager Actions und Asset-Status an AST-Workflow anbinden](#stu-a7ac7e28) · [STU · STU-P07a · Wiederverwendbaren typisierten Studio Graph Canvas entwickeln](#stu-c3d984be) · [STU · STU-P07b · Gemeinsame Timeline- und Track-Editor-Komponenten entwickeln](#stu-890f43f9)

**Bestand / Quellcode:** ImGui 1.91.9b-docking (4806a1924ff6181180bf5e4b8b79ab4394118875), StudioTheme: 16 px Font, Padding/Spacing und violetter Accent. Kein vollständiges Design System.

**Technische Umsetzung:**

- [ ] Vorhandene Theme-Farben, Typografie, Spacing, Panel-/Toolbar-Hierarchie und Interaction States inventarisieren <!-- ac2e1df4-b498-5946-bf8b-88878c5ddda4 -->
- [ ] Wiederverwendbare StudioPanel, PropertyRow, AssetPicker, SearchableTree, virtualized list, Empty/Error und Progress Controls erstellen <!-- 0b5b10b9-1550-5665-9419-c653b961cabd -->
- [ ] Native Focus, Keyboard Navigation, Disabled Reason, Tooltip, Units und klare Statusdarstellung standardisieren <!-- 34e41b9a-8268-5ee0-b3a0-db94c600f9ba -->
- [ ] Existierende World/Content/Character Panels schrittweise migrieren und Probe IDs erhalten <!-- 0ca29260-8b8d-5403-a57e-fd86fdd7d76c -->
- [ ] Component Gallery mit echten Preview-/Validation-Zuständen und Owner-Designreview erstellen <!-- 7083157e-bb9b-5602-af71-24cd5df02bc8 -->

**Abnahme:** STU-T13–19, T25: konsistente bedienbare Komponenten, keine Mock Controls als Runtime Feature.

**Abhängigkeiten:** STU · P1 · STU-03 · STU-P03b · Workspace Registry und gemeinsames Command Routing einführen · STU · P1 · STU-02 · STU-P02f · Typisierte Editor Commands und generische Transaktionen entwickeln

**Quellen (Audit-Stand):** [`tools/world_editor/ui/studio/StudioTheme.cpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/ui/studio/StudioTheme.cpp) · [`tools/world_editor/ui/studio/StudioNumericField.cpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/ui/studio/StudioNumericField.cpp) · [`tools/world_editor/ui/studio/StudioPanels.cpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/ui/studio/StudioPanels.cpp) · [`tools/world_editor/ui/studio/StudioAssetBrowser.cpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/ui/studio/StudioAssetBrowser.cpp)

**Status:** geplant; keine neue Implementierung oder Abnahme. Fachanalyse 06.12.2026 · Engine `b1d639714f68d0d472e1cf8e9c56786522a390ef` · Game `2abcee7e51987c221c7bb60c9b6f2874d54ce116` · beide Game/UI-Pins `4957f2de14a10a8a49c74bc18d77e3904e5375bf`. Dokumentation 07.12.2026. Vor Umsetzung erneut abgleichen.

`3e298029-9c1f-55b7-98f9-b74ac28c24e6` · `Novacore Studio` · `studio` · `STU-03` · `aaa-plan`
<!-- Nexus 5f567303-6b2c-54f9-9343-1d6b013ca9e0 | 2026-12-07T09:36:04.950Z | 2026-12-07T09:36:04.950Z -->

<a name="stu-4445964b"></a>

## STU · P1 | STU-03 · STU-P03d · Typisierten Property Editor an CORE Reflection und Document Commands anbinden

**Offen** · Priorität `mid` · Stufe 14 · [03 · NovaCore Studio · Development-Liste](../reference/Entwicklung.md)

**Voraussetzungen**  [STU · STU-P03c · Studio Component Library und konsistente Design Tokens auf ImGui aufbauen](#stu-3e298029) · [ENG · CORE-P09a · Stabile Component Schema IDs und Property Reflection Registry entwickeln](../../engine/tasks/CORE.md#eng-52df5ff5) · [ENG · CORE-P09b · Versionierte Component Serialization und Schema Migration bereitstellen](../../engine/tasks/CORE.md#eng-e473ac1b)

**Direkte Folgeaufgaben**  [STU · MOV-P10a · Movement Inspector und Character Controller Profile Designer integrieren](MOV.md#stu-8dd68d5a) · [STU · CORE-P10d · Entity Browser, Query Builder und Component Inspector in Studio integrieren](CORE.md#stu-ae3351ba) · [STU · STU-P05a · Gemeinsamen World-/Content-Authoring-Workflow als integrierten Slice abnehmen](#stu-927c54c5) · [STU · STU-P06a · Character-Archetype-Assembly als gemeinsames Document und Editor Workflow integrieren](#stu-4395fa67) · [STU · STU-P07a · Wiederverwendbaren typisierten Studio Graph Canvas entwickeln](#stu-c3d984be) · [STU · STU-P08a · Persistenten parameterbasierten Material-Instance-Editor integrieren](#stu-ecd7e21b) · [STU · STU-P08e · UI Document Preview und typed RML/RCSS Authoring als Game-Consumer entwickeln](#stu-706e3e52)

**Bestand / Quellcode:** parseStudioNumber akzeptiert endliche vollständige Zahlen bis 63 Zeichen; World Inspector arbeitet typabhängig direkt mit EditorSession. CORE Schema Registry und Component Inspector sind vorhandene Planungen.

**Technische Umsetzung:**

- [ ] PropertySchema (stable field ID, type, unit, range, default, read-only, asset kind) aus CORE konsumieren <!-- 16b3497b-5ae9-524a-9557-5ac8a8315a87 -->
- [ ] Draft, Commit, Reset, Mixed Value und Error für numerische/vector/enum/asset Properties implementieren <!-- e8713ef5-c17f-5d80-b298-d04dc65b1b19 -->
- [ ] Multi-Selection nur auf kompatiblen Fields und atomarer Command Transaction erlauben <!-- 9514eb5f-4352-5e10-a8a2-d2a9e7be5e02 -->
- [ ] Inspect/Author/PreviewEdit/RuntimeCommand als getrennte Zugriffsmodi anzeigen <!-- d5b6de32-5a5f-5e40-be62-07c5322ec51c -->
- [ ] Invalid numeric, stale schema, unsupported field, Cancel und Save/Reopen mit echten Components testen <!-- 6c9ca298-5da3-5fda-bb0d-f311f6217b49 -->

**Abnahme:** STU-T12–13, T29–31: validierte Property erreicht tatsächliches Document/Runtime-Schema, keine freie Autoritätsmutation.

**Abhängigkeiten:** STU · P1 · STU-03 · STU-P03c · Studio Component Library und konsistente Design Tokens auf ImGui aufbauen · ENG · P1 · CORE-08 · CORE-P09a · Stabile Component Schema IDs und Property Reflection Registry entwickeln · ENG · P1 · CORE-08 · CORE-P09b · Versionierte Component Serialization und Schema Migration bereitstellen

**Quellen (Audit-Stand):** [`tools/world_editor/ui/studio/StudioNumericField.cpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/ui/studio/StudioNumericField.cpp) · [`tools/world_editor/ui/studio/StudioPanels.cpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/ui/studio/StudioPanels.cpp) · [`tools/world_editor/document/EditorSession.cpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/document/EditorSession.cpp)

**Status:** geplant; keine neue Implementierung oder Abnahme. Fachanalyse 06.12.2026 · Engine `b1d639714f68d0d472e1cf8e9c56786522a390ef` · Game `2abcee7e51987c221c7bb60c9b6f2874d54ce116` · beide Game/UI-Pins `4957f2de14a10a8a49c74bc18d77e3904e5375bf`. Dokumentation 07.12.2026. Vor Umsetzung erneut abgleichen.

`4445964b-e70a-535d-9736-9ff112d23610` · `Novacore Studio` · `studio` · `STU-03` · `aaa-plan`
<!-- Nexus 9021604f-d325-5040-bda5-e0617103803b | 2026-12-07T09:36:04.950Z | 2026-12-07T09:36:04.950Z -->

<a name="stu-71acc880"></a>

## STU · P1 | STU-03 · STU-P03e · Versionierte persönliche Docking- und Layout-Profile entwickeln

**Offen** · Priorität `mid` · Stufe 13 · [03 · NovaCore Studio · Development-Liste](../reference/Entwicklung.md)

**Voraussetzungen**  [STU · STU-P03b · Workspace Registry und gemeinsames Command Routing einführen](#stu-8793b3d9)

**Direkte Folgeaufgaben**  [STU · STU-P03f · DPI-, Font- und Coordinate-Contracts für Studio absichern](#stu-826499dc)

**Bestand / Quellcode:** Separate Dockspace IDs und KeepAlive, explizite .ini; Default World links 20%, rechts 28% der Restfläche, unten 24%; Animation unten 36%. Internes DockBuilder API ist weitgehend isoliert.

**Technische Umsetzung:**

- [ ] Layout Schema, stabile Panel-/Workspace-IDs, persönliche vs. Projektdateien trennen <!-- 2cdbec21-2def-51ac-bd5a-a0562e0fc668 -->
- [ ] Bestehende .ini als kompatiblen Import behandeln; keine stillschweigende Überschreibung <!-- d6efbef8-5c99-5e30-bb77-96f37075e0f6 -->
- [ ] Missing/renamed panels, corrupt layout, min size und Reset-Fallback definieren <!-- 720241d3-863e-5beb-be27-45dca18c9103 -->
- [ ] DockBuilder intern isoliert lassen, ImGui-Pin-Update nur nach Regression <!-- ac0d2fcc-0347-5ac6-8dbf-6dff1991813f -->
- [ ] Dock/Undock, Switch, Reopen, Resize und 960x540/1280x800/1920x1080 prüfen <!-- 34d784dd-7bad-5542-b22c-b7d4def23c8b -->

**Abnahme:** STU-T17–19: persönliche Layouts bleiben nutzbar und ändern keinen Gameplay-Fingerprint.

**Abhängigkeiten:** STU · P1 · STU-03 · STU-P03b · Workspace Registry und gemeinsames Command Routing einführen

**Quellen (Audit-Stand):** [`tools/world_editor/ui/studio/StudioDockLayout.cpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/ui/studio/StudioDockLayout.cpp) · [`tools/world_editor/ui/studio/StudioUi.cpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/ui/studio/StudioUi.cpp) · [`tools/world_editor/main.cpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/main.cpp)

**Status:** geplant; keine neue Implementierung oder Abnahme. Fachanalyse 06.12.2026 · Engine `b1d639714f68d0d472e1cf8e9c56786522a390ef` · Game `2abcee7e51987c221c7bb60c9b6f2874d54ce116` · beide Game/UI-Pins `4957f2de14a10a8a49c74bc18d77e3904e5375bf`. Dokumentation 07.12.2026. Vor Umsetzung erneut abgleichen.

`71acc880-7cd2-56d9-bbeb-85ff5368ec7e` · `Novacore Studio` · `studio` · `STU-03` · `aaa-plan`
<!-- Nexus 7b302af1-34f1-5a61-9fd8-c4637e2c71bc | 2026-12-07T09:36:04.950Z | 2026-12-07T09:36:04.950Z -->

<a name="stu-826499dc"></a>

## STU · P1 | STU-03 · STU-P03f · DPI-, Font- und Coordinate-Contracts für Studio absichern

**Offen** · Priorität `mid` · Stufe 14 · [03 · NovaCore Studio · Development-Liste](../reference/Entwicklung.md)

**Voraussetzungen**  [STU · STU-P03e · Versionierte persönliche Docking- und Layout-Profile entwickeln](#stu-71acc880) · [STU · STU-P03c · Studio Component Library und konsistente Design Tokens auf ImGui aufbauen](#stu-3e298029) · [ENG · B3 Presentation / Targets: Resize-Lifetime-Gate](../../engine/tasks/BASE.md#eng-b7f1b167)

**Direkte Folgeaufgaben**  [STU · STU-P04e · Viewport Service mit unabhängiger Camera und gültiger Input-Revision integrieren](#stu-c35f0efd)

**Bestand / Quellcode:** Logische SDL Window Size und Drawable Size getrennt, region scaling vorhanden. Theme feste 16-px Font und feste Style-Werte; Systemfont-Fallback Segoe UI/Arial/DejaVu/Default. Physische HiDPI-Abnahme offen.

**Technische Umsetzung:**

- [ ] Logical/UI scale/framebuffer spaces, pixel ratio und Input/Scissor-Konvertierung zentral dokumentieren <!-- 48f48a66-3a8c-52a7-abb0-9623f7d1847b -->
- [ ] Font Atlas und Style bei DPI-/Monitorwechsel revisionssicher neu vorbereiten, kein kumulatives Skalieren <!-- e5106851-4646-557f-a267-edc65c18b586 -->
- [ ] Fallback Glyphs, Unicode/IME, Navigation, Kontrast und kleinste Fenstergröße validieren <!-- 3275ed0c-5637-54ff-b409-171b47ecc7f2 -->
- [ ] Aktuelle erfolgreiche Frame-Region für Picking verwenden; Resize/Stale Region und Drag abbrechen <!-- c78234e5-44a8-5e37-a5a3-18669d5b9c04 -->
- [ ] 100/125/150/200%, Ultrawide und physischer Windows/Linux-Monitorwechsel mit Owner-Task 43 prüfen <!-- 1838bafd-4261-57c6-86b0-862a020f90e9 -->

**Abnahme:** STU-T17–19: lesbarer, korrekt bedienbarer Editor; numerische Scissor-Tests ersetzen kein HiDPI-Hardware-Gate.

**Abhängigkeiten:** STU · P1 · STU-03 · STU-P03e · Versionierte persönliche Docking- und Layout-Profile entwickeln · STU · P1 · STU-03 · STU-P03c · Studio Component Library und konsistente Design Tokens auf ImGui aufbauen · ENG · P1 · B3 Presentation / Targets: Resize-Lifetime-Gate

**Quellen (Audit-Stand):** [`tools/world_editor/ui/studio/StudioTheme.cpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/ui/studio/StudioTheme.cpp) · [`tools/world_editor/ui/studio/StudioUi.cpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/ui/studio/StudioUi.cpp) · [`tools/world_editor/platform/EditorPlatform.cpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/platform/EditorPlatform.cpp) · [`tools/world_editor/ui/studio/StudioDrawData.cpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/ui/studio/StudioDrawData.cpp)

**Status:** geplant; keine neue Implementierung oder Abnahme. Fachanalyse 06.12.2026 · Engine `b1d639714f68d0d472e1cf8e9c56786522a390ef` · Game `2abcee7e51987c221c7bb60c9b6f2874d54ce116` · beide Game/UI-Pins `4957f2de14a10a8a49c74bc18d77e3904e5375bf`. Dokumentation 07.12.2026. Vor Umsetzung erneut abgleichen.

`826499dc-4a3e-52ce-b247-4baea9ca6154` · `Novacore Studio` · `studio` · `STU-03` · `aaa-plan`
<!-- Nexus 80c4c17a-4260-5c8b-a86c-83c80983abbf | 2026-12-07T09:36:04.950Z | 2026-12-07T09:36:04.950Z -->

<a name="stu-30e0c0f1"></a>

## STU · P1 | STU-04 · STU-P04c · Cancellable Preview Request Service über AST und CORE aufbauen

**Offen** · Priorität `mid` · Stufe 13 · [03 · NovaCore Studio · Development-Liste](../reference/Entwicklung.md)

**Voraussetzungen**  [STU · STU-P02d · EditorApplication in Lifecycle und spezialisierte Services extrahieren](#stu-eacf4150) · [ENG · GUID, Revision und atomare Registry-Mounts einführen](../../engine/tasks/AST.md#eng-73a3d481) · [ENG · Typisierte Asset Handles, Revisionen und CPU-Leases entwickeln](../../engine/tasks/AST.md#eng-dd651d0b) · [ENG · Transaktionalen Reimport und Hot Reload mit Revision Swap entwickeln](../../engine/tasks/AST.md#eng-b3510e93) · [ENG · CORE-P08b · Job Dependencies, Scope, Cancellation und Completion sicher ausführen](../../engine/tasks/CORE.md#eng-a02c2206) · [ENG · CORE-P08c · Critical/Background/IO-Lanes und Thread-Affinity trennen](../../engine/tasks/CORE.md#eng-b9b59ae3) · [ENG · Mesh- und Textur-Uploads asynchron batchen](../../engine/tasks/RND.md#eng-484037e2)

**Direkte Folgeaufgaben**  [STU · Content Import Wizard und transaktionalen Reimport integrieren](AST.md#stu-c12af618) · [STU · STU-P04d · Preview-Session- und Asset-Revision-Lifetime vereinheitlichen](#stu-1732e40b) · [STU · STU-P04h · WorldMeshResources auf revisionsbasierte Dirty- und Dependency-Deltas umstellen](#stu-bb7db904) · [STU · STU-P04i · Content Manager Actions und Asset-Status an AST-Workflow anbinden](#stu-a7ac7e28)

**Bestand / Quellcode:** AssetPreview::open und CharacterPreview::open importieren synchron und registrieren Meshes im Aufrufer. Candidate-Pfade erhalten bei vielen Fehlern vorherige gültige Preview.

**Technische Umsetzung:**

- [ ] RequestId, Project/Document/Asset GUID und Revision, Scope und Cancellation erfassen <!-- 54e1498a-3d02-5c53-8a19-9478f80f0910 -->
- [ ] CPU Import/Decode/Validation über AST/CORE Background-/IO-Lanes ausführen <!-- ff364b3a-ce9b-5317-8bb4-272fac2da6ec -->
- [ ] GPU Registrierung am Renderer-affinen Publish Point mit begrenztem Upload Budget <!-- ff070103-e655-5b56-8029-c8480e897175 -->
- [ ] A→B→A, Reimport, Close, Projectwechsel und verspätete Results eindeutig abweisen <!-- ba638b2e-0155-549a-a90b-a776af31daaa -->
- [ ] Progress, cancel, failure und Last Known Good im UI anzeigen; keine fiktive Preview bei Fehler <!-- cddb5c21-744b-585e-ae18-08470076c77e -->

**Abnahme:** STU-T22–24: UI bleibt bedienbar, stale Results ersetzen nie die gültige Preview.

**Abhängigkeiten:** STU · P1 · STU-02 · STU-P02d · EditorApplication in Lifecycle und spezialisierte Services extrahieren · ENG · P0 · AST-03 · GUID, Revision und atomare Registry-Mounts einführen · ENG · P0 · AST-07 · Typisierte Asset Handles, Revisionen und CPU-Leases entwickeln · ENG · P1 · AST-07 · Transaktionalen Reimport und Hot Reload mit Revision Swap entwickeln · ENG · P1 · CORE-05 · CORE-P08b · Job Dependencies, Scope, Cancellation und Completion sicher ausführen · ENG · P1 · CORE-05 · CORE-P08c · Critical/Background/IO-Lanes und Thread-Affinity trennen · ENG · P0 · RND-02 · Mesh- und Textur-Uploads asynchron batchen

**Quellen (Audit-Stand):** [`tools/world_editor/assets/AssetPreview.cpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/assets/AssetPreview.cpp) · [`tools/world_editor/assets/AssetBrowser.cpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/assets/AssetBrowser.cpp) · [`tools/world_editor/workspaces/character/CharacterPreview.cpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/workspaces/character/CharacterPreview.cpp) · [`tools/world_editor/app/EditorApplication.cpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/app/EditorApplication.cpp)

**Status:** geplant; keine neue Implementierung oder Abnahme. Fachanalyse 06.12.2026 · Engine `b1d639714f68d0d472e1cf8e9c56786522a390ef` · Game `2abcee7e51987c221c7bb60c9b6f2874d54ce116` · beide Game/UI-Pins `4957f2de14a10a8a49c74bc18d77e3904e5375bf`. Dokumentation 07.12.2026. Vor Umsetzung erneut abgleichen.

`30e0c0f1-0381-50f6-bfef-92f52a981f71` · `Novacore Studio` · `studio` · `STU-04` · `aaa-plan`
<!-- Nexus 3367ce1b-81bc-504f-a690-807bab538fb3 | 2026-12-07T09:36:04.950Z | 2026-12-07T09:36:04.950Z -->

<a name="stu-1732e40b"></a>

## STU · P1 | STU-04 · STU-P04d · Preview-Session- und Asset-Revision-Lifetime vereinheitlichen

**Offen** · Priorität `mid` · Stufe 14 · [03 · NovaCore Studio · Development-Liste](../reference/Entwicklung.md)

**Voraussetzungen**  [STU · STU-P04c · Cancellable Preview Request Service über AST und CORE aufbauen](#stu-30e0c0f1) · [STU · STU-P02e · Gemeinsamen EditorDocumentManager und stabile Document-Identitäten bereitstellen](#stu-dc5f94ce) · [ENG · Typisierte Asset Handles, Revisionen und CPU-Leases entwickeln](../../engine/tasks/AST.md#eng-dd651d0b) · [ENG · CORE-P07a · Gemeinsame Handle-, Borrow-, Lease- und Retirement-Konventionen definieren](../../engine/tasks/CORE.md#eng-18ba151c)

**Direkte Folgeaufgaben**  [STU · Asset Inspector, Dependency Viewer und Thumbnail-Cache ausbauen](AST.md#stu-7e7de28b) · [STU · STU-P04e · Viewport Service mit unabhängiger Camera und gültiger Input-Revision integrieren](#stu-c35f0efd) · [STU · STU-P06c · Character Preview auf gemeinsame GPU-Palette und CPU-Referenz integrieren](#stu-3b66a4d5)

**Bestand / Quellcode:** AssetPreview::open early return bei gleicher ID; CharacterPreview resume gleicher ID und poseReady. suspend erhält CPU Working State, gibt GPU Handles frei. Vollständige ContentRevision fehlt.

**Technische Umsetzung:**

- [ ] PreviewSessionId, Asset GUID/Revision, Document revision und GPU lease getrennt speichern <!-- e1a0b18e-b899-569a-8451-6bd88435ddbc -->
- [ ] Reimport derselben ID invalidiert exakt alte Preview/thumbnail/pose; alte CPU/GPU-User sicher auslaufen lassen <!-- bdf47129-1576-5adc-832c-d352933466bd -->
- [ ] Workspace Suspend/Resume, failure und device recreate als explizite Zustände definieren <!-- 1431b61d-8ef9-51c3-9012-aa2f552d77d6 -->
- [ ] Transiente Pose nicht als persisted Document markieren; Dirty Grip über gemeinsamen Manager schützen <!-- 22669f67-4064-5ffa-a25f-81a384007a43 -->
- [ ] Repeated open/close, revision swap, delayed completion und Frame-fence Retirement testen <!-- b1068b3d-90a3-568a-a346-27ce126ee393 -->

**Abnahme:** STU-T22–24, T27: richtige Revision, keine verwaisten Handles oder unerwarteten Working-State-Verluste.

**Abhängigkeiten:** STU · P1 · STU-04 · STU-P04c · Cancellable Preview Request Service über AST und CORE aufbauen · STU · P1 · STU-02 · STU-P02e · Gemeinsamen EditorDocumentManager und stabile Document-Identitäten bereitstellen · ENG · P0 · AST-07 · Typisierte Asset Handles, Revisionen und CPU-Leases entwickeln · ENG · P1 · CORE-04 · CORE-P07a · Gemeinsame Handle-, Borrow-, Lease- und Retirement-Konventionen definieren

**Quellen (Audit-Stand):** [`tools/world_editor/assets/AssetPreview.cpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/assets/AssetPreview.cpp) · [`tools/world_editor/workspaces/character/CharacterPreview.cpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/workspaces/character/CharacterPreview.cpp) · [`tools/world_editor/workspaces/character/CharacterGrip.cpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/workspaces/character/CharacterGrip.cpp)

**Status:** geplant; keine neue Implementierung oder Abnahme. Fachanalyse 06.12.2026 · Engine `b1d639714f68d0d472e1cf8e9c56786522a390ef` · Game `2abcee7e51987c221c7bb60c9b6f2874d54ce116` · beide Game/UI-Pins `4957f2de14a10a8a49c74bc18d77e3904e5375bf`. Dokumentation 07.12.2026. Vor Umsetzung erneut abgleichen.

`1732e40b-ec8a-5d7d-8dbf-76ab85e59713` · `Novacore Studio` · `studio` · `STU-04` · `aaa-plan`
<!-- Nexus 08480371-723d-5a76-864e-778760216718 | 2026-12-07T09:36:04.950Z | 2026-12-07T09:36:04.950Z -->

<a name="stu-c35f0efd"></a>

## STU · P1 | STU-04 · STU-P04e · Viewport Service mit unabhängiger Camera und gültiger Input-Revision integrieren

**Offen** · Priorität `mid` · Stufe 35 · [03 · NovaCore Studio · Development-Liste](../reference/Entwicklung.md)

**Voraussetzungen**  [ENG · STU-P04b · Backendneutrale Offscreen Preview Render Targets als RND-Consumer bereitstellen](../../engine/tasks/STU.md#eng-04ea9a16) · [STU · STU-P03f · DPI-, Font- und Coordinate-Contracts für Studio absichern](#stu-826499dc) · [STU · STU-P04d · Preview-Session- und Asset-Revision-Lifetime vereinheitlichen](#stu-1732e40b) · [STU · WLD-P05d · Beschleunigtes World Picking und Surface Placement integrieren](WLD.md#stu-f1692402)

**Direkte Folgeaufgaben**  [STU · STU-P04f · Isolierte Preview Worlds und gemeinsame Simulation-Lifecycle etablieren](#stu-95292489) · [STU · STU-P04g · Mehrere Viewports und Dirty Rendering als begrenzten Pilot evaluieren](#stu-93f3fe4f) · [STU · STU-P06b · First-/Third-Person Preview-Perspektiven auf gemeinsamen Rig- und Camera-Vertrag anbinden](#stu-46c2d39c) · [STU · STU-P08e · UI Document Preview und typed RML/RCSS Authoring als Game-Consumer entwickeln](#stu-706e3e52)

**Bestand / Quellcode:** EditorApplication wählt einen zentralen Frame, Dockregion wird in Pixel umgerechnet und erst nach Frame Submission für Input freigegeben.

**Technische Umsetzung:**

- [ ] ViewportId, PreviewWorldHandle, Camera, projection, extent, target und shown revision definieren <!-- e487f31b-8126-59ca-9837-f29b9bb7c031 -->
- [ ] Perspektiv-/Orthographic Views mit klarer local/world Gizmo-Ownership vorbereiten <!-- 12acdfe9-9cff-552e-952e-bfd87c2c9adf -->
- [ ] Picking gegen tatsächlich gezeigte Camera/target generation; stale resize und unzulässigen Drag abbrechen <!-- f4ccf8e4-be3d-5ede-a501-8c5accbe636c -->
- [ ] Ersten Offscreen Asset Preview in bestehendem Dock darstellen; bestehende World/Character Views erhalten <!-- 1d154dbb-4107-5f68-bd57-f34e8b86691f -->
- [ ] Multiple view input, selection, clipping, target resize und Overlay-Parität testen <!-- 406e8ee5-bcae-542a-9f7d-73590dadae24 -->

**Abnahme:** STU-T17–18, T22–24: unabhängige Preview mit exakter Input-Zuordnung.

**Abhängigkeiten:** ENG · P1 · STU-04 · STU-P04b · Backendneutrale Offscreen Preview Render Targets als RND-Consumer bereitstellen · STU · P1 · STU-03 · STU-P03f · DPI-, Font- und Coordinate-Contracts für Studio absichern · STU · P1 · STU-04 · STU-P04d · Preview-Session- und Asset-Revision-Lifetime vereinheitlichen · STU · P1 · WLD-10 · WLD-P05d · Beschleunigtes World Picking und Surface Placement integrieren

**Quellen (Audit-Stand):** [`tools/world_editor/viewport/EditorViewport.cpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/viewport/EditorViewport.cpp) · [`tools/world_editor/viewport/EditorCamera.cpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/viewport/EditorCamera.cpp) · [`tools/world_editor/app/EditorApplication.cpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/app/EditorApplication.cpp) · [`tools/world_editor/assets/AssetPreview.cpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/assets/AssetPreview.cpp)

**Status:** geplant; keine neue Implementierung oder Abnahme. Fachanalyse 06.12.2026 · Engine `b1d639714f68d0d472e1cf8e9c56786522a390ef` · Game `2abcee7e51987c221c7bb60c9b6f2874d54ce116` · beide Game/UI-Pins `4957f2de14a10a8a49c74bc18d77e3904e5375bf`. Dokumentation 07.12.2026. Vor Umsetzung erneut abgleichen.

`c35f0efd-b080-5e1d-b9db-dc82f8889496` · `Novacore Studio` · `studio` · `STU-04` · `aaa-plan`
<!-- Nexus 4d320129-39c8-5d41-814a-b7141314407d | 2026-12-07T09:36:04.950Z | 2026-12-07T09:36:04.950Z -->

<a name="stu-95292489"></a>

## STU · P1 | STU-04 · STU-P04f · Isolierte Preview Worlds und gemeinsame Simulation-Lifecycle etablieren

**Offen** · Priorität `mid` · Stufe 36 · [03 · NovaCore Studio · Development-Liste](../reference/Entwicklung.md)

**Voraussetzungen**  [STU · STU-P04e · Viewport Service mit unabhängiger Camera und gültiger Input-Revision integrieren](#stu-c35f0efd) · [STU · STU-P02e · Gemeinsamen EditorDocumentManager und stabile Document-Identitäten bereitstellen](#stu-dc5f94ce) · [ENG · CORE-P02a · World-übergreifende Entity-Referenzen und World Epoch absichern](../../engine/tasks/CORE.md#eng-a709d97f) · [ENG · WLD-P04f · Immutable WorldResource und transaktionale WorldInstance-Instanziierung schneiden](../../engine/tasks/WLD.md#eng-c345af49) · [ENG · CORE-P06g · Gemeinsame System Graph-/Snapshot-Verträge an Fachsystem-Ports pilotieren](../../engine/tasks/CORE.md#eng-5f640952)

**Direkte Folgeaufgaben**  [STU · STU-P04g · Mehrere Viewports und Dirty Rendering als begrenzten Pilot evaluieren](#stu-93f3fe4f) · [STU · STU-P06a · Character-Archetype-Assembly als gemeinsames Document und Editor Workflow integrieren](#stu-4395fa67) · [STU · STU-P09b · Gemeinsamen Laboratory Fixture Runner und Trace-Navigation integrieren](#stu-a2d46810)

**Bestand / Quellcode:** Heute World/Asset/Character spezialisierte RenderFrameInfo-Pfade; kein allgemeiner eingebetteter Play-in-Editor-Vertrag. CORE World Isolation und WLD immutable WorldResource sind geplant.

**Technische Umsetzung:**

- [ ] PreviewWorldId und immutable authoring snapshot mit explicit local runtime state anlegen <!-- 59f63e96-89f3-55ad-be55-7c83675290ae -->
- [ ] Gemeinsame CORE/PHY/MOV/ANM/GPL Runtime APIs statt Editor-Simulation verwenden <!-- f281d02a-99a8-50bb-b377-ab9d0e49ea3c -->
- [ ] Runtime edits von persistenten Authoring-Commands trennen; Stop verwirft transienten State <!-- 1309a6a0-a738-5b52-8dcd-9ff7d954b5a7 -->
- [ ] Preview Clock, pause/step und Resource leases kontrollieren, keine Match-Autorität oder Live-World-Mutation <!-- 21f97c45-e5ee-50b7-b6f0-8119e41bbe74 -->
- [ ] Isolation zweier Previews und Game/Server Consumer, teardown bei World-/Projectwechsel testen <!-- 7a7fa311-9890-54cb-9ae6-9d017bfc8bcf -->

**Abnahme:** STU-T14, T24, T27, T31, T36: echte gemeinsame Runtime in isolierter Preview, kein voll eingebetteter Match vor Freigabe.

**Abhängigkeiten:** STU · P1 · STU-04 · STU-P04e · Viewport Service mit unabhängiger Camera und gültiger Input-Revision integrieren · STU · P1 · STU-02 · STU-P02e · Gemeinsamen EditorDocumentManager und stabile Document-Identitäten bereitstellen · ENG · P0 · CORE-01 · CORE-P02a · World-übergreifende Entity-Referenzen und World Epoch absichern · ENG · P1 · WLD-04 · WLD-P04f · Immutable WorldResource und transaktionale WorldInstance-Instanziierung schneiden · ENG · P1 · CORE-11 · CORE-P06g · Gemeinsame System Graph-/Snapshot-Verträge an Fachsystem-Ports pilotieren

**Quellen (Audit-Stand):** [`tools/world_editor/app/EditorApplication.cpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/app/EditorApplication.cpp) · [`tools/world_editor/workspaces/character/CharacterPreview.cpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/workspaces/character/CharacterPreview.cpp) · [`tools/world_editor/document/EditorSession.hpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/document/EditorSession.hpp)

**Status:** geplant; keine neue Implementierung oder Abnahme. Fachanalyse 06.12.2026 · Engine `b1d639714f68d0d472e1cf8e9c56786522a390ef` · Game `2abcee7e51987c221c7bb60c9b6f2874d54ce116` · beide Game/UI-Pins `4957f2de14a10a8a49c74bc18d77e3904e5375bf`. Dokumentation 07.12.2026. Vor Umsetzung erneut abgleichen.

`95292489-92da-52eb-963d-ccd7ef51f533` · `Novacore Studio` · `studio` · `STU-04` · `aaa-plan`
<!-- Nexus 4625ec3d-ab63-53c3-b6bb-10feb9dd9158 | 2026-12-07T09:36:04.950Z | 2026-12-07T09:36:04.950Z -->

<a name="stu-93f3fe4f"></a>

## STU · P2 | STU-04 · STU-P04g · Mehrere Viewports und Dirty Rendering als begrenzten Pilot evaluieren

**Offen** · Priorität `low` · Stufe 37 · [03 · NovaCore Studio · Development-Liste](../reference/Entwicklung.md)

**Voraussetzungen**  [STU · STU-P04e · Viewport Service mit unabhängiger Camera und gültiger Input-Revision integrieren](#stu-c35f0efd) · [STU · STU-P04f · Isolierte Preview Worlds und gemeinsame Simulation-Lifecycle etablieren](#stu-95292489) · [ENG · Renderer-Produktionsgates und Hardware-Matrix abnehmen](../../engine/tasks/RND.md#eng-a0b24358)

**Bestand / Quellcode:** Offscreen-Targets sind Zielplanung. Modell: 1080p RGBA16F ~15,8 MiB + 32-bit depth ~7,9 MiB je View, vier Views ~95 MiB ohne weitere Buffers.

**Technische Umsetzung:**

- [ ] Ein, zwei und vier Views mit definierten Camera/World-Revisionen vergleichen <!-- 1c4ad8a0-62cb-55ae-ba7a-77fdb8c13f8c -->
- [ ] Dirty Render, inactive viewport suspension und dynamische Preview extent evaluieren <!-- cb578d3c-5a5a-5545-ad80-ec4d09ecd0a4 -->
- [ ] Target Memory, descriptor budget, UI cost und GPU critical path getrennt messen <!-- 9e54aeed-ae83-5055-b184-3d54050199ad -->
- [ ] First-person/orthographic/material preview priorisieren, keine permanenten vier Vollauflösungs-Views <!-- 8a6ddedc-8d24-50b9-93f1-4d7b84f6822e -->
- [ ] Owner-Entscheidung anhand tatsächlich gemessener Kosten dokumentieren <!-- a7f97f00-faad-5176-90ae-8c1c27c5d8c5 -->

**Abnahme:** STU-T24, T36: messbarer Nutzen und budgetierte Viewports; keine Produktivzusage vor Benchmark.

**Abhängigkeiten:** STU · P1 · STU-04 · STU-P04e · Viewport Service mit unabhängiger Camera und gültiger Input-Revision integrieren · STU · P1 · STU-04 · STU-P04f · Isolierte Preview Worlds und gemeinsame Simulation-Lifecycle etablieren · ENG · P1 · RND-08 · Renderer-Produktionsgates und Hardware-Matrix abnehmen

**Quellen (Audit-Stand):** [`tools/world_editor/viewport/EditorViewport.cpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/viewport/EditorViewport.cpp) · [`tools/world_editor/assets/AssetPreview.cpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/assets/AssetPreview.cpp) · [`engine/include/novacore/render/Renderer.hpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/include/novacore/render/Renderer.hpp)

**Status:** geplant; keine neue Implementierung oder Abnahme. Fachanalyse 06.12.2026 · Engine `b1d639714f68d0d472e1cf8e9c56786522a390ef` · Game `2abcee7e51987c221c7bb60c9b6f2874d54ce116` · beide Game/UI-Pins `4957f2de14a10a8a49c74bc18d77e3904e5375bf`. Dokumentation 07.12.2026. Vor Umsetzung erneut abgleichen.

`93f3fe4f-3f2b-53d3-8c34-522962847bae` · `Novacore Studio` · `studio` · `STU-04` · `aaa-plan`
<!-- Nexus d0fc28ce-b478-5954-b698-febc2f53db7b | 2026-12-07T09:36:04.950Z | 2026-12-07T09:36:04.950Z -->

<a name="stu-bb7db904"></a>

## STU · P1 | STU-05 · STU-P04h · WorldMeshResources auf revisionsbasierte Dirty- und Dependency-Deltas umstellen

**Offen** · Priorität `mid` · Stufe 35 · [03 · NovaCore Studio · Development-Liste](../reference/Entwicklung.md)

**Voraussetzungen**  [STU · STU-P04c · Cancellable Preview Request Service über AST und CORE aufbauen](#stu-30e0c0f1) · [STU · STU-P02f · Typisierte Editor Commands und generische Transaktionen entwickeln](#stu-cbb189ab) · [ENG · AST-P03 · Shared Geometry ohne Material-/Tiling-Kopien](../../engine/tasks/AST.md#eng-aff4cbc1) · [ENG · Typisierte Asset Handles, Revisionen und CPU-Leases entwickeln](../../engine/tasks/AST.md#eng-dd651d0b) · [ENG · WLD-P07a · World-Instance-Extraction an persistente RND Scene anbinden](../../engine/tasks/WLD.md#eng-32dc42eb)

**Direkte Folgeaufgaben**  [STU · STU-P05a · Gemeinsamen World-/Content-Authoring-Workflow als integrierten Slice abnehmen](#stu-927c54c5)

**Bestand / Quellcode:** refresh() läuft im World Frame, iteriert Objekte und ruft ensure() für fehlende Resource Keys; 256 distinct keys, Surface Variants. AST Geometry/Material-Trennung und WLD Render Extraction bleiben kanonisch.

**Technische Umsetzung:**

- [ ] Vollständiges refresh als Vergleichspfad behalten und tatsächliche Import/scan times messen <!-- 5eb2c2a2-4edf-59f0-b4b5-9a03f41557dd -->
- [ ] Document Command Delta auf affected object/asset dependencies abbilden <!-- 4ee1b5b3-da70-5649-8c3a-dce1340f026e -->
- [ ] Resource Requests/Release als refcounted Delta über AST leases und PreviewJobs ausführen <!-- cc9a6f0c-f555-58a5-87ca-8d498006d58a -->
- [ ] Unveränderte World ohne vollständigen neuen Scan; Reimport und Surface Variant an AST/RND anbinden <!-- d00d7123-0c43-5f7f-b94a-4c99085a1688 -->
- [ ] 17/100/1000/10000 Objects, Mesh placement/cancel/delete und Undo gegen Referenz prüfen <!-- 7958092d-c24e-56b0-ab79-5637bbeed772 -->

**Abnahme:** STU-T22–25: gültige Resource Counts und messbarer Warm-Path ohne redundanten Import.

**Abhängigkeiten:** STU · P1 · STU-04 · STU-P04c · Cancellable Preview Request Service über AST und CORE aufbauen · STU · P1 · STU-02 · STU-P02f · Typisierte Editor Commands und generische Transaktionen entwickeln · ENG · P0 · AST-02 · AST-P03 · Shared Geometry ohne Material-/Tiling-Kopien · ENG · P0 · AST-07 · Typisierte Asset Handles, Revisionen und CPU-Leases entwickeln · ENG · P1 · WLD-07 · WLD-P07a · World-Instance-Extraction an persistente RND Scene anbinden

**Quellen (Audit-Stand):** [`tools/world_editor/assets/WorldMeshResources.cpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/assets/WorldMeshResources.cpp) · [`tools/world_editor/app/EditorApplication.cpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/app/EditorApplication.cpp) · [`tools/world_editor/document/EditorSession.cpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/document/EditorSession.cpp)

**Status:** geplant; keine neue Implementierung oder Abnahme. Fachanalyse 06.12.2026 · Engine `b1d639714f68d0d472e1cf8e9c56786522a390ef` · Game `2abcee7e51987c221c7bb60c9b6f2874d54ce116` · beide Game/UI-Pins `4957f2de14a10a8a49c74bc18d77e3904e5375bf`. Dokumentation 07.12.2026. Vor Umsetzung erneut abgleichen.

`bb7db904-9f80-5f06-a6cf-509abafc5e68` · `Novacore Studio` · `studio` · `STU-05` · `aaa-plan`
<!-- Nexus 5ceebce2-311f-5191-9407-64568bfcf1ea | 2026-12-07T09:36:04.950Z | 2026-12-07T09:36:04.950Z -->

<a name="stu-a7ac7e28"></a>

## STU · P1 | STU-05 · STU-P04i · Content Manager Actions und Asset-Status an AST-Workflow anbinden

**Offen** · Priorität `mid` · Stufe 16 · [03 · NovaCore Studio · Development-Liste](../reference/Entwicklung.md)

**Voraussetzungen**  [STU · STU-P04c · Cancellable Preview Request Service über AST und CORE aufbauen](#stu-30e0c0f1) · [STU · STU-P03c · Studio Component Library und konsistente Design Tokens auf ImGui aufbauen](#stu-3e298029) · [STU · Content Import Wizard und transaktionalen Reimport integrieren](AST.md#stu-c12af618) · [STU · Asset Inspector, Dependency Viewer und Thumbnail-Cache ausbauen](AST.md#stu-7e7de28b) · [ENG · GUID, Revision und atomare Registry-Mounts einführen](../../engine/tasks/AST.md#eng-73a3d481) · [ENG · AST-P04 · Typisierten Dependency Resolver und Load Plans entwickeln](../../engine/tasks/AST.md#eng-269226ed)

**Direkte Folgeaufgaben**  [STU · STU-P10d · Agent-freundliche CLI- und Validation-Schnittstellen aus gemeinsamen Services bereitstellen](#stu-7f6e914f)

**Bestand / Quellcode:** AssetBrowser ist Sicht auf AssetManifest, Filtercache/Clipper, Dependencies, NCTH1 Thumbnail-Atlas. AST-09 Import Wizard und Inspector bleiben kanonisch; fehlende Projekt-Actions sind STU-Scope.

**Technische Umsetzung:**

- [ ] Import/Reimport/Cook/Validate Actions der bestehenden AST Tasks über gemeinsames Command-/Job UI registrieren <!-- a305dcfa-0e60-5b81-96a1-283e3a6eef8d -->
- [ ] Pending/Failed/Ready, Missing dependencies und Rechte-/Provenance-Status aus AST anzeigen <!-- 64c3976b-bac2-5b70-9c7d-317b483b2477 -->
- [ ] Asset Move/Rename nur als validierte GUID/Redirector-Operation mit betroffenen Referenzen <!-- 28e9467c-1df7-5650-bcc8-2a713f97ae5e -->
- [ ] Thumbnail/Preview jobs mit Revision, Budget und Cancel; keine zweite Registry <!-- 88294b0f-3bed-5251-8a25-2326d52c1b08 -->
- [ ] Katalog 171/1000/10000/20000, Filter-/Folder- und Dependency-Navigation mit realen Assets testen <!-- 9b4388f9-df49-567f-886f-ba73db1d7940 -->

**Abnahme:** STU-T22–25, T36: Status ist echte Asset-Revision und tatsächliches Job-Ergebnis.

**Abhängigkeiten:** STU · P1 · STU-04 · STU-P04c · Cancellable Preview Request Service über AST und CORE aufbauen · STU · P1 · STU-03 · STU-P03c · Studio Component Library und konsistente Design Tokens auf ImGui aufbauen · STU · P1 · AST-09 · Content Import Wizard und transaktionalen Reimport integrieren · STU · P1 · AST-09 · Asset Inspector, Dependency Viewer und Thumbnail-Cache ausbauen · ENG · P0 · AST-03 · GUID, Revision und atomare Registry-Mounts einführen · ENG · P0 · AST-03 · AST-P04 · Typisierten Dependency Resolver und Load Plans entwickeln

**Quellen (Audit-Stand):** [`tools/world_editor/assets/AssetBrowser.cpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/assets/AssetBrowser.cpp) · [`tools/world_editor/assets/CatalogThumbnails.cpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/assets/CatalogThumbnails.cpp) · [`tools/world_editor/ui/studio/StudioAssetBrowser.cpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/ui/studio/StudioAssetBrowser.cpp)

**Status:** geplant; keine neue Implementierung oder Abnahme. Fachanalyse 06.12.2026 · Engine `b1d639714f68d0d472e1cf8e9c56786522a390ef` · Game `2abcee7e51987c221c7bb60c9b6f2874d54ce116` · beide Game/UI-Pins `4957f2de14a10a8a49c74bc18d77e3904e5375bf`. Dokumentation 07.12.2026. Vor Umsetzung erneut abgleichen.

`a7ac7e28-8736-55a1-a3d5-c43471c1f5e3` · `Novacore Studio` · `studio` · `STU-05` · `aaa-plan`
<!-- Nexus 19f1bd5e-ef65-5969-a175-bc9c45dbad68 | 2026-12-07T09:36:04.950Z | 2026-12-07T09:36:04.950Z -->

<a name="stu-927c54c5"></a>

## STU · P1 | STU-06 · STU-P05a · Gemeinsamen World-/Content-Authoring-Workflow als integrierten Slice abnehmen

**Offen** · Priorität `mid` · Stufe 42 · [03 · NovaCore Studio · Development-Liste](../reference/Entwicklung.md)

**Voraussetzungen**  [STU · STU-P02f · Typisierte Editor Commands und generische Transaktionen entwickeln](#stu-cbb189ab) · [STU · STU-P03d · Typisierten Property Editor an CORE Reflection und Document Commands anbinden](#stu-4445964b) · [STU · STU-P04h · WorldMeshResources auf revisionsbasierte Dirty- und Dependency-Deltas umstellen](#stu-bb7db904) · [NEM · WLD-P04g · Frontier Yard als modularen Prefab-/Material-Consumer pilotieren](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/WLD.md#nem-5d5a8248) · [NEM · WLD-P06f · Nysa als komplexen World-Cell-/Terrain-/Render-Pilot migrieren](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/WLD.md#nem-10b73d3e) · [STU · WLD-P04h · World Outliner, Layers und Prefab-Overrides im bestehenden World Workspace integrieren](WLD.md#stu-b48bda7c) · [STU · WLD-P05d · Beschleunigtes World Picking und Surface Placement integrieren](WLD.md#stu-f1692402) · [STU · WLD-P04i · Construction-, Workplane- und Prefab-Tools in World Studio erweitern](WLD.md#stu-1489773a) · [STU · WLD-P10a · Abgestufte World Validation und Preview Snapshot Playtest bereitstellen](WLD.md#stu-1bc03887) · [STU · WLD-P10c · World Studio-to-Game-to-Server Roundtrip und Owner-Abnahme durchführen](WLD.md#stu-f389b34c)

**Direkte Folgeaufgaben**  [STU · STU-P10e · Gemeinsame Studio Production Acceptance über tatsächliche Workflows durchführen](#stu-6b57d20b)

**Bestand / Quellcode:** World, Surface Placement, Construction und Nysa Projection sind vorhanden. WLD-10 Outliner/Prefabs/Picking/Terrain/Cells und WLD-12 Roundtrip sind kanonisch.

**Technische Umsetzung:**

- [ ] World-Dokument an gemeinsame Property-/Command-/Selection-Services anbinden <!-- 5cb9bf06-d1d1-5e55-8687-96f8447d2969 -->
- [ ] Frontier Yard und Nysa Working Copy über Prefab/Construction/Collision/Material Fachaufgaben prüfen <!-- 9c79dfeb-5c94-5886-86e0-ab257701f8ab -->
- [ ] Source Protection bei Save/Reopen/Cook sowie tatsächliche Collider-Preview erhalten <!-- 0a7e3aef-6c34-58ae-86fa-a46d205ef655 -->
- [ ] Preview Snapshot und validierter externer Playtest mit identischen Revisions-IDs nutzen <!-- 7856e0e7-d2f4-5f6c-84ce-01e229cdf3c9 -->
- [ ] Ergebnisse mit WLD-12 und bestehender Owner-Abnahme zusammenführen, keine doppelten Cooker/Query-Implementierungen <!-- 6ade8858-f192-5b2b-8d00-94206e9cd1de -->

**Abnahme:** STU-T05, T10–13, T24, T36 und WLD-Gates: ein durchgängiger Workflow; eigentliche WLD-Funktion bleibt im Fachteam.

**Abhängigkeiten:** STU · P1 · STU-02 · STU-P02f · Typisierte Editor Commands und generische Transaktionen entwickeln · STU · P1 · STU-03 · STU-P03d · Typisierten Property Editor an CORE Reflection und Document Commands anbinden · STU · P1 · STU-05 · STU-P04h · WorldMeshResources auf revisionsbasierte Dirty- und Dependency-Deltas umstellen · NEM · P1 · WLD-11 · WLD-P04g · Frontier Yard als modularen Prefab-/Material-Consumer pilotieren · NEM · P1 · WLD-11 · WLD-P06f · Nysa als komplexen World-Cell-/Terrain-/Render-Pilot migrieren · STU · P1 · WLD-10 · WLD-P04h · World Outliner, Layers und Prefab-Overrides im bestehenden World Workspace integrieren · STU · P1 · WLD-10 · WLD-P05d · Beschleunigtes World Picking und Surface Placement integrieren · STU · P1 · WLD-10 · WLD-P04i · Construction-, Workplane- und Prefab-Tools in World Studio erweitern · STU · P0 · WLD-10 · WLD-P10a · Abgestufte World Validation und Preview Snapshot Playtest bereitstellen · STU · P0 · WLD-12 · WLD-P10c · World Studio-to-Game-to-Server Roundtrip und Owner-Abnahme durchführen

**Quellen (Audit-Stand):** [`tools/world_editor/document/EditorSession.cpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/document/EditorSession.cpp) · [`tools/world_editor/construction/RoomTool.cpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/construction/RoomTool.cpp) · [`tools/world_editor/construction/WallTool.cpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/construction/WallTool.cpp) · [`game/src/world/NysaEditorMap.cpp`](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/world/NysaEditorMap.cpp) · [`tests/world/studio_project_roundtrip.py`](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/tests/world/studio_project_roundtrip.py)

**Status:** geplant; keine neue Implementierung oder Abnahme. Fachanalyse 06.12.2026 · Engine `b1d639714f68d0d472e1cf8e9c56786522a390ef` · Game `2abcee7e51987c221c7bb60c9b6f2874d54ce116` · beide Game/UI-Pins `4957f2de14a10a8a49c74bc18d77e3904e5375bf`. Dokumentation 07.12.2026. Vor Umsetzung erneut abgleichen.

`927c54c5-1aa8-52dc-a8d8-b4da116d419f` · `Novacore Studio` · `studio` · `STU-06` · `aaa-plan`
<!-- Nexus 9779a34d-0b3b-5805-add8-bd935e4c127f | 2026-12-07T09:36:04.950Z | 2026-12-07T09:36:04.950Z -->

<a name="stu-4395fa67"></a>

## STU · P1 | STU-07 · STU-P06a · Character-Archetype-Assembly als gemeinsames Document und Editor Workflow integrieren

**Offen** · Priorität `mid` · Stufe 37 · [03 · NovaCore Studio · Development-Liste](../reference/Entwicklung.md)

**Voraussetzungen**  [STU · STU-P03d · Typisierten Property Editor an CORE Reflection und Document Commands anbinden](#stu-4445964b) · [STU · STU-P04f · Isolierte Preview Worlds und gemeinsame Simulation-Lifecycle etablieren](#stu-95292489) · [STU · MOV-P10a · Movement Inspector und Character Controller Profile Designer integrieren](MOV.md#stu-8dd68d5a) · [STU · Input Mapping Editor, Deadzone-/Sensitivity-Preview und Context Diagnostics ergänzen](MOV.md#stu-9d15007f) · [STU · GPL-P10a · Character Archetype und Attribute/Effect Inspector integrieren](GPL.md#stu-a0a94a52) · [STU · GPL-P10c · Inventory- und Equipment-Kompatibilitäts-Inspector entwickeln](GPL.md#stu-470800c5) · [STU · ANM-P10a · Character Rig Designer mit semantischen Joints und Constraints erweitern](ANM.md#stu-b0b70845)

**Direkte Folgeaufgaben**  [STU · STU-P06b · First-/Third-Person Preview-Perspektiven auf gemeinsamen Rig- und Camera-Vertrag anbinden](#stu-46c2d39c)

**Bestand / Quellcode:** Character Preview kann Rig/Clip/Sockets/Grip; kein vollständiger visueller Character Controller. MOV-10 und GPL-10 Authoring Tasks bleiben kanonisch.

**Technische Umsetzung:**

- [ ] Character Document referenziert gültige Rig-, Motor-, Collision-, Movement-, Gameplay-, Equipment-, Audio- und Presentation-Profile <!-- ba34105e-99f3-5b79-9451-1c663183e280 -->
- [ ] Drag/drop und Toggles auf typisierte Component-/Definition-Commands abbilden, required/exclusive constraints prüfen <!-- 03b7d855-7a32-5193-8212-e5b79c69e9f8 -->
- [ ] Ein bestehendes Nemisis-Profil ohne Verhaltensänderung in die gemeinsame Darstellung übernehmen <!-- 1708e031-79c1-5b75-9a3a-36fe1be83e14 -->
- [ ] Character Preview und MOV Laboratory über tatsächlichen Motor und dieselben Profile ausführen <!-- daa2e767-3446-56fb-bfd9-f5b3759ab1b1 -->
- [ ] Save/Reopen, Invalid combinations, Profile A/B und Nemisis Consumer-Replay belegen <!-- f898114b-b5f6-5265-92d3-9e90c4d7c360 -->

**Abnahme:** STU-T26, T31, T36: echtes zusammengesetztes Character-Archetype-Asset; kein zweiter Character Motor.

**Abhängigkeiten:** STU · P1 · STU-03 · STU-P03d · Typisierten Property Editor an CORE Reflection und Document Commands anbinden · STU · P1 · STU-04 · STU-P04f · Isolierte Preview Worlds und gemeinsame Simulation-Lifecycle etablieren · STU · P1 · MOV-10 · MOV-P10a · Movement Inspector und Character Controller Profile Designer integrieren · STU · P1 · MOV-10 · Input Mapping Editor, Deadzone-/Sensitivity-Preview und Context Diagnostics ergänzen · STU · P1 · GPL-10 · GPL-P10a · Character Archetype und Attribute/Effect Inspector integrieren · STU · P1 · GPL-10 · GPL-P10c · Inventory- und Equipment-Kompatibilitäts-Inspector entwickeln · STU · P1 · ANM-10 · ANM-P10a · Character Rig Designer mit semantischen Joints und Constraints erweitern

**Quellen (Audit-Stand):** [`tools/world_editor/workspaces/character/CharacterWorkspace.cpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/workspaces/character/CharacterWorkspace.cpp) · [`tools/world_editor/workspaces/character/CharacterPreview.cpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/workspaces/character/CharacterPreview.cpp) · [`game/src/player/PlayerSpawn.cpp`](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/player/PlayerSpawn.cpp) · [`game/src/movement/MovementConfig.cpp`](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/movement/MovementConfig.cpp)

**Status:** geplant; keine neue Implementierung oder Abnahme. Fachanalyse 06.12.2026 · Engine `b1d639714f68d0d472e1cf8e9c56786522a390ef` · Game `2abcee7e51987c221c7bb60c9b6f2874d54ce116` · beide Game/UI-Pins `4957f2de14a10a8a49c74bc18d77e3904e5375bf`. Dokumentation 07.12.2026. Vor Umsetzung erneut abgleichen.

`4395fa67-c77a-5881-bc93-edda9459e7d4` · `Novacore Studio` · `studio` · `STU-07` · `aaa-plan`
<!-- Nexus b20e5f5c-afd5-57cc-9348-6ec60a634477 | 2026-12-07T09:36:04.950Z | 2026-12-07T09:36:04.950Z -->

<a name="stu-46c2d39c"></a>

## STU · P1 | STU-07 · STU-P06b · First-/Third-Person Preview-Perspektiven auf gemeinsamen Rig- und Camera-Vertrag anbinden

**Offen** · Priorität `mid` · Stufe 38 · [03 · NovaCore Studio · Development-Liste](../reference/Entwicklung.md)

**Voraussetzungen**  [STU · STU-P06a · Character-Archetype-Assembly als gemeinsames Document und Editor Workflow integrieren](#stu-4395fa67) · [STU · STU-P04e · Viewport Service mit unabhängiger Camera und gültiger Input-Revision integrieren](#stu-c35f0efd) · [STU · #128 Grip-Offsets am Kandidaten prüfen](BASE.md#stu-d356f998) · [NEM · ANM-P07b · Nemisis Equipment-Presentation auf gemeinsame Grip-/Socket-Verträge umstellen](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/ANM.md#nem-001124b9) · [STU · ANM-P10a · Character Rig Designer mit semantischen Joints und Constraints erweitern](ANM.md#stu-b0b70845) · [STU · ANM-P10e · Gemeinsame Pose-, Skinning- und IK-Diagnostics im Character Workspace](ANM.md#stu-8a2346e1) · [STU · ANM-P10h · Studio-to-Game Rig-/Animation-Authoring-Acceptance durchführen](ANM.md#stu-e47c85dd) · [ENG · First-/Third-Person Rendering und Skinning-Presentation optimieren](../../engine/tasks/RND.md#eng-f7ba1998)

**Direkte Folgeaufgaben**  [STU · STU-P10e · Gemeinsame Studio Production Acceptance über tatsächliche Workflows durchführen](#stu-6b57d20b)

**Bestand / Quellcode:** Heute Character Orbit Preview, Sockets und GripProfile v1; kein allgemeiner First-Person Workspace. ANM-07 Equipment Consumer, ANM-10 Rig/Constraints und echte FP-Review bleiben zuständig.

**Technische Umsetzung:**

- [ ] Gemeinsame gameplayEyePosition/Presentation Camera und Mesh Visibility Subsets als Preview Parameter konsumieren <!-- 374245c5-93ba-5581-a2af-6528d24590c0 -->
- [ ] Hand-/Item-Sockets, Action phases, IK residuals und Clearance-Diagnostics aus ANM/PHY anzeigen <!-- d2b6bc75-6f0c-5f68-b744-38d30828516e -->
- [ ] Preview World mit First-/Third-Person Perspektivwechsel und gemeinsamer PoseRevision bereitstellen <!-- 019f8e66-3660-565f-bdb0-410bdd9fb497 -->
- [ ] Grip-Offset Save/Reopen gegen tatsächlichen Game-Consumer vergleichen; keine eigene Mount- oder IK-Lösung <!-- 01f8eeab-a7ea-5c1b-baf5-3f3610746ea2 -->
- [ ] Owner-Freigabe für Bildausschnitt, Hands/Item, Kameraverhalten und Movement-Presentation dokumentieren <!-- 9a5a0fa7-106f-5465-86d4-083ab42230f6 -->

**Abnahme:** STU-T26–27, T36: tatsächlicher Studio-to-Nemisis-Rig-Roundtrip, keine Mock-Pose.

**Abhängigkeiten:** STU · P1 · STU-07 · STU-P06a · Character-Archetype-Assembly als gemeinsames Document und Editor Workflow integrieren · STU · P1 · STU-04 · STU-P04e · Viewport Service mit unabhängiger Camera und gültiger Input-Revision integrieren · STU · P0 · #128 Grip-Offsets am Kandidaten prüfen · NEM · P1 · ANM-07 · ANM-P07b · Nemisis Equipment-Presentation auf gemeinsame Grip-/Socket-Verträge umstellen · STU · P1 · ANM-10 · ANM-P10a · Character Rig Designer mit semantischen Joints und Constraints erweitern · STU · P1 · ANM-10 · ANM-P10e · Gemeinsame Pose-, Skinning- und IK-Diagnostics im Character Workspace · STU · P1 · ANM-12 · ANM-P10h · Studio-to-Game Rig-/Animation-Authoring-Acceptance durchführen · ENG · P1 · RND-06 · First-/Third-Person Rendering und Skinning-Presentation optimieren

**Quellen (Audit-Stand):** [`tools/world_editor/workspaces/character/CharacterGrip.cpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/workspaces/character/CharacterGrip.cpp) · [`tools/world_editor/workspaces/character/CharacterGripInspector.cpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/workspaces/character/CharacterGripInspector.cpp) · [`tools/world_editor/workspaces/character/CharacterPreview.cpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/workspaces/character/CharacterPreview.cpp) · [`game/src/player/PlayerFirstPersonRig.cpp`](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/player/PlayerFirstPersonRig.cpp) · [`game/src/player/PlayerCameraRig.cpp`](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/player/PlayerCameraRig.cpp)

**Status:** geplant; keine neue Implementierung oder Abnahme. Fachanalyse 06.12.2026 · Engine `b1d639714f68d0d472e1cf8e9c56786522a390ef` · Game `2abcee7e51987c221c7bb60c9b6f2874d54ce116` · beide Game/UI-Pins `4957f2de14a10a8a49c74bc18d77e3904e5375bf`. Dokumentation 07.12.2026. Vor Umsetzung erneut abgleichen.

`46c2d39c-6286-5746-af4a-8eb23f75cbc0` · `Novacore Studio` · `studio` · `STU-07` · `aaa-plan`
<!-- Nexus e1eb423e-7e40-5052-b9ed-a42d62c0e02c | 2026-12-07T09:36:04.950Z | 2026-12-07T09:36:04.950Z -->

<a name="stu-3b66a4d5"></a>

## STU · P1 | STU-07 · STU-P06c · Character Preview auf gemeinsame GPU-Palette und CPU-Referenz integrieren

**Offen** · Priorität `mid` · Stufe 25 · [03 · NovaCore Studio · Development-Liste](../reference/Entwicklung.md)

**Voraussetzungen**  [STU · STU-P04d · Preview-Session- und Asset-Revision-Lifetime vereinheitlichen](#stu-1732e40b) · [ENG · ANM-P08a · Skinned PoseRevision, Palette Mapping und GPU-Fallback-Consumer härten](../../engine/tasks/ANM.md#eng-40870f5e) · [ENG · ANM-P08b · Pose Scratch, vorbereitete Indices und Dirty Subtree Evaluation benchmarken](../../engine/tasks/ANM.md#eng-2dd29127) · [ENG · First-/Third-Person Rendering und Skinning-Presentation optimieren](../../engine/tasks/RND.md#eng-f7ba1998) · [STU · ANM-P10e · Gemeinsame Pose-, Skinning- und IK-Diagnostics im Character Workspace](ANM.md#stu-8a2346e1)

**Direkte Folgeaufgaben**  [STU · STU-P10e · Gemeinsame Studio Production Acceptance über tatsächliche Workflows durchführen](#stu-6b57d20b)

**Bestand / Quellcode:** CharacterPreview::updateMesh nutzt skinGltfMesh und dynamic vertices, genau ein Skin; Game besitzt GPU-palette Consumer. ANM-08/RND-06 bleiben Owner.

**Technische Umsetzung:**

- [ ] Preview source/skin/clip/camera und deform hash als CPU-Referenz erfassen <!-- b109e630-d41b-54ed-8118-d8e76f9910db -->
- [ ] Shared PoseRevision und Palette Mapping aus ANM-08 mit Renderer Resource Handle konsumieren <!-- c7483ce4-8091-5581-8e9e-bb1eda17fb49 -->
- [ ] CPU fallback und GPU capability explicit anzeigen, Single-/Multi-Skin Grenze nicht still aufheben <!-- 1c7e6d5b-dd10-5540-9c36-0022c7b014d9 -->
- [ ] Bind pose, scrub, joint drag, pause/resume und suspend/restore bei identischer Revision vergleichen <!-- 7622928d-5ea3-5626-a258-e05287b6868a -->
- [ ] CPU-/GPU-Timing, vertex updates, numerical/visual parity und memory soak messen <!-- e179200e-caf2-5bfe-9f58-bd9ee8281ba4 -->

**Abnahme:** STU-T24, T27–28, T36: echter gemeinsamer Skinning Consumer, CPU-Referenz bleibt erhalten.

**Abhängigkeiten:** STU · P1 · STU-04 · STU-P04d · Preview-Session- und Asset-Revision-Lifetime vereinheitlichen · ENG · P1 · ANM-08 · ANM-P08a · Skinned PoseRevision, Palette Mapping und GPU-Fallback-Consumer härten · ENG · P1 · ANM-08 · ANM-P08b · Pose Scratch, vorbereitete Indices und Dirty Subtree Evaluation benchmarken · ENG · P1 · RND-06 · First-/Third-Person Rendering und Skinning-Presentation optimieren · STU · P1 · ANM-10 · ANM-P10e · Gemeinsame Pose-, Skinning- und IK-Diagnostics im Character Workspace

**Quellen (Audit-Stand):** [`tools/world_editor/workspaces/character/CharacterPreview.cpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/workspaces/character/CharacterPreview.cpp) · [`engine/include/novacore/render/Renderer.hpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/include/novacore/render/Renderer.hpp) · [`game/src/player/PlayerSkeletalAnimator.cpp`](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/player/PlayerSkeletalAnimator.cpp)

**Status:** geplant; keine neue Implementierung oder Abnahme. Fachanalyse 06.12.2026 · Engine `b1d639714f68d0d472e1cf8e9c56786522a390ef` · Game `2abcee7e51987c221c7bb60c9b6f2874d54ce116` · beide Game/UI-Pins `4957f2de14a10a8a49c74bc18d77e3904e5375bf`. Dokumentation 07.12.2026. Vor Umsetzung erneut abgleichen.

`3b66a4d5-4043-5ebb-bc8d-6e7405371044` · `Novacore Studio` · `studio` · `STU-07` · `aaa-plan`
<!-- Nexus e5ac0430-52ad-550a-b18b-5faf584add56 | 2026-12-07T09:36:04.950Z | 2026-12-07T09:36:04.950Z -->

<a name="stu-c3d984be"></a>

## STU · P1 | STU-08 · STU-P07a · Wiederverwendbaren typisierten Studio Graph Canvas entwickeln

**Offen** · Priorität `mid` · Stufe 15 · [03 · NovaCore Studio · Development-Liste](../reference/Entwicklung.md)

**Voraussetzungen**  [STU · STU-P02f · Typisierte Editor Commands und generische Transaktionen entwickeln](#stu-cbb189ab) · [STU · STU-P03c · Studio Component Library und konsistente Design Tokens auf ImGui aufbauen](#stu-3e298029) · [STU · STU-P03d · Typisierten Property Editor an CORE Reflection und Document Commands anbinden](#stu-4445964b) · [ENG · CORE-P09a · Stabile Component Schema IDs und Property Reflection Registry entwickeln](../../engine/tasks/CORE.md#eng-52df5ff5)

**Direkte Folgeaufgaben**  [STU · ANM-P10d · Animation Graph, Blend Space und Retarget Preview in bestehenden Views integrieren](ANM.md#stu-2dd18a4b) · [STU · STU-P08c · Begrenzten Material-/Shader-Graph als Research-Consumer authoren](#stu-965926c3) · [STU · STU-P10d · Agent-freundliche CLI- und Validation-Schnittstellen aus gemeinsamen Services bereitstellen](#stu-7f6e914f)

**Bestand / Quellcode:** Animation Timeline existiert, kein allgemeiner Node-Editor. ANM/GPL/RND/AUD besitzen fachliche Graph-/Definitionsverträge. Keine generische Graph-Execution im UI.

**Technische Umsetzung:**

- [ ] Stable Node/Port/Edge IDs, GraphDocument adapter, selection, pan/zoom, search und viewport clipping definieren <!-- c1a2efaf-d5a3-5ed6-bf64-4fb92f21c146 -->
- [ ] Typed ports, connect/disconnect, multi-select, copy/paste und Command History über gemeinsamen Service <!-- 84f8db87-79dd-57db-af1a-78a288089e68 -->
- [ ] GraphCompiler-Adapter liefert fachliche Validation, cycles je Domäne, diagnostics und runtime node identity <!-- 4bb05de1-15fc-5257-b118-795ebd2edd11 -->
- [ ] ANM-Graph als erster Consumer; GPL/Material/Audio nur auf jeweiligen freigegebenen Schemas <!-- 04eacdbb-fa71-537d-bf58-4b3f17c3cb85 -->
- [ ] 50/250/1000/5000 synthetische Nodes, invalid edges, undo/redo und save/reopen testen <!-- 7347b648-e16e-59b6-8a77-b5c30e4da6eb -->

**Abnahme:** STU-T28–31, T36: UI ist Authoring und Debugging, keine zweite Graph Runtime.

**Abhängigkeiten:** STU · P1 · STU-02 · STU-P02f · Typisierte Editor Commands und generische Transaktionen entwickeln · STU · P1 · STU-03 · STU-P03c · Studio Component Library und konsistente Design Tokens auf ImGui aufbauen · STU · P1 · STU-03 · STU-P03d · Typisierten Property Editor an CORE Reflection und Document Commands anbinden · ENG · P1 · CORE-08 · CORE-P09a · Stabile Component Schema IDs und Property Reflection Registry entwickeln

**Quellen (Audit-Stand):** [`tools/world_editor/workspaces/character/CharacterTimeline.cpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/workspaces/character/CharacterTimeline.cpp) · [`tools/world_editor/ui/studio/StudioPanels.cpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/ui/studio/StudioPanels.cpp)

**Status:** geplant; keine neue Implementierung oder Abnahme. Fachanalyse 06.12.2026 · Engine `b1d639714f68d0d472e1cf8e9c56786522a390ef` · Game `2abcee7e51987c221c7bb60c9b6f2874d54ce116` · beide Game/UI-Pins `4957f2de14a10a8a49c74bc18d77e3904e5375bf`. Dokumentation 07.12.2026. Vor Umsetzung erneut abgleichen.

`c3d984be-f205-55da-bf45-ec1678ee6665` · `Novacore Studio` · `studio` · `STU-08` · `aaa-plan`
<!-- Nexus 20eb6f8f-8f77-5caa-82cb-6c3406a53286 | 2026-12-07T09:36:04.950Z | 2026-12-07T09:36:04.950Z -->

<a name="stu-890f43f9"></a>

## STU · P1 | STU-08 · STU-P07b · Gemeinsame Timeline- und Track-Editor-Komponenten entwickeln

**Offen** · Priorität `mid` · Stufe 14 · [03 · NovaCore Studio · Development-Liste](../reference/Entwicklung.md)

**Voraussetzungen**  [STU · STU-P02f · Typisierte Editor Commands und generische Transaktionen entwickeln](#stu-cbb189ab) · [STU · STU-P03c · Studio Component Library und konsistente Design Tokens auf ImGui aufbauen](#stu-3e298029)

**Direkte Folgeaufgaben**  [STU · ANM-P10b · Persistente Pose Library, Clip Timeline und Sync-/Event-Marker authoren](ANM.md#stu-068e3554) · [STU · STU-P10e · Gemeinsame Studio Production Acceptance über tatsächliche Workflows durchführen](#stu-6b57d20b)

**Bestand / Quellcode:** CharacterTimeline: echte imported tracks, Play/Pause/Loop/Scrub, list clipper; noch kein allgemeines persistentes Keyframe Editing. ANM-P10b bleibt fachlicher Owner.

**Technische Umsetzung:**

- [ ] Zeitbasis, track/key/marker IDs und read-only vs. authored tracks definieren <!-- 512f1c59-d0a6-5356-9e77-462f251d2982 -->
- [ ] Zoom/pan, range selection, snap, scrub, play transport und virtualized rows vereinheitlichen <!-- 27ef9d1d-d6f3-527f-9a62-a45fb8d32589 -->
- [ ] Keyframe edit über generische Command transaction; ANM interpolation/marker validation verwenden <!-- 020af3c5-febe-5a7e-8a2f-0b50972d875a -->
- [ ] Große Key Counts per visible time range begrenzen; Runtime trace timelines read-only unterstützen <!-- ac19fecc-8bb5-585d-bf8f-44494134b3f1 -->
- [ ] Imported clip bleibt immutable, authored Pose/Clip save/reopen und cancellation gegen ANM-Runtime testen <!-- bdaef860-4ff3-594c-b4d3-3c96e8a8e15d -->

**Abnahme:** STU-T10, T27–28: echte persistente Timeline über ANM-Schema; kein direkter Source-Clip-Overwrite.

**Abhängigkeiten:** STU · P1 · STU-02 · STU-P02f · Typisierte Editor Commands und generische Transaktionen entwickeln · STU · P1 · STU-03 · STU-P03c · Studio Component Library und konsistente Design Tokens auf ImGui aufbauen

**Quellen (Audit-Stand):** [`tools/world_editor/workspaces/character/CharacterTimeline.cpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/workspaces/character/CharacterTimeline.cpp) · [`tools/world_editor/workspaces/character/CharacterPreview.cpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/workspaces/character/CharacterPreview.cpp)

**Status:** geplant; keine neue Implementierung oder Abnahme. Fachanalyse 06.12.2026 · Engine `b1d639714f68d0d472e1cf8e9c56786522a390ef` · Game `2abcee7e51987c221c7bb60c9b6f2874d54ce116` · beide Game/UI-Pins `4957f2de14a10a8a49c74bc18d77e3904e5375bf`. Dokumentation 07.12.2026. Vor Umsetzung erneut abgleichen.

`890f43f9-dda4-59d8-9a33-b931aa885c93` · `Novacore Studio` · `studio` · `STU-08` · `aaa-plan`
<!-- Nexus 26d7c7a0-852d-5f2b-91af-f97ee03c8482 | 2026-12-07T09:36:04.950Z | 2026-12-07T09:36:04.950Z -->

<a name="stu-ecd7e21b"></a>

## STU · P1 | STU-09 · STU-P08a · Persistenten parameterbasierten Material-Instance-Editor integrieren

**Offen** · Priorität `mid` · Stufe 15 · [03 · NovaCore Studio · Development-Liste](../reference/Entwicklung.md)

**Voraussetzungen**  [STU · STU-P03d · Typisierten Property Editor an CORE Reflection und Document Commands anbinden](#stu-4445964b) · [ENG · STU-P04b · Backendneutrale Offscreen Preview Render Targets als RND-Consumer bereitstellen](../../engine/tasks/STU.md#eng-04ea9a16) · [ENG · Lineares HDR und gemeinsame PBR-Materialverträge schaffen](../../engine/tasks/RND.md#eng-751ff853) · [ENG · Material-/Shader-Asset-Cook und Surface-Type-Referenzen definieren](../../engine/tasks/AST.md#eng-89dd22b8) · [ENG · AST-P03 · Shared Geometry ohne Material-/Tiling-Kopien](../../engine/tasks/AST.md#eng-aff4cbc1) · [STU · Renderer-Diagnostik und Authoring in bestehende Studio-Views integrieren](RND.md#stu-e064ae8e)

**Direkte Folgeaufgaben**  [STU · STU-P08c · Begrenzten Material-/Shader-Graph als Research-Consumer authoren](#stu-965926c3) · [STU · STU-P10e · Gemeinsame Studio Production Acceptance über tatsächliche Workflows durchführen](#stu-6b57d20b)

**Bestand / Quellcode:** StudioShading wirkt auf Preview State (Lit/BaseColor/Normals, Sun, maps, shadows); WorldSurface Texture Overrides vorhanden. Keine allgemeine persistente Material Instance UI.

**Technische Umsetzung:**

- [ ] RND/AST MaterialDefinition, Texture references und ParameterSchema aus bestehenden Tasks konsumieren <!-- 73793f7f-2912-5957-8f8c-2d71bb2861d5 -->
- [ ] Property Editor für tatsächlich unterstützte BaseColor, Normal, Metallic/Roughness, emissive und UV parameters <!-- b820295c-88d0-5c4f-8be9-ca2ceacf33c6 -->
- [ ] Offscreen Sphere/Asset-Preview mit gemeinsamem PBR shader, Environment Profile und Fehlerstatus <!-- 108aa1eb-3bd1-5af5-a7c1-dbd20b66886e -->
- [ ] Shared Geometry/Material Instance getrennt halten; Preview-only shading nicht unbemerkt persistieren <!-- fe13d440-0c3e-537f-a2cb-5f0d20576579 -->
- [ ] Save/Reopen/Cook und tatsächliches Nemisis Material-/World-Render-Ergebnis vergleichen <!-- 7031934b-8bb2-587d-9e3f-9c49ff9960f9 -->

**Abnahme:** STU-T29, T36: gültiger persistenter Parameter erreicht tatsächlichen Shader; RND/AST besitzen Fachsystem.

**Abhängigkeiten:** STU · P1 · STU-03 · STU-P03d · Typisierten Property Editor an CORE Reflection und Document Commands anbinden · ENG · P1 · STU-04 · STU-P04b · Backendneutrale Offscreen Preview Render Targets als RND-Consumer bereitstellen · ENG · P1 · RND-04 · Lineares HDR und gemeinsame PBR-Materialverträge schaffen · ENG · P1 · AST-05 · Material-/Shader-Asset-Cook und Surface-Type-Referenzen definieren · ENG · P0 · AST-02 · AST-P03 · Shared Geometry ohne Material-/Tiling-Kopien · STU · P2 · RND-08 · Renderer-Diagnostik und Authoring in bestehende Studio-Views integrieren

**Quellen (Audit-Stand):** [`tools/world_editor/ui/studio/StudioShading.cpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/ui/studio/StudioShading.cpp) · [`tools/world_editor/ui/studio/StudioPanels.cpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/ui/studio/StudioPanels.cpp) · [`engine/src/assets/WorldSurface.cpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/assets/WorldSurface.cpp)

**Status:** geplant; keine neue Implementierung oder Abnahme. Fachanalyse 06.12.2026 · Engine `b1d639714f68d0d472e1cf8e9c56786522a390ef` · Game `2abcee7e51987c221c7bb60c9b6f2874d54ce116` · beide Game/UI-Pins `4957f2de14a10a8a49c74bc18d77e3904e5375bf`. Dokumentation 07.12.2026. Vor Umsetzung erneut abgleichen.

`ecd7e21b-2e7a-55f7-b705-f2aa186ed95e` · `Novacore Studio` · `studio` · `STU-09` · `aaa-plan`
<!-- Nexus 0e49ba11-132f-527c-a699-f5cf88665a41 | 2026-12-07T09:36:04.950Z | 2026-12-07T09:36:04.950Z -->

<a name="stu-965926c3"></a>

## STU · P2 | STU-09 · STU-P08c · Begrenzten Material-/Shader-Graph als Research-Consumer authoren

**Offen** · Priorität `low` · Stufe 16 · [03 · NovaCore Studio · Development-Liste](../reference/Entwicklung.md)

**Voraussetzungen**  [STU · STU-P07a · Wiederverwendbaren typisierten Studio Graph Canvas entwickeln](#stu-c3d984be) · [STU · STU-P08a · Persistenten parameterbasierten Material-Instance-Editor integrieren](#stu-ecd7e21b) · [ENG · STU-P08b · Shader Authoring Compile-/Reflection-/Last-Known-Good-Vertrag pilotieren](../../engine/tasks/STU.md#eng-112c2eae)

**Bestand / Quellcode:** Gemeinsamer GraphCanvas und parameterbasierter Material Editor sind vorgelagert. Kein unbeschränkter Shader Graph beschlossen.

**Technische Umsetzung:**

- [ ] Kleine freigegebene Node Library aus echtem Shader Compile-Vertrag auswählen <!-- b8bbf761-3f85-51cb-8dae-d20b82bd4700 -->
- [ ] Port-/Type-Validation und Compile Errors im Graph Canvas darstellen <!-- 113d75c3-5d1d-51bb-b8a2-be16f902dfb3 -->
- [ ] Compile/Preview als cancellable Candidate; last-known-good Material anzeigen <!-- 17168238-41cf-59cc-8e64-809369fd5d83 -->
- [ ] Graph Undo/Redo, revisioned source und cook result testen <!-- 7d573cf2-231e-5217-9844-a80ee41f45b6 -->
- [ ] Material-/GPU-Qualität und Variantenkosten dokumentieren; Erweiterung nur nach Review <!-- e3092630-9110-57c0-b0cf-bec85da00a1b -->

**Abnahme:** STU-T29–30: evaluierter Slice ohne produktive Zusage eines universellen Graphs.

**Abhängigkeiten:** STU · P1 · STU-08 · STU-P07a · Wiederverwendbaren typisierten Studio Graph Canvas entwickeln · STU · P1 · STU-09 · STU-P08a · Persistenten parameterbasierten Material-Instance-Editor integrieren · ENG · P2 · STU-09 · STU-P08b · Shader Authoring Compile-/Reflection-/Last-Known-Good-Vertrag pilotieren

**Quellen (Audit-Stand):** [`tools/world_editor/ui/studio/StudioShading.cpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/ui/studio/StudioShading.cpp) · [`cmake/Shaders.cmake`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/cmake/Shaders.cmake)

**Status:** geplant; keine neue Implementierung oder Abnahme. Fachanalyse 06.12.2026 · Engine `b1d639714f68d0d472e1cf8e9c56786522a390ef` · Game `2abcee7e51987c221c7bb60c9b6f2874d54ce116` · beide Game/UI-Pins `4957f2de14a10a8a49c74bc18d77e3904e5375bf`. Dokumentation 07.12.2026. Vor Umsetzung erneut abgleichen.

`965926c3-116f-5546-891b-1cc02fe39f56` · `Novacore Studio` · `studio` · `STU-09` · `aaa-plan`
<!-- Nexus c2f7e272-8b01-5a21-91e3-507cf1e67dc5 | 2026-12-07T09:36:04.950Z | 2026-12-07T09:36:04.950Z -->

<a name="stu-706e3e52"></a>

## STU · P2 | STU-09 · STU-P08e · UI Document Preview und typed RML/RCSS Authoring als Game-Consumer entwickeln

**Offen** · Priorität `low` · Stufe 36 · [03 · NovaCore Studio · Development-Liste](../reference/Entwicklung.md)

**Voraussetzungen**  [STU · STU-P03d · Typisierten Property Editor an CORE Reflection und Document Commands anbinden](#stu-4445964b) · [STU · STU-P04e · Viewport Service mit unabhängiger Camera und gültiger Input-Revision integrieren](#stu-c35f0efd) · [NEM · STU-P08d · Einen realen Nemisis-Screen über vorhandenen RmlUi-Consumer migrieren](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/STU.md#nem-e9266f5d)

**Bestand / Quellcode:** Planned Workspaces nennt UI & Menu Editor. Game besitzt optionalen RmlUi Showcase und echte UI Geometry API; Studio ImGui bleibt getrennt.

**Technische Umsetzung:**

- [ ] UI Document references, RML/RCSS structure, styles, assets, actions und typed bindings in Document Manager integrieren <!-- 4fd54834-186d-5c5d-9bdf-0ac594d065eb -->
- [ ] Tatsächlichen RmlUi-Consumer in Offscreen Preview mit definiertem ViewModel und zulässigen actions starten <!-- 7b2a365f-9e25-554a-a1b9-05df7405bd74 -->
- [ ] Supported/unsupported shader effects, layout, assets, focus, reduced motion und locale errors anzeigen <!-- 2bc06cf0-50de-5360-a812-b821ed60bfef -->
- [ ] Preview resolution 720p/1080p/1440p/ultrawide/4K und input mapping testen <!-- 9ae8327c-2a94-50c8-883d-cbafadb15523 -->
- [ ] Save/reopen/cook und realen Game-Screen-Roundtrip belegen; kein Ersatz durch ImGui-Mock-HUD <!-- 22c90f0c-57e4-5979-a894-3014817318ff -->

**Abnahme:** STU-T32, T36: ein reales UI-Dokument in Studio und Game, getrennte UI Frameworks.

**Abhängigkeiten:** STU · P1 · STU-03 · STU-P03d · Typisierten Property Editor an CORE Reflection und Document Commands anbinden · STU · P1 · STU-04 · STU-P04e · Viewport Service mit unabhängiger Camera und gültiger Input-Revision integrieren · NEM · P1 · STU-09 · STU-P08d · Einen realen Nemisis-Screen über vorhandenen RmlUi-Consumer migrieren

**Quellen (Audit-Stand):** [`cmake/RmlUi.cmake`](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/cmake/RmlUi.cmake) · [`docs/ui/UI_DESIGN_SYSTEM.md`](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/docs/ui/UI_DESIGN_SYSTEM.md) · [`game/src/ui/RmlRenderBridge.cpp`](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/ui/RmlRenderBridge.cpp) · [`tools/world_editor/ui/studio/StudioUi.cpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/ui/studio/StudioUi.cpp)

**Status:** geplant; keine neue Implementierung oder Abnahme. Fachanalyse 06.12.2026 · Engine `b1d639714f68d0d472e1cf8e9c56786522a390ef` · Game `2abcee7e51987c221c7bb60c9b6f2874d54ce116` · beide Game/UI-Pins `4957f2de14a10a8a49c74bc18d77e3904e5375bf`. Dokumentation 07.12.2026. Vor Umsetzung erneut abgleichen.

`706e3e52-565b-5787-8c36-c338eb39bdf2` · `Novacore Studio` · `studio` · `STU-09` · `aaa-plan`
<!-- Nexus b9f2721f-d8b9-5621-949b-826ece5a9e5a | 2026-12-07T09:36:04.950Z | 2026-12-07T09:36:04.950Z -->

<a name="stu-fc29c453"></a>

## STU · P1 | STU-10 · STU-P09a · Workspace-unabhängigen Diagnostics Capture und Source-Identität integrieren

**Offen** · Priorität `mid` · Stufe 13 · [03 · NovaCore Studio · Development-Liste](../reference/Entwicklung.md)

**Voraussetzungen**  [STU · STU-P02d · EditorApplication in Lifecycle und spezialisierte Services extrahieren](#stu-eacf4150) · [ENG · CORE-P10b · Gemeinsame Trace-/Metrics-API und CPU Critical Path messen](../../engine/tasks/CORE.md#eng-1fb8628e) · [ENG · CORE-P10c · Strukturierte Logs, Error-Kategorien und bounded Sinks entwickeln](../../engine/tasks/CORE.md#eng-40169011) · [STU · CORE-P10e · Memory Inspector, Job Timeline und System Graph in Diagnostics integrieren](CORE.md#stu-5efcc7e3) · [STU · Renderer-Diagnostik und Authoring in bestehende Studio-Views integrieren](RND.md#stu-e064ae8e)

**Direkte Folgeaufgaben**  [STU · STU-P09b · Gemeinsamen Laboratory Fixture Runner und Trace-Navigation integrieren](#stu-a2d46810)

**Bestand / Quellcode:** DiagnosticsWorkspaceState besitzt 180 frameIntervals; observeSubmission läuft in Diagnostics View. CPU/GPU/Residency und project/device real, aber keine kontinuierliche allgemeine Profiling-Aufzeichnung.

**Technische Umsetzung:**

- [ ] CORE Trace-/Metrics-API unabhängig von sichtbarem Workspace abonnieren <!-- 344d52f4-8c15-59ba-9e52-61fa27580b9b -->
- [ ] Process/World/Match/Frame/Tick/Revision/Device als Source Namespace und Sample-validity führen <!-- 855a666a-e037-55d4-9400-b85b73baac34 -->
- [ ] Bounded Ring-/Export-Buffer, pause view vs. stop capture und unavailable state unterscheiden <!-- d41de526-e70d-5b38-a930-35c8a207327d -->
- [ ] Studio Renderer und externes Game/Server nicht als dieselbe Messreihe mischen <!-- aeeb2340-f2bf-5b47-a67f-75a9393f8b4d -->
- [ ] World/Character→Diagnostics Wechsel, delayed GPU timestamps und trace export gegen reale Logs prüfen <!-- 72aa7804-be46-5192-9408-392e063e1651 -->

**Abnahme:** STU-T25, T36: echte vergleichbare traces mit Source Identity, keine Mock-Metriken.

**Abhängigkeiten:** STU · P1 · STU-02 · STU-P02d · EditorApplication in Lifecycle und spezialisierte Services extrahieren · ENG · P1 · CORE-10 · CORE-P10b · Gemeinsame Trace-/Metrics-API und CPU Critical Path messen · ENG · P1 · CORE-10 · CORE-P10c · Strukturierte Logs, Error-Kategorien und bounded Sinks entwickeln · STU · P1 · CORE-10 · CORE-P10e · Memory Inspector, Job Timeline und System Graph in Diagnostics integrieren · STU · P2 · RND-08 · Renderer-Diagnostik und Authoring in bestehende Studio-Views integrieren

**Quellen (Audit-Stand):** [`tools/world_editor/workspaces/diagnostics/DiagnosticsWorkspace.cpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/workspaces/diagnostics/DiagnosticsWorkspace.cpp) · [`tools/world_editor/workspaces/diagnostics/DiagnosticsWorkspace.hpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/workspaces/diagnostics/DiagnosticsWorkspace.hpp) · [`tools/world_editor/app/EditorApplication.cpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/app/EditorApplication.cpp)

**Status:** geplant; keine neue Implementierung oder Abnahme. Fachanalyse 06.12.2026 · Engine `b1d639714f68d0d472e1cf8e9c56786522a390ef` · Game `2abcee7e51987c221c7bb60c9b6f2874d54ce116` · beide Game/UI-Pins `4957f2de14a10a8a49c74bc18d77e3904e5375bf`. Dokumentation 07.12.2026. Vor Umsetzung erneut abgleichen.

`fc29c453-9325-56dc-9186-fb07b9619899` · `Novacore Studio` · `studio` · `STU-10` · `aaa-plan`
<!-- Nexus f2cf63f3-ed48-5668-8b4e-e478b93ebffe | 2026-12-07T09:36:04.950Z | 2026-12-07T09:36:04.950Z -->

<a name="stu-a2d46810"></a>

## STU · P1 | STU-10 · STU-P09b · Gemeinsamen Laboratory Fixture Runner und Trace-Navigation integrieren

**Offen** · Priorität `mid` · Stufe 37 · [03 · NovaCore Studio · Development-Liste](../reference/Entwicklung.md)

**Voraussetzungen**  [STU · STU-P09a · Workspace-unabhängigen Diagnostics Capture und Source-Identität integrieren](#stu-fc29c453) · [STU · STU-P04f · Isolierte Preview Worlds und gemeinsame Simulation-Lifecycle etablieren](#stu-95292489) · [STU · PHY-P10b · Physics Inspector, Collision Authoring und Debug Draw in vorhandene Views integrieren](PHY.md#stu-f1c84b48) · [STU · MOV-P10b · Movement Laboratory, Replay Timeline und Profile A/B in Diagnostics](MOV.md#stu-cbbad4f3) · [STU · NET-P10b · Network Diagnostics und Command-/Baseline-Timeline in Studio](NET.md#stu-7a762ebb) · [STU · Historical Gameplay-Pose-/Collision-Overlay im Character/Diagnostics Workspace](NET.md#stu-ffeb98e5) · [STU · SRV-P09c · Server Inspector und Local Host Launcher in Diagnostics integrieren](SRV.md#stu-56530bf8) · [STU · CORE-P10e · Memory Inspector, Job Timeline und System Graph in Diagnostics integrieren](CORE.md#stu-5efcc7e3)

**Direkte Folgeaufgaben**  [STU · STU-P10e · Gemeinsame Studio Production Acceptance über tatsächliche Workflows durchführen](#stu-6b57d20b)

**Bestand / Quellcode:** MOV-Lab, PHY Inspector, NET/SRV Diagnostics und AUD Diagnostics sind bereits fachlich geplant. STU organisiert Ausführung und gemeinsame Ansicht statt zweiter Simulation.

**Technische Umsetzung:**

- [ ] Fixture ID, World/Profile/Build Revision, input sequence und expected invariants registrieren <!-- cf4c310f-3fe1-5adb-8154-40ca9f87af99 -->
- [ ] Headless Replay oder isolierte Preview über tatsächlichen Fachsystem-Consumer starten <!-- e43cd31d-8aa4-5217-8fb8-41ffd4664e0c -->
- [ ] Gemeinsame Run/Stop/Step/Compare/Export UI mit tatsächlichem Status und Cancellation <!-- f49cdc8d-c44a-56f7-91ba-c0dd8480e9ae -->
- [ ] First divergence, contact/ability/prediction events und resource trace zeitlich korrelieren <!-- 9ba78e1d-05bb-5756-9dda-fcfcf6bf4d11 -->
- [ ] Je ein Movement-, Physics- und Multiplayer-Problem mit reproduzierbarer Fixture und Nachweis diagnostizieren <!-- 35b6c81c-0d25-5594-b4c9-a3cb2daa3bc6 -->

**Abnahme:** STU-T31, T35–36: gemeinsame Laboratory Infrastruktur, Fachsimulationen bleiben kanonisch.

**Abhängigkeiten:** STU · P1 · STU-10 · STU-P09a · Workspace-unabhängigen Diagnostics Capture und Source-Identität integrieren · STU · P1 · STU-04 · STU-P04f · Isolierte Preview Worlds und gemeinsame Simulation-Lifecycle etablieren · STU · P1 · PHY-10 · PHY-P10b · Physics Inspector, Collision Authoring und Debug Draw in vorhandene Views integrieren · STU · P1 · MOV-10 · MOV-P10b · Movement Laboratory, Replay Timeline und Profile A/B in Diagnostics · STU · P1 · NET-11 · NET-P10b · Network Diagnostics und Command-/Baseline-Timeline in Studio · STU · P1 · NET-11 · Historical Gameplay-Pose-/Collision-Overlay im Character/Diagnostics Workspace · STU · P1 · SRV-11 · SRV-P09c · Server Inspector und Local Host Launcher in Diagnostics integrieren · STU · P1 · CORE-10 · CORE-P10e · Memory Inspector, Job Timeline und System Graph in Diagnostics integrieren

**Quellen (Audit-Stand):** [`tools/world_editor/workspaces/diagnostics/DiagnosticsWorkspace.cpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/workspaces/diagnostics/DiagnosticsWorkspace.cpp) · [`tests/editor_native_roundtrip.py`](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/tests/editor_native_roundtrip.py) · [`tools/studio/Run-StudioValidation.py`](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/tools/studio/Run-StudioValidation.py)

**Status:** geplant; keine neue Implementierung oder Abnahme. Fachanalyse 06.12.2026 · Engine `b1d639714f68d0d472e1cf8e9c56786522a390ef` · Game `2abcee7e51987c221c7bb60c9b6f2874d54ce116` · beide Game/UI-Pins `4957f2de14a10a8a49c74bc18d77e3904e5375bf`. Dokumentation 07.12.2026. Vor Umsetzung erneut abgleichen.

`a2d46810-22c7-5f40-8aeb-f2b4a96dc373` · `Novacore Studio` · `studio` · `STU-10` · `aaa-plan`
<!-- Nexus 08750c4e-aefd-567b-abd6-9c3fe9155070 | 2026-12-07T09:36:04.950Z | 2026-12-07T09:36:04.950Z -->

<a name="stu-aea6faca"></a>

## STU · P1 | STU-11 · STU-P10a · Versionierte Playtest Sessions und Preview-Snapshot Consumer organisieren

**Offen** · Priorität `mid` · Stufe 20 · [03 · NovaCore Studio · Development-Liste](../reference/Entwicklung.md)

**Voraussetzungen**  [STU · STU-P02c · Expliziten Stop-/Detach- und Exit-Vertrag für externe Playtests entwickeln](#stu-805d50cc) · [STU · STU-P02e · Gemeinsamen EditorDocumentManager und stabile Document-Identitäten bereitstellen](#stu-dc5f94ce) · [NEM · STU-P02g · Game Playtest Admission mit Build-/World-/Manifest-Handshake absichern](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/STU.md#nem-9704e6a4) · [STU · WLD-P10a · Abgestufte World Validation und Preview Snapshot Playtest bereitstellen](WLD.md#stu-1bc03887)

**Direkte Folgeaufgaben**  [STU · STU-P10d · Agent-freundliche CLI- und Validation-Schnittstellen aus gemeinsamen Services bereitstellen](#stu-7f6e914f) · [STU · STU-P10e · Gemeinsame Studio Production Acceptance über tatsächliche Workflows durchführen](#stu-6b57d20b)

**Bestand / Quellcode:** Externer Play Map über SDL process ist real; WLD-10a validierter Preview Snapshot vorgesehen. Embedded PIE erst nach isolierter Preview Runtime.

**Technische Umsetzung:**

- [ ] PlaytestSessionDescriptor mit Project, Build, World, Gameplay Manifest, mode und ownership erfassen <!-- 1f167638-3eb3-58a5-8bae-f20ec637feff -->
- [ ] Saved Map und validierte temporäre Arbeitskopie mit WLD-10a nutzen, source nie heimlich überschreiben <!-- c54bc046-7289-5998-8960-49a34bc3caa3 -->
- [ ] Handshake und Admission aus Game Consumer prüfen, Log/Exit/Health in UI anzeigen <!-- 1d6627f2-3646-5dab-8bc4-93ca5f8d806d -->
- [ ] Session-scoped working paths, user settings und cleanup kontrollieren <!-- 5d2c41c1-6e16-5044-b07b-4cd2434adcfd -->
- [ ] Save/dirty conflict, fail/cancel/stop/detach sowie reproducible reopen/test nachweisen <!-- 0b5f326f-8e47-5370-827e-e3c05b627a39 -->

**Abnahme:** STU-T05, T34–36: externer stabiler Playtest vor allgemeinem Embedded PIE.

**Abhängigkeiten:** STU · P0 · STU-01 · STU-P02c · Expliziten Stop-/Detach- und Exit-Vertrag für externe Playtests entwickeln · STU · P1 · STU-02 · STU-P02e · Gemeinsamen EditorDocumentManager und stabile Document-Identitäten bereitstellen · NEM · P0 · STU-11 · STU-P02g · Game Playtest Admission mit Build-/World-/Manifest-Handshake absichern · STU · P0 · WLD-10 · WLD-P10a · Abgestufte World Validation und Preview Snapshot Playtest bereitstellen

**Quellen (Audit-Stand):** [`tools/world_editor/project/PlaytestLaunch.cpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/project/PlaytestLaunch.cpp) · [`tools/world_editor/platform/EditorPlatform.cpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/platform/EditorPlatform.cpp) · [`tools/Launch-WorldEditor.ps1`](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/tools/Launch-WorldEditor.ps1)

**Status:** geplant; keine neue Implementierung oder Abnahme. Fachanalyse 06.12.2026 · Engine `b1d639714f68d0d472e1cf8e9c56786522a390ef` · Game `2abcee7e51987c221c7bb60c9b6f2874d54ce116` · beide Game/UI-Pins `4957f2de14a10a8a49c74bc18d77e3904e5375bf`. Dokumentation 07.12.2026. Vor Umsetzung erneut abgleichen.

`aea6faca-c61b-5e08-a2e5-fa37bf2ee30f` · `Novacore Studio` · `studio` · `STU-11` · `aaa-plan`
<!-- Nexus 16c27279-eecf-50f3-b5af-d32fa27884e3 | 2026-12-07T09:36:04.950Z | 2026-12-07T09:36:04.950Z -->

<a name="stu-c55645ae"></a>

## STU · P1 | STU-11 · STU-P10b · Versionierten Project Service und explizite Pfad-/Build-Kontexte entwickeln

**Offen** · Priorität `mid` · Stufe 12 · [03 · NovaCore Studio · Development-Liste](../reference/Entwicklung.md)

**Voraussetzungen**  [STU · STU-P01c · Studio Capability- und Revisions-Preflight vor Authoring ergänzen](#stu-1d0b022a) · [STU · STU-P02e · Gemeinsamen EditorDocumentManager und stabile Document-Identitäten bereitstellen](#stu-dc5f94ce) · [STU · STU-P02b · Native Dialog Requests und Cancellation an Document-Lifetime binden](#stu-14473a58) · [HQ · Revisionsregister vor Consumer-Test aktualisieren](../../INTEGRATION.md#hq-3d61414d)

**Direkte Folgeaufgaben**  [STU · STU-P10c · Statisch registrierte Editor Extensions für Projekt- und Fachadapter entwickeln](#stu-38610f2a)

**Bestand / Quellcode:** main.cpp setzt current_path auf ProjectRoot; Launch-NovaCoreStudio/WorldEditor nutzt clean detached Worktrees, exakte Pins, Build Stamp und SHA256. Kein allgemeines Project Manifest.

**Technische Umsetzung:**

- [ ] ProjectManifest mit ID, roots, asset manifest, adapter, supported docs/workspaces und schema version definieren <!-- e3a4591c-448e-5187-b8be-33de8a5c7f5b -->
- [ ] Bestehende Pin-Dateien/Launcher als autoritative Compatibility Source bewahren <!-- e60da202-e2d6-5a3f-b93b-f60d60ebf8b6 -->
- [ ] Projekt-relative Pfade und persönliche Layout/Save-Pfade explizit auflösen; process cwd nicht als globale Identität <!-- e2d8e15d-406d-53d0-a802-0cab77ea1746 -->
- [ ] Build/validation status, stale/offline label, source/working/generated roots und capability checks anzeigen <!-- 73384c45-44e9-5bf9-b6b4-56cd3fea8b9d -->
- [ ] Switch/close dirty project, invalid path, offline cache und candidate branch ohne silent fallback prüfen <!-- 40dc20e2-05f4-51c3-b475-4f8b101bfd66 -->

**Abnahme:** STU-T04–09, T14, T36: reproduzierbarer isolierter Projektkontext ohne automatische Pin- oder Source-Änderung.

**Abhängigkeiten:** STU · P0 · STU-00 · STU-P01c · Studio Capability- und Revisions-Preflight vor Authoring ergänzen · STU · P1 · STU-02 · STU-P02e · Gemeinsamen EditorDocumentManager und stabile Document-Identitäten bereitstellen · STU · P0 · STU-01 · STU-P02b · Native Dialog Requests und Cancellation an Document-Lifetime binden · HQ · P0 · Revisionsregister vor Consumer-Test aktualisieren

**Quellen (Audit-Stand):** [`tools/world_editor/main.cpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/main.cpp) · [`tools/Launch-NovaCoreStudio.ps1`](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/tools/Launch-NovaCoreStudio.ps1) · [`tools/Launch-WorldEditor.ps1`](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/tools/Launch-WorldEditor.ps1) · [`docs/NOVACORE_STUDIO_LAUNCHER.md`](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/docs/NOVACORE_STUDIO_LAUNCHER.md)

**Status:** geplant; keine neue Implementierung oder Abnahme. Fachanalyse 06.12.2026 · Engine `b1d639714f68d0d472e1cf8e9c56786522a390ef` · Game `2abcee7e51987c221c7bb60c9b6f2874d54ce116` · beide Game/UI-Pins `4957f2de14a10a8a49c74bc18d77e3904e5375bf`. Dokumentation 07.12.2026. Vor Umsetzung erneut abgleichen.

`c55645ae-734c-5c95-95e9-e07ce9b8d972` · `Novacore Studio` · `studio` · `STU-11` · `aaa-plan`
<!-- Nexus 87c4d41c-6c80-5e4a-8a66-a4a9fa4ab190 | 2026-12-07T09:36:04.950Z | 2026-12-07T09:36:04.950Z -->

<a name="stu-38610f2a"></a>

## STU · P1 | STU-11 · STU-P10c · Statisch registrierte Editor Extensions für Projekt- und Fachadapter entwickeln

**Offen** · Priorität `mid` · Stufe 13 · [03 · NovaCore Studio · Development-Liste](../reference/Entwicklung.md)

**Voraussetzungen**  [STU · STU-P10b · Versionierten Project Service und explizite Pfad-/Build-Kontexte entwickeln](#stu-c55645ae) · [STU · STU-P03b · Workspace Registry und gemeinsames Command Routing einführen](#stu-8793b3d9) · [ENG · CORE-P10a · Core-/ECS-Buildgrenzen und öffentliche Backend-Fassade vorbereiten](../../engine/tasks/CORE.md#eng-6a0def20) · [NEM · WLD-P03c · Persistente Nysa-Record-IDs und Promotion-Referenzen absichern](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/WLD.md#nem-d2ab168c)

**Direkte Folgeaufgaben**  [STU · STU-P10d · Agent-freundliche CLI- und Validation-Schnittstellen aus gemeinsamen Services bereitstellen](#stu-7f6e914f)

**Bestand / Quellcode:** Nemisis CMake injiziert NysaEditorMap.cpp in novacore_world_editor und NOVACORE_EDITOR_PROJECT_MAP. Ein allgemeines Extension-System ist nicht nachgewiesen.

**Technische Umsetzung:**

- [ ] Registry für Document Type, Importer, Property Editor, Preview, Validation, Workspace Contribution und Playtest Adapter definieren <!-- e6b1d6df-3596-5b1f-9fb5-a88c1a24c77f -->
- [ ] Nysa ProjectMapFormat als ersten statischen Adapter ohne Verhaltensänderung migrieren <!-- ce3bfe92-ded3-518a-aab5-5025a386d783 -->
- [ ] Plugin-/Adapter capability, version und dependency validation beim Startup prüfen <!-- 1b518240-59cf-5167-aeba-58075e66e73a -->
- [ ] Generische Studio-Buildgrenze und bestehendes executable/CLI erhalten; keine dynamischen untrusted DLLs im ersten Slice <!-- 11691ff5-8563-5cc1-bbbd-d82500846fa9 -->
- [ ] Standalone Engine und Nemisis Consumer mit vorhandenen Nysa byte-preserving roundtrip tests prüfen <!-- 615c587c-c926-5b6d-8e2a-f579e5c5e240 -->

**Abnahme:** STU-T04–05, T14, T36: Projektadapter modular, bestehende Source- und Consumer-Semantik erhalten.

**Abhängigkeiten:** STU · P1 · STU-11 · STU-P10b · Versionierten Project Service und explizite Pfad-/Build-Kontexte entwickeln · STU · P1 · STU-03 · STU-P03b · Workspace Registry und gemeinsames Command Routing einführen · ENG · P1 · CORE-09 · CORE-P10a · Core-/ECS-Buildgrenzen und öffentliche Backend-Fassade vorbereiten · NEM · P0 · WLD-02 · WLD-P03c · Persistente Nysa-Record-IDs und Promotion-Referenzen absichern

**Quellen (Audit-Stand):** [`tools/world_editor/CMakeLists.txt`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/CMakeLists.txt) · [`CMakeLists.txt`](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/CMakeLists.txt) · [`game/src/world/NysaEditorMap.cpp`](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/world/NysaEditorMap.cpp) · [`tests/nysa_editor_map_tests.cpp`](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/tests/nysa_editor_map_tests.cpp)

**Status:** geplant; keine neue Implementierung oder Abnahme. Fachanalyse 06.12.2026 · Engine `b1d639714f68d0d472e1cf8e9c56786522a390ef` · Game `2abcee7e51987c221c7bb60c9b6f2874d54ce116` · beide Game/UI-Pins `4957f2de14a10a8a49c74bc18d77e3904e5375bf`. Dokumentation 07.12.2026. Vor Umsetzung erneut abgleichen.

`38610f2a-b092-541b-b07b-d1f0d12c505c` · `Novacore Studio` · `studio` · `STU-11` · `aaa-plan`
<!-- Nexus 4a612b1c-fc46-54c9-8db1-9bd042dfacbb | 2026-12-07T09:36:04.950Z | 2026-12-07T09:36:04.950Z -->

<a name="stu-7f6e914f"></a>

## STU · P1 | STU-11 · STU-P10d · Agent-freundliche CLI- und Validation-Schnittstellen aus gemeinsamen Services bereitstellen

**Offen** · Priorität `mid` · Stufe 21 · [03 · NovaCore Studio · Development-Liste](../reference/Entwicklung.md)

**Voraussetzungen**  [STU · STU-P10c · Statisch registrierte Editor Extensions für Projekt- und Fachadapter entwickeln](#stu-38610f2a) · [STU · STU-P10a · Versionierte Playtest Sessions und Preview-Snapshot Consumer organisieren](#stu-aea6faca) · [STU · STU-P07a · Wiederverwendbaren typisierten Studio Graph Canvas entwickeln](#stu-c3d984be) · [STU · STU-P04i · Content Manager Actions und Asset-Status an AST-Workflow anbinden](#stu-a7ac7e28)

**Direkte Folgeaufgaben**  [STU · STU-P10e · Gemeinsame Studio Production Acceptance über tatsächliche Workflows durchführen](#stu-6b57d20b)

**Bestand / Quellcode:** main.cpp besitzt --self-test, --input-test, --asset-test, --studio-ui-test, --pose-test, smoke/probe und CLI paths. Test-Runner erzeugt JSON-Report; keine allgemeine Authoring-Batch-API.

**Technische Umsetzung:**

- [ ] Validate Document, List Dependencies, Inspect Rig, Cook World und Validate Graph über bestehende Services anbieten <!-- 1b30b457-f763-5ec2-8067-3a685d935760 -->
- [ ] Typed input/output, versioned JSON result, exit codes und klare error categories festlegen <!-- df0bfc98-2c55-58a6-8a50-1cd3dfc67c65 -->
- [ ] Read-only Default; Schreib-/Cook-/Publish-Operation nur mit explizitem Ziel und SourceRevision <!-- dbb6171f-297a-5fa5-8953-03cb62b43ce3 -->
- [ ] Keine GUI-Klicksimulation für fachliche Validierung, aber vorhandene native interaction suites behalten <!-- 803fb0a3-1157-52a5-bd98-25791ed13630 -->
- [ ] Reproduzierbare Agent-Fixture mit revision manifest, diagnostics und Output-Hash für Nexus-Dokumentation erzeugen <!-- f2459528-42fa-5e8f-8bd4-ea57131375f6 -->

**Abnahme:** STU-T04, T07–08, T28–35: identische Validierung in CLI/UI, keine automatische Nexus- oder Git-Schreibaktion.

**Abhängigkeiten:** STU · P1 · STU-11 · STU-P10c · Statisch registrierte Editor Extensions für Projekt- und Fachadapter entwickeln · STU · P1 · STU-11 · STU-P10a · Versionierte Playtest Sessions und Preview-Snapshot Consumer organisieren · STU · P1 · STU-08 · STU-P07a · Wiederverwendbaren typisierten Studio Graph Canvas entwickeln · STU · P1 · STU-05 · STU-P04i · Content Manager Actions und Asset-Status an AST-Workflow anbinden

**Quellen (Audit-Stand):** [`tools/world_editor/main.cpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/main.cpp) · [`tools/studio/Run-StudioValidation.py`](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/tools/studio/Run-StudioValidation.py) · [`docs/NOVACORE_STUDIO_LAUNCHER.md`](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/docs/NOVACORE_STUDIO_LAUNCHER.md)

**Status:** geplant; keine neue Implementierung oder Abnahme. Fachanalyse 06.12.2026 · Engine `b1d639714f68d0d472e1cf8e9c56786522a390ef` · Game `2abcee7e51987c221c7bb60c9b6f2874d54ce116` · beide Game/UI-Pins `4957f2de14a10a8a49c74bc18d77e3904e5375bf`. Dokumentation 07.12.2026. Vor Umsetzung erneut abgleichen.

`7f6e914f-f493-5b3c-9385-1833c2ef003f` · `Novacore Studio` · `studio` · `STU-11` · `aaa-plan`
<!-- Nexus 11389602-d95e-5313-a3d8-3175ad0e77a2 | 2026-12-07T09:36:04.950Z | 2026-12-07T09:36:04.950Z -->

<a name="stu-6b57d20b"></a>

## STU · P0 | STU-12 · STU-P10e · Gemeinsame Studio Production Acceptance über tatsächliche Workflows durchführen

**Offen** · Priorität `high` · Stufe 43 · [03 · NovaCore Studio · Development-Liste](../reference/Entwicklung.md)

**Voraussetzungen**  [STU · STU-P01b · SDL-/X11-Startup-Abbruch des nativen Construction-Gates diagnostizieren](#stu-a1b082a7) · [STU · STU-P05a · Gemeinsamen World-/Content-Authoring-Workflow als integrierten Slice abnehmen](#stu-927c54c5) · [STU · STU-P06b · First-/Third-Person Preview-Perspektiven auf gemeinsamen Rig- und Camera-Vertrag anbinden](#stu-46c2d39c) · [STU · STU-P06c · Character Preview auf gemeinsame GPU-Palette und CPU-Referenz integrieren](#stu-3b66a4d5) · [STU · STU-P07b · Gemeinsame Timeline- und Track-Editor-Komponenten entwickeln](#stu-890f43f9) · [STU · STU-P08a · Persistenten parameterbasierten Material-Instance-Editor integrieren](#stu-ecd7e21b) · [NEM · STU-P08d · Einen realen Nemisis-Screen über vorhandenen RmlUi-Consumer migrieren](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/STU.md#nem-e9266f5d) · [STU · STU-P09b · Gemeinsamen Laboratory Fixture Runner und Trace-Navigation integrieren](#stu-a2d46810) · [STU · STU-P10a · Versionierte Playtest Sessions und Preview-Snapshot Consumer organisieren](#stu-aea6faca) · [NEM · STU-P09c · Mehrprozess-Playtest mit isolierten Profiles und echten Match-Identitäten bereitstellen](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/STU.md#nem-9e4fa61b) · [STU · STU-P10d · Agent-freundliche CLI- und Validation-Schnittstellen aus gemeinsamen Services bereitstellen](#stu-7f6e914f) · [STU · Native Owner-/HiDPI-Abnahme durchführen](BASE.md#stu-01348655) · [STU · ANM-P10h · Studio-to-Game Rig-/Animation-Authoring-Acceptance durchführen](ANM.md#stu-e47c85dd) · [STU · GPL-P10f · Studio-to-Game-to-Server Gameplay Roundtrip abnehmen](GPL.md#stu-500f11ea) · [STU · CORE-P10h · Core-/ECS-Inspector und Studio-to-Game-to-Headless-Roundtrip abnehmen](CORE.md#stu-e6c1caa3) · [STU · WLD-P10c · World Studio-to-Game-to-Server Roundtrip und Owner-Abnahme durchführen](WLD.md#stu-f389b34c) · [STU · AUD-P10g · Audio Studio-to-Game-Roundtrip und native Owner-Abnahme durchführen](AUD.md#stu-9c036666)

**Bestand / Quellcode:** Historische native 6/8 completed, Construction Startup failed, Workspace not run. Headless/Software-Vulkan/physische GPU/Owner getrennt. Bestehende WLD/ANM/GPL/CORE/AUD-Gates bleiben kanonisch.

**Technische Umsetzung:**

- [ ] Alle bisherigen CPU-, Native- und Game-Consumer-Gates auf exakter Revision zusammenführen <!-- 62c20903-69a6-5dbf-b657-a6fb1013e8ca -->
- [ ] World/Content, Character/Rig/First Person, Timeline/Material und tatsächliche freigegebene GPL/AUD/UI Dokumente als Save-Reopen-Cook-Playtest Slices prüfen <!-- b5ca06f5-1339-5b31-93af-8d38cd86f6b0 -->
- [ ] Windows/Linux, 960x540 bis 4K, 100–200% DPI, Fokus/Drag/Dock/Recovery und Hardware-Trace getrennt belegen <!-- b849164d-0526-5892-9793-14984f2a2568 -->
- [ ] Langzeit-Soak, wiederholte Preview-/Projectwechsel, Memory, Process Cleanup und Source-Hashes prüfen <!-- 36c69c66-7fa9-59cb-9213-b138b80d248d -->
- [ ] Owner-Abnahme und verbleibende optionale Workspaces/Research-Gates explizit dokumentieren; keine Fake-Freigabe <!-- 894fab82-ebce-5103-b71d-c500c497f8e5 -->

**Abnahme:** STU-T01–36: Nachweise für tatsächlich freigegebenen Umfang; optionale Shader Graph/Multi-Viewport/Embedded PIE nicht automatisch Release-Pflicht.

**Abhängigkeiten:** STU · P0 · STU-00 · STU-P01b · SDL-/X11-Startup-Abbruch des nativen Construction-Gates diagnostizieren · STU · P1 · STU-06 · STU-P05a · Gemeinsamen World-/Content-Authoring-Workflow als integrierten Slice abnehmen · STU · P1 · STU-07 · STU-P06b · First-/Third-Person Preview-Perspektiven auf gemeinsamen Rig- und Camera-Vertrag anbinden · STU · P1 · STU-07 · STU-P06c · Character Preview auf gemeinsame GPU-Palette und CPU-Referenz integrieren · STU · P1 · STU-08 · STU-P07b · Gemeinsame Timeline- und Track-Editor-Komponenten entwickeln · STU · P1 · STU-09 · STU-P08a · Persistenten parameterbasierten Material-Instance-Editor integrieren · NEM · P1 · STU-09 · STU-P08d · Einen realen Nemisis-Screen über vorhandenen RmlUi-Consumer migrieren · STU · P1 · STU-10 · STU-P09b · Gemeinsamen Laboratory Fixture Runner und Trace-Navigation integrieren · STU · P1 · STU-11 · STU-P10a · Versionierte Playtest Sessions und Preview-Snapshot Consumer organisieren · NEM · P1 · STU-11 · STU-P09c · Mehrprozess-Playtest mit isolierten Profiles und echten Match-Identitäten bereitstellen · STU · P1 · STU-11 · STU-P10d · Agent-freundliche CLI- und Validation-Schnittstellen aus gemeinsamen Services bereitstellen · STU · P0 · Native Owner-/HiDPI-Abnahme durchführen · STU · P1 · ANM-12 · ANM-P10h · Studio-to-Game Rig-/Animation-Authoring-Acceptance durchführen · STU · P1 · GPL-12 · GPL-P10f · Studio-to-Game-to-Server Gameplay Roundtrip abnehmen · STU · P1 · CORE-12 · CORE-P10h · Core-/ECS-Inspector und Studio-to-Game-to-Headless-Roundtrip abnehmen · STU · P0 · WLD-12 · WLD-P10c · World Studio-to-Game-to-Server Roundtrip und Owner-Abnahme durchführen · STU · P0 · AUD-12 · AUD-P10g · Audio Studio-to-Game-Roundtrip und native Owner-Abnahme durchführen

**Quellen (Audit-Stand):** [`tools/world_editor/CMakeLists.txt`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/CMakeLists.txt) · [`tools/world_editor/app/EditorApplication.cpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/app/EditorApplication.cpp) · [`tools/studio/Run-StudioValidation.py`](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/tools/studio/Run-StudioValidation.py) · [`tests/world/studio_workspace_roundtrip.py`](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/tests/world/studio_workspace_roundtrip.py)

**Status:** geplant; keine neue Implementierung oder Abnahme. Fachanalyse 06.12.2026 · Engine `b1d639714f68d0d472e1cf8e9c56786522a390ef` · Game `2abcee7e51987c221c7bb60c9b6f2874d54ce116` · beide Game/UI-Pins `4957f2de14a10a8a49c74bc18d77e3904e5375bf`. Dokumentation 07.12.2026. Vor Umsetzung erneut abgleichen.

`6b57d20b-0df5-52d0-b37f-bd20da56d5a3` · `Novacore Studio` · `studio` · `STU-12` · `aaa-plan`
<!-- Nexus 14a4616f-d0d3-5c83-af18-0592699262dc | 2026-12-07T09:36:04.950Z | 2026-12-07T09:36:04.950Z -->
