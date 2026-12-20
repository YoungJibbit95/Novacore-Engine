# RND26 · GTAO-Konturen und direkte Sonne

NovaCore `0f672bf7ffe1d6932c260fea772936720a23185e` mit dem separaten
RND25-Shader. [Nexus RND-05](../development/nexus/engine/tasks/RND.md#eng-00e5893a).

## Änderungen

- Zwei Tiefen-Gathers liefern Zentrum und Achsennachbarn. Die kleinere
  einseitige Ableitung der inversen Tiefe bestimmt die Normale. An einem
  lokalen Extremum fällt die Steigung nur dann auf null, wenn die kleinere
  Änderung mehr als ein Viertel der größeren erreicht. Die diagonalen
  Abtastpunkte runden bei einem halben Pixel auf beiden Seiten nach außen.
- Gerundete Horizontproben müssen über der Tangentialebene liegen. Ein
  isolierter Anstieg zählt zu 70 %, ein zweiter mit mindestens halber Höhe
  stützt ihn vollständig. Nahe Kontakte können den Anstieg alleine stützen.
  Der mittlere Abtastpunkt rückt von 32 auf 28 % der Suchstrecke. Der
  Kontaktzusatz sinkt bei überlappenden Blockern beider Halbschnitte.
  Radius 95 cm, Kontaktbereich 20 cm, maximal 42 Pixel und 18 Horizontproben.
  Hintergrund zur dünnen Geometrie in [XeGTAO](https://github.com/GameTechDev/XeGTAO#thin-occluder-conundrum).
- `receiverNormal`, `horizon`, `integrateSlice` und `sliceOcclusion`
  trennen Rekonstruktion, Suche und Integration im registrierten
  `gtao.frag`. Neue Includes bräuchten explizite Abhängigkeiten in
  `cmake/Shaders.cmake`. Ein vorhandenes Tiefenbinding, 24 Byte Push-Konstanten.
- Texturierte Weltmaterialien berechnen Schatten und Wolken für das direkte
  Sonnenlicht nur bei positivem N·L und N·V, entsprechend `materialDirectLight`.
  Die Prüfung verwendet die finale Shading-Normale. Schattenbias verwendet
  weiterhin die geometrische Normale, Fülllicht und Nebel bleiben unabhängig.

## Prüfung

`py -3 -B tests/check_gtao.py` mit Clang 22.1.7 unter Windows führt die
GLSL-Rechenwege als C++ mit simulierten Texturzugriffen aus. Die Werte sind
Verdunklungsanteile vor TAA bei Stärke 1. Das CPU-Modell bildet die acht
zentrierten Jitterpositionen durch verschobene Tiefenproben nach.

| Prüfgröße | Ausgang | Kandidat |
| --- | ---: | ---: |
| Maximale Eigenverdunklung, 2.592 projizierte Ebenenproben | 0,023199 | 0,000033 |
| Schwankungsbreite an einer 0,5 Pixel breiten Strebe | 0,156781 | 0,076831 |
| 25-mm-Kontakt | 0,201220 | 0,201220 |
| Breite Stufe | 0,453734 | 0,458530 |
| Mittlerer absoluter Fehler an 216 Ecken gegen geometrische Winkelintegration | 0,093066 | 0,091671 |

3.751 Bogenpaare mit maximal 0,00000037 Abweichung zur trigonometrischen
Formel. 256 direkte GGX-Fälle mit identischem Beitrag und korrekter Anzahl
der Sichtbarkeitsaufrufe. `glslc -O` und `spirv-val --target-env vulkan1.0`
bestanden für GTAO und sechs Mesh-Fragmente. GTAO hat 967 statt 984 statische
SPIR-V-Instruktionen. Zwei Gathers ersetzen fünf einzelne Tiefenabfragen,
lesen dabei acht Texel einschließlich überlappender und ungenutzter Werte.

Das Review fand einen asymmetrischen Tiefensprung an einer geneigten
Fläche. Im ersten Entwurf entstand dort eine Eigenverdunklung von
0,364232. Der beidseitige Regressionstest misst nach der Korrektur null.

## Aurelia und offene Abnahme

Der vorab gemessene Sonnenlicht-Versuch hat für alle vier texturierten
Varianten dieselben Shader-Hashes wie RND26. Nemisis `6fed460`, native
1920 × 1080, TAA, Nordzufahrt 1594–4817, GPU-Queries per Submission zugeordnet.
Bei `b25r` und `f25` sank der GPU-World-Median von 3,831 auf 3,640 ms.
Das Framezeit-p99 stieg von 7,074 auf 7,399 ms. Drei von neun Bildpaaren
waren bytegleich. Über alle neun Paare änderten sich 30 Pixel um mehr als
fünf 8-Bit-Stufen in mindestens einem Kanal, maximal 16 Stufen.
Die beiden Läufe enthielten noch das frühere GTAO.

Die Integration prüft das kombinierte Paket mit wiederholten Vergleichsläufen
auf derselben Route. GTAO liegt im World-Abschnitt vor WorldHistory.
Insbesondere nahe Stufen, Laub vor der Fassade, kleine Schlitze,
Schwenks und den Übergang zur Distanzblende prüfen. Die Tiefenheuristik
kann eine echte schmale Wand als isolierten Blocker einstufen. GPU-Zeit
des neuen GTAO und das 6,06-ms-Ziel bleiben offen.
