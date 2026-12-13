# NovaCore Engine · Animation und Rigging

[Gemeinsame Integration](../../README.md) · [NovaCore Engine](../README.md) · [Nemisis](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/README.md) · [NovaCore Studio](../../studio/README.md)

24 Aufgaben · [Reihenfolge](../../ORDER.md) · [Nemisis](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/ANM.md) · [NovaCore Studio](../../studio/tasks/ANM.md)

| Aufgabe | Nexus | Stufe | Direkte Voraussetzungen |
| --- | --- | ---: | ---: |
| [ANM-00 · ANM-P04a · Animation Asset-, Pose- und Backend-Baseline erfassen](#eng-7bd2cb4b) | P0 · Offen | 10 | 2 |
| [ANM-01 · ANM-P01b · Skinning Transformräume und Normal-/Tangent-Vertrag absichern](#eng-6e9c8ae3) | P0 · Offen | 8 | 2 |
| [ANM-01 · ANM-P01c · Cubic-Spline-Treue und segmentbezogene Clip Validation herstellen](#eng-34915099) | P0 · Offen | 10 | 3 |
| [ANM-01 · ANM-P01d · Native Pose-Auswertung transaktional und revisionssicher machen](#eng-dcb03efd) | P0 · Offen | 1 | 0 |
| [ANM-02 · ANM-P03a · Versioniertes Skeleton-/RigDefinition-Schema und semantische IDs definieren](#eng-baeefb6c) | P0 · Offen | 10 | 3 |
| [ANM-02 · ANM-P03b · Pose Hierarchy von Deformation Palette und Skin Mapping trennen](#eng-80253252) | P1 · Offen | 11 | 3 |
| [ANM-03 · ANM-P04b · Immutable AnimationAsset und per-Actor Sampling/Pose State implementieren](#eng-298a29e9) | P1 · Offen | 13 | 3 |
| [ANM-03 · ANM-P04c · Native/Ozz-Sampling-Fassade und Qualitätsbenchmark integrieren](#eng-339c1330) | P1 · Offen | 14 | 3 |
| [ANM-04 · ANM-P02a · Interruptible Crossfade vom aktuellen Pose-Zustand entwickeln](#eng-23d9f9cf) | P0 · Offen | 2 | 1 |
| [ANM-04 · ANM-P05a · Typisierten Animation Graph mit State Machine und Pose Cache entwickeln](#eng-7a8e7934) | P1 · Offen | 14 | 3 |
| [ANM-04 · ANM-P05b · Override/Additive Layers, Sync Groups und Joint Masks kompilieren](#eng-432dd483) | P1 · Offen | 15 | 2 |
| [ANM-05 · ANM-P05d · 1D/2D Locomotion Blend Spaces und Phase-Sync entwickeln](#eng-fc48d878) | P1 · Offen | 16 | 1 |
| [ANM-06 · ANM-P06a · Generischen Limb-/Aim-Constraint-Vertrag auf bestehender IK aufbauen](#eng-78637942) | P0 · Offen | 11 | 2 |
| [ANM-06 · ANM-P06d · Foot Contact, Pelvis Compensation und Support-relative IK entwickeln](#eng-a76ecc1a) | P1 · Offen | 17 | 5 |
| [ANM-07 · ANM-P07a · GripProfile zu versioniertem Attachment-/Constraint-Asset erweitern](#eng-7f64a097) | P1 · Offen | 12 | 3 |
| [ANM-08 · ANM-P08a · Skinned PoseRevision, Palette Mapping und GPU-Fallback-Consumer härten](#eng-40870f5e) | P1 · Offen | 14 | 6 |
| [ANM-08 · ANM-P08b · Pose Scratch, vorbereitete Indices und Dirty Subtree Evaluation benchmarken](#eng-2dd29127) | P1 · Offen | 16 | 5 |
| [ANM-08 · ANM-P08c · Animation LOD und budgetierten Actor-Scheduler definieren](#eng-7a32ba31) | P1 · Offen | 14 | 5 |
| [ANM-08 · ANM-P08d · Actor-basierte Animation Jobs an gemeinsamen Core-Scheduler anbinden](#eng-57ac8d86) | P1 · Offen | 22 | 6 |
| [ANM-09 · ANM-P09a · Reduzierten Headless Gameplay-Pose-Compiler und Sampler bereitstellen](#eng-082833bf) | P1 · Offen | 20 | 5 |
| [ANM-10 · ANM-P10c · Offline Retargeting Map und Reference-Pose-Transfer entwickeln](#eng-b52d4ecf) | P1 · Offen | 11 | 3 |
| [ANM-11 · ANM-P10f · Stride-/Orientation-/Motion-Warping und Inertialization als bounded Pilot prüfen](#eng-22362125) | P2 · Offen | 25 | 4 |
| [ANM-11 · ANM-P10g · Motion Matching und weitere Rig-Technologien als getrennte Research-Kandidaten evaluieren](#eng-18b81164) | P2 · Offen | 26 | 3 |
| [ANM-12 · ANM-P01f · Animation-/Rigging-Contract und SDK-/GPU-Acceptance abnehmen](#eng-d251e29a) | P0 · Offen | 23 | 11 |

<a name="eng-7bd2cb4b"></a>

## ENG · P0 | ANM-00 · ANM-P04a · Animation Asset-, Pose- und Backend-Baseline erfassen

**Offen** · Priorität `high` · Stufe 10 · [02 · NovaCore Engine · Roadmap & Architecture](../reference/Roadmap.md)

**Voraussetzungen**  [ENG · CPU-Import-, Cooker- und Asset-Baseline erfassen](AST.md#eng-a0cc50c6) · [ENG · Skeleton-/Animation-Assets separat cooken und Kompression prüfen](AST.md#eng-5060b20d)

**Direkte Folgeaufgaben**  [NEM · ANM-P01a · First-/Third-Person Asset- und Contact-Baseline sichern](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/ANM.md#nem-3facc224) · [ENG · ANM-P04c · Native/Ozz-Sampling-Fassade und Qualitätsbenchmark integrieren](#eng-339c1330) · [ENG · ANM-P08b · Pose Scratch, vorbereitete Indices und Dirty Subtree Evaluation benchmarken](#eng-2dd29127)

**Bestand / Quellcode:** Engine besitzt native Sampler, Prepared Hierarchy und optionalen Ozz-Adapter. CI bestätigt isolierte Contracts, nicht Game-Qualität. AST/RND-Baselines bestehen bereits.

**Technische Umsetzung:**

- [ ] Skeleton-/Clip-/Palette-Zahl und tatsächliche Bytes inklusive Helper, Inverse Binds, Context und Scratch erfassen. <!-- 2e19fb60-6be6-557c-bea0-ee37d52c8e5c -->
- [ ] Native setImmutableSkeleton als faire Referenz neben bisherigem Ozz-Test messen; identische Clip-Zeiten, Rigs und Wrap-Modi. <!-- 9e4f6453-c4b3-5eb6-9429-c6cd79c92d02 -->
- [ ] Sampling, Blend, Global Pose, IK, Palette, CPU Skin und GPU Submission getrennt instrumentieren. <!-- 25d9c66c-e8cf-53a7-a818-90911336f2e2 -->
- [ ] Wiederholte Builds mit Release, exakten Pins, Hardware, Warm-up und P50/P95/P99 dokumentieren. <!-- 56e19a77-ac8f-535f-91c2-d85769954ebc -->
- [ ] Globale Joint-/Socket-/Vertex-Fehler, allocation count und Clip Coverage in Trace exportieren. <!-- 4ccab239-a2cf-50d7-a5c3-6ee522d068a5 -->

**Abnahme:** ANM-T06/T21/T22; tatsächliche A/B-Messung, kein historischer Wert als neuer Benchmark.

**Abhängigkeiten:** ENG · P0 | AST-00 · CPU-Import-, Cooker- und Asset-Baseline erfassen; ENG · P1 | AST-05 · Skeleton-/Animation-Assets separat cooken und Kompression prüfen

**Quellen (gepinnt):**
- [engine/src/animation/AnimationRuntime.cpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/animation/AnimationRuntime.cpp)
- [engine/src/animation/AnimationClip.cpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/animation/AnimationClip.cpp)
- [engine/src/animation/Skeleton.cpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/animation/Skeleton.cpp)
- [tests/ozz_animation_tests.cpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tests/ozz_animation_tests.cpp)
- [engine/src/assets/GltfAnimationBridge.cpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/assets/GltfAnimationBridge.cpp)
- [shaders/vulkan/skin_mesh.comp](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/shaders/vulkan/skin_mesh.comp)

**Status:** geplant; keine Implementierung, neuer Test oder Hardware-/Owner-Abnahme. Audit 06.12.2026; Engine b1d639714f68d0d472e1cf8e9c56786522a390ef / Game 2abcee7e51987c221c7bb60c9b6f2874d54ce116; Consumer-Pin 4957f2de14a10a8a49c74bc18d77e3904e5375bf separat prüfen.

`7bd2cb4b-f1ac-5d7a-9c9e-11efe9b2d85d` · `Novacore` · `animation-rigging` · `ANM-00` · `aaa-plan`
<!-- Nexus ca02d901-354d-52eb-a953-fcef08cf2876 | 2026-12-06T07:47:03.744Z | 2026-12-06T07:47:03.744Z -->

<a name="eng-6e9c8ae3"></a>

## ENG · P0 | ANM-01 · ANM-P01b · Skinning Transformräume und Normal-/Tangent-Vertrag absichern

**Offen** · Priorität `high` · Stufe 8 · [02 · NovaCore Engine · Roadmap & Architecture](../reference/Roadmap.md)

**Voraussetzungen**  [ENG · AST-P01 · Node-Normalen und Transformketten korrigieren](AST.md#eng-b5676c68) · [ENG · Formatneutrale Mesh-, Scene- und Resource-Verträge schneiden](AST.md#eng-c4143a49)

**Direkte Folgeaufgaben**  [ENG · ANM-P03b · Pose Hierarchy von Deformation Palette und Skin Mapping trennen](#eng-80253252) · [ENG · ANM-P01f · Animation-/Rigging-Contract und SDK-/GPU-Acceptance abnehmen](#eng-d251e29a)

**Bestand / Quellcode:** CPU und Compute Shader verwenden lineare Matrixanteile für Normalen; nichtuniforme Scale kann falsche Oberflächenausrichtung erzeugen. AST-01 besitzt statische Node-Normalen; hier nur animierte Deformation.

**Technische Umsetzung:**

- [ ] Mesh-local, model, world, camera, row/column layout, IBM und Entity Transform explizit definieren. <!-- 791626df-3546-5cff-85c4-7cbcdbc206ff -->
- [ ] Analytische Fixtures für Mesh Node Transform, mehrere Skins, Mirror, nichtuniforme Scale und gewichtete Joint-Mischung erstellen. <!-- 004239bc-b44b-5f9c-9aa7-5bd8b5fd7f38 -->
- [ ] Unterstützte Scale-/Shear-Policy festlegen; mathematisch passende Normal-/Tangent-Transformation für CPU/GPU prüfen. <!-- 21fb22e5-1261-52f1-817b-eccaa8fee799 -->
- [ ] Singuläre Deformation, ungültige Gewichte, zero-weight und Fallback als klare Fehlerverträge behandeln. <!-- 8bad63a8-854c-50ea-a978-0bb5d82c1212 -->
- [ ] CPU/GPU-Parität zusätzlich gegen unabhängigen geometrischen Oracle prüfen; RND-Tangent-ABI koordinieren. <!-- 624a4531-a6a3-53f6-b12a-62cc2ed8c140 -->

**Abnahme:** ANM-T01–04/T22; kein gleichartiger mathematischer Fehler als Paritätserfolg.

**Abhängigkeiten:** ENG · P0 | AST-01 · AST-P01 · Node-Normalen und Transformketten korrigieren; ENG · P0 | AST-02 · Formatneutrale Mesh-, Scene- und Resource-Verträge schneiden

**Quellen (gepinnt):**
- [engine/src/assets/GltfAnimationBridge.cpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/assets/GltfAnimationBridge.cpp)
- [shaders/vulkan/skin_mesh.comp](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/shaders/vulkan/skin_mesh.comp)
- [engine/src/animation/AnimationTypes.cpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/animation/AnimationTypes.cpp)
- [engine/src/render/GpuSkinningData.hpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/render/GpuSkinningData.hpp)
- [engine/include/novacore/assets/GltfDocument.hpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/include/novacore/assets/GltfDocument.hpp)

**Status:** geplant; keine Implementierung, neuer Test oder Hardware-/Owner-Abnahme. Audit 06.12.2026; Engine b1d639714f68d0d472e1cf8e9c56786522a390ef / Game 2abcee7e51987c221c7bb60c9b6f2874d54ce116; Consumer-Pin 4957f2de14a10a8a49c74bc18d77e3904e5375bf separat prüfen.

`6e9c8ae3-40ff-599f-8f4f-ec94bd53b289` · `Novacore` · `animation-rigging` · `ANM-01` · `aaa-plan`
<!-- Nexus 58eaec76-17cd-5f2c-bbb5-ccb46572d4de | 2026-12-06T07:47:03.744Z | 2026-12-06T07:47:03.744Z -->

<a name="eng-34915099"></a>

## ENG · P0 | ANM-01 · ANM-P01c · Cubic-Spline-Treue und segmentbezogene Clip Validation herstellen

**Offen** · Priorität `high` · Stufe 10 · [02 · NovaCore Engine · Roadmap & Architecture](../reference/Roadmap.md)

**Voraussetzungen**  [ENG · AST-P02a · Checked Accessors und bounded File Reads](AST.md#eng-e7594006) · [ENG · glTF Capability-Matrix und unterstützte Datenpfade definieren](AST.md#eng-3d81b39d) · [ENG · Skeleton-/Animation-Assets separat cooken und Kompression prüfen](AST.md#eng-5060b20d)

**Direkte Folgeaufgaben**  [ENG · ANM-P04c · Native/Ozz-Sampling-Fassade und Qualitätsbenchmark integrieren](#eng-339c1330) · [ENG · ANM-P10c · Offline Retargeting Map und Reference-Pose-Transfer entwickeln](#eng-b52d4ecf) · [ENG · ANM-P01f · Animation-/Rigging-Contract und SDK-/GPU-Acceptance abnehmen](#eng-d251e29a)

**Bestand / Quellcode:** glTF speichert Cubic-Spline-Tangenten; Bridge approximiert linear mit Warnung. Keys können gültig sein, obwohl Scale zwischen Vorzeichenwechseln singulär wird.

**Technische Umsetzung:**

- [ ] Hermite-Referenz für Translation/Scale und normalisierte Quaternion-Cubic mit korrekter Zeitspanne implementieren. <!-- d390b18c-afc9-5e09-ba66-2e855102f137 -->
- [ ] Adaptive Offline-Resampling-Toleranzen anhand globaler Joints, Sockets und Vertices definieren. <!-- ae1140bd-f4f5-5eb2-911b-ae59d90f74de -->
- [ ] Step-Semantik und Quaternion-Rotation erhalten; segmentbezogene Scale-Singularität validieren. <!-- fafbcb8f-3fc1-5031-8ee2-b0d4150938a9 -->
- [ ] Kumulierte Key-/Track-/Asset-Bytes vor großen Allokationen begrenzen; invalid clip transaktional ablehnen. <!-- 7ba04a56-4aa1-51d2-9eb6-7e8c6db8c950 -->
- [ ] Analytische Curves und reale glTF-Clips gegen Referenz, native und Ozz-Cook vergleichen. <!-- 93295615-4756-5ac6-bc4f-09bb58a257cf -->

**Abnahme:** ANM-T04/T05/T21; dokumentierte Fehlergrenzen, keine stillen Cubic→Linear-Verluste.

**Abhängigkeiten:** ENG · P0 | AST-01 · AST-P02a · Checked Accessors und bounded File Reads; ENG · P0 | AST-01 · glTF Capability-Matrix und unterstützte Datenpfade definieren; ENG · P1 | AST-05 · Skeleton-/Animation-Assets separat cooken und Kompression prüfen

**Quellen (gepinnt):**
- [engine/src/animation/AnimationClip.cpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/animation/AnimationClip.cpp)
- [engine/src/assets/GltfAnimationBridge.cpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/assets/GltfAnimationBridge.cpp)
- [engine/include/novacore/assets/GltfDocument.hpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/include/novacore/assets/GltfDocument.hpp)
- [engine/src/animation/ozz/CompressedAnimation.cpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/animation/ozz/CompressedAnimation.cpp)

**Status:** geplant; keine Implementierung, neuer Test oder Hardware-/Owner-Abnahme. Audit 06.12.2026; Engine b1d639714f68d0d472e1cf8e9c56786522a390ef / Game 2abcee7e51987c221c7bb60c9b6f2874d54ce116; Consumer-Pin 4957f2de14a10a8a49c74bc18d77e3904e5375bf separat prüfen.

`34915099-b39c-5bd9-8693-cc92a3660e4b` · `Novacore` · `animation-rigging` · `ANM-01` · `aaa-plan`
<!-- Nexus 2b133ec1-159f-550f-ab71-f299f54a6e28 | 2026-12-06T07:47:03.744Z | 2026-12-06T07:47:03.744Z -->

<a name="eng-dcb03efd"></a>

## ENG · P0 | ANM-01 · ANM-P01d · Native Pose-Auswertung transaktional und revisionssicher machen

**Offen** · Priorität `high` · Stufe 1 · [02 · NovaCore Engine · Roadmap & Architecture](../reference/Roadmap.md)

**Voraussetzungen**  Keine eingetragen

**Direkte Folgeaufgaben**  [NEM · ANM-P01e · SamplePending-Lifecycle und Remote Failure Recovery korrigieren](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/ANM.md#nem-6711b053) · [ENG · ANM-P02a · Interruptible Crossfade vom aktuellen Pose-Zustand entwickeln](#eng-23d9f9cf) · [ENG · ANM-P06a · Generischen Limb-/Aim-Constraint-Vertrag auf bestehender IK aufbauen](#eng-78637942) · [ENG · ANM-P08a · Skinned PoseRevision, Palette Mapping und GPU-Fallback-Consumer härten](#eng-40870f5e) · [ENG · ANM-P01f · Animation-/Rigging-Contract und SDK-/GPU-Acceptance abnehmen](#eng-d251e29a)

**Bestand / Quellcode:** setLayer ändert State vor rebuildPose, clearLayer ignoriert rebuild-Fehler, update mutiert Zeiten vor rebuild. Native API braucht einen klaren Commit-/Abort-Vertrag; keine pauschale Behauptung eines bereits reproduzierten Bugs.

**Technische Umsetzung:**

- [ ] Prepare/Validate/Evaluate/Commit mit Candidate State und getrennten Output Buffers definieren. <!-- 81f2120b-668d-5a45-8d67-af89fef637f5 -->
- [ ] Bei ungültigem Clip, Pose, Layer oder numerischer Matrix keine teilweise neue Publication ausgeben. <!-- 97ea7021-d735-5596-83fc-febcba37bc7b -->
- [ ] Einheitliche Result/Failure-Status und Revisionsidentität für Local/Global/Pose Palette definieren. <!-- b8a24def-b526-55b6-b7eb-e9b0f470d814 -->
- [ ] Finite-/Overflow-Tests und Failure Injection für wiederholte Auswertung und Layer-Wechsel ergänzen. <!-- f22a5486-9cc9-5eb5-b0a7-1b518c547699 -->
- [ ] Kompatible play/update/crossFade-Fassade und alten validen Output bei Fehlern erhalten. <!-- c11e4225-f6f9-59a6-8b41-8469417d294c -->

**Abnahme:** ANM-T20; nach einem Fehler kann eine gültige folgende Auswertung erfolgreich committen.

**Abhängigkeiten:** Bestehende Contract-Tests erhalten.

**Quellen (gepinnt):**
- [engine/src/animation/AnimationRuntime.cpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/animation/AnimationRuntime.cpp)
- [engine/src/animation/Skeleton.cpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/animation/Skeleton.cpp)
- [engine/src/animation/AnimationClip.cpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/animation/AnimationClip.cpp)
- [engine/src/animation/AnimationTypes.cpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/animation/AnimationTypes.cpp)
- [engine/src/assets/GltfAnimationBridge.cpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/assets/GltfAnimationBridge.cpp)

**Status:** geplant; keine Implementierung, neuer Test oder Hardware-/Owner-Abnahme. Audit 06.12.2026; Engine b1d639714f68d0d472e1cf8e9c56786522a390ef / Game 2abcee7e51987c221c7bb60c9b6f2874d54ce116; Consumer-Pin 4957f2de14a10a8a49c74bc18d77e3904e5375bf separat prüfen.

`dcb03efd-25b8-5ee1-8caf-b78ddc027231` · `Novacore` · `animation-rigging` · `ANM-01` · `aaa-plan`
<!-- Nexus ef42a785-7f2d-5c5b-bb99-7b4e31887725 | 2026-12-06T07:47:03.744Z | 2026-12-06T07:47:03.744Z -->

<a name="eng-baeefb6c"></a>

## ENG · P0 | ANM-02 · ANM-P03a · Versioniertes Skeleton-/RigDefinition-Schema und semantische IDs definieren

**Offen** · Priorität `high` · Stufe 10 · [02 · NovaCore Engine · Roadmap & Architecture](../reference/Roadmap.md)

**Voraussetzungen**  [ENG · GUID, Revision und atomare Registry-Mounts einführen](AST.md#eng-73a3d481) · [ENG · Skeleton-/Animation-Assets separat cooken und Kompression prüfen](AST.md#eng-5060b20d) · [ENG · Typisierte Asset Handles, Revisionen und CPU-Leases entwickeln](AST.md#eng-dd651d0b)

<details><summary>10 direkte Folgeaufgaben</summary>

[ENG · ANM-P03b · Pose Hierarchy von Deformation Palette und Skin Mapping trennen](#eng-80253252) · [NEM · ANM-P03c · A1- und Project-Rig-spezifische Daten in Rig Profiles migrieren](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/ANM.md#nem-d7abcfcd) · [ENG · ANM-P04b · Immutable AnimationAsset und per-Actor Sampling/Pose State implementieren](#eng-298a29e9) · [ENG · ANM-P05a · Typisierten Animation Graph mit State Machine und Pose Cache entwickeln](#eng-7a8e7934) · [ENG · ANM-P05b · Override/Additive Layers, Sync Groups und Joint Masks kompilieren](#eng-432dd483) · [ENG · ANM-P06a · Generischen Limb-/Aim-Constraint-Vertrag auf bestehender IK aufbauen](#eng-78637942) · [ENG · ANM-P07a · GripProfile zu versioniertem Attachment-/Constraint-Asset erweitern](#eng-7f64a097) · [ENG · ANM-P09a · Reduzierten Headless Gameplay-Pose-Compiler und Sampler bereitstellen](#eng-082833bf) · [STU · ANM-P10a · Character Rig Designer mit semantischen Joints und Constraints erweitern](../../studio/tasks/ANM.md#stu-b0b70845) · [ENG · ANM-P10c · Offline Retargeting Map und Reference-Pose-Transfer entwickeln](#eng-b52d4ecf)

</details>

**Bestand / Quellcode:** glTF erhält Skin Slots und nötige Ancestors; Game bindet konkrete Namen und Source Node Indizes. AST GUIDs und Handles bleiben kanonisch.

**Technische Umsetzung:**

- [ ] Stable Joint/Socket IDs, Parent, Semantic, Role, Rest Transform und Limits definieren. <!-- 9d3f51e3-a5f2-59ef-b8b9-b5f4fd23e6f3 -->
- [ ] Authoring Controls, deformierende Joints, socket-only/helper Nodes und Gameplay Mapping getrennt klassifizieren. <!-- 224d3700-e1fa-5f91-a449-4bb5de4245e9 -->
- [ ] Source Node IDs/Palette-Remap und Skeleton-Fingerprint beim Cook stabilisieren; Reimport-Kompatibilität prüfen. <!-- 02ce1397-2470-5d2a-8e7f-b8594092f3f1 -->
- [ ] Explizite Limb Chain, Palm Frame, Bend Axis, Twist Profile und optionale Helper deklarieren. <!-- 0550a52e-39e6-5e99-b58a-c7b128d13dca -->
- [ ] A1 und Project als echte Fixtures ohne Name-only-Fallback validieren; bisherige gewichtete .001-Nodes erhalten. <!-- 17fd45ce-ba4b-568f-b1c6-210a0d0cedcc -->

**Abnahme:** ANM-T01/T07/T15; zwei Rigs über dasselbe Schema ohne Verlust der Hierarchie.

**Abhängigkeiten:** ENG · P0 | AST-03 · GUID, Revision und atomare Registry-Mounts einführen; ENG · P1 | AST-05 · Skeleton-/Animation-Assets separat cooken und Kompression prüfen; ENG · P0 | AST-07 · Typisierte Asset Handles, Revisionen und CPU-Leases entwickeln

**Quellen (gepinnt):**
- [engine/include/novacore/animation/Skeleton.hpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/include/novacore/animation/Skeleton.hpp)
- [engine/src/assets/GltfAnimationBridge.cpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/assets/GltfAnimationBridge.cpp)
- [game/src/player/PlayerSkeletalAnimator.cpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/player/PlayerSkeletalAnimator.cpp)
- [game/src/player/PlayerHandConstraints.cpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/player/PlayerHandConstraints.cpp)
- [game/src/player/ProjectHandConstraints.cpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/player/ProjectHandConstraints.cpp)

**Status:** geplant; keine Implementierung, neuer Test oder Hardware-/Owner-Abnahme. Audit 06.12.2026; Engine b1d639714f68d0d472e1cf8e9c56786522a390ef / Game 2abcee7e51987c221c7bb60c9b6f2874d54ce116; Consumer-Pin 4957f2de14a10a8a49c74bc18d77e3904e5375bf separat prüfen.

`baeefb6c-8e6b-5621-87b1-386c3f853f4e` · `Novacore` · `animation-rigging` · `ANM-02` · `aaa-plan`
<!-- Nexus 62936e2c-898a-55f6-bb72-baa61e390974 | 2026-12-06T07:47:03.744Z | 2026-12-06T07:47:03.744Z -->

<a name="eng-80253252"></a>

## ENG · P1 | ANM-02 · ANM-P03b · Pose Hierarchy von Deformation Palette und Skin Mapping trennen

**Offen** · Priorität `mid` · Stufe 11 · [02 · NovaCore Engine · Roadmap & Architecture](../reference/Roadmap.md)

**Voraussetzungen**  [ENG · ANM-P03a · Versioniertes Skeleton-/RigDefinition-Schema und semantische IDs definieren](#eng-baeefb6c) · [ENG · ANM-P01b · Skinning Transformräume und Normal-/Tangent-Vertrag absichern](#eng-6e9c8ae3) · [ENG · Geometry Cooker: LOD, Vertex Packing und Baking-Verträge ausbauen](AST.md#eng-06a81c27)

**Direkte Folgeaufgaben**  [NEM · ANM-P04d · Bestehende Character-Cooker an AST Animation-Cook-Vertrag anbinden](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/ANM.md#nem-2a4882e0) · [ENG · ANM-P08a · Skinned PoseRevision, Palette Mapping und GPU-Fallback-Consumer härten](#eng-40870f5e) · [ENG · ANM-P08c · Animation LOD und budgetierten Actor-Scheduler definieren](#eng-7a32ba31) · [ENG · ANM-P01f · Animation-/Rigging-Contract und SDK-/GPU-Acceptance abnehmen](#eng-d251e29a)

**Bestand / Quellcode:** Bridge hängt nichtdeformierende Pose Nodes hinter Skin Slots an und baut Palette für alle. Companion Merge bewahrt Source-Identität.

**Technische Umsetzung:**

- [ ] Original JOINTS_0 und IBM-Zuordnung für Bestandsassets erhalten. <!-- ad937030-ff03-59e9-a94d-4250e7024ac2 -->
- [ ] Kompiliertes pose→skin slot mapping und required joint closure für jedes Mesh/LOD definieren. <!-- 287ad4df-c373-5479-93b8-7a1e4f26af85 -->
- [ ] Socket-/Constraint-Ancestors auch ohne Vertex Weight erhalten; keine generelle .001-Entfernung. <!-- ff8762fa-275f-5fdd-a102-77347b4691dd -->
- [ ] Companion Mapping anhand stabiler Source IDs und gleicher Revision vorbereiten statt lineare Suche pro Instanz. <!-- 0552fe24-a5f0-5a09-ba24-7c51764fe515 -->
- [ ] Bind/Clip/Socket-/Vertex-Oracles für FPS Subsets, Observer und mehrere Skins ausführen. <!-- 645c2f6a-7404-5340-8b86-16e62205140e -->

**Abnahme:** ANM-T01/T02/T15/T22; GPU überträgt nur gültige erforderliche Skin Matrices.

**Abhängigkeiten:** ENG · P0 · ANM-02 · Versioniertes Skeleton-/RigDefinition-Schema und semantische IDs definieren; ENG · P0 · ANM-01 · Skinning Transformräume und Normal-/Tangent-Vertrag absichern; ENG · P0 | AST-05 · Geometry Cooker: LOD, Vertex Packing und Baking-Verträge ausbauen

**Quellen (gepinnt):**
- [engine/src/assets/GltfAnimationBridge.cpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/assets/GltfAnimationBridge.cpp)
- [engine/include/novacore/animation/Skeleton.hpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/include/novacore/animation/Skeleton.hpp)
- [game/src/player/PlayerSkeletalAnimator.cpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/player/PlayerSkeletalAnimator.cpp)
- [engine/src/render/GpuSkinningData.hpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/render/GpuSkinningData.hpp)

**Status:** geplant; keine Implementierung, neuer Test oder Hardware-/Owner-Abnahme. Audit 06.12.2026; Engine b1d639714f68d0d472e1cf8e9c56786522a390ef / Game 2abcee7e51987c221c7bb60c9b6f2874d54ce116; Consumer-Pin 4957f2de14a10a8a49c74bc18d77e3904e5375bf separat prüfen.

`80253252-593e-5425-9e45-68414779b824` · `Novacore` · `animation-rigging` · `ANM-02` · `aaa-plan`
<!-- Nexus c7e172bc-df6f-5891-8a03-6bc7cdd1be3b | 2026-12-06T07:47:03.744Z | 2026-12-06T07:47:03.744Z -->

<a name="eng-298a29e9"></a>

## ENG · P1 | ANM-03 · ANM-P04b · Immutable AnimationAsset und per-Actor Sampling/Pose State implementieren

**Offen** · Priorität `mid` · Stufe 13 · [02 · NovaCore Engine · Roadmap & Architecture](../reference/Roadmap.md)

**Voraussetzungen**  [ENG · ANM-P03a · Versioniertes Skeleton-/RigDefinition-Schema und semantische IDs definieren](#eng-baeefb6c) · [ENG · Typisierte Asset Handles, Revisionen und CPU-Leases entwickeln](AST.md#eng-dd651d0b) · [ENG · Transaktionalen Reimport und Hot Reload mit Revision Swap entwickeln](AST.md#eng-b3510e93)

**Direkte Folgeaufgaben**  [ENG · ANM-P04c · Native/Ozz-Sampling-Fassade und Qualitätsbenchmark integrieren](#eng-339c1330) · [ENG · ANM-P05a · Typisierten Animation Graph mit State Machine und Pose Cache entwickeln](#eng-7a8e7934) · [ENG · ANM-P08b · Pose Scratch, vorbereitete Indices und Dirty Subtree Evaluation benchmarken](#eng-2dd29127) · [ENG · ANM-P08c · Animation LOD und budgetierten Actor-Scheduler definieren](#eng-7a32ba31) · [ENG · ANM-P09a · Reduzierten Headless Gameplay-Pose-Compiler und Sampler bereitstellen](#eng-082833bf)

**Bestand / Quellcode:** initializeShared teilt Mesh, kopiert jedoch glTF Animation Data und baut eigenes Skeleton/Clips. Raw Pointer Runtime setzt stabile Lifetime voraus.

**Technische Umsetzung:**

- [ ] Skeleton, vorbereitete Hierarchie, Clip Library, inverse binds und RigDefinition als immutable revisioned Asset teilen. <!-- fa48dffc-f6e2-5b57-b991-797d0cf99ed5 -->
- [ ] Per Actor nur Playback/Graph State, Sampling Context, Pose/Scratch und Constraint State halten. <!-- e40be771-3ee5-597f-a8d5-e79faa05fa73 -->
- [ ] Prepared hierarchy und clip lookup einmal pro Revision erstellen, nicht per Actor recooken. <!-- c06c39b5-0c71-546e-b459-1ae1af3291e4 -->
- [ ] Atomic Reimport mit alter Lease, kompatibler Migration und invalidation der vorbereiteten Mappings testen. <!-- dc6fff94-2490-5914-b986-f28ba4d62edc -->
- [ ] 12-Actor Memory-/Startup-A/B und Hot Reload während Playback mit Lifetime-Sanitizer durchführen. <!-- 3971284a-a928-590a-ae12-d720476fcd7b -->

**Abnahme:** ANM-T06/T07; keine unnötigen Clipkopien, kein stale pointer, keine erdachten Memory-Gewinne.

**Abhängigkeiten:** ENG · P0 · ANM-02 · Versioniertes Skeleton-/RigDefinition-Schema und semantische IDs definieren; ENG · P0 | AST-07 · Typisierte Asset Handles, Revisionen und CPU-Leases entwickeln; ENG · P1 | AST-07 · Transaktionalen Reimport und Hot Reload mit Revision Swap entwickeln

**Quellen (gepinnt):**
- [game/src/player/PlayerSkeletalAnimator.cpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/player/PlayerSkeletalAnimator.cpp)
- [game/include/nemisis/player/PlayerSkeletalAnimator.hpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/include/nemisis/player/PlayerSkeletalAnimator.hpp)
- [engine/src/animation/AnimationRuntime.cpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/animation/AnimationRuntime.cpp)
- [engine/src/animation/Skeleton.cpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/animation/Skeleton.cpp)
- [engine/include/novacore/animation/CompressedAnimation.hpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/include/novacore/animation/CompressedAnimation.hpp)

**Status:** geplant; keine Implementierung, neuer Test oder Hardware-/Owner-Abnahme. Audit 06.12.2026; Engine b1d639714f68d0d472e1cf8e9c56786522a390ef / Game 2abcee7e51987c221c7bb60c9b6f2874d54ce116; Consumer-Pin 4957f2de14a10a8a49c74bc18d77e3904e5375bf separat prüfen.

**CORE Consumer-Ergänzung · 06.12.2026:** Immutable AnimationAsset und per-Actor contexts auf AST-Leases plus Core Borrow/Scope/Retire-Vertrag; Clip ownership bleibt ANM/AST.

**Weitere Teilschritte**

- [ ] Immutable AnimationAsset und per-Actor contexts auf AST-Leases plus Core Borrow/Scope/Retire-Vertrag; Clip ownership bleibt ANM/AST. <!-- e63a33c9-20d2-50f5-bcda-44423512fc3e -->

`298a29e9-3206-534b-978c-6bb97f17189d` · `Novacore` · `animation-rigging` · `ANM-03` · `aaa-plan`
<!-- Nexus 291d0c1e-8bb8-58b1-9cc7-1e0560f1f831 | 2026-12-06T07:47:03.744Z | 2026-12-06T11:26:50.395Z -->

<a name="eng-339c1330"></a>

## ENG · P1 | ANM-03 · ANM-P04c · Native/Ozz-Sampling-Fassade und Qualitätsbenchmark integrieren

**Offen** · Priorität `mid` · Stufe 14 · [02 · NovaCore Engine · Roadmap & Architecture](../reference/Roadmap.md)

**Voraussetzungen**  [ENG · ANM-P04b · Immutable AnimationAsset und per-Actor Sampling/Pose State implementieren](#eng-298a29e9) · [ENG · ANM-P01c · Cubic-Spline-Treue und segmentbezogene Clip Validation herstellen](#eng-34915099) · [ENG · ANM-P04a · Animation Asset-, Pose- und Backend-Baseline erfassen](#eng-7bd2cb4b)

**Direkte Folgeaufgaben**  [ENG · ANM-P01f · Animation-/Rigging-Contract und SDK-/GPU-Acceptance abnehmen](#eng-d251e29a)

**Bestand / Quellcode:** Optionaler Ozz Adapter mit Step-Retention, ≤30° Rotation-Arc-Splitting und 0,001 Key-Error-Retention. Regulärer Game-Sampler bleibt native.

**Technische Umsetzung:**

- [ ] Native Reference, Hybrid Ozz Sampler und Ozz Local-to-Model/Blend als optionale Backends vergleichen. <!-- 773a90b8-eba9-587d-9512-bcc431b3941e -->
- [ ] Ein Dependency-Pin und API; keine zweite konkurrierende Ozz-Kopie im Game/SDK. <!-- 706ac505-e406-5942-80b6-d7f1ed2be0fe -->
- [ ] Absolute Clip Time, reverse/loop/clamp/seek, Step, helper scale und Additive-Semantik testen. <!-- 25b1f1f5-fc77-51f2-9b6c-fab901d26948 -->
- [ ] Socket-/Vertex-/Kontaktfehler zusätzlich zu Matrix-Komponenten und runtimeBytes messen. <!-- 2979562d-fa6c-5ce8-94ca-36b97c47745a -->
- [ ] Feature flag und klaren Fallback erhalten; Backend-Adoption erst nach Consumer- und visueller Abnahme. <!-- 750ecb81-dbd1-5931-a217-bea0bf5f0838 -->

**Abnahme:** ANM-T21; reale Rigs, identische Zeitpunkte, Memory/CPU/Qualität dokumentiert.

**Abhängigkeiten:** ENG · P1 · ANM-03 · Immutable AnimationAsset und per-Actor Sampling/Pose State implementieren; ENG · P0 · ANM-01 · Cubic-Spline-Treue und segmentbezogene Clip Validation herstellen; ENG · P0 · ANM-00 · Animation Asset-, Pose- und Backend-Baseline erfassen

**Quellen (gepinnt):**
- [engine/src/animation/ozz/CompressedAnimation.cpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/animation/ozz/CompressedAnimation.cpp)
- [engine/src/animation/ozz/OzzPoseEvaluator.cpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/animation/ozz/OzzPoseEvaluator.cpp)
- [engine/src/animation/ozz/InverseKinematics.cpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/animation/ozz/InverseKinematics.cpp)
- [engine/include/novacore/animation/CompressedAnimation.hpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/include/novacore/animation/CompressedAnimation.hpp)
- [tests/ozz_animation_tests.cpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tests/ozz_animation_tests.cpp)
- [cmake/OzzAnimation.cmake](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/cmake/OzzAnimation.cmake)

**Status:** geplant; keine Implementierung, neuer Test oder Hardware-/Owner-Abnahme. Audit 06.12.2026; Engine b1d639714f68d0d472e1cf8e9c56786522a390ef / Game 2abcee7e51987c221c7bb60c9b6f2874d54ce116; Consumer-Pin 4957f2de14a10a8a49c74bc18d77e3904e5375bf separat prüfen.

`339c1330-be40-5e61-af05-24c76b118971` · `Novacore` · `animation-rigging` · `ANM-03` · `aaa-plan`
<!-- Nexus 4468299d-9132-5724-9cd0-adc88ed5f029 | 2026-12-06T07:47:03.744Z | 2026-12-06T07:47:03.744Z -->

<a name="eng-23d9f9cf"></a>

## ENG · P0 | ANM-04 · ANM-P02a · Interruptible Crossfade vom aktuellen Pose-Zustand entwickeln

**Offen** · Priorität `high` · Stufe 2 · [02 · NovaCore Engine · Roadmap & Architecture](../reference/Roadmap.md)

**Voraussetzungen**  [ENG · ANM-P01d · Native Pose-Auswertung transaktional und revisionssicher machen](#eng-dcb03efd)

**Direkte Folgeaufgaben**  [ENG · ANM-P05a · Typisierten Animation Graph mit State Machine und Pose Cache entwickeln](#eng-7a8e7934) · [NEM · ANM-P02b · Logische Character Animation und tatsächliche Clip-Zeit zusammenführen](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/ANM.md#nem-df47d112) · [ENG · ANM-P10f · Stride-/Orientation-/Motion-Warping und Inertialization als bounded Pilot prüfen](#eng-22362125) · [ENG · ANM-P01f · Animation-/Rigging-Contract und SDK-/GPU-Acceptance abnehmen](#eng-d251e29a)

**Bestand / Quellcode:** crossFade lehnt Überlappungen ab; Game wartet bis laufender Fade endet. Historischer Ready/Run Mask-Seam wurde durch komponierte Endpunkte adressiert.

**Technische Umsetzung:**

- [ ] Bestehende Complete-Policy erhalten und Interrupt-from-current-pose explizit ergänzen. <!-- 2f98b3fd-82e5-5f5d-83c7-ea3e01620dad -->
- [ ] Aktuell ausgewertete Base-/Layer-Pose als definierten Übergangsstart erfassen; keine ungewollte doppelte Post-Override. <!-- 565c1303-d08f-539b-be48-07b3e8e46163 -->
- [ ] Transition-Priorität, Action-Awareness und Immediate Reset bei Respawn/Teleport definieren. <!-- ff5da445-ce84-5379-a724-29b6816ce205 -->
- [ ] Root Motion und Loop-Phase über Interrupts korrekt behandeln; bounded transition storage. <!-- 18dfac5e-4fd9-5984-9747-bcfb6ac14add -->
- [ ] Analytische A→B→C, schneller Richtungswechsel, Slide/Jump/Mantle-Abbruch und historische Fade-Regression testen. <!-- 1d99464f-213a-5fbf-bda6-ff5004f9d58d -->

**Abnahme:** ANM-T08/T12/T19; keine Pose-Sprünge oder veralteten Requests in definierten Replays.

**Abhängigkeiten:** ENG · P0 · ANM-01 · Native Pose-Auswertung transaktional und revisionssicher machen

**Quellen (gepinnt):**
- [engine/src/animation/AnimationRuntime.cpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/animation/AnimationRuntime.cpp)
- [game/src/player/PlayerSkeletalAnimator.cpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/player/PlayerSkeletalAnimator.cpp)
- [game/src/player/PlayerAnimation.cpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/player/PlayerAnimation.cpp)
- [docs/recovery/PHASE5_M4_ARMED_IDLE.md](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/docs/recovery/PHASE5_M4_ARMED_IDLE.md)

**Status:** geplant; keine Implementierung, neuer Test oder Hardware-/Owner-Abnahme. Audit 06.12.2026; Engine b1d639714f68d0d472e1cf8e9c56786522a390ef / Game 2abcee7e51987c221c7bb60c9b6f2874d54ce116; Consumer-Pin 4957f2de14a10a8a49c74bc18d77e3904e5375bf separat prüfen.

`23d9f9cf-56c4-5dbb-a08f-99eb068888c6` · `Novacore` · `animation-rigging` · `ANM-04` · `aaa-plan`
<!-- Nexus f81fec53-4c50-52dd-b472-30be55e36cfa | 2026-12-06T07:47:03.744Z | 2026-12-06T07:47:03.744Z -->

<a name="eng-7a8e7934"></a>

## ENG · P1 | ANM-04 · ANM-P05a · Typisierten Animation Graph mit State Machine und Pose Cache entwickeln

**Offen** · Priorität `mid` · Stufe 14 · [02 · NovaCore Engine · Roadmap & Architecture](../reference/Roadmap.md)

**Voraussetzungen**  [ENG · ANM-P02a · Interruptible Crossfade vom aktuellen Pose-Zustand entwickeln](#eng-23d9f9cf) · [ENG · ANM-P03a · Versioniertes Skeleton-/RigDefinition-Schema und semantische IDs definieren](#eng-baeefb6c) · [ENG · ANM-P04b · Immutable AnimationAsset und per-Actor Sampling/Pose State implementieren](#eng-298a29e9)

**Direkte Folgeaufgaben**  [ENG · ANM-P05b · Override/Additive Layers, Sync Groups und Joint Masks kompilieren](#eng-432dd483) · [NEM · ANM-P05c · Explizite Animation Clip Semantics und fehlende Traversal Assets inventarisieren](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/ANM.md#nem-06fb8072) · [STU · ANM-P10d · Animation Graph, Blend Space und Retarget Preview in bestehenden Views integrieren](../../studio/tasks/ANM.md#stu-2dd18a4b)

**Bestand / Quellcode:** Native Runtime hat Base Playback, Crossfade und sequenzielle Masked Layers, aber keinen allgemeinen kompilierten Graph.

**Technische Umsetzung:**

- [ ] Versionierte Nodes ClipPlayer, Blend, StateMachine, Layer, PoseCache, Output mit typed parameters definieren. <!-- db8d8101-d12e-58a4-9b12-9d71b474f6ab -->
- [ ] Graph validieren: DAG für Evaluation, explizite State-Transition-Loops, bounded nodes/recursion/slots. <!-- bf6205a7-5015-58eb-b36f-65f08c33d3f8 -->
- [ ] Immutable Graph Definition und mutable GraphInstance unterscheiden; stable node IDs und debug reason. <!-- 721b0aab-067a-59d6-9abc-61b306289773 -->
- [ ] Alle Parameter/Layer-Änderungen sammeln, dann eine gemeinsame Auswertung committen. <!-- ad6c0785-863b-515d-b14f-d35f91409dea -->
- [ ] Alte Runtime als kompatiblen Adapter nutzen; deterministische Graph- und Invalid-Graph-Tests ergänzen. <!-- f1ed2b3f-5c4f-5d51-ada9-ff6fedb98faf -->

**Abnahme:** ANM-T08/T09/T27; kein unkontrollierter Graph-Zyklus oder wiederholter Evaluate-Aufruf.

**Abhängigkeiten:** ENG · P0 · ANM-04 · Interruptible Crossfade vom aktuellen Pose-Zustand entwickeln; ENG · P0 · ANM-02 · Versioniertes Skeleton-/RigDefinition-Schema und semantische IDs definieren; ENG · P1 · ANM-03 · Immutable AnimationAsset und per-Actor Sampling/Pose State implementieren

**Quellen (gepinnt):**
- [engine/src/animation/AnimationRuntime.cpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/animation/AnimationRuntime.cpp)
- [engine/src/animation/AnimationClip.cpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/animation/AnimationClip.cpp)
- [engine/src/animation/ozz/OzzPoseEvaluator.cpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/animation/ozz/OzzPoseEvaluator.cpp)
- [game/src/player/PlayerAnimation.cpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/player/PlayerAnimation.cpp)

**Status:** geplant; keine Implementierung, neuer Test oder Hardware-/Owner-Abnahme. Audit 06.12.2026; Engine b1d639714f68d0d472e1cf8e9c56786522a390ef / Game 2abcee7e51987c221c7bb60c9b6f2874d54ce116; Consumer-Pin 4957f2de14a10a8a49c74bc18d77e3904e5375bf separat prüfen.

`7a8e7934-4c33-5ba8-94a1-fa59c8700541` · `Novacore` · `animation-rigging` · `ANM-04` · `aaa-plan`
<!-- Nexus 25f37bd4-69ba-5a85-adcc-33be0f9e0341 | 2026-12-06T07:47:03.744Z | 2026-12-06T07:47:03.744Z -->

<a name="eng-432dd483"></a>

## ENG · P1 | ANM-04 · ANM-P05b · Override/Additive Layers, Sync Groups und Joint Masks kompilieren

**Offen** · Priorität `mid` · Stufe 15 · [02 · NovaCore Engine · Roadmap & Architecture](../reference/Roadmap.md)

**Voraussetzungen**  [ENG · ANM-P05a · Typisierten Animation Graph mit State Machine und Pose Cache entwickeln](#eng-7a8e7934) · [ENG · ANM-P03a · Versioniertes Skeleton-/RigDefinition-Schema und semantische IDs definieren](#eng-baeefb6c)

**Direkte Folgeaufgaben**  [NEM · ANM-P02b · Logische Character Animation und tatsächliche Clip-Zeit zusammenführen](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/ANM.md#nem-df47d112) · [ENG · ANM-P05d · 1D/2D Locomotion Blend Spaces und Phase-Sync entwickeln](#eng-fc48d878) · [ENG · ANM-P06d · Foot Contact, Pelvis Compensation und Support-relative IK entwickeln](#eng-a76ecc1a) · [ENG · ANM-P08b · Pose Scratch, vorbereitete Indices und Dirty Subtree Evaluation benchmarken](#eng-2dd29127) · [STU · ANM-P10b · Persistente Pose Library, Clip Timeline und Sync-/Event-Marker authoren](../../studio/tasks/ANM.md#stu-068e3554)

**Bestand / Quellcode:** setLayer validiert Clip/Mask und rebuildPose; clearLayer rebuildet erneut, update nochmals. Prozedurale Additive-Metadaten sind nicht automatisch auf importierte Rigs gemappt.

**Technische Umsetzung:**

- [ ] Override und relative Additive TRS mit expliziter Referenzpose und Reihenfolge definieren. <!-- fdbaca3c-ef2f-5f20-b265-0bdfda81e572 -->
- [ ] Joint Role-/ID-Masks in Gewichte kompilieren; Rigify control/deform branches korrekt abdecken. <!-- fe890a52-2cb1-59b0-a8ee-eaf370763ebb -->
- [ ] Nur geänderte Layer-Bindings neu validieren; Weight/Time-Parameter als günstigen Hot Path. <!-- 6e0c8af7-73c6-5d27-bd48-67c7dd86e1f4 -->
- [ ] Sync Group mit Contact Markers, normalized phase und Loop/Seek-Policy definieren. <!-- 762d42d1-dd58-5e42-92e9-e98d4d46b9b3 -->
- [ ] Per-actor reusable Pose Buffers und analytische Quaternion-/Mask-/Layer-Tests integrieren. <!-- 90d8408b-39a6-5d91-87ab-df2576924e55 -->

**Abnahme:** ANM-T09/T11/T21; ein kontrollierter Pose-Evaluate, korrekte additive Semantik und Sync.

**Abhängigkeiten:** ENG · P1 · ANM-04 · Typisierten Animation Graph mit State Machine und Pose Cache entwickeln; ENG · P0 · ANM-02 · Versioniertes Skeleton-/RigDefinition-Schema und semantische IDs definieren

**Quellen (gepinnt):**
- [engine/src/animation/AnimationRuntime.cpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/animation/AnimationRuntime.cpp)
- [engine/src/animation/ozz/OzzPoseEvaluator.cpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/animation/ozz/OzzPoseEvaluator.cpp)
- [game/src/player/PlayerAnimation.cpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/player/PlayerAnimation.cpp)
- [game/src/player/PlayerSkeletalAnimator.cpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/player/PlayerSkeletalAnimator.cpp)

**Status:** geplant; keine Implementierung, neuer Test oder Hardware-/Owner-Abnahme. Audit 06.12.2026; Engine b1d639714f68d0d472e1cf8e9c56786522a390ef / Game 2abcee7e51987c221c7bb60c9b6f2874d54ce116; Consumer-Pin 4957f2de14a10a8a49c74bc18d77e3904e5375bf separat prüfen.

`432dd483-3d30-5481-b10c-565d1c5701aa` · `Novacore` · `animation-rigging` · `ANM-04` · `aaa-plan`
<!-- Nexus 548948e9-0ac8-50a9-98ce-71974ba09bb0 | 2026-12-06T07:47:03.744Z | 2026-12-06T07:47:03.744Z -->

<a name="eng-fc48d878"></a>

## ENG · P1 | ANM-05 · ANM-P05d · 1D/2D Locomotion Blend Spaces und Phase-Sync entwickeln

**Offen** · Priorität `mid` · Stufe 16 · [02 · NovaCore Engine · Roadmap & Architecture](../reference/Roadmap.md)

**Voraussetzungen**  [ENG · ANM-P05b · Override/Additive Layers, Sync Groups und Joint Masks kompilieren](#eng-432dd483)

**Direkte Folgeaufgaben**  [NEM · ANM-P05e · Nemisis Locomotion-/Traversal-Pose-Policy an Movement States anbinden](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/ANM.md#nem-94bc8fab) · [STU · ANM-P10d · Animation Graph, Blend Space und Retarget Preview in bestehenden Views integrieren](../../studio/tasks/ANM.md#stu-2dd18a4b)

**Bestand / Quellcode:** CharacterAnimationFrame berechnet Bewegung relativ zu Facing und gaitPhase; Selector nutzt diese noch nicht allgemein für gerichtete Skeletal Clips.

**Technische Umsetzung:**

- [ ] Normalized local forward/strafe velocity und speed als Graph Parameter definieren. <!-- 66845638-e93c-5561-af3b-64f5e1482184 -->
- [ ] Validierte 1D-/2D-Sample-Topologie, Interpolation, Clamp und degenerate point cases implementieren. <!-- 4dd70dc9-8241-5f0b-b2f7-2f7b21e9d6c3 -->
- [ ] Sync Groups für FootDown/Up, cycle mapping und loop seam nutzen. <!-- 17e3b2b9-da36-5a7d-b0cc-f6816c3c6e99 -->
- [ ] Pose Weights, Root/Stride-Metadaten und Clip Coverage im Debug Trace sichtbar machen. <!-- 436834d1-1694-597f-915f-681881b87e9a -->
- [ ] Synthetische directional fixtures und reale authored Walk/Run/Crouch Clips mit Start/Stop testen. <!-- ec55fbe8-5f08-5c67-ad59-75fe07d81842 -->

**Abnahme:** ANM-T10/T11; kontinuierliche gerichtete Pose und Kontaktphase ohne falsche Fallbacks.

**Abhängigkeiten:** ENG · P1 · ANM-04 · Override/Additive Layers, Sync Groups und Joint Masks kompilieren

**Quellen (gepinnt):**
- [game/src/player/PlayerAnimation.cpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/player/PlayerAnimation.cpp)
- [engine/src/animation/AnimationRuntime.cpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/animation/AnimationRuntime.cpp)
- [engine/src/animation/AnimationClip.cpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/animation/AnimationClip.cpp)

**Status:** geplant; keine Implementierung, neuer Test oder Hardware-/Owner-Abnahme. Audit 06.12.2026; Engine b1d639714f68d0d472e1cf8e9c56786522a390ef / Game 2abcee7e51987c221c7bb60c9b6f2874d54ce116; Consumer-Pin 4957f2de14a10a8a49c74bc18d77e3904e5375bf separat prüfen.

`fc48d878-72c7-5bdd-9aa9-424b895cb01b` · `Novacore` · `animation-rigging` · `ANM-05` · `aaa-plan`
<!-- Nexus 3d16fdf9-bb1b-5900-a958-f7125a70e2c8 | 2026-12-06T07:47:03.744Z | 2026-12-06T07:47:03.744Z -->

<a name="eng-78637942"></a>

## ENG · P0 | ANM-06 · ANM-P06a · Generischen Limb-/Aim-Constraint-Vertrag auf bestehender IK aufbauen

**Offen** · Priorität `high` · Stufe 11 · [02 · NovaCore Engine · Roadmap & Architecture](../reference/Roadmap.md)

**Voraussetzungen**  [ENG · ANM-P03a · Versioniertes Skeleton-/RigDefinition-Schema und semantische IDs definieren](#eng-baeefb6c) · [ENG · ANM-P01d · Native Pose-Auswertung transaktional und revisionssicher machen](#eng-dcb03efd)

**Direkte Folgeaufgaben**  [NEM · ANM-P06b · Project-/A1-Hand-Constraints auf gemeinsamen Rig-Vertrag migrieren](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/ANM.md#nem-749096b0) · [ENG · ANM-P06d · Foot Contact, Pelvis Compensation und Support-relative IK entwickeln](#eng-a76ecc1a) · [ENG · ANM-P07a · GripProfile zu versioniertem Attachment-/Constraint-Asset erweitern](#eng-7f64a097) · [ENG · ANM-P08b · Pose Scratch, vorbereitete Indices und Dirty Subtree Evaluation benchmarken](#eng-2dd29127) · [STU · ANM-P10a · Character Rig Designer mit semantischen Joints und Constraints erweitern](../../studio/tasks/ANM.md#stu-b0b70845)

**Bestand / Quellcode:** A1 direkte uniform-positive Kette, Project fünf gewichtete Segmente und nichtuniforme affine Korrekturen. Ozz liefert TwoBone/Aim-Korrekturen, keine vollständige Rig Runtime.

**Technische Umsetzung:**

- [ ] Validated LimbDefinition mit root/mid/end, Helper Chain, Pole, Target Space und joint limits definieren. <!-- 3a1743d1-0f4d-5bdd-b27b-ef1afedd7c96 -->
- [ ] Generische affine Inversen, orientation extraction und finite/invertible Checks zentralisieren. <!-- 4eacc41b-6a50-59c3-9788-12114f35cae9 -->
- [ ] Vorhandenen Ozz Solver über Engine API verwenden; keine neue unabhängige IK-Mathematik auf Vorrat. <!-- 9f9a0ba6-db68-58d9-aa7e-56e493753697 -->
- [ ] Reachability, soft limits, twist distribution, invalid/unreachable/best finite status und rollback unterscheiden. <!-- 6cb57963-4478-5ad6-8ac3-e6049172ce9c -->
- [ ] Analytische direkte, multi-segment-, singular/pole- und nichtuniform-scale Fixtures prüfen. <!-- 2d16faab-1f1a-5b92-9041-224972ff46ca -->

**Abnahme:** ANM-T14/T15/T16; bestehende 1-mm/0,5°-Project-Toleranzen als aktuelles Profil, keine universelle Garantie.

**Abhängigkeiten:** ENG · P0 · ANM-02 · Versioniertes Skeleton-/RigDefinition-Schema und semantische IDs definieren; ENG · P0 · ANM-01 · Native Pose-Auswertung transaktional und revisionssicher machen

**Quellen (gepinnt):**
- [engine/src/animation/ozz/InverseKinematics.cpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/animation/ozz/InverseKinematics.cpp)
- [game/src/player/PlayerHandConstraints.cpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/player/PlayerHandConstraints.cpp)
- [game/src/player/ProjectHandConstraints.cpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/player/ProjectHandConstraints.cpp)
- [engine/src/animation/Skeleton.cpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/animation/Skeleton.cpp)
- [engine/src/animation/AnimationTypes.cpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/animation/AnimationTypes.cpp)

**Status:** geplant; keine Implementierung, neuer Test oder Hardware-/Owner-Abnahme. Audit 06.12.2026; Engine b1d639714f68d0d472e1cf8e9c56786522a390ef / Game 2abcee7e51987c221c7bb60c9b6f2874d54ce116; Consumer-Pin 4957f2de14a10a8a49c74bc18d77e3904e5375bf separat prüfen.

`78637942-2efd-5d8d-b74a-8962511db04b` · `Novacore` · `animation-rigging` · `ANM-06` · `aaa-plan`
<!-- Nexus 36a33808-10d7-53b5-b427-320f5fc80b89 | 2026-12-06T07:47:03.744Z | 2026-12-06T07:47:03.744Z -->

<a name="eng-a76ecc1a"></a>

## ENG · P1 | ANM-06 · ANM-P06d · Foot Contact, Pelvis Compensation und Support-relative IK entwickeln

**Offen** · Priorität `mid` · Stufe 17 · [02 · NovaCore Engine · Roadmap & Architecture](../reference/Roadmap.md)

**Voraussetzungen**  [ENG · ANM-P06a · Generischen Limb-/Aim-Constraint-Vertrag auf bestehender IK aufbauen](#eng-78637942) · [ENG · ANM-P05b · Override/Additive Layers, Sync Groups und Joint Masks kompilieren](#eng-432dd483) · [ENG · Gemeinsame Ray-/Shape-/Overlap-Query-API mit Filter und Fehlerstatus schneiden](PHY.md#eng-d7a18692) · [ENG · Ground State, Slope-Transitions und Shape-Cast Ground Snap vereinheitlichen](PHY.md#eng-ec1ebfae) · [ENG · Moving-/Rotating-Support mit Start-/Target-Pose und lokalen Anchors](PHY.md#eng-e4f9a8ba)

**Direkte Folgeaufgaben**  [ENG · ANM-P10f · Stride-/Orientation-/Motion-Warping und Inertialization als bounded Pilot prüfen](#eng-22362125) · [NEM · AUD-P07b · Footstep- und Landing-Cues mit Surface und bestätigter Intensität verbinden](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/AUD.md#nem-cff70c1c)

**Bestand / Quellcode:** Noch kein allgemeiner Foot-IK-Vertrag nachgewiesen. PHY besitzt gemeinsame Queries, moving support und bestätigtes Grounding.

**Technische Umsetzung:**

- [ ] FootDown/Up Marker und Support Anchor mit stabiler Body-/World-Revision definieren. <!-- 56f5d9f6-2bd0-5d93-b38d-82103d0f7cae -->
- [ ] Ray-/Shape-Query aus PHY zur begrenzten visuellen Fußposition und Floor Normal nutzen. <!-- ec882dc3-a799-5c68-9484-ce1846d6212d -->
- [ ] Pelvis Compensation, Knie-Pole und Joint Limits ohne Änderung der autoritativen Capsule anwenden. <!-- fd74cd44-dc7e-5e2e-8581-20eaf55dfdce -->
- [ ] Contact locking/release und Platform-relative anchors bei Bewegung, Airborne und teleport validieren. <!-- 808ad42d-aa5e-58e4-9681-b7fe29e425dc -->
- [ ] Flat/ramp/stairs/moving-platform fixtures mit drift/penetration und query count messen. <!-- 606c5ec1-05a7-5bbb-9960-32014c15d540 -->

**Abnahme:** ANM-T11/T14; gültige lokale Foot Contacts ohne Änderung der Gameplay Authority.

**Abhängigkeiten:** ENG · P0 · ANM-06 · Generischen Limb-/Aim-Constraint-Vertrag auf bestehender IK aufbauen; ENG · P1 · ANM-04 · Override/Additive Layers, Sync Groups und Joint Masks kompilieren; ENG · P0 | PHY-03 · Gemeinsame Ray-/Shape-/Overlap-Query-API mit Filter und Fehlerstatus schneiden; ENG · P0 | PHY-05 · Ground State, Slope-Transitions und Shape-Cast Ground Snap vereinheitlichen; ENG · P0 | PHY-05 · Moving-/Rotating-Support mit Start-/Target-Pose und lokalen Anchors

**Quellen (gepinnt):**
- [engine/src/animation/Skeleton.cpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/animation/Skeleton.cpp)
- [engine/src/animation/ozz/InverseKinematics.cpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/animation/ozz/InverseKinematics.cpp)
- [game/src/player/PlayerAnimation.cpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/player/PlayerAnimation.cpp)

**Status:** geplant; keine Implementierung, neuer Test oder Hardware-/Owner-Abnahme. Audit 06.12.2026; Engine b1d639714f68d0d472e1cf8e9c56786522a390ef / Game 2abcee7e51987c221c7bb60c9b6f2874d54ce116; Consumer-Pin 4957f2de14a10a8a49c74bc18d77e3904e5375bf separat prüfen.

**AUD-Integration (06.12.2026; offen):** Support-relative Foot Contact und bestätigte Surface Identity an Audio Consumer publizieren.
Kanonische Audio-Consumer: NEM · P1 | AUD-07 · AUD-P07b · Footstep- und Landing-Cues mit Surface und bestätigter Intensität verbinden (Task cff70c1c-8783-5489-8bad-687ab9e65717). Bestehende fachliche Ownership und Status unverändert; dies ist keine zusätzliche harte Voraussetzung für frühere Teilabnahmen.

**Weitere Teilschritte**

- [ ] AUD-Integration: Support-relative Foot Contact und bestätigte Surface Identity an Audio Consumer publizieren. <!-- 78aec180-aaa1-5909-8060-51b6f19f5d30 -->

`a76ecc1a-edab-562a-a0ee-616c26083b90` · `Novacore` · `animation-rigging` · `ANM-06` · `aaa-plan`
<!-- Nexus a57ded5f-a4ab-5900-8cee-4f4846304ec7 | 2026-12-06T07:47:03.744Z | 2026-12-06T16:09:41.713Z -->

<a name="eng-7f64a097"></a>

## ENG · P1 | ANM-07 · ANM-P07a · GripProfile zu versioniertem Attachment-/Constraint-Asset erweitern

**Offen** · Priorität `mid` · Stufe 12 · [02 · NovaCore Engine · Roadmap & Architecture](../reference/Roadmap.md)

**Voraussetzungen**  [ENG · ANM-P03a · Versioniertes Skeleton-/RigDefinition-Schema und semantische IDs definieren](#eng-baeefb6c) · [ENG · ANM-P06a · Generischen Limb-/Aim-Constraint-Vertrag auf bestehender IK aufbauen](#eng-78637942) · [ENG · Typisierte Asset Handles, Revisionen und CPU-Leases entwickeln](AST.md#eng-dd651d0b)

**Direkte Folgeaufgaben**  [NEM · ANM-P07b · Nemisis Equipment-Presentation auf gemeinsame Grip-/Socket-Verträge umstellen](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/ANM.md#nem-001124b9) · [STU · ANM-P10a · Character Rig Designer mit semantischen Joints und Constraints erweitern](../../studio/tasks/ANM.md#stu-b0b70845) · [ENG · GPL-P07b · Attachment Compatibility und revisionsbasierte Effective Definition kompilieren](GPL.md#eng-194c07da) · [STU · GPL-P10c · Inventory- und Equipment-Kompatibilitäts-Inspector entwickeln](../../studio/tasks/GPL.md#stu-470800c5)

**Bestand / Quellcode:** Engine GripProfile v1 speichert character, weapon, hand joint, socket, clip, offset und rotation. Studio nutzt es; im Game kein gemeinsamer loadGripProfile-Consumer nachgewiesen.

**Technische Umsetzung:**

- [ ] v1 kompatibel lesen und neues Schema mit stable IDs, Primary Mount, Contact Roles und Action Profiles definieren. <!-- 4e54f6a2-7e57-5ed2-bb11-7cf2d7d56481 -->
- [ ] Acyclic ownership graph: primary mount → item pose → target sockets → limbs → final publication. <!-- 3231f90b-1ea6-5b7a-afaf-8c04cc6a823d -->
- [ ] Rigid frame extraction, quaternion-slerp/translation blend und singular/mirror/large-rotation cases definieren. <!-- 4e267971-26d3-559d-a24d-43babe49b7ea -->
- [ ] Optional/required sockets, fallback und profile/rig/asset revisions vor Runtime Bind validieren. <!-- 3ee37d16-ca62-5e8d-a8dc-1b636b2b12ed -->
- [ ] Atomic save/reopen, old schema migration, missing target und incompatible rig in Studio/Game Fixtures testen. <!-- b926e277-e810-580f-baae-68ee44253248 -->

**Abnahme:** ANM-T17/T18/T19; gemeinsamer Attachment-Vertrag, keine zirkuläre Mount/Hand-Abhängigkeit.

**Abhängigkeiten:** ENG · P0 · ANM-02 · Versioniertes Skeleton-/RigDefinition-Schema und semantische IDs definieren; ENG · P0 · ANM-06 · Generischen Limb-/Aim-Constraint-Vertrag auf bestehender IK aufbauen; ENG · P0 | AST-07 · Typisierte Asset Handles, Revisionen und CPU-Leases entwickeln

**Quellen (gepinnt):**
- [engine/src/animation/GripProfile.cpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/animation/GripProfile.cpp)
- [engine/include/novacore/animation/GripProfile.hpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/include/novacore/animation/GripProfile.hpp)
- [tools/world_editor/workspaces/character/CharacterGrip.cpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/workspaces/character/CharacterGrip.cpp)
- [game/src/dev/DevRangeRenderScene.cpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/dev/DevRangeRenderScene.cpp)
- [engine/include/novacore/animation/Skeleton.hpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/include/novacore/animation/Skeleton.hpp)

**Status:** geplant; keine Implementierung, neuer Test oder Hardware-/Owner-Abnahme. Audit 06.12.2026; Engine b1d639714f68d0d472e1cf8e9c56786522a390ef / Game 2abcee7e51987c221c7bb60c9b6f2874d54ce116; Consumer-Pin 4957f2de14a10a8a49c74bc18d77e3904e5375bf separat prüfen.

**GPL-Consumer-Vertrag (06.12.2026, geplant):** Gameplay AttachmentCompatibility referenziert RigSocket-/Grip-Definition; ANM bleibt Pose-/Attachment-Owner.

**STU-Integration · 07.12.2026:** Grip/Attachment Schema über registrierten persistenten Document-Type mit shared Dirty/Save/Undo und source revision authoren.
Gemeinsame STU-Aufgabe: STU · P1 · STU-02 · STU-P02e · Gemeinsamen EditorDocumentManager und stabile Document-Identitäten bereitstellen (native ID `dc5f94ce-e16f-5b2e-8d07-d2e75119d58c`). Bestehender Fach-Scope und Status bleiben erhalten.

**Weitere Teilschritte**

- [ ] Gameplay AttachmentCompatibility referenziert RigSocket-/Grip-Definition; ANM bleibt Pose-/Attachment-Owner. <!-- ec0177d8-9d8d-5dd2-9395-787b58a03081 -->
- [ ] Grip/Attachment Schema über registrierten persistenten Document-Type mit shared Dirty/Save/Undo und source revision authoren. <!-- 3d8384da-cdf2-5e1a-803a-a2e36b1f65d2 -->

`7f64a097-e840-59db-9725-c5f93b284309` · `Novacore` · `animation-rigging` · `ANM-07` · `aaa-plan`
<!-- Nexus 7d1e8f38-de71-5a3f-a196-b949a00044ca | 2026-12-06T07:47:03.744Z | 2026-12-07T09:36:04.950Z -->

<a name="eng-40870f5e"></a>

## ENG · P1 | ANM-08 · ANM-P08a · Skinned PoseRevision, Palette Mapping und GPU-Fallback-Consumer härten

**Offen** · Priorität `mid` · Stufe 14 · [02 · NovaCore Engine · Roadmap & Architecture](../reference/Roadmap.md)

**Voraussetzungen**  [ENG · ANM-P03b · Pose Hierarchy von Deformation Palette und Skin Mapping trennen](#eng-80253252) · [ENG · ANM-P01d · Native Pose-Auswertung transaktional und revisionssicher machen](#eng-dcb03efd) · [ENG · First-/Third-Person Rendering und Skinning-Presentation optimieren](RND.md#eng-f7ba1998) · [ENG · GPU-Allokation, Speicherbudget und Retirement vereinheitlichen](RND.md#eng-7a184f4b) · [ENG · Mesh- und Textur-Uploads asynchron batchen](RND.md#eng-484037e2) · [ENG · Motion Vectors, AA und Upscaling-Vertrag implementieren](RND.md#eng-93094eac)

**Direkte Folgeaufgaben**  [NEM · ANM-P08e · Local/Remote Animation Budgets und GPU-/CPU-Fallbacks im Game messen](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/ANM.md#nem-5fe179fa) · [STU · ANM-P10e · Gemeinsame Pose-, Skinning- und IK-Diagnostics im Character Workspace](../../studio/tasks/ANM.md#stu-8a2346e1) · [ENG · ANM-P01f · Animation-/Rigging-Contract und SDK-/GPU-Acceptance abnehmen](#eng-d251e29a) · [STU · STU-P06c · Character Preview auf gemeinsame GPU-Palette und CPU-Referenz integrieren](../../studio/tasks/STU.md#stu-3b66a4d5)

**Bestand / Quellcode:** Compute Skinning vorhanden, 80-B bind vertex / 40-B output / 64-B matrix; budget min(192MiB, largest device-local heap/32). RND-74/55/56/67 bleiben Owner für Renderer-Ausführung.

**Technische Umsetzung:**

- [ ] PoseRevision und current/previous palette contract an vorhandene RND-Palette-/Motion-Vector-Aufgaben übergeben. <!-- 6a3b6749-cbfd-558c-94c6-3d9faee140f7 -->
- [ ] Nur deformierende Palette mit validem mapping submitten; alle Passes dieselbe Revision konsumieren. <!-- 17f9fcee-52db-5074-8d3b-ceea6c9cb2fe -->
- [ ] Permanent unsupported/invalid von temporary budget/retry unterscheiden; CPU fallback aus bereits gelöster Pose. <!-- 5eb675ec-877a-5721-bf50-18ae6127cf14 -->
- [ ] Dirty uploads, preallocation und fallback reason/peak costs in realem 6v6-Profil messen. <!-- f602f7bb-57ad-5b6e-9ba7-75d644cbcc34 -->
- [ ] GPU memory pressure, rejected palette, frames-in-flight und CPU/GPU recovery ohne stale geometry testen. <!-- 2e00fb78-4b45-52a2-90c3-81f4ae21b5a7 -->

**Abnahme:** ANM-T22/T23; gemeinsame RND-Budgets, keine zweite GPU-Resource-Pipeline.

**Abhängigkeiten:** ENG · P1 · ANM-02 · Pose Hierarchy von Deformation Palette und Skin Mapping trennen; ENG · P0 · ANM-01 · Native Pose-Auswertung transaktional und revisionssicher machen; ENG · P1 | RND-06 · First-/Third-Person Rendering und Skinning-Presentation optimieren; ENG · P0 | RND-01 · GPU-Allokation, Speicherbudget und Retirement vereinheitlichen; ENG · P0 | RND-02 · Mesh- und Textur-Uploads asynchron batchen; ENG · P1 | RND-05 · Motion Vectors, AA und Upscaling-Vertrag implementieren

**Quellen (gepinnt):**
- [engine/src/render/GpuSkinningData.hpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/render/GpuSkinningData.hpp)
- [engine/src/render/vulkan/resources/mesh/GpuMeshSkinningResources.cpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/render/vulkan/resources/mesh/GpuMeshSkinningResources.cpp)
- [engine/src/render/vulkan/passes/compute/SkinningPass.cpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/render/vulkan/passes/compute/SkinningPass.cpp)
- [engine/src/render/vulkan/pipelines/SkinningPipeline.cpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/render/vulkan/pipelines/SkinningPipeline.cpp)
- [shaders/vulkan/skin_mesh.comp](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/shaders/vulkan/skin_mesh.comp)
- [engine/include/novacore/render/Renderer.hpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/include/novacore/render/Renderer.hpp)
- [game/src/GameApp.cpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/GameApp.cpp)

**Status:** geplant; keine Implementierung, neuer Test oder Hardware-/Owner-Abnahme. Audit 06.12.2026; Engine b1d639714f68d0d472e1cf8e9c56786522a390ef / Game 2abcee7e51987c221c7bb60c9b6f2874d54ce116; Consumer-Pin 4957f2de14a10a8a49c74bc18d77e3904e5375bf separat prüfen.

**STU-Integration · 07.12.2026:** Studio Character Preview nutzt gleiche Palette Mapping/PoseRevision, CPU skinGltfMesh als numerische Referenz; verify suspend/resume and vertex update.
Gemeinsame STU-Aufgabe: STU · P1 · STU-07 · STU-P06c · Character Preview auf gemeinsame GPU-Palette und CPU-Referenz integrieren (native ID `3b66a4d5-4043-5ebb-bc8d-6e7405371044`). Bestehender Fach-Scope und Status bleiben erhalten.

**Weitere Teilschritte**

- [ ] Studio Character Preview nutzt gleiche Palette Mapping/PoseRevision, CPU skinGltfMesh als numerische Referenz; verify suspend/resume and vertex update. <!-- 8e17aaef-18f2-5cae-9077-03dfc67b9a4c -->

`40870f5e-6661-5766-a4b2-0cbb3ced2825` · `Novacore` · `animation-rigging` · `ANM-08` · `aaa-plan`
<!-- Nexus 0e22ad4d-7970-5468-8707-7892459fbd1d | 2026-12-06T07:47:03.744Z | 2026-12-07T09:36:04.950Z -->

<a name="eng-2dd29127"></a>

## ENG · P1 | ANM-08 · ANM-P08b · Pose Scratch, vorbereitete Indices und Dirty Subtree Evaluation benchmarken

**Offen** · Priorität `mid` · Stufe 16 · [02 · NovaCore Engine · Roadmap & Architecture](../reference/Roadmap.md)

**Voraussetzungen**  [ENG · ANM-P04a · Animation Asset-, Pose- und Backend-Baseline erfassen](#eng-7bd2cb4b) · [ENG · ANM-P04b · Immutable AnimationAsset und per-Actor Sampling/Pose State implementieren](#eng-298a29e9) · [ENG · ANM-P05b · Override/Additive Layers, Sync Groups und Joint Masks kompilieren](#eng-432dd483) · [ENG · ANM-P06a · Generischen Limb-/Aim-Constraint-Vertrag auf bestehender IK aufbauen](#eng-78637942) · [ENG · CORE-P07c · Bounded Tick-/Frame-/Worker Scratch und Pool-/Page-Verträge implementieren](CORE.md#eng-d4d6f9a2)

**Direkte Folgeaufgaben**  [ENG · ANM-P08d · Actor-basierte Animation Jobs an gemeinsamen Core-Scheduler anbinden](#eng-57ac8d86) · [NEM · ANM-P08e · Local/Remote Animation Budgets und GPU-/CPU-Fallbacks im Game messen](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/ANM.md#nem-5fe179fa) · [STU · STU-P06c · Character Preview auf gemeinsame GPU-Palette und CPU-Referenz integrieren](../../studio/tasks/STU.md#stu-3b66a4d5)

**Bestand / Quellcode:** Native rebuildPose erzeugt temporäre LocalPose-Vektoren; Project-IK kopiert lokale/globale Pose und evaluiert mehrfach. Erst Messung, dann gezielte Optimierung.

**Technische Umsetzung:**

- [ ] Allocation counts und tatsächliche Layer-/IK/global evaluation calls pro Actor erfassen. <!-- e2987f2a-2c02-5502-a746-e8db2de148f0 -->
- [ ] Reusable Pose Scratch pro Actor/Worker und cold metadata vom hot TRS trennen. <!-- 9aaf845b-9d18-5aec-9065-ab7ba0eb3f06 -->
- [ ] Prepared joint/socket lookups, topological closure und dirty subtree update implementieren. <!-- 0240c6a1-b653-5fb6-a0b0-378871f722cd -->
- [ ] Aliasing, overlapping constraint chains und transactional rollback mit Referenzpfad testen. <!-- 984c925c-6ca7-5452-8d51-7b5ff39932c2 -->
- [ ] Native/Ozz plus multi-pass IK in 1/2/12-Actor-Benchmark vergleichen; keine pauschale Speedup-Zusage. <!-- a92d59bd-9ba7-5a34-8120-75241e4efe03 -->

**Abnahme:** ANM-T06/T21/T27; weniger Arbeit bei gleicher validierter Pose und sicheren Lifetimes.

**Abhängigkeiten:** ENG · P0 · ANM-00 · Animation Asset-, Pose- und Backend-Baseline erfassen; ENG · P1 · ANM-03 · Immutable AnimationAsset und per-Actor Sampling/Pose State implementieren; ENG · P1 · ANM-04 · Override/Additive Layers, Sync Groups und Joint Masks kompilieren; ENG · P0 · ANM-06 · Generischen Limb-/Aim-Constraint-Vertrag auf bestehender IK aufbauen

**Quellen (gepinnt):**
- [engine/src/animation/AnimationRuntime.cpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/animation/AnimationRuntime.cpp)
- [engine/src/animation/Skeleton.cpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/animation/Skeleton.cpp)
- [engine/src/animation/ozz/OzzPoseEvaluator.cpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/animation/ozz/OzzPoseEvaluator.cpp)
- [game/src/player/ProjectHandConstraints.cpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/player/ProjectHandConstraints.cpp)
- [game/src/player/PlayerSkeletalAnimator.cpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/player/PlayerSkeletalAnimator.cpp)

**Status:** geplant; keine Implementierung, neuer Test oder Hardware-/Owner-Abnahme. Audit 06.12.2026; Engine b1d639714f68d0d472e1cf8e9c56786522a390ef / Game 2abcee7e51987c221c7bb60c9b6f2874d54ce116; Consumer-Pin 4957f2de14a10a8a49c74bc18d77e3904e5375bf separat prüfen.

**CORE Consumer-Ergänzung · 06.12.2026:** Pose Scratch, allocation metrics und per-worker resource nutzen CORE Memory-Domains; ANM besitzt vorbereitete Indices und Dirty Pose-Subtrees.

**Weitere Teilschritte**

- [ ] Pose Scratch, allocation metrics und per-worker resource nutzen CORE Memory-Domains; ANM besitzt vorbereitete Indices und Dirty Pose-Subtrees. <!-- d1c37366-b7fd-56ad-908b-b1c13c38053d -->

`2dd29127-44f7-5516-819e-bda60defb9fd` · `Novacore` · `animation-rigging` · `ANM-08` · `aaa-plan`
<!-- Nexus 4e5c8fc8-36b1-505c-9c9b-48c697393c9a | 2026-12-06T07:47:03.744Z | 2026-12-06T11:26:50.395Z -->

<a name="eng-7a32ba31"></a>

## ENG · P1 | ANM-08 · ANM-P08c · Animation LOD und budgetierten Actor-Scheduler definieren

**Offen** · Priorität `mid` · Stufe 14 · [02 · NovaCore Engine · Roadmap & Architecture](../reference/Roadmap.md)

**Voraussetzungen**  [ENG · ANM-P03b · Pose Hierarchy von Deformation Palette und Skin Mapping trennen](#eng-80253252) · [ENG · ANM-P04b · Immutable AnimationAsset und per-Actor Sampling/Pose State implementieren](#eng-298a29e9) · [ENG · Hi-Z Occlusion und fehlerbasierte LODs erweitern](RND.md#eng-60779bce) · [ENG · Geometry Cooker: LOD, Vertex Packing und Baking-Verträge ausbauen](AST.md#eng-06a81c27) · [ENG · NET-P06a · Mehrsample-Playback, Jitter Buffer und bounded Extrapolation](NET.md#eng-016527ce)

**Direkte Folgeaufgaben**  [ENG · ANM-P08d · Actor-basierte Animation Jobs an gemeinsamen Core-Scheduler anbinden](#eng-57ac8d86) · [NEM · ANM-P08e · Local/Remote Animation Budgets und GPU-/CPU-Fallbacks im Game messen](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/ANM.md#nem-5fe179fa) · [NEM · ANM-P09b · ANM Consumer der gemeinsamen NET Presentation Timeline implementieren](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/ANM.md#nem-64f89cf9) · [STU · ANM-P10e · Gemeinsame Pose-, Skinning- und IK-Diagnostics im Character Workspace](../../studio/tasks/ANM.md#stu-8a2346e1)

**Bestand / Quellcode:** Nemisis remote cadence 30/15 Hz, staggered slots und camera cone. Mesh LOD ist schon AST/RND; ANM besitzt Pose/IK/Clip/Update-Budget.

**Technische Umsetzung:**

- [ ] Mesh/Skeleton/Palette/Clip/IK/Update/Event LOD als getrennte Policies modellieren. <!-- 89f66028-11fb-52f0-a310-19a18bd86e88 -->
- [ ] Required closure für Sockets/Constraints und Gameplay-independent Pose festlegen. <!-- 077a2642-68a3-5b52-98c9-82adfd44992b -->
- [ ] Importance, coverage, age, transition, measured cost, hysteresis und starvation prevention definieren. <!-- a42b3765-f7d7-56fb-9c55-513ab33001ad -->
- [ ] Absolute sample time für Resume; Offscreen- und frame-hitch-Events nicht unkontrolliert verlieren. <!-- 800cbf20-812e-56a3-998b-a93c9c862a0d -->
- [ ] 12-Actor LOD-Wechsel, reappear, visible near/far und fallback pressure messen. <!-- e2069def-82d1-595f-b096-67c2a2b24e61 -->

**Abnahme:** ANM-T23/T24/T27; stabile Präsentation und budgetierte Pose-Arbeit ohne Authority-Änderung.

**Abhängigkeiten:** ENG · P1 · ANM-02 · Pose Hierarchy von Deformation Palette und Skin Mapping trennen; ENG · P1 · ANM-03 · Immutable AnimationAsset und per-Actor Sampling/Pose State implementieren; ENG · P1 | RND-03 · Hi-Z Occlusion und fehlerbasierte LODs erweitern; ENG · P0 | AST-05 · Geometry Cooker: LOD, Vertex Packing und Baking-Verträge ausbauen; ENG · P1 | NET-06 · NET-P06a · Mehrsample-Playback, Jitter Buffer und bounded Extrapolation

**Quellen (gepinnt):**
- [game/include/nemisis/net/RemotePoseCadence.hpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/include/nemisis/net/RemotePoseCadence.hpp)
- [game/src/net/GameAppMatch.cpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/net/GameAppMatch.cpp)
- [engine/src/render/vulkan/resources/mesh/GpuMeshSkinningResources.cpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/render/vulkan/resources/mesh/GpuMeshSkinningResources.cpp)
- [engine/include/novacore/render/Renderer.hpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/include/novacore/render/Renderer.hpp)

**Status:** geplant; keine Implementierung, neuer Test oder Hardware-/Owner-Abnahme. Audit 06.12.2026; Engine b1d639714f68d0d472e1cf8e9c56786522a390ef / Game 2abcee7e51987c221c7bb60c9b6f2874d54ce116; Consumer-Pin 4957f2de14a10a8a49c74bc18d77e3904e5375bf separat prüfen.

`7a32ba31-8d58-5dde-90eb-6c55d3791f27` · `Novacore` · `animation-rigging` · `ANM-08` · `aaa-plan`
<!-- Nexus 78466b01-3577-53c7-ac7e-521010ea0a4a | 2026-12-06T07:47:03.744Z | 2026-12-06T07:47:03.744Z -->

<a name="eng-57ac8d86"></a>

## ENG · P1 | ANM-08 · ANM-P08d · Actor-basierte Animation Jobs an gemeinsamen Core-Scheduler anbinden

**Offen** · Priorität `mid` · Stufe 22 · [02 · NovaCore Engine · Roadmap & Architecture](../reference/Roadmap.md)

**Voraussetzungen**  [ENG · ANM-P08b · Pose Scratch, vorbereitete Indices und Dirty Subtree Evaluation benchmarken](#eng-2dd29127) · [ENG · ANM-P08c · Animation LOD und budgetierten Actor-Scheduler definieren](#eng-7a32ba31) · [ENG · PHY-P09 · Thread-sichere Jolt Contact Capture und Job-System-Integration](PHY.md#eng-ad0bb793) · [ENG · SRV-P08b · Single-writer Server Job- und Snapshot-Publish-Vertrag evaluieren](SRV.md#eng-fede2200) · [ENG · CORE-P08b · Job Dependencies, Scope, Cancellation und Completion sicher ausführen](CORE.md#eng-a02c2206) · [ENG · CORE-P08c · Critical/Background/IO-Lanes und Thread-Affinity trennen](CORE.md#eng-b9b59ae3)

**Direkte Folgeaufgaben**  [ENG · ANM-P01f · Animation-/Rigging-Contract und SDK-/GPU-Acceptance abnehmen](#eng-d251e29a)

**Bestand / Quellcode:** Unabhängige Actor-Pose-Jobs sind parallelisierbar, mutable Context und Scratch nicht teilen. SRV/PHY besitzen gemeinsame Job-/Single-writer-Verträge.

**Technische Umsetzung:**

- [ ] Immutable input snapshots und Asset Leases pro Job erfassen. <!-- 87a7394c-5f44-5269-a5e4-299404305207 -->
- [ ] Per-actor mutable sampling/constraint state und per-worker Scratch isolieren; kein globaler Workerpools-Duplikat. <!-- 77e6b60a-f1b6-5bef-b0b9-a7db2be8b8cb -->
- [ ] Dependency fences für local pose, constraints, palette und publish definieren; GPU-Submit beim zuständigen Owner. <!-- 64dc803a-bc9a-5d93-ab3a-56ff2170ce91 -->
- [ ] Cancellation/asset reload/life change und Job failure dürfen alte Revisionen nicht überschreiben. <!-- bf89ccc1-8135-5bd1-9236-3d3975b60e15 -->
- [ ] Serial vs parallel replay, sanitizer, work-stealing/queue cost und P99 critical path vergleichen. <!-- 1b6c3d6c-a954-5af2-88e3-4515b653f773 -->

**Abnahme:** ANM-T27; keine Race-/stale-publication-Fehler und gemessene Verbesserung vor Adoption.

**Abhängigkeiten:** ENG · P1 · ANM-08 · Pose Scratch, vorbereitete Indices und Dirty Subtree Evaluation benchmarken; ENG · P1 · ANM-08 · Animation LOD und budgetierten Actor-Scheduler definieren; ENG · P1 | PHY-08 · PHY-P09 · Thread-sichere Jolt Contact Capture und Job-System-Integration; ENG · P1 | SRV-07 · SRV-P08b · Single-writer Server Job- und Snapshot-Publish-Vertrag evaluieren

**Quellen (gepinnt):**
- [engine/src/animation/AnimationRuntime.cpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/animation/AnimationRuntime.cpp)
- [engine/src/animation/Skeleton.cpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/animation/Skeleton.cpp)
- [engine/src/animation/ozz/OzzPoseEvaluator.cpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/animation/ozz/OzzPoseEvaluator.cpp)
- [game/src/player/PlayerSkeletalAnimator.cpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/player/PlayerSkeletalAnimator.cpp)
- [game/src/net/GameAppMatch.cpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/net/GameAppMatch.cpp)

**Status:** geplant; keine Implementierung, neuer Test oder Hardware-/Owner-Abnahme. Audit 06.12.2026; Engine b1d639714f68d0d472e1cf8e9c56786522a390ef / Game 2abcee7e51987c221c7bb60c9b6f2874d54ce116; Consumer-Pin 4957f2de14a10a8a49c74bc18d77e3904e5375bf separat prüfen.

**CORE Consumer-Ergänzung · 06.12.2026:** Kanonische ANM Actor Jobs konsumieren CORE JobScope/Dependency/parallelFor und Scratch; mutable actor context nicht teilen, keine konkurrierenden Worker Pools.

**Weitere Teilschritte**

- [ ] Kanonische ANM Actor Jobs konsumieren CORE JobScope/Dependency/parallelFor und Scratch; mutable actor context nicht teilen, keine konkurrierenden Worker Pools. <!-- be5510a1-5bb2-500a-92b9-e4cd3cb3a813 -->

`57ac8d86-8156-5d58-bcaa-c6067ebe78de` · `Novacore` · `animation-rigging` · `ANM-08` · `aaa-plan`
<!-- Nexus a242af1a-96ae-5626-9a44-1e54ebd6221f | 2026-12-06T07:47:03.744Z | 2026-12-06T11:26:50.395Z -->

<a name="eng-082833bf"></a>

## ENG · P1 | ANM-09 · ANM-P09a · Reduzierten Headless Gameplay-Pose-Compiler und Sampler bereitstellen

**Offen** · Priorität `mid` · Stufe 20 · [02 · NovaCore Engine · Roadmap & Architecture](../reference/Roadmap.md)

**Voraussetzungen**  [ENG · ANM-P03a · Versioniertes Skeleton-/RigDefinition-Schema und semantische IDs definieren](#eng-baeefb6c) · [ENG · ANM-P04b · Immutable AnimationAsset und per-Actor Sampling/Pose State implementieren](#eng-298a29e9) · [ENG · Historischen Hitbox-Asset-/Physics-Pose-Vertrag vorbereiten](PHY.md#eng-87e1a6ed) · [ENG · SRV-P07a · Gemeinsames Simulation Timing Profile mit Sekunden-zu-Ticks-Vertrag](SRV.md#eng-6579f5ae) · [ENG · SRV-P05a · Engine Target-Abhängigkeiten und Server-only Build-Grenzen schneiden](SRV.md#eng-3e317ec3)

**Direkte Folgeaufgaben**  [NEM · ANM-P09c · Gameplay Pose in NET Hitbox-/SRV-Consumer anbinden](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/ANM.md#nem-807e4596) · [ENG · ANM-P01f · Animation-/Rigging-Contract und SDK-/GPU-Acceptance abnehmen](#eng-d251e29a)

**Bestand / Quellcode:** NET-208/PHY-137 besitzen Gameplay-Hitbox-Rig/Query Consumer. ANM liefert nur kanonische Pose-Auswertung und Joint Mapping ohne Renderer.

**Technische Umsetzung:**

- [ ] Gameplay Joint Set und benötigte Ancestor-/Action-Mappings als AST-cooked profile definieren. <!-- cc9fc27d-b4ce-5086-a60d-2f084bfece09 -->
- [ ] Fixed-tick absolute sampling, deterministic state inputs, life/revision und supported interpolation festlegen. <!-- 070b4edb-4de0-52ed-be31-84213a56292b -->
- [ ] Render-only IK, Finger, cloth, LOD und GPU vollständig aus Authority-Pfad ausschließen. <!-- 0e49428b-52f6-5067-bb57-dd5ef571d6a8 -->
- [ ] Headless CPU sample/export für NET Historical Shape Transforms bereitstellen; Shape Registry/queries bleiben PHY/NET. <!-- 5c769ce8-ea45-57f4-9829-e48f4732cd78 -->
- [ ] Identische Zeit/Revision auf Client/Server mit tolerance-oracle, cross-platform und collision-aware fixtures vergleichen. <!-- f1137a04-17b3-59c1-bf6e-be8d7a036f2a -->

**Abnahme:** ANM-T26; kanonische CPU Gameplay Pose unabhängig von Renderframerate und visuellen LODs.

**Abhängigkeiten:** ENG · P0 · ANM-02 · Versioniertes Skeleton-/RigDefinition-Schema und semantische IDs definieren; ENG · P1 · ANM-03 · Immutable AnimationAsset und per-Actor Sampling/Pose State implementieren; ENG · P1 | PHY-09 · Historischen Hitbox-Asset-/Physics-Pose-Vertrag vorbereiten; ENG · P0 | SRV-02 · SRV-P07a · Gemeinsames Simulation Timing Profile mit Sekunden-zu-Ticks-Vertrag; ENG · P1 | SRV-05 · SRV-P05a · Engine Target-Abhängigkeiten und Server-only Build-Grenzen schneiden

**Quellen (gepinnt):**
- [engine/include/novacore/animation/Skeleton.hpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/include/novacore/animation/Skeleton.hpp)
- [engine/src/animation/AnimationRuntime.cpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/animation/AnimationRuntime.cpp)
- [engine/src/assets/GltfAnimationBridge.cpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/assets/GltfAnimationBridge.cpp)
- [engine/include/novacore/animation/CompressedAnimation.hpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/include/novacore/animation/CompressedAnimation.hpp)

**Status:** geplant; keine Implementierung, neuer Test oder Hardware-/Owner-Abnahme. Audit 06.12.2026; Engine b1d639714f68d0d472e1cf8e9c56786522a390ef / Game 2abcee7e51987c221c7bb60c9b6f2874d54ce116; Consumer-Pin 4957f2de14a10a8a49c74bc18d77e3904e5375bf separat prüfen.

`082833bf-2cf3-52cd-be67-59f6aef4e2e1` · `Novacore` · `animation-rigging` · `ANM-09` · `aaa-plan`
<!-- Nexus 4eb2f235-f984-5399-8384-6bc77e647044 | 2026-12-06T07:47:03.744Z | 2026-12-06T07:47:03.744Z -->

<a name="eng-b52d4ecf"></a>

## ENG · P1 | ANM-10 · ANM-P10c · Offline Retargeting Map und Reference-Pose-Transfer entwickeln

**Offen** · Priorität `mid` · Stufe 11 · [02 · NovaCore Engine · Roadmap & Architecture](../reference/Roadmap.md)

**Voraussetzungen**  [ENG · ANM-P03a · Versioniertes Skeleton-/RigDefinition-Schema und semantische IDs definieren](#eng-baeefb6c) · [ENG · ANM-P01c · Cubic-Spline-Treue und segmentbezogene Clip Validation herstellen](#eng-34915099) · [ENG · Skeleton-/Animation-Assets separat cooken und Kompression prüfen](AST.md#eng-5060b20d)

**Direkte Folgeaufgaben**  [STU · ANM-P10d · Animation Graph, Blend Space und Retarget Preview in bestehenden Views integrieren](../../studio/tasks/ANM.md#stu-2dd18a4b) · [ENG · ANM-P10g · Motion Matching und weitere Rig-Technologien als getrennte Research-Kandidaten evaluieren](#eng-18b81164)

**Bestand / Quellcode:** Rigify Authoring enthält spezielle chest/axis transfer; allgemeines Retargeting nicht nachgewiesen. AST bleibt Cooker-Owner.

**Technische Umsetzung:**

- [ ] Source/target semantic mapping mit rest orientation, axes, proportions und helper chain definieren. <!-- 9d15e46e-19bd-57de-91e1-422c29754f8c -->
- [ ] Relative rest-pose motion in target frame transformieren; nicht nur gleiche Namen/Quaternionwerte kopieren. <!-- ff99d279-41fd-5d01-9f79-556598cabcc5 -->
- [ ] Translation/root scaling, twist chains, foot/hand contact constraints und invalid mapping policy definieren. <!-- d888b5ee-c751-5e7e-9170-61be7c4f88b1 -->
- [ ] Offline cook mit deterministic recipe/hash und error report für contacts, joint ranges, root motion. <!-- 2a4ca049-92cd-5434-87c1-d0929ba89874 -->
- [ ] Zwei unterschiedliche humanoide Rigs und fehlende/inkompatible mappings validieren. <!-- 0085dfe9-ffdf-511c-8675-4fe295a80d2e -->

**Abnahme:** ANM-T13; Target Pose/Contact-Fehler im definierten Profil, kein blindes Bone-name matching.

**Abhängigkeiten:** ENG · P0 · ANM-02 · Versioniertes Skeleton-/RigDefinition-Schema und semantische IDs definieren; ENG · P0 · ANM-01 · Cubic-Spline-Treue und segmentbezogene Clip Validation herstellen; ENG · P1 | AST-05 · Skeleton-/Animation-Assets separat cooken und Kompression prüfen

**Quellen (gepinnt):**
- [engine/include/novacore/animation/Skeleton.hpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/include/novacore/animation/Skeleton.hpp)
- [engine/src/assets/GltfAnimationBridge.cpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/assets/GltfAnimationBridge.cpp)
- [tools/assets/author_project_rifle_ready.py](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/tools/assets/author_project_rifle_ready.py)
- [tools/assets/cook_project_fps_candidate.py](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/tools/assets/cook_project_fps_candidate.py)

**Status:** geplant; keine Implementierung, neuer Test oder Hardware-/Owner-Abnahme. Audit 06.12.2026; Engine b1d639714f68d0d472e1cf8e9c56786522a390ef / Game 2abcee7e51987c221c7bb60c9b6f2874d54ce116; Consumer-Pin 4957f2de14a10a8a49c74bc18d77e3904e5375bf separat prüfen.

`b52d4ecf-e0a3-5335-9c90-92d61666af66` · `Novacore` · `animation-rigging` · `ANM-10` · `aaa-plan`
<!-- Nexus 9254eb31-f349-5c18-bb3e-e3e234f29334 | 2026-12-06T07:47:03.744Z | 2026-12-06T07:47:03.744Z -->

<a name="eng-22362125"></a>

## ENG · P2 | ANM-11 · ANM-P10f · Stride-/Orientation-/Motion-Warping und Inertialization als bounded Pilot prüfen

**Offen** · Priorität `low` · Stufe 25 · [02 · NovaCore Engine · Roadmap & Architecture](../reference/Roadmap.md)

**Voraussetzungen**  [NEM · ANM-P05e · Nemisis Locomotion-/Traversal-Pose-Policy an Movement States anbinden](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/ANM.md#nem-94bc8fab) · [ENG · ANM-P06d · Foot Contact, Pelvis Compensation und Support-relative IK entwickeln](#eng-a76ecc1a) · [ENG · ANM-P02a · Interruptible Crossfade vom aktuellen Pose-Zustand entwickeln](#eng-23d9f9cf) · [ENG · Typisierte Traversal Candidates, Motion Curves und sichere Entry/Exit Contracts entwickeln](MOV.md#eng-4df24cd6)

**Direkte Folgeaufgaben**  [ENG · ANM-P10g · Motion Matching und weitere Rig-Technologien als getrennte Research-Kandidaten evaluieren](#eng-18b81164)

**Bestand / Quellcode:** Motor-driven Movement bleibt Authority. Root Motion extraction existiert; warping/inertialization sind vorgeschlagene R&D, nicht Pflicht vor Baseline.

**Technische Umsetzung:**

- [ ] Baseline uninterrupted/interruptible fade und authored contact quality erfassen. <!-- 68638c1d-6171-5f2f-aec6-c5903774518f -->
- [ ] Stride-/Orientation-Warping an bestätigter Velocity und gait phase mit joint/anchor limits vergleichen. <!-- 57f17215-020e-526c-8058-037284dfa24e -->
- [ ] Traversal Motion Curve nur als desired motion an MOV/PHY, bounded warp zu bestätigten Anchors. <!-- e3d30b61-9c6b-50c9-ad0b-04f5f521387d -->
- [ ] Inertialization mit pose offsets/derivatives und discontinuity reset evaluieren. <!-- 68ad277d-87f3-5591-85d4-086ce78f6023 -->
- [ ] A/B contact drift, transition continuity, CPU cost und Owner-Visual Review; bei fehlendem Nutzen verwerfen. <!-- 1e88812d-562b-59c7-84c7-165e0c187dfc -->

**Abnahme:** ANM-T08/T11/T12/T14; Research nur nach validierter Baseline, keine Gameplay-Änderung durch Animation.

**Abhängigkeiten:** NEM · P1 · ANM-05 · Nemisis Locomotion-/Traversal-Pose-Policy an Movement States anbinden; ENG · P1 · ANM-06 · Foot Contact, Pelvis Compensation und Support-relative IK entwickeln; ENG · P0 · ANM-04 · Interruptible Crossfade vom aktuellen Pose-Zustand entwickeln; ENG · P1 | MOV-06 · Typisierte Traversal Candidates, Motion Curves und sichere Entry/Exit Contracts entwickeln

**Quellen (gepinnt):**
- [engine/src/animation/AnimationRuntime.cpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/animation/AnimationRuntime.cpp)
- [game/src/player/PlayerAnimation.cpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/player/PlayerAnimation.cpp)
- [game/src/player/PlayerSkeletalAnimator.cpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/player/PlayerSkeletalAnimator.cpp)

**Status:** geplant; keine Implementierung, neuer Test oder Hardware-/Owner-Abnahme. Audit 06.12.2026; Engine b1d639714f68d0d472e1cf8e9c56786522a390ef / Game 2abcee7e51987c221c7bb60c9b6f2874d54ce116; Consumer-Pin 4957f2de14a10a8a49c74bc18d77e3904e5375bf separat prüfen.

`22362125-ebdf-5694-9f36-b5235d019cd5` · `Novacore` · `animation-rigging` · `ANM-11` · `aaa-plan`
<!-- Nexus 79963944-5ca5-56c4-bae0-493a88088bfe | 2026-12-06T07:47:03.744Z | 2026-12-06T07:47:03.744Z -->

<a name="eng-18b81164"></a>

## ENG · P2 | ANM-11 · ANM-P10g · Motion Matching und weitere Rig-Technologien als getrennte Research-Kandidaten evaluieren

**Offen** · Priorität `low` · Stufe 26 · [02 · NovaCore Engine · Roadmap & Architecture](../reference/Roadmap.md)

**Voraussetzungen**  [NEM · ANM-P05e · Nemisis Locomotion-/Traversal-Pose-Policy an Movement States anbinden](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/ANM.md#nem-94bc8fab) · [ENG · ANM-P10c · Offline Retargeting Map und Reference-Pose-Transfer entwickeln](#eng-b52d4ecf) · [ENG · ANM-P10f · Stride-/Orientation-/Motion-Warping und Inertialization als bounded Pilot prüfen](#eng-22362125)

**Bestand / Quellcode:** Motion Matching nicht nachgewiesen. Benötigt hochwertige Motion Library und stabile klassische Graphs. Kein automatischer Production-Umbau.

**Technische Umsetzung:**

- [ ] Motion Database mit pose/trajectory/contact features, normalisierten Gewichten und continuity cost definieren. <!-- 3fdaf422-3d17-5329-9754-46a5345182a7 -->
- [ ] Nur Presentation Locomotion, dedizierte Ability Graphs erhalten; keine eigene Movement Authority. <!-- c647410b-92eb-529a-b543-91ab96ebedb0 -->
- [ ] Search Quality, CPU/memory, transitions und clip coverage gegen klassische Blend Spaces vergleichen. <!-- e051df04-a0bf-5de7-8940-cced27181530 -->
- [ ] Full-body IK, DQ skinning für kompatible Scale, morph/facial/secondary motion als getrennte optional research decisions dokumentieren. <!-- 62b0e650-cd1b-55f4-852c-740b915a9a3d -->
- [ ] Kein Feature ohne konkrete Assets, Messvorteil und Owner-Gate zur Production erklären. <!-- 556f5fba-4e5d-5cd5-b09d-892c7f7a652b -->

**Abnahme:** Research-Entscheidung mit dokumentiertem Nutzen/Kosten, keine Pflichtabhängigkeit für Production.

**Abhängigkeiten:** NEM · P1 · ANM-05 · Nemisis Locomotion-/Traversal-Pose-Policy an Movement States anbinden; ENG · P1 · ANM-10 · Offline Retargeting Map und Reference-Pose-Transfer entwickeln; ENG · P2 · ANM-11 · Stride-/Orientation-/Motion-Warping und Inertialization als bounded Pilot prüfen

**Quellen (gepinnt):**
- [game/src/player/PlayerAnimation.cpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/player/PlayerAnimation.cpp)
- [engine/src/animation/AnimationRuntime.cpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/animation/AnimationRuntime.cpp)
- [engine/src/animation/ozz/OzzPoseEvaluator.cpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/animation/ozz/OzzPoseEvaluator.cpp)

**Status:** geplant; keine Implementierung, neuer Test oder Hardware-/Owner-Abnahme. Audit 06.12.2026; Engine b1d639714f68d0d472e1cf8e9c56786522a390ef / Game 2abcee7e51987c221c7bb60c9b6f2874d54ce116; Consumer-Pin 4957f2de14a10a8a49c74bc18d77e3904e5375bf separat prüfen.

`18b81164-3ca5-51d6-8d9d-4b599952d46d` · `Novacore` · `animation-rigging` · `ANM-11` · `aaa-plan`
<!-- Nexus 4a083efc-32d1-5564-bc79-b69fbb41f7e9 | 2026-12-06T07:47:03.744Z | 2026-12-06T07:47:03.744Z -->

<a name="eng-d251e29a"></a>

## ENG · P0 | ANM-12 · ANM-P01f · Animation-/Rigging-Contract und SDK-/GPU-Acceptance abnehmen

**Offen** · Priorität `high` · Stufe 23 · [02 · NovaCore Engine · Roadmap & Architecture](../reference/Roadmap.md)

**Voraussetzungen**  [ENG · ANM-P01b · Skinning Transformräume und Normal-/Tangent-Vertrag absichern](#eng-6e9c8ae3) · [ENG · ANM-P01c · Cubic-Spline-Treue und segmentbezogene Clip Validation herstellen](#eng-34915099) · [ENG · ANM-P01d · Native Pose-Auswertung transaktional und revisionssicher machen](#eng-dcb03efd) · [ENG · ANM-P02a · Interruptible Crossfade vom aktuellen Pose-Zustand entwickeln](#eng-23d9f9cf) · [ENG · ANM-P04c · Native/Ozz-Sampling-Fassade und Qualitätsbenchmark integrieren](#eng-339c1330) · [ENG · ANM-P03b · Pose Hierarchy von Deformation Palette und Skin Mapping trennen](#eng-80253252) · [ENG · ANM-P08a · Skinned PoseRevision, Palette Mapping und GPU-Fallback-Consumer härten](#eng-40870f5e) · [ENG · ANM-P08d · Actor-basierte Animation Jobs an gemeinsamen Core-Scheduler anbinden](#eng-57ac8d86) · [ENG · ANM-P09a · Reduzierten Headless Gameplay-Pose-Compiler und Sampler bereitstellen](#eng-082833bf) · [ENG · Content-Produktionsgates, Clean Checkout und Stress-Matrix abnehmen](AST.md#eng-6fbcbb19) · [ENG · Renderer-Produktionsgates und Hardware-Matrix abnehmen](RND.md#eng-a0b24358)

**Direkte Folgeaufgaben**  [NEM · ANM-P06e · Nemisis First-/Third-Person und 6v6 Animation Production Acceptance](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/ANM.md#nem-a0e561eb) · [STU · ANM-P10h · Studio-to-Game Rig-/Animation-Authoring-Acceptance durchführen](../../studio/tasks/ANM.md#stu-e47c85dd)

**Bestand / Quellcode:** Headless und optionale Ozz-CI erfolgreich, tatsächlicher Game-Pin separat. Nicht alle visuellen/GPU-Gates ausgeführt.

**Technische Umsetzung:**

- [ ] ANM-T01–28 nach Ownership mit exact SHA, fixture/hash, build und seed ausführen. <!-- 14238585-5244-5691-aec3-7ec1d464230a -->
- [ ] Native/Ozz und CPU/GPU analytische Parity sowie invalid/pressure/reimport/failure fixtures erfassen. <!-- 3a377263-a574-5152-b5c0-a0c00c5bcabe -->
- [ ] Installed SDK Consumer, optional OFF/ON Ozz und Windows/Linux Headless testen. <!-- d7da2c58-0f93-5095-8247-188d704f7cb0 -->
- [ ] RND physical GPU matrix mit shared palette/previous pose/fallback budgets vergleichen. <!-- 71481269-7c42-50e2-b691-9e499ddf2288 -->
- [ ] Release-/quality gate nur bei nachgewiesenen Contracts und kompatiblen Game/Studio-Consumer markieren. <!-- 5eebe1a0-55c9-5516-80de-74fef6f2e26c -->

**Abnahme:** ANM technical gate; keine ungetestete Hardware-/Owner-Abnahme als bestanden.

**Abhängigkeiten:** ENG · P0 · ANM-01 · Skinning Transformräume und Normal-/Tangent-Vertrag absichern; ENG · P0 · ANM-01 · Cubic-Spline-Treue und segmentbezogene Clip Validation herstellen; ENG · P0 · ANM-01 · Native Pose-Auswertung transaktional und revisionssicher machen; ENG · P0 · ANM-04 · Interruptible Crossfade vom aktuellen Pose-Zustand entwickeln; ENG · P1 · ANM-03 · Native/Ozz-Sampling-Fassade und Qualitätsbenchmark integrieren; ENG · P1 · ANM-02 · Pose Hierarchy von Deformation Palette und Skin Mapping trennen; ENG · P1 · ANM-08 · Skinned PoseRevision, Palette Mapping und GPU-Fallback-Consumer härten; ENG · P1 · ANM-08 · Actor-basierte Animation Jobs an gemeinsamen Core-Scheduler anbinden; ENG · P1 · ANM-09 · Reduzierten Headless Gameplay-Pose-Compiler und Sampler bereitstellen; ENG · P0 | AST-10 · Content-Produktionsgates, Clean Checkout und Stress-Matrix abnehmen; ENG · P1 | RND-08 · Renderer-Produktionsgates und Hardware-Matrix abnehmen

**Quellen (gepinnt):**
- [engine/src/animation/AnimationRuntime.cpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/animation/AnimationRuntime.cpp)
- [engine/src/animation/AnimationClip.cpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/animation/AnimationClip.cpp)
- [engine/src/assets/GltfAnimationBridge.cpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/assets/GltfAnimationBridge.cpp)
- [tests/ozz_animation_tests.cpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tests/ozz_animation_tests.cpp)
- [tests/vulkan_skinning_parity_tests.cpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tests/vulkan_skinning_parity_tests.cpp)
- [tools/world_editor/CMakeLists.txt](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/CMakeLists.txt)

**Status:** geplant; keine Implementierung, neuer Test oder Hardware-/Owner-Abnahme. Audit 06.12.2026; Engine b1d639714f68d0d472e1cf8e9c56786522a390ef / Game 2abcee7e51987c221c7bb60c9b6f2874d54ce116; Consumer-Pin 4957f2de14a10a8a49c74bc18d77e3904e5375bf separat prüfen.

`d251e29a-6539-5299-b2f4-e644ab699367` · `Novacore` · `animation-rigging` · `ANM-12` · `aaa-plan`
<!-- Nexus e1d29245-d042-5076-bb35-d95abb6a8daa | 2026-12-06T07:47:03.744Z | 2026-12-06T07:47:03.744Z -->
