# FRANKFURT LIFE — Unreal Engine 5.8.4 prototype

**Status: early prototype. This is not a finished game or a finished realistic city.**

The project descriptor is content-only (no C++ module is required). It has not been opened, compiled, profiled, or tested in an Unreal Editor session by the assistant. Always keep a backup before running editor scripts.

## Current repository contents

- `FrankfurtLife.uproject`: Unreal Engine 5.8 project descriptor.
- `Content/Python/BuildFrankfurtLifeBlockout.py`: creates a rough, editable layout from Unreal's built-in cube mesh. This is only a greybox and is not realistic art.
- `Content/Python/BuildFrankfurtLifeSunset.py`: experimental visual script. **Do not run it for now**; it may remove generated map actors before material creation succeeds.
- `Content/Python/InspectFrankfurtLife.py`: read-only project/level diagnostic. It does not delete or change actors.

## Recommended realistic-world foundation

Use Epic's official **City Sample** as a separate source project, then migrate only the compatible assets and example systems that the project actually needs.

1. In Epic Games Launcher or Fab, find the official **City Sample** by Epic Games.
2. Check that the listing offers an Unreal Engine 5.8-compatible version, then add/download it to your library.
3. Open City Sample separately first. Do not overwrite this project or copy the whole sample over it.
4. Explore its city/PCG examples and test performance on your PC.
5. Migrate selected assets into this project using Unreal's Content Browser **Asset Actions → Migrate**. Keep the original folder structure and required dependencies.
6. Build an original Frankfurt-inspired layout: Main river, skyline, old town, port, rail corridor, stations, residential and industrial districts.

Official references:
- City Sample on Fab: https://www.fab.com/listings/4898e707-7855-404b-af0e-a505ee690e68
- Epic's UE5.8 City Sample update: https://www.unrealengine.com/learning/city-sample-gets-a-major-update-with-pcg-and-unreal-mcp-workflows
- Epic free content guide: https://dev.epicgames.com/documentation/en-us/unreal-engine/free-epic-games-content-for-unreal-engine

**Important:** City Sample is a technical sample, not a ready-made Frankfurt map. Some systems and examples may be experimental or require extra setup. Verify the license and engine compatibility on each Fab listing. Do not redistribute purchased/downloaded asset files in this public repository.

## Intended development order

1. Stabilize the project and create a saved startup map.
2. Import and test a small set of licensed city/environment assets.
3. Create one polished vertical slice: a few city blocks, a waterfront/harbor, one station, one enterable shop, a controllable character and a vehicle.
4. Add traffic signals and pedestrian crossings with tested state logic.
5. Add a rail route and a controllable train in a contained test section.
6. Add weather, wet-road materials and reflections; profile quality settings.
7. Expand the city with World Partition/streaming and HLODs where appropriate.
8. Add NPC routines, jobs, story missions, interiors and cutscenes.

## Realism and feature status

Not implemented just by having this repository:
- photorealistic scanned buildings/roads/foliage;
- enterable, furnished shops and interiors;
- working traffic lights, stop-sign rules or traffic simulation;
- passenger trains, stations or train gameplay;
- rain accumulation, puddles or wet-road reflections;
- vehicle deformation, NPC schedules, jobs, story or cutscenes;
- a finished start menu or three-camera gameplay switching.

Those features need real Unreal assets, Blueprints/C++ gameplay systems, level design, animation, sound and in-editor testing. The goal is to build them incrementally rather than claim they already work.

## Generate the old greybox (optional)

Only if you want to inspect the rough layout:
1. Open `FrankfurtLife.uproject` in Unreal Engine 5.8.4.
2. The enabled Python Editor Script Plugin detects `Content/Python/init_unreal.py` and runs the bootstrap when the editor starts.
3. On the first run, it creates `/Game/Maps/FL_Main` and generates the editable greybox. On later runs, it loads the saved map instead of rebuilding it.
4. Check the Output Log for `FRANKFURT LIFE bootstrap` messages. Keep a backup before first run.

