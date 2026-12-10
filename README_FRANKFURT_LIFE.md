# FRANKFURT LIFE — Entwicklungsprojekt

**Ziel: eigenständiges Windows-PC-Spiel.** Die verbindlichen Anforderungen für einen späteren EXE-/Installer-Build stehen in [FRANKFURT_LIFE_WINDOWS_BUILD_ZIEL_DE.md](FRANKFURT_LIFE_WINDOWS_BUILD_ZIEL_DE.md). Es gibt aktuell noch keine fertige Windows-EXE.

**Vorhandene Prototypen:**

- **[Standalone-PC-Prototyp ohne Game-Engine](FRANKFURT_LIFE_PC/FrankfurtLife.html)** – eine einzelne Offline-HTML-Datei zum lokalen Spielen. [Startanleitung und Sicherheitsinfos](FRANKFURT_LIFE_PC/START_HIER_DE.md).
- **[Unreal-Engine-5.8.4-Projekt](FrankfurtLife.uproject)** – separater technischer Greybox-Prototyp; benötigt Unreal Engine.

Der Standalone-Prototyp ist ein früher 2D-Aufbau und kein fertiges fotorealistisches 3D-Open-World-Spiel. Die Unreal-Projektdateien und die HTML-Spielversion sind getrennte Builds.

---

# Unreal Engine 5.8.4 – technischer Prototyp

**Status: frühes Prototyp-Projekt. Nicht als fertiges Spiel ausgeben.**

Das Projekt wurde vom Assistenten nicht in einer lokalen Unreal-Editor-Sitzung geöffnet, kompiliert, profiliert oder getestet. Vor Editor-Skripten immer eine Sicherung anlegen.

## Aktuelle Repository-Inhalte

- `FrankfurtLife.uproject`: Unreal Engine 5.8-Projektbeschreibung.
- `Content/Python/BuildFrankfurtLifeBlockout.py`: erstellt ein grobes, editierbares Layout aus Unreal-Standardwürfeln (Greybox, keine realistische Grafik).
- `Content/Python/BuildFrankfurtLifeSunset.py`: experimentelles Visual-Skript. **Derzeit nicht ausführen**; es kann generierte Map-Objekte entfernen, bevor die Materialerstellung erfolgreich ist.
- `Content/Python/InspectFrankfurtLife.py`: rein lesende Projekt-/Leveldiagnose.

## Realistische Welt als spätere Grundlage

Epic City Sample kann als separates Quellprojekt untersucht werden. Nur kompatible, lizenzierte Assets und benötigte Beispielsysteme sollten gezielt migriert werden. City Sample ist keine fertige Frankfurt-Karte; Lizenz und Engine-Kompatibilität jeder Ressource müssen geprüft werden. Keine gekauften oder heruntergeladenen Asset-Dateien in dieses öffentliche Repository hochladen.

Offizielle Referenzen:
- City Sample auf Fab: https://www.fab.com/listings/4898e707-7855-404b-af0e-a505ee690e68
- Epic UE5.8 City Sample Update: https://www.unrealengine.com/learning/city-sample-gets-a-major-update-with-pcg-and-unreal-mcp-workflows
- Epic Free Content Guide: https://dev.epicgames.com/documentation/en-us/unreal-engine/free-epic-games-content-for-unreal-engine

## Geplante Reihenfolge

1. Projekt stabilisieren und Startkarte speichern.
2. Kleine Auswahl lizenzierter Stadt-/Umgebungs-Assets importieren und testen.
3. Einen polierten Vertical Slice erstellen: wenige Stadtblöcke, Mainufer/Hafen, Bahnhof, ein begehbarer Laden, Spielfigur und Fahrzeug.
4. Ampeln und Fußgängerüberwege mit geprüfter Zustandslogik ergänzen.
5. Eine Bahnstrecke und einen Zug in einem begrenzten Testabschnitt ergänzen.
6. Wetter, nasse Straßen und Reflexionen ergänzen und Qualitätseinstellungen profilieren.
7. Stadt mit World Partition/Streaming und HLODs erweitern.
8. NPC-Routinen, Jobs, Story-Missionen, Innenräume und Zwischensequenzen ergänzen.

## Unreal-Funktionsstatus

