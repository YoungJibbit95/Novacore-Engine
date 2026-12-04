# UI geometry adapter

<p align="center"><img src="../branding/documentation.svg" alt="NovaCore Engine technical reference" width="1040"></p>

<sub>[Engine handbook](../wiki/Home.md) · [Repository home](../../README.md)</sub>

<p align="center"><img src="../branding/diagrams/rendering.svg" alt="Conceptual rendering system flow; see the technical text below" width="1040"></p>

`RenderFrameInfo::ui` is an ordered, premultiplied-alpha indexed triangle list.
Coordinates and scissor rectangles use UiDrawData's logical width/height; the
backend maps both to the active swapchain extent. UiDrawData::valid rejects
non-finite vertices, invalid ranges/indices and malformed RGBA8 textures.
Clips with zero logical width or height submit no draw. Positive visible
clips round outward to framebuffer pixel edges and clamp to the attachment.

UiTexture is immutable after submission. The Vulkan backend owns all native
resources; each in-flight slot keeps shared sources until its fence completes.
Expired cache entries can then be retired safely. Resize rebuilds resources
only after the existing swapchain device-idle boundary. First-use atlas uploads
use the engine graphics queue and a synchronous queue wait; this spike does not
claim hitch-free streaming. Pools and draw packet sizes are bounded.

The renderer is private and has no game or RmlUi dependency. It implements the
basic textured geometry interface only, without stencil masks, render layers,
GPU gradients/filters or backdrop blur. Vertex gradients and font-atlas effects
are supported by ordinary geometry/textures. Null/headless behavior is retained.

`RenderBackendFrameStats::uiGeometryReady` reports successful pipeline setup;
`lastUiGeometryDrawCount` reports draws actually recorded, not requested draws.
The game should reject its modern UI launch profile if the capability is absent.

Integration points: create with existing physical/device/render pass, prepare
only after the current slot fence, record before vkCmdEndRenderPass, shutdown
inside existing idle swapchain teardown. Native handles remain engine-private.

Color handling: the adapter decodes straight sRGB after unpremultiplication and
repremultiplies in linear space for sRGB attachments. UNORM swapchains retain
the original values, preventing double encoding of CSS colors.

## Empty scissor regression

The swapchain probe submits two fractional, zero-area clips and one visible
white square. These 640 × 360 captures show frame 2 on a GeForce RTX 3070 Ti.

| Before, engine `062b9e6` | After, engine `45d9860` |
| --- | --- |
| ![Two thin white lines reach across the magenta rectangle and below it](evidence/empty-scissor-before.png) | ![Only the magenta rectangle and the white control square remain in the corner](evidence/empty-scissor-after.png) |

The baseline recorded three indexed UI draws. The fix recorded one, including
after five swapchain recreations. The matched captures differ at exactly 80
pixels, 40 along each unwanted line. The white control square stays visible.

To reproduce, build the probe with SDL3, Vulkan and the UI shaders enabled.
For the before frame, build the `062b9e6` engine with
`tests/studio_swapchain_probe.cpp` from `45d9860`. The baseline exits 2
at the first extent. The fixed probe completes after 18 submitted frames.
On the shared Windows workstation, run the probe through the private-desktop
runner described in AGENTS.md. On Linux, run from a native build as follows.

```sh
cmake --build build/linux-clang-debug --target novacore_studio_swapchain_probe
xvfb-run -a -s '-screen 0 1280x800x24' build/linux-clang-debug/novacore_studio_swapchain_probe
```

Set `VK_INSTANCE_LAYERS=VK_LAYER_LUNARG_screenshot` and
`VK_SCREENSHOT_FRAMES=2` to capture the same frame when the Vulkan SDK
screenshot layer is installed.