The greybox generator replaces actors with labels beginning `FL_Map_` and `FL_Blockout_` in the currently open level. The bootstrap creates a dedicated new map before running it. Do not manually rerun the generator in a level containing work you want to preserve.

## Project safety

- Keep the `main` branch untouched; development is on `frankfurt-life-dev`.
- Back up the project before running editor scripts.
- Do not commit large marketplace asset packs or licensed source assets to this repository.
- This is an original game concept; do not copy proprietary GTA assets, characters, maps, music or branding.

## Wichtige technische Grenze der Python-Skripte

Die Dateien unter `Content/Python` sind Editor-Werkzeuge für den Aufbau und Import von Inhalten. Sie sind keine Laufzeit-Gameplay-Systeme und laufen nicht als Python-Code im fertigen Spiel. Für spielbare Funktionen wie Fahrzeugsteuerung, Schadensmodell, Smartphone-Apps, Inventar, Musikplayer, NPC-Verhalten und Missionen müssen entsprechende Unreal-Blueprints und/oder C++-Klassen erstellt und im Editor getestet werden. Epic dokumentiert ausdrücklich, dass das Python-Plugin für Editor-Automatisierung gedacht ist und nicht während PIE, Standalone oder in einem gepackten Spiel ausgeführt wird: https://dev.epicgames.com/documentation/en-us/unreal-engine/scripting-the-unreal-editor-using-python

## Aktueller visueller Stand der Map

Der Map-Generator baut eine große, grobe Frankfurt-inspirierte Greybox aus Standardwürfeln. Straßen, Gebäude, Bahnhof, Busbahnhof, Hafen, Grünflächen, Beleuchtung und geparkte Fahrzeuge sind derzeit überwiegend Platzhalter-Geometrie. Es gibt noch keine fertigen fotorealistischen Gebäude- oder Fahrzeugmodelle, keine echten begehbaren Innenräume und keine funktionsfähige Verkehrssimulation. Die Map wurde nicht in einer lokalen UE-5.8.4-Installation ausgeführt oder visuell abgenommen. Bitte vor weiterem Ausbau in einer Kopie des Projekts testen.


## Technische Optimierung – Map-Generator

Der Greybox-Generator wurde zusätzlich abgesichert:
- Die Engine-Cube-Ressource wird geprüft, bevor vorhandene generierte Map-Objekte gelöscht werden.
- Ein fehlgeschlagener Actor-Spawn wird gezählt und im Output Log gemeldet.
- Die Anzahl der erzeugten Objekte und Spawn-Fehler wird am Ende ausgegeben.
- Ein fehlerhaftes Zeilenumbruch-Escaping im Generator wurde korrigiert.

Das ist eine Stabilitätsverbesserung für das Editor-Werkzeug, keine Garantie für eine bestimmte Bildrate. Der Generator erstellt weiterhin viele einzelne Editor-Actors. Für die spätere große Stadt sollten wiederholte Objekte (z. B. Bäume, Laternen, Straßendetails) auf Instanced Static Meshes/HISM oder PCG umgestellt werden. Gebäude und Stadtteile sollten mit World Partition, HLODs und sinnvollen Streaming-Zellen aufgebaut werden. Erst nach einem UE-Test mit Unreal Insights und Stat-Befehlen lassen sich echte Performance-Engpässe sicher priorisieren.


## Neue Design-Spezifikation: Tutorial, Missionen, Wasser und NPCs

Die detaillierte Planung liegt in [FRANKFURT_LIFE_TUTORIAL_MISSIONS_WATER_NPCS_DE.md](FRANKFURT_LIFE_TUTORIAL_MISSIONS_WATER_NPCS_DE.md). Sie enthält ein sechsteiliges Tutorial, 15 Missionen, eine Wasser-/Wetterdarstellung für Main und Hafen, NPC-Tagesabläufe und Reaktionszustände sowie Abnahmekriterien für einen spielbaren Vertical Slice. Diese Inhalte sind Planung und noch keine implementierten Spielfunktionen.
