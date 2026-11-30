# Native wall construction — first vertical slice

Construction > Draw wall arms an editor-local two-click mode. It uses the
same framebuffer ray, construction plane and grid increment as mesh grid
placement. The first point is transient. The second snapped point locks
the dominant horizontal axis; the wireframe shows that exact constrained
endpoint and dimensions before commit. Height and thickness are session
controls. A successful click adds one existing schema-1 WorldBox with
blocksMovement=true; schema-2 documents retain their version. This is actual
axis-aligned geometry consumed by the existing Nemisis authored-world
adapter, not a decorative-only mesh or a separate collision runtime.

No preview object is persisted or assigned a stable ID. Escape, tool switch,
asset placement, reload, modal or focus loss cancel unfinished construction.
One wall is one undoable edit. Repeated walls remain independent and editable.
Exact corner joins, rooms, floors, openings, arbitrary-angle walls and mesh
proxy persistence are follow-ups. This does not claim actual player walking
acceptance before the consumer is exercised.

CPU contracts: snap-axis geometry in both directions, invalid/zero-length and
out-of-range rejection, preview without history, blocking box, stable ID,
undo/redo and JSON round-trip. Native consumer and physical/manual gates pending.
