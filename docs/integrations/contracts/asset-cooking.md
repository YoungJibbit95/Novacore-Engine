# Offline asset cooking

Asset Production owns the candidate files. Rendering owns descriptor layout, device formats and GPU upload. Studio can invoke these tools in a scratch directory and promote a successful candidate through the existing catalog. The normal game, renderer and dedicated server require none of these tools.

## Reproduce the contracts

Supply a shared meshoptimizer package from v1.1.1, the KTX 4.4.2 command-line tool, a Python interpreter with MaterialX 1.39.5, Vulkan SDK `glslc`, and the two ufbx 0.23.1 source files. The dependency registry gives the source commits. Upstream meshoptimizer installs a **1.1** CMake package version for this patch. Configuration also checks the header digest. The game has an older, separately authored v0.25 skinned-LOD regeneration recipe. Its checked-in LODs remain part of the source contract.

```sh
cmake -S . -B build/cooker -DNOVACORE_ENABLE_SDL3=OFF -DNOVACORE_ENABLE_VULKAN=OFF \
  -DNOVACORE_BUILD_FBX_INSPECTOR=ON -DNOVACORE_TEST_ASSET_COOKERS=ON \
  -DNOVACORE_UFBX_SOURCE_DIR="$UFBX_SOURCE" -Dmeshoptimizer_DIR="$MESHOPT_CMAKE_DIR" \
  -DNOVACORE_FBX_BLENDER_EXECUTABLE="$BLENDER" \
  -DPython3_EXECUTABLE="$MATERIALX_PYTHON" -DNOVACORE_KTX_EXECUTABLE="$KTX" \
  -DNOVACORE_GLSLC_EXECUTABLE="$GLSLC"
cmake --build build/cooker --config Release --target novacore_fbx_inspect novacore_asset_inspect
ctest --test-dir build/cooker -C Release -R 'novacore_(fbx_|asset_cooker)' --no-tests=error --output-on-failure
```

In the prepared Windows environment `assets/mx-python` in the local evidence directory is an extracted, hash-verified CPython 3.11 wheel. Set `PYTHONPATH` to that directory when running CTest or the material cook with CPython 3.11. The interpreter, shared library and tool paths can also refer to an equivalent installation on another workstation. Python 3.10+ is required for these scripts. Windows MSVC Release passed four CTests: two FBX reader tests, background FBX-to-GLB ingestion/preservation and the offline cooker suite with the other three recipes. Other systems have not been run.

## Commands and acceptance

```sh
python tools/asset_cook/cook_mesh.py in.glb staged.glb --meshoptimizer "$MESHOPT_SHARED_LIBRARY"
python tools/asset_cook/cook_texture.py color.png color.ktx2 --ktx "$KTX" --semantic color
"$KTX" transcode --target bc7 color.ktx2 color-bc7.ktx2
"$KTX" validate color-bc7.ktx2
"$MATERIALX_PYTHON" tools/asset_cook/cook_material.py tools/asset_cook/brushed_metal.mtlx metal stage.zip --glslc "$GLSLC"
novacore_fbx_inspect trusted-source.fbx
blender --background --factory-startup --disable-autoexec --python-exit-code 1 \
  --python tools/asset_cook/cook_fbx.py -- trusted-source.fbx staged.glb \
  --fbx-inspector "$FBX_INSPECTOR" --glb-inspector "$NOVACORE_ASSET_INSPECT"
```

**Geometry.** The mesh cook reorders opaque and masked indexed triangle lists in dense, single-buffer GLBs. It appends a separately indexed stream so shared transparent primitives, vertex attributes, textures, animation, sockets and precomputed index LODs retain their original data. Extended geometry requires a separate recipe. The contract test compares every oriented triangle including multiplicity, checks the shared transparent accessor and verifies malformed source references cannot replace an existing candidate.

On the Nysa sample vault, NovaCore read 44,347 vertices, 51,744 near indices, 15,522 medium indices and 6,204 far indices, one material and three images. Source and candidate size were 3,668,592 and 3,772,236 bytes. meshoptimizer's 16-entry cache simulation estimated 49,968 and 44,348 vertex transformations respectively (2.897 and 2.571 per triangle). This is an offline cache model. Acceptance for runtime promotion requires matched device frames, measured timing and the size trade-off. Fetch remapping, meshlets, geometry compression and new LOD generation are outside this recipe.

