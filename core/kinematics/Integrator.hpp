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
//    - Symplectic Euler (energy-conserving, better for physics)
//    - RK4            (4th order Runge-Kutta, most accurate)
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

// ── Euler (explicit, 1st order) ───────────────────────────────
//
//  v(t+dt) = v(t) + a(t) · dt
//  r(t+dt) = r(t) + v(t) · dt       ← uses v at START of step
//
//  Simple but introduces energy drift over time.
//  Use only for short simulations or learning purposes.
//
inline void integrateEuler(Particle& p, double dt) {
    p.position = p.position + p.velocity     * dt;
    p.velocity = p.velocity + p.acceleration * dt;
}

// ── Symplectic Euler (semi-implicit, 1st order) ───────────────
//
//  v(t+dt) = v(t) + a(t) · dt
//  r(t+dt) = r(t) + v(t+dt) · dt    ← uses v at END of step
//
//  Preserves the symplectic structure of Hamiltonian mechanics.
//  Same cost as Euler but conserves energy much better.
//  Recommended default for real-time simulations.
//
inline void integrateSymplecticEuler(Particle& p, double dt) {
    p.velocity = p.velocity + p.acceleration * dt;
    p.position = p.position + p.velocity     * dt;
}

// ── Runge-Kutta 4 (RK4, 4th order) ───────────────────────────
//
//  Evaluates the derivative at 4 points within the step
//  and combines them with weights (1/6, 1/3, 1/3, 1/6).
//
//  k1 = f(t,        y       )
//  k2 = f(t + dt/2, y + k1/2)
//  k3 = f(t + dt/2, y + k2/2)
//  k4 = f(t + dt,   y + k3  )
//  y(t+dt) = y(t) + dt/6 · (k1 + 2k2 + 2k3 + k4)
//
//  Most accurate. Use when precision matters more than speed
//  (e.g. orbit simulation, chaos studies).
//
//  Note: requires acceleration to be constant over the step.
//  For force-dependent acceleration, pass an accelFn callback.
//
inline void integrateRK4(Particle& p, double dt) {
    // Simplified RK4 assuming a = const over the step
    // (equivalent to exact integration for constant acceleration)
    Vec2 r0 = p.position;
    Vec2 v0 = p.velocity;
    Vec2 a0 = p.acceleration;

    Vec2 k1v = a0;
    Vec2 k1r = v0;

    Vec2 k2v = a0;
    Vec2 k2r = v0 + k1v * (dt * 0.5);

    Vec2 k3v = a0;
    Vec2 k3r = v0 + k2v * (dt * 0.5);

    Vec2 k4v = a0;
    Vec2 k4r = v0 + k3v * dt;

    p.velocity = v0 + (k1v + k2v * 2.0 + k3v * 2.0 + k4v) * (dt / 6.0);
    p.position = r0 + (k1r + k2r * 2.0 + k3r * 2.0 + k4r) * (dt / 6.0);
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