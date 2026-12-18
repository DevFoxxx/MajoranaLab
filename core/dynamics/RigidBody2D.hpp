#pragma once
// =============================================================
//  MajoranaLab :: core/dynamics/RigidBody2D.hpp
//
//  A 2D rigid body (point mass with dynamics).
//
//  Extends the kinematic Particle (Particle.hpp) with:
//    - A list of applied forces
//    - Net force computation
//    - Newton's 2nd law integration step
//    - Work, kinetic energy, power
//
//  This is the central object for dynamics simulations.
//  The integrators from Integrator.hpp are used for time stepping.
//
//  For this phase we model the body as a POINT MASS (no rotation).
//  Angular momentum and torque will be added in a future phase.
// =============================================================

#include "../math/Vector2.hpp"
#include "../kinematics/Integrator.hpp"
#include "Force.hpp"
#include "NewtonLaws.hpp"
#include <algorithm>
#include <vector>
#include <string>
#include <stdexcept>

namespace majorana {

struct RigidBody2D {

    // ── State ─────────────────────────────────────────────
    double mass;            // kg  (must be > 0)
    Vec2   position;        // m
    Vec2   velocity;        // m/s
    Vec2   acceleration;    // m/s²  (derived from forces)

    // ── Applied forces ────────────────────────────────────
    std::vector<Force> forces;

    // ── Metadata ──────────────────────────────────────────
    std::string name = "body";

    // ── Constructor ───────────────────────────────────────
    explicit RigidBody2D(double m,
                          Vec2 pos = Vec2::zero(),
                          Vec2 vel = Vec2::zero(),
                          std::string nm = "body")
        : mass(m), position(pos), velocity(vel),
          acceleration(Vec2::zero()), name(std::move(nm))
    {
        if (!std::isfinite(m) || m <= 0.0)
            throw std::domain_error("RigidBody2D: mass must be positive");
    }

    // ── Force management ──────────────────────────────────

    void addForce(const Force& f)    { forces.push_back(f); }
    void clearForces()               { forces.clear(); }

    // Remove a force by label
    void removeForce(const std::string& label) {
        forces.erase(
            std::remove_if(forces.begin(), forces.end(),
                [&](const Force& f){ return f.label == label; }),
            forces.end()
        );
    }

    // ── Net force and acceleration ─────────────────────────

    //   ΣF = Σ forces[i].vector
    Vec2 netForce() const {
        return majorana::netForce(forces);
    }

    //   a = ΣF / m    (Newton's 2nd law)
    Vec2 computeAcceleration() const {
        return newton::acceleration(netForce(), mass);
    }

    // Recompute acceleration from current forces (call before stepping)
    void updateAcceleration() {
        acceleration = computeAcceleration();
    }

    // ── Time integration (simple Euler) ───────────────────
    //
    //   This is intentionally simple. For better accuracy use the
    //   SymplecticEuler or RK4 integrators from Integrator.hpp
    //   by converting to Particle first (see toParticle()).
    //
    void stepEuler(double dt) {
        checkTimeStep(dt);
        updateAcceleration();
        position  = position  + velocity * dt;
        velocity  = velocity  + acceleration * dt;
    }

    // Symplectic Euler (better energy conservation)
    void stepSymplectic(double dt) {
        checkTimeStep(dt);
        updateAcceleration();
        velocity = velocity + acceleration * dt;
        position = position + velocity * dt;   // uses updated v
    }

    // ── Energy ────────────────────────────────────────────

    //   Ek = ½ · m · v²
    double kineticEnergy() const {
        return 0.5 * mass * velocity.dot(velocity);
    }

    //   P = F · v   (instantaneous power of net force)
    double power() const {
        return netForce().dot(velocity);
    }

    // ── Momentum ──────────────────────────────────────────

    //   p = m · v
    Vec2 momentum() const {
        return velocity * mass;
    }

    // ── Conversion to kinematic Particle ──────────────────
    //   Useful for passing to existing Integrator functions.
    Particle toParticle() const {
        return Particle(mass, position, velocity, acceleration);
    }

    // Update from a Particle (after external integration)
    void fromParticle(const Particle& p) {
        position     = p.position;
        velocity     = p.velocity;
        acceleration = p.acceleration;
    }

    // ── Speed and direction ───────────────────────────────
    double speed()       const { return velocity.magnitude(); }
    Vec2   direction()   const { return velocity.normalized(); }
};

// ── Work done by a force over a displacement ─────────────────
//
//   W = F · Δr   [J]
//
//  Work is positive when force and displacement are in the same
//  direction (force does work ON the body → increases KE).
//  Work is negative when they oppose (body does work AGAINST force).
//
inline double work(Vec2 force, Vec2 displacement) {
    return force.dot(displacement);
}

// Work-Energy Theorem:
//   W_net = ΔEk = ½·m·vf² - ½·m·vi²
inline double workFromEnergyChange(double mass,
                                    double speed_i,
                                    double speed_f) {
    return 0.5 * mass * (speed_f * speed_f - speed_i * speed_i);
}

} // namespace majorana
