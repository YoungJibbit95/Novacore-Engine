# ⚙️ Engine Acceptance Lab

[Gemeinsame Integration](../../README.md) · [NovaCore Engine](../README.md) · [Nemisis](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/README.md) · [NovaCore Studio](../../studio/README.md)

Nexus-Export vom 12. Dezember 2026 · [Aktueller Abgleich](../../README.md)

Datierte Messwerte und Fortschrittsanzeigen gelten für den jeweiligen Quellstand. Die verlinkten Aufgaben enthalten die Voraussetzungen und Abnahmekriterien.

<!-- Nexus note dd1ef1e1-1615-5d44-b6ba-dd2cb9c95de6 · 2026-12-07T09:36:04.950Z -->

**Teil 1** · [Teil 2](Abnahme-2.md)

- [🧪 Contract- und SDK-Matrix](#kapitel-1)
- [🎨 Nysa Rendering-Benchmark](#kapitel-2)
- [🧰 GPU-Lifetime und Resize](#kapitel-3)
- [🎯 Renderer-Produktionsziel · Budget und Messplan](#kapitel-4)
- [🧪 Benchmark-Szenarien · reproduzierbare Map-Routen](#kapitel-5)
- [📦 Asset Acceptance Lab · AST-00 bis AST-10](#kapitel-6)
- [✍️ Messprotokoll](#kapitel-7)
- [🧪 PHY-00–11 · Physics Acceptance Lab](#kapitel-8)
- [🧪 MOV · Regression, Movement Lab & Acceptance](#kapitel-9)
- [📚 Quellen & Belege](#kapitel-10)
- [🧪 NET · QA, Network Laboratory und Regression Gates](#kapitel-11)
- [🧪 SRV · Dedicated Server QA & Acceptance · 06.12.2026](#kapitel-12)
- [🧪 ANM · Animation QA, Benchmarks & Acceptance · 06.12.2026](#kapitel-13)
- [🎮 Bereich 08 · Advanced Gameplay Framework](#kapitel-14)
- [🧪 GPL · Regression und Production Gates](#kapitel-15)
- [🧪 CORE-T01–T34 · Regressionen, Benchmarks und Production Gates](#kapitel-16)
- [🧪 WLD · QA, Regressionen und Production Gates](#kapitel-17)
- [🎧 AUD · QA, Regression & Production Gates](Abnahme-2.md#kapitel-18)
- [🧪 STU · QA, Regressionen und Production Gates · Novacore](Abnahme-2.md#kapitel-19)

> **🛠️ Fachanalyse 12 · STU ergänzt**
>
> 12/14 Fachbereiche analysiert und dokumentiert; kein Engine-Fertigstellungsgrad. Neuer STU-Abschnitt weiter unten. 45 neue native Tasks offen. Frühere Fachwidgets bleiben historische Momentaufnahmen.

> **🎧 Fachanalyse 11 · AUD ergänzt**
>
> 11/14 Fachbereiche analysiert und dokumentiert; kein Engine-Fertigstellungsgrad. Neuer AUD-Abschnitt weiter unten. 52 neue native Tasks offen; frühere Fachwidgets bleiben historische Momentaufnahmen.

> **🗺️ Fachanalyse 10 · WLD ergänzt**
>
> 10/14 Fachbereiche analysiert und dokumentiert; kein Engine-Fertigstellungsgrad. WLD-Abschnitt in dieser Note weiter unten. Alle neuen Tasks offen; frühere Fachwidgets bleiben historische Momentaufnahmen.

**Contracts, Parität, Rendering und Performance nachvollziehbar messen** · Stand **5. Dezember 2026**

- **Helion FPS-Ziel** · 165 FPS
- **Framebudget (Ziel)** · 6,06 ms
- **Historische #118 CTests** · 17/17 je Build

**Contracts**  **Headless ≠ GPU**

> **Zielwerte und reale Messungen trennen**
>
> 165 FPS bei 1080p bzw. 6,06 ms sind das Helion-Ziel. Die dokumentierten #118-Tests sind ein abgegrenzter historischer Nachweis, kein aktueller Gesamttest.

> **🌐 Fachanalyse 05 · NET jetzt dokumentiert**
>
> Neuer NET-Abschnitt weiter unten. 5 von 14 Bereichen analysiert und dokumentiert; kein Engine-Fertigstellungsgrad. Frühere RND-/AST-/PHY-/MOV-Statuswidgets sind historische Momentaufnahmen. Alle neuen NET-Aufgaben sind offen.

> **🎮 Fachanalyse 08 · GPL ergänzt**
>
> 8/14 Fachbereiche analysiert und dokumentiert. Kein Engine-Fertigstellungsgrad. Neuer GPL-Abschnitt weiter unten; alle neuen Aufgaben offen. Frühere Fachwidgets bleiben historische Momentaufnahmen.

---

<a name="kapitel-1"></a>

## 🧪 Contract- und SDK-Matrix

- **Headless:** Windows/MSVC und Ubuntu/Clang, Runtime/ECS, Asset Import, Animation, Physics/KCC, Networking. `ci-headless-windows` / `ci-headless-linux`; keine GPU-Abnahme.
- **Importer:** #118 Accessor-Parität: dokumentiert 17/17 Dependency-light CTests je Baseline/Kandidat (04.12), installierbares SDK, drei übereinstimmende GLTF_TRACE-Zeilen. Scene-Node-Matrix-Extraktion muss Decode-Layouts, Fehlerpfade und repräsentative Importdaten erhalten.
- **Physics:** feste Ticks, unterstützte/unsupported Kontakte, Plattform/Rampe, Sweeps, Tickbudget, Jolt-Lifecycle; deterministische Replays. Game-Consumer mit exakt demselben Pin.
- **Vulkan:** Resize/Recreation, Lifetime und Deferred Destruction; reale GPU oder Software-Vulkan eindeutig bezeichnen. Headless/Software-Vulkan ersetzt nicht physische Hardware-/Visuelle Akzeptanz.

- [ ] Engine Contract-Tests am exakten Stand
- [ ] Installiertes SDK + Consumer-Test

### 🧱 Physics / KCC

↳ [ENG · P1 · KCC/Jolt/Sandbox-Regression prüfen](../tasks/BASE.md#eng-bfb8e6c0)
Fixed-Tick-Replays, Support-Kontakte, Sweeps, Tickbudget, Jolt-Lifecycle und Consumer am exakten Pin; generic policy sauber von Nemisis-Movement abgrenzen.

---

<a name="kapitel-2"></a>

## 🎨 Nysa Rendering-Benchmark

Unveränderte Kamera, Nysa Tag/Nacht, Portal und Analyse-Station, Resolution, GPU, Backend, Szene, Shader und Revisionen festhalten. Gleiche Warm-up/Frameanzahl. Vorher/Nachher Draws, Indizes/Dreiecke, CPU-/GPU-Zeit, Median/P95, Allocations, Upload-Bytes und sichtbare Pixel-/Farbunterschiede.

- LOD: Near/Far, skalierte Instanzen, Übergänge; tatsächlich eingereichte Indizes.
- Culling: sichtbare Objekte erhalten; relevante Schattenwerfer im Lichtvolumen.
- PBR: authored Basisfarbe, texturierte/untexturierte Flächen, Material-Preview am gleichen Asset.
- Vergleichs-Ziel Helion 165 FPS bei 1080p (~6,06 ms), nicht als Ergebnis vorgeben.

> **Vergleichbarkeit**
>
> Nicht gleichzeitig unrelated Pipeline-Änderungen messen. Werte nur mit identischer Szene, Hardware, Auflösung und Sample-Methodik vergleichen.

- [ ] Nysa Tag/Nacht identische Kamera und Device
- [ ] LOD tatsächlich eingereichte Indizes
- [ ] Culling/Schatten und PBR-Farbe visuell belegt

### 📊 Baseline

↳ [ENG · P0 · Nysa Benchmark-Baseline erfassen](../tasks/BASE.md#eng-e0ef80a2)
Nysa Tag/Nacht, Portal und Analyse-Station, exakt gleiche Hardware/Kamera/Resolution/Pin. Draws, Indizes, CPU/GPU Median/P95, Allocations/Bytes und Screenshot/Trace sichern.

Renderer-Audit: GPU/CPU Median, P95/P99, 1% lows, pass timestamps, queue depth, allocated/resident/peak bytes; exakt gleiche Nysa Tag/Nacht-Kamera und 1080p erfassen. Cold/Warm Cache und Streaming-Route separat erfassen; tatsächliche Treiber-/Hardware-/Build-/Preset-Daten sichern.

### 👁️ Sichtbarkeit & Material

↳ [ENG · P1 · LOD und Culling visuell/performancebezogen abnehmen](../tasks/BASE.md#eng-be0c88b2)
Near/Far-Indices, transformierte/scaled Instances, LOD-Übergänge, sichtbare Weltboxen und relevante Schattenwerfer prüfen. Alte Pixelvergleichslücke schließen.

Renderer-Audit: Projektion/FOV, 180°-Blickwechsel, Bounds/Skalierung, sichtbare Gegner und Offscreen Shadow Caster vergleichen. Bestehende LODs und Range-Culling als Referenz für RND-03.

↳ [ENG · P1 · PBR-/Licht-/Schatten-Vergleich erstellen](../tasks/BASE.md#eng-b8045f6e)
Am Nysa-Portal und der Analyse-Station Basisfarbe, Shadow/Light und Material-Preview am selben Asset vergleichen. Isoliert einen tatsächlich belegten Mangel vorschlagen.

Renderer-Audit: GGX/Smith/Schlick, Sky Specular IBL, Base Color, Normal-/MR-Maps, Shadow- und SDR-Bloom-Pfad als Baseline dokumentieren; tatsächlichen HDR/GI-/Reflection-Ausbau getrennt messen.

---

<a name="kapitel-3"></a>

## 🧰 GPU-Lifetime und Resize

- [ ] Resize/Lifetime und GPU-Counters dokumentiert

B3/B4: Resize/Recreation, Lifetime und Deferred Destruction prüfen. Messungen mit realer GPU oder eindeutig gekennzeichnetem Software-Vulkan dokumentieren.

---

<a name="kapitel-4"></a>

## 🎯 Renderer-Produktionsziel · Budget und Messplan

**Planungswerte**  **Physische GPU-Messung offen**

- **Competitive Ziel** · 165 echte FPS
- **Frame-Time** · 6,06 ms
- **Ziel GPU-Zeit** · 5,05 ms
- **P99-Gate (Vorschlag)** · ≤ 6,06 ms

### ⏱️ GPU-Zeitbudget (hypothetischer Rasterpfad)

| Pass | ms |
| --- | ---: |
| Skinning & Visibility | 0,30 |
| Depth & Hi-Z | 0,45 |
| Shadows | 0,75 |
| Opaque Geometry & Lighting | 1,55 |
| AO | 0,35 |
| Reflections & Environment | 0,45 |
| Transparency & Effects | 0,40 |
| AA & Upscale | 0,45 |
| Tonemap & UI | 0,25 |
| Transfer overhead | 0,10 |
| Summe Arbeit / Reserve | 5,05 / 1,01 |

Kein aktueller Messwert. CPU/GPU können sich überlappen; GPU Busy, CPU Render, Queueing und Präsentation separat messen. P99-Ziel ist strenger als 165 Durchschnitts-FPS. Kein Frame-Generation-Frame zählt als echter Frame. Volumetrics/RT müssen in ihre Profilbudgets passen oder reduziert/deaktiviert werden.

### 🖥️ Referenzhardware und Profile

| Profil | Ziel / Grafikpfad |
| --- | --- |
| Low / ältere oder integrierte GPU | 60-FPS-Option, reduzierte kosmetische Details |
| Performance · RTX 3060/RX 6600 ähnliche Klasse | 1080p 165-FPS-Ziel, 2–3 Cascades, Probes/Baked GI, Height Fog, SMAA/TAA |
| Balanced · RTX 4070/RX 7800 XT ähnliche Klasse | 1440p 165-FPS-Ziel, GTAO/SSR, Probes, 3–4 Cascades, Low Volumetrics |
| Ultra | Höhere LOD/Textures, High SSR/GTAO/Volumetrics; Ziel-FPS geräteabhängig |
| RT Ultra | Optionale Ray Queries/Hybrid Reflections/GI, niemals Pflicht für Gameplay |

Hardwareklassen sind Vorschläge, noch nicht als Mindestanforderungen festgelegt. Auf jedem Profil gleiche gameplayrelevante Silhouetten/Sichtblocker; nur rein kosmetische Details reduzieren.

---

<a name="kapitel-5"></a>

## 🧪 Benchmark-Szenarien · reproduzierbare Map-Routen

- Nysa Tag/Nacht · Portal und Analyse-Station
- Material Lab · roughness/metal/normal/HDR
- Geometry Stress · 1k/10k Instances, hohe LODs
- Industrial Facility · dichte Props und Shadow Caster
- Natural Environment · Terrain, Grass, Leaf Overdraw
- Water/Snow Lab · Pfützen, Eis, Refraction, Footprints
- Night Facility · Clustered Lighting, lokale Schatten
- Streaming Corridor · Cold/Warm, schnelle 180°-Drehungen
- Character Arena · 12 animierte Operator und Viewmodel
- Full Match · reale 6v6-Belastung als späteres Ziel

Historischer Helion-165-FPS-Zielwert, Nysa-Aufnahmen und dokumentierte 59,86 MiB Shared-Geometry-Ersparnis sind keine neuen Messungen. Für jede Route: exakte Revisionen/Build-Hash/Assets, GPU/CPU/Driver/OS, Vulkan Capability-Profil, Auflösung/Render Scale, Present Mode, Shader Warmup, Kamera/FOV/Simulationstick, Duration und Cold/Warm-Status festhalten. Gleiche Inputs für Baseline/Candidate. Offline CPU-/Software-Vulkan-Checks getrennt von tatsächlicher GPU-Abnahme.

### 📊 Messgrößen

- **Frame time** · Median, P95, P99, 1% low, Peak/Spikes, GPU busy, CPU Render/Submit/Present
- **Geometry** · Draw/Indirect Counts, sichtbare/ausgeblendete Dreiecke, LOD-Fehler, Overdraw
- **Memory** · Allocated vs resident, Peak je Heap/Typ, Fragmentierung, Staging, OOM
- **Streaming** · Read/Decode/Upload Bytes/s, Queue length, Waits, Evictions, Residency/Mips
- **Lighting** · Pass Timings, Shadow/Light Cluster Overflow, Cache Hit Rate, temporale Artefakte
- **Latency** · Frames in flight, queue depth, input sample bis present, ggf. externe Latenzmessung

### ✅ Feature- und Stress-Gates

- [ ] Headless/SDK und exakter Native-Consumer Build separat grün
- [ ] Khronos Synchronization Validation: Resize, Minimize, swapchain recreation, device loss, retirement
- [ ] Cold/Warm-Streaming: kein regulärer blocking upload wait, Memory/Queue begrenzt
- [ ] LOD/Culling: Kamera-Cuts, skalierte Meshes, Offscreen Shadow Caster und Gegner sichtbar
- [ ] HDR/PBR: Material Lab, Tag/Nacht, Probes, MASK in Color/Depth/Shadow
- [ ] Temporal: schnelle Bewegung, Viewmodel, dünne Geometrie, Reactive Mask, History Reset
- [ ] Vegetation/Rauch: konsistente gameplayrelevante Sichtbarkeit aller Presets
- [ ] Physische GPU: vollständige Trace-/Bild-/Frame-Time-Daten und P99-Zielbewertung
- [ ] Studio Save/Open/Play Map und Game-Consumer am exakten Pin geprüft
- [ ] Unabhängiger Review und Owner-Abnahme vor Produktionspin

↳ [ENG · P1 · RND-08 · Renderer-Produktionsgates und Hardware-Matrix abnehmen](../tasks/RND.md#eng-a0b24358)
Alle zugelassenen Quality Tiers im repräsentativen Match, kaltem/warmem Streaming und Langzeitstress. Frame Time median/P95/P99/1% low, CPU/GPU, VRAM, Draws, Transfers, Queueing; adaptive Qualität ohne unfairen Vorteil. RTX 3060/RX6600- und RTX4070/RX7800XT-Klassen als Planungsreferenz, tatsächliche Geräte erst festlegen. Kein 165-FPS-Versprechen ohne Daten.

---

<a name="kapitel-6"></a>

## 📦 Asset Acceptance Lab · AST-00 bis AST-10

**Abnahmeziel:** Content-Pipeline reproduzierbar, sicher begrenzt und für schnelle FPS nutzbar. Shared Nysa/RND-Benchmark statt zweiter Hardwaredefinition. Keine Tests in diesem Audit ausgeführt.

- **Frame Budget (165 FPS)** · 6,06 ms
- **Asset Main Thread P99 (Zielvorschlag)** · ≤ 0,25 ms
- **Sync File I/O im Match-Hot-Path (Ziel)** · 0
- **Fehlende T0 Match Assets vor Start (Ziel)** · 0

### 📊 QA-A · Baseline und Import Correctness

- [ ] Exakte Engine-/Game-SHAs, beide Pins, Tool-/Recipe-/Schema-Versionen, Asset Hashes und Gerät/OS erfassen.
- [ ] Cold/Warm OS Cache und DDC separat; Source/Cooked Size, Import/Decode/Cook Time, temporäre Bytes und Peak RAM protokollieren.
- [ ] Khronos Validator und vorhandene GLTF_TRACE-, Material-, Animation-, World-Surface- und SDK-Tests ausführen.
- [ ] Normal·Tangent, RH handedness, negative/nonuniform scale, skin/node matrices und marker transforms prüfen.
- [ ] Malformed GLB/accessors, checked offset/count/stride, NaN/Inf, sichere URI/Mount und short reads mit begrenzten Fixtures prüfen.
- [ ] Sanitizer/Fuzz-Run, Unsupported Required Extensions, FBX static/skinned/multi-take und failed-cook preservation dokumentieren.

Bestehende Testtargets aus `cmake/Tests.cmake`: `novacore_gltf_material_texture_tests`, `novacore_gltf_animation_import_tests`, `novacore_world_surface_tests`, `novacore_world_document_tests`, `novacore_world_json_tests`, `novacore_authored_collision_tests`, `novacore_animation_runtime_tests`. `NOVACORE_TEST_ASSET_COOKERS`, `NOVACORE_BUILD_FBX_INSPECTOR` und optional Ozz separat aktivieren; keine Aussage über aktuelle Ausführung. Build-/Testprofile dokumentieren, Headless ist keine GPU-Abnahme.

↳ [ENG · P0 · AST-00 · CPU-Import-, Cooker- und Asset-Baseline erfassen](../tasks/AST.md#eng-a0cc50c6)
AST-00 · Asset-Inventar/Import/Cache/RAM erfassen; bestehenden RND-00-Benchmark referenzieren.

↳ [ENG · P0 · AST-01 · AST-P02a · Checked Accessors und bounded File Reads](../tasks/AST.md#eng-e7594006)
AST-P02a · Bounds/Read-Sicherheit und Fuzz-Fixtures.

### 📐 QA-B · Geometry, Textures, Materials und Animation

- [ ] GLB mit 100 identischen Nodes und mehreren Material/Tiling-Varianten; eindeutige Vertex-/Index-Daten und CPU/GPU Bytes vergleichen.
- [ ] High-Poly, Mesh Simplification, UV/Material Seams, BLEND-Ordnung, LOD-/HLOD-Error und 16/32-bit Packing messen.
- [ ] Tangent-Space/Baked Normal-Map, linear/sRGB, Normal-Mip-Renormalization und Alpha Coverage visuell prüfen.
- [ ] Native BC/KTX2 und Basis-Transcode-Pfad gegen PNG/JPEG vergleichen; tatsächliche Mip/VRAM/Decode Bytes erfassen.
- [ ] Material Instance und Shader-Layout/Reflection; Physics Surface-ID bleibt bei rein visueller Variante unverändert.
- [ ] Skeleton/clip fingerprint, CubicSpline-Trajektorie, Hand/Finger/Socket- und RootMotion/Event-Fehler messen.

↳ [ENG · P0 · AST-02 · AST-P03 · Shared Geometry ohne Material-/Tiling-Kopien](../tasks/AST.md#eng-aff4cbc1)
AST-P03 · Dedup/Geometry-Identity-Benchmark mit Studio und Game.

↳ [ENG · P0 · RND-02 · Runtime-Chunks und komprimierte Texturen pilotieren](../tasks/RND.md#eng-9c01f91b)
Kanonischer RND-02-Pilot · KTX2/Chunk Runtime, Capability-Fallback und Bytebudget.

### 🗄️ QA-C · Registry, DDC, VFS und Package Contracts

- [ ] 10k/100k synthetische Records: Mount/lookup/tag/dependency build time, bytes und Duplicate/Hard Cycle/Soft Fallback.
- [ ] Cook-Key Repro, Cold/Warm Hit Rate, Änderung nur betroffener Outputs, parallel writer, partial/corrupt cache und Quota.
- [ ] 4–64 KiB Metadata, 64–256 KiB Geometry, 256 KiB–1 MiB Streams, 1–4 MiB sequential; read amplification/queue depth messen.
- [ ] Zstd/LZ4/uncompressed je Chunkklasse; stored/decoded bytes, throughput und peak RAM.
- [ ] Checked 64-bit ranges, unsupported versions/codecs, checksum und short reads; kein half-publish.
- [ ] Client/Server Closure: Server benötigt keine GPU-Texturen, Collision-/Gameplay-Hash bleibt bei visuellen Änderungen gleich.
- [ ] Clean Checkout und Package Patch/Rollback, keine DCC-Sources/Previews/unfreigegebenen Assets im Shipping.

↳ [ENG · P0 · AST-04 · Lokalen Derived Data Cache mit inkrementeller Invalidierung entwickeln](../tasks/AST.md#eng-f0e79a9a)
Inkrementelle Cooks und Mehrprozess-Cache prüfen.

↳ [ENG · P0 · AST-06 · Versionierte Asset-Packages und Client-/Server-Closure pilotieren](../tasks/AST.md#eng-adb82a30)
Versions-/Integrity- und Client/Server-Package-Gate.

### 🏃 QA-D · Runtime, Streaming, Memory Pressure und Latenz

| Szenario | Erfassen / erwartetes Verhalten |
| --- | --- |
| Dense Map | Viele geteilte Props, unterschiedliche Materialien, 2K/4K Texturen; Draws, unique bytes, CPU/GPU Peak |
| Fast Traversal | Feste Route durch Portale/Sektoren; P95/P99 ready latency, sichtbare Base-LODs, Framespikes |
| Rapid Rotation/Teleport | 180°-Wenden; konservative Preloads und kein missing gameplay-relevant object |
| Cancellation | A → B → A, Cancel während I/O/Decode/Upload; kein stale result oder Use-after-free |
| Memory Pressure | Reduziertes CPU-/GPU-Budget, Evictions/reloads, Hysterese; T0 immer verfügbar |
| Hot Reload | Texture/Mesh/Shader-Fehler, schnelle Folgeänderungen, laufende Reader/GPU; alte Revision erhalten |
| Long-running | Mapwechsel-/Match-Loop; resident/retiring bytes, Queue-Wachstum, Fehler und Leaks |

- [ ] Request→Read→Decode→Upload→Publish Latenzen P50/P95/P99 einzeln und zusammen erfassen.
- [ ] I/O/Decode/Upload MiB/s, queue depth, cache hit rate, dedup ratio, peak decoded/CPU/GPU bytes, evictions/reloads messen.
- [ ] Keine regulären synchronen File-Reads oder Einzel-Upload-Waits im Match-Hot-Path; Asset Main Thread gegen vorgeschlagenes P99-Budget bewerten.
- [ ] Match-critical T0 Collision/Hitbox/Items/Gegner-Basis vor Start nachweislich verfügbar; Rendering-LOD verändert Physics nicht.
- [ ] RND-00/08 CPU/GPU Frame Time, 1% lows, P95/P99 und Sichtbarkeit im selben Trace vergleichen.

↳ [ENG · P0 · RND-02 · Asset-Streamer mit I/O, Decode und Residency verbinden](../tasks/RND.md#eng-94def849)
Gemeinsamer AST-07/RND-02 Scheduler; CPU Load, backpressure, publish und GPU completion.

↳ [ENG · P0 · RND-02 · Mip- und Geometry-Residency unter VRAM-Druck steuern](../tasks/RND.md#eng-c963a833)
Gemeinsame AST-08/RND-02 Residency-/Prediction-Tests.

### 🗺️ QA-E · Studio / Game Roundtrip und Produktionsfreigabe

- [ ] Import eines neuen statischen Meshes, Texture und Character-Daten im Studio; Source/Recipe/Preview und tatsächliche Resource IDs prüfen.
- [ ] Materialoverride auf gleicher Geometry, Collider/Surface, Prefab/Cell und stable IDs im Saved WorldDocument prüfen.
- [ ] Save/Open/Play Map am exakt gepaarten Engine/Game-Pin; native/HiDPI und reale Content-Assets.
- [ ] Match readiness und Server-only Package, Build-/Install-/Deployment-Smoke aus sauberem Checkout.
- [ ] Physische Hardware, Software-Vulkan, CPU/Headless und Owner-Review als getrennte Belege.

↳ [NEM · P0 · AST-09 · AST-P06 · Game-Asset-Loading an gemeinsame Engine-Verträge migrieren](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/AST.md#nem-04d2ce63)
Nemisis Asset Consumer · Loader/Cancel/Readiness und Nysa-Roundtrip.

↳ [STU · P1 · AST-09 · Content Import Wizard und transaktionalen Reimport integrieren](../../studio/tasks/AST.md#stu-c12af618)
Studio Import/Cancel/Reimport/Placement und Consumer-Roundtrip.

↳ [ENG · P0 · AST-10 · Content-Produktionsgates, Clean Checkout und Stress-Matrix abnehmen](../tasks/AST.md#eng-6fbcbb19)
AST-10 · Produktionsgates und gemeinsame RND-08-Matrix, Abnahme erst nach Nachweis.

### ✍️ Messprotokoll · Asset-Slice

- Datum / Reviewer / Gerät / Treiber / OS / Storage / Preset:
- Engine SHA / Game SHA / beide Pins / Source-Hash / Recipe- und Tool-Version / Package-Hash:
- Workload / Fixture / Cold oder Warm / Sample Count / feste Route:
- Disk read bytes, decoded bytes, CPU peak, resident GPU bytes, allocations/unique geometry/texture counts:
- Queue wait / read / decode / upload / publish P50, P95, P99 / frame time P95/P99 / 1% low:
- Cache hit rate / evictions / reloads / fallback state / missing critical assets:
- Vorher/Nachher / Screenshot/Trace / Validation log / verbleibende Fehler / Entscheidung:

*Keine leeren Messfelder mit erfundenen Werten füllen. Vorgeschlagene Performancegrenzen erst nach abgestimmter Referenzhardware bewerten.*

---

<a name="kapitel-7"></a>

## ✍️ Messprotokoll

- **Verknüpfte QA-Aufgaben abgeschlossen (0/4)** · 0 %

*Momentaufnahme der verknüpften Tasks; kein Gesamtfortschritt. Bei Statusänderungen abgleichen.*

Datum · Baseline-SHA/Kandidat-SHA · Consumer-SHA/Pins · Gerät/Treiber/Backend · Szene · Auflösung · Warm-up/Frames · Draws/Indices · CPU/GPU Median/P95 · Allocations/Bytes · Screenshot/Trace · Ergebnis.

### ✅ Vergleich abschließen

- [ ] Baseline und Kandidat mit identischem Szenen-/Kamera-Setup
- [ ] Warm-up und Frameanzahl dokumentiert
- [ ] Median/P95 und relevante Renderer-Counter eingetragen
- [ ] Visuelle Unterschiede mit Bild/Trace verknüpft

---

<a name="kapitel-8"></a>

## 🧪 PHY-00–11 · Physics Acceptance Lab

**Alle neuen Nachweise offen.** Quellcode-Audit 05.12.2026 · **Keine neue Testausführung**

> **Nachweise trennen**
>
> Vorhandene Tests und historische CI/Merge-Evidenz sind keine neu ausgeführte Suite. Erst exakt gepaarte Engine-/Game-Revision, Jolt-Konfiguration, Collision-Asset-Hash und CPU/Compiler erfassen. Headless/SDK, physische CPU-Messung, echte Client-/Server-Session und sichtbare Owner-Abnahme getrennt protokollieren.

### 📋 Bestehende Contract-Tests wiederverwenden

| Datei / Test | Tatsächlicher Scope im Code |
| --- | --- |
| `tests/physics_kcc_tests.cpp` | Corner Manifold/Insertion Order, relative footprint, rounded corner sweep, step clearance, slope, raised platform, moving support/jump, landing/replay |
| `tests/rigid_body_tests.cpp` | invalid/no backend, box/sphere/capsule, stacks/sleep/impulse, handle/reset, canonical changes/ramp, CCD, filters, kinematic proxy, native shape queries, sensors/overflow |
| `tests/authored_collision_tests.cpp` | explizite authored proxy/transform contracts |
| `tests/character_virtual_comparison.cpp` | Level Floor, Wall Stop, Glancing Wall, 0,32-m-Curb, 1-m-Barrier, 35-mm route tolerance |
| Nemisis `tests/greybox_collision_tests.cpp` | Game-spezifische Collision-Verträge |
| Nemisis `tests/movement_replay_tests.cpp` | Movement-Regression |
| Nemisis `nemisis_physics_props_smoke` | Game-fixture/optionale Jolt-Integration; GUI/GPU-Anteile separat |

`PHYSICS_ADOPTION.md` dokumentiert historisch den 720-Tick-KCC-Hash `17925562298706474255` und frühere Testläufe (nicht als aktueller Ergebnisnachweis übernehmen). Curb-Referenz im bestehenden Vergleich: Legacy z=4,000 m, CharacterVirtual z=3,865 m, 13,5 cm Differenz. Der Test akzeptiert die bekannte Abweichung ausdrücklich; ein grüner Test allein beweist hier keine KCC-Parität.

### 🧮 Testplan & quantitative Budgets

- **Local Character P99/Tick (Vorschlag)** · ≤ 0,20 ms
- **12 Characters Server P99/Tick (Vorschlag)** · ≤ 1,50 ms
- **Zusätzliche World Queries (Vorschlag)** · ≤ 0,50 ms
- **Bounded Rigid Bodies (Vorschlag)** · ≤ 1,00 ms
- **60 / 120 / 128 Hz** · 16,67 / 8,33 / 7,81 ms pro Tick

Die Summen sind initiale Einzelbudgets für definierte Workloads, keine gemessenen CPU-Zeiten. Tatsächlicher Serverpfad umfasst zusätzlich Gameplay, Netzwerk, Scheduling und Snapshot-Verteilung; parallele Arbeit nicht einfach addieren. 165 Render-FPS = 6,06 ms, separate Zielgröße. 60 Hz ist aktuelle Baseline, 120/128 Hz sind reine Benchmark-Kandidaten. Vor Freigabe CPU-Klasse, Anzahl/Typ aktiver Bodies, map/collision workload, build profile, repeat count und Budget konkretisieren.

| Workload | Small | Medium | Stress |
| --- | ---: | ---: | ---: |
| Static Collider | 512 | 4096 | 16384 |
| Characters | 1 | 12 | 32 |
| Active dynamic bodies | 16 | 128 | 512 |
| Queries/Tick | 32 | 256 | 2048 |
| Tickrate | 60 Hz | 120 Hz | 128 Hz |

Die oberen Stufen überschreiten teilweise bestehende Kapazitäten (RigidBodyWorld maxBodies ≤8192 inkl. Static; default 512). Legacy und Jolt mit jeweils zulässigem Workload messen, größere Stufen erst nach passender Shape-/Capacity-Architektur. Keine Kapazitätsgrenzen zum Test heimlich entfernen.

### 🧭 Benchmark-Szenen

- **Geometry Laboratory** · Box/OBB/sphere/capsule/convex/triangle, finite ray/shape query, analytic reference
- **Movement Obstacle Course** · Corner, ramp transitions, stairs, ledge, low ceiling, crouch/slide/mantle
- **Kinematic Laboratory** · Linear/rotating platform, lift, door, moving wall, stationary character
- **Rigid Body Arena** · Stacks, inertia, constraints, sleeping, CCD, filters, sensor occupancy
- **Dense Collision Facility** · Collider scaling, broadphase candidates, memory/dirty sync, shared shape instances
- **Competitive Match Benchmark** · 12 characters/6v6, prediction/authoritative state, shared query geometry und realer Consumer

Headless feste route/commands + sichtbarer Studio/Sandbox replay. Vorher/Nachher gleiche Fixture, World/shape IDs, Seed, tick dt, Compiler, CPU, build mode und FP policy. Rohdaten für P50/P95/P99/max, query counts/full scans/candidates/narrowphase, sweep/depenetration iterations, contact count, correction/remaining penetration, active/sleeping/islands/largest island, CCD/pairs/constraints, contact overflow und allocator count/peak; determinism state/contact hashes plus numerische Deltas. Separate RND render frame/pacing und AST collision load/closure; keine doppelten Benchmarks.

### ✅ Correctness-Gate · PHY-01–03

- [ ] Finite/NaN/Inf, invalid dt/range, negative/invalid shape und duplicate IDs sicher abgelehnt
- [ ] Sort-Key strict weak ordering mit nahezu gleichen floats, permutations und feature IDs
- [ ] TOI innerhalb definiertem Bereich, skin/tolerance und end-of-tick corner cases
- [ ] Analytische ray/shape/overlap Treffer und Misses; invalid/unavailable/overflow getrennt
- [ ] Spatial candidates gegen vollständigen Scan: keine false negatives
- [ ] Dirty World Revision, stale/foreign handles, reset und atomare Mutation
- [ ] Static query geometry: Ramp-/Yaw-/OBB-Parität und bewusste proxy-Abweichungen

### ✅ Character-Gate · PHY-04–05

- [ ] A/B/C Vergleich: Legacy, Hybrid, CharacterVirtual; Curb-Mismatch dokumentiert
- [ ] High-speed translation und dünne Geometrie, 3D Capsule-Enden und schräge Decken
- [ ] Multi-plane/crease, fast parallel normals und bewegte contacts; kein ungewollter Momentumgewinn
- [ ] Ramp Flat/Uphill/Downhill/Edge, begehbare Grenzneigung und Step up/down
- [ ] Ground Snap beendet keinen absichtlichen Jump; keine ungeprüfte große vertical correction
- [ ] Crouch resize/Slide-Ende unter Decke; Feet-Origin unverändert bei normalem stance resize
- [ ] Moving wall gegen stationäre Capsule, relative Sweeps mit echtem dt
- [ ] Lineare/rotierende supports, lokale Anchors, Jump inheritance und genau ein kinematic advance
- [ ] Collision recovery/exhausted iterations: eindeutiger bounded result und telemetry
- [ ] Legacy Nemisis Movement-Replays und Owner-Vergleich des Spielgefühls

### ✅ Rigid Bodies / Events · PHY-06–08

- [ ] Stable handles, shape reuse, static/dynamic/kinematic lifecycle, batch insertion
- [ ] Stacking, sleeping, damping, friction/restitution und inertia mit bestehenden Assertions
- [ ] LinearCast-CCD vorhandener 500-m/s-Sphere-Test + Rotation/Thin-shape-Prüfung
- [ ] Solver profile und body/island/constraint/temp memory capacities messen
- [ ] Fixed/Hinge/Slider und body removal, invalid constraint anchors/limits
- [ ] Pair-filter symmetrisch; Query masks, sensor inclusion/self-ignore korrekt
- [ ] Enter/Stay/Exit/PassThrough, sleeping overlap und removal/reset mit owned IDs
- [ ] Pre-solve contact nicht als resolved impulse behandeln; kritische events bei overflow nicht still verlieren
- [ ] Teilweise fehlgeschlagener Tick invalidiert kontrolliert, kein Retry/Doppelstep
- [ ] Callback thread-safety, bounded merge, race/sanitizer, same-build parity 1/2/4 workers
- [ ] Job-System/CPU headroom mit gleichzeitigem Render-/Asset-Workload

### ✅ State/History/Consumer · PHY-09–11

- [ ] Same-build deterministic repeats; stable insertion ordering und FP settings
- [ ] Cross-platform MSVC/Clang, Windows/Linux; quantized hashes plus numeric drift
- [ ] Read-only historical query revision und spawn/reset/teleport invalidation
- [ ] Hitbox/Physics-Pose Asset an Skeleton Revision gebunden, getrennt von Movement Capsule/Render LOD
- [ ] Gemeinsamer Map-Query-Vertrag in Facility, Private Match und Range
- [ ] Cooked Collision client/server-only closure; alle kritischen assets vor Match
- [ ] Studio Save/Open/Undo/Redo → Engine/Game roundtrip mit stable shape IDs
- [ ] Zwei echte Clients und 6v6 long-run; P99 Tick/Query, backlog und recovery
- [ ] Installed SDK und headless Jolt an/aus; Owner-/visuelle Abnahme getrennt

### 📑 Regression-Protokoll (pro Test oder Slice kopieren)

- Engine SHA / Game SHA / tatsächliche Pins / Collision asset hash / Jolt commit + config + ABI:
- Fixture / route / seed / input trace / tickrate / build / compiler / CPU / OS:
- Warmup / repeats / aktive Bodies / shapes / players / queries:
- Erwartete Invariante, Toleranz mit Einheit und tatsächliche Zahlen:
- State/Contact hash + numerische Deltas / erste divergente Ticknummer:
- P50/P95/P99/Max Tick, query counts, candidates, heap/scratch und overflow:
- Repro/Trace/Test-Log/CI-Link:
- Ergebnis pro Gate: offen / reproduziert / korrigiert / Regression bestanden / Consumer / Owner:

> **Definition of Done**
>
> Alle relevanten Unit-/Property-/Fuzz-/Contract-Tests (ASan/UBSan/TSan soweit verfügbar) und bestehende Replays bestehen oder dokumentierte beabsichtigte Änderung. Keine ausgelassenen gültigen Kollisionen im Testumfang, eindeutige Query-Fehler, bounded iterations/capacity, sichere Handles. CPU-Messung am exakten Build und echte Consumer-/Visual-Abnahme. Kein Merge-, Pin- oder Owner-Status ohne Nachweis.

### 🔗 Kanonische Gate-Aufgaben

↳ [ENG · P1 · KCC/Jolt/Sandbox-Regression prüfen](../tasks/BASE.md#eng-bfb8e6c0)
Vorhandene oder neue kanonische QA-Aufgabe · Prüfmatrix oben; Ausführung und Nachweis noch offen.

↳ [ENG · P0 · PHY-00 · Query- und Tick-Kosten im echten KCC/6v6 messen](../tasks/PHY.md#eng-16e1c113)
Vorhandene oder neue kanonische QA-Aufgabe · Prüfmatrix oben; Ausführung und Nachweis noch offen.

↳ [ENG · P0 · PHY-04 · PHY-P05 · Legacy vs. Hybrid vs. CharacterVirtual per Replay vergleichen](../tasks/PHY.md#eng-d74e4a04)
Vorhandene oder neue kanonische QA-Aufgabe · Prüfmatrix oben; Ausführung und Nachweis noch offen.

↳ [ENG · P0 · PHY-03 · PHY-P04 · Static BVH vs. Jolt Broadphase an Legacy-KCC benchmarken](../tasks/PHY.md#eng-4b08e4b2)
Vorhandene oder neue kanonische QA-Aufgabe · Prüfmatrix oben; Ausführung und Nachweis noch offen.

↳ [ENG · P0 · PHY-03 · PHY-P03 · Kanonische statische Query-Geometrie für Movement und virtuelle Trefferprüfungen](../tasks/PHY.md#eng-52135e30)
Vorhandene oder neue kanonische QA-Aufgabe · Prüfmatrix oben; Ausführung und Nachweis noch offen.

↳ [ENG · P1 · PHY-08 · PHY-P09 · Thread-sichere Jolt Contact Capture und Job-System-Integration](../tasks/PHY.md#eng-ad0bb793)
Vorhandene oder neue kanonische QA-Aufgabe · Prüfmatrix oben; Ausführung und Nachweis noch offen.

↳ [ENG · P0 · PHY-09 · Canonical Physics State, deterministische Hashes und historische Query-Snapshots](../tasks/PHY.md#eng-146543f4)
Vorhandene oder neue kanonische QA-Aufgabe · Prüfmatrix oben; Ausführung und Nachweis noch offen.

↳ [ENG · P1 · PHY-10 · PHY-P10a · Cooked Collision Shapes laden und World/Server anbinden](../tasks/PHY.md#eng-f1fec137)
Vorhandene oder neue kanonische QA-Aufgabe · Prüfmatrix oben; Ausführung und Nachweis noch offen.

↳ [ENG · P0 · PHY-11 · Physics Production Acceptance und Server-/Movement-/SDK-Gates abnehmen](../tasks/PHY.md#eng-4082939a)
Vorhandene oder neue kanonische QA-Aufgabe · Prüfmatrix oben; Ausführung und Nachweis noch offen.

↳ [ENG · P1 · RND-08 · Renderer-Produktionsgates und Hardware-Matrix abnehmen](../tasks/RND.md#eng-a0b24358)
Vorhandene oder neue kanonische QA-Aufgabe · Prüfmatrix oben; Ausführung und Nachweis noch offen.

↳ [ENG · P0 · AST-10 · Content-Produktionsgates, Clean Checkout und Stress-Matrix abnehmen](../tasks/AST.md#eng-6fbcbb19)
Vorhandene oder neue kanonische QA-Aufgabe · Prüfmatrix oben; Ausführung und Nachweis noch offen.

---

<a name="kapitel-9"></a>

## 🧪 MOV · Regression, Movement Lab & Acceptance

**Baseline und Zielbudgets getrennt.** Die folgenden Tests sind geplant. Vorhandene Tests sind im Audit gelesen, nicht frisch ausgeführt. Historische Testnachweise bleiben unberührt.

- **Vorhandene Movement-Replay-Datei** · ~921 Zeilen
- **Simulations-Baseline** · 60 Hz
- **Renderer-Ziel** · 165 FPS
- **Neue Repros ausgeführt** · 0

### 🔎 Bestehende Tests erhalten und erneut ausführen

`movement_replay_tests.cpp` deckt Sprint, Ground Acceleration, Friction, Jump/DoubleJump/HoloStep, Coyote, Jump Buffer, Landing Jump, Dash Cooldown, Slide Duration/Steering/Boost, Wallrun/Grace/mirrored panels, Mantle, Crouch, Air Control, buffered Landing Slide, Replay Stability und Config ab. `input_command_tests.cpp` enthält Mouse Counts über 30/60/144/240 FPS, edge carry, mixed look, short trigger taps und slot policy. `player_camera_rig_tests.cpp` prüft confirmed camera travel, eye height, immediate view, FOV/ADS, bounded sway, landing/roll/reduced motion. `greybox_collision_tests.cpp` testet low passage, wall, ramp, fast sweeps und support. Prediction History und Match Tests gesondert. Bestehende Sprint-Slide-Jump Replay 30/60/144 nutzt nextTick-basierte synthetische Eingaben; kein realer zeitgestempelter Hardwaretest.

↳ [NEM · P1 · Movement-Lab: Mantle, Slide, Rampen und Kamera](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/BASE.md#nem-f70610b7)
Bestehende native Aufgabe bleibt kanonisch; siehe ergänzten MOV-Integrationsvertrag im Task.

↳ [ENG · P1 · KCC/Jolt/Sandbox-Regression prüfen](../tasks/BASE.md#eng-bfb8e6c0)
Bestehende native Aufgabe bleibt kanonisch; siehe ergänzten MOV-Integrationsvertrag im Task.

↳ [NEM · P0 · MOV-00 · MOV-P01 · Movement-/Input-/Camera-Baseline mit echten Tick-Traces erfassen](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/MOV.md#nem-82340e6a)
Auf unverändertem Build die vorhandenen Replays und Dev-Range-Routen erfassen. Tickweise Input-ID/Alter, gewünschte/Pre-Collision/Confirmed Velocity, Mode/Support, Ability-Timer, Collision-Korrektur, Kamera-Pose und Profile-Hash aufzeichnen. Separat Legacy Floor, authored und Match vergleichen. Baseline ohne Tuningänderung.

---

### 🧬 Konkrete Testmatrix MOV-T01 bis MOV-T25

**MOV-T01 · Sprint / Tactical Sprint**

Single Shift vs. Double Tap, Keyboard und Controller, config/UI roundtrip; getrennte Zielgeschwindigkeiten.

- [ ] Baseline/Repro
- [ ] Kandidat/Regression
- [ ] Ergebnis und Trace dokumentiert

↳ [NEM · P0 · MOV-07 · MOV-P05 · Nemisis Sprint/Tactical Sprint, Slide/Dash und Settings wirksam anbinden](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/MOV.md#nem-03135b37)
Zu prüfender Fall: Single Shift vs. Double Tap, Keyboard und Controller, config/UI roundtrip; getrennte Zielgeschwindigkeiten.

**MOV-T02 · Dash Facing**

Idle Dash bei yaw 0/90/180/270°, geneigtem Blick, Null-Input; gewählte Richtung korrekt.

- [ ] Baseline/Repro
- [ ] Kandidat/Regression
- [ ] Ergebnis und Trace dokumentiert

↳ [NEM · P0 · MOV-01 · MOV-P03a · Speed Cap vor Displacement und Dash-Facing absichern](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/MOV.md#nem-9036edb2)
Zu prüfender Fall: Idle Dash bei yaw 0/90/180/270°, geneigtem Blick, Null-Input; gewählte Richtung korrekt.

**MOV-T03 · Ground Dash Duration**

Grounded, Landung und Step-up; Active Ability Timer bis vorgesehenes Ende/ausdrücklichen Cancel.

- [ ] Baseline/Repro
- [ ] Kandidat/Regression
- [ ] Ergebnis und Trace dokumentiert

↳ [NEM · P0 · MOV-05 · Dash Ability Duration, Richtung, Impuls und Ground/Air-Policy finalisieren](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/MOV.md#nem-815664c6)
Zu prüfender Fall: Grounded, Landung und Step-up; Active Ability Timer bis vorgesehenes Ende/ausdrücklichen Cancel.

**MOV-T04 · Air Dash Support**

Dash in Luft und über Kante; kein falscher Coyote/Jump Refresh.

- [ ] Baseline/Repro
- [ ] Kandidat/Regression
- [ ] Ergebnis und Trace dokumentiert

↳ [NEM · P0 · MOV-02 · MOV-P04 · Support, Locomotion, Stance, Traversal und Ability State entkoppeln](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/MOV.md#nem-386832c1)
Zu prüfender Fall: Dash in Luft und über Kante; kein falscher Coyote/Jump Refresh.

**MOV-T05 · Pre-Integration Velocity Cap**

Gleichgerichteter Dash aus 8,6 m/s; requested displacement ≤13/60 m ohne externe Bewegung, pre/post velocity trace.

- [ ] Baseline/Repro
- [ ] Kandidat/Regression
- [ ] Ergebnis und Trace dokumentiert

↳ [NEM · P0 · MOV-01 · MOV-P03a · Speed Cap vor Displacement und Dash-Facing absichern](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/MOV.md#nem-9036edb2)
Zu prüfender Fall: Gleichgerichteter Dash aus 8,6 m/s; requested displacement ≤13/60 m ohne externe Bewegung, pre/post velocity trace.

**MOV-T06 · Diagonal Input Rotation**

360° yaw sweep; unit-disk magnitude, richtungstreu und finite.

- [ ] Baseline/Repro
- [ ] Kandidat/Regression
- [ ] Ergebnis und Trace dokumentiert

↳ [NEM · P0 · MOV-01 · MOV-P03b · Lokale Eingaben vor World-Rotation normalisieren](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/MOV.md#nem-eecea75a)
Zu prüfender Fall: 360° yaw sweep; unit-disk magnitude, richtungstreu und finite.

**MOV-T07 · Oblique Wall / Corner**

Tangentiales Momentum und blockierende Normalen, RampWall, zweite Wand beim Wallrun.

- [ ] Baseline/Repro
- [ ] Kandidat/Regression
- [ ] Ergebnis und Trace dokumentiert

↳ [NEM · P0 · MOV-01 · MOV-P03c · Gemeinsame PHY Contact Response im Game konsumieren](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/MOV.md#nem-dbaaf5be)
Zu prüfender Fall: Tangentiales Momentum und blockierende Normalen, RampWall, zweite Wand beim Wallrun.

**MOV-T08 · Authored Landing / Grounding**

Legacy vs. erhöhte authored Plattform; gleiche Coyote/Buffer-/Timer-Regeln, Landing-to-Slide.

- [ ] Baseline/Repro
- [ ] Kandidat/Regression
- [ ] Ergebnis und Trace dokumentiert

↳ [NEM · P0 · MOV-01 · Ground-/Air-Timer und Landing-Buffer aus bestätigtem Support ableiten](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/MOV.md#nem-33838504)
Zu prüfender Fall: Legacy vs. erhöhte authored Plattform; gleiche Coyote/Buffer-/Timer-Regeln, Landing-to-Slide.

**MOV-T09 · Wallrun auf unterschiedlichen Ebenen**

Welt-Y-unabhängige Ground Clearance, mirrored panels, segmentation/grace/detach.

- [ ] Baseline/Repro
- [ ] Kandidat/Regression
- [ ] Ergebnis und Trace dokumentiert

↳ [NEM · P1 · MOV-05 · MOV-P08d · Wallrun Contact Frame, Continuity und Wall Jump Policy](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/MOV.md#nem-d06cc21a)
Zu prüfender Fall: Welt-Y-unabhängige Ground Clearance, mirrored panels, segmentation/grace/detach.

**MOV-T10 · HoloStep mit Collision Correction**

Release/flight/crossing/radius/age/charge, blockierter oder korrigierter Fußpfad.

- [ ] Baseline/Repro
- [ ] Kandidat/Regression
- [ ] Ergebnis und Trace dokumentiert

↳ [NEM · P1 · MOV-04 · MOV-P08b · HoloStep als eigene bestätigte Movement Ability extrahieren](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/MOV.md#nem-e3422e53)
Zu prüfender Fall: Release/flight/crossing/radius/age/charge, blockierter oder korrigierter Fußpfad.

**MOV-T11 · Mehrere Input Edges**

Zwei Press/Release-Paare, ordered event IDs, mouse+actions in demselben Frame, no lost/duplicated events im definierten Profil.

- [ ] Baseline/Repro
- [ ] Kandidat/Regression
- [ ] Ergebnis und Trace dokumentiert

↳ [NEM · P0 · MOV-07 · MOV-P02b · Game Command Timeline auf Event-Sequenzen migrieren](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/MOV.md#nem-649efa77)
Zu prüfender Fall: Zwei Press/Release-Paare, ordered event IDs, mouse+actions in demselben Frame, no lost/duplicated events im definierten Profil.

**MOV-T12 · Gamepad Mapping**

SDL enum symbolic mapping, physische stick click/shoulder/back/guide Geräteprüfung.

- [ ] Baseline/Repro
- [ ] Kandidat/Regression
- [ ] Ergebnis und Trace dokumentiert

↳ [ENG · P0 · MOV-07 · MOV-P06 · SDL Gamepad Lifecycle, Mapping und Focus-Recovery härten](../tasks/MOV.md#eng-ca282dd4)
Zu prüfender Fall: SDL enum symbolic mapping, physische stick click/shoulder/back/guide Geräteprüfung.

**MOV-T13 · Tickrate-unabhängiger Stick Look**

1 s full/partial stick bei 60/120/128 Hz, raw radial deadzone und sensitivity; gleiche angular speed.

- [ ] Baseline/Repro
- [ ] Kandidat/Regression
- [ ] Ergebnis und Trace dokumentiert

↳ [ENG · P1 · MOV-07 · Radiale Deadzones, Response Curves und tickrate-unabhängigen Stick Look einführen](../tasks/MOV.md#eng-b6ebd5dd)
Zu prüfender Fall: 1 s full/partial stick bei 60/120/128 Hz, raw radial deadzone und sensitivity; gleiche angular speed.

**MOV-T14 · Controller Disconnect**

Held Buttons/Axes, zwei devices, hotplug/epoch; neutral state.

- [ ] Baseline/Repro
- [ ] Kandidat/Regression
- [ ] Ergebnis und Trace dokumentiert

↳ [ENG · P0 · MOV-07 · MOV-P06 · SDL Gamepad Lifecycle, Mapping und Focus-Recovery härten](../tasks/MOV.md#eng-ca282dd4)
Zu prüfender Fall: Held Buttons/Axes, zwei devices, hotplug/epoch; neutral state.

**MOV-T15 · Focus Loss**

Alt-Tab, menu/pause, relative mouse failure/retry, keine stale Edges.

- [ ] Baseline/Repro
- [ ] Kandidat/Regression
- [ ] Ergebnis und Trace dokumentiert

↳ [ENG · P0 · MOV-07 · MOV-P06 · SDL Gamepad Lifecycle, Mapping und Focus-Recovery härten](../tasks/MOV.md#eng-ca282dd4)
Zu prüfender Fall: Alt-Tab, menu/pause, relative mouse failure/retry, keine stale Edges.

**MOV-T16 · Late Look**

Pending local view, tick consume, pitch clamp/yaw wrap, focus/respawn/reconcile; exakt einmal.

- [ ] Baseline/Repro
- [ ] Kandidat/Regression
- [ ] Ergebnis und Trace dokumentiert

↳ [NEM · P0 · MOV-08 · MOV-P09a · Predicted Aim und High-frequency Presentation Look trennen](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/MOV.md#nem-62b6d493)
Zu prüfender Fall: Pending local view, tick consume, pitch clamp/yaw wrap, focus/respawn/reconcile; exakt einmal.

**MOV-T17 · Prediction Event Dedup**

Full-state roundtrip, replay pending, ack/cancel, audio/FX/animation einmal je ID.

- [ ] Baseline/Repro
- [ ] Kandidat/Regression
- [ ] Ergebnis und Trace dokumentiert

↳ [ENG · P1 · MOV-09 · Movement Events, Presentation Dedup und Animation-/Audio-Vertrag definieren](../tasks/MOV.md#eng-fc60e4e4)
Zu prüfender Fall: Full-state roundtrip, replay pending, ack/cancel, audio/FX/animation einmal je ID.

**MOV-T18 · Profile Mismatch**

Training/Match profile parity, fingerprint mismatch vor Matchbeginn, no local sensitivity in authority.

- [ ] Baseline/Repro
- [ ] Kandidat/Regression
- [ ] Ergebnis und Trace dokumentiert

↳ [NEM · P0 · MOV-09 · MOV-P07b · Gemeinsame Training-/Match-Profile und Compatibility Gate anbinden](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/MOV.md#nem-7f40aa9a)
Zu prüfender Fall: Training/Match profile parity, fingerprint mismatch vor Matchbeginn, no local sensitivity in authority.

**MOV-T19 · Profile Validation**

NaN/Inf, negative values, min>max, invalid dimensions, timer rounding, hot reload preserves last good.

- [ ] Baseline/Repro
- [ ] Kandidat/Regression
- [ ] Ergebnis und Trace dokumentiert

↳ [ENG · P0 · MOV-09 · MOV-P07a · Versioniertes, validiertes Movement Profile Asset definieren](../tasks/MOV.md#eng-baf0d5d9)
Zu prüfender Fall: NaN/Inf, negative values, min>max, invalid dimensions, timer rounding, hot reload preserves last good.

**MOV-T20 · Stance / Slide Exit**

Niedrige Decke, stand-up, landing, capsule/eye/hitbox parity.

- [ ] Baseline/Repro
- [ ] Kandidat/Regression
- [ ] Ergebnis und Trace dokumentiert

↳ [NEM · P0 · MOV-04 · Bestätigte Stance Height und Landing Events in Nemisis übernehmen](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/MOV.md#nem-9a71f2a1)
Zu prüfender Fall: Niedrige Decke, stand-up, landing, capsule/eye/hitbox parity.

**MOV-T21 · Ground/Air Curve**

Deceleration eigenständig, 45/90/180°, friction, wish projection, momentum retention.

- [ ] Baseline/Repro
- [ ] Kandidat/Regression
- [ ] Ergebnis und Trace dokumentiert

↳ [ENG · P1 · MOV-03 · Ground Acceleration, Braking, Turning und Friction als gemeinsame Profile entwickeln](../tasks/MOV.md#eng-337a53f9)
Zu prüfender Fall: Deceleration eigenständig, 45/90/180°, friction, wish projection, momentum retention.

**MOV-T22 · Presentation / Reduced Motion**

Confirmed travel, camera correction, pose age, FOV/aspect, individual effects, simulation state unverändert.

- [ ] Baseline/Repro
- [ ] Kandidat/Regression
- [ ] Ergebnis und Trace dokumentiert

↳ [NEM · P1 · MOV-08 · Camera Feel, FOV/ADS und Reduced-Motion Profile ausbauen](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/MOV.md#nem-92a725c2)
Zu prüfender Fall: Confirmed travel, camera correction, pose age, FOV/aspect, individual effects, simulation state unverändert.

**MOV-T23 · Input and Render Rates / Hitch**

30/60/144/165/240 FPS, 100/250-ms hitches, real event pump order, exact counts.

- [ ] Baseline/Repro
- [ ] Kandidat/Regression
- [ ] Ergebnis und Trace dokumentiert

↳ [ENG · P0 · MOV-08 · MOV-P02c · Pre-Simulation-Input-Phase und Catch-up-Timing-Vertrag integrieren](../tasks/MOV.md#eng-eef2b91b)
Zu prüfender Fall: 30/60/144/165/240 FPS, 100/250-ms hitches, real event pump order, exact counts.

**MOV-T24 · Studio Roundtrip / Replay**

Authoring, Undo/Redo, Save/Open, invalid profiles, real replay A/B, gleiche Engine/Map/Profile Revision.

- [ ] Baseline/Repro
- [ ] Kandidat/Regression
- [ ] Ergebnis und Trace dokumentiert

↳ [STU · P1 · MOV-10 · MOV-P10b · Movement Laboratory, Replay Timeline und Profile A/B in Diagnostics](../../studio/tasks/MOV.md#stu-cbbad4f3)
Zu prüfender Fall: Authoring, Undo/Redo, Save/Open, invalid profiles, real replay A/B, gleiche Engine/Map/Profile Revision.

**MOV-T25 · Pending Commands / Loss**

120 Pending limit, ack/gap/late/reorder, bounded queues, server/client trace; Netzcode-Gate ausstehend.

- [ ] Baseline/Repro
- [ ] Kandidat/Regression
- [ ] Ergebnis und Trace dokumentiert

↳ [NEM · P0 · MOV-09 · Kanonischen Movement State und vollständige Prediction Serialization migrieren](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/MOV.md#nem-9b0d04d7)
Zu prüfender Fall: 120 Pending limit, ack/gap/late/reorder, bounded queues, server/client trace; Netzcode-Gate ausstehend.

---

### 📊 Hardware- und Workload-Matrix

| Dimension | Stufen |
| --- | --- |
| Render | 30, 60, 144, 165, 240 FPS |
| Simulation | 60 Baseline, 120/128 Hz Kandidaten |
| Frame Hitches | 0, 100, 250 ms definierte Injektion |
| Devices | Maus, Keyboard, mehrere Gamepads, Focus/Disconnect |
| World | Legacy, Greybox, authored, gekochte Collision |
| Surface | Flat, Ramp, Low Traction, Moving Support |
| Network | Local, loss/jitter/latency (NET-Gates) |
| Build | MSVC, Clang, GCC soweit unterstützt; headless/native |
| Presentation | Full / Reduced / Disabled FX |

Movement Lab: Acceleration Track, Direction Change Course, Jump Lab, Slide/Ramp, Wallrun, Traversal Course und Input Laboratory. Dieselben Fixtures in Headless und Studio, realer Dev Range/Facility/Nysa/Helion-Consumer zusätzlich. Keine zweite Test-World ohne gemeinsamen Collision/Profile Hash.

- **Input Processing** · ≤0,10 ms | P99/pump, Ziel
- **Local Motor Policy** · ≤0,10 ms | P99/tick, ohne collision
- **PHY Local Character** · ≤0,20 ms | vorhandenes PHY-Ziel
- **Camera Update** · ≤0,10 ms | P99, Ziel
- **Lost valid Input Edges / duplicate counts** · 0 | definierte Trace-Fälle
- **Duplicate Ability Events** · 0 | definierte Replay-Fälle

Budgets sind Vorschläge; referenzhardware und Workload festlegen, Median/P95/P99/max und CPU/GPU getrennt messen. 165 FPS ≈6,06 ms pro dargestelltem Frame, 60 Hz≈16,67 ms pro Tick. 120/128 Hz separat messen, nicht aus FPS ableiten. Software Trace: SDL timestamp → pump → consume → Movement/Physics → Camera → submit/present. Physisches Input-to-Photon mit Hochgeschwindigkeitskamera oder Messhardware, kein Ersatz durch GPU-Timestamp.

- [ ] Exakte Revision, Compiler, Profile, Map, Hardware, Render-/Tickrate sichern
- [ ] Synthetische und echte Input-Ereignisse getrennt prüfen
- [ ] 6v6 / Netzfehler / Snapshot- und Queue-Gates mit NET abstimmen
- [ ] Native Studio/SDK/Headless und Hardware getrennt belegen
- [ ] Owner-Spielgefühl und visuelle FP-Akzeptanz

↳ [NEM · P0 · MOV-11 · Movement Production Acceptance mit Input-, Camera-, Match- und Owner-Gates abnehmen](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/MOV.md#nem-9c8f3d71)
Vollständige Regression, Software Input Latency und physische Input-to-Photon-Messung, echte Keyboard/Maus/Gamepad, 30/60/144/165/240 render, 60 baseline und 120/128 candidates; 12-player Match mit PHY/NET Gates. Hardware/Build/Map/Profile exact, P50/P95/P99 und first divergence. Owner-Spielgefühl separat.

↳ [ENG · P0 · PHY-11 · Physics Production Acceptance und Server-/Movement-/SDK-Gates abnehmen](../tasks/PHY.md#eng-4082939a)
Bestehende native Aufgabe bleibt kanonisch; siehe ergänzten MOV-Integrationsvertrag im Task.

↳ [NEM · P0 · Reproduzierbaren vollständigen Match-Test erstellen/prüfen](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/BASE.md#nem-7893fa02)
Bestehende native Aufgabe bleibt kanonisch; siehe ergänzten MOV-Integrationsvertrag im Task.

---

<a name="kapitel-10"></a>

## 📚 Quellen & Belege

- [docs/13_TESTING_ACCEPTANCE.md](https://github.com/YoungJibbit95/Novacore-Engine/blob/main/docs/13_TESTING_ACCEPTANCE.md)
- [docs/recovery/PROGRESS.md](https://github.com/YoungJibbit95/Novacore-Engine/blob/main/docs/recovery/PROGRESS.md)
- [#104](https://github.com/YoungJibbit95/Novacore-Engine/pull/104)
- [#105](https://github.com/YoungJibbit95/Novacore-Engine/pull/105)
- [#107](https://github.com/YoungJibbit95/Novacore-Engine/pull/107)
- [#118](https://github.com/YoungJibbit95/Novacore-Engine/pull/118)
- [#123](https://github.com/YoungJibbit95/Novacore-Engine/pull/123)

- [Test Registration](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/cmake/Tests.cmake)
- [Offline Asset Technology](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/cmake/AssetTechnology.cmake)
- [Asset Cooker Contracts](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/asset_cook/test_cookers.py)
- [FBX Cook Contracts](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/asset_cook/test_fbx_cook.py)
- [Ozz adapter CMake](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/cmake/OzzAnimation.cmake)
- [Nemisis Loading Worker](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/GameApp.cpp#L1915-L2021)
- [Game Asset Bindings](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/assets/DevAssetBindings.cpp)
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

- [movement_replay_tests.cpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/tests/movement_replay_tests.cpp)
- [input_command_tests.cpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/tests/input_command_tests.cpp)
- [player_camera_rig_tests.cpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/tests/player_camera_rig_tests.cpp)
- [greybox_collision_tests.cpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/tests/greybox_collision_tests.cpp)
- [prediction_history_tests.cpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/tests/prediction_history_tests.cpp)
- [CharacterMotorReplay.cpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/physics/replay/CharacterMotorReplay.cpp)
- [physics_kcc_tests.cpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tests/physics_kcc_tests.cpp)

---

<a name="kapitel-11"></a>

## 🧪 NET · QA, Network Laboratory und Regression Gates

**Testplan · kein neuer ausgeführter Lauf.** Alle nachfolgenden Checkboxen sind neue offene Prüfschritte, nicht bestehender GitHub-Status.

- **Neue NET-Regressionen gesamt** · 24
- **Neue Testausführungen** · 0
- **Historische Match-Baseline** · 22.11.2026

### 🧪 Bestehende Engine Contracts

`tests/netcode_tests.cpp`: Header/Checksum, ACK-window/wrap, full snapshot, delta create/remove/generation, malformed data, baseline mismatch. Keine neue CI behaupten.

### 🧪 NET-T01–24 · Acceptance Matrix

| ID | Test | Soll |
| --- | --- | --- |
| NET-T01 | Einzelner fehlender Command | Gap kontrolliert; Server Tick bleibt autoritativ; späterer Zustand erreicht normales Backlog-Level. |
| NET-T02 | Mehrere fehlende Commands / Burst | Kein dauerhaft wachsender Rückstau bei wiederhergestellter Verbindung. |
| NET-T03 | Doppelte Commands | Eine erlaubte Aktion exakt einmal, kein Look-/Edge-Repeat. |
| NET-T04 | Umgeordnete Commands | Definierte Ausführungsreihenfolge und ACKs; veraltete Eingaben behandelt. |
| NET-T05 | Pending Queue Overflow | Expliziter Recovery State, bounded replay und kontrollierter Resync. |
| NET-T06 | Sequence Wrap | Stabile Ordnung innerhalb gültiger Session; kein übergreifender Epoch-Fehler. |
| NET-T07 | Verlorene Baseline | Keyframe/ACK Recovery; spätere States rekonstruierbar. |
| NET-T08 | Delta mit falscher Baseline | Keine fehlerhafte Veröffentlichung. |
| NET-T09 | Verspätetes Datagramm alter Session | Epoch/Lifecycle-Trennung, kein alter State Commit. |
| NET-T10 | Fractional Rewind | Korrekte historische Zeit, bounded policy und Discontinuities. |
| NET-T11 | Abweichende Player Life | Keine alte Gameplay-Auswirkung auf neue Life ID. |
| NET-T12 | Playback Underrun | Bounded Recovery, age/underrun stats. |
| NET-T13 | Schnelle Stance-/Traversal-Änderung | Gameplay Pose und sichtbare Pose zeitlich konsistent. |
| NET-T14 | Rampen-Occlusion | Gemeinsame kanonische Collision Query, bewusst abweichende Proxies klassifiziert. |
| NET-T15 | Beweglicher Collider | Historische Query ohne Mutation der aktuellen World. |
| NET-T16 | Simultane Gameplay-Ereignisse | Definierte Konflikt- und Score-Auflösung auch bei Slot-Permutation. |
| NET-T17 | Reconciliation Replay | Keine doppelten Gameplay-/Presentation-Events. |
| NET-T18 | Profile Mismatch | Inkompatiblen Matchzustand vor Ready/Playing erkennen. |
| NET-T19 | Malformed Packets | Kontrollierte Ablehnung, kein unbounded Allocation/State Commit. |
| NET-T20 | Reduziertes Payload Budget | Gültige Paketgrößen und Recovery. |
| NET-T21 | Congestion | Begrenzte Queues und Send Rates, aktuelle essentielle Daten. |
| NET-T22 | Verbindungsunterbrechung | Expliziter Lifecycle und Recovery-/Reconnect-Gate. |
| NET-T23 | Zwölf Spieler, mehrstündig | Ressourcen und Tickzeiten innerhalb nachgewiesener Budgets. |
| NET-T24 | Cross-platform Replay | Konsistente autoritative Simulationsverträge. |

### NET-T03 · Doppelte Commands

**Soll:** Eine erlaubte Aktion exakt einmal, kein Look-/Edge-Repeat.

- [ ] Exakte Revision/Map/Build/Seed festgehalten
- [ ] Tatsächliche Trace-Ergebnisse dokumentiert
- [ ] Regression und Consumer-Gate bestanden

↳ [ENG · P0 · NET-01 · NET-P02a · Command Sequence, Target Tick und Deadline-Vertrag](../tasks/NET.md#eng-412261b0)
Zugehörige kanonische Aufgabe.

### NET-T04 · Umgeordnete Commands

**Soll:** Definierte Ausführungsreihenfolge und ACKs; veraltete Eingaben behandelt.

- [ ] Exakte Revision/Map/Build/Seed festgehalten
- [ ] Tatsächliche Trace-Ergebnisse dokumentiert
- [ ] Regression und Consumer-Gate bestanden

↳ [ENG · P0 · NET-01 · NET-P02a · Command Sequence, Target Tick und Deadline-Vertrag](../tasks/NET.md#eng-412261b0)
Zugehörige kanonische Aufgabe.

### NET-T06 · Sequence Wrap

**Soll:** Stabile Ordnung innerhalb gültiger Session; kein übergreifender Epoch-Fehler.

- [ ] Exakte Revision/Map/Build/Seed festgehalten
- [ ] Tatsächliche Trace-Ergebnisse dokumentiert
- [ ] Regression und Consumer-Gate bestanden

↳ [ENG · P1 · NET-07 · NET-P08a · Acknowledged Baseline Lifecycle und Keyframe Recovery](../tasks/NET.md#eng-bbc1c849)
Zugehörige kanonische Aufgabe.

### NET-T07 · Verlorene Baseline

**Soll:** Keyframe/ACK Recovery; spätere States rekonstruierbar.

- [ ] Exakte Revision/Map/Build/Seed festgehalten
- [ ] Tatsächliche Trace-Ergebnisse dokumentiert
- [ ] Regression und Consumer-Gate bestanden

↳ [ENG · P1 · NET-07 · NET-P08a · Acknowledged Baseline Lifecycle und Keyframe Recovery](../tasks/NET.md#eng-bbc1c849)
Zugehörige kanonische Aufgabe.

### NET-T08 · Delta mit falscher Baseline

**Soll:** Keine fehlerhafte Veröffentlichung.

- [ ] Exakte Revision/Map/Build/Seed festgehalten
- [ ] Tatsächliche Trace-Ergebnisse dokumentiert
- [ ] Regression und Consumer-Gate bestanden

↳ [ENG · P1 · NET-07 · NET-P08b · Field-level Deltas, Packetization und bounded Snapshot Buffers](../tasks/NET.md#eng-1060967d)
Zugehörige kanonische Aufgabe.

### NET-T09 · Verspätetes Datagramm alter Session

**Soll:** Epoch/Lifecycle-Trennung, kein alter State Commit.

- [ ] Exakte Revision/Map/Build/Seed festgehalten
- [ ] Tatsächliche Trace-Ergebnisse dokumentiert
- [ ] Regression und Consumer-Gate bestanden

↳ [ENG · P1 · NET-03 · Geschützte Session-, Connection- und Epoch-Verträge integrieren](../tasks/NET.md#eng-19ca9db9)
Zugehörige kanonische Aufgabe.

### NET-T11 · Abweichende Player Life

**Soll:** Keine alte Gameplay-Auswirkung auf neue Life ID.

- [ ] Exakte Revision/Map/Build/Seed festgehalten
- [ ] Tatsächliche Trace-Ergebnisse dokumentiert
- [ ] Regression und Consumer-Gate bestanden

↳ [ENG · P1 · NET-09 · Fractional History Sampling und read-only Query Context integrieren](../tasks/NET.md#eng-da76090b)
Zugehörige kanonische Aufgabe.

### NET-T12 · Playback Underrun

**Soll:** Bounded Recovery, age/underrun stats.

- [ ] Exakte Revision/Map/Build/Seed festgehalten
- [ ] Tatsächliche Trace-Ergebnisse dokumentiert
- [ ] Regression und Consumer-Gate bestanden

↳ [ENG · P1 · NET-06 · NET-P06a · Mehrsample-Playback, Jitter Buffer und bounded Extrapolation](../tasks/NET.md#eng-016527ce)
Zugehörige kanonische Aufgabe.

### NET-T19 · Malformed Packets

**Soll:** Kontrollierte Ablehnung, kein unbounded Allocation/State Commit.

- [ ] Exakte Revision/Map/Build/Seed festgehalten
- [ ] Tatsächliche Trace-Ergebnisse dokumentiert
- [ ] Regression und Consumer-Gate bestanden

↳ [ENG · P0 · NET-03 · Versionierte Codec-/Parser-Validierung und Paketgrenzen vereinheitlichen](../tasks/NET.md#eng-02b6bcb8)
Zugehörige kanonische Aufgabe.

### NET-T20 · Reduziertes Payload Budget

**Soll:** Gültige Paketgrößen und Recovery.

- [ ] Exakte Revision/Map/Build/Seed festgehalten
- [ ] Tatsächliche Trace-Ergebnisse dokumentiert
- [ ] Regression und Consumer-Gate bestanden

↳ [ENG · P1 · NET-07 · NET-P08b · Field-level Deltas, Packetization und bounded Snapshot Buffers](../tasks/NET.md#eng-1060967d)
Zugehörige kanonische Aufgabe.

### NET-T21 · Congestion

**Soll:** Begrenzte Queues und Send Rates, aktuelle essentielle Daten.

- [ ] Exakte Revision/Map/Build/Seed festgehalten
- [ ] Tatsächliche Trace-Ergebnisse dokumentiert
- [ ] Regression und Consumer-Gate bestanden

↳ [ENG · P1 · NET-08 · Connection Quality, Send Pacing und adaptive Snapshot Budgets](../tasks/NET.md#eng-c46aafb8)
Zugehörige kanonische Aufgabe.

### NET-T22 · Verbindungsunterbrechung

**Soll:** Expliziter Lifecycle und Recovery-/Reconnect-Gate.

- [ ] Exakte Revision/Map/Build/Seed festgehalten
- [ ] Tatsächliche Trace-Ergebnisse dokumentiert
- [ ] Regression und Consumer-Gate bestanden

↳ [ENG · P1 · NET-03 · Geschützte Session-, Connection- und Epoch-Verträge integrieren](../tasks/NET.md#eng-19ca9db9)
Zugehörige kanonische Aufgabe.

### NET-T24 · Cross-platform Replay

**Soll:** Konsistente autoritative Simulationsverträge.

- [ ] Exakte Revision/Map/Build/Seed festgehalten
- [ ] Tatsächliche Trace-Ergebnisse dokumentiert
- [ ] Regression und Consumer-Gate bestanden

↳ [ENG · P0 · NET-12 · NET-P10c · Transport-/Replication-/History-Contract Acceptance](../tasks/NET.md#eng-4214c5aa)
Zugehörige kanonische Aufgabe.

### 🌐 Network Condition Matrix · Vorschlag

| Profil | RTT | Jitter | Loss |
| --- | ---: | ---: | ---: |
| Local | lokal | minimal | 0 % |
| LAN | 5 ms | 1 ms | 0 % |
| Good | 30 ms | 5 ms | 0,1 % |
| Typical candidate | 60 ms | 10 ms | 1 % |
| High | 120 ms | 20 ms | 2 % |
| Congested | 150 ms | 40 ms | 5 % |
| Burst / asymmetric / outage | variabel | variabel | kontrolliert |

Diese Werte sind synthetische Testprofile, keine Aussage über reale Nutzerverbindungen.

### 📈 Historischer Benchmark (kein neuer Run)

- **P50 (22.11.2026)** · 0,6 ms
- **P95** · 3,0 ms
- **P99** · 7,4 ms
- **Maximum** · 36,406 ms
- **Über 16,67 ms** · 7 / 1200 Ticks
- **Snapshot payload je Client** · 29.443 B/s
- **Max datagram** · 982 B

Windows 11 / Ryzen 5 5500 / MSVC Release / 12 lokale Clients / Dev Range. 22.11.2026, [PROGRESS.md](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/docs/recovery/PROGRESS.md#L1449-L1467). Nicht erneut ausgeführt. Neue Ziele P99 decode 0,5 ms, encode 1 ms/12 Clients, history query 0,5 ms, normal replay ~1 ms, 60-Hz full tick ≤8 ms (Vorschläge). Kein Beleg für 120/128 Hz.

↳ [NEM · P0 · NET-00 · NET-P01 · Historische 6v6-Baseline mit heutiger Revision wiederholen](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/NET.md#nem-801e51af)
NET-P01 · Historische 6v6-Baseline mit heutiger Revision wiederholen

↳ [ENG · P0 · NET-12 · NET-P10c · Transport-/Replication-/History-Contract Acceptance](../tasks/NET.md#eng-4214c5aa)
NET-P10c · Transport-/Replication-/History-Contract Acceptance

↳ [NEM · P0 · NET-12 · NET-P10d · Match/WAN/Fairness- und Langzeit-Abnahme durchführen](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/NET.md#nem-ab36ad4a)
NET-P10d · Match/WAN/Fairness- und Langzeit-Abnahme durchführen

- [ ] Headless und lokale UDP-Tests getrennt von physischem LAN/WAN
- [ ] Exakte Engine/Game-/Consumer-Pin und Build-Konfiguration
- [ ] Mehrstündige Sessions, Memory Pressure, Cross-platform, Security Review
- [ ] Echte zwei Clients, Map/6v6-Scope und Owner-Fairness separat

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

<a name="kapitel-12"></a>

## 🧪 SRV · Dedicated Server QA & Acceptance · 06.12.2026

**Vorhandene Nachweise und geplante Tests strikt trennen.**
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

### 🏁 Release Gates (vorgeschlagen, neue Abnahme offen)

- [ ] G1 · Exact Revision: Engine/Game/Consumer-Pin, Build/Dependencies und Gameplay Manifest
- [ ] G2 · Simulation Contracts: PHY/MOV/NET/AST, gemeinsame Replay-Parität
- [ ] G3 · Hosted Match: externe Clients, vollständiger 1v1/6v6 Result Consensus
- [ ] G4 · Independent Package: clean Linux Release, echte Link-/Runtime-Abhängigkeiten
- [ ] G5 · Failure Recovery: Lobby/Disconnect/Shutdown/Result/Restart
- [ ] G6 · Performance: isolierte Referenzhardware, CPU/RSS/Tick/Scheduler und Capacity
- [ ] G7 · WAN Acceptance: unabhängige Maschinen, reale und reproduzierbare Bedingungen
- [ ] G8 · Production Review: Security, Betrieb, Gameplay-Fairness und Owner-Freigabe

**Benchmark-Matrix:** 2/4/12 Spieler (unterstützter Roster), 60/90/120/128 Hz (getrennt, 60 Baseline), 1/2/4/8 parallele Prozesse, Dev Range/Outer Facility/Helion/Nysa, Greybox bis komplexe gekochte Collision, NET Condition Matrix, 10min/1h/4h/24h, lokale Entwicklung/Dedicated VM/Bare Metal, Linux/Windows Release, CPU Stall/Dienst-/Prozessfehler. Nicht jede Kombination in PR-CI: Unit/Determinism/Process Integration schnell; Hardware-/WAN-/Soak-/Deployment-Gates separat. `hosted_match.py` prüft sechs Runden inklusive 12 Spieler, Ready withholding, kontrollierte Loss/Delay, negative CLI, fehlende Map und Layout Mismatch. `over_budget` wird dort auf gültige Zählergrenzen geprüft, nicht auf Production-SLO. Bestehende Tests erhalten; keine erfolgreichen funktionalen Checks in Performance- oder Owner-Nachweise umdeuten.

| Metrik | Vorgeschlagener 60-Hz-Gate-Kandidat |
| --- | --- |
| Gesamt-Tick-Work P99 | ≤8 ms |
| Start Lateness P99 | ≤1 ms |
| Deadline-Miss-Rate | <0,1 % |
| Unbehandelte Rebases | 0 |
| Ungeplante Abbrüche im definierten Soak | 0 |
| Verlorene finalisierte Results | 0 |
| Unbounded Queue-/Memory-Wachstum | 0 |

Diese Ziele sind nicht gemessen; konkrete Hardware, Map, Workload, Failure Conditions, Measurement Window und zulässige Betriebsreserve festlegen. 120/128 Hz erst nach neu gemessenen Gates. Keine ungeprüfte öffentliche Deployment-Freigabe. Vorhandenes NET-P10d Match/WAN/Fairness Gate und manuelle 1v1-Abnahme bleiben kanonisch; SRV fügt betriebliche Nachweise hinzu.

### 📋 SRV-T01–28 · Reproduktionsmatrix (neue Tests offen)

---

### SRV-T01 · Engine Headless Runtime

**Fixture:** Scaffold N Ticks, Fake Clock und echter Consumer ohne Renderframe; prüfen onStartup/onShutdown exakt einmal.

**Oracle / Soll:** Exakte Tickzahl, kontrollierter Exit, kein Window/GPU; Legacy-Consumer weiterhin gültig.

- [ ] Fixture und exakte Revision/Hardware/Seed festhalten
- [ ] Positiv- und Negativkontrolle ausführen
- [ ] Log/State/Deadline/Resource Evidence speichern und reviewen

↳ [ENG · P0 · SRV-01 · SRV-P02a · Novacore Server-Scaffold als tickbasierten Headless Smoke korrigieren](../tasks/SRV.md#eng-a91d1c42)
SRV-T01 · Exakte Tickzahl, kontrollierter Exit, kein Window/GPU; Legacy-Consumer weiterhin gültig.

↳ [ENG · P0 · SRV-01 · SRV-P02b · Generische Dedicated Runtime mit Simulation Delegate entwickeln](../tasks/SRV.md#eng-ecf5761f)
SRV-T01 · Exakte Tickzahl, kontrollierter Exit, kein Window/GPU; Legacy-Consumer weiterhin gültig.

↳ [NEM · P0 · SRV-01 · SRV-P03a · HostedRound mechanisch in Runtime-, Match- und Transport-Verantwortungen schneiden](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/SRV.md#nem-d028d569)
SRV-T01 · Exakte Tickzahl, kontrollierter Exit, kein Window/GPU; Legacy-Consumer weiterhin gültig.

---

### SRV-T02 · Fixed Tick Rate

**Fixture:** 60-Hz-Baseline plus 90/120/128 als getrennte Profile, non-divisible durations und Rundungsgrenzen.

**Oracle / Soll:** Beabsichtigte Match/Respawn/Rewind-Zeit bleibt gleich; dt konstant; inkompatibles Profil abgelehnt.

- [ ] Fixture und exakte Revision/Hardware/Seed festhalten
- [ ] Positiv- und Negativkontrolle ausführen
- [ ] Log/State/Deadline/Resource Evidence speichern und reviewen

↳ [ENG · P0 · SRV-02 · SRV-P02c · Absoluten Fixed-Tick Scheduler mit bounded Catch-up entwickeln](../tasks/SRV.md#eng-8755321e)
SRV-T02 · Beabsichtigte Match/Respawn/Rewind-Zeit bleibt gleich; dt konstant; inkompatibles Profil abgelehnt.

↳ [ENG · P0 · SRV-02 · SRV-P07a · Gemeinsames Simulation Timing Profile mit Sekunden-zu-Ticks-Vertrag](../tasks/SRV.md#eng-6579f5ae)
SRV-T02 · Beabsichtigte Match/Respawn/Rewind-Zeit bleibt gleich; dt konstant; inkompatibles Profil abgelehnt.

↳ [NEM · P0 · SRV-03 · SRV-P06b · Nemisis advanceMatch an einen deterministischen Tick-Systemgraph anbinden](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/SRV.md#nem-b86f2ba5)
SRV-T02 · Beabsichtigte Match/Respawn/Rewind-Zeit bleibt gleich; dt konstant; inkompatibles Profil abgelehnt.

---

### SRV-T03 · Scheduler Wake-up Delay

**Fixture:** Fake Clock verschiebt Wake-up bei unveränderter Work Duration.

**Oracle / Soll:** Start Lateness separat von Work gemessen; tatsächlicher Deadline Miss korrekt.

- [ ] Fixture und exakte Revision/Hardware/Seed festhalten
- [ ] Positiv- und Negativkontrolle ausführen
- [ ] Log/State/Deadline/Resource Evidence speichern und reviewen

↳ [ENG · P0 · SRV-00 · SRV-P01a · Deadline-, Tick- und Clock-Telemetrie definieren](../tasks/SRV.md#eng-5bb76e9b)
SRV-T03 · Start Lateness separat von Work gemessen; tatsächlicher Deadline Miss korrekt.

↳ [ENG · P0 · SRV-02 · SRV-P02c · Absoluten Fixed-Tick Scheduler mit bounded Catch-up entwickeln](../tasks/SRV.md#eng-8755321e)
SRV-T03 · Start Lateness separat von Work gemessen; tatsächlicher Deadline Miss korrekt.

---

### SRV-T04 · Transient Overload

**Fixture:** Kurze künstliche CPU-/Scheduler-Stalls im Playing-Pfad.

**Oracle / Soll:** Bounded Catch-up; keine extra Gameplay-Ticks/variable dt; Rebase mit Grund und Zeit sichtbar.

- [ ] Fixture und exakte Revision/Hardware/Seed festhalten
- [ ] Positiv- und Negativkontrolle ausführen
- [ ] Log/State/Deadline/Resource Evidence speichern und reviewen

↳ [ENG · P0 · SRV-02 · SRV-P02c · Absoluten Fixed-Tick Scheduler mit bounded Catch-up entwickeln](../tasks/SRV.md#eng-8755321e)
SRV-T04 · Bounded Catch-up; keine extra Gameplay-Ticks/variable dt; Rebase mit Grund und Zeit sichtbar.

↳ [NEM · P0 · SRV-02 · SRV-P02d · Host-Überlastungs- und Deadline-Recovery-Policy anbinden](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/SRV.md#nem-7ac8578b)
SRV-T04 · Bounded Catch-up; keine extra Gameplay-Ticks/variable dt; Rebase mit Grund und Zeit sichtbar.

---

### SRV-T05 · Persistent Overload

**Fixture:** Wiederholte Work/Deadline-Überschreitung mit gültigen Clients.

**Oracle / Soll:** Degraded/Drain oder kontrollierter Abort gemäß Policy; kritische Simulation nicht still ausgelassen.

- [ ] Fixture und exakte Revision/Hardware/Seed festhalten
- [ ] Positiv- und Negativkontrolle ausführen
- [ ] Log/State/Deadline/Resource Evidence speichern und reviewen

↳ [NEM · P0 · SRV-02 · SRV-P02d · Host-Überlastungs- und Deadline-Recovery-Policy anbinden](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/SRV.md#nem-7ac8578b)
SRV-T05 · Degraded/Drain oder kontrollierter Abort gemäß Policy; kritische Simulation nicht still ausgelassen.

↳ [ENG · P0 · SRV-08 · SRV-P03d · Server Health, Readiness und Simulation Liveness definieren](../tasks/SRV.md#eng-a324c1a7)
SRV-T05 · Degraded/Drain oder kontrollierter Abort gemäß Policy; kritische Simulation nicht still ausgelassen.

---

### SRV-T06 · Ungültiges Server Profile

**Fixture:** Ungültige Tick-/Snapshotrate, Duration, Maps, Revision oder widersprüchliche CLI/Config.

**Oracle / Soll:** Validierung vor Publish/Ready; alte gültige Profile erhalten.

- [ ] Fixture und exakte Revision/Hardware/Seed festhalten
- [ ] Positiv- und Negativkontrolle ausführen
- [ ] Log/State/Deadline/Resource Evidence speichern und reviewen

↳ [ENG · P0 · SRV-01 · SRV-P02b · Generische Dedicated Runtime mit Simulation Delegate entwickeln](../tasks/SRV.md#eng-ecf5761f)
SRV-T06 · Validierung vor Publish/Ready; alte gültige Profile erhalten.

↳ [ENG · P0 · SRV-02 · SRV-P07a · Gemeinsames Simulation Timing Profile mit Sekunden-zu-Ticks-Vertrag](../tasks/SRV.md#eng-6579f5ae)
SRV-T06 · Validierung vor Publish/Ready; alte gültige Profile erhalten.

↳ [NEM · P0 · SRV-06 · SRV-P05c · Expliziten Server Package Root und Gameplay-Manifest-Consumer anbinden](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/SRV.md#nem-1efc27fe)
SRV-T06 · Validierung vor Publish/Ready; alte gültige Profile erhalten.

---

### SRV-T07 · Fehlendes Gameplay Package

**Fixture:** Fehlende oder beschädigte Helion/Nysa .map/.match, Cooked Collision/Hash/Manifest in clean CWD.

**Oracle / Soll:** Kein MATCH_LISTEN/Ready für ungültige Daten; klare Diagnose; alte Lease gültig.

- [ ] Fixture und exakte Revision/Hardware/Seed festhalten
- [ ] Positiv- und Negativkontrolle ausführen
- [ ] Log/State/Deadline/Resource Evidence speichern und reviewen

↳ [NEM · P0 · SRV-06 · SRV-P05c · Expliziten Server Package Root und Gameplay-Manifest-Consumer anbinden](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/SRV.md#nem-1efc27fe)
SRV-T07 · Kein MATCH_LISTEN/Ready für ungültige Daten; klare Diagnose; alte Lease gültig.

↳ [ENG · P1 · SRV-06 · SRV-P06d · Immutable Map Resource Cache und Warm-Load-Lifetime integrieren](../tasks/SRV.md#eng-1a12182e)
SRV-T07 · Kein MATCH_LISTEN/Ready für ungültige Daten; klare Diagnose; alte Lease gültig.

↳ [ENG · P0 · SRV-08 · SRV-P03d · Server Health, Readiness und Simulation Liveness definieren](../tasks/SRV.md#eng-a324c1a7)
SRV-T07 · Kein MATCH_LISTEN/Ready für ungültige Daten; klare Diagnose; alte Lease gültig.

---

### SRV-T08 · Teilweise gefüllte Lobby

**Fixture:** Unvollständiger Roster mit Heartbeats; freie/ersetzte Peer Slots und Allocation Deadline.

**Oracle / Soll:** Timer bleibt 0; definierte reservierte Lobby endet oder wird freigegeben; Community-Regel separat.

- [ ] Fixture und exakte Revision/Hardware/Seed festhalten
- [ ] Positiv- und Negativkontrolle ausführen
- [ ] Log/State/Deadline/Resource Evidence speichern und reviewen

↳ [ENG · P0 · SRV-04 · SRV-P03b · Process-, Match- und Session-Lifecycle mit validierten Transitionen trennen](../tasks/SRV.md#eng-446cbe16)
SRV-T08 · Timer bleibt 0; definierte reservierte Lobby endet oder wird freigegeben; Community-Regel separat.

↳ [NEM · P0 · SRV-04 · SRV-P04a · Allocation-, Lobby- und Ready-Deadlines ergänzen](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/SRV.md#nem-a6cd608d)
SRV-T08 · Timer bleibt 0; definierte reservierte Lobby endet oder wird freigegeben; Community-Regel separat.

↳ [NEM · P1 · SRV-04 · SRV-P04b · Match Roster, Slot Reservation und Team-Zuordnung validieren](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/SRV.md#nem-7fc66a8b)
SRV-T08 · Timer bleibt 0; definierte reservierte Lobby endet oder wird freigegeben; Community-Regel separat.

---

### SRV-T09 · Verspätetes Ready

**Fixture:** Vorhandenes hosted_match Ready withholding und langsamer graphical roster prep.

**Oracle / Soll:** Keine frühe Simulation; vollständiger kompatibler Roster und Ready vor Countdown/Playing.

- [ ] Fixture und exakte Revision/Hardware/Seed festhalten
- [ ] Positiv- und Negativkontrolle ausführen
- [ ] Log/State/Deadline/Resource Evidence speichern und reviewen

↳ [NEM · P0 · SRV-04 · SRV-P04a · Allocation-, Lobby- und Ready-Deadlines ergänzen](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/SRV.md#nem-a6cd608d)
SRV-T09 · Keine frühe Simulation; vollständiger kompatibler Roster und Ready vor Countdown/Playing.

↳ [ENG · P0 · SRV-04 · SRV-P03b · Process-, Match- und Session-Lifecycle mit validierten Transitionen trennen](../tasks/SRV.md#eng-446cbe16)
SRV-T09 · Keine frühe Simulation; vollständiger kompatibler Roster und Ready vor Countdown/Playing.

↳ [NEM · P0 · NET-03 · Match Compatibility Manifest und Ready-/Lifecycle-Integration](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/NET.md#nem-5f802b07)
SRV-T09 · Keine frühe Simulation; vollständiger kompatibler Roster und Ready vor Countdown/Playing.

---

### SRV-T10 · Playing Disconnect

**Fixture:** Ein Peer hat kontrollierte kurze/lange Unterbrechung, übrige 11 Clients bleiben verbunden.

**Oracle / Soll:** Transport-/Player-/Match-Policy getrennt; erlaubte Recovery unterbricht Match nicht; Timeout-Grund eindeutig.

- [ ] Fixture und exakte Revision/Hardware/Seed festhalten
- [ ] Positiv- und Negativkontrolle ausführen
- [ ] Log/State/Deadline/Resource Evidence speichern und reviewen

↳ [NEM · P0 · SRV-04 · SRV-P04c · Playing Disconnect und Reconnect als Match-Policy integrieren](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/SRV.md#nem-8c137f18)
SRV-T10 · Transport-/Player-/Match-Policy getrennt; erlaubte Recovery unterbricht Match nicht; Timeout-Grund eindeutig.

---

### SRV-T11 · Reconnect

**Fixture:** Reconnect gültiger Reservation nach State-/Life-Wechsel und neue Endpoint-Identität.

**Oracle / Soll:** Aktueller autoritativer State, eindeutige Slot/Life/Epoch; keine alte Clientposition übernommen.

- [ ] Fixture und exakte Revision/Hardware/Seed festhalten
- [ ] Positiv- und Negativkontrolle ausführen
- [ ] Log/State/Deadline/Resource Evidence speichern und reviewen

↳ [NEM · P1 · SRV-04 · SRV-P04b · Match Roster, Slot Reservation und Team-Zuordnung validieren](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/SRV.md#nem-7fc66a8b)
SRV-T11 · Aktueller autoritativer State, eindeutige Slot/Life/Epoch; keine alte Clientposition übernommen.

↳ [NEM · P0 · SRV-04 · SRV-P04c · Playing Disconnect und Reconnect als Match-Policy integrieren](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/SRV.md#nem-8c137f18)
SRV-T11 · Aktueller autoritativer State, eindeutige Slot/Life/Epoch; keine alte Clientposition übernommen.

---

### SRV-T12 · Alte Match Session

**Fixture:** Verzögerte Nachrichten/History über Runde, Respawn und neue Match Instance.

**Oracle / Soll:** Keine alte Epoch/Life oder Result auf neue Runde anwenden; alte Leases korrekt freigeben.

- [ ] Fixture und exakte Revision/Hardware/Seed festhalten
- [ ] Positiv- und Negativkontrolle ausführen
- [ ] Log/State/Deadline/Resource Evidence speichern und reviewen

↳ [ENG · P0 · SRV-03 · SRV-P06a · Isolierte MatchInstance und immutable Simulation Snapshots definieren](../tasks/SRV.md#eng-eaff4db6)
SRV-T12 · Keine alte Epoch/Life oder Result auf neue Runde anwenden; alte Leases korrekt freigeben.

↳ [ENG · P0 · SRV-04 · SRV-P03b · Process-, Match- und Session-Lifecycle mit validierten Transitionen trennen](../tasks/SRV.md#eng-446cbe16)
SRV-T12 · Keine alte Epoch/Life oder Result auf neue Runde anwenden; alte Leases korrekt freigeben.

↳ [NEM · P0 · SRV-04 · SRV-P04c · Playing Disconnect und Reconnect als Match-Policy integrieren](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/SRV.md#nem-8c137f18)
SRV-T12 · Keine alte Epoch/Life oder Result auf neue Runde anwenden; alte Leases korrekt freigeben.

---

### SRV-T13 · Result Packet Loss

**Fixture:** Terminale Snapshots/Result Messages kontrolliert verwerfen; erneute Abfrage nach Rotation.

**Oracle / Soll:** Immutable Result bleibt verfügbar und eindeutig zugeordnet; nicht nur Konsolenausgabe.

- [ ] Fixture und exakte Revision/Hardware/Seed festhalten
- [ ] Positiv- und Negativkontrolle ausführen
- [ ] Log/State/Deadline/Resource Evidence speichern und reviewen

↳ [NEM · P0 · SRV-04 · SRV-P03c · Immutable Match Result und terminale Zustandszustellung definieren](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/SRV.md#nem-fc773f4e)
SRV-T13 · Immutable Result bleibt verfügbar und eindeutig zugeordnet; nicht nur Konsolenausgabe.

↳ [ENG · P1 · SRV-04 · SRV-P04d · Bounded Result Outbox und idempotente Übergabe vorbereiten](../tasks/SRV.md#eng-2ccbe5de)
SRV-T13 · Immutable Result bleibt verfügbar und eindeutig zugeordnet; nicht nur Konsolenausgabe.

---

### SRV-T14 · Wiederholte Result Submission

**Fixture:** Duplicate Submit, Timeout nach Commit und Neustart zwischen Persist/Ack.

**Oracle / Soll:** Idempotency Key verhindert doppelte logische Verarbeitung; Result wieder abrufbar.

- [ ] Fixture und exakte Revision/Hardware/Seed festhalten
- [ ] Positiv- und Negativkontrolle ausführen
- [ ] Log/State/Deadline/Resource Evidence speichern und reviewen

↳ [NEM · P0 · SRV-04 · SRV-P03c · Immutable Match Result und terminale Zustandszustellung definieren](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/SRV.md#nem-fc773f4e)
SRV-T14 · Idempotency Key verhindert doppelte logische Verarbeitung; Result wieder abrufbar.

↳ [ENG · P1 · SRV-04 · SRV-P04d · Bounded Result Outbox und idempotente Übergabe vorbereiten](../tasks/SRV.md#eng-2ccbe5de)
SRV-T14 · Idempotency Key verhindert doppelte logische Verarbeitung; Result wieder abrufbar.

---

### SRV-T15 · Graceful Shutdown

**Fixture:** Stop in Boot/Loading/Waiting/Playing/Finished, mehrfacher Stop und Ablauf Stop Deadline.

**Oracle / Soll:** Keine neue Allocation; definierte Result/Worker/Sockets/Leases-Cleanup-Reihenfolge; Exit-Grund.

- [ ] Fixture und exakte Revision/Hardware/Seed festhalten
- [ ] Positiv- und Negativkontrolle ausführen
- [ ] Log/State/Deadline/Resource Evidence speichern und reviewen

↳ [ENG · P0 · SRV-08 · SRV-P03e · Stop-Token, Drain und RAII-Shutdown-Vertrag implementieren](../tasks/SRV.md#eng-cbdaae7b)
SRV-T15 · Keine neue Allocation; definierte Result/Worker/Sockets/Leases-Cleanup-Reihenfolge; Exit-Grund.

↳ [NEM · P1 · SRV-09 · SRV-P05e · systemd Host Supervisor, Berechtigungs- und Shutdown-Profil pilotieren](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/SRV.md#nem-1ee53831)
SRV-T15 · Keine neue Allocation; definierte Result/Worker/Sockets/Leases-Cleanup-Reihenfolge; Exit-Grund.

↳ [STU · P1 · SRV-11 · SRV-P09c · Server Inspector und Local Host Launcher in Diagnostics integrieren](../../studio/tasks/SRV.md#stu-56530bf8)
SRV-T15 · Keine neue Allocation; definierte Result/Worker/Sockets/Leases-Cleanup-Reihenfolge; Exit-Grund.

---

### SRV-T16 · Server Crash

**Fixture:** Unerwarteter Exit oder blockierter Simulationsfortschritt; kontrollierter Supervisor-Test.

**Oracle / Soll:** Health/Watchdog erkennen Fehler; neue Instanz, infrastruktureller Abbruch und erhaltene finalisierte Results.

- [ ] Fixture und exakte Revision/Hardware/Seed festhalten
- [ ] Positiv- und Negativkontrolle ausführen
- [ ] Log/State/Deadline/Resource Evidence speichern und reviewen

↳ [ENG · P0 · SRV-08 · SRV-P03d · Server Health, Readiness und Simulation Liveness definieren](../tasks/SRV.md#eng-a324c1a7)
SRV-T16 · Health/Watchdog erkennen Fehler; neue Instanz, infrastruktureller Abbruch und erhaltene finalisierte Results.

↳ [NEM · P1 · SRV-08 · SRV-P04e · Runtime-Failure-Klassifikation und begrenzte Management-Hooks integrieren](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/SRV.md#nem-9edfc2fb)
SRV-T16 · Health/Watchdog erkennen Fehler; neue Instanz, infrastruktureller Abbruch und erhaltene finalisierte Results.

↳ [NEM · P1 · SRV-09 · SRV-P05e · systemd Host Supervisor, Berechtigungs- und Shutdown-Profil pilotieren](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/SRV.md#nem-1ee53831)
SRV-T16 · Health/Watchdog erkennen Fehler; neue Instanz, infrastruktureller Abbruch und erhaltene finalisierte Results.

---

### SRV-T17 · Wiederholte Map Rotation

**Fixture:** Alle sechs vorhandenen hosted_match Runden und wiederholte Rotation, gleiche Map mehrfach.

**Oracle / Soll:** Keine alte History/Epoch/Handles/Score; bounded Memory; gleicher Konsens wie Legacy.

- [ ] Fixture und exakte Revision/Hardware/Seed festhalten
- [ ] Positiv- und Negativkontrolle ausführen
- [ ] Log/State/Deadline/Resource Evidence speichern und reviewen

↳ [NEM · P0 · SRV-01 · SRV-P03a · HostedRound mechanisch in Runtime-, Match- und Transport-Verantwortungen schneiden](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/SRV.md#nem-d028d569)
SRV-T17 · Keine alte History/Epoch/Handles/Score; bounded Memory; gleicher Konsens wie Legacy.

↳ [ENG · P0 · SRV-03 · SRV-P06a · Isolierte MatchInstance und immutable Simulation Snapshots definieren](../tasks/SRV.md#eng-eaff4db6)
SRV-T17 · Keine alte History/Epoch/Handles/Score; bounded Memory; gleicher Konsens wie Legacy.

↳ [ENG · P1 · SRV-06 · SRV-P06d · Immutable Map Resource Cache und Warm-Load-Lifetime integrieren](../tasks/SRV.md#eng-1a12182e)
SRV-T17 · Keine alte History/Epoch/Handles/Score; bounded Memory; gleicher Konsens wie Legacy.

---

### SRV-T18 · Spawn unter dynamischer Last

**Fixture:** Lore Spawn, belegter Bereich, kinematischer Collider und verschiedene Supportflächen.

**Oracle / Soll:** Clearance/Bounds/Support/Occupancy autoritativ; definierte Alternative oder Fail-State; keine visuelle Autorität.

- [ ] Fixture und exakte Revision/Hardware/Seed festhalten
- [ ] Positiv- und Negativkontrolle ausführen
- [ ] Log/State/Deadline/Resource Evidence speichern und reviewen

↳ [NEM · P1 · SRV-04 · SRV-P06c · Autoritative Spawn- und Respawn-Validierung erweitern](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/SRV.md#nem-b346d109)
SRV-T18 · Clearance/Bounds/Support/Occupancy autoritativ; definierte Alternative oder Fail-State; keine visuelle Autorität.

---

### SRV-T19 · Headless Package Installation

**Fixture:** Linux Release aus isoliertem Paket, ohne Checkout, SDL/Vulkan/IDE und grafische Assets; tatsächliche Dependencies prüfen.

**Oracle / Soll:** Start, validierte Gameplay Closure, complete Match; missing asset/schema als Negativkontrolle.

- [ ] Fixture und exakte Revision/Hardware/Seed festhalten
- [ ] Positiv- und Negativkontrolle ausführen
- [ ] Log/State/Deadline/Resource Evidence speichern und reviewen

↳ [ENG · P1 · SRV-05 · SRV-P05a · Engine Target-Abhängigkeiten und Server-only Build-Grenzen schneiden](../tasks/SRV.md#eng-3e317ec3)
SRV-T19 · Start, validierte Gameplay Closure, complete Match; missing asset/schema als Negativkontrolle.

↳ [NEM · P1 · SRV-05 · SRV-P05b · Gameplay Eye Geometry von Camera Presentation isolieren](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/SRV.md#nem-666daea3)
SRV-T19 · Start, validierte Gameplay Closure, complete Match; missing asset/schema als Negativkontrolle.

↳ [NEM · P0 · SRV-06 · SRV-P05c · Expliziten Server Package Root und Gameplay-Manifest-Consumer anbinden](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/SRV.md#nem-1efc27fe)
SRV-T19 · Start, validierte Gameplay Closure, complete Match; missing asset/schema als Negativkontrolle.

---

### SRV-T20 · Linux-/Windows-Parität

**Fixture:** Gepinnte SDK/Consumer, exakte Profiles, gleicher Replay auf Release Builds.

**Oracle / Soll:** Deterministische akzeptierte State-/Result-Hashes/Toleranzen; getrennte FP/ABI- und Hardware-Nachweise.

- [ ] Fixture und exakte Revision/Hardware/Seed festhalten
- [ ] Positiv- und Negativkontrolle ausführen
- [ ] Log/State/Deadline/Resource Evidence speichern und reviewen

↳ [ENG · P0 · SRV-02 · SRV-P07a · Gemeinsames Simulation Timing Profile mit Sekunden-zu-Ticks-Vertrag](../tasks/SRV.md#eng-6579f5ae)
SRV-T20 · Deterministische akzeptierte State-/Result-Hashes/Toleranzen; getrennte FP/ABI- und Hardware-Nachweise.

↳ [NEM · P0 · SRV-03 · SRV-P06b · Nemisis advanceMatch an einen deterministischen Tick-Systemgraph anbinden](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/SRV.md#nem-b86f2ba5)
SRV-T20 · Deterministische akzeptierte State-/Result-Hashes/Toleranzen; getrennte FP/ABI- und Hardware-Nachweise.

↳ [ENG · P1 · SRV-05 · SRV-P05a · Engine Target-Abhängigkeiten und Server-only Build-Grenzen schneiden](../tasks/SRV.md#eng-3e317ec3)
SRV-T20 · Deterministische akzeptierte State-/Result-Hashes/Toleranzen; getrennte FP/ABI- und Hardware-Nachweise.

---

### SRV-T21 · Zwölf externe Clients

**Fixture:** Dev Range/Helion 6v6 (unterstützter Roster), separate Probeprozesse, identischer Seed/Map/Duration.

**Oracle / Soll:** Vollständiges Result Consensus, positive ACKs, Telemetry und konkrete P99/CPU/RSS/Bandwidth.

- [ ] Fixture und exakte Revision/Hardware/Seed festhalten
- [ ] Positiv- und Negativkontrolle ausführen
- [ ] Log/State/Deadline/Resource Evidence speichern und reviewen

↳ [NEM · P0 · SRV-00 · SRV-P01b · Server-Ressourcenbaseline und System-Slices erfassen](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/SRV.md#nem-9b86fe40)
SRV-T21 · Vollständiges Result Consensus, positive ACKs, Telemetry und konkrete P99/CPU/RSS/Bandwidth.

↳ [NEM · P1 · SRV-11 · SRV-P09a · Bestehende Headless Probes zu Server Load Harness erweitern](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/SRV.md#nem-8627b62d)
SRV-T21 · Vollständiges Result Consensus, positive ACKs, Telemetry und konkrete P99/CPU/RSS/Bandwidth.

↳ [NEM · P1 · SRV-07 · SRV-P08c · CPU Scheduling und Multi-Process Capacity Benchmark durchführen](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/SRV.md#nem-923f7317)
SRV-T21 · Vollständiges Result Consensus, positive ACKs, Telemetry und konkrete P99/CPU/RSS/Bandwidth.

---

### SRV-T22 · Mehrere parallele Hosts

**Fixture:** 1/2/4/8 getrennte Prozesse, gleiche/verschiedene Maps, getrennte Ports, später optionale isolierte MatchInstances.

**Oracle / Soll:** Keine Cross-Match-Mutation, keine doppelte Allocation; gemessene Kapazität und Deadline-Reserve.

- [ ] Fixture und exakte Revision/Hardware/Seed festhalten
- [ ] Positiv- und Negativkontrolle ausführen
- [ ] Log/State/Deadline/Resource Evidence speichern und reviewen

↳ [ENG · P0 · SRV-03 · SRV-P06a · Isolierte MatchInstance und immutable Simulation Snapshots definieren](../tasks/SRV.md#eng-eaff4db6)
SRV-T22 · Keine Cross-Match-Mutation, keine doppelte Allocation; gemessene Kapazität und Deadline-Reserve.

↳ [ENG · P1 · SRV-06 · SRV-P06d · Immutable Map Resource Cache und Warm-Load-Lifetime integrieren](../tasks/SRV.md#eng-1a12182e)
SRV-T22 · Keine Cross-Match-Mutation, keine doppelte Allocation; gemessene Kapazität und Deadline-Reserve.

↳ [ENG · P1 · SRV-07 · SRV-P08b · Single-writer Server Job- und Snapshot-Publish-Vertrag evaluieren](../tasks/SRV.md#eng-fede2200)
SRV-T22 · Keine Cross-Match-Mutation, keine doppelte Allocation; gemessene Kapazität und Deadline-Reserve.

---

### SRV-T23 · Network/CPU Pressure

**Fixture:** NET seeded Loss/Jitter/Reorder, CPU Stall, Queue Pressure, CPU Quota/SMT, Log Sink.

**Oracle / Soll:** Bounded Queues, definierte overload/recovery und keine stillen critical result/query Verluste.

- [ ] Fixture und exakte Revision/Hardware/Seed festhalten
- [ ] Positiv- und Negativkontrolle ausführen
- [ ] Log/State/Deadline/Resource Evidence speichern und reviewen

↳ [NEM · P0 · SRV-02 · SRV-P02d · Host-Überlastungs- und Deadline-Recovery-Policy anbinden](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/SRV.md#nem-7ac8578b)
SRV-T23 · Bounded Queues, definierte overload/recovery und keine stillen critical result/query Verluste.

↳ [NEM · P1 · SRV-07 · SRV-P08c · CPU Scheduling und Multi-Process Capacity Benchmark durchführen](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/SRV.md#nem-923f7317)
SRV-T23 · Bounded Queues, definierte overload/recovery und keine stillen critical result/query Verluste.

↳ [ENG · P1 · SRV-06 · SRV-P08a · Server Memory Scope, Allocator-Budgets und High-Water Telemetrie definieren](../tasks/SRV.md#eng-612691ea)
SRV-T23 · Bounded Queues, definierte overload/recovery und keine stillen critical result/query Verluste.

---

### SRV-T24 · Mehrstündiger Soak

**Fixture:** 10 min, 1 h, 4 h, 24 h stufenweise; Rotation und Churn.

**Oracle / Soll:** Stabile RSS/PSS/Threads/Handles/History/Cache; Result Konsens und gemessene Abbruch-/Deadline-Rate.

- [ ] Fixture und exakte Revision/Hardware/Seed festhalten
- [ ] Positiv- und Negativkontrolle ausführen
- [ ] Log/State/Deadline/Resource Evidence speichern und reviewen

↳ [ENG · P1 · SRV-06 · SRV-P06d · Immutable Map Resource Cache und Warm-Load-Lifetime integrieren](../tasks/SRV.md#eng-1a12182e)
SRV-T24 · Stabile RSS/PSS/Threads/Handles/History/Cache; Result Konsens und gemessene Abbruch-/Deadline-Rate.

↳ [ENG · P1 · SRV-06 · SRV-P08a · Server Memory Scope, Allocator-Budgets und High-Water Telemetrie definieren](../tasks/SRV.md#eng-612691ea)
SRV-T24 · Stabile RSS/PSS/Threads/Handles/History/Cache; Result Konsens und gemessene Abbruch-/Deadline-Rate.

↳ [NEM · P1 · SRV-07 · SRV-P08c · CPU Scheduling und Multi-Process Capacity Benchmark durchführen](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/SRV.md#nem-923f7317)
SRV-T24 · Stabile RSS/PSS/Threads/Handles/History/Cache; Result Konsens und gemessene Abbruch-/Deadline-Rate.

---

### SRV-T25 · Versioned Rolling Update

**Fixture:** Alte laufende Runde, Canary der neuen validierten Version, Drain und Rollback.

**Oracle / Soll:** Aktive Matches nicht unnötig unterbrechen, neue Allocations nur zu kompatiblem Build.

- [ ] Fixture und exakte Revision/Hardware/Seed festhalten
- [ ] Positiv- und Negativkontrolle ausführen
- [ ] Log/State/Deadline/Resource Evidence speichern und reviewen

↳ [NEM · P1 · SRV-09 · SRV-P05e · systemd Host Supervisor, Berechtigungs- und Shutdown-Profil pilotieren](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/SRV.md#nem-1ee53831)
SRV-T25 · Aktive Matches nicht unnötig unterbrechen, neue Allocations nur zu kompatiblem Build.

↳ [NEM · P2 · SRV-09 · SRV-P05f · OCI Container und versionierte Release-/Rollback-Runbooks evaluieren](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/SRV.md#nem-ded0b173)
SRV-T25 · Aktive Matches nicht unnötig unterbrechen, neue Allocations nur zu kompatiblem Build.

↳ [NEM · P2 · SRV-10 · SRV-P10b · Fleet Controller, Ready Reserve und Rolling Update als Pilot evaluieren](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/SRV.md#nem-adf68b53)
SRV-T25 · Aktive Matches nicht unnötig unterbrechen, neue Allocations nur zu kompatiblem Build.

---

### SRV-T26 · Allocation Race

**Fixture:** Zwei parallele Reservation Requests, veraltetes Inventory, Lease Timeout/Crash im Fake Allocator.

**Oracle / Soll:** Atomare Zuteilung genau eines Hosts, korrekte Roster/Build/Region/Health; Recovery.

- [ ] Fixture und exakte Revision/Hardware/Seed festhalten
- [ ] Positiv- und Negativkontrolle ausführen
- [ ] Log/State/Deadline/Resource Evidence speichern und reviewen

↳ [NEM · P1 · SRV-04 · SRV-P04b · Match Roster, Slot Reservation und Team-Zuordnung validieren](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/SRV.md#nem-7fc66a8b)
SRV-T26 · Atomare Zuteilung genau eines Hosts, korrekte Roster/Build/Region/Health; Recovery.

↳ [ENG · P2 · SRV-10 · SRV-P10a · Server Instance Inventory und Allocation Lifecycle entwerfen](../tasks/SRV.md#eng-ac601b83)
SRV-T26 · Atomare Zuteilung genau eines Hosts, korrekte Roster/Build/Region/Health; Recovery.

↳ [NEM · P2 · SRV-10 · SRV-P10b · Fleet Controller, Ready Reserve und Rolling Update als Pilot evaluieren](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/SRV.md#nem-adf68b53)
SRV-T26 · Atomare Zuteilung genau eines Hosts, korrekte Roster/Build/Region/Health; Recovery.

---

### SRV-T27 · Telemetry Failure

**Fixture:** Langsamer/ausgefallener Exporter, blockierter Simulation Thread und separate Health API.

**Oracle / Soll:** Keine falsche Readiness, kontrollierte Queue und Drop-Policy, Simulation nicht unbounded blockiert.

- [ ] Fixture und exakte Revision/Hardware/Seed festhalten
- [ ] Positiv- und Negativkontrolle ausführen
- [ ] Log/State/Deadline/Resource Evidence speichern und reviewen

↳ [ENG · P0 · SRV-08 · SRV-P03d · Server Health, Readiness und Simulation Liveness definieren](../tasks/SRV.md#eng-a324c1a7)
SRV-T27 · Keine falsche Readiness, kontrollierte Queue und Drop-Policy, Simulation nicht unbounded blockiert.

↳ [ENG · P1 · SRV-08 · SRV-P08d · Structured Server Logs, bounded Exporter und aggregierbare Metriken anbinden](../tasks/SRV.md#eng-41304189)
SRV-T27 · Keine falsche Readiness, kontrollierte Queue und Drop-Policy, Simulation nicht unbounded blockiert.

↳ [NEM · P1 · SRV-08 · SRV-P04e · Runtime-Failure-Klassifikation und begrenzte Management-Hooks integrieren](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/SRV.md#nem-9edfc2fb)
SRV-T27 · Keine falsche Readiness, kontrollierte Queue und Drop-Policy, Simulation nicht unbounded blockiert.

---

### SRV-T28 · Backend vorübergehend offline

**Fixture:** Result Service nicht erreichbar; Outbox Retry, voller Speicher, Restart und Duplicate Ack.

**Oracle / Soll:** Finalisierte Results erhalten; bounded Persistenz, kontrollierter Allocation-Stopp, idempotente Übergabe.

- [ ] Fixture und exakte Revision/Hardware/Seed festhalten
- [ ] Positiv- und Negativkontrolle ausführen
- [ ] Log/State/Deadline/Resource Evidence speichern und reviewen

↳ [ENG · P1 · SRV-04 · SRV-P04d · Bounded Result Outbox und idempotente Übergabe vorbereiten](../tasks/SRV.md#eng-2ccbe5de)
SRV-T28 · Finalisierte Results erhalten; bounded Persistenz, kontrollierter Allocation-Stopp, idempotente Übergabe.

↳ [NEM · P1 · SRV-08 · SRV-P04e · Runtime-Failure-Klassifikation und begrenzte Management-Hooks integrieren](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/SRV.md#nem-9edfc2fb)
SRV-T28 · Finalisierte Results erhalten; bounded Persistenz, kontrollierter Allocation-Stopp, idempotente Übergabe.

↳ [NEM · P2 · SRV-09 · SRV-P05f · OCI Container und versionierte Release-/Rollback-Runbooks evaluieren](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/SRV.md#nem-ded0b173)
SRV-T28 · Finalisierte Results erhalten; bounded Persistenz, kontrollierter Allocation-Stopp, idempotente Übergabe.

### 🧪 Vorhandene Tests weiterverwenden
- [tests/hosted_match.py](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/tests/hosted_match.py)
- [tests/local_facility_duel.py](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/tests/local_facility_duel.py)
- [tests/match_rules_tests.cpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/tests/match_rules_tests.cpp)
- [tests/match_codec_tests.cpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/tests/match_codec_tests.cpp)
- [tests/match_lobby_timeout_tests.cpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/tests/match_lobby_timeout_tests.cpp)
- [tools/match_test_network.py](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/tools/match_test_network.py)
- [game/src/net/PrivateMatch.cpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/net/PrivateMatch.cpp)
- [game/src/net/LoreProfile.cpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/net/LoreProfile.cpp)
- [.github/workflows/ci.yml](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/.github/workflows/ci.yml)
- [.github/workflows/ci.yml](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/.github/workflows/ci.yml)

**SRV Keywords:** `dedicated-server` · `SRV` · `fixed-tick` · `headless` · `match-lifecycle` · `deployment` · `QA`

---

<a name="kapitel-13"></a>

## 🧪 ANM · Animation QA, Benchmarks & Acceptance · 06.12.2026

### ✅ Vorhandene veröffentlichte CI-Nachweise (keine neuen Tests)

- **Novacore Optional Ozz Windows** · success · Run 47498348277, Job 145606474060
- **Novacore Optional Ozz Ubuntu** · success · Run 47498348277, Job 145606474432
- **Nemisis Ubuntu / Windows Headless** · 59/59 je Plattform · Run 47352905805 (04.12.2026)
- **Novacore Ubuntu Headless** · 22/22 + installed SDK 1/1 · Run 47498348281 (05.12.2026)
- **Native Studio / software Vulkan Roundtrip** · separater fehlgeschlagener Run 47352905858; keine bewiesene ANM-Ursache

- [Optional Ozz CI](https://github.com/YoungJibbit95/Novacore-Engine/actions/runs/47498348277) · [Engine headless](https://github.com/YoungJibbit95/Novacore-Engine/actions/runs/47498348281)
- [Nemisis headless](https://github.com/YoungJibbit95/Nemisis/actions/runs/47352905805) · [Separater Studio-Roundtrip](https://github.com/YoungJibbit95/Nemisis/actions/runs/47352905858)

Engine main `b1d639714f68d0d472e1cf8e9c56786522a390ef`, Nemisis `2abcee7e51987c221c7bb60c9b6f2874d54ce116`; tatsächlicher Game-Pin `4957f2de14a10a8a49c74bc18d77e3904e5375bf`. Nicht automatisch auf Main repinnen. Ozz optional CI testet Contracts, nicht sämtliche reale Rigs/visual/GPU/Studio. Keine neuen Build-/Hardware-/Owner-Nachweise.

### 📈 Historische Messungen · nicht aktueller Release-Benchmark

**18.10.2026 — Project FPS Candidate**, Ryzen 5 5500 GCC13.2/Ninja Release, Engine `a687c8816fbcc8a7f4d313cf092c6dc17a59f8f7`, Walk(1_24), 20 warmup + 120 samples, ohne laufendes Game. CPU sampling/global/skin inklusive allocations/validation, ohne import/IO/GPU. Pinned alter Vulkan payload 8 floats pro vertex, heute 10 floats; nicht vermischen.

| Asset | Vertices | Triangles | Prims | Skin slots / pose nodes | CPU Median / P95 ms | historische pos+normal / GPU payload B |
| --- | ---: | ---: | ---: | ---: | ---: | ---: |
| Original | 78.456 | 108.582 | 7 | 706 / 709 | 9,428 / 11,919 | 1.882.944 / 2.510.592 |
| Arms | 9.536 | 15.942 | 2 | 81 / 84 | 0,968 / 1,563 | 228.864 / 305.152 |
| Body | 40.532 | 53.682 | 5 | 57 / 60 | 2,289 / 3,350 | 972.768 / 1.297.024 |

Arms+Body 50.068 vertices, ca. 36,2% weniger als Original. Berichteter 0-m-Subset-Drift gilt nur geprüften Samples (bind, clip 0/37/83%). Keine allgemeine Qualitäts-/Hardware-Garantie. Quelle: [First Person Recovery L149–194](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/docs/recovery/FIRST_PERSON_RECOVERY.md#L149-L194).

**20.11.2026 — Fixed-step catch-up Debug** auf Ryzen 5 5500 + RTX 3070 Ti, 1280×720, Engine `50eb844`, Project rifle/materials/Jolt props, andere Builds gleichzeitig aktiv, 12 warmup + 60 samples.

| Debug workload | FPS Mean | Median Frame | P95 Frame |
| --- | ---: | ---: | ---: |
| vorher, mehrfach je catch-up | 1,65 | 596,86 ms | 630,96 ms |
| sichtbare Pose einmal je Bedarf | 13,34 | 63,41 ms | 82,17 ms |

Bericht: 315 physics ticks, 71 poses in 72 frames, beide meshes 71 updates, 71 hand solves erreichbar. Keine isolierte Runtime-Zeit und kein heutiger Release-FPS-Nachweis. Current pendingAnimationSeconds/coalescing erhalten. Quelle: [Progress L191–208](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/docs/recovery/PROGRESS.md#L191-L208).

**18.10.2026 — Project affine hand adapter** (Review base `78bf2b7`, Engine `a687c8816fbcc8a7f4d313cf092c6dc17a59f8f7`): historisch 42/42 CPU CTests, 24 real bind/clip-phase/world-transform cases. 1-mm/0,5° target tolerances, vier Pässe im heutigen Code, invalid rollback und bounded unreachable. Historischer Review-Stand, keine neue visuelle Abnahme. [Progress L1260–1285](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/docs/recovery/PROGRESS.md#L1260-L1285).

### 🏁 Technische Abnahme und Performance · offene Planung

> **Keine bereits erreichten Budgets**
>
> Ziel 165 FPS = 6,06 ms/frame. Folgende Werte sind ambitionierte Planungskandidaten für definierte 6v6-Release-Hardware, echte Asset/Map-Revision, CPU/GPU- und NET-Workload. Keine P99-Summen als gemessene Frame Time. Historische Belege getrennt; die tatsächliche aktuelle Baseline muss noch erfasst werden.

- **Local Presentation Pose + wichtige IK CPU P99** · ≤ 0,40 ms (Ziel)
- **Remote Animation Jobs critical path CPU P99** · ≤ 0,70 ms (Ziel)
- **Palette prep/submission CPU P99** · ≤ 0,15 ms (Ziel)
- **GPU skinning 6v6** · ≤ 0,35 ms (Ziel)
- **Unbeabsichtigte doppelte Evaluations / ungültige published revisions** · 0 im definierten Test
- **Fehlende required sockets / dauerhaft pending samples** · 0 im definierten Test

- [ ] G1 · Exact revision & Asset Manifest: Engine/Game/Studio-Pin, rig/skeleton/clip/cook/source hashes, hardware/build/seed
- [ ] G2 · Transform/Curve/Transaction Contracts: native, glTF, analytic CPU/GPU, invalid and reimport
- [ ] G3 · Native/Ozz & Constraint Parity: joint/socket/vertex/contact errors, runtimeBytes, P99
- [ ] G4 · Movement and First-/Third-Person: authored coverage, rapid transitions, real A1/Project contact and visual owner gate
- [ ] G5 · 6v6 GPU/CPU & LOD: measured current/previous pose, pressure/fallback, near/far/offscreen, frame hitches
- [ ] G6 · Headless/NET Gameplay Pose: shared tick/life/revision, LOD-independent history, common PHY queries
- [ ] G7 · Studio-to-Game: persistent rig/clip/graph/retarget/grip, clean cook/reopen/native UI acceptance
- [ ] G8 · Production Review: actual matched hardware/visual/runtime/SDK gates and documented limitations

Matrix: local FPS, 1v1, 6v6, dense synthetic actors; 30/60/144/165/240 render FPS, normal/hitch/catch-up; same fixed tick (60 Hz baseline), local/remote 30/15 Hz cadence, near/far/offscreen, A1/Project/source/target/observer, in-place/traversal, native/Ozz optional OFF/ON, CPU/GPU and pressure, Windows/Linux Release, clean SDK, NET impairment profiles. Benchmarks: sampling, blending, hierarchy, IK (residual/iterations), palette, CPU skin, upload, GPU dispatch, vertex count/allocated bytes, update/age/duplicate calls, P50/P95/P99/max and actual hardware; matched content and quality, no unbounded memory. Separate technical, artist/owner, physical GPU and headless tests.

### 📋 ANM-T01–28 · Reproduktionsmatrix (neue Tests offen)

---

### ANM-T01 · glTF Joint Hierarchy

**Fixture:** Nicht-parent-ordered Skin, gewichtete .001 helper, animierte nicht-deformierende Ancestors, Socket Node, Companion-Split.

**Oracle / Soll:** Analytische globals und original Source Node IDs/Palette closure; keine verlorenen weighted helper.

- [ ] Exakte Revision, Asset-Hash, Seed und Backend erfassen
- [ ] Positiv-/Negativkontrolle ausführen
- [ ] Trace/Contact/Geometry/Performance-Nachweis speichern; visuelle Abnahme getrennt

↳ [ENG · P0 · ANM-02 · ANM-P03a · Versioniertes Skeleton-/RigDefinition-Schema und semantische IDs definieren](../tasks/ANM.md#eng-baeefb6c)
ANM-T01 · Analytische globals und original Source Node IDs/Palette closure; keine verlorenen weighted helper.

↳ [ENG · P1 · ANM-02 · ANM-P03b · Pose Hierarchy von Deformation Palette und Skin Mapping trennen](../tasks/ANM.md#eng-80253252)
ANM-T01 · Analytische globals und original Source Node IDs/Palette closure; keine verlorenen weighted helper.

---

### ANM-T02 · Inverse Bind Matrix

**Fixture:** Bind pose und Mesh Node/Scene transform; mehrere Skins, unterschiedliche Source/Model-Space-Konventionen.

**Oracle / Soll:** G_j × IBM_j im definierten Raum; independent vertex oracle, kein doppelter root transform.

- [ ] Exakte Revision, Asset-Hash, Seed und Backend erfassen
- [ ] Positiv-/Negativkontrolle ausführen
- [ ] Trace/Contact/Geometry/Performance-Nachweis speichern; visuelle Abnahme getrennt

↳ [ENG · P0 · ANM-01 · ANM-P01b · Skinning Transformräume und Normal-/Tangent-Vertrag absichern](../tasks/ANM.md#eng-6e9c8ae3)
ANM-T02 · G_j × IBM_j im definierten Raum; independent vertex oracle, kein doppelter root transform.

↳ [ENG · P1 · ANM-02 · ANM-P03b · Pose Hierarchy von Deformation Palette und Skin Mapping trennen](../tasks/ANM.md#eng-80253252)
ANM-T02 · G_j × IBM_j im definierten Raum; independent vertex oracle, kein doppelter root transform.

---

### ANM-T03 · Nonuniform Scale

**Fixture:** Schräge Oberfläche, rotation/scale/shear, mehrere gewichtete joints; CPU und GPU.

**Oracle / Soll:** Geometrisch korrekte Normalen und Tangents im unterstützten affine-Vertrag; finite und normalisiert.

- [ ] Exakte Revision, Asset-Hash, Seed und Backend erfassen
- [ ] Positiv-/Negativkontrolle ausführen
- [ ] Trace/Contact/Geometry/Performance-Nachweis speichern; visuelle Abnahme getrennt

↳ [ENG · P0 · ANM-01 · ANM-P01b · Skinning Transformräume und Normal-/Tangent-Vertrag absichern](../tasks/ANM.md#eng-6e9c8ae3)
ANM-T03 · Geometrisch korrekte Normalen und Tangents im unterstützten affine-Vertrag; finite und normalisiert.

↳ [ENG · P1 · ANM-08 · ANM-P08a · Skinned PoseRevision, Palette Mapping und GPU-Fallback-Consumer härten](../tasks/ANM.md#eng-40870f5e)
ANM-T03 · Geometrisch korrekte Normalen und Tangents im unterstützten affine-Vertrag; finite und normalisiert.

---

### ANM-T04 · Invalid Scale Segment

**Fixture:** NaN/Inf, zero key, +1→−1 über lineares Segment, near singular parent.

**Oracle / Soll:** Abgelehnt oder ausdrücklich definierter gültiger Fallback; keine teilweise neue Publication.

- [ ] Exakte Revision, Asset-Hash, Seed und Backend erfassen
- [ ] Positiv-/Negativkontrolle ausführen
- [ ] Trace/Contact/Geometry/Performance-Nachweis speichern; visuelle Abnahme getrennt

↳ [ENG · P0 · ANM-01 · ANM-P01c · Cubic-Spline-Treue und segmentbezogene Clip Validation herstellen](../tasks/ANM.md#eng-34915099)
ANM-T04 · Abgelehnt oder ausdrücklich definierter gültiger Fallback; keine teilweise neue Publication.

↳ [ENG · P0 · ANM-01 · ANM-P01d · Native Pose-Auswertung transaktional und revisionssicher machen](../tasks/ANM.md#eng-dcb03efd)
ANM-T04 · Abgelehnt oder ausdrücklich definierter gültiger Fallback; keine teilweise neue Publication.

---

### ANM-T05 · Cubic Spline

**Fixture:** Synthetische Hermite Curves und Quaternion-Cubic mit unterschiedlichen Segmentdauern, reale glTF clips.

**Oracle / Soll:** Native reference vs adaptive resample innerhalb vereinbarter global/socket/vertex Fehlergrenzen; step exact.

- [ ] Exakte Revision, Asset-Hash, Seed und Backend erfassen
- [ ] Positiv-/Negativkontrolle ausführen
- [ ] Trace/Contact/Geometry/Performance-Nachweis speichern; visuelle Abnahme getrennt

↳ [ENG · P0 · ANM-01 · ANM-P01c · Cubic-Spline-Treue und segmentbezogene Clip Validation herstellen](../tasks/ANM.md#eng-34915099)
ANM-T05 · Native reference vs adaptive resample innerhalb vereinbarter global/socket/vertex Fehlergrenzen; step exact.

↳ [NEM · P1 · ANM-03 · ANM-P04d · Bestehende Character-Cooker an AST Animation-Cook-Vertrag anbinden](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/ANM.md#nem-2a4882e0)
ANM-T05 · Native reference vs adaptive resample innerhalb vereinbarter global/socket/vertex Fehlergrenzen; step exact.

---

### ANM-T06 · Shared Animation Asset

**Fixture:** 1/2/12 identische Actor Instances, cold/warm init und mixed clip phase.

**Oracle / Soll:** Nur ein immutable asset je Revision, unabhängige Contexts; measured bytes/allocations/time.

- [ ] Exakte Revision, Asset-Hash, Seed und Backend erfassen
- [ ] Positiv-/Negativkontrolle ausführen
- [ ] Trace/Contact/Geometry/Performance-Nachweis speichern; visuelle Abnahme getrennt

↳ [ENG · P1 · ANM-03 · ANM-P04b · Immutable AnimationAsset und per-Actor Sampling/Pose State implementieren](../tasks/ANM.md#eng-298a29e9)
ANM-T06 · Nur ein immutable asset je Revision, unabhängige Contexts; measured bytes/allocations/time.

↳ [ENG · P0 · ANM-00 · ANM-P04a · Animation Asset-, Pose- und Backend-Baseline erfassen](../tasks/ANM.md#eng-7bd2cb4b)
ANM-T06 · Nur ein immutable asset je Revision, unabhängige Contexts; measured bytes/allocations/time.

---

### ANM-T07 · Asset Reimport

**Fixture:** Aktive Clips/constraints mit altem Lease, kompatibler und inkompatibler reimport.

**Oracle / Soll:** Kein stale pointer; alte Revision bleibt gültig bis atomic commit, mapping revalidation und rollback.

- [ ] Exakte Revision, Asset-Hash, Seed und Backend erfassen
- [ ] Positiv-/Negativkontrolle ausführen
- [ ] Trace/Contact/Geometry/Performance-Nachweis speichern; visuelle Abnahme getrennt

↳ [ENG · P1 · ANM-03 · ANM-P04b · Immutable AnimationAsset und per-Actor Sampling/Pose State implementieren](../tasks/ANM.md#eng-298a29e9)
ANM-T07 · Kein stale pointer; alte Revision bleibt gültig bis atomic commit, mapping revalidation und rollback.

↳ [ENG · P0 · ANM-02 · ANM-P03a · Versioniertes Skeleton-/RigDefinition-Schema und semantische IDs definieren](../tasks/ANM.md#eng-baeefb6c)
ANM-T07 · Kein stale pointer; alte Revision bleibt gültig bis atomic commit, mapping revalidation und rollback.

---

### ANM-T08 · Interrupted Crossfade

**Fixture:** A→B→C bei 0/50/99% Fade, sprint→slide→jump, historical Ready/Run override seam.

**Oracle / Soll:** Start von aktueller displayed pose; continuity, no stale request, explicit priority; gameplay unverändert.

- [ ] Exakte Revision, Asset-Hash, Seed und Backend erfassen
- [ ] Positiv-/Negativkontrolle ausführen
- [ ] Trace/Contact/Geometry/Performance-Nachweis speichern; visuelle Abnahme getrennt

↳ [ENG · P0 · ANM-04 · ANM-P02a · Interruptible Crossfade vom aktuellen Pose-Zustand entwickeln](../tasks/ANM.md#eng-23d9f9cf)
ANM-T08 · Start von aktueller displayed pose; continuity, no stale request, explicit priority; gameplay unverändert.

↳ [NEM · P0 · ANM-04 · ANM-P02b · Logische Character Animation und tatsächliche Clip-Zeit zusammenführen](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/ANM.md#nem-df47d112)
ANM-T08 · Start von aktueller displayed pose; continuity, no stale request, explicit priority; gameplay unverändert.

---

### ANM-T09 · Additive Layer

**Fixture:** Analytische Quaternion/TRS relative reference; masks über control/deform branch; layers mit zero/full weight.

**Oracle / Soll:** Correct order, exact neutral delta, unmasked channels erhalten; ein committed evaluate.

- [ ] Exakte Revision, Asset-Hash, Seed und Backend erfassen
- [ ] Positiv-/Negativkontrolle ausführen
- [ ] Trace/Contact/Geometry/Performance-Nachweis speichern; visuelle Abnahme getrennt

↳ [ENG · P1 · ANM-04 · ANM-P05b · Override/Additive Layers, Sync Groups und Joint Masks kompilieren](../tasks/ANM.md#eng-432dd483)
ANM-T09 · Correct order, exact neutral delta, unmasked channels erhalten; ein committed evaluate.

↳ [ENG · P1 · ANM-04 · ANM-P05a · Typisierten Animation Graph mit State Machine und Pose Cache entwickeln](../tasks/ANM.md#eng-7a8e7934)
ANM-T09 · Correct order, exact neutral delta, unmasked channels erhalten; ein committed evaluate.

---

### ANM-T10 · Directional Blend Space

**Fixture:** Idle→forward/back/strafe/diagonal, sample edges, degenerate points, start/stop und missing clip.

**Oracle / Soll:** Gewichte gültig, kontinuierliche Pose, semantisch korrektes sample, declared fallback.

- [ ] Exakte Revision, Asset-Hash, Seed und Backend erfassen
- [ ] Positiv-/Negativkontrolle ausführen
- [ ] Trace/Contact/Geometry/Performance-Nachweis speichern; visuelle Abnahme getrennt

↳ [ENG · P1 · ANM-05 · ANM-P05d · 1D/2D Locomotion Blend Spaces und Phase-Sync entwickeln](../tasks/ANM.md#eng-fc48d878)
ANM-T10 · Gewichte gültig, kontinuierliche Pose, semantisch korrektes sample, declared fallback.

↳ [NEM · P1 · ANM-05 · ANM-P05c · Explizite Animation Clip Semantics und fehlende Traversal Assets inventarisieren](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/ANM.md#nem-06fb8072)
ANM-T10 · Gewichte gültig, kontinuierliche Pose, semantisch korrektes sample, declared fallback.

---

### ANM-T11 · Foot Contact Sync

**Fixture:** Walk/run/strafe transitions, ramp/stairs, moving platform, hitch über mehrere markers.

**Oracle / Soll:** FootDown/Up und authored phase konsistent; drift/penetration und anchor revision messen.

- [ ] Exakte Revision, Asset-Hash, Seed und Backend erfassen
- [ ] Positiv-/Negativkontrolle ausführen
- [ ] Trace/Contact/Geometry/Performance-Nachweis speichern; visuelle Abnahme getrennt

↳ [NEM · P0 · ANM-04 · ANM-P02b · Logische Character Animation und tatsächliche Clip-Zeit zusammenführen](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/ANM.md#nem-df47d112)
ANM-T11 · FootDown/Up und authored phase konsistent; drift/penetration und anchor revision messen.

↳ [ENG · P1 · ANM-06 · ANM-P06d · Foot Contact, Pelvis Compensation und Support-relative IK entwickeln](../tasks/ANM.md#eng-a76ecc1a)
ANM-T11 · FootDown/Up und authored phase konsistent; drift/penetration und anchor revision messen.

---

### ANM-T12 · Mantle Cancellation

**Fixture:** Valid entry/pull/exit, blocked traversal, cancel zu airborne oder respawn.

**Oracle / Soll:** Animation folgt MOV confirmed transition; cancel≠complete; keine ungeprüfte Root Motion.

- [ ] Exakte Revision, Asset-Hash, Seed und Backend erfassen
- [ ] Positiv-/Negativkontrolle ausführen
- [ ] Trace/Contact/Geometry/Performance-Nachweis speichern; visuelle Abnahme getrennt

↳ [NEM · P1 · ANM-05 · ANM-P05e · Nemisis Locomotion-/Traversal-Pose-Policy an Movement States anbinden](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/ANM.md#nem-94bc8fab)
ANM-T12 · Animation folgt MOV confirmed transition; cancel≠complete; keine ungeprüfte Root Motion.

↳ [NEM · P0 · ANM-04 · ANM-P02b · Logische Character Animation und tatsächliche Clip-Zeit zusammenführen](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/ANM.md#nem-df47d112)
ANM-T12 · Animation folgt MOV confirmed transition; cancel≠complete; keine ungeprüfte Root Motion.

---

### ANM-T13 · Retargeting

**Fixture:** Source/target rest axes, andere Limb-Längen, helper chains und fehlendes mapping.

**Oracle / Soll:** Gültige relative motion, joint ranges, foot/hand/vertex error gegen vereinbarte tolerances.

- [ ] Exakte Revision, Asset-Hash, Seed und Backend erfassen
- [ ] Positiv-/Negativkontrolle ausführen
- [ ] Trace/Contact/Geometry/Performance-Nachweis speichern; visuelle Abnahme getrennt

↳ [ENG · P1 · ANM-10 · ANM-P10c · Offline Retargeting Map und Reference-Pose-Transfer entwickeln](../tasks/ANM.md#eng-b52d4ecf)
ANM-T13 · Gültige relative motion, joint ranges, foot/hand/vertex error gegen vereinbarte tolerances.

↳ [STU · P1 · ANM-10 · ANM-P10d · Animation Graph, Blend Space und Retarget Preview in bestehenden Views integrieren](../../studio/tasks/ANM.md#stu-2dd18a4b)
ANM-T13 · Gültige relative motion, joint ranges, foot/hand/vertex error gegen vereinbarte tolerances.

---

### ANM-T14 · Two-Bone Reach

**Fixture:** Analytische direct chain, min/max reach, degenerate pole, soft limit und invalid transforms.

**Oracle / Soll:** Finite bounded pose, correct reachable/unreachable/invalid und original state bei invalid.

- [ ] Exakte Revision, Asset-Hash, Seed und Backend erfassen
- [ ] Positiv-/Negativkontrolle ausführen
- [ ] Trace/Contact/Geometry/Performance-Nachweis speichern; visuelle Abnahme getrennt

↳ [ENG · P0 · ANM-06 · ANM-P06a · Generischen Limb-/Aim-Constraint-Vertrag auf bestehender IK aufbauen](../tasks/ANM.md#eng-78637942)
ANM-T14 · Finite bounded pose, correct reachable/unreachable/invalid und original state bei invalid.

↳ [NEM · P0 · ANM-06 · ANM-P06b · Project-/A1-Hand-Constraints auf gemeinsamen Rig-Vertrag migrieren](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/ANM.md#nem-749096b0)
ANM-T14 · Finite bounded pose, correct reachable/unreachable/invalid und original state bei invalid.

---

### ANM-T15 · Rigify Multi-segment Chain

**Fixture:** Project fünf deform segments + nonuniform scales; A1 direct chain; Source oracle.

**Oracle / Soll:** Original TRS/weights/IBM erhalten, no bone stretch/axis swap; same actual weighted geometry.

- [ ] Exakte Revision, Asset-Hash, Seed und Backend erfassen
- [ ] Positiv-/Negativkontrolle ausführen
- [ ] Trace/Contact/Geometry/Performance-Nachweis speichern; visuelle Abnahme getrennt

↳ [ENG · P0 · ANM-02 · ANM-P03a · Versioniertes Skeleton-/RigDefinition-Schema und semantische IDs definieren](../tasks/ANM.md#eng-baeefb6c)
ANM-T15 · Original TRS/weights/IBM erhalten, no bone stretch/axis swap; same actual weighted geometry.

↳ [NEM · P0 · ANM-02 · ANM-P03c · A1- und Project-Rig-spezifische Daten in Rig Profiles migrieren](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/ANM.md#nem-d7abcfcd)
ANM-T15 · Original TRS/weights/IBM erhalten, no bone stretch/axis swap; same actual weighted geometry.

---

### ANM-T16 · Hand Target Error

**Fixture:** Tatsächliche authored R/L palm frames, mixed movement, stance/ADS, near reach boundary.

**Oracle / Soll:** Residual m/deg und iterations; bestehendes Project-Profil 1 mm/0,5° (nur erreichbare fixtures), Artist review getrennt.

- [ ] Exakte Revision, Asset-Hash, Seed und Backend erfassen
- [ ] Positiv-/Negativkontrolle ausführen
- [ ] Trace/Contact/Geometry/Performance-Nachweis speichern; visuelle Abnahme getrennt

↳ [NEM · P0 · ANM-06 · ANM-P06b · Project-/A1-Hand-Constraints auf gemeinsamen Rig-Vertrag migrieren](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/ANM.md#nem-749096b0)
ANM-T16 · Residual m/deg und iterations; bestehendes Project-Profil 1 mm/0,5° (nur erreichbare fixtures), Artist review getrennt.

↳ [NEM · P0 · ANM-00 · ANM-P01a · First-/Third-Person Asset- und Contact-Baseline sichern](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/ANM.md#nem-3facc224)
ANM-T16 · Residual m/deg und iterations; bestehendes Project-Profil 1 mm/0,5° (nur erreichbare fixtures), Artist review getrennt.

---

### ANM-T17 · Grip Profile Roundtrip

**Fixture:** Engine v1 JSON, neues Rig/Attachment Profile, Studio save/reopen, Game load.

**Oracle / Soll:** Identische Asset-/Socket-ID/Revision und final contact frames; invalid mapping rollback.

- [ ] Exakte Revision, Asset-Hash, Seed und Backend erfassen
- [ ] Positiv-/Negativkontrolle ausführen
- [ ] Trace/Contact/Geometry/Performance-Nachweis speichern; visuelle Abnahme getrennt

↳ [ENG · P1 · ANM-07 · ANM-P07a · GripProfile zu versioniertem Attachment-/Constraint-Asset erweitern](../tasks/ANM.md#eng-7f64a097)
ANM-T17 · Identische Asset-/Socket-ID/Revision und final contact frames; invalid mapping rollback.

↳ [NEM · P1 · ANM-07 · ANM-P07b · Nemisis Equipment-Presentation auf gemeinsame Grip-/Socket-Verträge umstellen](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/ANM.md#nem-001124b9)
ANM-T17 · Identische Asset-/Socket-ID/Revision und final contact frames; invalid mapping rollback.

---

### ANM-T18 · Equipment Attachment

**Fixture:** Body+arms+eye+item, two-hand targets, switch, multiple mesh subsets, previous/current pose.

**Oracle / Soll:** Eine konsistente Revision für alle Outputs, no cyclic ownership oder stale mount.

- [ ] Exakte Revision, Asset-Hash, Seed und Backend erfassen
- [ ] Positiv-/Negativkontrolle ausführen
- [ ] Trace/Contact/Geometry/Performance-Nachweis speichern; visuelle Abnahme getrennt

↳ [NEM · P0 · ANM-06 · ANM-P06c · Gemeinsame Body-/Arms-/Eye-/Equipment Pose Publication konsolidieren](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/ANM.md#nem-99a2caad)
ANM-T18 · Eine konsistente Revision für alle Outputs, no cyclic ownership oder stale mount.

↳ [NEM · P1 · ANM-07 · ANM-P07b · Nemisis Equipment-Presentation auf gemeinsame Grip-/Socket-Verträge umstellen](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/ANM.md#nem-001124b9)
ANM-T18 · Eine konsistente Revision für alle Outputs, no cyclic ownership oder stale mount.

---

### ANM-T19 · Action Interruption

**Fixture:** Action beginnt, dann switch/sprint/slide/respawn, visual hand pose changes.

**Oracle / Soll:** Authoritative state bleibt maßgeblich; shared normalized action time, no stale contact/action events.

- [ ] Exakte Revision, Asset-Hash, Seed und Backend erfassen
- [ ] Positiv-/Negativkontrolle ausführen
- [ ] Trace/Contact/Geometry/Performance-Nachweis speichern; visuelle Abnahme getrennt

↳ [NEM · P1 · ANM-07 · ANM-P07c · Pose Library und gemeinsame Equipment Action Timeline integrieren](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/ANM.md#nem-ecea89c4)
ANM-T19 · Authoritative state bleibt maßgeblich; shared normalized action time, no stale contact/action events.

↳ [ENG · P0 · ANM-04 · ANM-P02a · Interruptible Crossfade vom aktuellen Pose-Zustand entwickeln](../tasks/ANM.md#eng-23d9f9cf)
ANM-T19 · Authoritative state bleibt maßgeblich; shared normalized action time, no stale contact/action events.

---

### ANM-T20 · Pose Transaction Failure

**Fixture:** Missing eye/mount/grip nach sample, invalid layer/global, fehlende companion resource, failed submit.

**Oracle / Soll:** Abort/rollback eindeutig, no pending deadlock; nachfolgend gültiges sample commit.

- [ ] Exakte Revision, Asset-Hash, Seed und Backend erfassen
- [ ] Positiv-/Negativkontrolle ausführen
- [ ] Trace/Contact/Geometry/Performance-Nachweis speichern; visuelle Abnahme getrennt

↳ [ENG · P0 · ANM-01 · ANM-P01d · Native Pose-Auswertung transaktional und revisionssicher machen](../tasks/ANM.md#eng-dcb03efd)
ANM-T20 · Abort/rollback eindeutig, no pending deadlock; nachfolgend gültiges sample commit.

↳ [NEM · P0 · ANM-01 · ANM-P01e · SamplePending-Lifecycle und Remote Failure Recovery korrigieren](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/ANM.md#nem-6711b053)
ANM-T20 · Abort/rollback eindeutig, no pending deadlock; nachfolgend gültiges sample commit.

---

### ANM-T21 · Native/Ozz Parity

**Fixture:** Step/linear/cubic-resampled, loop/clamp/reverse, 30° arcs, high scale, real GLB; identical times.

**Oracle / Soll:** Joint/socket/vertex/contact error, runtime bytes und P50/P95/P99; Ozz adoption nur bei agreed quality.

- [ ] Exakte Revision, Asset-Hash, Seed und Backend erfassen
- [ ] Positiv-/Negativkontrolle ausführen
- [ ] Trace/Contact/Geometry/Performance-Nachweis speichern; visuelle Abnahme getrennt

↳ [ENG · P1 · ANM-03 · ANM-P04c · Native/Ozz-Sampling-Fassade und Qualitätsbenchmark integrieren](../tasks/ANM.md#eng-339c1330)
ANM-T21 · Joint/socket/vertex/contact error, runtime bytes und P50/P95/P99; Ozz adoption nur bei agreed quality.

↳ [ENG · P0 · ANM-00 · ANM-P04a · Animation Asset-, Pose- und Backend-Baseline erfassen](../tasks/ANM.md#eng-7bd2cb4b)
ANM-T21 · Joint/socket/vertex/contact error, runtime bytes und P50/P95/P99; Ozz adoption nur bei agreed quality.

---

### ANM-T22 · CPU/GPU Skinning Parity

**Fixture:** 64-thread group tail, weight normalization/zero, multiple skin, nonuniform scale, frame slots und previous pose.

**Oracle / Soll:** Analytische unabhängige geometry oracle plus CPU/GPU parity; no overwrite, stable revision.

- [ ] Exakte Revision, Asset-Hash, Seed und Backend erfassen
- [ ] Positiv-/Negativkontrolle ausführen
- [ ] Trace/Contact/Geometry/Performance-Nachweis speichern; visuelle Abnahme getrennt

↳ [ENG · P0 · ANM-01 · ANM-P01b · Skinning Transformräume und Normal-/Tangent-Vertrag absichern](../tasks/ANM.md#eng-6e9c8ae3)
ANM-T22 · Analytische unabhängige geometry oracle plus CPU/GPU parity; no overwrite, stable revision.

↳ [ENG · P1 · ANM-08 · ANM-P08a · Skinned PoseRevision, Palette Mapping und GPU-Fallback-Consumer härten](../tasks/ANM.md#eng-40870f5e)
ANM-T22 · Analytische unabhängige geometry oracle plus CPU/GPU parity; no overwrite, stable revision.

---

### ANM-T23 · GPU Skinning Pressure

**Fixture:** Limited VRAM, rejected palette, temporary/permanent failure, CPU fallback in 6v6.

**Oracle / Soll:** Bounded allocations, explicit reason, last valid output, no unbounded retry/permanent unnecessary CPU path.

- [ ] Exakte Revision, Asset-Hash, Seed und Backend erfassen
- [ ] Positiv-/Negativkontrolle ausführen
- [ ] Trace/Contact/Geometry/Performance-Nachweis speichern; visuelle Abnahme getrennt

↳ [ENG · P1 · ANM-08 · ANM-P08a · Skinned PoseRevision, Palette Mapping und GPU-Fallback-Consumer härten](../tasks/ANM.md#eng-40870f5e)
ANM-T23 · Bounded allocations, explicit reason, last valid output, no unbounded retry/permanent unnecessary CPU path.

↳ [ENG · P1 · ANM-08 · ANM-P08c · Animation LOD und budgetierten Actor-Scheduler definieren](../tasks/ANM.md#eng-7a32ba31)
ANM-T23 · Bounded allocations, explicit reason, last valid output, no unbounded retry/permanent unnecessary CPU path.

---

### ANM-T24 · Remote Pose Resumption

**Fixture:** Offscreen 1s, 15/30 Hz cadence, jitter, spawn/switch/hitch, variable render FPS.

**Oracle / Soll:** Absolute playback sample phase and life, no latest-state-vs-old-root mismatch, bounded pose age.

- [ ] Exakte Revision, Asset-Hash, Seed und Backend erfassen
- [ ] Positiv-/Negativkontrolle ausführen
- [ ] Trace/Contact/Geometry/Performance-Nachweis speichern; visuelle Abnahme getrennt

↳ [NEM · P1 · ANM-09 · ANM-P09b · ANM Consumer der gemeinsamen NET Presentation Timeline implementieren](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/ANM.md#nem-64f89cf9)
ANM-T24 · Absolute playback sample phase and life, no latest-state-vs-old-root mismatch, bounded pose age.

↳ [ENG · P1 · ANM-08 · ANM-P08c · Animation LOD und budgetierten Actor-Scheduler definieren](../tasks/ANM.md#eng-7a32ba31)
ANM-T24 · Absolute playback sample phase and life, no latest-state-vs-old-root mismatch, bounded pose age.

---

### ANM-T25 · Pose Event Replay

**Fixture:** Multiple crossed gait markers, equipment action replay/reconcile, mantle cancel, LOD skip.

**Oracle / Soll:** No duplicate or silently lost valid events within defined trace; gameplay not driven by render events.

- [ ] Exakte Revision, Asset-Hash, Seed und Backend erfassen
- [ ] Positiv-/Negativkontrolle ausführen
- [ ] Trace/Contact/Geometry/Performance-Nachweis speichern; visuelle Abnahme getrennt

↳ [NEM · P0 · ANM-04 · ANM-P02b · Logische Character Animation und tatsächliche Clip-Zeit zusammenführen](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/ANM.md#nem-df47d112)
ANM-T25 · No duplicate or silently lost valid events within defined trace; gameplay not driven by render events.

↳ [NEM · P1 · ANM-07 · ANM-P07c · Pose Library und gemeinsame Equipment Action Timeline integrieren](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/ANM.md#nem-ecea89c4)
ANM-T25 · No duplicate or silently lost valid events within defined trace; gameplay not driven by render events.

---

### ANM-T26 · Gameplay Pose History

**Fixture:** Same manifest tick/life/revision across headless, native/GPU render LOD, standing/crouch/traversal.

**Oracle / Soll:** Canonical gameplay shape transforms within agreed tolerance; PHY/NET read-only query and history unchanged by visual pose.

- [ ] Exakte Revision, Asset-Hash, Seed und Backend erfassen
- [ ] Positiv-/Negativkontrolle ausführen
- [ ] Trace/Contact/Geometry/Performance-Nachweis speichern; visuelle Abnahme getrennt

↳ [ENG · P1 · ANM-09 · ANM-P09a · Reduzierten Headless Gameplay-Pose-Compiler und Sampler bereitstellen](../tasks/ANM.md#eng-082833bf)
ANM-T26 · Canonical gameplay shape transforms within agreed tolerance; PHY/NET read-only query and history unchanged by visual pose.

↳ [NEM · P1 · ANM-09 · ANM-P09c · Gameplay Pose in NET Hitbox-/SRV-Consumer anbinden](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/ANM.md#nem-807e4596)
ANM-T26 · Canonical gameplay shape transforms within agreed tolerance; PHY/NET read-only query and history unchanged by visual pose.

---

### ANM-T27 · Animation Scheduling

**Fixture:** 12+ actors, workers, asset reload/cancel, mixed cadence, invalid pose during job.

**Oracle / Soll:** Serial/parallel parity, no race/stale publish, bounded scratch/queue and actual P99 critical path.

- [ ] Exakte Revision, Asset-Hash, Seed und Backend erfassen
- [ ] Positiv-/Negativkontrolle ausführen
- [ ] Trace/Contact/Geometry/Performance-Nachweis speichern; visuelle Abnahme getrennt

↳ [ENG · P1 · ANM-08 · ANM-P08d · Actor-basierte Animation Jobs an gemeinsamen Core-Scheduler anbinden](../tasks/ANM.md#eng-57ac8d86)
ANM-T27 · Serial/parallel parity, no race/stale publish, bounded scratch/queue and actual P99 critical path.

↳ [ENG · P1 · ANM-08 · ANM-P08b · Pose Scratch, vorbereitete Indices und Dirty Subtree Evaluation benchmarken](../tasks/ANM.md#eng-2dd29127)
ANM-T27 · Serial/parallel parity, no race/stale publish, bounded scratch/queue and actual P99 critical path.

---

### ANM-T28 · Studio-to-Game Asset

**Fixture:** Import→mapping→constraints→pose/clip→graph→cook→preview/game, save/reopen/cancel, native UI.

**Oracle / Soll:** Stable IDs and compatible runtime consumer; authored contact, visuals, physical GPU and owner acceptance separately documented.

- [ ] Exakte Revision, Asset-Hash, Seed und Backend erfassen
- [ ] Positiv-/Negativkontrolle ausführen
- [ ] Trace/Contact/Geometry/Performance-Nachweis speichern; visuelle Abnahme getrennt

↳ [STU · P1 · ANM-10 · ANM-P10a · Character Rig Designer mit semantischen Joints und Constraints erweitern](../../studio/tasks/ANM.md#stu-b0b70845)
ANM-T28 · Stable IDs and compatible runtime consumer; authored contact, visuals, physical GPU and owner acceptance separately documented.

↳ [STU · P1 · ANM-10 · ANM-P10d · Animation Graph, Blend Space und Retarget Preview in bestehenden Views integrieren](../../studio/tasks/ANM.md#stu-2dd18a4b)
ANM-T28 · Stable IDs and compatible runtime consumer; authored contact, visuals, physical GPU and owner acceptance separately documented.

**Vorhandene Tests weiterverwenden:**
- [tests/animation_runtime_tests.cpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tests/animation_runtime_tests.cpp)
- [tests/gltf_animation_import_tests.cpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tests/gltf_animation_import_tests.cpp)
- [tests/ozz_animation_tests.cpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tests/ozz_animation_tests.cpp)
- [tests/vulkan_skinning_parity_tests.cpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tests/vulkan_skinning_parity_tests.cpp)
- [tests/player_animation_tests.cpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/tests/player_animation_tests.cpp)
- [tests/player_skeletal_animator_tests.cpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/tests/player_skeletal_animator_tests.cpp)
- [tests/player_first_person_rig_tests.cpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/tests/player_first_person_rig_tests.cpp)
- [tests/player_hand_constraints_tests.cpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/tests/player_hand_constraints_tests.cpp)
- [tests/project_fps_cook_tests.py](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/tests/project_fps_cook_tests.py)
- [tests/project_rifle_ready_cook_tests.py](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/tests/project_rifle_ready_cook_tests.py)
- [tools/world_editor/tests/CharacterPoseContracts.cpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/tests/CharacterPoseContracts.cpp)

**ANM Keywords:** `animation` · `rigging` · `ANM` · `ozz` · `skinning` · `pose` · `constraints` · `studio` · `QA`

---

---

<a name="kapitel-14"></a>

## 🎮 Bereich 08 · Advanced Gameplay Framework

**Stand: Analyse 06.12.2026, Planung offen.** Audit 06.12.2026 · Novacore `b1d639714f68d0d472e1cf8e9c56786522a390ef` · Nemisis `2abcee7e51987c221c7bb60c9b6f2874d54ce116` · Game-Consumer-Pin `4957f2de14a10a8a49c74bc18d77e3904e5375bf` (aus bisherigen Pin-Prüfungen; Engine main ≠ Consumer).

- **Neue Tasks in Novacore** · 20
- **GPL gesamt** · 47 Tasks · 20 Befunde · 30 Regressionen
- **Neue GPL-Tasks erledigt** · 0/47 · Status-Momentaufnahme

- **GPL · neue Tasks Novacore (0/20)** · 0 %

**Keine neuen Builds, Gameplay-Replays, Performance-/WAN-/Owner-Abnahmen.** Bestehende Nachweise und Status bleiben erhalten.

<a name="kapitel-15"></a>

## 🧪 GPL · Regression und Production Gates

**Vorhandene Tests** (im Audit gelesen, nicht neu ausgeführt): `player_spawn_tests.cpp`, `player_health_tests.cpp`, `weapon_simulation_tests.cpp`, `weapon_shot_tests.cpp`, `weapon_metrics_tests.cpp`, `weapon_attachments_tests.cpp`, `dev_range_session_tests.cpp`, `match_rules_tests.cpp`, `match_codec_tests.cpp`, `hosted_match.py`, `local_facility_duel.py`. Bestehende Holster-, Health-/Damage-, Spawn-/Rewind- und Drill-Policies erhalten.

- **Neue GPL-Testfälle** · 30 · geplant
- **Neu ausgeführt** · 0
- **Hardware-/Owner-Abnahme** · offen

- [ ] G1 · Exakte Engine-/Game-/Consumer-Pins und gültige Gameplay Definition Closure
- [ ] G2 · Config-/Health-/Lifecycle-/Item-/Ability-/Effect-Contracts und Negative Tests
- [ ] G3 · Gemeinsame Policy-Replays, deterministische State-/Event-Invariants
- [ ] G4 · 1v1 vollständiger Match und manuelle Owner-Abnahme vor Expansion
- [ ] G5 · 6v6, NET WAN/Reconciliation und SRV Soak/Capacity
- [ ] G6 · 1,2-ms-Planungsbudget messen; bounded Ressourcen, kein unbeabsichtigter Cache-Rebuild
- [ ] G7 · Headless SDK/Package und Gameplay Manifest Gate
- [ ] G8 · Studio Save/Reopen/Cook/Preview und Game/Server Roundtrip, native Owner/HiDPI

### 🧪 GPL-T02 · Invalid Definition

**Fixture:** Synthetische negative/zu große Werte, falscher Typ, NaN/Inf an Domain-Grenze, fehlende Pflichtfelder.

**Oracle / Abnahme:** Vollständiger Candidate abgelehnt; keine Teilpublikation.

- [ ] Fixture und exakte Definition-/Build-Revisions erfassen
- [ ] Test ausführen, Result Trace archivieren
- [ ] Oracle und Regression vergleichen

↳ [NEM · P0 · GPL-01 · GPL-P02a · Gameplay-Definitionen vor Registry-Mutation vollständig validieren](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/GPL.md#nem-b942ecc2)
GPL-T02/T04/T05; keine ungültige Definition veröffentlicht; bisherige gültige Assets weiterhin ladbar.

↳ [ENG · P0 · GPL-02 · GPL-P02d · Typisierte Gameplay Definition Schemas und AST-Handles definieren](../tasks/GPL.md#eng-edcdf338)
GPL-T02/T03/T04/T26; immutable, rendererfreie Gameplay Definition Sets.

---
### 🧪 GPL-T03 · Config Reload Failure

**Fixture:** Gültiges Set, kaputte Syntax, ungültige Semantik, fehlende Datei; laufende Lease.

**Oracle / Abnahme:** Vorherige gültige Revision bleibt; strukturierter Fehler; Match bleibt gepinnt.

- [ ] Fixture und exakte Definition-/Build-Revisions erfassen
- [ ] Test ausführen, Result Trace archivieren
- [ ] Oracle und Regression vergleichen

↳ [ENG · P0 · GPL-01 · GPL-P02b · Semantisch transaktionalen Gameplay-Reload an AST/Core anbinden](../tasks/GPL.md#eng-916b29a5)
GPL-T03/T26: letzte gültige Revision bleibt verfügbar; keine Teilpublikation.

---
### 🧪 GPL-T04 · Duplicate Definition ID

**Fixture:** Zwei Einträge mit gleicher Stable ID; fehlender Eintrag zwischen gültigen Definitionen.

**Oracle / Abnahme:** Eindeutiger Fehler, kein stilles Überschreiben/Abschneiden.

- [ ] Fixture und exakte Definition-/Build-Revisions erfassen
- [ ] Test ausführen, Result Trace archivieren
- [ ] Oracle und Regression vergleichen

↳ [NEM · P0 · GPL-01 · GPL-P02a · Gameplay-Definitionen vor Registry-Mutation vollständig validieren](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/GPL.md#nem-b942ecc2)
GPL-T02/T04/T05; keine ungültige Definition veröffentlicht; bisherige gültige Assets weiterhin ladbar.

↳ [ENG · P0 · GPL-02 · GPL-P02d · Typisierte Gameplay Definition Schemas und AST-Handles definieren](../tasks/GPL.md#eng-edcdf338)
GPL-T02/T03/T04/T26; immutable, rendererfreie Gameplay Definition Sets.

---
### 🧪 GPL-T08 · Effective Definition Cache

**Fixture:** Unveränderte Revision über viele Ticks; anschließend gültiger Revision Swap.

**Oracle / Abnahme:** Kein unnötiger Rebuild, genau erforderliche Invalidierung; konsistente View.

- [ ] Fixture und exakte Definition-/Build-Revisions erfassen
- [ ] Test ausführen, Result Trace archivieren
- [ ] Oracle und Regression vergleichen

↳ [ENG · P1 · GPL-06 · GPL-P07b · Attachment Compatibility und revisionsbasierte Effective Definition kompilieren](../tasks/GPL.md#eng-194c07da)
GPL-T06/T07/T08; unveränderte Definition wird nicht erneut kompiliert.

↳ [ENG · P1 · GPL-09 · GPL-P09d · Gameplay Runtime Hot Paths und bounded Ressourcenbudgets messen](../tasks/GPL.md#eng-5b452559)
GPL-T08/T29; belegte Ressourcenlimits und keine unnötigen Rebuilds.

↳ [NEM · P1 · GPL-06 · GPL-P07d · Gemeinsame Equipment View Models für Menü, HUD und Presentation bereitstellen](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/GPL.md#nem-a793ab41)
GPL-T08/T25/T26; UI zeigt State/Definition desselben gültigen Profils.

---
### 🧪 GPL-T09 · Identische Item Definitions

**Fixture:** Zwei Instanzen derselben Definition, unterschiedliche Ressourcen; Equip/Unequip/Transfer.

**Oracle / Abnahme:** Individuelle State- und Instance-Identität erhalten.

- [ ] Fixture und exakte Definition-/Build-Revisions erfassen
- [ ] Test ausführen, Result Trace archivieren
- [ ] Oracle und Regression vergleichen

↳ [ENG · P0 · GPL-06 · GPL-P04c · Individuelle Item Instance IDs und Ownership-State definieren](../tasks/GPL.md#eng-e84dfc0f)
GPL-T09/T10; eindeutige Item-Identität und Lifetime.

↳ [NEM · P0 · GPL-06 · GPL-P04d · Bestehende Equipment States auf Item Instances migrieren](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/GPL.md#nem-142b7552)
GPL-T09/T11/T12/T15; bestehende akzeptierte virtuelle Spielregeln bleiben erhalten.

---
### 🧪 GPL-T10 · Inventory Transfer

**Fixture:** Gültiger Transfer, dann stale owner und volles Ziel.

**Oracle / Abnahme:** Genau ein Owner; Fehlschlag hinterlässt unveränderten State.

- [ ] Fixture und exakte Definition-/Build-Revisions erfassen
- [ ] Test ausführen, Result Trace archivieren
- [ ] Oracle und Regression vergleichen

↳ [ENG · P1 · GPL-06 · GPL-P07a · Slot-basiertes Inventory und atomare Transfers entwickeln](../tasks/GPL.md#eng-742dcdfb)
GPL-T10/T22/T29; genau ein Owner, keine unzulässigen Kopien.

---
### 🧪 GPL-T16 · Health Validation

**Fixture:** Invalid/finite Max/Current, Damage/Heal Domain, bereits eliminierter State.

**Oracle / Abnahme:** Endliche gültige Attribute, eindeutige accepted/rejected/no-op und Elimination.

- [ ] Fixture und exakte Definition-/Build-Revisions erfassen
- [ ] Test ausführen, Result Trace archivieren
- [ ] Oracle und Regression vergleichen

↳ [NEM · P0 · GPL-01 · GPL-P03a · Health-/Damage-Domäne und gültige Life-State-Übergänge absichern](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/GPL.md#nem-2b805997)
GPL-T14/T16; gültige Zustände bleiben endlich und innerhalb ihrer Domäne.

↳ [ENG · P1 · GPL-04 · GPL-P05b · Attribute Set und deterministische Modifier-Aggregation entwickeln](../tasks/GPL.md#eng-03908cbf)
GPL-T16/T17; deterministische, nachvollziehbare Attributwerte.

↳ [NEM · P1 · GPL-04 · GPL-P05d · Training- und Match-Health über gemeinsame Effect-Commit-Verträge führen](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/GPL.md#nem-b0c0c598)
GPL-T16/T17/T24; gleiche Regeln liefern gleiche Resultate; PHY/NET bleiben Query Owner.

---
### 🧪 GPL-T17 · Effect Stacking

**Fixture:** Mehrfachanwendung, Refresh, bounded stack, Ablauf, source remove und respawn.

**Oracle / Abnahme:** Dokumentierte Aggregation und einmaliger Ablauf, keine stale Tags.

- [ ] Fixture und exakte Definition-/Build-Revisions erfassen
- [ ] Test ausführen, Result Trace archivieren
- [ ] Oracle und Regression vergleichen

↳ [ENG · P1 · GPL-04 · GPL-P05c · Bounded Gameplay Effects, Lifetime und Stacking implementieren](../tasks/GPL.md#eng-b4d49799)
GPL-T17/T29; keine unbegrenzten Effect-/Timer-Listen.

↳ [ENG · P1 · GPL-04 · GPL-P05b · Attribute Set und deterministische Modifier-Aggregation entwickeln](../tasks/GPL.md#eng-03908cbf)
GPL-T16/T17; deterministische, nachvollziehbare Attributwerte.

---
### 🧪 GPL-T18 · Ability Activation

**Fixture:** Gültige/ungültige owner, Conditions, cooldown, resource/charge, doppelte Anfrage.

**Oracle / Abnahme:** Nur akzeptierte Aktivierung verbraucht Kosten genau einmal.

- [ ] Fixture und exakte Definition-/Build-Revisions erfassen
- [ ] Test ausführen, Result Trace archivieren
- [ ] Oracle und Regression vergleichen

↳ [ENG · P1 · GPL-05 · GPL-P06a · Allgemeinen Ability Lifecycle mit validierten Activation Results entwickeln](../tasks/GPL.md#eng-d645a23c)
GPL-T18/T19; Aktivierung genau einmal, keine unzulässigen Ressourcenänderungen.

↳ [NEM · P1 · GPL-05 · GPL-P06c · Bestehende Movement-Abilities schrittweise an gemeinsamen GPL-Lifecycle anbinden](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/GPL.md#nem-87322bb4)
GPL-T18/T19/T20; MOV-Regression und Owner Feel-Gate erhalten.

---
### 🧪 GPL-T19 · Ability Cancellation

**Fixture:** Abbruch vor/nach Commit, Support Loss und Life-Wechsel.

**Oracle / Abnahme:** Definierter Endzustand, kein unbeabsichtigter neuer Effekt.

- [ ] Fixture und exakte Definition-/Build-Revisions erfassen
- [ ] Test ausführen, Result Trace archivieren
- [ ] Oracle und Regression vergleichen

↳ [ENG · P1 · GPL-05 · GPL-P06a · Allgemeinen Ability Lifecycle mit validierten Activation Results entwickeln](../tasks/GPL.md#eng-d645a23c)
GPL-T18/T19; Aktivierung genau einmal, keine unzulässigen Ressourcenänderungen.

↳ [NEM · P1 · GPL-05 · GPL-P06c · Bestehende Movement-Abilities schrittweise an gemeinsamen GPL-Lifecycle anbinden](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/GPL.md#nem-87322bb4)
GPL-T18/T19/T20; MOV-Regression und Owner Feel-Gate erhalten.

---
### 🧪 GPL-T20 · Action Conflict

**Fixture:** Gleichzeitige Movement-/Equipment-/Interaction-Intents in vereinbarter Matrix.

**Oracle / Abnahme:** Deterministische Priorität und Reject Reasons; keine pauschalen neuen Einschränkungen.

- [ ] Fixture und exakte Definition-/Build-Revisions erfassen
- [ ] Test ausführen, Result Trace archivieren
- [ ] Oracle und Regression vergleichen

↳ [ENG · P1 · GPL-05 · GPL-P06b · Deterministische Action Arbitration und Channel-Policies definieren](../tasks/GPL.md#eng-0f15489b)
GPL-T20; Owner-Policy für erlaubte Kombinationen dokumentiert.

↳ [NEM · P1 · GPL-05 · GPL-P06c · Bestehende Movement-Abilities schrittweise an gemeinsamen GPL-Lifecycle anbinden](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/GPL.md#nem-87322bb4)
GPL-T18/T19/T20; MOV-Regression und Owner Feel-Gate erhalten.

---
### 🧪 GPL-T29 · Gameplay Memory Pressure

**Fixture:** Konfigurierte Capacity für Effect/Inventory/Event/Definition, Burst und fehlerhafte Eingaben.

**Oracle / Abnahme:** Begrenzte Ressourcen und klare Overflow-Policy; keine ungültige Teilmutation.

- [ ] Fixture und exakte Definition-/Build-Revisions erfassen
- [ ] Test ausführen, Result Trace archivieren
- [ ] Oracle und Regression vergleichen

↳ [ENG · P1 · GPL-09 · GPL-P09d · Gameplay Runtime Hot Paths und bounded Ressourcenbudgets messen](../tasks/GPL.md#eng-5b452559)
GPL-T08/T29; belegte Ressourcenlimits und keine unnötigen Rebuilds.

↳ [ENG · P1 · GPL-04 · GPL-P05c · Bounded Gameplay Effects, Lifetime und Stacking implementieren](../tasks/GPL.md#eng-b4d49799)
GPL-T17/T29; keine unbegrenzten Effect-/Timer-Listen.

↳ [ENG · P1 · GPL-06 · GPL-P07a · Slot-basiertes Inventory und atomare Transfers entwickeln](../tasks/GPL.md#eng-742dcdfb)
GPL-T10/T22/T29; genau ein Owner, keine unzulässigen Kopien.

↳ [ENG · P1 · GPL-08 · GPL-P08a · Typisierte Gameplay Result Events und immutable Commit Batches definieren](../tasks/GPL.md#eng-d1c73144)
GPL-T24/T25/T29; ein autoritativer Commit, mehrere read-only Consumer.

---

### 📌 Weitere kanonische Tests in den Partnerprojekten

- **GPL-T01** · Nemisis · Local/Match Parity
- **GPL-T05** · Nemisis · Unknown Class
- **GPL-T06** · Nemisis · Wrong Attachment Slot
- **GPL-T07** · Nemisis · Duplicate Attachment
- **GPL-T11** · Nemisis · Holster Policy
- **GPL-T12** · Nemisis · Action Scheduling
- **GPL-T13** · Nemisis · Gültiger Nullwert
- **GPL-T14** · Nemisis · Eliminated Character
- **GPL-T15** · Nemisis · Character Respawn
- **GPL-T21** · Nemisis · Interaction Candidate
- **GPL-T22** · Nemisis · Simultaneous Pickup
- **GPL-T23** · Nemisis · Game Mode Definition
- **GPL-T24** · Nemisis · Simultaneous Events
- **GPL-T25** · Nemisis · Event Replay
- **GPL-T26** · Nemisis · Definition Mismatch
- **GPL-T27** · Nemisis · Gameplay Replication
- **GPL-T28** · Novacore Studio · Studio Roundtrip
- **GPL-T30** · Nemisis · Vollständiger Match Replay

### 📊 Workload und Invariants

Vergleiche gleiche Profile bei 60 Hz; 120/128 Hz sind kontrollierte Evaluationskandidaten, keine neue Tickrate. 1v1 vor 6v6; Local, Bot, PrivateMatch und Hosted; Replays mit Manifest, accepted inputs, stable Entity/Life/Item IDs, Action decisions, Effect Results und State Hash. NET Loss/Jitter/WAN und SRV CPU/Memory/Soak als bestehende Gates. Keine kosmetische Änderung beeinflusst autoritative State Hashes. Finite/Domain, genau ein Item Owner, keine doppelte Mutation, alte Life ungültig, failed reload preserves revision. Gameplay CPU P99 ≤1,2 ms als vorgeschlagenes Budget im definierten 6v6-Workload, keine Messung.

↳ [ENG · P0 · GPL-12 · GPL-P01d · Gameplay Framework Contract und Headless SDK Acceptance abnehmen](../tasks/GPL.md#eng-16ac0c02)
GPL-T01–30 relevante Engine-Contracts; keine Hardware-/Owner-Abnahme erfinden.

**Historische CI (aus vorherigen SRV/ANM-Audits):** [Nemisis Headless CI](https://github.com/YoungJibbit95/Nemisis/actions/runs/47352905805) Ubuntu/Windows 59/59; [Novacore Headless](https://github.com/YoungJibbit95/Novacore-Engine/actions/runs/47498348281) Ubuntu 22/22 + installierter SDK Consumer; [Studio-Roundtrip](https://github.com/YoungJibbit95/Nemisis/actions/runs/47352905858) separat fehlgeschlagen. Game-Pin ist nicht aktueller Engine-main. Keine neuen GPL-Testläufe.

**GPL Keywords:** `gameplay` · `GPL` · `character` · `abilities` · `attributes` · `effects` · `inventory` · `interaction` · `authority` · `studio` · `QA`

---

<a name="kapitel-16"></a>

## 🧪 CORE-T01–T34 · Regressionen, Benchmarks und Production Gates

**Testplanung, noch nicht ausgeführt.**

Audit 06.12.2026 · Engine Main `b1d639714f68d0d472e1cf8e9c56786522a390ef` · Game Main `2abcee7e51987c221c7bb60c9b6f2874d54ce116` · beide Nemisis-Pins `4957f2de14a10a8a49c74bc18d77e3904e5375bf`. Codebasis der unmittelbar vorausgegangenen Fachanalyse; keine neue Implementierung oder Testausführung. Vor Arbeit erneut Revisionen/Consumer prüfen.

- **Geplante CORE-Regressionsfälle** · 34
- **Davon für diese Note relevant** · 34
- **Neue bestandene Tests** · keine
- **Production Gates** · 8

- **Neue CORE-T-Abnahmen dokumentiert (0/34)** · 0 %

---

### CORE-T01 · Entity Slot Reuse

**Fixture / Szenario:** Create A, destroy A, reuse slot B; null/dead/duplicate destroy und aliveCount.

**Soll:** A bleibt ungültig, B gültig; keine alten Components, Membership korrekt.

- [ ] CORE-T01 · Fixture und Revision dokumentiert
- [ ] CORE-T01 · Soll-Ergebnis und Trace nachgewiesen

↳ [ENG · P0 · CORE-01 · CORE-P02b · Entity Generation Wrap, Slot-Kapazität und Retirement definieren](../tasks/CORE.md#eng-acc3677a)
CORE-T01: A bleibt ungültig, B gültig; keine alten Components, Membership korrekt.

---

### CORE-T02 · Cross-World Reference

**Fixture / Szenario:** World A/B mit gleichem local index/gen, reset/move und external ref.

**Soll:** Falsche World vor Lookup/Mutation ablehnen; keine Änderung in B.

- [ ] CORE-T02 · Fixture und Revision dokumentiert
- [ ] CORE-T02 · Soll-Ergebnis und Trace nachgewiesen

↳ [ENG · P0 · CORE-01 · CORE-P02a · World-übergreifende Entity-Referenzen und World Epoch absichern](../tasks/CORE.md#eng-a709d97f)
CORE-T02: Falsche World vor Lookup/Mutation ablehnen; keine Änderung in B.

---

### CORE-T03 · Generation Wrap

**Fixture / Szenario:** Kleine injizierte Generation und Capacity/Sentinel am Grenzwert.

**Soll:** Kein alter Handle wird wieder gültig; Slot Retirement oder definierte Alternative.

- [ ] CORE-T03 · Fixture und Revision dokumentiert
- [ ] CORE-T03 · Soll-Ergebnis und Trace nachgewiesen

↳ [ENG · P0 · CORE-01 · CORE-P02b · Entity Generation Wrap, Slot-Kapazität und Retirement definieren](../tasks/CORE.md#eng-acc3677a)
CORE-T03: Kein alter Handle wird wieder gültig; Slot Retirement oder definierte Alternative.

---

### CORE-T04 · Invalid Entity Read

**Fixture / Szenario:** Null, dead, stale und fremde Entity; const und mutable reads/removes.

**Soll:** Kein Store/Create/Allocation/MutationEpoch durch ungültigen Zugriff.

- [ ] CORE-T04 · Fixture und Revision dokumentiert
- [ ] CORE-T04 · Soll-Ergebnis und Trace nachgewiesen

↳ [ENG · P0 · CORE-01 · CORE-P02c · Nicht mutierende Component Reads und Store-Registrierung trennen](../tasks/CORE.md#eng-9b6966c2)
CORE-T04: Kein Store/Create/Allocation/MutationEpoch durch ungültigen Zugriff.

---

### CORE-T05 · Missing Component Store

**Fixture / Szenario:** Gültige Entity, nicht registrierter Component Type.

**Soll:** Read und remove ohne Treffer erzeugen keinen Store; explizite ensureStore separat.

- [ ] CORE-T05 · Fixture und Revision dokumentiert
- [ ] CORE-T05 · Soll-Ergebnis und Trace nachgewiesen

↳ [ENG · P0 · CORE-01 · CORE-P02c · Nicht mutierende Component Reads und Store-Registrierung trennen](../tasks/CORE.md#eng-9b6966c2)
CORE-T05: Read und remove ohne Treffer erzeugen keinen Store; explizite ensureStore separat.

---

### CORE-T06 · Transactional Spawn

**Fixture / Szenario:** Fault Injection in jedem der zehn PlayerSpawn-Inserts und Factory-Validate.

**Soll:** Keine veröffentlichte Teil-Entity, korrektes aliveCount und Destructor Count.

- [ ] CORE-T06 · Fixture und Revision dokumentiert
- [ ] CORE-T06 · Soll-Ergebnis und Trace nachgewiesen

↳ [ENG · P0 · CORE-01 · CORE-P02d · Transaktionalen Entity Builder und Component-Lifetime-Contract entwickeln](../tasks/CORE.md#eng-d22f47f0)
CORE-T06: Keine veröffentlichte Teil-Entity, korrektes aliveCount und Destructor Count.

---

### CORE-T07 · Component Lifetime

**Fixture / Szenario:** Nontrivial, move-only/pinned, failed construction, add/replace/remove/destroy und arena reset.

**Soll:** Jedes gültige Objekt genau einmal zerstört, alignment und dokumentierte Move-Policy.

- [ ] CORE-T07 · Fixture und Revision dokumentiert
- [ ] CORE-T07 · Soll-Ergebnis und Trace nachgewiesen

↳ [ENG · P0 · CORE-01 · CORE-P02d · Transaktionalen Entity Builder und Component-Lifetime-Contract entwickeln](../tasks/CORE.md#eng-d22f47f0)
CORE-T07: Jedes gültige Objekt genau einmal zerstört, alignment und dokumentierte Move-Policy.

---

### CORE-T08 · Storage Reallocation

**Fixture / Szenario:** Reserve/growth, swap-and-pop, query borrow, structural epoch, stable/pinned storage.

**Soll:** Definierte Invalidation; stale view abgelehnt; migration consumer keine dangling pointer.

- [ ] CORE-T08 · Fixture und Revision dokumentiert
- [ ] CORE-T08 · Soll-Ergebnis und Trace nachgewiesen

↳ [ENG · P1 · CORE-02 · CORE-P05a · Hash Map, EnTT und Flecs unter identischem ECS-Workload vergleichen](../tasks/CORE.md#eng-9528e75b)
CORE-T08: Definierte Invalidation; stale view abgelehnt; migration consumer keine dangling pointer.

---

### CORE-T09 · Query Matching

**Fixture / Szenario:** Seeded mixed components, required/excluded/missing/empty pool; cached/changed queries.

**Soll:** Ergebnismenge identisch zur Referenz, keine unzulässigen Writes, query diagnostics messbar.

- [ ] CORE-T09 · Fixture und Revision dokumentiert
- [ ] CORE-T09 · Soll-Ergebnis und Trace nachgewiesen

↳ [ENG · P1 · CORE-03 · CORE-P05c · Typisierte ECS Queries, Read-/Write-Views und Filter implementieren](../tasks/CORE.md#eng-c5d59d76)
CORE-T09: Ergebnismenge identisch zur Referenz, keine unzulässigen Writes, query diagnostics messbar.

---

### CORE-T10 · Structural Commit

**Fixture / Szenario:** Deferred create/token, duplicate add, add/remove, modify-after-destroy, transaction failure.

**Soll:** Stabile Reihenfolge, atomare Gruppen, gültige Entities und events nach Commit.

- [ ] CORE-T10 · Fixture und Revision dokumentiert
- [ ] CORE-T10 · Soll-Ergebnis und Trace nachgewiesen

↳ [ENG · P1 · CORE-03 · CORE-P06b · Bounded Entity Command Buffers und deterministischen Structural Commit entwickeln](../tasks/CORE.md#eng-c6e89418)
CORE-T10: Stabile Reihenfolge, atomare Gruppen, gültige Entities und events nach Commit.

---

### CORE-T11 · Concurrent Commands

**Fixture / Szenario:** 1/2/4/8 worker, shuffled completion, bounded queues, conflicting access graph.

**Soll:** Definierter deterministischer Commit oder reject; keine data race.

- [ ] CORE-T11 · Fixture und Revision dokumentiert
- [ ] CORE-T11 · Soll-Ergebnis und Trace nachgewiesen

↳ [ENG · P1 · CORE-03 · CORE-P06b · Bounded Entity Command Buffers und deterministischen Structural Commit entwickeln](../tasks/CORE.md#eng-c6e89418)
CORE-T11: Definierter deterministischer Commit oder reject; keine data race.

---

### CORE-T12 · Invalid Parent

**Fixture / Szenario:** Missing/dead/cross-world parent, reparent keep-local/keep-world und singular affine case.

**Soll:** Ungültige Referenz abgelehnt; local/world transform contract und dirty update korrekt.

- [ ] CORE-T12 · Fixture und Revision dokumentiert
- [ ] CORE-T12 · Soll-Ergebnis und Trace nachgewiesen

↳ [ENG · P1 · CORE-03 · CORE-P06c · World-lokale Entity-Hierarchie und Dirty Transform Evaluation schneiden](../tasks/CORE.md#eng-33dd1ef3)
CORE-T12: Ungültige Referenz abgelehnt; local/world transform contract und dirty update korrekt.

---

### CORE-T13 · Hierarchy Cycle

**Fixture / Szenario:** Self-parent und längerer Zyklus, depth limit, parent removal.

**Soll:** Vor Veröffentlichung ablehnen; alte gültige Hierarchie bleibt.

- [ ] CORE-T13 · Fixture und Revision dokumentiert
- [ ] CORE-T13 · Soll-Ergebnis und Trace nachgewiesen

↳ [ENG · P1 · CORE-03 · CORE-P06c · World-lokale Entity-Hierarchie und Dirty Transform Evaluation schneiden](../tasks/CORE.md#eng-33dd1ef3)
CORE-T13: Vor Veröffentlichung ablehnen; alte gültige Hierarchie bleibt.

---

### CORE-T14 · Nonfinite Tickrate

**Fixture / Szenario:** NaN, Inf, 0, extreme rates, invalid frame/delta und fake clock.

**Soll:** Finite positive dt, bounded work, expliziter Fehler/Default, kein Endlos-Loop.

- [ ] CORE-T14 · Fixture und Revision dokumentiert
- [ ] CORE-T14 · Soll-Ergebnis und Trace nachgewiesen

↳ [ENG · P0 · CORE-01 · CORE-P04a · Fixed-Step-Konfiguration und Clock-Eingaben endlich und begrenzt validieren](../tasks/CORE.md#eng-a4d78ba3)
CORE-T14: Finite positive dt, bounded work, expliziter Fehler/Default, kein Endlos-Loop.

---

### CORE-T15 · Catch-up Overload

**Fixture / Szenario:** 100/250/400 ms hitch, variable costs, rest accumulator, zero/multiple tick.

**Soll:** Accepted/dropped/debt und executed steps sichtbar; MOV input mapping und SRV recovery policy konsistent.

- [ ] CORE-T15 · Fixture und Revision dokumentiert
- [ ] CORE-T15 · Soll-Ergebnis und Trace nachgewiesen

↳ [ENG · P0 · CORE-07 · CORE-P04b · Tick-/Presentation-Kontexte und Client-Phasen kompatibel trennen](../tasks/CORE.md#eng-9a59dc87)
CORE-T15: Accepted/dropped/debt und executed steps sichtbar; MOV input mapping und SRV recovery policy konsistent.

---

### CORE-T16 · Stop Request

**Fixture / Szenario:** Andere Thread, between ticks, repeated stop und runtime run/reset policy.

**Soll:** Threadsicherer Stop an sicherer Grenze; keine halbe Commit-Operation.

- [ ] CORE-T16 · Fixture und Revision dokumentiert
- [ ] CORE-T16 · Soll-Ergebnis und Trace nachgewiesen

↳ [ENG · P0 · CORE-07 · CORE-P04c · Threadsicheren Application Stop und exception-safe Lifecycle sicherstellen](../tasks/CORE.md#eng-0f5666b1)
CORE-T16: Threadsicherer Stop an sicherer Grenze; keine halbe Commit-Operation.

---

### CORE-T17 · Callback Exception

**Fixture / Szenario:** Injected startup/tick/frame/shutdown exception bei teilweise gestarteten services.

**Soll:** Geeignete RAII-Cleanup und Shutdown genau für gestartete Phasen; ursprünglicher Fehler nachvollziehbar.

- [ ] CORE-T17 · Fixture und Revision dokumentiert
- [ ] CORE-T17 · Soll-Ergebnis und Trace nachgewiesen

↳ [ENG · P0 · CORE-07 · CORE-P04c · Threadsicheren Application Stop und exception-safe Lifecycle sicherstellen](../tasks/CORE.md#eng-0f5666b1)
CORE-T17: Geeignete RAII-Cleanup und Shutdown genau für gestartete Phasen; ursprünglicher Fehler nachvollziehbar.

---

### CORE-T18 · Job Dependency Cycle

**Fixture / Szenario:** Cycle, missing predecessor, conflicting read/write, affinity, saturated wait.

**Soll:** Ungültiger Graph vor Ausführung reject; keine Deadlocks; Dependency/diagnostic nachvollziehbar.

- [ ] CORE-T18 · Fixture und Revision dokumentiert
- [ ] CORE-T18 · Soll-Ergebnis und Trace nachgewiesen

↳ [ENG · P1 · CORE-05 · CORE-P08a · Gemeinsame Job-Fassade und enkiTS-/Taskflow-Pilot benchmarken](../tasks/CORE.md#eng-1832aa39)
CORE-T18: Ungültiger Graph vor Ausführung reject; keine Deadlocks; Dependency/diagnostic nachvollziehbar.

---

### CORE-T19 · Job Cancellation

**Fixture / Szenario:** Cancel-before-start, during work, stale asset/world revision und error propagation.

**Soll:** Kein stale publish, gültige leases bis completion; korrekter result status.

- [ ] CORE-T19 · Fixture und Revision dokumentiert
- [ ] CORE-T19 · Soll-Ergebnis und Trace nachgewiesen

↳ [ENG · P1 · CORE-05 · CORE-P08b · Job Dependencies, Scope, Cancellation und Completion sicher ausführen](../tasks/CORE.md#eng-a02c2206)
CORE-T19: Kein stale publish, gültige leases bis completion; korrekter result status.

---

### CORE-T20 · Worker Shutdown

**Fixture / Szenario:** Slow disk/import, queued sky/capture work, shutdown during failure, world reset.

**Soll:** Join/drain vor release, kein worker use-after-free; capture backpressure semantics erhalten.

- [ ] CORE-T20 · Fixture und Revision dokumentiert
- [ ] CORE-T20 · Soll-Ergebnis und Trace nachgewiesen

↳ [ENG · P1 · CORE-05 · CORE-P08b · Job Dependencies, Scope, Cancellation und Completion sicher ausführen](../tasks/CORE.md#eng-a02c2206)
CORE-T20: Join/drain vor release, kein worker use-after-free; capture backpressure semantics erhalten.

---

### CORE-T21 · Memory Budget Exhaustion

**Fixture / Szenario:** Bounded pmr/upstream, queue payload, OOM, fallback, trace sink pressure.

**Soll:** Typed capacity/error, kein unbounded growth; peak/current/alloc count und fallback sichtbar.

- [ ] CORE-T21 · Fixture und Revision dokumentiert
- [ ] CORE-T21 · Soll-Ergebnis und Trace nachgewiesen

↳ [ENG · P1 · CORE-04 · CORE-P07b · CPU Memory Domains und Tracking Resource als gemeinsame Basis etablieren](../tasks/CORE.md#eng-68e98823)
CORE-T21: Typed capacity/error, kein unbounded growth; peak/current/alloc count und fallback sichtbar.

---

### CORE-T22 · Scratch Lifetime

**Fixture / Szenario:** Worker scratch, aligned alloc, nontrivial destructor und scope reset vor/nach completion.

**Soll:** Kein read nach reset; destructor/ownership korrekt, keine ungeplanten Fallbacks im vereinbarten Normalprofil.

- [ ] CORE-T22 · Fixture und Revision dokumentiert
- [ ] CORE-T22 · Soll-Ergebnis und Trace nachgewiesen

↳ [ENG · P1 · CORE-04 · CORE-P07c · Bounded Tick-/Frame-/Worker Scratch und Pool-/Page-Verträge implementieren](../tasks/CORE.md#eng-d4d6f9a2)
CORE-T22: Kein read nach reset; destructor/ownership korrekt, keine ungeplanten Fallbacks im vereinbarten Normalprofil.

---

### CORE-T23 · Invalid JSON Number

**Fixture / Szenario:** 01, 1., 1e, -, trailing characters, type mismatch und malformed exponent.

**Soll:** Strict grammar reject; bestehende gültige Fixtures unverändert.

- [ ] CORE-T23 · Fixture und Revision dokumentiert
- [ ] CORE-T23 · Soll-Ergebnis und Trace nachgewiesen

↳ [ENG · P0 · CORE-01 · CORE-P03b · JSON-Grammatik, Unicode, Limits und numerische Konvertierung absichern](../tasks/CORE.md#eng-5335fc4a)
CORE-T23: Strict grammar reject; bestehende gültige Fixtures unverändert.

---

### CORE-T24 · Unicode JSON

**Fixture / Szenario:** UTF-8, gültige \u-escapes und surrogate pair, invalid surrogate/control/UTF-8.

**Soll:** Gültige Unicode-Werte korrekt; ungültige kontrolliert ablehnen.

- [ ] CORE-T24 · Fixture und Revision dokumentiert
- [ ] CORE-T24 · Soll-Ergebnis und Trace nachgewiesen

↳ [ENG · P0 · CORE-01 · CORE-P03b · JSON-Grammatik, Unicode, Limits und numerische Konvertierung absichern](../tasks/CORE.md#eng-5335fc4a)
CORE-T24: Gültige Unicode-Werte korrekt; ungültige kontrolliert ablehnen.

---

### CORE-T25 · JSON Path Collision

**Fixture / Szenario:** Dotted key vs nested key, duplicate key, array indices, empty array/object und typed leaves.

**Soll:** Eindeutige strukturierte Identität; Legacy ambiguous path reject; Typen erhalten.

- [ ] CORE-T25 · Fixture und Revision dokumentiert
- [ ] CORE-T25 · Soll-Ergebnis und Trace nachgewiesen

↳ [ENG · P0 · CORE-08 · CORE-P03c · Typisierte Config Documents mit kollisionsfreier Legacy-Path-Fassade entwickeln](../tasks/CORE.md#eng-f11a56a6)
CORE-T25: Eindeutige strukturierte Identität; Legacy ambiguous path reject; Typen erhalten.

---

### CORE-T26 · Deep JSON

**Fixture / Szenario:** Nesting knapp unter/über Limit, oversized byte/token/string/array budgets.

**Soll:** Begrenzte parse/allocation, kein Teilpublizieren.

- [ ] CORE-T26 · Fixture und Revision dokumentiert
- [ ] CORE-T26 · Soll-Ergebnis und Trace nachgewiesen

↳ [ENG · P0 · CORE-01 · CORE-P03b · JSON-Grammatik, Unicode, Limits und numerische Konvertierung absichern](../tasks/CORE.md#eng-5335fc4a)
CORE-T26: Begrenzte parse/allocation, kein Teilpublizieren.

---

### CORE-T27 · Nonfinite Numeric Value

**Fixture / Szenario:** Overflow exponent, quoted 12abc, NaN/Inf via API, locale-sensitive decimals.

**Soll:** Vollständige locale-unabhängige finite/range-checked conversion; keine stille type coercion.

- [ ] CORE-T27 · Fixture und Revision dokumentiert
- [ ] CORE-T27 · Soll-Ergebnis und Trace nachgewiesen

↳ [ENG · P0 · CORE-01 · CORE-P03b · JSON-Grammatik, Unicode, Limits und numerische Konvertierung absichern](../tasks/CORE.md#eng-5335fc4a)
CORE-T27: Vollständige locale-unabhängige finite/range-checked conversion; keine stille type coercion.

---

### CORE-T28 · File Read Failure

**Fixture / Szenario:** Seek/tellg negative, short read, truncate/change, nonregular/missing/oversized file.

**Soll:** Typed error, bounded allocation und kein unvollständiger TextFile/Config publish.

- [ ] CORE-T28 · Fixture und Revision dokumentiert
- [ ] CORE-T28 · Soll-Ergebnis und Trace nachgewiesen

↳ [ENG · P0 · CORE-01 · CORE-P03a · Allgemeines readTextFile gegen Seek-/Größen-/Short-Read-Fehler härten](../tasks/CORE.md#eng-984fca49)
CORE-T28: Typed error, bounded allocation und kein unvollständiger TextFile/Config publish.

---

### CORE-T29 · Shared File Subscription

**Fixture / Szenario:** Zwei Config-Namen gleicher Pfad; unwatch einen, rewatch anderes Ziel, delete/recreate.

**Soll:** Verbleibender Watch erhält Änderungen; alte unnötige Subscription weg; error differenziert.

- [ ] CORE-T29 · Fixture und Revision dokumentiert
- [ ] CORE-T29 · Soll-Ergebnis und Trace nachgewiesen

↳ [ENG · P1 · CORE-08 · CORE-P03d · File Change Tracker mit Subscription Ownership und bounded Polling härten](../tasks/CORE.md#eng-26824f5a)
CORE-T29: Verbleibender Watch erhält Änderungen; alte unnötige Subscription weg; error differenziert.

---

### CORE-T30 · Invalid Config Reload

**Fixture / Szenario:** Valid A, invalid candidate B (syntax/schema/read), danach gültiges C, stale completion.

**Soll:** Active A bleibt verfügbar; error sichtbar; C erst nach safe commit; Competitive-Pin bleibt.

- [ ] CORE-T30 · Fixture und Revision dokumentiert
- [ ] CORE-T30 · Soll-Ergebnis und Trace nachgewiesen

↳ [ENG · P0 · CORE-08 · CORE-P03e · ConfigRegistry Last Known Good und transaktionale Publication einführen](../tasks/CORE.md#eng-98b3b884)
CORE-T30: Active A bleibt verfügbar; error sichtbar; C erst nach safe commit; Competitive-Pin bleibt.

---

### CORE-T31 · Schema Migration

**Fixture / Szenario:** Golden vN/vN+1 und unknown/duplicate IDs, invalid references, serialized Runtime vs authored IDs.

**Soll:** Validierte reproduzierbare Migration; output unchanged on error; NET wire bleibt explizit.

- [ ] CORE-T31 · Fixture und Revision dokumentiert
- [ ] CORE-T31 · Soll-Ergebnis und Trace nachgewiesen

↳ [ENG · P1 · CORE-08 · CORE-P09a · Stabile Component Schema IDs und Property Reflection Registry entwickeln](../tasks/CORE.md#eng-52df5ff5)
CORE-T31: Validierte reproduzierbare Migration; output unchanged on error; NET wire bleibt explizit.

---

### CORE-T32 · Reflection Roundtrip

**Fixture / Szenario:** Property metadata unit/range/readonly, typed edit/undo/redo/save/reopen, runtime authority denial.

**Soll:** Studio-Edits entsprechen Schema; keine unautorisierte Runtime-Mutation.

- [ ] CORE-T32 · Fixture und Revision dokumentiert
- [ ] CORE-T32 · Soll-Ergebnis und Trace nachgewiesen

↳ [ENG · P1 · CORE-08 · CORE-P09a · Stabile Component Schema IDs und Property Reflection Registry entwickeln](../tasks/CORE.md#eng-52df5ff5)
CORE-T32: Studio-Edits entsprechen Schema; keine unautorisierte Runtime-Mutation.

---

### CORE-T33 · World Isolation

**Fixture / Szenario:** Zwei Preview/Match Worlds, entity/asset refs, deferred job während Reset.

**Soll:** Keine Cross-World-/Cross-Match-Mutation, sichere Epoch und immutable leases.

- [ ] CORE-T33 · Fixture und Revision dokumentiert
- [ ] CORE-T33 · Soll-Ergebnis und Trace nachgewiesen

↳ [ENG · P0 · CORE-01 · CORE-P02a · World-übergreifende Entity-Referenzen und World Epoch absichern](../tasks/CORE.md#eng-a709d97f)
CORE-T33: Keine Cross-World-/Cross-Match-Mutation, sichere Epoch und immutable leases.

---

### CORE-T34 · Replay Under Parallelism

**Fixture / Szenario:** Gleiche accepted commands/manifest/seed, serial vs 1/2/4/8 workers, shuffled completion.

**Soll:** Same-build kanonischer State/Events reproduzierbar; first divergence bei Abweichung; cross-compiler separat.

- [ ] CORE-T34 · Fixture und Revision dokumentiert
- [ ] CORE-T34 · Soll-Ergebnis und Trace nachgewiesen

↳ [ENG · P1 · CORE-06 · CORE-P06e · System Graph Execution, Parallel Batches und deterministischen Publish-Vertrag implementieren](../tasks/CORE.md#eng-9f23abff)
CORE-T34: Same-build kanonischer State/Events reproduzierbar; first divergence bei Abweichung; cross-compiler separat.

---

### 📈 Benchmark-Matrix und Messgrenzen

Keine neue Messung ausgeführt. Die bisherigen Smoke-Tests sind funktional: `testWorldLifetime` (create/read/destroy), `testFixedStepAccumulator` (1/30 s → zwei 60-Hz-Schritte), `testFileChangeTracker` (Dateiappend erkennt Änderung), `testConfigDocument` (nested values/array paths), `testConfigRegistry` (poll nach 250 ms); `player_spawn_tests.cpp` ist Game-Consumer-Fixture. Neue Contracts isoliert aufbauen und bestehende erhalten.

| Dimension | Geplanter Testumfang |
| --- | --- |
| Entities | 12 / 256 / 1.024 / 10.000 / 50.000 / 100.000 synthetisch; tatsächliche Player-/Camera-World separat |
| Component Types | 4 / 16 / 64 / 128, sparse und dense coverage, zusätzlicher Destroy-Scan Vergleich |
| Workloads | Create/Destroy, add/remove, random lookup, dense iteration, multi query, churn, hierarchy, parallel iteration, serialization/reset |
| Backend | Hash Map Referenz, EnTT Pilot, repräsentativer Flecs-/Archetype-Vergleich; eigene Sparse Sets nur falls sinnvoll |
| Workers | 1/2/4/8, mehr nur wenn Hardware und Profil sinnvoll; disjunkte batches, grain size/queue overhead |
| Build | Windows/Linux Release, CPU-Sanitizer-Varianten separat; exakte compiler/flags/asset/seed revisions |
| Metrics | P50/P95/P99, current/peak bytes, allocation count, query matches, structural changes, queue wait, critical path, fallback, deadline/drop time |

**Hypothetische Rechenmodelle aus der Analyse:** 50.000 Records mit 52 B Hot Data + 160 B Cold Data = ca. 10,11 MiB adressierter Record-Bereich; nur Hot Data ≈ 2,48 MiB. Das ist kein gemessener Hash-Map-Speicher oder Cache-Line-Transfer. Amdahl-Beispiel: serielle 6 ms, 20 % serieller Anteil, 4 ideale Worker, +0,2 ms Scheduling → 2,6 ms bzw. ≈2,31× theoretischer Speedup. Kein gemessener Novacore-Wert. 250-ms Clamp → nominal 15/30/32 Ticks bei 60/120/128 Hz (leerer Accumulator, Rundung beachten), 165 FPS entsprechen 6,06 ms. Nicht alle parallel laufenden CPU/GPU-Kosten summieren.

- **Client Framebudget bei 165 FPS (Rechnung)** · 6,06 | ms
- **Framework-/Scheduling-Overhead P99 (Zielkandidat)** · ≤0,15 | ms
- **Synthetische Entity-Skalierungsstufen** · 6
- **Tatsächliche neue CORE-Benchmarks** · ausstehend

Planungsziel: ≤0,15 ms CPU P99 Core Scheduling/Framework Overhead im definierten Client-Workload, Query Dispatch getrennt von Systemarbeit, bounded structural commit, kein ungeplanter heap fallback im vereinbarten Scratch-Normalprofil, keine falschen Cross-World-Zugriffe, bounded worker queues, keine unbehandelten Jobabbrüche oder unerwarteten World Lifetime Leaks im Soak. Referenzhardware und Budget je Workload erst festlegen. Kein 165-FPS-Versprechen.

- **ASan** · Ungültige CPU-Speicherzugriffe
- **UBSan** · Undefinierte Operationen
- **TSan** · Geeignete CPU race/parallel tests, nicht blind Vulkan/Treiber-Läufe gleichsetzen
- **Fuzzing** · Parser, serialization, entity commands, capacity und depth
- **Property / Fault Injection** · Generation, lifetime, query sets, allocations, IO, job errors, partial startup
- **Replay / Soak** · Same-build, worker count, cross-compiler/-architecture getrennt, repeated world reset, resource stability

Same-build state hash ist ein wertvoller Nachweis, kein automatischer Beweis cross-platform bitwise determinism. Unterscheide Same Build, Different Worker Count, Different Compiler, Different Architecture, Network Compatibility; Numeric tolerances und State-/Event-Invariants definieren. Vorhandene CI: Engine Ubuntu 22/22 + installed SDK 1/1, Game Ubuntu/Windows 59/59 am Consumer-Pin (frühere geprüfte Runs); separate native Studio-Software-Vulkan-Abnahme fehlgeschlagen. Keine dieser Messungen ist neu ausgeführt oder ersetzt neue CORE/GPU-/Owner-Gates.

---

### 🚦 Acht Production Gates

- **G1 · Revision / Baseline** · Engine, Game, zwei Pins, compiler/hardware und funktionale Ausgangstests; neue Benchmarks getrennt.
- **G2 · Core Correctness** · CORE-T01–T17, T23–T30, fault injection und bounded parser/IO; keine partial commits.
- **G3 · ECS Backend Decision** · Identischer workload, query correctness, pointer/constructor/destructor/membership, measured decision.
- **G4 · Jobs / Concurrency** · CORE-T11/T18–T22/T34, serial vs workers, cycle/cancel/scope/race, keine Jolt-Parallelisierung ohne PHY-Gate.
- **G5 · Schema / Memory** · CORE-T21/T22/T25/T31/T32, memory high-water, leases, typed schema migrations.
- **G6 · SDK / Headless** · Private dependencies, minimal Core/ECS, installed SDK, actual link dependencies, Game-Pin compatibility.
- **G7 · Game / Studio Consumer** · Local/Private/Hosted 1v1/6v6, real loading/stop/config, Studio-to-Game-to-Headless; native/GPU/Owner separat.
- **G8 · Scale / Production** · Synthetische 12–100k Entities plus tatsächlicher Workload, P99/alloc/peak/worker traces, soak, sanitizers und replay; keine offene ungeklärte Invariant.

- [ ] G1 · Revision / Baseline · Nachweis offen
- [ ] G2 · Core Correctness · Nachweis offen
- [ ] G3 · ECS Backend Decision · Nachweis offen
- [ ] G4 · Jobs / Concurrency · Nachweis offen
- [ ] G5 · Schema / Memory · Nachweis offen
- [ ] G6 · SDK / Headless · Nachweis offen
- [ ] G7 · Game / Studio Consumer · Nachweis offen
- [ ] G8 · Scale / Production · Nachweis offen

↳ [ENG · P0 · CORE-12 · CORE-P01c · Core-/ECS-Contract, Benchmark, Sanitizer und SDK-Acceptance durchführen](../tasks/CORE.md#eng-ca416fc3)
CORE-T01–34; reproduzierbare Core-Evidenz, gemessene Kapazitäts-/Memory-/Performancegrenzen, keine fiktiven Ergebnisse.

**Vorhandene CI (früher geprüft, nicht neu ausgeführt):**
- [Novacore Headless CI 22/22 + installed SDK 1/1](https://github.com/YoungJibbit95/Novacore-Engine/actions/runs/47498348281)
- [Nemisis Headless CI 59/59 Ubuntu und Windows](https://github.com/YoungJibbit95/Nemisis/actions/runs/47352905805)
- [Separat fehlgeschlagener nativer Studio-/Software-Vulkan-Roundtrip](https://github.com/YoungJibbit95/Nemisis/actions/runs/47352905858)

**Testquellen:**
- [`tests/novacore_smoke_tests.cpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tests/novacore_smoke_tests.cpp)
- [`cmake/Tests.cmake`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/cmake/Tests.cmake)
- [`tests/hosted_match.py`](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/tests/hosted_match.py)
- [`game/src/player/PlayerSpawn.cpp`](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/player/PlayerSpawn.cpp)

**CORE Keywords:** `CORE` · `QA` · `ASan` · `UBSan` · `TSan` · `fuzzing` · `fault injection` · `replay` · `benchmark`

---

**🏷️ Keywords:** `Novacore` · `engine` · `qa` · `benchmarks`

---

<a name="kapitel-17"></a>

## 🧪 WLD · QA, Regressionen und Production Gates

**Veröffentlichte CI-Evidenz, im vorangegangenen World-Audit anhand Job-Logs überprüft:**

| Lauf / Datum | Ergebnis | Beleg |
| --- | --- | --- |
| Novacore Ubuntu Headless · 05.12.2026 | 22/22; WorldDocument, WorldSurface, WorldJSON, Editor CPU/Input/Assets bestanden; Installed SDK Consumer 1/1 | [Job 145606474150](https://github.com/YoungJibbit95/Novacore-Engine/actions/runs/47498348281/job/145606474150) |
| Nemisis Ubuntu Headless · 04.12.2026 | 59/59 inkl. authored world | [Job 145109750763](https://github.com/YoungJibbit95/Nemisis/actions/runs/47352905805/job/145109750763) |
| Nemisis Windows Headless · 04.12.2026 | 59/59 inkl. authored world | [Job 145109750548](https://github.com/YoungJibbit95/Nemisis/actions/runs/47352905805/job/145109750548) |
| Nemisis Native Studio · 04.12.2026 | fehlgeschlagen: `Editor exited before construction`; Ursache offen | [Job 145109749214](https://github.com/YoungJibbit95/Nemisis/actions/runs/47352905858/job/145109749214) |

Kein neu ausgeführter Build oder Test. Native Software-Vulkan-/GPU-/Owner-Gates getrennt. Nysa Editor Map Test ist im CMake registriert, sein aktueller grüner nativer Lauf wurde nicht nachgewiesen. Headless Game verwendet Consumer-Pin; nicht automatisch mit Engine Main gleichsetzen.

**Benchmark-Matrix (Vorschläge, nicht gemessen):** Objects 100/1k/10k/50k/100k; static colliders vorhandene Maps +512/4096/16384 synthetisch; XZ cells16/32/64m; foliage1k/10k/100k; 1/2/12 players; 1080/1440/2160p; 60/144/165fps; Windows/Linux Release, definierte Referenz-CPU/GPU/Treiber, exact pins, fixed camera route day/night, cold/warm cache. Synthetische Workloads überschreiten teilweise bestehende 4096/Physics limits; erst passende neue Profile erlauben. Metriken: p50/p95/p99, GPU pass timestamps, CPU critical path, submitted/culled instances/indices/draws, unique CPU/GPU bytes/peak/residency, queue age, map load-to-ready, cancellation latency, cache hit, allocated/retired resources. Ziele zur Evaluation: world scene update P99 <=0,20ms; extraction <=0,25ms; visibility/batch prep <=0,30ms; keine ungeplante synchrone IO während Playing. RND-Zeiten nicht doppelt zählen; 165 FPS = 6,06 ms Frameintervall, kein gemessener FPS. Visual-only edits ändern gameplay hash nicht; actual collision/manifest fully resident before Playing. Hardware und Owner-Abnahme offen.

- **Neue WLD-Testnachweise · 0 von 15 in diesem Projekt ausgeführt** · 0 %

Die Progress-Bar bezeichnet ausschließlich die neuen Prüffälle aus dieser Planung; historische CI nicht als neu ausgeführt zählen.

### Testindex 01–36

| Test | Owner | Szenario |
| --- | --- | --- |
| WLD-T01 | ⚙️ Novacore | World Schema 1–4 |
| WLD-T02 | 🎮 Nemisis | Engine-/Game-Pin-Mismatch |
| WLD-T03 | ⚙️ Novacore | Schema Migration |
| WLD-T04 | ⚙️ Novacore | Duplicate Object ID |
| WLD-T05 | 🎮 Nemisis | Persistent Object Identity |
| WLD-T06 | ⚙️ Novacore | Parent Hierarchy |
| WLD-T07 | ⚙️ Novacore | Hierarchy Cycle |
| WLD-T08 | ⚙️ Novacore | Prefab Instance |
| WLD-T09 | ⚙️ Novacore | Prefab Overrides |
| WLD-T10 | 🎮 Nemisis | Mesh Collision |
| WLD-T11 | 🛠️ Studio | Compound Geometry |
| WLD-T12 | 🎮 Nemisis | Unsupported Collision Transform |
| WLD-T13 | 🎮 Nemisis | Spawn Clearance |
| WLD-T14 | 🎮 Nemisis | Spawn an Geometry Seam |
| WLD-T15 | ⚙️ Novacore | World Bounds |
| WLD-T16 | 🎮 Nemisis | Nysa Native Roundtrip |
| WLD-T17 | 🎮 Nemisis | Native Promotion |
| WLD-T18 | 🎮 Nemisis | Cook Source Protection |
| WLD-T19 | ⚙️ Novacore | Incremental Cook |
| WLD-T20 | ⚙️ Novacore | Spatial Index |
| WLD-T21 | 🛠️ Studio | Accelerated Picking |
| WLD-T22 | ⚙️ Novacore | Cell Boundary |
| WLD-T23 | 🎮 Nemisis | Streaming Cancellation |
| WLD-T24 | 🎮 Nemisis | Gameplay Residency |
| WLD-T25 | ⚙️ Novacore | Shared Geometry |
| WLD-T26 | 🎮 Nemisis | Material Variant |
| WLD-T27 | ⚙️ Novacore | Instanced Rendering |
| WLD-T28 | 🎮 Nemisis | LOD Transition |
| WLD-T29 | 🎮 Nemisis | Terrain Seam |
| WLD-T30 | ⚙️ Novacore | Foliage Seed |
| WLD-T31 | 🛠️ Studio | Construction Undo/Redo |
| WLD-T32 | 🎮 Nemisis | Gameplay Marker |
| WLD-T33 | 🎮 Nemisis | Gameplay Manifest |
| WLD-T34 | 🛠️ Studio | Native Studio Roundtrip |
| WLD-T35 | 🎮 Nemisis | 6v6 Map Performance |
| WLD-T36 | ⚙️ Novacore | World Load/Unload Soak |

### WLD-T01 · World Schema 1–4

**Szenario:** Minimal- und reale fixtures in supported reader/writer, legacy v1–3 und v4 optional collision override.

**Erwartung / Abnahme:** Alle unterstützten versionen roundtrip semantisch gleich; nicht unterstützte Version explizit abgelehnt.

- [ ] WLD-T01 Fixture / Revision festlegen
- [ ] Test ausführen, Resultat und Artefakte sichern
- [ ] Abnahme bzw. Failure reproduzierbar dokumentieren

↳ [ENG · P0 · WLD-01 · WLD-P02a · World-Schema- und Consumer-Capabilities explizit verhandeln](../tasks/WLD.md#eng-8a00365f)
Zugehöriger Auftrag für WLD-T01. WLD-T01–04; Unsupported schema ohne Datenverlust; #128-/Pin-Aktualisierung nur nach eigenem Gate.

↳ [NEM · P0 · WLD-01 · WLD-P02c · World-Schema-4-Consumer-Gate am tatsächlichen Game-/Studio-Pin durchführen](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/WLD.md#nem-743e66c1)
Zugehöriger Auftrag für WLD-T01. WLD-T01/T02/T10/T12/T34; aktuelle v3-Policy bleibt bis zur freigegebenen v4-Adoption erhalten.

### WLD-T03 · Schema Migration

**Szenario:** V1–4 → typed source, re-export, invalid migration und unknown field policy.

**Erwartung / Abnahme:** Alle fachlich relevanten alten Daten erhalten; candidate failure unchanged.

- [ ] WLD-T03 Fixture / Revision festlegen
- [ ] Test ausführen, Resultat und Artefakte sichern
- [ ] Abnahme bzw. Failure reproduzierbar dokumentieren

↳ [ENG · P1 · WLD-02 · WLD-P04a · Versioniertes World Source Model und stabile Object-Indizes definieren](../tasks/WLD.md#eng-8a659687)
Zugehöriger Auftrag für WLD-T03. WLD-T03–05/T15; kein typeid-/runtime-handle im dauerhaften Format; korrektes, transaktionales Load.

↳ [ENG · P1 · WLD-02 · WLD-P04c · World-Settings und per-Consumer Validation Profiles kompilieren](../tasks/WLD.md#eng-8aec5e1e)
Zugehöriger Auftrag für WLD-T03. WLD-T02/T03/T13/T15/T32/T33; eindeutige Status statt Saved=Playable.

### WLD-T04 · Duplicate Object ID

**Szenario:** Doppelte ID in WorldJSON, prefab expansion, native/overlay ID collision und malformed ID.

**Erwartung / Abnahme:** Keine doppelte persistent identity, keine teilweise World.

- [ ] WLD-T04 Fixture / Revision festlegen
- [ ] Test ausführen, Resultat und Artefakte sichern
- [ ] Abnahme bzw. Failure reproduzierbar dokumentieren

↳ [ENG · P0 · WLD-01 · WLD-P02a · World-Schema- und Consumer-Capabilities explizit verhandeln](../tasks/WLD.md#eng-8a00365f)
Zugehöriger Auftrag für WLD-T04. WLD-T01–04; Unsupported schema ohne Datenverlust; #128-/Pin-Aktualisierung nur nach eigenem Gate.

↳ [ENG · P1 · WLD-02 · WLD-P04a · Versioniertes World Source Model und stabile Object-Indizes definieren](../tasks/WLD.md#eng-8a659687)
Zugehöriger Auftrag für WLD-T04. WLD-T03–05/T15; kein typeid-/runtime-handle im dauerhaften Format; korrektes, transaktionales Load.

↳ [NEM · P0 · WLD-01 · WLD-P03a · Prototype- und Match-Textreader mit kumulierten Budgets härten](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/WLD.md#nem-52a093a3)
Zugehöriger Auftrag für WLD-T04. WLD-T02/T04/T15/T33; ungültiger Kandidat wird vollständig abgelehnt; normale Maps bleiben lesbar.

### WLD-T06 · Parent Hierarchy

**Szenario:** Rotierter Parent, nonuniform scale, child transform und keep-world/keep-local reparent.

**Erwartung / Abnahme:** Authoring, render, query and world transform erfüllen selben vereinbarten Vertrag.

- [ ] WLD-T06 Fixture / Revision festlegen
- [ ] Test ausführen, Resultat und Artefakte sichern
- [ ] Abnahme bzw. Failure reproduzierbar dokumentieren

↳ [ENG · P1 · WLD-02 · WLD-P04b · Authored Hierarchies und Layer an CORE-Transformgraph anbinden](../tasks/WLD.md#eng-b38b9832)
Zugehöriger Auftrag für WLD-T06. WLD-T06/T07; korrekte Bounds/Render/Collision/Editor-Transforms ohne zweiten Evaluator.

### WLD-T07 · Hierarchy Cycle

**Szenario:** Self parent, cross-world, missing parent, tief verschachtelter cycle.

**Erwartung / Abnahme:** Validation rejects before publication, prior revision unchanged.

- [ ] WLD-T07 Fixture / Revision festlegen
- [ ] Test ausführen, Resultat und Artefakte sichern
- [ ] Abnahme bzw. Failure reproduzierbar dokumentieren

↳ [ENG · P1 · WLD-02 · WLD-P04b · Authored Hierarchies und Layer an CORE-Transformgraph anbinden](../tasks/WLD.md#eng-b38b9832)
Zugehöriger Auftrag für WLD-T07. WLD-T06/T07; korrekte Bounds/Render/Collision/Editor-Transforms ohne zweiten Evaluator.

### WLD-T08 · Prefab Instance

**Szenario:** Zwei Door/Room-Prefabs aus derselben immutable definition, getrennte instance id.

**Erwartung / Abnahme:** Independent transform/state, shared definition, keine doppelte local id.

- [ ] WLD-T08 Fixture / Revision festlegen
- [ ] Test ausführen, Resultat und Artefakte sichern
- [ ] Abnahme bzw. Failure reproduzierbar dokumentieren

↳ [ENG · P1 · WLD-03 · WLD-P04d · Persistente Prefab-Definitionen, lokale IDs und zulässige Overrides entwickeln](../tasks/WLD.md#eng-447f04cf)
Zugehöriger Auftrag für WLD-T08. WLD-T08/T09; zwei Instanzen eines Door/Room-Prefabs unabhängig; AST-09 bleibt Cooker-Owner.

↳ [ENG · P1 · WLD-04 · WLD-P04f · Immutable WorldResource und transaktionale WorldInstance-Instanziierung schneiden](../tasks/WLD.md#eng-c345af49)
Zugehöriger Auftrag für WLD-T08. WLD-T08/T23/T24/T36; keine veralteten handles oder partial world publication.

↳ [NEM · P1 · WLD-11 · WLD-P04g · Frontier Yard als modularen Prefab-/Material-Consumer pilotieren](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/WLD.md#nem-5d5a8248)
Zugehöriger Auftrag für WLD-T08. WLD-T08/T10/T11/T25/T26/T34; bestehende 81 Objekt-Records als Referenz, kein Verlust.

### WLD-T09 · Prefab Overrides

**Szenario:** Exposed material/transform fields vs protected collision, invalid override/nested cycles.

**Erwartung / Abnahme:** Nur validierte overrides; revisions/reimport keine verlorenen IDs.

- [ ] WLD-T09 Fixture / Revision festlegen
- [ ] Test ausführen, Resultat und Artefakte sichern
- [ ] Abnahme bzw. Failure reproduzierbar dokumentieren

↳ [ENG · P1 · WLD-03 · WLD-P04d · Persistente Prefab-Definitionen, lokale IDs und zulässige Overrides entwickeln](../tasks/WLD.md#eng-447f04cf)
Zugehöriger Auftrag für WLD-T09. WLD-T08/T09; zwei Instanzen eines Door/Room-Prefabs unabhängig; AST-09 bleibt Cooker-Owner.

↳ [STU · P1 · WLD-10 · WLD-P04h · World Outliner, Layers und Prefab-Overrides im bestehenden World Workspace integrieren](../../studio/tasks/WLD.md#stu-b48bda7c)
Zugehöriger Auftrag für WLD-T09. WLD-T05–09/T31; backendneutrale Editor-API, keine private ECS Store-Mutation.

### WLD-T15 · World Bounds

**Szenario:** Off-origin rotated scaled mesh, background außerhalb playable bounds, extreme coords.

**Erwartung / Abnahme:** Conservative transformed render bounds, explizite gameplay/recovery envelope.

- [ ] WLD-T15 Fixture / Revision festlegen
- [ ] Test ausführen, Resultat und Artefakte sichern
- [ ] Abnahme bzw. Failure reproduzierbar dokumentieren

↳ [ENG · P0 · WLD-01 · WLD-P02b · Playable-, Collision-, Render- und Recovery-Bounds trennen](../tasks/WLD.md#eng-835a8343)
Zugehöriger Auftrag für WLD-T15. WLD-T15; mathematische Referenz und validierte Recovery Bounds; keine Änderung an bewusst getrenntem Hintergrund.

↳ [ENG · P1 · WLD-02 · WLD-P04c · World-Settings und per-Consumer Validation Profiles kompilieren](../tasks/WLD.md#eng-8aec5e1e)
Zugehöriger Auftrag für WLD-T15. WLD-T02/T03/T13/T15/T32/T33; eindeutige Status statt Saved=Playable.

### WLD-T19 · Incremental Cook

**Szenario:** No-op, material, spawn, collider, prefab, terrain cell change; cache key und closure.

**Erwartung / Abnahme:** Nur betroffene Outputs re-cook; stale cache erkannt; publication atomic.

- [ ] WLD-T19 Fixture / Revision festlegen
- [ ] Test ausführen, Resultat und Artefakte sichern
- [ ] Abnahme bzw. Failure reproduzierbar dokumentieren

↳ [ENG · P1 · WLD-04 · WLD-P06a · World-Cook-Rezepte und fachliche Dependency-/Invalidierungsregeln festlegen](../tasks/WLD.md#eng-e7e7445a)
Zugehöriger Auftrag für WLD-T19. WLD-T18/T19/T33; keine zweite AST-Cooking-/DDC-Runtime.

↳ [ENG · P1 · WLD-04 · WLD-P09a · Gameplay-/Visual-World-Package und getrennte Revisionsverträge spezifizieren](../tasks/WLD.md#eng-776a2f5e)
Zugehöriger Auftrag für WLD-T19. WLD-T19/T24/T33; manifest mismatch vor Playing erkennen; AST/SRV/NET Tasks bleiben kanonisch.

↳ [STU · P1 · WLD-10 · WLD-P06g · World Cell-, Cook- und Residency-Inspector in Diagnostics integrieren](../../studio/tasks/WLD.md#stu-2e7c0d73)
Zugehöriger Auftrag für WLD-T19. WLD-T19/T22–24/T34; visual overlay entspricht tatsächlichem Cell State.

### WLD-T20 · Spatial Index

**Szenario:** Frustum/overlap candidate tests gegen brute force bei large/rotated objects, updates und cross-cell.

**Erwartung / Abnahme:** Keine fehlenden gültigen Kandidaten, bounded traversal; counts/times dokumentiert.

- [ ] WLD-T20 Fixture / Revision festlegen
- [ ] Test ausführen, Resultat und Artefakte sichern
- [ ] Abnahme bzw. Failure reproduzierbar dokumentieren

↳ [ENG · P1 · WLD-05 · WLD-P05a · World-Bounds-Index und statische/räumliche Membership-Verträge definieren](../tasks/WLD.md#eng-96b21e4d)
Zugehöriger Auftrag für WLD-T20. WLD-T15/T20/T22; kein false negative in definierten konservativen Query-Fixtures.

↳ [ENG · P1 · WLD-05 · WLD-P05c · World-Cook-Ranges und räumlich kohärente Geometry Clusters vorbereiten](../tasks/WLD.md#eng-f37a5128)
Zugehöriger Auftrag für WLD-T20. WLD-T20/T25/T27/T35; keine abgeschnittenen sichtbaren Dreiecke; keine zweite RND visibility implementation.

### WLD-T22 · Cell Boundary

**Szenario:** Negative coords, boundary-crossing object, empty cells, vertical floors, large shared mesh.

**Erwartung / Abnahme:** Ein logical owner, vollständige conservative refs, keine duplicate entities/colliders.

- [ ] WLD-T22 Fixture / Revision festlegen
- [ ] Test ausführen, Resultat und Artefakte sichern
- [ ] Abnahme bzw. Failure reproduzierbar dokumentieren

↳ [ENG · P1 · WLD-06 · WLD-P06b · World-Cell-Schema, eindeutige Owner- und Overlap-Referenzen entwickeln](../tasks/WLD.md#eng-5a77b6a5)
Zugehöriger Auftrag für WLD-T22. WLD-T22/T24; jede authored Instanz genau einmal logisch vorhanden.

↳ [ENG · P1 · WLD-07 · WLD-P07a · World-Instance-Extraction an persistente RND Scene anbinden](../tasks/WLD.md#eng-32dc42eb)
Zugehöriger Auftrag für WLD-T22. WLD-T22/T25/T27/T35; RND Scene ist kanonischer Render-Owner.

### WLD-T25 · Shared Geometry

**Szenario:** Viele identische meshes/props mit unterschiedlichem transform, CPU/GPU unique byte counts.

**Erwartung / Abnahme:** Keine unnötige Geometriekopie bei kompatiblem layout; tatsächliche sharing nachgewiesen.

- [ ] WLD-T25 Fixture / Revision festlegen
- [ ] Test ausführen, Resultat und Artefakte sichern
- [ ] Abnahme bzw. Failure reproduzierbar dokumentieren

↳ [ENG · P1 · WLD-07 · WLD-P07b · World Instance Batch Compatibility und RND-Consumer-Gates definieren](../tasks/WLD.md#eng-99116f30)
Zugehöriger Auftrag für WLD-T25. WLD-T25/T27/T35; keine ausgelassenen Draws, kein behaupteter FPS-Gewinn vor Messung.

↳ [ENG · P1 · WLD-07 · WLD-P07a · World-Instance-Extraction an persistente RND Scene anbinden](../tasks/WLD.md#eng-32dc42eb)
Zugehöriger Auftrag für WLD-T25. WLD-T22/T25/T27/T35; RND Scene ist kanonischer Render-Owner.

↳ [NEM · P1 · WLD-11 · WLD-P04g · Frontier Yard als modularen Prefab-/Material-Consumer pilotieren](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/WLD.md#nem-5d5a8248)
Zugehöriger Auftrag für WLD-T25. WLD-T08/T10/T11/T25/T26/T34; bestehende 81 Objekt-Records als Referenz, kein Verlust.

### WLD-T27 · Instanced Rendering

**Szenario:** 1k/10k repeated modules, different material/LOD/pass, shadow and color reference.

**Erwartung / Abnahme:** Draw batch correct; keine fehlenden Instanzen; counts, CPU/GPU measured.

- [ ] WLD-T27 Fixture / Revision festlegen
- [ ] Test ausführen, Resultat und Artefakte sichern
- [ ] Abnahme bzw. Failure reproduzierbar dokumentieren

↳ [ENG · P1 · WLD-07 · WLD-P07b · World Instance Batch Compatibility und RND-Consumer-Gates definieren](../tasks/WLD.md#eng-99116f30)
Zugehöriger Auftrag für WLD-T27. WLD-T25/T27/T35; keine ausgelassenen Draws, kein behaupteter FPS-Gewinn vor Messung.

↳ [ENG · P1 · WLD-05 · WLD-P05c · World-Cook-Ranges und räumlich kohärente Geometry Clusters vorbereiten](../tasks/WLD.md#eng-f37a5128)
Zugehöriger Auftrag für WLD-T27. WLD-T20/T25/T27/T35; keine abgeschnittenen sichtbaren Dreiecke; keine zweite RND visibility implementation.

### WLD-T30 · Foliage Seed

**Szenario:** Same seed/profile across cell cook/re-cook; 1k/10k/100k records; exclusions und shared edges.

**Erwartung / Abnahme:** Identische canonical placement, no duplicates, Deko ändert gameplay hash nicht.

- [ ] WLD-T30 Fixture / Revision festlegen
- [ ] Test ausführen, Resultat und Artefakte sichern
- [ ] Abnahme bzw. Failure reproduzierbar dokumentieren

↳ [ENG · P1 · WLD-08 · WLD-P08b · Deterministische Foliage Species, Placement Masks und Cell Records definieren](../tasks/WLD.md#eng-aa55528e)
Zugehöriger Auftrag für WLD-T30. WLD-T30/T24/T35; deterministische placement und collision independence.

↳ [NEM · P1 · WLD-08 · WLD-P08e · Nysa-Biome und Lore Environment Profiles datengetrieben migrieren](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/WLD.md#nem-bb258076)
Zugehöriger Auftrag für WLD-T30. WLD-T30/T33/T35; reproduzierbare Profile, keine ungewollte Map-Identitätsänderung.

### WLD-T36 · World Load/Unload Soak

**Szenario:** Repeated World load/switch/unload/shutdown, shared asset leases, in-flight jobs, GPU retire.

**Erwartung / Abnahme:** Bounded high-water, no stale references or unintended leaked lifetime records within profile.

- [ ] WLD-T36 Fixture / Revision festlegen
- [ ] Test ausführen, Resultat und Artefakte sichern
- [ ] Abnahme bzw. Failure reproduzierbar dokumentieren

↳ [ENG · P0 · WLD-12 · WLD-P01b · World-Contract-, Cook-, Spatial- und Resource-Acceptance durchführen](../tasks/WLD.md#eng-af3ecbf5)
Zugehöriger Auftrag für WLD-T36. G1–G8; keine Produktionsfreigabe ohne alle erforderlichen fachlichen Gates.

↳ [NEM · P0 · WLD-12 · WLD-P10b · Nemisis World- und 6v6-Consumer-Acceptance abnehmen](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/WLD.md#nem-8903ddff)
Zugehöriger Auftrag für WLD-T36. WLD-T24/T33–36; kein Freigabeversprechen bei fehlender Consumer-/Owner-Abnahme.

↳ [STU · P0 · WLD-12 · WLD-P10c · World Studio-to-Game-to-Server Roundtrip und Owner-Abnahme durchführen](../../studio/tasks/WLD.md#stu-f389b34c)
Zugehöriger Auftrag für WLD-T36. WLD-T31–36; keine Desktop- oder Hardware-Abnahme aus statischer Prüfung ableiten.

### 🚦 G1–G8

- [ ] G1 · Baseline / Revisions
- [ ] G2 · Schema / Collision / Source
- [ ] G3 · Hierarchy / Prefab / Cook
- [ ] G4 · Spatial / Render / Residency
- [ ] G5 · Terrain / Environment
- [ ] G6 · Gameplay / Headless
- [ ] G7 · Native Studio / Roundtrip
- [ ] G8 · Scale / Production

**G1 · Baseline / Revisions:** Exact Engine/Game/UI pins, seven .map counts, Nysa metadata, Frontier fixture, existing CI evidence; WLD-T01/02/35.

**G2 · Schema / Collision / Source:** WLD-T01–05/T10–18; supported schema, explicit proxies, spawn/clearance and protected source.

**G3 · Hierarchy / Prefab / Cook:** WLD-T06–09/T19/T31; stable IDs, typed properties, reproducible staged outputs and closure.

**G4 · Spatial / Render / Residency:** WLD-T20–28; conservative oracle, no stale publication, shared geometry, RND batch/LOD and gameplay fully resident.

**G5 · Terrain / Environment:** WLD-T29/30; seam, support/feel, seed stability, visual parity, no unintended collision change.

**G6 · Gameplay / Headless:** WLD-T13/14/24/32/33; exact manifest, no render assets, server-ready, actual local/match consumer.

**G7 · Native Studio / Roundtrip:** WLD-T16/17/31/34; reproduce current native failure, save/reopen/cook/play actual executable, HiDPI/Owner separate.

**G8 · Scale / Production:** WLD-T35/36; 1/2/12 players, actual CPU/GPU/bytes, 165 FPS target and world load/unload soak; no release claim from static tests.

↳ [ENG · P0 · WLD-12 · WLD-P01b · World-Contract-, Cook-, Spatial- und Resource-Acceptance durchführen](../tasks/WLD.md#eng-af3ecbf5)
Kanonische native Aufgabe; vollständiger Auftrag, Abnahmekriterien, Subtasks und Abhängigkeiten im Task.

---

[Weiter zu Teil 2](Abnahme-2.md)
