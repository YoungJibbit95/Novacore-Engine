# ACL comparison on Nemisis first-person animation

Keep ACL in the research tools. NovaCore's Ozz adapter met the shared 1 mm model-space limit on all three clips. Full-float ACL also passed. Its footprint was smaller for idle and larger for reload and sprint. The variable-rate ACL mode produced smaller clips but exceeded the limit on each one.

## Reference and metric

- Nemisis `8b9424f46c6aaca748d391e801f8b934c555b1d7`, `assets/export/gltf/characters/chr_a1_fp_arms_01.glb`, SHA-256 `8e20b1ad974c5ac9a5715840cf203c22a19e8094565f3bf776973023d426efec`. Skin 0 imported through NovaCore has 39 skeleton nodes.
- Engine base `a9ff13870e1cbdc722fc78eaa08a3e3e5fe53639` plus the Ozz adapter; installed MSVC x64 Release adapter library SHA-256 `aada18e0fba49e795297f00087e8136c6a2ac8ea1abe2f52b3f84bc6a3622084`. Ozz upstream `744eb9d99f606eda849acb0b1204f7a3dc20bca1`. ACL `4415533300d99a12e220f0458c3b4ac9168e8517` with its RTM submodule `d333385e302686529fc2e981e8ba64249554040d`. Both ACL and RTM ship an MIT license.
- MSVC 19.44 Release, AMD Ryzen 9 5950X, one thread. Input is resampled once from the native evaluator at 30 Hz including both endpoints. Both encoders receive those joint-local TRS values in matching joint order. Ozz's input drops repeated keys only in exactly constant channels. Each reference interval uses native spherical interpolation for rotation and linear interpolation for vectors.
- At each key and each quarter-frame the probe obtains complete local poses from both decoders and evaluates both through NovaCore's skeleton hierarchy. For every joint it checks the origin and three points 0.1 m away along the local axes. Both codecs must stay within 1 mm of the resampled reference. Angle is the peak sign-invariant local quaternion difference. Resampling error against the original authored curves is outside this comparison.
- Timed work decodes an entire pose into the same reusable NovaCore `LocalPose`. Each of nine batches repeats the sequential sample loop 128 times; decoder order alternates. Compression, validation, file I/O and conversion to model space are outside the timer. The reported median is across batch averages. CPU frequency and concurrent workstation load were uncontrolled.
- ACL bytes are the size of its self-contained compressed track buffer. Ozz bytes are the adapter's reported runtime clip size. Both exclude the skeleton, per-actor decoder context, output pose, allocator overhead and executable. These figures measure resident clip representations; serialized Ozz archive sizes were not measured.

## Results

The following pairs were measured in the same full-float ACL run. Errors are maximum model-space distances in millimetres. Times are median nanoseconds per pose.

| Clip | Input frames / validation poses | ACL bytes | Ozz bytes | ACL error | Ozz error | ACL ns | Ozz ns |
| --- | ---: | ---: | ---: | ---: | ---: | ---: | ---: |
| Idle | 51 / 201 | 2,271 | 3,109 | 0.00054 | 0.23811 | 415 | 252 |
| Reload | 31 / 121 | 6,459 | 5,198 | 0.00739 | 0.23794 | 585 | 424 |
| Sprint | 26 / 101 | 4,059 | 3,864 | 0.00084 | 0.27713 | 533 | 333 |

With recommended variable-rate formats, the ACL buffer sizes were 1,123, 1,752 and 1,527 bytes and the observed errors were 5.634, 25.570 and 5.963 mm respectively. Peak local angular differences were below 0.00001°, 14.907° and 1.622°. Reducing ACL track precision from 0.5 mm to 0.005 mm gave the same sizes and measured positional errors. Disabling trivial keyframe stripping gave the same sizes and measured positional errors. The alternate drop-W variable quaternion format also exceeded the shared limit on each clip. The executable returns failure for those settings. These measurements apply to this adapter, format and asset; they do not establish an upstream codec defect.

## Run locally

Initialize only ACL's pinned RTM submodule. The build reuses an installed `Novacore::OzzAnimation` package and validates both ACL checkout revisions. Pass whichever CMake generator matches the installed SDK.

```sh
git -C /path/to/acl submodule update --init -- external/rtm
cmake -S docs/integrations/research/acl -B build/acl-research -DCMAKE_BUILD_TYPE=Release -DACL_SOURCE_DIR=/path/to/acl -DNovacore_DIR=/path/to/sdk/lib/cmake/Novacore
cmake --build build/acl-research --config Release --target acl_ozz_compare
```

Run `acl_ozz_compare <GLB> <clip-index> <mode>` from the generated build output. Use indices 1, 3 and 4 for idle, reload and sprint. Use `full` for the passing control, `variable` for the recommended format, `tight` to tighten its precision, `legacy` to change the variable rotation encoding and `no-strip` to disable trivial keyframe stripping. Each invocation prints sizes, peak error and batch timing ranges.

The animation team can investigate the worst reload key by joint, then repeat on third-person assets, reverse seeks and multiple independently playing characters. This package introduces no engine linkage to ACL.
