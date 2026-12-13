# NovaCore Studio · Physik und Kollision

[Gemeinsame Integration](../../README.md) · [NovaCore Engine](../../engine/README.md) · [Nemisis](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/README.md) · [NovaCore Studio](../README.md)

1 Aufgabe · [Reihenfolge](../../ORDER.md) · [NovaCore Engine](../../engine/tasks/PHY.md) · [Nemisis](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/PHY.md)

| Aufgabe | Nexus | Stufe | Direkte Voraussetzungen |
| --- | --- | ---: | ---: |
| [PHY-10 · PHY-P10b · Physics Inspector, Collision Authoring und Debug Draw in vorhandene Views integrieren](#stu-f1c84b48) | P1 · Offen | 14 | 7 |

<a name="stu-f1c84b48"></a>

## STU · P1 | PHY-10 · PHY-P10b · Physics Inspector, Collision Authoring und Debug Draw in vorhandene Views integrieren

**Offen** · Priorität `mid` · Stufe 14 · [03 · NovaCore Studio · Roadmap & 10 Workspaces](../reference/Roadmap.md)

**Voraussetzungen**  [ENG · PHY-P10a · Cooked Collision Shapes laden und World/Server anbinden](../../engine/tasks/PHY.md#eng-f1fec137) · [ENG · Constraint Registry, Fixed/Hinge/Slider und Joint-Lifecycle pilotieren](../../engine/tasks/PHY.md#eng-8f09cbc1) · [ENG · Physics Material Registry und Surface Response aus AST anbinden](../../engine/tasks/PHY.md#eng-df81c9b9) · [ENG · PHY-P08 · Swept Trigger, Occupancy und kritische Event-Pfade entwickeln](../../engine/tasks/PHY.md#eng-efb07906) · [ENG · PHY-P02b · Gemeinsame Stance- und Stand-up-Clearance implementieren](../../engine/tasks/PHY.md#eng-75b2a527) · [STU · Renderer-Diagnostik und Authoring in bestehende Studio-Views integrieren](RND.md#stu-e064ae8e) · [STU · #128 Mesh-Box-Kollision am Kandidaten prüfen](BASE.md#stu-a7d8fd76)

**Direkte Folgeaufgaben**  [ENG · Physics Production Acceptance und Server-/Movement-/SDK-Gates abnehmen](../../engine/tasks/PHY.md#eng-4082939a) · [STU · MOV-P10a · Movement Inspector und Character Controller Profile Designer integrieren](MOV.md#stu-8dd68d5a) · [STU · Historical Gameplay-Pose-/Collision-Overlay im Character/Diagnostics Workspace](NET.md#stu-ffeb98e5) · [STU · GPL-P10d · Interaction- und Scenario-Authoring in World/Diagnostics integrieren](GPL.md#stu-63211079) · [STU · WLD-P04i · Construction-, Workplane- und Prefab-Tools in World Studio erweitern](WLD.md#stu-1489773a) · [STU · WLD-P08f · Terrain- und Foliage-Authoring als kleine validierte Slices integrieren](WLD.md#stu-7146148c) · [STU · STU-P09b · Gemeinsamen Laboratory Fixture Runner und Trace-Navigation integrieren](STU.md#stu-a2d46810)

Bestand / Quellcode: tools/world_editor, bestehende #128 Mesh-Box-/Grip-Kandidat-Aufgabe und RND-08 Diagnostics. Keine neue Workspace-Tab-Hierarchie erzwingen.

Technische Umsetzung: Bestehende World/Character/Diagnostics/Content-Views erweitern: Collider/Compound/Convex/Mesh, Surface Types, Query Matrix, trigger/joint inspector, Capsule Profiles/clearance, support/step/sweep/normal/penetration overlays, native serialisierte edits/undo, real engine physics preview. Generische PhysicsDebugDraw extrahiert Daten, Renderer visualisiert ohne Vulkan-Abhängigkeit in Physics. Keine Mockmetriken.

Abnahme:

- [ ] Collider Create/Edit/Undo/Redo/Save/Open und versionierte Schema-Migration <!-- c1ca9fa0-ac04-5a1b-8963-35687e0ec477 -->
- [ ] Shape/rotation/scale, layer/response/material, character profile prüfen <!-- 2db8a052-835a-5039-a846-80a321880696 -->
- [ ] Debug draw aus echten Queries, Tick/Revision sichtbar, keine Mockdaten <!-- 8d7b875a-b0e5-5068-9f68-9eff461094d1 -->
- [ ] Studio/Game/Server dieselben Collision Assets; #128-Gate nicht als erledigt markieren <!-- ecb4a828-93d9-5b8b-b489-c8c5d545a2ca -->
- [ ] Native HiDPI/Owner-/Roundtrip und Headless Contract Tests getrennt <!-- 55e66b4c-f446-5a82-914f-6ea35cc813ad -->

Abhängigkeiten: PHY-10 / PHY-P10a · Cooked Collision Shapes laden und World/Server anbinden; PHY-06 / Constraint Registry, Fixed/Hinge/Slider und Joint-Lifecycle pilotieren; PHY-07 / Physics Material Registry und Surface Response aus AST anbinden; PHY-07 / PHY-P08 · Swept Trigger, Occupancy und kritische Event-Pfade entwickeln; PHY-01 / PHY-P02b · Gemeinsame Stance- und Stand-up-Clearance implementieren; STU · P2 | RND-08 · Renderer-Diagnostik und Authoring in bestehende Studio-Views integrieren; STU · P0 | #128 Mesh-Box-Kollision am Kandidaten prüfen

Planung 05.12.2026 · Quellcode-Audit, keine neue Implementierung oder Abnahme. Engine/Game-Pin und Scope vor Umsetzung prüfen; keine Änderung von autoritativen Spielregeln ohne Consumer-/Owner-Gate.

MOV-Integration (05.12.2026): MOV-10: Character Controller Designer konsumiert denselben Physics Inspector/Clearance-/Query-Debug-Vertrag. Keine neue Tab-Hierarchie oder Studio-only Collision.

NET-Integration (06.12.2026): NET-11: Historische Gameplay-Pose-Overlays bauen auf vorhandener PHY Debug Draw API auf.

**CORE Consumer-Ergänzung · 06.12.2026:** Physics Inspector nutzt EntityRef/World Selector und Core trace correlation; Collider/Shape authoring und PHY Debug Draw bleiben zuständig.

World Deep Dive 06.12.2026 · Ergänzung (WLD, offen):
World Studio actual cooked collider shapes, prefab transforms, terrain seam/support und spawn/traversal clearance overlay aus PHY queries.

**STU-Integration · 07.12.2026:** Collider-/Constraint-/Query Inspector nutzt gemeinsame Document/Property Commands und tatsächliche PHY Fixture Runner; sichtbare erzeugte Shape statt nur Wunschparameter.
Gemeinsame STU-Aufgabe: STU · P1 · STU-10 · STU-P09b · Gemeinsamen Laboratory Fixture Runner und Trace-Navigation integrieren (native ID `a2d46810-22c7-5f40-8aeb-f2b4a96dc373`). Bestehender Fach-Scope und Status bleiben erhalten.

**Weitere Teilschritte**

- [ ] Gemeinsame Capsule/Support/Sweep-Diagnostics im Character/Movement Preview nutzen <!-- e3a526ab-adb8-59f0-923d-64477f597826 -->
- [ ] NET: History vs aktuelle Pose und Fehlerstatus ohne Live-World-Mutation darstellen <!-- f19f62c6-73a4-5357-a70d-719d17d42334 -->
- [ ] Physics Inspector nutzt EntityRef/World Selector und Core trace correlation; Collider/Shape authoring und PHY Debug Draw bleiben zuständig. <!-- 5e49f4e9-14c2-59e0-a1c8-f042583b3c61 -->
- [ ] World Studio actual cooked collider shapes, prefab transforms, terrain seam/support und spawn/traversal clearance overlay aus PHY queries. <!-- aad0a7ab-45be-54cf-b2cc-d722086feb5b -->
- [ ] Collider-/Constraint-/Query Inspector nutzt gemeinsame Document/Property Commands und tatsächliche PHY Fixture Runner; sichtbare erzeugte Shape statt nur Wunschparameter. <!-- 0616c16f-25a8-5acb-b609-766979f808cf -->

`f1c84b48-3fd4-567c-bb89-6d1b500f1eec` · `Novacore Studio` · `physics` · `PHY-10` · `aaa-plan`
<!-- Nexus 599be98d-fe5a-55b9-a7ab-8877fc5c96a8 | 2026-12-05T17:35:04.126Z | 2026-12-07T09:36:04.950Z -->
