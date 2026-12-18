#pragma once
// =============================================================
//  MajoranaLab :: core/kinematics/Integrator.hpp
//
//  Numerical integrators for the equations of motion.
//  Given a Particle with known acceleration a(t), advances
//  position and velocity forward by one time step dt.
//
//  Supported methods:
//    - Euler          (1st order, simple, accumulates error)
//    - Symplectic Euler (first order, symplectic for position forces)
//    - RK4            (4th order Runge-Kutta)
//
//  Theory:
//    The equations of motion are:
//      dr/dt = v
//      dv/dt = a
//    Integrating numerically means approximating these
//    derivatives over a small time step dt.
// =============================================================

#include "Particle.hpp"
#include "../math/Vector2.hpp"

namespace majorana {

inline void checkTimeStep(double dt) {
    if (!std::isfinite(dt) || dt < 0)
        throw std::domain_error("Time step must be finite and nonnegative");
}

// ── Euler (explicit, 1st order) ───────────────────────────────
//
//  v(t+dt) = v(t) + a(t) · dt
//  r(t+dt) = r(t) + v(t) · dt       ← uses v at START of step
//
//  Simple but introduces energy drift over time.
//  Use only for short simulations or learning purposes.
//
inline void integrateEuler(Particle& p, double dt) {
    checkTimeStep(dt);
    p.position = p.position + p.velocity     * dt;
    p.velocity = p.velocity + p.acceleration * dt;
}

// ── Symplectic Euler (semi-implicit, 1st order) ───────────────
//
//  v(t+dt) = v(t) + a(t) · dt
//  r(t+dt) = r(t) + v(t+dt) · dt    ← uses v at END of step
//
//  For a position-dependent force, recompute acceleration at the
//  start of each step. This map preserves phase-space area, but
//  energy is not exactly conserved.
//
inline void integrateSymplecticEuler(Particle& p, double dt) {
    checkTimeStep(dt);
    p.velocity = p.velocity + p.acceleration * dt;
    p.position = p.position + p.velocity     * dt;
}

// ── Runge-Kutta 4 (RK4, 4th order) ───────────────────────────
//
//  Evaluates the derivative at 4 points within the step
//  and combines them with weights (1/6, 1/3, 1/3, 1/6).
//
//  The callback returns acceleration at (time, position, velocity).
//  This is an explicit, fourth-order method, not a symplectic scheme.
//
template <class Acceleration>
void integrateRK4(Particle& p, double dt, double time, Acceleration acceleration) {
    checkTimeStep(dt);
    if (!std::isfinite(time))
        throw std::domain_error("RK4: expected finite time");
    const auto r = p.position;
    const auto v = p.velocity;
    const auto half = dt * 0.5;
    const auto a1 = acceleration(time, r, v);
    const auto v2 = v + a1 * half;
    const auto a2 = acceleration(time + half, r + v * half, v2);
    const auto v3 = v + a2 * half;
    const auto a3 = acceleration(time + half, r + v2 * half, v3);
    const auto v4 = v + a3 * dt;
    const auto a4 = acceleration(time + dt, r + v3 * dt, v4);
    const auto nextPosition = r + (v + 2.0 * (v2 + v3) + v4) * (dt / 6.0);
    const auto nextVelocity = v + (a1 + 2.0 * (a2 + a3) + a4) * (dt / 6.0);
    p.acceleration = acceleration(time + dt, nextPosition, nextVelocity);
    p.position = nextPosition;
    p.velocity = nextVelocity;
}

// Constant acceleration reduces RK4 to the exact quadratic update.
inline void integrateRK4(Particle& p, double dt) {
    checkTimeStep(dt);
    p.position += (p.velocity + p.acceleration * (0.5 * dt)) * dt;
    p.velocity += p.acceleration * dt;
}

// ── Integration method selector ───────────────────────────────
enum class IntegratorType {
    Euler,
    SymplecticEuler,
    RK4
};

inline void integrate(Particle& p, double dt,
                      IntegratorType method = IntegratorType::SymplecticEuler) {
    switch (method) {
        case IntegratorType::Euler:
            integrateEuler(p, dt); break;
        case IntegratorType::SymplecticEuler:
            integrateSymplecticEuler(p, dt); break;
        case IntegratorType::RK4:
            integrateRK4(p, dt); break;
    }
}

} // namespace majorana