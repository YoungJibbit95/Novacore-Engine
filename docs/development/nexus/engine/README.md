# NovaCore Engine · Architekturplan

[R54 · Rendering, 165 FPS und die zwölf Vergleichsszenarien](RENDERING_165.md)

[Gemeinsame Integration](../README.md) · **NovaCore Engine** · [Nemisis](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/README.md) · [NovaCore Studio](../studio/README.md)

[Entwicklung](reference/Entwicklung.md) · [Roadmap](reference/Roadmap.md) · [Befunde](reference/Befunde.md) · [Ideen](reference/Ideen.md) · [Abnahme](reference/Abnahme.md) · [Verlauf](reference/Verlauf.md)

**288 Engine-Aufgaben** verteilen sich auf 17 Bestandsaufgaben und 271 fachliche Arbeitspakete. Sechs Integrationen sind in Nexus als erledigt erfasst. Der Plan setzt auf den vorhandenen C++23-Modulen auf. Jeder Umbau braucht einen Vergleich mit dem bisherigen Verhalten und einen benannten Anwendungsfall in Spiel oder Studio.

## Vom Tick bis zur Ausgabe

- **Zeit und Zustand.** Eingabeereignisse erhalten eine Zeitbasis und Gerätekennung. Ein fester Simulationstick liest daraus Commands. Die Welt besitzt die Entity-Generationen und Komponenten. Systeme melden Strukturänderungen an definierten Synchronisationspunkten an. Replays machen die Reihenfolge überprüfbar.
- **Ressourcen und Lebensdauer.** Ein stabiler Asset-Schlüssel bezeichnet den Inhalt, eine Revision den konkreten Stand. Import, Aufbereitung und Laufzeit erhalten getrennte Verantwortlichkeiten. Ein laufender Auftrag hält die benötigte Revision bis zum Abschluss. Ein veraltetes Ergebnis darf beim Projektwechsel die neue Vorschau nicht ersetzen.
- **Ausgabe.** Rendering, Animation und Audio erhalten bestätigte Daten aus dem Simulationstick. Das Render-Backend besitzt die GPU-Lebensdauer. Animation veröffentlicht nur vollständig ausgewertete Posen. Headless-Läufe müssen mit demselben Spielzustand ohne Grafik- oder Audiogerät auskommen.

## Erste technische Entscheidungen

