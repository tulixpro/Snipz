# FRANKFURT LIFE - External model importer for Unreal Editor 5.8
# Put licensed .fbx, .obj, .glb or .gltf files in:
# <Project>/Saved/IncomingModels/
# Run this script from the Unreal Editor (not at runtime).
#
# This script imports assets only. It does NOT create vehicle physics,
# rigs, damage deformation, gameplay, or redistribute source assets.

import os
import unreal

PROJECT_DIR = unreal.Paths.project_dir()
SOURCE_ROOT = os.path.join(PROJECT_DIR, "Saved", "IncomingModels")
ROOT_DEST = "/Game/FRANKFURT_LIFE/Imported"
SUPPORTED = {".fbx", ".obj", ".glb", ".gltf"}

def category_for(filename):
    name = filename.lower()
    if any(token in name for token in ("scooter", "e-scoot", "escoot")):
        return "Micromobility/Scooters"
    if any(token in name for token in ("bicycle", "bike", "rad", "ebike", "e-bike")):
        return "Micromobility/Bicycles"
    if any(token in name for token in ("bus", "truck", "van", "lorry")):
        return "Vehicles/Commercial"
    if any(token in name for token in ("motorcycle", "motorbike", "moto")):
        return "Vehicles/Motorcycles"
    return "Vehicles/Cars"

def main():
    if not os.path.isdir(SOURCE_ROOT):
        os.makedirs(SOURCE_ROOT, exist_ok=True)
        unreal.log_warning(
            "FRANKFURT LIFE: Created Saved/IncomingModels. "
            "Add licensed model files there, then run this script again."
        )
        return

    candidates = []
    for current_root, dirs, files in os.walk(SOURCE_ROOT):
        dirs.sort()
        for filename in sorted(files):
            ext = os.path.splitext(filename)[1].lower()
            if ext in SUPPORTED:
                candidates.append(os.path.join(current_root, filename))

    if not candidates:
        unreal.log_warning(
            "FRANKFURT LIFE: No FBX/OBJ/GLB/GLTF files found in "
            + SOURCE_ROOT
        )
        return

    tasks = []
    for filename in candidates:
        category = category_for(os.path.basename(filename))
        task = unreal.AssetImportTask()
        task.filename = filename
        task.destination_path = ROOT_DEST + "/" + category
        task.automated = True
        task.replace_existing = False
        task.save = True
        tasks.append(task)

    unreal.AssetToolsHelpers.get_asset_tools().import_asset_tasks(tasks)

    imported = 0
    for task in tasks:
        paths = task.get_editor_property("imported_object_paths")
        imported += len(paths)
        for asset_path in paths:
            unreal.log("FRANKFURT LIFE imported: " + asset_path)

    unreal.log("FRANKFURT LIFE import finished. Imported assets: " + str(imported))
    unreal.log_warning(
        "Check scale, pivots, materials, collisions, licenses and performance. "
        "Imported meshes are not automatically drivable or damage-enabled."
    )

main()
