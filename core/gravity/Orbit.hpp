#pragma once
#include "../math/Vector2.hpp"
#include <cmath>
#include <numbers>
#include <stdexcept>
#include <vector>

namespace majorana::gravity {
inline constexpr double G = 6.67430e-11; // SI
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
inline Vec2 force(const Body &a, const Body &b, double g = G) {
    auto r = b.position - a.position;
    double d = positive(r.magnitude());
    return r * (positive(g) * positive(a.mass) * positive(b.mass) / (d * d * d));
}
inline double energy(const std::vector<Body> &bodies, double g = G) {
    double e = 0;
    for (size_t i = 0; i < bodies.size(); ++i) {
        auto &b = bodies[i];
        e += 0.5 * positive(b.mass) * b.velocity.magnitudeSquared();
        for (size_t j = 0; j < i; ++j)
            e -= positive(g) * b.mass * bodies[j].mass /
                 positive(b.position.distanceTo(bodies[j].position));
    }
    return e;
}
// Kick-drift-kick velocity Verlet. Each pair exchanges equal and opposite impulses.
inline void step(std::vector<Body> &bodies, double dt, double g = G) {
    positive(g);
    positive(dt);
    auto next = bodies;
    auto kick = [&] {
        for (size_t i = 0; i < next.size(); ++i) {
            auto &a = next[i];
            positive(a.mass);
            for (size_t j = 0; j < i; ++j) {
                auto &b = next[j];
                auto impulse = force(a, b, g) * (dt / 2);
                a.velocity += impulse / a.mass;
                b.velocity -= impulse / b.mass;
            }
        }
    };
    kick();
    for (auto &b : next)
        b.position += b.velocity * dt;
    kick();
    bodies.swap(next);
}
} // namespace majorana::gravity
