# ⚙️ NovaCore Engine · Development · Teil 2

[Gemeinsame Integration](../../README.md) · [NovaCore Engine](../README.md) · [Nemisis](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/README.md) · [NovaCore Studio](../../studio/README.md)

Nexus-Export vom 12. Dezember 2026 · [Aktueller Abgleich](../../README.md)

Datierte Messwerte und Fortschrittsanzeigen gelten für den jeweiligen Quellstand. Die verlinkten Aufgaben enthalten die Voraussetzungen und Abnahmekriterien.

<!-- Nexus note 0cc6be6e-241e-5261-b80f-fe99dacc0fb2 · 2026-12-07T09:36:04.950Z -->

[Teil 1](Entwicklung.md) · **Teil 2**

- [🦴 Bereich 07 · ANM — Advanced Animation & Rigging Technology](#kapitel-37)
- [🎮 Bereich 08 · Advanced Gameplay Framework](#kapitel-38)
- [🧱 GPL · Wiederverwendbare Gameplay Runtime](#kapitel-39)
- [🧩 Native GPL-Arbeitspakete](#kapitel-40)
- [🧩 Fachanalyse 09 · Core Engine & ECS Technology](#kapitel-41)
- [🗺️ WLD · World & Level Technology – Development](#kapitel-42)
- [🎧 AUD · Development · Advanced Audio Engine](#kapitel-43)
- [🛠️ Fachanalyse 12 · STU · Novacore-Integration](#kapitel-44)

<a name="kapitel-37"></a>

## 🦴 Bereich 07 · ANM — Advanced Animation & Rigging Technology

**Technische Bestandsanalyse und Zielarchitektur · 06.12.2026.**

> **🦴 Bereich 07 · Advanced Animation & Rigging**
>
> Stand 06.12.2026 · Native Skeleton/Clip Runtime, Ozz optional, gemeinsame Project FPS Pose, Hand-IK, Compute Skinning und Studio Preview sind vorhanden. Ziel: allgemeine datengetriebene Rig-/Graph-/Pose-Verträge. Alle neuen ANM-Aufgaben offen. Keine visuelle oder Hardware-Produktionsfreigabe.

- **Neue eigene ANM Tasks** · 24
- **Phasen gesamt** · 13
- **Audit-Befunde** · 18 + 4 zusätzliche Prüfstellen
- **Neue Tests** · 28 · offen

### 🧱 Architektur · vom vorhandenen Code zum Character Framework

Novacore besitzt bereits `AnimationTypes`, `Skeleton`, `AnimationClip`, `AnimationRuntime`, `GripProfile`, `GltfAnimationBridge` und optionale `ozz/`-Module. `Skeleton` enthält name, parent, bindLocal, sockets; TRS mit XYZW Quaternion. LocalPose = Transform-Vektor, GlobalPose = Mat4-Vektor. `setImmutableSkeleton()` bereitet eine Parent-before-child-Auswertungsreihenfolge vor und setzt unveränderte Skeleton-Lifetime voraus. Der native Pfad bleibt Referenz. Ozz ist ein optionaler Rechenkern, keine zweite Graph-/Authoring-Engine.

- **AST** · Source Rig, Clips, sockets, inverse binds und versionierte RigDefinition cooken
- **ANM Runtime** · Graph parameters → native/Ozz sample → sync/override/additive layers
- **Gameplay Pose** · Fixed tick, canonical CPU mapping; NET/PHY erhalten Shapes und History-Samples
- **Presentation Pose** · Absolute local/remote timeline, Aim/Foot/Hand constraints
- **RND** · Final PoseRevision → Skin Palette → CPU reference oder GPU compute → Render passes
- **Studio** · Dieselben Graph-/Rig-/Pose-/Attachment-Verträge bearbeiten und previewen

- **Authoring / Control Rig** · Blender/Rigify, Animator Controls, Constraints; offline bake
- **Deformation Rig** · Notwendige weighted joints, helper closure und sockets; Runtime TRS
- **Gameplay Rig** · Reduzierte canonical CPU Pose, getrennte Query Shapes

**Skeleton- und Clip-Grenzen (aktuelle Default-Validierung, nicht Produktionsbudgets):** max. 4096 Joints, 1024 Sockets, 1024 Hierarchietiefe, 4096 Tracks und 1.000.000 Keys pro Channel, Clip-Dauer bis 86.400 s. Kumuliertes Bytebudget und checked allocation vor dem Cook ergänzen. Pose/Asset revision validation bleibt erforderlich.

### 🧮 ANM-01/02 · Transform-, Clip- und Rig-Korrektheit

Konventionen: RH, Meter, +Y up, +Z Gameplay-Forward, eigener Camera-local-Vertrag. Local TRS als T·R·S, Matrix-Storage row-major, mathematische column vectors, glTF column-major IBM beim Import konvertieren. Global `G_j=G_parent*L_j`, Palette `P_j=G_j*inverseBind_j` im vereinbarten Mesh/Pose-Space. Mesh Node Transform, Entity Root und Asset Orientation dürfen nicht doppelt angewandt werden. `GltfAnimationBridge` bewahrt originale Skin Slots und hängt weitere notwendige Ancestors/animierte Socket-Nodes an. Diese erhalten Identity IBM; nicht jedes Pose-Element muss später in die GPU-Palette. Separate stabile Joint/Socket IDs, source node index mapping, hierarchy index und skin slot map. Rigify `.001`-Segmente sind teilweise tatsächlich weighted und dürfen nicht pauschal entfernt werden.

**Normalen:** CPU `skinGltfMesh` und GPU `skin_mesh.comp` gewichten lineare Matrixanteile für normals. Bei beliebiger nichtuniformer Scale/Shear sind diese nicht allgemein geometrisch korrekt. Unterstützten Scale-Vertrag definieren; bei starrer Transformation orthonormale Basis, bei allgemeiner affiner Deformation entsprechende inverse-transpose-/Tangent-Semantik und singularity policy prüfen. Bei LBS kann die gewichtete Gesamtdeformation ebenfalls nicht starr sein. Analytisches Flächen-/Tangent-Oracle zusätzlich zur CPU/GPU-Parität; kein blindes 1:1-Kopieren eines gemeinsamen Fehlers. `JOINTS_0`, `WEIGHTS_0`, weight sum, zero-weight, out-of-range palette und multi-skin prüfen. Current Game Project uses skin 0, kein Beweis allgemeiner multi-skin-Unterstützung.

**Curves:** native Step und Linear (Quaternion Slerp), glTF CubicSpline wird trotz gespeicherter Tangenten linear approximiert. Native Hermite-Referenz: für normalized u und segment Δt die gewichteten endpoint values und tangents (mit Δt) auswerten; Quaternion-Ergebnis normalisieren. Adaptive Resampling anhand world joint-, socket- und vertex error statt blindem 30/60-FPS-Bake. Scale-Segmente mit Vorzeichenwechsel oder near singularity vor dem Cook ablehnen/definierten Fallback wählen. Keine aus Key-Validation allein abgeleitete Segment-Gültigkeit.

**Pose-Transaktion:** native State/Clock/Layers und Local/Global Outputs als Candidate vorbereiten, vollständig validieren, dann atomar veröffentlichen. Heute setzt setLayer vor rebuildPose, clearLayer ruft rebuild auf und ignoriert Resultat, update mutiert Zeit vor rebuild. Der Game-Sample-Pending-Vertrag benötigt Abort/RAII. `PoseRevision` + AssetRevision + Life/Time + Status verbinden final pose, eye, mounts, palettes und render outputs. Keine inkonsistenten Partial Updates; last valid publication bei optionaler Präsentation, explizite Failure für required geometry.

> **Vorgeschlagene Rig-Datenverträge (keine existierende API)**
>
> RigJointDefinition: StableJointId, parent, JointSemantic, JointRole, restTransform, limits. RigDefinition: skeleton fingerprint, deformation palette mapping, socket roles, LimbChain (root/mid/end + helper joints), pole, wrist orientation, twist profile, joint limits, iteration/position/rotation tolerances. Cook kompiliert stabile IDs in dichte Indices. Keine zufällige glTF-Index- oder String-Identität als Reimport-Vertrag.

### 📦 ANM-03 · Shared immutable Animation Assets und Ozz

`initializeShared()` teilt heute MeshData, kopiert jedoch GltfAnimationData, baut pro Actor eigene GltfAnimationAssets (Skeleton, clips, IBM, mapping). Companion Merge vergleicht Source Node IDs, local TRS/matrix, parent, inverse binds, clip name/duration, channel keys und tangents; diese Korrektheit erhalten. Ziel: pro kompatibler Revision ein immutable Skeleton/ClipLibrary/Rig/PreparedHierarchy Asset, individuelle Actor GraphState/SamplingContext/PoseBuffers/ConstraintState. Asset Lease über asynchronen Job und Publication behalten; Reimport erst validieren, dann kompatibel migrieren oder explizit resetten. Beispiel 20 MiB Library × 12 = 240 MiB hypothetisch, shared 20 MiB plus per-Actor state; keine gemessenen Nemisis-Größen.

Ozz optional (`NOVACORE_ENABLE_OZZ=OFF` default; CMake >= 3.30), `Novacore::OzzAnimation` implementiert CompressedAnimation, OzzPoseEvaluator (local-to-model, blending/additive) und InverseKinematics (TwoBone/Aim). Engine und optionaler Game-Hand-IK-Pfad pinnen `744eb9d99f606eda849acb0b1204f7a3dc20bca1` (Ozz 0.17.0 laut Recovery Doc), Archiv-SHA256 `a29a8a014b571487d9a6dabebeed57627fc19bf1f0ebf531b0c76384840c3b74`. Der Game-SkeletalAnimator bleibt im untersuchten Standardpfad native; Ozz-CI ≠ vollständige Adoption. Ozz bietet SoA/SIMD und per-instance Sampling Context, aber keine fertige State Machine/Retargeting/Studio Authoring.

- **STEP** · Retained native channels, Ozz placeholder; diskontinuierliche Samples erhalten
- **Rotation** · Native Slerp vs Ozz nlerp: Arc-Splitting bis 30° vor Kompression
- **Translation / Scale** · Half precision, maxKeyError 0,001 je Komponente; bei größerem Rundungsfehler native channel behalten
- **Lifetime** · CompressedAnimationSampler hält shared immutable cooked clip, eigener context
- **Cooking** · Derzeit offline builder im optionalen Target; langfristig AST Offline Tool/Payload, nicht pro Actor im Spiel komprimieren

A/B/C: A native prepared hierarchy + scratch; B Hybrid Ozz sampling + native hierarchy/graph; C Ozz sampling/blending/local-to-model unter derselben Novacore-Fassade. Native Referenz bleibt. Vergleich mit realen A1/Project/Observer-Rigs, gleichen Zeitpunkten, Loop/Clamp/Reverse/Seek, joint/socket/vertex/hand-contact error, memory und P99. Vorhandener `ozz_animation_tests` optionaler GLB-Modus misst 1000 iterations nach 32 warmup bei 1/165 s, sampled ratios 0/0.25/0.5/0.75/1/1.25, matrix component error ≤ 0.01; echte Artist-/Contact- und fair prepared-native Benchmark ergänzen. AST-05 Task 96 besitzt kanonischen Skeleton/Clip-Cook, kein eigener konkurrierender ANM-Cooker. Official: https://github.com/guillaumeblanc/ozz-animation und https://registry.khronos.org/glTF/specs/2.0/glTF-2.0.html#animations .

### 🔀 ANM-04/05 · Animation Graph, Blend Spaces und gemeinsame Zeitbasis

Native Runtime kennt Masked Layers, crossFade, root motion. `crossFade()` lehnt aktiven Fade ab; Game wartet bis !transitioning. Vorschlag: Complete, Interrupt-from-current-pose, später Inertial, Immediate für Discontinuities und Action-aware priorities. Kontinuierlicher Übergang von der tatsächlich dargestellten Base/Layer-Pose; kein alter Post-Override-Seam. State machine darf zyklische Zustandsübergänge haben, der Auswertungsgraph selbst benötigt endliche typed DAG-Validierung, eindeutige inputs/outputs, bounded slots/nodes. Stabile Node IDs und separate GraphDefinition/GraphInstance, diagnostics für selected clip/fallback/transition reason.

- **Clip Player / Blend** · Abtastung und definierte Pose-Kombination
- **1D / 2D Blend Space** · Speed und local strafe/forward velocity, validierte Sample-Topologie und continuous weights
- **State Machine / Transition Resolver** · Gameplay-Parameter, Priorität, Interrupt, enter/loop/exit
- **Layer Blend / Additive** · Joint Masks, relative Referenzpose, explizite Reihenfolge
- **Sync Group / Pose Cache** · FootDown/Up, clip phase mapping und wiederverwendbare Zwischenergebnisse
- **Aim / Constraint Group / Output** · Kompilierter dependency graph, final committed pose

Native `setLayer` validiert Clip/Mask und rebuildet; clearLayer rebuildet; update rebuildet erneut. Ziel Parameter- und Layer-Bindings gesammelt ändern, immutable validated assets nicht bei jedem weight update neu validieren, eine graph evaluation committen. Additive Rotation `delta = inverse(q_ref)*q_sample`, gewichtet relativ zur Basispose, Translation/Scale ebenfalls explizit definieren. Reihenfolge Base Locomotion → Override → Additive/Aim → Procedural → Contact/IK → twist/fingers und finale socket/mesh Publication; bei nachgelagerten Korrekturen Kontaktinvarianten prüfen. Rigify control und weighted deform branch semantisch maskieren, nicht nur einen heuristischen Spine-Descendant.

Sync Marker LeftFootDown/Up, RightFootDown/Up; phase statt blindem Zeit-null-Start. Absolute sample time aus MOV/NET, state/event IDs und Life. Authored contacts und animation notify ranges getrennt von authority. Multiple crossed events bei hitches und loop/seek/replay behandeln, Mantle cancel != complete. Root Motion vorhanden inkl. wrap/rotation; im normalen Nemisis motor-driven in-place, nur bei kontrollierter Traversal gewünschte motion curve an MOV/PHY. Aus visual pose extrahierten Root-Anteil nicht doppelt addieren. R&D später: stride/orientation/distance/motion warping und Inertialization, jeweils bounded, contact quality und actual CPU messen.

### 🤝 ANM-06/07 · Wiederverwendbare Rig Constraints und Attachments

Ozz TwoBone/Aim Jobs liefern Korrekturrotationen. General RigDefinition: Limb root/mid/end, helper chain, pole in declared space, wrist orientation, twist distribution, authored finger axes, joint limits. Direct chain und multi-segment affine chain über Adapter, keine hardcoded .L/.R- oder DEF-Bone-Namen im generischen Solver. Reach im idealen TwoBone: |a-b| ≤ target distance ≤ a+b; tatsächliches Profil zusätzlich limits, scale, socket offset und orientation. Unerreichbar → best finite pose und diagnostizierter residual; invalid → rollback. Soft constraints nur innerhalb definierter Limits, kein versteckter bone stretch. Foot IK per PHY Query: support anchor local zum Body, FootDown/Up Lock/Release, pelvis compensation, slope/step/platform; keine Änderung von Capsule/Grounding/Authority. Aim verteilt look über Kopf/Spine/Chest ohne Root-Override. Joint limits und constraint graph acyclic; full-body IK, cloth/secondary motion und ragdoll später eigene validierte Kandidaten.

Engine GripProfile v1: characterAsset, weaponAsset, handJoint, weaponSocket, optional clip, translation, rotationDegrees; 16-KiB Load Limit und staged save/rename. Attachment `T_item=T_hand*T_correction*inverse(T_marker)` für definierte rigid frames. Studio verwendet bestehende API; Game-Consumer nicht durchgehend nachgewiesen. Versioniertes Rig-/Attachment Asset mit required/optional sockets, primary mount ownership, contact role, position/orientation weight und action profile. Primary mount → item pose → target sockets → limbs → final output; keine zyklische Abhängigkeit. Rigid frame interpolation via translation/slerp evaluieren statt unkontrollierter matrix component lerp. Profile/pose library und normalized action clock, separate authority/gameplay duration. Existing Game-specific artistic offsets sind keine Achsenfixes und sollen über Profile erhalten werden.

### ⚡ ANM-08 · Compute Skinning, Ressourcen und Scheduling

- **GPU bind vertex** · 80 B
- **Output vertex** · 40 B (10 floats)
- **Joint matrix** · 64 B
- **Compute group** · 64 invocations
- **Skinning budget** · min(192 MiB, größter device-local heap / 32)

Compute auf graphics queue; bind stream shared by source primitive, per-instance palette/output buffers pro frame slot, pendingSlots und persistent mapped palette, compute write→vertex attribute read barrier. `queueSkinnedMeshUpdate` validiert finite palette und buffer/device limits; failed first allocation kann gpuSkinningRejected setzen. CPU fallback `ensureCpuVertices()` nutzt bereits gelöste Pose. RND besitzt Allocation/Retirement, Transfer, Geometry, Motion Vectors; ANM liefert stable pose mapping/revision and quality. Unsupported/invalid vs temporary memory pressure unterscheiden; bounded retry/LOD/degraded policy und actual peaks messen. Skinning shader packed row matrices; aktuelle Ausgabe keine vollständige tangent-ABI. Previous/Current Pose, disjoint instance, life/teleport reset und korrekte skinned bounds für TAA/LOD/shadows gemeinsam mit RND-67/74.

**Planungsmodelle:** CPU vertex payload = V×40×actors×Hz, palette = J×64×actors×Hz. Beispiel V=50k, J=120, 12 actors, 30 Hz: ca. 686,65 MiB/s Vertex vs 2,64 MiB/s Palette (0,384%); theoretischer payload, keine PCIe-/GPU-Zeit. Shared bind 80×V plus output 40×V×actors×slots; 50k, 12, 2 angenommen ergibt 4.000.000+48.000.000 bytes ≈49,59 MiB ohne palette/indices/materials/padding. Keine Aussage über tatsächliche slots/VRAM.

Scheduler: getrennte Mesh/Skeleton/Palette/Clip/IK/Update/Event LOD. Importance, visibility/coverage, age, transition, measured cost, hysteresis und starvation prevention. Local FP höchste visuelle Priorität, headless gameplay pose unabhängig davon. Offscreen keine volle Deformation, bei Resume absolute sample time statt alter lokaler Clip-Zeit. Actor Jobs mit immutable input snapshots, lease, individual context, per-worker scratch, dirty subtree evaluation nach Benchmark, dependency fence, single owner publish. Core/PHY/SRV gemeinsamer Scheduler; kein eigener unkoordinierter Pool. Hot TRS, parent indices, contexts, weights getrennt von cold names/metadata/provenance.

### 🕰️ ANM-09 · Gameplay / Network Pose

ANM liefert reduced Gameplay Joint Set, closure und deterministic fixed-tick sampler. NET besitzt validated fractional time, history/life/generation, authoritative hitbox integration; PHY shapes/filters/query. SRV steuert tick und World owner. Render pose enthält optionale kosmetische IK, fingers/cloth, GPU/LOD; sie verändert niemals den autoritativen Zustand. Headless CPU sample darf keine Vulkan/SDL/UI/render mesh Abhängigkeit benötigen. `CharacterPresentationSample` enthält sampleTime, generation, root, motion, stance, graph/clip phase, action state und event identities. Gemeinsame NET-197 Timeline für Root, Pose und Equipment; kein eigener Buffer. Respawn/teleport/revision als Discontinuity, offscreen resume aus absolute time. Headless/visual LOD bei identischem Tick/Manifest/Collider revision gegen definierte Gameplay Shape-Oracles vergleichen.

### 🔬 ANM-11 · R&D und Modulgrenzen

Zuerst klassischer Graph/Assets; Inertialization über aktuelle Pose und Änderungsraten, stride/orientation/motion/distance warping innerhalb bestätigter Kontakte; danach optionale Motion Matching Database (pose/trajectory/foot-contact/velocity features, gewichtete Distanz + continuity penalty). Suchresultat stellt Bewegung dar, steuert sie nicht. Dedicated traversal graph bleibt. Full-body IK, DQ skinning nur für kompatible Scale, Morph Targets, Facial/Cloth/Secondary Motion/Ragdoll als getrennte Research-Kandidaten nach Asset-/PHY/RND-Verträgen; keine voreilige Freigabe.

Vorgeschlagene Modulgrenzen unter engine/src/animation: core (Skeleton/PoseBuffer/GlobalPoseEvaluator), assets (AnimationAsset/ClipLibrary/RigDefinition/Mapping), sampling (NativeSampler/Context), graph (Compiler/Instance/States/BlendSpace/Transition), blending (Mask/Additive/Sync), rig (Limb/Aim/Foot/Twist/Limits/ConstraintGraph), attachments (Socket/Grip/Resolver), retargeting (Map/Transfer), runtime (AnimatorInstance/Scheduler/Events/GameplayPose), bestehendes ozz. Öffentliche Header und Novacore::Engine-Fassade kompatibel halten. Nur tatsächliche Verantwortlichkeiten extrahieren, keine leeren Module. Details und Abnahmen in kanonischen Tasks.

---

### 🔗 Arbeitspakete (native Links; Details in Roadmap)

↳ [ENG · P0 · ANM-00 · ANM-P04a · Animation Asset-, Pose- und Backend-Baseline erfassen](../tasks/ANM.md#eng-7bd2cb4b)
Neuer ANM-Arbeitsauftrag; Status geplant, technische Details und Abnahme im nativen Task.

↳ [ENG · P0 · ANM-01 · ANM-P01b · Skinning Transformräume und Normal-/Tangent-Vertrag absichern](../tasks/ANM.md#eng-6e9c8ae3)
Neuer ANM-Arbeitsauftrag; Status geplant, technische Details und Abnahme im nativen Task.

↳ [ENG · P0 · ANM-01 · ANM-P01c · Cubic-Spline-Treue und segmentbezogene Clip Validation herstellen](../tasks/ANM.md#eng-34915099)
Neuer ANM-Arbeitsauftrag; Status geplant, technische Details und Abnahme im nativen Task.

↳ [ENG · P0 · ANM-01 · ANM-P01d · Native Pose-Auswertung transaktional und revisionssicher machen](../tasks/ANM.md#eng-dcb03efd)
Neuer ANM-Arbeitsauftrag; Status geplant, technische Details und Abnahme im nativen Task.

↳ [ENG · P0 · ANM-02 · ANM-P03a · Versioniertes Skeleton-/RigDefinition-Schema und semantische IDs definieren](../tasks/ANM.md#eng-baeefb6c)
Neuer ANM-Arbeitsauftrag; Status geplant, technische Details und Abnahme im nativen Task.

↳ [ENG · P1 · ANM-02 · ANM-P03b · Pose Hierarchy von Deformation Palette und Skin Mapping trennen](../tasks/ANM.md#eng-80253252)
Neuer ANM-Arbeitsauftrag; Status geplant, technische Details und Abnahme im nativen Task.

↳ [ENG · P1 · ANM-03 · ANM-P04b · Immutable AnimationAsset und per-Actor Sampling/Pose State implementieren](../tasks/ANM.md#eng-298a29e9)
Neuer ANM-Arbeitsauftrag; Status geplant, technische Details und Abnahme im nativen Task.

↳ [ENG · P1 · ANM-03 · ANM-P04c · Native/Ozz-Sampling-Fassade und Qualitätsbenchmark integrieren](../tasks/ANM.md#eng-339c1330)
Neuer ANM-Arbeitsauftrag; Status geplant, technische Details und Abnahme im nativen Task.

↳ [ENG · P0 · ANM-04 · ANM-P02a · Interruptible Crossfade vom aktuellen Pose-Zustand entwickeln](../tasks/ANM.md#eng-23d9f9cf)
Neuer ANM-Arbeitsauftrag; Status geplant, technische Details und Abnahme im nativen Task.

↳ [ENG · P1 · ANM-04 · ANM-P05a · Typisierten Animation Graph mit State Machine und Pose Cache entwickeln](../tasks/ANM.md#eng-7a8e7934)
Neuer ANM-Arbeitsauftrag; Status geplant, technische Details und Abnahme im nativen Task.

↳ [ENG · P1 · ANM-04 · ANM-P05b · Override/Additive Layers, Sync Groups und Joint Masks kompilieren](../tasks/ANM.md#eng-432dd483)
Neuer ANM-Arbeitsauftrag; Status geplant, technische Details und Abnahme im nativen Task.

↳ [ENG · P1 · ANM-05 · ANM-P05d · 1D/2D Locomotion Blend Spaces und Phase-Sync entwickeln](../tasks/ANM.md#eng-fc48d878)
Neuer ANM-Arbeitsauftrag; Status geplant, technische Details und Abnahme im nativen Task.

↳ [ENG · P0 · ANM-06 · ANM-P06a · Generischen Limb-/Aim-Constraint-Vertrag auf bestehender IK aufbauen](../tasks/ANM.md#eng-78637942)
Neuer ANM-Arbeitsauftrag; Status geplant, technische Details und Abnahme im nativen Task.

↳ [ENG · P1 · ANM-06 · ANM-P06d · Foot Contact, Pelvis Compensation und Support-relative IK entwickeln](../tasks/ANM.md#eng-a76ecc1a)
Neuer ANM-Arbeitsauftrag; Status geplant, technische Details und Abnahme im nativen Task.

↳ [ENG · P1 · ANM-07 · ANM-P07a · GripProfile zu versioniertem Attachment-/Constraint-Asset erweitern](../tasks/ANM.md#eng-7f64a097)
Neuer ANM-Arbeitsauftrag; Status geplant, technische Details und Abnahme im nativen Task.

↳ [ENG · P1 · ANM-08 · ANM-P08a · Skinned PoseRevision, Palette Mapping und GPU-Fallback-Consumer härten](../tasks/ANM.md#eng-40870f5e)
Neuer ANM-Arbeitsauftrag; Status geplant, technische Details und Abnahme im nativen Task.

↳ [ENG · P1 · ANM-08 · ANM-P08b · Pose Scratch, vorbereitete Indices und Dirty Subtree Evaluation benchmarken](../tasks/ANM.md#eng-2dd29127)
Neuer ANM-Arbeitsauftrag; Status geplant, technische Details und Abnahme im nativen Task.

↳ [ENG · P1 · ANM-08 · ANM-P08c · Animation LOD und budgetierten Actor-Scheduler definieren](../tasks/ANM.md#eng-7a32ba31)
Neuer ANM-Arbeitsauftrag; Status geplant, technische Details und Abnahme im nativen Task.

↳ [ENG · P1 · ANM-08 · ANM-P08d · Actor-basierte Animation Jobs an gemeinsamen Core-Scheduler anbinden](../tasks/ANM.md#eng-57ac8d86)
Neuer ANM-Arbeitsauftrag; Status geplant, technische Details und Abnahme im nativen Task.

↳ [ENG · P1 · ANM-09 · ANM-P09a · Reduzierten Headless Gameplay-Pose-Compiler und Sampler bereitstellen](../tasks/ANM.md#eng-082833bf)
Neuer ANM-Arbeitsauftrag; Status geplant, technische Details und Abnahme im nativen Task.

↳ [ENG · P1 · ANM-10 · ANM-P10c · Offline Retargeting Map und Reference-Pose-Transfer entwickeln](../tasks/ANM.md#eng-b52d4ecf)
Neuer ANM-Arbeitsauftrag; Status geplant, technische Details und Abnahme im nativen Task.

↳ [ENG · P2 · ANM-11 · ANM-P10f · Stride-/Orientation-/Motion-Warping und Inertialization als bounded Pilot prüfen](../tasks/ANM.md#eng-22362125)
Neuer ANM-Arbeitsauftrag; Status geplant, technische Details und Abnahme im nativen Task.

↳ [ENG · P2 · ANM-11 · ANM-P10g · Motion Matching und weitere Rig-Technologien als getrennte Research-Kandidaten evaluieren](../tasks/ANM.md#eng-18b81164)
Neuer ANM-Arbeitsauftrag; Status geplant, technische Details und Abnahme im nativen Task.

↳ [ENG · P0 · ANM-12 · ANM-P01f · Animation-/Rigging-Contract und SDK-/GPU-Acceptance abnehmen](../tasks/ANM.md#eng-d251e29a)
Neuer ANM-Arbeitsauftrag; Status geplant, technische Details und Abnahme im nativen Task.

↳ [ENG · P0 · RND-01 · GPU-Allokation, Speicherbudget und Retirement vereinheitlichen](../tasks/RND.md#eng-7a184f4b)
Gemeinsame kanonische Aufgabe; ANM ergänzt ausschließlich seinen Consumer-Vertrag.

↳ [ENG · P0 · RND-02 · Mesh- und Textur-Uploads asynchron batchen](../tasks/RND.md#eng-484037e2)
Gemeinsame kanonische Aufgabe; ANM ergänzt ausschließlich seinen Consumer-Vertrag.

↳ [ENG · P1 · RND-03 · Hi-Z Occlusion und fehlerbasierte LODs erweitern](../tasks/RND.md#eng-60779bce)
Gemeinsame kanonische Aufgabe; ANM ergänzt ausschließlich seinen Consumer-Vertrag.

↳ [ENG · P1 · RND-05 · Motion Vectors, AA und Upscaling-Vertrag implementieren](../tasks/RND.md#eng-93094eac)
Gemeinsame kanonische Aufgabe; ANM ergänzt ausschließlich seinen Consumer-Vertrag.

↳ [ENG · P1 · RND-06 · First-/Third-Person Rendering und Skinning-Presentation optimieren](../tasks/RND.md#eng-f7ba1998)
Gemeinsame kanonische Aufgabe; ANM ergänzt ausschließlich seinen Consumer-Vertrag.

↳ [ENG · P0 · AST-01 · AST-P01 · Node-Normalen und Transformketten korrigieren](../tasks/AST.md#eng-b5676c68)
Gemeinsame kanonische Aufgabe; ANM ergänzt ausschließlich seinen Consumer-Vertrag.

↳ [ENG · P0 · AST-01 · glTF Capability-Matrix und unterstützte Datenpfade definieren](../tasks/AST.md#eng-3d81b39d)
Gemeinsame kanonische Aufgabe; ANM ergänzt ausschließlich seinen Consumer-Vertrag.

↳ [ENG · P0 · AST-03 · GUID, Revision und atomare Registry-Mounts einführen](../tasks/AST.md#eng-73a3d481)
Gemeinsame kanonische Aufgabe; ANM ergänzt ausschließlich seinen Consumer-Vertrag.

↳ [ENG · P0 · AST-04 · Bestehende Cooker in versionierte Rezepte und Build Graph integrieren](../tasks/AST.md#eng-d5bcdb3e)
Gemeinsame kanonische Aufgabe; ANM ergänzt ausschließlich seinen Consumer-Vertrag.

↳ [ENG · P0 · AST-05 · Geometry Cooker: LOD, Vertex Packing und Baking-Verträge ausbauen](../tasks/AST.md#eng-06a81c27)
Gemeinsame kanonische Aufgabe; ANM ergänzt ausschließlich seinen Consumer-Vertrag.

↳ [ENG · P1 · AST-05 · Skeleton-/Animation-Assets separat cooken und Kompression prüfen](../tasks/AST.md#eng-5060b20d)
Gemeinsame kanonische Aufgabe; ANM ergänzt ausschließlich seinen Consumer-Vertrag.

↳ [ENG · P0 · AST-06 · Versionierte Asset-Packages und Client-/Server-Closure pilotieren](../tasks/AST.md#eng-adb82a30)
Gemeinsame kanonische Aufgabe; ANM ergänzt ausschließlich seinen Consumer-Vertrag.

↳ [ENG · P0 · AST-07 · Typisierte Asset Handles, Revisionen und CPU-Leases entwickeln](../tasks/AST.md#eng-dd651d0b)
Gemeinsame kanonische Aufgabe; ANM ergänzt ausschließlich seinen Consumer-Vertrag.

↳ [ENG · P1 · AST-07 · Transaktionalen Reimport und Hot Reload mit Revision Swap entwickeln](../tasks/AST.md#eng-b3510e93)
Gemeinsame kanonische Aufgabe; ANM ergänzt ausschließlich seinen Consumer-Vertrag.

↳ [ENG · P0 · PHY-03 · Gemeinsame Ray-/Shape-/Overlap-Query-API mit Filter und Fehlerstatus schneiden](../tasks/PHY.md#eng-d7a18692)
Gemeinsame kanonische Aufgabe; ANM ergänzt ausschließlich seinen Consumer-Vertrag.

↳ [ENG · P0 · PHY-05 · Moving-/Rotating-Support mit Start-/Target-Pose und lokalen Anchors](../tasks/PHY.md#eng-e4f9a8ba)
Gemeinsame kanonische Aufgabe; ANM ergänzt ausschließlich seinen Consumer-Vertrag.

↳ [ENG · P1 · PHY-09 · Historischen Hitbox-Asset-/Physics-Pose-Vertrag vorbereiten](../tasks/PHY.md#eng-87e1a6ed)
Gemeinsame kanonische Aufgabe; ANM ergänzt ausschließlich seinen Consumer-Vertrag.

↳ [ENG · P1 · MOV-06 · Typisierte Traversal Candidates, Motion Curves und sichere Entry/Exit Contracts entwickeln](../tasks/MOV.md#eng-4df24cd6)
Gemeinsame kanonische Aufgabe; ANM ergänzt ausschließlich seinen Consumer-Vertrag.

↳ [NEM · P0 · MOV-08 · MOV-P09a · Predicted Aim und High-frequency Presentation Look trennen](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/MOV.md#nem-62b6d493)
Gemeinsame kanonische Aufgabe; ANM ergänzt ausschließlich seinen Consumer-Vertrag.

↳ [ENG · P1 · MOV-09 · Movement Events, Presentation Dedup und Animation-/Audio-Vertrag definieren](../tasks/MOV.md#eng-fc60e4e4)
Gemeinsame kanonische Aufgabe; ANM ergänzt ausschließlich seinen Consumer-Vertrag.

↳ [NEM · P1 · NET-06 · NET-P06b · Remote Root, Animation und Equipment auf eine Timeline bringen](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/NET.md#nem-1a21371b)
Gemeinsame kanonische Aufgabe; ANM ergänzt ausschließlich seinen Consumer-Vertrag.

↳ [NEM · P1 · NET-10 · NET-P09 · Gameplay-Hitbox-Rig/Gameplay-Pose als Match-Consumer integrieren](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/NET.md#nem-62c563a0)
Gemeinsame kanonische Aufgabe; ANM ergänzt ausschließlich seinen Consumer-Vertrag.

↳ [ENG · P1 · SRV-05 · SRV-P05a · Engine Target-Abhängigkeiten und Server-only Build-Grenzen schneiden](../tasks/SRV.md#eng-3e317ec3)
Gemeinsame kanonische Aufgabe; ANM ergänzt ausschließlich seinen Consumer-Vertrag.

↳ [ENG · P1 · SRV-07 · SRV-P08b · Single-writer Server Job- und Snapshot-Publish-Vertrag evaluieren](../tasks/SRV.md#eng-fede2200)
Gemeinsame kanonische Aufgabe; ANM ergänzt ausschließlich seinen Consumer-Vertrag.

**Quellen:**
- [engine/src/animation/AnimationRuntime.cpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/animation/AnimationRuntime.cpp)
- [engine/src/animation/AnimationClip.cpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/animation/AnimationClip.cpp)
- [engine/src/animation/Skeleton.cpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/animation/Skeleton.cpp)
- [tests/ozz_animation_tests.cpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tests/ozz_animation_tests.cpp)
- [engine/src/assets/GltfAnimationBridge.cpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/assets/GltfAnimationBridge.cpp)
- [shaders/vulkan/skin_mesh.comp](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/shaders/vulkan/skin_mesh.comp)
- [engine/src/animation/AnimationTypes.cpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/animation/AnimationTypes.cpp)
- [engine/src/render/GpuSkinningData.hpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/render/GpuSkinningData.hpp)
- [engine/include/novacore/assets/GltfDocument.hpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/include/novacore/assets/GltfDocument.hpp)
- [engine/src/animation/ozz/CompressedAnimation.cpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/animation/ozz/CompressedAnimation.cpp)
- [engine/include/novacore/animation/Skeleton.hpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/include/novacore/animation/Skeleton.hpp)
- [game/src/player/PlayerSkeletalAnimator.cpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/player/PlayerSkeletalAnimator.cpp)
- [game/src/player/PlayerHandConstraints.cpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/player/PlayerHandConstraints.cpp)
- [game/src/player/ProjectHandConstraints.cpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/player/ProjectHandConstraints.cpp)
- [game/include/nemisis/player/PlayerSkeletalAnimator.hpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/include/nemisis/player/PlayerSkeletalAnimator.hpp)
- [engine/include/novacore/animation/CompressedAnimation.hpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/include/novacore/animation/CompressedAnimation.hpp)
- [engine/src/animation/ozz/OzzPoseEvaluator.cpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/animation/ozz/OzzPoseEvaluator.cpp)
- [engine/src/animation/ozz/InverseKinematics.cpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/animation/ozz/InverseKinematics.cpp)
- [cmake/OzzAnimation.cmake](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/cmake/OzzAnimation.cmake)
- [game/src/player/PlayerAnimation.cpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/player/PlayerAnimation.cpp)
- [docs/recovery/PHASE5_M4_ARMED_IDLE.md](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/docs/recovery/PHASE5_M4_ARMED_IDLE.md)
- [engine/src/animation/GripProfile.cpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/animation/GripProfile.cpp)
- [engine/include/novacore/animation/GripProfile.hpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/include/novacore/animation/GripProfile.hpp)
- [tools/world_editor/workspaces/character/CharacterGrip.cpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/workspaces/character/CharacterGrip.cpp)
- [game/src/dev/DevRangeRenderScene.cpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/dev/DevRangeRenderScene.cpp)
- [engine/src/render/vulkan/resources/mesh/GpuMeshSkinningResources.cpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/render/vulkan/resources/mesh/GpuMeshSkinningResources.cpp)
- [engine/src/render/vulkan/passes/compute/SkinningPass.cpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/render/vulkan/passes/compute/SkinningPass.cpp)
- [engine/src/render/vulkan/pipelines/SkinningPipeline.cpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/render/vulkan/pipelines/SkinningPipeline.cpp)
- [engine/include/novacore/render/Renderer.hpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/include/novacore/render/Renderer.hpp)
- [game/src/GameApp.cpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/GameApp.cpp)
- [game/include/nemisis/net/RemotePoseCadence.hpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/include/nemisis/net/RemotePoseCadence.hpp)
- [game/src/net/GameAppMatch.cpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/net/GameAppMatch.cpp)
- [tools/assets/author_project_rifle_ready.py](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/tools/assets/author_project_rifle_ready.py)
- [tools/assets/cook_project_fps_candidate.py](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/tools/assets/cook_project_fps_candidate.py)
- [tests/vulkan_skinning_parity_tests.cpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tests/vulkan_skinning_parity_tests.cpp)
- [tools/world_editor/CMakeLists.txt](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/CMakeLists.txt)
- [docs/recovery/ASSET_COORDINATE_CONTRACT.md](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/docs/recovery/ASSET_COORDINATE_CONTRACT.md)
- [CMakeLists.txt](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/CMakeLists.txt)
- [engine/src/animation/CMakeLists.txt](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/animation/CMakeLists.txt)

**ANM Keywords:** `animation` · `rigging` · `ANM` · `ozz` · `skinning` · `pose` · `constraints` · `studio` · `QA`

---

---

<a name="kapitel-38"></a>

## 🎮 Bereich 08 · Advanced Gameplay Framework

**Stand: Analyse 06.12.2026, Planung offen.** Audit 06.12.2026 · Novacore `b1d639714f68d0d472e1cf8e9c56786522a390ef` · Nemisis `2abcee7e51987c221c7bb60c9b6f2874d54ce116` · Game-Consumer-Pin `4957f2de14a10a8a49c74bc18d77e3904e5375bf` (aus bisherigen Pin-Prüfungen; Engine main ≠ Consumer).

- **Neue Tasks in Novacore** · 20
- **GPL gesamt** · 47 Tasks · 20 Befunde · 30 Regressionen
- **Neue GPL-Tasks erledigt** · 0/47 · Status-Momentaufnahme

- **GPL · neue Tasks Novacore (0/20)** · 0 %

**Keine neuen Builds, Gameplay-Replays, Performance-/WAN-/Owner-Abnahmen.** Bestehende Nachweise und Status bleiben erhalten.

<a name="kapitel-39"></a>

## 🧱 GPL · Wiederverwendbare Gameplay Runtime

**Zielarchitektur** **Neue Verträge offen**

**Ist:** Engine-CMake bindet Core, ECS, Platform, IO, Assets, World, Animation, Render, Physics, Net und Sandbox ein; `engine/src/gameplay/CMakeLists.txt` fehlt am geprüften Pfad. ECS besitzt generative EntityId und typisierte Component Stores, aktuell Hash Maps. Nemisis besitzt echte Health-, Equipment-, Movement- und Match-Simulation. Die Engine liefert generische Verträge, das Spiel seine konkreten Regeln. Kein vollständiger GAS-/Actor-/ECS-Rewrite. Das fehlende Subsystem ist ein Scope-Befund, kein fehlgeschlagener Test.

### Definition · Instance · System

- **Definition** · Immutable, versioniert, von AST aufgelöst; stabile DefinitionId und SchemaVersion.
- **Instance** · Mutable, Entity/Life/Item/Effect/Action-Identität, validierte Resource-/Owner-Daten.
- **System** · Kontrollierte, wiederverwendbare Operationen, eindeutige Authority und Commit-Phase.

Ein CharacterArchetype referenziert Attribute, Movement Profile, Ability Set, Inventory Rules, Equipment Slots, ANM Rig, Gameplay Hitbox Rig und Presentation Profile. CharacterInstance besitzt Owner/Life, Movement-, Attribute-, Ability-, Item- und Tag-State. AST übernimmt die allgemeine Asset Registry, Cooking, Dependency Closure und Leases; GPL liefert Domänenvalidierung/Compiler und Runtime-Semantik. Stable IDs werden einmal in kompakte Indices kompiliert. Keine String-Suche in jedem Tick, kein öffentliches Pointer-Lifetime-Versprechen über Reloads hinweg.

### Shared GameplayTickContext und Lifecycle

`GameplayTickContext` (Ziel) umfasst simulationTick, fixedDeltaSeconds, MatchEpoch, ManifestId, Authority und EventSink. Der Core-/SRV-Owner mutiert den State; Gameplay-Systeme haben definierte Inputs/Outputs. ECS- und Duelist-Adapter bleiben möglich. Nicht jeder Datencontainer muss sofort ECS werden.

- **Session/Player Match State** · Lebensdauer des Roster und Score, SRV bleibt Owner.
- **Controller/Possession** · Human, Bot, Spectator; konkrete Character-Life referenzieren.
- **Character Life** · Generational Entity, bestätigter Spawn Candidate und Initialzustand.
- **Invalidation** · Alte Life-/Action-/Effect-Identitäten und Pending Inputs kontrolliert verwerfen.
- **Publication** · Atomare neue Life, NET/ANM/UI lesen bestätigte Revision.

Alive, Spawning, Eliminated, Respawning und Spectating haben explizite Action Permissions. Bewusste Trainingsausnahmen bleiben Mode-Policy. PHY/SRV besitzen Spawn-Candidate- und Clearance-Validierung; GPL initialisiert erst nach gültigem Candidate. Respawn ersetzt nicht den gesamten Player-/Session-/Match-Score. Inventory-/Effect-Lifetime muss pro Definition festgelegt werden.

### Definition Validation und Publication

WeaponSystem heute: direkt U16-Cast, unbekannter Class-String fällt auf AssaultRifle, Duplicate-ID overwrite, Loader endet bei fehlender ID. ConfigRegistry ist Parser/File Watcher, kein semantischer GPL-Validator. Parsed Candidate zuerst vollständig auf Typ, finite Werte, Domain, Enum, Units, stabile IDs, required references, dependency cycles und kumulierte Byte-/Count-Budgets prüfen. Erst dann kompilierten Immutable Candidate an Tick Boundary veröffentlichen. Read-/Parse-/Semantic-Fehler dürfen letzte gültige Runtime Revision nicht unbrauchbar machen. Keine Live-Änderung eines laufenden Competitive-Manifests. AST-07 bleibt Owner des Revision-Swap.

### Tags und Conditions

Derived State (z. B. bestätigter MOV Support), Definition Tags, Granted Effect Tags, Temporary Action Tags und Match Rule Tags besitzen unterschiedliche Source-/Lifetime-Semantik. Tags aus State dürfen nicht unabhängige State Machines werden. Compile lesbarer hierarchischer Namen zu TagIdSet; All/Any/Forbidden und Parent-Matching explizit dokumentieren. Mehrere Quellen eines Tags dürfen nicht durch Entfernen einer Quelle versehentlich den gesamten Tag löschen.

### Attributes und Effects

Base, Current und Effective trennen; Attribute Definition führt Domain/Units/Bounds. Vorschlag für Modifier Aggregation: clamp((Base + Summe Add) × Produkt Multiply), Override mit eigener expliziter Priority/Tie-Break. Stable Source IDs, deterministische Reihenfolge, bounded Stacks. Health zunächst als Consumer der bestehenden PlayerHealth-Funktionen; Shield/Energy sind optionale Forschung, keine beschlossenen Nemisis-Features.

- **Instant** · Einmalige Änderung eines gültigen Attributs.
- **Duration / Persistent** · Modifier mit expliziter Source-/Lifetime.
- **Periodic** · NextExecutionTick und Expiry, keine Render-Zeit.
- **Conditional** · Nur bei bestätigten Conditions.
- **Stacking** · Unique, Refresh, bounded Stack, Independent, Replace oder Strongest als definierte Policy.

ActiveEffect führt DefinitionRevision, Owner/Life, Source, StartTick, NextTick, ExpiryTick und Stack-ID. Abgelaufene Effects/Tags sauber entfernen; ungültiger Request ist nicht gleich gültiger No-op. Heal getrennt von negativer Damage-Operation. Game Mode entscheidet Regeneration/weitere Ressourcen. Movement Modifier konsumiert ausschließlich validierten MOV-Vertrag. Keine neue Capsule-/Collision-Logik.

### Ability Lifecycle und Action Arbitration

- **Granted** · Character besitzt die Ability.
- **Requested** · Eindeutige Intent-/Activation-ID.
- **Validating** · Owner/Life, Tags, Conditions, Ressourcen, Cooldown, gültiges Ziel.
- **Committed** · Atomarer akzeptierter Cost/Charge- und Activation-Commit.
- **Active** · Bestehende typisierte MOV/Gameplay-Operationen ausführen.
- **Completed / Cancelled** · Expliziter Grund; bestätigte Result Events.
- **Cooldown / Ready** · SRV Tick-Zeitbasis; keine unabhängige Clock.

AbilityDefinition: stable ID, Conditions, optional Cost/Charges, Duration/Cooldown und Execution/Cancellation Policy. AbilityInstance: Owner, Life, ActivationId, Phase, StartTick/Deadline, Charges. Reject Reasons: invalid owner/life, missing ability, blocked state, cooldown, resource, target, incompatible action. Action Channels Locomotion, Traversal, Equipment, Interaction und Life; exklusiv nur bei definierter Policy. Pause/Cancel/Continue und simultane Requests deterministisch abhandeln. Keine zusätzlichen Bewegungsverbote. MOV owns Velocity, Momentum, Support, Collision und tatsächlichen Ability-Motor; GPL owns generische Aktivierung, Kosten und Lifecycle.

### Item/Inventory/Interaction

ItemDefinition enthält Typ, erlaubte Slots, Gameplay Components, Granted Abilities, Modifier und ANM/AST-Bindings. ItemInstance besitzt eigene ID, Owner, Location, DefinitionLease, Ressourcen, Action State und Attachment Set. Zwei Instanzen derselben Definition sind unabhängige States. Slot-basierter erster Slice (kein großes Grid Inventory). Grant/Transfer/Equip/Remove jeweils atomar; Source/Target Owner, Life, Capacity und Compatibility vor Commit prüfen. Bei Konkurrenz genau eine gültige Mutation. Unerschöpfliche Trainingsstation bleibt ausdrücklich andere Operation als Transfer eines vorhandenen Items.

Attachment Compatibility nutzt SlotId, required/forbidden HostTags, Exklusivgruppen und referenzierten RigSocket (ANM). Effective Definition Cache Key aus Base-, Attachment- und relevanten Attribute-Revisions; bei unveränderten Daten kein Rebuild. UI zeigt configured/effective/simulated getrennt. Keine Änderungen der Spielbalance ohne Owner-Entscheidung.

InteractionDefinition führt Conditions, Range-/Visibility-Policy, Duration und Execution. PHY liefert Kandidaten, Filter und Query Status; Prompt ist read-only; Request wird mit aktueller Authority/Life/Target/Capacity geprüft. Commit atomar, Result Event. Gameplay Entity Factory resolved AST/WORLD-Archetype, validiert required Components und registriert Simulation/Physics/Interaction transaktional. WORLD besitzt Persistenz und Scene-/Prefab-Technologie; GPL besitzt Gameplay Component Semantik. Kein eigener räumlicher Index.

### Events, Simulation und Replication

GPL verwendet die bestehenden MOV/NET Event-IDs und dedup contracts, erweitert sie um ItemInstance, Action und Effect Context. Typisierte Result-Payloads statt unstrukturierter Feedback-Strings. Source, Owner, Target, MatchEpoch, Life, Tick, Sequence und Revision müssen eindeutig sein. Predicted/Confirmed/Corrected/Cancelled/Presented werden getrennt. Ein autoritativer Commit, mehrere read-only Consumer. Gameplay-Folgeeffekte für definierte Phase einplanen; keine reentranten Callback-Mutationen.

- **01 · Tick Boundary** · Immutable Eingaben, revisions und Clock aus SRV.
- **02 · Life** · Gültige Init/Respawn, Owner und Permissions.
- **03 · Intent / Arbitration** · Akzeptierte Actions, definierte Priorität.
- **04 · MOV / PHY** · Bestätigte Bewegung und Query Context.
- **05 · Gameplay Actions** · Bestehende Operationen ausführen.
- **06 · Query / Evaluation** · PHY/NET Ergebnisse, keine World Mutation während read-only Queries.
- **07 · Effect / Inventory Commit** · Validierte, deterministische Resultate.
- **08 · Match Rules / Publish** · Score, Outcome, immutable State und Event Batch.

Das ist ein Ziel-Systemgraph; genaue Reihenfolge gemeinsam mit SRV-03 und NET-10 festlegen. Pro Feld Authority, Prediction, Replication, History und cosmetic-only klassifizieren. NET behält Codec/Baseline/Transport; GPL liefert Schemas und Manifest Closure. Owner State vollständig für Replay; Remote State nur relevante Daten. Engine Events und State Hash müssen in bestehende Replay-/Diagnostics-Technologie integrierbar sein.

### Performance und modulare Grenzen

Zielbereiche `engine/src/gameplay/{core,character,attributes,abilities,effects,inventory,equipment,interaction,rules,events,diagnostics}` sind Vorschläge, keine bestehenden Files. Jede Extraktion erhält echten Consumer und Regressionstest, keine leeren Module. Runtime möglichst renderfrei; Core stellt Job/Allocator/Systemgraph, SRV Single Writer bereit. Keine zweite Clock, keine zweite Registry, kein zweiter ECS.

- **Gameplay Policy P99** · ≤ 1,2 ms je 6v6-Server-Tick · Planungsbudget
- **Unveränderte Effective Definition** · kein unnötiger Rebuild · Ziel
- **Invalid Ownership / doppelte Commits** · 0 in definierten Invariant Tests · Ziel

Tatsächliche CPU-Zeit, P50/P95/P99/max, Allocation Count, Queue-/Memory High Water und Cache-Hit/Invalidation messen. Kein vorhandener GPL-Performance-Nachweis. Zeitbudgets aus SRV nicht als gemessene Gesamt-P99 summieren. Active Effects bei State-/Expiry-/NextTick-Änderung verarbeiten, zunächst einfache bounded Struktur, erst nach Profiling komplizierter Scheduler.

---

<a name="kapitel-40"></a>

## 🧩 Native GPL-Arbeitspakete

Die kanonischen Tasks enthalten vollständige fünf Umsetzungsschritte, Quellen, Dependencies und Abnahmen. Die kurzen Anzeigen verweisen auf dieselben IDs.

### GPL-01 · Correctness Foundation

↳ [ENG · P0 · GPL-01 · GPL-P02b · Semantisch transaktionalen Gameplay-Reload an AST/Core anbinden](../tasks/GPL.md#eng-916b29a5)
ConfigRegistry hält parse-valid Document, bei Parse-/Read-Fehler loaded=false; WeaponSystem löscht Registry vor semantischer Validierung. **Abnahme:** GPL-T03/T26: letzte gültige Revision bleibt verfügbar; keine Teilpublikation.

### GPL-02 · Gameplay Definitions

↳ [ENG · P0 · GPL-02 · GPL-P02d · Typisierte Gameplay Definition Schemas und AST-Handles definieren](../tasks/GPL.md#eng-edcdf338)
Novacore CMake enthält kein separates gameplay-Subsystem; AST Registry/Leases bereits geplant. WeaponDefinition ist ein brauchbarer erster Consumer. **Abnahme:** GPL-T02/T03/T04/T26; immutable, rendererfreie Gameplay Definition Sets.

↳ [ENG · P1 · GPL-02 · GPL-P05a · Gameplay Tags und Conditions mit eindeutiger Source-Ownership entwickeln](../tasks/GPL.md#eng-19c1e39a)
MovementTechState und PlayerMovementState enthalten typisierte Flags; allgemeine Tags wurden nicht nachgewiesen. **Abnahme:** GPL-T18/T20; Conditions reproduzierbar, Tags widersprechen bestätigtem State nicht.

### GPL-03 · Character Framework

↳ [ENG · P0 · GPL-03 · GPL-P01b · Schmalen GameplayTickContext und gemeinsame System-Ports definieren](../tasks/GPL.md#eng-fa7adce2)
Lokale ECS Components und Duelist besitzen gemeinsame State-Typen, aber getrennte Integrationsphasen; SRV Single Writer ist geplant. **Abnahme:** GPL-T01/T30; gemeinsame Simulationsfunktionen, keine zweite World/Clock.

↳ [ENG · P0 · GPL-03 · GPL-P03c · Character-Archetype, Possession und Life-Generation-Vertrag schneiden](../tasks/GPL.md#eng-8652600d)
PlayerIdentity, LocalPlayer, Duelist.spawnTick und Match-Roster sind getrennte vorhandene Daten. ECS EntityId ist generational. **Abnahme:** GPL-T15; keine Mutation alter Life, kein eigener Spawn-Geometrie-Solver.

### GPL-04 · Attributes & Effects

↳ [ENG · P1 · GPL-04 · GPL-P05b · Attribute Set und deterministische Modifier-Aggregation entwickeln](../tasks/GPL.md#eng-03908cbf)
PlayerHealthComponent hat Health, MaxHealth und eliminated; AttachmentModifier bietet additive/multiplikative Werte. **Abnahme:** GPL-T16/T17; deterministische, nachvollziehbare Attributwerte.

↳ [ENG · P1 · GPL-04 · GPL-P05c · Bounded Gameplay Effects, Lifetime und Stacking implementieren](../tasks/GPL.md#eng-b4d49799)
Training-Regen und Modifier sind bereits konkrete Spezialfälle; kein allgemeiner Active Effect Store nachgewiesen. **Abnahme:** GPL-T17/T29; keine unbegrenzten Effect-/Timer-Listen.

### GPL-05 · Ability Framework

↳ [ENG · P1 · GPL-05 · GPL-P06a · Allgemeinen Ability Lifecycle mit validierten Activation Results entwickeln](../tasks/GPL.md#eng-d645a23c)
MOV besitzt bereits konkrete Dash-/HoloStep-/Wallrun-/Mantle-State und Intent Resolver. Kein allgemeiner Ability Lifecycle nachgewiesen. **Abnahme:** GPL-T18/T19; Aktivierung genau einmal, keine unzulässigen Ressourcenänderungen.

↳ [ENG · P1 · GPL-05 · GPL-P06b · Deterministische Action Arbitration und Channel-Policies definieren](../tasks/GPL.md#eng-0f15489b)
MatchArena simuliert zuerst Movement, danach Equipment; sprint aus Input, airborne aus Mode. Kein allgemeiner Konfliktresolver. **Abnahme:** GPL-T20; Owner-Policy für erlaubte Kombinationen dokumentiert.

### GPL-06 · Inventory & Equipment

↳ [ENG · P0 · GPL-06 · GPL-P04c · Individuelle Item Instance IDs und Ownership-State definieren](../tasks/GPL.md#eng-e84dfc0f)
equipWeapon sucht holstered state anhand Definition ID; gleiche Definition kann nicht als unabhängige Instanz adressiert werden. **Abnahme:** GPL-T09/T10; eindeutige Item-Identität und Lifetime.

↳ [ENG · P1 · GPL-06 · GPL-P07a · Slot-basiertes Inventory und atomare Transfers entwickeln](../tasks/GPL.md#eng-742dcdfb)
PlayerLoadoutComponent hält Definition ID und Vector holstered states; noch keine allgemeine Ownership-Transaktion. **Abnahme:** GPL-T10/T22/T29; genau ein Owner, keine unzulässigen Kopien.

↳ [ENG · P1 · GPL-06 · GPL-P07b · Attachment Compatibility und revisionsbasierte Effective Definition kompilieren](../tasks/GPL.md#eng-194c07da)
Attachment Builder kopiert Definition und kombiniert Modifier; lokale Sync baut Summary wiederholt auf. **Abnahme:** GPL-T06/T07/T08; unveränderte Definition wird nicht erneut kompiliert.

### GPL-07 · World Interaction

↳ [ENG · P1 · GPL-07 · GPL-P07e · Generische Interaction Definitions, Candidate- und Commit-Vertrag entwickeln](../tasks/GPL.md#eng-5f36529c)
Dev Range Pickup ist horizontale Distanzsuche und direkte Auswahl; PHY Query API und Trigger bereits geplant. **Abnahme:** GPL-T21/T22; kein eigener Collision Layer, keine Teilmutation.

↳ [ENG · P1 · GPL-07 · GPL-P07g · Gameplay Entity Factory und Prefab-Component-Vertrag vorbereiten](../tasks/GPL.md#eng-942bb6b5)
WorldDocument bietet Box, AssetReference, Marker, MeshInstance; Game-Adapter unterstützt genau einen Spawn Marker. **Abnahme:** GPL-T15/T21/T28; WORLD besitzt Serialisierung, GPL nur Gameplay-Semantik.

### GPL-08 · Gameplay Rules & Events

↳ [ENG · P1 · GPL-08 · GPL-P08a · Typisierte Gameplay Result Events und immutable Commit Batches definieren](../tasks/GPL.md#eng-d1c73144)
FireResult, DamageResult, MatchStepEvents und MovementTechCues sind spezialisierte Resultate; NET-Event-ID und MOV-Dedup bereits geplant. **Abnahme:** GPL-T24/T25/T29; ein autoritativer Commit, mehrere read-only Consumer.

↳ [ENG · P1 · GPL-08 · GPL-P08c · Game Mode Interface und explizite Team Identity schneiden](../tasks/GPL.md#eng-3b417de8)
MatchMode enthält Duel/TDM; Teamzuordnung aktuell slot%2. SRV-Roster und Lifecycle sind bereits geplant. **Abnahme:** GPL-T23/T24/T30; kein zweiter Match Host oder Lifecycle.

### GPL-09 · Prediction & Replication

↳ [ENG · P1 · GPL-09 · GPL-P09b · Gameplay Component Schemas auf gemeinsamer NET Registry definieren](../tasks/GPL.md#eng-af20ce34)
Match Codec ist auf zwei Equipment-Definitionen und feste Health/Respawn-Felder spezialisiert; NET Owner/Remote Schema existiert als Plan. **Abnahme:** GPL-T27; keine separate GPL Replication Runtime.

↳ [ENG · P1 · GPL-09 · GPL-P09d · Gameplay Runtime Hot Paths und bounded Ressourcenbudgets messen](../tasks/GPL.md#eng-5b452559)
String-/Map-Lookups und Effective Definition Rebuild; aktuelle Kosten nicht gemessen. **Abnahme:** GPL-T08/T29; belegte Ressourcenlimits und keine unnötigen Rebuilds.

### GPL-11 · Advanced Gameplay R&D

↳ [ENG · P2 · GPL-11 · GPL-P10e · Begrenzten typisierten Gameplay Graph Compiler als Pilot evaluieren](../tasks/GPL.md#eng-1350beb2)
Keine allgemeine Gameplay Graph Runtime nachgewiesen; MOV und ANM planen eigene spezialisierte Graphs. **Abnahme:** GPL-T18/T20/T28/T29; erst nach stabilen Runtime-Verträgen; kein universelles Scripting auf Vorrat.

### GPL-12 · Production Acceptance

↳ [ENG · P0 · GPL-12 · GPL-P01d · Gameplay Framework Contract und Headless SDK Acceptance abnehmen](../tasks/GPL.md#eng-16ac0c02)
Vorhandene Headless CI und SDK-Tests sind historische Nachweise; kein neuer GPL-Build durchgeführt. **Abnahme:** GPL-T01–30 relevante Engine-Contracts; keine Hardware-/Owner-Abnahme erfinden.

**Quellen:**
- [engine/src/core/ConfigRegistry.cpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/core/ConfigRegistry.cpp)
- [engine/include/novacore/core/ConfigRegistry.hpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/include/novacore/core/ConfigRegistry.hpp)
- [game/src/weapons/WeaponSystem.cpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/weapons/WeaponSystem.cpp)
- [CMakeLists.txt](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/CMakeLists.txt)
- [game/include/nemisis/weapons/WeaponTypes.hpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/include/nemisis/weapons/WeaponTypes.hpp)
- [game/include/nemisis/player/PlayerComponents.hpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/include/nemisis/player/PlayerComponents.hpp)
- [game/include/nemisis/movement/MovementTech.hpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/include/nemisis/movement/MovementTech.hpp)
- [game/include/nemisis/movement/MovementSystem.hpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/include/nemisis/movement/MovementSystem.hpp)
- [engine/include/novacore/ecs/World.hpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/include/novacore/ecs/World.hpp)
- [game/src/net/MatchSimulation.cpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/net/MatchSimulation.cpp)
- [game/include/nemisis/net/FacilityMatch.hpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/include/nemisis/net/FacilityMatch.hpp)
- [engine/src/ecs/World.cpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/ecs/World.cpp)
- [game/include/nemisis/weapons/WeaponAttachments.hpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/include/nemisis/weapons/WeaponAttachments.hpp)
- [game/src/dev/DevRangeSession.cpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/dev/DevRangeSession.cpp)
- [game/src/player/PlayerHealth.cpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/player/PlayerHealth.cpp)
- [game/src/net/MatchRules.cpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/net/MatchRules.cpp)
- [game/src/weapons/WeaponSimulation.cpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/weapons/WeaponSimulation.cpp)
- [game/include/nemisis/player/PlayerInputCommand.hpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/include/nemisis/player/PlayerInputCommand.hpp)
- [game/src/weapons/WeaponAttachments.cpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/weapons/WeaponAttachments.cpp)
- [game/src/GameApp.cpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/GameApp.cpp)
- [engine/include/novacore/world/WorldDocument.hpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/include/novacore/world/WorldDocument.hpp)
- [game/src/world/AuthoredWorld.cpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/world/AuthoredWorld.cpp)
- [game/include/nemisis/player/PlayerHealth.hpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/include/nemisis/player/PlayerHealth.hpp)
- [game/include/nemisis/net/MatchRules.hpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/include/nemisis/net/MatchRules.hpp)
- [game/src/net/SnapshotMessages.cpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/net/SnapshotMessages.cpp)
- [game/src/net/FacilityMatchCodec.cpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/net/FacilityMatchCodec.cpp)
- [tools/world_editor/CMakeLists.txt](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/CMakeLists.txt)
- [docs/recovery/ROADMAP.md](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/docs/recovery/ROADMAP.md)
- [cmake/FacilityMatch.cmake](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/cmake/FacilityMatch.cmake)

**GPL Keywords:** `gameplay` · `GPL` · `character` · `abilities` · `attributes` · `effects` · `inventory` · `interaction` · `authority` · `studio` · `QA`

---

<a name="kapitel-41"></a>

## 🧩 Fachanalyse 09 · Core Engine & ECS Technology

**Novacore · Entwicklungsvertrag** · Stand **6. Dezember 2026**

**Geplant** · **Quellcode-Audit** · **Abnahme offen**

Audit 06.12.2026 · Engine Main `b1d639714f68d0d472e1cf8e9c56786522a390ef` · Game Main `2abcee7e51987c221c7bb60c9b6f2874d54ce116` · beide Nemisis-Pins `4957f2de14a10a8a49c74bc18d77e3904e5375bf`. Codebasis der unmittelbar vorausgegangenen Fachanalyse; keine neue Implementierung oder Testausführung. Vor Arbeit erneut Revisionen/Consumer prüfen.

- **Native CORE Tasks dieses Projekts** · 37
- **Neue CORE Tasks insgesamt** · 47
- **Dokumentierte Fachbereiche** · 9/14
- **Neue Abnahmen** · offen

- **CORE-Tasks dieses Projekts abgeschlossen (0/37, Snapshot)** · 0 %

**Nächste Schritte:** [02 · NovaCore Engine | Roadmap & Architecture](Roadmap.md) · [00 · Gemeinsame Integration & Revisionsregister](../../reference/Revisionsregister.md); alle technischen Arbeitsschritte und Abhängigkeiten stehen in den verknüpften nativen Tasks.

↳ [ENG · P0 · CORE-00 · CORE-P01a · Core-/ECS-Baseline und Contract-Fixtures erfassen](../tasks/CORE.md#eng-7a8bd1fd)
CORE-T01/T04/T14/T23/T28 als Ausgangs-Contract; G1/G2. Keine Statusänderung ohne neue Evidenz.

↳ [ENG · P0 · CORE-01 · CORE-P02a · World-übergreifende Entity-Referenzen und World Epoch absichern](../tasks/CORE.md#eng-a709d97f)
CORE-T02/T33: falsche World darf weder gelesen noch verändert werden; kompakter lokaler Handle und alte Consumer-API bleiben bewusst begrenzt.

↳ [ENG · P0 · CORE-01 · CORE-P02b · Entity Generation Wrap, Slot-Kapazität und Retirement definieren](../tasks/CORE.md#eng-acc3677a)
CORE-T01/T03/T07: keine falschen lebendigen Handles, korrekter aliveCount und vollständiger Cleanup.

↳ [ENG · P0 · CORE-01 · CORE-P02c · Nicht mutierende Component Reads und Store-Registrierung trennen](../tasks/CORE.md#eng-9b6966c2)
CORE-T04/T05/T01; fehlender Read erzeugt weder Store noch Entity noch MutationEpoch.

↳ [ENG · P0 · CORE-01 · CORE-P02d · Transaktionalen Entity Builder und Component-Lifetime-Contract entwickeln](../tasks/CORE.md#eng-d22f47f0)
CORE-T06/T07/T10; GPL Character-Factory konsumiert Builder, PHY-Registration erfolgt koordiniert, keine Teil-Entity.

↳ [ENG · P0 · CORE-01 · CORE-P04a · Fixed-Step-Konfiguration und Clock-Eingaben endlich und begrenzt validieren](../tasks/CORE.md#eng-a4d78ba3)
CORE-T14/T15; endliche positive Schrittweite und begrenzte Iterationen auch bei ungültigen Werten.

### 🧭 Architekturziel und tatsächlicher Stand

Der Core ist gemeinsame Infrastruktur, kein zusätzlicher Gameplay-/Renderer-/Physics-Stack. Novacore stellt stabile World- und Entity-Verträge, Speicher- und Job-Scopes, Systemphasen, IO, Typinformationen und Diagnostics bereit. Nemisis hält seine Spielregeln; Studio nutzt dieselben öffentlichen APIs. Kein Big-Bang-ECS-Rewrite und keine automatischen Consumer-Pin-Änderungen.

- **Application / FixedStep** · Kleiner Delegate Loop und Accumulator vorhanden; Timing-/Lifecycle-Absicherung offen
- **EntityId / World** · Generationale Slots, Free List, typisierte Hash-Map-Stores; Queries/Systems noch nicht vorhanden
- **Memory** · STL-Container und einzelne fachliche Budgets; gemeinsamer CPU-Allocator/Domain-Tracker nicht nachgewiesen
- **Jobs** · Spezialisierte Worker vorhanden; allgemeiner Scheduler und Access Graph fehlen
- **Config / IO** · ConfigDocument, ConfigRegistry, FileChangeTracker; strikte typisierte Daten- und Publication-Verträge fehlen
- **Reflection / Serialization** · Runtime type_index und striktes versioniertes WorldJson; allgemeines stabiles Component Schema fehlt
- **Build** · Subsystem-Source-Listen, gemeinsames novacore_engine STATIC und Novacore::Engine; eigene Core/ECS-Grenzen offen

**Codebasis:** `engine/src/core/CMakeLists.txt` registriert `Application.cpp`, `Config.cpp`, `ConfigDocument.cpp`, `ConfigRegistry.cpp`, `FixedStep.cpp`, `Log.cpp`; `engine/src/ecs/CMakeLists.txt` registriert nur `World.cpp`; `engine/src/io/CMakeLists.txt` registriert `FileSystem.cpp`. `engine/include/novacore/math/Types.hpp` enthält kleine Math-Basistypen; `Time.hpp` verwendet `steady_clock` und `duration<double>`. Vorhandene `World`, `EntityId`, `Components`, `Application` und `FixedStepAccumulator` sind die Referenz-APIs.

> **Keine aktuelle ECS-Performancebehauptung**
>
> Nemisis nutzt das lokale ECS hauptsächlich für bekannte Player-/Camera-Entities; der Match-State ist kompakt und der Client spiegelt predicted Player-Daten. Der Core-Ausbau schafft Skalierung für spätere Worlds. Es gibt keinen gemessenen Nachweis, dass die aktuelle Hash-Map allein ein FPS-Limit verursacht.

---

### 🆔 CORE-01/03 · Entity Identity, Component Lifetime und Mutationen

`EntityId` besitzt 32-Bit-Index und 32-Bit-Generation; `packed()` legt generation in die oberen 32 Bits. `World::createEntity()` nutzt den letzten freien Slot oder erweitert slots_; `destroyEntity()` setzt alive=false, erhöht generation, schiebt index in freeList_, vermindert aliveCount und entfernt die Entity aus allen Stores. `isAlive()` prüft null/index/alive/generation. Zwei neu erzeugte Worlds liefern jeweils lokal `(0,1)`; ein Handle ist allein nicht worldübergreifend sicher. Generation Wrap und Index-Sentinel benötigen eine explizite Policy. Das bereits vorhandene `RigidBodyHandle` enthält World/Index/Generation und dient als Referenz für das Owner-Prinzip, nicht als universeller Backend-Handle.

| Identität | Gültigkeitsbereich |
| --- | --- |
| EntityId | Kompakter world-lokaler Runtime-Handle, nur im zugeordneten World-Kontext |
| EntityRef | WorldId/Epoch + EntityId an Job-, Editor- und Service-Grenzen |
| PersistentEntityId | Dauerhafte authored Identität, kein Slot-/Generation-Dump |
| NetworkEntityId | Session-relative replizierte Identität, NET besitzt Mapping |
| LifeGeneration | Character-Leben, GPL/SRV besitzen Policy |
| AssetGuid / ContentRevision | AST Asset und immutable Stand |

**Vorgeschlagener API-Vertrag (nicht implementiert):** `EntityRef { WorldId world; EntityId entity; }`; generation zero und invalid index reservieren; beim Wrap Slot retire oder nachgewiesene gleichwertige Policy; Kapazitätsgrenzen vor Cast prüfen. Alte API darf nur world-lokal verwendet werden. World Move/Reset/Epoch, stale refs, double destroy und Failure-Invariants explizit definieren.

`World.hpp` hält `stores_` als `unordered_map<type_index,unique_ptr<IComponentStore>>`, `ComponentStore<T>::values` als `unordered_map<uint64_t,T>`. Mutable `getComponent()` und `removeComponent()` rufen `store<T>()` auf und können einen Store erzeugen. Const get nutzt `storeIfExists()`. `addComponent` prüft alive und verwendet `insert_or_assign`; Get/Remove prüfen die Alive-Generation nicht gesondert. `destroyEntity` besucht alle registrierten Typen, auch wenn nur wenige Components vorhanden sind. Erst `findStore`/`ensureStore` und Invalid-Handle-Tests, dann Storage-Migration. Ein raw Component Pointer ist ein Borrow, kein langlebiger Handle; die heutigen Hash-Map- und künftigen packed-storage-Lifetimes sind verschieden. Keine stillen Pointer-Invalidierungen.

- **Entity Candidate** · Required Components und Owner prüfen; Entity noch nicht veröffentlichen
- **Construct** · Lebensdauer der typisierten Payloads, move-only/pinned und Destruktoren beachten
- **Commit** · Gültige Entity-ID und Komponenten vollständig publizieren
- **Abort** · Teilobjekte sauber zerstören, alte gültige World unverändert erhalten
- **Notify** · Lifecycle Event erst nach Commit; keine reentrante Strukturmutation

`spawnLocalPlayer()` erzeugt nacheinander zehn Komponenten. Bei einem Fehler in einem späteren Insert fehlt dort ein eigener Rollback. Der allgemeine Entity Builder übernimmt Transaktionsmechanik; GPL besitzt required character components, Spawn-/Respawn-Semantik; PHY koordiniert erforderliche Body-Registration. Fault Injection an jedem Construct/Allocate-Schritt, keine vermeintlich gültige Teil-Entity.

---

### 🗄️ CORE-02/03 · Datenorientiertes ECS, Queries und Hierarchien

| Backend-Kandidat | Aufbau und Entscheidungskriterium |
| --- | --- |
| Heutige Hash Map | Baseline; einfacher Lookup, kein allgemeines View-/Iteration-API; Node- und Type-Lookup-Kosten messen |
| Eigener Sparse Set | Sparse index → Dense entity/component array; Swap-and-Pop, Lifetime, Query Matching selbst absichern |
| EnTT | Erster Integrationspilot, Sparse Sets/Views/Groups und Storage Policies; Library-Typen hinter Novacore-Fassade |
| Flecs | Vergleichskandidat, Archetype Tables, cached queries und staging/pipelines; Table-Wechsel bei Structural Changes beachten |

Backend-Entscheidung erst nach identischen Release-Workloads, Memory, P50/P95/P99, Churn, nontrivial Components und echter SDK-/Game-/Studio-Kompatibilität. Nur ein ausgewählter Backend-Adapter dauerhaft integrieren. Sparse Sets erlauben dichte per-type Iteration und Lookup per Entity-Index; Archetypes gruppieren identische Component-Signaturen und können Multi-Query verbessern, haben aber andere Structural-Move-Kosten. Kein behaupteter Sieger ohne Messung. Stable/Pinned Storage für nicht verschiebbare Typen und dokumentierte Borrow-Invalidation. Hot/Cold-Daten nach realen Zugriffsmustern trennen; AoS bei kleinen Player States kann weiterhin sinnvoll sein. False sharing über disjunkte Batches/per-worker counters und gezieltes Alignment reduzieren, nicht jede Component pauschal padden.

**Query-Zielvertrag:** `world.query<Write<TransformComponent>, Read<VelocityComponent>, Exclude<DisabledComponent>>()` (Beispiel-API). Single/multi include/exclude, cached/runtime/changed/chunk views. Prepared access masks, keine strukturelle Store-Erstellung im Read-only-Abschnitt. `ComponentVersion { changedTick, revision }`, separate StructuralEpoch. Mutable Legacy Pointer kann Dirty Tracking umgehen: konservativ markieren oder explizit Write Scope verlangen; keine falsche Clean-Behauptung. Renderer Extraction/PHY Sync konsumieren bestätigte Revisionsänderungen.

- **Read/Write System View** · Nur deklarierte Komponenten innerhalb Borrow-Scope
- **Worker Command Buffer** · World/Epoch, validierte EntityRef oder DeferredEntityToken, typed payload, OrderKey und Transaction Group
- **Structural Barrier** · Iteratoren schließen und Jobs abschließen
- **Deterministic Commit** · Konflikte und Kapazität prüfen; add/replace/remove/destroy policy, stale reject und idempotent destroy
- **World Publication** · Neue zusammengehörige Revision, Lifecycle Events und read-only Snapshots

Konflikte: doppeltes Add nur mit definierter Replace-/Reject-Semantik; Add+Remove im selben Commit stabil ordnen; Modify nach Destroy ablehnen; zwei Destroy idempotent; DeferredToken erst am Commit auflösen; keine Token als gültige Runtime ID. Nicht Completion-Reihenfolge oder Hash-Map-Iteration als fachliche Autorität verwenden. GPL/NET besitzen semantische Gameplay-Konflikte und event identity.

**Hierarchie:** `TransformComponent` enthält Position, Quaternion und Scale, keinen allgemeinen Parent/Child-Vertrag. Ziel `LocalTransform`, `ParentReference`, `WorldTransform`, `TransformRevision`. Parent-before-child topologische Vorbereitung, dirty subtrees, cycle/missing/self/cross-world parent reject, reparent keep-local/keep-world und Destroy-Regeln. Nonuniform scale und affine/shear/singular cases bewusst validieren, keine stillen verlustreichen TRS-Zerlegungen. Skeleton `GlobalPoseEvaluator` ist konzeptionelle Referenz, nicht derselbe Storage. WORLD übernimmt Scene/Prefab/Map-Authoring. Character Position aus MOV/PHY, dynamische Bodies aus PHY, static aus authored World, camera aus Presentation, attached items aus ANM. Renderer darf keinen zweiten Gameplay Transform besitzen.

---

### 🧠 CORE-04 · Memory und Object Lifetime

`RigidBodyWorld` verwendet einen Jolt Temporary Allocator mit 8 MiB + Malloc-Fallback. `cmake/VmaStaging.cmake` bietet optional VMA für den Mesh-Upload-Staging-Cache. GPU Skinning besitzt eigenes Budget, Capture begrenzte staging buffers, NET bounded history. Dies ist kein allgemeiner CPU-Memory-Service. VMA bleibt RND/GPU; Jolt Solver-Allocation bleibt PHY. CORE vereinheitlicht CPU Domains, Budget- und Lifetime-Infrastruktur.

- **Persistent** · Engine-Services und langfristige Registry
- **Asset** · Immutable cooked mesh/clip und revision leases (AST)
- **World / Match** · Entities, autoritativer State, history; separate Instanzen (SRV)
- **Frame** · Presentation und CPU render extraction; Reset nach Consumer-Completion
- **Tick** · Temporäre Simulation/Query-Arbeit; Reset nach Phase/Commit
- **Worker** · Exklusive Scratch Memory, per-job Scope, keine unkoordinierte gemeinsame Resource

`std::pmr::memory_resource` als erster C++23-naher Vertrag: TrackingResource mit current/peak bytes, allocation count, alignment und Domain; bounded upstream mit explizitem OOM-/Capacity-/Fallback-Result; monotonic/bump arena, pool/page resource und ring reuse für konkrete Workloads. Unsynchronized resource nur innerhalb exklusiver Thread-/Worker-Ownership. Nicht triviale Objekte vor Arena-Reset zerstören oder trivial-only contract erzwingen. No reset before completion. General heap für seltenere Vorgänge; mimalloc optional nach gemessener Heap-Konkurrenz, kein pauschaler Allocator-Wechsel. RSS/PSS und Allocation Counters nicht als dieselbe Metrik behandeln.

**Handle vs. Lease:** Handle identifiziert; strong lease hält konkrete Revision am Leben; weak ref kann verfallen; borrowed view nur während definierter Phase; persistent ID getrennt von Runtime; backend native handles privat. Logisches Retirement verhindert neue Leases, bestehende CPU Jobs/History/Snapshots behalten gültige Daten; Destroy erst nach spezifischem Completion. RND bestimmt GPU-Fence/Timeline-Retirement, nicht Core anhand eines willkürlichen Frame Counters. AST-Leases, PHY-Collider-IDs, NET-Lifecycle und SRV-Match-Scopes bleiben die kanonischen Consumer.

---

### ⚙️ CORE-05/06 · Job Scheduler, Lane-Verträge und System Graph

Tatsächliche Worker:

| Implementierung | Bestehender Vertrag |
| --- | --- |
| Nemisis GameApp `updatePlayableResourceLoading()` | std::jthread/stop_token, exception_ptr, release/acquire completion + join, CPU-only import, Main GPU registration; abandoned CPU work kann gecacht bleiben |
| `VulkanMaterialTextures.cpp` | std::async mit immutable Source, stale Future discard, wait beim Cleanup |
| `VulkanFrameCapture.hpp` | std::thread, Mutex, condition_variable; begrenzte Buffer Free → Recording → In-flight → Completion → Writer → Free; bewusst lossless backpressure |
| `RigidBodyWorld.cpp` | JobSystemSingleThreaded; rawCount/captureOverflow und Contact Array für serielle Callbacks |
| `Log.cpp` | Mutex und synchron std::cout |

> **Hinweis**
>
> Jolt nicht einfach auf einen parallelen Pool umschalten: Contact Listener schreibt rawCount/captureOverflow und vorbereitete Arrays unter SingleThreaded-Vertrag. Erst bestehende PHY-P09 thread-safe Capture und stabile Zusammenführung abnehmen. Capture Writer darf Blocking IO nicht auf kritische Simulationsworker verlagern. CPU-only Asset Worker darf keine Vulkan-/Window-Operationen übernehmen.

**Scheduler-Kandidaten:** enkiTS erster Pilot (Dependencies/Pinned Tasks/Memory-Konfiguration), Taskflow Vergleich (Task Graph/Work Stealing); eigener serieller Referenzexecutor. `JobHandle {index,generation}`, `JobDesc {priority,lane,scope,cancellation}`; Task DAG mit cycle/missing predecessor validation, completion fences, bounded queues/bytes, eindeutige Errors. `parallelFor(entityRange, grainSize, workerContext)` mit disjunkten Batch Outputs. Scope Frame/Tick/World/Match/AssetRevision/Application. Cooperative cancellation an sicheren Grenzen, stale Result anhand Epoch/Revision ablehnen. Keine Worker-Waits auf vom selben gesättigten Pool abhängige Jobs. Keine implizite Überbelegung durch mehrere Pools. Blocking IO gesondert budgetieren, Thread-affinity für Main/Platform/Renderer. Work Stealing verändert Fertigstellungsreihenfolge; autoritative Commit-Schlüssel bleiben stabil.

- **Simulation Critical** · MOV/PHY/GPL und autoritative Gameplay Pose mit festen Tick-Dependencies
- **Presentation Critical** · Kamera, ANM Pose und CPU render extraction
- **Background CPU** · AST import/cook, Sky generation und resource prep
- **Blocking IO** · Datei/Exporter/Capture; bounded, getrennte Backpressure
- **Thread-affine** · Platform poll, GPU submission, native context operations

System Graph ist zusätzlich zum Scheduler nötig: `SystemDescriptor { SystemId, phase, component reads/writes, resource accesses, dependencies, execution policy }`. Graph beim Startup/Änderung kompilieren, unbekannte Types/Systeme, cycles, conflicting access, missing structural barriers und thread-affinity prüfen. Read/read auf stabilem Storage parallel; read/write und write/write nur bei Synchronisierung oder nachgewiesener Disjunktheit. Structural Changes ausschließlich am Commit. Debug Access Checks, immutable snapshots, no concurrent registry mutation; deterministic merge nicht anhand Worker Completion. Parallele Arbeit kann reproduzierbar sein, Same-build Replay beweist aber keine beliebige Compiler-/CPU-Bitgleichheit. SRV-03/NET/GPL definieren die autoritative Fachreihenfolge; CORE stellt Ausführung und generische Commit-Barrieren bereit.

---

### ⏱️ CORE-07 · Application Lifecycle und Time Domains

`Application::run` loggt startup, ruft onStartup, berechnet delta mittels `steady_clock`, clamp auf 0,25 s, konsumiert alle shouldStep() Fixed Ticks, setzt alpha, onFrame, frameIndex++, maxFrames; Headless sleep_for(1 ms), sonst yield(); normales onShutdown danach. `FrameContext` enthält frameIndex, tickIndex, variable deltaSeconds, fixedDeltaSeconds, alpha; alpha wird nach Fixed Ticks aktualisiert, also kein aktueller Tick-Interpolation-Wert. `stopRequested_` ist gewöhnlicher bool, nur äußere Loop-Prüfung; Exception aus Callback umgeht normalen onShutdown. RAII bleibt wirksam; GameApp schützt Asset Worker lokal durch destructor stop/join und jthread als letztes Member.

`FixedStepAccumulator` prüft tickHz/maxFrameSeconds nur <=0; positive Infinity kann dt=0 ergeben, NaN passiert Vergleich. Bounded finite Konfiguration und injizierbare Clock vor Backend-Ausbau. 400-ms Stall: 250 ms akzeptiert, 150 ms verworfen; bei leerem Accumulator nominell 15 Ticks @60 Hz / 32 @128 Hz (Restzeit und Float-Rundung beachten). Ohne eigenes Arbeitsbudget kann Catch-up sehr teuer werden; keine gemessenen Framekosten daraus ableiten. Client begrenzter Catch-up/Prediction-Recovery, Server absolute Deadline/Degraded-Policy; dt bleibt fest. MOV besitzt Input PrePoll, timestamped command mapping und Presentation Look. SRV besitzt absolute Tick Scheduling, Timing Profile und Overload. CORE liefert gemeinsame Finite-/Context-/Lifecycle-Bausteine.

- **Platform Poll** · Input/Window/OS vor anstehenden Simulationsschritten
- **Maintenance** · Sichere Job-/Asset-/Config-Publication
- **Fixed Tick** · Gemeinsamer TickContext und autoritative Systeme
- **Structural Commit** · ECS Commands, Events und World Revision
- **Presentation** · Camera, Pose, Playback mit PresentationContext
- **Render Extraction** · Immutable CPU RenderScene Snapshot
- **Render Submission** · RND-only GPU-Ausführung
- **Completion** · Retire, Diagnostics und safe stop

Vorgeschlagener `TickContext { tick, fixedDeltaSeconds, inputRevision }`; `PresentationContext { frame, frameDeltaSeconds, interpolationAlpha, presentationTime }`. Engine Services nach expliziter Dependency-Reihenfolge starten: Core/Diagnostics, Memory/Jobs, Platform, Assets, World/Simulation, optional Presentation, Game. Shutdown invertiert, Teilerfolg dokumentieren, Stop/Drain/Join vor Freigabe der Inputs, Exceptions erhalten, safe boundaries zwischen Ticks; Signal-/Server-Policy aus SRV. Kein Rendering für headless Simulation. Bestehende Delegate-/Consumer-API kompatibel migrieren.

---

### 📄 CORE-01/08 · Bounded IO, JSON und Last Known Good

**IO konkret:** `readTextFile()` öffnet, seekg(end), resize(static_cast<size_t>(tellg())), seekg(begin), read; Status/Bytegrenze/Short Read werden nach open nicht ausreichend geprüft. Negative tellg-Konvertierung kann große Größe anfordern; unvollständiges TextFile möglich. Vorschlag `ReadFileOptions { maximumBytes, accessPolicy, cancellation }`, `expected<ByteBuffer,FileError>` mit NotFound/Permission/InvalidType/SizeLimit/ReadFailed/Cancelled. Checked conversions, gcount und vollständige Bytes vor Publish. AST besitzt VFS/URI/Range-Read und checked glTF accessors; CORE allgemeiner Reader. Keine neue URI-Semantik im Core.

**JSON konkret:** ConfigDocument flattening in `unordered_map<string,string>`; `set` verwendet insert_or_assign. `{"movement.speed":1,"movement":{"speed":2}}` kann denselben Leaf-Key erzeugen. `true`/`"true"`, `150`/`"150"`, `null`/`"null"` verlieren Typunterschied; leere Container verschwinden. parseNumber erzwingt nicht alle JSON-Ziffernregeln (01, 1., 1e, - prüfen); parseString unterstützt kein `\u` und rohe Controls sind nicht explizit abgelehnt; kein rekursives depth budget. `numberValue` strtod prüft nur end!=begin, nicht full consumption/finite/range; `"12abc"` kann 12 liefern; `intValue` nutzt vollständigen from_chars. Konkrete negative Fixtures, UTF-8/Unicode/surrogate, duplicate path/keys, total bytes/tokens/depth und locale-independent finite conversion. RFC 8259 als Format-Referenz, RapidJSON bzw. etablierter Parser nur Pilot. `WorldJson.cpp` ist stärkerer interner Vertrag: schema-spezifischer Reader, UTF-8, unknown/duplicate reject, 64 MiB limit, Output erst nach erfolgreicher Validierung; nicht durch schwächere allgemeine Implementierung ersetzen.

- **Strict Parse** · Vollständige JSON-Syntax und bounded input
- **Typed Document** · Object/Array/String/Number/Bool/Null mit segmentierter Path Identity
- **Legacy Adapter** · Bestehende ConfigDocument-Punktpfade und glTF values()/arrayIndices kontrolliert unterstützen, Ambiguity reject
- **Schema** · Fachliche AST/MOV/GPL/World-Regeln und field errors
- **Compile** · Immutable Runtime Profile, validierte References und Revision
- **Publication** · Safe boundary, Last Known Good bei failed candidate

**Watcher:** `FileChangeTracker` nutzt lexically_normal().generic_string(), exists/size/mtime. `pollReloadsIfDue` 250 ms. Gleiche size/mtime können Änderungen verdecken; path identity nicht security-canonical. `ConfigRegistry::unwatch` entfernt Pfad auch bei mehreren Namen, rewatch kann alten Pfad stehen lassen. Subscription tokens/refcounts, budgeted scan/debounce, gezielte hash revision und typed metadata errors. Config reload setzt loaded=false bei read/parse failure, find liefert nullptr obwohl altes Dokument intern verbleiben kann. ActiveRevision vs CandidateRevision + ErrorStatus; immutable leases; failed candidate bleibt sichtbar, alte gültige Config verfügbar. Kein ungeprüfter mutable find-Write. Publication points: UI Presentation; RND Resource; ANM pose/asset revision; MOV/GPL tick; PHY World commit; Competitive Profiles eingefroren. AST Reimport/Asset Registry und GPL semantic validation bleiben Owner.

---

### 🪞 CORE-08 · Reflection, Serialization und Authoring

`std::type_index(typeid(T))` ist ausschließlich lokaler Runtime-Key; niemals typeid name/hash oder raw struct layout als persistente/wire Identity verwenden. `ComponentDescriptor { stable ComponentTypeId, schemaVersion, displayName, lifetimeOps, serializationOps, validationOps, propertySchema }` → kompakter registrierter Runtime-Index. Property metadata: stable field ID, display name, field type, unit, range/default, read-only, category, expected asset type, validation. Reflection beschreibt Daten; Inspect, Author, PreviewEdit, RuntimeCommand und InternalState getrennt. Studio darf nicht beliebige autoritative Velocity/Health/World States ändern.

| Serialization Profile | Datenvertrag |
| --- | --- |
| Scene Save / Prefab | Dauerhaft relevante authored IDs und Components, WORLD/AST Owner |
| Runtime Save | Geeigneter veränderlicher State mit Lifecycle |
| Replay | Reproduktionsrelevante Daten und accepted commands |
| Diagnostics | Lesbare ausgewählte Runtime-Felder |
| Network | Explizit erlaubte NET wire schema, keine automatische Replikation aller Felder |

Migration: altes Schema lesen/validieren → vN nach vN+1 migrieren → neues Schema validieren → Runtime Candidate konstruieren → Commit. Golden Fixtures, canonical field order, bounded IO, unknown/duplicate/invalid references; keine Side Effects bei Fehler. `WorldJson` und NET Snapshot Replication behalten bestehende Verträge. GPL Character/Ability/Inventory-Schemas nutzen Reflection statt zweiter Typregistry.

---

### 📣 CORE-06/10 · Events, Diagnostics und Reliability

Command = Request; Event = bestätigte Zustandsänderung; Snapshot = zusammenhängend veröffentlichter State. ConfigReload, PHY contacts, MOV tech cues, ANM events, NET messages und GPL result types bleiben spezialisiert. Core bounded queues und typed lifecycle/structural/resource/platform/diagnostic events; critical vs cosmetic policy, no reentrant arbitrary mutation; follow-up Commands an definierten Phasengrenzen. Kein Event-Wachstum bei fehlendem Consumer, critical failure separat, keine autoritativen Ergebnisse nur als Debug Logs.

`Logger::write` Mutex + stdout: threadsafe Logger, aber Slow Sink kann kritische Arbeit verzögern. `LogRecord { severity, category, monotonic timestamp, threadId, correlationId, message }`; bounded console/rotating-file/Studio/Trace sinks, Sampling, Error-/Flush-/Shutdown-Vertrag. `GameApp::MatchPhaseTimer` ist bereits RAII Timer; `RenderCpuTimings`/`RenderGpuTimings` trennen CPU attempts/submissions und completed GPU work. Gemeinsame Trace API verbindet frame/tick/world/match/job/resource revisions; GPU-Timestamps und CPU-Clock nicht ungeprüft gleichsetzen. Critical path statt Summe paralleler Zeiten. Optional Tracy als Trace-Consumer; tatsächliche Metriken und low-overhead mode aus Novacore.

Fehlerklassen: invalid data → ValidationResult; expected runtime error → typisiertes Ergebnis (std::expected Pilot); missing resource → definierter reject/fallback; capacity → Budget Error; programmer invariant → Debug assertion/diagnostics; fatal → geordneter Shutdown. Transaktionale Publication für Entity Creation, Config Reload, Asset Cook, ANM Pose, GPL Inventory, NET Reconstruction und PHY World Update. Fachliche Result Types bleiben erhalten, keine einheitliche Exception für jeden Fehler.

---

### 🧱 CORE-09 · Modulare Build- und Source-Grenzen

Heutiges CMake: `add_library(novacore_engine STATIC)` plus `target_sources` der Subsysteme, `Novacore::Engine` Alias. Das ist organisatorische Modularität, keine unabhängigen Core/ECS Build Targets. Ein statischer Link zieht nicht zwangsläufig sämtliche Render-Objekte in Server Binary. Ziel: kleine Core/ECS/IO Target-Slices, private Backend-Adapter, compatible Engine-Fassade; tatsächliche Includes/Links/Binary-Abhängigkeiten messen. Core kennt keinen Vulkan-/Renderer-/SDL-Header. Physics/Gameplay verwenden öffentliche Contracts, ANM CPU unabhängig vom Backend, Studio keine private Store-Mutation. SRV-05 Server-only Target-Gate und später Build/Platform koordinieren; installierte SDK-/Headless-Consumer und Third-party licenses/pins erhalten.

**Vorgeschlagene Zielstruktur** (keine bereits existierenden Dateien, erst mit Consumer und Test extrahieren):

```text
engine/src/core/
  application/ Application, RuntimeLifecycle, RuntimeServices, ShutdownCoordinator
  time/ FixedStep, SimulationClock, TickScheduler, TimeDomain
  jobs/ JobScheduler, JobGraph, JobScope, Cancellation, JobDiagnostics
  memory/ MemoryResource, TrackingAllocator, LinearArena, PoolAllocator, MemoryBudget
  lifetime/ GenerationTable, ResourceLease, RetirementQueue
  config/ ConfigDocument, ConfigRegistry, ConfigSchema, ConfigPublication
  reflection/ TypeRegistry, PropertySchema, SchemaMigration
  diagnostics/ Log, Trace, Metrics, RuntimeInvariants
  systems/ SystemRegistry, SystemGraph, SystemExecution
engine/src/ecs/
  identity/ EntityRegistry, WorldIdentity
  storage/ ComponentStorage, ComponentRegistry, EcsBackend
  queries/ Query, QueryCache
  commands/ EntityCommandBuffer, StructuralCommit
  hierarchy/ EntityHierarchy, TransformSystem
  serialization/ ComponentSerialization, EntitySerialization
  World.cpp
engine/src/io/
  FileSystem, BoundedFileReader, FileChangeTracker, FileSubscription, AsyncIoService
```

Die Engine-Modulgrenzen und die gemeinsame Core-Technologie sind nicht mit einer sofortigen Umstrukturierung sämtlicher Dateien gleichzusetzen. Bestehende API und Consumer zuerst absichern, dann kleine Vertical Slices implementieren. Welt/Scene-Authoring gehört Bereich 10.

### 🔗 Quellen und Arbeitsverweise

- [`engine/src/core/CMakeLists.txt`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/core/CMakeLists.txt)
- [`engine/src/ecs/CMakeLists.txt`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/ecs/CMakeLists.txt)
- [`engine/include/novacore/ecs/World.hpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/include/novacore/ecs/World.hpp)
- [`engine/src/ecs/World.cpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/ecs/World.cpp)
- [`engine/src/core/Application.cpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/core/Application.cpp)
- [`engine/src/core/FixedStep.cpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/core/FixedStep.cpp)
- [`engine/src/core/ConfigDocument.cpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/core/ConfigDocument.cpp)
- [`engine/src/core/ConfigRegistry.cpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/core/ConfigRegistry.cpp)
- [`engine/src/io/FileSystem.cpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/io/FileSystem.cpp)
- [`tests/novacore_smoke_tests.cpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tests/novacore_smoke_tests.cpp)
- [`game/src/player/PlayerSpawn.cpp`](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/player/PlayerSpawn.cpp)
- [`game/src/GameApp.cpp`](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/GameApp.cpp)
- [`game/src/net/GameAppMatch.cpp`](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/net/GameAppMatch.cpp)
- [`cmake/novacore-revision.txt`](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/cmake/novacore-revision.txt)
- [`cmake/novacore-ui-revision.txt`](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/cmake/novacore-ui-revision.txt)

**CORE Keywords:** `CORE` · `ECS` · `WorldId` · `JobScope` · `Memory` · `Reflection` · `Runtime` · `consumer`

---

**🏷️ Keywords:** `Novacore` · `engine` · `board` · `development`

---

<a name="kapitel-42"></a>

## 🗺️ WLD · World & Level Technology – Development

**Planung offen** · Audit 06.12.2026 · Engine `b1d639714f68d0d472e1cf8e9c56786522a390ef` · Game `2abcee7e51987c221c7bb60c9b6f2874d54ce116` · Game/UI-Consumer-Pin `4957f2de14a10a8a49c74bc18d77e3904e5375bf`. Vor Umsetzung erneut abgleichen.

- **Native WLD-Aufgaben in diesem Projekt** · 27
- **Abnahme neue WLD-Aufgaben** · offen

- **Neue WLD-Tasks ⚙️ Novacore · 0 von 27 abgeschlossen** · 0 %

Fortschritt = native Task-Momentaufnahme beim Export, keine Engine-Fertigstellung.

### 🧱 Architektur · World Source, Cook und Runtime

Die Engine besitzt bislang nur `WorldDocument.cpp` und `WorldJson.cpp` im World-Target. Nemisis `GreyboxWorld` bündelt primitives, props, models, lights, studioObjects, authoredMeshes, bounds, spawn, night und PrototypeMap-Pointer. Ziel ist eine einzige fachliche World-Quelle, nicht eine einzige riesige Laufzeitstruktur. Das immutable WorldResource enthält validierte und gekochte Daten; WorldInstance hält mutable ECS/Physics/Gameplay-Identitäten; RenderWorld hält nur visuelle Instance Records. EditorDocument ist separat bearbeitbar. PersistentEntityId bleibt über Save/Reopen erhalten; CORE EntityRef mit World/Epoch/Generation ist temporär; AssetGuid, ContentRevision und GPU Handle bleiben getrennt. WLD definiert Source/Cell/Instantiation; CORE besitzt Entity Builder, Reflection, Transformgraph und Commit; AST besitzt Asset Registry, Cooker/DDC, IO und CPU-Leases; PHY besitzt Shapes und Queries; RND besitzt GPU-Scene, Visibility, Upload und Retirement.

- **Authoring** · WorldSourceDocument, Prefabs, typed components und settings
- **Compile** · Schema, dependencies, stable IDs, bounds, validation profiles
- **Cook** · Gameplay- und Visual-Closure, Cell records, separate revisions
- **Instantiate** · CORE-Entity Builder und PHY shapes aus einer validierten Revision
- **Publish** · Authoritative world und RenderWorld getrennt, leases bis letzter Nutzung

### 📄 Schema-Vertrag und Migration

| Stand | Schema | Semantik |
| --- | --- | --- |
| Engine v1 | Box, AssetReference, Marker | axis-aligned Box mit blocking flag |
| v2 | Static Mesh Instance | position / Euler degrees / positive scale |
| v3 | Surface Override | textureAssetId und tiling 0,0625–64 |
| Engine Main v4 | per-instance blocksMovement optional | unset übernimmt catalog collision-box default; tatsächlichen Consumer separat prüfen |
| Nemisis-Pin 4957f2d | v1–3 | Mesh render-only, separate explizite WorldBox |

Engine-Schema 4 ist **kein** Nachweis für eine v4-fähige Spielversion. Der AuthoredCollision-Helper ist bereits im alten Pin vorhanden, aber nicht mit `AuthoredWorld` verbunden. #128-/Pin-Abnahme bleibt separat; keine automatische Repin-Migration. `WorldDocument` erlaubt 100.000 Objects, positions ±10.000 m; IDs <=128 chars, Namen <=256, finite positions, Box halfExtents >=0,001, Box bounds vollständig im World-Limit; mesh rotation ±360°, positive scale >=0,001 und Overflow-Check, keine allgemeine aufgelöste Asset-Bounds-Prüfung. JSON 64 MiB, strict schema/duplicate fields, transactional output. Game authored limit 4096. `StaticWorldMesh` ist trusted project import, cooked relative GLB unter root, max64 MiB/600k vertices/1,5M indices pro Preview, keine Skin-/Animation-Assets. Surface PNG/JPEG je max16 MiB. Source-format migration und capability gate erhalten alte Dateien; bounded parser/typed schemas mit CORE teilen. Keine automatische neue Schema-Version versprechen.

### 🧬 Authored Hierarchy, Prefab und Object Identity

Vorgeschlagener WorldObjectDefinition-Vertrag: persistent ID/name, LocalTransform, optional parent ID, LayerId, optional PrefabInstanceRef, typisierte Component Records. WorldSourceDocument: GUID, schema, settings, objects. Settings: playable/recovery bounds, origin/cell policy, environment, gameplay profiles, allowed mode requirements, validation/budget profile. Stable IDs nicht aus Vector-Position ableiten. Runtime Entity Handles niemals in Source serialisieren. WorldObjectIndex aktualisiert sich bei structural edits und revisions; alte Pointer/borrowed views verfallen kontrolliert. CORE evaluiert parent-before-child, dirty subtree, cycle/depth, reparent keep-local/world. WLD definiert authored hierarchy und instantiation. Collections/Layer sind Organisation, keine Transform-Parents; Editor hidden/locked ist nicht runtime disabled. T*Ry*Rx*Rz*S ist tatsächliche bestehende Euler-Konvention; inverse transform im Picking. Parent rotation + nonuniform scale kann shear erzeugen; affine render matrix erhalten, unsupported physics shape explizit ablehnen, nicht still TRS zerlegen.

PrefabDefinition: GUID/revision, local IDs, component graph, exposed properties; Instance: persistent ID, prefab ref, placement, typed overrides. Stabiler mapping key (Instance ID, Local ID). Nested DAG und expansion/depth budget, cycle check; zuerst flaches Door/Room-Prefab. Material/Transform overrides nach Freigabe, protected collision niemals implizit verändern. Explicit update/unpack/reimport, missing local id oder overridden field als Konflikt anzeigen. Parametrische Room/Wall definitions speichern Maße, workplane, openings und part IDs; Cook erzeugt kompatible visual/collision parts, bestehendes roomGeometry als Legacy-Oracle. Mehrere Instances teilen Definitionen, nicht mutable state.

### 📦 World Cook, Package, Manifest und Validation

Source Recipes/Artist Overrides/Working Copies strikt getrennt von Generated Outputs. Vorhandener `cook_lore_maps.py` produziert material-batched core/detail, prop/field/salvage near/far, night lights, sky/atmos, collision .map und catalog metadata; `--layer/--model-kit` filtert GLB-Ausgabe erst nach direktem .map-Write. Partial Cook darf authored Daten nicht überschreiben. Staging + validated closure + atomic manifest publish. AST Recipes/DDC bleiben kanonisch. World-specific dependency invalidation: Material→visual/material, decorative transform→instance/bounds, collider→gameplay/query/BVH, spawn→gameplay manifest, terrain→affected tiles/seams, prefab→dependent instances. No-op und partial-failure tests, reimport revision/lease. Gameplay Package enthält Shape/Surface/Query, spawn, traversal, typed entities, rules refs und required dependencies; Visual enthält geometry/materials/LODs/cells/environment. Header: schema, world GUID, source/gameplay/visual revision, bounds, size/counts, dependency closure. Server-only load ohne render assets; gameplay revision independent from visual. Bestehenden FNV layout fingerprint nicht als Signatur interpretieren, keine semantikändernde Sortierung. Authoritative collision vor Playing vollständig laden und bis Match-Ende pinnen. Neue WorldInstance erst nach kompletter validation und allocation commit; alte World bleibt bei Fehler gültig. Same-build replay proof getrennt von Cross-Platform.

- **Strukturell gültig** · Schema, IDs, Referenzen, hierarchy
- **Assets resolved** · Closure und resource limits
- **Locally playable** · tatsächlicher PHY/KCC, spawn/interaction profile
- **Multiplayer valid** · Roster, gameplay manifest, server-only closure
- **Release accepted** · Native, GPU, Performance und Owner evidence

### 🗺️ Bounds und Spatial Structures

Playable, collision, render, streaming, recovery und background bounds separat. Aktueller AuthoredWorld berechnet Boxen abs(center)+halfExtents+2; dekorative Meshes nur abs(origin)+2. Off-center/rotated large mesh darf nicht die tatsächliche World-Envelope unbemerkt verzerren. Renderer `CameraCulling.hpp` nutzt abs(linear A)*localExtent plus transformierten Center und konservative Frustum-Toleranz. Wiederverwenden. World instance index und mesh-local BVH pro immutable geometry revision für Editor Picking; exact `meshRayHit` oracle mit world-normalized ray, inverse TRS, inverse transpose normal. Statische BVH/Grid und dynamische membership getrennt, keine zweite PHY-Broadphase. Query correctness: conservative candidate coverage, nearest tie-break stable IDs, refit/dirty changes, no stale references. Renderer eigene pass-specific visibility; shadow caster nicht einfach nach camera frustum verwerfen. PVS/Portals nur für geeignete Raumstrukturen nach measured advantage, dynamic doors/cuts/Outdoor konservativ.

Aktueller `SpatialIndexRanges.hpp`: >=6144 indices, >=24 m longest span, min256 triangles/range, max24 bounded ranges. Erhält Triangle-Reihenfolge; verwirft ungeeignete range sets; höchstens zwei interior gaps >=2048 indices und damit max3 Draws. Nur geeigneter opaque static full-detail stream, color+shadow getrennt. Kein World Partition, Meshlet, HZB oder Streaming-Ersatz. Vergleiche original ranges mit spatial sort und cooked clusters; AST geometry cook/RND selection als Owner.

### 🌐 World Cells, Streaming und Residency

Cell ist logische Partition, nicht zwingend genau eine GLB, ein Buffer oder eine Physics World. WorldCellId, bounds, visual/gameplay revision, dependency set, static instance/entity records. XZ grid 16/32/64 m als Vergleich, stable origin/negative coords, optional floor/room/3D partition. Nysa 156×124 m ergibt bei vereinfachtem Rechteck 10×8=80 / 5×4=20 / 3×2=6 Zellen. Große Objekte: OwnerCell + overlap refs oder cooked geometry split; global background persistente Schicht, dynamic membership. Keine doppelte ECS Entity/Collider an Grenzen. Cell visibility, demand und priority getrennt von asset residency. `AssetStreamer` dedup + priority + pop, kein IO/Decode/Eviction. CORE Job/IO, AST dependency/lease, RND upload/completion wiederverwenden. CPU-cache nach abgebrochenem GameImport kann sinnvoll sein; alte publication verhindern. Prefetch d=vmax*tload+reserve, beispielhaft 13 m/s: 50/100/250/500/1000ms ergeben 0,65/1,3/3,25/6,5/13 m vor Reserve. Nicht als gemessene Höchstgeschwindigkeit oder Ladezeit verstehen. Sichtwechsel/Teleport/Respawn, Hysterese, priority aging, bounded bytes und shared dependencies. Keine runtime streaming collision im ersten 6v6. Später größere authority worlds nur mit SRV/NET/PHY History und synchronen unload gates evaluieren.

- **Unloaded / Requested** · Cell metadata bekannt; priorisierte AST-Anforderungen
- **Loading / CPU Ready** · Bounded IO/Decode, validierte Revision, cancel-safe
- **GPU Pending / Resident** · RND upload und Completion, shared dependency lease
- **Active** · Presentation benötigt Cell; authoritative gameplay bereits pinned
- **Retiring / Evicted** · Keine neuen Nutzer; Leases und GPU completion abwarten

### 🎨 Render World, Instancing, Geometry LOD und Materialvarianten

Heute: `AuthoredMeshes` teilt `shared_ptr<const GltfMeshData>` pro Resource Key. `worldMeshDraw` konvertiert TRS gemeinsam für Studio/Game. `MeshPass` iteriert worldMeshes und zeichnet pro primitive/range `vkCmdDrawIndexed(...,1,...)`; `WorldBoxPass` `vkCmdDraw(...,36,1,...)`. Sharing ≠ Hardware Instancing. RND-03 persistent scene/instance storage und MDI bleiben kanonisch. World extraction nur dirty records, mapping persistent object id→render handle, actual per-pass batch key geometry/range/material/pipeline/LOD/pass/flags, opaque/transparent/shadow policy, previous transform and fallback. Geometry-/Material-Identität trennen; worldSurfaceResourceKey enthält geometry/texture/tiling bits, Studio kopiert variant, Game importiert je key. CPU/GPU unique bytes getrennt messen. Material instance parameter statt neuer Mesh Geometry wenn kompatibel; echte UV-topology variants begründen. Surface override validiert opaque materials, UV limits und maps; heutige Schutzregeln erhalten. Geometrie- und Material-Cook AST-02/05; GPU-Binding RND.

Prototype prop near/far 16m, models 22m. GeometryLod.hpp color Full>=165px, Medium>=80px, sonst Far; Shadow Full>=240px, Medium>=115px, sonst Far; radial coverage, sphere aus transformed bounds für geeignete static meshes, nur bei index LOD availability. FOV/Resolution beachten. Shared LOD profile mit variants, error/coverage/hysteresis, residency/fallback, camera cut/teleport reset und getrennte shadow selection. HLOD cluster pro Cell für ferne Architektur, Bounds und silhouette prüfen, keine gameplay collision Änderung. Kein Zwang zu Mesh Shader oder RT; vorhandene RND R&D erst nach Messung.

### 🌿 Terrain, Foliage und Environment

Nysa Terrain ist offline prozedural; sichtbare kontinuierliche Shelves über diskreten KCC support treads. Doc: halbe Stufenhöhe max12,5cm, zusätzliche visuelle offsets; kein neuer gemessener Fehler. Heightfield (single height je XZ) + static mesh (Überhänge) + Architektur als getrennte Policies. TerrainTile ID/bounds/spacing/samples/material layers/holes/masks/collision ref; gemeinsame border samples, seam tests, collision unabhängig visual LOD. PHY shape cooker und RND terrain/vegetation reuse. Small fixture vor Migration eines Nysa shelf; same movement replay, support/step/slope/foot IK. FoliageSpecies: geometry/material/LOD/collision policy, compacte instance records (kein ECS pro Gras). Versioned seed/density/slope/height/material masks, exclusion/spacing, stable per-cell IDs; no duplicates at edges. Large trunks explicit collider, grass/pools/remote landscape deko. RND owns wind, leaf shading, cards/impostors, GPU culling and low-preset fairness. EnvironmentProfile sky/sun/ambient/fog/weather, local lights, region refs; visual material ≠ SurfaceType. WLD links water/puddles/snow/ice/fire/reflection probes/footprint/audio regions; RND/PHY/MOV/ANM/GPL/Audio own effects. Pure visual changes dürfen gameplay fingerprint nicht ändern; gameplay-affecting weather/visibility als explicit match policy behandeln.

### 🎮 Typed Gameplay World

Marker type string currently only spawn standalone. Typed SpawnDefinition (stable ID, transform, team/group, conditions, clearance profile), Traversal anchor, Interaction, Trigger, Platform, Door, Objective, Camera, Effects/Audio Region. GPL entity factory / CORE typed components; unsupported modes reject; no new Control feature implied. Spawn/Traversal checks actual PHY+MOV, support at seams, blocked exit, stance clearance, moving supports. Map fixture + movement profile + initial state + accepted commands + invariants = reproduzierbarer Movement Lab Test. SRV selects authoritative spawn and maintains lifecycle; NET history for moving gameplay-relevant geometry, not visual cells. Static collision vollständig resident.

### 🚦 Native Arbeitsaufträge nach Phase

### WLD-00 · Baseline & World Diagnostics

Inventar, exact revisions, limits, CI und gemeinsame Nysa-Trace-Baseline.

- [ ] World-Verträge und Map-Inventar als reproduzierbare Baseline erfassen

↳ [ENG · P0 · WLD-00 · WLD-P01a · World-Verträge und Map-Inventar als reproduzierbare Baseline erfassen](../tasks/WLD.md#eng-5f82c907)
WLD-T01/T02/T35; reproduzierbarer datierter Bericht, Counts gegen Fixtures und Quellen; keine ungeprüfte Performance-Behauptung.

### WLD-01 · Correctness Foundation

Schema-/Pin-Parität, Collision, bounds, spawn, bounded reader und source protection.

- [ ] World-Schema- und Consumer-Capabilities explizit verhandeln
- [ ] Playable-, Collision-, Render- und Recovery-Bounds trennen

↳ [ENG · P0 · WLD-01 · WLD-P02a · World-Schema- und Consumer-Capabilities explizit verhandeln](../tasks/WLD.md#eng-8a00365f)
WLD-T01–04; Unsupported schema ohne Datenverlust; #128-/Pin-Aktualisierung nur nach eigenem Gate.

↳ [ENG · P0 · WLD-01 · WLD-P02b · Playable-, Collision-, Render- und Recovery-Bounds trennen](../tasks/WLD.md#eng-835a8343)
WLD-T15; mathematische Referenz und validierte Recovery Bounds; keine Änderung an bewusst getrenntem Hintergrund.

### WLD-02 · World Source & Hierarchy

Persistent IDs, typed components, settings, parents, layers und migration.

- [ ] Versioniertes World Source Model und stabile Object-Indizes definieren
- [ ] Authored Hierarchies und Layer an CORE-Transformgraph anbinden
- [ ] World-Settings und per-Consumer Validation Profiles kompilieren

↳ [ENG · P1 · WLD-02 · WLD-P04a · Versioniertes World Source Model und stabile Object-Indizes definieren](../tasks/WLD.md#eng-8a659687)
WLD-T03–05/T15; kein typeid-/runtime-handle im dauerhaften Format; korrektes, transaktionales Load.

↳ [ENG · P1 · WLD-02 · WLD-P04b · Authored Hierarchies und Layer an CORE-Transformgraph anbinden](../tasks/WLD.md#eng-b38b9832)
WLD-T06/T07; korrekte Bounds/Render/Collision/Editor-Transforms ohne zweiten Evaluator.

↳ [ENG · P1 · WLD-02 · WLD-P04c · World-Settings und per-Consumer Validation Profiles kompilieren](../tasks/WLD.md#eng-8aec5e1e)
WLD-T02/T03/T13/T15/T32/T33; eindeutige Status statt Saved=Playable.

### WLD-03 · Prefab Technology

Local IDs, instance overrides, nested DAG und parametric construction.

- [ ] Persistente Prefab-Definitionen, lokale IDs und zulässige Overrides entwickeln
- [ ] Parametrische Construction Definitions aus Room-/Wall-Tools ableiten

↳ [ENG · P1 · WLD-03 · WLD-P04d · Persistente Prefab-Definitionen, lokale IDs und zulässige Overrides entwickeln](../tasks/WLD.md#eng-447f04cf)
WLD-T08/T09; zwei Instanzen eines Door/Room-Prefabs unabhängig; AST-09 bleibt Cooker-Owner.

↳ [ENG · P1 · WLD-03 · WLD-P04e · Parametrische Construction Definitions aus Room-/Wall-Tools ableiten](../tasks/WLD.md#eng-0442e934)
WLD-T11/T31; bisherige sieben-/achtteilige Room-Fixtures erhalten.

### WLD-04 · World Cooking

Shared AST recipes/DDC, staged gameplay/visual packages und immutable WorldResource.

- [ ] World-Cook-Rezepte und fachliche Dependency-/Invalidierungsregeln festlegen
- [ ] Gameplay-/Visual-World-Package und getrennte Revisionsverträge spezifizieren
- [ ] Immutable WorldResource und transaktionale WorldInstance-Instanziierung schneiden

↳ [ENG · P1 · WLD-04 · WLD-P06a · World-Cook-Rezepte und fachliche Dependency-/Invalidierungsregeln festlegen](../tasks/WLD.md#eng-e7e7445a)
WLD-T18/T19/T33; keine zweite AST-Cooking-/DDC-Runtime.

↳ [ENG · P1 · WLD-04 · WLD-P09a · Gameplay-/Visual-World-Package und getrennte Revisionsverträge spezifizieren](../tasks/WLD.md#eng-776a2f5e)
WLD-T19/T24/T33; manifest mismatch vor Playing erkennen; AST/SRV/NET Tasks bleiben kanonisch.

↳ [ENG · P1 · WLD-04 · WLD-P04f · Immutable WorldResource und transaktionale WorldInstance-Instanziierung schneiden](../tasks/WLD.md#eng-c345af49)
WLD-T08/T23/T24/T36; keine veralteten handles oder partial world publication.

### WLD-05 · Spatial World Technology

World bounds index, mesh-local BVH, cooked spatial ranges und exact query oracle.

- [ ] World-Bounds-Index und statische/räumliche Membership-Verträge definieren
- [ ] Shared mesh-lokale BVH für exakte Editor-Queries evaluieren
- [ ] World-Cook-Ranges und räumlich kohärente Geometry Clusters vorbereiten

↳ [ENG · P1 · WLD-05 · WLD-P05a · World-Bounds-Index und statische/räumliche Membership-Verträge definieren](../tasks/WLD.md#eng-96b21e4d)
WLD-T15/T20/T22; kein false negative in definierten konservativen Query-Fixtures.

↳ [ENG · P1 · WLD-05 · WLD-P05b · Shared mesh-lokale BVH für exakte Editor-Queries evaluieren](../tasks/WLD.md#eng-21ba53a2)
WLD-T20/T21; gleiches Ergebnis und definierte Toleranz, keine ungültige Mesh-Revision.

↳ [ENG · P1 · WLD-05 · WLD-P05c · World-Cook-Ranges und räumlich kohärente Geometry Clusters vorbereiten](../tasks/WLD.md#eng-f37a5128)
WLD-T20/T25/T27/T35; keine abgeschnittenen sichtbaren Dreiecke; keine zweite RND visibility implementation.

### WLD-06 · Partition & Streaming

Cells, owner/overlap, prefetch, cancellation, leases und visual residency.

- [ ] World-Cell-Schema, eindeutige Owner- und Overlap-Referenzen entwickeln
- [ ] World Cell Relevance und Prefetch als AST-Streaming-Consumer entwickeln
- [ ] Cell Residency und gemeinsame Asset-Leases über World-Lifecycle organisieren

↳ [ENG · P1 · WLD-06 · WLD-P06b · World-Cell-Schema, eindeutige Owner- und Overlap-Referenzen entwickeln](../tasks/WLD.md#eng-5a77b6a5)
WLD-T22/T24; jede authored Instanz genau einmal logisch vorhanden.

↳ [ENG · P1 · WLD-06 · WLD-P06c · World Cell Relevance und Prefetch als AST-Streaming-Consumer entwickeln](../tasks/WLD.md#eng-cf7064da)
WLD-T22/T23/T35; keine blockierende ungeplante IO während Playing; AST bleibt IO/Decode-Owner.

↳ [ENG · P1 · WLD-06 · WLD-P06d · Cell Residency und gemeinsame Asset-Leases über World-Lifecycle organisieren](../tasks/WLD.md#eng-05094b47)
WLD-T23/T24/T36; kein premature free oder unbemerkter gameplay collider unload.

### WLD-07 · Render World Integration

Persistent RND scene, batch compatibility, material sharing, LOD/HLOD und optional room visibility.

- [ ] World-Instance-Extraction an persistente RND Scene anbinden
- [ ] World Instance Batch Compatibility und RND-Consumer-Gates definieren
- [ ] World Geometry Variant Profile und LOD-/HLOD-Übergangsverträge liefern
- [ ] Room-/Portal- und konservative Visibility-Metadaten als Kandidat prüfen

↳ [ENG · P1 · WLD-07 · WLD-P07a · World-Instance-Extraction an persistente RND Scene anbinden](../tasks/WLD.md#eng-32dc42eb)
WLD-T22/T25/T27/T35; RND Scene ist kanonischer Render-Owner.

↳ [ENG · P1 · WLD-07 · WLD-P07b · World Instance Batch Compatibility und RND-Consumer-Gates definieren](../tasks/WLD.md#eng-99116f30)
WLD-T25/T27/T35; keine ausgelassenen Draws, kein behaupteter FPS-Gewinn vor Messung.

↳ [ENG · P1 · WLD-07 · WLD-P07c · World Geometry Variant Profile und LOD-/HLOD-Übergangsverträge liefern](../tasks/WLD.md#eng-65f06e3e)
WLD-T28/T24/T35; keine LOD-Popping-/Visibility-Regression im definierten Profil.

↳ [ENG · P2 · WLD-07 · WLD-P07d · Room-/Portal- und konservative Visibility-Metadaten als Kandidat prüfen](../tasks/WLD.md#eng-ef326fb2)
WLD-T20/T27/T35; Entscheidung erst nach measured benefit, kein verpflichtender PVS-Rollout.

### WLD-08 · Terrain & Environment

Tiles, seam, heightfield/mesh, species/seed, environment and surface regions.

- [ ] Terrain Tile Source, Material Layers und Seam-Verträge definieren
- [ ] Deterministische Foliage Species, Placement Masks und Cell Records definieren
- [ ] Typed Environment-, Light- und Surface-Regionen als World-Verträge entwickeln

↳ [ENG · P1 · WLD-08 · WLD-P08a · Terrain Tile Source, Material Layers und Seam-Verträge definieren](../tasks/WLD.md#eng-0794215b)
WLD-T29; keine neue RND heightfield shader oder PHY solver Implementierung.

↳ [ENG · P1 · WLD-08 · WLD-P08b · Deterministische Foliage Species, Placement Masks und Cell Records definieren](../tasks/WLD.md#eng-aa55528e)
WLD-T30/T24/T35; deterministische placement und collision independence.

↳ [ENG · P1 · WLD-08 · WLD-P08c · Typed Environment-, Light- und Surface-Regionen als World-Verträge entwickeln](../tasks/WLD.md#eng-f81f8311)
WLD-T19/T32/T33/T35; keine zweite Atmosphere-/Material-Runtime.

### WLD-09 · Gameplay World

Typed markers, spawn/traversal profiles, manifest und actual headless consumer.

- [ ] Typed World Gameplay Markers und Archetype Mapping an GPL anbinden
- [ ] Authored Spawn-/Traversal-Profile und Clearance-Reports bereitstellen

↳ [ENG · P1 · WLD-09 · WLD-P09b · Typed World Gameplay Markers und Archetype Mapping an GPL anbinden](../tasks/WLD.md#eng-f5a8d968)
WLD-T32/T33; neue Marker nicht automatisch als implementierte Game Mode Features deklarieren.

↳ [ENG · P1 · WLD-09 · WLD-P09c · Authored Spawn-/Traversal-Profile und Clearance-Reports bereitstellen](../tasks/WLD.md#eng-a094bcf2)
WLD-T13/T14/T32/T33; keine unabhängige Editor-KCC-Simulation.

### WLD-12 · Production Acceptance

World contract, native roundtrip, 6v6 performance, lifecycle soak und owner gates.

- [ ] World-Contract-, Cook-, Spatial- und Resource-Acceptance durchführen

↳ [ENG · P0 · WLD-12 · WLD-P01b · World-Contract-, Cook-, Spatial- und Resource-Acceptance durchführen](../tasks/WLD.md#eng-af3ecbf5)
G1–G8; keine Produktionsfreigabe ohne alle erforderlichen fachlichen Gates.

### 🔗 Kanonische vorhandene Arbeit

Die folgenden bestehenden Tasks bleiben erhalten und wurden um WLD-Consumer-Verträge ergänzt. Vollständige Beschreibungen in Runtime; keine zweite Implementierung.

↳ [HQ · P0 · Revisionsregister vor Consumer-Test aktualisieren](../../INTEGRATION.md#hq-3d61414d)
WLD Revisionsregister um World-Schema 1–4, exakten Game/UI-Pin und getrennte World Source/Gameplay/Visual-Revisions ergänzen; kein Repin ohne Freigabe.

↳ [HQ · P0 · #128-Kandidat gegen Game und Studio validieren](../../INTEGRATION.md#hq-d697e9b8)
Schema-4-Editor→Game-Consumer und explizite Mesh-Collision im exakten #128-Kandidatenpaar prüfen; WLD-T01/02/10/34.

↳ [HQ · P0 · Produktionspin nach Freigabe migrieren](../../INTEGRATION.md#hq-b7530974)
Vor einem Produktionspin die tatsächliche v4 World-Kompatibilität und bestehende authored v1–3 Maps prüfen; kein stilles Upgrade.

↳ [ENG · P0 · Nysa Benchmark-Baseline erfassen](../tasks/BASE.md#eng-e0ef80a2)
WLD map/cell/object count, visibility/LOD, extraction, cold/warm load, unique CPU/GPU bytes und frame stalls zur bestehenden identischen Nysa-Kameraroute erfassen; keine neue Benchmark-Baseline.

↳ [ENG · P1 · LOD und Culling visuell/performancebezogen abnehmen](../tasks/BASE.md#eng-be0c88b2)
16/22m near/far und 165/80px color, 240/115px shadow LOD Übergänge bei FOV/Resolution und Cell-Pressure visuell/performancebezogen prüfen; WLD-T28.

↳ [ENG · P0 · RND-01 · GPU-Allokation, Speicherbudget und Retirement vereinheitlichen](../tasks/RND.md#eng-7a184f4b)
Cell Retiring vs Asset physical free: shared leases, GPU fence/timeline completion, no premature free bei overlapping cells; WLD-T23/T24/T36.

↳ [ENG · P0 · RND-02 · Runtime-Chunks und komprimierte Texturen pilotieren](../tasks/RND.md#eng-9c01f91b)
World visual cell chunks und shared dependencies mit canonical gameplay-only closure abgrenzen; kein implizites .map overwrite.

↳ [ENG · P0 · RND-02 · Asset-Streamer mit I/O, Decode und Residency verbinden](../tasks/RND.md#eng-94def849)
WLD cell demand/prefetch/epoch/cancel inputs aufnehmen; IO/Decode/Upload bleibt AST/RND, AssetStreamer queue allein ist keine Residency.

↳ [ENG · P0 · RND-02 · Mip- und Geometry-Residency unter VRAM-Druck steuern](../tasks/RND.md#eng-c963a833)
Shared assets mehrerer Cells, hysteresis, optional visual fallback, Eviction/Retry unter pressure; autoritative Collision bleibt pinned.

↳ [ENG · P1 · RND-03 · Persistente Render Scene und GPU Instance Storage einführen](../tasks/RND.md#eng-c4827120)
WLD persistent object→render instance IDs, dirty transforms/materials/cell activity und actual RenderFrameInfo parity integrieren.

↳ [ENG · P1 · RND-03 · GPU Frustum Culling und Multi-Draw Indirect umsetzen](../tasks/RND.md#eng-68c327bc)
WLD Batch Keys geometry/material/LOD/range/pass/flags, 1k/10k repeated modules, shadow parity und fallback separate draw tests.

↳ [ENG · P1 · RND-03 · Hi-Z Occlusion und fehlerbasierte LODs erweitern](../tasks/RND.md#eng-60779bce)
WLD Cell- und Geometry LOD profile/HLOD/portal metadata; preserve conservative frustum/range behavior, invalidation on cuts, no gameplay collision changes.

↳ [ENG · P1 · RND-06 · Physikalische Atmosphäre, Sonne und Wetter-Datenmodell entwickeln](../tasks/RND.md#eng-c574e3a4)
Typed World EnvironmentProfile / sky sun fog local regions aus WLD konsumieren, visuelle vs gameplay-affecting state explizit.

↳ [ENG · P1 · RND-06 · Terrain Tiles und GPU-Vegetation skalierbar integrieren](../tasks/RND.md#eng-3ad90626)
WLD TerrainTile edge ownership, FoliageSpecies and deterministic per-cell seed/placement, PHY heightfield/mesh and low-preset parity verwenden.

↳ [ENG · P1 · RND-06 · Wasser, nasse Oberflächen, Schnee und Eis als Materialsystem ausbauen](../tasks/RND.md#eng-425bb45b)
WLD surface/water/puddle/snow/ice regions und SurfaceType links, keine Änderung an gameplay collision durch purely visual material.

↳ [ENG · P1 · RND-08 · Renderer-Produktionsgates und Hardware-Matrix abnehmen](../tasks/RND.md#eng-a0b24358)
Frontier/Nysa/Helion exact route/manifest, WLD visibility/extraction/residency/LOD/Terrain budgets im selben Hardware Gate messen.

↳ [ENG · P0 · AST-02 · Formatneutrale Mesh-, Scene- und Resource-Verträge schneiden](../tasks/AST.md#eng-c4143a49)
World authored hierarchy und transform bounds T*Ry*Rx*Rz*S, nonuniform scale/shear policy und stable geometry references absichern.

↳ [ENG · P0 · AST-02 · AST-P03 · Shared Geometry ohne Material-/Tiling-Kopien](../tasks/AST.md#eng-aff4cbc1)
WorldSurfaceResourceKey enthält texture + tiling bits; kompatible overrides müssen shared Geometry behalten, CPU/GPU unique bytes und UV-Varianten prüfen.

↳ [ENG · P0 · AST-03 · AST-P04 · Typisierten Dependency Resolver und Load Plans entwickeln](../tasks/AST.md#eng-269226ed)
WorldPackage dependencies aus Cell/Prefab/Gameplay Marker/Surface/Environment refs resolven; getrennte gameplay-/visual closure.

↳ [ENG · P0 · AST-04 · Bestehende Cooker in versionierte Rezepte und Build Graph integrieren](../tasks/AST.md#eng-d5bcdb3e)
Lore-Cooker recipe/source/working copy/generated outputs trennen; partial layer cook darf .map nicht überschreiben, staged publish.

↳ [ENG · P0 · AST-04 · Lokalen Derived Data Cache mit inkrementeller Invalidierung entwickeln](../tasks/AST.md#eng-f0e79a9a)
Material, collider, spawn, prefab, terrain/cell edits mit granularen WLD dependency invalidation keys; no-op and failed candidate recovery.

↳ [ENG · P0 · AST-05 · Geometry Cooker: LOD, Vertex Packing und Baking-Verträge ausbauen](../tasks/AST.md#eng-06a81c27)
Cooked spatial clusters, cell-local HLOD, bounds/error/LOD variants; compare current original-index-range path, no second GPU selector.

↳ [ENG · P1 · AST-05 · Material-/Shader-Asset-Cook und Surface-Type-Referenzen definieren](../tasks/AST.md#eng-89dd22b8)
World material instance overrides und SurfaceType linkage, texture tiling ohne unnötige geometry copy; Environment metadata separate.

↳ [ENG · P1 · AST-05 · Collision-/Surface-Cook-Vertrag für Render, Physics und Server](../tasks/AST.md#eng-24e48618)
WorldMesh None/inherit/explicit local proxies und terrain seam geometry, stable shape IDs; actual authoring→server closure und visual independence.

↳ [ENG · P0 · AST-06 · Versionierte Asset-Packages und Client-/Server-Closure pilotieren](../tasks/AST.md#eng-adb82a30)
Gameplay-/Visual-World-Package headers, bounds, counts, source/gameplay/visual revisions und server-only closure gemeinsam validieren.

↳ [ENG · P0 · AST-07 · Typisierte Asset Handles, Revisionen und CPU-Leases entwickeln](../tasks/AST.md#eng-dd651d0b)
WorldResource and Cell dependency leases, retirement across overlapping Cells, revision-safe mesh-local BVH and active gameplay pinned.

↳ [ENG · P1 · AST-07 · Transaktionalen Reimport und Hot Reload mit Revision Swap entwickeln](../tasks/AST.md#eng-b3510e93)
World hot reload as candidate revision; stale Cell/Prefab/mesh-BVH result ablehnen, old valid World erhalten.

↳ [ENG · P1 · AST-09 · Prefab-, World-Cell- und HLOD-Cook-Pilot vorbereiten](../tasks/AST.md#eng-ff12cd85)
WLD Source/Prefab/Cell semantics und 16/32/64m Nysa pilot nutzen; AST bleibt Producer von Rezept/DDC/HLOD/closure; keine zweite Cooker-Runtime.

↳ [ENG · P0 · PHY-03 · Gemeinsame Ray-/Shape-/Overlap-Query-API mit Filter und Fehlerstatus schneiden](../tasks/PHY.md#eng-d7a18692)
World spawn seam/support, editor validation and typed interaction/traversal query nutzen common PHY query/error contract.

↳ [ENG · P0 · PHY-03 · PHY-P04 · Static BVH vs. Jolt Broadphase an Legacy-KCC benchmarken](../tasks/PHY.md#eng-4b08e4b2)
World static spatial index and PHY broadphase getrennte consumers derselben canonical source; BVH oracle und 512/4096/16384 collider tests gemeinsam.

↳ [ENG · P0 · PHY-03 · PHY-P03 · Kanonische statische Query-Geometrie für Movement und virtuelle Trefferprüfungen](../tasks/PHY.md#eng-52135e30)
WLD canonical collider/query geometry für alle map adapters und terrain; render cells/LOD beeinflussen Gameplay-Queries nicht.

↳ [ENG · P1 · PHY-06 · Convex-, Compound-, Static-Mesh- und Heightfield-Shapes über Jolt anbinden](../tasks/PHY.md#eng-a57e9fcc)
TerrainTile heightfield/static mesh source und explicit compound modules, seam/rotation/scale contracts mit WLD; no duplicate solver.

↳ [ENG · P1 · PHY-07 · Physics Material Registry und Surface Response aus AST anbinden](../tasks/PHY.md#eng-df81c9b9)
WLD SurfaceType regions mit physics/movement/audio/FX references; visual textures nicht direkt als friction interpretieren.

↳ [ENG · P1 · PHY-10 · PHY-P10a · Cooked Collision Shapes laden und World/Server anbinden](../tasks/PHY.md#eng-f1fec137)
WLD gameplay package canonical shapes/surface/spawn closure laden und im Game/Server vollständig vor Match pinnen.

↳ [ENG · P1 · MOV-06 · Typisierte Traversal Candidates, Motion Curves und sichere Entry/Exit Contracts entwickeln](../tasks/MOV.md#eng-4df24cd6)
Typed WLD traversal anchors aus actual geometry/support/Surface refs, same MOV candidates und blocked exit check in Studio/Movement Lab.

↳ [ENG · P1 · SRV-06 · SRV-P06d · Immutable Map Resource Cache und Warm-Load-Lifetime integrieren](../tasks/SRV.md#eng-1a12182e)
Immutable WorldResource/MapSimulationAsset plus separate WorldInstance, complete active gameplay pinned; visual residency independent.

↳ [ENG · P1 · GPL-07 · GPL-P07g · Gameplay Entity Factory und Prefab-Component-Vertrag vorbereiten](../tasks/GPL.md#eng-942bb6b5)
WLD typed marker/Prefab source refs und CORE schema nutzen; GPL besitzt factory semantics; unsupported modes reject.

↳ [ENG · P0 · CORE-01 · CORE-P03a · Allgemeines readTextFile gegen Seek-/Größen-/Short-Read-Fehler härten](../tasks/CORE.md#eng-984fca49)
Bounded Prototype/.match reader mit maximalen line/record/byte budgets und checked reads unterstützen; WLD-F16.

↳ [ENG · P1 · CORE-03 · CORE-P06a · Component Change Tracking und Mutation Epoch einführen](../tasks/CORE.md#eng-c5e6f6d6)
World dirty hierarchy/object index/render extraction revision tracking; no unmarked mutable pointer change.

↳ [ENG · P1 · CORE-03 · CORE-P06b · Bounded Entity Command Buffers und deterministischen Structural Commit entwickeln](../tasks/CORE.md#eng-c6e89418)
WorldInstance candidate spawn/instantiate and unload commits, stable persistent→runtime mapping, no partial entity/shape.

↳ [ENG · P1 · CORE-03 · CORE-P06c · World-lokale Entity-Hierarchie und Dirty Transform Evaluation schneiden](../tasks/CORE.md#eng-33dd1ef3)
WLD authored parent IDs, keep-local/world and affine/shear contracts; CORE owns evaluation and world-local identity.

↳ [ENG · P1 · CORE-04 · CORE-P07a · Gemeinsame Handle-, Borrow-, Lease- und Retirement-Konventionen definieren](../tasks/CORE.md#eng-18ba151c)
World/cell/mesh BVH leases and epoch/revision-safe retirement; GPU completion remains RND.

↳ [ENG · P1 · CORE-08 · CORE-P09a · Stabile Component Schema IDs und Property Reflection Registry entwickeln](../tasks/CORE.md#eng-52df5ff5)
WLD typed authored components and prefab exposed properties, units/limits/read-only and validation; no automatic runtime handle serialization.

↳ [ENG · P1 · CORE-08 · CORE-P09b · Versionierte Component Serialization und Schema Migration bereitstellen](../tasks/CORE.md#eng-e473ac1b)
WorldSchema v1–4 migration, stable authored IDs and source/gameplay/visual serialization profiles; preserve old schemas.

### 🔎 Quellen / Keywords
[`engine/include/novacore/world/WorldDocument.hpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/include/novacore/world/WorldDocument.hpp) · [`game/include/nemisis/dev/GreyboxWorld.hpp`](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/include/nemisis/dev/GreyboxWorld.hpp) · [`configs/maps/frontier-yard.world.json`](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/configs/maps/frontier-yard.world.json) · [`assets/generated/lore_maps/map_nysa_core.metadata.json`](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/assets/generated/lore_maps/map_nysa_core.metadata.json) · [`engine/src/world/WorldDocument.cpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/world/WorldDocument.cpp) · [`engine/src/world/WorldJson.cpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/world/WorldJson.cpp) · [`cmake/novacore-revision.txt`](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/cmake/novacore-revision.txt) · [`game/src/world/AuthoredWorld.cpp`](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/world/AuthoredWorld.cpp) · [`engine/src/render/CameraCulling.hpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/render/CameraCulling.hpp) · [`engine/src/assets/StaticWorldMesh.cpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/assets/StaticWorldMesh.cpp) · [`engine/src/render/vulkan/passes/mesh/MeshDrawMath.hpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/render/vulkan/passes/mesh/MeshDrawMath.hpp) · [`tools/world_editor/viewport/MeshPicking.cpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/viewport/MeshPicking.cpp) · [`tools/world_editor/construction/RoomTool.cpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/construction/RoomTool.cpp) · [`tools/world_editor/construction/WallTool.cpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/construction/WallTool.cpp) · [`tools/world_editor/tests/EditorContracts.cpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/tests/EditorContracts.cpp) · [`tests/world/authored_world_tests.cpp`](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/tests/world/authored_world_tests.cpp) · [`tools/assets/cook_lore_maps.py`](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/tools/assets/cook_lore_maps.py) · [`game/src/net/MatchRules.cpp`](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/net/MatchRules.cpp) · [`game/src/net/LoreMatchLayout.cpp`](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/net/LoreMatchLayout.cpp) · [`engine/src/render/vulkan/passes/mesh/MeshPass.cpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/render/vulkan/passes/mesh/MeshPass.cpp) · [`tools/world_editor/assets/WorldMeshResources.cpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/assets/WorldMeshResources.cpp) · [`engine/src/render/SpatialIndexRanges.hpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/render/SpatialIndexRanges.hpp) · [`engine/src/render/vulkan/resources/mesh/GpuMeshUpload.cpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/render/vulkan/resources/mesh/GpuMeshUpload.cpp) · [`tools/assets/lore_maps/geometry.py`](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/tools/assets/lore_maps/geometry.py) · [`engine/src/assets/AssetStreamer.cpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/assets/AssetStreamer.cpp) · [`game/src/GameApp.cpp`](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/GameApp.cpp) · [`engine/include/novacore/assets/AssetStreamer.hpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/include/novacore/assets/AssetStreamer.hpp) · [`engine/include/novacore/render/Renderer.hpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/include/novacore/render/Renderer.hpp) · [`engine/include/novacore/render/WorldMeshDraw.hpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/include/novacore/render/WorldMeshDraw.hpp) · [`game/src/dev/DevRangeRenderScene.cpp`](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/dev/DevRangeRenderScene.cpp) · [`engine/src/render/vulkan/passes/world/WorldBoxPass.cpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/render/vulkan/passes/world/WorldBoxPass.cpp) · [`engine/src/render/visibility/GeometryLod.hpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/render/visibility/GeometryLod.hpp) · [`tools/assets/lore_maps/nysa_terrain.py`](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/tools/assets/lore_maps/nysa_terrain.py) · [`tools/assets/lore_maps/nysa_biome.py`](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/tools/assets/lore_maps/nysa_biome.py) · [`tools/assets/lore_maps/field_kit.py`](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/tools/assets/lore_maps/field_kit.py) · [`cmake/Tests.cmake`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/cmake/Tests.cmake)

Keywords: WLD, WorldDocument, Prefab, World Cells, Scene Hierarchy, Mesh Collision, Source Protection, Nysa, Frontier, Helion, Terrain, Foliage, Studio.

---

<a name="kapitel-43"></a>

## 🎧 AUD · Development · Advanced Audio Engine

**Geplant** **Audit 06.12.2026**

> **📌 Arbeitsstand**
>
> 29 neue kanonische Novacore-Tasks · 0/29 abgeschlossen. Sämtliche Implementierungs-/Abnahmeaufgaben offen; die bereits vorhandenen Audio Contracts sind separate Evidenz.

- **Neue Tasks** · 29
- **Neue Subtasks** · 145
- **Offene neue Tasks** · 29

- **AUD Aufgaben dieses Projekts · 0/29** · 0 %

### 🎛️ Ist-Architektur und mathematische Baseline

Die Engine besitzt kein separates `engine/src/audio/CMakeLists.txt`. `engine/src/platform/CMakeLists.txt` registriert `AudioOutput.cpp`. Die öffentliche API ist `open/close/ready/play(span<const int16_t>, unsigned priority)`, App-Thread-only, kopierte Samples, `sampleRate=24000`, `voiceCount=4`. `Playback` hält SDL Device und vier Streams; beim Open `SDL_AUDIO_S16`, 1 Channel, 24 kHz, je Stream Gain `0.95/4 = 0.2375`. SDL mischt und konvertiert. `ready()` ist nur `playback_ != nullptr`. Tatsächliches Deviceformat kann abweichen. Clip-Limit 24.000 Samples = 1 s. Kein eigener Master Limiter, kein Audio-Voice-Handle, keine räumlichen Daten. Headless/SDL-off liefert false; das ist ein wertvoller Silent-Fallback. Der Game-Startup toleriert fehlendes Device. `GameAudio::close()` leert Clips und History, `resetEvents()` nur History.

`GameAudio.cpp` hält 12 `constexpr Sound`-Definitionen mit je zwei Layers (onset/duration, pitch sweep, gefiltertes LCG Noise, exponentieller Decay, amplitude). Fade-in 24 Samples ≈1 ms, Fade-out 96 Samples ≈4 ms bei 24 kHz; tanh und Rundung auf S16. Synthese beim erfolgreichen Open, nicht jedes Tick. `testClips()` prüft deterministische Wiederholung im selben Build, distinct clips, Fade-Kanten und Signal. Kein Beweis cross-platform libm Bitidentität oder Hörqualität.

| Cue | Priorität | Dauer in s | Sample Frames |
| --- | ---: | ---: | ---: |
| Step | 0 | 0,082 | 1968 |
| Land | 1 | 0,190 | 4560 |
| WallLatch | 1 | 0,167 | 4008 |
| Arc | 2 | 0,258 | 6192 |
| Dry | 1 | 0,051 | 1224 |
| Reload | 1 | 0,240 | 5760 |
| Rifle | 2 | 0,170 | 4080 |
| Sidearm | 2 | 0,120 | 2880 |
| Smg | 2 | 0,082 | 1968 |
| Shotgun | 2 | 0,250 | 6000 |
| Hit | 3 | 0,074 | 1776 |
| Elimination | 3 | 0,196 | 4704 |

Rechnung aus den gerundeten Layer-Onsets und -Dauern: Summe 45.120 Mono-Frames = 1,880 s, ×2 Byte = **90.240 Byte = 88,125 KiB** (≈88,1 KiB wie in der Analyse). Kein Heap-/Device-Messwert; Container und temporäre Float-Buffers zusätzlich. Hit ist 74 ms (16+58), nicht 76 ms.

Voice Selection: erster Stream mit `SDL_GetAudioStreamQueued()==0`; sonst niedrigste strikt kleinere Priority, gleicher Priority-Level bei voller Belegung wird verworfen. `SDL_ClearAudioStream`, Put, Flush; auf Streamfehler log/close. Input Queue leer bedeutet weder Mixer-/Device-Tail fertig noch physisch hörbar. Abrupter Cut ist ein zu prüfendes Risiko. Offline Mix, Hardware Loopback und Queue Admission strikt trennen.

### 🧬 Zielverträge: Engine-owned Audio, kein konkurrierender Core

**Schichten:** GPL/MOV/ANM/NET Event Producers → `AudioEventRequest` (Event ID, SoundEvent ID, EntityRef, Life/World revision, SimulationTime, Authority, Parameter) → Admission/Dedup → Asset Lease → samplegenaue Voice → Spatial/DSP → Audio Buses → Device. Headless produziert nur semantische Events; Null/Offline Backend liefert Testtraces. `AudioEngine` bietet init/shutdown/submit, Listener-/Emitter-Update, Stop/Fade, Bus Gain und Diagnostics; keine SDL-/miniaudio-/Steam-SDK-Typen in Game/Studio. Backend-Fassade erhält kompatiblen AudioOutput-Referenzpfad bis Consumer-Gate. `AudioVoiceHandle` (Scope/Index/Generation), `AudioEmitterHandle` und SoundAsset-Lease nutzen CORE Lifetime. World-/Life-Reset stoppt betroffene Sounds, globale UI/Music nach expliziter Policy. DSP Tail verlängert Lease; stale Handles ablehnen.

**Real-time:** App publiziert validierte bounded Commands; Decoder/Acoustic Jobs über CORE Background/IO-Lanes, keine blockierende Arbeit im zeitkritischen Callback. SPSC oder kontrollierte Producer-Aggregation, Kapazitäts-/Overflow-/Coalescing-Policy, vorallokierte Mix-/Voice-/DSP-Scratch-Buffers. No synchronous file IO, logger, arbitrary heap, World query, wait auf normale Jobs oder Device Reopen im Callback. Bibliotheksinterne Locks/Allocation separat messen. Device-State Machine Unavailable → Opening → Running → Reconfiguring/Recovering → Stopping; Callback/Worker zuerst stoppen/joinen, danach Assets freigeben. Resident Clips geräteunabhängig, alte One-shots nicht nachholen, aktive Loops aus gültigem Scope kontrolliert wiederherstellen.

**Timing:** 48 kHz Float32 Stereo als Pilot, 44,1/96 kHz Device-Konversion; Blocks 128/256/512 (2,67/5,33/10,67 ms bei 48 kHz). Device kann andere Framegröße verlangen; Block Adapter, Resampling und Clock Discontinuity prüfen. Monotone Sample Clock mit Mapping aus SRV Simulation Tick / MOV Input Time / NET Remote Presentation Time / ANM Event Time. Sampleoffset innerhalb Block; lokale Prediction geringe Zusatzwartezeit, Remote-Event auf gemeinsamer Timeline, Late Event Policy begrenzt. Fixed-tick catch-up nicht als verspäteten Cue-Burst ausgeben. Audio- und Renderzeiten können sich überlappen; 165 FPS = 6,06 ms Frameintervall ist kein Audio Deadline-Budget.

**Voice Manager:** Scheduled / Playing / Fading / Tail / Virtualized / Finished. Logical Instances getrennt von Physical Voices. Kandidaten 32/64/128 physische Voices, bis 1024 logische nur synthetischer Stress; Concurrency Groups, Audibility, Age, Category, stable tie-break, Schutz wichtiger Feedback-Kategorien. 5–10-ms Fade als Kandidat, kein festes Design. Virtual Loops schreiten samplezeitlich fort, ausstehende One-shots nach Ablauf nicht nachspielen. Voice-/DSP-Tail Memory begrenzen. Quality-Level darf keine unvereinbarte Veränderung der Gameplay Audio Relevanz bewirken.

**Mix:** hierarchische Master/Character/World/Environment/UI/Music/Voice Busse, validierte Parent-/Send-/DSP-Graphen ohne Zyklen, Gain/Mute und Ramp am Block Boundary, gemeinsame Reverb Sends, RMS/Peak/Clip/Underrun. Float32 Headroom, Output Limiting und Dynamic-Range-Profile mit tatsächlicher Latenzmessung. Slider-Amplitude 0..1, dB = 20 log10(g), zero = mute; nicht mit physischem dB SPL verwechseln. Presets und Accessibility vom Owner abnehmen.

**Assets:** AST SoundAsset GUID, ContentRevision, rate/channels/frameCount/encoding/loop/loadPolicy, SourceHash/Rights/Recipe/DDC; SoundEvent bindet Variants, Bus, SpatialProfile, Parameter und One-shot/Loop. WAV/PCM, FLAC als erste Quellen; miniaudio unterstützt WAV/FLAC/MP3, Vorbis optional separater Decoder, Opus für späteren Media Path. Bounded Decode (Frame-/Byte-/Channel-/Duration-Limits), transaktionale Publication; immutable gemeinsamer Clip Cache, Lease bis Tail. Bei 48 kHz PCM S16 mono/stereo = 96/192 kB/s (5,76/11,52 MB/min), Float32 mono/stereo = 192/384 kB/s (11,52/23,04 MB/min), dezimal; keine reale Speicherdiagnose. Kurze Gameplay Cues preladen, lange Ambience/Music streamen. IO/Decode Workers und bounded Ring Buffers, Watermarks, EOF/Loop/Seek/Cancel, definierte Silence/Recovery bei Underrun; niemals synchrones IO im Callback. AST VFS/Leases und WLD Cells weiterverwenden.

### 🎧 Spatialization & Acoustic World

Listener: stabile `gameplayEyePosition` plus gültige Blickrichtung, nicht unkontrolliert kosmetische Head Bob/Shake-Offsets. Emitter: EntityRef, Position/Forward/Velocity, SpatialProfile, Region, World/Life/Presentation Revision. RH/Y-up/+Z Gameplay Forward und Backend-Konvention testen (links/rechts/vorne/hinten/oben, Rotation, degenerate Up/Forward, Teleport); kein globaler Axis Hack. Immutable Snapshot pro aktualisierter Source; separate Audio-Relevance vom Render Frustum. Source Types: 2D UI/Music, listener-relative local, World Point, Area/Region. Referenz Stereo: gL=sqrt((1-p)/2), gR=sqrt((1+p)/2) für p∈[-1,1]; gL²+gR²≈1. Keine HRTF daraus ableiten. Distance Curves, Directivity, reference/max distance, spatial blend, optionale Doppler-Policy und glatte Parameter-Ramps explizit definieren; Teleport/Korrektur kein künstlicher Pitch-Sprung.

HRTF = richtungsabhängige binaurale Filter; Steam Audio als optionaler Adapter, nicht zweiter Device Mixer. SDK-/HRTF-/SOFA-Dataset-Pins und Rechte, Frame Size, Filter-Interpolation/Tails und CPU-Budget messen. Stereo/Mono-Fallback und kein doppeltes Spatializing. Numerische Impulsantwort plus echte Kopfhörer-Hörtests (links/rechts, vorne/hinten, Höhe, Bewegung, mehrere Sources); generische HRTF ist nicht für jedes Gehör gleich geeignet. Kein behaupteter hörbarer Vorteil ohne Messung.

Akustische Geometry ist nicht Gameplay Collision. Massive Architektur, offene Durchgänge, Türzustand, dekorative Meshes, unsichtbare Bounds, Foliage und Terrain erhalten explizite Acoustic Policy. `AcousticMaterial` mit frequenzbandbezogener Absorption/Transmission und Scattering; referenzierte Daten/Designwerte validieren, nicht aus Texturen erraten. Direct Sound, Transmission, Occlusion und indirekte Pfade getrennt. PHY/WLD liefern räumliche Query-Grundlagen und Revisionen; AUD bildet Acoustic Scene. Budgetierte Queries auf read-only Snapshots außerhalb Callback, Ergebnisse glätten und veraltete Revisionen verwerfen. WLD Room/Portal IDs wiederverwenden, nicht zweiten Raumgraph. Outdoor/Indoor/Connected-Room Fixtures, dynamische Tür und Übergang, parametrisches Reverb zuerst; IR-Convolution, Early Reflections, Steam Audio Reflection/Pathing und Baked Probes erst als gemessene Kandidaten. AST Recipe mit Geometry/Material/SDK-Hash, WLD Cell Residency und bounded Probe Leases; kosmetischer Bake ändert Gameplay-Fingerprint nicht automatisch. Kein visuelles Culling als Audio-Gate.

Audio Environment Regions: Global/Local Ambient, Point/Area, Weather, Reverb, Transition; World Time/Day-Night aus WLD. Nysa und Helion als kleine reale Piloten; sieben Maps erhalten später kuratierte Sound-Design-Profile, keine fertigen Soundtracks behaupten. Fallbacks bei fehlenden Probes und Asset-Pressure explizit. Audio Consumer und World Cells teilen Leases, kein Clip-Freigeben wenn andere Cell/Voice ihn braucht.

### 🔬 Belegte Ausgangslage und Revisionskette

Engine `b1d639714f68d0d472e1cf8e9c56786522a390ef` · Game `2abcee7e51987c221c7bb60c9b6f2874d54ce116` · Game/UI-Pin `4957f2de14a10a8a49c74bc18d77e3904e5375bf` · Audit 06.12.2026. Nur Quellcode-/vorhandene CI-Evidenz, keine neue Implementierung, Geräte- oder Hörabnahme.

- Engine-Audio-Header und CPP sind auf Main und dem Game-Pin **bytegleich**: `AudioOutput.hpp` Blob `253e504ecf81dcf761dcdb0fb8534741096e1815`, `AudioOutput.cpp` Blob `0b5865fa7849234542309f0ed90511e84930484c`. Das bestätigt nur diese Dateien, nicht identische SDL-/Build-/Hardware-Konfigurationen.
- `nemisis_game_audio_tests` bestand in den veröffentlichten Headless-Job-Logs vom **04.12.2026** unter Ubuntu Clang (0,01 s) und Windows MSVC (0,04 s); beide Suites 59/59. Laufzeit des Tests ist keine Audiolatenz. Quellen: [CI Ubuntu Job 145109750763](https://github.com/YoungJibbit95/Nemisis/actions/runs/47352905805/job/145109750763) · [CI Windows Job 145109750548](https://github.com/YoungJibbit95/Nemisis/actions/runs/47352905805/job/145109750548).
- CMake registriert `nemisis_game_audio_tests` ohne `--device`. `deviceSmoke()` ist separater Testpfad: Open, vier Silence-Voices, gleichpriorisierte Ablehnung, höhere Priority, Play/Close/Reopen. Er wurde hier nicht neu ausgeführt; auch die CI-Nachweise bestätigen ihn nicht.
- Native Studio CI bleibt gesondert offen: [Run 47352905858](https://github.com/YoungJibbit95/Nemisis/actions/runs/47352905858), „Editor exited before construction“. Keine Audio-Ursache daraus ableiten.
- `vcpkg.json` deklariert miniaudio; Integrations-README beschreibt Paketverfügbarkeit, nicht laufenden Consumer. Kein produktiver miniaudio-, HRTF-, Acoustic- oder Voice-Chat-Consumer nachgewiesen. [`vcpkg.json`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/vcpkg.json) · [`docs/integrations/README.md`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/docs/integrations/README.md).

---

### AUD-00 · Baseline & Diagnostics

Reproduzierbare aktuelle Code-/Device-/Cue-Baseline, Trace und offene Hardware-Gates.

- **Neue Aufgaben · 0/1** · 0 %

↳ [ENG · P0 · AUD-00 · AUD-P01a · AudioOutput-Baseline und Offline-/Device-Diagnostik erfassen](../tasks/AUD.md#eng-45c1446c)
AudioOutput: 24 kHz S16 Mono, vier SDL-Streams, 1 s Limit, Gain 0,2375. CTest ruft --device nicht auf.
Abnahme: AUD-T01–05, T06–08: Baseline reproduzierbar, keine behauptete Hardwareabnahme aus Headless-CI.

**Konkrete Schritte:**
- Audio-ABI, SDL-Buildoptionen, tatsächliches Deviceformat und Headless-Pfad erfassen
- 12 Referenzclips mit Samplezahl, Peak, Hash und Fade-Grenzen als Same-Build-Fixtures sichern
- CTest-Contract und separaten --device-Smoke als getrennte Lanes ausweisen
- Queue Acceptance, Input/Output-Buffer und physische Loopback-Latenz getrennt messen
- Trace mit Engine-, Game-, Consumer-Pin und Hardwareprofil archivieren

---

### AUD-01 · Correctness Foundation

Event-Identity, Legacy Voice Selection, Preemption, Reset und Device Failure absichern.

- **Neue Aufgaben · 0/3** · 0 %

↳ [ENG · P0 · AUD-01 · AUD-P03a · Bestehenden SDL-Voice-Pfad gegen falsche Idle-Erkennung und harte Preemption absichern](../tasks/AUD.md#eng-e14bd59e)
SDL_GetAudioStreamQueued zählt Input Bytes, nicht physische Completion; gleiche Priorität wird bei voller Queue abgelehnt.
Abnahme: AUD-T06–09: klare Admission-Resultate, keine falsche Behauptung über hörbares Ende.

**Konkrete Schritte:**
- Input-/Output-Queue-Semantik und physische Completion getrennt dokumentieren
- Reproduzierbaren Saturation-/Equal-Priority-Test mit kontrolliertem Backend erstellen
- Legacy Selection deterministisch machen und kontrollierte Übergangspolitik spezifizieren
- Drop/Preempt/DeviceFailure getrennt ausgeben und abruptes Clear in Referenztests sichtbar machen
- Bestehenden AudioOutput-Vertrag als Fallback erhalten bis neuer Mixer abgenommen ist

↳ [ENG · P0 · AUD-01 · AUD-P02a · Audio Event Request als typisierten Consumer gemeinsamer Gameplay-Events definieren](../tasks/AUD.md#eng-edc58c6e)
Bitset<cueCount> verliert Anzahl, Emitter, Position, Seite und Zeit; lastTick ist keine Event-ID.
Abnahme: AUD-T11–16: eindeutige Event-Identität, kein zweiter Gameplay-Event-Bus.

**Konkrete Schritte:**
- Bestehende GPL/NET Event Identity und World-/Life-Generation übernehmen
- SoundEventId, EmitterRef, SimulationTime, Authority und Parameter als typisierte Projektion definieren
- Admission-, Dedupe-, Drop- und Late-Policy mit begrenzter History spezifizieren
- Mehrere gleichartige Events pro Tick und absichtliche Land-Marker-Dedupe auseinanderhalten
- Offline Event Sink und Fixtures mit Replay und Lifecycle-Wechsel definieren

↳ [ENG · P0 · AUD-01 · AUD-P04a · Device Failure und sicheren SDL-Startup-/Shutdown-Vertrag härten](../tasks/AUD.md#eng-6fe64d77)
Bei Streamfehler close(); GameApp öffnet nur beim Startup. RAII und Silent-Fallback erhalten.
Abnahme: AUD-T02–05: kontrollierter Ausfall und Recovery; kein blockierender Retry im Tick.

**Konkrete Schritte:**
- Initialisierung jeder Stream-/Bind-/Resume-Stufe mit Fault Injection prüfen
- SDL Subsystem Ownership bei mehreren Consumern und Teilinitialisierung kontrollieren
- Fehlerzustand und Device-ready getrennt vom allgemeinen Audio-Service behandeln
- Reopen/Retry außerhalb Gameplay und Callback planen, ausstehende One-shots nicht nachspielen
- Close, wiederholtes Open, Shutdown und fehlendes Device testen

---

### AUD-02 · Audio Runtime & Backend

SDL Referenz, miniaudio Evaluation, Backend-Fassade und Null/Offline.

- **Neue Aufgaben · 0/2** · 0 %

↳ [ENG · P0 · AUD-02 · AUD-P03b · SDL-Referenz und miniaudio-Backend-Piloten vergleichen](../tasks/AUD.md#eng-db361d92)
miniaudio ist in vcpkg deklariert, aber kein produktiver Consumer nachgewiesen. SDL bleibt Referenz.
Abnahme: Backend-Entscheidung mit AUD-T01–05, T32, T34 und nachvollziehbaren Messwerten, nicht Paketpräsenz.

**Konkrete Schritte:**
- A SDL+eigener Mixer, B SDL+miniaudio-Bausteine, C miniaudio Runtime/Device mit identischen Offline-Fixtures vergleichen
- Source Pin, ABI, Lizenzen und transitive Buildabhängigkeiten erfassen
- Device Format/Latency, CPU Allocation, Decode und tatsächlichen Consumer messen
- OpenAL Soft nur als begrenzten Vergleich bei Bedarf evaluieren
- Eine produktive Device-Owner-Architektur wählen und überzähligen Pilot entfernen

↳ [ENG · P0 · AUD-02 · AUD-P03c · Allgemeine AudioEngine-Fassade und Null-/Offline-Backend bereitstellen](../tasks/AUD.md#eng-9ef30fbf)
Platform AudioOutput kennt nur open/close/play/ready und rohe PCM-Spans.
Abnahme: AUD-T01–05, T09: optionale Audio-Hardware, stabile Fassade, kein SDL-/SDK-Typ im Gameplay.

**Konkrete Schritte:**
- Öffentliche AudioConfig, SubmitResult, Device Status, Voice/Emitter/Bus API ohne Backend-Typen definieren
- Null Consumer für headless Event-Traces und Offline-Mixer für numerische Tests entwickeln
- Bestehende AudioOutput-Aufrufe über Kompatibilitätsadapter erhalten
- Initialisierung und Teardown an CORE Runtime Service Lifecycle anbinden
- Client und Studio über dieselbe öffentliche Fassade bauen

---

### AUD-03 · Real-time Processing

Sample Clock, Bounded Queues, vorallokierte Buffers, Callback und Device State Machine.

- **Neue Aufgaben · 0/3** · 0 %

↳ [ENG · P0 · AUD-03 · AUD-P04b · Sample Clock und blockgenaues Audio Scheduling entwickeln](../tasks/AUD.md#eng-6f69b357)
Fixed tick und SDL-Queue-Zeit sind heute direkt gekoppelt. Sample clock fehlt.
Abnahme: AUD-T05, T16, T34: kein Gameplay-Zeitdrift, reproduzierbare Sample Scheduling Resultate.

**Konkrete Schritte:**
- 48 kHz Float32 Stereo als Pilotformat wählen, 44,1/96 kHz Device-Konversion absichern
- 128/256/512 Frames mit variablen Callbackgrößen und Block Adapter evaluieren
- Monotone Mixer Sample Clock mit Simulation-/Presentation-Time-Mapping definieren
- Innerhalb eines Blocks Startoffset sowie bounded Late-/Catch-up-Policy definieren
- Frame Hitches, Pause/Resume, Rate Change und Drift mit Offline-Referenz prüfen

↳ [ENG · P0 · AUD-03 · AUD-P04c · Bounded Audio Command Queue und Echtzeit-Ownership umsetzen](../tasks/AUD.md#eng-0e6f016a)
GameAudio::onTick ruft SDL Queue/Clear/Put/Flush direkt auf dem Application Thread auf.
Abnahme: AUD-T16, T34: bounded Workload, keine Blockierung der autoritativen Simulation durch Mixer.

**Konkrete Schritte:**
- SPSC oder explizit kontrollierte Producer-Aggregation aus CORE Queue-Vertrag wählen
- Feste Kapazitäten in Commands/Bytes und priorisierte Overflow-/Coalescing-Policy definieren
- Preallocated Voice/DSP/Mix Scratch und sichere Snapshot-Publication etablieren
- Im zeitkritischen Pfad keine IO, Logger, World Locks, Backend-Reopen oder beliebige Heap Allocation zulassen
- Queue Pressure, ThreadSanitizer geeigneter CPU-Pfade und Shutdown-Races testen

↳ [ENG · P0 · AUD-03 · AUD-P04d · Audio Device State Machine und Formatwechsel im neuen Backend integrieren](../tasks/AUD.md#eng-96bee80a)
Device Output bleibt eigener zeitkritischer Backend-Thread, Recovery außerhalb Callback.
Abnahme: AUD-T03–05, T15: reproduzierbare Recovery ohne Hänger oder Replay alter One-shots.

**Konkrete Schritte:**
- Unavailable/Opening/Running/Reconfiguring/Recovering/Stopping als explizite Zustände definieren
- Device Added/Removed/Format Changed und Suspend/Resume als Service Events konsumieren
- Callback beenden/joinen vor Freigabe von Assets oder DSP State
- Gültige Resident Assets behalten, aktuelle Loops nach Scope neu binden und alte One-shots verwerfen
- Windows/Linux sowie kabelgebundene, USB und Bluetooth-Profile getrennt abnehmen

---

### AUD-04 · Audio Asset Pipeline

Decoder, SoundEvent, Provenance, AST Cooking und gemeinsame Resident Clips.

- **Neue Aufgaben · 0/3** · 0 %

↳ [ENG · P1 · AUD-04 · AUD-P05a · SoundAsset- und SoundEvent-Schemas in AST integrieren](../tasks/AUD.md#eng-8f890544)
Heute werden 12 PCM-Clips pro GameAudio::open synthetisiert, keine allgemeine Asset Definition.
Abnahme: AUD-T29–30, T35: keine parallele Registry, versionierte validierte Audio Assets.

**Konkrete Schritte:**
- Sample Rate, Channels, Frame Count, Encoding, Loop Range, Revision und Load Policy typisieren
- SoundEventId, Bus, Spatial Profile, Variants und Parameter als validierte Definitionen modellieren
- AST GUID, Source Hash, Recipe, Rechte und Dependency Closure weiterverwenden
- Unbekannte Referenzen und nicht endliche/ungültige Werte vor Veröffentlichung ablehnen
- Prozedurale Referenzclips als eigenes reproduzierbares Asset-Profil registrieren

↳ [ENG · P1 · AUD-04 · AUD-P05b · Bounded Audio Decoder und Offline-Cook-Rezepte entwickeln](../tasks/AUD.md#eng-b16f5a2b)
WAV/FLAC/MP3 Decoder Kandidat miniaudio; Vorbis gegebenenfalls separater Adapter. Kein aktueller Sound-Dateiloader.
Abnahme: AUD-T29–30: kein Partial Publish, unterstützte Formate und Limits dokumentiert.

**Konkrete Schritte:**
- WAV PCM und FLAC als erste Fixture-Formate prüfen, weitere Codecs ausdrücklich evaluieren
- Header, Sampleformat, Channel Count, Dauer, Loop Points und kumuliertes Bytebudget validieren
- Malformed/Truncated Assets und Decoderfehler kontrolliert zurückweisen
- Resampling/Normalisierung und optionalen Codec mit versioniertem AST Recipe und DDC betreiben
- Deterministische Offline-Referenz und Decoder-CPU-/Memory-Metriken erfassen

↳ [ENG · P1 · AUD-04 · AUD-P05c · Shared Audio-Clip-Cache und revisionssichere Leases anbinden](../tasks/AUD.md#eng-e78a0f0c)
GameAudio clips_ ist per Instanz; Reopen synthetisiert erneut, Asset Lifetime nicht vom Device getrennt.
Abnahme: AUD-T09, T15, T30, T31: keine veralteten Pointer, keine unnötigen Clipkopien.

**Konkrete Schritte:**
- Immutable cooked PCM/Compressed Records einmal je Asset Revision resident halten
- Voice- und DSP-Tail-Leases auf AST/CORE Lifetime aufbauen
- Hot Reload neue Revision publizieren, laufende alte Voices kontrolliert auslaufen lassen
- CPU-Memory-Domains für Resident Clips, Decoder und DSP Scratch getrennt messen
- Budget- und Release-Tests mit Mehrfachinstanzen und Device Reopen durchführen

---

### AUD-05 · Voice Management & Mixing

Voice Handles, Concurrency, Virtualisierung, Buses, DSP und Settings.

- **Neue Aufgaben · 0/5** · 0 %

↳ [ENG · P1 · AUD-05 · AUD-P05e · Generational Voice Handles und vollständigen Playback-Lifecycle implementieren](../tasks/AUD.md#eng-ce4abf24)
play() gibt nur bool zurück; kein individueller Voice State oder Stop/Loop.
Abnahme: AUD-T08–10, T15: kontrolliertes individuelles Playback ohne stale handles.

**Konkrete Schritte:**
- AudioVoiceHandle mit Engine-/Device-Scope und Generation definieren
- Scheduled/Playing/Tail/Fading/Finished Zustände und exakte Sampleposition abbilden
- Stop/Fade/Parameter Commands und Idempotenz implementieren
- Asset Lease bis zum Ende von Playback und DSP Tail erhalten
- Handle Reuse, stale commands, Scope Reset und Release prüfen

↳ [ENG · P1 · AUD-05 · AUD-P05f · Voice Admission, Concurrency Groups und kontrolliertes Stealing entwickeln](../tasks/AUD.md#eng-5fc1c954)
Vier SDL Voices mit Prioritäten 0–3; bei gleicher Priorität im vollen Pool Ablehnung.
Abnahme: AUD-T06–10, T34: nachvollziehbare bounded Voice Selection, keine Fairnessänderung durch bloße Quality-Stufe.

**Konkrete Schritte:**
- Legacy Prioritäten als Baseline dokumentieren und semantische Kategorien einführen
- Physical/Logical Voice Caps, Gruppenlimits und wichtige Feedback-Reservation definieren
- Gleiche Priorität, Age, Audibility und stabile Tie-break Policy testen
- Stealing mit begrenztem Fade/Tail-Reserve statt hartem Cut evaluieren
- Admission/Drop/Preempt pro Event protokollieren und 32/64/128 Profile benchmarken

↳ [ENG · P1 · AUD-05 · AUD-P05g · Logische Sound Instances und Virtualized Loop Playback entwickeln](../tasks/AUD.md#eng-5cb17e29)
Kontinuierliche Voices und Virtualisierung fehlen.
Abnahme: AUD-T10, T15, T34: Loop-Kontinuität und bounded Lifetime.

**Konkrete Schritte:**
- Logical- und Physical-Voice-Speicher getrennt budgetieren
- Virtualized Loop Sampleposition und gültige Loop Region fortführen
- Ausgelaufene One-shots nicht verspätet neu starten
- Reactivation mit kontrolliertem Gain-/DSP-State und ohne doppelte Voice organisieren
- Stress mit 64/256/1024 logischen Instanzen und Scope-Wechsel durchführen

↳ [ENG · P1 · AUD-05 · AUD-P05h · Hierarchische Audio Busse und typisierten DSP Graph entwickeln](../tasks/AUD.md#eng-71b80897)
Aktuell 0,95/4 fester Stream Gain; kein Bus-Graph oder individueller Gain.
Abnahme: AUD-T32, T34: korrekter Mix, bounded Graph und keine unerlaubten Callback-Allokationen.

**Konkrete Schritte:**
- Master, Character, World, Environment, UI, Music und Voice-Busse mit stabilen IDs definieren
- Gain/Mute, Parent, Send, Effect Chain und Budget validieren
- Graph-Zyklen ablehnen, vorbereiteten Graph an Blockgrenze publizieren
- Gemeinsame Reverb Sends statt unnötiger per-source Vollinstanzen ermöglichen
- Offline Summe, Gain, Routing und Graph Reload als analytische Fixtures prüfen

↳ [ENG · P1 · AUD-05 · AUD-P05i · Master Processing, Metering und Dynamic-Range-Profile evaluieren](../tasks/AUD.md#eng-116a04d5)
Synthetische Samples sind tanh-begrenzt, kein dynamischer Master Limiter im alten Pfad.
Abnahme: AUD-T32, T34: numerisch gültiger Output und dokumentierte Latenz, keine Hörabnahme ohne Hardware.

**Konkrete Schritte:**
- Float32 Mixing, Finite-Checks und definierte Ausgabegrenzen prüfen
- Gain-Ramps, RMS/Peak-Metering und geeigneten Output Limiter evaluieren
- Lookahead/Latenz des Limiters ausdrücklich messen
- Standard und reduzierte Dynamikprofile mit identischen Testsignalen vergleichen
- Clipping, Summation, Silence und Audio Callback Deadline prüfen

---

### AUD-06 · Spatial Audio

Listener/Emitters, Coordinate Adapter, Attenuation, Stereo und optional HRTF.

- **Neue Aufgaben · 0/3** · 0 %

↳ [ENG · P1 · AUD-06 · AUD-P06a · Listener-/Emitter-Handles und Coordinate Adapter definieren](../tasks/AUD.md#eng-6347fb28)
AudioOutput besitzt keine Position, Orientierung, Geschwindigkeit oder Emitter Identity.
Abnahme: AUD-T17, T21: Links/Rechts/Oben/Hinten korrekt, keine Cross-World-Emitter.

**Konkrete Schritte:**
- World-space Position, Forward/Up, Velocity, World Revision und Presentation Time typisieren
- RH/Y-up/+Z Gameplay Forward und Backend-Achsen explizit abbilden
- Emitter Scope und Stable Handle an CORE/World Lifetime binden
- Invalid/degenerate Orientation, Teleport und Reset als Fixture definieren
- Listener-/Emitter-Publication als immutable Snapshot an Audio übergeben

↳ [ENG · P1 · AUD-06 · AUD-P06b · Stereo Spatializer und validierte räumliche Sound Profiles entwickeln](../tasks/AUD.md#eng-4f4921e3)
Mono Queue hat keine Distance Attenuation oder Directivity.
Abnahme: AUD-T17–19: korrekte Kanäle, endliche Gains, klarer Stereo-Fallback.

**Konkrete Schritte:**
- Equal-power Panning als analytische Referenz implementieren
- Distance Curve, Reference/Max Distance, Spatial Blend und optionale Directivity definieren
- 2D UI/Music, listener-relative, World Point und Area/Region unterscheiden
- Parameter-Ramps und optionalen Doppler mit Teleport-Reset evaluieren
- Stereo-Signalparität und ungültige Parameter testen

↳ [ENG · P1 · AUD-06 · AUD-P06c · Optionalen HRTF-Spatializer mit Steam Audio evaluieren](../tasks/AUD.md#eng-c84a83fb)
Keine HRTF im aktuellen Runtime-Code. Steam Audio als optionaler DSP-/Acoustic-Kandidat.
Abnahme: AUD-T20, T34, T36: numerische und getrennte tatsächliche Hörabnahme, keine garantierte Verbesserung für jedes Gehör.

**Konkrete Schritte:**
- Exakten SDK-Pin, Apache-2.0- und HRTF/SOFA-Dataset-Rechte prüfen
- DSP Frame Size und Sample Rate an Block Adapter anbinden
- Richtungsinterpolation, HRTF Filter/Tails und Budget pro Voice messen
- Stereo-Fallback bei fehlender Unterstützung ohne doppelte Spatialization sicherstellen
- Kopfhörer-Hörtest links/rechts, vorne/hinten, Höhe und Rotation mit mehreren Quellen durchführen

---

### AUD-07 · Gameplay & Movement Audio

Surface, bestätigte Kontakte, Movement Loops und Action Timeline.

- **Neue Aufgaben · 0/1** · 0 %

↳ [ENG · P1 · AUD-07 · AUD-P07a · Gemeinsamen Surface-Audio-Contact-Vertrag definieren](../tasks/AUD.md#eng-28b309d9)
Physics SurfaceKind ist Floor/Wall/Ramp usw., nicht akustisches Material; Ground-ID und Kontaktinformationen vorhanden.
Abnahme: AUD-T22–24: korrekte gemeinsame Surface Identity, kein Audio-eigener Physics State.

**Konkrete Schritte:**
- AST/WLD SurfaceTypeId und PHY Contact Result referenzieren statt neue Material Registry
- Kontaktart, Position, Normal, Seite, Intensität und Zeit typisieren
- Fallback für unbekannte Oberfläche sowie Support-relative Kontaktposition definieren
- ANM Foot Marker nur als Timing/Presentation nutzen, PHY bestätigt die Oberfläche
- Surface Mapping für Metall, Beton, Stein, Kies, Erde, Gras, Holz, Wasser, Schnee, Eis als geplante Library dokumentieren

---

### AUD-08 · Acoustic World

Acoustic Materials, Queries, Rooms, Reverb und optionale Probe Bakes.

- **Neue Aufgaben · 0/4** · 0 %

↳ [ENG · P1 · AUD-08 · AUD-P08a · Akustische Material- und Geometry-Policies im World Contract ergänzen](../tasks/AUD.md#eng-0f13a5fb)
Keine Acoustic Materials oder Occlusion. Gameplay Collision ist nicht identisch mit akustischer Geometrie.
Abnahme: AUD-T26–28: keine implizite akustische Wand aus reinem Gameplay Collider.

**Konkrete Schritte:**
- AcousticMaterialId mit frequenzbandbezogener Absorption/Transmission und Scattering validieren
- Massive Wände, Öffnungen, Türen, dekorative Meshes und unsichtbare Gameplay-Grenzen explizit klassifizieren
- World Object/Material-Revisions und akustische Geometry-Cook-Inputs aus WLD beziehen
- Quellen, zulässige Parameter und Consumer-Kompatibilität dokumentieren
- Analytische Outdoor/Indoor/Connected-Room Fixtures erstellen

↳ [ENG · P1 · AUD-08 · AUD-P08b · Budgetierte Direct Sound-/Occlusion-Queries außerhalb des Audio-Pfads entwickeln](../tasks/AUD.md#eng-de2be121)
Keine räumlichen Audio Queries. WLD/PHY planen gemeinsame Spatial Structures.
Abnahme: AUD-T26, T34: gültige akustische Updates ohne blockierende Mixer-Arbeit.

**Konkrete Schritte:**
- Nur akustisch relevante Geometrie in geeignete Query-Filter aufnehmen
- Direct/Transmission/Occlusion Ergebnisse als versionierten immutable Snapshot erzeugen
- Query Budget, Update Cadence und Ergebnisalter unabhängig vom Render Cone definieren
- Filter-/Gain-Wechsel geglättet übernehmen, keine World Query im Callback
- Türwechsel, veraltete World Revision und fehlende Daten gegen konservativen Fallback testen

↳ [ENG · P1 · AUD-08 · AUD-P08c · Acoustic Rooms, Portals und Reverb Sends integrieren](../tasks/AUD.md#eng-a38439a8)
WLD Room/Portal ist geplanter gemeinsamer Vertrag; keine Audio Rooms im Ist-Pfad.
Abnahme: AUD-T27, T34: kontrollierte Raumübergänge und bounded DSP-Tails.

**Konkrete Schritte:**
- World Room/Portal IDs und dynamische Door State Referenz übernehmen
- Parametric Reverb als einfacher Pilot mit begrenzten Sends/Tails entwickeln
- Room Transition und Listener/Emitter Membership validieren
- Convolution Reverb als optionalen Qualitätsvergleich mit IR-Provenance messen
- Offene/geschlossene/verbundene Raum-Fixtures und Crossfade prüfen

↳ [ENG · P2 · AUD-08 · AUD-P08d · Steam Audio Acoustic Bake und versionierte Probe Cells evaluieren](../tasks/AUD.md#eng-67984852)
Baked reflection/pathing und Probes sind SDK-Kandidaten, keine vorhandenen Novacore-Features.
Abnahme: AUD-T28, T34: optionale Adoption erst nach Bake-/Runtime-/Licensing-Gate.

**Konkrete Schritte:**
- Acoustic Bake Inputs und Source/Geometry/Material/SDK-Revisionen in AST Recipe definieren
- Probe Batches und Cell Dependencies aus WLD ableiten
- Baked vs. real-time reflections/pathing anhand kleiner Fixtures vergleichen
- Acoustic Residency/eviction und stale probe fallback kontrollieren
- CPU-/Memory-/Bake-Kosten und tatsächliche Hörqualität separat dokumentieren

---

### AUD-09 · Environment & Streaming

Ambient Regions, Decoder Streaming, Cell Residency, optionale Music.

- **Neue Aufgaben · 0/2** · 0 %

↳ [ENG · P1 · AUD-09 · AUD-P09a · Bounded Audio Streaming und Decoder Ring Buffers integrieren](../tasks/AUD.md#eng-d7425744)
Aktuell maximal 1 s PCM, kein Streaming. Längere Assets benötigen IO außerhalb Callback.
Abnahme: AUD-T31, T34: bounded IO und kontrollierter Underrun mit Telemetry.

**Konkrete Schritte:**
- Resident/Stream/Hybrid Load Policies und Read-/Decode-Budgets festlegen
- VFS Range Reads, Decoder Jobs und preallocated Ring Buffers anbinden
- Low/High Watermarks, EOF, Loop/Seek und Cancellation definieren
- Underrun mit definierter Silence-/Recovery-Policy statt synchronem Read behandeln
- 0/2/8/16 Streams und Storage-Hitch/Device-Reopen stressen

↳ [ENG · P1 · AUD-09 · AUD-P09b · Audio Environment Regions und World Cell Residency anbinden](../tasks/AUD.md#eng-b1f52599)
Keine Ambient Region/Loop API im Audio-System. WLD Environment Profiles sind gemeinsame Quelle.
Abnahme: AUD-T15, T27–31: keine zweite World Clock oder Asset-Residency.

**Konkrete Schritte:**
- Global/Local/Ambient/Area/Point/Weather/Reverb-Regionen typisieren
- Region Blend, Emitter Membership und gültige World Time übernehmen
- Cell Requests und gemeinsame Audio Asset Leases über AST/WLD koordinieren
- Audio-Relevance von GPU-Visibility trennen, World Reset kontrolliert ausblenden
- Map-Wechsel, Regiongrenze und Residency Pressure testen

---

### AUD-11 · Studio Audio Authoring

Content-/World-/Diagnostics-Views, SoundEvent und tatsächliche Preview.

- **Neue Aufgaben · 0/1** · 0 %

↳ [ENG · P1 · AUD-11 · AUD-P01c · Audio Trace, Mixer-Metriken und blockbasierte Echtzeit-Diagnostics bereitstellen](../tasks/AUD.md#eng-d23fe0df)
audio_queued protokolliert Queue Acceptance, keine tatsächliche hörbare Wiedergabe.
Abnahme: AUD-T34, T36: keine Audio-Performance-Behauptung nur aus CTest-Zeit oder Queue Acceptance.

**Konkrete Schritte:**
- Event admitted/scheduled/mixed/finished/dropped getrennt mit IDs protokollieren
- Queue High-Water, Physical/Virtual/Preempted Voices, DSP-Tails und Underruns messen
- Device Format/Block Size, Callback P50/P95/P99/max und Jitter erfassen
- Callback-Telemetry über begrenzte lockfreie/RT-geeignete Übergabe exportieren
- Software-Latenz und physische Loopback-Messung getrennt im Report darstellen

---

### AUD-12 · Production Acceptance

Offline/Device/Hörtests, 6v6, Soak, Performance, Studio-to-Game.

- **Neue Aufgaben · 0/1** · 0 %

↳ [ENG · P0 · AUD-12 · AUD-P01d · Audio Engine Contract-, Device- und Real-time-Soak-Gates abnehmen](../tasks/AUD.md#eng-0ddfb433)
Bestehende CI: Audio Contract bestanden, --device nicht registriert. Keine neuen Messwerte.
Abnahme: Production Gate: Offline Contracts, Device Functionality und Performance einzeln belegt; optionale HRTF nur bei tatsächlicher Abnahme.

**Konkrete Schritte:**
- AUD-T01–20 und T29–34 als isolierte Offline-, Device- und Stress-Lanes ausführen
- Windows/Linux Headless und SDK Consumer mit optionalen Audio-Dependencies prüfen
- 48-kHz/128–512-Frame und 4–128-Voice Matrix mit CPU/Memory/Underrun/Max-Block-Zeit messen
- Fault Injection, ASan/UBSan und geeignete TSan-Lanes sowie 1h/4h Soak prüfen
- Loopback, Devicewechsel und reproduzierbare Ergebnis-/Revisionsberichte getrennt archivieren

### Pflegecheck

- [ ] Exakte Engine-/Game-/Backend-Revision vor Implementierung aktualisieren
- [ ] Keine allgemeine Zweitregistry / Worker-/Event-Runtime erzeugen
- [ ] Neue Tests ausführen und tatsächliche Evidenz im Devlog erfassen
- [ ] Device-/Hör-/Owner-Abnahme ausdrücklich getrennt halten

### Quellen & Keywords (AUD)

[`engine/src/platform/AudioOutput.cpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/platform/AudioOutput.cpp) · [`engine/include/novacore/platform/AudioOutput.hpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/include/novacore/platform/AudioOutput.hpp) · [`game/src/audio/GameAudio.cpp`](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/audio/GameAudio.cpp) · [`game/include/nemisis/audio/GameAudio.hpp`](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/include/nemisis/audio/GameAudio.hpp) · [`tests/game_audio_tests.cpp`](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/tests/game_audio_tests.cpp) · [`CMakeLists.txt`](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/CMakeLists.txt) · [CI Ubuntu Job 145109750763](https://github.com/YoungJibbit95/Nemisis/actions/runs/47352905805/job/145109750763) · [CI Windows Job 145109750548](https://github.com/YoungJibbit95/Nemisis/actions/runs/47352905805/job/145109750548) · [miniaudio Manual](https://miniaud.io/docs/manual/) · [Steam Audio C API](https://valvesoftware.github.io/steam-audio/doc/capi/)

Keywords: AUD, Audio Engine, Events, Sample Clock, Voice Lifetime, Surface Audio, Spatialization, HRTF, Acoustics, Mixer, Studio.

---

<a name="kapitel-44"></a>

## 🛠️ Fachanalyse 12 · STU · Novacore-Integration

**Engine-Ownership:** Studio nutzt öffentliche Core-/Render-/Asset-Verträge. RND/AST behalten GPU- und Cooker-Ownership; STU erhält vier spezifische Engine-Slices für UI handles/packet budgets, async UI texture upload, offscreen targets und kontrollierten Shader-Compile-Pilot. Keine zweite Runtime.

Fachanalyse 06.12.2026 · Engine `b1d639714f68d0d472e1cf8e9c56786522a390ef` · Game `2abcee7e51987c221c7bb60c9b6f2874d54ce116` · beide Game/UI-Pins `4957f2de14a10a8a49c74bc18d77e3904e5375bf`. Dokumentation 07.12.2026.

- **Neue native Aufgaben · Novacore** · 4
- **Neue STU-Aufgaben gesamt** · 45
- **Neue STU-Aufgaben abgeschlossen** · 0

### 🔧 Engine Consumer-Verträge

`StudioDrawData.cpp` konvertiert ImGui in immutable `UiDrawData` mit premultiplied RGBA8, 32-bit indices, clip rectangles, VtxOffset und nur Font-/Thumbnail-Texture-IDs. Limits 1 Mio vertices / 3 Mio indices / 10k commands, textures 4096², pool 256 sets. Engine hält texture sources bis completed frame slot. `VulkanUiRenderer::upload` wartet `vkQueueWaitIdle(queue)`; RND Upload Scheduler statt Zweitsystem. Offscreen targets als tatsächliche RND API, ein Preview Target zuerst; shared GPU leases, scissor/resize/target input revision. CPU-/GPU-Parität und cold/warm profiling. `STU-T20–24, T29–32` sind offene Tests.

CORE besitzt Services, Document-übergreifend verwendete Reflection, jobs, cancellation, bounded queues, memory, source revision, ECS/World isolation. Studio besitzt Document/Command/authoring state. ANM CPU Preview → GPU palette mit CPU-Referenz; WLD/PHY actual collision und authored hierarchy; GPL/AUD tatsächliche Definitions-/Runtime-Consumer. Shader-Pilot erst nach typisierten Materialparams, AST DDC und Reflection. Keine ungeprüfte allgemeine Graph Runtime.

---

### STU-03 · UI Framework & Design System

Dear ImGui behalten, gemeinsame Components/Properties, Docking, DPI, Draw-Packet-Verträge.

- **Neue Novacore-Aufgaben in dieser Phase · 0/2** · 0 %

↳ [ENG · P1 · STU-03 · STU-P03g · UI Texture Handles und Draw-Packet-Budgets für echte Preview-Ressourcen erweitern](../tasks/STU.md#eng-ed2e9def)
StudioDrawData erlaubt Font/Thumbnail Texture IDs; UiDrawData 1 Mio vertices/3 Mio indices/10.000 commands, Textures 4096²; Vulkan UI descriptor pool 256. Texture ownership über shared_ptr bis Frame-Slot-Fence.
Abnahme: STU-T20–21, T24, T32: gemeinsame UI API ohne Vulkan-Typen in Studio/Game.

**Konkrete Schritte:**
- Premultiplied RGBA8, painter order, clip/scissor und VtxOffset-Validation unverändert absichern
- Backendneutrale stabile Texture-/RenderTarget-Referenzen mit Generation und gültiger Frame-Lease definieren
- Descriptor-/Texture-/Vertex-/Index-Bytebudget und overflow/rejected draw Diagnostics bereitstellen
- Validierungs- und Buffer-Reserve-Kosten messen, Frame-slot Lifetime und Swapchain recreate prüfen
- ImGui und RmlUi Geometry Consumers gegen invalid range, NaN, stale texture und fractional scissors testen

**Quellen:** [`engine/include/novacore/render/UiDrawData.hpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/include/novacore/render/UiDrawData.hpp) · [`engine/src/render/UiDrawData.cpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/render/UiDrawData.cpp) · [`engine/src/render/VulkanUiRenderer.cpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/render/VulkanUiRenderer.cpp) · [`tools/world_editor/ui/studio/StudioDrawData.cpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/ui/studio/StudioDrawData.cpp) · [`game/src/ui/RmlRenderBridge.cpp`](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/ui/RmlRenderBridge.cpp)

↳ [ENG · P1 · STU-03 · STU-P04a · Vulkan UI-Texturen an gemeinsamen RND Upload Scheduler anbinden](../tasks/STU.md#eng-aab411d4)
VulkanUiRenderer::upload erstellt temporäre Staging/CommandBuffer und ruft vkQueueWaitIdle(queue). Per-slot Vertex/Index Buffers, 256 Descriptor Sets und retained Sources vorhanden.
Abnahme: STU-T21, T24: kein ungeplanter QueueWaitIdle im vereinbarten Warm Path; RND bleibt GPU-Owner.

**Konkrete Schritte:**
- Cold-/Warm-Upload und wait time separat instrumentieren
- Vorhandenen RND-02 Upload Scheduler für Font/Thumbnail/Preview textures verwenden
- Pending/Ready/Failed und last-known-good Placeholder mit gültigen Leases anbieten
- Descriptor publication und Retirement erst nach Completion, Resize/Device Loss absichern
- Schnelle Preview-Wechsel, viele Textures, Font Rebuild und RmlUi Atlas Upload gegen GPU-/CPU-Trace prüfen

**Quellen:** [`engine/src/render/VulkanUiRenderer.cpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/render/VulkanUiRenderer.cpp) · [`tools/world_editor/ui/studio/StudioDrawData.cpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/ui/studio/StudioDrawData.cpp) · [`tools/world_editor/assets/CatalogThumbnails.cpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/assets/CatalogThumbnails.cpp)

---

### STU-04 · Viewport & Preview Runtime

Offscreen Targets, Camera/Input Revision, cancellable Jobs, Resource Leases, Preview Worlds.

- **Neue Novacore-Aufgaben in dieser Phase · 0/1** · 0 %

↳ [ENG · P1 · STU-04 · STU-P04b · Backendneutrale Offscreen Preview Render Targets als RND-Consumer bereitstellen](../tasks/STU.md#eng-04ea9a16)
Heute ein zentraler RenderFrameInfo-Viewport; AssetPreview passt Camera an Dockregion im gesamten Fenster an. B3 Target/Resize-Lifetime-Gate existiert; kein allgemeiner Offscreen Preview Contract nachgewiesen.
Abnahme: STU-T20–24, T32: ein echter unabhängiger Preview Target ohne eigenen Vulkan-Renderer.

**Konkrete Schritte:**
- RenderTargetHandle, format/extent, sampled view, ownership und revision über Renderer API definieren
- Erstes einzelnes Asset-Preview-Target mit eigener Kamera und korrektem UI Sampling bereitstellen
- Color/Depth, Synchronisation, Frame-slot Leases, resize/minimize und device loss testen
- RenderTarget-/Descriptor-/VRAM-Budget und dirty publication an RND-01/02 anbinden
- Bild- und Input-Parität mit bestehendem zentralen Viewport auf realem Vulkan prüfen

**Quellen:** [`tools/world_editor/assets/AssetPreview.cpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/assets/AssetPreview.cpp) · [`tools/world_editor/app/EditorApplication.cpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/app/EditorApplication.cpp) · [`engine/include/novacore/render/Renderer.hpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/include/novacore/render/Renderer.hpp) · [`engine/src/render/VulkanUiRenderer.cpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/render/VulkanUiRenderer.cpp)

---

### STU-09 · Materials, Gameplay, Audio & UI

Parameterbasierte Material- und fachliche Authoring-Tools, gemeinsame Graph UI, RmlUi Preview.

- **Neue Novacore-Aufgaben in dieser Phase · 0/1** · 0 %

↳ [ENG · P2 · STU-09 · STU-P08b · Shader Authoring Compile-/Reflection-/Last-Known-Good-Vertrag pilotieren](../tasks/STU.md#eng-112c2eae)
Heute StudioShading Preview, kein allgemeiner Shader Graph. RND/AST Material-/Shader-Cook und gemeinsame Vulkan Pipeline-Verträge sind geplant.
Abnahme: STU-T29–30: begrenzter fachlicher Shader-Pilot; universeller Shader Graph erst nach Freigabe.

**Konkrete Schritte:**
- Kleinen typisierten Shader-/Materialparameter-Compile-Input und reproduzierbare GLSL/SPIR-V Outputs definieren
- Reflection für Bindings/Types/Layouts und Fehler an Source/Node position melden
- Compile außerhalb UI hot path, begrenzte Varianten und DDC keys aus AST übernehmen
- Neue Pipeline erst nach vollständiger Validation und GPU-safe publication; alte gültige Pipeline bei Fehler halten
- Falscher Typ/Binding, compile failure, variant budget, hot reload und actual material draw testen

**Quellen:** [`cmake/Shaders.cmake`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/cmake/Shaders.cmake) · [`engine/src/render/CMakeLists.txt`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/render/CMakeLists.txt) · [`tools/world_editor/ui/studio/StudioShading.cpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/ui/studio/StudioShading.cpp)

### ♻️ Kanonische fachliche Consumer-Tasks (keine Dubletten)

Die folgenden vorhandenen Tasks behalten ihre IDs, Status und bisherigen Inhalte. Neue STU-Verträge sind zusätzliche Prüfschritte, keine abgeschlossene Implementierung.

↳ [ENG · P1 · B3 Presentation / Targets: Resize-Lifetime-Gate](../tasks/BASE.md#eng-b7f1b167)
Offscreen Preview Target als RND-Consumer mit Color/Depth/Resize/Frame-slot-Leases und UI Sampling prüfen; keine separaten Vulkan Devices.

↳ [ENG · P0 · RND-01 · GPU-Allokation, Speicherbudget und Retirement vereinheitlichen](../tasks/RND.md#eng-7a184f4b)
UI Texture und Offscreen RenderTarget Leases bis tatsächlicher Slot-Fence; Descriptor-/Texture-/VRAM-Budget getrennt erfassen.

↳ [ENG · P0 · RND-02 · Mesh- und Textur-Uploads asynchron batchen](../tasks/RND.md#eng-484037e2)
VulkanUiRenderer::upload als spezifischen UI-Consumer des gemeinsamen Schedulers migrieren: vkQueueWaitIdle im vereinbarten Warm Path eliminieren, cold/warm separat messen.

↳ [ENG · P1 · RND-03 · Persistente Render Scene und GPU Instance Storage einführen](../tasks/RND.md#eng-c4827120)
WorldMeshResources Dirty Delta und Studio extraction auf gemeinsame persistente Render Scene anbinden; vollständigen Refresh als Referenz.

↳ [ENG · P1 · RND-04 · Lineares HDR und gemeinsame PBR-Materialverträge schaffen](../tasks/RND.md#eng-751ff853)
Studio Material Instance nutzt tatsächliche PBR Parameter und Shader Schema, keine unabhängigen Preview-only persistierten Werte.

↳ [ENG · P1 · RND-06 · First-/Third-Person Rendering und Skinning-Presentation optimieren](../tasks/RND.md#eng-f7ba1998)
Studio Character Preview an gemeinsamen GPU Palette/PoseRevision-Consumer anbinden, CPU-Referenz und Capability-Fallback erhalten.

↳ [ENG · P1 · RND-08 · Renderer-Produktionsgates und Hardware-Matrix abnehmen](../tasks/RND.md#eng-a0b24358)
Echte Studio Offscreen Preview/Resize/Descriptor-Lifetime und getrennte CPU-/GPU-Trace als Consumer-Abnahme prüfen.

↳ [ENG · P0 · AST-02 · AST-P03 · Shared Geometry ohne Material-/Tiling-Kopien](../tasks/AST.md#eng-aff4cbc1)
Studio Surface/Tiling-Varianten und Mesh Resource Keys auf shared geometry/material handles migrieren; tatsächliche Geometry copies messen.

↳ [ENG · P0 · AST-03 · GUID, Revision und atomare Registry-Mounts einführen](../tasks/AST.md#eng-73a3d481)
Asset GUID/ContentRevision plus PreviewSession/RequestId; gleicher Name/ID nach Reimport darf keine alte Preview behalten.

↳ [ENG · P0 · AST-03 · AST-P04 · Typisierten Dependency Resolver und Load Plans entwickeln](../tasks/AST.md#eng-269226ed)
Dependency Inspector zeigt echte Load/Cook Closure und Reverse Dependencies; Rename/Move über AST GUID/Redirector-Vertrag, keine Zweitregistry.

↳ [ENG · P0 · AST-04 · Bestehende Cooker in versionierte Rezepte und Build Graph integrieren](../tasks/AST.md#eng-d5bcdb3e)
Studio/Agent Cook Actions rufen dieselben versionierten Rezepte auf; Source und Generated Outputs separat, keine versteckten Source Writes.

↳ [ENG · P0 · AST-04 · Lokalen Derived Data Cache mit inkrementeller Invalidierung entwickeln](../tasks/AST.md#eng-f0e79a9a)
Thumbnail-/Preview-/Cook-Derived Data nach Asset/Cooker-Revision invalidieren; Job status und actual cache hit/miss anzeigen.

↳ [ENG · P1 · AST-05 · Material-/Shader-Asset-Cook und Surface-Type-Referenzen definieren](../tasks/AST.md#eng-89dd22b8)
Material-/Shader-Cook als gemeinsame Compile-/Reflection- und Last-Known-Good Pipeline; STU zeigt nur fachlich gültige Parameter/Errors.

↳ [ENG · P0 · AST-07 · Typisierte Asset Handles, Revisionen und CPU-Leases entwickeln](../tasks/AST.md#eng-dd651d0b)
Preview- und Document-Leases schützen alte AssetRevision bis Background Job und tatsächliche GPU Completion beendet sind.

↳ [ENG · P1 · AST-07 · Transaktionalen Reimport und Hot Reload mit Revision Swap entwickeln](../tasks/AST.md#eng-b3510e93)
Cancellable Reimport/Preview A→B→A und same GUID/new revision; Kandidat erst nach CPU/GPU-Validation publizieren.

↳ [ENG · P1 · ANM-07 · ANM-P07a · GripProfile zu versioniertem Attachment-/Constraint-Asset erweitern](../tasks/ANM.md#eng-7f64a097)
Grip/Attachment Schema über registrierten persistenten Document-Type mit shared Dirty/Save/Undo und source revision authoren.

↳ [ENG · P1 · ANM-08 · ANM-P08a · Skinned PoseRevision, Palette Mapping und GPU-Fallback-Consumer härten](../tasks/ANM.md#eng-40870f5e)
Studio Character Preview nutzt gleiche Palette Mapping/PoseRevision, CPU skinGltfMesh als numerische Referenz; verify suspend/resume and vertex update.

↳ [ENG · P1 · CORE-04 · CORE-P07a · Gemeinsame Handle-, Borrow-, Lease- und Retirement-Konventionen definieren](../tasks/CORE.md#eng-18ba151c)
Generational Preview/Viewport/Texture Handles, leases und retirement mit tatsächlicher CPU/GPU completion; keine Freigabe über Framecounter-Vermutung.

↳ [ENG · P1 · CORE-05 · CORE-P08b · Job Dependencies, Scope, Cancellation und Completion sicher ausführen](../tasks/CORE.md#eng-a02c2206)
Editor Preview/Import/Thumbnail Jobs mit request generation, scope, cancellation und thread-affine GPU publication.

↳ [ENG · P1 · CORE-05 · CORE-P08c · Critical/Background/IO-Lanes und Thread-Affinity trennen](../tasks/CORE.md#eng-b9b59ae3)
Editor IO/import/decode in Background-/IO-Lanes, GPU-affine registration und UI responsive; keine blocking import im Widget.

↳ [ENG · P1 · CORE-07 · CORE-P04d · Runtime Service Registry und Startup-/Shutdown-Dependencies organisieren](../tasks/CORE.md#eng-c076a1cd)
Studio RuntimeService startup/shutdown dependencies nutzen; renderer-affine release, dialog mailbox und running preview jobs kontrolliert beenden.

↳ [ENG · P1 · CORE-08 · CORE-P09a · Stabile Component Schema IDs und Property Reflection Registry entwickeln](../tasks/CORE.md#eng-52df5ff5)
PropertySchema mit field ID, units, range, defaults, read-only, asset kind und validation; Inspect/Author/PreviewEdit/RuntimeCommand unterscheiden.

↳ [ENG · P1 · CORE-08 · CORE-P09b · Versionierte Component Serialization und Schema Migration bereitstellen](../tasks/CORE.md#eng-e473ac1b)
Stabile Component Schema IDs und Migrationsfehler in Editor Document Manager anzeigen; save only valid candidate.

↳ [ENG · P1 · CORE-10 · CORE-P10b · Gemeinsame Trace-/Metrics-API und CPU Critical Path messen](../tasks/CORE.md#eng-1fb8628e)
Workspace-unabhängige bounded Metrics und traces mit Prozess/World/Frame/Tick/Revision/Device, unavailable statt erfundenem 0.

↳ [ENG · P1 · CORE-10 · CORE-P10c · Strukturierte Logs, Error-Kategorien und bounded Sinks entwickeln](../tasks/CORE.md#eng-40169011)
Editor/Playtest Logs nach Session und Fehlerkategorie mit bounded tails/export; keine live log flood in UI.

↳ [ENG · P0 · WLD-01 · WLD-P02a · World-Schema- und Consumer-Capabilities explizit verhandeln](../tasks/WLD.md#eng-8a00365f)
World schema capability in Studio Preflight für Main/Pinned Game/Editor explizit anzeigen, unsupported edit blockieren.

↳ [ENG · P1 · WLD-04 · WLD-P04f · Immutable WorldResource und transaktionale WorldInstance-Instanziierung schneiden](../tasks/WLD.md#eng-c345af49)
Preview World instanziiert immutable WorldResource mit separatem WorldId/Runtime State; stop discards transient edits, no match authority.

↳ [ENG · P1 · WLD-07 · WLD-P07a · World-Instance-Extraction an persistente RND Scene anbinden](../tasks/WLD.md#eng-32dc42eb)
Editor Dirty Object/Dependency Delta an WLD Render Extraction anbinden; keine full scene rebuild bei unveränderter World.

### 🔗 Quellen und Keywords · STU

Fachanalyse 06.12.2026 · Engine `b1d639714f68d0d472e1cf8e9c56786522a390ef` · Game `2abcee7e51987c221c7bb60c9b6f2874d54ce116` · beide Game/UI-Pins `4957f2de14a10a8a49c74bc18d77e3904e5375bf`. Dokumentation 07.12.2026.

[`tools/world_editor/CMakeLists.txt`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/CMakeLists.txt) · [`tools/world_editor/app/EditorApplication.cpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/app/EditorApplication.cpp) · [`tools/world_editor/document/EditorSession.hpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/document/EditorSession.hpp) · [`tools/world_editor/document/WorldFile.cpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/document/WorldFile.cpp) · [`tools/world_editor/ui/studio/StudioUi.cpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/ui/studio/StudioUi.cpp) · [`tools/world_editor/ui/studio/StudioDrawData.cpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/ui/studio/StudioDrawData.cpp) · [`tools/world_editor/ui/studio/ImGui.cmake`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/ui/studio/ImGui.cmake) · [`tools/world_editor/workspaces/StudioWorkspace.hpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/workspaces/StudioWorkspace.hpp) · [`tools/studio/Run-StudioValidation.py`](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/tools/studio/Run-StudioValidation.py) · [`docs/NOVACORE_STUDIO_LAUNCHER.md`](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/docs/NOVACORE_STUDIO_LAUNCHER.md) · [`docs/ui/UI_ROADMAP.md`](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/docs/ui/UI_ROADMAP.md) · [Native CI](https://github.com/YoungJibbit95/Nemisis/actions/runs/47352905858/job/145109749214)

Keywords: STU, Studio, Editor, Document, Transactions, ImGui, Preview, RmlUi, Runtime Roundtrip, Native QA.
