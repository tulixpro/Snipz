# FRANKFURT LIFE - photoreal sunset visual pass
# Unreal Engine 5.8.x, content-only project; no Visual Studio required.
# Run in the Unreal Editor: Tools > Execute Python Script.
# Generates editable geometry and procedural color materials (not scanned PBR textures).

import unreal
import math

PREFIX = "FL_Visual_"
CUBE = unreal.load_asset("/Engine/BasicShapes/Cube.Cube")
ASSET_PATH = "/Game/FrankfurtLife/Materials"

def hide_old_moon_and_sky():
    for actor in unreal.EditorLevelLibrary.get_all_level_actors():
        if not actor:
            continue
        label = actor.get_actor_label().lower()
        if "moon" in label or "sky_sphere" in label or "skysphere" in label:
            try:
                actor.set_is_temporarily_hidden_in_editor(True)
            except Exception:
                try:
                    actor.set_actor_hidden_in_game(True)
                except Exception:
                    pass

def clear_visuals():
    for actor in unreal.EditorLevelLibrary.get_all_level_actors():
        if actor and (actor.get_actor_label().startswith(PREFIX) or actor.get_actor_label().startswith("FL_Map_") or actor.get_actor_label().startswith("FL_Blockout_")):
            unreal.EditorLevelLibrary.destroy_actor(actor)

def make_material(name, color, roughness=0.8, metallic=0.0):
    path = ASSET_PATH + "/" + name
    existing = unreal.load_asset(path + "." + name)
    if existing:
        return existing
    try:
        tools = unreal.AssetToolsHelpers.get_asset_tools()
        mat = tools.create_asset(name, ASSET_PATH, unreal.Material, unreal.MaterialFactoryNew())
        if not mat:
            return None
        color_expr = unreal.MaterialEditingLibrary.create_material_expression(
            mat, unreal.MaterialExpressionVectorParameter, -400, 0)
        color_expr.set_editor_property("parameter_name", unreal.Name("BaseTint"))
        color_expr.set_editor_property("default_value", unreal.LinearColor(color[0], color[1], color[2], 1.0))
        unreal.MaterialEditingLibrary.connect_material_property(
            color_expr, "", unreal.MaterialProperty.MP_BASE_COLOR)
        rough_expr = unreal.MaterialEditingLibrary.create_material_expression(
            mat, unreal.MaterialExpressionScalarParameter, -400, 180)
        rough_expr.set_editor_property("parameter_name", unreal.Name("SurfaceRoughness"))
        rough_expr.set_editor_property("default_value", roughness)
        unreal.MaterialEditingLibrary.connect_material_property(
            rough_expr, "", unreal.MaterialProperty.MP_ROUGHNESS)
        metal_expr = unreal.MaterialEditingLibrary.create_material_expression(
            mat, unreal.MaterialExpressionScalarParameter, -400, 340)
        metal_expr.set_editor_property("parameter_name", unreal.Name("SurfaceMetallic"))
        metal_expr.set_editor_property("default_value", metallic)
        unreal.MaterialEditingLibrary.connect_material_property(
            metal_expr, "", unreal.MaterialProperty.MP_METALLIC)
        unreal.MaterialEditingLibrary.recompile_material(mat)
        unreal.EditorAssetLibrary.save_loaded_asset(mat)
        return mat
    except Exception as exc:
        unreal.log_warning("FRANKFURT LIFE material " + name + " could not be created: " + str(exc))
        return None

def spawn_box(label, x, y, z, sx, sy, sz, material=None, yaw=0.0):
    actor = unreal.EditorLevelLibrary.spawn_actor_from_class(
        unreal.StaticMeshActor, unreal.Vector(x, y, z), unreal.Rotator(0, yaw, 0))
    if not actor:
        return None
    actor.set_actor_label(PREFIX + label)
    comp = actor.get_editor_property("static_mesh_component")
    if CUBE:
        comp.set_static_mesh(CUBE)
    if material:
        comp.set_material(0, material)
    actor.set_actor_scale3d(unreal.Vector(sx / 100.0, sy / 100.0, sz / 100.0))
    return actor

def building(label, x, y, w, d, h, facade, glass, roof):
    spawn_box(label + "_Facade", x, y, h/2, w, d, h, facade)
    spawn_box(label + "_Roof", x, y, h + 35, w + 80, d + 80, 70, roof)
    # Repeating glass strips on the street-facing side create a readable window rhythm.
    floors = min(14, max(2, int(h / 1000.0)))
    cols = min(8, max(2, int(w / 1200.0)))
    for floor in range(floors):
        z = 210 + floor * (h - 350) / max(1, floors - 1)
        for col in range(cols):
            xx = x - w*0.36 + col * (w*0.72 / max(1, cols-1))
            spawn_box(label + "_Window_%02d_%02d" % (floor, col),
                      xx, y - d/2 - 7, z, min(210, w/(cols+1)), 18, 115, glass)

