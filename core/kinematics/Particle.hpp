#pragma once
// =============================================================
//  MajoranaLab :: core/kinematics/Particle.hpp
//
//  Point mass moving in the 2D plane.
//  Stores position r(t), velocity v(t) and acceleration a(t).
//  Does NOT apply forces — that is the job of the dynamics layer.
//
//  Theory: Planar Motion
//    r(t) = (x(t), y(t))
//    v(t) = dr/dt  = (dx/dt, dy/dt)
//    a(t) = dv/dt  = (d²x/dt², d²y/dt²)
// =============================================================

#include "../math/Vector2.hpp"
#include <limits>
#include <stdexcept>
#include <string>

namespace majorana {

class Particle {
public:
    // ── State ────────────────────────────────────────────────
    Vec2   position;       // r(t)  [m]
    Vec2   velocity;       // v(t)  [m/s]
    Vec2   acceleration;   // a(t)  [m/s²]
    double mass;           // m     [kg]

    // ── Constructor ──────────────────────────────────────────
    explicit Particle(double mass = 1.0,
                      Vec2 position     = Vec2::zero(),
                      Vec2 velocity     = Vec2::zero(),
                      Vec2 acceleration = Vec2::zero())
        : position(position)
        , velocity(velocity)
        , acceleration(acceleration)
        , mass(mass)
    {
        if (!std::isfinite(mass) || mass <= 0.0)
            throw std::domain_error("Particle: mass must be finite and positive");
    }

    // ── Kinematics ───────────────────────────────────────────

    // Speed: scalar magnitude of velocity vector
    //   |v| = sqrt(vx² + vy²)
    double speed() const {
        return velocity.magnitude();
    }

    // Direction of motion: unit vector tangent to trajectory
    //   v̂ = v / |v|
    Vec2 direction() const {
        return velocity.normalized();
    }

    // Tangential acceleration: component along velocity (changes speed)
    //   The Frenet frame is undefined at rest (direction() throws).
    //   aₜ = (a · v̂) = a·v / |v|
    double tangentialAcceleration() const {
        return acceleration.dot(direction());
    }

    // Normal (centripetal) acceleration: component perpendicular to v
    //   aₙ = sqrt(|a|² - aₜ²)
    //   Also: aₙ = v²/R  where R = radius of curvature
    double normalAcceleration() const {
        // A cross product avoids cancellation for nearly parallel vectors.
        return std::abs(direction().cross(acceleration));
    }

    // Radius of curvature of the trajectory at current state
    //   R = v² / aₙ
    double radiusOfCurvature() const {
        double an = normalAcceleration();
        if (an == 0.0) return std::numeric_limits<double>::infinity();
        return velocity.magnitudeSquared() / an;
    }

    // Kinetic energy: Ek = ½ m v²
    double kineticEnergy() const {
        return 0.5 * mass * velocity.magnitudeSquared();
    }

    // ── Displacement ─────────────────────────────────────────

    // Displacement from a reference position
    Vec2 displacementFrom(const Vec2& origin) const {
        return position - origin;
    }

    // Distance from a reference point
    double distanceFrom(const Vec2& point) const {
        return position.distanceTo(point);
    }

    // ── Debug ─────────────────────────────────────────────────
    std::string toString() const {
        return "Particle { r=" + position.toString()
             + ", v=" + velocity.toString()
             + ", a=" + acceleration.toString()
             + ", m=" + std::to_string(mass) + " }";
    }
};

} // namespace majorana