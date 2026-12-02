# Rectangular room construction — CP04

Construction > Draw rectangular room uses the existing grid ray and two
opposite exterior X/Z corners. Exact floor, joined side/rear/front boxes,
optional ceiling, and optional centered min-Z doorway made from two wall
segments plus a lintel. Geometry and preview share one bounded room builder;
invalid dimensions and bounds reject before editing. Existing blocking
WorldBox contract means actual runtime geometry/collision, no new schema.
All parts remain individually editable. One room appends all validated
parts in one ordered delta-history transaction; undo removes in reverse
order and redo restores stable IDs and exact data. No full map snapshots.
First batch edit foundation, not full multi-selection or prefab semantics.
No windows, stairs, arbitrary angle rooms or automated spawn insertion.
A user still needs one valid spawn for the game adapter.
Native consumer and actual KCC acceptance required; CPU checks room count,
door ray opening, side obstruction, preview isolation, invalid batch
rejection, undo/redo bytes and optional ceiling.
