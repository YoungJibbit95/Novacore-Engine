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
