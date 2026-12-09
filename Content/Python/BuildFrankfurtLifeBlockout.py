# FRANKFURT LIFE - expanded editor-side city map generator
# Unreal Engine 5.8.x | Content-only project; no Visual Studio build required.
# Run from Tools > Execute Python Script after enabling Python Editor Script Plugin.
#
# This creates a large, editable greybox map from Unreal's built-in cube mesh.
# It is a playable-world layout foundation, not finished art, interiors, traffic,
# missions, or a complete game.

import unreal
import math

PREFIX = "FL_Map_"
CUBE_PATH = "/Engine/BasicShapes/Cube.Cube"
CUBE = unreal.load_asset(CUBE_PATH)

def clear_previous_map():
    # Re-running the generator replaces only actors created by this script.
    for actor in unreal.EditorLevelLibrary.get_all_level_actors():
        if actor and actor.get_actor_label().startswith(PREFIX):
            unreal.EditorLevelLibrary.destroy_actor(actor)

def cube(label, x, y, z, sx, sy, sz, yaw=0):
    actor = unreal.EditorLevelLibrary.spawn_actor_from_class(
        unreal.StaticMeshActor,
        unreal.Vector(x, y, z),
        unreal.Rotator(0, 0, yaw))
    if not actor:
        unreal.log_error("FRANKFURT LIFE: could not create " + label)
        return None
    actor.set_actor_label(PREFIX + label)
    comp = actor.get_editor_property("static_mesh_component")
    if CUBE:
        comp.set_static_mesh(CUBE)
    actor.set_actor_scale3d(unreal.Vector(sx, sy, sz))
    return actor

def building(label, x, y, width, depth, height, yaw=0):
    return cube(label, x, y, height / 2.0,
                width / 100.0, depth / 100.0, height / 100.0, yaw)

def road(label, x, y, length_x, length_y, width, z=12):
    return cube(label, x, y, z, length_x / 100.0,
                length_y / 100.0, width / 100.0, 0)

