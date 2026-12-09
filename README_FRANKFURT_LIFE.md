# FRANKFURT LIFE — Unreal Engine 5.8 PC Prototype

This branch starts the conversion of this repository into an original Unreal Engine project. The existing Snipz application remains unchanged on `main`.

## Current deliverable

- Unreal Engine 5.8 C++ project skeleton.
- Editor Python script that generates an editable city greybox: road grid, downtown massing, residential blocks, industrial yards, river channel, bridges, marina piers, park and basic lighting.
- PC-first project configuration.

## Create the first map

1. Install Unreal Engine 5.8 through Epic Games Launcher.
2. Open `FrankfurtLife.uproject` and allow Unreal to compile the C++ module.
3. In Edit → Plugins, enable **Python Editor Script Plugin** and restart the editor.
4. Create/open an empty level.
5. Use Tools → Execute Python Script and select `Content/Python/BuildFrankfurtLifeBlockout.py`.
6. Save the level as `/Game/Maps/FL_City_Blockout`.

The generated level is a blockout made from Unreal's built-in cube mesh. It is not a finished photorealistic map and has not been compiled or run in this repository environment.

## Planned systems

- World Partition streaming and HLOD for the large map.
- Modular building/interior kit and enterable building framework.
- Enhanced Input, first-person character and interaction framework.
- Chaos Vehicles and vehicle data assets.
- NPC schedules, navigation and ambient traffic.
- Fictional emergency dispatch and police-response gameplay.
- Day/night, weather, water, lighting and audio.
- Save game, economy, property, missions, in-game phone and CITYGRAM.

These are planned systems, not yet implemented. Use original assets or assets with licenses that explicitly allow use in a game; record attribution and license details for each imported asset. Do not copy GTA assets, names, logos, characters, maps, music or other protected content.

## Hardware target

Initial target: Windows 11 PC, configurable scalability, with a performance profile intended to be tuned on the target RTX 3060 Ti. Actual frame rate depends on CPU, resolution, scene complexity and asset quality; no FPS target is guaranteed until profiled in Unreal.
