# NovaCore Engine · Assets und Content-Pipeline

[Gemeinsame Integration](../../README.md) · [NovaCore Engine](../README.md) · [Nemisis](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/README.md) · [NovaCore Studio](../../studio/README.md)

24 Aufgaben · [Reihenfolge](../../ORDER.md) · [Nemisis](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/AST.md) · [NovaCore Studio](../../studio/tasks/AST.md)

| Aufgabe | Nexus | Stufe | Direkte Voraussetzungen |
| --- | --- | ---: | ---: |
| [AST-00 · CPU-Import-, Cooker- und Asset-Baseline erfassen](#eng-a0cc50c6) | P0 · Offen | 2 | 1 |
| [AST-01 · AST-P01 · Node-Normalen und Transformketten korrigieren](#eng-b5676c68) | P0 · Offen | 3 | 1 |
| [AST-01 · AST-P02a · Checked Accessors und bounded File Reads](#eng-e7594006) | P0 · Offen | 5 | 3 |
| [AST-01 · AST-P02b · Gemeinsame sichere Source- und URI-Auflösung](#eng-8a0b275c) | P0 · Offen | 6 | 1 |
| [AST-01 · glTF Capability-Matrix und unterstützte Datenpfade definieren](#eng-3d81b39d) | P0 · Offen | 6 | 2 |
| [AST-01 · FBX-/Blender-Cooking-Profile schrittweise erweitern](#eng-e00bd578) | P1 · Offen | 7 | 2 |
| [AST-02 · Formatneutrale Mesh-, Scene- und Resource-Verträge schneiden](#eng-c4143a49) | P0 · Offen | 7 | 2 |
| [AST-02 · AST-P03 · Shared Geometry ohne Material-/Tiling-Kopien](#eng-aff4cbc1) | P0 · Offen | 8 | 1 |
| [AST-03 · GUID, Revision und atomare Registry-Mounts einführen](#eng-73a3d481) | P0 · Offen | 3 | 1 |
| [AST-03 · AST-P04 · Typisierten Dependency Resolver und Load Plans entwickeln](#eng-269226ed) | P0 · Offen | 4 | 1 |
| [AST-03 · Provenance-/Lizenz-Policy und Asset-Review-Vertrag entwerfen](#eng-a2aaf172) | P1 · Offen | 4 | 2 |
| [AST-04 · Bestehende Cooker in versionierte Rezepte und Build Graph integrieren](#eng-d5bcdb3e) | P0 · Offen | 8 | 3 |
| [AST-04 · Lokalen Derived Data Cache mit inkrementeller Invalidierung entwickeln](#eng-f0e79a9a) | P0 · Offen | 9 | 1 |
| [AST-05 · Geometry Cooker: LOD, Vertex Packing und Baking-Verträge ausbauen](#eng-06a81c27) | P0 · Offen | 9 | 2 |
| [AST-05 · Semantische Texture-Cook-Profile und Mips vorbereiten](#eng-3e6b0872) | P0 · Offen | 9 | 1 |
| [AST-05 · Material-/Shader-Asset-Cook und Surface-Type-Referenzen definieren](#eng-89dd22b8) | P1 · Offen | 10 | 4 |
| [AST-05 · Skeleton-/Animation-Assets separat cooken und Kompression prüfen](#eng-5060b20d) | P1 · Offen | 9 | 2 |
| [AST-05 · Collision-/Surface-Cook-Vertrag für Render, Physics und Server](#eng-24e48618) | P1 · Offen | 8 | 2 |
| [AST-06 · Bounded VFS und asynchrones Range-Read-Interface entwickeln](#eng-6abdf634) | P0 · Offen | 8 | 5 |
| [AST-06 · Versionierte Asset-Packages und Client-/Server-Closure pilotieren](#eng-adb82a30) | P0 · Offen | 11 | 4 |
| [AST-07 · Typisierte Asset Handles, Revisionen und CPU-Leases entwickeln](#eng-dd651d0b) | P0 · Offen | 8 | 4 |
| [AST-07 · Transaktionalen Reimport und Hot Reload mit Revision Swap entwickeln](#eng-b3510e93) | P1 · Offen | 12 | 3 |
| [AST-09 · Prefab-, World-Cell- und HLOD-Cook-Pilot vorbereiten](#eng-ff12cd85) | P1 · Offen | 12 | 4 |
| [AST-10 · Content-Produktionsgates, Clean Checkout und Stress-Matrix abnehmen](#eng-6fbcbb19) | P0 · Offen | 16 | 11 |

<a name="eng-a0cc50c6"></a>

## ENG · P0 | AST-00 · CPU-Import-, Cooker- und Asset-Baseline erfassen

**Offen** · Priorität `high` · Stufe 2 · [02 · NovaCore Engine · Roadmap & Architecture](../reference/Roadmap.md)

**Voraussetzungen**  [HQ · Revisionsregister vor Consumer-Test aktualisieren](../../INTEGRATION.md#hq-3d61414d)

**Direkte Folgeaufgaben**  [ENG · GUID, Revision und atomare Registry-Mounts einführen](#eng-73a3d481) · [ENG · Bestehende Cooker in versionierte Rezepte und Build Graph integrieren](#eng-d5bcdb3e) · [ENG · ANM-P04a · Animation Asset-, Pose- und Backend-Baseline erfassen](ANM.md#eng-7bd2cb4b)

AST-00 · Bestehenden Nysa-Benchmark (RND-00) als GPU-/Frame-Baseline referenzieren. Zusätzlich Asset-Manifest, Source/Cooked-Größen, tatsächlich eindeutige Vertex-/Index-/Image-Daten, Import-/Decode-Dauer und Peak RAM für GLB, FBX, KTX und Character-Cooks am exakten Audit-/Consumer-Pin erfassen. Cold/Warm OS- und DDC-Cache getrennt; repräsentative Props, Character und dichte Map auswählen. Keine alten Nysa-Zahlen übernehmen.

Abnahme:

- [ ] Asset- und Cooker-Inventar mit Toolversionen und SHA ablegen <!-- aa20fa97-9a2b-5cc0-a950-6ff1920bfe02 -->
- [ ] Cold/Warm Import und Cook messen; CPU Peak und temporäre Bytes erfassen <!-- 088fae4f-8e21-5b68-94a0-9a24b5879b53 -->
- [ ] Mehrfach verwendete Geometry/Textures und Materialvarianten quantifizieren <!-- e1ff87a3-8d33-5eca-9860-9c8e8f99c82d -->
- [ ] Nysa GPU-/Frame-Benchmark verlinken; keine zweite Benchmark-Definition <!-- 60825597-f6ec-5034-b950-131a13777f6e -->
- [ ] Fixierte Fixtures und Messskript mit reproduzierbarer Umgebung dokumentieren <!-- 11c32a92-1111-5eb8-ba96-1bd19e94b1fb -->

Planung 05.12.2026 · Quellcode-Audit, keine neue Implementierung oder Abnahme. Vor Umsetzung Scope, tatsächliche Revisionen und gemeinsame RND-Verträge abgleichen.

`a0cc50c6-41be-59b6-9d08-b84313a86171` · `Novacore` · `assets` · `AST-00` · `aaa-plan`
<!-- Nexus 646f041c-fe52-5858-8fa0-2970fbd27bdc | 2026-12-05T11:33:03.994Z | 2026-12-05T11:33:03.994Z -->

<a name="eng-b5676c68"></a>

## ENG · P0 | AST-01 · AST-P01 · Node-Normalen und Transformketten korrigieren

**Offen** · Priorität `high` · Stufe 3 · [02 · NovaCore Engine · Roadmap & Architecture](../reference/Roadmap.md)

**Voraussetzungen**  [ENG · Scene-Node-/Matrix-Extraktion planen und testen](BASE.md#eng-4947baab)

**Direkte Folgeaufgaben**  [ENG · glTF Capability-Matrix und unterstützte Datenpfade definieren](#eng-3d81b39d) · [ENG · Formatneutrale Mesh-, Scene- und Resource-Verträge schneiden](#eng-c4143a49) · [ENG · ANM-P01b · Skinning Transformräume und Normal-/Tangent-Vertrag absichern](ANM.md#eng-6e9c8ae3)

GltfDocument.cpp:617–624: applyNodeTransform verwendet transformVector für statisch gebackene Normalen. Inverse-Transpose der linearen Matrix, normalized normals, Singularitäts-/finite-Policy, Tangent-Handedness und Winding bei negativem Determinanten definieren. Mit bestehendem Scene-Node-/Matrix-Slice (#118/#123) abstimmen; keine globale Achsenkorrektur und keine Änderung der Skin-Bind-Transforms. Mechanischen Refactor von semantischem Fix trennen.

Abnahme:

- [ ] Asymmetrisches parent/child-TRS-Fixture mit nichtuniformem Scale erstellen <!-- 4dc5e85f-f793-5a2a-ad0f-7f3845a665ac -->
- [ ] Normal·transformierte Tangente ≈ 0 und RH/Winding prüfen <!-- 3ff88aef-3ee5-5028-b2b0-491f5a95c596 -->
- [ ] Negative/degenerate Scale, Bounds und Marker prüfen <!-- cd8e2133-25e2-569e-9ad6-ea89a5bc19e5 -->
- [ ] Skinned Bind Pose und Sockets ohne doppelte Transformation testen <!-- a0b0db16-e994-5284-81f9-7e7d650602b4 -->
- [ ] GLTF_TRACE, SDK und Material-/Consumer-Regression am exakten Kandidaten <!-- 1e605509-f43b-5409-a3c6-c797635c45e8 -->

Planung 05.12.2026 · Quellcode-Audit, keine neue Implementierung oder Abnahme. Vor Umsetzung Scope, tatsächliche Revisionen und gemeinsame RND-Verträge abgleichen.

**ANM Consumer-Ergänzung · 06.12.2026:** ANM: statischen Node-Normalen-Fix nicht mit animiertem Skinning-Fix verwechseln; unabhängige affine Geometrie-Oracles und gemeinsame Scale-/Winding-/Tangent-Verträge nutzen.

**Weitere Teilschritte**

- [ ] ANM: statischen Node-Normalen-Fix nicht mit animiertem Skinning-Fix verwechseln; unabhängige affine Geometrie-Oracles und gemeinsame Scale-/Winding-/Tangent-Verträge nutzen. <!-- d0bc0fa8-a6b9-521c-92a2-e58645ce18e7 -->

`b5676c68-f218-5e57-a528-abe2542b828e` · `Novacore` · `assets` · `AST-01` · `aaa-plan`
<!-- Nexus 48a53124-0567-5a3a-a556-4e91fa4e7ab6 | 2026-12-05T11:33:03.994Z | 2026-12-06T07:47:03.744Z -->

<a name="eng-e7594006"></a>

## ENG · P0 | AST-01 · AST-P02a · Checked Accessors und bounded File Reads

**Offen** · Priorität `high` · Stufe 5 · [02 · NovaCore Engine · Roadmap & Architecture](../reference/Roadmap.md)

**Voraussetzungen**  [ENG · glTF Accessors & Material-Transform-Index](BASE.md#eng-7fa48a5c) · [ENG · CORE-P03a · Allgemeines readTextFile gegen Seek-/Größen-/Short-Read-Fehler härten](CORE.md#eng-984fca49) · [ENG · CORE-P03c · Typisierte Config Documents mit kollisionsfreier Legacy-Path-Fassade entwickeln](CORE.md#eng-f11a56a6)

**Direkte Folgeaufgaben**  [ENG · AST-P02b · Gemeinsame sichere Source- und URI-Auflösung](#eng-8a0b275c) · [ENG · glTF Capability-Matrix und unterstützte Datenpfade definieren](#eng-3d81b39d) · [ENG · Bounded VFS und asynchrones Range-Read-Interface entwickeln](#eng-6abdf634) · [ENG · ANM-P01c · Cubic-Spline-Treue und segmentbezogene Clip Validation herstellen](ANM.md#eng-34915099) · [ENG · AUD-P05b · Bounded Audio Decoder und Offline-Cook-Rezepte entwickeln](AUD.md#eng-b16f5a2b)

GltfAccessors.cpp reserviert deklarierte Counts vor vollständiger Range-Prüfung; Offset/Stride/Count-Arithmetik absichern. GltfSource.cpp GLB Header/Chunk-Length, Alignment und Legacy-Verträge charakterisieren; io/FileSystem.cpp tellg/negative size/short read prüfen. Per-Asset und globales Decode-/Allocation-Budget, finite Werte, Node-Tiefe und Limits vor reserve/resize. Vorhandene Fehlerdiagnosen und gültige Fixtures erhalten.

Abnahme:

- [ ] Checked Add/Mul und vollständige Bytebereiche vor Allokation testen <!-- 81b4d506-5f19-5586-8fd3-eeb0c0763770 -->
- [ ] GLB Header, Chunk-Reihenfolge/Length und inkompatible Inputs prüfen <!-- e7698780-a252-5f3a-a3ef-cf12395f2c99 -->
- [ ] Short read, fehlende Datei und negative/überlange Größen sauber melden <!-- 89ced914-e9be-59cc-9f3c-95e0ec179968 -->
- [ ] Malformed Accessors, Counts, Strides, Indizes und NaN/Inf regressionsprüfen <!-- 733573b3-3ec7-514b-afa8-2a497044533a -->
- [ ] Sanitizer/Fuzz-Corpus mit begrenzten CPU-/RAM-Settings ausführen <!-- bd58b8c9-2056-570d-9cca-b287ec7d3892 -->

Planung 05.12.2026 · Quellcode-Audit, keine neue Implementierung oder Abnahme. Vor Umsetzung Scope, tatsächliche Revisionen und gemeinsame RND-Verträge abgleichen.

**CORE Consumer-Ergänzung · 06.12.2026:** Allgemeinen CORE bounded File Reader und typed Config Parser nutzen; AST checked accessor arithmetic/stride/range und glTF consumer tests bleiben hier. Keine doppelte File-Reader-Implementierung.

**AUD-Integration (06.12.2026; offen):** Audio-Dateiheader, kumuliertes Byte-/Framebudget und Short Read in gemeinsamen bounded Reader-Vertrag aufnehmen.
Kanonische Audio-Consumer: ENG · P1 | AUD-04 · AUD-P05b · Bounded Audio Decoder und Offline-Cook-Rezepte entwickeln (Task b16f5a2b-f1df-5ded-899d-c0d0e7f4aa69). Bestehende fachliche Ownership und Status unverändert; dies ist keine zusätzliche harte Voraussetzung für frühere Teilabnahmen.

**Weitere Teilschritte**

- [ ] Allgemeinen CORE bounded File Reader und typed Config Parser nutzen; AST checked accessor arithmetic/stride/range und glTF consumer tests bleiben hier. Keine doppelte File-Reader-Implementierung. <!-- 6702ce4f-2971-5238-8a36-bed2e592d7f2 -->
- [ ] AUD-Integration: Audio-Dateiheader, kumuliertes Byte-/Framebudget und Short Read in gemeinsamen bounded Reader-Vertrag aufnehmen. <!-- 25089619-3664-555a-a9e6-ebc4b50de797 -->

`e7594006-ed62-5bff-bb2b-e4973af4254d` · `Novacore` · `assets` · `AST-01` · `aaa-plan`
<!-- Nexus 5ab5230a-4f00-5afd-a5f6-bd3a7a117b6a | 2026-12-05T11:33:03.994Z | 2026-12-06T16:09:41.713Z -->

<a name="eng-8a0b275c"></a>

## ENG · P0 | AST-01 · AST-P02b · Gemeinsame sichere Source- und URI-Auflösung

**Offen** · Priorität `high` · Stufe 6 · [02 · NovaCore Engine · Roadmap & Architecture](../reference/Roadmap.md)

**Voraussetzungen**  [ENG · AST-P02a · Checked Accessors und bounded File Reads](#eng-e7594006)

**Direkte Folgeaufgaben**  [ENG · FBX-/Blender-Cooking-Profile schrittweise erweitern](#eng-e00bd578) · [ENG · Bounded VFS und asynchrones Range-Read-Interface entwickeln](#eng-6abdf634)

GltfSource::loadBufferUri normalisiert lokale URI ohne gemeinsame Root-Prüfung; ProjectAssetPath.hpp besitzt bereits regularUnderRoot für vertrauenswürdige Projektquellen. Ein gemeinsamer erlaubter Root/Mount-Vertrag für glTF Buffer, Image und Offline-Importer. Nach Prozentdekodierung Traversal, absolute Pfade, Symlink-Escape und unzulässige Schemes abweisen. Data URI decode-size vorher begrenzen. Externe DCC-Imports isolieren und keine ungeprüften Scripts starten.

Abnahme:

- [ ] Gültige relative URI und Data URI weiterhin lesen <!-- 70198125-fe42-555d-ada1-c98af24b93fd -->
- [ ] Traversal, escaped Path, symlink und unerlaubte URI-Schemata als negative Fixtures <!-- 304f986e-9c89-5994-9196-4bb570bf594e -->
- [ ] Bilder und externe Buffer derselben Root-Policy unterstellen <!-- 221de0c6-5161-5e3f-b516-d21fd91d90b8 -->
- [ ] Zwei Trust-Profile für Projektassets und externe Authoring-Dateien dokumentieren <!-- 5980f7e4-8a68-5374-bca2-9df763954b2d -->
- [ ] Fehler lässt bestehende gültige Asset-Revision erhalten <!-- cebcc9f3-0cdd-5ff6-959f-33809e3935d4 -->

Planung 05.12.2026 · Quellcode-Audit, keine neue Implementierung oder Abnahme. Vor Umsetzung Scope, tatsächliche Revisionen und gemeinsame RND-Verträge abgleichen.

**CORE Consumer-Ergänzung · 06.12.2026:** CORE File Error/Path Identity mit sicherer AST URI-/VFS-Policy verbinden; lexically_normal allein ist keine sichere canonical Pfadprüfung.

**Weitere Teilschritte**

- [ ] CORE File Error/Path Identity mit sicherer AST URI-/VFS-Policy verbinden; lexically_normal allein ist keine sichere canonical Pfadprüfung. <!-- 9b634d5e-c04e-5159-8c73-5d8ca7d19622 -->

`8a0b275c-e2cb-5f82-b6fe-552095643a25` · `Novacore` · `assets` · `AST-01` · `aaa-plan`
<!-- Nexus 4025fe1e-4092-5f50-a967-531c2d32cae5 | 2026-12-05T11:33:03.994Z | 2026-12-06T11:26:50.395Z -->

<a name="eng-3d81b39d"></a>

## ENG · P0 | AST-01 · glTF Capability-Matrix und unterstützte Datenpfade definieren

**Offen** · Priorität `high` · Stufe 6 · [02 · NovaCore Engine · Roadmap & Architecture](../reference/Roadmap.md)

**Voraussetzungen**  [ENG · AST-P02a · Checked Accessors und bounded File Reads](#eng-e7594006) · [ENG · AST-P01 · Node-Normalen und Transformketten korrigieren](#eng-b5676c68)

**Direkte Folgeaufgaben**  [ENG · FBX-/Blender-Cooking-Profile schrittweise erweitern](#eng-e00bd578) · [ENG · Formatneutrale Mesh-, Scene- und Resource-Verträge schneiden](#eng-c4143a49) · [ENG · ANM-P01c · Cubic-Spline-Treue und segmentbezogene Clip Validation herstellen](ANM.md#eng-34915099)

GltfAccessors/GltfDocument/AnimationBridge: required vs optional extensions explizit dispatchen; Unsupported-Required ablehnen, Fallback diagnostizieren. Tangents/Vertex Colors, Sparse Accessors, Primitive Modes, Scene Selection, Multiple Nodes und Material Texture Transforms in getrennten Slices. KHR_texture_transform mit RND-04; KHR_texture_basisu/mesh_quantization/EXT_meshopt_compression mit AST-05/RND-02. Lights/emissive/unlit/instancing danach; clearcoat/transmission/ior/volume/sheen/specular/Draco nur nach Consumer. CubicSpline linearer Fallback nicht als volle Unterstützung deklarieren.

Abnahme:

- [ ] Support-/Fallback-/Reject-Matrix pro Extension und Semantic veröffentlichen <!-- 368a8e4b-2bb6-54c8-856f-5e1901b4ff83 -->
- [ ] Khronos Validator und positive/negative Referenzfixtures einbinden <!-- b15ef321-5200-5962-b51a-fda5930d70ed -->
- [ ] Sparse/unsupported Modes explizit behandeln, keine stille Datenvernichtung <!-- bd73c337-80ea-5f83-90d7-85307167557c -->
- [ ] Tangent-/Color-Stream und UV-Transform-Vertrag mit Renderer prüfen <!-- 30b5992e-ea03-5af1-be5b-c66c913217a0 -->
- [ ] CubicSpline-Quelltrajektorie und deklarierte Approximation charakterisieren <!-- 30592a53-5dbb-54e3-8acb-96e97e51d40f -->

Planung 05.12.2026 · Quellcode-Audit, keine neue Implementierung oder Abnahme. Vor Umsetzung Scope, tatsächliche Revisionen und gemeinsame RND-Verträge abgleichen.

**ANM Consumer-Ergänzung · 06.12.2026:** ANM: Capability Matrix um Cubic-Spline-Treue, multi-skin/pose helpers, segment scale singularity und morph targets als ausdrücklich offene Unterstützung erweitern.

**Weitere Teilschritte**

- [ ] ANM: Capability Matrix um Cubic-Spline-Treue, multi-skin/pose helpers, segment scale singularity und morph targets als ausdrücklich offene Unterstützung erweitern. <!-- e7242eca-9f64-5177-b0f3-1b70353dd78a -->

`3d81b39d-4c76-55f1-94e4-fe2e1875e68b` · `Novacore` · `assets` · `AST-01` · `aaa-plan`
<!-- Nexus e988e4ef-9194-5985-8c99-6c22e482c989 | 2026-12-05T11:33:03.994Z | 2026-12-06T07:47:03.744Z -->

<a name="eng-e00bd578"></a>

## ENG · P1 | AST-01 · FBX-/Blender-Cooking-Profile schrittweise erweitern

**Offen** · Priorität `mid` · Stufe 7 · [02 · NovaCore Engine · Roadmap & Architecture](../reference/Roadmap.md)

**Voraussetzungen**  [ENG · AST-P02b · Gemeinsame sichere Source- und URI-Auflösung](#eng-8a0b275c) · [ENG · glTF Capability-Matrix und unterstützte Datenpfade definieren](#eng-3d81b39d)

tools/asset_cook/fbx_inspect.cpp, cook_fbx.py und test_fbx_cook.py beibehalten (ufbx 0.23.1 / Blender 5.1.0, Offline). Heute ein gebackener skinned Take, 1–4 Bone Influences, begrenzte Features. Profile Static, Skeletal, Animation-only, Scene, Collision, Collection. Pre/Post-Rotations, Pivots, geometric transforms, parent inheritance, Einheiten/Axis und Bone/Bind Pose erhalten; weitere Takes/externe Texturen/Morphs nur isoliert nach Fixture. .blend/OBJ/weiteres Format nur bei Bedarf, kein Runtime-FBX/Blender.

Abnahme:

- [ ] Centimetre-Fixture sowie asymmetric transforms/markers prüfen <!-- b3e80437-55d8-547e-b25b-6608d1977907 -->
- [ ] Static, skinned und animation-only Profile klar validieren <!-- e1eb48b1-caf2-5b83-8943-51d7d6ff7f58 -->
- [ ] Multi-Take und nicht unterstützte Source Features sauber melden <!-- 3c04ce67-67a1-5765-8f1b-aa186073a444 -->
- [ ] Tri-count, Materials, Weight Sum, bind pose und Clips gegen Engine-Inspector prüfen <!-- fcd22156-221c-5d0e-993f-08f5067005a1 -->
- [ ] Fehlgeschlagener Cook erhält den letzten gültigen Kandidaten <!-- 44c14080-a155-56a9-a35c-3f23f4eea671 -->

Planung 05.12.2026 · Quellcode-Audit, keine neue Implementierung oder Abnahme. Vor Umsetzung Scope, tatsächliche Revisionen und gemeinsame RND-Verträge abgleichen.

`e00bd578-4255-5ac1-93af-26a1efd3deff` · `Novacore` · `assets` · `AST-01` · `aaa-plan`
<!-- Nexus 74f86912-50f8-516d-a3a2-9f636965e133 | 2026-12-05T11:33:03.994Z | 2026-12-05T11:33:03.994Z -->

<a name="eng-c4143a49"></a>

## ENG · P0 | AST-02 · Formatneutrale Mesh-, Scene- und Resource-Verträge schneiden

**Offen** · Priorität `high` · Stufe 7 · [02 · NovaCore Engine · Roadmap & Architecture](../reference/Roadmap.md)

**Voraussetzungen**  [ENG · AST-P01 · Node-Normalen und Transformketten korrigieren](#eng-b5676c68) · [ENG · glTF Capability-Matrix und unterstützte Datenpfade definieren](#eng-3d81b39d)

**Direkte Folgeaufgaben**  [ENG · Runtime-Chunks und komprimierte Texturen pilotieren](RND.md#eng-9c01f91b) · [ENG · AST-P03 · Shared Geometry ohne Material-/Tiling-Kopien](#eng-aff4cbc1) · [ENG · Bestehende Cooker in versionierte Rezepte und Build Graph integrieren](#eng-d5bcdb3e) · [ENG · Material-/Shader-Asset-Cook und Surface-Type-Referenzen definieren](#eng-89dd22b8) · [ENG · Skeleton-/Animation-Assets separat cooken und Kompression prüfen](#eng-5060b20d) · [ENG · Collision-/Surface-Cook-Vertrag für Render, Physics und Server](#eng-24e48618) · [ENG · Typisierte Asset Handles, Revisionen und CPU-Leases entwickeln](#eng-dd651d0b) · [ENG · ANM-P01b · Skinning Transformräume und Normal-/Tangent-Vertrag absichern](ANM.md#eng-6e9c8ae3) · [ENG · WLD-P02b · Playable-, Collision-, Render- und Recovery-Bounds trennen](WLD.md#eng-835a8343)

GltfMeshData aktuell Import- und Runtime-Source zugleich; eine kleine formatneutrale Canonical IR an konkretem GLB/FBX-Fixture extrahieren: MeshSourceData, typed streams, sections/bounds, SceneInstance, Texture/Material, Skeleton/Clip und CollisionRef. Source → Canonical → Cooked → Runtime explizit trennen, vorhandene GltfDocument/Renderer APIs und Novacore::Engine per Adapter erhalten. Kein permanentes doppeltes Datenmodell.

Abnahme:

- [ ] Stabile öffentliche Header und minimalen Adapter definieren <!-- 483075eb-707a-50c1-a3d7-ae07cd4709b9 -->
- [ ] Vergleichbarer FBX-/GLB-Output durch denselben Cooker <!-- f4a6aace-aabd-5eea-8134-4f6a12deefaf -->
- [ ] Geometry, instance transform, material binding und skin binding separat <!-- ca2e85f7-e1c7-50ae-918d-75a876c1dd08 -->
- [ ] Bounds/Node IDs und Legacy-Consumer-Parität belegen <!-- ccea3f85-c7a4-55f5-b92f-f25cc68c1b43 -->
- [ ] Neue Verantwortungsgrenzen in Asset CMake und Architektur-Doku aufnehmen <!-- 645e818d-e856-517a-8383-0f2ee55fce8c -->

Planung 05.12.2026 · Quellcode-Audit, keine neue Implementierung oder Abnahme. Vor Umsetzung Scope, tatsächliche Revisionen und gemeinsame RND-Verträge abgleichen.

Physics Deep Dive 05.12.2026 · Ergänzung:
PHY-02 · Formatneutrale Collider-/Shape-Referenzen und physics asset identity an AST-Datenmodell anbinden, keine Asset-ID als native solver handle serialisieren.

World Deep Dive 06.12.2026 · Ergänzung (WLD, offen):
World authored hierarchy und transform bounds T*Ry*Rx*Rz*S, nonuniform scale/shear policy und stable geometry references absichern.

**Weitere Teilschritte**

- [ ] World authored hierarchy und transform bounds T*Ry*Rx*Rz*S, nonuniform scale/shear policy und stable geometry references absichern. <!-- 5e8abb71-8dd3-5c1d-a161-f5b420cdb532 -->

`c4143a49-1022-5009-b4fc-3e832a0c7be6` · `Novacore` · `assets` · `AST-02` · `aaa-plan`
<!-- Nexus 71c0b1d1-0aab-5073-80a8-f9f2498ab088 | 2026-12-05T11:33:03.994Z | 2026-12-06T13:18:24.828Z -->

<a name="eng-aff4cbc1"></a>

## ENG · P0 | AST-02 · AST-P03 · Shared Geometry ohne Material-/Tiling-Kopien

**Offen** · Priorität `high` · Stufe 8 · [02 · NovaCore Engine · Roadmap & Architecture](../reference/Roadmap.md)

**Voraussetzungen**  [ENG · Formatneutrale Mesh-, Scene- und Resource-Verträge schneiden](#eng-c4143a49)

**Direkte Folgeaufgaben**  [ENG · Geometry Cooker: LOD, Vertex Packing und Baking-Verträge ausbauen](#eng-06a81c27) · [ENG · Prefab-, World-Cell- und HLOD-Cook-Pilot vorbereiten](#eng-ff12cd85) · [NEM · AST-P06 · Game-Asset-Loading an gemeinsame Engine-Verträge migrieren](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/AST.md#nem-04d2ce63) · [STU · Content Import Wizard und transaktionalen Reimport integrieren](../../studio/tasks/AST.md#stu-c12af618) · [STU · Asset Inspector, Dependency Viewer und Thumbnail-Cache ausbauen](../../studio/tasks/AST.md#stu-7e7de28b) · [ENG · WLD-P07b · World Instance Batch Compatibility und RND-Consumer-Gates definieren](WLD.md#eng-99116f30) · [NEM · WLD-P07e · Nemisis World-Presentation auf gemeinsame Instance-/Material-/LOD-Verträge migrieren](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/WLD.md#nem-158107bc) · [STU · STU-P04h · WorldMeshResources auf revisionsbasierte Dirty- und Dependency-Deltas umstellen](../../studio/tasks/STU.md#stu-bb7db904) · [STU · STU-P08a · Persistenten parameterbasierten Material-Instance-Editor integrieren](../../studio/tasks/STU.md#stu-ecd7e21b)

GltfDocument.cpp:1302–1348 kopiert/bäckt Primitive je Node-Instanz; Mesh.cpp/GpuMeshStore sowie Nemisis AuthoredMeshes.cpp und Studio WorldMeshResources.cpp besitzen teilweise getrennte Variante-Keys. Statische Mesh-Identität von Node-Transform/Material-Identity lösen; shared immutable geometry mit kompatiblen Skin-/LOD-/Vertex-Layouts. Material-Overrides nicht erneut importieren. CPU-Slice zuerst; GPU Binding und GPU Scene über RND-03/04 gemeinsam integrieren.

Abnahme:

- [ ] GLB mit 100 identischen Mesh-Nodes und unterschiedlichen Transforms importieren <!-- 76d9bc61-64fb-57d1-9021-d1d4fcff6d58 -->
- [ ] Eine gemeinsame Geometry-Identität und separate Instance-/Material-Bindings prüfen <!-- 4aa7cd45-07f7-53aa-9c2d-0aa1e07df9bf -->
- [ ] Nichtuniforme/negative Scale, Bounds, Winding und skinned Fixture erhalten <!-- c6a87804-de82-57b4-9948-3eb7019d006e -->
- [ ] CPU/GPU eindeutige Bytes und Vertex-/Index-Records vorher/nachher messen <!-- 0edefc87-5580-5f6b-8d72-226ccfe43795 -->
- [ ] Editor-/Game-Adapter und Kollision/Surface-Parität belegen <!-- a170ff76-8b95-5eaa-a527-202d10cb9ab0 -->

Planung 05.12.2026 · Quellcode-Audit, keine neue Implementierung oder Abnahme. Vor Umsetzung Scope, tatsächliche Revisionen und gemeinsame RND-Verträge abgleichen.

World Deep Dive 06.12.2026 · Ergänzung (WLD, offen):
WorldSurfaceResourceKey enthält texture + tiling bits; kompatible overrides müssen shared Geometry behalten, CPU/GPU unique bytes und UV-Varianten prüfen.

**STU-Integration · 07.12.2026:** Studio Surface/Tiling-Varianten und Mesh Resource Keys auf shared geometry/material handles migrieren; tatsächliche Geometry copies messen.
Gemeinsame STU-Aufgabe: STU · P1 · STU-05 · STU-P04h · WorldMeshResources auf revisionsbasierte Dirty- und Dependency-Deltas umstellen (native ID `bb7db904-9f80-5f06-a6cf-509abafc5e68`). Bestehender Fach-Scope und Status bleiben erhalten.

**Weitere Teilschritte**

- [ ] WorldSurfaceResourceKey enthält texture + tiling bits; kompatible overrides müssen shared Geometry behalten, CPU/GPU unique bytes und UV-Varianten prüfen. <!-- 56744e8e-ec0e-5068-89ed-cf57af1fdfff -->
- [ ] Studio Surface/Tiling-Varianten und Mesh Resource Keys auf shared geometry/material handles migrieren; tatsächliche Geometry copies messen. <!-- 264d917a-9516-5236-9847-9bce949ce38f -->

`aff4cbc1-b0f6-5c9f-aa7e-1f43157593e1` · `Novacore` · `assets` · `AST-02` · `aaa-plan`
<!-- Nexus 81f99a0f-b8ce-5dbc-9496-1b00f9d49f0a | 2026-12-05T11:33:03.994Z | 2026-12-07T09:36:04.950Z -->

<a name="eng-73a3d481"></a>

## ENG · P0 | AST-03 · GUID, Revision und atomare Registry-Mounts einführen

**Offen** · Priorität `high` · Stufe 3 · [02 · NovaCore Engine · Roadmap & Architecture](../reference/Roadmap.md)

**Voraussetzungen**  [ENG · CPU-Import-, Cooker- und Asset-Baseline erfassen](#eng-a0cc50c6)

<details><summary>12 direkte Folgeaufgaben</summary>

[ENG · AST-P04 · Typisierten Dependency Resolver und Load Plans entwickeln](#eng-269226ed) · [ENG · Provenance-/Lizenz-Policy und Asset-Review-Vertrag entwerfen](#eng-a2aaf172) · [ENG · Bounded VFS und asynchrones Range-Read-Interface entwickeln](#eng-6abdf634) · [ENG · Typisierte Asset Handles, Revisionen und CPU-Leases entwickeln](#eng-dd651d0b) · [STU · Asset Inspector, Dependency Viewer und Thumbnail-Cache ausbauen](../../studio/tasks/AST.md#stu-7e7de28b) · [ENG · Collider Store, generative Handles und World-Revisionsverträge entwickeln](PHY.md#eng-7e494cde) · [ENG · MOV-P07a · Versioniertes, validiertes Movement Profile Asset definieren](MOV.md#eng-baf0d5d9) · [ENG · ANM-P03a · Versioniertes Skeleton-/RigDefinition-Schema und semantische IDs definieren](ANM.md#eng-baeefb6c) · [ENG · GPL-P02d · Typisierte Gameplay Definition Schemas und AST-Handles definieren](GPL.md#eng-edcdf338) · [ENG · AUD-P05a · SoundAsset- und SoundEvent-Schemas in AST integrieren](AUD.md#eng-8f890544) · [STU · STU-P04c · Cancellable Preview Request Service über AST und CORE aufbauen](../../studio/tasks/STU.md#stu-30e0c0f1) · [STU · STU-P04i · Content Manager Actions und Asset-Status an AST-Workflow anbinden](../../studio/tasks/STU.md#stu-a7ac7e28)

</details>

AssetTypes.hpp, AssetManifest.cpp, AssetRegistry.cpp, MeshCatalog. Bestehende string AssetIds als lesbare Aliase erhalten; GUID für Rename/Move, ContentHash für Datenidentität, CookKey für derivierte Outputs, Revision für Veröffentlichungen. Duplicate-Policy statt unkontrolliertem insert_or_assign, transaktionaler Mount, Indizes nach Type/Tag/Package, SizeEstimates getrennt nach source/compressed/decode peak/CPU/GPU. Kein heißer String-Lookup in Render-Loops.

Abnahme:

- [ ] Legacy-Manifest kompatibel einlesen; GUID/Alias-Migration testen <!-- a438bc1f-6c1c-551a-8bbb-37e126170da0 -->
- [ ] Doppelte ID/GUID und erlaubte Dev-Override-Policy atomar prüfen <!-- fea8c883-eeb8-5715-a38c-b26a639f6c5c -->
- [ ] Rename/Move ohne Referenzverlust und Content-Dedup getrennt validieren <!-- a182bcb1-5608-5887-a412-969d4d6f7c04 -->
- [ ] Tag/Type-/Package-Lookups bei 10k–100k Records benchmarken <!-- 2678dc86-7875-507c-8f1c-3b190f7c512c -->
- [ ] Public Registry API und Consumer-Mount-Fehler prüfen <!-- 1efb951c-3695-50c8-97d6-65e2ab2536e5 -->

Planung 05.12.2026 · Quellcode-Audit, keine neue Implementierung oder Abnahme. Vor Umsetzung Scope, tatsächliche Revisionen und gemeinsame RND-Verträge abgleichen.

MOV-Integration (05.12.2026): MOV-09: Movement Profile und Input Action Asset stabile GUID/Revision, versionierte Metadaten; User Sensitivity separat vom autoritativen Profil.

**ANM Consumer-Ergänzung · 06.12.2026:** ANM: stable Joint-/Socket IDs, rig/clip/skeleton revision, pose-to-skin mappings und source-hash provenance als Registry-Assets definieren.

**GPL-Consumer-Vertrag (06.12.2026, geplant):** GPL Definition IDs und immutable Revisionen als AST-Consumer aufnehmen; keine parallele allgemeine Asset Registry.

**AUD-Integration (06.12.2026; offen):** SoundAsset und SoundEvent mit stabiler AST GUID/Revision registrieren; keine Audio-Zweitregistry.
Kanonische Audio-Consumer: ENG · P1 | AUD-04 · AUD-P05a · SoundAsset- und SoundEvent-Schemas in AST integrieren (Task 8f890544-191a-5336-8a83-6c7bac548628). Bestehende fachliche Ownership und Status unverändert; dies ist keine zusätzliche harte Voraussetzung für frühere Teilabnahmen.

**STU-Integration · 07.12.2026:** Asset GUID/ContentRevision plus PreviewSession/RequestId; gleicher Name/ID nach Reimport darf keine alte Preview behalten.
Gemeinsame STU-Aufgabe: STU · P1 · STU-04 · STU-P04d · Preview-Session- und Asset-Revision-Lifetime vereinheitlichen (native ID `1732e40b-ec8a-5d7d-8dbf-76ab85e59713`). Bestehender Fach-Scope und Status bleiben erhalten.

**Weitere Teilschritte**

- [ ] Movement-/Action-Profile als typisierte Asset-IDs in bestehender Registry prüfen <!-- 83989712-671d-5b70-8b8e-8bb4a6c40ee1 -->
- [ ] ANM: stable Joint-/Socket IDs, rig/clip/skeleton revision, pose-to-skin mappings und source-hash provenance als Registry-Assets definieren. <!-- 83d2d83d-d76c-56ab-adfd-0256e23217cf -->
- [ ] GPL Definition IDs und immutable Revisionen als AST-Consumer aufnehmen; keine parallele allgemeine Asset Registry. <!-- 79ddd446-bd18-5ccf-8e19-f79912829725 -->
- [ ] AUD-Integration: SoundAsset und SoundEvent mit stabiler AST GUID/Revision registrieren; keine Audio-Zweitregistry. <!-- 37f3dcd4-e828-5e6d-aedd-9a2697f9a0ec -->
- [ ] Asset GUID/ContentRevision plus PreviewSession/RequestId; gleicher Name/ID nach Reimport darf keine alte Preview behalten. <!-- f2972f9b-62d1-5a59-a920-d857520d4a51 -->

`73a3d481-b3b4-5e91-9ddf-0874f9a4d841` · `Novacore` · `assets` · `AST-03` · `aaa-plan`
<!-- Nexus dd258e42-86c8-5a25-a047-1c12bdc3953b | 2026-12-05T11:33:03.994Z | 2026-12-07T09:36:04.950Z -->

<a name="eng-269226ed"></a>

## ENG · P0 | AST-03 · AST-P04 · Typisierten Dependency Resolver und Load Plans entwickeln

**Offen** · Priorität `high` · Stufe 4 · [02 · NovaCore Engine · Roadmap & Architecture](../reference/Roadmap.md)

**Voraussetzungen**  [ENG · GUID, Revision und atomare Registry-Mounts einführen](#eng-73a3d481)

<details><summary>12 direkte Folgeaufgaben</summary>

[ENG · Asset-Streamer mit I/O, Decode und Residency verbinden](RND.md#eng-94def849) · [ENG · Bestehende Cooker in versionierte Rezepte und Build Graph integrieren](#eng-d5bcdb3e) · [ENG · Material-/Shader-Asset-Cook und Surface-Type-Referenzen definieren](#eng-89dd22b8) · [ENG · Collision-/Surface-Cook-Vertrag für Render, Physics und Server](#eng-24e48618) · [ENG · Versionierte Asset-Packages und Client-/Server-Closure pilotieren](#eng-adb82a30) · [ENG · Typisierte Asset Handles, Revisionen und CPU-Leases entwickeln](#eng-dd651d0b) · [STU · Asset Inspector, Dependency Viewer und Thumbnail-Cache ausbauen](../../studio/tasks/AST.md#stu-7e7de28b) · [ENG · GPL-P02d · Typisierte Gameplay Definition Schemas und AST-Handles definieren](GPL.md#eng-edcdf338) · [ENG · WLD-P06c · World Cell Relevance und Prefetch als AST-Streaming-Consumer entwickeln](WLD.md#eng-cf7064da) · [ENG · AUD-P05a · SoundAsset- und SoundEvent-Schemas in AST integrieren](AUD.md#eng-8f890544) · [ENG · AUD-P05c · Shared Audio-Clip-Cache und revisionssichere Leases anbinden](AUD.md#eng-e78a0f0c) · [STU · STU-P04i · Content Manager Actions und Asset-Status an AST-Workflow anbinden](../../studio/tasks/STU.md#stu-a7ac7e28)

</details>

AssetRecord.dependencies ist vorhanden, aber Registry löst sie nicht vollständig auf. Hard/Soft/Optional/Build-only/Editor/Server/Client Edges, forward/reverse index, dependency closure und Build-DAG. Hard-/Build-Zyklen mit Pfad melden; zulässige Soft-Zyklen ohne rekursives Laden. Mount und LoadPlan transaktional, fehlende Pflichtziele blockieren Publish; optionale Deps fallbackfähig. Consumer-Profil für Server-only Assets.

Abnahme:

- [ ] Fehlendes Hard-Target und Zyklus mit vollständigem Pfad melden <!-- 3aa6434b-74a8-5150-a760-f0f2b5a49ba8 -->
- [ ] Soft/Optional-Fallback ohne Rekursion testen <!-- 0b959b80-32f0-5c02-a36a-26a0d6989607 -->
- [ ] Reverse-Dependency-Invalidierung gezielt prüfen <!-- 67b8418b-acea-5897-8beb-1cbe6a683b04 -->
- [ ] Client-, Server-, Studio- und Build-Closure vergleichen <!-- 0fb8a778-7162-5949-86b0-41d7fcef242f -->
- [ ] Mehrere Requests derselben Dependency coalescen <!-- 7f5e9511-3025-5569-bba8-5b175543eac3 -->

Planung 05.12.2026 · Quellcode-Audit, keine neue Implementierung oder Abnahme. Vor Umsetzung Scope, tatsächliche Revisionen und gemeinsame RND-Verträge abgleichen.

**GPL-Consumer-Vertrag (06.12.2026, geplant):** Character/Ability/Item/Effect/Mode-Referenzen in typisierte Gameplay Closure aufnehmen und invalid dependencies prüfen.

World Deep Dive 06.12.2026 · Ergänzung (WLD, offen):
WorldPackage dependencies aus Cell/Prefab/Gameplay Marker/Surface/Environment refs resolven; getrennte gameplay-/visual closure.

**AUD-Integration (06.12.2026; offen):** SoundEvent-, Bus-, Surface- und Clip-Dependencies validieren; Gameplay-/Visual-/Audio-Closure trennen.
Kanonische Audio-Consumer: ENG · P1 | AUD-04 · AUD-P05a · SoundAsset- und SoundEvent-Schemas in AST integrieren (Task 8f890544-191a-5336-8a83-6c7bac548628), ENG · P1 | AUD-04 · AUD-P05c · Shared Audio-Clip-Cache und revisionssichere Leases anbinden (Task e78a0f0c-6ffa-5d06-a954-9a939c92ab09). Bestehende fachliche Ownership und Status unverändert; dies ist keine zusätzliche harte Voraussetzung für frühere Teilabnahmen.

**STU-Integration · 07.12.2026:** Dependency Inspector zeigt echte Load/Cook Closure und Reverse Dependencies; Rename/Move über AST GUID/Redirector-Vertrag, keine Zweitregistry.
Gemeinsame STU-Aufgabe: STU · P1 · STU-05 · STU-P04i · Content Manager Actions und Asset-Status an AST-Workflow anbinden (native ID `a7ac7e28-8736-55a1-a3d5-c43471c1f5e3`). Bestehender Fach-Scope und Status bleiben erhalten.

**Weitere Teilschritte**

- [ ] Character/Ability/Item/Effect/Mode-Referenzen in typisierte Gameplay Closure aufnehmen und invalid dependencies prüfen. <!-- cf3e0259-4687-5d54-a4e5-7ecc5a7730ae -->
- [ ] WorldPackage dependencies aus Cell/Prefab/Gameplay Marker/Surface/Environment refs resolven; getrennte gameplay-/visual closure. <!-- b7b80779-15e8-5dd1-afd4-c9614a26d3f4 -->
- [ ] AUD-Integration: SoundEvent-, Bus-, Surface- und Clip-Dependencies validieren; Gameplay-/Visual-/Audio-Closure trennen. <!-- e680b909-c229-5377-b0b9-ddb616ea7b9e -->
- [ ] Dependency Inspector zeigt echte Load/Cook Closure und Reverse Dependencies; Rename/Move über AST GUID/Redirector-Vertrag, keine Zweitregistry. <!-- 1adadd21-1014-577e-a4db-bb0ab8a81bc4 -->

`269226ed-98cf-5601-9cd3-8e5d8d6a1aef` · `Novacore` · `assets` · `AST-03` · `aaa-plan`
<!-- Nexus 71b37158-461e-5c03-bf27-c25307728baf | 2026-12-05T11:33:03.994Z | 2026-12-07T09:36:04.950Z -->

<a name="eng-a2aaf172"></a>

## ENG · P1 | AST-03 · Provenance-/Lizenz-Policy und Asset-Review-Vertrag entwerfen

**Offen** · Priorität `mid` · Stufe 4 · [02 · NovaCore Engine · Roadmap & Architecture](../reference/Roadmap.md)

**Voraussetzungen**  [ENG · GUID, Revision und atomare Registry-Mounts einführen](#eng-73a3d481) · [STU · Starter-Katalog & Rechte-Inventar](../../studio/tasks/BASE.md#stu-93cf8dda)

**Direkte Folgeaufgaben**  [STU · Content Import Wizard und transaktionalen Reimport integrieren](../../studio/tasks/AST.md#stu-c12af618) · [ENG · AUD-P05a · SoundAsset- und SoundEvent-Schemas in AST integrieren](AUD.md#eng-8f890544) · [NEM · AUD-P05d · Synthetische Referenz-Cues und authored Sound Library über AST konsumieren](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/AUD.md#nem-665d458e) · [ENG · AUD-P06c · Optionalen HRTF-Spatializer mit Steam Audio evaluieren](AUD.md#eng-c84a83fb)

GltfMetadata.cpp akzeptiert aktuell ausschließlich original_project_asset. Sicherheitsstandard erhalten; explizite Owner-Policy für erlaubte Drittanbieter-/CC0-/Marketplace-/AI-Quellen mit Source/Autor/Lizenz/Redistribution/Hash/Recipe/Tool/Review. Starter-Katalog-Entscheidung IDEA-FFDDB639F231 wiederverwenden. Keine Downloads oder Lizenzfreigabe. Quarantäne → technische Validation → Visual/Owner Review → Registry. Bestehende IDs/Namen nicht blind umbenennen.

Abnahme:

- [ ] Metadaten-Schema mit Rechte-/Provenance-Feldern und Legacy-Adapter vorschlagen <!-- e3353cf2-b8e1-5a8d-999b-6d1aec74c06b -->
- [ ] Fehlende/unklare Rechte blockieren Packaging <!-- 8f939a47-fc4f-5773-ab95-8a01bda9534b -->
- [ ] Starter-Katalog-Rechte-Inventar mit existierendem Studio-Task abgleichen <!-- 2d158c11-ec33-52f5-8e01-2b4649481b6c -->
- [ ] Import von externen/AI-Assets in Quarantäne statt Production <!-- 9a9115c9-e06b-513f-8032-021d7c449131 -->
- [ ] Owner-Entscheidung und validierte Beispiele dokumentieren <!-- 44d27812-40ba-59d4-9e36-d89d79056136 -->

Planung 05.12.2026 · Quellcode-Audit, keine neue Implementierung oder Abnahme. Vor Umsetzung Scope, tatsächliche Revisionen und gemeinsame RND-Verträge abgleichen.

**AUD-Integration (06.12.2026; offen):** Soundaufnahmen, Codec-/SDK-Pins, Impulse Responses und HRTF/SOFA-Dataset-Rechte gesondert nachweisen.
Kanonische Audio-Consumer: ENG · P1 | AUD-04 · AUD-P05a · SoundAsset- und SoundEvent-Schemas in AST integrieren (Task 8f890544-191a-5336-8a83-6c7bac548628), NEM · P1 | AUD-04 · AUD-P05d · Synthetische Referenz-Cues und authored Sound Library über AST konsumieren (Task 665d458e-cc0f-5598-9dc4-c5df4701173c), ENG · P1 | AUD-06 · AUD-P06c · Optionalen HRTF-Spatializer mit Steam Audio evaluieren (Task c84a83fb-d716-550d-8c34-eb549f750926). Bestehende fachliche Ownership und Status unverändert; dies ist keine zusätzliche harte Voraussetzung für frühere Teilabnahmen.

**Weitere Teilschritte**

- [ ] AUD-Integration: Soundaufnahmen, Codec-/SDK-Pins, Impulse Responses und HRTF/SOFA-Dataset-Rechte gesondert nachweisen. <!-- f8ec2f68-9341-5086-9b96-fea324916728 -->

`a2aaf172-04d7-5368-b9b6-eafc93677221` · `Novacore` · `assets` · `AST-03` · `aaa-plan`
<!-- Nexus 509c93e5-b46e-5b6d-b942-e7119dd1a3df | 2026-12-05T11:33:03.994Z | 2026-12-06T16:09:41.713Z -->

<a name="eng-d5bcdb3e"></a>

## ENG · P0 | AST-04 · Bestehende Cooker in versionierte Rezepte und Build Graph integrieren

**Offen** · Priorität `high` · Stufe 8 · [02 · NovaCore Engine · Roadmap & Architecture](../reference/Roadmap.md)

**Voraussetzungen**  [ENG · Formatneutrale Mesh-, Scene- und Resource-Verträge schneiden](#eng-c4143a49) · [ENG · AST-P04 · Typisierten Dependency Resolver und Load Plans entwickeln](#eng-269226ed) · [ENG · CPU-Import-, Cooker- und Asset-Baseline erfassen](#eng-a0cc50c6)

<details><summary>11 direkte Folgeaufgaben</summary>

[ENG · Lokalen Derived Data Cache mit inkrementeller Invalidierung entwickeln](#eng-f0e79a9a) · [ENG · Geometry Cooker: LOD, Vertex Packing und Baking-Verträge ausbauen](#eng-06a81c27) · [ENG · Semantische Texture-Cook-Profile und Mips vorbereiten](#eng-3e6b0872) · [ENG · Skeleton-/Animation-Assets separat cooken und Kompression prüfen](#eng-5060b20d) · [STU · Content Import Wizard und transaktionalen Reimport integrieren](../../studio/tasks/AST.md#stu-c12af618) · [NEM · ANM-P04d · Bestehende Character-Cooker an AST Animation-Cook-Vertrag anbinden](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/ANM.md#nem-2a4882e0) · [ENG · GPL-P02d · Typisierte Gameplay Definition Schemas und AST-Handles definieren](GPL.md#eng-edcdf338) · [NEM · WLD-P03b · Lore-Cooker von authored Working Copies und Publish-Pfaden entkoppeln](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/WLD.md#nem-51d9a9a3) · [ENG · WLD-P06a · World-Cook-Rezepte und fachliche Dependency-/Invalidierungsregeln festlegen](WLD.md#eng-e7e7445a) · [ENG · AUD-P05a · SoundAsset- und SoundEvent-Schemas in AST integrieren](AUD.md#eng-8f890544) · [ENG · AUD-P05b · Bounded Audio Decoder und Offline-Cook-Rezepte entwickeln](AUD.md#eng-b16f5a2b)

</details>

Vorhandene cook_fbx.py, cook_mesh.py, cook_texture.py, cook_material.py, Tests und Nemisis-Scripts nicht ersetzen. Recipe Inputs, Output Schema, Toolversion, Target Profile, Build-Dependencies, Fehlerreports und atomare Outputs vereinheitlichen. Bounded CPU/RAM/Disk/ExternalProcess Scheduling; bei Bedarf Core-Job-Vertrag nutzen. Spiel-spezifische Cook-Policy bleibt Nemisis.

Abnahme:

- [ ] Ein GLB/Texture/Material-Cook über gemeinsames Recipe Interface ausführen <!-- 23bf7c2a-04ce-578e-a158-d3e5160b520d -->
- [ ] Tool-/Schema-/Settings-Versionen und tatsächliche Abhängigkeiten erfassen <!-- 830b2d64-7c19-5979-95e4-9ed91eb80a62 -->
- [ ] Build-DAG mit begrenzten parallelen Jobs und Peak-RAM-Budget <!-- f8e158a9-fcb9-5fc9-b7b6-66f66d4bffc5 -->
- [ ] Fehlerberichte pro Stage/Asset; alte Outputs bei Fehler erhalten <!-- 13927afc-e42f-5b65-8847-bee741c8240b -->
- [ ] Vorhandene test_cookers.py und FBX-Verträge erneut ausführen <!-- c136db1b-063f-5c17-a251-6202c4315503 -->

Planung 05.12.2026 · Quellcode-Audit, keine neue Implementierung oder Abnahme. Vor Umsetzung Scope, tatsächliche Revisionen und gemeinsame RND-Verträge abgleichen.

**ANM Consumer-Ergänzung · 06.12.2026:** ANM: bestehende Project FPS-/Ready-/Observer-Cookers und authored Blender-Pose-Recipes in gemeinsamen Build Graph aufnehmen; Original Source Oracles erhalten.

World Deep Dive 06.12.2026 · Ergänzung (WLD, offen):
Lore-Cooker recipe/source/working copy/generated outputs trennen; partial layer cook darf .map nicht überschreiben, staged publish.

**AUD-Integration (06.12.2026; offen):** Audio Decode/Resample/Compression und Acoustic Bake als versionierte AST Rezepte anschließen.
Kanonische Audio-Consumer: ENG · P1 | AUD-04 · AUD-P05a · SoundAsset- und SoundEvent-Schemas in AST integrieren (Task 8f890544-191a-5336-8a83-6c7bac548628), ENG · P1 | AUD-04 · AUD-P05b · Bounded Audio Decoder und Offline-Cook-Rezepte entwickeln (Task b16f5a2b-f1df-5ded-899d-c0d0e7f4aa69). Bestehende fachliche Ownership und Status unverändert; dies ist keine zusätzliche harte Voraussetzung für frühere Teilabnahmen.

**STU-Integration · 07.12.2026:** Studio/Agent Cook Actions rufen dieselben versionierten Rezepte auf; Source und Generated Outputs separat, keine versteckten Source Writes.
Gemeinsame STU-Aufgabe: STU · P1 · STU-11 · STU-P10d · Agent-freundliche CLI- und Validation-Schnittstellen aus gemeinsamen Services bereitstellen (native ID `7f6e914f-f493-5b3c-9385-1833c2ef003f`). Bestehender Fach-Scope und Status bleiben erhalten.

**Weitere Teilschritte**

- [ ] ANM: bestehende Project FPS-/Ready-/Observer-Cookers und authored Blender-Pose-Recipes in gemeinsamen Build Graph aufnehmen; Original Source Oracles erhalten. <!-- e6c80ec5-62ee-5376-8a31-b86d6de28f04 -->
- [ ] Lore-Cooker recipe/source/working copy/generated outputs trennen; partial layer cook darf .map nicht überschreiben, staged publish. <!-- 72cc0111-dff0-572f-a53c-5357530cf586 -->
- [ ] AUD-Integration: Audio Decode/Resample/Compression und Acoustic Bake als versionierte AST Rezepte anschließen. <!-- 9fb6498c-e510-563e-85a7-cd08deaa672e -->
- [ ] Studio/Agent Cook Actions rufen dieselben versionierten Rezepte auf; Source und Generated Outputs separat, keine versteckten Source Writes. <!-- ad659dc9-92ca-5132-8d40-3f5164f8262b -->

`d5bcdb3e-ca9d-5d5c-a640-e9b51abbefd1` · `Novacore` · `assets` · `AST-04` · `aaa-plan`
<!-- Nexus 3c286da7-c4c8-531b-833a-af3dc7db12d6 | 2026-12-05T11:33:03.994Z | 2026-12-07T09:36:04.950Z -->

<a name="eng-f0e79a9a"></a>

## ENG · P0 | AST-04 · Lokalen Derived Data Cache mit inkrementeller Invalidierung entwickeln

**Offen** · Priorität `high` · Stufe 9 · [02 · NovaCore Engine · Roadmap & Architecture](../reference/Roadmap.md)

**Voraussetzungen**  [ENG · Bestehende Cooker in versionierte Rezepte und Build Graph integrieren](#eng-d5bcdb3e)

**Direkte Folgeaufgaben**  [ENG · Versionierte Asset-Packages und Client-/Server-Closure pilotieren](#eng-adb82a30) · [ENG · Transaktionalen Reimport und Hot Reload mit Revision Swap entwickeln](#eng-b3510e93) · [STU · Asset Inspector, Dependency Viewer und Thumbnail-Cache ausbauen](../../studio/tasks/AST.md#stu-7e7de28b) · [ENG · WLD-P06a · World-Cook-Rezepte und fachliche Dependency-/Invalidierungsregeln festlegen](WLD.md#eng-e7e7445a) · [ENG · AUD-P05b · Bounded Audio Decoder und Offline-Cook-Rezepte entwickeln](AUD.md#eng-b16f5a2b) · [ENG · STU-P08b · Shader Authoring Compile-/Reflection-/Last-Known-Good-Vertrag pilotieren](STU.md#eng-112c2eae)

CookKey=hash(Source Content + kanonische Settings + Recipe/Cooker/Tool/Target/Schema + Dependency Cook Keys). Lokaler content-addressed Cache, Checksums, atomare Writes, parallele Writer/Lock, Quota und GC. Keine absoluten Pfade/mtime als alleinige Identität. Shared Cache erst nach stabilen lokalen Verträgen und Mehrprozess-Test. Reproduzierbarkeit je Toolchain nachweisen; nichtdeterministische Tools markieren.

Abnahme:

- [ ] Cold/Warm Cache und Cook-Dauer vergleichen <!-- 5e372463-192e-5c1c-9828-378c4ef9fc50 -->
- [ ] Unveränderter Content/Rename trifft passenden Cache-Key <!-- 37216979-e658-5688-95c7-8894e7313553 -->
- [ ] Texture-Änderung invalidiert nur betroffene Rezepte <!-- c54a4835-e3ec-5039-a136-17b0e1d548b8 -->
- [ ] Korruption, konkurrierende Writer und abgebrochene Builds testen <!-- c4b4a056-6a4a-566d-a77d-02a6fa3c846a -->
- [ ] Quota/GC ohne Löschen aktiver Outputs; clean checkout reproduzieren <!-- 5ec28d46-4272-5e5a-b966-218aec6b795c -->

Planung 05.12.2026 · Quellcode-Audit, keine neue Implementierung oder Abnahme. Vor Umsetzung Scope, tatsächliche Revisionen und gemeinsame RND-Verträge abgleichen.

World Deep Dive 06.12.2026 · Ergänzung (WLD, offen):
Material, collider, spawn, prefab, terrain/cell edits mit granularen WLD dependency invalidation keys; no-op and failed candidate recovery.

**AUD-Integration (06.12.2026; offen):** Audio-Cook-Key aus Source Hash, Encoding, Rate/Channels, Loop-Metadata und Toolrevision bilden.
Kanonische Audio-Consumer: ENG · P1 | AUD-04 · AUD-P05b · Bounded Audio Decoder und Offline-Cook-Rezepte entwickeln (Task b16f5a2b-f1df-5ded-899d-c0d0e7f4aa69). Bestehende fachliche Ownership und Status unverändert; dies ist keine zusätzliche harte Voraussetzung für frühere Teilabnahmen.

**STU-Integration · 07.12.2026:** Thumbnail-/Preview-/Cook-Derived Data nach Asset/Cooker-Revision invalidieren; Job status und actual cache hit/miss anzeigen.
Gemeinsame STU-Aufgabe: STU · P1 · STU-05 · STU-P04i · Content Manager Actions und Asset-Status an AST-Workflow anbinden (native ID `a7ac7e28-8736-55a1-a3d5-c43471c1f5e3`). Bestehender Fach-Scope und Status bleiben erhalten.

**Weitere Teilschritte**

- [ ] Material, collider, spawn, prefab, terrain/cell edits mit granularen WLD dependency invalidation keys; no-op and failed candidate recovery. <!-- 130cec5d-ae95-5d99-ba27-187f5e1f3940 -->
- [ ] AUD-Integration: Audio-Cook-Key aus Source Hash, Encoding, Rate/Channels, Loop-Metadata und Toolrevision bilden. <!-- 0569784f-f52e-5040-bd46-b7f4b43824ff -->
- [ ] Thumbnail-/Preview-/Cook-Derived Data nach Asset/Cooker-Revision invalidieren; Job status und actual cache hit/miss anzeigen. <!-- 6aff2307-268a-55d8-b5b7-9ad0ee247a8e -->

`f0e79a9a-3c8f-5db5-aa3c-b3014ed9e3ff` · `Novacore` · `assets` · `AST-04` · `aaa-plan`
<!-- Nexus ceecfe47-b0e6-556e-849a-425006d4c87b | 2026-12-05T11:33:03.994Z | 2026-12-07T09:36:04.950Z -->

<a name="eng-06a81c27"></a>

## ENG · P0 | AST-05 · Geometry Cooker: LOD, Vertex Packing und Baking-Verträge ausbauen

**Offen** · Priorität `high` · Stufe 9 · [02 · NovaCore Engine · Roadmap & Architecture](../reference/Roadmap.md)

**Voraussetzungen**  [ENG · Bestehende Cooker in versionierte Rezepte und Build Graph integrieren](#eng-d5bcdb3e) · [ENG · AST-P03 · Shared Geometry ohne Material-/Tiling-Kopien](#eng-aff4cbc1)

**Direkte Folgeaufgaben**  [ENG · Content-Produktionsgates, Clean Checkout und Stress-Matrix abnehmen](#eng-6fbcbb19) · [ENG · ANM-P03b · Pose Hierarchy von Deformation Palette und Skin Mapping trennen](ANM.md#eng-80253252) · [ENG · ANM-P08c · Animation LOD und budgetierten Actor-Scheduler definieren](ANM.md#eng-7a32ba31) · [ENG · WLD-P05c · World-Cook-Ranges und räumlich kohärente Geometry Clusters vorbereiten](WLD.md#eng-f37a5128) · [ENG · WLD-P07c · World Geometry Variant Profile und LOD-/HLOD-Übergangsverträge liefern](WLD.md#eng-65f06e3e)

cook_mesh.py optimiert derzeit nur Index Cache; cook_operator_lods.py besitzt separate attributgewichtete LODs. meshoptimizer-Integration konsolidieren; Dedup, Cache/Fetch, optional Overdraw, error-based simplification, independent LOD-Vertex/Index-Streams und shared skinned Index-LODs. Packing je Bounds/UV-/Normal-/Skin-Semantik; MikkTSpace, Bake-Verträge (Normal/AO/Curvature/Height/Lightmap UV etc.). Meshlet/Virtual Geometry erst mit bestehendem RND-07-Pilot.

Abnahme:

- [ ] Triangle/BLEND-Reihenfolge und UV-/Material-Seams schützen <!-- d5e8ed4d-5096-569a-9fa2-6eb465860858 -->
- [ ] LOD-Silhouette und geometrischen/Endeffektor-Fehler messen <!-- 2f4ba25b-9b12-5c0d-8d1a-b1899aa63827 -->
- [ ] Vertex Packing 16/32-bit indices, Tiling UVs und Skin Weights validieren <!-- 49b9f457-892b-5c3a-ac3b-df7de22249cc -->
- [ ] Bytes/Decode/Cache/Draws vor/nach Optimierung vergleichen <!-- 43c0ac74-c16d-5406-9997-846e3f5fa616 -->
- [ ] Baking-Tangent-Space und visuelle Normalmap-Parität testen <!-- 4a8966f8-9852-55ae-b8d3-5ef10e745510 -->

Planung 05.12.2026 · Quellcode-Audit, keine neue Implementierung oder Abnahme. Vor Umsetzung Scope, tatsächliche Revisionen und gemeinsame RND-Verträge abgleichen.

**ANM Consumer-Ergänzung · 06.12.2026:** ANM: Skeleton-/Palette-LOD closure und JOINTS/WEIGHTS/IBM Remap mit actual skin geometry, normals/tangents und valid sockets gegen AST geometry cook prüfen.

World Deep Dive 06.12.2026 · Ergänzung (WLD, offen):
Cooked spatial clusters, cell-local HLOD, bounds/error/LOD variants; compare current original-index-range path, no second GPU selector.

**Weitere Teilschritte**

- [ ] ANM: Skeleton-/Palette-LOD closure und JOINTS/WEIGHTS/IBM Remap mit actual skin geometry, normals/tangents und valid sockets gegen AST geometry cook prüfen. <!-- 0ee519f0-c5d0-5e59-95ae-d395754ab4ea -->
- [ ] Cooked spatial clusters, cell-local HLOD, bounds/error/LOD variants; compare current original-index-range path, no second GPU selector. <!-- 1843b6b5-9fd5-5a26-a90e-95dd4b30cd8d -->

`06a81c27-d98f-5604-91a5-e6ae61d33736` · `Novacore` · `assets` · `AST-05` · `aaa-plan`
<!-- Nexus a89099f9-4bb5-5ac8-80f3-902559c50588 | 2026-12-05T11:33:03.994Z | 2026-12-06T13:18:24.828Z -->

<a name="eng-3e6b0872"></a>

## ENG · P0 | AST-05 · Semantische Texture-Cook-Profile und Mips vorbereiten

**Offen** · Priorität `high` · Stufe 9 · [02 · NovaCore Engine · Roadmap & Architecture](../reference/Roadmap.md)

**Voraussetzungen**  [ENG · Bestehende Cooker in versionierte Rezepte und Build Graph integrieren](#eng-d5bcdb3e)

**Direkte Folgeaufgaben**  [ENG · Runtime-Chunks und komprimierte Texturen pilotieren](RND.md#eng-9c01f91b) · [ENG · Material-/Shader-Asset-Cook und Surface-Type-Referenzen definieren](#eng-89dd22b8)

cook_texture.py: KTX 4.4.2 + UASTC und Mips, bisher color/data. Profile BaseColor sRGB, Normal linear/renormalize, Roughness/Metal/AO channel pack, Opacity alpha coverage, Height/Lightmap precision, HDRI/Prefilter. Desktop native BC und portable Basis-Profil mit Capability/Fallback. GPU-ready Runtime-Integration bleibt vorhandener RND-02-Pilot (AST-P05); keine zweite Textur-Runtime. Atlases/Trim Sheets/Arrays und Texture Density als Authoring-Profile.

Abnahme:

- [ ] sRGB/linear, normal-mip und alpha-coverage Referenzfixtures prüfen <!-- 5073deb7-90e9-5535-9d08-8374b2b66969 -->
- [ ] GPU-ready BC- und Basis-KTX2 Cook vergleichen <!-- 735ad16e-2d23-5b0e-abb8-f35eafb93af6 -->
- [ ] KTX Level-Index und semantische Metadaten reproduzierbar exportieren <!-- a46152f2-3910-54c2-9ddf-55eccdaf427e -->
- [ ] Qualitäts-/Größenvergleich; HDR/Opacity/Normal-Fehler messen <!-- ad115cbd-5217-5914-81bf-271e1786ef3c -->
- [ ] Upload-/Transcode-Messung mit bestehendem RND-02-Pilot koordinieren <!-- 20f8a746-11a0-5469-86c2-a38a1f20020b -->

Planung 05.12.2026 · Quellcode-Audit, keine neue Implementierung oder Abnahme. Vor Umsetzung Scope, tatsächliche Revisionen und gemeinsame RND-Verträge abgleichen.

`3e6b0872-7c45-5255-9f78-d365d1a40a77` · `Novacore` · `assets` · `AST-05` · `aaa-plan`
<!-- Nexus db0e4651-fca2-59ec-bdda-f8258fb38731 | 2026-12-05T11:33:03.994Z | 2026-12-05T11:33:03.994Z -->

<a name="eng-89dd22b8"></a>

## ENG · P1 | AST-05 · Material-/Shader-Asset-Cook und Surface-Type-Referenzen definieren

**Offen** · Priorität `mid` · Stufe 10 · [02 · NovaCore Engine · Roadmap & Architecture](../reference/Roadmap.md)

**Voraussetzungen**  [ENG · Formatneutrale Mesh-, Scene- und Resource-Verträge schneiden](#eng-c4143a49) · [ENG · AST-P04 · Typisierten Dependency Resolver und Load Plans entwickeln](#eng-269226ed) · [ENG · Semantische Texture-Cook-Profile und Mips vorbereiten](#eng-3e6b0872) · [ENG · Lineares HDR und gemeinsame PBR-Materialverträge schaffen](RND.md#eng-751ff853)

**Direkte Folgeaufgaben**  [ENG · Content-Produktionsgates, Clean Checkout und Stress-Matrix abnehmen](#eng-6fbcbb19) · [ENG · Physics Material Registry und Surface Response aus AST anbinden](PHY.md#eng-df81c9b9) · [ENG · WLD-P08c · Typed Environment-, Light- und Surface-Regionen als World-Verträge entwickeln](WLD.md#eng-f81f8311) · [ENG · AUD-P07a · Gemeinsamen Surface-Audio-Contact-Vertrag definieren](AUD.md#eng-28b309d9) · [STU · STU-P08a · Persistenten parameterbasierten Material-Instance-Editor integrieren](../../studio/tasks/STU.md#stu-ecd7e21b) · [ENG · STU-P08b · Shader Authoring Compile-/Reflection-/Last-Known-Good-Vertrag pilotieren](STU.md#eng-112c2eae)

cook_material.py erzeugt MaterialX 1.39.5 Vulkan GLSL/SPIR-V Archiv, kein integriertes Renderer-Layout. Canonical Material Definition/Instance/Texture Set und Material Graph Feature Analysis, SPIR-V Reflection/Layout Hash, Dependency Keys. RND-04 besitzt PBR, HDR, Shader-Templates/Layouts und GPU Material Table. SurfaceType referenziert Render Material, Physics Material, Footstep/Impact/Decal; keine Physics-Werte aus Shader. MaterialX nur unterstützte Nodes/Baking oder abgegrenzter Compile-Pilot.

Abnahme:

- [ ] Ein Material-Asset an gemeinsames RND-04-Layout binden <!-- be3c8a9d-003c-508e-8fdf-77e6ec32ed59 -->
- [ ] Feature/Variant-/Layout-Hash und Shader-Source-Deps prüfen <!-- 202e1810-fa60-516d-8118-0888c2bb07a8 -->
- [ ] Unsupported Graph/Cycle/Type-Fehler melden und alte Revision erhalten <!-- 2179ebfb-1491-549b-b443-cd20cd5726c2 -->
- [ ] Surface-ID und Physics-/Audio-Refs bei Material-Override stabil <!-- 49ac8e4d-f5b1-59f5-8867-e687b33963c9 -->
- [ ] Material Lab und Texture/Material Instance ohne Geometry-Duplikat <!-- ae28bd0f-e54f-5424-af63-ac69f3347c3f -->

Planung 05.12.2026 · Quellcode-Audit, keine neue Implementierung oder Abnahme. Vor Umsetzung Scope, tatsächliche Revisionen und gemeinsame RND-Verträge abgleichen.

Physics Deep Dive 05.12.2026 · Ergänzung:
PHY-07 · SurfaceType behält Render/Physics/CharacterResponse/Traversal/Audio/FX-Refs als gemeinsame Identität. Physics-Material-Paarregeln gehören in PHY, keine coefficient-Werte aus Shadern ableiten.

World Deep Dive 06.12.2026 · Ergänzung (WLD, offen):
World material instance overrides und SurfaceType linkage, texture tiling ohne unnötige geometry copy; Environment metadata separate.

**AUD-Integration (06.12.2026; offen):** SurfaceTypeId auf SoundEvent-/AcousticMaterial-Referenzen abbildbar machen; Visual Roughness nicht als akustische Eigenschaft interpretieren.
Kanonische Audio-Consumer: ENG · P1 | AUD-07 · AUD-P07a · Gemeinsamen Surface-Audio-Contact-Vertrag definieren (Task 28b309d9-ad80-5056-a5d8-3542293fdbc3). Bestehende fachliche Ownership und Status unverändert; dies ist keine zusätzliche harte Voraussetzung für frühere Teilabnahmen.

**STU-Integration · 07.12.2026:** Material-/Shader-Cook als gemeinsame Compile-/Reflection- und Last-Known-Good Pipeline; STU zeigt nur fachlich gültige Parameter/Errors.
Gemeinsame STU-Aufgabe: ENG · P2 · STU-09 · STU-P08b · Shader Authoring Compile-/Reflection-/Last-Known-Good-Vertrag pilotieren (native ID `112c2eae-a6d7-5cf1-8c43-837c19dbcbc8`). Bestehender Fach-Scope und Status bleiben erhalten.

**Weitere Teilschritte**

- [ ] SurfaceType-Referenzen mit PHY Material/Filter-Contract validieren <!-- 1243fcc1-7b95-5a95-b1ce-0c9eb5823dfc -->
- [ ] World material instance overrides und SurfaceType linkage, texture tiling ohne unnötige geometry copy; Environment metadata separate. <!-- 6a3a3c48-e19d-5f79-a3b9-9e582699ebbd -->
- [ ] AUD-Integration: SurfaceTypeId auf SoundEvent-/AcousticMaterial-Referenzen abbildbar machen; Visual Roughness nicht als akustische Eigenschaft interpretieren. <!-- d7ae5c4d-7760-58b3-8fe1-69d49eeb1ce3 -->
- [ ] Material-/Shader-Cook als gemeinsame Compile-/Reflection- und Last-Known-Good Pipeline; STU zeigt nur fachlich gültige Parameter/Errors. <!-- c3f7588c-2f05-5de4-85db-7f0ff41a68f8 -->

`89dd22b8-0682-5b02-bce8-9d678908d8d1` · `Novacore` · `assets` · `AST-05` · `aaa-plan`
<!-- Nexus 369bc6a0-b5e2-52f0-a571-2ea21f1cbf4b | 2026-12-05T11:33:03.994Z | 2026-12-07T09:36:04.950Z -->

<a name="eng-5060b20d"></a>

## ENG · P1 | AST-05 · Skeleton-/Animation-Assets separat cooken und Kompression prüfen

**Offen** · Priorität `mid` · Stufe 9 · [02 · NovaCore Engine · Roadmap & Architecture](../reference/Roadmap.md)

**Voraussetzungen**  [ENG · Formatneutrale Mesh-, Scene- und Resource-Verträge schneiden](#eng-c4143a49) · [ENG · Bestehende Cooker in versionierte Rezepte und Build Graph integrieren](#eng-d5bcdb3e)

**Direkte Folgeaufgaben**  [ENG · Content-Produktionsgates, Clean Checkout und Stress-Matrix abnehmen](#eng-6fbcbb19) · [ENG · Historischen Hitbox-Asset-/Physics-Pose-Vertrag vorbereiten](PHY.md#eng-87e1a6ed) · [NEM · NET-P09 · Gameplay-Hitbox-Rig/Gameplay-Pose als Match-Consumer integrieren](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/NET.md#nem-62c563a0) · [ENG · ANM-P04a · Animation Asset-, Pose- und Backend-Baseline erfassen](ANM.md#eng-7bd2cb4b) · [ENG · ANM-P01c · Cubic-Spline-Treue und segmentbezogene Clip Validation herstellen](ANM.md#eng-34915099) · [ENG · ANM-P03a · Versioniertes Skeleton-/RigDefinition-Schema und semantische IDs definieren](ANM.md#eng-baeefb6c) · [NEM · ANM-P04d · Bestehende Character-Cooker an AST Animation-Cook-Vertrag anbinden](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/ANM.md#nem-2a4882e0) · [ENG · ANM-P10c · Offline Retargeting Map und Reference-Pose-Transfer entwickeln](ANM.md#eng-b52d4ecf)

GltfAnimationBridge.cpp:96–132 warnt bei CubicSpline und approximiert linear; Ozz optional vorhanden. Skeleton-Fingerprint (stable joints, hierarchy, bind pose, axes/revision), Skin Binding und Clip/Rig/Socket/Retarget/Hitbox-Refs separat. CubicSpline korrekt evaluieren oder kontrolliert backen; Keyframe Reduction, quaternion/track compression, root motion/events und Endeffektor-Fehler. Generische Checks aus Nemisis Readiness/Candidate-Cooks, konkrete FP-/Operator-Policy im Game.

Abnahme:

- [ ] CubicSpline-Referenz und LINEAR/STEP vergleichen <!-- 8ccad13c-2385-5ffc-a3ef-78eb9331df4f -->
- [ ] Skeleton-Mismatch, joint range und normalisierte Weights prüfen <!-- bce42273-ef49-5743-8e34-97a3d51f471f -->
- [ ] Kompressionsfehler an Hand/Fingern/Sockets über Clip messen <!-- 511ce077-6003-540a-a196-31bfbb935c11 -->
- [ ] Native/Ozz-Pose und RootMotion/Event-Timing vergleichen <!-- de02a7dd-0eb0-52ae-93bf-71fddbd4c5c2 -->
- [ ] Gemeinsame immutable Clips/Skeletons, getrennte Posen der Instanzen <!-- d92aac19-5420-501d-bb8d-f4cd8df57ed0 -->

Planung 05.12.2026 · Quellcode-Audit, keine neue Implementierung oder Abnahme. Vor Umsetzung Scope, tatsächliche Revisionen und gemeinsame RND-Verträge abgleichen.

Physics Deep Dive 05.12.2026 · Ergänzung:
PHY-09 · Hitbox-Asset-/Physics-Pose-Vertrag nutzt stable bone/skeleton revision IDs. Cosmetic Animation und Render LOD ändern nicht ungeprüft die autoritative Query-Repräsentation.

NET-Integration (06.12.2026): NET-10: Gameplay-Skeleton/Hitbox-Rig benötigt eindeutigen Skeleton-Fingerprint und reduzierte Pose. Asset Cooking bleibt AST.

**ANM Consumer-Ergänzung · 06.12.2026:** ANM: kanonischer Offline Skeleton-/Clip-Cook bleibt hier; native Cubic reference/resample, optional Ozz packed format/retained STEP/precision tracks, rig and palette fingerprints und real-asset global/socket/vertex error gates ergänzen.

**Weitere Teilschritte**

- [ ] Skeleton-/Hitbox-Revisionskompatibilität mit Physics Pose dokumentieren <!-- 4affd35a-5ad1-5e37-928c-150a3e0070eb -->
- [ ] NET: Headless benötigte Skeleton-/Clip-Abhängigkeiten explizit deklarieren <!-- 1f81c432-f06e-56f0-9646-44ed3e761b5e -->
- [ ] ANM: kanonischer Offline Skeleton-/Clip-Cook bleibt hier; native Cubic reference/resample, optional Ozz packed format/retained STEP/precision tracks, rig and palette fingerprints und real-asset global/socket/vertex error gates ergänzen. <!-- 667f0987-ba41-5892-a7da-ec0180b584ac -->

`5060b20d-d411-5b9d-8d38-3928d44488d6` · `Novacore` · `assets` · `AST-05` · `aaa-plan`
<!-- Nexus 91ce1cc8-d2ab-554d-bc0f-92214dfc6c3d | 2026-12-05T11:33:03.994Z | 2026-12-06T07:47:03.744Z -->

<a name="eng-24e48618"></a>

## ENG · P1 | AST-05 · Collision-/Surface-Cook-Vertrag für Render, Physics und Server

**Offen** · Priorität `mid` · Stufe 8 · [02 · NovaCore Engine · Roadmap & Architecture](../reference/Roadmap.md)

**Voraussetzungen**  [ENG · Formatneutrale Mesh-, Scene- und Resource-Verträge schneiden](#eng-c4143a49) · [ENG · AST-P04 · Typisierten Dependency Resolver und Load Plans entwickeln](#eng-269226ed)

<details><summary>13 direkte Folgeaufgaben</summary>

[ENG · Prefab-, World-Cell- und HLOD-Cook-Pilot vorbereiten](#eng-ff12cd85) · [ENG · Content-Produktionsgates, Clean Checkout und Stress-Matrix abnehmen](#eng-6fbcbb19) · [ENG · Collider Store, generative Handles und World-Revisionsverträge entwickeln](PHY.md#eng-7e494cde) · [ENG · PHY-P03 · Kanonische statische Query-Geometrie für Movement und virtuelle Trefferprüfungen](PHY.md#eng-52135e30) · [ENG · Up/Forward/Down-Step-Solver und Mesh-Internal-Edges prüfen](PHY.md#eng-f096be1b) · [ENG · Convex-, Compound-, Static-Mesh- und Heightfield-Shapes über Jolt anbinden](PHY.md#eng-a57e9fcc) · [ENG · Physics Material Registry und Surface Response aus AST anbinden](PHY.md#eng-df81c9b9) · [ENG · Historischen Hitbox-Asset-/Physics-Pose-Vertrag vorbereiten](PHY.md#eng-87e1a6ed) · [ENG · PHY-P10a · Cooked Collision Shapes laden und World/Server anbinden](PHY.md#eng-f1fec137) · [ENG · WLD-P09a · Gameplay-/Visual-World-Package und getrennte Revisionsverträge spezifizieren](WLD.md#eng-776a2f5e) · [ENG · WLD-P08a · Terrain Tile Source, Material Layers und Seam-Verträge definieren](WLD.md#eng-0794215b) · [ENG · AUD-P07a · Gemeinsamen Surface-Audio-Contact-Vertrag definieren](AUD.md#eng-28b309d9) · [ENG · AUD-P08a · Akustische Material- und Geometry-Policies im World Contract ergänzen](AUD.md#eng-0f13a5fb)

</details>

Separate Render-, Collision- und Query-/Hitbox-IDs. Existing StaticWorldMesh/WorldSurface und authored collision tests als Ausgangspunkt; Box/Capsule/Sphere/OBB/convex/compound/static triangles und manuelle Proxy-Rollen. Backend-specific BVH/Mass/Inertia erst mit Physics-Audit; Navmesh Recast/Detour später evaluieren. SurfaceType links zu Physics/Audio/FX. Visual LOD/Texture-Streaming darf autoritative Collision nicht ändern. Kein zweiter Physics-Backend-Cooker ohne Bedarf.

Abnahme:

- [ ] Proxy-IDs/Rollen und Bounds getrennt von Render-Mesh exportieren <!-- e0490e23-53c6-5604-97a9-42a6a7fda906 -->
- [ ] Static/convex/dynamic Profile und ungültige Topologie testen <!-- 8717915f-7250-54ef-a835-c1bd9b5c427c -->
- [ ] Render-LOD- und Materialwechsel lassen Collision-/Query-Hash unverändert <!-- 4988e327-4795-5114-b48c-86aef55b3516 -->
- [ ] Server-only Load ohne GPU-Texturen belegen <!-- 231e7fe8-8828-5462-b175-1d7527dfacec -->
- [ ] Physics- und authored-world-Contract-Tests mit exaktem Pin <!-- fe13ce6b-eb1d-5a17-8f96-c108009d0d38 -->

Planung 05.12.2026 · Quellcode-Audit, keine neue Implementierung oder Abnahme. Vor Umsetzung Scope, tatsächliche Revisionen und gemeinsame RND-Verträge abgleichen.

Physics Deep Dive 05.12.2026 · Ergänzung:
PHY-02/06/07/10 · AST besitzt den kanonischen Producer für Shapes, SurfaceType/Proxy-Rollen und versioniertes Cook-Format. PHY-P10a besitzt native Shape Registry/BVH/COM/Inertia/Loader, PHY-P03 statische Query-Parität. Keine zweite Cooking-Pipeline. Runtime Collision unabhängig von RND-LOD, explicit no-collision Deko bewahren.

**SRV Consumer-Ergänzung · 06.12.2026:** SRV · Collision/Surface Cook muss die serverseitige unveränderliche Gameplay-Geometrie und Spawn-/Support-Verträge bereitstellen; nicht vom Render-LOD abhängig.

World Deep Dive 06.12.2026 · Ergänzung (WLD, offen):
WorldMesh None/inherit/explicit local proxies und terrain seam geometry, stable shape IDs; actual authoring→server closure und visual independence.

**AUD-Integration (06.12.2026; offen):** Gameplay Collision, Contact Surface und Acoustic Geometry separat deklarieren; unsichtbare Grenzen nicht automatisch akustisch blockierend.
Kanonische Audio-Consumer: ENG · P1 | AUD-07 · AUD-P07a · Gemeinsamen Surface-Audio-Contact-Vertrag definieren (Task 28b309d9-ad80-5056-a5d8-3542293fdbc3), ENG · P1 | AUD-08 · AUD-P08a · Akustische Material- und Geometry-Policies im World Contract ergänzen (Task 0f13a5fb-d4ae-55cb-aba0-88de0f3634ba). Bestehende fachliche Ownership und Status unverändert; dies ist keine zusätzliche harte Voraussetzung für frühere Teilabnahmen.

**Weitere Teilschritte**

- [ ] Collision-Cook-Output mit PHY Shape/Query/Material-Verträgen abstimmen; getrennte Revisions-/Hashfelder <!-- 09dd1b63-6f86-545a-af6d-5d60a9e68041 -->
- [ ] Geometry seams/active edges, convex vs static mesh und explicit proxy transforms als Cook-Profile validieren <!-- 8f77cd1c-e566-5525-b7af-fad9b56e731c -->
- [ ] SRV · Collision/Surface Cook muss die serverseitige unveränderliche Gameplay-Geometrie und Spawn-/Support-Verträge bereitstellen; nicht vom Render-LOD abhängig. <!-- 2fce12b1-a371-5187-b9f4-e6aa6ea336c3 -->
- [ ] WorldMesh None/inherit/explicit local proxies und terrain seam geometry, stable shape IDs; actual authoring→server closure und visual independence. <!-- 298e0ac9-ce7d-56d0-9d90-1c84bed695c5 -->
- [ ] AUD-Integration: Gameplay Collision, Contact Surface und Acoustic Geometry separat deklarieren; unsichtbare Grenzen nicht automatisch akustisch blockierend. <!-- 0ec283b4-3f30-5488-82b8-501c007b9327 -->

`24e48618-1e8d-57e3-8316-fc24776b2c7f` · `Novacore` · `assets` · `AST-05` · `aaa-plan`
<!-- Nexus 5bc9b82c-f172-5e2d-8a82-a7426a3aed65 | 2026-12-05T11:33:03.994Z | 2026-12-06T16:09:41.713Z -->

<a name="eng-6abdf634"></a>

## ENG · P0 | AST-06 · Bounded VFS und asynchrones Range-Read-Interface entwickeln

**Offen** · Priorität `high` · Stufe 8 · [02 · NovaCore Engine · Roadmap & Architecture](../reference/Roadmap.md)

**Voraussetzungen**  [ENG · AST-P02a · Checked Accessors und bounded File Reads](#eng-e7594006) · [ENG · AST-P02b · Gemeinsame sichere Source- und URI-Auflösung](#eng-8a0b275c) · [ENG · GUID, Revision und atomare Registry-Mounts einführen](#eng-73a3d481) · [ENG · CORE-P03a · Allgemeines readTextFile gegen Seek-/Größen-/Short-Read-Fehler härten](CORE.md#eng-984fca49) · [ENG · CORE-P08c · Critical/Background/IO-Lanes und Thread-Affinity trennen](CORE.md#eng-b9b59ae3)

**Direkte Folgeaufgaben**  [ENG · Asset-Streamer mit I/O, Decode und Residency verbinden](RND.md#eng-94def849) · [ENG · Versionierte Asset-Packages und Client-/Server-Closure pilotieren](#eng-adb82a30) · [ENG · AUD-P05b · Bounded Audio Decoder und Offline-Cook-Rezepte entwickeln](AUD.md#eng-b16f5a2b) · [ENG · AUD-P09a · Bounded Audio Streaming und Decoder Ring Buffers integrieren](AUD.md#eng-d7425744)

FileSystem.cpp und ProjectAssetPath.hpp weiterentwickeln: logische Mounts engine/project/packages/cache/user, erlaubte Dev Overrides, sichere Pfadauflösung, ReadTicket(offset,length,priority), Cancel und bounded portable Worker. Chunk-Ranges, short reads, Generation und Backpressure. DirectStorage/io_uring/Overlapped erst bei nachgewiesenem I/O-Bottleneck. Keine Shipping-Mod-Overrides ohne Produktentscheidung.

Abnahme:

- [ ] Mount-Prioritäten und sichere Pfade für lose und Package-Dateien testen <!-- 77e3d5b3-1d81-5fbb-9f16-91691febd9f3 -->
- [ ] Geprüfte 64-bit offset/length, short reads und cancellation <!-- f468a1c6-c3fa-55a3-a06a-21cb9236b924 -->
- [ ] Async Completion ohne Hot-Path-Blockierung oder stale Publish <!-- ed31af76-911c-528a-90f6-4a66b3392be5 -->
- [ ] Read Amplification und 4 KiB–4 MiB Chunkklassen benchmarken <!-- 7a8858f2-b052-54cd-a262-172593b81cc0 -->
- [ ] Windows/Linux und headless Consumer prüfen <!-- 4342bc87-2011-505e-9c15-2901ca0063b1 -->

Planung 05.12.2026 · Quellcode-Audit, keine neue Implementierung oder Abnahme. Vor Umsetzung Scope, tatsächliche Revisionen und gemeinsame RND-Verträge abgleichen.

**CORE Consumer-Ergänzung · 06.12.2026:** VFS/Range-Read verwendet gemeinsamen bounded IO/Job-Lane-Vertrag mit Cancel/Bytebudget; AST bleibt Owner für Packages, Mounts und URI.

**AUD-Integration (06.12.2026; offen):** Audio Stream Range Read, Cancellation und Byte-Limits außerhalb des Mixers bereitstellen.
Kanonische Audio-Consumer: ENG · P1 | AUD-04 · AUD-P05b · Bounded Audio Decoder und Offline-Cook-Rezepte entwickeln (Task b16f5a2b-f1df-5ded-899d-c0d0e7f4aa69), ENG · P1 | AUD-09 · AUD-P09a · Bounded Audio Streaming und Decoder Ring Buffers integrieren (Task d7425744-92b5-53c3-b400-c8f8e9827d04). Bestehende fachliche Ownership und Status unverändert; dies ist keine zusätzliche harte Voraussetzung für frühere Teilabnahmen.

**Weitere Teilschritte**

- [ ] VFS/Range-Read verwendet gemeinsamen bounded IO/Job-Lane-Vertrag mit Cancel/Bytebudget; AST bleibt Owner für Packages, Mounts und URI. <!-- eae3a169-8c80-585a-91ad-1904d88a93a5 -->
- [ ] AUD-Integration: Audio Stream Range Read, Cancellation und Byte-Limits außerhalb des Mixers bereitstellen. <!-- 51a3328d-43d1-5790-bd6b-0aea1add6434 -->

`6abdf634-ea5c-5f50-89ce-7ebf2652c4a7` · `Novacore` · `assets` · `AST-06` · `aaa-plan`
<!-- Nexus 24041809-ce34-5cff-bcfe-1528a09b8d3a | 2026-12-05T11:33:03.994Z | 2026-12-06T16:09:41.713Z -->

<a name="eng-adb82a30"></a>

## ENG · P0 | AST-06 · Versionierte Asset-Packages und Client-/Server-Closure pilotieren

**Offen** · Priorität `high` · Stufe 11 · [02 · NovaCore Engine · Roadmap & Architecture](../reference/Roadmap.md)

**Voraussetzungen**  [ENG · Bounded VFS und asynchrones Range-Read-Interface entwickeln](#eng-6abdf634) · [ENG · AST-P04 · Typisierten Dependency Resolver und Load Plans entwickeln](#eng-269226ed) · [ENG · Lokalen Derived Data Cache mit inkrementeller Invalidierung entwickeln](#eng-f0e79a9a) · [ENG · Runtime-Chunks und komprimierte Texturen pilotieren](RND.md#eng-9c01f91b)

**Direkte Folgeaufgaben**  [ENG · Prefab-, World-Cell- und HLOD-Cook-Pilot vorbereiten](#eng-ff12cd85) · [NEM · AST-P06 · Game-Asset-Loading an gemeinsame Engine-Verträge migrieren](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/AST.md#nem-04d2ce63) · [ENG · Content-Produktionsgates, Clean Checkout und Stress-Matrix abnehmen](#eng-6fbcbb19) · [ENG · PHY-P10a · Cooked Collision Shapes laden und World/Server anbinden](PHY.md#eng-f1fec137) · [NEM · Match Compatibility Manifest und Ready-/Lifecycle-Integration](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/NET.md#nem-5f802b07) · [NEM · SRV-P05c · Expliziten Server Package Root und Gameplay-Manifest-Consumer anbinden](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/SRV.md#nem-1efc27fe) · [ENG · SRV-P06d · Immutable Map Resource Cache und Warm-Load-Lifetime integrieren](SRV.md#eng-1a12182e) · [ENG · WLD-P09a · Gameplay-/Visual-World-Package und getrennte Revisionsverträge spezifizieren](WLD.md#eng-776a2f5e) · [ENG · AUD-P05a · SoundAsset- und SoundEvent-Schemas in AST integrieren](AUD.md#eng-8f890544)

RND-02 Runtime-Chunks-Pilot wiederverwenden. Minimaler PackageReader/Writer mit Header/Version/Type/GUID, Dependency Table, Chunk Directory (64-bit offset/stored/decoded size, codec/alignment/flags/checksum), expliziter Endianness. glTF/KTX2 kompatibel lassen; .ncasset/.ncpak nur Vorschlag. Zstd/LZ4/uncompressed je Chunkklasse messen. StageRuntimeData.cmake schrittweise auf erlaubte Roots/Closure umstellen; Studio/Dev/Playtest/Shipping/Server/Benchmark getrennt. Hash/Version/atomare Aktivierung/Rollback, kein rohes Struct-Dump.

Abnahme:

- [ ] Selektive Range Reads und getrennte Mip/Geometry/Collision/Animation-Chunks testen <!-- 632cd5f3-b038-5429-b07a-4c69a877b5fd -->
- [ ] Unknown codec/version, überlappende Ranges, Hash/Decode-size-Fehler abweisen <!-- ee976a55-3187-5a3b-b1c4-c22da0254b69 -->
- [ ] Client- und Server-Package mit gleichem autoritativen Content-Hash erzeugen <!-- 76e15a6e-b6cc-522e-88b5-1809c85b825b -->
- [ ] Source-/Cache-/Preview-/unfreigegebene Daten aus Shipping ausschließen <!-- 62cc8249-47e4-55fb-863a-78138b1935e6 -->
- [ ] Codec/Chunk-Größen, package size, I/O und Peak Decode RAM vergleichen <!-- b768870a-aaeb-57ed-8b93-e2e50ead3419 -->

Planung 05.12.2026 · Quellcode-Audit, keine neue Implementierung oder Abnahme. Vor Umsetzung Scope, tatsächliche Revisionen und gemeinsame RND-Verträge abgleichen.

Physics Deep Dive 05.12.2026 · Ergänzung:
PHY-10 · Server-only package closure enthält alle autoritativen Collision Shapes, Query/Trigger/Support-Daten und gültige Surface IDs vor Match; visuelle RND-Residency darf keinen Physics State ändern.

NET-Integration (06.12.2026): NET-03: Server Package Closure liefert kanonische Collision/Gameplay/Profile-Fingerprints, nicht kosmetische Texturen.

**SRV Consumer-Ergänzung · 06.12.2026:** SRV · Server-only Closure mit Map, Collision, Spawns, Hitbox/Movement/Ability/Rules und Hash/Schema validieren; eigenständigen Linux Package Root prüfen.

**ANM Consumer-Ergänzung · 06.12.2026:** ANM: Headless Gameplay Pose/Rig/Hitbox dependencies in Server Closure aufnehmen; keine Render-Mesh-/GPU-/cosmetic asset-Abhängigkeit für Authority.

**GPL-Consumer-Vertrag (06.12.2026, geplant):** Gameplay-only Server Package enthält alle gültigen Definition Revisions, ohne kosmetische Runtime-Abhängigkeit.

World Deep Dive 06.12.2026 · Ergänzung (WLD, offen):
Gameplay-/Visual-World-Package headers, bounds, counts, source/gameplay/visual revisions und server-only closure gemeinsam validieren.

**AUD-Integration (06.12.2026; offen):** Server Closure enthält nur notwendige semantische Gameplay-Events; PCM/HRTF/Device und rein visuelle Acoustic Assets optional halten.
Kanonische Audio-Consumer: ENG · P1 | AUD-04 · AUD-P05a · SoundAsset- und SoundEvent-Schemas in AST integrieren (Task 8f890544-191a-5336-8a83-6c7bac548628). Bestehende fachliche Ownership und Status unverändert; dies ist keine zusätzliche harte Voraussetzung für frühere Teilabnahmen.

**Weitere Teilschritte**

- [ ] Server-only collision package und matching client collision revision/hash prüfen <!-- 7e394803-c7ac-5856-96fa-e4d154222d82 -->
- [ ] NET-T18: Gameplay-relevantes Compatibility Manifest und server package closure prüfen <!-- b1d52d58-639c-5ed6-974e-c3e772c8ff34 -->
- [ ] SRV · Server-only Closure mit Map, Collision, Spawns, Hitbox/Movement/Ability/Rules und Hash/Schema validieren; eigenständigen Linux Package Root prüfen. <!-- c0970e8e-7644-58b3-b6e6-519f2f9edce8 -->
- [ ] ANM: Headless Gameplay Pose/Rig/Hitbox dependencies in Server Closure aufnehmen; keine Render-Mesh-/GPU-/cosmetic asset-Abhängigkeit für Authority. <!-- 4101abc8-14c6-545b-83c1-28668703b088 -->
- [ ] Gameplay-only Server Package enthält alle gültigen Definition Revisions, ohne kosmetische Runtime-Abhängigkeit. <!-- 1a280fb9-e9cc-5aa1-b998-1c89949f2e12 -->
- [ ] Gameplay-/Visual-World-Package headers, bounds, counts, source/gameplay/visual revisions und server-only closure gemeinsam validieren. <!-- aa22b1a4-204b-5553-8859-f0d60c521786 -->
- [ ] AUD-Integration: Server Closure enthält nur notwendige semantische Gameplay-Events; PCM/HRTF/Device und rein visuelle Acoustic Assets optional halten. <!-- fc290a4c-7fb2-5335-a034-00a63a6bd8b2 -->

`adb82a30-946b-57ec-9054-5d52bd7466de` · `Novacore` · `assets` · `AST-06` · `aaa-plan`
<!-- Nexus 15cee237-f035-53ea-b072-8c479298a274 | 2026-12-05T11:33:03.994Z | 2026-12-06T16:09:41.713Z -->

<a name="eng-dd651d0b"></a>

## ENG · P0 | AST-07 · Typisierte Asset Handles, Revisionen und CPU-Leases entwickeln

**Offen** · Priorität `high` · Stufe 8 · [02 · NovaCore Engine · Roadmap & Architecture](../reference/Roadmap.md)

**Voraussetzungen**  [ENG · Formatneutrale Mesh-, Scene- und Resource-Verträge schneiden](#eng-c4143a49) · [ENG · GUID, Revision und atomare Registry-Mounts einführen](#eng-73a3d481) · [ENG · AST-P04 · Typisierten Dependency Resolver und Load Plans entwickeln](#eng-269226ed) · [ENG · CORE-P07a · Gemeinsame Handle-, Borrow-, Lease- und Retirement-Konventionen definieren](CORE.md#eng-18ba151c)

<details><summary>18 direkte Folgeaufgaben</summary>

[ENG · Asset-Streamer mit I/O, Decode und Residency verbinden](RND.md#eng-94def849) · [ENG · Transaktionalen Reimport und Hot Reload mit Revision Swap entwickeln](#eng-b3510e93) · [NEM · AST-P06 · Game-Asset-Loading an gemeinsame Engine-Verträge migrieren](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/AST.md#nem-04d2ce63) · [ENG · Fractional History Sampling und read-only Query Context integrieren](NET.md#eng-da76090b) · [ENG · SRV-P06a · Isolierte MatchInstance und immutable Simulation Snapshots definieren](SRV.md#eng-eaff4db6) · [ENG · SRV-P06d · Immutable Map Resource Cache und Warm-Load-Lifetime integrieren](SRV.md#eng-1a12182e) · [ENG · ANM-P03a · Versioniertes Skeleton-/RigDefinition-Schema und semantische IDs definieren](ANM.md#eng-baeefb6c) · [ENG · ANM-P04b · Immutable AnimationAsset und per-Actor Sampling/Pose State implementieren](ANM.md#eng-298a29e9) · [ENG · ANM-P07a · GripProfile zu versioniertem Attachment-/Constraint-Asset erweitern](ANM.md#eng-7f64a097) · [ENG · GPL-P02d · Typisierte Gameplay Definition Schemas und AST-Handles definieren](GPL.md#eng-edcdf338) · [ENG · WLD-P05b · Shared mesh-lokale BVH für exakte Editor-Queries evaluieren](WLD.md#eng-21ba53a2) · [ENG · WLD-P06d · Cell Residency und gemeinsame Asset-Leases über World-Lifecycle organisieren](WLD.md#eng-05094b47) · [ENG · AUD-P05a · SoundAsset- und SoundEvent-Schemas in AST integrieren](AUD.md#eng-8f890544) · [ENG · AUD-P05c · Shared Audio-Clip-Cache und revisionssichere Leases anbinden](AUD.md#eng-e78a0f0c) · [ENG · AUD-P09a · Bounded Audio Streaming und Decoder Ring Buffers integrieren](AUD.md#eng-d7425744) · [STU · STU-P04c · Cancellable Preview Request Service über AST und CORE aufbauen](../../studio/tasks/STU.md#stu-30e0c0f1) · [STU · STU-P04d · Preview-Session- und Asset-Revision-Lifetime vereinheitlichen](../../studio/tasks/STU.md#stu-1732e40b) · [STU · STU-P04h · WorldMeshResources auf revisionsbasierte Dirty- und Dependency-Deltas umstellen](../../studio/tasks/STU.md#stu-bb7db904)

</details>

MeshHandle/immutable sharedMeshData als Basis; stabile GUID getrennt von Runtime Handle (index+generation) und Resource Handle. Strong/Weak/Scoped/Frame/Pinned/Streaming-Leases nur bei konkretem Besitzer. Immutable CPU revision, per-chunk state, stale results via generation und cancellation. CPU-only Assets direkt nach Validation bereit; GPU resource ownership/completion/retirement verbleibt bei RND-01/02. Kein zweiter generischer GPU-Manager.

Abnahme:

- [ ] Generation/Reuse und stale Handle-Verhalten prüfen <!-- d983b058-a7f2-5113-bda2-02a547c9d47a -->
- [ ] Strong/weak/scoped/pinned refs sowie Map-Unload testen <!-- 95a8f3cc-5c58-5604-9af4-5afccf181c1b -->
- [ ] CPU-only/headless publication ohne Vulkan <!-- 62b5d953-2231-58c9-8c89-017bf3f317e1 -->
- [ ] Cancel und Fehler erhalten alte Revision/fallback <!-- cf0ac806-1684-57ee-8521-687e0ebea0ac -->
- [ ] Resource Lease an GPU Completion Ticket anbinden <!-- be1af4ef-9bb3-581a-9aa0-6f3eb5561b61 -->

Planung 05.12.2026 · Quellcode-Audit, keine neue Implementierung oder Abnahme. Vor Umsetzung Scope, tatsächliche Revisionen und gemeinsame RND-Verträge abgleichen.

NET-Integration (06.12.2026): NET-09: Historical Query History hält gültige Shape-Leases und Revisionsreferenzen bis zum Ablauf.

**SRV Consumer-Ergänzung · 06.12.2026:** SRV · Immutable Map Asset Leases bis zur letzten Match-/History-Referenz halten; keine mutable Match-History in shared Resource.

**ANM Consumer-Ergänzung · 06.12.2026:** ANM: immutable shared skeleton/clip/rig leases plus per-actor mutable sampling contexts, stable lifetime über Hot Reload; keine raw-pointer invalidation.

**GPL-Consumer-Vertrag (06.12.2026, geplant):** GPL Definition-/Item-Handles nutzen AST-Leases und Generationen; Lifetime über Match und Reimport prüfen.

**CORE Consumer-Ergänzung · 06.12.2026:** AST konkrete Asset Handles/Leases auf gemeinsamen CORE Handle/Weak/Borrow/Retire-Konventionen aufbauen; Revisionsbesitz bleibt AST.

World Deep Dive 06.12.2026 · Ergänzung (WLD, offen):
WorldResource and Cell dependency leases, retirement across overlapping Cells, revision-safe mesh-local BVH and active gameplay pinned.

**AUD-Integration (06.12.2026; offen):** Audio Voice-/DSP-Tail-Leases bis tatsächlichem Playback-Ende validieren.
Kanonische Audio-Consumer: ENG · P1 | AUD-04 · AUD-P05a · SoundAsset- und SoundEvent-Schemas in AST integrieren (Task 8f890544-191a-5336-8a83-6c7bac548628), ENG · P1 | AUD-04 · AUD-P05c · Shared Audio-Clip-Cache und revisionssichere Leases anbinden (Task e78a0f0c-6ffa-5d06-a954-9a939c92ab09), ENG · P1 | AUD-09 · AUD-P09a · Bounded Audio Streaming und Decoder Ring Buffers integrieren (Task d7425744-92b5-53c3-b400-c8f8e9827d04). Bestehende fachliche Ownership und Status unverändert; dies ist keine zusätzliche harte Voraussetzung für frühere Teilabnahmen.

**STU-Integration · 07.12.2026:** Preview- und Document-Leases schützen alte AssetRevision bis Background Job und tatsächliche GPU Completion beendet sind.
Gemeinsame STU-Aufgabe: STU · P1 · STU-04 · STU-P04d · Preview-Session- und Asset-Revision-Lifetime vereinheitlichen (native ID `1732e40b-ec8a-5d7d-8dbf-76ab85e59713`). Bestehender Fach-Scope und Status bleiben erhalten.

**Weitere Teilschritte**

- [ ] NET: History-Retention darf alte Shape-Ressource nicht vor gültigem Query freigeben <!-- d5633379-85d2-50c8-82d8-825d25e9d162 -->
- [ ] SRV · Immutable Map Asset Leases bis zur letzten Match-/History-Referenz halten; keine mutable Match-History in shared Resource. <!-- 7ee1b2e1-46a3-50c0-864b-139c4b782899 -->
- [ ] ANM: immutable shared skeleton/clip/rig leases plus per-actor mutable sampling contexts, stable lifetime über Hot Reload; keine raw-pointer invalidation. <!-- 76eb89e8-a63a-5a55-a4b7-c3f48b9b4929 -->
- [ ] GPL Definition-/Item-Handles nutzen AST-Leases und Generationen; Lifetime über Match und Reimport prüfen. <!-- 4e79cb22-33e2-5f1b-8972-8a8bfdd50035 -->
- [ ] AST konkrete Asset Handles/Leases auf gemeinsamen CORE Handle/Weak/Borrow/Retire-Konventionen aufbauen; Revisionsbesitz bleibt AST. <!-- f55ee5d4-24bf-537a-8560-27ea2aecc8f1 -->
- [ ] WorldResource and Cell dependency leases, retirement across overlapping Cells, revision-safe mesh-local BVH and active gameplay pinned. <!-- cdc325af-32cf-5247-8d7a-a6d8fe45ec92 -->
- [ ] AUD-Integration: Audio Voice-/DSP-Tail-Leases bis tatsächlichem Playback-Ende validieren. <!-- cd32778a-d291-589a-884e-ef7f70987415 -->
- [ ] Preview- und Document-Leases schützen alte AssetRevision bis Background Job und tatsächliche GPU Completion beendet sind. <!-- 8dbf92e7-2889-5f4a-aed9-195688ecb8ba -->

`dd651d0b-2dfc-5e00-adf2-ab755ab492f8` · `Novacore` · `assets` · `AST-07` · `aaa-plan`
<!-- Nexus c043452c-3409-5f03-b44f-9e95c7213a79 | 2026-12-05T11:33:03.994Z | 2026-12-07T09:36:04.950Z -->

<a name="eng-b3510e93"></a>

## ENG · P1 | AST-07 · Transaktionalen Reimport und Hot Reload mit Revision Swap entwickeln

**Offen** · Priorität `mid` · Stufe 12 · [02 · NovaCore Engine · Roadmap & Architecture](../reference/Roadmap.md)

**Voraussetzungen**  [ENG · Lokalen Derived Data Cache mit inkrementeller Invalidierung entwickeln](#eng-f0e79a9a) · [ENG · Typisierte Asset Handles, Revisionen und CPU-Leases entwickeln](#eng-dd651d0b) · [ENG · Asset-Streamer mit I/O, Decode und Residency verbinden](RND.md#eng-94def849)

**Direkte Folgeaufgaben**  [STU · Content Import Wizard und transaktionalen Reimport integrieren](../../studio/tasks/AST.md#stu-c12af618) · [ENG · Content-Produktionsgates, Clean Checkout und Stress-Matrix abnehmen](#eng-6fbcbb19) · [ENG · MOV-P07a · Versioniertes, validiertes Movement Profile Asset definieren](MOV.md#eng-baf0d5d9) · [ENG · ANM-P04b · Immutable AnimationAsset und per-Actor Sampling/Pose State implementieren](ANM.md#eng-298a29e9) · [ENG · GPL-P02b · Semantisch transaktionalen Gameplay-Reload an AST/Core anbinden](GPL.md#eng-916b29a5) · [ENG · AUD-P05c · Shared Audio-Clip-Cache und revisionssichere Leases anbinden](AUD.md#eng-e78a0f0c) · [STU · STU-P04c · Cancellable Preview Request Service über AST und CORE aufbauen](../../studio/tasks/STU.md#stu-30e0c0f1) · [ENG · STU-P08b · Shader Authoring Compile-/Reflection-/Last-Known-Good-Vertrag pilotieren](STU.md#eng-112c2eae)

FileChangeTracker mtime/size/existence als Trigger; Debounce, Reverse Dependencies, Background Reimport/Cook, Candidate Validation, atomare Veröffentlichung, alte Revision bis letztem Consumer-/GPU-Ticket halten. Materialparameter, Texturen/Meshes und layout-kompatible Shader; Clip nur bei Skeleton-Kompatibilität. Collision/Gameplay/Network-Daten nur in sicheren autoritativen Kontexten, kein Match-Hot-Reload. Fehler/Cancel dürfen gültigen Stand nicht zerstören.

Abnahme:

- [ ] Ungültige Textur/Shader/Source behält alte Revision <!-- 8c90f854-471f-5a0d-bea0-fc3e7435d31a -->
- [ ] Schnelle Folgeänderungen und Cancel verhindern stale Publish <!-- 9dd65365-d8d7-5fa6-94d7-dc158b76e850 -->
- [ ] GPU/CPU reader lifetime während Reimport/Map-Wechsel prüfen <!-- fb37df01-ab15-5c76-8bc2-47cf448a3625 -->
- [ ] Kompatibilitäts-Policy je Asset-Typ dokumentieren <!-- 864632c9-bac4-5b42-8014-96b3c133f0b5 -->
- [ ] Studio/Game live update und Rollback mit realen Daten testen <!-- 4e198395-e371-5584-a2d8-d8da2b5371d0 -->

Planung 05.12.2026 · Quellcode-Audit, keine neue Implementierung oder Abnahme. Vor Umsetzung Scope, tatsächliche Revisionen und gemeinsame RND-Verträge abgleichen.

Physics Deep Dive 05.12.2026 · Ergänzung:
PHY-10 · Kritische Collision-Revision nur an sicheren World-/Simulation-Boundaries tauschen; laufendes Match nicht durch ungeprüften Reimport verändern.

MOV-Integration (05.12.2026): MOV-09/10: Hot Reload nutzt vorhandene AST-Revisions-Transaktion. Ungültiges Movement-/Input-Profile lässt last-known-good erhalten; Online-Match bleibt frozen.

**ANM Consumer-Ergänzung · 06.12.2026:** ANM: transaktionale neue Skeleton/Rig/Clip-Revision, kompatibles remapping oder definierter reset; old lease bis pose/job completion behalten.

**GPL-Consumer-Vertrag (06.12.2026, geplant):** Semantischen Gameplay Candidate vollständig validieren und an Tick Boundary veröffentlichen; letzter gültiger Stand und Match-Pin bleiben.

**CORE Consumer-Ergänzung · 06.12.2026:** Config Candidate vs ActiveRevision und Core safe publication/Job scopes konsumieren; AST transaktionaler Reimport, CPU-Leases und DDC bleiben Owner.

World Deep Dive 06.12.2026 · Ergänzung (WLD, offen):
World hot reload as candidate revision; stale Cell/Prefab/mesh-BVH result ablehnen, old valid World erhalten.

**AUD-Integration (06.12.2026; offen):** Sound Reimport/Revision Swap ohne dangling Voice/Decoder References prüfen.
Kanonische Audio-Consumer: ENG · P1 | AUD-04 · AUD-P05c · Shared Audio-Clip-Cache und revisionssichere Leases anbinden (Task e78a0f0c-6ffa-5d06-a954-9a939c92ab09). Bestehende fachliche Ownership und Status unverändert; dies ist keine zusätzliche harte Voraussetzung für frühere Teilabnahmen.

**STU-Integration · 07.12.2026:** Cancellable Reimport/Preview A→B→A und same GUID/new revision; Kandidat erst nach CPU/GPU-Validation publizieren.
Gemeinsame STU-Aufgabe: STU · P1 · STU-04 · STU-P04c · Cancellable Preview Request Service über AST und CORE aufbauen (native ID `30e0c0f1-0381-50f6-bfef-92f52a981f71`). Bestehender Fach-Scope und Status bleiben erhalten.

**Weitere Teilschritte**

- [ ] Profile validation, atomic swap und read-only Match-Policy gemeinsam testen <!-- 937a554c-844b-537e-abf2-616060680aee -->
- [ ] ANM: transaktionale neue Skeleton/Rig/Clip-Revision, kompatibles remapping oder definierter reset; old lease bis pose/job completion behalten. <!-- fc544c5c-48fa-5085-8df8-da92d206f00d -->
- [ ] Semantischen Gameplay Candidate vollständig validieren und an Tick Boundary veröffentlichen; letzter gültiger Stand und Match-Pin bleiben. <!-- 44a53caa-7a39-52ff-8f1e-fa4e443bab26 -->
- [ ] Config Candidate vs ActiveRevision und Core safe publication/Job scopes konsumieren; AST transaktionaler Reimport, CPU-Leases und DDC bleiben Owner. <!-- a887ac97-be99-5115-b82b-d960d839481e -->
- [ ] World hot reload as candidate revision; stale Cell/Prefab/mesh-BVH result ablehnen, old valid World erhalten. <!-- 15e17606-9b97-55c8-84d1-1554ff7ad7d3 -->
- [ ] AUD-Integration: Sound Reimport/Revision Swap ohne dangling Voice/Decoder References prüfen. <!-- 56c749c0-1784-5272-a227-02b555ecdb19 -->
- [ ] Cancellable Reimport/Preview A→B→A und same GUID/new revision; Kandidat erst nach CPU/GPU-Validation publizieren. <!-- 69d058b0-560c-54c5-9dd8-291c0e6ff1c8 -->

`b3510e93-9c95-5e01-9f89-4dc05b2eae54` · `Novacore` · `assets` · `AST-07` · `aaa-plan`
<!-- Nexus 28e21756-5cb9-5403-9f67-66c15212aea6 | 2026-12-05T11:33:03.994Z | 2026-12-07T09:36:04.950Z -->

<a name="eng-ff12cd85"></a>

## ENG · P1 | AST-09 · Prefab-, World-Cell- und HLOD-Cook-Pilot vorbereiten

**Offen** · Priorität `mid` · Stufe 12 · [02 · NovaCore Engine · Roadmap & Architecture](../reference/Roadmap.md)

**Voraussetzungen**  [ENG · AST-P03 · Shared Geometry ohne Material-/Tiling-Kopien](#eng-aff4cbc1) · [ENG · Versionierte Asset-Packages und Client-/Server-Closure pilotieren](#eng-adb82a30) · [ENG · Collision-/Surface-Cook-Vertrag für Render, Physics und Server](#eng-24e48618) · [ENG · Persistente Render Scene und GPU Instance Storage einführen](RND.md#eng-c4827120)

**Direkte Folgeaufgaben**  [ENG · Content-Produktionsgates, Clean Checkout und Stress-Matrix abnehmen](#eng-6fbcbb19) · [ENG · GPL-P07g · Gameplay Entity Factory und Prefab-Component-Vertrag vorbereiten](GPL.md#eng-942bb6b5) · [ENG · WLD-P04d · Persistente Prefab-Definitionen, lokale IDs und zulässige Overrides entwickeln](WLD.md#eng-447f04cf) · [ENG · WLD-P06a · World-Cook-Rezepte und fachliche Dependency-/Invalidierungsregeln festlegen](WLD.md#eng-e7e7445a) · [ENG · WLD-P06b · World-Cell-Schema, eindeutige Owner- und Overlap-Referenzen entwickeln](WLD.md#eng-5a77b6a5) · [ENG · WLD-P07c · World Geometry Variant Profile und LOD-/HLOD-Übergangsverträge liefern](WLD.md#eng-65f06e3e)

WorldDocument/AuthoredMeshes, shared Geometry und Material Instancing nutzen. Prefab mit stable subobject IDs, Transform/Material Overrides, Colliders/Light/Interaction Refs. Mittelgroße FPS-Sektoren, Dependency Closure, vollständige match-critical Base; Cells mit Static Instances, optional HLOD, Probes, textures, vegetation seeds und audio. Offline HLOD-Cluster/Simplification/Atlas kompatibel mit RND-03/07, GPU-Auswahl nicht doppelt implementieren.

Abnahme:

- [ ] Ein industrielles Raum-/Prop-Prefab mit lokalen Overrides testen <!-- 657076c5-626d-526e-8f06-75631294e9f3 -->
- [ ] Cell-Dependency-Closure und Server-only Collision sichern <!-- c8ac2c60-ef32-589f-a16f-fa68fc60e417 -->
- [ ] Low Base und high LODs getrennt packen <!-- a610f7f6-a01c-51a4-aead-cacc7055818f -->
- [ ] HLOD-Proxys auf Bounds, Silhouette und Ressourcenersparnis prüfen <!-- 478cee15-1d97-5631-821e-722f93549d29 -->
- [ ] Save/Open und Play Map mit identischen IDs am Consumer <!-- 7e1ae4c6-4e23-58f5-ae22-ef75742d58b3 -->

Planung 05.12.2026 · Quellcode-Audit, keine neue Implementierung oder Abnahme. Vor Umsetzung Scope, tatsächliche Revisionen und gemeinsame RND-Verträge abgleichen.

Physics Deep Dive 05.12.2026 · Ergänzung:
PHY-10 · Prefab/World Cell enthält explizite collision roles, stable shape refs und support/trigger definitions. Gameplay-kritische Collision bleibt vor Match resident.

**GPL-Consumer-Vertrag (06.12.2026, geplant):** Gameplay-Archetype/Interaction-Referenzen im bestehenden Prefab-Cook-Vertrag zulassen; World/AST bleibt Owner.

World Deep Dive 06.12.2026 · Ergänzung (WLD, offen):
WLD Source/Prefab/Cell semantics und 16/32/64m Nysa pilot nutzen; AST bleibt Producer von Rezept/DDC/HLOD/closure; keine zweite Cooker-Runtime.

**Weitere Teilschritte**

- [ ] Gameplay-Archetype/Interaction-Referenzen im bestehenden Prefab-Cook-Vertrag zulassen; World/AST bleibt Owner. <!-- d2f11616-9a3d-5cc1-854b-0a46010945cc -->
- [ ] WLD Source/Prefab/Cell semantics und 16/32/64m Nysa pilot nutzen; AST bleibt Producer von Rezept/DDC/HLOD/closure; keine zweite Cooker-Runtime. <!-- f39465c8-a96f-5160-a0b9-99c1cb0b533e -->

`ff12cd85-fe5a-5516-b627-01557b7b7ec7` · `Novacore` · `assets` · `AST-09` · `aaa-plan`
<!-- Nexus 917ac6f3-3f76-5b25-aaaa-945e1df13618 | 2026-12-05T11:33:03.994Z | 2026-12-06T13:18:24.828Z -->

<a name="eng-6fbcbb19"></a>

## ENG · P0 | AST-10 · Content-Produktionsgates, Clean Checkout und Stress-Matrix abnehmen

**Offen** · Priorität `high` · Stufe 16 · [02 · NovaCore Engine · Roadmap & Architecture](../reference/Roadmap.md)

**Voraussetzungen**  [ENG · Versionierte Asset-Packages und Client-/Server-Closure pilotieren](#eng-adb82a30) · [ENG · Transaktionalen Reimport und Hot Reload mit Revision Swap entwickeln](#eng-b3510e93) · [NEM · AST-P06 · Game-Asset-Loading an gemeinsame Engine-Verträge migrieren](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/AST.md#nem-04d2ce63) · [STU · Content Import Wizard und transaktionalen Reimport integrieren](../../studio/tasks/AST.md#stu-c12af618) · [STU · Asset Inspector, Dependency Viewer und Thumbnail-Cache ausbauen](../../studio/tasks/AST.md#stu-7e7de28b) · [ENG · Prefab-, World-Cell- und HLOD-Cook-Pilot vorbereiten](#eng-ff12cd85) · [ENG · Geometry Cooker: LOD, Vertex Packing und Baking-Verträge ausbauen](#eng-06a81c27) · [ENG · Skeleton-/Animation-Assets separat cooken und Kompression prüfen](#eng-5060b20d) · [ENG · Collision-/Surface-Cook-Vertrag für Render, Physics und Server](#eng-24e48618) · [ENG · Material-/Shader-Asset-Cook und Surface-Type-Referenzen definieren](#eng-89dd22b8) · [ENG · Mip- und Geometry-Residency unter VRAM-Druck steuern](RND.md#eng-c963a833)

**Direkte Folgeaufgaben**  [ENG · Physics Production Acceptance und Server-/Movement-/SDK-Gates abnehmen](PHY.md#eng-4082939a) · [ENG · SRV-P05g · Server Runtime-, Scheduler- und unabhängige SDK-/Package-Gates abnehmen](SRV.md#eng-e6e28aaf) · [ENG · ANM-P01f · Animation-/Rigging-Contract und SDK-/GPU-Acceptance abnehmen](ANM.md#eng-d251e29a) · [ENG · WLD-P01b · World-Contract-, Cook-, Spatial- und Resource-Acceptance durchführen](WLD.md#eng-af3ecbf5)

Reproduzierbare Cook-/Package-/Load-Pipeline für echte Nemisis-/Studio-Szene. Gemeinsame RND-00/08-Messmatrix statt doppelter Hardwareziele: Cold/Warm cache, 10k–100k Records, shared instances, dense map, high-poly/2K–4K, Fast Traversal/180° Rotation, cancellation, memory pressure, malformed chunks, parallel DDC, reload, deployment. Ziel P99 Asset Main Thread ≤0,25 ms, 0 sync File Reads im Match-Hot-Path und 0 fehlende T0 assets; Vorschläge, keine Messwerte. Client/Server-kompatible Content-Hashes; Windows/Linux, headless/Software-Vulkan/physische GPU/Owner getrennt.

Abnahme:

- [ ] Clean checkout, gepinnte Cooker und inkrementelle Repro-Cooks belegen <!-- 6f581b58-13ba-56d0-962e-92eb95ad558d -->
- [ ] Cold/Warm Read/Decode/Upload/Publish P95/P99 und Peak RAM/VRAM erfassen <!-- 3d8cf7cb-b356-5d0b-b768-bee4e72698b0 -->
- [ ] Fuzz/Corrupt/Cancel/Memory-Pressure ohne Ressourcenleak oder fehlende T0 Assets <!-- afdab8e2-09c3-5989-864c-7082a75fa247 -->
- [ ] Client/Server Package und Map Roundtrip am exakt gepaarten Pin <!-- 084ff88b-da6d-5066-addc-63a4c277bd88 -->
- [ ] RND-08 Frame-Time/Competitive-Fairness und QA-Bericht verlinken; Freigabe offen bis Nachweis <!-- 04045d09-eff7-59a1-b586-77577db3cf15 -->

Planung 05.12.2026 · Quellcode-Audit, keine neue Implementierung oder Abnahme. Vor Umsetzung Scope, tatsächliche Revisionen und gemeinsame RND-Verträge abgleichen.

Physics Deep Dive 05.12.2026 · Ergänzung:
PHY-11 · Clean checkout und Package-Tests um Physics-only Server Closure/Collision Revision ergänzen; Physics-Performance und movement acceptance separat.

**SRV Consumer-Ergänzung · 06.12.2026:** SRV · Clean Release Package und Headless Consumer ohne Authoring-/Render-Assets in Content Acceptance ergänzen.

**Weitere Teilschritte**

- [ ] SRV · Clean Release Package und Headless Consumer ohne Authoring-/Render-Assets in Content Acceptance ergänzen. <!-- 861d3510-6d05-55f0-9bf1-0f33ca3a9362 -->

`6fbcbb19-b3c7-5051-941d-3b4636919097` · `Novacore` · `assets` · `AST-10` · `aaa-plan`
<!-- Nexus c6aa5f35-a49d-57fe-b7c6-50fd8c483c5e | 2026-12-05T11:33:03.994Z | 2026-12-06T06:48:59.410Z -->
