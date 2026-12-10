# FRANKFURT LIFE - expanded editor-side city map generator
# Unreal Engine 5.8.x | Content-only project; no Visual Studio build required.
# Run from Tools > Execute Python Script after enabling Python Editor Script Plugin.
#
# Creates editable greybox geometry from Unreal's built-in cube mesh.
# This is a map layout foundation, not finished art or a complete game.

import unreal

PREFIX = "FL_Map_"
OLD_PREFIX = "FL_Blockout_"
CUBE_PATH = "/Engine/BasicShapes/Cube.Cube"
CUBE = unreal.load_asset(CUBE_PATH)
SPAWNED_COUNT = 0
FAILED_COUNT = 0

def clear_previous_map():
    removed = 0
    for actor in unreal.EditorLevelLibrary.get_all_level_actors():
        if actor:
            label = actor.get_actor_label()
            if label.startswith(PREFIX) or label.startswith(OLD_PREFIX):
                if unreal.EditorLevelLibrary.destroy_actor(actor):
                    removed += 1
    unreal.log("FRANKFURT LIFE: removed %d previous generated actors." % removed)

def cube(label, x, y, z, sx, sy, sz):
    global SPAWNED_COUNT, FAILED_COUNT
    actor = unreal.EditorLevelLibrary.spawn_actor_from_class(
        unreal.StaticMeshActor, unreal.Vector(x, y, z), unreal.Rotator(0, 0, 0))
    if not actor:
        FAILED_COUNT += 1
        unreal.log_error("FRANKFURT LIFE: could not create " + label)
        return None
    SPAWNED_COUNT += 1
    actor.set_actor_label(PREFIX + label)
    comp = actor.get_editor_property("static_mesh_component")
    if CUBE:
        comp.set_static_mesh(CUBE)
    actor.set_actor_scale3d(unreal.Vector(sx, sy, sz))
    return actor

def building(label, x, y, width, depth, height):
    return cube(label, x, y, height / 2.0,
                width / 100.0, depth / 100.0, height / 100.0)

def road(label, x, y, length_x, length_y, z=8):
    # Corrected: length_x/length_y are horizontal dimensions in cm;
    # road slab thickness is fixed at 16 cm, not the road width.
    return cube(label, x, y, z, length_x / 100.0,
                length_y / 100.0, 0.16)


def streetlight(label, x, y, z=0):
    # Simple editable placeholder; replace with a proper streetlight asset later.
    cube(label + "_Pole", x, y, z + 420, 0.18, 0.18, 8.4)
    cube(label + "_Arm", x + 110, y, z + 820, 2.2, 0.16, 0.16)
    cube(label + "_Lamp", x + 210, y, z + 790, 0.55, 0.42, 0.12)

def tree_placeholder(label, x, y, z=0):
    # Blockout tree silhouette. Replace with instanced foliage assets in the art pass.
    cube(label + "_Trunk", x, y, z + 220, 0.45, 0.45, 4.4)
    cube(label + "_Canopy_Lower", x, y, z + 510, 3.2, 3.2, 2.8)
    cube(label + "_Canopy_Upper", x, y, z + 680, 2.3, 2.3, 2.2)

def crossing(label, center_x, center_y, horizontal=True):
    # Five zebra stripes per approach; compact blockout markings.
    for stripe in range(5):
        offset = (stripe - 2) * 145
        if horizontal:
            cube(label + "_Stripe_%02d" % stripe,
                 center_x + offset, center_y, 20, 1.0, 7.0, 0.035)
        else:
            cube(label + "_Stripe_%02d" % stripe,
                 center_x, center_y + offset, 20, 7.0, 1.0, 0.035)

def parked_car_placeholder(label, x, y, yaw=0):
    # Greybox traffic proxy only; not a real vehicle mesh or drivable pawn.
    actor = cube(label + "_Body", x, y, 85, 4.2, 1.85, 0.72)
    cabin = cube(label + "_Cabin", x - 0.15, y, 145, 2.0, 1.55, 0.75)
    if actor:
        actor.set_actor_rotation(unreal.Rotator(0, yaw, 0), False)
    if cabin:
        cabin.set_actor_rotation(unreal.Rotator(0, yaw, 0), False)