def make_map():
    clear_previous_map()

    # World base: approximately 3.8 km x 3.8 km.
    cube("World_Ground", 0, 0, -180, 190000 / 100.0,
         190000 / 100.0, 3.0)

    # Main river on the north side and a coastal inlet in the southeast.
    cube("Main_River", 0, 137000, -20, 190000 / 100.0, 12500 / 100.0, 0.4)
    cube("Harbor_Basin", 122000, -112000, -15, 52000 / 100.0,
         47000 / 100.0, 0.4)
    cube("Canal_Connector", 100000, -20000, -15, 8500 / 100.0,
         93000 / 100.0, 0.4)

    # City street grid. Wide avenues every 600 m, smaller connectors between.
    for i, pos in enumerate([-150000, -90000, -30000, 30000, 90000, 150000]):
        road("Avenue_NS_%02d" % i, pos, 0, 18000, 350000, 2600)
        road("Avenue_EW_%02d" % i, 0, pos, 350000, 18000, 2600)
    for i, pos in enumerate([-120000, -60000, 0, 60000, 120000]):
        road("Street_NS_%02d" % i, pos, 0, 11000, 340000, 1400)
        road("Street_EW_%02d" % i, 0, pos, 340000, 11000, 1400)

    # Downtown core: a recognisable skyline with mixed tower heights.
    tower_heights = [7800, 11200, 9200, 14500, 6500, 12600, 10400,
                     15800, 8400, 11800, 7200, 13600, 9700, 6200]
    tower_points = [
        (-18000, -18000), (18000, -18000), (-18000, 18000),
        (18000, 18000), (0, -26000), (0, 26000),
        (-26000, 0), (26000, 0), (-42000, -18000),
        (42000, 18000), (-42000, 18000), (42000, -18000),
        (-18000, 42000), (18000, -42000)
    ]
    for i, (x, y) in enumerate(tower_points):
        h = tower_heights[i]
        building("Downtown_Tower_%02d" % i, x, y, 8500, 7800, h)
        # Smaller podium beside each tower makes the skyline less uniform.
        building("Downtown_Podium_%02d" % i, x + 8500, y + 7000,
                 5200, 4800, 1800 + (i % 3) * 350)

    # Residential districts west, south and northeast of the centre.
    districts = [
        ("West", -105000, 0), ("South", 0, -105000),
        ("Northeast", 105000, 65000), ("Northwest", -105000, 80000)
    ]
    for district, cx, cy in districts:
        for ix in range(4):
            for iy in range(4):
                x = cx + (ix - 1.5) * 19000
                y = cy + (iy - 1.5) * 19000
                h = 1800 + ((ix * 7 + iy * 3) % 5) * 450
                building("Residential_%s_%02d_%02d" % (district, ix, iy),
                         x, y, 9000, 7800, h)
                if (ix + iy) % 2 == 0:
                    building("Courtyard_Block_%s_%02d_%02d" % (district, ix, iy),
                             x + 6500, y + 6000, 4200, 3800, 1100)

    # Industrial/logistics quarter in the northwest: warehouses and yards.
    for i in range(8):
        x = -145000 + (i % 4) * 23000
        y = 105000 + (i // 4) * 26000
        building("Warehouse_%02d" % i, x, y, 17500, 12500, 950)
        cube("Warehouse_Yard_%02d" % i, x, y - 9500, 8, 205, 75, 0.15)
    for i in range(5):
        building("Factory_Hall_%02d" % i, -155000 + i * 21000,
                 155000, 14500, 11500, 1550)

    # Marina and waterfront promenade.
    for i in range(8):
        x = 101000 + i * 5200
        cube("Marina_Pier_%02d" % i, x, -112000, 30, 180, 2800, 0.5)
    road("Waterfront_Promenade", 122000, -76000, 58000, 1800, 500, 18)
    for i in range(6):
        building("Waterfront_Building_%02d" % i, 95000 + i * 10500,
                 -65000, 7200, 6200, 2400 + (i % 3) * 500)

    # River crossings: three broad bridge decks with approach sections.
    for i, x in enumerate([-90000, 0, 90000]):
        road("River_Bridge_Deck_%02d" % i, x, 137000, 12500, 19000, 850, 700)
        road("River_Bridge_West_%02d" % i, x, 119000, 12500, 17000, 850, 300)
        road("River_Bridge_East_%02d" % i, x, 155000, 12500, 17000, 850, 300)

    # Large central-west park, paths, and sports/recreation pads.
    cube("Riverside_Park", -78000, -35000, 5, 34000, 26000, 0.2)
    for i in range(6):
        road("Park_Path_%02d" % i, -78000 + i * 9500, -35000,
             450, 22500, 180, 20)
    cube("Park_Lake", -82000, -35000, 18, 7800, 4200, 0.25)
    cube("Sports_Field", -65000, -60000, 18, 9500, 6200, 0.25)

    # Suburban edge and rural green belt.
    for i in range(10):
        x = -155000 + i * 32000
        building("Suburban_House_%02d" % i, x, -158000, 2200, 1800,
                 650 + (i % 3) * 100)
    for i in range(12):
        x = -165000 + i * 30000
        cube("Green_Belt_Patch_%02d" % i, x, 174000, 3, 11000, 8500, 0.12)

    # Simple perimeter highway loop with four broad entry connectors.
    road("Highway_North", 0, 177000, 350000, 5200, 1200, 22)
    road("Highway_South", 0, -177000, 350000, 5200, 1200, 22)
    road("Highway_West", -177000, 0, 5200, 350000, 1200, 22)
    road("Highway_East", 177000, 0, 5200, 350000, 1200, 22)
    for i, (x, y) in enumerate([(-90000, 0), (90000, 0), (0, -90000), (0, 90000)]):
        road("Highway_Ramp_%02d" % i, x, y, 9000, 9000, 650, 28)

    # Basic lighting actors for a visible editor preview.
    sun = unreal.EditorLevelLibrary.spawn_actor_from_class(
        unreal.DirectionalLight, unreal.Vector(0, 0, 45000),
        unreal.Rotator(-45, 0, 0))
    if sun:
        sun.set_actor_label(PREFIX + "Sun")
    sky = unreal.EditorLevelLibrary.spawn_actor_from_class(
        unreal.SkyLight, unreal.Vector(0, 0, 30000), unreal.Rotator(0, 0, 0))
    if sky:
        sky.set_actor_label(PREFIX + "SkyLight")

    unreal.log("FRANKFURT LIFE: expanded city blockout created. Save the level.")
    unreal.EditorLevelLibrary.save_current_level()

make_map()
