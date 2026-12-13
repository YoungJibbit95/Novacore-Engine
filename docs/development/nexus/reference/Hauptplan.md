# 🚀 Development HQ

[Gemeinsame Integration](../README.md) · [NovaCore Engine](../engine/README.md) · [Nemisis](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/README.md) · [NovaCore Studio](../studio/README.md)

Nexus-Export vom 12. Dezember 2026 · [Aktueller Abgleich](../README.md)

Datierte Messwerte und Fortschrittsanzeigen gelten für den jeweiligen Quellstand. Die verlinkten Aufgaben enthalten die Voraussetzungen und Abnahmekriterien.

<!-- Nexus note 9cde9567-0cb3-5c48-bc06-64d3acf2f96c · 2026-12-12T10:15:42.564Z -->

- [🧭 Die drei Projektbereiche](#kapitel-1)
- [🎯 Gemeinsamer Fokus](#kapitel-2)
- [🔄 Zusammenarbeit](#kapitel-3)
- [🗂️ Navigation im Workspace](#kapitel-4)
- [🎨 Aktueller Fachplan · NovaCore Renderer](#kapitel-5)
- [📦 Fachplan 02 · NovaCore Asset & Content Pipeline](#kapitel-6)
- [🧱 Aktueller Fachplan 03 · Physics & Collision Technology](#kapitel-7)
- [🏃 Aktueller Fachplan 04 · Advanced Movement & Input Technology](#kapitel-8)
- [📚 Quellen & Belege](#kapitel-9)
- [🌐 NET · Fachanalyse 05 im Development HQ](#kapitel-10)
- [🖥️ Fachanalyse 06 · Dedicated Server Technology](#kapitel-11)
- [🦴 Fachanalyse 07 · Advanced Animation & Rigging](#kapitel-12)
- [🚀 Fachanalyse 08 · Gameplay Framework](#kapitel-13)
- [🧩 Bereich 09 · Core Engine & ECS · Development HQ](#kapitel-14)
- [🗺️ Fachanalyse 10 · World & Level Technology](#kapitel-15)
- [🎧 AUD · Development HQ · Audio-Planung und nächste Gates](#kapitel-16)
- [🛠️ Fachanalyse 12 · Studio als gemeinsame Authoring-Plattform](#kapitel-17)

> **🛠️ Fachanalyse 12 · STU ergänzt**
>
> 12/14 Fachbereiche analysiert und dokumentiert; kein Engine-Fertigstellungsgrad. Neuer STU-Abschnitt weiter unten. 45 neue native Tasks offen. Frühere Fachwidgets bleiben historische Momentaufnahmen.

> **🎧 Fachanalyse 11 · AUD ergänzt**
>
> 11/14 Fachbereiche analysiert und dokumentiert; kein Engine-Fertigstellungsgrad. Neuer AUD-Abschnitt weiter unten. 52 neue native Tasks offen; frühere Fachwidgets bleiben historische Momentaufnahmen.

> **🗺️ Fachanalyse 10 · WLD ergänzt**
>
> 10/14 Fachbereiche analysiert und dokumentiert; kein Engine-Fertigstellungsgrad. WLD-Abschnitt in dieser Note weiter unten. Alle neuen Tasks offen; frühere Fachwidgets bleiben historische Momentaufnahmen.

**Planung, Ideen und Development · gemeinsamer Einstieg für alle drei Projekte** · Stand **5. Dezember 2026**

- **Projekte** · 3
- **Owner-Ideen (Original)** · 5
- **Gemeinsame Referenz** · Nysa / Nysa-3

**Idee**  **Geplant**  **In Development**  **In Prüfung**  **Merge belegt**

> **Ein Projekt, drei Blickwinkel**
>
> Nemisis liefert die spielbare Referenz. NovaCore verantwortet die wiederverwendbare Engine. NovaCore Studio bearbeitet denselben Spielkatalog und dieselben Karten. Gemeinsamer Prüfweg ist die Nysa-Szene vom Editor bis zum Spiel.

> **🏃 Fachanalyse 04 · MOV jetzt dokumentiert**
>
> Der neue MOV-Abschnitt steht weiter unten in dieser Note. Frühere RND-/AST-/PHY-Metriken und Fortschrittsbalken bleiben dokumentierte Momentaufnahmen; der aktuelle Analysefortschritt ist 4/14. Umsetzung und technische/Owner-Abnahme offen.

> **🌐 Fachanalyse 05 · NET jetzt dokumentiert**
>
> Neuer NET-Abschnitt weiter unten. 5 von 14 Bereichen analysiert und dokumentiert; kein Engine-Fertigstellungsgrad. Frühere RND-/AST-/PHY-/MOV-Statuswidgets sind historische Momentaufnahmen. Alle neuen NET-Aufgaben sind offen.

> **🖥️ Fachanalyse 06 · SRV ergänzt**
>
> Neuer SRV-Abschnitt weiter unten. 6/14 Fachbereiche dokumentiert. Alle neuen Tasks offen; ältere RND/AST/PHY/MOV/NET-Widgets sind historische Momentaufnahmen.

> **🦴 Fachanalyse 07 · ANM ergänzt**
>
> Neuer ANM-Abschnitt weiter unten. 7/14 Fachbereiche dokumentiert; neue Aufgaben offen. Frühere RND/AST/PHY/MOV/NET/SRV-Widgets sind historische Momentaufnahmen.

> **🎮 Fachanalyse 08 · GPL ergänzt**
>
> 8/14 Fachbereiche analysiert und dokumentiert. Kein Engine-Fertigstellungsgrad. Neuer GPL-Abschnitt weiter unten; alle neuen Aufgaben offen. Frühere Fachwidgets bleiben historische Momentaufnahmen.

> **🧩 Fachanalyse 09 · CORE ergänzt**
>
> 9/14 Fachbereiche analysiert und dokumentiert; kein Engine-Fertigstellungsgrad. Neuer CORE-Abschnitt in dieser Note weiter unten. Alle neuen Tasks offen, bisherige Fachwidgets bleiben historische Momentaufnahmen. CORE ist gemeinsamer ECS-/Job-/Memory-/Lifecycle-Unterbau.

---

<a name="kapitel-1"></a>

## 🧭 Die drei Projektbereiche

- 🎮 Nemisis
- ⚙️ NovaCore Engine
- 🛠️ NovaCore Studio

### 🎮 Nemisis

**Pre-release**

Gameplay, Movement-Policy, Waffen, UI, Karten und Matchregeln.

**Nächster Fokus:** Vollständiges Match mit zwei echten Clients.

### ⚙️ NovaCore Engine

**In Development**

Wiederverwendbare Mechanismen, KCC, Rendering, Assets, Netcode und öffentliche API.

**Nächster Fokus:** Exakte Consumer-Abnahme und messbare technische Pakete.

### 🛠️ NovaCore Studio

**Native Basis**

Native Authoring-Oberfläche, World-Dokument, Katalog, Inspector und Authoring-Workflows.

**Nächster Fokus:** Owner-Abnahme und neue Engine-Revision sicher integrieren.

---

<a name="kapitel-2"></a>

## 🎯 Gemeinsamer Fokus

> **Nächster Fokus · ohne künstliche Fristen**
>
> Produktionspin und Testbelege prüfen, zwei echte Clients abnehmen, Studio-Owner-Review vorbereiten.

- **Engine #128** · Neuer als beide Nemisis-Pins
- **Nemisis #129 / #130** · Drafts; native Belege offen

### ✅ Nächste Schritte

- [ ] Gemeinsame Revision prüfen
- [ ] Facility-Match protokollieren
- [ ] Studio-Owner-Abnahme vorbereiten

↳ [HQ · Review · Projektstatus und Devlogs abgleichen](../INTEGRATION.md#hq-bd45ffe7)
Drei Boards mit aktuellen PRs, Issues, Testbelegen und Aufgabenstatus abgleichen. Nur Merge- oder Acceptance-Nachweis als erledigt führen. Keine automatische Sync-Funktion.

---

<a name="kapitel-3"></a>

## 🔄 Zusammenarbeit

- **1 · Intake** · Bug, Idee oder Aufgabe erfassen
- **2 · Triage** · Projekt, Priorität, Beleg und Abhängigkeit bestimmen
- **3 · Build** · Eng begrenztes Paket umsetzen
- **4 · Verify** · Passende Tests + echte Consumer-Abnahme
- **5 · Review** · Entscheidung dokumentieren und Status aktualisieren

### 📌 Prioritäten

- **P0** · Blocker, Abnahme oder Produktionspin
- **P1** · Nächstes begrenztes Arbeitspaket
- **P2** · Recherche und Ideen

Keine festen Deadlines. Aufgaben nach realer Kapazität ziehen und wenige parallel bearbeiten.

> **Eine Quelle pro Status**
>
> Aufgabenstatus aktiv pflegen. Die Magic-Übersichten bei einem Review aus den Aufgaben und GitHub neu abgleichen.

> **📏 Status richtig lesen**
>
> Todo / Doing / Done sind native Aufgabenstatus. Done bei Merge-Aufgaben bedeutet den benannten Merge, keine Geräte-, Spiel- oder Owner-Abnahme. Magic-Listen, Kanban und Fortschritt sind redaktionelle Momentaufnahmen. Neue Bugs erst reproduzieren, Ideen erst freigeben.

---

<a name="kapitel-4"></a>

## 🗂️ Navigation im Workspace

Öffne „Nemisis Mindmap“, „Novacore Mindmap“ oder „Novacore Studio Mindmap“. Die Karten verweisen auf echte Notes und Tasks. Alle drei Canvases teilen die HQ- und Integrationsnotizen.

- **📋 Development** · Stand und operative Arbeit
- **🧭 Roadmap** · Meilensteine und Abhängigkeiten
- **🐛 Bugs** · Reproduktion und Regressionen
- **💡 Ideen** · Vorschläge und Freigabe
- **🧪 QA** · Prüfprotokolle und Abnahme
- **🗓️ Devlog** · Historie und Quellen

Die von dir vorgegebenen drei Projektordner bleiben erhalten. In der Notes-Ansicht liegen die Notizen in den entsprechenden Projektordnern unter Notes. Canvas-Karten sind in der Canvas-Ansicht auswählbar und verwenden dieselben Note- und Task-IDs. Die Markdown- und Canvas-Dateien auf dem Datenträger sind konsistente Ausgangsexporte; `state/runtime.json` ist die maßgebliche Datenquelle der App.

---

<a name="kapitel-5"></a>

## 🎨 Aktueller Fachplan · NovaCore Renderer

> **Renderer Deep Dive · Bereich 1 von 14**
>
> Quellcode-Audit und technische Zielplanung dokumentiert. Die Umsetzung und Hardware-Abnahme bleiben offen. Start mit NovaCore Development (Bestand/Technik), Roadmap (RND-00–08 und native Tasks), QA (Budgets/Benchmark-Gates) und Bugregister (belegte Risiken). Nemisis und Studio haben je einen eigenen Consumer-Task; gemeinsame Pins bleiben im Revisionsregister.

- **Engine-Audit-Bereiche dokumentiert (1/14)** · 7 %

*Gerundeter Dokumentationsfortschritt, kein Engine-Fertigstellungsgrad.* Nächster Deep Dive nach Freigabe: Asset & Content Pipeline.

---

<a name="kapitel-6"></a>

## 📦 Fachplan 02 · NovaCore Asset & Content Pipeline

- **Engine-Fachanalysen dokumentiert** · 2 von 14
- **Asset-Roadmap** · AST-00 bis AST-10
- **Neue AST-Arbeitspakete** · 27 offen

- **📐 01 Renderer** · Bestehender RND-00–08-Plan bleibt erhalten.
- **📦 02 Asset & Content Pipeline** · Source Import, Canonical Data, Geometry/Textures, Cooking/DDC, Registry, Packages, Async und Studio.
- **🧱 03 Physics & Collision** · Jetzt als PHY-00–11 dokumentiert.
- **🏃 Nächster Analysebereich** · Advanced Movement & Input; noch nicht analysiert.

Die vollständige Asset-Technik steht in der NovaCore Development-Liste und Roadmap. Gemeinsame Tasks und Phase-IDs im **Novacore Mindmap** unter dem neuen AST-Ast; Nemisis- und Studio-Canvases verlinken ihre Consumer-Aufgaben. RND-02 ist die einzige GPU-/Streaming-Pipeline; AST ergänzt Import, Cache, CPU-I/O und Datenverträge. Keine neuen Termine oder Review-Zusagen.

↳ [ENG · P0 · AST-00 · CPU-Import-, Cooker- und Asset-Baseline erfassen](../engine/tasks/AST.md#eng-a0cc50c6)
AST-00 · Gemeinsame Ausgangsmessungen für Asset und Renderer.

↳ [ENG · P0 · AST-10 · Content-Produktionsgates, Clean Checkout und Stress-Matrix abnehmen](../engine/tasks/AST.md#eng-6fbcbb19)
AST-10 · Gemeinsames Produktionsgate, offen.

---

<a name="kapitel-7"></a>

## 🧱 Aktueller Fachplan 03 · Physics & Collision Technology

- **Engine-Fachanalysen dokumentiert** · 3 von 14
- **Physics-Roadmap** · PHY-00 bis PHY-11
- **Neue PHY-Arbeitspakete** · 36 offen
- **Quellcode-Audit** · 05.12.2026

- **Engine-Fachanalysen dokumentiert (3/14 · gerundet)** · 21 %

Dokumentationsfortschritt, **kein Engine-Fertigstellungsgrad**. RND und AST bleiben vollständig erhalten. Physics: eigener FPS-Motor + allgemeine Collision Queries/Jolt, keine ungeprüfte Controller-Ersetzung. Native Aufgaben in Novacore Roadmap; Details in Development, Repro-Risiken im Bugregister, Nachweise in QA und gemeinsame Verträge im Revisionsregister. Nemisis und Studio haben Consumer-Äste im bestehenden Canvas.

- **🎨 01 Renderer** · RND-00–08 dokumentiert
- **📦 02 Assets** · AST-00–10 dokumentiert
- **🧱 03 Physics** · PHY-00–11 dokumentiert; Umsetzung/Abnahme offen
- **🏃 04 Nächster Deep Dive** · Advanced Movement & Input Technology

↳ [ENG · P0 · PHY-00 · Query- und Tick-Kosten im echten KCC/6v6 messen](../engine/tasks/PHY.md#eng-16e1c113)
Start: instrumentierte Baseline und historische Replays erneut prüfen.

↳ [ENG · P0 · PHY-11 · Physics Production Acceptance und Server-/Movement-/SDK-Gates abnehmen](../engine/tasks/PHY.md#eng-4082939a)
Production Acceptance bleibt offen.

---

<a name="kapitel-8"></a>

## 🏃 Aktueller Fachplan 04 · Advanced Movement & Input Technology

- **Engine-Fachanalysen dokumentiert** · 4 von 14
- **Movement-Roadmap** · MOV-00 bis MOV-11
- **Neue MOV-Arbeitspakete** · 37 offen
- **Technische Prüfpunkte** · MOV-F01–25

- **Engine-Fachanalysen dokumentiert (4/14 · gerundet)** · 29 %

Dokumentationsfortschritt, **kein Engine-Fertigstellungsgrad**. RND, AST und PHY vollständig erhalten; deren ältere Progress-/Metrics-Widgets bleiben historische Momentaufnahmen. Der nächste konkrete MOV-Fokus: vorhandenes Movement Lab und reproduzierbare Baseline, Input-Pump vor Fixed Ticks, Speed Cap und normalbasierte gemeinsame Response, getrennte Support/Ability States, SDL Mapping und konsistente Profile. Neue Tasks in der Novacore Roadmap sowie den Game-/Studio-Roadmaps; technische Details in Development, Risiken in Bugs, Testmatrix in QA, Entscheidungen in Ideen, gemeinsame Verträge im Revisionsregister. Keine Implementierung oder Abnahme behauptet.

- **🎨 01 Renderer** · RND-00–08 dokumentiert
- **📦 02 Assets** · AST-00–10 dokumentiert
- **🧱 03 Physics** · PHY-00–11 dokumentiert
- **🏃 04 Movement & Input** · MOV-00–11 dokumentiert
- **🌐 05 Nächste Fachanalyse** · Networking & Hit Registration

↳ [NEM · P0 · MOV-00 · MOV-P01 · Movement-/Input-/Camera-Baseline mit echten Tick-Traces erfassen](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/MOV.md#nem-82340e6a)
Auf unverändertem Build die vorhandenen Replays und Dev-Range-Routen erfassen. Tickweise Input-ID/Alter, gewünschte/Pre-Collision/Confirmed Velocity, Mode/Support, Ability-Timer, Collision-Korrektur, Kamera-Pose und Profile-Hash aufzeichnen. Separat Legacy Floor, authored und Match vergleichen. Baseline ohne Tuningänderung.

↳ [ENG · P0 · MOV-08 · MOV-P02c · Pre-Simulation-Input-Phase und Catch-up-Timing-Vertrag integrieren](../engine/tasks/MOV.md#eng-eef2b91b)
Kompatiblen onPollInput / PreSimulation-Callback hinzufügen, Input Pump vor anstehenden Ticks; Events anhand Zeitstempel den richtigen Tick-Intervallen zuordnen. Optionaler later pump für Presentation. Client Catch-up/Recovery von autoritativem Server-Tick trennen; PHY-08 besitzt Substep-Policy, Core später gemeinsame Scheduler. Keine heimlichen Server tick skips.

↳ [NEM · P0 · MOV-01 · MOV-P03a · Speed Cap vor Displacement und Dash-Facing absichern](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/MOV.md#nem-9036edb2)
Pre-Integration-Hard-Cap für motor-eigene horizontale Bewegung festlegen, explizite externe Support-/Gameplay-Impulse im Vertrag unterscheiden. Dash-Richtung aus Input, aktuellem Momentum oder horizontaler Blickrichtung gemäß konfiguriertem Profil; Legacy-Fallback nur bewusst. Keine neue Fähigkeit oder höhere Cap ohne Owner.

↳ [NEM · P0 · MOV-02 · MOV-P04 · Support, Locomotion, Stance, Traversal und Ability State entkoppeln](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/MOV.md#nem-386832c1)
Expliziten Support State führen; Dash als orthogonale Ability Phase mit Duration/Cooldown; MovementMode als kompatible abgeleitete Legacy-Ansicht. Definierte Transition Priorities und Reason Codes, Eingabe- und Charge-Verbrauch. Serializer-Kompatibilität mit MOV-09 koordinieren. Kein stiller Balance-Wechsel.

↳ [NEM · P0 · MOV-11 · Movement Production Acceptance mit Input-, Camera-, Match- und Owner-Gates abnehmen](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/MOV.md#nem-9c8f3d71)
Vollständige Regression, Software Input Latency und physische Input-to-Photon-Messung, echte Keyboard/Maus/Gamepad, 30/60/144/165/240 render, 60 baseline und 120/128 candidates; 12-player Match mit PHY/NET Gates. Hardware/Build/Map/Profile exact, P50/P95/P99 und first divergence. Owner-Spielgefühl separat.

---

<a name="kapitel-9"></a>

## 📚 Quellen & Belege

- [Nemisis](https://github.com/YoungJibbit95/Nemisis)
- [NovaCore](https://github.com/YoungJibbit95/Novacore-Engine)

- [Facility Motor](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/movement/FacilityMotor.cpp)
- [GreyboxCollision](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/dev/GreyboxCollision.cpp)
- [Greybox Query API](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/include/nemisis/dev/GreyboxCollision.hpp)
- [Movement System](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/movement/MovementSystem.cpp)
- [GameApp fixed tick](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/GameApp.cpp#L456-L588)
- [DevRange Rigid Bodies](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/dev/DevRangeRigidBodies.cpp)
- [AuthoredWorld](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/world/AuthoredWorld.cpp)
- [MatchRules](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/net/MatchRules.cpp)
- [Match History API](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/include/nemisis/net/MatchRules.hpp)
- [MatchSimulation](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/net/MatchSimulation.cpp)
- [Matchserver timing](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/net/FacilityMatch.cpp)
- [FacilityMatchClient](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/net/FacilityMatchClient.cpp)
- [Range Query Geometry](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/dev/DevTargetRange.cpp)
- [PrivateMatch](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/net/PrivateMatch.cpp)

**MOV · Quellcode-Audit (05.12.2026, feste Revisionen)**

- [MovementSystem.cpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/movement/MovementSystem.cpp)
- [MovementSystem.hpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/include/nemisis/movement/MovementSystem.hpp)
- [MovementTuning.hpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/include/nemisis/movement/MovementTuning.hpp)
- [MovementTech.hpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/include/nemisis/movement/MovementTech.hpp)
- [MovementConfig.cpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/movement/MovementConfig.cpp)
- [Application.cpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/core/Application.cpp)
- [Application.hpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/include/novacore/core/Application.hpp)
- [FixedStep.cpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/core/FixedStep.cpp)
- [Window.cpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/platform/Window.cpp)

---

<a name="kapitel-10"></a>

## 🌐 NET · Fachanalyse 05 im Development HQ

**Fachanalyse 05 · Networking & Hit Registration** · fünf von 14 dokumentiert. Keine Aussage über Engine-Fertigstellung.

- **Analysebereiche dokumentiert** · 5 / 14
- **Native Tasks gesamt** · 216
- **Neue NET-Aufgaben** · 36
- **NET-Fachphasen** · 13
- **NET-Prüfrisiken / Regressionen** · 18 / 24

- **Dokumentationsreihe · 5/14 (gerundet)** · 35.7
- **Neue NET-Tasks · 0/36 erledigt** · 0 %

- **01 Rendering & Graphics** · dokumentiert
- **02 Asset & Content Pipeline** · dokumentiert
- **03 Physics & Collision Technology** · dokumentiert
- **04 Advanced Movement & Input** · dokumentiert
- **05 Networking & Hit Registration** · dokumentiert
- **06 Dedicated Server Technology** · nächster Analysebereich

> **🎯 Nächster Development-Fokus**
>
> NET-P01 baseline/trace, NET-P02 Command Recovery, NET-P03 bestehender PHY Query Consumer, NET-P04 validierte Zeit. 60 Hz beibehalten, 120/128 erst messen.

↳ [ENG · P0 · NET-00 · NET-P01 · Packet-/Command-/Snapshot-Trace und Network-Metriken etablieren](../engine/tasks/NET.md#eng-74e479b8)
NET-P01 · Packet-/Command-/Snapshot-Trace und Network-Metriken etablieren

↳ [NEM · P0 · NET-00 · NET-P01 · Historische 6v6-Baseline mit heutiger Revision wiederholen](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/NET.md#nem-801e51af)
NET-P01 · Historische 6v6-Baseline mit heutiger Revision wiederholen

↳ [NEM · P0 · NET-01 · NET-P02b · Match Command Gaps und Pending-Queue-Recovery korrigieren](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/NET.md#nem-dbe38394)
NET-P02b · Match Command Gaps und Pending-Queue-Recovery korrigieren

↳ [NEM · P0 · PHY-09 · PHY-P03 Consumer · Range/Match auf gemeinsame World Queries migrieren](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/PHY.md#nem-f82fb27b)
Gemeinsamer kanonischer Task; NET nutzt dieselbe ID und ergänzt die Consumer-Abnahme.

↳ [ENG · P0 · NET-04 · NET-P04a · Monotone Network Clock und RTT/Jitter-Schätzung entwickeln](../engine/tasks/NET.md#eng-1b3ccc99)
NET-P04a · Monotone Network Clock und RTT/Jitter-Schätzung entwickeln

**Navigation:** Novacore Development / Roadmap / Bugtracking / QA · Nemisis Match-Consumer · Studio Diagnostics. Die native Task-ID ist kanonisch. Die vorigen Widget-Werte sind historische Momentaufnahmen.

---

<a name="kapitel-11"></a>

## 🖥️ Fachanalyse 06 · Dedicated Server Technology

**6 von 14 Hauptbereichen analysiert und dokumentiert.** Kein Engine-Fertigstellungsgrad.

- **Fachanalysen dokumentiert (6/14, gerundet)** · 43 %
- **Neue SRV Tasks (0/39, Status-Snapshot)** · 0 %

- **Neue native Tasks** · 39
- **SRV-Prüfrisiken** · 20
- **SRV-Regressionen** · 28
- **Nächste Phase** · 07 Animation & Rigging

> **🖥️ Bereich 06 · Dedicated Server Technology**
>
> Stand 06.12.2026 · Novacore-Scaffold ≠ Nemisis echter Host. 60 Hz und ein Match pro Prozess bleiben Baseline; Linux Release, Shutdown/Recovery, sichere Kapazität und Fleet sind neue offene Abnahmen. Keine Umdeutung von Headless CI in Production-Reife.

- **SRV-00 · Baseline & Server Diagnostics** · Messbare Ausgangsdaten statt historische Zahlen als aktuelle Leistung zu verwenden
- **SRV-01 · Dedicated Runtime Foundation** · Funktionsfähigen Nemisis-Host als Consumer erhalten; generisches Engine-Scaffold ausbauen
- **SRV-02 · Fixed-Tick Scheduling** · Deadline, Wake-up, Catch-up und Timing Profile getrennt vom Netzwerktakt definieren
- **SRV-03 · Authoritative Simulation** · World Ownership und Tick-Phasen aus bestehenden Physics/MOV/NET-Verträgen aufbauen
- **SRV-04 · Match Lifecycle & Sessions** · Prozess, Allocation, Roster, Spieler-Session, Match und Result trennen
- **SRV-05 · Headless Build Architecture** · Server-only Target-Grenzen schaffen, gemeinsame Simulationsbibliothek erhalten
- **SRV-06 · Gameplay Packages & Resources** · AST/PHY Server Closure tatsächlich im Host verwenden
- **SRV-07 · Server Performance & Scaling** · Single-Match-Kosten messen, erst danach Worker und Multi-Process-Last erhöhen
- **SRV-08 · Operational Reliability** · Health, Stop/Drain, Logging und Failure Recovery kontrolliert ausführen
- **SRV-09 · Linux Deployment** · Eigenständiges versioniertes Server Release ohne IDE/Checkout
- **SRV-10 · Fleet & Online Infrastructure** · Spätere Allocation und Regionen als getrennte Control Plane evaluieren
- **SRV-11 · Server Laboratory** · Vorhandene Headless Probes und Studio Diagnostics als gemeinsame Tests nutzen
- **SRV-12 · Production Acceptance** · Echte Release-, WAN-, Capacity-, Recovery- und Soak-Nachweise zusammenführen

- **Novacore** · 18 neue Tasks · geplant
- **Nemisis** · 20 neue Tasks · geplant
- **Novacore Studio** · 1 neue Tasks · geplant

### 🚦 Priorisierter Einstieg

↳ [ENG · P0 · SRV-00 · SRV-P01a · Deadline-, Tick- und Clock-Telemetrie definieren](../engine/tasks/SRV.md#eng-5bb76e9b)
SRV: technische Basis vor Fleet-/Online-Ausbau. Neuer Task ist offen.

↳ [NEM · P0 · SRV-00 · SRV-P01b · Server-Ressourcenbaseline und System-Slices erfassen](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/SRV.md#nem-9b86fe40)
SRV: technische Basis vor Fleet-/Online-Ausbau. Neuer Task ist offen.

↳ [ENG · P0 · SRV-01 · SRV-P02a · Novacore Server-Scaffold als tickbasierten Headless Smoke korrigieren](../engine/tasks/SRV.md#eng-a91d1c42)
SRV: technische Basis vor Fleet-/Online-Ausbau. Neuer Task ist offen.

↳ [ENG · P0 · SRV-01 · SRV-P02b · Generische Dedicated Runtime mit Simulation Delegate entwickeln](../engine/tasks/SRV.md#eng-ecf5761f)
SRV: technische Basis vor Fleet-/Online-Ausbau. Neuer Task ist offen.

↳ [ENG · P0 · SRV-02 · SRV-P02c · Absoluten Fixed-Tick Scheduler mit bounded Catch-up entwickeln](../engine/tasks/SRV.md#eng-8755321e)
SRV: technische Basis vor Fleet-/Online-Ausbau. Neuer Task ist offen.

↳ [NEM · P0 · SRV-01 · SRV-P03a · HostedRound mechanisch in Runtime-, Match- und Transport-Verantwortungen schneiden](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/SRV.md#nem-d028d569)
SRV: technische Basis vor Fleet-/Online-Ausbau. Neuer Task ist offen.

↳ [ENG · P0 · SRV-04 · SRV-P03b · Process-, Match- und Session-Lifecycle mit validierten Transitionen trennen](../engine/tasks/SRV.md#eng-446cbe16)
SRV: technische Basis vor Fleet-/Online-Ausbau. Neuer Task ist offen.

↳ [ENG · P0 · SRV-08 · SRV-P03e · Stop-Token, Drain und RAII-Shutdown-Vertrag implementieren](../engine/tasks/SRV.md#eng-cbdaae7b)
SRV: technische Basis vor Fleet-/Online-Ausbau. Neuer Task ist offen.

↳ [NEM · P1 · SRV-09 · SRV-P05d · Eigenständiges Linux-x86-64 Release Package und Clean-Install-Test herstellen](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/SRV.md#nem-5668f6c4)
SRV: technische Basis vor Fleet-/Online-Ausbau. Neuer Task ist offen.

↳ [NEM · P0 · SRV-12 · SRV-P01c · Server Production Readiness, Capacity/Soak/Recovery und Owner-Gates abnehmen](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/SRV.md#nem-c9fdbf0f)
SRV: technische Basis vor Fleet-/Online-Ausbau. Neuer Task ist offen.

↳ [NEM · P0 · Reproduzierbaren vollständigen Match-Test erstellen/prüfen](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/BASE.md#nem-7893fa02)
Gemeinsame kanonische Aufgabe; SRV ergänzt den Server-Consumer und dessen Abnahme, kein neues Konkurrenzsystem.

↳ [NEM · P0 · Facility mit zwei echten Clients manuell abnehmen](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/BASE.md#nem-e09692a3)
Gemeinsame kanonische Aufgabe; SRV ergänzt den Server-Consumer und dessen Abnahme, kein neues Konkurrenzsystem.

↳ [NEM · P2 · 6v6 und weitere Modi entscheiden](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/BASE.md#nem-41c6f3f3)
Gemeinsame kanonische Aufgabe; SRV ergänzt den Server-Consumer und dessen Abnahme, kein neues Konkurrenzsystem.

↳ [ENG · P0 · AST-06 · Versionierte Asset-Packages und Client-/Server-Closure pilotieren](../engine/tasks/AST.md#eng-adb82a30)
Gemeinsame kanonische Aufgabe; SRV ergänzt den Server-Consumer und dessen Abnahme, kein neues Konkurrenzsystem.

↳ [ENG · P1 · PHY-08 · Fixed-Tick-, Substep- und Physics-Snapshot-Scheduler evaluieren](../engine/tasks/PHY.md#eng-1986e358)
Gemeinsame kanonische Aufgabe; SRV ergänzt den Server-Consumer und dessen Abnahme, kein neues Konkurrenzsystem.

↳ [NEM · P0 · NET-00 · NET-P01 · Historische 6v6-Baseline mit heutiger Revision wiederholen](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/NET.md#nem-801e51af)
Gemeinsame kanonische Aufgabe; SRV ergänzt den Server-Consumer und dessen Abnahme, kein neues Konkurrenzsystem.

↳ [NEM · P0 · NET-03 · Match Compatibility Manifest und Ready-/Lifecycle-Integration](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/NET.md#nem-5f802b07)
Gemeinsame kanonische Aufgabe; SRV ergänzt den Server-Consumer und dessen Abnahme, kein neues Konkurrenzsystem.

↳ [NEM · P0 · NET-12 · NET-P10d · Match/WAN/Fairness- und Langzeit-Abnahme durchführen](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/NET.md#nem-ab36ad4a)
Gemeinsame kanonische Aufgabe; SRV ergänzt den Server-Consumer und dessen Abnahme, kein neues Konkurrenzsystem.

### 🧾 Verifizierter veröffentlichter CI-Stand · Audit 06.12.2026

- Engine main `b1d639714f68d0d472e1cf8e9c56786522a390ef` · [Headless CI 47498348281](https://github.com/YoungJibbit95/Novacore-Engine/actions/runs/47498348281) · 05.12.2026: Ubuntu Clang 22/22 + installierter SDK Consumer 1/1; Windows MSVC Run erfolgreich, Anzahl nicht separat aus Log entnommen. Optionale Jolt- und Ozz-CI-Läufe ebenfalls erfolgreich (Run IDs 47498348271 und 47498348277, jeweiliger Scope).
- Game main `2abcee7e51987c221c7bb60c9b6f2874d54ce116` · [Headless CI 47352905805](https://github.com/YoungJibbit95/Nemisis/actions/runs/47352905805) · 04.12.2026: Ubuntu Clang 59/59, Windows MSVC 59/59. `nemisis_local_facility_duel` 3,83 s / 3,89 s; `nemisis_hosted_match` 29,98 s / 31,32 s. Native UI Jobs grün im jeweiligen Scope.
- Beide Game-Pins (`cmake/novacore-revision.txt`, `cmake/novacore-ui-revision.txt`) = `4957f2de14a10a8a49c74bc18d77e3904e5375bf`. Game-CI testet diesen Engine-Consumer, NICHT automatisch Engine main. Keine Repin-/Merge-Aktion.
- [Native authored world roundtrip 47352905858](https://github.com/YoungJibbit95/Nemisis/actions/runs/47352905858) fehlgeschlagen: Job 145109749214, `RuntimeError: Editor exited before construction`. Kein nachgewiesener Dedicated-Server-Fehler; Studio/GPU-/Owner-Gate bleibt separat.

- **Game Ubuntu Headless** · 59/59 · belegt
- **Game Windows Headless** · 59/59 · belegt
- **Engine Ubuntu Headless** · 22/22 · belegt
- **Engine Ubuntu Installed SDK** · 1/1 · belegt
- **Linux Production Release** · offen
- **WAN / Dauerlast / Capacity** · offen

Nur vorhandene CI-Logs aus dem vorangegangenen Audit. Kein neuer Build, keine neue Lastmessung, keine Linux-Installation, keine Security- oder Desktop-Abnahme durch dieses Dokument.

### 🏁 Release Gates (vorgeschlagen, neue Abnahme offen)

- [ ] G1 · Exact Revision: Engine/Game/Consumer-Pin, Build/Dependencies und Gameplay Manifest
- [ ] G2 · Simulation Contracts: PHY/MOV/NET/AST, gemeinsame Replay-Parität
- [ ] G3 · Hosted Match: externe Clients, vollständiger 1v1/6v6 Result Consensus
- [ ] G4 · Independent Package: clean Linux Release, echte Link-/Runtime-Abhängigkeiten
- [ ] G5 · Failure Recovery: Lobby/Disconnect/Shutdown/Result/Restart
- [ ] G6 · Performance: isolierte Referenzhardware, CPU/RSS/Tick/Scheduler und Capacity
- [ ] G7 · WAN Acceptance: unabhängige Maschinen, reale und reproduzierbare Bedingungen
- [ ] G8 · Production Review: Security, Betrieb, Gameplay-Fairness und Owner-Freigabe

**Benchmark-Matrix:** 2/4/12 Spieler (unterstützter Roster), 60/90/120/128 Hz (getrennt, 60 Baseline), 1/2/4/8 parallele Prozesse, Dev Range/Outer Facility/Helion/Nysa, Greybox bis komplexe gekochte Collision, NET Condition Matrix, 10min/1h/4h/24h, lokale Entwicklung/Dedicated VM/Bare Metal, Linux/Windows Release, CPU Stall/Dienst-/Prozessfehler. Nicht jede Kombination in PR-CI: Unit/Determinism/Process Integration schnell; Hardware-/WAN-/Soak-/Deployment-Gates separat. `hosted_match.py` prüft sechs Runden inklusive 12 Spieler, Ready withholding, kontrollierte Loss/Delay, negative CLI, fehlende Map und Layout Mismatch. `over_budget` wird dort auf gültige Zählergrenzen geprüft, nicht auf Production-SLO. Bestehende Tests erhalten; keine erfolgreichen funktionalen Checks in Performance- oder Owner-Nachweise umdeuten.

| Metrik | Vorgeschlagener 60-Hz-Gate-Kandidat |
| --- | --- |
| Gesamt-Tick-Work P99 | ≤8 ms |
| Start Lateness P99 | ≤1 ms |
| Deadline-Miss-Rate | <0,1 % |
| Unbehandelte Rebases | 0 |
| Ungeplante Abbrüche im definierten Soak | 0 |
| Verlorene finalisierte Results | 0 |
| Unbounded Queue-/Memory-Wachstum | 0 |

Diese Ziele sind nicht gemessen; konkrete Hardware, Map, Workload, Failure Conditions, Measurement Window und zulässige Betriebsreserve festlegen. 120/128 Hz erst nach neu gemessenen Gates. Keine ungeprüfte öffentliche Deployment-Freigabe. Vorhandenes NET-P10d Match/WAN/Fairness Gate und manuelle 1v1-Abnahme bleiben kanonisch; SRV fügt betriebliche Nachweise hinzu.

**SRV Keywords:** `dedicated-server` · `SRV` · `fixed-tick` · `headless` · `match-lifecycle` · `deployment` · `QA`

---

<a name="kapitel-12"></a>

## 🦴 Fachanalyse 07 · Advanced Animation & Rigging

**7 von 14 Hauptbereichen analysiert und dokumentiert.** Kein Engine-Fertigstellungsgrad.

- **Fachanalysen dokumentiert (7/14)** · 50 %
- **Neue ANM Tasks (0/44, Status-Momentaufnahme)** · 0 %

- **Neue native Tasks** · 44
- **ANM-Prüfrisiken** · 22 (18 original + 4 zusätzlich)
- **ANM-Regressionen** · 28
- **Nächster Bereich** · 08 Advanced Gameplay Framework

> **🦴 Bereich 07 · Advanced Animation & Rigging**
>
> Stand 06.12.2026 · Native Skeleton/Clip Runtime, Ozz optional, gemeinsame Project FPS Pose, Hand-IK, Compute Skinning und Studio Preview sind vorhanden. Ziel: allgemeine datengetriebene Rig-/Graph-/Pose-Verträge. Alle neuen ANM-Aufgaben offen. Keine visuelle oder Hardware-Produktionsfreigabe.

- **ANM-00 · Baseline & Diagnostics** · Aktuelle Pose-, Asset- und Performance-Nachweise
- **ANM-01 · Correctness Foundation** · Transformräume, Curves und transaktionale Pose-Auswertung
- **ANM-02 · Skeleton & Rig Assets** · Stable IDs, Mapping, Joint Roles und Constraint-Profile
- **ANM-03 · Sampling & Shared Resources** · Shared immutable Assets und Native/Ozz-Adoption
- **ANM-04 · Animation Graph** · States, Layers, Interruptions, Sync Groups und Events
- **ANM-05 · Advanced Locomotion** · Directional Blend Spaces und vollständige Traversal-Coverage
- **ANM-06 · First-Person Rigging** · Gemeinsame Body-/Arms-Pose, Camera, Hand-IK
- **ANM-07 · Equipment Animation** · Attachments, Grip Profiles, Finger und Action Timeline
- **ANM-08 · Skinning & Performance** · LOD, Pose Scheduling, GPU-Consumer und Scratch
- **ANM-09 · Gameplay & Network Pose** · Headless Pose und gemeinsame NET-Zeitbasis
- **ANM-10 · Studio Animation Tools** · Rig Designer, Timeline, Retargeting, Graph
- **ANM-11 · Advanced Technology R&D** · Warping, Inertialization, Motion Matching
- **ANM-12 · Production Acceptance** · Technische, visuelle, Hardware- und Consumer-Gates

- **Novacore** · 24 neue Tasks · geplant
- **Nemisis** · 15 neue Tasks · geplant
- **Novacore Studio** · 5 neue Tasks · geplant

### 🚦 Priorisierter Einstieg

↳ [ENG · P0 · ANM-00 · ANM-P04a · Animation Asset-, Pose- und Backend-Baseline erfassen](../engine/tasks/ANM.md#eng-7bd2cb4b)
ANM-Foundation und reale Consumer zuerst.

↳ [NEM · P0 · ANM-00 · ANM-P01a · First-/Third-Person Asset- und Contact-Baseline sichern](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/ANM.md#nem-3facc224)
ANM-Foundation und reale Consumer zuerst.

↳ [ENG · P0 · ANM-01 · ANM-P01b · Skinning Transformräume und Normal-/Tangent-Vertrag absichern](../engine/tasks/ANM.md#eng-6e9c8ae3)
ANM-Foundation und reale Consumer zuerst.

↳ [ENG · P0 · ANM-01 · ANM-P01c · Cubic-Spline-Treue und segmentbezogene Clip Validation herstellen](../engine/tasks/ANM.md#eng-34915099)
ANM-Foundation und reale Consumer zuerst.

↳ [ENG · P0 · ANM-01 · ANM-P01d · Native Pose-Auswertung transaktional und revisionssicher machen](../engine/tasks/ANM.md#eng-dcb03efd)
ANM-Foundation und reale Consumer zuerst.

↳ [NEM · P0 · ANM-01 · ANM-P01e · SamplePending-Lifecycle und Remote Failure Recovery korrigieren](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/ANM.md#nem-6711b053)
ANM-Foundation und reale Consumer zuerst.

↳ [ENG · P0 · ANM-04 · ANM-P02a · Interruptible Crossfade vom aktuellen Pose-Zustand entwickeln](../engine/tasks/ANM.md#eng-23d9f9cf)
ANM-Foundation und reale Consumer zuerst.

↳ [ENG · P0 · ANM-02 · ANM-P03a · Versioniertes Skeleton-/RigDefinition-Schema und semantische IDs definieren](../engine/tasks/ANM.md#eng-baeefb6c)
ANM-Foundation und reale Consumer zuerst.

↳ [ENG · P0 · ANM-06 · ANM-P06a · Generischen Limb-/Aim-Constraint-Vertrag auf bestehender IK aufbauen](../engine/tasks/ANM.md#eng-78637942)
ANM-Foundation und reale Consumer zuerst.

↳ [NEM · P0 · ANM-02 · ANM-P03c · A1- und Project-Rig-spezifische Daten in Rig Profiles migrieren](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/ANM.md#nem-d7abcfcd)
ANM-Foundation und reale Consumer zuerst.

↳ [NEM · P0 · ANM-12 · ANM-P06e · Nemisis First-/Third-Person und 6v6 Animation Production Acceptance](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/ANM.md#nem-a0e561eb)
ANM-Foundation und reale Consumer zuerst.

↳ [NEM · Draft #129 · Native Observer-Landung belegen](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/BASE.md#nem-0e21a7a3)
Gemeinsame kanonische Aufgabe; ANM ergänzt ausschließlich seinen Consumer-Vertrag.

↳ [NEM · Draft #130 · First-Person Wallrun-Kontakt prüfen](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/BASE.md#nem-d018da23)
Gemeinsame kanonische Aufgabe; ANM ergänzt ausschließlich seinen Consumer-Vertrag.

↳ [NEM · P1 · Issue #6 auf verbleibende FP-Anforderungen triagieren](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/BASE.md#nem-d4a591ad)
Gemeinsame kanonische Aufgabe; ANM ergänzt ausschließlich seinen Consumer-Vertrag.

↳ [NEM · P1 · FP26 und Weapon-Sockets im Spiel reviewen](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/BASE.md#nem-c9666f3f)
Gemeinsame kanonische Aufgabe; ANM ergänzt ausschließlich seinen Consumer-Vertrag.

↳ [STU · P0 · #128 Grip-Offsets am Kandidaten prüfen](../studio/tasks/BASE.md#stu-d356f998)
Gemeinsame kanonische Aufgabe; ANM ergänzt ausschließlich seinen Consumer-Vertrag.

↳ [ENG · P1 · RND-06 · First-/Third-Person Rendering und Skinning-Presentation optimieren](../engine/tasks/RND.md#eng-f7ba1998)
Gemeinsame kanonische Aufgabe; ANM ergänzt ausschließlich seinen Consumer-Vertrag.

↳ [ENG · P1 · AST-05 · Skeleton-/Animation-Assets separat cooken und Kompression prüfen](../engine/tasks/AST.md#eng-5060b20d)
Gemeinsame kanonische Aufgabe; ANM ergänzt ausschließlich seinen Consumer-Vertrag.

↳ [NEM · P1 · NET-06 · NET-P06b · Remote Root, Animation und Equipment auf eine Timeline bringen](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/NET.md#nem-1a21371b)
Gemeinsame kanonische Aufgabe; ANM ergänzt ausschließlich seinen Consumer-Vertrag.

↳ [NEM · P1 · NET-10 · NET-P09 · Gameplay-Hitbox-Rig/Gameplay-Pose als Match-Consumer integrieren](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/NET.md#nem-62c563a0)
Gemeinsame kanonische Aufgabe; ANM ergänzt ausschließlich seinen Consumer-Vertrag.

### ✅ Vorhandene veröffentlichte CI-Nachweise (keine neuen Tests)

- **Novacore Optional Ozz Windows** · success · Run 47498348277, Job 145606474060
- **Novacore Optional Ozz Ubuntu** · success · Run 47498348277, Job 145606474432
- **Nemisis Ubuntu / Windows Headless** · 59/59 je Plattform · Run 47352905805 (04.12.2026)
- **Novacore Ubuntu Headless** · 22/22 + installed SDK 1/1 · Run 47498348281 (05.12.2026)
- **Native Studio / software Vulkan Roundtrip** · separater fehlgeschlagener Run 47352905858; keine bewiesene ANM-Ursache

- [Optional Ozz CI](https://github.com/YoungJibbit95/Novacore-Engine/actions/runs/47498348277) · [Engine headless](https://github.com/YoungJibbit95/Novacore-Engine/actions/runs/47498348281)
- [Nemisis headless](https://github.com/YoungJibbit95/Nemisis/actions/runs/47352905805) · [Separater Studio-Roundtrip](https://github.com/YoungJibbit95/Nemisis/actions/runs/47352905858)

Engine main `b1d639714f68d0d472e1cf8e9c56786522a390ef`, Nemisis `2abcee7e51987c221c7bb60c9b6f2874d54ce116`; tatsächlicher Game-Pin `4957f2de14a10a8a49c74bc18d77e3904e5375bf`. Nicht automatisch auf Main repinnen. Ozz optional CI testet Contracts, nicht sämtliche reale Rigs/visual/GPU/Studio. Keine neuen Build-/Hardware-/Owner-Nachweise.

### 🏁 Technische Abnahme und Performance · offene Planung

> **Keine bereits erreichten Budgets**
>
> Ziel 165 FPS = 6,06 ms/frame. Folgende Werte sind ambitionierte Planungskandidaten für definierte 6v6-Release-Hardware, echte Asset/Map-Revision, CPU/GPU- und NET-Workload. Keine P99-Summen als gemessene Frame Time. Historische Belege getrennt; die tatsächliche aktuelle Baseline muss noch erfasst werden.

- **Local Presentation Pose + wichtige IK CPU P99** · ≤ 0,40 ms (Ziel)
- **Remote Animation Jobs critical path CPU P99** · ≤ 0,70 ms (Ziel)
- **Palette prep/submission CPU P99** · ≤ 0,15 ms (Ziel)
- **GPU skinning 6v6** · ≤ 0,35 ms (Ziel)
- **Unbeabsichtigte doppelte Evaluations / ungültige published revisions** · 0 im definierten Test
- **Fehlende required sockets / dauerhaft pending samples** · 0 im definierten Test

- [ ] G1 · Exact revision & Asset Manifest: Engine/Game/Studio-Pin, rig/skeleton/clip/cook/source hashes, hardware/build/seed
- [ ] G2 · Transform/Curve/Transaction Contracts: native, glTF, analytic CPU/GPU, invalid and reimport
- [ ] G3 · Native/Ozz & Constraint Parity: joint/socket/vertex/contact errors, runtimeBytes, P99
- [ ] G4 · Movement and First-/Third-Person: authored coverage, rapid transitions, real A1/Project contact and visual owner gate
- [ ] G5 · 6v6 GPU/CPU & LOD: measured current/previous pose, pressure/fallback, near/far/offscreen, frame hitches
- [ ] G6 · Headless/NET Gameplay Pose: shared tick/life/revision, LOD-independent history, common PHY queries
- [ ] G7 · Studio-to-Game: persistent rig/clip/graph/retarget/grip, clean cook/reopen/native UI acceptance
- [ ] G8 · Production Review: actual matched hardware/visual/runtime/SDK gates and documented limitations

Matrix: local FPS, 1v1, 6v6, dense synthetic actors; 30/60/144/165/240 render FPS, normal/hitch/catch-up; same fixed tick (60 Hz baseline), local/remote 30/15 Hz cadence, near/far/offscreen, A1/Project/source/target/observer, in-place/traversal, native/Ozz optional OFF/ON, CPU/GPU and pressure, Windows/Linux Release, clean SDK, NET impairment profiles. Benchmarks: sampling, blending, hierarchy, IK (residual/iterations), palette, CPU skin, upload, GPU dispatch, vertex count/allocated bytes, update/age/duplicate calls, P50/P95/P99/max and actual hardware; matched content and quality, no unbounded memory. Separate technical, artist/owner, physical GPU and headless tests.

**ANM Keywords:** `animation` · `rigging` · `ANM` · `ozz` · `skinning` · `pose` · `constraints` · `studio` · `QA`

---

---

<a name="kapitel-13"></a>

## 🚀 Fachanalyse 08 · Gameplay Framework

- **Dokumentierte Fachbereiche** · 8/14 · 57,1 % der Analysen, nicht Engine-Reife
- **Native Tasks gesamt** · 346 · Snapshot
- **GPL neue Aufgaben** · 47 offen
- **GPL Befunde / Tests** · 20 / 30

- **Fachanalysen dokumentiert (8/14)** · 57 %

- **Novacore** · Generische Gameplay Definition-, Lifecycle-, Attribute-, Ability-, Inventory-/Interaction- und Event-Technologie.
- **Nemisis** · Bestehende lokale/autoritative Gameplay-Systeme konsolidieren; 1v1 vor 6v6.
- **Studio** · Character/Content/World/Diagnostics: GPL-Authoring und echter Consumer Roundtrip.
- **R&D** · Control, zusätzliche Ressourcen und Graph nur nach Gate und Owner-Entscheidung.

> **Keine neue Feature-Freigabe**
>
> Alle GPL-Tasks todo. Vorhandene RND/AST/PHY/MOV/NET/SRV/ANM-Planungen und Status unverändert; gemeinsame Aufgaben über dieselben IDs erweitert.

↳ [NEM · P0 · GPL-00 · GPL-P01a · Gemeinsame Gameplay-Baseline für Training, Private Match und Host erfassen](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/GPL.md#nem-50be4ffe)
GPL-T01/T30: reproduzierbare Ausgangsdaten, keine implizite Balanceänderung.

↳ [NEM · P0 · GPL-01 · GPL-P02a · Gameplay-Definitionen vor Registry-Mutation vollständig validieren](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/GPL.md#nem-b942ecc2)
GPL-T02/T04/T05; keine ungültige Definition veröffentlicht; bisherige gültige Assets weiterhin ladbar.

↳ [NEM · P0 · GPL-01 · GPL-P03b · Explizite Life-State-Action-Permissions im lokalen und Match-Pfad prüfen](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/GPL.md#nem-89f38850)
GPL-T14; kein unbeabsichtigtes Gameplay während nicht aktiver Life.

↳ [ENG · P0 · GPL-06 · GPL-P04c · Individuelle Item Instance IDs und Ownership-State definieren](../engine/tasks/GPL.md#eng-e84dfc0f)
GPL-T09/T10; eindeutige Item-Identität und Lifetime.

↳ [NEM · P0 · GPL-09 · GPL-P09a · GPL Definition Closure in vorhandenes Match Compatibility Manifest integrieren](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/GPL.md#nem-ae86e681)
GPL-T26; Game-Pin und tatsächliche Gameplay Closure vor Ready kompatibel.

↳ [NEM · P0 · GPL-12 · GPL-P01e · Nemisis Gameplay Production Acceptance mit 1v1 und 6v6 abnehmen](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/GPL.md#nem-a0306746)
GPL-T01/T14/T15/T24–30; keine neue Balance-/Mode-Freigabe aus grüner CI ableiten.

↳ [STU · P1 · GPL-12 · GPL-P10f · Studio-to-Game-to-Server Gameplay Roundtrip abnehmen](../studio/tasks/GPL.md#stu-500f11ea)
GPL-T28; keine Behauptung eines bestandenen nativen Tests ohne Ausführung.

Nächster Fachbereich: 09 Core Engine & ECS Technology; GPL nutzt dessen geplante Entity-, Allocation- und Scheduling-Verträge.

**GPL Keywords:** `gameplay` · `GPL` · `character` · `abilities` · `attributes` · `effects` · `inventory` · `interaction` · `authority` · `studio` · `QA`

---

<a name="kapitel-14"></a>

## 🧩 Bereich 09 · Core Engine & ECS · Development HQ

**9 von 14 Fachbereichen analysiert und dokumentiert.** Kein Engine-Fertigstellungsgrad.

- **Fachbereiche dokumentiert** · 9/14
- **Neue CORE Tasks** · 47
- **Neue CORE Prüfrisiken** · 24
- **Neue CORE Regressionen** · 34

- **Dokumentationsabdeckung Fachbereiche (9/14, gerundet)** · 64 %
- **Neue CORE Tasks abgeschlossen (0/47)** · 0 %

> **Gemeinsamer Fokus**
>
> Core ist Unterbau für alle bisherigen RND/AST/PHY/MOV/NET/SRV/ANM/GPL-Fachaufgaben. Kanonische fachliche Tasks bleiben erhalten, keine konkurrierenden Pools oder Frameworks.

- **CORE-00 · 📊 Baseline & Architecture Audit** · Reproduzierbare Ausgangsdaten, Contracts und tatsächliche Consumer
- **CORE-01 · 🛡️ Correctness Foundation** · World Identity, Lifetime, IO, Config und finite Zeit
- **CORE-02 · 🗃️ ECS Storage Technology** · Hash Map / EnTT / Flecs und kompatible Backend-Fassade
- **CORE-03 · 🔎 Queries & Structural Changes** · Read-/Write-Views, Change Tracking, Command Buffer, Hierarchie
- **CORE-04 · 🧠 Lifetime & Memory** · Handle/Lease, PMR, Tracking Resource, bounded Scratch
- **CORE-05 · ⚙️ Job System** · Scheduler-Pilot, Dependencies, Scope, Lanes und erste Worker
- **CORE-06 · 🔀 System Graph** · Resource Access, Dependency Graph, deterministischer Commit
- **CORE-07 · ⏱️ Application Runtime** · Tick/Frame Context, Phase, Lifecycle, Services
- **CORE-08 · 📄 Config & Serialization** · Typed Documents, Watcher, Last Known Good, Reflection
- **CORE-09 · 🧱 Engine Module Boundaries** · Core/ECS Targets, private Backend Dependencies
- **CORE-10 · 🛠️ Studio & Diagnostics** · Trace, Memory, Job, ECS und Schema Inspector
- **CORE-11 · 🔗 Subsystem Integration** · Gemeinsame Fachsystem-Ports und Consumer-Migration
- **CORE-12 · 🏁 Production Acceptance** · Regression, Sanitizer, Benchmark, SDK, Game und Studio

**Start:** [02 · NovaCore Engine | Development-Liste](../engine/reference/Entwicklung.md) · [00 · Gemeinsame Integration & Revisionsregister](Revisionsregister.md) · [01 · Nemisis | Roadmap & Milestones](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/reference/Roadmap.md) · [01 · Nemisis | QA, Playtests & Acceptance](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/reference/Abnahme.md)

↳ [ENG · P0 · CORE-00 · CORE-P01a · Core-/ECS-Baseline und Contract-Fixtures erfassen](../engine/tasks/CORE.md#eng-7a8bd1fd)
CORE-T01/T04/T14/T23/T28 als Ausgangs-Contract; G1/G2. Keine Statusänderung ohne neue Evidenz.

↳ [ENG · P0 · CORE-01 · CORE-P02a · World-übergreifende Entity-Referenzen und World Epoch absichern](../engine/tasks/CORE.md#eng-a709d97f)
CORE-T02/T33: falsche World darf weder gelesen noch verändert werden; kompakter lokaler Handle und alte Consumer-API bleiben bewusst begrenzt.

↳ [ENG · P0 · CORE-01 · CORE-P03a · Allgemeines readTextFile gegen Seek-/Größen-/Short-Read-Fehler härten](../engine/tasks/CORE.md#eng-984fca49)
CORE-T28/T21; nur vollständige gültige Daten, definierter Speichergrenzwert; AST-F01–Risiken separat unter AST testen.

↳ [ENG · P0 · CORE-01 · CORE-P04a · Fixed-Step-Konfiguration und Clock-Eingaben endlich und begrenzt validieren](../engine/tasks/CORE.md#eng-a4d78ba3)
CORE-T14/T15; endliche positive Schrittweite und begrenzte Iterationen auch bei ungültigen Werten.

↳ [ENG · P1 · CORE-02 · CORE-P05a · Hash Map, EnTT und Flecs unter identischem ECS-Workload vergleichen](../engine/tasks/CORE.md#eng-9528e75b)
CORE-T07/T08/T09; begründeter Decision Record mit Referenzdaten, kein erfundener Speedup. EnTT nur Präferenz.

↳ [ENG · P1 · CORE-05 · CORE-P08a · Gemeinsame Job-Fassade und enkiTS-/Taskflow-Pilot benchmarken](../engine/tasks/CORE.md#eng-1832aa39)
CORE-T18/T19/T20/T34; reproduzierbarer Vergleich und Decision Record; Bibliothek noch nicht gewählt.

**Nächster Fachbereich:** 10 – World & Level Technology (Analyse offen).

**CORE Keywords:** `CORE` · `development HQ` · `9/14` · `architecture`

---

**🏷️ Keywords:** `Nemisis` · `hq` · `navigation` · `development`

---

<a name="kapitel-15"></a>

## 🗺️ Fachanalyse 10 · World & Level Technology

- **Analysierte und dokumentierte Bereiche** · 10/14
- **Neue WLD-Aufgaben** · 51
- **WLD-Befunde** · 24
- **Neue Test-IDs** · 36

- **Dokumentierte Fachbereiche · 10 von 14** · 71 %
- **Neue WLD-Tasks · 0 von 51 abgeschlossen** · 0 %

Nur Dokumentationsfortschritt (71 % gerundet), keine Engine-Fertigstellung.

> **Nächster World-Fokus**
>
> Schema v4/v3 klären, Source Protection, explizite Collider und tatsächliche World-Validation vor großem Ausbau.

- **Frontier Yard** · Kleiner modularer Prefab-Pilot
- **Nysa-3** · Complex Cell/Terrain/Visual-Pilot
- **Helion** · Zweiter Multiplayer-Consumer
- **Competitive collision** · Vollständig vor Matchbeginn laden

↳ [ENG · P0 · WLD-00 · WLD-P01a · World-Verträge und Map-Inventar als reproduzierbare Baseline erfassen](../engine/tasks/WLD.md#eng-5f82c907)
WLD-T01/T02/T35; reproduzierbarer datierter Bericht, Counts gegen Fixtures und Quellen; keine ungeprüfte Performance-Behauptung.

↳ [ENG · P0 · WLD-01 · WLD-P02a · World-Schema- und Consumer-Capabilities explizit verhandeln](../engine/tasks/WLD.md#eng-8a00365f)
WLD-T01–04; Unsupported schema ohne Datenverlust; #128-/Pin-Aktualisierung nur nach eigenem Gate.

↳ [NEM · P0 · WLD-01 · WLD-P03b · Lore-Cooker von authored Working Copies und Publish-Pfaden entkoppeln](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/WLD.md#nem-51d9a9a3)
WLD-T18/T19; Originaldatei bleibt bei Teilcook/Failure bytegleich; keine fehlenden Artefakte in publizierter Revision.

↳ [NEM · P0 · WLD-01 · WLD-P02c · World-Schema-4-Consumer-Gate am tatsächlichen Game-/Studio-Pin durchführen](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/WLD.md#nem-743e66c1)
WLD-T01/T02/T10/T12/T34; aktuelle v3-Policy bleibt bis zur freigegebenen v4-Adoption erhalten.

↳ [NEM · P1 · WLD-11 · WLD-P04g · Frontier Yard als modularen Prefab-/Material-Consumer pilotieren](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/WLD.md#nem-5d5a8248)
WLD-T08/T10/T11/T25/T26/T34; bestehende 81 Objekt-Records als Referenz, kein Verlust.

↳ [NEM · P1 · WLD-11 · WLD-P06f · Nysa als komplexen World-Cell-/Terrain-/Render-Pilot migrieren](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/WLD.md#nem-10b73d3e)
WLD-T16–19/T22–24/T29/T30/T35; kein gemessener FPS-Gewinn vor Abnahme.

↳ [NEM · P1 · WLD-11 · WLD-P09f · Helion als zweiten World-Package- und Multiplayer-Consumer prüfen](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/WLD.md#nem-d1565fe4)
WLD-T33/T35/T36; zweiter Consumer, keine separate Match Runtime.

↳ [NEM · P0 · WLD-12 · WLD-P10b · Nemisis World- und 6v6-Consumer-Acceptance abnehmen](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/WLD.md#nem-8903ddff)
WLD-T24/T33–36; kein Freigabeversprechen bei fehlender Consumer-/Owner-Abnahme.

↳ [STU · P0 · WLD-12 · WLD-P10c · World Studio-to-Game-to-Server Roundtrip und Owner-Abnahme durchführen](../studio/tasks/WLD.md#stu-f389b34c)
WLD-T31–36; keine Desktop- oder Hardware-Abnahme aus statischer Prüfung ableiten.

Native CI failure vor construction bleibt offen; Headless 59/59 und 22/22 separate Nachweise. Quellen und Abnahme in World-/QA-Notes. Nächste Fachanalyse 11 · Advanced Audio Engine.

---

<a name="kapitel-16"></a>

## 🎧 AUD · Development HQ · Audio-Planung und nächste Gates

**Geplant** **Audit 06.12.2026**

- **Fachbereiche dokumentiert** · 11/14
- **Neue AUD-Tasks** · 52
- **Native Tasks gesamt** · 496
- **AUD Tests geplant** · 36

- **Fachanalysen dokumentiert · 11/14** · 79 %

> **Audio-Fokus**
>
> Heutige SDL-Ausgabe ist monophon, vier Voices, zwölf synthetische Cues. Keine allgemeine Spatial-/Remote-Audio Engine. Neue Planung zuerst Baseline/Event-/Device-Korrektheit, anschließend gemeinsamer Mixer/3D/Surface und World. Kein Engine-Fertigstellungsgrad; 79 % ist 11/14 gerundet.

- **AUD-00** · Baseline & Diagnostics
- **AUD-01** · Correctness Foundation
- **AUD-02** · Audio Runtime & Backend
- **AUD-03** · Real-time Processing
- **AUD-04** · Audio Asset Pipeline
- **AUD-05** · Voice Management & Mixing
- **AUD-06** · Spatial Audio
- **AUD-07** · Gameplay & Movement Audio
- **AUD-08** · Acoustic World
- **AUD-09** · Environment & Streaming
- **AUD-10** · Network Audio
- **AUD-11** · Studio Audio Authoring
- **AUD-12** · Production Acceptance

↳ [ENG · P0 · AUD-00 · AUD-P01a · AudioOutput-Baseline und Offline-/Device-Diagnostik erfassen](../engine/tasks/AUD.md#eng-45c1446c)
AUD-T01–05, T06–08: Baseline reproduzierbar, keine behauptete Hardwareabnahme aus Headless-CI.

↳ [NEM · P0 · AUD-00 · AUD-P01b · Lokale und Match-Audio-Cues und Replay-Differenzen inventarisieren](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/AUD.md#nem-d40a32e9)
AUD-T11–16, T21–25: konkrete Trace-Fixtures mit erwarteten Event-IDs und Status.

↳ [NEM · P0 · AUD-01 · AUD-P02c · Match-Audio von Counter-Differenzen auf tatsächliche neue Presentation-Events umstellen](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/AUD.md#nem-3c13ef57)
AUD-T12–15: keine doppelten oder aus Reconciliation erfundenen Cues.

↳ [ENG · P0 · AUD-02 · AUD-P03c · Allgemeine AudioEngine-Fassade und Null-/Offline-Backend bereitstellen](../engine/tasks/AUD.md#eng-9ef30fbf)
AUD-T01–05, T09: optionale Audio-Hardware, stabile Fassade, kein SDL-/SDK-Typ im Gameplay.

↳ [NEM · P1 · AUD-07 · AUD-P07b · Footstep- und Landing-Cues mit Surface und bestätigter Intensität verbinden](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/AUD.md#nem-cff70c1c)
AUD-T22–24: bestätigte Kontakte stimmen mit Audio-Event und Surface überein.

↳ [NEM · P1 · AUD-10 · AUD-P09f · Entfernte Character Emitter unabhängig von Render Visibility betreiben](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/AUD.md#nem-bb737a4c)
AUD-T21–25, T36: Audio unabhängig von Render LOD, kein unzulässiger Informationsgewinn gegenüber vereinbarter Spielregel.

↳ [NEM · P0 · AUD-12 · AUD-P10f · Nemisis 6v6 Spatial-/Movement-Audio und Consumer-Abnahme durchführen](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/AUD.md#nem-253bc594)
AUD-T21–28, T33–36: tatsächliche Spielabnahme; 165 FPS nicht aus Audiobudget ableiten.

↳ [STU · P0 · AUD-12 · AUD-P10g · Audio Studio-to-Game-Roundtrip und native Owner-Abnahme durchführen](../studio/tasks/AUD.md#stu-9c036666)
AUD-T35–36: kein grünes UI-/Hardware-Gate allein durch statische Workspace-Validierung.

- [ ] Agent beginnt mit Development-Liste und Runtime-Task
- [ ] Vorhandene Fachsysteme und IDs nutzen
- [ ] Keine Abnahme aus Queue Acceptance oder Headless-CI ableiten

### Quellen & Keywords (AUD)

[`engine/src/platform/AudioOutput.cpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/platform/AudioOutput.cpp) · [`game/src/audio/GameAudio.cpp`](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/audio/GameAudio.cpp) · [`game/src/net/GameAppMatch.cpp`](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/net/GameAppMatch.cpp) · [`tests/game_audio_tests.cpp`](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/tests/game_audio_tests.cpp) · [CI Ubuntu Job 145109750763](https://github.com/YoungJibbit95/Nemisis/actions/runs/47352905805/job/145109750763) · [CI Windows Job 145109750548](https://github.com/YoungJibbit95/Nemisis/actions/runs/47352905805/job/145109750548)

Keywords: AUD, Audio Engine, Events, Sample Clock, Voice Lifetime, Surface Audio, Spatialization, HRTF, Acoustics, Mixer, Studio.

---

<a name="kapitel-17"></a>

## 🛠️ Fachanalyse 12 · Studio als gemeinsame Authoring-Plattform

**12 von 14 Hauptbereichen analysiert und dokumentiert.** Kein Engine-Fertigstellungsgrad. 45 neue STU-Aufgaben offen, 541 native Aufgaben insgesamt. Keine neuen Deadlines/Implementierungsstatus.

- **Dokumentierte Fachanalysen · 12/14** · 86 %
- **Neue STU-Aufgaben · 0/45** · 0 %

P0 zuerst: Native CI (SDL x11 not available vor Construction), Revisions-/Schema-Preflight, Dirty Map/Grip, Safe Save, Input Recovery und Playtest Ownership. Danach World/Content und Character/Rig/First Person als echte Vertical Slices; Graph, Material, GPL/AUD/UI Authoring auf gemeinsamen Services. Vorhandene Fachaufgaben und Owner-Entscheidungen bleiben erhalten.

↳ [STU · P0 · STU-00 · STU-P01b · SDL-/X11-Startup-Abbruch des nativen Construction-Gates diagnostizieren](../studio/tasks/STU.md#stu-a1b082a7)
STU-T01–03: reproduzierbarer grüner vollständiger Native-Lauf; kein Beweis eines Wall-/Room-Algorithmusfehlers aus dem bisherigen Abbruch.

↳ [STU · P0 · STU-01 · STU-P02a · Projektweiten Dirty State für Map, Grip und weitere Dokumente absichern](../studio/tasks/STU.md#stu-5174cdbe)
STU-T06, T08–09, T26–27: Dirty Grip bleibt erhalten bis bestätigtem Save/Discard; Source-Konflikt über WLD-10.

↳ [STU · P0 · STU-00 · STU-P01c · Studio Capability- und Revisions-Preflight vor Authoring ergänzen](../studio/tasks/STU.md#stu-1d0b022a)
STU-T04–05: inkompatibler Consumer sichtbar abgelehnt; kein automatischer Repin.

↳ [STU · P0 · STU-01 · STU-P02c · Expliziten Stop-/Detach- und Exit-Vertrag für externe Playtests entwickeln](../studio/tasks/STU.md#stu-805d50cc)
STU-T34: nachvollziehbarer Prozesszustand, kein unbeabsichtigter orphaned Prozess; bewusstes Detach bleibt erlaubt.

↳ [STU · P1 · STU-07 · STU-P06a · Character-Archetype-Assembly als gemeinsames Document und Editor Workflow integrieren](../studio/tasks/STU.md#stu-4395fa67)
STU-T26, T31, T36: echtes zusammengesetztes Character-Archetype-Asset; kein zweiter Character Motor.

↳ [STU · P0 · STU-12 · STU-P10e · Gemeinsame Studio Production Acceptance über tatsächliche Workflows durchführen](../studio/tasks/STU.md#stu-6b57d20b)
STU-T01–36: Nachweise für tatsächlich freigegebenen Umfang; optionale Shader Graph/Multi-Viewport/Embedded PIE nicht automatisch Release-Pflicht.

### 🔗 Quellen und Keywords · STU

Fachanalyse 06.12.2026 · Engine `b1d639714f68d0d472e1cf8e9c56786522a390ef` · Game `2abcee7e51987c221c7bb60c9b6f2874d54ce116` · beide Game/UI-Pins `4957f2de14a10a8a49c74bc18d77e3904e5375bf`. Dokumentation 07.12.2026.

[`tools/world_editor/CMakeLists.txt`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/CMakeLists.txt) · [`tools/world_editor/app/EditorApplication.cpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/app/EditorApplication.cpp) · [`tools/world_editor/document/EditorSession.hpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/document/EditorSession.hpp) · [`tools/world_editor/document/WorldFile.cpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/document/WorldFile.cpp) · [`tools/world_editor/ui/studio/StudioUi.cpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/ui/studio/StudioUi.cpp) · [`tools/world_editor/ui/studio/StudioDrawData.cpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/ui/studio/StudioDrawData.cpp) · [`tools/world_editor/ui/studio/ImGui.cmake`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/ui/studio/ImGui.cmake) · [`tools/world_editor/workspaces/StudioWorkspace.hpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/workspaces/StudioWorkspace.hpp) · [`tools/studio/Run-StudioValidation.py`](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/tools/studio/Run-StudioValidation.py) · [`docs/NOVACORE_STUDIO_LAUNCHER.md`](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/docs/NOVACORE_STUDIO_LAUNCHER.md) · [`docs/ui/UI_ROADMAP.md`](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/docs/ui/UI_ROADMAP.md) · [Native CI](https://github.com/YoungJibbit95/Nemisis/actions/runs/47352905858/job/145109749214)

Keywords: STU, Studio, Editor, Document, Transactions, ImGui, Preview, RmlUi, Runtime Roundtrip, Native QA.
