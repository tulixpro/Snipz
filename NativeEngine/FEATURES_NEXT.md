# New gameplay systems and Windows build

## Vehicle damage module

`include/frankfurt_life/VehicleDamage.hpp` tracks deformation by vehicle zone, paint damage, engine/steering/tire condition, dirt and breakable glazing. Collision code can apply abstract impact values; the renderer can use the values for mesh morphs, cracked-glass materials and handling changes. This module is not yet connected to a drivable vehicle in the prototype.

## Police career module

`include/frankfurt_life/PoliceMissions.hpp` adds a police shift, dispatch calls, patrol/responding/pursuit/scene-control states, reputation and safe mission resolution. It supports fictional pursuit and non-graphic resolution branches. It is not yet connected to in-world NPCs or mission UI.

## Build without installing Visual Studio on the player's PC

The workflow `.github/workflows/build-windows.yml` asks GitHub Actions to compile a Windows x64 Release build in the cloud. The user does not need Visual Studio or VS Code installed locally to download and run the resulting EXE. The GitHub repository must have Actions enabled, and the workflow must complete successfully before an artifact exists.

To retrieve the build after a successful run:

1. Open the repository's Actions tab.
2. Open the workflow named `Build FRANKFURT LIFE (Windows)`.
3. Open the latest successful run on branch `frankfurt-life-dev`.
4. Download the `FrankfurtLife-Windows-x64` artifact ZIP and extract it.
5. Run `FrankfurtLife.exe` from the extracted folder.

Current limits: the city remains a procedural blockout, not a finished real-world map. The damage and police modules are source modules awaiting integration. No build artifact is claimed until GitHub Actions reports success.