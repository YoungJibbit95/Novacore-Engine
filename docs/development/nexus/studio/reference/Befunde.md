# 🛠️ Bugregister · Studio

[Gemeinsame Integration](../../README.md) · [NovaCore Engine](../../engine/README.md) · [Nemisis](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/README.md) · [NovaCore Studio](../README.md)

Nexus-Export vom 12. Dezember 2026 · [Aktueller Abgleich](../../README.md)

Datierte Messwerte und Fortschrittsanzeigen gelten für den jeweiligen Quellstand. Die verlinkten Aufgaben enthalten die Voraussetzungen und Abnahmekriterien.

<!-- Nexus note 0085184e-e7f3-5a8f-becf-7a49338183d9 · 2026-12-07T09:36:04.950Z -->

- [🔎 Offene Prüfungen & Triage](#kapitel-1)
- [⚠️ Asset-Authoring · Prüflücken aus AST-Audit](#kapitel-2)
- [🟢 Behobene Regressionen](#kapitel-3)
- [🗂️ Triage-Workflow](#kapitel-4)
- [✍️ Neuen Bug erfassen](#kapitel-5)
- [⚠️ Physics Authoring · offene Contract-Risiken](#kapitel-6)
- [🐛 MOV · Editor-/Consumer-Prüfrisiken](#kapitel-7)
- [📚 Quellen & Belege](#kapitel-8)
- [🐛 NET · 18 technische Befunde und Prüfstellen](#kapitel-9)
- [🐛 SRV · Befunde und Produktionsprüfrisiken · 06.12.2026](#kapitel-10)
- [🐛 ANM · Befunde und Prüfstellen · 06.12.2026](#kapitel-11)
- [🎮 Bereich 08 · Advanced Gameplay Framework](#kapitel-12)
- [🐛 GPL · Triage und Source Findings](#kapitel-13)
- [🐛 CORE-F01–F24 · Quellcodebefunde und Prüfrisiken](#kapitel-14)
- [🐛 WLD · Risikoregister und konkrete Prüfstellen](#kapitel-15)
- [🎧 AUD · Bugtracking & konkrete Prüfrisiken](#kapitel-16)
- [🐛 STU · Prüfrisiken und Codebefunde · Novacore Studio](#kapitel-17)

> **🛠️ Fachanalyse 12 · STU ergänzt**
>
> 12/14 Fachbereiche analysiert und dokumentiert; kein Engine-Fertigstellungsgrad. Neuer STU-Abschnitt weiter unten. 45 neue native Tasks offen. Frühere Fachwidgets bleiben historische Momentaufnahmen.

> **🎧 Fachanalyse 11 · AUD ergänzt**
>
> 11/14 Fachbereiche analysiert und dokumentiert; kein Engine-Fertigstellungsgrad. Neuer AUD-Abschnitt weiter unten. 52 neue native Tasks offen; frühere Fachwidgets bleiben historische Momentaufnahmen.

> **🗺️ Fachanalyse 10 · WLD ergänzt**
>
> 10/14 Fachbereiche analysiert und dokumentiert; kein Engine-Fertigstellungsgrad. WLD-Abschnitt in dieser Note weiter unten. Alle neuen Tasks offen; frühere Fachwidgets bleiben historische Momentaufnahmen.

**Native Bedienung, Dokumente, Katalog und Launcher** · Stand **5. Dezember 2026**

- **Dokumentierte historische Fixes** · 4
- **Prüfpunkte / Triage** · 5
- **Verknüpfte Aufgaben hier** · 1

**Prüflücke**  **Bestätigt**  **Fix gemergt**

> **Fehler ≠ fehlende Abnahme**
>
> Nur reproduzierbare Fehler als bestätigt markieren. Bei offenen Abnahmen ohne Repro „Prüflücke“ verwenden. Ein früherer Fix bleibt gemergt, bis eine neue Regression belegt wird.

> **🌐 Fachanalyse 05 · NET jetzt dokumentiert**
>
> Neuer NET-Abschnitt weiter unten. 5 von 14 Bereichen analysiert und dokumentiert; kein Engine-Fertigstellungsgrad. Frühere RND-/AST-/PHY-/MOV-Statuswidgets sind historische Momentaufnahmen. Alle neuen NET-Aufgaben sind offen.

> **🎮 Fachanalyse 08 · GPL ergänzt**
>
> 8/14 Fachbereiche analysiert und dokumentiert. Kein Engine-Fertigstellungsgrad. Neuer GPL-Abschnitt weiter unten; alle neuen Aufgaben offen. Frühere Fachwidgets bleiben historische Momentaufnahmen.

---

<a name="kapitel-1"></a>

## 🔎 Offene Prüfungen & Triage

**Keine neu bestätigten Bugs aus Prüflücken ableiten**

- **STU-QA-01** · 1280×800 / 1920×1080 und reale HiDPI-Skalierung, Skelettlinien, lange Inspector-Werte.
- **STU-QA-02** · Cancel-Drag, Focus, Save, Undo/Redo nach Workspace-Wechsel mit echtem Katalog.
- **STU-QA-03** · #128 Grip-Offsets und per-instance Box-Kollision: Save/Reopen und echter Spiel-Consumer nach Pin-Migration.
- **STU-QA-04** · Skybox >100×, Rim/Specular, Material-/Surface-Textures bei identischer Szene.
- **STU-QA-05** · Launcher: früher einmal kalter Game-Start >120 s, Retry bestand laut Recovery. Nur bei reproduziertem Auftreten als offener Fehler zählen.

### ✅ Verknüpfte Prüfaufgaben

↳ [STU · P1 · Launcher, Focus und Workspace-Wechsel regressionsprüfen](../tasks/BASE.md#stu-fbce8b99)
Aktueller dokumentierter Launcher, isolierter Pin, sauberer Start/Exit, Cold-start-Zeit protokollieren. Cancel/Tab/Keyboard-Commit, dirty map/history und persistent layout prüfen; nur Repro als Bug.

---

<a name="kapitel-2"></a>

## ⚠️ Asset-Authoring · Prüflücken aus AST-Audit

### AST-R05 · Materialvarianten und Geometry

`WorldMeshResources.cpp` speichert Source-Geometry separat, erzeugt bei Surface-Varianten dennoch Kopien. Test: mehrere identische Meshes, unterschiedliche Texture/Tiling-Overrides; unique geometry allocations und Preview/Game-Parität messen. Kein gemessener Speichergewinn behauptet.

↳ [ENG · P0 · AST-02 · AST-P03 · Shared Geometry ohne Material-/Tiling-Kopien](../../engine/tasks/AST.md#eng-aff4cbc1)
Gemeinsamer Engine-Task · Geometry Identity von Material Binding trennen.

### AST-R07 / R09 · Bounded Preview und Revision Swap

`AssetBrowser` und `AssetPreview` besitzen Schutzlimits und synchronous import. Kein blindes Entfernen der Limits. Große Vorschau/Cancel/Reimport, ungültiger neuer Cook und in-flight GPU-Handle prüfen; alter gültiger Stand bleibt sichtbar, keine stale publication.

↳ [STU · P1 · AST-09 · Content Import Wizard und transaktionalen Reimport integrieren](../tasks/AST.md#stu-c12af618)
Studio Import Wizard mit bounded Engine-Cook/Load, Cancel und safe reimport.

↳ [STU · P1 · AST-09 · Asset Inspector, Dependency Viewer und Thumbnail-Cache ausbauen](../tasks/AST.md#stu-7e7de28b)
Echte Kosten und Fehler im Inspector anzeigen, keine Mockwerte.

---

<a name="kapitel-3"></a>

## 🟢 Behobene Regressionen

**Merge belegt**

- **STU-REG-01** · Pointer-Eintritt + Mouse-down im selben Frame verlor Tab-Klick; #100 Engine und #97 Nemisis integrierten den Fix.
- **STU-REG-02** · A1 verdeckt durch Kollisionskapsel/Hitboxen; #103 Engine / #100 Nemisis gemergt (Helper-Visibility).
- **STU-REG-03** · Navigation-Highlight blockierte Shortcuts nach Drag-Cancel oder Keyboard-Commit; Fix in #108 mit nativer Placement-/Focus-Order-Suite.
- **STU-REG-04** · Inspector-Zahlen waren 02.12 abgeschnitten; #108 vergrößerte Timeline und verbesserte lesbare Bounds/IDs. Restprüfung bei verschiedenen DPI bleibt offen.

---

<a name="kapitel-4"></a>

## 🗂️ Triage-Workflow

- **Verify** · HiDPI
- **Verify** · Cancel/Focus
- **Verify** · #128 Consumer
- **Verify** · Skybox/Surface
- **Verify** · Cold launch
- **Done · Merge** · Eingabefix
- **Done · Merge** · Helper-Visibility
- **Done · Merge** · Shell-Shortcut-Fix

- **1 · Repro** · Exakte Revision und Umgebung festhalten
- **2 · Triage** · Ursache und zuständiges Projekt bestimmen
- **3 · Fix** · Regressionstest und begrenzte Änderung
- **4 · Verify** · Passende Abnahme und belegte Schließung

---

<a name="kapitel-5"></a>

## ✍️ Neuen Bug erfassen

**ID:** STU-BUG-XXX

**Status:** Neu / Repro / Fix / Verify / Closed

**Titel / Subsystem:** …

**Schwere:** P0 Datenverlust/Blocker · P1 Funktionsfehler · P2 Polish

**Revisionen:** Game / Engine / Pin / Build / Branch …

**Umgebung:** OS, GPU/Backend, Auflösung/DPI, Szene, Preset …

**Reproduktion:**

1. …
2. …
3. …

**Erwartet:** …

**Tatsächlich:** …

**Belege:** Log, Screenshot, Trace, Video, PR/Issue …

**Regressionstest / Fix:** …

**Verifikation und Datum:** …

Nur reproduzierbare Fehler als bestätigt markieren. Bei offenen Abnahmen ohne Repro „Prüflücke“ statt Bug verwenden. Operativen Fix als Aufgabe anlegen und diese Notiz zuordnen.

### ✅ Repro- und Fix-Check

- [ ] Repro mit Revision und Umgebung erfassen
- [ ] Erwartetes und tatsächliches Verhalten vergleichen
- [ ] Fix und Regressionstest verknüpfen

---

<a name="kapitel-6"></a>

## ⚠️ Physics Authoring · offene Contract-Risiken

**Repro offen** · PHY-F16: Engine-Box-Proxy-Contract nicht automatisch im untersuchten Game-Pfad aktiv. Arbitrary yaw / orthogonal pitch-roll, positive scale, Collider/visual transform und no-collision Deko überprüfen. Keine allgemeine freie Pitch/Roll-Unterstützung behaupten. PHY-F08: Geometry, SurfaceKind und Material-/Traversal-Policy trennen. PHY-F13: Profile/Preview-Height entspricht bestätigter Stance, nicht bloß Sliderwert.

- [ ] Explizite Box-Proxy-Rollen und Transform-/Bounds-Parität am exakt gepaarten Pin
- [ ] Unbekannter/malformed Shape, falsche scale und unsupported orientation sauber melden
- [ ] Save/Open/Undo/Redo, bestehende Dokumente kompatibel
- [ ] Collision Preview basiert auf derselben bestätigten Physics Revision wie Game

↳ [STU · P0 · #128 Mesh-Box-Kollision am Kandidaten prüfen](../tasks/BASE.md#stu-a7d8fd76)
Gemeinsame kanonische Aufgabe · vorhandenen Status und zugehörige Abnahmekriterien erhalten.

↳ [STU · P1 · PHY-10 · PHY-P10b · Physics Inspector, Collision Authoring und Debug Draw in vorhandene Views integrieren](../tasks/PHY.md#stu-f1c84b48)
Bestehende World/Character/Diagnostics/Content-Views erweitern: Collider/Compound/Convex/Mesh, Surface Types, Query Matrix, trigger/joint inspector, Capsule Profiles/clearance, support/step/sweep/normal/penetration overlays, native serialisierte edits/undo, real engine physics preview. Generische PhysicsDebugDraw extrahiert Daten, Renderer visualisiert ohne Vulkan-Abhängigkeit in Physics. Keine Mockmetriken.
Abnahme: Collider Create/Edit/Undo/Redo/Save/Open und versionierte Schema-Migration; Native HiDPI/Owner-/Roundtrip und Headless Contract Tests getrennt.

---

<a name="kapitel-7"></a>

## 🐛 MOV · Editor-/Consumer-Prüfrisiken

**Prüfung offen** · Keine neuen reproduzierten Studio-Bugs behauptet. MOV-F01–F25 im Engine-/Game-Bugregister sind die fachlichen Quellen. Für Studio insbesondere Profil- und Binding-Parität, shared Simulation und Focus-/Device-Lifecycle prüfen.

### 🧪 MOV-F16 / F18 / F22 · Profile und Actions

Ein Profile Editor darf unvalidierte Config- oder Action-Strings nicht als wirksame Runtime-Settings anzeigen. Neue typed Profile/Action Assets müssen bei Save/Reopen und in Nemisis tatsächlich dieselben Werte anwenden. Fehler im Kandidat lassen last-known-good erhalten; Online-Match bleibt read-only. Repro: Tuning / Deadzone ändern, speichern, erneut öffnen und dieselben Engine-Consumer-Inputs replayen. Keine erfundene Anzeige von Aim-Assist- oder Device-Funktionalität.

↳ [ENG · P0 · MOV-09 · MOV-P07a · Versioniertes, validiertes Movement Profile Asset definieren](../../engine/tasks/MOV.md#eng-baf0d5d9)
Canonical profile schema mit eindeutigen SI-Einheiten, schema/revision/hash, bounds/finite/cross-field checks, ability refs und tickrate. Seconds in Authoring, kanonische Tick deadlines mit dokumentierter rounding policy. AST Registry/Hot Reload nutzen; last-known-good bei Fehler. Keine neuen Defaults ohne Freigabe.

↳ [NEM · P0 · MOV-09 · MOV-P07b · Gemeinsame Training-/Match-Profile und Compatibility Gate anbinden](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/MOV.md#nem-7f40aa9a)
Explizite gemeinsame, validierte Profile-Quelle in GameApp, MatchArena, PrivateMatch und server. Fingerprint aus profile/schema/tickrate/capsule/collision revision/ability params; Client mismatch ablehnen, live Match frozen. Development hot reload nur kontrolliert. Keine Änderung des bestehenden network protocol ohne koordinierte Migration.

↳ [STU · P1 · MOV-10 · MOV-P10a · Movement Inspector und Character Controller Profile Designer integrieren](../tasks/MOV.md#stu-8dd68d5a)
In bestehendem Character Workspace Profile auswählen/editieren: Ground/Air/Jump/Stance/Slide/Dash/Wallrun/Mantle, Surface/Physics-Links; typed Komponenten statt sofort universal graph. Live validation, atomic commit/undo/reload, read-only match profiles. Capsule und preview nutzen Engine Motor; keine eigene Studio-Simulation.

↳ [STU · P1 · MOV-10 · Input Mapping Editor, Deadzone-/Sensitivity-Preview und Context Diagnostics ergänzen](../tasks/MOV.md#stu-9d15007f)
Typisierte Action Assets bearbeiten (bindings, contexts, conflict detection, triggers, curves); live device preview und cm/360 unter definierten assumptions, raw/processed stick graph, profile validation. Bindings exportieren/importieren; keine Hardwaredaten erfinden. Preview nutzt gleiche runtime modifiers.

### 🎥 MOV-F01 / F10 / F15 / F19 / F25 · Preview und Eingabe

Studio Preview nicht vom Frame-/Input-Context abhängig machen. Focus-/Disconnect-Recovery und Relative Mouse Mode, sichere Presentation und Capture-Epochen auch in native Preview prüfen. Diagnostics zeigt tatsächliche Input Age und bestätigte Trajektorie, keine statische Demo-Kurve. Hardware und native Owner-Abnahme ausstehend.

↳ [ENG · P0 · MOV-08 · MOV-P02c · Pre-Simulation-Input-Phase und Catch-up-Timing-Vertrag integrieren](../../engine/tasks/MOV.md#eng-eef2b91b)
Kompatiblen onPollInput / PreSimulation-Callback hinzufügen, Input Pump vor anstehenden Ticks; Events anhand Zeitstempel den richtigen Tick-Intervallen zuordnen. Optionaler later pump für Presentation. Client Catch-up/Recovery von autoritativem Server-Tick trennen; PHY-08 besitzt Substep-Policy, Core später gemeinsame Scheduler. Keine heimlichen Server tick skips.

↳ [ENG · P0 · MOV-07 · MOV-P06 · SDL Gamepad Lifecycle, Mapping und Focus-Recovery härten](../../engine/tasks/MOV.md#eng-ca282dd4)
Symbolischer SDL-to-Engine-Control-Adapter, Physical/Logical-Keycode-Konvention, RAII Device Registry (open/close, hotplug, instance ownership); Focus Loss / disconnect neutral state und epoch, desired vs actual relative mouse state mit kontrolliertem retry. Prüfen, ob weitere SDL-Lifecycle-Pfade existieren. Nicht ungeprüft globale SDL Ownership ändern.

↳ [NEM · P0 · MOV-08 · MOV-P09a · Predicted Aim und High-frequency Presentation Look trennen](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/MOV.md#nem-62b6d493)
Authoritative/predicted AimView, pending unconsumed local Look, cosmetic layer mit sequence cursors. Präsentation aus aktueller predicted view + tatsächlich noch nicht konsumierten Look-Deltas bilden (Pitch Clamp mit ordered events, kein doppeltes Addieren). Late update vor Render Extraction; Gameplay aim und Reticle/optische Kohärenz prüfen.

↳ [STU · P1 · MOV-10 · MOV-P10b · Movement Laboratory, Replay Timeline und Profile A/B in Diagnostics](../tasks/MOV.md#stu-cbbad4f3)
Gemeinsame headless fixtures und Dev Range routes konsumieren: trajectory/capsule/contact overlay, speed graph, input age, requested/pre/post velocity, support/ability reason, tick-step/pause/replay, profile A/B. Graph-Compiler nur Research nach typisierten Operationen. Keine Mockmetriken im Live Inspector.

↳ [STU · P0 · Native Owner-/HiDPI-Abnahme durchführen](../tasks/BASE.md#stu-01348655)
Bestehende native Aufgabe bleibt kanonisch; siehe ergänzten MOV-Integrationsvertrag im Task.

---

<a name="kapitel-8"></a>

## 📚 Quellen & Belege

- [#100](https://github.com/YoungJibbit95/Novacore-Engine/pull/100)
- [#103](https://github.com/YoungJibbit95/Novacore-Engine/pull/103)
- [#108](https://github.com/YoungJibbit95/Novacore-Engine/pull/108)
- [#127](https://github.com/YoungJibbit95/Novacore-Engine/pull/127)
- [#128](https://github.com/YoungJibbit95/Novacore-Engine/pull/128)
- [docs/recovery/PROGRESS.md](https://github.com/YoungJibbit95/Novacore-Engine/blob/main/docs/recovery/PROGRESS.md)
- [docs/recovery/PROGRESS.md](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/recovery/PROGRESS.md)

- [Asset Browser](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/assets/AssetBrowser.cpp)
- [Catalog Thumbnails](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/assets/CatalogThumbnails.cpp)
- [Asset Preview](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/assets/AssetPreview.cpp)
- [World Mesh Resources](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/assets/WorldMeshResources.cpp)
- [World editor build/contract paths](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/CMakeLists.txt)
- [Authored Collision](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/physics/authoring/AuthoredCollision.cpp)

**MOV · Quellcode-Audit (05.12.2026, feste Revisionen)**

- [CharacterWorkspace.cpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/workspaces/character/CharacterWorkspace.cpp)
- [WorkspaceTabs.cpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/workspaces/WorkspaceTabs.cpp)
- [DiagnosticsWorkspace.cpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/workspaces/diagnostics/DiagnosticsWorkspace.cpp)
- [MovementTuning.hpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/include/nemisis/movement/MovementTuning.hpp)
- [FacilityMotor.cpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/movement/FacilityMotor.cpp)

---

<a name="kapitel-9"></a>

## 🐛 NET · 18 technische Befunde und Prüfstellen

**Quellcode-Befunde, keine neu ausgeführten Repros.** „Ist“ bezeichnet belegte Implementierungseigenschaften; Wirkung/Schwere muss im angegebenen Test gemessen werden. NET-F07 ist derselbe Sachverhalt wie PHY-F09.

### NET-F09/F10 · Zeitliche Konsistenz sichtbar machen

Root-/Pose-Timestamp und History Sample Age gemeinsam anzeigen, keine Annahme eines vorhandenen Network Inspectors. Bei fehlenden Samples explizit Unavailable statt scheinbar live.

↳ [NEM · P1 · NET-06 · NET-P06b · Remote Root, Animation und Equipment auf eine Timeline bringen](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/NET.md#nem-1a21371b)
NET-P06b · Remote Root, Animation und Equipment auf eine Timeline bringen

↳ [ENG · P1 · NET-06 · NET-P06a · Mehrsample-Playback, Jitter Buffer und bounded Extrapolation](../../engine/tasks/NET.md#eng-016527ce)
NET-P06a · Mehrsample-Playback, Jitter Buffer und bounded Extrapolation

↳ [STU · P1 · NET-11 · NET-P10b · Network Diagnostics und Command-/Baseline-Timeline in Studio](../tasks/NET.md#stu-7a762ebb)
NET-P10b · Network Diagnostics und Command-/Baseline-Timeline in Studio

↳ [STU · P1 · NET-11 · Historical Gameplay-Pose-/Collision-Overlay im Character/Diagnostics Workspace](../tasks/NET.md#stu-ffeb98e5)
Historical Gameplay-Pose-/Collision-Overlay im Character/Diagnostics Workspace

### NET-F06/F07 · Geometrische Abnahme

Debug Overlays nutzen die autoritative PHY Query und Gameplay-Pose. Unterschiede zu Render LOD und kosmetischer Pose bewusst dokumentieren; keine künstlich erzeugten Fehlerwerte.

↳ [ENG · P1 · PHY-09 · Historischen Hitbox-Asset-/Physics-Pose-Vertrag vorbereiten](../../engine/tasks/PHY.md#eng-87e1a6ed)
Gemeinsamer kanonischer Task; NET nutzt dieselbe ID und ergänzt die Consumer-Abnahme.

↳ [NEM · P0 · PHY-09 · PHY-P03 Consumer · Range/Match auf gemeinsame World Queries migrieren](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/PHY.md#nem-f82fb27b)
Gemeinsamer kanonischer Task; NET nutzt dieselbe ID und ergänzt die Consumer-Abnahme.

↳ [NEM · P1 · NET-10 · NET-P09 · Gameplay-Hitbox-Rig/Gameplay-Pose als Match-Consumer integrieren](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/NET.md#nem-62c563a0)
NET-P09 · Gameplay-Hitbox-Rig/Gameplay-Pose als Match-Consumer integrieren

- **Reproduzieren** · exakte Revision, Map, Seed und Netzwerkbedingungen
- **Isolieren** · erster abweichender Command/Query/Snapshot und Life/Revision
- **Korrigieren** · kanonischen Task nutzen und kleinsten Fix prüfen
- **Abnehmen** · Regression, Consumer und tatsächliche Hardware/WAN getrennt

**🔗 NET-Quellen · feste Audit-Revisionen**

- [tools/world_editor/workspaces/diagnostics/DiagnosticsWorkspace.cpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/workspaces/diagnostics/DiagnosticsWorkspace.cpp)
- [tools/world_editor/workspaces/character/CharacterWorkspace.cpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/workspaces/character/CharacterWorkspace.cpp)
- [tools/world_editor/workspaces/WorkspaceTabs.cpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/workspaces/WorkspaceTabs.cpp)
- [game/src/net/GameAppMatch.cpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/net/GameAppMatch.cpp)
- [game/include/nemisis/dev/DebugTarget.hpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/include/nemisis/dev/DebugTarget.hpp)

---

<a name="kapitel-10"></a>

## 🐛 SRV · Befunde und Produktionsprüfrisiken · 06.12.2026

**20 ursprüngliche Audit-IDs SRV-F01–F20.** Code-Eigenschaft ist nicht gleich neu reproduzierter Laufzeitbug. P0/P1/P2 sind vorgeschlagene Prioritäten, alle neuen Nachweise offen.

> **Prüfgrenze**
>
> Keine neuen Builds, Stalls, Security-, WAN- oder Hardware-Tests ausgeführt. Vor dem Fix mit exaktem SHA, Build, Profil, Map, Seed und Trace reproduzieren. Keine bestehende Bug-/Merge-Historie umschreiben.

- **SRV-F02 · isHeadless und maxFrames entsprechen nicht dem Server-Tick-Vertrag** · P0 · Prüfung offen
- **SRV-F03 · Verstreute 60-Hz-Konstanten** · P0 · Prüfung offen
- **SRV-F04 · Deadline Rebase ohne vollständige Zeitabweichungs-Telemetrie** · P0 · Prüfung offen
- **SRV-F05 · Graceful Shutdown und Drain fehlen** · P0 · Prüfung offen
- **SRV-F06 · Lobby ohne globale Lifetime Deadline** · P0 · Prüfung offen
- **SRV-F07 · Playing Peer Timeout unterbricht Match** · P0 · Prüfung offen
- **SRV-F08 · Terminales Result ohne Receipt/Persistenz** · P0 · Prüfung offen
- **SRV-F09 · Monolithisches statisches Engine Target** · P1 · Prüfung offen
- **SRV-F10 · Relative Map-Pfade und fehlendes unabhängiges Server Package** · P1 · Prüfung offen
- **SRV-F12 · Match-Profil aus Defaults/Prototype Registry** · P1 · Prüfung offen
- **SRV-F14 · RoundStats misst Work, nicht Deadline** · P1 · Prüfung offen
- **SRV-F15 · Feste Respawn-Positionen ohne allgemeine aktuelle Occupancy-Prüfung** · P1 · Prüfung offen
- **SRV-F16 · Headless Debug CI ist kein Linux-Release-Deployment-Gate** · P1 · Prüfung offen
- **SRV-F17 · Synchrones Logging im Serverpfad** · P1 · Prüfung offen
- **SRV-F18 · Process Supervisor und Fleet Lifecycle nicht nachgewiesen** · P2 · Prüfung offen
- **SRV-F19 · Unbekannte Dauerlast- und Multi-Match-Grenzen** · P2 · Prüfung offen
- **SRV-F20 · Probes und Private Bots noch kein allgemeines Load Harness** · P2 · Prüfung offen

---

### SRV-F02 — isHeadless und maxFrames entsprechen nicht dem Server-Tick-Vertrag

**P0** · **Nachweis offen**

**Ist / belegt:** DedicatedServerApp überschreibt isHeadless() nicht; Default false, deshalb yield statt sleep_for(1 ms). maxFrames=120 statt maxTicks; --forever setzt maxFrames=0.

**Auswirkung / Prüfrisiko:** Unnötige Loop-Iteration/CPU und unpräziser Smoke möglich; keine Auswirkung auf Nemisis eigenen sleep_until-Host behaupten.

**Reproduktion und Soll:** Fake Clock/kurzer Prozess-Smoke mit Tick Counter und CPU erfassen; exakt gewünschte Ticks und kontrollierter Shutdown.

**Revision:** Engine `b1d6397`, Game `2abcee7` (jeweilige Quelle).

- [server/src/main.cpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/server/src/main.cpp)
- [engine/include/novacore/core/Application.hpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/include/novacore/core/Application.hpp)
- [engine/src/core/Application.cpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/core/Application.cpp)

- [ ] Exakten Repro und Ausgangstrace dokumentieren
- [ ] Erwarteten Vertrag und minimalen Fix prüfen
- [ ] Neue Regression am gepinnten Consumer ausführen

↳ [ENG · P0 · SRV-01 · SRV-P02a · Novacore Server-Scaffold als tickbasierten Headless Smoke korrigieren](../../engine/tasks/SRV.md#eng-a91d1c42)
SRV-F02: Fake Clock/kurzer Prozess-Smoke mit Tick Counter und CPU erfassen; exakt gewünschte Ticks und kontrollierter Shutdown.

↳ [ENG · P0 · SRV-02 · SRV-P02c · Absoluten Fixed-Tick Scheduler mit bounded Catch-up entwickeln](../../engine/tasks/SRV.md#eng-8755321e)
SRV-F02: Fake Clock/kurzer Prozess-Smoke mit Tick Counter und CPU erfassen; exakt gewünschte Ticks und kontrollierter Shutdown.

---

### SRV-F03 — Verstreute 60-Hz-Konstanten

**P0** · **Nachweis offen**

**Ist / belegt:** stepTime, durationTicks=seconds*60, FixedDelta, Rewind 12 Ticks, Respawn 90 Ticks und Presentation/Codec-Annahmen liegen in mehreren Pfaden.

**Auswirkung / Prüfrisiko:** Einseitige Rate-Änderung kann Respawn, Rewind, Timer, Animation und Input-Zeitvertrag ändern.

**Reproduktion und Soll:** Konstanteninventar und 60/90/120/128 Profile vergleichen; gleiche beabsichtigte Zeitdauern und kompatible Manifest/Protocol-Version.

**Revision:** Engine `b1d6397`, Game `2abcee7` (jeweilige Quelle).

- [game/src/net/FacilityMatch.cpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/net/FacilityMatch.cpp)
- [game/src/net/MatchCommandLine.cpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/net/MatchCommandLine.cpp)
- [game/src/net/MatchRules.cpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/net/MatchRules.cpp)
- [game/include/nemisis/net/MatchRules.hpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/include/nemisis/net/MatchRules.hpp)
- [game/include/nemisis/net/RemoteMatchPlayback.hpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/include/nemisis/net/RemoteMatchPlayback.hpp)
- [game/src/net/FacilityMatchCodec.cpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/net/FacilityMatchCodec.cpp)
- [game/src/net/GameAppMatch.cpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/net/GameAppMatch.cpp)

- [ ] Exakten Repro und Ausgangstrace dokumentieren
- [ ] Erwarteten Vertrag und minimalen Fix prüfen
- [ ] Neue Regression am gepinnten Consumer ausführen

↳ [ENG · P0 · SRV-02 · SRV-P07a · Gemeinsames Simulation Timing Profile mit Sekunden-zu-Ticks-Vertrag](../../engine/tasks/SRV.md#eng-6579f5ae)
SRV-F03: Konstanteninventar und 60/90/120/128 Profile vergleichen; gleiche beabsichtigte Zeitdauern und kompatible Manifest/Protocol-Version.

↳ [NEM · P0 · SRV-03 · SRV-P06b · Nemisis advanceMatch an einen deterministischen Tick-Systemgraph anbinden](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/SRV.md#nem-b86f2ba5)
SRV-F03: Konstanteninventar und 60/90/120/128 Profile vergleichen; gleiche beabsichtigte Zeitdauern und kompatible Manifest/Protocol-Version.

---

### SRV-F04 — Deadline Rebase ohne vollständige Zeitabweichungs-Telemetrie

**P0** · **Nachweis offen**

**Ist / belegt:** next += stepTime; bei next < start - stepTime*4 wird next=start. Work Duration wird während Playing gemessen, verlorene Zeit und Lateness nicht separat.

**Auswirkung / Prüfrisiko:** Match dauert bei Stall real länger; Work P99 erklärt Scheduler-Delay nicht vollständig.

**Reproduktion und Soll:** Fake Clock mit Sleep-Overshoot, Stall und Rebase; Work, Lateness, Deadline Miss und verlorene Zeit separat; kein variabler Gameplay-dt.

**Revision:** Engine `b1d6397`, Game `2abcee7` (jeweilige Quelle).

- [game/src/net/FacilityMatch.cpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/net/FacilityMatch.cpp)

- [ ] Exakten Repro und Ausgangstrace dokumentieren
- [ ] Erwarteten Vertrag und minimalen Fix prüfen
- [ ] Neue Regression am gepinnten Consumer ausführen

↳ [ENG · P0 · SRV-00 · SRV-P01a · Deadline-, Tick- und Clock-Telemetrie definieren](../../engine/tasks/SRV.md#eng-5bb76e9b)
SRV-F04: Fake Clock mit Sleep-Overshoot, Stall und Rebase; Work, Lateness, Deadline Miss und verlorene Zeit separat; kein variabler Gameplay-dt.

↳ [ENG · P0 · SRV-02 · SRV-P02c · Absoluten Fixed-Tick Scheduler mit bounded Catch-up entwickeln](../../engine/tasks/SRV.md#eng-8755321e)
SRV-F04: Fake Clock mit Sleep-Overshoot, Stall und Rebase; Work, Lateness, Deadline Miss und verlorene Zeit separat; kein variabler Gameplay-dt.

↳ [NEM · P0 · SRV-02 · SRV-P02d · Host-Überlastungs- und Deadline-Recovery-Policy anbinden](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/SRV.md#nem-7ac8578b)
SRV-F04: Fake Clock mit Sleep-Overshoot, Stall und Rebase; Work, Lateness, Deadline Miss und verlorene Zeit separat; kein variabler Gameplay-dt.

---

### SRV-F05 — Graceful Shutdown und Drain fehlen

**P0** · **Nachweis offen**

**Ist / belegt:** Endlose Rotation außer singleRound; Hosting nennt Ctrl+C. Kein vollständiger Stop-/Drain-/Finalization-Vertrag. Application::requestStop nutzt bool.

**Auswirkung / Prüfrisiko:** Geplanter Stopp kann aktive Runde oder finalisiertes Result verlieren; bei künftigen Cross-thread Stops Synchronisation prüfen.

**Reproduktion und Soll:** Stop in Boot/Loading/Waiting/Playing/Finished; Result/Queue/Worker/Asset-Lifetime und Exit-Grund kontrolliert.

**Revision:** Engine `b1d6397`, Game `2abcee7` (jeweilige Quelle).

- [game/src/net/FacilityMatch.cpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/net/FacilityMatch.cpp)
- [server/src/main.cpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/server/src/main.cpp)
- [engine/include/novacore/core/Application.hpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/include/novacore/core/Application.hpp)
- [docs/HOSTING.md](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/docs/HOSTING.md)

- [ ] Exakten Repro und Ausgangstrace dokumentieren
- [ ] Erwarteten Vertrag und minimalen Fix prüfen
- [ ] Neue Regression am gepinnten Consumer ausführen

↳ [ENG · P0 · SRV-08 · SRV-P03e · Stop-Token, Drain und RAII-Shutdown-Vertrag implementieren](../../engine/tasks/SRV.md#eng-cbdaae7b)
SRV-F05: Stop in Boot/Loading/Waiting/Playing/Finished; Result/Queue/Worker/Asset-Lifetime und Exit-Grund kontrolliert.

↳ [NEM · P0 · SRV-04 · SRV-P03c · Immutable Match Result und terminale Zustandszustellung definieren](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/SRV.md#nem-fc773f4e)
SRV-F05: Stop in Boot/Loading/Waiting/Playing/Finished; Result/Queue/Worker/Asset-Lifetime und Exit-Grund kontrolliert.

↳ [ENG · P1 · SRV-04 · SRV-P04d · Bounded Result Outbox und idempotente Übergabe vorbereiten](../../engine/tasks/SRV.md#eng-2ccbe5de)
SRV-F05: Stop in Boot/Loading/Waiting/Playing/Finished; Result/Queue/Worker/Asset-Lifetime und Exit-Grund kontrolliert.

---

### SRV-F06 — Lobby ohne globale Lifetime Deadline

**P0** · **Nachweis offen**

**Ist / belegt:** Ready Barrier wartet auf alle belegten und ready Slots; 8 s Peer Timeout; keine gesamte Allocation-/Lobby-Frist.

**Auswirkung / Prüfrisiko:** Reservierte Server können bei unvollständiger Lobby ohne Endzeit belegt bleiben; privates Warten kann ausdrücklich gewollt sein.

**Reproduktion und Soll:** Teilroster mit gültigen Heartbeats und verspätetem Ready; Competitive-Allocation läuft nach konfigurierter Deadline aus, Community-Policy separat.

**Revision:** Engine `b1d6397`, Game `2abcee7` (jeweilige Quelle).

- [game/src/net/FacilityMatch.cpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/net/FacilityMatch.cpp)
- [game/src/net/FacilityMatchClient.cpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/net/FacilityMatchClient.cpp)
- [tests/hosted_match.py](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/tests/hosted_match.py)

- [ ] Exakten Repro und Ausgangstrace dokumentieren
- [ ] Erwarteten Vertrag und minimalen Fix prüfen
- [ ] Neue Regression am gepinnten Consumer ausführen

↳ [NEM · P0 · SRV-04 · SRV-P04a · Allocation-, Lobby- und Ready-Deadlines ergänzen](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/SRV.md#nem-a6cd608d)
SRV-F06: Teilroster mit gültigen Heartbeats und verspätetem Ready; Competitive-Allocation läuft nach konfigurierter Deadline aus, Community-Policy separat.

↳ [NEM · P1 · SRV-04 · SRV-P04b · Match Roster, Slot Reservation und Team-Zuordnung validieren](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/SRV.md#nem-7fc66a8b)
SRV-F06: Teilroster mit gültigen Heartbeats und verspätetem Ready; Competitive-Allocation läuft nach konfigurierter Deadline aus, Community-Policy separat.

---

### SRV-F07 — Playing Peer Timeout unterbricht Match

**P0** · **Nachweis offen**

**Ist / belegt:** Nach 8 s ohne akzeptierte Nachricht: Waiting Peer wird geleert, Playing setzt interrupted und Finished. Playing lastSeen folgt Commands.

**Auswirkung / Prüfrisiko:** Temporäre Unterbrechung eines Spielers kann gesamte 6v6-Runde beenden; separater Heartbeat fehlt in diesem Pfad.

**Reproduktion und Soll:** Reale Headless Clients mit kurzer/langer Unterbrechung, aktuellem Reconnect-/Life-State und Timeout; NET-Session-Contract statt künstlicher Gameplay Inputs.

**Revision:** Engine `b1d6397`, Game `2abcee7` (jeweilige Quelle).

- [game/src/net/FacilityMatch.cpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/net/FacilityMatch.cpp)
- [game/src/net/FacilityMatchClient.cpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/net/FacilityMatchClient.cpp)
- [tests/match_lobby_timeout_tests.cpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/tests/match_lobby_timeout_tests.cpp)

- [ ] Exakten Repro und Ausgangstrace dokumentieren
- [ ] Erwarteten Vertrag und minimalen Fix prüfen
- [ ] Neue Regression am gepinnten Consumer ausführen

↳ [NEM · P0 · SRV-04 · SRV-P04c · Playing Disconnect und Reconnect als Match-Policy integrieren](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/SRV.md#nem-8c137f18)
SRV-F07: Reale Headless Clients mit kurzer/langer Unterbrechung, aktuellem Reconnect-/Life-State und Timeout; NET-Session-Contract statt künstlicher Gameplay Inputs.

↳ [NEM · P1 · SRV-08 · SRV-P04e · Runtime-Failure-Klassifikation und begrenzte Management-Hooks integrieren](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/SRV.md#nem-9edfc2fb)
SRV-F07: Reale Headless Clients mit kurzer/langer Unterbrechung, aktuellem Reconnect-/Life-State und Timeout; NET-Session-Contract statt künstlicher Gameplay Inputs.

---

### SRV-F08 — Terminales Result ohne Receipt/Persistenz

**P0** · **Nachweis offen**

**Ist / belegt:** Finished sendet ungefähr alle vier Pulses, endet nach 40 terminalen Pulses (~0,667 s @60 Hz normal). MATCH_RESULT ist Konsolenausgabe. Kein dauerhaftes Result Receipt nachgewiesen.

**Auswirkung / Prüfrisiko:** Verlorene letzte Pakete oder Prozessende können Ergebniszustellung und spätere Auswertung verhindern.

**Reproduktion und Soll:** Drop terminaler Nachrichten, Retry, Wiederholung, Roundwechsel und Backend offline testen; finalisiertes Result bleibt immutable und idempotent.

**Revision:** Engine `b1d6397`, Game `2abcee7` (jeweilige Quelle).

- [game/src/net/FacilityMatch.cpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/net/FacilityMatch.cpp)
- [game/src/net/FacilityMatchClient.cpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/net/FacilityMatchClient.cpp)
- [game/src/net/MatchSimulation.cpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/net/MatchSimulation.cpp)

- [ ] Exakten Repro und Ausgangstrace dokumentieren
- [ ] Erwarteten Vertrag und minimalen Fix prüfen
- [ ] Neue Regression am gepinnten Consumer ausführen

↳ [NEM · P0 · SRV-04 · SRV-P03c · Immutable Match Result und terminale Zustandszustellung definieren](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/SRV.md#nem-fc773f4e)
SRV-F08: Drop terminaler Nachrichten, Retry, Wiederholung, Roundwechsel und Backend offline testen; finalisiertes Result bleibt immutable und idempotent.

↳ [ENG · P1 · SRV-04 · SRV-P04d · Bounded Result Outbox und idempotente Übergabe vorbereiten](../../engine/tasks/SRV.md#eng-2ccbe5de)
SRV-F08: Drop terminaler Nachrichten, Retry, Wiederholung, Roundwechsel und Backend offline testen; finalisiertes Result bleibt immutable und idempotent.

---

### SRV-F09 — Monolithisches statisches Engine Target

**P1** · **Nachweis offen**

**Ist / belegt:** Subsystem-CMake-Dateien fügen Sources zu novacore_engine hinzu, SDL/Vulkan deaktivierbar. nemisis_match enthält auch PlayerCameraRig.cpp.

**Auswirkung / Prüfrisiko:** Build-/Abhängigkeitsgrenzen sind zu grob; endgültige Linker- und Speicherwirkung ungemessen, unbenutzte Objects können entfallen.

**Reproduktion und Soll:** Link Map/Binary/Runtime Dependencies mit und ohne Backend prüfen. Gameplay Eye Geometry separat; CPU Gameplay Pose erhalten.

**Revision:** Engine `b1d6397`, Game `2abcee7` (jeweilige Quelle).

- [CMakeLists.txt](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/CMakeLists.txt)
- [cmake/FacilityMatch.cmake](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/cmake/FacilityMatch.cmake)
- [cmake/Physics.cmake](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/cmake/Physics.cmake)
- [cmake/NovacoreConfig.cmake.in](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/cmake/NovacoreConfig.cmake.in)

- [ ] Exakten Repro und Ausgangstrace dokumentieren
- [ ] Erwarteten Vertrag und minimalen Fix prüfen
- [ ] Neue Regression am gepinnten Consumer ausführen

↳ [ENG · P1 · SRV-05 · SRV-P05a · Engine Target-Abhängigkeiten und Server-only Build-Grenzen schneiden](../../engine/tasks/SRV.md#eng-3e317ec3)
SRV-F09: Link Map/Binary/Runtime Dependencies mit und ohne Backend prüfen. Gameplay Eye Geometry separat; CPU Gameplay Pose erhalten.

↳ [NEM · P1 · SRV-05 · SRV-P05b · Gameplay Eye Geometry von Camera Presentation isolieren](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/SRV.md#nem-666daea3)
SRV-F09: Link Map/Binary/Runtime Dependencies mit und ohne Backend prüfen. Gameplay Eye Geometry separat; CPU Gameplay Pose erhalten.

↳ [NEM · P1 · SRV-09 · SRV-P05d · Eigenständiges Linux-x86-64 Release Package und Clean-Install-Test herstellen](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/SRV.md#nem-5668f6c4)
SRV-F09: Link Map/Binary/Runtime Dependencies mit und ohne Backend prüfen. Gameplay Eye Geometry separat; CPU Gameplay Pose erhalten.

---

### SRV-F10 — Relative Map-Pfade und fehlendes unabhängiges Server Package

**P1** · **Nachweis offen**

**Ist / belegt:** Helion/Nysa .map/.match relativ CWD; configure_file kopiert vier Gameplay-Dateien. Alle Rotation-Maps vor Bind validiert.

**Auswirkung / Prüfrisiko:** Serverinstallation kann bei falschem CWD oder inkompatiblen Daten scheitern; kein vollständiger Release Root/Closure.

**Reproduktion und Soll:** Clean Directory mit/ohne korrekte Closure; Negativtest ohne Nysa bereits vorhanden und erhalten. Kein MATCH_LISTEN/Ready bei ungültigen Daten.

**Revision:** Engine `b1d6397`, Game `2abcee7` (jeweilige Quelle).

- [game/src/net/LoreMatchLayout.cpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/net/LoreMatchLayout.cpp)
- [game/src/dev/GreyboxWorld.cpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/dev/GreyboxWorld.cpp)
- [cmake/FacilityMatch.cmake](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/cmake/FacilityMatch.cmake)
- [tests/hosted_match.py](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/tests/hosted_match.py)

- [ ] Exakten Repro und Ausgangstrace dokumentieren
- [ ] Erwarteten Vertrag und minimalen Fix prüfen
- [ ] Neue Regression am gepinnten Consumer ausführen

↳ [NEM · P0 · SRV-06 · SRV-P05c · Expliziten Server Package Root und Gameplay-Manifest-Consumer anbinden](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/SRV.md#nem-1efc27fe)
SRV-F10: Clean Directory mit/ohne korrekte Closure; Negativtest ohne Nysa bereits vorhanden und erhalten. Kein MATCH_LISTEN/Ready bei ungültigen Daten.

↳ [NEM · P1 · SRV-09 · SRV-P05d · Eigenständiges Linux-x86-64 Release Package und Clean-Install-Test herstellen](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/SRV.md#nem-5668f6c4)
SRV-F10: Clean Directory mit/ohne korrekte Closure; Negativtest ohne Nysa bereits vorhanden und erhalten. Kein MATCH_LISTEN/Ready bei ungültigen Daten.

---

### SRV-F12 — Match-Profil aus Defaults/Prototype Registry

**P1** · **Nachweis offen**

**Ist / belegt:** MatchArena konstruiert motor_ mit Defaults; registerPrototypeLoadout stellt Definitionen bereit. Game Training kann JSON laden.

**Auswirkung / Prüfrisiko:** Tuning- und Config-Abweichungen gegenüber Training/Prediction; Gameplay Manifest noch nicht vollständig eingefroren.

**Reproduktion und Soll:** Vergleich tatsächlicher Game-/Server Profiles; invalid Profile und Mismatch ablehnen; MOV-09/NET-03 kanonisch anbinden.

**Revision:** Engine `b1d6397`, Game `2abcee7` (jeweilige Quelle).

- [game/src/net/MatchRules.cpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/net/MatchRules.cpp)
- [game/include/nemisis/net/MatchRules.hpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/include/nemisis/net/MatchRules.hpp)
- [game/src/net/MatchCommandLine.cpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/net/MatchCommandLine.cpp)

- [ ] Exakten Repro und Ausgangstrace dokumentieren
- [ ] Erwarteten Vertrag und minimalen Fix prüfen
- [ ] Neue Regression am gepinnten Consumer ausführen

↳ [ENG · P0 · SRV-02 · SRV-P07a · Gemeinsames Simulation Timing Profile mit Sekunden-zu-Ticks-Vertrag](../../engine/tasks/SRV.md#eng-6579f5ae)
SRV-F12: Vergleich tatsächlicher Game-/Server Profiles; invalid Profile und Mismatch ablehnen; MOV-09/NET-03 kanonisch anbinden.

↳ [NEM · P0 · SRV-06 · SRV-P05c · Expliziten Server Package Root und Gameplay-Manifest-Consumer anbinden](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/SRV.md#nem-1efc27fe)
SRV-F12: Vergleich tatsächlicher Game-/Server Profiles; invalid Profile und Mismatch ablehnen; MOV-09/NET-03 kanonisch anbinden.

---

### SRV-F14 — RoundStats misst Work, nicht Deadline

**P1** · **Nachweis offen**

**Ist / belegt:** 1000 Buckets à 100 µs, P50/P95/P99/Max/over_budget und Snapshot-Bytes; record während Playing. Send-Counter zählt Aufrufversuche.

**Auswirkung / Prüfrisiko:** Kurzer Work Tick kann dennoch verspätet sein; aggregierte P99 und Send-Zählung sind keine Delivery-Messung.

**Reproduktion und Soll:** Jitter/Log-Sink/Send-Status-Fixtures; Start Lateness, actual finish, CPU und erfolgreiche Send Status getrennt exportieren.

**Revision:** Engine `b1d6397`, Game `2abcee7` (jeweilige Quelle).

- [game/src/net/FacilityMatch.cpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/net/FacilityMatch.cpp)
- [docs/recovery/PROGRESS.md#L1447-L1472](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/docs/recovery/PROGRESS.md#L1447-L1472)

- [ ] Exakten Repro und Ausgangstrace dokumentieren
- [ ] Erwarteten Vertrag und minimalen Fix prüfen
- [ ] Neue Regression am gepinnten Consumer ausführen

↳ [ENG · P0 · SRV-00 · SRV-P01a · Deadline-, Tick- und Clock-Telemetrie definieren](../../engine/tasks/SRV.md#eng-5bb76e9b)
SRV-F14: Jitter/Log-Sink/Send-Status-Fixtures; Start Lateness, actual finish, CPU und erfolgreiche Send Status getrennt exportieren.

↳ [ENG · P1 · SRV-08 · SRV-P08d · Structured Server Logs, bounded Exporter und aggregierbare Metriken anbinden](../../engine/tasks/SRV.md#eng-41304189)
SRV-F14: Jitter/Log-Sink/Send-Status-Fixtures; Start Lateness, actual finish, CPU und erfolgreiche Send Status getrennt exportieren.

↳ [NEM · P0 · SRV-00 · SRV-P01b · Server-Ressourcenbaseline und System-Slices erfassen](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/SRV.md#nem-9b86fe40)
SRV-F14: Jitter/Log-Sink/Send-Status-Fixtures; Start Lateness, actual finish, CPU und erfolgreiche Send Status getrennt exportieren.

---

### SRV-F15 — Feste Respawn-Positionen ohne allgemeine aktuelle Occupancy-Prüfung

**P1** · **Nachweis offen**

**Ist / belegt:** Lore-Spawn beim Arena-Konstruktor auf Geometrie und Overlap geprüft; MatchArena::spawn setzt feste Position und State.

**Auswirkung / Prüfrisiko:** Bei später dynamischer World und Character-Kollision können statische Spawns ungültig werden. Kein aktuell reproduzierter Spawn-Bug.

**Reproduktion und Soll:** Aktuelle Dynamic/Character Occupancy, Bounds, Support und Clearance bei Respawn prüfen; Game bestimmt erlaubte Auswahl.

**Revision:** Engine `b1d6397`, Game `2abcee7` (jeweilige Quelle).

- [game/src/net/MatchRules.cpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/net/MatchRules.cpp)
- [game/src/net/LoreMatchLayout.cpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/net/LoreMatchLayout.cpp)
- [game/src/net/MatchSimulation.cpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/net/MatchSimulation.cpp)

- [ ] Exakten Repro und Ausgangstrace dokumentieren
- [ ] Erwarteten Vertrag und minimalen Fix prüfen
- [ ] Neue Regression am gepinnten Consumer ausführen

↳ [NEM · P1 · SRV-04 · SRV-P06c · Autoritative Spawn- und Respawn-Validierung erweitern](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/SRV.md#nem-b346d109)
SRV-F15: Aktuelle Dynamic/Character Occupancy, Bounds, Support und Clearance bei Respawn prüfen; Game bestimmt erlaubte Auswahl.

---

### SRV-F16 — Headless Debug CI ist kein Linux-Release-Deployment-Gate

**P1** · **Nachweis offen**

**Ist / belegt:** Exakte CI belegt Headless Ubuntu/Windows einschließlich Hosted Match. Keine eigenständige Production-Installation oder lange WAN-Last daraus belegt.

**Auswirkung / Prüfrisiko:** Release Link/Runtime Dependencies, Package Root und Supervisor-/Shutdown-Verträge bleiben offen.

**Reproduktion und Soll:** Clean Linux Release Package ohne Checkout installieren, 1v1/6v6 echte Prozesse, Negativtests und separate WAN-/Soak-Gates.

**Revision:** Engine `b1d6397`, Game `2abcee7` (jeweilige Quelle).

- [CMakePresets.json](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/CMakePresets.json)
- [.github/workflows/ci.yml](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/.github/workflows/ci.yml)
- [.github/workflows/ci.yml](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/.github/workflows/ci.yml)
- [cmake/NovacoreConfig.cmake.in](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/cmake/NovacoreConfig.cmake.in)

- [ ] Exakten Repro und Ausgangstrace dokumentieren
- [ ] Erwarteten Vertrag und minimalen Fix prüfen
- [ ] Neue Regression am gepinnten Consumer ausführen

↳ [NEM · P1 · SRV-09 · SRV-P05d · Eigenständiges Linux-x86-64 Release Package und Clean-Install-Test herstellen](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/SRV.md#nem-5668f6c4)
SRV-F16: Clean Linux Release Package ohne Checkout installieren, 1v1/6v6 echte Prozesse, Negativtests und separate WAN-/Soak-Gates.

↳ [NEM · P1 · SRV-09 · SRV-P05e · systemd Host Supervisor, Berechtigungs- und Shutdown-Profil pilotieren](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/SRV.md#nem-1ee53831)
SRV-F16: Clean Linux Release Package ohne Checkout installieren, 1v1/6v6 echte Prozesse, Negativtests und separate WAN-/Soak-Gates.

↳ [ENG · P0 · SRV-12 · SRV-P05g · Server Runtime-, Scheduler- und unabhängige SDK-/Package-Gates abnehmen](../../engine/tasks/SRV.md#eng-e6e28aaf)
SRV-F16: Clean Linux Release Package ohne Checkout installieren, 1v1/6v6 echte Prozesse, Negativtests und separate WAN-/Soak-Gates.

---

### SRV-F17 — Synchrones Logging im Serverpfad

**P1** · **Nachweis offen**

**Ist / belegt:** Logger::write hält mutex_ und std::cout; Host direkte Ausgaben/flush mit std::endl.

**Auswirkung / Prüfrisiko:** Langsamer Pipe/Log Sink kann kritische Tickarbeit verzögern. Einfluss auf echte Latenz nicht gemessen.

**Reproduktion und Soll:** Kontrolliert langsamen Sink bei Debug/Trace vergleichen; bounded queue, drop counters, Result Outbox separat.

**Revision:** Engine `b1d6397`, Game `2abcee7` (jeweilige Quelle).

- [engine/src/core/Log.cpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/core/Log.cpp)
- [game/src/net/FacilityMatch.cpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/net/FacilityMatch.cpp)

- [ ] Exakten Repro und Ausgangstrace dokumentieren
- [ ] Erwarteten Vertrag und minimalen Fix prüfen
- [ ] Neue Regression am gepinnten Consumer ausführen

↳ [ENG · P1 · SRV-08 · SRV-P08d · Structured Server Logs, bounded Exporter und aggregierbare Metriken anbinden](../../engine/tasks/SRV.md#eng-41304189)
SRV-F17: Kontrolliert langsamen Sink bei Debug/Trace vergleichen; bounded queue, drop counters, Result Outbox separat.

↳ [ENG · P0 · SRV-00 · SRV-P01a · Deadline-, Tick- und Clock-Telemetrie definieren](../../engine/tasks/SRV.md#eng-5bb76e9b)
SRV-F17: Kontrolliert langsamen Sink bei Debug/Trace vergleichen; bounded queue, drop counters, Result Outbox separat.

---

### SRV-F18 — Process Supervisor und Fleet Lifecycle nicht nachgewiesen

**P2** · **Nachweis offen**

**Ist / belegt:** Manueller Prozess pro Port, serielle Rotation; kein nachgewiesener Allocation/Health/Drain/Fleet-Vertrag.

**Auswirkung / Prüfrisiko:** Spätere öffentliche Flotte benötigt isolierten Betrieb, ohne vorzeitigen Cluster-Bau.

**Reproduktion und Soll:** Einzelhost-Release und Supervisor zuerst, dann lokale Allocation-/Canary-/Drain-Fixture; Matchmaking erst hinter bestehendem Owner-Gate.

**Revision:** Engine `b1d6397`, Game `2abcee7` (jeweilige Quelle).

- [docs/HOSTING.md](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/docs/HOSTING.md)
- [docs/recovery/ROADMAP.md](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/docs/recovery/ROADMAP.md)
- [game/src/net/FacilityMatch.cpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/net/FacilityMatch.cpp)

- [ ] Exakten Repro und Ausgangstrace dokumentieren
- [ ] Erwarteten Vertrag und minimalen Fix prüfen
- [ ] Neue Regression am gepinnten Consumer ausführen

↳ [NEM · P1 · SRV-09 · SRV-P05e · systemd Host Supervisor, Berechtigungs- und Shutdown-Profil pilotieren](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/SRV.md#nem-1ee53831)
SRV-F18: Einzelhost-Release und Supervisor zuerst, dann lokale Allocation-/Canary-/Drain-Fixture; Matchmaking erst hinter bestehendem Owner-Gate.

↳ [ENG · P2 · SRV-10 · SRV-P10a · Server Instance Inventory und Allocation Lifecycle entwerfen](../../engine/tasks/SRV.md#eng-ac601b83)
SRV-F18: Einzelhost-Release und Supervisor zuerst, dann lokale Allocation-/Canary-/Drain-Fixture; Matchmaking erst hinter bestehendem Owner-Gate.

↳ [NEM · P2 · SRV-10 · SRV-P10b · Fleet Controller, Ready Reserve und Rolling Update als Pilot evaluieren](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/SRV.md#nem-adf68b53)
SRV-F18: Einzelhost-Release und Supervisor zuerst, dann lokale Allocation-/Canary-/Drain-Fixture; Matchmaking erst hinter bestehendem Owner-Gate.

---

### SRV-F19 — Unbekannte Dauerlast- und Multi-Match-Grenzen

**P2** · **Nachweis offen**

**Ist / belegt:** Historische 1200-Tick-12-Client-Messung, funktionaler Prozess-Test; keine daraus abgeleitete sichere CPU-/RAM-Hostdichte.

**Auswirkung / Prüfrisiko:** Überbuchung und Ressourcenwachstum können trotz grüner kurzer Tests auftreten.

**Reproduktion und Soll:** 1/2/4/8 Prozesse mit getrennten Clients und 10min/1h/4h/24h Profilen; P99, Deadline, RSS, Queue und Result Konsens.

**Revision:** Engine `b1d6397`, Game `2abcee7` (jeweilige Quelle).

- [docs/recovery/PROGRESS.md#L1447-L1472](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/docs/recovery/PROGRESS.md#L1447-L1472)
- [tests/hosted_match.py](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/tests/hosted_match.py)
- [game/src/net/FacilityMatch.cpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/net/FacilityMatch.cpp)

- [ ] Exakten Repro und Ausgangstrace dokumentieren
- [ ] Erwarteten Vertrag und minimalen Fix prüfen
- [ ] Neue Regression am gepinnten Consumer ausführen

↳ [NEM · P1 · SRV-07 · SRV-P08c · CPU Scheduling und Multi-Process Capacity Benchmark durchführen](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/SRV.md#nem-923f7317)
SRV-F19: 1/2/4/8 Prozesse mit getrennten Clients und 10min/1h/4h/24h Profilen; P99, Deadline, RSS, Queue und Result Konsens.

↳ [ENG · P1 · SRV-06 · SRV-P08a · Server Memory Scope, Allocator-Budgets und High-Water Telemetrie definieren](../../engine/tasks/SRV.md#eng-612691ea)
SRV-F19: 1/2/4/8 Prozesse mit getrennten Clients und 10min/1h/4h/24h Profilen; P99, Deadline, RSS, Queue und Result Konsens.

↳ [NEM · P0 · SRV-12 · SRV-P01c · Server Production Readiness, Capacity/Soak/Recovery und Owner-Gates abnehmen](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/SRV.md#nem-c9fdbf0f)
SRV-F19: 1/2/4/8 Prozesse mit getrennten Clients und 10min/1h/4h/24h Profilen; P99, Deadline, RSS, Queue und Result Konsens.

---

### SRV-F20 — Probes und Private Bots noch kein allgemeines Load Harness

**P2** · **Nachweis offen**

**Ist / belegt:** PrivateMatch Navigation Grid 1,25m, vier Distance Fields; externe Probes/Profilbots; dimensioniert aus World Bounds, width*height vor Allokation gezielt prüfen.

**Auswirkung / Prüfrisiko:** Workloads unterschiedlich; CPU-/Netzlast nicht gleich. Große/ungültige Grid Bounds können Ressourcenlimits verletzen.

**Reproduktion und Soll:** Headless/Private/WAN Workloads trennen; checked Grid-Budgets, Seeds, Cleanup und Multi-Process-Trace mit deterministischem Konsens.

**Revision:** Engine `b1d6397`, Game `2abcee7` (jeweilige Quelle).

- [game/src/net/PrivateMatch.cpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/net/PrivateMatch.cpp)
- [game/src/net/FacilityMatch.cpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/net/FacilityMatch.cpp)
- [game/src/net/LoreProfile.cpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/net/LoreProfile.cpp)
- [tests/hosted_match.py](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/tests/hosted_match.py)

- [ ] Exakten Repro und Ausgangstrace dokumentieren
- [ ] Erwarteten Vertrag und minimalen Fix prüfen
- [ ] Neue Regression am gepinnten Consumer ausführen

↳ [NEM · P1 · SRV-11 · SRV-P09a · Bestehende Headless Probes zu Server Load Harness erweitern](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/SRV.md#nem-8627b62d)
SRV-F20: Headless/Private/WAN Workloads trennen; checked Grid-Budgets, Seeds, Cleanup und Multi-Process-Trace mit deterministischem Konsens.

↳ [ENG · P1 · SRV-11 · SRV-P09b · Autoritativen Headless Replay Runner und Checkpoint-Contract entwickeln](../../engine/tasks/SRV.md#eng-4d679af2)
SRV-F20: Headless/Private/WAN Workloads trennen; checked Grid-Budgets, Seeds, Cleanup und Multi-Process-Trace mit deterministischem Konsens.

**SRV Keywords:** `dedicated-server` · `SRV` · `fixed-tick` · `headless` · `match-lifecycle` · `deployment` · `QA`

---

<a name="kapitel-11"></a>

## 🐛 ANM · Befunde und Prüfstellen · 06.12.2026

**18 ursprüngliche Audit-IDs ANM-F01–F18 plus vier zusätzliche fokussierte Prüfstellen (F19–F22).** Prioritäten sind Planung; belegte Code-Eigenschaften ≠ neu reproduzierte Bugs.

> **Prüfgrenze**
>
> Keine neuen Builds, Animation Captures, GPU-, Runtime- oder Artist-Tests. Exakte Repro- und Acceptance-Nachweise sind offen; keine frühere Bug-/Merge-Historie umschreiben.

- **ANM-F04 · Rig-spezifische Bone-/Asset-/Clip-Branches** · P0 · Prüfung offen
- **ANM-F05 · Normalen bei nichtuniformer Scale** · P0 · Prüfung offen
- **ANM-F06 · SamplePending bei vorzeitigem Return** · P0 · Prüfung offen
- **ANM-F09 · Cubic Spline nur linear approximiert** · P1 · Prüfung offen
- **ANM-F11 · Studio GripProfile und Game Mount-Pfade getrennt** · P1 · Prüfung offen
- **ANM-F12 · Project-IK iterative Pose-Kopien** · P1 · Prüfung offen
- **ANM-F13 · GPU Budget/Fallback kann dauerhaft teuer sein** · P1 · Prüfung offen
- **ANM-F16 · Studio CPU-Preview und temporäre Edits** · P1 · Prüfung offen
- **ANM-F17 · Allgemeine Rig-/Retarget-/Graph Assets fehlen** · P1 · Prüfung offen
- **ANM-F19 · Zusatzprüfung: Scale-Segment und kumuliertes Bytebudget** · P1 · Prüfung offen
- **ANM-F20 · Zusatzprüfung: komponentenweises Matrix-Mount-Blending** · P1 · Prüfung offen
- **ANM-F21 · Zusatzprüfung: native State-Änderung vor erfolgreichem Pose-Build** · P1 · Prüfung offen
- **ANM-F22 · Zusatzprüfung: Rig-/Skin-Index- und Output-Reuse** · P1 · Prüfung offen

---

### ANM-F04 — Rig-spezifische Bone-/Asset-/Clip-Branches

**P0** · **Nachweis offen**

**Ist / belegt:** Chest control vs DEF branch, DEF-finger names, A1/Project, sidearm und Vesper hardcoded.

**Auswirkung / Prüfrisiko:** Integration neuer Characters erzwingt C++-Sondercode; Gefahr, echte deforming helper zu verlieren.

**Reproduktion und Soll:** A1/Project Profile mit realen Chain-/Socket-/Axis-IDs erstellen; Migration gegen originale Pose/weights/contacts vergleichen.

**Revision:** Engine `b1d6397`, Game `2abcee7` (jeweilige Quelle).

- [game/src/player/PlayerSkeletalAnimator.cpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/player/PlayerSkeletalAnimator.cpp)
- [game/src/player/ProjectHandConstraints.cpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/player/ProjectHandConstraints.cpp)
- [game/src/player/PlayerHandConstraints.cpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/player/PlayerHandConstraints.cpp)
- [game/src/dev/DevRangeRenderScene.cpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/dev/DevRangeRenderScene.cpp)

- [ ] Repro und Ausgangstrace dokumentieren
- [ ] Minimalen Fix und unabhängigen Oracle prüfen
- [ ] Regression am gepinnten Consumer ausführen

↳ [ENG · P0 · ANM-02 · ANM-P03a · Versioniertes Skeleton-/RigDefinition-Schema und semantische IDs definieren](../../engine/tasks/ANM.md#eng-baeefb6c)
ANM-F04 · A1/Project Profile mit realen Chain-/Socket-/Axis-IDs erstellen; Migration gegen originale Pose/weights/contacts vergleichen.

↳ [NEM · P0 · ANM-02 · ANM-P03c · A1- und Project-Rig-spezifische Daten in Rig Profiles migrieren](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/ANM.md#nem-d7abcfcd)
ANM-F04 · A1/Project Profile mit realen Chain-/Socket-/Axis-IDs erstellen; Migration gegen originale Pose/weights/contacts vergleichen.

---

### ANM-F05 — Normalen bei nichtuniformer Scale

**P0** · **Nachweis offen**

**Ist / belegt:** CPU und GPU verwenden linearen 3×3-Anteil gewichteter Skin Matrices und normalisieren.

**Auswirkung / Prüfrisiko:** Allgemein nicht orthogonal zur deformierten Oberfläche; CPU/GPU-Parität allein kann gemeinsamen Fehler verdecken.

**Reproduktion und Soll:** Analytische geneigte Fläche mit nonuniform/mirror/weighted transforms; unabhängige geometrische Normal-/Tangent-Oracles und CPU/GPU-Vergleich.

**Revision:** Engine `b1d6397`, Game `2abcee7` (jeweilige Quelle).

- [engine/src/assets/GltfAnimationBridge.cpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/assets/GltfAnimationBridge.cpp)
- [shaders/vulkan/skin_mesh.comp](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/shaders/vulkan/skin_mesh.comp)
- [engine/src/render/GpuSkinningData.hpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/render/GpuSkinningData.hpp)

- [ ] Repro und Ausgangstrace dokumentieren
- [ ] Minimalen Fix und unabhängigen Oracle prüfen
- [ ] Regression am gepinnten Consumer ausführen

↳ [ENG · P0 · ANM-01 · ANM-P01b · Skinning Transformräume und Normal-/Tangent-Vertrag absichern](../../engine/tasks/ANM.md#eng-6e9c8ae3)
ANM-F05 · Analytische geneigte Fläche mit nonuniform/mirror/weighted transforms; unabhängige geometrische Normal-/Tangent-Oracles und CPU/GPU-Vergleich.

↳ [ENG · P0 · AST-01 · AST-P01 · Node-Normalen und Transformketten korrigieren](../../engine/tasks/AST.md#eng-b5676c68)
ANM-F05 · Analytische geneigte Fläche mit nonuniform/mirror/weighted transforms; unabhängige geometrische Normal-/Tangent-Oracles und CPU/GPU-Vergleich.

---

### ANM-F06 — SamplePending bei vorzeitigem Return

**P0** · **Nachweis offen**

**Ist / belegt:** samplePose setzt samplePending_; skinPose löscht es. Remote sample→eye/mount/left/right-grip Prüfung kann vorher zurückkehren.

**Auswirkung / Prüfrisiko:** Folgesample könnte dauerhaft abgelehnt werden; inkonsistente Body/Arms/Item Publication. Codebeleg, kein neuer Laufzeit-Repro.

**Reproduktion und Soll:** Fehlenden erforderlichen Socket oder Contact nach gültigem Sample injizieren, dann gültige Pose anfordern. Candidate abort, last valid revision und next sample prüfen.

**Revision:** Engine `b1d6397`, Game `2abcee7` (jeweilige Quelle).

- [game/src/player/PlayerSkeletalAnimator.cpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/player/PlayerSkeletalAnimator.cpp)
- [game/include/nemisis/player/PlayerSkeletalAnimator.hpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/include/nemisis/player/PlayerSkeletalAnimator.hpp)
- [game/src/net/GameAppMatch.cpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/net/GameAppMatch.cpp)

- [ ] Repro und Ausgangstrace dokumentieren
- [ ] Minimalen Fix und unabhängigen Oracle prüfen
- [ ] Regression am gepinnten Consumer ausführen

↳ [NEM · P0 · ANM-01 · ANM-P01e · SamplePending-Lifecycle und Remote Failure Recovery korrigieren](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/ANM.md#nem-6711b053)
ANM-F06 · Fehlenden erforderlichen Socket oder Contact nach gültigem Sample injizieren, dann gültige Pose anfordern. Candidate abort, last valid revision und next sample prüfen.

↳ [ENG · P0 · ANM-01 · ANM-P01d · Native Pose-Auswertung transaktional und revisionssicher machen](../../engine/tasks/ANM.md#eng-dcb03efd)
ANM-F06 · Fehlenden erforderlichen Socket oder Contact nach gültigem Sample injizieren, dann gültige Pose anfordern. Candidate abort, last valid revision und next sample prüfen.

---

### ANM-F09 — Cubic Spline nur linear approximiert

**P1** · **Nachweis offen**

**Ist / belegt:** Importer hat Tangenten, Bridge warnt und mappt auf Linear.

**Auswirkung / Prüfrisiko:** Verlorene Bewegungsbahn und Kontakte trotz gleicher Keys.

**Reproduktion und Soll:** Analytische Hermite-Translation/Scale/Quaternion und reale Cubic Assets gegen fehlerbegrenzten Cook auswerten.

**Revision:** Engine `b1d6397`, Game `2abcee7` (jeweilige Quelle).

- [engine/src/assets/GltfAnimationBridge.cpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/assets/GltfAnimationBridge.cpp)
- [engine/src/animation/AnimationClip.cpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/animation/AnimationClip.cpp)
- [engine/include/novacore/assets/GltfDocument.hpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/include/novacore/assets/GltfDocument.hpp)

- [ ] Repro und Ausgangstrace dokumentieren
- [ ] Minimalen Fix und unabhängigen Oracle prüfen
- [ ] Regression am gepinnten Consumer ausführen

↳ [ENG · P0 · ANM-01 · ANM-P01c · Cubic-Spline-Treue und segmentbezogene Clip Validation herstellen](../../engine/tasks/ANM.md#eng-34915099)
ANM-F09 · Analytische Hermite-Translation/Scale/Quaternion und reale Cubic Assets gegen fehlerbegrenzten Cook auswerten.

↳ [ENG · P0 · AST-01 · glTF Capability-Matrix und unterstützte Datenpfade definieren](../../engine/tasks/AST.md#eng-3d81b39d)
ANM-F09 · Analytische Hermite-Translation/Scale/Quaternion und reale Cubic Assets gegen fehlerbegrenzten Cook auswerten.

---

### ANM-F11 — Studio GripProfile und Game Mount-Pfade getrennt

**P1** · **Nachweis offen**

**Ist / belegt:** GripProfile v1 Save/Load und Studio Draw; kein gemeinsamer loadGripProfile-Consumer im untersuchten Nemisis-Pfad nachgewiesen.

**Auswirkung / Prüfrisiko:** Studio-Korrektur kann ohne passenden Game-Consumer wirkungslos bleiben.

**Reproduktion und Soll:** Profile speichern/reopen, Game-Consumer derselben Revision und finale Contact Frames prüfen; v1 Migration und required markers.

**Revision:** Engine `b1d6397`, Game `2abcee7` (jeweilige Quelle).

- [engine/src/animation/GripProfile.cpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/animation/GripProfile.cpp)
- [tools/world_editor/workspaces/character/CharacterGrip.cpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/workspaces/character/CharacterGrip.cpp)
- [tools/world_editor/workspaces/character/CharacterGripInspector.cpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/workspaces/character/CharacterGripInspector.cpp)
- [game/src/dev/DevRangeRenderScene.cpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/dev/DevRangeRenderScene.cpp)

- [ ] Repro und Ausgangstrace dokumentieren
- [ ] Minimalen Fix und unabhängigen Oracle prüfen
- [ ] Regression am gepinnten Consumer ausführen

↳ [ENG · P1 · ANM-07 · ANM-P07a · GripProfile zu versioniertem Attachment-/Constraint-Asset erweitern](../../engine/tasks/ANM.md#eng-7f64a097)
ANM-F11 · Profile speichern/reopen, Game-Consumer derselben Revision und finale Contact Frames prüfen; v1 Migration und required markers.

↳ [NEM · P1 · ANM-07 · ANM-P07b · Nemisis Equipment-Presentation auf gemeinsame Grip-/Socket-Verträge umstellen](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/ANM.md#nem-001124b9)
ANM-F11 · Profile speichern/reopen, Game-Consumer derselben Revision und finale Contact Frames prüfen; v1 Migration und required markers.

---

### ANM-F12 — Project-IK iterative Pose-Kopien

**P1** · **Nachweis offen**

**Ist / belegt:** Maximal vier Passes je Arm, lokale/globale best-pose Kopien, mehrere evaluateHandPose; 1 mm und 0,5° aktuelle Toleranzen.

**Auswirkung / Prüfrisiko:** CPU-Peaks bei vielen Actors; nicht als gemessener Engpass ausgeben.

**Reproduktion und Soll:** Residual/iteration/copy/eval/alloc counts für erreichbare, near-singular, unreachable Ziele messen; Scratch und dirty subtrees gegen Referenz.

**Revision:** Engine `b1d6397`, Game `2abcee7` (jeweilige Quelle).

- [game/src/player/ProjectHandConstraints.cpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/player/ProjectHandConstraints.cpp)
- [engine/src/animation/Skeleton.cpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/animation/Skeleton.cpp)
- [game/src/player/PlayerSkeletalAnimator.cpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/player/PlayerSkeletalAnimator.cpp)

- [ ] Repro und Ausgangstrace dokumentieren
- [ ] Minimalen Fix und unabhängigen Oracle prüfen
- [ ] Regression am gepinnten Consumer ausführen

↳ [ENG · P1 · ANM-08 · ANM-P08b · Pose Scratch, vorbereitete Indices und Dirty Subtree Evaluation benchmarken](../../engine/tasks/ANM.md#eng-2dd29127)
ANM-F12 · Residual/iteration/copy/eval/alloc counts für erreichbare, near-singular, unreachable Ziele messen; Scratch und dirty subtrees gegen Referenz.

↳ [ENG · P0 · ANM-06 · ANM-P06a · Generischen Limb-/Aim-Constraint-Vertrag auf bestehender IK aufbauen](../../engine/tasks/ANM.md#eng-78637942)
ANM-F12 · Residual/iteration/copy/eval/alloc counts für erreichbare, near-singular, unreachable Ziele messen; Scratch und dirty subtrees gegen Referenz.

---

### ANM-F13 — GPU Budget/Fallback kann dauerhaft teuer sein

**P1** · **Nachweis offen**

**Ist / belegt:** Budget min(192MiB, heap/32); gpuSkinningRejected bei fehlgeschlagenem Upload gesetzt; CPU fallback aus finaler Pose möglich.

**Auswirkung / Prüfrisiko:** Temporärer Druck könnte teure dauerhaft abgelehnte GPU-Instanzen erzeugen.

**Reproduktion und Soll:** Budgetdruck, invalid palette und unsupported device separat injizieren, CPU fallback spike, retry/LOD/revision und recovery messen.

**Revision:** Engine `b1d6397`, Game `2abcee7` (jeweilige Quelle).

- [engine/src/render/vulkan/pipelines/SkinningPipeline.cpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/render/vulkan/pipelines/SkinningPipeline.cpp)
- [engine/src/render/vulkan/resources/mesh/GpuMeshSkinningResources.cpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/render/vulkan/resources/mesh/GpuMeshSkinningResources.cpp)
- [engine/src/render/vulkan/passes/compute/SkinningPass.cpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/render/vulkan/passes/compute/SkinningPass.cpp)
- [game/src/GameApp.cpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/GameApp.cpp)

- [ ] Repro und Ausgangstrace dokumentieren
- [ ] Minimalen Fix und unabhängigen Oracle prüfen
- [ ] Regression am gepinnten Consumer ausführen

↳ [ENG · P1 · ANM-08 · ANM-P08a · Skinned PoseRevision, Palette Mapping und GPU-Fallback-Consumer härten](../../engine/tasks/ANM.md#eng-40870f5e)
ANM-F13 · Budgetdruck, invalid palette und unsupported device separat injizieren, CPU fallback spike, retry/LOD/revision und recovery messen.

↳ [NEM · P1 · ANM-08 · ANM-P08e · Local/Remote Animation Budgets und GPU-/CPU-Fallbacks im Game messen](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/ANM.md#nem-5fe179fa)
ANM-F13 · Budgetdruck, invalid palette und unsupported device separat injizieren, CPU fallback spike, retry/LOD/revision und recovery messen.

---

### ANM-F16 — Studio CPU-Preview und temporäre Edits

**P1** · **Nachweis offen**

**Ist / belegt:** Preview nutzt skinGltfMesh und WorkingPose, Timeline zeigt Keys und Seek, keine volle persistente Rig-/Graph-Authoring-Pipeline.

**Auswirkung / Prüfrisiko:** Abweichung Game/Studio, verlorene temporäre Edits, teurer Preview bei großen Meshes.

**Reproduktion und Soll:** Save/reopen/cancel/reimport und Game Vergleich mit derselben Revision; Preview backend/parity und HiDPI/native tests.

**Revision:** Engine `b1d6397`, Game `2abcee7` (jeweilige Quelle).

- [tools/world_editor/workspaces/character/CharacterPreview.cpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/workspaces/character/CharacterPreview.cpp)
- [tools/world_editor/workspaces/character/CharacterTimeline.cpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/workspaces/character/CharacterTimeline.cpp)
- [tools/world_editor/workspaces/character/CharacterWorkspace.cpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/workspaces/character/CharacterWorkspace.cpp)

- [ ] Repro und Ausgangstrace dokumentieren
- [ ] Minimalen Fix und unabhängigen Oracle prüfen
- [ ] Regression am gepinnten Consumer ausführen

↳ [STU · P1 · ANM-10 · ANM-P10a · Character Rig Designer mit semantischen Joints und Constraints erweitern](../tasks/ANM.md#stu-b0b70845)
ANM-F16 · Save/reopen/cancel/reimport und Game Vergleich mit derselben Revision; Preview backend/parity und HiDPI/native tests.

↳ [STU · P1 · ANM-10 · ANM-P10b · Persistente Pose Library, Clip Timeline und Sync-/Event-Marker authoren](../tasks/ANM.md#stu-068e3554)
ANM-F16 · Save/reopen/cancel/reimport und Game Vergleich mit derselben Revision; Preview backend/parity und HiDPI/native tests.

---

### ANM-F17 — Allgemeine Rig-/Retarget-/Graph Assets fehlen

**P1** · **Nachweis offen**

**Ist / belegt:** Native Skeleton, Clip, Mask und Grip existieren; kein vollständiger semantischer Retarget/Graph Vertrag im untersuchten API.

**Auswirkung / Prüfrisiko:** Neue Characters/Clips benötigen Sonderlösungen; Namensmatching allein ungenügend.

**Reproduktion und Soll:** Source/target mit unterschiedlichen rest axes/proportions, typed graph invalid cycles, mapping and cook errors; zwei reale Rigs.

**Revision:** Engine `b1d6397`, Game `2abcee7` (jeweilige Quelle).

- [engine/include/novacore/animation/Skeleton.hpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/include/novacore/animation/Skeleton.hpp)
- [engine/src/animation/AnimationRuntime.cpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/animation/AnimationRuntime.cpp)
- [game/src/player/PlayerSkeletalAnimator.cpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/player/PlayerSkeletalAnimator.cpp)
- [tools/world_editor/workspaces/character/CharacterWorkspace.cpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/workspaces/character/CharacterWorkspace.cpp)

- [ ] Repro und Ausgangstrace dokumentieren
- [ ] Minimalen Fix und unabhängigen Oracle prüfen
- [ ] Regression am gepinnten Consumer ausführen

↳ [ENG · P0 · ANM-02 · ANM-P03a · Versioniertes Skeleton-/RigDefinition-Schema und semantische IDs definieren](../../engine/tasks/ANM.md#eng-baeefb6c)
ANM-F17 · Source/target mit unterschiedlichen rest axes/proportions, typed graph invalid cycles, mapping and cook errors; zwei reale Rigs.

↳ [ENG · P1 · ANM-04 · ANM-P05a · Typisierten Animation Graph mit State Machine und Pose Cache entwickeln](../../engine/tasks/ANM.md#eng-7a8e7934)
ANM-F17 · Source/target mit unterschiedlichen rest axes/proportions, typed graph invalid cycles, mapping and cook errors; zwei reale Rigs.

---

### ANM-F19 — Zusatzprüfung: Scale-Segment und kumuliertes Bytebudget

**P1** · **Nachweis offen**

**Ist / belegt:** Key validation verlangt nichtnull Scale; Vorzeichenwechsel zwischen gültigen Keys kann interpolierte Null erzeugen. Keys/Channel max 1M, Tracks max 4096.

**Auswirkung / Prüfrisiko:** Singuläre Pose und große kumulierte Asset-Größe. Kein beobachteter Crash.

**Reproduktion und Soll:** +1→−1 und große legitime/unzulässige Key-Sets; bounded cook und segment validation, transaktionaler Fehler.

**Revision:** Engine `b1d6397`, Game `2abcee7` (jeweilige Quelle).

- [engine/src/animation/AnimationClip.cpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/animation/AnimationClip.cpp)
- [engine/src/animation/Skeleton.cpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/animation/Skeleton.cpp)
- [engine/src/assets/GltfAnimationBridge.cpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/assets/GltfAnimationBridge.cpp)

- [ ] Repro und Ausgangstrace dokumentieren
- [ ] Minimalen Fix und unabhängigen Oracle prüfen
- [ ] Regression am gepinnten Consumer ausführen

↳ [ENG · P0 · ANM-01 · ANM-P01c · Cubic-Spline-Treue und segmentbezogene Clip Validation herstellen](../../engine/tasks/ANM.md#eng-34915099)
ANM-F19 · +1→−1 und große legitime/unzulässige Key-Sets; bounded cook und segment validation, transaktionaler Fehler.

↳ [ENG · P0 · ANM-01 · ANM-P01b · Skinning Transformräume und Normal-/Tangent-Vertrag absichern](../../engine/tasks/ANM.md#eng-6e9c8ae3)
ANM-F19 · +1→−1 und große legitime/unzulässige Key-Sets; bounded cook und segment validation, transaktionaler Fehler.

---

### ANM-F20 — Zusatzprüfung: komponentenweises Matrix-Mount-Blending

**P1** · **Nachweis offen**

**Ist / belegt:** blendWeaponMount lerpt 3×4 Matrixkomponenten und orthonormalisiert via rigidChestAttachment.

**Auswirkung / Prüfrisiko:** Bei großen relativen Rotationen nahezu degenerierte Basis möglich; kein reproduzierter Spielbug.

**Reproduktion und Soll:** Nahe 180°-Rotation und interpolation endpoints gegen quaternion/translation reference prüfen.

**Revision:** Engine `b1d6397`, Game `2abcee7` (jeweilige Quelle).

- [game/src/dev/DevRangeRenderScene.cpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/dev/DevRangeRenderScene.cpp)
- [engine/src/animation/GripProfile.cpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/animation/GripProfile.cpp)

- [ ] Repro und Ausgangstrace dokumentieren
- [ ] Minimalen Fix und unabhängigen Oracle prüfen
- [ ] Regression am gepinnten Consumer ausführen

↳ [ENG · P1 · ANM-07 · ANM-P07a · GripProfile zu versioniertem Attachment-/Constraint-Asset erweitern](../../engine/tasks/ANM.md#eng-7f64a097)
ANM-F20 · Nahe 180°-Rotation und interpolation endpoints gegen quaternion/translation reference prüfen.

↳ [NEM · P1 · ANM-07 · ANM-P07b · Nemisis Equipment-Presentation auf gemeinsame Grip-/Socket-Verträge umstellen](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/ANM.md#nem-001124b9)
ANM-F20 · Nahe 180°-Rotation und interpolation endpoints gegen quaternion/translation reference prüfen.

---

### ANM-F21 — Zusatzprüfung: native State-Änderung vor erfolgreichem Pose-Build

**P1** · **Nachweis offen**

**Ist / belegt:** update mutiert Zeit/Layers vor rebuildPose, setLayer bindet vor rebuild, clearLayer ignoriert Fehler.

**Auswirkung / Prüfrisiko:** Bei invalid candidate könnte state/output mismatch auftreten.

**Reproduktion und Soll:** Fehler bei rebuild nach valid bind injizieren; candidate state und last valid output konsistent halten.

**Revision:** Engine `b1d6397`, Game `2abcee7` (jeweilige Quelle).

- [engine/src/animation/AnimationRuntime.cpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/animation/AnimationRuntime.cpp)
- [engine/src/animation/Skeleton.cpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/animation/Skeleton.cpp)

- [ ] Repro und Ausgangstrace dokumentieren
- [ ] Minimalen Fix und unabhängigen Oracle prüfen
- [ ] Regression am gepinnten Consumer ausführen

↳ [ENG · P0 · ANM-01 · ANM-P01d · Native Pose-Auswertung transaktional und revisionssicher machen](../../engine/tasks/ANM.md#eng-dcb03efd)
ANM-F21 · Fehler bei rebuild nach valid bind injizieren; candidate state und last valid output konsistent halten.

---

### ANM-F22 — Zusatzprüfung: Rig-/Skin-Index- und Output-Reuse

**P1** · **Nachweis offen**

**Ist / belegt:** Game submitActorMesh nimmt für Project und FPS Subsets skin 0 an. CPU Skin output reuse prüft primär Größen; palette umfasst Pose Nodes.

**Auswirkung / Prüfrisiko:** Generische mehrere Skins oder inkompatible Revisionen benötigen expliziten Skin/Source-Vertrag.

**Reproduktion und Soll:** Mehrere Meshes/Skins, gleiche Größen mit unterschiedlichen weights/source revision, missing normals/zero weights, palette remapping prüfen.

**Revision:** Engine `b1d6397`, Game `2abcee7` (jeweilige Quelle).

- [engine/src/assets/GltfAnimationBridge.cpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/assets/GltfAnimationBridge.cpp)
- [game/src/player/PlayerSkeletalAnimator.cpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/player/PlayerSkeletalAnimator.cpp)
- [game/src/GameApp.cpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/GameApp.cpp)

- [ ] Repro und Ausgangstrace dokumentieren
- [ ] Minimalen Fix und unabhängigen Oracle prüfen
- [ ] Regression am gepinnten Consumer ausführen

↳ [ENG · P0 · ANM-01 · ANM-P01b · Skinning Transformräume und Normal-/Tangent-Vertrag absichern](../../engine/tasks/ANM.md#eng-6e9c8ae3)
ANM-F22 · Mehrere Meshes/Skins, gleiche Größen mit unterschiedlichen weights/source revision, missing normals/zero weights, palette remapping prüfen.

↳ [ENG · P1 · ANM-02 · ANM-P03b · Pose Hierarchy von Deformation Palette und Skin Mapping trennen](../../engine/tasks/ANM.md#eng-80253252)
ANM-F22 · Mehrere Meshes/Skins, gleiche Größen mit unterschiedlichen weights/source revision, missing normals/zero weights, palette remapping prüfen.

**ANM Keywords:** `animation` · `rigging` · `ANM` · `ozz` · `skinning` · `pose` · `constraints` · `studio` · `QA`

---

---

<a name="kapitel-12"></a>

## 🎮 Bereich 08 · Advanced Gameplay Framework

**Stand: Analyse 06.12.2026, Planung offen.** Audit 06.12.2026 · Novacore `b1d639714f68d0d472e1cf8e9c56786522a390ef` · Nemisis `2abcee7e51987c221c7bb60c9b6f2874d54ce116` · Game-Consumer-Pin `4957f2de14a10a8a49c74bc18d77e3904e5375bf` (aus bisherigen Pin-Prüfungen; Engine main ≠ Consumer).

- **Neue Tasks in Novacore Studio** · 5
- **GPL gesamt** · 47 Tasks · 20 Befunde · 30 Regressionen
- **Neue GPL-Tasks erledigt** · 0/47 · Status-Momentaufnahme

- **GPL · neue Tasks Novacore Studio (0/5)** · 0 %

**Keine neuen Builds, Gameplay-Replays, Performance-/WAN-/Owner-Abnahmen.** Bestehende Nachweise und Status bleiben erhalten.

<a name="kapitel-13"></a>

## 🐛 GPL · Triage und Source Findings

Befunde sind Code-Eigenschaften bzw. abgeleitete Prüfrisiken; keine neu reproduzierten Laufzeitfehler. P0 vor produktionsreifer Competitive-Version; P1/P2 nach Abhängigkeiten. Holster Pause und Training-Regeln nicht automatisch als Fehler behandeln.

- **Repro** · Pin, Fixture, State Trace und Policy dokumentieren
- **Triage** · Code-Eigenschaft, Laufzeitfehler und bewusste Designentscheidung unterscheiden
- **Fix** · Kleinster Slice, keine unbeabsichtigte Änderung an Gameplay Feel
- **Abnahme** · Regression + Consumer; Status erst mit Nachweis ändern

### ⚠️ GPL-F03 · Numerische Config-Domäne

**P0** **Prüfung offen**

**Gemeinsamer Prüfpunkt:** WeaponSystem.cpp intOrU16 castet direkt; unbekannte Class fällt auf AssaultRifle zurück; Zahlwerte werden ohne vollständige Domänenprüfung übernommen.

**Consumer:** Typ, Range, Finite, Semantik und Referenzen vor Conversion validieren; strukturierte Fehler statt implizitem Fallback.

↳ [NEM · P0 · GPL-01 · GPL-P02a · Gameplay-Definitionen vor Registry-Mutation vollständig validieren](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/GPL.md#nem-b942ecc2)
GPL-T02/T04/T05; keine ungültige Definition veröffentlicht; bisherige gültige Assets weiterhin ladbar.

### ⚠️ GPL-F04 · Reload ist nicht vollständig transaktional

**P0** **Prüfung offen**

**Gemeinsamer Prüfpunkt:** WeaponSystem::loadFromConfig clear() vor Registrierung, Ende bei fehlender ID, insert_or_assign bei Duplikaten; ConfigRegistry::reload setzt loaded=false bei Parse-/Read-Fehler, Game-Domain-Validation separat.

**Consumer:** AST Revision Swap nutzen: vollständiger Candidate, atomarer Commit oder letzte gültige Revision.

↳ [NEM · P0 · GPL-01 · GPL-P02a · Gameplay-Definitionen vor Registry-Mutation vollständig validieren](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/GPL.md#nem-b942ecc2)
GPL-T02/T04/T05; keine ungültige Definition veröffentlicht; bisherige gültige Assets weiterhin ladbar.

### ⚠️ GPL-F05 · Attachment-Kompatibilität

**P0** **Prüfung offen**

**Gemeinsamer Prüfpunkt:** WeaponAttachments.cpp L316–350: Builder prüft Existenz, nicht Index/Slot oder Duplikat; UserSettingsPersistence.cpp L89–105 prüft Existenz; kein allgemeiner Host-Tag-Vertrag.

**Consumer:** Gemeinsame Compatibility Validation vor Publication, UI und persistierten Loadouts.

↳ [NEM · P0 · GPL-01 · GPL-P02c · Attachment-Slots und Host-Kompatibilität lückenlos prüfen](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/GPL.md#nem-c4cc6e7c)
GPL-T06/T07; valide bestehende Kombinationen bleiben erhalten, keine ungültige Modifier-Anwendung.

### ⚠️ GPL-F12 · Training Pickup ist Auswahlstation

**P1** **Prüfung offen**

**Gemeinsamer Prüfpunkt:** GameApp L83–123 und L2347–2407: statische Positionen, XZ-Distanz, kein genereller Entity-/Transfer-Lifecycle, keine Height-/Occlusion-Prüfung in Auswahlfunktion.

**Consumer:** Station explizit behalten, allgemeines Interaction Framework konsumiert PHY Queries und atomare Inventory-Operationen.

↳ [ENG · P1 · GPL-07 · GPL-P07e · Generische Interaction Definitions, Candidate- und Commit-Vertrag entwickeln](../../engine/tasks/GPL.md#eng-5f36529c)
GPL-T21/T22; kein eigener Collision Layer, keine Teilmutation.

### ⚠️ GPL-F14 · Mobility Modifier ohne nachgewiesenen Consumer

**P1** **Prüfung offen**

**Gemeinsamer Prüfpunkt:** AttachmentBuildSummary berechnet mobilityModifier und begrenzt ihn; Suche fand Definition, Builder und Test, keinen produktiven Movement-Consumer.

**Consumer:** Owner entscheidet Wirksamkeit; MOV Modifier-Vertrag oder nicht unterstütztes Feld kennzeichnen.

↳ [NEM · P1 · GPL-06 · GPL-P07c · Mobility Modifier über vereinbarten MOV-Attributvertrag entscheiden](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/GPL.md#nem-eef8667a)
GPL-T01/T08/T20; keine heimliche Änderung des Movement Feel.

### ⚠️ GPL-F15 · Mode-Config ohne Runtime-Support

**P1** **Prüfung offen**

**Gemeinsamer Prüfpunkt:** tdm_control.json enthält TDM und Control; GameApp watchJson modes, applyLoadedConfigs ruft modes nicht auf; MatchMode nur Duel/TDM.

**Consumer:** Duel/TDM über validierte Regeln; Control als späteren Kandidaten markieren, nicht vorzeitig freigeben.

↳ [ENG · P1 · GPL-08 · GPL-P08c · Game Mode Interface und explizite Team Identity schneiden](../../engine/tasks/GPL.md#eng-3b417de8)
GPL-T23/T24/T30; kein zweiter Match Host oder Lifecycle.

### ⚠️ GPL-F19 · UI-/Training-/Match-Datenquelle

**P1** **Prüfung offen**

**Gemeinsamer Prüfpunkt:** syncRuntimeLoadout baut Effective Summary erneut auf; drawFacilityMatch L482–513 liest lokale weapons_ Registry neben predicted/confirmed State.

**Consumer:** Effective Definition Cache, versionierte View Models, configured/effective/simulated trennen.

↳ [ENG · P1 · GPL-06 · GPL-P07b · Attachment Compatibility und revisionsbasierte Effective Definition kompilieren](../../engine/tasks/GPL.md#eng-194c07da)
GPL-T06/T07/T08; unveränderte Definition wird nicht erneut kompiliert.

### ⚠️ GPL-F20 · Allgemeine GPL-Authoring-Verträge fehlen

**P2** **Prüfung offen**

**Gemeinsamer Prüfpunkt:** Engine CMake bindet kein separates gameplay-Modul ein; WorldDocument bietet einfache Varianten; Game AuthoredWorld akzeptiert nur spawn marker. Gameplay Effects, Objectives, Tags/Graph nicht nachgewiesen.

**Consumer:** Kleiner typisierter GPL Runtime-Slice, Studio Preview über denselben Consumer; Objectives/Graph erst später.

↳ [ENG · P0 · GPL-02 · GPL-P02d · Typisierte Gameplay Definition Schemas und AST-Handles definieren](../../engine/tasks/GPL.md#eng-edcdf338)
GPL-T02/T03/T04/T26; immutable, rendererfreie Gameplay Definition Sets.

**GPL Keywords:** `gameplay` · `GPL` · `character` · `abilities` · `attributes` · `effects` · `inventory` · `interaction` · `authority` · `studio` · `QA`

---

<a name="kapitel-14"></a>

## 🐛 CORE-F01–F24 · Quellcodebefunde und Prüfrisiken

**Offene Prüfrisiken — keine neu reproduzierten Laufzeitfehler.**

Audit 06.12.2026 · Engine Main `b1d639714f68d0d472e1cf8e9c56786522a390ef` · Game Main `2abcee7e51987c221c7bb60c9b6f2874d54ce116` · beide Nemisis-Pins `4957f2de14a10a8a49c74bc18d77e3904e5375bf`. Codebasis der unmittelbar vorausgegangenen Fachanalyse; keine neue Implementierung oder Testausführung. Vor Arbeit erneut Revisionen/Consumer prüfen.

> **Triage und Evidenz**
>
> Code-Eigenschaft ist belegbar; Auswirkung, Häufigkeit und echte Performance müssen mit dem jeweiligen Repro nachgewiesen werden. Kein Bug gilt als behoben. P0/P1 aus dem Audit; zusätzliche Verbraucher-Tests sind nicht neue Defektbehauptungen.

- **Befunde im gemeinsamen Register** · 24
- **Für diese Note relevant** · 17
- **P0 in dieser Note** · 8
- **Neu ausgeführte Regressionen** · keine

---

### CORE-F01 · EntityId ohne World Identity

**P0 · Prüfbedarf**

**Ist:** Entity.hpp: uint32 index und generation, packed() = generation<<32 | index. World.cpp isAlive prüft nur Index, alive, generation.

**Auswirkung / Grenze:** Ein Handle einer anderen World kann bei identischer lokaler Identität akzeptiert werden. Bei zwei neuen Worlds ist dies direkt aus dem Code ableitbar. Kein belegter aktueller Multi-World-Laufzeitfehler.

**Reproduktion:** World A und B erstellen je ihre erste Entity (0/1). A-Handle bei B an isAlive/get/add/destroy übergeben; Ziel nach künftigem EntityRef-Contract: Ablehnung.

**Lösung / Soll:** Kompakte Local ID intern, WorldId/Epoch+EntityId als externe EntityRef; alle Cross-World-Grenzen prüfen. RigidBodyHandle ist vorhandene Referenz.

**Regression:** CORE-T02/T33.

**Quellen:**
- [`engine/include/novacore/ecs/Entity.hpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/include/novacore/ecs/Entity.hpp)
- [`engine/src/ecs/World.cpp#L8-L56`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/ecs/World.cpp#L8-L56)
- [`engine/include/novacore/physics/RigidBodyWorld.hpp#L18-L25`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/include/novacore/physics/RigidBodyWorld.hpp#L18-L25)

↳ [ENG · P0 · CORE-01 · CORE-P02a · World-übergreifende Entity-Referenzen und World Epoch absichern](../../engine/tasks/CORE.md#eng-a709d97f)
CORE-F01 · Kompakte Local ID intern, WorldId/Epoch+EntityId als externe EntityRef; alle Cross-World-Grenzen prüfen. RigidBodyHandle ist vorhandene Referenz. Abnahme: CORE-T02/T33.

---

### CORE-F02 · Generation Wrap und Slot Capacity

**P1 · Prüfbedarf**

**Ist:** World.cpp erhöht generation ohne Wrap-Policy; create castet slots_.size() zu uint32.

**Auswirkung / Grenze:** Bei extremem Churn kann ein alter Handle wieder gültig werden; Index-Sentinel darf nicht als lebendiger Slot entstehen. Produktionsrisiko, nicht beobachteter Normalbetriebsausfall.

**Reproduktion:** Test-Generation künstlich klein injizieren; Wrap, reuse und max index simulieren; stale handle und aliveCount prüfen.

**Lösung / Soll:** Generation 0 reservieren, Kapazitätsprüfung, Slot Retirement/World Epoch statt unkontrolliertem Wrap.

**Regression:** CORE-T01/T03/T07.

**Quellen:**
- [`engine/include/novacore/ecs/Entity.hpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/include/novacore/ecs/Entity.hpp)
- [`engine/src/ecs/World.cpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/ecs/World.cpp)

↳ [ENG · P0 · CORE-01 · CORE-P02b · Entity Generation Wrap, Slot-Kapazität und Retirement definieren](../../engine/tasks/CORE.md#eng-acc3677a)
CORE-F02 · Generation 0 reservieren, Kapazitätsprüfung, Slot Retirement/World Epoch statt unkontrolliertem Wrap. Abnahme: CORE-T01/T03/T07.

---

### CORE-F03 · Lesender Zugriff legt Store an

**P0 · Prüfbedarf**

**Ist:** World.hpp: mutable getComponent und removeComponent nutzen store<T>(), das fehlende Stores erstellt. const getComponent nutzt storeIfExists.

**Auswirkung / Grenze:** Read-only Phase kann Registry allokieren/mutieren; fehlender Store ist nicht dasselbe wie registrierter leerer Store.

**Reproduktion:** In leerer World unbekannten Component-Typ per mutable get/remove abfragen; Store-/Allocation Count vor/nach vergleichen; const Vergleich.

**Lösung / Soll:** findStore und ensureStore trennen, Alive/World-Validation und explizite Registrierung vor parallelen Phasen.

**Regression:** CORE-T04/T05.

**Quellen:**
- [`engine/include/novacore/ecs/World.hpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/include/novacore/ecs/World.hpp)

↳ [ENG · P0 · CORE-01 · CORE-P02c · Nicht mutierende Component Reads und Store-Registrierung trennen](../../engine/tasks/CORE.md#eng-9b6966c2)
CORE-F03 · findStore und ensureStore trennen, Alive/World-Validation und explizite Registrierung vor parallelen Phasen. Abnahme: CORE-T04/T05.

---

### CORE-F06 · Teilweise Entity-Erstellung möglich

**P0 · Prüfbedarf**

**Ist:** PlayerSpawn erzeugt eine Entity, fügt nacheinander zehn Components hinzu; kein eigener Rollback. addComponent kann Store/Value allokieren.

**Auswirkung / Grenze:** Failure während Konstruktion kann Teil-Entity zurücklassen; nachgelagerte Consumer erwarten vollständige State-Sets.

**Reproduktion:** Fault Injection an jedem addComponent-Schritt; aliveCount, Component-Dtors und published entity refs prüfen.

**Lösung / Soll:** EntityBuilder/Transaction mit unveröffentlichtem Kandidat, required components, full rollback. Gameplay/Physics registration über gemeinsame Commit-Ports.

**Regression:** CORE-T06/T07/T10.

**Quellen:**
- [`game/src/player/PlayerSpawn.cpp`](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/player/PlayerSpawn.cpp)
- [`engine/include/novacore/ecs/World.hpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/include/novacore/ecs/World.hpp)

↳ [ENG · P0 · CORE-01 · CORE-P02d · Transaktionalen Entity Builder und Component-Lifetime-Contract entwickeln](../../engine/tasks/CORE.md#eng-d22f47f0)
CORE-F06 · EntityBuilder/Transaction mit unveröffentlichtem Kandidat, required components, full rollback. Gameplay/Physics registration über gemeinsame Commit-Ports. Abnahme: CORE-T06/T07/T10.

---

### CORE-F07 · Keine allgemeine Query-/Structural-Change-API

**P1 · Prüfbedarf**

**Ist:** World public API nur Create/Destroy/Alive und Einzelkomponenten. Keine Views, system registration oder deferred commands im untersuchten ECS.

**Auswirkung / Grenze:** Große Worlds müssten eigene Listen/Iteration pflegen; bei dichtem Storage können direkte Mutationen Iteratoren invalidieren.

**Reproduktion:** Synthetische mixed component fixture; include/exclude, missing pool, add/remove während iteration und concurrent command buffers testen.

**Lösung / Soll:** Typisierte Read/Write Queries, Change Tracking, deferred entity tokens und Structural Commit.

**Regression:** CORE-T08/T09/T10/T11.

**Quellen:**
- [`engine/include/novacore/ecs/World.hpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/include/novacore/ecs/World.hpp)

↳ [ENG · P1 · CORE-03 · CORE-P05c · Typisierte ECS Queries, Read-/Write-Views und Filter implementieren](../../engine/tasks/CORE.md#eng-c5d59d76)
CORE-F07 · Typisierte Read/Write Queries, Change Tracking, deferred entity tokens und Structural Commit. Abnahme: CORE-T08/T09/T10/T11.

---

### CORE-F08 · Kein sicherer paralleler ECS-Zugriffsvertrag

**P0 · Prüfbedarf**

**Ist:** Raw component pointer und lazy Store creation; kein Lock/Read-/Write-Scope/structural barrier in World API.

**Auswirkung / Grenze:** Unkoordinierte parallele Aufrufe können Datenrennen, invalidation oder nichtdeterministische Mutationen verursachen. Nicht als vorhandenes Race im seriellen Game behaupten.

**Reproduktion:** Künftigen Read/Write-Graph mit absichtlich kollidierenden accesses validieren; CPU TSan, parallel disjoint batches und forbidden structural mutation.

**Lösung / Soll:** System access descriptors, immutable read snapshots, single writer oder nachgewiesen disjunkte Writes, bounded structural commands und deterministischer Commit.

**Regression:** CORE-T11/T18/T34.

**Quellen:**
- [`engine/include/novacore/ecs/World.hpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/include/novacore/ecs/World.hpp)
- [`game/src/net/MatchSimulation.cpp`](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/net/MatchSimulation.cpp)

↳ [ENG · P1 · CORE-06 · CORE-P06d · System Registry und typisierte Component-/Resource-Access-Descriptors entwickeln](../../engine/tasks/CORE.md#eng-fe0f3a8f)
CORE-F08 · System access descriptors, immutable read snapshots, single writer oder nachgewiesen disjunkte Writes, bounded structural commands und deterministischer Commit. Abnahme: CORE-T11/T18/T34.

---

### CORE-F13 · Callback-Exception umgeht normalen Shutdown

**P0 · Prüfbedarf**

**Ist:** Application::run ruft onShutdown nur am normalen Ende; GameApp destructor stopAssetImport; jthread bewusst letztes Member.

**Auswirkung / Grenze:** Explizite Cleanup-Callbacks können ausbleiben, RAII kann trotzdem bereinigen. Kein pauschaler Leak-Claim.

**Reproduktion:** onStartup/onFixedTick/onFrame/onShutdown gezielt scheitern lassen; welche Services initialisiert, gestoppt und freigegeben wurden erfassen.

**Lösung / Soll:** Exception-safe Lifecycle mit Teilerfolgsjournal, original error erhalten, inverse Service Dependencies; Worker vor Resource Release.

**Regression:** CORE-T17/T20.

**Quellen:**
- [`engine/src/core/Application.cpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/core/Application.cpp)
- [`game/src/GameApp.cpp#L162-L174`](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/GameApp.cpp#L162-L174)
- [`game/include/nemisis/GameApp.hpp`](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/include/nemisis/GameApp.hpp)

↳ [ENG · P0 · CORE-07 · CORE-P04c · Threadsicheren Application Stop und exception-safe Lifecycle sicherstellen](../../engine/tasks/CORE.md#eng-0f5666b1)
CORE-F13 · Exception-safe Lifecycle mit Teilerfolgsjournal, original error erhalten, inverse Service Dependencies; Worker vor Resource Release. Abnahme: CORE-T17/T20.

---

### CORE-F15 · JSON-Grammatik, Unicode und Nesting Limits

**P0 · Prüfbedarf**

**Ist:** parseNumber liest optional minus/dot/exponent ohne vollständige Ziffernregeln; parseString kein \u-Escape, raw control chars nicht ausdrücklich abgelehnt; recursive parse ohne depth bound.

**Auswirkung / Grenze:** Syntaxfehler können akzeptiert, gültiges Unicode abgelehnt und tiefe Eingaben zu hohem Aufwand führen.

**Reproduktion:** 01, 1., 1e, -, raw controls, Unicode surrogate pair, deep object/array, bad UTF8, duplicate key und byte limits testen.

**Lösung / Soll:** Strikter bounded Parser mit vollständigen Typen, grammar/UTF-8/depth validation; WorldJson als stärkere Referenz bewahren.

**Regression:** CORE-T23/T24/T26.

**Quellen:**
- [`engine/src/core/ConfigDocument.cpp#L14-L213`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/core/ConfigDocument.cpp#L14-L213)
- [`engine/src/world/WorldJson.cpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/world/WorldJson.cpp)

↳ [ENG · P0 · CORE-01 · CORE-P03b · JSON-Grammatik, Unicode, Limits und numerische Konvertierung absichern](../../engine/tasks/CORE.md#eng-5335fc4a)
CORE-F15 · Strikter bounded Parser mit vollständigen Typen, grammar/UTF-8/depth validation; WorldJson als stärkere Referenz bewahren. Abnahme: CORE-T23/T24/T26.

---

### CORE-F16 · Flache Config String Map verliert Typen und Pfade

**P0 · Prüfbedarf**

**Ist:** ConfigDocument set insert_or_assign. Dotted key und nested object können gleichen Pfad erzeugen; true/string true, null/string null und number/string number werden gleich gespeichert; leere Container verschwinden.

**Auswirkung / Grenze:** Fehlerhafte Schema-/Asset-Interpretation; doppelte Keys überschreiben.

**Reproduktion:** {"movement.speed":1,"movement":{"speed":2}} sowie leere arrays/objects, duplicate keys und primitive/string Varianten gegeneinander prüfen.

**Lösung / Soll:** Typed DOM und segmentierte Pfadidentität; ambiguity im Legacy Adapter ablehnen; Candidate erst vollständig publizieren.

**Regression:** CORE-T25/T23/T24.

**Quellen:**
- [`engine/src/core/ConfigDocument.cpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/core/ConfigDocument.cpp)
- [`engine/include/novacore/core/ConfigDocument.hpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/include/novacore/core/ConfigDocument.hpp)
- [`engine/src/assets/import/gltf/GltfReadUtils.hpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/assets/import/gltf/GltfReadUtils.hpp)

↳ [ENG · P0 · CORE-08 · CORE-P03c · Typisierte Config Documents mit kollisionsfreier Legacy-Path-Fassade entwickeln](../../engine/tasks/CORE.md#eng-f11a56a6)
CORE-F16 · Typed DOM und segmentierte Pfadidentität; ambiguity im Legacy Adapter ablehnen; Candidate erst vollständig publizieren. Abnahme: CORE-T25/T23/T24.

---

### CORE-F17 · Numerische Config-Konvertierung akzeptiert Teilverbrauch

**P0 · Prüfbedarf**

**Ist:** numberValue strtod prüft nur end==begin; kein full consumption, errno/range/finite check. intValue nutzt bereits from_chars full parse.

**Auswirkung / Grenze:** String 12abc kann 12 liefern; große Exponenten oder nicht endliche Werte können weitergegeben werden, sofern Consumer sie nicht abfangen.

**Reproduktion:** Malformed numeric tokens, quoted 12abc, overflow exponent, locale variants und NaN/Inf in ConfigDocument.set testen.

**Lösung / Soll:** Typ- und domain-strikte, locale-unabhängige numerische Konvertierung mit complete-consumption und finite checks. GPL/AST/MOV validieren fachliche Domänen.

**Regression:** CORE-T23/T27.

**Quellen:**
- [`engine/src/core/ConfigDocument.cpp#L265-L373`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/core/ConfigDocument.cpp#L265-L373)

↳ [ENG · P0 · CORE-01 · CORE-P03b · JSON-Grammatik, Unicode, Limits und numerische Konvertierung absichern](../../engine/tasks/CORE.md#eng-5335fc4a)
CORE-F17 · Typ- und domain-strikte, locale-unabhängige numerische Konvertierung mit complete-consumption und finite checks. GPL/AST/MOV validieren fachliche Domänen. Abnahme: CORE-T23/T27.

---

### CORE-F18 · Last Known Good bei Reload nicht zuverlässig abrufbar

**P1 · Prüfbedarf**

**Ist:** ConfigRegistry reload setzt loaded=false bei read/parse failure, find liefert dann nullptr; altes document kann intern verbleiben. watchJson ersetzt Entry beim Rewatch.

**Auswirkung / Grenze:** Neue fehlerhafte Datei kann vorherige gültige Konfiguration für Consumer unsichtbar machen; kein belegter aktueller Runtime-Ausfall.

**Reproduktion:** Valid revision A laden, invalid B schreiben/poll, active lookup und error prüfen; missing file/recovery/re-register testen.

**Lösung / Soll:** Active vs Candidate revision + ErrorStatus, schema validation vor safe boundary publication; immutable leases, Match Profile frozen.

**Regression:** CORE-T30/T19.

**Quellen:**
- [`engine/src/core/ConfigRegistry.cpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/core/ConfigRegistry.cpp)
- [`game/src/GameApp.cpp`](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/GameApp.cpp)

↳ [ENG · P0 · CORE-08 · CORE-P03e · ConfigRegistry Last Known Good und transaktionale Publication einführen](../../engine/tasks/CORE.md#eng-98b3b884)
CORE-F18 · Active vs Candidate revision + ErrorStatus, schema validation vor safe boundary publication; immutable leases, Match Profile frozen. Abnahme: CORE-T30/T19.

---

### CORE-F19 · File Watcher begrenzte Identität und Subscription Ownership

**P1 · Prüfbedarf**

**Ist:** lexically_normal path, exists/size/mtime. pollReloadsIfDue 250 ms. unwatch eines Namens entfernt shared path, rewatch kann alten Pfad weiter tracken.

**Auswirkung / Grenze:** Gleich große Änderungen bei gleichem timestamp können fehlen; mehrere Nutzer eines Pfads können sich gegenseitig unwatchen.

**Reproduktion:** Zwei Config-Namen auf gleichen Pfad, unwatch einen, ändern und poll; rewatch anderem Pfad, atomic rename, missing/permission/same-size mtime.

**Lösung / Soll:** Refcount/Subscription tokens, VFS identity, typed errors, budgeted scan und targeted content hash/debounce; nicht jede Datei pro Frame lesen.

**Regression:** CORE-T29/T28/T30.

**Quellen:**
- [`engine/src/io/FileSystem.cpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/io/FileSystem.cpp)
- [`engine/src/core/ConfigRegistry.cpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/core/ConfigRegistry.cpp)

↳ [ENG · P1 · CORE-08 · CORE-P03d · File Change Tracker mit Subscription Ownership und bounded Polling härten](../../engine/tasks/CORE.md#eng-26824f5a)
CORE-F19 · Refcount/Subscription tokens, VFS identity, typed errors, budgeted scan und targeted content hash/debounce; nicht jede Datei pro Frame lesen. Abnahme: CORE-T29/T28/T30.

---

### CORE-F20 · Spezialisierte Worker ohne gemeinsamen Scheduler

**P1 · Prüfbedarf**

**Ist:** Nemisis jthread asset worker, sky std::async, capture writer, Jolt SingleThreaded. Import besitzt release/acquire+join, CPU-only und StopToken; capture bounded backpressure.

**Auswirkung / Grenze:** Unkoordinierte CPU-Budgets/Shutdown bei künftigen Pools; nicht behaupten, existierende Worker seien generell unsicher.

**Reproduktion:** Baseline Thread Count, queue wait, critical path, stale results, cancellation und slow IO; repräsentativer job pilot.

**Lösung / Soll:** enkiTS/Taskflow vergleichen, CPU/IO/thread-affine Lanes; AST/RND/ANM/NET Consumer, Jolt erst nach sicherer PHY capture.

**Regression:** CORE-T18/T19/T20/T34.

**Quellen:**
- [`game/src/GameApp.cpp#L1915-L2021`](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/GameApp.cpp#L1915-L2021)
- [`engine/src/render/VulkanMaterialTextures.cpp#L462-L509`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/render/VulkanMaterialTextures.cpp#L462-L509)
- [`engine/src/render/VulkanFrameCapture.hpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/render/VulkanFrameCapture.hpp)
- [`engine/src/physics/RigidBodyWorld.cpp#L267-L332`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/physics/RigidBodyWorld.cpp#L267-L332)

↳ [ENG · P1 · CORE-05 · CORE-P08a · Gemeinsame Job-Fassade und enkiTS-/Taskflow-Pilot benchmarken](../../engine/tasks/CORE.md#eng-1832aa39)
CORE-F20 · enkiTS/Taskflow vergleichen, CPU/IO/thread-affine Lanes; AST/RND/ANM/NET Consumer, Jolt erst nach sicherer PHY capture. Abnahme: CORE-T18/T19/T20/T34.

---

### CORE-F21 · Keine gemeinsame CPU Memory Telemetry

**P1 · Prüfbedarf**

**Ist:** Core STL-Container, kein gemeinsames PMR/CPU-Domain-System gefunden. Jolt 8 MiB + malloc fallback; VMA optionaler staging adapter.

**Auswirkung / Grenze:** Fehlende gemeinsame Budgets, schwierige Peak-/Allocation-/Lifetime-Zuordnung bei paralleler Last. Nicht mit GPU VRAM gleichsetzen.

**Reproduktion:** Instrumentierte allocate/deallocate/peak und pressure fixtures bei ECS, physics scratch, pose, network/history, reset und shutdown.

**Lösung / Soll:** std::pmr tracking/bounded upstream, arenas/pools/worker scratch, explicit fallback and reset; mimalloc nur als gemessener Kandidat.

**Regression:** CORE-T21/T22/T07.

**Quellen:**
- [`engine/src/physics/RigidBodyWorld.cpp#L574-L610`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/physics/RigidBodyWorld.cpp#L574-L610)
- [`cmake/VmaStaging.cmake`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/cmake/VmaStaging.cmake)
- [`engine/include/novacore/ecs/World.hpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/include/novacore/ecs/World.hpp)

↳ [ENG · P1 · CORE-04 · CORE-P07b · CPU Memory Domains und Tracking Resource als gemeinsame Basis etablieren](../../engine/tasks/CORE.md#eng-68e98823)
CORE-F21 · std::pmr tracking/bounded upstream, arenas/pools/worker scratch, explicit fallback and reset; mimalloc nur als gemessener Kandidat. Abnahme: CORE-T21/T22/T07.

---

### CORE-F22 · type_index ist keine persistente Component Identity

**P1 · Prüfbedarf**

**Ist:** World stores keyed std::type_index(typeid(T)); keine stabile versionierte Field/Type Registry im Core.

**Auswirkung / Grenze:** Runtime identity nicht geeignet für Prefab/Scene/Replay/Wire/Inspector über Builds.

**Reproduktion:** Zwei schema revisions, stable field IDs, unknown/duplicate type und forbidden property write in preview testen.

**Lösung / Soll:** ComponentDescriptor, stable schema IDs, typed PropertyMetadata, getrennte Serialization Profiles und NET explicit schema mappings.

**Regression:** CORE-T31/T32.

**Quellen:**
- [`engine/include/novacore/ecs/World.hpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/include/novacore/ecs/World.hpp)
- [`engine/src/world/WorldJson.cpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/world/WorldJson.cpp)
- [`engine/src/net/SnapshotReplication.cpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/net/SnapshotReplication.cpp)

↳ [ENG · P1 · CORE-08 · CORE-P09a · Stabile Component Schema IDs und Property Reflection Registry entwickeln](../../engine/tasks/CORE.md#eng-52df5ff5)
CORE-F22 · ComponentDescriptor, stable schema IDs, typed PropertyMetadata, getrennte Serialization Profiles und NET explicit schema mappings. Abnahme: CORE-T31/T32.

---

### CORE-F23 · Synchroner globaler Logger

**P1 · Prüfbedarf**

**Ist:** Logger Singleton, mutex + std::cout. Thread-safe im Loggerpfad, aber blockierende Ausgabe. Nemisis eigene RAII phase timers.

**Auswirkung / Grenze:** Slow Sink kann wichtige Worker/Ticks blockieren; Trace-Volumen und Memory Pressure nicht zentral budgetiert.

**Reproduktion:** Langsamen Sink injizieren, concurrent logs, full queue, error/flush/shutdown; Tick work und wait getrennt messen.

**Lösung / Soll:** Structured bounded log/trace, per-worker metrics, sampling, explicit critical error channel; SRV Exporter konsumiert Core.

**Regression:** CORE-T20/T21/T17.

**Quellen:**
- [`engine/src/core/Log.cpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/core/Log.cpp)
- [`game/include/nemisis/GameApp.hpp`](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/include/nemisis/GameApp.hpp)
- [`engine/include/novacore/render/Renderer.hpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/include/novacore/render/Renderer.hpp)

↳ [ENG · P1 · CORE-10 · CORE-P10b · Gemeinsame Trace-/Metrics-API und CPU Critical Path messen](../../engine/tasks/CORE.md#eng-1fb8628e)
CORE-F23 · Structured bounded log/trace, per-worker metrics, sampling, explicit critical error channel; SRV Exporter konsumiert Core. Abnahme: CORE-T20/T21/T17.

---

### CORE-F24 · Source-Modularität ohne separate Core/ECS Targets

**P1 · Prüfbedarf**

**Ist:** CMakeLists registriert Subsysteme via target_sources auf novacore_engine STATIC; öffentliche Novacore::Engine-Fassade. SDL/Vulkan optional.

**Auswirkung / Grenze:** Dependency-Grenzen nicht vollständig erzwungen; kein direkter Schluss auf Größe oder RAM des gelinkten Binary.

**Reproduktion:** Headless minimal Core/ECS und installed SDK consumer, Include/Link graph, actual binary dependencies und native consumers prüfen.

**Lösung / Soll:** Kompatible Core/ECS Targets und private Backend-Adapter; SRV-05 Server-only Target-Gate und später Build/Platform wiederverwenden.

**Regression:** CORE-T07/T09/T31 + G6.

**Quellen:**
- [`CMakeLists.txt#L56-L95`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/CMakeLists.txt#L56-L95)
- [`engine/src/core/CMakeLists.txt`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/core/CMakeLists.txt)
- [`engine/src/ecs/CMakeLists.txt`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/ecs/CMakeLists.txt)

↳ [ENG · P1 · CORE-09 · CORE-P10a · Core-/ECS-Buildgrenzen und öffentliche Backend-Fassade vorbereiten](../../engine/tasks/CORE.md#eng-6a0def20)
CORE-F24 · Kompatible Core/ECS Targets und private Backend-Adapter; SRV-05 Server-only Target-Gate und später Build/Platform wiederverwenden. Abnahme: CORE-T07/T09/T31 + G6.

**Kanonisches Register:** [02 · NovaCore Engine | Bugs & Regressionen](../../engine/reference/Befunde.md) · [02 · NovaCore Engine | QA, Benchmarks & Contracts](../../engine/reference/Abnahme.md)

**CORE Keywords:** `CORE` · `invariants` · `race` · `IO` · `Config` · `Lifetime` · `triage`

---

**🏷️ Keywords:** `Novacore Studio` · `studio` · `bugs` · `qa`

---

<a name="kapitel-15"></a>

## 🐛 WLD · Risikoregister und konkrete Prüfstellen

**Offene Prüfrisiken** · Quellcode-Eigenschaften belegt, abgeleitete Laufzeiteffekte nicht als reproduziert ausgeben. Audit 06.12.2026 · Engine `b1d639714f68d0d472e1cf8e9c56786522a390ef` · Game `2abcee7e51987c221c7bb60c9b6f2874d54ce116` · Game/UI-Consumer-Pin `4957f2de14a10a8a49c74bc18d77e3904e5375bf`. Vor Umsetzung erneut abgleichen.

- **WLD-Befunde im gemeinsamen Register** · 24
- **Primär in diesem Projekt** · 4

### WLD-F06 · Native Map Save prüft nicht vollständige Playability

**P0 · Prüfbedarf**

**Beobachtung:** NysaEditorMap encode prüft readPrototypeWorld(bytes) und fixed references; dieser Reader ist nicht vollständiger MatchArena/spawn/asset validator. preparePlaytest verlangt gespeicherte Datei.

**Auswirkung / Risiko:** Collision-Edit kann validen .map Text erzeugen, dessen unveränderte Spawns ungültig geworden sind. Kein beobachteter Laufzeitfehler behauptet.

**Reproduktion (offen):** Blocking proxy über vorhandenen spawn legen, Save/Reopen, getrennten check-map und autoritative spawn validation ausführen.

**Lösung und Abnahme:** Struktur-, Asset-, lokal spielbar, Multiplayer und Release getrennt anzeigen; same runtime validation im Preview. WLD-T13/16/34 (siehe QA).

**Quellen:** [`game/src/world/NysaEditorMap.cpp`](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/world/NysaEditorMap.cpp) · [`game/src/net/MatchRules.cpp`](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/net/MatchRules.cpp) · [`tools/world_editor/project/PlaytestLaunch.cpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/project/PlaytestLaunch.cpp)

- [ ] Repro/Oracle und genaue Revision sichern
- [ ] Minimalen Fix bzw. Vertragsentscheidung prüfen
- [ ] Regression und Consumer-Gate belegen

↳ [NEM · P0 · WLD-01 · WLD-P02d · Lokalen Playtest als abgestufte World-Validation organisieren](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/WLD.md#nem-5194d91a)
WLD-F06: Lokalen Playtest als abgestufte World-Validation organisieren. WLD-T03/T13/T14/T15/T32; alte Positiv-/Negativtests erhalten; Output bei Fehler unverändert.

↳ [ENG · P1 · WLD-02 · WLD-P04c · World-Settings und per-Consumer Validation Profiles kompilieren](../../engine/tasks/WLD.md#eng-8aec5e1e)
WLD-F06: World-Settings und per-Consumer Validation Profiles kompilieren. WLD-T02/T03/T13/T15/T32/T33; eindeutige Status statt Saved=Playable.

↳ [STU · P0 · WLD-10 · WLD-P10a · Abgestufte World Validation und Preview Snapshot Playtest bereitstellen](../tasks/WLD.md#stu-1bc03887)
WLD-F06: Abgestufte World Validation und Preview Snapshot Playtest bereitstellen. WLD-T13/T16/T34; vorhandene #128- und native roundtrip tasks nicht ersetzen.

### WLD-F09 · Linearer Triangle Scan beim Picking

**P1 · Prüfbedarf**

**Beobachtung:** MeshPicking.cpp transformiert normierten world ray invers und testet bounds, danach sämtliche triangles. WorldMeshResources iteriert objects; inverse-transpose normal bereits korrekt.

**Auswirkung / Risiko:** Wiederholte Surface Placement/Selection auf großen Nysa-Layern kann CPU-Stalls verursachen; Kosten offen.

**Reproduktion (offen):** Nysa large layer, 1000 shared props, scaled/rotated/planar/edge hits; candidate count, triangle count, P95/P99 mit exakter Referenz.

**Lösung und Abnahme:** Top-level instance BVH und gemeinsame mesh-local BVH pro Geometry Revision; exakter bisheriger ray-triangle oracle erhalten. WLD-T20/21 (siehe QA).

**Quellen:** [`tools/world_editor/viewport/MeshPicking.cpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/viewport/MeshPicking.cpp) · [`tools/world_editor/assets/WorldMeshResources.cpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/assets/WorldMeshResources.cpp)

- [ ] Repro/Oracle und genaue Revision sichern
- [ ] Minimalen Fix bzw. Vertragsentscheidung prüfen
- [ ] Regression und Consumer-Gate belegen

↳ [ENG · P1 · WLD-05 · WLD-P05b · Shared mesh-lokale BVH für exakte Editor-Queries evaluieren](../../engine/tasks/WLD.md#eng-21ba53a2)
WLD-F09: Shared mesh-lokale BVH für exakte Editor-Queries evaluieren. WLD-T20/T21; gleiches Ergebnis und definierte Toleranz, keine ungültige Mesh-Revision.

↳ [STU · P1 · WLD-10 · WLD-P05d · Beschleunigtes World Picking und Surface Placement integrieren](../tasks/WLD.md#stu-f1692402)
WLD-F09: Beschleunigtes World Picking und Surface Placement integrieren. WLD-T21/T34; gleiche genaue Auswahl, messbare P95/P99 erst nach Benchmark.

### WLD-F17 · Construction flacht parametric room data ab

**P1 · Prüfbedarf**

**Beobachtung:** Wall axis dominant X/Z y=0, RoomTool produces flat blocking box parts with doorway/roof; atomic batch exists.

**Auswirkung / Risiko:** Parametrisches Ändern von Raumgröße/Stockwerk/Öffnung erfordert einzelne Objektedits, IDs und Source-Link fehlen.

**Reproduktion (offen):** Erzeuge Raum, ändere Breite/Höhe/door, move to upper floor, undo/redo und KCC through doorway.

**Lösung und Abnahme:** Persistent construction definitions und stable part IDs; existing roomGeometry als baseline, prefab/workplane, cook actual shapes. WLD-T11/31/34 (siehe QA).

**Quellen:** [`tools/world_editor/construction/RoomTool.cpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/construction/RoomTool.cpp) · [`tools/world_editor/construction/WallTool.cpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/construction/WallTool.cpp) · [`tools/world_editor/tests/EditorContracts.cpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/tests/EditorContracts.cpp)

- [ ] Repro/Oracle und genaue Revision sichern
- [ ] Minimalen Fix bzw. Vertragsentscheidung prüfen
- [ ] Regression und Consumer-Gate belegen

↳ [ENG · P1 · WLD-03 · WLD-P04e · Parametrische Construction Definitions aus Room-/Wall-Tools ableiten](../../engine/tasks/WLD.md#eng-0442e934)
WLD-F17: Parametrische Construction Definitions aus Room-/Wall-Tools ableiten. WLD-T11/T31; bisherige sieben-/achtteilige Room-Fixtures erhalten.

↳ [STU · P1 · WLD-10 · WLD-P04i · Construction-, Workplane- und Prefab-Tools in World Studio erweitern](../tasks/WLD.md#stu-1489773a)
WLD-F17: Construction-, Workplane- und Prefab-Tools in World Studio erweitern. WLD-T11/T31/T34; kein rein kosmetischer Construction Tool-Ersatz.

### WLD-F18 · Undo History nur nach Edit Count begrenzt

**P1 · Prüfbedarf**

**Beobachtung:** EditorSession historyLimit=128, ObjectDelta before/after und vector index; no explicit byte cap. WorldFile staging+rename.

**Auswirkung / Risiko:** Große Multi-Object-Edits können hohen Payload benötigen; external file revision conflict nicht im gezeigten Save geprüft.

**Reproduktion (offen):** Großen Edit-Batch, history truncation, reorder, external edit, failed rename/full disk simulieren.

**Lösung und Abnahme:** Byte-budget, revision-aware IDs, grouped undo, safe save and recovery; CORE IO contract; source preserve. WLD-T05/18/31/36 (siehe QA).

**Quellen:** [`tools/world_editor/document/EditorSession.hpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/document/EditorSession.hpp) · [`tools/world_editor/document/EditorSession.cpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/document/EditorSession.cpp) · [`tools/world_editor/document/WorldFile.cpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/document/WorldFile.cpp)

- [ ] Repro/Oracle und genaue Revision sichern
- [ ] Minimalen Fix bzw. Vertragsentscheidung prüfen
- [ ] Regression und Consumer-Gate belegen

↳ [STU · P0 · WLD-10 · WLD-P03d · Byte-bounded Editor History, sichere Source Revision und Recovery ergänzen](../tasks/WLD.md#stu-1b36d65b)
WLD-F18: Byte-bounded Editor History, sichere Source Revision und Recovery ergänzen. WLD-T05/T16/T18/T31/T36; alte History-/Save-Tests bleiben gültig.

↳ [STU · P1 · WLD-10 · WLD-P04h · World Outliner, Layers und Prefab-Overrides im bestehenden World Workspace integrieren](../tasks/WLD.md#stu-b48bda7c)
WLD-F18: World Outliner, Layers und Prefab-Overrides im bestehenden World Workspace integrieren. WLD-T05–09/T31; backendneutrale Editor-API, keine private ECS Store-Mutation.

### 🔴 Gemeinsamer offener Native-Roundtrip

04.12.2026 · Native Studio CI: `Editor exited before construction`. Keine Fehlerursache belegt. Reproduktion und Logs in bestehendem Native-Gate; WLD-T34. Headless erfolgreich, GPU/Owner offen.

↳ [STU · P0 · WLD-10 · WLD-P10a · Abgestufte World Validation und Preview Snapshot Playtest bereitstellen](../tasks/WLD.md#stu-1bc03887)
Kanonische native Aufgabe; vollständiger Auftrag, Abnahmekriterien, Subtasks und Abhängigkeiten im Task.

↳ [STU · P0 · Native Owner-/HiDPI-Abnahme durchführen](../tasks/BASE.md#stu-01348655)
Kanonische native Aufgabe; vollständiger Auftrag, Abnahmekriterien, Subtasks und Abhängigkeiten im Task.

---

<a name="kapitel-16"></a>

## 🎧 AUD · Bugtracking & konkrete Prüfrisiken

**Geplant** **Audit 06.12.2026**

> **⚠️ Einordnung**
>
> Direkte Codebefunde und daraus abgeleitete Prüfrisiken; noch keine neu reproduzierten hörbaren Fehler. P0/P1/P2 sind vorgeschlagene Engineering-Prioritäten. Vollständiges Register in Novacore/Notes/03-Bugtracking.md.

- **AUD-Befunde gesamt** · 24
- **Relevante Befunde in dieser Note** · 9
- **Neu ausgeführte Repros** · 0

---

### AUD-F09 · Device Failure beendet Audio

**P0** **Prüfung offen**

**Ist / Nachweis:** AudioOutput::play schließt bei Queue-/Put-/Flush-Fehler das gesamte Playback. GameApp öffnet beim Startup; keine aktive Retry-Runtime gefunden.

**Repro / Testidee:** Fehler an jeder SDL-Stufe und Device Removal im Testbackend injizieren; Status nach Recovery prüfen.

**Soll / Lösung:** Device-State-Machine, kontrollierter Reopen außerhalb Callback, resident Assets erhalten, abgelaufene One-shots nicht nachholen.

**Regression:** AUD-T03, AUD-T04, AUD-T05, AUD-T15.

- [ ] Repro auf exakter Revision ausführen
- [ ] Ist/Soll und Trace dokumentieren
- [ ] Fix/Consumer-Test und Abnahme belegen

↳ [ENG · P0 · AUD-01 · AUD-P04a · Device Failure und sicheren SDL-Startup-/Shutdown-Vertrag härten](../../engine/tasks/AUD.md#eng-6fe64d77)
AUD-T02–05: kontrollierter Ausfall und Recovery; kein blockierender Retry im Tick.

↳ [ENG · P0 · AUD-03 · AUD-P04d · Audio Device State Machine und Formatwechsel im neuen Backend integrieren](../../engine/tasks/AUD.md#eng-96bee80a)
AUD-T03–05, T15: reproduzierbare Recovery ohne Hänger oder Replay alter One-shots.

**Quelle:** [`engine/src/platform/AudioOutput.cpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/platform/AudioOutput.cpp) · [`engine/include/novacore/platform/AudioOutput.hpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/include/novacore/platform/AudioOutput.hpp) · [`game/src/GameApp.cpp`](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/GameApp.cpp) · [SDL_GetAudioDeviceFormat](https://wiki.libsdl.org/SDL3/SDL_GetAudioDeviceFormat) · [SDL_OpenAudioDevice](https://wiki.libsdl.org/SDL3/SDL_OpenAudioDevice)

---

### AUD-F15 · Keine individuellen Handles/Loop-Lifetimes

**P1** **Prüfung offen**

**Ist / Nachweis:** play liefert bool; kein Update/Stop/Loop/Emitter-Vertrag.

**Repro / Testidee:** Eine laufende Loop-Voice mit stale Handle nach Slot-Reuse ansprechen und World Reset testen.

**Soll / Lösung:** Generational Handles, Scope, Logical/Physical/Tail, validierte Parameter Commands.

**Regression:** AUD-T09, AUD-T10, AUD-T15, AUD-T25.

- [ ] Repro auf exakter Revision ausführen
- [ ] Ist/Soll und Trace dokumentieren
- [ ] Fix/Consumer-Test und Abnahme belegen

↳ [ENG · P1 · AUD-05 · AUD-P05e · Generational Voice Handles und vollständigen Playback-Lifecycle implementieren](../../engine/tasks/AUD.md#eng-ce4abf24)
AUD-T08–10, T15: kontrolliertes individuelles Playback ohne stale handles.

↳ [ENG · P1 · AUD-05 · AUD-P05g · Logische Sound Instances und Virtualized Loop Playback entwickeln](../../engine/tasks/AUD.md#eng-5cb17e29)
AUD-T10, T15, T34: Loop-Kontinuität und bounded Lifetime.

↳ [NEM · P0 · AUD-01 · AUD-P02d · Audio-World-/Life-Reset und alte Voice-Lifetimes kontrollieren](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/AUD.md#nem-7ed6d641)
AUD-T15: kein unbeabsichtigter alter World-/Life-Sound nach Wechsel.

**Quelle:** [`engine/include/novacore/platform/AudioOutput.hpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/include/novacore/platform/AudioOutput.hpp) · [`engine/src/platform/AudioOutput.cpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/platform/AudioOutput.cpp) · [`game/src/audio/GameAudio.cpp`](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/audio/GameAudio.cpp) · [`game/src/GameApp.cpp`](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/GameApp.cpp) · [`game/src/net/GameAppMatch.cpp`](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/net/GameAppMatch.cpp)

---

### AUD-F16 · Kein Audio Decoder/Cooker im produktiven Pfad

**P1** **Prüfung offen**

**Ist / Nachweis:** 12 Clips werden bei GameAudio::open synthetisiert; miniaudio ist in vcpkg und Integrationsdoku deklariert, nicht als laufender Consumer belegt.

**Repro / Testidee:** Gültiges WAV/FLAC und beschädigten Header über einen geplanten Decoder-Piloten laden; tatsächliche Buildabhängigkeiten kontrollieren.

**Soll / Lösung:** AST Audio Asset Types, bounded Decoder, Recipe/DDC, Provenance, immutable Leases; synthetische Bank als Referenz erhalten.

**Regression:** AUD-T01, AUD-T29, AUD-T30.

- [ ] Repro auf exakter Revision ausführen
- [ ] Ist/Soll und Trace dokumentieren
- [ ] Fix/Consumer-Test und Abnahme belegen

↳ [ENG · P1 · AUD-04 · AUD-P05a · SoundAsset- und SoundEvent-Schemas in AST integrieren](../../engine/tasks/AUD.md#eng-8f890544)
AUD-T29–30, T35: keine parallele Registry, versionierte validierte Audio Assets.

↳ [ENG · P1 · AUD-04 · AUD-P05b · Bounded Audio Decoder und Offline-Cook-Rezepte entwickeln](../../engine/tasks/AUD.md#eng-b16f5a2b)
AUD-T29–30: kein Partial Publish, unterstützte Formate und Limits dokumentiert.

↳ [ENG · P1 · AUD-04 · AUD-P05c · Shared Audio-Clip-Cache und revisionssichere Leases anbinden](../../engine/tasks/AUD.md#eng-e78a0f0c)
AUD-T09, T15, T30, T31: keine veralteten Pointer, keine unnötigen Clipkopien.

↳ [NEM · P1 · AUD-04 · AUD-P05d · Synthetische Referenz-Cues und authored Sound Library über AST konsumieren](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/AUD.md#nem-665d458e)
AUD-T01, T29–30, T35: funktionierende Bank mit klarer Provenance; keine erfundene Art-Abnahme.

**Quelle:** [`game/src/audio/GameAudio.cpp`](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/audio/GameAudio.cpp) · [`game/include/nemisis/audio/GameAudio.hpp`](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/include/nemisis/audio/GameAudio.hpp) · [`vcpkg.json`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/vcpkg.json) · [miniaudio Manual](https://miniaud.io/docs/manual/)

---

### AUD-F17 · Keine Audio Settings im Game-Vertrag

**P1** **Prüfung offen**

**Ist / Nachweis:** GameSettings enthält Mouse, Controller, Gameplay und Video; UserSettingsPersistence hat keine Audio-Parameter.

**Repro / Testidee:** Alte Settings laden, neue Audio-Optionen speichern und erneut laden, tatsächlichen Mixer-Gain prüfen.

**Soll / Lösung:** Bestehende Settings/Persistenz erweitern; finite Werte, alte Defaults, Device/Mode, Mute und Dynamic Range.

**Regression:** AUD-T32, AUD-T33.

- [ ] Repro auf exakter Revision ausführen
- [ ] Ist/Soll und Trace dokumentieren
- [ ] Fix/Consumer-Test und Abnahme belegen

↳ [NEM · P1 · AUD-05 · AUD-P05j · Audio Settings in GameSettings und bestehende Persistenz integrieren](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/AUD.md#nem-2632c508)
AUD-T33: gespeicherte Einstellungen wirken tatsächlich im Mixer; keine Audio-Settings im autoritativen Gameplay-Manifest.

↳ [ENG · P1 · AUD-05 · AUD-P05h · Hierarchische Audio Busse und typisierten DSP Graph entwickeln](../../engine/tasks/AUD.md#eng-71b80897)
AUD-T32, T34: korrekter Mix, bounded Graph und keine unerlaubten Callback-Allokationen.

**Quelle:** [`game/include/nemisis/settings/GameSettings.hpp`](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/include/nemisis/settings/GameSettings.hpp) · [`game/src/settings/UserSettingsPersistence.cpp`](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/settings/UserSettingsPersistence.cpp) · [`game/src/GameApp.cpp`](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/GameApp.cpp) · [`engine/src/platform/AudioOutput.cpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/platform/AudioOutput.cpp) · [miniaudio Manual](https://miniaud.io/docs/manual/)

---

### AUD-F19 · audio_queued ist kein Hörnachweis

**P1** **Prüfung offen**

**Ist / Nachweis:** GameAppMatch MATCH_FEEDBACK meldet bitset der erfolgreichen play-Aufrufe.

**Repro / Testidee:** Queue Acceptance, Mixer Cursor, Device Submission und physische Ausgabe mit separaten Tracepunkten vergleichen.

**Soll / Lösung:** Eindeutige Statusnamen, Software-Trace und Loopback getrennt; keine Audio-Latenz aus CTest-Laufzeit.

**Regression:** AUD-T34, AUD-T36.

- [ ] Repro auf exakter Revision ausführen
- [ ] Ist/Soll und Trace dokumentieren
- [ ] Fix/Consumer-Test und Abnahme belegen

↳ [ENG · P0 · AUD-00 · AUD-P01a · AudioOutput-Baseline und Offline-/Device-Diagnostik erfassen](../../engine/tasks/AUD.md#eng-45c1446c)
AUD-T01–05, T06–08: Baseline reproduzierbar, keine behauptete Hardwareabnahme aus Headless-CI.

↳ [ENG · P1 · AUD-11 · AUD-P01c · Audio Trace, Mixer-Metriken und blockbasierte Echtzeit-Diagnostics bereitstellen](../../engine/tasks/AUD.md#eng-d23fe0df)
AUD-T34, T36: keine Audio-Performance-Behauptung nur aus CTest-Zeit oder Queue Acceptance.

↳ [NEM · P0 · AUD-12 · AUD-P10f · Nemisis 6v6 Spatial-/Movement-Audio und Consumer-Abnahme durchführen](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/AUD.md#nem-253bc594)
AUD-T21–28, T33–36: tatsächliche Spielabnahme; 165 FPS nicht aus Audiobudget ableiten.

**Quelle:** [`engine/src/platform/AudioOutput.cpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/platform/AudioOutput.cpp) · [`engine/include/novacore/platform/AudioOutput.hpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/include/novacore/platform/AudioOutput.hpp) · [`tests/game_audio_tests.cpp`](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/tests/game_audio_tests.cpp) · [`CMakeLists.txt`](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/CMakeLists.txt) · [CI Ubuntu Job 145109750763](https://github.com/YoungJibbit95/Nemisis/actions/runs/47352905805/job/145109750763) · [CI Windows Job 145109750548](https://github.com/YoungJibbit95/Nemisis/actions/runs/47352905805/job/145109750548) · [`game/src/audio/GameAudio.cpp`](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/audio/GameAudio.cpp)

---

### AUD-F20 · Fehlende Audio-Performance-Diagnostics

**P1** **Prüfung offen**

**Ist / Nachweis:** Keine gemeinsame Callback-, Underrun-, Voice-, Decode- oder Device-Latenz-Metrik in AudioOutput/GameAudio.

**Repro / Testidee:** Saturierte Voice Pool/Decoder-Hitch und Device Reconfig im Trace mit festen Budgets testen.

**Soll / Lösung:** CORE Trace API, RT-geeignete Counter-Übergabe, P50/P95/P99/max, Queue High Water und Fehlerklassifizierung.

**Regression:** AUD-T31, AUD-T34, AUD-T36.

- [ ] Repro auf exakter Revision ausführen
- [ ] Ist/Soll und Trace dokumentieren
- [ ] Fix/Consumer-Test und Abnahme belegen

↳ [ENG · P1 · AUD-11 · AUD-P01c · Audio Trace, Mixer-Metriken und blockbasierte Echtzeit-Diagnostics bereitstellen](../../engine/tasks/AUD.md#eng-d23fe0df)
AUD-T34, T36: keine Audio-Performance-Behauptung nur aus CTest-Zeit oder Queue Acceptance.

↳ [ENG · P0 · AUD-12 · AUD-P01d · Audio Engine Contract-, Device- und Real-time-Soak-Gates abnehmen](../../engine/tasks/AUD.md#eng-0ddfb433)
Production Gate: Offline Contracts, Device Functionality und Performance einzeln belegt; optionale HRTF nur bei tatsächlicher Abnahme.

↳ [STU · P1 · AUD-11 · AUD-P10e · Audio Diagnostics in bestehende Trace-/Memory-Ansichten einbinden](../tasks/AUD.md#stu-cabfb3db)
AUD-T34–35: Diagnostics bis zur zuständigen Runtime-Phase nachvollziehbar.

**Quelle:** [`engine/src/platform/AudioOutput.cpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/platform/AudioOutput.cpp) · [`game/src/audio/GameAudio.cpp`](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/audio/GameAudio.cpp) · [`game/src/net/GameAppMatch.cpp`](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/net/GameAppMatch.cpp) · [`tests/game_audio_tests.cpp`](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/tests/game_audio_tests.cpp) · [`CMakeLists.txt`](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/CMakeLists.txt) · [CI Ubuntu Job 145109750763](https://github.com/YoungJibbit95/Nemisis/actions/runs/47352905805/job/145109750763) · [CI Windows Job 145109750548](https://github.com/YoungJibbit95/Nemisis/actions/runs/47352905805/job/145109750548) · [`tools/world_editor/CMakeLists.txt`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/CMakeLists.txt)

---

### AUD-F21 · Keine Acoustic World

**P1** **Prüfung offen**

**Ist / Nachweis:** Kein Listener/Emitter, Occlusion, Acoustic Material, Room, Reverb oder Probe Consumer im Audio-Pfad nachgewiesen.

**Repro / Testidee:** Outdoor, geschlossener Raum, verbundene Räume und dynamischer Türwechsel; falsche World Revision und unsichtbare Gameplay Boundary prüfen.

**Soll / Lösung:** Separate Acoustic Geometry Policy; PHY/WLD Queries außerhalb Callback, Reverb Sends, optional Steam Audio/Bake.

**Regression:** AUD-T26, AUD-T27, AUD-T28, AUD-T34.

- [ ] Repro auf exakter Revision ausführen
- [ ] Ist/Soll und Trace dokumentieren
- [ ] Fix/Consumer-Test und Abnahme belegen

↳ [ENG · P1 · AUD-08 · AUD-P08a · Akustische Material- und Geometry-Policies im World Contract ergänzen](../../engine/tasks/AUD.md#eng-0f13a5fb)
AUD-T26–28: keine implizite akustische Wand aus reinem Gameplay Collider.

↳ [ENG · P1 · AUD-08 · AUD-P08b · Budgetierte Direct Sound-/Occlusion-Queries außerhalb des Audio-Pfads entwickeln](../../engine/tasks/AUD.md#eng-de2be121)
AUD-T26, T34: gültige akustische Updates ohne blockierende Mixer-Arbeit.

↳ [ENG · P1 · AUD-08 · AUD-P08c · Acoustic Rooms, Portals und Reverb Sends integrieren](../../engine/tasks/AUD.md#eng-a38439a8)
AUD-T27, T34: kontrollierte Raumübergänge und bounded DSP-Tails.

↳ [ENG · P2 · AUD-08 · AUD-P08d · Steam Audio Acoustic Bake und versionierte Probe Cells evaluieren](../../engine/tasks/AUD.md#eng-67984852)
AUD-T28, T34: optionale Adoption erst nach Bake-/Runtime-/Licensing-Gate.

**Quelle:** [`engine/include/novacore/physics/CharacterController.hpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/include/novacore/physics/CharacterController.hpp) · [Steam Audio C API](https://valvesoftware.github.io/steam-audio/doc/capi/)

---

### AUD-F22 · Keine Streaming-/Music-/Ambient-Residency

**P2** **Prüfung offen**

**Ist / Nachweis:** Aktuelle API maximal 1 s PCM; keine allgemeinen Loop-/Streaming-/Region-Contracts.

**Repro / Testidee:** Längere Testdatei, künstliche Storage-Hitches, Map-Wechsel und Cell Eviction testen.

**Soll / Lösung:** AST/VFS Range Reads, Decoder Ring Buffer, bounded Underrun Policy, gemeinsame WLD Cells/Leases; Music optional.

**Regression:** AUD-T10, AUD-T15, AUD-T30, AUD-T31.

- [ ] Repro auf exakter Revision ausführen
- [ ] Ist/Soll und Trace dokumentieren
- [ ] Fix/Consumer-Test und Abnahme belegen

↳ [ENG · P1 · AUD-09 · AUD-P09a · Bounded Audio Streaming und Decoder Ring Buffers integrieren](../../engine/tasks/AUD.md#eng-d7425744)
AUD-T31, T34: bounded IO und kontrollierter Underrun mit Telemetry.

↳ [ENG · P1 · AUD-09 · AUD-P09b · Audio Environment Regions und World Cell Residency anbinden](../../engine/tasks/AUD.md#eng-b1f52599)
AUD-T15, T27–31: keine zweite World Clock oder Asset-Residency.

↳ [NEM · P2 · AUD-09 · AUD-P09d · Optionalen Music-/Menu-Audio-Consumer entwickeln und validieren](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/AUD.md#nem-f3e8315b)
AUD-T31–33: Music getrennt vom Gameplay, Produkt-/Sound-Design-Freigabe offen.

**Quelle:** [miniaudio Manual](https://miniaud.io/docs/manual/) · [`engine/include/novacore/platform/AudioOutput.hpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/include/novacore/platform/AudioOutput.hpp) · [`game/src/audio/GameAudio.cpp`](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/audio/GameAudio.cpp) · [`game/include/nemisis/settings/GameSettings.hpp`](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/include/nemisis/settings/GameSettings.hpp)

---

### AUD-F23 · Studio Audio Authoring nicht nachgewiesen

**P2** **Prüfung offen**

**Ist / Nachweis:** World Editor CMake registriert Character und Diagnostics, kein Audio Workspace; vorhandene UI-/Runtime-Werkzeuge erweitern.

**Repro / Testidee:** Audio Asset -> Sound Event -> World Emitter -> Save/Reopen -> tatsächlicher Game Playtest; Native UI getrennt prüfen.

**Soll / Lösung:** Content Browser, Event/Surface Editor, Mixer, Spatial-/Acoustic Inspector und gemeinsame Preview Runtime.

**Regression:** AUD-T35, AUD-T36.

- [ ] Repro auf exakter Revision ausführen
- [ ] Ist/Soll und Trace dokumentieren
- [ ] Fix/Consumer-Test und Abnahme belegen

↳ [STU · P1 · AUD-11 · AUD-P10a · Sound Browser und Waveform Preview in bestehenden Content-Bereich integrieren](../tasks/AUD.md#stu-402cb1ef)
AUD-T29–30, T35: kein unabhängiger Studio-only Decoder oder Mixer.

↳ [STU · P1 · AUD-11 · AUD-P10b · Sound Event Designer und Surface-/Action-Mapping authoren](../tasks/AUD.md#stu-0c25fcd6)
AUD-T23, T25, T35: authoring-to-runtime Parität.

↳ [STU · P1 · AUD-11 · AUD-P10c · Mixer-, Attenuation- und Voice-Inspector in Studio integrieren](../tasks/AUD.md#stu-9861331c)
AUD-T18–20, T32–35: tatsächliche Daten, keine dekorativen fiktiven Live-Werte.

↳ [STU · P1 · AUD-11 · AUD-P10d · Acoustic Region-, Emitter- und Room-Authoring in World Workspace integrieren](../tasks/AUD.md#stu-b3a7c3d8)
AUD-T26–28, T35: World-/Audio-Revisionen konsistent, kein eigener Studio-Acoustic-Solver.

↳ [STU · P1 · AUD-11 · AUD-P10e · Audio Diagnostics in bestehende Trace-/Memory-Ansichten einbinden](../tasks/AUD.md#stu-cabfb3db)
AUD-T34–35: Diagnostics bis zur zuständigen Runtime-Phase nachvollziehbar.

↳ [STU · P0 · AUD-12 · AUD-P10g · Audio Studio-to-Game-Roundtrip und native Owner-Abnahme durchführen](../tasks/AUD.md#stu-9c036666)
AUD-T35–36: kein grünes UI-/Hardware-Gate allein durch statische Workspace-Validierung.

**Quelle:** [`tools/world_editor/CMakeLists.txt`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/CMakeLists.txt) · [miniaudio Manual](https://miniaud.io/docs/manual/) · [`game/include/nemisis/audio/GameAudio.hpp`](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/include/nemisis/audio/GameAudio.hpp) · [Steam Audio C API](https://valvesoftware.github.io/steam-audio/doc/capi/)

### Quellen & Keywords (AUD)

[`tools/world_editor/CMakeLists.txt`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/CMakeLists.txt) · [`game/src/audio/GameAudio.cpp`](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/audio/GameAudio.cpp) · [`game/include/nemisis/audio/GameAudio.hpp`](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/include/nemisis/audio/GameAudio.hpp) · [`engine/include/novacore/platform/AudioOutput.hpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/include/novacore/platform/AudioOutput.hpp) · [miniaudio Manual](https://miniaud.io/docs/manual/) · [Steam Audio C API](https://valvesoftware.github.io/steam-audio/doc/capi/) · [`tests/game_audio_tests.cpp`](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/tests/game_audio_tests.cpp)

Keywords: AUD, Audio Engine, Events, Sample Clock, Voice Lifetime, Surface Audio, Spatialization, HRTF, Acoustics, Mixer, Studio.

---

<a name="kapitel-17"></a>

## 🐛 STU · Prüfrisiken und Codebefunde · Novacore Studio

Fachanalyse 06.12.2026 · Engine `b1d639714f68d0d472e1cf8e9c56786522a390ef` · Game `2abcee7e51987c221c7bb60c9b6f2874d54ce116` · beide Game/UI-Pins `4957f2de14a10a8a49c74bc18d77e3904e5375bf`. Dokumentation 07.12.2026.

**Offene Prüfpunkte** · Vollständiges Register STU-F01–24 in Novacore Studio / Bugs & Regressionen. 24 für diese Note relevante Befunde. Keine pauschale Behauptung, dass alle Risiken bereits in der App reproduziert wurden.

| ID | Priorität | Art | Thema |
| --- | --- | --- | --- |
| STU-F01 | P0 | belegter CI-Abbruch | Native Startup im Construction-Test |
| STU-F02 | P0 | belegte Revisionsdifferenz | Main/Pinned Studio Schema-Parität |
| STU-F03 | P0 | Codebefund / Datenverlust-Risiko | Dirty Grip nicht im Close-Vertrag |
| STU-F04 | P0 | Codebefund / Konfliktrisiko | Save ohne externe Revisionsprüfung |
| STU-F05 | P0 | Vertragsgrenze | Playtest Admission unvollständig |
| STU-F06 | P0 | Lifecycle-Risiko | SDL Process Lifetime |
| STU-F07 | P0 | Codebefund / Performance-Risiko | Synchrone Preview Imports |
| STU-F08 | P1 | Architekturgrenze | EditorApplication bündelt Verantwortlichkeiten |
| STU-F09 | P1 | Architekturgrenze | Öffentlich veränderbarer EditorSession |
| STU-F10 | P1 | Architekturgrenze | Undo/Redo nur World Object Deltas |
| STU-F11 | P1 | Kapazitätsrisiko | History-Limit nach Count |
| STU-F12 | P1 | Codebefund / Recovery | Event Queue Overflow |
| STU-F13 | P1 | Validierungslücke | Docking, Layout und DPI |
| STU-F14 | P1 | Codebefund / Performance-Risiko | UI-Texture Upload QueueWaitIdle |
| STU-F15 | P1 | Architekturgrenze | Ein zentraler Viewport |
| STU-F16 | P1 | Codebefund / Stale Preview | Preview ID ohne vollständige Content Revision |
| STU-F17 | P1 | Codebefund / Skalierung | WorldMeshResources Refresh im Frame |
| STU-F18 | P1 | Capability-Lücke | Content Browser noch kein kompletter Content Manager |
| STU-F19 | P1 | Codebefund / Performance-Risiko | CPU Skinning im Character Preview |
| STU-F20 | P1 | Capability-Lücke | Working Pose nicht persistente Rig-/Clip-Bearbeitung |
| STU-F21 | P1 | Consumer-Lücke | Grip-Profile nicht durchgehend im Game konsumiert |
| STU-F22 | P1 | Messlücke | Diagnostics nur Teil-Profiler |
| STU-F23 | P2 | Capability-Lücke | Weitere Authoring-Workspaces fehlen |
| STU-F24 | P2 | Architekturgrenze | Build-time Project Adapter Injection |

---

### STU-F01 · Native Startup im Construction-Test

**P0** · belegter CI-Abbruch · offen

**Beobachtung / Auswirkung:** Job 145109749214 vom 04.12.: sechs vorherige Schritte beendeten erfolgreich; bei Construction meldet SDL x11 not available und der Prozess endet vor Readiness. Workspace Roundtrip wurde nicht erreicht. Das ist kein nachgewiesener Wall-/Room-Algorithmusfehler.

**Reproduktion / Prüfschritt:** Exakten Native Runner am Game-/Engine-Pin mit Xvfb und lavapipe reproduzieren; Display, Xauthority, SDL-Driver, Vulkan ICD, Start-/Exit und Timeout getrennt erfassen.

**Lösungsvorschlag:** Ursache eingrenzen und minimal beheben. Alle acht Suites mit gleicher strikter Readiness ausführen; kein Null-Renderer und kein verdeckter Skip.

**Regression:** STU-T01–03.

↳ [STU · P0 · STU-00 · STU-P01b · SDL-/X11-Startup-Abbruch des nativen Construction-Gates diagnostizieren](../tasks/STU.md#stu-a1b082a7)
STU-T01–03: reproduzierbarer grüner vollständiger Native-Lauf; kein Beweis eines Wall-/Room-Algorithmusfehlers aus dem bisherigen Abbruch.

↳ [STU · P1 · Launcher, Focus und Workspace-Wechsel regressionsprüfen](../tasks/BASE.md#stu-fbce8b99)
Native CI 04.12.: sechs vorherige Schritte bestanden, Construction x11 not available vor Readiness, Workspace nicht erreicht. Fehler isolieren und alle acht Suites ohne Null-Fallback ausführen.

↳ [STU · P0 · WLD-12 · WLD-P10c · World Studio-to-Game-to-Server Roundtrip und Owner-Abnahme durchführen](../tasks/WLD.md#stu-f389b34c)
WLD World Roundtrip: Native Construction aktuell Startup x11 not available; sechs vorherige Schritte bestanden, Workspace nicht erreicht. Kein Construction-Algorithmusfehler belegt.

---

### STU-F02 · Main/Pinned Studio Schema-Parität

**P0** · belegte Revisionsdifferenz · offen

**Beobachtung / Auswirkung:** Engine Main unterstützt Schema 4 / optionalen Mesh blocksMovement Override; Game/UI-Pin nur Schema 1–3. Main StudioPanels und EditorSession unterscheiden sich; StudioDrawData identisch; Character-Probe fordert auf Main indexedDraws.

**Reproduktion / Prüfschritt:** Dateien an beiden SHAs vergleichen, Schema-3 und Schema-4 Working Copy am tatsächlich gepinnten Consumer öffnen und check-map/Collision prüfen.

**Lösungsvorschlag:** Capability Preflight, WLD-01 und #128-Gates verwenden; kein stiller Pinwechsel, kein falsches Supported/Active.

**Regression:** STU-T04–05.

↳ [STU · P0 · STU-00 · STU-P01c · Studio Capability- und Revisions-Preflight vor Authoring ergänzen](../tasks/STU.md#stu-1d0b022a)
STU-T04–05: inkompatibler Consumer sichtbar abgelehnt; kein automatischer Repin.

↳ [ENG · P0 · WLD-01 · WLD-P02a · World-Schema- und Consumer-Capabilities explizit verhandeln](../../engine/tasks/WLD.md#eng-8a00365f)
World schema capability in Studio Preflight für Main/Pinned Game/Editor explizit anzeigen, unsupported edit blockieren.

↳ [NEM · P0 · WLD-01 · WLD-P02c · World-Schema-4-Consumer-Gate am tatsächlichen Game-/Studio-Pin durchführen](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/WLD.md#nem-743e66c1)
Schema-4 Gate auch als geladene World/GameplayManifest Identity im tatsächlichen Playtest melden, kein stiller Pinwechsel.

↳ [STU · P0 · #128 Mesh-Box-Kollision am Kandidaten prüfen](../tasks/BASE.md#stu-a7d8fd76)
Engine Main Schema 4 vs. gepinnter Game Schema 3 sichtbar prüfen; Preview Inspector allein gilt nicht als KCC-Nachweis.

---

### STU-F03 · Dirty Grip nicht im Close-Vertrag

**P0** · Codebefund / Datenverlust-Risiko · offen

**Beobachtung / Auswirkung:** NativeServices::mayClose prüft editor.dirty, CharacterGripInspector hält dirty_ separat. discover() setzt dirty_ bei Katalogrevision zurück. Ungespeicherte Grip-Änderung kann bei sauberer Map verloren gehen. Kein interaktiver Repro.

**Reproduktion / Prüfschritt:** Map clean, Grip offset verändern, Editor schließen; Katalogwechsel und Save-Fehler testen; Prüfsumme der Ausgangsdatei und Working State vergleichen.

**Lösungsvorschlag:** Zentraler Dirty Document Manager mit Save/Discard/Cancel, sichere Working Pose als transient kennzeichnen; kein stilles Verwerfen.

**Regression:** STU-T06,08–09,26–27.

↳ [STU · P0 · STU-01 · STU-P02a · Projektweiten Dirty State für Map, Grip und weitere Dokumente absichern](../tasks/STU.md#stu-5174cdbe)
STU-T06, T08–09, T26–27: Dirty Grip bleibt erhalten bis bestätigtem Save/Discard; Source-Konflikt über WLD-10.

↳ [STU · P1 · STU-02 · STU-P02e · Gemeinsamen EditorDocumentManager und stabile Document-Identitäten bereitstellen](../tasks/STU.md#stu-dc5f94ce)
STU-T06, T10, T14, T26–27: gemeinsames Dokument, mehrere Views, keine unabhängigen widersprüchlichen Kopien.

↳ [STU · P0 · #128 Grip-Offsets am Kandidaten prüfen](../tasks/BASE.md#stu-d356f998)
Grip Dirty State bei sauberer Map, Close/Open, Catalog Revision und Save Failure prüfen; keine unbemerkte Verwerfung. Tatsächlicher ANM Game-Consumer separat.

---

### STU-F04 · Save ohne externe Revisionsprüfung

**P0** · Codebefund / Konfliktrisiko · offen

**Beobachtung / Auswirkung:** WorldFile.cpp schreibt temporäres sibling staging dir und Rename; kein Vergleich mit externer aktueller Source-Revision. Staging schützt nicht vor parallelem vollständigem Überschreiben.

**Reproduktion / Prüfschritt:** Laden, Datei extern ändern, lokal bearbeiten, Save; alte und neue Source Bytes, Konflikt und Cancel prüfen.

**Lösungsvorschlag:** Kanonische WLD-10d-Aufgabe für Byte History/Source Revision/Recovery wiederverwenden; gemeinsamer SaveCoordinator und Save Copy/Reload/Conflict, kein stilles Merge.

**Regression:** STU-T07–09.

↳ [STU · P0 · WLD-10 · WLD-P03d · Byte-bounded Editor History, sichere Source Revision und Recovery ergänzen](../tasks/WLD.md#stu-1b36d65b)
Kanonischer Save-/History-/Recovery-Owner; byte budget, external SourceRevision und SaveConflict auch für Grip/weitere Document Types als gemeinsamer Service.

↳ [STU · P1 · STU-02 · STU-P02f · Typisierte Editor Commands und generische Transaktionen entwickeln](../tasks/STU.md#stu-cbb189ab)
STU-T07–13, T27–31: transaktionale Änderungen, vollständiges Rollback; bestehende World History bleibt kompatibel.

↳ [STU · P1 · STU-11 · STU-P10b · Versionierten Project Service und explizite Pfad-/Build-Kontexte entwickeln](../tasks/STU.md#stu-c55645ae)
STU-T04–09, T14, T36: reproduzierbarer isolierter Projektkontext ohne automatische Pin- oder Source-Änderung.

---

### STU-F05 · Playtest Admission unvollständig

**P0** · Vertragsgrenze · offen

**Beobachtung / Auswirkung:** preparePlaytest validiert dirty, Pfade und reguläre Dateien; nicht das vollständige Asset-/Gameplay-Manifest oder tatsächlich geladene Revision.

**Reproduktion / Prüfschritt:** Stale build, fehlende Assets, falsches Schema und abweichenden World Hash gegen tatsächlichen Game-Start prüfen.

**Lösungsvorschlag:** WLD-/SRV-Validation + versionierte PlaytestSession + vom Spiel bestätigte Readiness/Manifest Identity; Preview Snapshot ausdrücklich validieren.

**Regression:** STU-T04–05,34–35.

↳ [NEM · P0 · STU-11 · STU-P02g · Game Playtest Admission mit Build-/World-/Manifest-Handshake absichern](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/STU.md#nem-9704e6a4)
STU-T04–05, T34–35: Start einer gültigen Datei allein reicht nicht; echte geladene Revision wird belegt.

↳ [STU · P1 · STU-11 · STU-P10a · Versionierte Playtest Sessions und Preview-Snapshot Consumer organisieren](../tasks/STU.md#stu-aea6faca)
STU-T05, T34–36: externer stabiler Playtest vor allgemeinem Embedded PIE.

↳ [NEM · P0 · WLD-01 · WLD-P02d · Lokalen Playtest als abgestufte World-Validation organisieren](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/WLD.md#nem-5194d91a)
Abgestufte World Validation mit actual Game readiness/loaded revision verbinden; save/existence nicht allein playable.

↳ [STU · P0 · WLD-10 · WLD-P10a · Abgestufte World Validation und Preview Snapshot Playtest bereitstellen](../tasks/WLD.md#stu-1bc03887)
Preview Snapshot als validierte immutable Playtest Revision mit Build/Manifest handshake, kein normales Source Save nötig und kein versteckter overwrite.

---

### STU-F06 · SDL Process Lifetime

**P0** · Lifecycle-Risiko · offen

**Beobachtung / Auswirkung:** NativeServices::~NativeServices zerstört SDL_Process-Objekt, kein ausdrücklicher Stop/Detach-Vertrag. SDL_DestroyProcess beendet laut SDL-Doku nicht den Prozess. Kein tatsächlicher orphaned Prozess nachgewiesen.

**Reproduktion / Prüfschritt:** Child läuft, Editor close/stop/detach, Crash/Timeout und Mehrprozess-Test; eigene Prozess-IDs und Exit Reason protokollieren.

**Lösungsvorschlag:** Explizite Process Ownership/Stop/Detach/Confirm; begrenzte Logs, Graceful Shutdown und Cleanup nur eigener Prozesse.

**Regression:** STU-T34–35.

↳ [STU · P0 · STU-01 · STU-P02c · Expliziten Stop-/Detach- und Exit-Vertrag für externe Playtests entwickeln](../tasks/STU.md#stu-805d50cc)
STU-T34: nachvollziehbarer Prozesszustand, kein unbeabsichtigter orphaned Prozess; bewusstes Detach bleibt erlaubt.

↳ [NEM · P1 · STU-11 · STU-P09c · Mehrprozess-Playtest mit isolierten Profiles und echten Match-Identitäten bereitstellen](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/STU.md#nem-9e4fa61b)
STU-T34–35: echte Prozessgruppen und gemeinsame Manifest-Identitäten, keine zweite Netzwerkruntime.

↳ [STU · P1 · STU-11 · STU-P10a · Versionierte Playtest Sessions und Preview-Snapshot Consumer organisieren](../tasks/STU.md#stu-aea6faca)
STU-T05, T34–36: externer stabiler Playtest vor allgemeinem Embedded PIE.

---

### STU-F07 · Synchrone Preview Imports

**P0** · Codebefund / Performance-Risiko · offen

**Beobachtung / Auswirkung:** AssetPreview::open, CharacterPreview::open, WorldMeshResources::ensure importieren im Aufrufer; CPU-Validierung/GPU-Registrierung im Editorpfad. Konkrete Hitches nicht neu gemessen.

**Reproduktion / Prüfschritt:** Großes Mesh auswählen und A→B→A wechseln; Cold/Warm Import, UI latency, stale result und cancel erfassen.

**Lösungsvorschlag:** CORE Jobs / AST Leases / RND Upload für cancellable Candidate Requests, nur aktuelle Revision veröffentlichen; letzte gültige Preview erhalten.

**Regression:** STU-T22–25.

↳ [STU · P1 · STU-04 · STU-P04c · Cancellable Preview Request Service über AST und CORE aufbauen](../tasks/STU.md#stu-30e0c0f1)
STU-T22–24: UI bleibt bedienbar, stale Results ersetzen nie die gültige Preview.

↳ [STU · P1 · STU-04 · STU-P04d · Preview-Session- und Asset-Revision-Lifetime vereinheitlichen](../tasks/STU.md#stu-1732e40b)
STU-T22–24, T27: richtige Revision, keine verwaisten Handles oder unerwarteten Working-State-Verluste.

↳ [STU · P1 · STU-05 · STU-P04h · WorldMeshResources auf revisionsbasierte Dirty- und Dependency-Deltas umstellen](../tasks/STU.md#stu-bb7db904)
STU-T22–25: gültige Resource Counts und messbarer Warm-Path ohne redundanten Import.

↳ [STU · P1 · AST-09 · Content Import Wizard und transaktionalen Reimport integrieren](../tasks/AST.md#stu-c12af618)
Import Wizard nutzt gemeinsamen Preview Request/CORE Job Scope und typed Document Commit; stale/cancel result nicht veröffentlichen.

---

### STU-F08 · EditorApplication bündelt Verantwortlichkeiten

**P1** · Architekturgrenze · offen

**Beobachtung / Auswirkung:** 379 physische Zeilen; run() koordiniert Platform Poll, File Dialogs, UI, Input, Resources, Frame Submission, Readiness und Probes. Kein allgemeiner Editor Service Lifecycle.

**Reproduktion / Prüfschritt:** Bestehende Loop-Phasen und Dependency Ownership inventarisieren, Exit/Failure je Phase injizieren.

**Lösungsvorschlag:** Kleine Service-Extraktionen; CLI und bestehende Tests erhalten; CORE Service Registry, Thread-/Shutdown-Verträge verwenden.

**Regression:** STU-T14,24,34,36.

↳ [STU · P1 · STU-02 · STU-P02d · EditorApplication in Lifecycle und spezialisierte Services extrahieren](../tasks/STU.md#stu-eacf4150)
STU-T14, T24, T34, T36: kleiner koordinierender Loop ohne konkurrierenden Engine Core.

---

### STU-F09 · Öffentlich veränderbarer EditorSession

**P1** · Architekturgrenze · offen

**Beobachtung / Auswirkung:** WorldDoc, Paths, Selection, Tool State, History und Revision in öffentlichem Struct; heterogene Workspaces können State ohne gemeinsamen Command ändern.

**Reproduktion / Prüfschritt:** World/Grip/Preview gleichzeitig bearbeiten; alle Mutationspfade, erwartete Revision und Undo-Verhalten prüfen.

**Lösungsvorschlag:** DocumentManager, stable IDs, typed Property/Command APIs; View/Document/Preview-State trennen.

**Regression:** STU-T06,10,12–14.

↳ [STU · P1 · STU-02 · STU-P02e · Gemeinsamen EditorDocumentManager und stabile Document-Identitäten bereitstellen](../tasks/STU.md#stu-dc5f94ce)
STU-T06, T10, T14, T26–27: gemeinsames Dokument, mehrere Views, keine unabhängigen widersprüchlichen Kopien.

↳ [STU · P1 · STU-02 · STU-P02f · Typisierte Editor Commands und generische Transaktionen entwickeln](../tasks/STU.md#stu-cbb189ab)
STU-T07–13, T27–31: transaktionale Änderungen, vollständiges Rollback; bestehende World History bleibt kompatibel.

↳ [STU · P1 · STU-03 · STU-P03d · Typisierten Property Editor an CORE Reflection und Document Commands anbinden](../tasks/STU.md#stu-4445964b)
STU-T12–13, T29–31: validierte Property erreicht tatsächliches Document/Runtime-Schema, keine freie Autoritätsmutation.

---

### STU-F10 · Undo/Redo nur World Object Deltas

**P1** · Architekturgrenze · offen

**Beobachtung / Auswirkung:** World History speichert ObjectDelta, Selection, Schema/Revision; Grip Save/Revert und Working Pose separat, keine allgemeine Asset-Transaction.

**Reproduktion / Prüfschritt:** Gizmo/Slider/Graph/Grip bearbeiten, cancel, undo/redo und save/reopen mit mehreren Docs vergleichen.

**Lösungsvorschlag:** Generische EditorTransaction Begin/Preview/Validate/Commit/Cancel; Fachadapter und vorhandene World-History erhalten.

**Regression:** STU-T10–13,26–31.

↳ [STU · P1 · STU-02 · STU-P02f · Typisierte Editor Commands und generische Transaktionen entwickeln](../tasks/STU.md#stu-cbb189ab)
STU-T07–13, T27–31: transaktionale Änderungen, vollständiges Rollback; bestehende World History bleibt kompatibel.

↳ [STU · P1 · World: geordnete Multi-Selection mit Gruppen-Undo](../tasks/BASE.md#stu-abaf3bf8)
Geordnete Multi-Selection über gemeinsame EditorTransaction; Mixed Values und compatible property schema, atomarer Undo/Cancel bei ungültiger Teiloperation.

↳ [STU · P0 · WLD-10 · WLD-P03d · Byte-bounded Editor History, sichere Source Revision und Recovery ergänzen](../tasks/WLD.md#stu-1b36d65b)
Kanonischer Save-/History-/Recovery-Owner; byte budget, external SourceRevision und SaveConflict auch für Grip/weitere Document Types als gemeinsamer Service.

↳ [STU · P1 · ANM-10 · ANM-P10b · Persistente Pose Library, Clip Timeline und Sync-/Event-Marker authoren](../tasks/ANM.md#stu-068e3554)
Persistente ANM Pose/Clip/Sync-Marker über gemeinsame TimelineCanvas und DocumentTransactions; imported data immutable, working pose transient.

---

### STU-F11 · History-Limit nach Count

**P1** · Kapazitätsrisiko · offen

**Beobachtung / Auswirkung:** EditorSession::historyLimit=128; umfangreiche Multi-Object Edits können stark unterschiedliche Payload-Größen besitzen.

**Reproduktion / Prüfschritt:** Sehr große Gruppenänderung und 128 kleine Edits, Memory high-water, redo branch und failure prüfen.

**Lösungsvorschlag:** WLD-10 Bytebudget und atomic Edit policy auf gemeinsame Document History ausweiten; keine unbemerkte Teiltransaktion.

**Regression:** STU-T11.

↳ [STU · P0 · WLD-10 · WLD-P03d · Byte-bounded Editor History, sichere Source Revision und Recovery ergänzen](../tasks/WLD.md#stu-1b36d65b)
Kanonischer Save-/History-/Recovery-Owner; byte budget, external SourceRevision und SaveConflict auch für Grip/weitere Document Types als gemeinsamer Service.

↳ [STU · P1 · STU-02 · STU-P02f · Typisierte Editor Commands und generische Transaktionen entwickeln](../tasks/STU.md#stu-cbb189ab)
STU-T07–13, T27–31: transaktionale Änderungen, vollständiges Rollback; bestehende World History bleibt kompatibel.

---

### STU-F12 · Event Queue Overflow

**P1** · Codebefund / Recovery · offen

**Beobachtung / Auswirkung:** 2048 ausstehende Events; Mouse Motion Coalescing, kopierter Text. drain() false bei Overflow, StudioUi::build bricht ab. Engine-Queue wird nicht gefiltert.

**Reproduktion / Prüfschritt:** Synthetic event burst, text, held buttons, focus loss, modal, relative capture und Cancel testen.

**Lösungsvorschlag:** Gesture cancel, resync held state, sichere Text/Release-Policy und frischer Gesture Begin; Diagnose statt blindem Weitereditieren.

**Regression:** STU-T14–16.

↳ [STU · P0 · STU-01 · STU-P03a · Input Queue Overflow und Gesture Recovery sicher behandeln](../tasks/STU.md#stu-7ed621df)
STU-T14–16: keine ungewollte Mutation, kein stuck capture, geeigneter Recovery statt Session-Abbruch.

↳ [STU · P1 · Launcher, Focus und Workspace-Wechsel regressionsprüfen](../tasks/BASE.md#stu-fbce8b99)
Native CI 04.12.: sechs vorherige Schritte bestanden, Construction x11 not available vor Readiness, Workspace nicht erreicht. Fehler isolieren und alle acht Suites ohne Null-Fallback ausführen.

---

### STU-F13 · Docking, Layout und DPI

**P1** · Validierungslücke · offen

**Beobachtung / Auswirkung:** Eigene Dockspace IDs/KeepAlive, explizite ini, logische/pixel sizes; Theme 16 px und feste Style-Werte. Kein vollständiger dynamischer Font/Style Monitorwechsel-Nachweis.

**Reproduktion / Prüfschritt:** 960×540, 1280×800, 1920×1080, Ultrawide/4K und 100/125/150/200% DPI, Resize, Monitorwechsel, alte/defekte ini prüfen.

**Lösungsvorschlag:** Versionierte persönliche Layout Profiles, central DPI/coordinate contract, font atlas revision; Owner-/HiDPI-Gate 43 bleibt kanonisch.

**Regression:** STU-T17–19.

↳ [STU · P1 · STU-03 · STU-P03e · Versionierte persönliche Docking- und Layout-Profile entwickeln](../tasks/STU.md#stu-71acc880)
STU-T17–19: persönliche Layouts bleiben nutzbar und ändern keinen Gameplay-Fingerprint.

↳ [STU · P1 · STU-03 · STU-P03f · DPI-, Font- und Coordinate-Contracts für Studio absichern](../tasks/STU.md#stu-826499dc)
STU-T17–19: lesbarer, korrekt bedienbarer Editor; numerische Scissor-Tests ersetzen kein HiDPI-Hardware-Gate.

↳ [STU · P0 · Native Owner-/HiDPI-Abnahme durchführen](../tasks/BASE.md#stu-01348655)
Physisches Owner-/HiDPI-Gate 960×540 bis 4K, 100/125/150/200%, Fokus, Drag, Dock, Font und tatsächliches Picking; historische native Software-Vulkan-Evidenz getrennt.

↳ [STU · P1 · Launcher, Focus und Workspace-Wechsel regressionsprüfen](../tasks/BASE.md#stu-fbce8b99)
Native CI 04.12.: sechs vorherige Schritte bestanden, Construction x11 not available vor Readiness, Workspace nicht erreicht. Fehler isolieren und alle acht Suites ohne Null-Fallback ausführen.

---

### STU-F14 · UI-Texture Upload QueueWaitIdle

**P1** · Codebefund / Performance-Risiko · offen

**Beobachtung / Auswirkung:** VulkanUiRenderer::upload erzeugt staging/command buffer und wartet auf vkQueueWaitIdle. 256 descriptors, per-slot retention und buffers vorhanden. Kein gemessener Studio-Hitch.

**Reproduktion / Prüfschritt:** Cold Font/Thumbnail/Preview Upload und warm unchanged frame messen, Texture churn, resize und fence lifetime stressen.

**Lösungsvorschlag:** RND-02 Upload Scheduler und bounded descriptor/texture budgets nutzen; kein zweiter GPU-Uploader.

**Regression:** STU-T20–21,24.

↳ [ENG · P1 · STU-03 · STU-P04a · Vulkan UI-Texturen an gemeinsamen RND Upload Scheduler anbinden](../../engine/tasks/STU.md#eng-aab411d4)
STU-T21, T24: kein ungeplanter QueueWaitIdle im vereinbarten Warm Path; RND bleibt GPU-Owner.

↳ [ENG · P1 · STU-03 · STU-P03g · UI Texture Handles und Draw-Packet-Budgets für echte Preview-Ressourcen erweitern](../../engine/tasks/STU.md#eng-ed2e9def)
STU-T20–21, T24, T32: gemeinsame UI API ohne Vulkan-Typen in Studio/Game.

↳ [ENG · P0 · RND-02 · Mesh- und Textur-Uploads asynchron batchen](../../engine/tasks/RND.md#eng-484037e2)
VulkanUiRenderer::upload als spezifischen UI-Consumer des gemeinsamen Schedulers migrieren: vkQueueWaitIdle im vereinbarten Warm Path eliminieren, cold/warm separat messen.

↳ [ENG · P0 · RND-01 · GPU-Allokation, Speicherbudget und Retirement vereinheitlichen](../../engine/tasks/RND.md#eng-7a184f4b)
UI Texture und Offscreen RenderTarget Leases bis tatsächlicher Slot-Fence; Descriptor-/Texture-/VRAM-Budget getrennt erfassen.

---

### STU-F15 · Ein zentraler Viewport

**P1** · Architekturgrenze · offen

**Beobachtung / Auswirkung:** EditorApplication wählt einen RenderFrameInfo für aktiven Workspace; AssetPreview camera berücksichtigt Position der zentralen Dockregion, keine allgemeine unabhängige Multi-target Preview.

**Reproduktion / Prüfschritt:** World/Asset/Character view mit resize und shown revision; einzelnes offscreen target gegen Referenz vergleichen.

**Lösungsvorschlag:** RND RenderTarget API + Studio ViewportService; zunächst ein unabhängiges Asset Preview, später 2/4 views budgetiert evaluieren.

**Regression:** STU-T17–18,20–24.

↳ [ENG · P1 · STU-04 · STU-P04b · Backendneutrale Offscreen Preview Render Targets als RND-Consumer bereitstellen](../../engine/tasks/STU.md#eng-04ea9a16)
STU-T20–24, T32: ein echter unabhängiger Preview Target ohne eigenen Vulkan-Renderer.

↳ [STU · P1 · STU-04 · STU-P04e · Viewport Service mit unabhängiger Camera und gültiger Input-Revision integrieren](../tasks/STU.md#stu-c35f0efd)
STU-T17–18, T22–24: unabhängige Preview mit exakter Input-Zuordnung.

↳ [STU · P2 · STU-04 · STU-P04g · Mehrere Viewports und Dirty Rendering als begrenzten Pilot evaluieren](../tasks/STU.md#stu-93f3fe4f)
STU-T24, T36: messbarer Nutzen und budgetierte Viewports; keine Produktivzusage vor Benchmark.

---

### STU-F16 · Preview ID ohne vollständige Content Revision

**P1** · Codebefund / Stale Preview · offen

**Beobachtung / Auswirkung:** AssetPreview open gleicher ID early return; CharacterPreview resume gleicher ID mit poseReady. Reimport derselben ID kann alte Preview behalten.

**Reproduktion / Prüfschritt:** Asset unveränderte ID mit neuer Revision, in-flight Import, suspend/resume, close und device recreate prüfen.

**Lösungsvorschlag:** Asset GUID/ContentRevision + Request/PreviewSession/DocumentRevision, Lease und Cancellation; keine alte Publication.

**Regression:** STU-T22–24.

↳ [STU · P1 · STU-04 · STU-P04d · Preview-Session- und Asset-Revision-Lifetime vereinheitlichen](../tasks/STU.md#stu-1732e40b)
STU-T22–24, T27: richtige Revision, keine verwaisten Handles oder unerwarteten Working-State-Verluste.

↳ [STU · P1 · STU-04 · STU-P04c · Cancellable Preview Request Service über AST und CORE aufbauen](../tasks/STU.md#stu-30e0c0f1)
STU-T22–24: UI bleibt bedienbar, stale Results ersetzen nie die gültige Preview.

↳ [ENG · P1 · AST-07 · Transaktionalen Reimport und Hot Reload mit Revision Swap entwickeln](../../engine/tasks/AST.md#eng-b3510e93)
Cancellable Reimport/Preview A→B→A und same GUID/new revision; Kandidat erst nach CPU/GPU-Validation publizieren.

---

### STU-F17 · WorldMeshResources Refresh im Frame

**P1** · Codebefund / Skalierung · offen

**Beobachtung / Auswirkung:** refresh scannt World Objects, bildet wanted keys und ensure kann importieren; maximal 256 distinct resource keys. Material-/Tiling-Varianten können extra Ressourcen erzeugen.

**Reproduktion / Prüfschritt:** Unveränderte World, Transform-only edit, texture edit, placement, delete und undo bei 17/100/1000/10000 Objekten profilieren.

**Lösungsvorschlag:** Dirty Dependency Deltas, AST shared Geometry und Lease, RND persistent Render Scene; vollständiger Refresh als Referenz.

**Regression:** STU-T22–25.

↳ [STU · P1 · STU-05 · STU-P04h · WorldMeshResources auf revisionsbasierte Dirty- und Dependency-Deltas umstellen](../tasks/STU.md#stu-bb7db904)
STU-T22–25: gültige Resource Counts und messbarer Warm-Path ohne redundanten Import.

↳ [ENG · P0 · AST-02 · AST-P03 · Shared Geometry ohne Material-/Tiling-Kopien](../../engine/tasks/AST.md#eng-aff4cbc1)
Studio Surface/Tiling-Varianten und Mesh Resource Keys auf shared geometry/material handles migrieren; tatsächliche Geometry copies messen.

↳ [ENG · P1 · WLD-07 · WLD-P07a · World-Instance-Extraction an persistente RND Scene anbinden](../../engine/tasks/WLD.md#eng-32dc42eb)
Editor Dirty Object/Dependency Delta an WLD Render Extraction anbinden; keine full scene rebuild bei unveränderter World.

---

### STU-F18 · Content Browser noch kein kompletter Content Manager

**P1** · Capability-Lücke · offen

**Beobachtung / Auswirkung:** Manifest-View mit Suche, Tags, Folder, Dependency-Inspection, 40px Thumbnails und statischen Previews. Kein vollständiger Import/Reimport/Cook/Move-Workflow.

**Reproduktion / Prüfschritt:** Neues gültiges Asset importieren, reimport gleiche GUID, dependency move, missing asset und cook status prüfen.

**Lösungsvorschlag:** AST-09 Wizard/Inspector als Owner; gemeinsame Actions, Job Progress und Provenance/Dependency/Revision-Status statt Zweitregistry.

**Regression:** STU-T22–25.

↳ [STU · P1 · STU-05 · STU-P04i · Content Manager Actions und Asset-Status an AST-Workflow anbinden](../tasks/STU.md#stu-a7ac7e28)
STU-T22–25, T36: Status ist echte Asset-Revision und tatsächliches Job-Ergebnis.

↳ [STU · P1 · AST-09 · Content Import Wizard und transaktionalen Reimport integrieren](../tasks/AST.md#stu-c12af618)
Import Wizard nutzt gemeinsamen Preview Request/CORE Job Scope und typed Document Commit; stale/cancel result nicht veröffentlichen.

↳ [STU · P1 · AST-09 · Asset Inspector, Dependency Viewer und Thumbnail-Cache ausbauen](../tasks/AST.md#stu-7e7de28b)
Vorhandener Asset Inspector/Thumbnail Cache verwendet STU Component Library, echte Job-/Revision-/Dependency-Status und bounded cache; filter/clipper erhalten.

---

### STU-F19 · CPU Skinning im Character Preview

**P1** · Codebefund / Performance-Risiko · offen

**Beobachtung / Auswirkung:** CharacterPreview nutzt skinGltfMesh und dynamic vertex updates; genau ein importierter Skin. Game hat gemeinsamen GPU-Palette-Pfad, Editor nutzt ihn noch nicht allgemein.

**Reproduktion / Prüfschritt:** Bind pose, scrub, playback, drag und suspend/resume CPU vs. GPU unter identischen Asset-/Pose-Revisionsdaten vergleichen.

**Lösungsvorschlag:** ANM PoseRevision/Palette und RND-06 verwenden; CPU als Referenz/Fallback; Single-Skin-Limit explizit anzeigen.

**Regression:** STU-T24,27–28,36.

↳ [STU · P1 · STU-07 · STU-P06c · Character Preview auf gemeinsame GPU-Palette und CPU-Referenz integrieren](../tasks/STU.md#stu-3b66a4d5)
STU-T24, T27–28, T36: echter gemeinsamer Skinning Consumer, CPU-Referenz bleibt erhalten.

↳ [ENG · P1 · ANM-08 · ANM-P08a · Skinned PoseRevision, Palette Mapping und GPU-Fallback-Consumer härten](../../engine/tasks/ANM.md#eng-40870f5e)
Studio Character Preview nutzt gleiche Palette Mapping/PoseRevision, CPU skinGltfMesh als numerische Referenz; verify suspend/resume and vertex update.

↳ [STU · P1 · ANM-10 · ANM-P10e · Gemeinsame Pose-, Skinning- und IK-Diagnostics im Character Workspace](../tasks/ANM.md#stu-8a2346e1)
Pose-/IK-/Skinning-Metriken aus tatsächlicher Preview- und Game-Revision; CPU/GPU-Fallback getrennt messen.

---

### STU-F20 · Working Pose nicht persistente Rig-/Clip-Bearbeitung

**P1** · Capability-Lücke · offen

**Beobachtung / Auswirkung:** Joint Drag ändert Working Pose lokale Translation, imported rig/clip bleibt immutable. Timeline zeigt tatsächliche Tracks/Keys, kein vollständiger persistenter Keyframe-/Constraint-Vertrag.

**Reproduktion / Prüfschritt:** Joint drag, cancel, bind reset, clip switch, save/reopen und explicit persistent authored asset unterscheiden.

**Lösungsvorschlag:** ANM Rig/Pose/Clip-Schemas + gemeinsame Document/Timeline/Graph-Transaktionen, nie importierte Source still verändern.

**Regression:** STU-T10,27–28.

↳ [STU · P1 · STU-08 · STU-P07b · Gemeinsame Timeline- und Track-Editor-Komponenten entwickeln](../tasks/STU.md#stu-890f43f9)
STU-T10, T27–28: echte persistente Timeline über ANM-Schema; kein direkter Source-Clip-Overwrite.

↳ [STU · P1 · STU-08 · STU-P07a · Wiederverwendbaren typisierten Studio Graph Canvas entwickeln](../tasks/STU.md#stu-c3d984be)
STU-T28–31, T36: UI ist Authoring und Debugging, keine zweite Graph Runtime.

↳ [STU · P1 · ANM-10 · ANM-P10a · Character Rig Designer mit semantischen Joints und Constraints erweitern](../tasks/ANM.md#stu-b0b70845)
Rig Designer verwendet gemeinsames Character/Rig Document, typisierte Constraint-Properties und Runtime Preview; keine zweite IK-Lösung.

↳ [STU · P1 · ANM-10 · ANM-P10b · Persistente Pose Library, Clip Timeline und Sync-/Event-Marker authoren](../tasks/ANM.md#stu-068e3554)
Persistente ANM Pose/Clip/Sync-Marker über gemeinsame TimelineCanvas und DocumentTransactions; imported data immutable, working pose transient.

---

### STU-F21 · Grip-Profile nicht durchgehend im Game konsumiert

**P1** · Consumer-Lücke · offen

**Beobachtung / Auswirkung:** CharacterGrip sucht configs/characters/*.grip.json, handJoint/socket, marker, clip, offset und rotation, Save/Revert real; allgemeiner loadGripProfile-Consumer im Game nicht nachgewiesen.

**Reproduktion / Prüfschritt:** A1/Project Rig und passende Item Definition im Studio editieren, save/reopen, Game mit exakt gleicher Asset/Grip/pose revision vergleichen.

**Lösungsvorschlag:** ANM-07/10 und #128-Consumer-Gate wiederverwenden, gemeinsamer First-/Third-Person Preview und actual Game Consumer.

**Regression:** STU-T26–27,36.

↳ [STU · P1 · STU-07 · STU-P06b · First-/Third-Person Preview-Perspektiven auf gemeinsamen Rig- und Camera-Vertrag anbinden](../tasks/STU.md#stu-46c2d39c)
STU-T26–27, T36: tatsächlicher Studio-to-Nemisis-Rig-Roundtrip, keine Mock-Pose.

↳ [STU · P1 · STU-07 · STU-P06a · Character-Archetype-Assembly als gemeinsames Document und Editor Workflow integrieren](../tasks/STU.md#stu-4395fa67)
STU-T26, T31, T36: echtes zusammengesetztes Character-Archetype-Asset; kein zweiter Character Motor.

↳ [STU · P0 · #128 Grip-Offsets am Kandidaten prüfen](../tasks/BASE.md#stu-d356f998)
Grip Dirty State bei sauberer Map, Close/Open, Catalog Revision und Save Failure prüfen; keine unbemerkte Verwerfung. Tatsächlicher ANM Game-Consumer separat.

↳ [ENG · P1 · ANM-07 · ANM-P07a · GripProfile zu versioniertem Attachment-/Constraint-Asset erweitern](../../engine/tasks/ANM.md#eng-7f64a097)
Grip/Attachment Schema über registrierten persistenten Document-Type mit shared Dirty/Save/Undo und source revision authoren.

---

### STU-F22 · Diagnostics nur Teil-Profiler

**P1** · Messlücke · offen

**Beobachtung / Auswirkung:** 180 Frameintervalle, CPU/GPU, Resources, Project/Device. Chart misst aufeinanderfolgende Submissions im Diagnostics Workspace; kein kontinuierlicher gesamter Game-/Server-Trace.

**Reproduktion / Prüfschritt:** World/Character workload aufzeichnen, wechseln, Source und timestamp/validity vergleichen; Game/Server separat.

**Lösungsvorschlag:** CORE Trace-/Metrics-API, bounded history und source namespaces; Labs auf gemeinsamen Fixtures, keine fiktiven Werte.

**Regression:** STU-T25,35–36.

↳ [STU · P1 · STU-10 · STU-P09a · Workspace-unabhängigen Diagnostics Capture und Source-Identität integrieren](../tasks/STU.md#stu-fc29c453)
STU-T25, T36: echte vergleichbare traces mit Source Identity, keine Mock-Metriken.

↳ [STU · P1 · STU-10 · STU-P09b · Gemeinsamen Laboratory Fixture Runner und Trace-Navigation integrieren](../tasks/STU.md#stu-a2d46810)
STU-T31, T35–36: gemeinsame Laboratory Infrastruktur, Fachsimulationen bleiben kanonisch.

↳ [ENG · P1 · CORE-10 · CORE-P10b · Gemeinsame Trace-/Metrics-API und CPU Critical Path messen](../../engine/tasks/CORE.md#eng-1fb8628e)
Workspace-unabhängige bounded Metrics und traces mit Prozess/World/Frame/Tick/Revision/Device, unavailable statt erfundenem 0.

↳ [STU · P1 · CORE-10 · CORE-P10e · Memory Inspector, Job Timeline und System Graph in Diagnostics integrieren](../tasks/CORE.md#stu-5efcc7e3)
Memory/Job/System Graph Diagnostics beobachtet auch inaktive Workspaces, tatsächliche source/time validity erhalten.

---

### STU-F23 · Weitere Authoring-Workspaces fehlen

**P2** · Capability-Lücke · offen

**Beobachtung / Auswirkung:** Fünf tatsächliche Workspaces; geplante Labels Rigging & Item Attachment, First Person Editor, Third Person Presentation, Materials & Lighting, Gameplay Studio, UI & Menu Editor. Audio ebenfalls noch kein eigener Editor.

**Reproduktion / Prüfschritt:** Je gewünschtem Typ prüfen ob tatsächlicher Document/Cook/Runtime-Consumer existiert; nicht bloß Tab-Screenshot.

**Lösungsvorschlag:** Zuerst gemeinsame Components/Documents/Preview, danach parametric Material, ANM/GPL/AUD und RmlUi Consumer; optionale Graphs nur nach fachlicher Freigabe.

**Regression:** STU-T26–33,36.

↳ [STU · P1 · STU-09 · STU-P08a · Persistenten parameterbasierten Material-Instance-Editor integrieren](../tasks/STU.md#stu-ecd7e21b)
STU-T29, T36: gültiger persistenter Parameter erreicht tatsächlichen Shader; RND/AST besitzen Fachsystem.

↳ [STU · P2 · STU-09 · STU-P08c · Begrenzten Material-/Shader-Graph als Research-Consumer authoren](../tasks/STU.md#stu-965926c3)
STU-T29–30: evaluierter Slice ohne produktive Zusage eines universellen Graphs.

↳ [STU · P2 · STU-09 · STU-P08e · UI Document Preview und typed RML/RCSS Authoring als Game-Consumer entwickeln](../tasks/STU.md#stu-706e3e52)
STU-T32, T36: ein reales UI-Dokument in Studio und Game, getrennte UI Frameworks.

↳ [STU · P1 · STU-07 · STU-P06a · Character-Archetype-Assembly als gemeinsames Document und Editor Workflow integrieren](../tasks/STU.md#stu-4395fa67)
STU-T26, T31, T36: echtes zusammengesetztes Character-Archetype-Asset; kein zweiter Character Motor.

---

### STU-F24 · Build-time Project Adapter Injection

**P2** · Architekturgrenze · offen

**Beobachtung / Auswirkung:** Nemisis CMake fügt NysaEditorMap.cpp und Projektdefinition NOVACORE_EDITOR_PROJECT_MAP in novacore_world_editor ein. main ändert process cwd auf projectRoot; kein allgemeiner Extension/Project-Service-Vertrag.

**Reproduktion / Prüfschritt:** Standalone und Nemisis build, project switch, invalid capabilities, source paths und legacy map byte-roundtrip prüfen.

**Lösungsvorschlag:** Statisch registrierte Document/Importer/Preview/Validation/Playtest Provider und expliziter Project Manifest; dynamische Plugins später eval.

**Regression:** STU-T04–05,14,36.

↳ [STU · P1 · STU-11 · STU-P10b · Versionierten Project Service und explizite Pfad-/Build-Kontexte entwickeln](../tasks/STU.md#stu-c55645ae)
STU-T04–09, T14, T36: reproduzierbarer isolierter Projektkontext ohne automatische Pin- oder Source-Änderung.

↳ [STU · P1 · STU-11 · STU-P10c · Statisch registrierte Editor Extensions für Projekt- und Fachadapter entwickeln](../tasks/STU.md#stu-38610f2a)
STU-T04–05, T14, T36: Projektadapter modular, bestehende Source- und Consumer-Semantik erhalten.

↳ [STU · P1 · STU-11 · STU-P10d · Agent-freundliche CLI- und Validation-Schnittstellen aus gemeinsamen Services bereitstellen](../tasks/STU.md#stu-7f6e914f)
STU-T04, T07–08, T28–35: identische Validierung in CLI/UI, keine automatische Nexus- oder Git-Schreibaktion.

↳ [NEM · P0 · WLD-02 · WLD-P03c · Persistente Nysa-Record-IDs und Promotion-Referenzen absichern](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/WLD.md#nem-d2ab168c)
Nysa Record identity und byte-preserving no-edit roundtrip beim statischen ProjectMapFormat-Adapter erhalten.

### 🔗 Quellen und Keywords · STU

Fachanalyse 06.12.2026 · Engine `b1d639714f68d0d472e1cf8e9c56786522a390ef` · Game `2abcee7e51987c221c7bb60c9b6f2874d54ce116` · beide Game/UI-Pins `4957f2de14a10a8a49c74bc18d77e3904e5375bf`. Dokumentation 07.12.2026.

[`tools/world_editor/CMakeLists.txt`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/CMakeLists.txt) · [`tools/world_editor/app/EditorApplication.cpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/app/EditorApplication.cpp) · [`tools/world_editor/document/EditorSession.hpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/document/EditorSession.hpp) · [`tools/world_editor/document/WorldFile.cpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/document/WorldFile.cpp) · [`tools/world_editor/ui/studio/StudioUi.cpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/ui/studio/StudioUi.cpp) · [`tools/world_editor/ui/studio/StudioDrawData.cpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/ui/studio/StudioDrawData.cpp) · [`tools/world_editor/ui/studio/ImGui.cmake`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/ui/studio/ImGui.cmake) · [`tools/world_editor/workspaces/StudioWorkspace.hpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/workspaces/StudioWorkspace.hpp) · [`tools/studio/Run-StudioValidation.py`](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/tools/studio/Run-StudioValidation.py) · [`docs/NOVACORE_STUDIO_LAUNCHER.md`](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/docs/NOVACORE_STUDIO_LAUNCHER.md) · [`docs/ui/UI_ROADMAP.md`](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/docs/ui/UI_ROADMAP.md) · [Native CI](https://github.com/YoungJibbit95/Nemisis/actions/runs/47352905858/job/145109749214)

Keywords: STU, Studio, Editor, Document, Transactions, ImGui, Preview, RmlUi, Runtime Roundtrip, Native QA.
