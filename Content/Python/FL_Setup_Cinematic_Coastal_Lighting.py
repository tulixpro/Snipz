# FRANKFURT LIFE - Unreal Engine 5.8 coastal lighting rig
# Run inside the Unreal Editor: Tools > Execute Python Script.
import unreal

def set_if_supported(obj, name, value):
    try:
        obj.set_editor_property(name, value)
        return True
    except Exception as exc:
        unreal.log_warning("FRANKFURT LIFE: property %s skipped (%s)" % (name, exc))
        return False

def find_actor(label):
    for actor in unreal.EditorLevelLibrary.get_all_level_actors():
        if actor.get_actor_label() == label:
            return actor
    return None

def spawn_or_get(actor_class, label, location, rotation):
    actor = find_actor(label)
    if actor:
        return actor
    actor = unreal.EditorLevelLibrary.spawn_actor_from_class(
        actor_class, location, rotation
    )
    if actor:
        actor.set_actor_label(label)
    return actor

# Physically based sun: intensity is expressed in lux for directional lights.
sun = spawn_or_get(
    unreal.DirectionalLight,
    "FL_Sun_Directional",
    unreal.Vector(0, 0, 1000),
    unreal.Rotator(-35, 25, 0)
)
if sun:
    comp = sun.get_component_by_class(unreal.DirectionalLightComponent)
    if comp:
        set_if_supported(comp, "intensity", 100000.0)
        set_if_supported(comp, "use_temperature", True)
        set_if_supported(comp, "temperature", 5600.0)
        set_if_supported(comp, "atmosphere_sun_light", True)
        set_if_supported(comp, "atmosphere_sun_light_index", 0)
        set_if_supported(comp, "cast_shadows", True)
        set_if_supported(comp, "source_angle", 0.5357)

sky = spawn_or_get(
    unreal.SkyLight,
    "FL_SkyLight_RealTime",
    unreal.Vector(0, 0, 500),
    unreal.Rotator(0, 0, 0)
)
if sky:
    comp = sky.get_component_by_class(unreal.SkyLightComponent)
    if comp:
        set_if_supported(comp, "mobility", unreal.ComponentMobility.MOVABLE)
        set_if_supported(comp, "real_time_capture", True)
        set_if_supported(comp, "lower_hemisphere_is_solid_color", True)

atmosphere = spawn_or_get(
    unreal.SkyAtmosphere,
    "FL_SkyAtmosphere",
    unreal.Vector(0, 0, 0),
    unreal.Rotator(0, 0, 0)
)

clouds = spawn_or_get(
    unreal.VolumetricCloud,
    "FL_VolumetricClouds",
    unreal.Vector(0, 0, 0),
    unreal.Rotator(0, 0, 0)
)
if clouds:
    comp = clouds.get_component_by_class(unreal.VolumetricCloudComponent)
    if comp:
        set_if_supported(comp, "layer_bottom_altitude", 3.0)
        set_if_supported(comp, "layer_height", 8.0)
        set_if_supported(comp, "tracing_start_max_distance", 100000.0)

fog = spawn_or_get(
    unreal.ExponentialHeightFog,
    "FL_ExponentialHeightFog",
    unreal.Vector(0, 0, 0),
    unreal.Rotator(0, 0, 0)
)
if fog:
    comp = fog.get_component_by_class(unreal.ExponentialHeightFogComponent)
    if comp:
        set_if_supported(comp, "fog_density", 0.012)
        set_if_supported(comp, "fog_height_falloff", 0.22)
        set_if_supported(comp, "volumetric_fog", True)
        set_if_supported(comp, "volumetric_fog_scattering_distribution", 0.2)
        set_if_supported(comp, "volumetric_fog_albedo", unreal.LinearColor(0.82, 0.88, 0.95, 1.0))

post = spawn_or_get(
    unreal.PostProcessVolume,
    "FL_PostProcess_Unbound",
    unreal.Vector(0, 0, 0),
    unreal.Rotator(0, 0, 0)
)
if post:
    set_if_supported(post, "unbound", True)
    set_if_supported(post, "priority", 10.0)
    set_if_supported(post, "blend_weight", 1.0)

unreal.EditorLevelLibrary.save_current_level()
unreal.log("FRANKFURT LIFE: UE5 coastal lighting actors created/updated. Review exposure and cloud material in the level.")
