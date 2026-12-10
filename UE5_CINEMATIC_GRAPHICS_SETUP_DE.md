# FRANKFURT LIFE – UE5-Grafik-Setup

Dieses Setup ist die Unreal-Engine-Rendering-Basis. Es ist getrennt von der Raylib-Prototyp-EXE in `NativeEngine`.

## Aktivierte Renderer-Funktionen

In `Config/DefaultEngine.ini` sind für Unreal Engine 5.8 aktiviert:

- Lumen für dynamische globale Beleuchtung und Reflexionen
- Hardware-Raytracing-Unterstützung für Lumen (DX12-kompatible GPU vorausgesetzt)
- Nanite für geeignete hochdetaillierte statische Meshes
- Virtual Shadow Maps
- TSR (Temporal Super Resolution)
- anisotrope Texturfilterung bis 16x und Texturstreaming ohne Mip-Bias

## Beleuchtungsrig in der Szene erzeugen

1. `FrankfurtLife.uproject` mit Unreal Engine 5.8.4 öffnen.
2. Eine Level-Kopie anlegen, damit die bestehende Szene geschützt bleibt.
3. Im Editor **Tools → Execute Python Script** öffnen.
4. `Content/Python/FL_Setup_Cinematic_Coastal_Lighting.py` ausführen.
5. Die erzeugten Akteure prüfen: Directional Light, Sky Light, Sky Atmosphere, Volumetric Clouds, Exponential Height Fog und ungebundenes Post Process Volume.
6. Belichtung und Wolkenmaterial in der Szene anpassen und das Level speichern.

Das Skript legt fehlende Akteure an und aktualisiert vorhandene Akteure mit denselben Namen. Es speichert das aktuell geöffnete Level.

## Qualität und Hardware

Für eine RTX 3060 Ti mit 8 GB VRAM zunächst 1920×1080 oder 2560×1440 mit dem High-Preset testen. Lumen-Hardware-Raytracing und volumetrische Wolken können teuer sein. Wenn die Bildrate einbricht, zuerst Hardware-Raytracing für Lumen deaktivieren und danach Wolken-/Schattenqualität reduzieren.

## Was noch für echte AAA-Bildqualität fehlt

Renderer-Schalter allein machen noch kein AAA-Spiel. Dafür braucht die Szene weiterhin hochwertige, lizenzierte Nanite-Umgebungsmeshes, echte PBR-Texturen (Base Color, Normal, Roughness, Ambient Occlusion), glaubwürdige Charaktere und Animationen, detaillierte Innenräume, optimierte LODs/Streaming sowie umfangreiches visuelles und Performance-Testing. Die vorhandenen prozeduralen Raylib-Modelle werden durch diese Unreal-Konfiguration nicht automatisch ersetzt.

Die Raylib-Windows-EXE wird von diesen Unreal-Einstellungen nicht verändert. Diese Konfiguration gilt für das Unreal-Projekt und muss im Editor mit der installierten UE-Version geprüft werden.
