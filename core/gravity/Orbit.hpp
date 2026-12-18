#pragma once
#include "../math/Vector2.hpp"
#include <cmath>
#include <numbers>
#include <stdexcept>
#include <vector>

namespace majorana::gravity {
inline constexpr double G = 6.67430e-11; // m^3 kg^-1 s^-2
struct Body {
    double mass;
    Vec2 position, velocity;
};

inline double positive(double x) {
    if (!(x > 0 && std::isfinite(x)))
        throw std::domain_error(
            "Expected finite positive gravitational parameter, distance or mass");
    return x;
}
inline void validate(const Body& b) {
    positive(b.mass);
    if (!std::isfinite(b.position.x) || !std::isfinite(b.position.y) ||
        !std::isfinite(b.velocity.x) || !std::isfinite(b.velocity.y))
        throw std::domain_error("Non-finite body coordinates");
}
// mu = G (M + m) for relative two-body motion.
inline double circularSpeed(double mu, double radius) {
    return std::sqrt(positive(mu) / positive(radius));
}
inline double escapeSpeed(double mu, double radius) {
    return std::sqrt(2.) * circularSpeed(mu, radius);
}
inline double period(double mu, double a) {
    return 2 * std::numbers::pi * a / circularSpeed(mu, a);
}
inline double visViva(double mu, double radius, double a) {
    double v2 = positive(mu) * (2 / positive(radius) - 1 / positive(a));
    if (v2 < 0)
        throw std::domain_error("Radius outside ellipse");
    return std::sqrt(v2);
}

// Reference orbit for prograde motion starting at periapsis on the positive x axis.
// Solve E - e sin(E) = M on a monotone branch by bisection. The result is a
// relative position, not either body's position about the centre of mass.
inline Vec2 keplerPosition(double mu, double a, double e, double t) {
    if (!(e >= 0 && e < 1 && std::isfinite(t)))
        throw std::domain_error("Expected 0 <= eccentricity < 1 and finite time");
    constexpr double pi = std::numbers::pi;
    const double cycle = positive(period(mu, a));
    const double mean = 2 * pi * (std::remainder(t, cycle) / cycle);
    double lo = -pi, hi = pi;
    for (int i = 0; i < 56; ++i) {
        double angle = (lo + hi) / 2;
        if (angle - e * std::sin(angle) < mean)
            lo = angle;
        else
            hi = angle;
    }
    const double angle = (lo + hi) / 2;
    return {a * (std::cos(angle) - e), a * std::sqrt(1 - e * e) * std::sin(angle)};
}

inline Vec2 force(const Body& a, const Body& b, double g = G) {
    auto r = b.position - a.position;
    double d = positive(r.magnitude());
    return r * (positive(g) * positive(a.mass) * positive(b.mass) / (d * d * d));
}
inline double energy(const std::vector<Body>& bodies, double g = G) {
    positive(g);
    double e = 0;
    for (size_t i = 0; i < bodies.size(); ++i) {
        const auto& b = bodies[i];
        validate(b);
        e += 0.5 * b.mass * b.velocity.magnitudeSquared();
        for (size_t j = 0; j < i; ++j)
            e -= g * b.mass * bodies[j].mass / positive(b.position.distanceTo(bodies[j].position));
    }
    return e;
}
inline double angularMomentum(const std::vector<Body>& bodies) {
    double momentum = 0;
    for (const auto& b : bodies) {
        validate(b);
        momentum += b.mass * b.position.cross(b.velocity);
    }
    return momentum;
}
// Kick-drift-kick velocity Verlet. Each pair exchanges equal and opposite impulses.
// Commit the step only after both force evaluations succeeded.
inline void step(std::vector<Body>& bodies, double dt, double g = G) {
    positive(g);
    positive(dt);
    auto next = bodies;
    auto kick = [&] {
        for (size_t i = 0; i < next.size(); ++i) {
            auto& a = next[i];
            validate(a);
            for (size_t j = 0; j < i; ++j) {
                auto& b = next[j];
                auto impulse = force(a, b, g) * (dt / 2);
                a.velocity += impulse / a.mass;
                b.velocity -= impulse / b.mass;
            }
        }
    };
    kick();
    for (auto& b : next)
        b.position += b.velocity * dt;
    kick();
    for (const auto& b : next)
        validate(b);
    bodies.swap(next);
}
} // namespace majorana::gravity
