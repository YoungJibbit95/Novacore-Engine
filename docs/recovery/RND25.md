# RND25 · SSR-Kontinuität an Silhouetten

NovaCore-Basis `0f672bf7ffe1d6932c260fea772936720a23185e`.
Teil von [RND-05](../development/nexus/engine/tasks/RND.md#eng-00e5893a).
Der private SSR-Pfad liegt in `postprocessing/history/reflections.glsl` und wird von
`world_history.comp` eingebunden. Der bestehende Ort und die Build-Abhängigkeit
passen zur Zuständigkeit des Shaders. Änderungen an Ressourcen oder der öffentlichen
Schnittstelle sind für diesen Schritt nicht erforderlich.

## Verhalten

Eine Tiefenstufe kann den Treffertest umkehren, während der hintere
Strahlpunkt zufällig innerhalb der Dickentoleranz liegt. Die bisherige
Bisection konnte so Hintergrund oder Himmel und eine getrennte
Vordergrundsilhouette als eine getroffene Fläche interpretieren.
Der Shader hält jetzt die schon gelesene Szenentiefe am vorderen
Intervallende fest. Ein Himmelssample dort verwirft den Treffer.
Die SSR-Konfidenz fällt zwischen einer und zwei vorhandenen
Dickentoleranzen Tiefensprung stetig auf null. Bei Null bleibt die bereits
beleuchtete Fläche sichtbar. Der Strahl verwendet weiterhin höchstens
zwölf grobe Tiefenabfragen und fünf Schritte zur Verfeinerung, mit den
gleichen Strahllängen und Roughness-Grenzen. Der GTAO-Pass bleibt aktiv.

Echte Treffer genau an einer Kontur und auf sehr steilen, durchgängigen
Flächen können Konfidenz verlieren. Das tritt auf, wenn die beiden
abgetasteten Tiefen die Kontinuitätsschwelle überschreiten.
Die erste falsche Kreuzung beendet den Strahl weiterhin. Eine Probe für
außerhalb des Bilds liegende Reflektoren bleibt eine eigene Aufgabe.

## Isolierte Prüfung

- Neun numerische Fälle mit punktabgetasteten Tiefenprofilen. Ebene,
  geneigte Fläche und ein schmaler Streifen mit passenden Proben behalten
  ihre Konfidenz. Sprünge von Hintergrund oder Himmel auf Vordergrund
  fallen im gewählten Beispiel von 0,997 auf 0,000. Ein kleinerer Sprung
  fällt auf 0,637. Tiefer Überschuss und ein fehlender Treffer bleiben null.
- `rnd25_review` (gpt-6.3-astra, high) bestätigte das Tiefenintervall,
  den punktweisen Sampler und die Abfragegrenzen. Kein blockierender
  Befund. Der ergänzte Grenzfall aus dem Review zeigt 1,000 auf 0,000 für
  eine durchgängige steile Fläche. Deshalb auch streifende Winkel im
  Vulkan-Bildvergleich prüfen.
- Vulkan SDK 1.4.350.0. `glslc -O` und `spirv-val --target-env vulkan1.0`
  bestanden für WorldHistory vor und nach der Änderung sowie für GTAO als
  Kontrolle. WorldHistory wächst von 24.656 auf 25.256 Bytes und von
  1.345 auf 1.380 statische SPIR-V-Instruktionen. Image-Operationen
  bleiben statisch bei 9 Fetch, 9 SampleExplicitLod, 2 Gather und 1 Write.
  Diese Zahlen messen weder GPU-Laufzeit noch Bildqualität.

## Abnahme auf Aurelia

AUR08 mit 5.436 Objekten aus Nemisis 6fed460, NovaCore 0f672bf, RTX 3070 Ti,
Treiber 621.47. Private Vulkan-Fahrt bei nativem 1920 × 1080, Mailbox, HDR,
TAA, GI, GTAO, SSR, 2048er Sonnenkarte, 16× anisotroper Filter und 1536 MiB
Texturbudget. Die beiden Fassungen unterscheiden sich nur in der
WorldHistory-SPIR-V und den Pfaden der privaten Shader-Kopien.
720 Aufwärmbilder, 11.009 Intervalle und vier Bilder zum Auslesen der
GPU-Zeiten pro Durchlauf. GPU-Abfragen über die Submission-ID zugeordnet.
Keine abgelehnten Texturen oder Bilder mit Ersatzmaterial.

Nordzufahrt von Index 1594 bis einschließlich 4817. Gemessen wurde die Zeit
zwischen Anwendungsframes. Die Zeit bis zur tatsächlichen Monitorausgabe
ist darin nicht bestimmt. Prozentwerte nutzen das exakte Budget von 1000/165 ms.

| Fassung in Messreihenfolge | FPS im Mittel | p95 ms | p99 ms | Maximum ms | über Budget | GPU Post Median ms |
| --- | ---: | ---: | ---: | ---: | ---: | ---: |
| Basis 1 | 220,02 | 6,00 | 6,48 | 9,69 | 3,97 % | 0,163 |
| SSR 1 | 204,35 | 6,52 | 7,10 | 36,56 | 12,03 % | 0,164 |
| SSR 2 | 198,75 | 6,60 | 7,07 | 395,01 | 13,59 % | 0,163 |
| Basis 2 | 206,63 | 6,41 | 7,12 | 12,92 | 9,74 % | 0,164 |

Der Post-Wert umfasst mehrere Effekte. Die Streuung der Weltpasszeit
und parallele Datenträgerlast erlauben keine Aussage über einen
FPS-Gewinn. In SSR 2 verbrachte Bild 1819 auf der Zufahrt 391,47 ms
im CPU-Present, Bild 9199 außerhalb dieses Abschnitts 450,10 ms.
Das 165-FPS-Ziel ist nicht erreicht. Wiederholungen mit isolierter
Present-Messung und weniger Hintergrundlast bleiben erforderlich.

Zwei zusätzliche Bildläufe mit neun gleichen Kamerapositionen. Im
Parkpavillon änderten sich 1.321 Pixel um mehr als zwei Kanalstufen,
im Arkadengang 1.363 von je 2.073.600. Am Glasdach konzentrieren
sich Änderungen auf einzelne Kanten. Im gesamten Sichtfeld ist
der Unterschied dezent. Diese Stichproben belegen keine allgemeine
Flimmerfreiheit und schließen Verluste an steilen Konturen nicht aus.

## Nächste Pakete

1. **Nach A/B-Messung** CPU-Aufzeichnungs- und Present-Spitzen isolieren.
   Für Sichtbarkeit auf RND19 aufbauen. Erst Instancing und Indirect nach
   tatsächlich kompatiblen Batches ausweiten, dann konservatives GPU-Hi-Z
   und fehlerbasierte LODs mit Hysterese. Sichtbarkeit und LOD-Übergänge
   gegen Referenzbilder absichern. Meshlets erst mit stabiler Render Scene,
   Culling und nachgewiesenem Geometrieengpass evaluieren.
2. **Licht und Reflexions-Fallback** Lineare HDR-Materialverträge mit
   GGX und vorgefiltertem Sky-IBL an Roughness-Kugeln prüfen. Danach
   gebackene diffuse GI und SH-Probes für statische Flächen und bewegliche
   Objekte. Lokale Cubemaps mit Parallaxenkorrektur und verifizierten
   Übergängen ergänzen. SSR mischt seine Trefferkonfidenz gegen diese
   Reflexionsbasis. Probe-Bakes brauchen räumliche Zuständigkeit und
   Streaming, bevor sie außerhalb der Testszene skaliert werden.
3. **Temporal und Bandbreite** Kamera- und Objektvektoren, tiefegeprüfte
   Disocclusion und Resize-/Cut-Verhalten absichern. Erst dann halbe
   Auflösung für GTAO oder SSR mit kantenbewusster Rekonstruktion testen.
   Optionale dynamische Auflösung folgt nach stabilem Pacing und messbarer
   GPU-Limitierung, mit Hysterese und nativem HUD. Feste Qualitätsprofile
   dienen weiter als reproduzierbare Referenz.
4. **Licht- und Materialdetails** Volumetrik mit begrenzten Samples erst
   nach gesichertem Licht- und Schattenbudget. Einen VSM-Piloten separat
   gegen den aktuellen Kontaktfilter an Leaks, Kanten und GPU-Kosten messen.
   Detail Mapping und Decals zuerst an wenigen freigegebenen Materialien
   budgetieren. POM und SSS danach selektiv mit definiertem
   LOD- und Materialverhalten. Shader-Varianten zählen und gemeinsam
   genutzte Materialpfade bevorzugen.
5. **Optionale Hardwarepfade** Bindless nach Device-Negotiation und
   verifiziertem Descriptor-Retirement mit bestehendem Fallback pilotieren.
   VT erst mit gemessenen Residency-Engpässen und getesteter
   Streaming-Budgetierung. VRS an den Silhouetten und Schichten des
   Zielprofils bewerten. Async Compute nur bei messbarer Überlappung
   nach Übergangs- und Queue-Prüfung. Jeden Pfad in der Zielhardware-Matrix
   mit Bildvergleich und Renderzeiten prüfen.
