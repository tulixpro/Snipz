#pragma once

// FRANKFURT LIFE - deterministic world clock, sun cycle and weather blending.
// C++20, no engine dependency. Renderer consumes the returned environment state.

#include <algorithm>
#include <cmath>
#include <cstdint>

namespace frankfurt_life {

constexpr double pi = 3.14159265358979323846;
constexpr double deg_to_rad(double value) { return value * pi / 180.0; }
constexpr double clamp01(double value) { return std::clamp(value, 0.0, 1.0); }
constexpr double smoothstep(double a, double b, double x) {
    const double t = clamp01((x - a) / (b - a));
    return t * t * (3.0 - 2.0 * t);
}

struct Vec3 {
    double x{}, y{}, z{};
};

enum class Season : std::uint8_t { Spring, Summer, Autumn, Winter };
enum class Weather : std::uint8_t {
    Clear, Cloudy, Drizzle, Rain, HeavyRain, Fog, Snow, Sleet, Thunderstorm
};

struct WeatherState {
    Weather type{Weather::Clear};
    double cloud_cover{};       // 0..1
    double precipitation{};    // 0..1
    double fog{};               // 0..1
    double wind_mps{2.0};
    double temperature_c{15.0};
};

struct EnvironmentState {
    int day_of_year{172};
    double local_hour{12.0};
    Season season{Season::Summer};
    Vec3 sun_direction{};       // normalized direction from world toward sun
    double daylight{};          // 0..1
    double sun_intensity{};     // renderer-defined scale
    double ambient_intensity{}; // renderer-defined scale
    double star_visibility{};   // 0..1
    double cloud_cover{};
    double rain_intensity{};
    double snow_intensity{};
    double fog_density{};
    double wetness{};           // persistent surface wetness, 0..1
    double snow_cover{};        // persistent ground cover, 0..1
    double wind_mps{};
    double temperature_c{};
    double lightning_flash{};   // brief renderer trigger, deterministic from time
};

class WorldEnvironment {
public:
    void set_clock(int day_of_year, double local_hour) {
        day_ = std::clamp(day_of_year, 1, 365);
        hour_ = std::fmod(std::max(0.0, local_hour), 24.0);
    }

    void set_time_scale(double game_seconds_per_real_second) {
        time_scale_ = std::clamp(game_seconds_per_real_second, 0.0, 3600.0);
    }

    void set_weather_target(const WeatherState& target, double transition_seconds = 900.0) {
        target_ = target;
        target_.cloud_cover = clamp01(target_.cloud_cover);
        target_.precipitation = clamp01(target_.precipitation);
        target_.fog = clamp01(target_.fog);
        transition_seconds_ = std::max(1.0, transition_seconds);
    }

    // Advance the simulated world. Call with frame delta in seconds.
    void update(double delta_seconds) {
        const double dt = std::clamp(delta_seconds, 0.0, 1.0);
        // Advance the simulated local clock automatically. time_scale_ is game-seconds per real second.
        hour_ += dt * time_scale_ / 3600.0;
        while (hour_ >= 24.0) { hour_ -= 24.0; day_ = (day_ % 365) + 1; }
        const double blend = 1.0 - std::exp(-dt / transition_seconds_);
        current_.cloud_cover += (target_.cloud_cover - current_.cloud_cover) * blend;
        current_.precipitation += (target_.precipitation - current_.precipitation) * blend;
        current_.fog += (target_.fog - current_.fog) * blend;
        current_.wind_mps += (target_.wind_mps - current_.wind_mps) * blend;
        current_.temperature_c += (target_.temperature_c - current_.temperature_c) * blend;
        current_.type = target_.type;

        // Surface response: rain wets roads; dry weather slowly evaporates water.
        const double rain = current_.precipitation *
            ((current_.type == Weather::Snow) ? 0.0 : 1.0);
        wetness_ = clamp01(wetness_ + rain * dt * 0.00020 - (1.0 - rain) * dt * 0.000025);

        // Snow builds up only in sufficiently cold conditions and melts gradually otherwise.
        const bool snowing = current_.type == Weather::Snow || current_.type == Weather::Sleet;
        const double snow_gain = (snowing && current_.temperature_c <= 1.5)
            ? current_.precipitation * dt * 0.00010 : 0.0;
        const double melt = (current_.temperature_c > 1.5)
            ? (current_.temperature_c - 1.5) * dt * 0.000006 : 0.0;
        snow_cover_ = clamp01(snow_cover_ + snow_gain - melt);
    }