**Textures.** The KTX recipe tags the supplied samples as either sRGB color or linear data and writes a validated UASTC mip chain. A producer must supply the intended transfer function. This recipe does not renormalize tangent-space normals or preserve alpha-test coverage. The 1,024 × 1,024 Nysa leaf PNG produced 11 levels and transcoded to a valid BC7 sRGB texture. Fixture tests cover CPU transcoding to RGBA for both transfer functions. NovaCore's current image decode, device-specific format selection, mip residency, sampling and visual quality still require a renderer integration.

**Materials.** The compiler accepts a named renderable in a trusted MaterialX document, validates the graph and compiles both Vulkan stages before atomically replacing the archive. The brushed-metal preset produced 2,884-byte vertex and 149,680-byte fragment SPIR-V modules. MaterialX emitted fragment-stage bindings 1–5 in the default descriptor set, including two environment samplers. NovaCore uses set 1 for material frame/textures and set 2 for environment resources. A preview pipeline must describe and bind the actual graph inputs, vertex varyings, lighting uniforms and environment maps. Shipping material shaders and existing material serialization are untouched.

**FBX.** The standalone preflight uses pinned ufbx 0.23.1 with external loading disabled, bounded parser allocations and right-handed Y-up metre conversion for bind geometry bounds. It counts skinned clusters, animation stacks, curves and materials. The converter uses the existing Blender 5.1.0 executable and its native ufbx importer, then Blender's GLB exporter and NovaCore's actual GLB loader. Blender bundles ufbx 0.20.0. These are separate offline processes. The fixture establishes that 100 FBX centimetres import as one metre. The cook accepts static meshes and one baked take on a skinned character. It rejects external or procedural textures, morphs, geometry caches, constraints, lights, cameras and unsupported skin weights. Character deformation, material appearance, stable socket semantics and gameplay activation require asset-specific review before promotion. [Blender importer](https://developer.blender.org/docs/release_notes/4.5/pipeline_assets_io/) · [Bundled ufbx identity](https://github.com/blender/blender/blob/v5.1.0/extern/ufbx/README.blender)

The production witness came from an FBX export of Nemisis's A1 field observer with its walk action active. The FBX contained 26,998 instanced triangles, including 26,918 skinned triangles, 17 bones, 119 clusters, one take, 153 curves, seven materials and one embedded image. Two cooks produced identical GLB SHA-256 `5c6efabfa0c0caf816c3f947daf7b8d834c1b01998a5ccadc4d9d677aca903b5`. NovaCore loaded a 17-joint skin and one 1.08333-second clip with 51 channels. Independent sampling of the resulting GLB at six timestamps gave a maximum native/Ozz model-times-inverse-bind matrix element difference of 0.000144452. A separate Blender comparison sampled the source FBX and reimported GLB at 27 equally spaced phases of that action. Across all 17 named bones, world-space rest-relative deformation matrices differed by at most 0.000011325 in any component. Matching tool previews across further assets and in-game appearance remain open.

## Redistribution and handoff

The prepared Windows KTX package was expanded without running its installer. Its release SHA-256 is `1f323b0fec19794f5e6c0425a61d4b1da396872a10be862d105f4f4b2d2957fe`. For redistribution inspect the pinned `LICENSE.md`, `NOTICE.md`, `REUSE.toml`, `LICENSES/` and component notices. Upstream calls out a separate Ericsson license for the ETC decoder. MaterialX CPython 3.11 Windows x64 wheel SHA-256 is `5b8437f8666bee19f43bf91abd3bd38dee65ba0654737e84b25b8d3cc7b2176c`. Keep its Apache-2.0 and third-party notices, the vcpkg meshoptimizer MIT copyright, and ufbx's chosen MIT notice with redistributions. Blender stays an independently installed authoring application. No external binaries or game asset samples are distributed by this package.

Asset Production can run the recipes against the stable game catalog today and keep experimental candidates separate. Studio can first expose a cook/inspect action with explicit diagnostics and a retained previous candidate. Rendering can evaluate one fixture each for KTX device upload and reflected MaterialX inputs. QA can repeat the contract suite on Linux/Clang, then compare the exact candidate on the target GPU before enabling a runtime feature.
