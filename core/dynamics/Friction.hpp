#pragma once
// =============================================================
//  MajoranaLab :: core/dynamics/Friction.hpp
//
//  Friction forces between surfaces.
//
//  There are two regimes:
//    Static friction  fs ≤ μs · N   (body at rest)
//    Kinetic friction fk  = μk · N   (body sliding)
//
//  Key facts:
//    - fs_max = μs · N   is the MAXIMUM static friction
//    - Once the body starts moving, friction becomes fk = μk · N
//    - Many dry contacts have μk ≤ μs. Both coefficients are empirical.
//    - Direction: always opposes relative motion (or tendency of motion)
//
//  Angle of repose: the maximum angle of inclination before
//  a body starts sliding: tan(θ_max) = μs

// =============================================================

#include "../math/Vector2.hpp"
#include "Force.hpp"
#include <stdexcept>
#include <cmath>
#include <numbers>

namespace majorana {
namespace friction {

// =============================================================
//  KINETIC FRICTION
//
//    fk = μk · N     (magnitude)
//
//  Direction: opposite to velocity (motion direction).
//  Always acts; doesn't depend on speed (Amontons' laws).
// =============================================================

// Kinetic friction magnitude
inline double kineticMagnitude(double mu_k, double N) {
    if (!(mu_k >= 0.0 && N >= 0.0) || !std::isfinite(mu_k) || !std::isfinite(N))
        throw std::domain_error("mu_k and N must be non-negative");
    return mu_k * N;
}

// Kinetic friction as a Force opposing velocity direction
// velocity_dir: unit vector in the direction of motion
inline Force kineticForce(double mu_k, double N, Vec2 velocity_dir) {
    double fk = kineticMagnitude(mu_k, N);
    // Friction opposes motion → multiply by -velocity_dir
    if (fk == 0) return Force(Vec2::zero(), ForceType::Friction, "fk");
    return Force(velocity_dir.normalized() * (-fk), ForceType::Friction, "fk");
}

// Kinetic friction on a horizontal surface (1D, rightward = positive)
// Returns negative value if body moves right
inline double kineticFriction1D(double mu_k, double N,
                                 double vx_sign) {
    double fk = kineticMagnitude(mu_k, N);
    if (vx_sign > 0.0) return -fk;
    if (vx_sign < 0.0) return  fk;
    return 0.0;
}

// =============================================================
//  STATIC FRICTION
//
//    fs ≤ μs · N     (can take any value up to the maximum)
//
//  Static friction adjusts to exactly balance the applied force
//  until the applied force exceeds μs·N, at which point the
//  body starts moving and friction becomes kinetic.
//
//  fs_max = μs · N   is the threshold of motion.
// =============================================================

// Maximum static friction magnitude
inline double staticMaxMagnitude(double mu_s, double N) {
    if (!(mu_s >= 0.0 && N >= 0.0) || !std::isfinite(mu_s) || !std::isfinite(N))
        throw std::domain_error("mu_s and N must be non-negative");
    return mu_s * N;
}

// Is the body at rest under applied force F_applied (1D, scalar)?
// True if |F_applied| ≤ μs·N  → static friction can balance it
inline bool isStationary(double F_applied, double mu_s, double N) {
    return std::abs(F_applied) <= staticMaxMagnitude(mu_s, N);
}

// Static friction force that balances F_applied (1D).
// Returns ±F_applied if static, or ±μs·N if about to slip.
// Note: returns 0 if F_applied would cause motion (use kinetic then).
inline double staticFriction1D(double F_applied, double mu_s, double N) {
    double fs_max = staticMaxMagnitude(mu_s, N);
    if (std::abs(F_applied) <= fs_max)
        return -F_applied;   // exactly balances the applied force
    else
        return 0.0;           // exceeded — use kinetic friction
}

// =============================================================
//  FRICTION ON AN INCLINED PLANE
//
//  For a body on a slope of angle θ, mass m:
//    Normal:    N = m·g·cos(θ)
//    Driving:   Fd = m·g·sin(θ)  (downhill)
//    Friction:  fk = μk · N      (uphill, opposing motion)
//    Net force: Fnet = m·g·sin(θ) - μk·m·g·cos(θ)
//                    = m·g·(sin(θ) - μk·cos(θ))
//    Acceleration: a = g·(sin(θ) - μk·cos(θ))
//
//  Body slides down if: sin(θ) > μk·cos(θ)  ↔  tan(θ) > μk
//  (for kinetic) or tan(θ) > μs (for static).
// =============================================================

// Net acceleration along slope (positive = downhill)
// Assumes body is already moving downhill
inline double slopeAcceleration(double g, double theta,
                                 double mu_k) {
    return g * (std::sin(theta) - mu_k * std::cos(theta));
}

// Net force along slope (positive = downhill), body in motion
inline double slopeNetForce(double mass, double g, double theta,
                             double mu_k) {
    return mass * slopeAcceleration(g, theta, mu_k);
}

// Will the body slide? (static friction threshold)
inline bool willSlide(double theta, double mu_s) {
    if (!(mu_s >= 0 && std::isfinite(mu_s) && theta >= 0 && theta <= std::numbers::pi / 2))
        throw std::domain_error("Invalid static coefficient or slope angle");
    return theta > std::atan(mu_s);
}

// =============================================================
//  ANGLE OF REPOSE
//
//  The critical angle at which a body just begins to slide:
//    tan(θ_max) = μs
//    θ_max = arctan(μs)
//
//  For θ ≤ θ_max → body stays at rest (static friction)
//  For θ > θ_max → body slides (kinetic friction takes over)
// =============================================================
inline double angleOfRepose(double mu_s) {
    if (!(mu_s >= 0.0 && std::isfinite(mu_s)))
        throw std::domain_error("mu_s must be non-negative");
    return std::atan(mu_s);
}

// μs from angle of repose
inline double muFromAngle(double theta_repose) {
    return std::tan(theta_repose);
}

// =============================================================
//  ROLLING FRICTION (simplified)
//
//  Rolling friction is much smaller than sliding friction.
//  For a wheel/ball rolling without slipping:
//    fr = μr · N
//  where μr ≪ μk  (typical values: 0.001–0.01 for wheels)
// =============================================================
inline double rollingFriction(double mu_r, double N) {
    return mu_r * N;
}

} // namespace friction
} // namespace majorana
