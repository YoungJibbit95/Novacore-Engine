# RND20 · Shadow contact and image stability · 16 December 2026

Graphics package on NovaCore 2ca9c6124764eed8376573932f6e23de84d0671a, with a Nemisis consumer based on 21e6be1a8d91d8074e98ba6e5bf52edf476cd53e. This package changes live rendering. There are no new public flags, descriptor sets or render targets.

## Visibility and shading

- For eligible static, bounds-driven world meshes, the projected box uses display pixels at 105 and 52 pixels. Keep the highest tier if the front of the transformed box reaches the first five metres of view depth. Authored actor height and the rotation-independent shadow tier calculation retain their own policies. Discrete thresholds can still pop when crossed.
- For directional shadows, construct the visible receiver cone swept towards the sun. Keep off-camera occluders that can affect visible geometry or volumetric light. The filter margin includes four shadow texels and projection jitter. The camera volume test follows the existing box and mesh culling controls. Unknown bounds and GPU posed meshes skip this rejection. This optimization depends on both fog and direct receivers respecting the shadow distance. Revisit it before introducing other consumers such as off-camera reflection probes.
- Raw depth gathers support receiver-plane comparisons and interpolation between contact and broader filtering based on blocker separation and solar radius. Fog performs its own depth comparisons on the same sampler. The 4×4 footprint caps the penumbra. GTAO reuses the horizon taps to evaluate short-range contacts to 20 cm, with a 2 mm planar tolerance. Its reach remains limited to visible depth.
- Correct the jittered projection before reconstructing material positions. Temporally upscaled world base color receives a mip bias bounded to half a level. Preserve filtering on normals, roughness, the view model and panorama. The HDR resolve uses bounded local contrast when enlarging the image and a rational tone curve for lit HDR frames. Inspection views bypass the curve.
- With stationary projection, accumulate subpixel coverage in the same pixel, clipped to current neighbors. Reject dynamic meshes, history resets and near-field depth changes. A negative stored depth marks sky, zero marks an excluded sample. Camera motion resumes depth-tested reprojection with clipping statistics restricted to comparable depths. Distant depth changes retain bounded history, so thin distant moving objects still merit inspection.

## Checks and reproducible evidence

MSVC Debug 36/36. Release consumer build and 46 compiled modules validated against SPIR-V for Vulkan 1.0. Tests cover six sun directions, rolled and portrait cameras, 256/512/2048 maps, near and offscreen casters, jitter, scale, material layout, history cuts and invalid input. Independent reviews covered receiver and fog coverage, uniform packing, projection and asset integration.

Aurelia AUR08 with 5,436 objects on Windows, RTX 3070 Ti, 1920 × 1080 mailbox, Balanced HDR at 1536 × 864, 2048 shadow map and 1024 MiB texture budget. Private Vulkan replay with 720 warm-up frames, 11,009 intervals and four query-drain frames per run. Match GPU queries by submission number. The north approach spans indices 1594 through 4817. These timings describe game frames submitted on a private desktop. No scanout measurement was made.

In an intermediate pair with the original content, adding receiver-volume culling and the stationary resolve reduced median GPU shadow time on the approach from 1.36 to 0.59 ms. Five of eight moving-camera captures were identical. None of the eight changed by more than five 8-bit levels in any channel. The stationary market view intentionally changed. Final game measurements also include a denser, cheaper tree and revised afternoon lighting. The consumer checkpoint records those results separately.

A separate test moved a green occluder across the stationary market camera for eight frames and removed it. In the 410 × 345 crop, 53,982 pixels had green at least 21 levels above both other channels in the last covered frame. The first revealed frame had zero such pixels, matching the control. Absolute differences from the converged control remained at fine edges while new subpixel samples accumulated. The mean absolute frame-to-frame luminance change over 16 captures in the crown crop at (280, 200) through (480, 328) fell from 6.36 to 2.52 on an 8-bit scale with the new tree.

Next check a moving silhouette and contact under a wider variety of sun angles. No claim of stable 165 FPS or a pop-free transition between discrete LODs.
