# ⚙️ Engineering-Roadmap · Teil 3

[Gemeinsame Integration](../../README.md) · [NovaCore Engine](../README.md) · [Nemisis](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/README.md) · [NovaCore Studio](../../studio/README.md)

Nexus-Export vom 12. Dezember 2026 · [Aktueller Abgleich](../../README.md)

Datierte Messwerte und Fortschrittsanzeigen gelten für den jeweiligen Quellstand. Die verlinkten Aufgaben enthalten die Voraussetzungen und Abnahmekriterien.

<!-- Nexus note 2254893e-bd2f-5050-aa83-488f09b97ad1 · 2026-12-07T09:36:04.950Z -->

[Teil 1](Roadmap.md) · [Teil 2](Roadmap-2.md) · **Teil 3**

- [🧭 CORE-00 bis CORE-12 · Entwicklungsroadmap](#kapitel-20)
- [🧭 WLD-00–12 · World & Level Roadmap](#kapitel-21)
- [🎧 AUD · Roadmap & Agent-Packages](#kapitel-22)
- [🧭 STU · Roadmap und Agent-Packages · Novacore](#kapitel-23)

<a name="kapitel-20"></a>

## 🧭 CORE-00 bis CORE-12 · Entwicklungsroadmap

**9. Fachbereich · offene Implementierungsplanung**

Audit 06.12.2026 · Engine Main `b1d639714f68d0d472e1cf8e9c56786522a390ef` · Game Main `2abcee7e51987c221c7bb60c9b6f2874d54ce116` · beide Nemisis-Pins `4957f2de14a10a8a49c74bc18d77e3904e5375bf`. Codebasis der unmittelbar vorausgegangenen Fachanalyse; keine neue Implementierung oder Testausführung. Vor Arbeit erneut Revisionen/Consumer prüfen.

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

- **CORE-P01 · P0** · Baseline und Core-Invariant Tests
- **CORE-P02 · P0** · Entity Identity und sichere Component-Zugriffe
- **CORE-P03 · P0** · Bounded IO und Config Correctness
- **CORE-P04 · P0** · Application Timing und Lifecycle
- **CORE-P05 · P1** · ECS Backend Evaluation und Queries
- **CORE-P06 · P1** · Command Buffers und System Graph
- **CORE-P07 · P1** · Memory Domains, Allocators und Lifetime
- **CORE-P08 · P1** · Gemeinsames Job System
- **CORE-P09 · P1** · Reflection und versionierte Serialization
- **CORE-P10 · P2** · Studio Diagnostics und Production Integration

Packages sind übergreifende Arbeitsgruppen, keine zusätzlichen nativen Duplikat-Tasks. Reihenfolge der Phasen ist Orientierung; der native Dependency-DAG ist verbindlich für technische Prerequisites. P0/P1/P2 sind Planprioritäten; einzelne Production-/Consumer-Gates können höher priorisiert sein.

---

### CORE-00 · 📊 Baseline & Architecture Audit

**Ziel:** Reproduzierbare Ausgangsdaten, Contracts und tatsächliche Consumer.

**Abnahme:** Core-Contract und echte Workloads sind dokumentiert, historische CI getrennt.

↳ [ENG · P0 · CORE-00 · CORE-P01a · Core-/ECS-Baseline und Contract-Fixtures erfassen](../tasks/CORE.md#eng-7a8bd1fd)
Core CMake registriert Application, Config, ConfigDocument, ConfigRegistry, FixedStep und Log; ECS nur World.cpp. Vorhandene Smoke-Tests sind funktional, keine ECS-/Job-Benchmarks. Engine Main und tatsächlicher Game-Pin unterscheiden sich.
Abnahme: CORE-T01/T04/T14/T23/T28 als Ausgangs-Contract; G1/G2. Keine Statusänderung ohne neue Evidenz.

---

### CORE-01 · 🛡️ Correctness Foundation

**Ziel:** World Identity, Lifetime, IO, Config und finite Zeit.

**Abnahme:** Invariants und negative Fixtures bestehen vor Backend-Wechsel.

↳ [ENG · P0 · CORE-01 · CORE-P02a · World-übergreifende Entity-Referenzen und World Epoch absichern](../tasks/CORE.md#eng-a709d97f)
EntityId besteht nur aus 32-Bit index+generation; World::isAlive prüft keine World Identity. Zwei erste Entities verschiedener Worlds besitzen denselben lokalen Handle. RigidBodyHandle enthält bereits World-ID.
Abnahme: CORE-T02/T33: falsche World darf weder gelesen noch verändert werden; kompakter lokaler Handle und alte Consumer-API bleiben bewusst begrenzt.

**Benötigt:** `CORE-00 · CORE-P01a · Core-/ECS-Baseline und Contract-Fixtures erfassen`

↳ [ENG · P0 · CORE-01 · CORE-P02b · Entity Generation Wrap, Slot-Kapazität und Retirement definieren](../tasks/CORE.md#eng-acc3677a)
World::destroyEntity erhöht uint32_t generation ohne Wrap-Vertrag; createEntity castet slots_.size() zu uint32_t; InvalidIndex ist reserviert. Kein aktuell reproduzierter Normalbetriebsausfall.
Abnahme: CORE-T01/T03/T07: keine falschen lebendigen Handles, korrekter aliveCount und vollständiger Cleanup.

**Benötigt:** `CORE-01 · CORE-P02a · World-übergreifende Entity-Referenzen und World Epoch absichern`

↳ [ENG · P0 · CORE-01 · CORE-P02c · Nicht mutierende Component Reads und Store-Registrierung trennen](../tasks/CORE.md#eng-9b6966c2)
Nicht-const getComponent und removeComponent nutzen store<T>(), das fehlende Stores via make_unique/emplace anlegt; const getComponent nutzt storeIfExists. get/remove prüfen keine Alive-Generation separat.
Abnahme: CORE-T04/T05/T01; fehlender Read erzeugt weder Store noch Entity noch MutationEpoch.

**Benötigt:** `CORE-01 · CORE-P02a · World-übergreifende Entity-Referenzen und World Epoch absichern` · `CORE-01 · CORE-P02b · Entity Generation Wrap, Slot-Kapazität und Retirement definieren`

↳ [ENG · P0 · CORE-01 · CORE-P02d · Transaktionalen Entity Builder und Component-Lifetime-Contract entwickeln](../tasks/CORE.md#eng-d22f47f0)
PlayerSpawn erzeugt zuerst Entity, danach zehn Components. Kein eigener Rollback für später scheiternde Inserts. World::addComponent verwendet insert_or_assign; neue Stores und Konstruktionen können fehlschlagen.
Abnahme: CORE-T06/T07/T10; GPL Character-Factory konsumiert Builder, PHY-Registration erfolgt koordiniert, keine Teil-Entity.

**Benötigt:** `CORE-01 · CORE-P02c · Nicht mutierende Component Reads und Store-Registrierung trennen` · `CORE-01 · CORE-P02b · Entity Generation Wrap, Slot-Kapazität und Retirement definieren`

↳ [ENG · P0 · CORE-01 · CORE-P04a · Fixed-Step-Konfiguration und Clock-Eingaben endlich und begrenzt validieren](../tasks/CORE.md#eng-a4d78ba3)
FixedStep.cpp und Application.cpp prüfen nur <=0. NaN passiert den Vergleich; positive Infinity erzeugt fixedDelta=0, shouldStep/consumeStep können ohne Fortschritt laufen. Frame-Time-Clamp ist 0,25 s.
Abnahme: CORE-T14/T15; endliche positive Schrittweite und begrenzte Iterationen auch bei ungültigen Werten.

**Benötigt:** `CORE-00 · CORE-P01a · Core-/ECS-Baseline und Contract-Fixtures erfassen`

↳ [ENG · P0 · CORE-01 · CORE-P03a · Allgemeines readTextFile gegen Seek-/Größen-/Short-Read-Fehler härten](../tasks/CORE.md#eng-984fca49)
FileSystem.cpp seekg/tellg/resize/read ohne vollständige Statusprüfung oder maximale Dateigröße. AST-P02a bleibt Owner für glTF Accessors und Import-Consumer; CORE liefert den allgemeinen Reader.
Abnahme: CORE-T28/T21; nur vollständige gültige Daten, definierter Speichergrenzwert; AST-F01–Risiken separat unter AST testen.

**Benötigt:** `CORE-00 · CORE-P01a · Core-/ECS-Baseline und Contract-Fixtures erfassen`

↳ [ENG · P0 · CORE-01 · CORE-P03b · JSON-Grammatik, Unicode, Limits und numerische Konvertierung absichern](../tasks/CORE.md#eng-5335fc4a)
ConfigDocument.cpp: parseNumber erzwingt nicht alle Ziffernregeln, parseString unterstützt kein \u und akzeptiert rohe Zeichen; rekursive Verschachtelung ohne Limit; numberValue nutzt strtod mit Teilverbrauch. WorldJson ist striktere interne Referenz.
Abnahme: CORE-T23/T24/T26/T27; syntaktisch ungültige Daten ablehnen, gültige Unicode-JSON erhalten, keine Teilpublikation.

**Benötigt:** `CORE-00 · CORE-P01a · Core-/ECS-Baseline und Contract-Fixtures erfassen` · `CORE-01 · CORE-P03a · Allgemeines readTextFile gegen Seek-/Größen-/Short-Read-Fehler härten`

---

### CORE-02 · 🗃️ ECS Storage Technology

**Ziel:** Hash Map / EnTT / Flecs und kompatible Backend-Fassade.

**Abnahme:** Backend-Entscheidung mit Messungen und Lifetime-/Consumer-Parität.

↳ [ENG · P1 · CORE-02 · CORE-P05a · Hash Map, EnTT und Flecs unter identischem ECS-Workload vergleichen](../tasks/CORE.md#eng-9528e75b)
World nutzt unordered_map<type_index,store> und unordered_map<packedId,T>. Keine allgemeine Iteration. EnTT Sparse Set ist erster Pilot, Flecs Archetype-Vergleich; keine Backend-Freigabe.
Abnahme: CORE-T07/T08/T09; begründeter Decision Record mit Referenzdaten, kein erfundener Speedup. EnTT nur Präferenz.

**Benötigt:** `CORE-00 · CORE-P01a · Core-/ECS-Baseline und Contract-Fixtures erfassen` · `CORE-01 · CORE-P02c · Nicht mutierende Component Reads und Store-Registrierung trennen` · `CORE-00 · CORE-P01b · Tatsächliche ECS-/Application-Consumer und Pointer-Lifetimes inventarisieren`

↳ [ENG · P1 · CORE-02 · CORE-P05b · Gewähltes ECS-Backend über stabile World-Fassade und Storage Policies anbinden](../tasks/CORE.md#eng-634562d8)
Hash-Map-Pointer bleiben bei Rehash anders stabil als dichtes Storage; zerstörte Entity scannt alle Stores. Backend-Migration darf gültige Lifecycle-Eigenschaften nicht still ändern.
Abnahme: CORE-T01–T09; nur ausgewähltes Backend produktiv, kein ungemessener Rewrite.

**Benötigt:** `CORE-02 · CORE-P05a · Hash Map, EnTT und Flecs unter identischem ECS-Workload vergleichen` · `CORE-01 · CORE-P02d · Transaktionalen Entity Builder und Component-Lifetime-Contract entwickeln`

---

### CORE-03 · 🔎 Queries & Structural Changes

**Ziel:** Read-/Write-Views, Change Tracking, Command Buffer, Hierarchie.

**Abnahme:** Queries korrekt, Mutationen nur an gültiger Commit-Grenze.

↳ [ENG · P1 · CORE-03 · CORE-P05c · Typisierte ECS Queries, Read-/Write-Views und Filter implementieren](../tasks/CORE.md#eng-c5d59d76)
World API besitzt nur Create/Destroy/Alive und Einzelkomponentenzugriffe, keine allgemeine View. Get liefert raw pointer; parallele Iteration noch nicht sicher.
Abnahme: CORE-T08/T09/T11; korrekte Ergebnismengen, definierte Referenzgültigkeit, gemessener Query-Dispatch.

**Benötigt:** `CORE-02 · CORE-P05b · Gewähltes ECS-Backend über stabile World-Fassade und Storage Policies anbinden`

↳ [ENG · P1 · CORE-03 · CORE-P06a · Component Change Tracking und Mutation Epoch einführen](../tasks/CORE.md#eng-c5e6f6d6)
Raw mutable getComponent-Pointer können nicht automatisch Dirty State melden; Renderer-/Physics-Consumers sollen nur bestätigte geänderte Daten extrahieren.
Abnahme: CORE-T08/T09/T10/T34; keine verlorenen Änderungen, kein falscher sauberer Status bei raw Writes.

**Benötigt:** `CORE-03 · CORE-P05c · Typisierte ECS Queries, Read-/Write-Views und Filter implementieren`

↳ [ENG · P1 · CORE-03 · CORE-P06b · Bounded Entity Command Buffers und deterministischen Structural Commit entwickeln](../tasks/CORE.md#eng-c6e89418)
Direkte create/add/remove/destroy API ohne Deferred Mutation. Parallel iteration und Strukturänderung können Storage und Pointer invalidieren.
Abnahme: CORE-T06/T10/T11/T21/T34; deterministische strukturelle Ergebnisse, kein Teil-Commit.

**Benötigt:** `CORE-01 · CORE-P02d · Transaktionalen Entity Builder und Component-Lifetime-Contract entwickeln` · `CORE-03 · CORE-P05c · Typisierte ECS Queries, Read-/Write-Views und Filter implementieren` · `CORE-03 · CORE-P06a · Component Change Tracking und Mutation Epoch einführen`

↳ [ENG · P1 · CORE-03 · CORE-P06c · World-lokale Entity-Hierarchie und Dirty Transform Evaluation schneiden](../tasks/CORE.md#eng-33dd1ef3)
Kompakte TransformComponent ohne allgemeinen Parent/Child-Vertrag. Animation besitzt vorbereitete Skeleton-Hierarchie; WorldDocument besitzt authored Transform-Daten. Keine zweite Skeleton-/World-Serialisierung.
Abnahme: CORE-T12/T13/T33; Reparent/Destroy/Dirty-Propagation reproduzierbar. WORLD-Authoring folgt später.

**Benötigt:** `CORE-03 · CORE-P06b · Bounded Entity Command Buffers und deterministischen Structural Commit entwickeln` · `CORE-03 · CORE-P06a · Component Change Tracking und Mutation Epoch einführen`

---

### CORE-04 · 🧠 Lifetime & Memory

**Ziel:** Handle/Lease, PMR, Tracking Resource, bounded Scratch.

**Abnahme:** Sichere Lifetimes und explizite Speicher-/Fallback-Budgets.

↳ [ENG · P1 · CORE-04 · CORE-P07a · Gemeinsame Handle-, Borrow-, Lease- und Retirement-Konventionen definieren](../tasks/CORE.md#eng-18ba151c)
ECS local index/gen, Physics world/index/gen, Renderer MeshResourceHandle, AST String IDs und ANM raw refs sind verschiedene Verträge. AST/RND behalten konkrete Resource-Ownership.
Abnahme: CORE-T01/T03/T08/T19/T20/T33; keine use-after-free oder falsche Cross-World-Zugriffe im Testprofil.

**Benötigt:** `CORE-01 · CORE-P02b · Entity Generation Wrap, Slot-Kapazität und Retirement definieren` · `CORE-01 · CORE-P02a · World-übergreifende Entity-Referenzen und World Epoch absichern`

↳ [ENG · P1 · CORE-04 · CORE-P07b · CPU Memory Domains und Tracking Resource als gemeinsame Basis etablieren](../tasks/CORE.md#eng-68e98823)
Keine allgemeine CPU Memory Resource im untersuchten Core; Jolt verwendet 8 MiB TempAllocator mit Malloc-Fallback; RND VMA optional nur Staging. Bestehende Subsystembudgets bleiben fachlich getrennt.
Abnahme: CORE-T21/T22; Memory-Domain-Counters nachvollziehbar und Kapazitätsfehler testbar.

**Benötigt:** `CORE-00 · CORE-P01a · Core-/ECS-Baseline und Contract-Fixtures erfassen`

↳ [ENG · P1 · CORE-04 · CORE-P07c · Bounded Tick-/Frame-/Worker Scratch und Pool-/Page-Verträge implementieren](../tasks/CORE.md#eng-d4d6f9a2)
Pose, Physics und Net nutzen spezialisierte Vectors und Scratch. Core soll gemeinsame CPU-Lifetimes bereitstellen; konkrete Payloads bleiben bei Fachsystemen.
Abnahme: CORE-T07/T21/T22; keine ungeplanten Heap-Fallbacks im vereinbarten Normalprofil. Memory Peaks gemessen, nicht angenommen.

**Benötigt:** `CORE-04 · CORE-P07b · CPU Memory Domains und Tracking Resource als gemeinsame Basis etablieren` · `CORE-04 · CORE-P07a · Gemeinsame Handle-, Borrow-, Lease- und Retirement-Konventionen definieren`

---

### CORE-05 · ⚙️ Job System

**Ziel:** Scheduler-Pilot, Dependencies, Scope, Lanes und erste Worker.

**Abnahme:** Ein ausgewählter Backend-Vertrag, sichere Cancellation/Completion.

↳ [ENG · P1 · CORE-05 · CORE-P08a · Gemeinsame Job-Fassade und enkiTS-/Taskflow-Pilot benchmarken](../tasks/CORE.md#eng-1832aa39)
Spezialisierte std::jthread, std::async, Capture-Thread und SingleThreaded Jolt vorhanden; kein allgemeiner Scheduler nachgewiesen. enkiTS erster Kandidat, Taskflow Vergleich.
Abnahme: CORE-T18/T19/T20/T34; reproduzierbarer Vergleich und Decision Record; Bibliothek noch nicht gewählt.

**Benötigt:** `CORE-00 · CORE-P01a · Core-/ECS-Baseline und Contract-Fixtures erfassen` · `CORE-04 · CORE-P07a · Gemeinsame Handle-, Borrow-, Lease- und Retirement-Konventionen definieren` · `CORE-04 · CORE-P07b · CPU Memory Domains und Tracking Resource als gemeinsame Basis etablieren`

↳ [ENG · P1 · CORE-05 · CORE-P08b · Job Dependencies, Scope, Cancellation und Completion sicher ausführen](../tasks/CORE.md#eng-a02c2206)
Worker-Lifetimes sind bisher individuell; Capture backpressure, asset release/acquire+join und sky future warten. Allgemeine Abhängigkeiten, stale publication und failure paths fehlen.
Abnahme: CORE-T18/T19/T20/T21/T34; keine unkontrollierten Wait-Zyklen oder Zugriffe nach Freigabe.

**Benötigt:** `CORE-05 · CORE-P08a · Gemeinsame Job-Fassade und enkiTS-/Taskflow-Pilot benchmarken` · `CORE-04 · CORE-P07c · Bounded Tick-/Frame-/Worker Scratch und Pool-/Page-Verträge implementieren` · `CORE-04 · CORE-P07a · Gemeinsame Handle-, Borrow-, Lease- und Retirement-Konventionen definieren`

↳ [ENG · P1 · CORE-05 · CORE-P08c · Critical/Background/IO-Lanes und Thread-Affinity trennen](../tasks/CORE.md#eng-b9b59ae3)
Blocking IO kann kritische Worker belegen. FrameCapture wartet absichtlich auf freien Buffer; keine Verlustfreiheit für normalen Gameplay-Frame versprechen. Platform/Renderer besitzen eigene Thread-Affinity.
Abnahme: CORE-T19/T20/T21/T34; kritische Jobs bleiben innerhalb nachgewiesener Budgetgrenzen, Capture-Policy unverändert.

**Benötigt:** `CORE-05 · CORE-P08b · Job Dependencies, Scope, Cancellation und Completion sicher ausführen`

↳ [ENG · P1 · CORE-05 · CORE-P08e · Sky- und Capture-Worker an Core-Lifetime und Lane-Verträge anbinden](../tasks/CORE.md#eng-447ceef4)
VulkanMaterialTextures::skyJob nutzt std::async mit immutable Source, stale Future discard und wait beim Cleanup. VulkanFrameCapture hat bounded Staging Buffer, Writer und verlustfreie Backpressure.
Abnahme: CORE-T19/T20/T21; keine stale resource publication, keine Änderung des Capture-Ergebnisvertrags.

**Benötigt:** `CORE-05 · CORE-P08c · Critical/Background/IO-Lanes und Thread-Affinity trennen` · `CORE-04 · CORE-P07a · Gemeinsame Handle-, Borrow-, Lease- und Retirement-Konventionen definieren`

---

### CORE-06 · 🔀 System Graph

**Ziel:** Resource Access, Dependency Graph, deterministischer Commit.

**Abnahme:** Serial/Parallel-Parität; keine Race- oder impliziten Mutationseffekte.

↳ [ENG · P1 · CORE-06 · CORE-P06d · System Registry und typisierte Component-/Resource-Access-Descriptors entwickeln](../tasks/CORE.md#eng-fe0f3a8f)
ECS kennt keine Systems; GameApp/MatchArena rufen konkrete Systeme direkt auf. SRV besitzt autoritative Tick-Phasen, GPL Semantik; CORE definiert allgemeine Infrastruktur.
Abnahme: CORE-T09/T11/T18/T34; gültiger Graph ohne Konflikte, keine zweite Gameplay-Phase oder Server-Clock.

**Benötigt:** `CORE-03 · CORE-P05c · Typisierte ECS Queries, Read-/Write-Views und Filter implementieren` · `CORE-03 · CORE-P06b · Bounded Entity Command Buffers und deterministischen Structural Commit entwickeln` · `CORE-05 · CORE-P08b · Job Dependencies, Scope, Cancellation und Completion sicher ausführen`

↳ [ENG · P1 · CORE-06 · CORE-P06e · System Graph Execution, Parallel Batches und deterministischen Publish-Vertrag implementieren](../tasks/CORE.md#eng-9f23abff)
Job Scheduler allein kennt keine ECS Read/Write-Konflikte. Gameplay-Konflikte bleiben GPL/NET, Core koordiniert strukturelle Reihenfolge.
Abnahme: CORE-T10/T11/T18/T34; deterministischer State im definierten Profil, kein Cross-Platform-Bitwise-Versprechen.

**Benötigt:** `CORE-06 · CORE-P06d · System Registry und typisierte Component-/Resource-Access-Descriptors entwickeln` · `CORE-05 · CORE-P08c · Critical/Background/IO-Lanes und Thread-Affinity trennen` · `CORE-04 · CORE-P07c · Bounded Tick-/Frame-/Worker Scratch und Pool-/Page-Verträge implementieren`

↳ [ENG · P1 · CORE-06 · CORE-P06f · Generische bounded Command-/Event-/Snapshot-Übergabe definieren](../tasks/CORE.md#eng-b695ac21)
ConfigReloadEvent, Physics Contacts, Movement, ANM, NET und GPL besitzen eigene Result Types. CORE liefert nur Queue/Lifetime und Veröffentlichung, keine neue Gameplay Event Identity.
Abnahme: CORE-T10/T11/T19/T21/T34; GPL/NET/MOV Event-ID-Verträge bleiben kanonisch.

**Benötigt:** `CORE-03 · CORE-P06b · Bounded Entity Command Buffers und deterministischen Structural Commit entwickeln` · `CORE-05 · CORE-P08b · Job Dependencies, Scope, Cancellation und Completion sicher ausführen` · `CORE-04 · CORE-P07a · Gemeinsame Handle-, Borrow-, Lease- und Retirement-Konventionen definieren`

---

### CORE-07 · ⏱️ Application Runtime

**Ziel:** Tick/Frame Context, Phase, Lifecycle, Services.

**Abnahme:** MOV PrePoll/SRV Tick-Policy konsistent, safe stop und cleanup.

↳ [ENG · P0 · CORE-07 · CORE-P04b · Tick-/Presentation-Kontexte und Client-Phasen kompatibel trennen](../tasks/CORE.md#eng-9a59dc87)
Application FrameContext enthält variable delta, fixedDelta, alpha; alpha wird erst nach Tick-Schleife aktualisiert. MOV-08 besitzt Pre-Simulation-Input-Phase, SRV-02 besitzt absolute Deadline/Catch-up und gemeinsames Timing Profile.
Abnahme: CORE-T14/T15/T16 und MOV/SRV-Tests; gleiche 60-Hz-Baseline, keine Renderarbeit im Headless Scheduler.

**Benötigt:** `CORE-01 · CORE-P04a · Fixed-Step-Konfiguration und Clock-Eingaben endlich und begrenzt validieren`

↳ [ENG · P0 · CORE-07 · CORE-P04c · Threadsicheren Application Stop und exception-safe Lifecycle sicherstellen](../tasks/CORE.md#eng-0f5666b1)
Application stopRequested_ ist bool, Prüfung nur äußerer Loop. onShutdown wird bei Callback Exception übersprungen; GameApp destructor stop/join und jthread-last schützen lokal.
Abnahme: CORE-T16/T17/T19/T20; kein dangling worker, expliziter Cleanup-Status. Kein Claim bereits behobener Engine-Fehler.

**Benötigt:** `CORE-01 · CORE-P04a · Fixed-Step-Konfiguration und Clock-Eingaben endlich und begrenzt validieren`

↳ [ENG · P1 · CORE-07 · CORE-P04d · Runtime Service Registry und Startup-/Shutdown-Dependencies organisieren](../tasks/CORE.md#eng-c076a1cd)
Application Delegate und GameApp besitzen viele Services als Members. Core besitzt keine allgemeine Service-Dependency-Graph-Initialisierung. Vorhandene RAII-Lifetimes bleiben gültig.
Abnahme: CORE-T17/T18/T20; nachvollziehbarer Lifecycle ohne implizite Renderabhängigkeit.

**Benötigt:** `CORE-07 · CORE-P04c · Threadsicheren Application Stop und exception-safe Lifecycle sicherstellen` · `CORE-05 · CORE-P08b · Job Dependencies, Scope, Cancellation und Completion sicher ausführen`

---

### CORE-08 · 📄 Config & Serialization

**Ziel:** Typed Documents, Watcher, Last Known Good, Reflection.

**Abnahme:** Strikte Datenverträge und versionierte Schema-Migration, kein Teil-Commit.

↳ [ENG · P0 · CORE-08 · CORE-P03c · Typisierte Config Documents mit kollisionsfreier Legacy-Path-Fassade entwickeln](../tasks/CORE.md#eng-f11a56a6)
ConfigDocument flattening verliert string/number/bool/null und leere arrays/objects; dotted keys und nested keys können kollidieren, duplicate insert_or_assign überschreibt. glTF nutzt values()/arrayIndicesFromKeys.
Abnahme: CORE-T23–T27/T30; JSON Typen und leere Container bleiben erhalten, keine Regression bestehender glTF/Config-Consumer.

**Benötigt:** `CORE-01 · CORE-P03b · JSON-Grammatik, Unicode, Limits und numerische Konvertierung absichern`

↳ [ENG · P1 · CORE-08 · CORE-P03d · File Change Tracker mit Subscription Ownership und bounded Polling härten](../tasks/CORE.md#eng-26824f5a)
FileSystem lexically_normal().generic_string, exists/size/mtime. ConfigRegistry unwatch entfernt Pfad auch bei mehreren Namen, rewatch kann alten Pfad weiter verfolgen. Poll 250 ms, keine eindeutige Fehler-/Contentrevision.
Abnahme: CORE-T29/T28/T30; unwatch eines Consumers entfernt keine gültige andere Subscription.

**Benötigt:** `CORE-01 · CORE-P03a · Allgemeines readTextFile gegen Seek-/Größen-/Short-Read-Fehler härten`

↳ [ENG · P0 · CORE-08 · CORE-P03e · ConfigRegistry Last Known Good und transaktionale Publication einführen](../tasks/CORE.md#eng-98b3b884)
ConfigRegistry::reload setzt entry.loaded=false bei Read/Parse-Fehler, find liefert dann nullptr; bisheriges Document ist zwar eventuell erhalten, nicht mehr abrufbar. 250-ms-Polling und synchrones parse auf Framepfad.
Abnahme: CORE-T30/T29/T19; letzter gültiger Stand verfügbar, Fehler separat sichtbar; keine automatische Match-Pin-Mutation.

**Benötigt:** `CORE-08 · CORE-P03c · Typisierte Config Documents mit kollisionsfreier Legacy-Path-Fassade entwickeln` · `CORE-08 · CORE-P03d · File Change Tracker mit Subscription Ownership und bounded Polling härten` · `CORE-04 · CORE-P07a · Gemeinsame Handle-, Borrow-, Lease- und Retirement-Konventionen definieren`

↳ [ENG · P1 · CORE-08 · CORE-P09a · Stabile Component Schema IDs und Property Reflection Registry entwickeln](../tasks/CORE.md#eng-52df5ff5)
World stores keyed by type_index(typeid(T)); local runtime identity ist kein dauerhafter Schema-/Wire-Key. Studio braucht gemeinsame Daten- und Edit-Contracts.
Abnahme: CORE-T31/T32; stabile schema/field IDs unabhängig vom typeid hash und C++ Layout; NET Wire-Schemas bleiben getrennt.

**Benötigt:** `CORE-08 · CORE-P03c · Typisierte Config Documents mit kollisionsfreier Legacy-Path-Fassade entwickeln` · `CORE-01 · CORE-P02d · Transaktionalen Entity Builder und Component-Lifetime-Contract entwickeln`

↳ [ENG · P1 · CORE-08 · CORE-P09b · Versionierte Component Serialization und Schema Migration bereitstellen](../tasks/CORE.md#eng-e473ac1b)
WorldJson besitzt strikt versionierte authored World-Schemas; NET besitzt separate Snapshot-Deltas. Allgemeines Component Schema fehlt. Keine Struct-Memory-Dumps oder automatische Replikation.
Abnahme: CORE-T31/T32/T33/T34; NET Codec bleibt Owner seines Wire-Formats; WORLD besitzt spätere Prefab-/Map-Serialisierung.

**Benötigt:** `CORE-08 · CORE-P09a · Stabile Component Schema IDs und Property Reflection Registry entwickeln` · `CORE-08 · CORE-P03c · Typisierte Config Documents mit kollisionsfreier Legacy-Path-Fassade entwickeln` · `CORE-03 · CORE-P06b · Bounded Entity Command Buffers und deterministischen Structural Commit entwickeln`

---

### CORE-09 · 🧱 Engine Module Boundaries

**Ziel:** Core/ECS Targets, private Backend Dependencies.

**Abnahme:** Headless- und installierter SDK-Consumer, kompatible Engine-Fassade.

↳ [ENG · P1 · CORE-09 · CORE-P10a · Core-/ECS-Buildgrenzen und öffentliche Backend-Fassade vorbereiten](../tasks/CORE.md#eng-6a0def20)
CMakeLists enthält Subsystem-Sources in novacore_engine STATIC, Novacore::Engine Alias; SRV-05 besitzt Server-only Target-Abhängigkeiten. Nicht automatisch alle Render-Objekte im Binary.
Abnahme: CORE-T07/T09/T31; G6 SDK Consumer, tatsächliche Binary-Abhängigkeiten gemessen; kein Pin-Update ohne Freigabe.

**Benötigt:** `CORE-02 · CORE-P05b · Gewähltes ECS-Backend über stabile World-Fassade und Storage Policies anbinden` · `CORE-05 · CORE-P08a · Gemeinsame Job-Fassade und enkiTS-/Taskflow-Pilot benchmarken` · `CORE-08 · CORE-P09a · Stabile Component Schema IDs und Property Reflection Registry entwickeln` · `SRV-05 · SRV-P05a · Engine Target-Abhängigkeiten und Server-only Build-Grenzen schneiden`

---

### CORE-10 · 🛠️ Studio & Diagnostics

**Ziel:** Trace, Memory, Job, ECS und Schema Inspector.

**Abnahme:** Echte Daten, kontrollierte Edit-Policy, native Studio-Abnahme separat.

↳ [ENG · P1 · CORE-10 · CORE-P10b · Gemeinsame Trace-/Metrics-API und CPU Critical Path messen](../tasks/CORE.md#eng-1fb8628e)
GameApp::MatchPhaseTimer ist RAII-Timer; RenderCpuTimings/RenderGpuTimings unterscheiden attempted/submitted/completed. Vorhandene NET/SRV/ANM/RND Telemetry weiterverwenden.
Abnahme: CORE-T21/T34; reale Messwerte, P99 Framework Overhead Kandidat ≤0,15 ms im definierten Client-Workload, nicht gemessen.

**Benötigt:** `CORE-04 · CORE-P07b · CPU Memory Domains und Tracking Resource als gemeinsame Basis etablieren` · `CORE-05 · CORE-P08b · Job Dependencies, Scope, Cancellation und Completion sicher ausführen`

↳ [ENG · P1 · CORE-10 · CORE-P10c · Strukturierte Logs, Error-Kategorien und bounded Sinks entwickeln](../tasks/CORE.md#eng-40169011)
Logger Singleton synchron unter Mutex nach std::cout. ECS Exceptions, IO optional, Config error offsets, World optional string, Asset exception_ptr. SRV-08 besitzt Server-spezifischen Exporter.
Abnahme: CORE-T17/T20/T21; kein unkontrolliertes Log-Wachstum, Fehler von normalen misses unterscheiden.

**Benötigt:** `CORE-10 · CORE-P10b · Gemeinsame Trace-/Metrics-API und CPU Critical Path messen` · `CORE-07 · CORE-P04c · Threadsicheren Application Stop und exception-safe Lifecycle sicherstellen` · `CORE-06 · CORE-P06f · Generische bounded Command-/Event-/Snapshot-Übergabe definieren`

---

### CORE-11 · 🔗 Subsystem Integration

**Ziel:** Gemeinsame Fachsystem-Ports und Consumer-Migration.

**Abnahme:** Keine zweite Job-/Memory-/World-Runtime; Fach-Gates erhalten.

↳ [ENG · P1 · CORE-11 · CORE-P06g · Gemeinsame System Graph-/Snapshot-Verträge an Fachsystem-Ports pilotieren](../tasks/CORE.md#eng-5f640952)
SRV-03 besitzt deterministische advanceMatch-Phasen; GPL-03/08 eigene Gameplay Ports; ANM und PHY haben spezialisierte Jobs. CORE liefert Framework, keine zweite Simulation.
Abnahme: CORE-T11/T18/T20/T33/T34; fachliche Implementierungen in vorhandenen SRV/PHY/ANM/NET-Tasks, kein Zwang zur Vollmigration.

**Benötigt:** `CORE-06 · CORE-P06e · System Graph Execution, Parallel Batches und deterministischen Publish-Vertrag implementieren` · `CORE-06 · CORE-P06f · Generische bounded Command-/Event-/Snapshot-Übergabe definieren` · `CORE-04 · CORE-P07a · Gemeinsame Handle-, Borrow-, Lease- und Retirement-Konventionen definieren` · `CORE-08 · CORE-P09a · Stabile Component Schema IDs und Property Reflection Registry entwickeln`

---

### CORE-12 · 🏁 Production Acceptance

**Ziel:** Regression, Sanitizer, Benchmark, SDK, Game und Studio.

**Abnahme:** Alle definierten G1–G8 nachweisbar; keine ungemessene FPS-Zusage.

↳ [ENG · P0 · CORE-12 · CORE-P01c · Core-/ECS-Contract, Benchmark, Sanitizer und SDK-Acceptance durchführen](../tasks/CORE.md#eng-ca416fc3)
Vorhandene novacore_smoke_tests testWorldLifetime, FixedStep, FileChange, Config, Registry; Ubuntu 22/22 und SDK 1/1 sind frühere CI-Nachweise, keine CORE-Neuprüfung.
Abnahme: CORE-T01–34; reproduzierbare Core-Evidenz, gemessene Kapazitäts-/Memory-/Performancegrenzen, keine fiktiven Ergebnisse.

**Benötigt:** `CORE-06 · CORE-P06e · System Graph Execution, Parallel Batches und deterministischen Publish-Vertrag implementieren` · `CORE-07 · CORE-P04d · Runtime Service Registry und Startup-/Shutdown-Dependencies organisieren` · `CORE-08 · CORE-P09b · Versionierte Component Serialization und Schema Migration bereitstellen` · `CORE-08 · CORE-P03e · ConfigRegistry Last Known Good und transaktionale Publication einführen` · `CORE-09 · CORE-P10a · Core-/ECS-Buildgrenzen und öffentliche Backend-Fassade vorbereiten` · `CORE-10 · CORE-P10b · Gemeinsame Trace-/Metrics-API und CPU Critical Path messen` · `CORE-10 · CORE-P10c · Strukturierte Logs, Error-Kategorien und bounded Sinks entwickeln` · `CORE-11 · CORE-P06g · Gemeinsame System Graph-/Snapshot-Verträge an Fachsystem-Ports pilotieren` · `CORE-05 · CORE-P08e · Sky- und Capture-Worker an Core-Lifetime und Lane-Verträge anbinden`

---

### 🔗 Bereits vorhandene kanonische Tasks (CORE Consumer-Ergänzungen)

Die Aufgaben behalten native IDs, Status, Prioritäten und bisherige Abhängigkeiten. Nur konkrete zusätzliche Prüfschritte bzw. notwendige neue CORE-Prerequisites sind ergänzt.

↳ [HQ · P0 · Revisionsregister vor Consumer-Test aktualisieren](../../INTEGRATION.md#hq-3d61414d)
Vor CORE-Consumer-Abnahme die exakten Engine-/Game- und UI-Pins plus gewähltes ECS-/Job-/JSON-Backend, Build-/Compiler-Flags und Revisionsnachweise erfassen; kein automatischer Repin.

↳ [ENG · P2 · B5/B6 Pass- und Frame-Orchestrierung schneiden](../tasks/BASE.md#eng-0b67fe15)
Core Runtime Phasen und immutable Render Extraction an bestehenden Pass-/Frame-Slice anbinden; GPU Barriers/Submission bleiben RND, keine zweite Rendergraph-Runtime.

↳ [ENG · P0 · RND-01 · GPU-Allokation, Speicherbudget und Retirement vereinheitlichen](../tasks/RND.md#eng-7a184f4b)
CPU Handle/Lease/Retirement-Konvention mit CORE-04 abgleichen; reale GPU Fence/Timeline Completion bleibt RND-Owner, kein Freigeben nur aufgrund von Frame Counter.

↳ [ENG · P0 · RND-02 · Mesh- und Textur-Uploads asynchron batchen](../tasks/RND.md#eng-484037e2)
Upload-Preparation nutzt gemeinsame CPU Job/IO-Lanes und bounded scratch; Vulkan-Queue und completion ausschließlich beim Renderer.

↳ [ENG · P0 · RND-02 · Asset-Streamer mit I/O, Decode und Residency verbinden](../tasks/RND.md#eng-94def849)
Core Background-/IO-Lane und Scope/Bytebudget konsumieren; AST besitzt decode/load plan und RND upload/residency. Keine konkurrierenden Pools.

↳ [ENG · P1 · RND-03 · Persistente Render Scene und GPU Instance Storage einführen](../tasks/RND.md#eng-c4827120)
Render Scene aus immutable ECS/Transform-Revisions extrahieren, Dirty Tracking nur bei gültigem Write-Vertrag; Render Instance Storage bleibt RND.

↳ [ENG · P1 · RND-05 · Frame Pacing, Dynamic Resolution und Postprocessing härten](../tasks/RND.md#eng-055604f3)
Client Timing und dropped-time/catch-up Telemetry mit CORE-07/MOV-08 verknüpfen; Frame Pacing und GPU/Present Policy bleiben RND.

↳ [ENG · P1 · RND-06 · First-/Third-Person Rendering und Skinning-Presentation optimieren](../tasks/RND.md#eng-f7ba1998)
Palette/Skinning-Arbeit konsumiert gemeinsame Job-/Scratch-/Lease-Verträge; GPU-Skinning und sichere GPU-Ressourcen bleiben RND/ANM.

↳ [ENG · P0 · AST-01 · AST-P02a · Checked Accessors und bounded File Reads](../tasks/AST.md#eng-e7594006)
Allgemeinen CORE bounded File Reader und typed Config Parser nutzen; AST checked accessor arithmetic/stride/range und glTF consumer tests bleiben hier. Keine doppelte File-Reader-Implementierung.

↳ [ENG · P0 · AST-01 · AST-P02b · Gemeinsame sichere Source- und URI-Auflösung](../tasks/AST.md#eng-8a0b275c)
CORE File Error/Path Identity mit sicherer AST URI-/VFS-Policy verbinden; lexically_normal allein ist keine sichere canonical Pfadprüfung.

↳ [ENG · P0 · AST-06 · Bounded VFS und asynchrones Range-Read-Interface entwickeln](../tasks/AST.md#eng-6abdf634)
VFS/Range-Read verwendet gemeinsamen bounded IO/Job-Lane-Vertrag mit Cancel/Bytebudget; AST bleibt Owner für Packages, Mounts und URI.

↳ [ENG · P0 · AST-07 · Typisierte Asset Handles, Revisionen und CPU-Leases entwickeln](../tasks/AST.md#eng-dd651d0b)
AST konkrete Asset Handles/Leases auf gemeinsamen CORE Handle/Weak/Borrow/Retire-Konventionen aufbauen; Revisionsbesitz bleibt AST.

↳ [ENG · P1 · AST-07 · Transaktionalen Reimport und Hot Reload mit Revision Swap entwickeln](../tasks/AST.md#eng-b3510e93)
Config Candidate vs ActiveRevision und Core safe publication/Job scopes konsumieren; AST transaktionaler Reimport, CPU-Leases und DDC bleiben Owner.

↳ [ENG · P0 · PHY-02 · Collider Store, generative Handles und World-Revisionsverträge entwickeln](../tasks/PHY.md#eng-7e494cde)
World identity/generation/epoch-Konvention aus CORE-01 verwenden, konkrete Collider Handle/WorldRevision bleiben PHY; EntityRef nicht mit Native Jolt ID vermischen.

↳ [ENG · P1 · PHY-08 · Physics Hot Data, Query Scratch und Batch-Queries benchmarken](../tasks/PHY.md#eng-5fbcd0c4)
Core PMR Tracking und bounded Tick-/Worker Scratch konsumieren; PHY query hot data und konkrete Batch-Query-Metriken bleiben hier.

↳ [ENG · P1 · PHY-08 · PHY-P09 · Thread-sichere Jolt Contact Capture und Job-System-Integration](../tasks/PHY.md#eng-ad0bb793)
Core Scheduler/Job Scope erst nach thread-safe raw contact capture und stabiler Merge-/Overflow-Policy anbinden. JobSystemSingleThreaded bis Abnahme beibehalten; kein direkter Switch.

↳ [ENG · P1 · PHY-08 · Fixed-Tick-, Substep- und Physics-Snapshot-Scheduler evaluieren](../tasks/PHY.md#eng-1986e358)
Finite Tick-/Clock-Konvention aus CORE nutzen; PHY Substeps und PhysicsSnapshot, SRV deadlines und MOV Client-Recovery bleiben getrennte Policies.

↳ [ENG · P0 · PHY-09 · Canonical Physics State, deterministische Hashes und historische Query-Snapshots](../tasks/PHY.md#eng-146543f4)
CORE World/Epoch/immutable snapshot und deterministic commit contracts nutzen; Same-build hash nicht mit cross-platform bitwise determinism gleichsetzen.

↳ [ENG · P0 · MOV-08 · MOV-P02c · Pre-Simulation-Input-Phase und Catch-up-Timing-Vertrag integrieren](../tasks/MOV.md#eng-eef2b91b)
CORE-07 Tick/PresentationContext und finite validation verwenden; MOV behält kanonischen Pre-Simulation-Input-Poll, event mapping und Client Catch-up. Kein zweiter PrePoll-/Scheduler-Task.

↳ [ENG · P0 · MOV-09 · MOV-P07a · Versioniertes, validiertes Movement Profile Asset definieren](../tasks/MOV.md#eng-baf0d5d9)
Movement Profile über typisierte Config/Schema Candidate-Validierung und safe publication anbinden, fachliche Movement-Werte und Match Compatibility bleiben MOV.

↳ [ENG · P1 · MOV-09 · Movement Events, Presentation Dedup und Animation-/Audio-Vertrag definieren](../tasks/MOV.md#eng-fc60e4e4)
CORE bounded Event-/Snapshot-Queues nutzen; MOV/NET Gameplay-/Presentation Event Identity und Dedup bleiben kanonisch.

↳ [ENG · P0 · NET-00 · NET-P01 · Packet-/Command-/Snapshot-Trace und Network-Metriken etablieren](../tasks/NET.md#eng-74e479b8)
Gemeinsame Core Trace Correlation und bounded Export nutzen; NET packet/command/snapshot metrics nicht mit Core Job-Zeiten verwechseln.

↳ [ENG · P1 · NET-07 · Network Entity-/Component-Registry und versionierte Owner-/Remote-Schemas](../tasks/NET.md#eng-eeca9008)
Stabile CORE ComponentTypeId/FieldId und versionierte Schema Registry referenzieren; Network ID und explizite owner/remote Wire Schemas bleiben NET. Keine automatische Reflection-Replication.

↳ [ENG · P1 · NET-07 · NET-P08b · Field-level Deltas, Packetization und bounded Snapshot Buffers](../tasks/NET.md#eng-1060967d)
Snapshot payloads/encode jobs verwenden Core bounded CPU memory und immutable publication; NET baseline/delta/packetization bleibt Owner.

↳ [ENG · P0 · SRV-01 · SRV-P02b · Generische Dedicated Runtime mit Simulation Delegate entwickeln](../tasks/SRV.md#eng-ecf5761f)
Core sichere Service-/Stop-Lifetime und generische Systemphasen verwenden; Dedicated Simulation Delegate bleibt SRV, kein Renderloop.

↳ [ENG · P0 · SRV-02 · SRV-P02c · Absoluten Fixed-Tick Scheduler mit bounded Catch-up entwickeln](../tasks/SRV.md#eng-8755321e)
CORE-01 finite dt und fake clock validation nutzen; SRV bleibt Owner für absolute deadlines, bounded catch-up und overload policy; keine zweite Server Clock.

↳ [ENG · P0 · SRV-02 · SRV-P07a · Gemeinsames Simulation Timing Profile mit Sekunden-zu-Ticks-Vertrag](../tasks/SRV.md#eng-6579f5ae)
Core TickContext und time domain Verträge mit diesem kanonischen Timing Profile koppeln; Sekunden-zu-Ticks und SRV/NET/MOV-Semantik nicht duplizieren.

↳ [ENG · P0 · SRV-03 · SRV-P06a · Isolierte MatchInstance und immutable Simulation Snapshots definieren](../tasks/SRV.md#eng-eaff4db6)
WorldId/Epoch und Core immutable state/lease conventions für MatchInstance verwenden; Map Cache/Match ownership bleibt SRV.

↳ [ENG · P1 · SRV-05 · SRV-P05a · Engine Target-Abhängigkeiten und Server-only Build-Grenzen schneiden](../tasks/SRV.md#eng-3e317ec3)
Core/ECS/IO Target-Slices und private Backend-Adapter mit bestehender SRV Headless-Build-Grenze abstimmen; Novacore::Engine und installed SDK erhalten. Kein paralleler Headless-Target-Rewrite.

↳ [ENG · P1 · SRV-06 · SRV-P08a · Server Memory Scope, Allocator-Budgets und High-Water Telemetrie definieren](../tasks/SRV.md#eng-612691ea)
Server/Match Memory Domain konsumiert Core TrackingResource, Arena/worker scratch und bounded upstream; SRV definiert konkrete budgets/RSS/soak.

↳ [ENG · P1 · SRV-07 · SRV-P08b · Single-writer Server Job- und Snapshot-Publish-Vertrag evaluieren](../tasks/SRV.md#eng-fede2200)
Gemeinsame Core Job-Fassade, single-writer system graph und immutable snapshot publication verwenden; SRV koordiniert Host-Scheduling, PHY-P09 bleibt Pflicht vor Jolt parallel.

↳ [ENG · P1 · SRV-08 · SRV-P08d · Structured Server Logs, bounded Exporter und aggregierbare Metriken anbinden](../tasks/SRV.md#eng-41304189)
Core structured log/trace und bounded sinks nutzen; SRV Exporter/health/SLO/aggregierbare Histogramme und Match Result Persistenz bleiben SRV.

↳ [ENG · P0 · SRV-08 · SRV-P03e · Stop-Token, Drain und RAII-Shutdown-Vertrag implementieren](../tasks/SRV.md#eng-cbdaae7b)
Core threadsafe Application Stop und exception-safe service lifetime nutzen; SRV besitzt Signal-/Drain-/Match Result-Policy, worker drain vor resource release.

↳ [ENG · P1 · SRV-11 · SRV-P09b · Autoritativen Headless Replay Runner und Checkpoint-Contract entwickeln](../tasks/SRV.md#eng-4d679af2)
Replay verwendet stable schema/World/Life IDs und Core deterministic system commit traces; SRV besitzt checkpoint/result und fachliche accepted commands.

↳ [ENG · P1 · ANM-03 · ANM-P04b · Immutable AnimationAsset und per-Actor Sampling/Pose State implementieren](../tasks/ANM.md#eng-298a29e9)
Immutable AnimationAsset und per-Actor contexts auf AST-Leases plus Core Borrow/Scope/Retire-Vertrag; Clip ownership bleibt ANM/AST.

↳ [ENG · P1 · ANM-08 · ANM-P08b · Pose Scratch, vorbereitete Indices und Dirty Subtree Evaluation benchmarken](../tasks/ANM.md#eng-2dd29127)
Pose Scratch, allocation metrics und per-worker resource nutzen CORE Memory-Domains; ANM besitzt vorbereitete Indices und Dirty Pose-Subtrees.

↳ [ENG · P1 · ANM-08 · ANM-P08d · Actor-basierte Animation Jobs an gemeinsamen Core-Scheduler anbinden](../tasks/ANM.md#eng-57ac8d86)
Kanonische ANM Actor Jobs konsumieren CORE JobScope/Dependency/parallelFor und Scratch; mutable actor context nicht teilen, keine konkurrierenden Worker Pools.

↳ [ENG · P0 · GPL-01 · GPL-P02b · Semantisch transaktionalen Gameplay-Reload an AST/Core anbinden](../tasks/GPL.md#eng-916b29a5)
Core typed Config/Last Known Good Publication verwenden; GPL fachliche Definition Validation und AST Revision-Swap bleiben separat.

↳ [ENG · P0 · GPL-02 · GPL-P02d · Typisierte Gameplay Definition Schemas und AST-Handles definieren](../tasks/GPL.md#eng-edcdf338)
Gameplay Definition Schemas und archetypes referenzieren stabile Component/Field IDs und Property metadata aus Core Reflection; AST handles und GPL semantics bleiben Owner.

↳ [ENG · P0 · GPL-03 · GPL-P01b · Schmalen GameplayTickContext und gemeinsame System-Ports definieren](../tasks/GPL.md#eng-fa7adce2)
GameplayTickContext mit CORE TickContext und System Access Descriptors verbinden; bestehende ECS- und kompakte Match-State-Adapter zulassen.

↳ [ENG · P0 · GPL-03 · GPL-P03c · Character-Archetype, Possession und Life-Generation-Vertrag schneiden](../tasks/GPL.md#eng-8652600d)
Core EntityBuilder/WorldId/Epoch und stable refs nutzen; Character LifeGeneration, Possession, Inventory-/Respawn-Regeln bleiben GPL/SRV.

↳ [ENG · P1 · GPL-07 · GPL-P07g · Gameplay Entity Factory und Prefab-Component-Vertrag vorbereiten](../tasks/GPL.md#eng-942bb6b5)
Core EntityBuilder/Structural Command und Reflection Schema für Gameplay Factory verwenden; WORLD/AST besitzen authored Prefabs, GPL Semantik.

↳ [ENG · P1 · GPL-08 · GPL-P08a · Typisierte Gameplay Result Events und immutable Commit Batches definieren](../tasks/GPL.md#eng-d1c73144)
CORE generische bounded queue/commit publication nutzen; GPL und NET besitzen typisierte semantische Events und Action IDs, kein zweiter Event Identity Contract.

↳ [ENG · P1 · GPL-09 · GPL-P09b · Gameplay Component Schemas auf gemeinsamer NET Registry definieren](../tasks/GPL.md#eng-af20ce34)
Gameplay Component Schemas auf Core stable Component/Field IDs und NET expliziten wire mappings aufbauen, nicht typeid/Memory layout serialisieren.

↳ [ENG · P1 · GPL-09 · GPL-P09d · Gameplay Runtime Hot Paths und bounded Ressourcenbudgets messen](../tasks/GPL.md#eng-5b452559)
Gameplay hot paths/active effects mit Core memory-domain/trace/queue metrics messen; GPL owns gameplay budgets and semantics.

↳ [NEM · P0 · AST-09 · AST-P06 · Game-Asset-Loading an gemeinsame Engine-Verträge migrieren](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/AST.md#nem-04d2ce63)
Bestehenden GameApp CPU-only jthread-Pfad zuerst als CORE Job-/IO-Consumer pilotieren; Stop/Join, release/acquire, abandoned cache und Main GPU Registrierung erhalten.

↳ [NEM · P0 · GPL-03 · GPL-P01c · Gemeinsame Gameplay-Systeme aus GameApp und MatchArena extrahieren](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/GPL.md#nem-63d5e887)
Gemeinsame Gameplay-Systeme über Core Ports und validierte World-/Component Access nutzen, nicht Duelist allein wegen Storage-Wechsel komplett neu schreiben.

**Gate-Details:** [02 · NovaCore Engine | QA, Benchmarks & Contracts](Abnahme.md) · [00 · Gemeinsame Integration & Revisionsregister](../../reference/Revisionsregister.md)

**CORE Keywords:** `CORE` · `roadmap` · `packages` · `native tasks` · `dependencies` · `production gates`

---

**🏷️ Keywords:** `Novacore` · `engine` · `roadmap` · `architecture`

---

<a name="kapitel-21"></a>

## 🧭 WLD-00–12 · World & Level Roadmap

**Geplant** · Die Phasen sind Planungsreihenfolge, keine Fristen. Abhängigkeiten werden über native Task-IDs gepflegt. 10 Agent-Packages, alle offenen Tasks (0 abgeschlossen).

- **WLD-00 · Baseline & World Diagnostics** · Inventar, exact revisions, limits, CI und gemeinsame Nysa-Trace-Baseline.
- **WLD-01 · Correctness Foundation** · Schema-/Pin-Parität, Collision, bounds, spawn, bounded reader und source protection.
- **WLD-02 · World Source & Hierarchy** · Persistent IDs, typed components, settings, parents, layers und migration.
- **WLD-03 · Prefab Technology** · Local IDs, instance overrides, nested DAG und parametric construction.
- **WLD-04 · World Cooking** · Shared AST recipes/DDC, staged gameplay/visual packages und immutable WorldResource.
- **WLD-05 · Spatial World Technology** · World bounds index, mesh-local BVH, cooked spatial ranges und exact query oracle.
- **WLD-06 · Partition & Streaming** · Cells, owner/overlap, prefetch, cancellation, leases und visual residency.
- **WLD-07 · Render World Integration** · Persistent RND scene, batch compatibility, material sharing, LOD/HLOD und optional room visibility.
- **WLD-08 · Terrain & Environment** · Tiles, seam, heightfield/mesh, species/seed, environment and surface regions.
- **WLD-09 · Gameplay World** · Typed markers, spawn/traversal profiles, manifest und actual headless consumer.
- **WLD-10 · Studio World Authoring** · Outliner, prefab/construction, picking, history, cell/terrain/environment inspectors, playtest.
- **WLD-11 · Map Migration & Pilots** · Frontier, Nysa, Helion mit source/consumer parity und working copies.
- **WLD-12 · Production Acceptance** · World contract, native roundtrip, 6v6 performance, lifecycle soak und owner gates.

### 🧩 Agent-Packages

| Package | Priorität | Auftrag |
| --- | --- | --- |
| WLD-P01 | P0 | Baseline und World Diagnostics |
| WLD-P02 | P0 | Schema-/Consumer-Parität und Collision |
| WLD-P03 | P0 | Authoring Source Protection und sichere Migration |
| WLD-P04 | P1 | Persistent World Objects und Prefabs |
| WLD-P05 | P1 | Spatial Structures und Picking |
| WLD-P06 | P1 | World Cell Cooking und Streaming |
| WLD-P07 | P1 | Geometry Instancing, Materials und LOD |
| WLD-P08 | P1 | Terrain, Foliage und Environment |
| WLD-P09 | P1 | Gameplay World und Match Compatibility |
| WLD-P10 | P2 | Studio Authoring und Production Acceptance |

### 🔗 Verantwortliche Arbeitspakete

### WLD-00 · Baseline & World Diagnostics

Inventar, exact revisions, limits, CI und gemeinsame Nysa-Trace-Baseline.

↳ [ENG · P0 · WLD-00 · WLD-P01a · World-Verträge und Map-Inventar als reproduzierbare Baseline erfassen](../tasks/WLD.md#eng-5f82c907)
WLD-T01/T02/T35; reproduzierbarer datierter Bericht, Counts gegen Fixtures und Quellen; keine ungeprüfte Performance-Behauptung.

### WLD-01 · Correctness Foundation

Schema-/Pin-Parität, Collision, bounds, spawn, bounded reader und source protection.

↳ [ENG · P0 · WLD-01 · WLD-P02a · World-Schema- und Consumer-Capabilities explizit verhandeln](../tasks/WLD.md#eng-8a00365f)
WLD-T01–04; Unsupported schema ohne Datenverlust; #128-/Pin-Aktualisierung nur nach eigenem Gate.

↳ [ENG · P0 · WLD-01 · WLD-P02b · Playable-, Collision-, Render- und Recovery-Bounds trennen](../tasks/WLD.md#eng-835a8343)
WLD-T15; mathematische Referenz und validierte Recovery Bounds; keine Änderung an bewusst getrenntem Hintergrund.

### WLD-02 · World Source & Hierarchy

Persistent IDs, typed components, settings, parents, layers und migration.

↳ [ENG · P1 · WLD-02 · WLD-P04a · Versioniertes World Source Model und stabile Object-Indizes definieren](../tasks/WLD.md#eng-8a659687)
WLD-T03–05/T15; kein typeid-/runtime-handle im dauerhaften Format; korrektes, transaktionales Load.

↳ [ENG · P1 · WLD-02 · WLD-P04b · Authored Hierarchies und Layer an CORE-Transformgraph anbinden](../tasks/WLD.md#eng-b38b9832)
WLD-T06/T07; korrekte Bounds/Render/Collision/Editor-Transforms ohne zweiten Evaluator.

↳ [ENG · P1 · WLD-02 · WLD-P04c · World-Settings und per-Consumer Validation Profiles kompilieren](../tasks/WLD.md#eng-8aec5e1e)
WLD-T02/T03/T13/T15/T32/T33; eindeutige Status statt Saved=Playable.

### WLD-03 · Prefab Technology

Local IDs, instance overrides, nested DAG und parametric construction.

↳ [ENG · P1 · WLD-03 · WLD-P04d · Persistente Prefab-Definitionen, lokale IDs und zulässige Overrides entwickeln](../tasks/WLD.md#eng-447f04cf)
WLD-T08/T09; zwei Instanzen eines Door/Room-Prefabs unabhängig; AST-09 bleibt Cooker-Owner.

↳ [ENG · P1 · WLD-03 · WLD-P04e · Parametrische Construction Definitions aus Room-/Wall-Tools ableiten](../tasks/WLD.md#eng-0442e934)
WLD-T11/T31; bisherige sieben-/achtteilige Room-Fixtures erhalten.

### WLD-04 · World Cooking

Shared AST recipes/DDC, staged gameplay/visual packages und immutable WorldResource.

↳ [ENG · P1 · WLD-04 · WLD-P06a · World-Cook-Rezepte und fachliche Dependency-/Invalidierungsregeln festlegen](../tasks/WLD.md#eng-e7e7445a)
WLD-T18/T19/T33; keine zweite AST-Cooking-/DDC-Runtime.

↳ [ENG · P1 · WLD-04 · WLD-P09a · Gameplay-/Visual-World-Package und getrennte Revisionsverträge spezifizieren](../tasks/WLD.md#eng-776a2f5e)
WLD-T19/T24/T33; manifest mismatch vor Playing erkennen; AST/SRV/NET Tasks bleiben kanonisch.

↳ [ENG · P1 · WLD-04 · WLD-P04f · Immutable WorldResource und transaktionale WorldInstance-Instanziierung schneiden](../tasks/WLD.md#eng-c345af49)
WLD-T08/T23/T24/T36; keine veralteten handles oder partial world publication.

### WLD-05 · Spatial World Technology

World bounds index, mesh-local BVH, cooked spatial ranges und exact query oracle.

↳ [ENG · P1 · WLD-05 · WLD-P05a · World-Bounds-Index und statische/räumliche Membership-Verträge definieren](../tasks/WLD.md#eng-96b21e4d)
WLD-T15/T20/T22; kein false negative in definierten konservativen Query-Fixtures.

↳ [ENG · P1 · WLD-05 · WLD-P05b · Shared mesh-lokale BVH für exakte Editor-Queries evaluieren](../tasks/WLD.md#eng-21ba53a2)
WLD-T20/T21; gleiches Ergebnis und definierte Toleranz, keine ungültige Mesh-Revision.

↳ [ENG · P1 · WLD-05 · WLD-P05c · World-Cook-Ranges und räumlich kohärente Geometry Clusters vorbereiten](../tasks/WLD.md#eng-f37a5128)
WLD-T20/T25/T27/T35; keine abgeschnittenen sichtbaren Dreiecke; keine zweite RND visibility implementation.

### WLD-06 · Partition & Streaming

Cells, owner/overlap, prefetch, cancellation, leases und visual residency.

↳ [ENG · P1 · WLD-06 · WLD-P06b · World-Cell-Schema, eindeutige Owner- und Overlap-Referenzen entwickeln](../tasks/WLD.md#eng-5a77b6a5)
WLD-T22/T24; jede authored Instanz genau einmal logisch vorhanden.

↳ [ENG · P1 · WLD-06 · WLD-P06c · World Cell Relevance und Prefetch als AST-Streaming-Consumer entwickeln](../tasks/WLD.md#eng-cf7064da)
WLD-T22/T23/T35; keine blockierende ungeplante IO während Playing; AST bleibt IO/Decode-Owner.

↳ [ENG · P1 · WLD-06 · WLD-P06d · Cell Residency und gemeinsame Asset-Leases über World-Lifecycle organisieren](../tasks/WLD.md#eng-05094b47)
WLD-T23/T24/T36; kein premature free oder unbemerkter gameplay collider unload.

### WLD-07 · Render World Integration

Persistent RND scene, batch compatibility, material sharing, LOD/HLOD und optional room visibility.

↳ [ENG · P1 · WLD-07 · WLD-P07a · World-Instance-Extraction an persistente RND Scene anbinden](../tasks/WLD.md#eng-32dc42eb)
WLD-T22/T25/T27/T35; RND Scene ist kanonischer Render-Owner.

↳ [ENG · P1 · WLD-07 · WLD-P07b · World Instance Batch Compatibility und RND-Consumer-Gates definieren](../tasks/WLD.md#eng-99116f30)
WLD-T25/T27/T35; keine ausgelassenen Draws, kein behaupteter FPS-Gewinn vor Messung.

↳ [ENG · P1 · WLD-07 · WLD-P07c · World Geometry Variant Profile und LOD-/HLOD-Übergangsverträge liefern](../tasks/WLD.md#eng-65f06e3e)
WLD-T28/T24/T35; keine LOD-Popping-/Visibility-Regression im definierten Profil.

↳ [ENG · P2 · WLD-07 · WLD-P07d · Room-/Portal- und konservative Visibility-Metadaten als Kandidat prüfen](../tasks/WLD.md#eng-ef326fb2)
WLD-T20/T27/T35; Entscheidung erst nach measured benefit, kein verpflichtender PVS-Rollout.

### WLD-08 · Terrain & Environment

Tiles, seam, heightfield/mesh, species/seed, environment and surface regions.

↳ [ENG · P1 · WLD-08 · WLD-P08a · Terrain Tile Source, Material Layers und Seam-Verträge definieren](../tasks/WLD.md#eng-0794215b)
WLD-T29; keine neue RND heightfield shader oder PHY solver Implementierung.

↳ [ENG · P1 · WLD-08 · WLD-P08b · Deterministische Foliage Species, Placement Masks und Cell Records definieren](../tasks/WLD.md#eng-aa55528e)
WLD-T30/T24/T35; deterministische placement und collision independence.

↳ [ENG · P1 · WLD-08 · WLD-P08c · Typed Environment-, Light- und Surface-Regionen als World-Verträge entwickeln](../tasks/WLD.md#eng-f81f8311)
WLD-T19/T32/T33/T35; keine zweite Atmosphere-/Material-Runtime.

### WLD-09 · Gameplay World

Typed markers, spawn/traversal profiles, manifest und actual headless consumer.

↳ [ENG · P1 · WLD-09 · WLD-P09b · Typed World Gameplay Markers und Archetype Mapping an GPL anbinden](../tasks/WLD.md#eng-f5a8d968)
WLD-T32/T33; neue Marker nicht automatisch als implementierte Game Mode Features deklarieren.

↳ [ENG · P1 · WLD-09 · WLD-P09c · Authored Spawn-/Traversal-Profile und Clearance-Reports bereitstellen](../tasks/WLD.md#eng-a094bcf2)
WLD-T13/T14/T32/T33; keine unabhängige Editor-KCC-Simulation.

### WLD-12 · Production Acceptance

World contract, native roundtrip, 6v6 performance, lifecycle soak und owner gates.

↳ [ENG · P0 · WLD-12 · WLD-P01b · World-Contract-, Cook-, Spatial- und Resource-Acceptance durchführen](../tasks/WLD.md#eng-af3ecbf5)
G1–G8; keine Produktionsfreigabe ohne alle erforderlichen fachlichen Gates.

### 🏁 Production Gates

- [ ] G1 · Baseline / Revisions
- [ ] G2 · Schema / Collision / Source
- [ ] G3 · Hierarchy / Prefab / Cook
- [ ] G4 · Spatial / Render / Residency
- [ ] G5 · Terrain / Environment
- [ ] G6 · Gameplay / Headless
- [ ] G7 · Native Studio / Roundtrip
- [ ] G8 · Scale / Production

**G1 · Baseline / Revisions:** Exact Engine/Game/UI pins, seven .map counts, Nysa metadata, Frontier fixture, existing CI evidence; WLD-T01/02/35.

**G2 · Schema / Collision / Source:** WLD-T01–05/T10–18; supported schema, explicit proxies, spawn/clearance and protected source.

**G3 · Hierarchy / Prefab / Cook:** WLD-T06–09/T19/T31; stable IDs, typed properties, reproducible staged outputs and closure.

**G4 · Spatial / Render / Residency:** WLD-T20–28; conservative oracle, no stale publication, shared geometry, RND batch/LOD and gameplay fully resident.

**G5 · Terrain / Environment:** WLD-T29/30; seam, support/feel, seed stability, visual parity, no unintended collision change.

**G6 · Gameplay / Headless:** WLD-T13/14/24/32/33; exact manifest, no render assets, server-ready, actual local/match consumer.

**G7 · Native Studio / Roundtrip:** WLD-T16/17/31/34; reproduce current native failure, save/reopen/cook/play actual executable, HiDPI/Owner separate.

**G8 · Scale / Production:** WLD-T35/36; 1/2/12 players, actual CPU/GPU/bytes, 165 FPS target and world load/unload soak; no release claim from static tests.

WLD-P10 Gesamtpaket späterer Ausbau P2; konkrete native Roundtrip-/Production-Blocker P0, ohne Änderung bereits bestehender Status. Frontier als kleiner modularer Pilot, Nysa komplexer Cell/Terrain Pilot, Helion zweiter Multiplayer-Consumer. Vollständige Collision vor Matchbeginn; visual streaming nur presentation. Kein Big-Bang-Rewrite.

---

<a name="kapitel-22"></a>

## 🎧 AUD · Roadmap & Agent-Packages

**Geplant** **Audit 06.12.2026**

> **🧭 Reihenfolge**
>
> Phasen sind technische Abhängigkeiten, keine Termine. P0 Legacy-Korrektheit und Baseline zuerst. Neue Runtime-Tasks nutzen bestehende AST/CORE/MOV/NET/PHY/WLD-Verträge; optionale HRTF/Voice/Acoustics R&D haben eigene Evaluations-Gates.

- **AUD-00 · Baseline & Diagnostics** · Reproduzierbare aktuelle Code-/Device-/Cue-Baseline, Trace und offene Hardware-Gates.
- **AUD-01 · Correctness Foundation** · Event-Identity, Legacy Voice Selection, Preemption, Reset und Device Failure absichern.
- **AUD-02 · Audio Runtime & Backend** · SDL Referenz, miniaudio Evaluation, Backend-Fassade und Null/Offline.
- **AUD-03 · Real-time Processing** · Sample Clock, Bounded Queues, vorallokierte Buffers, Callback und Device State Machine.
- **AUD-04 · Audio Asset Pipeline** · Decoder, SoundEvent, Provenance, AST Cooking und gemeinsame Resident Clips.
- **AUD-05 · Voice Management & Mixing** · Voice Handles, Concurrency, Virtualisierung, Buses, DSP und Settings.
- **AUD-06 · Spatial Audio** · Listener/Emitters, Coordinate Adapter, Attenuation, Stereo und optional HRTF.
- **AUD-07 · Gameplay & Movement Audio** · Surface, bestätigte Kontakte, Movement Loops und Action Timeline.
- **AUD-08 · Acoustic World** · Acoustic Materials, Queries, Rooms, Reverb und optionale Probe Bakes.
- **AUD-09 · Environment & Streaming** · Ambient Regions, Decoder Streaming, Cell Residency, optionale Music.
- **AUD-10 · Network Audio** · Gemeinsame NET Events/Timeline, Remote Emitters, später separater Voice Chat.
- **AUD-11 · Studio Audio Authoring** · Content-/World-/Diagnostics-Views, SoundEvent und tatsächliche Preview.
- **AUD-12 · Production Acceptance** · Offline/Device/Hörtests, 6v6, Soak, Performance, Studio-to-Game.

### Agent-Packages
| Package | Priorität | Scope |
| --- | --- | --- |
| AUD-P01 | P0 | Baseline, Device Smoke & Diagnostics |
| AUD-P02 | P0 | Event Correctness & Prediction |
| AUD-P03 | P0 | Runtime & Backend Evaluation |
| AUD-P04 | P0 | Real-time Processing & Device Recovery |
| AUD-P05 | P1 | Assets, Mixer & Voice Management |
| AUD-P06 | P1 | 3D Spatialization & HRTF |
| AUD-P07 | P1 | Movement, Surface & Character Audio |
| AUD-P08 | P1 | Acoustic World & Environment |
| AUD-P09 | P1 | Remote Audio & Streaming |
| AUD-P10 | P2 | Studio & Production Acceptance |

---

### AUD-00 · Baseline & Diagnostics

Reproduzierbare aktuelle Code-/Device-/Cue-Baseline, Trace und offene Hardware-Gates.

- **Owner-Aufgaben dieses Projekts** · 1
- **Fachphase gesamt** · 2
- **Status** · Offen; keine Frist

↳ [ENG · P0 · AUD-00 · AUD-P01a · AudioOutput-Baseline und Offline-/Device-Diagnostik erfassen](../tasks/AUD.md#eng-45c1446c)
AUD-T01–05, T06–08: Baseline reproduzierbar, keine behauptete Hardwareabnahme aus Headless-CI.

---

### AUD-01 · Correctness Foundation

Event-Identity, Legacy Voice Selection, Preemption, Reset und Device Failure absichern.

- **Owner-Aufgaben dieses Projekts** · 3
- **Fachphase gesamt** · 6
- **Status** · Offen; keine Frist

↳ [ENG · P0 · AUD-01 · AUD-P03a · Bestehenden SDL-Voice-Pfad gegen falsche Idle-Erkennung und harte Preemption absichern](../tasks/AUD.md#eng-e14bd59e)
AUD-T06–09: klare Admission-Resultate, keine falsche Behauptung über hörbares Ende.

↳ [ENG · P0 · AUD-01 · AUD-P02a · Audio Event Request als typisierten Consumer gemeinsamer Gameplay-Events definieren](../tasks/AUD.md#eng-edc58c6e)
AUD-T11–16: eindeutige Event-Identität, kein zweiter Gameplay-Event-Bus.

↳ [ENG · P0 · AUD-01 · AUD-P04a · Device Failure und sicheren SDL-Startup-/Shutdown-Vertrag härten](../tasks/AUD.md#eng-6fe64d77)
AUD-T02–05: kontrollierter Ausfall und Recovery; kein blockierender Retry im Tick.

---

### AUD-02 · Audio Runtime & Backend

SDL Referenz, miniaudio Evaluation, Backend-Fassade und Null/Offline.

- **Owner-Aufgaben dieses Projekts** · 2
- **Fachphase gesamt** · 2
- **Status** · Offen; keine Frist

↳ [ENG · P0 · AUD-02 · AUD-P03b · SDL-Referenz und miniaudio-Backend-Piloten vergleichen](../tasks/AUD.md#eng-db361d92)
Backend-Entscheidung mit AUD-T01–05, T32, T34 und nachvollziehbaren Messwerten, nicht Paketpräsenz.

↳ [ENG · P0 · AUD-02 · AUD-P03c · Allgemeine AudioEngine-Fassade und Null-/Offline-Backend bereitstellen](../tasks/AUD.md#eng-9ef30fbf)
AUD-T01–05, T09: optionale Audio-Hardware, stabile Fassade, kein SDL-/SDK-Typ im Gameplay.

---

### AUD-03 · Real-time Processing

Sample Clock, Bounded Queues, vorallokierte Buffers, Callback und Device State Machine.

- **Owner-Aufgaben dieses Projekts** · 3
- **Fachphase gesamt** · 3
- **Status** · Offen; keine Frist

↳ [ENG · P0 · AUD-03 · AUD-P04b · Sample Clock und blockgenaues Audio Scheduling entwickeln](../tasks/AUD.md#eng-6f69b357)
AUD-T05, T16, T34: kein Gameplay-Zeitdrift, reproduzierbare Sample Scheduling Resultate.

↳ [ENG · P0 · AUD-03 · AUD-P04c · Bounded Audio Command Queue und Echtzeit-Ownership umsetzen](../tasks/AUD.md#eng-0e6f016a)
AUD-T16, T34: bounded Workload, keine Blockierung der autoritativen Simulation durch Mixer.

↳ [ENG · P0 · AUD-03 · AUD-P04d · Audio Device State Machine und Formatwechsel im neuen Backend integrieren](../tasks/AUD.md#eng-96bee80a)
AUD-T03–05, T15: reproduzierbare Recovery ohne Hänger oder Replay alter One-shots.

---

### AUD-04 · Audio Asset Pipeline

Decoder, SoundEvent, Provenance, AST Cooking und gemeinsame Resident Clips.

- **Owner-Aufgaben dieses Projekts** · 3
- **Fachphase gesamt** · 4
- **Status** · Offen; keine Frist

↳ [ENG · P1 · AUD-04 · AUD-P05a · SoundAsset- und SoundEvent-Schemas in AST integrieren](../tasks/AUD.md#eng-8f890544)
AUD-T29–30, T35: keine parallele Registry, versionierte validierte Audio Assets.

↳ [ENG · P1 · AUD-04 · AUD-P05b · Bounded Audio Decoder und Offline-Cook-Rezepte entwickeln](../tasks/AUD.md#eng-b16f5a2b)
AUD-T29–30: kein Partial Publish, unterstützte Formate und Limits dokumentiert.

↳ [ENG · P1 · AUD-04 · AUD-P05c · Shared Audio-Clip-Cache und revisionssichere Leases anbinden](../tasks/AUD.md#eng-e78a0f0c)
AUD-T09, T15, T30, T31: keine veralteten Pointer, keine unnötigen Clipkopien.

---

### AUD-05 · Voice Management & Mixing

Voice Handles, Concurrency, Virtualisierung, Buses, DSP und Settings.

- **Owner-Aufgaben dieses Projekts** · 5
- **Fachphase gesamt** · 6
- **Status** · Offen; keine Frist

↳ [ENG · P1 · AUD-05 · AUD-P05e · Generational Voice Handles und vollständigen Playback-Lifecycle implementieren](../tasks/AUD.md#eng-ce4abf24)
AUD-T08–10, T15: kontrolliertes individuelles Playback ohne stale handles.

↳ [ENG · P1 · AUD-05 · AUD-P05f · Voice Admission, Concurrency Groups und kontrolliertes Stealing entwickeln](../tasks/AUD.md#eng-5fc1c954)
AUD-T06–10, T34: nachvollziehbare bounded Voice Selection, keine Fairnessänderung durch bloße Quality-Stufe.

↳ [ENG · P1 · AUD-05 · AUD-P05g · Logische Sound Instances und Virtualized Loop Playback entwickeln](../tasks/AUD.md#eng-5cb17e29)
AUD-T10, T15, T34: Loop-Kontinuität und bounded Lifetime.

↳ [ENG · P1 · AUD-05 · AUD-P05h · Hierarchische Audio Busse und typisierten DSP Graph entwickeln](../tasks/AUD.md#eng-71b80897)
AUD-T32, T34: korrekter Mix, bounded Graph und keine unerlaubten Callback-Allokationen.

↳ [ENG · P1 · AUD-05 · AUD-P05i · Master Processing, Metering und Dynamic-Range-Profile evaluieren](../tasks/AUD.md#eng-116a04d5)
AUD-T32, T34: numerisch gültiger Output und dokumentierte Latenz, keine Hörabnahme ohne Hardware.

---

### AUD-06 · Spatial Audio

Listener/Emitters, Coordinate Adapter, Attenuation, Stereo und optional HRTF.

- **Owner-Aufgaben dieses Projekts** · 3
- **Fachphase gesamt** · 4
- **Status** · Offen; keine Frist

↳ [ENG · P1 · AUD-06 · AUD-P06a · Listener-/Emitter-Handles und Coordinate Adapter definieren](../tasks/AUD.md#eng-6347fb28)
AUD-T17, T21: Links/Rechts/Oben/Hinten korrekt, keine Cross-World-Emitter.

↳ [ENG · P1 · AUD-06 · AUD-P06b · Stereo Spatializer und validierte räumliche Sound Profiles entwickeln](../tasks/AUD.md#eng-4f4921e3)
AUD-T17–19: korrekte Kanäle, endliche Gains, klarer Stereo-Fallback.

↳ [ENG · P1 · AUD-06 · AUD-P06c · Optionalen HRTF-Spatializer mit Steam Audio evaluieren](../tasks/AUD.md#eng-c84a83fb)
AUD-T20, T34, T36: numerische und getrennte tatsächliche Hörabnahme, keine garantierte Verbesserung für jedes Gehör.

---

### AUD-07 · Gameplay & Movement Audio

Surface, bestätigte Kontakte, Movement Loops und Action Timeline.

- **Owner-Aufgaben dieses Projekts** · 1
- **Fachphase gesamt** · 4
- **Status** · Offen; keine Frist

↳ [ENG · P1 · AUD-07 · AUD-P07a · Gemeinsamen Surface-Audio-Contact-Vertrag definieren](../tasks/AUD.md#eng-28b309d9)
AUD-T22–24: korrekte gemeinsame Surface Identity, kein Audio-eigener Physics State.

---

### AUD-08 · Acoustic World

Acoustic Materials, Queries, Rooms, Reverb und optionale Probe Bakes.

- **Owner-Aufgaben dieses Projekts** · 4
- **Fachphase gesamt** · 5
- **Status** · Offen; keine Frist

↳ [ENG · P1 · AUD-08 · AUD-P08a · Akustische Material- und Geometry-Policies im World Contract ergänzen](../tasks/AUD.md#eng-0f13a5fb)
AUD-T26–28: keine implizite akustische Wand aus reinem Gameplay Collider.

↳ [ENG · P1 · AUD-08 · AUD-P08b · Budgetierte Direct Sound-/Occlusion-Queries außerhalb des Audio-Pfads entwickeln](../tasks/AUD.md#eng-de2be121)
AUD-T26, T34: gültige akustische Updates ohne blockierende Mixer-Arbeit.

↳ [ENG · P1 · AUD-08 · AUD-P08c · Acoustic Rooms, Portals und Reverb Sends integrieren](../tasks/AUD.md#eng-a38439a8)
AUD-T27, T34: kontrollierte Raumübergänge und bounded DSP-Tails.

↳ [ENG · P2 · AUD-08 · AUD-P08d · Steam Audio Acoustic Bake und versionierte Probe Cells evaluieren](../tasks/AUD.md#eng-67984852)
AUD-T28, T34: optionale Adoption erst nach Bake-/Runtime-/Licensing-Gate.

---

### AUD-09 · Environment & Streaming

Ambient Regions, Decoder Streaming, Cell Residency, optionale Music.

- **Owner-Aufgaben dieses Projekts** · 2
- **Fachphase gesamt** · 4
- **Status** · Offen; keine Frist

↳ [ENG · P1 · AUD-09 · AUD-P09a · Bounded Audio Streaming und Decoder Ring Buffers integrieren](../tasks/AUD.md#eng-d7425744)
AUD-T31, T34: bounded IO und kontrollierter Underrun mit Telemetry.

↳ [ENG · P1 · AUD-09 · AUD-P09b · Audio Environment Regions und World Cell Residency anbinden](../tasks/AUD.md#eng-b1f52599)
AUD-T15, T27–31: keine zweite World Clock oder Asset-Residency.

---

### AUD-10 · Network Audio

Gemeinsame NET Events/Timeline, Remote Emitters, später separater Voice Chat.

- **Owner-Aufgaben dieses Projekts** · 0
- **Fachphase gesamt** · 3
- **Status** · Offen; keine Frist

**Gemeinsame Consumer-Gates:** NEM · P1 | AUD-10 · AUD-P09e · Remote Audio Events in vorhandene NET-/GPL-Presentation-Verträge integrieren, NEM · P1 | AUD-10 · AUD-P09f · Entfernte Character Emitter unabhängig von Render Visibility betreiben, NEM · P2 | AUD-10 · AUD-P09g · Separaten optionalen Voice-Chat-Medienpfad evaluieren; kanonische Karten im jeweiligen Projekt.

---

### AUD-11 · Studio Audio Authoring

Content-/World-/Diagnostics-Views, SoundEvent und tatsächliche Preview.

- **Owner-Aufgaben dieses Projekts** · 1
- **Fachphase gesamt** · 6
- **Status** · Offen; keine Frist

↳ [ENG · P1 · AUD-11 · AUD-P01c · Audio Trace, Mixer-Metriken und blockbasierte Echtzeit-Diagnostics bereitstellen](../tasks/AUD.md#eng-d23fe0df)
AUD-T34, T36: keine Audio-Performance-Behauptung nur aus CTest-Zeit oder Queue Acceptance.

---

### AUD-12 · Production Acceptance

Offline/Device/Hörtests, 6v6, Soak, Performance, Studio-to-Game.

- **Owner-Aufgaben dieses Projekts** · 1
- **Fachphase gesamt** · 3
- **Status** · Offen; keine Frist

↳ [ENG · P0 · AUD-12 · AUD-P01d · Audio Engine Contract-, Device- und Real-time-Soak-Gates abnehmen](../tasks/AUD.md#eng-0ddfb433)
Production Gate: Offline Contracts, Device Functionality und Performance einzeln belegt; optionale HRTF nur bei tatsächlicher Abnahme.

### Gemeinsame Gates

- **AUD-G01 · Offline / compatibility** · Vorhandene Synthese-/Cue-Tests, Null/Offline, Headless/SDK; exakte Pins und Backend-Flags.
- **AUD-G02 · Device & lifecycle** · Separate --device Lane, physische Geräte/Formatwechsel, Fault Injection, Reopen/Shutdown.
- **AUD-G03 · Event / timeline** · Local/Match parity, Replay, Counter corrections, Life/World/late events und sample scheduling.
- **AUD-G04 · Assets / mixer / real-time** · Decode, Cook, Cache, Voice budget, DSP, Queue, Streaming, 1h/4h Soak und Loopback.
- **AUD-G05 · Spatial / acoustic** · Stereo math, Coordinate adapter, Hörtests, optionaler HRTF, Outdoor/Indoor/Connected Rooms, Nysa/Helion.
- **AUD-G06 · Gameplay / network** · Surface/Footsteps, Movement/Action Loops, Remote-Relevance und NET impairment.
- **AUD-G07 · Studio-to-game** · Import/Event/Surface/World/Mixer Preview, Save/Reopen/Cook, tatsächlicher Runtime-Consumer; nativer Blocker separat.
- **AUD-G08 · Production & owner** · 6v6, Hardware, Accessibility/Fairness, echte Hör- und Owner-Abnahme, dokumentierte Budgets; Voice Chat optional.

- [ ] P0: Device/Events/Timing
- [ ] Backend-Entscheidung mit Testnachweis
- [ ] Surface und Remote Timeline
- [ ] Offline/Device/Hörtests getrennt
- [ ] Studio-to-Game und Owner-Abnahme

### Quellen & Keywords (AUD)

[`engine/src/platform/AudioOutput.cpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/platform/AudioOutput.cpp) · [`engine/include/novacore/platform/AudioOutput.hpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/include/novacore/platform/AudioOutput.hpp) · [`game/src/audio/GameAudio.cpp`](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/audio/GameAudio.cpp) · [`game/include/nemisis/audio/GameAudio.hpp`](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/include/nemisis/audio/GameAudio.hpp) · [`tests/game_audio_tests.cpp`](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/tests/game_audio_tests.cpp) · [`CMakeLists.txt`](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/CMakeLists.txt) · [CI Ubuntu Job 145109750763](https://github.com/YoungJibbit95/Nemisis/actions/runs/47352905805/job/145109750763) · [CI Windows Job 145109750548](https://github.com/YoungJibbit95/Nemisis/actions/runs/47352905805/job/145109750548) · [miniaudio Manual](https://miniaud.io/docs/manual/) · [Steam Audio C API](https://valvesoftware.github.io/steam-audio/doc/capi/)

Keywords: AUD, Audio Engine, Events, Sample Clock, Voice Lifetime, Surface Audio, Spatialization, HRTF, Acoustics, Mixer, Studio.

---

<a name="kapitel-23"></a>

## 🧭 STU · Roadmap und Agent-Packages · Novacore

**13 Phasen, 10 übergeordnete Packages.** Keine erfundenen Termine. Neue Aufgaben offen; P0/P1/P2 sind Planungsprioritäten. Frühere Fachaufgaben bleiben kanonisch.

- **STU-00 · Baseline & Native Validation** · CI-Blocker, tatsächliche Features, Revisionsnachweise und Cold/Warm-Messungen.
- **STU-01 · Correctness Foundation** · Dirty State, Safe Save, Input Recovery und Playtest Ownership; WLD-10 Source Protection wiederverwenden.
- **STU-02 · Studio Application Architecture** · Lifecycle, Services, allgemeine Documents und Commands; existierende World-/Grip-Adapter erhalten.
- **STU-03 · UI Framework & Design System** · Dear ImGui behalten, gemeinsame Components/Properties, Docking, DPI, Draw-Packet-Verträge.
- **STU-04 · Viewport & Preview Runtime** · Offscreen Targets, Camera/Input Revision, cancellable Jobs, Resource Leases, Preview Worlds.
- **STU-05 · Content & Asset Management** · AST Import/Reimport/Cook, revisionsbasierte World Refreshes, echte Job-/Dependency-/Asset-Status.
- **STU-06 · World & Construction Tools** · CORE-/WLD-Hierarchy, Prefabs, Construction, Terrain, Collision, Cells im vorhandenen Workspace.
- **STU-07 · Character & Rig Designer** · Character Archetype, Movement Controller, Rig/IK, Attachments und First-/Third-Person.
- **STU-08 · Animation & Graph Authoring** · Gemeinsamer Graph Canvas und Timeline, persistente Animation Assets, Retarget Preview.
- **STU-09 · Materials, Gameplay, Audio & UI** · Parameterbasierte Material- und fachliche Authoring-Tools, gemeinsame Graph UI, RmlUi Preview.
- **STU-10 · Laboratories & Diagnostics** · CORE Metrics und fachliche Diagnostics, reproduzierbare Fixture Runner.
- **STU-11 · Project & Playtest Technology** · Project Manifest, statische Extensions, Prozess-Sessions, sichere CLI und Agent-Tools.
- **STU-12 · Production Acceptance** · Native UI, Hardware, Runtime-Roundtrips, Soak, Recovery und Owner-Abnahme.

| Package | Priorität | Auftrag |
| --- | --- | --- |
| STU-P01 | P0 | Native Validation, CI und Revision Compatibility |
| STU-P02 | P0 | Document Lifecycle, Save Safety und Playtest Ownership |
| STU-P03 | P0 | Studio UI Framework, Input und Design System |
| STU-P04 | P1 | Asynchronous Assets und Preview Runtime |
| STU-P05 | P1 | World-, Prefab- und Construction-Authoring |
| STU-P06 | P1 | Character Designer, Rigging und First Person |
| STU-P07 | P1 | Timeline und allgemeine Graph-Authoring-Technologie |
| STU-P08 | P2 | Material-, Gameplay-, Audio- und UI-Editor |
| STU-P09 | P1 | Diagnostics und Engine Laboratories |
| STU-P10 | P2 | Project Services, Agent Tools und Production Acceptance |

---

### STU-02 · Studio Application Architecture

Lifecycle, Services, allgemeine Documents und Commands; existierende World-/Grip-Adapter erhalten.

**Gate:** Mehrere Document Types mit stabilen IDs, transaktionaler Bearbeitung und kontrolliertem Shutdown.

**Vorhandene kanonische Fachaufgaben / gemeinsame Abhängigkeiten:**

↳ [ENG · P1 · CORE-08 · CORE-P09a · Stabile Component Schema IDs und Property Reflection Registry entwickeln](../tasks/CORE.md#eng-52df5ff5)
PropertySchema mit field ID, units, range, defaults, read-only, asset kind und validation; Inspect/Author/PreviewEdit/RuntimeCommand unterscheiden.

↳ [ENG · P1 · CORE-08 · CORE-P09b · Versionierte Component Serialization und Schema Migration bereitstellen](../tasks/CORE.md#eng-e473ac1b)
Stabile Component Schema IDs und Migrationsfehler in Editor Document Manager anzeigen; save only valid candidate.

---

### STU-03 · UI Framework & Design System

Dear ImGui behalten, gemeinsame Components/Properties, Docking, DPI, Draw-Packet-Verträge.

**Gate:** Konsistente native Input-/Layout-/GPU-Verträge, tatsächliche Interaktion auf unterstützten Plattformen.

- **Neue native Tasks · 0/2** · 0 %

↳ [ENG · P1 · STU-03 · STU-P03g · UI Texture Handles und Draw-Packet-Budgets für echte Preview-Ressourcen erweitern](../tasks/STU.md#eng-ed2e9def)
STU-T20–21, T24, T32: gemeinsame UI API ohne Vulkan-Typen in Studio/Game.

↳ [ENG · P1 · STU-03 · STU-P04a · Vulkan UI-Texturen an gemeinsamen RND Upload Scheduler anbinden](../tasks/STU.md#eng-aab411d4)
STU-T21, T24: kein ungeplanter QueueWaitIdle im vereinbarten Warm Path; RND bleibt GPU-Owner.

**Vorhandene kanonische Fachaufgaben / gemeinsame Abhängigkeiten:**

↳ [ENG · P1 · B3 Presentation / Targets: Resize-Lifetime-Gate](../tasks/BASE.md#eng-b7f1b167)
Offscreen Preview Target als RND-Consumer mit Color/Depth/Resize/Frame-slot-Leases und UI Sampling prüfen; keine separaten Vulkan Devices.

---

### STU-04 · Viewport & Preview Runtime

Offscreen Targets, Camera/Input Revision, cancellable Jobs, Resource Leases, Preview Worlds.

**Gate:** Ein tatsächlicher unabhängiger Preview-Viewport mit Rendering-/Input-/Lifetime-Parität.

- **Neue native Tasks · 0/1** · 0 %

↳ [ENG · P1 · STU-04 · STU-P04b · Backendneutrale Offscreen Preview Render Targets als RND-Consumer bereitstellen](../tasks/STU.md#eng-04ea9a16)
STU-T20–24, T32: ein echter unabhängiger Preview Target ohne eigenen Vulkan-Renderer.

**Vorhandene kanonische Fachaufgaben / gemeinsame Abhängigkeiten:**

↳ [ENG · P0 · RND-02 · Mesh- und Textur-Uploads asynchron batchen](../tasks/RND.md#eng-484037e2)
VulkanUiRenderer::upload als spezifischen UI-Consumer des gemeinsamen Schedulers migrieren: vkQueueWaitIdle im vereinbarten Warm Path eliminieren, cold/warm separat messen.

↳ [ENG · P0 · RND-01 · GPU-Allokation, Speicherbudget und Retirement vereinheitlichen](../tasks/RND.md#eng-7a184f4b)
UI Texture und Offscreen RenderTarget Leases bis tatsächlicher Slot-Fence; Descriptor-/Texture-/VRAM-Budget getrennt erfassen.

↳ [ENG · P0 · AST-07 · Typisierte Asset Handles, Revisionen und CPU-Leases entwickeln](../tasks/AST.md#eng-dd651d0b)
Preview- und Document-Leases schützen alte AssetRevision bis Background Job und tatsächliche GPU Completion beendet sind.

↳ [ENG · P1 · AST-07 · Transaktionalen Reimport und Hot Reload mit Revision Swap entwickeln](../tasks/AST.md#eng-b3510e93)
Cancellable Reimport/Preview A→B→A und same GUID/new revision; Kandidat erst nach CPU/GPU-Validation publizieren.

---

### STU-07 · Character & Rig Designer

Character Archetype, Movement Controller, Rig/IK, Attachments und First-/Third-Person.

**Gate:** Gespeichertes Character-/Rig-Profile tatsächlich im Nemisis-Consumer; gemeinsame Pose und Motor.

**Vorhandene kanonische Fachaufgaben / gemeinsame Abhängigkeiten:**

↳ [ENG · P1 · ANM-07 · ANM-P07a · GripProfile zu versioniertem Attachment-/Constraint-Asset erweitern](../tasks/ANM.md#eng-7f64a097)
Grip/Attachment Schema über registrierten persistenten Document-Type mit shared Dirty/Save/Undo und source revision authoren.

---

### STU-09 · Materials, Gameplay, Audio & UI

Parameterbasierte Material- und fachliche Authoring-Tools, gemeinsame Graph UI, RmlUi Preview.

**Gate:** Mindestens ein vollständiger Runtime-Roundtrip je freigegebenem Dokumenttyp; optionale Graph R&D separat.

- **Neue native Tasks · 0/1** · 0 %

↳ [ENG · P2 · STU-09 · STU-P08b · Shader Authoring Compile-/Reflection-/Last-Known-Good-Vertrag pilotieren](../tasks/STU.md#eng-112c2eae)
STU-T29–30: begrenzter fachlicher Shader-Pilot; universeller Shader Graph erst nach Freigabe.

**Vorhandene kanonische Fachaufgaben / gemeinsame Abhängigkeiten:**

↳ [ENG · P1 · AST-05 · Material-/Shader-Asset-Cook und Surface-Type-Referenzen definieren](../tasks/AST.md#eng-89dd22b8)
Material-/Shader-Cook als gemeinsame Compile-/Reflection- und Last-Known-Good Pipeline; STU zeigt nur fachlich gültige Parameter/Errors.

### 🚦 Fünf integrierte Vertical Slices

- **1 · Reliable Studio Foundation** · Native CI, Save, Dirty State, Input, Document Transactions und Diagnostics
- **2 · World & Content Workflow** · Frontier Yard/Nysa bearbeiten, Save/Reopen/Cook/Playtest
- **3 · Character & First Person** · Import, Motor/Abilities, Rig, Equipment, tatsächlicher Game-Consumer
- **4 · Animation & Material** · Persistente Timeline/Graph/Material Instance und echte Preview
- **5 · Full Game Development Environment** · Freigegebene GPL/AUD/UI Authoring-Tools, Laboratories, Production-Gates

Nicht alle Phasen sind rein sequentiell. Native Task-Abhängigkeiten sind maßgeblich; fachliche Consumer und Pilot-Reihenfolge koordinieren. Optionale Research-Aufgaben (mehrere Viewports, Shader Graph, UI Authoring, dynamische Plugins, Embedded PIE) sind nicht automatisch Release-Pflicht.

### 🔗 Quellen und Keywords · STU

Fachanalyse 06.12.2026 · Engine `b1d639714f68d0d472e1cf8e9c56786522a390ef` · Game `2abcee7e51987c221c7bb60c9b6f2874d54ce116` · beide Game/UI-Pins `4957f2de14a10a8a49c74bc18d77e3904e5375bf`. Dokumentation 07.12.2026.

[`tools/world_editor/CMakeLists.txt`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/CMakeLists.txt) · [`tools/world_editor/app/EditorApplication.cpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/app/EditorApplication.cpp) · [`tools/world_editor/document/EditorSession.hpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/document/EditorSession.hpp) · [`tools/world_editor/document/WorldFile.cpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/document/WorldFile.cpp) · [`tools/world_editor/ui/studio/StudioUi.cpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/ui/studio/StudioUi.cpp) · [`tools/world_editor/ui/studio/StudioDrawData.cpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/ui/studio/StudioDrawData.cpp) · [`tools/world_editor/ui/studio/ImGui.cmake`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/ui/studio/ImGui.cmake) · [`tools/world_editor/workspaces/StudioWorkspace.hpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/workspaces/StudioWorkspace.hpp) · [`tools/studio/Run-StudioValidation.py`](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/tools/studio/Run-StudioValidation.py) · [`docs/NOVACORE_STUDIO_LAUNCHER.md`](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/docs/NOVACORE_STUDIO_LAUNCHER.md) · [`docs/ui/UI_ROADMAP.md`](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/docs/ui/UI_ROADMAP.md) · [Native CI](https://github.com/YoungJibbit95/Nemisis/actions/runs/47352905858/job/145109749214)

Keywords: STU, Studio, Editor, Document, Transactions, ImGui, Preview, RmlUi, Runtime Roundtrip, Native QA.
