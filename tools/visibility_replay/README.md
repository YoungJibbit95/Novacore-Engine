# Static world visibility replay

The replay consumes the owning application's imported static meshes and final
world transforms. It needs the renderer's private headers and Vulkan SDK types.
The executable has no window, device, graphics driver or engine library dependency.

Run the standalone contracts from the repository root with a C++23 compiler.
Use any empty output directory for the executable.

```sh
c++ -std=c++23 -O3 -Wall -Wextra -Wpedantic \
    -DNOVACORE_HAS_VULKAN=1 -DNOVACORE_HAS_SDL3=1 \
    -Iengine/include -isystem "$VULKAN_SDK/include" \
    tools/visibility_replay/ReplayTests.cpp -o replay_tests
./replay_tests
```

## Project adapter

Include `Benchmark.hpp` in an offline tool in the consuming project. Register
each resolved resource once with `Scene::add`. Retain the returned handle for
all placements of that resource. Use `writeWorldMeshDraw` and the project's
normal distance filtering, with the offset applied before filtering. Keep
project paths, content policy, camera routes and report files with the adapter.

```cpp
using namespace novacore::render;
replay::Scene scene;
// Populate scene and authored using the project's ordinary CPU import.
std::vector<RenderMesh3D> authored;
// ... draw.mesh = scene.add(sharedStaticMesh) once per resource ...
replay::Scene::Scratch scratch;
for (auto count : replay::stressCounts) {
    std::vector<RenderMesh3D> draws;
    draws.reserve(count);
    for (auto [source, offset] : replay::placements(authored.size(), count)) {
        auto& draw = draws.emplace_back(authored[source]);
        draw.position = draw.position + offset;
    }
    for (const RenderCamera3D& camera : route) {
        const auto run = replay::measure(scene, draws, camera, {1920,1080}, scratch);
        // Store the camera, count, run.counts and run.percentile(50/95/99).
    }
}
```

Run the original scene first. The default stress series keeps the complete
original and adds shifted copies on a golden-angle spiral. A deterministic
coprime walk through each copy gives balanced partial copies. The three
counts form exact prefixes. Copies reuse all resources and can overlap.
For a control, set the third argument of `placements` to a spacing in metres
larger than the scene diameter plus camera reach. Verify the original
visibility and triangle counts then stay unchanged as traversal work grows.
Use these as synthetic loads only. Varying placement count does not vary
texture diversity. No generated placement is written into the source map.

## Interpretation

- Each fixed camera starts after a cut. The replay uses the renderer's
  transform, frustum, motion margin, projected mesh LOD, authored index
  fallback, procedural blade tiers and direct-path spatial range selection.
  It excludes animation, temporal hysteresis, jitter, Hi-Z, shadows and reflections.
- `input` counts post-extraction meshes, `inFrustum` counts accepted coarse
  bounds and `visible` requires a surviving primitive. Report the ratio to
  **placed** instances separately from the ratio to extracted meshes.
  Occlusion and covered pixels require a separate measurement. The optional
  `Scene::sample` observer sees each surviving primitive and its exact ranges.
- Triangle counts use the same surviving primitives at full, selected LOD and
  range-trimmed detail. Materials count unique resource and glTF slot pairs,
  including the fallback slot. Scratch contains per-resource triangle totals.
- Indirect demand assumes an empty world command stream and no additional
  hardware restrictions. A primitive that cannot fit falls back as a whole.
  This capacity model excludes other passes and compute rejections.
- Geometry bytes include packed and padded index streams, shared index tiers
  and ribbon vertices. Encoded image bytes count distinct shared source buffers.
  Report CPU mesh record sizes separately. Allocator overhead, decoded texture
  mips, driver allocations and device residency require additional counters.
- Four warm-up passes precede 101 timed passes by default. Counts must agree
  across repeats. Times use a steady clock and nearest-rank percentiles. They
  include the replay's CPU bookkeeping and exclude import, application-side
  extraction, observation callbacks, command recording and GPU execution.

For comparison, keep the same asset hashes, profile, route, compiler and
resolution. Record actual completed GPU submissions separately.
