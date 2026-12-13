# ⚙️ NovaCore Engine · Development

[Gemeinsame Integration](../../README.md) · [NovaCore Engine](../README.md) · [Nemisis](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/README.md) · [NovaCore Studio](../../studio/README.md)

Nexus-Export vom 12. Dezember 2026 · [Aktueller Abgleich](../../README.md)

Datierte Messwerte und Fortschrittsanzeigen gelten für den jeweiligen Quellstand. Die verlinkten Aufgaben enthalten die Voraussetzungen und Abnahmekriterien.

<!-- Nexus note 0cc6be6e-241e-5261-b80f-fe99dacc0fb2 · 2026-12-07T09:36:04.950Z -->

**Teil 1** · [Teil 2](Entwicklung-2.md)

- [📊 Development · Fortschritt](#kapitel-1)
- [🧭 Fachpläne · Schnellorientierung](#kapitel-2)
- [🎨 Renderer & GPU-Ressourcen](#kapitel-3)
- [🎯 Renderer Deep Dive · AAA-like FPS](#kapitel-4)
- [🧩 RND-01 · GPU Foundation & Architektur](#kapitel-5)
- [📦 RND-02 · Asset Streaming & Content Utilization](#kapitel-6)
- [📐 RND-03 · Geometry, LOD & GPU Scene](#kapitel-7)
- [🎨 RND-04 · PBR, HDR, Lighting & Shadows](#kapitel-8)
- [🖥️ RND-05 · Image Quality & Latency](#kapitel-9)
- [🌍 RND-06 · World Graphics & Presentation](#kapitel-10)
- [💎 RND-07 · Advanced Graphics Research](#kapitel-11)
- [🏗️ Zielstruktur · keine Parallel-Engine](#kapitel-12)
- [🧱 Physics, KCC & Sandbox](#kapitel-13)
- [📦 Import, Runtime & Consumer](#kapitel-14)
- [📦 Asset & Content Pipeline · AAA Technical Deep Dive](#kapitel-15)
- [🧩 AST-01 · Standards, Importer & Correctness](#kapitel-16)
- [🧱 AST-02 · Canonical Asset Data & Shared Geometry](#kapitel-17)
- [🗃️ AST-03 · Asset Identity, Registry, Metadata & Dependencies](#kapitel-18)
- [🛠️ AST-04 · Asset Cooking, Derived Data Cache & Build Graph](#kapitel-19)
- [📐 AST-05 · Geometry Cooking & High-Poly Assets](#kapitel-20)
- [🖼️ AST-05 · Texture Cooking & Runtime-Verwertung](#kapitel-21)
- [🎨 AST-05 · Material Assets, MaterialX, Shader & Surface Types](#kapitel-22)
- [🦴 AST-05 · Skeleton, Animation & Rigging Assets](#kapitel-23)
- [🧱 AST-05 · Collision, Navigation, Audio & weitere Cook-Typen](#kapitel-24)
- [🗂️ AST-06 · Native Runtime Formats, VFS & Packaging](#kapitel-25)
- [🔄 AST-07/08 · Runtime Manager, Async Loading & Residency](#kapitel-26)
- [🗺️ AST-09 · World, Prefabs, Studio und gemeinsame Consumer](#kapitel-27)
- [🏗️ AST · Modulare Zielstruktur](#kapitel-28)
- [🎯 AST-10 · Performance, Produktionsziele und Teamgrenzen](#kapitel-29)
- [🧱 Physics & Collision Deep Dive · AAA-like FPS](#kapitel-30)
- [🗂️ Arbeitsstand & Review](#kapitel-31)
- [📌 Projektkontext & Navigation](#kapitel-32)
- [🏃 Fachanalyse 04 · Advanced Movement & Input Technology](#kapitel-33)
- [📚 Quellen & Belege](#kapitel-34)
- [🌐 NET · Networking & Hit Registration — Deep Dive 05](#kapitel-35)
- [🖥️ Bereich 06 · SRV — Dedicated Server Technology](#kapitel-36)
- [🦴 Bereich 07 · ANM — Advanced Animation & Rigging Technology](Entwicklung-2.md#kapitel-37)
- [🎮 Bereich 08 · Advanced Gameplay Framework](Entwicklung-2.md#kapitel-38)
- [🧱 GPL · Wiederverwendbare Gameplay Runtime](Entwicklung-2.md#kapitel-39)
- [🧩 Native GPL-Arbeitspakete](Entwicklung-2.md#kapitel-40)
- [🧩 Fachanalyse 09 · Core Engine & ECS Technology](Entwicklung-2.md#kapitel-41)
- [🗺️ WLD · World & Level Technology – Development](Entwicklung-2.md#kapitel-42)
- [🎧 AUD · Development · Advanced Audio Engine](Entwicklung-2.md#kapitel-43)
- [🛠️ Fachanalyse 12 · STU · Novacore-Integration](Entwicklung-2.md#kapitel-44)

> **🛠️ Fachanalyse 12 · STU ergänzt**
>
> 12/14 Fachbereiche analysiert und dokumentiert; kein Engine-Fertigstellungsgrad. Neuer STU-Abschnitt weiter unten. 45 neue native Tasks offen. Frühere Fachwidgets bleiben historische Momentaufnahmen.

> **🎧 Fachanalyse 11 · AUD ergänzt**
>
> 11/14 Fachbereiche analysiert und dokumentiert; kein Engine-Fertigstellungsgrad. Neuer AUD-Abschnitt weiter unten. 52 neue native Tasks offen; frühere Fachwidgets bleiben historische Momentaufnahmen.

> **🗺️ Fachanalyse 10 · WLD ergänzt**
>
> 10/14 Fachbereiche analysiert und dokumentiert; kein Engine-Fertigstellungsgrad. WLD-Abschnitt in dieser Note weiter unten. Alle neuen Tasks offen; frühere Fachwidgets bleiben historische Momentaufnahmen.

**Wiederverwendbare C++23-/Vulkan-Technologie für Echtzeit-Multiplayer** · Stand **5. Dezember 2026**

- **Offene GitHub-Issues** · 1
- **Offene GitHub-PRs** · 0
- **Owner-Ideen** · 2

**Idee**  **Geplant**  **In Development**  **In Prüfung**  **Merge belegt**

> **🧪 Abnahme vor Ausbau**
>
> Die Engine bleibt spielunabhängig. Ein Merge ersetzt keine GPU- oder Performance-Freigabe.

> **🏃 Fachanalyse 04 · MOV jetzt dokumentiert**
>
> Der neue MOV-Abschnitt steht weiter unten in dieser Note. Frühere RND-/AST-/PHY-Metriken und Fortschrittsbalken bleiben dokumentierte Momentaufnahmen; der aktuelle Analysefortschritt ist 4/14. Umsetzung und technische/Owner-Abnahme offen.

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

## 📊 Development · Fortschritt

- **🦴 KCC Raised-platform Fix (#99, Merge)** · 100 %
- **📐 LOD (#104, Merge)** · 100 %
- **🎨 PBR-Grundfarbe (#105, Merge)** · 100 %
- **👁️ Weltbox-Culling (#107, Merge)** · 100 %
- **🧪 Nysa-Qualitätsvergleich am aktuellen Pin (Nachweis offen)** · 0 %

> **📏 So liest du die Prozentbalken**
>
> 100 % · Der hier benannte Merge ist dokumentiert.
> 0 % · Der benannte Abnahmenachweis liegt noch nicht vor.
> Die Werte sind Momentaufnahmen, keine Schätzung des Gesamtfortschritts. Native Task-Karten zeigen den tatsächlichen Aufgabenstatus; Checklisten sind separate, editierbare Prüfprotokolle.

---

<a name="kapitel-2"></a>

## 🧭 Fachpläne · Schnellorientierung

- **🎨 RND-00–08 · Renderer** · GPU Foundation, Streaming, Geometry, Lighting, Image Quality, World Graphics, RT, QA.
- **📦 AST-00–10 · Assets** · Import/Correctness, Canonical Data, Registry, Cooker/DDC, Geometry/Texture/Material/Animation/Collision, VFS, Runtime und Studio.
- **🧱 PHY-00–11 · Physics & Collision** · KCC/Queries/Broadphase, World/Shape-Verträge, Jolt, Ground/Support, Events, History, QA.
- **🏃 Nächster Fachbereich** · Advanced Movement & Input Technology; noch nicht analysiert.

Für die ausführlichen technischen Abschnitte dienen die RND-/AST-IDs als Such- und Orientierungsschlüssel. Die Roadmap enthält die nativen Aufgaben; im bestehenden Novacore Mindmap sind RND, AST und PHY als getrennte, verknüpfte Äste erreichbar. Die GPU-/Streaming-Verantwortung ist gemeinsam definiert.

---

<a name="kapitel-3"></a>

## 🎨 Renderer & GPU-Ressourcen

- **📐 LOD aus transformierten Bounds · #104** · Merge belegt
- **🎨 PBR-Grundfarbe · #105** · Merge belegt
- **👁️ Weltbox-Culling · #107** · Merge belegt
- **💾 VMA-Upload-Cache · #113 (optional)** · Merge belegt
- **📊 Isolierte Messungen, Lifetime und visuelle Belege** · Weiter prüfen

LOD, PBR-Grundfarbe und Culling sind gemergt. Die Qualität und Frametime müssen mit unveränderter Nysa-Kamera am exakten Consumer verglichen werden.

### ✅ Nächste konkrete Aufgaben

↳ [ENG · P0 · Nysa Benchmark-Baseline erfassen](../tasks/BASE.md#eng-e0ef80a2)
Nysa Tag/Nacht, Portal und Analyse-Station, exakt gleiche Hardware/Kamera/Resolution/Pin. Draws, Indizes, CPU/GPU Median/P95, Allocations/Bytes und Screenshot/Trace sichern.

↳ [ENG · P1 · LOD und Culling visuell/performancebezogen abnehmen](../tasks/BASE.md#eng-be0c88b2)
Near/Far-Indices, transformierte/scaled Instances, LOD-Übergänge, sichtbare Weltboxen und relevante Schattenwerfer prüfen. Alte Pixelvergleichslücke schließen.

---

<a name="kapitel-4"></a>

## 🎯 Renderer Deep Dive · AAA-like FPS

**Technologieplan RND-00 bis RND-08** · Quellcode-Audit 05.12.2026 · **Geplant**  **Hardware-Abnahme offen**

- **Ziel Helion / Competitive** · 165 FPS bei 1080p
- **Frame-Zeit bei 165 FPS** · 6,06 ms
- **GPU-Arbeitsbudget (Vorschlag)** · 5,05 ms
- **Reserve (Vorschlag)** · 1,01 ms

> **Ziel und Grenzen**
>
> NovaCore bleibt eine spezialisierte, spielunabhängige FPS-Engine. Hochwertige Geometrie, Texturen, Licht, natürliche Umgebungen und geringe Latenz müssen gleichzeitig funktionieren. 165 FPS sind ein Ziel für definierte Hardware/Presets, keine aktuelle Messung und keine Garantie für Ultra oder Raytracing. Kein Rewrite und keine Änderung am Produktionspin durch diese Planung.

### 🔍 Tatsächlicher Bestand

- **Vulkan 1.2 · Device/Swapchain, Render-Pässe, SDL/Null, GPU-Meshes** · Implementierte Basis
- **GPU Compute Skinning, gemeinsame Index-LODs, Frustum-/Range-Culling** · Implementiert; physische Abnahme separat
- **Directional Shadow Map · PCF, kamerazentriert, bis 2048** · Begrenzter Pfad
- **GGX/Smith/Schlick, glTF-Texturen, Sky Specular IBL, Fog und SDR Bloom** · Teilimplementierung
- **Offline meshoptimizer/KTX/FBX, optionaler VMA-Staging-Cache** · Vorbereitet/optional
- **AssetStreamer Request-Coalescing und Budget** · Frühphase
- **Vollständig asynchrone Uploads, GPU-driven Draws, Virtual Geometry, produktiver RT-Pfad** · Nicht nachgewiesen

Der Renderer ist bereits modularer geworden. `VulkanBackend.cpp` umfasst im untersuchten Main etwa 1.292 physische Zeilen (historischer dokumentierter Ausgangspunkt 3.641). Device, Swapchain, Mesh-Upload, Compute Skinning und einzelne Passes sind bereits extrahiert. Nicht erneut implementieren, sondern vorhandene Verträge erhalten und messen.

### 🧱 Warum die Architektur zuerst kommen muss

- **P0 · VulkanTransferCommands::copy · Graphics Queue + einzelner Fence-Wait** · Quellcode belegt
- **P0 · VulkanMaterialTextures::uploadPixels · vkQueueWaitIdle pro Upload** · Quellcode belegt
- **P0 · VulkanBackend · maximal 32 Mesh-Uploads pro Frame, keine Byte-/Zeitgrenze pro Asset** · Quellcode belegt
- **P0 · AssetStreamer · sortiert Requests, liefert budgetierte Anzahl, kein vollständiger I/O-/Decode-/Residency-Pfad** · Quellcode belegt
- **P1 · MeshPass · CPU-Schleife über Primitive/Indexbereiche mit vkCmdDrawIndexed** · Quellcode belegt
- **P1 · VMA · nur optionaler Staging-Cache, kein allgemeiner GPU Allocator** · CMake belegt
- **P1 · RT-Features teilweise abgefragt, logisches Device aktiviert vor allem Swapchain/Anisotropy/Present Timing** · Quellcode belegt

Die Stellen sind potentielle Engpässe. Ohne physische Messung ist weder ihr Zeitanteil noch der erwartete Gewinn bekannt. Details/Repro stehen im bestehenden Bugregister; konkrete Tasks und Reihenfolge in der Roadmap.

---

<a name="kapitel-5"></a>

## 🧩 RND-01 · GPU Foundation & Architektur

### 📐 Zielpipeline und Datenbesitz

- **Scene Extract** · Read-only ECS/Animation/Gameplay Snapshot; keine Simulation im Renderer.
- **GPU Scene** · Persistente Instances, Mesh/Material IDs, Bounds, aktuelle/vorherige Transforms.
- **Visibility & Geometry** · Frustum/Hi-Z, LOD, indirect draws und GPU Skinning.
- **Depth & Lighting** · Shadow/Depth Pyramid, Cluster Lists und Opaque PBR/HDR.
- **Environment & Effects** · AO, Reflections, GI, Atmosphere, Water, Transparenz und Viewmodel.
- **Resolve & Present** · Temporal AA/Upscale, Tonemap, natives HUD, Frame Pacing.

**Architekturvorschlag:** Clustered Forward+ als primärer Rasterpfad, mit Depth-/Normal-/Motion-/Roughness-Auxiliary-Buffern nur bei Bedarf. Klassisches Forward als Übergangs-/Fallbackpfad. Deferred/Visibility Buffer nur nach belastbarem Vergleich; Path Tracing allenfalls Studio-Referenz. Explizite Pass-Inputs/-Outputs und Resource State Tracking zuerst, später bei tatsächlich mehreren abhängigen Passes kleiner Render Graph mit transientem Aliasing. Keine zweite Engine oder parallele Renderer-Implementierung.

### 🔧 Device & Synchronization

`Supported` (Hardware) ≠ `Enabled` (logisches Device) ≠ `Active` (im Frame verwendet). Feature-Ketten mit Vulkan 1.2 als Basiskompatibilität, 1.3/Extensions als moderne Profile. Timeline Semaphores, Synchronization2, Memory Budget und Descriptor Indexing sind Fundamente. Multi-Draw Indirect/Indirect Count, Dynamic Rendering und Buffer Device Address folgen bei konkretem Consumer. Mesh Shader, Sparse Residency, Acceleration Structures und Ray Queries bleiben optionale Capability-Pfade. Queue Ownership Transfer, korrekte Stage/Access Masks, externe Synchronisierung von VkQueue und Command Pool pro Worker beachten.

### 💾 GPU Memory

| Pool | Vertrag |
| --- | --- |
| Geometry | Device-local, suballokierte Vertex/Index-Pools; gemeinsame unveränderliche Daten |
| Images | VMA/Heap-Budget, Mip Residency und Views, Sampler Cache |
| Dynamic/Uniform | Frame-lokale Ringe, Alignment und reusable allocations |
| Staging/Readback | Persistent mapped, Flush/Invalidate falls nicht kohärent, Completion-Tickets |
| Render Targets | Bounded Pools, Lifetime/Resize, später Transient Aliasing |
| RT Scratch | Ausgerichteter, geteilter, budgetierter Scratch-Pool |

Beispiel für 8 GiB VRAM (Planungsmodell, keine Messung): 3 GiB Texturen, 1,25 GiB Geometry, 0,65 GiB Targets, 0,35 GiB Animation, 0,35 GiB Licht/Schatten, 0,4 GiB Transient und 2 GiB Reserve für Treiber/OS. An tatsächliches Heap-Budget anpassen. Generation-safe Handles und Retirement erst nach letztem GPU-Verbrauch; keine gewöhnlichen pro-Objekt-Allokationen im Hot Path. Fallbacks statt OOM, CPU-Kopien gezielt abwerfen, Ressourcen bei Recreate eindeutig besitzen.

---

<a name="kapitel-6"></a>

## 📦 RND-02 · Asset Streaming & Content Utilization

### 🗃️ Pipeline und Format

- **Import** · glTF/GLB/FBX und Bildquellen validieren; Lizenz, Koordinaten, Normals/Tangents, UVs.
- **Cook** · Meshoptimizer, quantisierte Layouts, LOD-Error, KTX2, Mips, Content Hash, Versions- und Dependency-Index.
- **Chunks** · Header/Directory + separat lesbare Geometry LODs, Mips, Skeleton/Animation/Collision-Referenzen.
- **Read & Decode** · Bounded Worker-Pools, Cancellation und Request-Coalescing; kein blockierendes Decode im Render-Thread.
- **Upload** · Persistenter Ring und Batch; Timeline-Completion vor Publish, alter LOD bleibt sichtbar.
- **Residency** · Pin, Aging, Budget, Eviction/Retirement, Telemetrie, kontrollierter Fallback.

`AssetStreamer.cpp` ist aktuell Request-Queue, kein vollständiger Loader. `DevAssetBindings.cpp` ruft `loadGltfMeshData` auf und registriert CPU-Meshes. Importformate erhalten, aber Runtime-Random-Access nur mit belegtem I/O-Gewinn optimieren. Chunks sollen einzeln gelesen, überprüft und dekomprimiert werden können. Registry kennt IDs/Dependencies, Renderer kennt GPU-Residency, beide kommunizieren über explizite Tickets. Zustände: Unloaded → Queued → Reading → CPU Ready → Upload Pending → Resident → Retiring → Unloaded; Failed/Cancelled explizit.

### 🖼️ Texturformate und Mips

| Nutzung | Kandidat |
| --- | --- |
| Base Color / Emissive | BC7 sRGB, geeignete BC1-Variante |
| Normal Map | BC5 UNORM linear |
| Roughness/Metallic/AO | BC4 bzw. gepackte lineare BC7/geeignete Formate |
| HDR Sky/Environment | BC6H oder geeignete HDR-Formate |
| Alpha | BC7/BC3 mit korrektem Alpha Coverage |
| Height/Surface Field | BC4 oder R16 je nach Präzision |

KTX2/Basis als möglicher Transportpfad; Format-Capabilities und Transcode-Kosten prüfen. 100 unkomprimierte 4K-RGBA8-Texturen inklusive voller Mip-Kette benötigen näherungsweise 8,33 GiB (BC7 ca. 2,08 GiB, ohne Alignment/Treiber). Eine volle Image-Allokation mit nicht hochgeladenen Mips spart nicht automatisch VRAM. Zunächst kleinere physische Images oder explizit gesplittete Ressourcen, später Virtual Textures/Sparse Residency nur mit Messung.

Mip-Bedarf nach Screen Size, UV-Density, Blickwinkel, Dringlichkeit und Bewegung ermitteln. Predictive Streaming: Map Sectors/Portale, Position + Velocity, erweiterter Frustum, ETA gegen gemessene I/O-Latenz und Aging gegen Starvation. Gegner, Viewmodel und gameplayrelevante Objekte mindestens mit sicherem Fallback resident halten. Dekoration darf zuerst Qualität verlieren. Der Scheduler begrenzt Read Bytes, Decode Bytes, Upload Bytes, Jobs, CPU-Prepare-Zeit und Resident Memory gleichzeitig; große Assets in kleinere Chunks teilen.

- [ ] Keine normalen per-Asset QueueWaitIdle/Fence-Waits im Gameplay
- [ ] Read/Decode/Upload getrennt und budgetiert; Backpressure bei Last
- [ ] Abbruch/Fehler/Device Loss ohne Resource-Leak oder Use-after-free
- [ ] Schnelle Bewegung und 180°-Kamerawechsel ohne fehlende Gegner oder große Pop-ins

---

<a name="kapitel-7"></a>

## 📐 RND-03 · Geometry, LOD & GPU Scene

Bestehende Index-LODs und räumliche Index-Ranges weiterverwenden. Ziel ist sichtbare Detailqualität, nicht maximaler Polygoncount pro Frame. LOD-Screen-Error näherungsweise `E_world × H / (2 × d × tan(FOV_y/2))`; gröbsten LOD unter vereinbartem Pixel-Fehler wählen. Hysterese/Dither, Materialgrenzen, UV-Seams, Silhouette, negative/nichtuniforme Skalen, eigene Shadow- und Skinning-LODs beachten. Quantisierte Positionen/Normalen, Vertex Cache und Fetch-Optimierung, 16-bit Indizes nur bei genügend kleinen Segmenten. Beispiel: 1 Mio. Dreiecke mit 0,5 Mio. Vertices à 48 B und 32-bit Indizes ≈ 34,3 MiB ohne weitere Daten.

- **G0** · Indexed Meshes, vorhandene LODs und CPU-Culling als Referenz.
- **G1** · Gemeinsame Geometry Pools und persistente Instance Buffer.
- **G2** · Compute Culling, Material/Pipeline Bins und Multi-Draw Indirect.
- **G3** · Hi-Z Depth Pyramid; konservative Bounds und History Invalidierung.
- **G4** · Meshlet-/Cluster-LODs, HLOD und Geometry Pages (Research).

GPU-Sichtbarkeit darf bei schnellen Drehungen keine Gegner oder neue sichtbare Objekte fälschlich cullen. Vorherigen Depth Buffer konservativ verwenden, bei Teleport/Cut/FOV/Resize invalidieren und ggf. zweiten Visibility Pass für Disocclusion. Compute → DrawIndirect/Shader Barrier korrekt. CPU-Fallback und Messvergleich behalten. Static Map Instances nur bei Änderungen aktualisieren, World/Character/Viewmodel-Extraktion von autoritativer Simulation trennen.

---

<a name="kapitel-8"></a>

## 🎨 RND-04 · PBR, HDR, Lighting & Shadows

### 🧪 Material und Shader

Im Audit enthalten die Shader bereits GGX, korrelierte Smith Visibility, Schlick Fresnel, metallic/roughness und globales Sky Specular IBL; diffuse Irradiance, lokale Reflections und Transmission fehlen in diesem Environment-Pfad. HDR Scene Color (z. B. RGBA16F), lineare Radiance, sRGB an Ein-/Ausgabe, Exposure und Tonemapping vor HUD schaffen. PBR Templates + Material Instances statt eigener Pipeline pro Asset. Material Table/Texture Handles, UV0/1/Transform, Normal Scale, Alpha MASK/BLEND, Emission und AO; Shader Reflection und begrenzte Permutationen mit Offline-SPIR-V, Warmup und geräte-/treibergebundenem Cache.

- **Metall/Lack/Rost** · GGX, Clearcoat, Material Layer und Roughness/Metallic
- **Stein/Beton/Holz** · Detail Normals, Height Blending, Vertex/World Masks, Decals
- **Stoff/Haut/Haar** · Sheen, begrenztes SSS, anisotrope Hair Cards
- **Pflanzen** · Two-sided Shading, Transmission, Alpha Coverage
- **Glas/Wasser/Eis** · Fresnel, Transmission, Thickness und Refraction
- **Nässe/Schnee** · Wetness/Snow Layer, Oberflächenzustand und Detailnormals

Parallax Occlusion Mapping nur für ausgewählte nahe Materialien und mit Budget. Shader-Sprachwechsel GLSL → HLSL ist keine Voraussetzung. Die 15 unabhängigen Feature-Flags würden theoretisch 32.768 Varianten erzeugen; statische Permutationsgrenzen anhand wirklicher Renderpfade, Feature Flags/Material-Parameter wo sinnvoll.

### 💡 Licht und GI

Clustered Forward+ mit Point/Spot/Directional, Emissive und begrenzten Area-Light-Approximationen; 16×16 Pixel/Log-Z-Slices als Messkandidat. Light-List Overflow sichtbar und deterministisch begrenzen. Baked Lightmaps für statische Arena-Geometrie, SH-Probes/Irradiance Volumes für bewegliche Objekte, lokale Reflection Probes mit Box Projection und Blend. Sky-IBL als Fallback. Screen-space GI/DDGI nur nach Benchmark. Licht in Innenräumen, Farb-Bounce, Materialenergie und Sonne/Sky gemeinsam kalibrieren.

### 🌑 Schatten

Aus kamerazentrierter Directional Shadow Map 2–4 Cascades mit Texel Snapping, Blend, Bias und Shadow LOD entwickeln. Separate Light-Volume-Culling-Regeln für Caster außerhalb Kamera. Shadow Atlas für Spot/Point, Cache statischer Caster, Prioritätsupdates für dynamische Lichter. PCF als Basis, PCSS optional; Screen-Space Contact Shadows ergänzen vorhandene Approximation. MASK muss in Depth, Color und Shadow gleich interpretiert werden.

---

<a name="kapitel-9"></a>

## 🖥️ RND-05 · Image Quality & Latency

- **Depth/Normals/Roughness** · Samplebare Auxiliary Buffers und Depth Pyramid für Screen-Space-Effekte
- **GTAO** · Halbaufgelöster erster Kandidat, bilateral/temporal filter, indirektes Licht abdunkeln
- **SSR** · Hierarchisches Ray Marching, Hit Confidence, Roughness, Probe-Fallback statt schwarzer Löcher
- **AA** · SMAA günstiger Pfad, TAA/TAAU nach Motion-Vectors-Gate; MSAA/FXAA nur Vergleich
- **Motion Vectors** · Current/Previous Camera, Transform, Skinning und Wind; Reactive Mask für transparente VFX
- **Upscaling** · FSR/DLSS/XeSS optional nach korrekten Inputs und Hardwareprüfung
- **Post** · Linear HDR → Exposure/Tonemap/Grading/Bloom; HUD danach in nativer Auflösung
- **Frame Pacing** · Begrenzte Frames in Flight, Queue Depth, späte Kameraabtastung und Present Timing

Temporale Historie bei Teleport, Cut, Resize und FOV-Wechsel zurücksetzen. Dünne Geometrie, Gegnerkonturen, schnelle Kameraschwenks und Viewmodel auf Ghosting/Flimmern prüfen. Dynamic Resolution anhand geglätteter GPU-Zeit mit Hysterese; 80 % lineare Auflösung bedeutet 64 % Pixel, nicht 36 % garantierte Frame-Time-Ersparnis. Competitive: Motion Blur/DoF/Grain aus oder optional, keine Frame Generation als 165-FPS-Nachweis. CPU- und GPU-Pfade überlappen; Durchsatz ≠ Input-to-photon-Latenz.

---

<a name="kapitel-10"></a>

## 🌍 RND-06 · World Graphics & Presentation

### ☀️ Atmosphere, Sun & Weather

RenderSky besitzt bisher Gradient/Haze/Sonnenfläche und künstlerische Parameter (Default-Radius 1,8°). Ziel: physikalisches Modell über Transmittance, Multiple Scattering, Sky View und Aerial Perspective LUTs; Rayleigh, Mie, Ozon. Erdähnlicher Winkelradius ca. 0,27°; keine astronomisch entfernte Mesh-Sonne nötig. Celestial-Parameter Azimuth/Elevation/Radius/Irradiance/Color/Transmission bestimmen sichtbare Sonne, Richtungslicht, Sky-IBL und Schatten konsistent. Height Fog als günstiger Pfad; froxel-basierter Volumetric Fog mit Lichtstreuung/Shadowed Scattering, Temporal Filter, Cloud Layers/Shadows und erst später volumetrischen Wolken. Zentrales Environment State mit Time, Wind, Clouds, Fog, Precipitation, Wetness/Snow; kosmetisch vs. gameplayrelevant trennen.

### 🌿 Terrain und lebendige Vegetation

Terrain über Quadtree Tiles, Heightfield, Bounds, Material Blend Maps, LOD-Seams und getrennte Collision Heightfields. Mesh-Felsen/Klippen kombinieren. Gras nicht als einzelne ECS-Entity: Density Maps, deterministische GPU-Instanzen/Compute-Culling, echte Halme nahe, Cards/Far Proxy fern, Wind Field und lokale Interaction Fields. Bäume: Stamm/Äste/Leaf Cards, Impostors, hierarchische Vertex-Deformation, Two-sided Transmission und eigene Shadow-LODs. Alpha Overdraw, Schattenkosten und Wind-Motion-Vectors messen. Gameplay-sichtblockierende Pflanzen in jedem Preset erhalten.

### 💧 Wasser, Pfützen und dynamische Oberflächen

Gerstner-Wellen für kleine/mittlere Wasserflächen, Normal Layers, Fresnel, Beer-Lambert-Absorption, Depth Color, Refraction, SSR/Probes, Shoreline Foam und Interaktions-Ripples. FFT Ocean erst bei Bedarf. Wetness Masks ändern Roughness, Normal/Absorption/Reflexion; Pfützen als Layer oder eigene Fläche. Snow Accumulation aus Slope/Height/Occlusion, Detailnormals/Displacement nahe; Eis über Thickness/Transmission/Fresnel und Rissdetail. Fußspuren via Projected Decals bzw. begrenzte dynamische Height Fields (Dirty Regions, Lifetime, Memory). Surface-Type-Asset verbindet visuelle Oberfläche und Physics-Reibung; Renderer besitzt keine autoritative Kollision.

### 🔥 VFX und Charaktere

GPU Emitter/Particle Pool/Simulation/Sorting, Ribbons/Decals, Soft Particles/Flipbooks. Feuer + Emission/Light Pulse/Heat Distortion, Rauch/Staub, Regen/Schnee, Impacts; additive/alpha blending, optional Weighted OIT. Transparenz und Reactive Mask budgetieren, Gameplay-Rauch bleibt in jedem Preset sichtbehindernd. Viewmodel mit eigener Projektion/FOV, hohen Texturprioritäten, korrekter Beleuchtung und temporal stabiler Depth-Komposition. Shared Character Geometry, Pose Palettes, Skinning-Output zwischen Shadow/Color teilen, LOD und Previous Pose; sichere sichtbare Fallbacks. Keine doppelte Animation oder Gameplay-Logik im Renderer.

---

<a name="kapitel-11"></a>

## 💎 RND-07 · Advanced Graphics Research

- **RT0** · Capability Negotiation, BDA, Acceleration Structures, Ray Query.
- **RT1** · Static/Shared BLAS + TLAS, Scratch Pool, Build/Update/Compaction und Lifetime.
- **RT2** · Debug Query und begrenzte Contact Shadows.
- **RT3** · Hybride Reflections mit begrenzter Reichweite, halber Auflösung/Denoising und Probe-Fallback.
- **RT4** · Dynamische Character-BLAS nur budgetiert; GI und Path-Traced Studio-Referenz separat evaluieren.

BLAS = Geometry, TLAS = Instanzen/Transforms. GPU Scene, Material Table und Residency sind Voraussetzungen; Build/Trace-Kosten und AS-Speicher getrennt messen. Keine RT-Pflicht und keine Ray Queries für Hit Registration/Physics. Alpha-Test-Kosten begrenzen, ohne Gameplay-Sichtbarkeit zu verändern.

Meshlets als Offline-Cluster mit Bounds/Normal Cone und lokalem Fehler, optional Mesh Shaders, indexed/compute Fallback. Danach hierarchische Cluster-LODs, Page Streaming, Residency und crack-free Auswahl. Virtual Geometry ist ein großes Research-Paket, nicht notwendige Grundlage der ersten hochwertigen Arena. Entscheidung nach realem Geometry Stress Vergleich.

---

<a name="kapitel-12"></a>

## 🏗️ Zielstruktur · keine Parallel-Engine

**Vorhandene Dateien und CMake-Registrierung zuerst prüfen.** Namen sind vorgeschlagene Verantwortungsgrenzen; keine leeren Ordner, keine willkürlichen One-Function-Wrapper. Mechanische Verschiebung und semantische Änderung getrennt committen. `Novacore::Engine`, öffentliche Includes und Null/Headless erhalten.

```text
engine/include/novacore/render/
  Renderer.hpp, RenderScene.hpp, RenderTypes.hpp
  RenderSettings.hpp, RenderCapabilities.hpp, RenderDiagnostics.hpp
engine/src/render/
  scene/       RenderScene, InstanceStorage, SceneExtraction
  frame/       FrameScheduler, PassScheduler
  visibility/  FrustumCulling, OcclusionCulling, LodSelection
  materials/   MaterialInstance, MaterialTable, SurfaceParameters
  lighting/    LightClusters, ShadowPolicy, Probes, Irradiance
  environment/ Atmosphere, Weather, Terrain, Vegetation, Water
  effects/     Particles, Decals, Ribbons, SurfaceFields
  postprocessing/ TemporalResolve, Exposure, ToneMapping
  diagnostics/    GpuTimers, MemoryStats, Capture
  vulkan/
    device/         DeviceContext, Capabilities, FeatureNegotiation
    presentation/   Swapchain, RenderTargets, FramePacer
    synchronization/Timeline, ResourceStateTracker, RetirementQueue
    commands/       CommandPools, UploadScheduler
    resources/      buffers/, images/, mesh/, geometry/
    descriptors/    DescriptorAllocator, TextureTable
    pipelines/      PipelineCache, PipelineKey, ShaderReflection
    passes/         depth/, mesh/, shadows/, lighting/, postprocessing/
    raytracing/     BlasCache, TlasBuilder, ScratchPool, RayQueryPass
engine/src/assets/ import/, cooking/, registry/, streaming/, residency/, formats/
shaders/vulkan/ common/, geometry/, materials/, lighting/, shadows/,
                environment/, vegetation/, water/, volumetrics/, effects/,
                postprocessing/, compute/, raytracing/
tests/render/    contracts/, integration/, visual/, performance/, stress/
```

`VulkanBackend` soll langfristig Frame-Acquire → abgeschlossene Transfers/Retirement → Scene Update → Pass Prepare/Record → Submit → Present koordinieren. Capture, Ressourcenbesitz und Pass-Algorithmen auslagern. Tatsächlicher Bestand: `vulkan/device`, `presentation`, `resources/mesh`, `passes/*`, `pipelines/*` bereits vorhanden. Weiterentwickeln, nicht doppelt anlegen.

> **Navigation für Agents**
>
> Die Engineering-Roadmap enthält die nativen RND-Tasks und Abhängigkeiten. Das Bugregister hält belegte Risiken statt erfundener Fehler. QA enthält Zielbudgets, Testmatrix und Abnahme. Revisionsregister ist die einzige Quelle für Consumer-Pins. Die Studio- und Nemisis-Notes enthalten nur ihre eigenen Integrationsaufgaben.

---

<a name="kapitel-13"></a>

## 🧱 Physics, KCC & Sandbox

- **🦴 Absenken unter Plattformen · #99** · Merge belegt
- **🏃 Sweep-Arbeit · #109** · Merge belegt
- **⏱️ Replay-Tickbudget · #121 und Replay-Module · #124** · Merge belegt
- **🧪 KCC/Jolt/Sandbox-Contracts und Consumer** · Weiter prüfen

Der Engine-Mechanismus bleibt wiederverwendbar. Movement-Policy gehört in Nemisis.

### ✅ Nächste konkrete Aufgaben

↳ [ENG · P0 · Engine Issue #6 in Contracts schneiden](../tasks/BASE.md#eng-02760448)
[Issue #6](https://github.com/YoungJibbit95/Novacore-Engine/issues/6): Sandbox-Physik, KCC-Movement und Renderer-Produktivität. Abgleich gegen gemergte #99/#109/#121/#124, vorhandene Telemetrie; Restscope mit Tests und Owner trennen.

↳ [ENG · P1 · KCC/Jolt/Sandbox-Regression prüfen](../tasks/BASE.md#eng-bfb8e6c0)
Fixed-Tick-Replays, Support-Kontakte, Sweeps, Tickbudget, Jolt-Lifecycle und Consumer am exakten Pin; generic policy sauber von Nemisis-Movement abgrenzen.

---

<a name="kapitel-14"></a>

## 📦 Import, Runtime & Consumer

- **📦 glTF Accessors · #118 und Texture-Transform-Index · #123** · Merge belegt
- **🗜️ Offline-Cooks · #111 und optional Ozz/Rigify · #112** · Merge belegt; Parität weiter prüfen
- **🌳 Scene Nodes / Matrix** · Nächste Importgrenze
- **🌐 Networking / Runtime** · Mechanismen vorhanden; konkreter Consumer-Bedarf entscheidet
- **🔗 #128 auf Engine-main; beide Nemisis-Pins 4957f2de** · Consumer-Abnahme offen

Nächster Import-Slice: Scene-Node-Hierarchie und Matrixauswertung. Stabilität und öffentliche API erhalten.

---

<a name="kapitel-15"></a>

## 📦 Asset & Content Pipeline · AAA Technical Deep Dive

**Bereich 02/14 · AST-00 bis AST-10** · Quellcode-Audit 05.12.2026 · **Geplant**  **Abnahme offen**

- **Engine-Audit** · b1d6397
- **Game-Audit** · 2abcee7
- **AST-Arbeitsphasen** · 11
- **Gameplay Asset-Main-Thread (P99-Ziel)** · ≤ 0,25 ms

> **🎯 Eine Content-Pipeline, nicht nur ein Model Loader**
>
> Hochwertige Source Assets sollen ohne individuellen C++-Umbau importiert, validiert, optimiert, platziert und im Spiel verwendet werden können. Novacore besitzt die generische Technik; Nemisis seine konkreten Assets, Maps und Spielregeln; Studio das Authoring. Renderer RND-02 besitzt weiterhin GPU-Uploads und die gemeinsamen Streaming-Tasks. Keine zweite Pipeline.

**Auditbasis:** erneut abgefragte veröffentlichte Main-Stände vom 05.12.2026: Engine `b1d639714f68d0d472e1cf8e9c56786522a390ef`, Game `2abcee7e51987c221c7bb60c9b6f2874d54ce116`. Diese SHAs sind Quellcode-Auditstände, nicht der automatisch gültige Produktionspin. Kein neuer Build, Fuzz-Test, Importbenchmark oder Hardwarelauf; lokale Agent-Änderungen nicht geprüft. Die nachfolgenden Zielstrukturen, Grenzwerte und Library-Piloten sind Planung, keine neuen Merges. RND-Plan bleibt erhalten.

### 🔍 Bestand und Reife

- **🗃️ AssetManifest/Registry · JSON, IDs, Tags, Dependency-Felder** · Basis; Resolver und Mount-Policy fehlen in untersuchten Funktionen
- **📦 AssetStreamer · Coalescing, Priorität, popBudgeted** · Request Queue; kein eigenständiger I/O-/Decode-Worker
- **🧩 glTF/GLB · Accessors, Nodes, Meshes, Materialien, Skins, Clips** · Substantielle Implementierung; Transform- und Grenzfälle offen
- **🛠️ FBX · ufbx Inspector + Blender-Cook** · Begrenzter Offline-Pfad, kein generischer Runtime-FBX-Loader
- **📐 Geometry · meshoptimizer Cache-Reorder, Index-LODs** · Offline/Teilimplementierung
- **🖼️ Texturen · UASTC KTX2 Cooker, stb PNG/JPEG Runtime** · Moderne Cook-Ausgabe noch nicht an Runtime angebunden
- **🎨 MaterialX · GLSL/SPIR-V Offline-Archiv** · Pilot; keine integrierte Runtime-Materialgraph-Pipeline nachgewiesen
- **🦴 Animation · glTF Bridge, optional Ozz** · Teilimplementierung, CubicSpline-Approximation
- **🔄 MeshHandle + immutable sharedMeshData, Game std::jthread** · Vorhandene Lifetime- und Loading-Basis
- **🛠️ Studio Browser/Preview/Thumbnails** · Native Grundlage; Content-Produktion und Reimport ausbauen
- **🧱 DDC, VFS, vollständige Packages und transaktionaler Hot Reload** · Nicht als vollständige Systeme nachgewiesen

### ⚠️ Konkrete Engpässe

- `GltfDocument.hpp`: `GltfMeshData` vermischt importierte Geometrie, Node-Hierarchie, Materialien, Bilder, Sampler und Animation-Referenzen. `MeshCatalog` hält diese Daten als immutable Source; Runtime-Ressourcen noch zu stark an glTF gekoppelt.
- `GltfDocument.cpp:617–624`: Normalen werden beim Baking statischer Node-Transforms mit der linearen Matrix transformiert; bei nichtuniformer Skalierung ist stattdessen die inverse transponierte Matrix erforderlich. Ein konkreter mathematischer Korrekturbedarf, kein neu reproduzierter visueller Fehler.
- `GltfAccessors.cpp`: Offset-/Stride-Arithmetik und `reserve(accessor->count)` vor vollständig geprüften Bereichen; vor Allokation validieren und budgetieren. Kein behaupteter Exploit oder Absturz.
- `GltfSource.cpp::loadBufferUri`: lokale URI nach Prozentdekodierung lexikalisch normalisiert, aber kein gemeinsamer Root-Sandbox-Vertrag. `ProjectAssetPath.hpp` besitzt bereits einen Root-Check für vertrauenswürdige Projektassets. `FileSystem.cpp::readTextFile` prüft `tellg` und abschließendes Lesen nicht ausdrücklich.
- `AssetRegistry.cpp::mountManifest`: `insert_or_assign` kann gleichnamige Records ersetzen; Hard-Dependency-Graph, Zyklen, fehlende Ziele und atomare Mount-Policy nicht hier implementiert. Nemisis lehnt zusätzliche doppelte Manifest-IDs bereits ab.
- `GltfDocument.cpp:1302–1348`: gleiche Primitive werden für mehrere Node-Instanzen kopiert und bei statischer Geometrie transformiert. `AuthoredMeshes.cpp` und `WorldMeshResources.cpp` binden Material-/Tiling-Varianten an Geometry-Ressourcen; Studio cached die Source, kopiert jedoch Varianten. Geometrie und Materialidentität trennen.
- `GameApp.cpp:1915–2021`: vorhandener `std::jthread` importiert CPU-seitig bei Map-Loading, mit Stop-Token und Publish im Main Thread; kein vollständiger generischer Streaming-Pfad. `loadPlayableResources` besitzt weiterhin einen direkten synchronen Importpfad. Nicht erneut einen isolierten Worker bauen.

### 📏 Tatsächliche Grenzen (kein allgemeines Engine-Limit)

- **Static Preview GLB** · 64 MiB
- **Vertices pro Preview-Mesh** · 600.000
- **Indizes pro Preview-Mesh** · 1.500.000
- **Authored Map · unterschiedliche Mesh-Ressourcen** · 256
- **Authored Map · gemeinsame Vertices / Indizes** · 2 Mio. / 6 Mio.
- **Authored Map · encoded Surface Images** · 256 MiB

`StaticWorldMesh.cpp`, `AuthoredMeshes.cpp` und `WorldMeshResources.cpp` erzwingen Schutzbudgets für ihre jeweiligen Pfade. `AssetBrowser.cpp`: 4 MiB Manifest, 20.000 Records. `ImageDecoder.cpp`: PNG/JPEG max. 64 MiB encoded, 8.192 Pixel je Achse, 16 × 1.024² Pixel gesamt (4K² an der Grenze, 8K² nicht erlaubt). Die Grenzen nicht blind erhöhen. Große Assets in validierte Chunks, unabhängig residente LODs/Mips und geteilte Ressourcen zerlegen; peak RAM, I/O und GPU-Budgets messen.

---

<a name="kapitel-16"></a>

## 🧩 AST-01 · Standards, Importer & Correctness

### 📐 Koordinaten und Transformketten

- Source- und kanonische Szenendaten: rechtshändig, Y-up, Meter. Die logische Gameplay-Vorwärtsrichtung +Z ist getrennt von der physischen RH-Kamera mit lokalem Blick nach −Z. Bestehende Kamera-/Socket-/Skinning-Konventionen beibehalten; keine pauschalen Achsenkorrekturen im Game.
- Normale bei Matrix-Baking: `normalize(transpose(inverse(M3x3)) * n)`; degenerierte Transformationen ausdrücklich ablehnen/fallbacken; Tangenten mit linearer Matrix transformieren, orthogonal zur Normale machen, Handedness bei Spiegelung berücksichtigen. Winding und Cull Mode bei negativem Determinanten konsistent halten. Bind-Pose- und skinned Pfad nicht versehentlich doppelt transformieren.
- Scene-Node-/Matrix-Auslagerung als Fortsetzung der bestehenden #118/#123-Verträge. Charakterisierung: asymmetrisches Mesh, parent/child TRS, nichtuniforme Skalierung, negative Achse, Marker, mehrere Instanzen und skinned Mesh; normal·tangent ≈ 0, korrekte Bounds, GLTF_TRACE-Parität, unveränderte API und Consumer.

### 🛡️ Robuster Import

- [ ] GLB Header, Chunk-Reihenfolge, Alignment, Length und Referenzen prüfen; Legacy-Kompatibilität ausdrücklich behandeln.
- [ ] Accessor-Count, stride und vollständigen Bytebereich mit checked arithmetic VOR reserve/resize validieren.
- [ ] JSON-/Node-Tiefe, gesamte Decoded Bytes, finite Attribute und Skin-/Index-Ranges begrenzen.
- [ ] Dateigröße, tellg, short reads, file changes und Fehlerzustände prüfen.
- [ ] URI nach Dekodierung sicher auf erlaubte Root/Mount auflösen; Traversal, Symlinks, absolute Pfade und unerlaubte URI-Schemata ablehnen.
- [ ] Externen Import isolieren, keine ungeprüften DCC-Scripts ausführen; Sanitizer/Fuzz-Fixtures auswerten.

Der Root-Check muss auch referenzierte Bilder und Buffer abdecken. Für vertrauenswürdige Projektquellen und externe Authoring-Dateien unterschiedliche Import-Policies definieren. Keine stillen Fallbacks für ungültige notwendige Daten. glTF Validator als Offline-Referenz und Differenztests nutzen; vorhandenen Importer nicht blind ersetzen.

### 📋 Feature-Matrix und Extension-Verträge

| Bereich | Zielvertrag |
| --- | --- |
| Position/Normal/Tangent | Finite/quantisierte Werte, korrekte Normalen und expliziter Tangent-Stream; MikkTSpace optional |
| UV0/UV1, Vertex Colors | UV-Dichte, Farbräume, semantisch typisierte Attribute |
| Index/Primitive | 16/32 Bit, Topologie und Bounds, explizite unsupported modes |
| Sparse Accessors | Vollständig lesen oder explizit ablehnen; nie stumm ignorieren |
| Morph Targets / Szenen | Separate Streams, Scene Selection und Instancing erhalten |
| Animation | LINEAR/STEP, CubicSpline korrekt oder gemessen offline resamplen |
| Extensions | Required/optional unterscheiden, Capability Matrix und präzise Diagnosen |

P0: `KHR_texture_transform` (Metadaten vorhanden, Renderer-Fallback prüfen/ablösen). P1: `KHR_texture_basisu`, `KHR_mesh_quantization`, `EXT_meshopt_compression`, `KHR_lights_punctual`, `KHR_materials_emissive_strength`, `KHR_materials_unlit`, `EXT_mesh_gpu_instancing`. P2/Pilot: `KHR_materials_clearcoat`, `transmission`, `ior`, `volume`, `sheen`, `specular`, `KHR_draco_mesh_compression`. Priorität aus Analyse, nicht Support-Behauptung. Unbekannte erforderliche Extension = eindeutige Ablehnung; unterstützte optionale Features bei Fallback kennzeichnen.

### 🛠️ FBX, Blender und weitere Formate

`cmake/AssetTechnology.cmake` aktiviert Offline-Tools optional. `fbx_inspect.cpp` (ufbx 0.23.1, gepinnte Quellen) prüft in RH/Y-up/Meter, limitierte Allokationen und Node-Tiefe. `cook_fbx.py` nutzt Blender 5.1.0 im Background-Modus, validiert Dreiecke, Materialien, Gewichte und Clips, veröffentlicht erst nach Engine-Inspector-Prüfung. Aktueller Cook unterstützt maximal einen gebackenen Take auf skinned Character, 1–4 positive Bone Influences, lehnt u. a. externe/prozedurale Texturen, Morphs, Constraints, Kameras und Lichter ab. Nicht mit vollständigem FBX-Support verwechseln.

- **Static Mesh** · Pivot, Maße, Normalen, Sections, LODs und Collision.
- **Skeletal Mesh** · Bone Orientation, Bind Pose, Pre-/Post-Rotations, Gewichte, Materials.
- **Animation Only** · Multiple Takes/Layers als explizite Clips, Skeleton Mapping und Root Motion.
- **Scene / Level** · Parent Inheritance, geometric transform, Instanzen, Licht und Metadaten.
- **Collision / Collection** · Proxies und zusammengehörige Assets; eindeutige Rollen statt Namensmagie.

GLB/glTF primäres Austauschformat; FBX und `.blend` offline; OBJ einfaches statisches Mesh; USD/USDZ nur späterer DCC-/Scene-Pilot. PNG/JPEG, TIFF/TGA, EXR/HDR als Source; KTX2/DDS als geeignete komprimierte Runtime-/Importformate; WAV/FLAC Source-Audio, Opus/Vorbis mögliche Runtime-Codecs; MaterialX Austausch/Baking. Nicht jeden Source-Parser im Spiel oder Server shippen. Erweiterungen erst nach Fixture für reale Assets und abgesichertem Toolprozess.

---

<a name="kapitel-17"></a>

## 🧱 AST-02 · Canonical Asset Data & Shared Geometry

### 🔄 Drei Ebenen statt glTF als Runtime-Modell

- **Source** · Vollständige Authoring-Daten mit originalen Namen, Lizenz und Import-Settings.
- **Canonical IR** · Formatneutrale Mesh-/Scene-/Material-/Texture-/Skeleton-/Clip-/Collision-Daten; validiert, normalisiert.
- **Cooked** · Explizit serialisierte Streams, versionierte Chunks, quantisierte Formate und Dependency-Refs.
- **Runtime** · Typisierte Handles, kompakte CPU-/GPU-Daten und eigenständige Residency.

Canonical `MeshSourceData` enthält Positions, Normals, Tangents (inkl. Sign), UV0/UV1, Colors, Index/Sections, optionale Skin Influences/Morphs und Bounds. `SceneMeshInstance` referenziert Geometry Handle, Material Binding, Transform, stable Node ID. Skinned Binding enthält Skeleton-Fingerprint und Joint Mapping. IR als schrittweise Erweiterung vorhandener Daten und Adapter, keine zweite dauerhafte Importrepräsentation ohne Nutzen. glTF bleibt Austausch-/Compatibility-Pfad; öffentliche Header und `Novacore::Engine`-Target erhalten.

### 🧬 Deduplizierung mit klarer Semantik

- `GltfDocument.cpp`: statische Node-Instanz nicht mehr grundsätzlich als eigene gebackene Geometrie; Transformketten erhalten, Instanz-Bounds korrekt berechnen.
- MeshCatalog/GpuMeshStore: Immutable Source teilen, Geometry-Identität von Material-/Tiling-Identität trennen. 100 gleiche Props sollen nur eine passende Geometry-Ressource und 100 Instanzrecords benötigen. Das ist ein Ziel für einen definierten Test, keine aktuelle Einsparungsmessung.
- `WorldSurface`/`AuthoredMeshes`/`WorldMeshResources`: Material Overrides separat referenzieren statt neue Mesh-Kopie pro Tiling/Texture. Gemeinsame Bounds, Collision-/Surface-IDs und Editor/Game-Parität sichern.
- Dedup nur bei identischem semantischen Layout: Vertex-Attribute, Index-/LOD-Daten, Skin Binding, Decoder-Version und Decode-Kontext. Nicht blind gleiche Positionsdaten zusammenlegen, wenn UVs, Normals oder Weights abweichen.

**Abnahme:** Fixture mit wiederholtem Mesh, Materialvarianten, RH-Transforms, skinned Nodes, dynamischem Wechsel der Oberfläche. Anzahl eindeutiger Vertex-/Index-Daten, CPU/GPU-Bytes, Instanzzahl, Bounds und Pixel-/Normalparität erfassen. RND-03 besitzt GPU Scene und Draw-Submission; AST liefert das unabhängige Datenmodell.

---

<a name="kapitel-18"></a>

## 🗃️ AST-03 · Asset Identity, Registry, Metadata & Dependencies

### 🆔 Identitäten mit getrennten Aufgaben

| Identität | Vertrag |
| --- | --- |
| Logical ID | Lesbare, bestehende `AssetId`-Strings und Aliase, keine Massenumbenennung |
| Asset GUID | Persistente Projektidentität bei Rename/Move |
| Content Hash | Identische konkrete Binärdaten; Deduplizierung und Integrität |
| Cook Key | Hash aller relevanten Cook-Eingaben, Tool-/Schema-Versionen und Target |
| Revision | Versionierter veröffentlichten Datenstand, Hot Reload |
| Runtime/Resource Handle | Index + Generation; Identität von Residency getrennt |

Registry erhält Indizes GUID, Logical ID, Type, Tag, Package, Content Hash, Forward/Reverse Dependencies. Kein wiederholter String-Lookup in heißen Render-Loops. Mount atomar: Kandidat komplett validieren, Duplikate/fehlende Abhängigkeiten melden; nur bewusst erlaubte Development Overrides; keine stillen Ersetzungen. Typisierte Asset Records enthalten Version, Revision, Package/ChunkRange, Flags und getrennte Größen (Source, compressed, decode peak, CPU/GPU resident, min/max residency). Bestehende `estimatedBytes` nicht als reale Allocation interpretieren.

### 🧩 Abhängigkeiten und Asset-Typen

- **Hard / Build-only** · Vollständig auflösen und Zyklen mit Pfad melden; Build-DAG.
- **Soft / Optional** · Bei Bedarf laden, gültiger Fallback; zulässige zyklische Referenzen nicht rekursiv laden.
- **Editor-only** · Source, Previews, Import-Metadaten nicht in Shipping.
- **Server / Client** · Autoritative Kollisions-/Gameplay-Daten von Darstellung trennen.
- **Reverse Dependencies** · Gezielt betroffene Cooks, Reimport und Hot Reload auslösen.

Mesh (static/skinned, LOD/meshlet), Material/Instance/Surface, Texture (2D/cube/volume/array), Skeleton/Clip/Rig/Retarget, Scene/Prefab/Cell/Terrain, Collision/Physics Material/Hitbox Rig, Audio/Sound Event, Shader, Effect/Decal/Emitter, Sky/Weather/Lighting Bake und Gameplay Data. Neue Typen nur mit konkretem Consumer.

Character → Skeletal Mesh + Skeleton + Animation Set + Hitbox Rig → Material → Texture/Shader. Dedizierter Server lädt nur die für Simulation notwendigen Dependencies. `resolveDependencies(root)`, `buildLoadPlan(root, profile)`, `findReverseDependencies(changed)` als vorgeschlagene schmale Verträge. Tests: mehrere Mounts, Alias/Rename, fehlendes Ziel, Hard Cycle, gleiche Bytes unter zwei IDs, Soft-Fallback, Cancellation und 10k–100k synthetische Records.

### 🧾 Provenance und Rechte

`GltfMetadata.cpp::validateGltfAssetMetadata` verlangt heute `original_project_asset`. Das vorhandene Schutzverhalten bleibt Standard, bis eine ausdrücklich freigegebene Projekt-Policy weitere Rechte sauber prüft. Herkunft/Autor/Lizenz/Redistribution/Source Hash/Recipe/Tool/Review speichern. Kein Lizenznachweis durch bloßes Label. Externe/AI-generierte Inhalte (z. B. aus Higgsfield) zunächst in Quarantäne: Rechts-/Provenance-Prüfung → Geometrie/Texture Validation → Cooking → Visual Acceptance → Registry. Bestehende Owner-Idee Starter Library separat verlinken; keine Downloads oder Freigaben ohne Auftrag. Naming-Konvention als Vorschlag (SM_, SK_, T_, M_, MI_, AN_, RIG_, COL_, PF_, FX_, SFX_, MAP_), bestehende Nemisis-IDs erhalten.

---

<a name="kapitel-19"></a>

## 🛠️ AST-04 · Asset Cooking, Derived Data Cache & Build Graph

Die vorhandenen `cook_fbx.py`, `cook_mesh.py`, `cook_texture.py`, `cook_material.py` und ihre Tests bleiben Ausgangspunkt. Gepinnte Tools und atomare Outputs sind bereits ein guter Vertrag. Nemisis-spezifische Rezepte (`asset_readiness_check.py`, `cook_operator_lods.py`, Project-FPS-Cooks) auf generische Mechanismen untersuchen; Spielprofile und konkrete Asset-Namen bleiben im Game.

- **Inspect** · Source + Abhängigkeiten erfassen; Importprofil wählen.
- **Normalize** · Canonical IR erzeugen und validieren.
- **Resolve** · DAG für Hard-/Build-Dependencies und Target Profile erstellen.
- **Cache Lookup** · Cook Key prüfen; validen Output wiederverwenden.
- **Cook** · Nur fehlende/veraltete Outputs in bounded Worker-Jobs erzeugen.
- **Publish** · Hash, Formatversion und Checks prüfen; atomarer Austausch nach Erfolg.
- **Package** · Ausgewählte Runtime-Roots und ihre Dependency Closure bündeln.

**Cook Key:** Hash von Source Content, kanonisch serialisierten Import Settings, Recipe-Version, Cooker/Tool-Version, Target Platform, Output Schema und Dependency Cook Keys. Inhalt statt zufälliger absoluter Pfade, Zeitstempel oder Namen. Reproduzierbarkeit je Toolchain/Plattform prüfen; nicht deterministische Outputs ausdrücklich kennzeichnen und messen. Lokaler content-addressed DDC zunächst als Datei-Cache: atomare Writes, Checksums, parallele Writer, Locking, Speicherlimit, GC, keine halben Einträge. Shared DDC später nach stabilen Schlüsseln und Mehrprozess-Tests. Kein eigener Cache-Server auf Vorrat.

Build Graph: Source → Import → Validation → Geometry/Texture/Material/Animation/Collision Cook → Package; Reverse Dependencies invalidieren nur tatsächlich abhängige Schritte. Begrenze CPU Jobs, RAM/Decode Peak, externe Blender-Prozesse, Disk-I/O und GPU-Baking; keine unkontrollierten Worker-Pools neben Core Job System. Fehlgeschlagene Cooks erhalten letzten gültigen Output. Fehlerreport pro Asset mit Stage, Source/Recipe/Tool und konkretem Befund.

**Abnahme:** Cold/Warm Cook, Rename ohne Re-Cook bei identischen Inputs, Änderung einer Textur invalidiert nur betroffene Rezepte, Cache-Korruption/abgebrochener Build, gleichzeitige Agents, reproduzierbarer Clean Checkout.

---

<a name="kapitel-20"></a>

## 📐 AST-05 · Geometry Cooking & High-Poly Assets

### 🔍 Aktueller Cooker

`cook_mesh.py` (meshoptimizer 1.1.1 über CMake-Version 1.1) ordnet opake Triangle-Indizes für den Vertex Cache um. Ursprünglicher Binärstream bleibt erhalten, neue Index-Accessors werden angehängt. Tests schützen Triangle-Multiset, BLEND-Reihenfolge und vorherigen gültigen Output. Keine vollständige Simplification-/Compression-Pipeline. Nemisis `cook_operator_lods.py` enthält bereits separate meshoptimizer-v0.25-basierte, attributgewichtete Index-LOD-Rezepte mit Source-/Payload-Hashes; sinnvoll konsolidieren statt die vorhandene Arbeit zu verlieren.

- **Validate** · Topologie, degenerate Triangles, Bounds, Sections, Attribute und Skinning prüfen.
- **Generate** · Fehlende Normals/Tangents/UV- oder Color-Streams nach klarer Policy.
- **Dedup** · Identische Vertex-Attribute zusammenführen; Seams, Skin Weights und Materialgrenzen schützen.
- **Simplify** · Fehlerbasierte LODs, Silhouette und Animation-Endeffektoren erhalten.
- **Optimize** · Cache, optional Overdraw, Vertex Fetch pro LOD; BLEND-Reihenfolge schützen.
- **Pack** · Quantisierung, lokale 16-/32-Bit-Indizes, komprimierte Streams, Layout-Metadata.
- **Partition** · Räumliche Cluster, Meshlets, Bounds/Normal Cone und streambare Pages erst mit RND-03/07.

| Geometry-Verfahren | Ziel |
| --- | --- |
| Shared Vertex Index LOD | Bestehende Bind-Vertices teilen; sinnvoll für ausgewählte skinned Assets |
| Independent Vertex/Index LOD | Niedrige LODs ohne vollständigen High-Poly-Vertex-Speicher resident halten |
| HLOD | Offline gruppierte, statische Fern-Proxies; gemeinsame Materials und Übergänge |
| Meshlets | Optionaler Cluster-Pilot mit RND-07, kein eigener zweiter Geometry-Pfad |

Beispiel Packing: Float-Layout (Position 12, Normal 12, Tangent 16, UV0+UV1 16, Color 4) = 60 B/Vertex. Beispiel packed (Position 8, Normal 4, Tangent 4, UVs je 4, Color 4) = 28 B/Vertex. Bei 1 Mio. eindeutigen Vertices ≈ 57,2 vs. 26,7 MiB, ≈ 30,5 MiB Einsparung nur für Vertex-Daten; keine Aussage über reale Novacore-Layouts, Indizes oder GPU-Performance. Quantisierung pro Bounds/Cluster; Tiling-UVs nicht fälschlich auf UNORM 0–1 beschränken, Bone Indices/Weights und Deformationsfehler separat validieren.

High-Poly → optimiertes Mesh → Baking: Tangent-space Normal, AO, Curvature, Thickness, Height, Material-ID Masks, Lightmap UV, optional Bent Normals. MikkTSpace als gemeinsamer Bake/Render-Tangent-Vertrag evaluieren. Künstlerische Hero-/First-Person- und Gelenk-LODs dürfen manuell gepflegt werden. Pro LOD gemessener geometrischer und visueller Fehler, Vertex/Index-Bytes, Cache-/Overdraw-Metriken; RND-03 selektiert LODs über projizierten Fehler und Hysterese.

---

<a name="kapitel-21"></a>

## 🖼️ AST-05 · Texture Cooking & Runtime-Verwertung

`cook_texture.py`: KTX Software 4.4.2, UASTC, Mips, sRGB/data-Unterscheidung, `ktx validate`, atomare Veröffentlichung. `ImageDecoder.cpp` dekodiert nur PNG/JPEG in RGBA, daher fehlen dem GPU-Pfad noch die vorbereiteten Runtime-Formate. RND-02-Pilot bleibt kanonischer Task für komprimierten GPU-ready Load und Chunk-Pfad.

### 🎨 Semantische Mip- und Texture-Verträge

| Semantic | Cook-Regel / Formatkandidat |
| --- | --- |
| Base Color | sRGB, Filterung in linear; BC7 sRGB oder geeignete BC1 |
| Normal | linear, renormalisierte Mips und ggf. Roughness-Variance; BC5 |
| Roughness/Metal/AO | linear, geeignete Channel-Packing- und Filterregeln, BC4/BC7 |
| Emissive | sRGB-Farbsemantik bzw. HDR wenn nötig, nicht alles auf SDR beschneiden |
| Opacity | Alpha Coverage erhalten, MASK in Color/Depth/Shadow konsistent |
| Height/Lightmap | Präzision und Skalierung; R16 oder passendes komprimiertes Format |
| HDRI | lineare HDR-Daten, Environment Prefiltering, BC6H oder geeignete HDR-Repräsentation |

Portable Profil: Basis UASTC im KTX2-Container, Transcoding zu tatsächlich unterstütztem GPU-Format; Desktop-Profil: bereits BC-komprimierte Mips direkt laden. BC-Format-Support pro Capability prüfen; PNG/JPEG kompatibler Development-/Fallbackpfad. KTX2 Level-Index und Ranges validieren, nur benötigte Mips lesen. Normal/Opacity/Mip-Qualität, CPU-Transcodekosten und tatsächliche GPU Allocation vergleichen. Ein voll allokiertes Image mit teilweise hochgeladenen Mips spart nicht automatisch VRAM; RND-02 entscheidet über kleinere Images oder spätere Sparse/Virtual Texture.

### 🧩 Content-Produktivität

Texture Atlases (Padding/Gutters/Mips und kompatible Materialien), Trim Sheets (industrielle Gebäudemodule, Kanten, Rohre), Texture Arrays (kompatible Formate/Dimensionen) und wiederverwendbare Textursets. Studio zeigt Texture Density in Texels/Meter mit pro Asset-Kategorie definiertem Profil; nicht jede dekorative Kleinigkeit erhält individuelle 4K. Hero-/Viewmodel-Assets dürfen mehr Budget erhalten. Texture-Memory- und Quality-Messung mit RND-02/04 gemeinsam, keine zweite GPU-Texturverwaltung.

---

<a name="kapitel-22"></a>

## 🎨 AST-05 · Material Assets, MaterialX, Shader & Surface Types

`cook_material.py`: MaterialX 1.39.5, Vulkan GLSL-Generation, `glslc --target-env=vulkan1.1`, Vertex-/Fragment-SPIR-V im ZIP. Das ist ein Offline-Pilot; Layout-, Descriptor-, Feature- und Lighting-Verträge fehlen für ein allgemeines Materialgraph-System. RND-04 besitzt gemeinsame HDR/PBR-Templates und Shader-/Pipeline-Architektur.

- **Import** · glTF PBR oder MaterialX Graph validieren; Canonical Material Definition.
- **Analyze** · Typ-/Zyklusprüfung, Constant Folding, Dead Nodes und Feature-Kosten.
- **Compile** · Begrenzte Template-Varianten, SPIR-V, Reflection/Layout Hash, Dependency Keys.
- **Bind** · Material Instance mit Parameter- und Texture-Handles, unabhängig von Geometry.
- **Inspect** · Material Lab/Preview, Sample-/Variant-Kosten und Render-/Cook-Versionen anzeigen.

Surface Type verbindet **Referenzen**, keine Rendering-Logik in der Simulation: `surface.industrial.steel` → `material.steel.brushed`, `physics.steel`, Footstep Set, Impact FX, Decal Set. Physics besitzt Reibung/Collision; Audio besitzt Sounds; Game bestimmt Gameplay-Policy. Material-Layer (Nässe/Schnee/Rost/Schmutz/Coat) als Daten und spezialisierte Features. Render-only Texture/Material-Änderung darf kein autoritatives Surface-ID-/Physics-Verhalten verändern. Gameplayrelevante Surface-Revisionen in den Content-Compatibility-Hash einbeziehen.

Shader Assets: Stage-SPIR-V, Source-Dependencies, Reflection/Descriptor-Layouts, Feature/Variant Keys, Renderer-Kompatibilität; bestehenden CMake-Shader-Build schrittweise integrieren. MaterialX nur für unterstützte Nodes oder Baking, nicht jede graph-generierte Pipeline unkontrolliert im Runtime-Renderpfad zulassen.

---

<a name="kapitel-23"></a>

## 🦴 AST-05 · Skeleton, Animation & Rigging Assets

### 🔍 Bestand

`GltfDocument.hpp`, `GltfAnimationBridge.cpp` und native Skeletons/Clips. CubicSpline-Tangenten werden beim Import gespeichert, im Bridge-Pfad aber mit Warnung linear approximiert (`96–132`). Optional Ozz-Adapter (`cmake/OzzAnimation.cmake`) statt zweiter Animationskompression evaluieren. Animation Runtime/IK/Controller im späteren separaten Audit; AST verantwortet Formate und Import/Cook-Verträge.

Character Asset besteht aus Skeletal Mesh, Skeleton, Skin Binding, Material Set, Rig, Sockets, Animation Library, Retarget Profile, Hitbox Rig und Physics Asset. Animationen nicht jedes Mal gemeinsam mit allen Texturen im GLB laden. Skeleton-Fingerprint aus stabilen Joint-IDs, Hierarchie, Bind Pose, Mapping, Achsen und Revision; nicht allein Bone Names vergleichen. Bei Retargeting explizites Profil.

- [ ] Finite/normalisierte Weights, Joint-Range, inverse Bind Matrices und RH-Transformkonvention prüfen.
- [ ] Skeleton/Clip-Kompatibilität und CubicSpline-Referenztrajektorie nachweisen.
- [ ] Keyframe Reduction, konstante Tracks, Quaternion/Track Compression und Resampling mit Fehlerbudget.
- [ ] Root Motion und Events explizit extrahieren, zeitliche Genauigkeit erhalten.
- [ ] Hand/Finger/Grip/Item Socket und Endeffektor-Fehler im FP-Rig messen.
- [ ] Mehrere Character-Instanzen nutzen denselben Skeleton-/Clip-Content ohne Posen zu teilen.

Generische Prüfungen aus `asset_readiness_check.py` und Project-FPS-Cooks übernehmen; die konkreten Nemisis-Asset-IDs, Pflichtsockets und Animationspolicy bleiben im Game. Keine automatische Retarget-Freigabe nur aufgrund gleicher Namen. Ozz- und nativer Fallback-Pfad anhand identischer Posen vergleichen.

---

<a name="kapitel-24"></a>

## 🧱 AST-05 · Collision, Navigation, Audio & weitere Cook-Typen

Render-Mesh, Collision Mesh und autoritative Query-/Hitbox-Geometrie getrennt. Primitive Box/Sphere/Capsule, OBB, Convex Hull, Convex Decomposition, Compound Shapes, manuell definierte Proxy-Geometrie, statische Triangle Meshes. Studio zeigt und editiert Shapes. Offline BVH/Acceleration für statische Szenen; dynamische Bodies bevorzugt Convex/Compound mit begrenzter Komplexität und vorbereiteten Mass-/Inertia-Daten. Physics/Jolt/KCC bestimmt die endgültigen Backend-Formate im nächsten Audit. Kein Collider-Umbau durch Render-LOD oder Texture-Streaming. Server-Package enthält nur nötige Collision/Query/Hitbox-/Gameplay-Daten.

Navigation: optional späterer Recast/Detour-Pilot, Navmesh Bake mit Walkability, Agent-Höhe/Radius, Traversal-/Jump-/Drop-Links und Collision-Revision; nicht als bereits implementiert ausgeben. Audio: WAV/FLAC Source, kurze SFX vor Match/erster Nutzung bereit, Musik/Ambience als komprimierte Streams (Opus/Vorbis evaluieren), Sample Rate/Channels, Loop Points und Sound Event Metadata. Gameplay Data: versionierte Schemas und autoritative Compatibility Hashes; reine visuelle Änderungen getrennt. Shader und Lighting-Bakes als typisierte Artefakte. Details Physics, Animation, Audio und World bleiben in ihren zukünftigen Fachanalysen.

---

<a name="kapitel-25"></a>

## 🗂️ AST-06 · Native Runtime Formats, VFS & Packaging

### 📦 Formate nur bei konkretem Nutzen

GLB/glTF bleibt Austausch/Legacy; KTX2 bleibt standardisiertes Texturformat. Als Vorschlag `.ncasset` (typisierter Container), `.ncpak` (Package), später `.ncmap`, `.ncprefab`, `.ncmeta.json`. Kein bloßes Umbenennen vorhandener Dateien und kein paralleles Format ohne gemessenen Random-Access-/Streaming-Vorteil. Erst ein vertikaler Slice mit Geometry/Texture Chunks und kompatiblen Adaptern.

- **Header** · Magic, Container-Version, Asset-Type, Total Size.
- **Identity** · GUID, Content Hash, Recipe-/Type-Version.
- **Dependencies** · Typisierte Asset-Refs, Profile und sichere Closure.
- **Chunk Directory** · Type, Codec, 64-Bit Offset, Stored/Decoded Size, Alignment, Flags, Checksum.
- **Metadata** · Bounds, Layouts, LOD Error, Mip Count und Resource-Refs.
- **Payload** · Unabhängig lesbare Geometry-, Texture-, Animation- oder Collision-Daten.

Explizite Byte-Reihenfolge und Serialisierung, keine rohen C++-Structs, Pointer, Compiler-Padding oder Plattform-Layouts als persistiertes Format. Jede Range vor Lesen/Allokation prüfen; unknown codec, inkompatible Version, kurze Reads, korrupten Hash, Überlappungen und Decode-Bomben ablehnen. Type-/Container-/Recipe-/Package-Version getrennt. Zstd/LZ4/uncompressed je Chunkklasse messen (Bytes, Decode Speed, Peak RAM, Random Access), bereits GPU-komprimierte Daten nicht pauschal erneut komprimieren.

### 🗄️ Virtual File System

`io/FileSystem.cpp` liefert bisher synchrone Reads und Polling; `StageRuntimeData.cmake` kopiert Runtime-Ordner mit wenigen Ausschlüssen. Ziel: Mount Table `/engine/`, `/project/`, `/packages/`, `/cache/`, `/user/`, optional später `/mods/`; kanonische Pfade, explizite Mount-Priorität, autorisierte Development Overrides, keine Overrides im Competitive Shipping. Ein `readAsync(package, offset, length, priority)` liefert Ticket + Cancel; bounded portable Worker zuerst. Windows Overlapped I/O, DirectStorage oder Linux io_uring nur als Benchmark-gestützter späterer Pilot.

| Testbereich | Beispielgröße (kein Produktionslimit) |
| --- | --- |
| Metadaten | 4–64 KiB |
| Geometry Pages | 64–256 KiB |
| Streaming Chunks | 256 KiB–1 MiB |
| Sequentielle Daten | 1–4 MiB |

Chunk-Größe, Queue Depth, Read Amplification, Alignment, Decode Peak und Storage-Latenz vergleichen. Package-Roots: base/shared UI/Shaders/Fallback, Characters/Animations, Items/Viewmodels, map-specific Cells/Lighting/Render, server-only Map/Collision/Gameplay. Profile Studio, Development, Playtest, Shipping Client, Dedicated Server, Benchmark; Build schließt nur benötigte Dependency Closure ein. Kein Source-DCC-Content, unnötige Thumbnails oder unlizenzierte Daten shippen. Chunk-/Package-Hashes, atomare Aktivierung/Rollback, Client/Server-Compatibility. Große Source Assets ggf. Git LFS oder freigegebener Asset Storage, reproduzierbare Outputs DDC, Release-Packages Artefaktspeicher. Konkrete Storage-Lösung ist offene Entscheidung.

---

<a name="kapitel-26"></a>

## 🔄 AST-07/08 · Runtime Manager, Async Loading & Residency

### 🪪 Handles und Ownership

`MeshHandle` (Index + Generation) und `sharedMeshData()` bleiben wertvolle Basis. Trenne stabile Asset GUID, typisierten Runtime Handle und Resource Handle (CPU/GPU). Pro Revision immutable Data; Asset-Identität bleibt auch bei Eviction erhalten. Strong/Weak/Scoped/Frame/Pinned/Streaming-Leases als konkrete Nutzungsverträge; GPU-Ressource erst nach letztem Submission-Completion retire. Kein generischer Manager, der Renderer-/Physics-Lifetime ohne klare Zuständigkeit übernimmt.

- **Unloaded / Queued** · Request coalescen, Hard-Dependencies auflösen, Load Plan budgetieren.
- **Reading** · Selektive asynchrone Reads, Cancel/Generation, Fehler.
- **Decoding** · Bounded Worker, checked decoded-size, temporäre Bytes budgetieren.
- **CPU Ready** · Validierte immutable Revision; CPU-only Assets direkt nutzbar.
- **GPU Upload Pending** · RND-02 Queue mit Bytes-/Zeit-/Job-Limit, Timeline Completion.
- **Resident** · Erst nach Completion publizieren; Mip/LOD/Chunk-State separat.
- **Retiring / Evicted** · Leases und GPU-Tickets respektieren; sichere Fallbacks; Cancel/Failure explizit.

`GameApp::updatePlayableResourceLoading` besitzt bereits eine CPU-Import-`jthread`, Stop Token und Rückgabe auf Hauptthread; sequenzieller, mapspezifischer Pfad. Diese Lösung in gemeinsamen Engine-Load-Scheduler überführen, CPU/GPU-Phasen, responsive Loading Screens, Cancellation und gültige Resultate bei Abbruch erhalten. `AssetStreamer::popBudgeted` sortiert komplette Pending-Liste und baut Index neu auf; kleine Listen OK, große Chunk-Mengen benchmarken. Bucketed Priority Queue mit Aging als Kandidat, Heap/Vector/Deadline-Queues vergleichen. Deduplizierung über `(asset, revision, chunk/quality)`; Promotion statt doppelter Jobs, bounded Queue und Backpressure je I/O/Decode/Upload. Core-Job-System später gemeinsamer Ausführungspfad; keine unkoordinierten Pools.

### 🏃 Predictive Streaming für schnelle FPS

- **T0 · Match Critical** · Collision, Query Data, Gegner-Grunddarstellung und essentielle Items vor Start vollständig bereit.
- **T1 · Visible Base** · Grobe Geometrie + brauchbare niedrige Mips, konservativ resident.
- **T2 · Near Quality** · Hochwertige LODs/Mips dynamisch nach Bedarf.
- **T3 · Decorative** · Opportunistischer Detail-Content bei Budget.
- **T4 · Optional Ultra** · Nur bei verfügbarem Speicher und Frame-Time-Reserve.

Vorausladedistanz `d ≈ velocity × readyLatency + reserve`, mit P95 der gesamten Queue/Read/Decode/Upload/Publish-Latenz. Beispiel 20 m/s × 0,35 s + 10 m = 17 m; reine Planungsrechnung. Blickwechsel, Teleports, Portal-/Sektor-Sichtachsen und erwartete Bewegung zusätzlich berücksichtigen; eine 180°-Drehung darf nicht auf vollständigen High-LOD-Load warten. RND-03 liefert Bounds, Sichtbarkeit/History und projizierte Texeldichte. Eviction gewichtet letzte Nutzung, Prognose, Gameplay-Relevanz, Wiederladekosten, Größe, Mip/LOD-Fallback, aktive Leases und GPU-Arbeit; Hysterese gegen Thrashing. CPU- und GPU-Budgets gemeinsam, kein OOM-Fix durch unkontrollierte Konstantenerhöhung.

Beispiel Budget 2 MiB/Frame × 165 FPS = theoretisch 330 MiB/s; 256 MiB ≈ 0,78 s nur bei voller Ausschöpfung, keine gemessene reale I/O-/Uploadleistung. RND-01/02 besitzt Allocator/Transfer/Retirement, AST liefert Requests, Chunk-Decoding, Leases und Quality Policy. Vor Matchstart darf essentielle Simulation nicht von visuellen Streaming-Entscheidungen abhängen.

### 🔁 Hot Reload & Revision Swap

FileChangeTracker existiert (Existenz/Größe/mtime). Debounce → Dependency Analyse → Background Reimport/Cook → Validation → Revision Candidate → safe Publish → Deferred Retirement. Ungültiges Update lässt alte Revision aktiv. Materialparameter günstig, Texture/Mesh asynchron, Shader nur layout-kompatibel, Clips nur mit kompatiblem Skeleton; Skeleton kontrolliert neu initialisieren; Collision/Gameplay/Network-relevante Daten nur in autorisierten sicheren Simulationskontexten, kein unkontrolliertes Match-Hot-Reload. Laufende GPU-Jobs nicht früh freigeben, Cancel stale results per Generation und Revision. Tests über mehrere Reloads, Crash-/Error-Pfad, Änderungen während Preview, Map-Wechsel und gleichzeitige Reader.

---

<a name="kapitel-27"></a>

## 🗺️ AST-09 · World, Prefabs, Studio und gemeinsame Consumer

World Instances: Geometry Handle + Material Instance + Transform + Collision/Surface Ref + Gameplay Tags. Prefabs fassen wiederverwendbare Raum-/Gebäudemodule mit Licht, Collidern und Interaktionspunkten zusammen; lokale Overrides ohne Geometry-Duplikat. World Cells logisch/räumlich mit Static Instances, HLOD, Texture Deps, autoritativer Collision, Lighting-/Reflection Probes, Vegetation Density/Seeds, Audio; mittelgroße FPS-Maps brauchen nicht zwingend Open-World-Komplexität. Zunächst Sektor-Pilot und vollständige Match-critical Base laden. Offline HLOD: Cluster, vereinfachte Proxy-Geometrie, kompatible Materialbindings/Atlas, konsistente Übergänge; RND-03/07 für GPU-Pfad. Keine neue World Partition Engine vor realem Bedarf.

**Studio-Bestand:** `AssetBrowser.cpp`, `CatalogThumbnails.cpp`, `AssetPreview.cpp`, `WorldMeshResources.cpp`, `StudioAssetBrowser.cpp`. Katalog/Preview/Projektpfade bereits implementiert; weiterverwenden. Current Preview lädt statisch synchron, begrenzt, behält alte Ressource bei unmittelbar fehlgeschlagenem Import. Sicheren async Revision Swap ergänzen und tatsächliche Residency separat anzeigen. Keine neuen Workspace-Tabs ohne Entscheidung; vorhandene Content/World/Character/Materials/Diagnostics nutzen.

- **Import Wizard** · Source auswählen, Profil/Typ erkennen, Source Inspection, Import Settings, Cook/LOD/Collision Settings, Preview und Validation, atomare Registry-Übernahme.
- **Inspector** · GUID, Source, Revision, Triangles/Bounds, LOD Error, Texture Mips/Format, Materials, Skeleton/Clips, Collision, Dependencies, Peak CPU/GPU Bytes, Residency, Issues.
- **Preview** · Wireframe, Normals/Tangents, LOD/Collision, Skeleton/Timeline, PBR-Licht/HDRI, Texture-Kanäle/Mips, Audio/Prefab/Particle soweit unterstützt.
- **Browser** · Suche/Tags/Typ/Folder, stable IDs, bounded Thumbnail Jobs und DDC; Reverse Dependencies und Reimport.
- **Roundtrip** · Importieren → platzieren/ändern → Save/Open → Play Map am exakten Pin, gleiche Datenverträge im Game.

Game-spezifische Bindings (`DevAssetBindings`, `GameAssetCatalog`, `GameApp`, `AuthoredMeshes`) schrittweise in Engine-Mechanismen und Spielpolicy trennen. Kein neuer paralleler Runtime-Katalog. Relevante Agent-Aufträge und Tests in den bestehenden Nemisis-/Studio-Notes; gemeinsame Integrations-Gates im Revisionsregister.

---

<a name="kapitel-28"></a>

## 🏗️ AST · Modulare Zielstruktur

Die kürzlich extrahierten `GltfSource.cpp` und `GltfAccessors.cpp` behalten. `GltfDocument.cpp` (ca. 1.436 physische Zeilen im Audit) nach Verantwortung weiter schneiden. Nur bei echtem Consumer Dateien schaffen, bestehende öffentliche Includes kompatibel halten, mechanische Extraktion und Verhaltensänderung in getrennten reviewbaren Slices. Namen sind Zielvorschläge, nicht heutige Dateiliste.

```text
engine/include/novacore/assets/  # öffentliche Verträge, bestehende Header erhalten
engine/src/assets/
  import/gltf/                 # GltfSource, GltfAccessors, GltfValidation
                               # GltfExtensions, SceneHierarchy, Transforms
                               # MeshReader, MaterialReader, TextureReader
                               # SkinReader, AnimationReader
  data/                        # Mesh/Texture/Material/Scene/Skeleton/Clip/Collision
  registry/                    # AssetRegistry, Manifest, Identity, DependencyGraph
                               # AssetIndex, Metadata
  formats/                     # Header, Version, ChunkDirectory, Reader, Writer
  runtime/                     # AssetManager, HandleTable, LoadContext, Revision
  streaming/                   # AssetStreamer, Scheduler, Budget, Request, Prediction
  residency/                   # Lease, EvictionPolicy, Statistics (CPU/Requests)
engine/src/io/                 # FileSystem, FileChangeTracker, AsyncFileReader
                               # VirtualFileSystem, MountTable, PackageReader
engine/src/render/             # GPU resources, upload, synchronization: RND ownership
  vulkan/resources/mesh/       # existing GpuMeshStore / upload, GeometryPool later
  vulkan/resources/images/     # image/mip residency and descriptor publication
 tools/asset_cook/             # existing scripts; grow recipes, geometry, textures,
                               # materials, animation, collision, packaging, cache,
                               # validation as real responsibilities
 tools/world_editor/assets/   # existing Browser, Preview, Thumbnails, resources
```

- **GltfDocument → Import Orchestration** · Node-/Matrix-Slice zuerst; Mesh-/Material-/Skin-/Animation-Reader nach Tests.
- **Mesh.cpp → Shared Asset Handles / Render Resource Adapter** · Öffentliche Kompatibilität, keine doppelte Registry.
- **AssetManifest/Registry → Identitäten, Version und Graph** · Atomare Mounts, Dependency Closure und Indizes.
- **AssetStreamer → Gemeinsame Request Pipeline** · Bounded worker, CPU-state/lease, Übergabe an RND-02.
- **ImageDecoder → Source vs Runtime Decoders** · PNG/JPEG-Development erhalten, KTX2-/Chunk-Pfad ergänzen.
- **StaticWorldMesh/WorldSurface → Runtime Resources + Material Binding** · Editor und Spiel teilen Geometry/Collision-Verträge.

**Ziel:** kleine wartbare Module mit explizitem Datenbesitz, kein Rewrite, keine spekulativen Manager oder leeren Ordner. Architekturregeln aus `docs/architecture/MODULAR_ARCHITECTURE.md` beibehalten.

---

<a name="kapitel-29"></a>

## 🎯 AST-10 · Performance, Produktionsziele und Teamgrenzen

- **Frame-Time-Ziel (gemeinsam RND)** · 6,06 ms bei 165 FPS
- **Main-Thread Asset-Arbeit P99 (Vorschlag)** · ≤ 0,25 ms
- **Synchrone File Reads im Match-Hot-Path (Ziel)** · 0
- **Fehlende kritische Match-Assets vor Start (Ziel)** · 0

Diese Zielwerte gelten für definierte Referenzgeräte/Presets; sie sind keine Messungen. QA-Note enthält Benchmark-/Contract-Matrix mit Cold/Warm Cache, Registry Scale, Instance Reuse, Dense Map, High-Poly, 2K/4K Textures, Fast Traversal/Rotation, Cancel, Memory Pressure, corrupt Chunks, parallel DDC, Hot Reload, Langzeit und Shipping. Erfasst werden I/O/Decode/Upload Throughput, request P95/P99, queue depths, cache hits, dedup ratio, peak RAM/GPU/temporary bytes, Evictions/reloads, Cook Duration, Draws und Frame Times. Bestehende Nysa-Baseline und RND-08 gemeinsam nutzen; keine zweite Benchmark-Definition.

- **Asset Technology** · Registry, Import, Cooker, DDC, CPU I/O/Decode, Load Plans, Package/lease policy.
- **GPU Foundation & Renderer** · Capability, VMA, Timeline, Upload, GPU allocation/residency, Geometry/Material Table.
- **Physics / Movement / Networking** · Autoritative Collision, Surface Types, Content Compatibility, Server-only Roots.
- **Animation / Audio / World** · Typisierte Datenformate und Verbraucher; eigene Runtime-Fachpläne folgen.
- **Studio & Nemisis** · Import/Preview/Authoring und Spielintegration am gleichen Engine-Vertrag; game-specific policy bleibt im Game.
- **QA** · Unabhängige Messungen und Acceptance, Pin-Änderung erst nach gesonderter Freigabe.

Details zu Ausführung, AST-00–10 und nativen Aufgaben: **02 · Roadmap & Architecture**. Konkrete Defekte und Risikohypothesen: **03 · Bugs & Regressionen**. Research-Entscheidungen: **04 · Owner-Ideen & Research**. Abnahmematrix: **05 · QA, Benchmarks & Contracts**. Der Canvas verlinkt diese vorhandenen Notes und Aufgaben; Task-Status ist kanonisch in `state.tasks`.

### ✅ Erste umsetzbare Slices

↳ [ENG · P0 · AST-01 · AST-P01 · Node-Normalen und Transformketten korrigieren](../tasks/AST.md#eng-b5676c68)
AST-P01 · Node-normal correctness zuerst, ohne Kamera-/Skinning-Konvention zu verändern.

↳ [ENG · P0 · AST-01 · AST-P02a · Checked Accessors und bounded File Reads](../tasks/AST.md#eng-e7594006)
AST-P02a · Allocations und Bytebereiche vor Decode prüfen.

↳ [ENG · P0 · AST-01 · AST-P02b · Gemeinsame sichere Source- und URI-Auflösung](../tasks/AST.md#eng-8a0b275c)
AST-P02b · Einheitliche sichere Projekt-/Source-Pfade.

↳ [ENG · P0 · AST-02 · AST-P03 · Shared Geometry ohne Material-/Tiling-Kopien](../tasks/AST.md#eng-aff4cbc1)
AST-P03 · Gemeinsame Geometrie, Material-Overrides unabhängig.

↳ [ENG · P0 · AST-03 · AST-P04 · Typisierten Dependency Resolver und Load Plans entwickeln](../tasks/AST.md#eng-269226ed)
AST-P04 · Typed Dependency Resolver und atomare Load Plans.

↳ [ENG · P0 · RND-02 · Runtime-Chunks und komprimierte Texturen pilotieren](../tasks/RND.md#eng-9c01f91b)
AST-P05 · Bestehende RND-02-Aufgabe für KTX2 und Runtime-Chunks, keine zweite Task.

↳ [NEM · P0 · AST-09 · AST-P06 · Game-Asset-Loading an gemeinsame Engine-Verträge migrieren](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/AST.md#nem-04d2ce63)
AST-P06 · Nemisis-Loading schrittweise an den generischen Engine-Vertrag binden.

---

<a name="kapitel-30"></a>

## 🧱 Physics & Collision Deep Dive · AAA-like FPS

**Fachanalyse 03/14 · PHY-00 bis PHY-11 · Quellcode-Audit 05.12.2026** · **Geplant** **Backend-Entscheidung offen**

- **Aktueller Matchserver** · 60 Hz
- **Aktuelle RigidBody Standardkapazität** · 512 Bodies
- **CharacterVirtual Curb-Referenzabweichung** · 13,5 cm
- **Client P99 Local Character (Zielvorschlag)** · ≤ 0,20 ms
- **Server P99 12 Characters (Zielvorschlag)** · ≤ 1,50 ms

> **🎯 Zielbild**
>
> Schnelle kontrollierbare Character-Bewegung und hochwertige allgemeine Weltphysik verbinden. Bestehenden FPS-Motor erhalten, allgemeine Jolt-Collision/Rigid Bodies gezielt ausbauen. Kein ungemessener Backend-Wechsel, kein zweiter allgemeiner Solver und kein Renderer-/Physics-Zustandsmix. Physics läuft headless, autoritativ und unabhängig von Render-FPS, visuellen LODs oder Texture Residency.

**Beleggrundlage:** Engine `b1d639714f68d0d472e1cf8e9c56786522a390ef`, Game `2abcee7e51987c221c7bb60c9b6f2874d54ce116` (in Analyse erneut abgefragte veröffentlichte Main-Stände). Die bestehende Pin-/Revisionsregister-Kette bleibt unverändert. Kein neuer Build, keine Testausführung, keine physischen Benchmarks. Codebefunde sind von erwarteten Risiken, historischen Test-Nachweisen und Planungsvorschlägen zu trennen.

### 🧭 Lesepfad & Status

- **PHY-00/01** · Baseline und belegte Correctness-Prüfstellen
- **PHY-02/03** · Collision World, Shape Registry, Broadphase und Unified Queries
- **PHY-04/05** · Character Controller, Contact Solver, Grounding, Stance, Steps und Supports
- **PHY-06/07** · Jolt Rigid Bodies, Constraints, Surface Types, Filters und Events
- **PHY-08/09** · Performance, Fixed Tick, deterministische State-/Query-History
- **PHY-10/11** · Collision-Cook-Consumer, Studio-Integration, Production Acceptance

Die Roadmap enthält dieselben nativen PHY-Tasks mit Abhängigkeiten, das Bugregister die konkreten Risiken und Repros, QA die Testmatrix. Die Canvas-Äste sind Navigation zu diesen Records, nicht eine zweite Aufgabenliste. Die folgende technische Architektur ist vorgeschlagen, keine bereits implementierte API.

---

### 🔍 Ist-Bestand & Codegrenzen

- **Character Controller** · Eigener spezialisierter KCC, horizontaler Sweep mit runden Ecken, Step-up, Ground Snap, Rampen, Wall/Mantle Probes, Depenetration
- **Character Motor** · Engine stepCharacterMotor; Game verwendet eigenen MovementSystem plus FacilityMotor/GreyboxCollision
- **Physics World** · vector<StaticCollider>, IDs als Strings, explizite Boxen/Rampen, begrenzte yaw-/orthogonale Rotation; kein allgemeiner räumlicher KCC-Index
- **Rigid Bodies** · Optionaler Jolt-Adapter, Static/Kinematic/Dynamic, Box/Sphere/Capsule, Mass/Inertia, Gravity, Friction, Restitution, Sleeping, LinearCast
- **Queries** · Jolt Raycast/CastShape/OverlapShape; kein einheitlicher World-Query-Vertrag mit dem KCC
- **Contact / Sensor** · Bounded pre-solve capture, Enter/Stay/Exit, nur aktive kinematische Sensoren; keine garantierte swept occupancy
- **Moving Support** · Engine velocity/carry/jump inheritance und relative sweeps; Game-Adapter lässt dt=0, Support-Vertrag nicht vollständig durchgereicht
- **Replays** · State/Contact-Hashes, Corner-/Sweep-/Support-Fixtures; keine neu geprüfte Cross-platform- oder Production-Parität
- **General 3D / constraints / MT** · Noch nicht vollständig exponiert, Joint API nicht nachgewiesen, SingleThreaded Jolt jobs

CMake registriert `CharacterController.cpp` (~546 physische Zeilen), `PhysicsSystem.cpp` (~543), `RigidBodyWorld.cpp` (~839), `character/CharacterContacts.cpp`, `CharacterSweepFootprint.cpp`, `CharacterSweeps.cpp`, `CharacterProbes.cpp`, `authoring/AuthoredCollision.cpp`, `replay/CharacterMotorReplay.cpp` und `SandboxMovementScript.cpp`. Historisch dokumentierter Controller war ~1495 Zeilen; bestehende Modularisierung erhalten.

`CharacterController.hpp` umfasst StaticCollider/CharacterQuery/Sweep/Resolve/Probe und PhysicsWorld. `PhysicsSystem.hpp` enthält Motor Config/Input/State/Events/Telemetry. `MovementSimulation.hpp` enthält Replay-Commands/Frames/Result. `RigidBodyWorld.hpp` kapselt world/index/generation handles, Desc, Query results, Contacts und Sensors. Kein öffentlicher JPH-Typ. `cmake/Physics.cmake` pinnt Jolt 5.6.0 `e77f175595e64cb44218cc9d9d56fc365ad0e36a`, default-off. FetchContent-Variante nutzt CROSS_PLATFORM_DETERMINISTIC und deaktiviert bestimmte SIMD/FMA-Pfade; installierte Pakete und optimierte Varianten separat prüfen. `cmake/PhysicsTechnology.cmake` registriert den CharacterVirtual-Vergleich nur bei Jolt/Test-Build.

- **Jolt Body-Kapazität** · 512 default · 8192 max
- **Filter-Kategorien** · 8
- **Contact Event Capture** · 0 default · bis 65536
- **Temp Allocator** · 8 MiB + Malloc-Fallback
- **Collision Steps pro Update** · 1
- **RigidBody Gravity** · -9,81 m/s²
- **Engine Character Gravity (Default)** · 24 m/s² nach unten

Gravity-Unterschiede können bewusstes FPS-Tuning sein. Keine ungeprüfte Angleichung. Game-Crouch ist 1,33 m, Engine-Default 1,20 m; Radius jeweils 0,42 m, Standing jeweils 1,80 m. Korrektur gegenüber grober Featureliste: Engine-Motor hat `crouchBlocked`/Event, setzt diesen Flag im untersuchten Körper nicht; Nemisis schützt normales Aufstehen separat. Nicht als generisch fertig markieren.

### 🧪 Jolt-Adoption: drei Kandidaten statt Rewrite

- **A · Legacy** · Box/Ramp-KCC mit konservativem Spatial Index; Referenzpfad ohne Jolt
- **B · Hybrid** · Eigenes Desired Motion/Response-Verfahren mit allgemeinen Jolt-Shape-Queries
- **C · CharacterVirtual** · Eigenes Movement-Tuning mit Jolt CharacterVirtual Adapter

`tests/character_virtual_comparison.cpp` prüft Level Floor, Wall Stop, Glancing Wall, 0,32-m-Curb und 1-m-Barrier. Die erwarteten Endpositionen für den Curb sind NovaCore z=4,000 m, Jolt z=3,865 m. 13,5 cm Differenz ist ein dokumentierter Adoptionsblocker; die Testlogik akzeptiert die bekannte Abweichung explizit und erfasst den ersten Tick über 35 mm. Werte aus Testcode, kein neu gemessener Lauf. B oder C nur nach Replay-/Query-/CPU-/Owner-Vergleich auswählen. Bestehendes Charaktergefühl, Stance, Ground Snap und Momentum sind Akzeptanzkriterien. Kein neuer allgemeiner GJK/EPA-Solver, wenn gepinnte Jolt-Technologie geeignet ist.

- [ ] Bestehende Vergleichsfixture unverändert ausführen
- [ ] Gemeinsame Szenen, Inputs, dt und Toleranzen fixieren
- [ ] Parität an realen Nemisis-Routen und Step-/Corner-/Support-Fällen belegen
- [ ] Backend-ADR und Owner-Akzeptanz vor Default-Wechsel

---

### 🗂️ Zielstruktur und Ownership

**Vorgeschlagene Implementierungseinheiten** unter `engine/src/physics/`, bestehende Include-Pfade über Adapter erhalten. Kein leeres Modul auf Vorrat; reine mechanische Extraktion und Semantikänderung in getrennten Slices.

```text
physics/
  world/       PhysicsWorld, ColliderStore, PhysicsWorldRevision,
               WorldCommandBuffer, PhysicsSnapshot
  geometry/    CollisionShape, ShapeRegistry, ShapeBounds,
               TriangleMesh, HeightField, CompoundShape
  broadphase/  StaticBvh, DynamicAabbTree, SpatialQuery, BroadphaseStatistics
  queries/     Raycast, ShapeCast, Overlap, QueryFilter, QueryCollector
  character/   CharacterController, CharacterSweeps, CharacterSweepFootprint,
               CharacterContacts, CharacterProbes, CharacterGrounding,
               CharacterStepSolver, CharacterDepenetration, CharacterStance,
               CharacterSupport, CharacterMotor
  rigidbody/   RigidBodyWorld, BodyStore, RigidBodyCommands,
               RigidBodySnapshot, PhysicsMaterial
  constraints/ ConstraintRegistry, JointDefinition, ConstraintEvents
  events/      ContactEvents, TriggerTracker, PhysicsEventBuffer
  backends/jolt/ JoltRuntime, JoltWorld, JoltShapes, JoltQueries,
                 JoltFilters, JoltContactListener, JoltJobAdapter
  authoring/   AuthoredCollision, CollisionAssetLoader, CollisionValidation
  replay/      CharacterMotorReplay, PhysicsReplay, PhysicsStateHash,
               PhysicsReplayComparison
  diagnostics/ PhysicsProfiler, CollisionDebugDraw, QueryTrace
```

`CharacterController.cpp` orchestriert Resolve/Geometry, `CharacterSweeps.cpp` kontinuierliche Bewegung/TOI, `CharacterSweepFootprint.cpp` Legacy Box-Sweep, `CharacterContacts.cpp` Manifold/Keys, `CharacterProbes.cpp` Traversal, `PhysicsSystem.cpp` generischen Motor. `RigidBodyWorld.cpp` zur öffentlichen Fassade schneiden: RuntimeLease, Slot-/Native-Shape, Layer Filter, Contact Extraction, Sync und Queries private Jolt-Module. `AuthoredCollision.cpp` bleibt World-to-Physics-Adapter. `include/novacore/physics/` mittelfristig schlanke PhysicsWorld/Types/Handles, CollisionShape/Filter, PhysicsQueries, PhysicsMaterial, CharacterController/Motor, RigidBodyWorld, Constraints, PhysicsEvents und Diagnostics. Jolt bleibt private; `Novacore::Engine` als installierbarer Consumer auch ohne Jolt.

- Engine · Geometry, Queries, constraints, resolved motion und Physikzustand
- Nemisis · Input, Momentum, Sprint/Dash/Slide/Wallrun, Interaktions- und Matchregeln
- AST · Cooked shapes/SurfaceType, GUIDs/Revisionen und Client/Server Package Closure
- RND · Präsentation und generischer Debug Draw; keine autoritative Collision aus Render-Mesh-LOD
- Studio · Editor für echte Engine-Verträge, kein isolierter Preview-Solver
- Core/NET/MOV · Scheduling, Prediction, Simulations-Timing und Policy in ihren jeweiligen Fachplänen

---

### 📐 Collision World, Shape Registry & Broadphase (PHY-02/03)

**Problem:** `PhysicsWorld::resolveCharacter` führt Ground Resolution, Side Penetration, Ground Recheck und Wall Probe aus. `sweepCharacter` enthält initialen Resolve, mehrere FindEarliestSweepHits, Step Clearance und finalen Resolve. `stepCharacterMotor` löst zusätzlich vor/nach Sweep; der Game-Adapter führt weitere Stance-/Mantle-Probes aus. Jeder dieser Pfade kann die gesamte Collider-Liste scannen. Lokale AABB-/Footprint-Rejection ersetzt keinen World-Index.

Beispielmodell: 4096 Collider × 12 Spieler × angenommene 8 vollständige Scans × 60 Hz = 23.592.960 Collider-Besuche/s. Dies sind keine gemessenen Narrowphase-Tests/CPU-Kosten. Tatsächliche Anzahl der Scans hängt von Route, Iterationen und Queries ab. Ein Index muss konservativ sein: false positives zulässig, false negatives nicht.

- **Static BVH** · Offline/Map Load; kompakte Nodes, SAH/Split/Leaf Size vergleichen, iterative Traversierung und Scratch
- **Dynamic AABB Tree / Jolt Broadphase** · Bewegliche Proxies, konservative swept bounds, updates statt rebuild
- **Local Triangle BVH** · Große statische Mesh-Kollision; cooked payload, SubShape-/Material-IDs
- **World Cell Index** · Grobe Sektoren für Map-Cook, nicht Ersatz für Narrowphase; Match-kritische Collision bleibt geladen
- **Uniform Grid / Sweep and Prune** · Alternativen nur anhand Workload evaluieren

Zuerst einen CandidateProvider für Legacy gegen vollständigen Scan testen, dann Jolt-Query-Backend vergleichen. Eine dauerhafte zweite allgemeine Broadphase nur, falls der gemessene Nutzen die doppelte Datenpflege rechtfertigt. Candidate Bounds müssen Radius/Height/Skin, Step/Snap, relative Collider Motion und geplanten Sweep einschließen; stabile IDs statt Pointer-Reihenfolge.

**Shape-Instance-Trennung:** Box/OBB, Sphere, Capsule, Convex Hull, Compound, Static Triangle Mesh, Heightfield und Sensor-/Query-Volumes sind vorgeschlagene Shape-Klassen. `ShapeHandle` verweist auf immutable, gemeinsam genutzte lokale Geometrie, `ColliderHandle` auf Instance mit Transform, Filter, Surface/Material und Body-Owner. `BodyHandle` besitzt world/index/generation. Logical Asset GUID aus AST bleibt von Runtime-ID getrennt. Shared Native Shapes und vorbereitete Query-Shapes amortisieren häufige Cast-/Overlap-Erstellung. Statische Dreiecksgeometrie nicht pauschal als dynamisches konkaves Body einsetzen.

```cpp
// Zielvertrag (illustrativ, nicht bestehende API)
struct ColliderInstance {
    ColliderHandle handle;
    ShapeHandle shape;
    PhysicsTransform localTransform;
    BodyHandle owner;
    PhysicsMaterialId material;
    CollisionFilterId filter;
    SurfaceTypeId surface;
    ColliderFlags flags;
};
struct PhysicsWorldRevision {
    uint64_t topologyRevision, staticGeometryRevision;
    uint64_t dynamicTransformRevision, materialRevision;
};
```

`RigidBodyWorld::Impl::synchronize` baut aktuell pro Tick `std::map` aller kanonischen Quellen auf. Vorhandener Adapter erstellt unveränderte Bodies nicht neu, verarbeitet aber weiter O(N) statische Daten. Dirty Revisions und explizite Change Lists vermeiden diesen Aufwand. Static Shape/Topology und kinematic transforms separat. Ein kinematischer Collider sollte bei kurzzeitigem Stillstand nicht unnötig seine Motion-Klasse und Handle-Generation wechseln (heutige Ableitung aus velocity prüfen). Mutation nur am sicheren Tick-Boundary; staged preflight; wenn ein nativer Update nach Teilmutation scheitert, Welt klar invalidieren statt denselben Tick nochmal auszuführen.

---

### 🔎 Narrowphase & gemeinsamer Physics Query Contract (PHY-01/03/04)

Der heutige `sweepCircleAgainstBox` arbeitet horizontal gegen Box-Flächen und runde Ecken; separate vertikale Bereiche, geneigte Rampenoberflächen und Decken-Checks bilden ein spezialisiertes System. Es ist keine allgemeine voll-3D-Capsule gegen beliebige Meshes. Schräge Decken, konvexe Formen und Kanten benötigen echte 3D-Queries. Jolt für Convex Shape Casting, Triangle Collision, Manifolds/Distance/Conservative Advancement verwenden; analytische Primitive-Fixtures als Referenz. SAT/GJK/EPA nicht als zweites vollständiges Framework nachbauen.

- **Raycast** · Endlicher Strahl; origin + displacement, eindeutige Entfernung und fraction
- **Sphere/Box/Capsule/Convex Cast** · Translation der tatsächlichen Shape, orientation/initial overlap und TOI-Vertrag
- **Overlap/Distance/Closest Point** · Current pose und Clearance, Spawn/Trigger/Recovery
- **Any/Closest/All/Manifold** · Spezifische Collector-Modi, Capacity/Overflow explizit, kein traversalabhängiges abgeschnittenes Ergebnis
- **Batch Queries** · Gemeinsamer Tick/Revision, prepared shapes, begrenztes Scratch, read-only parallele Ausführung später

`RigidBodyWorld::raycast` liefert `optional` und kann invalid/uninitialized/miss nicht unterscheiden. CastShape/OverlapShape liefern bereits `queried`, `error`, `world`, `tick`. Unified Result mit `Success/InvalidInput/WorldUnavailable/CapacityExceeded/RevisionMismatch` und optionalem Hit. Hit enthält echte Kontaktpunkte auf beiden Shapes, SubShape/Feature-ID, Collider/Body handle, normal, fraction/TOI, penetrationDepth, surfaceVelocity/materialId/surfaceId. Aktuelle KCC-Sweep-Kontaktpunkte können die aufgelöste Character-Position sein; nicht als exakte Geometrie-Kontaktpunkte für Foot IK/Audio ausgeben.

**Numerische Regeln:** Dimensionsbehaftete Toleranzen trennen: Character skin 0,003 m, Jolt slop 0,005 m default, Kontakt-/normal-/TOI-Vergleiche im KCC u.a. 0,0001 und 0,00001. In Sweep wird zusätzliche Safety Fraction `min(0.05, 0.003/travelLength)` genutzt, Endbereich `>=0.9999` als vollständige Bewegung. Nicht blind vereinheitlichen; pro Toleranz Zweck und Einheit dokumentieren und bei verschiedenen Skins/Displacements testen. Finite- und Range-Validierung aller Colliders, Query-Inputs, dt, IDs und Größen vor Nutzung. Der aktuelle `addStaticCollider` prüft Center/Extent-Finiteness nur im yaw!=0 Zweig; `setColliderKinematics` setzt Center/Velocity ohne vollständige Validierung. Die öffentlichen APIs benötigen gleiche validierte Regeln.

`CharacterContacts.cpp`/`CharacterSweeps.cpp` vergleichen Float-Schlüssel teilweise mit Epsilon in `stable_sort`; potentielle Verletzung strict weak ordering. Endliche Werte, transitive lexikografische Keys aus stable IDs, SubShape, Role, quantisierter TOI/Normalenrichtung verwenden. Geometrisches Near-Merge separat. `appendContact` dedupliziert heute Collider-ID + Role; bei einem komplexen Mesh können mehrere Features unterschiedliche relevante Normalen liefern. Manifold begrenzen, aber relevante Kontakte bewahren.

---

### 🎛️ Collision Filters & Surface Semantics (PHY-07)

`RigidBodyFilter` hat 8 Kategorien/Mask; native PairFilter erfordert beide masks. KCC `SurfaceKind` bindet Geometrie und Movement-Semantik an Floor, Wall, Ramp, Cover, WallRun, Slide, Ledge, Trigger. Diese Konzepte trennen:

- **Geometry Shape** · Box/Capsule/Convex/Mesh usw.
- **Simulation Layer/Response** · Block, Overlap, Ignore; symmetrische Body-Paare
- **Query Channel** · WorldStatic/Dynamic, Character, CharacterHitbox, KinematicSupport, Trigger, Camera, Visibility, Traversal, Projectile, Decoration, Editor usw.
- **SurfaceType** · Referenz auf Physics Material, Character Response, Audio/FX und Rendering
- **Traversal Flags** · Walkable policy, Mantle/Vault/WallRun, Slide Assist, CameraBlocking

Logical Channels nicht eins zu eins auf native Jolt-Layers abbilden. Query masks unabhängig von Simulationsfiltern. Filtern früh: broadphase → layer → entity/owner/self → subshape/material → narrowphase → hit acceptance. Nicht blockierende Zonen in World-Daten erhalten, auch wenn sie nicht physisch blockieren. Body-Matrix optional in Studio editierbar, serverautoritative Game-Policy bleibt Nemisis. Keine Änderung der Player-Collision-Regeln ohne Freigabe.

### 🏃 High-Speed Collision / CCD (PHY-01/04/05)

Eine diskrete Pose-Überprüfung kann bei hoher Geschwindigkeit dünne Hindernisse überspringen. Beispiel: 25 m/s ergibt 41,67 cm bei 60 Hz, 20,83 cm bei 120 Hz, 19,53 cm bei 128 Hz. Höhere Tickrate ist keine Alternative zu konservativer kontinuierlicher Collision. TOI: p(t)=p0+t·Δp, t∈[0,1], bis zum ersten zulässigen Kontakt bewegen, verbleibende Bewegung danach neu auflösen. Jolt Rigid Bodies verwenden LinearCast; rotierende lange Objekte und Sensor-CCD benötigen besondere Validierung. Rotation gegebenenfalls konservative Substeps mit deterministischer Auswahl.

`CharacterSweeps.cpp` beendet den Sweep bei fast null remaining, bevor relative Collider Motion ausgewertet wird. Stationärer Character gegen bewegte Wand/Plattform ist eine explizite Prüfklasse. Δp_rel=Δp_character−Δp_collider; auch bei Δp_character=0 relevant. Im Nemisis `GreyboxCollision.cpp` wird `deltaSeconds` nicht in `CharacterSweepQuery` gesetzt; Standard 0. Dadurch fehlen relative Motion und vollständiger Support-Vertrag. dt und beide Zeitposes zusammen einführen, kein doppeltes Advance.

---

### 🧍 Character Controller 2.0 · Motion & Response (PHY-04)

- **Movement Policy** · Input, Sprint/Jump/Dash/Slide/Wallrun; gewünschte Velocity und Stance
- **DesiredCharacterMotion** · feet origin, desired displacement, dt/tick, shape profile, traversal intent
- **Collision Controller** · Queries, sweep-and-slide, step, grounding, bounded depenetration, support
- **ResolvedMotion** · tatsächliche Position, applied/rejected/rest movement, contacts, support und flags
- **Movement State Update** · Game-Policy, Landing/Ability State; Presentation Camera und Animation nach bestätigt

`PhysicsSystem.cpp::stepCharacterMotor` enthält eigene Beschleunigungs-, Braking-, Gravity- und Grounding-Regeln. Nemisis `MovementSystem.cpp` und `FacilityMotor.cpp` simulieren separat und übernehmen Collision über `GreyboxCollision`. Nicht einfach das Tuning des Engine-Motors in das Spiel kopieren. Gemeinsame geometrische Mechanismen, austauschbare Movement-Policy. Kein Engine-Import von Nemisis-Enums. Feet Position als gemeinsamer Ursprung; Capsule Center = feet + up*height/2 bei upright shape, native COM/shape offset explizit; visuelle Root/Bone-/Camera-Offsets getrennt. Physics niemals von sichtbarer Kamera ableiten.

**State:** feet position, velocity, radius/height, detailed ground state/normal, support body/anchor/pointVelocity, stance, resolved flags, tick/revision. Movement Timers/Ability States in versioniertem MOV-Vertrag. Gemeinsame CharacterProfile-Assets für Engine/Spiel/Studio; individuelle Defaults erhalten. Resize, Step/Mantle und Collision Response immer über dieselben Query-Verträge.

**Multi-Plane:** Bestehendes Sweep sammelt gleichzeitige Kontakte, clippt Velocity/Displacement; Kreuzprodukt der ersten zwei Planes als Crease; ab drei Planes stop. Ziel: kleine bounded kinematische Constraint-Auflösung für alle aktiven Normalen, nicht allgemeiner RigidBody Solver. Einzelplane v'=v−n·min(dot(v,n),0) bei normiertem n, relative surface velocity bei moving contacts. Mehrere ungleiche Oberflächengeschwindigkeiten und nahezu parallele/entgegengesetzte Planes robust lösen. Kein künstlicher Momentumgewinn an statischen Ecken, keine willkürliche harte Bremsung, Restbewegung und nicht lösbare Fälle explizit. Game-Adapter nicht erneut dieselbe Korrektur anwenden.

**Depenetration:** Heute tiefster Side-Penetration-Kandidat je Iteration, default 6/max 16; bei engen Mehrfachkontakten Recovery-State statt unkontrollierten Teleports. Unterscheiden: kleine numerische Korrektur, bounded recovery, autorisierter teleport, invalid spawn/world revision. Telemetrie: tick, collider IDs, initial depth, correction magnitude, iterations, remaining penetration, recovery reason. Test: Spawn in Solid, moving platform crush, enge Ecke, hot reload/teleport, limit exhaustion. Kamera/Prediction müssen zwischen Physics-Korrektur und Netzwerk-Korrektur unterscheiden können.

---

### ⛰️ Grounding, Slopes, Stairs & Stance (PHY-05)

**Ground State:** Supported / NearGround / Steep / EdgeSupported / Airborne / MovingSupport / DynamicSupport. Bool `grounded` als abgeleiteter Kompatibilitätswert. Normale geometrisch auswerten, zusätzliche Walkable-/Traversal-Policy separat. cos 0,68 entspricht ca. 47,2°. Ground Snap via downward shape cast in begrenztem Bereich. Springende/aufsteigende Phase nicht snappen. `canSnapToSurface` erweitert bei Rampen Step/Snap abhängig vom gesamten Ramp-Rise +0,04 m; bei großen Rampen/Mehr-Ebenen gegen reale Sweeps prüfen. Keine verdeckten Positionssprünge durch Decken. Kantenstützung und Hysteresis verhindern Grounded-Flattern.

- **Step 1 · Up** · Capsule innerhalb zulässiger Step Height kollisionsfrei anheben
- **Step 2 · Forward** · Verbleibende Bewegung auf angehobener Höhe sweepen
- **Step 3 · Down** · Tragfähige Oberfläche finden; gültigen Landepunkt/clearance bestätigen
- **Compare** · Step-Kandidat nur mit tatsächlichem Fortschritt und stabiler Unterstützung übernehmen

Der Legacy-Step setzt nach Clearance die Füße auf Boxoberkante. Drei-Phasen-Step Solver und Native/CharacterVirtual-Vergleich mit 0,32-m-Curb, 0,42-m-Standardgrenze, 1-m-Barrier, Decken, kurzen Treppen, fallendem Charakter. Treppen dürfen physisch als Ramp Proxy geglättet sein, wenn Query-/Visual-Abweichungen explizit geprüft werden. Keine unsichtbaren gameplayrelevanten Sperren. Mesh internal edges: aktive Kanten/Jolt-Funktionen evaluieren, AST-Cooker erhält adjacency, welding, degenerates, scharfe Features, Backface Policy; keine glatte Fläche mit ungewollten Stopp-Normalen. Transitions Flat→Uphill→Flat, Downhill→Ramp→Ledge, Ramp→Stair; horizontales/tangentiales Momentum gemäß MOV-Policy, keine ungeprüften Boosts oder Energieverluste.

**Stance:** `stepCharacterMotor` setzt capsuleHeight bereits vor resolve und meldet das vorbereitete `crouchBlocked` nicht. Nemisis `canStandFromCrouch` sweeped Kopfbereich über vertikale Bewegung und `FacilityMotor` schützt normales Aufstehen, Sliding ist in dieser Bedingung ausgenommen. Generisches TryResizeCapsule bei festem Fußanker: neue Shape testen, bestätigte Höhe bzw. blocked reason, dann State/Camera/Animation aktualisieren. Low ceiling, Slide-Ende, Jump/Land, schräge Decke und seitliche Kante abdecken. Werte 1,20 vs 1,33 m bleiben Profile statt Fehlerbehauptung.

### 🔄 Moving & Rotating Supports (PHY-05)

Engine unterstützt `supportVelocity`, `supportDisplacement`, ground collider ID und Jump Inheritance. Jolt Adoption Doc fordert End-of-Tick-Center für abgeleitete kinematische Zielpose; relative KCC-Sweeps benötigen Start Pose + geplante Bewegung. Expliziter Vertrag:

```text
KinematicMotionSample: startPose(N), targetPose(N+1), dt,
                      linearVelocity, angularVelocity, worldRevision
CharacterSupport: Body/ColliderHandle, localContactAnchor,
                  previous/current transform, worldNormal,
                  pointVelocity, valid
```

Support Point Velocity = v_linear + ω × r. Positionstransfer über tatsächliches Transformdelta des lokalen Anchors, nicht nur center velocity. Carry/Support Lost/Jump Inheritance/blocked carry getrennt; Game entscheidet über Inheritance-Caps. Rotating platform, lift, moving door/wall, support stop/start, teleport, kinematic-vs-character crush prüfen. Kein doppeltes Advance durch Engine und Game; gleiche Tick-Semantik in Client Prediction und Server. Kritische Support Assets vor Match laden.

---

### 📦 Rigid Bodies, Solver & Constraints (PHY-06)

Aktuell optionaler Jolt-Solver mit Box/Sphere/Capsule, internen Ramp-Wedges, friction/restitution, damping, mass/inertia, sleeping und LinearCast. World besitzt consecutive ticks ab 1, Fehler bei skipped/duplicate. Solver Update(dt,1,...), Jolt TempAllocatorImplWithMallocFallback (8 MiB), default maxBodies=512/max=8192, ContactSlop 0,005 m. Capture disabled default; maximal 65536. Native State/handle wird nach teilweiser Update-Kapazitätsüberschreitung invalidiert. Kontakt-Capture-Grenzen und Sync-Teilfehler separat testen. `PHYSICS_ADOPTION.md` dokumentiert historisch Box-Stapel-Slop und Tests; keine neue Ausführung behaupten.

- **Shapes** · Shared Native Shapes, convex/compound, static mesh, heightfield, korrekte COM-/local transforms und positive scales
- **Load** · Bulk insert, stabile IDs, preflight capacities/duplicate IDs, Dirty Static Sync
- **Solver profiles** · Competitive, General Dynamic, High Precision, Cosmetic, Offline Preview; native unterstützte Felder prüfen
- **Substeps/iterations** · collision steps, velocity/position iterations, slop, CCD, damping/sleep; deterministische Versionierung
- **Metrics** · active/sleeping bodies, pairs, islands/largest island, constraints, solver time und temp allocations

Warm Starting, Sleeping und bestehende Jolt-Caches nutzen; Body-Handle nicht ständig neu erstellen. Body capacity ist keine Garantie für akzeptable Ticktime. Statische Map mit 16384 Shapes ist Stressziel nach Kapazitäts-/Repräsentationsänderungen, aktuell kein akzeptiertes maxBodies. Statische Shapes können bei geeigneter Cook-Strategie als Cluster/Compound verwaltet werden. Budget nach Workload und CPU.

**Constraints:** stabile JointHandle/Registry mit Body-IDs, local anchors/axes, Limits, motor targets/force caps, damping, break thresholds, Activation. Fixed/Hinge/Slider als erste real benutzte Slices (Türen, lineare Mechanismen/Aufzüge), danach Ball-and-Socket, Spring, 6DOF bedarfsabhängig. Jolt backend private; atomare Entfernung verbundener Bodies/Joints, Events und versionierte Snapshots. Ein Tür-Prefab besitzt Shape, Joint und SurfaceType über AST, nicht hardcoded JPH-Klasse im Game.

**Interaktionspolicy:** DevRangeRigidBodies verwendet stehende kinematische Capsule als einseitige Proxy, schiebt sechs Testkisten ohne Rückwirkung auf Competitive Motor. Die Fixtures sind kein fertiges World-Prop-System. MatchArena simuliert Characters gegen statische World; harte Character-vs-Character-Kollision nicht nachgewiesen. Optionen Disabled/Soft Separation/Team-specific/Hard bleiben Gameplay-Entscheidung. Für gleichzeitige Character Motion gemeinsame Start-of-Tick-Snapshot, desired moves, deterministische paarweise Auflösung und gemeinsame Veröffentlichung. Dekorative Props/Ragdolls standardmäßig nicht kompetitiv störend; kritische dynamische Blocker/Supports serverautoritativ mit kontrollierter Antwort. Keine unkontrollierten solver impulses im KCC.

---

### 🧊 Surface Type, Material- und Event-Technologie (PHY-07)

**Ein gemeinsamer AST-Vertrag:** `surfaceResponseFor(SurfaceKind)` besitzt speedScale, accelerationScale, frictionScale, traction, slide/wallrun flags; RigidBodyDesc separat friction/restitution/damping und materialId/surfaceId. Tags bestimmen heute keine Rigid-Body-Koeffizienten. SurfaceType referenziert Render Material, PhysicsMaterial, CharacterSurfaceResponse, Traversal Flags, Footstep/Impact Audio, Decal/VFX. RND ändert keine Physics-Werte implizit; Material Pair Combine (min/max/mean/native Jolt function) bewusst und versioniert. Eis, Beton, Schnee, Metall, Schlamm, Gummi als abstimmbare Presets, keine erfundenen physikalischen Koeffizienten. Walkable-Geometrie nach Normalen plus Policy, nicht nach SurfaceKind allein.

**Events:** `RigidBodyWorld::capture` sammelt pre-solve raw contact callbacks in preallocated buffer, coalesced deepest manifold per pair; enthält keinen gelösten Impuls. Event-Auszug besitzt owned identities; Exit kann stale handle tragen. Active kinematic sensors only, diskrete sample timing, MoveKinematic Ziel erst folgendes sample; vollständiger Pass-through nicht garantiert. Bei Overflow wird World invalidiert, kein partielles erfolgreiches Packet. Greybox lässt nonblocking primitives bislang weg.

- **Enter/Stay/Exit** · Persistent occupancy mit stable pair/subshape IDs und tick
- **PassThrough** · Swept query für relevante Bewegung auch wenn Start/End außerhalb
- **ContactStarted/Ended** · Geometrisches vs bestätigtes Simulationsereignis unterscheiden
- **BodyActivated/Slept** · Zustandswechsel; keine doppelten Events
- **ConstraintBroken/SurfaceChanged** · Typisierte Ereignisse; stabile Owned IDs

Gameplay-relevante Event-Budgets getrennt von kosmetischen Buffern. Sensor-/Trigger-Queries dürfen bei Überlast nicht still false negatives liefern. Teste sleeping occupancy, removal/recreate, reset, filters, thin trigger crossing, moving trigger gegen stationäre Capsule und overflow. Audio-/FX-Intensität erst aus bestätigtem physics response/geeignetem event ableiten; pre-solve depth ist kein solved impulse.

---

### ⚡ Physics Performance, Jobs & Memory (PHY-08)

`RigidBodyWorld` nutzt `JPH::JobSystemSingleThreaded`. `capture` schreibt `rawCount`, `rawContacts`, `captureOverflow` ohne Multiworker-Semantik (Kommentar single-thread only). Nicht einfach `JobSystemThreadPool` einsetzen. Bounded thread-local buffers oder sichere atomare Slots; keine Game Calls/Strings/Body-Locks/Allokationen in Jolt locked callbacks; canonical merge nach Update. Race tests/overflow/Shutdown bei Jobs, same-build Parität mit 1/2/4 Workers, zentrale Job-System-Integration im CORE-Fachplan. Bis dahin bounded experimenteller Pool und bestehender Single-Thread-Fallback. Mutationen nur am Tick Barrier. Mehrere Read-only Queries auf derselben immutable Revision parallelisieren, kein concurrent World Write.

- **Hot Data** · Numeric stable collider ID/handles, bounds, transform, flags, material
- **Cold Data** · Strings, asset name, source, debug metadata
- **Scratch** · Preallocated per worker, kleine Manifolds ohne Heap, begrenzte Collector-Kapazitäten
- **Batching** · Shared prepared shapes, Query Batches, Batch Body Insert
- **Optimization** · AoS/SoA, SIMD, Cache Layout und Dirty Revisions nur anhand Profiling wählen

Nicht für jede Engine-Komponente einen eigenen großen Pool starten (RND/AST/Animation/Physics/Audio), Core CPU-Headroom und deterministische scheduling barriers gemeinsam definieren. VMA/GPU-Tasks bleiben RND; Physics CPU-only. Wiederholte Resolve/Probe-Arbeit erst nach Charakterisierung konsolidieren; keine versteckte Veränderung von Kontaktzustand/Traversal. Job- und Solver-Einstellungen nicht anhand momentaner Render-FPS verändern.

### ⏱️ Fixed Tick und Simulationsgrenzen (PHY-08/09)

Matchserver `FacilityMatch.cpp` verwendet 60 Hz, `MatchArena::simulate` nutzt Facility Motor. 60 Hz = 16,67 ms; 90 = 11,11 ms; 120 = 8,33 ms; 128 = 7,8125 ms; 240 = 4,17 ms. 165 Render-FPS = 6,06 ms, unabhängig vom Physics-/Server-Tick. 120/128 Hz sind Benchmark-Kandidaten, kein beschlossener Wechsel. Physics Substep ≠ Server Tick ≠ Collision/Solver Iteration ≠ Render Frame ≠ Network Snapshot. Substeps für ausgewählte dynamische Workloads, deterministisch reproduzierbare Auswahl; Catchup begrenzen; kein Double Step nach teilweise fehlgeschlagenem Solver Update.

- **Begin Tick** · Validated inputs/commands; Kinematic start/target poses
- **Read World** · Shared immutable start-of-tick collision revision
- **Character** · Desired motion, collision response, confirmed stance/support
- **Rigid Bodies** · Autoritative solver phase mit definiertem interaction contract
- **Commit** · Confirmed states, triggers und gameplay queries
- **History/Publish** · Rewind state, snapshots, presentation/debug events

Exakte Reihenfolge der wechselseitigen Interaktion wird je Authority-Policy definiert. Kein unklarer Zustand zwischen Start und End, kein GPU-abhängiger Tick.

### 🧬 Determinismus & historische Query-Grundlage (PHY-09)

`hashCharacterMotorState` und `hashCharacterContacts` quantisieren Werte ×10000 (bei m ca. 0,1 mm). Gleichheit ist Diagnose für kanonische Zustände, keine bitgenaue vollständige Simulationsgleichheit. Drei Stufen: same-build repeats, cross-platform compatible numerics/ordering, network prediction stability. Compiler/FP/FMA/SIMD, NaN/Inf, operation order, IDs, Config und collision revision festlegen. Installierte Jolt ABI/Settings auch prüfen. Hash plus numerische Deltas, Events, support and contact order auswerten; keine blind erzwungene Hash-Gleichheit nach bewusstem Bugfix.

Für Local Character Prediction: position, velocity, capsule dims, Ground/Support ID/anchor/point velocity, stance, motor timers und tick/revision. Remote Presentation aus Snapshots. Kritische Kinematic/Dynamic Colliders mit read-only historischer Query-Repräsentation; keine Mutation der laufenden World für jede historische Abfrage. Dekorative Props lokal/interpoliert, keine vollständige Rigid-Body-Rollback-Pflicht. Native Jolt save/restore erst nach eindeutigen topology/constraint/external state contracts evaluieren; nicht raw native IDs/Pointer serialisieren. Netzwerk-/Zeit-/Fairness-Policy folgt NET-Analyse.

**Aktuelle Consumer:** MatchRules.hpp `maxMatchPlayers=12`, `maxRewindTicks=12`; bei 60 Hz 200 ms. `MatchArena::record` speichert feet, yaw, heightScale, spawnTick, alive. `advanceMatch` simuliert Characters, record, dann autoritative virtuelle Abfragen. FacilityMatchClient nutzt denselben Arena simulate Pfad für Prediction/Reconciliation. Static `traceDevRangeShot` arbeitet AABB-basiert, während KCC Rampen geneigt und Yaw-Boxes orientiert verarbeitet. Gemeinsame kanonische Query Geometry pro explizitem Channel erforderlich; nur absichtlich definierte Proxies dürfen abweichen. Historische dynamische Occlusion künftig aus read-only snapshots, keine vollständige Wiederverwendung des aktuellen World-Zustands für vergangene Situationen. Ein virtuelles Hitbox-Asset besitzt separate Shape/Bone/Revision-IDs, nicht identisch mit movement capsule oder visueller LOD. Visuelle Pose und autoritative Physics Pose bewusst getrennt, Pose-/Stance- und Skeleton-Kompatibilität aus AST/Animation. Keine Änderung der Match-Regeln, Rewind-Fenster oder Schadenspolicy in diesem Physics-Slice.

---

### 🗺️ World & Collision Asset Cooking (PHY-10 × AST)

`AuthoredCollision.cpp::buildAuthoredMeshBoxColliders` prüft stable IDs, 1..256 Box-Proxies, positive Scale 0,001..100, Extents/World bounds, orthogonale rotations oder yaw-only; nicht beliebiges pitch/roll. `AuthoredWorld.cpp` behandelt MeshInstances in diesem Game-Pfad dekorativ, keine impliziten unsichtbaren Colliders. WorldBox-Cover und genau ein Spawn im authored playtest; 4096 Objektlimit. Spawn wird gegen Blocking Boxes und tatsächliche Controller-Auflösung geprüft. Existierende Engine-Box-Proxy-Contracts und #128-Kandidaten-Task nicht als bereits integriertes allgemeines Game-Mesh-Collision-System interpretieren.

- **Source/Authoring** · Explizite proxy roles oder source geometry; stable shape/subshape IDs
- **AST-05 Cooker** · validate topology/scale/bounds, Cook-Profile, SurfaceType, native payload input; keine Doppel-Cooker
- **Physics Adapter** · Shared Shape Registry, backend-specific mesh/convex/heightfield/BVH/COM/inertia preparation
- **Map Load** · Batch insert, immutable canonical collision revision, validate spawn/critical assets
- **Server package** · Collision/Gameplay/Triggers/Supports ohne GPU-Ressourcen; gleiche Revision im Client

Separate RenderGeometry-, MovementShape- und GameplayQuery-IDs (beabsichtigte Abweichungen dokumentieren). Static triangle mesh/heightfield, convex, compound, primitive/proxy, query-only und no collision. Geometry Budgets: unique shape count, instances, triangles, hull vertices, compound children, BVH bytes, cooked bytes und Query Cost. RND LOD/Texture Eviction darf autoritative Collision niemals ändern. AST-06 Packages und AST-05 Collision-/Surface-Cook sind kanonische Producer-Aufgaben, PHY implementiert Consumer-/Backend-Verträge. Prefabs/Cells/HLOD nicht erneut entwickeln. Recast/Detour/Navmesh nach World/AI-Bedarf, kein zwingender aktueller PHY-Scope.

### 🧨 Erweiterte Simulation · späterer Bedarf

Vorgefertigte Fracture Assets (intact render/collision, fracture pieces, piece shapes, breakable joints) statt beliebiger runtime mesh operations; serverkontrollierte kritische Zerstörung, kosmetische Trümmer getrennt. Ragdoll: skeleton-to-body mapping, Gelenkgrenzen, Mass Distribution, Animation-to-Physics Handover, sleeping/deactivation; nicht automatisch Movement-Blocker. Cloth/Softbody/Fluid/Vehicle/Rope/Buoyancy nur bei konkretem Spielbedarf, zunächst Animation/Secondary Motion und RND Water/Weather approximation. Diese Ideen sind noch keine freigegebenen Implementierungspakete.

---

### 🛠️ Studio & Nemisis-Integration

Studio bestehende World/Character/Content/Diagnostics-Views erweitern statt zusätzliche Shell-Workspaces anzulegen. Collider/Compound/Convex/Triangle Editor, Auto-Collider mit Vorschau, Surface Material/Traversal Flags, Collision Matrix, Trigger und Joint-Inspector, CharacterProfile (radius/height/step/snap/slope/padding/CCD/support/limits) und echte Physics Preview. DebugDraw generisch: Bounds, real contact points/normals, swept volumes, BVH candidates, penetration, support anchors, tick/revision, query/solver time. Renderer konsumiert Debugdaten, Physics ruft nicht Vulkan auf. Save/Open/Undo/Redo plus Engine/Game/Server roundtrip. Native HiDPI/Owner-Abnahme und separate Headless Tests.

Nemisis: `GameApp::onFixedTick`, `FacilityMotor`, `GreyboxCollision`, `MatchRules`, `DevRangeRigidBodies`, `AuthoredWorld`. Game-App aktualisiert Transform/Camera aus bestätigter Movement-Position; optionaler Prop-Fixture tick danach. Gemeinsamer Motion/Collision/Support-Vertrag, keine neue Kamera-/Movement-Policy in Jolt. `DevRangeRigidBodies` feste Player-Proxy-Höhe als Stance-Prüfstelle. Bots/Range/Match gemeinsame World Query nutzen. Neue Collision assets/Proxies nicht durch ungeprüften Consumer-Pin ersetzen. Bestehender Nysa-Roundtrip, Match-Gate, Movement-Lab und #128-Tasks bleiben erhalten.

### 📊 Performance-Zielbild (keine Messwerte)

- **Client Local Character P99/Tick** · ≤ 0,20 ms (Vorschlag)
- **Server 12 Characters P99/Tick** · ≤ 1,50 ms (Vorschlag)
- **Zusätzliche World Queries P99/Tick** · ≤ 0,50 ms (Vorschlag)
- **Begrenzte Rigid-Body-Simulation P99/Tick** · ≤ 1,00 ms (Vorschlag)
- **60 Hz Tickbudget** · 16,67 ms
- **120 Hz Tickbudget** · 8,33 ms
- **128 Hz Tickbudget** · 7,81 ms

Metriken: Query count/candidates/narrowphase/iterations, manifold size, correction/remaining penetration, active bodies/islands/pairs/CCD, contact overflow, allocator peak/allocations, prediction divergence und P50/P95/P99 tick/phase times. Vorgeschlagene Workloads 512/4096/16384 Collider, 1/12/32 Characters, 16/128/512 active props, 32/256/2048 Queries, 60/120/128 Hz (teilweise oberhalb heutiger Kapazität; stufenweise erst mit passenden Profilen). CPU-/Hardwareklasse und Szenen exakt definieren. 165 FPS nicht als Physik-Nachweis; gemeinsame RND/AST/PHY-Gates. Keine Schätzung eines Gesamtfortschritts. Tests und Budgetdefinition in `05-QA-und-Tests.md`.

- **PHY-00 · neuer Benchmark-Nachweis (offen)** · 0 %
- **PHY-03/04 · gemeinsame Query-/Backend-Abnahme (offen)** · 0 %
- **PHY-11 · Production Acceptance (offen)** · 0 %

Momentaufnahme der neu angeforderten Nachweise; 0 bedeutet nicht, dass die bestehende Implementierung bei null beginnt. Die bestehenden historischen Merge-/Testnachweise werden nicht herabgestuft.

- **Quick Wins** · dt-/Support-Adapter, Toleranzen, Contact Keys, Stand-up-Clearance
- **Big Bets** · Gemeinsame Queries, Broadphase, allgemeine Capsule/Narrowphase, Collision Assets
- **Fill-ins** · Debug Draw, Material-/Filter-Profile, Mechanismen nach realem Bedarf
- **Avoid** · Ungeprüfter KCC-Rewrite, zweiter Rigid Solver, beliebige Threadpool-Aktivierung oder reine Render-LOD-Kollision

### 🚦 Native Einstiegsaufgaben

↳ [ENG · P1 · KCC/Jolt/Sandbox-Regression prüfen](../tasks/BASE.md#eng-bfb8e6c0)
Vorhandenes KCC/Jolt/Sandbox-Regression-Gate, kein zweiter Task.

↳ [ENG · P0 · PHY-00 · Query- und Tick-Kosten im echten KCC/6v6 messen](../tasks/PHY.md#eng-16e1c113)
Counter für Full Scans, Broadphase Candidates, Narrowphase Tests, Resolve-/Sweep-/Probe-Aufrufe, Iterationen, Contact-/Scratch-Allokationen und Tick-Phasen hinzufügen. Gleiche feste Routen mit 1/12/32 Charakteren und 512/4096/16384 synthetischen Shapes vergleichen; zunächst nur Kapazitäten testen, die der aktuelle Adapter zulässt. CPU/Compiler, Build, Pin, Collision-Hash, Warmup und Verteilung protokollieren.
Abnahme: Vorhandene Replay-/Contract-Suite am exakten Pin ausführen und Ergebnisse referenzieren; Gemeinsame RND-/AST-Benchmark-Szenen verlinken; keine neue Hardware-Freigabe behaupten.

↳ [ENG · P0 · PHY-01 · PHY-P01a · Contact Keys, Manifold-Dedup und Sortierung härten](../tasks/PHY.md#eng-830fc422)
Endliche Eingaben prüfen, feste lexikografische Keys aus stabiler ID, SubShape, Role, quantisierter TOI/Normalenrichtung verwenden. Geometrisches Near-Merge separat nach Sortierung. Bestehende Multi-Plane-Ecken als Contract erhalten, zusätzliche Feature-ID für Mesh-Kontakte vorbereiten; alte Hash-Serialisierung nur bewusst versionieren.
Abnahme: Fast gleiche TOIs und Normalen mit Permutationen prüfen; Keine Sortierabhängigkeit von Pointer oder ungeordneten Container-Iterationen.

↳ [NEM · P0 · PHY-01 · PHY-P02a · dt und Support-Informationen durch Facility/Greybox reichen](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/PHY.md#nem-5cb2cd1d)
Expliziten Tick/dt sowie Support-ID, Kontaktpunkt, Normalen und Oberflächengeschwindigkeit durch Query-/Result-Adapter führen. Start-/End-Pose-Semantik mit PHY-05 abstimmen. Statische Legacy-Pfade und Game-Policy erhalten. Kein doppeltes Advance; bei vorhergesagten und autoritativen States gleiche Semantik.
Abnahme: Engine und Nemisis mit festem dt an beweglicher Wand vergleichen; Gemeinsames FacilityMotor-Replay und MatchArena-Consumer am exakten Pin.

↳ [ENG · P0 · PHY-03 · PHY-P03 · Kanonische statische Query-Geometrie für Movement und virtuelle Trefferprüfungen](../tasks/PHY.md#eng-52135e30)
Kanonische Collision-Shape-Quelle mit expliziten Query-Klassen. Geometrische Parität für gleiche Klassen nachweisen, geneigte Rampen/Wedges und orientierte Collider korrekt repräsentieren. Nur absichtlich autorisierte Movement-Proxy-Abweichungen in Map-Metadata erlauben. Erst Vergleichsmodus, dann Consumer-Wechsel; virtuelle Treffer-/Spielregeln im Game.
Abnahme: Rampen: Treffer-/Miss-Referenz gegen tatsächliche geneigte Form; Alte statische Match-/Range-Contract-Tests und neue analytische Fixtures.

↳ [ENG · P0 · PHY-04 · PHY-P05 · Legacy vs. Hybrid vs. CharacterVirtual per Replay vergleichen](../tasks/PHY.md#eng-d74e4a04)
Bestehende Suite erweitern: A Legacy mit Index, B eigener Motor/Response mit Jolt Shape Queries, C CharacterVirtual Adapter. Identische Eingaben, Shapes, dt, tolerances und Support States. Auf Stufen, glancing contacts, corners, steep slopes, mesh seams, crouch, fast moves, platforms und Traversal-Replay vergleichen. Entscheidung nach Korrektheit/Movement/Performance; kein ungeprüfter Wechsel.
Abnahme: Historischen 35-mm-Vergleich und 32-cm-Curb-Mismatch erneut charakterisieren; ADR + Owner-Movement-Akzeptanz vor Backend-Aktivierung; ohne Jolt weiter buildbar.

↳ [ENG · P0 · PHY-11 · Physics Production Acceptance und Server-/Movement-/SDK-Gates abnehmen](../tasks/PHY.md#eng-4082939a)
Vollständige versionierte Matrix: Geometry/Movement Course, Kinematic Lab, RigidBody Arena, Dense Facility, 12-player Match. Client P99 local char ≤0,20 ms; Server zwölf Characters ≤1,50 ms; extra queries ≤0,50 ms; bounded RigidBody ≤1,00 ms als vorgeschlagene, noch zu kalibrierende Budgets. 60/120/128 Hz, overload, capacities, memory, race, repeatability, visual/Owner und consumer pins separat. Kein Freigabeautomatismus.
Abnahme: Exakte Engine/Game/SDK/Collision Revision, Hardware/Compiler, Workload und Profiler erfassen; Studio/Nemisis visual/Owner Acceptance und RND/AST-Integrationsgate referenzieren.

---

<a name="kapitel-31"></a>

## 🗂️ Arbeitsstand & Review

- **Backlog** · glTF Scene Nodes
- **Backlog** · B3–B6
- **Backlog** · KCC/Renderer Issue #6
- **Doing** · Kein verifizierter offener Engine-PR
- **Review** · Nysa LOD/Culling/Material-Qualität
- **Review** · aktueller Consumer-Pin
- **Done** · #99 KCC
- **Done** · #104 LOD
- **Done** · #105 PBR
- **Done** · #107 Culling
- **Done** · #118/#123 glTF
- **Done** · #124 Replay

*Momentaufnahme. Die nativen Task-Karten in den Fachbereichen sind das operative Statusregister.*

### ✅ Board pflegen

- [ ] Offene Abnahmen mit aktuellen Pins abgleichen
- [ ] Nächste begrenzte Aufgabe priorisieren
- [ ] Devlog und Status nach Review aktualisieren

---

<a name="kapitel-32"></a>

## 📌 Projektkontext & Navigation

**C++23 · Vulkan-first · SDL3 · feste Simulationsticks · serverautoritativ.**
Modulare, spielunabhängige Engine; kein Gameplay-Policy-Code im Engine-Kern. Öffentliche API in `engine/include/novacore/`, Implementierung `engine/src/`.

**Main:** `b1d63971`. Offenes GitHub-Issue [#6](https://github.com/YoungJibbit95/Novacore-Engine/issues/6): Sandbox-Physik, KCC und Renderer-Produktivität. Keine offenen PRs im abgerufenen Stand. Studio-Pakete werden im eigenen Studio-Board geführt.

**Navigation:** Canvas → Roadmap, Bugs, Owner-Ideen, QA/Benchmarks und Devlog. Die zwei ursprünglichen Renderer-Ideen bleiben freigabepflichtig, auch wenn Teilpakete bereits gemergt sind.

- 🎨 Renderer
- ⚙️ Runtime / ECS
- 🧱 Physics / KCC
- 📦 Assets / Import
- 🌐 Netcode / Server
- 🧪 QA / Benchmarks

---

<a name="kapitel-33"></a>

## 🏃 Fachanalyse 04 · Advanced Movement & Input Technology

**Ziel:** Ein wiederverwendbares, hochresponsives Movement Framework in NovaCore; Nemisis bleibt Eigentümer der konkreten Movement-Identität. Der vierte Fachbereich knüpft an RND, AST und PHY an, ohne einen zweiten KCC, Solver, Asset-Manager oder Job-Scheduler zu schaffen.

**Geplant**  **Quellcode-Audit**  **Hardware- und Spielgefühl-Abnahme offen**

- **Engine / Nemisis** · b1d6397 / 2abcee7
- **Simulation heute** · 60 Hz | Baseline
- **Renderer-Ziel** · 165 FPS | 6,06 ms pro Frame
- **Movement-Fachphasen** · 12 | MOV-00 bis MOV-11

> **🎯 Die richtige Priorität**
>
> Nicht weitere Abilities in einen großen Motor packen. Erst Input-Timing, State-Verträge, Velocity-Limits, konsistente Collision Response und gemeinsame Profile absichern; danach Ground/Air, Traversal und hochwertige Präsentation modular ausbauen.

Die vorhandenen RND-/AST-/PHY-Fachpläne bleiben verbindlich. Der Audit wurde anhand veröffentlichter Quellcode-Revisionen erstellt, nicht anhand eines neuen Builds oder physischer Eingabegeräte. Alle MOV-Entwicklungsaufgaben sind offen; bestehende historische Merge-Nachweise bleiben unberührt.

### 🧭 Bestand und klare Systemgrenze

| Modul | Ist-Zustand | Eigentümer / Ziel |
| --- | --- | --- |
| `platform/Window.cpp` | SDL3 Pump, relative Mausbewegung, Keycode-Mapping, Gamepad Events | Engine: Device Lifecycle + monotone Events |
| `platform/InputAction.cpp`, `InputAction.hpp` | Frame Snapshot, Maps/Sets, bool edges | Engine: Action Assets, Modifier, Contexts, Event Queue |
| `core/Application.cpp`, `FixedStep.cpp` | Fixed steps vor onFrame; maxFrameSeconds 0,25 | Engine: Pre-Simulation Pump, Tick Clock, Catch-up |
| `physics/PhysicsSystem.cpp` | eigener generischer CharacterMotor, Support/Replay | PHY: Geometrie, Kontakt, Stance; MOV: Motor-Policy |
| `game/src/movement/MovementSystem.cpp` | ~724 physische Zeilen, sechs Movement Modes | Game: eigene Abilities; generische Teile in Engine |
| `FacilityMotor.cpp` | Desired Motion → Physics → nachträgliche Zustände | gemeinsamer Resolved Motion Vertrag |
| `GameplayInputBuffer.cpp` | pending Mouse Displacement + bool OR edges | kompatibler Timeline-Consumer |
| `PlayerCameraRig.cpp` | FOV, Roll, Bob, Sway, konservative Camera-Interpolation | Presentation, keine Simulationsauthority |
| `FacilityMatchClient.cpp` | tatsächlicher Restore/Replay | NET / MOV: vollständige Zustände und Profile |

- **Input** · SDL events, timestamps, devices, action context, event sequence
- **Command** · held state + eindeutige Action Intents + Look für Fixed Tick
- **Movement** · policy, desired velocity, caps, stance und traversal intent
- **Physics** · gemeinsamer PHY Sweep, Ground State, Support und Resolved Collision
- **Finalize** · bestätigter State, Timer, Events, Revision und Replay
- **Presentation** · aktuelle lokale Aim View + getrennte visuelle Offsets

**Engine:** generische Input Queue, Action Mapping, Acceleration, Friction, Momentum, Stance-/Traversal-Framework, Movement Profile, Replay und Telemetry. **Nemisis:** konkrete Ground/Air-/Ability-Profile, HoloStep, Gravity Boots, Aktivierungsregeln, Balance und Movement-Cues. **Studio:** dieselben typisierten Runtime- und Authoring-Daten inspizieren und editieren. **PHY:** einzige Quelle für Kollision, Clearance, Support und bestätigte Velocity; **AST:** versionierte Profile, Surface Assets, Registry und Reimport; **RND:** tatsächliche Kamera-/Frame-Extraktion und Present; **NET:** Commands, Reconciliation und Netzwerkzeit.

---

### 🏗️ MOV-02 · Modulare Engine-Architektur (Ziel, keine vorhandenen Dateien)

```text
engine/src/movement/
  core/{CharacterMotor,MovementState,MovementProfile,MovementTransitions,MovementIntent}.cpp
  locomotion/{GroundMovement,AirMovement,GroundFriction,Momentum,Acceleration}.cpp
  stance/{StanceController,StanceTransitions}.cpp
  traversal/{TraversalCandidate,TraversalPlanner,TraversalMotion,TraversalValidation}.cpp
  abilities/{MovementAbility,AbilityScheduler,JumpAbility,SlideAbility,DashAbility,WallRunAbility,MantleAbility}.cpp
  prediction/{MovementSnapshot,MovementReplay,MovementStateHash}.cpp
  diagnostics/{MovementTelemetry,MovementTrace,TransitionDiagnostics}.cpp
engine/src/platform/input/
  {InputEventQueue,InputDeviceRegistry,InputActionMap,InputContext,InputModifiers,InputTriggers,InputCommandTimeline}.cpp
Nemisis/game/src/movement/abilities/
  {HoloStepAbility,GravityBootsAbility,NemisisMovementPolicy}.cpp
```

Die Dateinamen sind Kandidaten, keine Anweisung, leere Module auf Vorrat anzulegen. Öffentliche Includes zunächst kompatibel halten. `MovementSystem.cpp` mechanisch anhand `approachHorizontalVelocity`, `accelerateAlongDirection`, `applyGroundFriction`, `applyAirControl`, `tryBeginBufferedSlide`, `accelerateWallRun`, `throwHoloStep/advanceHoloStep`, `applyMantleCandidate` schneiden. Erst danach semantische Korrekturen und Profiltuning. Engine-Sandbox und Game über Adapter migrieren, keine zwei vollständigen Motoren als Dauerlösung. Bereits belegte Motor-Tickbudget-/Replay-Module (#121/#124) nicht rückwirkend als offen deklarieren.

**Orthogonale State-Dimensionen:** Support (Grounded/Airborne/Steep/Moving Support), Locomotion (Idle/Walk/Sprint/Tactical), Stance (Standing/Crouching/Crouched), Traversal (None/Slide/Wallrun/Mantle/Vault), Ability (Dash/HoloStep/Cooldowns). Legacy `MovementMode` bleibt vorübergehend abgeleitete Ansicht. Erlaubte Kombinationen werden ausdrücklich definiert. Ein Ground Dash und Air Dash können dieselbe aktive Ability besitzen, ohne das Grounding umzudeuten.

```cpp
// Zielvertrag, kein vorhandener Header.
struct MovementIntent {
    ActionId action;
    uint64_t eventSequence, createdTick, expiresTick;
    bool consumed;
};
struct MovementTransition {
    MovementStateId from, to;
    MovementEventId reason;
    uint32_t priority;
    uint64_t tick;
    bool consumesInput, consumesAbilityCharge;
};
```

Transition Requests werden gesammelt, validiert und anhand stabiler Prioritäten aufgelöst. Space darf kontextabhängig Jump/Wall Jump/Mantle/HoloStep bedeuten, aber nicht unbemerkt drei unabhängige physische Presses. Die genaue Priorität ist Game-Policy. Bei einem abgelehnten Intent wird der Grund protokolliert; Charge und Cooldown werden nur nach definierter Commit-Regel verändert. Snapshot enthält die replay-relevanten Intent-/Consume-Zustände.

**Tick-Phasen:** consume command → acquire start support → timers und intents → validate stance → calculate desired velocity → apply limits → continuous collision → finalize support/confirmed motion → resolve landing/traversal → publish events → record state. Für einen Landing Jump innerhalb desselben Ticks ggf. begrenzte Restzeit-/Transition-Schleife; keine willkürliche Integration zusätzlicher Zeit. Physics-Step- und Platform-Timing aus PHY-05/08 beibehalten.

↳ [ENG · P0 · MOV-02 · Generisches Movement Framework auf PHY Desired Motion / Resolved Collision aufbauen](../tasks/MOV.md#eng-d1d900a6)
Kompatible Engine-API für MovementIntent, MovementProfile, MotorState, desired motion und bestätigte Bewegung. Reusable operation math und Extension Points für Spiel-Policy; Physics bleibt Geometrie/Support/clearance. Kein zweiter KCC. Bestehende Engine Sandbox- und Installed-SDK-Consumer als Adapter erhalten.

↳ [ENG · P0 · MOV-02 · Deterministischen Movement Intent-/Transition-Resolver entwickeln](../tasks/MOV.md#eng-3abe4eb1)
Eindeutige Intent Tickets mit sequence, createdTick, expiresTick, consumed; priorisierte Transition Requests mit reason/priority/charge semantics. Engine kennt generische Operationen; Game legt exklusive oder ausdrücklich kombinierbare Aktionen fest. Snapshot und Replays speichern konsumierte IDs. Input-Epoch berücksichtigt Reset.

↳ [NEM · P0 · MOV-02 · MOV-P08a · MovementSystem mechanisch in Locomotion-/Ability-Module teilen](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/MOV.md#nem-16558050)
Erst rein mechanisch extrahieren: Ground/Air math, velocity/friction, slide, wallrun, HoloStep, mantle, timer helpers. API und Verhalten erhalten; Game-spezifische HoloStep-/Gravity-Boots-Policy in Nemisis. Keine gleichzeitigen Balance-Fixes; nach jedem Slice Replays und Consumer-Build.

↳ [ENG · P0 · PHY-04 · Desired Motion / Resolved Collision als generischen Character-Vertrag schneiden](../tasks/PHY.md#eng-e8930e09)
Bestehende native Aufgabe bleibt kanonisch; siehe ergänzten MOV-Integrationsvertrag im Task.

---

### ⚡ MOV-03 · Ground und Air Acceleration

**Ground:** Der heutige Game-Motor bewegt horizontal `v` um höchstens `a*dt` zum Zielvektor. Bei alignment < 0,35 (~69,5°) wählt er Turn Acceleration. Ground Deceleration (38) wird per `max(acceleration, deceleration)` gewählt und ist beim Default 46/68 damit nicht eigenständig wirksam. Trenne Longitudinal, Braking und Lateral Acceleration sowie passive Reibung; Default-Parität zuerst, kontinuierliche Winkelprofile danach A/B prüfen. Beispiel 7,4/46≈0,161 s bis Sprinttempo im kontinuierlichen Modell, diskret ~10 Ticks bei 60 Hz. Kein gemessener Benchmark.

**Ground Friction:** `s_next=max(0,s−max(s,stopSpeed)*μ*dt)`; derzeit μ=9,5 s⁻¹, stopSpeed=1,25 m/s. Keine Eingabe → kontrolliertes Ausrollen bis Stillstand. Ziel: Tuning für Low-Traction/Eis/Beton und Support-relative Velocity; gemeinsamer Surface-Type aus AST/PHY statt Rigid-Body-Friktion direkt als Character-Control zu interpretieren.

**Air:** `speedAlongWish=dot(v,dir)`; nur positive Differenz zum Wish Speed beschleunigen. Air Max Speed 8,2 m/s ist Wish-Speed-Limit, kein Gesamtbetrag-Cap. `applyAirControl` dreht bei positiver Ausrichtung Velocity unter Erhalt des Betrags; bei Gegenrichtung weitere Counter Acceleration. Beide Schritte können sich addieren. Profile Controlled/Arena/Momentum anhand exakt derselben Inputs bei verschiedenen Winkeln und Geschwindigkeiten vergleichen. Air Drag derzeit 0,08; air accel 17, counter 26 C++/25 JSON, control 0,42.

- **Target Speed** · normales Walk/Sprint-Ziel
- **Acceleration Cap** · Grenze der aktiv hinzugefügten Beschleunigung
- **Momentum Soft Cap** · kontrollierter Abbau des Überschusses
- **Ability Cap** · konkrete Slide-/Dash-/Wallrun-Policy
- **Hard Safety Cap** · vor Displacement und nach gültigen Impulsen prüfen

Velocity logisch nach Locomotion, retained momentum, ability impulse, support velocity und externem gameplay impulse unterscheiden; nicht zwingend fünf physische Vektoren speichern. Explizite externe/kinematische Bewegung darf nicht versehentlich als unzulässiger Motorimpuls gekappt werden. **PHY-04** liefert Normal-/Manifold-basierte Response, Game konsumiert sie anstelle zusätzlicher axis-zeroing. Gleiches gilt für Stance, Ground Snap und Step-Up: MOV bestimmt Intent, PHY validiert.

**Jump:** kontinuierlich h=v²/(2g), t_apex=v/g, t_flight=2v/g bei gleicher Start-/Landehöhe. 7,35 m/s und |g|=22 ergeben h≈1,23 m, apex≈334 ms, flight≈668 ms; semi-implizites Euler bei 60 Hz weicht davon ab. Profile aus gewünschter Höhe/Zeit berechnen und anschließend diskret validieren. Optional variable Jump Height, Jump Cut, getrennte Falling Gravity/Apex erst nach Baseline evaluieren. Terminal Fall Speed und Support Point Velocity mit PHY abstimmen. Landing-Impact nicht mit kosmetischem Landing Kick vermischen.

↳ [ENG · P1 · MOV-03 · Ground Acceleration, Braking, Turning und Friction als gemeinsame Profile entwickeln](../tasks/MOV.md#eng-337a53f9)
Longitudinale Beschleunigung, Bremsung, laterale Kontrolle und passive Reibung getrennt parametrisieren. Den bestehenden Ansatz als Legacy Profile behalten. Angle alignment 0,35 (~69,5°) charakterisieren, kontinuierliche Kurve nur nach A/B-Test. Surface traction aus PHY statt eigener Materialregeln.

↳ [ENG · P1 · MOV-03 · Air Acceleration, Counter Control und Momentum-Retention-Profile evaluieren](../tasks/MOV.md#eng-042e8d11)
Wish projection getrennt von Soft/Momentum/Ability/Hard Caps. Richtungsbasierte Acceleration und Steering mit expliziter Reihenfolge, kontrollierter Impuls-Inheritance. Controlled/Arena/Momentum als Evaluationsprofile, keine automatische Übernahme neuer Balance. Kompatible velocity diagnostics.

↳ [NEM · P0 · MOV-01 · MOV-P03c · Gemeinsame PHY Contact Response im Game konsumieren](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/MOV.md#nem-dbaaf5be)
Kanonische bestätigte Velocity/Manifold aus PHY-04 konsumieren; Game-Clip nur bis zur kompatiblen Migration. Tangentiales Momentum bei obliquen Kontakten erhalten, relative Oberflächengeschwindigkeit berücksichtigen. Keine zweite Engine-Collision-Implementierung, kein blindes Ignorieren aller Kontakte während Wallrun.

↳ [ENG · P1 · PHY-07 · Physics Material Registry und Surface Response aus AST anbinden](../tasks/PHY.md#eng-df81c9b9)
Bestehende native Aufgabe bleibt kanonisch; siehe ergänzten MOV-Integrationsvertrag im Task.

---

### 🧗 MOV-04/05/06 · Reusable Abilities und Traversal

Der Engine-Motor liefert allgemeine Bewegungsoperationen, nicht die konkrete Nemisis-Lore. Für Jump/Slide/Dash/Wallrun/Mantle definieren: Availability, Input Intent, Entry Validator, Active State, Timer, Exit/Cancel Reason, Charge/Cooldown, gewünschte Bewegung, bestätigte Events. Nemisis implementiert HoloStep und Gravity Boots als konkrete Erweiterungen. Game-Tuning und die technischen Befunde zu den einzelnen Abilities stehen in `Nemisis/Notes/01-Development-Liste.md`.

**Traversal Candidate (Ziel):** Collider Handle, Obstacle Point, Ledge Point, Surface Normal, Landing Position, Obstacle Height/Depth, Approach Angle, Traversal Type, Collision Revision. PHY query liefert Geometrie; MOV wählt Step/Vault/Mantle/Ledge Traverse entsprechend Profil. Für Mantle bleiben Up-/Forward-Sweeps, für Vault eigener sicherer Pfad und Landing Clearance. Phase Approach → Reach → Lift → Transfer → Exit. Blockierter Exit führt zu definiertem Abbruch, keine Teleport-/Root-Motion-Durchdringung. Moving Support kann ein lokales Ziel verlangen; keine stale World-Position nach Collider-Revision. Momentum-preserving Vault erst als Owner-geprüfter Pilot. IK/Animation konsumiert bestätigte Motion, steuert sie nicht unautorisiert.

↳ [ENG · P1 · MOV-06 · Typisierte Traversal Candidates, Motion Curves und sichere Entry/Exit Contracts entwickeln](../tasks/MOV.md#eng-4df24cd6)
Candidate mit Collider-ID, obstacle/ledge point, normal, landing position, height/depth, approach angle, type, collision revision. Path per PHY Sweeps validieren (Lift/Transfer), bei neuem Hindernis abbrechen. Typisierte Step/Vault/Mantle/Ledge Traverse Profiles; Animation/IK nur Darstellung bestätigter Motion.

↳ [NEM · P0 · MOV-04 · Jump Intent, Coyote, Landing Jump und Vertical Profile vereinheitlichen](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/MOV.md#nem-88ef53ca)
Jump aus bestätigtem Support und Intent Ticket. Terminal Fall Speed/Support aus PHY. Analytisches h=v²/(2g), t=v/g als Designhilfe; diskreten semi-impliziten Integrator testen. Variable Height/Falling Gravity/Apex erst evaluieren, nicht still ändern.

---

### 🎮 MOV-07 · Input System 2.0

**Ist:** `InputSnapshot` hat down/pressed/released Sets, axes/devices Maps, eine Pointer Position. `InputActionMap::update` nimmt die stärkste absolute scaled value, wählt den zugehörigen threshold und aggregiert bool edges. `Window::pollEvents` verarbeitet SDL Events, addiert `xrel/yrel`, verwirft jedoch Timestamp und konkrete Gamepad-Instance bei der Ablage. Das jetzige Snapshot-API muss als Adapter erhalten bleiben.

```cpp
// Zielvertrag, nicht als implementiert behandeln.
struct InputEvent {
    uint64_t sequence, timestampNs;
    InputDeviceId device;
    InputControlId control;
    InputEventKind kind;
    float valueX, valueY;
};
```

- Bounded Event Queue: geordnete Press/Release-Paare, Mouse Counts, Axis Updates, Device IDs und Input Epoch; Kapazität/Overflow explizit messen, kein stilles Drop oder mehrfacher Consume. SDL3 event timestamps sind ns; monotone Clock Domain mit Engine Clock abgleichen.
- Zwei Cursors: Simulation ordnet Events Tick-Intervallen zu; Presentation liest neueste unconsumed local Look. Ein Delta wird niemals doppelt auf autoritativen Aim-State addiert. Held State ist ein zeitlicher Zustand, nicht ein rückwirkend auf alle Catch-up-Ticks angewandtes Frame-Ergebnis.
- Controls: Physical SDL-Scancode vs logical Keycode getrennt, Mouse Button/Axis, Controller controls symbolisch mappen, Layout/Device-ID und stabile Action-ID. Kein Game-Code mit eigenständig kopierten SDL enum-Zahlen.
- Action Assets: contexts, bindings, modifiers, triggers, priority, consume/pass; typed Pressed, Released, Held, Tap, DoubleTap, Hold Threshold, Toggle, Chord, Axis Threshold/Hysteresis. Mehrere Bindings korrekt aggregieren (Release eines Controls ist nicht automatisch Release der Gesamtaktion).
- Context Stack: Modal/Dialog, DevConsole, Menu, Gameplay, Global Shortcuts. Bestehende release guards aus GameApp erhalten, bis entsprechende Context Tests bestanden. Rebind/Hot Reload validieren und atomar committen; Input-Epoch bei Context-/Map-Wechsel erneuern.
- Device Registry: RAII SDL gamepad handles, Open/Close und Event Ownership überprüfen, hotplug per instance, held/axis bei Disconnect neutralisieren; aktive Geräte anhand meaningful activity und Drift-Hysteresis ermitteln. Fokusverlust invalidiert pending Gameplay-Events, Reacquire synchronisiert Held States ohne künstliche Edges.
- Desired vs Actual Relative Mouse Mode: failed toggle nicht als erfolgreich gespeichert behandeln; kontrollierter retry bei Focus/Window Recovery, Flush-/Epoch-Semantik berücksichtigen.

**Gamepad-Vertrag:** `Window.cpp` reicht SDL Buttons direkt durch. Nemisis `InputBindings.hpp` LeftStick=8 und shoulder=4/5 weichen von SDL3 LeftStick=7, RightStick=8, shoulders=9/10 ab; gegen im Build gepinnte SDL-Version und reale Geräte prüfen. `readPlayerLookInput` nutzt scaled per-tick Look; X=2,4, Y=−2,0 → 144°/s bzw. 120°/s bei 60 Hz, bei 120 Hz ohne Anpassung verdoppelt. Ziel: degrees/sec × dt; Mouse Counts nicht mit dt multiplizieren. Raw radial deadzone vor scale (r≤d -> 0; sonst clamp((r−d)/(1−d),0,1)), response curve und outer deadzone, getrennte Move-/Look-Profile. Der aktuelle 0,06 threshold nach X-scale 2,4 entspricht schon raw 0,025. Configured Deadzone/Response Curve müssen tatsächlich im Consumer wirken. Nicht mit Aim Assist vermengen; deren Aktivierung bleibt eine eigene Gameplay-/Fairnessentscheidung.

**Beispiel eines Action Assets** (Authoring-Ziel):

```json
{
  "action": "movement.tactical_sprint",
  "context": "gameplay",
  "bindings": [{"device":"keyboard", "control":"LeftShift", "trigger":{"type":"double_tap", "window_seconds":0.22}}]
}
```

Das Zeitfenster 0,22 s ist ein Beispiel, keine festgelegte Balance. Die Default JSON-Actions sind heute noch nicht die tatsächliche vollständig geladene ActionMap. Game besitzt die Belegung, Engine den generischen Parser/Trigger-Vertrag.

↳ [ENG · P0 · MOV-07 · MOV-P02a · Timestamped Input Event Queue, Device IDs und Clock Mapping entwickeln](../tasks/MOV.md#eng-068eeb14)
Bounded monotonic InputEvent {sequence,timestampNs,device,control,kind,value}; SDL event timestamp zur Engine clock mappen, eindeutige Device Instance, Epoch/overflow policy. Snapshot-API als kompatible abgeleitete Sicht. Press/Release-Paare und Mouse displacement in Reihenfolge erhalten; getrennte Simulation/Presentation-Cursors.

↳ [ENG · P0 · MOV-07 · MOV-P06 · SDL Gamepad Lifecycle, Mapping und Focus-Recovery härten](../tasks/MOV.md#eng-ca282dd4)
Symbolischer SDL-to-Engine-Control-Adapter, Physical/Logical-Keycode-Konvention, RAII Device Registry (open/close, hotplug, instance ownership); Focus Loss / disconnect neutral state und epoch, desired vs actual relative mouse state mit kontrolliertem retry. Prüfen, ob weitere SDL-Lifecycle-Pfade existieren. Nicht ungeprüft globale SDL Ownership ändern.

↳ [ENG · P0 · MOV-07 · Versionierte Input Action Assets, Modifier, Trigger und Context Stack entwickeln](../tasks/MOV.md#eng-24f98d81)
Action mapping aus Asset mit stable action/control ID, physical/logical keys, context priority/consume/pass, per-binding modifier und eindeutigem threshold vor scaling. Tap/DoubleTap/Hold/Toggle/Chord/Axis-Hysteresis, mehrere Quellen und releases korrekt auflösen. UI-/Console-Context darf keine Gameplay-Aktion leaken.

↳ [ENG · P1 · MOV-07 · Radiale Deadzones, Response Curves und tickrate-unabhängigen Stick Look einführen](../tasks/MOV.md#eng-b6ebd5dd)
Raw radial deadzone vor sensitivity, remap (r−d)/(1−d), curve exponent/profile, outer deadzone und hysteresis. Look als degrees/sec * fixed dt, Mouse displacement ohne dt. Last meaningful activity pro Device statt first active action; Drift darf UI nicht umschalten.

---

### ⏱️ MOV-08 · Game Loop, Input Timing und Presentation Timeline

**Ist:** `Application::run` berechnet delta, `FixedStepAccumulator.advance`, führt alle `onFixedTick` aus, danach `onFrame`. `GameApp::onFrame` pollt dort erst SDL und captureFrame. Dadurch kann verfügbarer Input den aktuellen Tick verpassen. Bei 0,25 s clamp sind bei 60 Hz rund 15 Catch-up-Ticks möglich; alle benutzen bisher denselben aktuellen Frame-Kontext. `InputCommand`-Tests belegen kumulative Counts im Test, nicht minimale Latenz.

**Ziel:** Default no-op `IApplicationDelegate::onPollInput(const FrameContext&)` vor Tick-Schleife als kompatibler Einstieg, mit zeitgestempelten Events und Context/Command Timeline. Late input vor Render Extraction nur für Presentation. Client Catch-up mit bounded work + expliziter Recovery/Resync; keine versteckten Tick Skips auf autoritativem Server. PHY-08 definiert Physik-Substeps, Core später den gemeinsamen Scheduler. Unabhängige Regression für Headless, Game, Studio, Sandbox.

- **Device + OS** · Geräte-Sampling, SDL Zeitstempel
- **Event Pump** · früh erfassen, timestamp/sequence/epoch erhalten
- **Command Scheduling** · Fixed Tick erhält gültiges Event-Fenster
- **Simulation** · Movement, Physics, Gameplay, Prediction
- **Late View** · unconsumed look + cosmetic offset, keine doppelte Rotation
- **Render** · Kamera/Pose extraction, submit, present/scanout

**Presentation:** Predicted Aim + unconsumed local look (geordneter Pitch Clamp) + kosmetische Offsets. Nur letztere glätten. Local Position aus bestätigten Segmenten oder sicher vorhergesagter Motion; keine Kamera durch Geometrie. Remote Snapshot Interpolation bleibt NET. `confirmedCameraTravel` heute nur ground/slide, keine hit/step/ramp/stance-change, horizontal, ≤0,5 m, bestätigte requested displacement; offset=(alpha−1)*travel. RND/Camera/Motion Vectors müssen aus derselben tatsächlich dargestellten Pose stammen. Interpolation kann bis ungefähr einen Tick zusätzliche Pose Age erzeugen, deshalb lokale Aim unabhängig. Reconciliation korrigiert Simulation sofort; kleine visuelle Corrections begrenzt, invalid/respawn/teleport reset. Aim- und Reticle-Kohärenz gemeinsam mit Gunplay/Hit Registration abnehmen.

↳ [ENG · P0 · MOV-08 · MOV-P02c · Pre-Simulation-Input-Phase und Catch-up-Timing-Vertrag integrieren](../tasks/MOV.md#eng-eef2b91b)
Kompatiblen onPollInput / PreSimulation-Callback hinzufügen, Input Pump vor anstehenden Ticks; Events anhand Zeitstempel den richtigen Tick-Intervallen zuordnen. Optionaler later pump für Presentation. Client Catch-up/Recovery von autoritativem Server-Tick trennen; PHY-08 besitzt Substep-Policy, Core später gemeinsame Scheduler. Keine heimlichen Server tick skips.

↳ [NEM · P0 · MOV-08 · MOV-P09a · Predicted Aim und High-frequency Presentation Look trennen](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/MOV.md#nem-62b6d493)
Authoritative/predicted AimView, pending unconsumed local Look, cosmetic layer mit sequence cursors. Präsentation aus aktueller predicted view + tatsächlich noch nicht konsumierten Look-Deltas bilden (Pitch Clamp mit ordered events, kein doppeltes Addieren). Late update vor Render Extraction; Gameplay aim und Reticle/optische Kohärenz prüfen.

↳ [ENG · P1 · RND-05 · Frame Pacing, Dynamic Resolution und Postprocessing härten](../tasks/RND.md#eng-055604f3)
Bestehende native Aufgabe bleibt kanonisch; siehe ergänzten MOV-Integrationsvertrag im Task.

---

### 🗃️ MOV-09 · Movement Profile, State Schema und Events

`MovementConfig.cpp` liest numberOr, `MovementSystem::setTuning` übernimmt direkt. Runtime-Härtung: endliche Werte, definierte Einheiten, sinnvolle Range, Min≤Max, nonnegative Zeiten, gültige Capsule Dimensions/Gravity/Hard Caps. Profile Schema/Version, GUID, Content Hash, Capability/Ability References; AST Registry/Hot Reload verwenden. Autoritative Profile im Match einfrieren, Development-Reload transaktional. Letzten gültigen Stand behalten. Timers authoring in Sekunden, deterministische Tick Deadlines wo sinnvoll; Rundungsregel dokumentieren, Fractional durations nicht still verändern.

```json
{
  "schemaVersion": 1,
  "id": "nemisis.movement.operator",
  "simulationHz": 60,
  "locomotion": {"walkSpeed":5.2,"sprintSpeed":7.4,"tacticalSprintSpeed":8.6},
  "limits":{"horizontalSpeed":13.0},
  "abilities":{"slide":"nemisis.slide.standard","dash":"nemisis.dash.standard","wallrun":"nemisis.wallrun.gravity_boots","doubleJump":"nemisis.holostep"}
}
```

Formatvorschlag. Fingerprint umfasst Profile/Schema, Tickrate, Collider-Revision, Character-Dimensionen, Physics-Toleranzen, Ability-Parameter und Simulationsprotokoll. Lokale Sensitivity, kosmetische Camera Settings und grafische LODs gehören nicht in autoritative Kompatibilität. GameApp/MatchArena verwenden dasselbe validierte Profile. Local prediction und server restore/replay müssen alle Simulationsfelder, Support-Anchor, Timer/Consumed IDs und Ability Phase kennen. Remote presentation getrennt halten; `SnapshotMessages` + `visitTraversal` nicht als zwei konkurrierende Source-of-Truth-Schemas erweitern. Paketbudget und Migration gemeinsam mit NET; keine vorgezogene Netcode-Umstellung.

```cpp
struct MovementEvent {
    EntityId character;
    MovementEventType type;
    uint64_t tick;
    uint32_t sequence;
    float magnitude;
    SurfaceTypeId surface;
    Vec3 position;
};
```

Events: JumpStarted, Landed, SlideStarted/Ended, DashStarted, WallrunEntered/Exited, MantleStarted/Completed/Cancelled, HoloStepLaunched, StanceChanged. Stable IDs aus Tick/Character/Epoch/Sequence; predicted, confirmed, corrected, cancelled. Presentation History dedupliziert Replay-Sounds/FX/Animation, kann sofort lokal reagieren, ohne autoritative Zustände zu verändern. Physics Impact, Movement Penalty, Landing Camera Kick, Animation/Audio sind getrennte Consumer. Animation darf Sprint-to-Slide, Slide-to-Jump und Wallrun-to-Jump nicht durch Clip-Länge verzögern. Headless ohne Assets gleiche Simulation.

↳ [ENG · P0 · MOV-09 · MOV-P07a · Versioniertes, validiertes Movement Profile Asset definieren](../tasks/MOV.md#eng-baf0d5d9)
Canonical profile schema mit eindeutigen SI-Einheiten, schema/revision/hash, bounds/finite/cross-field checks, ability refs und tickrate. Seconds in Authoring, kanonische Tick deadlines mit dokumentierter rounding policy. AST Registry/Hot Reload nutzen; last-known-good bei Fehler. Keine neuen Defaults ohne Freigabe.

↳ [NEM · P0 · MOV-09 · Kanonischen Movement State und vollständige Prediction Serialization migrieren](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/MOV.md#nem-9b0d04d7)
Ein versioniertes Schema für alle Sim-relevanten Felder, support anchor/revision, consumed intent IDs, timers/ability, tick/profile hash. Remote Präsentationsdaten separat. Roundtrip-/new-field completeness tests. Pending queue full/input gap semantics mit NET definieren; keine zweite Replay-Engine und keine dekorativen Daten als Authority.

↳ [ENG · P1 · MOV-09 · Movement Events, Presentation Dedup und Animation-/Audio-Vertrag definieren](../tasks/MOV.md#eng-fc60e4e4)
Immutable MovementEvent(character,tick,seq,type,magnitude,surface,position), stable predicted/confirmed/corrected/cancelled IDs. Präsentation konsumiert getrennte History; Simulation ohne Assets. Game liefert HoloStep/Gravity Boots cues. Kein VFX/Audio aus Replay doppelt, keine Animation blockiert autoritative Steuerung.

---

### 🧪 MOV-00/11 · Diagnostics und erste Budgets

- **Input Event Processing** · ≤0,10 ms | P99 / normaler Pump, Ziel
- **Local Movement Policy** · ≤0,10 ms | P99 / tick, ohne collision
- **Local Character Collision** · ≤0,20 ms | PHY-Ziel, nicht doppelt zählen
- **Camera Update** · ≤0,10 ms | P99, Ziel

Alle Budgets sind vorgeschlagene Engineering-Ziele für festzulegende Hardware und Workload. 60 Hz (16,67 ms) beibehalten; 120 Hz (8,33 ms) und 128 Hz (7,81 ms) separat benchmarken, nicht einfach umstellen. FPS ≠ Tickrate. RND-Ziel 165 FPS/6,06 ms ist keine garantierte Gesamtleistung. Input-to-photon setzt sich aus Device sampling, OS delivery, pump, command wait, simulation, CPU/GPU submit, present/scanout zusammen. Software trace allein misst nicht physische End-to-End-Latenz.

**Telemetry:** Event sequence/time/age, queue depth/overflow, selected action/intent reason, requested/pre-/post-collision velocity, retained momentum, support ID/grounded time, airborne time, stance clearance, ability timers, wall contact age, impact, correction distance, profile hash, camera pose age, frame/tick/submit ID. Trace als ring buffer, exportierbar CSV/JSON; Bounded allocations. Replay Timeline zeigt ersten divergierenden Tick und Transition. Reale Dev-Range-Routen und synthetische Fixtures; P50/P95/P99/max getrennt, Headless/SDK/Hardware/Owner-Abnahme separat.

- [ ] Baseline und Config-/Pin-Parität erfasst
- [ ] Input Event Conservation bei 30/60/144/165/240 FPS
- [ ] 60/120/128 Hz separat validiert
- [ ] Shared PHY und AST Contracts im tatsächlichen Game-Consumer
- [ ] Hardware- und Owner-Movement-/Latenz-Abnahme

↳ [NEM · P0 · MOV-00 · MOV-P01 · Movement-/Input-/Camera-Baseline mit echten Tick-Traces erfassen](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/MOV.md#nem-82340e6a)
Auf unverändertem Build die vorhandenen Replays und Dev-Range-Routen erfassen. Tickweise Input-ID/Alter, gewünschte/Pre-Collision/Confirmed Velocity, Mode/Support, Ability-Timer, Collision-Korrektur, Kamera-Pose und Profile-Hash aufzeichnen. Separat Legacy Floor, authored und Match vergleichen. Baseline ohne Tuningänderung.

↳ [NEM · P0 · MOV-11 · Movement Production Acceptance mit Input-, Camera-, Match- und Owner-Gates abnehmen](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/MOV.md#nem-9c8f3d71)
Vollständige Regression, Software Input Latency und physische Input-to-Photon-Messung, echte Keyboard/Maus/Gamepad, 30/60/144/165/240 render, 60 baseline und 120/128 candidates; 12-player Match mit PHY/NET Gates. Hardware/Build/Map/Profile exact, P50/P95/P99 und first divergence. Owner-Spielgefühl separat.

---

<a name="kapitel-34"></a>

## 📚 Quellen & Belege

- [#6](https://github.com/YoungJibbit95/Novacore-Engine/issues/6)
- [Repo](https://github.com/YoungJibbit95/Novacore-Engine)
- [docs/recovery/ROADMAP.md](https://github.com/YoungJibbit95/Novacore-Engine/blob/main/docs/recovery/ROADMAP.md)
- [docs/recovery/PROGRESS.md](https://github.com/YoungJibbit95/Novacore-Engine/blob/main/docs/recovery/PROGRESS.md)

- [Renderer Backend · Audit-SHA](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/render/VulkanBackend.cpp)
- [Transfer Commands · Audit-SHA](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/render/vulkan/resources/VulkanTransferCommands.cpp)
- [Material Texture Owner · Audit-SHA](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/render/VulkanMaterialTextures.cpp)
- [GPU Mesh Store · Audit-SHA](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/render/vulkan/resources/mesh/GpuMeshStore.cpp)
- [Mesh Pass · Audit-SHA](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/render/vulkan/passes/mesh/MeshPass.cpp)
- [Asset Streamer · Audit-SHA](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/assets/AssetStreamer.cpp)
- [Device Context · Audit-SHA](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/render/vulkan/device/VulkanDeviceContext.cpp)
- [Renderer API · Audit-SHA](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/include/novacore/render/Renderer.hpp)
- [VMA Staging · Audit-SHA](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/cmake/VmaStaging.cmake)
- [Asset Technology · Audit-SHA](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/cmake/AssetTechnology.cmake)
- [GGX direct lighting](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/shaders/vulkan/material_direct_light.glsl)
- [Sky specular IBL](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/shaders/vulkan/material_environment.glsl)
- [Recovery Progress · Audit-SHA](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/docs/recovery/PROGRESS.md)

- [Asset Types](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/include/novacore/assets/AssetTypes.hpp)
- [Asset Manifest](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/assets/AssetManifest.cpp)
- [Asset Registry](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/assets/AssetRegistry.cpp)
- [Mesh Catalog](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/render/Mesh.cpp)
- [glTF Source](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/assets/import/gltf/GltfSource.cpp)
- [glTF Accessors](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/assets/import/gltf/GltfAccessors.cpp)
- [glTF Document / Node-Normalen](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/assets/GltfDocument.cpp#L617-L624)
- [glTF Instance Assembly](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/assets/GltfDocument.cpp#L1302-L1348)
- [glTF Data](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/include/novacore/assets/GltfDocument.hpp)
- [glTF Animation Bridge](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/assets/GltfAnimationBridge.cpp#L96-L132)
- [Asset Metadata](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/assets/GltfMetadata.cpp)
- [Image Decoder](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/assets/ImageDecoder.cpp)
- [Static Preview Limits](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/assets/StaticWorldMesh.cpp)
- [FileSystem](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/io/FileSystem.cpp)
- [ProjectAssetPath](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/assets/ProjectAssetPath.hpp)
- [WorldSurface](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/assets/WorldSurface.cpp)
- [Offline Asset Technology](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/cmake/AssetTechnology.cmake)
- [FBX Inspector](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/asset_cook/fbx_inspect.cpp)
- [FBX Cooker](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/asset_cook/cook_fbx.py)
- [Mesh Cooker](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/asset_cook/cook_mesh.py)
- [Texture Cooker](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/asset_cook/cook_texture.py)
- [Material Cooker](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/asset_cook/cook_material.py)
- [Asset Cooker Contracts](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/asset_cook/test_cookers.py)
- [Ozz adapter CMake](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/cmake/OzzAnimation.cmake)
- [Asset Pipeline Doku](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/docs/12_ASSET_PIPELINE_STREAMING.md)
- [Nemisis Loading Worker](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/GameApp.cpp#L1915-L2021)
- [Game Asset Bindings](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/assets/DevAssetBindings.cpp)
- [Game Catalog](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/assets/GameAssetCatalog.cpp)
- [Authored Meshes](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/world/AuthoredMeshes.cpp)
- [Runtime Data Staging](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/cmake/StageRuntimeData.cmake)
- [Asset Readiness Check](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/tools/assets/asset_readiness_check.py)
- [Operator LOD Cooker](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/tools/assets/cook_operator_lods.py)
- [Asset Browser](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/assets/AssetBrowser.cpp)
- [Catalog Thumbnails](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/assets/CatalogThumbnails.cpp)
- [Asset Preview](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/assets/AssetPreview.cpp)
- [World Mesh Resources](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/assets/WorldMeshResources.cpp)
- [Studio Editor Sources/Tests](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/CMakeLists.txt)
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

<a name="kapitel-35"></a>

## 🌐 NET · Networking & Hit Registration — Deep Dive 05

**Bereich 05/14 · 06.12.2026 · Technische Zielplanung, keine Implementierungsfreigabe.**

- **Neue native NET-Tasks · Novacore** · 20
- **Analysebereiche dokumentiert** · 5 / 14
- **NET-Phasen gesamt** · 13
- **Neu ausgeführte Engine-/WAN-Tests** · keine

- **NET-Implementierung · Novacore · 0 von 20 neu angelegten Tasks erledigt** · 0 %

### 🧱 Architektur und Ownership

Novacore liefert Transport, Packet/Message-Verträge, Scheduling, generische Replication, History und Diagnostics. Nemisis bleibt Eigentümer der Matchregeln, Input-Semantik, Gameplay-Pose und Fairness-Regeln. Engine `ClientSession::connectDirect()` speichert nur Host/Port und `Connecting`; `ServerWorld::tick()` zählt Ticks. Dagegen sind `FacilityMatch.cpp`, `FacilityMatchClient.cpp`, `MatchSimulation.cpp`, `MatchRules.cpp` und der Matchcodec der tatsächlich implementierte Match-Consumer. `PrivateMatch` nutzt dieselbe Simulationsgrundlage offline. Keine zweite Gameplay-Simulation oder unkontrollierter Rewrite.

- **Input** · MOV Event IDs und Command Timeline
- **Transport** · Message channels, geschützte Session, bounded queues
- **Authority** · ein gültiger Fixed-Tick-Schritt, PHY + MOV
- **Historical query** · immutable History / PHY Queries
- **Replication** · Owner state, remote state, baseline ACK
- **Presentation** · konsistente Root-/Pose-Timeline, RND/Animation

### 🧩 Vorgeschlagene Modulgrenzen (nicht vorhandene Dateien)

- `engine/src/net/transport/`: NetworkTransport, DatagramSocket, LoopbackTransport, SimulatedTransport, GameNetworkingSocketsAdapter.
- `protocol/`: PacketCodec, BitReader/BitWriter, SequenceChannel, MessageChannels, ProtocolValidation.
- `session/`: ClientSession, ServerSession, ConnectionState, CompatibilityManifest.
- `timing/`: NetworkClock, TickSynchronization, NetworkQuality, PresentationTimeline.
- `commands/`: CommandBuffer, CommandScheduler, InputAcknowledgement, CommandRecovery.
- `replication/`: SnapshotReplication, ReplicationRegistry/Graph, SnapshotBaselineStore, DeltaCodec, SnapshotScheduler.
- `prediction/`: PredictionHistory, Reconciliation, ReplayScheduler, PresentationCorrection.
- `history/`: WorldHistory, HistoricalQueryContext, RewindPolicy (generische Infrastruktur, Nemisis besitzt Regeln).
- `diagnostics/`: NetworkMetrics, NetworkTrace, PacketDiagnostics.
- Game: MatchRules, MatchSimulation, MatchAuthority, NemisisReplicationSchema, NemisisRewindPolicy, MatchClient. Bestehende Public Includes und CMake-Pfade bis Consumer-Migration erhalten; erst mechanisch extrahieren, dann semantische Änderungen.

### 📡 Transport, Header und Delivery

Der UDP-Adapter ist RAII, nicht blockierend, Windows Winsock / POSIX, IPv4 numeric endpoints, 4096 B receive/send ceiling. `receive()` optional trennt WouldBlock nicht von rejected/transient; `send()` void meldet keine transient drops. Serverseitig 128, clientseitig 64 Reads pro Poll begrenzt. Typed Result, begrenzter drain und Telemetry statt unbeschränkter Schleifen; abgelehnte Datagramme separat zählen. `INetworkTransport` soll Open/Close, Connect/Accept, Poll, Send, Receive, ConnectionStats und PayloadBudget kapseln. Loopback, Legacy UDP, simuliertes Backend als Tests erhalten.

| Generischer Header (Little Endian) | Bytes |
| --- | ---: |
| Magic / Version / Type / Flags | 4 / 2 / 1 / 1 |
| Sequence / Acknowledgement / ACK Bits | 4 / 4 / 4 |
| Simulation Tick | 8 |
| Payload Length / Checksum | 4 / 4 |
| **Summe** | **36** |

32 historische ACK-Bits + latest, 1024 Sent Slots; bei 60 Paketen/s ca. 533 ms für 32 vorherige Pakete. Sequence wrap muss innerhalb eines begrenzten gültigen Fensters bleiben. Reliable-Flag und Tracking sind kein vollständiger Retry- oder Payload-Scheduler. FNV Checksum ist nicht kryptografisch. Transport ACK ≠ Message ACK ≠ Command Apply/Skip ACK ≠ Baseline ACK. Delivery classes: Input sequenced/redundant; Snapshot unreliable/latest useful; Gameplay-Events dedupliziert bzw. zuverlässig; Lifecycle/Session/Control zuverlässig, Content metadata niedrige Priorität. Kein zuverlässiger globaler Head-of-line-Zwang für zeitkritische State Updates.

- **4 MiB** · generischer Snapshot-Codec
- **64 KiB** · generisches Packet-Payload-Limit
- **4096 B** · DatagramSocket-Grenze
- **1200 B** · aktueller Nemisis Match Decoder

Logische Nachrichtengröße und Wire-Payload-Budget trennen. 64 KiB + Header passt nicht in ein normales IPv4-UDP-Datagramm. 1200 B ist konservativer Ausgangspunkt, kein garantierter PMTU-Wert. Backend-Overhead, Tunnel/IP und sichere Packetization beachten. Encoder vor dem Schreiben/Send prüfen. Keine unkontrollierte Fragmentierung; Reassembly nur begrenzt und mit Lifecycle/Timeout. `PacketWriter::finish() const` kopiert; nested byte vectors und Heap-Mengen profilieren, span reader / move finish / bounded preallocated writer evaluieren.

### 🔐 Session und Production-Transport

Bestehender Match-Handshake Join → Challenge → Accept → Waiting Snapshot → Ready → Playing; endpoint/slot/token, 64 challenge slots, 3 s Challenge; Retry 250 ms, Peer Timeout 8 s, Client Timeout 10 s; Lobby Recovery und Match-Lifecycle nicht gleichsetzen. Der Token und FNV sind keine vollständige Transport-Authentifizierung. Für öffentliche Verbindungen etablierte Security-Library statt eigene Kryptografie. Session/Match Instance/Round Epoch/Life ID; bounded admission, validierte Identity, authentifizierte Integrität, Replay Protection, rate limits, kontrolliertes Close/Recover. Zustände: Disconnected / Resolving / Connecting / Authenticating / Negotiating / Loading / Ready / Playing / Recovering / Reconnecting / Closing. Reconnect/Hosting/Account-Regeln bleiben Bereich 06 und Owner-Entscheidung.

Erster Kandidat [Valve GameNetworkingSockets](https://github.com/ValveSoftware/GameNetworkingSockets) (BSD-3-Clause, License/Build/Revision vor Integration prüfen): zuverlässige/unzuverlässige Nachrichten, Transportfragmentierung, Encryption, Lanes/Pacing/Stats und IPv6. Nicht automatisch Steam Relay oder Account Identity. Eigener UDP bleibt Baseline; QUIC mit Datagram Extension nur Alternative. Kein paralleler eigener Reliability-/Congestion-Stack. Erst optionaler CMake-Adapter, danach 1v1/6v6 Consumer, CPU/Bytes/Latency und Security Review. Referenzen [RFC 8085](https://www.rfc-editor.org/rfc/rfc8085), [RFC 8899](https://www.rfc-editor.org/rfc/rfc8899), [RFC 9000](https://www.rfc-editor.org/rfc/rfc9000), [RFC 9221](https://www.rfc-editor.org/rfc/rfc9221).

### ⏱️ Zeitdomänen und Command Scheduling

`command.tick` ist eine Input-Sequenz und nicht automatisch `frame.tick`. Input time, command sequence, target server tick, receive time, actual execution tick, snapshot tick, presentation time und historical query time ausdrücklich unterscheiden. Monotone Zeitbasis; Server Clock Estimator anhand tatsächlicher Send/Receive-Timestamps, RTT/Jitter/Drift und Confidence. RTT/2 nur symmetrische Näherung. `SimulationTime { uint64_t tick; uint16_t fraction; }` als Vorschlag, nicht vorhandene API. Client-Zeitreferenzen validieren, nie als Authority behandeln.

Der heutige Server verarbeitet maximal ack+1 pro Spieler/Tick, bei Gap neutral; Client sendet ältesten Pending + sieben neueste. Rückstau bei gleichbleibender Erzeugungs-/Konsumrate kann bestehen bleiben; 120 pending entsprechen nominell 2 s. Command Receive Window, Deadline, explizite Skip/Apply ACKs, Selective Receipt und Resync. Kontinuierliche Bewegung höchstens begrenzt halten; Look und Pressed-Edges niemals wiederholen; gehaltene Actions mit Timeout. Keine zusätzliche Ausführung alter Simulationsschritte. MOV Input-Events und Input-Catchup-Vertrag verwenden.

### 🧬 Prediction / Reconciliation / Playback

Vorhandene `PlayerPredictionHistory` (256 Samples) ist Vergleich/Prune, `FacilityMatchClient` macht aktives Rollback des lokalen States und Replay pending. Nicht gesamte Rigid-Body-Welt zurückspulen. Canonical Owner State: Movement/Support, Ability, Stance, Input Buffers/Timers, View, Gameplay Equipment, relevante Random State, Epoch/Life, Physics/Profile Revision. MOV/PHY Schema verwenden, keine zweite Serialisierung. Separate Fehlerklassen Position, Velocity, Support, Ability, Stance, View, Equipment, Life; bounded replay count/time, harte Resync wenn History fehlt. Simulation sofort korrigieren, nur sichere visuelle Offsets bei MOV; Respawn/Teleport reset. Keine Korrekturposition zurück in Simulation.

Engine `InterpolationBuffer.hpp::sampleFractional` kann fractional samples und bounded extrapolation; nicht neu erfinden. RemoteMatchPlayback aktuell zwei Samples und integer observedTick. Mehrsample Buffer nach Arrival Times, adaptive delay und underrun, Lifecycle discontinuities. Vorschläge LAN 33–50 ms, stable Internet 50–70, moderat 70–100; nicht bestätigte Balance-Werte. Bei Snapshot rate 30 Hz beträgt das Intervall 33,33 ms. Remote Root/Velocity/Stance/Animation/Equipment/Event möglichst gleiche Time-Sample; Render LOD bleibt unabhängig von Gameplay Pose.

### 🗃️ Replication, Baselines und Memory

`WorldSnapshot` besitzt snapshotId/serverTick/acknowledgedInputTick, Entities mit NetworkEntityId/generation und typisierten Components. `buildSnapshotDelta` / `applySnapshotDelta` unterstützen Create/Remove/Changed/Removed Components und Generation-Wechsel; kanonisieren und validieren. Momentan full component payload, nicht field-level. Default BaselineStore 32 vollständige States, linear find/sort und copies. 4096 entities, 64 components/entity, 64 KiB component payload, 4 MiB total codec; Gesamtgröße derzeit nach Encode geprüft. Vorab Total-Byte-Budget und Generation-/Epoch-Prüfung, shared immutable states und per-client metadata. ACK nur nach rekonstruierter/validierter Baseline, nicht bloß Packet Receipt. Fehlende Baseline → kontrollierte Keyframe Recovery; Delta auf bestätigter Baseline, atomare State-Veröffentlichung. Schema Allowlist statt automatische Replikation aller ECS-Komponenten. Owner State exakt/replaybar, Remote Presentation kompakter, Global State und Lifecycle eigene Policy, Server History nicht allgemein übertragen.

### 📏 Quantisierung und Bandbreite

Byteorientierter `BitStream.cpp` trotz Name, Bitpacking/Varints/Ranges und explicit round/overflow. Nemisis Remote Position = 3 Float32, Yaw Float32, Crouch Float32, Velocity 3 Bytes (0,25 m/s, −32 bis +31,75 je Achse), Pitch 1°, ADS und andere Flags gepackt, Counters varint. Bei 16 Bit/128 m uniform quantized: Schritt 128/65535 ≈ 1,95 mm, Rundungsfehler max ca. 0,98 mm/Achse; Position 6 B statt 12 B ohne Metadaten. Cell-relative Position, Velocity overflow policy, keine Owner-Prediction-Quantisierung ohne Replay-Fehlerbudget. Input Command 44 B plus observedTick 4 B; gesamtes Match command packet 27 + 48*n B, also 75/123/219/411 B bei 1/2/4/8 Commands, ohne IP/UDP/Security. Genauigkeit durch Golden Wire und tatsächliche Traces bestätigen.

Interest Management zuerst für weitere World Entities statt aggressiver Spielerfilterung. Owner, nearby/critical, distant, static, cosmetic, global Match unterscheiden; Age/Priority gegen starvation, schnelle Kamera-/Movementwechsel vorhalten. Kein Kamera-Frustum als alleinige Gameplay-Relevanz. Network quality: RTT, variation, loss, reordering, queue age/depth, send budget, snapshot age, input backlog, corrections. Backend-Pacing/Congestion nutzen, stale state ersetzen; App reduziert unwichtige Komponenten vor kritischen Daten, keine automatische Tickrateänderung.

### 🧵 Threading und Performance

Host Loop: bounded receive, Connection/Lobby, simulate, broadcast, stats, sleep_until. Single owner für autoritative World Mutation erhalten; erst profilieren, dann optional getrennte I/O und Encoding Workers über immutable snapshots und bounded queues. Keine unkoordinierte Thread-Pool-Expansion. 60 Hz / 30 snapshots, 120/128 Hz nur Benchmark-Kandidaten nach PHY/MOV/Server-Gates. Renderziel 165 FPS = 6,06 ms, getrennt vom Server-Tick.

- **Tickbudget 60 Hz** · 16,67 ms
- **Tickbudget 120 Hz** · 8,33 ms
- **Tickbudget 128 Hz** · 7,81 ms
- **Historischer P99 (60 Hz)** · 7,4 ms

Historischer Wert ist kein 120/128-Hz-Ergebnis. Initiale Vorschläge (kein neuer Benchmark): P99 full tick ≤8 ms bei definiertem 60-Hz-6v6; decode+dispatch ≤0,5 ms, snapshot encode zwölf Clients ≤1 ms, historical queries ≤0,5 ms, normal client replay möglichst ≤1 ms. Tatsächliche CPU/Map/Hardware/Network-Profile protokollieren; Peak, P50/P95/P99, bounded bytes und queues, no duplicate gameplay events/invalid states. Reproduzierbare lokale Tests, echte WAN-/Hardware-/Owner-Abnahme getrennt.

### 🧭 Nächste konkrete Tasks

- **NET-00 · Baseline & Diagnostics** · 1 neue Tasks · offen
- **NET-01 · Command Correctness** · 1 neue Tasks · offen
- **NET-02 · Transport Foundation** · 3 neue Tasks · offen
- **NET-03 · Protocol & Security** · 3 neue Tasks · offen
- **NET-04 · Network Timing** · 2 neue Tasks · offen
- **NET-05 · Prediction & Reconciliation** · 1 neue Tasks · offen
- **NET-06 · Remote Presentation** · 1 neue Tasks · offen
- **NET-07 · Snapshot Replication** · 3 neue Tasks · offen
- **NET-08 · Bandwidth & Relevance** · 3 neue Tasks · offen
- **NET-09 · Lag Compensation** · 1 neue Tasks · offen
- **NET-12 · Production Acceptance** · 1 neue Tasks · offen

### NET-00 · Baseline & Diagnostics

↳ [ENG · P0 · NET-00 · NET-P01 · Packet-/Command-/Snapshot-Trace und Network-Metriken etablieren](../tasks/NET.md#eng-74e479b8)
NET-P01 · Packet-/Command-/Snapshot-Trace und Network-Metriken etablieren

### NET-01 · Command Correctness

↳ [ENG · P0 · NET-01 · NET-P02a · Command Sequence, Target Tick und Deadline-Vertrag](../tasks/NET.md#eng-412261b0)
NET-P02a · Command Sequence, Target Tick und Deadline-Vertrag

### NET-02 · Transport Foundation

↳ [ENG · P0 · NET-02 · Datagram-Socket Status, Payload Budget und begrenzte Receive-Batches härten](../tasks/NET.md#eng-6ee955f2)
Datagram-Socket Status, Payload Budget und begrenzte Receive-Batches härten

↳ [ENG · P0 · NET-02 · Schmales Transport Interface mit Local/InMemory/Test Backends](../tasks/NET.md#eng-168fbc87)
Schmales Transport Interface mit Local/InMemory/Test Backends

↳ [ENG · P1 · NET-02 · NET-P05 · GameNetworkingSockets optional als Production-Kandidat evaluieren](../tasks/NET.md#eng-26b6f83e)
NET-P05 · GameNetworkingSockets optional als Production-Kandidat evaluieren

### NET-03 · Protocol & Security

↳ [ENG · P0 · NET-03 · Message Delivery Classes und getrennte ACK-Ebenen schneiden](../tasks/NET.md#eng-6dc80feb)
Message Delivery Classes und getrennte ACK-Ebenen schneiden

↳ [ENG · P1 · NET-03 · Geschützte Session-, Connection- und Epoch-Verträge integrieren](../tasks/NET.md#eng-19ca9db9)
Geschützte Session-, Connection- und Epoch-Verträge integrieren

↳ [ENG · P0 · NET-03 · Versionierte Codec-/Parser-Validierung und Paketgrenzen vereinheitlichen](../tasks/NET.md#eng-02b6bcb8)
Versionierte Codec-/Parser-Validierung und Paketgrenzen vereinheitlichen

### NET-04 · Network Timing

↳ [ENG · P0 · NET-04 · NET-P04a · Monotone Network Clock und RTT/Jitter-Schätzung entwickeln](../tasks/NET.md#eng-1b3ccc99)
NET-P04a · Monotone Network Clock und RTT/Jitter-Schätzung entwickeln

↳ [ENG · P0 · NET-04 · Fractional Simulation Time und gemeinsame Presentation-/Command-Zeitreferenzen](../tasks/NET.md#eng-f8cab6ad)
Fractional Simulation Time und gemeinsame Presentation-/Command-Zeitreferenzen

### NET-05 · Prediction & Reconciliation

↳ [ENG · P0 · NET-05 · NET-P07a · Generisches Reconciliation-/Replay-Framework begrenzen](../tasks/NET.md#eng-259fd190)
NET-P07a · Generisches Reconciliation-/Replay-Framework begrenzen

### NET-06 · Remote Presentation

↳ [ENG · P1 · NET-06 · NET-P06a · Mehrsample-Playback, Jitter Buffer und bounded Extrapolation](../tasks/NET.md#eng-016527ce)
NET-P06a · Mehrsample-Playback, Jitter Buffer und bounded Extrapolation

### NET-07 · Snapshot Replication

↳ [ENG · P1 · NET-07 · Network Entity-/Component-Registry und versionierte Owner-/Remote-Schemas](../tasks/NET.md#eng-eeca9008)
Network Entity-/Component-Registry und versionierte Owner-/Remote-Schemas

↳ [ENG · P1 · NET-07 · NET-P08a · Acknowledged Baseline Lifecycle und Keyframe Recovery](../tasks/NET.md#eng-bbc1c849)
NET-P08a · Acknowledged Baseline Lifecycle und Keyframe Recovery

↳ [ENG · P1 · NET-07 · NET-P08b · Field-level Deltas, Packetization und bounded Snapshot Buffers](../tasks/NET.md#eng-1060967d)
NET-P08b · Field-level Deltas, Packetization und bounded Snapshot Buffers

### NET-08 · Bandwidth & Relevance

↳ [ENG · P1 · NET-08 · Bit Reader/Writer, Varints und kanonische Quantisierungs-API](../tasks/NET.md#eng-1a70a73e)
Bit Reader/Writer, Varints und kanonische Quantisierungs-API

↳ [ENG · P2 · NET-08 · Replication Relevance, Priority Aging und Interest Management pilotieren](../tasks/NET.md#eng-7fb921dd)
Replication Relevance, Priority Aging und Interest Management pilotieren

↳ [ENG · P1 · NET-08 · Connection Quality, Send Pacing und adaptive Snapshot Budgets](../tasks/NET.md#eng-c46aafb8)
Connection Quality, Send Pacing und adaptive Snapshot Budgets

### NET-09 · Lag Compensation

↳ [ENG · P1 · NET-09 · Fractional History Sampling und read-only Query Context integrieren](../tasks/NET.md#eng-da76090b)
Fractional History Sampling und read-only Query Context integrieren

### NET-12 · Production Acceptance

↳ [ENG · P0 · NET-12 · NET-P10c · Transport-/Replication-/History-Contract Acceptance](../tasks/NET.md#eng-4214c5aa)
NET-P10c · Transport-/Replication-/History-Contract Acceptance

### 🔗 Kanonische PHY/MOV/AST-Übergaben

↳ [ENG · P0 · PHY-03 · PHY-P03 · Kanonische statische Query-Geometrie für Movement und virtuelle Trefferprüfungen](../tasks/PHY.md#eng-52135e30)
Gemeinsamer kanonischer Task; NET nutzt dieselbe ID und ergänzt die Consumer-Abnahme.

↳ [ENG · P0 · PHY-09 · Canonical Physics State, deterministische Hashes und historische Query-Snapshots](../tasks/PHY.md#eng-146543f4)
Gemeinsamer kanonischer Task; NET nutzt dieselbe ID und ergänzt die Consumer-Abnahme.

↳ [ENG · P1 · PHY-09 · Historischen Hitbox-Asset-/Physics-Pose-Vertrag vorbereiten](../tasks/PHY.md#eng-87e1a6ed)
Gemeinsamer kanonischer Task; NET nutzt dieselbe ID und ergänzt die Consumer-Abnahme.

↳ [NEM · P0 · MOV-09 · Kanonischen Movement State und vollständige Prediction Serialization migrieren](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/MOV.md#nem-9b0d04d7)
Gemeinsamer kanonischer Task; NET nutzt dieselbe ID und ergänzt die Consumer-Abnahme.

↳ [ENG · P0 · AST-06 · Versionierte Asset-Packages und Client-/Server-Closure pilotieren](../tasks/AST.md#eng-adb82a30)
Gemeinsamer kanonischer Task; NET nutzt dieselbe ID und ergänzt die Consumer-Abnahme.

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
- [cmake/FacilityMatch.cmake](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/cmake/FacilityMatch.cmake)
- [game/src/net/FacilityMatch.cpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/net/FacilityMatch.cpp)
- [game/src/net/FacilityMatchClient.cpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/net/FacilityMatchClient.cpp)
- [game/src/net/FacilityMatchCodec.cpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/net/FacilityMatchCodec.cpp)
- [game/src/net/MatchSimulation.cpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/net/MatchSimulation.cpp)
- [game/src/net/MatchRules.cpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/net/MatchRules.cpp)
- [game/include/nemisis/net/MatchRules.hpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/include/nemisis/net/MatchRules.hpp)
- [game/src/net/GameAppMatch.cpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/net/GameAppMatch.cpp)
- [game/include/nemisis/net/RemoteMatchPlayback.hpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/include/nemisis/net/RemoteMatchPlayback.hpp)
- [game/src/net/SnapshotInterpolation.cpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/net/SnapshotInterpolation.cpp)
- [game/include/nemisis/net/PredictionHistory.hpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/include/nemisis/net/PredictionHistory.hpp)
- [game/src/net/CommandMessages.cpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/net/CommandMessages.cpp)
- [game/src/net/SnapshotMessages.cpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/net/SnapshotMessages.cpp)
- [game/src/net/LoopbackCommandBridge.cpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/net/LoopbackCommandBridge.cpp)
- [game/src/net/PrivateMatch.cpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/net/PrivateMatch.cpp)
- [game/include/nemisis/dev/DebugTarget.hpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/include/nemisis/dev/DebugTarget.hpp)
- [game/src/dev/DebugTarget.cpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/dev/DebugTarget.cpp)
- [game/src/dev/DevTargetRange.cpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/dev/DevTargetRange.cpp)
- [game/src/dev/GreyboxCollision.cpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/dev/GreyboxCollision.cpp)
- [tools/match_test_network.py](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/tools/match_test_network.py)
- [tests/match_rules_tests.cpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/tests/match_rules_tests.cpp)
- [tests/match_codec_tests.cpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/tests/match_codec_tests.cpp)
- [tests/match_lobby_timeout_tests.cpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/tests/match_lobby_timeout_tests.cpp)
- [tests/hosted_match.py](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/tests/hosted_match.py)
- [tests/local_facility_duel.py](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/tests/local_facility_duel.py)
- [tests/prediction_history_tests.cpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/tests/prediction_history_tests.cpp)
- [docs/recovery/PROGRESS.md#L1449-L1467](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/docs/recovery/PROGRESS.md#L1449-L1467)
- [cmake/novacore-revision.txt](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/cmake/novacore-revision.txt)
- [cmake/novacore-ui-revision.txt](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/cmake/novacore-ui-revision.txt)

---

<a name="kapitel-36"></a>

## 🖥️ Bereich 06 · SRV — Dedicated Server Technology

**Technische Bestandsanalyse und Zielarchitektur · 06.12.2026.**

> **🖥️ Bereich 06 · Dedicated Server Technology**
>
> Stand 06.12.2026 · Novacore-Scaffold ≠ Nemisis echter Host. 60 Hz und ein Match pro Prozess bleiben Baseline; Linux Release, Shutdown/Recovery, sichere Kapazität und Fleet sind neue offene Abnahmen. Keine Umdeutung von Headless CI in Production-Reife.

- **SRV-Arbeitspakete (eigener Bereich)** · 18
- **Entwicklungsphasen gesamt** · 13
- **Prüfrisiken gesamt** · 20
- **Neue Regressionen** · 28
- **Neue Abnahmen** · offen

- **Neue Novacore SRV Tasks (0/18, Status-Snapshot)** · 0 %

### 🧱 Ist-Architektur und Zielgrenzen

`novacore_server` ist ein eigenständiges Entry Point, aber noch kein vollständiger Match Host. `DedicatedServerApp::onFixedTick()` ruft `ServerWorld::tick()` auf, das ausschließlich `tickCount_` erhöht. `ServerConfig` enthält tickHz, port, maxPlayers, NetworkRate und listenServer, keine tatsächliche Host-Simulation. Der echte Host liegt in Nemisis (`nemisis_match_server` → `runMatchCommandLine` → `runFacilityMatchServer` → `HostedRound::run` → `advanceMatch`). Beide Game-Consumer nutzen die gemeinsame statische `nemisis_match`-Bibliothek; die lokale PrivateMatch- und Prediction-Simulation bleiben kompatibel.

> **Leitentscheidung · Evolution statt Rewrite**
>
> Den funktionierenden Nemisis-Host zuerst instrumentieren, dann begrenzte Verantwortlichkeiten mechanisch extrahieren. Novacore erhält eine generische Dedicated Runtime; Nemisis behält Match Modes, Score, Spawn- und Reconnect-Policy. NET bleibt Owner für Transport, Command Scheduling, ACKs und Replication. Kein zweiter Character Motor, keine zweite Cooking-Pipeline.

- **Simulation Runtime** · autoritative Fixed Ticks und deterministische Systemphasen
- **Dedicated Host Runtime** · Startup, Scheduler, MatchScope, Health, Stop/Drain, Results
- **Control Plane** · spätere Allocation, Regionen, Identity/Party/Matchmaking; nicht im Tick

### ⏱️ Zeitvertrag, Server Scheduler und Überlast

`Application::run` ist frameorientiert, begrenzt deltaSeconds auf 0,25 s und verarbeitet akkumulierte Fixed Steps. Engine-Sample überschreibt `isHeadless()` nicht; `yield()` statt Headless Sleep. `maxFrames=120` zählt keine 120 bestätigten Ticks. Korrektur des Scaffolds unabhängig vom Nemisis-Host. In Nemisis gilt `stepTime=nanoseconds(1'000'000'000/60)`, absolute `sleep_until(next)`-Deadlines. Pro Loop maximal 128 Datagramme, Peer Timeouts, Ready Barrier, maximal ein Matchtick, Broadcast, Stats, nächste Deadline. Wenn `next < start - 4*stepTime`, setzt der Code `next=start`; das verwirft Zeitrückstand, nicht autoritative Ticks. Matchzeit schreitet nur mit tatsächlich ausgeführten Ticks fort.

**Zeitdomänen:** scheduledStart, actualStart, completion, monotone Wall Time und SimulationTime. `work=completion-actualStart`, `lateness=max(0,actualStart-scheduledStart)`, Deadline Miss wenn completion nach vereinbarter Deadline liegt. CPU time separat aus Prozess-/Thread-Zählern. Eine kurze Work Time garantiert keine pünktliche Ausführung. Rebase Count, Rebase Duration, Catch-up Count, tatsächliche Matchdauer, Sleep Overshoot, Queue Age und CPU Throttling erfassen. Rundungsfehler der rationalen Tickperiode begrenzen. Fake Clock für Unit-Tests, echte monotone Clock für Betrieb. Keine Nutzung der veränderbaren Systemuhr für Ticks.

```cpp
// Zielvertrag, kein vorhandener Header.
struct ServerTickContext {
    uint64_t simulationTick;
    double fixedDeltaSeconds;
    MonotonicTime scheduledStart;
    MonotonicTime actualStart;
    MatchInstanceId match;
    WorldRevision worldRevision;
};
class IServerSimulation {
public:
    virtual ~IServerSimulation() = default;
    virtual StartupResult initialize() = 0;
    virtual void simulate(const ServerTickContext&) = 0;
    virtual MatchHealth health() const = 0;
    virtual void shutdown() = 0;
};
```

- **On Schedule** · genau einen vorgesehenen Fixed Tick ausführen
- **Slightly Late** · bounded Catch-up anhand gemeinsamer Deadlines
- **Transient Overload** · nichtkritische Diagnostics/Replication-Qualität begrenzen
- **Persistent Overload** · Health degraded, keine neue Allocation
- **Severe Stall** · explizite Recovery-/Abort-Policy mit Trace; kein heimlicher dt-Wechsel

**Timing Profile:** tickRate, snapshotRate, respawnDelay, maximumRewind, scheduler policy, physics profile, movement profile, protocol/schema. Authoring in Sekunden; quantisierte Tickwerte mit expliziter Rundung. Der aktuelle 60-Hz-Vertrag steckt in Host, MatchRules, CLI-Duration, Respawn (90 Ticks = 1,5 s), Rewind (12 = 200 ms), Codec Counter Bounds und Playback/Animation. Bei 128 Hz ergäben dieselben Zähler 0,703 s bzw. 93,75 ms. Nicht nur `stepTime` ändern! 60 Hz ist Baseline; 90/120/128 sind getrennte Testprofile. NET-Timing und PHY-Substeps bleiben gemeinsame Schnittstellen.

| Rate | Tickbudget | Reserve gegenüber historischem 7,4 ms P99 (nur Vergleich) |
| --- | ---: | ---: |
| 60 Hz | 16,67 ms | 9,27 ms |
| 90 Hz | 11,11 ms | 3,71 ms |
| 120 Hz | 8,33 ms | 0,93 ms |
| 128 Hz | 7,81 ms | 0,41 ms |

Die tatsächliche Arbeit ändert sich bei neuer Rate. Kein P99 einzelner Subsysteme addieren und als Gesamt-P99 ausgeben. Initialer 60-Hz-Planungswert: Gesamt-Work P99 ≤8 ms, Start-Lateness P99 ≤1 ms, Deadline-Miss-Rate <0,1 %. Keine heutigen Messergebnisse oder universellen SLA.

### 🌍 Autoritative World und Systemgraph

Heute: `MatchFrame` mit Rules, LayoutFingerprint, array<Duelist,12>, Scores, Tick, Remaining, Phase, Interrupted; Duelist enthält Motion, View, Health, aktive und holstered Equipment States, ACK, Score, Respawn, Hit Counter und spawnTick. Kompakte Player-Daten erhalten, kein ECS-Zwang für den 12-Slot-Kern. Zusätzliche Entities (kinematische Plattformen, Dynamic Bodies, Trigger, Objectives, Ability Entities) benötigen stabile generative Identitäten. PHY/NET/MOV liefern die kanonischen State-/Event-/History-Verträge.

- **Begin Tick** · validierte Commands und World Revision übernehmen
- **Kinematic Preparation** · Start-/Target-Pose und Support vorbereiten
- **Desired Motion** · Input und Ability Policy aus MOV
- **Character Collision** · PHY bestätigt zulässige Bewegung
- **Dynamics** · autoritative Rigid-Body-Schritte gemäß PHY-Policy
- **Gameplay** · bestätigte Interaktionen und Matchregeln
- **Pose & History** · CPU Gameplay Pose und read-only Query Context
- **Resolve & Commit** · NET-Gleichzeitigkeit, einmaliger Event Commit
- **Publish** · immutable Replication-/Diagnostics Snapshot

Die endgültige Reihenfolge für Character/Dynamics ist abhängig von PHY-Authority. Eindeutiger Mutation Owner; Worker lesen immutable Daten oder schreiben private Ergebnisse. ECS `World::getComponent<T>()` (non-const) ruft `store<T>()` auf, kann dabei einen Store erzeugen. Das ist keine sichere parallele Read-API. Bereich Core/ECS später zuständig für Datenlayout, Scheduler, Access-Verträge. SRV integriert sie, implementiert nicht konkurrierende ECS/Jobs. `advanceMatch` für Private/Dedicated und Prediction erhalten; mechanische Extraktion vor Verhaltensänderung.

### 🗄️ Ressourcen und Match Isolation

`runFacilityMatchServer` konstruiert `std::map<MatchMap, MatchArena>` für alle Rotation-Maps vor Socket-Bind; Arena besitzt World, Collision, motor_, Gameplay-Definitionen und mutable Rewind History. HostedRound leert History beim Start. Seriell korrekt. Bei parallel laufenden Instanzen derselben Map muss jede Instanz mutable Daten exklusiv besitzen.

```cpp
// Zielvertrag; Shape-/Asset-/Entity-Handles aus AST/PHY/NET.
struct MatchInstance {
    MatchInstanceId id;
    MatchSimulationManifest manifest;
    MapAssetLease map;
    SimulationWorld world;
    MatchClock clock;
    CommandInbox commands;
    HistoricalWorld history;
    MatchEventBuffer events;
};
```

Shared immutable: Cooked Collision Shapes, BVH, Surface Types, Spawn Definitions, Gameplay Assets; per Match: Body Transforms, Player States, Timers, History, Events, Peer/Command queues, Score. AST leases bis letzte History-Nutzung halten. Aktuelles Match vollständig pinnen; nächste Map optional Warm Cache; weitere Map Metadata validieren; Cache nur nach Budget und sicherer Lebensdauer freigeben. Kein Eviction autoritativer Collision aufgrund von Texture Residency.

- **Player Array** · 12
- **Challenges** · 64, 3 s Ablauf
- **Input Receive Window** · 120 je Peer; bis 1440 Commands nominell bei 12 Peers
- **History Ring** · 13 Frames
- **Stats Histogram** · 1000 Buckets à 100 µs
- **Rotation CLI** · bis 64 Einträge; vier Map-Typen im Code

Heutige `std::map<uint64_t,MatchInput>` hat Node-Allokationen; NET-01 besitzt den kanonischen bounded Command Buffer. SRV misst Allocation Counts, Peak Memory und queue high-water. Speicherklassen: Persistent, Match Arena, Tick Scratch, Worker Scratch, Packet Pool, immutable Assets. Getrennte Bytebudgets für Collision/Map, Simulation, Physics Scratch, History, Replication Baselines, Event Buffer, Logging und Plattform. RSS/PSS, Peak, Allocator/Scratch High-Water, Threads/Handles/Cache nach jedem Match messen. Kein erfundener RAM-Wert.

### 🧵 Jobs, CPU und Lastmodell

Aktuell serieller Host: Receive → Simulation → Encoding → Send. Vorteil deterministische Ordnung. Erst immutable Snapshots, dann Encoding-Workers bei belegtem Nutzen, historische read-only Queries, CPU Gameplay-Pose, Jolt Jobs via PHY und zentraler Core Scheduler. Kein unkoordinierter Zugriff auf mutable ECS, keine unabhängigen riesigen Thread Pools. Deterministische Commit-Reihenfolge, per-worker Scratch, Job Wait/Completion und CPU-Gesamtzeit messen. Single Writer bleibt Owner der autoritativen World. Shared CPU Pools, Cache-Lokalität und physische Kerne/SMT getrennt bewerten. OS Default vs. Affinity, SMT, CPU quotas, Worker Placement vergleichen.

**Kapazitätsrechnung (nur Modell):** Kernäquivalente pro Match = mittlere CPU-ms pro Tick × Tickrate / 1000. Bei angenommenen 3 ms × 60 = 0,18, nicht historisch gemessen. 8 verfügbare Kernäquivalente × 0,65 / 0,18 ≈ 28 theoretische Matches; 16 GiB ×0,8 / 0,25 GiB ≈51 theoretische RAM-Limit-Matches. Diese Beispiele sind KEINE sichere Hosting-Angabe: gleichzeitige Deadlines, CPU-Steal, Cache, Bandbreite, tatsächliche Worker und Memory Peaks reduzieren mögliche Dichte. Nicht aus 7,4 ms P99 auf mittlere CPU schließen. 1/2/4/8 Prozesse mit getrennten Clients und definiertem Workload auf Release-Hardware wiederholt prüfen; sichere Laststufe minus Reserve dokumentieren.

Linux: Timerlat/OS Scheduling Trace für Wake-up-Latenz und cgroup-v2 CPU-/Memory-Events für Throttling/Pressure; kein festes CPU-Pinning ohne A/B-Evidenz. Bare Metal/Dedicated-vCPU vs. Shared VPS nach realer Tick-Latenz vergleichen, nicht Anbieterpreise erfinden.

### 🧩 Headless Target- und ABI-Vertrag

`novacore_engine` ist ein statisches Sammel-Target mit subsystemweisen target_sources. SDL/Vulkan OFF erlaubt dependency-light Builds. Das ist kein Beweis, dass Renderer-Objektdateien im finalen Server geladen werden; tatsächliche Link Map und Abhängigkeiten prüfen. `nemisis_match` enthält unter anderem `PlayerCameraRig.cpp`, weil Gameplay Eye Position benötigt wird. Eye/View Geometry als CPU-only API herauslösen; FOV, Roll, Bob, IK/Render-Presentation bleiben Client. Gameplay Pose und Hitbox Rig aus NET/AST/Animation im Server behalten, unabhängig von GPU Skinning. Kompatible `Novacore::Engine`-Fassade erhalten; kleine Core, Net, Physics, Simulation/World, ServerRuntime und Presentation Targets erst bei tatsächlicher Verantwortlichkeit. Jolt optional CPU-only; FP/ABI-/SDK-Consumer-Vertrag testen.

- [ ] Tatsächliche Link Map und Runtime Libraries prüfen
- [ ] Keine SDL Window, Vulkan, GPU Skinning oder UI-/Audio Playback Pflicht im Server
- [ ] Gameplay Eye Geometry und CPU Gameplay Pose erhalten
- [ ] Bestehende Client-, Studio-, Sandbox- und Installed-SDK-Consumer regressieren

### 🩺 Health, Stop, Logs und Results

Health unterscheidet Process Liveness, Simulation Progress, Startup Health, Allocation Readiness, Match Health, Degraded, Draining und Dependency Health. Spieler-Ready ist nicht Server-Ready. `MATCH_LISTEN` erfolgt nach Map-Validation/Bind; später Readiness erst bei vollständig validierter Closure. Watchdog an tatsächlichen Tick-/Runtime-Fortschritt binden, nicht nur an einen Monitoring Thread. Management getrennt, authentifiziert und protokolliert; Production akzeptiert keine beliebigen Development-Debug-Operationen.

Logger nutzt Mutex/`std::cout`; direkte Host-Logs/`std::endl` können blockieren. Strukturierte Records mit Build, Match ID, Epoch, Tick, Reason, Correlation ID, Schwere und redigierten Daten. Bounded Telemetry Queue, Sampling, Drop Counter, aggregierbare Histogramme; finalisiertes Result separat zuverlässig persistieren. `RoundStats` misst Playing-Work, `snapshot_bytes/datagrams` zählen Send-Aufrufversuche. NET Send Status trennt Socket Accepted, Transport Delivered, Application Applied, Dropped und Superseded. Nicht durchschnittliche Perzentile als Flotten-P99 verwenden.

- **Stop requested** · neue Allocations blockieren
- **Drain** · aktive Matches nach genehmigter Policy abschließen oder begründet abbrechen
- **Finalize** · immutable Result und Endgrund erzeugen
- **Flush** · begrenzte Outbox/Telemetry-Übergabe, kontrollierte Deadline
- **Join & Shutdown** · Worker zuerst stoppen/joinen, dann World/History/Assets/Sockets freigeben

`Application::requestStop()` schreibt derzeit bool; bei Cross-thread-/Signal-Nutzung explizit threadsicher machen. Signal Handler nur sichere Stop-Anforderung weitergeben, keine komplexe Bereinigung/Logging. Crash ist nicht Graceful Shutdown: Supervisor erkennt Exit und ersetzt Prozess; nicht finalisiertes Match als Infrastrukturabbruch erfassen, finalisiertes Result idempotent fortsetzen. Nahtloses Live-Failover/Checkpoint-Recovery zunächst Research; keine Zusage ohne vollständige Physics-/Movement-/History-State-Parität.

### 🗂️ Ziel-Source-Struktur (nur geplante Verantwortlichkeiten)

```text
engine/src/server/
  runtime/ DedicatedRuntime.cpp, ServerStartup.cpp, ServerShutdown.cpp, ServerHealth.cpp
  scheduling/ FixedTickScheduler.cpp, TickDeadline.cpp, OverloadPolicy.cpp
  simulation/ SimulationWorld.cpp, SimulationPhases.cpp, SimulationSnapshot.cpp
  match/ MatchInstance.cpp, MatchLifecycle.cpp, MatchClock.cpp
  resources/ ServerAssetLoader.cpp, MatchResourceScope.cpp, GameplayManifest.cpp
  diagnostics/ ServerMetrics.cpp, TickProfiler.cpp, ServerTrace.cpp
engine/src/net/ … bestehende NET-Architektur
```

Keine leeren Dateien auf Vorrat; generische API + realer Consumer pro Slice. Keine automatische Änderung an Pins, CMake oder Repositories durch diese Planung.

---

### 📊 Historischer Benchmark (22.11.2026) · keine neue Messung

Repository-Dokumentation `docs/recovery/PROGRESS.md#L1447-L1472`: Windows 11 / Ryzen 5 5500 / MSVC Release, Dev Range, 12 lokale geskriptete Clients, 1200 Ticks. Host-Work inklusive Network I/O, ohne geplantes Sleep; nicht unabhängiger WAN- oder Produktionsserver. Damaliger Transport-Pin `413f73997f6f498a6793fb999a104bd39f49c515` (Engine PR #33) laut Dokumentation. Keine heutige Hardware-Kapazitätsaussage.

- **Tick Work P50** · 0,6 ms
- **Tick Work P95** · 3,0 ms
- **Tick Work P99** · 7,4 ms
- **Max Work** · 36,406 ms
- **Über 16,67 ms** · 7 / 1200 (ca. 0,58 %)
- **Snapshot Payload pro Client** · 29.443 B/s
- **Max Datagram** · 982 B

P99 nutzt rund 44,4 % des 60-Hz-Budgets. Historische Work Time ist nicht CPU-Zeit, Startlatenz oder echte Deadline-Miss-Rate. 29.443 B/s pro Client sind ~235,5 kbit/s Payload; zwölf Clients ~2,83 Mbit/s ohne IP/UDP/Transport-Overhead. NET-P01 bleibt kanonischer Wiederholungs-Benchmark; SRV ergänzt Clock-/CPU-/Memory-Metriken.

### 🧾 Verifizierter veröffentlichter CI-Stand · Audit 06.12.2026

- Engine main `b1d639714f68d0d472e1cf8e9c56786522a390ef` · [Headless CI 47498348281](https://github.com/YoungJibbit95/Novacore-Engine/actions/runs/47498348281) · 05.12.2026: Ubuntu Clang 22/22 + installierter SDK Consumer 1/1; Windows MSVC Run erfolgreich, Anzahl nicht separat aus Log entnommen. Optionale Jolt- und Ozz-CI-Läufe ebenfalls erfolgreich (Run IDs 47498348271 und 47498348277, jeweiliger Scope).
- Game main `2abcee7e51987c221c7bb60c9b6f2874d54ce116` · [Headless CI 47352905805](https://github.com/YoungJibbit95/Nemisis/actions/runs/47352905805) · 04.12.2026: Ubuntu Clang 59/59, Windows MSVC 59/59. `nemisis_local_facility_duel` 3,83 s / 3,89 s; `nemisis_hosted_match` 29,98 s / 31,32 s. Native UI Jobs grün im jeweiligen Scope.
- Beide Game-Pins (`cmake/novacore-revision.txt`, `cmake/novacore-ui-revision.txt`) = `4957f2de14a10a8a49c74bc18d77e3904e5375bf`. Game-CI testet diesen Engine-Consumer, NICHT automatisch Engine main. Keine Repin-/Merge-Aktion.
- [Native authored world roundtrip 47352905858](https://github.com/YoungJibbit95/Nemisis/actions/runs/47352905858) fehlgeschlagen: Job 145109749214, `RuntimeError: Editor exited before construction`. Kein nachgewiesener Dedicated-Server-Fehler; Studio/GPU-/Owner-Gate bleibt separat.

- **Game Ubuntu Headless** · 59/59 · belegt
- **Game Windows Headless** · 59/59 · belegt
- **Engine Ubuntu Headless** · 22/22 · belegt
- **Engine Ubuntu Installed SDK** · 1/1 · belegt
- **Linux Production Release** · offen
- **WAN / Dauerlast / Capacity** · offen

Nur vorhandene CI-Logs aus dem vorangegangenen Audit. Kein neuer Build, keine neue Lastmessung, keine Linux-Installation, keine Security- oder Desktop-Abnahme durch dieses Dokument.

---

### 🧭 Eigene native SRV-Aufgaben

- **SRV-00 · Deadline-, Tick- und Clock-Telemetrie definieren** · geplant
- **SRV-01 · Novacore Server-Scaffold als tickbasierten Headless Smoke korrigieren** · geplant
- **SRV-01 · Generische Dedicated Runtime mit Simulation Delegate entwickeln** · geplant
- **SRV-02 · Absoluten Fixed-Tick Scheduler mit bounded Catch-up entwickeln** · geplant
- **SRV-02 · Gemeinsames Simulation Timing Profile mit Sekunden-zu-Ticks-Vertrag** · geplant
- **SRV-03 · Isolierte MatchInstance und immutable Simulation Snapshots definieren** · geplant
- **SRV-04 · Process-, Match- und Session-Lifecycle mit validierten Transitionen trennen** · geplant
- **SRV-04 · Bounded Result Outbox und idempotente Übergabe vorbereiten** · geplant
- **SRV-05 · Engine Target-Abhängigkeiten und Server-only Build-Grenzen schneiden** · geplant
- **SRV-06 · Immutable Map Resource Cache und Warm-Load-Lifetime integrieren** · geplant
- **SRV-06 · Server Memory Scope, Allocator-Budgets und High-Water Telemetrie definieren** · geplant
- **SRV-07 · Single-writer Server Job- und Snapshot-Publish-Vertrag evaluieren** · geplant
- **SRV-08 · Server Health, Readiness und Simulation Liveness definieren** · geplant
- **SRV-08 · Structured Server Logs, bounded Exporter und aggregierbare Metriken anbinden** · geplant
- **SRV-08 · Stop-Token, Drain und RAII-Shutdown-Vertrag implementieren** · geplant
- **SRV-10 · Server Instance Inventory und Allocation Lifecycle entwerfen** · geplant
- **SRV-11 · Autoritativen Headless Replay Runner und Checkpoint-Contract entwickeln** · geplant
- **SRV-12 · Server Runtime-, Scheduler- und unabhängige SDK-/Package-Gates abnehmen** · geplant

↳ [ENG · P0 · SRV-00 · SRV-P01a · Deadline-, Tick- und Clock-Telemetrie definieren](../tasks/SRV.md#eng-5bb76e9b)
SRV-T03/T04/T05: Clock-Trace erklärt verspäteten Start auch bei kurzer Work Time; historische und neue Messwerte bleiben getrennt.

↳ [ENG · P0 · SRV-01 · SRV-P02a · Novacore Server-Scaffold als tickbasierten Headless Smoke korrigieren](../tasks/SRV.md#eng-a91d1c42)
SRV-T01/T02: nachweislich genau definierte Ticks, kein Renderer erforderlich, sauberer Exit; Scaffold bleibt Sample, bis echte Runtime angebunden ist.

↳ [ENG · P0 · SRV-01 · SRV-P02b · Generische Dedicated Runtime mit Simulation Delegate entwickeln](../tasks/SRV.md#eng-ecf5761f)
SRV-T01/T02/T06: Sample und echter Consumer ohne Renderframe-Abhängigkeit, reproduzierbarer Runtime-Lifecycle.

↳ [ENG · P0 · SRV-02 · SRV-P02c · Absoluten Fixed-Tick Scheduler mit bounded Catch-up entwickeln](../tasks/SRV.md#eng-8755321e)
SRV-T02–05: gleiche Fixed-Tick-Simulation bei injiziertem Jitter; begrenzter Catch-up und jede Zeitabweichung sichtbar.

↳ [ENG · P0 · SRV-02 · SRV-P07a · Gemeinsames Simulation Timing Profile mit Sekunden-zu-Ticks-Vertrag](../tasks/SRV.md#eng-6579f5ae)
SRV-T02/T06/T20: gleiche beabsichtigte Zeitdauern je Profil; Rate und Revisionsfingerprint geprüft.

↳ [ENG · P0 · SRV-03 · SRV-P06a · Isolierte MatchInstance und immutable Simulation Snapshots definieren](../tasks/SRV.md#eng-eaff4db6)
SRV-T12/T17/T22: keine Cross-Match-Mutation, alte History kann neue Instanz nicht beeinflussen.

↳ [ENG · P0 · SRV-04 · SRV-P03b · Process-, Match- und Session-Lifecycle mit validierten Transitionen trennen](../tasks/SRV.md#eng-446cbe16)
SRV-T08/T09/T12/T17: jeder Zustandswechsel nachvollziehbar; kein alter Round-State oder doppelter Start.

↳ [ENG · P1 · SRV-04 · SRV-P04d · Bounded Result Outbox und idempotente Übergabe vorbereiten](../tasks/SRV.md#eng-2ccbe5de)
SRV-T13/T14/T28: finalisierte Result Records nicht verloren oder doppelt logisch angewandt; konkrete Speichergrenzen dokumentieren.

↳ [ENG · P1 · SRV-05 · SRV-P05a · Engine Target-Abhängigkeiten und Server-only Build-Grenzen schneiden](../tasks/SRV.md#eng-3e317ec3)
SRV-T19/T20: nachweisbare Link-/Runtime-Isolation, keine API- oder Consumer-Regressions.

↳ [ENG · P1 · SRV-06 · SRV-P06d · Immutable Map Resource Cache und Warm-Load-Lifetime integrieren](../tasks/SRV.md#eng-1a12182e)
SRV-T07/T17/T22/T24: keine veralteten Shape Handles, keine Cross-Match-History, begrenzte Cache Residency.

↳ [ENG · P1 · SRV-06 · SRV-P08a · Server Memory Scope, Allocator-Budgets und High-Water Telemetrie definieren](../tasks/SRV.md#eng-612691ea)
SRV-T17/T23/T24: kein unerklärtes wachsendes Memory/Handle/Thread-Budget über wiederholte Matches.

↳ [ENG · P1 · SRV-07 · SRV-P08b · Single-writer Server Job- und Snapshot-Publish-Vertrag evaluieren](../tasks/SRV.md#eng-fede2200)
SRV-T20/T22/T23: messbarer Nutzen ohne Data Races, World-Mutation oder unkontrolliertes Scheduling; optionaler Fallback seriell.

↳ [ENG · P0 · SRV-08 · SRV-P03d · Server Health, Readiness und Simulation Liveness definieren](../tasks/SRV.md#eng-a324c1a7)
SRV-T05/T07/T16/T27: kein falsch gesunder Host bei blockierter Simulation; Readiness und Spieler-Ready getrennt.

↳ [ENG · P1 · SRV-08 · SRV-P08d · Structured Server Logs, bounded Exporter und aggregierbare Metriken anbinden](../tasks/SRV.md#eng-41304189)
SRV-T23/T27: Telemetry-Fehler blockieren nicht unkontrolliert den Tick; bestehende MATCH_STATS weiterhin lesbar.

↳ [ENG · P0 · SRV-08 · SRV-P03e · Stop-Token, Drain und RAII-Shutdown-Vertrag implementieren](../tasks/SRV.md#eng-cbdaae7b)
SRV-T15/T16/T17: vorhersehbare Exit-Gründe, keine referenzierten Ressourcen nach Freigabe und kein verlorener finalisierter Zustand im definierten Graceful-Pfad.

↳ [ENG · P2 · SRV-10 · SRV-P10a · Server Instance Inventory und Allocation Lifecycle entwerfen](../tasks/SRV.md#eng-ac601b83)
SRV-T26: keine doppelte Zuteilung; Build/Region/Manifest/Capacity kompatibel; noch kein produktiver Fleet-Betrieb.

↳ [ENG · P1 · SRV-11 · SRV-P09b · Autoritativen Headless Replay Runner und Checkpoint-Contract entwickeln](../tasks/SRV.md#eng-4d679af2)
SRV-T12/T17/T20/T24: nachvollziehbarer autoritativer Replay mit identischem Ergebnis innerhalb definierter Parity-Grenzen.

↳ [ENG · P0 · SRV-12 · SRV-P05g · Server Runtime-, Scheduler- und unabhängige SDK-/Package-Gates abnehmen](../tasks/SRV.md#eng-e6e28aaf)
G1–G5 erfüllt im vereinbarten Scope; kein automatischer Repin, Merge oder Production-Status.

---

### 🔗 Kanonische Consumer-Abhängigkeiten

↳ [HQ · P0 · Revisionsregister vor Consumer-Test aktualisieren](../../INTEGRATION.md#hq-3d61414d)
Gemeinsame kanonische Aufgabe; SRV ergänzt den Server-Consumer und dessen Abnahme, kein neues Konkurrenzsystem.

↳ [NEM · P0 · Reproduzierbaren vollständigen Match-Test erstellen/prüfen](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/BASE.md#nem-7893fa02)
Gemeinsame kanonische Aufgabe; SRV ergänzt den Server-Consumer und dessen Abnahme, kein neues Konkurrenzsystem.

↳ [ENG · P1 · AST-05 · Collision-/Surface-Cook-Vertrag für Render, Physics und Server](../tasks/AST.md#eng-24e48618)
Gemeinsame kanonische Aufgabe; SRV ergänzt den Server-Consumer und dessen Abnahme, kein neues Konkurrenzsystem.

↳ [ENG · P0 · AST-06 · Versionierte Asset-Packages und Client-/Server-Closure pilotieren](../tasks/AST.md#eng-adb82a30)
Gemeinsame kanonische Aufgabe; SRV ergänzt den Server-Consumer und dessen Abnahme, kein neues Konkurrenzsystem.

↳ [ENG · P0 · AST-07 · Typisierte Asset Handles, Revisionen und CPU-Leases entwickeln](../tasks/AST.md#eng-dd651d0b)
Gemeinsame kanonische Aufgabe; SRV ergänzt den Server-Consumer und dessen Abnahme, kein neues Konkurrenzsystem.

↳ [ENG · P0 · AST-10 · Content-Produktionsgates, Clean Checkout und Stress-Matrix abnehmen](../tasks/AST.md#eng-6fbcbb19)
Gemeinsame kanonische Aufgabe; SRV ergänzt den Server-Consumer und dessen Abnahme, kein neues Konkurrenzsystem.

↳ [ENG · P0 · PHY-00 · Query- und Tick-Kosten im echten KCC/6v6 messen](../tasks/PHY.md#eng-16e1c113)
Gemeinsame kanonische Aufgabe; SRV ergänzt den Server-Consumer und dessen Abnahme, kein neues Konkurrenzsystem.

↳ [ENG · P1 · PHY-08 · PHY-P09 · Thread-sichere Jolt Contact Capture und Job-System-Integration](../tasks/PHY.md#eng-ad0bb793)
Gemeinsame kanonische Aufgabe; SRV ergänzt den Server-Consumer und dessen Abnahme, kein neues Konkurrenzsystem.

↳ [ENG · P1 · PHY-08 · Fixed-Tick-, Substep- und Physics-Snapshot-Scheduler evaluieren](../tasks/PHY.md#eng-1986e358)
Gemeinsame kanonische Aufgabe; SRV ergänzt den Server-Consumer und dessen Abnahme, kein neues Konkurrenzsystem.

↳ [ENG · P0 · PHY-09 · Canonical Physics State, deterministische Hashes und historische Query-Snapshots](../tasks/PHY.md#eng-146543f4)
Gemeinsame kanonische Aufgabe; SRV ergänzt den Server-Consumer und dessen Abnahme, kein neues Konkurrenzsystem.

↳ [ENG · P1 · PHY-10 · PHY-P10a · Cooked Collision Shapes laden und World/Server anbinden](../tasks/PHY.md#eng-f1fec137)
Gemeinsame kanonische Aufgabe; SRV ergänzt den Server-Consumer und dessen Abnahme, kein neues Konkurrenzsystem.

↳ [ENG · P0 · PHY-11 · Physics Production Acceptance und Server-/Movement-/SDK-Gates abnehmen](../tasks/PHY.md#eng-4082939a)
Gemeinsame kanonische Aufgabe; SRV ergänzt den Server-Consumer und dessen Abnahme, kein neues Konkurrenzsystem.

↳ [ENG · P0 · MOV-09 · MOV-P07a · Versioniertes, validiertes Movement Profile Asset definieren](../tasks/MOV.md#eng-baf0d5d9)
Gemeinsame kanonische Aufgabe; SRV ergänzt den Server-Consumer und dessen Abnahme, kein neues Konkurrenzsystem.

↳ [NEM · P0 · MOV-09 · MOV-P07b · Gemeinsame Training-/Match-Profile und Compatibility Gate anbinden](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/MOV.md#nem-7f40aa9a)
Gemeinsame kanonische Aufgabe; SRV ergänzt den Server-Consumer und dessen Abnahme, kein neues Konkurrenzsystem.

↳ [ENG · P0 · NET-00 · NET-P01 · Packet-/Command-/Snapshot-Trace und Network-Metriken etablieren](../tasks/NET.md#eng-74e479b8)
Gemeinsame kanonische Aufgabe; SRV ergänzt den Server-Consumer und dessen Abnahme, kein neues Konkurrenzsystem.

↳ [NEM · P0 · NET-00 · NET-P01 · Historische 6v6-Baseline mit heutiger Revision wiederholen](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/NET.md#nem-801e51af)
Gemeinsame kanonische Aufgabe; SRV ergänzt den Server-Consumer und dessen Abnahme, kein neues Konkurrenzsystem.

↳ [ENG · P0 · NET-01 · NET-P02a · Command Sequence, Target Tick und Deadline-Vertrag](../tasks/NET.md#eng-412261b0)
Gemeinsame kanonische Aufgabe; SRV ergänzt den Server-Consumer und dessen Abnahme, kein neues Konkurrenzsystem.

↳ [ENG · P0 · NET-02 · Datagram-Socket Status, Payload Budget und begrenzte Receive-Batches härten](../tasks/NET.md#eng-6ee955f2)
Gemeinsame kanonische Aufgabe; SRV ergänzt den Server-Consumer und dessen Abnahme, kein neues Konkurrenzsystem.

↳ [ENG · P1 · NET-03 · Geschützte Session-, Connection- und Epoch-Verträge integrieren](../tasks/NET.md#eng-19ca9db9)
Gemeinsame kanonische Aufgabe; SRV ergänzt den Server-Consumer und dessen Abnahme, kein neues Konkurrenzsystem.

↳ [NEM · P0 · NET-03 · Match Compatibility Manifest und Ready-/Lifecycle-Integration](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/NET.md#nem-5f802b07)
Gemeinsame kanonische Aufgabe; SRV ergänzt den Server-Consumer und dessen Abnahme, kein neues Konkurrenzsystem.

↳ [NEM · P1 · NET-05 · Autoritative Gameplay Event IDs und Prediction-/Feedback-Dedup integrieren](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/NET.md#nem-281b54ec)
Gemeinsame kanonische Aufgabe; SRV ergänzt den Server-Consumer und dessen Abnahme, kein neues Konkurrenzsystem.

↳ [NEM · P1 · NET-10 · NET-P09 · Gameplay-Hitbox-Rig/Gameplay-Pose als Match-Consumer integrieren](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/NET.md#nem-62c563a0)
Gemeinsame kanonische Aufgabe; SRV ergänzt den Server-Consumer und dessen Abnahme, kein neues Konkurrenzsystem.

↳ [NEM · P0 · NET-10 · Simultaneous Gameplay Resolution als explizite Match-Regel definieren](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/NET.md#nem-3202f4a6)
Gemeinsame kanonische Aufgabe; SRV ergänzt den Server-Consumer und dessen Abnahme, kein neues Konkurrenzsystem.

↳ [ENG · P0 · NET-12 · NET-P10c · Transport-/Replication-/History-Contract Acceptance](../tasks/NET.md#eng-4214c5aa)
Gemeinsame kanonische Aufgabe; SRV ergänzt den Server-Consumer und dessen Abnahme, kein neues Konkurrenzsystem.

↳ [NEM · P0 · NET-12 · NET-P10d · Match/WAN/Fairness- und Langzeit-Abnahme durchführen](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/NET.md#nem-ab36ad4a)
Gemeinsame kanonische Aufgabe; SRV ergänzt den Server-Consumer und dessen Abnahme, kein neues Konkurrenzsystem.

**Quellen:**
- [server/src/main.cpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/server/src/main.cpp)
- [engine/src/net/Server.cpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/net/Server.cpp)
- [engine/include/novacore/net/Server.hpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/include/novacore/net/Server.hpp)
- [engine/include/novacore/core/Application.hpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/include/novacore/core/Application.hpp)
- [engine/src/core/Application.cpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/core/Application.cpp)
- [engine/src/core/FixedStep.cpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/core/FixedStep.cpp)
- [engine/src/core/Log.cpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/core/Log.cpp)
- [engine/include/novacore/ecs/World.hpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/include/novacore/ecs/World.hpp)
- [CMakeLists.txt](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/CMakeLists.txt)
- [CMakePresets.json](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/CMakePresets.json)
- [cmake/NovacoreConfig.cmake.in](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/cmake/NovacoreConfig.cmake.in)
- [cmake/Physics.cmake](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/cmake/Physics.cmake)
- [.github/workflows/ci.yml](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/.github/workflows/ci.yml)
- [game/src/net/MatchServerMain.cpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/net/MatchServerMain.cpp)
- [game/src/net/MatchCommandLine.cpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/net/MatchCommandLine.cpp)
- [game/src/net/FacilityMatch.cpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/net/FacilityMatch.cpp)
- [game/src/net/MatchSimulation.cpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/net/MatchSimulation.cpp)
- [game/src/net/MatchRules.cpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/net/MatchRules.cpp)
- [game/include/nemisis/net/MatchRules.hpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/include/nemisis/net/MatchRules.hpp)
- [game/include/nemisis/net/FacilityMatch.hpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/include/nemisis/net/FacilityMatch.hpp)
- [game/src/net/FacilityMatchClient.cpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/net/FacilityMatchClient.cpp)
- [game/src/net/FacilityMatchCodec.cpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/net/FacilityMatchCodec.cpp)
- [game/include/nemisis/net/RemoteMatchPlayback.hpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/include/nemisis/net/RemoteMatchPlayback.hpp)
- [game/src/net/GameAppMatch.cpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/net/GameAppMatch.cpp)
- [game/src/GameApp.cpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/GameApp.cpp)
- [game/src/net/LoreMatchLayout.cpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/net/LoreMatchLayout.cpp)
- [game/src/dev/GreyboxWorld.cpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/dev/GreyboxWorld.cpp)
- [assets/maps/multiplayer/helion.match](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/assets/maps/multiplayer/helion.match)
- [assets/maps/multiplayer/nysa.match](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/assets/maps/multiplayer/nysa.match)
- [game/src/net/PrivateMatch.cpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/net/PrivateMatch.cpp)
- [game/src/net/LoreProfile.cpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/net/LoreProfile.cpp)
- [cmake/FacilityMatch.cmake](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/cmake/FacilityMatch.cmake)
- [CMakeLists.txt](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/CMakeLists.txt)
- [CMakePresets.json](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/CMakePresets.json)
- [cmake/StageRuntimeData.cmake](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/cmake/StageRuntimeData.cmake)
- [.github/workflows/ci.yml](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/.github/workflows/ci.yml)
- [docs/HOSTING.md](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/docs/HOSTING.md)
- [docs/recovery/ROADMAP.md](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/docs/recovery/ROADMAP.md)
- [docs/recovery/PROGRESS.md#L1447-L1472](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/docs/recovery/PROGRESS.md#L1447-L1472)
- [tests/hosted_match.py](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/tests/hosted_match.py)
- [tests/match_lobby_timeout_tests.cpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/tests/match_lobby_timeout_tests.cpp)
- [tools/match_test_network.py](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/tools/match_test_network.py)
- [tests/local_facility_duel.py](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/tests/local_facility_duel.py)
- [tests/match_rules_tests.cpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/tests/match_rules_tests.cpp)
- [tests/match_codec_tests.cpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/tests/match_codec_tests.cpp)
- [cmake/novacore-revision.txt](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/cmake/novacore-revision.txt)
- [cmake/novacore-ui-revision.txt](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/cmake/novacore-ui-revision.txt)

**SRV Keywords:** `dedicated-server` · `SRV` · `fixed-tick` · `headless` · `match-lifecycle` · `deployment` · `QA`

---

[Weiter zu Teil 2](Entwicklung-2.md)
