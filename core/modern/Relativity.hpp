#pragma once
#include "../electromagnetism/Fields.hpp"
#include <cmath>
#include <stdexcept>

namespace majorana::modern {
using em::c;
inline constexpr double electronMass = 9.1093837139e-31; // kg, CODATA 2022
inline constexpr double electronVolt = em::elementaryCharge;  // J
inline constexpr double planck = 6.62607015e-34;         // J s

namespace detail {
inline void positive(double value) {
    if (!(std::isfinite(value) && value > 0))
        throw std::domain_error("Expected a positive finite physical quantity");
}
} // namespace detail

struct Event {
    double time;     // s
    double position; // m
};

// Inertial motion along x, signed velocity in m/s.
inline double lorentzFactor(double velocity) {
    if (!(std::abs(velocity) < c))
        throw std::domain_error("A massive observer must move slower than light");
    double beta = velocity / c;
    return 1 / std::sqrt((1 - beta) * (1 + beta));
}

// Coordinates in S' whose origin moves with +velocity in S. Origins coincide at t=0.
inline Event boost(Event event, double velocity) {
    if (!std::isfinite(event.time) || !std::isfinite(event.position))
        throw std::domain_error("Invalid event coordinates");
    const double gamma = lorentzFactor(velocity);
    return {gamma * (event.time - velocity * event.position / (c * c)),
            gamma * (event.position - velocity * event.time)};
}

struct Motion {
    double momentum; // kg m/s
    double kinetic;  // J
    double total;    // J
};

inline Motion motion(double mass, double velocity) {
    detail::positive(mass);
    const double gamma = lorentzFactor(velocity);
    const double p = gamma * mass * velocity;
    // Rationalize gamma - 1 to avoid cancellation at laboratory speeds.
    return {p, p * velocity * gamma / (gamma + 1), gamma * mass * c * c};
}
} // namespace majorana::modern
