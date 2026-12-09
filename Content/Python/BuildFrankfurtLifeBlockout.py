# FRANKFURT LIFE - editor-side city blockout generator
# Unreal Engine 5.8 | Enable Python Editor Script Plugin, restart, open an empty level,
# then run this file from Tools > Execute Python Script.
#
# Creates editable greybox geometry only. It does NOT download third-party assets,
# create finished interiors, or produce a shippable game.

import unreal
import math

PREFIX = "FL_Blockout_"
CUBE_PATH = "/Engine/BasicShapes/Cube.Cube"

def spawn_cube(label, location, scale, material=None):
    actor = unreal.EditorLevelLibrary.spawn_actor_from_class(
        unreal.StaticMeshActor, unreal.Vector(*location), unreal.Rotator(0, 0, 0))
    if not actor:
        unreal.log_error("Could not spawn " + label)
        return None
    actor.set_actor_label(PREFIX + label)
    comp = actor.get_editor_property("static_mesh_component")
    cube = unreal.load_asset(CUBE_PATH)
    if cube:
        comp.set_static_mesh(cube)
    actor.set_actor_scale3d(unreal.Vector(*scale))
    if material:
        comp.set_material(0, material)
    return actor

def make_city():
    # Coordinates are metres-like Unreal units (centimetres); 1uu = 1cm.
    # Main ground and water channel
    spawn_cube("Ground", (0, 0, -120), (180, 150, 2))
    spawn_cube("River", (0, 18000, -90), (180, 22, 1))
    spawn_cube("Coastal_Inlet", (12500, 0, -85), (55, 180, 1))

    # North-south and east-west arterial roads
    for x in [-12000, -4000, 4000, 12000]:
        spawn_cube("Road_NS", (x, 0, -45), (1.8, 150, 0.18))
    for y in [-12000, -4000, 4000, 12000]:
        spawn_cube("Road_EW", (0, y, -44), (180, 1.8, 0.18))

    # Downtown grid: varied building massing with simple street setbacks.
    heights = [1800, 2600, 3400, 2200, 4200, 3000, 1500, 2400, 3800]
    idx = 0
    for ix in range(-2, 3):
        for iy in range(-2, 3):
            if abs(ix) <= 1 and abs(iy) <= 1:
                continue
            x = ix * 8000
            y = iy * 8000
            h = heights[idx % len(heights)]
            idx += 1
            spawn_cube("Downtown_Tower_%02d" % idx,
                       (x, y, h / 2), (1800, 1600, h / 2))

    # Residential districts with lower blocks and courtyards.
    for ix in range(-4, 5):
        for iy in range(-4, 5):
            if abs(ix) < 2 and abs(iy) < 2:
                continue
            x = ix * 6500 + 2800
            y = iy * 6500 + 2800
            h = 500 + ((ix * ix + iy * iy) % 5) * 170
            spawn_cube("Residential_%02d_%02d" % (ix, iy),
                       (x, y, h / 2), (1250, 1100, h / 2))

    # Industrial district, warehouses and yard pads.
    for i in range(6):
        x = -23000 + i * 5200
        y = 25000
        spawn_cube("Warehouse_%02d" % i, (x, y, 500), (2200, 1500, 500))
        spawn_cube("Industrial_Yard_%02d" % i, (x, y - 2200, -35), (2500, 900, 0.12))

    # Bridges crossing the river; approach ramps are represented by deck blocks.
    for i, x in enumerate([-9000, 0, 9000]):
        spawn_cube("Bridge_Deck_%02d" % i, (x, 18000, 180), (1500, 6500, 120))
        spawn_cube("Bridge_Approach_A_%02d" % i, (x, 11500, 70), (1500, 3000, 80))
        spawn_cube("Bridge_Approach_B_%02d" % i, (x, 24500, 70), (1500, 3000, 80))

    # Marina piers and a row of simple waterfront buildings.
    for i in range(7):
        x = 7000 + i * 1200
        spawn_cube("Marina_Pier_%02d" % i, (x, -10000, -10), (180, 3600, 25))
    for i in range(5):
        x = 5000 + i * 2600
        spawn_cube("Waterfront_Building_%02d" % i,
                   (x, -14500, 380), (1000, 800, 380))

    # Park green space placeholders and path strips.
    spawn_cube("Central_Park", (-5000, -5000, -25), (3600, 2800, 0.12))
    for i in range(5):
        spawn_cube("Park_Path_%02d" % i, (-5000 + i * 1200, -5000, -5),
                   (35, 2600, 0.08))

    # Basic lighting so the generated level is visible.
    light = unreal.EditorLevelLibrary.spawn_actor_from_class(
        unreal.DirectionalLight, unreal.Vector(0, 0, 12000), unreal.Rotator(-45, 0, 0))
    if light:
        light.set_actor_label(PREFIX + "Sun")
    sky = unreal.EditorLevelLibrary.spawn_actor_from_class(
        unreal.SkyLight, unreal.Vector(0, 0, 10000), unreal.Rotator(0, 0, 0))
    if sky:
        sky.set_actor_label(PREFIX + "SkyLight")

    unreal.log("FRANKFURT LIFE blockout generated. Save the level as /Game/Maps/FL_City_Blockout.")
    unreal.EditorLevelLibrary.save_current_level()

make_city()
