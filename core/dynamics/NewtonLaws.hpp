#pragma once
// =============================================================
//  MajoranaLab :: core/dynamics/NewtonLaws.hpp
//
//  Newton's three laws of motion + derived quantities:
//    1st law  — Law of Inertia
//    2nd law  — F = m·a  (the cornerstone of classical mechanics)
//    3rd law  — Action = -Reaction
//
//  Also covers:
//    - Linear momentum:  p = m·v
//    - Impulse:          J = ΔF·Δt = Δp
//    - Impulse-momentum theorem
// =============================================================

#include "../math/Vector2.hpp"
#include "Force.hpp"
#include <vector>
#include <stdexcept>

namespace majorana {
namespace newton {

// =============================================================
//  NEWTON'S FIRST LAW (Law of Inertia)
//
//  A body remains at rest (or in uniform motion) if and only if
//  the net force acting on it is zero.
//
//    ΣF = 0  ⟺  a = 0  ⟺  v = const
//
//  Returns true if the net force is effectively zero.
// =============================================================
inline bool isInertial(const std::vector<Force>& forces,
                       double eps = 1e-10) {
    return netForce(forces).magnitude() < eps;
}

// =============================================================
//  NEWTON'S SECOND LAW
//
//    ΣF = m · a
//    a  = ΣF / m
//
//  The acceleration of a body is proportional to the net force
//  and inversely proportional to its mass.
//  Direction of a is always the same as direction of ΣF.
// =============================================================

// Acceleration from net force and mass
inline Vec2 acceleration(Vec2 netF, double mass) {
    if (!(mass > 0.0 && std::isfinite(mass)))
        throw std::domain_error("mass must be positive");
    return netF * (1.0 / mass);
}

// Acceleration from a list of forces and mass
inline Vec2 acceleration(const std::vector<Force>& forces, double mass) {
    return acceleration(netForce(forces), mass);
}

// Required net force to achieve a given acceleration
inline Vec2 requiredForce(double mass, Vec2 a) {
    return a * mass;
}

// =============================================================
//  NEWTON'S THIRD LAW (Action–Reaction)
//
//  For every force F₁₂ that body 1 exerts on body 2, body 2
//  exerts an equal and opposite force F₂₁ on body 1:
//
//    F₁₂ = -F₂₁
//
//  Important: the two forces act on DIFFERENT bodies — they
//  never cancel each other in the second law!
// =============================================================

// Returns the reaction force (Newton's 3rd law)
inline Force reactionForce(const Force& action) {
    return Force(
        action.vector * -1.0,
        action.type,
        "R(" + action.label + ")"
    );
}

// =============================================================
//  LINEAR MOMENTUM
//
//    p = m · v     [kg·m/s]
//
//  Newton's 2nd law in momentum form:
//    ΣF = dp/dt    (more general than F = ma — valid also for
//                   variable-mass systems)
//
//  Conservation: if ΣF = 0, then p = const (conserved)
// =============================================================

inline Vec2 momentum(double mass, Vec2 velocity) {
    return velocity * mass;
}

// Change in momentum from current to target velocity
inline Vec2 deltaMomentum(double mass, Vec2 v_initial, Vec2 v_final) {
    return (v_final - v_initial) * mass;
}

// =============================================================
//  IMPULSE
//
//    J = F · Δt    [N·s = kg·m/s]
//
//  Impulse-Momentum Theorem:
//    J = ΔP = m · (v_f - v_i)
//
//  Useful when the force is known but acts for a short time
//  (collisions, impacts).
// =============================================================

// Impulse from a constant force over time Δt
inline Vec2 impulse(Vec2 force, double dt) {
    return force * dt;
}

// Final velocity after applying impulse J to a body of mass m
// starting at velocity v0:
//   v_f = v_i + J/m
inline Vec2 velocityAfterImpulse(Vec2 v0, Vec2 J, double mass) {
    if (!(mass > 0.0 && std::isfinite(mass)))
        throw std::domain_error("mass must be positive");
    return v0 + J * (1.0 / mass);
}

// Impulse needed to change velocity from v_i to v_f
inline Vec2 requiredImpulse(double mass, Vec2 v_initial, Vec2 v_final) {
    return deltaMomentum(mass, v_initial, v_final);
}

// Average force from impulse over time Δt
inline Vec2 averageForce(Vec2 J, double dt) {
    if (!(dt > 0.0 && std::isfinite(dt)))
        throw std::domain_error("dt must be positive");
    return J * (1.0 / dt);
}

} // namespace newton
} // namespace majorana
