# Wind system

- `include/frankfurt_life/WindSystem.hpp` provides a deterministic, spatially varying wind field.
- `shaders/VegetationWind.hlsl` bends foliage vertices using per-vertex stiffness and height masks.
- Wind samples expose speed/direction, gusts, turbulence, foliage sway, cloth flutter and particle drift.

Example:

```cpp
frankfurt_life::WindSystem wind;
wind.set_base_wind(240.0, 7.0); // direction and speed in m/s
wind.set_gust_strength(0.35);
wind.set_turbulence(0.25);
wind.update(delta_seconds);
const auto local_wind = wind.sample(player_x, player_y);
```

Integration still required: the renderer must upload wind constants, use compatible vertex layouts, and call the shader. Character cloth and hair need rigged meshes/animation integration; the current shader only deforms vegetation. No executable has been built or tested yet.
