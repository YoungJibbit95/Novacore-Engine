# Animation and rigging handoff

The opt-in `Novacore::OzzAnimation` CMake target accepts a NovaCore skeleton and clip and produces immutable in-memory animation data. Each actor creates its own `CompressedAnimationSampler`, which retains the clip and returns local transforms in the original joint order. `GlobalPoseEvaluator` composes that pose for the existing socket and skin-palette APIs. The renderer, stable asset IDs and existing `AnimationRuntime` entry points use their original paths.

## Build and consume

Use CMake 3.30 or later. These example commands run from the engine root with an available C++23 toolchain.

```sh
cmake -S . -B build/ozz -DNOVACORE_ENABLE_OZZ=ON -DNOVACORE_ENABLE_SDL3=OFF -DNOVACORE_ENABLE_VULKAN=OFF
cmake --build build/ozz --config Release --target novacore_ozz_animation_tests novacore_animation_runtime_tests novacore_gltf_animation_import_tests
ctest --test-dir build/ozz -C Release -R 'ozz_animation|animation_runtime|gltf_animation' --output-on-failure --no-tests=error
cmake --install build/ozz --config Release --prefix build/ozz-sdk
```

FetchContent uses the same content name, revision and SHA-256 digest as the Nemisis Ozz hand IK configuration. A locally verified mirror can be supplied through `FETCHCONTENT_SOURCE_DIR_OZZ`. Its source is caller-supplied and bypasses CMake's archive verification. On the shared machine, the existing `recovery/playtest-nov/fp/focused-build/_deps/ozz-src` corresponds to commit `744eb9d99f606eda849acb0b1204f7a3dc20bca1`. Its archive SHA-256 is `a29a8a014b571487d9a6dabebeed57627fc19bf1f0ebf531b0c76384840c3b74`. All 172 files under the source, public headers, build helpers, root CMake file and license matched the archive. The installed package includes the upstream MIT notice. [Ozz source](https://github.com/guillaumeblanc/ozz-animation/tree/744eb9d99f606eda849acb0b1204f7a3dc20bca1)

SDK consumers call `find_package(Novacore CONFIG REQUIRED)` and link `Novacore::OzzAnimation`. The two public headers expose NovaCore types. Link the optional target only in consumers that need it. In this increment clip cooking is in memory and links the Ozz offline builder. Persistent, versioned clip serialization remains open.

```cpp
#include "novacore/animation/CompressedAnimation.hpp"

novacore::animation::CompressedAnimation compressed;
auto validation = compressed.cook(skeleton, clip);
if (validation.valid()) {
    novacore::animation::CompressedAnimationSampler actor(compressed);
    novacore::animation::LocalPose local;
    if (actor.sample(seconds, novacore::animation::WrapMode::Loop, local)) {
        // Evaluate with the same skeleton, in its original joint order.
    }
}
```

Linear translation and scale use Ozz half precision when every key component rounds within 0.001 engine units (translation) or 0.001 scale units. The cooker retains the original native channel when the rounding error exceeds that limit. The limit applies to local keys; measure hierarchy and inverse-bind effects on each asset. Linear rotations are normalized and subdivided to a maximum source arc of 30 degrees to bound the deviation introduced by Ozz's normalized linear interpolation. STEP curves keep their authored timings through native step sampling. Missing channels use the bind transform. Unrepresentable values and invalid clips fail before replacing previously cooked data. Native glTF import defines supported curve types. The optional `OzzPoseEvaluator` can compile the same skeleton into Ozz depth-first order while preserving original palette indices on input and output. Call `prepare` once per actor, then `localToModel` for model-space matrices or `blend` for standard and additive local-pose layers. The evaluator owns its topology and scratch buffers. Reusing the output pose avoids repeated allocations. Additive layers contain translation offsets, unit quaternion deltas and scale ratios. Interpolate mode uses Ozz normalized linear rotation blending; its path can differ from native spherical blending for widely separated rotations and weights away from the midpoint. Per-joint masks, state transitions and authored event dispatch keep their existing owners. Streamed archives and production playback selection await dedicated validation.

`solveTwoBoneIk` and `solveAimIk` take model-space transforms and return local rotation corrections. Postmultiply the existing local rotations and re-evaluate the chain. For two-bone IK, check the separate reach flag. Supply a pole that defines a stable bend plane and a normalized middle-joint axis. Failed calls preserve output. The synthetic contract exercises a reachable and unreachable endpoint, a translated aiming joint and a singular transform. The first-person team can migrate the existing optional Nemisis solver after comparing its authored contact poses.

## Authoring presets

The offline tool creates an editable Rigify metarig, control rig and a separate deform armature named `ExportSkeleton`. The FP preset retains shoulders, upper arms, forearms, hands and fingers. Both presets attach `socket_hand_r` and `socket_hand_l` in the local hand frames. The export recipe selects only the weighted mesh and deform rig, checks one to four normalized deform influences per vertex, and samples the scene interval including constrained motion. Bind meshes to the export armature and key the control rig. Fit the metarig before production, then check shoulder, elbow, wrist, finger and socket contact on the actual character.

