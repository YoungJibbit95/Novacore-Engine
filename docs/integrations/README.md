# External technology integration

The lock records 20 engine, graphics and authoring technologies and four development-workflow references. Each entry identifies the source revision, role, owner, license evidence, local source anchor, readiness, blockers and next acceptance test. License files are hashed with normalized LF line endings. A verified license notice in an extracted tree is weaker evidence than checking its entire pinned source archive; the feature-specific handoffs record additional hashes.

## Discovery

The integration started from public NovaCore `a9ff13870e1cbdc722fc78eaa08a3e3e5fe53639` and Nemisis `8b9424f46c6aaca748d391e801f8b934c555b1d7`. The two permanent main checkouts also had unpublished or modified game presentation, level, Studio and KCC work. Isolation kept those files out of the integration changesets. Studio is built inside NovaCore's `tools/world_editor`; the real catalog and GLBs come from Nemisis. Project-specific decisions and local artifact paths are recorded in the studio vault.

| Existing dependency | Observed state before the packages | Distinction that matters for builds |
|---|---|---|
| SDL3, Vulkan | Manifest and installed x64 Windows packages; engine has conditional find/link and null paths | The installed SDL 3.4.10 default port compiled without Vulkan. The corrected manifest explicitly selects sdl3[vulkan]; the matching local DLL was rebuilt and verified on a private desktop. The dependency-light test configuration explicitly disables both. |
| Jolt | Existing pinned 5.6.0 optional FetchContent or installed library; rigid body world and opt-in game examples | Public character movement uses the engine KCC. Enabling Jolt alone does not select CharacterVirtual. |
| Ozz | Game has pinned 0.17.0 hand IK and a probe. Existing source and build archive were reused. | The additional engine target is opt-in. The native skeleton sampler and existing game IDs still work. |
| VMA, meshoptimizer | Declared in vcpkg and present in the local package cache | The public engine baseline uses native Vulkan allocations. An existing Nemisis skin LOD recipe references meshoptimizer v0.25; the new offline cache cooker uses the installed 1.1.1 ABI. Keep their precision/LOD characterizations separate. |
| stb, GLM, tinygltf, miniaudio, FreeType, nlohmann-json | Declared, and local x64 package directories exist | The image decoder includes the repository's stb implementation; the engine's glTF bridge and parser are native. Package presence alone does not establish a linked or executed feature. |
| Blender | Portable 5.1.0 and bundled Rigify 0.6.10 available | Offline source, baking and future art acceptance stay outside the runtime dependency tree. |

## Reproduce

Run `python docs/integrations/check_registry.py` from the engine checkout. Pass `--workspace <workspace>` to verify local sources, with optional `--external <cache>` and `--vcpkg <checkout>` overrides. On this workstation the source paths resolve under the shared workspace, its ExternalTechnology directory, or the existing sibling vcpkg checkout. The registry does not execute upstream hooks or installers.

To acquire a Git reference elsewhere, initialize an empty directory and fetch the exact revision recorded in the lock. For large reference engines set up a sparse checkout for the modules named in the reference report. For builds use the component's documented source/archive hashes, transitive pins and toolchain options. MaterialX, KTX and Blender have distinct binary provenance in the relevant handoff. No external checkout is a subdirectory of the shipping engine.

```sh
git init <empty-directory>
git -C <empty-directory> remote add origin <source_repository>
git -C <empty-directory> fetch --depth=1 --filter=blob:none origin <pinned_revision>
git -C <empty-directory> checkout --detach FETCH_HEAD
git -C <empty-directory> rev-parse HEAD
```

| Package | Consumer entry point | Evidence and scope |
|---|---|---|
| Animation and rigging | Novacore::OzzAnimation and offline Blender tools | [Sampling, pose blending, IK and export](contracts/animation-rigging.md) |
| Movement and memory | CTest character comparison and real-device allocation test | [Curb trace and device budgets](contracts/physics-memory.md), [optional staging cache and readback](contracts/vma-staging.md) |
| Asset authoring | Offline mesh, KTX, MaterialX, FBX to GLB tools | [Commands, expected inputs, cooked content and failures](contracts/asset-cooking.md) |
| Alternative animation compression | Standalone research executable | [Matched ACL vs Ozz clips, error and timings](research/acl/README.md) |
| Alternative rendering and effects | Separate Filament viewer; optional offline AO shader cook | [Nysa reference preview, porting candidates, compatibility](research/RENDERING.md) |

## Delivery and open gates

The options-off Release engine baseline passed 17/17 CPU tests, and the public Nemisis consumer passed 46/46 non-GPU tests including its hosted match. Platform-specific CI and hardware measurements belong to the owning package. A GPU-validation status applies to the activity written in that entry's runtime and test fields. None of these results is an acceptance of wholesale renderer or controller replacement.

[Remaining adoption gates](ADOPTION.md) · [Performance measurements](BENCHMARK_RESULTS.md) · [Team assignments and next acceptance gates](handoffs/TEAMS.md) · [Machine-readable lock and notice inventory](DEPENDENCY_LOCK.json)