    EnvironmentState sample() const {
        EnvironmentState out;
        out.day_of_year = day_;
        out.local_hour = hour_;
        out.season = season_for_day(day_);

        // Approximate solar declination and hour angle for Frankfurt latitude.
        constexpr double latitude = 50.1109;
        const double declination = deg_to_rad(23.44) *
            std::sin(2.0 * pi * (284.0 + day_) / 365.0);
        const double hour_angle = deg_to_rad(15.0 * (hour_ - 12.0));
        const double lat = deg_to_rad(latitude);

        const double sin_altitude = std::sin(lat) * std::sin(declination) +
            std::cos(lat) * std::cos(declination) * std::cos(hour_angle);
        const double altitude = std::asin(std::clamp(sin_altitude, -1.0, 1.0));
        const double cos_altitude = std::max(0.0001, std::cos(altitude));
        const double east = -std::cos(declination) * std::sin(hour_angle);
        const double north = std::cos(lat) * std::sin(declination) -
            std::sin(lat) * std::cos(declination) * std::cos(hour_angle);
        out.sun_direction = { east / cos_altitude, north / cos_altitude,
                              std::max(0.0, std::sin(altitude)) };
        out.daylight = smoothstep(deg_to_rad(-6.0), deg_to_rad(8.0), altitude);

        // Renderer-facing values; actual exposure, shadows and sky colors belong to renderer.
        const double cloud_dimming = 1.0 - 0.62 * current_.cloud_cover;
        out.sun_intensity = out.daylight * cloud_dimming;
        out.ambient_intensity = 0.035 + 0.42 * out.daylight +
            0.10 * current_.cloud_cover * out.daylight;
        out.star_visibility = (1.0 - smoothstep(0.0, 0.18, out.daylight)) *
                              (1.0 - current_.cloud_cover * 0.85);
        out.cloud_cover = current_.cloud_cover;
        out.rain_intensity = (current_.type == Weather::Snow) ? 0.0 : current_.precipitation;
        out.snow_intensity = (current_.type == Weather::Snow) ? current_.precipitation : 0.0;
        out.fog_density = current_.fog;
        out.wetness = wetness_;
        out.snow_cover = snow_cover_;
        out.wind_mps = current_.wind_mps;
        out.temperature_c = current_.temperature_c;
        out.lightning_flash = lightning_value();
        return out;
    }

    double simulated_hour() const { return hour_; }
    int simulated_day() const { return day_; }

private:
    static Season season_for_day(int day) {
        if (day < 80 || day >= 355) return Season::Winter;
        if (day < 172) return Season::Spring;
        if (day < 266) return Season::Summer;
        return Season::Autumn;
    }

    double lightning_value() const {
        if (current_.type != Weather::Thunderstorm) return 0.0;
        // Repeatable flash pulses so replays and saved games remain deterministic.
        const double phase = std::fmod(hour_ * 3600.0 + day_ * 7919.0, 97.0);
        return (phase < 0.18) ? 1.0 : 0.0;
    }

    int day_{172};
    double hour_{12.0};
    double transition_seconds_{900.0};
    double time_scale_{60.0}; // default: one in-game minute per real second
    WeatherState current_{};
    WeatherState target_{};
    double wetness_{};
    double snow_cover_{};
};

} // namespace frankfurt_life