def add_urban_detail_pass():
    # Continuous sidewalk ribbons beside the larger avenues.
    for i, pos in enumerate([-150000, -90000, -30000, 30000, 90000, 150000]):
        for side in (-1, 1):
            offset = side * 3050
            cube("Sidewalk_Avenue_NS_%02d_%s" % (i, side),
                 pos + offset, 0, 22, 3.5, 3500, 0.22)
            cube("Sidewalk_Avenue_EW_%02d_%s" % (i, side),
                 0, pos + offset, 22, 3500, 3.5, 0.22)

    # Smaller sidewalks and lane-edge markers in the central districts.
    for i, pos in enumerate([-120000, -60000, 0, 60000, 120000]):
        for side in (-1, 1):
            offset = side * 2200
            cube("Sidewalk_Street_NS_%02d_%s" % (i, side),
                 pos + offset, 0, 21, 2.8, 3400, 0.20)
            cube("Sidewalk_Street_EW_%02d_%s" % (i, side),
                 0, pos + offset, 21, 3400, 2.8, 0.20)

    # Marked crossings at the five-by-five central street grid.
    for ix, x in enumerate([-120000, -60000, 0, 60000, 120000]):
        for iy, y in enumerate([-120000, -60000, 0, 60000, 120000]):
            crossing("Crossing_H_%02d_%02d" % (ix, iy), x, y - 1900, True)
            crossing("Crossing_V_%02d_%02d" % (ix, iy), x - 1900, y, False)

    # Streetlights concentrated around the playable central area and waterfront.
    light_index = 0
    for pos in range(-120000, 120001, 30000):
        for side in (-1, 1):
            streetlight("Streetlight_NS_%03d" % light_index, 3300 * side, pos)
            light_index += 1
            streetlight("Streetlight_EW_%03d" % light_index, pos, 3300 * side)
            light_index += 1
    for i in range(18):
        streetlight("Waterfront_Light_%02d" % i, 92000 + i * 3400, -75500)

    # Tree-lined park and river promenade placeholders.
    for i in range(14):
        tree_placeholder("Park_Tree_N_%02d" % i, -104000 + i * 4000, -23000)
        tree_placeholder("Park_Tree_S_%02d" % i, -104000 + i * 4000, -47000)
    for i in range(20):
        tree_placeholder("River_Tree_%02d" % i, -85000 + i * 8500, 128000)

    # A few static vehicle silhouettes to give the starter district scale.
    # These are deliberately labelled placeholders, not the promised model fleet.
    for i in range(8):
        parked_car_placeholder("Traffic_Proxy_%02d" % i,
                               -18000 + (i % 4) * 5200,
                               -9000 + (i // 4) * 4800,
                               0 if i % 2 == 0 else 90)

def make_map():
    global SPAWNED_COUNT, FAILED_COUNT
    SPAWNED_COUNT = 0
    FAILED_COUNT = 0

    # Validate required engine content BEFORE deleting any existing generated actors.
    if not CUBE:
        unreal.log_error("FRANKFURT LIFE: required engine cube is missing: " + CUBE_PATH)
        return

    clear_previous_map()

    # Approximately 3.8 km square world base.
    cube("World_Ground", 0, 0, -50, 3800, 3800, 1)

    # North river and southeast harbor/canal.
    cube("Main_River", 0, 137000, -20, 1900, 125, 0.4)
    cube("Harbor_Basin", 122000, -112000, -15, 520, 470, 0.4)
    cube("Canal_Connector", 100000, -20000, -15, 85, 930, 0.4)

    # Main street grid.
    for i, pos in enumerate([-150000, -90000, -30000, 30000, 90000, 150000]):
        road("Avenue_NS_%02d" % i, pos, 0, 2600, 350000)
        road("Avenue_EW_%02d" % i, 0, pos, 350000, 2600)
    for i, pos in enumerate([-120000, -60000, 0, 60000, 120000]):
        road("Street_NS_%02d" % i, pos, 0, 1400, 340000)
        road("Street_EW_%02d" % i, 0, pos, 340000, 1400)

    # Downtown skyline and podiums.
    heights = [7800, 11200, 9200, 14500, 6500, 12600, 10400,
               15800, 8400, 11800, 7200, 13600, 9700, 6200]
    points = [(-18000,-18000),(18000,-18000),(-18000,18000),(18000,18000),
              (0,-26000),(0,26000),(-26000,0),(26000,0),(-42000,-18000),
              (42000,18000),(-42000,18000),(42000,-18000),(-18000,42000),
              (18000,-42000)]
    for i, (x, y) in enumerate(points):
        building("Downtown_Tower_%02d" % i, x, y, 8500, 7800, heights[i])
        building("Downtown_Podium_%02d" % i, x + 8500, y + 7000,
                 5200, 4800, 1800 + (i % 3) * 350)

    # Four residential districts around the centre.
    districts = [("West",-105000,0),("South",0,-105000),
                 ("Northeast",105000,65000),("Northwest",-105000,80000)]
    for district, cx, cy in districts:
        for ix in range(4):
            for iy in range(4):
                x = cx + (ix - 1.5) * 19000
                y = cy + (iy - 1.5) * 19000
                h = 1800 + ((ix * 7 + iy * 3) % 5) * 450
                building("Residential_%s_%02d_%02d" % (district,ix,iy),
                         x,y,9000,7800,h)
                if (ix + iy) % 2 == 0:
                    building("Courtyard_%s_%02d_%02d" % (district,ix,iy),
                             x+6500,y+6000,4200,3800,1100)

    # Northwest industrial/logistics quarter.
    for i in range(8):
        x = -145000 + (i % 4) * 23000
        y = 105000 + (i // 4) * 26000
        building("Warehouse_%02d" % i, x, y, 17500, 12500, 950)
        cube("Warehouse_Yard_%02d" % i, x, y-9500, 8, 205, 75, 0.15)
    for i in range(5):
        building("Factory_Hall_%02d" % i, -155000+i*21000,
                 155000, 14500, 11500, 1550)

    # Marina, promenade and waterfront buildings.
    for i in range(8):
        cube("Marina_Pier_%02d" % i, 101000+i*5200, -112000, 30, 1.8, 28, 0.5)
    road("Waterfront_Promenade", 122000, -76000, 58000, 500, 18)
    for i in range(6):
        building("Waterfront_Building_%02d" % i, 95000+i*10500,
                 -65000, 7200, 6200, 2400+(i%3)*500)

    # River bridges and approach decks.
    for i, x in enumerate([-90000,0,90000]):
        road("River_Bridge_Deck_%02d" % i,x,137000,19000,12500,700)
        road("River_Bridge_West_%02d" % i,x,119000,17000,12500,300)
        road("River_Bridge_East_%02d" % i,x,155000,17000,12500,300)

    # Park, lake, paths and recreation field.
    cube("Riverside_Park",-78000,-35000,5,340,260,0.2)
    for i in range(6):
        road("Park_Path_%02d" % i,-78000+i*9500,-35000,450,22500,20)
    cube("Park_Lake",-82000,-35000,18,78,42,0.25)
    cube("Sports_Field",-65000,-60000,18,95,62,0.25)

    # Suburban edge and rural green belt.
    for i in range(10):
        building("Suburban_House_%02d" % i,-155000+i*32000,
                 -158000,2200,1800,650+(i%3)*100)
    for i in range(12):
        cube("Green_Belt_Patch_%02d" % i,-165000+i*30000,
             174000,3,110,85,0.12)

    # Perimeter highway and connectors.
    road("Highway_North",0,177000,350000,5200,22)
    road("Highway_South",0,-177000,350000,5200,22)
    road("Highway_West",-177000,0,5200,350000,22)
    road("Highway_East",177000,0,5200,350000,22)
    for i, (x,y) in enumerate([(-90000,0),(90000,0),(0,-90000),(0,90000)]):
        road("Highway_Ramp_%02d" % i,x,y,9000,9000,28)


    # Transit hub: Hauptbahnhof-style station blockout, platforms and tracks.
    # Greybox only; real rail meshes, signals, timetable AI and train assets come later.
    building("Hauptbahnhof_Concourse", -92000, -25000, 26000, 10500, 2400)
    for i in range(6):
        x = -110000 + i * 6200
        cube("Rail_Platform_%02d" % i, x, -39000, 35, 54, 310, 0.7)
        cube("Rail_Track_Bed_%02d" % i, x + 2800, -39000, 12, 12, 360, 0.25)
        cube("Platform_Canopy_%02d" % i, x, -39000, 520, 48, 260, 0.12)
        cube("Platform_Sign_%02d" % i, x, -38700, 330, 2.2, 0.5, 5.5)

    # Central bus terminal with bays and waiting shelter blocks.
    building("ZOB_Terminal_Hall", -62000, -52000, 15500, 7800, 900)
    for i in range(10):
        x = -70000 + i * 1800
        cube("Bus_Bay_%02d" % i, x, -61000, 12, 12, 460, 0.2)
        cube("Bus_Shelter_Roof_%02d" % i, x, -60300, 330, 14, 7, 0.12)
        cube("Bus_Stop_Pole_%02d" % i, x-600, -61000, 160, 0.12, 0.12, 3.2)

    # Mixed-use retail streets: shop shells with visible entrance markers.
    for i in range(8):
        x = -48000 + i * 11500
        building("Retail_Block_%02d" % i, x, 36000, 8200, 6800, 1250+(i%3)*250)
        cube("Shop_Entrance_%02d" % i, x, 32500, 115, 2.2, 0.5, 2.3)
        cube("Shop_Sign_%02d" % i, x, 32500, 410, 3.8, 0.35, 0.55)

    # Parking areas and bicycle infrastructure.
    for i in range(4):
        x = 42000 + i * 17000
        building("Parking_Garage_%02d" % i, x, -42000, 10500, 8500, 1700)
        cube("Bike_Lane_NS_%02d" % i, x+6500, 0, 9, 2.8, 3300, 0.08)
        for j in range(12):
            cube("Parking_Bay_%02d_%02d" % (i,j),
                 x-4200+(j%4)*2200, -45500+(j//4)*1700,
                 10, 18, 7, 0.06)

    # Urban detail pass: sidewalks, crossings, lighting, trees and scale proxies.
    add_urban_detail_pass()

    # Named district markers make the greybox easier to navigate in the editor.
    district_markers = [
        ("Innenstadt", 0, 0), ("Bankenviertel", -18000, -18000),
        ("Hauptbahnhof", -92000, -25000), ("Sachsenhausen", 0, 70000),
        ("Osthafen", 122000, -112000), ("Messe", -105000, 80000)
    ]
    for name, x, y in district_markers:
        marker = unreal.EditorLevelLibrary.spawn_actor_from_class(
            unreal.TargetPoint, unreal.Vector(x, y, 250), unreal.Rotator(0,0,0))
        if marker:
            marker.set_actor_label(PREFIX + "District_" + name)

    sun = unreal.EditorLevelLibrary.spawn_actor_from_class(
        unreal.DirectionalLight, unreal.Vector(0,0,45000), unreal.Rotator(-45,0,0))
    if sun:
        sun.set_actor_label(PREFIX + "Sun")
    sky = unreal.EditorLevelLibrary.spawn_actor_from_class(
        unreal.SkyLight, unreal.Vector(0,0,30000), unreal.Rotator(0,0,0))
    if sky:
        sky.set_actor_label(PREFIX + "SkyLight")

    start = unreal.EditorLevelLibrary.spawn_actor_from_class(
        unreal.PlayerStart, unreal.Vector(0, 0, 180), unreal.Rotator(0, 0, 0))
    if start:
        start.set_actor_label(PREFIX + "PlayerStart")

    unreal.log("FRANKFURT LIFE: generated %d actors; %d spawn failures." %
               (SPAWNED_COUNT, FAILED_COUNT))
    unreal.log("FRANKFURT LIFE: greybox generated. Review the level, then save it.")
    unreal.EditorLevelLibrary.save_current_level()

make_map()