def streetlight(label, x, y):
    spawn_box(label + "_Pole", x, y, 390, 22, 22, 780, metal)
    spawn_box(label + "_Arm", x+105, y, 760, 230, 22, 22, metal)
    spawn_box(label + "_Lamp", x+205, y, 745, 95, 70, 28, warm_light)

def tree(label, x, y, scale=1.0):
    spawn_box(label + "_Trunk", x, y, 145*scale, 42*scale, 42*scale, 290*scale, wood)
    # Three overlapping foliage tiers give a simple stylized but dimensional canopy.
    spawn_box(label + "_Canopy_Low", x, y, 390*scale, 330*scale, 330*scale, 300*scale, leaves)
    spawn_box(label + "_Canopy_Top", x, y, 565*scale, 245*scale, 245*scale, 260*scale, leaves)

clear_visuals()
hide_old_moon_and_sky()

# Procedural, editable surface materials. For scanned PBR detail, import texture sets later.
asphalt = make_material("M_Asphalt_Charcoal", (0.045,0.052,0.060), 0.94)
concrete = make_material("M_Sidewalk_WarmConcrete", (0.39,0.37,0.34), 0.88)
ground = make_material("M_Ground_Grass", (0.075,0.16,0.075), 1.0)
water = make_material("M_Water_Dusk", (0.018,0.12,0.19), 0.22, 0.25)
facade = make_material("M_Facade_Sandstone", (0.48,0.39,0.30), 0.82)
facade_dark = make_material("M_Facade_Concrete", (0.24,0.27,0.29), 0.78)
brick = make_material("M_Facade_Brick", (0.36,0.17,0.11), 0.9)
glass = make_material("M_Glass_Blue", (0.045,0.15,0.22), 0.18, 0.45)
roof = make_material("M_Roof_Dark", (0.075,0.08,0.09), 0.86)
marking = make_material("M_Road_Marking", (0.82,0.78,0.66), 0.72)
metal = make_material("M_Street_Metal", (0.10,0.12,0.13), 0.42, 0.72)
warm_light = make_material("M_Lamp_Warm", (1.0,0.47,0.12), 0.3)
wood = make_material("M_Tree_Bark", (0.20,0.11,0.06), 0.95)
leaves = make_material("M_Tree_Leaves", (0.045,0.19,0.075), 0.98)

# Large terrain, river and marina.
spawn_box("Terrain", 0, 0, -180, 380000, 380000, 300, ground)
spawn_box("Main_River", 0, 137000, -10, 190000, 12500, 120, water)
spawn_box("Harbor_Basin", 122000, -112000, -10, 52000, 47000, 120, water)
spawn_box("Canal", 100000, -20000, -10, 8500, 93000, 120, water)

# Broad avenues, secondary streets, sidewalks and dashed lane dividers.
for i, p in enumerate([-150000, -90000, -30000, 30000, 90000, 150000]):
    spawn_box("Avenue_NS_%02d" % i, p, 0, 10, 2600, 350000, 35, asphalt)
    spawn_box("Avenue_EW_%02d" % i, 0, p, 10, 350000, 2600, 35, asphalt)
    spawn_box("Sidewalk_NS_%02d" % i, p-1750, 0, 18, 900, 350000, 45, concrete)
    spawn_box("Sidewalk_EW_%02d" % i, 0, p-1750, 18, 350000, 900, 45, concrete)
for i, p in enumerate([-120000, -60000, 0, 60000, 120000]):
    spawn_box("Street_NS_%02d" % i, p, 0, 10, 1400, 340000, 32, asphalt)
    spawn_box("Street_EW_%02d" % i, 0, p, 10, 340000, 1400, 32, asphalt)
# Short lane dashes along main avenues.
for p in [-90000, -30000, 30000, 90000]:
    for y in range(-150000, 160000, 9500):
        spawn_box("Dash_NS_%d_%d" % (p,y), p, y, 31, 90, 3900, 8, marking)
    for x in range(-150000, 160000, 9500):
        spawn_box("Dash_EW_%d_%d" % (p,x), x, p, 31, 3900, 90, 8, marking)

# Downtown skyline with mixed heights and materials.
tower_points = [(-18000,-18000),(18000,-18000),(-18000,18000),(18000,18000),
 (0,-26000),(0,26000),(-26000,0),(26000,0),(-42000,-18000),(42000,18000),
 (-42000,18000),(42000,-18000),(-18000,42000),(18000,-42000)]
heights = [7800,11200,9200,14500,6500,12600,10400,15800,8400,11800,7200,13600,9700,6200]
for i, (x,y) in enumerate(tower_points):
    building("Downtown_Tower_%02d" % i, x, y, 8500, 7800, heights[i],
             facade_dark if i%2 else facade, glass, roof)

