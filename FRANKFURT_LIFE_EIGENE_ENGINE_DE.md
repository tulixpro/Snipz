# FRANKFURT LIFE – eigenständige Windows-Engine (Richtungswechsel)

Stand: 10.12.2026  
Branch: frankfurt-life-dev

## Verbindliches Ziel

FRANKFURT LIFE soll als eigenständiges Windows-Spiel ausgeliefert werden:
- Start per Doppelklick auf eine EXE.
- Kein Browser als Laufzeit.
- Der Spieler muss weder Unreal Editor noch eine separate Entwicklungsumgebung installieren.
- Eigene Spielarchitektur mit eigenem Welt-, Missions-, NPC-, Fahrzeug-, UI-, Speicher- und Asset-System.
- Die Grafik-Laufzeit und benötigte Bibliotheken werden mit dem Spiel ausgeliefert.

## Ehrliche technische Einordnung

Eine AAA-Engine mit der visuellen Qualität eines aktuellen Großprodukts von Grund auf neu zu entwickeln, ist ein mehrjähriges Teamprojekt. Ein einzelner Chat kann kein fertiges GTA-6-Niveau-Spiel erzeugen. Das Projekt kann aber eine eigene, modulare Engine-Architektur bekommen und schrittweise zu einem hochwertigen 3D-Spiel wachsen.

„Eigene Engine“ bedeutet hier: eigener Game-Loop, Szenen-/Streaming-System, Asset-Pipeline, Gameplay-Framework, NPC-/Fahrzeuglogik, UI und Werkzeuge. Für Grafik, Fenster, Audio und Physik dürfen etablierte, lizenzkonforme Bibliotheken intern verwendet und mit der Anwendung gebündelt werden. So bleibt das Spiel für den Spieler eigenständig, ohne eine proprietäre Engine-Installation zu verlangen.

## Vorgeschlagener Technologie-Stack

| Bereich | Kandidat | Zweck |
|---|---|---|
| Sprache | C++20 | Kern und Gameplay |
| Fenster/Eingabe | SDL3 | Windows-Fenster, Controller, Eingabe |
| Rendering | bgfx oder direkte D3D12-Abstraktion | DX11/DX12/Vulkan-Backend; Entscheidung nach Prototyp-Benchmark |
| Physik | Jolt Physics | Kollisionen und Fahrzeug-/Objektphysik |
| 3D-Modelle | glTF 2.0 | Meshes, Materialien, Skelette und Animationen |
| Audio | miniaudio oder OpenAL Soft | 3D-Audio und Umgebung |
| UI | Dear ImGui für Entwicklung; eigenes Ingame-UI | Debug-Werkzeuge und Smartphone-Menüs |
| Daten | JSON + Binärpakete | Missionen, Weltkonfiguration und Savegames |
| Build | CMake + MSVC | Windows-Release |

Vor Integration jeder Bibliothek müssen aktuelle Lizenz, Versionskompatibilität und Weitergabepflichten geprüft und in THIRD_PARTY_NOTICES dokumentiert werden. Keine Bibliothek oder Modell-Datei wird ungeprüft übernommen.

## Grafikziel und Hardware

Ziel ist eine glaubwürdige, hochwertige 3D-Stadt mit:
- PBR-Materialien, korrekten Roughness-/Metallic-Werten und Normalmaps.
- HDR-Beleuchtung, Schatten, Ambient Occlusion und Reflexionen.
- Tageszeit- und Wettersystem, Nebel, nasse Oberflächen und Pfützen.
- LODs, Occlusion Culling, Instancing und World Streaming.
- Animierten Charakteren, Skeletten und glaubwürdigen Bewegungsübergängen.

Die Qualitätsstufe muss skalieren. Eine RTX 3060 Ti ist keine Garantie für maximale Path-Tracing- oder Ultra-Einstellungen in einer großen offenen Welt. Ziel ist eine stabile, gut aussehende PC-Version mit einstellbarer Auflösung, Sichtweite, Schatten, Reflexionen und NPC-Dichte. Keine unbelegten FPS-Versprechen.

## 3D-Asset-Quellen und Lizenzregeln

