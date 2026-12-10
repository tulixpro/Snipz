#pragma once

// FRANKFURT LIFE - arcade-realistic vehicle damage state.
// Damage is a visual/gameplay simulation, not a real vehicle engineering model.

#include <algorithm>
#include <array>
#include <cmath>
#include <cstdint>

namespace frankfurt_life {

enum class VehicleZone : std::uint8_t {
    Front, Rear, LeftSide, RightSide, Roof, Underbody, Count
};

struct DamageZone {
    double deformation{};       // 0..1, drives mesh morphs
    double paint_damage{};      // 0..1, drives scratches/material masks
    double mechanical_damage{}; // 0..1, drives handling/performance
};

struct GlassPane {
    double integrity{1.0};      // 1 intact, 0 broken
    bool broken{};
    std::uint16_t shard_seed{};
};

struct VehicleDamageState {
    std::array<DamageZone, static_cast<std::size_t>(VehicleZone::Count)> zones{};
    std::array<GlassPane, 8> glass{}; // windshield, rear, side windows, lights
    double engine_health{1.0};
    double tire_health{1.0};
    double steering_health{1.0};
    double dirt_amount{};
    std::uint32_t collision_count{};
};

class VehicleDamage {
public:
    const VehicleDamageState& state() const { return state_; }

    // impact_energy is an abstract 0..1 gameplay value supplied by collision code.
    void apply_impact(VehicleZone zone, double impact_energy, std::uint32_t seed) {
        const double energy = std::clamp(impact_energy, 0.0, 1.0);
        if (energy < 0.025) return;
        auto& part = state_.zones[static_cast<std::size_t>(zone)];
        part.deformation = clamp_add(part.deformation, energy * 0.62);
        part.paint_damage = clamp_add(part.paint_damage, energy * 0.85);
        part.mechanical_damage = clamp_add(part.mechanical_damage, energy * 0.24);
        state_.collision_count++;

        if (zone == VehicleZone::Front) {
            state_.engine_health = clamp_sub(state_.engine_health, energy * 0.18);
            state_.steering_health = clamp_sub(state_.steering_health, energy * 0.05);
        }
        if (zone == VehicleZone::LeftSide || zone == VehicleZone::RightSide) {
            state_.steering_health = clamp_sub(state_.steering_health, energy * 0.08);
        }
        if (zone == VehicleZone::Underbody) {
            state_.tire_health = clamp_sub(state_.tire_health, energy * 0.10);
        }

        // A sufficiently strong collision can crack nearby glazing.
        const std::size_t first = zone == VehicleZone::Rear ? 1 : 0;
        const std::size_t last = zone == VehicleZone::Rear ? 2 : 6;
        if (energy > 0.22) {
            for (std::size_t i = first; i < last; ++i) {
                crack_glass(i, energy * 0.8, seed + static_cast<std::uint32_t>(i * 31));
            }
        }
    }

    void crack_glass(std::size_t pane, double force, std::uint32_t seed) {
        if (pane >= state_.glass.size()) return;
        auto& glass = state_.glass[pane];
        if (glass.broken) return;
        glass.integrity = clamp_sub(glass.integrity, std::clamp(force, 0.0, 1.0));
        if (glass.integrity <= 0.05) {
            glass.integrity = 0.0;
            glass.broken = true;
            glass.shard_seed = static_cast<std::uint16_t>(seed & 0xffffu);
        }
    }

    void add_dirt(double amount) {
        state_.dirt_amount = clamp_add(state_.dirt_amount, amount);
    }

    // Renderer/gameplay can use this to reduce acceleration and steering response.
    double engine_output() const { return 0.35 + 0.65 * state_.engine_health; }
    double steering_response() const { return 0.45 + 0.55 * state_.steering_health; }
    double tire_grip() const { return 0.35 + 0.65 * state_.tire_health; }

private:
    static double clamp_add(double value, double amount) {
        return std::clamp(value + amount, 0.0, 1.0);
    }
    static double clamp_sub(double value, double amount) {
        return std::clamp(value - amount, 0.0, 1.0);
    }
    VehicleDamageState state_{};
};

} // namespace frankfurt_life
