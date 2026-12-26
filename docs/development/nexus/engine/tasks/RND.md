# NovaCore Engine · Rendering und GPU-Ressourcen

[R54 · Rendering, 165 FPS und die zwölf Vergleichsszenarien](../RENDERING_165.md)

[Gemeinsame Integration](../../README.md) · [NovaCore Engine](../README.md) · [Nemisis](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/README.md) · [NovaCore Studio](../../studio/README.md)

24 Aufgaben · [Reihenfolge](../../ORDER.md) · [Nemisis](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/RND.md) · [NovaCore Studio](../../studio/tasks/RND.md)

| Aufgabe | Nexus | Stufe | Direkte Voraussetzungen |
| --- | --- | ---: | ---: |
| [RND-01 · Device-Feature- und Queue-Negotiation modernisieren](#eng-cdd8133d) | P0 · Offen | 3 | 2 |
| [RND-01 · GPU-Allokation, Speicherbudget und Retirement vereinheitlichen](#eng-7a184f4b) | P0 · Offen | 5 | 3 |
| [RND-02 · Mesh- und Textur-Uploads asynchron batchen](#eng-484037e2) | P0 · Offen | 6 | 2 |
| [RND-02 · Runtime-Chunks und komprimierte Texturen pilotieren](#eng-9c01f91b) | P0 · Offen | 10 | 4 |
| [RND-02 · Asset-Streamer mit I/O, Decode und Residency verbinden](#eng-94def849) | P0 · Offen | 11 | 6 |
| [RND-02 · Mip- und Geometry-Residency unter VRAM-Druck steuern](#eng-c963a833) | P0 · Offen | 12 | 1 |
| [RND-03 · Persistente Render Scene und GPU Instance Storage einführen](#eng-c4827120) | P1 · Offen | 6 | 2 |
| [RND-03 · GPU Frustum Culling und Multi-Draw Indirect umsetzen](#eng-68c327bc) | P1 · Offen | 7 | 3 |
| [RND-03 · Hi-Z Occlusion und fehlerbasierte LODs erweitern](#eng-60779bce) | P1 · Offen | 11 | 3 |
| [RND-04 · Lineares HDR und gemeinsame PBR-Materialverträge schaffen](#eng-751ff853) | P1 · Offen | 6 | 4 |
| [RND-04 · Clustered Forward+ und lokale Lichtquellen entwickeln](#eng-6e6d0d64) | P1 · Offen | 7 | 2 |
| [RND-04 · Cascaded und lokale Shadows mit Budget ausbauen](#eng-5c01aace) | P1 · Offen | 12 | 2 |
| [RND-04 · Baked GI, diffuse Probes und lokale Reflections integrieren](#eng-b302726c) | P1 · Offen | 11 | 2 |
| [RND-05 · Motion Vectors, AA und Upscaling-Vertrag implementieren](#eng-93094eac) | P1 · Offen | 7 | 2 |
| [RND-05 · GTAO und SSR mit stabilen Fallbacks einbauen](#eng-00e5893a) | P1 · Offen | 12 | 3 |
| [RND-05 · Frame Pacing, Dynamic Resolution und Postprocessing härten](#eng-055604f3) | P1 · Offen | 8 | 2 |
| [RND-06 · Physikalische Atmosphäre, Sonne und Wetter-Datenmodell entwickeln](#eng-c574e3a4) | P1 · Offen | 13 | 3 |
| [RND-06 · Terrain Tiles und GPU-Vegetation skalierbar integrieren](#eng-3ad90626) | P1 · Offen | 14 | 3 |
| [RND-06 · Wasser, nasse Oberflächen, Schnee und Eis als Materialsystem ausbauen](#eng-425bb45b) | P1 · Offen | 15 | 3 |
| [RND-06 · GPU Particles, Decals und Transparenzpfade entwickeln](#eng-3397328e) | P1 · Offen | 8 | 3 |
| [RND-06 · First-/Third-Person Rendering und Skinning-Presentation optimieren](#eng-f7ba1998) | P1 · Offen | 13 | 4 |
| [RND-07 · Optionale BLAS/TLAS und Ray Query als abgegrenzten Pilot prüfen](#eng-fdf5e3ac) | P2 · Offen | 13 | 4 |
| [RND-07 · Meshlets und Virtual Geometry als Research-Pilot evaluieren](#eng-c0ff4c07) | P2 · Offen | 13 | 2 |
| [RND-08 · Renderer-Produktionsgates und Hardware-Matrix abnehmen](#eng-a0b24358) | P1 · Offen | 16 | 10 |

<a name="eng-cdd8133d"></a>

## ENG · P0 | RND-01 · Device-Feature- und Queue-Negotiation modernisieren

**Offen** · Priorität `high` · Stufe 3 · [02 · NovaCore Engine · Roadmap & Architecture](../reference/Roadmap.md)

**Voraussetzungen**  [ENG · Nysa Benchmark-Baseline erfassen](BASE.md#eng-e0ef80a2) · [ENG · B3 Presentation / Targets: Resize-Lifetime-Gate](BASE.md#eng-b7f1b167)

**Direkte Folgeaufgaben**  [ENG · GPU-Allokation, Speicherbudget und Retirement vereinheitlichen](#eng-7a184f4b) · [ENG · Mesh- und Textur-Uploads asynchron batchen](#eng-484037e2) · [ENG · GPU Frustum Culling und Multi-Draw Indirect umsetzen](#eng-68c327bc) · [ENG · Clustered Forward+ und lokale Lichtquellen entwickeln](#eng-6e6d0d64) · [ENG · Optionale BLAS/TLAS und Ray Query als abgegrenzten Pilot prüfen](#eng-fdf5e3ac)

VulkanDeviceCapabilities und VulkanDeviceContext erweitern: supported/enabled/active unterscheiden; 1.2-Basis erhalten, 1.3 bzw. Extensions für synchronization2, Timeline Semaphores und später Descriptor Indexing/Indirect Count. Queue-Familien und Limits auswerten, optionale Features nie als aktiv vortäuschen.

Abnahme:

- [ ] Feature-Matrix und Geräteprofile speichern <!-- eec7affd-bdf2-5b0e-a0e3-ed62bb169704 -->
- [ ] Fehlende Extensions mit Raster-Fallback testen <!-- a4a18317-1f3b-59ca-ab43-057e1a4c67ec -->
- [ ] Graphics/Present und optional Transfer/Compute sauber auswählen <!-- fd7377bf-69f7-5bd4-beeb-c1e67e550c61 -->
- [ ] Headless und native Validation ohne Regression <!-- a4f7507d-6664-50ec-be26-17cdf71906c8 -->

Planung 05.12.2026; kein Build-, Merge- oder Hardware-Nachweis. Vor Umsetzung Scope und exakten Consumer-Pin abgleichen.

`cdd8133d-8440-539d-a87d-222290ec44ce` · `Novacore` · `renderer` · `RND-01` · `aaa-plan`
<!-- Nexus aecfc3ca-725b-51dc-96a7-a4864746cfcd | 2026-12-05T10:26:56.556Z | 2026-12-05T10:26:56.556Z -->

<a name="eng-7a184f4b"></a>

## ENG · P0 | RND-01 · GPU-Allokation, Speicherbudget und Retirement vereinheitlichen

**Offen** · Priorität `high` · Stufe 5 · [02 · NovaCore Engine · Roadmap & Architecture](../reference/Roadmap.md)

**Voraussetzungen**  [ENG · Device-Feature- und Queue-Negotiation modernisieren](#eng-cdd8133d) · [ENG · B4 GPU-Ressourcen & Residency messen](BASE.md#eng-3b345e40) · [ENG · CORE-P07a · Gemeinsame Handle-, Borrow-, Lease- und Retirement-Konventionen definieren](CORE.md#eng-18ba151c)

**Direkte Folgeaufgaben**  [ENG · Mesh- und Textur-Uploads asynchron batchen](#eng-484037e2) · [ENG · Persistente Render Scene und GPU Instance Storage einführen](#eng-c4827120) · [ENG · Lineares HDR und gemeinsame PBR-Materialverträge schaffen](#eng-751ff853) · [ENG · ANM-P08a · Skinned PoseRevision, Palette Mapping und GPU-Fallback-Consumer härten](ANM.md#eng-40870f5e) · [ENG · WLD-P06d · Cell Residency und gemeinsame Asset-Leases über World-Lifecycle organisieren](WLD.md#eng-05094b47) · [ENG · STU-P03g · UI Texture Handles und Draw-Packet-Budgets für echte Preview-Ressourcen erweitern](STU.md#eng-ed2e9def) · [ENG · STU-P04a · Vulkan UI-Texturen an gemeinsamen RND Upload Scheduler anbinden](STU.md#eng-aab411d4) · [ENG · STU-P04b · Backendneutrale Offscreen Preview Render Targets als RND-Consumer bereitstellen](STU.md#eng-04ea9a16) · [ENG · STU-P08b · Shader Authoring Compile-/Reflection-/Last-Known-Good-Vertrag pilotieren](STU.md#eng-112c2eae)

B4-Messwerte als Ausgangspunkt. VMA schrittweise von optionalem Mesh-Staging auf Buffer und Images ausweiten; persistente Geometry Pools, Dynamic Rings, Transient-/Readback-Pools, Heap-Budget und Allocation-Tags. Ressourcen erst nach dem letzten GPU-Verbrauch retire. Keine VMA-Pflicht für Headless.

Abnahme:

- [ ] Allocation- und Peak-Bytes pro Heap/Typ erfassen <!-- 64a2ee1e-6ef8-59a8-97a4-faab8a5459f0 -->
- [ ] OOM und kontrollierte Degradation testen <!-- 3ad6c644-be37-56f3-876f-e4ed7555225d -->
- [ ] Retirement anhand Completion-Wert absichern <!-- 8ae9c292-ba3b-5aaf-817e-c98e7a359d2e -->
- [ ] Resize, Device Loss und Recreate testen <!-- 86c434a2-cbea-58d9-b5e9-21b25aaf03e2 -->

Planung 05.12.2026; kein Build-, Merge- oder Hardware-Nachweis. Vor Umsetzung Scope und exakten Consumer-Pin abgleichen.

**ANM Consumer-Ergänzung · 06.12.2026:** ANM: vorhandenes GPU-Skinning-Budget min(192 MiB, heap/32) in gemeinsames RND residency/retirement integrieren; temporäre Ablehnung vs permanent unsupported und CPU-fallback reason messen.

**CORE Consumer-Ergänzung · 06.12.2026:** CPU Handle/Lease/Retirement-Konvention mit CORE-04 abgleichen; reale GPU Fence/Timeline Completion bleibt RND-Owner, kein Freigeben nur aufgrund von Frame Counter.

World Deep Dive 06.12.2026 · Ergänzung (WLD, offen):
Cell Retiring vs Asset physical free: shared leases, GPU fence/timeline completion, no premature free bei overlapping cells; WLD-T23/T24/T36.

**STU-Integration · 07.12.2026:** UI Texture und Offscreen RenderTarget Leases bis tatsächlicher Slot-Fence; Descriptor-/Texture-/VRAM-Budget getrennt erfassen.
Gemeinsame STU-Aufgabe: ENG · P1 · STU-03 · STU-P03g · UI Texture Handles und Draw-Packet-Budgets für echte Preview-Ressourcen erweitern (native ID `ed2e9def-c653-598c-9ad4-64a6e2bcc7cc`). Bestehender Fach-Scope und Status bleiben erhalten.

**Weitere Teilschritte**

- [ ] ANM: vorhandenes GPU-Skinning-Budget min(192 MiB, heap/32) in gemeinsames RND residency/retirement integrieren; temporäre Ablehnung vs permanent unsupported und CPU-fallback reason messen. <!-- 88fb96f8-e33d-5d73-81e6-859e8829e1ce -->
- [ ] CPU Handle/Lease/Retirement-Konvention mit CORE-04 abgleichen; reale GPU Fence/Timeline Completion bleibt RND-Owner, kein Freigeben nur aufgrund von Frame Counter. <!-- 6b17a569-c19c-5882-bc58-1197f94d4506 -->
- [ ] Cell Retiring vs Asset physical free: shared leases, GPU fence/timeline completion, no premature free bei overlapping cells; WLD-T23/T24/T36. <!-- de521d61-bf5c-55dd-a122-03310c4b62b8 -->
- [ ] UI Texture und Offscreen RenderTarget Leases bis tatsächlicher Slot-Fence; Descriptor-/Texture-/VRAM-Budget getrennt erfassen. <!-- 8974be13-cc25-5ed0-9e2e-9b81a1b23835 -->

`7a184f4b-a65b-5610-b2cb-f9a73657e066` · `Novacore` · `renderer` · `RND-01` · `aaa-plan`
<!-- Nexus c550db30-2919-52f8-ac46-0d754429e939 | 2026-12-05T10:26:56.556Z | 2026-12-07T09:36:04.950Z -->

<a name="eng-484037e2"></a>

## ENG · P0 | RND-02 · Mesh- und Textur-Uploads asynchron batchen

**Offen** · Priorität `high` · Stufe 6 · [02 · NovaCore Engine · Roadmap & Architecture](../reference/Roadmap.md)

**Voraussetzungen**  [ENG · GPU-Allokation, Speicherbudget und Retirement vereinheitlichen](#eng-7a184f4b) · [ENG · Device-Feature- und Queue-Negotiation modernisieren](#eng-cdd8133d)

**Direkte Folgeaufgaben**  [ENG · Asset-Streamer mit I/O, Decode und Residency verbinden](#eng-94def849) · [ENG · ANM-P08a · Skinned PoseRevision, Palette Mapping und GPU-Fallback-Consumer härten](ANM.md#eng-40870f5e) · [ENG · STU-P04a · Vulkan UI-Texturen an gemeinsamen RND Upload Scheduler anbinden](STU.md#eng-aab411d4) · [STU · STU-P04c · Cancellable Preview Request Service über AST und CORE aufbauen](../../studio/tasks/STU.md#stu-30e0c0f1)

VulkanBufferUploader/VulkanTransferCommands und VulkanMaterialTextures: per-Copy Fence-Wait und per-Image QueueWaitIdle aus regulärem Gameplay entfernen. Persistent gemappter Ring mit Alignment/Flush; begrenzte Batches; Timeline-Tickets und Completion-Publish; Queue Ownership Transfer bei abweichenden Familien, Graphics-Queue-Fallback. Staging und alte Assets bis Completion behalten.

Abnahme:

- [ ] Keine synchronen normalen Upload-Waits im Match <!-- 4c0223e0-531f-5828-b508-ca1f3e3853ce -->
- [ ] Byte-/Zeit-/Job-Limits und Backpressure <!-- c130f1db-9a1d-5546-a167-7a3723b4c572 -->
- [ ] Fehler/Cancel/Device Loss ohne Use-after-free <!-- 717d1526-f339-55ca-8883-f9855a0b11dc -->
- [ ] Alte LODs bis Completion zeichnen <!-- 3065bfcd-9092-5f66-9e63-045fc955cb7d -->
- [ ] Cold- und Warm-Streaming-Trace vergleichen <!-- 8883e1b7-1800-557e-a23a-d14cd791b9f8 -->

Planung 05.12.2026; kein Build-, Merge- oder Hardware-Nachweis. Vor Umsetzung Scope und exakten Consumer-Pin abgleichen.

Asset Deep Dive 05.12.2026 · Ergänzung:
AST-07/08 · GPU-Upload besitzt weiterhin der Renderer. Schnittstelle: validierter CPU-Chunk, Bytes/Alignment/Format, Resource Handle und Completion Ticket; Scheduler nimmt nur bounded Batches an. Keine zweite GPU-Queue im AssetManager.

**ANM Consumer-Ergänzung · 06.12.2026:** ANM: gemeinsame Palette Upload-/Dirty-Revision-Verträge, preallocation und transfer budget für Bind/Output Streams; CPU-/GPU-Skinning fallback peaks messen.

**CORE Consumer-Ergänzung · 06.12.2026:** Upload-Preparation nutzt gemeinsame CPU Job/IO-Lanes und bounded scratch; Vulkan-Queue und completion ausschließlich beim Renderer.

**STU-Integration · 07.12.2026:** VulkanUiRenderer::upload als spezifischen UI-Consumer des gemeinsamen Schedulers migrieren: vkQueueWaitIdle im vereinbarten Warm Path eliminieren, cold/warm separat messen.
Gemeinsame STU-Aufgabe: ENG · P1 · STU-03 · STU-P04a · Vulkan UI-Texturen an gemeinsamen RND Upload Scheduler anbinden (native ID `aab411d4-1444-5588-a9e7-b0ad5a2c3464`). Bestehender Fach-Scope und Status bleiben erhalten.

**Weitere Teilschritte**

- [ ] CPU-Chunk Lease und Upload-Completion-Ticket mit AST-07 validieren <!-- 7f6580be-4676-5be3-b8f8-259bf32adc21 -->
- [ ] ANM: gemeinsame Palette Upload-/Dirty-Revision-Verträge, preallocation und transfer budget für Bind/Output Streams; CPU-/GPU-Skinning fallback peaks messen. <!-- eeb88e7c-4f46-544e-ae8c-b42324a91ff1 -->
- [ ] Upload-Preparation nutzt gemeinsame CPU Job/IO-Lanes und bounded scratch; Vulkan-Queue und completion ausschließlich beim Renderer. <!-- 7a2049b0-bd64-5a36-871b-19b4a67423e3 -->
- [ ] VulkanUiRenderer::upload als spezifischen UI-Consumer des gemeinsamen Schedulers migrieren: vkQueueWaitIdle im vereinbarten Warm Path eliminieren, cold/warm separat messen. <!-- 21066575-1f03-5eab-b981-6c805bbb3597 -->

`484037e2-8726-5096-861f-f66b8fb0a488` · `Novacore` · `renderer` · `RND-02` · `aaa-plan`
<!-- Nexus b8a9e90a-c5f2-573d-bf2f-5dcae37a5c0a | 2026-12-05T10:26:56.556Z | 2026-12-07T09:36:04.950Z -->

<a name="eng-9c01f91b"></a>

## ENG · P0 | RND-02 · Runtime-Chunks und komprimierte Texturen pilotieren

**Offen** · Priorität `high` · Stufe 10 · [02 · NovaCore Engine · Roadmap & Architecture](../reference/Roadmap.md)

**Voraussetzungen**  [ENG · Nysa Benchmark-Baseline erfassen](BASE.md#eng-e0ef80a2) · [ENG · Scene-Node-/Matrix-Extraktion planen und testen](BASE.md#eng-4947baab) · [ENG · Formatneutrale Mesh-, Scene- und Resource-Verträge schneiden](AST.md#eng-c4143a49) · [ENG · Semantische Texture-Cook-Profile und Mips vorbereiten](AST.md#eng-3e6b0872)

**Direkte Folgeaufgaben**  [ENG · Asset-Streamer mit I/O, Decode und Residency verbinden](#eng-94def849) · [ENG · Hi-Z Occlusion und fehlerbasierte LODs erweitern](#eng-60779bce) · [ENG · Baked GI, diffuse Probes und lokale Reflections integrieren](#eng-b302726c) · [ENG · Versionierte Asset-Packages und Client-/Server-Closure pilotieren](AST.md#eng-adb82a30)

Bestehende Offline-Werkzeuge meshoptimizer/KTX/FBX nutzen. glTF/GLB als Austauschformat erhalten; versionierten Chunk-Index mit Hashes, Abhängigkeiten, Bounds, Mips, LODs und separaten Collision-/Animation-Referenzen prototypisieren. KTX2 native BC-Formate oder transkodierte Basis-Daten; PNG/JPEG als Import-/Fallback. Kein proprietärer Container ohne I/O-Nachweis.

Abnahme:

- [ ] Reproduzierbarer Cooker und invalid/versioned input test <!-- ef59b4c8-dfba-55fa-87f4-fd2fcbde2860 -->
- [ ] BC7 sRGB/BC5 linear/BC4/BC6H nach Capability <!-- 3142b8b1-b288-5e40-a02a-69e8418ded44 -->
- [ ] Keine volle RGBA-Dekodierung im Render-Thread <!-- 49107163-0a16-562f-a4ab-108dedcfe033 -->
- [ ] Chunk-Reads und Vergleich mit GLB messen <!-- 597752ef-f983-5406-b279-f26d3c3fff29 -->

Planung 05.12.2026; kein Build-, Merge- oder Hardware-Nachweis. Vor Umsetzung Scope und exakten Consumer-Pin abgleichen.

Asset Deep Dive 05.12.2026 · Ergänzung:
AST-P05 / AST-05/06 · Vorhandener RND-02-Pilot ist der kanonische Runtime-KTX2/Chunk-Task. Offline-Semantik und Canonical-Daten kommen aus AST-02/05; Basis UASTC muss transkodiert werden, native BC-Mips direkt nach Capability. KTX-Level-Index, compressed/decoded ranges und selektive Reads; ImageDecoder PNG/JPEG als fallback. VFS/Package-Produktionsformat folgt aus AST-06, kein zweiter Chunk-Pilot.

World Deep Dive 06.12.2026 · Ergänzung (WLD, offen):
World visual cell chunks und shared dependencies mit canonical gameplay-only closure abgrenzen; kein implizites .map overwrite.

**Weitere Teilschritte**

- [ ] KTX2-Output des vorhandenen Cookers direkt im Engine-Pfad verwenden <!-- c2ee98ff-3122-5b90-974a-54ec35e031f1 -->
- [ ] Native BC- und Basis-Transcode-Mip-Read, sRGB/linear und Fallback prüfen <!-- e6a64c1e-5e03-5947-8d87-2786b1318fa6 -->
- [ ] Chunk-Level Peak CPU/GPU-Bytes statt bloßer Dateigröße messen <!-- 8e3babee-4b2b-582a-b240-7f712e04762a -->
- [ ] World visual cell chunks und shared dependencies mit canonical gameplay-only closure abgrenzen; kein implizites .map overwrite. <!-- c3521a8e-c824-565d-b4c3-92c17e958f97 -->

`9c01f91b-7980-5025-b396-484899354c25` · `Novacore` · `renderer` · `RND-02` · `aaa-plan`
<!-- Nexus dec493a5-d8c2-5e68-86c5-4b9d93c134ec | 2026-12-05T10:26:56.556Z | 2026-12-06T13:18:24.828Z -->

<a name="eng-94def849"></a>

## ENG · P0 | RND-02 · Asset-Streamer mit I/O, Decode und Residency verbinden

**Offen** · Priorität `high` · Stufe 11 · [02 · NovaCore Engine · Roadmap & Architecture](../reference/Roadmap.md)

**Voraussetzungen**  [ENG · Mesh- und Textur-Uploads asynchron batchen](#eng-484037e2) · [ENG · Runtime-Chunks und komprimierte Texturen pilotieren](#eng-9c01f91b) · [ENG · AST-P04 · Typisierten Dependency Resolver und Load Plans entwickeln](AST.md#eng-269226ed) · [ENG · Bounded VFS und asynchrones Range-Read-Interface entwickeln](AST.md#eng-6abdf634) · [ENG · Typisierte Asset Handles, Revisionen und CPU-Leases entwickeln](AST.md#eng-dd651d0b) · [ENG · CORE-P08c · Critical/Background/IO-Lanes und Thread-Affinity trennen](CORE.md#eng-b9b59ae3)

**Direkte Folgeaufgaben**  [ENG · Mip- und Geometry-Residency unter VRAM-Druck steuern](#eng-c963a833) · [STU · Renderer-Diagnostik und Authoring in bestehende Studio-Views integrieren](../../studio/tasks/RND.md#stu-e064ae8e) · [ENG · Transaktionalen Reimport und Hot Reload mit Revision Swap entwickeln](AST.md#eng-b3510e93) · [NEM · AST-P06 · Game-Asset-Loading an gemeinsame Engine-Verträge migrieren](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/AST.md#nem-04d2ce63) · [ENG · WLD-P06c · World Cell Relevance und Prefetch als AST-Streaming-Consumer entwickeln](WLD.md#eng-cf7064da) · [ENG · AUD-P09a · Bounded Audio Streaming und Decoder Ring Buffers integrieren](AUD.md#eng-d7425744)

AssetStreamer (Request-Coalescing) zu bounded Pipeline weiterführen: Requested → Reading → Decoded → UploadPending → Resident → Retiring/Evicted. Priority Queue mit Aging, Cancel/Generation, Dependencies, Worker-Pools und getrennten CPU-/GPU-Budgets. Vorladezonen, Sichtachsen, Geschwindigkeit und schnelle Blickwechsel einbeziehen; Pflichtassets für Match pinnen.

Abnahme:

- [ ] Keine unbounded Queues oder CPU-Kopien <!-- 7782a3c3-15fd-5c06-bdfa-7578a2bb51af -->
- [ ] Duplicate requests und Dependency-Cycles prüfen <!-- 6eaa78be-6c9a-5306-9674-65196f98bb7c -->
- [ ] Read/Decode/Upload Bytes und Latenz messen <!-- 549d95c0-46ce-5f8b-9547-513fe3c67f93 -->
- [ ] Stress mit schnellem Traversal und kaltem Cache <!-- 000e745e-eebd-5bd3-b3ae-f7cd92efee1f -->
- [ ] Fallback für fehlende Chunks sichtbar <!-- 71908d71-43cc-5cba-94d5-d77f818ee833 -->

Planung 05.12.2026; kein Build-, Merge- oder Hardware-Nachweis. Vor Umsetzung Scope und exakten Consumer-Pin abgleichen.

Asset Deep Dive 05.12.2026 · Ergänzung:
AST-07/08 · Gemeinsamer Scheduler ist kanonisch. AssetStreamer behält Coalescing; GameApp::updatePlayableResourceLoading besitzt bereits jthread/StopToken. Engine übernimmt typisierte LoadPlans, I/O/Decode/Publish, per-chunk state, stale revision cancellation und backpressure; RND-02 übernimmt GPU-Transfer. Bucket/Heap/Vector-Pilot messen, P95 ready latency und separate Queue/Decode Bytes. Kein zweiter Asset-Streamer.

**CORE Consumer-Ergänzung · 06.12.2026:** Core Background-/IO-Lane und Scope/Bytebudget konsumieren; AST besitzt decode/load plan und RND upload/residency. Keine konkurrierenden Pools.

World Deep Dive 06.12.2026 · Ergänzung (WLD, offen):
WLD cell demand/prefetch/epoch/cancel inputs aufnehmen; IO/Decode/Upload bleibt AST/RND, AssetStreamer queue allein ist keine Residency.

**AUD-Integration (06.12.2026; offen):** Audio Range Reads, Decoder-Budgets und Residency als CPU-Consumer unterstützen; Audio-Callback niemals blockieren.
Kanonische Audio-Consumer: ENG · P1 | AUD-09 · AUD-P09a · Bounded Audio Streaming und Decoder Ring Buffers integrieren (Task d7425744-92b5-53c3-b400-c8f8e9827d04). Bestehende fachliche Ownership und Status unverändert; dies ist keine zusätzliche harte Voraussetzung für frühere Teilabnahmen.

**Weitere Teilschritte**

- [ ] CPU-only/headless LoadPlan sowie typed handle/lease und VFS-Ticket integrieren <!-- 04e93087-3b7d-564b-9321-43299d7ada27 -->
- [ ] Game Loading Worker bei Mapwechsel und Cancel am gemeinsamen Vertrag vergleichen <!-- 7397b46c-b38e-5f2b-9454-672fab63be24 -->
- [ ] Request-Aging und bounded Queue Backpressure mit vielen Chunks prüfen <!-- 5f2a4338-5fbe-5002-b010-869b62da8ae4 -->
- [ ] Core Background-/IO-Lane und Scope/Bytebudget konsumieren; AST besitzt decode/load plan und RND upload/residency. Keine konkurrierenden Pools. <!-- 16f30ed1-b839-5637-8bb7-3e49edddfef5 -->
- [ ] WLD cell demand/prefetch/epoch/cancel inputs aufnehmen; IO/Decode/Upload bleibt AST/RND, AssetStreamer queue allein ist keine Residency. <!-- 7ab309f6-4ee8-522c-8ce5-ebb457fce06b -->
- [ ] AUD-Integration: Audio Range Reads, Decoder-Budgets und Residency als CPU-Consumer unterstützen; Audio-Callback niemals blockieren. <!-- 7767af9b-acf5-5dff-9578-3045ee1f7b58 -->

`94def849-ebf1-54a3-a76e-f1824f8b5230` · `Novacore` · `renderer` · `RND-02` · `aaa-plan`
<!-- Nexus 9dfdde3e-1472-5590-9d05-8d54ba2bf6c7 | 2026-12-05T10:26:56.556Z | 2026-12-06T16:09:41.713Z -->

<a name="eng-c963a833"></a>

## ENG · P0 | RND-02 · Mip- und Geometry-Residency unter VRAM-Druck steuern

**Offen** · Priorität `high` · Stufe 12 · [02 · NovaCore Engine · Roadmap & Architecture](../reference/Roadmap.md)

**Voraussetzungen**  [ENG · Asset-Streamer mit I/O, Decode und Residency verbinden](#eng-94def849)

**Direkte Folgeaufgaben**  [ENG · First-/Third-Person Rendering und Skinning-Presentation optimieren](#eng-f7ba1998) · [ENG · Optionale BLAS/TLAS und Ray Query als abgegrenzten Pilot prüfen](#eng-fdf5e3ac) · [ENG · Meshlets und Virtual Geometry als Research-Pilot evaluieren](#eng-c0ff4c07) · [ENG · Renderer-Produktionsgates und Hardware-Matrix abnehmen](#eng-a0b24358) · [ENG · Content-Produktionsgates, Clean Checkout und Stress-Matrix abnehmen](AST.md#eng-6fbcbb19) · [ENG · WLD-P06d · Cell Residency und gemeinsame Asset-Leases über World-Lifecycle organisieren](WLD.md#eng-05094b47)

Projected Texture Density, Sichtbarkeit, ETA, Priorität und Budget steuern Detailstufen. Physisch kleinere Images bzw. gesplittete Ressourcen als erster Pfad; bloßes Nichtladen von Mips spart bei voller Allocation keinen VRAM. Descriptor-Swap nach Completion; Hysterese, Eviction und pinbare Gegner/Viewmodel/Gameplay-Silhouetten. Sparse/Virtual Texture erst als Research.

Abnahme:

- [ ] Resident/Requested Mip und VRAM messen <!-- 92815407-1c31-54da-b53b-6ad78f1c705b -->
- [ ] Eviction, Re-Request und schnelle Drehung testen <!-- 834dff69-0b29-5b91-9617-f12bb6869993 -->
- [ ] Keine gameplayrelevanten fehlenden Objekte <!-- 5e9c1b9f-aced-565e-beba-134a1a71a911 -->
- [ ] Quality degradiert kontrolliert statt OOM <!-- 8e9edae5-402d-541f-b107-db7ade665252 -->

Planung 05.12.2026; kein Build-, Merge- oder Hardware-Nachweis. Vor Umsetzung Scope und exakten Consumer-Pin abgleichen.

Asset Deep Dive 05.12.2026 · Ergänzung:
AST-08 · T0 Match-Critical vor Match pinnen, T1 konservativ residente Base, T2–4 opportunistische Detailstufen. ETA aus P95 der gesamten ready latency + Reserve; schnelle Rotation, Portale, Teleport und Sichtachsen zusätzlich. RND besitzt GPU-Residency, AST liefert Budget-/Lease-/Quality-Anforderungen. Eviction gewichtet Reuse-Kosten, Größe, Relevanz, Fallbacks und Tickets. Keine zweite Eviction-Policy.

World Deep Dive 06.12.2026 · Ergänzung (WLD, offen):
Shared assets mehrerer Cells, hysteresis, optional visual fallback, Eviction/Retry unter pressure; autoritative Collision bleibt pinned.

**Weitere Teilschritte**

- [ ] T0 Collision/Gegner/Items bleiben unabhängig von Grafik-LOD verfügbar <!-- 0ff7bf31-0641-55c9-a974-b664b22ffd84 -->
- [ ] 180°-Rotation/Map-Transition unter Memory Pressure und Hysterese prüfen <!-- bd6c66aa-5302-5f70-ac17-82d60dfb1df6 -->
- [ ] P95/P99 Ready Time, Evictions/reloads und requested/resident bytes erfassen <!-- 77ad2405-edfd-5491-b4ab-483f70db151d -->
- [ ] Shared assets mehrerer Cells, hysteresis, optional visual fallback, Eviction/Retry unter pressure; autoritative Collision bleibt pinned. <!-- 061eeacb-6b7a-56ea-87de-3df959b571d2 -->

`c963a833-3ca9-5302-b755-4ee19dad1d7a` · `Novacore` · `renderer` · `RND-02` · `aaa-plan`
<!-- Nexus abea6424-b168-5836-9166-66b4637f8d29 | 2026-12-05T10:26:56.556Z | 2026-12-06T13:18:24.828Z -->

<a name="eng-c4827120"></a>

## ENG · P1 | RND-03 · Persistente Render Scene und GPU Instance Storage einführen

**Offen** · Priorität `high` · Stufe 6 · [02 · NovaCore Engine · Roadmap & Architecture](../reference/Roadmap.md)

**Voraussetzungen**  [ENG · GPU-Allokation, Speicherbudget und Retirement vereinheitlichen](#eng-7a184f4b) · [ENG · B5/B6 Pass- und Frame-Orchestrierung schneiden](BASE.md#eng-0b67fe15)

**Direkte Folgeaufgaben**  [ENG · GPU Frustum Culling und Multi-Draw Indirect umsetzen](#eng-68c327bc) · [ENG · Motion Vectors, AA und Upscaling-Vertrag implementieren](#eng-93094eac) · [ENG · First-/Third-Person Rendering und Skinning-Presentation optimieren](#eng-f7ba1998) · [ENG · Optionale BLAS/TLAS und Ray Query als abgegrenzten Pilot prüfen](#eng-fdf5e3ac) · [NEM · Nemisis-Render-Consumer schrittweise auf Engine-Verträge umstellen](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/RND.md#nem-c7c82d17) · [ENG · Prefab-, World-Cell- und HLOD-Cook-Pilot vorbereiten](AST.md#eng-ff12cd85) · [ENG · WLD-P07a · World-Instance-Extraction an persistente RND Scene anbinden](WLD.md#eng-32dc42eb)

RenderFrameInfo als kompatiblen Adapter behalten; statische Instanzen registrieren, Dirty Updates und generation-safe Handles, contiguous GPU-Arrays für Transform/PreviousTransform/Bounds/Mesh/Material/Flags. ECS read-only extraction; Render- und Gameplay-Zustand getrennt. Gemeinsame Geometry Buffers statt je Objekt.

Abnahme:

- [ ] Keine Engine-Abhängigkeit auf Nemisis <!-- cf4ccc48-00fd-552e-ab07-5aad53f32d27 -->
- [ ] Stable IDs und dynamische Update/Removal-Tests <!-- ed61ab35-f9c6-53fe-b007-a84a6dc0e7fa -->
- [ ] Statische Szene ohne volle Neuallokation <!-- 417a24b7-5ade-5782-a870-ef59ed838526 -->
- [ ] CPU Build/Recording und Speichervergleich <!-- 894fc4a1-ec5d-585d-b214-f786c99f4d13 -->

Planung 05.12.2026; kein Build-, Merge- oder Hardware-Nachweis. Vor Umsetzung Scope und exakten Consumer-Pin abgleichen.

Asset Deep Dive 05.12.2026 · Ergänzung:
AST-02/09 · Geometry-/Material-/Instance-IDs und Canonical-Scene-Vertrag mit Shared-Geometry-Slice abstimmen. RND besitzt GPU-Instance-Pool, AST die Importdaten. Kein Game-/Studio-spezifischer zweiter Geometry Cache.

Physics Deep Dive 05.12.2026 · Ergänzung:
PHY-10 · Render Scene nutzt bestätigte Physics transforms/snapshots, nicht umgekehrt. Render resource IDs und Collider IDs getrennt.

**CORE Consumer-Ergänzung · 06.12.2026:** Render Scene aus immutable ECS/Transform-Revisions extrahieren, Dirty Tracking nur bei gültigem Write-Vertrag; Render Instance Storage bleibt RND.

World Deep Dive 06.12.2026 · Ergänzung (WLD, offen):
WLD persistent object→render instance IDs, dirty transforms/materials/cell activity und actual RenderFrameInfo parity integrieren.

**STU-Integration · 07.12.2026:** WorldMeshResources Dirty Delta und Studio extraction auf gemeinsame persistente Render Scene anbinden; vollständigen Refresh als Referenz.
Gemeinsame STU-Aufgabe: STU · P1 · STU-05 · STU-P04h · WorldMeshResources auf revisionsbasierte Dirty- und Dependency-Deltas umstellen (native ID `bb7db904-9f80-5f06-a6cf-509abafc5e68`). Bestehender Fach-Scope und Status bleiben erhalten.

**Weitere Teilschritte**

- [ ] Material-/Tiling-Override erzeugt keine neue Geometry Allocation <!-- 56896071-b447-5697-8875-9e1016708dce -->
- [ ] Render Scene aus immutable ECS/Transform-Revisions extrahieren, Dirty Tracking nur bei gültigem Write-Vertrag; Render Instance Storage bleibt RND. <!-- 94de8cf7-aed4-5bde-bccb-022436cf7c98 -->
- [ ] WLD persistent object→render instance IDs, dirty transforms/materials/cell activity und actual RenderFrameInfo parity integrieren. <!-- de96e246-b1cb-50fb-b056-73da61812ccc -->
- [ ] WorldMeshResources Dirty Delta und Studio extraction auf gemeinsame persistente Render Scene anbinden; vollständigen Refresh als Referenz. <!-- ba0cb6f2-7424-5606-8e49-066f1eb8b27e -->

`c4827120-6f66-526a-bdff-3c2acf57cd9e` · `Novacore` · `renderer` · `RND-03` · `aaa-plan`
<!-- Nexus 8f4e390d-35c8-5a5c-a059-228182c6e80f | 2026-12-05T10:26:56.556Z | 2026-12-07T09:36:04.950Z -->

<a name="eng-68c327bc"></a>

## ENG · P1 | RND-03 · GPU Frustum Culling und Multi-Draw Indirect umsetzen

**Offen** · Priorität `high` · Stufe 7 · [02 · NovaCore Engine · Roadmap & Architecture](../reference/Roadmap.md)

**Voraussetzungen**  [ENG · Persistente Render Scene und GPU Instance Storage einführen](#eng-c4827120) · [ENG · Device-Feature- und Queue-Negotiation modernisieren](#eng-cdd8133d) · [ENG · LOD und Culling visuell/performancebezogen abnehmen](BASE.md#eng-be0c88b2)

**Direkte Folgeaufgaben**  [ENG · Hi-Z Occlusion und fehlerbasierte LODs erweitern](#eng-60779bce) · [ENG · WLD-P07b · World Instance Batch Compatibility und RND-Consumer-Gates definieren](WLD.md#eng-99116f30)

MeshPass CPU-Loop und vkCmdDrawIndexed zunächst als Vergleich/Fallback behalten. Compute erzeugt sichtbare Instance IDs, LOD-Bins und Indirect Commands; gemeinsame Vertex/Index-Pools, Pipeline/Material-Bins, descriptor indexing mit geprüften Limits oder gebatchtem Fallback. Count-/Overflow-Handling und Compute→Indirect/Shader-Barriers.

Abnahme:

- [ ] CPU- und GPU-Sichtlisten vergleichen <!-- f4ed34b7-b076-5ce0-9915-eaeb7a8ab5cf -->
- [ ] Draw Count/CPU Recording bei 1k/10k Instanzen messen <!-- 6b580cd4-499e-57cf-ba41-be92b3f18efb -->
- [ ] Bounds und negative Skalierung prüfen <!-- 8ade0327-193b-5728-907f-2e89ef7ae019 -->
- [ ] Kein Draw-/Command-Overflow <!-- 3dc5a02c-3b08-5761-bdd4-218a627e9df1 -->

Planung 05.12.2026; kein Build-, Merge- oder Hardware-Nachweis. Vor Umsetzung Scope und exakten Consumer-Pin abgleichen.

World Deep Dive 06.12.2026 · Ergänzung (WLD, offen):
WLD Batch Keys geometry/material/LOD/range/pass/flags, 1k/10k repeated modules, shadow parity und fallback separate draw tests.

**Weitere Teilschritte**

- [ ] WLD Batch Keys geometry/material/LOD/range/pass/flags, 1k/10k repeated modules, shadow parity und fallback separate draw tests. <!-- 3e357c53-103c-513f-aa29-c8d73961a886 -->

`68c327bc-f099-56ad-8fd2-c12636a1dc49` · `Novacore` · `renderer` · `RND-03` · `aaa-plan`
<!-- Nexus e12222c6-163e-5c13-8f65-f8f859c1a6ee | 2026-12-05T10:26:56.556Z | 2026-12-06T13:18:24.828Z -->

<a name="eng-60779bce"></a>

## ENG · P1 | RND-03 · Hi-Z Occlusion und fehlerbasierte LODs erweitern

**Offen** · Priorität `mid` · Stufe 11 · [02 · NovaCore Engine · Roadmap & Architecture](../reference/Roadmap.md)

**Voraussetzungen**  [ENG · GPU Frustum Culling und Multi-Draw Indirect umsetzen](#eng-68c327bc) · [ENG · Owner-Idee LOD/Culling weiter schneiden](BASE.md#eng-5dbac5ee) · [ENG · Runtime-Chunks und komprimierte Texturen pilotieren](#eng-9c01f91b)

**Direkte Folgeaufgaben**  [ENG · Cascaded und lokale Shadows mit Budget ausbauen](#eng-5c01aace) · [ENG · GTAO und SSR mit stabilen Fallbacks einbauen](#eng-00e5893a) · [ENG · Terrain Tiles und GPU-Vegetation skalierbar integrieren](#eng-3ad90626) · [ENG · Meshlets und Virtual Geometry als Research-Pilot evaluieren](#eng-c0ff4c07) · [ENG · ANM-P08c · Animation LOD und budgetierten Actor-Scheduler definieren](ANM.md#eng-7a32ba31) · [ENG · WLD-P05c · World-Cook-Ranges und räumlich kohärente Geometry Clusters vorbereiten](WLD.md#eng-f37a5128) · [ENG · WLD-P07c · World Geometry Variant Profile und LOD-/HLOD-Übergangsverträge liefern](WLD.md#eng-65f06e3e) · [ENG · WLD-P07d · Room-/Portal- und konservative Visibility-Metadaten als Kandidat prüfen](WLD.md#eng-ef326fb2)

Depth Pyramid mit zur Depth-Konvention passender konservativer Reduktion; Previous-Frame-History bei Cut/Teleport/FOV/Resize invalidieren, neu sichtbare Objekte konservativ zeichnen oder zweiten Pass nutzen. Offline Simplification mit Weltfehler; projizierter Fehler, Hysterese, separate Shadow-/Skinning-LOD, HLOD/Instancing für statische Sektoren.

Abnahme:

- [ ] Nahe/Ferne Detailwechsel und Silhouetten vergleichen <!-- d6634380-ac42-5e50-be1e-becd880aa3bb -->
- [ ] Schnelle 180°-Drehung ohne falsches Occlusion-Culling <!-- 60d67e78-0a83-514b-93b4-5a4cc54e357b -->
- [ ] Draws und Dreiecke pro Pass erfassen <!-- 7cd0fe5b-5784-5aea-b4df-b96722b1c5f7 -->
- [ ] Keine unfaire Sichtbarkeit durch LOD <!-- 1e347bd4-2eae-5ca4-b363-2706af1c3ef4 -->

Planung 05.12.2026; kein Build-, Merge- oder Hardware-Nachweis. Vor Umsetzung Scope und exakten Consumer-Pin abgleichen.

Asset Deep Dive 05.12.2026 · Ergänzung:
AST-05/09 · Offline LOD-Error, independent/shared vertex streams und HLOD-Proxies vom Geometry Cooker übernehmen; GPU-Auswahl und Culling bleiben RND-03.

**ANM Consumer-Ergänzung · 06.12.2026:** ANM: Mesh LOD gemeinsam mit getrenntem Skeleton/Palette/IK/Update LOD evaluieren; conservative skinned bounds und Gameplay independence erhalten.

World Deep Dive 06.12.2026 · Ergänzung (WLD, offen):
WLD Cell- und Geometry LOD profile/HLOD/portal metadata; preserve conservative frustum/range behavior, invalidation on cuts, no gameplay collision changes.

**Weitere Teilschritte**

- [ ] Cooked LOD Error und World Bounds im GPU-/CPU-Consumer vergleichen <!-- 2d3845d3-aab1-54f4-9863-3aba9e0644d4 -->
- [ ] ANM: Mesh LOD gemeinsam mit getrenntem Skeleton/Palette/IK/Update LOD evaluieren; conservative skinned bounds und Gameplay independence erhalten. <!-- 40e83e52-d4bf-5904-bfd6-c6fb4af6fbab -->
- [ ] WLD Cell- und Geometry LOD profile/HLOD/portal metadata; preserve conservative frustum/range behavior, invalidation on cuts, no gameplay collision changes. <!-- 70fd13fd-14a0-5153-967d-4c7d8c6d3ea7 -->

`60779bce-1a92-5924-9b57-421948f43ff7` · `Novacore` · `renderer` · `RND-03` · `aaa-plan`
<!-- Nexus 3d8e8e3f-039c-59a7-a724-5afe380cfc3c | 2026-12-05T10:26:56.556Z | 2026-12-06T13:18:24.828Z -->

<a name="eng-751ff853"></a>

## ENG · P1 | RND-04 · Lineares HDR und gemeinsame PBR-Materialverträge schaffen

**Offen** · Priorität `high` · Stufe 6 · [02 · NovaCore Engine · Roadmap & Architecture](../reference/Roadmap.md)

**Voraussetzungen**  [ENG · B5/B6 Pass- und Frame-Orchestrierung schneiden](BASE.md#eng-0b67fe15) · [ENG · GPU-Allokation, Speicherbudget und Retirement vereinheitlichen](#eng-7a184f4b) · [ENG · PBR-/Licht-/Schatten-Vergleich erstellen](BASE.md#eng-b8045f6e) · [ENG · Owner-Idee Render Pipeline weiter schneiden](BASE.md#eng-783b4fca)

**Direkte Folgeaufgaben**  [ENG · Clustered Forward+ und lokale Lichtquellen entwickeln](#eng-6e6d0d64) · [ENG · Motion Vectors, AA und Upscaling-Vertrag implementieren](#eng-93094eac) · [ENG · Terrain Tiles und GPU-Vegetation skalierbar integrieren](#eng-3ad90626) · [ENG · GPU Particles, Decals und Transparenzpfade entwickeln](#eng-3397328e) · [NEM · Nemisis-Render-Consumer schrittweise auf Engine-Verträge umstellen](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/RND.md#nem-c7c82d17) · [STU · Renderer-Diagnostik und Authoring in bestehende Studio-Views integrieren](../../studio/tasks/RND.md#stu-e064ae8e) · [ENG · Material-/Shader-Asset-Cook und Surface-Type-Referenzen definieren](AST.md#eng-89dd22b8) · [STU · STU-P08a · Persistenten parameterbasierten Material-Instance-Editor integrieren](../../studio/tasks/STU.md#stu-ecd7e21b) · [ENG · STU-P08b · Shader Authoring Compile-/Reflection-/Last-Known-Good-Vertrag pilotieren](STU.md#eng-112c2eae)

Bestehende GGX/Smith/Schlick- und Sky-Specular-Implementierung erhalten. Scene Color HDR (z. B. RGBA16F), linearer Lichttransport, sRGB nur an Ein-/Ausgabe, Exposure, Tonemapping vor HUD. Material Templates/Instances, GPU Material Table, Reflection/Normal/AO/Emissive/Alpha/UV-Transform. Shader-Includes, begrenzte Permutationen, Reflection/Layout und Pipeline-Cache/Warmup.

Abnahme:

- [ ] Material-Lab mit Metall/Roughness und Farbparität <!-- 0a78adcb-902e-5bdd-b770-635fb95f770c -->
- [ ] HDR Highlight ohne Clipping <!-- 6744e1e9-7078-5525-a8a1-029f007621f9 -->
- [ ] Shader-Layout und Compile-Tests <!-- bb496212-a585-54c4-8f12-201125fae02a -->
- [ ] MASK in Depth/Shadow/Color identisch <!-- 1224fd05-c9c0-52dc-85ea-7ec9cf7174bb -->
- [ ] Pipeline Cache miss und Warmup messen <!-- 61bfe311-93ed-5416-8e7b-fee566e2acd4 -->

Planung 05.12.2026; kein Build-, Merge- oder Hardware-Nachweis. Vor Umsetzung Scope und exakten Consumer-Pin abgleichen.

Asset Deep Dive 05.12.2026 · Ergänzung:
AST-05 · Canonical Material/Instance/Surface-Type als Asset-Referenzmodell; RND-04 besitzt GPU-PBR-Template, Shader-/Descriptor-Layout und Runtime Material Table. MaterialX-Cook nur layout-kompatibel; keine separate Renderer-Materialpipeline.

**STU-Integration · 07.12.2026:** Studio Material Instance nutzt tatsächliche PBR Parameter und Shader Schema, keine unabhängigen Preview-only persistierten Werte.
Gemeinsame STU-Aufgabe: STU · P1 · STU-09 · STU-P08a · Persistenten parameterbasierten Material-Instance-Editor integrieren (native ID `ecd7e21b-2e7a-55f7-b705-f2aa186ed95e`). Bestehender Fach-Scope und Status bleiben erhalten.

**Weitere Teilschritte**

- [ ] Texture-/Material-Instance-Binding und Shader-Reflection mit AST-Cooker prüfen <!-- 828f1eff-f0c6-5029-82cb-7788e59b51cf -->
- [ ] Studio Material Instance nutzt tatsächliche PBR Parameter und Shader Schema, keine unabhängigen Preview-only persistierten Werte. <!-- 682a54e4-9931-51f7-88f2-063fc72ee839 -->

`751ff853-afb7-5135-9bfc-4541dd5252f9` · `Novacore` · `renderer` · `RND-04` · `aaa-plan`
<!-- Nexus 493a9a7f-f5fc-53fb-ad06-e9d87f5746f6 | 2026-12-05T10:26:56.556Z | 2026-12-07T09:36:04.950Z -->

<a name="eng-6e6d0d64"></a>

## ENG · P1 | RND-04 · Clustered Forward+ und lokale Lichtquellen entwickeln

**Offen** · Priorität `high` · Stufe 7 · [02 · NovaCore Engine · Roadmap & Architecture](../reference/Roadmap.md)

**Voraussetzungen**  [ENG · Lineares HDR und gemeinsame PBR-Materialverträge schaffen](#eng-751ff853) · [ENG · Device-Feature- und Queue-Negotiation modernisieren](#eng-cdd8133d)

**Direkte Folgeaufgaben**  [ENG · Cascaded und lokale Shadows mit Budget ausbauen](#eng-5c01aace) · [ENG · Baked GI, diffuse Probes und lokale Reflections integrieren](#eng-b302726c) · [ENG · Physikalische Atmosphäre, Sonne und Wetter-Datenmodell entwickeln](#eng-c574e3a4) · [ENG · GPU Particles, Decals und Transparenzpfade entwickeln](#eng-3397328e)

Forward-Renderer inkrementell behalten, Depth-/Normal-/Motion-Auxiliary-Targets nur nach Bedarf. View-Frustum-Cluster (z. B. 16×16, logarithmische Z-Slices als Versuch), Light Lists für Point/Spot und Directional; Overflow begrenzen, physikalische Attenuation und Exposure. Pass Scheduler mit expliziten Inputs/Outputs/Barriers, kein Wholesale Graph.

Abnahme:

- [ ] Night Facility mit vielen Lights <!-- f38e3ddb-9218-5426-8435-2d44d03ff90d -->
- [ ] Cluster Overflow deterministisch behandeln <!-- 4b741ea6-07c0-54de-b8e7-3dca477f38da -->
- [ ] Lichtreferenz und GPU-Pass-Time vergleichen <!-- cdbafae5-6398-55ba-be6d-55428a492e2d -->
- [ ] Transparenter Forward-Pfad bleibt kompatibel <!-- 08e3c061-c9f1-5554-b7ed-b6f9e4cfcd1c -->

Planung 05.12.2026; kein Build-, Merge- oder Hardware-Nachweis. Vor Umsetzung Scope und exakten Consumer-Pin abgleichen.

`6e6d0d64-4c2d-5c02-97c0-f1ce4906637c` · `Novacore` · `renderer` · `RND-04` · `aaa-plan`
<!-- Nexus e5dcb257-9ff0-5d1e-b164-89800a93ca43 | 2026-12-05T10:26:56.556Z | 2026-12-05T10:26:56.556Z -->

<a name="eng-5c01aace"></a>

## ENG · P1 | RND-04 · Cascaded und lokale Shadows mit Budget ausbauen

**Offen** · Priorität `mid` · Stufe 12 · [02 · NovaCore Engine · Roadmap & Architecture](../reference/Roadmap.md)

**Voraussetzungen**  [ENG · Clustered Forward+ und lokale Lichtquellen entwickeln](#eng-6e6d0d64) · [ENG · Hi-Z Occlusion und fehlerbasierte LODs erweitern](#eng-60779bce)

**Direkte Folgeaufgaben**  [ENG · Physikalische Atmosphäre, Sonne und Wetter-Datenmodell entwickeln](#eng-c574e3a4) · [ENG · Renderer-Produktionsgates und Hardware-Matrix abnehmen](#eng-a0b24358)

Bestehende DirectionalShadowMap und PCF nutzen. 2–4 Cascades, Texel Snapping, Cascade Blend, Receiver Bias, Light-Frustum-Culling und Shadow LOD. Shadow Atlas für lokale Spot/Point-Lichter, statische Caster cachen, dynamische Updates priorisieren. Screen-space Contact Shadows als Ergänzung zur bestehenden Approximation.

Abnahme:

- [ ] Caster außerhalb Kamera und animierte Gegner korrekt <!-- 09665686-9ca8-5f5b-acb4-1551e2cc41c1 -->
- [ ] Kein Acne/Peter Panning/Flicker bei Movement <!-- b1a87328-06b8-5fc4-a132-963810012183 -->
- [ ] Shadow Atlas/Updates begrenzt <!-- 4bb78bfb-49ef-5fcf-9faa-289863de63ad -->
- [ ] Near/Far GPU-Zeit und Referenzbilder <!-- e7f9fb7b-2f53-5ae2-b295-fb1e7fda160c -->

Planung 05.12.2026; kein Build-, Merge- oder Hardware-Nachweis. Vor Umsetzung Scope und exakten Consumer-Pin abgleichen.

`5c01aace-a3d8-53fd-a30e-7481125b55ef` · `Novacore` · `renderer` · `RND-04` · `aaa-plan`
<!-- Nexus d5693cf2-f2ba-5dc3-8eb0-3a4140b5341c | 2026-12-05T10:26:56.556Z | 2026-12-05T10:26:56.556Z -->

<a name="eng-b302726c"></a>

## ENG · P1 | RND-04 · Baked GI, diffuse Probes und lokale Reflections integrieren

**Offen** · Priorität `mid` · Stufe 11 · [02 · NovaCore Engine · Roadmap & Architecture](../reference/Roadmap.md)

**Voraussetzungen**  [ENG · Clustered Forward+ und lokale Lichtquellen entwickeln](#eng-6e6d0d64) · [ENG · Runtime-Chunks und komprimierte Texturen pilotieren](#eng-9c01f91b)

**Direkte Folgeaufgaben**  [ENG · GTAO und SSR mit stabilen Fallbacks einbauen](#eng-00e5893a) · [ENG · Physikalische Atmosphäre, Sonne und Wetter-Datenmodell entwickeln](#eng-c574e3a4) · [ENG · Renderer-Produktionsgates und Hardware-Matrix abnehmen](#eng-a0b24358)

Statische Lightmaps/Irradiance für mittelgroße Maps und bewegliche Objekte über SH-Probes. Lokale Cubemaps mit Box Projection, Blend und Occlusion; globales Sky-IBL bleibt Fallback. Baked Asset-/Studio-Pipeline, korrekte diffuse/specular Energiebilanz, optional Screen-space GI/DDGI erst später.

Abnahme:

- [ ] Licht durch Fenster und Farb-Bounce Referenz <!-- a2ff6ec3-0a98-5eba-b137-3fdcbbce6f22 -->
- [ ] Probe-Wechsel ohne Sprung <!-- 3bbc70ab-f6a8-58e8-b08a-5f1c1608bdf6 -->
- [ ] Dynamische Operator mit plausibler Umgebung <!-- 37235fa9-6d42-5752-ba49-9a897170e74f -->
- [ ] GPU/VRAM und Bake-Cache nachweisen <!-- f778e87a-dd8d-5544-80d1-c978fb8cdc22 -->

Planung 05.12.2026; kein Build-, Merge- oder Hardware-Nachweis. Vor Umsetzung Scope und exakten Consumer-Pin abgleichen.

`b302726c-5794-5a72-bbd9-4ba47ec8d3e6` · `Novacore` · `renderer` · `RND-04` · `aaa-plan`
<!-- Nexus d18b32d9-06d3-5b95-875d-a24d32921bec | 2026-12-05T10:26:56.556Z | 2026-12-05T10:26:56.556Z -->

<a name="eng-93094eac"></a>

## ENG · P1 | RND-05 · Motion Vectors, AA und Upscaling-Vertrag implementieren

**Offen** · Priorität `high` · Stufe 7 · [02 · NovaCore Engine · Roadmap & Architecture](../reference/Roadmap.md)

**Voraussetzungen**  [ENG · Lineares HDR und gemeinsame PBR-Materialverträge schaffen](#eng-751ff853) · [ENG · Persistente Render Scene und GPU Instance Storage einführen](#eng-c4827120)

**Direkte Folgeaufgaben**  [ENG · GTAO und SSR mit stabilen Fallbacks einbauen](#eng-00e5893a) · [ENG · Frame Pacing, Dynamic Resolution und Postprocessing härten](#eng-055604f3) · [ENG · GPU Particles, Decals und Transparenzpfade entwickeln](#eng-3397328e) · [ENG · First-/Third-Person Rendering und Skinning-Presentation optimieren](#eng-f7ba1998) · [ENG · ANM-P08a · Skinned PoseRevision, Palette Mapping und GPU-Fallback-Consumer härten](ANM.md#eng-40870f5e)

Depth/Normal/Motion/Reactive Mask sowie Current/Previous ViewProjection, ObjectTransforms, Skinning-Pose und Wind-Deformation. SMAA als günstiger Pfad, danach TAA/TAAU mit History Rejection, Jitter und Disocclusion; Upscaler-Adapter erst bei validierten Eingaben. Frame Generation zählt nicht zum Competitive-FPS-Ziel.

Abnahme:

- [ ] Schnelle Drehung, dünne Geometrie, Gegner, Viewmodel ohne starke Ghosting-Artefakte <!-- 3af4d932-66cc-54ef-9d4a-bb955ff20a19 -->
- [ ] History reset bei Teleport/Resize <!-- ae4bc7ec-fdf2-5552-b496-744969d2289a -->
- [ ] HUD native und stabil <!-- 8d66fc28-a6f3-5888-ba60-014ba75130d7 -->
- [ ] GPU-Budget und Lesbarkeit je AA-Pfad <!-- e249849c-34d2-569d-b2ca-916ea7d2a61b -->

Planung 05.12.2026; kein Build-, Merge- oder Hardware-Nachweis. Vor Umsetzung Scope und exakten Consumer-Pin abgleichen.

**ANM Consumer-Ergänzung · 06.12.2026:** ANM: Previous/Current PoseRevision und skinned motion vectors einschließlich teleport/spawn/discontinuity, GPU output lifetime und fallback in TAA-Vertrag aufnehmen.

**Weitere Teilschritte**

- [ ] ANM: Previous/Current PoseRevision und skinned motion vectors einschließlich teleport/spawn/discontinuity, GPU output lifetime und fallback in TAA-Vertrag aufnehmen. <!-- d2a684c1-327b-5188-baa0-27c0983b673d -->

`93094eac-211d-5391-9ed3-1b5cde727a99` · `Novacore` · `renderer` · `RND-05` · `aaa-plan`
<!-- Nexus ba8efae3-06b5-56f8-8029-40fbb6c0736e | 2026-12-05T10:26:56.556Z | 2026-12-06T07:47:03.744Z -->

<a name="eng-00e5893a"></a>

## ENG · P1 | RND-05 · GTAO und SSR mit stabilen Fallbacks einbauen

**Offen** · Priorität `mid` · Stufe 12 · [02 · NovaCore Engine · Roadmap & Architecture](../reference/Roadmap.md)

**Voraussetzungen**  [ENG · Motion Vectors, AA und Upscaling-Vertrag implementieren](#eng-93094eac) · [ENG · Baked GI, diffuse Probes und lokale Reflections integrieren](#eng-b302726c) · [ENG · Hi-Z Occlusion und fehlerbasierte LODs erweitern](#eng-60779bce)

**Direkte Folgeaufgaben**  [ENG · Wasser, nasse Oberflächen, Schnee und Eis als Materialsystem ausbauen](#eng-425bb45b) · [ENG · Optionale BLAS/TLAS und Ray Query als abgegrenzten Pilot prüfen](#eng-fdf5e3ac) · [ENG · Renderer-Produktionsgates und Hardware-Matrix abnehmen](#eng-a0b24358)

Depth Pyramid und Normal/Roughness/Scene Color für GTAO (zunächst halbaufgelöst) und hierarchisches SSR. AO beeinflusst indirektes Licht; SSR Hit Confidence und Probe-Fallback außerhalb des Bilds; Temporal Filter, Roughness und Ray-Distanz budgetieren.

Abnahme:

- [ ] Kontaktbereiche ohne übermäßige Abdunklung <!-- 72d5fb96-e8e1-56c1-9142-0b374a2d1736 -->
- [ ] SSR fehlende Treffer nie schwarz <!-- 26f617d5-3b03-538c-93c3-eb9f07ba1459 -->
- [ ] Disocclusion/Noise im Bewegungsreplay <!-- b0e8a35f-b756-5bec-a880-da77d2e575ef -->
- [ ] Abschaltbarer Raster-Fallback und GPU-Timings <!-- 39dd970b-03cd-53b5-8eae-54dec9fb64e3 -->

Planung 05.12.2026; kein Build-, Merge- oder Hardware-Nachweis. Vor Umsetzung Scope und exakten Consumer-Pin abgleichen.

`00e5893a-4814-5373-9d88-55db2c964ff7` · `Novacore` · `renderer` · `RND-05` · `aaa-plan`
<!-- Nexus 61d19cd3-6b2c-5847-8f08-7ed0a6d2474f | 2026-12-05T10:26:56.556Z | 2026-12-05T10:26:56.556Z -->

<a name="eng-055604f3"></a>

## ENG · P1 | RND-05 · Frame Pacing, Dynamic Resolution und Postprocessing härten

**Offen** · Priorität `mid` · Stufe 8 · [02 · NovaCore Engine · Roadmap & Architecture](../reference/Roadmap.md)

**Voraussetzungen**  [ENG · Motion Vectors, AA und Upscaling-Vertrag implementieren](#eng-93094eac) · [ENG · B3 Presentation / Targets: Resize-Lifetime-Gate](BASE.md#eng-b7f1b167)

**Direkte Folgeaufgaben**  [ENG · Renderer-Produktionsgates und Hardware-Matrix abnehmen](#eng-a0b24358)

Present Modes, VRR-fähiger Pfad soweit unterstützt, begrenzte Frames in Flight und Queue-Depth-Diagnostik; GPU-Timing-Regler mit Hysterese für Dynamic Resolution. HDR-Tonemap, Bloom, Exposure/Color Grading; Blur/DoF/Grain optional, HUD und Crosshair native Auflösung. Camera sampling und Simulation getrennt halten.

Abnahme:

- [ ] P95/P99 und Input-to-present messen <!-- 69da8179-b7d5-5547-888c-03100c5d03df -->
- [ ] Kein Auflösungs-Pumpen <!-- 45fa004a-a86a-5fee-a2a7-8c06819c34ad -->
- [ ] Resize und Present-Mode-Wechsel prüfen <!-- 208bd88f-6cf7-5cfe-8ac4-133e16a6bd70 -->
- [ ] 165 echte FPS ohne Frame Generation als Ziel <!-- ef4b6243-037a-584b-9736-53c021cf7368 -->

Planung 05.12.2026; kein Build-, Merge- oder Hardware-Nachweis. Vor Umsetzung Scope und exakten Consumer-Pin abgleichen.

MOV-Integration (05.12.2026): MOV-08: Frame Pacing/Present als RND-Verantwortung. Pre-Simulation-/Late-Look-Cursor aus MOV konsumieren; Input-to-Photon und GPU frame time getrennt messen.

NET-Integration (06.12.2026): NET-04/06: Render Presentation Timing mit Network Playback Age und Input-/Tick Trace korrelieren.

**CORE Consumer-Ergänzung · 06.12.2026:** Client Timing und dropped-time/catch-up Telemetry mit CORE-07/MOV-08 verknüpfen; Frame Pacing und GPU/Present Policy bleiben RND.

**Weitere Teilschritte**

- [ ] Input event/tick/submit/present IDs und Camera Pose Age gemeinsam erfassen <!-- 3c55a907-7105-5048-abf2-737a7248cf61 -->
- [ ] NET: Display/Render-Zeit und Simulation-/Snapshot-Zeit getrennt erfassen <!-- 55cd3b5c-3ee7-5502-aadb-9d80acafa495 -->
- [ ] Client Timing und dropped-time/catch-up Telemetry mit CORE-07/MOV-08 verknüpfen; Frame Pacing und GPU/Present Policy bleiben RND. <!-- fbbf7a35-96fe-5368-8e4d-0e57f799e157 -->

`055604f3-05a9-532c-b5f2-e8cebd623b42` · `Novacore` · `renderer` · `RND-05` · `aaa-plan`
<!-- Nexus d8d03ffb-b5d4-5105-a88e-ae81bb426bce | 2026-12-05T10:26:56.556Z | 2026-12-06T11:26:50.395Z -->

<a name="eng-c574e3a4"></a>

## ENG · P1 | RND-06 · Physikalische Atmosphäre, Sonne und Wetter-Datenmodell entwickeln

**Offen** · Priorität `mid` · Stufe 13 · [02 · NovaCore Engine · Roadmap & Architecture](../reference/Roadmap.md)

**Voraussetzungen**  [ENG · Clustered Forward+ und lokale Lichtquellen entwickeln](#eng-6e6d0d64) · [ENG · Cascaded und lokale Shadows mit Budget ausbauen](#eng-5c01aace) · [ENG · Baked GI, diffuse Probes und lokale Reflections integrieren](#eng-b302726c)

**Direkte Folgeaufgaben**  [ENG · Terrain Tiles und GPU-Vegetation skalierbar integrieren](#eng-3ad90626) · [ENG · Wasser, nasse Oberflächen, Schnee und Eis als Materialsystem ausbauen](#eng-425bb45b) · [ENG · WLD-P08c · Typed Environment-, Light- und Surface-Regionen als World-Verträge entwickeln](WLD.md#eng-f81f8311)

RenderSky vom Gradient-Pfad um LUTs für Transmittance, Multiple Scattering, Sky View und Aerial Perspective ergänzen. Rayleigh/Mie/Ozon, Sonnenazimut/-elevation/-radius (erdähnlich ca. 0,27°), Strahlung und Lichtfarbe aus einer Quelle. Height Fog als Basis; froxel-basierter Volumetric Fog, Cloud Layer/Shadows, zentrale Wind/Wetness/Precipitation-Daten.

Abnahme:

- [ ] Sonnenrichtung in Sky/Licht/Schatten konsistent <!-- 3c424f36-32b1-5a55-b8c9-daa9f9441335 -->
- [ ] Tag/Nacht und Sunset Referenz <!-- 77da3914-a872-57b4-996e-141c0f6b081f -->
- [ ] Fog-Sichtbehinderung in allen Presets gleichwertig <!-- d453fbae-4ddf-5af9-bcf5-573e037cfef9 -->
- [ ] LUT Updates und Volumetric Pass budgetiert <!-- 7c66a079-2a1d-5f57-a337-d7f76116177d -->

Planung 05.12.2026; kein Build-, Merge- oder Hardware-Nachweis. Vor Umsetzung Scope und exakten Consumer-Pin abgleichen.

World Deep Dive 06.12.2026 · Ergänzung (WLD, offen):
Typed World EnvironmentProfile / sky sun fog local regions aus WLD konsumieren, visuelle vs gameplay-affecting state explizit.

**Weitere Teilschritte**

- [ ] Typed World EnvironmentProfile / sky sun fog local regions aus WLD konsumieren, visuelle vs gameplay-affecting state explizit. <!-- ee999c48-767f-5a12-bd89-bc5da71ac58c -->

`c574e3a4-0046-520a-a0be-7f0d2fcf1227` · `Novacore` · `renderer` · `RND-06` · `aaa-plan`
<!-- Nexus 3565d2e6-f086-56ed-9295-55c91ce1f9e0 | 2026-12-05T10:26:56.556Z | 2026-12-06T13:18:24.828Z -->

<a name="eng-3ad90626"></a>

## ENG · P1 | RND-06 · Terrain Tiles und GPU-Vegetation skalierbar integrieren

**Offen** · Priorität `mid` · Stufe 14 · [02 · NovaCore Engine · Roadmap & Architecture](../reference/Roadmap.md)

**Voraussetzungen**  [ENG · Hi-Z Occlusion und fehlerbasierte LODs erweitern](#eng-60779bce) · [ENG · Lineares HDR und gemeinsame PBR-Materialverträge schaffen](#eng-751ff853) · [ENG · Physikalische Atmosphäre, Sonne und Wetter-Datenmodell entwickeln](#eng-c574e3a4)

**Direkte Folgeaufgaben**  [ENG · Wasser, nasse Oberflächen, Schnee und Eis als Materialsystem ausbauen](#eng-425bb45b) · [ENG · WLD-P08a · Terrain Tile Source, Material Layers und Seam-Verträge definieren](WLD.md#eng-0794215b) · [ENG · WLD-P08b · Deterministische Foliage Species, Placement Masks und Cell Records definieren](WLD.md#eng-aa55528e)

Quadtree Tiles/Heightfield/Material Blends, LOD-Seams und getrennte Collider. Gras nahe mit echten instanzierten Halmen, fern Cards/Terrain-Approximation; deterministische Density/Seed-Maps, Compute Culling, Wind Field, lokale Interaction Fields. Bäume mit Stamm/Ästen/Alpha-Masked Leaf Cards/Impostors, Two-sided Transmission, Shadow LOD.

Abnahme:

- [ ] Natural Environment mit Overdraw/Instanzen/GPU-Zeit <!-- 002875cb-3990-59cc-b0d5-7eb56c15ecca -->
- [ ] Keine LOD-Löcher oder Terrain-Collision-Abweichung <!-- 660e9f69-4588-5b9d-93ba-36df37cf0f02 -->
- [ ] Wind-Motion-Vectors und Shadow Masking prüfen <!-- 656a2409-3966-5526-ab0f-5c96fa5ebaa0 -->
- [ ] Sichtblockierende Vegetation bleibt in Low erhalten <!-- 7422f1da-203d-56f0-9074-74c7007e41d8 -->

Planung 05.12.2026; kein Build-, Merge- oder Hardware-Nachweis. Vor Umsetzung Scope und exakten Consumer-Pin abgleichen.

World Deep Dive 06.12.2026 · Ergänzung (WLD, offen):
WLD TerrainTile edge ownership, FoliageSpecies and deterministic per-cell seed/placement, PHY heightfield/mesh and low-preset parity verwenden.

**Weitere Teilschritte**

- [ ] WLD TerrainTile edge ownership, FoliageSpecies and deterministic per-cell seed/placement, PHY heightfield/mesh and low-preset parity verwenden. <!-- 0ddb64d2-7ecb-5d06-ab45-44bf47b08bea -->

`3ad90626-7f88-5c51-8c2a-ce814cc9c0fa` · `Novacore` · `renderer` · `RND-06` · `aaa-plan`
<!-- Nexus d09861a2-7fd3-5fb9-af78-60c118a1b4a7 | 2026-12-05T10:26:56.556Z | 2026-12-06T13:18:24.828Z -->

<a name="eng-425bb45b"></a>

## ENG · P1 | RND-06 · Wasser, nasse Oberflächen, Schnee und Eis als Materialsystem ausbauen

**Offen** · Priorität `mid` · Stufe 15 · [02 · NovaCore Engine · Roadmap & Architecture](../reference/Roadmap.md)

**Voraussetzungen**  [ENG · GTAO und SSR mit stabilen Fallbacks einbauen](#eng-00e5893a) · [ENG · Physikalische Atmosphäre, Sonne und Wetter-Datenmodell entwickeln](#eng-c574e3a4) · [ENG · Terrain Tiles und GPU-Vegetation skalierbar integrieren](#eng-3ad90626)

**Direkte Folgeaufgaben**  [ENG · Renderer-Produktionsgates und Hardware-Matrix abnehmen](#eng-a0b24358) · [ENG · WLD-P08c · Typed Environment-, Light- und Surface-Regionen als World-Verträge entwickeln](WLD.md#eng-f81f8311)

Kleine Wasserflächen mit Gerstner/Normal Layers, Fresnel, Beer-Lambert, Refraction, Foam und Probes/SSR. Pfützen über Wetness Masks und ggf. eigene Flächen. Snow Layer über Slope/Height/Occlusion, Schnee-/Schlamm-Footprints über bounded Surface Height Fields/Decals; Eis mit Thickness/Transmission. Surface-Type verbindet visuelle Materialdaten und getrennte Physics-Reibung.

Abnahme:

- [ ] Water/Snow Lab mit plausiblen Reflections und Absorption <!-- a5685dda-d535-59db-b819-571f1f684042 -->
- [ ] Footprints Dirty Regions, Limits und Ablauf <!-- 67fba124-4cc1-5185-bcdd-98083272484c -->
- [ ] Gleiches Surface-Type Asset in Game/Editor <!-- 7c67c8db-f2c6-5bdd-be8a-04b29b9620c1 -->
- [ ] Keine GPU-Verformung als autoritative Kollision <!-- 121129b3-7392-508c-b842-989d053d6b5c -->

Planung 05.12.2026; kein Build-, Merge- oder Hardware-Nachweis. Vor Umsetzung Scope und exakten Consumer-Pin abgleichen.

World Deep Dive 06.12.2026 · Ergänzung (WLD, offen):
WLD surface/water/puddle/snow/ice regions und SurfaceType links, keine Änderung an gameplay collision durch purely visual material.

**Weitere Teilschritte**

- [ ] WLD surface/water/puddle/snow/ice regions und SurfaceType links, keine Änderung an gameplay collision durch purely visual material. <!-- 56e43def-1ef9-5ded-87a5-e212944aca41 -->

`425bb45b-66c1-5697-a72a-cbd317291d48` · `Novacore` · `renderer` · `RND-06` · `aaa-plan`
<!-- Nexus 14744a72-de8a-578d-9581-293f5f404e37 | 2026-12-05T10:26:56.556Z | 2026-12-06T13:18:24.828Z -->

<a name="eng-3397328e"></a>

## ENG · P1 | RND-06 · GPU Particles, Decals und Transparenzpfade entwickeln

**Offen** · Priorität `mid` · Stufe 8 · [02 · NovaCore Engine · Roadmap & Architecture](../reference/Roadmap.md)

**Voraussetzungen**  [ENG · Clustered Forward+ und lokale Lichtquellen entwickeln](#eng-6e6d0d64) · [ENG · Motion Vectors, AA und Upscaling-Vertrag implementieren](#eng-93094eac) · [ENG · Lineares HDR und gemeinsame PBR-Materialverträge schaffen](#eng-751ff853)

**Direkte Folgeaufgaben**  [ENG · Renderer-Produktionsgates und Hardware-Matrix abnehmen](#eng-a0b24358)

Allgemeine Emitter/Pools, Compute Simulation, Lifetime/Sorting, Ribbons, Soft Particles und begrenzte Decals. Fire Flipbooks/Emission/Heat Distortion, Rauch, Staub, Regen, Schnee, Impacts; Alpha MASK vs BLEND, optional Weighted OIT. Gameplay-Sichtblocker als vertraglich konsistente Darstellung, keine kosmetische Simulation als Autorität.

Abnahme:

- [ ] Pool Overflow und Lebensdauer kontrollieren <!-- ad96e6f3-0390-5720-89c7-75cc0dc25e75 -->
- [ ] Transparenz/Overdraw und Reactive Mask messen <!-- c01e4957-155c-51db-8ee1-9604ddedddc5 -->
- [ ] Rauch-Preset-Fairness prüfen <!-- 52904939-5c99-5696-a1e3-de1813ad8644 -->
- [ ] Events über generische API aus Nemisis <!-- 219545d6-b8be-5f76-a22a-4aca88fae401 -->

Planung 05.12.2026; kein Build-, Merge- oder Hardware-Nachweis. Vor Umsetzung Scope und exakten Consumer-Pin abgleichen.

`3397328e-0d82-5368-8195-933a14f27745` · `Novacore` · `renderer` · `RND-06` · `aaa-plan`
<!-- Nexus 312793b3-ecd3-500a-8e23-29ce2bb93df1 | 2026-12-05T10:26:56.556Z | 2026-12-05T10:26:56.556Z -->

<a name="eng-f7ba1998"></a>

## ENG · P1 | RND-06 · First-/Third-Person Rendering und Skinning-Presentation optimieren

**Offen** · Priorität `mid` · Stufe 13 · [02 · NovaCore Engine · Roadmap & Architecture](../reference/Roadmap.md)

**Voraussetzungen**  [ENG · Persistente Render Scene und GPU Instance Storage einführen](#eng-c4827120) · [ENG · Motion Vectors, AA und Upscaling-Vertrag implementieren](#eng-93094eac) · [ENG · Mip- und Geometry-Residency unter VRAM-Druck steuern](#eng-c963a833) · [NEM · FP26 und Weapon-Sockets im Spiel reviewen](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/BASE.md#nem-c9666f3f)

**Direkte Folgeaufgaben**  [ENG · Renderer-Produktionsgates und Hardware-Matrix abnehmen](#eng-a0b24358) · [NEM · MOV-P09b · Collision-aware Camera Travel und visuelle Reconciliation verbessern](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/MOV.md#nem-6c46614c) · [NEM · NET-P06b · Remote Root, Animation und Equipment auf eine Timeline bringen](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/NET.md#nem-1a21371b) · [ENG · ANM-P08a · Skinned PoseRevision, Palette Mapping und GPU-Fallback-Consumer härten](ANM.md#eng-40870f5e) · [STU · STU-P06b · First-/Third-Person Preview-Perspektiven auf gemeinsamen Rig- und Camera-Vertrag anbinden](../../studio/tasks/STU.md#stu-46c2d39c) · [STU · STU-P06c · Character Preview auf gemeinsame GPU-Palette und CPU-Referenz integrieren](../../studio/tasks/STU.md#stu-3b66a4d5)

Isolierte Viewmodel-Projektion, hohe Texturpriorität, eigene FOV/LOD, kontrollierte Depth-Komposition. Vorhandenes GPU-Skinning und Shared Geometry mit per-instance Pose Palette, Wiederverwendung des Skinning-Outputs, vorherigen Posen, Character-/Shadow-LOD weiterentwickeln. Animation State bleibt getrennt.

Abnahme:

- [ ] 12 animierte Charaktere plus Viewmodel testen <!-- 13ef4cb5-ac8d-5974-b912-fee37336ee75 -->
- [ ] Keine doppelte Skinning-Arbeit pro Pass <!-- af868fc7-e0e9-5604-b457-5ff67700ef2d -->
- [ ] Hand/Waffen-Sockets und HUD-Lesbarkeit prüfen <!-- e3331596-61b9-5590-96e7-580a950fa02c -->
- [ ] VRAM und Skinned Vertices erfassen <!-- 4cde29d3-3a11-508c-9669-f240846a24f4 -->

Planung 05.12.2026; kein Build-, Merge- oder Hardware-Nachweis. Vor Umsetzung Scope und exakten Consumer-Pin abgleichen.

MOV-Integration (05.12.2026): MOV-08/09: bestätigte Presentation Pose und Movement Event IDs für First-/Third-Person; keine neue Movement-Simulation im Renderer.

**ANM Consumer-Ergänzung · 06.12.2026:** ANM: 80 B bind / 40 B output / 64 B matrix als aktueller Skinning ABI; gemeinsame pose/skin mapping, animated normal/tangent contract, GPU fallback pressure und First-/Third-Person Body/Arms-Publication prüfen.

**CORE Consumer-Ergänzung · 06.12.2026:** Palette/Skinning-Arbeit konsumiert gemeinsame Job-/Scratch-/Lease-Verträge; GPU-Skinning und sichere GPU-Ressourcen bleiben RND/ANM.

**STU-Integration · 07.12.2026:** Studio Character Preview an gemeinsamen GPU Palette/PoseRevision-Consumer anbinden, CPU-Referenz und Capability-Fallback erhalten.
Gemeinsame STU-Aufgabe: STU · P1 · STU-07 · STU-P06c · Character Preview auf gemeinsame GPU-Palette und CPU-Referenz integrieren (native ID `3b66a4d5-4043-5ebb-bc8d-6e7405371044`). Bestehender Fach-Scope und Status bleiben erhalten.

**Weitere Teilschritte**

- [ ] Camera/arms/reticle und animation events konsistent aus dem Presentation State extrahieren <!-- 6350a011-4c0f-5cb9-bfed-5bb18f072193 -->
- [ ] ANM: 80 B bind / 40 B output / 64 B matrix als aktueller Skinning ABI; gemeinsame pose/skin mapping, animated normal/tangent contract, GPU fallback pressure und First-/Third-Person Body/Arms-Publication prüfen. <!-- 9458f2ef-bff4-557f-bc35-31abb6319532 -->
- [ ] Palette/Skinning-Arbeit konsumiert gemeinsame Job-/Scratch-/Lease-Verträge; GPU-Skinning und sichere GPU-Ressourcen bleiben RND/ANM. <!-- f9cf338c-dcd0-52b3-b2d8-1b7569f2f36f -->
- [ ] Studio Character Preview an gemeinsamen GPU Palette/PoseRevision-Consumer anbinden, CPU-Referenz und Capability-Fallback erhalten. <!-- ab942b07-15eb-5b07-914c-0790cad6b83a -->

`f7ba1998-9d03-5b21-b272-4d2a9c5018a3` · `Novacore` · `renderer` · `RND-06` · `aaa-plan`
<!-- Nexus 6e554779-b489-5384-ad23-d8eeada48860 | 2026-12-05T10:26:56.556Z | 2026-12-07T09:36:04.950Z -->

<a name="eng-fdf5e3ac"></a>

## ENG · P2 | RND-07 · Optionale BLAS/TLAS und Ray Query als abgegrenzten Pilot prüfen

**Offen** · Priorität `mid` · Stufe 13 · [02 · NovaCore Engine · Roadmap & Architecture](../reference/Roadmap.md)

**Voraussetzungen**  [ENG · Device-Feature- und Queue-Negotiation modernisieren](#eng-cdd8133d) · [ENG · Persistente Render Scene und GPU Instance Storage einführen](#eng-c4827120) · [ENG · GTAO und SSR mit stabilen Fallbacks einbauen](#eng-00e5893a) · [ENG · Mip- und Geometry-Residency unter VRAM-Druck steuern](#eng-c963a833)

Erst nach Foundation/GPU Scene. Feature-Negotiation für acceleration_structure/ray_query/BDA samt Dependencies; Geometry Usage/Addresses, BLAS Cache, Scratch Pool, TLAS pro relevanter Scene, Timeline-Lifetime. Statische BLAS teilen/kompaktieren, dynamische Geometrie budgetiert aktualisieren. Debug-Ray-Query, dann kurze Contact Shadows und hybride Reflections mit Denoising, Probe-Fallback. Kein RT für Hit Registration.

Abnahme:

- [ ] Raster-Pfad auf Nicht-RT-Gerät unverändert <!-- 90bcdaa5-e01b-5446-aba3-a060c8acdb01 -->
- [ ] BLAS/TLAS Lifetime und Update validieren <!-- 7321cc51-8da2-5014-8b18-0a5bf01b23fe -->
- [ ] Memory und Build-/Trace-Kosten messen <!-- 102687af-bd3c-5b5d-ac06-d52b104094d0 -->
- [ ] Reflections zeitlich stabil <!-- 73d0a9f1-659a-5f71-9564-8b929cdf9cff -->
- [ ] Separate Entscheidung für RT GI/Path Tracing <!-- 87a2c1f3-3c25-520e-adf7-aee379d6c71b -->

Planung 05.12.2026; kein Build-, Merge- oder Hardware-Nachweis. Vor Umsetzung Scope und exakten Consumer-Pin abgleichen.

`fdf5e3ac-d2cc-57b5-b79e-2c0620947ec0` · `Novacore` · `renderer` · `RND-07` · `aaa-plan`
<!-- Nexus d03ef31a-2091-53c1-afd9-c6997456adf9 | 2026-12-05T10:26:56.556Z | 2026-12-05T10:26:56.556Z -->

<a name="eng-c0ff4c07"></a>

## ENG · P2 | RND-07 · Meshlets und Virtual Geometry als Research-Pilot evaluieren

**Offen** · Priorität `mid` · Stufe 13 · [02 · NovaCore Engine · Roadmap & Architecture](../reference/Roadmap.md)

**Voraussetzungen**  [ENG · Hi-Z Occlusion und fehlerbasierte LODs erweitern](#eng-60779bce) · [ENG · Mip- und Geometry-Residency unter VRAM-Druck steuern](#eng-c963a833)

Offline Meshoptimizer Cluster mit Bounds/Normal Cone und Error-Metrik; indexed/compute-compatible Pfad zuerst, Mesh Shader optional. Danach hierarchische Cluster-LODs, Page Directory, Streaming und crack-free Grenzen. Erst bei bewiesenem Vorteil auf Nysa/Geometry Stress einen Virtual-Geometry-Pfad vorschlagen; kein Nanite-Klon als Pflicht.

Abnahme:

- [ ] Vergleich gegen bestehende Indexed/MDI-Pipeline <!-- 899344bd-824c-5cea-8912-8f058da8d1f7 -->
- [ ] Cluster- und Page-Overhead messen <!-- b27e7deb-e8ae-5713-9daf-cfa555cb3b26 -->
- [ ] Keine Löcher/Cracks und fallbackfähige LODs <!-- 8886c483-8cb4-56a3-b63f-234756b12982 -->
- [ ] Owner-Entscheidung vor größerem Ausbau <!-- 36b412ad-6813-5441-9fd0-51f9347d6ba7 -->

Planung 05.12.2026; kein Build-, Merge- oder Hardware-Nachweis. Vor Umsetzung Scope und exakten Consumer-Pin abgleichen.

Asset Deep Dive 05.12.2026 · Ergänzung:
AST-05/09 · Offline Meshlet/Cluster und Page Directory über dieselbe Cook-/Package-Pipeline; Research bleibt optional und erfordert messbaren Vorteil. Keine AST-Duplikat-Aufgabe für Virtual Geometry.

`c0ff4c07-0058-5444-9025-3cfc2dab66ea` · `Novacore` · `renderer` · `RND-07` · `aaa-plan`
<!-- Nexus 1ffdfa45-667c-5464-82b3-18fec7a3b038 | 2026-12-05T10:26:56.556Z | 2026-12-05T11:33:03.994Z -->

<a name="eng-a0b24358"></a>

## ENG · P1 | RND-08 · Renderer-Produktionsgates und Hardware-Matrix abnehmen

**Offen** · Priorität `high` · Stufe 16 · [02 · NovaCore Engine · QA, Benchmarks & Contracts](../reference/Abnahme.md)

**Voraussetzungen**  [ENG · Mip- und Geometry-Residency unter VRAM-Druck steuern](#eng-c963a833) · [ENG · Cascaded und lokale Shadows mit Budget ausbauen](#eng-5c01aace) · [ENG · Baked GI, diffuse Probes und lokale Reflections integrieren](#eng-b302726c) · [ENG · Frame Pacing, Dynamic Resolution und Postprocessing härten](#eng-055604f3) · [ENG · GTAO und SSR mit stabilen Fallbacks einbauen](#eng-00e5893a) · [ENG · Wasser, nasse Oberflächen, Schnee und Eis als Materialsystem ausbauen](#eng-425bb45b) · [ENG · GPU Particles, Decals und Transparenzpfade entwickeln](#eng-3397328e) · [ENG · First-/Third-Person Rendering und Skinning-Presentation optimieren](#eng-f7ba1998) · [NEM · Nemisis-Render-Consumer schrittweise auf Engine-Verträge umstellen](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/RND.md#nem-c7c82d17) · [STU · Renderer-Diagnostik und Authoring in bestehende Studio-Views integrieren](../../studio/tasks/RND.md#stu-e064ae8e)

**Direkte Folgeaufgaben**  [ENG · Physics Production Acceptance und Server-/Movement-/SDK-Gates abnehmen](PHY.md#eng-4082939a) · [ENG · ANM-P01f · Animation-/Rigging-Contract und SDK-/GPU-Acceptance abnehmen](ANM.md#eng-d251e29a) · [ENG · WLD-P01b · World-Contract-, Cook-, Spatial- und Resource-Acceptance durchführen](WLD.md#eng-af3ecbf5) · [STU · STU-P04g · Mehrere Viewports und Dirty Rendering als begrenzten Pilot evaluieren](../../studio/tasks/STU.md#stu-93f3fe4f)

Alle zugelassenen Quality Tiers im repräsentativen Match, kaltem/warmem Streaming und Langzeitstress. Frame Time median/P95/P99/1% low, CPU/GPU, VRAM, Draws, Transfers, Queueing; adaptive Qualität ohne unfairen Vorteil. RTX 3060/RX6600- und RTX4070/RX7800XT-Klassen als Planungsreferenz, tatsächliche Geräte erst festlegen. Kein 165-FPS-Versprechen ohne Daten.

Abnahme:

- [ ] Benchmark-Matrix und Logs mit exakten SHAs/Pins <!-- 78f56510-310a-5971-9168-b780fca87a73 -->
- [ ] 165-FPS-P99-Ziel auf vereinbartem Profil bewerten <!-- 14c42aac-c897-5a96-9882-176abf793f65 -->
- [ ] Keine Validation-Errors, Leaks oder wiederholte Stutters <!-- 092c6c90-2bbc-5f0f-a96d-09b1e836644f -->
- [ ] Fallback-/Fairness- und Owner-Gate dokumentieren <!-- 47448ab5-331f-53ec-b6a7-0ab20c9ee0b7 -->

Planung 05.12.2026; kein Build-, Merge- oder Hardware-Nachweis. Vor Umsetzung Scope und exakten Consumer-Pin abgleichen.

Asset Deep Dive 05.12.2026 · Ergänzung:
AST-10 · Gemeinsame Benchmark-/Hardware-Gates. AST-Cook/IO/Cache/Package-Contracts separat nachweisen; RND-08 bleibt GPU-/Frame-Time-/Fairness-Gate. Keine Abnahme ohne reale Messungen.

Physics Deep Dive 05.12.2026 · Ergänzung:
PHY-11 · Gemeinsame Benchmark-Szenen/Pin-Kette für 165-FPS-Renderer und 60-Hz Physics; CPU/Server tick separat messen, keine automatische gegenseitige Freigabe.

**ANM Consumer-Ergänzung · 06.12.2026:** ANM: tatsächliche Local/Remote Pose, IK, Palette und GPU-Skinning-Kosten im gematchten 6v6 Hardware-Gate erfassen; neue Planungsbudgets keine gemessenen Garantien.

World Deep Dive 06.12.2026 · Ergänzung (WLD, offen):
Frontier/Nysa/Helion exact route/manifest, WLD visibility/extraction/residency/LOD/Terrain budgets im selben Hardware Gate messen.

**STU-Integration · 07.12.2026:** Echte Studio Offscreen Preview/Resize/Descriptor-Lifetime und getrennte CPU-/GPU-Trace als Consumer-Abnahme prüfen.
Gemeinsame STU-Aufgabe: ENG · P1 · STU-04 · STU-P04b · Backendneutrale Offscreen Preview Render Targets als RND-Consumer bereitstellen (native ID `04ea9a16-6d8f-5a36-b99d-8d9293ea8778`). Bestehender Fach-Scope und Status bleiben erhalten.

**Weitere Teilschritte**

- [ ] AST-10 Asset-Metriken und exakte Cook-/Package-Hashes im Benchmark-Bericht referenzieren <!-- c22922e4-17ee-51bb-bead-cd675d0e7a83 -->
- [ ] ANM: tatsächliche Local/Remote Pose, IK, Palette und GPU-Skinning-Kosten im gematchten 6v6 Hardware-Gate erfassen; neue Planungsbudgets keine gemessenen Garantien. <!-- e06f56ff-3681-5cb3-a3ef-6077ab4ebb63 -->
- [ ] Frontier/Nysa/Helion exact route/manifest, WLD visibility/extraction/residency/LOD/Terrain budgets im selben Hardware Gate messen. <!-- 32523a10-dafb-5b19-b9ef-dd3375102081 -->
- [ ] Echte Studio Offscreen Preview/Resize/Descriptor-Lifetime und getrennte CPU-/GPU-Trace als Consumer-Abnahme prüfen. <!-- 9f42b31a-2dc0-5617-889f-423cbff57d5c -->

`a0b24358-8b19-5c86-a426-e43619e2d66a` · `Novacore` · `renderer` · `RND-08` · `aaa-plan`
<!-- Nexus bb5fe18f-bd5d-5b0f-a9d2-06024193124d | 2026-12-05T10:26:56.556Z | 2026-12-07T09:36:04.950Z -->
