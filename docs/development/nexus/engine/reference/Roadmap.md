# ⚙️ Engineering-Roadmap

[Gemeinsame Integration](../../README.md) · [NovaCore Engine](../README.md) · [Nemisis](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/README.md) · [NovaCore Studio](../../studio/README.md)

Nexus-Export vom 12. Dezember 2026 · [Aktueller Abgleich](../../README.md)

Datierte Messwerte und Fortschrittsanzeigen gelten für den jeweiligen Quellstand. Die verlinkten Aufgaben enthalten die Voraussetzungen und Abnahmekriterien.

<!-- Nexus note 2254893e-bd2f-5050-aa83-488f09b97ad1 · 2026-12-07T09:36:04.950Z -->

**Teil 1** · [Teil 2](Roadmap-2.md) · [Teil 3](Roadmap-3.md)

- [📌 Fachplan-Navigation](#kapitel-1)
- [🧭 Reihenfolge der technischen Pakete](#kapitel-2)
- [🔗 P0 · Integration & Contracts](#kapitel-3)
- [🎨 Renderer · B3 bis B6](#kapitel-4)
- [🎨 Renderer-Roadmap · RND-00 bis RND-08](#kapitel-5)
- [👥 Arbeitsteilung & Integration](#kapitel-6)
- [🧱 Physics, Import & Runtime](#kapitel-7)
- [📦 Asset Roadmap · AST-00 bis AST-10](#kapitel-8)
- [🧱 Physics-Roadmap · PHY-00 bis PHY-11](#kapitel-9)
- [✅ Vorgehen pro Slice](#kapitel-10)
- [🔀 Abhängigkeiten & Querverweise](#kapitel-11)
- [🧭 MOV · Roadmap & native Arbeitspakete](#kapitel-12)
- [📚 Quellen & Belege](#kapitel-13)
- [🧭 NET · Roadmap / native Arbeitspakete](#kapitel-14)
- [🧭 SRV · Roadmap / Development Packages (06.12.2026)](Roadmap-2.md#kapitel-15)
- [🧭 ANM · Advanced Animation & Rigging Roadmap · 06.12.2026](Roadmap-2.md#kapitel-16)
- [🎮 Bereich 08 · Advanced Gameplay Framework](Roadmap-2.md#kapitel-17)
- [🧭 GPL-00–12 · Entwicklungsreihenfolge](Roadmap-2.md#kapitel-18)
- [🔗 Bereits vorhandene Aufgaben (erweitert, nicht ersetzt)](Roadmap-2.md#kapitel-19)
- [🧭 CORE-00 bis CORE-12 · Entwicklungsroadmap](Roadmap-3.md#kapitel-20)
- [🧭 WLD-00–12 · World & Level Roadmap](Roadmap-3.md#kapitel-21)
- [🎧 AUD · Roadmap & Agent-Packages](Roadmap-3.md#kapitel-22)
- [🧭 STU · Roadmap und Agent-Packages · Novacore](Roadmap-3.md#kapitel-23)

> **🛠️ Fachanalyse 12 · STU ergänzt**
>
> 12/14 Fachbereiche analysiert und dokumentiert; kein Engine-Fertigstellungsgrad. Neuer STU-Abschnitt weiter unten. 45 neue native Tasks offen. Frühere Fachwidgets bleiben historische Momentaufnahmen.

> **🎧 Fachanalyse 11 · AUD ergänzt**
>
> 11/14 Fachbereiche analysiert und dokumentiert; kein Engine-Fertigstellungsgrad. Neuer AUD-Abschnitt weiter unten. 52 neue native Tasks offen; frühere Fachwidgets bleiben historische Momentaufnahmen.

> **🗺️ Fachanalyse 10 · WLD ergänzt**
>
> 10/14 Fachbereiche analysiert und dokumentiert; kein Engine-Fertigstellungsgrad. WLD-Abschnitt in dieser Note weiter unten. Alle neuen Tasks offen; frühere Fachwidgets bleiben historische Momentaufnahmen.

**Modulare Architektur · messbare Schritte statt Rewrite** · Stand **5. Dezember 2026**

- **Priorisierte Arbeitspakete** · B3–B6 + C
- **Offene Recovery-Roadmap-Aufgaben (B3–B6/C)** · 5
- **Nächster Import-Slice** · Scene Nodes / Matrix

**Engineering-Roadmap**  **Kleine Slices**

> **Scope**
>
> Kein spekulativer Rewrite. Renderer und Importer in kleinen Slices mit stabilen APIs konsolidieren.

> **🌐 Fachanalyse 05 · NET jetzt dokumentiert**
>
> Neuer NET-Abschnitt weiter unten. 5 von 14 Bereichen analysiert und dokumentiert; kein Engine-Fertigstellungsgrad. Frühere RND-/AST-/PHY-/MOV-Statuswidgets sind historische Momentaufnahmen. Alle neuen NET-Aufgaben sind offen.

> **🖥️ Fachanalyse 06 · SRV ergänzt**
>
> Neuer SRV-Abschnitt weiter unten. 6/14 Fachbereiche dokumentiert. Alle neuen Tasks offen; ältere RND/AST/PHY/MOV/NET-Widgets sind historische Momentaufnahmen.

> **🦴 Fachanalyse 07 · ANM ergänzt**
>
> Neuer ANM-Abschnitt weiter unten. 7/14 Fachbereiche dokumentiert; neue Aufgaben offen. Frühere RND/AST/PHY/MOV/NET/SRV-Widgets sind historische Momentaufnahmen.

> **🎮 Fachanalyse 08 · GPL ergänzt**
>
> 8/14 Fachbereiche analysiert und dokumentiert. Kein Engine-Fertigstellungsgrad. Neuer GPL-Abschnitt weiter unten; alle neuen Aufgaben offen. Frühere Fachwidgets bleiben historische Momentaufnahmen.

> **🧩 Fachanalyse 09 · CORE ergänzt**
>
> 9/14 Fachbereiche analysiert und dokumentiert; kein Engine-Fertigstellungsgrad. Neuer CORE-Abschnitt in dieser Note weiter unten. Alle neuen Tasks offen, bisherige Fachwidgets bleiben historische Momentaufnahmen. CORE ist gemeinsamer ECS-/Job-/Memory-/Lifecycle-Unterbau.

---

<a name="kapitel-1"></a>

## 📌 Fachplan-Navigation

- **RND-00–08** · Renderer-Planung vollständig erhalten.
- **AST-00–10** · Asset-Fachplan und native Arbeitspakete in eigener Sektion weiter unten.
- **PHY-00–11** · Physics & Collision: Correctness, World/Queries, KCC/Jolt, State/History, Consumer/QA.
- **AST-P01/P02** · Normalen, geprüfte Bytebereiche und sichere Source-Pfade zuerst.
- **AST-P03/P04/P05/P06** · Shared Geometry, Dependencies, bestehender RND-KTX2-Pilot, Game-Consumer.

*Die bestehenden RND-02-Aufgaben sind in AST erneut verlinkt, nicht dupliziert. Native Tasks zeigen den verbindlichen Status; Fachpläne enthalten keine künstlichen Fristen.*

---

<a name="kapitel-2"></a>

## 🧭 Reihenfolge der technischen Pakete

- **P0** · Revisions- und Consumer-Gates
- **B3** · Presentation/Targets
- **B4** · GPU Resources
- **B5** · Recording/Execution
- **B6** · Koordination
- **C** · Physics/KCC und Import-Parität

Aus der aktiven Recovery-Roadmap, ergänzt um konkrete Arbeitsvorschläge. Keine festen Termine.

---

<a name="kapitel-3"></a>

## 🔗 P0 · Integration & Contracts

- **P0 Integration:** Main-Erreichbarkeit, beide Pins, native/grafische Consumer-Gates.

↳ [ENG · P0 · Engine Issue #6 in Contracts schneiden](../tasks/BASE.md#eng-02760448)
[Issue #6](https://github.com/YoungJibbit95/Novacore-Engine/issues/6): Sandbox-Physik, KCC-Movement und Renderer-Produktivität. Abgleich gegen gemergte #99/#109/#121/#124, vorhandene Telemetrie; Restscope mit Tests und Owner trennen.

---

<a name="kapitel-4"></a>

## 🎨 Renderer · B3 bis B6

### B3 · Presentation & Targets

- **B3 Presentation & Targets:** Swapchain, Depth, Views, Framebuffers, Per-image-Semaphore-Lifetime, Resize/Recreation; explizite Offscreen-Grenze.

↳ [ENG · P1 · B3 Presentation / Targets: Resize-Lifetime-Gate](../tasks/BASE.md#eng-b7f1b167)
Swapchain, Depth/Views/Framebuffers und Per-image-Semaphore-Lifetime; erst vorhandene Resize/Recreate-Stresspfade charakterisieren, dann begrenzten Slice mit stabilem Renderer API.

Renderer-Audit: Per-image Present Semaphore, Frame-Fence, Depth/Offscreen Targets, Resize, Minimize und Device Loss prüfen; kein neuer globaler Wait im Gameplay.

### B4 · GPU Resources

- **B4 GPU Resources:** Mesh/Texture Sharing, Staging/Residency, Descriptors, begrenzte Async-Uploads, Deferred Destruction; Bytes/Allocations/Stalls messen.

↳ [ENG · P1 · B4 GPU-Ressourcen & Residency messen](../tasks/BASE.md#eng-3b345e40)
Staging, Sharing, Upload-Budget, Descriptor-/Lifetime und Deferred Destruction anhand vorhandener Telemetrie messen. #113 optionalen VMA-Pfad berücksichtigen; eine belegte Lücke isolieren.

Renderer-Audit: 32 Mesh-Requests pro Frame, Transfer-Fence-Waits und QueueWaitIdle pro Texture als Quellcode-Befunde messen; VMA ist optionales Staging, nicht globale Residency. Staging/CPU-Kopien/Allokationszählung und VRAM pro Ressourcentyp erfassen; B4 bleibt Messung, Implementierung liegt in RND-01/02.

### B5/B6 · Recording & Koordination

- **B5 Recording & Execution:** Sky/World/Mesh/Shadow/UI/Debug/Compute/Post-Pässe mit expliziten Inputs/Outputs/Transitions.

- **B6 Coordination:** Backend auf Lifecycle/Frame-Orchestrierung konzentrieren, Renderer-API stabil halten. Kein umfassender Rendergraph oder Rewrite.

↳ [ENG · P2 · B5/B6 Pass- und Frame-Orchestrierung schneiden](../tasks/BASE.md#eng-0b67fe15)
Nach B3/B4 einzelne Pässe mit expliziten Daten/Transitions und stabilem API-Vertrag planen. Keine Wholesale-Rendergraph-Umstellung.

Renderer-Audit: VulkanBackend.cpp (ca. 1292 physische Zeilen im Audit) nach FrameScheduler, Material Prep, Capture, Command Recording und Present-Verantwortung schneiden. Kleiner Pass Scheduler mit expliziten Reads/Writes und Barriers; Render Graph erst bei konkretem Multi-Pass-Bedarf.

---

<a name="kapitel-5"></a>

## 🎨 Renderer-Roadmap · RND-00 bis RND-08

**Erweiterung der bestehenden B3–B6-Arbeit, kein Ersatz der Recovery-Roadmap.** Alle neuen nativen Tasks sind offen. Keine Termine, keine Zuweisung an konkrete Agents und kein Merge-/Feature-Status erfunden. Bei großen Research-Paketen zuerst Spike und Owner-Entscheidung, dann getrennte Implementierungs-PRs.

- **RND-00** · 📊 Baseline & Diagnostics · Exakte Pins, Nysa Tag/Nacht, GPU/CPU, Allocations, kalter Cache, reproducible routes; bestehende Baseline und QA-Tasks nutzen.
- **RND-01** · ⚙️ Modern Vulkan Foundation · B3/B4 zuerst charakterisieren; Features, Memory und Lifetime als kleine Slices.
- **RND-02** · 📦 Streaming Foundation · I/O, Cooking, Mip-Residency und Transfers entkoppeln; kein normaler Upload-Wait.
- **RND-03** · 📐 GPU Scene & Geometry · Statische Daten persistent, MDI/Hi-Z, LOD nach Fehler; CPU-Fallback und Sichtbarkeit.
- **RND-04** · 🎨 Material & Lighting · HDR/PBR, lokale Lichter, Schatten und GI mit vorhandenen Forward-Pässen.
- **RND-05** · 🖥️ Image Quality · Motion/History zuerst; AO, SSR, AA, Resolution und Pacing.
- **RND-06** · 🌍 World Graphics · Atmosphere, Terrain, Vegetation, Water, Oberflächen, Partikel und Characters.
- **RND-07** · 💎 Advanced Graphics · Optionale RT/Meshlet-Piloten; nur nach Messung und Freigabe.
- **RND-08** · 🏁 Production Optimization · Hardware-Matrix, Fairness, Game-/Studio-Consumer, Performance-Gates.

- **Neue RND-Pakete abgeschlossen (0/26)** · 0 %

*Momentaufnahme neuer Tasks, nicht der technische Renderer-Gesamtfortschritt. Bestehende Merge-Nachweise bleiben unberührt.*

### 📊 Baseline & Diagnostics · RND-00

Exakte Pins, Nysa Tag/Nacht, GPU/CPU, Allocations, kalter Cache, reproducible routes; bestehende Baseline und QA-Tasks nutzen.

↳ [ENG · P0 · Nysa Benchmark-Baseline erfassen](../tasks/BASE.md#eng-e0ef80a2)
Bestehender kanonischer Baseline-Task; zusätzlich P99, cold/warm Streaming und Hardware/Driver/Pin erfassen.

↳ [ENG · P1 · LOD und Culling visuell/performancebezogen abnehmen](../tasks/BASE.md#eng-be0c88b2)
Bestehende Culling/LOD-Abnahme als GPU-Scene-Vergleich verwenden.

↳ [ENG · P1 · PBR-/Licht-/Schatten-Vergleich erstellen](../tasks/BASE.md#eng-b8045f6e)
Bestehender Material-/Lichtvergleich als HDR/PBR-Ausgangspunkt.

---

### ⚙️ Modern Vulkan Foundation · RND-01

B3/B4 zuerst charakterisieren; Features, Memory und Lifetime als kleine Slices.

↳ [ENG · P1 · B3 Presentation / Targets: Resize-Lifetime-Gate](../tasks/BASE.md#eng-b7f1b167)
Vorhandenes Resize-/Lifetime-Gate nutzen.

↳ [ENG · P1 · B4 GPU-Ressourcen & Residency messen](../tasks/BASE.md#eng-3b345e40)
Vorhandenes B4-Messpaket: tatsächliche Staging-/Allocation-/Residency-Kosten vor Umbau.

↳ [ENG · P2 · B5/B6 Pass- und Frame-Orchestrierung schneiden](../tasks/BASE.md#eng-0b67fe15)
Vorhandenes B5/B6-Pass-/Frame-Paket, kein Wholesale Render Graph.

**Device & Queues** · **P0/P1**

↳ [ENG · P0 · RND-01 · Device-Feature- und Queue-Negotiation modernisieren](../tasks/RND.md#eng-cdd8133d)
VulkanDeviceCapabilities und VulkanDeviceContext erweitern: supported/enabled/active unterscheiden; 1.2-Basis erhalten, 1.3 bzw. Extensions für synchronization2, Timeline Semaphores und später Descriptor Indexing/Indirect Count. Queue-Familien und Limits auswerten, optionale Features nie als aktiv vortäuschen.

- [ ] Feature-Matrix und Geräteprofile speichern
- [ ] Fehlende Extensions mit Raster-Fallback testen
- [ ] Graphics/Present und optional Transfer/Compute sauber auswählen
- [ ] Headless und native Validation ohne Regression

**Memory & Lifetime** · **P0/P1**

↳ [ENG · P0 · RND-01 · GPU-Allokation, Speicherbudget und Retirement vereinheitlichen](../tasks/RND.md#eng-7a184f4b)
B4-Messwerte als Ausgangspunkt. VMA schrittweise von optionalem Mesh-Staging auf Buffer und Images ausweiten; persistente Geometry Pools, Dynamic Rings, Transient-/Readback-Pools, Heap-Budget und Allocation-Tags. Ressourcen erst nach dem letzten GPU-Verbrauch retire. Keine VMA-Pflicht für Headless.

- [ ] Allocation- und Peak-Bytes pro Heap/Typ erfassen
- [ ] OOM und kontrollierte Degradation testen
- [ ] Retirement anhand Completion-Wert absichern
- [ ] Resize, Device Loss und Recreate testen

---

### 📦 Streaming Foundation · RND-02

I/O, Cooking, Mip-Residency und Transfers entkoppeln; kein normaler Upload-Wait.

**Async GPU Upload** · **P0/P1**

↳ [ENG · P0 · RND-02 · Mesh- und Textur-Uploads asynchron batchen](../tasks/RND.md#eng-484037e2)
VulkanBufferUploader/VulkanTransferCommands und VulkanMaterialTextures: per-Copy Fence-Wait und per-Image QueueWaitIdle aus regulärem Gameplay entfernen. Persistent gemappter Ring mit Alignment/Flush; begrenzte Batches; Timeline-Tickets und Completion-Publish; Queue Ownership Transfer bei abweichenden Familien, Graphics-Queue-Fallback. Staging und alte Assets bis Completion behalten.

- [ ] Keine synchronen normalen Upload-Waits im Match
- [ ] Byte-/Zeit-/Job-Limits und Backpressure
- [ ] Fehler/Cancel/Device Loss ohne Use-after-free
- [ ] Alte LODs bis Completion zeichnen
- [ ] Cold- und Warm-Streaming-Trace vergleichen

**Cooking & KTX2** · **P0/P1**

↳ [ENG · P0 · RND-02 · Runtime-Chunks und komprimierte Texturen pilotieren](../tasks/RND.md#eng-9c01f91b)
Bestehende Offline-Werkzeuge meshoptimizer/KTX/FBX nutzen. glTF/GLB als Austauschformat erhalten; versionierten Chunk-Index mit Hashes, Abhängigkeiten, Bounds, Mips, LODs und separaten Collision-/Animation-Referenzen prototypisieren. KTX2 native BC-Formate oder transkodierte Basis-Daten; PNG/JPEG als Import-/Fallback. Kein proprietärer Container ohne I/O-Nachweis.

- [ ] Reproduzierbarer Cooker und invalid/versioned input test
- [ ] BC7 sRGB/BC5 linear/BC4/BC6H nach Capability
- [ ] Keine volle RGBA-Dekodierung im Render-Thread
- [ ] Chunk-Reads und Vergleich mit GLB messen

**Streaming Scheduler** · **P0/P1**

↳ [ENG · P0 · RND-02 · Asset-Streamer mit I/O, Decode und Residency verbinden](../tasks/RND.md#eng-94def849)
AssetStreamer (Request-Coalescing) zu bounded Pipeline weiterführen: Requested → Reading → Decoded → UploadPending → Resident → Retiring/Evicted. Priority Queue mit Aging, Cancel/Generation, Dependencies, Worker-Pools und getrennten CPU-/GPU-Budgets. Vorladezonen, Sichtachsen, Geschwindigkeit und schnelle Blickwechsel einbeziehen; Pflichtassets für Match pinnen.

- [ ] Keine unbounded Queues oder CPU-Kopien
- [ ] Duplicate requests und Dependency-Cycles prüfen
- [ ] Read/Decode/Upload Bytes und Latenz messen
- [ ] Stress mit schnellem Traversal und kaltem Cache
- [ ] Fallback für fehlende Chunks sichtbar

**Mip Residency** · **P0/P1**

↳ [ENG · P0 · RND-02 · Mip- und Geometry-Residency unter VRAM-Druck steuern](../tasks/RND.md#eng-c963a833)
Projected Texture Density, Sichtbarkeit, ETA, Priorität und Budget steuern Detailstufen. Physisch kleinere Images bzw. gesplittete Ressourcen als erster Pfad; bloßes Nichtladen von Mips spart bei voller Allocation keinen VRAM. Descriptor-Swap nach Completion; Hysterese, Eviction und pinbare Gegner/Viewmodel/Gameplay-Silhouetten. Sparse/Virtual Texture erst als Research.

- [ ] Resident/Requested Mip und VRAM messen
- [ ] Eviction, Re-Request und schnelle Drehung testen
- [ ] Keine gameplayrelevanten fehlenden Objekte
- [ ] Quality degradiert kontrolliert statt OOM

---

### 📐 GPU Scene & Geometry · RND-03

Statische Daten persistent, MDI/Hi-Z, LOD nach Fehler; CPU-Fallback und Sichtbarkeit.

**Persistent GPU Scene** · **P0/P1**

↳ [ENG · P1 · RND-03 · Persistente Render Scene und GPU Instance Storage einführen](../tasks/RND.md#eng-c4827120)
RenderFrameInfo als kompatiblen Adapter behalten; statische Instanzen registrieren, Dirty Updates und generation-safe Handles, contiguous GPU-Arrays für Transform/PreviousTransform/Bounds/Mesh/Material/Flags. ECS read-only extraction; Render- und Gameplay-Zustand getrennt. Gemeinsame Geometry Buffers statt je Objekt.

- [ ] Keine Engine-Abhängigkeit auf Nemisis
- [ ] Stable IDs und dynamische Update/Removal-Tests
- [ ] Statische Szene ohne volle Neuallokation
- [ ] CPU Build/Recording und Speichervergleich

**GPU-driven Draws** · **P0/P1**

↳ [ENG · P1 · RND-03 · GPU Frustum Culling und Multi-Draw Indirect umsetzen](../tasks/RND.md#eng-68c327bc)
MeshPass CPU-Loop und vkCmdDrawIndexed zunächst als Vergleich/Fallback behalten. Compute erzeugt sichtbare Instance IDs, LOD-Bins und Indirect Commands; gemeinsame Vertex/Index-Pools, Pipeline/Material-Bins, descriptor indexing mit geprüften Limits oder gebatchtem Fallback. Count-/Overflow-Handling und Compute→Indirect/Shader-Barriers.

- [ ] CPU- und GPU-Sichtlisten vergleichen
- [ ] Draw Count/CPU Recording bei 1k/10k Instanzen messen
- [ ] Bounds und negative Skalierung prüfen
- [ ] Kein Draw-/Command-Overflow

**Hi-Z & LOD** · **Geplant**

↳ [ENG · P1 · RND-03 · Hi-Z Occlusion und fehlerbasierte LODs erweitern](../tasks/RND.md#eng-60779bce)
Depth Pyramid mit zur Depth-Konvention passender konservativer Reduktion; Previous-Frame-History bei Cut/Teleport/FOV/Resize invalidieren, neu sichtbare Objekte konservativ zeichnen oder zweiten Pass nutzen. Offline Simplification mit Weltfehler; projizierter Fehler, Hysterese, separate Shadow-/Skinning-LOD, HLOD/Instancing für statische Sektoren.

- [ ] Nahe/Ferne Detailwechsel und Silhouetten vergleichen
- [ ] Schnelle 180°-Drehung ohne falsches Occlusion-Culling
- [ ] Draws und Dreiecke pro Pass erfassen
- [ ] Keine unfaire Sichtbarkeit durch LOD

---

### 🎨 Material & Lighting · RND-04

HDR/PBR, lokale Lichter, Schatten und GI mit vorhandenen Forward-Pässen.

**HDR & PBR** · **P0/P1**

↳ [ENG · P1 · RND-04 · Lineares HDR und gemeinsame PBR-Materialverträge schaffen](../tasks/RND.md#eng-751ff853)
Bestehende GGX/Smith/Schlick- und Sky-Specular-Implementierung erhalten. Scene Color HDR (z. B. RGBA16F), linearer Lichttransport, sRGB nur an Ein-/Ausgabe, Exposure, Tonemapping vor HUD. Material Templates/Instances, GPU Material Table, Reflection/Normal/AO/Emissive/Alpha/UV-Transform. Shader-Includes, begrenzte Permutationen, Reflection/Layout und Pipeline-Cache/Warmup.

- [ ] Material-Lab mit Metall/Roughness und Farbparität
- [ ] HDR Highlight ohne Clipping
- [ ] Shader-Layout und Compile-Tests
- [ ] MASK in Depth/Shadow/Color identisch
- [ ] Pipeline Cache miss und Warmup messen

**Clustered Forward+** · **P0/P1**

↳ [ENG · P1 · RND-04 · Clustered Forward+ und lokale Lichtquellen entwickeln](../tasks/RND.md#eng-6e6d0d64)
Forward-Renderer inkrementell behalten, Depth-/Normal-/Motion-Auxiliary-Targets nur nach Bedarf. View-Frustum-Cluster (z. B. 16×16, logarithmische Z-Slices als Versuch), Light Lists für Point/Spot und Directional; Overflow begrenzen, physikalische Attenuation und Exposure. Pass Scheduler mit expliziten Inputs/Outputs/Barriers, kein Wholesale Graph.

- [ ] Night Facility mit vielen Lights
- [ ] Cluster Overflow deterministisch behandeln
- [ ] Lichtreferenz und GPU-Pass-Time vergleichen
- [ ] Transparenter Forward-Pfad bleibt kompatibel

**Shadow Architecture** · **Geplant**

↳ [ENG · P1 · RND-04 · Cascaded und lokale Shadows mit Budget ausbauen](../tasks/RND.md#eng-5c01aace)
Bestehende DirectionalShadowMap und PCF nutzen. 2–4 Cascades, Texel Snapping, Cascade Blend, Receiver Bias, Light-Frustum-Culling und Shadow LOD. Shadow Atlas für lokale Spot/Point-Lichter, statische Caster cachen, dynamische Updates priorisieren. Screen-space Contact Shadows als Ergänzung zur bestehenden Approximation.

- [ ] Caster außerhalb Kamera und animierte Gegner korrekt
- [ ] Kein Acne/Peter Panning/Flicker bei Movement
- [ ] Shadow Atlas/Updates begrenzt
- [ ] Near/Far GPU-Zeit und Referenzbilder

**GI & Reflection Probes** · **Geplant**

↳ [ENG · P1 · RND-04 · Baked GI, diffuse Probes und lokale Reflections integrieren](../tasks/RND.md#eng-b302726c)
Statische Lightmaps/Irradiance für mittelgroße Maps und bewegliche Objekte über SH-Probes. Lokale Cubemaps mit Box Projection, Blend und Occlusion; globales Sky-IBL bleibt Fallback. Baked Asset-/Studio-Pipeline, korrekte diffuse/specular Energiebilanz, optional Screen-space GI/DDGI erst später.

- [ ] Licht durch Fenster und Farb-Bounce Referenz
- [ ] Probe-Wechsel ohne Sprung
- [ ] Dynamische Operator mit plausibler Umgebung
- [ ] GPU/VRAM und Bake-Cache nachweisen

---

### 🖥️ Image Quality · RND-05

Motion/History zuerst; AO, SSR, AA, Resolution und Pacing.

**Temporal & AA** · **P0/P1**

↳ [ENG · P1 · RND-05 · Motion Vectors, AA und Upscaling-Vertrag implementieren](../tasks/RND.md#eng-93094eac)
Depth/Normal/Motion/Reactive Mask sowie Current/Previous ViewProjection, ObjectTransforms, Skinning-Pose und Wind-Deformation. SMAA als günstiger Pfad, danach TAA/TAAU mit History Rejection, Jitter und Disocclusion; Upscaler-Adapter erst bei validierten Eingaben. Frame Generation zählt nicht zum Competitive-FPS-Ziel.

- [ ] Schnelle Drehung, dünne Geometrie, Gegner, Viewmodel ohne starke Ghosting-Artefakte
- [ ] History reset bei Teleport/Resize
- [ ] HUD native und stabil
- [ ] GPU-Budget und Lesbarkeit je AA-Pfad

**GTAO & SSR** · **Geplant**

↳ [ENG · P1 · RND-05 · GTAO und SSR mit stabilen Fallbacks einbauen](../tasks/RND.md#eng-00e5893a)
Depth Pyramid und Normal/Roughness/Scene Color für GTAO (zunächst halbaufgelöst) und hierarchisches SSR. AO beeinflusst indirektes Licht; SSR Hit Confidence und Probe-Fallback außerhalb des Bilds; Temporal Filter, Roughness und Ray-Distanz budgetieren.

- [ ] Kontaktbereiche ohne übermäßige Abdunklung
- [ ] SSR fehlende Treffer nie schwarz
- [ ] Disocclusion/Noise im Bewegungsreplay
- [ ] Abschaltbarer Raster-Fallback und GPU-Timings

**Pacing & Post** · **Geplant**

↳ [ENG · P1 · RND-05 · Frame Pacing, Dynamic Resolution und Postprocessing härten](../tasks/RND.md#eng-055604f3)
Present Modes, VRR-fähiger Pfad soweit unterstützt, begrenzte Frames in Flight und Queue-Depth-Diagnostik; GPU-Timing-Regler mit Hysterese für Dynamic Resolution. HDR-Tonemap, Bloom, Exposure/Color Grading; Blur/DoF/Grain optional, HUD und Crosshair native Auflösung. Camera sampling und Simulation getrennt halten.

- [ ] P95/P99 und Input-to-present messen
- [ ] Kein Auflösungs-Pumpen
- [ ] Resize und Present-Mode-Wechsel prüfen
- [ ] 165 echte FPS ohne Frame Generation als Ziel

---

### 🌍 World Graphics · RND-06

Atmosphere, Terrain, Vegetation, Water, Oberflächen, Partikel und Characters.

**Atmosphere & Weather** · **Geplant**

↳ [ENG · P1 · RND-06 · Physikalische Atmosphäre, Sonne und Wetter-Datenmodell entwickeln](../tasks/RND.md#eng-c574e3a4)
RenderSky vom Gradient-Pfad um LUTs für Transmittance, Multiple Scattering, Sky View und Aerial Perspective ergänzen. Rayleigh/Mie/Ozon, Sonnenazimut/-elevation/-radius (erdähnlich ca. 0,27°), Strahlung und Lichtfarbe aus einer Quelle. Height Fog als Basis; froxel-basierter Volumetric Fog, Cloud Layer/Shadows, zentrale Wind/Wetness/Precipitation-Daten.

- [ ] Sonnenrichtung in Sky/Licht/Schatten konsistent
- [ ] Tag/Nacht und Sunset Referenz
- [ ] Fog-Sichtbehinderung in allen Presets gleichwertig
- [ ] LUT Updates und Volumetric Pass budgetiert

**Terrain & Vegetation** · **Geplant**

↳ [ENG · P1 · RND-06 · Terrain Tiles und GPU-Vegetation skalierbar integrieren](../tasks/RND.md#eng-3ad90626)
Quadtree Tiles/Heightfield/Material Blends, LOD-Seams und getrennte Collider. Gras nahe mit echten instanzierten Halmen, fern Cards/Terrain-Approximation; deterministische Density/Seed-Maps, Compute Culling, Wind Field, lokale Interaction Fields. Bäume mit Stamm/Ästen/Alpha-Masked Leaf Cards/Impostors, Two-sided Transmission, Shadow LOD.

- [ ] Natural Environment mit Overdraw/Instanzen/GPU-Zeit
- [ ] Keine LOD-Löcher oder Terrain-Collision-Abweichung
- [ ] Wind-Motion-Vectors und Shadow Masking prüfen
- [ ] Sichtblockierende Vegetation bleibt in Low erhalten

**Water & Surfaces** · **Geplant**

↳ [ENG · P1 · RND-06 · Wasser, nasse Oberflächen, Schnee und Eis als Materialsystem ausbauen](../tasks/RND.md#eng-425bb45b)
Kleine Wasserflächen mit Gerstner/Normal Layers, Fresnel, Beer-Lambert, Refraction, Foam und Probes/SSR. Pfützen über Wetness Masks und ggf. eigene Flächen. Snow Layer über Slope/Height/Occlusion, Schnee-/Schlamm-Footprints über bounded Surface Height Fields/Decals; Eis mit Thickness/Transmission. Surface-Type verbindet visuelle Materialdaten und getrennte Physics-Reibung.

- [ ] Water/Snow Lab mit plausiblen Reflections und Absorption
- [ ] Footprints Dirty Regions, Limits und Ablauf
- [ ] Gleiches Surface-Type Asset in Game/Editor
- [ ] Keine GPU-Verformung als autoritative Kollision

**GPU VFX & Decals** · **Geplant**

↳ [ENG · P1 · RND-06 · GPU Particles, Decals und Transparenzpfade entwickeln](../tasks/RND.md#eng-3397328e)
Allgemeine Emitter/Pools, Compute Simulation, Lifetime/Sorting, Ribbons, Soft Particles und begrenzte Decals. Fire Flipbooks/Emission/Heat Distortion, Rauch, Staub, Regen, Schnee, Impacts; Alpha MASK vs BLEND, optional Weighted OIT. Gameplay-Sichtblocker als vertraglich konsistente Darstellung, keine kosmetische Simulation als Autorität.

- [ ] Pool Overflow und Lebensdauer kontrollieren
- [ ] Transparenz/Overdraw und Reactive Mask messen
- [ ] Rauch-Preset-Fairness prüfen
- [ ] Events über generische API aus Nemisis

**Character & Viewmodel** · **Geplant**

↳ [ENG · P1 · RND-06 · First-/Third-Person Rendering und Skinning-Presentation optimieren](../tasks/RND.md#eng-f7ba1998)
Isolierte Viewmodel-Projektion, hohe Texturpriorität, eigene FOV/LOD, kontrollierte Depth-Komposition. Vorhandenes GPU-Skinning und Shared Geometry mit per-instance Pose Palette, Wiederverwendung des Skinning-Outputs, vorherigen Posen, Character-/Shadow-LOD weiterentwickeln. Animation State bleibt getrennt.

- [ ] 12 animierte Charaktere plus Viewmodel testen
- [ ] Keine doppelte Skinning-Arbeit pro Pass
- [ ] Hand/Waffen-Sockets und HUD-Lesbarkeit prüfen
- [ ] VRAM und Skinned Vertices erfassen

---

### 💎 Advanced Graphics · RND-07

Optionale RT/Meshlet-Piloten; nur nach Messung und Freigabe.

**Hybrid Raytracing Pilot** · **Geplant**

↳ [ENG · P2 · RND-07 · Optionale BLAS/TLAS und Ray Query als abgegrenzten Pilot prüfen](../tasks/RND.md#eng-fdf5e3ac)
Erst nach Foundation/GPU Scene. Feature-Negotiation für acceleration_structure/ray_query/BDA samt Dependencies; Geometry Usage/Addresses, BLAS Cache, Scratch Pool, TLAS pro relevanter Scene, Timeline-Lifetime. Statische BLAS teilen/kompaktieren, dynamische Geometrie budgetiert aktualisieren. Debug-Ray-Query, dann kurze Contact Shadows und hybride Reflections mit Denoising, Probe-Fallback. Kein RT für Hit Registration.

- [ ] Raster-Pfad auf Nicht-RT-Gerät unverändert
- [ ] BLAS/TLAS Lifetime und Update validieren
- [ ] Memory und Build-/Trace-Kosten messen
- [ ] Reflections zeitlich stabil
- [ ] Separate Entscheidung für RT GI/Path Tracing

**Meshlet Research** · **Geplant**

↳ [ENG · P2 · RND-07 · Meshlets und Virtual Geometry als Research-Pilot evaluieren](../tasks/RND.md#eng-c0ff4c07)
Offline Meshoptimizer Cluster mit Bounds/Normal Cone und Error-Metrik; indexed/compute-compatible Pfad zuerst, Mesh Shader optional. Danach hierarchische Cluster-LODs, Page Directory, Streaming und crack-free Grenzen. Erst bei bewiesenem Vorteil auf Nysa/Geometry Stress einen Virtual-Geometry-Pfad vorschlagen; kein Nanite-Klon als Pflicht.

- [ ] Vergleich gegen bestehende Indexed/MDI-Pipeline
- [ ] Cluster- und Page-Overhead messen
- [ ] Keine Löcher/Cracks und fallbackfähige LODs
- [ ] Owner-Entscheidung vor größerem Ausbau

---

### 🏁 Production Optimization · RND-08

Hardware-Matrix, Fairness, Game-/Studio-Consumer, Performance-Gates.

**Production GPU QA** · **P0/P1**

↳ [ENG · P1 · RND-08 · Renderer-Produktionsgates und Hardware-Matrix abnehmen](../tasks/RND.md#eng-a0b24358)
Alle zugelassenen Quality Tiers im repräsentativen Match, kaltem/warmem Streaming und Langzeitstress. Frame Time median/P95/P99/1% low, CPU/GPU, VRAM, Draws, Transfers, Queueing; adaptive Qualität ohne unfairen Vorteil. RTX 3060/RX6600- und RTX4070/RX7800XT-Klassen als Planungsreferenz, tatsächliche Geräte erst festlegen. Kein 165-FPS-Versprechen ohne Daten.

- [ ] Benchmark-Matrix und Logs mit exakten SHAs/Pins
- [ ] 165-FPS-P99-Ziel auf vereinbartem Profil bewerten
- [ ] Keine Validation-Errors, Leaks oder wiederholte Stutters
- [ ] Fallback-/Fairness- und Owner-Gate dokumentieren

**Game Consumer Bridge** · **P0/P1**

↳ [NEM · P1 · RND-08 · Nemisis-Render-Consumer schrittweise auf Engine-Verträge umstellen](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/RND.md#nem-c7c82d17)
GameApp.cpp und DevRangeRenderScene.cpp entflechten: World/Character/FirstPerson Presentation, Camera, Effects, SettingsBridge. RenderTuning und AssetBindings an stabile Engine-Handles/Scene-Updates anbinden. Gameplay/Map/Visual Style bleibt Game; keine Vulkan-Duplikate. Test am exakten Kandidaten, Produktionspin nur separat freigeben.

- [ ] Engine und Game mit exakt gepaarten SHAs builden
- [ ] Nysa/Nysa-3 Roundtrip und Match-Rendering
- [ ] Keine Änderung autoritativer Simulation
- [ ] Gleiche Silhouetten/Rauch/Sichtbarkeit zwischen Presets
- [ ] Vorher/Nachher Frame-Time erfassen

**Studio Render Tools** · **Geplant**

↳ [STU · P2 · RND-08 · Renderer-Diagnostik und Authoring in bestehende Studio-Views integrieren](../../studio/tasks/RND.md#stu-e064ae8e)
Keine neuen Workspace-Tabs ohne Entscheidung. In vorhandenen World/Materials/Content/Diagnostics-Views echte Engine Settings, GPU Pass Times, VRAM, Upload/Residency, LOD/Overdraw und Supported/Enabled/Active anzeigen. Lighting/Environment/Water/Vegetation/Material-Instanzen über Engine Assets; Shader Graph erst nach Materialverträgen.

- [ ] Kein Mockwert als GPU-Metrik
- [ ] Studio/Game nutzen dieselben Material-/Settings-Verträge
- [ ] Save/Open/Play Map am exakten Pin
- [ ] HiDPI und native Preview/Fallback prüfen

---

<a name="kapitel-6"></a>

## 👥 Arbeitsteilung & Integration

- **GPU Foundation** · Device, Memory, Queues, Synchronization; besitzt Resource/Lifetime-Verträge
- **Asset Technology** · Cooker, Chunk IO, Compression, Mip Residency; gemeinsame Asset IDs
- **Geometry Technology** · GPU Scene, Visibility, LOD, Instancing
- **Lighting Technology** · PBR/HDR, Clustered Lights, Shadows, GI/Probes
- **Advanced Graphics** · Screen-space/RT/Meshlets nach Foundation-Gates
- **Environment & VFX** · Atmosphere, Terrain, Vegetation, Water, Particles, Decals
- **Image Quality** · Motion/AA/Upscaling/Post/Pacing
- **Studio & Game Integration** · Native Authoring/Consumer, keine duplizierten Engine-Mechanismen
- **Performance & QA** · Reproduzierbare Benchmarks, separate Hardware- und Owner-Abnahme

Ein Architecture Lead koordiniert Layouts, Asset Handles, Shader/Descriptor Contracts und Pass-Abhängigkeiten; die genannten Rollen sind Vorschläge, keine tatsächlichen Agent-Zuweisungen. Ein Merge ersetzt keine visuelle Abnahme. Exakte Pin-/SDK-/Headless- und native GPU-Gates bleiben obligatorisch.

---

<a name="kapitel-7"></a>

## 🧱 Physics, Import & Runtime

- **C Physics:** Geometrie, Queries, Contact/KCC, Jolt-Lifetime und feste Simulationsticks; Sandbox als eigenständige Referenz.

### 📦 Nächste Importgrenze

- **Import:** Nach #118/#123 Scene-Node-Hierarchie und Matrixauswertung als nächste Extraktionsgrenze, glTF-Parität erhalten.

↳ [ENG · P1 · Scene-Node-/Matrix-Extraktion planen und testen](../tasks/BASE.md#eng-4947baab)
Nächster dokumentierter Import-Boundary nach #118/#123. Repräsentative GLTF_TRACE-Parität, Transformketten, Diagnose und Datenlayout einfrieren; kleinster Slice mit stabiler API. SDK und Consumer erneut prüfen.

### 🌐 Runtime und Hygiene

- **Runtime/Netcode:** stabile Handles, deterministische Simulation, Snapshot/Prediction nur für konkreten Spielbedarf ausbauen.

- **Hygiene:** obsolete Pfade nur mit Ersatznachweis entfernen; API, Installation und Consumer erneut prüfen.

Owner-Ideen (LOD/Culling, Rendering) werden separat freigegeben und in kleine messbare Slices zerlegt.

---

<a name="kapitel-8"></a>

## 📦 Asset Roadmap · AST-00 bis AST-10

**Bereich 02/14 · 05.12.2026** · **Geplant** **Keine neue Implementierung**

> **Gemeinsame Roadmap, keine zweite Streaming-Pipeline**
>
> AST spezifiziert Source/Canonical/Cooked-Daten, Registry, I/O/Decode, Load Plans und CPU-Lifetime. RND-01/02 besitzt GPU-Allokation, Transfer und Residency-Ausführung. RND-03/04 besitzt GPU Scene und Material Rendering. Bereits angelegte native RND-Tasks werden unten erneut verknüpft, nicht dupliziert. Neue AST-Tasks sind offen und ohne erfundene Deadline. Native Dependencies sind ausführbare Voraussetzungen; Research/optionale Features erst nach Scope-Review.

- **AST-00** · 📊 Baseline & Asset Audit · CPU-Import-, Cooker- und Speicherbasis mit gemeinsamer Nysa-GPU-Baseline.
- **AST-01** · 🛡️ Importer Correctness · Korrektheit, Sicherheit und standardkonformer Import vor Ausbau.
- **AST-02** · 🧱 Canonical Asset Data · Formatunabhängige Daten und geteilte Geometry.
- **AST-03** · 🗃️ Registry & Dependencies · Stabile IDs, atomare Mounts, typisierte Dependencies und Rechte.
- **AST-04** · 🛠️ Cooking & Derived Cache · Wiederverwendbare Rezepte, reproduzierbare Outputs, lokale DDC.
- **AST-05** · 📐 Optimized Runtime Formats · Optimierte Geometrie/Texture/Material/Animation/Collision; gemeinsamer RND-02 Runtime-Pilot.
- **AST-06** · 📦 VFS & Package System · Selektive Range Reads, Versionierung, Dependency-Closure, Client/Server.
- **AST-07** · 🔄 Runtime Asset Manager · Handles, Leases, Revisionen; bestehender RND-Scheduler und GPU Upload.
- **AST-08** · 🏃 Residency & Streaming · Gemeinsame RND-02-Residency-Policy und Prediction, kein Duplikat.
- **AST-09** · 🗺️ World & Studio Integration · Prefab/Cells, Game-Adapter, native Studio-Workflows.
- **AST-10** · 🏁 Production Acceptance · Clean Checkout, Package-/Consumer-/Performance-Stress und gemeinsame RND-Hardware-Gates.

- **Neue AST-Arbeitspakete** · 27
- **AST-Phasen** · 11
- **Neue AST-Abnahme-Tasks abgeschlossen** · 0 von 27
- **Vorhandene RND-Aufgaben** · Wiederverwendet

- **Neue AST-Arbeitspakete · Abschluss nach belegter Abnahme (0/27)** · 0 %

*Redaktionelle Momentaufnahme bei Erstellung. Kein Schätzwert für Gesamtfortschritt oder GitHub-Livesync.*

### 📊 Baseline & Asset Audit · AST-00

CPU-Import-, Cooker- und Speicherbasis mit gemeinsamer Nysa-GPU-Baseline.

↳ [ENG · P0 · AST-00 · CPU-Import-, Cooker- und Asset-Baseline erfassen](../tasks/AST.md#eng-a0cc50c6)
AST-00 · Bestehenden Nysa-Benchmark (RND-00) als GPU-/Frame-Baseline referenzieren. Zusätzlich Asset-Manifest, Source/Cooked-Größen, tatsächlich eindeutige Vertex-/Index-/Image-Daten, Import-/Decode-Dauer und Peak RAM für GLB, FBX, KTX und Character-Cooks am exakten Audit-/Consumer-Pin erfassen. Cold/Warm OS- und DDC-Cache getrennt; repräsentative Props, Character und dichte Map auswählen. Keine alten Nysa-Zahlen übernehmen.
Abnahme: Asset- und Cooker-Inventar mit Toolversionen und SHA ablegen; Fixierte Fixtures und Messskript mit reproduzierbarer Umgebung dokumentieren. Vollständige Subtasks im nativen Task.

↳ [ENG · P0 · Nysa Benchmark-Baseline erfassen](../tasks/BASE.md#eng-e0ef80a2)
Gemeinsame RND-00-Nysa-Baseline; AST ergänzt CPU-/Cook-Messung, kein neuer GPU-Benchmark.

### 🛡️ Importer Correctness · AST-01

Korrektheit, Sicherheit und standardkonformer Import vor Ausbau.

↳ [ENG · P1 · Scene-Node-/Matrix-Extraktion planen und testen](../tasks/BASE.md#eng-4947baab)
Vorhandenen Scene-Node-/Matrix-Extraktions-Task nutzen. Semantikfix und mechanische Extraktion trennen.

↳ [ENG · P0 · AST-01 · AST-P01 · Node-Normalen und Transformketten korrigieren](../tasks/AST.md#eng-b5676c68)
GltfDocument.cpp:617–624: applyNodeTransform verwendet transformVector für statisch gebackene Normalen. Inverse-Transpose der linearen Matrix, normalized normals, Singularitäts-/finite-Policy, Tangent-Handedness und Winding bei negativem Determinanten definieren. Mit bestehendem Scene-Node-/Matrix-Slice (#118/#123) abstimmen; keine globale Achsenkorrektur und keine Änderung der Skin-Bind-Transforms. Mechanischen Refactor von semantischem Fix trennen.
Abnahme: Asymmetrisches parent/child-TRS-Fixture mit nichtuniformem Scale erstellen; GLTF_TRACE, SDK und Material-/Consumer-Regression am exakten Kandidaten. Vollständige Subtasks im nativen Task.

↳ [ENG · P0 · AST-01 · AST-P02a · Checked Accessors und bounded File Reads](../tasks/AST.md#eng-e7594006)
GltfAccessors.cpp reserviert deklarierte Counts vor vollständiger Range-Prüfung; Offset/Stride/Count-Arithmetik absichern. GltfSource.cpp GLB Header/Chunk-Length, Alignment und Legacy-Verträge charakterisieren; io/FileSystem.cpp tellg/negative size/short read prüfen. Per-Asset und globales Decode-/Allocation-Budget, finite Werte, Node-Tiefe und Limits vor reserve/resize. Vorhandene Fehlerdiagnosen und gültige Fixtures erhalten.
Abnahme: Checked Add/Mul und vollständige Bytebereiche vor Allokation testen; Sanitizer/Fuzz-Corpus mit begrenzten CPU-/RAM-Settings ausführen. Vollständige Subtasks im nativen Task.

↳ [ENG · P0 · AST-01 · AST-P02b · Gemeinsame sichere Source- und URI-Auflösung](../tasks/AST.md#eng-8a0b275c)
GltfSource::loadBufferUri normalisiert lokale URI ohne gemeinsame Root-Prüfung; ProjectAssetPath.hpp besitzt bereits regularUnderRoot für vertrauenswürdige Projektquellen. Ein gemeinsamer erlaubter Root/Mount-Vertrag für glTF Buffer, Image und Offline-Importer. Nach Prozentdekodierung Traversal, absolute Pfade, Symlink-Escape und unzulässige Schemes abweisen. Data URI decode-size vorher begrenzen. Externe DCC-Imports isolieren und keine ungeprüften Scripts starten.
Abnahme: Gültige relative URI und Data URI weiterhin lesen; Fehler lässt bestehende gültige Asset-Revision erhalten. Vollständige Subtasks im nativen Task.

↳ [ENG · P0 · AST-01 · glTF Capability-Matrix und unterstützte Datenpfade definieren](../tasks/AST.md#eng-3d81b39d)
GltfAccessors/GltfDocument/AnimationBridge: required vs optional extensions explizit dispatchen; Unsupported-Required ablehnen, Fallback diagnostizieren. Tangents/Vertex Colors, Sparse Accessors, Primitive Modes, Scene Selection, Multiple Nodes und Material Texture Transforms in getrennten Slices. KHR_texture_transform mit RND-04; KHR_texture_basisu/mesh_quantization/EXT_meshopt_compression mit AST-05/RND-02. Lights/emissive/unlit/instancing danach; clearcoat/transmission/ior/volume/sheen/specular/Draco nur nach Consumer. CubicSpline linearer Fallback nicht als volle Unterstützung deklarieren.
Abnahme: Support-/Fallback-/Reject-Matrix pro Extension und Semantic veröffentlichen; CubicSpline-Quelltrajektorie und deklarierte Approximation charakterisieren. Vollständige Subtasks im nativen Task.

↳ [ENG · P1 · AST-01 · FBX-/Blender-Cooking-Profile schrittweise erweitern](../tasks/AST.md#eng-e00bd578)
tools/asset_cook/fbx_inspect.cpp, cook_fbx.py und test_fbx_cook.py beibehalten (ufbx 0.23.1 / Blender 5.1.0, Offline). Heute ein gebackener skinned Take, 1–4 Bone Influences, begrenzte Features. Profile Static, Skeletal, Animation-only, Scene, Collision, Collection. Pre/Post-Rotations, Pivots, geometric transforms, parent inheritance, Einheiten/Axis und Bone/Bind Pose erhalten; weitere Takes/externe Texturen/Morphs nur isoliert nach Fixture. .blend/OBJ/weiteres Format nur bei Bedarf, kein Runtime-FBX/Blender.
Abnahme: Centimetre-Fixture sowie asymmetric transforms/markers prüfen; Fehlgeschlagener Cook erhält den letzten gültigen Kandidaten. Vollständige Subtasks im nativen Task.

### 🧱 Canonical Asset Data · AST-02

Formatunabhängige Daten und geteilte Geometry.

↳ [ENG · P0 · AST-02 · Formatneutrale Mesh-, Scene- und Resource-Verträge schneiden](../tasks/AST.md#eng-c4143a49)
GltfMeshData aktuell Import- und Runtime-Source zugleich; eine kleine formatneutrale Canonical IR an konkretem GLB/FBX-Fixture extrahieren: MeshSourceData, typed streams, sections/bounds, SceneInstance, Texture/Material, Skeleton/Clip und CollisionRef. Source → Canonical → Cooked → Runtime explizit trennen, vorhandene GltfDocument/Renderer APIs und Novacore::Engine per Adapter erhalten. Kein permanentes doppeltes Datenmodell.
Abnahme: Stabile öffentliche Header und minimalen Adapter definieren; Neue Verantwortungsgrenzen in Asset CMake und Architektur-Doku aufnehmen. Vollständige Subtasks im nativen Task.

↳ [ENG · P0 · AST-02 · AST-P03 · Shared Geometry ohne Material-/Tiling-Kopien](../tasks/AST.md#eng-aff4cbc1)
GltfDocument.cpp:1302–1348 kopiert/bäckt Primitive je Node-Instanz; Mesh.cpp/GpuMeshStore sowie Nemisis AuthoredMeshes.cpp und Studio WorldMeshResources.cpp besitzen teilweise getrennte Variante-Keys. Statische Mesh-Identität von Node-Transform/Material-Identity lösen; shared immutable geometry mit kompatiblen Skin-/LOD-/Vertex-Layouts. Material-Overrides nicht erneut importieren. CPU-Slice zuerst; GPU Binding und GPU Scene über RND-03/04 gemeinsam integrieren.
Abnahme: GLB mit 100 identischen Mesh-Nodes und unterschiedlichen Transforms importieren; Editor-/Game-Adapter und Kollision/Surface-Parität belegen. Vollständige Subtasks im nativen Task.

### 🗃️ Registry & Dependencies · AST-03

Stabile IDs, atomare Mounts, typisierte Dependencies und Rechte.

↳ [ENG · P0 · AST-03 · GUID, Revision und atomare Registry-Mounts einführen](../tasks/AST.md#eng-73a3d481)
AssetTypes.hpp, AssetManifest.cpp, AssetRegistry.cpp, MeshCatalog. Bestehende string AssetIds als lesbare Aliase erhalten; GUID für Rename/Move, ContentHash für Datenidentität, CookKey für derivierte Outputs, Revision für Veröffentlichungen. Duplicate-Policy statt unkontrolliertem insert_or_assign, transaktionaler Mount, Indizes nach Type/Tag/Package, SizeEstimates getrennt nach source/compressed/decode peak/CPU/GPU. Kein heißer String-Lookup in Render-Loops.
Abnahme: Legacy-Manifest kompatibel einlesen; GUID/Alias-Migration testen; Public Registry API und Consumer-Mount-Fehler prüfen. Vollständige Subtasks im nativen Task.

↳ [ENG · P0 · AST-03 · AST-P04 · Typisierten Dependency Resolver und Load Plans entwickeln](../tasks/AST.md#eng-269226ed)
AssetRecord.dependencies ist vorhanden, aber Registry löst sie nicht vollständig auf. Hard/Soft/Optional/Build-only/Editor/Server/Client Edges, forward/reverse index, dependency closure und Build-DAG. Hard-/Build-Zyklen mit Pfad melden; zulässige Soft-Zyklen ohne rekursives Laden. Mount und LoadPlan transaktional, fehlende Pflichtziele blockieren Publish; optionale Deps fallbackfähig. Consumer-Profil für Server-only Assets.
Abnahme: Fehlendes Hard-Target und Zyklus mit vollständigem Pfad melden; Mehrere Requests derselben Dependency coalescen. Vollständige Subtasks im nativen Task.

↳ [ENG · P1 · AST-03 · Provenance-/Lizenz-Policy und Asset-Review-Vertrag entwerfen](../tasks/AST.md#eng-a2aaf172)
GltfMetadata.cpp akzeptiert aktuell ausschließlich original_project_asset. Sicherheitsstandard erhalten; explizite Owner-Policy für erlaubte Drittanbieter-/CC0-/Marketplace-/AI-Quellen mit Source/Autor/Lizenz/Redistribution/Hash/Recipe/Tool/Review. Starter-Katalog-Entscheidung IDEA-FFDDB639F231 wiederverwenden. Keine Downloads oder Lizenzfreigabe. Quarantäne → technische Validation → Visual/Owner Review → Registry. Bestehende IDs/Namen nicht blind umbenennen.
Abnahme: Metadaten-Schema mit Rechte-/Provenance-Feldern und Legacy-Adapter vorschlagen; Owner-Entscheidung und validierte Beispiele dokumentieren. Vollständige Subtasks im nativen Task.

### 🛠️ Cooking & Derived Cache · AST-04

Wiederverwendbare Rezepte, reproduzierbare Outputs, lokale DDC.

↳ [ENG · P0 · AST-04 · Bestehende Cooker in versionierte Rezepte und Build Graph integrieren](../tasks/AST.md#eng-d5bcdb3e)
Vorhandene cook_fbx.py, cook_mesh.py, cook_texture.py, cook_material.py, Tests und Nemisis-Scripts nicht ersetzen. Recipe Inputs, Output Schema, Toolversion, Target Profile, Build-Dependencies, Fehlerreports und atomare Outputs vereinheitlichen. Bounded CPU/RAM/Disk/ExternalProcess Scheduling; bei Bedarf Core-Job-Vertrag nutzen. Spiel-spezifische Cook-Policy bleibt Nemisis.
Abnahme: Ein GLB/Texture/Material-Cook über gemeinsames Recipe Interface ausführen; Vorhandene test_cookers.py und FBX-Verträge erneut ausführen. Vollständige Subtasks im nativen Task.

↳ [ENG · P0 · AST-04 · Lokalen Derived Data Cache mit inkrementeller Invalidierung entwickeln](../tasks/AST.md#eng-f0e79a9a)
CookKey=hash(Source Content + kanonische Settings + Recipe/Cooker/Tool/Target/Schema + Dependency Cook Keys). Lokaler content-addressed Cache, Checksums, atomare Writes, parallele Writer/Lock, Quota und GC. Keine absoluten Pfade/mtime als alleinige Identität. Shared Cache erst nach stabilen lokalen Verträgen und Mehrprozess-Test. Reproduzierbarkeit je Toolchain nachweisen; nichtdeterministische Tools markieren.
Abnahme: Cold/Warm Cache und Cook-Dauer vergleichen; Quota/GC ohne Löschen aktiver Outputs; clean checkout reproduzieren. Vollständige Subtasks im nativen Task.

### 📐 Optimized Runtime Formats · AST-05

Optimierte Geometrie/Texture/Material/Animation/Collision; gemeinsamer RND-02 Runtime-Pilot.

↳ [ENG · P0 · AST-05 · Geometry Cooker: LOD, Vertex Packing und Baking-Verträge ausbauen](../tasks/AST.md#eng-06a81c27)
cook_mesh.py optimiert derzeit nur Index Cache; cook_operator_lods.py besitzt separate attributgewichtete LODs. meshoptimizer-Integration konsolidieren; Dedup, Cache/Fetch, optional Overdraw, error-based simplification, independent LOD-Vertex/Index-Streams und shared skinned Index-LODs. Packing je Bounds/UV-/Normal-/Skin-Semantik; MikkTSpace, Bake-Verträge (Normal/AO/Curvature/Height/Lightmap UV etc.). Meshlet/Virtual Geometry erst mit bestehendem RND-07-Pilot.
Abnahme: Triangle/BLEND-Reihenfolge und UV-/Material-Seams schützen; Baking-Tangent-Space und visuelle Normalmap-Parität testen. Vollständige Subtasks im nativen Task.

↳ [ENG · P0 · AST-05 · Semantische Texture-Cook-Profile und Mips vorbereiten](../tasks/AST.md#eng-3e6b0872)
cook_texture.py: KTX 4.4.2 + UASTC und Mips, bisher color/data. Profile BaseColor sRGB, Normal linear/renormalize, Roughness/Metal/AO channel pack, Opacity alpha coverage, Height/Lightmap precision, HDRI/Prefilter. Desktop native BC und portable Basis-Profil mit Capability/Fallback. GPU-ready Runtime-Integration bleibt vorhandener RND-02-Pilot (AST-P05); keine zweite Textur-Runtime. Atlases/Trim Sheets/Arrays und Texture Density als Authoring-Profile.
Abnahme: sRGB/linear, normal-mip und alpha-coverage Referenzfixtures prüfen; Upload-/Transcode-Messung mit bestehendem RND-02-Pilot koordinieren. Vollständige Subtasks im nativen Task.

↳ [ENG · P1 · AST-05 · Material-/Shader-Asset-Cook und Surface-Type-Referenzen definieren](../tasks/AST.md#eng-89dd22b8)
cook_material.py erzeugt MaterialX 1.39.5 Vulkan GLSL/SPIR-V Archiv, kein integriertes Renderer-Layout. Canonical Material Definition/Instance/Texture Set und Material Graph Feature Analysis, SPIR-V Reflection/Layout Hash, Dependency Keys. RND-04 besitzt PBR, HDR, Shader-Templates/Layouts und GPU Material Table. SurfaceType referenziert Render Material, Physics Material, Footstep/Impact/Decal; keine Physics-Werte aus Shader. MaterialX nur unterstützte Nodes/Baking oder abgegrenzter Compile-Pilot.
Abnahme: Ein Material-Asset an gemeinsames RND-04-Layout binden; Material Lab und Texture/Material Instance ohne Geometry-Duplikat. Vollständige Subtasks im nativen Task.

↳ [ENG · P1 · AST-05 · Skeleton-/Animation-Assets separat cooken und Kompression prüfen](../tasks/AST.md#eng-5060b20d)
GltfAnimationBridge.cpp:96–132 warnt bei CubicSpline und approximiert linear; Ozz optional vorhanden. Skeleton-Fingerprint (stable joints, hierarchy, bind pose, axes/revision), Skin Binding und Clip/Rig/Socket/Retarget/Hitbox-Refs separat. CubicSpline korrekt evaluieren oder kontrolliert backen; Keyframe Reduction, quaternion/track compression, root motion/events und Endeffektor-Fehler. Generische Checks aus Nemisis Readiness/Candidate-Cooks, konkrete FP-/Operator-Policy im Game.
Abnahme: CubicSpline-Referenz und LINEAR/STEP vergleichen; Gemeinsame immutable Clips/Skeletons, getrennte Posen der Instanzen. Vollständige Subtasks im nativen Task.

↳ [ENG · P1 · AST-05 · Collision-/Surface-Cook-Vertrag für Render, Physics und Server](../tasks/AST.md#eng-24e48618)
Separate Render-, Collision- und Query-/Hitbox-IDs. Existing StaticWorldMesh/WorldSurface und authored collision tests als Ausgangspunkt; Box/Capsule/Sphere/OBB/convex/compound/static triangles und manuelle Proxy-Rollen. Backend-specific BVH/Mass/Inertia erst mit Physics-Audit; Navmesh Recast/Detour später evaluieren. SurfaceType links zu Physics/Audio/FX. Visual LOD/Texture-Streaming darf autoritative Collision nicht ändern. Kein zweiter Physics-Backend-Cooker ohne Bedarf.
Abnahme: Proxy-IDs/Rollen und Bounds getrennt von Render-Mesh exportieren; Physics- und authored-world-Contract-Tests mit exaktem Pin. Vollständige Subtasks im nativen Task.

↳ [ENG · P0 · RND-02 · Runtime-Chunks und komprimierte Texturen pilotieren](../tasks/RND.md#eng-9c01f91b)
AST-P05 · Kanonischer KTX2-Runtime-/Chunk-Pilot. Offline-Cooker und Level-Index direkt mit Runtime verbinden.

### 📦 VFS & Package System · AST-06

Selektive Range Reads, Versionierung, Dependency-Closure, Client/Server.

↳ [ENG · P0 · AST-06 · Bounded VFS und asynchrones Range-Read-Interface entwickeln](../tasks/AST.md#eng-6abdf634)
FileSystem.cpp und ProjectAssetPath.hpp weiterentwickeln: logische Mounts engine/project/packages/cache/user, erlaubte Dev Overrides, sichere Pfadauflösung, ReadTicket(offset,length,priority), Cancel und bounded portable Worker. Chunk-Ranges, short reads, Generation und Backpressure. DirectStorage/io_uring/Overlapped erst bei nachgewiesenem I/O-Bottleneck. Keine Shipping-Mod-Overrides ohne Produktentscheidung.
Abnahme: Mount-Prioritäten und sichere Pfade für lose und Package-Dateien testen; Windows/Linux und headless Consumer prüfen. Vollständige Subtasks im nativen Task.

↳ [ENG · P0 · AST-06 · Versionierte Asset-Packages und Client-/Server-Closure pilotieren](../tasks/AST.md#eng-adb82a30)
RND-02 Runtime-Chunks-Pilot wiederverwenden. Minimaler PackageReader/Writer mit Header/Version/Type/GUID, Dependency Table, Chunk Directory (64-bit offset/stored/decoded size, codec/alignment/flags/checksum), expliziter Endianness. glTF/KTX2 kompatibel lassen; .ncasset/.ncpak nur Vorschlag. Zstd/LZ4/uncompressed je Chunkklasse messen. StageRuntimeData.cmake schrittweise auf erlaubte Roots/Closure umstellen; Studio/Dev/Playtest/Shipping/Server/Benchmark getrennt. Hash/Version/atomare Aktivierung/Rollback, kein rohes Struct-Dump.
Abnahme: Selektive Range Reads und getrennte Mip/Geometry/Collision/Animation-Chunks testen; Codec/Chunk-Größen, package size, I/O und Peak Decode RAM vergleichen. Vollständige Subtasks im nativen Task.

### 🔄 Runtime Asset Manager · AST-07

Handles, Leases, Revisionen; bestehender RND-Scheduler und GPU Upload.

↳ [ENG · P0 · AST-07 · Typisierte Asset Handles, Revisionen und CPU-Leases entwickeln](../tasks/AST.md#eng-dd651d0b)
MeshHandle/immutable sharedMeshData als Basis; stabile GUID getrennt von Runtime Handle (index+generation) und Resource Handle. Strong/Weak/Scoped/Frame/Pinned/Streaming-Leases nur bei konkretem Besitzer. Immutable CPU revision, per-chunk state, stale results via generation und cancellation. CPU-only Assets direkt nach Validation bereit; GPU resource ownership/completion/retirement verbleibt bei RND-01/02. Kein zweiter generischer GPU-Manager.
Abnahme: Generation/Reuse und stale Handle-Verhalten prüfen; Resource Lease an GPU Completion Ticket anbinden. Vollständige Subtasks im nativen Task.

↳ [ENG · P0 · RND-02 · Mesh- und Textur-Uploads asynchron batchen](../tasks/RND.md#eng-484037e2)
GPU Transfer/Completion im Renderer; AST liefert validierte CPU-Chunks.

↳ [ENG · P0 · RND-02 · Asset-Streamer mit I/O, Decode und Residency verbinden](../tasks/RND.md#eng-94def849)
Gemeinsame AST-07/08 CPU-Load- und RND-02 Upload-Pipeline. Engine-LoadPlan, Backpressure, Cancellation.

↳ [ENG · P1 · AST-07 · Transaktionalen Reimport und Hot Reload mit Revision Swap entwickeln](../tasks/AST.md#eng-b3510e93)
FileChangeTracker mtime/size/existence als Trigger; Debounce, Reverse Dependencies, Background Reimport/Cook, Candidate Validation, atomare Veröffentlichung, alte Revision bis letztem Consumer-/GPU-Ticket halten. Materialparameter, Texturen/Meshes und layout-kompatible Shader; Clip nur bei Skeleton-Kompatibilität. Collision/Gameplay/Network-Daten nur in sicheren autoritativen Kontexten, kein Match-Hot-Reload. Fehler/Cancel dürfen gültigen Stand nicht zerstören.
Abnahme: Ungültige Textur/Shader/Source behält alte Revision; Studio/Game live update und Rollback mit realen Daten testen. Vollständige Subtasks im nativen Task.

### 🏃 Residency & Streaming · AST-08

Gemeinsame RND-02-Residency-Policy und Prediction, kein Duplikat.

↳ [ENG · P0 · RND-02 · Mip- und Geometry-Residency unter VRAM-Druck steuern](../tasks/RND.md#eng-c963a833)
AST-08 · Bestehender RND-02 Task: T0–T4, prediction, Mip/LOD-Budget, Eviction/Hysterese; kein zweiter Task.

### 🗺️ World & Studio Integration · AST-09

Prefab/Cells, Game-Adapter, native Studio-Workflows.

↳ [ENG · P1 · AST-09 · Prefab-, World-Cell- und HLOD-Cook-Pilot vorbereiten](../tasks/AST.md#eng-ff12cd85)
WorldDocument/AuthoredMeshes, shared Geometry und Material Instancing nutzen. Prefab mit stable subobject IDs, Transform/Material Overrides, Colliders/Light/Interaction Refs. Mittelgroße FPS-Sektoren, Dependency Closure, vollständige match-critical Base; Cells mit Static Instances, optional HLOD, Probes, textures, vegetation seeds und audio. Offline HLOD-Cluster/Simplification/Atlas kompatibel mit RND-03/07, GPU-Auswahl nicht doppelt implementieren.
Abnahme: Ein industrielles Raum-/Prop-Prefab mit lokalen Overrides testen; Save/Open und Play Map mit identischen IDs am Consumer. Vollständige Subtasks im nativen Task.

↳ [NEM · P0 · AST-09 · AST-P06 · Game-Asset-Loading an gemeinsame Engine-Verträge migrieren](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/AST.md#nem-04d2ce63)
GameApp.cpp updatePlayableResourceLoading/loadPlayableResources, DevAssetBindings, GameAssetCatalog, AuthoredMeshes und StageRuntimeData.cmake: vorhandenen jthread/StopToken/Loading-Screen/Cache erhalten, Engine LoadPlan und Asset Handles als gemeinsamen Mechanismus nutzen. Map/Operator/Item-Pflichtassets und Policy verbleiben Game. Keine doppelte Registry/Scheduler; RND-08 Render-Consumer separat erhalten. Erst am exakten Pin, keine automatische Produktionspin-Änderung.
Abnahme: CPU-Import, GPU-Registrierung und tatsächliche readiness klar trennen; Nysa/Facility Roundtrip, Cold/Warm und Clean Checkout am exakten Pin. Vollständige Subtasks im nativen Task.

↳ [STU · P1 · AST-09 · Content Import Wizard und transaktionalen Reimport integrieren](../../studio/tasks/AST.md#stu-c12af618)
Bestehende Content/World/Character/Materials/Diagnostics-Views, AssetBrowser.cpp und AssetPreview.cpp erhalten; keine neuen Tabs ohne Entscheidung. Source auswählen, Typ/Profile, Inspection (units/material/skin), Settings/LOD/Collision, Preview Original/Cooked, Validation/Fehler und atomare Register/Publish. Rechte-Policy und Cancel/Undo, generische Engine-Cooker API. Existing Owner Portal Drag/Cancel/Undo Gate nicht ersetzen.
Abnahme: Ein statisches GLB/FBX und eine Texture ohne C++-Änderung importieren; Save/Open/Play Map am exakten Consumer-Pin und HiDPI. Vollständige Subtasks im nativen Task.

↳ [STU · P1 · AST-09 · Asset Inspector, Dependency Viewer und Thumbnail-Cache ausbauen](../../studio/tasks/AST.md#stu-7e7de28b)
AssetBrowser/CatalogThumbnails/AssetPreview/WorldMeshResources/StudioAssetBrowser auf echte Registry/Runtime-Daten anbinden. GUID/Source/Revision, triangles/bounds, LOD error, texture mips/format, materials, skeleton/clips, collision, dependency and reverse lookup, disk/CPU/GPU/peak/decode bytes, residency/errors. Bounded Thumbnail Jobs und DDC; Wireframe/Normals/UV density/LOD/Collision, material/HDRI, skinned timeline und texture channels. Kein Mockwert, RND-08 Diagnostics-Vertrag wiederverwenden.
Abnahme: Folder/Tag/Type/ID-Suche und Reverse Dependencies an realem Katalog; HiDPI/Scroll/Drag/Undo und Save/Open/Play Map prüfen. Vollständige Subtasks im nativen Task.

### 🏁 Production Acceptance · AST-10

Clean Checkout, Package-/Consumer-/Performance-Stress und gemeinsame RND-Hardware-Gates.

↳ [ENG · P0 · AST-10 · Content-Produktionsgates, Clean Checkout und Stress-Matrix abnehmen](../tasks/AST.md#eng-6fbcbb19)
Reproduzierbare Cook-/Package-/Load-Pipeline für echte Nemisis-/Studio-Szene. Gemeinsame RND-00/08-Messmatrix statt doppelter Hardwareziele: Cold/Warm cache, 10k–100k Records, shared instances, dense map, high-poly/2K–4K, Fast Traversal/180° Rotation, cancellation, memory pressure, malformed chunks, parallel DDC, reload, deployment. Ziel P99 Asset Main Thread ≤0,25 ms, 0 sync File Reads im Match-Hot-Path und 0 fehlende T0 assets; Vorschläge, keine Messwerte. Client/Server-kompatible Content-Hashes; Windows/Linux, headless/Software-Vulkan/physische GPU/Owner getrennt.
Abnahme: Clean checkout, gepinnte Cooker und inkrementelle Repro-Cooks belegen; RND-08 Frame-Time/Competitive-Fairness und QA-Bericht verlinken; Freigabe offen bis Nachweis. Vollständige Subtasks im nativen Task.

↳ [ENG · P1 · RND-08 · Renderer-Produktionsgates und Hardware-Matrix abnehmen](../tasks/RND.md#eng-a0b24358)
Bestehendes RND-08 GPU-/Frame-Time-/Fairness-Gate. AST-10 liefert Asset-/Package-/CPU-Metriken.

### 🔗 Shared Contracts und Agent-Handoffs

- **AST-01/02 → RND-03/04** · Korrekte Transforms, Shared Geometry/Material Identity, LOD-/Tangent-Verträge.
- **AST-03/04 → AST-05/06** · Registry, Dependency Graph, reproduzierbare Cook Keys und Chunks.
- **AST-05 + RND-01/02 → AST-07** · Gültige Runtime-Formate, VFS/Leases und GPU Completion.
- **AST-07/08 + RND-03 → AST-09** · Resident Base, Mip/LOD Policies und gemeinsame Scene IDs.
- **AST-09 → AST-10** · Engine + Game + Studio am exakt gepaarten Pin und realer Szene.
- **RND-08 ↔ AST-10** · Gemeinsamer Messbericht; Render-Fairness und Asset-Production-Gates getrennt beurteilen.

Agent-Rollen: Asset Import/Correctness, Data/Registry, Cooker/Cache, I/O/Runtime, Renderer GPU Foundation, Studio/Nemisis Consumer, QA. Verantwortliche Personen sind nicht zugewiesen. Zuerst begrenzte AST-P01 bis AST-P06 Slices; exakte Scope- und Revisionsprüfung vor jedem PR. Phase-IDs beschreiben die technische Reihenfolge, keine Kalenderfristen. Kein Auto-Merge oder Repin.

---

<a name="kapitel-9"></a>

## 🧱 Physics-Roadmap · PHY-00 bis PHY-11

**Fachplan 03/14 · 05.12.2026** · **Geplant** **Abnahme offen**

Die bestehende Recovery-Roadmap und alle RND-/AST-Aufgaben bleiben erhalten. PHY ist kein Ersatz des Character Controllers und kein zweiter Asset-Cooker. Aufgabenstatus in den nativen Tasks; die Timeline ist fachliche Reihenfolge, keine Frist. Die vollständigen Beschreibungen, Unteraufgaben und ID-basierten Abhängigkeiten stehen direkt in den verknüpften Tasks. Keine neue Implementierung oder Abnahme behauptet.

- **PHY-Phasen** · 12
- **Neue PHY-Tasks** · 36 offen
- **Neue PHY-Subtasks** · 180
- **Backend-Wahl** · A/B/C-Vergleich offen

- **PHY-00 · 📊 Baseline & Diagnostics** · Replays, tatsächliche Query-Kosten und Tick-Baseline
- **PHY-01 · 🛡️ Collision Correctness** · Sortierung, Toleranzen, dt, Stance und relative Motion
- **PHY-02 · 🧱 Physics World Architecture** · Shared Shapes, stabile Handles und World Revisions
- **PHY-03 · 🔎 Broadphase & Queries** · Kanonische Queries, räumliche Kandidaten und Geometrie-Parität
- **PHY-04 · 🧍 Character Controller 2.0** · Backend-Pilot, generische Motor-Verträge und 3D Narrowphase
- **PHY-05 · ⛰️ Ground, Steps & Supports** · Ground state, Step solver, Plattformen und Traversal
- **PHY-06 · ⚙️ Rigid Body Technology** · Jolt-Module, Dirty Sync, Shapes, Solver, Constraints und Policy
- **PHY-07 · 🧊 Materials, Sensors & Events** · Filter/SurfaceType, swept trigger und bestätigte Events
- **PHY-08 · ⚡ Physics Performance** · Scratch, Threads, Job-System, Fixed Tick/Substeps
- **PHY-09 · 🧬 Prediction & Query History** · Canonical Physics State, geometrische History, Consumer
- **PHY-10 · 🗺️ World & Studio** · AST Cook-Consumer und native Physics-Authoring-Integration
- **PHY-11 · 🏁 Production Acceptance** · Reproduzierbare QA, Hardware/CPU, 6v6 und SDK-Gates

> **🛑 Implementierungsreihenfolge**
>
> Zuerst Baseline und Correctness. Query-/Shape-Verträge und Backend-Vergleich vor vollständigem 3D-KCC. Jolt Threads erst nach callback safety; Shape Cooking aus AST, nicht doppelt. 60 Hz beibehalten, 120/128 Hz als Benchmarks; Movement-/Netcode-Regeln folgen in separaten Fachplänen.

---

### PHY-00 · 📊 Baseline & Diagnostics

**Ziel:** Replays, tatsächliche Query-Kosten und Tick-Baseline.

↳ [ENG · P1 · KCC/Jolt/Sandbox-Regression prüfen](../tasks/BASE.md#eng-bfb8e6c0)
Bestehende gemeinsame Aufgabe wiederverwenden; Physics-Ergänzung und ursprünglicher Status bleiben im nativen Task erhalten.

↳ [ENG · P0 · Nysa Benchmark-Baseline erfassen](../tasks/BASE.md#eng-e0ef80a2)
Bestehende gemeinsame Aufgabe wiederverwenden; Physics-Ergänzung und ursprünglicher Status bleiben im nativen Task erhalten.

**Query- und Tick-Kosten im echten KCC/6v6 messen** · `ENG` · **P0**

**Bestand:** PhysicsSystem.cpp::stepCharacterMotor, CharacterController.cpp::resolveCharacter, CharacterSweeps.cpp, Nemisis FacilityMotor/GreyboxCollision und MatchRules. Bestehender KCC/Jolt/Sandbox-Gate bleibt Regressions-Nachweis; hier neue instrumentierte Lastskalierung.

**Vorgehen:** Counter für Full Scans, Broadphase Candidates, Narrowphase Tests, Resolve-/Sweep-/Probe-Aufrufe, Iterationen, Contact-/Scratch-Allokationen und Tick-Phasen hinzufügen. Gleiche feste Routen mit 1/12/32 Charakteren und 512/4096/16384 synthetischen Shapes vergleichen; zunächst nur Kapazitäten testen, die der aktuelle Adapter zulässt. CPU/Compiler, Build, Pin, Collision-Hash, Warmup und Verteilung protokollieren.

- [ ] Vorhandene Replay-/Contract-Suite am exakten Pin ausführen und Ergebnisse referenzieren
- [ ] P50/P95/P99 und Peak Query-/Tick-Zeiten einschließlich Allokationen messen
- [ ] Lineare Scan-Baseline für statische Szenen und reale Helion/Nysa-Route sichern
- [ ] 60 Hz Baseline, 120/128 Hz nur Benchmark-Kandidaten; Kosten pro Tick und Sekunde ausweisen
- [ ] Gemeinsame RND-/AST-Benchmark-Szenen verlinken; keine neue Hardware-Freigabe behaupten

↳ [ENG · P0 · PHY-00 · Query- und Tick-Kosten im echten KCC/6v6 messen](../tasks/PHY.md#eng-16e1c113)
Native Task mit vollständigem technischem Kontext, Unteraufgaben und echten dependsOnTaskIds.
Abnahme: Gemeinsame RND-/AST-Benchmark-Szenen verlinken; keine neue Hardware-Freigabe behaupten

**Benötigt:** ENG · P1 · KCC/Jolt/Sandbox-Regression prüfen · HQ · P0 · Revisionsregister vor Consumer-Test aktualisieren · ENG · P0 · Nysa Benchmark-Baseline erfassen

**Gate PHY-00:** Alle zugehörigen Prüfungen belegen, Legacy-Verhalten oder beabsichtigte Änderung dokumentieren und betroffene Consumer am exakten Pin validieren.

---

### PHY-01 · 🛡️ Collision Correctness

**Ziel:** Sortierung, Toleranzen, dt, Stance und relative Motion.

**PHY-P01a · Contact Keys, Manifold-Dedup und Sortierung härten** · `ENG` · **P0**

**Bestand:** CharacterContacts.cpp::appendContact/finalizeContacts; CharacterSweeps.cpp::findEarliestSweepHits. Epsilon-Vergleiche im Sortierprädikat können die strikte schwache Ordnung verletzen; Dedup heute nach Collider-ID/Rolle.

**Vorgehen:** Endliche Eingaben prüfen, feste lexikografische Keys aus stabiler ID, SubShape, Role, quantisierter TOI/Normalenrichtung verwenden. Geometrisches Near-Merge separat nach Sortierung. Bestehende Multi-Plane-Ecken als Contract erhalten, zusätzliche Feature-ID für Mesh-Kontakte vorbereiten; alte Hash-Serialisierung nur bewusst versionieren.

- [ ] Fast gleiche TOIs und Normalen mit Permutationen prüfen
- [ ] Strict weak ordering und deterministische Contact Keys per Property-Test belegen
- [ ] Mehrere geometrisch verschiedene Kontakte desselben Colliders erhalten
- [ ] Corner-/Support-/720-Tick-Replays alt/neu diffen; beabsichtigte Änderungen erklären
- [ ] Keine Sortierabhängigkeit von Pointer oder ungeordneten Container-Iterationen

↳ [ENG · P0 · PHY-01 · PHY-P01a · Contact Keys, Manifold-Dedup und Sortierung härten](../tasks/PHY.md#eng-830fc422)
Native Task mit vollständigem technischem Kontext, Unteraufgaben und echten dependsOnTaskIds.
Abnahme: Keine Sortierabhängigkeit von Pointer oder ungeordneten Container-Iterationen

**Benötigt:** ENG · P1 · KCC/Jolt/Sandbox-Regression prüfen

**PHY-P01b · Collision-Toleranzen, TOI und begrenzte Recovery validieren** · `ENG` · **P0**

**Bestand:** CharacterSweeps.cpp (0,003F/travelLength; Endbereich ≥0,9999), CharacterController.cpp::canSnapToSurface/resolveSidePenetrations, PhysicsWorld::addStaticCollider/setColliderKinematics, PhysicsSystem.cpp.

**Vorgehen:** Meter-, Winkel- und dimensionslose TOI-Toleranzen getrennt definieren. Hart kodierte zusätzliche Sweep-Distanz bewusst von skinWidth trennen oder über gemeinsames Profil führen. Vollständige finite/range/positive-dimension/ID-Validierung auch für yaw=0; doppelte IDs ablehnen. Ground-Snap über Ramp-Rise, Iterationsende und Restpenetration als Prüfstellen. Kein willkürlicher Positions-Teleport.

- [ ] Skin 1/3/8 mm und sehr kleine/große Bewegungen testen
- [ ] NaN/Inf, ungültige Ausdehnungen, doppelte IDs und invalides dt ablehnen
- [ ] Rampen mit hoher Rise, Zwischenboden, Decken und Spawn-Overlap prüfen
- [ ] Iteration exhaustion / correction / remaining penetration explizit melden
- [ ] Fuzzing/Sanitizer und Legacy-Replays mit versionierten Toleranzen

↳ [ENG · P0 · PHY-01 · PHY-P01b · Collision-Toleranzen, TOI und begrenzte Recovery validieren](../tasks/PHY.md#eng-fac0bbd3)
Native Task mit vollständigem technischem Kontext, Unteraufgaben und echten dependsOnTaskIds.
Abnahme: Fuzzing/Sanitizer und Legacy-Replays mit versionierten Toleranzen

**Benötigt:** ENG · P1 · KCC/Jolt/Sandbox-Regression prüfen

**PHY-P02a · dt und Support-Informationen durch Facility/Greybox reichen** · `NEM` · **P0**

**Bestand:** game/include/nemisis/dev/GreyboxCollision.hpp, game/src/dev/GreyboxCollision.cpp:173–205, game/src/movement/FacilityMotor.cpp. CharacterSweepQuery::deltaSeconds bleibt im Game-Adapter 0; Greybox-Resultate verlieren Ground-/Support-Velocity.

**Vorgehen:** Expliziten Tick/dt sowie Support-ID, Kontaktpunkt, Normalen und Oberflächengeschwindigkeit durch Query-/Result-Adapter führen. Start-/End-Pose-Semantik mit PHY-05 abstimmen. Statische Legacy-Pfade und Game-Policy erhalten. Kein doppeltes Advance; bei vorhergesagten und autoritativen States gleiche Semantik.

- [ ] Engine und Nemisis mit festem dt an beweglicher Wand vergleichen
- [ ] Stationären Charakter und bewegten Support im 60-Hz-Replay prüfen
- [ ] Support-Informationen bis zu Game-Motor/Prediction erhalten
- [ ] Kein doppelter Plattformversatz oder neuer Legacy-Momentumverlust
- [ ] Gemeinsames FacilityMotor-Replay und MatchArena-Consumer am exakten Pin

↳ [NEM · P0 · PHY-01 · PHY-P02a · dt und Support-Informationen durch Facility/Greybox reichen](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/PHY.md#nem-5cb2cd1d)
Native Task mit vollständigem technischem Kontext, Unteraufgaben und echten dependsOnTaskIds.
Abnahme: Gemeinsames FacilityMotor-Replay und MatchArena-Consumer am exakten Pin

**Benötigt:** ENG · P1 · KCC/Jolt/Sandbox-Regression prüfen · HQ · P0 · Revisionsregister vor Consumer-Test aktualisieren · ENG · P0 · PHY-01 · PHY-P01b · Collision-Toleranzen, TOI und begrenzte Recovery validieren

**PHY-P02b · Gemeinsame Stance- und Stand-up-Clearance implementieren** · `ENG` · **P0**

**Bestand:** PhysicsSystem.cpp::stepCharacterMotor setzt capsuleHeight bereits vor Resolve; crouchBlocked wird im untersuchten Körper nicht gesetzt. Nemisis canStandFromCrouch und FacilityMotor besitzen separaten Test, Sliding-Ausnahme prüfen.

**Vorgehen:** Generische TryResizeCapsule API mit Fußanker, Shape-Overlap/zusätzlichem Raum, maximal zulässiger Höhe und Blockierungsgrund. Standing/Crouch-Werte als Profile erhalten (Engine 1,20 m; Game 1,33 m crouched). Game-Adapter zunächst kompatibel; spätere Narrowphase verwendet echte Capsule.

- [ ] Engine und Game: Stehen unter niedriger Decke ablehnen
- [ ] Slide-Ende, Jump/Landing, schräge Decke und seitliche Kante testen
- [ ] Füße bei normalem Resize unverändert; Camera nur bestätigte Höhe
- [ ] crouchBlocked/Event und Replay State werden tatsächlich gesetzt
- [ ] 0,42 m Radius/1,80 m Standing und getrennte Crouch-Profile beibehalten

↳ [ENG · P0 · PHY-01 · PHY-P02b · Gemeinsame Stance- und Stand-up-Clearance implementieren](../tasks/PHY.md#eng-75b2a527)
Native Task mit vollständigem technischem Kontext, Unteraufgaben und echten dependsOnTaskIds.
Abnahme: 0,42 m Radius/1,80 m Standing und getrennte Crouch-Profile beibehalten

**Benötigt:** ENG · P0 · PHY-01 · PHY-P01b · Collision-Toleranzen, TOI und begrenzte Recovery validieren

**Relative Sweeps auch bei stationären Charakteren absichern** · `ENG` · **P0**

**Bestand:** CharacterSweeps.cpp::sweepCharacter: nahezu null remaining beendet Iteration; relative Bewegung wird erst in findEarliestSweepHits ausgewertet.

**Vorgehen:** Movement der Collider auch bei null gewünschter Eigenbewegung berücksichtigen; konservative Swept Bounds für beide Pfade. Definition von TOI und Kontakt bei bewegtem Collider, kontrollierte Push-/Crush-/Recovery-Policy. Endliche Iterationen und klare Fehlerdiagnose.

- [ ] Stillstehender Character gegen herannahende Wand
- [ ] Vertikale und horizontale Plattform, dünne bewegte Tür und gegenläufige Bewegung
- [ ] Start-overlap, Zero-motion, End-of-tick-Touch und Restpenetration
- [ ] Kinematik genau einmal fortschreiben; Legacy-Regression
- [ ] Repro mit dokumentiertem start/target pose, dt und erwartetem Ergebnis

↳ [ENG · P0 · PHY-01 · Relative Sweeps auch bei stationären Charakteren absichern](../tasks/PHY.md#eng-406004c8)
Native Task mit vollständigem technischem Kontext, Unteraufgaben und echten dependsOnTaskIds.
Abnahme: Repro mit dokumentiertem start/target pose, dt und erwartetem Ergebnis

**Benötigt:** ENG · P0 · PHY-01 · PHY-P01b · Collision-Toleranzen, TOI und begrenzte Recovery validieren · NEM · P0 · PHY-01 · PHY-P02a · dt und Support-Informationen durch Facility/Greybox reichen

**Gate PHY-01:** Alle zugehörigen Prüfungen belegen, Legacy-Verhalten oder beabsichtigte Änderung dokumentieren und betroffene Consumer am exakten Pin validieren.

---

### PHY-02 · 🧱 Physics World Architecture

**Ziel:** Shared Shapes, stabile Handles und World Revisions.

↳ [ENG · P0 · AST-03 · GUID, Revision und atomare Registry-Mounts einführen](../tasks/AST.md#eng-73a3d481)
Bestehende gemeinsame Aufgabe wiederverwenden; Physics-Ergänzung und ursprünglicher Status bleiben im nativen Task erhalten.

↳ [ENG · P1 · AST-05 · Collision-/Surface-Cook-Vertrag für Render, Physics und Server](../tasks/AST.md#eng-24e48618)
Bestehende gemeinsame Aufgabe wiederverwenden; Physics-Ergänzung und ursprünglicher Status bleiben im nativen Task erhalten.

**Collider Store, generative Handles und World-Revisionsverträge entwickeln** · `ENG` · **P0**

**Bestand:** CharacterController.hpp PhysicsWorld besitzt vector<StaticCollider>, String-ID und lineare Suche; RigidBodyWorld besitzt bereits world/index/generation.

**Vorgehen:** Gemeinsamen ColliderHandle/ShapeHandle/BodyHandle mit World Ownership und Generation, stable application IDs getrennt von Laufzeit-IDs, immutable Shape Registry, Collider Instances mit lokalen Transform-/Filter-/Material-Refs. Topology, static geometry, dynamic transform, material revision getrennt; transaktionale Command Buffer und Snapshots. Legacy API kompatibel halten.

- [ ] Stale/foreign Handle, Slot Reuse, Reset, doppelte IDs testen
- [ ] Shared immutable Shape für mehrere Instanzen nachweisen
- [ ] Unveränderte World erzeugt keine neue Topology Revision
- [ ] Dirty Änderungen und Commands atomar oder eindeutig invalidiert
- [ ] Keine native Jolt-ID oder Renderer-Pointer in öffentlicher API/Netzwerkdaten

↳ [ENG · P0 · PHY-02 · Collider Store, generative Handles und World-Revisionsverträge entwickeln](../tasks/PHY.md#eng-7e494cde)
Native Task mit vollständigem technischem Kontext, Unteraufgaben und echten dependsOnTaskIds.
Abnahme: Keine native Jolt-ID oder Renderer-Pointer in öffentlicher API/Netzwerkdaten

**Benötigt:** ENG · P0 · PHY-01 · PHY-P01b · Collision-Toleranzen, TOI und begrenzte Recovery validieren · ENG · P0 · AST-03 · GUID, Revision und atomare Registry-Mounts einführen · ENG · P1 · AST-05 · Collision-/Surface-Cook-Vertrag für Render, Physics und Server

**Gate PHY-02:** Alle zugehörigen Prüfungen belegen, Legacy-Verhalten oder beabsichtigte Änderung dokumentieren und betroffene Consumer am exakten Pin validieren.

---

### PHY-03 · 🔎 Broadphase & Queries

**Ziel:** Kanonische Queries, räumliche Kandidaten und Geometrie-Parität.

**Gemeinsame Ray-/Shape-/Overlap-Query-API mit Filter und Fehlerstatus schneiden** · `ENG` · **P0**

**Bestand:** PhysicsWorld nur spezialisierte Character Queries; RigidBodyWorld raycast optional kann Miss/Fehler nicht trennen, castShape/overlapShape haben queried/error/tick; neue Shapes aktuell pro Query.

**Vorgehen:** Backend-neutrale finite ray/displacement, Shape Cast (Sphere/Capsule/Box/Convex), Overlap, Any/Closest/All/Manifold-Collector; WorldRevision/Tick, SubShape IDs, true contact points, normal, fraction/penetration, Surface/Material IDs. QueryFilter und CapacityOverflow klar von Miss trennen. Legacy/Jolt-Adapter, reusable prepared shapes/scratch; sortierte Ergebnisse.

- [ ] Analytische Primitive-Fixtures, finite rays und Null-/invalid input prüfen
- [ ] Gültiger Miss, invalid, unavailable, overflow und revision mismatch getrennt
- [ ] Closest/Any/All und Filter/Sensor/Self-exclusion verifizieren
- [ ] Shape reuse ohne Allocations in häufigen Queries messen
- [ ] Headless Build mit und ohne Jolt; öffentliche API ohne JPH-Typen

↳ [ENG · P0 · PHY-03 · Gemeinsame Ray-/Shape-/Overlap-Query-API mit Filter und Fehlerstatus schneiden](../tasks/PHY.md#eng-d7a18692)
Native Task mit vollständigem technischem Kontext, Unteraufgaben und echten dependsOnTaskIds.
Abnahme: Headless Build mit und ohne Jolt; öffentliche API ohne JPH-Typen

**Benötigt:** ENG · P0 · PHY-02 · Collider Store, generative Handles und World-Revisionsverträge entwickeln · ENG · P0 · PHY-01 · PHY-P01b · Collision-Toleranzen, TOI und begrenzte Recovery validieren

**PHY-P04 · Static BVH vs. Jolt Broadphase an Legacy-KCC benchmarken** · `ENG` · **P0**

**Bestand:** CharacterController.cpp, CharacterSweeps.cpp, CharacterProbes.cpp scannen Collider; BoxYawFrame/Circle-AABB lokal günstig, kein übergeordneter World-Index.

**Vorgehen:** Konservativen CandidateProvider für swept capsule AABB inklusive skin, snap, step, relative Collider Motion entwickeln. Legacy linear als Referenz, statischen BVH oder Jolt broad/narrow query path pilotieren. Bei BVH kompakte Nodes, Leaf/Split/SAH-Varianten und iterative Traversierung mit Scratch; dirty proxies statt rebuild. Stable candidate IDs; keinen permanenten Doppelindex ohne Messnutzen.

- [ ] Random AABBs/Sweeps gegen vollständigen Scan vergleichen: keine false negatives
- [ ] 512/4096/16384 Collider, 1/12/32 Characters und mehrere Maps messen
- [ ] P95/P99 Candidates, Narrowphase, Memory und Rebuild/Refit erfassen
- [ ] Deterministische Kandidatenordnung und vollständige KCC-Replay-Parität
- [ ] ADR für gewählten Backend-Pfad und Fallback; kein voreiliger Rewrite

↳ [ENG · P0 · PHY-03 · PHY-P04 · Static BVH vs. Jolt Broadphase an Legacy-KCC benchmarken](../tasks/PHY.md#eng-4b08e4b2)
Native Task mit vollständigem technischem Kontext, Unteraufgaben und echten dependsOnTaskIds.
Abnahme: ADR für gewählten Backend-Pfad und Fallback; kein voreiliger Rewrite

**Benötigt:** ENG · P0 · PHY-00 · Query- und Tick-Kosten im echten KCC/6v6 messen · ENG · P0 · PHY-02 · Collider Store, generative Handles und World-Revisionsverträge entwickeln · ENG · P0 · PHY-03 · Gemeinsame Ray-/Shape-/Overlap-Query-API mit Filter und Fehlerstatus schneiden

**PHY-P03 · Kanonische statische Query-Geometrie für Movement und virtuelle Trefferprüfungen** · `ENG` · **P0**

**Bestand:** Nemisis DevTargetRange.cpp::hitBoxDistance/traceDevRangeShot verwendet AABBs; MatchRules.cpp::resolveShot übernimmt statische Box-Prüfung; KCC benutzt Ramp-Höhenfelder und yaw-Boxen.

**Vorgehen:** Kanonische Collision-Shape-Quelle mit expliziten Query-Klassen. Geometrische Parität für gleiche Klassen nachweisen, geneigte Rampen/Wedges und orientierte Collider korrekt repräsentieren. Nur absichtlich autorisierte Movement-Proxy-Abweichungen in Map-Metadata erlauben. Erst Vergleichsmodus, dann Consumer-Wechsel; virtuelle Treffer-/Spielregeln im Game.

- [ ] Rampen: Treffer-/Miss-Referenz gegen tatsächliche geneigte Form
- [ ] Yaw-/orthogonale/komplexe Collider und sichtbare Öffnungen prüfen
- [ ] Gleiche WorldRevision für Gameplay und Movement Queries
- [ ] Keine stillen Fehlermiss- oder Proxy-Abweichungen; dokumentierter Vergleich
- [ ] Alte statische Match-/Range-Contract-Tests und neue analytische Fixtures

↳ [ENG · P0 · PHY-03 · PHY-P03 · Kanonische statische Query-Geometrie für Movement und virtuelle Trefferprüfungen](../tasks/PHY.md#eng-52135e30)
Native Task mit vollständigem technischem Kontext, Unteraufgaben und echten dependsOnTaskIds.
Abnahme: Alte statische Match-/Range-Contract-Tests und neue analytische Fixtures

**Benötigt:** ENG · P0 · PHY-03 · Gemeinsame Ray-/Shape-/Overlap-Query-API mit Filter und Fehlerstatus schneiden · ENG · P1 · AST-05 · Collision-/Surface-Cook-Vertrag für Render, Physics und Server · ENG · P0 · PHY-01 · PHY-P01b · Collision-Toleranzen, TOI und begrenzte Recovery validieren

**Gate PHY-03:** Alle zugehörigen Prüfungen belegen, Legacy-Verhalten oder beabsichtigte Änderung dokumentieren und betroffene Consumer am exakten Pin validieren.

---

### PHY-04 · 🧍 Character Controller 2.0

**Ziel:** Backend-Pilot, generische Motor-Verträge und 3D Narrowphase.

**PHY-P05 · Legacy vs. Hybrid vs. CharacterVirtual per Replay vergleichen** · `ENG` · **P0**

**Bestand:** tests/character_virtual_comparison.cpp: Referenz 32-cm-Stufe Legacy z=4,000 m, Jolt z=3,865 m; Differenz 13,5 cm erwartet/als Gate dokumentiert, nicht neu gemessen.

**Vorgehen:** Bestehende Suite erweitern: A Legacy mit Index, B eigener Motor/Response mit Jolt Shape Queries, C CharacterVirtual Adapter. Identische Eingaben, Shapes, dt, tolerances und Support States. Auf Stufen, glancing contacts, corners, steep slopes, mesh seams, crouch, fast moves, platforms und Traversal-Replay vergleichen. Entscheidung nach Korrektheit/Movement/Performance; kein ungeprüfter Wechsel.

- [ ] Historischen 35-mm-Vergleich und 32-cm-Curb-Mismatch erneut charakterisieren
- [ ] Routen mit Nemisis echten Movement-Replays und Kontakt-/State-Hashes
- [ ] Max/p95 Positions-, Velocity-, Ground-/Event-Differenzen dokumentieren
- [ ] CPU Query/Tick-Zeit, Memory und deterministische Wiederholbarkeit vergleichen
- [ ] ADR + Owner-Movement-Akzeptanz vor Backend-Aktivierung; ohne Jolt weiter buildbar

↳ [ENG · P0 · PHY-04 · PHY-P05 · Legacy vs. Hybrid vs. CharacterVirtual per Replay vergleichen](../tasks/PHY.md#eng-d74e4a04)
Native Task mit vollständigem technischem Kontext, Unteraufgaben und echten dependsOnTaskIds.
Abnahme: ADR + Owner-Movement-Akzeptanz vor Backend-Aktivierung; ohne Jolt weiter buildbar

**Benötigt:** ENG · P0 · PHY-00 · Query- und Tick-Kosten im echten KCC/6v6 messen · ENG · P0 · PHY-03 · PHY-P04 · Static BVH vs. Jolt Broadphase an Legacy-KCC benchmarken · ENG · P0 · PHY-01 · PHY-P02b · Gemeinsame Stance- und Stand-up-Clearance implementieren · ENG · P0 · PHY-01 · Relative Sweeps auch bei stationären Charakteren absichern

**Desired Motion / Resolved Collision als generischen Character-Vertrag schneiden** · `ENG` · **P0**

**Bestand:** PhysicsSystem.cpp::stepCharacterMotor vs. Nemisis MovementSystem + stepFacilityMotor: zwei Motoren, unterschiedliche Tuning-/Stance-Verträge.

**Vorgehen:** Engine besitzt Kinematik, Geometry, Sweep, Ground/Support, Stance, Recovery und allgemeine Motor-Bausteine. Game besitzt Sprint/Slide/Dash/Wallrun/Jump/Ability-Policy. DesiredCharacterMotion → ResolvedMotion mit feet origin, velocity/displacement, tick, stance, support, event flags; alte API über Adapter weiterführen. Engine nicht von Nemisis abhängig machen.

- [ ] Gemeinsamen minimalen öffentlichen Datenvertrag und Ownership dokumentieren
- [ ] Legacy Engine Motor und Nemisis-Consumer über Adapter charakterisieren
- [ ] Input-Replay liefert bestätigte Position und Kontaktstatus unabhängig vom Rendering
- [ ] Kamera, Root/Bone und Jolt-Center aus bestätigtem Feet-Origin ableiten
- [ ] Keine Änderung von Movement-Tuning ohne separates MOV-Review

↳ [ENG · P0 · PHY-04 · Desired Motion / Resolved Collision als generischen Character-Vertrag schneiden](../tasks/PHY.md#eng-e8930e09)
Native Task mit vollständigem technischem Kontext, Unteraufgaben und echten dependsOnTaskIds.
Abnahme: Keine Änderung von Movement-Tuning ohne separates MOV-Review

**Benötigt:** ENG · P0 · PHY-03 · Gemeinsame Ray-/Shape-/Overlap-Query-API mit Filter und Fehlerstatus schneiden · ENG · P0 · PHY-01 · PHY-P02b · Gemeinsame Stance- und Stand-up-Clearance implementieren · ENG · P0 · PHY-04 · PHY-P05 · Legacy vs. Hybrid vs. CharacterVirtual per Replay vergleichen

**Vollständige Capsule/Convex 3D Narrowphase und CCD integrieren** · `ENG` · **P0**

**Bestand:** CharacterSweepFootprint.cpp + CharacterSweeps.cpp: horizontaler Kreis vs. Box plus separate Höhe/Boden/Decke; RigidBodyWorld nutzt optional Jolt Shape Casts.

**Vorgehen:** Gewählten Hybrid/CharacterVirtual-Backend-Pfad mit korrektem 3D-Capsule-Shape, echten Geometrie-Normalen und TOI ausbauen. Kein neuer allgemeiner GJK/EPA-Solver. Translation, initial-overlap, slope/backface/internal edge und Rotation über bewusst begrenzte Substeps; Fallback für Legacy ohne Jolt. Teilbewegungen begrenzen; TOI- und Displacement-Fehler messen.

- [ ] Analytische Capsule-vs-Box/OBB/convex/sphere/triangle Fixtures
- [ ] Schräge Decke, abgerundete Kante, dünne Geometrie, High-Speed und Moving Shape
- [ ] Initial-overlap und move-out eindeutig behandeln
- [ ] TOI finite/0..1, keine unzulässige Durchdringung, dokumentiertes Iterationsende
- [ ] Replay- und Backend-Parität auf Zielmaps; keine unvalidierte Default-Aktivierung

↳ [ENG · P0 · PHY-04 · Vollständige Capsule/Convex 3D Narrowphase und CCD integrieren](../tasks/PHY.md#eng-b35a6965)
Native Task mit vollständigem technischem Kontext, Unteraufgaben und echten dependsOnTaskIds.
Abnahme: Replay- und Backend-Parität auf Zielmaps; keine unvalidierte Default-Aktivierung

**Benötigt:** ENG · P0 · PHY-04 · PHY-P05 · Legacy vs. Hybrid vs. CharacterVirtual per Replay vergleichen · ENG · P0 · PHY-03 · Gemeinsame Ray-/Shape-/Overlap-Query-API mit Filter und Fehlerstatus schneiden · ENG · P0 · PHY-01 · Relative Sweeps auch bei stationären Charakteren absichern · ENG · P0 · PHY-01 · PHY-P01b · Collision-Toleranzen, TOI und begrenzte Recovery validieren

**Multi-Plane Sweep-and-Slide und bounded Contact Recovery stabilisieren** · `ENG` · **P0**

**Bestand:** CharacterSweeps.cpp: clipPlanes, erste zwei Ebenen als Crease, ≥3 Ebenen stop; CharacterController.cpp tiefster Depenetration-Kandidat je Iteration.

**Vorgehen:** Kleinen kinematischen Kontakt-Constraint-Solver evaluieren: zulässige Restbewegung gegen alle relevanten Normalen und jeweilige Oberflächengeschwindigkeit, keine künstliche Energie, definierte unlösbare Fälle. Geometrie-Padding und zeitliches TOI getrennt; Restpenetration, rejected displacement und recovery reason melden.

- [ ] Einzelplane, zwei/mehrere unabhängige und fast parallele Ebenen
- [ ] Winkel-/Crease- und Corner-Fixtures mit variierter Insertion Order
- [ ] Keine künstliche Energie bei statischen Flächen; bewegte Flächen separat
- [ ] Recovery-Budget, blockierte Situation und max iterations explizit melden
- [ ] Game Velocity Clipping und KCC-Output nicht doppelt anwenden

↳ [ENG · P0 · PHY-04 · Multi-Plane Sweep-and-Slide und bounded Contact Recovery stabilisieren](../tasks/PHY.md#eng-6e50306f)
Native Task mit vollständigem technischem Kontext, Unteraufgaben und echten dependsOnTaskIds.
Abnahme: Game Velocity Clipping und KCC-Output nicht doppelt anwenden

**Benötigt:** ENG · P0 · PHY-01 · PHY-P01a · Contact Keys, Manifold-Dedup und Sortierung härten · ENG · P0 · PHY-04 · Vollständige Capsule/Convex 3D Narrowphase und CCD integrieren · ENG · P0 · PHY-04 · Desired Motion / Resolved Collision als generischen Character-Vertrag schneiden

**Gate PHY-04:** Alle zugehörigen Prüfungen belegen, Legacy-Verhalten oder beabsichtigte Änderung dokumentieren und betroffene Consumer am exakten Pin validieren.

---

### PHY-05 · ⛰️ Ground, Steps & Supports

**Ziel:** Ground state, Step solver, Plattformen und Traversal.

↳ [NEM · P1 · Movement-Lab: Mantle, Slide, Rampen und Kamera](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/BASE.md#nem-f70610b7)
Bestehende gemeinsame Aufgabe wiederverwenden; Physics-Ergänzung und ursprünglicher Status bleiben im nativen Task erhalten.

**Ground State, Slope-Transitions und Shape-Cast Ground Snap vereinheitlichen** · `ENG` · **P0**

**Bestand:** CharacterController.cpp::resolveGroundSurfaces/canSnapToSurface; PhysicsSystem Grounding. Aktuell bool, SurfaceKind-Rollen und Ramp-Rise-abhängige Snap/Step-Erweiterung.

**Vorgehen:** Supported/Near/Steep/Edge/Airborne/Moving/Dynamic als klare Ground-Klassifikation; Up-Dot-Normal, zusätzliche Gameplay-Traversal-Flags. Downward Shape Cast im definierten Snap-Budget; Ground-Hysteresis, support feature, springende/absteigende Bewegung unterscheiden. Ramp-Momentum bleibt Movement-Policy.

- [ ] Flat↔Uphill↔Downhill, Ramp↔Ramp/Stair, Steep und Edge
- [ ] 47,2° Standardgrenze (cos 0,68) und alternative Profile prüfen
- [ ] Ground snap beendet keinen beabsichtigten Jump, kein Durchdringen eines Zwischenbodens
- [ ] Große Rampen mit vorhandener Rise-Regel gegen echte Shape Queries vergleichen
- [ ] Stable ground events, normals, snap distance und landing samples protokollieren

↳ [ENG · P0 · PHY-05 · Ground State, Slope-Transitions und Shape-Cast Ground Snap vereinheitlichen](../tasks/PHY.md#eng-ec1ebfae)
Native Task mit vollständigem technischem Kontext, Unteraufgaben und echten dependsOnTaskIds.
Abnahme: Stable ground events, normals, snap distance und landing samples protokollieren

**Benötigt:** ENG · P0 · PHY-04 · Vollständige Capsule/Convex 3D Narrowphase und CCD integrieren · ENG · P0 · PHY-04 · Multi-Plane Sweep-and-Slide und bounded Contact Recovery stabilisieren

**Up/Forward/Down-Step-Solver und Mesh-Internal-Edges prüfen** · `ENG` · **P0**

**Bestand:** CharacterSweeps.cpp::capsuleHasStepClearance/step branch; CharacterProbes.cpp; AST-05 Collision Cooker.

**Vorgehen:** Step als drei geprüfte Shape-Bewegungen (up, forward, down), nur mit ausreichender Clearance, Fortschritt und tragendem Boden; konkurrierenden Slide-Kandidaten vergleichen. Mesh seams/active edge, adjacency, welding/degenerate policy gemeinsam mit AST. Mantle/Vault Pfade aus generischen Probes bestätigen, Timing bleibt im Game.

- [ ] 32-cm-Curb, 42-cm-Step-Grenze, 1-m-Barrier und niedrige Decke
- [ ] Staircase vs. Ramp Proxy; visuelle/queryseitige Differenzen dokumentieren
- [ ] Triangle seams, T-junctions und scharfe Kanten testen
- [ ] Kein unerwünschtes Anheben in freiem Fall oder durch Decke
- [ ] Bestehende Mantle-Replays und Traversal-Lift/Forward-Verträge erhalten

↳ [ENG · P0 · PHY-05 · Up/Forward/Down-Step-Solver und Mesh-Internal-Edges prüfen](../tasks/PHY.md#eng-f096be1b)
Native Task mit vollständigem technischem Kontext, Unteraufgaben und echten dependsOnTaskIds.
Abnahme: Bestehende Mantle-Replays und Traversal-Lift/Forward-Verträge erhalten

**Benötigt:** ENG · P0 · PHY-05 · Ground State, Slope-Transitions und Shape-Cast Ground Snap vereinheitlichen · ENG · P0 · PHY-01 · PHY-P02b · Gemeinsame Stance- und Stand-up-Clearance implementieren · ENG · P1 · AST-05 · Collision-/Surface-Cook-Vertrag für Render, Physics und Server

**Moving-/Rotating-Support mit Start-/Target-Pose und lokalen Anchors** · `ENG` · **P0**

**Bestand:** StaticCollider center/velocity und advanceKinematicColliders; PhysicsSystem supportDisplacement/jump inheritance. PHYSICS_ADOPTION.md fordert End-of-Tick-Pose für Jolt Sync.

**Vorgehen:** Kinematic Motion Sample(start,target,linear,angular,dt) für einheitliche Tick-Ownership; Anchor in local support frame, Transformdelta und pointVelocity=v+ω×r. Carry, Support Lost, Jump Inheritance und blocked carry getrennt. KCC/solver/query snapshots zeitlich konsistent; Teleport und Crush definieren.

- [ ] Lineare Plattform längere Zeit ohne Drift, vertikaler Aufzug
- [ ] Rotierende Plattform mit verschiedenen lokalen Anchors
- [ ] Relative movement und Jump Inheritance bei Support-Wechsel
- [ ] Start/End-Tick-Parität in KCC und Jolt; genau ein Advance
- [ ] Prediction-taugliche Support-ID/Anchor/Velocity/Revision bereitstellen

↳ [ENG · P0 · PHY-05 · Moving-/Rotating-Support mit Start-/Target-Pose und lokalen Anchors](../tasks/PHY.md#eng-e4f9a8ba)
Native Task mit vollständigem technischem Kontext, Unteraufgaben und echten dependsOnTaskIds.
Abnahme: Prediction-taugliche Support-ID/Anchor/Velocity/Revision bereitstellen

**Benötigt:** ENG · P0 · PHY-02 · Collider Store, generative Handles und World-Revisionsverträge entwickeln · ENG · P0 · PHY-01 · Relative Sweeps auch bei stationären Charakteren absichern · ENG · P0 · PHY-05 · Ground State, Slope-Transitions und Shape-Cast Ground Snap vereinheitlichen · NEM · P0 · PHY-01 · PHY-P02a · dt und Support-Informationen durch Facility/Greybox reichen

**Gate PHY-05:** Alle zugehörigen Prüfungen belegen, Legacy-Verhalten oder beabsichtigte Änderung dokumentieren und betroffene Consumer am exakten Pin validieren.

---

### PHY-06 · ⚙️ Rigid Body Technology

**Ziel:** Jolt-Module, Dirty Sync, Shapes, Solver, Constraints und Policy.

**PHY-P06 · RigidBodyWorld in private Jolt-Module aufteilen** · `ENG` · **P1**

**Bestand:** RigidBodyWorld.cpp ~839 Zeilen: RuntimeLease, Shape creation, BroadLayers/PairFilter, Slot table, callbacks, synchronization, queries. cmake/Physics.cmake: gepinnter Jolt 5.6.0 default-off.

**Vorgehen:** Private Backend-Fassade mit JoltRuntime, JoltWorld, JoltShapes, JoltFilters, JoltQueries, JoltContactListener und klarer Ownership. Zuerst mechanischer Schnitt, dann Featurearbeit. Bestehende Public API, install targets, Version/ABI-Checks und ohne Jolt Build erhalten.

- [ ] Vorher/Nachher gleiche fixed-tick Fixtures, Handle Lifetime und Event-Ausgabe
- [ ] Installed SDK und Headless MSVC/Clang, optional Jolt an/aus
- [ ] Runtime lease und Destroy-Reihenfolge unverändert korrekt
- [ ] Keine öffentlichen JPH-Typen/Headers
- [ ] Kein semantischer Rewrite im modularen Refactor

↳ [ENG · P1 · PHY-06 · PHY-P06 · RigidBodyWorld in private Jolt-Module aufteilen](../tasks/PHY.md#eng-55df9e9e)
Native Task mit vollständigem technischem Kontext, Unteraufgaben und echten dependsOnTaskIds.
Abnahme: Kein semantischer Rewrite im modularen Refactor

**Benötigt:** ENG · P1 · KCC/Jolt/Sandbox-Regression prüfen · ENG · P0 · PHY-02 · Collider Store, generative Handles und World-Revisionsverträge entwickeln

**PHY-P07 · Dirty Static Sync, Native Shape Sharing und Batch Insert** · `ENG` · **P0**

**Bestand:** RigidBodyWorld::Impl::synchronize baut je Tick std::map aller kanonischen Quellen und prüft Änderungen. Keine unveränderten Recreates, aber O(N)-Verwaltung; create/remove bei Teilfehlern prüfen.

**Vorgehen:** Topology-/transform revision und explicit changes aus ColliderStore konsumieren; Shared Native Shapes, separate static/kinematic lifecycle (nicht bei Stillstand ständig motion type wechseln), Batch Body Insertion und konservative Wake Bounds. Staged preflight und fail-closed invalidation falls Native Update partiell fehlschlägt. Keine erneute Simulation bereits teilweise ausgeführter Ticks.

- [ ] Unveränderte Welt: 0 neue Shapes, 0 Full Static Sync im Hot Path
- [ ] Nur dirty Body aktualisieren; kinematische Pause erhält stabile Identität
- [ ] Batch Load mit duplicate IDs, capacities und Teilfehlern
- [ ] Native Handles bei Shape change/remove korrekt invalidieren
- [ ] P95/P99 Sync-/Load-Kosten, Memory und aktive Bodies vor/nach messen

↳ [ENG · P0 · PHY-06 · PHY-P07 · Dirty Static Sync, Native Shape Sharing und Batch Insert](../tasks/PHY.md#eng-8c05be0c)
Native Task mit vollständigem technischem Kontext, Unteraufgaben und echten dependsOnTaskIds.
Abnahme: P95/P99 Sync-/Load-Kosten, Memory und aktive Bodies vor/nach messen

**Benötigt:** ENG · P1 · PHY-06 · PHY-P06 · RigidBodyWorld in private Jolt-Module aufteilen · ENG · P0 · PHY-02 · Collider Store, generative Handles und World-Revisionsverträge entwickeln · ENG · P0 · PHY-00 · Query- und Tick-Kosten im echten KCC/6v6 messen

**Convex-, Compound-, Static-Mesh- und Heightfield-Shapes über Jolt anbinden** · `ENG` · **P1**

**Bestand:** RigidBodyShape öffentlich Box/Sphere/Capsule; Ramp-Wedges intern. AST-05 besitzt generischen Cook-Vertrag; PHY implementiert Physics-Backend-Shape-Erstellung und Runtime.

**Vorgehen:** Immutable Shape Registry, local transforms/shape offsets, COM, valid positive scale, mass/inertia, triangle material/feature IDs und backend-compatible cooked payload. Dynamische Körper nur geeignete convex/compound Shapes; static triangles/heightfields für World. Native active-edge/mesh settings evaluieren; separate geometry/render data.

- [ ] Convex/compound Shapes in KCC/queries/RigidBody-World prüfen
- [ ] Arbitrary orientation und transform roundtrip; COM-Koordinaten
- [ ] Static triangles/heightfield: backfaces, seams, surface IDs
- [ ] Shared Shapes und Memory/Dedup nachweisen
- [ ] Nicht unterstützte Shapes/Motion-Kombinationen vor World-Mutation ablehnen

↳ [ENG · P1 · PHY-06 · Convex-, Compound-, Static-Mesh- und Heightfield-Shapes über Jolt anbinden](../tasks/PHY.md#eng-a57e9fcc)
Native Task mit vollständigem technischem Kontext, Unteraufgaben und echten dependsOnTaskIds.
Abnahme: Nicht unterstützte Shapes/Motion-Kombinationen vor World-Mutation ablehnen

**Benötigt:** ENG · P1 · PHY-06 · PHY-P06 · RigidBodyWorld in private Jolt-Module aufteilen · ENG · P0 · PHY-02 · Collider Store, generative Handles und World-Revisionsverträge entwickeln · ENG · P1 · AST-05 · Collision-/Surface-Cook-Vertrag für Render, Physics und Server · ENG · P0 · PHY-03 · Gemeinsame Ray-/Shape-/Overlap-Query-API mit Filter und Fehlerstatus schneiden

**Solver Profiles, Sleeping, CCD-Kosten und Body-Budgets festlegen** · `ENG` · **P1**

**Bestand:** RigidBodyWorldConfig: 60 Hz, default 512/max 8192 Bodies, contactSlop 5 mm, 8 MiB TempAllocator mit Malloc-Fallback; Update(dt,1,...).

**Vorgehen:** Versionierte Profile Competitive/General/Cosmetic/Preview für collision steps, velocity-/position solver iterations, slop, CCD, damping/sleep, contact capacities und temp memory, nur soweit Jolt-Version unterstützt. Stacking, warmstart, islands und rotation-induced collision benchmarken. Kein eigener Rigid Solver. Kritische vs kosmetische Body caps.

- [ ] Stacks und ruhende Kontaktstabilität mit vorhandenen 2,5-cm Assertions
- [ ] CCD vorhandener 500-m/s-Sphere-Test + dünne/rotierende Formen
- [ ] Island size, active/sleeping, body-pairs, solver/collision steps und Temp Allocator Fallback messen
- [ ] Invalid/overflow → eindeutiger failure state, kein Retry eines teilweise avancierten Ticks
- [ ] Profile/FP-Settings exakt versionieren und Headless/Installed SDK validieren

↳ [ENG · P1 · PHY-06 · Solver Profiles, Sleeping, CCD-Kosten und Body-Budgets festlegen](../tasks/PHY.md#eng-2d281f79)
Native Task mit vollständigem technischem Kontext, Unteraufgaben und echten dependsOnTaskIds.
Abnahme: Profile/FP-Settings exakt versionieren und Headless/Installed SDK validieren

**Benötigt:** ENG · P1 · PHY-06 · PHY-P06 · RigidBodyWorld in private Jolt-Module aufteilen · ENG · P0 · PHY-06 · PHY-P07 · Dirty Static Sync, Native Shape Sharing und Batch Insert · ENG · P1 · PHY-06 · Convex-, Compound-, Static-Mesh- und Heightfield-Shapes über Jolt anbinden

**Constraint Registry, Fixed/Hinge/Slider und Joint-Lifecycle pilotieren** · `ENG` · **P1**

**Bestand:** RigidBodyWorld API bietet bislang keine allgemeinen Constraint-Handles. Spätere Türen/Plattformen brauchen einfache Mechanismen.

**Vorgehen:** Backend-neutrale joint definitions mit owner/body handles, local anchors/axes, limits, motors, force caps, damping und generation; Fixed/Hinge/Slider zuerst. Ball/socket, spring/6DOF, break events später bedarfsabhängig. Jolt-Adapter nutzt vorhandene Solver-Technik. Entfernte Body-/Constraint-Abhängigkeiten transaktional pflegen.

- [ ] Fixed/Hinge/Slider-Fixtures mit Grenzwerten, Motors und body removal
- [ ] Stale/foreign handles und invalid anchors/limits abweisen
- [ ] Stable tick events und snapshot-relevante state versionieren
- [ ] Solver costs und constraints count erfassen
- [ ] Studio-Authoring nur nach öffentlichem API-Vertrag; kein Fahrzeug-/Ragdoll-Rewrite

↳ [ENG · P1 · PHY-06 · Constraint Registry, Fixed/Hinge/Slider und Joint-Lifecycle pilotieren](../tasks/PHY.md#eng-8f09cbc1)
Native Task mit vollständigem technischem Kontext, Unteraufgaben und echten dependsOnTaskIds.
Abnahme: Studio-Authoring nur nach öffentlichem API-Vertrag; kein Fahrzeug-/Ragdoll-Rewrite

**Benötigt:** ENG · P1 · PHY-06 · Solver Profiles, Sleeping, CCD-Kosten und Body-Budgets festlegen · ENG · P0 · PHY-02 · Collider Store, generative Handles und World-Revisionsverträge entwickeln

**Character-/Dynamic-Body- und Character-Pair-Policies definieren** · `ENG` · **P1**

**Bestand:** DevRangeRigidBodies.cpp: kinematische Player-Proxy schiebt Props einseitig; MatchArena simuliert Characters gegen statische World; gegenseitige Blockierung nicht nachgewiesen.

**Vorgehen:** Konfigurierbare Policy Disabled/Soft/Team/Hard für Character-Pairs; Kinematic Support, critical props und decorative props trennen. Start-of-tick shared snapshot für gleichzeitige gewünschte Bewegungen; deterministische paarweise Auflösung nur wenn Gameplay diese aktiviert. One-way-Proxy als sichere Baseline; keine unkontrollierten Solver-Impulse in Motor.

- [ ] One-way-Proxy-Replays bleiben unverändert
- [ ] Kritische/visuelle Props getrennt; server-only Authority
- [ ] Gleichzeitige Character-Pair-Fixture bei umgekehrter Update-Reihenfolge
- [ ] Support durch Dynamic Bodies nur nach expliziter Policy
- [ ] Owner-Entscheidung zu Player Collision im MOV/Gameplay-Audit dokumentieren

↳ [ENG · P1 · PHY-06 · Character-/Dynamic-Body- und Character-Pair-Policies definieren](../tasks/PHY.md#eng-d91b1305)
Native Task mit vollständigem technischem Kontext, Unteraufgaben und echten dependsOnTaskIds.
Abnahme: Owner-Entscheidung zu Player Collision im MOV/Gameplay-Audit dokumentieren

**Benötigt:** ENG · P0 · PHY-04 · Desired Motion / Resolved Collision als generischen Character-Vertrag schneiden · ENG · P0 · PHY-05 · Moving-/Rotating-Support mit Start-/Target-Pose und lokalen Anchors · ENG · P1 · PHY-06 · Solver Profiles, Sleeping, CCD-Kosten und Body-Budgets festlegen

**Gate PHY-06:** Alle zugehörigen Prüfungen belegen, Legacy-Verhalten oder beabsichtigte Änderung dokumentieren und betroffene Consumer am exakten Pin validieren.

---

### PHY-07 · 🧊 Materials, Sensors & Events

**Ziel:** Filter/SurfaceType, swept trigger und bestätigte Events.

↳ [ENG · P1 · AST-05 · Material-/Shader-Asset-Cook und Surface-Type-Referenzen definieren](../tasks/AST.md#eng-89dd22b8)
Bestehende gemeinsame Aufgabe wiederverwenden; Physics-Ergänzung und ursprünglicher Status bleiben im nativen Task erhalten.

**Collision Channels und symmetrische Pair-/Query-Filter vereinheitlichen** · `ENG` · **P0**

**Bestand:** RigidBodyFilter: 8 categories / 8-bit mask, PairFilter beidseitig; KCC nutzt blocksMovement/SurfaceKind; Greybox überspringt nonblocking primitives.

**Vorgehen:** Logische Channel/Response-Policy (WorldStatic/Dynamic, Character, Hitbox, Support, Trigger, Camera, Visibility, Traversal, etc.) unabhängig vom nativen Jolt Layer Layout. Simulationspaare symmetrisch, Query-Masks separat, entity/subshape/ignored owner Filter vor Narrowphase. Block/Overlap/Ignore und Sensor-Semantik klar; keine implizite Erweiterung von Gameplay-Regeln.

- [ ] Matrix-Paarprüfungen, symmetrische masks, self-filter, sensor inclusion
- [ ] Query-only shapes nicht als physical blockers nutzen
- [ ] Nicht blockierende Zonen im World Loader bewusst erhalten
- [ ] Backend mapping und Layer capacity validieren
- [ ] Legacy no-Jolt Filterparität und Studio-Matrix roundtrip

↳ [ENG · P0 · PHY-07 · Collision Channels und symmetrische Pair-/Query-Filter vereinheitlichen](../tasks/PHY.md#eng-60dca437)
Native Task mit vollständigem technischem Kontext, Unteraufgaben und echten dependsOnTaskIds.
Abnahme: Legacy no-Jolt Filterparität und Studio-Matrix roundtrip

**Benötigt:** ENG · P0 · PHY-03 · Gemeinsame Ray-/Shape-/Overlap-Query-API mit Filter und Fehlerstatus schneiden · ENG · P0 · PHY-02 · Collider Store, generative Handles und World-Revisionsverträge entwickeln

**Physics Material Registry und Surface Response aus AST anbinden** · `ENG` · **P1**

**Bestand:** PhysicsSystem.cpp::surfaceResponseFor(SurfaceKind); RigidBodyDesc friction/restitution + materialId/surfaceId ohne automatische Tag→Coefficient-Policy; AST-05 Surface-Type- und Materialvertrag vorhanden.

**Vorgehen:** Generische PhysicsMaterial (friction/restitution/damping/combine) getrennt von CharacterSurfaceResponse (speed/acceleration/traction/friction) und Traversal Flags. SurfaceType referenziert RND Material, Physics, Footstep/Impact/Decal/FX. Geometrischer Shape und Walkable-Normalen unabhängig von Tags. Jolt combine functions kontrolliert abbilden; keine realweltlichen Koeffizienten pauschal behaupten.

- [ ] Beton/Eis/Schnee/Metall/Schlamm als abstimmbare Presets
- [ ] Surface change liefert IDs und bestätigte Contact Data an Audio/FX
- [ ] Unveränderte Render-Materialänderung ändert Physics nicht implizit
- [ ] Pair-combine und Movement Response getrennt testen
- [ ] RND/AST gemeinsam genutzte Surface-IDs, serialisierte Physics Revision

↳ [ENG · P1 · PHY-07 · Physics Material Registry und Surface Response aus AST anbinden](../tasks/PHY.md#eng-df81c9b9)
Native Task mit vollständigem technischem Kontext, Unteraufgaben und echten dependsOnTaskIds.
Abnahme: RND/AST gemeinsam genutzte Surface-IDs, serialisierte Physics Revision

**Benötigt:** ENG · P0 · PHY-07 · Collision Channels und symmetrische Pair-/Query-Filter vereinheitlichen · ENG · P1 · AST-05 · Material-/Shader-Asset-Cook und Surface-Type-Referenzen definieren · ENG · P1 · AST-05 · Collision-/Surface-Cook-Vertrag für Render, Physics und Server

**PHY-P08 · Swept Trigger, Occupancy und kritische Event-Pfade entwickeln** · `ENG` · **P0**

**Bestand:** RigidBodyWorld::capture/extract pre-solve, active kinematic sensors only, diskrete sampled occupancy; vollständige Durchquerung kann fehlen. Greybox nonblocking Shapes bisher übersprungen.

**Vorgehen:** Separaten swept trigger path für relevante Motion mit Enter/Stay/Exit/PassThrough, stabiler pair/subshape identity, Tick/TOI. Unterschied zwischen pre-solve geometrischem Kontakt und bestätigtem Event klar. Bounded Gameplay/Cosmetic Queues, explicit overflow, stale exit IDs und removal/reset sauber. Keine Gameplay-Schlüsse aus nicht vorhandenem solved impulse.

- [ ] Thin trigger vollständige Durchquerung in einem Tick, auch stationärer Actor/moving volume
- [ ] Sleeping overlap, enter/stay/exit, remove/recreate, reset, filters
- [ ] Event coalescing und canonical order; keine doppelte Enter/Exit
- [ ] Capacity overflow explizit, kein unvollständiges kritisches Event-Paket als Erfolg
- [ ] Native diskrete Sensors bleiben kompatibel; Shot/Gameplay-Policy im Consumer

↳ [ENG · P0 · PHY-07 · PHY-P08 · Swept Trigger, Occupancy und kritische Event-Pfade entwickeln](../tasks/PHY.md#eng-efb07906)
Native Task mit vollständigem technischem Kontext, Unteraufgaben und echten dependsOnTaskIds.
Abnahme: Native diskrete Sensors bleiben kompatibel; Shot/Gameplay-Policy im Consumer

**Benötigt:** ENG · P0 · PHY-07 · Collision Channels und symmetrische Pair-/Query-Filter vereinheitlichen · ENG · P0 · PHY-01 · Relative Sweeps auch bei stationären Charakteren absichern · ENG · P0 · PHY-03 · Gemeinsame Ray-/Shape-/Overlap-Query-API mit Filter und Fehlerstatus schneiden

**Gate PHY-07:** Alle zugehörigen Prüfungen belegen, Legacy-Verhalten oder beabsichtigte Änderung dokumentieren und betroffene Consumer am exakten Pin validieren.

---

### PHY-08 · ⚡ Physics Performance

**Ziel:** Scratch, Threads, Job-System, Fixed Tick/Substeps.

**Physics Hot Data, Query Scratch und Batch-Queries benchmarken** · `ENG` · **P1**

**Bestand:** CharacterContact Strings/Vectors, linear findPrimitive/Collider-ID-Lookup und mehrfacher Resolve/Probe. RigidBody Queries erzeugen Shapes und temporäre Collectors.

**Vorgehen:** Stable numeric IDs/handles und cold debug labels trennen, hot bounds/transform/flags Layout evaluieren (AoS/SoA, SIMD nur messen). Wiederverwendbare per-worker scratch, small manifolds, prepared shape handles und batch query API. Wiederholte Resolves/Probes nur bei nachweisbar identischen Semantiken zusammenfassen.

- [ ] Allocations pro query/tick messen und Hot-Path-Ziel definieren
- [ ] Batch vs Einzelqueries gleicher Tick/Revision und gleiche Ergebnisse
- [ ] Candidate/Contact Buffers unter Overflow und Memory Pressure prüfen
- [ ] AoS/SoA/SIMD Baseline vergleichen, keine Plattformparität verlieren
- [ ] P95/P99 Query und 6v6 CPU-Zeit messen

↳ [ENG · P1 · PHY-08 · Physics Hot Data, Query Scratch und Batch-Queries benchmarken](../tasks/PHY.md#eng-5fbcd0c4)
Native Task mit vollständigem technischem Kontext, Unteraufgaben und echten dependsOnTaskIds.
Abnahme: P95/P99 Query und 6v6 CPU-Zeit messen

**Benötigt:** ENG · P0 · PHY-00 · Query- und Tick-Kosten im echten KCC/6v6 messen · ENG · P0 · PHY-03 · PHY-P04 · Static BVH vs. Jolt Broadphase an Legacy-KCC benchmarken · ENG · P0 · PHY-04 · Multi-Plane Sweep-and-Slide und bounded Contact Recovery stabilisieren · ENG · P0 · PHY-06 · PHY-P07 · Dirty Static Sync, Native Shape Sharing und Batch Insert

**PHY-P09 · Thread-sichere Jolt Contact Capture und Job-System-Integration** · `ENG` · **P1**

**Bestand:** RigidBodyWorld.cpp:316–390 rawCount/rawContacts/captureOverflow ausdrücklich SingleThreaded; jobs=JobSystemSingleThreaded. Temp allocator 8 MiB + fallback.

**Vorgehen:** Vor Threadpool-Wechsel bounded thread-local oder atomisch reservierte Contact Collector Slots, keine Locks/Allocation/Game callbacks in native callbacks. Canonical merge nach Update. Jolt Worker an zukünftiges gemeinsames Engine Job System anbinden; bis dahin begrenzte Test-Worker und Single-Thread-Fallback. World mutation nur am Tick barrier.

- [ ] TSan/Race-Tests wo verfügbar, parallele Callback-Bursts und Overflow
- [ ] Canonical event sequence und same-build repeats bei 1/2/4 Workers
- [ ] Job-Lifetime, Shutdown und World Reset mit laufenden Jobs
- [ ] Physic/Render/Asset CPU-Core-Oversubscription messen
- [ ] Entscheidung über Jobzahl anhand P99 Tick und realem CPU-Budget

↳ [ENG · P1 · PHY-08 · PHY-P09 · Thread-sichere Jolt Contact Capture und Job-System-Integration](../tasks/PHY.md#eng-ad0bb793)
Native Task mit vollständigem technischem Kontext, Unteraufgaben und echten dependsOnTaskIds.
Abnahme: Entscheidung über Jobzahl anhand P99 Tick und realem CPU-Budget

**Benötigt:** ENG · P1 · PHY-06 · PHY-P06 · RigidBodyWorld in private Jolt-Module aufteilen · ENG · P0 · PHY-07 · PHY-P08 · Swept Trigger, Occupancy und kritische Event-Pfade entwickeln · ENG · P1 · PHY-08 · Physics Hot Data, Query Scratch und Batch-Queries benchmarken · ENG · P1 · PHY-06 · Solver Profiles, Sleeping, CCD-Kosten und Body-Budgets festlegen

**Fixed-Tick-, Substep- und Physics-Snapshot-Scheduler evaluieren** · `ENG` · **P1**

**Bestand:** PhysicsStepConfig default 1/60s maxSubsteps 4; RigidBodyWorld rejects skipped/duplicate ticks; Nemisis FacilityMatch.cpp 60 Hz. 165 Render-FPS getrennt.

**Vorgehen:** Phasen für validated commands, start pose, kinematic targets, Character Query, Rigid Solver, confirmed events und published state. 60 Hz Baseline erhalten, 120/128 Hz bench; substep policy deterministisch und nicht von Renderzeit abhängig. Begrenztes catch-up, fail-state statt double step, Server/Client CPU-Headroom.

- [ ] 60/120/128-Hz workload, P95/P99 tick costs und backlog erfassen
- [ ] Duplicate/skipped tick und overload/catchup policy testen
- [ ] Gleiche Inputs bei unterschiedlichen Render-Hz; keine Framerate-abhängigen Physics-Regeln
- [ ] Rigid substeps und Netzwerk-/Render-Snapshot Rate getrennt
- [ ] Vor Tickrate-Wechsel komplettes Match-/Network-Budget und Owner-Gate

↳ [ENG · P1 · PHY-08 · Fixed-Tick-, Substep- und Physics-Snapshot-Scheduler evaluieren](../tasks/PHY.md#eng-1986e358)
Native Task mit vollständigem technischem Kontext, Unteraufgaben und echten dependsOnTaskIds.
Abnahme: Vor Tickrate-Wechsel komplettes Match-/Network-Budget und Owner-Gate

**Benötigt:** ENG · P0 · PHY-00 · Query- und Tick-Kosten im echten KCC/6v6 messen · ENG · P0 · PHY-05 · Moving-/Rotating-Support mit Start-/Target-Pose und lokalen Anchors · ENG · P1 · PHY-06 · Solver Profiles, Sleeping, CCD-Kosten und Body-Budgets festlegen · ENG · P1 · PHY-08 · PHY-P09 · Thread-sichere Jolt Contact Capture und Job-System-Integration

**Gate PHY-08:** Alle zugehörigen Prüfungen belegen, Legacy-Verhalten oder beabsichtigte Änderung dokumentieren und betroffene Consumer am exakten Pin validieren.

---

### PHY-09 · 🧬 Prediction & Query History

**Ziel:** Canonical Physics State, geometrische History, Consumer.

↳ [ENG · P1 · AST-05 · Skeleton-/Animation-Assets separat cooken und Kompression prüfen](../tasks/AST.md#eng-5060b20d)
Bestehende gemeinsame Aufgabe wiederverwenden; Physics-Ergänzung und ursprünglicher Status bleiben im nativen Task erhalten.

↳ [NEM · P0 · Reproduzierbaren vollständigen Match-Test erstellen/prüfen](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/BASE.md#nem-7893fa02)
Bestehende gemeinsame Aufgabe wiederverwenden; Physics-Ergänzung und ursprünglicher Status bleiben im nativen Task erhalten.

**Canonical Physics State, deterministische Hashes und historische Query-Snapshots** · `ENG` · **P0**

**Bestand:** PhysicsSystem hashCharacterMotorState und CharacterContacts quantisieren ×10000; MatchArena history speichert feet/yaw/heightScale/spawn/alive, statische World; keine vollständige dynamische History.

**Vorgehen:** State schema: feet/velocity/stance/shape, Ground/Support ID/anchor/pointVelocity, world/collision revision, tick, Motor-Timer-Vertrag. Stable canonical serialize und quantized hash als Diagnose (nicht bitgenauer Beweis). Read-only historische dynamische Collider Snapshot-API, keine Mutation der laufenden World. Same-build und cross-platform FP profile; nur kritische state prediction.

- [ ] Replay mit vertauschter insertion order, Windows/Linux MSVC/Clang, FP settings
- [ ] State Hash plus numerische Delta-/Kontakt-/Event-Protokolle
- [ ] History invalidation bei world revision/respawn/teleport, tick mismatch als Fehler
- [ ] Kritische dynamische Objekte getrennt von kosmetischen Props; read-only history
- [ ] Keine Solver-ID oder raw pointer serialisieren; Netcode regelt Rewind-/Authority-Policy

↳ [ENG · P0 · PHY-09 · Canonical Physics State, deterministische Hashes und historische Query-Snapshots](../tasks/PHY.md#eng-146543f4)
Native Task mit vollständigem technischem Kontext, Unteraufgaben und echten dependsOnTaskIds.
Abnahme: Keine Solver-ID oder raw pointer serialisieren; Netcode regelt Rewind-/Authority-Policy

**Benötigt:** ENG · P0 · PHY-01 · PHY-P01a · Contact Keys, Manifold-Dedup und Sortierung härten · ENG · P0 · PHY-04 · Desired Motion / Resolved Collision als generischen Character-Vertrag schneiden · ENG · P0 · PHY-05 · Moving-/Rotating-Support mit Start-/Target-Pose und lokalen Anchors · ENG · P0 · PHY-03 · PHY-P03 · Kanonische statische Query-Geometrie für Movement und virtuelle Trefferprüfungen · ENG · P1 · PHY-08 · Fixed-Tick-, Substep- und Physics-Snapshot-Scheduler evaluieren

**Historischen Hitbox-Asset-/Physics-Pose-Vertrag vorbereiten** · `ENG` · **P1**

**Bestand:** MatchRules.hpp HitPose speichert feet/yaw/heightScale/spawn/alive; AST-05 Skeleton/Animation und Collision-IDs vorhanden. Visuelle Pose nicht vollständig historisiert.

**Vorgehen:** Typisierte virtuelle Hitbox-Ressource mit stabilen Skeleton-/Bone-/Subshape-IDs, revisionsgebundene autoritative Pose und Query-Layer getrennt von Movement Capsule sowie Render LOD. API liefert reine geometrische Hit-/Miss-Resultate und historische Snapshot-ID. Game besitzt Schadens-/Match- und Lag-Compensation-Regeln; keine unkontrollierte Cosmetic-Pose-Wirkung.

- [ ] Skeleton-/Hitbox-Revision kompatibel prüfen, missing bone Fehler
- [ ] Pose/stance und Render-LOD-Wechsel mit statischen Test-Fixtures
- [ ] Historische Query ohne Live-World-Mutation; getrennte Character Capsule
- [ ] Debug overlay für bestätigte Physics-Pose, keine erfundenen Accuracy-Werte
- [ ] Schnittstellen-Gate zu Animation und NET-Analyse, kein neuer Netcode-Scope

↳ [ENG · P1 · PHY-09 · Historischen Hitbox-Asset-/Physics-Pose-Vertrag vorbereiten](../tasks/PHY.md#eng-87e1a6ed)
Native Task mit vollständigem technischem Kontext, Unteraufgaben und echten dependsOnTaskIds.
Abnahme: Schnittstellen-Gate zu Animation und NET-Analyse, kein neuer Netcode-Scope

**Benötigt:** ENG · P0 · PHY-09 · Canonical Physics State, deterministische Hashes und historische Query-Snapshots · ENG · P1 · AST-05 · Skeleton-/Animation-Assets separat cooken und Kompression prüfen · ENG · P1 · AST-05 · Collision-/Surface-Cook-Vertrag für Render, Physics und Server · ENG · P0 · PHY-07 · Collision Channels und symmetrische Pair-/Query-Filter vereinheitlichen

**PHY-P03 Consumer · Range/Match auf gemeinsame World Queries migrieren** · `NEM` · **P0**

**Bestand:** MatchRules.cpp::resolveShot, DevTargetRange.cpp::traceDevRangeShot, PrivateMatch.cpp, GreyboxCollision. Aktuell static AABB Occlusion vs Ramp-/Box-KCC; Match 60 Hz, 12 Rewind-Ticks.

**Vorgehen:** Gemeinsamen statischen Query-Vertrag aus PHY-P03 konsumieren; zunächst dual trace in QA, keine stillen Änderungen von Hit-/Miss-Semantik. Range, Bot-Sichtprüfung und Match-Consumer konsistent auf kanonische Collision Revision. Historische dynamische Query später über PHY-09, Gameplay- und Zeit-/Netzwerkpolitik in NET separat.

- [ ] Rampen-/OBB-/Öffnungs-Fixtures: Legacy vs kanonisches Query-Ergebnis dokumentieren
- [ ] Gültiger Query-Fehler nicht als freie Sicht/Miss behandeln
- [ ] FacilityMatch und PrivateMatch verwenden denselben statischen Collision-Stand
- [ ] 2 reale Clients und 6v6 Replay/Range Tests am exakten Pin
- [ ] Keine Änderung der Match-Regeln oder Rewind-Fenster ohne NET-/Owner-Gate

↳ [NEM · P0 · PHY-09 · PHY-P03 Consumer · Range/Match auf gemeinsame World Queries migrieren](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/PHY.md#nem-f82fb27b)
Native Task mit vollständigem technischem Kontext, Unteraufgaben und echten dependsOnTaskIds.
Abnahme: Keine Änderung der Match-Regeln oder Rewind-Fenster ohne NET-/Owner-Gate

**Benötigt:** ENG · P0 · PHY-03 · PHY-P03 · Kanonische statische Query-Geometrie für Movement und virtuelle Trefferprüfungen · ENG · P0 · PHY-07 · Collision Channels und symmetrische Pair-/Query-Filter vereinheitlichen · HQ · P0 · Revisionsregister vor Consumer-Test aktualisieren

**Gate PHY-09:** Alle zugehörigen Prüfungen belegen, Legacy-Verhalten oder beabsichtigte Änderung dokumentieren und betroffene Consumer am exakten Pin validieren.

---

### PHY-10 · 🗺️ World & Studio

**Ziel:** AST Cook-Consumer und native Physics-Authoring-Integration.

↳ [ENG · P0 · AST-06 · Versionierte Asset-Packages und Client-/Server-Closure pilotieren](../tasks/AST.md#eng-adb82a30)
Bestehende gemeinsame Aufgabe wiederverwenden; Physics-Ergänzung und ursprünglicher Status bleiben im nativen Task erhalten.

↳ [NEM · P1 · Nysa-3 Authoring-Roundtrip am Consumer prüfen](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/BASE.md#nem-49af50ae)
Bestehende gemeinsame Aufgabe wiederverwenden; Physics-Ergänzung und ursprünglicher Status bleiben im nativen Task erhalten.

↳ [STU · P0 · #128 Mesh-Box-Kollision am Kandidaten prüfen](../../studio/tasks/BASE.md#stu-a7d8fd76)
Bestehende gemeinsame Aufgabe wiederverwenden; Physics-Ergänzung und ursprünglicher Status bleiben im nativen Task erhalten.

↳ [STU · P2 · RND-08 · Renderer-Diagnostik und Authoring in bestehende Studio-Views integrieren](../../studio/tasks/RND.md#stu-e064ae8e)
Bestehende gemeinsame Aufgabe wiederverwenden; Physics-Ergänzung und ursprünglicher Status bleiben im nativen Task erhalten.

**PHY-P10a · Cooked Collision Shapes laden und World/Server anbinden** · `ENG` · **P1**

**Bestand:** AST-05 Collision-/Surface-Cook-Vertrag und AST-06 Client/Server Closure vorhanden. AuthoredCollision.cpp erlaubt explizite Box-Proxies, orthogonal/yaw, 1..256 proxies; aktueller Game authored mesh path dekorativ.

**Vorgehen:** Bestehenden AST-Cooker als Producer nutzen (kein zweiter Cooker). Backend-spezifische Shape/BVH-/Mass/Inertia-Preparation im Physics Adapter, versionierter Collider/shape/subshape/surface contract, bounds, positive scale, canonical transforms. Server-only collision package vollständig vor Match, revision/hash unabhängig vom Render Streaming.

- [ ] Box/compound/convex/static mesh/heightfield je unterstütztem Profil
- [ ] Editor-Cook → Engine Load → kanonische Collider-IDs/Transforms/Query Geometry
- [ ] Client/Server collision hash kompatibel, fehlende kritische Daten blockieren Match
- [ ] Render LOD/Texture eviction ändert keine autoritative Collision
- [ ] Explizite Proxies, no-collision Deko und invalid/pitch-roll Fälle sauber melden

↳ [ENG · P1 · PHY-10 · PHY-P10a · Cooked Collision Shapes laden und World/Server anbinden](../tasks/PHY.md#eng-f1fec137)
Native Task mit vollständigem technischem Kontext, Unteraufgaben und echten dependsOnTaskIds.
Abnahme: Explizite Proxies, no-collision Deko und invalid/pitch-roll Fälle sauber melden

**Benötigt:** ENG · P1 · AST-05 · Collision-/Surface-Cook-Vertrag für Render, Physics und Server · ENG · P0 · AST-06 · Versionierte Asset-Packages und Client-/Server-Closure pilotieren · ENG · P1 · PHY-06 · Convex-, Compound-, Static-Mesh- und Heightfield-Shapes über Jolt anbinden · ENG · P0 · PHY-07 · Collision Channels und symmetrische Pair-/Query-Filter vereinheitlichen · ENG · P0 · PHY-06 · PHY-P07 · Dirty Static Sync, Native Shape Sharing und Batch Insert

**Authored Collision Proxy Roundtrip und gemeinsamen Facility-Motor integrieren** · `NEM` · **P0**

**Bestand:** AuthoredWorld.cpp behandelt WorldMeshInstance als dekorativ; buildGreyboxPhysicsWorld filtert blocksMovement; GreyboxPrimitive ohne allgemeine Shape-Rotation. DevRange proxy feste stehende Höhe.

**Vorgehen:** Game konsumiert gekochte Collider/Query Assets aus Engine und authored world; keine automatische unsichtbare Kollision für Deko. Spawn Clearance über echte Query. Gemeinsame Engine Stance/Support/ResolvedMotion schrittweise in FacilityMotor, GameApp/MatchArena/Prediction. Stance-aware Proxy nur nach Vertrag; alte World JSON kompatibel halten.

- [ ] Nysa/Helion authored map mit explizitem Proxy, Wand/Öffnung, Rotationen
- [ ] Deko bleibt ohne Collision, Fehler bei fehlender kritischer Collision
- [ ] Spawn/standing/crouch/slide/mantle und moving support im Game prüfen
- [ ] Engine/Game/Studio IDs, collider hash und transforms identisch
- [ ] Kein voreiliger Produktionspin-Wechsel; bestehender Nysa-Roundtrip bleibt Acceptance

↳ [NEM · P0 · PHY-10 · Authored Collision Proxy Roundtrip und gemeinsamen Facility-Motor integrieren](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/PHY.md#nem-2383a676)
Native Task mit vollständigem technischem Kontext, Unteraufgaben und echten dependsOnTaskIds.
Abnahme: Kein voreiliger Produktionspin-Wechsel; bestehender Nysa-Roundtrip bleibt Acceptance

**Benötigt:** ENG · P1 · PHY-10 · PHY-P10a · Cooked Collision Shapes laden und World/Server anbinden · ENG · P0 · PHY-04 · Desired Motion / Resolved Collision als generischen Character-Vertrag schneiden · ENG · P0 · PHY-05 · Moving-/Rotating-Support mit Start-/Target-Pose und lokalen Anchors · ENG · P0 · PHY-01 · PHY-P02b · Gemeinsame Stance- und Stand-up-Clearance implementieren · NEM · P0 · PHY-09 · PHY-P03 Consumer · Range/Match auf gemeinsame World Queries migrieren · NEM · P1 · Nysa-3 Authoring-Roundtrip am Consumer prüfen

**PHY-P10b · Physics Inspector, Collision Authoring und Debug Draw in vorhandene Views integrieren** · `STU` · **P1**

**Bestand:** tools/world_editor, bestehende #128 Mesh-Box-/Grip-Kandidat-Aufgabe und RND-08 Diagnostics. Keine neue Workspace-Tab-Hierarchie erzwingen.

**Vorgehen:** Bestehende World/Character/Diagnostics/Content-Views erweitern: Collider/Compound/Convex/Mesh, Surface Types, Query Matrix, trigger/joint inspector, Capsule Profiles/clearance, support/step/sweep/normal/penetration overlays, native serialisierte edits/undo, real engine physics preview. Generische PhysicsDebugDraw extrahiert Daten, Renderer visualisiert ohne Vulkan-Abhängigkeit in Physics. Keine Mockmetriken.

- [ ] Collider Create/Edit/Undo/Redo/Save/Open und versionierte Schema-Migration
- [ ] Shape/rotation/scale, layer/response/material, character profile prüfen
- [ ] Debug draw aus echten Queries, Tick/Revision sichtbar, keine Mockdaten
- [ ] Studio/Game/Server dieselben Collision Assets; #128-Gate nicht als erledigt markieren
- [ ] Native HiDPI/Owner-/Roundtrip und Headless Contract Tests getrennt

↳ [STU · P1 · PHY-10 · PHY-P10b · Physics Inspector, Collision Authoring und Debug Draw in vorhandene Views integrieren](../../studio/tasks/PHY.md#stu-f1c84b48)
Native Task mit vollständigem technischem Kontext, Unteraufgaben und echten dependsOnTaskIds.
Abnahme: Native HiDPI/Owner-/Roundtrip und Headless Contract Tests getrennt

**Benötigt:** ENG · P1 · PHY-10 · PHY-P10a · Cooked Collision Shapes laden und World/Server anbinden · ENG · P1 · PHY-06 · Constraint Registry, Fixed/Hinge/Slider und Joint-Lifecycle pilotieren · ENG · P1 · PHY-07 · Physics Material Registry und Surface Response aus AST anbinden · ENG · P0 · PHY-07 · PHY-P08 · Swept Trigger, Occupancy und kritische Event-Pfade entwickeln · ENG · P0 · PHY-01 · PHY-P02b · Gemeinsame Stance- und Stand-up-Clearance implementieren · STU · P2 · RND-08 · Renderer-Diagnostik und Authoring in bestehende Studio-Views integrieren · STU · P0 · #128 Mesh-Box-Kollision am Kandidaten prüfen

**Gate PHY-10:** Alle zugehörigen Prüfungen belegen, Legacy-Verhalten oder beabsichtigte Änderung dokumentieren und betroffene Consumer am exakten Pin validieren.

---

### PHY-11 · 🏁 Production Acceptance

**Ziel:** Reproduzierbare QA, Hardware/CPU, 6v6 und SDK-Gates.

↳ [ENG · P1 · RND-08 · Renderer-Produktionsgates und Hardware-Matrix abnehmen](../tasks/RND.md#eng-a0b24358)
Bestehende gemeinsame Aufgabe wiederverwenden; Physics-Ergänzung und ursprünglicher Status bleiben im nativen Task erhalten.

↳ [ENG · P0 · AST-10 · Content-Produktionsgates, Clean Checkout und Stress-Matrix abnehmen](../tasks/AST.md#eng-6fbcbb19)
Bestehende gemeinsame Aufgabe wiederverwenden; Physics-Ergänzung und ursprünglicher Status bleiben im nativen Task erhalten.

↳ [NEM · P0 · Facility mit zwei echten Clients manuell abnehmen](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/BASE.md#nem-e09692a3)
Bestehende gemeinsame Aufgabe wiederverwenden; Physics-Ergänzung und ursprünglicher Status bleiben im nativen Task erhalten.

**Physics Production Acceptance und Server-/Movement-/SDK-Gates abnehmen** · `ENG` · **P0**

**Bestand:** Bestehende tests/physics_kcc_tests.cpp, rigid_body_tests.cpp, authored_collision_tests.cpp, character_virtual_comparison.cpp und Nemisis greybox_collision/movement_replay/physics props smoke. Historische Merge/CI-Berichte sind kein neuer Nachweis.

**Vorgehen:** Vollständige versionierte Matrix: Geometry/Movement Course, Kinematic Lab, RigidBody Arena, Dense Facility, 12-player Match. Client P99 local char ≤0,20 ms; Server zwölf Characters ≤1,50 ms; extra queries ≤0,50 ms; bounded RigidBody ≤1,00 ms als vorgeschlagene, noch zu kalibrierende Budgets. 60/120/128 Hz, overload, capacities, memory, race, repeatability, visual/Owner und consumer pins separat. Kein Freigabeautomatismus.

- [ ] Exakte Engine/Game/SDK/Collision Revision, Hardware/Compiler, Workload und Profiler erfassen
- [ ] Unit/Property/Fuzz/Sanitizer, optional Jolt an/aus, Cross-platform replay und CCD
- [ ] Long-running 6v6 und realer Client/Server; P50/P95/P99, candidates, contacts, allocations und drift
- [ ] Kapazität/overflow/rollback/recovery, alle kritischen collision assets vorhanden
- [ ] Studio/Nemisis visual/Owner Acceptance und RND/AST-Integrationsgate referenzieren

↳ [ENG · P0 · PHY-11 · Physics Production Acceptance und Server-/Movement-/SDK-Gates abnehmen](../tasks/PHY.md#eng-4082939a)
Native Task mit vollständigem technischem Kontext, Unteraufgaben und echten dependsOnTaskIds.
Abnahme: Studio/Nemisis visual/Owner Acceptance und RND/AST-Integrationsgate referenzieren

**Benötigt:** ENG · P0 · PHY-00 · Query- und Tick-Kosten im echten KCC/6v6 messen · ENG · P0 · PHY-04 · Multi-Plane Sweep-and-Slide und bounded Contact Recovery stabilisieren · ENG · P0 · PHY-05 · Up/Forward/Down-Step-Solver und Mesh-Internal-Edges prüfen · ENG · P0 · PHY-05 · Moving-/Rotating-Support mit Start-/Target-Pose und lokalen Anchors · ENG · P1 · PHY-06 · Solver Profiles, Sleeping, CCD-Kosten und Body-Budgets festlegen · ENG · P1 · PHY-06 · Character-/Dynamic-Body- und Character-Pair-Policies definieren · ENG · P1 · PHY-07 · Physics Material Registry und Surface Response aus AST anbinden · ENG · P0 · PHY-07 · PHY-P08 · Swept Trigger, Occupancy und kritische Event-Pfade entwickeln · ENG · P1 · PHY-08 · Fixed-Tick-, Substep- und Physics-Snapshot-Scheduler evaluieren · ENG · P0 · PHY-09 · Canonical Physics State, deterministische Hashes und historische Query-Snapshots · ENG · P1 · PHY-09 · Historischen Hitbox-Asset-/Physics-Pose-Vertrag vorbereiten · NEM · P0 · PHY-10 · Authored Collision Proxy Roundtrip und gemeinsamen Facility-Motor integrieren · STU · P1 · PHY-10 · PHY-P10b · Physics Inspector, Collision Authoring und Debug Draw in vorhandene Views integrieren · ENG · P1 · RND-08 · Renderer-Produktionsgates und Hardware-Matrix abnehmen · ENG · P0 · AST-10 · Content-Produktionsgates, Clean Checkout und Stress-Matrix abnehmen

**Gate PHY-11:** Alle zugehörigen Prüfungen belegen, Legacy-Verhalten oder beabsichtigte Änderung dokumentieren und betroffene Consumer am exakten Pin validieren.

---

### 👥 Agent-Arbeitsteilung · keine Doppelzuständigkeiten

- **Foundation / QA** · PHY-00/01/11 · reproduzierbare Replays, numerics und baseline
- **Collision / Query Team** · PHY-02/03/04/05 · shapes, query API, KCC backend, supports
- **Jolt Backend** · PHY-06/08 · private solver integration, dirty sync, constraints, jobs
- **Physics Materials / Events** · PHY-07 · AST SurfaceType, filters und swept trigger
- **State / Integration** · PHY-09 · canonical state/history, Schnittstelle zu MOV/NET
- **Asset / World / Studio** · PHY-10 · AST producer, native loader, real authoring & Game roundtrip

Die PHY-P01–P10-Einstiegspakete liegen innerhalb der Phasen als native Tasks; P01/P02/P10 sind bewusst in kleinere Slices aufgeteilt. Kein paralleler Aufgabenstatus in einem zweiten Board. Backend-, Tickrate-, Player-Collision- und Visual-Owner-Entscheidungen vor Aktivierung dokumentieren.

---

<a name="kapitel-10"></a>

## ✅ Vorgehen pro Slice

- **Recovery-Roadmap-Aufgaben abgeschlossen (0/5)** · 0 %

*Momentaufnahme der verknüpften Tasks; kein Gesamtfortschritt. Bei Statusänderungen abgleichen.*

- **Contract** · Öffentliche API / Eigentümer benennen
- **Baseline** · Sandbox + repräsentativer Consumer
- **Slice** · Eine klar abgegrenzte Änderung
- **Verify** · Parität, Lifetime, Regressionen
- **Integrate** · Erreichbarer Main-Commit + exakte Pins

- [ ] Öffentliche Verträge und Lifetime prüfen
- [ ] Passende Baseline und Consumer-Gates benennen
- [ ] Regressionen und Parität dokumentieren

---

<a name="kapitel-11"></a>

## 🔀 Abhängigkeiten & Querverweise

- **Pin-Register abgleichen → #128 Consumer-Gate** · vor Validierung
- **#128 Consumer-Gate → Produktionspin nach Freigabe** · nach Abnahme
- **Nysa · Benchmark-Baseline → LOD/Shadow/Culling** · vergleichbare Messung
- **Nysa · Benchmark-Baseline → PBR / Licht / Material** · vergleichbare Messung
- **LOD/Shadow/Culling → IDEA · LOD/Culling** · Freigabegrundlage
- **PBR / Licht / Material → IDEA · Rendering** · Freigabegrundlage
- **B3 · Presentation/Targets → B4 · GPU Resources** · Lifetime-Grenze
- **B4 · GPU Resources → B5/B6 · Execution** · vor Pass-Slice
- **🎮 Nemisis → KCC/Jolt/Sandbox-Gate** · Consumer-Replay
- **🛠️ NovaCore Studio → PBR / Licht / Material** · Preview-Qualität

---

<a name="kapitel-12"></a>

## 🧭 MOV · Roadmap & native Arbeitspakete

**MOV-00 bis MOV-11** · Quellcode-Audit 05.12.2026 · **Geplant** · Alle neuen Tasks offen, keine Deadlines. Phasen sind Planungsstruktur, keine starren Kalenderfristen. PHY/AST/RND-Verträge bleiben bei ihren Eigentümern.

Die P01–P10-Einstiegspakete sind in den Phasen aufgeteilt; mehrere Slices desselben Pakets sind keine unabhängigen parallelen Systeme. Zuerst Baseline und abgegrenzte Fixes, dann modulare Migration, anschließend optionale Balance-/Backend-Piloten und Acceptance. Abhängigkeiten stehen nativ in `state.tasks` und sind in den Task-Details benannt.

- **MOV-00 · Baseline & Movement Diagnostics** · Replays, tatsächliche Tuning-Werte, Input Age und messbare Ausgangswerte
- **MOV-01 · Movement Correctness** · Speed Cap, Richtungsfehler, Timer und gemeinsame Collision Response
- **MOV-02 · Motor Architecture** · Mechanische Extraktion, orthogonale States, generische Engine-Verträge
- **MOV-03 · Ground & Air Movement** · Acceleration, Braking, Friction, Momentum und Surface Response
- **MOV-04 · Jump & Stance** · Coyote, Buffer, HoloStep, bestätigter Support und Clearance
- **MOV-05 · Advanced Abilities** · Slide, Dash, Wallrun, Walljump und Ability Chains
- **MOV-06 · Traversal Framework** · Candidate, sichere Motion Curves, Mantle und optionaler Vault
- **MOV-07 · Input System 2.0** · Event Queue, SDL Devices, Bindings, Triggers, Contexts, Deadzones
- **MOV-08 · Camera & Responsiveness** · Pre-Simulation Pump, Late Look, Camera Timeline und Motion Settings
- **MOV-09 · Prediction & State Contracts** · Profile Hash, vollständiger Sim-State und Event Dedup
- **MOV-10 · Studio Movement Designer** · Inspector, Input Editor, Replay/A-B und Roundtrip
- **MOV-11 · Production Acceptance** · Regression, Hardware, 6v6, SDK und Owner-Gates

- **MOV-Implementierungs- und Abnahme-Tasks abgeschlossen (0/37)** · 0 %

Momentaufnahme nur der neu geplanten Tasks, kein Engine-Fertigstellungsgrad.

---

### 📊 MOV-00 · Baseline & Movement Diagnostics

Replays, tatsächliche Tuning-Werte, Input Age und messbare Ausgangswerte

- **MOV-00 · MOV-P01 · Movement-/Input-/Camera-Baseline mit echten Tick-Traces erfassen** · offen

↳ [NEM · P0 · MOV-00 · MOV-P01 · Movement-/Input-/Camera-Baseline mit echten Tick-Traces erfassen](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/MOV.md#nem-82340e6a)
Auf unverändertem Build die vorhandenen Replays und Dev-Range-Routen erfassen. Tickweise Input-ID/Alter, gewünschte/Pre-Collision/Confirmed Velocity, Mode/Support, Ability-Timer, Collision-Korrektur, Kamera-Pose und Profile-Hash aufzeichnen. Separat Legacy Floor, authored und Match vergleichen. Baseline ohne Tuningänderung.

Abnahme: CSV/Trace und offene Hardware-/Owner-Gates an bestehendes Movement-Lab verlinken

**Quellcode / Bestand:** tests/movement_replay_tests.cpp (921 physische Zeilen), input_command_tests.cpp, player_camera_rig_tests.cpp und greybox_collision_tests.cpp; bisherige Movement-Lab-Task bleibt kanonisch für die Route. Engine b1d6397 / Game 2abcee7. Tests wurden im Audit gelesen, nicht ausgeführt.

**Technische Schritte / Gate:**

- [ ] Exakte Engine-/Game-Revisionen, Consumer-Pins, Config, Compiler und Hardware festhalten
- [ ] Bestehende Replays und Input-/Camera-/Collision-Tests ausführen; ersten abweichenden Tick speichern
- [ ] Ground, Air, Sprint, Slide, Dash, Wallrun, Mantle und HoloStep auf gleicher Route aufzeichnen
- [ ] Legacy/authored/Match Profile und Software-Latenztrace vergleichen
- [ ] CSV/Trace und offene Hardware-/Owner-Gates an bestehendes Movement-Lab verlinken

**Native Abhängigkeiten:** Movement-Lab: Mantle, Slide, Rampen und Kamera; KCC/Jolt/Sandbox-Regression prüfen

Bestehendes Movement Lab und PHY-Replay-Gate weiterverwenden:

↳ [NEM · P1 · Movement-Lab: Mantle, Slide, Rampen und Kamera](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/BASE.md#nem-f70610b7)
Bestehende native Aufgabe bleibt kanonisch; siehe ergänzten MOV-Integrationsvertrag im Task.

↳ [ENG · P1 · KCC/Jolt/Sandbox-Regression prüfen](../tasks/BASE.md#eng-bfb8e6c0)
Bestehende native Aufgabe bleibt kanonisch; siehe ergänzten MOV-Integrationsvertrag im Task.

---

### 🛡️ MOV-01 · Movement Correctness

Speed Cap, Richtungsfehler, Timer und gemeinsame Collision Response

- **MOV-01 · MOV-P03a · Speed Cap vor Displacement und Dash-Facing absichern** · offen
- **MOV-01 · MOV-P03b · Lokale Eingaben vor World-Rotation normalisieren** · offen
- **MOV-01 · MOV-P03c · Gemeinsame PHY Contact Response im Game konsumieren** · offen
- **MOV-01 · Ground-/Air-Timer und Landing-Buffer aus bestätigtem Support ableiten** · offen

↳ [NEM · P0 · MOV-01 · MOV-P03a · Speed Cap vor Displacement und Dash-Facing absichern](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/MOV.md#nem-9036edb2)
Pre-Integration-Hard-Cap für motor-eigene horizontale Bewegung festlegen, explizite externe Support-/Gameplay-Impulse im Vertrag unterscheiden. Dash-Richtung aus Input, aktuellem Momentum oder horizontaler Blickrichtung gemäß konfiguriertem Profil; Legacy-Fallback nur bewusst. Keine neue Fähigkeit oder höhere Cap ohne Owner.

Abnahme: Änderung der Bewegungsdistanz als semantischen Fix dokumentieren, nicht mechanischen Refactor

**Quellcode / Bestand:** MovementSystem.cpp: Dash addiert impulse, position += velocity * dt geschieht vor clampHorizontalSpeed (L476–493, L548–621); stillstehender Dash verwendet +Z statt facing. MOV-F04/F12.

**Technische Schritte / Gate:**

- [ ] MOV-T02: Dash aus Stillstand bei 0/90/180/270° Yaw und geneigtem Blick
- [ ] MOV-T05: 8,6+9=17,6 m/s vor Clamp; bei 60 Hz maximal 13/60 m ohne externe Bewegung
- [ ] Pre-/Post-Integration und veröffentlichte Velocity im Trace prüfen
- [ ] Dash-Cooldown, Steering und bestehende Replays mit identischem Input erhalten
- [ ] Änderung der Bewegungsdistanz als semantischen Fix dokumentieren, nicht mechanischen Refactor

**Native Abhängigkeiten:** MOV-00 · MOV-P01 · Movement-/Input-/Camera-Baseline mit echten Tick-Traces erfassen

↳ [NEM · P0 · MOV-01 · MOV-P03b · Lokale Eingaben vor World-Rotation normalisieren](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/MOV.md#nem-eecea75a)
Lokalen Input auf Unit Disk begrenzen, Analog Magnitude erhalten, dann orthonormale Basis anwenden; keine component-wise Sättigung nach Rotation. Gemeinsamer Vertrag mit InputAction-Adapter und Match sanitize. Heading-Konvention beibehalten: gameplay +Z, Kamera-right −X bei yaw 0.

Abnahme: NaN/Inf und Nullvektor kontrolliert behandeln

**Quellcode / Bestand:** PlayerView.cpp::commandRelativeToView rotiert und clampt X/Z einzeln; bei lokal (1,1), Yaw 20° entsteht vor Clamp etwa (-0,598, 1,282), danach (-0,598,1). MOV-F05.

**Technische Schritte / Gate:**

- [ ] MOV-T06: alle Yaw-Winkel mit W+D/W+A und Gegenrichtungen prüfen
- [ ] Analoge Magnitude 0..1 und radiale Normalisierung erhalten
- [ ] Rotation von diagonaler Richtung ohne winkelabhängigen Bias nachweisen
- [ ] Local/Match/Prediction identische Transformation
- [ ] NaN/Inf und Nullvektor kontrolliert behandeln

**Native Abhängigkeiten:** MOV-00 · MOV-P01 · Movement-/Input-/Camera-Baseline mit echten Tick-Traces erfassen

↳ [NEM · P0 · MOV-01 · MOV-P03c · Gemeinsame PHY Contact Response im Game konsumieren](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/MOV.md#nem-dbaaf5be)
Kanonische bestätigte Velocity/Manifold aus PHY-04 konsumieren; Game-Clip nur bis zur kompatiblen Migration. Tangentiales Momentum bei obliquen Kontakten erhalten, relative Oberflächengeschwindigkeit berücksichtigen. Keine zweite Engine-Collision-Implementierung, kein blindes Ignorieren aller Kontakte während Wallrun.

Abnahme: Engine besitzt Geometrie/Response; Nemisis besitzt Balance und Ability-Inheritance

**Quellcode / Bestand:** GreyboxCollision.cpp::clipGreyboxVelocity L270–292 nullt X/Z teilweise; RampWallResponse.hpp projiziert bereits auf Kontakt-Normalen. MOV-F11. PHY-04 besitzt bereits die Implementierungsaufgabe für Multi-Plane Response.

**Technische Schritte / Gate:**

- [ ] MOV-T07: oblique Wall, corner, opposite planes und ramp-wall fixture
- [ ] Prüfen, dass weder zulässige Tangentialkomponente verloren geht noch Velocity in blockierende Fläche zeigt
- [ ] Wallrun darf nur eigenen erlaubten Kontakt anders behandeln; zweite Wand bleibt blockierend
- [ ] Slide Jump und Ramp-Slide Replays gegen bisherige Akzeptanz
- [ ] Engine besitzt Geometrie/Response; Nemisis besitzt Balance und Ability-Inheritance

**Native Abhängigkeiten:** MOV-00 · MOV-P01 · Movement-/Input-/Camera-Baseline mit echten Tick-Traces erfassen; PHY-04 · Desired Motion / Resolved Collision als generischen Character-Vertrag schneiden; PHY-04 · Multi-Plane Sweep-and-Slide und bounded Contact Recovery stabilisieren

↳ [NEM · P0 · MOV-01 · Ground-/Air-Timer und Landing-Buffer aus bestätigtem Support ableiten](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/MOV.md#nem-33838504)
Timer erst nach bestätigtem Support fortschreiben; Coyote startet beim Support Loss, Buffer konsumiert exakt einmal beim zulässigen Landing/Jump. Analytischer Boden als Fixture, nicht zweite Gameplay-Policy. GroundedTime/AirborneTime und Hard Landing anhand bestätigtem Zustand, Deckenkontakt und normal-relativer Impact Velocity.

Abnahme: Timer und Snapshot-Parität im Local/Match-Replay nachweisen

**Quellcode / Bestand:** MovementSystem.cpp::simulate L310–326, L551–621: isGroundedLike(Dashing), legacyFloor und analytische Landung; FacilityMotor.cpp L151–207 korrigiert Support getrennt. MOV-F03/F13/F23.

**Technische Schritte / Gate:**

- [ ] MOV-T08: gleiche Landungs-/Jump-Buffer-Regeln bei Legacy Floor und erhöhter authored Plattform
- [ ] Coyote-Grenze 100 ms / Jump Buffer 120 ms und Double-Jump-Buffer 160 ms tickgenau testen
- [ ] Dashing in der Luft erzeugt weder Ground Support noch Jump Refresh
- [ ] Landung, Deckenkontakt, Support Loss und buffered Slide ohne doppelte Events
- [ ] Timer und Snapshot-Parität im Local/Match-Replay nachweisen

**Native Abhängigkeiten:** MOV-00 · MOV-P01 · Movement-/Input-/Camera-Baseline mit echten Tick-Traces erfassen; PHY-01 · PHY-P02a · dt und Support-Informationen durch Facility/Greybox reichen; PHY-05 · Ground State, Slope-Transitions und Shape-Cast Ground Snap vereinheitlichen

---

### 🧱 MOV-02 · Motor Architecture

Mechanische Extraktion, orthogonale States, generische Engine-Verträge

- **MOV-02 · MOV-P08a · MovementSystem mechanisch in Locomotion-/Ability-Module teilen** · offen
- **MOV-02 · Generisches Movement Framework auf PHY Desired Motion / Resolved Collision aufbauen** · offen
- **MOV-02 · MOV-P04 · Support, Locomotion, Stance, Traversal und Ability State entkoppeln** · offen
- **MOV-02 · Deterministischen Movement Intent-/Transition-Resolver entwickeln** · offen

↳ [NEM · P0 · MOV-02 · MOV-P08a · MovementSystem mechanisch in Locomotion-/Ability-Module teilen](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/MOV.md#nem-16558050)
Erst rein mechanisch extrahieren: Ground/Air math, velocity/friction, slide, wallrun, HoloStep, mantle, timer helpers. API und Verhalten erhalten; Game-spezifische HoloStep-/Gravity-Boots-Policy in Nemisis. Keine gleichzeitigen Balance-Fixes; nach jedem Slice Replays und Consumer-Build.

Abnahme: Semantische Änderungen getrennt versionieren und reviewen

**Quellcode / Bestand:** MovementSystem.cpp ~724 Zeilen, MovementSystem.hpp, MovementTech.hpp, LandingImpact.hpp, surfaces/SlideDynamics.cpp; zahlreiche Moduswechsel und Helfer in einer Funktion.

**Technische Schritte / Gate:**

- [ ] Verantwortlichkeiten und öffentliche Header vor Extraktion dokumentieren
- [ ] Ground/Air/Impulse-Math und Cues separat testen
- [ ] Bestehende 60-Hz-Replays vor/nach mechanischem Slice identisch vergleichen
- [ ] Keine leeren Wrapper oder zweite Motor-Implementierung
- [ ] Semantische Änderungen getrennt versionieren und reviewen

**Native Abhängigkeiten:** MOV-00 · MOV-P01 · Movement-/Input-/Camera-Baseline mit echten Tick-Traces erfassen

↳ [ENG · P0 · MOV-02 · Generisches Movement Framework auf PHY Desired Motion / Resolved Collision aufbauen](../tasks/MOV.md#eng-d1d900a6)
Kompatible Engine-API für MovementIntent, MovementProfile, MotorState, desired motion und bestätigte Bewegung. Reusable operation math und Extension Points für Spiel-Policy; Physics bleibt Geometrie/Support/clearance. Kein zweiter KCC. Bestehende Engine Sandbox- und Installed-SDK-Consumer als Adapter erhalten.

Abnahme: Game-spezifische HoloStep/Gravity Boots bleiben externe Ability-Policy

**Quellcode / Bestand:** PhysicsSystem.hpp::CharacterMotorConfig/State/Input und PhysicsSystem.cpp::stepCharacterMotor sind generisch, aber nicht der vollständige Nemisis-Motor. PHY-04 definiert die gemeinsame Collision-Grenze.

**Technische Schritte / Gate:**

- [ ] Public API ohne Game-Abhängigkeit, Jolt-Details oder Renderer-Typen
- [ ] Legacy CharacterMotor und Nemisis Consumer in kleinen Adaptern migrieren
- [ ] Explizite Tick-Phasen: input, support, intent, stance, desired motion, limits, collision, finalize, events
- [ ] 60-Hz-Replay- und Installed-SDK-Parität
- [ ] Game-spezifische HoloStep/Gravity Boots bleiben externe Ability-Policy

**Native Abhängigkeiten:** MOV-02 · MOV-P08a · MovementSystem mechanisch in Locomotion-/Ability-Module teilen; PHY-04 · Desired Motion / Resolved Collision als generischen Character-Vertrag schneiden

↳ [NEM · P0 · MOV-02 · MOV-P04 · Support, Locomotion, Stance, Traversal und Ability State entkoppeln](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/MOV.md#nem-386832c1)
Expliziten Support State führen; Dash als orthogonale Ability Phase mit Duration/Cooldown; MovementMode als kompatible abgeleitete Legacy-Ansicht. Definierte Transition Priorities und Reason Codes, Eingabe- und Charge-Verbrauch. Serializer-Kompatibilität mit MOV-09 koordinieren. Kein stiller Balance-Wechsel.

Abnahme: State Roundtrip und Replay nach jedem Migrationsslice

**Quellcode / Bestand:** MovementSystem.hpp::MovementMode (Grounded/Airborne/Sliding/Dashing/WallRunning/Mantling); simulate und FacilityMotor setzen Modi in separaten if-Blöcken. MOV-F03.

**Technische Schritte / Gate:**

- [ ] MOV-T03/T04: Ground Dash und Air Dash über ganze freigegebene Dauer, Landing während Dash
- [ ] Slide Exit, Wallrun Detach und Mantle Cancel bei getrenntem Support
- [ ] Explizite Transition-Matrix inkl. Jump+Slide+Dash+Mantle gleichzeitig
- [ ] Coyote, Jump-Verfügbarkeit und Ability-Charges nur bei gültigem Support aktualisieren
- [ ] State Roundtrip und Replay nach jedem Migrationsslice

**Native Abhängigkeiten:** MOV-02 · MOV-P08a · MovementSystem mechanisch in Locomotion-/Ability-Module teilen; MOV-01 · Ground-/Air-Timer und Landing-Buffer aus bestätigtem Support ableiten; MOV-01 · MOV-P03a · Speed Cap vor Displacement und Dash-Facing absichern

↳ [ENG · P0 · MOV-02 · Deterministischen Movement Intent-/Transition-Resolver entwickeln](../tasks/MOV.md#eng-3abe4eb1)
Eindeutige Intent Tickets mit sequence, createdTick, expiresTick, consumed; priorisierte Transition Requests mit reason/priority/charge semantics. Engine kennt generische Operationen; Game legt exklusive oder ausdrücklich kombinierbare Aktionen fest. Snapshot und Replays speichern konsumierte IDs. Input-Epoch berücksichtigt Reset.

Abnahme: Reconciliation wiederholt Simulation, aber nicht externe Präsentationsereignisse

**Quellcode / Bestand:** Space erzeugt Jump/DoubleJump/Mantle-Flags, FacilityMotor evaluiert Mantle nach Motor. Bool-Edges ohne eindeutiges Ereignis. MOV-F06/F08/F23.

**Technische Schritte / Gate:**

- [ ] Ein physischer Press löst maximal eine exklusive Aktion aus
- [ ] Gleichzeitige Aktionen deterministisch anhand expliziter Policy auflösen
- [ ] Buffer-Expiry und Consume an Grenzen testen
- [ ] Abgelehnte Abilities mit Grund und unverändertem Charge
- [ ] Reconciliation wiederholt Simulation, aber nicht externe Präsentationsereignisse

**Native Abhängigkeiten:** MOV-02 · Generisches Movement Framework auf PHY Desired Motion / Resolved Collision aufbauen; MOV-07 · MOV-P02a · Timestamped Input Event Queue, Device IDs und Clock Mapping entwickeln

---

### ⚡ MOV-03 · Ground & Air Movement

Acceleration, Braking, Friction, Momentum und Surface Response

- **MOV-03 · Ground Acceleration, Braking, Turning und Friction als gemeinsame Profile entwickeln** · offen
- **MOV-03 · Air Acceleration, Counter Control und Momentum-Retention-Profile evaluieren** · offen

↳ [ENG · P1 · MOV-03 · Ground Acceleration, Braking, Turning und Friction als gemeinsame Profile entwickeln](../tasks/MOV.md#eng-337a53f9)
Longitudinale Beschleunigung, Bremsung, laterale Kontrolle und passive Reibung getrennt parametrisieren. Den bestehenden Ansatz als Legacy Profile behalten. Angle alignment 0,35 (~69,5°) charakterisieren, kontinuierliche Kurve nur nach A/B-Test. Surface traction aus PHY statt eigener Materialregeln.

Abnahme: Profile vergleichen, gewünschte Spielbalance erst nach Owner-Gate wählen

**Quellcode / Bestand:** MovementSystem.cpp::approachHorizontalVelocity/applyGroundFriction L76–111; groundAcceleration=46, turn=68, deceleration=38; max(accel,decel) macht Standard-Deceleration wirkungslos. MOV-F17.

**Technische Schritte / Gate:**

- [ ] 46 m/s² -> theoretisch 7,4/46≈161 ms aus Stillstand; diskret messen
- [ ] Deceleration-Slider hat nachweisbare eigenständige Wirkung
- [ ] 45/90/180° Richtungswechsel, Bremsweg, input release und niedrige Geschwindigkeit
- [ ] Slope/Traction und Support-Relativbewegung mit PHY-07
- [ ] Profile vergleichen, gewünschte Spielbalance erst nach Owner-Gate wählen

**Native Abhängigkeiten:** MOV-02 · Generisches Movement Framework auf PHY Desired Motion / Resolved Collision aufbauen; PHY-07 · Physics Material Registry und Surface Response aus AST anbinden

↳ [ENG · P1 · MOV-03 · Air Acceleration, Counter Control und Momentum-Retention-Profile evaluieren](../tasks/MOV.md#eng-042e8d11)
Wish projection getrennt von Soft/Momentum/Ability/Hard Caps. Richtungsbasierte Acceleration und Steering mit expliziter Reihenfolge, kontrollierter Impuls-Inheritance. Controlled/Arena/Momentum als Evaluationsprofile, keine automatische Übernahme neuer Balance. Kompatible velocity diagnostics.

Abnahme: Render-FPS unabhängig; Tickrate-Änderung erfordert diskrete Paritätsprüfung

**Quellcode / Bestand:** MovementSystem.cpp::accelerateAlongDirection/applyAirControl; Air wish speed 8,2, air accel 17, counter accel 26 C++/25 JSON, control 0,42, drag 0,08. Normale Beschleunigung und Counter können im selben Tick zusammenwirken.

**Technische Schritte / Gate:**

- [ ] Air Control bei 0/45/90/135/180° und analoger Inputstärke vergleichen
- [ ] Kombinierte normal/counter acceleration messen und dokumentieren
- [ ] Air Wish Speed begrenzt Projektion, nicht automatisch Gesamtgeschwindigkeit
- [ ] Momentum nach Slide/Dash/Wallrun bei Landung nachvollziehbar abbauen
- [ ] Render-FPS unabhängig; Tickrate-Änderung erfordert diskrete Paritätsprüfung

**Native Abhängigkeiten:** MOV-02 · Generisches Movement Framework auf PHY Desired Motion / Resolved Collision aufbauen; MOV-01 · MOV-P03a · Speed Cap vor Displacement und Dash-Facing absichern; MOV-03 · Ground Acceleration, Braking, Turning und Friction als gemeinsame Profile entwickeln

Collision-/Surface-Arbeit bleibt bei PHY:

↳ [ENG · P0 · PHY-04 · Desired Motion / Resolved Collision als generischen Character-Vertrag schneiden](../tasks/PHY.md#eng-e8930e09)
Bestehende native Aufgabe bleibt kanonisch; siehe ergänzten MOV-Integrationsvertrag im Task.

↳ [ENG · P0 · PHY-04 · Multi-Plane Sweep-and-Slide und bounded Contact Recovery stabilisieren](../tasks/PHY.md#eng-6e50306f)
Bestehende native Aufgabe bleibt kanonisch; siehe ergänzten MOV-Integrationsvertrag im Task.

↳ [ENG · P1 · PHY-07 · Physics Material Registry und Surface Response aus AST anbinden](../tasks/PHY.md#eng-df81c9b9)
Bestehende native Aufgabe bleibt kanonisch; siehe ergänzten MOV-Integrationsvertrag im Task.

---

### 🦘 MOV-04 · Jump & Stance

Coyote, Buffer, HoloStep, bestätigter Support und Clearance

- **MOV-04 · Jump Intent, Coyote, Landing Jump und Vertical Profile vereinheitlichen** · offen
- **MOV-04 · MOV-P08b · HoloStep als eigene bestätigte Movement Ability extrahieren** · offen
- **MOV-04 · Bestätigte Stance Height und Landing Events in Nemisis übernehmen** · offen

↳ [NEM · P0 · MOV-04 · Jump Intent, Coyote, Landing Jump und Vertical Profile vereinheitlichen](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/MOV.md#nem-88ef53ca)
Jump aus bestätigtem Support und Intent Ticket. Terminal Fall Speed/Support aus PHY. Analytisches h=v²/(2g), t=v/g als Designhilfe; diskreten semi-impliziten Integrator testen. Variable Height/Falling Gravity/Apex erst evaluieren, nicht still ändern.

Abnahme: Jump/land events exactly-once; Kamera/Animation folgen bestätigtem State

**Quellcode / Bestand:** MovementSystem.cpp::simulate: Jump 7,35 m/s, gravity −22, coyote 0,10 s, buffer 0,12 s, double-jump buffer 0,16 s. Legacy-floor konsumiert Landebuffer direkt; Facility nutzt tatsächlichen Kontakt.

**Technische Schritte / Gate:**

- [ ] Launch, Apex, Flight Time, Landing und Ceiling Hit im Trace
- [ ] Buffer-/Coyote-Grenzen, gehaltene Taste und zwei getrennte Presses
- [ ] Buffered Landing Jump auf tatsächlichem Collider und Legacy-Parität
- [ ] Support Point Velocity / Jump Inheritance mit PHY-05
- [ ] Jump/land events exactly-once; Kamera/Animation folgen bestätigtem State

**Native Abhängigkeiten:** MOV-01 · Ground-/Air-Timer und Landing-Buffer aus bestätigtem Support ableiten; MOV-02 · Deterministischen Movement Intent-/Transition-Resolver entwickeln; PHY-05 · Moving-/Rotating-Support mit Start-/Target-Pose und lokalen Anchors

↳ [NEM · P1 · MOV-04 · MOV-P08b · HoloStep als eigene bestätigte Movement Ability extrahieren](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/MOV.md#nem-e3422e53)
Release, Charge, Flugbahn, Kontakt, Cancel und Launch als eigene Ability. Relative crossing auf bestätigtem swept feet path auswerten, bei Kollision/Traversal invalidieren. Subtick-Restintegration als separaten Kandidaten testen, nicht als Refactor; erhaltene Lore-/Animation-Cues über Event IDs.

Abnahme: Headless ohne Animations-/Render-Assets dieselbe Ability-Simulation

**Quellcode / Bestand:** MovementSystem.cpp L192–251: HoloStep-Release 0,90 m forward +0,18 m right +1,47 m Höhe; velocity player −8,5 forward −2,5 right −23 y; Support Radius 0,50 m, max flight age 0,20 s. Kontakt vor Facility-Collision. MOV-F08.

**Technische Schritte / Gate:**

- [ ] MOV-T10: Wand-, Decken-, Boden- und Mantle-Kollision während HoloStep
- [ ] Crossing-Interpolation, Radius und Age-Grenzen reproduzieren
- [ ] Verbrauch und Refresh von Double Jump einmalig, Cancel-Policy explizit
- [ ] Optionaler Rest-Tick-Launch gegen akzeptierte Replays und Owner prüfen
- [ ] Headless ohne Animations-/Render-Assets dieselbe Ability-Simulation

**Native Abhängigkeiten:** MOV-02 · MOV-P08a · MovementSystem mechanisch in Locomotion-/Ability-Module teilen; MOV-02 · Deterministischen Movement Intent-/Transition-Resolver entwickeln; MOV-04 · Jump Intent, Coyote, Landing Jump und Vertical Profile vereinheitlichen; PHY-04 · Desired Motion / Resolved Collision als generischen Character-Vertrag schneiden

↳ [NEM · P0 · MOV-04 · Bestätigte Stance Height und Landing Events in Nemisis übernehmen](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/MOV.md#nem-9a71f2a1)
Vorhandene PHY-01 Stance Clearance konsumieren. Desired Stance, confirmed height/fraction, blocker reason und feet origin; Camera, Hitbox und Animation erhalten bestätigte Daten. Landing Severity aus relativer Aufprallgeschwindigkeit, separate Präsentation; keine doppelte Physik.

Abnahme: Keine unzulässige Clearance, keine zusätzliche Engine-Shape-API

**Quellcode / Bestand:** FacilityMotor.cpp prüft canStandFromCrouch außer Sliding; GreyboxCollision.hpp 1,80/1,33 m, radius 0,42; Engine crouchedHeight 1,20. LandingImpact.hpp 8,5 m/s, max recovery 0,16 s, control scale 0,68.

**Technische Schritte / Gate:**

- [ ] Slide-Ende unter niedrigem Dach und schräge Decke
- [ ] Stand-Up während Landing, Crouch Release und Respawn
- [ ] Kamera-/Hitbox-Höhe entspricht bestätigter Capsule; visuelle Offsets getrennt
- [ ] Landing-to-Slide bei verschiedenen Supports; Hard Landing Recovery prüfen
- [ ] Keine unzulässige Clearance, keine zusätzliche Engine-Shape-API

**Native Abhängigkeiten:** MOV-02 · MOV-P04 · Support, Locomotion, Stance, Traversal und Ability State entkoppeln; MOV-04 · Jump Intent, Coyote, Landing Jump und Vertical Profile vereinheitlichen; PHY-01 · PHY-P02b · Gemeinsame Stance- und Stand-up-Clearance implementieren

Gemeinsame PHY Stance und Moving Support:

↳ [ENG · P0 · PHY-01 · PHY-P02b · Gemeinsame Stance- und Stand-up-Clearance implementieren](../tasks/PHY.md#eng-75b2a527)
Bestehende native Aufgabe bleibt kanonisch; siehe ergänzten MOV-Integrationsvertrag im Task.

↳ [ENG · P0 · PHY-05 · Moving-/Rotating-Support mit Start-/Target-Pose und lokalen Anchors](../tasks/PHY.md#eng-e4f9a8ba)
Bestehende native Aufgabe bleibt kanonisch; siehe ergänzten MOV-Integrationsvertrag im Task.

---

### 🛝 MOV-05 · Advanced Abilities

Slide, Dash, Wallrun, Walljump und Ability Chains

- **MOV-05 · MOV-P08c · Slide, Rampen-Gravity, Carving und Exit Policies modularisieren** · offen
- **MOV-05 · Dash Ability Duration, Richtung, Impuls und Ground/Air-Policy finalisieren** · offen
- **MOV-05 · MOV-P08d · Wallrun Contact Frame, Continuity und Wall Jump Policy** · offen

↳ [NEM · P1 · MOV-05 · MOV-P08c · Slide, Rampen-Gravity, Carving und Exit Policies modularisieren](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/MOV.md#nem-a85f25a0)
Slide Ability mit Entry aus realem Momentum, Steering/Braking, Surface response, slope acceleration und bestätigtem Exit. Keine eigenständige Surface Registry. Slide-to-Jump und buffered Landing erhalten; bei Exit Stance nicht automatisch auf Standing setzen.

Abnahme: Exit bei Support Loss, niedriger Decke und Cooldown-Grenze

**Quellcode / Bestand:** tryBeginBufferedSlide + simulate; SlideDynamics.cpp projiziert Gravity horizontal auf Support. Entry 4,2, Impulse 2,6, cap 11,5, friction 7, steering 8, end 4, duration 0,9 s, jump boost 2,5, cooldown 0,25 s.

**Technische Schritte / Gate:**

- [ ] Entry-Speed/Impulse/Cap, Slide Distance und Dauer analytisch + diskret vergleichen
- [ ] Flach, bergauf/bergab und Low-Traction mit Surface-Type aus PHY
- [ ] Steering, Backwards Braking und tangentiale Wandkontakte
- [ ] Slide Jump/Slide-to-Sprint und Landebuffer ohne ungewollte Tempoeinbuße
- [ ] Exit bei Support Loss, niedriger Decke und Cooldown-Grenze

**Native Abhängigkeiten:** MOV-02 · MOV-P04 · Support, Locomotion, Stance, Traversal und Ability State entkoppeln; MOV-04 · Bestätigte Stance Height und Landing Events in Nemisis übernehmen; MOV-01 · MOV-P03c · Gemeinsame PHY Contact Response im Game konsumieren; MOV-03 · Air Acceleration, Counter Control und Momentum-Retention-Profile evaluieren; PHY-07 · Physics Material Registry und Surface Response aus AST anbinden

↳ [NEM · P0 · MOV-05 · Dash Ability Duration, Richtung, Impuls und Ground/Air-Policy finalisieren](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/MOV.md#nem-815664c6)
Nach Cap-/State-Fix getrennte Dash Active Phase; konfigurierbare Direction/Momentum/Collision/Cancel Policy. Ground-/Air-Dash, jump/slide interaction und Cooldown klar festlegen. Existierende Mechanik nicht pauschal schneller machen.

Abnahme: Online replay und Präsentations-Start/Ende stimmen überein

**Quellcode / Bestand:** MovementSystem.cpp: Dash impulse 9, duration 0,18 s, cooldown 0,8 s, steering 3; Dashing wird bei Legacy Floor oder Facility Support/kein Support vorzeitig verlassen. MOV-F03/F04/F12.

**Technische Schritte / Gate:**

- [ ] MOV-T02/T03/T04/T05 gegen neue State-Matrix wiederholen
- [ ] Dash Duration über Boden, Luft und Landing; Cooldown genau einmal
- [ ] Wall impact und mehrfacher Input während Cooldown
- [ ] Steering und Momentum-Cap vor Integration; kein falscher Ground Jump
- [ ] Online replay und Präsentations-Start/Ende stimmen überein

**Native Abhängigkeiten:** MOV-02 · MOV-P04 · Support, Locomotion, Stance, Traversal und Ability State entkoppeln; MOV-01 · MOV-P03a · Speed Cap vor Displacement und Dash-Facing absichern; MOV-02 · Deterministischen Movement Intent-/Transition-Resolver entwickeln

↳ [NEM · P1 · MOV-05 · MOV-P08d · Wallrun Contact Frame, Continuity und Wall Jump Policy](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/MOV.md#nem-d06cc21a)
Contact Frame (stable collider/subshape, normal, tangent, support anchor/velocity, distance, traversal flags); relative Ground Clearance statt World-Y, Hysteresis bei Segmentübergängen, eindeutige detach/re-entry reason. Wall Jump übernimmt definierte Tangentialgeschwindigkeit; Refresh- und Momentum-Regel Owner-reviewen.

Abnahme: Animation/Cues nur aus bestätigtem Wallrun Entry/Exit

**Quellcode / Bestand:** applyWallRunContact L625–689: Welt-Y ≥0,35, target 8,2, cap 10,6, entry 4, outward 1,35, vertical −0,35, duration 1,35 s, grace 0,12, detach 0,16. Wallrun/Walljump setzt hasDoubleJump=true. MOV-F09.

**Technische Schritte / Gate:**

- [ ] MOV-T09: identische Wände bei y=0, höherer Etage und negativem Welt-Y
- [ ] Mirrored panels, Winkelübergang, Grace, Detach und zweite blockierende Wand
- [ ] Wall Jump Velocity und Charge-Refresh-Regel messen
- [ ] Contact discontinuity, support velocity und ground clearance validieren
- [ ] Animation/Cues nur aus bestätigtem Wallrun Entry/Exit

**Native Abhängigkeiten:** MOV-02 · MOV-P04 · Support, Locomotion, Stance, Traversal und Ability State entkoppeln; MOV-02 · Deterministischen Movement Intent-/Transition-Resolver entwickeln; MOV-01 · MOV-P03c · Gemeinsame PHY Contact Response im Game konsumieren; PHY-05 · Ground State, Slope-Transitions und Shape-Cast Ground Snap vereinheitlichen; PHY-05 · Moving-/Rotating-Support mit Start-/Target-Pose und lokalen Anchors

---

### 🧗 MOV-06 · Traversal Framework

Candidate, sichere Motion Curves, Mantle und optionaler Vault

- **MOV-06 · Typisierte Traversal Candidates, Motion Curves und sichere Entry/Exit Contracts entwickeln** · offen
- **MOV-06 · Mantle- und Vault-Profile mit Momentum-preserving Exit evaluieren** · offen

↳ [ENG · P1 · MOV-06 · Typisierte Traversal Candidates, Motion Curves und sichere Entry/Exit Contracts entwickeln](../tasks/MOV.md#eng-4df24cd6)
Candidate mit Collider-ID, obstacle/ledge point, normal, landing position, height/depth, approach angle, type, collision revision. Path per PHY Sweeps validieren (Lift/Transfer), bei neuem Hindernis abbrechen. Typisierte Step/Vault/Mantle/Ledge Traverse Profiles; Animation/IK nur Darstellung bestätigter Motion.

Abnahme: Public SDK / Studio / Game verwenden gleiche Candidate- und Motion-Daten

**Quellcode / Bestand:** FacilityMotor.cpp::mantlePathClear/sweepMantleTick + MovementSystem.cpp Mantle. Heute Probe-Metadaten und 2-Phasen-Interpolation, keine universelle Traversal-API.

**Technische Schritte / Gate:**

- [ ] PHY Query API und Clearance konsumieren; keine zweite Narrowphase
- [ ] Stabile Candidate IDs, versionierte Map-Revision und Support-relative Zielpose
- [ ] Path-Vorschau und tatsächlicher Tick-Sweep müssen übereinstimmen
- [ ] Blockierter Exit, bewegte Geometrie, niedrige Decke und Cancellation
- [ ] Public SDK / Studio / Game verwenden gleiche Candidate- und Motion-Daten

**Native Abhängigkeiten:** MOV-02 · Generisches Movement Framework auf PHY Desired Motion / Resolved Collision aufbauen; PHY-03 · Gemeinsame Ray-/Shape-/Overlap-Query-API mit Filter und Fehlerstatus schneiden; PHY-05 · Up/Forward/Down-Step-Solver und Mesh-Internal-Edges prüfen

↳ [NEM · P1 · MOV-06 · Mantle- und Vault-Profile mit Momentum-preserving Exit evaluieren](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/MOV.md#nem-7e765a3f)
Vorhandenen Mantle auf generischen Traversal-Vertrag migrieren. Optionalen Vault-Pilot für niedrige Hindernisse mit kontrolliertem Exit Momentum und eigener Entry Policy bauen. Abbruchzustand, Support und Ability-Charge sauber finalisieren. Keine neue Animation als Voraussetzung für gültige Bewegung.

Abnahme: Owner-Freigabe für Vault, Exit Momentum und konkurrierende Jump-Intents

**Quellcode / Bestand:** Mantle: range 1,25 m, height 1,4 m, duration 0,22 s, 2-phase smoothstep; Abschluss setzt velocity zunächst 0. FacilityMotor prüft zweigeteilte Sweeps. Vault ist nicht als eigener Modus nachgewiesen.

**Technische Schritte / Gate:**

- [ ] Legacy-Mantle und geblockter Ausstieg an realer Dev-Range-Kante
- [ ] Vault nur bei validiertem Candidate, ausreichender Landefläche und Clearance
- [ ] Approach/Reach/Lift/Transfer/Exit und Momentum-Verlauf aufzeichnen
- [ ] Animation/IK greifen auf bestätigte Traversal Events zu
- [ ] Owner-Freigabe für Vault, Exit Momentum und konkurrierende Jump-Intents

**Native Abhängigkeiten:** MOV-06 · Typisierte Traversal Candidates, Motion Curves und sichere Entry/Exit Contracts entwickeln; MOV-02 · Deterministischen Movement Intent-/Transition-Resolver entwickeln; MOV-02 · MOV-P04 · Support, Locomotion, Stance, Traversal und Ability State entkoppeln; MOV-04 · Bestätigte Stance Height und Landing Events in Nemisis übernehmen

---

### 🎮 MOV-07 · Input System 2.0

Event Queue, SDL Devices, Bindings, Triggers, Contexts, Deadzones

- **MOV-07 · MOV-P02a · Timestamped Input Event Queue, Device IDs und Clock Mapping entwickeln** · offen
- **MOV-07 · MOV-P06 · SDL Gamepad Lifecycle, Mapping und Focus-Recovery härten** · offen
- **MOV-07 · Versionierte Input Action Assets, Modifier, Trigger und Context Stack entwickeln** · offen
- **MOV-07 · MOV-P05 · Nemisis Sprint/Tactical Sprint, Slide/Dash und Settings wirksam anbinden** · offen
- **MOV-07 · Radiale Deadzones, Response Curves und tickrate-unabhängigen Stick Look einführen** · offen
- **MOV-07 · MOV-P02b · Game Command Timeline auf Event-Sequenzen migrieren** · offen

↳ [ENG · P0 · MOV-07 · MOV-P02a · Timestamped Input Event Queue, Device IDs und Clock Mapping entwickeln](../tasks/MOV.md#eng-068eeb14)
Bounded monotonic InputEvent {sequence,timestampNs,device,control,kind,value}; SDL event timestamp zur Engine clock mappen, eindeutige Device Instance, Epoch/overflow policy. Snapshot-API als kompatible abgeleitete Sicht. Press/Release-Paare und Mouse displacement in Reihenfolge erhalten; getrennte Simulation/Presentation-Cursors.

Abnahme: Legacy Snapshot/ActionMap consumer tests unverändert bestehen

**Quellcode / Bestand:** Window.cpp pollt SDL Events; InputAction.hpp::InputSnapshot speichert Sets/Maps ohne Timestamp oder Device Instance. GameplayInputBuffer ORt Pressed Flags. MOV-F06.

**Technische Schritte / Gate:**

- [ ] MOV-T11: zwei Press/Release-Paare, Reihenfolge und gleichzeitige Look Events erhalten
- [ ] Input trace serialize/replay, monotone sequence und Zeitbasis testen
- [ ] 30/60/144/165/240 FPS, 100/250-ms Hitch, null/mehrere ticks
- [ ] Keine doppelten Mouse Counts, definierter Overflow und Backpressure
- [ ] Legacy Snapshot/ActionMap consumer tests unverändert bestehen

**Native Abhängigkeiten:** Keine neue Vorbedingung; Baseline/Verträge vor Codeänderung prüfen.

↳ [ENG · P0 · MOV-07 · MOV-P06 · SDL Gamepad Lifecycle, Mapping und Focus-Recovery härten](../tasks/MOV.md#eng-ca282dd4)
Symbolischer SDL-to-Engine-Control-Adapter, Physical/Logical-Keycode-Konvention, RAII Device Registry (open/close, hotplug, instance ownership); Focus Loss / disconnect neutral state und epoch, desired vs actual relative mouse state mit kontrolliertem retry. Prüfen, ob weitere SDL-Lifecycle-Pfade existieren. Nicht ungeprüft globale SDL Ownership ändern.

Abnahme: Physische Controller-/OS-Tests Windows/Linux; nicht nur synthetische IDs

**Quellcode / Bestand:** Window.cpp reicht native Button IDs durch; Game verwendet LeftStick=8 und shoulders=4/5, SDL3 LeftStick=7, right=8, shoulders=9/10. Kein explizites Open/Close und per-device Snapshot im untersuchten Window-Pfad. MOV-F14/F15/F19/F20.

**Technische Schritte / Gate:**

- [ ] MOV-T12: symbolische Gamepad Button-Mappings gegen gepinnte SDL-Version
- [ ] MOV-T14: Connect/Disconnect mit gehaltenem Stick/Button, mehrere Geräte
- [ ] MOV-T15: Alt-Tab und focus regain ohne stuck input/spurious press
- [ ] Relative mouse mode failed/actual/retry und flush behavior prüfen
- [ ] Physische Controller-/OS-Tests Windows/Linux; nicht nur synthetische IDs

**Native Abhängigkeiten:** MOV-07 · MOV-P02a · Timestamped Input Event Queue, Device IDs und Clock Mapping entwickeln

↳ [ENG · P0 · MOV-07 · Versionierte Input Action Assets, Modifier, Trigger und Context Stack entwickeln](../tasks/MOV.md#eng-24f98d81)
Action mapping aus Asset mit stable action/control ID, physical/logical keys, context priority/consume/pass, per-binding modifier und eindeutigem threshold vor scaling. Tap/DoubleTap/Hold/Toggle/Chord/Axis-Hysteresis, mehrere Quellen und releases korrekt auflösen. UI-/Console-Context darf keine Gameplay-Aktion leaken.

Abnahme: Neue UI/console/map epoch verwirft alte intents ohne doppelte edges

**Quellcode / Bestand:** InputAction.cpp aggregiert größte absolute scaled value und bool pressed/released; Threshold nach scale; InputBindings.cpp hartkodierte Belegungen, JSON nur Settings konsumiert.

**Technische Schritte / Gate:**

- [ ] Legacy Default-Bindings als Migration; Konflikt/Unbound-Diagnostics
- [ ] Press/Release/held bei mehreren Bindings und Gerätewechsel
- [ ] Double tap timing, hold/toggle, chords und UI modal priority
- [ ] Versionierte Action Asset validation und atomarer reload
- [ ] Neue UI/console/map epoch verwirft alte intents ohne doppelte edges

**Native Abhängigkeiten:** MOV-07 · MOV-P02a · Timestamped Input Event Queue, Device IDs und Clock Mapping entwickeln; MOV-07 · MOV-P06 · SDL Gamepad Lifecycle, Mapping und Focus-Recovery härten

↳ [NEM · P0 · MOV-07 · MOV-P05 · Nemisis Sprint/Tactical Sprint, Slide/Dash und Settings wirksam anbinden](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/MOV.md#nem-03135b37)
Defaults/Benutzer-Overrides in Action Assets migrieren. Sprint vs. Tactical Sprint mit definierter Double-Tap/Toggle-Policy; kontextabhängige Jump/Dash/Slide Intents statt mehrere unabhängige physische Presses. HoldToSprint/ToggleAds wirklich konsumieren, Settings-UI benennt nicht implementierte Aim-Assist-Optionen korrekt; keine Aim-Assist-Implementierung ohne separate Fairnessentscheidung.

Abnahme: Aim-Assist-Verfügbarkeit getrennt von bloß gespeicherten Settings prüfen

**Quellcode / Bestand:** InputBindings.cpp bindet beide sprint actions an LeftShift bzw. LeftStick; JSON tactical_sprint LeftShiftDoubleTap, Space=Jump/DoubleJump/Mantle, B=Dash+Slide. GameApp::applyConfig("input") lädt nur GameSettings. MOV-F02/F18.

**Technische Schritte / Gate:**

- [ ] MOV-T01: single shift vs double tap ergibt 7,4 bzw. 8,6 m/s bei Legacy-Tuning
- [ ] Keyboard und Gamepad B/Space/A mit eindeutigem Intent Resolver
- [ ] Rebind, Reset Default und persistierte Settings Roundtrip
- [ ] Menu Confirm / Fire Release guard und Context-Switch Regression
- [ ] Aim-Assist-Verfügbarkeit getrennt von bloß gespeicherten Settings prüfen

**Native Abhängigkeiten:** MOV-07 · Versionierte Input Action Assets, Modifier, Trigger und Context Stack entwickeln; MOV-02 · Deterministischen Movement Intent-/Transition-Resolver entwickeln

↳ [ENG · P1 · MOV-07 · Radiale Deadzones, Response Curves und tickrate-unabhängigen Stick Look einführen](../tasks/MOV.md#eng-b6ebd5dd)
Raw radial deadzone vor sensitivity, remap (r−d)/(1−d), curve exponent/profile, outer deadzone und hysteresis. Look als degrees/sec * fixed dt, Mouse displacement ohne dt. Last meaningful activity pro Device statt first active action; Drift darf UI nicht umschalten.

Abnahme: Physische Gamepad-Tests, keine fiktiven Hardware-Ergebnisse

**Quellcode / Bestand:** InputCommandBuilder.cpp::readPlayerLookInput + InputBindings.cpp: look scale X 2,4, Y −2,0 Grad/Tick; threshold 0,06 nach scale; GameSettings speichert Deadzones/response curve, im untersuchten Builder nicht direkt verwendet. MOV-F07/F18/F21.

**Technische Schritte / Gate:**

- [ ] MOV-T13: 144°/s X und 120°/s Y aus Legacy 60 Hz kalibrieren; gleiche 1s Rotation bei 60/120/128 Hz
- [ ] Stick center/drift, deadzone edge, diagonale magnitude, full deflection
- [ ] Settings deadzones/response curve/ADS sensitivity wirken tatsächlich
- [ ] Mixed mouse/stick conservation und device switching hysteresis
- [ ] Physische Gamepad-Tests, keine fiktiven Hardware-Ergebnisse

**Native Abhängigkeiten:** MOV-07 · Versionierte Input Action Assets, Modifier, Trigger und Context Stack entwickeln; MOV-07 · MOV-P06 · SDL Gamepad Lifecycle, Mapping und Focus-Recovery härten

↳ [NEM · P0 · MOV-07 · MOV-P02b · Game Command Timeline auf Event-Sequenzen migrieren](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/MOV.md#nem-649efa77)
Event-Zeitfenster pro Tick und eindeutige Cursors; kurze Eingaben auch ohne Render-Tick erhalten, mehrere physische Presses explizit serialisierbar oder begrenzt als definierte Intents. Keine Wiederverwendung des neuesten held state rückwirkend für alle Catch-up-Ticks. Lastest-slot-wins nur bewusst erhalten.

Abnahme: Command timestamps/sequence und bounded overflow für späteres NET dokumentieren

**Quellcode / Bestand:** GameplayInputBuffer.cpp erfasst bool-OR, MouseDelta sum, stickPerTick; consumeTick konsumiert alle pending mouse deltas und edges beim ersten Tick, held aus latest actions.

**Technische Schritte / Gate:**

- [ ] MOV-T11: geordnete zwei Presses und Press/Release im selben Renderframe
- [ ] Mouse counts exact-once bei 30–240 FPS und hitches
- [ ] Held/edge/fire-tap/slot semantics getrennt testen
- [ ] Input Epoch bei menu, spawn, pause, disconnect; keine alten events
- [ ] Command timestamps/sequence und bounded overflow für späteres NET dokumentieren

**Native Abhängigkeiten:** MOV-07 · MOV-P02a · Timestamped Input Event Queue, Device IDs und Clock Mapping entwickeln; MOV-07 · Versionierte Input Action Assets, Modifier, Trigger und Context Stack entwickeln; MOV-07 · MOV-P05 · Nemisis Sprint/Tactical Sprint, Slide/Dash und Settings wirksam anbinden; MOV-07 · Radiale Deadzones, Response Curves und tickrate-unabhängigen Stick Look einführen

---

### 🎥 MOV-08 · Camera & Responsiveness

Pre-Simulation Pump, Late Look, Camera Timeline und Motion Settings

- **MOV-08 · MOV-P02c · Pre-Simulation-Input-Phase und Catch-up-Timing-Vertrag integrieren** · offen
- **MOV-08 · MOV-P09a · Predicted Aim und High-frequency Presentation Look trennen** · offen
- **MOV-08 · MOV-P09b · Collision-aware Camera Travel und visuelle Reconciliation verbessern** · offen
- **MOV-08 · Camera Feel, FOV/ADS und Reduced-Motion Profile ausbauen** · offen

↳ [ENG · P0 · MOV-08 · MOV-P02c · Pre-Simulation-Input-Phase und Catch-up-Timing-Vertrag integrieren](../tasks/MOV.md#eng-eef2b91b)
Kompatiblen onPollInput / PreSimulation-Callback hinzufügen, Input Pump vor anstehenden Ticks; Events anhand Zeitstempel den richtigen Tick-Intervallen zuordnen. Optionaler later pump für Presentation. Client Catch-up/Recovery von autoritativem Server-Tick trennen; PHY-08 besitzt Substep-Policy, Core später gemeinsame Scheduler. Keine heimlichen Server tick skips.

Abnahme: Client Recovery vs Server authority dokumentieren und mit PHY-08 abstimmen

**Quellcode / Bestand:** Application.cpp L33–49 fixed steps vor onFrame; GameApp::onFrame L1157 pollEvents, L1216 captureFrame; FixedStep maxFrameSeconds 0,25, bei 60 Hz bis ~15 Steps. MOV-F01.

**Technische Schritte / Gate:**

- [ ] Input-Poll vor Simulation in realer Application-Loop nachweisen
- [ ] Null-Tick und Multi-Tick Frames, 100/250-ms Hitch, Fokuswechsel
- [ ] Input-Event-Age bis consume messen, gleiche Counts und edge ownership
- [ ] Headless/Sandbox/Studio Delegates kompatibel; keine doppelten Event pumps
- [ ] Client Recovery vs Server authority dokumentieren und mit PHY-08 abstimmen

**Native Abhängigkeiten:** MOV-07 · MOV-P02a · Timestamped Input Event Queue, Device IDs und Clock Mapping entwickeln

↳ [NEM · P0 · MOV-08 · MOV-P09a · Predicted Aim und High-frequency Presentation Look trennen](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/MOV.md#nem-62b6d493)
Authoritative/predicted AimView, pending unconsumed local Look, cosmetic layer mit sequence cursors. Präsentation aus aktueller predicted view + tatsächlich noch nicht konsumierten Look-Deltas bilden (Pitch Clamp mit ordered events, kein doppeltes Addieren). Late update vor Render Extraction; Gameplay aim und Reticle/optische Kohärenz prüfen.

Abnahme: Keine zusätzliche Mouse Smoothing der eigentlichen Aim Rotation

**Quellcode / Bestand:** GameApp::onFixedTick wendet applyLook an; PlayerCameraRig::updateCameraRig folgt authoredView sofort, glättet nur kosmetische offsets; onFrame pollt neues Look, aber kein genereller late-look path. MOV-F10.

**Technische Schritte / Gate:**

- [ ] MOV-T16: pending delta erscheint in Presentation, nächster Tick konsumiert exakt einmal
- [ ] Pitch clamp, wrap ±180°, schnelle Richtungswechsel und ADS timing
- [ ] Reconciliation/respawn/focus epoch ohne doppelte Rotation
- [ ] 165/240-FPS Look Trace vs 60-Hz tick, Software- und reale Latenzmessung
- [ ] Keine zusätzliche Mouse Smoothing der eigentlichen Aim Rotation

**Native Abhängigkeiten:** MOV-08 · MOV-P02c · Pre-Simulation-Input-Phase und Catch-up-Timing-Vertrag integrieren; MOV-07 · MOV-P02b · Game Command Timeline auf Event-Sequenzen migrieren

↳ [NEM · P1 · MOV-08 · MOV-P09b · Collision-aware Camera Travel und visuelle Reconciliation verbessern](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/MOV.md#nem-6c46614c)
Sichere lokale Presentation Timeline; bestätigte Segmentpfade, keine Extrapolation durch Hindernisse. Kleine Correction Offsets nur visuell, große/invalid/teleport reset. Remote Snapshot Interpolation bleibt NET. RND Camera extraction und motion vectors an dieselbe Pose koppeln.

Abnahme: FP arms/world camera/reticle und RND frame extraction gleicher presentation state

**Quellcode / Bestand:** PlayerCameraRig.cpp L202–225 confirmedCameraTravel nur gerades ground/slide segment ohne hit/step/ramp/stance change, travel ≤0,5 m; offset=(alpha−1)*travel. GameApp nutzt dies nur unter bestimmten Rig/Match-Conditions.

**Technische Schritte / Gate:**

- [ ] 165/240 Render samples pro 60-Hz movement; pose age und smoothness messen
- [ ] Stairs/ramp/air/traversal, low roof, wall stop und stance transition
- [ ] Reconciliation correction darf Physics State nie zurückschreiben
- [ ] Respawn/teleport/map switch Camera reset
- [ ] FP arms/world camera/reticle und RND frame extraction gleicher presentation state

**Native Abhängigkeiten:** MOV-08 · MOV-P09a · Predicted Aim und High-frequency Presentation Look trennen; PHY-04 · Desired Motion / Resolved Collision als generischen Character-Vertrag schneiden; PHY-04 · Multi-Plane Sweep-and-Slide und bounded Contact Recovery stabilisieren; RND-06 · First-/Third-Person Rendering und Skinning-Presentation optimieren

↳ [NEM · P1 · MOV-08 · Camera Feel, FOV/ADS und Reduced-Motion Profile ausbauen](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/MOV.md#nem-92a725c2)
Authored Aim unverzögert, kosmetische Bob/Roll/Recoil/Sway/Landing/FOV je eigener Slider/Profile. Horizontal/vertical FOV und aspect ratio eindeutig, optics contract und reticle parity; bestätigtes Landing Event statt eigener unzuverlässiger Mode-Erkennung. Reduced Motion ohne Simulationseffekt.

Abnahme: Alle Effekte aus/aktiv => gleiche Gameplay States und Query Origins

**Quellcode / Bestand:** CameraRigTuning: eye 1,65/1,18; base vFOV 74°, sprint +5/tactical +7, slide +3,5, dash +4, wallrun +3, air +1,25; ADS 0,82 Winkelziel. VisualMotionScale beeinflusst mehrere, aber nicht alle Effekte.

**Technische Schritte / Gate:**

- [ ] FOV conversion und ADS profile bei 4:3/16:9/21:9 prüfen
- [ ] Alle camera effects separat 0..allowed und reduced motion
- [ ] Eye height aus confirmed stance; landing kick nur einmal
- [ ] Recoil/reticle aim presentation in FP, Owner/Accessibility review
- [ ] Alle Effekte aus/aktiv => gleiche Gameplay States und Query Origins

**Native Abhängigkeiten:** MOV-08 · MOV-P09b · Collision-aware Camera Travel und visuelle Reconciliation verbessern; MOV-04 · Bestätigte Stance Height und Landing Events in Nemisis übernehmen

RND übernimmt Present/Pacing und tatsächliche Renderextraktion:

↳ [ENG · P1 · RND-05 · Frame Pacing, Dynamic Resolution und Postprocessing härten](../tasks/RND.md#eng-055604f3)
Bestehende native Aufgabe bleibt kanonisch; siehe ergänzten MOV-Integrationsvertrag im Task.

↳ [ENG · P1 · RND-06 · First-/Third-Person Rendering und Skinning-Presentation optimieren](../tasks/RND.md#eng-f7ba1998)
Bestehende native Aufgabe bleibt kanonisch; siehe ergänzten MOV-Integrationsvertrag im Task.

---

### 🌐 MOV-09 · Prediction & State Contracts

Profile Hash, vollständiger Sim-State und Event Dedup

- **MOV-09 · MOV-P07a · Versioniertes, validiertes Movement Profile Asset definieren** · offen
- **MOV-09 · MOV-P07b · Gemeinsame Training-/Match-Profile und Compatibility Gate anbinden** · offen
- **MOV-09 · Kanonischen Movement State und vollständige Prediction Serialization migrieren** · offen
- **MOV-09 · Movement Events, Presentation Dedup und Animation-/Audio-Vertrag definieren** · offen

↳ [ENG · P0 · MOV-09 · MOV-P07a · Versioniertes, validiertes Movement Profile Asset definieren](../tasks/MOV.md#eng-baf0d5d9)
Canonical profile schema mit eindeutigen SI-Einheiten, schema/revision/hash, bounds/finite/cross-field checks, ability refs und tickrate. Seconds in Authoring, kanonische Tick deadlines mit dokumentierter rounding policy. AST Registry/Hot Reload nutzen; last-known-good bei Fehler. Keine neuen Defaults ohne Freigabe.

Abnahme: Studio/Game/SDK roundtrip mit verständlichem Fehlerbericht

**Quellcode / Bestand:** MovementTuning.hpp, MovementConfig.cpp numberOr, setTuning übernimmt direkt. JSON vs C++ air counter 25/26. PHY config enthält andere crouch heights/Gravity. MOV-F16/F22.

**Technische Schritte / Gate:**

- [ ] NaN/Inf, negative Werte, min>max, Caps, radius/height und timer bounds ablehnen
- [ ] Default JSON/C++ exakt reproduzieren, Abweichungen bewusst migrieren
- [ ] Cook key / profile fingerprint versionieren, lokale Sensitivity nicht einschließen
- [ ] Transactional reload nur im Development; eingefrorener Match profile
- [ ] Studio/Game/SDK roundtrip mit verständlichem Fehlerbericht

**Native Abhängigkeiten:** MOV-02 · Generisches Movement Framework auf PHY Desired Motion / Resolved Collision aufbauen; AST-03 · GUID, Revision und atomare Registry-Mounts einführen; AST-07 · Transaktionalen Reimport und Hot Reload mit Revision Swap entwickeln

↳ [NEM · P0 · MOV-09 · MOV-P07b · Gemeinsame Training-/Match-Profile und Compatibility Gate anbinden](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/MOV.md#nem-7f40aa9a)
Explizite gemeinsame, validierte Profile-Quelle in GameApp, MatchArena, PrivateMatch und server. Fingerprint aus profile/schema/tickrate/capsule/collision revision/ability params; Client mismatch ablehnen, live Match frozen. Development hot reload nur kontrolliert. Keine Änderung des bestehenden network protocol ohne koordinierte Migration.

Abnahme: Alte Protokollversion kontrolliert ablehnen/migrieren, NET-Gate dokumentieren

**Quellcode / Bestand:** GameApp lädt player_movement.json per ConfigRegistry; MatchArena konstruiert motor_ default, stepSeconds=1/60. LayoutFingerprint enthält Map-Geometrie/Spawn, nicht Movement Profile. MOV-F16.

**Technische Schritte / Gate:**

- [ ] MOV-T18: inkompatiblen Profile Hash vor Matchbeginn erkennen
- [ ] C++ 26 vs JSON 25 air counter bewusst auflösen und belegen
- [ ] Training/Private/Online gleicher Input => gleicher State bei gleicher World/Profile
- [ ] User Sensitivity/Camera effects nicht in autoritativen Hash
- [ ] Alte Protokollversion kontrolliert ablehnen/migrieren, NET-Gate dokumentieren

**Native Abhängigkeiten:** MOV-09 · MOV-P07a · Versioniertes, validiertes Movement Profile Asset definieren

↳ [NEM · P0 · MOV-09 · Kanonischen Movement State und vollständige Prediction Serialization migrieren](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/MOV.md#nem-9b0d04d7)
Ein versioniertes Schema für alle Sim-relevanten Felder, support anchor/revision, consumed intent IDs, timers/ability, tick/profile hash. Remote Präsentationsdaten separat. Roundtrip-/new-field completeness tests. Pending queue full/input gap semantics mit NET definieren; keine zweite Replay-Engine und keine dekorativen Daten als Authority.

Abnahme: 1200-byte packet contract und NET migration gemeinsam budgetieren

**Quellcode / Bestand:** SnapshotMessages.cpp speichert Basisteil, FacilityMatchCodec.cpp::visitTraversal ergänzt Timer/HoloStep/tech; FacilityMatchClient stellt Serverstate wieder her und replayt pending commands; PredictionHistory::reconcile ist Diagnose+Prune. MOV-F24.

**Technische Schritte / Gate:**

- [ ] MOV-T17/T18: full state encode/decode + replay gleiche Entscheidungen
- [ ] Jedes neu hinzugefügte Sim-Feld im canonical serializer und hash abdecken
- [ ] Local diagnostics vs tatsächlichen Match replay separat testen
- [ ] 120 pending queue, delayed/gapped commands, ack/prune und respawn prüfen
- [ ] 1200-byte packet contract und NET migration gemeinsam budgetieren

**Native Abhängigkeiten:** MOV-02 · MOV-P04 · Support, Locomotion, Stance, Traversal und Ability State entkoppeln; MOV-02 · Deterministischen Movement Intent-/Transition-Resolver entwickeln; MOV-09 · MOV-P07b · Gemeinsame Training-/Match-Profile und Compatibility Gate anbinden; PHY-09 · Canonical Physics State, deterministische Hashes und historische Query-Snapshots

↳ [ENG · P1 · MOV-09 · Movement Events, Presentation Dedup und Animation-/Audio-Vertrag definieren](../tasks/MOV.md#eng-fc60e4e4)
Immutable MovementEvent(character,tick,seq,type,magnitude,surface,position), stable predicted/confirmed/corrected/cancelled IDs. Präsentation konsumiert getrennte History; Simulation ohne Assets. Game liefert HoloStep/Gravity Boots cues. Kein VFX/Audio aus Replay doppelt, keine Animation blockiert autoritative Steuerung.

Abnahme: RND/Animation/Audio-Vertrag dokumentieren, keine parallele Effect-Registry

**Quellcode / Bestand:** MovementTech.hpp timer/flags, GameApp updateCharacterAnimation und audio onTick; Kamera berechnet eigene Landung. Replay kann dieselben Schritte neu ausführen.

**Technische Schritte / Gate:**

- [ ] MOV-T17: ack/replay derselben Jump/Slide/Wallrun events ohne Double-Trigger
- [ ] Confirmed Landing Event mit impact/surface, camera/audio/animation consumer
- [ ] Cancellation/rollback und respawn epoch idempotent
- [ ] Headless ohne Render/Audio gleiche Simulation
- [ ] RND/Animation/Audio-Vertrag dokumentieren, keine parallele Effect-Registry

**Native Abhängigkeiten:** MOV-02 · Generisches Movement Framework auf PHY Desired Motion / Resolved Collision aufbauen; MOV-02 · Deterministischen Movement Intent-/Transition-Resolver entwickeln; MOV-09 · Kanonischen Movement State und vollständige Prediction Serialization migrieren

AST und PHY besitzen die entsprechenden Registry-/State-Verträge:

↳ [ENG · P0 · AST-03 · GUID, Revision und atomare Registry-Mounts einführen](../tasks/AST.md#eng-73a3d481)
Bestehende native Aufgabe bleibt kanonisch; siehe ergänzten MOV-Integrationsvertrag im Task.

↳ [ENG · P1 · AST-07 · Transaktionalen Reimport und Hot Reload mit Revision Swap entwickeln](../tasks/AST.md#eng-b3510e93)
Bestehende native Aufgabe bleibt kanonisch; siehe ergänzten MOV-Integrationsvertrag im Task.

↳ [ENG · P0 · PHY-09 · Canonical Physics State, deterministische Hashes und historische Query-Snapshots](../tasks/PHY.md#eng-146543f4)
Bestehende native Aufgabe bleibt kanonisch; siehe ergänzten MOV-Integrationsvertrag im Task.

---

### 🛠️ MOV-10 · Studio Movement Designer

Inspector, Input Editor, Replay/A-B und Roundtrip

- **MOV-10 · MOV-P10a · Movement Inspector und Character Controller Profile Designer integrieren** · offen
- **MOV-10 · Input Mapping Editor, Deadzone-/Sensitivity-Preview und Context Diagnostics ergänzen** · offen
- **MOV-10 · MOV-P10b · Movement Laboratory, Replay Timeline und Profile A/B in Diagnostics** · offen

↳ [STU · P1 · MOV-10 · MOV-P10a · Movement Inspector und Character Controller Profile Designer integrieren](../../studio/tasks/MOV.md#stu-8dd68d5a)
In bestehendem Character Workspace Profile auswählen/editieren: Ground/Air/Jump/Stance/Slide/Dash/Wallrun/Mantle, Surface/Physics-Links; typed Komponenten statt sofort universal graph. Live validation, atomic commit/undo/reload, read-only match profiles. Capsule und preview nutzen Engine Motor; keine eigene Studio-Simulation.

Abnahme: Native Owner/HiDPI und CPU contracts getrennt abnehmen

**Quellcode / Bestand:** tools/world_editor/workspaces/character/CharacterWorkspace.cpp, WorkspaceTabs.cpp (World/Character/Animation/Content/Diagnostics), Character Preview/Skeleton/Grip vorhanden; Movement Designer nicht nachgewiesen.

**Technische Schritte / Gate:**

- [ ] Profile editor, create/edit/undo/redo/save/reopen, validation and error display
- [ ] Walk/Sprint/Acceleration, separate braking, jump h/apex, ability curves sichtbar
- [ ] PHY Inspector und AST Registry/Hot Reload wiederverwenden
- [ ] Echte Engine-Simulation und Nemisis consumer roundtrip
- [ ] Native Owner/HiDPI und CPU contracts getrennt abnehmen

**Native Abhängigkeiten:** MOV-09 · MOV-P07a · Versioniertes, validiertes Movement Profile Asset definieren; MOV-02 · Generisches Movement Framework auf PHY Desired Motion / Resolved Collision aufbauen; PHY-10 · PHY-P10b · Physics Inspector, Collision Authoring und Debug Draw in vorhandene Views integrieren; AST-09 · Content Import Wizard und transaktionalen Reimport integrieren

↳ [STU · P1 · MOV-10 · Input Mapping Editor, Deadzone-/Sensitivity-Preview und Context Diagnostics ergänzen](../../studio/tasks/MOV.md#stu-9d15007f)
Typisierte Action Assets bearbeiten (bindings, contexts, conflict detection, triggers, curves); live device preview und cm/360 unter definierten assumptions, raw/processed stick graph, profile validation. Bindings exportieren/importieren; keine Hardwaredaten erfinden. Preview nutzt gleiche runtime modifiers.

Abnahme: Native Controller/HiDPI/Owner-Gate mit realem Gerät

**Quellcode / Bestand:** Bestehende native Character/Diagnostics/Content Views; Input Action Assets sind MOV-07-Aufgabe, kein separates Binding-Format im Editor.

**Technische Schritte / Gate:**

- [ ] Keyboard layout/scancode/logical binding und conflicts sichtbar
- [ ] Device instance/hotplug/raw→processed axis und deadzone graph
- [ ] Double tap / hold / toggle / context preview
- [ ] Save/open/rebind defaults, input epoch und undo prüfen
- [ ] Native Controller/HiDPI/Owner-Gate mit realem Gerät

**Native Abhängigkeiten:** MOV-07 · Versionierte Input Action Assets, Modifier, Trigger und Context Stack entwickeln; MOV-07 · Radiale Deadzones, Response Curves und tickrate-unabhängigen Stick Look einführen; MOV-10 · MOV-P10a · Movement Inspector und Character Controller Profile Designer integrieren

↳ [STU · P1 · MOV-10 · MOV-P10b · Movement Laboratory, Replay Timeline und Profile A/B in Diagnostics](../../studio/tasks/MOV.md#stu-cbbad4f3)
Gemeinsame headless fixtures und Dev Range routes konsumieren: trajectory/capsule/contact overlay, speed graph, input age, requested/pre/post velocity, support/ability reason, tick-step/pause/replay, profile A/B. Graph-Compiler nur Research nach typisierten Operationen. Keine Mockmetriken im Live Inspector.

Abnahme: Studio→Nemisis→Server consumer trace parity + native usability review

**Quellcode / Bestand:** DiagnosticsWorkspace.cpp zeigt bisher Render-/Resources-/Project-Daten; existing Movement-Lab ist Game-Task und PHY Debug Draw vorhanden.

**Technische Schritte / Gate:**

- [ ] Echte Movement Trace-Daten, Tick/Revision/Profile hash und first divergence sichtbar
- [ ] Acceleration, jump, slide, wallrun, traversal lab aus gemeinsamen fixtures
- [ ] Play/pause/single tick und A/B replay mit gleichen inputs
- [ ] RND/PHY debug draw und vorhandenen Diagnostics Workspace nutzen
- [ ] Studio→Nemisis→Server consumer trace parity + native usability review

**Native Abhängigkeiten:** MOV-10 · MOV-P10a · Movement Inspector und Character Controller Profile Designer integrieren; MOV-00 · MOV-P01 · Movement-/Input-/Camera-Baseline mit echten Tick-Traces erfassen; MOV-09 · Movement Events, Presentation Dedup und Animation-/Audio-Vertrag definieren; RND-08 · Renderer-Diagnostik und Authoring in bestehende Studio-Views integrieren

Bereits vorhandene Studio-Gates:

↳ [STU · P1 · PHY-10 · PHY-P10b · Physics Inspector, Collision Authoring und Debug Draw in vorhandene Views integrieren](../../studio/tasks/PHY.md#stu-f1c84b48)
Bestehende native Aufgabe bleibt kanonisch; siehe ergänzten MOV-Integrationsvertrag im Task.

↳ [STU · P0 · Native Owner-/HiDPI-Abnahme durchführen](../../studio/tasks/BASE.md#stu-01348655)
Bestehende native Aufgabe bleibt kanonisch; siehe ergänzten MOV-Integrationsvertrag im Task.

---

### 🏁 MOV-11 · Production Acceptance

Regression, Hardware, 6v6, SDK und Owner-Gates

- **MOV-11 · Movement Production Acceptance mit Input-, Camera-, Match- und Owner-Gates abnehmen** · offen

↳ [NEM · P0 · MOV-11 · Movement Production Acceptance mit Input-, Camera-, Match- und Owner-Gates abnehmen](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/MOV.md#nem-9c8f3d71)
Vollständige Regression, Software Input Latency und physische Input-to-Photon-Messung, echte Keyboard/Maus/Gamepad, 30/60/144/165/240 render, 60 baseline und 120/128 candidates; 12-player Match mit PHY/NET Gates. Hardware/Build/Map/Profile exact, P50/P95/P99 und first divergence. Owner-Spielgefühl separat.

Abnahme: Native Studio/SDK/Consumer, reale Hardware und Owner-Akzeptanz separat dokumentieren

**Quellcode / Bestand:** Bestehende Movement-/Input-/Camera-/Greybox- und Prediction-Tests sind Ausgangspunkt, nicht frisch ausgeführt. MOV-T01–18 plus Config/Device/queue cases. Keine automatische Freigabe höherer Tickrate.

**Technische Schritte / Gate:**

- [ ] Alle MOV-T01–18 und zusätzliche Regressionen mit reproduzierbaren Traces
- [ ] P99-Ziele (Vorschlag) Input 0,10 ms/pump, policy 0,10 ms/tick, PHY 0,20 ms, camera 0,10 ms; keine Messung ohne Hardware
- [ ] Mouse counts/edges/ability dedup und same-build critical state parity
- [ ] Frame hitch, focus/disconnect, packet loss und 6v6; 60/120/128 getrennt bewerten
- [ ] Native Studio/SDK/Consumer, reale Hardware und Owner-Akzeptanz separat dokumentieren

**Native Abhängigkeiten:** MOV-05 · MOV-P08c · Slide, Rampen-Gravity, Carving und Exit Policies modularisieren; MOV-05 · Dash Ability Duration, Richtung, Impuls und Ground/Air-Policy finalisieren; MOV-05 · MOV-P08d · Wallrun Contact Frame, Continuity und Wall Jump Policy; MOV-06 · Mantle- und Vault-Profile mit Momentum-preserving Exit evaluieren; MOV-08 · Camera Feel, FOV/ADS und Reduced-Motion Profile ausbauen; MOV-09 · Kanonischen Movement State und vollständige Prediction Serialization migrieren; MOV-09 · Movement Events, Presentation Dedup und Animation-/Audio-Vertrag definieren; MOV-10 · MOV-P10b · Movement Laboratory, Replay Timeline und Profile A/B in Diagnostics; MOV-10 · Input Mapping Editor, Deadzone-/Sensitivity-Preview und Context Diagnostics ergänzen; PHY-11 · Physics Production Acceptance und Server-/Movement-/SDK-Gates abnehmen; Reproduzierbaren vollständigen Match-Test erstellen/prüfen

Gemeinsame Production-Gates:

↳ [ENG · P0 · PHY-11 · Physics Production Acceptance und Server-/Movement-/SDK-Gates abnehmen](../tasks/PHY.md#eng-4082939a)
Bestehende native Aufgabe bleibt kanonisch; siehe ergänzten MOV-Integrationsvertrag im Task.

↳ [NEM · P0 · Reproduzierbaren vollständigen Match-Test erstellen/prüfen](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/BASE.md#nem-7893fa02)
Bestehende native Aufgabe bleibt kanonisch; siehe ergänzten MOV-Integrationsvertrag im Task.

↳ [NEM · P1 · Movement-Lab: Mantle, Slide, Rampen und Kamera](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/BASE.md#nem-f70610b7)
Bestehende native Aufgabe bleibt kanonisch; siehe ergänzten MOV-Integrationsvertrag im Task.

---

### 🔗 Einstiegspakete MOV-P01 bis P10

- **MOV-P01** · Baseline / Movement Lab
- **MOV-P02a/b/c** · InputEvent Queue, Command Timeline und Pre-Sim Pump
- **MOV-P03a/b/c** · Speed Cap, Diagonal Input und PHY Response Consumer
- **MOV-P04** · Support-/Ability-State und Transition
- **MOV-P05** · Sprint-/Tactical-Sprint-Bindings
- **MOV-P06** · Gamepad Mapping und Lifecycle
- **MOV-P07a/b** · Movement Profile Asset und Match Compatibility
- **MOV-P08a/b/c/d** · mechanische Extraktion, HoloStep, Slide, Wallrun
- **MOV-P09a/b** · High-frequency Look und sichere Camera Presentation
- **MOV-P10a/b** · Studio Inspector / Movement Laboratory

---

<a name="kapitel-13"></a>

## 📚 Quellen & Belege

- [docs/recovery/ROADMAP.md](https://github.com/YoungJibbit95/Novacore-Engine/blob/main/docs/recovery/ROADMAP.md)
- [docs/architecture/MODULAR_ARCHITECTURE.md](https://github.com/YoungJibbit95/Novacore-Engine/blob/main/docs/architecture/MODULAR_ARCHITECTURE.md)
- [docs/recovery/PROGRESS.md](https://github.com/YoungJibbit95/Novacore-Engine/blob/main/docs/recovery/PROGRESS.md)
- [Issue #6](https://github.com/YoungJibbit95/Novacore-Engine/issues/6)

- [Asset-CMake](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/assets/CMakeLists.txt)
- [Asset Technology](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/cmake/AssetTechnology.cmake)
- [Asset Roadmap / Docs](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/docs/12_ASSET_PIPELINE_STREAMING.md)
- [Modular Architecture](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/docs/architecture/MODULAR_ARCHITECTURE.md)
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

**MOV · Quellcode-Audit (05.12.2026, feste Revisionen)**

- [Application.cpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/core/Application.cpp)
- [Application.hpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/include/novacore/core/Application.hpp)
- [FixedStep.cpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/core/FixedStep.cpp)
- [Window.cpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/platform/Window.cpp)
- [InputAction.hpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/include/novacore/platform/InputAction.hpp)
- [InputAction.cpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/platform/InputAction.cpp)
- [Input.cpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/platform/Input.cpp)
- [PhysicsSystem.hpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/include/novacore/physics/PhysicsSystem.hpp)
- [MovementSystem.cpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/movement/MovementSystem.cpp)
- [MovementSystem.hpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/include/nemisis/movement/MovementSystem.hpp)
- [MovementTuning.hpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/include/nemisis/movement/MovementTuning.hpp)
- [MovementTech.hpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/include/nemisis/movement/MovementTech.hpp)
- [MovementConfig.cpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/movement/MovementConfig.cpp)
- [player_movement.json](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/configs/movement/player_movement.json)
- [FacilityMotor.cpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/movement/FacilityMotor.cpp)
- [LandingImpact.hpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/movement/LandingImpact.hpp)
- [SlideDynamics.cpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/movement/surfaces/SlideDynamics.cpp)

---

<a name="kapitel-14"></a>

## 🧭 NET · Roadmap / native Arbeitspakete

**NET-00 bis NET-12 · Entwicklungsreihenfolge und Abnahme.** Reihenfolge ist eine fachliche Gliederung, keine Deadline. Unabhängige ready Slices können parallel arbeiten; native Abhängigkeiten sind verbindlich, offene spätere Core/Animation/Server-Verträge nicht fiktiv als Tasks anlegen.

- **NET-00 · Baseline & Diagnostics** · Reproduzierbare Network- und Match-Messungen
- **NET-01 · Command Correctness** · Input Scheduling, Gaps und Recovery
- **NET-02 · Transport Foundation** · UDP-Verträge und Backend-Evaluation
- **NET-03 · Protocol & Security** · Message Channels, Session Lifecycle und Validation
- **NET-04 · Network Timing** · Clock Sync, Input Time und Presentation Timeline
- **NET-05 · Prediction & Reconciliation** · State Schema, Replay und Correction
- **NET-06 · Remote Presentation** · Snapshot History, Interpolation und Animation
- **NET-07 · Snapshot Replication** · Baselines, Deltas und Lifecycle
- **NET-08 · Bandwidth & Relevance** · Quantization, Interest und Pacing
- **NET-09 · Lag Compensation** · Validated Time und Fractional History
- **NET-10 · Hitbox & Query Technology** · Gameplay Pose und gemeinsame Collision
- **NET-11 · Network Laboratory** · Impairment, Studio und Trace Tools
- **NET-12 · Production Acceptance** · 6v6, WAN, Performance und Fairness

- **NET-00 · Baseline & Diagnostics · 0/1 neue lokale Tasks** · 0 %
- **NET-01 · Command Correctness · 0/1 neue lokale Tasks** · 0 %
- **NET-02 · Transport Foundation · 0/3 neue lokale Tasks** · 0 %
- **NET-03 · Protocol & Security · 0/3 neue lokale Tasks** · 0 %
- **NET-04 · Network Timing · 0/2 neue lokale Tasks** · 0 %
- **NET-05 · Prediction & Reconciliation · 0/1 neue lokale Tasks** · 0 %
- **NET-06 · Remote Presentation · 0/1 neue lokale Tasks** · 0 %
- **NET-07 · Snapshot Replication · 0/3 neue lokale Tasks** · 0 %
- **NET-08 · Bandwidth & Relevance · 0/3 neue lokale Tasks** · 0 %
- **NET-09 · Lag Compensation · 0/1 neue lokale Tasks** · 0 %
- **NET-12 · Production Acceptance · 0/1 neue lokale Tasks** · 0 %

### NET-00 · Baseline & Diagnostics

**Ziel:** Reproduzierbare Network- und Match-Messungen. **Geplant**

**P0** **NET-P01 · Packet-/Command-/Snapshot-Trace und Network-Metriken etablieren**

**Ist:** Protocol.cpp, LocalDatagram.cpp, FacilityMatch.cpp::RoundStats; die vorhandenen Stats messen Tickzeit und versuchte Snapshot-Sends, nicht die tatsächliche Delivery.

**Umsetzung:** Gemeinsames Trace-Schema mit Connection/Match-Epoch, Paketfolge, Commandfolge, Receive/Execute-Zeit, Snapshot-/Baseline-ID und Fehlergrund. Begrenzte Ringbuffers; monotone Zeiten, Export ohne Session-Geheimnisse.

**Abhängigkeiten:** Audit/Quellcode-Baseline.

↳ [ENG · P0 · NET-00 · NET-P01 · Packet-/Command-/Snapshot-Trace und Network-Metriken etablieren](../tasks/NET.md#eng-74e479b8)
Technischer Task mit nativen Subtasks; vollständige Abnahme im Task-Detail.

- [ ] P50/P95/P99 und Peak je Decode/Dispatch/Encode/Query/Replay getrennt
- [ ] Sent/received/dropped/rejected, Queue Age und Reordering zählen
- [ ] Trace-Korrelation bis zur Presentation
- [ ] Headless-Export und deterministische Fixtures
- [ ] Overhead und Speicher messen

**Gemeinsame Aufgaben (keine neuen IDs):**

↳ [NEM · P0 · Reproduzierbaren vollständigen Match-Test erstellen/prüfen](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/BASE.md#nem-7893fa02)
Gemeinsamer kanonischer Task; NET nutzt dieselbe ID und ergänzt die Consumer-Abnahme.

### NET-01 · Command Correctness

**Ziel:** Input Scheduling, Gaps und Recovery. **Geplant**

**P0** **NET-P02a · Command Sequence, Target Tick und Deadline-Vertrag**

**Ist:** Protocol.hpp / SequenceBuffer.hpp; FacilityMatch.cpp: ack+1; MatchSimulation.cpp: leere Eingabe bei Lücke.

**Umsetzung:** Generischen bounded Command Receive/Execution Buffer definieren. Packet receipt getrennt von Apply/Skip ACK, stable event sequence aus MOV. Eine autoritative Zeitschritt-Ausführung pro Tick; keine zusätzliche alte Simulation.

**Abhängigkeiten:** ENG · P0 | NET-00 · NET-P01 · Packet-/Command-/Snapshot-Trace und Network-Metriken etablieren

↳ [ENG · P0 · NET-01 · NET-P02a · Command Sequence, Target Tick und Deadline-Vertrag](../tasks/NET.md#eng-412261b0)
Technischer Task mit nativen Subtasks; vollständige Abnahme im Task-Detail.

- [ ] Sequenz und Serverzeit separat
- [ ] Duplikate und Reordering deterministisch
- [ ] Deadline und Window prüfen
- [ ] Apply/Skip-ACK und Recovery reason
- [ ] NET-T01–04 und Sequence-Grenzen

### NET-02 · Transport Foundation

**Ziel:** UDP-Verträge und Backend-Evaluation. **Geplant**

**P0** **Datagram-Socket Status, Payload Budget und begrenzte Receive-Batches härten**

**Ist:** LocalDatagram.cpp: optional receive verschmilzt WouldBlock, temporären Fehler und Reject; send void, max 4096 B; Protocol 64 KiB und Match 1200 B.

**Umsetzung:** Kompatiblen Result-Vertrag (Received/WouldBlock/Rejected/Transient/Fatal) und Send-Outcome definieren, bounded drain, Budget-Abgleich vor Ausgabe. Unveränderten IPv4-/Loopback-Pfad behalten.

**Abhängigkeiten:** ENG · P0 | NET-00 · NET-P01 · Packet-/Command-/Snapshot-Trace und Network-Metriken etablieren

↳ [ENG · P0 · NET-02 · Datagram-Socket Status, Payload Budget und begrenzte Receive-Batches härten](../tasks/NET.md#eng-6ee955f2)
Technischer Task mit nativen Subtasks; vollständige Abnahme im Task-Detail.

- [ ] Rejected stoppt nicht gesamte Poll-Phase
- [ ] WouldBlock beendet Poll
- [ ] Sendeerfolg vs. Drop messbar
- [ ] Boundary/oversize/temporäre Fehler Fixtures
- [ ] Kein unnötiger Heap im heißen Pfad ohne Messung

**P0** **Schmales Transport Interface mit Local/InMemory/Test Backends**

**Ist:** Client.cpp und Server.cpp sind Grundgerüste; tatsächliche Session in Nemisis FacilityMatch.

**Umsetzung:** INetworkTransport über Open/Connect/Accept/Poll/Send/Stats/PayloadBudget; Transport kapselt Native IDs und Besitz. Legacy UDP plus InMemory und deterministischer Impairment Adapter. Kein doppeltes Reliability-System.

**Abhängigkeiten:** ENG · P0 | NET-02 · Datagram-Socket Status, Payload Budget und begrenzte Receive-Batches härten

↳ [ENG · P0 · NET-02 · Schmales Transport Interface mit Local/InMemory/Test Backends](../tasks/NET.md#eng-168fbc87)
Technischer Task mit nativen Subtasks; vollständige Abnahme im Task-Detail.

- [ ] Bestehende Public APIs kompatibel
- [ ] Headless und Windows/Linux-Testpfade
- [ ] Lifecycle/Send/Receive Contract Tests
- [ ] bounded queues und klare Ownership
- [ ] Identische Testnachrichten je Backend

**P1** **NET-P05 · GameNetworkingSockets optional als Production-Kandidat evaluieren**

**Ist:** Vorgeschlagene Library: ValveSoftware/GameNetworkingSockets; bestehender UDP bleibt Vergleich. QUIC nur Alternative, keine parallel implementierte Production-Library.

**Umsetzung:** Pin/License/Build und Schutz-/Identity-Vertrag prüfen, optionalen privaten Adapter mit vorhandenen Match Consumer-Tests pilotieren; native Reliability, Lane/Pacing und Stats verwenden, Steam-Relay/Account nicht voraussetzen.

**Abhängigkeiten:** ENG · P0 | NET-02 · Schmales Transport Interface mit Local/InMemory/Test Backends; NEM · P0 | NET-00 · NET-P01 · Historische 6v6-Baseline mit heutiger Revision wiederholen

↳ [ENG · P1 · NET-02 · NET-P05 · GameNetworkingSockets optional als Production-Kandidat evaluieren](../tasks/NET.md#eng-26b6f83e)
Technischer Task mit nativen Subtasks; vollständige Abnahme im Task-Detail.

- [ ] 1v1 und 6v6 identische Regeln
- [ ] Transport-Latenz/Loss/CPU/Bytes und Build-Größe messen
- [ ] Security-/Identity-Review
- [ ] IPv6/DNS/Endpoint Lifecycle evaluieren
- [ ] Entscheidung mit Evidenz statt automatischer Adoption

### NET-03 · Protocol & Security

**Ziel:** Message Channels, Session Lifecycle und Validation. **Geplant**

**P0** **Message Delivery Classes und getrennte ACK-Ebenen schneiden**

**Ist:** Protocol.cpp hat 32-bit ACK-Maske, 1024 Sent Slots und Reliable-Flag, aber keinen vollständigen Retry-/Payload-Scheduler.

**Umsetzung:** Transport ACK, message application, command apply/skip und reconstructed baseline separat. Sequenced Input, latest-useful Snapshot, zuverlässiger Lifecycle und Gameplay Events; native Backend-Reliability statt doppelter Retry-Queue.

**Abhängigkeiten:** ENG · P0 | NET-02 · Schmales Transport Interface mit Local/InMemory/Test Backends; ENG · P0 | NET-01 · NET-P02a · Command Sequence, Target Tick und Deadline-Vertrag

↳ [ENG · P0 · NET-03 · Message Delivery Classes und getrennte ACK-Ebenen schneiden](../tasks/NET.md#eng-6dc80feb)
Technischer Task mit nativen Subtasks; vollständige Abnahme im Task-Detail.

- [ ] Wrap und Session Window
- [ ] Loss/Reorder/Dup pro Channel
- [ ] Kein HOL durch veraltete Snapshot-Nachricht
- [ ] Delivery Errors sichtbar
- [ ] Backend/legacy Verträge dokumentieren

**P1** **Geschützte Session-, Connection- und Epoch-Verträge integrieren**

**Ist:** FacilityMatch Challenge/Token ist Endpoint-gebunden, FNV Checksum nicht kryptografisch; kein nachgewiesener geschützter Transport.

**Umsetzung:** Etablierte Security/Transport Library für Authentizität und Integrität, geprüfte Peer Identity. Connection State Machine getrennt von Match Rules. Bounded Admission und Ressourcen, Session-/Round-Epoch, Replay-Protection, kontrollierte Fehler. Keine eigene Kryptografie.

**Abhängigkeiten:** ENG · P1 | NET-02 · NET-P05 · GameNetworkingSockets optional als Production-Kandidat evaluieren; ENG · P0 | NET-03 · Message Delivery Classes und getrennte ACK-Ebenen schneiden

↳ [ENG · P1 · NET-03 · Geschützte Session-, Connection- und Epoch-Verträge integrieren](../tasks/NET.md#eng-19ca9db9)
Technischer Task mit nativen Subtasks; vollständige Abnahme im Task-Detail.

- [ ] Security Review und Tests vor Internet-Freigabe
- [ ] alte Epoch-Nachrichten abweisen
- [ ] Timeout/Close und Recovering unterscheidbar
- [ ] begrenzte Nachrichten-/Verbindungsbudgets
- [ ] Reconnect-Schnittstelle für Bereich 06, keine Account-/Matchmaking-Zusage

**P0** **Versionierte Codec-/Parser-Validierung und Paketgrenzen vereinheitlichen**

**Ist:** BitStream.cpp: byteorientiert, finish() kopiert; Protocol.cpp und SnapshotReplication.cpp; MatchCodec trennt eigene Versionen.

**Umsetzung:** Explizite Schemaversionen, bounded Writer/Reader, Span-basierte Reads, kumulierte Bytebudgets vor Allokationen und Veröffentlichung, Fehlerklassen. Vorhandene Little-Endian- und Checksum-Fixtures erhalten.

**Abhängigkeiten:** ENG · P0 | NET-02 · Datagram-Socket Status, Payload Budget und begrenzte Receive-Batches härten; ENG · P0 | NET-00 · NET-P01 · Packet-/Command-/Snapshot-Trace und Network-Metriken etablieren

↳ [ENG · P0 · NET-03 · Versionierte Codec-/Parser-Validierung und Paketgrenzen vereinheitlichen](../tasks/NET.md#eng-02b6bcb8)
Technischer Task mit nativen Subtasks; vollständige Abnahme im Task-Detail.

- [ ] Malformed/truncated/trailing/unknown versions
- [ ] Counts/Ranges/Finiteness und Gesamtbytes prüfen
- [ ] Version-/Generation-/Epoch-Parität
- [ ] Encode- und Decode-Limits gleich
- [ ] Fuzz/Sanitizer und Worst-Case MTU

**Gemeinsame Aufgaben (keine neuen IDs):**

↳ [NEM · P0 · MOV-09 · MOV-P07b · Gemeinsame Training-/Match-Profile und Compatibility Gate anbinden](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/MOV.md#nem-7f40aa9a)
Gemeinsamer kanonischer Task; NET nutzt dieselbe ID und ergänzt die Consumer-Abnahme.

↳ [ENG · P0 · AST-06 · Versionierte Asset-Packages und Client-/Server-Closure pilotieren](../tasks/AST.md#eng-adb82a30)
Gemeinsamer kanonischer Task; NET nutzt dieselbe ID und ergänzt die Consumer-Abnahme.

### NET-04 · Network Timing

**Ziel:** Clock Sync, Input Time und Presentation Timeline. **Geplant**

**P0** **NET-P04a · Monotone Network Clock und RTT/Jitter-Schätzung entwickeln**

**Ist:** FacilityMatchClient.cpp: observedTick aus Playback, frame.tick; keine gemeinsame Clock-Domain-Schätzung.

**Umsetzung:** Clock estimator mit Server-Tick, Send/Receive-Timestamps, RTT-Variation, Drift und Unsicherheit. RTT/2 nur symmetrische Näherung. Keine Client-Wallclock als Authority.

**Abhängigkeiten:** ENG · P0 | NET-00 · NET-P01 · Packet-/Command-/Snapshot-Trace und Network-Metriken etablieren; ENG · P0 | NET-02 · Schmales Transport Interface mit Local/InMemory/Test Backends

↳ [ENG · P0 · NET-04 · NET-P04a · Monotone Network Clock und RTT/Jitter-Schätzung entwickeln](../tasks/NET.md#eng-1b3ccc99)
Technischer Task mit nativen Subtasks; vollständige Abnahme im Task-Detail.

- [ ] Seeded Clock/Drift Fixtures
- [ ] asymmetrische Verzögerung
- [ ] RTT/Jitter getrennt von Relay-Hold
- [ ] monotone Timeline mit Epoch-Reset
- [ ] Confidence und invalid samples protokollieren

**P0** **Fractional Simulation Time und gemeinsame Presentation-/Command-Zeitreferenzen**

**Ist:** Engine InterpolationBuffer::sampleFractional vorhanden, RemoteMatchPlayback::observedTick rundet cursor.

**Umsetzung:** SimulationTime tick + fraction, eindeutig getrennte Input-, Target-, Execution-, Snapshot-, Presentation- und Query-Zeitdomänen. Validierte Abbildung und gemeinsame Sampling-Metadaten.

**Abhängigkeiten:** ENG · P0 | NET-04 · NET-P04a · Monotone Network Clock und RTT/Jitter-Schätzung entwickeln; ENG · P0 | NET-01 · NET-P02a · Command Sequence, Target Tick und Deadline-Vertrag; ENG · P0 | MOV-07 · MOV-P02a · Timestamped Input Event Queue, Device IDs und Clock Mapping entwickeln

↳ [ENG · P0 · NET-04 · Fractional Simulation Time und gemeinsame Presentation-/Command-Zeitreferenzen](../tasks/NET.md#eng-f8cab6ad)
Technischer Task mit nativen Subtasks; vollständige Abnahme im Task-Detail.

- [ ] Fractional Samples und Diskontinuitäten
- [ ] Clock Mapping Grenzen und Reset
- [ ] Keine Vermischung von packet/command/serverTick
- [ ] sample time und age tracebar
- [ ] NET-T10/T12

### NET-05 · Prediction & Reconciliation

**Ziel:** State Schema, Replay und Correction. **Geplant**

**P0** **NET-P07a · Generisches Reconciliation-/Replay-Framework begrenzen**

**Ist:** PredictionHistory.hpp: 256 Samples; FacilityMatchClient übernimmt newest authority und replayt pending, zwei getrennte Pfade.

**Umsetzung:** Generisches Framework auf MOV canonical state und PHY immutable state aufbauen. Replay Work Budget, Hard Resync und Fehlerklassen; Prediction muss keine allgemeine Rigid-Body-Welt zurückspulen.

**Abhängigkeiten:** ENG · P0 | NET-01 · NET-P02a · Command Sequence, Target Tick und Deadline-Vertrag; ENG · P0 | NET-04 · Fractional Simulation Time und gemeinsame Presentation-/Command-Zeitreferenzen; NEM · P0 | MOV-09 · Kanonischen Movement State und vollständige Prediction Serialization migrieren; ENG · P0 | PHY-09 · Canonical Physics State, deterministische Hashes und historische Query-Snapshots

↳ [ENG · P0 · NET-05 · NET-P07a · Generisches Reconciliation-/Replay-Framework begrenzen](../tasks/NET.md#eng-259fd190)
Technischer Task mit nativen Subtasks; vollständige Abnahme im Task-Detail.

- [ ] Position/Velocity/Support/Stance/Ability/View/Life getrennt vergleichen
- [ ] Replay count und Zeit messen
- [ ] History fehlt → kontrollierter Resync
- [ ] Cross-platform und same-build parity
- [ ] Keine doppelten State-Mutationen

**Gemeinsame Aufgaben (keine neuen IDs):**

↳ [NEM · P0 · MOV-09 · Kanonischen Movement State und vollständige Prediction Serialization migrieren](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/MOV.md#nem-9b0d04d7)
Gemeinsamer kanonischer Task; NET nutzt dieselbe ID und ergänzt die Consumer-Abnahme.

↳ [ENG · P1 · MOV-09 · Movement Events, Presentation Dedup und Animation-/Audio-Vertrag definieren](../tasks/MOV.md#eng-fc60e4e4)
Gemeinsamer kanonischer Task; NET nutzt dieselbe ID und ergänzt die Consumer-Abnahme.

### NET-06 · Remote Presentation

**Ziel:** Snapshot History, Interpolation und Animation. **Geplant**

**P1** **NET-P06a · Mehrsample-Playback, Jitter Buffer und bounded Extrapolation**

**Ist:** InterpolationBuffer.hpp bietet fractional sample; SnapshotInterpolation.cpp und RemoteMatchPlayback halten unterschiedliche Pfade.

**Umsetzung:** Vorhandenen Engine Buffer verwenden, begrenzte ältere gültige Samples, Adaptive Delay nach arrival/underrun, Staleness-/Extrapolation-Regeln und diskontinuierliche Lifecycle-Ereignisse.

**Abhängigkeiten:** ENG · P0 | NET-04 · Fractional Simulation Time und gemeinsame Presentation-/Command-Zeitreferenzen; ENG · P0 | NET-00 · NET-P01 · Packet-/Command-/Snapshot-Trace und Network-Metriken etablieren

↳ [ENG · P1 · NET-06 · NET-P06a · Mehrsample-Playback, Jitter Buffer und bounded Extrapolation](../tasks/NET.md#eng-016527ce)
Technischer Task mit nativen Subtasks; vollständige Abnahme im Task-Detail.

- [ ] Keine Interpolation über Life/Teleport/Epoch
- [ ] variable arrival und missing snapshots
- [ ] Underrun/age metrics
- [ ] Clock-basierter Cursor
- [ ] 30–240 FPS und Jitter-Tests

### NET-07 · Snapshot Replication

**Ziel:** Baselines, Deltas und Lifecycle. **Geplant**

**P1** **Network Entity-/Component-Registry und versionierte Owner-/Remote-Schemas**

**Ist:** SnapshotReplication.hpp: NetworkEntityId, generation, components, revision. Keine allgemeine automatische ECS-Replikation vorgesehen.

**Umsetzung:** Explizite Allowlist replizierter Komponenten, generation-aware Spawn/Despawn, Owner Prediction vs. Remote Presentation vs. Global/Lifecycle. Stabile numerische IDs und Schema-Versionen.

**Abhängigkeiten:** ENG · P0 | NET-03 · Versionierte Codec-/Parser-Validierung und Paketgrenzen vereinheitlichen; ENG · P0 | NET-03 · Message Delivery Classes und getrennte ACK-Ebenen schneiden

↳ [ENG · P1 · NET-07 · Network Entity-/Component-Registry und versionierte Owner-/Remote-Schemas](../tasks/NET.md#eng-eeca9008)
Technischer Task mit nativen Subtasks; vollständige Abnahme im Task-Detail.

- [ ] Entity-ID reuse ohne alte Generation
- [ ] Schema Validation
- [ ] Component removal/recreation
- [ ] ECS-/Gameplay-Ownership
- [ ] Consumer mit bestehenden Match-States

**P1** **NET-P08a · Acknowledged Baseline Lifecycle und Keyframe Recovery**

**Ist:** SnapshotBaselineStore standard 32 vollständige Snapshots; build/applySnapshotDelta vorhandene primitive; Match sendet vollständige Zustände.

**Umsetzung:** Baseline ACK erst nach vollständiger Rekonstruktion; per-client metadata; keyframe recovery, bounded byte budgets, immutable shared states; Wrap innerhalb gültiger Session.

**Abhängigkeiten:** ENG · P1 | NET-07 · Network Entity-/Component-Registry und versionierte Owner-/Remote-Schemas; ENG · P0 | NET-03 · Versionierte Codec-/Parser-Validierung und Paketgrenzen vereinheitlichen

↳ [ENG · P1 · NET-07 · NET-P08a · Acknowledged Baseline Lifecycle und Keyframe Recovery](../tasks/NET.md#eng-bbc1c849)
Technischer Task mit nativen Subtasks; vollständige Abnahme im Task-Detail.

- [ ] Loss einer Baseline führt nicht zu dauerhafter Divergenz
- [ ] falsche Baseline abweisen
- [ ] Bounded memory/age/capacity
- [ ] reliable lifecycle getrennt
- [ ] NET-T06–08

**P1** **NET-P08b · Field-level Deltas, Packetization und bounded Snapshot Buffers**

**Ist:** SnapshotReplication.cpp: full component payload, canonical copies; Gesamtgröße nach Encode; 4 MiB Codec vs 64 KiB Packet vs Datagrammgrenzen.

**Umsetzung:** Vorhandene Component Deltas behalten, field masks und preflight total bytes; weniger Kopien/Allokationen, nur zulässige Nachrichtengrößen; fragment/reassembly nur über ausgewähltes Backend oder begrenzten Vertrag.

**Abhängigkeiten:** ENG · P1 | NET-07 · NET-P08a · Acknowledged Baseline Lifecycle und Keyframe Recovery; ENG · P0 | NET-03 · Versionierte Codec-/Parser-Validierung und Paketgrenzen vereinheitlichen

↳ [ENG · P1 · NET-07 · NET-P08b · Field-level Deltas, Packetization und bounded Snapshot Buffers](../tasks/NET.md#eng-1060967d)
Technischer Task mit nativen Subtasks; vollständige Abnahme im Task-Detail.

- [ ] No oversized application send
- [ ] missing fragment/timeout bounded
- [ ] encode/decode parity
- [ ] field-level bytes und CPU messen
- [ ] stress 4096 entities/64 components nur definierte Limits

### NET-08 · Bandwidth & Relevance

**Ziel:** Quantization, Interest und Pacing. **Geplant**

**P1** **Bit Reader/Writer, Varints und kanonische Quantisierungs-API**

**Ist:** BitStream.cpp nur U8/16/32/64/Float/Bytes; vorhandene Match Varints separat.

**Umsetzung:** Bounded bit packing mit explicit ranges, rounding/overflow policies und getesteten Varints. Keine Float-Rundungsfehler akkumulieren; Owner prediction ggf. verlustarm.

**Abhängigkeiten:** ENG · P0 | NET-03 · Versionierte Codec-/Parser-Validierung und Paketgrenzen vereinheitlichen

↳ [ENG · P1 · NET-08 · Bit Reader/Writer, Varints und kanonische Quantisierungs-API](../tasks/NET.md#eng-1a70a73e)
Technischer Task mit nativen Subtasks; vollständige Abnahme im Task-Detail.

- [ ] Bitgrenzen und byte alignment
- [ ] Malformed/overflow/ranges
- [ ] Golden wire fixtures
- [ ] Quantisierungsfehler mathematisch und empirisch
- [ ] CPU/Bytes gegenüber byte codec

**P2** **Replication Relevance, Priority Aging und Interest Management pilotieren**

**Ist:** Heute alle Roster-Spieler pro Peer, kein allgemeiner Replication Graph.

**Umsetzung:** Zunächst zusätzliche World Entities priorisieren, owner/high relevance/lifecycle/global Daten schützen; age starvation guard. Kein aktuelles Kamera-Frustum als alleinige Gameplay-Visibility.

**Abhängigkeiten:** ENG · P1 | NET-07 · Network Entity-/Component-Registry und versionierte Owner-/Remote-Schemas; ENG · P1 | NET-07 · NET-P08b · Field-level Deltas, Packetization und bounded Snapshot Buffers; ENG · P0 | PHY-03 · PHY-P03 · Kanonische statische Query-Geometrie für Movement und virtuelle Trefferprüfungen

↳ [ENG · P2 · NET-08 · Replication Relevance, Priority Aging und Interest Management pilotieren](../tasks/NET.md#eng-7fb921dd)
Technischer Task mit nativen Subtasks; vollständige Abnahme im Task-Detail.

- [ ] Berechtigte Daten rechtzeitig
- [ ] Spawn/Despawn reliable
- [ ] keine starvation
- [ ] High-speed rotation/traversal fixtures
- [ ] Bytes und CPU nach workload

**P1** **Connection Quality, Send Pacing und adaptive Snapshot Budgets**

**Ist:** FacilityMatch feste Rate, RoundStats zählen Bytes; keine umfassende queue age/available send budget architecture.

**Umsetzung:** Backend-Stats und Lane/Pacing nutzen, App-State-Prioritäten und stale snapshot replacement; Queue Byte/age limits und Recovery. Unreliable nicht aufstauen; Reliable lifecycle begrenzen.

**Abhängigkeiten:** ENG · P0 | NET-03 · Message Delivery Classes und getrennte ACK-Ebenen schneiden; ENG · P0 | NET-04 · NET-P04a · Monotone Network Clock und RTT/Jitter-Schätzung entwickeln; ENG · P0 | NET-00 · NET-P01 · Packet-/Command-/Snapshot-Trace und Network-Metriken etablieren; ENG · P1 | NET-02 · NET-P05 · GameNetworkingSockets optional als Production-Kandidat evaluieren

↳ [ENG · P1 · NET-08 · Connection Quality, Send Pacing und adaptive Snapshot Budgets](../tasks/NET.md#eng-c46aafb8)
Technischer Task mit nativen Subtasks; vollständige Abnahme im Task-Detail.

- [ ] Loss/reorder/jitter/RTT/send queue metrics
- [ ] congestion simulation und bounded memory
- [ ] essentielle Updates priorisiert
- [ ] keine automatische Tickrateänderung
- [ ] NET-T20/T21

### NET-09 · Lag Compensation

**Ziel:** Validated Time und Fractional History. **Geplant**

**P1** **Fractional History Sampling und read-only Query Context integrieren**

**Ist:** MatchRules.hpp Ring 13 frames; History bisher feet/yaw/heightScale/spawn/alive. PHY besitzt geplante historische Query-Snapshots.

**Umsetzung:** Auf PHY-09 aufsetzen; fractional sample und availability status, immutable view mit Match Epoch/Physics revision; historisch gültige Shape-Leases aus AST. Keine Mutation der laufenden Jolt-Welt.

**Abhängigkeiten:** ENG · P0 | NET-04 · Fractional Simulation Time und gemeinsame Presentation-/Command-Zeitreferenzen; ENG · P0 | PHY-09 · Canonical Physics State, deterministische Hashes und historische Query-Snapshots; ENG · P0 | AST-07 · Typisierte Asset Handles, Revisionen und CPU-Leases entwickeln

↳ [ENG · P1 · NET-09 · Fractional History Sampling und read-only Query Context integrieren](../tasks/NET.md#eng-da76090b)
Technischer Task mit nativen Subtasks; vollständige Abnahme im Task-Detail.

- [ ] Keine Interpolation über discontinuity
- [ ] generation/revision validated
- [ ] fehlende history ≠ miss
- [ ] bounded bytes und lifetime
- [ ] NET-T10/T11/T15

**Gemeinsame Aufgaben (keine neuen IDs):**

↳ [ENG · P0 · PHY-09 · Canonical Physics State, deterministische Hashes und historische Query-Snapshots](../tasks/PHY.md#eng-146543f4)
Gemeinsamer kanonischer Task; NET nutzt dieselbe ID und ergänzt die Consumer-Abnahme.

### NET-10 · Hitbox & Query Technology

**Ziel:** Gameplay Pose und gemeinsame Collision. **Geplant**

**Gemeinsame Aufgaben (keine neuen IDs):**

↳ [ENG · P0 · PHY-03 · PHY-P03 · Kanonische statische Query-Geometrie für Movement und virtuelle Trefferprüfungen](../tasks/PHY.md#eng-52135e30)
Gemeinsamer kanonischer Task; NET nutzt dieselbe ID und ergänzt die Consumer-Abnahme.

↳ [NEM · P0 · PHY-09 · PHY-P03 Consumer · Range/Match auf gemeinsame World Queries migrieren](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/PHY.md#nem-f82fb27b)
Gemeinsamer kanonischer Task; NET nutzt dieselbe ID und ergänzt die Consumer-Abnahme.

↳ [ENG · P1 · PHY-09 · Historischen Hitbox-Asset-/Physics-Pose-Vertrag vorbereiten](../tasks/PHY.md#eng-87e1a6ed)
Gemeinsamer kanonischer Task; NET nutzt dieselbe ID und ergänzt die Consumer-Abnahme.

### NET-12 · Production Acceptance

**Ziel:** 6v6, WAN, Performance und Fairness. **Geplant**

**P0** **NET-P10c · Transport-/Replication-/History-Contract Acceptance**

**Ist:** Engine netcode_tests.cpp und vorhandene Contract tests; kein neuer Run.

**Umsetzung:** Pinned builds und installed SDK, Win/Linux, fuzz/sanitizer, bounded memory, protected transport review, clock/ACK/delta/queue tests. 60 baseline; 120/128 erst nach Tick-/Serverbudget.

**Abhängigkeiten:** ENG · P1 | NET-02 · NET-P05 · GameNetworkingSockets optional als Production-Kandidat evaluieren; ENG · P1 | NET-03 · Geschützte Session-, Connection- und Epoch-Verträge integrieren; ENG · P1 | NET-08 · Connection Quality, Send Pacing und adaptive Snapshot Budgets; ENG · P2 | NET-08 · Replication Relevance, Priority Aging und Interest Management pilotieren; ENG · P1 | NET-07 · NET-P08b · Field-level Deltas, Packetization und bounded Snapshot Buffers; ENG · P1 | NET-09 · Fractional History Sampling und read-only Query Context integrieren; ENG · P0 | NET-05 · NET-P07a · Generisches Reconciliation-/Replay-Framework begrenzen

↳ [ENG · P0 · NET-12 · NET-P10c · Transport-/Replication-/History-Contract Acceptance](../tasks/NET.md#eng-4214c5aa)
Technischer Task mit nativen Subtasks; vollständige Abnahme im Task-Detail.

- [ ] NET-T01–24 relevante Engine-Gates
- [ ] P99 decode 0,5 ms / encode 1 ms / query 0,5 ms vorgeschlagen
- [ ] No invalid state publication
- [ ] Security review
- [ ] Consumer/Headless evidence getrennt

**Gemeinsame Aufgaben (keine neuen IDs):**

↳ [NEM · P0 · Facility mit zwei echten Clients manuell abnehmen](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/BASE.md#nem-e09692a3)
Gemeinsamer kanonischer Task; NET nutzt dieselbe ID und ergänzt die Consumer-Abnahme.

↳ [NEM · P0 · MOV-11 · Movement Production Acceptance mit Input-, Camera-, Match- und Owner-Gates abnehmen](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/MOV.md#nem-9c8f3d71)
Gemeinsamer kanonischer Task; NET nutzt dieselbe ID und ergänzt die Consumer-Abnahme.

### 🚦 NET-P01 bis NET-P10 · erste Slices

- **NET-P01** · Baseline und Trace
- **NET-P02** · Command Gap Recovery
- **NET-P03** · Unified Collision Query (PHY-P03)
- **NET-P04** · Network Clock / validated Rewind Time
- **NET-P05** · Transport Backend Evaluation
- **NET-P06** · Remote Timeline und Pose-Konsistenz
- **NET-P07** · Prediction State Schema
- **NET-P08** · Acknowledged Baselines
- **NET-P09** · Gameplay Hitbox Rig und History
- **NET-P10** · Network Diagnostics und Production Gates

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

[Weiter zu Teil 2](Roadmap-2.md)
