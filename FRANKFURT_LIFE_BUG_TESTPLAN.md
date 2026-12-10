# FRANKFURT LIFE — Bug- und Testprotokoll

## Bei der Dateiprüfung gefundener Fehler

### Straßenplatten-Geometrie korrigiert
In der bisherigen Blockout-Datei wurde der letzte Parameter der Road-Funktion als Z-Skalierung des Würfels verwendet. Dadurch wurden Straßenplatten abhängig von der Straßenbreite mehrere Meter dick. Die Funktion ist nun so geändert, dass Länge und Breite horizontal skaliert werden und die Platte eine feste Dicke von 16 cm erhält.

Zusätzlich wurden die Hauptstraßenbreiten und -längen korrigiert, der Bodenkörper angepasst und ein PlayerStart ergänzt.

## Automatischer Starter
- Startkarte: `/Game/Maps/FL_Main`
- Bootstrap: `Content/Python/init_unreal.py`
- Generator: `Content/Python/BuildFrankfurtLifeBlockout.py`
- Das Bootstrap-Skript prüft, ob die Map existiert. Wenn ja, lädt es die Map. Wenn nein, erstellt es eine neue Map und startet den Generator.
- Die automatische Ausführung setzt voraus, dass das Python Editor Script Plugin geladen wird und `Content/Python` als Python-Skriptpfad erkannt wird.

## Noch nicht verifiziert
Ich kann Unreal Editor nicht auf dem Entwicklungs-PC starten. Daher sind folgende Punkte nicht bestätigt:
- Projekt öffnet sich ohne Warnung in UE 5.8.4;
- Startup-Skript läuft in der installierten Editor-Version;
- Map wird erfolgreich erzeugt, gespeichert und beim nächsten Start geladen;
- alle Actors sind sichtbar und korrekt platziert;
- Play-in-Editor startet;
- Kollisionen, Speicherstände und Performance sind fehlerfrei.

## Testablauf auf dem PC
1. Branch/ZIP in einen neuen Ordner entpacken und Sicherung behalten.
2. `FrankfurtLife.uproject` mit Unreal Engine 5.8.4 öffnen.
3. Falls Unreal einen Neustart wegen Plugins verlangt, Editor neu starten.
4. Output Log öffnen und nach `FRANKFURT LIFE bootstrap` suchen.
5. Prüfen, ob `/Game/Maps/FL_Main` erstellt und geladen wurde.
6. Im World Outliner nach `FL_Map_` suchen; PlayerStart muss vorhanden sein.
7. Level speichern, Editor schließen und erneut öffnen. Die Map darf nicht neu gebaut oder gelöscht werden.
8. Play-in-Editor starten. Eine fertige Spielfigur-Steuerung ist noch nicht vorhanden; ein leeres oder nicht steuerbares PIE-Erlebnis ist daher noch kein bestandener Gameplay-Test.
9. Output Log auf Python-Exceptions und fehlende Assets prüfen.
10. Screenshots und Logauszug sichern, bevor weitere Systeme ergänzt werden.

## Abnahmekriterien für spätere Builds
- keine Python-Exceptions beim Start;
- keine automatische Zerstörung von Actors außerhalb des Generator-Levels;
- Map wird wiederholt geladen, ohne Duplikate zu erzeugen;
- Straßen liegen flach und sind nicht mehrere Meter dick;
- PlayerStart befindet sich über dem Boden;
- alle benötigten Assets werden gefunden;
- jede Mission kann gestartet, abgeschlossen und nach erneutem Laden wiederhergestellt werden;
- Smartphone-Apps zeigen konsistente Spielgeld- und Fahrplandaten;
- Performance wird auf der Zielhardware gemessen.

Ein Testprotokoll beweist keine Fehlerfreiheit. Bugs können erst nach tatsächlichem Ausführen und Spielen ausgeschlossen oder eingegrenzt werden.