# FRANKFURT LIFE – Zielplattform: eigenständiges Windows-PC-Spiel

## Verbindliches Ziel

Das gewünschte Endprodukt ist eine herunterladbare Windows-Anwendung (später z. B. ein signiertes Setup oder ein ZIP mit EXE), die per Doppelklick startet. Der Spieler soll weder einen Browser öffnen noch Unreal Editor, Godot Editor oder eine Entwicklungsumgebung installieren müssen.

**Wichtig:** Ein modernes fotorealistisches 3D-Spiel benötigt intern eine Grafik-Engine bzw. Laufzeit. Diese wird beim Packen in die Spieldateien integriert. „Ohne Engine installieren“ ist realistisch; „ohne irgendeine Engine-/Grafik-Laufzeit“ ist für dieses Projekt kein realistisches Ziel.

## Technische Entscheidung

Für das angestrebte Frankfurt-Life-Spiel ist ein gepackter Windows-Build auf Basis des bestehenden Unreal-5.8-Projekts der realistischste Weg zu:
- großem 3D-Stadtgebiet mit Streaming;
- Lumen-/Nanite-gestützter Beleuchtung und Geometrie, soweit Hardware und Szene es erlauben;
- Fahrzeug-, Figuren- und Animationssystemen;
- Regen, Wasser, Reflexionen, Audio und umfangreichen Umgebungen.

Die Unreal-Editor-Installation wird nur zum Entwickeln und Erzeugen des Builds benötigt. Auf dem Ziel-PC wird später nur das gepackte Spiel ausgeführt; der Spieler braucht den Editor nicht. Ein reines C++-/Vulkan-Eigenbau-Rendering wäre zwar prinzipiell möglich, würde aber die Entwicklung einer kompletten Engine zusätzlich zum Spiel erfordern und ist für diesen Umfang keine sinnvolle Abkürzung.

## Builds sauber trennen

- `FRANKFURT_LIFE_PC/FrankfurtLife.html` ist nur ein kleiner Browser-Prototyp/Gameplay-Mockup. Er ist **nicht** das gewünschte Endprodukt.
- `FrankfurtLife.uproject` ist das Entwicklungsprojekt, aus dem später ein eigenständiger Windows-Build erzeugt werden soll.
- Es gibt derzeit noch keine fertige Windows-EXE, keinen Installer und keinen getesteten Windows-Build. Keine Download-Seite darf etwas anderes behaupten.

## Anforderungen an den späteren Windows-Build

1. Zielplattform Windows 10/11 x64.
2. Eigenständiger Start über `FrankfurtLife.exe`, ohne Unreal Editor.
3. Alle benötigten Laufzeitdateien und Inhalte im Paket; keine zur Laufzeit nachgeladenen unbekannten EXE/DLL-Dateien.
4. Offline-Spielbarkeit, soweit keine ausdrücklich optionale Online-Funktion eingebaut wird.
5. Einstellbare Grafikprofile, Auflösung, Vollbild/Fenster, Audio und Untertitel.
6. Erstes lieferbares Spielziel: ein optimierter, zusammenhängender Vertical Slice mit Hauptbahnhof-Umgebung, einem Teil der Innenstadt, Mainufer/Hafen, einer Mission, einem spielbaren Charakter und begrenztem Verkehr/NPC-System.
7. Erst nach stabilen Tests die Stadt und Systeme erweitern.

## Grafik- und Performance-Ziel

Die vorhandene RTX-3060-Ti-Klasse ist eine brauchbare Ausgangsbasis für einen sorgfältig optimierten PC-Build, aber keine Garantie für maximale Einstellungen bei einer riesigen fotorealistischen Stadt. Für den ersten Build sind skalierbare Qualitätseinstellungen, begrenzte Sichtweite, LODs, World Partition/Streaming und Profiling Pflicht. Zielauflösung und Bildrate müssen im echten Build gemessen werden.

## Modell- und Asset-Sicherheit

- Bevorzugt selbst erstellte Modelle oder Assets aus offiziellen, nachvollziehbaren Quellen.
- Lizenz, erlaubte Nutzung, Engine-Version und Herkunft jedes Assets dokumentieren.
- Keine fremden Installer, EXE-/DLL-Dateien oder „Model Viewer“-Programme aus unbekannten Quellen übernehmen.
- Asset-Dateien vor Import mit Windows-Sicherheit bzw. einem aktuellen Virenscanner prüfen. Quelltext und Dateiformat prüfen, wo möglich.
- Keine absolute Virenfreiheit versprechen; nur konkrete Prüfungen und deren Ergebnis dokumentieren.
- Heruntergeladene Marketplace-Assets nicht in ein öffentliches Git-Repository hochladen, wenn Lizenz/Weitergabe das nicht ausdrücklich erlaubt.

## Freigabecheckliste vor Veröffentlichung

- Clean Windows-Test auf einem zweiten PC oder einer frischen VM.
- Start, Beenden, Speichern/Laden, Grafikoptionen und Audio testen.
- Offline-Start und Verhalten ohne Netzwerk testen.
- Defender-/Antivirus-Scan der finalen Paketdateien und SHA-256-Prüfsummen veröffentlichen.
- Keine Debug-Symbole, Editor-Dateien oder unnötigen Entwicklungswerkzeuge im Release-Paket.
- Release-Archiv und Installationsanleitung bereitstellen.
- Erst nach diesen Tests als „spielbarer Download“ bezeichnen.

## Aktueller Status

Dieses Dokument legt das Ziel und die Build-Anforderungen fest. Es erzeugt noch keine EXE. Der aktuelle Stand enthält keinen fertig gebauten oder auf Windows getesteten nativen PC-Release.