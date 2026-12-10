# FRANKFURT LIFE — editor-only starter lighting rig
# Unreal Engine 5.8.x. Run only in a backed-up test map from Tools > Execute Python Script.
# Creates a basic sun/sky/atmosphere/fog/post-process foundation.
# It does NOT create photorealistic art or runtime gameplay.

import unreal

PREFIX = "FL_LightRig_"

def remove_old_rig():
    for actor in unreal.EditorLevelLibrary.get_all_level_actors():
        if actor and actor.get_actor_label().startswith(PREFIX):
            unreal.EditorLevelLibrary.destroy_actor(actor)

def spawn_actor(cls, label, location=unreal.Vector(0, 0, 0), rotation=unreal.Rotator(0, 0, 0)):
    actor = unreal.EditorLevelLibrary.spawn_actor_from_class(cls, location, rotation)
    if not actor:
        unreal.log_error("FRANKFURT LIFE: could not spawn " + label)
        return None
    actor.set_actor_label(PREFIX + label)
    return actor

def set_if_supported(obj, prop, value):
    try:
        obj.set_editor_property(prop, value)
        return True
    except Exception as exc:
        unreal.log_warning("FRANKFURT LIFE: skipped property %s (%s)" % (prop, str(exc)))
        return False

def build():
    required = [
        getattr(unreal, "DirectionalLight", None),
        getattr(unreal, "SkyLight", None),
        getattr(unreal, "SkyAtmosphere", None),
        getattr(unreal, "ExponentialHeightFog", None),
        getattr(unreal, "PostProcessVolume", None),
    ]
    if any(cls is None for cls in required):
        unreal.log_error("FRANKFURT LIFE: required lighting actor class unavailable; nothing changed.")
        return

    remove_old_rig()

    sun = spawn_actor(unreal.DirectionalLight, "Sun",
                      unreal.Vector(0, 0, 12000), unreal.Rotator(-38, -35, 0))
    if sun:
        light = sun.get_editor_property("light_component")
        set_if_supported(light, "intensity", 100000.0)
        set_if_supported(light, "use_temperature", True)
        set_if_supported(light, "temperature", 5600.0)

    sky = spawn_actor(unreal.SkyLight, "Sky")
    if sky:
        component = sky.get_editor_property("light_component")
        set_if_supported(component, "intensity", 1.0)
        set_if_supported(component, "real_time_capture", True)

    spawn_actor(unreal.SkyAtmosphere, "Atmosphere")

    fog = spawn_actor(unreal.ExponentialHeightFog, "DistanceFog")
    if fog:
        component = fog.get_editor_property("component")
        set_if_supported(component, "fog_density", 0.008)
        set_if_supported(component, "fog_height_falloff", 0.2)
        set_if_supported(component, "volumetric_fog", True)

    pp = spawn_actor(unreal.PostProcessVolume, "GlobalPostProcess")
    if pp:
        set_if_supported(pp, "unbound", True)
        set_if_supported(pp, "priority", 1.0)

    unreal.log("FRANKFURT LIFE: starter lighting rig created. Review exposure, sun angle, fog and performance in-editor.")

build()
