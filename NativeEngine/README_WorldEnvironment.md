# Native world environment module

File: `include/frankfurt_life/WorldEnvironment.hpp`

This is the first engine-independent C++20 runtime module for FRANKFURT LIFE. It implements a deterministic in-game clock, an approximate sun path for Frankfurt (50.1109° N), seasonal labels, blended weather targets, persistent surface wetness, snow accumulation/melt, and renderer-facing environment values.

## Basic use

```cpp
#include <frankfurt_life/WorldEnvironment.hpp>

frankfurt_life::WorldEnvironment environment;
environment.set_clock(172, 16.0); // day 172, 16:00
environment.set_time_scale(60.0); // one game minute per real second

frankfurt_life::WeatherState rain;
rain.type = frankfurt_life::Weather::Rain;
rain.cloud_cover = 0.9;
rain.precipitation = 0.7;
rain.fog = 0.15;
rain.wind_mps = 7.0;
rain.temperature_c = 12.0;
environment.set_weather_target(rain, 600.0); // blend over roughly 10 minutes

// Each frame:
environment.update(delta_seconds);
const auto state = environment.sample();
// Feed state.sun_direction, sun_intensity, ambient_intensity, cloud_cover,
// rain_intensity, fog_density, wetness and snow_cover to the renderer.
```

## Important integration notes

- The default clock runs at 60 in-game seconds per real second (a 24-minute game day). Set the scale to 0 for a paused clock.
- Weather is currently set by gameplay code or a future live-weather adapter. No online weather provider is connected yet.
- `sample()` provides simulation values only. A renderer still needs to implement the sky, physically based materials, shadows, rain particles, snow particles, reflections, puddle shaders, road spray, lightning visuals and audio.
- The sun model is an approximation suitable for a first playable prototype, not a navigation-grade astronomical ephemeris.
- The module is not yet wired into a built game executable and has not been compiled in this repository environment.
