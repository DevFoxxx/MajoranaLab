#pragma once

#include <cmath>
#include <stdexcept>
#include <utility>

namespace majorana::cradle {

// Identical bobs, equal lengths, pivots spaced one diameter apart. For
// angles between -pi/2 and pi/2 the non-crossing condition is a <= b.
// Impacts are pairwise, with no modelling of finite contact duration.
struct Bob {
    double angle = 0, omega = 0;
    double length = 2, mass = 1;

    double speed() const { return std::abs(omega) * length; }
    double ke() const { return mass * speed() * speed() / 2; }
    double momentum() const { return mass * length * omega * std::cos(angle); }
    double energy(double g) const { return ke() + mass * g * length * (1 - std::cos(angle)); }
};

inline void advance(Bob& b, double g, double h) {
    if (!(b.length > 0 && b.mass > 0 && g > 0 && h >= 0) ||
        !std::isfinite(b.length + b.mass + b.angle + b.omega + g + h))
        throw std::domain_error("Invalid pendulum step");
    double half = g * h / (2 * b.length);
    b.omega -= half * std::sin(b.angle);
    b.angle += h * b.omega;
    b.omega -= half * std::sin(b.angle);
}

inline bool collide(Bob& a, Bob& b, double restitution) {
    if (!(a.length > 0 && a.mass > 0 && restitution >= 0 && restitution <= 1 &&
          a.length == b.length && a.mass == b.mass))
        throw std::domain_error("Expected identical bobs and restitution in [0,1]");
    if (a.angle < b.angle || (a.angle == b.angle && a.omega <= b.omega))
        return false;
    // Elastic impacts interchange the entire states of identical pendulums.
    // With losses, scale the relative velocity and post-impact separation.
    if (restitution == 1) {
        std::swap(a.angle, b.angle);
        std::swap(a.omega, b.omega);
    } else {
        const double correction = (1 + restitution) * (a.angle - b.angle) / 2;
        const double impulse = (1 + restitution) * (a.omega - b.omega) / 2;
        a.angle -= correction;
        b.angle += correction;
        a.omega -= impulse;
        b.omega += impulse;
    }
    return true;
}
} // namespace majorana::cradle
