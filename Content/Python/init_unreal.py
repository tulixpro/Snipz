# FRANKFURT LIFE — safe first-open bootstrap for Unreal Editor 5.8.x
# Runs automatically when the Python Editor Script Plugin detects this file.
# It creates the starter map only if it does not exist; later launches load it
# without rebuilding or deleting the user's saved level.

import unreal

MAP_PATH = "/Game/Maps/FL_Main"

try:
    if unreal.EditorAssetLibrary.does_asset_exist(MAP_PATH):
        subsystem = unreal.get_editor_subsystem(unreal.LevelEditorSubsystem)
        if subsystem:
            ok = subsystem.load_level(MAP_PATH)
            unreal.log("FRANKFURT LIFE bootstrap: existing starter map load = %s" % ok)
        else:
            unreal.log_warning("FRANKFURT LIFE bootstrap: LevelEditorSubsystem unavailable.")
    else:
        unreal.EditorAssetLibrary.make_directory("/Game/Maps")
        subsystem = unreal.get_editor_subsystem(unreal.LevelEditorSubsystem)
        if not subsystem:
            raise RuntimeError("LevelEditorSubsystem unavailable; cannot safely create starter map.")
        if not subsystem.new_level(MAP_PATH, False):
            raise RuntimeError("Could not create /Game/Maps/FL_Main.")
        # Importing this module runs its one-time map builder and saves the map.
        import BuildFrankfurtLifeBlockout
        unreal.log("FRANKFURT LIFE bootstrap: starter map generated. Check Output Log.")
except Exception as exc:
    unreal.log_error("FRANKFURT LIFE bootstrap failed: %s" % exc)
