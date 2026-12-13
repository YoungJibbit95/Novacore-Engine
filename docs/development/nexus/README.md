# Architektur und Entwicklungsplanung

**Gemeinsame Integration** · [NovaCore Engine](engine/README.md) · [Nemisis](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/README.md) · [NovaCore Studio](studio/README.md)

[Hauptplan](reference/Hauptplan.md) · [Revisionsregister](reference/Revisionsregister.md) · [Quellen](reference/Quellen.md)

**Stand 13. Dezember 2026.** Für Nemisis steht eine vollständige Facility-Runde mit zwei echten Clients an. Für Studio zählt der Weg von einer bearbeiteten Nysa-Kopie bis zum Start derselben Karte im Spiel. Beide Prüfungen brauchen bekannte Revisionen. Das [Revisionsregister](INTEGRATION.md#hq-3d61414d) ist die gemeinsame Voraussetzung für 30 direkte Folgeaufgaben.

| Zuständigkeit | Offen | In Arbeit | Erledigt | Aufgaben | Teilschritte |
| --- | ---: | ---: | ---: | ---: | ---: |
| [NovaCore Engine](engine/README.md) | 282 | 0 | 6 | 288 | 1617 |
| [Nemisis](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/README.md) | 148 | 2 | 5 | 155 | 821 |
| [NovaCore Studio](studio/README.md) | 88 | 0 | 6 | 94 | 487 |
| [Gemeinsame Integration](INTEGRATION.md) | 4 | 0 | 0 | 4 | 15 |
| **Gesamt** | **522** | **2** | **17** | **541** | **2.940** |

[Alle Aufgaben in Abhängigkeitsreihenfolge](ORDER.md) · [Offene Einstiegspunkte](#einstieg) · [Revisionsabgleich](#revisionen) · [Fachbereiche](#fachbereiche)

Die Statuswerte sind der Nexus-Stand. Bei einer als erledigt markierten Integration kann eine Geräteprüfung noch offen sein. Die 12 von 14 dokumentierten Fachanalysen beschreiben den Umfang der Planung. Für die beiden weiteren Analysen enthält der Export keine eigenen Aufgabenserien.

## Gemeinsame Architektur

NovaCore stellt die wiederverwendbaren Schnittstellen bereit. Nemisis bestimmt die Spielregeln und besitzt die Projektdaten. Studio bearbeitet diese Daten mit den Schnittstellen der jeweiligen Fachsysteme. Ein Engine-Paket kann einen Test im Spiel voraussetzen. Die C++-Abhängigkeit bleibt dabei einseitig.

```mermaid
flowchart LR
  Studio["NovaCore Studio"] -->|liest und schreibt| Source["Nemisis-Projektdaten"]
  Source -->|Validieren und aufbereiten| Package["Versionierter Katalog und Welt"]
  Package -->|Laden| Game["Nemisis Client und Host"]
  Studio -->|Vorschau| API["Öffentliche NovaCore-API"]
  Game -->|Simulation und Ausgabe| API
  Game -->|Trace, Build und Ergebnis| Studio
```

### Reihenfolge für die Integration

1. **Revisionen festhalten.** [Engine, Spiel und beide Pins prüfen](INTEGRATION.md#hq-3d61414d). Das Protokoll nennt Build, Plattform, Katalog, Karte und Testlauf. Die Zuordnung von Spiel- und Engine-Änderungen steht im [gemeinsamen Register](reference/Revisionsregister.md).
2. **Kandidat prüfen.** [Griffpositionen](studio/tasks/BASE.md#stu-d356f998) und [Mesh-Kollision](studio/tasks/BASE.md#stu-a7d8fd76) getrennt auf dem Kandidaten prüfen. Erst mit beiden Ergebnissen folgt die [gemeinsame Prüfung in Spiel und Studio](INTEGRATION.md#hq-d697e9b8). Eine [Änderung der Produktionspins](INTEGRATION.md#hq-b7530974) erfordert die separate Freigabe und eine Wiederholung auf dem integrierten Stand.
3. **Spielrunde belegen.** Nach dem Revisionsabgleich kann der [reproduzierbare Match-Test](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/BASE.md#nem-7893fa02) unabhängig von der Pin-Migration beginnen. Darauf folgen [zwei echte Clients](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/BASE.md#nem-e09692a3) und der [Abgleich von HUD und Replikation](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/BASE.md#nem-bf5967c0). Erst mit der Abnahme der Runde und dem [Nysa-Roundtrip](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/BASE.md#nem-49af50ae) kann der [Transfer auf Nysa und Helion](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/BASE.md#nem-78b178e8) bewertet werden.
4. **Studio prüfen.** [Nysa-Referenzmessung](engine/tasks/BASE.md#eng-e0ef80a2) → [Weltformate inventarisieren](engine/tasks/WLD.md#eng-5f82c907) → [Editor-Workflows aufzeichnen](studio/tasks/STU.md#stu-0e6eb00f) → [nativen Startfehler isolieren](studio/tasks/STU.md#stu-a1b082a7). Für die [abschließende Studio-Abnahme](studio/tasks/STU.md#stu-6b57d20b) sind 17 direkte Voraussetzungen hinterlegt.

Diese Wege zeigen ausgewählte Übergaben. Die vollständigen Voraussetzungen stehen auf jeder Karte. Die [43 Stufen](ORDER.md) ergeben sich aus 1.863 gerichteten Aufgabenbeziehungen. Sie geben die Tiefe im Graphen an. Laufzeiten, Personal und Termine sind offen.

<a name="einstieg"></a>

## Elf offene Aufgaben ohne offene Vorgänger

Die Liste nennt mögliche Starts. Bei Entscheidungen und Tests zählen weiterhin die auf der Karte beschriebenen Freigaben und Nachweise.

| Zuständigkeit | Arbeitspaket | Direkte Folgeaufgaben |
| --- | --- | ---: |
| Gemeinsame Integration | [Revisionsregister vor Consumer-Test aktualisieren](INTEGRATION.md#hq-3d61414d) | 30 |
| NovaCore Engine | [NET-00 · NET-P01 · Packet-/Command-/Snapshot-Trace und Network-Metriken etablieren](engine/tasks/NET.md#eng-74e479b8) | 12 |
| NovaCore Engine | [CORE-00 · CORE-P01a · Core-/ECS-Baseline und Contract-Fixtures erfassen](engine/tasks/CORE.md#eng-7a8bd1fd) | 8 |
| NovaCore Engine | [MOV-07 · MOV-P02a · Timestamped Input Event Queue, Device IDs und Clock Mapping entwickeln](engine/tasks/MOV.md#eng-068eeb14) | 6 |
| NovaCore Engine | [ANM-01 · ANM-P01d · Native Pose-Auswertung transaktional und revisionssicher machen](engine/tasks/ANM.md#eng-dcb03efd) | 5 |
| NovaCore Engine | [AUD-00 · AUD-P01a · AudioOutput-Baseline und Offline-/Device-Diagnostik erfassen](engine/tasks/AUD.md#eng-45c1446c) | 5 |
| NovaCore Studio | [World: geordnete Multi-Selection mit Gruppen-Undo](studio/tasks/BASE.md#stu-abaf3bf8) | 4 |
| NovaCore Engine | [SRV-01 · SRV-P02a · Novacore Server-Scaffold als tickbasierten Headless Smoke korrigieren](engine/tasks/SRV.md#eng-a91d1c42) | 3 |
| NovaCore Engine | [Engine Issue #6 in Contracts schneiden](engine/tasks/BASE.md#eng-02760448) | 2 |
| Nemisis | [Issue #6 auf verbleibende FP-Anforderungen triagieren](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/BASE.md#nem-d4a591ad) | 1 |
| Gemeinsame Integration | [Projektstatus und Devlogs abgleichen](INTEGRATION.md#hq-bd45ffe7) | 0 |

<a name="revisionen"></a>

## Revisionsabgleich am 13. Dezember

| Prüfpunkt | Befund | Konsequenz |
| --- | --- | --- |
| NovaCore | [b1d6397](https://github.com/YoungJibbit95/Novacore-Engine/commit/b1d639714f68d0d472e1cf8e9c56786522a390ef) integriert [#128](https://github.com/YoungJibbit95/Novacore-Engine/pull/128). Der [Dokumenttyp](https://github.com/YoungJibbit95/Novacore-Engine/blob/b1d639714f68d0d472e1cf8e9c56786522a390ef/engine/include/novacore/world/WorldDocument.hpp) enthält Schema 4 für Mesh-Kollision. | Vorschau, Speicherung, erneutes Laden und Kollision mit dem tatsächlichen Verbraucher nachweisen. |
| Nemisis | [2abcee7](https://github.com/YoungJibbit95/Nemisis/commit/2abcee7e51987c221c7bb60c9b6f2874d54ce116) referenziert für [Spiel](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/cmake/novacore-revision.txt) und [Studio](https://github.com/YoungJibbit95/Nemisis/blob/2abcee7e51987c221c7bb60c9b6f2874d54ce116/cmake/novacore-ui-revision.txt) [4957f2d](https://github.com/YoungJibbit95/Novacore-Engine/blob/4957f2de14a10a8a49c74bc18d77e3904e5375bf/engine/include/novacore/world/WorldDocument.hpp) mit Schema 3. | Vor dem Schreiben einer Karte die Zielversion prüfen. Eine Kopie für den Test mit Schema 4 verwenden. |
| Native Prüfung | Der [Linux-Lauf](https://github.com/YoungJibbit95/Nemisis/actions/runs/47352905858/job/145109749214) brach beim X11-Start vor dem Konstruktionstest ab. [Headless](https://github.com/YoungJibbit95/Nemisis/actions/runs/47352905805) und [Launcher](https://github.com/YoungJibbit95/Nemisis/actions/runs/47352905720) bestanden separat. | Startumgebung reproduzieren, anschließend Konstruktion und Arbeitsbereiche erneut ausführen. |
| Präsentation | [#129](https://github.com/YoungJibbit95/Nemisis/pull/129) und [#130](https://github.com/YoungJibbit95/Nemisis/pull/130) sind Entwürfe. | Die beiden Karten laufen in Nexus unter „In Arbeit“. Native Sichtprüfung und Integration sind offen. |

<a name="fachbereiche"></a>

## Fachbereiche und Zuständigkeiten

Eine Zelle öffnet alle zugehörigen Aufgaben des jeweiligen Teams. Die erste Zeile enthält die Bestandsaufgaben und Owner-Ideen. Vier gemeinsame Aufgaben stehen separat im [Integrationsplan](INTEGRATION.md).

| Fachbereich | Engine | Spiel | Studio |
| --- | ---: | ---: | ---: |
| BASE · Bestand und erste Abnahmen | [17](engine/tasks/BASE.md) | [16](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/BASE.md) | [17](studio/tasks/BASE.md) |
| RND · Rendering und GPU-Ressourcen | [24](engine/tasks/RND.md) | [1](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/RND.md) | [1](studio/tasks/RND.md) |
| AST · Assets und Content-Pipeline | [24](engine/tasks/AST.md) | [1](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/AST.md) | [2](studio/tasks/AST.md) |
| PHY · Physik und Kollision | [32](engine/tasks/PHY.md) | [3](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/PHY.md) | [1](studio/tasks/PHY.md) |
| MOV · Movement und Eingabe | [12](engine/tasks/MOV.md) | [22](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/MOV.md) | [3](studio/tasks/MOV.md) |
| NET · Netzwerk und Replikation | [20](engine/tasks/NET.md) | [14](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/NET.md) | [2](studio/tasks/NET.md) |
| SRV · Dedicated Server | [18](engine/tasks/SRV.md) | [20](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/SRV.md) | [1](studio/tasks/SRV.md) |
| ANM · Animation und Rigging | [24](engine/tasks/ANM.md) | [15](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/ANM.md) | [5](studio/tasks/ANM.md) |
| GPL · Gameplay-Framework | [20](engine/tasks/GPL.md) | [22](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/GPL.md) | [5](studio/tasks/GPL.md) |
| CORE · Core und ECS | [37](engine/tasks/CORE.md) | [6](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/CORE.md) | [4](studio/tasks/CORE.md) |
| WLD · Welt und Level | [27](engine/tasks/WLD.md) | [15](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/WLD.md) | [9](studio/tasks/WLD.md) |
| AUD · Audio | [29](engine/tasks/AUD.md) | [17](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/AUD.md) | [6](studio/tasks/AUD.md) |
| STU · Studio und Authoring | [4](engine/tasks/STU.md) | [3](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/STU.md) | [38](studio/tasks/STU.md) |

## Herkunft und Pflege

Die Quelle ist der Nexus-Export **Project Nemisis Planung**, Version 2, vom 12. Dezember 2026 um 11:25:56 UTC. Die SHA-256-Prüfsumme der Runtime lautet `956432453b7266c2ab5a5d1620de24294d1e2aee1fe13ee05d1c880e28c5db41`. Alle 21 Fachnotizen stimmen inhaltlich mit den Markdown-Begleitdateien überein. Die drei Mindmaps sind Navigationsansichten. Wiederholte Aufgabenverweise, Checklisten in Notizen und Canvas-Knoten zählen jeweils nur über ihre native Aufgaben-ID.

Jede Karte enthält die vollständige UUID, den Quelltext der Planung, die Teilschritte und die Verweise auf Vorgänger und Nachfolger. Das Linkziel setzt sich aus Bereich und den ersten acht Zeichen der UUID zusammen. Die Teilaufgaben-IDs stehen an den Kontrollkästchen im Markdown-Quelltext. Bei späteren Abgleichen die UUID als Schlüssel verwenden. Eine Umsetzung mit Revision, Test und Ergebnis im zugehörigen Fortschrittsprotokoll nachweisen. Die Fachnotizen bewahren die zeitliche Einordnung der damaligen Befunde.

[Quellen und Migrationshinweise](reference/Quellen.md) · [Fortschritt der Engine](../../recovery/PROGRESS.md) · [Fortschritt des Spiels](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/recovery/PROGRESS.md)