```sh
blender -b --factory-startup --disable-autoexec --python-exit-code 1 --python tools/rigging/create_rigify_preset.py -- --preset fp-arms --output build/rigify/fp-arms.blend
blender -b --factory-startup --disable-autoexec --python-exit-code 1 --python tools/rigging/create_rigify_preset.py -- --preset humanoid --output build/rigify/humanoid.blend
blender -b --factory-startup --disable-autoexec character.blend --python-exit-code 1 --python tools/rigging/bake_rigify_glb.py -- --mesh Character --output build/rigify/character.glb
```

Creation requires a new output file. Baking inspects the staged GLB for the selected skin, joint set, skinned triangle primitives and clip duration before replacing its destination. A no-face fixture failed validation and preserved a prior good bake byte for byte. The templates were generated with Blender 5.1.0, build `adfe2921d5f3`, and bundled Rigify 0.6.10. Rigify identifies its code under GPL-2.0-or-later. The authoring scripts invoke the installed addon. Generated editable scenes and their embedded Rigify UI scripts are local authoring artifacts. [Rigify manual](https://docs.blender.org/manual/en/latest/addons/rigging/rigify/index.html)

## Measured evidence

MSVC 19.44 Release, x64, AMD Ryzen 9 5950X, headless. Engine candidate based on `a9ff13870e1cbdc722fc78eaa08a3e3e5fe53639`. The sampler, glTF import and existing runtime suites passed 3/3. An independent SDK consumer linked the installed target, confirmed sparse 180-degree rotation fidelity within 0.00004 per tested direction component, and confirmed rejection of scale 2e-8.

| Input | Observation |
| --- | --- |
| Nemisis `assets/export/gltf/characters/chr_a1_fp_arms_01.glb`, SHA-256 `8e20b1ad974c5ac9a5715840cf203c22a19e8094565f3bf776973023d426efec` | Skin 0 has 37 original palette joints plus two pose ancestors. Seven clips, six sample times per clip (0 through wrapped 125%). Worst absolute palette component difference against native sampling 0.000343643. Total packed data as reported by the adapter 39,277 bytes. |
| Independent GLB rest calculation | Leaf `thumb.03.L` is at (0.10972241, -0.28868490, 0.65839793) in model space. Its rest model matrix multiplied by its source inverse bind is the identity to six decimal places. |
| First clip, `chr_a1_fp_arms_01_aim` | One actor, 32 warm-up frames, 1,000 iterations at a simulated 165 Hz, mean 8.63 µs for native runtime update and 3.76 µs for packed sampling plus prepared hierarchy evaluation on this run. Both paths calculate local and model poses. Different state-machine overhead and concurrent workstation activity limit comparisons. This run measures CPU evaluation only. |
| Rigify humanoid / FP templates | 706 control-rig bones, 162 / 52 export bones. A +0.1 m test displacement of a left hand IK control displaced the export socket 0.099891 m on both presets. |
| Weighted FP bake witness | A three-vertex weighted fixture produced a GLB with 52 skin joints, both sockets and one baked clip. There were no control or mechanism bones in the skin. NovaCore imported 53 pose joints including the armature ancestor. The worst native versus packed palette component difference was 0.000760794. |

The third-person A1 field observer (17 skin joints plus two pose ancestors) passed all three imported clips with a maximum palette component difference of 0.000144571. The larger Project character GLB (SHA-256 `e734f461858a076a5289ef05d7b805fd1a16eed4a3a6d9b1084dbb47cc4d74b7`) contains 706 skin joints and two pose ancestors. The native bridge accepted three clips for this skin from four glTF animations. On its Walk take, half conversion of the 24.243231 scale on `VIS_upper_arm_ik_pole.R` contributed to a 0.0106163 palette error and exceeded the 0.01 acceptance limit. Retaining high-quantization-error vector channels increased the three clips' footprint from 563,275 to 564,579 bytes and reduced the worst measured error to 0.00666809. The larger character stays on its existing playback path.

A physical RTX 3070 Ti also ran the engine skinning compute shader on the Ozz palette. The private-desktop witness sampled the actual FP reload clip at 35%, dispatched the first weighted primitive (134 vertices) and compared mapped output against native CPU sampling and skinning. The largest position difference was 0.0000659094 engine units, and the largest normal-vector difference was 0.0000863808; both were below 0.002. The shader SHA-256 was `4e463b882323bcd8d131c24b43675aa85fcfd3af9a613550d7d840edab9eb1d9`. The workspace witness source, SDK consumer build and audit are in the integration checkpoint's `animation-device`, `animation-device-build` and `ozz-device-audit.json`.

The independent FBX cook witness contained 17 skin bones and two pose ancestors. Its 1.08333-second clip passed the same six-time comparison with worst palette component error 0.000144452.

Pass a GLB path as the first argument to `novacore_ozz_animation_tests` to reproduce import, timing and palette measurements. All five GLBs also exercised Ozz local-to-model, standard midpoint blends against the native reference and additive identity on sampled poses. A synthetic multi-root hierarchy with a child before its parent covered nonuniform scale, rotation, an active additive delta, invalid poses, aliasing and failed re-preparation. Automated checks exercised independent samplers, source clip destruction and recooking, bind-channel fallback, wrap and clamped times, discontinuous tracks and sparse rotations. Playable renderer selection, visual acceptance and Linux/Clang execution remain open for this candidate. The next consumer step is to compare actor-visible poses and contact on a representative native graphics build before selecting the backend for player presentation.
