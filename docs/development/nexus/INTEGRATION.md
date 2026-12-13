# Integration und Revisionen

[Gemeinsame Integration](README.md) · [NovaCore Engine](engine/README.md) · [Nemisis](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/README.md) · [NovaCore Studio](studio/README.md)

4 Aufgaben · [Reihenfolge](ORDER.md) · [NovaCore Engine](engine/tasks/BASE.md) · [Nemisis](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/BASE.md) · [NovaCore Studio](studio/tasks/BASE.md)

| Aufgabe | Nexus | Stufe | Direkte Voraussetzungen |
| --- | --- | ---: | ---: |
| [Revisionsregister vor Consumer-Test aktualisieren](#hq-3d61414d) | P0 · Offen | 1 | 0 |
| [#128-Kandidat gegen Game und Studio validieren](#hq-d697e9b8) | P0 · Offen | 3 | 3 |
| [Produktionspin nach Freigabe migrieren](#hq-b7530974) | P0 · Offen | 4 | 1 |
| [Projektstatus und Devlogs abgleichen](#hq-bd45ffe7) | Review · Offen | 1 | 0 |

<a name="hq-3d61414d"></a>

## HQ · P0 | Revisionsregister vor Consumer-Test aktualisieren

**Offen** · Priorität `high` · Stufe 1 · [00 · Gemeinsame Integration & Revisionsregister](reference/Revisionsregister.md)

**Voraussetzungen**  Keine eingetragen

<details><summary>30 direkte Folgeaufgaben</summary>

[HQ · #128-Kandidat gegen Game und Studio validieren](#hq-d697e9b8) · [NEM · Reproduzierbaren vollständigen Match-Test erstellen/prüfen](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/BASE.md#nem-7893fa02) · [NEM · Movement-Lab: Mantle, Slide, Rampen und Kamera](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/BASE.md#nem-f70610b7) · [NEM · Native Observer-Landung belegen](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/BASE.md#nem-0e21a7a3) · [NEM · First-Person Wallrun-Kontakt prüfen](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/BASE.md#nem-d018da23) · [NEM · Nysa-3 Authoring-Roundtrip am Consumer prüfen](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/BASE.md#nem-49af50ae) · [ENG · Nysa Benchmark-Baseline erfassen](engine/tasks/BASE.md#eng-e0ef80a2) · [ENG · Scene-Node-/Matrix-Extraktion planen und testen](engine/tasks/BASE.md#eng-4947baab) · [ENG · KCC/Jolt/Sandbox-Regression prüfen](engine/tasks/BASE.md#eng-bfb8e6c0) · [STU · Native Owner-/HiDPI-Abnahme durchführen](studio/tasks/BASE.md#stu-01348655) · [STU · Content Browser: Portal Drag/Cancel/Undo abnehmen](studio/tasks/BASE.md#stu-61ae9cc1) · [STU · #128 Grip-Offsets am Kandidaten prüfen](studio/tasks/BASE.md#stu-d356f998) · [STU · #128 Mesh-Box-Kollision am Kandidaten prüfen](studio/tasks/BASE.md#stu-a7d8fd76) · [STU · PNG/JPEG, Tiling, Shading und Skybox regressionsprüfen](studio/tasks/BASE.md#stu-689f6bb0) · [STU · Launcher, Focus und Workspace-Wechsel regressionsprüfen](studio/tasks/BASE.md#stu-fbce8b99) · [NEM · Nemisis-Render-Consumer schrittweise auf Engine-Verträge umstellen](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/RND.md#nem-c7c82d17) · [STU · Renderer-Diagnostik und Authoring in bestehende Studio-Views integrieren](studio/tasks/RND.md#stu-e064ae8e) · [ENG · CPU-Import-, Cooker- und Asset-Baseline erfassen](engine/tasks/AST.md#eng-a0cc50c6) · [ENG · Query- und Tick-Kosten im echten KCC/6v6 messen](engine/tasks/PHY.md#eng-16e1c113) · [NEM · PHY-P02a · dt und Support-Informationen durch Facility/Greybox reichen](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/PHY.md#nem-5cb2cd1d) · [NEM · PHY-P03 Consumer · Range/Match auf gemeinsame World Queries migrieren](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/PHY.md#nem-f82fb27b) · [ENG · SRV-P05a · Engine Target-Abhängigkeiten und Server-only Build-Grenzen schneiden](engine/tasks/SRV.md#eng-3e317ec3) · [STU · STU-P01a · Studio Baseline und echte Editor-Workloads erfassen](studio/tasks/STU.md#stu-0e6eb00f) · [STU · STU-P01b · SDL-/X11-Startup-Abbruch des nativen Construction-Gates diagnostizieren](studio/tasks/STU.md#stu-a1b082a7) · [STU · STU-P01c · Studio Capability- und Revisions-Preflight vor Authoring ergänzen](studio/tasks/STU.md#stu-1d0b022a) · [STU · STU-P02a · Projektweiten Dirty State für Map, Grip und weitere Dokumente absichern](studio/tasks/STU.md#stu-5174cdbe) · [STU · STU-P02c · Expliziten Stop-/Detach- und Exit-Vertrag für externe Playtests entwickeln](studio/tasks/STU.md#stu-805d50cc) · [STU · STU-P03a · Input Queue Overflow und Gesture Recovery sicher behandeln](studio/tasks/STU.md#stu-7ed621df) · [NEM · STU-P02g · Game Playtest Admission mit Build-/World-/Manifest-Handshake absichern](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/STU.md#nem-9704e6a4) · [STU · STU-P10b · Versionierten Project Service und explizite Pfad-/Build-Kontexte entwickeln](studio/tasks/STU.md#stu-c55645ae)

</details>

Beide Main-Branches, beide Game-Pins und Erreichbarkeit prüfen. Aktueller beobachteter Stand: Engine b1d639714f68d0d472e1cf8e9c56786522a390ef, Game 2abcee7e51987c221c7bb60c9b6f2874d54ce116, Pins 4957f2de14a10a8a49c74bc18d77e3904e5375bf. Keine Änderungen ohne Freigabe.

**SRV Consumer-Ergänzung · 06.12.2026:** SRV · Revisionsregister vor Dedicated-Consumer-Tests mit exaktem Engine Main, Game Main und tatsächlichem Consumer-Pin plus CI-Lauf/Job/Datum abgleichen.

**ANM Consumer-Ergänzung · 06.12.2026:** ANM: beim gemeinsamen Consumer-Review Engine-main b1d6397 und Game-/Studio-Pin 4957f2d getrennt erfassen; Ozz optional ON/OFF und Rig-/Clip-Revisionen in Revisionsregister übernehmen.

**CORE Consumer-Ergänzung · 06.12.2026:** Vor CORE-Consumer-Abnahme die exakten Engine-/Game- und UI-Pins plus gewähltes ECS-/Job-/JSON-Backend, Build-/Compiler-Flags und Revisionsnachweise erfassen; kein automatischer Repin.

World Deep Dive 06.12.2026 · Ergänzung (WLD, offen):
WLD Revisionsregister um World-Schema 1–4, exakten Game/UI-Pin und getrennte World Source/Gameplay/Visual-Revisions ergänzen; kein Repin ohne Freigabe.

**STU-Integration · 07.12.2026:** Studio Main vs. tatsächliche Game/UI-Pins, Schema 4 / 3, ImGui-Pin und sechs erfolgreiche native Schritte plus X11-Abbruch und nicht erreichten Workspace-Test getrennt dokumentieren.
Gemeinsame STU-Aufgabe: STU · P0 · STU-00 · STU-P01c · Studio Capability- und Revisions-Preflight vor Authoring ergänzen (native ID `1d0b022a-8d69-5d7c-8616-1398c11bfecd`). Bestehender Fach-Scope und Status bleiben erhalten.

**Weitere Teilschritte**

- [ ] Engine main und Game main SHA protokollieren <!-- 35c69088-ad32-5390-8a0b-2152629233d2 -->
- [ ] Beide Pin-Dateien vergleichen <!-- 90fdf6d9-033c-5f5e-a67b-4a889db41456 -->
- [ ] Engine #128 als separates Kandidatenpaket markieren <!-- 352f862b-c22b-5905-8f2b-98e3d0845e68 -->
- [ ] SRV · Revisionsregister vor Dedicated-Consumer-Tests mit exaktem Engine Main, Game Main und tatsächlichem Consumer-Pin plus CI-Lauf/Job/Datum abgleichen. <!-- f8b37f3c-34fe-5da1-9aff-59c3808e7369 -->
- [ ] ANM: beim gemeinsamen Consumer-Review Engine-main b1d6397 und Game-/Studio-Pin 4957f2d getrennt erfassen; Ozz optional ON/OFF und Rig-/Clip-Revisionen in Revisionsregister übernehmen. <!-- bebd8a69-07d0-5168-90eb-dd348c120226 -->
- [ ] Vor CORE-Consumer-Abnahme die exakten Engine-/Game- und UI-Pins plus gewähltes ECS-/Job-/JSON-Backend, Build-/Compiler-Flags und Revisionsnachweise erfassen; kein automatischer Repin. <!-- 6e5a4217-e22e-548c-8bfe-66b6deb0a64f -->
- [ ] WLD Revisionsregister um World-Schema 1–4, exakten Game/UI-Pin und getrennte World Source/Gameplay/Visual-Revisions ergänzen; kein Repin ohne Freigabe. <!-- f45f0d86-84a2-57c6-80e2-ba215ea61260 -->
- [ ] Studio Main vs. tatsächliche Game/UI-Pins, Schema 4 / 3, ImGui-Pin und sechs erfolgreiche native Schritte plus X11-Abbruch und nicht erreichten Workspace-Test getrennt dokumentieren. <!-- 77dbb5fa-4cd7-536f-b6d7-42745ad824f5 -->

`3d61414d-15d1-50af-8c70-8adf4fa7d897` · `Novacore` · `hq` · `P0`
<!-- Nexus 253f06e4-f009-544d-a486-4b544422fedd | 2026-12-05T08:55:26.360Z | 2026-12-07T09:36:04.950Z -->

<a name="hq-d697e9b8"></a>

## HQ · P0 | #128-Kandidat gegen Game und Studio validieren

**Offen** · Priorität `high` · Stufe 3 · [00 · Gemeinsame Integration & Revisionsregister](reference/Revisionsregister.md)

**Voraussetzungen**  [HQ · Revisionsregister vor Consumer-Test aktualisieren](#hq-3d61414d) · [STU · #128 Grip-Offsets am Kandidaten prüfen](studio/tasks/BASE.md#stu-d356f998) · [STU · #128 Mesh-Box-Kollision am Kandidaten prüfen](studio/tasks/BASE.md#stu-a7d8fd76)

**Direkte Folgeaufgaben**  [HQ · Produktionspin nach Freigabe migrieren](#hq-b7530974) · [NEM · WLD-P02c · World-Schema-4-Consumer-Gate am tatsächlichen Game-/Studio-Pin durchführen](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/WLD.md#nem-743e66c1)

Nur isolierter Checkout bzw. Kandidat mit exakt gepaarten Pins; Engine-Contracts, SDK, Game/Studio-Gates und native #128-Workflows. [#128](https://github.com/YoungJibbit95/Novacore-Engine/pull/128). Bei Fehler zuerst Ursache und Owner klären.

World Deep Dive 06.12.2026 · Ergänzung (WLD, offen):
Schema-4-Editor→Game-Consumer und explizite Mesh-Collision im exakten #128-Kandidatenpaar prüfen; WLD-T01/02/10/34.

**STU-Integration · 07.12.2026:** #128-Kandidat auf exakt gepinntem Game/Editor prüfen; Save Grip und Mesh-Collision-Inspector sind kein tatsächlicher Runtime-Nachweis.
Gemeinsame STU-Aufgabe: STU · P0 · STU-00 · STU-P01c · Studio Capability- und Revisions-Preflight vor Authoring ergänzen (native ID `1d0b022a-8d69-5d7c-8616-1398c11bfecd`). Bestehender Fach-Scope und Status bleiben erhalten.

**Weitere Teilschritte**

- [ ] Engine-/SDK-Contracts am exakten SHA <!-- 1ddb3302-11d7-531c-b41c-91f57fc2d604 -->
- [ ] Nemisis-Tests und native Studio-Interaktion <!-- 0653d551-f614-5be3-8585-dd496fa9bbd1 -->
- [ ] Owner-/Review-Belege, keine temporären Pins mergen <!-- aca526ca-b998-5c9a-bc2d-f9391b4283e0 -->
- [ ] Schema-4-Editor→Game-Consumer und explizite Mesh-Collision im exakten #128-Kandidatenpaar prüfen; WLD-T01/02/10/34. <!-- 8735ac14-eb57-5b47-a9bb-de45012f6c33 -->
- [ ] #128-Kandidat auf exakt gepinntem Game/Editor prüfen; Save Grip und Mesh-Collision-Inspector sind kein tatsächlicher Runtime-Nachweis. <!-- 1d0e951d-57fe-5173-8b93-051d322f8a5a -->

`d697e9b8-4d8e-530c-8582-f746937dc35d` · `Novacore` · `hq` · `P0`
<!-- Nexus 7539c489-906b-5878-a688-6985bb241330 | 2026-12-05T08:55:26.360Z | 2026-12-07T09:36:04.950Z -->

<a name="hq-b7530974"></a>

## HQ · P0 | Produktionspin nach Freigabe migrieren

**Offen** · Priorität `high` · Stufe 4 · [00 · Gemeinsame Integration & Revisionsregister](reference/Revisionsregister.md)

**Voraussetzungen**  [HQ · #128-Kandidat gegen Game und Studio validieren](#hq-d697e9b8)

Nur nach bestandenen Candidate-Gates und ausdrücklicher Freigabe beide Pin-Dateien gemeinsam auf den tatsächlich integrierten und erreichbaren Engine-Commit migrieren; Post-Merge-Tests und Register aktualisieren.

World Deep Dive 06.12.2026 · Ergänzung (WLD, offen):
Vor einem Produktionspin die tatsächliche v4 World-Kompatibilität und bestehende authored v1–3 Maps prüfen; kein stilles Upgrade.

**STU-Integration · 07.12.2026:** Vor Repin STU-T04–05, WLD Schema-4 und vollständige native Consumer-Gates belegen; kein automatischer Pinwechsel.
Gemeinsame STU-Aufgabe: STU · P0 · STU-00 · STU-P01c · Studio Capability- und Revisions-Preflight vor Authoring ergänzen (native ID `1d0b022a-8d69-5d7c-8616-1398c11bfecd`). Bestehender Fach-Scope und Status bleiben erhalten.

**Weitere Teilschritte**

- [ ] Vor einem Produktionspin die tatsächliche v4 World-Kompatibilität und bestehende authored v1–3 Maps prüfen; kein stilles Upgrade. <!-- a015f628-a698-53ee-bb95-728f939d1973 -->
- [ ] Vor Repin STU-T04–05, WLD Schema-4 und vollständige native Consumer-Gates belegen; kein automatischer Pinwechsel. <!-- dc28d328-3ec3-5e0a-854b-8d6d53a8cf81 -->

`b7530974-c109-5ec0-84dc-22c64572bed9` · `Novacore` · `hq` · `P0`
<!-- Nexus 885a7e53-ed37-5737-a9d6-6bf87e3d307b | 2026-12-05T08:55:26.360Z | 2026-12-07T09:36:04.950Z -->

<a name="hq-bd45ffe7"></a>

## HQ · Review | Projektstatus und Devlogs abgleichen

**Offen** · Priorität `mid` · Stufe 1 · [00 · Development HQ – Start](reference/Hauptplan.md)

**Voraussetzungen**  Keine eingetragen

Drei Boards mit aktuellen PRs, Issues, Testbelegen und Aufgabenstatus abgleichen. Nur Merge- oder Acceptance-Nachweis als erledigt führen. Keine automatische Sync-Funktion.

`bd45ffe7-3564-53aa-95b5-0c6f81d0ae2b` · `Nemisis` · `hq` · `review`
<!-- Nexus fa4e83e3-5026-5ce0-9a49-b6e5ec81d91e | 2026-12-05T08:55:26.360Z | 2026-12-05T08:55:26.360Z -->
