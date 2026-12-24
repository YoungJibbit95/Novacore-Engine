# Animation · Asset pipeline

## First-person controls

With the project preview prepared, choose **First Person** beside the workspace tabs. Select **Body rig** to return to the operator. Each view retains its own camera and working pose. **Eyes** returns to the eye socket. **Orbit** lets you inspect the attachment from outside.

| Input over the viewport | Result |
| --- | --- |
| Right drag | Look around or orbit |
| Middle drag | Pan in orbit mode |
| Wheel | Change the eye field of view or orbit distance |
| Select a joint, then F | Follow that pivot as the pose changes |
| Home | Reset framing |
| Drag a deform joint with Bones enabled | Apply a bounded rotation on a recognized humanoid |
| Esc during a drag | Cancel that edit |

The correction is relative to the imported sample. Segment lengths and scale stay fixed. Helpers follow their parent chain. Animated humanoid takes record the source clip and time. Older takes without a source are checked against the bind pose. Keep the original file if a take is rejected.

**Save gameplay grip** writes the weapon offset separately from the animation take. Relaunch the game to test it. Verify the grip and sight alignment in play, where the runtime hand and aiming constraints run.

The editor accepts an auxiliary catalog via `--first-person-manifest FILE` or discovers the prepared project file under `build/studio-first-person/assets.json`. The original world catalog remains active for map editing.

## Whole-body and first-person authoring

The [Studio workspace](https://github.com/YoungJibbit95/Novacore-Engine/pull/192) can start a take from the current pose. Select a joint, set the playhead, edit the pose and add a key. Scrub before saving a new take. A saved motion file still needs a game import path.

The [Nemisis M4 workspace](https://github.com/YoungJibbit95/Nemisis/pull/227) uses the cooked arm and rifle meshes. Inspect the grip from the eye socket and from outside the rig. Save the mount separately, restart the game and check aiming and reloads with runtime hand constraints enabled. Editing the viewmodel does not move the gameplay aim ray.

<p align="center"><img src="../branding/documentation.svg" alt="NovaCore technical reference" width="1040"></p>

<p align="center"><img src="../branding/diagrams/animation-and-assets.svg" alt="Asset and pose lifecycle: Author → Cook → CPU runtime → GPU resources" width="1040"></p>

<sub>Conceptual stages; confirm actual residency and backend readiness.</sub>

> From authored source to validated runtime data, poses and GPU resources.

[Handbook home](./Home.md) · [Getting started](./Getting-Started.md) · [Architecture](./Architecture.md) · [Validation](./Validation.md)

---

## Asset lifecycle

```mermaid
flowchart LR
    B["Blender / source assets"] --> C["Offline export / cook"]
    C --> G["glTF / GLB + metadata"]
    G --> R["Manifest / registry"]
    R --> L["CPU load / decode"]
    L --> U["GPU upload"]
    U --> H["Resource handle"]
    L --> A["Skeleton / clips / CPU poses"]
    A --> U
```

NovaCore owns generic loading, animation and GPU integration. Nemisis owns content, offline authoring, game-specific poses and sockets. Runtime must not load Blender source directly or apply repeated per-asset axis repairs.

## Animation runtime

| API | Responsibility |
| :--- | :--- |
| [Skeleton.hpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/main/engine/include/novacore/animation/Skeleton.hpp) | Skeleton and hierarchy |
| [AnimationClip.hpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/main/engine/include/novacore/animation/AnimationClip.hpp) | Clip data and sampling |
| [AnimationRuntime.hpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/main/engine/include/novacore/animation/AnimationRuntime.hpp) | Skeleton binding, playback, crossfade, layers, root motion and socket transforms |
| [GltfAnimationBridge.hpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/main/engine/include/novacore/assets/GltfAnimationBridge.hpp) | glTF animation bridge |

Typical use: validate imported skeleton and clips, bind the skeleton, start playback, update at a defined time step and consume the local/global pose and sockets. Keep source skeleton and clip lifetimes valid; the runtime API stores pointers to them. Feed the chosen skinning output into explicit dynamic renderer resources.

## Asset entry points

| API | Responsibility |
| :--- | :--- |
| [AssetManifest.hpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/main/engine/include/novacore/assets/AssetManifest.hpp) | Asset declarations |
| [AssetRegistry.hpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/main/engine/include/novacore/assets/AssetRegistry.hpp) | Identity / lookup |
| [AssetStreamer.hpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/main/engine/include/novacore/assets/AssetStreamer.hpp) | Loading/streaming foundation |
| [GltfDocument.hpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/main/engine/include/novacore/assets/GltfDocument.hpp) | Imported scene data |

## Validation checklist

- Verify units, axes, hierarchy, accessors, skin weights, inverse bind matrices and clip channels.
- Keep sockets and final pose consistent across gameplay and presentation.
- Separate CPU asset lifetime from GPU resource lifetime.
- Report missing required content rather than silently accepting incorrect results.
- Preserve reproducible source/cook metadata and asset rights.

The [asset pipeline design](https://github.com/YoungJibbit95/Novacore-Engine/blob/main/docs/12_ASSET_PIPELINE_STREAMING.md) describes broader residency, dependency and streaming goals. Treat these as targets unless backed by current code and tests.

**Tests:** [animation_runtime_tests.cpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/main/tests/animation_runtime_tests.cpp) · [gltf_animation_import_tests.cpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/main/tests/gltf_animation_import_tests.cpp) · [gltf_material_texture_tests.cpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/main/tests/gltf_material_texture_tests.cpp).

---

← [Runtime & ECS](./Runtime-and-ECS.md) · [Handbook home](./Home.md) · [Networking](./Networking.md) →