Noch nicht durch dieses Repository implementiert: fotorealistische Gebäude, begehbare Innenräume, Verkehrssimulation, Züge, dynamische Regenpfützen, Fahrzeugdeformation, NPC-Tagesabläufe, Jobs, Story, Cutscenes oder fertiges Startmenü. Dafür braucht es Assets, Blueprints/C++, Leveldesign, Animation, Sound und Tests im Editor.

## Alte Greybox optional erzeugen

1. `FrankfurtLife.uproject` in Unreal Engine 5.8.4 öffnen.
2. Das aktivierte Python Editor Script Plugin führt `Content/Python/init_unreal.py` beim Editorstart aus, sofern der Python-Startup-Ordner korrekt eingerichtet ist.
3. Beim ersten Lauf wird `/Game/Maps/FL_Main` erstellt und die Greybox generiert.
4. Output Log prüfen und vor dem ersten Lauf sichern.

Der Generator ersetzt Actors mit Labels `FL_Map_` und `FL_Blockout_` im aktuell offenen Level. Nicht manuell in einem Level mit eigenen Arbeiten ausführen.

## Technische Grenze der Python-Skripte

Dateien unter `Content/Python` sind Editor-Werkzeuge, keine Laufzeit-Gameplay-Systeme. Fahrzeugsteuerung, Schadensmodell, Smartphone-Apps, Inventar, NPC-Verhalten und Missionen müssen als Blueprints/C++ erstellt und im Editor getestet werden. Epic dokumentiert das Python-Plugin als Editor-Automatisierung, nicht als Runtime-Python für ein gepacktes Spiel: https://dev.epicgames.com/documentation/en-us/unreal-engine/scripting-the-unreal-editor-using-python

## Visueller Stand der Unreal-Map

Der Generator baut eine grobe Frankfurt-inspirierte Greybox aus Standardwürfeln. Straßen, Gebäude, Bahnhof, Busbahnhof, Hafen, Grünflächen und Fahrzeuge sind Platzhalter. Keine fertigen fotorealistischen Modelle, keine echten begehbaren Innenräume und keine funktionsfähige Verkehrssimulation. Nicht lokal in UE 5.8.4 visuell abgenommen.

## Generator-Stabilität

- Engine-Cube-Ressource wird geprüft, bevor generierte Objekte gelöscht werden.
- Fehlgeschlagene Actor-Spawns werden gezählt und im Output Log gemeldet.
- Generator meldet Anzahl erzeugter Objekte und Spawn-Fehler.
- Zeilenumbruch-Escaping wurde korrigiert.

Das ist keine FPS-Garantie. Für eine große Stadt sind Instanced Static Meshes/HISM, PCG, World Partition und HLODs vorgesehen. Performance muss mit Unreal Insights und Stat-Befehlen gemessen werden.

## Weitere Design-Spezifikationen

- [Tutorial, Missionen, Wasser und NPC-System](FRANKFURT_LIFE_TUTORIAL_MISSIONS_WATER_NPCS_DE.md) – Planung, noch keine implementierten Spielfunktionen.
- [Story und Smartphone](FRANKFURT_LIFE_STORY_AND_PHONE.md)
- [Roadmap für die realistische Welt](FRANKFURT_LIFE_REALWORLD_ROADMAP_DE.md)


## Neue technische Grundlagen

- [Tastatur-/Gamepad-Belegungen](Config/DefaultInput.ini) – legt Eingabenamen für Bewegung, Interaktion, Karte, Smartphone und Kamera an. Ein spielbarer Pawn/Controller muss diese Eingaben noch binden.
- [Starter-Lichtsystem](Content/Python/BuildFrankfurtLifeLighting.py) – Editor-Skript für Sonne, Sky Light, Sky Atmosphere, Nebel und Post-Process. Nur in einer gesicherten Testkarte ausführen; noch nicht in UE 5.8.4 getestet.
- [3D-Asset-Pipeline und Lizenzcheck](FRANKFURT_LIFE_3D_ASSET_PIPELINE_DE.md).

Diese Grundlagen sind noch keine fertigen Gameplay-Funktionen. Insbesondere gibt es noch keinen getesteten Spieler-Controller, keine fertigen NPC-Blueprints und kein fahrbares Fahrzeug.
