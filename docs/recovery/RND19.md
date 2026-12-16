# RND19 · Mesh submission, 16 December 2026

NovaCore base 577a7c8fc665923858d297922f2ab2e4a51bce7e. The consumer fixture is Nemisis 1cbab126678d7e1d1d6a9f19d5c2bbe7c3f8e43d with an isolated graphics profile change. It uses the frozen Aurelia world 5065bcf04992cb06034beda022205644b007a450fddba12fb217a76913bf004c.

## Runtime contract

Three RenderFrameInfo options default off. With gpuDrivenMeshes enabled, gpuMeshMultiDraw batches consecutive compatible draws of the same bound geometry, pipeline and resources. Per-instance vertex input preserves transforms and lighting. The directional shadow pass shares the scheme. No draw sorting is involved. Device limits, unsupported features and storage capacity can split runs or return to ordinary draws. A yaw-only transform fast path keeps general rotations and scaled normals covered by reference tests.

gpuMeshCompaction uses stable compute prefixes within bounded runs and the indirect-count extension when supported. An ordinary indirect draw with zeroed rejected commands remains available. completedGpuMeshCalls, completedGpuMeshCompactedDraws and completedGpuMeshOcclusionRejects describe the completed mesh submission, not the CPU frame reading them. The diagnostic only counts indirect calls.

gpuMeshHiZ builds a 128 × 64 max-depth hierarchy on the CPU for the current projection, including temporal jitter. Only fully covered tiles of accepted opaque world boxes and verified closed static unit boxes can provide depth. The GPU tests conservative projected bounds. Uncertain coverage, near-plane crossings and unavailable depth retain work. View models and shadow casters are excluded from occlusion rejection. This deliberately does not require the previous frame or a full-resolution depth prepass.

## Evidence and limits

- MSVC Debug 36/36. Release consumer linked on Windows. All 46 generated Vulkan shader modules passed SPIR-V validation.
- The private Vulkan fixture compared direct and optimized output across 16 frames. All matched. While the occluder was present, 138 candidate commands used 10 calls, 46 commands were compacted and 44 were occluded. Removing the occluder immediately returned the occlusion count to zero on the corresponding completed submission. No synchronization validation errors.
- The preliminary nine-camera consumer comparison found seven identical captures. The two remaining captures differed by at most seven 8-bit levels. Timing pilots overlapped other builds and are unsuitable for a performance claim. The consumer checkpoint owns the final paired replay and actual presentation data.
- Independent renderer reviews covered ordering, fallback, storage lifetime and conservative occlusion. Preserve the existing direct and indirect controls when changing the consumer. Re-run the visibility fixture and a moving-camera test after changes to projection, box topology, depth writes or instance input.
