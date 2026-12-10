#pragma once

// FRANKFURT LIFE - fictional police career and pursuit mission framework.
// Focuses on dispatch, patrol, driving, dialogue, evidence and safe resolution.

#include <algorithm>
#include <cstdint>
#include <string>

namespace frankfurt_life {

enum class PoliceDuty : std::uint8_t {
    OffDuty, Patrol, Responding, Pursuit, SceneControl, Completed
};

enum class IncidentType : std::uint8_t {
    TrafficReport, StolenVehicleReport, MissingPerson, RoadHazard, PublicDisturbance
};

struct DispatchCall {
    IncidentType type{IncidentType::TrafficReport};
    std::string district{"Innenstadt"};
    std::string description{"Verkehrsmeldung"};
    int priority{1};
    bool active{};
};

struct PoliceMissionState {
    PoliceDuty duty{PoliceDuty::OffDuty};
    DispatchCall call{};
    double pursuit_pressure{}; // abstract game tension, not real tactics
    double objective_progress{};
    int reputation{};
    int resolved_calls{};
    bool warning_given{};
    bool safely_resolved{};
};

class PoliceCareer {
public:
    const PoliceMissionState& state() const { return state_; }

    void start_shift() {
        state_.duty = PoliceDuty::Patrol;
        state_.call.active = false;
        state_.objective_progress = 0.0;
    }

    void end_shift() {
        state_.duty = PoliceDuty::OffDuty;
        state_.call.active = false;
        state_.pursuit_pressure = 0.0;
    }

    void receive_call(const DispatchCall& call) {
        if (state_.duty == PoliceDuty::OffDuty) return;
        state_.call = call;
        state_.call.active = true;
        state_.duty = PoliceDuty::Responding;
        state_.objective_progress = 0.0;
    }

    void begin_driving_sequence() {
        if (state_.duty == PoliceDuty::Responding)
            state_.duty = PoliceDuty::Pursuit;
    }

    void update(double dt, double driving_quality, bool player_is_near_scene) {
        dt = std::clamp(dt, 0.0, 0.25);
        if (state_.duty == PoliceDuty::Pursuit) {
            const double quality = std::clamp(driving_quality, 0.0, 1.0);
            state_.pursuit_pressure = std::clamp(
                state_.pursuit_pressure + (0.25 - quality * 0.30) * dt, 0.0, 1.0);
            if (player_is_near_scene)
                state_.objective_progress = std::min(1.0, state_.objective_progress + dt * 0.08);
        }
        if (state_.duty == PoliceDuty::SceneControl && player_is_near_scene)
            state_.objective_progress = std::min(1.0, state_.objective_progress + dt * 0.12);
    }

    void issueInGameWarning() { state_.warning_given = true; }

    // Abstract, non-graphic mission resolution: dialogue, surrender, report,
    // safe stop or escape into a scripted story branch.
    void resolve_safely(bool successful) {
        if (!state_.call.active) return;
        state_.safely_resolved = successful;
        state_.reputation += successful ? 10 : 2;
        state_.resolved_calls++;
        state_.call.active = false;
        state_.duty = PoliceDuty::Completed;
        state_.pursuit_pressure = 0.0;
        state_.objective_progress = 1.0;
    }

private:
    PoliceMissionState state_{};
};

} // namespace frankfurt_life
