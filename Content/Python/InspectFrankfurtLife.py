# FRANKFURT LIFE — read-only Unreal Editor diagnostic
# UE 5.8.x | Run with Tools > Execute Python Script.
# Reads project/level state and writes to the Output Log.
# Does NOT spawn, delete, move, rename, or save actors/assets.

import unreal

def safe_count_assets(path):
    try:
        assets = unreal.EditorAssetLibrary.list_assets(path, recursive=True, include_folder=False)
        return len(assets), assets[:20]
    except Exception as exc:
        unreal.log_warning("FL DIAGNOSTIC: asset listing failed for %s: %s" % (path, exc))
        return -1, []

unreal.log("========== FRANKFURT LIFE DIAGNOSTIC BEGIN ==========")
try:
    unreal.log("Engine version: " + unreal.SystemLibrary.get_engine_version())
except Exception as exc:
    unreal.log_warning("Could not read engine version: " + str(exc))
try:
    world = unreal.EditorLevelLibrary.get_editor_world()
    unreal.log("Current world: " + (world.get_name() if world else "<none>"))
except Exception as exc:
    unreal.log_warning("Could not read current world: " + str(exc))
try:
    actors = unreal.EditorLevelLibrary.get_all_level_actors()
    unreal.log("Actor count in current level: %d" % len(actors))
    counts = {}
    prefixes = {"FL_Map_": 0, "FL_Blockout_": 0, "FL_Visual_": 0}
    for actor in actors:
        if not actor:
            continue
        try:
            cls = actor.get_class().get_name()
            counts[cls] = counts.get(cls, 0) + 1
            label = actor.get_actor_label()
            for prefix in prefixes:
                if label.startswith(prefix):
                    prefixes[prefix] += 1
        except Exception:
            pass
    for cls in sorted(counts):
        unreal.log("Actor class %s: %d" % (cls, counts[cls]))
    for prefix in sorted(prefixes):
        unreal.log("Actors with label prefix %s: %d" % (prefix, prefixes[prefix]))
except Exception as exc:
    unreal.log_error("Could not inspect actors: " + str(exc))
for folder in ["/Game/Maps", "/Game/FrankfurtLife", "/Game/FrankfurtLife/Materials"]:
    count, sample = safe_count_assets(folder)
    unreal.log("Assets under %s: %d" % (folder, count))
    for asset in sample:
        unreal.log("  " + asset)
unreal.log("========== FRANKFURT LIFE DIAGNOSTIC END ==========")
