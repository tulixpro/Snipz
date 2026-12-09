# FRANKFURT LIFE — Unreal Engine 5.8 PC Prototype

This is an early playable foundation, not a finished commercial open-world game.

## Does the project file launch Unreal?

Yes. `FrankfurtLife.uproject` is the Unreal project descriptor. On Windows 11, install Unreal Engine 5.8 through Epic Games Launcher, then double-click the file or right-click it and choose **Launch**. If Windows asks which engine version to use, select 5.8. The first launch may ask to build the C++ modules; install Visual Studio 2022 with the **Game development with C++** workload and Windows SDK if needed.

## Included in this branch

- UE 5.8 project descriptor and C++ module.
- Basic first-person player controller: WASD movement, mouse look, E interaction trace.
- Default game mode that spawns the first-person character.
- Editor Python script for an editable greybox city with road grid, block buildings, river, bridges, marina, park and industrial zone.

## Generate the blockout

1. Open the project and allow the C++ build to finish.
2. Enable **Python Editor Script Plugin** under Edit → Plugins and restart Unreal.
3. Create a new empty level.
4. Choose Tools → Execute Python Script and run `Content/Python/BuildFrankfurtLifeBlockout.py`.
5. Save the level as `/Game/Maps/FL_City_Blockout`.
6. Press Play. The basic character uses WASD, mouse and E.

If the generated map is not found at startup, open the saved level manually and set it as the Game Default Map in Project Settings → Maps & Modes.

## Not included yet

No finished art assets, licensed external models, detailed interiors, traffic simulation, vehicle driving, NPC schedules, police AI, missions, economy, smartphone, CITYGRAM or polished UI are implemented yet. The generated city is a blockout built from primitive meshes. The project has not been compiled or tested in an Unreal Editor session here.

Use only original or appropriately licensed assets. Record asset licenses and attribution. This is an original game concept, not a GTA asset or code reproduction.