1. [Core und ECS messen](tasks/CORE.md#eng-7a8bd1fd). Den bestehenden Speicheraufbau mit identischen Eingaben und Mutationsfolgen vermessen. Änderungen an Stores, Jobs und Reflection erst anhand derselben Testfälle beurteilen.
2. [Engine-Issue #6 in prüfbare Schnittstellen aufteilen](tasks/BASE.md#eng-02760448). Für die Grafik führt der Pfad über [Resize und Renderziele](tasks/BASE.md#eng-b7f1b167) und die [Nysa-Messung](tasks/BASE.md#eng-e0ef80a2) zur [Ressourcenmessung](tasks/BASE.md#eng-3b345e40). Anschließend kann die [Frame-Orchestrierung](tasks/BASE.md#eng-0b67fe15) aufgeteilt werden. Das Helion-Ziel von 165 FPS bei 1080p entspricht rund 6,06 ms pro Frame und steht als Planwert im [Renderer-Fachplan](reference/Entwicklung.md).
3. [Asset-Baseline erfassen](tasks/AST.md#eng-a0cc50c6). Import, aufbereitete Daten und Endergebnis an denselben Assets prüfen. Die [Extraktion der Szenenknoten](tasks/BASE.md#eng-4947baab) muss die bestehende Transformation und die Skinning-Ergebnisse erhalten.
4. **Unabhängig starten.** [Zeitstempel für Eingaben](tasks/MOV.md#eng-068eeb14), [Netzwerktraces](tasks/NET.md#eng-74e479b8), [Headless-Server](tasks/SRV.md#eng-a91d1c42), [Poseauswertung](tasks/ANM.md#eng-dcb03efd) und [Audiomessung](tasks/AUD.md#eng-45c1446c) haben laut Nexus keine direkten Vorgänger. Die [vollständige Reihenfolge](../ORDER.md) zeigt danach die Übergaben.

## Arbeitspakete nach Fachbereich

Die Nummern in den Titeln stammen aus dem Fachplan. Die Spalte P0 zählt Aufgaben mit dieser Kennzeichnung im Titel. Die separate Priorität der Nexus-Karte steht im jeweiligen Detailblatt.

| Paket | Aufgaben | P0 | Ziel und Abnahme |
| --- | ---: | ---: | --- |
| [BASE · Bestand und erste Abnahmen](tasks/BASE.md) | 17 | 2 | Ausgangsverhalten festhalten. KCC, LOD, Material- und Importänderungen brauchen reproduzierbare Vergleiche. |
| [CORE · Core und ECS](tasks/CORE.md) | 37 | 13 | Entity-Lebensdauer, Speicher, Jobs, Konfiguration und Diagnostik an deterministischen Testwelten vergleichen. |
| [AST · Assets und Content-Pipeline](tasks/AST.md) | 24 | 17 | Import validieren, gemeinsame Geometrie und Revisionen identifizieren, Cache-Treffer und Abbrüche prüfen. |
| [RND · Rendering und GPU-Ressourcen](tasks/RND.md) | 24 | 6 | Sichtbarkeit, Uploads, Beleuchtung und Bildqualität bei identischer Kamera messen. Geräteeigenschaften und Rückfallpfade erfassen. |
| [PHY · Physik und Kollision](tasks/PHY.md) | 32 | 21 | Formen, Abfragen und Kontakte über Rampen, Kanten und bewegte Plattformen vergleichen. Backend erst nach Replay und Messung wählen. |
| [MOV · Movement und Eingabe](tasks/MOV.md) | 12 | 7 | Eingabezeiten und Motorgrenzen definieren. Dieselbe Eingabefolge muss reproduzierbare Bewegung erzeugen. |
| [NET · Netzwerk und Replikation](tasks/NET.md) | 20 | 10 | Commands und Snapshots versionieren. Verlust, Reihenfolge, Wiederholung und Korrekturen anhand gespeicherter Verläufe prüfen. |
| [SRV · Dedicated Server](tasks/SRV.md) | 18 | 10 | Tick, Deadline, Shutdown und Ressourcenverbrauch mit einem eigenständigen Serverprozess nachweisen. |
| [ANM · Animation und Rigging](tasks/ANM.md) | 24 | 8 | Transformationsräume, Posen und Skinning gegen eine CPU-Referenz prüfen. Ungültige Ergebnisse vollständig verwerfen. |
| [GPL · Gameplay-Framework](tasks/GPL.md) | 20 | 6 | Gemeinsame Definitionen, Identitäten und Tick-Schnittstellen anbieten. Die Spielregeln bleiben bei Nemisis. |
| [WLD · Welt und Level](tasks/WLD.md) | 27 | 4 | Stabile Objekt-IDs, Formatversionen, Zellen und Kollision beim Speichern, Laden und Entladen prüfen. |
| [AUD · Audio](tasks/AUD.md) | 29 | 10 | Gerätewechsel, Offline-Mix, Stimmenbudget und räumliche Wiedergabe getrennt testen. |
| [STU · Studio und Authoring](tasks/STU.md) | 4 | 0 | Editorübergreifende Laufzeitdienste bereitstellen und am realen Vorschau- oder Playtestpfad prüfen. |

## Übergabe

Die Engine liefert öffentliche Header, wiederverwendbare Targets, Tests und eine konkrete Revision. Das Spiel prüft seine Konfiguration gegen diese Revision. 51 direkte Verweise auf Nemisis und sechs auf Studio bezeichnen fachliche Voraussetzungen im Plan. Die Engine baut weiterhin eigenständig.

[Modulgrenzen](../../../architecture/MODULAR_ARCHITECTURE.md) · [Aktuelle Quellstruktur](../../../architecture/ENGINE_SOURCE_MAP.md) · [Technische Roadmap](../../ENGINE_EXECUTION_ROADMAP.md) · [Prüfprotokoll](../../../recovery/TEST_AUDIT.md)
