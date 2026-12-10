# Externe 3D-Modelle in FRANKFURT LIFE importieren

Dieser Ablauf importiert Modelldateien, die du rechtmäßig verwenden darfst, automatisiert in Unreal Engine 5.8.

## Ablage

Lege die Dateien in diesen Projektordner:

`Saved/IncomingModels/`

Unterordner sind erlaubt. Unterstützte Endungen im Script: `.fbx`, `.obj`, `.glb`, `.gltf`.

Das Script sortiert anhand des Dateinamens grob in Autos, Nutzfahrzeuge, Motorräder, Fahrräder und E-Scooter. Die Sortierung ist nur eine erste Ablagehilfe.

## Ausführen

1. Öffne `FrankfurtLife.uproject` in Unreal Engine 5.8.
2. Prüfe unter **Edit → Plugins**, dass **Python Editor Script Plugin** und **Editor Scripting Utilities** aktiviert sind. Starte den Editor bei Bedarf neu.
3. Lege deine lizenzierten Modelldateien in `Saved/IncomingModels`.
4. Öffne **Tools → Execute Python Script** (oder den entsprechenden Python-Script-Befehl in deiner UE-5.8-Installation).
5. Wähle `Content/Python/ImportFrankfurtLifeModels.py`.
6. Prüfe die Ausgabe im Output Log und kontrolliere die importierten Meshes im Content Browser.

Epic dokumentiert den Python-Import über Interchange in UE 5.8: https://dev.epicgames.com/documentation/de-de/unreal-engine/importing-assets-using-interchange-in-unreal-engine

## Wichtig

- Das Script lädt keine Dateien aus dem Internet herunter und umgeht keine Asset-Lizenzen.
- Es löscht keine vorhandenen Assets.
- Ein importiertes Mesh ist noch kein fahrbares Fahrzeug: Physik, Räder, Animation, Kollision, Sounds und Eingaben müssen separat eingerichtet werden.
- Ein realistisches Schadensmodell benötigt je Fahrzeug passende Geometrie, Materialzustände und/oder ein geeignetes Rig.
- Prüfe bei jedem Asset Lizenz, Weitergabe- und kommerzielle Nutzungsrechte, bevor es in ein öffentliches oder verteiltes Spiel kommt.
- Teste jeden Import in UE 5.8. Python ist hier ein Editor-Werkzeug und kein Gameplay-System.

Die Quelldateien bleiben lokal in `Saved/IncomingModels`; sie werden durch dieses Repository nicht mitveröffentlicht.
