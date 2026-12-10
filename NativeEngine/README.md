# FRANKFURT LIFE - native Windows prototype

This folder is the beginning of a native Windows 3D prototype. It uses C++20 and raylib as a bundled build dependency (fetched by CMake); players do not need to install raylib separately. It does not use a browser and does not require Unreal Engine.

## Build on Windows 11

1. Install Visual Studio 2022 Build Tools or Visual Studio with **Desktop development with C++** and CMake.
2. Install CMake 3.24 or newer and Git.
3. Double-click `BUILD_WINDOWS.bat`.
4. The first build needs internet access so CMake can fetch raylib.
5. The executable is produced at `build\Release\FrankfurtLife.exe`.

## Current prototype features

- Native resizable Windows application and a startup/loading screen.
- First-person 3D camera controls.
- Procedurally placed blockout buildings, road grid, river and a simplified skyline.
- In-game clock and approximate Frankfurt sun cycle.
- Weather keys: 1 clear, 2 rain, 3 snow, 4 fog.
- Basic visible rain/snow particles.
- Wind simulation module available to connect to vegetation and effects.

## Controls

- WASD + mouse: move/look
- 1: clear weather
- 2: rain
- 3: snow
- 4: fog
- Right mouse button: capture mouse
- Escape: release mouse / normal window exit via title bar

## Honest status

This is a playable 3D blockout prototype, not a finished photorealistic open-world game. The 24 x 24 km region remains a world-design target; this prototype currently renders a small procedural central slice. Buildings are simple blockout geometry, not surveyed Frankfurt buildings. The shadow and hair HLSL files are not wired into this raylib prototype. The world environment and wind modules are partially connected; there is no live weather API, detailed character system, traffic simulation, missions, enterable interiors or final asset set yet.

For real photorealism, the next engineering work is a production renderer with cascaded shadow maps, PBR materials, HDR, temporal anti-aliasing, high-quality licensed assets, character rigs/grooms, animation, world streaming and profiling. Do not treat the current prototype as those systems already being implemented.
