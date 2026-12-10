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
- Runtime graphics presets: 5 Low, 6 Medium, 7 High, 8 Ultra; presets adjust view distance and facade detail density.
- Expanded settings overlay (F1) for view distance, field of view, cinematic bars, FPS display, camera shake and exposure compensation.
- Scripted 24-second cinematic skyline camera sequence (F2) with eased multi-point camera movement, letterboxing and title overlays.
- Distance culling for buildings and facade details to reduce unnecessary draw work.
- Release build compiler optimization enabled for MSVC and GCC/Clang.
- First-person 3D camera controls.
- Procedurally placed blockout buildings with repeated facade windows and varied window lighting.
- Street surface, lane markings, street lights, simple trees and distant skyline silhouettes.
- Lightweight animated pedestrian silhouettes and looping ambient traffic proxies.
- In-game clock and approximate Frankfurt sun cycle.
- Weather keys: 1 clear, 2 rain, 3 snow, 4 fog; visible rain/snow particles.
- Wind-driven tree sway.
- Basic drivable vehicle prototype, camera follow, wheel details and suspension bob.
- Abstract vehicle acquisition interaction (E near the parked car).
- Vehicle damage state with front/rear deformation values, paint wear, glass integrity, engine/tire/steering health, and visible placeholder damage effects (dented panels, scratches, cracked windshield lines, smoke).

## Controls

- On foot: WASD + mouse to move/look.
- F: enter/leave the current vehicle.
- Near the parked vehicle: E to take over the vehicle (fictional game interaction).
- While driving: W/S accelerate/brake, A/D steer.
- 1: clear weather; 2: rain; 3: snow; 4: fog.
- F1: open settings; arrow keys adjust view distance and field of view; - / + adjust exposure; C/V/B toggle cinematic bars, FPS and camera shake.
- F2: play/skip the scripted cinematic intro; P: open/close the animated phone.
- Right mouse button: capture mouse while on foot; Escape releases the cursor.
- Close the window using its title-bar close button.

## Honest status

This is an early playable 3D blockout prototype, not a finished photorealistic open-world game. The 24 x 24 km region remains a world-design target; this prototype currently renders a small procedural central slice. Buildings are generated blockout geometry, not surveyed Frankfurt buildings. Pedestrians and traffic are lightweight visual proxies, not full AI or rigged character systems. Vehicle damage is a gameplay/visual approximation, not soft-body deformation; glass breakage is represented by simple visual effects. The shadow and hair HLSL files are not wired into this raylib prototype. The new cutscene is a scripted camera-and-title sequence over the existing blockout, not a fully staged motion-capture cinematic. The new graphics presets are performance/detail presets, not a photorealistic PBR renderer; real-time cascaded shadows, HDR, temporal anti-aliasing, screen-space reflections and physically based materials are still future work. There is no live weather API, production renderer, detailed character animation, full traffic AI, mission campaign, enterable interiors or final licensed asset set yet.

For real photorealism, the next engineering work is a production renderer with cascaded shadow maps, PBR materials, HDR, temporal anti-aliasing, high-quality licensed assets, character rigs/grooms, animation, world streaming and profiling. Do not treat the current prototype as those systems already being implemented.


## Nachtbeleuchtung und Verkehrsvorfall-Mission

- `N` schaltet zwischen Nacht- und Tagesmodus um; die Spieluhr läuft zusätzlich langsam weiter.
- Ambient-Verkehr erhält nachts sichtbare Frontscheinwerfer, rote Rücklichter und einfache Lichtkegel auf der Fahrbahn. Straßenlaternen bekommen einen dezenten Lichtschein.
- Nach kurzer Spielzeit startet ein nicht-grafischer, inszenierter Verkehrsvorfall mit blinkender Warnbeleuchtung und einem NPC am sicheren Straßenrand. Zu Fuß in die Nähe gehen und `E` drücken, um die Hilfsmission abzuschließen.
- Die Beleuchtung ist eine einfache raylib-Prototyp-Illusion aus Geometrie und transparenten Farben, keine echte dynamische Lichtsimulation oder Raytracing.
