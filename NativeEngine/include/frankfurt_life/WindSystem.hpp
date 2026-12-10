#pragma once

// FRANKFURT LIFE - deterministic environmental wind field.
// Engine-independent C++20. Feed the returned values to vegetation, cloth,
// hair secondary motion, particles, flags, rain and water rendering.

#include <algorithm>
#include <cmath>
#include <cstdint>

namespace frankfurt_life {

struct WindVector {
    double x_mps{};
    double y_mps{};
    double z_mps{};
};

struct WindSample {
    WindVector direction_and_speed{};
    double gust_factor{1.0};       // 1 = mean wind, >1 = gust
    double turbulence{};           // 0..1
    double vegetation_sway{};      // normalized animation driver
    double cloth_flutter{};        // normalized animation driver
    double particle_drift_x{};
    double particle_drift_y{};
};

class WindSystem {
public:
    void set_base_wind(double direction_degrees, double speed_mps) {
        target_direction_ = direction_degrees;
        target_speed_ = std::clamp(speed_mps, 0.0, 60.0);
    }

    void set_gust_strength(double strength) {
        gust_strength_ = std::clamp(strength, 0.0, 1.0);
    }

    void set_turbulence(double amount) {
        turbulence_ = std::clamp(amount, 0.0, 1.0);
    }

    void set_time(double world_seconds) {
        world_time_ = std::max(0.0, world_seconds);
    }

    void update(double delta_seconds) {
        const double dt = std::clamp(delta_seconds, 0.0, 1.0);
        const double blend = 1.0 - std::exp(-dt / 12.0);
        // Interpolate direction along the shortest angular path.
        double difference = std::fmod(target_direction_ - direction_ + 540.0, 360.0) - 180.0;
        direction_ = std::fmod(direction_ + difference * blend + 360.0, 360.0);
        speed_ += (target_speed_ - speed_) * blend;
        world_time_ += dt;
    }

    WindSample sample(double world_x_m, double world_y_m) const {
        constexpr double pi = 3.14159265358979323846;
        const double local_phase = world_time_ * 0.73 +
            world_x_m * 0.0017 + world_y_m * 0.0023;
        const double slow_gust = 0.5 + 0.5 * std::sin(world_time_ * 0.19 + world_x_m * 0.0004);
        const double fast_gust = std::sin(local_phase * 2.7) * 0.12;
        const double gust = 1.0 + gust_strength_ * (slow_gust * 0.45 + fast_gust);
        const double radians = direction_ * pi / 180.0;
        const double effective_speed = std::max(0.0, speed_ * gust);

        WindSample out;
        out.direction_and_speed.x_mps = std::cos(radians) * effective_speed;
        out.direction_and_speed.y_mps = std::sin(radians) * effective_speed;
        out.gust_factor = gust;
        out.turbulence = std::clamp(turbulence_ * (0.65 + 0.35 * std::sin(local_phase)), 0.0, 1.0);
        out.vegetation_sway = std::clamp(effective_speed / 18.0, 0.0, 1.0);
        out.cloth_flutter = std::clamp(effective_speed / 24.0 + out.turbulence * 0.2, 0.0, 1.0);
        out.particle_drift_x = out.direction_and_speed.x_mps * 0.08;
        out.particle_drift_y = out.direction_and_speed.y_mps * 0.08;
        return out;
    }

private:
    double direction_{240.0};
    double target_direction_{240.0};
    double speed_{2.0};
    double target_speed_{2.0};
    double gust_strength_{0.25};
    double turbulence_{0.2};
    double world_time_{};
};

} // namespace frankfurt_life
