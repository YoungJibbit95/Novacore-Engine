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

## Grid drag-and-drop candidate

The asset browser starts a native left-button gesture after a cooked mesh
row crosses the ImGui drag threshold. The application owns it until release,
including cancelled/invalid holds; ordinary editor commands and camera
capture cannot consume the gesture. The central dock region and the last
submitted framebuffer/camera gate the existing grid ray and 0.25 m snapping.
A transient tinted draw shares the existing map mesh resource and uses the
same pivot height as Place; it does not allocate a persistent ID or change
history. Green/red crosshair indicates a valid/invalid grid target. Release
at a valid point uses the existing single undoable addMesh transaction.
Escape, focus loss, invalid release and unavailable drawable cancel without
committing. The original click-to-Place path remains.

This slice adds CPU contract coverage for transient previews and gesture
release/cancellation. Native interaction, exact consumer, current-head CI
and independent physical/manual acceptance remain required. No surface
snapping, drag rotation, collision or multi-selection is claimed.

## Surface placement and pre-placement yaw candidate

Placement menu selects the original construction plane (configurable X/Z
increment) or exact nearest visible horizontal support from world boxes and
actual imported triangles. Mesh hit normals use the inverse transpose of the
existing TRS and face the ray origin. Reject nearest walls, slopes, inside-box
hits and missed surfaces instead of placing behind them. Surface mode is
intentionally unsnapped in X/Z; no slope alignment, edge/support footprint
validation, or collision claim. Upright yaw can be stepped/reset before
arming or clicking Place. Click hover preview, drag preview, and commit use
the same target query and authored yaw; previews share mesh resources and
never enter history. Session settings are not part of the world schema.
CPU GLB fixture covers a raised transformed triangle, box top, occlusion,
configurable grid and preview/commit/undo/redo yaw. Fresh hosted CI and native
consumer/physical acceptance remain necessary. Surface scan is per preview
frame, no BVH or large-scene performance claim.

## Native transform gizmo candidate

Extract editor-only transform gesture state/math into document/TransformEdit
and viewport projection, hit testing, rotation plane queries and overlay into
viewport/gizmos/TransformGizmo. Q/W/E/R select/translate/rotate/scale use the
existing context-sensitive keymap; camera hold, text focus and placement own
input first. Existing numeric inspector and schema remain. Translation has
axis/plane handles and local/world axes; displacement uses projected screen
basis (not exact perspective ray/plane translation). Rotation rings use a
signed ray-plane angle and proper local/world composition with Y-X-Z Euler
extraction; near-edge-on or clipped rings are omitted. Scale uses local axes
(no shear) or uniform centre handle; boxes retain exact axis-aligned extents.
Configurable increments include off. Drawn through existing screen overlay,
with hover/active highlight; deliberately X-ray (no depth-tested handle
occlusion). Drag snapshots original object and commits all changed components
in one history edit; Escape restores original. Invalid scale is rejected.
No multi-selection or collision schema change. ImGui is pinned v1.91.9b-docking;
external ImGuizmo compatibility could not be verified in the DNS-blocked
workspace, so no additional dependency. Native and consumer acceptance pending.
