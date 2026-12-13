# ⚙️ Bugregister · Engine

[Gemeinsame Integration](../../README.md) · [NovaCore Engine](../README.md) · [Nemisis](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/README.md) · [NovaCore Studio](../../studio/README.md)

Nexus-Export vom 12. Dezember 2026 · [Aktueller Abgleich](../../README.md)

Datierte Messwerte und Fortschrittsanzeigen gelten für den jeweiligen Quellstand. Die verlinkten Aufgaben enthalten die Voraussetzungen und Abnahmekriterien.

<!-- Nexus note e40b6edd-b58c-5fc6-a97e-49568678b9bc · 2026-12-07T09:36:04.950Z -->

**Teil 1** · [Teil 2](Befunde-2.md)

- [🔎 Offene Prüfungen & Triage](#kapitel-1)
- [⚠️ Renderer-Audit · technische Risiken (05.12.2026)](#kapitel-2)
- [⚠️ Asset-Audit · Korrekturbedarf und Prüfrisiken (05.12.2026)](#kapitel-3)
- [⚠️ Physics-Audit · konkrete Befunde & Prüfrisiken (05.12.2026)](#kapitel-4)
- [🟢 Behobene Regressionen](#kapitel-5)
- [🗂️ Triage-Workflow](#kapitel-6)
- [✍️ Neuen Bug erfassen](#kapitel-7)
- [🐛 MOV · Konkrete Codebefunde und Prüfrisiken](#kapitel-8)
- [📚 Quellen & Belege](#kapitel-9)
- [🐛 NET · 18 technische Befunde und Prüfstellen](#kapitel-10)
- [🐛 SRV · Befunde und Produktionsprüfrisiken · 06.12.2026](#kapitel-11)
- [🐛 ANM · Befunde und Prüfstellen · 06.12.2026](#kapitel-12)
- [🎮 Bereich 08 · Advanced Gameplay Framework](#kapitel-13)
- [🐛 GPL · Triage und Source Findings](#kapitel-14)
- [🐛 CORE-F01–F24 · Quellcodebefunde und Prüfrisiken](#kapitel-15)
- [🐛 WLD · Risikoregister und konkrete Prüfstellen](Befunde-2.md#kapitel-16)
- [🎧 AUD · Bugtracking & konkrete Prüfrisiken](Befunde-2.md#kapitel-17)
- [🐛 STU · Prüfrisiken und Codebefunde · Novacore](Befunde-2.md#kapitel-18)

> **🛠️ Fachanalyse 12 · STU ergänzt**
>
> 12/14 Fachbereiche analysiert und dokumentiert; kein Engine-Fertigstellungsgrad. Neuer STU-Abschnitt weiter unten. 45 neue native Tasks offen. Frühere Fachwidgets bleiben historische Momentaufnahmen.

> **🎧 Fachanalyse 11 · AUD ergänzt**
>
> 11/14 Fachbereiche analysiert und dokumentiert; kein Engine-Fertigstellungsgrad. Neuer AUD-Abschnitt weiter unten. 52 neue native Tasks offen; frühere Fachwidgets bleiben historische Momentaufnahmen.

> **🗺️ Fachanalyse 10 · WLD ergänzt**
>
> 10/14 Fachbereiche analysiert und dokumentiert; kein Engine-Fertigstellungsgrad. WLD-Abschnitt in dieser Note weiter unten. Alle neuen Tasks offen; frühere Fachwidgets bleiben historische Momentaufnahmen.

**Fehlerregister für Renderer, KCC, Import und Runtime-Verträge** · Stand **5. Dezember 2026**

- **Dokumentierte historische Fixes** · 5
- **Prüfpunkte / Triage** · 5
- **Verknüpfte Aufgaben hier** · 0

**Prüflücke**  **Bestätigt**  **Fix gemergt**

> **Fehler ≠ fehlende Abnahme**
>
> Nur reproduzierbare Fehler als bestätigt markieren. Bei offenen Abnahmen ohne Repro „Prüflücke“ verwenden. Ein früherer Fix bleibt gemergt, bis eine neue Regression belegt wird.

> **🌐 Fachanalyse 05 · NET jetzt dokumentiert**
>
> Neuer NET-Abschnitt weiter unten. 5 von 14 Bereichen analysiert und dokumentiert; kein Engine-Fertigstellungsgrad. Frühere RND-/AST-/PHY-/MOV-Statuswidgets sind historische Momentaufnahmen. Alle neuen NET-Aufgaben sind offen.

> **🎮 Fachanalyse 08 · GPL ergänzt**
>
> 8/14 Fachbereiche analysiert und dokumentiert. Kein Engine-Fertigstellungsgrad. Neuer GPL-Abschnitt weiter unten; alle neuen Aufgaben offen. Frühere Fachwidgets bleiben historische Momentaufnahmen.

---

<a name="kapitel-1"></a>

## 🔎 Offene Prüfungen & Triage

**Keine neu bestätigten Bugs aus Prüflücken ableiten**

- **ENG-QA-01** · LOD: skaliert/transformiert, Nah/Fern-Indices und stabile Übergänge; Pixelvergleich war im alten Stand übersprungen.
- **ENG-QA-02** · Culling: Kameragrenze, Schattenwerfer im Lichtvolumen und Materialfarbe am aktuellen Consumer prüfen.
- **ENG-QA-03** · Scene-Node/Matrix-Extraktion: identische Import-Diagnostik, Layouts, Transformketten.
- **ENG-QA-04** · B3/B4: Resize-/Recreate- und GPU-Ressourcen-Lifetime-Stress vor weiteren Renderänderungen.
- **Issue #6** · breiter Arbeitsumfang, kein einzelner bestätigter Bug.

Die kanonischen Engine-Issue- und QA-Tasks stehen im Development-Board bzw. Acceptance Lab.

---

<a name="kapitel-2"></a>

## ⚠️ Renderer-Audit · technische Risiken (05.12.2026)

**Quellcode belegt**  **Repro / physische Messung offen**

> **Hinweis**
>
> Diese Befunde sind beobachtete Implementierungsmerkmale, keine behaupteten neuen Crash-/FPS-Bugs. Erst messen, reproduzieren und dann eine konkrete Regression mit Log/Hardware/Revision erfassen.

| Befund | Auswirkungshypothese / Repro |
| --- | --- |
| RND-RISK-01 · `VulkanTransferCommands.cpp` | Sync Fence-Wait pro Mesh-Copy kann CPU/GPU serialisieren. 1/100/1000 Assets cold laden, Queue/Frame-Time und waits erfassen. |
| RND-RISK-02 · `VulkanMaterialTextures.cpp` | QueueWaitIdle pro Bild und Material-Prep aus Backend. Textur-heavy Map mit first-use Variationen, Upload bytes und P99 messen. |
| RND-RISK-03 · `GpuMeshStore.cpp` + Backend | 32 Requests/Frame ignorieren Byte-Größe; identische Request-Anzahl mit kleinen/großen Meshes vergleichen. |
| RND-RISK-04 · `AssetStreamer.cpp` | sortiert/popt Requests, keine vollständige async Residency; schnelle Traversal-Route, doppelte Requests und evictions prüfen. |
| RND-RISK-05 · `MeshPass.cpp` | CPU Draw-Schleife skaliert möglicherweise schlecht; 1k/10k Instanzen und Materialvarianten vergleichen. |
| RND-RISK-06 · `VmaStaging.cmake` | VMA nur optionales Staging; Allokationen und Heap-Pressure nach Typ messen. |
| RND-RISK-07 · `VulkanDeviceContext.cpp` | RT-Capability Detection ist nicht Device Activation; tatsächliche Feature-Matrix loggen. |
| RND-RISK-08 · Shader/FrameInfo | Materialkombinationen, fehlende HDR-/temporal-/Alpha-Verträge; Shader-Variant-Count und Referenzbilder erfassen. |

- [ ] Symptom am exakten Engine-/Game-Commit auf physischer GPU reproduziert
- [ ] Trace zeigt verursachenden Pass, Wait oder Ressourcenpfad
- [ ] Minimaler Slice und erwartetes Verhalten formuliert
- [ ] Vorher/Nachher und relevante Regressionstests nachgewiesen

Die nativen B4-, Upload-, Streaming-, GPU-Scene- und HDR-Tasks in der Roadmap bearbeiten diese Risiken. Keine neue Fehler-Task für dasselbe Arbeitspaket anlegen.

---

<a name="kapitel-3"></a>

## ⚠️ Asset-Audit · Korrekturbedarf und Prüfrisiken (05.12.2026)

> **Hinweis**
>
> Quellcode-Befunde am Engine-Audit b1d6397 und Game-Audit 2abcee7. Die Transformformel und konkreten Codepfade sind belegt. Keine neue visuelle Reproduktion, Fuzz-Ausführung oder Messung; kein erfundener Crash, Security-Incident oder GitHub-Issue. IDs unten sind lokale Audit-IDs, keine Issue-Nummern.

### AST-R01 · 🧭 Gebackene Node-Normalen

**P0 · mathematischer Korrekturbedarf**

`GltfDocument.cpp:617–624` nutzt transformVector. Nichtuniform skalierter slanted triangle mit parent/child rotation importieren, Normale muss zu beiden transformierten Tangenten senkrecht bleiben. Negative/Singular Scale und Winding, skinned Bind Pose und Sockets prüfen. Erwartet inverse transpose, keine doppelte Transformation. Kein neuer Screenshot-Nachweis.

↳ [ENG · P0 · AST-01 · AST-P01 · Node-Normalen und Transformketten korrigieren](../tasks/AST.md#eng-b5676c68)
Audit-Follow-up · Korrektur/Prüfung nach vollständigem Repro und exaktem Kandidaten; siehe native Subtasks.

### AST-R02 · 🛡️ Accessor Bounds / Allokationen

**P0 · Robustheitsrisiko**

`GltfAccessors.cpp` bildet Offsets und reserviert Count vor vollständiger Range-Prüfung. `FileSystem.cpp` prüft tellg/read nicht ausdrücklich. Malformed Count/Stride/BufferView, truncated GLB, Short Read und finite Werte in synthetischen bounded Fixtures; Erwartung: verständlicher Fehler vor Allokation/Read. Keine beobachtete Ausnutzung.

↳ [ENG · P0 · AST-01 · AST-P02a · Checked Accessors und bounded File Reads](../tasks/AST.md#eng-e7594006)
Audit-Follow-up · Korrektur/Prüfung nach vollständigem Repro und exaktem Kandidaten; siehe native Subtasks.

### AST-R03 · 🔐 Externe URI-Referenzen

**P0 · Importgrenze**

`GltfSource::loadBufferUri` verwendet percentDecode + lexically_normal; allgemeiner Root-Vertrag fehlt dort. Trusted project helper `ProjectAssetPath.hpp` wiederverwenden. Fixture mit relativer erlaubter Datei, unerlaubtem Pfad/Symlink und Data-URI-Limit; Erwartung: nur freigegebene Root/Mount-Ziele, keine unkontrollierten Reads.

↳ [ENG · P0 · AST-01 · AST-P02b · Gemeinsame sichere Source- und URI-Auflösung](../tasks/AST.md#eng-8a0b275c)
Audit-Follow-up · Korrektur/Prüfung nach vollständigem Repro und exaktem Kandidaten; siehe native Subtasks.

### AST-R04 · 🔗 Manifest-Kollision und fehlende Dependency

**P1 · Architektur-/Korrektheitsrisiko**

`AssetRegistry::mountManifest` insert_or_assign; GameCatalog prüft zusätzliche Duplikate separat. Hard-Cycle, fehlende ID, zwei Mounts und Soft-Fallback testen. Erwartung: atomarer Reject mit Pfad, keine stillen Ersetzungen.

↳ [ENG · P0 · AST-03 · AST-P04 · Typisierten Dependency Resolver und Load Plans entwickeln](../tasks/AST.md#eng-269226ed)
Audit-Follow-up · Korrektur/Prüfung nach vollständigem Repro und exaktem Kandidaten; siehe native Subtasks.

### AST-R05 · 📐 Instanz- und Material-Geometriekopien

**P1 · Skalierungsrisiko**

`GltfDocument.cpp:1302–1348`, Game `AuthoredMeshes.cpp` und Studio `WorldMeshResources.cpp`. 100 identische Nodes, mehrere Texture/Tiling-Varianten; Anzahl eindeutiger Vertex-/Index-Daten und CPU/GPU Bytes messen, Bounds/Collision/Pixelparität prüfen. Kein gemessener Gewinn behauptet.

↳ [ENG · P0 · AST-02 · AST-P03 · Shared Geometry ohne Material-/Tiling-Kopien](../tasks/AST.md#eng-aff4cbc1)
Audit-Follow-up · Korrektur/Prüfung nach vollständigem Repro und exaktem Kandidaten; siehe native Subtasks.

### AST-R06 · 🖼️ Cooked Texturen nicht im Runtime-Pfad

**P1 · Integrationslücke**

`cook_texture.py` erzeugt UASTC KTX2; `ImageDecoder.cpp` nur PNG/JPEG. Reale KTX2-Output-Fixture in GPU-Pfad laden, Capabilities/Transcode, sRGB/linear, Mips, Bytebereiche und Fallback validieren. Bestehende RND-02-Aufgabe nutzen.

↳ [ENG · P0 · RND-02 · Runtime-Chunks und komprimierte Texturen pilotieren](../tasks/RND.md#eng-9c01f91b)
Audit-Follow-up · Korrektur/Prüfung nach vollständigem Repro und exaktem Kandidaten; siehe native Subtasks.

### AST-R07 · 🧱 Feste Preview-/Map-Budgets

**P1 · Skalierungsgrenze**

StaticWorldMesh 64 MiB/600k Vertices/1,5M Indizes; AuthoredMeshes 256 Ressourcen/2M Vertices/6M Indizes/256 MiB encoded Images. Grenze am aktuellen Pfad nachvollziehen; keine blind erhöhten Limits. Separate Base/High-Chunks, Bytes-/Zeitbudgets und controlled fallback unter Druck prüfen.

↳ [ENG · P1 · AST-09 · Prefab-, World-Cell- und HLOD-Cook-Pilot vorbereiten](../tasks/AST.md#eng-ff12cd85)
Audit-Follow-up · Korrektur/Prüfung nach vollständigem Repro und exaktem Kandidaten; siehe native Subtasks.

### AST-R08 · 🦴 CubicSpline-Approximation

**P1 · dokumentierter Qualitätsverlustpfad**

GltfAnimationBridge.cpp:96–132 übernimmt CubicSpline als linear mit Warnung. Reference sample trajectory und Endeffektor-/Socket-Fehler messen; korrekte Interpolation oder kontrolliertes Baking. Kein behaupteter sichtbarer FP-Fehler.

↳ [ENG · P1 · AST-05 · Skeleton-/Animation-Assets separat cooken und Kompression prüfen](../tasks/AST.md#eng-5060b20d)
Audit-Follow-up · Korrektur/Prüfung nach vollständigem Repro und exaktem Kandidaten; siehe native Subtasks.

### AST-R09 · 🔄 Loading-Lifetime / Cancellation

**P1 · Integrationsrisiko**

GameApp besitzt bereits CPU-Worker mit StopToken, aber weiteren synchronen Load-Pfad; Engine AssetStreamer ist Request Queue. Mapwechsel während Decode/Upload, stale completion, wiederholte Release/Reloads, bounded Queue und T0 readiness prüfen. Kein neuer belegter Stallwert.

↳ [ENG · P0 · RND-02 · Asset-Streamer mit I/O, Decode und Residency verbinden](../tasks/RND.md#eng-94def849)
Audit-Follow-up · Korrektur/Prüfung nach vollständigem Repro und exaktem Kandidaten; siehe native Subtasks.

---

<a name="kapitel-4"></a>

## ⚠️ Physics-Audit · konkrete Befunde & Prüfrisiken (05.12.2026)

**PHY-F01–F09** aus dem Deep Dive; **PHY-F10–F18** bündeln zusätzliche dort beschriebene Correctness-/Integration-Prüfstellen. **Quellcode belegt** **Repro offen**. Kein neuer GitHub-Bug, kein reproduzierter Lauf behauptet. Die Codeeigenschaft ist nachgewiesen; konkrete Auswirkung und Severity auf einer realen Map müssen geprüft werden.

- **PHY-F01 · P0 · Full Collider Scans** · Prüfen, native Task verlinkt
- **PHY-F02 · P0 · Footprint statt allgemeiner 3D Capsule** · Prüfen, native Task verlinkt
- **PHY-F03 · P0 · Doppelte Motor-Verträge** · Prüfen, native Task verlinkt
- **PHY-F04 · P0 · Relative-Motion-Parameter im Game nicht gesetzt** · Prüfen, native Task verlinkt
- **PHY-F05 · P1 · Zwei Collision-Repräsentationen** · Prüfen, native Task verlinkt
- **PHY-F06 · P1 · Jolt eingeschränkt exponiert** · Prüfen, native Task verlinkt
- **PHY-F07 · P1 · Full Canonical Static Sync je Tick** · Prüfen, native Task verlinkt
- **PHY-F08 · P1 · Geometry und SurfaceKind-Policy gekoppelt** · Prüfen, native Task verlinkt
- **PHY-F09 · P0 · Movement- und statische Treffer-Occlusion-Geometrie divergiert** · Prüfen, native Task verlinkt
- **PHY-F10 · P0 · Epsilon-Komparator und grobe Manifold-Dedup** · Prüfen, native Task verlinkt
- **PHY-F11 · P0 · Unvollständige Eingabe-/Toleranzvalidierung** · Prüfen, native Task verlinkt
- **PHY-F12 · P0 · Moving Shape bei null Eigenbewegung** · Prüfen, native Task verlinkt
- **PHY-F13 · P0 · Engine Resize/Slide-Ende Clearance** · Prüfen, native Task verlinkt
- **PHY-F14 · P1 · Diskrete Sensors / Pre-solve Events** · Prüfen, native Task verlinkt
- **PHY-F15 · P1 · Threading-Race-Risiko bei naivem Solver-Wechsel** · Prüfen, native Task verlinkt
- **PHY-F16 · P1 · Authored Mesh Collider noch nicht im untersuchten Consumer durchgängig** · Prüfen, native Task verlinkt
- **PHY-F17 · P1 · Ground Snap / Step / Multi-Plane unter komplexer Geometry** · Prüfen, native Task verlinkt
- **PHY-F18 · P1 · Raycast optional ohne expliziten Status** · Prüfen, native Task verlinkt

---

### PHY-F01 · Full Collider Scans

**P0** **Repro offen**

**Beleg:** PhysicsWorld staticColliders_ als vector; CharacterController.cpp:130–173/325–364/463–502, CharacterSweeps.cpp:130–302, CharacterProbes.cpp:229–287 scannen Collider; lokale bounds checks sind kein räumlicher Index.

**Auswirkung / Risiko:** Kosten wachsen mit Gesamtmap und mehrfachen Queries/Iterationen; keine gemessene Frametime-Regression.

**Repro / Soll:** Gleiche Route mit 512/4096/16384 statischen Shapes, 1/12/32 Characters; Full Scans, candidates, narrowphase, P99 und memory zählen.

**Lösungsweg:** Conservative candidate provider / Static BVH vs Jolt broadphase; vollständiger Scan als Referenz.

- [ ] Quellcode-Prüfstelle am tatsächlich verwendeten Consumer-Pin bestätigen
- [ ] Repro/Fixture mit Ist- und Sollwerten, Trace und Revision dokumentieren
- [ ] Korrektur und bestehende Replay-/Consumer-Gates prüfen

↳ [ENG · P0 · PHY-00 · Query- und Tick-Kosten im echten KCC/6v6 messen](../tasks/PHY.md#eng-16e1c113)
Kanonische Aufgabe zu PHY-F01; Abnahme und Unteraufgaben in der nativen Task.

↳ [ENG · P0 · PHY-03 · PHY-P04 · Static BVH vs. Jolt Broadphase an Legacy-KCC benchmarken](../tasks/PHY.md#eng-4b08e4b2)
Kanonische Aufgabe zu PHY-F01; Abnahme und Unteraufgaben in der nativen Task.

---

### PHY-F02 · Footprint statt allgemeiner 3D Capsule

**P0** **Repro offen**

**Beleg:** CharacterSweepFootprint.cpp::sweepCircleAgainstBox; CharacterSweeps.cpp berechnet horizontale Circle-vs-Box, vertikale Bereiche, separate Ramp-/Ceiling-Tests.

**Auswirkung / Risiko:** Nicht alle beliebig orientierten 3D Shapes und Kanten abbildbar; kein beobachteter Fehler in allen Legacy-Maps.

**Repro / Soll:** Analytische Capsule-vs-Box/OBB/convex/triangle, schräge Decke und abgerundete Enden, Vergleich mit Jolt.

**Lösungsweg:** Legacy behalten; B/C-Backend nach Parität wählen, echte 3D-Narrowphase.

- [ ] Quellcode-Prüfstelle am tatsächlich verwendeten Consumer-Pin bestätigen
- [ ] Repro/Fixture mit Ist- und Sollwerten, Trace und Revision dokumentieren
- [ ] Korrektur und bestehende Replay-/Consumer-Gates prüfen

↳ [ENG · P0 · PHY-04 · PHY-P05 · Legacy vs. Hybrid vs. CharacterVirtual per Replay vergleichen](../tasks/PHY.md#eng-d74e4a04)
Kanonische Aufgabe zu PHY-F02; Abnahme und Unteraufgaben in der nativen Task.

↳ [ENG · P0 · PHY-04 · Vollständige Capsule/Convex 3D Narrowphase und CCD integrieren](../tasks/PHY.md#eng-b35a6965)
Kanonische Aufgabe zu PHY-F02; Abnahme und Unteraufgaben in der nativen Task.

---

### PHY-F03 · Doppelte Motor-Verträge

**P0** **Repro offen**

**Beleg:** PhysicsSystem.cpp::stepCharacterMotor; Nemisis FacilityMotor.cpp:88–207 ruft MovementSystem::simulate + GreyboxCollision, nicht Engine Motor.

**Auswirkung / Risiko:** Unabhängige Grounding/Acceleration/Stance-Regeln können auseinanderlaufen.

**Repro / Soll:** Identische Eingabe-Replays für Engine und Game an derselben Geometry; State-/Event-/Stance- und Velocity-Deltas protokollieren, bewusst unterschiedliche Game-Policy getrennt.

**Lösungsweg:** Desired Motion/Resolved Motion, generische Physics-Mechanismen; Game besitzt Tuning.

- [ ] Quellcode-Prüfstelle am tatsächlich verwendeten Consumer-Pin bestätigen
- [ ] Repro/Fixture mit Ist- und Sollwerten, Trace und Revision dokumentieren
- [ ] Korrektur und bestehende Replay-/Consumer-Gates prüfen

↳ [ENG · P0 · PHY-04 · Desired Motion / Resolved Collision als generischen Character-Vertrag schneiden](../tasks/PHY.md#eng-e8930e09)
Kanonische Aufgabe zu PHY-F03; Abnahme und Unteraufgaben in der nativen Task.

↳ [ENG · P0 · PHY-01 · PHY-P02b · Gemeinsame Stance- und Stand-up-Clearance implementieren](../tasks/PHY.md#eng-75b2a527)
Kanonische Aufgabe zu PHY-F03; Abnahme und Unteraufgaben in der nativen Task.

↳ [NEM · P0 · PHY-10 · Authored Collision Proxy Roundtrip und gemeinsamen Facility-Motor integrieren](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/PHY.md#nem-2383a676)
Kanonische Aufgabe zu PHY-F03; Abnahme und Unteraufgaben in der nativen Task.

---

### PHY-F04 · Relative-Motion-Parameter im Game nicht gesetzt

**P0** **Repro offen**

**Beleg:** GreyboxCollision.cpp:173–205 erstellt CharacterSweepQuery ohne deltaSeconds; default=0. GreyboxQuery/Result besitzt keinen vollständigen dt-/Support-Contract.

**Auswirkung / Risiko:** Relative Collider Motion bleibt in diesem Adapter wirkungslos; moving support kann abweichen.

**Repro / Soll:** Engine bewegte Wand/Plattform mit dt; Game-Adapter mit identischer Eingabe und Start/Target-Pose; compare applied displacement und Support.

**Lösungsweg:** dt und Support bis Consumer durchreichen; eindeutiger Tick-Vertrag.

- [ ] Quellcode-Prüfstelle am tatsächlich verwendeten Consumer-Pin bestätigen
- [ ] Repro/Fixture mit Ist- und Sollwerten, Trace und Revision dokumentieren
- [ ] Korrektur und bestehende Replay-/Consumer-Gates prüfen

↳ [NEM · P0 · PHY-01 · PHY-P02a · dt und Support-Informationen durch Facility/Greybox reichen](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/PHY.md#nem-5cb2cd1d)
Kanonische Aufgabe zu PHY-F04; Abnahme und Unteraufgaben in der nativen Task.

↳ [ENG · P0 · PHY-05 · Moving-/Rotating-Support mit Start-/Target-Pose und lokalen Anchors](../tasks/PHY.md#eng-e4f9a8ba)
Kanonische Aufgabe zu PHY-F04; Abnahme und Unteraufgaben in der nativen Task.

---

### PHY-F05 · Zwei Collision-Repräsentationen

**P1** **Repro offen**

**Beleg:** RigidBodyWorld::Impl::synchronize übernimmt kanonische blocking boxes/ramp wedges in Jolt; KCC bleibt getrennt und verwendet implicit sandbox floor/bounds.

**Auswirkung / Risiko:** Mögliche Query-Differenzen trotz gemeinsamer Datenquelle. Implizite Grenzen absichtlich nicht in Jolt kopiert.

**Repro / Soll:** Gleiche explicit world geometry und query channels in Legacy/Jolt; gemeinsame Bounds/Shape-/Ramp-/Yaw-Fixtures.

**Lösungsweg:** Kanonische Collision-Quelle und versionierte Query-Repräsentationen, absichtliche Proxy-Abweichung dokumentieren.

- [ ] Quellcode-Prüfstelle am tatsächlich verwendeten Consumer-Pin bestätigen
- [ ] Repro/Fixture mit Ist- und Sollwerten, Trace und Revision dokumentieren
- [ ] Korrektur und bestehende Replay-/Consumer-Gates prüfen

↳ [ENG · P0 · PHY-03 · Gemeinsame Ray-/Shape-/Overlap-Query-API mit Filter und Fehlerstatus schneiden](../tasks/PHY.md#eng-d7a18692)
Kanonische Aufgabe zu PHY-F05; Abnahme und Unteraufgaben in der nativen Task.

↳ [ENG · P0 · PHY-03 · PHY-P03 · Kanonische statische Query-Geometrie für Movement und virtuelle Trefferprüfungen](../tasks/PHY.md#eng-52135e30)
Kanonische Aufgabe zu PHY-F05; Abnahme und Unteraufgaben in der nativen Task.

↳ [ENG · P1 · PHY-06 · Convex-, Compound-, Static-Mesh- und Heightfield-Shapes über Jolt anbinden](../tasks/PHY.md#eng-a57e9fcc)
Kanonische Aufgabe zu PHY-F05; Abnahme und Unteraufgaben in der nativen Task.

---

### PHY-F06 · Jolt eingeschränkt exponiert

**P1** **Repro offen**

**Beleg:** RigidBodyWorld.hpp nur Box/Sphere/Capsule; RigidBodyWorld.cpp:589 JobSystemSingleThreaded; cmake/Physics.cmake default-off.

**Auswirkung / Risiko:** Komplexe Shape/Constraint-Authoring- und parallel solver Kapazität noch nicht als Produktionspfad vorhanden.

**Repro / Soll:** Vorhandene optional tests und installed consumer an/aus, Body-, Shape-, joint- und Worker-Lastprofile als neue Fixtures.

**Lösungsweg:** Modularisierung, neue Shapes/Constraints, Callback-Sicherheit vor parallelem Job-System.

- [ ] Quellcode-Prüfstelle am tatsächlich verwendeten Consumer-Pin bestätigen
- [ ] Repro/Fixture mit Ist- und Sollwerten, Trace und Revision dokumentieren
- [ ] Korrektur und bestehende Replay-/Consumer-Gates prüfen

↳ [ENG · P1 · PHY-06 · PHY-P06 · RigidBodyWorld in private Jolt-Module aufteilen](../tasks/PHY.md#eng-55df9e9e)
Kanonische Aufgabe zu PHY-F06; Abnahme und Unteraufgaben in der nativen Task.

↳ [ENG · P1 · PHY-06 · Convex-, Compound-, Static-Mesh- und Heightfield-Shapes über Jolt anbinden](../tasks/PHY.md#eng-a57e9fcc)
Kanonische Aufgabe zu PHY-F06; Abnahme und Unteraufgaben in der nativen Task.

↳ [ENG · P1 · PHY-06 · Constraint Registry, Fixed/Hinge/Slider und Joint-Lifecycle pilotieren](../tasks/PHY.md#eng-8f09cbc1)
Kanonische Aufgabe zu PHY-F06; Abnahme und Unteraufgaben in der nativen Task.

↳ [ENG · P1 · PHY-08 · PHY-P09 · Thread-sichere Jolt Contact Capture und Job-System-Integration](../tasks/PHY.md#eng-ad0bb793)
Kanonische Aufgabe zu PHY-F06; Abnahme und Unteraufgaben in der nativen Task.

---

### PHY-F07 · Full Canonical Static Sync je Tick

**P1** **Repro offen**

**Beleg:** RigidBodyWorld.cpp:475–562 erzeugt std::map pro step, traversiert alle Quellen; unveränderte Bodies bleiben resident. Motion static/kinematic wird aus velocity abgeleitet.

**Auswirkung / Risiko:** O(N)-Verwaltung; möglicher Handle-Wechsel bei Plattformpause und Teilmutation bei nativen Fehlern.

**Repro / Soll:** Unveränderte 512/4096 Collider, einzelne kinematische Bewegung/Stop, failed sync; creates/updates/removes, CPU/allocs und revisions prüfen.

**Lösungsweg:** Dirty World Revisions, stable motion type, shared shapes, batch insert und fail-closed Sync.

- [ ] Quellcode-Prüfstelle am tatsächlich verwendeten Consumer-Pin bestätigen
- [ ] Repro/Fixture mit Ist- und Sollwerten, Trace und Revision dokumentieren
- [ ] Korrektur und bestehende Replay-/Consumer-Gates prüfen

↳ [ENG · P0 · PHY-02 · Collider Store, generative Handles und World-Revisionsverträge entwickeln](../tasks/PHY.md#eng-7e494cde)
Kanonische Aufgabe zu PHY-F07; Abnahme und Unteraufgaben in der nativen Task.

↳ [ENG · P0 · PHY-06 · PHY-P07 · Dirty Static Sync, Native Shape Sharing und Batch Insert](../tasks/PHY.md#eng-8c05be0c)
Kanonische Aufgabe zu PHY-F07; Abnahme und Unteraufgaben in der nativen Task.

---

### PHY-F08 · Geometry und SurfaceKind-Policy gekoppelt

**P1** **Repro offen**

**Beleg:** CharacterGeometry.hpp Ground/Side/Mantle predicates; PhysicsSystem.cpp::surfaceResponseFor; RigidBodyDesc separate coefficient/ID fields.

**Auswirkung / Risiko:** Visuell gleiche Materialien können unterschiedliche Physics-Regeln erhalten; komplexe Geometrie schwer generisch nutzbar.

**Repro / Soll:** Gleiche Form mit unterschiedlichen SurfaceType/TraversalFlags, verschiedene Shapes mit gleichem Material; Render override ohne Physics-Wechsel.

**Lösungsweg:** Shape, layer/query, material, walkability und traversal tags entkoppeln; AST SurfaceType wiederverwenden.

- [ ] Quellcode-Prüfstelle am tatsächlich verwendeten Consumer-Pin bestätigen
- [ ] Repro/Fixture mit Ist- und Sollwerten, Trace und Revision dokumentieren
- [ ] Korrektur und bestehende Replay-/Consumer-Gates prüfen

↳ [ENG · P0 · PHY-07 · Collision Channels und symmetrische Pair-/Query-Filter vereinheitlichen](../tasks/PHY.md#eng-60dca437)
Kanonische Aufgabe zu PHY-F08; Abnahme und Unteraufgaben in der nativen Task.

↳ [ENG · P1 · PHY-07 · Physics Material Registry und Surface Response aus AST anbinden](../tasks/PHY.md#eng-df81c9b9)
Kanonische Aufgabe zu PHY-F08; Abnahme und Unteraufgaben in der nativen Task.

---

### PHY-F09 · Movement- und statische Treffer-Occlusion-Geometrie divergiert

**P0** **Repro offen**

**Beleg:** Nemisis DevTargetRange.cpp::hitBoxDistance verwendet axis-aligned box clip; traceDevRangeShot traversiert blocking boxes; MatchRules.cpp::resolveShot verwendet dieselbe statische Abfrage; KCC geneigte Rampen.

**Auswirkung / Risiko:** Ein AABB kann einen Bereich blockierend melden, der außerhalb einer geneigten Shape liegt. Tatsächlicher Map-Fehler muss reproduziert werden.

**Repro / Soll:** Analytische Rampen-Wedge-/AABB-Query-Parität, orientierte Collider und Öffnungen; vergleichender read-only Test auf kanonischer Collision Revision.

**Lösungsweg:** Unified World Queries pro explizitem Channel; Game übernimmt gemeinsame API. Keine Änderung von Schadens-/Netcode-Regeln in diesem Slice.

- [ ] Quellcode-Prüfstelle am tatsächlich verwendeten Consumer-Pin bestätigen
- [ ] Repro/Fixture mit Ist- und Sollwerten, Trace und Revision dokumentieren
- [ ] Korrektur und bestehende Replay-/Consumer-Gates prüfen

↳ [ENG · P0 · PHY-03 · PHY-P03 · Kanonische statische Query-Geometrie für Movement und virtuelle Trefferprüfungen](../tasks/PHY.md#eng-52135e30)
Kanonische Aufgabe zu PHY-F09; Abnahme und Unteraufgaben in der nativen Task.

↳ [NEM · P0 · PHY-09 · PHY-P03 Consumer · Range/Match auf gemeinsame World Queries migrieren](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/PHY.md#nem-f82fb27b)
Kanonische Aufgabe zu PHY-F09; Abnahme und Unteraufgaben in der nativen Task.

---

### PHY-F10 · Epsilon-Komparator und grobe Manifold-Dedup

**P0** **Repro offen**

**Beleg:** CharacterContacts.cpp:49–96 und CharacterSweeps.cpp::findEarliestSweepHits sortieren mit epsilon comparisons. appendContact dedup nach colliderId/role.

**Auswirkung / Risiko:** Potentielle strict-weak-order-Verletzung; mehrere Features eines Meshes können zusammenfallen. Kein reproduzierter Sortierabsturz behauptet.

**Repro / Soll:** Property test comparator transitivity/antisymmetry, nahezu gleiche fractions/normals, permutations; gleiche Collider-ID mit 2 relevanten Features.

**Lösungsweg:** Feste canonical keys und separater geometrischer near-merge, feature ID.

- [ ] Quellcode-Prüfstelle am tatsächlich verwendeten Consumer-Pin bestätigen
- [ ] Repro/Fixture mit Ist- und Sollwerten, Trace und Revision dokumentieren
- [ ] Korrektur und bestehende Replay-/Consumer-Gates prüfen

↳ [ENG · P0 · PHY-01 · PHY-P01a · Contact Keys, Manifold-Dedup und Sortierung härten](../tasks/PHY.md#eng-830fc422)
Kanonische Aufgabe zu PHY-F10; Abnahme und Unteraufgaben in der nativen Task.

↳ [ENG · P0 · PHY-04 · Multi-Plane Sweep-and-Slide und bounded Contact Recovery stabilisieren](../tasks/PHY.md#eng-6e50306f)
Kanonische Aufgabe zu PHY-F10; Abnahme und Unteraufgaben in der nativen Task.

---

### PHY-F11 · Unvollständige Eingabe-/Toleranzvalidierung

**P0** **Repro offen**

**Beleg:** CharacterController.cpp:401–432 yaw-Zweig, setColliderKinematics; CharacterSweeps.cpp Safety Fraction konst. 0,003F und cutoff 0,9999, mehrere Epsilons.

**Auswirkung / Risiko:** Invalides State/Geometry oder Skin-Änderung kann unvorhersehbare Korrekturen verursachen; Repro offen.

**Repro / Soll:** NaN/Inf, duplicate ID, negative/invalid extents, dt=0, verschiedene skinWidth, extrem kurze/große Sweeps, TOI am Ende.

**Lösungsweg:** Explizite validation und pro Zweck definierte Toleranz-/Recovery-Regeln.

- [ ] Quellcode-Prüfstelle am tatsächlich verwendeten Consumer-Pin bestätigen
- [ ] Repro/Fixture mit Ist- und Sollwerten, Trace und Revision dokumentieren
- [ ] Korrektur und bestehende Replay-/Consumer-Gates prüfen

↳ [ENG · P0 · PHY-01 · PHY-P01b · Collision-Toleranzen, TOI und begrenzte Recovery validieren](../tasks/PHY.md#eng-fac0bbd3)
Kanonische Aufgabe zu PHY-F11; Abnahme und Unteraufgaben in der nativen Task.

---

### PHY-F12 · Moving Shape bei null Eigenbewegung

**P0** **Repro offen**

**Beleg:** CharacterSweeps.cpp:331ff bricht bei remaining nahe null ab, relative motion in späterem findEarliestSweepHits.

**Auswirkung / Risiko:** Stationäre Character können kinematische Kontakte verpassen, abhängig von vorgeschaltetem resolve/tick order.

**Repro / Soll:** Moving wall oder vertical platform gegen stillstehende Capsule, Start/Target dt>0, swept path und end penetration.

**Lösungsweg:** Kinematische Bewegung in Candidate/Sweep-Auswertung berücksichtigen; Support/Tick-Vertrag.

- [ ] Quellcode-Prüfstelle am tatsächlich verwendeten Consumer-Pin bestätigen
- [ ] Repro/Fixture mit Ist- und Sollwerten, Trace und Revision dokumentieren
- [ ] Korrektur und bestehende Replay-/Consumer-Gates prüfen

↳ [ENG · P0 · PHY-01 · Relative Sweeps auch bei stationären Charakteren absichern](../tasks/PHY.md#eng-406004c8)
Kanonische Aufgabe zu PHY-F12; Abnahme und Unteraufgaben in der nativen Task.

↳ [ENG · P0 · PHY-05 · Moving-/Rotating-Support mit Start-/Target-Pose und lokalen Anchors](../tasks/PHY.md#eng-e4f9a8ba)
Kanonische Aufgabe zu PHY-F12; Abnahme und Unteraufgaben in der nativen Task.

---

### PHY-F13 · Engine Resize/Slide-Ende Clearance

**P0** **Repro offen**

**Beleg:** PhysicsSystem.cpp::stepCharacterMotor berechnet height vor preResolve; crouchBlocked vorbereitet, nicht gesetzt. Nemisis FacilityMotor canStandFromCrouch mit Sliding-Ausnahme.

**Auswirkung / Risiko:** Mögliche Stance- und Kontaktabweichung unter niedriger Geometrie. Slide-Ende nicht pauschal als kaputt bezeichnen.

**Repro / Soll:** Crouch release/Slide-Ende unter niedriger/diagonal geneigter Decke, feet position/height/flags messen; Replay in Engine und Game.

**Lösungsweg:** Gemeinsame TryResizeCapsule, bestätigte Stance/Camera, Profilunterschiede behalten.

- [ ] Quellcode-Prüfstelle am tatsächlich verwendeten Consumer-Pin bestätigen
- [ ] Repro/Fixture mit Ist- und Sollwerten, Trace und Revision dokumentieren
- [ ] Korrektur und bestehende Replay-/Consumer-Gates prüfen

↳ [ENG · P0 · PHY-01 · PHY-P02b · Gemeinsame Stance- und Stand-up-Clearance implementieren](../tasks/PHY.md#eng-75b2a527)
Kanonische Aufgabe zu PHY-F13; Abnahme und Unteraufgaben in der nativen Task.

↳ [NEM · P0 · PHY-10 · Authored Collision Proxy Roundtrip und gemeinsamen Facility-Motor integrieren](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/PHY.md#nem-2383a676)
Kanonische Aufgabe zu PHY-F13; Abnahme und Unteraufgaben in der nativen Task.

---

### PHY-F14 · Diskrete Sensors / Pre-solve Events

**P1** **Repro offen**

**Beleg:** RigidBodyWorld.hpp und PHYSICS_ADOPTION.md dokumentieren native pre-solve sample, kein transient pass-through; Raw capture coalesces one deepest manifold/pair.

**Auswirkung / Risiko:** Schnelle Durchquerung kann fehlen; Kontaktdepth ist kein gelöster Impuls.

**Repro / Soll:** Schmale Trigger zwischen zwei Posen, moving sensor, sleeping occupancy, remove/recreate, capacities.

**Lösungsweg:** Swept trigger path, confirmed event types und kritische vs kosmetische bounded buffers.

- [ ] Quellcode-Prüfstelle am tatsächlich verwendeten Consumer-Pin bestätigen
- [ ] Repro/Fixture mit Ist- und Sollwerten, Trace und Revision dokumentieren
- [ ] Korrektur und bestehende Replay-/Consumer-Gates prüfen

↳ [ENG · P0 · PHY-07 · PHY-P08 · Swept Trigger, Occupancy und kritische Event-Pfade entwickeln](../tasks/PHY.md#eng-efb07906)
Kanonische Aufgabe zu PHY-F14; Abnahme und Unteraufgaben in der nativen Task.

---

### PHY-F15 · Threading-Race-Risiko bei naivem Solver-Wechsel

**P1** **Repro offen**

**Beleg:** RigidBodyWorld.cpp:316–390 rawCount/rawContacts/captureOverflow ausdrücklich single-threaded.

**Auswirkung / Risiko:** Parallel callbacks ohne Adapter-Änderung unsicher; aktuell single-thread daher kein belegter Race.

**Repro / Soll:** 1/2/4 Workers erst mit sicherem capture adapter, TSan/overflow/shutdown und repeat traces.

**Lösungsweg:** Thread-local/bounded capture, deterministic merge, Core-Job-Vertrag.

- [ ] Quellcode-Prüfstelle am tatsächlich verwendeten Consumer-Pin bestätigen
- [ ] Repro/Fixture mit Ist- und Sollwerten, Trace und Revision dokumentieren
- [ ] Korrektur und bestehende Replay-/Consumer-Gates prüfen

↳ [ENG · P1 · PHY-08 · PHY-P09 · Thread-sichere Jolt Contact Capture und Job-System-Integration](../tasks/PHY.md#eng-ad0bb793)
Kanonische Aufgabe zu PHY-F15; Abnahme und Unteraufgaben in der nativen Task.

---

### PHY-F16 · Authored Mesh Collider noch nicht im untersuchten Consumer durchgängig

**P1** **Repro offen**

**Beleg:** AuthoredCollision.cpp erlaubt 1..256 explizite Box-Proxies, orthogonal/yaw; Nemisis AuthoredWorld.cpp MeshInstance dekorativ; Game GreyboxPrimitive begrenzte shape semantics.

**Auswirkung / Risiko:** Engine-Fähigkeit bedeutet nicht, dass die aktuelle Game-Map sie nutzt; kollisionskritische Meshes müssen explizit verbunden werden.

**Repro / Soll:** Studio Save/Open, Nysa/Helion mit expliziter Box/convex collision und Deko ohne collider, Spawn und Wand/Öffnung am exakt gepaarten Pin.

**Lösungsweg:** AST cook → PHY loader → Game/Studio roundtrip; #128-Gate weiter nutzen.

- [ ] Quellcode-Prüfstelle am tatsächlich verwendeten Consumer-Pin bestätigen
- [ ] Repro/Fixture mit Ist- und Sollwerten, Trace und Revision dokumentieren
- [ ] Korrektur und bestehende Replay-/Consumer-Gates prüfen

↳ [ENG · P1 · PHY-10 · PHY-P10a · Cooked Collision Shapes laden und World/Server anbinden](../tasks/PHY.md#eng-f1fec137)
Kanonische Aufgabe zu PHY-F16; Abnahme und Unteraufgaben in der nativen Task.

↳ [NEM · P0 · PHY-10 · Authored Collision Proxy Roundtrip und gemeinsamen Facility-Motor integrieren](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/PHY.md#nem-2383a676)
Kanonische Aufgabe zu PHY-F16; Abnahme und Unteraufgaben in der nativen Task.

↳ [STU · P1 · PHY-10 · PHY-P10b · Physics Inspector, Collision Authoring und Debug Draw in vorhandene Views integrieren](../../studio/tasks/PHY.md#stu-f1c84b48)
Kanonische Aufgabe zu PHY-F16; Abnahme und Unteraufgaben in der nativen Task.

---

### PHY-F17 · Ground Snap / Step / Multi-Plane unter komplexer Geometry

**P1** **Repro offen**

**Beleg:** canSnapToSurface erweitert Step-/Snap-Bereich um Ramp-Rise; Step hebt auf box maxY, Multi-plane erste zwei plus stop bei ≥3.

**Auswirkung / Risiko:** Mögliche unerwünschte Positionskorrekturen oder Momentumverlust bei neuen komplexen Shape-Klassen.

**Repro / Soll:** Große Rampen/übereinanderliegende Flächen, schräge Decke, enge Ecken, drei Contacts, moving supports.

**Lösungsweg:** Downward shape cast, Up/Forward/Down step, bounded response/recovery; Legacy-Regression.

- [ ] Quellcode-Prüfstelle am tatsächlich verwendeten Consumer-Pin bestätigen
- [ ] Repro/Fixture mit Ist- und Sollwerten, Trace und Revision dokumentieren
- [ ] Korrektur und bestehende Replay-/Consumer-Gates prüfen

↳ [ENG · P0 · PHY-05 · Ground State, Slope-Transitions und Shape-Cast Ground Snap vereinheitlichen](../tasks/PHY.md#eng-ec1ebfae)
Kanonische Aufgabe zu PHY-F17; Abnahme und Unteraufgaben in der nativen Task.

↳ [ENG · P0 · PHY-05 · Up/Forward/Down-Step-Solver und Mesh-Internal-Edges prüfen](../tasks/PHY.md#eng-f096be1b)
Kanonische Aufgabe zu PHY-F17; Abnahme und Unteraufgaben in der nativen Task.

↳ [ENG · P0 · PHY-04 · Multi-Plane Sweep-and-Slide und bounded Contact Recovery stabilisieren](../tasks/PHY.md#eng-6e50306f)
Kanonische Aufgabe zu PHY-F17; Abnahme und Unteraufgaben in der nativen Task.

---

### PHY-F18 · Raycast optional ohne expliziten Status

**P1** **Repro offen**

**Beleg:** RigidBodyWorld.cpp:741–762 optional hit; miss, invalid input/uninitialized oder stale body result können leer sein.

**Auswirkung / Risiko:** Fehler könnte wie gültige freie Query behandelt werden.

**Repro / Soll:** Ungültiger Ray, no backend, valid miss, valid hit und stale revision getrennt auslösen.

**Lösungsweg:** QueryStatus und Tick/Revision für sämtliche Query APIs.

- [ ] Quellcode-Prüfstelle am tatsächlich verwendeten Consumer-Pin bestätigen
- [ ] Repro/Fixture mit Ist- und Sollwerten, Trace und Revision dokumentieren
- [ ] Korrektur und bestehende Replay-/Consumer-Gates prüfen

↳ [ENG · P0 · PHY-03 · Gemeinsame Ray-/Shape-/Overlap-Query-API mit Filter und Fehlerstatus schneiden](../tasks/PHY.md#eng-d7a18692)
Kanonische Aufgabe zu PHY-F18; Abnahme und Unteraufgaben in der nativen Task.

---

<a name="kapitel-5"></a>

## 🟢 Behobene Regressionen

**Merge belegt**

- **ENG-REG-01** · #99: Charakter darf unter erhöhten Plattformen/Rampen absinken. Historischer Nachweis: 1,00 → 0,90 → 0,80 m in zwei Ticks.
- **ENG-REG-02** · #105: PBR-Basisfarbe erhalten, künstliches UV-Muster vermeiden.
- **ENG-REG-03** · #107: unsichtbare Weltboxen vor Vulkan-Draws filtern; Schattenwerfer gesondert prüfen.
- **ENG-REG-04** · #120: leere UI-Clips bei fraktionalen Framebuffer-Koordinaten erhalten.
- **ENG-REG-05** · #121: kurze Motor-Replays respektieren Tickbudget.

---

<a name="kapitel-6"></a>

## 🗂️ Triage-Workflow

- **Verify** · LOD-Pixelvergleich
- **Verify** · Culling/Schatten
- **Verify** · Import-Parität
- **Verify** · GPU-Lifetime
- **Triage** · Issue #6 in Contracts schneiden
- **Done · Merge** · #99
- **Done · Merge** · #105
- **Done · Merge** · #107
- **Done · Merge** · #120
- **Done · Merge** · #121

- **1 · Repro** · Exakte Revision und Umgebung festhalten
- **2 · Triage** · Ursache und zuständiges Projekt bestimmen
- **3 · Fix** · Regressionstest und begrenzte Änderung
- **4 · Verify** · Passende Abnahme und belegte Schließung

> **Diagnostik-Standard**
>
> Logs mit Backend, Frame/Tick, Ressource/Handle, Shader/Asset und Revision. Bei GPU-Fehlern Validation Layer und Repro-Preset festhalten.

---

<a name="kapitel-7"></a>

## ✍️ Neuen Bug erfassen

**ID:** ENG-BUG-XXX

**Status:** Neu / Repro / Fix / Verify / Closed

**Titel / Subsystem:** …

**Schwere:** P0 Datenverlust/Blocker · P1 Funktionsfehler · P2 Polish

**Revisionen:** Game / Engine / Pin / Build / Branch …

**Umgebung:** OS, GPU/Backend, Auflösung/DPI, Szene, Preset …

**Reproduktion:**

1. …
2. …
3. …

**Erwartet:** …

**Tatsächlich:** …

**Belege:** Log, Screenshot, Trace, Video, PR/Issue …

**Regressionstest / Fix:** …

**Verifikation und Datum:** …

Nur reproduzierbare Fehler als bestätigt markieren. Bei offenen Abnahmen ohne Repro „Prüflücke“ statt Bug verwenden. Operativen Fix als Aufgabe anlegen und diese Notiz zuordnen.

### ✅ Repro- und Fix-Check

- [ ] Repro mit Revision und Umgebung erfassen
- [ ] Erwartetes und tatsächliches Verhalten vergleichen
- [ ] Fix und Regressionstest verknüpfen

---

<a name="kapitel-8"></a>

## 🐛 MOV · Konkrete Codebefunde und Prüfrisiken

**MOV-F01 bis MOV-F25** · 05.12.2026 · Ursprüngliche 15 Befunde aus Fachanalyse 04, ergänzt um zehn weitere dort benannte Prüfstellen. **Repro/Abnahme offen**

- **Prüfstellen in diesem Abschnitt** · 9
- **P0** · 3
- **Neu ausgeführte Repros** · 0

Code-Eigenschaft bedeutet direkt aus dem gelesenen Code ableitbar, nicht reproduziertes Gameplay-Symptom. Prüfrisiko verlangt reproduzierbaren Test. Historische Merges und ältere Bugs bleiben erhalten.

---

### MOV-F01 · Input-Pump nach Fixed-Tick-Schleife

**P0**  **Prüfung offen**  **Code-Eigenschaft; Latenz nicht gemessen**

**Ist / Auswirkung:** Application führt Fixed Ticks vor onFrame aus; GameApp pollt SDL und captureFrame erst dort. Ein bereits verfügbares Event kann einen Tick verpassen; Catch-up kann den Abstand erhöhen.

**Repro:** Event mit monotonic timestamp kurz vor Tick-Grenze injizieren; reale Application-Loop, 60/165 FPS und Hitch vergleichen.

**Soll / Fix-Vertrag:** Vor Simulationsschritt erfassen und Event-Zeitfenster korrekt zuordnen; Input Age messen, keine doppelten Counts.

**Quellen:** [Application.cpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/core/Application.cpp#L30-L49) · [GameApp.cpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/GameApp.cpp#L1144-L1219)

- [ ] Exakte Revision und Build festgehalten
- [ ] Repro/Trace auf Baseline gesichert
- [ ] Fix-Kandidat mit Regression geprüft

↳ [ENG · P0 · MOV-08 · MOV-P02c · Pre-Simulation-Input-Phase und Catch-up-Timing-Vertrag integrieren](../tasks/MOV.md#eng-eef2b91b)
Kompatiblen onPollInput / PreSimulation-Callback hinzufügen, Input Pump vor anstehenden Ticks; Events anhand Zeitstempel den richtigen Tick-Intervallen zuordnen. Optionaler later pump für Presentation. Client Catch-up/Recovery von autoritativem Server-Tick trennen; PHY-08 besitzt Substep-Policy, Core später gemeinsame Scheduler. Keine heimlichen Server tick skips.

↳ [NEM · P0 · MOV-07 · MOV-P02b · Game Command Timeline auf Event-Sequenzen migrieren](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/MOV.md#nem-649efa77)
Event-Zeitfenster pro Tick und eindeutige Cursors; kurze Eingaben auch ohne Render-Tick erhalten, mehrere physische Presses explizit serialisierbar oder begrenzt als definierte Intents. Keine Wiederverwendung des neuesten held state rückwirkend für alle Catch-up-Ticks. Lastest-slot-wins nur bewusst erhalten.

↳ [NEM · P0 · MOV-00 · MOV-P01 · Movement-/Input-/Camera-Baseline mit echten Tick-Traces erfassen](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/MOV.md#nem-82340e6a)
Auf unverändertem Build die vorhandenen Replays und Dev-Range-Routen erfassen. Tickweise Input-ID/Alter, gewünschte/Pre-Collision/Confirmed Velocity, Mode/Support, Ability-Timer, Collision-Korrektur, Kamera-Pose und Profile-Hash aufzeichnen. Separat Legacy Floor, authored und Match vergleichen. Baseline ohne Tuningänderung.

---

### MOV-F06 · Input Buffer komprimiert mehrere getrennte Ereignisse

**P1**  **Prüfung offen**  **Code-Eigenschaft**

**Ist / Auswirkung:** Snapshot Sets und pending bool OR verlieren Multiplicity/Reihenfolge/Timestamps. Mouse sum und stick sample werden beim ersten Tick bzw. pro Tick konsumiert.

**Repro:** Zwei kurze Press/Release-Paare und Mouse Movement in verschiedener Reihenfolge vor demselben Tick; Event trace prüfen.

**Soll / Fix-Vertrag:** Bounded chronological InputEvent Queue und eindeutige Cursor; definierte Semantik für mehrere Aktionen pro Tick.

**Quellen:** [InputAction.hpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/include/novacore/platform/InputAction.hpp) · [InputAction.cpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/platform/InputAction.cpp) · [GameplayInputBuffer.cpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/input/GameplayInputBuffer.cpp)

- [ ] Exakte Revision und Build festgehalten
- [ ] Repro/Trace auf Baseline gesichert
- [ ] Fix-Kandidat mit Regression geprüft

↳ [ENG · P0 · MOV-07 · MOV-P02a · Timestamped Input Event Queue, Device IDs und Clock Mapping entwickeln](../tasks/MOV.md#eng-068eeb14)
Bounded monotonic InputEvent {sequence,timestampNs,device,control,kind,value}; SDL event timestamp zur Engine clock mappen, eindeutige Device Instance, Epoch/overflow policy. Snapshot-API als kompatible abgeleitete Sicht. Press/Release-Paare und Mouse displacement in Reihenfolge erhalten; getrennte Simulation/Presentation-Cursors.

↳ [NEM · P0 · MOV-07 · MOV-P02b · Game Command Timeline auf Event-Sequenzen migrieren](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/MOV.md#nem-649efa77)
Event-Zeitfenster pro Tick und eindeutige Cursors; kurze Eingaben auch ohne Render-Tick erhalten, mehrere physische Presses explizit serialisierbar oder begrenzt als definierte Intents. Keine Wiederverwendung des neuesten held state rückwirkend für alle Catch-up-Ticks. Lastest-slot-wins nur bewusst erhalten.

↳ [ENG · P0 · MOV-02 · Deterministischen Movement Intent-/Transition-Resolver entwickeln](../tasks/MOV.md#eng-3abe4eb1)
Eindeutige Intent Tickets mit sequence, createdTick, expiresTick, consumed; priorisierte Transition Requests mit reason/priority/charge semantics. Engine kennt generische Operationen; Game legt exklusive oder ausdrücklich kombinierbare Aktionen fest. Snapshot und Replays speichern konsumierte IDs. Input-Epoch berücksichtigt Reset.

---

### MOV-F07 · Stick-Look-Geschwindigkeit hängt von Tickrate ab

**P1**  **Prüfung offen**  **Code-Eigenschaft / Rechenbeispiel**

**Ist / Auswirkung:** Full stick X 2,4°/tick =144°/s bei 60 Hz, 288°/s bei 120 Hz; Y analog 2°/tick.

**Repro:** Je 1 s full/half stick bei 60,120,128 Hz, gleiche Settings.

**Soll / Fix-Vertrag:** degrees/sec × dt; Baseline 60 Hz kalibriert erhalten; Mouse displacement ohne dt.

**Quellen:** [InputBindings.cpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/input/InputBindings.cpp#L150-L154) · [InputCommandBuilder.cpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/input/InputCommandBuilder.cpp#L70-L86) · [GameplayInputBuffer.cpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/input/GameplayInputBuffer.cpp)

- [ ] Exakte Revision und Build festgehalten
- [ ] Repro/Trace auf Baseline gesichert
- [ ] Fix-Kandidat mit Regression geprüft

↳ [ENG · P1 · MOV-07 · Radiale Deadzones, Response Curves und tickrate-unabhängigen Stick Look einführen](../tasks/MOV.md#eng-b6ebd5dd)
Raw radial deadzone vor sensitivity, remap (r−d)/(1−d), curve exponent/profile, outer deadzone und hysteresis. Look als degrees/sec * fixed dt, Mouse displacement ohne dt. Last meaningful activity pro Device statt first active action; Drift darf UI nicht umschalten.

---

### MOV-F14 · SDL3 Gamepad Button Constants stimmen teilweise nicht

**P0**  **Prüfung offen**  **Schnittstellen-Mismatch; reale Geräteprüfung offen**

**Ist / Auswirkung:** Engine reicht native Button IDs durch. Game LeftStick=8 vs SDL3 LeftStick=7; shoulders 4/5 vs 9/10. 4/5 entsprechen Back/Guide im SDL3 enum.

**Repro:** Symbolische SDL enum fixtures und tatsächliche LeftStick-/Shoulder-/Back-/Guide-Eingaben mit einem Gamepad.

**Soll / Fix-Vertrag:** Symbolischer Adapter, gepinnte SDL-Version als maßgeblicher Vertrag; keine kopierten Magic Numbers.

**Quellen:** [InputBindings.hpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/include/nemisis/input/InputBindings.hpp) · [Window.cpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/platform/Window.cpp#L179-L204) · [SDL_GamepadButton](https://wiki.libsdl.org/SDL3/SDL_GamepadButton)

- [ ] Exakte Revision und Build festgehalten
- [ ] Repro/Trace auf Baseline gesichert
- [ ] Fix-Kandidat mit Regression geprüft

↳ [ENG · P0 · MOV-07 · MOV-P06 · SDL Gamepad Lifecycle, Mapping und Focus-Recovery härten](../tasks/MOV.md#eng-ca282dd4)
Symbolischer SDL-to-Engine-Control-Adapter, Physical/Logical-Keycode-Konvention, RAII Device Registry (open/close, hotplug, instance ownership); Focus Loss / disconnect neutral state und epoch, desired vs actual relative mouse state mit kontrolliertem retry. Prüfen, ob weitere SDL-Lifecycle-Pfade existieren. Nicht ungeprüft globale SDL Ownership ändern.

↳ [NEM · P0 · MOV-07 · MOV-P05 · Nemisis Sprint/Tactical Sprint, Slide/Dash und Settings wirksam anbinden](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/MOV.md#nem-03135b37)
Defaults/Benutzer-Overrides in Action Assets migrieren. Sprint vs. Tactical Sprint mit definierter Double-Tap/Toggle-Policy; kontextabhängige Jump/Dash/Slide Intents statt mehrere unabhängige physische Presses. HoldToSprint/ToggleAds wirklich konsumieren, Settings-UI benennt nicht implementierte Aim-Assist-Optionen korrekt; keine Aim-Assist-Implementierung ohne separate Fairnessentscheidung.

---

### MOV-F15 · Gamepad-Lifecycle und per-device State nicht vollständig belegt

**P1**  **Prüfung offen**  **Prüfrisiko**

**Ist / Auswirkung:** Untersuchter Window-Pfad enthält kein explizites Open/Close und Snapshot unterscheidet Control-IDs nicht nach konkreter Instance; andere Pfade oder SDL-Verhalten vor Änderung prüfen.

**Repro:** Mehrere Gamepads anschließen, Button/Axis je Instance, Disconnect während held state.

**Soll / Fix-Vertrag:** RAII Registry, per-device neutral state und reale Hardware-Akzeptanz.

**Quellen:** [Window.cpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/platform/Window.cpp#L70-L223) · [InputAction.hpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/include/novacore/platform/InputAction.hpp) · [SDL_OpenGamepad](https://wiki.libsdl.org/SDL3/SDL_OpenGamepad) · [SDL_CloseGamepad](https://wiki.libsdl.org/SDL3/SDL_CloseGamepad)

- [ ] Exakte Revision und Build festgehalten
- [ ] Repro/Trace auf Baseline gesichert
- [ ] Fix-Kandidat mit Regression geprüft

↳ [ENG · P0 · MOV-07 · MOV-P06 · SDL Gamepad Lifecycle, Mapping und Focus-Recovery härten](../tasks/MOV.md#eng-ca282dd4)
Symbolischer SDL-to-Engine-Control-Adapter, Physical/Logical-Keycode-Konvention, RAII Device Registry (open/close, hotplug, instance ownership); Focus Loss / disconnect neutral state und epoch, desired vs actual relative mouse state mit kontrolliertem retry. Prüfen, ob weitere SDL-Lifecycle-Pfade existieren. Nicht ungeprüft globale SDL Ownership ändern.

---

### MOV-F17 · Deceleration-Parameter hat im Default keine eigene Wirkung

**P1**  **Prüfung offen**  **Code-Eigenschaft**

**Ist / Auswirkung:** max(acceleration, groundDeceleration) bei 46/68 vs 38 bedeutet keine Auswahl eigenständiger Verzögerung.

**Repro:** Deceleration variieren unterhalb 46/68, Bremskurve und Parametereinfluss messen.

**Soll / Fix-Vertrag:** Separate Braking-/Turn-/Acceleration-Policy, A/B vor Balanceänderung.

**Quellen:** [MovementSystem.cpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/movement/MovementSystem.cpp#L406-L428) · [MovementTuning.hpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/include/nemisis/movement/MovementTuning.hpp)

- [ ] Exakte Revision und Build festgehalten
- [ ] Repro/Trace auf Baseline gesichert
- [ ] Fix-Kandidat mit Regression geprüft

↳ [ENG · P1 · MOV-03 · Ground Acceleration, Braking, Turning und Friction als gemeinsame Profile entwickeln](../tasks/MOV.md#eng-337a53f9)
Longitudinale Beschleunigung, Bremsung, laterale Kontrolle und passive Reibung getrennt parametrisieren. Den bestehenden Ansatz als Legacy Profile behalten. Angle alignment 0,35 (~69,5°) charakterisieren, kontinuierliche Kurve nur nach A/B-Test. Surface traction aus PHY statt eigener Materialregeln.

---

### MOV-F19 · Focus Loss / Disconnect Recovery nicht explizit vollständig

**P1**  **Prüfung offen**  **Prüfrisiko**

**Ist / Auswirkung:** Kein expliziter focus-lost clear im untersuchten Switch; Device removal entfernt Registry ID, Snapshot-State wird dort nicht pro Device neutralisiert. SDL kann weitere Events liefern, reale Wirkung offen.

**Repro:** Alt-Tab/Fokuswechsel bei held W/Mouse und Controller Disconnect mit Ausschlag.

**Soll / Fix-Vertrag:** Input Epoch/neutral state; kein stuck input, kein synthetischer Press bei regain.

**Quellen:** [Window.cpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/platform/Window.cpp#L112-L224) · [GameplayInputBuffer.cpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/input/GameplayInputBuffer.cpp)

- [ ] Exakte Revision und Build festgehalten
- [ ] Repro/Trace auf Baseline gesichert
- [ ] Fix-Kandidat mit Regression geprüft

↳ [ENG · P0 · MOV-07 · MOV-P06 · SDL Gamepad Lifecycle, Mapping und Focus-Recovery härten](../tasks/MOV.md#eng-ca282dd4)
Symbolischer SDL-to-Engine-Control-Adapter, Physical/Logical-Keycode-Konvention, RAII Device Registry (open/close, hotplug, instance ownership); Focus Loss / disconnect neutral state und epoch, desired vs actual relative mouse state mit kontrolliertem retry. Prüfen, ob weitere SDL-Lifecycle-Pfade existieren. Nicht ungeprüft globale SDL Ownership ändern.

↳ [NEM · P0 · MOV-07 · MOV-P02b · Game Command Timeline auf Event-Sequenzen migrieren](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/MOV.md#nem-649efa77)
Event-Zeitfenster pro Tick und eindeutige Cursors; kurze Eingaben auch ohne Render-Tick erhalten, mehrere physische Presses explizit serialisierbar oder begrenzt als definierte Intents. Keine Wiederverwendung des neuesten held state rückwirkend für alle Catch-up-Ticks. Lastest-slot-wins nur bewusst erhalten.

---

### MOV-F21 · Dominant Device folgt erster aktiver Aktion statt letzter meaningful activity

**P1**  **Prüfung offen**  **Code-Eigenschaft**

**Ist / Auswirkung:** dominantDevice iteriert feste Action-Liste und gibt erste aktive device Art zurück; input system lastActiveDevice anders.

**Repro:** Keyboard held, dann Controller meaningful input, anschließend drift; UI-Gerät beobachten.

**Soll / Fix-Vertrag:** Per-device meaningful timestamp + Hysteresis; Input Source Arbitration explizit.

**Quellen:** [InputCommandBuilder.cpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/input/InputCommandBuilder.cpp#L29-L69) · [Input.cpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/platform/Input.cpp)

- [ ] Exakte Revision und Build festgehalten
- [ ] Repro/Trace auf Baseline gesichert
- [ ] Fix-Kandidat mit Regression geprüft

↳ [ENG · P1 · MOV-07 · Radiale Deadzones, Response Curves und tickrate-unabhängigen Stick Look einführen](../tasks/MOV.md#eng-b6ebd5dd)
Raw radial deadzone vor sensitivity, remap (r−d)/(1−d), curve exponent/profile, outer deadzone und hysteresis. Look als degrees/sec * fixed dt, Mouse displacement ohne dt. Last meaningful activity pro Device statt first active action; Drift darf UI nicht umschalten.

↳ [ENG · P0 · MOV-07 · MOV-P06 · SDL Gamepad Lifecycle, Mapping und Focus-Recovery härten](../tasks/MOV.md#eng-ca282dd4)
Symbolischer SDL-to-Engine-Control-Adapter, Physical/Logical-Keycode-Konvention, RAII Device Registry (open/close, hotplug, instance ownership); Focus Loss / disconnect neutral state und epoch, desired vs actual relative mouse state mit kontrolliertem retry. Prüfen, ob weitere SDL-Lifecycle-Pfade existieren. Nicht ungeprüft globale SDL Ownership ändern.

---

### MOV-F22 · Movement-Tuning ohne vollständige Domänenvalidierung

**P0**  **Prüfung offen**  **Code-Eigenschaft; ungültige Werte nicht ausgeführt**

**Ist / Auswirkung:** Loader übernimmt numberOr, setTuning direct assign; keine vollständige Range-/cross-field-Validierung.

**Repro:** Negative, nichtendliche oder min>max Parameter (sicher im Test), reload und prior valid profile prüfen.

**Soll / Fix-Vertrag:** Schema validation, bounded finite values, atomare publication und last-known-good.

**Quellen:** [MovementConfig.cpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/movement/MovementConfig.cpp) · [MovementSystem.cpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/movement/MovementSystem.cpp#L255-L265)

- [ ] Exakte Revision und Build festgehalten
- [ ] Repro/Trace auf Baseline gesichert
- [ ] Fix-Kandidat mit Regression geprüft

↳ [ENG · P0 · MOV-09 · MOV-P07a · Versioniertes, validiertes Movement Profile Asset definieren](../tasks/MOV.md#eng-baf0d5d9)
Canonical profile schema mit eindeutigen SI-Einheiten, schema/revision/hash, bounds/finite/cross-field checks, ability refs und tickrate. Seconds in Authoring, kanonische Tick deadlines mit dokumentierter rounding policy. AST Registry/Hot Reload nutzen; last-known-good bei Fehler. Keine neuen Defaults ohne Freigabe.

---

<a name="kapitel-9"></a>

## 📚 Quellen & Belege

- [#99](https://github.com/YoungJibbit95/Novacore-Engine/pull/99)
- [#104](https://github.com/YoungJibbit95/Novacore-Engine/pull/104)
- [#105](https://github.com/YoungJibbit95/Novacore-Engine/pull/105)
- [#107](https://github.com/YoungJibbit95/Novacore-Engine/pull/107)
- [#120](https://github.com/YoungJibbit95/Novacore-Engine/pull/120)
- [#121](https://github.com/YoungJibbit95/Novacore-Engine/pull/121)
- [Issue #6](https://github.com/YoungJibbit95/Novacore-Engine/issues/6)

- [Renderer Backend · Audit-SHA](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/render/VulkanBackend.cpp)
- [Transfer Commands · Audit-SHA](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/render/vulkan/resources/VulkanTransferCommands.cpp)
- [Material Texture Owner · Audit-SHA](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/render/VulkanMaterialTextures.cpp)
- [GPU Mesh Store · Audit-SHA](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/render/vulkan/resources/mesh/GpuMeshStore.cpp)
- [Mesh Pass · Audit-SHA](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/render/vulkan/passes/mesh/MeshPass.cpp)
- [Asset Streamer · Audit-SHA](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/assets/AssetStreamer.cpp)
- [Device Context · Audit-SHA](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/render/vulkan/device/VulkanDeviceContext.cpp)
- [Renderer API · Audit-SHA](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/include/novacore/render/Renderer.hpp)
- [VMA Staging · Audit-SHA](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/cmake/VmaStaging.cmake)

- [Mesh Catalog](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/render/Mesh.cpp)
- [glTF Source](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/assets/import/gltf/GltfSource.cpp)
- [glTF Accessors](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/assets/import/gltf/GltfAccessors.cpp)
- [glTF Document / Node-Normalen](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/assets/GltfDocument.cpp#L617-L624)
- [glTF Instance Assembly](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/assets/GltfDocument.cpp#L1302-L1348)
- [glTF Animation Bridge](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/assets/GltfAnimationBridge.cpp#L96-L132)
- [Asset Metadata](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/assets/GltfMetadata.cpp)
- [Image Decoder](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/assets/ImageDecoder.cpp)
- [Static Preview Limits](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/assets/StaticWorldMesh.cpp)
- [FileSystem](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/io/FileSystem.cpp)
- [ProjectAssetPath](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/assets/ProjectAssetPath.hpp)
- [Nemisis Loading Worker](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/GameApp.cpp#L1915-L2021)
- [Game Asset Bindings](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/assets/DevAssetBindings.cpp)
- [Game Catalog](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/assets/GameAssetCatalog.cpp)
- [Authored Meshes](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/world/AuthoredMeshes.cpp)
- [World Mesh Resources](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/assets/WorldMeshResources.cpp)
- [Physics CMake](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/physics/CMakeLists.txt)
- [CharacterController API](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/include/novacore/physics/CharacterController.hpp)
- [PhysicsSystem API](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/include/novacore/physics/PhysicsSystem.hpp)
- [RigidBodyWorld API](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/include/novacore/physics/RigidBodyWorld.hpp)
- [Character Controller](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/physics/CharacterController.cpp)
- [Character Sweeps](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/physics/character/CharacterSweeps.cpp)
- [Contact Handling](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/physics/character/CharacterContacts.cpp)
- [Sweep Footprint](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/physics/character/CharacterSweepFootprint.cpp)
- [Character Probes](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/physics/character/CharacterProbes.cpp)
- [Geometry helpers](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/physics/character/CharacterGeometry.hpp)
- [Motor](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/physics/PhysicsSystem.cpp)
- [Jolt Adapter](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/physics/RigidBodyWorld.cpp)
- [AuthoredCollision](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/physics/authoring/AuthoredCollision.cpp)
- [Jolt Build](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/cmake/Physics.cmake)
- [CharacterVirtual Test](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tests/character_virtual_comparison.cpp)
- [KCC Tests](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tests/physics_kcc_tests.cpp)
- [RigidBody Tests](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tests/rigid_body_tests.cpp)
- [Physics Adoption · historische Evidenz](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/docs/recovery/PHYSICS_ADOPTION.md)
- [Modular Architecture](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/docs/architecture/MODULAR_ARCHITECTURE.md)

- [Facility Motor](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/movement/FacilityMotor.cpp)
- [GreyboxCollision](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/dev/GreyboxCollision.cpp)
- [Greybox Query API](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/include/nemisis/dev/GreyboxCollision.hpp)
- [Movement System](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/movement/MovementSystem.cpp)
- [GameApp fixed tick](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/GameApp.cpp#L456-L588)
- [DevRange Rigid Bodies](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/dev/DevRangeRigidBodies.cpp)
- [AuthoredWorld](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/world/AuthoredWorld.cpp)
- [MatchRules](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/net/MatchRules.cpp)
- [Match History API](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/include/nemisis/net/MatchRules.hpp)
- [MatchSimulation](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/net/MatchSimulation.cpp)
- [Matchserver timing](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/net/FacilityMatch.cpp)
- [FacilityMatchClient](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/net/FacilityMatchClient.cpp)
- [Range Query Geometry](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/dev/DevTargetRange.cpp)
- [PrivateMatch](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/net/PrivateMatch.cpp)

**MOV · Quellcode-Audit (05.12.2026, feste Revisionen)**

- [Application.cpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/core/Application.cpp)
- [Application.hpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/include/novacore/core/Application.hpp)
- [FixedStep.cpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/core/FixedStep.cpp)
- [Window.cpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/platform/Window.cpp)
- [InputAction.hpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/include/novacore/platform/InputAction.hpp)
- [InputAction.cpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/platform/InputAction.cpp)
- [Input.cpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/platform/Input.cpp)
- [PhysicsSystem.hpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/include/novacore/physics/PhysicsSystem.hpp)
- [PhysicsSystem.cpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/physics/PhysicsSystem.cpp)
- [CharacterMotorReplay.cpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/physics/replay/CharacterMotorReplay.cpp)
- [MovementSystem.cpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/movement/MovementSystem.cpp)
- [FacilityMotor.cpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/movement/FacilityMotor.cpp)
- [GameplayInputBuffer.cpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/input/GameplayInputBuffer.cpp)
- [InputCommandBuilder.cpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/input/InputCommandBuilder.cpp)
- [PlayerView.cpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/player/PlayerView.cpp)
- [PlayerCameraRig.cpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/player/PlayerCameraRig.cpp)
- [FacilityMatchClient.cpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/net/FacilityMatchClient.cpp)
- [SDL_GamepadButton](https://wiki.libsdl.org/SDL3/SDL_GamepadButton)
- [SDL_KeyboardEvent](https://wiki.libsdl.org/SDL3/SDL_KeyboardEvent)
- [SDL_MouseMotionEvent](https://wiki.libsdl.org/SDL3/SDL_MouseMotionEvent)
- [SDL_OpenGamepad](https://wiki.libsdl.org/SDL3/SDL_OpenGamepad)
- [SDL_CloseGamepad](https://wiki.libsdl.org/SDL3/SDL_CloseGamepad)
- [SDL_SetWindowRelativeMouseMode](https://wiki.libsdl.org/SDL3/SDL_SetWindowRelativeMouseMode)

---

<a name="kapitel-10"></a>

## 🐛 NET · 18 technische Befunde und Prüfstellen

**Quellcode-Befunde, keine neu ausgeführten Repros.** „Ist“ bezeichnet belegte Implementierungseigenschaften; Wirkung/Schwere muss im angegebenen Test gemessen werden. NET-F07 ist derselbe Sachverhalt wie PHY-F09.

- **NET-F01 · Generischer Transport nicht durchgehend im Matchpfad** · P0 · Novacore · Repro offen
- **NET-F02 · Command-Gap blockiert neuere Eingaben** · P0 · Nemisis · Repro offen
- **NET-F03 · Command-Rückstau bleibt bestehen** · P0 · Nemisis · Repro offen
- **NET-F04 · Pending Queue verwirft neue Eingaben bei Kapazität** · P0 · Nemisis · Repro offen
- **NET-F05 · Rewind-Zeit nur begrenzt servervalidiert** · P0 · Nemisis · Repro offen
- **NET-F06 · Vier feste virtuelle Hit Zones statt poseabhängigem Rig** · P0 · Nemisis · Repro offen
- **NET-F07 · Movement und statische virtuelle Treffer-Occlusion weichen ab** · P0 · Nemisis · Repro offen
- **NET-F08 · Simultane Gameplay-Ereignisse nicht ausdrücklich neutral definiert** · P0 · Nemisis · Repro offen
- **NET-F09 · Remote Root und Animation auf verschiedenen Timelines** · P1 · Nemisis · Repro offen
- **NET-F10 · Begrenzte Playback-History ohne adaptive Timeline** · P1 · Novacore · Repro offen
- **NET-F11 · Regelmäßige Full Match Snapshots** · P1 · Novacore · Repro offen
- **NET-F12 · Remote Velocity quantisiert mit begrenztem Bereich** · P1 · Nemisis · Repro offen
- **NET-F13 · Geschützter Transport nicht nachgewiesen** · P1 · Novacore · Repro offen
- **NET-F14 · Socket-Ergebnisse nicht ausreichend unterscheidbar** · P1 · Novacore · Repro offen
- **NET-F15 · Feedback teilweise über Counter-Differenzen** · P1 · Nemisis · Repro offen
- **NET-F16 · Keine durchgehende Congestion-/Pacing-/Quality-Architektur** · P1 · Novacore · Repro offen
- **NET-F17 · Kompatibilität nicht über vollständiges Match Manifest abgesichert** · P1 · Nemisis · Repro offen
- **NET-F18 · Snapshot-/Baseline-Speichergrenzen und Sortiervertrag skalieren begrenzt** · P2 · Novacore · Repro offen

### NET-F01 · Generischer Transport nicht durchgehend im Matchpfad

**P0** **Repro offen**

**Quelle:** `Engine Client.cpp/Server.cpp; Protocol.cpp; FacilityMatch.cpp; FacilityMatchClient.cpp` · Quellcode-Audit 05./06.12.2026

**Ist:** Engine ClientSession speichert Host/Port und Connecting; ServerWorld zählt Ticks. Match läuft tatsächlich über eigenen Matchcodec und DatagramSocket. Engine ACK/Delta-Verträge sind im Hauptpfad nicht vollständig integriert.

**Repro / Test:** Vergleiche CMake-Quellen und Aufrufpfade; derselbe 1v1-/6v6-Consumer auf Legacy und Adapter.

**Soll / Fix:** Transport-Fassade und kompatible Migration, kein Rewrite.

↳ [ENG · P0 · NET-02 · Schmales Transport Interface mit Local/InMemory/Test Backends](../tasks/NET.md#eng-168fbc87)
Schmales Transport Interface mit Local/InMemory/Test Backends

↳ [ENG · P1 · NET-02 · NET-P05 · GameNetworkingSockets optional als Production-Kandidat evaluieren](../tasks/NET.md#eng-26b6f83e)
NET-P05 · GameNetworkingSockets optional als Production-Kandidat evaluieren

↳ [NEM · P1 · NET-07 · NET-P08c · Nemisis Match-Snapshots auf generische Replication migrieren](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/NET.md#nem-8c24caf5)
NET-P08c · Nemisis Match-Snapshots auf generische Replication migrieren

### NET-F10 · Begrenzte Playback-History ohne adaptive Timeline

**P1** **Repro offen**

**Quelle:** `RemoteMatchPlayback.hpp; FacilityMatchClient.cpp#L77-L129; InterpolationBuffer.hpp` · Quellcode-Audit 05./06.12.2026

**Ist:** Zwei Samples, Cursor clamp; pro Poll nur neuester Snapshot für Authority, ältere nicht generell für Playback. Engine fractional API existiert.

**Repro / Test:** Variierende Arrival Times, Reordering und Loss; age/underrun/hold vergleichen.

**Soll / Fix:** Mehrsample History, adaptive delay, bounded extrapolation und lifecycle resets.

↳ [ENG · P1 · NET-06 · NET-P06a · Mehrsample-Playback, Jitter Buffer und bounded Extrapolation](../tasks/NET.md#eng-016527ce)
NET-P06a · Mehrsample-Playback, Jitter Buffer und bounded Extrapolation

### NET-F11 · Regelmäßige Full Match Snapshots

**P1** **Repro offen**

**Quelle:** `FacilityMatch.cpp::broadcast; FacilityMatchCodec.cpp::encodeMatch; SnapshotReplication.cpp` · Quellcode-Audit 05./06.12.2026

**Ist:** Eigener Vollzustand pro Client; Engine kann Component Deltas und Baseline Store, aber kein Live-Baseline-Consumer im Matchpfad.

**Repro / Test:** Bytes nach Komponenten, Full vs Delta und verlorene Baselines messen.

**Soll / Fix:** Bestätigte Baselines, Keyframe Recovery, feldbasierte Deltas.

↳ [ENG · P1 · NET-07 · NET-P08a · Acknowledged Baseline Lifecycle und Keyframe Recovery](../tasks/NET.md#eng-bbc1c849)
NET-P08a · Acknowledged Baseline Lifecycle und Keyframe Recovery

↳ [ENG · P1 · NET-07 · NET-P08b · Field-level Deltas, Packetization und bounded Snapshot Buffers](../tasks/NET.md#eng-1060967d)
NET-P08b · Field-level Deltas, Packetization und bounded Snapshot Buffers

↳ [NEM · P1 · NET-07 · NET-P08c · Nemisis Match-Snapshots auf generische Replication migrieren](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/NET.md#nem-8c24caf5)
NET-P08c · Nemisis Match-Snapshots auf generische Replication migrieren

### NET-F13 · Geschützter Transport nicht nachgewiesen

**P1** **Repro offen**

**Quelle:** `FacilityMatch.cpp::handshake; Protocol.cpp::packetChecksum` · Quellcode-Audit 05./06.12.2026

**Ist:** Endpoint/Slot/Token und FNV Checksum vorhanden, aber keine kryptografische Nachrichtenintegrität/Authentifizierung im untersuchten Pfad.

**Repro / Test:** Defensiver Security Review und isolierte Parser-/Session-Tests; keine öffentliche Freigabe ohne Nachweis.

**Soll / Fix:** Etablierte geschützte Transport-Library und Session/Epoch/Identity-Vertrag, keine eigene Kryptografie.

↳ [ENG · P1 · NET-03 · Geschützte Session-, Connection- und Epoch-Verträge integrieren](../tasks/NET.md#eng-19ca9db9)
Geschützte Session-, Connection- und Epoch-Verträge integrieren

↳ [ENG · P1 · NET-02 · NET-P05 · GameNetworkingSockets optional als Production-Kandidat evaluieren](../tasks/NET.md#eng-26b6f83e)
NET-P05 · GameNetworkingSockets optional als Production-Kandidat evaluieren

### NET-F14 · Socket-Ergebnisse nicht ausreichend unterscheidbar

**P1** **Repro offen**

**Quelle:** `LocalDatagram.cpp::receive/send; FacilityMatch.cpp::run; FacilityMatchClient.cpp::tick` · Quellcode-Audit 05./06.12.2026

**Ist:** Leeres Optional bei WouldBlock, temporärem Fehler oder oversize; Poll bricht ab. Send void; tatsächliche Delivery nicht gemessen.

**Repro / Test:** Oversized/temporäre Fehler vor gültigem Datagramm; Poll und outcome counters prüfen.

**Soll / Fix:** Typed status und bounded drain; send outcome metrics.

↳ [ENG · P0 · NET-02 · Datagram-Socket Status, Payload Budget und begrenzte Receive-Batches härten](../tasks/NET.md#eng-6ee955f2)
Datagram-Socket Status, Payload Budget und begrenzte Receive-Batches härten

### NET-F16 · Keine durchgehende Congestion-/Pacing-/Quality-Architektur

**P1** **Repro offen**

**Quelle:** `FacilityMatch.cpp::run/broadcast; Protocol.cpp` · Quellcode-Audit 05./06.12.2026

**Ist:** Feste Snapshotintervalle; Stats umfassen Tick/Bytes, nicht vollständige Connection Quality und Queue Age.

**Repro / Test:** Emulierte Bandbreitenengpässe und Jitter, beobachte queue age, stale snapshot und input backlog.

**Soll / Fix:** Backend Congestion/Pacing verwenden, App priorisiert und begrenzt queues; keine konkurrierende Steuerung.

↳ [ENG · P1 · NET-08 · Connection Quality, Send Pacing und adaptive Snapshot Budgets](../tasks/NET.md#eng-c46aafb8)
Connection Quality, Send Pacing und adaptive Snapshot Budgets

### NET-F18 · Snapshot-/Baseline-Speichergrenzen und Sortiervertrag skalieren begrenzt

**P2** **Repro offen**

**Quelle:** `SnapshotReplication.cpp#L220-L355 und #L543-L608; SnapshotReplication.hpp` · Quellcode-Audit 05./06.12.2026

**Ist:** 4 MiB Codec; Max entity/component counts, Full Copies und Gesamtbudget erst nach Write. Baseline Store 32 Full States. Sequence wrap muss innerhalb gültiger Session begrenzt bleiben.

**Repro / Test:** Große gültige/ungültige Komponenten, kumuliertes Bytebudget, stale baseline und wrap, Peak RAM/Allocations messen.

**Soll / Fix:** Preflight total bytes, bounded writer/store, shared immutable state und Session-relative Sequenzen.

↳ [ENG · P0 · NET-03 · Versionierte Codec-/Parser-Validierung und Paketgrenzen vereinheitlichen](../tasks/NET.md#eng-02b6bcb8)
Versionierte Codec-/Parser-Validierung und Paketgrenzen vereinheitlichen

↳ [ENG · P1 · NET-07 · NET-P08a · Acknowledged Baseline Lifecycle und Keyframe Recovery](../tasks/NET.md#eng-bbc1c849)
NET-P08a · Acknowledged Baseline Lifecycle und Keyframe Recovery

↳ [ENG · P1 · NET-07 · NET-P08b · Field-level Deltas, Packetization und bounded Snapshot Buffers](../tasks/NET.md#eng-1060967d)
NET-P08b · Field-level Deltas, Packetization und bounded Snapshot Buffers

- **Reproduzieren** · exakte Revision, Map, Seed und Netzwerkbedingungen
- **Isolieren** · erster abweichender Command/Query/Snapshot und Life/Revision
- **Korrigieren** · kanonischen Task nutzen und kleinsten Fix prüfen
- **Abnehmen** · Regression, Consumer und tatsächliche Hardware/WAN getrennt

**🔗 NET-Quellen · feste Audit-Revisionen**

- [engine/src/net/CMakeLists.txt](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/net/CMakeLists.txt)
- [engine/src/net/LocalDatagram.cpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/net/LocalDatagram.cpp)
- [engine/include/novacore/net/LocalDatagram.hpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/include/novacore/net/LocalDatagram.hpp)
- [engine/src/net/Client.cpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/net/Client.cpp)
- [engine/src/net/Server.cpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/net/Server.cpp)
- [engine/src/net/Protocol.cpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/net/Protocol.cpp)
- [engine/include/novacore/net/Protocol.hpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/include/novacore/net/Protocol.hpp)
- [engine/src/net/BitStream.cpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/net/BitStream.cpp)
- [engine/src/net/SnapshotReplication.cpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/net/SnapshotReplication.cpp)
- [engine/include/novacore/net/SnapshotReplication.hpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/include/novacore/net/SnapshotReplication.hpp)
- [engine/include/novacore/net/SequenceBuffer.hpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/include/novacore/net/SequenceBuffer.hpp)
- [engine/include/novacore/net/InterpolationBuffer.hpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/include/novacore/net/InterpolationBuffer.hpp)
- [tests/netcode_tests.cpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tests/netcode_tests.cpp)
- [docs/recovery/ROADMAP.md](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/docs/recovery/ROADMAP.md)

---

<a name="kapitel-11"></a>

## 🐛 SRV · Befunde und Produktionsprüfrisiken · 06.12.2026

**20 ursprüngliche Audit-IDs SRV-F01–F20.** Code-Eigenschaft ist nicht gleich neu reproduzierter Laufzeitbug. P0/P1/P2 sind vorgeschlagene Prioritäten, alle neuen Nachweise offen.

> **Prüfgrenze**
>
> Keine neuen Builds, Stalls, Security-, WAN- oder Hardware-Tests ausgeführt. Vor dem Fix mit exaktem SHA, Build, Profil, Map, Seed und Trace reproduzieren. Keine bestehende Bug-/Merge-Historie umschreiben.

- **SRV-F01 · Generische Engine Server Runtime ist ein Scaffold** · P0 · Prüfung offen
- **SRV-F02 · isHeadless und maxFrames entsprechen nicht dem Server-Tick-Vertrag** · P0 · Prüfung offen
- **SRV-F03 · Verstreute 60-Hz-Konstanten** · P0 · Prüfung offen
- **SRV-F04 · Deadline Rebase ohne vollständige Zeitabweichungs-Telemetrie** · P0 · Prüfung offen
- **SRV-F05 · Graceful Shutdown und Drain fehlen** · P0 · Prüfung offen
- **SRV-F06 · Lobby ohne globale Lifetime Deadline** · P0 · Prüfung offen
- **SRV-F07 · Playing Peer Timeout unterbricht Match** · P0 · Prüfung offen
- **SRV-F08 · Terminales Result ohne Receipt/Persistenz** · P0 · Prüfung offen
- **SRV-F09 · Monolithisches statisches Engine Target** · P1 · Prüfung offen
- **SRV-F10 · Relative Map-Pfade und fehlendes unabhängiges Server Package** · P1 · Prüfung offen
- **SRV-F11 · Mutable Match-History und Map Resource nicht getrennt** · P1 · Prüfung offen
- **SRV-F12 · Match-Profil aus Defaults/Prototype Registry** · P1 · Prüfung offen
- **SRV-F13 · Globales Receive-Budget ohne vollständige Peer-Fairness** · P1 · Prüfung offen
- **SRV-F14 · RoundStats misst Work, nicht Deadline** · P1 · Prüfung offen
- **SRV-F15 · Feste Respawn-Positionen ohne allgemeine aktuelle Occupancy-Prüfung** · P1 · Prüfung offen
- **SRV-F16 · Headless Debug CI ist kein Linux-Release-Deployment-Gate** · P1 · Prüfung offen
- **SRV-F17 · Synchrones Logging im Serverpfad** · P1 · Prüfung offen
- **SRV-F18 · Process Supervisor und Fleet Lifecycle nicht nachgewiesen** · P2 · Prüfung offen
- **SRV-F19 · Unbekannte Dauerlast- und Multi-Match-Grenzen** · P2 · Prüfung offen
- **SRV-F20 · Probes und Private Bots noch kein allgemeines Load Harness** · P2 · Prüfung offen

---

### SRV-F01 — Generische Engine Server Runtime ist ein Scaffold

**P0** · **Nachweis offen**

**Ist / belegt:** DedicatedServerApp ruft ServerWorld::tick auf; dieser erhöht nur tickCount_. Kein Socket/World/Match Host in diesem Pfad. Nemisis besitzt dagegen den echten Host.

**Auswirkung / Prüfrisiko:** Engine besitzt noch keine wiederverwendbare Dedicated-Runtime mit echtem Match Consumer.

**Reproduktion und Soll:** Scaffold tickbasiert starten und prüfen, welche Runtime-Aufgaben tatsächlich ausgeführt werden. Erwartet: Engine Sample und Nemisis können denselben Host-Vertrag verwenden.

**Revision:** Engine `b1d6397`, Game `2abcee7` (jeweilige Quelle).

- [server/src/main.cpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/server/src/main.cpp)
- [engine/src/net/Server.cpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/net/Server.cpp)
- [engine/include/novacore/net/Server.hpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/include/novacore/net/Server.hpp)

- [ ] Exakten Repro und Ausgangstrace dokumentieren
- [ ] Erwarteten Vertrag und minimalen Fix prüfen
- [ ] Neue Regression am gepinnten Consumer ausführen

↳ [ENG · P0 · SRV-01 · SRV-P02a · Novacore Server-Scaffold als tickbasierten Headless Smoke korrigieren](../tasks/SRV.md#eng-a91d1c42)
SRV-F01: Scaffold tickbasiert starten und prüfen, welche Runtime-Aufgaben tatsächlich ausgeführt werden. Erwartet: Engine Sample und Nemisis können denselben Host-Vertrag verwenden.

↳ [ENG · P0 · SRV-01 · SRV-P02b · Generische Dedicated Runtime mit Simulation Delegate entwickeln](../tasks/SRV.md#eng-ecf5761f)
SRV-F01: Scaffold tickbasiert starten und prüfen, welche Runtime-Aufgaben tatsächlich ausgeführt werden. Erwartet: Engine Sample und Nemisis können denselben Host-Vertrag verwenden.

↳ [NEM · P0 · SRV-01 · SRV-P03a · HostedRound mechanisch in Runtime-, Match- und Transport-Verantwortungen schneiden](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/SRV.md#nem-d028d569)
SRV-F01: Scaffold tickbasiert starten und prüfen, welche Runtime-Aufgaben tatsächlich ausgeführt werden. Erwartet: Engine Sample und Nemisis können denselben Host-Vertrag verwenden.

---

### SRV-F02 — isHeadless und maxFrames entsprechen nicht dem Server-Tick-Vertrag

**P0** · **Nachweis offen**

**Ist / belegt:** DedicatedServerApp überschreibt isHeadless() nicht; Default false, deshalb yield statt sleep_for(1 ms). maxFrames=120 statt maxTicks; --forever setzt maxFrames=0.

**Auswirkung / Prüfrisiko:** Unnötige Loop-Iteration/CPU und unpräziser Smoke möglich; keine Auswirkung auf Nemisis eigenen sleep_until-Host behaupten.

**Reproduktion und Soll:** Fake Clock/kurzer Prozess-Smoke mit Tick Counter und CPU erfassen; exakt gewünschte Ticks und kontrollierter Shutdown.

**Revision:** Engine `b1d6397`, Game `2abcee7` (jeweilige Quelle).

- [server/src/main.cpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/server/src/main.cpp)
- [engine/include/novacore/core/Application.hpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/include/novacore/core/Application.hpp)
- [engine/src/core/Application.cpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/core/Application.cpp)

- [ ] Exakten Repro und Ausgangstrace dokumentieren
- [ ] Erwarteten Vertrag und minimalen Fix prüfen
- [ ] Neue Regression am gepinnten Consumer ausführen

↳ [ENG · P0 · SRV-01 · SRV-P02a · Novacore Server-Scaffold als tickbasierten Headless Smoke korrigieren](../tasks/SRV.md#eng-a91d1c42)
SRV-F02: Fake Clock/kurzer Prozess-Smoke mit Tick Counter und CPU erfassen; exakt gewünschte Ticks und kontrollierter Shutdown.

↳ [ENG · P0 · SRV-02 · SRV-P02c · Absoluten Fixed-Tick Scheduler mit bounded Catch-up entwickeln](../tasks/SRV.md#eng-8755321e)
SRV-F02: Fake Clock/kurzer Prozess-Smoke mit Tick Counter und CPU erfassen; exakt gewünschte Ticks und kontrollierter Shutdown.

---

### SRV-F03 — Verstreute 60-Hz-Konstanten

**P0** · **Nachweis offen**

**Ist / belegt:** stepTime, durationTicks=seconds*60, FixedDelta, Rewind 12 Ticks, Respawn 90 Ticks und Presentation/Codec-Annahmen liegen in mehreren Pfaden.

**Auswirkung / Prüfrisiko:** Einseitige Rate-Änderung kann Respawn, Rewind, Timer, Animation und Input-Zeitvertrag ändern.

**Reproduktion und Soll:** Konstanteninventar und 60/90/120/128 Profile vergleichen; gleiche beabsichtigte Zeitdauern und kompatible Manifest/Protocol-Version.

**Revision:** Engine `b1d6397`, Game `2abcee7` (jeweilige Quelle).

- [game/src/net/FacilityMatch.cpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/net/FacilityMatch.cpp)
- [game/src/net/MatchCommandLine.cpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/net/MatchCommandLine.cpp)
- [game/src/net/MatchRules.cpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/net/MatchRules.cpp)
- [game/include/nemisis/net/MatchRules.hpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/include/nemisis/net/MatchRules.hpp)
- [game/include/nemisis/net/RemoteMatchPlayback.hpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/include/nemisis/net/RemoteMatchPlayback.hpp)
- [game/src/net/FacilityMatchCodec.cpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/net/FacilityMatchCodec.cpp)
- [game/src/net/GameAppMatch.cpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/net/GameAppMatch.cpp)

- [ ] Exakten Repro und Ausgangstrace dokumentieren
- [ ] Erwarteten Vertrag und minimalen Fix prüfen
- [ ] Neue Regression am gepinnten Consumer ausführen

↳ [ENG · P0 · SRV-02 · SRV-P07a · Gemeinsames Simulation Timing Profile mit Sekunden-zu-Ticks-Vertrag](../tasks/SRV.md#eng-6579f5ae)
SRV-F03: Konstanteninventar und 60/90/120/128 Profile vergleichen; gleiche beabsichtigte Zeitdauern und kompatible Manifest/Protocol-Version.

↳ [NEM · P0 · SRV-03 · SRV-P06b · Nemisis advanceMatch an einen deterministischen Tick-Systemgraph anbinden](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/SRV.md#nem-b86f2ba5)
SRV-F03: Konstanteninventar und 60/90/120/128 Profile vergleichen; gleiche beabsichtigte Zeitdauern und kompatible Manifest/Protocol-Version.

---

### SRV-F04 — Deadline Rebase ohne vollständige Zeitabweichungs-Telemetrie

**P0** · **Nachweis offen**

**Ist / belegt:** next += stepTime; bei next < start - stepTime*4 wird next=start. Work Duration wird während Playing gemessen, verlorene Zeit und Lateness nicht separat.

**Auswirkung / Prüfrisiko:** Match dauert bei Stall real länger; Work P99 erklärt Scheduler-Delay nicht vollständig.

**Reproduktion und Soll:** Fake Clock mit Sleep-Overshoot, Stall und Rebase; Work, Lateness, Deadline Miss und verlorene Zeit separat; kein variabler Gameplay-dt.

**Revision:** Engine `b1d6397`, Game `2abcee7` (jeweilige Quelle).

- [game/src/net/FacilityMatch.cpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/net/FacilityMatch.cpp)

- [ ] Exakten Repro und Ausgangstrace dokumentieren
- [ ] Erwarteten Vertrag und minimalen Fix prüfen
- [ ] Neue Regression am gepinnten Consumer ausführen

↳ [ENG · P0 · SRV-00 · SRV-P01a · Deadline-, Tick- und Clock-Telemetrie definieren](../tasks/SRV.md#eng-5bb76e9b)
SRV-F04: Fake Clock mit Sleep-Overshoot, Stall und Rebase; Work, Lateness, Deadline Miss und verlorene Zeit separat; kein variabler Gameplay-dt.

↳ [ENG · P0 · SRV-02 · SRV-P02c · Absoluten Fixed-Tick Scheduler mit bounded Catch-up entwickeln](../tasks/SRV.md#eng-8755321e)
SRV-F04: Fake Clock mit Sleep-Overshoot, Stall und Rebase; Work, Lateness, Deadline Miss und verlorene Zeit separat; kein variabler Gameplay-dt.

↳ [NEM · P0 · SRV-02 · SRV-P02d · Host-Überlastungs- und Deadline-Recovery-Policy anbinden](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/SRV.md#nem-7ac8578b)
SRV-F04: Fake Clock mit Sleep-Overshoot, Stall und Rebase; Work, Lateness, Deadline Miss und verlorene Zeit separat; kein variabler Gameplay-dt.

---

### SRV-F05 — Graceful Shutdown und Drain fehlen

**P0** · **Nachweis offen**

**Ist / belegt:** Endlose Rotation außer singleRound; Hosting nennt Ctrl+C. Kein vollständiger Stop-/Drain-/Finalization-Vertrag. Application::requestStop nutzt bool.

**Auswirkung / Prüfrisiko:** Geplanter Stopp kann aktive Runde oder finalisiertes Result verlieren; bei künftigen Cross-thread Stops Synchronisation prüfen.

**Reproduktion und Soll:** Stop in Boot/Loading/Waiting/Playing/Finished; Result/Queue/Worker/Asset-Lifetime und Exit-Grund kontrolliert.

**Revision:** Engine `b1d6397`, Game `2abcee7` (jeweilige Quelle).

- [game/src/net/FacilityMatch.cpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/net/FacilityMatch.cpp)
- [server/src/main.cpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/server/src/main.cpp)
- [engine/include/novacore/core/Application.hpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/include/novacore/core/Application.hpp)
- [docs/HOSTING.md](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/docs/HOSTING.md)

- [ ] Exakten Repro und Ausgangstrace dokumentieren
- [ ] Erwarteten Vertrag und minimalen Fix prüfen
- [ ] Neue Regression am gepinnten Consumer ausführen

↳ [ENG · P0 · SRV-08 · SRV-P03e · Stop-Token, Drain und RAII-Shutdown-Vertrag implementieren](../tasks/SRV.md#eng-cbdaae7b)
SRV-F05: Stop in Boot/Loading/Waiting/Playing/Finished; Result/Queue/Worker/Asset-Lifetime und Exit-Grund kontrolliert.

↳ [NEM · P0 · SRV-04 · SRV-P03c · Immutable Match Result und terminale Zustandszustellung definieren](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/SRV.md#nem-fc773f4e)
SRV-F05: Stop in Boot/Loading/Waiting/Playing/Finished; Result/Queue/Worker/Asset-Lifetime und Exit-Grund kontrolliert.

↳ [ENG · P1 · SRV-04 · SRV-P04d · Bounded Result Outbox und idempotente Übergabe vorbereiten](../tasks/SRV.md#eng-2ccbe5de)
SRV-F05: Stop in Boot/Loading/Waiting/Playing/Finished; Result/Queue/Worker/Asset-Lifetime und Exit-Grund kontrolliert.

---

### SRV-F06 — Lobby ohne globale Lifetime Deadline

**P0** · **Nachweis offen**

**Ist / belegt:** Ready Barrier wartet auf alle belegten und ready Slots; 8 s Peer Timeout; keine gesamte Allocation-/Lobby-Frist.

**Auswirkung / Prüfrisiko:** Reservierte Server können bei unvollständiger Lobby ohne Endzeit belegt bleiben; privates Warten kann ausdrücklich gewollt sein.

**Reproduktion und Soll:** Teilroster mit gültigen Heartbeats und verspätetem Ready; Competitive-Allocation läuft nach konfigurierter Deadline aus, Community-Policy separat.

**Revision:** Engine `b1d6397`, Game `2abcee7` (jeweilige Quelle).

- [game/src/net/FacilityMatch.cpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/net/FacilityMatch.cpp)
- [game/src/net/FacilityMatchClient.cpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/net/FacilityMatchClient.cpp)
- [tests/hosted_match.py](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/tests/hosted_match.py)

- [ ] Exakten Repro und Ausgangstrace dokumentieren
- [ ] Erwarteten Vertrag und minimalen Fix prüfen
- [ ] Neue Regression am gepinnten Consumer ausführen

↳ [NEM · P0 · SRV-04 · SRV-P04a · Allocation-, Lobby- und Ready-Deadlines ergänzen](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/SRV.md#nem-a6cd608d)
SRV-F06: Teilroster mit gültigen Heartbeats und verspätetem Ready; Competitive-Allocation läuft nach konfigurierter Deadline aus, Community-Policy separat.

↳ [NEM · P1 · SRV-04 · SRV-P04b · Match Roster, Slot Reservation und Team-Zuordnung validieren](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/SRV.md#nem-7fc66a8b)
SRV-F06: Teilroster mit gültigen Heartbeats und verspätetem Ready; Competitive-Allocation läuft nach konfigurierter Deadline aus, Community-Policy separat.

---

### SRV-F07 — Playing Peer Timeout unterbricht Match

**P0** · **Nachweis offen**

**Ist / belegt:** Nach 8 s ohne akzeptierte Nachricht: Waiting Peer wird geleert, Playing setzt interrupted und Finished. Playing lastSeen folgt Commands.

**Auswirkung / Prüfrisiko:** Temporäre Unterbrechung eines Spielers kann gesamte 6v6-Runde beenden; separater Heartbeat fehlt in diesem Pfad.

**Reproduktion und Soll:** Reale Headless Clients mit kurzer/langer Unterbrechung, aktuellem Reconnect-/Life-State und Timeout; NET-Session-Contract statt künstlicher Gameplay Inputs.

**Revision:** Engine `b1d6397`, Game `2abcee7` (jeweilige Quelle).

- [game/src/net/FacilityMatch.cpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/net/FacilityMatch.cpp)
- [game/src/net/FacilityMatchClient.cpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/net/FacilityMatchClient.cpp)
- [tests/match_lobby_timeout_tests.cpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/tests/match_lobby_timeout_tests.cpp)

- [ ] Exakten Repro und Ausgangstrace dokumentieren
- [ ] Erwarteten Vertrag und minimalen Fix prüfen
- [ ] Neue Regression am gepinnten Consumer ausführen

↳ [NEM · P0 · SRV-04 · SRV-P04c · Playing Disconnect und Reconnect als Match-Policy integrieren](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/SRV.md#nem-8c137f18)
SRV-F07: Reale Headless Clients mit kurzer/langer Unterbrechung, aktuellem Reconnect-/Life-State und Timeout; NET-Session-Contract statt künstlicher Gameplay Inputs.

↳ [NEM · P1 · SRV-08 · SRV-P04e · Runtime-Failure-Klassifikation und begrenzte Management-Hooks integrieren](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/SRV.md#nem-9edfc2fb)
SRV-F07: Reale Headless Clients mit kurzer/langer Unterbrechung, aktuellem Reconnect-/Life-State und Timeout; NET-Session-Contract statt künstlicher Gameplay Inputs.

---

### SRV-F08 — Terminales Result ohne Receipt/Persistenz

**P0** · **Nachweis offen**

**Ist / belegt:** Finished sendet ungefähr alle vier Pulses, endet nach 40 terminalen Pulses (~0,667 s @60 Hz normal). MATCH_RESULT ist Konsolenausgabe. Kein dauerhaftes Result Receipt nachgewiesen.

**Auswirkung / Prüfrisiko:** Verlorene letzte Pakete oder Prozessende können Ergebniszustellung und spätere Auswertung verhindern.

**Reproduktion und Soll:** Drop terminaler Nachrichten, Retry, Wiederholung, Roundwechsel und Backend offline testen; finalisiertes Result bleibt immutable und idempotent.

**Revision:** Engine `b1d6397`, Game `2abcee7` (jeweilige Quelle).

- [game/src/net/FacilityMatch.cpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/net/FacilityMatch.cpp)
- [game/src/net/FacilityMatchClient.cpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/net/FacilityMatchClient.cpp)
- [game/src/net/MatchSimulation.cpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/net/MatchSimulation.cpp)

- [ ] Exakten Repro und Ausgangstrace dokumentieren
- [ ] Erwarteten Vertrag und minimalen Fix prüfen
- [ ] Neue Regression am gepinnten Consumer ausführen

↳ [NEM · P0 · SRV-04 · SRV-P03c · Immutable Match Result und terminale Zustandszustellung definieren](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/SRV.md#nem-fc773f4e)
SRV-F08: Drop terminaler Nachrichten, Retry, Wiederholung, Roundwechsel und Backend offline testen; finalisiertes Result bleibt immutable und idempotent.

↳ [ENG · P1 · SRV-04 · SRV-P04d · Bounded Result Outbox und idempotente Übergabe vorbereiten](../tasks/SRV.md#eng-2ccbe5de)
SRV-F08: Drop terminaler Nachrichten, Retry, Wiederholung, Roundwechsel und Backend offline testen; finalisiertes Result bleibt immutable und idempotent.

---

### SRV-F09 — Monolithisches statisches Engine Target

**P1** · **Nachweis offen**

**Ist / belegt:** Subsystem-CMake-Dateien fügen Sources zu novacore_engine hinzu, SDL/Vulkan deaktivierbar. nemisis_match enthält auch PlayerCameraRig.cpp.

**Auswirkung / Prüfrisiko:** Build-/Abhängigkeitsgrenzen sind zu grob; endgültige Linker- und Speicherwirkung ungemessen, unbenutzte Objects können entfallen.

**Reproduktion und Soll:** Link Map/Binary/Runtime Dependencies mit und ohne Backend prüfen. Gameplay Eye Geometry separat; CPU Gameplay Pose erhalten.

**Revision:** Engine `b1d6397`, Game `2abcee7` (jeweilige Quelle).

- [CMakeLists.txt](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/CMakeLists.txt)
- [cmake/FacilityMatch.cmake](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/cmake/FacilityMatch.cmake)
- [cmake/Physics.cmake](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/cmake/Physics.cmake)
- [cmake/NovacoreConfig.cmake.in](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/cmake/NovacoreConfig.cmake.in)

- [ ] Exakten Repro und Ausgangstrace dokumentieren
- [ ] Erwarteten Vertrag und minimalen Fix prüfen
- [ ] Neue Regression am gepinnten Consumer ausführen

↳ [ENG · P1 · SRV-05 · SRV-P05a · Engine Target-Abhängigkeiten und Server-only Build-Grenzen schneiden](../tasks/SRV.md#eng-3e317ec3)
SRV-F09: Link Map/Binary/Runtime Dependencies mit und ohne Backend prüfen. Gameplay Eye Geometry separat; CPU Gameplay Pose erhalten.

↳ [NEM · P1 · SRV-05 · SRV-P05b · Gameplay Eye Geometry von Camera Presentation isolieren](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/SRV.md#nem-666daea3)
SRV-F09: Link Map/Binary/Runtime Dependencies mit und ohne Backend prüfen. Gameplay Eye Geometry separat; CPU Gameplay Pose erhalten.

↳ [NEM · P1 · SRV-09 · SRV-P05d · Eigenständiges Linux-x86-64 Release Package und Clean-Install-Test herstellen](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/SRV.md#nem-5668f6c4)
SRV-F09: Link Map/Binary/Runtime Dependencies mit und ohne Backend prüfen. Gameplay Eye Geometry separat; CPU Gameplay Pose erhalten.

---

### SRV-F10 — Relative Map-Pfade und fehlendes unabhängiges Server Package

**P1** · **Nachweis offen**

**Ist / belegt:** Helion/Nysa .map/.match relativ CWD; configure_file kopiert vier Gameplay-Dateien. Alle Rotation-Maps vor Bind validiert.

**Auswirkung / Prüfrisiko:** Serverinstallation kann bei falschem CWD oder inkompatiblen Daten scheitern; kein vollständiger Release Root/Closure.

**Reproduktion und Soll:** Clean Directory mit/ohne korrekte Closure; Negativtest ohne Nysa bereits vorhanden und erhalten. Kein MATCH_LISTEN/Ready bei ungültigen Daten.

**Revision:** Engine `b1d6397`, Game `2abcee7` (jeweilige Quelle).

- [game/src/net/LoreMatchLayout.cpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/net/LoreMatchLayout.cpp)
- [game/src/dev/GreyboxWorld.cpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/dev/GreyboxWorld.cpp)
- [cmake/FacilityMatch.cmake](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/cmake/FacilityMatch.cmake)
- [tests/hosted_match.py](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/tests/hosted_match.py)

- [ ] Exakten Repro und Ausgangstrace dokumentieren
- [ ] Erwarteten Vertrag und minimalen Fix prüfen
- [ ] Neue Regression am gepinnten Consumer ausführen

↳ [NEM · P0 · SRV-06 · SRV-P05c · Expliziten Server Package Root und Gameplay-Manifest-Consumer anbinden](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/SRV.md#nem-1efc27fe)
SRV-F10: Clean Directory mit/ohne korrekte Closure; Negativtest ohne Nysa bereits vorhanden und erhalten. Kein MATCH_LISTEN/Ready bei ungültigen Daten.

↳ [NEM · P1 · SRV-09 · SRV-P05d · Eigenständiges Linux-x86-64 Release Package und Clean-Install-Test herstellen](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/SRV.md#nem-5668f6c4)
SRV-F10: Clean Directory mit/ohne korrekte Closure; Negativtest ohne Nysa bereits vorhanden und erhalten. Kein MATCH_LISTEN/Ready bei ungültigen Daten.

---

### SRV-F11 — Mutable Match-History und Map Resource nicht getrennt

**P1** · **Nachweis offen**

**Ist / belegt:** std::map<MatchMap, MatchArena> hält pro Map World, collision_, motor_, Definitionen und history_; HostedRound leert History.

**Auswirkung / Prüfrisiko:** Seriell korrekt; zukünftiges Multi-Match Sharing wäre ohne Trennung fehleranfällig.

**Reproduktion und Soll:** Zwei MatchInstances derselben Map und wiederholte Rotation prüfen: getrennte History, Scores, Lifecycle, Asset Lease.

**Revision:** Engine `b1d6397`, Game `2abcee7` (jeweilige Quelle).

- [game/include/nemisis/net/MatchRules.hpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/include/nemisis/net/MatchRules.hpp)
- [game/src/net/FacilityMatch.cpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/net/FacilityMatch.cpp)

- [ ] Exakten Repro und Ausgangstrace dokumentieren
- [ ] Erwarteten Vertrag und minimalen Fix prüfen
- [ ] Neue Regression am gepinnten Consumer ausführen

↳ [ENG · P0 · SRV-03 · SRV-P06a · Isolierte MatchInstance und immutable Simulation Snapshots definieren](../tasks/SRV.md#eng-eaff4db6)
SRV-F11: Zwei MatchInstances derselben Map und wiederholte Rotation prüfen: getrennte History, Scores, Lifecycle, Asset Lease.

↳ [ENG · P1 · SRV-06 · SRV-P06d · Immutable Map Resource Cache und Warm-Load-Lifetime integrieren](../tasks/SRV.md#eng-1a12182e)
SRV-F11: Zwei MatchInstances derselben Map und wiederholte Rotation prüfen: getrennte History, Scores, Lifecycle, Asset Lease.

↳ [ENG · P1 · SRV-06 · SRV-P08a · Server Memory Scope, Allocator-Budgets und High-Water Telemetrie definieren](../tasks/SRV.md#eng-612691ea)
SRV-F11: Zwei MatchInstances derselben Map und wiederholte Rotation prüfen: getrennte History, Scores, Lifecycle, Asset Lease.

---

### SRV-F12 — Match-Profil aus Defaults/Prototype Registry

**P1** · **Nachweis offen**

**Ist / belegt:** MatchArena konstruiert motor_ mit Defaults; registerPrototypeLoadout stellt Definitionen bereit. Game Training kann JSON laden.

**Auswirkung / Prüfrisiko:** Tuning- und Config-Abweichungen gegenüber Training/Prediction; Gameplay Manifest noch nicht vollständig eingefroren.

**Reproduktion und Soll:** Vergleich tatsächlicher Game-/Server Profiles; invalid Profile und Mismatch ablehnen; MOV-09/NET-03 kanonisch anbinden.

**Revision:** Engine `b1d6397`, Game `2abcee7` (jeweilige Quelle).

- [game/src/net/MatchRules.cpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/net/MatchRules.cpp)
- [game/include/nemisis/net/MatchRules.hpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/include/nemisis/net/MatchRules.hpp)
- [game/src/net/MatchCommandLine.cpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/net/MatchCommandLine.cpp)

- [ ] Exakten Repro und Ausgangstrace dokumentieren
- [ ] Erwarteten Vertrag und minimalen Fix prüfen
- [ ] Neue Regression am gepinnten Consumer ausführen

↳ [ENG · P0 · SRV-02 · SRV-P07a · Gemeinsames Simulation Timing Profile mit Sekunden-zu-Ticks-Vertrag](../tasks/SRV.md#eng-6579f5ae)
SRV-F12: Vergleich tatsächlicher Game-/Server Profiles; invalid Profile und Mismatch ablehnen; MOV-09/NET-03 kanonisch anbinden.

↳ [NEM · P0 · SRV-06 · SRV-P05c · Expliziten Server Package Root und Gameplay-Manifest-Consumer anbinden](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/SRV.md#nem-1efc27fe)
SRV-F12: Vergleich tatsächlicher Game-/Server Profiles; invalid Profile und Mismatch ablehnen; MOV-09/NET-03 kanonisch anbinden.

---

### SRV-F13 — Globales Receive-Budget ohne vollständige Peer-Fairness

**P1** · **Nachweis offen**

**Ist / belegt:** Maximal 128 Datagramme pro Serverpulse; c.pending/Peer.inputs begrenzt über 120-Window, aber keine explizite pro Peer zeitliche Arbeitsteilung im Loop.

**Auswirkung / Prüfrisiko:** Ein stark belasteter Receive-Pfad kann andere Verbindungen und Tick-Deadline verzögern. Kein Ausnutzungstest behauptet.

**Reproduktion und Soll:** Definierte harmlose Last-/Malformed-Input-Fixture mit mehreren Peers; NET Receive-/Pacing-Budget und SRV Overload/Deadline messen.

**Revision:** Engine `b1d6397`, Game `2abcee7` (jeweilige Quelle).

- [game/src/net/FacilityMatch.cpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/net/FacilityMatch.cpp)

- [ ] Exakten Repro und Ausgangstrace dokumentieren
- [ ] Erwarteten Vertrag und minimalen Fix prüfen
- [ ] Neue Regression am gepinnten Consumer ausführen

↳ [ENG · P0 · NET-02 · Datagram-Socket Status, Payload Budget und begrenzte Receive-Batches härten](../tasks/NET.md#eng-6ee955f2)
SRV-F13: Definierte harmlose Last-/Malformed-Input-Fixture mit mehreren Peers; NET Receive-/Pacing-Budget und SRV Overload/Deadline messen.

↳ [ENG · P1 · NET-08 · Connection Quality, Send Pacing und adaptive Snapshot Budgets](../tasks/NET.md#eng-c46aafb8)
SRV-F13: Definierte harmlose Last-/Malformed-Input-Fixture mit mehreren Peers; NET Receive-/Pacing-Budget und SRV Overload/Deadline messen.

↳ [NEM · P0 · SRV-02 · SRV-P02d · Host-Überlastungs- und Deadline-Recovery-Policy anbinden](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/SRV.md#nem-7ac8578b)
SRV-F13: Definierte harmlose Last-/Malformed-Input-Fixture mit mehreren Peers; NET Receive-/Pacing-Budget und SRV Overload/Deadline messen.

↳ [NEM · P1 · SRV-07 · SRV-P08c · CPU Scheduling und Multi-Process Capacity Benchmark durchführen](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/SRV.md#nem-923f7317)
SRV-F13: Definierte harmlose Last-/Malformed-Input-Fixture mit mehreren Peers; NET Receive-/Pacing-Budget und SRV Overload/Deadline messen.

---

### SRV-F14 — RoundStats misst Work, nicht Deadline

**P1** · **Nachweis offen**

**Ist / belegt:** 1000 Buckets à 100 µs, P50/P95/P99/Max/over_budget und Snapshot-Bytes; record während Playing. Send-Counter zählt Aufrufversuche.

**Auswirkung / Prüfrisiko:** Kurzer Work Tick kann dennoch verspätet sein; aggregierte P99 und Send-Zählung sind keine Delivery-Messung.

**Reproduktion und Soll:** Jitter/Log-Sink/Send-Status-Fixtures; Start Lateness, actual finish, CPU und erfolgreiche Send Status getrennt exportieren.

**Revision:** Engine `b1d6397`, Game `2abcee7` (jeweilige Quelle).

- [game/src/net/FacilityMatch.cpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/net/FacilityMatch.cpp)
- [docs/recovery/PROGRESS.md#L1447-L1472](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/docs/recovery/PROGRESS.md#L1447-L1472)

- [ ] Exakten Repro und Ausgangstrace dokumentieren
- [ ] Erwarteten Vertrag und minimalen Fix prüfen
- [ ] Neue Regression am gepinnten Consumer ausführen

↳ [ENG · P0 · SRV-00 · SRV-P01a · Deadline-, Tick- und Clock-Telemetrie definieren](../tasks/SRV.md#eng-5bb76e9b)
SRV-F14: Jitter/Log-Sink/Send-Status-Fixtures; Start Lateness, actual finish, CPU und erfolgreiche Send Status getrennt exportieren.

↳ [ENG · P1 · SRV-08 · SRV-P08d · Structured Server Logs, bounded Exporter und aggregierbare Metriken anbinden](../tasks/SRV.md#eng-41304189)
SRV-F14: Jitter/Log-Sink/Send-Status-Fixtures; Start Lateness, actual finish, CPU und erfolgreiche Send Status getrennt exportieren.

↳ [NEM · P0 · SRV-00 · SRV-P01b · Server-Ressourcenbaseline und System-Slices erfassen](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/SRV.md#nem-9b86fe40)
SRV-F14: Jitter/Log-Sink/Send-Status-Fixtures; Start Lateness, actual finish, CPU und erfolgreiche Send Status getrennt exportieren.

---

### SRV-F15 — Feste Respawn-Positionen ohne allgemeine aktuelle Occupancy-Prüfung

**P1** · **Nachweis offen**

**Ist / belegt:** Lore-Spawn beim Arena-Konstruktor auf Geometrie und Overlap geprüft; MatchArena::spawn setzt feste Position und State.

**Auswirkung / Prüfrisiko:** Bei später dynamischer World und Character-Kollision können statische Spawns ungültig werden. Kein aktuell reproduzierter Spawn-Bug.

**Reproduktion und Soll:** Aktuelle Dynamic/Character Occupancy, Bounds, Support und Clearance bei Respawn prüfen; Game bestimmt erlaubte Auswahl.

**Revision:** Engine `b1d6397`, Game `2abcee7` (jeweilige Quelle).

- [game/src/net/MatchRules.cpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/net/MatchRules.cpp)
- [game/src/net/LoreMatchLayout.cpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/net/LoreMatchLayout.cpp)
- [game/src/net/MatchSimulation.cpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/net/MatchSimulation.cpp)

- [ ] Exakten Repro und Ausgangstrace dokumentieren
- [ ] Erwarteten Vertrag und minimalen Fix prüfen
- [ ] Neue Regression am gepinnten Consumer ausführen

↳ [NEM · P1 · SRV-04 · SRV-P06c · Autoritative Spawn- und Respawn-Validierung erweitern](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/SRV.md#nem-b346d109)
SRV-F15: Aktuelle Dynamic/Character Occupancy, Bounds, Support und Clearance bei Respawn prüfen; Game bestimmt erlaubte Auswahl.

---

### SRV-F16 — Headless Debug CI ist kein Linux-Release-Deployment-Gate

**P1** · **Nachweis offen**

**Ist / belegt:** Exakte CI belegt Headless Ubuntu/Windows einschließlich Hosted Match. Keine eigenständige Production-Installation oder lange WAN-Last daraus belegt.

**Auswirkung / Prüfrisiko:** Release Link/Runtime Dependencies, Package Root und Supervisor-/Shutdown-Verträge bleiben offen.

**Reproduktion und Soll:** Clean Linux Release Package ohne Checkout installieren, 1v1/6v6 echte Prozesse, Negativtests und separate WAN-/Soak-Gates.

**Revision:** Engine `b1d6397`, Game `2abcee7` (jeweilige Quelle).

- [CMakePresets.json](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/CMakePresets.json)
- [.github/workflows/ci.yml](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/.github/workflows/ci.yml)
- [.github/workflows/ci.yml](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/.github/workflows/ci.yml)
- [cmake/NovacoreConfig.cmake.in](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/cmake/NovacoreConfig.cmake.in)

- [ ] Exakten Repro und Ausgangstrace dokumentieren
- [ ] Erwarteten Vertrag und minimalen Fix prüfen
- [ ] Neue Regression am gepinnten Consumer ausführen

↳ [NEM · P1 · SRV-09 · SRV-P05d · Eigenständiges Linux-x86-64 Release Package und Clean-Install-Test herstellen](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/SRV.md#nem-5668f6c4)
SRV-F16: Clean Linux Release Package ohne Checkout installieren, 1v1/6v6 echte Prozesse, Negativtests und separate WAN-/Soak-Gates.

↳ [NEM · P1 · SRV-09 · SRV-P05e · systemd Host Supervisor, Berechtigungs- und Shutdown-Profil pilotieren](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/SRV.md#nem-1ee53831)
SRV-F16: Clean Linux Release Package ohne Checkout installieren, 1v1/6v6 echte Prozesse, Negativtests und separate WAN-/Soak-Gates.

↳ [ENG · P0 · SRV-12 · SRV-P05g · Server Runtime-, Scheduler- und unabhängige SDK-/Package-Gates abnehmen](../tasks/SRV.md#eng-e6e28aaf)
SRV-F16: Clean Linux Release Package ohne Checkout installieren, 1v1/6v6 echte Prozesse, Negativtests und separate WAN-/Soak-Gates.

---

### SRV-F17 — Synchrones Logging im Serverpfad

**P1** · **Nachweis offen**

**Ist / belegt:** Logger::write hält mutex_ und std::cout; Host direkte Ausgaben/flush mit std::endl.

**Auswirkung / Prüfrisiko:** Langsamer Pipe/Log Sink kann kritische Tickarbeit verzögern. Einfluss auf echte Latenz nicht gemessen.

**Reproduktion und Soll:** Kontrolliert langsamen Sink bei Debug/Trace vergleichen; bounded queue, drop counters, Result Outbox separat.

**Revision:** Engine `b1d6397`, Game `2abcee7` (jeweilige Quelle).

- [engine/src/core/Log.cpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/core/Log.cpp)
- [game/src/net/FacilityMatch.cpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/net/FacilityMatch.cpp)

- [ ] Exakten Repro und Ausgangstrace dokumentieren
- [ ] Erwarteten Vertrag und minimalen Fix prüfen
- [ ] Neue Regression am gepinnten Consumer ausführen

↳ [ENG · P1 · SRV-08 · SRV-P08d · Structured Server Logs, bounded Exporter und aggregierbare Metriken anbinden](../tasks/SRV.md#eng-41304189)
SRV-F17: Kontrolliert langsamen Sink bei Debug/Trace vergleichen; bounded queue, drop counters, Result Outbox separat.

↳ [ENG · P0 · SRV-00 · SRV-P01a · Deadline-, Tick- und Clock-Telemetrie definieren](../tasks/SRV.md#eng-5bb76e9b)
SRV-F17: Kontrolliert langsamen Sink bei Debug/Trace vergleichen; bounded queue, drop counters, Result Outbox separat.

---

### SRV-F18 — Process Supervisor und Fleet Lifecycle nicht nachgewiesen

**P2** · **Nachweis offen**

**Ist / belegt:** Manueller Prozess pro Port, serielle Rotation; kein nachgewiesener Allocation/Health/Drain/Fleet-Vertrag.

**Auswirkung / Prüfrisiko:** Spätere öffentliche Flotte benötigt isolierten Betrieb, ohne vorzeitigen Cluster-Bau.

**Reproduktion und Soll:** Einzelhost-Release und Supervisor zuerst, dann lokale Allocation-/Canary-/Drain-Fixture; Matchmaking erst hinter bestehendem Owner-Gate.

**Revision:** Engine `b1d6397`, Game `2abcee7` (jeweilige Quelle).

- [docs/HOSTING.md](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/docs/HOSTING.md)
- [docs/recovery/ROADMAP.md](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/docs/recovery/ROADMAP.md)
- [game/src/net/FacilityMatch.cpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/net/FacilityMatch.cpp)

- [ ] Exakten Repro und Ausgangstrace dokumentieren
- [ ] Erwarteten Vertrag und minimalen Fix prüfen
- [ ] Neue Regression am gepinnten Consumer ausführen

↳ [NEM · P1 · SRV-09 · SRV-P05e · systemd Host Supervisor, Berechtigungs- und Shutdown-Profil pilotieren](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/SRV.md#nem-1ee53831)
SRV-F18: Einzelhost-Release und Supervisor zuerst, dann lokale Allocation-/Canary-/Drain-Fixture; Matchmaking erst hinter bestehendem Owner-Gate.

↳ [ENG · P2 · SRV-10 · SRV-P10a · Server Instance Inventory und Allocation Lifecycle entwerfen](../tasks/SRV.md#eng-ac601b83)
SRV-F18: Einzelhost-Release und Supervisor zuerst, dann lokale Allocation-/Canary-/Drain-Fixture; Matchmaking erst hinter bestehendem Owner-Gate.

↳ [NEM · P2 · SRV-10 · SRV-P10b · Fleet Controller, Ready Reserve und Rolling Update als Pilot evaluieren](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/SRV.md#nem-adf68b53)
SRV-F18: Einzelhost-Release und Supervisor zuerst, dann lokale Allocation-/Canary-/Drain-Fixture; Matchmaking erst hinter bestehendem Owner-Gate.

---

### SRV-F19 — Unbekannte Dauerlast- und Multi-Match-Grenzen

**P2** · **Nachweis offen**

**Ist / belegt:** Historische 1200-Tick-12-Client-Messung, funktionaler Prozess-Test; keine daraus abgeleitete sichere CPU-/RAM-Hostdichte.

**Auswirkung / Prüfrisiko:** Überbuchung und Ressourcenwachstum können trotz grüner kurzer Tests auftreten.

**Reproduktion und Soll:** 1/2/4/8 Prozesse mit getrennten Clients und 10min/1h/4h/24h Profilen; P99, Deadline, RSS, Queue und Result Konsens.

**Revision:** Engine `b1d6397`, Game `2abcee7` (jeweilige Quelle).

- [docs/recovery/PROGRESS.md#L1447-L1472](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/docs/recovery/PROGRESS.md#L1447-L1472)
- [tests/hosted_match.py](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/tests/hosted_match.py)
- [game/src/net/FacilityMatch.cpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/net/FacilityMatch.cpp)

- [ ] Exakten Repro und Ausgangstrace dokumentieren
- [ ] Erwarteten Vertrag und minimalen Fix prüfen
- [ ] Neue Regression am gepinnten Consumer ausführen

↳ [NEM · P1 · SRV-07 · SRV-P08c · CPU Scheduling und Multi-Process Capacity Benchmark durchführen](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/SRV.md#nem-923f7317)
SRV-F19: 1/2/4/8 Prozesse mit getrennten Clients und 10min/1h/4h/24h Profilen; P99, Deadline, RSS, Queue und Result Konsens.

↳ [ENG · P1 · SRV-06 · SRV-P08a · Server Memory Scope, Allocator-Budgets und High-Water Telemetrie definieren](../tasks/SRV.md#eng-612691ea)
SRV-F19: 1/2/4/8 Prozesse mit getrennten Clients und 10min/1h/4h/24h Profilen; P99, Deadline, RSS, Queue und Result Konsens.

↳ [NEM · P0 · SRV-12 · SRV-P01c · Server Production Readiness, Capacity/Soak/Recovery und Owner-Gates abnehmen](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/SRV.md#nem-c9fdbf0f)
SRV-F19: 1/2/4/8 Prozesse mit getrennten Clients und 10min/1h/4h/24h Profilen; P99, Deadline, RSS, Queue und Result Konsens.

---

### SRV-F20 — Probes und Private Bots noch kein allgemeines Load Harness

**P2** · **Nachweis offen**

**Ist / belegt:** PrivateMatch Navigation Grid 1,25m, vier Distance Fields; externe Probes/Profilbots; dimensioniert aus World Bounds, width*height vor Allokation gezielt prüfen.

**Auswirkung / Prüfrisiko:** Workloads unterschiedlich; CPU-/Netzlast nicht gleich. Große/ungültige Grid Bounds können Ressourcenlimits verletzen.

**Reproduktion und Soll:** Headless/Private/WAN Workloads trennen; checked Grid-Budgets, Seeds, Cleanup und Multi-Process-Trace mit deterministischem Konsens.

**Revision:** Engine `b1d6397`, Game `2abcee7` (jeweilige Quelle).

- [game/src/net/PrivateMatch.cpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/net/PrivateMatch.cpp)
- [game/src/net/FacilityMatch.cpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/net/FacilityMatch.cpp)
- [game/src/net/LoreProfile.cpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/net/LoreProfile.cpp)
- [tests/hosted_match.py](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/tests/hosted_match.py)

- [ ] Exakten Repro und Ausgangstrace dokumentieren
- [ ] Erwarteten Vertrag und minimalen Fix prüfen
- [ ] Neue Regression am gepinnten Consumer ausführen

↳ [NEM · P1 · SRV-11 · SRV-P09a · Bestehende Headless Probes zu Server Load Harness erweitern](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/SRV.md#nem-8627b62d)
SRV-F20: Headless/Private/WAN Workloads trennen; checked Grid-Budgets, Seeds, Cleanup und Multi-Process-Trace mit deterministischem Konsens.

↳ [ENG · P1 · SRV-11 · SRV-P09b · Autoritativen Headless Replay Runner und Checkpoint-Contract entwickeln](../tasks/SRV.md#eng-4d679af2)
SRV-F20: Headless/Private/WAN Workloads trennen; checked Grid-Budgets, Seeds, Cleanup und Multi-Process-Trace mit deterministischem Konsens.

**SRV Keywords:** `dedicated-server` · `SRV` · `fixed-tick` · `headless` · `match-lifecycle` · `deployment` · `QA`

---

<a name="kapitel-12"></a>

## 🐛 ANM · Befunde und Prüfstellen · 06.12.2026

**18 ursprüngliche Audit-IDs ANM-F01–F18 plus vier zusätzliche fokussierte Prüfstellen (F19–F22).** Prioritäten sind Planung; belegte Code-Eigenschaften ≠ neu reproduzierte Bugs.

> **Prüfgrenze**
>
> Keine neuen Builds, Animation Captures, GPU-, Runtime- oder Artist-Tests. Exakte Repro- und Acceptance-Nachweise sind offen; keine frühere Bug-/Merge-Historie umschreiben.

- **ANM-F01 · Crossfade nicht unterbrechbar** · P0 · Prüfung offen
- **ANM-F02 · Mehrere Traversal States nutzen Run-Fallback** · P0 · Prüfung offen
- **ANM-F03 · Gait-/Action-Zeit und Skeletal Clip Time getrennt** · P0 · Prüfung offen
- **ANM-F04 · Rig-spezifische Bone-/Asset-/Clip-Branches** · P0 · Prüfung offen
- **ANM-F05 · Normalen bei nichtuniformer Scale** · P0 · Prüfung offen
- **ANM-F06 · SamplePending bei vorzeitigem Return** · P0 · Prüfung offen
- **ANM-F07 · Per-Actor Skeleton-/Clip-Duplikation** · P1 · Prüfung offen
- **ANM-F08 · Mehrfache Layer-/Pose-Auswertung** · P1 · Prüfung offen
- **ANM-F09 · Cubic Spline nur linear approximiert** · P1 · Prüfung offen
- **ANM-F10 · Ozz nicht regulärer Game Pose Backend** · P1 · Prüfung offen
- **ANM-F11 · Studio GripProfile und Game Mount-Pfade getrennt** · P1 · Prüfung offen
- **ANM-F12 · Project-IK iterative Pose-Kopien** · P1 · Prüfung offen
- **ANM-F13 · GPU Budget/Fallback kann dauerhaft teuer sein** · P1 · Prüfung offen
- **ANM-F14 · Remote Root und Animation unterschiedliche Sample-Zeit** · P1 · Prüfung offen
- **ANM-F15 · Animation Events aus Mode-Differenzen/Gait** · P1 · Prüfung offen
- **ANM-F16 · Studio CPU-Preview und temporäre Edits** · P1 · Prüfung offen
- **ANM-F17 · Allgemeine Rig-/Retarget-/Graph Assets fehlen** · P1 · Prüfung offen
- **ANM-F18 · Gameplay-/Render-Pose und LOD-Vertrag** · P2 · Prüfung offen
- **ANM-F19 · Zusatzprüfung: Scale-Segment und kumuliertes Bytebudget** · P1 · Prüfung offen
- **ANM-F20 · Zusatzprüfung: komponentenweises Matrix-Mount-Blending** · P1 · Prüfung offen
- **ANM-F21 · Zusatzprüfung: native State-Änderung vor erfolgreichem Pose-Build** · P1 · Prüfung offen
- **ANM-F22 · Zusatzprüfung: Rig-/Skin-Index- und Output-Reuse** · P1 · Prüfung offen

---

### ANM-F01 — Crossfade nicht unterbrechbar

**P0** · **Nachweis offen**

**Ist / belegt:** AnimationRuntime::crossFade lehnt aktive Transition ab. samplePose wartet auf !transitioning(); Dauer 80/100/120/160 ms, mit playbackDelta skaliert.

**Auswirkung / Prüfrisiko:** Kurzlebige Requests können visuell verspätet sein oder verfallen. Kein Input-/Gameplay-Latenznachweis.

**Reproduktion und Soll:** Run→Idle starten, während Fade Slide/Jump/Mantle anfordern; Source und tatsächlich ausgewertete Zielpose pro Frame vergleichen. Interrupt-from-current-pose und Priority prüfen.

**Revision:** Engine `b1d6397`, Game `2abcee7` (jeweilige Quelle).

- [engine/src/animation/AnimationRuntime.cpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/animation/AnimationRuntime.cpp)
- [game/src/player/PlayerSkeletalAnimator.cpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/player/PlayerSkeletalAnimator.cpp)

- [ ] Repro und Ausgangstrace dokumentieren
- [ ] Minimalen Fix und unabhängigen Oracle prüfen
- [ ] Regression am gepinnten Consumer ausführen

↳ [ENG · P0 · ANM-04 · ANM-P02a · Interruptible Crossfade vom aktuellen Pose-Zustand entwickeln](../tasks/ANM.md#eng-23d9f9cf)
ANM-F01 · Run→Idle starten, während Fade Slide/Jump/Mantle anfordern; Source und tatsächlich ausgewertete Zielpose pro Frame vergleichen. Interrupt-from-current-pose und Priority prüfen.

↳ [NEM · P0 · ANM-04 · ANM-P02b · Logische Character Animation und tatsächliche Clip-Zeit zusammenführen](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/ANM.md#nem-df47d112)
ANM-F01 · Run→Idle starten, während Fade Slide/Jump/Mantle anfordern; Source und tatsächlich ausgewertete Zielpose pro Frame vergleichen. Interrupt-from-current-pose und Priority prüfen.

---

### ANM-F02 — Mehrere Traversal States nutzen Run-Fallback

**P0** · **Nachweis offen**

**Ist / belegt:** selectClip gruppiert Sprint, Slide, Airborne, WallRun, Mantle, Jump und Fall; Crouch nutzt Idle/Stand. Name-Hints suchen ersten Treffer.

**Auswirkung / Prüfrisiko:** Logisch implementierte Ability besitzt nicht zwingend passende authored Pose; unklare Clip-Coverage.

**Reproduktion und Soll:** State→Clip/Reason-Matrix erzeugen; fehlende required semantics als explizite Lücke kennzeichnen; keine ungeprüfte Fallback-Freigabe.

**Revision:** Engine `b1d6397`, Game `2abcee7` (jeweilige Quelle).

- [game/src/player/PlayerSkeletalAnimator.cpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/player/PlayerSkeletalAnimator.cpp)
- [game/src/player/PlayerAnimation.cpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/player/PlayerAnimation.cpp)
- [docs/recovery/PHASE5_M4_ARMED_IDLE.md](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/docs/recovery/PHASE5_M4_ARMED_IDLE.md)

- [ ] Repro und Ausgangstrace dokumentieren
- [ ] Minimalen Fix und unabhängigen Oracle prüfen
- [ ] Regression am gepinnten Consumer ausführen

↳ [NEM · P1 · ANM-05 · ANM-P05c · Explizite Animation Clip Semantics und fehlende Traversal Assets inventarisieren](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/ANM.md#nem-06fb8072)
ANM-F02 · State→Clip/Reason-Matrix erzeugen; fehlende required semantics als explizite Lücke kennzeichnen; keine ungeprüfte Fallback-Freigabe.

↳ [NEM · P1 · ANM-05 · ANM-P05e · Nemisis Locomotion-/Traversal-Pose-Policy an Movement States anbinden](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/ANM.md#nem-94bc8fab)
ANM-F02 · State→Clip/Reason-Matrix erzeugen; fehlende required semantics als explizite Lücke kennzeichnen; keine ungeprüfte Fallback-Freigabe.

---

### ANM-F03 — Gait-/Action-Zeit und Skeletal Clip Time getrennt

**P0** · **Nachweis offen**

**Ist / belegt:** CharacterAnimationFrame gibt u.a. normalized time/Gait Phase aus; samplePose aktiviert meistens bei Zeit 0 und skaliert native Runtime delta, Land speziell.

**Auswirkung / Prüfrisiko:** Footstep, stance/traversal und tatsächliche Pose können zeitlich abweichen.

**Reproduktion und Soll:** Gait FootDown/Up, clip phase, action progress und actual pose gegen fixed ticks/Render 30–240 FPS und hitches vergleichen; gemeinsame Timeline.

**Revision:** Engine `b1d6397`, Game `2abcee7` (jeweilige Quelle).

- [game/src/player/PlayerAnimation.cpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/player/PlayerAnimation.cpp)
- [game/src/player/PlayerSkeletalAnimator.cpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/player/PlayerSkeletalAnimator.cpp)
- [game/src/GameApp.cpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/GameApp.cpp)

- [ ] Repro und Ausgangstrace dokumentieren
- [ ] Minimalen Fix und unabhängigen Oracle prüfen
- [ ] Regression am gepinnten Consumer ausführen

↳ [NEM · P0 · ANM-04 · ANM-P02b · Logische Character Animation und tatsächliche Clip-Zeit zusammenführen](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/ANM.md#nem-df47d112)
ANM-F03 · Gait FootDown/Up, clip phase, action progress und actual pose gegen fixed ticks/Render 30–240 FPS und hitches vergleichen; gemeinsame Timeline.

↳ [ENG · P1 · ANM-04 · ANM-P05b · Override/Additive Layers, Sync Groups und Joint Masks kompilieren](../tasks/ANM.md#eng-432dd483)
ANM-F03 · Gait FootDown/Up, clip phase, action progress und actual pose gegen fixed ticks/Render 30–240 FPS und hitches vergleichen; gemeinsame Timeline.

---

### ANM-F04 — Rig-spezifische Bone-/Asset-/Clip-Branches

**P0** · **Nachweis offen**

**Ist / belegt:** Chest control vs DEF branch, DEF-finger names, A1/Project, sidearm und Vesper hardcoded.

**Auswirkung / Prüfrisiko:** Integration neuer Characters erzwingt C++-Sondercode; Gefahr, echte deforming helper zu verlieren.

**Reproduktion und Soll:** A1/Project Profile mit realen Chain-/Socket-/Axis-IDs erstellen; Migration gegen originale Pose/weights/contacts vergleichen.

**Revision:** Engine `b1d6397`, Game `2abcee7` (jeweilige Quelle).

- [game/src/player/PlayerSkeletalAnimator.cpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/player/PlayerSkeletalAnimator.cpp)
- [game/src/player/ProjectHandConstraints.cpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/player/ProjectHandConstraints.cpp)
- [game/src/player/PlayerHandConstraints.cpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/player/PlayerHandConstraints.cpp)
- [game/src/dev/DevRangeRenderScene.cpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/dev/DevRangeRenderScene.cpp)

- [ ] Repro und Ausgangstrace dokumentieren
- [ ] Minimalen Fix und unabhängigen Oracle prüfen
- [ ] Regression am gepinnten Consumer ausführen

↳ [ENG · P0 · ANM-02 · ANM-P03a · Versioniertes Skeleton-/RigDefinition-Schema und semantische IDs definieren](../tasks/ANM.md#eng-baeefb6c)
ANM-F04 · A1/Project Profile mit realen Chain-/Socket-/Axis-IDs erstellen; Migration gegen originale Pose/weights/contacts vergleichen.

↳ [NEM · P0 · ANM-02 · ANM-P03c · A1- und Project-Rig-spezifische Daten in Rig Profiles migrieren](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/ANM.md#nem-d7abcfcd)
ANM-F04 · A1/Project Profile mit realen Chain-/Socket-/Axis-IDs erstellen; Migration gegen originale Pose/weights/contacts vergleichen.

---

### ANM-F05 — Normalen bei nichtuniformer Scale

**P0** · **Nachweis offen**

**Ist / belegt:** CPU und GPU verwenden linearen 3×3-Anteil gewichteter Skin Matrices und normalisieren.

**Auswirkung / Prüfrisiko:** Allgemein nicht orthogonal zur deformierten Oberfläche; CPU/GPU-Parität allein kann gemeinsamen Fehler verdecken.

**Reproduktion und Soll:** Analytische geneigte Fläche mit nonuniform/mirror/weighted transforms; unabhängige geometrische Normal-/Tangent-Oracles und CPU/GPU-Vergleich.

**Revision:** Engine `b1d6397`, Game `2abcee7` (jeweilige Quelle).

- [engine/src/assets/GltfAnimationBridge.cpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/assets/GltfAnimationBridge.cpp)
- [shaders/vulkan/skin_mesh.comp](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/shaders/vulkan/skin_mesh.comp)
- [engine/src/render/GpuSkinningData.hpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/render/GpuSkinningData.hpp)

- [ ] Repro und Ausgangstrace dokumentieren
- [ ] Minimalen Fix und unabhängigen Oracle prüfen
- [ ] Regression am gepinnten Consumer ausführen

↳ [ENG · P0 · ANM-01 · ANM-P01b · Skinning Transformräume und Normal-/Tangent-Vertrag absichern](../tasks/ANM.md#eng-6e9c8ae3)
ANM-F05 · Analytische geneigte Fläche mit nonuniform/mirror/weighted transforms; unabhängige geometrische Normal-/Tangent-Oracles und CPU/GPU-Vergleich.

↳ [ENG · P0 · AST-01 · AST-P01 · Node-Normalen und Transformketten korrigieren](../tasks/AST.md#eng-b5676c68)
ANM-F05 · Analytische geneigte Fläche mit nonuniform/mirror/weighted transforms; unabhängige geometrische Normal-/Tangent-Oracles und CPU/GPU-Vergleich.

---

### ANM-F06 — SamplePending bei vorzeitigem Return

**P0** · **Nachweis offen**

**Ist / belegt:** samplePose setzt samplePending_; skinPose löscht es. Remote sample→eye/mount/left/right-grip Prüfung kann vorher zurückkehren.

**Auswirkung / Prüfrisiko:** Folgesample könnte dauerhaft abgelehnt werden; inkonsistente Body/Arms/Item Publication. Codebeleg, kein neuer Laufzeit-Repro.

**Reproduktion und Soll:** Fehlenden erforderlichen Socket oder Contact nach gültigem Sample injizieren, dann gültige Pose anfordern. Candidate abort, last valid revision und next sample prüfen.

**Revision:** Engine `b1d6397`, Game `2abcee7` (jeweilige Quelle).

- [game/src/player/PlayerSkeletalAnimator.cpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/player/PlayerSkeletalAnimator.cpp)
- [game/include/nemisis/player/PlayerSkeletalAnimator.hpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/include/nemisis/player/PlayerSkeletalAnimator.hpp)
- [game/src/net/GameAppMatch.cpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/net/GameAppMatch.cpp)

- [ ] Repro und Ausgangstrace dokumentieren
- [ ] Minimalen Fix und unabhängigen Oracle prüfen
- [ ] Regression am gepinnten Consumer ausführen

↳ [NEM · P0 · ANM-01 · ANM-P01e · SamplePending-Lifecycle und Remote Failure Recovery korrigieren](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/ANM.md#nem-6711b053)
ANM-F06 · Fehlenden erforderlichen Socket oder Contact nach gültigem Sample injizieren, dann gültige Pose anfordern. Candidate abort, last valid revision und next sample prüfen.

↳ [ENG · P0 · ANM-01 · ANM-P01d · Native Pose-Auswertung transaktional und revisionssicher machen](../tasks/ANM.md#eng-dcb03efd)
ANM-F06 · Fehlenden erforderlichen Socket oder Contact nach gültigem Sample injizieren, dann gültige Pose anfordern. Candidate abort, last valid revision und next sample prüfen.

---

### ANM-F07 — Per-Actor Skeleton-/Clip-Duplikation

**P1** · **Nachweis offen**

**Ist / belegt:** initializeShared teilt Mesh; kopiert AnimationData und baut eigene GltfAnimationAsset-Instanz; Companion ebenfalls eigene Daten.

**Auswirkung / Prüfrisiko:** Initialisierungs- und RAM-Kosten wachsen mit Actors.

**Reproduktion und Soll:** Ein, zwei, zwölf identische Operatoren laden; unique clip bytes, init allocations und memory leases zählen; immutable sharing plus per-actor context.

**Revision:** Engine `b1d6397`, Game `2abcee7` (jeweilige Quelle).

- [game/src/player/PlayerSkeletalAnimator.cpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/player/PlayerSkeletalAnimator.cpp)
- [game/include/nemisis/player/PlayerSkeletalAnimator.hpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/include/nemisis/player/PlayerSkeletalAnimator.hpp)

- [ ] Repro und Ausgangstrace dokumentieren
- [ ] Minimalen Fix und unabhängigen Oracle prüfen
- [ ] Regression am gepinnten Consumer ausführen

↳ [ENG · P1 · ANM-03 · ANM-P04b · Immutable AnimationAsset und per-Actor Sampling/Pose State implementieren](../tasks/ANM.md#eng-298a29e9)
ANM-F07 · Ein, zwei, zwölf identische Operatoren laden; unique clip bytes, init allocations und memory leases zählen; immutable sharing plus per-actor context.

↳ [ENG · P0 · ANM-00 · ANM-P04a · Animation Asset-, Pose- und Backend-Baseline erfassen](../tasks/ANM.md#eng-7bd2cb4b)
ANM-F07 · Ein, zwei, zwölf identische Operatoren laden; unique clip bytes, init allocations und memory leases zählen; immutable sharing plus per-actor context.

---

### ANM-F08 — Mehrfache Layer-/Pose-Auswertung

**P1** · **Nachweis offen**

**Ist / belegt:** setLayer validiert Clip/Mask, baut Pose neu; clearLayer rebuildet auch; update baut Pose wieder. rebuildPose erzeugt temporäre Vektoren.

**Auswirkung / Prüfrisiko:** Vermeidbare CPU/Allokationsarbeit im Frame-Hotpath.

**Reproduktion und Soll:** Instrumentiere calls/allocations, identische Clip/Weight changes in einem gebatchten Evaluate vergleichen; validation-on-bind statt pro Weight.

**Revision:** Engine `b1d6397`, Game `2abcee7` (jeweilige Quelle).

- [engine/src/animation/AnimationRuntime.cpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/animation/AnimationRuntime.cpp)
- [game/src/player/PlayerSkeletalAnimator.cpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/player/PlayerSkeletalAnimator.cpp)

- [ ] Repro und Ausgangstrace dokumentieren
- [ ] Minimalen Fix und unabhängigen Oracle prüfen
- [ ] Regression am gepinnten Consumer ausführen

↳ [ENG · P1 · ANM-04 · ANM-P05b · Override/Additive Layers, Sync Groups und Joint Masks kompilieren](../tasks/ANM.md#eng-432dd483)
ANM-F08 · Instrumentiere calls/allocations, identische Clip/Weight changes in einem gebatchten Evaluate vergleichen; validation-on-bind statt pro Weight.

↳ [ENG · P1 · ANM-08 · ANM-P08b · Pose Scratch, vorbereitete Indices und Dirty Subtree Evaluation benchmarken](../tasks/ANM.md#eng-2dd29127)
ANM-F08 · Instrumentiere calls/allocations, identische Clip/Weight changes in einem gebatchten Evaluate vergleichen; validation-on-bind statt pro Weight.

---

### ANM-F09 — Cubic Spline nur linear approximiert

**P1** · **Nachweis offen**

**Ist / belegt:** Importer hat Tangenten, Bridge warnt und mappt auf Linear.

**Auswirkung / Prüfrisiko:** Verlorene Bewegungsbahn und Kontakte trotz gleicher Keys.

**Reproduktion und Soll:** Analytische Hermite-Translation/Scale/Quaternion und reale Cubic Assets gegen fehlerbegrenzten Cook auswerten.

**Revision:** Engine `b1d6397`, Game `2abcee7` (jeweilige Quelle).

- [engine/src/assets/GltfAnimationBridge.cpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/assets/GltfAnimationBridge.cpp)
- [engine/src/animation/AnimationClip.cpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/animation/AnimationClip.cpp)
- [engine/include/novacore/assets/GltfDocument.hpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/include/novacore/assets/GltfDocument.hpp)

- [ ] Repro und Ausgangstrace dokumentieren
- [ ] Minimalen Fix und unabhängigen Oracle prüfen
- [ ] Regression am gepinnten Consumer ausführen

↳ [ENG · P0 · ANM-01 · ANM-P01c · Cubic-Spline-Treue und segmentbezogene Clip Validation herstellen](../tasks/ANM.md#eng-34915099)
ANM-F09 · Analytische Hermite-Translation/Scale/Quaternion und reale Cubic Assets gegen fehlerbegrenzten Cook auswerten.

↳ [ENG · P0 · AST-01 · glTF Capability-Matrix und unterstützte Datenpfade definieren](../tasks/AST.md#eng-3d81b39d)
ANM-F09 · Analytische Hermite-Translation/Scale/Quaternion und reale Cubic Assets gegen fehlerbegrenzten Cook auswerten.

---

### ANM-F10 — Ozz nicht regulärer Game Pose Backend

**P1** · **Nachweis offen**

**Ist / belegt:** Optional Engine Target vorhanden; Game normal native, opt-in Ozz Hand IK.

**Auswirkung / Prüfrisiko:** Potenzielle Sampling-/Memory-Gewinne noch nicht integriert oder gemessen.

**Reproduktion und Soll:** Native prepared hierarchy vs Hybrid/Ozz bei identischen Rigs/Phasen und Contact Oracles messen; default/optional SDK Gates.

**Revision:** Engine `b1d6397`, Game `2abcee7` (jeweilige Quelle).

- [cmake/OzzAnimation.cmake](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/cmake/OzzAnimation.cmake)
- [engine/src/animation/ozz/CompressedAnimation.cpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/animation/ozz/CompressedAnimation.cpp)
- [engine/src/animation/ozz/OzzPoseEvaluator.cpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/animation/ozz/OzzPoseEvaluator.cpp)
- [game/src/player/PlayerSkeletalAnimator.cpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/player/PlayerSkeletalAnimator.cpp)

- [ ] Repro und Ausgangstrace dokumentieren
- [ ] Minimalen Fix und unabhängigen Oracle prüfen
- [ ] Regression am gepinnten Consumer ausführen

↳ [ENG · P1 · ANM-03 · ANM-P04c · Native/Ozz-Sampling-Fassade und Qualitätsbenchmark integrieren](../tasks/ANM.md#eng-339c1330)
ANM-F10 · Native prepared hierarchy vs Hybrid/Ozz bei identischen Rigs/Phasen und Contact Oracles messen; default/optional SDK Gates.

↳ [ENG · P0 · ANM-00 · ANM-P04a · Animation Asset-, Pose- und Backend-Baseline erfassen](../tasks/ANM.md#eng-7bd2cb4b)
ANM-F10 · Native prepared hierarchy vs Hybrid/Ozz bei identischen Rigs/Phasen und Contact Oracles messen; default/optional SDK Gates.

---

### ANM-F11 — Studio GripProfile und Game Mount-Pfade getrennt

**P1** · **Nachweis offen**

**Ist / belegt:** GripProfile v1 Save/Load und Studio Draw; kein gemeinsamer loadGripProfile-Consumer im untersuchten Nemisis-Pfad nachgewiesen.

**Auswirkung / Prüfrisiko:** Studio-Korrektur kann ohne passenden Game-Consumer wirkungslos bleiben.

**Reproduktion und Soll:** Profile speichern/reopen, Game-Consumer derselben Revision und finale Contact Frames prüfen; v1 Migration und required markers.

**Revision:** Engine `b1d6397`, Game `2abcee7` (jeweilige Quelle).

- [engine/src/animation/GripProfile.cpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/animation/GripProfile.cpp)
- [tools/world_editor/workspaces/character/CharacterGrip.cpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/workspaces/character/CharacterGrip.cpp)
- [tools/world_editor/workspaces/character/CharacterGripInspector.cpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/workspaces/character/CharacterGripInspector.cpp)
- [game/src/dev/DevRangeRenderScene.cpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/dev/DevRangeRenderScene.cpp)

- [ ] Repro und Ausgangstrace dokumentieren
- [ ] Minimalen Fix und unabhängigen Oracle prüfen
- [ ] Regression am gepinnten Consumer ausführen

↳ [ENG · P1 · ANM-07 · ANM-P07a · GripProfile zu versioniertem Attachment-/Constraint-Asset erweitern](../tasks/ANM.md#eng-7f64a097)
ANM-F11 · Profile speichern/reopen, Game-Consumer derselben Revision und finale Contact Frames prüfen; v1 Migration und required markers.

↳ [NEM · P1 · ANM-07 · ANM-P07b · Nemisis Equipment-Presentation auf gemeinsame Grip-/Socket-Verträge umstellen](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/ANM.md#nem-001124b9)
ANM-F11 · Profile speichern/reopen, Game-Consumer derselben Revision und finale Contact Frames prüfen; v1 Migration und required markers.

---

### ANM-F12 — Project-IK iterative Pose-Kopien

**P1** · **Nachweis offen**

**Ist / belegt:** Maximal vier Passes je Arm, lokale/globale best-pose Kopien, mehrere evaluateHandPose; 1 mm und 0,5° aktuelle Toleranzen.

**Auswirkung / Prüfrisiko:** CPU-Peaks bei vielen Actors; nicht als gemessener Engpass ausgeben.

**Reproduktion und Soll:** Residual/iteration/copy/eval/alloc counts für erreichbare, near-singular, unreachable Ziele messen; Scratch und dirty subtrees gegen Referenz.

**Revision:** Engine `b1d6397`, Game `2abcee7` (jeweilige Quelle).

- [game/src/player/ProjectHandConstraints.cpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/player/ProjectHandConstraints.cpp)
- [engine/src/animation/Skeleton.cpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/animation/Skeleton.cpp)
- [game/src/player/PlayerSkeletalAnimator.cpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/player/PlayerSkeletalAnimator.cpp)

- [ ] Repro und Ausgangstrace dokumentieren
- [ ] Minimalen Fix und unabhängigen Oracle prüfen
- [ ] Regression am gepinnten Consumer ausführen

↳ [ENG · P1 · ANM-08 · ANM-P08b · Pose Scratch, vorbereitete Indices und Dirty Subtree Evaluation benchmarken](../tasks/ANM.md#eng-2dd29127)
ANM-F12 · Residual/iteration/copy/eval/alloc counts für erreichbare, near-singular, unreachable Ziele messen; Scratch und dirty subtrees gegen Referenz.

↳ [ENG · P0 · ANM-06 · ANM-P06a · Generischen Limb-/Aim-Constraint-Vertrag auf bestehender IK aufbauen](../tasks/ANM.md#eng-78637942)
ANM-F12 · Residual/iteration/copy/eval/alloc counts für erreichbare, near-singular, unreachable Ziele messen; Scratch und dirty subtrees gegen Referenz.

---

### ANM-F13 — GPU Budget/Fallback kann dauerhaft teuer sein

**P1** · **Nachweis offen**

**Ist / belegt:** Budget min(192MiB, heap/32); gpuSkinningRejected bei fehlgeschlagenem Upload gesetzt; CPU fallback aus finaler Pose möglich.

**Auswirkung / Prüfrisiko:** Temporärer Druck könnte teure dauerhaft abgelehnte GPU-Instanzen erzeugen.

**Reproduktion und Soll:** Budgetdruck, invalid palette und unsupported device separat injizieren, CPU fallback spike, retry/LOD/revision und recovery messen.

**Revision:** Engine `b1d6397`, Game `2abcee7` (jeweilige Quelle).

- [engine/src/render/vulkan/pipelines/SkinningPipeline.cpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/render/vulkan/pipelines/SkinningPipeline.cpp)
- [engine/src/render/vulkan/resources/mesh/GpuMeshSkinningResources.cpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/render/vulkan/resources/mesh/GpuMeshSkinningResources.cpp)
- [engine/src/render/vulkan/passes/compute/SkinningPass.cpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/render/vulkan/passes/compute/SkinningPass.cpp)
- [game/src/GameApp.cpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/GameApp.cpp)

- [ ] Repro und Ausgangstrace dokumentieren
- [ ] Minimalen Fix und unabhängigen Oracle prüfen
- [ ] Regression am gepinnten Consumer ausführen

↳ [ENG · P1 · ANM-08 · ANM-P08a · Skinned PoseRevision, Palette Mapping und GPU-Fallback-Consumer härten](../tasks/ANM.md#eng-40870f5e)
ANM-F13 · Budgetdruck, invalid palette und unsupported device separat injizieren, CPU fallback spike, retry/LOD/revision und recovery messen.

↳ [NEM · P1 · ANM-08 · ANM-P08e · Local/Remote Animation Budgets und GPU-/CPU-Fallbacks im Game messen](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/ANM.md#nem-5fe179fa)
ANM-F13 · Budgetdruck, invalid palette und unsupported device separat injizieren, CPU fallback spike, retry/LOD/revision und recovery messen.

---

### ANM-F14 — Remote Root und Animation unterschiedliche Sample-Zeit

**P1** · **Nachweis offen**

**Ist / belegt:** Root remotePlayback.sample; Pose/weapon aus neuestem Duelist, cadence und offscreen skip.

**Auswirkung / Prüfrisiko:** Pose/Action kann älter/jünger als sichtbarer Root sein, Resume springt oder hinkt. Gemeinsamer NET-F09/F10.

**Reproduktion und Soll:** Loss/Jitter, schnelle stance/ability, offscreen→visible, Respawn bei 30–240 FPS auf absolute sample time prüfen.

**Revision:** Engine `b1d6397`, Game `2abcee7` (jeweilige Quelle).

- [game/src/net/GameAppMatch.cpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/net/GameAppMatch.cpp)
- [game/include/nemisis/net/RemotePoseCadence.hpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/include/nemisis/net/RemotePoseCadence.hpp)
- [game/src/player/PlayerAnimation.cpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/player/PlayerAnimation.cpp)

- [ ] Repro und Ausgangstrace dokumentieren
- [ ] Minimalen Fix und unabhängigen Oracle prüfen
- [ ] Regression am gepinnten Consumer ausführen

↳ [NEM · P1 · ANM-09 · ANM-P09b · ANM Consumer der gemeinsamen NET Presentation Timeline implementieren](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/ANM.md#nem-64f89cf9)
ANM-F14 · Loss/Jitter, schnelle stance/ability, offscreen→visible, Respawn bei 30–240 FPS auf absolute sample time prüfen.

↳ [NEM · P1 · NET-06 · NET-P06b · Remote Root, Animation und Equipment auf eine Timeline bringen](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/NET.md#nem-1a21371b)
ANM-F14 · Loss/Jitter, schnelle stance/ability, offscreen→visible, Respawn bei 30–240 FPS auf absolute sample time prüfen.

---

### ANM-F15 — Animation Events aus Mode-Differenzen/Gait

**P1** · **Nachweis offen**

**Ist / belegt:** Footsteps aus prozeduralen Phasen 0/0,5; Mantle Mode Exit erzeugt Completion; Cue-Timer/Action Fortschritt separat.

**Auswirkung / Prüfrisiko:** Falscher Completion bei Cancel; fehlende/mehrfache Effekte beim Replay oder Hitch.

**Reproduktion und Soll:** Cancel vs Complete, mehrere crossed markers, rewind/replay und action switch mit stabilen Event IDs; Gameplay-Autorität bei MOV/NET.

**Revision:** Engine `b1d6397`, Game `2abcee7` (jeweilige Quelle).

- [game/src/player/PlayerAnimation.cpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/player/PlayerAnimation.cpp)
- [game/src/player/PlayerSkeletalAnimator.cpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/player/PlayerSkeletalAnimator.cpp)

- [ ] Repro und Ausgangstrace dokumentieren
- [ ] Minimalen Fix und unabhängigen Oracle prüfen
- [ ] Regression am gepinnten Consumer ausführen

↳ [NEM · P0 · ANM-04 · ANM-P02b · Logische Character Animation und tatsächliche Clip-Zeit zusammenführen](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/ANM.md#nem-df47d112)
ANM-F15 · Cancel vs Complete, mehrere crossed markers, rewind/replay und action switch mit stabilen Event IDs; Gameplay-Autorität bei MOV/NET.

↳ [NEM · P1 · ANM-07 · ANM-P07c · Pose Library und gemeinsame Equipment Action Timeline integrieren](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/ANM.md#nem-ecea89c4)
ANM-F15 · Cancel vs Complete, mehrere crossed markers, rewind/replay und action switch mit stabilen Event IDs; Gameplay-Autorität bei MOV/NET.

---

### ANM-F16 — Studio CPU-Preview und temporäre Edits

**P1** · **Nachweis offen**

**Ist / belegt:** Preview nutzt skinGltfMesh und WorkingPose, Timeline zeigt Keys und Seek, keine volle persistente Rig-/Graph-Authoring-Pipeline.

**Auswirkung / Prüfrisiko:** Abweichung Game/Studio, verlorene temporäre Edits, teurer Preview bei großen Meshes.

**Reproduktion und Soll:** Save/reopen/cancel/reimport und Game Vergleich mit derselben Revision; Preview backend/parity und HiDPI/native tests.

**Revision:** Engine `b1d6397`, Game `2abcee7` (jeweilige Quelle).

- [tools/world_editor/workspaces/character/CharacterPreview.cpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/workspaces/character/CharacterPreview.cpp)
- [tools/world_editor/workspaces/character/CharacterTimeline.cpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/workspaces/character/CharacterTimeline.cpp)
- [tools/world_editor/workspaces/character/CharacterWorkspace.cpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/workspaces/character/CharacterWorkspace.cpp)

- [ ] Repro und Ausgangstrace dokumentieren
- [ ] Minimalen Fix und unabhängigen Oracle prüfen
- [ ] Regression am gepinnten Consumer ausführen

↳ [STU · P1 · ANM-10 · ANM-P10a · Character Rig Designer mit semantischen Joints und Constraints erweitern](../../studio/tasks/ANM.md#stu-b0b70845)
ANM-F16 · Save/reopen/cancel/reimport und Game Vergleich mit derselben Revision; Preview backend/parity und HiDPI/native tests.

↳ [STU · P1 · ANM-10 · ANM-P10b · Persistente Pose Library, Clip Timeline und Sync-/Event-Marker authoren](../../studio/tasks/ANM.md#stu-068e3554)
ANM-F16 · Save/reopen/cancel/reimport und Game Vergleich mit derselben Revision; Preview backend/parity und HiDPI/native tests.

---

### ANM-F17 — Allgemeine Rig-/Retarget-/Graph Assets fehlen

**P1** · **Nachweis offen**

**Ist / belegt:** Native Skeleton, Clip, Mask und Grip existieren; kein vollständiger semantischer Retarget/Graph Vertrag im untersuchten API.

**Auswirkung / Prüfrisiko:** Neue Characters/Clips benötigen Sonderlösungen; Namensmatching allein ungenügend.

**Reproduktion und Soll:** Source/target mit unterschiedlichen rest axes/proportions, typed graph invalid cycles, mapping and cook errors; zwei reale Rigs.

**Revision:** Engine `b1d6397`, Game `2abcee7` (jeweilige Quelle).

- [engine/include/novacore/animation/Skeleton.hpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/include/novacore/animation/Skeleton.hpp)
- [engine/src/animation/AnimationRuntime.cpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/animation/AnimationRuntime.cpp)
- [game/src/player/PlayerSkeletalAnimator.cpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/player/PlayerSkeletalAnimator.cpp)
- [tools/world_editor/workspaces/character/CharacterWorkspace.cpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/workspaces/character/CharacterWorkspace.cpp)

- [ ] Repro und Ausgangstrace dokumentieren
- [ ] Minimalen Fix und unabhängigen Oracle prüfen
- [ ] Regression am gepinnten Consumer ausführen

↳ [ENG · P0 · ANM-02 · ANM-P03a · Versioniertes Skeleton-/RigDefinition-Schema und semantische IDs definieren](../tasks/ANM.md#eng-baeefb6c)
ANM-F17 · Source/target mit unterschiedlichen rest axes/proportions, typed graph invalid cycles, mapping and cook errors; zwei reale Rigs.

↳ [ENG · P1 · ANM-04 · ANM-P05a · Typisierten Animation Graph mit State Machine und Pose Cache entwickeln](../tasks/ANM.md#eng-7a8e7934)
ANM-F17 · Source/target mit unterschiedlichen rest axes/proportions, typed graph invalid cycles, mapping and cook errors; zwei reale Rigs.

---

### ANM-F18 — Gameplay-/Render-Pose und LOD-Vertrag

**P2** · **Nachweis offen**

**Ist / belegt:** Render Rigs/Palette/visual cadence vorhanden, NET historische vereinfachte Zonen. Allgemeine kompakte CPU Gameplay Pose nicht nachgewiesen.

**Auswirkung / Prüfrisiko:** Visuelle LOD/IK und Authority dürfen nicht gekoppelt werden.

**Reproduktion und Soll:** Identischer tick/life/revision bei headless, local/remote, LOD und Render FPS; Gameplay Shape Transforms vergleichen.

**Revision:** Engine `b1d6397`, Game `2abcee7` (jeweilige Quelle).

- [engine/src/assets/GltfAnimationBridge.cpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/assets/GltfAnimationBridge.cpp)
- [game/src/player/PlayerSkeletalAnimator.cpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/player/PlayerSkeletalAnimator.cpp)
- [game/src/net/GameAppMatch.cpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/net/GameAppMatch.cpp)
- [game/src/net/MatchRules.cpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/net/MatchRules.cpp)

- [ ] Repro und Ausgangstrace dokumentieren
- [ ] Minimalen Fix und unabhängigen Oracle prüfen
- [ ] Regression am gepinnten Consumer ausführen

↳ [ENG · P1 · ANM-09 · ANM-P09a · Reduzierten Headless Gameplay-Pose-Compiler und Sampler bereitstellen](../tasks/ANM.md#eng-082833bf)
ANM-F18 · Identischer tick/life/revision bei headless, local/remote, LOD und Render FPS; Gameplay Shape Transforms vergleichen.

↳ [NEM · P1 · ANM-09 · ANM-P09c · Gameplay Pose in NET Hitbox-/SRV-Consumer anbinden](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/ANM.md#nem-807e4596)
ANM-F18 · Identischer tick/life/revision bei headless, local/remote, LOD und Render FPS; Gameplay Shape Transforms vergleichen.

---

### ANM-F19 — Zusatzprüfung: Scale-Segment und kumuliertes Bytebudget

**P1** · **Nachweis offen**

**Ist / belegt:** Key validation verlangt nichtnull Scale; Vorzeichenwechsel zwischen gültigen Keys kann interpolierte Null erzeugen. Keys/Channel max 1M, Tracks max 4096.

**Auswirkung / Prüfrisiko:** Singuläre Pose und große kumulierte Asset-Größe. Kein beobachteter Crash.

**Reproduktion und Soll:** +1→−1 und große legitime/unzulässige Key-Sets; bounded cook und segment validation, transaktionaler Fehler.

**Revision:** Engine `b1d6397`, Game `2abcee7` (jeweilige Quelle).

- [engine/src/animation/AnimationClip.cpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/animation/AnimationClip.cpp)
- [engine/src/animation/Skeleton.cpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/animation/Skeleton.cpp)
- [engine/src/assets/GltfAnimationBridge.cpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/assets/GltfAnimationBridge.cpp)

- [ ] Repro und Ausgangstrace dokumentieren
- [ ] Minimalen Fix und unabhängigen Oracle prüfen
- [ ] Regression am gepinnten Consumer ausführen

↳ [ENG · P0 · ANM-01 · ANM-P01c · Cubic-Spline-Treue und segmentbezogene Clip Validation herstellen](../tasks/ANM.md#eng-34915099)
ANM-F19 · +1→−1 und große legitime/unzulässige Key-Sets; bounded cook und segment validation, transaktionaler Fehler.

↳ [ENG · P0 · ANM-01 · ANM-P01b · Skinning Transformräume und Normal-/Tangent-Vertrag absichern](../tasks/ANM.md#eng-6e9c8ae3)
ANM-F19 · +1→−1 und große legitime/unzulässige Key-Sets; bounded cook und segment validation, transaktionaler Fehler.

---

### ANM-F20 — Zusatzprüfung: komponentenweises Matrix-Mount-Blending

**P1** · **Nachweis offen**

**Ist / belegt:** blendWeaponMount lerpt 3×4 Matrixkomponenten und orthonormalisiert via rigidChestAttachment.

**Auswirkung / Prüfrisiko:** Bei großen relativen Rotationen nahezu degenerierte Basis möglich; kein reproduzierter Spielbug.

**Reproduktion und Soll:** Nahe 180°-Rotation und interpolation endpoints gegen quaternion/translation reference prüfen.

**Revision:** Engine `b1d6397`, Game `2abcee7` (jeweilige Quelle).

- [game/src/dev/DevRangeRenderScene.cpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/dev/DevRangeRenderScene.cpp)
- [engine/src/animation/GripProfile.cpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/animation/GripProfile.cpp)

- [ ] Repro und Ausgangstrace dokumentieren
- [ ] Minimalen Fix und unabhängigen Oracle prüfen
- [ ] Regression am gepinnten Consumer ausführen

↳ [ENG · P1 · ANM-07 · ANM-P07a · GripProfile zu versioniertem Attachment-/Constraint-Asset erweitern](../tasks/ANM.md#eng-7f64a097)
ANM-F20 · Nahe 180°-Rotation und interpolation endpoints gegen quaternion/translation reference prüfen.

↳ [NEM · P1 · ANM-07 · ANM-P07b · Nemisis Equipment-Presentation auf gemeinsame Grip-/Socket-Verträge umstellen](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/ANM.md#nem-001124b9)
ANM-F20 · Nahe 180°-Rotation und interpolation endpoints gegen quaternion/translation reference prüfen.

---

### ANM-F21 — Zusatzprüfung: native State-Änderung vor erfolgreichem Pose-Build

**P1** · **Nachweis offen**

**Ist / belegt:** update mutiert Zeit/Layers vor rebuildPose, setLayer bindet vor rebuild, clearLayer ignoriert Fehler.

**Auswirkung / Prüfrisiko:** Bei invalid candidate könnte state/output mismatch auftreten.

**Reproduktion und Soll:** Fehler bei rebuild nach valid bind injizieren; candidate state und last valid output konsistent halten.

**Revision:** Engine `b1d6397`, Game `2abcee7` (jeweilige Quelle).

- [engine/src/animation/AnimationRuntime.cpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/animation/AnimationRuntime.cpp)
- [engine/src/animation/Skeleton.cpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/animation/Skeleton.cpp)

- [ ] Repro und Ausgangstrace dokumentieren
- [ ] Minimalen Fix und unabhängigen Oracle prüfen
- [ ] Regression am gepinnten Consumer ausführen

↳ [ENG · P0 · ANM-01 · ANM-P01d · Native Pose-Auswertung transaktional und revisionssicher machen](../tasks/ANM.md#eng-dcb03efd)
ANM-F21 · Fehler bei rebuild nach valid bind injizieren; candidate state und last valid output konsistent halten.

---

### ANM-F22 — Zusatzprüfung: Rig-/Skin-Index- und Output-Reuse

**P1** · **Nachweis offen**

**Ist / belegt:** Game submitActorMesh nimmt für Project und FPS Subsets skin 0 an. CPU Skin output reuse prüft primär Größen; palette umfasst Pose Nodes.

**Auswirkung / Prüfrisiko:** Generische mehrere Skins oder inkompatible Revisionen benötigen expliziten Skin/Source-Vertrag.

**Reproduktion und Soll:** Mehrere Meshes/Skins, gleiche Größen mit unterschiedlichen weights/source revision, missing normals/zero weights, palette remapping prüfen.

**Revision:** Engine `b1d6397`, Game `2abcee7` (jeweilige Quelle).

- [engine/src/assets/GltfAnimationBridge.cpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/assets/GltfAnimationBridge.cpp)
- [game/src/player/PlayerSkeletalAnimator.cpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/player/PlayerSkeletalAnimator.cpp)
- [game/src/GameApp.cpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/GameApp.cpp)

- [ ] Repro und Ausgangstrace dokumentieren
- [ ] Minimalen Fix und unabhängigen Oracle prüfen
- [ ] Regression am gepinnten Consumer ausführen

↳ [ENG · P0 · ANM-01 · ANM-P01b · Skinning Transformräume und Normal-/Tangent-Vertrag absichern](../tasks/ANM.md#eng-6e9c8ae3)
ANM-F22 · Mehrere Meshes/Skins, gleiche Größen mit unterschiedlichen weights/source revision, missing normals/zero weights, palette remapping prüfen.

↳ [ENG · P1 · ANM-02 · ANM-P03b · Pose Hierarchy von Deformation Palette und Skin Mapping trennen](../tasks/ANM.md#eng-80253252)
ANM-F22 · Mehrere Meshes/Skins, gleiche Größen mit unterschiedlichen weights/source revision, missing normals/zero weights, palette remapping prüfen.

**ANM Keywords:** `animation` · `rigging` · `ANM` · `ozz` · `skinning` · `pose` · `constraints` · `studio` · `QA`

---

---

<a name="kapitel-13"></a>

## 🎮 Bereich 08 · Advanced Gameplay Framework

**Stand: Analyse 06.12.2026, Planung offen.** Audit 06.12.2026 · Novacore `b1d639714f68d0d472e1cf8e9c56786522a390ef` · Nemisis `2abcee7e51987c221c7bb60c9b6f2874d54ce116` · Game-Consumer-Pin `4957f2de14a10a8a49c74bc18d77e3904e5375bf` (aus bisherigen Pin-Prüfungen; Engine main ≠ Consumer).

- **Neue Tasks in Novacore** · 20
- **GPL gesamt** · 47 Tasks · 20 Befunde · 30 Regressionen
- **Neue GPL-Tasks erledigt** · 0/47 · Status-Momentaufnahme

- **GPL · neue Tasks Novacore (0/20)** · 0 %

**Keine neuen Builds, Gameplay-Replays, Performance-/WAN-/Owner-Abnahmen.** Bestehende Nachweise und Status bleiben erhalten.

<a name="kapitel-14"></a>

## 🐛 GPL · Triage und Source Findings

Befunde sind Code-Eigenschaften bzw. abgeleitete Prüfrisiken; keine neu reproduzierten Laufzeitfehler. P0 vor produktionsreifer Competitive-Version; P1/P2 nach Abhängigkeiten. Holster Pause und Training-Regeln nicht automatisch als Fehler behandeln.

- **Repro** · Pin, Fixture, State Trace und Policy dokumentieren
- **Triage** · Code-Eigenschaft, Laufzeitfehler und bewusste Designentscheidung unterscheiden
- **Fix** · Kleinster Slice, keine unbeabsichtigte Änderung an Gameplay Feel
- **Abnahme** · Regression + Consumer; Status erst mit Nachweis ändern

### ⚠️ GPL-F04 · Reload ist nicht vollständig transaktional

**P0** **Prüfung offen**

**Ist / Nachweis:** WeaponSystem::loadFromConfig clear() vor Registrierung, Ende bei fehlender ID, insert_or_assign bei Duplikaten; ConfigRegistry::reload setzt loaded=false bei Parse-/Read-Fehler, Game-Domain-Validation separat.

**Reproduktion (geplant):** Valides Set laden, dann semantisch ungültigen oder partiellen Candidate; Registry-Revision, Leases und UI prüfen.

**Soll / Lösung:** AST Revision Swap nutzen: vollständiger Candidate, atomarer Commit oder letzte gültige Revision.

**Status:** Quellbefund / Prüfrisiko – offen; keine neue Reproduktion.

- [ ] Exakte Revision und reproduzierbare Fixture festhalten
- [ ] Ist/Soll und tatsächliche Auswirkung prüfen
- [ ] Kleinsten geeigneten Fix und Consumer-Gate belegen

↳ [NEM · P0 · GPL-01 · GPL-P02a · Gameplay-Definitionen vor Registry-Mutation vollständig validieren](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/GPL.md#nem-b942ecc2)
GPL-T02/T04/T05; keine ungültige Definition veröffentlicht; bisherige gültige Assets weiterhin ladbar.

↳ [ENG · P0 · GPL-01 · GPL-P02b · Semantisch transaktionalen Gameplay-Reload an AST/Core anbinden](../tasks/GPL.md#eng-916b29a5)
GPL-T03/T26: letzte gültige Revision bleibt verfügbar; keine Teilpublikation.

↳ [ENG · P0 · GPL-02 · GPL-P02d · Typisierte Gameplay Definition Schemas und AST-Handles definieren](../tasks/GPL.md#eng-edcdf338)
GPL-T02/T03/T04/T26; immutable, rendererfreie Gameplay Definition Sets.

**Quellen:**
- [game/src/weapons/WeaponSystem.cpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/weapons/WeaponSystem.cpp)
- [configs/weapons/core_trio.json](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/configs/weapons/core_trio.json)
- [engine/src/core/ConfigDocument.cpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/core/ConfigDocument.cpp)
- [engine/src/core/ConfigRegistry.cpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/core/ConfigRegistry.cpp)
- [engine/include/novacore/core/ConfigRegistry.hpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/include/novacore/core/ConfigRegistry.hpp)

---

### ⚠️ GPL-F06 · Definition ID statt Item Instance

**P0** **Prüfung offen**

**Ist / Nachweis:** equipWeapon findet abgelegte States über weaponId; kein unabhängiger Besitz zweier Items derselben Definition.

**Reproduktion (geplant):** Zwei Instanzen derselben synthetischen Item Definition mit verschiedenen Ressourcen erstellen und wechseln/transferieren.

**Soll / Lösung:** Stable ItemInstanceId, Owner, Location und Generation; shared immutable Definition.

**Status:** Quellbefund / Prüfrisiko – offen; keine neue Reproduktion.

- [ ] Exakte Revision und reproduzierbare Fixture festhalten
- [ ] Ist/Soll und tatsächliche Auswirkung prüfen
- [ ] Kleinsten geeigneten Fix und Consumer-Gate belegen

↳ [ENG · P0 · GPL-06 · GPL-P04c · Individuelle Item Instance IDs und Ownership-State definieren](../tasks/GPL.md#eng-e84dfc0f)
GPL-T09/T10; eindeutige Item-Identität und Lifetime.

↳ [ENG · P1 · GPL-06 · GPL-P07a · Slot-basiertes Inventory und atomare Transfers entwickeln](../tasks/GPL.md#eng-742dcdfb)
GPL-T10/T22/T29; genau ein Owner, keine unzulässigen Kopien.

↳ [NEM · P0 · GPL-06 · GPL-P04d · Bestehende Equipment States auf Item Instances migrieren](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/GPL.md#nem-142b7552)
GPL-T09/T11/T12/T15; bestehende akzeptierte virtuelle Spielregeln bleiben erhalten.

**Quellen:**
- [game/include/nemisis/weapons/WeaponTypes.hpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/include/nemisis/weapons/WeaponTypes.hpp)
- [game/src/weapons/WeaponSimulation.cpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/weapons/WeaponSimulation.cpp)
- [game/include/nemisis/player/PlayerComponents.hpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/include/nemisis/player/PlayerComponents.hpp)
- [game/include/nemisis/weapons/WeaponAttachments.hpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/include/nemisis/weapons/WeaponAttachments.hpp)
- [game/src/net/MatchRules.cpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/net/MatchRules.cpp)

---

### ⚠️ GPL-F13 · Getrennte Ability- und Action-Regeln

**P1** **Prüfung offen**

**Ist / Nachweis:** MovementSystem/MovementTech haben konkrete Timer/Cues; Equipment bekommt Teilzustände aus Mode und Input; keine gemeinsame Action-Arbitration.

**Reproduktion (geplant):** Kombinationen von Movement, Equipment, Interaction und Life in identischen Replays mit vereinbarter Policy vergleichen.

**Soll / Lösung:** GPL übernimmt allgemeine Activation/Cost/Cancel, MOV bestätigt Bewegung. Explizite Channels und Konfliktmatrix.

**Status:** Quellbefund / Prüfrisiko – offen; keine neue Reproduktion.

- [ ] Exakte Revision und reproduzierbare Fixture festhalten
- [ ] Ist/Soll und tatsächliche Auswirkung prüfen
- [ ] Kleinsten geeigneten Fix und Consumer-Gate belegen

↳ [ENG · P1 · GPL-05 · GPL-P06a · Allgemeinen Ability Lifecycle mit validierten Activation Results entwickeln](../tasks/GPL.md#eng-d645a23c)
GPL-T18/T19; Aktivierung genau einmal, keine unzulässigen Ressourcenänderungen.

↳ [ENG · P1 · GPL-05 · GPL-P06b · Deterministische Action Arbitration und Channel-Policies definieren](../tasks/GPL.md#eng-0f15489b)
GPL-T20; Owner-Policy für erlaubte Kombinationen dokumentiert.

↳ [NEM · P1 · GPL-05 · GPL-P06c · Bestehende Movement-Abilities schrittweise an gemeinsamen GPL-Lifecycle anbinden](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/GPL.md#nem-87322bb4)
GPL-T18/T19/T20; MOV-Regression und Owner Feel-Gate erhalten.

**Quellen:**
- [game/include/nemisis/movement/MovementSystem.hpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/include/nemisis/movement/MovementSystem.hpp)
- [game/include/nemisis/movement/MovementTech.hpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/include/nemisis/movement/MovementTech.hpp)
- [game/src/net/MatchRules.cpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/net/MatchRules.cpp)
- [game/src/weapons/WeaponSimulation.cpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/weapons/WeaponSimulation.cpp)
- [game/include/nemisis/player/PlayerInputCommand.hpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/include/nemisis/player/PlayerInputCommand.hpp)

---

### ⚠️ GPL-F16 · Feedback und Events ohne gemeinsamen Lifecycle

**P1** **Prüfung offen**

**Ist / Nachweis:** FireResult, DamageResult, MatchStepEvents, MovementTechCues, lokale Timer und Match HUD Counter-Differenzen. NET-F15/MOV Events sind gemeinsame Grundlage.

**Reproduktion (geplant):** Wiederholte Prediction, mehrere Events je Snapshot, Life-/Item-Wechsel und Cancel testen.

**Soll / Lösung:** NET/MOV Event IDs erweitern, typisierte Batches und read-only UI/ANM/Audio.

**Status:** Quellbefund / Prüfrisiko – offen; keine neue Reproduktion.

- [ ] Exakte Revision und reproduzierbare Fixture festhalten
- [ ] Ist/Soll und tatsächliche Auswirkung prüfen
- [ ] Kleinsten geeigneten Fix und Consumer-Gate belegen

↳ [ENG · P1 · GPL-08 · GPL-P08a · Typisierte Gameplay Result Events und immutable Commit Batches definieren](../tasks/GPL.md#eng-d1c73144)
GPL-T24/T25/T29; ein autoritativer Commit, mehrere read-only Consumer.

↳ [NEM · P1 · GPL-08 · GPL-P08b · Gemeinsame GPL-Commit-Phasen in Nemisis Match/Training integrieren](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/GPL.md#nem-0cdadc6a)
GPL-T01/T22/T24/T30; keine unbeabsichtigte Container-Iterationsabhängigkeit.

↳ [NEM · P1 · GPL-09 · GPL-P09c · GPL-States und Events in vorhandene Prediction/Reconciliation integrieren](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/GPL.md#nem-b1abe8d7)
GPL-T25/T26/T27/T30; keine doppelte Mutation/Feedback bei Replay.

↳ [NEM · P1 · GPL-06 · GPL-P07d · Gemeinsame Equipment View Models für Menü, HUD und Presentation bereitstellen](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/GPL.md#nem-a793ab41)
GPL-T08/T25/T26; UI zeigt State/Definition desselben gültigen Profils.

**Quellen:**
- [game/src/net/MatchSimulation.cpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/net/MatchSimulation.cpp)
- [game/include/nemisis/player/PlayerHealth.hpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/include/nemisis/player/PlayerHealth.hpp)
- [game/include/nemisis/weapons/WeaponTypes.hpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/include/nemisis/weapons/WeaponTypes.hpp)
- [game/src/net/MatchRules.cpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/net/MatchRules.cpp)
- [game/src/GameApp.cpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/GameApp.cpp)

---

### ⚠️ GPL-F20 · Allgemeine GPL-Authoring-Verträge fehlen

**P2** **Prüfung offen**

**Ist / Nachweis:** Engine CMake bindet kein separates gameplay-Modul ein; WorldDocument bietet einfache Varianten; Game AuthoredWorld akzeptiert nur spawn marker. Gameplay Effects, Objectives, Tags/Graph nicht nachgewiesen.

**Reproduktion (geplant):** Minimalen Character/Ability/Interaction-Authoring-Consumer als Gate spezifizieren, keine aktuelle Implementierung behaupten.

**Soll / Lösung:** Kleiner typisierter GPL Runtime-Slice, Studio Preview über denselben Consumer; Objectives/Graph erst später.

**Status:** Quellbefund / Prüfrisiko – offen; keine neue Reproduktion.

- [ ] Exakte Revision und reproduzierbare Fixture festhalten
- [ ] Ist/Soll und tatsächliche Auswirkung prüfen
- [ ] Kleinsten geeigneten Fix und Consumer-Gate belegen

↳ [ENG · P0 · GPL-02 · GPL-P02d · Typisierte Gameplay Definition Schemas und AST-Handles definieren](../tasks/GPL.md#eng-edcdf338)
GPL-T02/T03/T04/T26; immutable, rendererfreie Gameplay Definition Sets.

↳ [ENG · P1 · GPL-02 · GPL-P05a · Gameplay Tags und Conditions mit eindeutiger Source-Ownership entwickeln](../tasks/GPL.md#eng-19c1e39a)
GPL-T18/T20; Conditions reproduzierbar, Tags widersprechen bestätigtem State nicht.

↳ [ENG · P1 · GPL-04 · GPL-P05c · Bounded Gameplay Effects, Lifetime und Stacking implementieren](../tasks/GPL.md#eng-b4d49799)
GPL-T17/T29; keine unbegrenzten Effect-/Timer-Listen.

↳ [ENG · P1 · GPL-07 · GPL-P07g · Gameplay Entity Factory und Prefab-Component-Vertrag vorbereiten](../tasks/GPL.md#eng-942bb6b5)
GPL-T15/T21/T28; WORLD besitzt Serialisierung, GPL nur Gameplay-Semantik.

↳ [ENG · P2 · GPL-11 · GPL-P10e · Begrenzten typisierten Gameplay Graph Compiler als Pilot evaluieren](../tasks/GPL.md#eng-1350beb2)
GPL-T18/T20/T28/T29; erst nach stabilen Runtime-Verträgen; kein universelles Scripting auf Vorrat.

↳ [STU · P1 · GPL-10 · GPL-P10a · Character Archetype und Attribute/Effect Inspector integrieren](../../studio/tasks/GPL.md#stu-a0a94a52)
GPL-T16/T17/T28; keine zweite Preview-Simulation.

↳ [STU · P1 · GPL-10 · GPL-P10b · Ability Designer mit Conditions, Timing und Action Diagnostics integrieren](../../studio/tasks/GPL.md#stu-ca8f764d)
GPL-T18/T19/T20/T28; tatsächlicher Consumer-Roundtrip.

↳ [STU · P1 · GPL-10 · GPL-P10d · Interaction- und Scenario-Authoring in World/Diagnostics integrieren](../../studio/tasks/GPL.md#stu-63211079)
GPL-T21/T22/T23/T28; keine ungestützten Marker als spielbar ausgeben.

**Quellen:**
- [CMakeLists.txt](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/CMakeLists.txt)
- [game/include/nemisis/weapons/WeaponTypes.hpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/include/nemisis/weapons/WeaponTypes.hpp)
- [game/include/nemisis/player/PlayerComponents.hpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/include/nemisis/player/PlayerComponents.hpp)
- [game/include/nemisis/movement/MovementTech.hpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/include/nemisis/movement/MovementTech.hpp)
- [game/include/nemisis/movement/MovementSystem.hpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/include/nemisis/movement/MovementSystem.hpp)

---

### 🔗 Weitere kanonische GPL-Befunde im Partnerprojekt

- **GPL-F01** · Nemisis · Zwei Gameplay-Integrationspfade
- **GPL-F02** · Nemisis · Definitionen Training/Match
- **GPL-F03** · Nemisis · Numerische Config-Domäne
- **GPL-F05** · Nemisis · Attachment-Kompatibilität
- **GPL-F07** · Nemisis · Eliminated-Permission im lokalen Pfad
- **GPL-F08** · Nemisis · Nullwert und fehlender Offset vermischt
- **GPL-F09** · Nemisis · Action Timing und Metriken
- **GPL-F10** · Nemisis · Health-/Damage-Domäne
- **GPL-F11** · Nemisis · Separate Target- und Player-Health
- **GPL-F12** · Nemisis · Training Pickup ist Auswahlstation
- **GPL-F14** · Nemisis · Mobility Modifier ohne nachgewiesenen Consumer
- **GPL-F15** · Nemisis · Mode-Config ohne Runtime-Support
- **GPL-F17** · Nemisis · Respawn-/Reset-Scopes verteilt
- **GPL-F18** · Nemisis · Holstered Timer und Item Lifecycle
- **GPL-F19** · Nemisis · UI-/Training-/Match-Datenquelle

**GPL Keywords:** `gameplay` · `GPL` · `character` · `abilities` · `attributes` · `effects` · `inventory` · `interaction` · `authority` · `studio` · `QA`

---

<a name="kapitel-15"></a>

## 🐛 CORE-F01–F24 · Quellcodebefunde und Prüfrisiken

**Offene Prüfrisiken — keine neu reproduzierten Laufzeitfehler.**

Audit 06.12.2026 · Engine Main `b1d639714f68d0d472e1cf8e9c56786522a390ef` · Game Main `2abcee7e51987c221c7bb60c9b6f2874d54ce116` · beide Nemisis-Pins `4957f2de14a10a8a49c74bc18d77e3904e5375bf`. Codebasis der unmittelbar vorausgegangenen Fachanalyse; keine neue Implementierung oder Testausführung. Vor Arbeit erneut Revisionen/Consumer prüfen.

> **Triage und Evidenz**
>
> Code-Eigenschaft ist belegbar; Auswirkung, Häufigkeit und echte Performance müssen mit dem jeweiligen Repro nachgewiesen werden. Kein Bug gilt als behoben. P0/P1 aus dem Audit; zusätzliche Verbraucher-Tests sind nicht neue Defektbehauptungen.

- **Befunde im gemeinsamen Register** · 24
- **Für diese Note relevant** · 24
- **P0 in dieser Note** · 13
- **Neu ausgeführte Regressionen** · keine

---

### CORE-F01 · EntityId ohne World Identity

**P0 · Prüfbedarf**

**Ist:** Entity.hpp: uint32 index und generation, packed() = generation<<32 | index. World.cpp isAlive prüft nur Index, alive, generation.

**Auswirkung / Grenze:** Ein Handle einer anderen World kann bei identischer lokaler Identität akzeptiert werden. Bei zwei neuen Worlds ist dies direkt aus dem Code ableitbar. Kein belegter aktueller Multi-World-Laufzeitfehler.

**Reproduktion:** World A und B erstellen je ihre erste Entity (0/1). A-Handle bei B an isAlive/get/add/destroy übergeben; Ziel nach künftigem EntityRef-Contract: Ablehnung.

**Lösung / Soll:** Kompakte Local ID intern, WorldId/Epoch+EntityId als externe EntityRef; alle Cross-World-Grenzen prüfen. RigidBodyHandle ist vorhandene Referenz.

**Regression:** CORE-T02/T33.

**Quellen:**
- [`engine/include/novacore/ecs/Entity.hpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/include/novacore/ecs/Entity.hpp)
- [`engine/src/ecs/World.cpp#L8-L56`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/ecs/World.cpp#L8-L56)
- [`engine/include/novacore/physics/RigidBodyWorld.hpp#L18-L25`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/include/novacore/physics/RigidBodyWorld.hpp#L18-L25)

↳ [ENG · P0 · CORE-01 · CORE-P02a · World-übergreifende Entity-Referenzen und World Epoch absichern](../tasks/CORE.md#eng-a709d97f)
CORE-F01 · Kompakte Local ID intern, WorldId/Epoch+EntityId als externe EntityRef; alle Cross-World-Grenzen prüfen. RigidBodyHandle ist vorhandene Referenz. Abnahme: CORE-T02/T33.

---

### CORE-F02 · Generation Wrap und Slot Capacity

**P1 · Prüfbedarf**

**Ist:** World.cpp erhöht generation ohne Wrap-Policy; create castet slots_.size() zu uint32.

**Auswirkung / Grenze:** Bei extremem Churn kann ein alter Handle wieder gültig werden; Index-Sentinel darf nicht als lebendiger Slot entstehen. Produktionsrisiko, nicht beobachteter Normalbetriebsausfall.

**Reproduktion:** Test-Generation künstlich klein injizieren; Wrap, reuse und max index simulieren; stale handle und aliveCount prüfen.

**Lösung / Soll:** Generation 0 reservieren, Kapazitätsprüfung, Slot Retirement/World Epoch statt unkontrolliertem Wrap.

**Regression:** CORE-T01/T03/T07.

**Quellen:**
- [`engine/include/novacore/ecs/Entity.hpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/include/novacore/ecs/Entity.hpp)
- [`engine/src/ecs/World.cpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/ecs/World.cpp)

↳ [ENG · P0 · CORE-01 · CORE-P02b · Entity Generation Wrap, Slot-Kapazität und Retirement definieren](../tasks/CORE.md#eng-acc3677a)
CORE-F02 · Generation 0 reservieren, Kapazitätsprüfung, Slot Retirement/World Epoch statt unkontrolliertem Wrap. Abnahme: CORE-T01/T03/T07.

---

### CORE-F03 · Lesender Zugriff legt Store an

**P0 · Prüfbedarf**

**Ist:** World.hpp: mutable getComponent und removeComponent nutzen store<T>(), das fehlende Stores erstellt. const getComponent nutzt storeIfExists.

**Auswirkung / Grenze:** Read-only Phase kann Registry allokieren/mutieren; fehlender Store ist nicht dasselbe wie registrierter leerer Store.

**Reproduktion:** In leerer World unbekannten Component-Typ per mutable get/remove abfragen; Store-/Allocation Count vor/nach vergleichen; const Vergleich.

**Lösung / Soll:** findStore und ensureStore trennen, Alive/World-Validation und explizite Registrierung vor parallelen Phasen.

**Regression:** CORE-T04/T05.

**Quellen:**
- [`engine/include/novacore/ecs/World.hpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/include/novacore/ecs/World.hpp)

↳ [ENG · P0 · CORE-01 · CORE-P02c · Nicht mutierende Component Reads und Store-Registrierung trennen](../tasks/CORE.md#eng-9b6966c2)
CORE-F03 · findStore und ensureStore trennen, Alive/World-Validation und explizite Registrierung vor parallelen Phasen. Abnahme: CORE-T04/T05.

---

### CORE-F04 · Hash Map statt dichter Component-Iteration

**P1 · Prüfbedarf**

**Ist:** stores_ unordered_map<type_index,unique_ptr<IComponentStore>>; je Store unordered_map<packedId,T>.

**Auswirkung / Grenze:** Potenzielle Indirektion/Cache-Kosten bei vielen Entities. Der tatsächliche lokale Game-Consumer ist klein; kein gemessener aktueller FPS-Engpass.

**Reproduktion:** Hash-Map-Referenz mit denselben Daten, Operationen und Seeds wie EnTT/Flecs; Random Lookup getrennt von Dense/Multi-Query und Churn.

**Lösung / Soll:** Backend nach Messung auswählen; kompakte Pools, Hot/Cold-Daten und stable/pinned Storage Policy bei Bedarf.

**Regression:** CORE-T07/T08/T09.

**Quellen:**
- [`engine/include/novacore/ecs/World.hpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/include/novacore/ecs/World.hpp)
- [`game/src/player/PlayerSpawn.cpp`](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/player/PlayerSpawn.cpp)

↳ [ENG · P1 · CORE-02 · CORE-P05a · Hash Map, EnTT und Flecs unter identischem ECS-Workload vergleichen](../tasks/CORE.md#eng-9528e75b)
CORE-F04 · Backend nach Messung auswählen; kompakte Pools, Hot/Cold-Daten und stable/pinned Storage Policy bei Bedarf. Abnahme: CORE-T07/T08/T09.

---

### CORE-F05 · Destroy iteriert alle registrierten Stores

**P1 · Prüfbedarf**

**Ist:** World.cpp destroyEntity loops alle stores_, nicht nur vorhandene Components der Entity.

**Auswirkung / Grenze:** Kosten steigen mit registrierten Typen auch bei sparse Entity; Free-list-/Component-Lifetime müssen bei Fehlerpfaden konsistent bleiben.

**Reproduktion:** Entity mit vier Components bei 4/16/64/128 bzw. 200 registrierten Typen zerstören; stores visited, latency, destructor count messen.

**Lösung / Soll:** Component Membership/Signatur bzw. Archetype-Location aus gewähltem Backend nutzen, targeted destroy; idempotente Remove/Destroy.

**Regression:** CORE-T01/T07/T08.

**Quellen:**
- [`engine/src/ecs/World.cpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/ecs/World.cpp)
- [`engine/include/novacore/ecs/World.hpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/include/novacore/ecs/World.hpp)

↳ [ENG · P0 · CORE-01 · CORE-P02b · Entity Generation Wrap, Slot-Kapazität und Retirement definieren](../tasks/CORE.md#eng-acc3677a)
CORE-F05 · Component Membership/Signatur bzw. Archetype-Location aus gewähltem Backend nutzen, targeted destroy; idempotente Remove/Destroy. Abnahme: CORE-T01/T07/T08.

---

### CORE-F06 · Teilweise Entity-Erstellung möglich

**P0 · Prüfbedarf**

**Ist:** PlayerSpawn erzeugt eine Entity, fügt nacheinander zehn Components hinzu; kein eigener Rollback. addComponent kann Store/Value allokieren.

**Auswirkung / Grenze:** Failure während Konstruktion kann Teil-Entity zurücklassen; nachgelagerte Consumer erwarten vollständige State-Sets.

**Reproduktion:** Fault Injection an jedem addComponent-Schritt; aliveCount, Component-Dtors und published entity refs prüfen.

**Lösung / Soll:** EntityBuilder/Transaction mit unveröffentlichtem Kandidat, required components, full rollback. Gameplay/Physics registration über gemeinsame Commit-Ports.

**Regression:** CORE-T06/T07/T10.

**Quellen:**
- [`game/src/player/PlayerSpawn.cpp`](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/player/PlayerSpawn.cpp)
- [`engine/include/novacore/ecs/World.hpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/include/novacore/ecs/World.hpp)

↳ [ENG · P0 · CORE-01 · CORE-P02d · Transaktionalen Entity Builder und Component-Lifetime-Contract entwickeln](../tasks/CORE.md#eng-d22f47f0)
CORE-F06 · EntityBuilder/Transaction mit unveröffentlichtem Kandidat, required components, full rollback. Gameplay/Physics registration über gemeinsame Commit-Ports. Abnahme: CORE-T06/T07/T10.

---

### CORE-F07 · Keine allgemeine Query-/Structural-Change-API

**P1 · Prüfbedarf**

**Ist:** World public API nur Create/Destroy/Alive und Einzelkomponenten. Keine Views, system registration oder deferred commands im untersuchten ECS.

**Auswirkung / Grenze:** Große Worlds müssten eigene Listen/Iteration pflegen; bei dichtem Storage können direkte Mutationen Iteratoren invalidieren.

**Reproduktion:** Synthetische mixed component fixture; include/exclude, missing pool, add/remove während iteration und concurrent command buffers testen.

**Lösung / Soll:** Typisierte Read/Write Queries, Change Tracking, deferred entity tokens und Structural Commit.

**Regression:** CORE-T08/T09/T10/T11.

**Quellen:**
- [`engine/include/novacore/ecs/World.hpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/include/novacore/ecs/World.hpp)

↳ [ENG · P1 · CORE-03 · CORE-P05c · Typisierte ECS Queries, Read-/Write-Views und Filter implementieren](../tasks/CORE.md#eng-c5d59d76)
CORE-F07 · Typisierte Read/Write Queries, Change Tracking, deferred entity tokens und Structural Commit. Abnahme: CORE-T08/T09/T10/T11.

---

### CORE-F08 · Kein sicherer paralleler ECS-Zugriffsvertrag

**P0 · Prüfbedarf**

**Ist:** Raw component pointer und lazy Store creation; kein Lock/Read-/Write-Scope/structural barrier in World API.

**Auswirkung / Grenze:** Unkoordinierte parallele Aufrufe können Datenrennen, invalidation oder nichtdeterministische Mutationen verursachen. Nicht als vorhandenes Race im seriellen Game behaupten.

**Reproduktion:** Künftigen Read/Write-Graph mit absichtlich kollidierenden accesses validieren; CPU TSan, parallel disjoint batches und forbidden structural mutation.

**Lösung / Soll:** System access descriptors, immutable read snapshots, single writer oder nachgewiesen disjunkte Writes, bounded structural commands und deterministischer Commit.

**Regression:** CORE-T11/T18/T34.

**Quellen:**
- [`engine/include/novacore/ecs/World.hpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/include/novacore/ecs/World.hpp)
- [`game/src/net/MatchSimulation.cpp`](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/net/MatchSimulation.cpp)

↳ [ENG · P1 · CORE-06 · CORE-P06d · System Registry und typisierte Component-/Resource-Access-Descriptors entwickeln](../tasks/CORE.md#eng-fe0f3a8f)
CORE-F08 · System access descriptors, immutable read snapshots, single writer oder nachgewiesen disjunkte Writes, bounded structural commands und deterministischer Commit. Abnahme: CORE-T11/T18/T34.

---

### CORE-F09 · Nonfinite Fixed-Step-Werte

**P0 · Prüfbedarf**

**Ist:** FixedStep.cpp/Application.cpp prüfen tickHz<=0. NaN passiert Vergleich; positive Inf ergibt dt=0, shouldStep/consumeStep können ohne Fortschritt bleiben.

**Auswirkung / Grenze:** Ungültiger Konfigurationswert kann Tick-Fortschritt blockieren oder Endlositeration auslösen.

**Reproduktion:** Mit FakeClock und timeout-sicherem Test NaN/Inf/0/extreme rates, maxFrameSeconds und delta testen; keine ungebremste Schleife starten.

**Lösung / Soll:** Finite/positive/upper-bound validation, expliziter Fehler oder dokumentierter Default, Step/alpha invariant.

**Regression:** CORE-T14/T15.

**Quellen:**
- [`engine/src/core/FixedStep.cpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/core/FixedStep.cpp)
- [`engine/src/core/Application.cpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/core/Application.cpp)

↳ [ENG · P0 · CORE-01 · CORE-P04a · Fixed-Step-Konfiguration und Clock-Eingaben endlich und begrenzt validieren](../tasks/CORE.md#eng-a4d78ba3)
CORE-F09 · Finite/positive/upper-bound validation, expliziter Fehler oder dokumentierter Default, Step/alpha invariant. Abnahme: CORE-T14/T15.

---

### CORE-F10 · Catch-up-Arbeitsbudget und Dropped Time fehlen

**P0 · Prüfbedarf**

**Ist:** Application clamp delta auf 0,25 s; innerer while(shouldStep()) ohne explizites Work-/Step-Limit. Nominal 15 steps @60 Hz oder 32 @128 Hz bei leerem Accumulator, Restzeit/Rundung beachten.

**Auswirkung / Grenze:** Stall-Recovery kann langen Frame erzeugen; verworfene Zeit nicht gesondert sichtbar. Client/Server dürfen Zeit nicht gleich behandeln.

**Reproduktion:** 100/250/400-ms fake-clock hitch und variierende Tickkosten; accepted/dropped time, debt, executed steps und frame latency erfassen.

**Lösung / Soll:** Gemeinsame Time Contracts; MOV-08 PrePoll/Catch-up und SRV-02 Deadline/Overload bleiben kanonisch. Stop zwischen Ticks und explicit recovery.

**Regression:** CORE-T14/T15/T16.

**Quellen:**
- [`engine/src/core/Application.cpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/core/Application.cpp)
- [`engine/src/core/FixedStep.cpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/core/FixedStep.cpp)
- [`game/src/GameApp.cpp`](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/GameApp.cpp)

↳ [ENG · P0 · CORE-01 · CORE-P04a · Fixed-Step-Konfiguration und Clock-Eingaben endlich und begrenzt validieren](../tasks/CORE.md#eng-a4d78ba3)
CORE-F10 · Gemeinsame Time Contracts; MOV-08 PrePoll/Catch-up und SRV-02 Deadline/Overload bleiben kanonisch. Stop zwischen Ticks und explicit recovery. Abnahme: CORE-T14/T15/T16.

---

### CORE-F11 · Pre-Simulation Input Poll fehlt im heutigen Client Loop

**P0 · Prüfbedarf**

**Ist:** Application führt fixed callbacks vor onFrame aus; Nemisis onFrame pollt Input. Bereits MOV-F01/MOV-08 erfasst.

**Auswirkung / Grenze:** Bei 0/multi Tick Frames können input age und Edge-Zuordnung abweichen; keine neue gemessene Input-Latenz.

**Reproduktion:** Timestamped Event Trace mit Null-/Multi-Tick Frame, hitch, focus changes und input edge replay.

**Lösung / Soll:** MOV-P02c bestehende Task als Owner behalten; CORE Tick/PresentationContext und sichere Phase bereitstellen.

**Regression:** CORE-T15 (plus MOV-Tests).

**Quellen:**
- [`engine/src/core/Application.cpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/core/Application.cpp)
- [`game/src/GameApp.cpp`](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/GameApp.cpp)

↳ [ENG · P0 · CORE-07 · CORE-P04b · Tick-/Presentation-Kontexte und Client-Phasen kompatibel trennen](../tasks/CORE.md#eng-9a59dc87)
CORE-F11 · MOV-P02c bestehende Task als Owner behalten; CORE Tick/PresentationContext und sichere Phase bereitstellen. Abnahme: CORE-T15 (plus MOV-Tests).

---

### CORE-F12 · Stop State ist gewöhnlicher bool

**P0 · Prüfbedarf**

**Ist:** Application::requestStop setzt stopRequested_; äußere loop condition prüft Wert, kein inner tick stop check.

**Auswirkung / Grenze:** Cross-thread Stop ohne Synchronisierung wäre data race; bei Single-thread-Aufrufen unproblematisch.

**Reproduktion:** Stop aus Worker simulieren; stop zwischen Fixed Ticks und während startup/commit; TSan geeigneter CPU-Build.

**Lösung / Soll:** StopToken/atomic state, eindeutige Run/Reset-Semantik und safe tick boundaries; SRV signal/drain als Consumer.

**Regression:** CORE-T16/T20.

**Quellen:**
- [`engine/include/novacore/core/Application.hpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/include/novacore/core/Application.hpp)
- [`engine/src/core/Application.cpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/core/Application.cpp)

↳ [ENG · P0 · CORE-07 · CORE-P04c · Threadsicheren Application Stop und exception-safe Lifecycle sicherstellen](../tasks/CORE.md#eng-0f5666b1)
CORE-F12 · StopToken/atomic state, eindeutige Run/Reset-Semantik und safe tick boundaries; SRV signal/drain als Consumer. Abnahme: CORE-T16/T20.

---

### CORE-F13 · Callback-Exception umgeht normalen Shutdown

**P0 · Prüfbedarf**

**Ist:** Application::run ruft onShutdown nur am normalen Ende; GameApp destructor stopAssetImport; jthread bewusst letztes Member.

**Auswirkung / Grenze:** Explizite Cleanup-Callbacks können ausbleiben, RAII kann trotzdem bereinigen. Kein pauschaler Leak-Claim.

**Reproduktion:** onStartup/onFixedTick/onFrame/onShutdown gezielt scheitern lassen; welche Services initialisiert, gestoppt und freigegeben wurden erfassen.

**Lösung / Soll:** Exception-safe Lifecycle mit Teilerfolgsjournal, original error erhalten, inverse Service Dependencies; Worker vor Resource Release.

**Regression:** CORE-T17/T20.

**Quellen:**
- [`engine/src/core/Application.cpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/core/Application.cpp)
- [`game/src/GameApp.cpp#L162-L174`](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/GameApp.cpp#L162-L174)
- [`game/include/nemisis/GameApp.hpp`](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/include/nemisis/GameApp.hpp)

↳ [ENG · P0 · CORE-07 · CORE-P04c · Threadsicheren Application Stop und exception-safe Lifecycle sicherstellen](../tasks/CORE.md#eng-0f5666b1)
CORE-F13 · Exception-safe Lifecycle mit Teilerfolgsjournal, original error erhalten, inverse Service Dependencies; Worker vor Resource Release. Abnahme: CORE-T17/T20.

---

### CORE-F14 · Unvollständig validierter File Read

**P0 · Prüfbedarf**

**Ist:** readTextFile seekg/tellg/resize/read ohne Status-/Größenlimit nach open. Negative tellg cast zu size_t; Short Read kann TextFile ergeben.

**Auswirkung / Grenze:** Übermäßige Allocation oder unvollständiges Dokument; kein neuer exploit-/crash-Nachweis.

**Reproduktion:** Injizierter seek/tell/read failure, file shrink, nonregular/oversize file und short read; output unchanged/typed error.

**Lösung / Soll:** Bounded Reader mit checked size, vollständigem Status/gcount, capacity und Error Contract; AST-P02a/VFS konsumieren allgemeine IO.

**Regression:** CORE-T28/T21.

**Quellen:**
- [`engine/src/io/FileSystem.cpp#L17-L32`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/io/FileSystem.cpp#L17-L32)
- [`engine/include/novacore/io/FileSystem.hpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/include/novacore/io/FileSystem.hpp)

↳ [ENG · P0 · CORE-01 · CORE-P03a · Allgemeines readTextFile gegen Seek-/Größen-/Short-Read-Fehler härten](../tasks/CORE.md#eng-984fca49)
CORE-F14 · Bounded Reader mit checked size, vollständigem Status/gcount, capacity und Error Contract; AST-P02a/VFS konsumieren allgemeine IO. Abnahme: CORE-T28/T21.

---

### CORE-F15 · JSON-Grammatik, Unicode und Nesting Limits

**P0 · Prüfbedarf**

**Ist:** parseNumber liest optional minus/dot/exponent ohne vollständige Ziffernregeln; parseString kein \u-Escape, raw control chars nicht ausdrücklich abgelehnt; recursive parse ohne depth bound.

**Auswirkung / Grenze:** Syntaxfehler können akzeptiert, gültiges Unicode abgelehnt und tiefe Eingaben zu hohem Aufwand führen.

**Reproduktion:** 01, 1., 1e, -, raw controls, Unicode surrogate pair, deep object/array, bad UTF8, duplicate key und byte limits testen.

**Lösung / Soll:** Strikter bounded Parser mit vollständigen Typen, grammar/UTF-8/depth validation; WorldJson als stärkere Referenz bewahren.

**Regression:** CORE-T23/T24/T26.

**Quellen:**
- [`engine/src/core/ConfigDocument.cpp#L14-L213`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/core/ConfigDocument.cpp#L14-L213)
- [`engine/src/world/WorldJson.cpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/world/WorldJson.cpp)

↳ [ENG · P0 · CORE-01 · CORE-P03b · JSON-Grammatik, Unicode, Limits und numerische Konvertierung absichern](../tasks/CORE.md#eng-5335fc4a)
CORE-F15 · Strikter bounded Parser mit vollständigen Typen, grammar/UTF-8/depth validation; WorldJson als stärkere Referenz bewahren. Abnahme: CORE-T23/T24/T26.

---

### CORE-F16 · Flache Config String Map verliert Typen und Pfade

**P0 · Prüfbedarf**

**Ist:** ConfigDocument set insert_or_assign. Dotted key und nested object können gleichen Pfad erzeugen; true/string true, null/string null und number/string number werden gleich gespeichert; leere Container verschwinden.

**Auswirkung / Grenze:** Fehlerhafte Schema-/Asset-Interpretation; doppelte Keys überschreiben.

**Reproduktion:** {"movement.speed":1,"movement":{"speed":2}} sowie leere arrays/objects, duplicate keys und primitive/string Varianten gegeneinander prüfen.

**Lösung / Soll:** Typed DOM und segmentierte Pfadidentität; ambiguity im Legacy Adapter ablehnen; Candidate erst vollständig publizieren.

**Regression:** CORE-T25/T23/T24.

**Quellen:**
- [`engine/src/core/ConfigDocument.cpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/core/ConfigDocument.cpp)
- [`engine/include/novacore/core/ConfigDocument.hpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/include/novacore/core/ConfigDocument.hpp)
- [`engine/src/assets/import/gltf/GltfReadUtils.hpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/assets/import/gltf/GltfReadUtils.hpp)

↳ [ENG · P0 · CORE-08 · CORE-P03c · Typisierte Config Documents mit kollisionsfreier Legacy-Path-Fassade entwickeln](../tasks/CORE.md#eng-f11a56a6)
CORE-F16 · Typed DOM und segmentierte Pfadidentität; ambiguity im Legacy Adapter ablehnen; Candidate erst vollständig publizieren. Abnahme: CORE-T25/T23/T24.

---

### CORE-F17 · Numerische Config-Konvertierung akzeptiert Teilverbrauch

**P0 · Prüfbedarf**

**Ist:** numberValue strtod prüft nur end==begin; kein full consumption, errno/range/finite check. intValue nutzt bereits from_chars full parse.

**Auswirkung / Grenze:** String 12abc kann 12 liefern; große Exponenten oder nicht endliche Werte können weitergegeben werden, sofern Consumer sie nicht abfangen.

**Reproduktion:** Malformed numeric tokens, quoted 12abc, overflow exponent, locale variants und NaN/Inf in ConfigDocument.set testen.

**Lösung / Soll:** Typ- und domain-strikte, locale-unabhängige numerische Konvertierung mit complete-consumption und finite checks. GPL/AST/MOV validieren fachliche Domänen.

**Regression:** CORE-T23/T27.

**Quellen:**
- [`engine/src/core/ConfigDocument.cpp#L265-L373`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/core/ConfigDocument.cpp#L265-L373)

↳ [ENG · P0 · CORE-01 · CORE-P03b · JSON-Grammatik, Unicode, Limits und numerische Konvertierung absichern](../tasks/CORE.md#eng-5335fc4a)
CORE-F17 · Typ- und domain-strikte, locale-unabhängige numerische Konvertierung mit complete-consumption und finite checks. GPL/AST/MOV validieren fachliche Domänen. Abnahme: CORE-T23/T27.

---

### CORE-F18 · Last Known Good bei Reload nicht zuverlässig abrufbar

**P1 · Prüfbedarf**

**Ist:** ConfigRegistry reload setzt loaded=false bei read/parse failure, find liefert dann nullptr; altes document kann intern verbleiben. watchJson ersetzt Entry beim Rewatch.

**Auswirkung / Grenze:** Neue fehlerhafte Datei kann vorherige gültige Konfiguration für Consumer unsichtbar machen; kein belegter aktueller Runtime-Ausfall.

**Reproduktion:** Valid revision A laden, invalid B schreiben/poll, active lookup und error prüfen; missing file/recovery/re-register testen.

**Lösung / Soll:** Active vs Candidate revision + ErrorStatus, schema validation vor safe boundary publication; immutable leases, Match Profile frozen.

**Regression:** CORE-T30/T19.

**Quellen:**
- [`engine/src/core/ConfigRegistry.cpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/core/ConfigRegistry.cpp)
- [`game/src/GameApp.cpp`](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/GameApp.cpp)

↳ [ENG · P0 · CORE-08 · CORE-P03e · ConfigRegistry Last Known Good und transaktionale Publication einführen](../tasks/CORE.md#eng-98b3b884)
CORE-F18 · Active vs Candidate revision + ErrorStatus, schema validation vor safe boundary publication; immutable leases, Match Profile frozen. Abnahme: CORE-T30/T19.

---

### CORE-F19 · File Watcher begrenzte Identität und Subscription Ownership

**P1 · Prüfbedarf**

**Ist:** lexically_normal path, exists/size/mtime. pollReloadsIfDue 250 ms. unwatch eines Namens entfernt shared path, rewatch kann alten Pfad weiter tracken.

**Auswirkung / Grenze:** Gleich große Änderungen bei gleichem timestamp können fehlen; mehrere Nutzer eines Pfads können sich gegenseitig unwatchen.

**Reproduktion:** Zwei Config-Namen auf gleichen Pfad, unwatch einen, ändern und poll; rewatch anderem Pfad, atomic rename, missing/permission/same-size mtime.

**Lösung / Soll:** Refcount/Subscription tokens, VFS identity, typed errors, budgeted scan und targeted content hash/debounce; nicht jede Datei pro Frame lesen.

**Regression:** CORE-T29/T28/T30.

**Quellen:**
- [`engine/src/io/FileSystem.cpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/io/FileSystem.cpp)
- [`engine/src/core/ConfigRegistry.cpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/core/ConfigRegistry.cpp)

↳ [ENG · P1 · CORE-08 · CORE-P03d · File Change Tracker mit Subscription Ownership und bounded Polling härten](../tasks/CORE.md#eng-26824f5a)
CORE-F19 · Refcount/Subscription tokens, VFS identity, typed errors, budgeted scan und targeted content hash/debounce; nicht jede Datei pro Frame lesen. Abnahme: CORE-T29/T28/T30.

---

### CORE-F20 · Spezialisierte Worker ohne gemeinsamen Scheduler

**P1 · Prüfbedarf**

**Ist:** Nemisis jthread asset worker, sky std::async, capture writer, Jolt SingleThreaded. Import besitzt release/acquire+join, CPU-only und StopToken; capture bounded backpressure.

**Auswirkung / Grenze:** Unkoordinierte CPU-Budgets/Shutdown bei künftigen Pools; nicht behaupten, existierende Worker seien generell unsicher.

**Reproduktion:** Baseline Thread Count, queue wait, critical path, stale results, cancellation und slow IO; repräsentativer job pilot.

**Lösung / Soll:** enkiTS/Taskflow vergleichen, CPU/IO/thread-affine Lanes; AST/RND/ANM/NET Consumer, Jolt erst nach sicherer PHY capture.

**Regression:** CORE-T18/T19/T20/T34.

**Quellen:**
- [`game/src/GameApp.cpp#L1915-L2021`](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/GameApp.cpp#L1915-L2021)
- [`engine/src/render/VulkanMaterialTextures.cpp#L462-L509`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/render/VulkanMaterialTextures.cpp#L462-L509)
- [`engine/src/render/VulkanFrameCapture.hpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/render/VulkanFrameCapture.hpp)
- [`engine/src/physics/RigidBodyWorld.cpp#L267-L332`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/physics/RigidBodyWorld.cpp#L267-L332)

↳ [ENG · P1 · CORE-05 · CORE-P08a · Gemeinsame Job-Fassade und enkiTS-/Taskflow-Pilot benchmarken](../tasks/CORE.md#eng-1832aa39)
CORE-F20 · enkiTS/Taskflow vergleichen, CPU/IO/thread-affine Lanes; AST/RND/ANM/NET Consumer, Jolt erst nach sicherer PHY capture. Abnahme: CORE-T18/T19/T20/T34.

---

### CORE-F21 · Keine gemeinsame CPU Memory Telemetry

**P1 · Prüfbedarf**

**Ist:** Core STL-Container, kein gemeinsames PMR/CPU-Domain-System gefunden. Jolt 8 MiB + malloc fallback; VMA optionaler staging adapter.

**Auswirkung / Grenze:** Fehlende gemeinsame Budgets, schwierige Peak-/Allocation-/Lifetime-Zuordnung bei paralleler Last. Nicht mit GPU VRAM gleichsetzen.

**Reproduktion:** Instrumentierte allocate/deallocate/peak und pressure fixtures bei ECS, physics scratch, pose, network/history, reset und shutdown.

**Lösung / Soll:** std::pmr tracking/bounded upstream, arenas/pools/worker scratch, explicit fallback and reset; mimalloc nur als gemessener Kandidat.

**Regression:** CORE-T21/T22/T07.

**Quellen:**
- [`engine/src/physics/RigidBodyWorld.cpp#L574-L610`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/physics/RigidBodyWorld.cpp#L574-L610)
- [`cmake/VmaStaging.cmake`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/cmake/VmaStaging.cmake)
- [`engine/include/novacore/ecs/World.hpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/include/novacore/ecs/World.hpp)

↳ [ENG · P1 · CORE-04 · CORE-P07b · CPU Memory Domains und Tracking Resource als gemeinsame Basis etablieren](../tasks/CORE.md#eng-68e98823)
CORE-F21 · std::pmr tracking/bounded upstream, arenas/pools/worker scratch, explicit fallback and reset; mimalloc nur als gemessener Kandidat. Abnahme: CORE-T21/T22/T07.

---

### CORE-F22 · type_index ist keine persistente Component Identity

**P1 · Prüfbedarf**

**Ist:** World stores keyed std::type_index(typeid(T)); keine stabile versionierte Field/Type Registry im Core.

**Auswirkung / Grenze:** Runtime identity nicht geeignet für Prefab/Scene/Replay/Wire/Inspector über Builds.

**Reproduktion:** Zwei schema revisions, stable field IDs, unknown/duplicate type und forbidden property write in preview testen.

**Lösung / Soll:** ComponentDescriptor, stable schema IDs, typed PropertyMetadata, getrennte Serialization Profiles und NET explicit schema mappings.

**Regression:** CORE-T31/T32.

**Quellen:**
- [`engine/include/novacore/ecs/World.hpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/include/novacore/ecs/World.hpp)
- [`engine/src/world/WorldJson.cpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/world/WorldJson.cpp)
- [`engine/src/net/SnapshotReplication.cpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/net/SnapshotReplication.cpp)

↳ [ENG · P1 · CORE-08 · CORE-P09a · Stabile Component Schema IDs und Property Reflection Registry entwickeln](../tasks/CORE.md#eng-52df5ff5)
CORE-F22 · ComponentDescriptor, stable schema IDs, typed PropertyMetadata, getrennte Serialization Profiles und NET explicit schema mappings. Abnahme: CORE-T31/T32.

---

### CORE-F23 · Synchroner globaler Logger

**P1 · Prüfbedarf**

**Ist:** Logger Singleton, mutex + std::cout. Thread-safe im Loggerpfad, aber blockierende Ausgabe. Nemisis eigene RAII phase timers.

**Auswirkung / Grenze:** Slow Sink kann wichtige Worker/Ticks blockieren; Trace-Volumen und Memory Pressure nicht zentral budgetiert.

**Reproduktion:** Langsamen Sink injizieren, concurrent logs, full queue, error/flush/shutdown; Tick work und wait getrennt messen.

**Lösung / Soll:** Structured bounded log/trace, per-worker metrics, sampling, explicit critical error channel; SRV Exporter konsumiert Core.

**Regression:** CORE-T20/T21/T17.

**Quellen:**
- [`engine/src/core/Log.cpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/core/Log.cpp)
- [`game/include/nemisis/GameApp.hpp`](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/include/nemisis/GameApp.hpp)
- [`engine/include/novacore/render/Renderer.hpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/include/novacore/render/Renderer.hpp)

↳ [ENG · P1 · CORE-10 · CORE-P10b · Gemeinsame Trace-/Metrics-API und CPU Critical Path messen](../tasks/CORE.md#eng-1fb8628e)
CORE-F23 · Structured bounded log/trace, per-worker metrics, sampling, explicit critical error channel; SRV Exporter konsumiert Core. Abnahme: CORE-T20/T21/T17.

---

### CORE-F24 · Source-Modularität ohne separate Core/ECS Targets

**P1 · Prüfbedarf**

**Ist:** CMakeLists registriert Subsysteme via target_sources auf novacore_engine STATIC; öffentliche Novacore::Engine-Fassade. SDL/Vulkan optional.

**Auswirkung / Grenze:** Dependency-Grenzen nicht vollständig erzwungen; kein direkter Schluss auf Größe oder RAM des gelinkten Binary.

**Reproduktion:** Headless minimal Core/ECS und installed SDK consumer, Include/Link graph, actual binary dependencies und native consumers prüfen.

**Lösung / Soll:** Kompatible Core/ECS Targets und private Backend-Adapter; SRV-05 Server-only Target-Gate und später Build/Platform wiederverwenden.

**Regression:** CORE-T07/T09/T31 + G6.

**Quellen:**
- [`CMakeLists.txt#L56-L95`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/CMakeLists.txt#L56-L95)
- [`engine/src/core/CMakeLists.txt`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/core/CMakeLists.txt)
- [`engine/src/ecs/CMakeLists.txt`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/ecs/CMakeLists.txt)

↳ [ENG · P1 · CORE-09 · CORE-P10a · Core-/ECS-Buildgrenzen und öffentliche Backend-Fassade vorbereiten](../tasks/CORE.md#eng-6a0def20)
CORE-F24 · Kompatible Core/ECS Targets und private Backend-Adapter; SRV-05 Server-only Target-Gate und später Build/Platform wiederverwenden. Abnahme: CORE-T07/T09/T31 + G6.

**Kanonisches Register:** [02 · NovaCore Engine | Bugs & Regressionen](Befunde.md) · [02 · NovaCore Engine | QA, Benchmarks & Contracts](Abnahme.md)

**CORE Keywords:** `CORE` · `invariants` · `race` · `IO` · `Config` · `Lifetime` · `triage`

---

**🏷️ Keywords:** `Novacore` · `engine` · `bugs` · `qa`

---

[Weiter zu Teil 2](Befunde-2.md)
