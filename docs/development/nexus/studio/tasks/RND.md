# NovaCore Studio · Rendering und GPU-Ressourcen

[Gemeinsame Integration](../../README.md) · [NovaCore Engine](../../engine/README.md) · [Nemisis](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/README.md) · [NovaCore Studio](../README.md)

1 Aufgabe · [Reihenfolge](../../ORDER.md) · [NovaCore Engine](../../engine/tasks/RND.md) · [Nemisis](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/RND.md)

| Aufgabe | Nexus | Stufe | Direkte Voraussetzungen |
| --- | --- | ---: | ---: |
| [RND-08 · Renderer-Diagnostik und Authoring in bestehende Studio-Views integrieren](#stu-e064ae8e) | P2 · Offen | 12 | 4 |

<a name="stu-e064ae8e"></a>

## STU · P2 | RND-08 · Renderer-Diagnostik und Authoring in bestehende Studio-Views integrieren

**Offen** · Priorität `mid` · Stufe 12 · [03 · NovaCore Studio · Development-Liste](../reference/Entwicklung.md)

**Voraussetzungen**  [ENG · Lineares HDR und gemeinsame PBR-Materialverträge schaffen](../../engine/tasks/RND.md#eng-751ff853) · [ENG · Asset-Streamer mit I/O, Decode und Residency verbinden](../../engine/tasks/RND.md#eng-94def849) · [STU · PNG/JPEG, Tiling, Shading und Skybox regressionsprüfen](BASE.md#stu-689f6bb0) · [HQ · Revisionsregister vor Consumer-Test aktualisieren](../../INTEGRATION.md#hq-3d61414d)

**Direkte Folgeaufgaben**  [ENG · Renderer-Produktionsgates und Hardware-Matrix abnehmen](../../engine/tasks/RND.md#eng-a0b24358) · [STU · Asset Inspector, Dependency Viewer und Thumbnail-Cache ausbauen](AST.md#stu-7e7de28b) · [STU · PHY-P10b · Physics Inspector, Collision Authoring und Debug Draw in vorhandene Views integrieren](PHY.md#stu-f1c84b48) · [STU · MOV-P10b · Movement Laboratory, Replay Timeline und Profile A/B in Diagnostics](MOV.md#stu-cbbad4f3) · [STU · WLD-P08g · Environment-, Light- und Surface-Regions in bestehende World-Inspector-Panels integrieren](WLD.md#stu-72c532ca) · [STU · STU-P08a · Persistenten parameterbasierten Material-Instance-Editor integrieren](STU.md#stu-ecd7e21b) · [STU · STU-P09a · Workspace-unabhängigen Diagnostics Capture und Source-Identität integrieren](STU.md#stu-fc29c453)

Keine neuen Workspace-Tabs ohne Entscheidung. In vorhandenen World/Materials/Content/Diagnostics-Views echte Engine Settings, GPU Pass Times, VRAM, Upload/Residency, LOD/Overdraw und Supported/Enabled/Active anzeigen. Lighting/Environment/Water/Vegetation/Material-Instanzen über Engine Assets; Shader Graph erst nach Materialverträgen.

Abnahme:

- [ ] Kein Mockwert als GPU-Metrik <!-- cf150ff1-196a-5139-81b6-c59bc2e97701 -->
- [ ] Studio/Game nutzen dieselben Material-/Settings-Verträge <!-- 9041daff-9128-54b9-8e41-0e47dba6b8f5 -->
- [ ] Save/Open/Play Map am exakten Pin <!-- c76ee0c5-f0ad-570b-a7c0-54744e7d1e4c -->
- [ ] HiDPI und native Preview/Fallback prüfen <!-- 647bd58f-6a07-54e3-8c85-029669d1fddf -->

Planung 05.12.2026; kein Build-, Merge- oder Hardware-Nachweis. Vor Umsetzung Scope und exakten Consumer-Pin abgleichen.

Asset Deep Dive 05.12.2026 · Ergänzung:
AST-09 · Asset Import Wizard, Reimport und Content Inspector nutzen bestehende Views und gemeinsame Registry. Dieser Task bleibt RND-08 Renderer-Diagnostics/Authoring, nicht zweiter Asset Browser.

Physics Deep Dive 05.12.2026 · Ergänzung:
PHY-10 · Gemeinsame DebugDraw/Presentation: Physics produziert Bounds/Contacts/Sweeps/Support/Revision, RND visualisiert. Native Physics Inspector bleibt PHY-P10b; Renderer-Diagnostics nicht duplizieren.

**CORE Consumer-Ergänzung · 06.12.2026:** RND GPU-Profiler als fachliche Ansicht mit gemeinsamen CORE Trace IDs, CPU/VRAM getrennt und native Diagnostics View erhalten.

World Deep Dive 06.12.2026 · Ergänzung (WLD, offen):
Existing Studio diagnostics mit World cell/LOD/actual residency/visibility counters aus gemeinsamer RND API speisen.

**STU-Integration · 07.12.2026:** Vorhandene RND Authoring-Task nutzt STU Property/Document/Viewport/Diagnostics; tatsächlicher Material-/Lighting-Consumer, keine separate Renderer-UI-Runtime.
Gemeinsame STU-Aufgabe: STU · P1 · STU-09 · STU-P08a · Persistenten parameterbasierten Material-Instance-Editor integrieren (native ID `ecd7e21b-2e7a-55f7-b705-f2aa186ed95e`). Bestehender Fach-Scope und Status bleiben erhalten.

**Weitere Teilschritte**

- [ ] RND GPU-Profiler als fachliche Ansicht mit gemeinsamen CORE Trace IDs, CPU/VRAM getrennt und native Diagnostics View erhalten. <!-- f48ce988-18fa-59a5-87d0-8d3a40859d4f -->
- [ ] Existing Studio diagnostics mit World cell/LOD/actual residency/visibility counters aus gemeinsamer RND API speisen. <!-- 611cc24f-2624-5ec6-88e0-e804c6a91c87 -->
- [ ] Vorhandene RND Authoring-Task nutzt STU Property/Document/Viewport/Diagnostics; tatsächlicher Material-/Lighting-Consumer, keine separate Renderer-UI-Runtime. <!-- b9fae4b3-1543-58d9-9249-5e1a40c04406 -->

`e064ae8e-3897-5609-b1ed-47ba634899bb` · `Novacore Studio` · `renderer` · `RND-08` · `aaa-plan`
<!-- Nexus 56e7c123-4f2b-5544-a576-0f7f36af8656 | 2026-12-05T10:26:56.556Z | 2026-12-07T09:36:04.950Z -->