# Residential blocks with varied rooflines.
for district, cx, cy in [("West",-105000,0),("South",0,-105000),
                         ("Northeast",105000,65000),("Northwest",-105000,80000)]:
    for ix in range(4):
        for iy in range(4):
            x = int(cx + (ix-1.5)*19000)
            y = int(cy + (iy-1.5)*19000)
            h = 1800 + ((ix*7+iy*3)%5)*450
            mat = [facade, brick, facade_dark][(ix+iy)%3]
            building("Homes_%s_%02d_%02d" % (district,ix,iy),x,y,9000,7800,h,mat,glass,roof)

# Industrial/logistics zone.
for i in range(8):
    x = -145000 + (i%4)*23000
    y = 105000 + (i//4)*26000
    spawn_box("Warehouse_%02d" % i, x, y, 475, 17500, 12500, 950, facade_dark)
    spawn_box("Warehouse_Roof_%02d" % i, x, y, 990, 17800, 12800, 80, roof)

# Park and tree-lined promenades.
spawn_box("Riverside_Park", -78000, -35000, 8, 34000, 26000, 20, ground)
spawn_box("Park_Lake", -82000, -35000, 25, 7800, 4200, 35, water)
for i in range(22):
    tree("Park_Tree_%02d" % i, -93000+(i%6)*5700, -45000+(i//6)*5700, 0.8+(i%3)*0.12)
for i in range(14):
    tree("Boulevard_Tree_%02d" % i, -98000+i*14500, -70000, 0.75)

# Marina piers and waterfront buildings.
for i in range(8):
    spawn_box("Marina_Pier_%02d" % i, 101000+i*5200, -112000, 45, 180, 2800, 90, wood)
for i in range(6):
    building("Waterfront_%02d" % i, 95000+i*10500, -65000, 7200, 6200,
             2400+(i%3)*500, facade, glass, roof)

# Street furniture and warm street lighting.
for i, p in enumerate(range(-150000, 151000, 30000)):
    streetlight("Streetlight_%02d" % i, p, -2200)
    streetlight("Streetlight_EW_%02d" % i, -2200, p)

# River bridge decks and highway ring.
for i, x in enumerate([-90000,0,90000]):
    spawn_box("Bridge_Deck_%02d" % i, x, 137000, 700, 12500, 19000, 850, asphalt)
    spawn_box("Bridge_Railing_%02d" % i, x, 127500, 1180, 12600, 120, 80, metal)
for label, x, y, sx, sy in [
    ("Highway_North",0,177000,350000,5200),("Highway_South",0,-177000,350000,5200),
    ("Highway_West",-177000,0,5200,350000),("Highway_East",177000,0,5200,350000)]:
    spawn_box(label,x,y,24,sx,sy,45,asphalt)

# Sunset lighting, atmosphere and distance haze.
sun = unreal.EditorLevelLibrary.spawn_actor_from_class(
    unreal.DirectionalLight, unreal.Vector(0,0,45000), unreal.Rotator(-7,0,28))
if sun:
    sun.set_actor_label(PREFIX + "Sunset_Sun")
    comp = sun.get_component_by_class(unreal.DirectionalLightComponent)
    if comp:
        try:
            comp.set_editor_property("intensity", 18000.0)
            comp.set_editor_property("use_temperature", True)
            comp.set_editor_property("temperature", 4100.0)
            comp.set_editor_property("light_color", unreal.LinearColor(1.0,0.62,0.40,1.0))
        except Exception:
            pass
sky = unreal.EditorLevelLibrary.spawn_actor_from_class(
    unreal.SkyLight, unreal.Vector(0,0,30000), unreal.Rotator(0,0,0))
if sky:
    sky.set_actor_label(PREFIX + "Sunset_SkyLight")
    try:
        sky.get_component_by_class(unreal.SkyLightComponent).set_editor_property("intensity", 0.8)
    except Exception:
        pass
atmos = unreal.EditorLevelLibrary.spawn_actor_from_class(
    unreal.SkyAtmosphere, unreal.Vector(0,0,0), unreal.Rotator(0,0,0))
if atmos:
    atmos.set_actor_label(PREFIX + "SkyAtmosphere")
fog = unreal.EditorLevelLibrary.spawn_actor_from_class(
    unreal.ExponentialHeightFog, unreal.Vector(0,0,0), unreal.Rotator(0,0,0))
if fog:
    fog.set_actor_label(PREFIX + "Sunset_Haze")
    try:
        fc = fog.get_component_by_class(unreal.ExponentialHeightFogComponent)
        fc.set_editor_property("fog_density", 0.008)
        fc.set_editor_property("fog_height_falloff", 0.22)
    except Exception:
        pass

unreal.EditorLevelLibrary.save_current_level()
unreal.log("FRANKFURT LIFE: sunset visual pass generated. Save and inspect the level.")
