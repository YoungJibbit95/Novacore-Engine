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
