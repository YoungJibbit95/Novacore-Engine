# Static authored mesh instances — first vertical slice

Schema 1 remains unchanged, including its unresolved asset references. Schema
2 adds a new kind "mesh" with an assetId, position, rotationDegrees [pitch,
yaw, roll] and positive scale [x,y,z]. Box and marker contracts remain. The
codec preserves each document's explicit version, rejects unsupported or
incomplete fields and never silently migrates a schema-1 asset reference.
Mesh instances are explicitly render-only. Collision stays with visible,
authored WorldBox geometry; no rotated collider or arbitrary mesh collision
is claimed. The subsequent collision milestone will add a tested proxy
contract rather than infer solidity from arbitrary visual assets.

The public assets/StaticWorldMesh loader shares the existing bounded static GLB
import checks between Studio and runtime. No duplicate importer. The public
render/WorldMeshDraw helper maps authored values into the existing renderer
transform and resource-handle fields. Editor-only placement, history and
resource cache belong under tools/world_editor, while Nemisis owns catalog
resolution, playtest limits and game collision policy. No renderer backend
refactor or new GPU API is required. Preserve exact legacy document bytes
and original runtime path. No performance improvement is claimed: measure
load/registration counts and resource sharing in the actual consumer.

This package is staged in two coherent commits: schema and common import/draw
contracts, followed by native placement and the exact Nemisis runtime consumer.
Independent review and physical-GPU/manual acceptance remain separate.

## Direct viewport selection (candidate)

The editor now queries the imported static mesh triangles on a viewport click.
The existing asset-level bounds reject misses but never count as a mesh hit.
The inverse model transform matches the renderer's T * Ry * Rx * Rz * S
contract, including nonuniform scale. The framebuffer ray and clip interval
are shared with box picking; nearest geometry wins, with persistent-ID tie
breaking. A read-only static CPU resource snapshot shares the renderer's
existing immutable mesh storage; no new per-instance mesh copies or importer.
No collision behavior changes. This is a geometry query, not per-pixel alpha
or material visibility picking. Selection currently tests candidate triangles
on click; BVH/large-scene performance, multiple selection and transform gizmos
are follow-up work. CPU fixture covers real GLB triangles, bounds-only misses,
combined TRS, occluding boxes, equal-distance instances and resource lifetime.
Native consumer validation and independent review remain required.
