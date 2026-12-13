# NovaCore Studio · Architektur und Produktplanung

[Gemeinsame Integration](../README.md) · [NovaCore Engine](../engine/README.md) · [Nemisis](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/README.md) · **NovaCore Studio**

[Entwicklung](reference/Entwicklung.md) · [Roadmap](reference/Roadmap.md) · [Befunde](reference/Befunde.md) · [Ideen](reference/Ideen.md) · [Abnahme](reference/Abnahme.md) · [Verlauf](reference/Verlauf.md)

**94 Studio-Aufgaben** umfassen 88 offene Pakete und sechs in Nexus erfasste Abschlüsse. Die erste unabhängige Aufgabe ist die [geordnete Mehrfachauswahl mit gemeinsamem Undo](tasks/BASE.md#stu-abaf3bf8). Der Referenzfall ist eine Gruppe von Wandelementen. Nach Verschieben, Abbrechen, Rückgängig und Wiederholen müssen aktive Auswahl, Transformationswerte und Dokumentrevision konsistent sein.

## Arbeitsbereiche und Zielbild

Der [Workspace-Katalog](../../../../tools/world_editor/workspaces/StudioWorkspace.hpp) führt fünf aktive Bereiche. Die zehn Designreferenzen enthalten fünf zusätzliche Ansichten. Der Code nennt außerdem **Third Person Presentation**. Die Planung sieht eine gemeinsame Rig- und Kamerabasis für beide Perspektiven vor. Ob die dritte Person eine eigene Oberfläche erhält, bleibt eine Produktentscheidung.

| Arbeitsbereich | Nächster prüfbarer Ablauf |
| --- | --- |
| Map & World und Content Browser | [Portal ziehen und abbrechen](tasks/BASE.md#stu-61ae9cc1), dann platzieren, Undo/Redo ausführen und das [gespeicherte Ergebnis im Spiel prüfen](tasks/STU.md#stu-927c54c5). |
| Character und Skeleton & Animation | [Charakter zusammenstellen](tasks/STU.md#stu-4395fa67), Pose und [GPU-Palette](tasks/STU.md#stu-3b66a4d5) mit derselben CPU-Referenz vergleichen. |
| Engine Diagnostics | [Messung mit Quelle und Revision speichern](tasks/STU.md#stu-fc29c453) und zum [auslösenden Testfall](tasks/STU.md#stu-a2d46810) zurückkehren. |
| Rigging & Item Attachment, First Person und Third Person | [Gemeinsame Vorschauperspektiven](tasks/STU.md#stu-46c2d39c) mit identischem Rig, Clip, Kamera und Socket prüfen. |
| Materials & Lighting | [Materialparameter sichern und wieder öffnen](tasks/STU.md#stu-ecd7e21b). Der [Shader-Graph](tasks/STU.md#stu-965926c3) bleibt ein eigenes Forschungspaket. |
| Gameplay Studio | [Gemeinsame Graph-Bedienung](tasks/STU.md#stu-c3d984be) an typisierten Fachoperationen und am [Spieltest](tasks/GPL.md#stu-500f11ea) prüfen. |
| UI & Menu Editor | Zuerst [einen realen Nemisis-Screen anbinden](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/STU.md#nem-e9266f5d), dann [Editor- und Spielansicht vergleichen](tasks/STU.md#stu-706e3e52). |

## Architektur eines Bearbeitungsvorgangs

1. **Projekt öffnen.** [Fähigkeiten und Revisionen prüfen](tasks/STU.md#stu-1d0b022a). Das Projekt liefert Quellort, Katalog, Spiel-Build und unterstützte Dokumentversionen. Die öffentliche Spielrevision verwendet Schema 3. Für neue Mesh-Kollisionen in Schema 4 ist der [Abgleich beider Verbraucher](../README.md#revisionen) erforderlich.
2. **Änderung vorbereiten.** [Ungesicherte Änderungen je Dokument verfolgen](tasks/STU.md#stu-5174cdbe). Inspector, Hierarchie, Timeline und Viewport verwenden gemeinsame Operationen. Die Gruppe wird vollständig validiert, bevor Undo und Revision fortgeschrieben werden.
3. **Vorschau veröffentlichen.** Aufträge an die Dokument- und Asset-Revision binden. Beim Wechsel A → B → A ein altes Ergebnis verwerfen. Ein Abbruch erhält die vorherige Vorschau. Die Simulationswelt der Vorschau hat ihre eigene Lebensdauer.
4. **Speichern und starten.** Nach Save und Reopen die aufbereiteten Daten gegen die [erwartete Build-, Welt- und Manifestkennung](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/development/nexus/tasks/STU.md#nem-9704e6a4) prüfen. Für jeden [Playtest](tasks/STU.md#stu-aea6faca) Startparameter, Prozess, Logs und Beendigung derselben Sitzung zuordnen.

## Abnahme auf dem Referenzprojekt

Der letzte dokumentierte native Linux-Lauf endete beim X11-Start. Zuerst die [Testumgebung und Workloads](tasks/STU.md#stu-0e6eb00f) belegen und den [Startfehler nachvollziehen](tasks/STU.md#stu-a1b082a7). Danach Konstruktion und Workspace-Wechsel einschließlich Fokusverlust, Drag-Abbruch und Wiederherstellung testen. Die [Windows- und HiDPI-Abnahme](tasks/BASE.md#stu-01348655) ergänzt die Software-Vulkan-Prüfung. Für die [Gesamtabnahme](tasks/STU.md#stu-6b57d20b) müssen die freigegebenen Abläufe mit dem gespeicherten Projekt im Spiel funktionieren.

## Arbeitspakete nach Fachbereich

Die Nummern in den Titeln stammen aus dem Fachplan. Die Spalte P0 zählt Aufgaben mit dieser Kennzeichnung im Titel. Die separate Priorität der Nexus-Karte steht im jeweiligen Detailblatt.

| Paket | Aufgaben | P0 | Ziel und Abnahme |
| --- | ---: | ---: | --- |
| [BASE · Bestand und erste Abnahmen](tasks/BASE.md) | 17 | 3 | Nysa, Auswahl, Portalplatzierung, Vorschau, Bedienung und bekannte Owner-Ideen nach ihrem jeweiligen Status prüfen. |
| [STU · Studio und Authoring](tasks/STU.md) | 38 | 8 | Dokumente, Commands, Inspector, Vorschau, Diagnostik und Playtest teilen sich Projektidentität und Lebensdauer. |
| [WLD · Welt und Level](tasks/WLD.md) | 9 | 3 | Weltobjekte und Ebenen mit stabilen IDs bearbeiten. Kollision und Platzierung im Spiel nach erneutem Laden prüfen. |
| [AST · Assets und Content-Pipeline](tasks/AST.md) | 2 | 0 | Importstatus, Preview und Inhaltsaktionen an den tatsächlichen Katalog und die Asset-Revision binden. |
| [RND · Rendering und GPU-Ressourcen](tasks/RND.md) | 1 | 0 | Vorschau und Diagnose am Renderer messen. Ressourcen beim Wechsel oder Schließen freigeben. |
| [PHY · Physik und Kollision](tasks/PHY.md) | 1 | 0 | Kollisionsformen und Abfragen im Viewport anhand der Laufzeitdaten kontrollieren. |
| [MOV · Movement und Eingabe](tasks/MOV.md) | 3 | 0 | Eingabeverlauf, Bewegungsprofile und Strecken mit demselben Replay inspizieren. |
| [ANM · Animation und Rigging](tasks/ANM.md) | 5 | 0 | Rigs, Sockets, Clips und Kurven über gemeinsame Zeit- und Transformationsräume bearbeiten. |
| [GPL · Gameplay-Framework](tasks/GPL.md) | 5 | 0 | Typisierte Gameplay-Daten im Editor ändern und im Spiel gegen das erwartete Verhalten prüfen. |
| [CORE · Core und ECS](tasks/CORE.md) | 4 | 0 | Dokumentbefehle und Properties an die gemeinsamen Typ- und Lebensdauerregeln anbinden. |
| [NET · Netzwerk und Replikation](tasks/NET.md) | 2 | 0 | Client- und Serverereignisse derselben Sitzung nach Tick und Quelle auffindbar machen. |
| [SRV · Dedicated Server](tasks/SRV.md) | 1 | 0 | Hostprozess und lokale Tests mit den Daten des gewählten Projekts starten und beenden. |
| [AUD · Audio](tasks/AUD.md) | 6 | 1 | Mixer, Quellen und Ereignisse an der aktiven Audioausgabe überprüfen. Hörtest separat dokumentieren. |

[Produktionsplan](../../../architecture/studio/STUDIO_PRODUCTION_PLAN.md) · [Editor-Handbuch](../../../wiki/World-Editor.md) · [Spielseitiger Start](https://github.com/YoungJibbit95/Nemisis/blob/main/docs/NOVACORE_STUDIO_LAUNCHER.md)
