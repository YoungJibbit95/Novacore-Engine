# 🚀 Herkunft und Grenzen

[Gemeinsame Integration](../README.md) · [NovaCore Engine](../engine/README.md) · [Nemisis](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/README.md) · [NovaCore Studio](../studio/README.md)

Nexus-Export vom 12. Dezember 2026 · [Aktueller Abgleich](../README.md)

Datierte Messwerte und Fortschrittsanzeigen gelten für den jeweiligen Quellstand. Die verlinkten Aufgaben enthalten die Voraussetzungen und Abnahmekriterien.

<!-- Nexus note 50466df8-9a1a-5e4c-a51c-dd868b8626ff · 2026-12-07T09:36:04.950Z -->

- [📖 Herkunft & Übernahme](#kapitel-1)
- [💡 Originale Owner-Ideen](#kapitel-2)
- [🧾 Technische Verifikation](#kapitel-3)
- [✅ Quellenpflege](#kapitel-4)
- [📚 MOV · Quellenweg zur vierten Fachanalyse](#kapitel-5)
- [📚 Quellen & Belege](#kapitel-6)
- [📚 NET · Audit-Quellen, Migrations- und Nachweisgrenzen](#kapitel-7)
- [📚 SRV · Quellen, Evidence und Migration (06.12.2026)](#kapitel-8)
- [📚 ANM · Quellen, Evidence und Migration (06.12.2026)](#kapitel-9)
- [📚 GPL · Quellen, Stand und Grenzen](#kapitel-10)
- [📚 CORE · Quellen und kontrollierte Consumer-Migration](#kapitel-11)
- [📚 WLD · Quellen & Legacy-Migrationsvertrag](#kapitel-12)
- [🎧 AUD · Quellen & Migration · Advanced Audio Engine](#kapitel-13)
- [📚 STU · Source Map, Revisions- und Testnachweise](#kapitel-14)

> **🛠️ Fachanalyse 12 · STU ergänzt**
>
> 12/14 Fachbereiche analysiert und dokumentiert; kein Engine-Fertigstellungsgrad. Neuer STU-Abschnitt weiter unten. 45 neue native Tasks offen. Frühere Fachwidgets bleiben historische Momentaufnahmen.

> **🎧 Fachanalyse 11 · AUD ergänzt**
>
> 11/14 Fachbereiche analysiert und dokumentiert; kein Engine-Fertigstellungsgrad. Neuer AUD-Abschnitt weiter unten. 52 neue native Tasks offen; frühere Fachwidgets bleiben historische Momentaufnahmen.

> **🗺️ Fachanalyse 10 · WLD ergänzt**
>
> 10/14 Fachbereiche analysiert und dokumentiert; kein Engine-Fertigstellungsgrad. WLD-Abschnitt in dieser Note weiter unten. Alle neuen Tasks offen; frühere Fachwidgets bleiben historische Momentaufnahmen.

**Quellen, Originalplanung und Grenzen des dokumentierten Stands** · Stand **5. Dezember 2026**

- **Ursprüngliche Owner-Ideen** · 5
- **Projektbereiche** · 3
- **Planungsstand** · 02.–05.12.2026

**Historie**  **Keine neuen Testläufe**

> **Wofür diese Notiz da ist**
>
> Quellen nachschlagen, historische Werte vom aktuellen Snapshot trennen und fehlende Referenzen später mit echten Dateien ergänzen.

> **🌐 Fachanalyse 05 · NET jetzt dokumentiert**
>
> Neuer NET-Abschnitt weiter unten. 5 von 14 Bereichen analysiert und dokumentiert; kein Engine-Fertigstellungsgrad. Frühere RND-/AST-/PHY-/MOV-Statuswidgets sind historische Momentaufnahmen. Alle neuen NET-Aufgaben sind offen.

> **🎮 Fachanalyse 08 · GPL ergänzt**
>
> 8/14 Fachbereiche analysiert und dokumentiert. Kein Engine-Fertigstellungsgrad. Neuer GPL-Abschnitt weiter unten; alle neuen Aufgaben offen. Frühere Fachwidgets bleiben historische Momentaufnahmen.

---

<a name="kapitel-1"></a>

## 📖 Herkunft & Übernahme

- **Original** · Engine Planung · 02.12.2026
- **Import** · Neue Notes, Aufgaben, 3 vernetzte Canvases
- **Relative Vault-Dokumente** · Nicht mitgeliefert

Basis: `Nexus Workspace.zip` → `state/runtime.json` → Notiz **Engine Planung** (inhaltlicher Stand 02.12.2026). Drei exportierte Canvases enthielten nur je einen leeren Textknoten. Es gab keine exportierten Aufgaben/Erinnerungen. Die ursprüngliche ZIP und der vorherige Entwurf werden nicht überschrieben; die aktuelle RAR-Vorlage enthält eine leere Runtime und drei Platzhalter-Canvases. Diese werden im neuen Workspace mit den zuvor recherchierten Inhalten befüllt.

**Historische Werte sind keine aktuellen Statuswerte.** LOD (#104), Material (#105), Culling (#107), Traversal (Nemisis #99), A1-Produktionsprofil (Nemisis #100), Studio-Shell (#108 / Nemisis #106) sind inzwischen als gemergt verifiziert. Die ursprünglichen Prozentbalken waren redaktionelle Paketbewertungen; sie werden nicht als Gesamtfortschritt fortgeschrieben.

Die fünf Owner-Ideen sind in den beiden Ideenregistern wortgetreu mit IDs übernommen. Vorhandene Teilumsetzungen werden von der noch offenen Freigabe und Akzeptanz unterschieden. Alte relative Vault-Links (Feature Plans, Checkpoints, Development Board, Planning Desk, Development Queue, Studio-Designvorlagen, Ideenparkplatz) waren nur Textreferenzen; die Dateien selbst waren in der ZIP nicht enthalten. Deshalb keine erfundenen internen Links. Die zehn Workspace-Namen stammen aus der alten Notiz und der aktuellen Recovery-Dokumentation. Die Vorlage zu jedem Workspace ist nicht enthalten.

---

<a name="kapitel-2"></a>

## 💡 Originale Owner-Ideen

> **Originale Ideen-IDs**
>
> IDEA-0EB1DFF3F650 · LOD/Culling
> IDEA-57869FC6F967 · Render Pipeline
> IDEA-5F7670A47255 · Asset Browser
> IDEA-6D2C5195E138 · Modellierung
> IDEA-FFDDB639F231 · Default Asset Auswahl

Die Originalformulierungen stehen in den Engine- und Studio-Ideenregistern.

---

<a name="kapitel-3"></a>

## 🧾 Technische Verifikation

[Nexus-Ecosystem, geprüfter Baum](https://github.com/YoungJibbit95/Nexus-Ecosystem/tree/919a1e899f260cda216d3f4384155dcf13507ccd) · [Workspace Home Loader](https://github.com/YoungJibbit95/Nexus-Ecosystem/blob/main/Nexus%20Main/src/app/workspaceHomeFiles.ts) · [Runtime Exchange](https://github.com/YoungJibbit95/Nexus-Ecosystem/blob/main/packages/nexus-core/src/workspace/runtimeExchange.ts) · [Notes Magic Registry](https://github.com/YoungJibbit95/Nexus-Ecosystem/blob/main/packages/nexus-core/src/notes/magicRegistry.ts)

Die beiden Main-SHAs, beide Nemisis-Pins und die beiden Draft-PRs wurden beim zweiten Abgleich am 05.12.2026 erneut bestätigt. Die Workspace-Runtime wurde direkt nach den Typen und Validierungsregeln des Quellcodes aufgebaut. Die installierte Desktop-App wurde hier nicht ausgeführt.

Keine neuen Builds, Tests, Spiele oder Hardwareläufe durch diese Workspace-Erstellung. GitHub nur lesend verwendet. Zusätzliche Arbeitspakete, Prioritäten und Ideen sind Planvorschläge, keine Owner-Zusagen.

---

<a name="kapitel-4"></a>

## ✅ Quellenpflege

- [ ] Quellen bei nächstem Review überprüfen
- [ ] Fehlende Vault-Dokumente nur bei tatsächlichem Zugriff ergänzen

---

<a name="kapitel-5"></a>

## 📚 MOV · Quellenweg zur vierten Fachanalyse

Die Quellcode-Basis ist Nemisis `2abcee7e51987c221c7bb60c9b6f2874d54ce116` und Engine `b1d639714f68d0d472e1cf8e9c56786522a390ef`. `MovementSystem`, `FacilityMotor`, `MovementTuning`, `InputBindings`, `GameplayInputBuffer`, `PlayerCameraRig`, `MatchRules`, `FacilityMatchClient` und vorhandene Tests bilden die tatsächliche Referenz. Keine Migration der früheren Vault-Originale, kein neuer Repo-Commit. Die MOV-Planung ist in den bestehenden Development-/Roadmap-/QA-Notes und nativen Tasks hinterlegt. Revisions-/Pin-Abgleich bleibt im gemeinsamen Register.

↳ [NEM · P0 · MOV-00 · MOV-P01 · Movement-/Input-/Camera-Baseline mit echten Tick-Traces erfassen](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/MOV.md#nem-82340e6a)
Auf unverändertem Build die vorhandenen Replays und Dev-Range-Routen erfassen. Tickweise Input-ID/Alter, gewünschte/Pre-Collision/Confirmed Velocity, Mode/Support, Ability-Timer, Collision-Korrektur, Kamera-Pose und Profile-Hash aufzeichnen. Separat Legacy Floor, authored und Match vergleichen. Baseline ohne Tuningänderung.

↳ [NEM · P0 · MOV-09 · MOV-P07b · Gemeinsame Training-/Match-Profile und Compatibility Gate anbinden](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/MOV.md#nem-7f40aa9a)
Explizite gemeinsame, validierte Profile-Quelle in GameApp, MatchArena, PrivateMatch und server. Fingerprint aus profile/schema/tickrate/capsule/collision revision/ability params; Client mismatch ablehnen, live Match frozen. Development hot reload nur kontrolliert. Keine Änderung des bestehenden network protocol ohne koordinierte Migration.

---

<a name="kapitel-6"></a>

## 📚 Quellen & Belege

- [README.md](https://github.com/YoungJibbit95/Nemisis/blob/main/README.md)
- [docs/recovery/ROADMAP.md](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/recovery/ROADMAP.md)
- [docs/recovery/PROGRESS.md](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/recovery/PROGRESS.md)
- [README.md](https://github.com/YoungJibbit95/Novacore-Engine/blob/main/README.md)
- [docs/recovery/ROADMAP.md](https://github.com/YoungJibbit95/Novacore-Engine/blob/main/docs/recovery/ROADMAP.md)
- [docs/recovery/PROGRESS.md](https://github.com/YoungJibbit95/Novacore-Engine/blob/main/docs/recovery/PROGRESS.md)
- [tools/world_editor/README.md](https://github.com/YoungJibbit95/Novacore-Engine/blob/main/tools/world_editor/README.md)
- [Offene Nemisis-Issues](https://github.com/YoungJibbit95/Nemisis/issues)
- [Offene Nemisis-PRs](https://github.com/YoungJibbit95/Nemisis/pulls)
- [Offene Engine-Issues](https://github.com/YoungJibbit95/Novacore-Engine/issues)
- [Offene Engine-PRs](https://github.com/YoungJibbit95/Novacore-Engine/pulls)
- [Nexus-Ecosystem, geprüfter Baum](https://github.com/YoungJibbit95/Nexus-Ecosystem/tree/919a1e899f260cda216d3f4384155dcf13507ccd)
- [Workspace Home Loader](https://github.com/YoungJibbit95/Nexus-Ecosystem/blob/main/Nexus%20Main/src/app/workspaceHomeFiles.ts)
- [Runtime Exchange](https://github.com/YoungJibbit95/Nexus-Ecosystem/blob/main/packages/nexus-core/src/workspace/runtimeExchange.ts)
- [Notes Magic Registry](https://github.com/YoungJibbit95/Nexus-Ecosystem/blob/main/packages/nexus-core/src/notes/magicRegistry.ts)

**MOV · Quellcode-Audit (05.12.2026, feste Revisionen)**

- [MovementSystem.cpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/movement/MovementSystem.cpp)
- [MovementSystem.hpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/include/nemisis/movement/MovementSystem.hpp)
- [MovementTuning.hpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/include/nemisis/movement/MovementTuning.hpp)
- [MovementTech.hpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/include/nemisis/movement/MovementTech.hpp)
- [MovementConfig.cpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/movement/MovementConfig.cpp)
- [player_movement.json](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/configs/movement/player_movement.json)
- [FacilityMotor.cpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/movement/FacilityMotor.cpp)
- [LandingImpact.hpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/movement/LandingImpact.hpp)
- [SlideDynamics.cpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/movement/surfaces/SlideDynamics.cpp)
- [GreyboxCollision.cpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/dev/GreyboxCollision.cpp)
- [RampWallResponse.hpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/dev/collision/RampWallResponse.hpp)
- [InputBindings.cpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/input/InputBindings.cpp)
- [InputBindings.hpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/include/nemisis/input/InputBindings.hpp)
- [InputCommandBuilder.cpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/input/InputCommandBuilder.cpp)
- [GameplayInputBuffer.cpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/input/GameplayInputBuffer.cpp)
- [PlayerInputCommand.hpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/include/nemisis/player/PlayerInputCommand.hpp)
- [default_input.json](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/configs/input/default_input.json)
- [GameSettings.cpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/settings/GameSettings.cpp)
- [UserSettingsPersistence.cpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/settings/UserSettingsPersistence.cpp)
- [PlayerView.cpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/player/PlayerView.cpp)
- [PlayerCameraRig.cpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/player/PlayerCameraRig.cpp)
- [PlayerCameraRig.hpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/include/nemisis/player/PlayerCameraRig.hpp)
- [GameApp.cpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/GameApp.cpp)
- [MatchRules.cpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/net/MatchRules.cpp)
- [FacilityMatchClient.cpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/net/FacilityMatchClient.cpp)
- [FacilityMatch.cpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/net/FacilityMatch.cpp)
- [SnapshotMessages.cpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/net/SnapshotMessages.cpp)
- [FacilityMatchCodec.cpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/net/FacilityMatchCodec.cpp)
- [PredictionHistory.cpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/net/PredictionHistory.cpp)
- [CommandMessages.cpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/net/CommandMessages.cpp)
- [movement_replay_tests.cpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/tests/movement_replay_tests.cpp)
- [input_command_tests.cpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/tests/input_command_tests.cpp)
- [player_camera_rig_tests.cpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/tests/player_camera_rig_tests.cpp)
- [greybox_collision_tests.cpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/tests/greybox_collision_tests.cpp)
- [prediction_history_tests.cpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/tests/prediction_history_tests.cpp)
- [CharacterMotorReplay.cpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/physics/replay/CharacterMotorReplay.cpp)
- [physics_kcc_tests.cpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tests/physics_kcc_tests.cpp)

---

<a name="kapitel-7"></a>

## 📚 NET · Audit-Quellen, Migrations- und Nachweisgrenzen

**Quellcode-Audit 05./06.12.2026** · Exakte Engine `b1d639714f68d0d472e1cf8e9c56786522a390ef`, Game `2abcee7e51987c221c7bb60c9b6f2874d54ce116`; Consumer-Pins `4957f2de14a10a8a49c74bc18d77e3904e5375bf`. Historische Messung 22.11.2026 aus PROGRESS.md, keine neue Messung. Keine öffentlichen Server- oder Code-Änderungen. Alte Engine-/Game-Planung erhalten.
**🔗 NET-Quellen · feste Audit-Revisionen**

- [engine/src/net/CMakeLists.txt](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/net/CMakeLists.txt)
- [engine/src/net/LocalDatagram.cpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/net/LocalDatagram.cpp)
- [engine/include/novacore/net/LocalDatagram.hpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/include/novacore/net/LocalDatagram.hpp)
- [engine/src/net/Client.cpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/net/Client.cpp)
- [engine/src/net/Server.cpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/net/Server.cpp)
- [engine/src/net/Protocol.cpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/net/Protocol.cpp)
- [engine/include/novacore/net/Protocol.hpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/include/novacore/net/Protocol.hpp)
- [engine/src/net/BitStream.cpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/net/BitStream.cpp)
- [engine/src/net/SnapshotReplication.cpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/net/SnapshotReplication.cpp)
- [engine/include/novacore/net/SnapshotReplication.hpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/include/novacore/net/SnapshotReplication.hpp)
- [engine/include/novacore/net/SequenceBuffer.hpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/include/novacore/net/SequenceBuffer.hpp)
- [engine/include/novacore/net/InterpolationBuffer.hpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/include/novacore/net/InterpolationBuffer.hpp)
- [tests/netcode_tests.cpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tests/netcode_tests.cpp)
- [docs/recovery/ROADMAP.md](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/docs/recovery/ROADMAP.md)
- [cmake/FacilityMatch.cmake](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/cmake/FacilityMatch.cmake)
- [game/src/net/FacilityMatch.cpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/net/FacilityMatch.cpp)
- [game/src/net/FacilityMatchClient.cpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/net/FacilityMatchClient.cpp)
- [game/src/net/FacilityMatchCodec.cpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/net/FacilityMatchCodec.cpp)
- [game/src/net/MatchSimulation.cpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/net/MatchSimulation.cpp)
- [game/src/net/MatchRules.cpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/net/MatchRules.cpp)
- [game/include/nemisis/net/MatchRules.hpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/include/nemisis/net/MatchRules.hpp)
- [game/src/net/GameAppMatch.cpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/net/GameAppMatch.cpp)
- [game/include/nemisis/net/RemoteMatchPlayback.hpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/include/nemisis/net/RemoteMatchPlayback.hpp)
- [game/src/net/SnapshotInterpolation.cpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/net/SnapshotInterpolation.cpp)
- [game/include/nemisis/net/PredictionHistory.hpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/include/nemisis/net/PredictionHistory.hpp)
- [game/src/net/CommandMessages.cpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/net/CommandMessages.cpp)
- [game/src/net/SnapshotMessages.cpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/net/SnapshotMessages.cpp)
- [game/src/net/LoopbackCommandBridge.cpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/net/LoopbackCommandBridge.cpp)
- [game/src/net/PrivateMatch.cpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/net/PrivateMatch.cpp)
- [game/include/nemisis/dev/DebugTarget.hpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/include/nemisis/dev/DebugTarget.hpp)
- [game/src/dev/DebugTarget.cpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/dev/DebugTarget.cpp)
- [game/src/dev/DevTargetRange.cpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/dev/DevTargetRange.cpp)
- [game/src/dev/GreyboxCollision.cpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/dev/GreyboxCollision.cpp)
- [tools/match_test_network.py](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/tools/match_test_network.py)
- [tests/match_rules_tests.cpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/tests/match_rules_tests.cpp)
- [tests/match_codec_tests.cpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/tests/match_codec_tests.cpp)
- [tests/match_lobby_timeout_tests.cpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/tests/match_lobby_timeout_tests.cpp)
- [tests/hosted_match.py](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/tests/hosted_match.py)
- [tests/local_facility_duel.py](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/tests/local_facility_duel.py)
- [tests/prediction_history_tests.cpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/tests/prediction_history_tests.cpp)
- [docs/recovery/PROGRESS.md#L1449-L1467](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/docs/recovery/PROGRESS.md#L1449-L1467)
- [cmake/novacore-revision.txt](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/cmake/novacore-revision.txt)
- [cmake/novacore-ui-revision.txt](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/cmake/novacore-ui-revision.txt)

---

<a name="kapitel-8"></a>

## 📚 SRV · Quellen, Evidence und Migration (06.12.2026)

Die ursprüngliche Owner-Planung bleibt unverändert. SRV ist ergänzende technische Analyse am veröffentlichten Stand.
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

### 📊 Historischer Benchmark (22.11.2026) · keine neue Messung

Repository-Dokumentation `docs/recovery/PROGRESS.md#L1447-L1472`: Windows 11 / Ryzen 5 5500 / MSVC Release, Dev Range, 12 lokale geskriptete Clients, 1200 Ticks. Host-Work inklusive Network I/O, ohne geplantes Sleep; nicht unabhängiger WAN- oder Produktionsserver. Damaliger Transport-Pin `413f73997f6f498a6793fb999a104bd39f49c515` (Engine PR #33) laut Dokumentation. Keine heutige Hardware-Kapazitätsaussage.

- **Tick Work P50** · 0,6 ms
- **Tick Work P95** · 3,0 ms
- **Tick Work P99** · 7,4 ms
- **Max Work** · 36,406 ms
- **Über 16,67 ms** · 7 / 1200 (ca. 0,58 %)
- **Snapshot Payload pro Client** · 29.443 B/s
- **Max Datagram** · 982 B

P99 nutzt rund 44,4 % des 60-Hz-Budgets. Historische Work Time ist nicht CPU-Zeit, Startlatenz oder echte Deadline-Miss-Rate. 29.443 B/s pro Client sind ~235,5 kbit/s Payload; zwölf Clients ~2,83 Mbit/s ohne IP/UDP/Transport-Overhead. NET-P01 bleibt kanonischer Wiederholungs-Benchmark; SRV ergänzt Clock-/CPU-/Memory-Metriken.

### 🧭 Migration in bounded Slices

- **Baseline** · bestehende Replays und Host Integration sichern
- **Mechanical extraction** · kompatible öffentliche APIs, keine Balance-Änderung
- **Runtime integration** · SRV Scheduler und Match Lifecycle mit bestehenden NET/PHY/MOV/AST APIs
- **Consumer verification** · exakt gepinnter Game/SDK und echte Prozesse
- **Release** · sauberer Headless Package-Root und Supervisor
- **Production gate** · WAN/Capacity/Soak/Recovery und Owner-Freigabe; erst dann Fleet

**Alle geprüften Audit-Quellen:**
- [server/src/main.cpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/server/src/main.cpp)
- [engine/src/net/Server.cpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/net/Server.cpp)
- [engine/include/novacore/net/Server.hpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/include/novacore/net/Server.hpp)
- [engine/include/novacore/core/Application.hpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/include/novacore/core/Application.hpp)
- [engine/src/core/Application.cpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/core/Application.cpp)
- [engine/src/core/FixedStep.cpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/core/FixedStep.cpp)
- [engine/src/core/Log.cpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/core/Log.cpp)
- [engine/include/novacore/ecs/World.hpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/include/novacore/ecs/World.hpp)
- [CMakeLists.txt](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/CMakeLists.txt)
- [CMakePresets.json](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/CMakePresets.json)
- [cmake/NovacoreConfig.cmake.in](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/cmake/NovacoreConfig.cmake.in)
- [cmake/Physics.cmake](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/cmake/Physics.cmake)
- [.github/workflows/ci.yml](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/.github/workflows/ci.yml)
- [game/src/net/MatchServerMain.cpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/net/MatchServerMain.cpp)
- [game/src/net/MatchCommandLine.cpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/net/MatchCommandLine.cpp)
- [game/src/net/FacilityMatch.cpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/net/FacilityMatch.cpp)
- [game/src/net/MatchSimulation.cpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/net/MatchSimulation.cpp)
- [game/src/net/MatchRules.cpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/net/MatchRules.cpp)
- [game/include/nemisis/net/MatchRules.hpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/include/nemisis/net/MatchRules.hpp)
- [game/include/nemisis/net/FacilityMatch.hpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/include/nemisis/net/FacilityMatch.hpp)
- [game/src/net/FacilityMatchClient.cpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/net/FacilityMatchClient.cpp)
- [game/src/net/FacilityMatchCodec.cpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/net/FacilityMatchCodec.cpp)
- [game/include/nemisis/net/RemoteMatchPlayback.hpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/include/nemisis/net/RemoteMatchPlayback.hpp)
- [game/src/net/GameAppMatch.cpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/net/GameAppMatch.cpp)
- [game/src/GameApp.cpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/GameApp.cpp)
- [game/src/net/LoreMatchLayout.cpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/net/LoreMatchLayout.cpp)
- [game/src/dev/GreyboxWorld.cpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/dev/GreyboxWorld.cpp)
- [assets/maps/multiplayer/helion.match](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/assets/maps/multiplayer/helion.match)
- [assets/maps/multiplayer/nysa.match](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/assets/maps/multiplayer/nysa.match)
- [game/src/net/PrivateMatch.cpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/net/PrivateMatch.cpp)
- [game/src/net/LoreProfile.cpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/net/LoreProfile.cpp)
- [cmake/FacilityMatch.cmake](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/cmake/FacilityMatch.cmake)
- [CMakeLists.txt](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/CMakeLists.txt)
- [CMakePresets.json](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/CMakePresets.json)
- [cmake/StageRuntimeData.cmake](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/cmake/StageRuntimeData.cmake)
- [.github/workflows/ci.yml](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/.github/workflows/ci.yml)
- [docs/HOSTING.md](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/docs/HOSTING.md)
- [docs/recovery/ROADMAP.md](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/docs/recovery/ROADMAP.md)
- [docs/recovery/PROGRESS.md#L1447-L1472](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/docs/recovery/PROGRESS.md#L1447-L1472)
- [tests/hosted_match.py](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/tests/hosted_match.py)
- [tests/match_lobby_timeout_tests.cpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/tests/match_lobby_timeout_tests.cpp)
- [tools/match_test_network.py](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/tools/match_test_network.py)
- [tests/local_facility_duel.py](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/tests/local_facility_duel.py)
- [tests/match_rules_tests.cpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/tests/match_rules_tests.cpp)
- [tests/match_codec_tests.cpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/tests/match_codec_tests.cpp)
- [cmake/novacore-revision.txt](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/cmake/novacore-revision.txt)
- [cmake/novacore-ui-revision.txt](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/cmake/novacore-ui-revision.txt)

↳ [HQ · P0 · Revisionsregister vor Consumer-Test aktualisieren](../INTEGRATION.md#hq-3d61414d)
Gemeinsame kanonische Aufgabe; SRV ergänzt den Server-Consumer und dessen Abnahme, kein neues Konkurrenzsystem.

↳ [NEM · P0 · Reproduzierbaren vollständigen Match-Test erstellen/prüfen](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/BASE.md#nem-7893fa02)
Gemeinsame kanonische Aufgabe; SRV ergänzt den Server-Consumer und dessen Abnahme, kein neues Konkurrenzsystem.

↳ [NEM · P0 · Facility mit zwei echten Clients manuell abnehmen](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/BASE.md#nem-e09692a3)
Gemeinsame kanonische Aufgabe; SRV ergänzt den Server-Consumer und dessen Abnahme, kein neues Konkurrenzsystem.

↳ [NEM · P2 · 6v6 und weitere Modi entscheiden](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/BASE.md#nem-41c6f3f3)
Gemeinsame kanonische Aufgabe; SRV ergänzt den Server-Consumer und dessen Abnahme, kein neues Konkurrenzsystem.

↳ [NEM · P0 · NET-00 · NET-P01 · Historische 6v6-Baseline mit heutiger Revision wiederholen](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/NET.md#nem-801e51af)
Gemeinsame kanonische Aufgabe; SRV ergänzt den Server-Consumer und dessen Abnahme, kein neues Konkurrenzsystem.

↳ [NEM · P0 · NET-03 · Match Compatibility Manifest und Ready-/Lifecycle-Integration](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/NET.md#nem-5f802b07)
Gemeinsame kanonische Aufgabe; SRV ergänzt den Server-Consumer und dessen Abnahme, kein neues Konkurrenzsystem.

↳ [NEM · P0 · NET-12 · NET-P10d · Match/WAN/Fairness- und Langzeit-Abnahme durchführen](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/NET.md#nem-ab36ad4a)
Gemeinsame kanonische Aufgabe; SRV ergänzt den Server-Consumer und dessen Abnahme, kein neues Konkurrenzsystem.

↳ [NEM · P1 · SRV-09 · SRV-P05d · Eigenständiges Linux-x86-64 Release Package und Clean-Install-Test herstellen](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/SRV.md#nem-5668f6c4)
Gemeinsame kanonische Aufgabe; SRV ergänzt den Server-Consumer und dessen Abnahme, kein neues Konkurrenzsystem.

↳ [NEM · P0 · SRV-12 · SRV-P01c · Server Production Readiness, Capacity/Soak/Recovery und Owner-Gates abnehmen](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/SRV.md#nem-c9fdbf0f)
Gemeinsame kanonische Aufgabe; SRV ergänzt den Server-Consumer und dessen Abnahme, kein neues Konkurrenzsystem.

**SRV Keywords:** `dedicated-server` · `SRV` · `fixed-tick` · `headless` · `match-lifecycle` · `deployment` · `QA`

---

<a name="kapitel-9"></a>

## 📚 ANM · Quellen, Evidence und Migration (06.12.2026)

Owner-Planung und alte Nachweise bleiben unverändert.

### ✅ Vorhandene veröffentlichte CI-Nachweise (keine neuen Tests)

- **Novacore Optional Ozz Windows** · success · Run 47498348277, Job 145606474060
- **Novacore Optional Ozz Ubuntu** · success · Run 47498348277, Job 145606474432
- **Nemisis Ubuntu / Windows Headless** · 59/59 je Plattform · Run 47352905805 (04.12.2026)
- **Novacore Ubuntu Headless** · 22/22 + installed SDK 1/1 · Run 47498348281 (05.12.2026)
- **Native Studio / software Vulkan Roundtrip** · separater fehlgeschlagener Run 47352905858; keine bewiesene ANM-Ursache

- [Optional Ozz CI](https://github.com/YoungJibbit95/Novacore-Engine/actions/runs/47498348277) · [Engine headless](https://github.com/YoungJibbit95/Novacore-Engine/actions/runs/47498348281)
- [Nemisis headless](https://github.com/YoungJibbit95/Nemisis/actions/runs/47352905805) · [Separater Studio-Roundtrip](https://github.com/YoungJibbit95/Nemisis/actions/runs/47352905858)

Engine main `b1d639714f68d0d472e1cf8e9c56786522a390ef`, Nemisis `2abcee7e51987c221c7bb60c9b6f2874d54ce116`; tatsächlicher Game-Pin `4957f2de14a10a8a49c74bc18d77e3904e5375bf`. Nicht automatisch auf Main repinnen. Ozz optional CI testet Contracts, nicht sämtliche reale Rigs/visual/GPU/Studio. Keine neuen Build-/Hardware-/Owner-Nachweise.

### 📈 Historische Messungen · nicht aktueller Release-Benchmark

**18.10.2026 — Project FPS Candidate**, Ryzen 5 5500 GCC13.2/Ninja Release, Engine `a687c8816fbcc8a7f4d313cf092c6dc17a59f8f7`, Walk(1_24), 20 warmup + 120 samples, ohne laufendes Game. CPU sampling/global/skin inklusive allocations/validation, ohne import/IO/GPU. Pinned alter Vulkan payload 8 floats pro vertex, heute 10 floats; nicht vermischen.

| Asset | Vertices | Triangles | Prims | Skin slots / pose nodes | CPU Median / P95 ms | historische pos+normal / GPU payload B |
| --- | ---: | ---: | ---: | ---: | ---: | ---: |
| Original | 78.456 | 108.582 | 7 | 706 / 709 | 9,428 / 11,919 | 1.882.944 / 2.510.592 |
| Arms | 9.536 | 15.942 | 2 | 81 / 84 | 0,968 / 1,563 | 228.864 / 305.152 |
| Body | 40.532 | 53.682 | 5 | 57 / 60 | 2,289 / 3,350 | 972.768 / 1.297.024 |

Arms+Body 50.068 vertices, ca. 36,2% weniger als Original. Berichteter 0-m-Subset-Drift gilt nur geprüften Samples (bind, clip 0/37/83%). Keine allgemeine Qualitäts-/Hardware-Garantie. Quelle: [First Person Recovery L149–194](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/docs/recovery/FIRST_PERSON_RECOVERY.md#L149-L194).

**20.11.2026 — Fixed-step catch-up Debug** auf Ryzen 5 5500 + RTX 3070 Ti, 1280×720, Engine `50eb844`, Project rifle/materials/Jolt props, andere Builds gleichzeitig aktiv, 12 warmup + 60 samples.

| Debug workload | FPS Mean | Median Frame | P95 Frame |
| --- | ---: | ---: | ---: |
| vorher, mehrfach je catch-up | 1,65 | 596,86 ms | 630,96 ms |
| sichtbare Pose einmal je Bedarf | 13,34 | 63,41 ms | 82,17 ms |

Bericht: 315 physics ticks, 71 poses in 72 frames, beide meshes 71 updates, 71 hand solves erreichbar. Keine isolierte Runtime-Zeit und kein heutiger Release-FPS-Nachweis. Current pendingAnimationSeconds/coalescing erhalten. Quelle: [Progress L191–208](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/docs/recovery/PROGRESS.md#L191-L208).

**18.10.2026 — Project affine hand adapter** (Review base `78bf2b7`, Engine `a687c8816fbcc8a7f4d313cf092c6dc17a59f8f7`): historisch 42/42 CPU CTests, 24 real bind/clip-phase/world-transform cases. 1-mm/0,5° target tolerances, vier Pässe im heutigen Code, invalid rollback und bounded unreachable. Historischer Review-Stand, keine neue visuelle Abnahme. [Progress L1260–1285](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/docs/recovery/PROGRESS.md#L1260-L1285).

### 🧭 Bounded Migration

- **Baseline** · Existing real rigs/poses/contacts, historical source oracles and exact pins
- **Correctness** · analytic transform/curve tests, sample abort, no visual regression
- **Rig schema** · stable mappings, data-driven A1/Project, AST cooker
- **Runtime** · native reference and optional Ozz, interruptible graph, shared assets
- **Consumers** · local/remote, equipment, RND GPU, NET gameplay pose, Studio
- **Acceptance** · actual headless, physical GPU, visual/artist and matched 6v6 gates

**Alle Audit-Quellen:**
- [engine/src/animation/AnimationRuntime.cpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/animation/AnimationRuntime.cpp)
- [engine/include/novacore/animation/AnimationRuntime.hpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/include/novacore/animation/AnimationRuntime.hpp)
- [engine/src/animation/AnimationClip.cpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/animation/AnimationClip.cpp)
- [engine/src/animation/Skeleton.cpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/animation/Skeleton.cpp)
- [engine/include/novacore/animation/Skeleton.hpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/include/novacore/animation/Skeleton.hpp)
- [engine/src/animation/AnimationTypes.cpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/animation/AnimationTypes.cpp)
- [engine/src/assets/GltfAnimationBridge.cpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/assets/GltfAnimationBridge.cpp)
- [engine/include/novacore/assets/GltfDocument.hpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/include/novacore/assets/GltfDocument.hpp)
- [engine/include/novacore/assets/GltfAnimationBridge.hpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/include/novacore/assets/GltfAnimationBridge.hpp)
- [engine/src/animation/ozz/CompressedAnimation.cpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/animation/ozz/CompressedAnimation.cpp)
- [engine/src/animation/ozz/OzzPoseEvaluator.cpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/animation/ozz/OzzPoseEvaluator.cpp)
- [engine/src/animation/ozz/InverseKinematics.cpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/animation/ozz/InverseKinematics.cpp)
- [engine/include/novacore/animation/CompressedAnimation.hpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/include/novacore/animation/CompressedAnimation.hpp)
- [cmake/OzzAnimation.cmake](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/cmake/OzzAnimation.cmake)
- [tests/ozz_animation_tests.cpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tests/ozz_animation_tests.cpp)
- [engine/src/animation/GripProfile.cpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/animation/GripProfile.cpp)
- [engine/include/novacore/animation/GripProfile.hpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/include/novacore/animation/GripProfile.hpp)
- [engine/src/animation/CMakeLists.txt](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/animation/CMakeLists.txt)
- [cmake/Tests.cmake](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/cmake/Tests.cmake)
- [tests/animation_runtime_tests.cpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tests/animation_runtime_tests.cpp)
- [tests/gltf_animation_import_tests.cpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tests/gltf_animation_import_tests.cpp)
- [shaders/vulkan/skin_mesh.comp](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/shaders/vulkan/skin_mesh.comp)
- [engine/src/render/GpuSkinningData.hpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/render/GpuSkinningData.hpp)
- [engine/src/render/vulkan/resources/mesh/GpuMeshSkinningResources.cpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/render/vulkan/resources/mesh/GpuMeshSkinningResources.cpp)
- [engine/src/render/vulkan/passes/compute/SkinningPass.cpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/render/vulkan/passes/compute/SkinningPass.cpp)
- [engine/src/render/vulkan/pipelines/SkinningPipeline.cpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/render/vulkan/pipelines/SkinningPipeline.cpp)
- [tests/vulkan_skinning_parity_tests.cpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tests/vulkan_skinning_parity_tests.cpp)
- [engine/include/novacore/render/Renderer.hpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/include/novacore/render/Renderer.hpp)
- [tools/world_editor/workspaces/character/CharacterPreview.cpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/workspaces/character/CharacterPreview.cpp)
- [tools/world_editor/workspaces/character/CharacterWorkspace.cpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/workspaces/character/CharacterWorkspace.cpp)
- [tools/world_editor/workspaces/character/CharacterGrip.cpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/workspaces/character/CharacterGrip.cpp)
- [tools/world_editor/workspaces/character/CharacterGripInspector.cpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/workspaces/character/CharacterGripInspector.cpp)
- [tools/world_editor/workspaces/character/CharacterTimeline.cpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/workspaces/character/CharacterTimeline.cpp)
- [tools/world_editor/CMakeLists.txt](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/CMakeLists.txt)
- [tools/world_editor/tests/CharacterPoseContracts.cpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/tests/CharacterPoseContracts.cpp)
- [game/src/player/PlayerSkeletalAnimator.cpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/player/PlayerSkeletalAnimator.cpp)
- [game/include/nemisis/player/PlayerSkeletalAnimator.hpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/include/nemisis/player/PlayerSkeletalAnimator.hpp)
- [game/src/player/PlayerAnimation.cpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/player/PlayerAnimation.cpp)
- [game/include/nemisis/player/PlayerAnimation.hpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/include/nemisis/player/PlayerAnimation.hpp)
- [game/src/player/PlayerHandConstraints.cpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/player/PlayerHandConstraints.cpp)
- [game/src/player/ProjectHandConstraints.cpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/player/ProjectHandConstraints.cpp)
- [game/src/player/PlayerFirstPersonRig.cpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/player/PlayerFirstPersonRig.cpp)
- [game/src/dev/DevRangeRenderScene.cpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/dev/DevRangeRenderScene.cpp)
- [game/src/GameApp.cpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/GameApp.cpp)
- [game/src/net/GameAppMatch.cpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/net/GameAppMatch.cpp)
- [game/include/nemisis/net/RemotePoseCadence.hpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/include/nemisis/net/RemotePoseCadence.hpp)
- [game/src/net/MatchRules.cpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/net/MatchRules.cpp)
- [CMakeLists.txt](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/CMakeLists.txt)
- [cmake/novacore-revision.txt](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/cmake/novacore-revision.txt)
- [tools/assets/cook_project_fps_candidate.py](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/tools/assets/cook_project_fps_candidate.py)
- [tools/assets/cook_project_rifle_ready.py](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/tools/assets/cook_project_rifle_ready.py)
- [tools/assets/author_project_rifle_ready.py](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/tools/assets/author_project_rifle_ready.py)
- [docs/recovery/FIRST_PERSON_RECOVERY.md](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/docs/recovery/FIRST_PERSON_RECOVERY.md)
- [docs/recovery/PHASE5_M4_ARMED_IDLE.md](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/docs/recovery/PHASE5_M4_ARMED_IDLE.md)
- [docs/recovery/ASSET_COORDINATE_CONTRACT.md](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/docs/recovery/ASSET_COORDINATE_CONTRACT.md)
- [docs/recovery/PROGRESS.md](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/docs/recovery/PROGRESS.md)
- [tests/player_hand_constraints_tests.cpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/tests/player_hand_constraints_tests.cpp)
- [tests/player_animation_tests.cpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/tests/player_animation_tests.cpp)
- [tests/player_skeletal_animator_tests.cpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/tests/player_skeletal_animator_tests.cpp)
- [tests/player_first_person_rig_tests.cpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/tests/player_first_person_rig_tests.cpp)
- [tests/project_fps_cook_tests.py](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/tests/project_fps_cook_tests.py)
- [tests/project_rifle_ready_cook_tests.py](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/tests/project_rifle_ready_cook_tests.py)

↳ [HQ · P0 · Revisionsregister vor Consumer-Test aktualisieren](../INTEGRATION.md#hq-3d61414d)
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

↳ [NEM · P0 · ANM-12 · ANM-P06e · Nemisis First-/Third-Person und 6v6 Animation Production Acceptance](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/ANM.md#nem-a0e561eb)
Gemeinsame kanonische Aufgabe; ANM ergänzt ausschließlich seinen Consumer-Vertrag.

↳ [STU · P1 · ANM-12 · ANM-P10h · Studio-to-Game Rig-/Animation-Authoring-Acceptance durchführen](../studio/tasks/ANM.md#stu-e47c85dd)
Gemeinsame kanonische Aufgabe; ANM ergänzt ausschließlich seinen Consumer-Vertrag.

**ANM Keywords:** `animation` · `rigging` · `ANM` · `ozz` · `skinning` · `pose` · `constraints` · `studio` · `QA`

---

---

<a name="kapitel-10"></a>

## 📚 GPL · Quellen, Stand und Grenzen

Audit 06.12.2026 · Novacore `b1d639714f68d0d472e1cf8e9c56786522a390ef` · Nemisis `2abcee7e51987c221c7bb60c9b6f2874d54ce116` · Game-Consumer-Pin `4957f2de14a10a8a49c74bc18d77e3904e5375bf` (aus bisherigen Pin-Prüfungen; Engine main ≠ Consumer).

Quellen aus dem tatsächlich vorangegangenen Code-Audit, keine Neuinterpretation früherer Planungen. Kein neuer Build, keine reproduzierten Laufzeitfehler, keine neuen Performance-/Owner-Nachweise. Die folgenden IDs sind neue Planungs-IDs und keine GitHub-Issue-Nummern.

- **GPL-F01–20** · Code-Befunde und Prüfrisiken, Bugtracking
- **GPL-T01–30** · Geplante Test-Fixtures und Oracles, QA
- **GPL-00–12 / GPL-P01–10** · Roadmap und native Tasks
- **Quellen** · Engine-main und Game-head gepinnt; tatsächlicher Consumer-Pin separat

### Gepinnte Quellcodebasis
- [game/src/GameApp.cpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/GameApp.cpp)
- [game/src/net/MatchRules.cpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/net/MatchRules.cpp)
- [game/src/net/MatchSimulation.cpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/net/MatchSimulation.cpp)
- [cmake/FacilityMatch.cmake](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/cmake/FacilityMatch.cmake)
- [game/src/weapons/WeaponSystem.cpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/weapons/WeaponSystem.cpp)
- [configs/weapons/core_trio.json](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/configs/weapons/core_trio.json)
- [engine/src/core/ConfigDocument.cpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/core/ConfigDocument.cpp)
- [engine/src/core/ConfigRegistry.cpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/core/ConfigRegistry.cpp)
- [engine/include/novacore/core/ConfigRegistry.hpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/include/novacore/core/ConfigRegistry.hpp)
- [game/src/weapons/WeaponAttachments.cpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/weapons/WeaponAttachments.cpp)
- [game/include/nemisis/weapons/WeaponAttachments.hpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/include/nemisis/weapons/WeaponAttachments.hpp)
- [game/src/settings/UserSettingsPersistence.cpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/settings/UserSettingsPersistence.cpp)
- [game/src/weapons/WeaponShot.cpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/weapons/WeaponShot.cpp)
- [game/src/weapons/WeaponSimulation.cpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/weapons/WeaponSimulation.cpp)
- [tests/weapon_shot_tests.cpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/tests/weapon_shot_tests.cpp)
- [game/src/player/PlayerHealth.cpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/player/PlayerHealth.cpp)
- [game/include/nemisis/player/PlayerHealth.hpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/include/nemisis/player/PlayerHealth.hpp)
- [tests/player_health_tests.cpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/tests/player_health_tests.cpp)
- [game/src/weapons/WeaponMetrics.cpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/weapons/WeaponMetrics.cpp)
- [tests/weapon_simulation_tests.cpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/tests/weapon_simulation_tests.cpp)
- [CMakeLists.txt](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/CMakeLists.txt)
- [game/include/nemisis/weapons/WeaponTypes.hpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/include/nemisis/weapons/WeaponTypes.hpp)
- [game/include/nemisis/player/PlayerComponents.hpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/include/nemisis/player/PlayerComponents.hpp)
- [game/include/nemisis/movement/MovementTech.hpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/include/nemisis/movement/MovementTech.hpp)
- [game/include/nemisis/movement/MovementSystem.hpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/include/nemisis/movement/MovementSystem.hpp)
- [engine/include/novacore/ecs/World.hpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/include/novacore/ecs/World.hpp)
- [game/include/nemisis/net/FacilityMatch.hpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/include/nemisis/net/FacilityMatch.hpp)
- [engine/src/ecs/World.cpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/ecs/World.cpp)
- [game/src/player/PlayerSpawn.cpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/player/PlayerSpawn.cpp)
- [game/src/net/GameAppMatch.cpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/net/GameAppMatch.cpp)
- [game/src/dev/DevRangeSession.cpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/dev/DevRangeSession.cpp)
- [game/src/dev/DebugTarget.cpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/dev/DebugTarget.cpp)
- [game/src/dev/DevTargetRange.cpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/dev/DevTargetRange.cpp)
- [game/include/nemisis/player/PlayerInputCommand.hpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/include/nemisis/player/PlayerInputCommand.hpp)
- [game/src/movement/MovementSystem.cpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/movement/MovementSystem.cpp)
- [game/src/movement/FacilityMotor.cpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/movement/FacilityMotor.cpp)
- [game/src/ui/GameMenu.cpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/ui/GameMenu.cpp)
- [engine/include/novacore/world/WorldDocument.hpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/include/novacore/world/WorldDocument.hpp)
- [game/src/world/AuthoredWorld.cpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/world/AuthoredWorld.cpp)
- [game/include/nemisis/net/MatchRules.hpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/include/nemisis/net/MatchRules.hpp)
- [configs/game_modes/tdm_control.json](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/configs/game_modes/tdm_control.json)
- [game/src/net/FacilityMatchCodec.cpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/net/FacilityMatchCodec.cpp)
- [game/include/nemisis/dev/DevRangeSession.hpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/include/nemisis/dev/DevRangeSession.hpp)
- [docs/recovery/ROADMAP.md](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/docs/recovery/ROADMAP.md)
- [game/src/net/SnapshotMessages.cpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/net/SnapshotMessages.cpp)
- [game/src/net/FacilityMatchClient.cpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/net/FacilityMatchClient.cpp)
- [tools/world_editor/CMakeLists.txt](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/CMakeLists.txt)
- [tests/hosted_match.py](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/tests/hosted_match.py)
- [tests/local_facility_duel.py](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/tests/local_facility_duel.py)
- [tests/match_rules_tests.cpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/tests/match_rules_tests.cpp)
- [docs/06_GUNPLAY_WEAPONS.md](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/docs/06_GUNPLAY_WEAPONS.md)
- [tests/player_spawn_tests.cpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/tests/player_spawn_tests.cpp)
- [tests/dev_range_session_tests.cpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/tests/dev_range_session_tests.cpp)
- [tests/weapon_attachments_tests.cpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/tests/weapon_attachments_tests.cpp)
- [tests/weapon_metrics_tests.cpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/tests/weapon_metrics_tests.cpp)
- [tests/match_codec_tests.cpp](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/tests/match_codec_tests.cpp)
- [engine/include/novacore/ecs/Components.hpp](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/include/novacore/ecs/Components.hpp)
### Nachweisgrenzen

Bestehende CI-Nachweise aus vorherigen Analysen bleiben Historie. Kein aktuelles GPL-Framework als implementiert ausgeben. Keine vollständige Engine-Reife aus 8/14 Analysen ableiten. Die vollständigen konkreten Contracts, Source-Befunde, Repro und Abnahme sind in den fachlichen Notes und kanonischen Tasks dokumentiert.

**GPL Keywords:** `gameplay` · `GPL` · `character` · `abilities` · `attributes` · `effects` · `inventory` · `interaction` · `authority` · `studio` · `QA`

---

<a name="kapitel-11"></a>

## 📚 CORE · Quellen und kontrollierte Consumer-Migration

Audit 06.12.2026 · Engine Main `b1d639714f68d0d472e1cf8e9c56786522a390ef` · Game Main `2abcee7e51987c221c7bb60c9b6f2874d54ce116` · beide Nemisis-Pins `4957f2de14a10a8a49c74bc18d77e3904e5375bf`. Codebasis der unmittelbar vorausgegangenen Fachanalyse; keine neue Implementierung oder Testausführung. Vor Arbeit erneut Revisionen/Consumer prüfen.

**Migrationsprinzip:** ECS Storage und Job Backend hinter Novacore-Fassaden; vorhandene Player-/Camera-/Match-Consumer, AST Importer und Core ConfigDocument-Pfade als Regression. Keine direkten Library-Typen in Nemisis, kein automatischer Repin. Typed JSON mit legacy adapter und glTF fixture; getComponent Lifetime vor Migration prüfen. Dedicated kompakte State-Adapter erhalten.

- [`engine/src/core/CMakeLists.txt`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/core/CMakeLists.txt)
- [`engine/src/ecs/CMakeLists.txt`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/ecs/CMakeLists.txt)
- [`engine/include/novacore/ecs/World.hpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/include/novacore/ecs/World.hpp)
- [`engine/src/ecs/World.cpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/ecs/World.cpp)
- [`engine/src/core/Application.cpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/core/Application.cpp)
- [`engine/src/core/FixedStep.cpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/core/FixedStep.cpp)
- [`engine/src/core/ConfigDocument.cpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/core/ConfigDocument.cpp)
- [`engine/src/core/ConfigRegistry.cpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/core/ConfigRegistry.cpp)
- [`engine/src/io/FileSystem.cpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/io/FileSystem.cpp)
- [`tests/novacore_smoke_tests.cpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tests/novacore_smoke_tests.cpp)
- [`game/src/player/PlayerSpawn.cpp`](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/player/PlayerSpawn.cpp)
- [`game/src/GameApp.cpp`](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/GameApp.cpp)
- [`game/src/net/GameAppMatch.cpp`](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/net/GameAppMatch.cpp)
- [`cmake/novacore-revision.txt`](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/cmake/novacore-revision.txt)
- [`cmake/novacore-ui-revision.txt`](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/cmake/novacore-ui-revision.txt)

**Native Migration:**

↳ [NEM · P0 · CORE-00 · CORE-P01b · Tatsächliche ECS-/Application-Consumer und Pointer-Lifetimes inventarisieren](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/CORE.md#nem-b4288c36)
CORE-T06/T08/T17/T33; tatsächliche Consumer- und Lifetime-Inventarliste sowie Replay vor Migration.

↳ [NEM · P0 · CORE-11 · CORE-P02e · Lokalen Player-/Camera-ECS-Consumer und Match-Spiegel auf sichere Core-Verträge migrieren](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/CORE.md#nem-d25ee22c)
CORE-T02/T06/T08/T10/T33/T34; Local Player und Camera erhalten alle erforderlichen Components, gemeinsames GPL-State-Gate bleibt.

↳ [NEM · P0 · CORE-07 · CORE-P04e · Nemisis Application-Consumer auf gemeinsame Phasen und sichere Stop-Verträge migrieren](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/CORE.md#nem-a854eb3a)
CORE-T14–T17/T20/T34; MOV-08 und SRV-02 bleiben canonical, Game-Pin erst nach Abnahme.

↳ [NEM · P0 · CORE-11 · CORE-P03f · Nemisis Config-/glTF-Consumer-Parität und Fehler-Recovery abnehmen](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/CORE.md#nem-bbf1b9c3)
CORE-T23–T30/T31; AST und GPL-Consumer-Verträge bestehen; kein stiller Content- oder Gameplaywechsel.

↳ [NEM · P1 · CORE-05 · CORE-P08d · Bestehenden Asset-jthread als gemeinsamen Job-/IO-Consumer pilotieren](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/CORE.md#nem-494bd76f)
CORE-T19/T20/T21; AST-P06 Consumer-Gate bleibt maßgeblich; kein zweiter Asset-Streamer.

↳ [NEM · P0 · CORE-12 · CORE-P10g · Nemisis Core-Consumer, Replay- und 6v6-Parität abnehmen](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/CORE.md#nem-7f52d76a)
CORE-T14–T22/T28–T34; Game und Core-Consumer kompatibel; keine erfundene FPS- oder 6v6-Garantie.

**Engine Integration:** [00 · Gemeinsame Integration & Revisionsregister](Revisionsregister.md); Quellen der früheren Fachbereiche bleiben unverändert.

**CORE Keywords:** `CORE` · `migration` · `source` · `consumer pin` · `compatibility`

---

**🏷️ Keywords:** `Nemisis` · `hq` · `quellen` · `migration`

---

<a name="kapitel-12"></a>

## 📚 WLD · Quellen & Legacy-Migrationsvertrag

Audit 06.12.2026 · Engine `b1d639714f68d0d472e1cf8e9c56786522a390ef` · Game `2abcee7e51987c221c7bb60c9b6f2874d54ce116` · Game/UI-Consumer-Pin `4957f2de14a10a8a49c74bc18d77e3904e5375bf`. Vor Umsetzung erneut abgleichen.

Keine Umbenennung oder Überschreibung alter Map-Quellen. `.map`, `.match`, `.world.json`, gekochte GLB/metadata, source recipes und working copies als getrennte Inputs behandeln. Nysa fixed refs und no-edit source bytes erhalten. Partial Cook nur staged outputs; source migration explicit. Die vollständige fachliche Quellenliste ist auf die drei Development-/Devlog-Notes verteilt.

[`game/src/world/NysaEditorMap.cpp`](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/world/NysaEditorMap.cpp) · [`tests/nysa_editor_map_tests.cpp`](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/tests/nysa_editor_map_tests.cpp) · [`tools/assets/cook_lore_maps.py`](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/tools/assets/cook_lore_maps.py) · [`tools/assets/lore_maps/nysa_terrain.py`](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/tools/assets/lore_maps/nysa_terrain.py) · [`tools/assets/lore_maps/nysa_biome.py`](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/tools/assets/lore_maps/nysa_biome.py) · [`assets/generated/lore_maps/map_nysa_core.metadata.json`](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/assets/generated/lore_maps/map_nysa_core.metadata.json) · [`assets/generated/lore_maps/map_nysa_detail.metadata.json`](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/assets/generated/lore_maps/map_nysa_detail.metadata.json) · [`configs/maps/frontier-yard.world.json`](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/configs/maps/frontier-yard.world.json) · [`docs/NOVACORE_STUDIO_LAUNCHER.md`](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/docs/NOVACORE_STUDIO_LAUNCHER.md)

- [helion.map](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/assets/maps/prototypes/helion.map)
- [kairon.map](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/assets/maps/prototypes/kairon.map)
- [orison.map](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/assets/maps/prototypes/orison.map)
- [nysa.map](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/assets/maps/prototypes/nysa.map)
- [khepra.map](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/assets/maps/prototypes/khepra.map)
- [boreas.map](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/assets/maps/prototypes/boreas.map)
- [umbra.map](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/assets/maps/prototypes/umbra.map)
**Veröffentlichte CI-Evidenz, im vorangegangenen World-Audit anhand Job-Logs überprüft:**

| Lauf / Datum | Ergebnis | Beleg |
| --- | --- | --- |
| Novacore Ubuntu Headless · 05.12.2026 | 22/22; WorldDocument, WorldSurface, WorldJSON, Editor CPU/Input/Assets bestanden; Installed SDK Consumer 1/1 | [Job 145606474150](https://github.com/YoungJibbit95/Novacore-Engine/actions/runs/47498348281/job/145606474150) |
| Nemisis Ubuntu Headless · 04.12.2026 | 59/59 inkl. authored world | [Job 145109750763](https://github.com/YoungJibbit95/Nemisis/actions/runs/47352905805/job/145109750763) |
| Nemisis Windows Headless · 04.12.2026 | 59/59 inkl. authored world | [Job 145109750548](https://github.com/YoungJibbit95/Nemisis/actions/runs/47352905805/job/145109750548) |
| Nemisis Native Studio · 04.12.2026 | fehlgeschlagen: `Editor exited before construction`; Ursache offen | [Job 145109749214](https://github.com/YoungJibbit95/Nemisis/actions/runs/47352905858/job/145109749214) |

Kein neu ausgeführter Build oder Test. Native Software-Vulkan-/GPU-/Owner-Gates getrennt. Nysa Editor Map Test ist im CMake registriert, sein aktueller grüner nativer Lauf wurde nicht nachgewiesen. Headless Game verwendet Consumer-Pin; nicht automatisch mit Engine Main gleichsetzen.

↳ [NEM · P0 · WLD-01 · WLD-P03b · Lore-Cooker von authored Working Copies und Publish-Pfaden entkoppeln](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/WLD.md#nem-51d9a9a3)
Kanonische native Aufgabe; vollständiger Auftrag, Abnahmekriterien, Subtasks und Abhängigkeiten im Task.

↳ [NEM · P0 · WLD-02 · WLD-P03c · Persistente Nysa-Record-IDs und Promotion-Referenzen absichern](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/WLD.md#nem-d2ab168c)
Kanonische native Aufgabe; vollständiger Auftrag, Abnahmekriterien, Subtasks und Abhängigkeiten im Task.

↳ [NEM · P0 · WLD-09 · WLD-P09d · Nemisis World-Package-Adapter und Gameplay-Fingerprint-Parität integrieren](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/WLD.md#nem-b645f5f8)
Kanonische native Aufgabe; vollständiger Auftrag, Abnahmekriterien, Subtasks und Abhängigkeiten im Task.

---

<a name="kapitel-13"></a>

## 🎧 AUD · Quellen & Migration · Advanced Audio Engine

**Geplant** **Audit 06.12.2026**

### 🔬 Belegte Ausgangslage und Revisionskette

Engine `b1d639714f68d0d472e1cf8e9c56786522a390ef` · Game `2abcee7e51987c221c7bb60c9b6f2874d54ce116` · Game/UI-Pin `4957f2de14a10a8a49c74bc18d77e3904e5375bf` · Audit 06.12.2026. Nur Quellcode-/vorhandene CI-Evidenz, keine neue Implementierung, Geräte- oder Hörabnahme.

- Engine-Audio-Header und CPP sind auf Main und dem Game-Pin **bytegleich**: `AudioOutput.hpp` Blob `253e504ecf81dcf761dcdb0fb8534741096e1815`, `AudioOutput.cpp` Blob `0b5865fa7849234542309f0ed90511e84930484c`. Das bestätigt nur diese Dateien, nicht identische SDL-/Build-/Hardware-Konfigurationen.
- `nemisis_game_audio_tests` bestand in den veröffentlichten Headless-Job-Logs vom **04.12.2026** unter Ubuntu Clang (0,01 s) und Windows MSVC (0,04 s); beide Suites 59/59. Laufzeit des Tests ist keine Audiolatenz. Quellen: [CI Ubuntu Job 145109750763](https://github.com/YoungJibbit95/Nemisis/actions/runs/47352905805/job/145109750763) · [CI Windows Job 145109750548](https://github.com/YoungJibbit95/Nemisis/actions/runs/47352905805/job/145109750548).
- CMake registriert `nemisis_game_audio_tests` ohne `--device`. `deviceSmoke()` ist separater Testpfad: Open, vier Silence-Voices, gleichpriorisierte Ablehnung, höhere Priority, Play/Close/Reopen. Er wurde hier nicht neu ausgeführt; auch die CI-Nachweise bestätigen ihn nicht.
- Native Studio CI bleibt gesondert offen: [Run 47352905858](https://github.com/YoungJibbit95/Nemisis/actions/runs/47352905858), „Editor exited before construction“. Keine Audio-Ursache daraus ableiten.
- `vcpkg.json` deklariert miniaudio; Integrations-README beschreibt Paketverfügbarkeit, nicht laufenden Consumer. Kein produktiver miniaudio-, HRTF-, Acoustic- oder Voice-Chat-Consumer nachgewiesen. [`vcpkg.json`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/vcpkg.json) · [`docs/integrations/README.md`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/docs/integrations/README.md).

### 📎 Audit-Anker

| Datei / Referenz | Worum es geht |
| --- | --- |
| [`engine/src/platform/AudioOutput.cpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/platform/AudioOutput.cpp) | SDL Pool, Input Queue, Gain, Fehlerpfad |
| [`engine/include/novacore/platform/AudioOutput.hpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/include/novacore/platform/AudioOutput.hpp) | 24 kHz, vier Voices, S16, App thread |
| [`game/src/audio/GameAudio.cpp`](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/audio/GameAudio.cpp) | 12 Synthese-Cues, Bitset, Priority, resetEvents |
| [`game/include/nemisis/audio/GameAudio.hpp`](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/include/nemisis/audio/GameAudio.hpp) | TickAudio, CueHistory |
| [`game/src/GameApp.cpp`](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/GameApp.cpp) | 232 Open; 439 Close; 825 Audio Tick; 2464 Reset |
| [`game/src/net/GameAppMatch.cpp`](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/net/GameAppMatch.cpp) | 257–284 Counter-/Feedback; 289–370 Remote Pose |
| [`game/src/net/FacilityMatchClient.cpp`](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/net/FacilityMatchClient.cpp) | 113–166 Reconciliation / neue Commands |
| [`game/src/net/FacilityMatchCodec.cpp`](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/net/FacilityMatchCodec.cpp) | 92–124 Remote Pose Codec |
| [`game/src/player/PlayerAnimation.cpp`](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/player/PlayerAnimation.cpp) | 651–676 Gait Markers |
| [`game/src/movement/FacilityMotor.cpp`](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/movement/FacilityMotor.cpp) | 157–163 Landing Impact vor Clip |
| [`game/include/nemisis/dev/GreyboxCollision.hpp`](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/include/nemisis/dev/GreyboxCollision.hpp) | Ground/Contact Identity |
| [`game/src/player/PlayerCameraRig.cpp`](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/player/PlayerCameraRig.cpp) | gameplayEyePosition |
| [`game/include/nemisis/settings/GameSettings.hpp`](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/include/nemisis/settings/GameSettings.hpp) | keine Audio Settings |
| [`game/src/settings/UserSettingsPersistence.cpp`](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/settings/UserSettingsPersistence.cpp) | keine Audio-Persistenz |
| [`tests/game_audio_tests.cpp`](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/tests/game_audio_tests.cpp) | testClips, testEvents, deviceSmoke |
| [`CMakeLists.txt`](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/CMakeLists.txt) | 818–822 CTest ohne --device |
| [`tools/world_editor/CMakeLists.txt`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/CMakeLists.txt) | Editor-Module, kein Audio Workspace |

**Externe Library-Kandidaten:** [miniaudio Manual](https://miniaud.io/docs/manual/) · [Steam Audio C API](https://valvesoftware.github.io/steam-audio/doc/capi/) · [OpenAL Soft](https://github.com/kcat/openal-soft) · [Opus](https://opus-codec.org/) · [SDL_GetAudioStreamQueued](https://wiki.libsdl.org/SDL3/SDL_GetAudioStreamQueued) · [SDL_ClearAudioStream](https://wiki.libsdl.org/SDL3/SDL_ClearAudioStream) · [SDL_GetAudioDeviceFormat](https://wiki.libsdl.org/SDL3/SDL_GetAudioDeviceFormat) · [SDL_OpenAudioDevice](https://wiki.libsdl.org/SDL3/SDL_OpenAudioDevice)

Backend-/Lizenz-/Hardware-Abnahme noch offen; keine neue externe Integration. Die vollständigen technischen Verträge stehen in den drei Development-Notes; originale Nutzerplanung bleibt erhalten.

### Quellen & Keywords (AUD)

[`engine/src/platform/AudioOutput.cpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/platform/AudioOutput.cpp) · [`engine/include/novacore/platform/AudioOutput.hpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/include/novacore/platform/AudioOutput.hpp) · [`game/src/audio/GameAudio.cpp`](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/audio/GameAudio.cpp) · [`tests/game_audio_tests.cpp`](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/tests/game_audio_tests.cpp) · [`vcpkg.json`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/vcpkg.json) · [`docs/integrations/README.md`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/docs/integrations/README.md) · [CI Ubuntu Job 145109750763](https://github.com/YoungJibbit95/Nemisis/actions/runs/47352905805/job/145109750763) · [CI Windows Job 145109750548](https://github.com/YoungJibbit95/Nemisis/actions/runs/47352905805/job/145109750548)

Keywords: AUD, Audio Engine, Events, Sample Clock, Voice Lifetime, Surface Audio, Spatialization, HRTF, Acoustics, Mixer, Studio.

---

<a name="kapitel-14"></a>

## 📚 STU · Source Map, Revisions- und Testnachweise

Die Quellcodeanalyse 06.12.2026 basiert auf den folgenden konkreten Dateien. Die Dokumentation am 07.12. übernimmt die Analyse, führt keinen neuen Engine-Build aus.

| Nachweis | Stand |
| --- | --- |
| Engine Main | b1d639714f68d0d472e1cf8e9c56786522a390ef |
| Game Main | 2abcee7e51987c221c7bb60c9b6f2874d54ce116 |
| Beide Game/UI-Pins | 4957f2de14a10a8a49c74bc18d77e3904e5375bf |
| Native CI 04.12.2026 | 6 erfolgreiche Schritte, Construction Startup x11 not available, Workspace nicht erreicht |
| Nysa Sample Bay | 17 records (12 box/4 mesh/1 marker), schema 2 |
| Nemisis Catalog | 171 records (148 mesh/20 texture/2 material/1 scene) |
| UI Gallery 04.12.2026 | Historische 1080p CPU P99 idle 0,1111 ms/tab cycling 0,5518 ms; GPU overlay getrennt 0,047104/0,054272 ms |

### Geprüfte Quellen aus dem Audit

- [`tools/world_editor/CMakeLists.txt`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/CMakeLists.txt)
- [`cmake/Shaders.cmake`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/cmake/Shaders.cmake)
- [`engine/include/novacore/render/Renderer.hpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/include/novacore/render/Renderer.hpp)
- [`engine/include/novacore/render/UiDrawData.hpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/include/novacore/render/UiDrawData.hpp)
- [`engine/src/assets/WorldSurface.cpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/assets/WorldSurface.cpp)
- [`engine/src/render/CMakeLists.txt`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/render/CMakeLists.txt)
- [`engine/src/render/UiDrawData.cpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/render/UiDrawData.cpp)
- [`engine/src/render/VulkanUiRenderer.cpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/src/render/VulkanUiRenderer.cpp)
- [`CMakeLists.txt`](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/CMakeLists.txt)
- [`cmake/RmlUi.cmake`](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/cmake/RmlUi.cmake)
- [`cmake/novacore-ui-revision.txt`](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/cmake/novacore-ui-revision.txt)
- [`docs/NOVACORE_STUDIO_LAUNCHER.md`](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/docs/NOVACORE_STUDIO_LAUNCHER.md)
- [`docs/ui/UI_DESIGN_SYSTEM.md`](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/docs/ui/UI_DESIGN_SYSTEM.md)
- [`docs/ui/UI_ROADMAP.md`](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/docs/ui/UI_ROADMAP.md)
- [`game/src/main.cpp`](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/main.cpp)
- [`game/src/movement/MovementConfig.cpp`](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/movement/MovementConfig.cpp)
- [`game/src/player/PlayerCameraRig.cpp`](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/player/PlayerCameraRig.cpp)
- [`game/src/player/PlayerFirstPersonRig.cpp`](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/player/PlayerFirstPersonRig.cpp)
- [`game/src/player/PlayerSkeletalAnimator.cpp`](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/player/PlayerSkeletalAnimator.cpp)
- [`game/src/player/PlayerSpawn.cpp`](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/player/PlayerSpawn.cpp)
- [`game/src/ui/GameMenu.cpp`](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/ui/GameMenu.cpp)
- [`game/src/ui/RmlRenderBridge.cpp`](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/ui/RmlRenderBridge.cpp)
- [`game/src/ui/UiShowcase.cpp`](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/ui/UiShowcase.cpp)
- [`game/src/world/AuthoredWorld.cpp`](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/world/AuthoredWorld.cpp)
- [`game/src/world/NysaEditorMap.cpp`](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/game/src/world/NysaEditorMap.cpp)
- [`tests/editor_native_roundtrip.py`](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/tests/editor_native_roundtrip.py)
- [`tests/hosted_match.py`](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/tests/hosted_match.py)
- [`tests/nysa_editor_map_tests.cpp`](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/tests/nysa_editor_map_tests.cpp)
- [`tests/world/studio_project_roundtrip.py`](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/tests/world/studio_project_roundtrip.py)
- [`tests/world/studio_wall_construction.py`](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/tests/world/studio_wall_construction.py)
- [`tests/world/studio_workspace_roundtrip.py`](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/tests/world/studio_workspace_roundtrip.py)
- [`tools/Launch-NovaCoreStudio.ps1`](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/tools/Launch-NovaCoreStudio.ps1)
- [`tools/Launch-WorldEditor.ps1`](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/tools/Launch-WorldEditor.ps1)
- [`tools/studio/Run-StudioValidation.py`](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/tools/studio/Run-StudioValidation.py)
- [`tools/world_editor/app/EditorApplication.cpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/app/EditorApplication.cpp)
- [`tools/world_editor/assets/AssetBrowser.cpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/assets/AssetBrowser.cpp)
- [`tools/world_editor/assets/AssetPreview.cpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/assets/AssetPreview.cpp)
- [`tools/world_editor/assets/CatalogThumbnails.cpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/assets/CatalogThumbnails.cpp)
- [`tools/world_editor/assets/WorldMeshResources.cpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/assets/WorldMeshResources.cpp)
- [`tools/world_editor/construction/RoomTool.cpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/construction/RoomTool.cpp)
- [`tools/world_editor/construction/WallTool.cpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/construction/WallTool.cpp)
- [`tools/world_editor/document/EditorSession.cpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/document/EditorSession.cpp)
- [`tools/world_editor/document/EditorSession.hpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/document/EditorSession.hpp)
- [`tools/world_editor/document/TransformEdit.cpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/document/TransformEdit.cpp)
- [`tools/world_editor/document/WorldFile.cpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/document/WorldFile.cpp)
- [`tools/world_editor/input/EditorCommands.cpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/input/EditorCommands.cpp)
- [`tools/world_editor/input/InputRouting.cpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/input/InputRouting.cpp)
- [`tools/world_editor/main.cpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/main.cpp)
- [`tools/world_editor/platform/EditorPlatform.cpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/platform/EditorPlatform.cpp)
- [`tools/world_editor/platform/StudioEventQueue.cpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/platform/StudioEventQueue.cpp)
- [`tools/world_editor/project/PlaytestLaunch.cpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/project/PlaytestLaunch.cpp)
- [`tools/world_editor/ui/studio/StudioAssetBrowser.cpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/ui/studio/StudioAssetBrowser.cpp)
- [`tools/world_editor/ui/studio/StudioDockLayout.cpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/ui/studio/StudioDockLayout.cpp)
- [`tools/world_editor/ui/studio/StudioDrawData.cpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/ui/studio/StudioDrawData.cpp)
- [`tools/world_editor/ui/studio/StudioNumericField.cpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/ui/studio/StudioNumericField.cpp)
- [`tools/world_editor/ui/studio/StudioPanels.cpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/ui/studio/StudioPanels.cpp)
- [`tools/world_editor/ui/studio/StudioShading.cpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/ui/studio/StudioShading.cpp)
- [`tools/world_editor/ui/studio/StudioTheme.cpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/ui/studio/StudioTheme.cpp)
- [`tools/world_editor/ui/studio/StudioUi.cpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/ui/studio/StudioUi.cpp)
- [`tools/world_editor/ui/studio/StudioUi.hpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/ui/studio/StudioUi.hpp)
- [`tools/world_editor/viewport/EditorCamera.cpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/viewport/EditorCamera.cpp)
- [`tools/world_editor/viewport/EditorViewport.cpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/viewport/EditorViewport.cpp)
- [`tools/world_editor/workspaces/StudioWorkspace.hpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/workspaces/StudioWorkspace.hpp)
- [`tools/world_editor/workspaces/WorkspaceTabs.cpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/workspaces/WorkspaceTabs.cpp)
- [`tools/world_editor/workspaces/character/CharacterGrip.cpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/workspaces/character/CharacterGrip.cpp)
- [`tools/world_editor/workspaces/character/CharacterGripInspector.cpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/workspaces/character/CharacterGripInspector.cpp)
- [`tools/world_editor/workspaces/character/CharacterPreview.cpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/workspaces/character/CharacterPreview.cpp)
- [`tools/world_editor/workspaces/character/CharacterPreview.hpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/workspaces/character/CharacterPreview.hpp)
- [`tools/world_editor/workspaces/character/CharacterTimeline.cpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/workspaces/character/CharacterTimeline.cpp)
- [`tools/world_editor/workspaces/character/CharacterWorkspace.cpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/workspaces/character/CharacterWorkspace.cpp)
- [`tools/world_editor/workspaces/diagnostics/DiagnosticsWorkspace.cpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/workspaces/diagnostics/DiagnosticsWorkspace.cpp)
- [`tools/world_editor/workspaces/diagnostics/DiagnosticsWorkspace.hpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/workspaces/diagnostics/DiagnosticsWorkspace.hpp)
- [Native CI](https://github.com/YoungJibbit95/Nemisis/actions/runs/47352905858/job/145109749214)
- [Diagnose-Artefakt (vorhanden, nicht separat ausgewertet)](https://github.com/YoungJibbit95/Nemisis/actions/runs/47352905858/artifacts/15850853756)
- [StudioPanels am Game-Pin](https://github.com/YoungJibbit95/Novacore-Engine/blob/4957f2de14a10a8a49c74bc18d77e3904e5375bf/tools/world_editor/ui/studio/StudioPanels.cpp)
- [EditorSession am Game-Pin](https://github.com/YoungJibbit95/Novacore-Engine/blob/4957f2de14a10a8a49c74bc18d77e3904e5375bf/tools/world_editor/document/EditorSession.cpp)
- [WorldDocument am Game-Pin](https://github.com/YoungJibbit95/Novacore-Engine/blob/4957f2de14a10a8a49c74bc18d77e3904e5375bf/engine/include/novacore/world/WorldDocument.hpp)
- [Nysa Sample Bay](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/configs/maps/nysa-sample-bay.world.json)
- [Katalog](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/configs/assets/nemisis_assets.json)
- [SDL_DestroyProcess](https://wiki.libsdl.org/SDL3/SDL_DestroyProcess)

Keine neu ausgeführten Builds, UI-/Device-/Hardware-/Owner-Abnahmen. Keine automatisch aktualisierten GitHub-Status.

### 🔗 Quellen und Keywords · STU

Fachanalyse 06.12.2026 · Engine `b1d639714f68d0d472e1cf8e9c56786522a390ef` · Game `2abcee7e51987c221c7bb60c9b6f2874d54ce116` · beide Game/UI-Pins `4957f2de14a10a8a49c74bc18d77e3904e5375bf`. Dokumentation 07.12.2026.

[`tools/world_editor/CMakeLists.txt`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/CMakeLists.txt) · [`tools/world_editor/app/EditorApplication.cpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/app/EditorApplication.cpp) · [`tools/world_editor/document/EditorSession.hpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/document/EditorSession.hpp) · [`tools/world_editor/document/WorldFile.cpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/document/WorldFile.cpp) · [`tools/world_editor/ui/studio/StudioUi.cpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/ui/studio/StudioUi.cpp) · [`tools/world_editor/ui/studio/StudioDrawData.cpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/ui/studio/StudioDrawData.cpp) · [`tools/world_editor/ui/studio/ImGui.cmake`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/ui/studio/ImGui.cmake) · [`tools/world_editor/workspaces/StudioWorkspace.hpp`](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/tools/world_editor/workspaces/StudioWorkspace.hpp) · [`tools/studio/Run-StudioValidation.py`](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/tools/studio/Run-StudioValidation.py) · [`docs/NOVACORE_STUDIO_LAUNCHER.md`](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/docs/NOVACORE_STUDIO_LAUNCHER.md) · [`docs/ui/UI_ROADMAP.md`](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/docs/ui/UI_ROADMAP.md) · [Native CI](https://github.com/YoungJibbit95/Nemisis/actions/runs/47352905858/job/145109749214)

Keywords: STU, Studio, Editor, Document, Transactions, ImGui, Preview, RmlUi, Runtime Roundtrip, Native QA.
