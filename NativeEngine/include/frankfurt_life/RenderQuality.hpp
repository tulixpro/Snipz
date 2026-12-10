#pragma once

// Renderer-facing quality targets. These settings describe intended behavior;
// they do not create a graphics device or render a frame by themselves.

#include <cstdint>

namespace frankfurt_life {

enum class GraphicsPreset : std::uint8_t { Low, Medium, High, Ultra };

struct ShadowSettings {
    bool enabled{true};
    std::uint32_t cascade_count{4};
    std::uint32_t shadow_map_resolution{2048};
    double max_shadow_distance_m{250.0};
    double depth_bias{0.0015};
    double normal_bias{0.02};
    bool contact_shadows{true};
    bool soft_pcf{true};
};

struct CharacterRenderSettings {
    bool physically_based_skin{true};
    bool subsurface_scattering{true};
    bool eye_cornea_layer{true};
    bool strand_or_groom_hair{true};
    bool hair_anisotropic_highlights{true};
    bool hair_alpha_dither{true};
    bool cloth_normal_maps{true};
    bool cloth_roughness_maps{true};
    bool facial_morph_targets{true};
    bool level_of_detail_for_hair{true};
    double near_hair_detail_distance_m{8.0};
};

struct RenderQualitySettings {
    GraphicsPreset preset{GraphicsPreset::High};
    ShadowSettings shadows{};
    CharacterRenderSettings characters{};
    bool physically_based_materials{true};
    bool image_based_lighting{true};
    bool temporal_anti_aliasing{true};
    bool ambient_occlusion{true};
    bool screen_space_reflections{true};
    bool volumetric_fog{true};
    bool volumetric_clouds{true};
    bool dynamic_resolution{true};
    std::uint32_t target_frame_rate{60};
};

// Conservative presets intended as starting points for later GPU profiling.
inline RenderQualitySettings make_render_settings(GraphicsPreset preset) {
    RenderQualitySettings s;
    s.preset = preset;
    switch (preset) {
    case GraphicsPreset::Low:
        s.shadows.shadow_map_resolution = 1024;
        s.shadows.cascade_count = 2;
        s.shadows.max_shadow_distance_m = 80.0;
        s.characters.subsurface_scattering = false;
        s.characters.level_of_detail_for_hair = true;
        s.screen_space_reflections = false;
        s.volumetric_clouds = false;
        s.volumetric_fog = false;
        break;
    case GraphicsPreset::Medium:
        s.shadows.shadow_map_resolution = 2048;
        s.shadows.cascade_count = 3;
        s.shadows.max_shadow_distance_m = 140.0;
        s.screen_space_reflections = false;
        s.volumetric_clouds = false;
        break;
    case GraphicsPreset::High:
        s.shadows.shadow_map_resolution = 2048;
        s.shadows.cascade_count = 4;
        s.shadows.max_shadow_distance_m = 250.0;
        break;
    case GraphicsPreset::Ultra:
        s.shadows.shadow_map_resolution = 4096;
        s.shadows.cascade_count = 4;
        s.shadows.max_shadow_distance_m = 400.0;
        break;
    }
    return s;
}

} // namespace frankfurt_life