Mögliche Quellen zur Recherche:
- Poly Haven (CC0-Assets): https://polyhaven.com/
- ambientCG (CC0-Materialien/Modelle): https://ambientcg.com/
- Sketchfab: https://sketchfab.com/ – nur Modelle mit ausdrücklich passender Lizenz und geklärten Download-/Weitergaberechten.
- Fab: https://www.fab.com/ – Lizenzbedingungen je Asset prüfen.
- OpenStreetMap: https://www.openstreetmap.org/ – Geodaten unter ODbL; Attribution und Datenbankpflichten beachten. Keine ungeprüfte 1:1-Rekonstruktion geschützter Inhalte.

Für jedes Asset wird ein Manifest geführt: Quelle, Urheber, Lizenz, Download-Datum, erforderliche Attribution, erlaubte kommerzielle Nutzung, Bearbeitungsrechte und lokale Dateiprüfsumme. Keine Asset-Datei in öffentliche Repositories laden, wenn die Lizenz das nicht erlaubt. Keine fremden Spiele extrahieren, keine urheberrechtlich geschützten Marken/Modelle kopieren.

## Produktionsplan (vertikale Scheibe zuerst)

### Phase 1 – Engine-Shell
- CMake-Projekt, SDL-Fenster, Input, Game Loop, Logging und sauberes Beenden.
- Renderer-Backend-Prototyp mit PBR-Testszene.
- glTF-Lader und Asset-Manifest.
- Debug-Overlay und grundlegende Performance-Messung.

### Phase 2 – begehbarer Frankfurt-Ausschnitt
- Ein begrenzter, sorgfältig gestalteter Bereich: Hauptbahnhof-Umgebung, ein Innenstadtblock und ein Abschnitt am Main.
- Terrain, Straßen, Gehwege, Fassaden, Straßenmöbel und Beleuchtung.
- Third-Person-Figur, Kamera, Kollision und Interaktion.
- Speichern/Laden und Grafikoptionen.

### Phase 3 – lebendige Welt
- NPC-Skelett, Animation-Controller, Navigation und Tagesabläufe.
- Begrenzter, glaubwürdiger Verkehr und ein fahrbares Fahrzeug.
- Innenraum einer kleinen Auswahl an Gebäuden.
- Wetter, Tageszeit und 3D-Audio.

### Phase 4 – Gameplay
- Smartphone, Karte, Dialoge, Jobs, Wirtschaft und ÖPNV.
- Erste vollständige Story-Mission samt Zwischensequenz.
- Missionen, Fortschritt, Speichern und QA.

### Phase 5 – Ausbau und Release
- Weltbereiche streamen, weitere Stadtteile und lizenzierte Assets.
- Performance- und Stabilitätstests auf repräsentativer Hardware.
- Windows-Paket mit allen Runtime-Abhängigkeiten, Installer/ZIP, Prüfsummen und Virenscan.
- Test auf sauberer Windows-Installation ohne Entwicklerwerkzeuge.

## Status – noch nicht umgesetzt

Dieser Richtungswechsel ist eine technische Spezifikation, kein fertiger Engine-Code. Es existiert derzeit:
- kein eigener C++-Renderer,
- kein lauffähiger nativer Build,
- keine integrierte 3D-Modellbibliothek,
- keine fertige Spielwelt oder vollständige Mission,
- keine Windows-EXE.

Das bestehende Unreal-Projekt bleibt vorerst als ältere Referenz/Blockout-Quelle im Repository, ist aber nicht mehr die Ziel-Laufzeit. Die HTML-Datei bleibt eine separate 2D-Mockup-Demo und ist nicht das Spiel.

## Abnahmekriterien für den ersten echten Build

1. Windows-EXE startet per Doppelklick auf einem sauberen Windows-11-PC.
2. Keine Browser- oder Unreal-Installation erforderlich.
3. 3D-Szene mit PBR-Materialien und beweglicher Third-Person-Kamera.
4. Figur kann laufen, springen und mit mindestens einem Objekt interagieren.
5. Grafikoptionen und Speichern/Laden funktionieren.
6. Build- und Laufzeittests sind dokumentiert; keine Behauptung „fertig“, bevor sie bestanden sind.
