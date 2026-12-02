# Character and Skeleton/Animation preview — CP04

First read-only vertical slice. The two native workspace tabs share one lazily
loaded character session, independent from the map, with separate stable dock
layouts. Select a character-tagged cooked GLB from the existing project catalog
and explicitly load. Existing glTF importer owns decoding; a bounded single
skin (128 MiB source, 500k vertices, 1.5m indices) is supported. Import actual
GltfAnimationAsset and immutable Skeleton, initialize AnimationRuntime at bind
pose, use skinGltfMesh to compute reusable CPU deformed geometry, then queue
the real dynamic mesh resource through the existing renderer. No duplicate
animation evaluator, device, game presentation rules, or per-frame full asset
import. Camera/guide math is shared with the existing static asset preview.

The optional cooked `.metadata.json` sidecar can declare `preview_hidden_nodes`
as a list of exact glTF mesh-node names. Use it for authored collision proxies
or inspection guides that would cover the character. With this list, `id`
and `export` must match the catalog entry and each name must identify one mesh
node. Character and Animation preview omit those instances when computing
bounds, skinning and registering the mesh. Other instances of the same mesh
and visible rigid attachments remain available. Assets without a sidecar or
list display all imported geometry.

Character tab: catalog selection, actual skin, dimensions of evaluated bind
bounds, geometry, materials and imported sockets. Animation tab: imported
joint hierarchy/selection, evaluated local TRS/global position, skeleton
lines, real clip selection, play/pause, loop, time scrub and bind reset.
Preview errors are explicit, not a procedural substitute. Single session
remains available across tabs; leaving character/animation pauses playback and
releases the dynamic GPU handle, restoring it from the retained evaluated pose
on return. World mesh accounting remains independent.
Source GLB is never modified, no pose editing/export, attachment authoring,
game viewmodel adapter or arbitrary multi-skin support. CPU skinning is
intentional first slice; no frame-time claim or GPU-skinning equivalence.
Native consumer must verify actual imported project character, deformed
vertex hash and submitted dynamic mesh updates, map dirty state and input
isolation. Physical/human acceptance remains separate.
