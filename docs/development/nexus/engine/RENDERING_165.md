# Rendering für Nemisis und NovaCore

**26. Dezember 2026 · Produktionsplan R54**
Ziel des Owners sind glaubwürdiges Licht, Material und Wetter bei stabilen **165 echten Bildern pro Sekunde im Multiplayer**. Die zehn Bildvorlagen geben die visuelle Richtung vor. Der Katalog hat 248 Einträge in 19 Bereichen, zwölf Szenarien und neun Gestaltungsprinzipien. Asynchronous Compute ist in zwei Bereichen enthalten. Die Alternativen bleiben vergleichbar, bis Messungen eine Entscheidung tragen.

## Stand und nächste Entscheidung

**Im Engine-Hauptzweig.** Die Außenmaterialien mit GGX und Blattlicht, Höhennebel und HDR-Bloom sowie die begrenzte planare Reflexion sind in den Änderungen [202](https://github.com/YoungJibbit95/Novacore-Engine/pull/202), [204](https://github.com/YoungJibbit95/Novacore-Engine/pull/204) und [207](https://github.com/YoungJibbit95/Novacore-Engine/pull/207) enthalten. Der zusammengeführte Grafikstand f97fe13 vor der Änderung am Shader-Paket in [209](https://github.com/YoungJibbit95/Novacore-Engine/pull/209) ist die Referenz für den nächsten Engine-Vergleich. Die Spielintegration und lokale Vorarbeiten werden getrennt geprüft.

**Lokal in R54.** Der Renderer prüft Verdeckung konservativer, hält die Detailstufe bei kleinen Größenänderungen stabil und sortiert Geometrie vor der Spiegelung aus. Zusätzlich ändern sich Dämmerung, Wolkenlicht und Dunst, Absorption im See, Wasserfilm, Schnee und Farberhalt im Bloom. Im nachgestellten Kameralauf sanken die Detailwechsel von 350 auf 295. Im isolierten Markttest sank der Median der CPU-Vorbereitung der Spiegelung von 719 auf 541 µs. Beides sind Offline-Befunde. Die Bildqualität und der Zeitgewinn auf der GPU bleiben offen.

**Auf dem Gerät in R53.** Der lokale Vulkan-Build lief auf der festgelegten Kamerastrecke in 1280 × 720. Die Zeitwerte messen Frameabstände der Anwendung. Pro Abschnitt blieben nach Aufwärmen und Ausschluss einer vermischten Protokollzeile 239 gültige Messungen. Der R54-Uferausbau war noch nicht enthalten.

| Ort | Median in ms | p99 in ms | Frames bis 6,06 ms |
| --- | ---: | ---: | ---: |
| Park | 3,72 | 4,31 | 238 von 239 |
| Promenade | 4,17 | 5,08 | 239 von 239 |
| See | 4,86 | 5,68 | 239 von 239 |
| Nasser Markt | 2,99 | 3,93 | 239 von 239 |

Am See liegen nur 0,38 ms zwischen dem gemessenen p99 und dem Zielwert. Der 720p-Lauf belegt weder 1080p noch ein besetztes Match. Die gemeinsame Entscheidung von Studio- und Render-Leitung ist, erst die Kosten zu messen und danach genau einen zusätzlichen Beleuchtungseffekt auszuwählen.

## Vereinbarte Reihenfolge

1. **Vergleich im Match vorbereiten.** Renderer und QA frieren Engine, Spiel, Treiber, Binär- und Asset-Hashes, Sichtfeld, interne und ausgegebene Auflösung, Sonne, Wetter, Eingaben und Besetzung ein. Sichtbarkeit, Himmel und Oberflächen erst einzeln gegen R53 und dann zusammen vergleichen. Die Weltänderung von 6.284 auf 6.308 Objekte bekommt einen eigenen Durchgang. Je Profil ein Kaltstart und mindestens drei warme Durchläufe. Zielprofil des bestehenden RND165-MATCH ist 1080p auf der RTX 3070 Ti. Aurelia in unterstützter Besetzung prüfen, danach 6v6 auf einer dafür freigegebenen Karte. Erheben müssen wir CPU-Simulation, Renderthread, GPU-Zeitstempel pro Pass, Präsentation, VRAM-Spitze im Gerätebudget, Nachladen und Wartezeiten. p50, p99, Überschreitungen und längste Serie angeben. Ziel p99 ≤ 6,06 ms bei nativer Bildfolge. Bei Überschreitung zuerst den größten gemessenen Engpass verkleinern. RND-08 a0b24358, RND-05 055604f3, RND-01 7a184f4b, RND-02 c963a833, RND-03 60779bce.
2. **Bewegte Bildbereiche sichtbar prüfen.** WorldHistory, Jitter und die vorhandene Rückprojektion mit Ansichten für Bewegungsvektoren, neu sichtbare Pixel, verworfene Historie und reaktive Flächen untersuchen. Lokale Waffe, entfernte Figuren, Blätter im Wind, Wasser, Leuchten und Partikel getrennt testen. Bei Zoom, Teleport, Kameraschnitt und Größenwechsel darf kein altes Bild an einer Silhouette haften. Vorherige Transformationen korrigieren, bevor ein weiterer Verlaufsspeicher oder Upscaler hinzukommt. RND-05 93094eac und 00e5893a, RND-06 f7ba1998, 3ad90626, 425bb45b und 3397328e.
3. **Einen Effekt am Waldrand auswählen.** Map Design und Studio liefern einen festen Bildausschnitt mit kontrolliertem Maßstab, Blattmasken, Rauheit, Normalen und Lichtrichtung. Fehlt vor allem Bodenkontakt, zuerst die Sonnen- und Kontaktschatten testen. Fehlt räumliche Tiefe im Gegenlicht, stattdessen einen lokal begrenzten Nebel in reduzierter Auflösung mit vorhandener Tiefe und Schattendaten testen. RND-04 5c01aace und 751ff853, RND-06 c574e3a4. Vorher und nachher dieselbe Bewegungssequenz und Gegenprobe ohne Effekt messen. Nur bei lesbaren Gegnerkonturen, fehlerfreier Rückprojektion und eingehaltenem Budget übernehmen. Andernfalls bleibt der bisherige Pfad aktiv.

Der erste Schritt kann mit Replays, Protokollierung und CPU-Tests beginnen. Die Geräteabnahme benötigt ein eigenes freigegebenes Zeitfenster. Die Folgeschritte sind Vorschläge zur Freigabe. Die bestehenden Aufgaben und ihre Voraussetzungen bleiben gültig.

## Zuordnung der 19 Themen

| Bereich im Katalog | Verankerung | Nächster Nachweis oder Entscheidung |
| --- | --- | --- |
| 01 Architektur | RND-01, 03, 04 | Bestehende Compute-Sichtbarkeit und indirekte Draws messen. Clustered Forward+ bei vielen lokalen Lichtern gegen den heutigen Pfad stellen. G-Buffer, Visibility Buffer, Render Graph, Bindless und zusätzliche Queues nur bei belegtem Engpass untersuchen. |
| 02 Lichttransport | RND-04, 07 | Innenhof mit Himmel und Sonne als Kontrolle. Diffuse Probes und SH zuerst gegen Innenraumlecks prüfen. DDGI, SSGI, ReSTIR und Path Tracing bleiben getrennte Versuche. Emission und Beleuchtung der Umgebung getrennt messen. |
| 03 Schatten und AO | RND-04, 05 | Am Baumfuß Kontakt, Kaskadenübergang und GTAO vergleichen. PCSS, virtuelle Schatten, Bent Normals und RT benötigen jeweils einen nachweisbaren Gewinn. |
| 04 Geometrie | RND-03, 07 | Sichtbare Dreiecke, LOD-Wechsel, falsche Verdeckung und Aufwand der indirekten Befehle erfassen. Meshlets, HLOD und Streaming erst bei nachgewiesenem Geometriedruck. |
| 05 Materialien | RND-04, 06 | Metall, Blatt, Stein und Lack bei gleichem Licht prüfen. Rauheit, Fresnel und Detailnormalen vor zusätzlichen Schichten, Transmission, Anisotropie und Relief abgleichen. |
| 06 Atmosphäre | RND-06 | Sonnenhöhe und Blickrichtung variieren. Himmelsfarbe, Dunst und Umgebungslicht müssen zusammenpassen. LUTs und Mehrfachstreuung gegen die heutige Näherung testen. |
| 07 Nebel | RND-06, 05 | Höhennebel als Kontrolle. Lokale Streuung mit begrenzter Reichweite und stabiler Historie gegen ein räumliches Gitter abwägen. |
| 08 Wolken | RND-06 | Gegenlicht und Schattenbewegung der Wolkenschicht prüfen. Erst bei sichtbarer fehlender Parallaxe ein niedrig aufgelöstes Volumen erproben. |
| 09 Vegetation | RND-06, 03 | Blattunterseiten, Lichtdurchlass, Fernformen und Windbewegung prüfen. Assetrechte dokumentieren. Freie Laufwege und Gegnerlesbarkeit erhalten. |
| 10 Gelände | RND-06, 02 | An Ufer und Wegkanten Masken, Höhenmischung, Wiederholung und Übergang zum Mesh vergleichen. Terrain-LOD und virtuelle Texturen hängen vom Speicherprofil ab. |
| 11 Wasser | RND-06, 05 | Seeboden, Ufersaum, Fresnel und Reflexion aus flachem und steilem Winkel prüfen. Bei Tiefensprüngen Tiefenprobe vor komplexeren Wellen. FFT bleibt für große Gewässer reserviert. |
| 12 Wetter und Nässe | RND-06 | Regenfilm auf Asphalt gegen trockene Kontrolle und geschützte Fläche prüfen. Danach Regenverdeckung, Ablauf und Trocknung bewerten. |
| 13 Schnee und Eis | RND-06 | Neigung, Material und Wind am Dach vergleichen. Dauerhafte Schneehöhe, Spuren, Schmelzen und Eis brauchen eigene Zustandsdaten. |
| 14 Reflexionen und Transparenz | RND-04, 05, 07 | Verdeckung und Lücken der aktiven Spiegelebene prüfen. Lokale Probes oder SSR gezielt ergänzen. Glas und Partikel separat auf Reihenfolge testen. |
| 15 Kamera und Ausgabe | RND-04, 05 | Highlights, Emissionsfarbe, Belichtungswechsel und HUD vergleichen. ACES und AgX als alternative Kurven testen. HDR10 braucht einen eigenen Ausgabeversuch. Filmische Unschärfe bleibt optional. |
| 16 Zeitliche Rekonstruktion | RND-05 | Schritt 2 ist Voraussetzung für AA, TSR, dynamische Auflösung und optionale Herstellerpfade. Zwischenbilder zählen nicht als native Matchframes. |
| 17 Raytracing und neuronale Verfahren | RND-07 | Nur bei Hardwareunterstützung eine klar isolierte Ray Query mit BLAS/TLAS, Rauschfilter und vollständigem Raster-Fallback. Neuronale Rekonstruktion separat bewerten. |
| 18 Welt und Speicher | RND-01, 02, 03 | Kalten Kartenwechsel und Mip-Wechsel unter Druck messen. Speicherbudget, Uploads und Freigabe vor neuen Seitenformaten, Weltpartitionen oder Koordinatenmodellen prüfen. |
| 19 Skalierung | RND-08, 05 | Tatsächliche Engpässe anhand von Zeitstempeln bestimmen. Tiefenvorlauf, Batching, halbe Auflösung und adaptive Abtastung einzeln vergleichen. |

## Zwölf Szenarien als Abnahmefälle

| Szenario | Vergleich | Entscheidungskriterium |
| --- | --- | --- |
| Nebelwald | Gegenlicht mit und ohne lokale Streuung | Baumreihen differenzierbar, Gegnerkontur bleibt sichtbar |
| Sonnenwald | Bewegte Blätter über einer Figur | Kein Flackern an Blattkanten oder Kontaktverlust |
| See | Flacher Blick, hohe Kamera, Uferwechsel | Keine Spiegelung durch Land, ruhiger Übergang zum Ufer |
| Sonnenuntergang | Sonne im und außerhalb des Bildes | Stabiler Horizont und farbige Glanzlichter |
| Wiese | Sprint und seitliche Kamerafahrt | Keine sprunghaften Dichtewechsel |
| Bewölkung | Lichtwechsel über gleicher Fläche | Himmel, Schatten und Umgebungslicht bleiben synchron |
| Nasse Stadt bei Nacht | Kalte und warme Leuchte auf trockenem und nassem Stein | Lichtquelle, Spiegelung und Wasserfilm bleiben unterscheidbar |
| Schnee | Hang, Weg und Überdachung | Plausible Ablagerung und ruhige Ferne |
| Innenraum | Durchgang zwischen Sonne und Schatten | Keine auffälligen Lichtlecks oder Belichtungssprünge |
| Große Welt | Kalter Kartenwechsel und schnelle Durchfahrt | Speicherobergrenze und Nachladestörungen erfasst |
| Foto und Film | Stillstand und langsame Fahrt | Hochwertige Ausgabe separat vom Spielprofil beurteilt |
| Leistung | Identisches Match auf mehreren Qualitätsstufen | Zeitbudget, Lesbarkeit und Eingabeverhalten bleiben nachvollziehbar |

[Aufgabenkatalog und Kennungen](tasks/RND.md) · [Architekturplan](README.md)
